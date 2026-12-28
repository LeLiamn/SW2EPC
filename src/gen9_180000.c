/*
 * gen9_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 10 % of the original. Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

extern u8 g_00669D81[];
extern u8 g_00669DB8[];
extern u8 g_0068F0F8[];
extern u8 g_0072D0F0[0x3C];
extern u8 g_0072D0F8[0x2C];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045D410;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */
#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */
#define g_700001D4 (*(int *)PS2_PTR(0x700001D4))   /* (scratchpad) */
#define g_700001D8 (*(int *)PS2_PTR(0x700001D8))   /* (scratchpad) */
#define g_700001DC (*(int *)PS2_PTR(0x700001DC))   /* (scratchpad) */
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */


/* 0x001C6960, 0x158 bytes, matching. */
void func_001C6960(void)
{
    func_00253480();
    if (*(u32 *)(g_0072D0F0 + 0x14) != 0) {
        g_70000D60 = 5;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x8) != 0) {
        g_70000D60 = 2;
        func_001C6830();
    }
    if (*(u32 *)g_0072D0F0 != 0) {
        g_70000D60 = 0;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x4) != 0) {
        g_70000D60 = 1;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x34) != 0) {
        g_70000D60 = 0xD;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x18) != 0) {
        g_70000D60 = 6;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x28) != 0) {
        g_70000D60 = 10;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x38) != 0) {
        g_70000D60 = 0xE;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x10) != 0) {
        g_70000D60 = 4;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0xC) != 0) {
        g_70000D60 = 3;
        func_001C6830();
    }
}

/* 0x001C6AC0, 0x1B8 bytes, matching. */
void func_001C6AC0(void)
{
    func_00253480();
    if (*(u32 *)(g_0072D0F0 + 0x14) != 0) {
        g_70000D60 = 5;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x1C) != 0) {
        g_70000D60 = 7;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x24) != 0) {
        g_70000D60 = 9;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x20) != 0) {
        g_70000D60 = 8;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x8) != 0) {
        g_70000D60 = 2;
        func_001C6830();
    }
    if (*(u32 *)g_0072D0F0 != 0) {
        g_70000D60 = 0;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x4) != 0) {
        g_70000D60 = 1;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x34) != 0) {
        g_70000D60 = 0xD;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x18) != 0) {
        g_70000D60 = 6;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x28) != 0) {
        g_70000D60 = 10;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x38) != 0) {
        g_70000D60 = 0xE;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x10) != 0) {
        g_70000D60 = 4;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0xC) != 0) {
        g_70000D60 = 3;
        func_001C6830();
    }
}

/* 0x001C6C80, 0x1B8 bytes, matching. */
void func_001C6C80(void)
{
    func_00253480();
    if (*(u32 *)(g_0072D0F0 + 0x1C) != 0) {
        g_70000D60 = 7;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x20) != 0) {
        g_70000D60 = 8;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x8) != 0) {
        g_70000D60 = 2;
        func_001C6830();
    }
    if (*(u32 *)g_0072D0F0 != 0) {
        g_70000D60 = 0;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x4) != 0) {
        g_70000D60 = 1;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x34) != 0) {
        g_70000D60 = 0xD;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x14) != 0) {
        g_70000D60 = 5;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x24) != 0) {
        g_70000D60 = 9;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x18) != 0) {
        g_70000D60 = 6;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x28) != 0) {
        g_70000D60 = 10;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x38) != 0) {
        g_70000D60 = 0xE;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x10) != 0) {
        g_70000D60 = 4;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0xC) != 0) {
        g_70000D60 = 3;
        func_001C6830();
    }
}

/* 0x001C6E40, 0x158 bytes, matching. */
void func_001C6E40(void)
{
    func_00253480();
    if (*(u32 *)(g_0072D0F0 + 0x24) != 0) {
        g_70000D60 = 9;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x8) != 0) {
        g_70000D60 = 2;
        func_001C6830();
    }
    if (*(u32 *)g_0072D0F0 != 0) {
        g_70000D60 = 0;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x4) != 0) {
        g_70000D60 = 1;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x34) != 0) {
        g_70000D60 = 0xD;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x18) != 0) {
        g_70000D60 = 6;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x28) != 0) {
        g_70000D60 = 10;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x38) != 0) {
        g_70000D60 = 0xE;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0x10) != 0) {
        g_70000D60 = 4;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F0 + 0xC) != 0) {
        g_70000D60 = 3;
        func_001C6830();
    }
}

/* 0x001C6FA0, 0xB4 bytes, matching. */
void func_001C6FA0(void)
{
    if (*(u32 *)g_0072D0F8 != 0) {
        g_70000D60 = 2;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F8 + 0x8) != 0) {
        g_70000D60 = 4;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F8 + 0x20) != 0) {
        g_70000D60 = 10;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F8 + 0x24) != 0) {
        g_70000D60 = 0xB;
        func_001C6830();
    }
    if (*(u32 *)(g_0072D0F8 + 0x28) != 0) {
        g_70000D60 = 0xC;
        func_001C6830();
    }
}

/* 0x001F70A0, 0x118 bytes, matching. */
void func_001F70A0(int param_1, int param_2, int param_3)
{
    u32 uVar1;

    uVar1 = (param_1 * 2 + 7U >> 3) + 0xF & 0xFFFFFFF0;
    if (*(u32 *)g_00669DB8 != 2) {
        g_700001D0 = PS2_ADDR(func_00102D30(param_1 * 0x70));
        g_700001D4 = PS2_ADDR(func_00102DB0(0x10, param_3 << 5));
        g_700001D8 = PS2_ADDR(func_00102D30(param_2 << 3));
        g_700001DC = PS2_ADDR(func_00102D30(0x9C4));
        g_0045D410 = PS2_ADDR(func_00102DB0(0x10, uVar1));
    }
    func_00118850((u8 *)PS2_PTR(g_700001D0), param_1 * 0x70);
    func_00118850((u8 *)PS2_PTR(g_700001D8), param_2 << 3);
    func_00118850((u8 *)PS2_PTR(g_700001D4), param_3 << 5);
    func_00118850((u8 *)PS2_PTR(g_700001DC), 0x9C4);
    func_00118850((u8 *)PS2_PTR(g_0045D410), uVar1);
}

/* Signed one-bit flags of a byte. */
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1; } AiBits;

/* The game's random step (0-0xFFFF), and a chance of `n` in 100. */
#define AI_RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 16) & 0xFFFF)
static inline int ai_chance(u32 n)
{
    return AI_RANDOM() % 100 < n;
}

static inline float ai_within(float v, float lo, float hi)
{
    return f_max(f_min(hi, v), lo);
}

/* Soldier `s` keeps distance `v` (+0x90, 1-24), flagged at +0xA9. */
static inline void ai_keep(u8 *s, float v)
{
    *(float *)(s + 0x90) = ai_within(v, 1.0f, 24.0f);
    s[0xA9] = 1;
}

/* 0x00239AD0, 0x1A4 bytes, matching. Soldier `s` near its enemy, by its chance row (0x001F14E0): with its
 * record's flag +0x19D bit 3, it goes for the move 0x00239980 (always when +0xE8 bit 0 is set, else
 * chance +1) or waits (chances +0 then +3, 0x00238AE0); without it, 0x002399E0 with a chance growing
 * with the level 0x00669D81. Else 0x00206080. */
void func_00239AD0(u8 *s)
{
    u8 *c = (u8 *)func_001F14E0(s);
    u8 *a = (u8 *)PS2_PTR(*(u32 *)(s + 0x14));

    if (((AiBits *)(a + 0x19D))->f3) {
        if (a[0xE8] & 1) {
            func_00239980(s);
            return;
        }
        if (ai_chance(c[1])) {
            func_00239980(s);
            return;
        }
        if (ai_chance(c[0]) || ai_chance(c[3])) {
            func_00238AE0(s, 0x5A);
            ai_keep(s, 24.0f);
            return;
        }
    } else {
        int d = g_00669D81[0] + 2;

        d *= d;
        if (ai_chance(d * 2)) {
            func_002399E0(PS2_ADDR(s));
            return;
        }
    }
    func_00206080(s);
}

/* 0x002A9660, 0x6AC bytes, matching. Fills the 9 sprites `p` (0x50 bytes each) of a frame around w x h at
 * (x, y), depth z, alpha `a`, with the picture `img` (32 x 28 texels cut in 3 x 3). */
#define FR_SY(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define FR_XY(px, yy) \
    ((long long)(0xFFFE - z) << 0x20 | ((long long)(px) \
     | (long long)((yy) / g_70000154 + 0x8000) << 0x10))
#define FR_SPRITE(k, uv0, uv1, xa, ya, xb, yb) \
    *(unsigned long long *)(p + (k) * 0x50 + 0x20) = (long long)a << 0x18 | 0x3F80000000808080; \
    *(unsigned long long *)(p + (k) * 0x50 + 0x28) = uv0; \
    *(unsigned long long *)(p + (k) * 0x50 + 0x38) = uv1; \
    yy = FR_SY(ya) * 0x10 - 0xE00; \
    *(unsigned long long *)(p + (k) * 0x50 + 0x30) = FR_XY(xa, yy); \
    yy = FR_SY(yb) * 0x10 - 0xE00; \
    *(unsigned long long *)(p + (k) * 0x50 + 0x40) = FR_XY(xb, yy)
void func_002A9660(int img, u8 *p, int x, int y, int z, int w, int h, int a)
{
    int yy;
    int x2;
    int x3;

    func_00106F10((u8 *)PS2_PTR(img));
    x2 = (x + 0x10 + w) * 0x10 + 0x7000;
    x3 = (x + 0x18 + w) * 0x10 + 0x7000;
    FR_SPRITE(0, 0x80008, 0x880108, (x) * 0x10 + 0x7000, y, (x + 0x10) * 0x10 + 0x7000, y + 8);
    FR_SPRITE(1, 0x80108, 0x880188, (x + 0x10) * 0x10 + 0x7000, y, x2, y + 8);
    FR_SPRITE(2, 0x80188, 0x880208, x2, y, x3, y + 8);
    FR_SPRITE(3, 0x880008, 0x1480108, (x) * 0x10 + 0x7000, y - 4 + h, (x + 0x10) * 0x10 + 0x7000, y + 8 + h);
    FR_SPRITE(4, 0x880108, 0x1480188, (x + 0x10) * 0x10 + 0x7000, y + 8, x2, y + 8 + h);
    FR_SPRITE(5, 0x880188, 0x1480208, x2, y + 8, x3, y + 8 + h);
    FR_SPRITE(6, 0x1480008, 0x1C80108, (x) * 0x10 + 0x7000, y + 8 + h, (x + 0x10) * 0x10 + 0x7000, y + 0x10 + h);
    FR_SPRITE(7, 0x1480108, 0x1C80188, (x + 0x10) * 0x10 + 0x7000, y + 8 + h, x2, y + 0x10 + h);
    FR_SPRITE(8, 0x1480188, 0x1C80208, x2, y + 8 + h, x3, y + 0x10 + h);
}

/* 0x002B55E0, 0x288 bytes, matching. */
void func_002B55E0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
    unsigned long long rgbaq;
    int y0;
    int wd;
    int xx;

    y0 = param_4 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_7 = param_7 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    wd = param_6 - 0x30;
    rgbaq = (long long)param_8 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x80008;
    *(unsigned long long *)(param_1 + 0x38) = 0x880188;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_5) << 0x20 | ((long long)(param_3 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_5) << 0x20 | ((long long)((param_3 + 0x18) * 0x10 + 0x7000)
        | (long long)(((param_7 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x80188;
    *(unsigned long long *)(param_1 + 0x88) = 0x880208;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_5) << 0x20 | ((long long)((param_3 + 0x18) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    xx = (wd + (param_3 + 0x18)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_5) << 0x20 | ((long long)xx
        | (long long)(((param_7 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x80208;
    *(unsigned long long *)(param_1 + 0xD8) = 0x880388;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_5) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_5) << 0x20 | ((long long)((param_3 + 0x30 + wd) * 0x10 + 0x7000)
        | (long long)(((param_7 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002B59D0, 0x288 bytes, matching. */
void func_002B59D0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long rgbaq;
    int y0;
    int wd;
    int xx;

    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    wd = param_5 - 0x40;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x80008;
    *(unsigned long long *)(param_1 + 0x38) = 0x3F80208;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x20) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x80208;
    *(unsigned long long *)(param_1 + 0x88) = 0x3F804E8;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x20) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    xx = (wd + (param_2 + 0x20)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x804E8;
    *(unsigned long long *)(param_1 + 0xD8) = 0x3F806E8;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x40 + wd) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002B5D70, 0x288 bytes, matching. */
void func_002B5D70(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long rgbaq;
    int y0;
    int wd;
    int xx;

    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    wd = param_5 - 0x10;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x80008;
    *(unsigned long long *)(param_1 + 0x38) = 0x1C80088;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 8) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x80088;
    *(unsigned long long *)(param_1 + 0x88) = 0x1C80108;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 8) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    xx = (wd + (param_2 + 8)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x80108;
    *(unsigned long long *)(param_1 + 0xD8) = 0x1C80188;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10 + wd) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002C66A0, 0x32C bytes, matching. */
void func_002C66A0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long tex;
    unsigned long long rgbaq;
    int y0;
    int wd;
    int xx;

    tex = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F5B);
    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    if (param_5 < 0x20) {
        param_5 = 0x20;
    }
    if (param_6 < 0x10) {
        param_6 = 0x10;
    }
    *(unsigned long long *)(param_1 + 0x18) = tex;
    wd = param_5 - 0x20;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x7880008;
    *(unsigned long long *)(param_1 + 0x38) = 0x9080108;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x68) = tex;
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x7880108;
    *(unsigned long long *)(param_1 + 0x88) = 0x9080188;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    xx = (wd + (param_2 + 0x10)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xB8) = tex;
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x7880188;
    *(unsigned long long *)(param_1 + 0xD8) = 0x9080288;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x20 + wd) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002C7410, 0x614 bytes, matching. */
void func_002C7410(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long tex;
    unsigned long long rgbaq;
    int y0;
    int wd;
    int hd;
    int xx;
    int x3;

    tex = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F5F);
    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    if (param_5 < 0x20) {
        param_5 = 0x20;
    }
    if (param_6 < 0x10) {
        param_6 = 0x10;
    }
    wd = param_5 - 0x20;
    *(unsigned long long *)(param_1 + 0x18) = tex;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x4880D08;
    *(unsigned long long *)(param_1 + 0x38) = 0x5080E08;
    hd = param_6 - 0x10;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((y0 + 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x68) = tex;
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x4880E08;
    *(unsigned long long *)(param_1 + 0x88) = 0x5080E88;
    xx = (wd + (param_2 + 0x10)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((y0 + 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xB8) = tex;
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x4880E88;
    *(unsigned long long *)(param_1 + 0xD8) = 0x5080F88;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    x3 = (param_2 + 0x20 + wd) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)x3
        | (long long)(((y0 + 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x108) = tex;
    *(unsigned long long *)(param_1 + 0x110) = rgbaq;
    *(unsigned long long *)(param_1 + 0x118) = 0x5080D08;
    *(unsigned long long *)(param_1 + 0x128) = 0x5880E08;
    *(unsigned long long *)(param_1 + 0x120) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)(((y0 + 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x130) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((hd + (y0 + 8)) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x158) = tex;
    *(unsigned long long *)(param_1 + 0x160) = rgbaq;
    *(unsigned long long *)(param_1 + 0x168) = 0x5080E08;
    *(unsigned long long *)(param_1 + 0x178) = 0x5880E88;
    *(unsigned long long *)(param_1 + 0x170) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((y0 + 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x180) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((hd + (y0 + 8)) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x1A8) = tex;
    *(unsigned long long *)(param_1 + 0x1B0) = rgbaq;
    *(unsigned long long *)(param_1 + 0x1B8) = 0x5080E88;
    *(unsigned long long *)(param_1 + 0x1C8) = 0x5880F88;
    *(unsigned long long *)(param_1 + 0x1C0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((y0 + 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x1D0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)x3
        | (long long)(((hd + (y0 + 8)) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x1F8) = tex;
    *(unsigned long long *)(param_1 + 0x200) = rgbaq;
    *(unsigned long long *)(param_1 + 0x208) = 0x5880D08;
    *(unsigned long long *)(param_1 + 0x218) = 0x6080E08;
    *(unsigned long long *)(param_1 + 0x210) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)(((y0 + param_6 - 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x220) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((y0 + param_6) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x248) = tex;
    *(unsigned long long *)(param_1 + 0x250) = rgbaq;
    *(unsigned long long *)(param_1 + 0x258) = 0x5880E08;
    *(unsigned long long *)(param_1 + 0x268) = 0x6080E88;
    *(unsigned long long *)(param_1 + 0x260) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((y0 + param_6 - 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x270) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((y0 + param_6) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x298) = tex;
    *(unsigned long long *)(param_1 + 0x2A0) = rgbaq;
    *(unsigned long long *)(param_1 + 0x2A8) = 0x5880E88;
    *(unsigned long long *)(param_1 + 0x2B8) = 0x6080F88;
    *(unsigned long long *)(param_1 + 0x2B0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((y0 + param_6 - 8) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x2C0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)x3
        | (long long)(((y0 + param_6) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002C81D0, 0x32C bytes, matching. */
void func_002C81D0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long tex;
    unsigned long long rgbaq;
    int y0;
    int wd;
    int xx;

    tex = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F5E);
    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    if (param_5 < 0x20) {
        param_5 = 0x20;
    }
    if (param_6 < 0x18) {
        param_6 = 0x18;
    }
    *(unsigned long long *)(param_1 + 0x18) = tex;
    wd = param_5 - 0x20;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x6080808;
    *(unsigned long long *)(param_1 + 0x38) = 0x7780908;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x68) = tex;
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x6080908;
    *(unsigned long long *)(param_1 + 0x88) = 0x7780988;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    xx = (wd + (param_2 + 0x10)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xB8) = tex;
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x6080988;
    *(unsigned long long *)(param_1 + 0xD8) = 0x7780A88;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x20 + wd) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002C8BC0, 0x32C bytes, matching. */
void func_002C8BC0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long tex;
    unsigned long long rgbaq;
    int y0;
    int wd;
    int xx;

    tex = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F5E);
    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    if (param_5 < 0x20) {
        param_5 = 0x20;
    }
    if (param_6 < 0x18) {
        param_6 = 0x18;
    }
    *(unsigned long long *)(param_1 + 0x18) = tex;
    wd = param_5 - 0x20;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x6080808;
    *(unsigned long long *)(param_1 + 0x38) = 0x7580908;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x68) = tex;
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x6080908;
    *(unsigned long long *)(param_1 + 0x88) = 0x7580988;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    xx = (wd + (param_2 + 0x10)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xB8) = tex;
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x6080988;
    *(unsigned long long *)(param_1 + 0xD8) = 0x7580A88;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x20 + wd) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002C9D30, 0x32C bytes, matching. */
void func_002C9D30(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long tex;
    unsigned long long rgbaq;
    int y0;
    int hd;
    int yy;

    tex = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F62);
    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    if (param_5 < 0) {
        param_5 = 0;
    }
    if (param_6 < 0x1A) {
        param_6 = 0x1A;
    }
    *(unsigned long long *)(param_1 + 0x18) = tex;
    hd = param_6 - 0x20;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x9081008;
    *(unsigned long long *)(param_1 + 0x38) = 0xA081088;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_5 + param_2) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x68) = tex;
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0xA081008;
    *(unsigned long long *)(param_1 + 0x88) = 0xA881088;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)(((y0 + 0x10) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_5 + param_2) * 0x10 + 0x7000)
        | (long long)(((hd + (y0 + 0x10)) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    yy = (hd + (y0 + 0x10)) * 0x10 - 0xE00;
    *(unsigned long long *)(param_1 + 0xB8) = tex;
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0xA881008;
    *(unsigned long long *)(param_1 + 0xD8) = 0xB881088;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)(yy / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_5 + param_2) * 0x10 + 0x7000)
        | (long long)(((y0 + 0x20 + hd) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002CA160, 0x32C bytes, matching. */
void func_002CA160(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    unsigned long long tex;
    unsigned long long rgbaq;
    int y0;
    int wd;
    int xx;

    tex = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F62);
    y0 = param_3 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    param_6 = param_6 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    if (param_5 < 0x20) {
        param_5 = 0x20;
    }
    if (param_6 < 2) {
        param_6 = 2;
    }
    *(unsigned long long *)(param_1 + 0x18) = tex;
    wd = param_5 - 0x20;
    rgbaq = (long long)param_7 << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(param_1 + 0x20) = rgbaq;
    *(unsigned long long *)(param_1 + 0x28) = 0x1A080008;
    *(unsigned long long *)(param_1 + 0x38) = 0x1A880108;
    *(unsigned long long *)(param_1 + 0x30) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)(param_2 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x40) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0x68) = tex;
    *(unsigned long long *)(param_1 + 0x70) = rgbaq;
    *(unsigned long long *)(param_1 + 0x78) = 0x1A080108;
    *(unsigned long long *)(param_1 + 0x88) = 0x1A880188;
    *(unsigned long long *)(param_1 + 0x80) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x10) * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    xx = (wd + (param_2 + 0x10)) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x90) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xB8) = tex;
    *(unsigned long long *)(param_1 + 0xC0) = rgbaq;
    *(unsigned long long *)(param_1 + 0xC8) = 0x1A080188;
    *(unsigned long long *)(param_1 + 0xD8) = 0x1A880288;
    *(unsigned long long *)(param_1 + 0xD0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)xx
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    *(unsigned long long *)(param_1 + 0xE0) = (long long)(0xFFFE - param_4) << 0x20 | ((long long)((param_2 + 0x20 + wd) * 0x10 + 0x7000)
        | (long long)(((param_6 + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}
