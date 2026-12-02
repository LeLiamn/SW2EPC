/*
 * libmpeg_decode.c - libmpeg (sceMpeg): MPEG-1/2 header parsing (sequence, GOP, picture headers
 * and extensions), decoder creation and reset, reference picture bookkeeping, picture output
 * (scratchpad DMA copy, time stamps) and the small sceMpeg API calls.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * `mp` is the game's sceMpeg (0x48 bytes, see VideoDec in src/lib_movie_sound.c); `sys` is the
 * decoder's private state that sceMpegCreate places at the start of the work area (+0x40 of
 * sceMpeg). The bit reader (0x1394A8 getbits, 0x139590 showbits, 0x139620 flushbits) and the
 * picture decoder (0x137FB8) are elsewhere in the library. Field names are hypotheses unless
 * they are standard MPEG syntax element names.
 */

#define SW2E_FILE_LIBMPEG_DECODE_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

/* ---- hardware registers ---- */
#define IPU_CMD     (*(volatile u32 *)0x10002000)
#define IPU_CTRL    (*(volatile u32 *)0x10002010)
#define IPU_BP      (*(volatile u32 *)0x10002020)
#define D3_CHCR     (*(volatile u32 *)0x1000B000)    /* from IPU */
#define D3_QWC      (*(volatile u32 *)0x1000B020)
#define D4_CHCR     (*(volatile u32 *)0x1000B400)    /* to IPU */
#define D4_MADR     (*(volatile u32 *)0x1000B410)
#define D4_QWC      (*(volatile u32 *)0x1000B420)
#define D4_TADR     (*(volatile u32 *)0x1000B430)
#define D8_CHCR     (*(volatile u32 *)0x1000D000)    /* from scratchpad */
#define D8_MADR     (*(volatile u32 *)0x1000D010)
#define D8_QWC      (*(volatile u32 *)0x1000D020)
#define D8_SADR     (*(volatile u32 *)0x1000D080)
#define D9_CHCR     (*(volatile u32 *)0x1000D400)    /* to scratchpad */
#define D9_MADR     (*(volatile u32 *)0x1000D410)
#define D9_QWC      (*(volatile u32 *)0x1000D420)
#define D9_SADR     (*(volatile u32 *)0x1000D480)
#define D_ENABLER   (*(volatile u32 *)0x1000F520)
#define D_ENABLEW   (*(volatile u32 *)0x1000F590)

/* ---- structures ---- */

/* sceMpeg, the caller's decoder handle (0x48 bytes). */
typedef struct {
    int width;                /* 0x00 */
    int height;               /* 0x04 */
    int frameCount;           /* 0x08 */
    int pad0C;
    s64 pts;                  /* 0x10, -1 = none */
    s64 dts;                  /* 0x18 */
    u64 flags;                /* 0x20, type | struct << 3 | rff << 5 | tff << 6 | pfrm << 7 | pseq << 8 */
    s64 pts2nd;               /* 0x28 */
    s64 dts2nd;               /* 0x30 */
    u64 flags2nd;             /* 0x38 */
    u8 *sys;                  /* 0x40, private state */
} SceMpeg;

/* The data block given to a callback (sceMpegCbData?): type first; the time stamp callback (5)
   fills pts / dts. */
typedef struct {
    int type;                 /* 0x00: 0 error, 1 no data / skipped picture?, 2 stop DMA,
                                 3 restart DMA, 4 background, 5 time stamp, 6 stream */
    int pad04;
    s64 pts;                  /* 0x08 */
    s64 dts;                  /* 0x10 */
    int rest[2];              /* 0x18 */
} MpegCbData;

typedef int (*MpegCb)(SceMpeg *mp, MpegCbData *cb, void *data);

/* One registered callback (sys +0x0C + type * 0x0C). */
typedef struct {
    MpegCb func;              /* 0x00 */
    void *data;               /* 0x04 */
    u32 gp;                   /* 0x08, $gp of the code that registered it */
} MpegCbEntry;

/* The decoder's work area allocator (sys +0x118). */
typedef struct {
    u32 base;                 /* 0x00 */
    u32 size;                 /* 0x04 */
    u32 cur;                  /* 0x08 */
    u32 mark;                 /* 0x0C */
} MpegAlloc;

/* Picture records (0x68 bytes, nine of them at sys +0x1F8) are used through these offsets. */
#define REC_DATA(r)     (*(u32 *)((r) + 0x00))   /* decoded picture address */
#define REC_W(r)        (*(int *)((r) + 0x04))   /* width in pixels */
#define REC_H(r)        (*(int *)((r) + 0x08))   /* height in pixels */
#define REC_MBH(r)      (*(int *)((r) + 0x0C))   /* macroblock rows */
#define REC_MBW(r)      (*(int *)((r) + 0x10))   /* macroblock columns */
#define REC_PTS(r)      (*(s64 *)((r) + 0x18))
#define REC_DTS(r)      (*(s64 *)((r) + 0x20))
#define REC_VALID(r)    (*(int *)((r) + 0x28))   /* 1 = holds a decoded picture */
#define REC_I(r, o)     (*(int *)((r) + (o)))

/* Reference picture sets at sys +0x1C8: [0] frame pictures, [1] top fields, [2] bottom fields. */
typedef struct {
    u8 *ref0;                 /* 0x00, older reference */
    u8 *ref1;                 /* 0x04, newer reference */
    u8 *cur;                  /* 0x08, picture being decoded / shown */
    u8 *bbuf;                 /* 0x0C, B picture buffer */
} PicSet;

/* ---- private state fields (sys) ---- */
#define I32(s, o)       (*(int *)((s) + (o)))
#define U32(s, o)       (*(u32 *)((s) + (o)))
#define I64(s, o)       (*(s64 *)((s) + (o)))

#define MS_END(s)           I32(s, 0x000)   /* end of sequence reached */
#define MS_PICS(s)          I32(s, 0x004)   /* pictures output (0 = reference buffers empty) */
#define MS_STARTED(s)       I32(s, 0x008)   /* frame counter started */
#define MS_CB(s, t)         ((MpegCbEntry *)((s) + 0x0C + (t) * 0x0C))
#define MS_PTS_INTERP(s)    I32(s, 0x08C)   /* interpolate missing time stamps */
#define MS_PTS_RATE(s)      I64(s, 0x090)   /* time units per field? */
#define MS_LAST_PTS(s)      I32(s, 0x098)
#define MS_PTS_PHASE(s)     I32(s, 0x09C)
#define MS_FIELDS(s)        I64(s, 0x0A0)   /* fields shown by the last picture */
#define MS_DEC_I(s)         I32(s, 0x0A8)   /* sceMpegSetDecodeMode: I pictures to decode */
#define MS_DEC_P(s)         I32(s, 0x0AC)   /* P */
#define MS_DEC_B(s)         I32(s, 0x0B0)   /* B */
#define MS_CNT_I(s)         I32(s, 0x0B4)   /* counts since the last I picture */
#define MS_CNT_P(s)         I32(s, 0x0B8)
#define MS_CNT_B(s)         I32(s, 0x0BC)
#define MS_FRAME_BASE(s)    I32(s, 0x0C0)
#define MS_RGB_OUT(s)       I32(s, 0x0C4)   /* 1 = colour conversion output (0x13DC48) */
#define MS_FIRST_STRUCT(s)  I32(s, 0x0E8)   /* picture structure of the first field */
#define MS_OUT_BUF(s)       U32(s, 0x0EC)   /* output buffer (uncached address) */
#define MS_OUT_W(s)         I32(s, 0x0F0)
#define MS_OUT_H(s)         I32(s, 0x0F4)
#define MS_OUT_SIZE(s)      I32(s, 0x0F8)
#define MS_GOP_RESET(s)     I32(s, 0x0FC)   /* ? cleared by the GOP header */
#define MS_PTS_SET(s)       I64(s, 0x100)   /* time stamp forced on the next picture */
#define MS_PTS_SET_ON(s)    I32(s, 0x108)
#define MS_ALLOC(s)         ((MpegAlloc *)((s) + 0x118))
#define MS_PIC_NUM(s)       I32(s, 0x128)
#define MS_SECOND(s)        I32(s, 0x130)   /* expecting the second field */
#define MS_HSIZE(s)         U32(s, 0x134)
#define MS_VSIZE(s)         U32(s, 0x138)
#define MS_BIT_RATE(s)      U32(s, 0x144)
#define MS_VBV(s)           U32(s, 0x148)
#define MS_PROG_SEQ(s)      I32(s, 0x14C)
#define MS_CHROMA(s)        I32(s, 0x150)
#define MS_PIC_TYPE(s)      I32(s, 0x160)   /* 1 I, 2 P, 3 B, 4 D */
#define MS_PIC_STRUCT(s)    I32(s, 0x184)   /* 1 top field, 2 bottom field, 3 frame */
#define MS_TFF(s)           I32(s, 0x188)
#define MS_RFF(s)           I32(s, 0x194)
#define MS_PROG_FRAME(s)    I32(s, 0x198)
#define MS_CLOSED_GOP(s)    I32(s, 0x1B4)
#define MS_BROKEN_LINK(s)   I32(s, 0x1B8)
#define MS_TREF(s)          I32(s, 0x1BC)   /* absolute temporal reference */
#define MS_SETS(s)          ((PicSet *)((s) + 0x1C8))
#define MS_IPU_BUSY(s)      I32(s, 0x828)
#define MS_IPU_CMD(s)       U32(s, 0x82C)   /* last IPU command */
#define MS_GOT_PIC(s)       I32(s, 0x834)
#define MS_TS_PTS(s)        I64(s, 0x838)   /* time stamp of the picture header */
#define MS_TS_DTS(s)        I64(s, 0x840)
#define MS_LOAD_IQ(s)       I32(s, 0x850)   /* load_intra_quantiser_matrix */
#define MS_LOAD_NIQ(s)      I32(s, 0x854)   /* load_non_intra_quantiser_matrix */
#define MS_MPEG2(s)         I32(s, 0x858)
#define MS_TREF_BASE(s)     I32(s, 0x85C)
#define MS_TREF_MAX(s)      I32(s, 0x860)
#define MS_GOP_START(s)     I32(s, 0x864)
#define MS_MPEG(s)          (*(SceMpeg **)((s) + 0x868))
#define MS_ABORT(s)         I32(s, 0x878)
#define MS_BUF_TYPE(s)      I32(s, 0x87C)

/* Default quantiser matrices (64 bytes each) sent to the IPU by DMA. */
#define DEFAULT_IQ_ADDR     0x00405200
#define DEFAULT_NIQ_ADDR    0x00405240

/* ---- other library functions (not in sw2e_protos.h) ---- */
void func_0011ED38(void *p, int value, int size);           /* memset */
int func_0012AA10(char *buf, int size, const char *fmt, ...);  /* snprintf */
int func_0012AAC8(const char *fmt, ...);                    /* scePrintf */
void func_00127438(u32 *env);                               /* sceIpuStopDMA */
void func_00127520(u32 *env);                               /* sceIpuRestartDMA */
int func_00127670(int mode, int timeout);                   /* sceIpuSync */
void func_00127750(void);                                   /* sceIpuInit */
void func_00128060(int mode);                               /* FlushCache (syscall 0x64) */
int func_00131EA0(void);                                    /* DI (1 if interrupts were on) */
void func_00131EF0(void);                                   /* EI */
void func_001391C0(u8 *sys);                                /* waits for / refills the IPU input */
u32 func_001394A8(u8 *sys, int n);                          /* getbits */
u32 func_00139590(u8 *sys, int n);                          /* showbits */
void func_00139620(u8 *sys, int n);                         /* flushbits (sends IPU FDEC) */
int func_00137FB8(u8 *sys);                                 /* decodes the picture data */
void func_0013AA18(SceMpeg *mp);                            /* after the sequence header */
void func_0013D938(SceMpeg *mp);                            /* end of sequence: flushes the last picture */
void func_0013D9F8(u8 *sys, int pic_num, int count);        /* outputs the picture to show */
void func_0013DC48(u8 *sys, u8 *rec);                       /* output with colour conversion */
void func_001412B0(u8 *sys, const char *msg);               /* error message */
void func_00141308(u8 *sys, const char *fmt, ...);          /* error message, printf style */

/* ---- functions of this file ---- */
void func_0013AD30(u8 *sys);
void func_0013AFE0(u8 *sys);
void func_0013B080(u8 *sys);
void func_0013B1C8(u8 *sys);
void func_0013B308(u8 *sys);
void func_0013B3F0(u8 *sys);
void func_0013B400(u8 *sys);
void func_0013B410(u8 *sys);
void func_0013B5F8(u8 *sys);
void func_0013B608(u8 *sys);
void func_0013B618(u8 *sys);
void func_0013B7E8(u8 *sys);
void func_0013B820(u8 *sys, int n);
int func_0013B828(u8 *sys);
void func_0013B980(u8 *sys);
void func_0013B988(u8 *sys);
void func_0013B9D8(u8 *sys);
void func_0013BA68(u8 *sys);
void func_0013BB00(u8 *sys);
void func_0013BBF8(u8 *sys);
void func_0013BF00(u8 *sys, u32 data, int size);
void func_0013C000(u8 *sys);
int func_0013C0C8(SceMpeg *mp);
int func_0013C280(u8 *sys, int second);
int func_0013C538(SceMpeg *mp, int count, int limit);
int func_0013C6A8(SceMpeg *mp, int count, int limit);
int func_0013CA08(SceMpeg *mp);
int func_0013CB60(SceMpeg *mp, MpegCbData *cb);
int func_0013CC50(SceMpeg *mp, int count, int limit);
int func_0013CC98(SceMpeg *mp);
int func_0013CDE8(u8 *sys);
void func_0013CEB8(MpegAlloc *a, u32 base, u32 size);
void func_0013CED0(MpegAlloc *a);
u32 func_0013CEF0(u8 *sys, MpegAlloc *a, int size, u32 align);
int func_0013CF78(SceMpeg *mp, MpegCbData *cb, void *data);
int func_0013CFA0(SceMpeg *mp, MpegCbData *cb, void *data);
void func_0013CFC8(u8 *sys, u8 *rec);

/* $gp of the running code / switch to a callback's $gp (callbacks may come from another
   module). */
static u32 mpeg_get_gp(void)
{
    u32 gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

static void mpeg_set_gp(u32 gp)
{
    __asm__ volatile("move $gp, %0" : : "r"(gp));
}

/* Skips bytes up to the next start code prefix (00 00 01) or an abort (inlined everywhere). */
static void mpeg_next_start_code(u8 *sys)
{
    while (func_00139590(sys, 24) != 1 && MS_ABORT(sys) == 0)
        func_0013B820(sys, 8);
}

/* Starts one IPU command and waits for it (the original repeats this inline). */
static void mpeg_ipu_command(u8 *sys, u32 cmd)
{
    func_0013B7E8(sys);
    IPU_CMD = cmd;
    MS_IPU_CMD(sys) = 0x50000000;
    MS_IPU_BUSY(sys) = 1;
    func_0013B7E8(sys);
}

/* Sends a default quantiser matrix to the IPU (stop the input DMA, clear the IPU input, DMA the
   64-byte table, SETIQ), as the sequence header does when the stream has no matrix. */
static void mpeg_default_matrix(u8 *sys, u32 table, u32 cmd)
{
    MpegCbData cb;
    int ie;

    cb.type = 2;                         /* stop the IPU input DMA */
    func_0013CB60(MS_MPEG(sys), &cb);
    func_0013B7E8(sys);
    IPU_CMD = 0;                         /* BCLR */
    func_0013B7E8(sys);
    ie = func_00131EA0();
    D4_MADR = table & 0x0FFFFFFF;
    D4_QWC = 4;
    D4_CHCR = 0x101;
    if (ie != 0)
        func_00131EF0();
    IPU_CMD = cmd;                       /* SETIQ from the DMA data */
    MS_IPU_CMD(sys) = 0x50000000;
    MS_IPU_BUSY(sys) = 1;
    func_0013B7E8(sys);
    cb.type = 3;                         /* restart the input DMA */
    func_0013CB60(MS_MPEG(sys), &cb);
}

/* 0x0013AD30, 0x2AC bytes. sequence_header(): sizes (vertical > 2800 is an error), bit rate,
 * VBV size, then the intra / non-intra quantiser matrices: from the stream (IPU SETIQ reads them)
 * or the default tables sent by DMA. Then extensions / user data and the 0x13AA18 set-up. */
void func_0013AD30(u8 *sys)
{
    u32 v;

    MS_FIRST_STRUCT(sys) = 0;
    v = func_001394A8(sys, 32);
    MS_HSIZE(sys) = v >> 20;
    MS_VSIZE(sys) = (v >> 8) & 0xFFF;    /* aspect ratio and frame rate (low byte) ignored */
    if ((int)MS_VSIZE(sys) > 0xAF0)
        func_001412B0(sys, "vertical size > 2800");
    v = func_001394A8(sys, 30);
    MS_BIT_RATE(sys) = v >> 12;
    MS_VBV(sys) = (v >> 1) & 0x3FF;

    MS_LOAD_IQ(sys) = func_001394A8(sys, 1);
    if (MS_LOAD_IQ(sys) == 0)
        mpeg_default_matrix(sys, DEFAULT_IQ_ADDR, 0x50000000);
    else
        mpeg_ipu_command(sys, 0x50000000);

    MS_LOAD_NIQ(sys) = func_001394A8(sys, 1);
    if (MS_LOAD_NIQ(sys) == 0)
        mpeg_default_matrix(sys, DEFAULT_NIQ_ADDR, 0x58000000);
    else
        mpeg_ipu_command(sys, 0x58000000);

    func_0013B618(sys);
    func_0013AA18(MS_MPEG(sys));
}

/* 0x0013AFE0, 0xA0 bytes. group_of_pictures_header(): restarts the temporal reference count
 * after the highest one seen, skips the time code, keeps closed_gop / broken_link. */
void func_0013AFE0(u8 *sys)
{
    MS_GOP_RESET(sys) = 0;
    MS_GOP_START(sys) = 1;
    MS_TREF_BASE(sys) = MS_TREF_MAX(sys) + 1;
    func_001394A8(sys, 1);               /* drop_frame_flag */
    func_001394A8(sys, 5);               /* hours */
    func_001394A8(sys, 6);               /* minutes */
    func_001394A8(sys, 1);               /* marker */
    func_001394A8(sys, 6);               /* seconds */
    func_001394A8(sys, 6);               /* pictures */
    MS_CLOSED_GOP(sys) = func_001394A8(sys, 1);
    MS_BROKEN_LINK(sys) = func_001394A8(sys, 1);
    func_0013B618(sys);
}

/* 0x0013B080, 0x144 bytes. picture_header(): temporal reference, coding type, MPEG-1 motion
 * codes, extra information bytes, extensions; then the absolute temporal reference (GOP base +
 * reference, +1024 when it wrapped) and the highest one seen. */
void func_0013B080(u8 *sys)
{
    int tref;
    int wrap;

    tref = func_001394A8(sys, 10);
    MS_PIC_TYPE(sys) = func_001394A8(sys, 3);
    func_001394A8(sys, 16);              /* vbv_delay */
    if ((u32)(MS_PIC_TYPE(sys) - 2) < 2) {
        I32(sys, 0x164) = func_001394A8(sys, 1);    /* full_pel_forward_vector */
        I32(sys, 0x168) = func_001394A8(sys, 3);    /* forward_f_code */
    }
    if (MS_PIC_TYPE(sys) == 3) {
        I32(sys, 0x16C) = func_001394A8(sys, 1);    /* full_pel_backward_vector */
        I32(sys, 0x170) = func_001394A8(sys, 3);    /* backward_f_code */
    }
    while (func_001394A8(sys, 1) != 0)   /* extra_bit_picture + extra_information_picture */
        func_0013B820(sys, 8);
    func_0013B618(sys);

    wrap = 0;
    if (MS_PIC_TYPE(sys) != 3 && tref != 0) {
        if (tref < 0)
            wrap = MS_GOP_START(sys) == 0;
        MS_GOP_START(sys) = 0;
    }
    MS_TREF(sys) = MS_TREF_BASE(sys) + tref;
    if (wrap)                            /* (the original also tests prev < tref, never true here) */
        MS_TREF(sys) += 0x400;
    if (MS_TREF_MAX(sys) < MS_TREF(sys))
        MS_TREF_MAX(sys) = MS_TREF(sys);
}

/* 0x0013B1C8, 0x140 bytes. sequence_extension(): MPEG-2 stream (IPU MPEG-1 mode off); checks
 * 4:2:0 chroma and the profile/level (0x48 / 0x58 / 0x44), adds the size, bit rate and VBV
 * extension bits. */
void func_0013B1C8(u8 *sys)
{
    u32 v;
    u32 profile;
    u32 vbv_ext;

    MS_MPEG2(sys) = 1;
    IPU_CTRL = IPU_CTRL & ~0x00800000;
    v = func_001394A8(sys, 28);
    MS_CHROMA(sys) = (v >> 17) & 3;
    if (MS_CHROMA(sys) != 1)
        func_001412B0(sys, "_chroma_format needs to be 1: 420");
    MS_PROG_SEQ(sys) = (v >> 19) & 1;
    profile = v >> 20;
    vbv_ext = func_001394A8(sys, 16) >> 8;  /* vbv_buffer_size_extension (low_delay, frame rate ext. ignored) */
    if (profile != 0x48 && profile != 0x58 && profile != 0x44)
        func_001412B0(sys, "Unsupported profile/level");
    MS_VBV(sys) += vbv_ext << 10;
    MS_HSIZE(sys) = (((v >> 15) & 3) << 12) | (MS_HSIZE(sys) & 0xFFF);
    MS_VSIZE(sys) = (((v >> 13) & 3) << 12) | (MS_VSIZE(sys) & 0xFFF);
    MS_BIT_RATE(sys) += ((v >> 1) & 0xFFF) << 18;
}

/* 0x0013B308, 0xE8 bytes. quant_matrix_extension(): loads the intra / non-intra matrices from the
 * stream (IPU SETIQ); chroma matrices are not supported (4:2:0 only). */
void func_0013B308(u8 *sys)
{
    MS_LOAD_IQ(sys) = func_001394A8(sys, 1);
    if (MS_LOAD_IQ(sys) != 0)
        mpeg_ipu_command(sys, 0x50000000);
    MS_LOAD_NIQ(sys) = func_001394A8(sys, 1);
    if (MS_LOAD_NIQ(sys) != 0)
        mpeg_ipu_command(sys, 0x58000000);
    if (func_001394A8(sys, 1) != 0)
        func_001412B0(sys, "load_chroma_intra_quantizer_matrix == 1");
    if (func_001394A8(sys, 1) != 0)
        func_001412B0(sys, "load_chroma_non_intra_quantizer_matrix == 1");
}

#pragma push
#pragma tailcall on
/* 0x0013B3F0, 0xC bytes, matching. sequence_scalable_extension(): not implemented (error). Reached only
 * through the extension table of func_0013B618. */
void func_0013B3F0(u8 *sys)
{
    func_001412B0(sys, "_sequenceScalableExtension() is not implemented");
}
#pragma pop

#pragma push
#pragma tailcall on
/* 0x0013B400, 0xC bytes, matching. Unknown / reserved extension ids (error). Extension table only. */
void func_0013B400(u8 *sys)
{
    func_001412B0(sys, "Unknown Extension");
}
#pragma pop

/* 0x0013B410, 0x1E4 bytes. picture_coding_extension(): f_codes, intra DC precision (IPU_CTRL
 * IDP), picture structure (the first one of a frame kept), field flags, q_scale_type /
 * intra_vlc_format / alternate_scan into IPU_CTRL (QST, IVF, AS), repeat_first_field,
 * progressive_frame, composite display data skipped. Extension table only. */
void func_0013B410(u8 *sys)
{
    u32 v;

    I32(sys, 0x174) = func_001394A8(sys, 4);   /* f_code[0][0] */
    I32(sys, 0x178) = func_001394A8(sys, 4);   /* f_code[0][1] */
    I32(sys, 0x17C) = func_001394A8(sys, 4);   /* f_code[1][0] */
    I32(sys, 0x180) = func_001394A8(sys, 4);   /* f_code[1][1] */
    v = func_001394A8(sys, 2);                 /* intra_dc_precision */
    IPU_CTRL = (IPU_CTRL & 0xFFFCFFFF) | (v << 16);
    MS_PIC_STRUCT(sys) = func_001394A8(sys, 2);
    if (MS_FIRST_STRUCT(sys) == 0)
        MS_FIRST_STRUCT(sys) = MS_PIC_STRUCT(sys);
    MS_TFF(sys) = func_001394A8(sys, 1);
    I32(sys, 0x18C) = func_001394A8(sys, 1);   /* frame_pred_frame_dct */
    I32(sys, 0x190) = func_001394A8(sys, 1);   /* concealment_motion_vectors */
    v = func_001394A8(sys, 1);                 /* q_scale_type */
    IPU_CTRL = (IPU_CTRL & 0xFFBFFFFF) | (v << 22);
    v = func_001394A8(sys, 1);                 /* intra_vlc_format */
    IPU_CTRL = (IPU_CTRL & 0xFFDFFFFF) | (v << 21);
    v = func_001394A8(sys, 1);                 /* alternate_scan */
    IPU_CTRL = (IPU_CTRL & 0xFFEFFFFF) | (v << 20);
    MS_RFF(sys) = func_001394A8(sys, 1);
    func_001394A8(sys, 1);                     /* chroma_420_type */
    MS_PROG_FRAME(sys) = func_001394A8(sys, 1);
    if (func_001394A8(sys, 1) != 0) {          /* composite_display_flag */
        func_001394A8(sys, 1);                 /* v_axis */
        func_001394A8(sys, 3);                 /* field_sequence */
        func_001394A8(sys, 1);                 /* sub_carrier */
        func_001394A8(sys, 7);                 /* burst_amplitude */
        func_001394A8(sys, 8);                 /* sub_carrier_phase */
    }
}

#pragma push
#pragma tailcall on
/* 0x0013B5F8, 0xC bytes, matching. picture_spatial_scalable_extension(): not supported (error). Extension
 * table only. */
void func_0013B5F8(u8 *sys)
{
    func_001412B0(sys, "_pictureSpatialScalableExtension is not supported");
}
#pragma pop

#pragma push
#pragma tailcall on
/* 0x0013B608, 0xC bytes, matching. picture_temporal_scalable_extension(): not supported (error).
 * Extension table only. */
void func_0013B608(u8 *sys)
{
    func_001412B0(sys, "_pictureTemporalScalableExtension is not supported");
}
#pragma pop

/* 0x0013B618, 0x1CC bytes. extension_and_user_data(): from the next start code, runs every
 * extension (0x1B5, handler by its 4-bit id, ids above 10 as 0) and skips user data (0x1B2). */
void func_0013B618(u8 *sys)
{
    /* the original copies this table (0x00424590) to the stack */
    static void (*const handlers[11])(u8 *) = {
        func_0013B400,      /* 0 reserved */
        func_0013B1C8,      /* 1 sequence */
        func_0013B9D8,      /* 2 sequence display */
        func_0013B308,      /* 3 quant matrix */
        func_0013BA68,      /* 4 copyright */
        func_0013B3F0,      /* 5 sequence scalable */
        func_0013B400,      /* 6 reserved */
        func_0013BB00,      /* 7 picture display */
        func_0013B410,      /* 8 picture coding */
        func_0013B5F8,      /* 9 picture spatial scalable */
        func_0013B608,      /* 10 picture temporal scalable */
    };
    u32 code;
    u32 id;

    func_0013B988(sys);
    mpeg_next_start_code(sys);
    for (;;) {
        code = func_00139590(sys, 32);
        if (code == 0x1B5) {
            func_0013B980(sys);
            id = func_001394A8(sys, 4);
            if (id > 10)
                id = 0;
            handlers[id](sys);
            func_0013B988(sys);
            mpeg_next_start_code(sys);
        } else if (code == 0x1B2) {
            func_0013B980(sys);
            func_0013B988(sys);
            mpeg_next_start_code(sys);
        } else {
            break;
        }
    }
}

/* 0x0013B7E8, 0x34 bytes. When the IPU is busy (BUSY set, no error), waits for it / refills its
 * input (0x1391C0). */
void func_0013B7E8(u8 *sys)
{
    if ((IPU_CTRL & 0x80004000) == 0x80000000)
        func_001391C0(sys);
}

#pragma push
#pragma tailcall on
/* 0x0013B820, 0x8 bytes, matching. Jump stub to the flushbits routine 0x139620 (skips `n` bits). */
void func_0013B820(u8 *sys, int n)
{
    func_00139620(sys, n);
}
#pragma pop

/* 0x0013B828, 0x154 bytes. Reads headers up to the next picture: sequence headers and GOP
 * headers are parsed on the way; for a picture header asks the time stamp callback for its
 * PTS / DTS and returns the picture coding type. 0 at the sequence end code, -1 when aborted. */
int func_0013B828(u8 *sys)
{
    MpegCbData cb;
    u32 code;

    while (MS_ABORT(sys) == 0) {
        func_0013B988(sys);
        mpeg_next_start_code(sys);
        code = func_001394A8(sys, 32);
        switch (code) {
        case 0x1B3:
            func_0013AD30(sys);
            break;
        case 0x1B7:
            return 0;
        case 0x1B8:
            func_0013AFE0(sys);
            break;
        case 0x100:
            func_0013B080(sys);
            cb.type = 5;
            cb.pts = -1;
            cb.dts = -1;
            func_0013CB60(MS_MPEG(sys), &cb);
            MS_TS_DTS(sys) = cb.dts;
            MS_TS_PTS(sys) = cb.pts;
            return MS_PIC_TYPE(sys);
        default:
            break;
        }
    }
    return -1;
}

#pragma push
#pragma tailcall on
/* 0x0013B980, 0x8 bytes, matching. Skips 32 bits (a start code). */
void func_0013B980(u8 *sys)
{
    func_0013B820(sys, 32);
}
#pragma pop

/* 0x0013B988, 0x50 bytes. Byte-aligns the IPU bit pointer. */
void func_0013B988(u8 *sys)
{
    int n;

    func_0013B7E8(sys);
    n = -(int)(IPU_BP & 7) & 7;
    if (n != 0)
        func_0013B820(sys, n);
}

/* 0x0013B9D8, 0x8C bytes. sequence_display_extension(): keeps matrix_coefficients and the
 * display size. */
void func_0013B9D8(u8 *sys)
{
    func_001394A8(sys, 3);                     /* video_format */
    if (func_001394A8(sys, 1) != 0) {          /* colour_description */
        func_001394A8(sys, 8);                 /* colour_primaries */
        func_001394A8(sys, 8);                 /* transfer_characteristics */
        I32(sys, 0x154) = func_001394A8(sys, 8);   /* matrix_coefficients */
    }
    I32(sys, 0x158) = func_001394A8(sys, 14);  /* display_horizontal_size */
    func_001394A8(sys, 1);                     /* marker */
    I32(sys, 0x15C) = func_001394A8(sys, 14);  /* display_vertical_size */
}

/* 0x0013BA68, 0x94 bytes. copyright_extension(): skipped. */
void func_0013BA68(u8 *sys)
{
    func_001394A8(sys, 1);                     /* copyright_flag */
    func_001394A8(sys, 8);                     /* copyright_identifier */
    func_001394A8(sys, 1);                     /* original_or_copy */
    func_001394A8(sys, 7);                     /* reserved */
    func_001394A8(sys, 1);                     /* marker */
    func_001394A8(sys, 20);                    /* copyright_number_1 */
    func_001394A8(sys, 1);
    func_001394A8(sys, 22);                    /* copyright_number_2 */
    func_001394A8(sys, 1);
    func_001394A8(sys, 22);                    /* copyright_number_3 */
}

/* 0x0013BB00, 0xF4 bytes. picture_display_extension(): 1 to 3 frame centre offsets (count from
 * progressive_sequence, picture structure, repeat_first_field, top_field_first). */
void func_0013BB00(u8 *sys)
{
    int n;
    int i;

    if (MS_PROG_SEQ(sys) != 0) {
        if (MS_RFF(sys) != 0)
            n = MS_TFF(sys) != 0 ? 3 : 2;
        else
            n = 1;
    } else if (MS_PIC_STRUCT(sys) == 3) {
        n = MS_RFF(sys) != 0 ? 3 : 2;
    } else {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        I32(sys, 0x19C + i * 4) = func_001394A8(sys, 16);  /* frame_centre_horizontal_offset */
        func_001394A8(sys, 1);
        I32(sys, 0x1A8 + i * 4) = func_001394A8(sys, 16);  /* frame_centre_vertical_offset */
        func_001394A8(sys, 1);
    }
}

/* 0x0013BBF8, 0xCC bytes. IPU in MPEG-1 mode; sets the decoder's buffer pointers by buffer type:
 * 0 = scratchpad (0x70000000..), 1 = inside the private state (uncached accelerated addresses);
 * other types are an error. */
void func_0013BBF8(u8 *sys)
{
    IPU_CTRL = (IPU_CTRL & ~0x00800000) | 0x00800000;
    if (MS_BUF_TYPE(sys) == 0) {
        U32(sys, 0x830) = 0x70003600;
        U32(sys, 0x5A0) = 0x70000000;
        U32(sys, 0x5A4) = 0x70001800;
        U32(sys, 0x6E0) = 0x70001B00;
        U32(sys, 0x6E4) = 0x70003300;
        U32(sys, 0x820) = 0;
        return;
    }
    if (MS_BUF_TYPE(sys) == 1) {
        U32(sys, 0x830) = (u32)(sys + 0xE80);
        U32(sys, 0x5A4) = ((u32)(sys + 0x880) & 0x0FFFFFFF) | 0x30000000;
        U32(sys, 0x6E4) = ((u32)(sys + 0xB80) & 0x0FFFFFFF) | 0x30000000;
        U32(sys, 0x820) = 0;
        U32(sys, 0x5A0) = 0;
        U32(sys, 0x6E0) = 0;
        return;
    }
    func_001412B0(sys, "Unknown buff type.");
}

/* 0x0013BCC8, 0x238 bytes. sceMpegCreate: clears the work area, puts the private state at its
 * start (4-byte aligned; needs 0x19A0 bytes), sets the allocator over the rest, default stop /
 * restart DMA callbacks, decode modes "all", picture records, then resets. 1, or 0 when the work
 * area is too small or the state is not 64-byte aligned. */
int func_0013BCC8(SceMpeg *mp, void *work, int size)
{
    u8 *sys;
    MpegAlloc *alloc;
    PicSet *set;

    func_0011ED38(work, 0, size);
    sys = (u8 *)(((u32)work + 3) & ~3);
    size -= (u32)sys - (u32)work;
    if (size < 0x19A0) {
        func_001412B0(sys, "The size of work area is too small");
        return 0;
    }
    alloc = MS_ALLOC(sys);
    mp->sys = sys;
    func_0013CEB8(alloc, (u32)(sys + 0x19A0), size - 0x19A0);
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;
    I32(sys, 0x0C8) = 0;
    I32(sys, 0x0CC) = 0;
    I32(sys, 0x0D0) = 0;
    I32(sys, 0x0D4) = 0;
    I32(sys, 0x0D8) = 0;
    I32(sys, 0x0DC) = 0;
    I32(sys, 0x0E0) = 0;
    I32(sys, 0x0E4) = 0;
    MS_FIRST_STRUCT(sys) = 0;
    MS_OUT_BUF(sys) = 0;
    MS_OUT_W(sys) = 0;
    MS_OUT_H(sys) = 0;
    MS_OUT_SIZE(sys) = 0;
    MS_GOP_RESET(sys) = 0;
    MS_PTS_SET_ON(sys) = 0;
    MS_CB(sys, 0)->func = 0;
    MS_CB(sys, 1)->func = 0;
    MS_CB(sys, 4)->func = 0;
    MS_CB(sys, 5)->func = 0;
    MS_CB(sys, 6)->func = 0;
    MS_PTS_SET(sys) = -1;
    MS_CB(sys, 2)->func = func_0013CF78;
    MS_CB(sys, 3)->func = func_0013CFA0;
    U32(sys, 0x060) = func_0013CEF0(sys, alloc, 0x800, 8);
    I32(sys, 0x064) = 0;
    I32(sys, 0x10C) = 0;
    I32(sys, 0x110) = 0;
    I32(sys, 0x114) = 0;
    MS_PTS_INTERP(sys) = 0;
    MS_PTS_RATE(sys) = 0;
    MS_LAST_PTS(sys) = -1;
    MS_FIELDS(sys) = 0;
    MS_PTS_PHASE(sys) = 0;
    MS_FRAME_BASE(sys) = 0;
    MS_DEC_I(sys) = -1;
    MS_DEC_P(sys) = -1;
    MS_DEC_B(sys) = -1;
    MS_MPEG(sys) = mp;
    MS_RGB_OUT(sys) = 1;
    func_0013BBF8(sys);
    func_0013CA08(mp);
    func_0013CC98(mp);
    set = MS_SETS(sys);
    set[0].ref0 = sys + 0x1F8;
    set[0].ref1 = sys + 0x260;
    set[0].bbuf = sys + 0x2C8;
    set[1].ref0 = sys + 0x330;
    set[1].ref1 = sys + 0x398;
    set[1].bbuf = sys + 0x400;
    set[2].ref0 = sys + 0x468;
    set[2].ref1 = sys + 0x4D0;
    set[2].bbuf = sys + 0x538;
    func_0013CED0(alloc);
    MS_TREF_MAX(sys) = -1;
    MS_TREF_BASE(sys) = 0;
    MS_GOP_START(sys) = 0;
    if (((u32)sys & 0x3C) != 0) {
        func_00141308(sys, "internal alignment error. _bstag:%d", (u32)sys & 0x3C);
        return 0;
    }
    return 1;
}

/* 0x0013BF00, 0x100 bytes. Builds a DMA tag list (REF tags of at most 0xFFF40 bytes, the last
 * one REFE, at state +0x1180) over `size` bytes of `data` and starts the to-IPU channel in chain
 * mode on it. */
void func_0013BF00(u8 *sys, u32 data, int size)
{
    u64 *tag;
    u64 *list;
    int n;
    int qwc;
    u64 id;
    int ie;

    list = (u64 *)(((u32)sys + 0x118F) >> 4 << 4);
    tag = list;
    while (size > 0) {
        n = size < 0xFFF41 ? size : 0xFFF40;
        size -= n;
        qwc = (n + 15) / 16;
        id = size != 0 ? 3 : 0;          /* REF, REFE for the last one */
        tag[0] = ((u64)(data & 0x0FFFFFFF) << 32) | (id << 28) | (u32)qwc;
        __asm__ volatile("sync");
        data += n;
        tag += 2;
    }
    func_00128060(0);
    ie = func_00131EA0();
    D4_TADR = (u32)list & 0x0FFFFFFF;
    D4_QWC = 0;
    D4_CHCR = 0x105;
    if (ie != 0)
        func_00131EF0();
}

/* 0x0013C000, 0xC8 bytes. Stops the IPU DMA channels (from / to IPU) and the to-scratchpad
 * channel with the DMA held, clears their counts, resets the IPU and syncs. */
void func_0013C000(u8 *sys)
{
    int ie;

    MS_IPU_BUSY(sys) = 1;
    I32(sys, 0x1C0) = 0;
    ie = func_00131EA0();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = 0;
    D4_CHCR = 0;
    D9_CHCR = 0;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (ie != 0)
        func_00131EF0();
    D3_QWC = 0;
    D4_QWC = 0;
    D9_QWC = 0;
    IPU_CTRL = 0x40000000;               /* RST */
    func_00127670(0, 0);
}

/* 0x0013C0C8, 0x1B4 bytes (case bodies up to 0x0013C238). sceMpegGetPicture core: decodes
 * pictures (as the decode modes allow) until one is output; at the sequence end flushes the
 * last picture and marks the end. 1 = a picture (or the end), -1 = error or aborted. */
int func_0013C0C8(SceMpeg *mp)
{
    u8 *sys = mp->sys;
    int r = 0;
    int type = 1;

    MS_END(sys) = 0;
    if ((MS_OUT_BUF(sys) & 0x3F) != 0) {
        func_00141308(sys, "image buffer needs to be aligned to 64byte boundary(0x%08x)",
                      MS_OUT_BUF(sys));
        return -1;
    }
    if (MS_ABORT(sys) != 0) {
        func_0012AAC8("Need to re-setup libipu since sceMpegGetPicture was aborted\n");
        return -1;
    }
    MS_GOT_PIC(sys) = 0;
    do {
        if (r != -1) {
            do {
                type = func_0013B828(sys);
                if (type < 0)
                    return -1;
            } while (type != 0 && MS_PIC_STRUCT(sys) != MS_FIRST_STRUCT(sys) && MS_MPEG2(sys) != 0);
        }
        switch (type) {                  /* jump table 0x004246F0 */
        case 0:                          /* sequence end */
            func_0013D938(mp);
            MS_END(sys) = 1;
            break;
        case 1:                          /* I picture: new counts */
            MS_CNT_B(sys) = 0;
            MS_CNT_P(sys) = 0;
            MS_CNT_I(sys) = 0;
            r = func_0013CC50(mp, 0, MS_DEC_I(sys));
            MS_CNT_I(sys)++;
            break;
        case 2:                          /* P */
            r = func_0013CC50(mp, MS_CNT_P(sys), MS_DEC_P(sys));
            MS_CNT_P(sys)++;
            break;
        case 3:                          /* B */
        case 4:                          /* D */
            r = func_0013CC50(mp, MS_CNT_B(sys), MS_DEC_B(sys));
            MS_CNT_B(sys)++;
            break;
        }
        if (MS_ABORT(sys) != 0) {
            func_0012AAC8("sceMpegGetPicture is aborted\n");
            return -1;
        }
        if (MS_GOT_PIC(sys) != 0)
            return 1;
    } while (MS_END(sys) == 0);
    return 1;
}

/* 0x0013C280, 0x2B4 bytes. Picks the buffers for the picture about to be decoded: a B picture
 * goes to the B buffers; I / P pictures rotate the references (unless `second`, the second
 * field). The target record gets the header data (time stamps, type, structure, flags, centre
 * offsets, display size). Returns whether the needed reference pictures are there. */
int func_0013C280(u8 *sys, int second)
{
    PicSet *set = MS_SETS(sys);
    int ps = MS_PIC_STRUCT(sys);
    int type = MS_PIC_TYPE(sys);
    int need = ps == 3 ? 2 : 4;
    int ready = 0;
    u8 *rec = 0;
    u8 *other;
    u8 *tmp;
    int k;

    if (type == 3) {
        for (k = 0; k < 3; k++)
            set[k].cur = set[k].bbuf;
        if (MS_CNT_I(sys) + MS_CNT_P(sys) >= need) {
            MS_GOP_RESET(sys) = 0;
            MS_BROKEN_LINK(sys) = 0;
            MS_CLOSED_GOP(sys) = 0;
        }
        if ((MS_GOP_RESET(sys) != 0 || MS_BROKEN_LINK(sys) != 0) && MS_CLOSED_GOP(sys) == 0) {
            /* open GOP after a break: the forward references are gone */
            REC_VALID(set[0].ref0) = 0;
            REC_VALID(set[1].ref0) = 0;
            REC_VALID(set[2].ref0) = 0;
        }
        MS_GOP_RESET(sys) = 0;
        MS_BROKEN_LINK(sys) = 0;
        if (ps == 3) {
            if (REC_VALID(set[0].ref0) == 1 || MS_CLOSED_GOP(sys) != 0)
                ready = REC_VALID(set[0].ref1) == 1;
        } else {
            if ((REC_VALID(set[1].ref0) == 1 && REC_VALID(set[2].ref0) == 1) ||
                MS_CLOSED_GOP(sys) != 0) {
                if (REC_VALID(set[1].ref1) == 1)
                    ready = REC_VALID(set[2].ref1) == 1;
            }
        }
    } else {
        if (second == 0) {
            for (k = 0; k < 3; k++) {
                tmp = set[k].ref1;
                set[k].ref1 = set[k].ref0;
                set[k].ref0 = tmp;
            }
        }
        for (k = 0; k < 3; k++)
            set[k].cur = set[k].ref1;
        if (ps == 3) {
            if (type != 2)
                ready = 1;
            else
                ready = REC_VALID(set[0].ref0) == 1;
        } else {
            other = ps == 1 ? set[2].ref1 : set[1].ref1;
            if (type != 2)
                ready = 1;
            else if (second != 0 && REC_VALID(other) == 1)
                ready = 1;
            else if (REC_VALID(set[1].ref0) == 1 && REC_VALID(set[2].ref0) == 1)
                ready = 1;
        }
    }

    switch (ps) {
    case 1:
        rec = set[1].cur;
        break;
    case 2:
        rec = set[2].cur;
        break;
    case 3:
        rec = set[0].cur;
        break;
    default:
        rec = 0;                         /* (the original then writes through a null pointer) */
        break;
    }
    REC_VALID(rec) = 0;
    REC_PTS(rec) = MS_TS_PTS(sys);
    REC_I(rec, 0x2C) = MS_PIC_TYPE(sys);
    REC_DTS(rec) = MS_TS_DTS(sys);
    REC_I(rec, 0x30) = MS_PIC_STRUCT(sys);
    REC_I(rec, 0x34) = MS_PROG_SEQ(sys);
    REC_I(rec, 0x38) = MS_PROG_FRAME(sys);
    REC_I(rec, 0x3C) = MS_TFF(sys);
    REC_I(rec, 0x40) = MS_RFF(sys);
    for (k = 0; k < 6; k++)              /* frame centre offsets */
        REC_I(rec, 0x44 + k * 4) = I32(sys, 0x19C + k * 4);
    REC_I(rec, 0x5C) = I32(sys, 0x158);  /* display size */
    REC_I(rec, 0x60) = I32(sys, 0x15C);
    return ready;
}

/* 0x0013C538, 0x170 bytes. One frame picture: decoded when `count` is below the decode mode's
 * `limit` (-1 = all), else skipped (no-data callback 1); then the picture to show is output and
 * the counters advance. Returns whether a picture was decoded. */
int func_0013C538(SceMpeg *mp, int count, int limit)
{
    u8 *sys = mp->sys;
    MpegCbData cb;
    int skipped = 0;
    int r;

    if (limit == -1 || count < limit) {
        if (MS_STARTED(sys) == 0) {
            mp->frameCount = 0;
            MS_STARTED(sys) = 1;
        }
        r = 0;
        if (func_0013C280(sys, 0) != 0)
            r = func_0013CDE8(sys) != 0;
    } else {
        r = func_0013C280(sys, 0);
        cb.type = 1;
        func_0013CB60(mp, &cb);
        skipped = 1;
    }
    if (MS_ABORT(sys) != 0)
        return 0;
    func_0013D9F8(sys, MS_PIC_NUM(sys), MS_PICS(sys));
    if (MS_PIC_STRUCT(sys) != 3 && !skipped)
        MS_SECOND(sys) = MS_SECOND(sys) == 0;
    mp->frameCount = MS_PIC_NUM(sys) - MS_FRAME_BASE(sys);
    if (MS_SECOND(sys) == 0) {
        MS_PIC_NUM(sys)++;
        MS_PICS(sys)++;
    }
    return r;
}

/* 0x0013C6A8, 0x1C4 bytes. A field pair: decodes (or skips, see func_0013C538) the first field,
 * reads the next picture header, which must be the other field (else -1), decodes it, outputs
 * the picture to show and advances the counters. The sequence end there flushes and ends. */
int func_0013C6A8(SceMpeg *mp, int count, int limit)
{
    u8 *sys = mp->sys;
    MpegCbData cb;
    int decode = 0;
    int r = 0;
    int expect;

    MS_SECOND(sys) = 0;
    if (limit == -1 || count < limit)
        decode = 1;
    if (MS_STARTED(sys) == 0) {
        mp->frameCount = 0;
        MS_STARTED(sys) = 1;
    }
    if (func_0013C280(sys, 0) != 0 && decode)
        func_0013CDE8(sys);
    if (MS_ABORT(sys) != 0)
        return 0;

    MS_SECOND(sys) = 1;
    if (func_0013B828(sys) == 0) {
        func_0013D938(mp);
        MS_END(sys) = 1;
        return 0;
    }
    expect = MS_FIRST_STRUCT(sys) == 1 ? 2 : 1;
    if (MS_PIC_STRUCT(sys) != expect)
        return -1;
    if (func_0013C280(sys, 1) != 0 && decode) {
        if (func_0013CDE8(sys) != 0)
            r = 1;
    }
    if (MS_ABORT(sys) != 0)
        return 0;

    func_0013D9F8(sys, MS_PIC_NUM(sys), MS_PICS(sys));
    MS_SECOND(sys) = 0;
    mp->frameCount = MS_PIC_NUM(sys) - MS_FRAME_BASE(sys);
    MS_PIC_NUM(sys)++;
    MS_PICS(sys)++;
    if (!decode) {
        cb.type = 1;
        func_0013CB60(mp, &cb);
    }
    return r;
}

/* 0x0013C870, 0xB0 bytes. sceIpuInit-like reset: stops both IPU DMA channels (DMA held), clears
 * their counts, then 0x127750; 1. */
int func_0013C870(void)
{
    int ie;

    ie = func_00131EA0();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = D3_CHCR & ~0x100;
    D4_CHCR = D4_CHCR & ~0x100;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (ie != 0)
        func_00131EF0();
    D3_QWC = 0;
    D4_QWC = 0;
    func_00127750();
    return 1;
}

/* 0x0013C920, 0x8 bytes, matching. sceMpegDelete: nothing to free; 1. */
int func_0013C920(SceMpeg *mp)
{
    return 1;
}

/* 0x0013C928, 0x3C bytes. Not called: starts the IPU input DMA over `size` bytes of `data`
 * (size + 4 rounded up to 16 bytes); 1. */
int func_0013C928(SceMpeg *mp, u32 data, int size)
{
    func_0013BF00(mp->sys, data, ((size + 4 + 15) / 16) * 16);
    return 1;
}

/* 0x0013C968, 0x48 bytes. sceMpegGetPicture: colour-converted output of `mbcount` macroblocks
 * into `rgb32`; then decodes (func_0013C0C8). */
int func_0013C968(SceMpeg *mp, void *rgb32, int mbcount)
{
    u8 *sys = mp->sys;

    MS_RGB_OUT(sys) = 1;
    MS_OUT_BUF(sys) = ((u32)rgb32 & 0x0FFFFFFF) | 0x20000000;
    MS_OUT_SIZE(sys) = mbcount;
    MS_OUT_W(sys) = 0;
    MS_OUT_H(sys) = 0;
    return func_0013C0C8(mp);
}

/* 0x0013C9B0, 0x44 bytes. sceMpegGetPictureRAW8: raw macroblock output of `mbcount` macroblocks
 * into `buf`; then decodes. */
int func_0013C9B0(SceMpeg *mp, void *buf, int mbcount)
{
    u8 *sys = mp->sys;

    MS_OUT_SIZE(sys) = mbcount;
    MS_OUT_BUF(sys) = ((u32)buf & 0x0FFFFFFF) | 0x20000000;
    MS_OUT_W(sys) = 0;
    MS_RGB_OUT(sys) = 0;
    MS_OUT_H(sys) = 0;
    return func_0013C0C8(mp);
}

/* 0x0013C9F8, 0x10 bytes, matching. Not called: sceMpegAbort? (aborts decoding); 1. */
int func_0013C9F8(SceMpeg *mp)
{
    MS_ABORT(mp->sys) = 1;
    return 1;
}

/* 0x0013CA08, 0x7C bytes. sceMpegReset: clears the end / abort / counters, last time stamp, stops
 * the IPU DMA (func_0013C000), MPEG-1 mode until a sequence extension; 1. */
int func_0013CA08(SceMpeg *mp)
{
    u8 *sys = mp->sys;

    MS_ABORT(sys) = 0;
    MS_END(sys) = 0;
    MS_PICS(sys) = 0;
    MS_STARTED(sys) = 0;
    mp->frameCount = 0;
    MS_FRAME_BASE(sys) = 0;
    MS_LAST_PTS(sys) = -1;
    func_0013C000(sys);
    MS_MPEG2(sys) = 0;
    MS_PIC_NUM(sys) = 0;
    IPU_CTRL = (IPU_CTRL & ~0x00800000) | 0x00800000;
    return 1;
}

/* 0x0013CA88, 0xC bytes. sceMpegIsEnd. */
int func_0013CA88(SceMpeg *mp)
{
    return MS_END(mp->sys);
}

/* 0x0013CA98, 0x10 bytes. sceMpegIsRefBuffEmpty: no picture output yet. */
int func_0013CA98(SceMpeg *mp)
{
    return MS_PICS(mp->sys) == 0;
}

/* 0x0013CAA8, 0x14 bytes. sceMpegSetDecodeMode: how many I / P / B pictures to decode per GOP
 * (-1 = all). */
void func_0013CAA8(SceMpeg *mp, int ni, int np, int nb)
{
    u8 *sys = mp->sys;

    MS_DEC_B(sys) = nb;
    MS_DEC_I(sys) = ni;
    MS_DEC_P(sys) = np;
}

/* 0x0013CAC0, 0x20 bytes. Not called: sceMpegGetDecodeMode. */
void func_0013CAC0(SceMpeg *mp, int *ni, int *np, int *nb)
{
    u8 *sys = mp->sys;

    *ni = MS_DEC_I(sys);
    *np = MS_DEC_P(sys);
    *nb = MS_DEC_B(sys);
}

/* 0x0013CAE0, 0x34 bytes. sceMpegAddCallback: registers `func` / `data` (and the caller's $gp)
 * for callback `type`; returns the old function. */
MpegCb func_0013CAE0(SceMpeg *mp, int type, MpegCb func, void *data)
{
    MpegCbEntry *e = MS_CB(mp->sys, type);
    MpegCb old;

    old = e->func;
    e->func = func;
    e->data = data;
    e->gp = mpeg_get_gp();
    return old;
}

/* 0x0013CB18, 0x34 bytes. Sets the buffer type (0 scratchpad, 1 main memory) and the buffer
 * pointers; 1, or -1 for another type. */
int func_0013CB18(SceMpeg *mp, u32 type)
{
    if (type < 2) {
        MS_BUF_TYPE(mp->sys) = type;
        func_0013BBF8(mp->sys);
        return 1;
    }
    return -1;
}

/* 0x0013CB50, 0xC bytes. Not called: the buffer type. */
int func_0013CB50(SceMpeg *mp)
{
    return MS_BUF_TYPE(mp->sys);
}

/* 0x0013CB60, 0x78 bytes. Calls the callback registered for cb->type (with its $gp); its value,
 * 0 when none. */
int func_0013CB60(SceMpeg *mp, MpegCbData *cb)
{
    MpegCbEntry *e;
    u32 saved;
    int r = 0;

    if (mp != 0 && mp->sys != 0) {
        e = MS_CB(mp->sys, cb->type);
        if (e->func != 0) {
            saved = mpeg_get_gp();
            mpeg_set_gp(e->gp);
            r = e->func(mp, cb, e->data);
            mpeg_set_gp(saved);
        }
    }
    return r;
}

/* 0x0013CBD8, 0x74 bytes. Calls callback 1 (no data / skipped picture?); 1. */
int func_0013CBD8(SceMpeg *mp)
{
    MpegCbData cb;
    MpegCbEntry *e;
    u32 saved;

    cb.type = 1;
    if (mp != 0 && mp->sys != 0) {
        e = MS_CB(mp->sys, 1);
        if (e->func != 0) {
            saved = mpeg_get_gp();
            mpeg_set_gp(e->gp);
            e->func(mp, &cb, e->data);
            mpeg_set_gp(saved);
        }
    }
    return 1;
}

/* 0x0013CC50, 0x44 bytes. Decodes one picture: frame pictures by func_0013C538, field pairs by
 * func_0013C6A8. */
int func_0013CC50(SceMpeg *mp, int count, int limit)
{
    if (MS_PIC_STRUCT(mp->sys) == 3)
        return func_0013C538(mp, count, limit);
    return func_0013C6A8(mp, count, limit);
}

/* 0x0013CC98, 0x54 bytes. Marks every reference / current picture record empty; 1. */
int func_0013CC98(SceMpeg *mp)
{
    u8 *sys = mp->sys;
    PicSet *set = MS_SETS(sys);

    if (set[0].ref0 != 0)
        REC_VALID(set[0].ref0) = 0;
    if (set[1].ref0 != 0)
        REC_VALID(set[1].ref0) = 0;
    if (set[2].ref0 != 0)
        REC_VALID(set[2].ref0) = 0;
    if (set[0].ref1 != 0)
        REC_VALID(set[0].ref1) = 0;
    if (set[1].ref1 != 0)
        REC_VALID(set[1].ref1) = 0;
    if (set[2].ref1 != 0)
        REC_VALID(set[2].ref1) = 0;
    return 1;
}

/* 0x0013CCF0, 0x50 bytes. sceMpegGetPictureRAW8xy: raw output into a `w` x `h` macroblock
 * buffer; then decodes. */
int func_0013CCF0(SceMpeg *mp, void *buf, int w, int h)
{
    u8 *sys = mp->sys;

    MS_OUT_H(sys) = h << 4;
    MS_OUT_BUF(sys) = ((u32)buf & 0x0FFFFFFF) | 0x20000000;
    MS_OUT_SIZE(sys) = w * h;
    MS_OUT_W(sys) = w << 4;
    MS_RGB_OUT(sys) = 0;
    return func_0013C0C8(mp);
}

/* 0x0013CD40, 0x18 bytes. Not called: turns time stamp interpolation on with `rate`; 1. */
int func_0013CD40(SceMpeg *mp, s64 rate)
{
    MS_PTS_RATE(mp->sys) = rate;
    MS_PTS_INTERP(mp->sys) = 1;
    return 1;
}

/* 0x0013CD58, 0x14 bytes. Not called: turns time stamp interpolation off; 1. */
int func_0013CD58(SceMpeg *mp)
{
    MS_PTS_RATE(mp->sys) = 0;
    MS_PTS_INTERP(mp->sys) = 0;
    return 1;
}

/* 0x0013CD70, 0x10 bytes, matching. Not called: sets the output buffer address; 1. */
int func_0013CD70(SceMpeg *mp, u32 buf)
{
    MS_OUT_BUF(mp->sys) = buf;
    return 1;
}

/* 0x0013CD80, 0xC bytes. Not called: display horizontal size of the last picture. */
int func_0013CD80(SceMpeg *mp)
{
    return I32(mp->sys, 0x0E0);
}

/* 0x0013CD90, 0xC bytes. Not called: display vertical size of the last picture. */
int func_0013CD90(SceMpeg *mp)
{
    return I32(mp->sys, 0x0E4);
}

/* 0x0013CDA0, 0xC bytes, matching. Not called: the frame centre offsets of the last picture (6 ints). */
int *func_0013CDA0(SceMpeg *mp)
{
    return (int *)(mp->sys + 0x0C8);
}

/* 0x0013CDB0, 0xC bytes, matching. Not called: same as func_0013CDA0. */
int *func_0013CDB0(SceMpeg *mp)
{
    return (int *)(mp->sys + 0x0C8);
}

/* 0x0013CDC0, 0x10 bytes, matching. Not called: sets the +0xFC flag, returns its old value. */
int func_0013CDC0(SceMpeg *mp, int v)
{
    int old = MS_GOP_RESET(mp->sys);

    MS_GOP_RESET(mp->sys) = v;
    return old;
}

/* 0x0013CDD0, 0x18 bytes. Not called: forces the time stamp of a coming picture; 1. */
int func_0013CDD0(SceMpeg *mp, s64 pts)
{
    MS_PTS_SET_ON(mp->sys) = 1;
    MS_PTS_SET(mp->sys) = pts;
    return 1;
}

/* 0x0013CDE8, 0xCC bytes. Decodes the picture data into the current record of its structure
 * (a frame while a second field is due, or an unknown structure, is reported); marks the record
 * valid when the decode succeeded. Returns the decoder's value. */
int func_0013CDE8(u8 *sys)
{
    u8 *rec;
    int r;

    if (MS_PIC_STRUCT(sys) == 3 && MS_SECOND(sys) != 0) {
        func_001412B0(sys, "odd number of field pictures");
        MS_SECOND(sys) = 0;
    }
    switch (MS_PIC_STRUCT(sys)) {
    case 1:
        rec = MS_SETS(sys)[1].cur;
        break;
    case 2:
        rec = MS_SETS(sys)[2].cur;
        break;
    case 3:
        rec = MS_SETS(sys)[0].cur;
        break;
    default:
        rec = MS_SETS(sys)[0].cur;
        func_001412B0(sys, "unknown picture sutructure");
        break;
    }
    r = func_00137FB8(sys);
    if (r != 0)
        REC_VALID(rec) = 1;
    return r;
}

/* 0x0013CEB8, 0x14 bytes, matching. Sets an allocator over `size` bytes at `base`. */
void func_0013CEB8(MpegAlloc *a, u32 base, u32 size)
{
    a->mark = base;
    a->size = size;
    a->base = base;
    a->cur = base;
}

/* 0x0013CED0, 0xC bytes. Remembers the allocator position. */
void func_0013CED0(MpegAlloc *a)
{
    a->mark = a->cur;
}

/* 0x0013CEE0, 0xC bytes. Goes back to the remembered allocator position. */
void func_0013CEE0(MpegAlloc *a)
{
    a->cur = a->mark;
}

/* 0x0013CEF0, 0x6C bytes. Takes `size` bytes aligned to `align` from the allocator; the address,
 * or 0 (with an error) when the work area is too small. */
u32 func_0013CEF0(u8 *sys, MpegAlloc *a, int size, u32 align)
{
    u32 p;

    p = (a->cur + align - 1) / align * align;
    if (a->base + a->size < p + size) {
        func_001412B0(sys, "work area size is too small");
        return 0;
    }
    a->cur = p + size;
    return p;
}

/* 0x0013CF60, 0x18 bytes. Not called: the bytes left in the allocator. */
u32 func_0013CF60(MpegAlloc *a)
{
    return a->base + a->size - a->cur;
}

/* 0x0013CF78, 0x24 bytes. Default stop DMA callback (2): stops the IPU DMA (sceIpuStopDMA on the
 * environment at state +0x68); 1. */
int func_0013CF78(SceMpeg *mp, MpegCbData *cb, void *data)
{
    func_00127438((u32 *)(mp->sys + 0x68));
    return 1;
}

/* 0x0013CFA0, 0x24 bytes. Default restart DMA callback (3): sceIpuRestartDMA; 1. */
int func_0013CFA0(SceMpeg *mp, MpegCbData *cb, void *data)
{
    func_00127520((u32 *)(mp->sys + 0x68));
    return 1;
}

/* 0x0013CFC8, 0x290 bytes. Raw output of a decoded picture: copies it macroblock row by row
 * (0x180 bytes per macroblock) through the scratchpad (to-SPR then from-SPR DMA, waiting for
 * each) into the output buffer; field pictures in a sized buffer go to every other row, the
 * second pass starting OUT_SIZE * 0xC0 bytes further. */
void func_0013CFC8(u8 *sys, u8 *rec)
{
    u32 src = REC_DATA(rec) & 0x0FFFFFFF;
    u32 dst = MS_OUT_BUF(sys) & 0x0FFFFFFF;
    u32 d;
    int src_step;
    int dst_step;
    int qwc;
    int passes;
    int pass;
    int row;
    int ie;

    if (MS_PIC_STRUCT(sys) != 3 && MS_OUT_H(sys) != 0) {
        dst_step = (MS_OUT_H(sys) >> 4) * 0xC0;
        src_step = (REC_MBW(rec) >> 1) * 0x180;
        passes = 2;
    } else {
        src_step = REC_MBW(rec) * 0x180;
        dst_step = MS_OUT_H(sys) != 0 ? (MS_OUT_H(sys) >> 4) * 0x180 : src_step;
        passes = 1;
    }
    qwc = src_step >> 4;
    for (pass = 0; pass < passes; pass++) {
        d = dst;
        for (row = 0; row < REC_MBH(rec); row++) {
            ie = func_00131EA0();
            D9_SADR = 0;
            D9_MADR = src;
            D9_QWC = qwc;
            D9_CHCR = 0x101;
            if (ie != 0)
                func_00131EF0();
            src += src_step;
            while ((D9_CHCR & 0x100) != 0)
                ;
            ie = func_00131EA0();
            D8_SADR = 0;
            D8_MADR = d;
            D8_QWC = qwc;
            D8_CHCR = 0x100;
            if (ie != 0)
                func_00131EF0();
            while ((D8_CHCR & 0x100) != 0)
                ;
            while (D8_QWC != 0)
                ;
            d += dst_step;
        }
        dst += MS_OUT_SIZE(sys) * 0xC0;
    }
}

/* 0x0013D258, 0x2C0 bytes. Outputs picture record `rec`: time stamp into sceMpeg (taken from the
 * stream, interpolated from the last one when missing and interpolation is on, or forced), DTS
 * and flags, fields shown, display size and centre offsets; checks the output buffer size, then
 * copies the picture (colour conversion or raw) and marks that a picture was output. */
void func_0013D258(u8 *sys, u8 *rec)
{
    /* fields shown per picture, by (pseq << 3 | pfrm << 2 | tff << 1 | rff), table 0x00405280 */
    static const u32 fields_shown[16] = { 2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6 };
    SceMpeg *mp = MS_MPEG(sys);
    char msg[256];
    s64 fields;
    s64 q;
    int odd;
    int carry;
    int ok;

    if (MS_PTS_INTERP(sys) == 0) {
        mp->pts = REC_PTS(rec);
    } else if (REC_PTS(rec) >= 0 || MS_LAST_PTS(sys) < 0) {
        mp->pts = REC_PTS(rec);
    } else {
        /* no time stamp: last one + rate * fields / 2 (odd halves alternate) */
        fields = (s64)(int)MS_FIELDS(sys);
        odd = (int)fields & 1;
        carry = odd & MS_PTS_PHASE(sys) & 1 & ((int)MS_PTS_RATE(sys) & 1);
        q = MS_PTS_RATE(sys) * fields;   /* __muldi3 (0x122C80) */
        mp->pts = (s64)(MS_LAST_PTS(sys) + (int)(q >> 1) + carry);
        if ((odd & MS_PTS_RATE(sys)) != 0)
            MS_PTS_PHASE(sys)++;
    }
    if (MS_PTS_SET_ON(sys) == 2 && MS_PTS_SET(sys) >= 0) {
        mp->pts = MS_PTS_SET(sys);
        MS_PTS_SET_ON(sys) = 0;
        MS_PTS_SET(sys) = -1;
    }
    mp->dts = REC_DTS(rec);
    mp->flags = (u64)(s64)REC_I(rec, 0x2C) | ((s64)REC_I(rec, 0x30) << 3) |
                ((s64)REC_I(rec, 0x40) << 5) | ((s64)REC_I(rec, 0x3C) << 6) |
                ((s64)REC_I(rec, 0x38) << 7) | ((s64)REC_I(rec, 0x34) << 8);
    MS_LAST_PTS(sys) = (int)mp->pts;
    MS_FIELDS(sys) = fields_shown[(int)(mp->flags >> 5) & 0xF];
    I32(sys, 0x0E0) = REC_I(rec, 0x5C);
    I32(sys, 0x0E4) = REC_I(rec, 0x60);
    I32(sys, 0x0C8) = REC_I(rec, 0x44);
    I32(sys, 0x0CC) = REC_I(rec, 0x48);
    I32(sys, 0x0D0) = REC_I(rec, 0x4C);
    I32(sys, 0x0D4) = REC_I(rec, 0x50);
    I32(sys, 0x0D8) = REC_I(rec, 0x54);
    I32(sys, 0x0DC) = REC_I(rec, 0x58);

    if (MS_OUT_H(sys) != 0)
        ok = MS_OUT_W(sys) >= REC_W(rec) && MS_OUT_H(sys) >= REC_H(rec);
    else
        ok = MS_OUT_SIZE(sys) >= REC_MBH(rec) * REC_MBW(rec);
    if (!ok) {
        func_0012AA10(msg, 0x100, "Too small buffer size for %dx%d picture\n", REC_W(rec), REC_H(rec));
        func_001412B0(sys, msg);
        return;
    }
    if (REC_VALID(rec) == 1) {
        if (MS_RGB_OUT(sys) != 0)
            func_0013DC48(sys, rec);
        else
            func_0013CFC8(sys, rec);
        if (MS_STARTED(sys) != 2) {
            MS_STARTED(sys) = 2;
            MS_FRAME_BASE(sys) = MS_PIC_NUM(sys);
        }
        MS_GOT_PIC(sys) = 1;
    }
}

#endif /* SW2E_PC */
