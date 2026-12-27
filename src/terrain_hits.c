/*
 * terrain_hits.c - a moving sphere against the terrain's walls (0x002E1EF0-0x002E4AC4): the
 * cells a step crosses, then each cell's walls (straight, diagonal) and corners by the cell's
 * wall bits. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly; VU0 code read with tools/vu0_c.py). Unknown functions and globals keep neutral
 * names (func_/g_ + address).
 *
 * The test record (0x70000720 for the walks of 0x001F3930 / 0x001F3FC0, or a caller's own):
 *   +0x00 from, +0x04 to (addresses of 4-float points), +0x08 who, +0x0C radius, +0x10 range,
 *   +0x14 the nearest hit so far (0-1 along the step), +0x18 flags (bit 0 hit, 0x4000 started
 *   inside a wall), +0x20 the hit point, +0x30 the wall's normal.
 * The scratchpad around it: +0x6E0 the step (to - from), +0x6F0 its unit vector, +0x700 its
 * length, +0x709 the cells listed, +0x710 / +0x714 a cell's size (x, z), +0x718 / +0x71C the
 * current cell's corners and its box grown by the radius (addresses into the cell list).
 */

#define SW2E_FILE_TERRAIN_HITS_C
#ifndef SW2E_PC
/* The original's order of the parameters (the value last). */
#define SW2E_OWN_PROTO_func_001FBE60
int func_001FBE60(unsigned int u, float v);
#define func_001FBE60(v, u) func_001FBE60(u, v)
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00669D60[];                  /* the settings */
extern u8 g_0079FE10[16][0x50];          /* the cells a step crosses */
extern float g_00442CA0[8][4];           /* the eight wall normals (+x, +z, -x, -z, then diagonals) */
extern float g_00442D50[4];              /* a cell's size (500, 0, 500) */
extern u8 g_00442D60[];                  /* the corners' wall bits */
#ifdef SW2E_PC
extern u32 g_00442D20[8], g_00442D40[4];          /* the wall and corner tests (code addresses) */
#define WALL_TEST(i, r) (((int (*)(u8 *))PS2_FUNC(g_00442D20[i]))(r))
#define CORNER_TEST(i, r) (((int (*)(u8 *))PS2_FUNC(g_00442D40[i]))(r))
#else
extern int (*const g_00442D20[8])(u8 *);          /* the wall and corner tests */
extern int (*const g_00442D40[4])(u8 *);
#define WALL_TEST(i, r) (g_00442D20[i](r))
#define CORNER_TEST(i, r) (g_00442D40[i](r))
#endif

#define SP(o) ((u8 *)PS2_PTR(0x70000000 + (o)))
#define SPF(o) (*(float *)SP(o))
#define STEP ((float *)SP(0x6E0))
#define STEP_LEN SPF(0x700)
#define CELL_COUNT (*SP(0x709))
#define CELL_LO ((float *)PS2_PTR(*(u32 *)SP(0x718)))      /* the cell's corners: lo +0, hi +0x10 */
#define BOX ((float *)PS2_PTR(*(u32 *)SP(0x71C)))          /* the grown box: lo +0, hi +0x10 */

#define R_FROM(r) ((float *)PS2_PTR(*(u32 *)(r)))
#define R_TO(r) ((float *)PS2_PTR(*(u32 *)((r) + 4)))
#define R_RADIUS(r) (*(float *)((r) + 0xC))
#define R_NEAR(r) (*(float *)((r) + 0x14))
#define R_FLAGS(r) (*(u32 *)((r) + 0x18))
#define R_POINT(r) ((float *)((r) + 0x20))
#define R_NORMAL(r) ((float *)((r) + 0x30))

/* A hit at `t` along the step: the record's nearest hit, its point (pulled back 0.2 units, kept
 * within the step's x and z) and the wall's normal `n`. */
#define TAKE_HIT(r, t, n) \
    R_FLAGS(r) &= ~6; \
    R_FLAGS(r) |= 1; \
    v4_copy(R_NORMAL(r), n); \
    t = t - 0.2f / STEP_LEN; \
    if (0.0f < t) { \
        t = f_min(t, 1.0f); \
        R_NEAR(r) = t; \
        v3_lerp(R_POINT(r), R_TO(r), R_FROM(r), t); \
        a = R_TO(r)[0]; \
        b = R_FROM(r)[0]; \
        lo = f_min(a, b); \
        hi = f_max(a, b); \
        R_POINT(r)[0] = f_min(f_max(R_POINT(r)[0], lo), hi); \
        a = R_TO(r)[2]; \
        b = R_FROM(r)[2]; \
        lo = f_min(a, b); \
        hi = f_max(a, b); \
        R_POINT(r)[2] = f_min(f_max(R_POINT(r)[2], lo), hi); \
    } else { \
        R_NEAR(r) = 0.0f; \
        from = R_FROM(r); \
        v4_copy(R_POINT(r), from); \
    }

/* The straight walls: across x or z, on the high side of the grown box (met going down the
 * axis) or its low side, spanning the cell along the other axis. 1 = the nearest hit so far. */

/* 0x002E1EF0, 0x244 bytes, matching. The straight wall across x on the high side (met going down x). */
int func_002E1EF0(u8 *r)
{
    float d, u, t, a, b, lo, hi;
    float *from;

    if (0.0f <= STEP[0])
        return 0;
    d = BOX[4] - R_FROM(r)[0];
    u = (CELL_LO[2] - 0.1f) - R_FROM(r)[2];
    if (!(STEP[0] - 0.1f <= d))
        return 0;
    t = d / STEP[0];
    u = (STEP[2] * t - u) / SPF(0x714);
    if (!(0.0f <= u) || 1.0f < u)
        return 0;
    if (0.1f < d) {
        R_FLAGS(r) |= 0x4000;
        return 0;
    }
    if (!(1.0f <= R_NEAR(r) || t <= R_NEAR(r)))
        return 0;
    TAKE_HIT(r, t, g_00442CA0[0]);
    t = R_POINT(r)[0];
    R_POINT(r)[0] = f_max(t, 0.05f + BOX[4]);
    return 1;
}

/* 0x002E2140, 0x254 bytes, matching. The wall across x on the low side. */
int func_002E2140(u8 *r)
{
    float d, u, t, a, b, lo, hi;
    float *from;

    if (!(0.0f < STEP[0]))
        return 0;
    d = BOX[0] - R_FROM(r)[0];
    u = (CELL_LO[2] - 0.1f) - R_FROM(r)[2];
    if (0.1f + STEP[0] < d)
        return 0;
    t = d / STEP[0];
    u = (STEP[2] * t - u) / SPF(0x714);
    if (!(0.0f <= u) || 1.0f < u)
        return 0;
    if (!(-0.1f <= d)) {
        R_FLAGS(r) |= 0x4000;
        return 0;
    }
    if (!(1.0f <= R_NEAR(r) || t <= R_NEAR(r)))
        return 0;
    TAKE_HIT(r, t, g_00442CA0[2]);
    t = R_POINT(r)[0];
    R_POINT(r)[0] = f_min(t, BOX[0] - 0.05f);
    return 1;
}

/* 0x002E23A0, 0x254 bytes, matching. The wall across z on the low side. */
int func_002E23A0(u8 *r)
{
    float d, u, t, a, b, lo, hi;
    float *from;

    if (!(0.0f < STEP[2]))
        return 0;
    u = (CELL_LO[0] - 0.1f) - R_FROM(r)[0];
    d = BOX[2] - R_FROM(r)[2];
    if (0.1f + STEP[2] < d)
        return 0;
    t = d / STEP[2];
    u = (STEP[0] * t - u) / SPF(0x710);
    if (!(0.0f <= u) || 1.0f < u)
        return 0;
    if (!(-0.1f <= d)) {
        R_FLAGS(r) |= 0x4000;
        return 0;
    }
    if (!(1.0f <= R_NEAR(r) || t <= R_NEAR(r)))
        return 0;
    TAKE_HIT(r, t, g_00442CA0[3]);
    t = R_POINT(r)[2];
    R_POINT(r)[2] = f_min(t, BOX[2] - 0.05f);
    return 1;
}

/* 0x002E2600, 0x244 bytes, matching. The wall across z on the high side. */
int func_002E2600(u8 *r)
{
    float d, u, t, a, b, lo, hi;
    float *from;

    if (0.0f <= STEP[2])
        return 0;
    u = (CELL_LO[0] - 0.1f) - R_FROM(r)[0];
    d = BOX[6] - R_FROM(r)[2];
    if (!(STEP[2] - 0.1f <= d))
        return 0;
    t = d / STEP[2];
    u = (STEP[0] * t - u) / SPF(0x710);
    if (!(0.0f <= u) || 1.0f < u)
        return 0;
    if (0.1f < d) {
        R_FLAGS(r) |= 0x4000;
        return 0;
    }
    if (!(1.0f <= R_NEAR(r) || t <= R_NEAR(r)))
        return 0;
    TAKE_HIT(r, t, g_00442CA0[1]);
    t = R_POINT(r)[2];
    R_POINT(r)[2] = f_max(t, 0.05f + BOX[6]);
    return 1;
}

#define FX (R_FROM(r)[0])
#define FZ (R_FROM(r)[2])
#define DX (STEP[0])
#define DZ (STEP[2])

/* How long a diagonal wall is (times the square root of 2): the cell's size plus the radius. */
static inline float diag_span(const u8 *r)
{
    float size = SPF(0x710);

    return size + R_RADIUS(r);
}

/* A slanted wall or corner: approach speed `s`, offsets `f8` / `f6` of the start from it, their
 * sum `f9`, and the span limit `span`. */
#define SLANT(r, s, f8, f6, f9, span, n) \
    t = f9 / s; \
    if (1.0f < t) \
        return 0; \
    c = (STEP[2] * f8 + 0.0f) - STEP[0] * f6; \
    if (!(0.0f <= c) || span < c) \
        return 0; \
    if (!(-0.2f <= f9)) { \
        R_FLAGS(r) |= 0x4000; \
        return 0; \
    } \
    if (!(t <= R_NEAR(r))) \
        return 0; \
    TAKE_HIT(r, t, n); \
    return 1

/* 0x002E2850 / 0x002E2A70 / 0x002E2C90 / 0x002E2EB0: the diagonal walls. */
/* 0x002E2850, 0x21C bytes, matching. The first diagonal wall (normal 0x442CE0). */
int func_002E2850(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = -DX - DZ;
    if (!(0.0f < s))
        return 0;
    x = (FX - BOX[4]) - 0.1f;
    z = (FZ - CELL_LO[2]) + 0.1f;
    sum = x + z;
    SLANT(r, s, x, z, sum, s * diag_span(r), g_00442CA0[4]);
}

/* 0x002E2A70, 0x218 bytes, matching. */
int func_002E2A70(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = DX - DZ;
    if (!(0.0f < s))
        return 0;
    x = (FX - CELL_LO[4]) - 0.1f;
    z = (FZ - BOX[6]) - 0.1f;
    sum = z - x;
    SLANT(r, s, x, z, sum, s * diag_span(r), g_00442CA0[5]);
}

/* 0x002E2C90, 0x21C bytes, matching. */
int func_002E2C90(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = DX + DZ;
    if (!(0.0f < s))
        return 0;
    x = (FX - BOX[0]) + 0.1f;
    z = (FZ - CELL_LO[6]) - 0.1f;
    sum = -x - z;
    SLANT(r, s, x, z, sum, s * diag_span(r), g_00442CA0[6]);
}

/* 0x002E2EB0, 0x218 bytes, matching. */
int func_002E2EB0(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = DZ - DX;
    if (!(0.0f < s))
        return 0;
    x = (FX - CELL_LO[0]) + 0.1f;
    z = (FZ - BOX[2]) + 0.1f;
    sum = x - z;
    SLANT(r, s, x, z, sum, s * diag_span(r), g_00442CA0[7]);
}

/* 0x002E30D0 / 0x002E32D0 / 0x002E34D0 / 0x002E36D0: the corners between two walls. */
/* 0x002E30D0, 0x200 bytes, matching. The first corner between two walls (normal 0x442CE0). */
int func_002E30D0(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = -DX - DZ;
    if (!(0.0f < s))
        return 0;
    x = FX - BOX[4];
    z = FZ - CELL_LO[6];
    sum = x + z;
    SLANT(r, s, x, z, sum, R_RADIUS(r) * s, g_00442CA0[4]);
}

/* 0x002E32D0, 0x1FC bytes, matching. The second corner between two walls (normal 0x442CF0). */
int func_002E32D0(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = DX - DZ;
    if (!(0.0f < s))
        return 0;
    x = FX - CELL_LO[0];
    z = FZ - BOX[6];
    sum = z - x;
    SLANT(r, s, x, z, sum, R_RADIUS(r) * s, g_00442CA0[5]);
}

/* 0x002E34D0, 0x200 bytes, matching. */
int func_002E34D0(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = DX + DZ;
    if (!(0.0f < s))
        return 0;
    x = FX - BOX[0];
    z = FZ - CELL_LO[2];
    sum = -x - z;
    SLANT(r, s, x, z, sum, R_RADIUS(r) * s, g_00442CA0[6]);
}

/* 0x002E36D0, 0x1FC bytes, matching. */
int func_002E36D0(u8 *r)
{
    float s, x, z, sum, t, c, a, b, lo, hi;
    float *from;

    s = DZ - DX;
    if (!(0.0f < s))
        return 0;
    x = FX - CELL_LO[4];
    z = FZ - BOX[2];
    sum = x - z;
    SLANT(r, s, x, z, sum, R_RADIUS(r) * s, g_00442CA0[7]);
}

/* 0x002E41F0, 0x14C bytes, matching. Tests record `r` against each listed cell: its walls by the bits of
 * byte 8 + `mode` (0x00442D20 by bit), then its corners (0x00442D40, when both walls' bits are
 * set). */
void func_002E41F0(u8 *r, int mode)
{
    u8 k;
    int i;
    int bits;
    u8 *c;

    SPF(0x714) = 500.2f;
    SPF(0x710) = 500.2f;
    for (c = g_0079FE10[0], k = 0; k < CELL_COUNT; k++, c += 0x50) {
        *(u32 *)SP(0x718) = PS2_ADDR(c + 0x10);
        *(u32 *)SP(0x71C) = PS2_ADDR(c + 0x30);
        for (i = 0; i < 8; i++) {
            bits = (mode + c)[8];
            if ((bits & 1 << i) != 0)
                WALL_TEST(i, r);
        }
        for (i = 0; i < 4; i++) {
            if (g_00442D60[i] == (g_00442D60[i] & (mode + c)[8]))
                CORNER_TEST(i, r);
        }
    }
}

/* The far corner of the cell at `lo`: `size` further. */
#ifndef SW2E_PC
static inline void cell_far(const float *size, const float *lo, float *hi)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(lo)
        lqc2 vf2, 0(size)
        vadd.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(hi)
        .set reorder
    }
}
#else
#define cell_far(size, lo, hi) v4_add(hi, lo, size)
#endif

/* Cell `c` (x, z) of the list: its corners at +0x10 / +0x20 (500 units wide), its box grown by
 * `radius` along x and z at +0x30 / +0x40. */
#define CELL_BOX(c, p, x, z, radius) \
    v4_scale((float *)((c) + 0x10), p, 500.0f); \
    cell_far(g_00442D50, (float *)((c) + 0x10), (float *)((c) + 0x20)); \
    box_grow((float *)((c) + 0x30), (float *)((c) + 0x10), radius)

/* 0x002E45B0, 0x1F8 bytes, matching. Lists the terrain grid's cells with walls in `box` (x0, x1, z0, z1):
 * their count (0x10 at most). */
u32 func_002E45B0(float radius, int *box)
{
    float p[4];
    u8 *c;
    u8 *e;
    int x;
    int z;
    u32 n = 0;

    for (z = box[2]; z <= box[3]; z++) {
        for (x = box[0]; x <= box[1]; x++) {
            if (func_001942E0(x, z) == 0)
                continue;
            e = func_00194450(x, z);
            if (*(u32 *)(e + 0x10) == 0 && e[0xF] == 0)
                continue;
            if ((u8)n == 0x10)
                return 0x10;
            c = g_0079FE10[(u8)n];
            n = (u8)(n + 1);
            c[0] = x;
            c[1] = z;
            c[8] = e[0x10];
            c[9] = e[0x11];
            c[10] = e[0x12];
            c[11] = e[0xF];
            *(u32 *)(c + 4) = *(u32 *)e;
            c[2] = e[0x13];
            p[0] = (float)x;
            p[1] = 0.0f;
            p[2] = (float)z;
            p[3] = 1.0f;
            CELL_BOX(c, p, x, z, radius);
        }
    }
    return n;
}

/* 0x002E47B0, 0x1EC bytes, matching. The same for height area `area`'s cells. */
u32 func_002E47B0(float radius, int *box, int area)
{
    float p[4];
    u8 *c;
    u8 *e;
    int x;
    int z;
    u32 n = 0;

    for (z = box[2]; z <= box[3]; z++) {
        for (x = box[0]; x <= box[1]; x++) {
            e = func_00194480(area, x, z);
            if (e == 0 || *(u32 *)(e + 8) == 0)
                continue;
            if ((u8)n == 0x10)
                return 0x10;
            c = g_0079FE10[(u8)n];
            n = (u8)(n + 1);
            c[0] = x;
            c[1] = z;
            c[8] = e[8];
            c[9] = e[9];
            c[10] = e[10];
            c[11] = 0;
            *(u32 *)(c + 4) = *(u32 *)e;
            c[2] = e[0xB];
            p[0] = (float)x;
            p[1] = 0.0f;
            p[2] = (float)z;
            p[3] = 1.0f;
            CELL_BOX(c, p, x, z, radius);
        }
    }
    return n;
}

#ifndef SW2E_PC
/* out[0-3] = the smaller of each part of `a` and `b`, out[4-7] = the larger. */
static inline void v_minmax(float *out, const float *a, const float *b)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vmini.xyzw vf6, vf4, vf5
        vmax.xyzw vf7, vf4, vf5
        sqc2 vf6, 0(out)
        sqc2 vf7, 16(out)
        .set reorder
    }
}

/* Widens two ranges (v[0] to v[1], v[2] to v[3]) by `k` at both ends. */
static inline void range_grow(float *v, float k)
{
    asm {
        .set noreorder
        mfc1 $9, k
        lqc2 vf4, 0(v)
        qmtc2 $9, vf5
        vsubx.xz vf4, vf4, vf5x
        vaddx.yw vf4, vf4, vf5x
        sqc2 vf4, 0(v)
        .set reorder
    }
}

/* The four parts of `a` as integers. */
static inline void v4_ftoi0(const float *a, int *out)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        vftoi0.xyzw vf2, vf1
        sqc2 vf2, 0(out)
        .set reorder
    }
}
#else
static inline void v_minmax(float *out, const float *a, const float *b)
{
    float lo, hi;
    int i;

    for (i = 0; i < 4; i++) {
        lo = a[i] < b[i] ? a[i] : b[i];
        hi = a[i] < b[i] ? b[i] : a[i];
        out[i] = lo;
        out[i + 4] = hi;
    }
}

static inline void range_grow(float *v, float k)
{
    v[0] -= k;
    v[1] += k;
    v[2] -= k;
    v[3] += k;
}

static inline void v4_ftoi0(const float *a, int *out)
{
    int i;

    for (i = 0; i < 4; i++)
        out[i] = (int)a[i];
}
#endif

/* 0x002E49A0, 0x128 bytes, matching. Lists the cells record `r`'s step crosses (its box grown by the
 * radius + 3, in 500-unit cells, kept on the map): from the height area under its start when
 * the stage has some (game mode 2: area 0), else the terrain grid. Their count. */
u32 func_002E49A0(u8 *r)
{
    float v[8];
    int box[4];
    int area;

    v_minmax(v, R_FROM(r), R_TO(r));
    v[1] = v[4];
    v[3] = v[6];
    range_grow(v, R_RADIUS(r) + 3.0f);
    v4_scale(v, v, 0.0019999999f);
    func_001943B0(v);
    v4_ftoi0(v, box);
    if (func_001934D0() != 0) {
        area = func_00193570(R_FROM(r));
        if (area != 0)
            return func_002E47B0(R_RADIUS(r), box, area);
    } else if (*(int *)(g_00669D60 + 0x58) == 2) {
        return func_002E47B0(R_RADIUS(r), box, 0);
    }
    return func_002E45B0(R_RADIUS(r), box);
}

/* ---- The same tests against the stage units' collision boxes ---- */

/* Stage units: 0x70-byte records (scratchpad +0x1D0: +0x54 kind, +0x56 first box, +0x5B turn,
 * +0x5C nodes shown, +0x65 test kinds, +0x66 shape, +0x69 state); their boxes (+0x1D4: lo +0,
 * hi +0x10). */
#define SUNIT(k) ((u8 *)PS2_PTR(*(u32 *)SP(0x1D0)) + (k) * 0x70)
#define SBOX(i) ((float *)PS2_PTR(*(u32 *)SP(0x1D4)) + (i) * 8)
#define SUNIT_BOX(u) SBOX(*(u16 *)((u) + 0x56))
#define ACTIVE(u, bit) (((u)[0x65] & (bit)) != 0 && ((u)[0x69] & 2) == 0)

/* The box `b` as the cell to test: its size (+0.2), its corners, and `g` (grown by the radius
 * along x and z) as its grown box. */
#define BOX_CELL(b, g) \
    SPF(0x710) = 0.2f + ((b)[4] - (b)[0]); \
    SPF(0x714) = 0.2f + ((b)[6] - (b)[2]); \
    *(u32 *)SP(0x718) = PS2_ADDR(b); \
    *(u32 *)SP(0x71C) = PS2_ADDR(g)

/* The grown box `g` of `b` as both. */
#define WIDE_CELL(r, b, g) \
    k = 2.0f * (0.1f + R_RADIUS(r)); \
    SPF(0x710) = k + ((b)[4] - (b)[0]); \
    SPF(0x714) = k + ((b)[6] - (b)[2]); \
    *(u32 *)SP(0x718) = PS2_ADDR(g); \
    *(u32 *)SP(0x71C) = PS2_ADDR(g)

/* 0x0020B410, 0x120 bytes, matching. Record `r` against box `b`'s walls and corners. */
void func_0020B410(u8 *r, u8 *box)
{
    float grown[8];
    float *b = (float *)box;
    float *g;
    int i;
    int w;

    g = grown;
    box_grow(g, b, R_RADIUS(r));
    BOX_CELL(b, g);
    for (i = 0, w = 0; i < 4; i++, w += 2) {
        if (WALL_TEST((u32)w, r) != 0)
            R_FLAGS(r) |= 0x10;
    }
    for (i = 0; i < 4; i++) {
        if (CORNER_TEST(i, r) != 0)
            R_FLAGS(r) |= 0x10;
    }
}

/* 0x0020B2B0, 0x15C bytes, matching. The same, stopping at the first hit, when the step starts or ends at
 * or above the box's bottom. */
void func_0020B2B0(u8 *r, u8 *box)
{
    float grown[8];
    float *b = (float *)box;
    float *g;
    int i;
    int w;

    if (R_FROM(r)[1] < b[1] && R_TO(r)[1] < b[1])
        return;
    g = grown;
    box_grow(g, b, R_RADIUS(r));
    BOX_CELL(b, g);
    for (i = 0, w = 0; i < 4; i++, w += 2) {
        if (WALL_TEST((u32)w, r)) {
            R_FLAGS(r) |= 0x10;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (CORNER_TEST(i, r)) {
            R_FLAGS(r) |= 0x10;
            return;
        }
    }
}

/* The top of box `b` plus the record's range. */
static inline float box_top(const float *b, u8 *r)
{
    float y = b[5];

    return y + *(float *)(r + 0x10);
}

/* 0x0020AFF0, 0x120 bytes, matching. A low box (stepped over when the step ends above its top + range):
 * its walls only, the box grown by the radius on both sides of the cell. */
void func_0020AFF0(u8 *r, u8 *box)
{
    float grown[8];
    float *b = (float *)box;
    float *g;
    float k;
    int i;
    int w;

    if (!(R_TO(r)[1] <= box_top(b, r)))
        return;
    g = grown;
    box_grow(g, b, R_RADIUS(r));
    WIDE_CELL(r, b, g);
    for (i = 0, w = 0; i < 4; i++, w += 2) {
        if (WALL_TEST((u32)w, r)) {
            R_FLAGS(r) |= 0x10;
            return;
        }
    }
}

/* e##_in = whether point `p` is inside box `b` (strictly): the tests one after the other. */
#define IN_BOX(e, p, b) \
    e##_in = 0; \
    e##_y = 0; \
    e##_x = 0; \
    e##_below = 0; \
    e##_xy = 0; \
    if (!((b)[4] <= (p)[0]) && !((b)[5] <= (p)[1])) \
        e##_xy = 1; \
    if (e##_xy && !((b)[6] <= (p)[2])) \
        e##_below = 1; \
    if (e##_below && !((p)[0] <= (b)[0])) \
        e##_x = 1; \
    if (e##_x && !((p)[1] <= (b)[1])) \
        e##_y = 1; \
    if (e##_y && !((p)[2] <= (b)[2])) \
        e##_in = 1

/* A step's end `p` (`e` = from / to) inside box `b` is a hit there (flag 0x10). */
#define END_INSIDE(r, e, p, b) \
    IN_BOX(e, p, b); \
    if (e##_in) { \
        R_FLAGS(r) |= 0x10; \
        v4_copy(R_POINT(r), p); \
    }

/* 0x0020C080, 0x328 bytes, matching. Record `r` against stage unit `u`'s node boxes from `b` (nodes shown,
 * of kind 2 by 0x001FF2C0 with its info byte 2; none when info byte 1 is 0): walls, corners and
 * the inside test. */
void func_0020C080(u8 *r, float *b, u8 *u)
{
    float grown[8];                      /* (made, not used) */
    u16 k;
    u32 shown;
    int m2;
    u8 *n;
    u32 i;
    u8 *e;
    u32 count;
    u32 j;
    float *from;
    int from_in;
    int from_y;
    int from_x;
    int from_below;
    int from_xy;
    int to_in;
    int to_y;
    int to_x;
    float *to;
    int to_below;
    int to_xy;

    k = *(u16 *)(u + 0x54);
    e = func_001FF140(k);
    shown = *(u32 *)(u + 0x5C);
    m2 = (u8)func_001FF100(k, 2);
    if ((u8)func_001FF100(k, 1) == 0)
        return;
    n = e + 0x30;
    for (i = 0; i < *(u16 *)(e + 4); i++, n = func_001FF230(n)) {
        if ((shown & 1 << i) != 0) {
            count = func_00207D80(*(u16 *)n);
            if (func_001FF2C0((u16 *)n, m2) != 2) {
                b += count * 8;
            } else {
                for (j = 0; j < count; j++) {
                    func_0020B410(r, (u8 *)b);
                    box_grow(grown, b, R_RADIUS(r));
                    from = R_FROM(r);
                    END_INSIDE(r, from, from, b);
                    to = R_TO(r);
                    END_INSIDE(r, to, to, b);
                    b += 8;
                }
            }
        }
    }
}

/* ACTIVE(u, bit) kept as a value (the original's form in the object tests below). */
static inline int active_v(u8 *u, int bit)
{
    int ok = (u[0x65] & bit) != 0;

    if (ok)
        ok = ((u[0x69] & 2) != 0) ^ 1;
    return ok;
}

/* The same as a flag set by both tests. */
static inline int not_left_out(u8 *u)
{
    return ((u[0x69] & 2) != 0) ^ 1;
}

static inline int active_both(u8 *u, int bit)
{
    int on = 0;

    if ((u[0x65] & bit) != 0 && not_left_out(u) != 0)
        on = 1;
    return on;
}

/* 0x0020D5C0, 0x104 bytes, matching. Object test kind 1 (stage unit `k` with test bit 3): by its shape. */
void func_0020D5C0(u8 *r, int k)
{
    u8 *u = SUNIT(k);

    if (active_v(u, 8)) {
        if (u[0x66] == 1)
            func_0020B410(r, (u8 *)SUNIT_BOX(u));
        else if (u[0x66] == 2)
            func_0020B2B0(r, (u8 *)SUNIT_BOX(u));
        else if (u[0x66] == 3)
            func_0020AFF0(r, (u8 *)SUNIT_BOX(u));
        else if (u[0x66] == 5)
            func_0020BF50(PS2_ADDR(r), PS2_ADDR(SUNIT_BOX(u)), u);
    }
}

/* 0x0020D6D0, 0x398 bytes, matching. Object test kind 2 (test bit 4, not closed): a hit (walls or the
 * inside test; shape 5 by its nodes) marks the unit hit (0x001F4FB0 on the current layer) and
 * queues it with a value of 0.3 (0.15 for an object that opens and is not open yet); the record
 * is then cleared. */
void func_0020D6D0(u8 *r, int k)
{
    float grown[8];                      /* (made, not used) */
    float v;
    u32 c;
    float *b;
    float *from;
    int from_in;
    int from_y;
    int from_x;
    int from_below;
    int from_xy;
    int to_in;
    int to_y;
    int to_x;
    float *to;
    int to_below;
    int to_xy;
    u8 *u = SUNIT(k);

    if (!active_both(u, 0x10) || (u[0x69] & 1) != 0 || u[0x66] == 4 || u[0x66] == 0)
        return;
    if (u[0x66] == 5) {
        func_0020C080(r, SUNIT_BOX(u), u);
    } else {
        func_0020B410(r, (u8 *)SUNIT_BOX(u));
        if ((~R_FLAGS(r) & 0xF0) != 0) {
            b = SUNIT_BOX(u);
            box_grow(grown, b, R_RADIUS(r));
            from = R_FROM(r);
            END_INSIDE(r, from, from, b);
            to = R_TO(r);
            END_INSIDE(r, to, to, b);
        }
    }
    if ((R_FLAGS(r) & 0xF0) != 0) {
        v = 0.3f;
        if ((u[0x69] & 8) != 0) {
            c = (u8)func_001FF100(*(u16 *)(u + 0x54), 10);
            if (c != 0 && func_0027F140(c) == 0)
                v = 0.15f;
        }
        func_001F4FB0(k, *(int *)SP(0x88C));
        func_001FBE60(v, PS2_ADDR(u));
    }
    R_FLAGS(r) = 0;
    R_NEAR(r) = 1.0f;
}

/* 0x0020DBD0, 0xB0 bytes, matching. Object test kind 4 (test bit 0): shapes 1-2 by their walls, 5 by
 * 0x0020C7E0 (with the unit). */
void func_0020DBD0(u8 *r, int k)
{
    u8 *u = SUNIT(k);

    if (active_v(u, 1)) {
        if ((u32)(u[0x66] - 1) < 2)
            func_0020B410(r, (u8 *)SUNIT_BOX(u));
        else if (u[0x66] == 5)
            func_0020C7E0(PS2_ADDR(r), PS2_ADDR(SUNIT_BOX(u)), PS2_ADDR(u));
    }
}

/* 0x0020DC80, 0xB8 bytes, matching. Object test kind 5 (test bit 0): shape 1 by its walls, 2 and 5 by
 * 0x0020CA20. */
void func_0020DC80(u8 *r, int k)
{
    u8 *u = SUNIT(k);

    if (active_v(u, 1)) {
        if (u[0x66] == 1)
            func_0020B410(r, (u8 *)SUNIT_BOX(u));
        else if (u[0x66] == 2 || u[0x66] == 5)
            func_0020CA20(PS2_ADDR(r), PS2_ADDR(SUNIT_BOX(u)), PS2_ADDR(u));
    }
}

/* 0x0020AEA0, 0x150 bytes, matching. A soft hit on box `b`'s top: the point tested (the start for flag
 * 0x8000, the hit point after a hit, else the end) at or below the top + range and within the box
 * (grown by the radius - 0.2, 0.1 more along x and z): flag 0x100, the top kept at +0x1C. */
static void func_0020AEA0(u8 *r, u8 *box)
{
    float g[8];                          /* the box grown by the radius */
    float *p;
    int in_z;
    int in_x;
    int in;
    float top = ((float *)box)[5] + *(float *)(r + 0x10);

    if ((R_FLAGS(r) & 0x8000) != 0)
        p = R_FROM(r);
    else if ((R_FLAGS(r) & 0xFF) != 0)
        p = R_POINT(r);
    else
        p = R_TO(r);
    if (!(p[1] <= top))
        return;
    box_grow(g, box, R_RADIUS(r) - 0.2f);
    in_z = 0;
    in_x = 0;
    in = 0;
    if (!(0.1f + g[4] <= p[0]) && !(0.1f + g[6] <= p[2]))
        in = 1;
    if (in && !(p[0] <= g[0] - 0.1f))
        in_x = 1;
    if (in_x && !(p[2] <= g[2] - 0.1f))
        in_z = 1;
    if (in_z) {
        R_FLAGS(r) |= 0x100;
        *(float *)(r + 0x1C) = top;
    }
}

/* 0x0020AD40, 0x158 bytes, matching. Box `b`'s walls (grown on both sides, as 0x0020AFF0) when the step
 * is not wholly below or above it. */
void func_0020AD40(u8 *r, u8 *box)
{
    float grown[8];
    float *b = (float *)box;
    float *g;
    float k;
    int i;
    int w;

    if (R_FROM(r)[1] < b[1]) {
        if (R_TO(r)[1] < b[1])
            return;
    } else if (!(R_FROM(r)[1] <= b[5]) && !(R_TO(r)[1] <= b[5])) {
        return;
    }
    g = grown;
    box_grow(g, b, R_RADIUS(r));
    WIDE_CELL(r, b, g);
    for (i = 0, w = 0; i < 4; i++, w += 2) {
        if (WALL_TEST((u32)w, r)) {
            R_FLAGS(r) |= 0x10;
            return;
        }
    }
}

/* Whether unit `u` is active for the tests `bits` (+0x65) and not left out (+0x69 bit 1). */
static inline int unit_on(u8 *u, int bits)
{
    int ok = (u[0x65] & bits) ? 1 : 0;

    if (ok)
        ok = ((u[0x69] & 2) ? 1 : 0) ^ 1;
    return ok;
}
#define UNIT_BOX(u) ((u8 *)PS2_PTR(*(u32 *)SP(0x1D4) + *(u16 *)((u) + 0x56) * 0x20))

/* 0x0020CE90, 0x160 bytes, matching. Soft hits on stage unit `u`'s node tops from `box` (nodes shown, of
 * kind 1 by 0x001FF2C0 / info byte 2 and kind 2 by 0x001FF290 / info byte 0). */
void func_0020CE90(u8 *r, u8 *box, u8 *u)
{
    u16 k;
    u32 shown;
    int m0;
    int m2;
    u8 *n;
    u32 i;
    u8 *e;
    u32 count;
    u32 j;

    k = *(u16 *)(u + 0x54);
    e = func_001FF140(k);
    shown = *(u32 *)(u + 0x5C);
    m0 = (u8)func_001FF100(k, 0);
    m2 = (u8)func_001FF100(k, 2);
    n = e + 0x30;
    for (i = 0; i < *(u16 *)(e + 4); i++, n = func_001FF230(n)) {
        if ((shown & 1 << i) != 0) {
            count = func_00207D80(*(u16 *)n);
            if (func_001FF2C0((u16 *)n, m2) != 1) {
                box += count * 0x20;
            } else if (func_001FF290((u16 *)n, m0) != 2) {
                box += count * 0x20;
            } else {
                for (j = 0; j < count; j++) {
                    func_0020AEA0(r, box);
                    box += 0x20;
                }
            }
        }
    }
}

/* ---- Sight tests: the stage units met by a step, the push out of a cell ---- */

#define TESTS (*SP(0x708))               /* bit 1: look for a blocking unit */

void func_0020B110(u8 *r, u8 *box);
void func_002E1A20(u8 *r);

#pragma push
#pragma opt_loop_invariants off
/* 0x0020CFF0, 0x268 bytes, matching. Record `r` against the stage units (test bit 0) in the crossed
 * cells by their shapes (1-3 boxes, 5 nodes); a hit on a unit that blocks the sight of unit
 * r+8 to the hit point (0x0020A550, while TESTS bit 1) sets flag 0x200, and ends that search. */
void func_0020CFF0(u8 *r)
{
    u8 *c;
    u32 *n;
    u8 k;
    u8 *u;
    u32 id;
    u8 *s;
    u8 m;
    u32 f;
    u8 shape;

    func_001185B0(SP(0x1E0), 0x50);
    for (c = g_0079FE10[0], k = 0; k < CELL_COUNT; k++, c += 0x50) {
        if ((c[2] & 0x80) == 0)
            continue;
        for (n = (u32 *)PS2_PTR(*(u32 *)(c + 4)); n != 0; n = (u32 *)PS2_PTR(n[1])) {
            id = n[0];
            s = &((u8 *)PS2_PTR(0x700001E0))[id >> 3];
            m = 1 << (id & 7);
            if ((m & *s) != 0)
                continue;
            *s |= m;
            u = (u8 *)PS2_PTR(*(u32 *)SP(0x1D0) + id * 0x70);
            if (!unit_on(u, 1))
                continue;
            shape = u[0x66];
            if (shape == 1)
                func_0020B410(r, UNIT_BOX(u));
            else if (shape == 2)
                func_0020B2B0(r, UNIT_BOX(u));
            else if (shape == 3)
                func_0020AFF0(r, UNIT_BOX(u));
            else if (shape == 5)
                func_0020BD00(r, UNIT_BOX(u), u);
            else
                continue;
            f = R_FLAGS(r);
            if ((f & 0xF0) == 0)
                continue;
            if ((f & 0x200) == 0 && (TESTS & 2) != 0
                && func_0020A550(PS2_ADDR(u), *(int *)(r + 8), PS2_ADDR(r + 0x20)) != 0)
                R_FLAGS(r) |= 0x200;
            TESTS &= 0xFD;
        }
    }
}

/* 0x0020D260, 0x230 bytes, matching. The same for the soft parts (test bits 0 and 2): shape 2 by the
 * push out of its box (0x0020B110), 3-4 by its top (0x0020AEA0), 5 by its nodes; a push or a
 * soft hit on a unit blocking the sight to the end sets flag 0x200. */
void func_0020D260(u8 *r)
{
    u8 *c;
    u32 *n;
    u8 k;
    u8 *u;
    u32 id;
    u8 *s;
    u8 m;
    u32 f;
    u8 shape;

    func_001185B0(SP(0x1E0), 0x50);
    for (c = g_0079FE10[0], k = 0; k < CELL_COUNT; k++, c += 0x50) {
        if ((c[2] & 0x80) == 0)
            continue;
        for (n = (u32 *)PS2_PTR(*(u32 *)(c + 4)); n != 0; n = (u32 *)PS2_PTR(n[1])) {
            id = n[0];
            s = &((u8 *)PS2_PTR(0x700001E0))[id >> 3];
            m = 1 << (id & 7);
            if ((m & *s) != 0)
                continue;
            *s |= m;
            u = (u8 *)PS2_PTR(*(u32 *)SP(0x1D0) + id * 0x70);
            if (!unit_on(u, 5))
                continue;
            shape = u[0x66];
            if (shape == 2)
                func_0020B110(r, UNIT_BOX(u));
            else if (shape == 3 || shape == 4)
                func_0020AEA0(r, UNIT_BOX(u));
            else if (shape == 5)
                func_0020CDC0(PS2_ADDR(r), PS2_ADDR(UNIT_BOX(u)), PS2_ADDR(u));
            else
                continue;
            f = R_FLAGS(r);
            if ((f & 0x120) == 0)
                continue;
            if ((f & 0x200) == 0 && (TESTS & 2) != 0
                && func_0020A550(PS2_ADDR(u), *(int *)(r + 8), *(int *)(r + 4)) != 0)
                R_FLAGS(r) |= 0x200;
        }
    }
}
#pragma pop

/* 0x0020B110, 0x1A0 bytes, matching. A step (radius 0.1 or more, no hit yet) whose start or end is at or
 * above box `b`'s bottom and that ends inside the box grown by the radius (x, z): pushed out
 * by 0x002E1A20. */
void func_0020B110(u8 *r, u8 *box)
{
    float grown[8];
    float *b = (float *)box;
    float *p;
    int to_in;
    int to_y;
    int to_x;
    int to_below;
    int to_xy;

    if (R_FROM(r)[1] < b[1] && R_TO(r)[1] < b[1])
        return;
    if (!(0.1f <= R_RADIUS(r)))
        return;
    if ((R_FLAGS(r) & 0x80FF) != 0)
        return;
    box_grow(grown, b, R_RADIUS(r));
    p = R_TO(r);
    IN_BOX(to, p, grown);
    if (to_in) {
        BOX_CELL(b, grown);
        func_002E1A20(r);
    }
}

/* The area cell (5000 units wide) of (x, z). */
static inline void area_cell(u8 *out, float x, float z)
{
    out[0] = (int)x / 5000;
    out[1] = (int)z / 5000;
}

/* 0x002E4340, 0x26C bytes, matching. A step ending (pushed by the radius along its direction) in a
 * blocked area cell (0x00190590 kind 2) from a free one: the wall between them (direction by
 * 0x0018C320, 0-7) tested by its test of 0x00442D20 against the cell's box (5000 wide, grown
 * by the radius); its result, else 0. */
int func_002E4340(u8 *r)
{
    u8 from[2];
    u8 to[2];
    float mid[2];
    float cell[8];
    float g[8];
    u32 k;
    float *p;
    float x = R_TO(r)[0];
    float z = R_TO(r)[2];

    if (!(STEP[4] <= 0.0f))
        x = x + R_RADIUS(r);
    else
        x = x - R_RADIUS(r);
    if (!(STEP[6] <= 0.0f))
        z = z + R_RADIUS(r);
    else
        z = z - R_RADIUS(r);
    area_cell(to, x, z);
    if (func_00190590(to, 2) == 0)
        return 0;
    p = R_FROM(r);
    x = p[0];
    z = p[2];
    area_cell(from, x, z);
    if (func_00190590(from, 2) != 0)
        return 0;
    k = func_0018C320(to, from);
    if (!((int)k < 8))
        return 0;
    SPF(0x714) = 5000.2f;
    SPF(0x710) = 5000.2f;
    mid[0] = 5000.0f * (float)(int)to[0] + (0.0f + 2500.0f);
    mid[1] = 5000.0f * (float)(int)to[1] + (0.0f + 2500.0f);
    cell[0] = mid[0];
    cell[1] = 0.0f;
    cell[2] = mid[1];
    cell[3] = 1.0f;
    v4_copy(&cell[4], cell);
    box_grow(cell, cell, 2500.0f);
    box_grow(g, cell, R_RADIUS(r));
    *(u32 *)SP(0x718) = PS2_ADDR(cell);
    *(u32 *)SP(0x71C) = PS2_ADDR(g);
    return WALL_TEST(k, r);
}

/* `x` kept at least `k` above / below the edge at `e`. */
static inline float above(float x, const float *e, float k)
{
    float v = *e + k;

    return f_max(x, v);
}

static inline float below(float x, const float *e, float k)
{
    float v = *e - k;

    return f_min(x, v);
}

/* 0x002E1A20, 0x4CC bytes, matching. Pushes record `r`'s end out of the cell (corners at SP 0x718, the
 * grown box at SP 0x71C) through its nearest side or corner: the push is the radius scaled by
 * how high the end is in the box (from 50 below its bottom, over the ground-capped height,
 * x 1.2, at most the radius; corners by 1/sqrt 2, skipped when the end is a radius off the
 * corner's diagonal); the point and that side's normal kept, flag 0x20. */
void func_002E1A20(u8 *r)
{
    float *p;
    float h;                                      /* the box's height */
    float k;
    float push;                                   /* how far outside the box it goes */

    p = R_TO(r);
    h = func_001F2B70((u8 *)p);
    h = f_min(h, BOX[5]);
    h = f_max(h - BOX[1], 0.1f);
    push = (p[1] - BOX[1] - -50.0f) / h;
    push = push * 1.2f;
    k = R_RADIUS(r);
    push = f_min(push * k, k);
    v4_copy(R_POINT(r), p);
    if (p[0] < 0.1f + CELL_LO[0]) {
        if (p[2] < 0.1f + CELL_LO[2]) {
            if (!(CELL_LO[2] + (CELL_LO[0] - p[0]) - p[2] < R_RADIUS(r)))
                return;
            push = push * 0.70710677f;
            R_POINT(r)[0] = f_min(p[0], CELL_LO[0] - push);
            R_POINT(r)[2] = f_min(p[2], CELL_LO[2] - push);
            v4_copy(R_NORMAL(r), g_00442CA0[6]);
        } else if (!(p[2] <= CELL_LO[6] - 0.1f)) {
            if (!(p[2] + (CELL_LO[0] - p[0]) - CELL_LO[6] < R_RADIUS(r)))
                return;
            push = push * 0.70710677f;
            R_POINT(r)[0] = f_min(p[0], CELL_LO[0] - push);
            R_POINT(r)[2] = f_max(p[2], CELL_LO[6] + push);
            v4_copy(R_NORMAL(r), g_00442CA0[5]);
        } else {
            R_POINT(r)[0] = f_min(p[0], CELL_LO[0] - push);
            v4_copy(R_NORMAL(r), g_00442CA0[0]);
        }
    } else if (!(p[0] <= CELL_LO[4] - 0.1f)) {
        if (p[2] < 0.1f + CELL_LO[2]) {
            if (!(CELL_LO[2] + (p[0] - CELL_LO[4]) - p[2] < R_RADIUS(r)))
                return;
            push = push * 0.70710677f;
            R_POINT(r)[0] = above(p[0], &CELL_LO[4], push);
            R_POINT(r)[2] = f_min(p[2], CELL_LO[2] - push);
            v4_copy(R_NORMAL(r), g_00442CA0[7]);
        } else if (!(p[2] <= CELL_LO[6] - 0.1f)) {
            if (!(p[2] + (p[0] - CELL_LO[4]) - CELL_LO[6] < R_RADIUS(r)))
                return;
            push = push * 0.70710677f;
            R_POINT(r)[0] = above(p[0], &CELL_LO[4], push);
            R_POINT(r)[2] = f_max(p[2], CELL_LO[6] + push);
            v4_copy(R_NORMAL(r), g_00442CA0[4]);
        } else {
            R_POINT(r)[0] = above(p[0], &CELL_LO[4], push);
            v4_copy(R_NORMAL(r), g_00442CA0[2]);
        }
    } else if (p[2] < 0.1f + CELL_LO[2]) {
            R_POINT(r)[2] = below(p[2], &CELL_LO[2], push);
            v4_copy(R_NORMAL(r), g_00442CA0[1]);
    } else if (!(p[2] <= CELL_LO[6] - 0.1f)) {
            R_POINT(r)[2] = above(p[2], &CELL_LO[6], push);
            v4_copy(R_NORMAL(r), g_00442CA0[3]);
    } else if (!(SPF(0x710) <= SPF(0x714))) {
        if (!(p[2] <= 0.5f * (CELL_LO[2] + CELL_LO[6]))) {
            R_POINT(r)[2] = above(p[2], &CELL_LO[6], push);
            v4_copy(R_NORMAL(r), g_00442CA0[3]);
        } else {
            R_POINT(r)[2] = below(p[2], &CELL_LO[2], push);
            v4_copy(R_NORMAL(r), g_00442CA0[1]);
        }
    } else if (!(p[0] <= 0.5f * (CELL_LO[0] + CELL_LO[4]))) {
            R_POINT(r)[0] = above(p[0], &CELL_LO[4], push);
            v4_copy(R_NORMAL(r), g_00442CA0[2]);
    } else {
            R_POINT(r)[0] = f_min(p[0], CELL_LO[0] - push);
            v4_copy(R_NORMAL(r), g_00442CA0[0]);
    }
    R_FLAGS(r) |= 0x20;
}

/* 0x0020DD40, 0xB0 bytes, matching. Soft hits on the tops of stage unit `id` (a test by table 0x0040D270). */
void func_0020DD40(u8 *r, int id)
{
    u8 *u = (u8 *)PS2_PTR(*(u32 *)SP(0x1D0) + id * 0x70);

    if (!unit_on(u, 8))
        return;
    if (u[0x66] == 5)
        func_0020CE90(r, UNIT_BOX(u), u);
    else if (u[0x66] == 3 || u[0x66] == 4)
        func_0020AEA0(r, UNIT_BOX(u));
}

/* 0x0020B890, 0x60 bytes, matching. Height checks of part `p`'s boxes. */
u8 *func_0020B890(u8 *q, u8 *box, u16 *p)
{
    u32 n = func_00207D80(*p), k;

    for (k = 0; k < n; k++, box += 0x20)
        func_0020AEA0(q, box);
    return box;
}
