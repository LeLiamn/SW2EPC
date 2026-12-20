/*
 * motion_viewer.c - the gallery's officer motion viewer between 0x003E8160 and 0x003E9458: the
 * officer shown (state func_00391250: kind +0x154, set +0x158, model +0x15C, weapon +0x160,
 * colour +0x164, motion set +0x168, the motion list +0x180/+0x184; wait counter +0x1C4, flags
 * +0x1C8) on player unit 1 (0x00574DE0) and the motion steps (each waits for the current motion
 * to end, at most 100 frames when it has no length). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MOTION_VIEWER_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_006A3A30[][0xC0];            /* battle officers */
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;                   /* (small data) the camera */
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif
extern u8 g_005B4BC0[];                  /* the viewer's camera */
#ifndef SW2E_PC
extern u8 g_00574DE0[];                  /* the units (0x630 bytes each) */
#endif
extern u8 g_005B4DF0[];                  /* (outside small data: reached by lui) */
extern u32 g_0041D7D0[8];

#ifdef SW2E_PC
#define UNIT1 ((u8 *)PS2_PTR(0x574DE0))
#else   /* the original reaches the unit as a symbol */
#define UNIT1 g_00574DE0
#endif
#define SP_BUF (*(int *)PS2_PTR(0x70000150))
#define WAIT(p) (*(short *)((p) + 0x1C4))
#define VFLAGS(p) ((p)[0x1C8])
/* The same byte seen as signed one-bit fields (LSB first), as the original tests and sets it. */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} VBits;
#define VBIT(p) ((VBits *)((p) + 0x1C8))

void func_00182C30(void);
void func_003E8770(void);
void func_00279240(void);

/* 0x003E8160, 0x1BC bytes, matching. Officer kind `k`'s model. */
int func_003E8160(int k)
{
    if (k < 0x1C) {
        if (k == 0x1A)
            return 0x68;
        if (k == 0x1B)
            k = 0x69;
        return k;
    }
    if (k == 0x1D || k == 0x21)
        return 0x26;
    if (k == 0x1C || k == 0x1E)
        return 0x2A;
    if ((u32)(k - 0x1F) < 2)
        return 0x20;
    if (k == 0x22)
        return 0x24;
    if (k == 0x23 || k == 0x24 || (u32)(k - 0x2B) < 2)
        return 0x28;
    if (k == 0x25)
        return 0x3A;
    if (k == 0x26)
        return 0x2F;
    if (k == 0x27)
        return 0x2C;
    if (k == 0x28)
        return 0x2D;
    if (k == 0x29 || k == 0x2A || k == 0x32)
        return 0x30;
    if (k == 0x2D)
        return 0x25;
    if (k == 0x2E)
        return 0x32;
    if (k == 0x2F)
        return 0x33;
    if (k == 0x30)
        return 0x34;
    if (k == 0x31)
        return 0x35;
    return 0x26;
}

/* 0x003E8320, 0x104 bytes, matching. Rebuilds the officer on unit 1. */
void func_003E8320(int k, int w, u8 col, int c, int d)
{
    u8 *u = UNIT1;
    u8 *p = func_00391250();

    if (func_003E96E0() == 0)
        return;
    if (k < 0x1C)
        col = 0;
    WAIT(p) = 0;
    p[0x1C7] = 0;
    VBIT(p)->f0 = 0;
    VBIT(p)->f1 = 0;
    func_00166160(u);
    func_00165C60(u, k, c, d, 0x11, 0, col, 1);
    func_00165180(u, 1, w);
}

/* The officer shown (state +0x154; the colour is a byte the original reads from a word). */
typedef struct {
    int kind, set, model, weapon;
    u32 colour;
    int motion;
} ViewSelW;

/* 0x003E8430, 0x40 bytes, matching. Changes the weapon. */
void func_003E8430(int w)
{
    ViewSelW *v = (ViewSelW *)(func_00391250() + 0x154);

    v->weapon = w;
    func_003E8320(v->kind, v->weapon, v->colour, v->model, v->motion);
}

/* 0x003E8470, 0x40 bytes, matching. Changes the colour. */
void func_003E8470(int c)
{
    ViewSelW *v = (ViewSelW *)(func_00391250() + 0x154);

    *(u8 *)&v->colour = c;
    func_003E8320(v->kind, v->weapon, c, v->model, v->motion);
}

/* 0x003E84B0, 0x6C bytes, matching. Changes the motion set. */
void func_003E84B0(int i)
{
    ViewSelW *v = (ViewSelW *)(func_00391250() + 0x154);

    v->motion = func_003E7EC0(v->kind, v->set, i);
    func_003E8320(v->kind, v->weapon, v->colour, v->model, func_003E7EC0(v->kind, v->set, i));
}

/* 0x003E8520, 0x34 bytes, matching. */
void func_003E8520(void)
{
    ViewSelW *v = (ViewSelW *)(func_00391250() + 0x154);

    func_003E8320(v->kind, v->weapon, v->colour, v->model, v->motion);
}

/* 0x003E8560, 0x204 bytes, matching. Sets the viewer up. (The unit's model steps run even when it has no
 * model at +0x11C, as in the original; only func_00149720 is skipped then.) */
void func_003E8560(void)
{
    int *q = (int *)(func_00391250() + 0x154);
    int k;
    u8 *u;
    int keep;

    func_001BD7F0(q[0], 0);
    if (q[0] < 0x1C)
        func_001BD7F0(q[0], 1);
    func_0017C7D0(q[2]);
    func_001BE030();
    for (k = 0; k < 4; k++) {
        func_0016D060(func_003E7EC0(q[0], q[1], k), (void *)PS2_PTR(-1), 0);
        if (q[0] >= 0x22 && q[0] <= 0x32)
            break;
    }
    func_001BC540();
    func_001BE1A0();
    u = UNIT1;
    func_001BE4F0();
    func_001646C0(u, 0);
    func_00165C60(u, q[0], q[2], func_003E7EC0(q[0], q[1], 0), 0x11, 0, 0, 1);
    func_00165180(u, 1, 0);
    if (*(u32 *)(UNIT1 + 0x11C) != 0)
        func_00149720(PS2_LOADP(u8 *, (u + 0x11C)));
    keep = SP_BUF;
    *(short *)(u + 0x25A) = (short)(int)*(float *)(u + 0x44);
    VBIT(u - 0x1C8 + 0x19C)->f0 = 1;
    func_00166A00(u);
    *(int *)(PS2_LOADP(u8 *, (u + 0x11C)) + 0x204) = 0;
    func_001688D0(u);
    SP_BUF = keep ^ 1;
    VBIT(u - 0x1C8 + 0x19C)->f0 = 1;
    *(int *)(PS2_LOADP(u8 *, (u + 0x11C)) + 0x204) = 0;
    func_001688D0(u);
    SP_BUF = keep;
    func_0014D560(PS2_LOADP(u8 *, (u + 0x11C)), 0, 0);
    func_00182C30();
    VBIT(g_005B4DF0 - 0x1C8)->f0 = 1;
    g_0045D2C0_SET(g_005B4BC0);
    func_003E8770();
}

/* 0x003E8770, 0xA4 bytes, matching. The viewer's camera and the officer's place. */
void func_003E8770(void)
{
#define C_ ((float *)(g_005B4BC0 + 0x1C0))
#ifdef SW2E_PC
#define U_ ((float *)(UNIT1 + 0x40))
#else   /* the original reaches the unit as a symbol */
#define U_ ((float *)(g_00574DE0 + 0x40))
#endif
    func_0017A920(g_005B4BC0);
    C_[0] = 0.0f;
    C_[1] = -60.0f;
    C_[2] = 500.0f;
    C_[3] = 1.0f;
    C_[4] = 0.0f;
    C_[5] = 0.0f;
    C_[6] = 0.0f;
    C_[7] = 1.0f;
    U_[0] = -50.0f;
    U_[1] = 100.0f;
    U_[4] = 0.0f;
    U_[5] = 0.0f;
    U_[6] = 0.0f;
    U_[7] = 1.0f;
#undef C_
#undef U_
}

/* 0x003E8820, 0x120 bytes, matching. Shows officer kind `k`. */
void func_003E8820(int k)
{
    int *q = (int *)(func_00391250() + 0x154);
    u8 *s = func_00391250();
    int j;

    q[0] = k;
    q[3] = *(short *)(s + 0x98);
    *(char *)(q + 4) = (char)*(short *)(s + 0x9A);
    q[1] = func_003E7FA0(k);
    q[5] = func_003E7EC0(q[0], q[1], *(int *)(s + 0x24));
    q[2] = func_003E8160(k);
    q[9] = 0;
    func_00279240();
    func_001BC540();
    func_001BD6D0(q[0], 0);
    if (k == 0x28)
        func_0017C6D0(q[2], 1, 0);
    else
        func_0017C6D0(q[2], 0, 0);
    for (j = 0; j < 4; j++) {
        func_0016CFB0(func_003E7EC0(q[0], q[1], j), 0);
        if (k >= 0x22 && k <= 0x32)
            break;
    }
    func_00102960(0);
}

/* The two motions' lengths (-1: none). */
#define MOTION_LEN(u, o) (PS2_LOADP(u8 *, ((u) + (o))) != 0 ? *(u16 *)(PS2_LOADP(u8 *, ((u) + (o))) + 2) : (u32)-1)

/* Whether unit `u`'s motion is over (first kind of wait). */
static inline int motion_over_a(u8 *p, u8 *u)
{
    u8 *m = u + 0x1E0;
    u32 a = MOTION_LEN(m, 0x30), b = MOTION_LEN(m, 0x34);

    if (b + 1 < 2) {
        WAIT(p) = 0;
        return 1;
    }
    if (a == 0) {
        if (WAIT(p) < 100) {
            WAIT(p)++;
            return 0;
        }
        WAIT(p) = 0;
        return 1;
    }
    return 1;
}

/* The same, clearing the step's flag. */
static inline int motion_over_b(u8 *p, u8 *u)
{
    u8 *m = u + 0x1E0;
    u32 a = MOTION_LEN(m, 0x30), b = MOTION_LEN(m, 0x34);

    if (b + 1 < 2) {
        VBIT(p)->f0 = 0;
        return 1;
    }
    if (a == 0) {
        if (WAIT(p) < 100) {
            WAIT(p)++;
            return 0;
        }
        VBIT(p)->f0 = 0;
        WAIT(p) = 0;
        return 1;
    }
    return 1;
}

/* 0x003E89D0, 0xCC bytes, matching. */
void func_003E89D0(u8 *u)
{
    u8 *p = func_00391250();

    if (motion_over_a(p, u)) {
        func_001508F0(u, 1);
        WAIT(p) = 0;
    }
}

/* 0x003E8AA0, 0xD8 bytes, matching. */
void func_003E8AA0(u8 *u)
{
    u8 *p = func_00391250();

    if (motion_over_a(p, u)) {
        func_001508F0(u, 9);
        func_00150910(u, 0x40000);
        WAIT(p) = 0;
    }
}

/* 0x003E8B80, 0xD8 bytes, matching. */
void func_003E8B80(u8 *u)
{
    u8 *p = func_00391250();

    if (motion_over_a(p, u)) {
        func_001508F0(u, 10);
        func_00150910(u, 0x40000);
        WAIT(p) = 0;
    }
}

/* 0x003E8C60, 0x198 bytes, matching. An attack string `k` (to its last motion, then back). */
void func_003E8C60(u8 *u, int k)
{
    u8 *p = func_00391250();
    u32 a0, a1;
    u8 *q = u + 0x1E0;
    u16 *m = PS2_LOADP(u16 *, (u + 0x210));
    u32 b;
    int done;

    if (m != 0) {
        a1 = m[1];
        a0 = m[0];
    } else {
        a1 = (u32)-1;
        a0 = a1;
    }
    b = MOTION_LEN(q, 0x34);

    if (b + 1 < 2) {
        done = 1;
        VBIT(p)->f0 = 0;
    } else if (a1 == 0) {
        if (WAIT(p) < 100) {
            done = 0;
            VBIT(p)->f1 = 0;
            WAIT(p)++;
        } else {
            done = 1;
            VBIT(p)->f0 = 0;
            WAIT(p) = 0;
        }
    } else {
        done = 1;
    }
    if (!done)
        return;
    if (!VBIT(p)->f1 && a0 == g_0041D7D0[k])
        VBIT(p)->f1 = 1;
    if (VBIT(p)->f1) {
        func_001508F0(u, 2);
        WAIT(p) = 0;
    } else {
        func_001508F0(u, 1);
        WAIT(p) = 0;
    }
}

/* 0x003E8E00, 0x1E0 bytes, matching. A jump (alternating two landings). */
void func_003E8E00(u8 *u)
{
    u8 *p = func_00391250();
    int ok;

    if (!motion_over_b(p, u))
        return;
    func_00150910(u, 0x100000);
    ok = ((VBits *)(u + 0x27C))->f1;
    if (!ok) {
        func_001508F0(u, 0x20);
        VBIT(p)->f0 = 0;
        return;
    }
    ok = ok ? *(float *)(u + 0x224) <= 0.0f : 0;
    if (!ok)
        return;
    if (VBIT(p)->f0)
        return;
    VBIT(p)->f0 = 1;
    if (p[0x1C7] % 2 == 0) {
        func_001508F0(u, 1);
        WAIT(p) = 0;
    } else {
        func_001508F0(u, 2);
        WAIT(p) = 0;
    }
    p[0x1C7]++;
}

/* 0x003E8FE0, 0x138 bytes, matching. */
void func_003E8FE0(u8 *u)
{
    u8 *p = func_00391250();

    if (!motion_over_b(p, u))
        return;
    *(int *)(u + 0x13C) = 0x4000000;
    if (!VBIT(p)->f0 && func_00240E20(PS2_ADDR(u)) != 0) {
        VBIT(p)->f0 = 1;
        func_001508F0(u, 1);
    }
}

/* 0x003E9120, 0x128 bytes, matching. */
void func_003E9120(u8 *u)
{
    u8 *p = func_00391250();
    short o = *(short *)(u + 0x178);
#ifdef SW2E_PC
    u8 *r = g_006A3A30[o] + 0xB0 - 0x18;
#else
    extern u8 g_00693970[];   /* the game state (officers at +0x100C0) */
    u8 *r = g_00693970 + o * 0xC0 + 0x10158;
#endif

    if (motion_over_b(p, u)) {
        r[0x18] = 1;
        func_001508F0(u, 5);
        WAIT(p) = 0;
    }
}

/* 0x003E9250, 0x128 bytes, matching. */
void func_003E9250(u8 *u)
{
    u8 *p = func_00391250();
    short o = *(short *)(u + 0x178);
#ifdef SW2E_PC
    u8 *r = g_006A3A30[o] + 0xB0 - 0x18;
#else
    extern u8 g_00693970[];   /* the game state (officers at +0x100C0) */
    u8 *r = g_00693970 + o * 0xC0 + 0x10158;
#endif

    if (motion_over_b(p, u)) {
        r[0x18] = 3;
        func_001508F0(u, 5);
        WAIT(p) = 0;
    }
}

/* 0x003E9380, 0xD8 bytes, matching. Runs the current step of the motion list. */
void func_003E9380(u8 *u)
{
    u8 *p = func_00391250();
    int m = ((int *)(p + 0x184))[*(int *)(p + 0x180)];

    switch (m) {
    case 1:
        func_003E89D0(u);
        break;
    case 2:
        func_003E8AA0(u);
        break;
    case 3:
        func_003E8B80(u);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xB:
        func_003E8C60(u, m - 4);
        break;
    case 0xC:
        func_003E8E00(u);
        break;
    case 0xD:
        func_003E8FE0(u);
        break;
    case 0xE:
        func_003E9120(u);
        break;
    case 0xF:
        func_003E9250(u);
        break;
    }
}
