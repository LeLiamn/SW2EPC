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

/* 0x002E1EF0, 0x244 bytes. The +x straight wall (0x002E2140 / 0x002E2600 / 0x002E23A0 below: -x, +z, -z). */
int func_002E1EF0(u8 *r) { return wall(r, 0, 1, g_00442CA0[0]); }
/* 0x002E2140, 0x260 bytes. */
int func_002E2140(u8 *r) { return wall(r, 0, 0, g_00442CA0[2]); }
/* 0x002E2600, 0x250 bytes. */
int func_002E2600(u8 *r) { return wall(r, 2, 1, g_00442CA0[1]); }
/* 0x002E23A0, 0x260 bytes. */
int func_002E23A0(u8 *r) { return wall(r, 2, 0, g_00442CA0[3]); }

/* 0x002E2850 / 0x002E2A70 / 0x002E2C90 / 0x002E2EB0: the diagonal walls. */
/* 0x002E2850, 0x21C bytes. The first diagonal wall (normal 0x442CE0). */ int func_002E2850(u8 *r)
{
    float f8 = (FX - BOX[4]) - 0.1f, f6 = (FZ - CELL_LO[2]) + 0.1f;

    return slant(r, -DX - DZ, f8, f6, f8 + f6, DIAG_SPAN, g_00442CA0[4]);
}

/* 0x002E2A70, 0x220 bytes. */
int func_002E2A70(u8 *r)
{
    float f8 = (FX - CELL_LO[4]) - 0.1f, f6 = (FZ - BOX[6]) - 0.1f;

    return slant(r, DX - DZ, f8, f6, f6 - f8, DIAG_SPAN, g_00442CA0[5]);
}

/* 0x002E2C90, 0x220 bytes. */
int func_002E2C90(u8 *r)
{
    float f8 = (FX - BOX[0]) + 0.1f, f6 = (FZ - CELL_LO[6]) - 0.1f;

    return slant(r, DX + DZ, f8, f6, -f8 - f6, DIAG_SPAN, g_00442CA0[6]);
}

/* 0x002E2EB0, 0x220 bytes. */
int func_002E2EB0(u8 *r)
{
    float f8 = (FX - CELL_LO[0]) + 0.1f, f6 = (FZ - BOX[2]) + 0.1f;

    return slant(r, DZ - DX, f8, f6, f8 - f6, DIAG_SPAN, g_00442CA0[7]);
}

/* 0x002E30D0 / 0x002E32D0 / 0x002E34D0 / 0x002E36D0: the corners between two walls. */
/* 0x002E30D0, 0x200 bytes. The first corner between two walls (normal 0x442CE0). */ int func_002E30D0(u8 *r)
{
    float f9 = FX - BOX[4], f6 = FZ - CELL_LO[6];

    return slant(r, -DX - DZ, f9, f6, f9 + f6, R_RADIUS(r), g_00442CA0[4]);
}

/* 0x002E32D0, 0x1FC bytes. The second corner between two walls (normal 0x442CF0). */ int func_002E32D0(u8 *r)
{
    float f9 = FX - CELL_LO[0], f6 = FZ - BOX[6];

    return slant(r, DX - DZ, f9, f6, f6 - f9, R_RADIUS(r), g_00442CA0[5]);
}

/* 0x002E34D0, 0x200 bytes. */
int func_002E34D0(u8 *r)
{
    float f9 = FX - BOX[0], f6 = FZ - CELL_LO[2];

    return slant(r, DX + DZ, f9, f6, -f9 - f6, R_RADIUS(r), g_00442CA0[6]);
}

/* 0x002E36D0, 0x200 bytes. */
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

/* ---- The same tests against the stage units' collision boxes ---- */

/* Stage units: 0x70-byte records (scratchpad +0x1D0: +0x54 kind, +0x56 first box, +0x5B turn,
 * +0x5C nodes shown, +0x65 test kinds, +0x66 shape, +0x69 state); their boxes (+0x1D4: lo +0,
 * hi +0x10). */
#define SUNIT(k) ((u8 *)PS2_PTR(*(u32 *)SP(0x1D0)) + (k) * 0x70)
#define SBOX(i) ((float *)PS2_PTR(*(u32 *)SP(0x1D4)) + (i) * 8)
#define SUNIT_BOX(u) SBOX(*(u16 *)((u) + 0x56))
#define ACTIVE(u, bit) (((u)[0x65] & (bit)) != 0 && ((u)[0x69] & 2) == 0)

/* Runs the straight walls (+x, +z, -x, -z) of the table: whether one hit (flag 0x10 set; all four
 * are run unless `first`). */
static int box_walls(u8 *r, int first)
{
    int i, hit = 0;

    for (i = 0; i < 4; i++) {
        if (((int (*)(u8 *))PS2_FUNC(g_00442D20[i * 2]))(r) != 0) {
            R_FLAGS(r) |= 0x10;
            hit = 1;
            if (first)
                return 1;
        }
    }
    return hit;
}

/* The same for the four corners. */
static int box_corners(u8 *r, int first)
{
    int i, hit = 0;

    for (i = 0; i < 4; i++) {
        if (((int (*)(u8 *))PS2_FUNC(g_00442D40[i]))(r) != 0) {
            R_FLAGS(r) |= 0x10;
            hit = 1;
            if (first)
                return 1;
        }
    }
    return hit;
}

/* Sets the box `b` up as the cell to test: its size (+0.2), its corners, the box grown by the
 * radius along x and z into `grown`. */
static void box_cell(u8 *r, float *b, float *grown)
{
    int k;

    for (k = 0; k < 8; k++)
        grown[k] = b[k];
    grown[0] -= R_RADIUS(r);
    grown[2] -= R_RADIUS(r);
    grown[4] += R_RADIUS(r);
    grown[6] += R_RADIUS(r);
    *(u32 *)SP(0x71C) = PS2_ADDR(grown);
    SPF(0x710) = (b[4] - b[0]) + 0.2f;
    SPF(0x714) = (b[6] - b[2]) + 0.2f;
    *(u32 *)SP(0x718) = PS2_ADDR(b);
}

/* 0x0020B410, 0x120 bytes. Record `r` against box `b`'s walls and corners. */
void func_0020B410(u8 *r, u8 *box)
{
    float *b = (float *)box;
    float grown[8];

    box_cell(r, b, grown);
    box_walls(r, 0);
    box_corners(r, 0);
}

/* 0x0020B2B0, 0x15C bytes. The same, stopping at the first hit, when the step starts or ends at
 * or above the box's bottom. */
void func_0020B2B0(u8 *r, u8 *box)
{
    float *b = (float *)box;
    float grown[8];

    if (!(b[1] <= R_FROM(r)[1] || b[1] <= R_TO(r)[1]))
        return;
    box_cell(r, b, grown);
    if (box_walls(r, 1) == 0)
        box_corners(r, 1);
}

/* 0x0020AFF0, 0x120 bytes. A low box (stepped over when the step ends above its top + range):
 * its walls only, the box grown by the radius on both sides of the cell. */
void func_0020AFF0(u8 *r, u8 *box)
{
    float *b = (float *)box;
    float grown[8], k;
    int i;

    if (!(R_TO(r)[1] <= b[5] + *(float *)(r + 0x10)))
        return;
    for (i = 0; i < 8; i++)
        grown[i] = b[i];
    grown[0] -= R_RADIUS(r);
    grown[2] -= R_RADIUS(r);
    grown[4] += R_RADIUS(r);
    grown[6] += R_RADIUS(r);
    k = (R_RADIUS(r) + 0.1f) * 2.0f;
    SPF(0x710) = k + (b[4] - b[0]);
    SPF(0x714) = k + (b[6] - b[2]);
    *(u32 *)SP(0x718) = PS2_ADDR(grown);
    *(u32 *)SP(0x71C) = PS2_ADDR(grown);
    box_walls(r, 1);
}

/* Whether point `p` is inside box `b` (strictly). */
static int in_box(const float *p, const float *b)
{
    return p[0] < b[4] && p[1] < b[5] && p[2] < b[6] && b[0] < p[0] && b[1] < p[1] && b[2] < p[2];
}

/* After the walls: a step starting or ending inside the box is a hit there (flag 0x10). */
static void inside_test(u8 *r, const float *b)
{
    float *p = R_FROM(r);
    int c;

    if (in_box(p, b)) {
        R_FLAGS(r) |= 0x10;
        for (c = 0; c < 4; c++)
            R_POINT(r)[c] = p[c];
    }
    p = R_TO(r);
    if (in_box(p, b)) {
        R_FLAGS(r) |= 0x10;
        for (c = 0; c < 4; c++)
            R_POINT(r)[c] = p[c];
    }
}

/* 0x0020C080, 0x328 bytes. Record `r` against stage unit `u`'s node boxes from `b` (nodes shown,
 * of kind 2 by 0x001FF2C0 with its info byte 2; none when info byte 1 is 0): walls, corners and
 * the inside test. */
void func_0020C080(u8 *r, float *b, u8 *u)
{
    u16 k = *(u16 *)(u + 0x54);
    u8 *e = func_001FF140(k), *n;
    u32 shown = *(u32 *)(u + 0x5C), i, j;
    int m2 = func_001FF100(k, 2);

    if (func_001FF100(k, 1) == 0)
        return;
    n = e + 0x30;
    for (i = 0; i < *(u16 *)(e + 4); i++, n = func_001FF230(n)) {
        u32 count;

        if ((shown & 1 << i) == 0)
            continue;
        count = func_00207D80(*(u16 *)n);
        if (func_001FF2C0((u16 *)n, m2) != 2) {
            b += count * 8;
            continue;
        }
        for (j = 0; j < count; j++, b += 8) {
            func_0020B410(r, (u8 *)b);
            inside_test(r, b);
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

/* 0x0020D6D0, 0x398 bytes. Object test kind 2 (test bit 4, not closed): a hit (walls or the
 * inside test; shape 5 by its nodes) marks the unit hit (0x001F4FB0 on the current layer) and
 * queues it with a value of 0.3 (0.15 for an object that opens and is not open yet); the record
 * is then cleared. */
void func_0020D6D0(u8 *r, int k)
{
    u8 *u = SUNIT(k);
    float v;

    if (!ACTIVE(u, 0x10) || (u[0x69] & 1) != 0 || u[0x66] == 4 || u[0x66] == 0)
        return;
    if (u[0x66] == 5) {
        func_0020C080(r, SUNIT_BOX(u), u);
    } else {
        func_0020B410(r, (u8 *)SUNIT_BOX(u));
        if ((~R_FLAGS(r) & 0xF0) != 0)
            inside_test(r, SUNIT_BOX(u));
    }
    if ((R_FLAGS(r) & 0xF0) != 0) {
        v = 0.3f;
        if ((u[0x69] & 8) != 0) {
            u32 c = func_001FF100(*(u16 *)(u + 0x54), 10) & 0xFF;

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

/* 0x0020AEA0, 0x150 bytes. A soft hit on box `b`'s top: the point tested (the start for flag
 * 0x8000, the hit point after a hit, else the end) at or below the top + range and within the box
 * (grown by the radius - 0.2, 0.1 more along x and z): flag 0x100, the top kept at +0x1C. */
static void func_0020AEA0(u8 *r, u8 *box)
{
    float lo[4], hi[4];                  /* the box grown by the radius */
    float *b = (float *)box;
    float top = b[5] + *(float *)(r + 0x10);
    float k;
    float *p;
    float *l, *h;
    int c;
    int in;
    int in_x;
    int in_z;

    if ((R_FLAGS(r) & 0x8000) != 0)
        p = R_FROM(r);
    else if ((R_FLAGS(r) & 0xFF) != 0)
        p = R_POINT(r);
    else
        p = R_TO(r);
    if (!(p[1] <= top))
        return;
    k = R_RADIUS(r) - 0.2f;
    for (c = 0, l = lo, h = hi; c < 4; c++, b++) {
        *l++ = b[0] - k;
        *h++ = b[4] + k;
    }
    in_z = 0;
    in_x = 0;
    in = 0;
    if (p[0] < hi[0] + 0.1f && p[2] < hi[2] + 0.1f)
        in = 1;
    if (in && lo[0] - 0.1f < p[0])
        in_x = 1;
    if (in_x && lo[2] - 0.1f < p[2])
        in_z = 1;
    if (in_z) {
        R_FLAGS(r) |= 0x100;
        *(float *)(r + 0x1C) = top;
    }
}

/* 0x0020AD40, 0x158 bytes. Box `b`'s walls (grown on both sides, as 0x0020AFF0) when the step
 * is not wholly below or above it. */
void func_0020AD40(u8 *r, u8 *box)
{
    float *b = (float *)box, grown[8], k;
    int i;

    if (R_FROM(r)[1] < b[1]) {
        if (R_TO(r)[1] < b[1])
            return;
    } else if (b[5] < R_FROM(r)[1] && b[5] < R_TO(r)[1]) {
        return;
    }
    for (i = 0; i < 8; i++)
        grown[i] = b[i];
    grown[0] -= R_RADIUS(r);
    grown[2] -= R_RADIUS(r);
    grown[4] += R_RADIUS(r);
    grown[6] += R_RADIUS(r);
    k = (R_RADIUS(r) + 0.1f) * 2.0f;
    SPF(0x710) = k + (b[4] - b[0]);
    SPF(0x714) = k + (b[6] - b[2]);
    *(u32 *)SP(0x718) = PS2_ADDR(grown);
    *(u32 *)SP(0x71C) = PS2_ADDR(grown);
    box_walls(r, 1);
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

/* 0x0020B110, 0x1A0 bytes. A step (radius 0.1 or more, no hit yet) whose start or end is at or
 * above box `b`'s bottom and that ends inside the box grown by the radius (x, z): pushed out
 * by 0x002E1A20. */
void func_0020B110(u8 *r, u8 *box)
{
    float *b = (float *)box, grown[8], *p;
    int k;

    if (!(b[1] <= R_FROM(r)[1] || b[1] <= R_TO(r)[1]))
        return;
    if (!(0.1f <= R_RADIUS(r)) || (R_FLAGS(r) & 0x80FF) != 0)
        return;
    for (k = 0; k < 8; k++)
        grown[k] = b[k];
    grown[0] -= R_RADIUS(r);
    grown[2] -= R_RADIUS(r);
    grown[4] += R_RADIUS(r);
    grown[6] += R_RADIUS(r);
    p = R_TO(r);
    if (p[0] < grown[4] && p[1] < grown[5] && p[2] < grown[6] && grown[0] < p[0]
        && grown[1] < p[1] && grown[2] < p[2]) {
        *(u32 *)SP(0x71C) = PS2_ADDR(grown);
        SPF(0x710) = (b[4] - b[0]) + 0.2f;
        SPF(0x714) = (b[6] - b[2]) + 0.2f;
        *(u32 *)SP(0x718) = PS2_ADDR(b);
        func_002E1A20(r);
    }
}

/* 0x002E4340, 0x26C bytes. A step ending (pushed by the radius along its direction) in a
 * blocked area cell (0x00190590 kind 2) from a free one: the wall between them (direction by
 * 0x0018C320, 0-7) tested by its test of 0x00442D20 against the cell's box (5000 wide, grown
 * by the radius); its result, else 0. */
int func_002E4340(u8 *r)
{
    float x = R_TO(r)[0], z = R_TO(r)[2], cell[8], g[8];
    u8 to[2], from[2];
    int k, i;

    x = 0.0f < STEP[4] ? x + R_RADIUS(r) : x - R_RADIUS(r);
    z = 0.0f < STEP[6] ? z + R_RADIUS(r) : z - R_RADIUS(r);
    to[0] = (u8)((int)x / 5000);
    to[1] = (u8)((int)z / 5000);
    if (func_00190590(to, 2) == 0)
        return 0;
    from[0] = (u8)((int)R_FROM(r)[0] / 5000);
    from[1] = (u8)((int)R_FROM(r)[2] / 5000);
    if (func_00190590(from, 2) != 0)
        return 0;
    k = func_0018C320(to, from);
    if (k >= 8)
        return 0;
    SPF(0x714) = 5000.05f;
    SPF(0x710) = 5000.05f;
    cell[0] = (float)to[0] * 5000.0f + 2500.0f - 2500.0f;
    cell[1] = 0.0f;
    cell[2] = (float)to[1] * 5000.0f + 2500.0f - 2500.0f;
    cell[3] = 1.0f;
    cell[4] = (float)to[0] * 5000.0f + 2500.0f + 2500.0f;
    cell[5] = 0.0f;
    cell[6] = (float)to[1] * 5000.0f + 2500.0f + 2500.0f;
    cell[7] = 1.0f;
    for (i = 0; i < 8; i++)
        g[i] = cell[i];
    g[0] -= R_RADIUS(r);
    g[2] -= R_RADIUS(r);
    g[4] += R_RADIUS(r);
    g[6] += R_RADIUS(r);
    *(u32 *)SP(0x718) = PS2_ADDR(cell);
    *(u32 *)SP(0x71C) = PS2_ADDR(g);
    return ((int (*)(u8 *))PS2_FUNC(g_00442D20[k]))(r);
}

/* 0x002E1A20, 0x4CC bytes. Pushes record `r`'s end out of the cell (corners at SP 0x718, the
 * grown box at SP 0x71C) through its nearest side or corner: the push is the radius scaled by
 * how high the end is in the box (from 50 below its bottom, over the ground-capped height,
 * x 1.2, at most the radius; corners by 1/sqrt 2, skipped when the end is a radius off the
 * corner's diagonal); the point and that side's normal kept, flag 0x20. */
void func_002E1A20(u8 *r)
{
    float *p = R_TO(r), *c = CELL_LO, *g = BOX, h, k, push, x, z;
    const float s = 0.70710677f;
    int n, i;

    h = func_001F2B70((u8 *)p);
    h = MIN(h, g[5]) - g[1];
    k = R_RADIUS(r);
    push = (((p[1] - g[1]) - -50.0f) / MAX(h, 0.1f)) * 1.2f * k;
    push = MIN(push, k);
    for (i = 0; i < 4; i++)
        R_POINT(r)[i] = p[i];
    x = p[0];
    if (x < c[0] + 0.1f) {
        z = p[2];
        if (z < c[2] + 0.1f) {
            if (R_RADIUS(r) <= (c[2] + (c[0] - x)) - z)
                return;
            R_POINT(r)[0] = MIN(x, c[0] - push * s);
            R_POINT(r)[2] = MIN(p[2], c[2] - push * s);
            n = 6;
        } else if (c[6] - 0.1f < z) {
            if (R_RADIUS(r) <= (z + (c[0] - x)) - c[6])
                return;
            R_POINT(r)[0] = MIN(x, c[0] - push * s);
            R_POINT(r)[2] = MAX(p[2], c[6] + push * s);
            n = 5;
        } else {
            R_POINT(r)[0] = MIN(x, c[0] - push);
            n = 0;
        }
    } else if (c[4] - 0.1f < x) {
        z = p[2];
        if (z < c[2] + 0.1f) {
            if (R_RADIUS(r) <= (c[2] + (x - c[4])) - z)
                return;
            R_POINT(r)[0] = MAX(x, c[4] + push * s);
            R_POINT(r)[2] = MIN(p[2], c[2] - push * s);
            n = 7;
        } else if (c[6] - 0.1f < z) {
            if (R_RADIUS(r) <= (z + (x - c[4])) - c[6])
                return;
            R_POINT(r)[0] = MAX(x, c[4] + push * s);
            R_POINT(r)[2] = MAX(p[2], c[6] + push * s);
            n = 4;
        } else {
            R_POINT(r)[0] = MAX(x, c[4] + push);
            n = 2;
        }
    } else {
        z = p[2];
        if (z < c[2] + 0.1f) {
            R_POINT(r)[2] = MIN(z, c[2] - push);
            n = 1;
        } else if (c[6] - 0.1f < z) {
            R_POINT(r)[2] = MAX(z, c[6] + push);
            n = 3;
        } else if (SPF(0x714) < SPF(0x710)) {
            if ((c[2] + c[6]) * 0.5f < z) {
                R_POINT(r)[2] = MAX(z, c[6] + push);
                n = 3;
            } else {
                R_POINT(r)[2] = MIN(z, c[2] - push);
                n = 1;
            }
        } else if ((c[0] + c[4]) * 0.5f < x) {
            R_POINT(r)[0] = MAX(x, c[4] + push);
            n = 2;
        } else {
            R_POINT(r)[0] = MIN(x, c[0] - push);
            n = 0;
        }
    }
    for (i = 0; i < 4; i++)
        R_NORMAL(r)[i] = g_00442CA0[n][i];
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
