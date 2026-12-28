/*
 * emp_screens.c - small pieces of the Empire screens between 0x003AF920 and 0x003BD240: the
 * players' tactic bits, the officer-list screen state (0x007BAF10), the screen textures
 * (0x0045D7FC) and their drawers, and the turn report state (0x007BB510). Original file names
 * unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_SCREENS_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003A0440   /* no mask */
int func_003A0440(int, int);
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"
void func_003B4A40(unsigned char *pack, int i, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   unsigned char alpha, int layer, int bright, int dim);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"
typedef unsigned long long u64;

extern u8 g_0045D7EC[2];                 /* (small data) the players' tactic bits */
extern int g_0045D7F0, g_0045D7F4;       /* (small data) */
#ifdef SW2E_PC
extern ps2ptr g_0045D7FC_a;                   /* (small data) the screen textures */
#define g_0045D7FC ((u8 *)PS2_PTR(g_0045D7FC_a))
#define g_0045D7FC_SET(v) (g_0045D7FC_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7FC;
#define g_0045D7FC_a (*(ps2ptr *)&g_0045D7FC)
#define g_0045D7FC_SET(v) (g_0045D7FC = (v))
#endif
extern char g_0045B6D8[];                /* the allocations' source name */
extern int (*g_0045B580[0x1D])(void), (*g_0045B620[0x1E])(void);
extern const short g_0045B600[][2], g_0045B610[][2];
extern int g_0045BBD0[0xC];
extern u8 g_007BAF10[], g_007BB510[];
extern u8 g_0043C5A8[0x4];
int func_001204B0(char *buf, const char *fmt, ...);

extern int g_007BAF1C[];

/* A flag byte: the original writes its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

/* Two 0x20-byte records at 0x007BAED8: a float and a flag byte at +5. */
typedef struct {
    float f;
    u8 b4;
    Bits8 flags;
    u8 pad[0x1A];
} Rec7BAED8;

extern Rec7BAED8 g_007BAED8[2];

#define TEX g_0045D7FC
#define TEX_SET(v) g_0045D7FC_SET(v)

int func_0039B980(void);
void func_003B9D80(void);
void func_003B9E00(void);
void func_003B9ED0(void);
void func_003B9FD0(void);
int func_003BB8E0(u8 k, int a);

/* 0x003AF920, 0x38 bytes, matching. */
void func_003AF920(void)
{
    if (func_0039B980() == 1) {
        func_003A9480(0);
        func_003AE8E0(8);
    }
}

/* 0x003AFAE0, 0x20 bytes, matching. */
void func_003AFAE0(void)
{
    func_00118850(g_0045D7EC, 2);
}

/* 0x003AFB00, 0x44 bytes, matching. */
int func_003AFB00(u32 s, u32 k)
{
    if (s < 2 && k < 5)
        goto yes;
    return 0;
yes:
    return (g_0045D7EC[s] & 1 << k) != 0;
}

/* 0x003AFB50, 0x78 bytes, matching. */
void func_003AFB50(u32 s, u32 k, int on)
{
    if (s >= 2 || k >= 5)
        return;
    if (on != 0)
        g_0045D7EC[s] |= 1 << k;
    else
        g_0045D7EC[s] &= ~(1 << k);
}

/* 0x003AFD40, 0x28 bytes, matching. */
int func_003AFD40(u32 s)
{
    return func_0036F5C0(func_0035D5A0(s)) != 0;
}

/* 0x003AFD70, 0x20 bytes, matching. */
int func_003AFD70(int s)
{
    return func_0036F5E0(s) != 0;
}

/* 0x003B0310, 0x30 bytes, matching. */
int func_003B0310(u8 *o)
{
    u32 u = *(u32 *)(o + 0x10);    /* the officer's unit */

    if (u == 0)
        return 0x19F;
    return func_0034A790(PS2_PTR(u));
}

/* 0x003B0470, 0x5CC bytes, matching. Whether officer `b` belongs to group `k`. */
int func_003B0470(u32 k, int b)
{
    switch (k) {
    case 0:
        if (b >= 0x87 && b <= 0x91)
            return 1;
        if (b == 0xAC)
            return 1;
        return b == 0x145;
    case 1:
        if (b >= 0x92 && b <= 0x9D)
            return 1;
        return 0;
    case 2:
        if (b >= 0x9E && b <= 0xAB)
            return 1;
        if (b == 0x14F)
            return 1;
        return 0;
    case 3:
        if (b >= 0xAD && b <= 0xB0)
            return 1;
        if (b == 0xB3)
            return 1;
        return 0;
    case 4:
        if (b >= 0xB4 && b <= 0xBF)
            return 1;
        if (b == 0x146)
            return 1;
        return 0;
    case 5:
        if (b >= 0xC0 && b <= 0xC3)
            return 1;
        if (b == 0xFE)
            return 1;
        return 0;
    case 6:
        if (b >= 0xC4 && b <= 0xC7)
            return 1;
        return 0;
    case 7:
        if (b >= 0xC8 && b <= 0xCA)
            return 1;
        return 0;
    case 8:
        if (b >= 0xCB && b <= 0xD2)
            return 1;
        if (b == 0x149)
            return 1;
        return b == 0x15D;
    case 9:
        if (b >= 0x147 && b <= 0x148)
            return 1;
        if (b == 0xD3)
            return 1;
        if (b == 0xD4)
            return 1;
        if (b == 0x14A)
            return 1;
        return 0;
    case 10:
        if (b >= 0xD5 && b <= 0xDB)
            return 1;
        return 0;
    case 11:
        if (b >= 0xDC && b <= 0xE1)
            return 1;
        return 0;
    case 12:
        if (b >= 0xE2 && b <= 0xED)
            return 1;
        return 0;
    case 13:
        if (b >= 0xEE && b <= 0xF9)
            return 1;
        if (b == 0xFB)
            return 1;
        return b == 0xFC;
    case 14:
        if (b >= 0xFF && b <= 0x10A)
            return 1;
        return 0;
    case 15:
        if (b >= 0x10B && b <= 0x112)
            return 1;
        return 0;
    case 16:
        if (b >= 0x113 && b <= 0x11B)
            return 1;
        return 0;
    case 17:
        if (b >= 0x11C && b <= 0x121)
            return 1;
        if (b == 0x12D)
            return 1;
        return 0;
    case 18:
        if (b >= 0x122 && b <= 0x12B)
            return 1;
        if (b == 0xFA)
            return 1;
        if (b == 0xFD)
            return 1;
        if (b == 0x14E)
            return 1;
        return 0;
    case 19:
        if (b >= 0x12E && b <= 0x133)
            return 1;
        if (b == 0x12C)
            return 1;
        return 0;
    case 20:
        if (b >= 0x134 && b <= 0x142)
            return 1;
        return 0;
    case 21:
        if (b >= 0x143 && b <= 0x144)
            return 1;
        return 0;
    case 22:
        if (b >= 0x14B && b <= 0x14D)
            return 1;
        return 0;
    case 23:
        if (b >= 0x150 && b <= 0x156)
            return 1;
        return 0;
    case 24:
        if (b >= 0x157 && b <= 0x159)
            return 1;
        return 0;
    case 25:
        if (b >= 0x15E && b <= 0x166)
            return 1;
        return 0;
    case 26:
        return b == 0x167;
    case 27:
        if (b >= 0x168 && b <= 0x16B)
            return 1;
        return 0;
    case 28:
        if (b >= 0x15A && b <= 0x15C)
            return 1;
        if (b == 0x16C)
            return 1;
        return 0;
    }
    return 0;
}

/* 0x003B0B90, 0x38 bytes, matching. */
int func_003B0B90(void)
{
    if (func_0032BC30() != 5) {
        g_0045D7F4 = 1;
        func_0032D150();
    }
    return 1;
}

/* 0x003B0BD0, 0x34 bytes, matching. */
char *func_003B0BD0(int k)
{
    if (k < 0x1C)
        return func_002F2970(k);
    return func_00372740(k);
}

/* 0x003B0DA0, 0x48 bytes, matching. */
void func_003B0DA0(void)
{
    func_002ED190(0x25);
    g_007BAED8[1].flags.f0 = 0;
    g_007BAED8[1].f = 1.0f;
}

/* 0x003B0DF0, 0x48 bytes, matching. */
void func_003B0DF0(void)
{
    func_002ED190(0x26);
    g_007BAED8[0].flags.f0 = 0;
    g_007BAED8[0].f = 1.0f;
}

/* 0x003B1470, 0x1C bytes, matching. */
void func_003B1470(void)
{
    func_0032BB70();
}

/* 0x003B2000, 0xC bytes, matching. */
u8 *func_003B2000(void)
{
    return g_007BAF10;
}

/* 0x003B20F0, 0x44 bytes, matching. */
void func_003B20F0(void)
{
    if (*(int *)(func_003B2000() + 0xC) == 0) {
        func_0032E830();
        *(int *)(func_003B2000() + 0xC) = 1;
        g_0045D7F0 = 0;
    }
}

/* 0x003B2140, 0x30 bytes, matching. */
void func_003B2140(void)
{
    func_003B1490(g_007BAF10, (*g_007BAF1C));
    func_003B0A40();
}

/* 0x003B2170, 0x24 bytes, matching. */
void func_003B2170(void)
{
    func_0032F530();
    func_0032F640();
}

/* 0x003B2200, 0x44 bytes, matching. */
void func_003B2200(void)
{
    if (g_0045D7F0 == 0 && func_00102960(0) != 0) {
        func_0032B990();
        g_0045D7F0 = 1;
        func_001037F0(1);
    }
}

/* 0x003B2250, 0x68 bytes, matching. */
void func_003B2250(void)
{
    switch (g_0045D7F4) {
    case 0:
        func_003B0E40();
        break;
    case 1:
        func_003B1320();
        break;
    case 2:
        func_003B1470();
        break;
    }
}

/* 0x003B22C0, 0x74 bytes, matching. */
int func_003B22C0(float dt)
{
    switch (g_0045D7F4) {
    case 0:
        func_003B14E0();
        break;
    case 1:
        func_003B1A90();
        break;
    case 2:
        func_003B0B90();
        break;
    }
    func_003B2200();
    return 1;
}

/* 0x003B2340, 0x1C bytes, matching. */
u8 *func_003B2340(void)
{
    return func_00390940();
}

/* 0x003B2360, 0x30 bytes, matching. */
void func_003B2360(u16 *out, int k)
{
    out[0] = g_0045B600[k][0];
    out[1] = g_0045B600[k][1];
}

/* 0x003B2390, 0x30 bytes, matching. */
void func_003B2390(u16 *out, int k)
{
    out[0] = g_0045B610[k][0];
    out[1] = g_0045B610[k][1];
}

/* 0x003B23C0, 0x124 bytes, matching. */
int func_003B23C0(u32 k)
{
    /* the jump table at 0x0045B620 */
    switch (k) {
    case 0:
        return 68;
    case 1:
        return 46;
    case 2:
        return 63;
    case 3:
        return 60;
    case 4:
        return 50;
    case 5:
        return 54;
    case 6:
        return 61;
    case 7:
        return 51;
    case 8:
        return 45;
    case 9:
        return 69;
    case 10:
        return 62;
    case 11:
        return 56;
    case 12:
        return 49;
    case 13:
        return 48;
    case 14:
        return 70;
    case 15:
        return 64;
    case 16:
        return 66;
    case 17:
        return 47;
    case 18:
        return 58;
    case 19:
        return 65;
    case 20:
        return 57;
    case 21:
        return 44;
    case 22:
        return 53;
    case 23:
        return 52;
    case 24:
        return 55;
    case 28:
        return 59;
    case 27:
        return 67;
    case 26:
        return 44;
    case 29:
        return 47;
    case 25:
        return 53;
    }
    return 0;
}

/* 0x003B3470, 0x24 bytes, matching. */
void func_003B3470(void)
{
    u8 *p = func_003B2340();

    *(int *)(p + 0x158) = 0x70;
}

/* 0x003B38F0, 0x48 bytes, matching. Loads the screen textures. */
void func_003B38F0(void)
{
    TEX_SET(func_001026D0(1, 0x89, 0, 1, 0, 0, g_0045B6D8, 0x159));
    func_00102960(1);
}

/* 0x003B3940, 0x2C bytes, matching. */
void func_003B3940(void)
{
    if (TEX != 0) {
        func_00102EC0(TEX);
        TEX_SET(0);
    }
}

/* 0x003B3970, 0x24 bytes, matching. */
void func_003B3970(int x, int y, int a, int k)
{
    func_003B39A0(x, y, a, 0x18, 0x18, k);
}

/* 0x003B4720, 0x20 bytes, matching. */
void func_003B4720(int x, int y, int a, int b)
{
    func_003B4740(x, y, a, b, 1, 0);
}

/* 0x003B4DE0, 0x68 bytes, matching. */
void func_003B4DE0(int x, int y, int a, u8 p3, int p4, int p5, int p6)
{
    func_003B4A40(TEX, 10, x, y, a, 0x78, 0x18, 0, 0, 0x78, 0x18, p3, p4 & 0xFF, p5, p6);
}

/* 0x003B4E50, 0x68 bytes, matching. */
void func_003B4E50(int x, int y, int a, int p3, int p4, int p5, int p6)
{
    func_003B4A40(TEX, 0xC, x, y, a, 0x80, 0x20, 0, p4 * 0x20, 0x80, 0x20, 0x80, p3, p5, p6);
}

/* 0x003B51E0, 0x58 bytes, matching. */
void func_003B51E0(int x, int y, int a, int p3)
{
    func_001ABEA0(TEX, 0x15, x, y, a, 0x14, 0x14, 0, 0, 0x14, 0x14, 0x80, p3, 0);
}

/* 0x003B5240, 0x58 bytes, matching. */
void func_003B5240(int x, int y, int a, int p3)
{
    func_001ABEA0(TEX, 0x16, x, y, a, 0x18, 0x14, 0, 0, 0x18, 0x14, 0x80, p3, 0);
}

/* 0x003B52A0, 0x58 bytes, matching. */
void func_003B52A0(int x, int y, int a, int p3)
{
    func_001ABEA0(TEX, 0x1B, x, y, a, 0x18, 0x14, 0, 0, 0x18, 0x14, 0x80, p3, 0);
}

/* 0x003B5410, 0x64 bytes, matching. */
void func_003B5410(int x, int y, int a, int p3, int p4, int p5)
{
    func_001ABEA0(TEX, 0x23, x, y, a, 0x60, 0x18, 0, p5 * 0x18, 0x60, 0x18, p3, p4, 0);
}

/* 0x003B55A0, 0x40 bytes, matching. */
void func_003B55A0(int x, int y, int a, int p3)
{
    func_001ABE40(TEX, 0x25, x, y, a, 0x30, 0x10, 0x80, p3, 0);
}

/* 0x003B55E0, 0x40 bytes, matching. */
void func_003B55E0(int x, int y, int a, int p3)
{
    func_001ABE40(TEX, 0x26, x, y, a, 0x40, 0xF, 0x80, p3, 0);
}

/* 0x003B5620, 0x40 bytes, matching. */
void func_003B5620(int x, int y, int a, int p3)
{
    func_001ABE40(TEX, 0x27, x, y, a, 0x30, 0x10, 0x80, p3, 0);
}

/* 0x003B56E0, 0x68 bytes, matching. Draws icon `k` (row of 0x18 x 0x14 pictures) of the screen textures,
 * lit (0x2B) or not (0x2A). */
void func_003B56E0(int k, int lit, int x, int y, int z, int layer)
{
    func_001ABEA0(g_0045D7FC, lit != 0 ? 0x2B : 0x2A, x, y, z, 0x18, 0x14, 0, k * 20, 0x18, 0x14, 0x80, layer, 0);
}

/* 0x003B5750, 0x60 bytes, matching. */
void func_003B5750(int k, int x, int y, int a, int p4)
{
    func_001ABEA0(TEX, 0x2D, x, y, a, 0x40, 0x10, 0, k * 0x10, 0x40, 0x10, 0x80, p4, 0);
}

/* 0x003B57B0, 0x6C bytes, matching. */
void func_003B57B0(int k, int x, int y, int a, int p4, int p5)
{
    func_001ABEA0(TEX, 0x2E, x, y, a, 0x48, 0x14, 0, k * 0x14, 0x48, 0x14, p5 & 0xFF, p4, 0);
}

/* 0x003B58A0, 0x40 bytes, matching. */
void func_003B58A0(int x, int y, int a, int b, int p4)
{
    func_001ABE40(TEX, 0x46, x, y, a, 0x78, 0x10, b, p4, 0);
}

/* 0x003B58E0, 0x44 bytes, matching. */
void func_003B58E0(int x, int y, int a, int w, int h, int p5)
{
    func_001ABE40(TEX, 0x48, x, y, a, w, h, 0x80, p5, 0);
}

/* 0x003B5930, 0x40 bytes, matching. */
void func_003B5930(int x, int y, int a, int p3)
{
    func_001ABE40(TEX, 0x47, x, y, a, -1, -1, 0x80, p3, 0);
}

/* 0x003B5CA0, 0x1C bytes, matching. */
void func_003B5CA0(int v, int x, int y, int z, int alpha, int layer)
{
    func_003B5B30(v, x, y, z, alpha, layer, 0);
}

/* 0x003B5CC0, 0x90 bytes, matching. Draws value `v`'s stars (0x003B5CA0) and the horse badge 0x4A at
 * x + 0x24 (screen textures). */
void func_003B5CC0(int v, int x, int y, int z, int alpha, int layer)
{
    func_003B5CA0(v, x, y, z, alpha, layer);
    func_001ABEA0(g_0045D7FC, 0x4A, x + 0x24, y, z, 0x18, 0x10, 0xA0, 0, 0x18, 0x10, alpha, layer, 0);
}

/* 0x003B5DF0, 0x1C bytes, matching. */
void func_003B5DF0(int k, int x, int y, int z, int alpha, int layer)
{
    func_003B5D50(k, x, y, z, alpha, layer, 0);
}

/* 0x003B5E90, 0xC bytes, matching. */
u8 *func_003B5E90(void)
{
    return g_007BB510;
}

/* 0x003B6CD0, 0x3C bytes, matching. */
void func_003B6CD0(void)
{
    int *p = (int *)func_003B5E90();

    p[1] = 0;
    p[0x1C3] = 0;
    p[0x1C4] = 0;
    p[0x1C5] = 0;
    p[0x1C7] = 0;
    p[0x1C8] = 0;
    p[0] = 1;
}

/* 0x003B9760, 0x8 bytes, matching. */
void func_003B9760(void)
{
}

/* 0x003BA160, 0x34 bytes, matching. */
void func_003BA160(void)
{
    func_003B9D80();
    func_003B9E00();
    func_003B9ED0();
    func_003B9FD0();
}

/* 0x003BA790, 0x58 bytes, matching. */
int func_003BA790(int o)
{
    int v = func_002F27D0(o);

    if (v != 0xAF && v != 0xAE && v != 0xAB && v != 0xF)
        return 0;
    return 1;
}

/* 0x003BA8C0, 0x28 bytes, matching. */
void func_003BA8C0(int v)
{
    *(int *)(func_003B5E90() + 0x75C) = v;
}

/* 0x003BAB40, 0x30 bytes, matching. */
int func_003BAB40(int k)
{
    return *(int *)(func_00329850() + k * 0x20);
}

/* 0x003BBFA0, 0x30 bytes, matching. */
void func_003BBFA0(void)
{
    u8 *p = func_003B5E90();

    if (p != 0)
        func_003BB8E0(p[0x763], 2);
}

/* 0x003BCA80, 0x1C bytes, matching. */
u8 *func_003BCA80(void)
{
    return func_00390940();
}

/* 0x003BCAA0, 0x3C bytes, matching. */
static int func_003BCAA0(int k)
{
    if (k >= 0 && k <= 0xB)
        return g_0045BBD0[k];
    return g_0045BBD0[0];
}

/* 0x003BCAE0, 0x4C bytes, matching. The bigger of entries k and k + 1 of the table func_003BCAA0 reads. */
static int func_003BCAE0(int k)
{
    int a = func_003BCAA0(k);

    if (func_003BCAA0(k + 1) < a)
        return func_003BCAA0(k);
    return func_003BCAA0(k + 1);
}

/* 0x003BD160, 0xAC bytes, matching. */
void func_003BD160(void)
{
    u8 *p = func_003BCA80();                /* (kept in t0 across the calls) */
    int y = *(int *)(p + 0x14) * 0x18 + 0x60;   /* (a3) */
    int w = func_003BCAE0(*(u32 *)(p + 0x150));

    *(u16 *)(p + 0x13c) = 0x10;
    *(u16 *)(p + 0x13e) = y;
    *(u16 *)(p + 0x140) = w;
    *(u16 *)(p + 0x142) = 0x18;
    *(u16 *)(p + 0x144) = 0x10;
    *(u16 *)(p + 0x146) = y;
    *(u16 *)(p + 0x148) = w;
    *(u16 *)(p + 0x14a) = 0x18;
    *(u8 *)(p + 0x14e) = 0;
    *(u8 *)(p + 0x14f) = 0;
    *(u8 *)(p + 0x14c) = 0x80;
    *(u8 *)(p + 0x14d) = 0x80;
    w = func_003BCAE0(*(u32 *)(p + 0x150));
    *(u16 *)(p + 0x144) = 0x10;
    *(u16 *)(p + 0x146) = 0x60;
    *(u16 *)(p + 0x148) = w;
    *(u16 *)(p + 0x14a) = 0x18;
    *(u8 *)(p + 0x14d) = 0x80;
    *(u8 *)(p + 0x14e) = 0xf;
}

/* 0x003BCDD0, 0x388 bytes, matching. The page's draw: its two entries (the chosen one lit), then, when the
 * chosen one has data (0x003A2910), a box of three lines: a number, its rank (steps of 1000 from
 * 2000, then 10000) and a second number. */
extern u8 g_0045BC00[];
extern ps2ptr g_0043C5A8_w[];
void func_003BCDD0(void)
{
    char text[16];
    u8 *g = (u8 *)func_00390940();
    u8 *m = func_003BCA80();
    int v;
    int i, y, r;
    int k;

    for (i = 0, y = 0x60; i < 2; i++, y += 0x18) {
        if (i == *(int *)(m + 0x14))
            func_002C6040(-0x3C, y, func_003BCAE0(*(int *)(m + 0x150)) + 0x80, 0x18, 1, 0x80);
        k = func_003BCAA0(*(int *)(m + 0x150) + i);
        func_003BCB30(*(int *)(g + 0x8EBC), *(int *)(m + 0x150) + i, 0x10, y, 0, k, 0x18, i == *(int *)(m + 0x14));
    }
    if (func_003A2910(func_003623B0(), *(int *)(m + 0x14)) != 0) {
        func_001ABE40((u8 *)PS2_PTR(*(u32 *)(g + 0x8EBC)), 0xC, 0xE8, 0xF8, 0, 0xC0, 0x20, 0x80, 1, 0);
        func_001A3C20(0xE8, 0x110, 0, 0x110, 0x4C, 0x80, 1);
        for (i = 0; i < 3; i++) {
            y = 0x118 + i * 0x16;
            func_001ABEA0((u8 *)PS2_PTR(*(u32 *)(g + 0x8EBC)), 0xD, 0xF8, y, 0, 0x6C, 0x10, 0,
                          i * 0x10, 0x6C, 0x10, 0x80, 1, 0);
            if (i < 2)
                func_002CA490(0xE8, 0x12A + i * 0x16, 0, 0x110, 3, 0x80, 1);
        }
        func_002CDB70((float)(u32)func_003A0380(func_003623B0(), *(int *)(m + 0x14)), 0x180, 0x118, 0x10, 1, 6);
        k = func_003A0500(func_003623B0(), *(int *)(m + 0x14));
        if (k >= 0 && k < 2000)
            r = 0;
        else if (k >= 2000 && k < 3000)
            r = 1;
        else if (k >= 3000 && k < 4000)
            r = 2;
        else if (k >= 4000 && k < 10000)
            r = 3;
        else
            r = 4;
        func_002C5020(16.0f, func_003724F0(r), 0x1E0, 0x12E, 1, 0, 6);
        func_001204B0(text, (const char *)g_0045BC00, func_003A0440(func_003623B0(), *(int *)(m + 0x14)));
        func_002C5020(16.0f, text, 0x1E0, 0x144, 1, 0, 6);
    }
    if (*(int *)(g + 0x8E6C) == 3)
        func_001A7DC0((const char *)PS2_PTR(g_0043C5A8_w[0]), 0x80, 2);
}

/* 0x003BD210, 0x1C bytes, matching. */
u8 *func_003BD210(void)
{
    return func_00390940();
}

/* 0x003AFBD0, 0x80 bytes, matching. Whether side `s` has tactic 1, 2, 3 or 9. */
int func_003AFBD0(int s)
{
    if (func_003F7780(s, 1) != 0)
        return 1;
    if (func_003F7780(s, 2) != 0)
        return 1;
    if (func_003F7780(s, 3) != 0)
        return 1;
    return func_003F7780(s, 9) != 0;
}

/* 0x003AFC50, 0x80 bytes, matching. Tactic 4, 5, 6 or 9. */
int func_003AFC50(int s)
{
    if (func_003F7780(s, 4) != 0)
        return 1;
    if (func_003F7780(s, 5) != 0)
        return 1;
    if (func_003F7780(s, 6) != 0)
        return 1;
    return func_003F7780(s, 9) != 0;
}

/* 0x003AFCD0, 0x64 bytes, matching. Tactic 7, 8 or 9. */
int func_003AFCD0(int s)
{
    if (func_003F7780(s, 7) != 0)
        return 1;
    if (func_003F7780(s, 8) != 0)
        return 1;
    return func_003F7780(s, 9) != 0;
}

/* 0x003B0430, 0x40 bytes, matching. Battle officer `o`'s side (3: none). */
u32 func_003B0430(u8 *o)
{
    u8 *u;

    if (o == 0 || (*(u32 *)(o + 0xB8) & 1) == 0)
        return 3;
    u = PS2_LOADP(u8 *, (o + 0x10));
    if (u == 0)
        return 3;
    return u[0x79];
}

/* 0x003B0C10, 0x5C bytes, matching. An encyclopedia entry's title (hidden until seen). */
char *func_003B0C10(int k)
{
    if (k > 0x176)
        return 0;
    if (func_003A1C60(k - 0x87) != 0)
        return func_00372990(k - 0x1B);
    return func_00372470();
}

/* Turn report messages, officer counts, report pages and the battle screen glue (parts of
 * 0x003B8090-0x003BD890). */

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
extern u8 g_00669D60[];
extern int g_0041C220[5], g_0041C240[5], g_0041C260[6], g_0041C280[0x17], g_0041C2E0[3];
extern int g_0041C2F0[6], g_0041C310[6], g_0041C340[0x2D];
extern u8 g_007BC1A0[];

#define RAND16() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

void func_003BB520(int k);
void func_003BBFD0(void);
void func_003BD2A0(u8 *p);
void func_003BA8F0(int a, int b, int c, int d, int e);
void func_0039F330(void);

/* The pick tables are copied to the stack first (struct copies). */
typedef struct { int v[3]; } PickTab3;
typedef struct { int v[5]; } PickTab5;
typedef struct { int v[6]; } PickTab6;
typedef struct { int v[0x17]; } PickTab23;
#define PICK(T, tab, n)                          \
    {                                            \
        T t = *(T *)(tab);                       \
                                                 \
        return t.v[(RAND16() & 0xFFFF) % (n)];   \
    }

/* 0x003B8090, 0x84 bytes, matching. */
static u8 func_003B8090(void)
{
    PICK(PickTab5, g_0041C220, 5)
}

/* 0x003B8120, 0x84 bytes, matching. */
static u8 func_003B8120(void)
{
    PICK(PickTab5, g_0041C240, 5)
}

/* 0x003B81B0, 0x80 bytes, matching. */
int func_003B81B0(int k)
{
    switch ((u8)k) {
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
        return 0x29;
    case 0x16:
        return 0x2A;
    default:
        {
            int b = func_003297D0();

            if ((int)func_00329810() < b)
                return 0x2B;
            return 0x2C;
        }
    }
}

/* 0x003B8230, 0x90 bytes, matching. */
static u8 func_003B8230(void)
{
    PICK(PickTab6, g_0041C260, 6)
}

/* 0x003B82C0, 0x88 bytes, matching. */
int func_003B82C0(void)
{
    switch ((u8)func_003B7CF0()) {
    default:
        return 0x38;
    case 0xD:
        return 0x33;
    case 0xE:
        return 0x34;
    case 0xF:
        return 0x35;
    case 0x10:
        return 0x36;
    case 0x11:
        return 0x37;
    }
}

/* 0x003B8350, 0x74 bytes, matching. */
static u8 func_003B8350(void)
{
    PICK(PickTab23, g_0041C280, 0x17)
}

/* 0x003B83D0, 0x6C bytes, matching. */
static u8 func_003B83D0(void)
{
    PICK(PickTab3, g_0041C2E0, 3)
}

/* 0x003B8530, 0x90 bytes, matching. */
u8 func_003B8530(void)
{
    PICK(PickTab6, g_0041C2F0, 6)
}

/* 0x003B87C0, 0x90 bytes, matching. */
static u8 func_003B87C0(void)
{
    PICK(PickTab6, g_0041C310, 6)
}

/* Whether `o` is an officer index (0-0x19E). */
static inline int is_officer(int o)
{
    return o >= 0 && o < 0x19F;
}

#pragma push
#pragma opt_propagation off
/* 0x003B8850, 0xAC bytes, matching. Another player-force officer sharing the report officer's tie. */
u32 func_003B8850(void)
{
    u32 r = *(u32 *)(func_003B5E90() + 0x724);
    int f = func_00327D50();
    int o;

    for (o = 0; o < 0x19F; o++) {
        if (is_officer(o) && f == func_002F4080(o) && r != o && func_002F2E20(o) == r)
            return o;
    }
    return 0x19F;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003B8900, 0xBC bytes, matching. */
int func_003B8900(int f, int v)
{
    u8 *p = func_003B5E90();
    int o = 0, r, n;

    r = *(int *)(p + 0x724);
    n = 0;
    for (; o < 0x19F; o++) {
        if (is_officer(o) && f == func_002F4080(o) && r != o && v == func_002F4A70(o))
            n++;
    }
    return n;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003B89C0, 0xB0 bytes, matching. */
int func_003B89C0(int f)
{
    int r = *(int *)(func_003B5E90() + 0x724), o;
    int n = 0;

    for (o = 0; o < 0x19F; o++) {
        if (is_officer(o) && f == func_002F4080(o) && r != o && func_002F4660(o) == 0)
            n++;
    }
    return n;
}
#pragma pop

/* 0x003B8CD0, 0x98 bytes, matching. */
int func_003B8CD0(int v)
{
    int k;

    func_003B5E90();
    switch (g_00669D60[0x21]) {
    default:
        k = 0x10;
        break;
    case 0:
        k = 0x10;
        break;
    case 1:
        k = 0x10;
        break;
    case 2:
        k = 0x12;
        break;
    case 3:
        k = 0x12;
        break;
    case 4:
        k = 0x14;
        break;
    }
    return v / k;
}

/* 0x003B9D80, 0x7C bytes, matching. */
void func_003B9D80(void)
{
    u8 *p = func_003B5E90();
    int k;

    for (k = 0; k < 2; k++)
        func_001ABE40(PS2_LOADP(u8 *, (p + 8)), 0x41, 0, k * 0x170, 0, 0x200, 0x10, 0x80, 2, 0);
}

/* 0x003BA4A0, 0x7C bytes, matching. */
void func_003BA4A0(int k, int on)
{
    u8 *q = func_00329860();
    u32 m;

    if (k >= 8)
        return;
    m = 1 << (k % 32);
    if (on != 0)
        *(u32 *)(q + 0x30) |= m;
    else
        *(u32 *)(q + 0x30) &= ~m;
}

/* 0x003BACA0, 0x80 bytes, matching. */
void func_003BACA0(void)
{
    int r = func_00327820();

    if (func_003BAB40(8) == 0 && func_00327C00() != 9 && func_003BA790(r) != 0
        && func_00328230() != 0)
        func_003BA8F0(8, r, -1, -1, -1);
}

typedef struct { int v[0x2D]; } Int45;

/* 0x003BAE30, 0x58 bytes, matching. */
static int func_003BAE30(int k)
{
    Int45 t = *(Int45 *)g_0041C340;

    if (k >= 0x2D)
        return 3;
    return t.v[k];
}

/* 0x003BAE90, 0xAC bytes, matching. Draws the report's banner. */
void func_003BAE90(void)
{
    int v = 0;
    u8 *p = func_003B5E90();

    if (p == 0)
        return;
    if (*(int *)(p + 0x75C) == 6) {
        if (func_003C1850() != 0)
            v = 2;
    } else {
        v = func_003C1850() != 0 ? 3 : 1;
    }
    func_001ABE40(PS2_LOADP(u8 *, (p + 8)), v, 0, 0, 0, 0x200, 0x48, 0x80, 2, 0);
}

/* 0x003BB5F0, 0x64 bytes, matching. The next report page (closing after the fifth). */
void func_003BB5F0(void)
{
    u8 *p = func_003B5E90();

    p[0x763]++;
    if (!(p[0x763] < 5)) {
        func_001B8F60(0, 6, 1);
        *(int *)(p + 4) = 8;
    } else {
        func_003BB520(p[0x763]);
    }
}

/* 0x003BB660, 0x8C bytes, matching. Whether record `a` ranks above record `b` (0x20-byte records
 * of func_00329850: the word +0, then the byte +4). */
#define RANK_REC(i) (q + ((i) & 0xFF) * 0x20)
int func_003BB660(u32 a, u32 b)
{
    u8 *q = func_00329850();

    if (*(u32 *)RANK_REC(a) > *(u32 *)RANK_REC(b))
        return 1;
    if (*(u32 *)RANK_REC(a) == *(u32 *)RANK_REC(b) && RANK_REC(a)[4] > RANK_REC(b)[4])
        return 1;
    return 0;
}
#undef RANK_REC

/* 0x003BBEC0, 0x68 bytes, matching. The next page with something to show (0xFF: none). */
u8 func_003BBEC0(u32 k)
{
    u8 v = k;

    for (v++; ; v++) {
        if (v >= 5)
            return 0xFF;
        if (func_003BB8E0(v, 0) > 0)
            return v;
    }
}

/* 0x003BBF30, 0x68 bytes, matching. The previous one. */
u8 func_003BBF30(u32 v)
{
    u8 b = v;
    int k;

    if (b == 0)
        return 0xFF;
    for (k = b - 1; ; k--) {
        if (k < 0)
            return 0xFF;
        if (func_003BB8E0(k, 0) > 0)
            return k;
    }
}

/* 0x003BC660, 0x48 bytes, matching. */
void func_003BC660(void)
{
    u8 *p = func_003B5E90();

    if (*(int *)(p + 0x710) != 0) {
        func_003BAE90();
        func_003BBFD0();
        func_003BBFA0();
        func_001B9000();
    }
}

/* 0x003BD290, 0xC bytes, matching. */
u8 *func_003BD290(void)
{
    return g_007BC1A0;
}

/* 0x003BD3F0, 0x3C bytes, matching. */
void func_003BD3F0(u8 *p)
{
    func_0023AA40();
    if (PS2_LOADP(u8 *, (p + 0x30)) != 0) {
        func_00102EC0(PS2_LOADP(u8 *, (p + 0x30)));
        PS2_STOREP(u8 *, (p + 0x30), 0);
    }
}

/* 0x003BD430, 0x70 bytes, matching. Sets up the Empire screens. */
void func_003BD430(void)
{
    func_003BD2A0(g_007BC1A0);
    func_00395330();
    func_00397830();
    func_0039F330();
    func_003E79B0();
    func_003EEE40();
    func_003B2010();
    func_00397170();
    func_003E4CD0();
    func_002FC2D0();
    func_003E96B0();
}

/* 0x003BD540, 0x40 bytes, matching. */
void func_003BD540(void)
{
    if (*(int *)(func_003BD290() + 0x28) == 0) {
        func_0030DB30(1);
        *(int *)(func_003BD290() + 0x28) = 1;
    }
}

/* 0x003BD580, 0x3C bytes, matching. */
void func_003BD580(void)
{
    if (*(int *)(func_003BD290() + 0x28) != 0) {
        func_0030DC10(1);
        *(int *)(func_003BD290() + 0x28) = 0;
    }
}

/* 0x003BD5C0, 0x40 bytes, matching. */
void func_003BD5C0(void)
{
    if (*(int *)(func_003BD290() + 0x2C) == 0) {
        func_0030DB50();
        *(int *)(func_003BD290() + 0x2C) = 1;
    }
}

/* 0x003BD600, 0x3C bytes, matching. */
void func_003BD600(void)
{
    if (*(int *)(func_003BD290() + 0x2C) != 0) {
        func_0030DC10(1);
        *(int *)(func_003BD290() + 0x2C) = 0;
    }
}

/* 0x003BD640, 0xAC bytes, matching. Draws a pair of arrows. */
void func_003BD640(int x1, int x2, int y, int k)
{
    u8 *o = func_003BD290();

    func_001ABE40(PS2_LOADP(u8 *, (o + 0x30)), k, x1, y, 0, 0x10, 0x10, 0x80, 2, 0);
    func_001ABE40(PS2_LOADP(u8 *, (o + 0x30)), k + 2, x2, y, 0, 0x10, 0x10, 0x80, 2, 0);
}

/* 0x003BD6F0, 0x20 bytes, matching. */
u8 *func_003BD6F0(void)
{
    return (u8 *)((u8 *)func_00390940()) + 0x2C04;
}

/* 0x003BD870, 0x20 bytes, matching. */
u8 *func_003BD870(void)
{
    return (u8 *)((u8 *)func_00390940()) + 0x2C34;
}

/* More of the turn report: message pickers by the force's state, the score, the report pages'
 * player (entries of 8 bytes from +0x2C: officer, picture, portrait; state +0x73C, line +0x762,
 * fade +0x764, timer +0x748), parts of 0x003B8440-0x003BA8B4. */

extern u8 g_0069395E[];
extern int g_0056CCA4[];
extern float g_0056CCC0[], g_0056CCC4[];
extern u8 g_0056CCC8[];

/* 0x00500700: the controllers' state, 0x88 bytes per controller (see scene_config.c). */
typedef struct {
    u8 unknown_00[0x4C];
    unsigned short pressed;
    unsigned short held;
    u8 unknown_50[0x14];
    u8 ready;
    u8 connected;
    u8 unknown_66[0x22];
} PadState;
extern PadState g_00500700[2];
#define PAD1_HELD_S() ((unsigned short)(((g_00500700[0].ready & 1) ? (g_00500700[0].connected & 1) == 1 : 0) \
                                         ? g_00500700[0].held : 0))


int func_003B8A70(void);
void func_0011ED38(u8 *p, int v, int n);

#pragma push
#pragma opt_lifetimes off
/* 0x003B9770, 0x610 bytes, matching. The text of story line kind `kind` (0xFF: none) into 0x7BBC80: its
 * format (func_00372A30, by the kind and an officer) filled with the year (func_00327140), officer
 * names (func_002F2890), clan names (func_002F2A30) or the officers' full names (func_002F2BB0) of
 * the line's officers (the current one, func_00327820, or the record's +0x728..+0x738), then laid
 * out by func_00147160. Returns 0 for kinds without text. */
extern u8 g_007BBE80[], g_007BBC80[];
char *func_003B9770(int kind)
{
    int year;
    int who;
    int t, c;
    int o[4];
    int *op;
    int rec;
    int a;
    char x[32];
    char y[32];
    int b;

    op = o;
    rec = (int)PS2_ADDR(func_003B5E90());
    year = func_00327140(func_00327C00(), func_00327C70() + 1);
    who = func_00327820();
    a = func_003B8A70();
    t = a;
    b = func_003B8CD0(t);
    op[0] = *(u32 *)PS2_PTR(rec + 0x72C);
    op[1] = *(u32 *)PS2_PTR(rec + 0x730);
    op[2] = *(u32 *)PS2_PTR(rec + 0x734);
    op[3] = *(u32 *)PS2_PTR(rec + 0x738);
    rec = *(u32 *)PS2_PTR(rec + 0x728);
    func_0011ED38(g_007BBE80, 0, 0x200);
    func_0011ED38(g_007BBC80, 0, 0x200);
    switch (kind) {
    case 0: case 1: case 3: case 4: case 5: case 8:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), year, func_002F2890(who));
        break;
    case 2: case 7: case 9:
        func_001204B0(x, func_002F2890(who));
        func_001204B0(y, func_002F2A30(who));
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), year, x, y);
        break;
    case 6:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), year);
        break;
    case 0x54:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2890(who));
        break;
    case 0x14: case 0x94: case 0x95: case 0x96: case 0x97: case 0x98: case 0x99: case 0x9A:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2A30(who));
        break;
    case 0xB: case 0x1D: case 0x53: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59: case 0x5A:
    case 0x5B: case 0x5D: case 0x5E: case 0x5F:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2BB0(who));
        break;
    case 0x7B: case 0x87: case 0x93:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2BB0(who), func_002F2BB0(who));
        break;
    case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, op[0]), func_002F2890(op[0]));
        break;
    case 0x23:
        func_001204B0(x, func_002F2BB0(op[0]));
        func_001204B0(y, func_002F2BB0(who));
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), x, y);
        break;
    case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
        who = op[1];
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2890(who));
        break;
    case 0x29: case 0x2A: case 0x2C:
        who = op[1];
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2BB0(who));
        break;
    case 0x2B:
        who = op[1];
        func_001204B0(x, func_002F2BB0(who));
        func_001204B0(y, func_002F2A30(who));
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), x, y);
        break;
    case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x32:
        who = op[2];
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2890(who));
        break;
    case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38:
        who = op[2];
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2BB0(who));
        break;
    case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F: case 0x40: case 0x41:
    case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
    case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
        who = op[3];
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2890(who));
        break;
    case 0x50: case 0x51: case 0x52:
        who = op[3];
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2BB0(who));
        break;
    case 0x71:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, rec), func_002F2890(rec));
        break;
    case 0x6F: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: case 0x78:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, rec), func_002F2A30(rec));
        break;
    case 0x85: case 0x91:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who), func_002F2A30(who), b, a);
        break;
    case 0x65:
        func_001204B0(x, func_002F2890(rec));
        func_001204B0(y, func_002F2890(who));
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, rec), x, y);
        break;
    case 0xA: case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12: case 0x13:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x5C:
    case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x66: case 0x67: case 0x68: case 0x69:
    case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x70: case 0x79: case 0x7A: case 0x7C:
    case 0x7D: case 0x7E: case 0x7F: case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x86:
    case 0x88: case 0x89: case 0x8A: case 0x8B: case 0x8C: case 0x8D: case 0x8E: case 0x8F: case 0x90:
    case 0x92: case 0x9B:
        func_001204B0((char *)g_007BBE80, func_00372A30(kind, who));
        break;
    default:
        return 0;
    }
    func_00147160(g_007BBE80, g_007BBC80, 0x1B0, 0, 0);
    return (char *)g_007BBC80;
}
#pragma pop
void func_002C7310(int x, int y, int a, int w, int h, int b, int c);

/* 0x003B8440, 0xF0 bytes, matching. */
int func_003B8440(void)
{
    int g = func_002FABC0(func_00327D50());

    switch ((u8)func_003B7EB0()) {
    case 0x17:
        return 0x66;
    case 0x18:
        return 0x67;
    case 0x19:
    case 0x1A:
    case 0x1B:
        return 0x68;
    case 0x16:
        return g == 1000 ? 0x69 : 0x6A;
    default:
        switch ((RAND16() & 0xFFFF) % 3) {
        default:
            return 0x6D;
        case 0:
            return 0x6B;
        case 1:
            return 0x6C;
        }
    }
}

/* 0x003B85C0, 0xF0 bytes, matching. */
int func_003B85C0(void)
{
    int g = func_002FABC0(func_00327D50());

    switch ((u8)func_003B7EB0()) {
    case 0x17:
        return 0x7C;
    case 0x18:
        return 0x7D;
    case 0x19:
    case 0x1A:
    case 0x1B:
        return 0x7E;
    case 0x16:
        return g == 1000 ? 0x80 : 0x7E;
    default:
        switch ((RAND16() & 0xFFFF) % 3) {
        default:
            return 0x82;
        case 0:
            return 0x7F;
        case 1:
            return 0x81;
        }
    }
}

/* 0x003B86B0, 0x104 bytes, matching. */
int func_003B86B0(void)
{
    int g = func_002FABC0(func_00327D50());

    switch ((u8)func_003B7EB0()) {
    case 0x17:
        return 0x88;
    case 0x18:
        return 0x89;
    case 0x19:
    case 0x1A:
    case 0x1B:
        return 0x8A;
    case 0x16:
        return g == 1000 ? 0x8B : 0x8C;
    default:
        if (func_0032EB40(func_00327820(), func_00337A10(7), 1) != 0)
            return 0x8D;
        return (RAND16() & 1) != 0 ? 0x8E : 0x8F;
    }
}

/* 0x003B8E00, 0x830 bytes, matching. Writes the turn report's lines (an officer and a line kind each,
 * func_003B8D70): the greeting, one remark by each of the four officers present, then how the
 * turn went and the closing lines. */
extern int g_0041C330[4];                /* the four officers' indexes before they are known (-1) */
typedef struct { int v[4]; } Who4;
void func_003B8E00(void)
{
    int next;
    int i;
    u8 *r = func_003B5E90();
    short *score = (short *)func_00329860();
    int ally = *(int *)(r + 0x724);
    Who4 who;
    int lord;
    int week;
    int mood;
    int k;
    int kind;
    int other;
    int n;
    func_00327870();
    who = *(Who4 *)g_0041C330;
    lord = func_002F27D0(ally);
    week = func_00327D50();
    mood = (u8)func_003B7EB0();
    kind = 0x9D;
    for (i = 0; i < 4; i++) {
        if (is_officer(*(int *)(r + i * 4 + 0x72C)))
            who.v[i] = func_002F27D0(*(int *)(r + i * 4 + 0x72C));
    }
    other = func_003B8850();
    if (other == 0x19F)
        other = *(int *)(r + 0x72C);
    *(int *)(r + 0x728) = other;
    n = func_003B8D70(0, lord, func_003B7AD0());
    n = func_003B8D70(n, lord, 0xA);
    n = func_003B8D70(n, lord, 0xB);
    n = func_003B8D70(n, lord, 0xC);
    n = func_003B8D70(n, lord, (u8)func_003B7CF0());
    n = func_003B8D70(n, lord, mood);
    if (who.v[0] != -1) {
        n = func_003B8D70(n, lord, 0x1D);
        n = func_003B8D70(n, who.v[0], func_003B8090());
        n = func_003B8D70(n, who.v[0], 0x23);
    }
    if (who.v[1] != -1) {
        n = func_003B8D70(n, who.v[1], func_003B8120());
        n = func_003B8D70(n, who.v[1], (u8)func_003B81B0(mood));
    }
    if (who.v[2] != -1) {
        n = func_003B8D70(n, who.v[2], func_003B8230());
        n = func_003B8D70(n, who.v[2], (u8)func_003B82C0());
    }
    if (who.v[3] != -1) {
        n = func_003B8D70(n, who.v[3], func_003B8350());
        n = func_003B8D70(n, who.v[3], func_003B83D0());
    }
    if (who.v[0] != -1)
        n = func_003B8D70(n, lord, 0x53);
    n = func_003B8D70(n, lord, 0x54);
    if (func_00327E90() < -4 && func_002F39F0(ally) < 200 && func_002F33F0(ally) / 4 >= 5) {
        n = func_003B8D70(n, lord, 0x55);
        kind = 0x64;
    } else if (func_00327E90() < -9 && func_003B8900(week, 0) >= 10) {
        n = func_003B8D70(n, lord, 0x56);
        kind = 0x70;
    }
    if (kind == 0x9D && func_003B89C0(week) >= 30) {
        n = func_003B8D70(n, lord, 0x57);
        if (func_00327A60() != 0 && score[12] >= 50) {
            n = func_003B8D70(n, lord, 0x62);
            kind = 0x92;
        } else {
            if ((u8)mood == 0x16)
                n = func_003B8D70(n, lord, 0x58);
            else
                n = func_003B8D70(n, lord, 0x59);
            kind = 0x86;
        }
    }
    if (kind == 0x9D && score[1] + score[0] >= 10 && func_00327E90() < 0) {
        n = func_003B8D70(n, lord, 0x5A);
        if (score[0] >= 10) {
            n = func_003B8D70(n, lord, 0x63);
            kind = 0x92;
        } else if ((u8)mood == 0x16) {
            n = func_003B8D70(n, lord, 0x5B);
        } else {
            n = func_003B8D70(n, lord, 0x5C);
        }
    }
    if (kind == 0x9D) {
        switch ((u8)mood) {
        case 0x17:
        case 0x18:
            n = func_003B8D70(n, lord, 0x5D);
            break;
        case 0x19:
        case 0x1A:
        case 0x1B:
            n = func_003B8D70(n, lord, 0x5E);
            break;
        default:
            n = func_003B8D70(n, lord, 0x5F);
            break;
        }
        if ((u8)mood == 0x16)
            n = func_003B8D70(n, lord, 0x60);
        else
            n = func_003B8D70(n, lord, 0x61);
        kind = 0x7A;
    }
    switch (kind) {
    case 0x64:
        *(int *)(r + 0x744) = 2;
        if (is_officer(other)) {
            next = func_003B8D70(n, func_002F27D0(other), 0x65);
            n = next;
            k = (u8)func_003B8440();
            n = func_003B8D70(n, func_002F27D0(other), k);
            func_003B8D70(n, func_002F27D0(other), 0x6F);
        } else {
            func_003B8D70(n, lord, 0x9B);
        }
        break;
    case 0x70:
        *(int *)(r + 0x744) = 2;
        if (is_officer(other)) {
            n = func_003B8D70(n, func_002F27D0(other), 0x71);
            k = (u8)func_003B8530();
            n = func_003B8D70(n, func_002F27D0(other), k);
            n = func_003B8D70(n, func_002F27D0(other), 0x78);
            func_003B8D70(n, func_002F27D0(other), 0x79);
        } else {
            func_003B8D70(n, lord, 0x9B);
        }
        break;
    case 0x7A:
        *(int *)(r + 0x744) = 0;
        n = func_003B8D70(n, lord, 0x7B);
        n = func_003B8D70(n, lord, (u8)func_003B85C0());
        func_003B8D70(n, lord, 0x85);
        break;
    case 0x86:
        *(int *)(r + 0x744) = 2;
        n = func_003B8D70(n, lord, 0x87);
        n = func_003B8D70(n, lord, (u8)func_003B86B0());
        func_003B8D70(n, lord, 0x91);
        break;
    case 0x92:
        *(int *)(r + 0x744) = 1;
        n = func_003B8D70(n, lord, 0x93);
        n = func_003B8D70(n, lord, func_003B87C0());
        n = func_003B8D70(n, lord, 0x9A);
        func_003B8D70(n, lord, 0x9B);
        break;
    }
}

/* Whether `k` is a fief in play (written this way round, the original keeps the flag). */
static inline int fief_ok(int k)
{
    int ok = 0;

    if (!(k < 0 || k >= func_0030AB90()))
        ok = 1;
    return ok;
}

/* 0x003B8A70, 0x25C bytes, matching. The turn's score. */
int func_003B8A70(void)
{
    int k;
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    u8 *p = func_003B5E90();
    int two = *(int *)(p + 0x744) == 2;
    int n;
    int m;
    int div;
    int base;

    for (k = 0; k < 0x19; k++) {
        if (fief_ok(k)) {
            a += func_0030AD80(k);
            b += func_0030AE80(k);
            c += func_0030B090(k);
            d += func_0030ACE0(k);
        }
    }
    n = func_003B8900(func_00327D50(), 7);
    m = func_002FB100(func_00327D50());
    div = two ? 2 : 1;
    switch (g_00669D60[0x21]) {
    case 0:
        base = two ? 0x40 : 0x50;
        break;
    case 1:
        base = two ? 0x40 : 0x50;
        break;
    case 2:
        base = two ? 0x48 : 0x5A;
        break;
    case 3:
        base = two ? 0x50 : 100;
        break;
    case 4:
        base = two ? 0x50 : 100;
        break;
    default:
        base = 0x40;
        break;
    }
    return p[0x765] + (base + (m * 10 + (n / 2 + (a * 100 / b + c * 100 / d))) / div);
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003B9630, 0x124 bytes, matching. Starts the report pages. */
void func_003B9630(void)
{
    u8 *p = func_003B5E90();
    int k;

    func_003A5FA0(0, 0, 0, 0);
    p[0x762] = 0;
    *(int *)(p + 0x748) = 0;
    p[0x764] = 0;
    *(int *)(p + 0x73C) = 1;
    for (k = 0; k < 0x9D; k++) {
        struct { u8 x[0x2C]; struct { int a; u8 b, c, d, e; } r[0x9D]; } *q = (void *)p;
        q->r[k].a = -1;
        q->r[k].b = 0xFF;
        q->r[k].c = 0xFF;
    }
    func_003B8E00();
    func_001B8F60(1, 6, 1);
}
#pragma pop

/* 0x003B9E00, 0xD0 bytes, matching. Draws the line's picture. */
void func_003B9E00(void)
{
    u8 *p = func_003B5E90();
    u8 l = p[0x762];
    u32 v = p[l * 8 + 0x31];
    u8 a = p[0x764];

    if (v == 0xFF)
        return;
    switch (*(int *)(p + 0x73C)) {
    case 1:
        if (l > 0 && v == p[l * 8 + 0x29])
            a = 0x80;
        break;
    case 3:
    case 2:
        if (l < 0x9C && v == p[l * 8 + 0x39])
            a = 0x80;
        break;
    }
    func_001ABE40(PS2_LOADP(u8 *, (p + 8)), v + 5, 0x118, 0xE0, 0, 0xD8, 0x90, a, 0, 0);
}

/* 0x003B9ED0, 0xFC bytes, matching. Draws the line's officer portrait. */
void func_003B9ED0(void)
{
    u8 *p = func_003B5E90();
    u8 l = p[0x762];
    int o = ((int *)(p + 0x2C))[l * 2], k;
    u8 a = p[0x764];

    switch (*(int *)(p + 0x73C)) {
    case 1:
        if (l > 0 && o == ((int *)(p + 0x24))[l * 2])
            a = 0x80;
        break;
    case 3:
    case 2:
        if (l < 0x9C && o == ((int *)(p + 0x34))[l * 2])
            a = 0x80;
        break;
    }
    if (o != -1) {
        k = func_0032D180(o);
        if (k < 0x32)
            func_001ABE40(func_003D3960(), k << 2, 0x20, 8, 0, 0xA0, 0xA0, a, 0, 0);
    }
}

/* 0x003B9FD0, 0x188 bytes, matching. Draws the line's text box. */
void func_003B9FD0(void)
{
    u8 *p = func_003B5E90();
    u8 l = p[0x762];
    u8 *e = (u8 *)&((int *)p)[l * 2];
    u8 c = e[0x30];
    int o = ((int *)(p + 0x2C))[l * 2];
    u8 a = p[0x764];
    char *t;

    if (c == 0xFF)
        return;
    switch (*(int *)(p + 0x73C)) {
    case 1:
        if (l > 0 && o == ((int *)(p + 0x24))[l * 2])
            a = 0x80;
        break;
    case 3:
    case 2:
        if (l < 0x9C && o == ((int *)(p + 0x34))[l * 2])
            a = 0x80;
        break;
    }
    t = func_003B9770(c);
    func_002C7310(0x18, 0x9A, 0, 0x1D0, 0x46, a, 0);
    g_0056CCA4[0] = 6;
    g_0056CCA4[1] = 6;
    g_0056CCA4[2] = 6;
    g_0056CCA4[3] = 6;
    g_0056CCC0[0] = 16.0f;
    g_0056CCC4[0] = 16.0f;
    func_00146270((const unsigned char *)(t), 0x28, 0xA2, 1, 0);
    g_0056CCC0[0] = 16.0f;
    g_0056CCC4[0] = 16.0f;
    g_0056CCA4[0] = 5;
    g_0056CCA4[1] = 5;
    g_0056CCA4[2] = 5;
    g_0056CCA4[3] = 5;
    g_0056CCC8[0] = a;
    g_0056CCC8[1] = a;
    g_0056CCC8[2] = a;
    g_0056CCC8[3] = a;
}

/* Whether the byte at 0x0069395E holds a value other than 0 and 0xFF. */
static inline int report_busy(void)
{
    if (g_0069395E[0] == 0 || g_0069395E[0] == 0xFF)
        return 0;
    return 1;
}

/* 0x003BA1A0, 0x164 bytes, matching. Steps the report pages (1 fade in, 0 shown, 2 fade out, 3 next,
 * 4 over). */
void func_003BA1A0(void)
{
    u8 *p = func_003B5E90();

    switch (*(int *)(p + 0x73C)) {
    case 0:
        p[0x764] = 0x80;
        break;
    case 1:
        p[0x764] += 2;
        if (p[0x764] >= 0x80)
            *(int *)(p + 0x73C) = 0;
        break;
    case 4:
        if (!report_busy())
            *(int *)(p + 4) = 10;
        break;
    case 2:
        p[0x764] -= 2;
        if (p[0x764] >= 0x80)
            p[0x764] = 0;
        if (p[0x764] == 0)
            *(int *)(p + 0x73C) = 3;
        break;
    case 3:
        p[0x762]++;
        *(int *)(p + 0x748) = 0;
        *(int *)(p + 0x73C) = 1;
        if (p[p[0x762] * 8 + 0x30] == 0xFF || p[0x762] >= 0x9D) {
            *(int *)(p + 0x73C) = 4;
            func_001B8F60(0, 6, 1);
            func_0017DEA0(0x78);
        }
        break;
    }
}

/* 0x003BA310, 0x184 bytes, matching. The report pages' frame (a line lasts 420 frames). */
int func_003BA310(void)
{
    u8 *p = func_003B5E90();

    if (*(int *)(p + 0x714) == 0) {
        func_003B9630();
        *(int *)(p + 0x714) = 1;
    }
    func_003BA1A0();
    if (*(int *)(p + 0x73C) != 3) {
        if ((PAD1_HELD_S() & 0x40) != 0 || *(int *)(p + 0x748) >= 0x1A4) {
            if (*(int *)(p + 0x748) < 0x1A4)
                *(int *)(p + 0x748) = 0x1A4;
            *(int *)(p + 0x73C) = 2;
        }
        if ((PAD1_HELD_S() & 0x800) != 0) {
            *(int *)(p + 0x748) = 0x1A4;
            *(int *)(p + 0x73C) = 4;
            p[p[0x762] * 8 + 0x38] = 0xFF;
            func_001B8F60(0, 6, 1);
            func_0017DEA0(0x78);
        }
    }
    *(int *)(p + 0x748) += 1;
    return 0;
}

/* 0x003BA700, 0x90 bytes, matching. Copies force record `a` to `b`. */
void func_003BA700(int a, int b)
{
    u8 *q = func_00329850();
    u32 *s = (u32 *)(q + a * 0x20), *d = (u32 *)(q + b * 0x20);

    d[0] = s[0];
    ((u8 *)d)[4] = ((u8 *)s)[4];
    ((u8 *)d)[5] = ((u8 *)s)[5];
    ((u8 *)d)[6] = ((u8 *)s)[6];
    ((u8 *)d)[7] = ((u8 *)s)[7];
    d[2] = s[2];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
}

/* 0x003BA7F0, 0xC4 bytes, matching. */
int func_003BA7F0(int k)
{
    switch (k) {
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
        return 4;
    default:
        if (func_003C1850() == 0) {
            if (func_00329540(0x14) == 0)
                return 0;
            if (func_00329540(0x15) == 0)
                return 1;
            if (func_00329540(0x16) != 0)
                return 3;
            return 2;
        }
        switch (func_00329540(0x16D)) {
        case 0:
            return 0;
        default:
            return 1;
        }
    }
}

/* The turn's records (0x20 bytes each from func_00329850, five map snapshots of 0x18 bytes from
 * +0x5A0: turn, season, officer, 2 bits per province), their pages and portraits (parts of
 * 0x003BA8F0-0x003BC88C). */

extern char g_007BC080[];
extern char g_0045BA88[], g_0045BA90[];
extern u8 g_007B4E60[], g_007B4E6A[];
extern char g_0045BB50[];
extern int g_0045D800, g_0045D804;       /* (small data) */

int func_003BAB40(int k);
int func_001204B0(char *buf, const char *fmt, ...);
void func_0011EB80(void *to, const void *from, int n);
void func_00120928(char *to, const char *from);
u32 func_00120A40(const char *s);
void func_003BC150(void);

/* 0x003BA8F0, 0x24C bytes, matching. Records event `k` of this turn (kinds 0xD and 4-7 take the next free
 * one; the others only once). */
void func_003BA8F0(int k, int a, int b, int c, int d)
{
    int i;
    u8 *q = func_00329850();
    u32 t = func_00327C80();
    int s = func_00327CC0();
    int o = func_00327820();
    int w = func_00328230() != 0;
    int f = func_002F5CC0(o);
    int m = func_003BA7F0(k);
    u8 *r;

    switch (k) {
    case 0:
    case 1:
    case 3:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1E:
    case 0x1F:
    case 0x21:
        if (func_003BAB40(k) != 0)
            return;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        k = 0x2D;
        for (i = 0; i < 4; i++) {
            if (func_003BAB40(i + 4) == 0) {
                k = i + 4;
                break;
            }
        }
        if (k == 0x2D) {
            func_003BA700(7, 6);
            k = 7;
        }
        break;
    case 0xD:
    case 0xE:
        if (func_003BAB40(0xD) != 0)
            k = 0xE;
        break;
    }
    r = q + k * 0x20;
    *(u32 *)r = t;
    r[4] = s;
    r[5] = m;
    r[6] = f;
    *(int *)(r + 8) = o;
    r[7] = w;
    *(int *)(r + 0x10) = a;
    *(int *)(r + 0x14) = b;
    *(int *)(r + 0x18) = c;
    *(int *)(r + 0x1C) = d;
}

#pragma push
#pragma opt_loop_invariants off
/* 0x003BAB70, 0x130 bytes, matching. Takes map snapshot `k` (owned, allied). */
#pragma optimization_level 3
void func_003BAB70(int k)
{
    u64 b;
    int s;
    int p;
    int f;
    int o;
    u8 *q;
    int v;

    q = func_00329850();
    v = func_00327140(func_00327C00(), func_00327C70() + 1);
    s = func_00327CC0();
    o = func_00327820();
    f = func_00327D50();
    k *= 0x18;
    *(int *)PS2_PTR(k + (int)PS2_ADDR(q) + 0x5A0) = v;
    *(u8 *)PS2_PTR(k + (int)PS2_ADDR(q) + 0x5A4) = s;
    *(int *)PS2_PTR(k + (int)PS2_ADDR(q) + 0x5A8) = o;
    for (p = 0; p < func_0030AB90(); p++) {
        b = 0;
        if (func_0030C250(p) != 0)
            b = 1;
        if (func_002F9C90(f, func_0030AFF0(p)) == 3)
            b = 2;
        *(u64 *)&(q + 0x5B0)[k] |= b << (p * 2);
    }
}
#pragma pop

/* 0x003BAD20, 0x104 bytes, matching. Records the turn's battle (won 0x1E or lost 0x1F). */
void func_003BAD20(void)
{
    u32 v = func_00362370();

    if ((v < 0x19 || func_00362370() > 0x1D) && func_00362370() != 0x46) {
        if (func_003BAB40(0x1E) == 0 && func_0036B260() != 0
            && func_0035D5B0(func_00362570()) == 0)
            func_003BA8F0(0x1E, func_0030D150(), 1, -1, -1);
        if (func_003BAB40(0x1F) == 0 && func_0036B260() != 0
            && func_0035D5B0(func_00362570()) == 1)
            func_003BA8F0(0x1F, func_0030D150(), -1, -1, -1);
    }
}

/* Whether `o` is an officer index (the original's inlined test, kept in a register). */
static inline int is_officer_v(int o)
{
    int ok = o >= 0;

    if (ok)
        ok = o < 0x19F;
    return ok;
}

/* 0x003BAF40, 0x118 bytes, matching. Officer `o`'s name for the report (some with a title). */
char *func_003BAF40(u32 o, int k)
{
    int c = func_002F27D0(o);

    if (!is_officer_v(o))
        return g_0045BA88;
    switch (c) {
    case 0xF:
    case 0xAB:
    case 0xAE:
    case 0xAF:
        if (k != 0) {
            func_001204B0(g_007BC080, g_0045BA90, func_002F2BB0(o), func_0019B0C0(0x17));
            return g_007BC080;
        }
        func_001204B0(g_007BC080, g_0045BA90, func_002F2BB0(o), func_0019B0C0(0x18));
        return g_007BC080;
    }
    return func_002F2890(o);
}

/* 0x003BB520, 0xD0 bytes, matching. Shows map snapshot `k`. */
void func_003BB520(int k)
{
    int n = func_0030AB90(), p;
    u8 *q = func_00329850();

    func_002F4080(func_00327820());
    func_003A7C10();
    for (p = 0; p < n; p++) {
        if ((long long)(*(u64 *)(q + k * 0x18 + 0x5B0) >> (p * 2) & 3) > 0)
            func_003A9A30(p, 1);
        else
            func_003A9A30(p, 0);
    }
}

/* 0x003BB6F0, 0xBC bytes, matching. Splits a report line into its 5-byte head and its text; the box's
 * height. */
int func_003BB6F0(char *s, u8 **a, u8 **b)
{
    u8 tmp[4];
    int h;
    u8 *head = g_007B4E60, *text;

#ifdef SW2E_PC
    h = 0;   /* the original leaves it unset for a line without text */
#endif
    func_0011EB80(head, s, 5);
    text = g_007B4E6A;
    g_007B4E60[5] = 0;
    func_00120928((char *)text, g_0045BA88);
    if (func_00120A40(s) > 6)
        func_00147160((const unsigned char *)(s + 6), text, 0x160, (int *)(tmp), &h);
    *a = head;
    *b = text;
    return h + 0x10;
}

/* 0x003BB7B0, 0x12C bytes, matching. A box of height `h` (top, middle, bottom). */
void func_003BB7B0(int x, int y, int h, int alpha)
{
    u8 *p = func_003B5E90();
    int m = h - 0x10;

    func_001ABEA0(PS2_LOADP(u8 *, (p + 8)), 4, x, y, 0, 0x1C0, 8, 0, 0, 0x1c0, 8, alpha & 0xFF, 2, 0);
    func_001ABEA0(PS2_LOADP(u8 *, (p + 8)), 4, x, y + 8, 0, 0x1C0, m, 0, 8, 0x1c0, 0x10, alpha & 0xFF, 2, 0);
    func_001ABEA0(PS2_LOADP(u8 *, (p + 8)), 4, x, y + 8 + m, 0, 0x1C0, 8, 0, 0x18, 0x1c0, 8, alpha & 0xFF, 2, 0);
}

extern char g_0045D0C0[5];
extern int g_0045D804;      /* (gp) set when a line 0x22-0x29 is listed */

/* Shadow size and letter size of the font state. */
#define FONT_EDGE(n) do {                                               \
    g_0056CCA4[0] = (n);                                                \
    g_0056CCA4[1] = (n);                                                \
    g_0056CCA4[2] = (n);                                                \
    g_0056CCA4[3] = (n);                                                \
} while (0)
#define FONT_SIZE(s) do {                                               \
    g_0056CCC0[0] = (s);                                                \
    g_0056CCC4[0] = (s);                                                \
} while (0)

typedef struct { char k[5]; } LineList;         /* five line numbers, -1 = free */

#pragma push
#pragma opt_unroll_loops on
/* 0x003BB8E0, 0x5D4 bytes, matching. Lists the chronology lines of kind `kind` (lines 0-0x2C of the line
 * table func_00329850, 0x20 bytes each: +0 set, +5 kind), at most 5, in pass order
 * (func_003BAE30) and sorted by func_003BB660; stores the count at state +0x74C and returns it.
 * Mode 2 draws the lines (box, date, text) fading in with the state's timer +0x748; another
 * non-zero mode loads the picture file of the kind's first entry into state +0xC + kind * 4. */
int func_003BB8E0(u8 kind, int mode)
{
    int count;
    u8 *st;
    int top, alpha, pass, m, h, y, k;
    u8 list[8];
    int n;
    u8 *date;
    int a, j;
    u8 *e;
    int at;
    u8 *lines, *text;

    lines = func_00329850();
    st = func_003B5E90();
    count = 0;
    *(LineList *)list = *(LineList *)g_0045D0C0;
    if (st == 0)
        return 0;

    g_0045D804 = 0;
    for (pass = 0; pass < 4; pass++) {
        for (k = 0; k < 0x2D; k = (k + 1) & 0xFF) {
            n = k & 0xFF;
            e = lines + n * 0x20;
            if (*(u32 *)e != 0 && (u32)kind == e[5] && count < 5 && pass == func_003BAE30(n)) {
                at = -1;
                switch (n) {
                case 0x22:
                case 0x23:
                case 0x24:
                case 0x25:
                case 0x26:
                case 0x27:
                case 0x28:
                case 0x29:
                    g_0045D804 = 1;
                    break;
                }
                /* a free slot takes the line, else it goes before the first line it sorts
                 * ahead of */
                for (j = 0; j < 5; j++) {
                    if (list[j] == 0xFF) {
                        list[j] = k;
                        break;
                    }
                    if (func_003BB660(list[j], k) != 0) {
                        at = j;
                        break;
                    }
                }
                if (at != -1) {
                    for (m = 5; m > at; m--)
                        list[m] = list[m - 1];          /* list[5]: a spare byte past the five */
                    list[at] = k;
                }
                count++;
            }
        }
    }

    *(int *)(st + 0x74C) = count;
    if (mode == 0)
        return count;

    y = 0;
    for (j = 0; j < count; j++) {
        y += func_003BB6F0((char *)PS2_PTR(func_003BB060(list[j])), &date, &text);
        y += 8;
    }
#ifdef SW2E_PC
    alpha = 0;              /* the original leaves it unset for other steps */
#endif
    y = 0x130 - y;
    top = y < 0x90 ? y : 0x90;
    for (j = 0; j < count; j++) {
        if (mode == 2) {
            a = *(int *)(st + 0x748) - 0x3C - j * 0x78;
            if (a < 0)
                a = 0;
            if (a > 0x80)
                a = 0x80;
            switch (*(int *)(st + 0x73C)) {
            case 2:
            case 3:
                alpha = st[0x764];
                break;
            case 4:
                st[0x764] = 0x80;
                break;
            case 0:
            case 1:
                alpha = a & 0xFF;
                break;
            }
            g_0056CCC8[0] = alpha;
            g_0056CCC8[1] = alpha;
            g_0056CCC8[2] = alpha;
            g_0056CCC8[3] = alpha;
            h = func_003BB6F0((char *)PS2_PTR(func_003BB060(list[j])), &date, &text);
            func_003BB7B0(0x20, top + 0x40, h, alpha);
            func_002C4F40(16.0f, (char *)date, 0x30, top + 0x48, 3, 0, 5);
            FONT_EDGE(5);
            FONT_SIZE(16.0f);
            func_00146270(text, 0x70, top + 0x48, 3, 0);
            top += h + 8;
            FONT_SIZE(16.0f);
            FONT_EDGE(5);
        } else if (j == 0) {
            *(u32 *)(st + kind * 4 + 0xC) =
                PS2_ADDR(func_001026D0(1, func_0032D180(func_002F27D0(*(u32 *)(lines + kind * 0x18 + 0x5A8))) + 0xD85,
                                       0, 1, 0, 0, "emp_ending_nenpyou.c", 0x36D));
        }
    }
    return count;
}
#pragma pop

/* 0x003BBFD0, 0x17C bytes, matching. Draws the page's officer portrait. */
void func_003BBFD0(void)
{
    u8 *q = func_00329850(), *p = func_003B5E90(), *slot;
    int *r;
    u8 a;
    u32 l;
    u32 v;

    if (p == 0)
        return;
    l = p[0x763];
    slot = (u8 *)&((u32 *)(p + 0xC))[l];
    if (PS2_LOADP(u8 *, slot) == 0)
        return;
    r = &((int (*)[6])(q + 0x5A0))[l][2];
    func_0032D180(func_002F27D0(*r));
    a = p[0x764];
    switch (*(int *)(p + 0x73C)) {
    case 3:
    case 2:
        v = func_003BBEC0(l);
        if ((v & 0xFF) != 0xFF && *r == ((int (*)[6])(q + 0x5A0))[v & 0xFF][2])
            a = 0x80;
        break;
    case 1:
        if ((u8)l > 0) {
            v = func_003BBF30(l);
            if ((v & 0xFF) != 0xFF && *r == ((int (*)[6])(q + 0x5A0))[v & 0xFF][2])
                a = 0x80;
        }
        break;
    }
    func_001ABA70(PS2_LOADP(u8 *, slot), 0x28, 0x30, 0, 0xC0, 0xC0, a, 0, 0);
}

/* 0x003BC450, 0x188 bytes, matching. Opens the report. */
void func_003BC450(void)
{
    u8 *p = func_003B5E90(), *q = func_00329850();
    u8 k;

    g_0045D800 = 0;
    g_0045D804 = 0;
    p[0x763] = 0;
    *(int *)(p + 0x748) = 0;
    *(int *)(p + 0x74C) = 0;
    PS2_STOREP(u8 *, (p + 8), func_001026D0(1, 0xD83, 0, 1, 0, 0, g_0045BB50, 0x432));
    for (k = 1; k < 5; k++) {
        u8 *r = q + k * 0x18;
        u64 *d = (u64 *)(r + 0x5B0);

        if (*d == 0)
            *d = *(u64 *)(r + 0x598);
    }
    func_003A7C10();
    func_003A5FA0(1, 1, 0, 1);
    func_003A9010(0);
    func_003A9170();
    func_003A93A0(1);
    func_003A9AF0(0);
    func_003BC150();
    func_003BB520(p[0x763]);
    for (k = 0; k < 5; k++) {
        *(int *)(p + k * 4 + 0xC) = 0;
        func_003BB8E0(k, 1);
    }
    func_00102960(1);
    func_001B8F60(1, 6, 1);
    if (*(int *)(p + 0x75C) == 6 && func_003C1850() == 0)
        func_0017E010(0x2F);
    else
        func_0017E010(0x31);
}

/* 0x003BC5E0, 0x7C bytes, matching. Closes it. */
void func_003BC5E0(void)
{
    int k;
    u8 *p = func_003B5E90();

    if (PS2_LOADP(u8 *, (p + 8)) != 0) {
        func_00102EC0(PS2_LOADP(u8 *, (p + 8)));
        PS2_STOREP(u8 *, (p + 8), 0);
    }
    for (k = 0; k < 5; k++) {
        if (PS2_LOADP(u8 *, (p + 0xC + k * 4)) != 0) {
            func_00102EC0(PS2_LOADP(u8 *, (p + 0xC + k * 4)));
            PS2_STOREP(u8 *, (p + 0xC + k * 4), 0);
        }
    }
    func_003A93A0(0);
    func_003A9AF0(1);
}

/* 0x003BC760, 0x12C bytes, matching. Steps the report's pages. */
void func_003BC760(void)
{
    u8 *p = func_003B5E90();
    int v;

    switch (*(int *)(p + 0x73C)) {
    case 0:
        p[0x764] = 0x80;
        break;
    case 1:
        p[0x764] += 2;
        if (!(p[0x764] < 0x80))
            *(int *)(p + 0x73C) = 0;
        break;
    case 2:
        p[0x764] -= 2;
        if (!(p[0x764] < 0x80))
            p[0x764] = 0;
        if (p[0x764] == 0 && *(int *)(p + 0x73C) == 2)
            *(int *)(p + 0x73C) = 3;
        break;
    case 4:
        p[0x764] = 0x80;
        break;
    case 3:
        do {
            func_003BB5F0();
            v = func_003BB8E0(p[0x763], 0);
            if (v > 0 || !(p[0x763] < 5))
                break;
        } while (v == 0);
        *(int *)(p + 0x748) = 0;
        *(int *)(p + 0x73C) = 1;
        break;
    }
}

/* The report's frame, the Empire screens' state and their glue, an idle timer and two buffers
 * (parts of 0x003BC890-0x003BF9DC). */

typedef struct {
    short x0, y0, w0, h0;
    short x1, y1, w1, h1;
    u8 alpha0, alpha1;
    u8 frames;
    u8 timer;
} WindowAnim;

typedef struct { int x, y, w, h, a; } Box5;

extern char g_0045BC08[];
extern int g_007BC2A0[], g_007BC2A4[], g_007BC2A8[], g_007BC2AC[];   /* the idle timer */
extern u8 g_007BC1E0[0xC][0x10];
extern u8 g_007BC2B0[2][0x1410];
extern int g_0045D810, g_0045D0C8, g_0045D808;   /* (small data) */
extern float g_0045D80C;                 /* (small data) */
float func_00136C88(float x);            /* sinf */
float func_00136AB0(float x);            /* cosf */

void func_0039F580(void);
void func_003B2170(void);
static void func_003BF5F0(float dt, int k);

/* 0x003BC890, 0x1EC bytes, matching. The report's frame (pages last 210 frames more each, or until a
 * button). */
int func_003BC890(void)
{
    u8 *p = func_003B5E90();
    int l = *(int *)(p + 0x74C), min = l * 0x78 + 0x3C, extra = g_0045D804 != 0 ? 0xB4 : 0;

    if (*(int *)(p + 0x710) == 0) {
        func_003BC450();
        *(int *)(p + 0x710) = 1;
    }
    func_003BC760();
    if (*(int *)(p + 0x73C) != 3) {
        if (extra + (min + 0x96 + l * 0x1E) <= *(int *)(p + 0x748))
            *(int *)(p + 0x73C) = 2;
        if ((PAD1_HELD_S() & 0x40) != 0) {
            if (!(min < *(int *)(p + 0x748)))
                *(int *)(p + 0x748) = min;
            else
                *(int *)(p + 0x73C) = 2;
        }
        if ((PAD1_HELD_S() & 0x800) != 0) {
            p[0x763] = 5;
            func_003BB5F0();
            *(int *)(p + 0x73C) = 4;
        }
    }
    if (!report_busy())
        *(int *)(p + 0x748) += 1;
    return 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003BD2A0, 0x14C bytes, matching. Sets up the Empire screens' state (which menus have content). */
void func_003BD2A0(u8 *b)
{
    int *p = (int *)b, k;

    func_00118850((unsigned char *)(p), 0x34);
    p[10] = 0;
    p[11] = 0;
    p[12] = (int)PS2_ADDR(func_001026D0(1, 0x85, 0, 1, 0, 0, g_0045BC08, 0x28));
    for (k = 0; k < 10; k++)
        p[k] = 1;
    p[6] = 0;
    for (k = 0; k < 4; k++) {
        if (func_003A1FC0(k) != 4) {
            p[6] = 1;
            break;
        }
    }
    p[7] = 0;
    for (k = 0; k < 0x3A; k++) {
        if (!func_003A01A0(k))
            continue;
        p[7] = 1;
        break;
    }
    p[8] = 0;
    for (k = 0x3B; k < 0x59; k++) {
        if (!func_003A01A0(k))
            continue;
        p[8] = 1;
        break;
    }
}
#pragma pop

/* 0x003BD4A0, 0x98 bytes, matching. Closes the Empire screens. */
void func_003BD4A0(void)
{
    func_003BD3F0(g_007BC1A0);
    func_00395420();
    func_003978F0();
    func_0039F580();
    func_003E7C00();
    func_003EEF50();
    func_003B2170();
    func_00397230();
    func_003E4D80();
    if (func_003E9730() != 0) {
        if (func_003E96E0() != 0)
            func_003E9690();
        else
            func_003E9630();
    }
}

/* 0x003BD710, 0x84 bytes, matching. The banner window comes in. */
void func_003BD710(void)
{
    u8 *p = func_003BD6F0();
    WindowAnim *w = (WindowAnim *)(p + 0xC);

    p[0x20] = 0;
    w->x0 = 0x100; w->y0 = 0xC0; w->w0 = 0; w->h0 = 0;
    w->x1 = 0x100; w->y1 = 0xC0; w->w1 = 0; w->h1 = 0;
    w->frames = 0; w->timer = 0;
    w->alpha0 = 0; w->alpha1 = 0;
    w->x1 = 0; w->y1 = 0x8A; w->w1 = 0x200; w->h1 = 0x6C;
    w->alpha1 = 0x80;
    w->frames = 10;
}

/* 0x003BD890, 0x6C bytes, matching. Its argument back for 0-7 (a jump table of returns). */
int func_003BD890(int k)
{
    switch (k) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    }
}

/* 0x003BD900, 0x34 bytes, matching. Whether boxes 0x13 or 0x14 are moving. */
int func_003BD900(void)
{
    return func_003DC2D0(0x13) != 0 || func_003DC2D0(0x14) != 0;
}

/* 0x003BE6B0, 0x9C bytes, matching. */
void func_003BE6B0(void)
{
    Box5 b;

    b.x = 8; b.y = 0x67; b.w = 0xB8; b.h = 0x12; b.a = 0x80;
    func_003DC090(0x13, &b);
    func_003DC0E0(0x13, 1, 0xB);
    b.x = 0xF0; b.y = 0x34; b.w = 0x108; b.h = 0x38; b.a = 0x80;
    func_003DC090(0x14, &b);
    func_003DC0E0(0x14, 2, 1);
}


/* The banners (0x7BC2B0, two cloths of 7 x 4 nodes, 0x50 bytes each: position +0, mass +0x40,
 * 1/mass +0x44, pinned +0x48; springs from +0x8C0, 0x18 bytes each: node a, node b, stiffness,
 * damping, rest length; wind direction +0x13E0, phase +0x1400). */
typedef struct {
    float pos[4], speed[4], change[4], force[4];
    float mass, per_mass;               /* +0x40, +0x44 */
    int pinned;                         /* +0x48 */
    int unknown_4C;
} ClothNode;                            /* 0x50 bytes */
typedef struct {
    ps2ptr a, b;                        /* the two nodes */
    float stiff, damp, rest;            /* +8, +0xC, +0x10 */
    int unknown_14;
} ClothSpring;                          /* 0x18 bytes */
typedef struct {
    float normal[4];
    ps2ptr node;
    int unknown_14[3];
} ClothHit;                             /* 0x20 bytes: a node on the pole */
#define CLOTH(c) ((ClothNode (*)[4])(c))
#ifndef PI_F
#define PI_F 3.1415927f
#endif
#ifndef TWO_PI_F
#define TWO_PI_F 6.2831855f
#endif

/* Sets the spring `s` between nodes `a` and `b` (its rest length: their distance now), then
 * takes the next one. */
#define cloth_spring(s, d, na, nb)                                      \
    do {                                                                \
        s->a = PS2_ADDR(na);                                            \
        s->b = PS2_ADDR(nb);                                            \
        s->stiff = 90.68f;                                              \
        s->damp = 4.0f;                                                 \
        v4_sub(d, PS2_PTR(s->a), PS2_PTR(s->b));                        \
        s->rest = v_dist(d, PS2_PTR(0x700000C0));                       \
        s++;                                                            \
    } while (0)

typedef struct {
    ClothNode node[7][4];
    ClothSpring spring[0x51];           /* +0x8C0 */
    int unknown_1058[2];
    ClothHit hit[0x1C];                 /* +0x1060 */
    float wind[4], push[4];             /* +0x13E0 its direction, +0x13F0 its force now */
    float phase;                        /* +0x1400 */
} Cloth;

/* 0x003BE750, 0x1F0 bytes, matching. A banner's nodes at rest: 4 across (50.4 apart), 7 down (75 apart,
 * from y -675), 20 behind the pole; masses by place (corners 1, edges 3 or 8, inside 6); the
 * first row is pinned. */
static void func_003BE750(u8 *c)
{
    int k, r;

    for (r = 0; r <= 6; r++) {
        for (k = 0; k <= 3; k++) {
            ClothNode *n = &CLOTH(c)[r][k];
            float m;

            if (r == 0 && k == 0)
                m = 1.0f;
            else if (r == 6 && k == 0)
                m = 1.0f;
            else if (r == 0 && k == 3)
                m = 1.0f;
            else if (r == 6 && k == 3)
                m = 1.0f;
            else if ((r == 0 || r == 6) && k != 0 && k != 3)
                m = 3.0f;
            else if (r != 0 && r != 6 && (k == 0 || k == 3))
                m = 8.0f;
            else
                m = 6.0f;
            n->mass = m * 2.2222223f / 3.0f;
            n->per_mass = 1.0f / n->mass;
            n->pos[0] = (float)k * 50.399998f + -75.6f;
            n->pos[1] = (float)r * 75.0f + -450.0f - 225.0f;
            n->pos[2] = -20.0f;
            n->pos[3] = 1.0f;
            n->speed[0] = 0.0f;
            n->speed[1] = 0.0f;
            n->speed[2] = 0.0f;
            n->speed[3] = 0.0f;
            n->change[0] = 0.0f;
            n->change[1] = 0.0f;
            n->change[2] = 0.0f;
            n->change[3] = 0.0f;
            n->force[0] = 0.0f;
            n->force[1] = 0.0f;
            n->force[2] = 0.0f;
            n->force[3] = 0.0f;
            if (r == 0)
                n->pinned = 1;
            else
                n->pinned = 0;
        }
    }
}

/* 0x003BE940, 0x340 bytes, matching. The springs of a banner: across, down and both diagonals. */
static void func_003BE940(u8 *c)
{
    ClothSpring *s = (ClothSpring *)(c + 0x8C0);
    float d[4];
    int r, k;

    for (r = 0; r <= 6; r++) {
        for (k = 0; k <= 3; k++) {
            if (k < 3)
                cloth_spring(s, d, &CLOTH(c)[r][k], &CLOTH(c)[r][k + 1]);
            if (r < 6)
                cloth_spring(s, d, &CLOTH(c)[r][k], &CLOTH(c)[r + 1][k]);
            if (r < 6 && k < 3)
                cloth_spring(s, d, &CLOTH(c)[r][k], &CLOTH(c)[r + 1][k + 1]);
            if (k > 0 && r < 6)
                cloth_spring(s, d, &CLOTH(c)[r][k], &CLOTH(c)[r + 1][k - 1]);
        }
    }
}

/* 0x003BEC80, 0x58 bytes, matching. Sets a banner's wind direction (normalized) and clears what follows. */
static void func_003BEC80(u8 *c, float *v)
{
    v4_copy(c + 0x13E0, v);
    v4_normal(c + 0x13E0, c + 0x13E0);
    *(u32 *)(c + 0x13F0) = 0;
    *(u32 *)(c + 0x13F4) = 0;
    *(u32 *)(c + 0x13F8) = 0;
    *(u32 *)(c + 0x13FC) = 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003BECE0, 0x220 bytes, matching. Sets up both banners (wind from 3/4 pi, random phases), clears the
 * 12 records at 0x7BC1E0 and starts the idle timer (0x003BF6F0). */
void func_003BECE0(void)
{
    float dir[4];
    int i, k;
    u8 *e;

    dir[0] = func_00136C88(2.3561945f);
    dir[1] = 0.0f;
    dir[2] = func_00136AB0(2.3561945f);
    dir[3] = 0.0f;
    for (i = 0; i < 2; i++) {
        u8 *c = g_007BC2B0[i];

        func_003BE750(c);
        func_003BE940(c);
        func_003BEC80(c, dir);
        *(float *)(c + 0x1400) = -PI_F + TWO_PI_F * (float)((RAND16() & 0xFFFF) % 0xFFFF) / 65536.0f;
    }
    for (e = g_007BC1E0[0], k = 0; k < 0xC; k++, e += 0x10) {
        *(u32 *)e = 0;
        *(u32 *)(e + 4) = 0;
        *(u32 *)(e + 8) = 0;
        e[0xC] = 0;
    }
    g_007BC2A0[0] = 0;
    g_007BC2A4[0] = 250 + (RAND16() & 0xFFFF) % 250;
    g_007BC2A8[0] = *(volatile int *)g_007BC2A4 + 200 + (RAND16() & 0xFFFF) % 200;   /* (read back) */
    g_007BC2AC[0] = 0;
    g_0045D80C = 5.0f;
    g_0045D810 = 0;
}
#pragma pop

/* ---- The banners' cloth each frame (nodes: velocity +0x10, acceleration +0x20, force +0x30;
 * pole contacts from +0x1060: 28 x (normal, node address)) ---- */



/* 0x003BEF00, 0x174 bytes, matching. The banner's wind force this frame (+0x13F0): its direction times
 * the strength squared, gusting by the sine of a phase moved by a small random step (0.4 or 0.2
 * of the strength while the sine is low); none while the idle timer is on. */
void func_003BEF00(u8 *c)
{
    Cloth *b = (Cloth *)c;
    float f, *w;

    if (g_007BC2AC[0] == 0) {
        float s;
        u32 r = (RAND16() & 0xFFFF) % 0xFFFF;

        b->phase += PI_F * (0.01f * (float)r / 65536.0f);
        if (b->phase > PI_F)
            b->phase = -PI_F;
        s = func_00136C88(b->phase);
        f = g_0045D80C;
        if (s > 0.0f)
            f = f;
        else
            f = s > -0.9424779f ? 0.4f * f : 0.2f * f;
        f *= f;
    } else {
        f = 0.0f;
    }
    w = b->push;
    v3_scale(w, b->wind, f);
}

/* 0x003BF080, 0x2A0 bytes, matching. The banner's forces: per free node the air drag (against its
 * velocity, 0.01 x speed squared), the wind and its weight (mass x 19.6133); pinned nodes none;
 * then the 81 springs (stiffness x stretch and damping, both along the spring). */
static void func_003BF080(u8 *c)
{
    ClothNode *n;
    ClothSpring *s;
    float u[4], d[4], step[4], push[4], back[4], len, inv, k, weight;
    int i;

    func_003BEF00(c);
    n = (ClothNode *)c;
    for (i = 0; i < 0x1C; i++, n++) {
        if (n->pinned == 0) {
            v3_scale(u, n->speed, -1.0f);
            v4_normal(u, u);
            k = 0.01f * v_dot(n->speed, n->speed);
            v3_scale(n->force, u, k);
            v4_add(n->force, n->force, c + 0x13F0);
            k = 19.6133f;
            k *= n->mass;
            n->force[1] += k;
        } else {
            n->force[0] = 0.0f;
            n->force[1] = 0.0f;
            n->force[2] = 0.0f;
            n->force[3] = 0.0f;
        }
    }
    s = (ClothSpring *)(c + 0x8C0);
    for (i = 0; i < 0x51; i++, s++) {
        ClothNode *a = (ClothNode *)PS2_PTR(s->a), *b = (ClothNode *)PS2_PTR(s->b);

        v4_sub(step, a, b);
        v4_sub(d, a, b);                /* (the places again, as the original) */
        len = SW2E_NZ(v_dist(step, PS2_PTR(0x700000C0)));
        inv = 1.0f / len;
        k = -(s->stiff * (len - s->rest) + inv * (s->damp * v_dot(d, step)));
        k *= inv;
        v3_scale(push, step, k);
        if (a->pinned == 0)
            v4_add(a->force, a->force, push);
        if (b->pinned == 0) {
            v3_scale(back, push, -1.0f);
            v4_add(b->force, b->force, back);
        }
    }
}

/* 0x003BF320, 0x200 bytes, matching. The banner's pole contacts: the free nodes within 20 of the pole
 * (x = z = 0, from y -800 to 0) and moving into it, each with the flat direction from the pole;
 * whether there is any. */
#pragma push
#pragma opt_unroll_loops on
#pragma opt_lifetimes off
static int func_003BF320(u8 *c)
{
    ClothHit *h;
    ClothNode *n;
    int i, k, any = 0;

    h = (ClothHit *)(c + 0x1060);
    for (k = 0; k < 0x1C; k++, h++) {
        h->node = 0;
        h->normal[0] = 0.0f;
        h->normal[1] = 0.0f;
        h->normal[2] = 0.0f;
        h->normal[3] = 0.0f;
    }
    h = (ClothHit *)(c + 0x1060);
    n = (ClothNode *)c;
    for (i = 0; i < 0x1C; i++, n++) {
        if (n->pinned == 0) {
            float flat = v_distxz(n, PS2_PTR(0x700000C0)), out[4], dot;

            out[0] = n->pos[0];
            out[1] = 0.0f;
            out[2] = n->pos[2];
            dot = v_dot(n->speed, out);
            if (flat <= 20.0015f && n->pos[1] > -800.0f && n->pos[1] < 0.0f && dot < 0.0001f) {
                h->node = PS2_ADDR(n);
                any = 1;
                v4_normal(h, out);
                h++;
            }
        }
    }
    return any;
}
#pragma pop

/* 0x003BF520, 0xC8 bytes, matching. The pole contacts' bounce: each node's velocity into the pole
 * reversed at 1.25, the rest halved. */
static void func_003BF520(u8 *c)
{
    ClothHit *h = (ClothHit *)(c + 0x1060);
    float in[4], rest[4];
    int i;

    for (i = 0; i < 0x1C; i++, h++) {
        if (h->node != 0) {
            u8 *v = (u8 *)PS2_PTR(h->node) + 0x10;

            v3_scale(in, h, v_dot(h, v));
            v4_sub(rest, v, in);
            v3_scale(in, in, -1.25f);
            v3_scale(rest, rest, 0.5f);
            v4_add(v, in, rest);
        }
    }
}

/* 0x003BF5F0, 0xF4 bytes, matching. Steps banner `k` by `dt`: its forces, then per node the
 * acceleration (force / mass), velocity and position, the pole contacts tested again after
 * each node and bounced. */
static void func_003BF5F0(float dt, int k)
{
    u8 *c = g_007BC2B0[k];
    ClothNode *n;
    float s[4];
    int i;

    func_003BF080(c);
    n = (ClothNode *)c;
    for (i = 0; i < 0x1C; i++, n++) {
        v3_scale(n->change, n->force, n->per_mass);
        v3_scale(s, n->change, dt);
        v4_add(n->speed, n->speed, s);
        v3_scale(s, n->speed, dt);
        v4_add(n, n, s);
        if (func_003BF320(c) != 0)
            func_003BF520(c);
    }
}

/* 0x003BF6F0, 0xE4 bytes, matching. An idle timer: on (g_007BC2AC) for a random while every 5-10
 * seconds. */
static void func_003BF6F0(void)
{
    u32 r;

    g_007BC2A0[0]++;
    if (g_007BC2A0[0] < g_007BC2A4[0]) {
        g_007BC2AC[0] = 0;
    } else if (g_007BC2A8[0] < g_007BC2A0[0]) {
        r = RANDOM() % 200;
        g_007BC2A8[0] = *(volatile int *)g_007BC2A4 + 200 + r;   /* reloaded after the seed store */
        r = RANDOM() % 0xFA;
        g_007BC2A4[0] = r + 0xFA;
        g_007BC2A0[0] = 0;
        g_007BC2AC[0] = 0;
    } else {
        g_007BC2AC[0] = 1;
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003BF7E0, 0x3C bytes, matching. */
void func_003BF7E0(void)
{
    int k;

    for (k = 0; k < 0xC; k++)
        g_007BC1E0[k][0xC] = 0;
}
#pragma pop

/* 0x003BF820, 0x90 bytes, matching. Drops the entries not kept this frame, then steps. */
void func_003BF820(void)
{
    int k;

    for (k = 0; k < 0xC; k++) {
        u32 *e = (u32 *)g_007BC1E0[k];

        if (e[1] != 0 && g_007BC1E0[k][0xC] == 0) {
            e[0] = 0;
            e[1] = 0;
            e[2] = 0;
        }
    }
    for (k = 0; k < 2; k++)
        func_003BF5F0(1.0f / 60.0f, k);
    func_003BF6F0();
}

/* 0x003BF8B0, 0x40 bytes, matching. The next of two buffers. */
#define SLOT_CACHE ((u8 *)g_007BC1E0)

static u8 *func_003BF8B0(void)


{
    int v = g_0045D810;

    g_0045D810++;
    if (g_0045D810 >= 2)
        g_0045D810 = 0;
    return g_007BC2B0[v];
}

/* 0x003BF8F0, 0x94 bytes, matching. Index of the cache slot (12 x 0x10 at 0x007BC1E0: +0 buffer, +4 a,
 * +8 b) holding key (a, b); a new key takes the first free slot (a == 0) with the next buffer
 * (func_003BF8B0). Returns 12 when full. */
int func_003BF8F0(int a, int b)
{
    u8 *e;
    int i;
    u8 *f;
    int j;

    for (i = 0, e = SLOT_CACHE; i < 12; i++, e += 0x10) {
        if (*(int *)(e + 4) == a && *(int *)(e + 8) == b)
            return i;
    }
    for (j = 0, f = SLOT_CACHE; j < 12; j++, f += 0x10) {
        if (*(int *)(f + 4) == 0) {
            *(int *)(f + 4) = a;
            *(int *)(f + 8) = b;
            *(u32 *)f = PS2_ADDR(func_003BF8B0());
            return j;
        }
    }
    return 12;
}

/* 0x003BF990, 0x24 bytes, matching. */
void func_003BF990(int obj, int k)
{
    g_0045D0C8 = func_003BF8F0(obj, k);
    g_0045D808 = 0;
}

/* 0x003BF9C0, 0xC bytes, matching. */
void func_003BF9C0(void)
{
    g_0045D0C8 = 0xC;
}

/* 0x003BF9D0, 0x10 bytes, matching. */
static int func_003BF9D0(void)
{
    return g_0045D0C8 != 0xC;
}

/* Writes words at the frame's packet pointer (scratchpad 0x158). */
#define BANNER_PK (*(u32 *)PS2_PTR(0x70000158))
#define BANNER_WORD(x)                                                  \
    do {                                                                \
        u32 *w_ = (u32 *)PS2_PTR(BANNER_PK);                            \
                                                                        \
        BANNER_PK = PS2_ADDR(w_ + 1);                                   \
        *w_ = (x);                                                      \
    } while (0)
#define BANNER_WORD2(x, y)                                              \
    do {                                                                \
        u32 *w_ = (u32 *)PS2_PTR(BANNER_PK);                            \
                                                                        \
        w_[0] = (x);                                                    \
        w_[1] = (y);                                                    \
        BANNER_PK = PS2_ADDR(w_ + 2);                                   \
    } while (0)

/* 0x003BF9E0, 0x1D4 bytes. Draws a banner model part (`part`: +0 its packet, +4 its
 * quadword count, +0xE its texture) with the current banner's cloth: the part's texture
 * (0x001F48A0 on the scratchpad TEX0 list 0x760), its packet copied into the frame's packet
 * after a cnt tag, then its vertex positions (count in the packet's +4, low 14 bits; at
 * 0x20 + count x 12 bytes) taken from the cloth's points (record 0x007BC1E0 of the banner,
 * rows of 0x140, two points per row, the column by the call count g_0045D808), z at most
 * -10. */
void func_003BF9E0(u8 *part)
{
    int tex = *(short *)(part + 0xE);
    ClothNode (*cloth)[4] = (ClothNode (*)[4])PS2_PTR(*(u32 *)g_007BC1E0[g_0045D0C8]);
    u8 *pk;
    u32 n;
    u32 i;
    float *v;

    if (*(int *)PS2_PTR(0x70000768) != tex) {
        func_001F48A0((unsigned long long *)PS2_PTR(*(u32 *)PS2_PTR(0x70000760) + tex * 0x10));
        *(int *)PS2_PTR(0x70000768) = tex;
    }
    n = *(u32 *)((u8 *)PS2_PTR(*(u32 *)part) + 4) & 0x3FFF;
    BANNER_WORD2(*(short *)(part + 4) | 0x10000000, 0);
    BANNER_WORD(0x11000000);
    BANNER_WORD(0);
    func_00118AC0((u32 *)PS2_PTR(BANNER_PK), (u8 *)PS2_PTR(*(u32 *)part), *(short *)(part + 4) * 16);
    pk = (u8 *)PS2_PTR(BANNER_PK);
    BANNER_PK = PS2_ADDR(pk) + ((*(short *)(part + 4) << 4) & ~3);
    v = (float *)(pk + (n * 3 + 8) * 4);
    for (i = 0; i < n; i++, v += 3) {
        int row = (int)i / 2, col = g_0045D808 == 0 ? 1 : g_0045D808 == 1 ? 2 : 0;
        float *p;

        col += 1 - (i & 1);
        p = cloth[row][col].pos;
        v[0] = p[0];
        v[1] = p[1];
        if (p[2] > -10.0f)
            v[2] = -10.0f;
        else
            v[2] = p[2];
    }
    g_0045D808++;
}

/* 0x003BFBC0, 0x64 bytes, matching. Draws model part `part` (index `i`) as a banner cloth (0x003BF9E0)
 * when a banner is on (0x003BF9D0) and the part is 4, 5 or 6; returns whether it did. */
int func_003BFBC0(u8 *part, int i)
{
    if (func_003BF9D0() == 0)
        return 0;
    if (i != 4 && i != 5 && i != 6)
        return 0;
    func_003BF9E0(part);
    return 1;
}

/* 0x0039F580, 0x8 bytes, matching. Empty. */
void func_0039F580(void)
{
}

/* 0x0039F940, 0xC bytes, matching. Keeps a value for the next screen (0x007BAC2C). */
void func_0039F940(int v)
{
    *(int *)PS2_PTR(0x007BAC2C) = v;
}

/* 0x0039F950, 0xC bytes, matching. The same at 0x007BAC30. */
void func_0039F950(int v)
{
    *(int *)PS2_PTR(0x007BAC30) = v;
}

/* 0x0039F9E0, 0xC bytes, matching. The same at 0x007BAC34. */
void func_0039F9E0(int v)
{
    *(int *)PS2_PTR(0x007BAC34) = v;
}

extern int g_007BAC24[], g_007BAC28[];

/* 0x0039F920, 0x14 bytes, matching. Keeps the two values the next screen shows (0x007BAC24 / 28). */
void func_0039F920(int a, int b)
{
    g_007BAC24[0] = a;
    g_007BAC28[0] = b;
}

/* 0x0039F330, 0x8 bytes, matching. Empty. */
void func_0039F330(void)
{
}

extern int g_0045D1C8;                   /* (small data) the display mode (1: field) */

/* 0x003B4A40, 0x39C bytes, matching. Draws the (u, v, uw x vh) part of picture `i` of `pack` at (x, y, z) as
 * w x h on the 640 x 480 layout (layer `layer`): grey 0x80, or 0x56 unless `bright`; alpha
 * 0x50/0x80 of `alpha` when `dim`. */
void func_003B4A40(unsigned char *pack, int i, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   u8 alpha, int layer, int bright, int dim)
{
    u8 *img, *s;
    u64 tex0, c, zz;
    float f;
    u8 g;

    if (dim != 0)
        alpha = alpha * 0x50 / 0x80;
    if (bright != 0)
        f = 1.0f;
    else
        f = 0.675f;
    g = (u8)(f * 128.0f);
    img = pack + *(int *)(pack + 8) * ((int (*)[2])(pack + 0x10))[i][0];
    func_00106F10(img);
    if (g_0045D1C8 == 1)
        tex0 = func_00104AC0(img, 0x1320, layer);
    else
        tex0 = func_00104AC0(img, 0x1D00, layer);
    tex0 = func_00106C50(tex0, func_00104D00(img, 0x3FFC, layer));
    s = func_00105860(tex0, 0);
    *(u64 *)(s + 0x20) = (u64)g | (u64)g << 8 | (u64)g << 16 | (u64)alpha << 24 | 0x3F80000000000000ULL;
    *(u64 *)(s + 0x28) = (long long)(u * 0x10 | 8) | (long long)(v * 0x10 | 8) << 16;
    *(u64 *)(s + 0x38) = (long long)((uw - 1 + u) * 0x10 | 8) | (long long)((vh - 1 + v) * 0x10 | 8) << 16;
    *(u64 *)(s + 0x30) = (long long)(x * 0x10 + 0x7000)
        | (long long)((y * 0x280 / 0x1E0 * 0x1C0 / 0x200 * 0x10 - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x8000) << 16
        | (long long)(0xFFFE - z) << 32;
    *(u64 *)(s + 0x40) = (long long)((x + w) * 0x10 + 0x7000)
        | (long long)(((y + h) * 0x280 / 0x1E0 * 0x1C0 / 0x200 * 0x10 - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x8000) << 16
        | (long long)(0xFFFE - z) << 32;
    func_00105900(s, layer);
}

/* 0x003B4EC0, 0x90 bytes, matching. A 0x58 x 0x20 value button (row k of picture 0xD, or 0xE when selected and
 * not dimmed) at (x, y, z) on `layer`; dimmed with `dim`. */
void func_003B4EC0(int x, int y, int z, int layer, int k, int sel, int dim)
{
    int i, bright = sel;

    if (dim != 0) {
        i = 0xD;
        bright = 1;
    } else if (sel != 0) {
        i = 0xE;
    } else {
        i = 0xD;
        bright = 1;
    }
    func_003B4A40(TEX, i, x, y, z, 0x58, 0x20, 0, k * 0x20, 0x58, 0x20, 0x80, layer, bright, dim);
}

/* 0x003B5660, 0x7C bytes, matching. A 0x50 x 0x1C arrow button at (x, y, z): picture 0x28 when `lit`, else
 * 0x29; the upper or lower half of it (`upper`). */
void func_003B5660(int x, int y, int z, int alpha, int layer, int upper, int lit)
{
    func_001ABEA0(TEX, lit != 0 ? 0x28 : 0x29, x, y, z, 0x50, 0x1C, 0, upper != 0 ? 0 : 0x1C, 0x50, 0x1C, alpha,
                  layer, 0);
}
