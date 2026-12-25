/*
 * battle_hud.c - pieces of the battle screen's overlay (parts of 0x003DEB30-0x003E44FC): each
 * piece has an init and a free hook and a drawer for one screen (0) or the two halves (1, 2) in
 * two-player mode; the battle timer, the tactics gauges, the officer markers lists (0x007BF6C0,
 * 0x007BF6F0, 0x007BF720) and the overlay textures. Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_BATTLE_HUD_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0018BB20   /* the original callers here see it this way */
/* The original callers set the float up last (the callee's real order). */
#define SW2E_OWN_PROTO_func_001AE550
int func_001AE550(void *w, short *pos, unsigned char *alpha, int z, float speed);
#define WIN_ANIM(f, w, p, a, z) func_001AE550(w, p, a, z, f)
#else
#define WIN_ANIM(f, w, p, a, z) func_001AE550(f, w, p, a, z)
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#ifndef SW2E_PC
void func_0018BB20(unsigned int, unsigned int *, int);
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

extern u8 g_00669D60[];
extern int g_007BF680[];
extern short g_007BF69E[];
extern short g_007BF6A0[];
extern signed char g_007BF6A4[];
extern u8 g_007BF6C0[2][0x18];
extern float g_007BF6D4[];               /* the float at +0x14 of g_007BF6C0's records */
extern int g_007BF6F0[9];
extern int g_007BF720[2][4];
extern u8 g_00574DE0[];                  /* the units (0x630 bytes each) */
extern u8 g_007BF6D0[];                  /* +0x10 of g_007BF6C0's records */
#ifdef SW2E_PC
extern ps2ptr g_0045D838_a;   /* (small data) the overlay textures */
#define g_0045D838 ((u8 *)PS2_PTR(g_0045D838_a))
#define g_0045D838_SET(v) (g_0045D838_a = PS2_ADDR(v))
#else
extern u8 *g_0045D838;
#define g_0045D838_a (*(ps2ptr *)&g_0045D838)
#define g_0045D838_SET(v) (g_0045D838 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D83C_a;   /* (small data) the overlay textures */
#define g_0045D83C ((u8 *)PS2_PTR(g_0045D83C_a))
#define g_0045D83C_SET(v) (g_0045D83C_a = PS2_ADDR(v))
#else
extern u8 *g_0045D83C;
#define g_0045D83C_a (*(ps2ptr *)&g_0045D83C)
#define g_0045D83C_SET(v) (g_0045D83C = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D840_a;   /* (small data) the overlay textures */
#define g_0045D840 ((u8 *)PS2_PTR(g_0045D840_a))
#define g_0045D840_SET(v) (g_0045D840_a = PS2_ADDR(v))
#else
extern u8 *g_0045D840;
#define g_0045D840_a (*(ps2ptr *)&g_0045D840)
#define g_0045D840_SET(v) (g_0045D840 = (v))
#endif
extern char g_0045C5A0[];                /* the allocations' source name */

void func_003DEB40(int k);
void func_003DED10(int k);
void func_003E3270(int x, int y, int a, int b, int c, u32 t);
void func_003E3E80(int x, int y, int a, int b, int v);
void func_003B5CC0(int a, int x, int y, int b, int c, int d);
void func_003DF2F0(int k);
int func_003E2200(int k);
int func_003E2330(int o);
int func_003E2E00(int v);

/* 0x003DEB30, 0x8 bytes, matching. */
void func_003DEB30(void)
{
}

/* 0x003DEC40, 0x1C bytes, matching. */
void func_003DEC40(void)
{
    func_003DEB40(0);
}

/* 0x003DEC60, 0x1C bytes, matching. */
void func_003DEC60(void)
{
    func_003DEB40(1);
}

/* 0x003DEC80, 0x1C bytes, matching. */
void func_003DEC80(void)
{
    func_003DEB40(2);
}

/* 0x003DECA0, 0x44 bytes, matching. One screen, or the two halves. */
void func_003DECA0(void)
{
    if (func_0035DAE0() != 0) {
        func_003DEC60();
        func_003DEC80();
    } else {
        func_003DEC40();
    }
}

/* 0x003DECF0, 0x8 bytes, matching. */
void func_003DECF0(void)
{
}

/* 0x003DED00, 0x8 bytes, matching. */
void func_003DED00(void)
{
}

/* 0x003DEE10, 0x1C bytes, matching. */
void func_003DEE10(void)
{
    func_003DED10(0);
}

/* 0x003DEE30, 0x1C bytes, matching. */
void func_003DEE30(void)
{
    func_003DED10(1);
}

/* 0x003DEE50, 0x1C bytes, matching. */
void func_003DEE50(void)
{
    func_003DED10(2);
}

/* 0x003DEE70, 0x44 bytes, matching. One screen, or the two halves. */
void func_003DEE70(void)
{
    if (func_0035DAE0() != 0) {
        func_003DEE30();
        func_003DEE50();
    } else {
        func_003DEE10();
    }
}

/* 0x003DEEC0, 0x8 bytes, matching. */
void func_003DEEC0(void)
{
}

/* 0x003DEED0, 0x8 bytes, matching. */
void func_003DEED0(void)
{
}

/* 0x003DEEE0, 0x44 bytes, matching. The battle timer (the time left). */
void func_003DEEE0(int x, int y)
{
    int t = *(int *)(g_00669D60 + 0x240) - *(int *)(g_00669D60 + 0x23C);

    if (t < 0)
        t = 0;
    func_003E3270(x, y, 0, 0x80, 2, t);
}

/* 0x003DEF30, 0x20 bytes, matching. */
void func_003DEF30(void)
{
    func_003DEEE0(0x168, 0x28);
}

/* 0x003DEF50, 0x20 bytes, matching. */
void func_003DEF50(void)
{
    func_003DEEE0(0x168, 0x28);
}

/* 0x003DEF70, 0x20 bytes, matching. */
void func_003DEF70(void)
{
    func_003DEEE0(0x168, 0xE8);
}

/* 0x003DEF90, 0x20 bytes, matching. */
void func_003DEF90(void)
{
    func_003DEEE0(0x188, 0x18);
}

/* 0x003DEFB0, 0x64 bytes, matching. */
void func_003DEFB0(void)
{
    if (func_0036D310() != 0) {
        func_003DEF90();
    } else {
        if (func_0035DAE0() != 0) {
            func_003DEF50();
            func_003DEF70();
        } else {
            func_003DEF30();
        }
    }
}

/* 0x003DF020, 0x8 bytes, matching. */
void func_003DF020(void)
{
}

/* 0x003DF030, 0x8 bytes, matching. */
void func_003DF030(void)
{
}

/* 0x003DF040, 0x24 bytes, matching. */
void func_003DF040(int x, int y, int v)
{
    func_003E3E80(x, y, 0, 2, v);
}

/* 0x003DF070, 0x44 bytes, matching. */
void func_003DF070(void)
{
    func_003DF040(0x141, 0x10, func_003F7750(0));
    func_003DF040(0x1DD, 0x10, func_003F7750(1));
}

/* 0x003DF0C0, 0x44 bytes, matching. */
void func_003DF0C0(void)
{
    func_003DF040(0x141, 0x10, func_003F7750(0));
    func_003DF040(0x1DD, 0x10, func_003F7750(1));
}

/* 0x003DF110, 0x44 bytes, matching. */
void func_003DF110(void)
{
    func_003DF040(0x141, 0xD0, func_003F7750(0));
    func_003DF040(0x1DD, 0xD0, func_003F7750(1));
}

/* 0x003DF160, 0x44 bytes, matching. One screen, or the two halves. */
void func_003DF160(void)
{
    if (func_0035DAE0() != 0) {
        func_003DF0C0();
        func_003DF110();
    } else {
        func_003DF070();
    }
}

/* 0x003DF1B0, 0x8 bytes, matching. */
void func_003DF1B0(void)
{
}

/* 0x003DF1C0, 0x8 bytes, matching. */
void func_003DF1C0(void)
{
}

/* 0x003DF1D0, 0x50 bytes, matching. */
void func_003DF1D0(int x, int y)
{
    func_003B5CC0(func_003F6E60(0), x, y, 0, 0x80, 2);
}

/* 0x003DF220, 0x20 bytes, matching. */
void func_003DF220(void)
{
    func_003DF1D0(0x105, 0x12);
}

/* 0x003DF240, 0x20 bytes, matching. */
void func_003DF240(void)
{
    func_003DF1D0(0x105, 0x12);
}

/* 0x003DF260, 0x20 bytes, matching. */
void func_003DF260(void)
{
    func_003DF1D0(0x105, 0xD2);
}

/* 0x003DF280, 0x44 bytes, matching. One screen, or the two halves. */
void func_003DF280(void)
{
    if (func_0035DAE0() != 0) {
        func_003DF240();
        func_003DF260();
    } else {
        func_003DF220();
    }
}

/* 0x003DF2D0, 0x8 bytes, matching. */
void func_003DF2D0(void)
{
}

/* 0x003DF2E0, 0x8 bytes, matching. */
void func_003DF2E0(void)
{
}

/* 0x003DF380, 0x1C bytes, matching. */
void func_003DF380(void)
{
    func_003DF2F0(0);
}

/* 0x003DF3A0, 0x1C bytes, matching. */
void func_003DF3A0(void)
{
    func_003DF2F0(1);
}

/* 0x003DF3C0, 0x1C bytes, matching. */
void func_003DF3C0(void)
{
    func_003DF2F0(2);
}

/* 0x003DF3E0, 0x44 bytes, matching. One screen, or the two halves. */
void func_003DF3E0(void)
{
    if (func_0035DAE0() != 0) {
        func_003DF3A0();
        func_003DF3C0();
    } else {
        func_003DF380();
    }
}

/* 0x003DF430, 0x54 bytes, matching. Inits the pieces. */
void func_003DF430(void)
{
    func_003DE700();
    func_003DE8A0();
    func_003DEB20();
    func_003DECF0();
    func_003DEEC0();
    func_003DF020();
    func_003DF1B0();
    func_003DF2D0();
}

/* 0x003DF490, 0x54 bytes, matching. Frees them. */
void func_003DF490(void)
{
    func_003DE710();
    func_003DE8B0();
    func_003DEB30();
    func_003DED00();
    func_003DEED0();
    func_003DF030();
    func_003DF1C0();
    func_003DF2E0();
}

/* 0x003DF4F0, 0x64 bytes, matching. Draws them. */
void func_003DF4F0(void)
{
    if (func_0036D300() == 0) {
        func_003DE850();
        func_003DEAD0();
        func_003DECA0();
        func_003DEE70();
        func_003DF160();
        func_003DF280();
        func_003DEFB0();
    }
    func_003DF3E0();
}

/* 0x003DF560, 0x1C bytes, matching. */
void func_003DF560(void)
{
    func_003DEFB0();
}

/* 0x003DF580, 0x3C bytes, matching. */
void func_003DF580(void)
{
    if (func_0036D310() != 0)
        func_003DF560();
    else
        func_003DF4F0();
}

/* 0x003E1260, 0x34 bytes, matching. */
void func_003E1260(void)
{
    func_003A80A0(0);
    if ((*g_007BF680) == 0)
        func_003A7D90();
}

/* 0x003E1790, 0x1C bytes, matching. */
int func_003E1790(void)
{
    return g_007BF6A4[g_007BF69E[0]];
}

/* 0x003E17B0, 0xC bytes, matching. */
short func_003E17B0(void)
{
    return g_007BF6A0[0];
}

/* 0x003E17C0, 0x34 bytes, matching. */
void func_003E17C0(void)
{
    func_00118850((unsigned char *)(g_007BF720), 0x20);
    func_00118850((unsigned char *)(g_007BF6F0), 0x24);
}

/* 0x003E1800, 0x78 bytes, matching. Whether battle officer `o` is a first-side commander in play. */
int func_003E1800(u8 *o)
{
    u32 f;
    u8 *u;

    if (o == 0)
        return 0;
    f = *(u32 *)(o + 0xB8);
    if ((f & 1) == 0)
        return 0;
    if ((f & 2) != 0)
        return 0;
    if ((f & 0x200) == 0)
        return 0;
    u = PS2_LOADP(u8 *, (o + 0x10));
    if (u == 0)
        return 0;
    return u[0x79] == 0;
}

#pragma push
#pragma opt_strength_reduction off
/* 0x003E1880, 0x64 bytes. Puts battle officer `o` (when 0x003E1800 shows it) in the first free
 * one of the nine shown-officer slots (PS2 addresses). */
void func_003E1880(u8 *o)
{
    u32 k;

    if (func_003E1800(o) == 0)
        return;
    for (k = 0; k < 9; k++) {
        if (g_007BF6F0[k] == 0) {
            g_007BF6F0[k] = PS2_ADDR(o);
            return;
        }
    }
}
#pragma pop

/* 0x003E18F0, 0x38 bytes, matching. */
void func_003E18F0(int p)
{
    u32 k;

    for (k = 0; k < 9; k++) {
        int x = g_007BF6F0[k];

        if (x == p)
            g_007BF6F0[k] = 0;
    }
}

/* 0x003E1F60, 0x20 bytes, matching. */
int func_003E1F60(int a, int b)
{
    return g_007BF720[a][b];
}

/* 0x003E1F80, 0x78 bytes, matching. */
int func_003E1F80(int v)
{
    int a;
    u32 b;

    for (a = 0; a < 2; a++) {
        for (b = 0; b < 3; b++) {
            int r = func_003E1F60(a, b);

            if (r == v)
                return 1;
        }
    }
    return 0;
}

/* 0x003E2000, 0x18 bytes, matching. */
int func_003E2000(int a)
{
    return g_007BF720[a][3];
}

/* 0x003E2390, 0x28 bytes, matching. */
int func_003E2390(u8 *p)
{
    if (p == 0)
        return 0x169;
    return func_003E2200(*(int *)(p + 0x118));
}

/* 0x003E23C0, 0x20 bytes, matching. */
int func_003E23C0(int o)
{
    return func_003E2330(o) + 0x6C0;
}

/* 0x003E2770, 0x24 bytes, matching. */
void func_003E2770(void)
{
    func_00118850((unsigned char *)(g_007BF6C0), 0x30);
}

/* 0x003E2D90, 0x28 bytes, matching. */
int func_003E2D90(int a, int b)
{
    return ((int *)g_007BF6C0[a])[b];
}

/* 0x003E2D30, 0x58 bytes, matching. */
void func_003E2D30(int k)
{
    if (func_003E2D90(k, 0) != 0) {
        func_003E2C60(k);
        func_00118850(g_007BF6C0[k], 0x10);
    }
}

/* 0x003E2DC0, 0x40 bytes, matching. */
int func_003E2DC0(int v)
{
    int ok = func_003E2E00(v) >= 0;

    if (ok)
        ok = func_003E2E00(v) < 2;
    return ok;
}

/* 0x003E2E80, 0x64 bytes, matching. */
int func_003E2E80(int a)
{
    u32 b;
    int n = 0;

    for (b = 0; b < 4; b++) {
        if (func_003E2D90(a, b) != 0)
            n++;
    }
    return n;
}

/* 0x003E2EF0, 0x20 bytes, matching. */
u32 func_003E2EF0(int a)
{
    return g_007BF6C0[a][0x10];
}

/* 0x003E2F10, 0x5C bytes, matching. */
float func_003E2F10(int v)
{
    int s = func_003E2E00(v);

    if (s < 0 || s >= 2)
        return 1.0f;
    return g_007BF6D4[s * 6];
}

/* 0x003E30D0, 0x24 bytes, matching. */
void func_003E30D0(void)
{
    func_003E17C0();
    func_003E2770();
}

/* 0x003E3100, 0x48 bytes, matching. */
void func_003E3100(void)
{
    g_0045D838_SET(func_001026D0(1, 0x8E, 0, 1, 0, 0, g_0045C5A0, 0x59));
    func_00102960(1);
}

/* 0x003E3150, 0x2C bytes, matching. */
void func_003E3150(void)
{
    if (g_0045D838 != 0) {
        func_00102EC0(g_0045D838);
        g_0045D838_SET(0);
    }
}

/* 0x003E3220, 0x44 bytes, matching. */
void func_003E3220(int x, int y, int a, int b, int c, int k)
{
    func_001ABE40(g_0045D838, k + 6, x, y, a, 0x78, 0x18, b, c, 0);
}

/* 0x003E3D70, 0x38 bytes, matching. */
void func_003E3D70(void)
{
    func_00375C20(0, PS2_ADDR(g_0045D838), 0x23, 0, -1);
    func_00376490(PS2_ADDR(g_0045D838), 0x68);
}

/* 0x003E3DB0, 0x40 bytes, matching. */
void func_003E3DB0(int x, int y, int a, int p3)
{
    func_001ABE40(g_0045D838, 0x24, x, y, a, 0x40, 0x28, 0x80, p3, 0);
}

/* 0x003E3DF0, 0x40 bytes, matching. */
void func_003E3DF0(int x, int y, int a, int p3)
{
    func_001ABE40(g_0045D838, 0x25, x, y, a, 0x40, 0x28, 0x80, p3, 0);
}

/* 0x003E4140, 0x58 bytes, matching. */
void func_003E4140(int x, int y, int a, int p3)
{
    func_001ABEA0(g_0045D838, 0x34, x, y, a, 0x50, 0x10, 0, 0, 0x50, 0x10, 0x80, p3, 0);
}

/* 0x003E4220, 0x58 bytes, matching. */
void func_003E4220(int x, int y, int a, int p3)
{
    func_001ABEA0(g_0045D838, 0x3A, x, y, a, 0x60, 0x10, 0, 0, 0x60, 0x10, 0x80, p3, 0);
}

/* 0x003E4280, 0x48 bytes, matching. */
void func_003E4280(void)
{
    g_0045D83C_SET(func_001026D0(1, 0x8F, 0, 1, 0, 0, g_0045C5A0, 0x36C));
    func_00102960(1);
}

/* 0x003E42D0, 0x2C bytes, matching. */
void func_003E42D0(void)
{
    if (g_0045D83C != 0) {
        func_00102EC0(g_0045D83C);
        g_0045D83C_SET(0);
    }
}

/* 0x003E4480, 0x48 bytes, matching. */
void func_003E4480(void)
{
    g_0045D840_SET(func_001026D0(1, 0x90, 0, 1, 0, 0, g_0045C5A0, 0x3D8));
    func_00102960(1);
}

/* 0x003E44D0, 0x2C bytes, matching. */
void func_003E44D0(void)
{
    if (g_0045D840 != 0) {
        func_00102EC0(g_0045D840);
        g_0045D840_SET(0);
    }
}

/* More overlay pieces, the battle's difficulty values and set-up (parts of 0x003E0A50-
 * 0x003E6DEC). */

#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
extern u8 g_006A3A30[][0xC0];
extern int g_0041D028[3], g_0041D038[3], g_0041D048[3], g_0041D350[4], g_0041D4E0[0x30];
extern int g_0041D5A0[5], g_0041D5C0[5], g_0041D5E0[5], g_0041D600[5];
extern u8 g_007BF780[];
extern u8 g_007BF74D[], g_007BF76D[];
extern float g_007BF748[], g_007BF768[];   /* not small data in the original */
extern char g_0045C610[], g_0045C628[];
#ifdef SW2E_PC
extern ps2ptr g_0045D844_a;                  /* (small data) */
#define g_0045D844 ((int *)PS2_PTR(g_0045D844_a))
#define g_0045D844_SET(v) (g_0045D844_a = PS2_ADDR(v))
#else
extern int *g_0045D844;
#define g_0045D844_a (*(ps2ptr *)&g_0045D844)
#define g_0045D844_SET(v) (g_0045D844 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BBF18_a;
#define g_005BBF18 ((u8 *)PS2_PTR(g_005BBF18_a))
#define g_005BBF18_SET(v) (g_005BBF18_a = PS2_ADDR(v))
#else
extern u8 *g_005BBF18[];
#define g_005BBF18 (g_005BBF18[0])
#define g_005BBF18_a (*(ps2ptr *)&g_005BBF18)
#define g_005BBF18_SET(v) (g_005BBF18 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BBF1C_a;
#define g_005BBF1C ((u8 *)PS2_PTR(g_005BBF1C_a))
#define g_005BBF1C_SET(v) (g_005BBF1C_a = PS2_ADDR(v))
#else
#define g_005BBF1C (((u8 **)&g_005BBF18)[1])   /* the second of a pair */
#define g_005BBF1C_a (*(ps2ptr *)&g_005BBF1C)
#define g_005BBF1C_SET(v) (g_005BBF1C = (v))
#endif

int func_003E2200(int k);
u32 func_003E2EF0(int a);
int func_003E5830(void);
int func_003E6940(void);

/* 0x003E0A50, 0x8C bytes, matching. Marks force func_003E1790's provinces on the map. */
void func_003E0A50(void)
{
    int f = func_003E1790(), p;

    for (p = 0; p < func_0030AB90(); p++) {
        if (f == func_0030AFF0(p))
            func_003A80F0(p, 1);
        else
            func_003A80F0(p, 0);
    }
}

/* 0x003E2330, 0x5C bytes, matching. */
int func_003E2330(int o)
{
    if (o < 0 || o >= 0x19F)
        return 0x169;
    return func_003E2200(((u8 (*)[0x2C])g_005BA6A0)[func_002F27D0(o)][6]);
}

/* 0x003E27A0, 0xC8 bytes, matching. */
void func_003E27A0(int a, int k)
{
    u32 j;

    if (k < 0 || k >= 3)
        return;
    for (j = 0; j < 4; j++) {
        int m = func_003E2D90(a, j);

        if (m != 0) {
            switch (k) {
            case 0:
                func_0024D380(8, m);
                break;
            case 1:
                func_0024D380(9, m);
                break;
            case 2:
                func_0024D380(0xC, m);
                break;
            }
        }
    }
}

/* 0x003E2E00, 0x78 bytes, matching. The marker list holding `v` (2: none). */
int func_003E2E00(int v)
{
    int a;
    u32 b;

    for (a = 0; a < 2; a++) {
        for (b = 0; b < 4; b++) {
            int r = func_003E2D90(a, b);

            if (r == v)
                return a;
        }
    }
    return 2;
}

/* Three ints copied as one block. */
typedef struct {
    int v[3];
} Ints3;

/* 0x003E2F70, 0x6C bytes, matching. */
int func_003E2F70(int v)
{
    Ints3 t = *(Ints3 *)g_0041D038;
    int s = func_003E2E00(v);

    if (s < 0 || s >= 2)
        return 0;
    return t.v[func_003E2EF0(s)];
}

/* 0x003E2FE0, 0x6C bytes, matching. */
int func_003E2FE0(int v)
{
    Ints3 t = *(Ints3 *)g_0041D048;
    int s = func_003E2E00(v);

    if (s < 0 || s >= 2)
        return 0;
    return t.v[func_003E2EF0(s)];
}

extern u8 g_00693970[];                  /* the game state */

/* 0x003E3050, 0x80 bytes, matching. Drops battle officer `o` from the marker lists. */
void func_003E3050(u8 *o)
{
    int a;
    u32 b;

    for (a = 0; a < 2; a++) {
        for (b = 0; b < 4; b++) {
            ps2ptr *e = (ps2ptr *)g_007BF6C0[a] + b;   /* PS2 addresses */

            if (*e != 0 && g_00693970 + *(short *)((u8 *)PS2_PTR(*e) + 0x178) * 0xC0 + 0x100C0 == o)
                *e = 0;
        }
    }
}

/* 0x003E3180, 0x50 bytes, matching. */
void func_003E3180(int x, int y, int a, int b, int c, int sel)
{
    func_001ABE40(g_0045D838, sel == 0 ? 4 : 5, x, y, a, 0x10, 0x10, b, c, 0);
}

/* 0x003E31D0, 0x50 bytes, matching. */
void func_003E31D0(int x, int y, int a, int b, int c, int sel)
{
    func_001ABE40(g_0045D838, sel == 0 ? 2 : 3, x, y, a, 0x10, 0xC, b, c, 0);
}

/* 0x003E3CE0, 0x8C bytes, matching. */
void func_003E3CE0(int x, int y, int a, int b, int s, int sel)
{
    if (s < 0 || s >= 2)
        return;
    func_001ABEA0(g_0045D838, sel != 0 ? 0x22 : 0x21, x, y, a, 0x58, 0x20, 0, s * 0x20, 0x58, 0x20, 0x80, b, 0);
}

/* 0x003E3E30, 0x50 bytes, matching. */
void func_003E3E30(int x, int y, int a, int b, int sel)
{
    func_001ABE40(g_0045D838, !sel ? 0x26 : 0x30, x, y, a, 0x10, 0xC, 0x80, b, 0);
}

/* 0x003E3E80, 0x50 bytes, matching. */
void func_003E3E80(int x, int y, int a, int b, int sel)
{
    func_001ABE40(g_0045D838, !sel ? 0x31 : 0x32, x, y, a, 0x18, 0x10, 0x80, b, 0);
}

/* 0x003E4500, 0x40 bytes, matching. */
void func_003E4500(int x, int y, int a, int p3)
{
    func_001ABE40(g_0045D840, 0xC, x, y, a, 0x60, 0x28, 0x80, p3, 0);
}

typedef struct { int v[4]; } I4_003E4610;

/* 0x003E4610, 0x94 bytes, matching. */
void func_003E4610(int x, int y, int a, int b, int k)
{
    I4_003E4610 t = *(I4_003E4610 *)g_0041D350;

    if (k < 0 || !(k < 4))
        return;
    func_001ABE40(g_0045D840, t.v[k], x, y, a, 0x80, 0x18, 0x80, b, 0);
}

/* 0x003E46B0, 0x38 bytes, matching. */
/* One byte seen as 8 signed single-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} SBits8;

int func_003E46B0(void)
{
    return ((SBits8 *)g_007BF76D)->f0 != 0 && ((SBits8 *)g_007BF74D)->f0 != 0;
}

/* 0x003E46F0, 0xC bytes, matching. The gallery picture viewer. */
u8 *func_003E46F0(void)
{
    return g_007BF780;
}

/* 0x003E4700, 0x40 bytes, matching. */
void func_003E4700(void)
{
    u8 *p = func_003E46F0();

    *(int *)p = 0;
    *(short *)(p + 8) = 0xE;
    *(short *)(p + 0xA) = 3;
    *(short *)(p + 0xC) = 0;
    *(short *)(p + 0xE) = 0;
    *(int *)(p + 0x10) = 5;
}

/* 0x003E4740, 0x38 bytes, matching. */
void func_003E4740(u8 *p)
{
    if (PS2_LOADP(u8 *, (p + 4)) != 0) {
        func_00102EC0(PS2_LOADP(u8 *, (p + 4)));
        PS2_STOREP(u8 *, (p + 4), 0);
    }
}

/* 0x003E4780, 0x4C bytes, matching. Whether picture `k` is unlocked. */
int func_003E4780(int k)
{
    if (k < 0xE)
        return func_003A1510(k);
    if (k == 0xF)
        return func_003A1510(0xF);
    return 1;
}

/* 0x003E47D0, 0xC8 bytes, matching. Draws picture `k` (`big`: full size; a lock when not unlocked). */
void func_003E47D0(int k, int x, int y, int big)
{
    u8 *p = func_003E46F0();
    int w = 0x20, h = 0x18, t = k + 0x12;

    if (big != 0) {
        w = 0xC0;
        h = 0x90;
    }
    if (func_003E4780(k) == 0)
        t = 0x24;
    func_001ABE40(PS2_LOADP(u8 *, (p + 4)), t, x, y, 0, w, h, 0x80, 2, 0);
}

/* 0x003E4CD0, 0xAC bytes, matching. */
void func_003E4CD0(void)
{
    u8 *p = func_003E46F0();

    func_00118850(p, 0x14);
    PS2_STOREP(u8 *, (p + 4), func_001026D0(1, 0x87, 0, 1, 0, 0, g_0045C610, 0x118));
    func_003E4700();
    ((SBits8 *)g_007BF76D)->f0 = 0;
    g_007BF768[0] = 1.0f;
    ((SBits8 *)g_007BF74D)->f0 = 0;
    g_007BF748[0] = 1.0f;
}

/* 0x003E4D80, 0x20 bytes, matching. */
void func_003E4D80(void)
{
    func_003E4740(g_007BF780);
}

void func_003E68A0(void);

/* 0x003E55F0, 0x1C bytes, matching. */
void func_003E55F0(void)
{
    func_003E68A0();
}

/* 0x003E57D0, 0x60 bytes, matching. */
void func_003E57D0(void)
{
    switch (func_003623B0()) {
    case 1:
    case 0xC:
    case 0x10:
    case 0x1B:
        func_0027F160(7, 3);
        break;
    }
}

/* 0x30 ints copied as one block. */
typedef struct {
    int v[0x30];
} Ints48;

/* 0x003E58C0, 0x6C bytes, matching. The stage's music (other modes). */
int func_003E58C0(void)
{
    Ints48 t;
    u32 v;

    t = *(Ints48 *)g_0041D4E0;
    v = func_003623B0();
    if (v < 0x30)
        return t.v[v];
    return 0x4AF;
}

/* 0x003E5930, 0x3C bytes, matching. The stage's music. */
int func_003E5930(void)
{
    if (func_0036D310() != 0)
        return func_003E58C0();
    return func_003E5830();
}

/* 0x003E5D80, 0x60 bytes, matching. Loads the battle message file. */
void func_003E5D80(void)
{
    int *f = (int *)func_001026D0(1, 0x4AC, 0, 1, 0, 0, g_0045C628, 0x15C);

#ifdef SW2E_PC
    g_0045D844_SET(f);
    g_005BBF18_SET((u8 *)f + f[0]);
    g_005BBF1C_SET((u8 *)f + f[1]);
#else
    u8 **t = (void *)&g_005BBF18;

    t[0] = (u8 *)f + f[0];
    t[1] = (u8 *)f + f[1];
    g_0045D844_SET(f);
#endif
}

/* 0x003E5DE0, 0x20 bytes, matching. */
void func_003E5DE0(void)
{
    func_00102EC0((u8 *)g_0045D844);
    g_0045D844_SET(0);
}

extern u8 g_00693970[];                  /* the game state (units first, 0x88 bytes) */

#define UNIT_ID(p) ((u32)(((u8 *)(p) - g_00693970) / 0x88))
#define LEADER_ID(s) UNIT_ID(PS2_LOADP(u8 *, func_0033F110(s)))

/* 0x003E5ED0, 0x4DC bytes, matching. Fills the battle's opening officer list by the kind of battle
 * (0x00362570; 2 or 4 for a defence by 0x0035F0C0): the enemy base's commander and/or the
 * second side's leader, text kinds 0-0xF. */
#pragma push
#pragma opt_unroll_loops on
void func_003E5ED0(void)
{
    u32 ids[6];
    u32 kind, text, n;
    int k;

#ifdef SW2E_PC
    text = 0;                            /* (the original leaves it unset for other kinds) */
#endif
    for (k = 0; k < 6; k++)
        ids[k] = 0x1AD;
    kind = func_00362570();
    if (func_0036D2E0() == 0 && func_0035F440() != 0)
        kind = func_0035F0C0() == 0 ? 2 : 4;
    n = 0;
    switch (kind) {
    case 0:
    case 1:
        text = 0;
        ids[n++] = UNIT_ID(func_0034AA10(1, func_0035F200(1)));
        break;
    case 2:
    case 3:
        text = 1;
        ids[n++] = LEADER_ID(1);
        ids[n++] = UNIT_ID(func_0034AA10(1, func_0035F200(1)));
        break;
    case 4:
    case 5:
        text = 2;
        ids[n++] = LEADER_ID(1);
        ids[n++] = UNIT_ID(func_0034AA10(1, func_0035F200(1)));
        break;
    case 6:
        text = 0x3;
        ids[n++] = LEADER_ID(1);
        break;
    case 7:
        text = 0x4;
        ids[n++] = LEADER_ID(1);
        break;
    case 8:
        text = 0x5;
        ids[n++] = LEADER_ID(1);
        break;
    case 9:
        text = 0x6;
        ids[n++] = LEADER_ID(1);
        break;
    case 10:
        text = 0x7;
        ids[n++] = LEADER_ID(1);
        break;
    case 11:
        text = 0x8;
        ids[n++] = LEADER_ID(1);
        break;
    case 12:
        text = 0x9;
        ids[n++] = LEADER_ID(1);
        break;
    case 13:
        text = 0xA;
        ids[n++] = LEADER_ID(1);
        break;
    case 14:
        text = 0xB;
        ids[n++] = LEADER_ID(1);
        break;
    case 15:
        text = 0xC;
        ids[n++] = LEADER_ID(1);
        break;
    case 16:
        text = 0xD;
        break;
    case 17:
        text = 0xE;
        break;
    case 18:
        text = 0xF;
        break;
    }
    func_0018BB20(text, ids, n);
}
#pragma pop

/* 0x003E63B0, 0x4E4 bytes, matching. The same for the first side: its commander at the base of
 * 0x0035F200(0), text kinds 0x10-0x1F. */
#pragma push
#pragma opt_unroll_loops on
void func_003E63B0(void)
{
    u32 ids[6];
    u32 kind, text, n;
    int k;

#ifdef SW2E_PC
    text = 0;                            /* (the original leaves it unset for other kinds) */
#endif
    for (k = 0; k < 6; k++)
        ids[k] = 0x1AD;
    kind = func_00362570();
    if (func_0036D2E0() == 0 && func_0035F440() != 0)
        kind = func_0035F0C0() == 0 ? 2 : 4;
    n = 0;
    switch (kind) {
    case 0:
    case 1:
        text = 0x10;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 2:
    case 3:
        text = 0x11;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 4:
    case 5:
        text = 0x12;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 6:
        text = 0x13;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 7:
        text = 0x14;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 8:
        text = 0x15;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 9:
        text = 0x16;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 10:
        text = 0x17;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 11:
        text = 0x18;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 12:
        text = 0x19;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 13:
        text = 0x1A;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 14:
        text = 0x1B;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 15:
        text = 0x1C;
        ids[n++] = UNIT_ID(func_0034AA10(0, func_0035F200(0)));
        break;
    case 16:
        text = 0x1D;
        break;
    case 17:
        text = 0x1E;
        break;
    case 18:
        text = 0x1F;
        break;
    }
#ifdef SW2E_PC
    func_0018BB20(text, ids, (u8)n);
#else
    func_0018BB20(text, ids, n);
#endif
}
#pragma pop

/* 0x003E68A0, 0x24 bytes, matching. */
void func_003E68A0(void)
{
    func_003E5ED0();
    func_003E63B0();
}

#define SET_I(o) (*(int *)(g_00669D60 + (o)))

/* 0x003E68D0, 0x6C bytes, matching. The battle's enemy level (by difficulty and turn level, 19 at most). */
void func_003E68D0(void)
{
#ifdef SW2E_PC
    int v = (int)(((float)(int)g_00669D60[0x21] * 6.0f + (float)SET_I(0x224) * 2.0f) * 0.6f);

    if (v > 0x13)
        v = 0x13;
    SET_I(0x228) = v;
#else
    extern u8 g_00669D81[];    /* settings +0x21: the difficulty */
    extern int g_00669F84[];   /* settings +0x224: the turn level */
    extern int g_00669F88[];   /* settings +0x228: the enemy level */
    int v = (int)(((float)(int)g_00669D81[0] * 6.0f + (float)g_00669F84[0] * 2.0f) * 0.6f);

    if (v > 0x13)
        v = 0x13;
    g_00669F88[0] = v;
#endif
}

/* Five ints copied as one block. */
typedef struct {
    int v[5];
} Ints5;

/* 0x003E6BB0, 0x5C bytes, matching. */
int func_003E6BB0(void)
{
    Ints5 t = *(Ints5 *)g_0041D5A0;

    return t.v[g_00669D60[0x21]];
}

/* 0x003E6C10, 0x44 bytes, matching. */
void func_003E6C10(void)
{
    int v;

    if (func_0036D2E0() != 0)
        v = func_003E6940();
    else
        v = func_003E6BB0();
    SET_I(0x224) = v;
}

/* 0x003E6C60, 0x40 bytes, matching. */
void func_003E6C60(void)
{
    *(float *)(g_00669D60 + 0x22C) = (float)(SET_I(0x228) + 0x1A) * (float)(SET_I(0x228) + 0x1A) / 1000.0f;
}

/* 0x003E6CA0, 0x2C bytes, matching. */
void func_003E6CA0(void)
{
    float f = func_00183840();

    *(float *)(g_00669D60 + 0x230) = f;
    *(float *)(g_00669D60 + 0x234) = f;
}

/* 0x003E6CD0, 0x5C bytes, matching. */
int func_003E6CD0(void)
{
    Ints5 t = *(Ints5 *)g_0041D5C0;

    return t.v[g_00669D60[0x21]];
}

/* 0x003E6D30, 0x5C bytes, matching. */
int func_003E6D30(void)
{
    Ints5 t = *(Ints5 *)g_0041D5E0;

    return t.v[g_00669D60[0x21]];
}

/* 0x003E6D90, 0x5C bytes, matching. */
int func_003E6D90(void)
{
    Ints5 t = *(Ints5 *)g_0041D600;

    return t.v[g_00669D60[0x21]];
}

/* HUD marks placed from position tables (parts of 0x003DE720-0x003DF37C). */

typedef struct { int v[6]; } Pos3;
typedef struct { int v[12]; } Pos6;

extern int g_0041CF40[6], g_0041CFF0[6];
extern Pos6 g_0041CF60;
extern int g_0041CF90[12], g_0041CFC0[12];
extern int g_0045D0E8[2];                /* (small data) */
extern u8 g_006AA5F4[];

void func_003E3520(int x, int y, int a, int b, int c, int d, u32 k, int v);

/* A 0/1 value the original computes with branches (a plain `c ? 1 : 0` becomes sltiu). */
#ifdef SW2E_PC
#define FLAG01(c) ((c) ? 1 : 0)
#else
#define FLAG01(c) ((int)((c) ? (void *)1 : (void *)0))
#endif

/* 0x003DE720, 0xD0 bytes, matching. */
void func_003DE720(int p)
{
    Pos3 t = *(Pos3 *)g_0041CF40;
    u8 *g;
    u32 v;

    g = func_0034ECA0(func_0035DCD0(FLAG01(p == 2)) + 0x40);
    if (g == 0)
        return;
    v = func_0034EDB0(g);
    if (v < 2)
        func_003E3180(t.v[p * 2], t.v[p * 2 + 1], 0, 0x80, 2, v);
}

#ifdef SW2E_PC
#define P2_FLAG(c) ((c) ? 1 : 0)
#else
#define P2_FLAG(c) ((int)((c) ? (void *)1 : (void *)0))
#endif
typedef struct { float v[12]; } F12_003DE8C0;   /* a table copied as one block */
typedef struct { float v[2]; } F2_003DE8C0;

/* 0x003DE8C0, 0x1A8 bytes, matching. Up to five marks for each of the two counts. */
void func_003DE8C0(int p)
{
    F12_003DE8C0 t = *(F12_003DE8C0 *)&g_0041CF60;
    F2_003DE8C0 step = *(F2_003DE8C0 *)g_0045D0E8;
    u8 *g;
    u32 j, n, i;
    int *q, *s;

    g = func_0034ECA0(func_0035DCD0(P2_FLAG(p == 2)) + 0x40);
    if (g == 0)
        return;
    for (j = 0, s = (int *)step.v, q = (int *)t.v + p * 4; j < 2; j++, q += 2, s++) {
        n = func_0034F140(g, j);
        if (n != 0) {
            if (n > 5)
                n = 5;
            for (i = 0; i < n; i++)
                func_003E31D0(q[0] + i * *s, q[1], 0, 0x80, 2, j);
        }
    }
}

/* 0x003DEB40, 0x100 bytes, matching. */
void func_003DEB40(int p)
{
    Pos6 t = *(Pos6 *)g_0041CF90;
    u32 j;
    int *q;

    for (j = 0, q = &t.v[p * 4]; j < 2; j++, q += 2)
        func_003E3520(q[0], q[1], 0, 0x3C, 4, 2, j, func_0035F2D0(j));
}

/* 0x003DED10, 0xF8 bytes, matching. */
void func_003DED10(int p)
{
    Pos6 t = *(Pos6 *)g_0041CFC0;
    u32 j;
    int *q;

    for (j = 0, q = &t.v[p * 4]; j < 2; j++, q += 2)
        func_003B4F50(j, func_0035F340(j), q[0], q[1], 0, 2);
}

/* 0x003DF2F0, 0x8C bytes, matching. */
void func_003DF2F0(int p)
{
    Pos3 t = *(Pos3 *)g_0041CFF0;

    if ((u32)g_006AA5F4[0] < 4)
        func_003E3220(t.v[p * 2], t.v[p * 2 + 1], 0, 0x80, 2, g_006AA5F4[0]);
}

/* Combination attacks: the units near each player (0x007BF720) and the linked groups of up to
 * four (0x007BF6C0, 0x18 bytes per player: units, count - 2, bonus), parts of 0x003E1DD0-
 * 0x003E2DEC. */

extern int g_00425F30[0x1A];
extern u8 g_00425FA0[0x1A], g_00425FC0[0x1A], g_00425FE0[0x1A];
extern float g_0041D018[3];

u32 func_003E1930(float r, u8 *u, u32 *out);
void func_003E27A0(int a, int k);

#define UNIT_OFF(u) g_006A3A30[*(short *)((u) + 0x178)]
#define LINKABLE(u) (!(*(u32 *)(PS2_LOADP(u8 *, ((u) + 0x210)) + 0x18) & 0x8000000))
#define COMBO_FLAG(u) ((*(u32 *)(PS2_LOADP(u8 *, ((u) + 0x210)) + 0x18) & 0x400000) != 0)

#pragma push
#pragma opt_unroll_loops on
/* 0x003E1DD0, 0x18C bytes, matching. Finds the units near each player (up to three, within 300). */
void func_003E1DD0(void)
{
    int p;
    u8 *s = g_00669D60, *u = g_00574DE0, *g = (u8 *)g_007BF720;

    for (p = 0; p < 2; p++, s += 0x48, u += 0x630, g += 0x10) {
        if (*(int *)(s + 0xA0) != 0) {
            u32 t[3], n, j;

            func_00118850((unsigned char *)(t), 0xC);
            n = func_003E1930(300.0f, u, t);
            for (j = 0; j < n; j++)
                ((int *)g)[j] = t[j];
            for (; j < 3; j++)
                ((int *)g)[j] = 0;
            ((int *)g)[3] = n;
        }
    }
}
#pragma pop

/* 0x003E2020, 0x110 bytes, matching. Whether units `u` and `w` can link. */
int func_003E2020(u8 *u, u8 *w)
{
    return w != 0 && *(int *)(u + 0x11C) != 0 && *(int *)(w + 0x11C) != 0 && func_00271300(u) != 0
        && !((SBits8 *)(u + 0x19C))->f1 && !((SBits8 *)(w + 0x19C))->f1 && LINKABLE(u) && LINKABLE(w)
        && COMBO_FLAG(u) && COMBO_FLAG(w);
}

/* 0x003E2130, 0xC8 bytes, matching. */
int func_003E2130(u8 *u, u8 *w)
{
    u8 **g;
    u8 *pw;

    if (func_003E2020(u, w) == 0)
        return 0;
    pw = g_00693970 + *(short *)((w) + 0x178) * 0xC0 + 0x100C0;
    func_003B0340(g_00693970 + *(short *)((u) + 0x178) * 0xC0 + 0x100C0);
    g = (u8 **)PS2_PTR(func_003B0340(pw));
    if ((*(u32 *)(PS2_LOADP(u8 *, g) + 0x80) & 0x30) == 0 && func_0033BA60(g) == 0)
        return 0;
    return 1;
}

/* 0x003E2200, 0x12C bytes, matching. Unit kind `k`'s portrait. */
int func_003E2200(int k)
{
    int v;

    if (k >= 0 && k < 0x1A) {
        v = g_00425F30[k];
    } else {
        switch (k) {
        case 0x1A:
            v = 0x183;
            break;
        case 0x1B:
            v = 0x184;
            break;
        case 0x33:
        case 0x1C:
        case 0x1F:
            v = 0x185;
            break;
        case 0x34:
        case 0x1D:
        case 0x20:
            v = 0x186;
            break;
        case 0x35:
        case 0x1E:
        case 0x21:
        case 0x30:
            v = 0x187;
            break;
        case 0x36:
            v = 0x188;
            break;
        case 0x37:
            v = 0x189;
            break;
        case 0x38:
            v = 0x18A;
            break;
        default:
            v = 0x169;
            break;
        }
    }
    return v;
}

/* 0x003E23E0, 0x12C bytes, matching. */
u32 func_003E23E0(u8 *u)
{
    int k = *(int *)(u + 0x118);
    int v;

    if (k >= 0 && k < 0x1A) {
        v = g_00425FA0[k];
    } else {
        switch (k) {
        case 0x1A:
            v = 0;
            break;
        case 0x1B:
            v = 1;
            break;
        case 0x33:
        case 0x1C:
        case 0x1F:
            v = 1;
            break;
        case 0x34:
        case 0x1D:
        case 0x20:
            v = 1;
            break;
        case 0x35:
        case 0x1E:
        case 0x21:
        case 0x30:
            v = 1;
            break;
        case 0x36:
            v = 1;
            break;
        case 0x37:
            v = 1;
            break;
        case 0x38:
            v = 1;
            break;
        default:
            v = 0;
            break;
        }
    }
    return v;
}

/* 0x003E2510, 0x12C bytes, matching. */
u32 func_003E2510(u8 *u)
{
    int k = *(int *)(u + 0x118);
    int v;

    if (k >= 0 && k < 0x1A) {
        v = g_00425FC0[k];
    } else {
        switch (k) {
        case 0x1A:
            v = 1;
            break;
        case 0x1B:
            v = 0;
            break;
        case 0x33:
        case 0x1C:
        case 0x1F:
            v = 0;
            break;
        case 0x34:
        case 0x1D:
        case 0x20:
            v = 0;
            break;
        case 0x35:
        case 0x1E:
        case 0x21:
        case 0x30:
            v = 0;
            break;
        case 0x36:
            v = 1;
            break;
        case 0x37:
            v = 1;
            break;
        case 0x38:
            v = 1;
            break;
        default:
            v = 0;
            break;
        }
    }
    return v;
}

/* 0x003E2640, 0x12C bytes, matching. */
u8 func_003E2640(u8 *u)
{
    int k = *(int *)(u + 0x118);
    u8 v;

    if (k >= 0 && k < 0x1A) {
        v = g_00425FE0[k];
    } else {
        switch (k) {
        case 0x1A:
            v = 0;
            break;
        case 0x1B:
            v = 0;
            break;
        case 0x33:
        case 0x1C:
        case 0x1F:
            v = 0;
            break;
        case 0x34:
        case 0x1D:
        case 0x20:
            v = 0;
            break;
        case 0x35:
        case 0x1E:
        case 0x21:
        case 0x30:
            v = 0;
            break;
        case 0x36:
            v = 0;
            break;
        case 0x37:
            v = 0;
            break;
        case 0x38:
            v = 0;
            break;
        default:
            v = 0;
            break;
        }
    }
    return v;
}

typedef struct { float v[3]; } F3_003E2870;   /* a table copied as one block */

/* 0x003E2870, 0x2BC bytes, matching. Player `p`'s combination bonus (0.1 more for each kind of link). */
void func_003E2870(int p)
{
    F3_003E2870 t = *(F3_003E2870 *)g_0041D018;
    u32 n = func_003E2E80(p);
    u32 i, j;
    u8 **g;
    float f;
    u8 **h;
    ps2ptr *list;
    u8 bits;

    if (n < 2)
        return;
    f = t.v[n - 2];
    bits = 0;
    for (i = 0, list = (ps2ptr *)g_007BF6C0[p]; i < 4; i++) {
        if (list[i] != 0) {
            g = (u8 **)PS2_PTR(func_003B0340(g_00693970 + *(short *)((u8 *)PS2_PTR(list[i]) + 0x178) * 0xC0 + 0x100C0));
            if (func_0033B4E0(g) != 0)
                bits |= 8;
            for (j = i + 1; j < 4; j++) {
                if (list[j] != 0) {
                    h = (u8 **)PS2_PTR(func_003B0340(g_00693970 + *(short *)((u8 *)PS2_PTR(list[j]) + 0x178) * 0xC0 + 0x100C0));
                    if (func_0033BBD0(g, h) != 0)
                        bits |= 1;
                    if (func_0033BBF0(g, h) != 0)
                        bits |= 2;
                    if (func_0033BC10(g, h) != 0)
                        bits |= 4;
                    if (func_0033BCF0(g, h) != 0)
                        bits |= 0x10;
                }
            }
        }
    }
    if ((bits & 1) || (bits & 2) || (bits & 0x10)) {
        f += 0.1f;
        func_003E27A0(p, 0);
    }
    if (bits & 4) {
        f += 0.1f;
        func_003E27A0(p, 1);
    }
    if (bits & 8) {
        f += 0.1f;
        func_003E27A0(p, 2);
    }
    *(float *)((u8 *)g_007BF6D4 + p * 0x18) = f;
}

/* 0x003E2B30, 0x12C bytes, matching. Collects player `p`'s linked units. */
void func_003E2B30(int p)
{
    u32 j;
    u32 n;
    ps2ptr *out;
    u8 *u;
    ps2ptr *list;

    n = 0;
    j = 0;
    list = (ps2ptr *)g_007BF6C0[p];   /* PS2 addresses */
    out = list;
    u = g_00574DE0 + p * 0x630;
    for (; j < 4; j++) {
        u8 *e;

        if (j == 0)
            e = u;
        else
            e = (u8 *)PS2_PTR(func_003E1F60(p, j - 1));
        if (e != 0 && ((SBits8 *)(e + 0x19C))->f1) {
            *out++ = PS2_ADDR(e);
            n++;
        }
    }
    if (n < 2) {
        func_00118850((unsigned char *)(list), 0x10);
    } else {
        func_003E2870(p);
        g_007BF6D0[p * 0x18] = n - 2;
    }
    func_003E1DD0();
}

/* HUD numbers and plates, the gallery list (parts of 0x003E3270-0x003E4BD8). */

extern char g_0045C5B0[];
extern int g_0041D2F0[7], g_0041D310[7], g_0041D330[8];
extern short g_007BF760[], g_007BF764[];
#ifdef SW2E_PC
extern ps2ptr g_007BF770_a;
#define g_007BF770 ((u8 *)PS2_PTR(g_007BF770_a))
#define g_007BF770_SET(v) (g_007BF770_a = PS2_ADDR(v))
#else
extern u8 *g_007BF770[];
#define g_007BF770 (g_007BF770[0])
#define g_007BF770_a (*(ps2ptr *)&g_007BF770)
#define g_007BF770_SET(v) (g_007BF770 = (v))
#endif
extern u8 g_0056CCC8[];

int func_001204B0(char *buf, const char *fmt, ...);
void func_002C7310(int x, int y, int a, int w, int h, int b, int c);

/* 0x003E3270, 0x1F8 bytes, matching. Draws time `t` (in 50 Hz frames) as mm:ss:cc. */
void func_003E3270(int x, int y, int a, int b, int c, u32 t)
{
    char buf[16], *s;
    int i;

    func_001204B0(buf, g_0045C5B0, (int)(t / 0x32 / 0x3C), t / 0x32 % 0x3C,
                  t % 0x32 * 100 / 0x32);
    s = buf;
    for (i = 0; i < 8; i++, x += 0xC) {
        if (i == 2) {
            func_001ABEA0(g_0045D838, 1, x, y, a, 0xC, 0xC, 0, 0, 0xc, 0xb, b, c, 0);
        } else if (i == 5) {
            func_001ABEA0(g_0045D838, 1, x, y, a, 0xC, 0xC, 0xC, 0, 0xc, 0xb, b, c, 0);
        } else {
            int d = (u8)*s++ - '0';

            if (d >= 0 && d < 10)
                func_001ABEA0(g_0045D838, 0, x, y, a, 0xC, 0xC, d * 0xC, 0, 0xc, 0xc, b, c, 0);
        }
    }
}

#pragma push
#pragma optimize_for_size on
/* 0x003E3470, 0xA8 bytes, matching. A plain rectangle of colour (r, g, b, alpha). */
void func_003E3470(int x, int y, int a, int w, int h, int r, int g, int b, int alpha, int layer)
{
    u8 c[4];

    {
        u8 *q = c;
        int n = 4;

        if (q != 0) {
            do {
                *q++ = 0;
            } while (--n != 0);
        }
    }
    c[3] = alpha;
    c[0] = r;
    c[1] = g;
    c[2] = b;
    func_001ABB00(g_0045D838, 10, 10, x, y, a, w, h, 0, 0, 8, 0x10, (const u32 *)c, layer, 0);
}
#pragma pop

/* 0x003E3990, 0xB4 bytes. */
void func_003E3990(u8 *o, int x, int y, int p3, int p4)
{
    int v = func_00313CB0(PS2_ADDR(o));
    int row = func_0037E1B0(PS2_ADDR(o));

    if (v < 7)
        return;
    func_001ABEA0(g_0045D838, v + 0x34, x, y, 0, 0x60, 0x18, 0, row * 0x18, 0x60, 0x18, p4, p3, 0);
}

/* 0x003E41A0, 0x7C bytes, matching. */
void func_003E41A0(int x, int y, int a, int b, int k)
{
    if (k < 0 || k >= 3)
        return;
    func_001ABEA0(g_0045D838, 0x39, x, y, a, 0x78, 0x10, 0, k * 0x10, 0x78, 0xf, 0x80, b, 0);
}

typedef struct { int v[7]; } I7_003E4300;

/* 0x003E4300, 0xB8 bytes, matching. */
void func_003E4300(int x, int y, int a, int b, int k)
{
    I7_003E4300 t = *(I7_003E4300 *)g_0041D2F0;

    if (k < 0 || !(k < 7))
        return;
    func_001ABE40(g_0045D83C, t.v[k], x, y, a, 0xA8, 0x20, 0x80, b, 0);
}

typedef struct { int v[7]; } I7_003E43C0;

/* 0x003E43C0, 0xB8 bytes, matching. */
void func_003E43C0(int x, int y, int a, int b, int k)
{
    I7_003E43C0 t = *(I7_003E43C0 *)g_0041D310;

    if (k < 0 || !(k < 4))
        return;
    func_001ABE40(g_0045D83C, t.v[k], x, y, a, 0x80, 0x18, 0x80, b, 0);
}

typedef struct { int v[8]; } I8_003E4540;

/* 0x003E4540, 0xC4 bytes, matching. */
void func_003E4540(int x, int y, int a, int b, int k)
{
    I8_003E4540 t = *(I8_003E4540 *)g_0041D330;

    if (k < 0 || !(k < 8))
        return;
    func_001ABE40(g_0045D840, t.v[k], x, y, a, 0xA8, 0x20, 0x80, b, 0);
}

/* 0x003E48A0, 0x230 bytes, matching. Draws the gallery list (six lines sliding in). */
void func_003E48A0(void)
{
    u8 *p;
    int n;
    int shown;
    int first;
    int x;
    int i;
    int y;

    p = func_003E46F0();
    n = ((short *)(p + 8))[*(int *)p];
    shown = n > 6 ? 6 : n;
    first = *(short *)(p + 0xE);
    if (*(int *)p == 1)
        first = *(short *)(p + 0xE) + 0xE;
    if (n != 0) {
        for (i = 0; i < 6; i++) {
            if (*(short *)(p + 0xE) + i < n) {
                x = g_007BF760[0] - g_007BF764[0] * (i * 2 - (g_007BF770[0x13] - 10)) / 10;
                y = i * 0x24 + 0x6C;

                x = x > 8 ? 8 : x;
                func_002C80A0(x, y, 0, 0x108, 0x24, 0x80, 0);
                if (func_003E4780(first + i) != 0)
                    func_001ABE40(PS2_LOADP(u8 *, (p + 4)), first + i, x + 0x2C, y + 6, 0, 0xD0, 0x18, 0x80, 1, 0);
                func_003E47D0(first + i, x + 8, y + 6, 0);
                if (i == *(short *)(p + 0xC))
                    func_002C8500(x, y, 0, 0x108, 0x24, 0x80, 0);
            }
        }
    }
    if (func_003E46B0() != 0 && n >= 6)
        func_001A3460(0x110, 100, 0, 0x10, 0xE8, 0x80, n, shown, *(short *)(p + 0xE), 1);
}

/* 0x003E4B30, 0xA8 bytes, matching. The gallery's title. */
void func_003E4B30(void)
{
    u8 *p = func_003E46F0();
    char *s = func_003729C0(*(int *)p);
    int x;

    x = g_007BF760[0] - 8;
    g_0056CCC8[0] = 0x80;
    g_0056CCC8[1] = 0x80;
    g_0056CCC8[2] = 0x80;
    g_0056CCC8[3] = 0x80;
    func_002C7310(x + 0x3A, 0x46, 0, 0xA4, 0x18, 0x80, 0);
    func_002C4C50(20.0f, s, x + 0x4E, 0x48, 0x7C, 1, 0, 6);
}

/* The gallery viewer's frame, battle start lists, the stage's script file and the battle time
 * (parts of 0x003E4DA0-0x003E5EC4). */

extern short g_007BF740[];
extern u8 g_007BF74C[], g_007BF76C[];
#ifdef SW2E_PC
extern ps2ptr g_007BF750_a;
#define g_007BF750 ((u8 *)PS2_PTR(g_007BF750_a))
#define g_007BF750_SET(v) (g_007BF750_a = PS2_ADDR(v))
#else
extern u8 *g_007BF750[];
#define g_007BF750 (g_007BF750[0])
#define g_007BF750_a (*(ps2ptr *)&g_007BF750)
#define g_007BF750_SET(v) (g_007BF750 = (v))
#endif
extern int g_0041D360[0x30][2];
#ifdef SW2E_PC
extern ps2ptr g_005BA7CC_a;                  /* the stage's script file */
#define g_005BA7CC ((u32 *)PS2_PTR(g_005BA7CC_a))
#define g_005BA7CC_SET(v) (g_005BA7CC_a = PS2_ADDR(v))
#else
extern u32 *g_005BA7CC[];
#define g_005BA7CC (g_005BA7CC[0])
#define g_005BA7CC_a (*(ps2ptr *)&g_005BA7CC)
#define g_005BA7CC_SET(v) (g_005BA7CC = (v))
#endif
extern u32 g_005BA7D0, g_005BA7D4, g_005BA7D8;
#ifdef SW2E_PC
extern ps2ptr g_005BA7DC_a;
#define g_005BA7DC ((u8 **)PS2_PTR(g_005BA7DC_a))
#define g_005BA7DC_SET(v) (g_005BA7DC_a = PS2_ADDR(v))
#else
extern u8 **g_005BA7DC;
#define g_005BA7DC_a (*(ps2ptr *)&g_005BA7DC)
#define g_005BA7DC_SET(v) (g_005BA7DC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7E0_a;
#define g_005BA7E0 ((u8 **)PS2_PTR(g_005BA7E0_a))
#define g_005BA7E0_SET(v) (g_005BA7E0_a = PS2_ADDR(v))
#else
extern u8 **g_005BA7E0;
#define g_005BA7E0_a (*(ps2ptr *)&g_005BA7E0)
#define g_005BA7E0_SET(v) (g_005BA7E0 = (v))
#endif

u8 *func_002EE590(void);
u8 *func_002EE5A0(void);
int func_002ED160(void);
void func_003E4AD0(void);
void func_003E30D0(void);
void func_003AFD90(void);
void func_00254310(void);
void func_002582B0(void);

/* 0x003E4DA0, 0x1A0 bytes, matching. The gallery viewer's frame. */
void func_003E4DA0(void)
{
    u8 *p = func_003E46F0();
    int b, k;

    if (p == 0)
        return;
    if (*(int *)(p + 0x10) != 5)
        return;
    {
        u8 *w = func_002EE590();

        g_007BF770_SET(w);
        b = WIN_ANIM(g_007BF768[0], w, g_007BF760, g_007BF76C, 0);
        ((SBits8 *)g_007BF76D)->f0 = b;
        if (((SBits8 *)g_007BF76D)->f0) {
            k = func_002ED160();
            if (k < 0x14) {
                ((SBits8 *)g_007BF76D)->f0 = 0;
                g_007BF770[0x13] = k;
            } else {
                g_007BF770[0x13] = 0x16;
            }
        }
    }
    func_003E4AD0();
    func_003E48A0();
    func_003E4B30();
    g_007BF750_SET(func_002EE5A0());
    b = WIN_ANIM(g_007BF748[0], g_007BF750, g_007BF740, g_007BF74C, 0);
    ((SBits8 *)g_007BF74D)->f0 = b;
    k = *(short *)(p + 0xE) + *(short *)(p + 0xC);
    if (*(int *)p == 1)
        k += 0xE;
    func_003E47D0(k, g_007BF740[0], 0x6C, 1);
}

/* 0x003E5570, 0x78 bytes, matching. Saves the battle's results into the game. */
void func_003E5570(void)
{
    func_003DCDC0();
    func_00339760();
    func_0036FEA0();
    func_0036E130();
    func_003F7E20();
    func_003F65F0();
    func_003E30D0();
    func_0020FC40();
    if (*(int *)(g_00669D60 + 0x20C) == 1) {
        func_003DCD90();
        func_003AFD90();
    }
}

/* 0x003E5610, 0x80 bytes, matching. */
void func_003E5610(void)
{
    if (func_0032E7B0() != 0)
        return;
    func_0035E010();
    if (*(int *)(g_00669D60 + 0x20C) != 1) {
        func_003554D0();
        func_0035D0C0();
        func_0035D0F0();
        func_0035D120();
        func_003F8100();
    }
    func_003F6630();
    func_00254310();
    func_002582B0();
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_propagation off
/* 0x003E5690, 0x134 bytes, matching. Closes every cell's open sides (two fixed on stage 0xC). */
void func_003E5690(void)
{
    u8 c[2];
    int x, y, s;

    y = 0;
    do {
        x = 0;
        do {
            c[0] = x;
            c[1] = y;
            for (s = 0; s < 4; s++) {
                if (func_0018F800(c, s * 2) != 0)
                    func_0018F890(c, s * 2, 2);
            }
        } while (++x < 0x20);
    } while (++y < 0x20);
    if (func_003623B0() == 0xC) {
        c[0] = 10;
        c[1] = 4;
        func_0018F890(c, 0, 3);
        c[0] = 0xB;
        c[1] = 4;
        func_0018F890(c, 4, 3);
    }
    while (func_001902A0() != 0)
        func_001902B0();
}
#pragma pop

/* 0x30 pairs of ints copied as one block. */
typedef struct {
    int v[0x30][2];
} Ints96;

/* 0x003E5830, 0x90 bytes, matching. The stage's music (Empire battles, by side). */
int func_003E5830(void)
{
    Ints96 t;
    u32 a, b;

    t = *(Ints96 *)g_0041D360;
    a = func_003623B0();
    b = func_003635F0();
    if (a >= 0x30 || b >= 2)
        return 0x4AD;
    return t.v[a][b];
}

/* 0x003E5970, 0x3B0 bytes, matching. Loads the stage's script file and indexes its events (each: flags,
 * condition count at +4, conditions from +6 then commands, 0x12 bytes each). */
#ifndef SW2E_PC
/* The script object at 0x005BA7CC (file, event count, two words, the two tables). */
typedef struct {
    u32 *file;
    u32 n;
    u32 v8;
    u32 vc;
    u8 **first;
    u8 **cmds;
} ScScript;

#pragma push
#pragma opt_unroll_loops on
void func_003E5970(void)
{
    ScScript *s = (ScScript *)&g_005BA7CC_a;
    u32 *f;
    u32 n, k, m;

    f = (u32 *)func_001026D0(1, func_003E5930(), 0, 1, 0, 0, g_0045C628, 0x121);
    s->file = f;
    n = f[0];
    m = n * 4;
    s->n = n;
    s->v8 = f[1];
    s->vc = f[2];
    if (n == 0) {
        s->cmds = 0;
        s->first = 0;
        return;
    }
    if (m != 0) {
        s->first = (u8 **)func_00102DB0(0x10, m);
        s->cmds = (u8 **)func_00102DB0(0x10, m);
    }
    for (k = 0; k < n; k++) {
        u8 *b = (u8 *)s->file + s->file[3 + k];

        u8 *c;

        b[0] &= 0xFC;
        c = b + 6;
        s->first[k] = c;
        s->cmds[k] = c + b[4] * 0x12;
    }
}
#pragma pop
#else
void func_003E5970(void)
{
    u32 n, k;

    g_005BA7CC_SET((u32 *)func_001026D0(1, func_003E5930(), 0, 1, 0, 0, g_0045C628, 0x121));
    n = g_005BA7CC[0];
    g_005BA7D4 = g_005BA7CC[1];
    g_005BA7D8 = g_005BA7CC[2];
    g_005BA7D0 = n;
    if (n == 0) {
        g_005BA7E0_SET(0);
        g_005BA7DC_SET(0);
        return;
    }
    if (n * 4 != 0) {
        g_005BA7DC_SET((u8 **)(func_00102DB0(0x10, n * 4)));
        g_005BA7E0_SET((u8 **)(func_00102DB0(0x10, n * 4)));
    }
    for (k = 0; k < n; k++) {
        u8 *b = (u8 *)g_005BA7CC + g_005BA7CC[3 + k];

        b[0] &= 0xFC;
        PS2_STOREP(u8 *, (u8 *)g_005BA7DC + k * 4, b + 6);     /* (tables of PS2 addresses) */
        PS2_STOREP(u8 *, (u8 *)g_005BA7E0 + k * 4, b + 6 + b[4] * 0x12);
    }
}
#endif

/* 0x003E5D20, 0x54 bytes, matching. */
void func_003E5D20(void)
{
#ifdef SW2E_PC
    if (g_005BA7DC != 0)
        func_00102EC0((u8 *)g_005BA7DC);
    if (g_005BA7E0 != 0)
        func_00102EC0((u8 *)g_005BA7E0);
    func_00102EC0((u8 *)g_005BA7CC);
#else
    u8 **t = (u8 **)&g_005BA7CC_a;      /* the script file and its two tables */

    if (t[4] != 0)
        func_00102EC0(t[4]);
    if (t[5] != 0)
        func_00102EC0(t[5]);
    func_00102EC0(t[0]);
#endif
}

/* 0x003E5E00, 0xC4 bytes, matching. The battle's time limit (in 50 Hz frames). */
void func_003E5E00(void)
{
    int v;

    if ((*(u32 *)(g_00669D60 + 0x200) & 0x10) != 0) {
        v = 3000;
    } else {
        if (func_0036D310() != 0) {
            v = func_00361E90() * 3000;
        } else {
            if (func_003635F0() == 0)
                v = 90000;
            else
                v = 45000;
            v += func_00363B30(2) * 30000;
            v -= func_00363B30(3) * 15000;
        }
        v = v > 0x1770 ? v : 6000;
    }
    *(int *)(g_00669D60 + 0x240) = v;
}

/* The enemy's level by the player's progress, battle multipliers and the player's horse model
 * (parts of 0x003E6940-0x003E74AC). */

extern float g_0041D620[6];
extern int g_0041D640[6], g_0041D660[6], g_0041D680[];
extern u8 *g_0045D848[2];                /* (small data) the horse model files */
extern u8 *g_007BFB00[6];
extern u32 g_007BF7D8[];
#ifdef SW2E_PC
extern ps2ptr g_0072C860_a;
#define g_0072C860 ((u8 *)PS2_PTR(g_0072C860_a))
#define g_0072C860_SET(v) (g_0072C860_a = PS2_ADDR(v))
#else
extern u8 *g_0072C860[];
#define g_0072C860 (g_0072C860[0])
#define g_0072C860_a (*(ps2ptr *)&g_0072C860)
#define g_0072C860_SET(v) (g_0072C860 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0072C868_a;
#define g_0072C868 ((u8 *)PS2_PTR(g_0072C868_a))
#define g_0072C868_SET(v) (g_0072C868_a = PS2_ADDR(v))
#else
extern u8 *g_0072C868[];
#define g_0072C868 (g_0072C868[0])
#define g_0072C868_a (*(ps2ptr *)&g_0072C868)
#define g_0072C868_SET(v) (g_0072C868 = (v))
#endif
extern u8 g_007BF8C0[], g_007BF7A0[], g_007BFA80[];
extern u8 g_00693703[], g_0069382B[], g_00693953[];
extern char g_0045C6E0[];
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif
extern int g_0045D378;

/* 0x003E6940, 0x270 bytes, matching. The enemy level by the player's provinces and turn (0-7, halved on
 * the lowest difficulty). */
int func_003E6940(void)
{
    int a, b;
    int n;
    int v;

    if (func_0032E7B0() != 0)
        return 0;
    a = func_0036D6D0();
    b = func_0036D5A0(1);
    n = 0;
    if (b >= 2)
        n++;
    if (b >= 3)
        n++;
    if (b >= 4)
        n++;
    if (b >= 5)
        n += 2;
    if (b >= 6)
        n += 2;
    if (b >= 7)
        n += 2;
    if (b >= 8)
        n += 2;
    if (a >= 2)
        n += 2;
    if (a >= 4)
        n += 2;
    if (a >= 6)
        n += 2;
    if (a >= 8)
        n += 2;
    if (a >= 0xA)
        n += 2;
    if (a >= 0xD)
        n += 2;
    if (a >= 0x10)
        n += 2;
    if (a >= 0x13)
        n += 2;
    if (a >= 0x15)
        n += 2;
    if (a >= 0x18)
        n += 2;
    if (n < 3)
        v = 0;
    else if (n < 5)
        v = 1;
    else if (n < 7)
        v = 2;
    else if (n < 10)
        v = 3;
    else if (n < 0xD)
        v = 4;
    else if (n < 0x10)
        v = 5;
    else if (n < 0x13)
        v = 6;
    else
        v = 7;
    if (a < 10)
        v = v > 4 ? 4 : v;
    else if (a < 0xF)
        v = v > 5 ? 5 : v;
    else if (a < 0x14)
        v = v > 6 ? 6 : v;
    if (g_00669D60[0x21] == 0)
        v = v / 2;
    return v;
}

/* 0x003E6DF0, 0xC8 bytes, matching. Officer `o`'s damage factor (half for the troop kind 1). */
float func_003E6DF0(u8 *o)
{
    int *g;
    int v;

    if (o == 0 || (*(u32 *)(o + 0xB8) & 1) == 0)
        return 1.0f;
    g = (int *)PS2_PTR(func_003B0340(o));
    if (g == 0 || (g[0x19] & 1) == 0)
        return 1.0f;
    if ((*(u32 *)(g_00669D60 + 0x200) & 0xC) != 0)
        v = ((u8 *)PS2_PTR(g[0]))[0x79] == 0 ? 0x15E : 0x28A;
    else
        v = g[0x13];
    return v == 1 ? 0.5f : 1.0f;
}

typedef struct { float v[6]; } F6_003E6EC0;   /* a table copied as one block */

/* 0x003E6EC0, 0xCC bytes, matching. */
float func_003E6EC0(u8 *o)
{
    F6_003E6EC0 t = *(F6_003E6EC0 *)g_0041D620;
    float h = 0.125f;
    u32 s;

    if (o == 0 || (*(u32 *)(o + 0xB8) & 1) == 0)
        return 0.125f;
    s = func_003B0430(o);
    if (s >= 2)
        return 0.125f;
    h = t.v[func_0036D620(s)] * h;
    return h;
}

typedef struct { int v[6]; } I6_003E6F90;   /* a table copied as one block */

/* 0x003E6F90, 0xBC bytes, matching. */
int func_003E6F90(u8 *o)
{
    I6_003E6F90 t = *(I6_003E6F90 *)g_0041D640;
    u32 s;

    if (o == 0 || (*(u32 *)(o + 0xB8) & 1) == 0)
        return 0;
    s = func_003B0430(o);
    if (!(s < 2))
        return 0;
    if (s != 1)
        return 0;
    return t.v[func_0036D620(s)];
}

/* 0x003E7050, 0xFC bytes, matching. The second side's strength against the first's (0.7 to 2). */
float func_003E7050(void)
{
    u32 a, b;
    float f;

    a = func_0035F2D0(0);
    a = a > 1 ? a : 1;
    b = func_0035F2D0(1);
    f = (float)b / (float)a;
    f = f > 0.7f ? f : 0.7f;
    return f > 2.0f ? 2.0f : f;
}

typedef struct { int v[6]; } I6_003E7150;   /* a table copied as one block */

/* 0x003E7150, 0x110 bytes, matching. Loads the horse models. */
void func_003E7150(void)
{
    I6_003E7150 t = *(I6_003E7150 *)g_0041D660;
    int k;

    for (k = 0; k < 2; k++)
        g_0045D848[k] = func_001026D0(1, k + 0x8DB, 0, 1, 0, 0, g_0045C6E0, 0x19);
    for (k = 0; k < 6; k++)
        g_007BFB00[k] = func_001026D0(1, t.v[k], 0, 1, 0, 0, g_0045C6E0, 0x1E);
    func_00102960(1);
}

/* 0x003E7260, 0xB0 bytes, matching. */
void func_003E7260(void)
{
    int k;

    for (k = 0; k < 2; k++) {
        if (g_0045D848[k] != 0) {
            func_00102EC0(g_0045D848[k]);
            g_0045D848[k] = 0;
        }
    }
    for (k = 0; k < 6; k++) {
        if (g_007BFB00[k] != 0) {
            func_00102EC0(g_007BFB00[k]);
            g_007BFB00[k] = 0;
        }
    }
    if (g_007BF7A0 != 0)
        g_007BF7D8[0] |= 8;
}

/* Whether `s` is one of the three horse sizes. */
static inline int horse_size_ok(int s)
{
    return s >= 0 && s < 3;
}

/* 0x003E7310, 0x120 bytes, matching. Sets up the horse model for list `k`. */
void func_003E7310(int k)
{
    int s = func_0036B330();
    int ok = horse_size_ok(s);

    g_0072C860_SET(g_0045D848[!ok]);
    g_0072C868_SET(g_007BFB00[s]);
    *(int *)PS2_PTR(0x70000D60) = k != 0 ? 0xC : 5;
    func_0017A920(g_007BF8C0);
    func_001CB810(g_007BF7A0, 0x30);
    func_001C8620(g_007BF7A0, ok ? 0xF5 : 0xF6, g_007BFA80, 0, 0x80024);
    g_00693703[0] |= 0x80;
    g_0069382B[0] |= 0x80;
    g_00693953[0] |= 0x80;
}

/* 0x003E7430, 0x40 bytes, matching. Draws it with its own camera. */
void func_003E7430(void)
{
    u8 *keep = g_0045D2C0;

    g_0045D378 = 0;
    g_0045D2C0_SET(g_007BF8C0);
    func_001CAF50(g_007BF7A0);
    g_0045D2C0_SET(keep);
}

#ifdef SW2E_PC
extern ps2ptr g_0045D670_a;              /* (small data) the camera before the battle's */
#else
extern u8 *g_0045D670;
#define g_0045D670_a (*(ps2ptr *)&g_0045D670)
#endif
extern u8 g_007A1C30[];                  /* the battle camera */
extern float g_00442EA0[][4];            /* per stage look: the view direction */
extern float g_00443290[][4];            /* per stage look: the eye */
extern float g_00443530[][3];            /* per stage look: +0 the view distance */
extern float g_00443630[][2];            /* per stage look: two values (+0x200 / +0x204) */

/* The stage's look (settings +0x74; game mode 2: one of five by the turn). */
#define STAGE_LOOK (*(int *)(g_00669D60 + 0x58) == 2                                           \
                    ? *(int *)(g_00669D60 + 0x74 + *(int *)(g_00669D60 + 0x238) % 5 * 4)    \
                    : *(int *)(g_00669D60 + 0x74))

/* 0x002EBE40, 0x254 bytes. Makes the battle camera at 0x007A1C30 current (keeping the old one
 * in g_0045D670) and sets it up from the stage's look: eye (+0x1D0), target = eye + direction
 * times distance (+0x1C0), near / far 3000 / 1000000 (+0x210 / +0x214) and +0x200 / +0x204. */
void func_002EBE40(void)
{
    float *c = (float *)g_007A1C30;
    float d;
    int i;

    g_0045D670_a = g_0045D2C0_a;
    func_0017A920(g_007A1C30);
    c[0x200 / 4] = g_00443630[STAGE_LOOK][0];
    c[0x204 / 4] = g_00443630[STAGE_LOOK][1];
    g_0045D2C0_SET(g_007A1C30);
    for (i = 0; i < 4; i++)
        c[0x1D0 / 4 + i] = g_00443290[STAGE_LOOK][i];
    d = g_00443530[STAGE_LOOK][0];
    for (i = 0; i < 4; i++)                  /* (VU0: vmulbc.x then vadd) */
        c[0x1C0 / 4 + i] = c[0x1D0 / 4 + i] + g_00442EA0[STAGE_LOOK][i] * d;
    c[0x210 / 4] = 3000.0f;
    c[0x214 / 4] = 1000000.0f;
}

float vu0_angle(float x, float z);       /* VU0 micro subroutine 0x30 (atan2?) */
float sqrtf(float x);

/* 0x002EBD80, 0xB8 bytes. Sets view `v` (0x30-byte record): direction (+0), distance (+0x20),
 * three values cleared (+0x34, +0x3C, +0x44) and its pitch (+0x28): the angle of the horizontal
 * distance from the scratchpad point (0x700000C0) back along the direction, against the height
 * of the direction times the distance. (VU0 vf31.x is taken as 1.) */
void func_002EBD80(float distance, u8 *v, const void *direction)
{
    const float *d = (const float *)direction;
    float *p = (float *)PS2_PTR(0x700000C0);
    float x, z, h;
    int i;

    *(u32 *)(v + 0x34) = 0;
    *(u32 *)(v + 0x3C) = 0;
    *(u32 *)(v + 0x44) = 0;
    for (i = 0; i < 4; i++)
        ((float *)v)[i] = d[i];
    *(float *)(v + 0x20) = distance;
    h = d[1] * distance;
    if (h < 0.0f)
        h = -h;
    x = p[0] - d[0] * distance;
    z = p[2] - d[2] * distance;
    *(float *)(v + 0x28) = vu0_angle(sqrtf(x * x + z * z), h);
}

#ifdef SW2E_PC
extern u32 g_007A1BA8;                   /* the camera move's frames */
extern int g_007A1C28;                   /* move at the given speed (no turn time) */
#else
extern u32 g_007A1BA8[];                 /* not small data in the original */
extern int g_007A1C28[];
#define g_007A1BA8 (g_007A1BA8[0])
#define g_007A1C28 (g_007A1C28[0])
#endif

/* The pitch of view direction `d` at `distance` from the scratchpad point (see 0x002EBD80). */
static float view_pitch(const float *d, float distance)
{
    float *p = (float *)PS2_PTR(0x700000C0);
    float x = p[0] - d[0] * distance, z = p[2] - d[2] * distance, h = d[1] * distance;

    if (h < 0.0f)
        h = -h;
    return vu0_angle(sqrtf(x * x + z * z), h);
}

/* 0x002EBAA0, 0x2E0 bytes. Starts moving view `v` to `direction` (+0x10) at `distance` (+0x24):
 * its pitch (+0x2C), the turn from the current direction (+0x30, -pi..pi) and the frames
 * (+0x38, +0x40, +0x48): `frames`, more for a turn beyond a quarter (frames * turn / (pi / 2)),
 * unless g_007A1C28. */
void func_002EBAA0(float distance, u8 *v, const void *direction, u32 frames)
{
    const float *d = (const float *)direction;
    float *f = (float *)v, a;
    u32 n, t;
    int i;

    for (i = 0; i < 4; i++)
        f[4 + i] = d[i];
    f[9] = distance;
    f[0xB] = view_pitch(d, distance);
    a = vu0_angle(d[0], d[2]) - vu0_angle(f[0], f[2]);
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    f[0xC] = a;
    n = (u32)((float)frames * (a < 0.0f ? -a : a) * 2.0f / 3.1415927f);
    t = frames < n ? n : frames;
    if (g_007A1C28 == 0) {
        *(u32 *)(v + 0x38) = t;
        *(u32 *)(v + 0x48) = t;
        g_007A1BA8 = t;
    } else {
        *(u32 *)(v + 0x38) = frames;
        *(u32 *)(v + 0x48) = frames;
    }
    *(u32 *)(v + 0x40) = t;
}

/* 0x002EC0A0, 0x20 bytes, matching. Builds the battle camera's matrices. */
void func_002EC0A0(void)
{
    func_0017AC50(g_007A1C30);
}

float fabsf(float x);
#ifdef SW2E_PC
extern u32 g_007A1BF8, g_007A1C00;       /* view 0x007A1BC0 +0x38 / +0x40: the move's frames */
#else
extern u32 g_007A1BF8[], g_007A1C00[];
#define g_007A1BF8 (g_007A1BF8[0])
#define g_007A1C00 (g_007A1C00[0])
#endif

/* 0x002EC0C0, 0x8C bytes, matching. Chooses how view `v` moves: a turn of a quarter at most (+0x30, in
 * double precision against pi / 4) takes the turn's frames (g_007A1C28 cleared), else mode `m`;
 * the move's frames follow. */
void func_002EC0C0(u8 *v, int m)
{
    if ((double)fabsf(*(float *)(v + 0x30)) <= 0.7853981852531433) {
        g_007A1C28 = 0;
        g_007A1BF8 = g_007A1C00;
        g_007A1BA8 = g_007A1BF8;
    } else {
        g_007A1C28 = m;
        g_007A1BA8 = g_007A1BF8;
    }
}

/* 0x003E7470, 0x40 bytes, matching. */
void func_003E7470(int k)
{
    int v = g_0041D680[k];

    func_0023C160();
    func_0023AF50(v, 1);
}
