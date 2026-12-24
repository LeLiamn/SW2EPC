/*
 * gen7_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

extern u8 g_004124F0[0xC];
extern u8 g_0043C120[0x400];
extern u8 g_0043C55C[];
extern u8 g_0043C648[];
extern u8 g_0043C6D4[];
extern u8 g_0043C7D8[0x4];
extern u8 g_0043C808[0x4];
extern u8 g_0043C828[0x4];
extern u8 g_0043C83C[0x4];
extern u8 g_004593A8[0x400];
extern u8 g_0056CCA4[0x24];
extern u8 g_005BA6A0[0x4];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[0x4];
extern u8 g_007B98A4[0xDE];
extern u8 g_007BA85D[];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
extern u32 g_7000015C;   /* (scratchpad) */

int func_001204B0();

/* 0x002D32B0, 0x1DC bytes, matching. Draws the two weapon kind names (func_0017CA50 0 / 1 of the kind
 * byte +7 of officer `o`'s record, texts 0x21F+ of 0x43C120) at x + 0x90, rows +0 / +8 of the
 * 0x20-byte layout `row` of 0x4124F0. */
extern int g_0056CCA4_c[4];
extern float g_0056CCC0_f[];
extern float g_0056CCC4_f[];
extern u32 g_005BA6A0_t[];
extern ps2ptr g_0043C120_t[];
extern int g_004124F0_r[];
#define WK_COLOUR(c) (g_0056CCA4_c[0] = (c), g_0056CCA4_c[1] = (c), g_0056CCA4_c[2] = (c), g_0056CCA4_c[3] = (c))
#define WK_SIZE(s) (g_0056CCC0_f[0] = (s), g_0056CCC4_f[0] = (s))
void func_002D32B0(int x, int y, int p2, int alpha, int o, int row)
{
    int kind;
    int a;
    int b;

    kind = *(u8 *)PS2_PTR(g_005BA6A0_t[0] + func_002F27D0(o) * 0x2C + 7);
    a = func_0017CA50(kind, 0);
    b = func_0017CA50(kind, 1);
    WK_COLOUR(6);
    WK_SIZE(16.0f);
    func_00146B40((u8 *)PS2_PTR(*(ps2ptr *)((u8 *)g_0043C120_t + (a + 0x21F) * 4)), x + 0x90, y + g_004124F0_r[row * 8] + 0x1E, 0x160,
                  0x10, alpha, 0);
    WK_COLOUR(6);
    WK_SIZE(16.0f);
    func_00146B40((u8 *)PS2_PTR(*(ps2ptr *)((u8 *)g_0043C120_t + (b + 0x21F) * 4)), x + 0x90, y + g_004124F0_r[row * 8 + 2] + 0x1E, 0x160,
                  0x10, alpha, 0);
    WK_SIZE(16.0f);
    WK_COLOUR(5);
}
#undef WK_COLOUR
#undef WK_SIZE

/* 0x00373A10, 0x60 bytes, matching. */
static int func_00373A10(void)
{
    if ((*(int *)g_007B98A4) >= 0x13 && (*(int *)g_007B98A4) <= 0x19)
        return 1;
    if ((*(int *)g_007B98A4) == 6)
        return 1;
    if ((*(int *)g_007B98A4) == 8)
        return 1;
    return (*(int *)g_007B98A4) == 9;
}

int func_002F7D90();
extern u8 g_0050074C[];
extern u8 g_0050074E[];
extern u8 g_00500764[];
extern u8 g_00500765[];
extern u8 g_007B98B0[];
extern u8 g_007B98B4[];
extern u8 g_007B9980[];
extern int g_007B98B8[];               /* per province: whether it may be chosen (1, 2) */
#define PAD1_READY ((*(u8 *)g_00500764 & 1) ? (*(u8 *)g_00500765 & 1) == 1 : 0)
#define CLAN_STATE (*(int *)g_007B98B4)
#define CLAN_SEL (*(short *)g_007B9980)

/* 0x00374250, 0x668 bytes, matching. The force choice's input (like 0x003748C0): state 1 = the force's
 * officers shown (cross: their list, by 0x002F8020 when 0x00373A10 says so, else the
 * province's 0x002F8160; triangle back), 2 = the list open; 0 = choosing on the map: in modes
 * 7 / 8 triangle leaves (0x00373F60), L1/R1 swap the map view, cross shows the officers; else
 * circle takes the selection if it may be played (table 0x007B98B8: 1, or 2 when 0x003740F0
 * refuses in mode 0), triangle leaves, L1/R1 swap, cross shows the officers. The D-pad (held)
 * moves the selection (0x00373DF0, with the map scrolled by 0x003736B0 / 0x00373720). 2 while
 * it goes on. */
int func_00374250(void)
{
    int pressed = (u16)(PAD1_READY ? *(u16 *)g_0050074C : 0);
    int held = (u16)(PAD1_READY ? *(u16 *)g_0050074E : 0);
    int r;
    short s;

    if (CLAN_STATE == 1) {
        if (func_00373A10() != 0) {
            if (pressed & 0x20) {
                r = func_002F7D90(0, (int (*)())func_002F8160, func_0030AFF0((int)func_00374E00()), 0, 1, 0);
                if (r != 0) {
                    func_003A9480(1);
                    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    CLAN_STATE = 2;
                    func_0032D300(2, PS2_ADDR(func_002F7B10()), r);
                } else {
                    func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else if (pressed & 0x10) {
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                CLAN_STATE = 0;
                func_003A9480(0);
            }
        } else {
            if (pressed & 0x20) {
                r = func_002F7D90(0, (int (*)())func_002F8020, (int)func_00374E00(), 0, 1, 0);
                if (r != 0) {
                    func_003A9480(1);
                    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    CLAN_STATE = 2;
                    func_0032D300(2, PS2_ADDR(func_002F7B10()), r);
                } else {
                    func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else if (pressed & 0x10) {
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                CLAN_STATE = 0;
                func_003A9480(0);
            }
        }
        return 2;
    }
    if (CLAN_STATE == 2) {
        if (func_0032D9C0() == 0)
            CLAN_STATE = 1;
        return 2;
    }
    if (*(int *)g_007B98A4 == 7 || *(int *)g_007B98A4 == 8) {
        if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00373F60();
            return 0;
        }
        if (*(int *)g_007B98A4 == 7 && (pressed & 0xC)) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)g_007B98B0 ^= 1;
        } else if (pressed & 0x20) {
            func_003A9480(1);
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_STATE = 1;
        }
    } else if (pressed & 0x40) {
        if (g_007B98B8[CLAN_SEL] == 1) {
            if (*(int *)g_007B98A4 == 0 && func_003740F0(CLAN_SEL) == 0)
                return 2;
            return 1;
        }
        func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else if (pressed & 0x10) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00373F60();
        return 0;
    } else if (pressed & 0xC) {
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(int *)g_007B98B0 ^= 1;
    } else if (pressed & 0x20) {
        func_003A9480(1);
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        CLAN_STATE = 1;
    }
    if (held & 0x1000) {
        s = func_00373DF0(CLAN_SEL, 0);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_SEL = s;
            func_00373540();
        }
        return 2;
    }
    if (held & 0x4000) {
        s = func_00373DF0(CLAN_SEL, 1);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_SEL = s;
            func_00373540();
        }
        return 2;
    }
    if (held & 0x8000) {
        s = func_00373DF0(CLAN_SEL, 2);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (func_00373720() != 0)
                func_003A9010(2);
            CLAN_SEL = s;
            func_00373540();
        }
        return 2;
    }
    if (held & 0x2000) {
        s = func_00373DF0(CLAN_SEL, 3);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (func_003736B0() != 0)
                func_003A9010(3);
            CLAN_SEL = s;
            func_00373540();
        }
        return 2;
    }
    return 2;
}

/* 0x00373B60, 0x290 bytes, matching. Draws the officer screen of state 0x7B98A4 (+0 screen, +0x10 page):
 * page 1 the officer's panel (func_0039D610 / func_0037FD50), page 2 func_0032D3C0, else the
 * officer's values (screen 8) or func_00386900, then the help line of the screen. Screen 6
 * draws on func_00365490's window, the others on func_0030D7D0's. */
#define OS_SCREEN (*(u32 *)g_007B98A4)
#define OS_MSG(t) func_001A7DC0((const char *)PS2_PTR((t)[0]), 0x80, 1)
extern ps2ptr g_0043C7D8_m[];   /* help lines (not in $gp) */
extern ps2ptr g_0043C808_m[];
extern ps2ptr g_0043C828_m[];
extern ps2ptr g_0043C83C_m[];
void func_00373B60(void)
{
    int v[8];
    int is6;
    u8 *w;
    int o;
    int k;
    int *p;

    is6 = 0;
    if (OS_SCREEN == 6)
        is6 = 1;
    if (*(u32 *)(g_007B98A4 + 0x10) == 1) {
        if (func_00373A10() != 0) {
            if (is6)
                w = func_00365490();
            else
                w = func_0030D7D0();
            func_0039D610(w, func_0030AFF0(func_00374E00()), is6);
            OS_MSG(g_0043C7D8_m);
        } else {
            if (is6)
                w = func_00365490();
            else
                w = func_0030D7D0();
            func_0037FD50(PS2_ADDR(w), 0x40, 100, func_00374E00());
            OS_MSG(g_0043C7D8_m);
        }
    } else if (*(u32 *)(g_007B98A4 + 0x10) == 2) {
        if (is6)
            w = func_00365490();
        else
            w = func_0030D7D0();
        func_0032D3C0(PS2_ADDR(w));
    } else {
        if (OS_SCREEN == 8) {
            o = func_0030AFF0(func_00374E00());
            for (k = 0, p = v; k < 3; k++, p++) {
                p[0] = func_002F9390(o, k);
                p[3] = 0;
            }
            func_0037F610(PS2_ADDR(func_0030D7D0()), 0x140, 0x3A, o, v);
        } else {
            func_00386900(*(u32 *)(g_007B98A4 + 0xC), *(short *)(g_007B98A4 + 0xDC), 0x140, 0x34, 0, 1, is6);
        }
        func_00373A70();
        if (is6)
            func_00368CB0();
        else if (OS_SCREEN == 8)
            OS_MSG(g_0043C83C_m);
        else if (OS_SCREEN == 7)
            OS_MSG(g_0043C828_m);
        else
            OS_MSG(g_0043C808_m);
    }
}
#undef OS_SCREEN
#undef OS_MSG

/* 0x00395C90, 0x18C bytes, matching. */
void func_00395C90(void)
{
    u8 auStack_80[128];
    int iVar1;

    if (((struct { signed char b0 : 1; } *)g_007BA85D)->b0 != 0) {
        func_002C7310(0xE8, 0x126, 0, 0x110, 0x2C, 0x80, 0);
        *(u32 *)(g_0056CCA4) = 6;
        *(u32 *)(g_0056CCA4 + 0x4) = 6;
        *(u32 *)(g_0056CCA4 + 0x8) = 6;
        *(u32 *)(g_0056CCA4 + 0xC) = 6;
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41A00000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41A00000;
        func_00146270((u8 *)func_00372A00(), 0xF0, 0x12A, 1, 0);
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        *(u32 *)(g_0056CCA4) = 5;
        *(u32 *)(g_0056CCA4 + 0x4) = 5;
        *(u32 *)(g_0056CCA4 + 0x8) = 5;
        *(u32 *)(g_0056CCA4 + 0xC) = 5;
        iVar1 = func_003956B0();
        func_001204B0(auStack_80, ((u8 *)PS2_PTR(*(ps2ptr *)(g_0043C120 + (iVar1 + 0x2FF) * 4))));
        *(u32 *)(g_0056CCA4) = 6;
        *(u32 *)(g_0056CCA4 + 0x4) = 6;
        *(u32 *)(g_0056CCA4 + 0x8) = 6;
        *(u32 *)(g_0056CCA4 + 0xC) = 6;
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        func_00146B40(auStack_80, 0xF0, 0x13E, 0x100, 0x10, 1, 0);
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        *(u32 *)(g_0056CCA4) = 5;
        *(u32 *)(g_0056CCA4 + 0x4) = 5;
        *(u32 *)(g_0056CCA4 + 0x8) = 5;
        *(u32 *)(g_0056CCA4 + 0xC) = 5;
    }
}

/* 0x0039DF30, 0xE4 bytes, matching. */
void func_0039DF30(void)
{
    int box[8];
    u8 *e;
    int n;
    int k;
    int x;
    int y;

    e = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6AC));
    n = e[0x26];
    func_003DC180(0xF, 0, box);
    func_002C7310(box[0], 0x58, 0, 0x128, n * 0x18 + 0x10, 0x80, 1);
    x = box[0] + 8;
    k = 0;
    if (0 < n) {
        y = 0x60;
        do {
            func_00381DF0(PS2_ADDR(func_0030D7D0()), x, y, e[k + 0x20], 0, 1);
            k++;
            y += 0x18;
        } while (k < n);
    }
    func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C55C))), 0x80, 1);
}

/* 0x0039E2F0, 0x8C bytes, matching. */
void func_0039E2F0(void)
{
    u8 *q;
    u32 a;
    u32 b;

    q = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6AC)) + 0x28;
    a = PS2_ADDR(func_0030D800());
    b = PS2_ADDR(func_0030D810());
    func_003F0EC0(a, b, q);
    if (*(int *)(q + 0x140) < 2) {
        func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C55C))), 0x80, 1);
    }
    else {
        func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C648))), 0x80, 1);
    }
}

/* 0x003BD230, 0x60 bytes, matching. */
void func_003BD230(void)
{
    u8 * iVar1;
    u8 * iVar2;

    iVar1 = func_00390940();
    iVar2 = func_003BD210();
    func_003B3DD0(1, *(u32 *)(iVar2 + 0x18));
    if (*(int *)(iVar1 + 0x8E6C) == 4) {
        func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C6D4))), 0x80, 2);
    }
}
