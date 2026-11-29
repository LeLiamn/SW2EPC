/*
 * battle_units.c - the battlefield's unit and effect managers (original source file unknown;
 * 0x001724C0-0x0017C0CC, between unit_touch.c and the camera shake). Only the simple functions
 * are written so far.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses. Units are reached by offset as in unit.c.
 */

#define SW2E_FILE_BATTLE_UNITS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

typedef u8 Unit;

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

/* The unit's state flags at +0x198, reached as a member (the original reloads it from the unit
 * each time instead of keeping its address). */
typedef struct {
    u8 pad[0x198];
    Bits8 f198;
} UnitFlags;

#define F198(u, n) (((UnitFlags *)(u))->f198.f##n)

float fabsf(float x);

/* A list of units found in an area of the battlefield grid. */
typedef struct {
    Unit *found[0xA0];
    u32 count;               /* +0x280 */
} UnitList;

extern u8 g_00574DE0[][0x630];           /* the units */
extern u8 g_005ADD80[0x40][0xC0];        /* the effect records */
extern u8 g_005B2BB0[];                  /* the battlefield's unit grid */
extern u32 g_0045D2BC;                   /* (small data) the next effect record to try */
extern u32 g_0045D2C0;                   /* (small data) */
extern u8 g_005B4DF0[0x10], g_005B5030[0x10];   /* flag bytes (bit 0) in larger objects */

void func_00173430(Unit *u);
u32 func_0017E560(u8 *grid, UnitList *out, float *box);
void func_00178250(void);
void func_002A7A50(void);
void func_00178460(void);
void func_00179700(int a);

/* 0x00173970, 0xFC bytes, matching. Runs func_00173430 for every unit on the field (flag 2 of +0x198)
 * that is not hidden (or is a bodyguard of kind 1 or 2), not riding (except actions 0x55, 0x56,
 * 0x60, 0x61), not in states 0x3D-0x3F, with flag 0x10 of +0x198. */
void func_00173970(void)
{
    int k;
    UnitFlags *u = (UnitFlags *)g_00574DE0[0];

    for (k = 0; k < 0x8F; k++, u = (UnitFlags *)((u8 *)u + 0x630)) {
        u16 a;

        if (!u->f198.f1)
            continue;
        if (BIT(u, 0x19C, 7) && (U8(u, 0x15A) == 0 || U8(u, 0x15A) == 3))
            continue;
        if (PTR(u, 0x288) != 0) {
            a = U16(PTR(u, 0x210), 0);
            if (a != 0x55 && a != 0x56 && a != 0x60 && a != 0x61)
                continue;
        }
        if ((u32)(S32(u, 0x118) - 0x3D) > 2 && u->f198.f4)
            func_00173430((Unit *)u);
    }
}

/* The unit grid's quad tree: nodes of (x, -, z, -, half size, unit, -, -, four children). */
#define QN_F(n, i) (((float *)(n))[i])
#define QN_CHILD(n, i) (*(u32 *)((n) + 0x20 + (i) * 4))

/* 0x0017E360, 0x1FC bytes. Adds node `n`'s unit to `out` (up to 0x9F), then walks the
 * children whose quarter meets `box` (x lo/hi, z lo/hi). Returns the last unit word read (the
 * original leaves it in a0, which its caller then uses as its loop counter). */
static u32 quad_walk(int a, UnitList *out, u8 *n, float *box)
{
    u32 last = *(u32 *)(n + 0x14);
    float h;

    if (out->count < 0x9F) {
        out->found[out->count] = (Unit *)PS2_PTR(last);
        out->count++;
    }
    h = QN_F(n, 4);
    if (QN_CHILD(n, 0) != 0 && box[1] > QN_F(n, 0) - h && box[3] > QN_F(n, 2) - h)
        last = quad_walk(a, out, (u8 *)PS2_PTR(QN_CHILD(n, 0)), box);
    h = QN_F(n, 4);
    if (QN_CHILD(n, 1) != 0 && box[0] < QN_F(n, 0) + h && box[3] > QN_F(n, 2) - h)
        last = quad_walk(a, out, (u8 *)PS2_PTR(QN_CHILD(n, 1)), box);
    h = QN_F(n, 4);
    if (QN_CHILD(n, 2) != 0 && box[1] > QN_F(n, 0) - h && box[2] < QN_F(n, 2) + h)
        last = quad_walk(a, out, (u8 *)PS2_PTR(QN_CHILD(n, 2)), box);
    h = QN_F(n, 4);
    if (QN_CHILD(n, 3) != 0 && box[0] < QN_F(n, 0) + h && box[2] < QN_F(n, 2) + h)
        last = quad_walk(a, out, (u8 *)PS2_PTR(QN_CHILD(n, 3)), box);
    return last;
}

/* 0x0017E560, 0x98 bytes. The units of grid `grid` near `box` into `out` (the tree from its
 * root +4, then the extra units +0x1E10.. - only the first one in practice, see quad_walk);
 * their count, 0 without a tree. */
u32 func_0017E560(u8 *grid, UnitList *out, float *box)
{
    int i;

    if (*(u32 *)(grid + 4) == 0)
        return 0;
    i = (int)quad_walk(0, out, (u8 *)PS2_PTR(*(u32 *)(grid + 4)), box);
    do {
        u32 w = *(u32 *)(grid + 0x1E10);

        if (w != 0 && out->count < 0x9F) {
            out->found[out->count] = (Unit *)PS2_PTR(w);
            out->count++;
        }
        i++;
        grid += 4;
    } while (i < 8);
    return out->count;
}

/* 0x001748B0, 0x188 bytes. The first unit on the field near `u` (within `r` flat and `h`
 * high, found in the grid) with a model and mount kind (+0x155) `kind`; 0 for none. */
Unit *func_001748B0(float r, float h, Unit *u, u32 kind)
{
    UnitList list;
    float box[4], e;
    u32 k;

    e = h + F32(PTR(u, 0x114), 0x88);
    box[0] = F32(u, 0x40) - e;
    box[1] = F32(u, 0x40) + e;
    box[2] = F32(u, 0x48) - e;
    list.count = 0;
    box[3] = F32(u, 0x48) + e;
    func_0017E560(g_005B2BB0, &list, box);
    for (k = 0; k < list.count; k++) {
        u8 *v = list.found[k];

        if (BIT(v, 0x198, 1) && PTR(v, 0x11C) != 0 && v != u && kind == U8(v, 0x155)
            && fabsf(F32(u, 0x44) - F32(v, 0x44)) <= h) {
            float x = F32(u, 0x40) - F32(v, 0x40), z = F32(u, 0x48) - F32(v, 0x48);

            if (x * x + z * z < r * r)
                return v;
        }
    }
    return 0;
}

/* 0x00177ED0, 0xA4 bytes. Takes the next effect record not locked (flag 4 of +0x8C), in turn;
 * one still playing (flag 1) is stopped first. */
u8 *func_00177ED0(void)
{
    u8 *r;

    for (;;) {
        r = g_005ADD80[g_0045D2BC];
        if (!BIT(r, 0x8C, 2))
            break;
        g_0045D2BC = g_0045D2BC + 1;
        if (g_0045D2BC > 0x3F)
            g_0045D2BC = 0;
    }
    if (BIT(r, 0x8C, 0))
        func_001AE090(r);
    g_0045D2BC = g_0045D2BC + 1;
    if (g_0045D2BC > 0x3F)
        g_0045D2BC = 0;
    return r;
}

extern u8 g_005B4BC0[2][0x240];          /* the two players' cursors (bit 0 of +0x230: on) */
extern u8 g_005AD490[0x8F][0x10], g_005ACBA0[0x8F][0x10];   /* per unit: two cleared pairs */
extern u8 g_005B0D80[];                  /* the battlefield's second grid */
extern u32 g_0045D2A4, g_0045D2A8, g_0045D2AC, g_0045D2B0, g_0045D2B4;   /* (small data) */
extern u32 g_0045D2C4;                   /* (small data) 0x33 at start */
extern float g_0045CC7C;                 /* (small data) a speed scale, 1.0 at start */
extern int g_0045CC84;                   /* (small data) 0xF at start */
#define SP_168 (*(u32 *)PS2_PTR(0x70000168))   /* (scratchpad) copy of g_0045D2C4 */
extern u32 g_0045D2B8;                   /* (small data) the number of units drawn */
extern Unit *g_00574DA0[];               /* the units to draw */
extern int g_0045D2C8;                   /* (small data) the side in the duel view */
void func_0017A920(u8 *c);

/* 0x00177F80, 0x238 bytes. Starts the battlefield managers: the sub-managers, the 64 effect
 * records, both players' cursors, the 143 units (reset and given their slot numbers), the two
 * grids, then the counters and the draw list. */
void func_00177F80(void)
{
    int i;
    u8 *e;
    u32 *q;

    func_0024BCA0();
    func_001BC8C0();
    func_0017C4A0();
    func_0016CD30();
    func_002A79C0();
    func_001AE4F0();
    for (i = 0, e = g_005ADD80[0]; i < 0x40; i++, e += 0xC0) {
        U32(e, 0x70) = 0;
        U32(e, 0x88) = 0;
        BIT(e, 0x8C, 0) = 0;
        BIT(e, 0x8C, 1) = 0;
        BIT(e, 0x8C, 2) = 0;
        BIT(e, 0x8C, 3) = 0;
        U32(e, 0x90) = 0;
        U32(e, 0xA4) = 0;
        U16(e, 0x96) = 3;
        *(unsigned long long *)(e + 0xB0) = 0;
        U32(e, 0xAC) = 0;
        U32(e, 0xA0) = 0;
        U32(e, 0x98) = 0;
        U32(e, 0x9C) = 0;
        U32(e, 0xB8) = 0;
        S16(e, 0x94) = (short)i;
    }
    g_0045D2BC = 0;
    for (i = 0; i < 2; i++) {
        func_0017A920(g_005B4BC0[i]);
        BIT(g_005B4BC0[i], 0x230, 0) = 0;
    }
    for (i = 0; i < 0x8F; i++) {
        func_00164680(g_00574DE0[i]);
        U32(g_005AD490[i], 0) = 0;
        U32(g_005AD490[i], 4) = 0;
        func_001646C0(g_00574DE0[i], (u8)i);
        U32(g_005ACBA0[i], 0) = 0;
        U32(g_005ACBA0[i], 4) = 0;
    }
    g_0045D2AC = 0;
    g_0045D2B0 = 0;
    g_0045D2B4 = 0;
    func_0017E140((u32 *)g_005B2BB0);
    func_0017E140((u32 *)g_005B0D80);
    g_0045CC7C = 1.0f;
    g_0045D2A4 = 0;
    g_0045D2C8 = 0;
    g_0045D2C4 = 0x33;
    SP_168 = 0x33;
    g_0045CC84 = 0xF;
    g_0045D2A8 = 0;
    g_0045D2B8 = 0;
    for (i = 0, q = (u32 *)g_00574DA0; i < 0xF; i += 5, q += 5) {
        q[0] = 0;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0;
        q[4] = 0;
    }
}

/* 0x001781C0, 0x88 bytes, matching. Shuts the battlefield managers down. */
void func_001781C0(void)
{
    func_00178460();
    func_001BCE60();
    func_0017C5C0();
    func_001AE530();
    func_002A7A50();
    func_0016CE80();
    func_0024BE90();
    g_0045D2C0 = 0;
    BIT(g_005B4DF0, 0, 0) = 0;
    BIT(g_005B5030, 0, 0) = 0;
}

/* 0x00178460, 0x80 bytes, matching. Resets the battlefield managers. */
void func_00178460(void)
{
    func_00178250();
    func_002A7D90();
    func_001BCF00();
    func_0017C640();
    func_0024BF60();
    func_0016CEB0();
    g_0045D2C0 = 0;
    BIT(g_005B4DF0, 0, 0) = 0;
    BIT(g_005B5030, 0, 0) = 0;
}

/* 0x001796D0, 0x2C bytes, matching. func_00179700(0) unless func_0032E7B0 says otherwise. */
void func_001796D0(void)
{
    if (func_0032E7B0() == 0)
        func_00179700(0);
}

typedef unsigned long long u64;

#define g_70000158 PS2_GETP(u32 *, 0x70000158)         /* the DMA chain's write cursor */
#define g_70000158_SET(v) PS2_SETP(0x70000158, v)

extern u32 g_0045D2B8;                   /* (small data) the number of units drawn */
extern Unit *g_00574DA0[];               /* the units to draw */
extern int g_0045D2C8;                   /* (small data) the side in the duel view */
extern int g_0045CC80;                   /* (small data) */

int func_00100FB0(void);                 /* the screen width */
int func_00100FC0(void);                 /* the screen height */
float func_00100FD0(void);
float func_00136D70(float a);            /* tanf? */

/* 0x0017A350, 0xAC bytes, matching. Draws the units of the draw list. */
void func_0017A350(void)
{
    u32 k;
    int mode = func_001F2450();

    func_0014FCB0((unsigned char *)PS2_PTR(g_0045D2C0));
    func_0014FE00();
    func_001500E0(100);
    if (g_0045D2B8 != 0) {
        for (k = 0; k < g_0045D2B8; k++) {
            Unit *u = g_00574DA0[k];

            if (u != 0) {
                func_002AD960(u);
                func_001698D0(u, mode);
            }
        }
    }
}

/* The GS packet setting both scissor registers to `s`. */
static inline void set_scissor(u64 s)
{
    u32 *d = g_70000158;
    u64 *q;

    d[0] = 0x10000003;
    d[1] = 0;
    d[2] = 0x13000000;
    d[3] = 0x50000003;
    q = (u64 *)(d + 4);
    q[0] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = s;
    q[3] = 0x40;
    q[4] = s;
    q[5] = 0x41;
    g_70000158_SET((u32 *)(q + 6));
}

/* 0x0017A400, 0x130 bytes. Limits drawing to the top (`bottom` 0) or bottom half of the
 * screen (the two-player split). */
void func_0017A400(int bottom)
{
    int w = func_00100FB0(), y0, y1;

    if (bottom == 0) {
        y0 = 0;
        y1 = func_00100FC0() / 2;
    } else {
        y0 = func_00100FC0() / 2;
        y1 = func_00100FC0();
    }
    set_scissor((u64)(y1 - 1) << 48 | (u64)(w - 1) << 16 | (u64)y0 << 32);
}

/* 0x0017A530, 0x104 bytes. Draws on the whole screen again. */
void func_0017A530(void)
{
    u32 *d = g_70000158;
    u64 *q;

    d[0] = 0x10000003;
    d[1] = 0;
    d[2] = 0x13000000;
    d[3] = 0x50000003;
    q = (u64 *)(d + 4);
    q[0] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = (u64)(func_00100FB0() - 1) << 16 | (u64)(func_00100FC0() - 1) << 48;
    q[3] = 0x40;
    q[4] = (u64)(func_00100FB0() - 1) << 16 | (u64)(func_00100FC0() - 1) << 48;
    q[5] = 0x41;
    g_70000158_SET((u32 *)(q + 6));
}

/* 0x0017A640, 0x78 bytes. Takes every unit's model away (end of a battle). */
void func_0017A640(void)
{
    u8 *u = g_00574DE0[0];
    int k;

    for (k = 0; k < 0x8F; k++, u += 0x630) {
        if (BIT(u, 0x198, 1) && PTR(u, 0x11C) != 0)
            func_00165560(u);
    }
    g_0045D2C8 = 0;
    g_0045CC80 = 8;
}

/* The identity matrix. */
static inline void identity(float *m)
{
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i * 4 + k] = i == k ? 1.0f : 0.0f;
}

/* 0x0017A6C0, 0x78 bytes. A perspective matrix: screen `w` x `h` at distance `d`, depth from
 * `n` to `f`. */
void func_0017A6C0(float w, float h, float d, float n, float f, float *m)
{
    identity(m);
    m[0] = d / w;
    m[5] = d / h;
    m[10] = (f + n) / (f - n);
    m[14] = f * n * -2.0f / (f - n);
    m[11] = 1.0f;
    m[15] = 0.0f;
}

/* 0x0017A740, 0x64 bytes. The matrix from view space to the screen: scales `sx` x `kx`,
 * `sy` x `ky`, centre (`cx`, `cy`), depth `zf` / `zn` to the middle of the range. */
void func_0017A740(float sx, float sy, float kx, float ky, float cx, float cy, float zf,
                   float zn, float *m)
{
    identity(m);
    m[0] = sx * kx;
    m[5] = sy * ky;
    m[10] = (-zn + zf) * 0.5f;
    m[14] = (zn + zf) * 0.5f;
    m[12] = cx;
    m[13] = cy;
}

float sqrtf(float x);
float sinf(float x);
float cosf(float x);

/* 3-vector helpers of the camera code (VU0 macro code in the original). */
static void v_cross(float *o, const float *a, const float *b)
{
    float x = a[1] * b[2] - a[2] * b[1], y = a[2] * b[0] - a[0] * b[2], z = a[0] * b[1] - a[1] * b[0];

    o[0] = x;
    o[1] = y;
    o[2] = z;
    o[3] = 0.0f;
}

static void v_normalize(float *o, const float *a)
{
    float q = 1.0f / sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);

    o[0] = a[0] * q;
    o[1] = a[1] * q;
    o[2] = a[2] * q;
    o[3] = 0.0f;
}

/* out = a x b (4x4, row vectors). */
static void m_mul(float *out, const float *a, const float *b)
{
    float t[16];
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            t[i * 4 + k] = a[i * 4] * b[k] + a[i * 4 + 1] * b[4 + k] + a[i * 4 + 2] * b[8 + k]
                           + a[i * 4 + 3] * b[12 + k];
    for (i = 0; i < 16; i++)
        out[i] = t[i];
}

/* 0x0017A7B0, 0x170 bytes. The camera (look-at) matrix `m`: eye `p`, forward `zd`, up `yd`
 * (the layout of Sony's VU0 library camera matrix: axes x = up x forward, z = forward,
 * y = z x x, placed at the eye, then inverted). */
void func_0017A7B0(float *m, const float *p, const float *zd, const float *yd)
{
    float xd[4];
    int i;

    identity(m);
    v_cross(xd, yd, zd);
    v_normalize(m, xd);
    v_normalize(m + 8, zd);
    v_cross(m + 4, m + 8, m);
    m[12] = p[0];
    m[13] = p[1];
    m[14] = p[2];
    /* inverse of an orthonormal placement: transposed axes, translation -(p . axis) */
    {
        float r[12], q[3];

        for (i = 0; i < 12; i++)
            r[i] = m[i];
        q[0] = m[12];
        q[1] = m[13];
        q[2] = m[14];
        for (i = 0; i < 3; i++) {
            m[i * 4] = r[i];
            m[i * 4 + 1] = r[4 + i];
            m[i * 4 + 2] = r[8 + i];
            m[i * 4 + 3] = 0.0f;
            m[12 + i] = -(q[0] * r[i * 4] + q[1] * r[i * 4 + 1] + q[2] * r[i * 4 + 2]);
        }
        m[15] = 1.0f;
    }
}

/* 0x0017A920, 0x158 bytes. A camera object's defaults: eye 100 behind the origin, the screen
 * centre 2048 x 2048, a 15-degree view angle with its distance for a 224 view height, depth
 * from 64 to 50000, far clip 10000 (4500 with flag 4, just cleared). */
void func_0017A920(u8 *c)
{
    F32(c, 0x1C0) = 0.0f;
    F32(c, 0x1C4) = 0.0f;
    F32(c, 0x1C8) = -100.0f;
    F32(c, 0x1CC) = 1.0f;
    F32(c, 0x1D0) = 0.0f;
    F32(c, 0x1D4) = 0.0f;
    F32(c, 0x1D8) = 0.0f;
    F32(c, 0x1DC) = 1.0f;
    F32(c, 0x1F0) = 0.0f;
    F32(c, 0x1F4) = 0.0f;
    F32(c, 0x1F8) = 512.0f;
    F32(c, 0x1FC) = func_00100FD0();
    F32(c, 0x200) = 2048.0f;
    F32(c, 0x204) = 2048.0f;
    F32(c, 0x208) = 0.8f;
    F32(c, 0x20C) = func_00100FD0() / 480.0f;
    F32(c, 0x210) = 64.0f;
    F32(c, 0x214) = 50000.0f;
    F32(c, 0x218) = 2047.9688f;
    F32(c, 0x21C) = 2047.9688f;
    F32(c, 0x220) = 0.0f;
    F32(c, 0x224) = 0.2617994f;
    BIT(c, 0x230, 1) = 0;
    F32(c, 0x22C) = 112.0f;
    F32(c, 0x228) = F32(c, 0x22C) / func_00136D70(F32(c, 0x224) * 0.5f);
    BIT(c, 0x230, 2) = 0;
    F32(c, 0x238) = 1.0f;
    if (BIT(c, 0x230, 2))
        F32(c, 0x23C) = 4500.0f;
    else
        F32(c, 0x23C) = 10000.0f;
}

extern float g_00424D00[4];              /* the world's up direction */
extern u8 g_00669D60[];                  /* the settings */

/* A turn of matrix `m`'s rows about the Z axis (VU0 micro subroutine 0x80, assumed). */
static void rot_z(float *m, float a)
{
    float c = cosf(a), s = sinf(a);
    int i;

    for (i = 0; i < 4; i++) {
        float x = m[i * 4], y = m[i * 4 + 1];

        m[i * 4] = x * c - y * s;
        m[i * 4 + 1] = x * s + y * c;
    }
}

/* 0x0017AC50, 0x348 bytes. Builds camera `c`'s matrices: forward (+0x1E0) from the eye
 * (+0x1C0) to the target (+0x1D0), the view matrix (+0, rolled by +0x220), the view distance
 * (+0x228) for the view angle (+0x224) and height (+0x22C), the perspective (+0x40) and screen
 * (+0x80) matrices, then view x perspective (+0xC0), x screen (+0x100), and two more views for
 * the clip tests (+0x140 / +0x180, near ranges by the players' layout). */
void func_0017AC50(u8 *c)
{
    float *f = (float *)c, d[4], up[4];

    d[0] = F32(c, 0x1D0) - F32(c, 0x1C0);
    d[1] = F32(c, 0x1D4) - F32(c, 0x1C4);
    d[2] = F32(c, 0x1D8) - F32(c, 0x1C8);
    d[3] = 0.0f;
    v_normalize(f + 0x1E0 / 4, d);
    up[0] = -g_00424D00[0];
    up[1] = -g_00424D00[1];
    up[2] = -g_00424D00[2];
    up[3] = -g_00424D00[3];
    func_0017A7B0(f, f + 0x1C0 / 4, d, up);
    F32(c, 0x228) = F32(c, 0x22C) / func_00136D70(F32(c, 0x224) * 0.5f);
    rot_z(f, F32(c, 0x220));
    func_0017A6C0(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x228), F32(c, 0x210), F32(c, 0x214),
                  f + 0x40 / 4);
    func_0017A740(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x208), F32(c, 0x20C), F32(c, 0x200),
                  F32(c, 0x204), 0.0f, 65535.96f, f + 0x80 / 4);
    if ((*(u32 *)(g_00669D60 + 0x200) & 2) == 0 || (*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0) {
        func_0017A6C0(415.0f, 400.0f, F32(c, 0x228), 32.0f, 10000.0f, f + 0x140 / 4);
        func_0017A6C0(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x228), F32(c, 0x210), F32(c, 0x214),
                      f + 0x180 / 4);
    } else {
        func_0017A6C0(415.0f, 300.0f, F32(c, 0x228), 64.0f, 4500.0f, f + 0x140 / 4);
        func_0017A6C0(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x228), F32(c, 0x210), 4200.0f,
                      f + 0x180 / 4);
    }
    m_mul(f + 0xC0 / 4, f, f + 0x40 / 4);
    m_mul(f + 0x100 / 4, f + 0xC0 / 4, f + 0x80 / 4);
    m_mul(f + 0x140 / 4, f, f + 0x140 / 4);
    m_mul(f + 0x180 / 4, f, f + 0x180 / 4);
}

/* ---- The units each battle frame ---- */

extern u8 g_005B49E0[2][0xF0];           /* per player: the view record (+0 the view, +0x28 a
                                          * cut-in on, +0x3C bit 1: fell far) */
extern int g_0045D470;                   /* (small data) the view being set up */

void func_001724C0(void);
void func_00173970(void);
void func_00175A60(int n);

/* Whether unit `u` (on the field, not a moving body) gets its ground found this frame: the
 * players' units, units in states above 0x3B, carried ones or in actions with flags 0x400A0
 * always; the others on alternate frames by their side. */
static int ground_this_frame(u8 *u)
{
    if (!F198(u, 4))
        return 0;
    if (U8(u, 0x14E) < 2 || S32(u, 0x118) > 0x3B || BIT(u, 0x27C, 2)
        || (U32(PTR(u, 0x210), 0x18) & 0x400A0) != 0)
        return 1;
    return (U8(u, 0x14E) & 1) == (g_0045D2C8 & 1);
}

/* 0x00178CC0, 0x64C bytes. The battle's units each frame (not in event battles): the players'
 * cameras (0x0017AC50) and views (0x001938B0: both players, or the first only), the units'
 * moves (0x00175A60, two units while the start delay g_0045CC80 runs, else all), then
 * backwards each unit's riding / mount step (0x00167730, 0x00167AB0 for states 0x3D-0x3F,
 * 0x00166A00), pushes and contacts (0x001724C0, 0x00173970); the ground under each unit
 * (0x001F2BF0 at +0xD0 from its body's bottom; all units during a cut-in): a player's unit
 * falling over 400 marks its view, and a unit standing on nothing starts a fall (action 0xD,
 * 0x11 for kind 0x3C, 0x32 / 0x33 in the air) or else lands at the ground; then the
 * after-move steps (0x00168190, 0x001688D0) and the old positions kept (+0xA0, +0xB0). */
void func_00178CC0(void)
{
    u8 *u;
    int k, cut;

    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0)
        return;
    for (k = 0; k < 2; k++)
        if (BIT(g_005B4BC0[k], 0x230, 0))
            func_0017AC50(g_005B4BC0[k]);
    if (BIT(g_005B4BC0[1], 0x230, 0)
        && ((*(u32 *)(g_00669D60 + 0x200) & 0x800000) == 0 || func_001F24C0() == 0)) {
        if (BIT(g_005B4BC0[0], 0x230, 0)) {
            g_0045D470 = 0;
            func_001938B0(2, (float *)g_005B4BC0[0]);
        }
        g_0045D470 = 1;
        func_001938B0(3, (float *)g_005B4BC0[1]);
    } else if (BIT(g_005B4BC0[0], 0x230, 0)) {
        g_0045D470 = 0;
        func_001938B0(0, (float *)g_005B4BC0[0]);
    }
    func_00175A60(g_0045CC80 == 0 ? 2 : 0x8F);
    if (g_0045CC80 != 0)
        g_0045CC80--;
    for (k = 0x8E; k >= 0; k--) {
        u = g_00574DE0[k];
        if (!F198(u, 1))
            continue;
        if (S32(u, 0x11C) == 0) {
            if (F198(u, 4))
                func_00167730(u);
        } else if ((u32)(S32(u, 0x118) - 0x3D) < 3) {
            func_00167AB0(u);
        } else {
            func_00166A00(u);
        }
    }
    func_001724C0();
    func_00173970();
    cut = 0;
    for (k = 0; k < 2; k++) {
        u8 *rec = g_005B49E0[k];

        if (U32(rec, 0) != 0 && BIT(PTR(rec, 0), 0x230, 0) && U32(rec, 0x28) != 0)
            cut = 1;
    }
    for (k = 0; k < 0x8F; k++) {
        float old, now, pos[4];
        int fall;

        u = g_00574DE0[k];
        if (!F198(u, 1))
            continue;
        if (!cut && !ground_this_frame(u))
            continue;
        old = F32(u, 0xE0);
        pos[0] = F32(u, 0x90);
        pos[1] = F32(u, 0x44) - F32(PTR(u, 0x114), 0x80);
        pos[2] = F32(u, 0x98);
        pos[3] = F32(u, 0x9C);
        U32(u, 0xD0) = PS2_ADDR(pos);
        func_001F2BF0(u + 0xD0);
        now = F32(u, 0xE0);
        if (U8(u, 0x14E) < 2 && 400.0f < now - old) {
            u8 *rec = g_005B49E0[U8(u, 0x14E)];

            U8(rec, 0x3C) = (U8(rec, 0x3C) & 0xFD) | 2;
        }
        if (BIT(u, 0x19E, 6))
            continue;
        if (BIT(u, 0x27C, 1)) {
            if (now < F32(u, 0x44))
                F32(u, 0x44) = now;
            continue;
        }
        U16(u, 0x278) = 0xFFFF;
        {
            u32 f = U32(PTR(u, 0x210), 0x18);

            if ((f & 0x40000020) != 0) {
                fall = 0;
            } else if (S32(u, 0x288) != 0) {
                fall = 1;
            } else if (F32(u, 0xE0) - F32(u, 0x44) < 50.0f) {
                fall = 0;
            } else if ((f & 0x440) != 0) {
                U16(u, 0x278) = (f & 0x1000000) == 0 ? 0x32 : 0x33;
                fall = 1;
            } else if (S32(u, 0x11C) == 0 || U32(PTR(u, 0x11C), 0x204) > 1) {
                U16(u, 0x278) = S32(u, 0x118) == 0x3C ? 0x11 : 0xD;
                fall = 1;
            } else {
                fall = 0;
            }
        }
        if (!fall)
            F32(u, 0x44) = now;
    }
    for (k = 0x8E; k >= 0; k--) {
        u = g_00574DE0[k];
        if (!F198(u, 1))
            continue;
        if (S32(u, 0x11C) == 0) {
            if (F198(u, 4))
                func_00168190(u);
        } else {
            func_001688D0(u);
        }
    }
    for (k = 0; k < 0x8F; k++) {
        int c;

        u = g_00574DE0[k];
        if (F198(u, 1) && F198(u, 4))
            for (c = 0; c < 4; c++) {
                U32(u, 0xB0 + c * 4) = U32(u, 0x90 + c * 4);
                U32(u, 0xA0 + c * 4) = U32(u, 0x40 + c * 4);
            }
    }
}

/* ---- Units pushing each other apart ---- */

extern u32 g_0045D2FC;                   /* (small data) the hit records block (an address) */
extern float g_0045CC78;                 /* (small data) the push distance scale */
extern u8 g_004066D0[0x10];              /* per mount kind: its charge hit record */
extern u8 g_004066E0[10];                /* charge hit records by 0x003DD4F0 */
extern u8 g_006A3A30[][0xC0];            /* the officers (+0x7B their rank) */

float vu0_angle(float x, float z);       /* VU0 micro subroutine 0x30 */
float func_00172450(float a);

#define TOUCH(u) (U8(u, 0x197))          /* bit 0 touches, 1 charging, 2 horse charging, 3 riding up */

/* An angle brought into [-pi, pi]. */
static float wrap_angle(float a)
{
    if (3.1415927f < a)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

/* The point of unit `u` the pushes use: its body's centre (+0x90, raised by half its height),
 * or its position in states 0x3D-0x3F. */
static void touch_point(u8 *u, float *c, float half)
{
    int i;

    if ((u32)(S32(u, 0x118) - 0x3D) < 3) {
        for (i = 0; i < 4; i++)
            c[i] = F32(u, 0x40 + i * 4);
    } else {
        for (i = 0; i < 4; i++)
            c[i] = F32(u, 0x90 + i * 4);
        c[1] = F32(u, 0x94) + half;
    }
}

/* Whether horse `u` wins over horse `v`: by their riders (none loses), players first, then the
 * lower +0x180, the first player. */
static int horse_wins(u8 *u, u8 *v)
{
    u8 *ru = PTR(u, 0x28C), *rv = PTR(v, 0x28C);

    if (ru == 0)
        return 0;
    if (rv == 0)
        return 1;
    if (U8(ru, 0x14E) < 2) {
        if (U8(rv, 0x14E) >= 2)
            return 1;
        if (U8(u, 0x180) == U8(v, 0x180))
            return U8(ru, 0x14E) == 0;
        return U8(v, 0x180) < U8(u, 0x180);
    }
    return U8(rv, 0x14E) > 1;
}

/* Whether unit `v` gives way to unit `u` when they overlap (else `u` does). */
static int other_gives_way(u8 *u, u8 *v)
{
    u32 fu, fv;

    if ((u32)(S32(u, 0x118) - 0x3D) < 3)
        return 1;
    if ((u32)(S32(v, 0x118) - 0x3D) < 3)
        return 0;
    if (BIT(u, 0x199, 3))
        return 1;
    if (BIT(v, 0x199, 3))
        return 0;
    if (S32(u, 0x118) == 0x3C)
        return S32(v, 0x118) == 0x3C ? horse_wins(u, v) : 1;
    if (S32(v, 0x118) == 0x3C)
        return 0;
    if (U8(u, 0x14E) < 2)
        return 1;
    if (U8(v, 0x14E) < 2)
        return 0;
    fu = U32(PTR(u, 0x210), 0x18);
    if ((fu & 0x20) != 0 && (fu & 0x800) != 0)
        return 1;
    fv = U32(PTR(v, 0x210), 0x18);
    if ((fv & 0x20) != 0 && (fv & 0x800) != 0)
        return 0;
    if (U8(u, 0x1BA) < U8(v, 0x1BA))
        return 1;
    if (U8(v, 0x1BA) < U8(u, 0x1BA))
        return 0;
    {
        u8 a = g_006A3A30[S16(u, 0x178)][0x7B], b = g_006A3A30[S16(v, 0x178)][0x7B];

        if (a == b)
            return !(F32(v, 0x150) <= F32(u, 0x150));
        return b < a;
    }
}

/* Whether `v` is one `u` may touch: itself touching, and neither carries nor rides the other. */
static int may_touch(u8 *u, u8 *v)
{
    return v != u && (TOUCH(v) & 1) != 0 && v != PTR(u, 0x288) && PTR(v, 0x288) != u
           && v != PTR(u, 0x28C) && PTR(v, 0x28C) != u;
}

/* 0x001724C0, 0xF58 bytes. The units touching each other this frame: which may (on the field,
 * with a body, not carried or riding, not in the actions or states that pass through: +0x197
 * bit 0; bit 1 running with a charge, bit 2 horses carrying a rider in a charge, bit 3 units
 * riding up); each pair closer than their radii (a horse's by its facing, 0x00172450) and
 * overlapping in height: the charges first (0x00172170 / 0x00171FE0 may take the touch over),
 * else the one giving way (bodies 0x3D-0x3F, then pushed units, horses by their riders, players,
 * the stronger action, rank, power) is pushed out (+0x90, +0x40 from it; bit 2 of +0x199 when
 * `u` is); a horse touching a player of its rider's side stops (0x0015FB50 9). Then frames spent
 * pushed are counted (+0x17A), and charging horses run into units ahead of them (within 1.1
 * times their radius, facing them within 0.75): the hit (0x00172280, by the mount kind's
 * record) stops the horse the same way. */
void func_001724C0(void)
{
    u8 *blk = (u8 *)PS2_PTR(g_0045D2FC);
    UnitList list;
    float box[4], c[4], cv[4], d[4];
    int k;
    u32 j;

    for (k = 0; k < 0x8F; k++) {
        u8 *u = g_00574DE0[k];
        int held;

        TOUCH(u) = 0;
        U8(u, 0x199) &= 0xFB;
        if (!F198(u, 1) || S32(u, 0x11C) == 0 || (U32(PTR(u, 0x210), 0x18) & 0x200) != 0
            || S32(u, 0x288) != 0)
            continue;
        held = S32(u, 0x284) != 0 && (signed char)U8(u, 0x275) != -1;
        if (held || BIT(u, 0x19E, 7) || BIT(u, 0x19C, 7) || BIT(u, 0x19D, 3))
            continue;
        TOUCH(u) = (TOUCH(u) & 0xFE) | 1;
        if (S32(u, 0x118) == 0x3C) {
            if (S32(u, 0x28C) != 0 && (U32(PTR(u, 0x210), 0x1C) & 0x8000000) != 0)
                TOUCH(u) = (TOUCH(u) & 0xFB) | 4;
        } else if (S32(u, 0x118) < 0x3C) {
            if (S16(u, 0x192) != 0) {
                TOUCH(u) = (TOUCH(u) & 0xF7) | 8;
            } else if ((U32(PTR(u, 0x210), 0x18) & 0x8000000) == 0
                       && (U32(PTR(u, 0x210), 0x1C) & 0x8000000) != 0
                       && !(F32(u, 0x22C) < 13.9999f)) {
                TOUCH(u) = (TOUCH(u) & 0xFD) | 2;
            }
        }
    }

    for (k = 0; k < 0x8F; k++) {
        u8 *u = g_00574DE0[k];
        float r, hu, ru;

        if ((TOUCH(u) & 1) == 0)
            continue;
        r = F32(PTR(u, 0x114), 0x88) + 22.0f;
        list.count = 0;
        box[0] = F32(u, 0x40) - r;
        box[1] = F32(u, 0x40) + r;
        box[2] = F32(u, 0x48) - r;
        box[3] = F32(u, 0x48) + r;
        func_0017E560(g_005B2BB0, &list, box);
        hu = F32(PTR(u, 0x114), 0x84) * 0.5f;
        touch_point(u, c, hu);
        ru = F32(PTR(u, 0x114), 0x88);
        for (j = 0; j < list.count; j++) {
            u8 *v = list.found[j];
            float hv, rv, rr, d2, len, over;
            int i;

            if (!may_touch(u, v))
                continue;
            hv = F32(PTR(v, 0x114), 0x84) * 0.5f;
            touch_point(v, cv, hv);
            for (i = 0; i < 4; i++)
                d[i] = cv[i] - c[i];
            if (S32(u, 0x118) == 0x3C) {
                ru = func_00172450(wrap_angle(vu0_angle(d[0], d[2]) - F32(u, 0x54)));
                rv = F32(PTR(v, 0x114), 0x88);
            } else if (S32(v, 0x118) != 0x3C) {
                rv = F32(PTR(v, 0x114), 0x88);
            } else {
                float a = vu0_angle(d[0] * -1.0f, d[2] * -1.0f) + 3.1415927f;

                if (3.1415927f < a)
                    a -= 6.2831855f;
                rv = func_00172450(wrap_angle(a - F32(v, 0x54)));
            }
            rr = g_0045CC78 * (ru + rv);
            d2 = d[0] * d[0] + d[2] * d[2];
            if (!(d2 <= rr * rr) || !(fabsf(d[1]) <= hu + hv))
                continue;
            if ((TOUCH(u) & 8) != 0 && !BIT(v, 0x19F, 3) && func_00172170(u, v, blk + 0x32B0) != 0)
                continue;
            if ((TOUCH(u) & 2) != 0 && S32(v, 0x118) <= 0x3B && func_00171FE0(u, v, blk + 0x3268) != 0)
                continue;
            d[1] = 0.0f;
            len = sqrtf(d2);
            over = rr - len;
            for (i = 0; i < 4; i++)
                d[i] = d[i] * (1.0f / len);
            if (other_gives_way(u, v)) {
                for (i = 0; i < 4; i++) {
                    F32(v, 0x90 + i * 4) = F32(v, 0x90 + i * 4) + d[i] * over;
                    F32(v, 0x40 + i * 4) = F32(v, 0x90 + i * 4) - F32(v, 0x80 + i * 4);
                }
            } else {
                for (i = 0; i < 4; i++) {
                    F32(u, 0x90 + i * 4) = F32(u, 0x90 + i * 4) + d[i] * (over * -1.0f);
                    F32(u, 0x40 + i * 4) = F32(u, 0x90 + i * 4) - F32(u, 0x80 + i * 4);
                }
                U8(u, 0x199) = (U8(u, 0x199) & 0xFB) | 4;
            }
            if (S32(u, 0x118) == 0x3C && U8(v, 0x14E) < 2) {
                u8 *w = PTR(u, 0x28C) != 0 ? PTR(u, 0x28C) : u;

                if (U8(w, 0x14E) > 1 && U8(w, 0x154) == U8(v, 0x154)
                    && (U32(PTR(u, 0x210), 0x18) & 0x80) != 0) {
                    func_0015FB50(u, 9);
                    U8(u, 0x19F) = (U8(u, 0x19F) & 0x7F) | 0x80;
                }
            }
        }
    }

    for (k = 0; k < 0x8F; k++) {
        u8 *u = g_00574DE0[k];
        float r, hu, ru;

        if (BIT(u, 0x199, 2))
            S16(u, 0x17A)++;
        else
            S16(u, 0x17A) = 0;
        if ((TOUCH(u) & 4) == 0 || S32(u, 0x118) != 0x3C)
            continue;
        r = F32(PTR(u, 0x114), 0x88) + 50.0f;
        list.count = 0;
        box[0] = F32(u, 0x40) - r;
        box[1] = F32(u, 0x40) + r;
        box[2] = F32(u, 0x48) - r;
        box[3] = F32(u, 0x48) + r;
        func_0017E560(g_005B2BB0, &list, box);
        hu = F32(PTR(u, 0x114), 0x84) * 0.5f;
        c[0] = F32(u, 0x90);
        c[1] = F32(u, 0x94) + hu;
        c[2] = F32(u, 0x98);
        c[3] = F32(u, 0x9C);
        ru = F32(PTR(u, 0x114), 0x88);
        for (j = 0; j < list.count; j++) {
            u8 *v = list.found[j], *hit;
            float hv, rr, d2, q;
            int i;

            if (!may_touch(u, v) || S32(v, 0x118) >= 0x3C)
                continue;
            hv = F32(PTR(v, 0x114), 0x84) * 0.5f;
            cv[0] = F32(v, 0x90);
            cv[1] = F32(v, 0x94) + hv;
            cv[2] = F32(v, 0x98);
            cv[3] = F32(v, 0x9C);
            for (i = 0; i < 4; i++)
                d[i] = cv[i] - c[i];
            rr = g_0045CC78 * (ru * 1.1f + F32(PTR(v, 0x114), 0x88));
            d2 = d[0] * d[0] + d[2] * d[2];
            if (!(d2 <= rr * rr) || !(fabsf(d[1]) <= hu + hv))
                continue;
            d[1] = 0.0f;
            q = 1.0f / sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            d[0] *= q;
            d[1] *= q;
            d[2] *= q;
            d[3] = 0.0f;
            if (!(0.75f <= d[0] * F32(u, 0x70) + d[1] * F32(u, 0x74) + d[2] * F32(u, 0x78)))
                continue;
            {
                u8 b = U8(u, 0x180), rec = g_004066D0[0];

                if (b < 0x10) {
                    rec = g_004066D0[b];
                } else if (b < 0x14) {
                    u8 t[10];
                    u32 x;

                    for (i = 0; i < 10; i++)
                        t[i] = g_004066E0[i];
                    x = func_003DD4F0(U8(u, 0x180));
                    if (x < 10)
                        rec = t[x];
                }
                hit = blk + 0x10 + rec * 0x48;
            }
            if (func_00172280(u, v, hit) != 0) {
                if ((U32(PTR(u, 0x210), 0x18) & 0x80) != 0) {
                    func_0015FB50(u, 9);
                    U8(u, 0x19F) = (U8(u, 0x19F) & 0x7F) | 0x80;
                }
                break;
            }
        }
    }
}

/* ---- Clearing the battle's units ---- */

extern float g_0045CC7C;                 /* (small data) */
extern int g_0045CC84;                   /* (small data) */
extern u32 g_005B49E4, g_005B4AD0, g_005B4AD4;

/* 0x00178250, 0x20C bytes. Clears the battle's units: each one dropped (on the field:
 * 0x00164990) and reset (0x001646C0); the 0x40 effect records (their numbers kept, kind 3);
 * both unit grids emptied; the camera, views and duel side cleared. */
void func_00178250(void)
{
    int k;

    for (k = 0; k < 0x8F; k++) {
        u8 *u = g_00574DE0[k];

        if (F198(u, 0))
            func_00164990(u);
        func_001646C0(u, (u8)k);
    }
    for (k = 0; k < 0x40; k++) {
        u8 *r = g_005ADD80[k], b;

        U32(r, 0x70) = 0;
        U32(r, 0x88) = 0;
        b = U8(r, 0x8C);
        U8(r, 0x8C) = b & 0xF0;          /* (the original clears bits 0-3 one by one) */
        U32(r, 0x90) = 0;
        U32(r, 0xA4) = 0;
        U16(r, 0x96) = 3;
        U32(r, 0xB0) = 0;
        U32(r, 0xB4) = 0;
        U32(r, 0xAC) = 0;
        U32(r, 0xA0) = 0;
        U32(r, 0x98) = 0;
        U32(r, 0x9C) = 0;
        U32(r, 0xB8) = 0;
        S16(r, 0x94) = (short)k;
    }
    g_0045D2BC = 0;
    func_0017E140((u32 *)g_005B2BB0);
    func_0017E140((u32 *)g_005B0D80);
    g_0045CC7C = 1.0f;
    g_0045CC84 = 0xF;
    g_0045D2A4 = 0;
    g_0045D2C8 = 0;
    g_0045D2A8 = 0;
    func_00118850(g_005B2BB0, 0x1E30);
    func_00118850(g_005B0D80, 0x1E30);
    *(u32 *)PS2_PTR(0x0045D2C0) = 0;
    g_0045D2B8 = 0;
    *(u32 *)g_005B49E0[0] = 0;
    BIT(g_005B4DF0, 0, 0) = 0;
    g_005B49E4 = 0;
    g_005B4AD0 = 0;
    g_005B4AD4 = 0;
    BIT(g_005B5030, 0, 0) = 0;
    for (k = 0; k < 15; k++)
        ((u32 *)g_00574DA0)[k] = 0;
}
