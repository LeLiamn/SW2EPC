/*
 * mpeg_player.c - Sony's MPEG movie player (PSS streams: disc or host file streaming, demux, IPU
 * input DMA ring, SPU ADPCM / AC-3 sound sent to the IOP), 0x00107578-0x00109C54.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/movie_player.c).
 *
 * The game fills the parameter block at 0x00400C78 (src/movie.c) and calls func_00107578. The
 * player allocates one work area (pointer at 0x0045CC08): picture buffers, a 32 KB read ring at
 * +0x1100, the decoder object at +0x91158 (its IPU input ring at +0x911A0) and two sound
 * streams at +0x91210 (sub-stream 0xA1, ADPCM) and +0x91268 (AC-3). The decoding itself runs in
 * a thread of its own (0x0010A3C0); this thread reads the disc, demultiplexes and feeds the IOP.
 * Field names are hypotheses.
 */

#define SW2E_FILE_MPEG_PLAYER_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* ---- hardware registers ---- */
#define IPU_CMD    (*(volatile u32 *)0x10002000)
#define IPU_CTRL   (*(volatile u32 *)0x10002010)
#define IPU_BP     (*(volatile u32 *)0x10002020)
#define D3_CHCR    (*(volatile u32 *)0x1000B000)    /* from IPU */
#define D3_MADR    (*(volatile u32 *)0x1000B010)
#define D3_QWC     (*(volatile u32 *)0x1000B020)
#define D4_CHCR    (*(volatile u32 *)0x1000B400)    /* to IPU */
#define D4_MADR    (*(volatile u32 *)0x1000B410)
#define D4_QWC     (*(volatile u32 *)0x1000B420)
#define D4_TADR    (*(volatile u32 *)0x1000B430)
#define D_CTRL     (*(volatile u32 *)0x1000E000)
#define D_STAT     (*(volatile u32 *)0x1000E010)
#define D_ENABLER  (*(volatile u32 *)0x1000F520)
#define D_ENABLEW  (*(volatile u32 *)0x1000F590)

#define PHYS(a)     ((u32)(a) & 0x0FFFFFFF)
#define UNCACHED(a) ((u8 *)(PHYS(a) | 0x20000000))

/* ---- the parameter block (src/movie.c g_00400C78) ---- */
#define PARAM          ((u8 *)0x00400C78)
#define P32(off)       (*(int *)(PARAM + (off)))
#define P_WIDTH        (*(u32 *)(PARAM + 0x00))
#define P_HEIGHT       (*(u32 *)(PARAM + 0x04))
#define P_WIDTH2       (*(u32 *)(PARAM + 0x14))
#define P_HEIGHT2      (*(u32 *)(PARAM + 0x18))
#define P_TRYCOUNT     (PARAM[0x1C])           /* CD read retries */
#define P_SECTORS      (PARAM[0x1D])           /* stream buffer, in 2 KB sectors x 16 */
#define P_PRIORITY     (PARAM[0x1E])           /* thread priority */
#define P_VOLUME       (*(float *)(PARAM + 0x20))
#define P_CB_BEGIN     ((void (*)(int *))P32(0x24))
#define P_CB_END       ((void (*)(int))P32(0x28))
#define P_CB_STOP      ((int (*)(void))P32(0x30))
#define P_CB_ALLOC     ((void *(*)(int, u32))P32(0x3C))
#define P_CB_FREE      ((void (*)(void *))P32(0x40))
#define P_VIDEO_ID     P32(0x48)               /* stream ids given to the demuxer */
#define P_ADPCM_ID     P32(0x4C)
#define P_AC3_ID       (*(u32 *)(PARAM + 0x50)) /* > 0xFFFF: no AC-3 stream */
#define P_AC3_SIZE     P32(0x54)
#define P_FIELD        P32(0x58)

/* ---- the player's small data (gp) ---- */
#define G_WORK         (*(u8 **)0x0045CC08)    /* the work area */
#define G_OPENED       (*(int *)0x0045CC0C)    /* bit 0: sound opened, bit 1: AC-3 opened */
#define G_AC3_A        (*(int *)0x0045CC10)    /* AC-3 output opened in advance (func_00107628) */
#define G_AC3_B        (*(int *)0x0045CC14)
#define G_AC3_SIZE     (*(int *)0x0045CC18)
#define G_SOURCE       (*(int *)0x0045CC1C)    /* 1: host file stream, 2: CD stream */

/* ---- the work area ---- */
#define W              G_WORK
#define W32(off)       (*(int *)(W + (off)))
#define W_RING         ((Ring *)(W + 0x1100))
#define W_MPEG         (W + 0x91158)
#define W_ADPCM        ((AudioStream *)(W + 0x91210))
#define W_AC3          ((AudioStream *)(W + 0x91268))
#define WORK_CLEAR     0x91300                 /* the part cleared at start */

/* The 32 KB read ring (work +0x1100). */
typedef struct {
    u8 data[0x8000];
    int pos;            /* +0x8000 write position */
    int count;          /* +0x8004 bytes held */
    int size;           /* +0x8008 */
} Ring;

/* A sound stream being sent to the IOP (0x58 bytes). */
typedef struct {
    int state;          /* 0: reading the header, 1: header read, 2: playing */
    int kind;           /* 1: SPU ADPCM (SShd/SSbd), 2: AC-3 */
    u8 header[40];      /* +0x08 the stream header (rate? at +12, +20 a value for the IOP, +36 a size) */
    int got;            /* +0x30 header bytes read */
    u8 *buf;            /* +0x34 EE ring */
    int wpos;           /* +0x38 */
    int fill;           /* +0x3C */
    int size;           /* +0x40 */
    int total;          /* +0x44 */
    u32 iop;            /* +0x48 IOP buffer address (0: stream off) */
    int iop_size;       /* +0x4C */
    int iop_pos;        /* +0x50 */
    int sent;           /* +0x54 */
} AudioStream;

/* The IPU input ring (decoder object +0x48): n chunks of 2 KB sent by a DMA tag chain. */
typedef struct {
    u8 *buf;            /* +0x00 */
    u8 *tags;           /* +0x04 one tag per chunk (uncached), then a NEXT back to the start */
    int n;              /* +0x08 chunks */
    int rd;             /* +0x0C first chunk not yet taken by the DMA */
    int filled;         /* +0x10 chunks filled */
    int partial;        /* +0x14 bytes written in the chunk being filled */
    int size;           /* +0x18 n * 2048 */
    u32 d4_madr, d4_tadr, d4_qwc, d4_chcr;      /* +0x1C saved by func_001096F0 */
    u32 d3_madr, d3_qwc, d3_chcr;               /* +0x2C */
    u32 ipu_bp, ipu_ctrl;                       /* +0x38 */
    int sema;           /* +0x40 */
    int running;        /* +0x44 */
    u64 total;          /* +0x48 bytes written */
    u8 *ts;             /* +0x50 time stamp table (0x18-byte entries) */
    int ts_count;       /* +0x54 */
    int ts_a, ts_b;     /* +0x58 */
} IpuIn;

/* ee_sema_t / ee_thread_t */
typedef struct {
    int count, max_count, init_count, wait_threads;
    u32 attr, option;
} MpegSemaParam;
typedef struct {
    int status;
    void (*entry)(void *);
    void *stack;
    int stack_size;
    void *gp;
    int priority;
    int current_priority;
    u32 attr;
    u32 option;
} MpegThreadParam;

/* sceSifDmaData */
typedef struct {
    u32 data;
    u32 addr;
    int size;
    int mode;
} MpegSifDma;

/* ---- kernel ---- */
int CreateSema(MpegSemaParam *p);
int DeleteSema(int sema);
int SignalSema(int sema);
int WaitSema(int sema);
int CreateThread(MpegThreadParam *p);
int DeleteThread(int thread);
int TerminateThread(int thread);
int RotateThreadReadyQueue(int priority);
void func_00128060(int mode);                       /* FlushCache */
u32 func_001281A0(MpegSifDma *dma, int count);      /* sceSifSetDma */
int func_00128180(u32 id);                          /* sceSifDmaStat */
int func_00128F20(int thread, void *arg);           /* StartThread */
int func_001288C0(int cause);                       /* vblank interrupt on? (returns the old state) */
int func_00128928(int cause);                       /* vblank interrupt off? */
int func_00131EA0(void);                            /* DIntr? */
int func_00131EF0(void);                            /* EIntr? */
int func_00126558(int mode);                        /* sceGsSyncV */

/* ---- libc / IOP heap ---- */
void *func_0011DD80(int align, u32 size);           /* memalign */
void func_0011E008(void *p);                        /* free */
void func_0011EB80(void *to, const void *from, u32 size);  /* memcpy */
void func_0011ED38(void *to, int value, u32 size);  /* memset */
int func_0012D168(const char *path, int mode);      /* open */
int func_0012D3F8(int fd);                          /* close */
int func_0012D570(int fd, int offset, int whence);  /* lseek */
u32 func_00130118(u32 size);                        /* sceSifAllocIopHeap */
int func_00130280(u32 iop_addr);                    /* sceSifFreeIopHeap */

/* ---- libcdvd ---- */
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
} MpegCdFile;
int func_001197A0(MpegCdFile *file, const char *name);     /* sceCdSearchFile */
int func_001199B0(int mode);                        /* sceCdSync? */
int func_0011A1C8(int mode);                        /* sceCdDiskReady (2: ready) */
int func_0011A720(void);                            /* a CD reset/standby? */
int func_0011AA18(u32 bufmax, u32 bankmax, u32 iop_buf);   /* sceCdStInit */
int func_0011AA48(u32 lsn, u8 *mode);               /* sceCdStStart */
int func_0011AAE0(void);                            /* sceCdStStop */
int func_0011AB18(u32 sectors, u8 *buf, u32 mode, int *err);   /* sceCdStRead */

/* ---- the IOP sound / host stream side (same library, RPC wrappers) ---- */
int func_0010B088(int a);
int func_0010B0D8(void);
int func_0010B198(int (*handler)(int), int arg);    /* adds a vblank handler */
int func_0010B268(int id);                          /* removes it */
int func_0010BD90(int a);
int func_0010C748(u32 bufmax, u32 bankmax, u32 iop_buf);   /* host file stream init */
int func_0010C7D8(void);                            /* host file stream stop */
int func_0010C820(u32 path, int a);                 /* host file stream start (0: done) */
int func_0010C8C0(u32 sectors, u8 *buf, u32 mode, int *err);   /* host file stream read */
int func_0010C978(u32 sectors);
int func_0010CAF8(int a);
int func_0010CB58(int *iop_buf, int *iop_size);     /* opens the ADPCM output (0: done) */
int func_0010CBD0(void);                            /* closes it */
int func_0010CC18(u32 value, int a);                /* starts the ADPCM voice (volume?, header +20) */
int func_0010CC98(void);
int func_0010CCE0(void);
int func_0010CD28(int pos);
int func_0010CD98(int a, int *iop_buf, int *iop_size);     /* opens the AC-3 output (0: done) */
int func_0010CE38(void);                            /* closes it */
u32 func_0010CE80(void);                            /* AC-3 data held by the IOP? */
int func_0010CEC8(void);
int func_0010CF10(void);
int func_0010CF58(int pos);

/* ---- the decoder (same library) ---- */
void func_0010A050(u8 *mp, int buf, int size, u8 *a, u8 *b, int nb, u8 *c, int nc);   /* sceMpegCreate? */
int func_0010A168(u8 *mp, int kind, int id, int (*cb)(u8 *, u8 *, Ring *), Ring *ring);
                                                    /* adds a stream callback */
void func_0010A188(u8 *mp, u8 **p1, int *n1, u8 **p2, int *n2);   /* IPU input spans */
void func_0010A1A0(u8 *mp, int n);                  /* IPU input written */
int func_0010A1C0(u8 *mp);                          /* sceMpegDelete? */
int func_0010A1F8(u8 *mp);                          /* stops decoding */
int func_0010A208(u8 *mp);                          /* decoder state (3: ended) */
int func_0010A220(u8 *mp, u64 pts, u64 dts, u8 *at);   /* adds a time stamp */
int func_0010A2A8(u8 *mp);
int func_0010A378(u8 *mp);
int func_0010AA98(u8 *a, u8 *b, u8 *c, int d);
int func_0010AAE8(u8 *a);                           /* first picture ready? */
void func_0010A3C0(void *mp);                       /* the decoding thread */
int func_0010AF70(int cause);                       /* its vblank handler */
u32 func_00140B60(u8 *mp, u8 *data, int size, Ring *ring, int ring_size);   /* demultiplexes */
void func_0013C870(void);                           /* sceIpuInit? */

/* ---- this file ---- */
int func_00107578(u8 *data, u32 size, int field, int *arg);
int func_00107628(void);
int func_00107670(void);
int func_001076B8(void);
void func_001076F0(void);
int func_00107728(int unused, u8 *mp, Ring *ring, int size);
void func_00107B28(void);
void func_00107B48(u32 sectors);
int func_00107B90(u8 *data, u32 size, int field, int *arg);
void func_00108438(void);
int func_00108600(u8 *mp, u8 *cb, Ring *ring);
int func_00108718(u8 *mp, u8 *cb, Ring *ring);
int func_001087F8(u8 *mp, u8 *cb, Ring *ring);
int func_001088D8(u8 *d1, int n1, u8 *d2, int n2, u8 *s1, int l1, u8 *s2, int l2);
void func_00108A08(Ring *r);
int func_00108A38(Ring *r, u8 **out);
void func_00108A78(Ring *r, int n);
int func_00108AE0(Ring *r, u8 **out);
void func_00108B40(Ring *r, int n);
int func_00108B70(AudioStream *a, int kind, u8 *buf, int size, u32 iop, int iop_size);
int func_00108BA8(AudioStream *a);
void func_00108BB0(AudioStream *a);
void func_00108C10(AudioStream *a);
void func_00108C90(AudioStream *a, u8 **p1, int *n1, u8 **p2, int *n2);
void func_00108D50(AudioStream *a, int n);
int func_00108E78(AudioStream *a);
int func_00108EA0(AudioStream *a);
int func_00109050(u32 iop_addr, u8 *data, int size);
int func_001090C0(IpuIn *s, u32 addr);
void func_00109100(u32 chcr);
void func_00109168(u32 chcr);
void func_001091D0(u8 *tag, u32 addr, u32 id, u32 qwc);
int func_001091F8(IpuIn *s, u8 *buf, u8 *tags, int n, u8 *ts, int ts_count);
int func_00109270(IpuIn *s);
void func_001093B0(IpuIn *s, u8 **p1, int *n1, u8 **p2, int *n2);
void func_001094A0(IpuIn *s, int n);
int func_001094F0(IpuIn *s);
int func_001096F0(IpuIn *s);
int func_001097F8(IpuIn *s);
int func_00109B20(IpuIn *s);
int func_00109B78(IpuIn *s);
int func_00109BB8(IpuIn *s);
void func_00109C08(IpuIn *s);

/* 0x00107578, 0xAC bytes. Plays a movie: `data` is a file name when `size` is 0 (see
 * func_00107B90), else the first sector of `size` bytes on the disc. Opens, calls the begin
 * callback, runs the read loop, calls the end callback with its result, closes; the result. */
int func_00107578(u8 *data, u32 size, int field, int *arg)
{
    int r;

    r = func_00107B90(data, size, field, arg);
    if (r == 0) {
        if (P32(0x24) != 0)
            P_CB_BEGIN(arg);
        r = func_00107728(0, W_MPEG, W_RING, W32(0x912CC));
        if (P32(0x28) != 0)
            P_CB_END(r);
    }
    func_00108438();
    return r;
}

/* 0x00107628, 0x44 bytes. Opens the AC-3 output in advance (kept for the next movies); its
 * size from the parameter block, or -1. */
int func_00107628(void)
{
    if (G_AC3_A != 0)
        return -1;
    if (func_0010CD98(0x20, &G_AC3_A, &G_AC3_B) != 0)
        return -1;
    G_AC3_SIZE = P_AC3_SIZE;
    return G_AC3_SIZE;
}

/* 0x00107670, 0x34 bytes. Closes the AC-3 output opened by func_00107628; its size, or -1. */
int func_00107670(void)
{
    if (G_AC3_A == 0)
        return -1;
    func_0010CE38();
    G_AC3_B = 0;
    G_AC3_A = 0;
    return G_AC3_SIZE;
}

/* 0x001076B8, 0x34 bytes. The stop test: the stop callback's value when positive, else 0. */
int func_001076B8(void)
{
    int r;

    if (P32(0x30) == 0)
        return 0;
    r = P_CB_STOP();
    if (r < 1)
        return 0;
    return r;
}

/* 0x001076F0, 0x34 bytes. A short busy wait (0x10000 rounds of nops). */
void func_001076F0(void)
{
    volatile int i;

    for (i = 0xFFFF; ; i--) {
        __asm__ volatile("nop");
        if (i == 0)
            break;
    }
}

/* 0x00107728, 0x3FC bytes. The read loop: fills the read ring from the stream (16 sectors at
 * a time, restarting the CD stream after a read error), demultiplexes it, sends the sound to
 * the IOP, and starts the sound once both streams are primed and the first picture is ready
 * (waiting for the AC-3 output's buffer first). Ends when the data is used up or the decoder
 * ends, or when the stop callback answers. The stop value, else -1 after a read error, else 0. */
int func_00107728(int unused, u8 *mp, Ring *ring, int size)
{
    int left = size;            /* bytes still to read */
    int todo = size;            /* bytes still to demultiplex */
    int result = 0;
    int started = 0;
    int err = 0;
    int n, k;
    u32 used;
    u8 *wp, *rp;

    while (todo >= 5 && func_0010A208(mp) != 3) {
        if (result == 0 && started != 0) {
            result = func_001076B8();
            if (result != 0)
                goto stopped;
        }
        n = func_00108A38(ring, &wp);
        if (left > 0 && n > 0x7FFF) {
            if (G_SOURCE == 1) {
                k = func_0010C8C0(0x10, wp, 1, &err);
            } else {
                k = func_0011AB18(0x10, wp, 1, &err);
                if (err != 0) {
                    /* restart the CD stream where it was */
                    while (func_0011AAE0() == 0)
                        ;
                    while (func_0011A1C8(1) != 2) {
                        result = func_001076B8();
                        if (result != 0)
                            goto stopped;
                        func_001076F0();
                    }
                    do {
                        k = 0;
                    } while (func_0011AA48(W32(0x912E4), W + 0x912DC) == 0);
                }
                W32(0x912E4) += k;
            }
            left -= k * 0x800;
            func_00108A78(ring, k * 0x800);
        }
        func_00107B28();
        n = func_00108AE0(ring, &rp);
        if (n > 0) {
            used = func_00140B60(mp, rp, n, ring, ring->size);
            todo -= used;
            func_00108B40(ring, used);
        }
        func_00108EA0(W_ADPCM);
        func_00108EA0(W_AC3);
        if (started == 0 && func_00108E78(W_ADPCM) != 0 && func_00108E78(W_AC3) != 0
            && func_0010AAE8(W + 0x91144) != 0) {
            if (W32(0x912B0) != 0) {
                while (func_0010CE80() < (u32)(G_AC3_SIZE + 0x1F) >> 5) {
                    result = func_001076B8();
                    if (result != 0)
                        goto stopped;
                    func_00126558(0);
                }
            }
            func_0010B088(1);
            started = 1;
            func_00108BB0(W_ADPCM);
            func_00108BB0(W_AC3);
        }
    }
    /* let the decoder finish what it holds */
    while (func_0010A2A8(mp) == 0)
        func_00107B28();
    while (func_0010A378(mp) == 0 && func_0010A208(mp) != 3)
        func_00107B28();
    goto end;

stopped:
    func_0010A1F8(W_MPEG);
end:
    func_0010CAF8(1);
    func_0010BD90(1);
    func_0010B0D8();
    func_00108C10(W_ADPCM);
    func_00108C10(W_AC3);
    if (W32(0x912E8) != 0)
        err = -1;
    if (result != 0)
        return result;
    return err != 0 ? -1 : 0;
}

/* 0x00107B28, 0x1C bytes. Lets the other threads of the player's priority run. */
void func_00107B28(void)
{
    RotateThreadReadyQueue(P_PRIORITY);
}

/* 0x00107B48, 0x44 bytes. For a host file stream: asks for `sectors` (at most the buffer). */
void func_00107B48(u32 sectors)
{
    u32 max;

    if (G_SOURCE != 1)
        return;
    max = (u32)P_SECTORS << 4;
    func_0010C978(sectors <= max ? sectors : max);
}

/* 0x00107B90, 0x8A8 bytes. Opens a movie: the sound outputs (unless bit 0 of `arg`), the work
 * area (picture buffers sized from the parameter block, read ring, decoder), the IOP stream
 * buffer, then the source: `size` != 0: a CD stream from sector `data`; else `data` is a name,
 * "cdrom0:\PATH" or a plain path is looked up on the disc, a name with another device ("host:")
 * is a host file. Then the decoder, the stream callbacks, the decoding thread and its vblank
 * handler. 0 when open, -1 on failure, or the stop callback's value. */
int func_00107B90(u8 *data, u32 size, int field, int *arg)
{
    MpegThreadParam tp;
    MpegCdFile file;
    int adpcm_buf, adpcm_size = 0, ac3_buf, ac3_size = 0;
    u32 mbs, pic, area, picsz, total, half;
    int r, fd, i;
    u8 *p;
    const char *name = 0;       /* host file name */
    const char *s;

    G_OPENED = 0;
    G_AC3_SIZE = G_AC3_A != 0 ? G_AC3_SIZE : 0;

    if (((u32)arg & 1) == 0) {
        if (func_0010CB58(&adpcm_buf, &adpcm_size) != 0)
            return -1;
        G_OPENED |= 1;
        if (P_AC3_ID <= 0xFFFF) {
            if (G_AC3_A != 0) {
                ac3_buf = G_AC3_A;
                ac3_size = G_AC3_B;
            } else {
                if (func_0010CD98(0x20, &ac3_buf, &ac3_size) != 0)
                    return -1;
                G_AC3_SIZE = P_AC3_SIZE;
                G_OPENED |= 2;
            }
        }
    }

    /* sizes: per-macroblock data, the decoder's picture area, the output picture */
    mbs = ((P_WIDTH >> 4) * P_HEIGHT) >> 4;
    pic = ((mbs * 96 + 0x8F) >> 6) << 6;
    area = P_WIDTH2 * P_HEIGHT2;
    half = (area * 9) >> 1;
    picsz = ((area * 4 + 0x3F) >> 6) << 6;
    total = (pic + ac3_size) * 2 + picsz + (((half + 0x283F) >> 6) << 6) + WORK_CLEAR
            + adpcm_size * 2;
    if (P32(0x3C) != 0)
        G_WORK = P_CB_ALLOC(0x40, total);
    else
        G_WORK = func_0011DD80(0x40, total);
    if (G_WORK == 0)
        return -1;

    func_00128060(0);
    func_0011ED38(UNCACHED(W), 0, WORK_CLEAR);
    p = W + WORK_CLEAR + picsz;
    *(u8 **)(W + 0) = p;                            /* output picture */
    *(u8 **)(W + 0x91140) = UNCACHED(W + WORK_CLEAR);
    p += ((half + 0x2800 + 0x3F) >> 6) << 6;
    for (i = 0; i < 2; i++) {                       /* two macroblock buffers */
        *(u8 **)(W + 0x80 + i * 4) = p;
        p += pic;
    }
    if (adpcm_size != 0) {
        *(u8 **)(W + 4) = p;
        p += adpcm_size * 2;
    }
    if (ac3_size != 0)
        *(u8 **)(W + 8) = p;

    W32(0x912D0) = -1;                              /* thread */
    P_FIELD = field;
    P32(0x5C) = 0;
    P32(0x60) = 0;
    W32(0x91208) = -1;                              /* vblank handler */
    W32(0x912D8) = func_00130118(((u32)P_SECTORS << 15) + 0x10);
    if (W32(0x912D8) == 0)
        return -1;
    G_SOURCE = 0;

    if (size == 0) {
        s = (const char *)data;
        if (s[0] == 'c' && s[1] == 'd' && s[2] == 'r' && s[3] == 'o' && s[4] == 'm'
            && s[(s[5] == '0') ? 6 : 5] == ':') {
            s += (s[5] == '0') ? 7 : 6;             /* path after "cdrom0:" */
        } else {
            const char *q = s;

            while (*q != 0 && *q != ':')
                q++;
            if (*q == ':')
                name = s;                           /* another device: a host file */
        }
        if (name == 0) {
            while (func_001197A0(&file, s) == 0) {
                r = func_001076B8();
                if (r > 0)
                    return r;
                func_001076F0();
                func_001199B0(0);
                func_0011A720();
                func_001199B0(0);
            }
            data = (u8 *)file.lsn;
            size = file.size;
        } else {
            fd = func_0012D168(name, 1);
            if (fd < 0)
                return -1;
            r = func_0012D570(fd, 0, 2);
            func_0012D3F8(fd);
            if (r <= 0)
                return -1;
            size = r;
        }
    }
    W32(0x912CC) = size;

    if (name != 0) {
        func_0010C748((u32)P_SECTORS << 4, P_SECTORS, (W32(0x912D8) + 0xF) & ~0xF);
        G_SOURCE = 1;
        if (func_0010C820((u32)name | 0x80000000, 0) != 0)
            return -1;
    } else {
        while (func_0011A1C8(1) != 2) {
            r = func_001076B8();
            if (r > 0)
                return r;
            func_001076F0();
        }
        while (func_0011AA18((u32)P_SECTORS << 4, P_SECTORS, (W32(0x912D8) + 0xF) & ~0xF) == 0) {
            r = func_001076B8();
            if (r > 0)
                return r;
            func_001076F0();
        }
        W[0x912DC] = P_TRYCOUNT;                    /* sceCdRMode: try count, spindle, pattern */
        W[0x912DD] = 0;
        W[0x912DE] = 0;
        while (func_0011AA48((u32)data, W + 0x912DC) == 0) {
            r = func_001076B8();
            if (r > 0)
                return r;
            func_001076F0();
        }
        G_SOURCE = 2;
        W32(0x912E4) = (u32)data;                   /* next sector */
    }

    D_CTRL |= 5;
    D_STAT = 4;
    func_00108A08(W_RING);
    func_0013C870();
    func_0010A050(W_MPEG, W32(0), half + 0x2800, W + 0x9140, W + 0xC0, 0x100, W + 0x8E140, 0x200);
    if (adpcm_size != 0)
        func_00108B70(W_ADPCM, 1, *(u8 **)(W + 4), adpcm_size * 2, adpcm_buf, adpcm_size);
    if (ac3_size != 0)
        func_00108B70(W_AC3, 2, *(u8 **)(W + 8), ac3_size * 2, ac3_buf, ac3_size);
    func_0010A168(W_MPEG, 0, P_VIDEO_ID, func_00108600, W_RING);
    if (adpcm_size != 0)
        func_0010A168(W_MPEG, 3, P_ADPCM_ID, func_00108718, W_RING);
    if (ac3_size != 0)
        func_0010A168(W_MPEG, 4, P_AC3_ID, func_001087F8, W_RING);
    func_0010AA98(W + 0x91144, W + 0x91140, W + 0x40, 1);

    tp.entry = func_0010A3C0;
    tp.stack = W + 0x89140;
    tp.stack_size = 0x5000;
    tp.gp = (void *)0x00464BF0;
    tp.priority = P_PRIORITY;
    tp.option = 0;
    W32(0x912D0) = CreateThread(&tp);
    func_00128F20(W32(0x912D0), W_MPEG);
    W32(0x912D4) = func_001288C0(2);
    W32(0x91208) = func_0010B198(func_0010AF70, 0);
    func_00128928(2);
    W32(0x912E0) = 1;                               /* open */
    return W32(0x91208) > 0 ? 0 : -1;
}

/* 0x00108438, 0x1C4 bytes. Closes the player: the thread, the vblank handler, the decoder, the
 * sound streams, the disc or host stream, the IOP buffer, the work area, then the sound outputs
 * this movie opened. */
void func_00108438(void)
{
    int mode;

    if (W != 0) {
        if (W32(0x912E0) != 0) {
            if (W32(0x912D0) != -1) {
                TerminateThread(W32(0x912D0));
                DeleteThread(W32(0x912D0));
            }
            func_001288C0(2);
            if (W32(0x91208) != -1)
                func_0010B268(W32(0x91208));
            if (W32(0x912D4) != 0)
                func_00128928(2);
            func_0010A1C0(W_MPEG);
            if (W32(4) != 0)
                func_00108BA8(W_ADPCM);
            if (W32(8) != 0)
                func_00108BA8(W_AC3);
        }
        mode = G_SOURCE;
        if (mode == 1)
            func_0010C7D8();
        else if (mode == 2)
            func_0011AAE0();
        if (W32(0x912D8) != 0)
            func_00130280(W32(0x912D8));
        if (P32(0x40) != 0)
            P_CB_FREE(W);
        else
            func_0011E008(W);
        G_WORK = 0;
    }
    if (G_OPENED & 2)
        func_0010CE38();
    if (G_OPENED & 1)
        func_0010CBD0();
}

/* 0x00108600, 0x118 bytes. Demuxer callback for the video stream: copies the packet `cb`
 * (+8 data, +12 size, +16 PTS, +24 DTS; it may wrap around the read ring) into the IPU input
 * ring (uncached) and records its time stamps. 1 when something was copied. */
int func_00108600(u8 *mp, u8 *cb, Ring *ring)
{
    u8 *src = *(u8 **)(cb + 8);
    u32 len = *(u32 *)(cb + 12);
    u32 first = (u32)(ring->data + ring->size - src);
    u8 *p1, *p2;
    int n1, n2, n;

    if (len < first)
        first = len;
    func_0010A188(W_MPEG, &p1, &n1, &p2, &n2);
    n = func_001088D8(UNCACHED(p1), n1, UNCACHED(p2), n2, src, first, ring->data, len - first);
    if (n > 0)
        func_0010A220(W_MPEG, *(u64 *)(cb + 16), *(u64 *)(cb + 24), p1);
    func_0010A1A0(W_MPEG, n);
    return n > 0;
}

/* The two sound callbacks: the packet without its 4-byte sub-stream header goes into stream a. */
static int sound_callback(AudioStream *a, u8 *cb, Ring *ring)
{
    u8 *src = *(u8 **)(cb + 8) + 4;
    int len = *(int *)(cb + 12) - 4;
    u8 *end = ring->data + ring->size;
    int first;
    u8 *p1, *p2;
    int n1, n2, n;

    if (src >= end)
        src -= ring->size;
    first = end - src;
    if (len < first)
        first = len;
    func_00108C90(a, &p1, &n1, &p2, &n2);
    n = func_001088D8(p1, n1, p2, n2, src, first, ring->data, len - first);
    func_00108D50(a, n);
    return n > 0;
}

/* 0x00108718, 0xE0 bytes. Demuxer callback for the ADPCM sound stream (work +0x91210). */
int func_00108718(u8 *mp, u8 *cb, Ring *ring)
{
    return sound_callback(W_ADPCM, cb, ring);
}

/* 0x001087F8, 0xE0 bytes. Demuxer callback for the AC-3 sound stream (work +0x91268). */
int func_001087F8(u8 *mp, u8 *cb, Ring *ring)
{
    return sound_callback(W_AC3, cb, ring);
}

/* 0x001088D8, 0x12C bytes. Copies two source spans (s1, l1) + (s2, l2) into two destination
 * spans (d1, n1) + (d2, n2); nothing when they do not fit. The bytes copied. */
int func_001088D8(u8 *d1, int n1, u8 *d2, int n2, u8 *s1, int l1, u8 *s2, int l2)
{
    int total = l1 + l2;
    int rest;

    if (n1 + n2 < total)
        return 0;
    if (l1 < n1) {
        rest = n1 - l1;
        if (l2 < rest) {
            func_0011EB80(d1, s1, l1);
            func_0011EB80(d1 + l1, s2, l2);
        } else {
            func_0011EB80(d1, s1, l1);
            func_0011EB80(d1 + l1, s2, rest);
            func_0011EB80(d2, s2 + rest, l2 - rest);
        }
    } else {
        func_0011EB80(d1, s1, n1);
        func_0011EB80(d2, s1 + n1, l1 - n1);
        func_0011EB80(d2 + l1 - n1, s2, l2);
    }
    return total;
}

/* 0x00108A08, 0x2C bytes. Empties the read ring (32 KB). */
void func_00108A08(Ring *r)
{
    r->count = 0;
    r->size = 0x8000;
    r->pos = 0;
}

/* 0x00108A38, 0x40 bytes. The free bytes of the ring; `out` gets the write pointer when any. */
int func_00108A38(Ring *r, u8 **out)
{
    int n = r->size - r->count;

    if (n != 0)
        *out = r->data + r->pos;
    return n;
}

/* 0x00108A78, 0x64 bytes. `n` bytes written into the ring (at most its free space). */
void func_00108A78(Ring *r, int n)
{
    int free = r->size - r->count;

    if (n < free)
        free = n;
    r->count += free;
    r->pos = (r->pos + free) % r->size;
}

/* 0x00108AE0, 0x5C bytes. The bytes held in the ring; `out` gets the read pointer when any. */
int func_00108AE0(Ring *r, u8 **out)
{
    int n = r->count;

    if (n != 0)
        *out = r->data + (r->pos - n + r->size) % r->size;
    return n;
}

/* 0x00108B40, 0x2C bytes. `n` bytes read from the ring (at most what it holds). */
void func_00108B40(Ring *r, int n)
{
    int k = r->count;

    if (n < k)
        k = n;
    r->count -= k;
}

/* 0x00108B70, 0x38 bytes. Sets a sound stream up: kind (1 ADPCM, 2 AC-3), EE ring, IOP buffer;
 * 1. */
int func_00108B70(AudioStream *a, int kind, u8 *buf, int size, u32 iop, int iop_size)
{
    a->kind = kind;
    a->buf = buf;
    a->size = size;
    a->iop = iop;
    a->iop_size = iop_size;
    a->iop_pos = 0;
    a->state = 0;
    a->got = 0;
    a->wpos = 0;
    a->fill = 0;
    a->total = 0;
    a->sent = 0;
    return 1;
}

/* 0x00108BA8, 0x8 bytes, matching. Releases a sound stream (nothing to do); 1. */
int func_00108BA8(AudioStream *a)
{
    return 1;
}

/* 0x00108BB0, 0x5C bytes. Starts playing a sound stream on the IOP. */
void func_00108BB0(AudioStream *a)
{
    if (a->iop == 0)
        return;
    a->state = 2;
    if (a->kind == 1)
        func_0010CC98();
    else if (a->kind == 2)
        func_0010CEC8();
}

/* 0x00108C10, 0x7C bytes. Stops a sound stream on the IOP and empties it. */
void func_00108C10(AudioStream *a)
{
    if (a->iop == 0)
        return;
    if (a->kind == 1)
        func_0010CCE0();
    else if (a->kind == 2)
        func_0010CF10();
    a->iop_pos = 0;
    a->state = 0;
    a->got = 0;
    a->wpos = 0;
    a->fill = 0;
    a->total = 0;
    a->sent = 0;
}

/* 0x00108C90, 0xBC bytes. Where the next sound data goes: an ADPCM stream still reading its
 * header gives the rest of the header then the whole ring; else the free part of the ring as
 * one or two spans. */
void func_00108C90(AudioStream *a, u8 **p1, int *n1, u8 **p2, int *n2)
{
    int to_end, free;

    if (a->iop == 0)
        return;
    if (a->kind == 1 && a->state == 0) {
        *n1 = 40 - a->got;
        *p1 = a->header + a->got;
        *n2 = a->size;
        *p2 = a->buf;
        return;
    }
    to_end = a->size - a->wpos;
    free = a->size - a->fill;
    if (to_end >= free) {
        *n1 = free;
        *p1 = a->buf + a->wpos;
        *n2 = 0;
        *p2 = 0;
    } else {
        *n1 = to_end;
        *p1 = a->buf + a->wpos;
        *p2 = a->buf;
        *n2 = free - (a->size - a->wpos);
    }
}

/* 0x00108D50, 0x128 bytes. `n` bytes of sound written: an ADPCM stream first completes its
 * 40-byte header and then starts its voice (value = header +12 x the parameter block's float
 * +0x20, rounded); the rest goes into the ring. */
void func_00108D50(AudioStream *a, int n)
{
    u32 take;
    u32 v;

    if (a->iop == 0)
        return;
    if (a->state == 0) {
        if (a->kind == 1) {
            take = 40 - a->got;
            if (take >= (u32)n)
                take = n;
            a->got += take;
            if ((u32)a->got >= 40) {
                a->state = 1;
                v = (u32)((float)*(int *)(a->header + 12) * P_VOLUME + 0.5f);
                func_0010CC18(v, *(int *)(a->header + 20));
            }
            n -= take;
        } else if (a->kind == 2) {
            a->state = 1;
        }
    }
    a->wpos = (a->wpos + n) % a->size;
    a->fill += n;
    a->total += n;
}

/* 0x00108E78, 0x28 bytes. Whether a sound stream has filled its IOP buffer once (always for a
 * stream that is off). */
int func_00108E78(AudioStream *a)
{
    if (a->iop == 0)
        return 1;
    return !(a->sent < a->iop_size);
}

/* 0x00108EA0, 0x1AC bytes. Sends what a sound stream holds to its IOP buffer (multiples of 16
 * bytes, as far as the buffer goes), telling the IOP side when the buffer wraps (or for ADPCM
 * once the header's size is reached, for AC-3 each 0x700 bytes). The bytes sent. */
int func_00108EA0(AudioStream *a)
{
    int n, room, rd, first;

    if (a->iop == 0)
        return 0;
    if (a->state == 0)
        return 0;
    room = a->iop_size - a->iop_pos;
    n = a->fill;
    if (room < n)
        n = room;
    n = n / 16 * 16;
    if (n == 0)
        return 0;
    rd = (a->wpos - a->fill + a->size) % a->size;
    first = a->size - rd;
    if (first >= n)
        first = n;
    func_0010CAF8(1);
    func_00109050(a->iop + a->iop_pos, a->buf + rd, first);
    if (n - first > 0)
        func_00109050(a->iop + a->iop_pos + first, a->buf, n - first);
    a->fill -= n;
    a->sent += n;
    a->iop_pos += n;
    if (a->kind == 1) {
        if (a->iop_pos < a->iop_size && a->sent < *(int *)(a->header + 36))
            return n;
        func_0010CD28(a->iop_pos);
        a->iop_pos = 0;
    } else if (a->kind == 2) {
        if (a->iop_pos < a->iop_size && a->sent % 0x700 != 0)
            return n;
        func_0010CF58(a->iop_pos);
        a->iop_pos = 0;
    }
    return n;
}

/* 0x00109050, 0x6C bytes. Copies `size` bytes to IOP memory by SIF DMA and waits; the size
 * (0 when none). */
int func_00109050(u32 iop_addr, u8 *data, int size)
{
    MpegSifDma d;
    u32 id;

    if (size <= 0)
        return 0;
    d.data = (u32)data;
    d.addr = iop_addr;
    d.size = size;
    d.mode = 0;
    func_00128060(0);
    id = func_001281A0(&d, 1);
    while (func_00128180(id) >= 0)
        ;
    return size;
}

/* 0x001090C0, 0x40 bytes. The chunk index of DMA address `addr` in the IPU input ring (0 for
 * the address just past the tag list). */
int func_001090C0(IpuIn *s, u32 addr)
{
    if (addr == PHYS(s->tags + s->n * 16 + 16))
        return 0;
    return (u32)(addr - (u32)s->buf) >> 11;
}

/* 0x00109100, 0x64 bytes. Writes the from-IPU DMA channel control with the DMA suspended. */
void func_00109100(u32 chcr)
{
    func_00131EA0();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~0x10000;
    func_00131EF0();
}

/* 0x00109168, 0x64 bytes. Writes the to-IPU DMA channel control with the DMA suspended. */
void func_00109168(u32 chcr)
{
    func_00131EA0();
    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~0x10000;
    func_00131EF0();
}

/* 0x001091D0, 0x24 bytes. Writes a DMA tag: qwc, id (bits 28-30), address (bits 32-63). */
void func_001091D0(u8 *tag, u32 addr, u32 id, u32 qwc)
{
    *(u64 *)tag = ((u64)addr << 32) | ((u64)id << 28) | qwc;
}

/* 0x001091F8, 0x78 bytes. Sets the IPU input ring up (n chunks of 2 KB at buf, tag list,
 * time stamp table), creates its semaphore and resets it; 1. */
int func_001091F8(IpuIn *s, u8 *buf, u8 *tags, int n, u8 *ts, int ts_count)
{
    MpegSemaParam sp;

    s->ts_count = ts_count;
    s->size = n << 11;
    s->n = n;
    s->buf = buf;
    s->ts = ts;
    s->tags = UNCACHED(tags);
    sp.max_count = 1;
    sp.init_count = 1;
    s->sema = CreateSema(&sp);
    func_00109270(s);
    s->total = 0;
    return 1;
}

/* 0x00109270, 0x13C bytes. Resets the IPU input ring: empty, time stamps cleared (-1), one REF
 * tag per chunk then a NEXT back to the first, and the to-IPU channel set to the start of the
 * chain (not started); 1. */
int func_00109270(IpuIn *s)
{
    int i;
    u8 *e;

    s->running = 1;
    s->rd = 0;
    s->filled = 0;
    s->partial = 0;
    s->ts_a = 0;
    s->ts_b = 0;
    for (i = 0, e = s->ts; i < s->ts_count; i++, e += 0x18) {
        *(int *)(e + 16) = 0;
        *(int *)(e + 20) = 0;
        *(long long *)(e + 0) = -1;
        *(long long *)(e + 8) = -1;
    }
    for (i = 0; i < s->n; i++)
        func_001091D0(s->tags + i * 16, PHYS(s->buf + (i << 11)), 3, 0x80);
    func_001091D0(s->tags + i * 16, PHYS(s->tags), 2, 0);
    D4_QWC = 0;
    D4_MADR = PHYS(s->buf);
    D4_TADR = PHYS(s->tags);
    func_00109168(5);
    return 1;
}

/* 0x001093B0, 0xEC bytes. The free part of the IPU input ring (one 4 KB gap kept) as one or
 * two spans. */
void func_001093B0(IpuIn *s, u8 **p1, int *n1, u8 **p2, int *n2)
{
    int wpos, free, to_end;

    WaitSema(s->sema);
    wpos = (((s->rd + s->filled) << 11) + s->partial) % s->size;
    free = ((s->n - s->filled) << 11) - 0x1000 - s->partial;
    to_end = s->size - wpos;
    if (to_end < free) {
        *n1 = to_end;
        *p1 = s->buf + wpos;
        *p2 = s->buf;
        *n2 = free - (s->size - wpos);
    } else {
        *n1 = free;
        *n2 = 0;
        *p1 = s->buf + wpos;
        *p2 = 0;
    }
    SignalSema(s->sema);
}

/* 0x001094A0, 0x50 bytes. `n` bytes written into the IPU input ring. */
void func_001094A0(IpuIn *s, int n)
{
    WaitSema(s->sema);
    s->partial += n;
    s->total += (long long)n;
    SignalSema(s->sema);
}

/* 0x001094F0, 0x1FC bytes. Feeds the IPU: stops the to-IPU channel, drops the chunks it has
 * taken, appends the newly completed chunks to the tag chain (the last one ends it) and
 * restarts the channel. 0 when the ring is paused, else 1. */
int func_001094F0(IpuIn *s)
{
    int linked = 0;
    u32 chcr, madr;
    int idx, done, k, chunks, i, w;

    WaitSema(s->sema);
    if (s->running == 0) {
        SignalSema(s->sema);
        return 0;
    }
    func_00109168(5);
    chcr = D4_CHCR;
    madr = D4_MADR;
    idx = func_001090C0(s, madr);
    done = (idx + s->n - s->rd) % s->n;
    s->filled -= done;
    s->rd = (s->rd + done) % s->n;
    k = s->rd + s->filled;
    w = k % s->n;
    chunks = s->partial / 2048;
    s->partial -= chunks * 2048;
    if (chunks > 0) {
        /* the old last chunk now links on */
        i = (k + s->n - 1) % s->n;
        func_001091D0(s->tags + i * 16, (u32)(s->buf + (i << 11)), 3, 0x80);
        linked = 1;
    }
    for (i = 0; i < chunks; i++) {
        func_001091D0(s->tags + w * 16, (u32)(s->buf + (w << 11)), i != chunks - 1 ? 3 : 0, 0x80);
        w = (w + 1) % s->n;
    }
    s->filled += chunks;
    if (s->filled != 0) {
        if (linked)
            chcr = (chcr & 0x0FFFFFFF) | 0x30000000;    /* last tag read: REF */
        func_00109168(chcr | 0x100);
    }
    SignalSema(s->sema);
    return 1;
}

/* 0x001096F0, 0x108 bytes. Pauses the IPU feed: saves the to-IPU channel, waits for the IPU
 * input FIFO to empty, stops the from-IPU channel and saves it and the IPU state; 1. */
int func_001096F0(IpuIn *s)
{
    WaitSema(s->sema);
    s->running = 0;
    func_00109168(5);
    s->d4_madr = D4_MADR;
    s->d4_tadr = D4_TADR;
    s->d4_qwc = D4_QWC;
    s->d4_chcr = D4_CHCR;
    while ((IPU_CTRL & 0xF0) != 0)
        ;
    func_00109100(0);
    s->d3_madr = D3_MADR;
    s->d3_qwc = D3_QWC;
    s->d3_chcr = D3_CHCR;
    s->ipu_bp = IPU_BP;
    s->ipu_ctrl = IPU_CTRL;
    SignalSema(s->sema);
    return 1;
}

/* 0x001097F8, 0x328 bytes. Resumes the IPU feed paused by func_001096F0: the to-IPU channel
 * goes back by the quadwords that were in the IPU FIFO (wrapping to the end of the ring, or
 * re-linking the chunk it falls in), the from-IPU channel is restarted, the IPU bit pointer
 * restored (BCLR), then the to-IPU channel and IPU control; 1. */
int func_001097F8(IpuIn *s)
{
    u32 bp = s->ipu_bp;
    u32 madr = s->d4_madr;
    u32 fifo = ((bp >> 16) & 3) + ((bp & 0xF00) >> 8);     /* FP + IFC */
    u32 start = madr - fifo * 16;
    u32 qwc = s->d4_qwc + fifo;
    u32 bclr = bp & 0x7F;
    u32 tadr = s->d4_tadr;
    u32 chcr = s->d4_chcr | 0x100;
    u32 id, a, end;
    int n, k, c1, c2;

    if (start < (u32)s->buf) {
        /* back across the start of the ring */
        n = s->n;
        tadr = PHYS(s->tags);
        qwc = ((u32)s->buf - start) >> 4;
        start += n << 11;
        id = (madr == (u32)s->buf || madr == (u32)s->buf + (n << 11)) ? 0 : 3;
        chcr = (s->d4_chcr & 0x0FFFFFFF) | (id << 28) | 0x100;
        k = (n - s->rd) % n;
        if (k < 0 || k >= s->filled) {
            s->rd = n - 1;
            s->filled += 1;
        }
    } else {
        c1 = func_001090C0(s, madr);
        c2 = func_001090C0(s, start);
        if (c1 != c2) {
            /* back into the previous chunk */
            n = s->n;
            a = (u32)s->buf + (s->d4_madr - (u32)s->buf) % (u32)(n << 11);
            end = (u32)s->buf + (((s->rd + s->filled) % n) << 11);
            id = (a == end) ? 0 : 3;
            chcr = PHYS(s->d4_chcr) | (id << 28) | 0x100;
            qwc = ((u32)s->buf + (c1 << 11) - start) >> 4;
            tadr = PHYS(s->tags + c1 * 16);
            k = (c2 + n - s->rd) % n;
            if (k < 0 || k >= s->filled) {
                s->rd = c2;
                s->filled += 1;
            }
        }
    }
    if (s->d3_madr != 0 && s->d3_qwc != 0) {
        D3_MADR = s->d3_madr;
        D3_QWC = s->d3_qwc;
        func_00109100(s->d3_chcr | 0x100);
    }
    if (s->filled != 0) {
        while ((int)IPU_CTRL < 0)
            ;
        IPU_CMD = bclr;
        while ((int)IPU_CTRL < 0)
            ;
    }
    D4_MADR = start;
    D4_TADR = tadr;
    D4_QWC = qwc;
    if (s->filled != 0)
        func_00109168(chcr);
    IPU_CTRL = s->ipu_ctrl;
    s->running = 1;
    SignalSema(s->sema);
    return 1;
}

/* 0x00109B20, 0x58 bytes. Closes the IPU input ring: channel stopped and cleared, semaphore
 * deleted; 1. */
int func_00109B20(IpuIn *s)
{
    func_00109168(5);
    D4_QWC = 0;
    D4_MADR = 0;
    D4_TADR = 0;
    DeleteSema(s->sema);
    return 1;
}

/* 0x00109B78, 0x40 bytes. Whether the IPU feed runs (not paused). */
int func_00109B78(IpuIn *s)
{
    int r;

    WaitSema(s->sema);
    r = s->running;
    SignalSema(s->sema);
    return r;
}

/* 0x00109BB8, 0x4C bytes. The bytes waiting in the IPU input ring. */
int func_00109BB8(IpuIn *s)
{
    int r;

    WaitSema(s->sema);
    r = (s->filled << 11) + s->partial;
    SignalSema(s->sema);
    return r;
}

/* 0x00109C08, 0x4C bytes. Pads the chunk being filled to a whole 2 KB (end of stream). */
void func_00109C08(IpuIn *s)
{
    WaitSema(s->sema);
    s->partial = (s->partial + 0x7FF) / 2048 * 2048;
    SignalSema(s->sema);
}

#endif /* SW2E_PC */
