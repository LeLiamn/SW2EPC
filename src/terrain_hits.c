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
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00669D60[];                  /* the settings */
extern u8 g_0079FE10[16][0x50];          /* the cells a step crosses */
extern float g_00442CA0[8][4];           /* the eight wall normals (+x, +z, -x, -z, then diagonals) */
extern float g_00442D50[4];              /* a cell's size (500, 0, 500) */
extern u8 g_00442D60[4];                 /* the corners' wall bits */
extern u32 g_00442D20[8], g_00442D40[4]; /* the wall and corner tests (code addresses) */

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

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

/* A hit at `t` along the step: the record's nearest hit, its point (pulled back 0.2 units, kept
 * within the step's x and z) and the wall's normal `n`. */
static void take_hit(u8 *r, float t, const float *n)
{
    float *from = R_FROM(r), *to = R_TO(r), *p = R_POINT(r);
    int c;

    R_FLAGS(r) = (R_FLAGS(r) & ~6u) | 1;
    for (c = 0; c < 4; c++)
        R_NORMAL(r)[c] = n[c];
    t = t - 0.2f / STEP_LEN;
    if (t > 0.0f) {
        float k = t < 1.0f ? t : 1.0f;

        R_NEAR(r) = k;
        for (c = 0; c < 4; c++)
            p[c] = to[c] * k + from[c] * (1.0f - k);
        p[0] = MIN(MAX(p[0], MIN(to[0], from[0])), MAX(to[0], from[0]));
        p[2] = MIN(MAX(p[2], MIN(to[2], from[2])), MAX(to[2], from[2]));
    } else {
        R_NEAR(r) = 0.0f;
        for (c = 0; c < 4; c++)
            p[c] = from[c];
    }
}

/* A straight wall across axis `a` (0 x, 2 z) on the box's high (`hi`, met moving down the axis)
 * or low side; its span along the other axis from the cell's low corner. */
static int wall(u8 *r, int a, int hi, const float *n)
{
    int b = 2 - a;
    float *from = R_FROM(r), d, t, u, face;

    if (hi) {
        if (STEP[a] >= 0.0f)
            return 0;
        face = BOX[4 + a];
        d = face - from[a];
        if (d < STEP[a] - 0.1f)
            return 0;
    } else {
        if (STEP[a] <= 0.0f)
            return 0;
        face = BOX[a];
        d = face - from[a];
        if (STEP[a] + 0.1f < d)
            return 0;
    }
    t = d / STEP[a];
    u = (STEP[b] * t - ((CELL_LO[b] - 0.1f) - from[b])) / SPF(a == 0 ? 0x714 : 0x710);
    if (u < 0.0f || 1.0f < u)
        return 0;
    if (hi ? 0.1f < d : d < -0.1f) {
        R_FLAGS(r) |= 0x4000;
        return 0;
    }
    if (!(1.0f <= R_NEAR(r) || t <= R_NEAR(r)))
        return 0;
    take_hit(r, t, n);
    if (hi)
        R_POINT(r)[a] = MAX(R_POINT(r)[a], face + 0.05f);
    else
        R_POINT(r)[a] = MIN(R_POINT(r)[a], face - 0.05f);
    return 1;
}

/* A slanted wall or corner: approach speed `s`, offsets `f8` / `f6` of the start from it, their
 * sum `f9`, and the span limit `span` (times `s`). */
static int slant(u8 *r, float s, float f8, float f6, float f9, float span, const float *n)
{
    float t, c;

    if (s <= 0.0f)
        return 0;
    t = f9 / s;
    if (1.0f < t)
        return 0;
    c = (STEP[2] * f8 + 0.0f) - STEP[0] * f6;
    if (c < 0.0f || s * span < c)
        return 0;
    if (f9 < -0.2f) {
        R_FLAGS(r) |= 0x4000;
        return 0;
    }
    if (R_NEAR(r) < t)
        return 0;
    take_hit(r, t, n);
    return 1;
}

#define FX (R_FROM(r)[0])
#define FZ (R_FROM(r)[2])
#define DX (STEP[0])
#define DZ (STEP[2])
#define DIAG_SPAN (SPF(0x710) + R_RADIUS(r))

/* 0x002E1EF0 / 0x002E2140 / 0x002E2600 / 0x002E23A0: the straight walls (+x, -x, +z, -z). */
int func_002E1EF0(u8 *r) { return wall(r, 0, 1, g_00442CA0[0]); }
int func_002E2140(u8 *r) { return wall(r, 0, 0, g_00442CA0[2]); }
int func_002E2600(u8 *r) { return wall(r, 2, 1, g_00442CA0[1]); }
int func_002E23A0(u8 *r) { return wall(r, 2, 0, g_00442CA0[3]); }

/* 0x002E2850 / 0x002E2A70 / 0x002E2C90 / 0x002E2EB0: the diagonal walls. */
int func_002E2850(u8 *r)
{
    float f8 = (FX - BOX[4]) - 0.1f, f6 = (FZ - CELL_LO[2]) + 0.1f;

    return slant(r, -DX - DZ, f8, f6, f8 + f6, DIAG_SPAN, g_00442CA0[4]);
}

int func_002E2A70(u8 *r)
{
    float f8 = (FX - CELL_LO[4]) - 0.1f, f6 = (FZ - BOX[6]) - 0.1f;

    return slant(r, DX - DZ, f8, f6, f6 - f8, DIAG_SPAN, g_00442CA0[5]);
}

int func_002E2C90(u8 *r)
{
    float f8 = (FX - BOX[0]) + 0.1f, f6 = (FZ - CELL_LO[6]) - 0.1f;

    return slant(r, DX + DZ, f8, f6, -f8 - f6, DIAG_SPAN, g_00442CA0[6]);
}

int func_002E2EB0(u8 *r)
{
    float f8 = (FX - CELL_LO[0]) + 0.1f, f6 = (FZ - BOX[2]) + 0.1f;

    return slant(r, DZ - DX, f8, f6, f8 - f6, DIAG_SPAN, g_00442CA0[7]);
}

/* 0x002E30D0 / 0x002E32D0 / 0x002E34D0 / 0x002E36D0: the corners between two walls. */
int func_002E30D0(u8 *r)
{
    float f9 = FX - BOX[4], f6 = FZ - CELL_LO[6];

    return slant(r, -DX - DZ, f9, f6, f9 + f6, R_RADIUS(r), g_00442CA0[4]);
}

int func_002E32D0(u8 *r)
{
    float f9 = FX - CELL_LO[0], f6 = FZ - BOX[6];

    return slant(r, DX - DZ, f9, f6, f6 - f9, R_RADIUS(r), g_00442CA0[5]);
}

int func_002E34D0(u8 *r)
{
    float f9 = FX - BOX[0], f6 = FZ - CELL_LO[2];

    return slant(r, DX + DZ, f9, f6, -f9 - f6, R_RADIUS(r), g_00442CA0[6]);
}

int func_002E36D0(u8 *r)
{
    float f9 = FX - CELL_LO[4], f6 = FZ - BOX[2];

    return slant(r, DZ - DX, f9, f6, f9 - f6, R_RADIUS(r), g_00442CA0[7]);
}

/* 0x002E41F0, 0x14C bytes. Tests record `r` against each listed cell: its walls by the bits of
 * byte 8 + `mode` (0x00442D20 by bit), then its corners (0x00442D40, when both walls' bits are
 * set). */
void func_002E41F0(u8 *r, int mode)
{
    u32 k, i;

    SPF(0x714) = 500.05f;
    SPF(0x710) = 500.05f;
    for (k = 0; k < CELL_COUNT; k++) {
        u8 *c = g_0079FE10[k];
        u8 bits = c[8 + mode];

        *(u32 *)SP(0x718) = PS2_ADDR(c + 0x10);
        *(u32 *)SP(0x71C) = PS2_ADDR(c + 0x30);
        for (i = 0; i < 8; i++) {
            if ((bits & 1 << i) != 0)
                ((int (*)(u8 *))PS2_FUNC(g_00442D20[i]))(r);
        }
        for (i = 0; i < 4; i++) {
            if (g_00442D60[i] == (g_00442D60[i] & bits))
                ((int (*)(u8 *))PS2_FUNC(g_00442D40[i]))(r);
        }
    }
}

/* Adds cell (x, z) to the list (its record's kinds, value and wall bytes; its corners at +0x10 /
 * +0x20, its box grown by `radius` along x and z at +0x30 / +0x40). The new count, or 0x10 when
 * full. */
static u32 add_cell(u32 n, int x, int z, float radius, u32 word, u8 b8, u8 b9, u8 ba, u8 bb, u8 b2)
{
    u8 *c = g_0079FE10[n];
    float *lo = (float *)(c + 0x10), *hi = (float *)(c + 0x20);
    int k;

    c[0] = (u8)x;
    c[1] = (u8)z;
    c[8] = b8;
    c[9] = b9;
    c[10] = ba;
    c[0xB] = bb;
    *(u32 *)(c + 4) = word;
    c[2] = b2;
    lo[0] = (float)x * 500.0f;
    lo[1] = 0.0f;
    lo[2] = (float)z * 500.0f;
    lo[3] = 500.0f;                      /* (the original scales w too: 1 * 500) */
    for (k = 0; k < 4; k++)
        hi[k] = lo[k] + g_00442D50[k];
    for (k = 0; k < 4; k++) {
        ((float *)(c + 0x30))[k] = lo[k];
        ((float *)(c + 0x40))[k] = hi[k];
    }
    ((float *)(c + 0x30))[0] -= radius;
    ((float *)(c + 0x30))[2] -= radius;
    ((float *)(c + 0x40))[0] += radius;
    ((float *)(c + 0x40))[2] += radius;
    return (n + 1) & 0xFF;
}

/* 0x002E45B0, 0x1F8 bytes. Lists the terrain grid's cells with walls in `box` (x0, x1, z0, z1):
 * their count (0x10 at most). */
u32 func_002E45B0(float radius, int *box)
{
    u32 n = 0;
    int x, z;

    for (z = box[2]; z <= box[3]; z++) {
        for (x = box[0]; x <= box[1]; x++) {
            u8 *c;

            if (func_001942E0(x, z) == 0)
                continue;
            c = func_00194450(x, z);
            if (*(u32 *)(c + 0x10) == 0 && c[0xF] == 0)
                continue;
            if (n == 0x10)
                return 0x10;
            n = add_cell(n, x, z, radius, *(u32 *)c, c[0x10], c[0x11], c[0x12], c[0xF], c[0x13]);
        }
    }
    return n;
}

/* 0x002E47B0, 0x1EC bytes. The same for height area `area`'s cells. */
u32 func_002E47B0(float radius, int *box, int area)
{
    u32 n = 0;
    int x, z;

    for (z = box[2]; z <= box[3]; z++) {
        for (x = box[0]; x <= box[1]; x++) {
            u8 *c = func_00194480(area, x, z);

            if (c == 0 || *(u32 *)(c + 8) == 0)
                continue;
            if (n == 0x10)
                return 0x10;
            n = add_cell(n, x, z, radius, *(u32 *)c, c[8], c[9], c[10], 0, c[0xB]);
        }
    }
    return n;
}

/* 0x002E49A0, 0x128 bytes. Lists the cells record `r`'s step crosses (its box grown by the
 * radius + 3, in 500-unit cells, kept on the map): from the height area under its start when
 * the stage has some (game mode 2: area 0), else the terrain grid. Their count. */
u32 func_002E49A0(u8 *r)
{
    float *a = R_FROM(r), *b = R_TO(r), v[4], k = R_RADIUS(r) + 3.0f;
    int box[4], i, area;

    v[0] = MIN(a[0], b[0]) - k;
    v[1] = MAX(a[0], b[0]) + k;
    v[2] = MIN(a[2], b[2]) - k;
    v[3] = MAX(a[2], b[2]) + k;
    for (i = 0; i < 4; i++)
        v[i] = v[i] * 0.002f;
    func_001943B0(v);
    for (i = 0; i < 4; i++)
        box[i] = (int)v[i];
    if (func_001934D0() != 0) {
        area = func_00193570(a);
        if (area != 0)
            return func_002E47B0(R_RADIUS(r), box, area);
    } else if (*(int *)(g_00669D60 + 0x58) == 2) {
        return func_002E47B0(R_RADIUS(r), box, 0);
    }
    return func_002E45B0(R_RADIUS(r), box);
}
