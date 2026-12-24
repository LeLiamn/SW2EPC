/*
 * trail_fx.c - weapon trails: six trail records of 0x17C0 bytes at 0x007335E0 (with a count per
 * actor at 0x00733550), their curve weights and GIF packet ends. Original file name unknown
 * (parts of 0x002083E0-0x002093DC).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Trail record: +0x00 (8 bytes) cleared, +0x08 its index, +0x09-0x0B, +0x0C in use, +0x10 on,
 * +0x1C its actor, +0x20 / +0x30 the two blade points.
 */

#define SW2E_FILE_TRAIL_FX_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_007335E0[6][0x17C0];         /* the trails */
extern u8 g_00733550[];                  /* per actor: its trails */
extern u8 g_00574DE0[][0x630];           /* the actors */
extern u32 g_0045D414;                   /* (small data) the first free trail */
extern int g_0045CD98;                   /* (small data) free trails */

/* 0x002083E0, 0x88 bytes, matching. The four Catmull-Rom weights for `t` (0-1). */
static void func_002083E0(float t, float *w)
{
    float t2 = t * t, t3 = t * t2;

    w[0] = -0.5f * t3 + t2 + -0.5f * t + 0.0f;
    w[1] = 1.5f * t3 + -2.5f * t2 + 0.0f * t + 1.0f;
    w[2] = -1.5f * t3 + 2.0f * t2 + 0.5f * t + 0.0f;
    w[3] = 0.5f * t3 + -0.5f * t2 + 0.0f * t + 0.0f;
}

/* 0x00208530, 0x20 bytes, matching. Ends a GIF packet at `p`; past it. */
u32 *func_00208530(u32 *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* 0x002087A0, 0x80 bytes, matching. Takes a free trail (0 for none). */
u8 *func_002087A0(void)
{
    u8 *t = 0;
    u8 *p;

    if (g_0045D414 < 6) {
        t = g_007335E0[g_0045D414];
        *(int *)(t + 0xC) = 1;
        g_0045CD98--;
        if (g_0045D414 < 6) {
            p = t;
            do {
                if (*(int *)(p + 0xC) == 0)
                    break;
                g_0045D414++;
                p += 0x17C0;
            } while (g_0045D414 < 6);
        }
    }
    return t;
}

/* 0x00208820, 0x98 bytes. Starts trail `t` for actor `k` between points `a` and `b`. */
void func_00208820(u8 *t, u32 *a, u32 *b, u8 k)
{
    if (t == 0)
        return;
    *(u32 *)(t + 0) = 0;
    *(u32 *)(t + 4) = 0;
    t[9] = 0;
    t[10] = 0;
    t[11] = 0;
    ((u32 *)(t + 0x20))[0] = a[0];
    ((u32 *)(t + 0x20))[1] = a[1];
    ((u32 *)(t + 0x20))[2] = a[2];
    ((u32 *)(t + 0x20))[3] = a[3];
    ((u32 *)(t + 0x30))[0] = b[0];
    ((u32 *)(t + 0x30))[1] = b[1];
    ((u32 *)(t + 0x30))[2] = b[2];
    ((u32 *)(t + 0x30))[3] = b[3];
    *(int *)(t + 0x10) = 1;
    t[0x1C] = k;
    g_00733550[k]++;
    g_00574DE0[k][0x19E] = (g_00574DE0[k][0x19E] & 0xDF) | 0x20;
}

/* A flag byte as the original writes it: signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} TrailBits8;

/* 0x002088C0, 0xB4 bytes, matching. Frees trail `t` (its actor loses its trail flag with its last one). */
void func_002088C0(u8 *t)
{
    u8 *c;

    if (t == 0)
        return;
    *(int *)(t + 0xC) = 0;
    if (!(g_0045D414 < t[8]))
        g_0045D414 = t[8];
    g_0045CD98++;
    c = &g_00733550[t[0x1C]];
    if (*c > 0)
        (*c)--;
    if (g_00733550[t[0x1C]] == 0)
        ((TrailBits8 *)&g_00574DE0[t[0x1C]][0x19E])->f5 = 0;
}

extern u32 g_0040D020[];
extern int g_0045D378;                   /* (small data) the screen being drawn (two players) */
extern u8 g_00733551;

#define PACKET PS2_GETP(u32 *, 0x70000158)     /* (scratchpad) the current GIF packet */
#define PACKET_SET(v) PS2_SETP(0x70000158, v)

u32 *func_00208470(u32 *p);

/* Whether trail `t`'s actor is hidden on the screen being drawn. */
static inline int trail_hidden(u8 *t)
{
    if (g_0045D378 == 0 && ((TrailBits8 *)&g_00574DE0[t[0x1C]][0x198])->f6)
        return 1;
    if (g_0045D378 == 1 && ((TrailBits8 *)&g_00574DE0[t[0x1C]][0x198])->f7)
        return 1;
    return 0;
}

/* 0x00208FF0, 0x164 bytes, matching. Draws the trails in use (not the ones hidden on this screen). */
void func_00208FF0(void)
{
    u32 *p = PACKET, k;
    u8 *t;

    if ((u32)g_0045CD98 < 6) {
        p[0] = 0x30000002;
        p[1] = (u32)PS2_ADDR(g_0040D020);
        p[2] = 0x13000000;
        p[3] = 0x51000002;
        p = func_00208470(p + 4);
        for (t = g_007335E0[0], k = 0; k < 6; k++, t += 0x17C0) {
            if (*(int *)(t + 0xC) == 0)
                continue;
            if (!trail_hidden(t))
                p = (u32 *)(func_00208270((unsigned char *)(p), t));
        }
    }
    PACKET_SET(p);
}

/* 0x00209160, 0x28 bytes, matching. Whether both players' actors have trails. */
int func_00209160(void)
{
    return g_00733550[0] > 0 && g_00733550[1] > 0;
}

/* 0x00209310, 0xCC bytes, matching. The height of slope box `b` at point `p`, rising toward side `side`
 * (0-3). */
float func_00209310(float *b, int side, float *p)
{
    float h = b[5] - b[1];
    float t;
    float q;
    if (side == 0) {
        q = p[0];
        t = (b[0] - b[4]);
        t = (b[4] - q) / t;
    } else if (side == 1) {
        q = p[2];
        t = (b[6] - q) / (b[2] - b[6]);
    } else if (side == 2) {
        q = p[0];
        t = (q - b[0]) / (b[0] - b[4]);
    } else {
        q = p[2];
        t = (q - b[2]) / (b[2] - b[6]);
    }
    return t * h + (0.0f + b[5]);
}

/* 0x00208550, 0x24C bytes. Resets the six trail records (0x17C0 bytes from 0x007335E0): index,
 * flag byte 0x8F, and their two VIF strips of 0x3E vertices (+0x40 and +0xC00: ST 0 / 1 by
 * parity, 1.0, 0, Q 1.0) with their headers; the trail settings (0x0045CD98 = 6, 0x0045D414 = 0,
 * the colour pairs at 0x0040D050.. from 0x0040C5E8..), the 0x8F flags at 0x00733550 (the first one
 * 0xFF without the setting bit 1), and the four fade weights at 0x00733510 (0.2 steps). */
void func_00208550(void)
{
    u32 i, k;

    for (i = 0; i < 6; i++) {
        u8 *r = (u8 *)PS2_PTR(0x007335E0 + i * 0x17C0);

        func_00118850(r, 0x17C0);
        r[8] = (u8)i;
        for (k = 0; k < 0x3E; k++) {
            u32 st = (k & 1) == 0 ? 0 : 0x3F800000;
            u8 *a = r + 0x40 + k * 0x30, *b = r + 0xC00 + k * 0x30;

            *(u32 *)(a + 0x24) = st;
            *(u32 *)(a + 0x28) = 0x3F800000;
            *(u32 *)(a + 0x2C) = 0;
            *(u32 *)(a + 0x4C) = 0x3F800000;
            *(u32 *)(b + 0x24) = st;
            *(u32 *)(b + 0x28) = 0x3F800000;
            *(u32 *)(b + 0x2C) = 0;
            *(u32 *)(b + 0x4C) = 0x3F800000;
        }
        *(u32 *)(r + 0x40) = 0;
        *(u32 *)(r + 0x44) = 0;
        *(u32 *)(r + 0x48) = 0x11000000;
        *(u32 *)(r + 0x4C) = 0x6C00000C;
        *(u32 *)(r + 0xC00) = 0;
        *(u32 *)(r + 0xC04) = 0;
        *(u32 *)(r + 0xC08) = 0x11000000;
        *(u32 *)(r + 0xC0C) = 0x6C00000C;
        r[0x1C] = 0x8F;
    }
    *(int *)PS2_PTR(0x0045D414) = 0;
    *(int *)PS2_PTR(0x0045CD98) = 6;
    *(unsigned long long *)PS2_PTR(0x0040D050) = *(unsigned long long *)PS2_PTR(0x0040C5E8);
    *(unsigned long long *)PS2_PTR(0x0040D090) = *(unsigned long long *)PS2_PTR(0x0040C5E8);
    *(unsigned long long *)PS2_PTR(0x0040D0D0) = *(unsigned long long *)PS2_PTR(0x0040C5F0);
    *(unsigned long long *)PS2_PTR(0x0040D150) = *(unsigned long long *)PS2_PTR(0x0040C5F8);
    *(unsigned long long *)PS2_PTR(0x0040D190) = *(unsigned long long *)PS2_PTR(0x0040C5F8);
    *(unsigned long long *)PS2_PTR(0x0040D110) = *(unsigned long long *)PS2_PTR(0x0040C600);
    *(unsigned long long *)PS2_PTR(0x0040D1D0) = *(unsigned long long *)PS2_PTR(0x0040C5F0);
    for (i = 0; i < 0x8F; i++)
        *(u8 *)PS2_PTR(0x00733550 + i) = 0;
    if ((*(u32 *)PS2_PTR(0x00669F60) & 2) == 0)
        *(u8 *)PS2_PTR(0x00733551) = 0xFF;
    for (i = 0; i < 4; i++)
        func_002083E0((float)(int)(i + 1) * 0.2f, (float *)PS2_PTR(0x00733510 + i * 0x10));
}

extern int g_0045D490, g_0045CDAC;       /* (small data) */
extern u8 g_00740530[];                  /* the four ribbon records */

/* 0x0021A320, 0x88 bytes, matching. Resets the four ribbon records (0x1D00 bytes from 0x00740530): index,
 * and the headers of their two VIF strips (+0x4C0, +0x10E0); 0x0045D490 = 0, 0x0045CDAC = 4. */
void func_0021A320(void)
{
    u32 i;

    g_0045D490 = 0;
    g_0045CDAC = 4;
    for (i = 0; i < 4; i++) {
        u32 *r = (u32 *)(g_00740530 + i * 0x1D00);

        func_00118850((u8 *)r, 0x1D00);
        r[0] = i;
        r[0x130] = 0;
        r[0x131] = 0;
        r[0x132] = 0x11000000;
        r[0x133] = 0x6CC10018;
        r[0x438] = 0;
        r[0x439] = 0;
        r[0x43A] = 0x11000000;
        r[0x43B] = 0x6CC10018;
    }
}
