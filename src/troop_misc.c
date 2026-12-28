/*
 * troop_misc.c - small battle helpers around the troop AI (parts of 0x001F0520-0x001F50BC):
 * difficulty values, the troop chance table, the duel state (0x007315E0), view distances and
 * the stage units' seen bits. Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TROOP_MISC_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#ifndef SW2E_PC
#define func_0020DDF0 func_0020DDF0_shared /* (the shared declaration takes the address as an int) */
#include "sw2e_protos.h"
#undef func_0020DDF0
void func_0020DDF0(unsigned char *rec, int kind);
#define WAY_OBJECTS(rec, kind) func_0020DDF0(rec, kind)
#else
#include "sw2e_protos.h"
#define WAY_OBJECTS(rec, kind) func_0020DDF0(PS2_ADDR(rec), kind)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define SEED (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
extern u8 g_00669D60[];
extern u8 g_004296E0[][0x48];            /* troop chance table */
#ifdef SW2E_PC
extern ps2ptr g_00731628_a;
#define g_00731628 ((u8 *)PS2_PTR(g_00731628_a))
#define g_00731628_SET(v) (g_00731628_a = PS2_ADDR(v))
#else
extern u8 *g_00731628[];
#define g_00731628 (g_00731628[0])
#define g_00731628_a (*(ps2ptr *)&g_00731628)
#define g_00731628_SET(v) (g_00731628 = (v))
#endif
extern int g_007315E0[];                 /* the duel state (+0x38: its 4 actors) */
extern u8 g_0073164C[];
#ifdef SW2E_PC
extern ps2ptr g_0045D410_a;                   /* (small data) the stage units' seen bits */
#define g_0045D410 ((u8 *)PS2_PTR(g_0045D410_a))
#define g_0045D410_SET(v) (g_0045D410_a = PS2_ADDR(v))
#else
extern u8 *g_0045D410;
#define g_0045D410_a (*(ps2ptr *)&g_0045D410)
#define g_0045D410_SET(v) (g_0045D410 = (v))
#endif
extern int (*g_00429410[0x1D])(void);

#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)
#define SPAD_INT(a) (*(int *)PS2_PTR(a))
#define SPAD_PTR(a) ((u8 *)PS2_PTR(*(ps2ptr *)PS2_PTR(a)))

void func_001F3150(int a, int b, int c);
int func_001F3FC0(float r, float *a, float *b, int mode);
float sqrtf(float x);

/* 0x001F0520, 0x1C bytes, matching. */
u8 func_001F0520(u8 *u)
{
    return func_00348D20(u);
}

/* 0x001F0540, 0x28 bytes, matching. The motion pack of player `p`'s side (0xF, 0x10). */
u32 func_001F0540(u32 p)
{
    if (p == 0)
        return 0xF;
    if (p == 1)
        return 0x10;
#ifdef SW2E_PC
    return 0;                            /* (the original returns whatever v0 held) */
#endif
}

/* 0x001F0570, 0x84 bytes, matching. */
int func_001F0570(u32 k)
{
    /* the jump table at 0x00429410 */
    switch (k) {
    case 0:
    case 19:
        return 1;
    case 1:
    case 2:
    case 20:
        return 0;
    case 3:
    case 21:
        return 2;
    case 4:
    case 22:
        return 3;
    case 5:
    case 23:
        return 4;
    case 6:
    case 16:
    case 24:
        return 5;
    case 7:
    case 17:
    case 25:
        return 6;
    case 8:
    case 9:
    case 15:
    case 26:
        return 7;
    case 10:
    case 27:
        return 9;
    case 11:
    case 12:
    case 13:
    case 14:
    case 18:
    case 28:
        return 8;
    }
    return 8;
}

/* 0x001F0C50, 0x80 bytes, matching. A chance by the flags `f` (2: 40%, 4: 20%, 8: 10%). */
int func_001F0C50(u32 f)
{
    u32 v;

    if ((f & 2) != 0)
        v = 0x28;
    else if ((f & 4) != 0)
        v = 0x14;
    else if ((f & 8) != 0)
        v = 10;
    else
        return 0;
    return RANDOM() % 100 < v;
}

/* 0x001F1060, 0x68 bytes, matching. */
int func_001F1060(u8 k)
{
    switch (k) {
    case 0:
        return 4;
    case 1:
        return 4;
    case 2:
        return 8;
    case 3:
        return 4;
    case 4:
        return 2;
    case 5:
        return 4;
    default:
        return 4;
    }
}

int func_001F15E0(u8 *o);

/* 0x001F1300, 0x58 bytes, matching. */
int func_001F1300(u8 *o)
{
    int v = func_001F15E0(o);

    switch (v) {
    case 0:
        return 0;
    case 1:
        return -2;
    case 2:
        return 2;
    }
    return 0;
}

/* 0x001F1360, 0x10 bytes, matching. */
float func_001F1360(u8 *s, int k)
{
    return 500.0f;
}

/* 0x001F15B0, 0x24 bytes, matching. */
u8 *func_001F15B0(int a, int b)
{
    return g_004296E0[a] + b * 8;
}

/* 0x001F15E0, 0x58 bytes, matching. A player troop's level (by the player it follows). */
int func_001F15E0(u8 *o)
{
    int v;

    if ((*(u32 *)(o + 0xB8) & 4) != 0)
        v = *(int *)(g_00669D60 + 0x88);
    else if ((*(u32 *)(o + 0xB8) & 8) != 0)
        v = *(int *)(g_00669D60 + 0xD0);
    else
        return 0;
    return func_002F67B0(v);
}

/* 0x001F1770, 0x1C bytes, matching. */
int func_001F1770(u8 *c, u8 i, u32 n)
{
    return func_003DCF20(c, i, n);
}

/* 0x001F1790, 0x1C bytes, matching. */
int func_001F1790(u8 *c, u8 *o)
{
    return func_003DD0C0(c, o);
}

/* 0x001F17B0, 0x1C bytes, matching. */
int func_001F17B0(u8 *c, u32 i)
{
    return func_003DD1D0(c, i);
}

/* 0x001F1E90, 0x28 bytes, matching. */
void func_001F1E90(void)
{
    func_00102EC0(g_00731628);
    g_00731628_SET(0);
}

/* 0x001F27D0, 0x34 bytes, matching. Marks duel actor `k`. */
void func_001F27D0(int k)
{
    if (k < 4)
        g_0073164C[0] |= 1 << k;
}

/* 0x001F2810, 0x68 bytes, matching. Marks the duel slots of actor `p`. */
void func_001F2810(int p)
{
    int k;

    if (p == 0)
        return;
    for (k = 0; k < 4; k++) {
        int *s = &g_007315E0[0xE + k];

        if (*s == p)
            func_001F27D0(k);
    }
}

/* 0x001F29E0, 0x14 bytes, matching. */
int func_001F29E0(void)
{
    return g_007315E0[0] == 2;
}

/* 0x001F2AD0, 0x14 bytes, matching. */
int func_001F2AD0(void)
{
    return g_007315E0[0] != 5;
}

/* 0x001F3320, 0x1C bytes, matching. */
void func_001F3320(int a, int b)
{
    func_001F3150(a, b, 1);
}

/* 0x001F3340, 0x20 bytes, matching. */
void func_001F3340(int a, int b)
{
    func_001F3150(a, 0, b);
}

/* The moving-sphere test record in the scratchpad (0x700006E0-0x7000073F): the step's
 * direction and its unit vector, its length, the hit lists filled by 0x002E49A0 (count at
 * +0x709), then at 0x70000720 the record the tests take: from / to (addresses), +0x8,
 * radius +0xC, +0x10, +0x14 (1.0 at the start), +0x18 the stop flag. */
#define RAY ((u8 *)PS2_PTR(0x70000700))
#define RAY_F(o) (*(float *)(RAY + (o)))
#define RAY_W(o) (*(u32 *)(RAY + (o)))

/* The ray's step: its two ends read from the first, `to` last (one more inline level: it decides the registers). */
static inline void way_step(void *out, const void *from, const void *to)
{
    v4_sub(out, to, from);
}

#pragma push
#pragma always_inline on     /* the vector helpers are inlined whatever their size */
/* 0x001F3FC0, 0x2B4 bytes, matching. Whether a sphere of radius `r` moves from `a` to `b` without
 * stopping: the way is walked in steps of about 1000 units, each tested against the terrain
 * cells it crosses (0x002E49A0 lists them, 0x002E41F0 tests their walls by `mode`, 3 also by
 * mode 0, then the stage objects 0x0020DDF0). */
int func_001F3FC0(float r, float *a, float *b, int mode)
{
    float cur[4] __attribute__((aligned(16)));
    float next[4] __attribute__((aligned(16)));
    int n, i;

    RAY_F(0) = v_dist(a, b);
    if (0.1f > RAY_F(0))
        return 1;
    v4_copy(next, a);
    RAY_W(0x20) = PS2_ADDR(cur);
    RAY_W(0x24) = PS2_ADDR(next);
    RAY_W(0x28) = 0;
    RAY_F(0x2C) = r;
    RAY_W(0x30) = 0;
    RAY[8] = 0;
    n = (int)(0.0009999999f * RAY_F(0)) + 1;
    for (i = 0; i < n; i++) {
        u8 *step;

        v4_copy(cur, next);
        v4_lerp(next, b, a, (float)(i + 1) / (float)n);
        RAY_W(0x38) = 0;
        RAY_F(0x34) = 1.0f;
        step = RAY - 0x20;
        way_step(step, PS2_PTR(RAY_W(0x20)), PS2_PTR(RAY_W(0x24)));
        RAY_F(0) = v_dist(step, PS2_PTR(0x700000C0));
        v4_normal(RAY - 0x10, step);
        RAY[9] = (u8)func_002E49A0(RAY + 0x20);
        if (RAY[9] != 0) {
            func_002E41F0(RAY + 0x20, mode);
            WAY_OBJECTS(RAY + 0x20, 4);
            if (mode == 3)
                func_002E41F0(RAY + 0x20, 0);
            if (RAY[0x38] != 0)
                break;
        }
    }
    return i == n;
}
#pragma pop

/* The step of the ray in the test record (from +0x20 to +0x24): its vector, length and direction. */
#define step_measure(a, b)                                              \
    do {                                                                \
        v4_sub(RAY - 0x20, b, a);                                       \
        RAY_F(0) = v_dist(RAY - 0x20, PS2_PTR(0x700000C0));             \
        v4_normal(RAY - 0x10, RAY - 0x20);                              \
    } while (0)

/* The same for the point at `t` of the way. */
static inline void way_point(const void *from, const void *to, float t, void *out)
{
    v4_lerp(out, to, from, t);
}

#pragma push
#pragma always_inline on     /* the vector helpers are inlined whatever their size */
/* 0x001F3930, 0x3C0 bytes, matching. Walks record `r`'s way (from, to, its +8 / +0xC / +0x10 copied) in
 * steps of about 1250 units against the terrain (0x002E41F0, mode 1) and the stage objects
 * (0x0020DDF0 kinds 6, then 1), stopping at a hit: its result (+0x14, +0x18, point, normal)
 * copied back, a soft hit's value (+0x1C, flag 0x100) kept. A way shorter than 0.1 only tests
 * where it starts (0x8000 when nothing is there). */
void func_001F3930(u8 *r)
{
    float cur[4] __attribute__((aligned(16)));
    float next[4] __attribute__((aligned(16)));
    float soft;
    int n, i;

    step_measure(PS2_LOADP(u8 *, r), PS2_LOADP(u8 *, r + 4));
    RAY[8] = 0;
    *(u32 *)(r + 0x18) = 0;
    *(float *)(r + 0x14) = 1.0f;
    if (0.1f > RAY_F(0)) {
        RAY[9] = (u8)func_002E49A0(r);
        if (RAY[9] != 0)
            WAY_OBJECTS(r, 6);
        if (r[0x18] == 0)
            *(u32 *)(r + 0x18) |= 0x8000;
    } else {
        v4_copy(next, PS2_LOADP(u8 *, r));
        RAY_W(0x20) = PS2_ADDR(cur);
        RAY_W(0x24) = PS2_ADDR(next);
        RAY_W(0x28) = *(u32 *)(r + 8);
        RAY_F(0x2C) = *(float *)(r + 0xC);
        RAY_F(0x30) = *(float *)(r + 0x10);
        soft = 0.0f;
        n = (int)(0.0008f * RAY_F(0)) + 1;
        for (i = 0; i < n; i++) {
            u8 *step;

            v4_copy(cur, next);
            way_point(PS2_LOADP(u8 *, r), PS2_LOADP(u8 *, r + 4), (float)(i + 1) / (float)n, next);
            RAY_W(0x38) = 0;
            RAY_F(0x34) = 1.0f;
            step = RAY - 0x20;
            way_step(step, PS2_PTR(RAY_W(0x20)), PS2_PTR(RAY_W(0x24)));
            RAY_F(0) = v_dist(step, PS2_PTR(0x700000C0));
            v4_normal(RAY - 0x10, step);
            RAY[9] = (u8)func_002E49A0(RAY + 0x20);
            if (RAY[9] != 0) {
                func_002E41F0(RAY + 0x20, 1);
                WAY_OBJECTS(RAY + 0x20, 6);
                if (RAY_W(0x38) & 0x100) {
                    soft = RAY_F(0x3C);
                    RAY_W(0x38) = 0;
                    RAY_F(0x34) = 1.0f;
                }
                WAY_OBJECTS(RAY + 0x20, 1);
                if (RAY[0x38] != 0)
                    break;
            }
        }
        *(u32 *)(r + 0x18) = RAY_W(0x38);
        *(float *)(r + 0x14) = RAY_F(0x34);
        v4_copy(r + 0x20, RAY + 0x40);
        v4_copy(r + 0x30, RAY + 0x50);
        if (soft != 0.0f) {
            *(u32 *)(r + 0x18) |= 0x100;
            *(float *)(r + 0x1C) = soft;
        }
    }
}
#pragma pop

/* ---- Sight tests between two units ---- */

int func_001F2C60(u8 *u);

/* The step of a ray from `a` to `b`: its vector (SP 0x6E0), length (0x700) and direction (0x6F0),
 * the kind of the test (0x708); `flat` = its length on the ground (x, z). */
#define sight_step(a, b, kind, flat)                                    \
    do {                                                                \
        v4_sub(RAY - 0x20, b, a);                                       \
        RAY_F(0) = v_dist(RAY - 0x20, PS2_PTR(0x700000C0));             \
        v4_normal(RAY - 0x10, RAY - 0x20);                              \
        RAY[8] = kind;                                                  \
        flat = v_distxz(RAY - 0x20, PS2_PTR(0x700000C0));               \
    } while (0)

/* 0x001F2CE0, 0x208 bytes, matching. After a push (flag 0x20): the way from record `r`'s start to its
 * pushed point (a copy at SP 0x720) tested again against the terrain (mode 3 for units of kind
 * 0x3C, mode 0) and the area walls (0x002E4340 for units that need them); a hit there drops the
 * push. A flat way under 0.1 is flag 0x8000. */
void func_001F2CE0(u8 *r)
{
    float flat;

    RAY_W(0x20) = *(u32 *)r;
    RAY_W(0x24) = PS2_ADDR(r + 0x20);
    RAY_W(0x28) = *(u32 *)(r + 8);
    RAY_F(0x2C) = *(float *)(r + 0xC);
    RAY_F(0x30) = *(float *)(r + 0x10);
    RAY_W(0x38) = 0;
    RAY_F(0x34) = 1.0f;
    sight_step(PS2_PTR(RAY_W(0x20)), PS2_PTR(RAY_W(0x24)), 0, flat);
    if (0.1f > flat) {
        *(u32 *)(r + 0x18) |= 0x8000;
        return;
    }
    RAY[9] = (u8)func_002E49A0(RAY + 0x20);
    if (*(int *)((u8 *)PS2_PTR(RAY_W(0x28)) + 0x118) == 0x3C)
        func_002E41F0(RAY + 0x20, 3);
    if (RAY[9] != 0)
        func_002E41F0(RAY + 0x20, 0);
    if (func_001F2C60((u8 *)PS2_PTR(RAY_W(0x28))) != 0)
        func_002E4340(RAY + 0x20);
    if (RAY[0x38] != 0)
        *(u32 *)(r + 0x18) &= ~0x20u;
}

/* 0x001F2EF0, 0x258 bytes, matching. Whether anything stands on record `r`'s way (from, to, unit +8,
 * radius +0xC, range +0x10), with sight blocking looked for (SP 0x708 bit 1): a flat way under
 * 0.1 only tests the soft parts there (none: 0x8000); else the terrain (mode 3 for kind 0x3C:
 * flag 4 on a hit), the walls, the stage units and soft parts (a push checked by 0x001F2CE0),
 * and the area walls (flag 2). */
void func_001F2EF0(u8 *r)
{
    float flat;

    *(u32 *)(r + 0x18) = 0;
    *(float *)(r + 0x14) = 1.0f;
    sight_step(PS2_LOADP(u8 *, r), PS2_LOADP(u8 *, r + 4), 2, flat);
    if (0.1f > flat) {
        RAY[9] = (u8)func_002E49A0(r);
        if (RAY[9] != 0) {
            func_0020D260(r);
            if (*(u32 *)(r + 0x18) & 0x20)
                func_001F2CE0(r);
        }
        if (r[0x18] == 0)
            *(u32 *)(r + 0x18) |= 0x8000;
    } else {
        RAY[9] = (u8)func_002E49A0(r);
        if (*(int *)(PS2_LOADP(u8 *, r + 8) + 0x118) == 0x3C) {
            func_002E41F0(r, 3);
            if (r[0x18] != 0)
                *(u32 *)(r + 0x18) |= 4;
        }
        if (RAY[9] != 0) {
            func_002E41F0(r, 0);
            func_0020CFF0(r);
            func_0020D260(r);
            if (*(u32 *)(r + 0x18) & 0x20)
                func_001F2CE0(r);
        }
        if (func_001F2C60(PS2_LOADP(u8 *, r + 8)) != 0 && func_002E4340(r) != 0)
            *(u32 *)(r + 0x18) |= 2;
    }
}

/* The ground box of cell `c` (5000 units), grown by `k`, then whether a point is inside it. */
typedef struct {
    float lo[4], hi[4];
} CellBox;

/* 0x001F3700, 0x224 bytes, matching. Whether `pos` is within `radius` (x, z) of a blocked area cell
 * (0x00190590 kind 2): its own cell, else the ones right, below, left and above it. */
int func_001F3700(float radius, float *pos)
{
    u8 cell[2];
    float at[2];
    CellBox box __attribute__((aligned(16)));

    at[0] = pos[0];
    at[1] = pos[2];
    cell[0] = (int)at[0] / 5000;
    cell[1] = (int)at[1] / 5000;
    if (func_00190590(cell, 2) == 0) {
        cell[0]++;
        if (func_00190590(cell, 2) == 0) {
            cell[0]--;
            cell[1]++;
            if (func_00190590(cell, 2) == 0) {
                cell[0]--;
                cell[1]--;
                if (func_00190590(cell, 2) == 0) {
                    cell[0]++;
                    cell[1]--;
                    if (func_00190590(cell, 2) == 0)
                        return 0;
                }
            }
        }
    }
    box.lo[0] = 5000.0f * (float)(int)cell[0];
    box.lo[2] = 5000.0f * (float)(int)cell[1];
    box.hi[0] = 5000.0f + box.lo[0];
    box.hi[2] = 5000.0f + box.lo[2];
    box_grow(&box, &box, radius);
    return box.hi[0] > pos[0] && box.hi[2] > pos[2] && pos[0] > box.lo[0] && pos[2] > box.lo[2];
}

/* 0x001F4580, 0x24 bytes, matching. */
int func_001F4580(float *a, float *b)
{
    return func_001F3FC0(45.0f, a, b, 0);
}

/* 0x001F45B0, 0x24 bytes, matching. */
int func_001F45B0(float *a, float *b)
{
    return func_001F3FC0(145.0f, a, b, 3);
}

/* 0x001F4870, 0x28 bytes, matching. */
u8 func_001F4870(u32 k)
{
    u8 *t = (u8 *)PS2_PTR(SPAD_INT(0x70000B50));

    if (k == 0)
        return 0xF;
    k--;
    return t[k + 2];
}

/* 0x001F4FB0, 0x34 bytes, matching. Marks bit `b` of stage unit `a`. */
void func_001F4FB0(int a, int b)
{
    u32 v = (a << 1) + b;

    g_0045D410[v >> 3] |= 1 << (v & 7);
}

/* 0x001F4FF0, 0x30 bytes, matching. */
u32 func_001F4FF0(int a, int b)
{
    u32 v = (a << 1) + b;
    u8 *g = g_0045D410 + (v >> 3);

    return *g & (u8)(1 << (v & 7));
}

/* 0x001F5020, 0x40 bytes, matching. Clears them. */
void func_001F5020(void)
{
    int n = func_00196A10();

    func_001185B0(g_0045D410, (u32)((int)(((n * 2 + 7u) >> 3) + 0xF >> 4) << 4) >> 4);
}

/* 0x001F5060, 0x30 bytes, matching. */
int func_001F5060(int a, int b)
{
    return *(int *)(SPAD_PTR(0x700001DC) + b * 100 + a * 4);
}

/* 0x001F5090, 0x30 bytes, matching. */
void func_001F5090(int a, int b, int v)
{
    *(int *)(SPAD_PTR(0x700001DC) + b * 100 + a * 4) = v;
}

extern int g_00731604, g_00731608;
extern u8 g_0073164D[];

/* 0x001F0FC0, 0x94 bytes, matching. A troop's level: its record's for plain troops, else by the
 * difficulty. */
u8 func_001F0FC0(u8 *o)
{
    if ((*(u32 *)(o + 0x80) & 0x30) != 0) {
        switch (g_00669D60[0x21]) {
        case 0:
            return 7;
        case 1:
            return 7;
        case 2:
            return 5;
        case 3:
            return 4;
        case 4:
            return 3;
        }
        return 5;
    }
    return (PS2_LOADP(u8 *, (o + 8)))[0x1F];
}

/* 0x001F10D0, 0x70 bytes, matching. */
int func_001F10D0(char k)
{
    int r;

    switch ((u8)k) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 200;
        break;
    case 2:
        r = 300;
        break;
    case 3:
        r = 400;
        break;
    case 4:
        r = 200;
        break;
    default:
        r = 200;
        break;
    }
    return r;
}

/* 0x001F1140, 0x94 bytes, matching. */
int func_001F1140(char k, int b)
{
    switch ((u8)k) {
    case 0:
        return 1;
    case 1:
        return b != 0 ? 4 : 1;
    case 2:
        return 5;
    case 3:
        return 6;
    case 4:
        return b != 0 ? 4 : 2;
    }
    return 1;
}

/* 0x001F11E0, 0x9C bytes, matching. */
void func_001F11E0(u8 k, float *out)
{
    switch (k) {
    case 0:
        *out = 1.0f;
        break;
    case 1:
        *out = 3.0f;
        break;
    case 2:
        *out = 2.0f;
        break;
    case 3:
        *out = 1.5f;
        break;
    case 4:
        *out = 1.3f;
        break;
    case 5:
        *out = 0.8f;
        break;
    case 6:
        *out = 0.6f;
        break;
    default:
        *out = 1.0f;
        break;
    }
}

/* 0x001F1280, 0x74 bytes, matching. By the difficulty. */
int func_001F1280(void)
{
    int v;

    switch (g_00669D60[0x21]) {
    case 0:
        v = 0x1E;
        break;
    case 1:
        v = 0x14;
        break;
    case 2:
        v = 0xC;
        break;
    case 3:
        v = 9;
        break;
    case 4:
        v = 7;
        break;
    default:
        v = 0xC;
        break;
    }
    return v;
}

/* 0x001F2450, 0x6C bytes, matching. */
int func_001F2450(void)
{
    int r = 1;
    u32 f = *(u32 *)(g_00669D60 + 0x200);
    int on = 0;

    if ((f & 0x800000) == 0)
        ;
    else if (g_0073164D[0] != 0)
        on = 1;
    if (!on) {
        int ok = (f & 0x2000000) != 0;

        if (ok)
            ok = g_0073164D[0] != 0;
        if (!ok)
            r = 0;
    }
    return r;
}

/* 0x001F2A00, 0xC4 bytes, matching. Whether the duel's side in play has state 5 or 6. */
int func_001F2A00(void)
{
    switch (g_007315E0[0]) {
    case 2:
        return g_007315E0[10] == 5 || g_007315E0[10] == 6;
    case 3:
        return g_007315E0[9] == 5 || g_007315E0[9] == 6;
    case 4:
        return g_007315E0[10] == 5 || g_007315E0[10] == 6;
    }
    return 0;
}

/* ---- Troop targets, map cell counts and the duel state (parts of 0x001F02F0-0x001F2CDC). Troop
 * records are 0x88 bytes from 0x00693970; the map cells count the troops of each side in their
 * slots (+8) and their soldiers (+0xC). ---- */

#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;                   /* (small data) the map */
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#define g_0045D2F0_SET(v) (g_0045D2F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F0;
#define g_0045D2F0_a (*(ps2ptr *)&g_0045D2F0)
#define g_0045D2F0_SET(v) (g_0045D2F0 = (v))
#endif
extern int g_0045D2A8;
extern u8 g_00693970[];
extern u8 g_004295A0[][0xC], g_00429678[0xC], g_00429690[][0xC];
extern u8 g_00429488[], g_00429490[], g_004294A0[], g_004294B0[], g_004294D0[], g_004294F0[];
extern u8 g_00429520[], g_00429530[], g_00429540[], g_00429550[];
extern u8 g_004298D8[];
extern u8 g_005B4DF0[];
extern u8 g_0073164D[];
extern u8 g_00731730[], g_00731850[], g_00731970[], g_00731A90[], g_00731BB0[], g_00731CD0[];
extern u8 g_00731DF0[], g_00731F10[], g_00732030[];

#define GAME_FLAGS (*(u32 *)(g_00669D60 + 0x200))
/* The map cell record of cell coordinates `c` (0 outside the 32 x 32 map). */
static inline u8 *cell_of(u8 *c)
{
    u8 *m = g_0045D2F0;
    int x, y;

    if (c == 0 || (x = c[0]) < 0 || x >= 0x20 || (y = c[1]) < 0 || y >= 0x20)
        return 0;
    return PS2_LOADP(u8 *, PS2_LOADP(u8 *, m + 4) + (x + y * 0x20) * 4);
}
#define CELL(c) cell_of(c)
#define ALIVE(t) ((*(u32 *)((t) + 0x80) & 1) != 0 && (*(u32 *)((t) + 0x80) & 0x8C40002) == 0)
#define TROOP_INDEX(t) (((t) - g_00693970) / 0x88)
#define DUEL(i) g_007315E0[i]
#define DUELF(i) (((float *)g_007315E0)[i])
#define MAP_ID() (*(int *)(g_00669D60 + 0x58) == 2 ?                                        \
                  *(int *)(g_00669D60 + 0x74 + *(int *)(g_00669D60 + 0x238) % 5 * 4) :      \
                  *(int *)(g_00669D60 + 0x74))

int func_001F1B90(u8 *c);
void func_001F17D0(u8 *c, u32 k, u8 n);
void func_001F1870(u8 *c, u32 k, u32 n);
void func_00256300(int *d);
void func_001023B0(void (*f)(void));
int func_001F29E0(void);
int func_001F24C0(void);
void func_002E3D90(u8 *p);

/* ALIVE() as the original computes it (a flag kept in a register). */
static inline int alive_of(u8 *t)
{
    u32 f = *(u32 *)(t + 0x80);
    int ok = 0;

    if ((f & 1) == 0)
        goto done;
    if (!(f & 0x8C40002) == 0)
        goto done;
    ok = 1;
done:
    return ok;
}

/* 0x001F02F0, 0xE4 bytes, matching. Whether troop `t` can attack its target. */
int func_001F02F0(u8 *t)
{
    u8 *e;
    u16 c[2];

    if ((*(u32 *)(t + 0x84) & 1) == 0) {
        e = PS2_LOADP(u8 *, (t + 0x18));
        if ((e ? 1 : 0) != 0) {
            if (alive_of(e) && (*(u32 *)(e + 0x84) & 2) == 0 && e[0x7A] != 3 && t[0x79] != e[0x79]) {
                c[0] = *(u16 *)(e + 0x40);
                if (func_001F1B90((u8 *)c) == 0 && func_003498B0(t, e) != 0)
                    return 1;
            }
        }
    }
    return 0;
}

/* (an integer base keeps this read's address apart from the later ones, as in the original) */
#ifdef SW2E_PC
#define GOAL_BASE(t) (t)
#else
#define GOAL_BASE(t) ((int)(t))
#endif

/* 0x001F03E0, 0x140 bytes, matching. Whether troop `t` still has a goal (a place or a troop). */
int func_001F03E0(u8 *t)
{
    u8 *e;
    int ok;

    if ((*(float *)(GOAL_BASE(t) + 0x38) != 0.0f ? 1 : 0) != 0) {
        u8 c[2];

        c[0] = (int)*(float *)(t + 0x38) / 1000;
        c[1] = (int)*(float *)(t + 0x3C) / 1000;
        if (*(u16 *)c != *(u16 *)(t + 0x46))
            return 1;
        if (t[0x7A] == 3)
            return 1;
        *(int *)(t + 0x38) = 0;
        *(int *)(t + 0x3C) = 0;
        *(u32 *)(t + 0x84) |= 0x10;
    }
    e = PS2_LOADP(u8 *, (t + 0x1C));
    if (((e ? 1 : 0)) != 0) {
        u32 f = *(u32 *)(e + 0x80);

        ok = 0;
        if ((f & 1) != 0) {
            if ((!((f & 0x8C40002) ? 1 : 0)) != 0)
                ok = 1;
        }
        if (ok && e[0x7A] != 3)
            return 1;
        PS2_STOREP(u8 *, (t + 0x1C), 0);
        *(u32 *)(t + 0x84) |= 0x10;
    }
    return 0;
}

/* 0x001F0600, 0x358 bytes, matching. The stage's gates near `pos` (up to four pairs of cells into
 * `out`); whether there is one. */
int func_001F0600(u8 *pos, u8 *out)
{
    u32 j;
    u32 n;
    u32 cnt;
    int map;
    u8 *a;
    u8 *b;
    u8 *o;
    u8 cur[2];
    u8 c1[2];
    u8 c2[2];
    u8 p1[2];
    u8 p2[2];

    map = (*(int *)(g_00669D60 + 0x58) != 2 ? *(int *)(g_00669D60 + 0x74) : ((int *)(g_00669D60 + 0x74))[*(int *)(g_00669D60 + 0x238) % 5]);
    n = 6;
    switch (map) {
    case 1:
        a = g_00429488;
        b = g_00429490;
        n = 2;
        break;
    case 2:
        a = g_004294A0;
        b = g_004294B0;
        n = 3;
        break;
    case 3:
        a = g_004294D0;
        b = g_004294F0;
        break;
    case 5:
        n = 2;
        a = g_00429520;
        b = g_00429530;
        break;
    case 6:
        n = 2;
        a = g_00429540;
        b = g_00429550;
        break;
    default:
        return 0;
    }
    cur[0] = pos[0] / 5;
    cur[1] = pos[1] / 5;
    cnt = 0;
    for (j = 0; j < n; j++) {
        p1[0] = a[0];
        p1[1] = a[1];
        p2[0] = a[2];
        p2[1] = a[3];
        c1[0] = p1[0] / 5;
        c1[1] = p1[1] / 5;
        c2[0] = p2[0] / 5;
        c2[1] = p2[1] / 5;
        if (((u16)func_0018F6F0((u16 *)cur, (u16 *)c1, 0) < 4 && func_0018C420(pos, p1) <= 5)
            || ((u16)func_0018F6F0((u16 *)cur, (u16 *)c2, 0) < 4 && func_0018C420(pos, p2) <= 5)) {
            o = out + cnt * 2;
            o[0] = b[0];
            o[1] = b[1];
            o[2] = b[2];
            o[3] = b[3];
            o[4] = b[4];
            o[5] = b[5];
            o[6] = b[6];
            o[7] = b[7];
            cnt += 4;
            if (cnt >= 8)
                break;
        }
        a += 4;
        b += 8;
    }
    for (; cnt < 8; cnt++) {
        out[cnt * 2] = 0;
        out[cnt * 2 + 1] = 0;
    }
    return cnt != 0;
}

/* 0x001F1370, 0x100 bytes, matching. Troop `t`'s three view distances. */
void func_001F1370(u8 *t, int k, u32 *out)
{
    float *s;
    float *o = (float *)out;

    if ((*(u32 *)(t + 0xB8) & 0x2000) != 0) {
        u32 f = *(u32 *)(PS2_LOADP(u8 *, (t + 0x68)) + 0x28);
        int i;

        if ((f & 4) != 0)
            i = 0;
        else if ((f & 8) != 0)
            i = 1;
        else if ((f & 0x10) != 0)
            i = 2;
        else if ((f & 0x20) != 0)
            i = 3;
        else if ((f & 0x40) != 0)
            i = 4;
        else if ((f & 0x80) != 0)
            i = 5;
        else
            i = 0;
        s = (float *)g_00429690[i];
    } else if (k != 0) {
        s = (float *)g_00429678;
    } else {
        s = (float *)g_004295A0[(PS2_LOADP(u8 *, (t + 0x68)))[0x1C]];
    }
    o[0] = s[0];
    o[1] = s[1];
    o[2] = s[2];
}

/* 0x001F1470, 0x70 bytes, matching. Their squares (`add`: 300 farther). */
void func_001F1470(u8 *t, int k, int add, float *out)
{
    u32 j;

    func_001F1370(t, k, (u32 *)out);
    for (j = 0; j < 3; j++, out++) {
        if (add != 0)
            *out += 300.0f;
        *out = *out * *out;
    }
}

extern u8 g_0043E740[][20][15], g_00441890[][20][15];   /* troop chance tables (by kind, level) */

/* 0x001F14E0, 0xC8 bytes, matching. Troop `t`'s chance row (column 4 for officers' troops, else its kind). */
u8 *func_001F14E0(u8 *t)
{
    u32 r, k;

    if ((*(u32 *)(t + 0xB8) & 0x10) != 0 && (GAME_FLAGS & 8) != 0) {
        k = (*(int *)(t + 0xC) != 0 ? 1 : 0);
        r = t[0x7B];
        k = (u8)(k != 0 ? 4 : t[0x7A]);
        return g_00441890[k][r];
    }
    k = (*(int *)(t + 0xC) != 0 ? 1 : 0);
    r = t[0x7B];
    k = (u8)(k != 0 ? 4 : t[0x7A]);
    return g_0043E740[k][r];
}

static inline void cell_add(u8 *cell, const u8 *block)
{
    cell[0] += (u8)(block[0] * 5);
    cell[1] += (u8)(block[1] * 5);
}

/* 0x001F1640, 0x128 bytes, matching. A free cell of the 5x5 block `c`, from a random one. */
void func_001F1640(u8 *c, short *out)
{
    union {
        u8 c[2];
        u16 both;
    } v;
    u32 j, r;
    int taken;

    r = RANDOM() % 25;
    for (j = 0; j < 25; j++) {
        v.c[0] = r % 5;
        v.c[1] = r / 5;
        cell_add(v.c, c);
        taken = !func_0018C160(v.c);
        if (!taken) {
            *(u16 *)out = v.both;
            return;
        }
        r = (r + 1) % 25;
    }
    *(u16 *)out = v.both;
}

/* 0x001F17D0, 0x94 bytes, matching. Removes `n` soldiers of side slot `k` from cell `c`. */
void func_001F17D0(u8 *c, u32 k, u8 n)
{
    u8 *r = CELL(c);

    if (r != 0) {
        int v, m = n & 0xFF;
        u8 *e = r + (k & 0xFF);

        v = e[0xC];
        if (v >= m)
            e[0xC] = v - m;
        else
            e[0xC] = 0;
    }
}

/* 0x001F1870, 0x98 bytes, matching. Adds them. */
void func_001F1870(u8 *c, u32 k, u32 n)
{
    u8 *r = CELL(c);

    if (r != 0) {
        int v;

        r += k & 0xFF;
        v = r[0xC] + (n & 0xFF);
        r[0xC] = v < 0xFF ? v : 0xFF;
    }
}

/* 0x001F1910, 0x118 bytes, matching. Troop `t` leaves its cell. */
void func_001F1910(u8 *t)
{
    u8 c[2], *r, *g;
    u8 k;

    if ((*(u32 *)(t + 0x80) & 0x1B0) != 0)
        return;
    *(u16 *)c = *(u16 *)(t + 0x40);
    r = CELL(c);
    if (r == 0)
        return;
    k = t[0x79];
    r += k;
    if (r[8] > 0)
        r[8]--;
    func_001F17D0(c, k, t[0x74] + 1);
    if (func_0034A630(t) == 0)
        return;
    g = func_0034ECA0(c);
    if (g == 0)
        return;
    func_0034F030(g, TROOP_INDEX(t));
}

/* 0x001F1A30, 0x154 bytes, matching. Troop `t` enters its cell. */
void func_001F1A30(u8 *t)
{
    u8 c[2], *r, *g;
    u8 k;

    if (!alive_of(t))
        return;
    if ((*(u32 *)(t + 0x80) & 0x1B0) != 0)
        return;
    *(u16 *)c = *(u16 *)(t + 0x40);
    r = CELL(c);
    if (r == 0)
        return;
    k = t[0x79];
    r += k;
    if (r[8] < 0xFF)
        r[8]++;
    func_001F1870(c, k, (u8)(t[0x74] + 1));
    if (func_0034A630(t) == 0)
        return;
    g = func_0034ECA0(c);
    if (g == 0)
        return;
    func_0034EFA0(g, TROOP_INDEX(t));
}

/* 0x001F1B90, 0x64 bytes, matching. Whether `c` is outside the map. */
int func_001F1B90(u8 *c)
{
    return CELL(c) == 0;
}

/* 0x001F1C00, 0x68 bytes, matching. Side slot `k`'s troop count in cell `c`. */
u32 func_001F1C00(u8 *c, u32 k)
{
    u8 *e = CELL(c);

#ifdef SW2E_PC
    if (e == 0)
        return 0;                        /* (the original reads PS2 address 8 + k then) */
#endif
    return e[(k & 0xFF) + 8];
}

#define DUEL_BUFFERS() do {                                             \
    func_001CB810(g_00731730, 0x30);                                    \
    func_001CB810(g_00731850, 0x30);                                    \
    func_001CB810(g_00731970, 0x30);                                    \
    func_001CB810(g_00731A90, 0x30);                                    \
    func_001CB810(g_00731CD0, 0x30);                                    \
    func_001CB810(g_00731DF0, 0x30);                                    \
    func_001CB810(g_00731F10, 0x30);                                    \
    func_001CB810(g_00732030, 0x30);                                    \
    func_001CB810(g_00731BB0, 0x30);                                    \
} while (0)

/* 0x001F1C70, 0xE0 bytes, matching. Loads the duel's file. */
void func_001F1C70(void)
{
    g_00731628_SET(func_001026D0(1, 0xC07, 0, 1, 0, 0, (const char *)(g_004298D8), 0xC));
    DUEL_BUFFERS();
    DUEL(0) = 5;
}

/* 0x001F1D50, 0x134 bytes, matching. Resets the duel state. */
void func_001F1D50(void)
{
    DUEL(0) = 5;
    DUEL(1) = 4;
    DUEL(2) = 0;
    DUEL(7) = 0;
    DUEL(8) = 0;
    DUEL(3) = 0;
    DUEL(9) = 0;
    DUEL(14) = 0;
    DUEL(4) = 0;
    DUEL(10) = 0;
    DUEL(15) = 0;
    DUEL(5) = 0;
    DUEL(11) = 0;
    DUEL(16) = 0;
    DUEL(6) = 0;
    DUEL(12) = 0;
    DUEL(17) = 0;
    DUEL_BUFFERS();
}

/* 0x001F1EC0, 0x220 bytes. Starts a duel of kind `kind` between `n` actors. */
void func_001F1EC0(u32 *actors, u32 n, int kind)
{
    u32 j = 0;

    DUEL(0) = kind;
    if (n != 0) {
        for (; j < n; j++)
            DUEL(14 + j) = actors[j];
    }
    for (; j < 4; j++)
        DUEL(14 + j) = 0;
    g_0073164C[0] = 0;
    if (DUEL(0) == 0)
        func_002554B0((unsigned char *)(g_007315E0));
    else if (DUEL(0) == 1)
        func_00255D00((unsigned char *)(g_007315E0));
    else if (DUEL(0) == 2)
        func_00256310((unsigned char *)(g_007315E0));
    else if (DUEL(0) == 3)
        func_00258920((unsigned char *)(g_007315E0));
    else if (DUEL(0) == 4)
        func_00259400((unsigned char *)(g_007315E0));
    g_0045D2A8 = 0;
    func_00254030();
    func_0035D9E0();
    func_001023B0((void (*)(void))PS2_FUNC(0x1F23A0));
}

/* 0x001F20E0, 0x50 bytes, matching. */
#pragma push
#pragma optimize_for_size on
void func_001F20E0(u32 a, int kind)
{
    u32 t;
    u8 *p = (u8 *)&t;
    u32 n = 4;

    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
    t = a;
    func_001F1EC0(&t, 1, kind);
}
#pragma pop

/* 0x001F2130, 0x108 bytes, matching. Ends the duel. */
void func_001F2130(void)
{
    if (DUEL(0) == 0)
        func_002555D0(PS2_ADDR(g_007315E0));
    else if (DUEL(0) == 1)
        func_00255E00(PS2_ADDR(g_007315E0));
    else if (DUEL(0) == 2)
        func_00256580((unsigned char *)(g_007315E0));
    else if (DUEL(0) == 3)
        func_00258A40(PS2_ADDR(g_007315E0));
    else if (DUEL(0) == 4)
        func_00259670(PS2_ADDR(g_007315E0));
    g_0073164D[0] = 0;
    DUEL(9) = 0;
    DUEL(10) = 0;
    DUEL(11) = 0;
    DUEL(12) = 0;
    DUEL(0) = 5;
    GAME_FLAGS &= ~0x200;
#ifdef SW2E_PC
    func_001023B0((void (*)(void))PS2_FUNC(0x1C9390));
#else
    func_001023B0(func_001C9390);
#endif
}

typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} SB8_1F2240;

#ifdef SW2E_PC
#define DF_DT DUELF(2)
#define DF_T3 DUELF(3)
#define DF_T4 DUELF(4)
#define DF_T5 DUELF(5)
#define DF_T6 DUELF(6)
#define DF_T7 DUELF(7)
#define DF_T8 DUELF(8)
#else
/* The duel's float fields as the original addresses them (one symbol each). */
extern float g_007315E8[], g_007315EC[], g_007315F0[], g_007315F4[], g_007315F8[], g_007315FC[],
    g_00731600[];
#define DF_DT g_007315E8[0]
#define DF_T3 g_007315EC[0]
#define DF_T4 g_007315F0[0]
#define DF_T5 g_007315F4[0]
#define DF_T6 g_007315F8[0]
#define DF_T7 g_007315FC[0]
#define DF_T8 g_00731600[0]
#endif

/* 0x001F2240, 0x160 bytes. The duel's frame; whether it goes on. */
int func_001F2240(float dt)
{
    DF_DT = dt;
    if (DUEL(0) == 0)
        func_00255620((u8 *)g_007315E0);
    else if (DUEL(0) == 1)
        func_00255EA0((u8 *)g_007315E0);
    else if (DUEL(0) == 2)
        func_00256620((u8 *)g_007315E0);
    else if (DUEL(0) == 3)
        func_00258AC0((u8 *)g_007315E0);
    else if (DUEL(0) == 4)
        func_00259740((u8 *)g_007315E0);
    ((SB8_1F2240 *)g_005B4DF0)->f1 = 1;
    DF_T7 += DF_DT;
    DF_T4 += DF_DT;
    DF_T3 += DF_DT;
    DF_T5 += DF_DT;
    DF_T6 += DF_DT;
    return !(DF_T8 <= DF_T7);
}

/* 0x001F23A0, 0xB0 bytes, matching. Draws the duel. */
void func_001F23A0(void)
{
    if (DUEL(0) == 0)
        func_00255B00((u8 *)g_007315E0);
    else if (DUEL(0) == 1)
        func_00256300(g_007315E0);
    else if (DUEL(0) == 2)
        func_002577C0((u8 *)g_007315E0);
    else if (DUEL(0) == 3)
        func_00259230(g_007315E0);
    else if (DUEL(0) == 4)
        func_0025A550(g_007315E0);
}

/* Whether the duel's state +0x24 (kind 3) or +0x28 (kinds 2 and 4) is 5 or 6; 0 for other kinds. */
static inline int duel_hit_state(void)
{
    int r;

    switch (DUEL(0)) {
    case 2:
        r = DUEL(10) == 5 || DUEL(10) == 6;
        break;
    case 3:
        r = DUEL(9) == 5 || DUEL(9) == 6;
        break;
    case 4:
        r = DUEL(10) == 5 || DUEL(10) == 6;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

/* 0x001F24C0, 0x1B8 bytes, matching. */
int func_001F24C0(void)
{
    int r;

    switch (DUEL(0)) {
    case 2:
        r = duel_hit_state();
        break;
    case 3:
        r = (u32)DUEL(9) < 7;
        break;
    case 4:
        r = duel_hit_state();
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

/* 0x001F2680, 0x144 bytes, matching. Whether actor `a` still takes part. */
int func_001F2680(int a)
{
    u8 m;
    u32 j;
    int *p;

    switch (DUEL(0)) {
    case 2: {
        int r = (u32)DUEL(9) < 5;

        if (r)
            r = DUEL(10) == 8;
        return r;
    }
    case 3:
        if ((u32)DUEL(9) < 5) {
            m = g_0073164C[0];
            p = &DUEL(1);
            for (j = 1; j < 4; j++, p++) {
                if (p[14] != 0 && p[14] == a && (m & 1 << j) == 0)
                    return 1;
            }
        }
        break;
    case 4:
        if ((u32)DUEL(9) < 5) {
            u8 m2 = g_0073164C[0];
            int *q = &DUEL(1);
            u32 k;

            for (k = 1; k < 4; k++, q++) {
                if (q[14] != 0 && q[14] == a && (m2 & 1 << k) == 0)
                    return 1;
            }
        }
        break;
    }
    return 0;
}

/* 0x001F2880, 0x158 bytes. */
int func_001F2880(u32 side)
{
    u32 s;
    int r;

    if (side != ((u8 *)PS2_PTR(DUEL(14)))[0x14E])
        s = 1;
    else
        s = 0;

    switch (DUEL(0)) {
    case 2:
        r = (u32)DUEL(9) >= 6;
        if (!r)
            r = 0.0f < DUELF(0x2C + s * 12);
        break;
    case 3:
        r = (u32)DUEL(9) >= 6;
        if (!r)
            r = 0.0f < DUELF(0x2C + s * 12);
        break;
    case 4:
        r = (u32)DUEL(9) >= 6;
        if (!r)
            r = 0.0f < DUELF(0x2C + s * 12);
        break;
    default:
        r = 1;
        break;
    }
    return r;
}

/* 0x001F2AF0, 0x7C bytes, matching. */
int func_001F2AF0(void)
{
    int r = 0;

    if ((GAME_FLAGS & 0x800000) != 0 && func_001F29E0() != 0 && func_001F24C0() != 0) {
        r = DUEL(15);
        if (r != 0 && ((u8 *)PS2_PTR(r))[0x14E] == 0)
            r = DUEL(14);
    }
    return r;
}

/* 0x001F2B70, 0x3C bytes, matching. */
float func_001F2B70(u8 *u)
{
    float a = func_002E38D0((float *)u), b = func_00209E00((float *)(u));

    return f_min(a, b);
}

/* 0x001F2BB0, 0x3C bytes, matching. */
float func_001F2BB0(u8 *u)
{
    float a = func_002E38D0((float *)u), b = func_0020A2F0(PS2_ADDR(u));

    return f_min(a, b);
}

/* 0x0029DEF0, 0x30 bytes, matching. The ground's height under `pos`: with the stage units' tops (`top`
 * 1: 0x001F2B70, else 0x001F2BB0; each the lower of two heights). */
float func_0029DEF0(float *pos, int top)
{
    if (top != 0)
        return func_001F2B70((u8 *)pos);
    return func_001F2BB0((u8 *)pos);
}

/* 0x001F2BF0, 0x6C bytes, matching. Sets search `p` up (kind 0xC, all sides): the zero vector at +0x10 and
 * the one at SP 0x130 at +0x30, prepared by 0x002E3D90, then run by 0x002098E0. */
void func_001F2BF0(u8 *p)
{
    p[4] = 0xC;
    p[5] = 0xFF;
    v4_copy(p + 0x10, PS2_PTR(0x700000C0));
    v4_copy(p + 0x30, PS2_PTR(0x70000130));
    func_002E3D90(p);
    *(float *)(p + 0x14) = *(float *)(p + 0x10);
    func_002098E0(PS2_ADDR(p));
}

/* 0x001F2C60, 0x80 bytes, matching. */
int func_001F2C60(u8 *u)
{
    if (u == 0)
        return 0;
    if (*(int *)(u + 0x118) == 0x3C) {
        u8 *w = PS2_LOADP(u8 *, (u + 0x28C));

        if (w == 0)
            return 1;
        if (w[0x14E] >= 2)
            return 0;
    } else if (u[0x185] == 0x17 && u[0x14E] >= 2) {
        return 0;
    }
    return 1;
}
