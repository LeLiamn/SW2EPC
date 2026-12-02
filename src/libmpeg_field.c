/*
 * libmpeg_field.c - libmpeg (sceMpeg) internals: field time stamps and output of a decoded
 * picture, IPU colour conversion (CSC) by DMA, stream id lookup and PSS pack / system header
 * parsing.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * `m` is libmpeg's internal decoder object (the sceMpeg structure points at it from +0x40).
 * Picture records (`pic`) hold: +0x00 macroblock data address, +0x04 width, +0x08 height,
 * +0x0C / +0x10 width / height in macroblocks, +0x18 time stamp (s64, -1 none), +0x20 s64,
 * +0x28 1 = field picture, +0x2C..+0x40 flag words, +0x44.. display values. Field names are
 * hypotheses.
 */

#define SW2E_FILE_LIBMPEG_FIELD_C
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
#define IPU_CMD    (*(volatile u32 *)0x10002000)
#define IPU_CTRL   (*(volatile u32 *)0x10002010)
#define D3_CHCR    (*(volatile u32 *)0x1000B000)    /* from IPU */
#define D3_MADR    (*(volatile u32 *)0x1000B010)
#define D3_QWC     (*(volatile u32 *)0x1000B020)
#define D4_CHCR    (*(volatile u32 *)0x1000B400)    /* to IPU */
#define D4_MADR    (*(volatile u32 *)0x1000B410)
#define D4_QWC     (*(volatile u32 *)0x1000B420)
#define D_STAT     (*(volatile u32 *)0x1000E010)

/* ---- field access ---- */
#define I32(p, o)  (*(int *)((u8 *)(p) + (o)))
#define S64(p, o)  (*(s64 *)((u8 *)(p) + (o)))
#define PTR(p, o)  (*(u8 **)((u8 *)(p) + (o)))

/* Strings. */
#define S_SMALL_BUFFER  ((const char *)0x00424768)  /* "Too small buffer size for %dx%d picture\n" */
#define S_NO_2ND_FIELD  ((const char *)0x00424798)  /* "the second field is missing" */
#define S_CSC_ERROR     ((const char *)0x004247B8)  /* "CSC handler error\n" */

/* Stream id table: 10 entries of (code, mask), 40-bit codes (stream id << 32 | sub-stream id
 * << 24 | ...). */
#define STREAM_TABLE    ((const u64 *)0x004052C0)

/* PSS bit reader: a 64-bit window whose top `avail` bits are valid, refilled byte by byte from a
 * ring (start..end). */
typedef struct {
    u64 bits;      /* +0x00 */
    u64 pos;       /* +0x08 bits consumed */
    u32 x10;       /* +0x10 ? */
    u8 *ptr;       /* +0x14 next byte */
    int avail;     /* +0x18 valid bits in the window */
    u8 *start;     /* +0x1C ring start */
    u8 *end;       /* +0x20 ring end */
} MpegBits;

/* ---- callees outside the packet ---- */
int func_0012AA10(char *buf, int size, const char *fmt, ...);   /* snprintf */
void func_00128060(int mode);                                   /* FlushCache (syscall 0x64) */
int func_00127B00(int ch, int (*handler)(int, void *, void *), int next, void *arg); /* AddDmacHandler2 */
int func_00127B10(int ch, int id);                              /* RemoveDmacHandler (syscall 0x13) */
int func_00128990(int ch);                                      /* DisableDmac */
int func_001289F8(int ch);                                      /* EnableDmac */
int func_00131EA0(void);                                        /* DI (1 if interrupts were on) */
void func_00131EF0(void);                                       /* EI */
void func_0013CB60(u8 *cb, int *msg);           /* sends a message (kind in msg[0]) to the callback set */
void func_0013CFC8(u8 *m, u8 *pic);             /* outputs a picture without CSC (other path) */
void func_0013D258(u8 *m, u8 *pic);             /* outputs a frame picture (kind 3) */
void func_001412B0(u8 *m, const char *msg);     /* reports a decoder error */
int func_0013E120(int ch, void *arg, void *addr);   /* DMA end handler, from-IPU chain (func_0013DA88) */
int func_0013E268(int ch, void *arg, void *addr);   /* DMA end handler, to-IPU chain (func_0013DC48) */

/* ---- functions of this file ---- */
void func_0013D518(u8 *m, u8 *pic, u8 *pic2);
void func_0013DA88(u8 *m, u32 addr, int mbs);
void func_0013DC48(u8 *m, u8 *pic);
int func_0013E540(MpegBits *b);

/* Skips n bits of the reader, refilling the window. */
static void bits_skip(MpegBits *b, int n)
{
    b->bits <<= n;
    b->avail -= n;
    while (b->avail < 0x39) {
        b->bits |= (u64)*b->ptr << (0x38 - b->avail);
        b->ptr++;
        if (b->ptr >= b->end)
            b->ptr = b->start;
        b->avail += 8;
    }
    b->pos += n;
}

/* Time stamp of one field: the picture's own when it has one (or when interpolation is off or
 * nothing is known yet), else the last one plus nfields x half the field period (odd periods
 * alternate the rounding with the counter +0x9C). A pending forced stamp (+0x108 == 2, +0x100)
 * replaces it. */
static void field_pts(u8 *m, s64 *dst, s64 pts)
{
    if (I32(m, 0x8C) == 0 || pts >= 0 || I32(m, 0x98) < 0) {
        *dst = pts;
    } else {
        int n = (int)S64(m, 0xA0);
        s64 period = S64(m, 0x90);
        int odd = n & 1 & I32(m, 0x9C) & 1 & (int)period & 1;

        /* period * n is __muldi3 (func_00122C80) in the original. */
        *dst = (s64)(int)(I32(m, 0x98) + (int)((period * (s64)n) >> 1) + odd);
        if (((u64)(n & 1) & (u64)period) != 0)
            I32(m, 0x9C)++;
    }
    if (I32(m, 0x108) == 2 && S64(m, 0x100) >= 0) {
        *dst = S64(m, 0x100);
        I32(m, 0x108) = 0;
        S64(m, 0x100) = -1;
    }
}

/* The flag word of a field (+0x2C..+0x40 packed). */
static s64 field_flags(u8 *p)
{
    return (s64)I32(p, 0x34) << 8 | (s64)I32(p, 0x2C) | (s64)I32(p, 0x40) << 5
         | (s64)I32(p, 0x3C) << 6 | (s64)I32(p, 0x38) << 7 | (s64)I32(p, 0x30) << 3;
}

/* 0x0013D518, 0x420 bytes. Outputs a picture decoded as two fields (pic = top field, pic2 =
 * bottom): fills the output record (+0x868) with both fields' time stamps, values and flags (bit
 * 0x40 when the bottom field comes first, +0x184 == 2), copies display values into the decoder,
 * checks the output buffer size ("Too small buffer size") and, for two field pictures, converts
 * the frame (doubled height) with CSC (func_0013DC48) or the other path (func_0013CFC8). The
 * callers pass a 4th argument (picture count - 1) that is not read. */
void func_0013D518(u8 *m, u8 *pic, u8 *pic2)
{
    u8 *first;
    u8 *second;
    u8 *r;
    int bottom_first = 0;
    int ok;
    char buf[256];

    if (I32(m, 0x184) == 2) {
        bottom_first = 0x40;
        first = pic;
        second = pic2;
    } else {
        first = pic2;
        second = pic;
    }

    r = PTR(m, 0x868);

    /* First field. */
    field_pts(m, &S64(r, 0x10), S64(first, 0x18));
    S64(r, 0x18) = S64(first, 0x20);
    S64(r, 0x20) = field_flags(first);
    I32(m, 0x98) = (int)S64(r, 0x10);
    S64(m, 0xA0) = 1;

    /* Second field. */
    field_pts(m, &S64(r, 0x28), S64(second, 0x18));
    S64(r, 0x30) = S64(second, 0x20);
    S64(r, 0x38) = field_flags(second);
    I32(m, 0x98) = (int)S64(r, 0x28);
    S64(m, 0xA0) = 1;

    I32(m, 0xE0) = I32(first, 0x5C);
    S64(r, 0x20) |= bottom_first;
    S64(r, 0x38) |= bottom_first;
    I32(m, 0xE4) = I32(first, 0x60);
    I32(m, 0xC8) = I32(first, 0x44);
    I32(m, 0xCC) = I32(second, 0x48);
    I32(m, 0xD4) = I32(first, 0x50);
    I32(m, 0xD8) = I32(second, 0x54);

    /* Output buffer size: either a width/height limit or a macroblock count limit. */
    if (I32(m, 0xF4) != 0) {
        if (I32(m, 0xF0) < I32(pic, 4))
            ok = 0;
        else
            ok = I32(pic, 8) <= I32(m, 0xF4);
    } else {
        ok = I32(pic, 0xC) * I32(pic, 0x10) <= I32(m, 0xF8);
    }
    if (!ok) {
        func_0012AA10(buf, 0x100, S_SMALL_BUFFER, I32(pic, 4), I32(pic, 8));
        func_001412B0(m, buf);
        return;
    }

    if (I32(pic, 0x28) == 1 && I32(pic2, 0x28) == 1) {
        I32(pic, 0x10) = I32(pic, 0x10) << 1;
        if (I32(m, 0xC4) != 0)
            func_0013DC48(m, pic);
        else
            func_0013CFC8(m, pic);
        I32(pic, 0x10) = I32(pic, 0x10) >> 1;
        if (I32(m, 8) != 2) {
            I32(m, 8) = 2;
            I32(m, 0xC0) = I32(m, 0x128);
        }
        I32(m, 0x834) = 1;
    }
}

/* 0x0013D938, 0xC0 bytes. Flushes the picture still held by the decoder (sceMpeg mp, internal
 * object at +0x40): when one is pending (+4, +8), reports a missing second field (+0x130) or
 * outputs it (frame picture kind 3: func_0013D258; fields: func_0013D518), then sets mp+8 to the
 * frames output since +0xC0. 1 when a picture was flushed, else 0. */
int func_0013D938(u8 *mp)
{
    u8 *m = PTR(mp, 0x40);

    if (I32(m, 4) == 0 || I32(m, 8) == 0)
        return 0;

    if (I32(m, 0x130) != 0) {
        func_001412B0(m, S_NO_2ND_FIELD);
    } else if (I32(m, 0x184) == 3) {
        func_0013D258(m, PTR(m, 0x1CC));                /* orig also passes +0x128 - 1 */
    } else {
        func_0013D518(m, PTR(m, 0x1DC), PTR(m, 0x1EC)); /* orig also passes +0x128 - 1 */
    }
    I32(m, 0x130) = 0;
    I32(mp, 8) = I32(m, 0x128) - I32(m, 0xC0);
    I32(m, 4) = 0;
    return 1;
}

/* 0x0013D9F8, 0x90 bytes. Outputs the decoded picture when `output` is set (frame picture kind
 * 3: func_0013D258, fields: func_0013D518; the buffer set depends on +0x160 == 3), then turns a
 * forced time stamp request 1 into 2 (+0x108). */
void func_0013D9F8(u8 *m, int count, int output)
{
    if (output != 0) {
        if (I32(m, 0x184) == 3) {
            /* orig also passes count - 1 */
            if (I32(m, 0x160) == 3)
                func_0013D258(m, PTR(m, 0x1D4));
            else
                func_0013D258(m, PTR(m, 0x1C8));
        } else {
            /* orig also passes count - 1 */
            if (I32(m, 0x160) == 3)
                func_0013D518(m, PTR(m, 0x1E4), PTR(m, 0x1F4));
            else
                func_0013D518(m, PTR(m, 0x1D8), PTR(m, 0x1E8));
        }
    }
    if (I32(m, 0x108) == 1)
        I32(m, 0x108) = 2;
}

/* Interrupt work shared with func_0013E120 (from-IPU chain). */
typedef struct {
    int done;      /* +0x00 chunks finished */
    int error;     /* +0x04 */
    int mbs;       /* +0x08 macroblocks in all */
    u32 addr;      /* +0x0C next destination */
    int chunks;    /* +0x10 chunks to wait for */
    int pad[3];
} CscWork;

/* 0x0013DA88, 0x1C0 bytes. Colour conversion of `mbs` macroblocks (more than 1023) into RGBA32
 * at `addr`: CSC runs in chunks of 1023 macroblocks (0xFFC0 quadwords), the DMA end handler
 * (func_0013E120) chains the next chunks; waits for all of them ("CSC handler error" on
 * failure). */
void func_0013DA88(u8 *m, u32 addr, int mbs)
{
    CscWork w;
    int msg[8];
    int id;
    int was_on;

    w.addr = (addr + 0xFFC00) & 0x0FFFFFFF;
    w.error = 0;
    w.done = 0;
    w.chunks = mbs / 0x3FF + 1;
    while ((int)IPU_CTRL < 0)
        ;
    w.mbs = mbs;
    id = func_00127B00(3, func_0013E120, 0, &w);
    D_STAT = 8;
    func_001289F8(3);
    was_on = func_00131EA0();
    D3_MADR = addr & 0x0FFFFFFF;
    D3_QWC = 0xFFC0;
    D3_CHCR = 0x100;
    if (was_on)
        func_00131EF0();
    IPU_CMD = 0x700003FF;                     /* CSC, 1023 macroblocks */
    msg[0] = 4;
    func_0013CB60(PTR(m, 0x868), msg);
    while (*(volatile int *)&w.done < *(volatile int *)&w.chunks)
        ;
    if (w.error != 0)
        func_001412B0(m, S_CSC_ERROR);
    while ((int)IPU_CTRL < 0)
        ;
    func_00128990(3);
    func_00127B10(3, id);
}

/* Interrupt work shared with func_0013E268 (to-IPU chain). */
typedef struct {
    u32 qwc;       /* +0x00 quadwords left */
    u32 addr;      /* +0x04 next source */
} FeedWork;

/* CSC of at most 1023 macroblocks in one go: from-IPU DMA to `dst`, then waits for it. */
static void csc_small(u8 *m, u32 dst, int mbs)
{
    int msg[8];
    int was_on;
    u32 cmd;

    while ((int)IPU_CTRL < 0)
        ;
    was_on = func_00131EA0();
    D3_MADR = dst & 0x0FFFFFFF;
    D3_QWC = mbs * 0x40;
    D3_CHCR = 0x100;
    if (was_on)
        func_00131EF0();
    cmd = mbs | 0x70000000;
    IPU_CMD = cmd;
    cmd &= 0xF0000000;
    I32(m, 0x82C) = cmd;                      /* last IPU command */
    if (cmd == 0x20000000 || cmd == 0x30000000 || cmd == 0x40000000)
        I32(m, 0x828) = 0;
    else
        I32(m, 0x828) = 1;
    msg[0] = 4;
    func_0013CB60(PTR(m, 0x868), msg);
    while ((D3_CHCR >> 8) & 1)
        ;
    while ((int)IPU_CTRL < 0)
        ;
}

/* 0x0013DC48, 0x4D8 bytes. Converts a decoded picture to RGBA32 with the IPU (CSC): resets the
 * IPU, sends the macroblocks (24 quadwords each) by to-IPU DMA (chained by func_0013E268 above
 * 0xFFFF quadwords) and receives the pixels at +0xEC (func_0013DA88 above 1023 macroblocks).
 * Messages 2 and 3 to the callback set frame it. */
void func_0013DC48(u8 *m, u8 *pic)
{
    int mbs = I32(pic, 0xC) * I32(pic, 0x10);
    int msg[8];
    FeedWork w;
    int id = 0;
    int big;
    int was_on;

    msg[0] = 2;
    func_0013CB60(PTR(m, 0x868), msg);
    if (IPU_CTRL & 0x4000)
        IPU_CTRL = 0x40000000;                /* reset */
    while ((int)IPU_CTRL < 0)
        ;
    IPU_CMD = 0;                              /* BCLR */
    I32(m, 0x828) = 1;
    I32(m, 0x82C) = 0;
    while ((int)IPU_CTRL < 0)
        ;
    func_00128060(0);

    w.qwc = mbs * 0x18;
    w.addr = *(u32 *)pic & 0x0FFFFFFF;
    big = !(w.qwc <= 0xFFFF);
    if (big) {
        id = func_00127B00(4, func_0013E268, 0, &w);
        D_STAT = 0x10;
        func_001289F8(4);
        was_on = func_00131EA0();
        D4_MADR = w.addr;
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        if (was_on)
            func_00131EF0();
        w.addr = (w.addr + 0xFFFF0) & 0x0FFFFFFF;
        w.qwc -= 0xFFFF;
    } else {
        was_on = func_00131EA0();
        D4_MADR = *(u32 *)pic & 0x0FFFFFFF;
        D4_QWC = w.qwc;
        D4_CHCR = 0x101;
        if (was_on)
            func_00131EF0();
        w.qwc = 0;
    }

    if (mbs > 0x3FF)
        func_0013DA88(m, *(u32 *)(m + 0xEC), mbs);
    else
        csc_small(m, *(u32 *)(m + 0xEC), mbs);

    if (big) {
        func_00128990(4);
        func_00127B10(4, id);
    }
    msg[0] = 3;
    func_0013CB60(PTR(m, 0x868), msg);
}

/* 0x0013E340, 0x1FC bytes. Looks a 40-bit stream code up in the stream table (10 entries of
 * code, mask): masks 0xFFFF000000 (stream + sub-stream id; 0xBD80/88/90/A0 keep 3 channel bits,
 * 0xBD20 5), 0xFF00000000 (stream id; video 0xE0 keeps 4 channel bits, audio 0xC0 5) and
 * 0xFFFFFFFFFF (channel = low 16 bits). 1 with the entry index and channel when found, else 0. */
int func_0013E340(u32 *index, u32 *channel, u64 code)
{
    const u64 *e = STREAM_TABLE;
    u32 i = 0;
    int found = 0;
    u64 value, mask, m;
    u32 bits;

    do {
        mask = e[1];
        value = e[0];
        if (mask == 0xFFFF000000ULL) {
            if (value == 0xBD88000000ULL || value == 0xBD80000000ULL
                || value == 0xBD90000000ULL || value == 0xBDA0000000ULL) {
                m = code & 0xFFF8000000ULL;
                bits = 7;
            } else if (value == 0xBD20000000ULL) {
                m = code & 0xFFE0000000ULL;
                bits = 0x1F;
            } else {
                m = code & 0xFFFF000000ULL;
                bits = 0;
            }
            if (m == value) {
                *index = i;
                *channel = (u32)(code >> 24) & bits;
                found = 1;
            }
        } else if (mask == 0xFF00000000ULL) {
            if (value == 0xE000000000ULL) {
                m = code & 0xF000000000ULL;
                bits = 0xF;
            } else if (value == 0xC000000000ULL) {
                m = code & 0xE000000000ULL;
                bits = 0x1F;
            } else {
                m = code & 0xFF00000000ULL;
                bits = 0;
            }
            if (m == value) {
                *index = i;
                *channel = (u32)(code >> 32) & bits;
                found = 1;
            }
        } else if (mask == 0xFFFFFFFFFFULL) {
            if ((code & 0xFFFFFF0000ULL) == value) {
                *index = i;
                *channel = (u32)code & 0xFFFF;
                found = 1;
            }
        }
        i++;
        e += 2;
    } while (i < 10 && found == 0);
    return found;
}

/* 0x0013E540, 0x1D0 bytes. Skips a PSS system header (start code 0x000001BB): the 96 fixed bits,
 * then one 24-bit entry per stream while the next byte has its top bit set. Always 1. */
int func_0013E540(MpegBits *b)
{
    bits_skip(b, 0x38);
    bits_skip(b, 0x28);
    while ((s64)b->bits < 0)
        bits_skip(b, 0x18);
    return 1;
}

/* 0x0013E710, 0x6A8 bytes. Parses a PSS (MPEG-2) pack header: out[0] = SCR extension, out[1] =
 * SCR bits 31-0, out[2] = SCR bit 32; skips the stuffing bytes and, when a system header follows
 * (out[3] = 1), skips it too (func_0013E540). Always 1. */
int func_0013E710(MpegBits *b, u32 *out)
{
    u64 hi, mid, lo, w;
    u32 top;
    u32 stuffing, k;

    bits_skip(b, 0x22);                       /* start code 0x000001BA + '01' */
    hi = b->bits;                             /* SCR 32..30 */
    bits_skip(b, 3);
    bits_skip(b, 1);                          /* marker */
    mid = b->bits;                            /* SCR 29..15 */
    bits_skip(b, 15);
    bits_skip(b, 1);
    lo = b->bits;                             /* SCR 14..0 */
    bits_skip(b, 15);
    bits_skip(b, 1);
    w = b->bits;
    bits_skip(b, 9);
    out[0] = (u32)(w >> 55);                  /* SCR extension */
    bits_skip(b, 0x1E);                       /* marker, mux rate, markers, reserved */
    w = b->bits;
    bits_skip(b, 3);
    top = (u32)(hi >> 32);
    out[1] = (top >> 29) << 30 | (u32)(mid >> 49) << 15 | (u32)(lo >> 49);
    out[2] = top >> 31;
    stuffing = (u32)(w >> 61);
    for (k = 0; k < stuffing; k++)
        bits_skip(b, 8);
    if ((u32)(b->bits >> 32) == 0x1BB) {
        out[3] = 1;
        func_0013E540(b);
    } else {
        out[3] = 0;
    }
    return 1;
}

#endif /* SW2E_PC */
