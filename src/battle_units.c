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
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
/* seen here with untyped pointers */
#define func_001D1360 old_001D1360
#define func_00273940 old_00273940
#define func_00273560 old_00273560
#define func_0029F790 old_0029F790
#define func_001ACA70 old_001ACA70
#define func_001AE230 old_001AE230
#ifndef SW2E_PC       /* the original callers here see these with their floats last */
#define func_001D14B0 old_001D14B0
#define func_0015EE10 old_0015EE10
#define func_00166510 old_00166510
#define func_001AD0F0 old_001AD0F0
#define func_0017E240 old_0017E240
#define func_0016AA60 old_0016AA60
#define func_0016B9B0 old_0016B9B0
#define func_0016B850 old_0016B850
#define func_0016B720 old_0016B720
#define func_0016B230 old_0016B230
#define func_0016AFE0 old_0016AFE0
#define func_001C7FC0 old_001C7FC0
#endif
#include "sw2e_protos.h"
#undef func_001D1360
#undef func_00273940
#undef func_00273560
#undef func_0029F790
#undef func_001ACA70
#undef func_001AE230
void func_001D1360(void *v, void *u);
int func_00273940(void *u);
int func_00273560(void *u, void *kind);
void func_0029F790(void *v, void *u, void *atk, int k);
void func_001ACA70(void *b, unsigned char *kind, float *pos, float *dir, void *unit);
int func_001AE230(void *b, void *slot, float *dir, float *at);
#ifndef SW2E_PC
#undef func_0015EE10
#undef func_00166510
#undef func_001AD0F0
#undef func_0017E240
#undef func_0016AA60
#undef func_0016B9B0
#undef func_0016B850
#undef func_0016B720
#undef func_0016B230
#undef func_0016AFE0
#undef func_001C7FC0
#undef func_001D14B0
/* the callers here pass the attack's number without a byte mask */
int func_0016AA60(void *v, void *u, unsigned char *atk, void *at, short *out, int k);
int func_0016B9B0(void *v, void *u, unsigned char *atk, int k);
int func_0016B850(void *v, float *pos, void *prev, float *at, float r, float len);
int func_0016B720(void *v, float *sphere, float *at, float r);
void func_0016B230(void *u, int k);
void func_0016AFE0(void *u, int k);
unsigned char *func_001C7FC0(int k, float *at, float *dir, unsigned int f);
#define HIT_SPARKS(k, at, dir, f) func_001C7FC0(k, at, dir, f)
void func_001D14B0(void *v, void *u);
#define THROWN_BACK(v, u) func_001D14B0(v, u)
#define PART_HITS(v, part, at, r) func_0016B720(v, part, at, r)
#define SHOT_HITS(v, pos, prev, at, r, len) func_0016B850(v, pos, prev, at, r, len)
#else
#define HIT_SPARKS(k, at, dir, f) func_001C7FC0(k, PS2_ADDR(at), PS2_ADDR(dir), f)
#define THROWN_BACK(v, u) func_001D14B0(PS2_ADDR(v), PS2_ADDR(u))
#define PART_HITS(v, part, at, r) func_0016B720(r, v, part, at)
#define SHOT_HITS(v, pos, prev, at, r, len) func_0016B850(r, len, v, pos, prev, at)
#endif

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

#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm volatile { abs.s r, a }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif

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
void func_00179700(int player);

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
 * children whose quarter meets `box` (x lo/hi, z lo/hi). Returns the last unit word read.
 * `a` is only passed on (its caller leaves its own first argument there). */
static u32 quad_walk(u8 *a, UnitList *out, u8 *n, float *box)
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

/* 0x0017E560, 0x98 bytes, matching. The units of grid `grid` near `box` into `out` (the tree from its
 * root +4, then the 8 extra units +0x1E10..); their count, 0 without a tree. */
u32 func_0017E560(u8 *grid, UnitList *out, float *box)
{
    int i;

    if (*(u32 *)(grid + 4) == 0)
        return 0;
    quad_walk(grid, out, (u8 *)PS2_PTR(*(u32 *)(grid + 4)), box);
    i = 0;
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

/* 0x001748B0, 0x188 bytes, matching. The first unit on the field near `u` (within `r` flat and `h`
 * high, found in the grid) with a model and mount kind (+0x155) `kind`; 0 for none. */
Unit *func_001748B0(float r, float h, Unit *u, u32 kind)
{
    float d[4];
    UnitList list;
    float box[4], e, r2;
    u32 k;

    r2 = r * r;
    e = h + F32(PTR(u, 0x114), 0x88);
    box[0] = F32(u, 0x40) - e;
    box[1] = F32(u, 0x40) + e;
    box[2] = F32(u, 0x48) - e;
    list.count = 0;
    box[3] = F32(u, 0x48) + e;
    func_0017E560(g_005B2BB0, &list, box);
    for (k = 0; k < list.count; k++) {
        u8 *v = list.found[k];

        if (!F198(v, 1))
            continue;
        if (PTR(v, 0x11C) == 0)
            continue;
        if (v == u)
            continue;
        if (kind != U8(v, 0x155))
            continue;
        if (!(f_abs(F32(u, 0x44) - F32(v, 0x44)) <= h))
            continue;
        v4_sub(d, u + 0x40, v + 0x40);
        if (r2 <= v_distxz2(d, PS2_PTR(0x700000C0)))
            continue;
        return v;
    }
    return 0;
}

/* 0x00177ED0, 0xA8 bytes, matching. Takes the next effect record not locked (flag 4 of +0x8C), in turn;
 * one still playing (flag 1) is stopped first. */
u8 *func_00177ED0(void)
{
    u8 *r;
    u32 k;

    for (;;) {
        k = g_0045D2BC;
        r = g_005ADD80[k];
        if (!BIT(r, 0x8C, 2)) {
            if (BIT(r, 0x8C, 0))
                func_001AE090(r);
            g_0045D2BC = g_0045D2BC + 1;
            if (g_0045D2BC >= 0x40)
                g_0045D2BC = 0;
            return r;
        }
        g_0045D2BC = k + 1;
        if (g_0045D2BC >= 0x40)
            g_0045D2BC = 0;
    }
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

/* 0x00177F80, 0x238 bytes, matching. Starts the battlefield managers: the sub-managers, the 64 effect
 * records, both players' cursors, the 143 units (reset and given their slot numbers), the two
 * grids, then the counters and the draw list. */
void func_00177F80(void)
{
    u8 *e;
    int i;
    u32 *q;
    u8 *c, *u, *a, *b;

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
    for (c = g_005B4BC0[0], i = 0; i < 2; i++, c += 0x240) {
        func_0017A920(c);
        BIT(c, 0x230, 0) = 0;
    }
    for (u = g_00574DE0[0], a = g_005AD490[0], i = 0, b = g_005ACBA0[0]; i < 0x8F;
         i++, u += 0x630, b += 0x10, a += 0x10) {
        func_00164680(u);
        U32(a, 0) = 0;
        U32(a, 4) = 0;
        func_001646C0(u, (u8)i);
        U32(b, 0) = 0;
        U32(b, 4) = 0;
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

/* Puts a DMA tag (`a`, `b`) and two VIF words `v1`, `v2` into the chain. */
static inline void dma_tag(u32 a, u32 b, u32 v1, u32 v2)
{
#ifndef SW2E_PC
    u32 **c = (u32 **)0x70000158;
    u32 *w = *c;

    w[0] = a;
    w[1] = b;
    *c = w + 2;
    *(*c)++ = v1;
    *(*c)++ = v2;
#else
    u32 *w = g_70000158;

    w[0] = a;
    w[1] = b;
    w[2] = v1;
    w[3] = v2;
    g_70000158_SET(w + 4);
#endif
}

/* Sends GS scissor rectangle `s` for both contexts (SCISSOR_1 0x40, SCISSOR_2 0x41). */
static inline void set_scissor(u64 s)
{
    u64 *q;

    dma_tag(0x10000003, 0, 0x13000000, 0x50000003);
    q = (u64 *)g_70000158;
    q[0] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = s;
    q[3] = 0x40;
    q[4] = s;
    q[5] = 0x41;
    g_70000158_SET((u32 *)(q + 6));
}

/* 0x0017A400, 0x130 bytes, matching. Limits drawing to the top (`bottom` 0) or bottom half of the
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
    set_scissor((u64)(y1 - 1) << 48 | ((u64)(w - 1) << 16 | (u64)y0 << 32));
}

/* 0x0017A530, 0x104 bytes, matching. Draws on the whole screen again. */
void func_0017A530(void)
{
    u64 *q;

    dma_tag(0x10000003, 0, 0x13000000, 0x50000003);
    q = (u64 *)g_70000158;
    q[0] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = (u64)(func_00100FB0() - 1) << 16 | (u64)(func_00100FC0() - 1) << 48;
    q[3] = 0x40;
    q[4] = (u64)(func_00100FB0() - 1) << 16 | (u64)(func_00100FC0() - 1) << 48;
    q[5] = 0x41;
    g_70000158_SET((u32 *)(q + 6));
}

/* 0x0017A640, 0x78 bytes, matching. Takes every unit's model away (end of a battle). */
void func_0017A640(void)
{
    u8 *u;
    int k;

    for (k = 0, u = g_00574DE0[0]; k < 0x8F; k++, u += 0x630) {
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

/* 0x0017A6C0, 0x78 bytes, matching. A perspective matrix: screen `w` x `h` at distance `d`, depth from
 * `n` to `f`. */
static void func_0017A6C0(float w, float h, float d, float n, float f, float *m)
{
    m4_unit(m);
    m[0] = d / w;
    m[5] = d / h;
    m[10] = (f + n) / (f - n);
    m[14] = -2.0f * (f * n) / (f - n);
    m[11] = 1.0f;
    m[15] = 0.0f;
}

/* 0x0017A740, 0x64 bytes, matching. The matrix from view space to the screen: scales `sx` x `kx`,
 * `sy` x `ky`, centre (`cx`, `cy`), depth `zf` / `zn` to the middle of the range. */
static void func_0017A740(float sx, float sy, float kx, float ky, float cx, float cy, float zf,
                   float zn, float *m)
{
    m4_unit(m);
    m[0] = sx * kx;
    m[5] = sy * ky;
    m[10] = 0.5f * (-zn + zf);
    m[14] = 0.5f * (zn + zf);
    m[12] = cx;
    m[13] = cy;
}

float sqrtf(float x);
float sinf(float x);
float cosf(float x);

/* 0x0017A7B0, 0x170 bytes, matching. The camera (look-at) matrix `m`: eye `p`, forward `zd`, up `yd`
 * (the layout of Sony's VU0 library camera matrix: axes x = up x forward, z = forward,
 * y = z x x, placed at the eye, then inverted). */
void func_0017A7B0(float *m, const float *p, const float *zd, const float *yd)
{
    float xd[4], at[4][4];

    m4_unit(m);
    v4_cross(xd, yd, zd);
    v4_normal(m, xd);
    v4_normal(m + 8, zd);
    v4_cross(m + 4, m + 8, m);
    m4_move(at, m, p);
    m4_inverse(m, at);
}

/* A view of the battle camera, as far as its reset sets it. */
typedef struct {
    u8 _0[0x1C0];
    float eye[4], turn[4];      /* +0x1C0, +0x1D0 */
    u8 _1e0[0x10];
    float x0, y0, w, h;         /* +0x1F0: the picture */
    float cx, cy;               /* +0x200: its centre on the GS */
    float sx, sy;               /* +0x208: the scales */
    float near2, far2;          /* +0x210 */
    float gs_x, gs_y;           /* +0x218: the largest coordinates */
    float f220;
    float angle, dist, plane;   /* +0x224: the opening; plane / tan(half of it); +0x22C */
    signed char b0 : 1, b1 : 1, b2 : 1, b3 : 5;    /* +0x230 */
    u8 _231[7];
    float f238, range;          /* +0x238 */
} CameraView;

/* 0x0017A920, 0x158 bytes, matching. A camera object's defaults: eye 100 behind the origin, the screen
 * centre 2048 x 2048, a 15-degree view angle with its distance for a 224 view height, depth
 * from 64 to 50000, far clip 10000 (4500 with flag 4, just cleared). */
void func_0017A920(u8 *c)
{
    CameraView *v = (CameraView *)c;

    v->eye[0] = 0.0f;
    v->eye[1] = 0.0f;
    v->eye[2] = -100.0f;
    v->eye[3] = 1.0f;
    v->turn[0] = 0.0f;
    v->turn[1] = 0.0f;
    v->turn[2] = 0.0f;
    v->turn[3] = 1.0f;
    v->x0 = 0.0f;
    v->y0 = 0.0f;
    v->w = 512.0f;
    v->h = func_00100FD0();
    v->cx = 2048.0f;
    v->cy = 2048.0f;
    v->sx = 0.8f;
    v->sy = func_00100FD0() / 480.0f;
    v->near2 = 64.0f;
    v->far2 = 50000.0f;
    v->gs_x = 2047.9688f;
    v->gs_y = 2047.9688f;
    v->f220 = 0.0f;
    v->angle = 0.2617994f;
    v->b1 = 0;
    v->plane = 112.0f;
    v->dist = v->plane / func_00136D70(0.5f * v->angle);
    v->b2 = 0;
    v->f238 = 1.0f;
    if (v->b2)
        v->range = 4500.0f;
    else
        v->range = 10000.0f;
}

extern float g_00424D00[4];              /* the world's up direction */
extern u8 g_00669D60[];                  /* the settings */

/* The matrix product (as m4_mul), its arguments taken in the written order. */
#ifndef SW2E_PC
static inline void m4_product(void *out, const void *a, const void *b)
{
    void *o = out;
    const void *w = b, *n = a;

    asm {
        .set noreorder
        lqc2 vf4, 0(n)
        lqc2 vf5, 16(n)
        lqc2 vf6, 32(n)
        lqc2 vf7, 48(n)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(w)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(o)
        addi $7, $7, -1
        addi w, w, 16
        addi o, o, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_product(out, a, b) m4_mul(out, a, b)
#endif

/* 0x0017AC50, 0x348 bytes, matching. Builds camera `c`'s matrices: forward (+0x1E0) from the eye
 * (+0x1C0) to the target (+0x1D0), the view matrix (+0, rolled by +0x220), the view distance
 * (+0x228) for the view angle (+0x224) and height (+0x22C), the perspective (+0x40) and screen
 * (+0x80) matrices, then view x perspective (+0xC0), x screen (+0x100), and two more views for
 * the clip tests (+0x140 / +0x180, near ranges by the players' layout). */
void func_0017AC50(u8 *c)
{
    float d[4], up[4];

    v4_sub(d, c + 0x1D0, c + 0x1C0);
    d[3] = 0.0f;
    v4_normal(c + 0x1E0, d);
    v4_scale(up, g_00424D00, -1.0f);
    func_0017A7B0((float *)c, (float *)(c + 0x1C0), d, up);
    F32(c, 0x228) = F32(c, 0x22C) / func_00136D70(0.5f * F32(c, 0x224));
    m4_turn_z(c, c, F32(c, 0x220));
    func_0017A6C0(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x228), F32(c, 0x210), F32(c, 0x214),
                  (float *)(c + 0x40));
    func_0017A740(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x208), F32(c, 0x20C), F32(c, 0x200),
                  F32(c, 0x204), 0.0f, 65525.0f, (float *)(c + 0x80));
    if ((*(u32 *)(g_00669D60 + 0x200) & 2) != 0 && (*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0) {
        func_0017A6C0(415.0f, 300.0f, F32(c, 0x228), 64.0f, 4500.0f, (float *)(c + 0x140));
        func_0017A6C0(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x228), F32(c, 0x210), 4200.0f,
                      (float *)(c + 0x180));
    } else {
        func_0017A6C0(415.0f, 400.0f, F32(c, 0x228), 32.0f, 10000.0f, (float *)(c + 0x140));
        func_0017A6C0(F32(c, 0x218), F32(c, 0x21C), F32(c, 0x228), F32(c, 0x210), F32(c, 0x214),
                      (float *)(c + 0x180));
    }
    m4_product(c + 0xC0, c + 0x40, c);
    m4_product(c + 0x100, c + 0x80, c + 0xC0);
    m4_product(c + 0x140, c + 0x140, c);
    m4_product(c + 0x180, c + 0x180, c);
}

/* ---- The units each battle frame ---- */

extern u8 g_005B49E0[2][0xF0];           /* per player: the view record (+0 the view, +0x28 a
                                          * cut-in on, +0x3C bit 1: fell far) */
extern int g_0045D470;                   /* (small data) the view being set up */

void func_001724C0(void);
void func_00173970(void);
void func_00175A60(u32 give);

/* One of a unit's two weapon slots. */
typedef struct {
    u8 _0[0x4C];
    Bits8 f4c;                          /* +0x4C: bit 1 it strikes */
    u8 _4d[3];
    SW2E_PFIELD(u8 *) near_objs[2];     /* +0x50: the stage's objects it touches */
    SW2E_PFIELD(u8 *) far_objs[2];      /* +0x58 */
    u8 _60[0x10];
} WeaponSlot;

/* A part of a unit's body that strikes: a segment and its radius. */
typedef struct {
    float to[4], from[4];
    float r;                            /* +0x20 */
    Bits8 f24;                          /* +0x24: bit 0 on */
    u8 _25[0xB];
} BodyPart;

/* A unit as the frame loops read it. */
typedef struct {
    u8 _0[0x40];
    float pos[4];                       /* +0x40 */
    u8 _50[0x20];
    float facing[4];                    /* +0x70 */
    u8 _80[0x10];
    float ground[4];                    /* +0x90 */
    float old_pos[4], old_ground[4];    /* +0xA0, +0xB0: the frame before */
    u8 _c0[0x10];
    SW2E_PFIELD(float *) probe;         /* +0xD0: the ground search: its point */
    u8 _d4[0xC];
    float height;                       /* +0xE0: the ground's height found */
    u8 _e4[0x2C];
    SW2E_PFIELD(u8 *) model;            /* +0x110 */
    SW2E_PFIELD(u8 *) body;             /* +0x114: +0x80 its bottom, +0x88 its radius */
    int state;                          /* +0x118 */
    SW2E_PFIELD(u8 *) target;           /* +0x11C */
    u8 _120[0x1C];
    u32 buttons;                        /* +0x13C */
    u8 _140[0xE];
    u8 player;                          /* +0x14E */
    u8 _14f[5];
    u8 side;                            /* +0x154 */
    u8 _155[0x43];
    Bits8 f198, f199;
    u8 _19a[2];
    Bits8 f19c;
    u8 _19d;
    Bits8 f19e, f19f;
    u8 _1a0[0x30];
    float move[4];                      /* +0x1D0 */
    u8 _1e0[0x30];
    SW2E_PFIELD(u8 *) motion;           /* +0x210: +0 its number, +0x18 its flags */
    u8 _214[0x64];
    u16 next;                           /* +0x278: the action to start */
    u8 _27a[2];
    Bits8 f27c;
    u8 _27d[0xB];
    SW2E_PFIELD(void *) mount;          /* +0x288 */
    SW2E_PFIELD(void *) rider;          /* +0x28C: a horse's */
    WeaponSlot slots[2];                /* +0x290 */
    u8 _370[0xE0];
    BodyPart parts[10];                 /* +0x450 */
} UnitFrame;

#define UNIT_FRAMES ((UnitFrame *)g_00574DE0)
#define MOTION_FLAGS(u) U32(SW2E_PGET(u8 *, (u)->motion), 0x18)

/* The original reads the hardware's frame timer around each part (the value is not used). */
#ifndef SW2E_PC
#define TIMER0_READ() (*(volatile u32 *)0x10000000)
#else
#define TIMER0_READ() ((void)0)
#endif

/* Whether unit `u` (on the field, not a moving body) gets its ground found this frame: the
 * players' units, units in states above 0x3B, carried ones or in actions with flags 0x400A0
 * always; the others on alternate frames by their side. */
static inline int ground_this_frame(UnitFrame *u)
{
    if (!u->f198.f4)
        return 0;
    if (u->player < 2 || u->state >= 0x3C || u->f27c.f2 || (MOTION_FLAGS(u) & 0x400A0) != 0)
        return 1;
    return (int)u->player % 2 == (g_0045D2C8 & 1);
}

/* Does unit `u` (its motion `m`), above the ground found, fall? Then its next action is set too. */
static inline int starts_fall(UnitFrame *u, u8 *m)
{
    u8 *act = (u8 *)u + 0x1E0;
    u32 f;

    u->next = 0xFFFF;
    f = U32(m, 0x18);
    if ((f & 0x40000020) != 0)
        return 0;
    if (u->mount != 0)
        return 1;
    if (u->height - u->pos[1] < 50.0f)
        return 0;
    if ((f & 0x440) != 0) {
        if ((f & 0x1000000) != 0)
            U16(act, 0x98) = 0x33;
        else
            U16(act, 0x98) = 0x32;
        return 1;
    }
    if (u->target != 0 && U32(SW2E_PGET(u8 *, u->target), 0x204) < 2)
        return 0;
    if (u->state == 0x3C)
        U16(act, 0x98) = 0x11;
    else
        U16(act, 0x98) = 0xD;
    return 1;
}

/* 0x00178CC0, 0x65C bytes, matching. The battle's units each frame (not in event battles): the players'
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
#ifdef SW2E_PC
    static float at[4];     /* the unit keeps its address (+0xD0) after this function: a stack
                               buffer would leave it pointing into later stack frames */
#else
    float at[4];
#endif
    UnitFrame *u;
    float old, now;
    int k, cut;

    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0) {
        for (k = 0; k < 2; k++)
            if (BIT(g_005B4BC0[k], 0x230, 0))
                func_0017AC50(g_005B4BC0[k]);
        if (BIT(g_005B5030, 0, 0)
            && ((*(u32 *)(g_00669D60 + 0x200) & 0x800000) == 0 || func_001F24C0() == 0)) {
            if (BIT(g_005B4DF0, 0, 0)) {
                g_0045D470 = 0;
                func_001938B0(2, (float *)g_005B4BC0[0]);
            }
            g_0045D470 = 1;
            func_001938B0(3, (float *)g_005B4BC0[1]);
        } else if (BIT(g_005B4DF0, 0, 0)) {
            g_0045D470 = 0;
            func_001938B0(0, (float *)g_005B4BC0[0]);
        }
        TIMER0_READ();
        TIMER0_READ();
        func_00175A60(g_0045CC80 != 0 ? 0x8F : 2);
        if (g_0045CC80 != 0)
            g_0045CC80--;
        TIMER0_READ();
        TIMER0_READ();
        for (k = 0x8E, u = (UnitFrame *)g_00574DE0[0x8E]; k >= 0; k--, u--) {
            if (!u->f198.f1)
                continue;
            if (u->target != 0) {
                if ((u32)(u->state - 0x3D) < 3)
                    func_00167AB0(u);
                else
                    func_00166A00(u);
            } else if (u->f198.f4) {
                func_00167730(u);
            }
        }
        TIMER0_READ();
        TIMER0_READ();
        func_001724C0();
        TIMER0_READ();
        TIMER0_READ();
        func_00173970();
        TIMER0_READ();
        TIMER0_READ();
        cut = 0;
        for (k = 0; k < 2; k++) {
            u8 *rec = g_005B49E0[k];

            if (PTR(rec, 0) != 0 && BIT(PTR(rec, 0), 0x230, 0) && U32(rec, 0x28) != 0)
                cut = 1;
        }
        for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
            if (!u->f198.f1)
                continue;
            if (!cut && !ground_this_frame(u))
                continue;
            old = u->height;
            v4_copy(at, u->ground);
            at[1] = u->pos[1] - F32(SW2E_PGET(u8 *, u->body), 0x80);
            SW2E_PSET(u->probe, at);
            func_001F2BF0((u8 *)&u->probe);
            now = u->height;
            if (u->player < 2 && 400.0f < now - old)
                BIT(g_005B49E0[u->player], 0x3C, 1) = 1;
            if (u->f19e.f6)
                continue;
            if (u->f27c.f1) {
                if (now < u->pos[1])
                    u->pos[1] = now;
            } else if (!starts_fall(u, SW2E_PGET(u8 *, u->motion))) {
                u->pos[1] = now;
            }
        }
        TIMER0_READ();
        TIMER0_READ();
        for (k = 0x8E, u = (UnitFrame *)g_00574DE0[0x8E]; k >= 0; k--, u--) {
            if (!u->f198.f1)
                continue;
            if (u->target != 0)
                func_001688D0(u);
            else if (u->f198.f4)
                func_00168190(u);
        }
        for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
            if (u->f198.f1 && u->f198.f4) {
                v4_copy(u->old_ground, u->ground);
                v4_copy(u->old_pos, u->pos);
            }
        }
        TIMER0_READ();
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

/* 0x001724C0, 0xF68 bytes. The units touching each other this frame: which may (on the field,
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
            len = SW2E_NZ(sqrtf(d2));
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
            q = 1.0f / SW2E_NZ(sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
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
extern u32 g_005B49E4[], g_005B4AD0[], g_005B4AD4[];

#pragma push
#pragma opt_unroll_loops on
/* 0x00178250, 0x20C bytes, matching. Clears the battle's units: each one dropped (on the field:
 * 0x00164990) and reset (0x001646C0); the 0x40 effect records (their numbers kept, kind 3);
 * both unit grids emptied; the camera, views and duel side cleared (the last loop is unrolled
 * by 5). */
void func_00178250(void)
{
    u8 *u;
    int k;
    u8 *e;
    int i;

    for (k = 0, u = g_00574DE0[0]; k < 0x8F; k++, u += 0x630) {
        if (F198(u, 0))
            func_00164990(u);
        func_001646C0(u, (u8)k);
    }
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
    func_0017E140((u32 *)g_005B2BB0);
    func_0017E140((u32 *)g_005B0D80);
    g_0045CC7C = 1.0f;
    g_0045CC84 = 0xF;
    g_0045D2A4 = 0;
    g_0045D2C8 = 0;
    g_0045D2A8 = 0;
    func_00118850(g_005B2BB0, 0x1E30);
    func_00118850(g_005B0D80, 0x1E30);
    g_0045D2C0 = 0;
    BIT(g_005B4DF0, 0, 0) = 0;
    *(u32 *)g_005B49E0[0] = 0;
    g_0045D2B8 = 0;
    g_005B49E4[0] = 0;
    BIT(g_005B5030, 0, 0) = 0;
    g_005B4AD0[0] = 0;
    g_005B4AD4[0] = 0;
    for (k = 0; k < 15; k++)
        ((u32 *)g_00574DA0)[k] = 0;
}

#pragma pop
extern int g_0045D2A0;                   /* (small data) frames left of the slow grid refresh */
#define SETTING_VIEW (*(int *)PS2_PTR(0x00669DB8))      /* 2, 4: special battle views */
extern u32 g_00669F60[];                 /* (settings +0x200) */
#define SETTING_FLAGS g_00669F60[0]
#define SP_174 (*(int *)PS2_PTR(0x70000174))            /* (scratchpad) refresh the grid now */
void func_00173A70(void);
void func_00174020(void);
void func_0024C240(float dt);

/* The original passes the floats of these four after the pointers. */
#ifndef SW2E_PC
int func_0017E240(u32 *grid, float *at, UnitFrame *u, float r, int big);
void func_0015EE10(UnitFrame *u, float dt, float step);
void func_00166510(UnitFrame *u, float dt);
void func_001AD0F0(u8 *rec, float dt);
#define GRID_ADD(grid, at, u, r, big) func_0017E240(grid, at, u, r, big)
#define UNIT_ACT(u, dt, step) func_0015EE10(u, dt, step)
#define UNIT_MOVE(u, dt) func_00166510(u, dt)
#define EFFECT_STEP(rec, dt) func_001AD0F0(rec, dt)
#else
#define GRID_ADD(grid, at, u, r, big) func_0017E240(r, grid, PS2_ADDR(at), PS2_ADDR(u), big)
#define UNIT_ACT(u, dt, step) func_0015EE10(dt, step, u)
#define UNIT_MOVE(u, dt) func_00166510(dt, u)
#define EFFECT_STEP(rec, dt) func_001AD0F0(dt, rec)
#endif

/* The kind of `u`'s model (0x6A without one). */
static inline u8 model_kind(UnitFrame *u)
{
    return u->model != 0 ? U8(SW2E_PGET(u8 *, u->model), 0x1C) : 0x6A;
}

static inline int kind_2c_1f(u8 k)
{
    int is = k == 0x2C;

    if (!is)
        is = k == 0x1F;
    return is;
}
static inline int kind_2d_1e(u8 k)
{
    int is = k == 0x2D;

    if (!is)
        is = k == 0x1E;
    return is;
}
static inline int ready_motion(UnitFrame *u)
{
    u16 m = U16(SW2E_PGET(u8 *, u->motion), 0);

    return m == 0x4E || m == 0x4F;
}
static inline int my_turn(int k)
{
    return g_0045D2A0 != 0 ? 0 : (u32)g_0045D2C8 % 0xC == (u32)k % 0xC;
}
static inline void full_frame(UnitFrame *u, float dt)
{
    UNIT_ACT(u, dt, 1.0f);
    UNIT_MOVE(u, dt);
    u->f198.f4 = 1;
}

/* 0x001784E0, 0x5DC bytes. The battlefield's frame (not while a menu holds the battle, flag
 * 0x100000): the slow-motion countdown (+0x45D2A8: a quarter speed, func_00254030 at its end),
 * the speed scale back to 1 when no unit is held, both unit grids rebuilt (the second one every
 * 20 frames, or at once when asked), the pushes (func_00173A70 / func_00174020), the 64 effect
 * records and the items, then every unit on the field: the players, the officers in a duel and
 * units with set actions get a full frame; the others one frame in 12 with a 12 times longer
 * step. Mounts follow their riders' action and direction. */
void func_001784E0(float dt)
{
    UnitFrame *u;
    int k;

    TIMER0_READ();
    if (func_0032E7B0() == 0 && (SETTING_FLAGS & 0x100000) == 0) {
        if (g_0045D2A0 != 0)
            g_0045D2A0--;
        if (SP_174 != 0)
            g_0045D2A0 = 0x14;
        if (SETTING_VIEW != 4 && SETTING_VIEW != 2 && g_0045D2A8 != 0) {
            dt *= 0.25f;
            if (--g_0045D2A8 == 0)
                func_00254030();
        }
        g_0045D2A4 = 0;
        for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++)
            if (u->f198.f1 && u->f19c.f1)
                g_0045D2A4 = 1;
        if (g_0045D2A4 == 0)
            g_0045CC7C = 1.0f;
        func_00118850(g_005B2BB0, 0x1E30);
        if (g_0045D2A0 == 0)
            func_00118850(g_005B0D80, 0x1E30);
        for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
            if (!u->f198.f1 || u->f19c.f7)
                continue;
            if (g_0045D2A0 == 0)
                GRID_ADD((u32 *)g_005B0D80, u->pos, u, F32(SW2E_PGET(u8 *, u->body), 0x88), 0);
            if (u->target != 0)
                GRID_ADD((u32 *)g_005B2BB0, u->pos, u, F32(SW2E_PGET(u8 *, u->body), 0x88), (u32)(u->state - 0x3D) < 3);
        }
        if (SETTING_VIEW != 4 && SETTING_VIEW != 2) {
            if ((SETTING_FLAGS & 0x280000) == 0) {
                func_00173A70();
                func_00174020();
            }
            for (k = 0; k < 0x40; k++)
                if (BIT(g_005ADD80[k], 0x8C, 0))
                    EFFECT_STEP(g_005ADD80[k], dt);
            func_0024C240(dt);
        }
        for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
            if (!u->f198.f1)
                continue;
            u->f198.f4 = 0;
            if (u->target != 0) {
                full_frame(u, dt);
            } else if ((U32(SW2E_PGET(u8 *, u->motion), 0x18) & 0x40020) != 0) {
                full_frame(u, dt);
            } else if ((kind_2c_1f(model_kind(u)) || kind_2d_1e(model_kind(u)))
                       && ((u->buttons & 0x783F) != 0 || ready_motion(u))) {
                full_frame(u, dt);
            } else if (my_turn(k)) {
                UNIT_ACT(u, dt, 12.0f);
                UNIT_MOVE(u, 12.0f * dt);
                u->f198.f4 = 1;
            } else {
                u->f198.f4 = 0;
            }
            if (u->mount != 0 && (U32(SW2E_PGET(u8 *, u->motion), 0x18) & 0x8000000) != 0) {
                UnitFrame *mount = SW2E_PGET(UnitFrame *, u->mount);

                mount->buttons = u->buttons;
                v4_copy(mount->move, u->move);
            }
            if (u->f198.f4)
                u->buttons &= 0x3FFF8000;
            u->f199.f3 = 0;
        }
        func_0027A040();
        g_0045D2C8++;
    }
}

float sqrtf(float x);
#define DMA_AT (*(u32 *)PS2_PTR(0x70000158))           /* (scratchpad) the DMA chain's write cursor */
#define SHADOW_RGBA ((float *)PS2_PTR(0x00574D90))      /* the shadows' colour (w: alpha) */
void func_001794D0(float *a, float *b);
void func_0024CA80(void);
void func_001FC020(void);
void func_0024C5C0(float far);
void func_001AE3D0(float far, u8 *rec);

/* out = v x m (VU0 vmula / vmadda over the four rows) */
static void mat_vec(float *out, const float *m, const float *v)
{
    int j;

    for (j = 0; j < 4; j++)
        out[j] = m[j] * v[0] + m[4 + j] * v[1] + m[8 + j] * v[2] + m[12 + j] * v[3];
}

static void cross3(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - b[1] * a[2];
    out[1] = a[2] * b[0] - b[2] * a[0];
    out[2] = a[0] * b[1] - b[0] * a[1];
    out[3] = 0.0f;
}

/* Starts a VU1 batch of one quadword: the shadows' colour with alpha `a` (VU0 vftoi4). */
static u32 *shadow_colour(u32 *p, float a)
{
    int k;

    SHADOW_RGBA[3] = a;
    for (k = 0; k < 4; k++)
        p[k] = (u32)(int)(SHADOW_RGBA[k] * 16.0f);
    return p + 4;
}

static void shadow_header(void)
{
    u32 *p = (u32 *)PS2_PTR(DMA_AT);

    p[0] = 0x10000001;                  /* DMA cnt, 1 quadword */
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x6C010001;                  /* VIF UNPACK V4-32, 1 to 1 */
    p = shadow_colour(p + 4, 255.0f);
    DMA_AT = PS2_ADDR(p);
}

/* A unit's shadow: the matrix (4 rows) and its colour (z: the shade) to VU1, then MSCAL 0. */
static void shadow_packet(const float *m, float alpha, float shade)
{
    u32 *p = (u32 *)PS2_PTR(DMA_AT);
    union { float f; u32 u; } c;

    p[0] = 0x10000005;                  /* DMA cnt, 5 quadwords */
    p[1] = 0;
    p[2] = 0x13000000;                  /* VIF FLUSHA */
    p[3] = 0x6C058000;                  /* VIF UNPACK V4-32, 5 to 0 (+TOPS) */
    {
        int i;
        union { float f; u32 u; } w;

        for (i = 0; i < 16; i++) {
            w.f = m[i];
            p[4 + i] = w.u;
        }
    }
    p = shadow_colour(p + 0x14, alpha);
    c.f = shade;
    p[-2] = c.u;
    p[0] = 0x10000000;                  /* DMA cnt, 0 */
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;                  /* VIF MSCAL 0 */
    DMA_AT = PS2_ADDR(p + 4);
}

extern u8 g_003FC870[];         /* the DMA list that loads the shadows' VU1 program */
extern u8 g_004066F0[];         /* its constants (15 quadwords) */

typedef struct { float m[16]; } Mx;

/* 0x001794D0, 0x1FC bytes, matching. The shadows' set-up for VU1 in the DMA chain: the GS registers (TEST,
 * ALPHA, ZBUF from func_00100FE0) through DIRECT, a call of the static chain at 0x3FC870 (the
 * shadow microcode), the two matrices `a` and `b` unpacked to VU1 address 0xC, and a reference to
 * the 15 quadwords of VIF codes at 0x4066F0. */
void func_001794D0(float *a, float *b)
{
    u64 *q;
    Mx *m, *n;

    dma_tag(0x10000004, 0, 0x13000000, 0x50000004);
    q = (u64 *)g_70000158;
    q[0] = 0x1000000000008003ULL;       /* GIF tag: 3 A+D, end of packet */
    q[1] = 0xE;
    q[2] = 0x7800D;                     /* TEST_1 */
    q[3] = 0x47;
    q[4] = 0x44;                        /* ALPHA_1 */
    q[5] = 0x42;
    q[6] = (u64)(u32)func_00100FE0() | 0x13A000000ULL;   /* ZBUF_1 */
    q[7] = 0x4E;
    g_70000158_SET((u32 *)(q + 8));
    dma_tag(0x50000000, PS2_ADDR(g_003FC870), 0x13000000, 0);
    dma_tag(0x10000008, 0, 0, 0x6C08000C);      /* unpacks 8 quadwords to 0xC */
    m = (Mx *)g_70000158;
    n = m;
    m++;
    m4_copy(n, a);
    n = m;
    m++;
    m4_copy(n, b);
    g_70000158_SET((u32 *)m);
    dma_tag(0x3000000F, PS2_ADDR(g_004066F0), 0, 0);
}

/* 0x00179700, 0xC50 bytes. Draws player `player`'s view of the units (the list of the view:
 * 0x5AD490 with one player, 0x5ACBA0 / 0x5AC2B0 for each of two): for each unit on the field,
 * its place on the screen (the view's matrix at g_0045D2C0), its alpha by distance
 * (func_001BE7C0), whether it is near enough to be drawn (flag 3 of +0x198: under 100 units, or
 * the view's range for officers; flag 2 of +0x19F: the slow-motion highlight), and its shadow
 * (a quad on the ground turned to the ground's normal, or flat under the camera's matrix, sent to
 * VU1); then each unit's model (func_001698D0) after its textures (func_00147F70 /
 * func_00148070; horses func_002AD960, the far ones listed at 0x574DA0 for later), and the
 * 64 effect records' projectiles (func_001AE3D0). */
void func_00179700(int player)
{
    u8 *cam = (u8 *)PS2_PTR(g_0045D2C0);
    float far = F32(cam, 0x23C), range, near, alpha;
    u32 *list;
    int n, k, cut;
    u8 *last = 0, tex = 0;
    float d0, d2;

    shadow_header();
    cut = func_001F2450();
    if ((SETTING_FLAGS & 2) == 0) {
        list = (u32 *)PS2_PTR(0x005AD490);
        n = (int)g_0045D2AC;
    } else if (player == 0) {
        list = (u32 *)PS2_PTR(0x005ACBA0);
        n = (int)g_0045D2B0;
    } else {
        list = (u32 *)PS2_PTR(0x005AC2B0);
        n = (int)g_0045D2B4;
    }
    d0 = F32(cam, 0x1C0) - F32(cam, 0x1D0);
    d2 = F32(cam, 0x1C8) - F32(cam, 0x1D8);
    range = sqrtf(d0 * d0 + d2 * d2);
    near = cut == 0 ? 100.0f : range;
    func_001794D0((float *)(cam + 0xC0), (float *)(cam + 0x80));

    for (k = 0; k < n; k++) {
        Unit *u = g_00574DE0[list[k * 4 + 1]];
        float scr[4];

        if (!BIT(u, 0x198, 1) || S32(u, 0x11C) == 0)
            continue;
        mat_vec(scr, (float *)cam, (float *)(u + 0x90));
        {
            float q = 1.0f / scr[3];

            scr[0] *= q;
            scr[1] *= q;
            scr[2] *= q;
            scr[3] *= q;
        }
        alpha = func_001BE7C0(scr[2], far);
        if (cut == 0 && (SETTING_FLAGS & 2) != 0) {
            U8(u, 0x198) = U8(u, 0x198) & 0xF7;
            U8(u, 0x19F) = U8(u, 0x19F) & 0xFB;
        } else {
            int shown = !BIT(u, 0x198, 5);

            if (S32(u, 0x118) < 0x3C) {
                if (near <= scr[2])
                    shown = 0;
            } else if ((cut == 0 && S32(u, 0x28C) != 0) || range <= scr[2]) {
                shown = 0;
            }
            U8(u, 0x198) = (U8(u, 0x198) & 0xF7) | (shown ? 8 : 0);
            if (g_0045D2A8 == 0 || range <= scr[2])
                U8(u, 0x19F) = U8(u, 0x19F) & 0xFB;
            else
                U8(u, 0x19F) = (U8(u, 0x19F) & 0xFB) | (!BIT(u, 0x198, 5) ? 4 : 0);
        }
        if (cut != 0 && U8(u, 0x14E) < 2) {
            U8(u, 0x198) = U8(u, 0x198) & 0xF7;
            U8(u, 0x19F) = U8(u, 0x19F) & 0xFB;
        }
        if ((u32)(S32(u, 0x118) - 0x3D) >= 3 && !BIT(u, 0x19D, 3)
            && (U32(PTR(u, 0x210), 0x18) & 0x8000000) == 0) {
            float pos[4], m[16], size, shade;
            int i;

            if (S32(u, 0x118) == 0x3C) {        /* a horse: its shadow 40 ahead, larger */
                for (i = 0; i < 4; i++)
                    pos[i] = F32(u, 0x70 + i * 4) * 40.0f + F32(u, 0x90 + i * 4);
                size = 100.0f;
            } else {
                for (i = 0; i < 4; i++)
                    pos[i] = F32(u, 0x90 + i * 4);
                size = 50.0f;
            }
            pos[1] = F32(u, 0xE0);
            shade = (float)U8(u, 0x14D) / 128.0f;
            size = size * 0.75f;
            if (U8(u, 0x181) == 0) {            /* on the ground, turned to its normal */
                const float *nrm = (const float *)(u + 0x100);
                float a[4], b[4];

                cross3(a, nrm, (const float *)(u + 0x70));
                cross3(b, a, nrm);
                for (i = 0; i < 3; i++) {
                    m[i] = a[i] * size;
                    m[4 + i] = nrm[i] * size;
                    m[8 + i] = b[i] * size;
                }
                m[3] = a[3];
                m[7] = nrm[3];
                m[11] = b[3];
                m[12] = pos[0];
                m[13] = pos[1];
                m[14] = pos[2];
                m[15] = 1.0f;
            } else {                            /* flat, under the camera's matrix */
                for (i = 0; i < 16; i++)
                    m[i] = ((const float *)PS2_PTR(0x70000000))[i];
                for (i = 0; i < 3; i++)
                    m[12 + i] += pos[i];
                m[0] = size;
                m[5] = size;
                m[10] = size;
            }
            shadow_packet(m, alpha, shade);
        }
        U8(u, 0x186) = (u8)(u32)alpha;
    }
    func_0024CA80();
    if (SETTING_VIEW != 4 && SETTING_VIEW != 2)
        func_001FC020();

    g_0045D2B8 = 0;
    for (k = 0; k < 0xF; k++)
        ((u32 *)g_00574DA0)[k] = 0;
    func_0014FCB0(cam);
    func_0014FE00();
#ifdef SW2E_PC
    {
        int sw2e_dbg_opt(const char *name);

        func_001500E0(sw2e_dbg_opt("sw2e.dbg_noalpha") ? 0 : 100);
    }
#else
    func_001500E0(100);
#endif
    for (k = 0; k < n; k++) {
        Unit *u = g_00574DE0[list[k * 4 + 1]];

        if (!BIT(u, 0x198, 1) || S32(u, 0x11C) == 0 || (u32)(S32(u, 0x118) - 0x3D) < 3)
            continue;
        if (S32(u, 0x118) == 0x3C && BIT(u, 0x198, 3) && g_0045D2B8 < 0xF) {
            ((u32 *)g_00574DA0)[g_0045D2B8++] = PS2_ADDR(u);
            continue;
        }
        if (S32(u, 0x118) == 0x3C) {
            func_002AD960(u);
        } else if (last == 0 || U32(last, 0x130) != U32(u, 0x130)) {
            func_00147F70(PTR(u, 0x130), U8(u, 0x14F));
        } else if (tex != U8(u, 0x14F)) {
            func_00148070(PTR(u, 0x130), U8(u, 0x14F));
        } else {
            func_001698D0(u, cut);
            continue;
        }
        tex = U8(u, 0x14F);
        last = u;
        func_001698D0(u, cut);
    }
    shadow_header();
    func_001500E0(4);
    func_0024C5C0(far);
    for (k = 0; k < 0x40; k++)
        if (BIT(g_005ADD80[k], 0x8C, 0))
            func_001AE3D0(far, g_005ADD80[k]);
}

/* ---- which units get a model this frame (0x00174CE0, 0x00175A60) ---- */

extern u32 g_0045D2C4;                   /* (small data) the most units with a model */
#define SLOT_HAS_TABLE(st) (*(u32 *)PS2_PTR(0x006CE038 + (st) * 0x150))   /* per kind: shared parts? */
void func_0016A0D0(void *u, float *out, unsigned char node);
int func_00193450(unsigned int view, unsigned char *pos);
void func_00165560(void *u);
void func_001D1D10(unsigned char *u);
int func_00164DA0(void *u, int quick);

/* A list record: the sort key, the unit's number. */
typedef struct {
    float key;
    u32 unit;
    u32 pad[2];
} UnitRec;

/* out = v x m, as mat_vec of func_00179700 */
static void mv4(float *out, const float *m, const float *v)
{
    int j;

    for (j = 0; j < 4; j++)
        out[j] = m[j] * v[0] + m[4 + j] * v[1] + m[8 + j] * v[2] + m[12 + j] * v[3];
}

/* 1 when the point lies outside the clip box of the view matrix m. */
static int clipped(const float *m, const float *p)
{
    float c[4];

    mv4(c, m, p);
    if (c[0] < -c[3] || c[3] < c[0])
        return 1;
    if (c[1] < -c[3] || c[3] < c[1])
        return 1;
    if (c[2] < -c[3] || c[3] < c[2])
        return 1;
    return 0;
}

/* the depth of p in the view: z / w of the view matrix, cut to an integer */
static float view_depth(const float *m, const float *p)
{
    float c[4];

    mv4(c, m, p);
    return (float)(int)(c[2] / c[3]);
}

/* the view's hidden flag of a unit: bit 6 (view 0) or bit 7 (view 1) of +0x198 */
static void set_hidden(Unit *u, int view, int on)
{
    if (view == 0)
        U8(u, 0x198) = (U8(u, 0x198) & 0xBF) | (on ? 0x40 : 0);
    else
        U8(u, 0x198) = (U8(u, 0x198) & 0x7F) | (on ? 0x80 : 0);
}

static int hidden_in(Unit *u, int view)
{
    return view == 0 ? BIT(u, 0x198, 6) != 0 : BIT(u, 0x198, 7) != 0;
}

/* 0x00174CE0, 0xD74 bytes. Fills `out` with the units seen by view `view` (records of 16 bytes:
 * the unit's number at +4) and returns their count. Units that always count (players, their
 * guards, units in states 0x3D-0x3F, units held) are listed with depth 0; riders follow their
 * mounts; the others are clipped by the view's box (cursor +0x140; horses by two of their nodes
 * too) and kept between the near and far depths (32 / 10000, or 64 / 4500 with two players),
 * when they stand on a ground cell the view draws (func_00193450) or are marked. A unit dropped
 * with a model is marked to give it back (bit 0 of +0x199); +0x1BB counts its frames beyond. */
int func_00174CE0(int view, UnitRec *out)
{
    u8 *cur = g_005B4BC0[view];
    float near, far, clip[16], depthm[16];
    int k, n = 0, i;

    if ((SETTING_FLAGS & 2) == 0) {
        near = 32.0f;
        far = 10000.0f;
    } else {
        near = 64.0f;
        far = 4500.0f;
    }
    for (i = 0; i < 16; i++) {
        depthm[i] = F32(cur, i * 4);
        clip[i] = F32(cur, 0x140 + i * 4);
    }
    for (k = 0x8E; k >= 0; k--) {
        Unit *u = g_00574DE0[k];
        u8 *m = PTR(u, 0x28C), *mount;
        float p[4], depth;
        int out_of_view, add = 0;

        if (!BIT(u, 0x198, 1))
            continue;
        if (U8(u, 0x14E) < 4 || (m != 0 && U8(m, 0x14E) < 2) || (u32)(S32(u, 0x118) - 0x3D) < 3
            || (BIT(u, 0x19C, 7) && U8(u, 0x15A) == 0)) {
            /* always listed, at depth 0 */
            F32(u, 0x1C0 + view * 4) = 0.0f;
            p[0] = F32(u, 0x90);
            p[2] = F32(u, 0x98);
            p[3] = F32(u, 0x9C);
            if ((U32(PTR(u, 0x210), 0x18) & 0x20) == 0)
                p[1] = F32(u, 0x44) - F32(PTR(u, 0x114), 0x80);
            else
                p[1] = F32(u, 0x44);
            out_of_view = clipped(clip, p);
            depth = view_depth(depthm, p);
            set_hidden(u, view, out_of_view);
            if (view == k) {
                set_hidden(u, view, 0);
                add = 1;
            } else if (!(far < depth)) {
                add = 1;
            } else if ((u32)(S32(u, 0x118) - 0x3D) < 3 && (SETTING_FLAGS & 0x400000) != 0) {
                set_hidden(u, view, 0);
                add = 1;
            } else {
                if (S32(u, 0x11C) != 0)
                    U8(u, 0x199) = (U8(u, 0x199) & 0xFE) | 1;
                U8(u, 0x1BB) = 0;
            }
        } else if (S32(u, 0x118) < 0x3C && (mount = PTR(u, 0x288)) != 0) {
            /* a rider: as its mount */
            U8(u, 0x1BB) = U8(mount, 0x1BB);
            if (S32(mount, 0x11C) != 0) {
                F32(u, 0x1C0 + view * 4) = near + 10.0f;
                set_hidden(u, view, hidden_in(mount, view));
                add = !hidden_in(mount, view);
            } else {
                if (S32(u, 0x11C) != 0)
                    U8(u, 0x199) = (U8(u, 0x199) & 0xFE) | 1;
                set_hidden(u, view, hidden_in(mount, view));
            }
        } else {
            u32 f = U32(PTR(u, 0x210), 0x18);

            p[0] = F32(u, 0x90);
            p[1] = F32(u, 0x94);
            p[2] = F32(u, 0x98);
            p[3] = F32(u, 0x9C);
            if ((f & 0x40000) == 0)
                p[1] = (f & 0x20) == 0 ? F32(u, 0x44) - F32(PTR(u, 0x114), 0x80) : F32(u, 0x44);
            out_of_view = clipped(clip, p);
            F32(u, 0x1C0 + view * 4) = view_depth(depthm, p);
            if (S32(u, 0x118) == 0x3C && S32(u, 0x11C) != 0) {     /* a horse: its two ends too */
                float a[4], b[4];

                func_0016A0D0(u, a, 0x11);
                func_0016A0D0(u, b, 0xE);
                if (out_of_view)
                    out_of_view = clipped(clip, a);
                if (out_of_view)
                    out_of_view = clipped(clip, b);
            }
            depth = F32(u, 0x1C0 + view * 4);
            if (far < depth || depth < near) {
                if (S32(u, 0x11C) != 0)
                    U8(u, 0x199) = (U8(u, 0x199) & 0xFE) | 1;
                set_hidden(u, view, 1);
                if (far < depth)
                    U8(u, 0x1BB) = U8(u, 0x1BB) + 1;
                else
                    U8(u, 0x1BB) = 0;
            } else {
                set_hidden(u, view, out_of_view);
                U8(u, 0x1BB) = 0;
                if (BIT(u, 0x19F, 0) || S32(u, 0x284) != 0) {
                    add = 1;
                } else if (BIT(g_005B5030, 0, 0)) {
                    if (!out_of_view
                        && (func_00193450(2, u + 0xD0) != 0 || func_00193450(3, u + 0xD0) != 0))
                        add = 1;
                } else if (!out_of_view && func_00193450(0, u + 0xD0) != 0) {
                    add = 1;
                }
                if (!add) {
                    if (S32(u, 0x11C) != 0 && !BIT(u, 0x19F, 0))
                        U8(u, 0x199) = (U8(u, 0x199) & 0xFE) | 1;
                    set_hidden(u, view, 1);
                }
            }
        }
        if (add) {
            if (BIT(u, 0x199, 0))
                U8(u, 0x199) = U8(u, 0x199) & 0xFE;
            out[n].unit = U8(u, 0x14E);
            n++;
        }
    }
    return n;
}

/* The sort key of a listed unit (smaller first): 0 for the players and those that always count;
 * else by depth weighted by its importance (+0x1BA, the side `side` first with two players). */
static float list_key(Unit *u, float depth, float far, int two, int side)
{
    u8 *m = PTR(u, 0x28C);
    int st = S32(u, 0x118);

    if (!two) {
        if (U8(u, 0x14E) < 4 || (m != 0 && U8(m, 0x14E) < 2) || (u32)(st - 0x3D) < 3
            || (BIT(u, 0x19C, 7) && U8(u, 0x15A) == 0))
            return 0.0f;
    } else if ((U8(u, 0x14E) < 2 && side == (signed char)U8(u, 0x154)) || (m != 0 && U8(m, 0x14E) < 2)
               || (u32)(st - 0x3D) < 3) {
        return 0.0f;
    }
    if (st == 0x3C) {
        u8 b;

        if (m == 0)
            return far * 4.0f + depth;
        b = U8(m, 0x1BA);
        if (b < 5)
            return far * (float)b + depth + 0.0f + (float)S32(m, 0x118);
        return (float)b * (far + depth) + (float)S32(m, 0x118) + 0.0f;
    }
    if (!two)
        return (float)U8(u, 0x1BA) * (far + depth) + (float)st + 0.0f;
    if (U8(u, 0x1BA) < 4)
        return side == (signed char)U8(u, 0x154) ? (far + depth) * 2.0f + (float)st + 0.0f : far + depth + (float)st;
    return side == (signed char)U8(u, 0x154) ? (far + depth) * 10.0f * 2.0f + (float)st + 0.0f
                                             : (far + depth) * 10.0f + (float)st + 0.0f;
}

/* One view's list (two players): keys, sorted, then units of kinds without a shared table past
 * the sixth pushed back (and their models given back); returns the count left. */
static u32 view_list(int view, UnitRec *l, float far, Unit *me)
{
    int side = me == 0 ? 3 : (signed char)U8(me, 0x154);
    u32 n = (u32)func_00174CE0(view, l), i, c = 0, dropped = 0;

    for (i = 0; i < n; i++) {
        Unit *u = g_00574DE0[l[i].unit];

        l[i].key = list_key(u, F32(u, 0x1C0 + view * 4), far, 1, side);
        U8(u, 0x198) = U8(u, 0x198) & (view == 0 ? 0xBF : 0x7F);
    }
    func_001183D0(n, l);
    for (i = 0; i < n; i++) {
        Unit *u = g_00574DE0[l[i].unit];

        l[i].key = (float)(int)i;
        if (SLOT_HAS_TABLE(S32(u, 0x118)) == 0) {
            if (c > 5) {
                l[i].key = l[i].key + 100.0f;
                if (S32(u, 0x11C) != 0)
                    U8(u, 0x199) = (U8(u, 0x199) & 0xFE) | 1;
                dropped++;
            }
            c++;
        }
    }
    func_001183D0(n, l);
    return n - dropped;
}

static float fmaxf_(float a, float b) { return a < b ? b : a; }
static float fminf_(float a, float b) { return a < b ? a : b; }

/* 0x00175A60, 0x1AC4 bytes. Which units have a model this frame and in which order they are drawn:
 * the views' lists (func_00174CE0), sorted by importance and depth; the units marked are given back
 * their models (func_00165560 / func_001D1D10); the first ones within the budget (scratchpad
 * 0x70000168, up to g_0045D2C4, less the shared kinds) are kept (+0x181: their shadow kind by
 * rank), the others give their models back; `give` units without a model get one this frame
 * (func_00164DA0; 1 when the grid is refreshed during the start delay); kinds sharing a table
 * get the detail flag (bit 1 of the model +0x20C) past g_0045CC84 units; the distance to the
 * players (+0x150) and the draw key (+0x1C8) are set; the kept units go to 0x5AD490 (+0x1BD:
 * their rank) and, with two players, to each view's list. */
void func_00175A60(u32 give)
{
    static UnitRec own[0x8F];
    UnitRec *l0 = (UnitRec *)PS2_PTR(0x005ACBA0), *l1 = (UnitRec *)PS2_PTR(0x005AC2B0);
    UnitRec *all = (UnitRec *)PS2_PTR(0x005AD490);
    int two = (SETTING_FLAGS & 2) != 0;
    float floor_key, far;
    Unit *p0, *p1;
    u32 n, i, k, budget, kept, detail;
    int a = 0, b = 0, c = 0;
    int j;

    if (two) {
        floor_key = 64.0f;
        far = 4500.0f;
    } else {
        floor_key = 32.0f;
        far = 10000.0f;
    }
    if ((SETTING_FLAGS & 0x20000000) != 0)
        floor_key = 300.0f;
    p0 = BIT(g_00574DE0[0], 0x198, 1) ? g_00574DE0[0] : 0;
    p1 = BIT(g_00574DE0[1], 0x198, 1) ? g_00574DE0[1] : 0;
    for (k = 0; k < 0x8F; k++) {
        Unit *u = g_00574DE0[k];

        if (!BIT(u, 0x198, 1))
            continue;
        U8(u, 0x19C) = U8(u, 0x19C) & 0xEF;
        F32(u, 0x1C0) = far;
        F32(u, 0x1C4) = far;
        U8(u, 0x198) = (U8(u, 0x198) & 0x3F) | 0xC0;
        U8(u, 0x199) = U8(u, 0x199) & 0xFC;
    }

    if (two) {
        g_0045D2B0 = view_list(0, l0, far, p0);
        g_0045D2B4 = view_list(1, l1, far, p1);
        /* both views' visible units, each once, up to 15 per view */
        n = 0;
        for (i = 0; i < g_0045D2B0; i++) {
            Unit *u = g_00574DE0[l0[i].unit];

            if (!BIT(u, 0x198, 1))
                continue;
            if ((int)i < 0xF) {
                own[n++].unit = U8(u, 0x14E);
                U8(u, 0x199) = U8(u, 0x199) & 0xFE;
            } else if (S32(u, 0x11C) != 0 && !BIT(u, 0x19F, 0)) {
                U8(u, 0x199) = (U8(u, 0x199) & 0xFE) | 1;
            }
        }
        for (i = 0; i < g_0045D2B4; i++) {
            Unit *u = g_00574DE0[l1[i].unit];

            if (!BIT(u, 0x198, 1))
                continue;
            if ((int)i < 0xF) {
                int seen = 0;

                for (k = 0; k < n; k++)
                    if (own[k].unit == U8(u, 0x14E))
                        seen = 1;
                if (!seen)
                    own[n++].unit = U8(u, 0x14E);
                U8(u, 0x199) = U8(u, 0x199) & 0xFE;
            } else if (S32(u, 0x11C) != 0 && !BIT(u, 0x19F, 0)) {
                U8(u, 0x199) = (U8(u, 0x199) & 0xFE) | 1;
            }
        }
        g_0045D2AC = n;
        for (i = 0; i < n; i++) {
            Unit *u = g_00574DE0[own[i].unit];

            U8(u, 0x199) = U8(u, 0x199) & 0xFE;
            if (U8(u, 0x14E) < 2)
                own[i].key = 0.0f;
            else if (BIT(u, 0x198, 6))
                own[i].key = fmaxf_(F32(u, 0x1C4), floor_key);
            else if (BIT(u, 0x198, 7))
                own[i].key = fmaxf_(F32(u, 0x1C0), floor_key);
            else
                own[i].key = fmaxf_(fminf_(F32(u, 0x1C0), F32(u, 0x1C4)), floor_key);
        }
        func_001183D0(n, own);
    } else {
        n = (u32)func_00174CE0(0, own);
        g_0045D2AC = n;
        for (i = 0; i < n; i++) {
            Unit *u = g_00574DE0[own[i].unit];

            own[i].key = list_key(u, F32(u, 0x1C0), far, 0, 3);
        }
        func_001183D0(n, own);
    }

    /* models given back */
    for (k = 0; k < 0x8F; k++) {
        Unit *u = g_00574DE0[k];

        if (BIT(u, 0x198, 1) && BIT(u, 0x199, 0) && S32(u, 0x11C) != 0) {
            func_00165560(u);
            func_001D1D10(u);
        }
    }

    /* the budget */
    if (SP_168 < g_0045D2C4)
        SP_168 = SP_168 + 1;
    else
        SP_168 = g_0045D2C4;
    for (j = (int)g_0045D2AC - 1; j >= 0; j--) {
        Unit *u = g_00574DE0[own[j].unit];

        if ((u32)j <= SP_168) {
            if (SLOT_HAS_TABLE(S32(u, 0x118)) == 0) {
                if (S32(u, 0x118) < 0x1C)
                    a++;
                else
                    b++;
            }
            if (S32(u, 0x118) == 0x3C)
                c++;
        }
        U8(u, 0x1BE) = (u8)j;
    }
    if (two) {
        b = 0;
        c = 0;
    } else {
        a = a << 1;
    }
    budget = (u32)(c + a + b);
    if (budget < SP_168) {
        budget = SP_168 - budget;
        if (budget < 3)
            budget = 2;
    } else {
        budget = 2;
    }
    kept = 0;
    for (j = (int)g_0045D2AC - 1; j >= 0; j--) {
        Unit *u = g_00574DE0[own[j].unit];

        if (budget < (u32)j) {
            if (S32(u, 0x11C) != 0 && !BIT(u, 0x19F, 0) && S32(u, 0x284) == 0) {
                func_00165560(u);
                func_001D1D10(u);
            }
            U8(u, 0x1BB) = U8(u, 0x1BB) + 1;
        } else {
            if (j < 5 || U8(u, 0x14E) < 4)
                U8(u, 0x181) = 0;
            else if (j < 0xF)
                U8(u, 0x181) = 1;
            else
                U8(u, 0x181) = 2;
            U8(u, 0x1BB) = 0;
            kept++;
        }
    }
    g_0045D2AC = kept;

    /* models given, detail, distances and draw keys */
    if (SP_174 != 0 && g_0045CC80 == 0)
        give = 1;
    detail = g_0045D2A0 != 0 ? 7 : 0;
    for (i = 0, k = 0; (int)i < (int)g_0045D2AC; i++) {
        Unit *u = g_00574DE0[own[i].unit];
        u8 *model;

        if (S32(u, 0x11C) == 0) {
            if (S32(u, 0x118) >= 0x3C) {
                func_00164DA0(u, g_0045CC80 != 0);
            } else if (PTR(u, 0x28C) != 0) {
                if (S32(PTR(u, 0x28C), 0x11C) != 0)
                    func_00164DA0(u, g_0045CC80 != 0);
            } else if (U8(u, 0x1BA) == 3) {
                func_00164DA0(u, g_0045CC80 != 0);
            } else if (k < give) {
                func_00164DA0(u, g_0045CC80 != 0);
                k++;
            }
        }
        model = PTR(u, 0x11C);
        if (model == 0)
            continue;
        if (SLOT_HAS_TABLE(S32(u, 0x118)) == 0) {
            detail += 2;
            U8(model, 0x20C) = U8(model, 0x20C) & 0xFD;
            U8(u, 0x19C) = U8(u, 0x19C) & 0xEF;
        } else if (two || (u32)g_0045CC84 <= detail) {
            U8(model, 0x20C) = (U8(model, 0x20C) & 0xFD) | 2;
        } else {
            detail++;
            U8(model, 0x20C) = U8(model, 0x20C) & 0xFD;
        }
        {
            float d = 0.0f;
            int have = 0, q;
            Unit *ps[2];

            ps[0] = p0;
            ps[1] = p1;
            for (q = 0; q < 2; q++) {
                float dx, dz, e;

                if (ps[q] == 0)
                    continue;
                dx = F32(u, 0x40) - F32(ps[q], 0x40);
                dz = F32(u, 0x48) - F32(ps[q], 0x48);
                e = dx * dx + dz * dz;
                if (!have || e < d)
                    d = e;
                have = 1;
            }
            if (have)
                F32(u, 0x150) = d;
            else
                S32(u, 0x150) = 0;
        }
        if (two || !BIT(u, 0x19C, 7)) {
            if (U8(u, 0x14E) < 2)
                own[i].key = 0.0f;
            else if (S32(u, 0x118) == 0x3C)
                own[i].key = far * 61.0f;
            else if (U8(u, 0x1BA) < 5)
                own[i].key = (float)(S32(u, 0x118) + 1) * far * 10.0f;
            else
                own[i].key = (float)(0x80 - S32(u, 0x118)) * far * 10.0f;
        } else {
            own[i].key = (float)(S32(u, 0x118) + 1) * (far * 100.0f);
        }
        F32(u, 0x1C8) = own[i].key;
    }

    /* the units drawn, in order */
    n = g_0045D2AC;
    g_0045D2AC = 0;
    for (i = 0; i < n; i++) {
        if (S32(g_00574DE0[own[i].unit], 0x11C) != 0)
            all[g_0045D2AC++] = own[i];
    }
    func_001183D0(g_0045D2AC, all);
    if (two) {
        for (i = 0; i < g_0045D2B0; i++) {
            Unit *u = g_00574DE0[l0[i].unit];

            l0[i].key = BIT(u, 0x198, 1) && S32(u, 0x11C) != 0 ? F32(u, 0x1C8) : 1000000.0f;
        }
        func_001183D0(g_0045D2B0, l0);
        for (i = 0; i < g_0045D2B4; i++) {
            Unit *u = g_00574DE0[l1[i].unit];

            l1[i].key = BIT(u, 0x198, 1) && S32(u, 0x11C) != 0 ? F32(u, 0x1C8) : 1000000.0f;
        }
        func_001183D0(g_0045D2B4, l1);
    }
    for (j = 0; j < (int)g_0045D2AC; j++)
        U8(g_00574DE0[all[j].unit], 0x1BD) = (u8)j;
}

/* ---- the players' input (0x00177530) ---- */

float vu0_atan2(float y, float x);               /* VU0 micro subroutine 0x30 */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */
int func_0035F060(int p);
u32 func_00104130(int port);
void func_00150290(u8 *u, const float *dir, u32 flags);

#define PAD(port) ((u8 *)PS2_PTR(0x00500700 + (port) * 0x88))
#define PAD_READY(port) ((PAD(port)[0x64] & 1) != 0 && (PAD(port)[0x65] & 1) == 1)

/* 0x00177530, 0x99C bytes. Player p's input this frame (pad port at settings +0xCA + p * 0x48):
 * the direction (the left stick, or the D-pad when the settings say so) turned from the camera's
 * view to the field, the buttons through the player's button map (settings +0x2C, functions
 * 0-9: the new presses in bits 0-9, the held ones in bits 15-24), given to the unit
 * (func_00150290); the D-pad also in +0x13C (0x800 up, 0x1000 down, 0x2000 right, 0x4000
 * left); the bodyguards in follow mode copy the player's direction and buttons, the others stop. */
void func_00177530(int p)
{
    int port = *(u8 *)PS2_PTR(0x00669E2A + p * 0x48);
    u8 *cam = (u8 *)PS2_PTR(g_0045D2C0);
    Unit *u = g_00574DE0[p];
    float v[4] = { 0.0f, 0.0f, 0.0f, 0.0f }, m[4][4], d[4], a;
    u32 now, held, bits = 0, pad;
    int i, j;

    if (func_0035F060(p) == 0) {
        if (func_00104130(port) & 0x8000)
            v[0] = 127.0f;
        else if (func_00104130(port) & 0x2000)
            v[0] = -128.0f;
        if (func_00104130(port) & 0x1000)
            v[2] = 127.0f;
        else if (func_00104130(port) & 0x4000)
            v[2] = -128.0f;
        v[2] = v[2] * -1.0f;
    } else {
        u8 x = PAD_READY(port) ? PAD(port)[0x0A] : 0x80;
        u8 y = PAD_READY(port) ? PAD(port)[0x0B] : 0x80;

        if (x != 0x80)
            v[0] = 128.0f - (float)x;
        if (y != 0x80)
            v[2] = 128.0f - (float)y;
        v[2] = v[2] * -1.0f;
    }
    for (i = 0; i < 4; i++)
        d[i] = (F32(cam, 0x1D0 + i * 4) - F32(cam, 0x1C0 + i * 4)) * -1.0f;
    a = vu0_atan2(d[0], d[2]);
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = i == j ? 1.0f : 0.0f;
    vu0_rot_y(m, a);
    for (j = 0; j < 4; j++)
        d[j] = m[0][j] * v[0] + m[1][j] * v[1] + m[2][j] * v[2] + m[3][j] * v[3];

    now = PAD_READY(port) ? *(u16 *)(PAD(port) + 0x4C) : 0;
    held = PAD_READY(port) ? *(u16 *)(PAD(port) + 0x48) : 0;
    for (i = 0; i < 0x10; i++) {
        u8 f = *(u8 *)PS2_PTR(0x00669D8C + p * 0x12 + i);

        if (f < 10) {
            if (now & 1u << i)
                bits |= 1u << f;
            if (held & 1u << i)
                bits |= 1u << (f + 0xF);
        }
    }
    func_00150290(u, d, bits);
    pad = PAD_READY(port) ? *(u16 *)(PAD(port) + 0x4C) : 0;
    if (pad & 0x1000)
        U32(u, 0x13C) |= 0x800;
    if (pad & 0x4000)
        U32(u, 0x13C) |= 0x1000;
    if (pad & 0x2000)
        U32(u, 0x13C) |= 0x2000;
    if (pad & 0x8000)
        U32(u, 0x13C) |= 0x4000;
    for (i = 0; i < 3; i++) {
        Unit *g = g_00574DE0[0x89 + p * 3 + i];

        if (!BIT(g, 0x198, 1))
            continue;
        if (U8(g, 0x15A) == 1) {
            for (j = 0; j < 4; j++)
                U32(g, 0x1D0 + j * 4) = U32(u, 0x1D0 + j * 4);
            U32(g, 0x13C) = U32(u, 0x13C);
        } else {
            U32(g, 0x13C) = 0;
            for (j = 0; j < 4; j++)
                U32(g, 0x1D0 + j * 4) = *(u32 *)PS2_PTR(0x700000C0 + j * 4);
        }
    }
}

/* ---- weapon hits between units (0x00173A70) ---- */

int func_00152840(void *a, void *b, unsigned char *atk);
void func_00151A90(void *u, int a);
void func_00152EE0(void *a, void *b);
int func_0016B630(unsigned char *slot, void *v, float *at);
void func_0016A8A0(void *u, void *v, unsigned char *atk, int r, void *at);
void func_0015FBD0(void *u, void *v);
int func_001F3360(void *probe, u8 *atk);

/* The hit itself: the victim `v` (when there is one) is struck by `u`'s attack at `at`. */
static inline void weapon_hit(UnitFrame *u, UnitFrame *v, u8 *atk, float *at, short *out)
{
    if (v == 0)
        return;
    func_0016A8A0(u, v, atk, func_0016AA60(v, u, atk, at, out, -1), at);
    func_0029F790(v, u, atk, -1);
    if (u->player < 2)
        func_0015FBD0(u, v);
}

/* The one who strikes: a horse's rider when it has one. */
static inline UnitFrame *attacker(UnitFrame *u)
{
    if (u->state == 0x3C && u->rider != 0)
        return SW2E_PGET(UnitFrame *, u->rider);
    return u;
}

/* 0x00173A70, 0x5A4 bytes. The units' attacks this frame: for each unit with a model and an
 * attack under way (its action's +0x14), the enemies around it (the unit grid, 500 beyond its
 * size): two units both clashing (flag 1 of +0x19C) clash (func_00152840: both pushed back,
 * func_00152EE0); else, unless the victim guards it (func_0016B9B0), the first of the two weapon
 * slots (+0x290, 0x70 each, flag 1 of +0x4C) or the ten hit spheres (+0x450, 0x30 each, radius
 * +0x20 doubled for large attacks) that touches strikes. Then the players' weapons and spheres
 * against the stage's objects (func_001F34F0 / func_001F3360). */
void func_00173A70(void)
{
    UnitFrame *u, *v, *w, *by;
    int k;
    u32 j;
    int i, n, done;
    u8 *atk;
    BodyPart *s;
    short out;
    float at[4];
    UnitList list;
    float box[4];
    u32 probe[16];          /* the search's record: the callee fills the rest */
    float size, e;

for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
        if (!u->f198.f1 || u->target == 0 || (atk = PTR(SW2E_PGET(u8 *, u->motion), 0x14)) == 0)
            continue;
        if ((U32(atk, 0x28) & 0x1000) != 0)
            size = 2.0f;
        else
            size = 1.0f;
        e = 500.0f + F32(SW2E_PGET(u8 *, u->body), 0x88);
        list.count = 0;
        box[0] = u->pos[0] - e;
        box[1] = u->pos[0] + e;
        box[2] = u->pos[2] - e;
        box[3] = u->pos[2] + e;
        func_0017E560(g_005B2BB0, &list, box);
        for (j = 0; j < list.count; j++) {
            v = (UnitFrame *)list.found[j];
            done = 0;
            if (!v->f198.f1 || v == u || v->side == u->side)
                continue;
            if (u->f19c.f1 && v->f19c.f1) {
                if (func_00152840(v, u, atk) == 1) {
                    func_00151A90(v, 1);
                    func_00151A90(u, 1);
                    v->f19c.f1 = 0;
                    u->f19c.f1 = 0;
                    func_00152EE0(v, u);
                }
                continue;
            }
            if (func_0016B9B0(v, u, atk, -1) != 0)
                continue;
            for (i = 0; i < 2; i++) {
                WeaponSlot *slot = &u->slots[i];

                if (!done && slot->f4c.f1 && func_0016B630((u8 *)slot, v, at) != 0) {
                    w = v->state == 0x3C ? SW2E_PGET(UnitFrame *, v->rider) : v;
                    weapon_hit(u, w, atk, at, &out);
                    done = 1;
                }
            }
            if (!v->f198.f1)
                continue;
            for (s = u->parts, i = 0; i < 10; i++, s++) {
                if (!done && s->f24.f0 && PART_HITS(v, s->to, at, s->r * size) != 0) {
                    by = attacker(u);
                    v = v->state == 0x3C ? SW2E_PGET(UnitFrame *, v->rider) : v;
                    weapon_hit(by, v, atk, at, &out);
                    break;
                }
            }
        }
    }
    for (k = 0, u = UNIT_FRAMES; k < 2; k++, u++) {
        if (!u->f198.f1 || u->target == 0 || (atk = PTR(SW2E_PGET(u8 *, u->motion), 0x14)) == 0)
            continue;
        for (i = 0; i < 2; i++) {
            WeaponSlot *slot = &u->slots[i];

            if (slot->f4c.f1) {
                u8 *o;

                for (n = 0; n < 2; n++)
                    if ((o = SW2E_PGET(u8 *, slot->near_objs[n])) != 0 && BIT(o, 0x60, 1))
                        func_001F34F0(o, (u8 *)u, atk);
                for (n = 0; n < 2; n++)
                    if ((o = SW2E_PGET(u8 *, slot->far_objs[n])) != 0 && BIT(o, 0x60, 1))
                        func_001F34F0(o, (u8 *)u, atk);
            }
        }
        for (s = u->parts, i = 0; i < 10; i++, s++) {
            if (s->f24.f0) {
                probe[0] = PS2_ADDR(s->from);
                probe[1] = PS2_ADDR(s->to);
                probe[2] = PS2_ADDR(u);
                *(float *)&probe[3] = s->r;
                probe[4] = 0;
                func_001F3360(probe, atk);
            }
        }
    }
}

/* ---- the officers' records each frame (0x001806C0, 0x001809C0) ---- */

int func_0018C160(unsigned char *cell);
void func_001F1910(unsigned char *r);
void func_001F1A30(unsigned char *r);
void func_001EE570(int r);
float func_0018C3F0(float *a, float *b);
void func_00180880(unsigned char *r);
unsigned char *func_0035DCD0(int p);
/* A place on the map (x, z) and a cell of it, compared and copied whole. */
typedef union PlaceXZ {
    u64 all;
    float v[2];
} PlaceXZ;
typedef union CellXZ {
    u16 all;
    u8 v[2];
} CellXZ;
#define PLACE(r, o) (*(PlaceXZ *)((r) + (o)))
#define CELL(r, o) (*(CellXZ *)((r) + (o)))
static inline float wrapped(float a)
{
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}
extern float g_00424EC0[];        /* the eight directions' angles */

/* 0x001809C0, 0x224 bytes, matching. An officer record's place on the map (records of 0x88 bytes at
 * 0x693970), unless flag 0x10000000 of the settings: from its unit when it is on the field
 * (flag 0x20000 of +0x80, func_00180880), else when it moved (flag 0x40 of +0x84, not 0x80);
 * on a cell that may be stood on (func_0018C160): +0x28 takes the new place (+0x30), facing its
 * base's direction when it arrived (+0x38, kinds 3-4 of +0x7B); a new 1000-unit cell (+0x46)
 * and a new 5000-unit cell (+0x40) move it between the area lists (func_001F1910 /
 * func_001F1A30). */
void func_001809C0(u8 *r)
{
    PlaceXZ at;
    CellXZ c1;
    CellXZ c5;
    int x, z;
    u32 moved, held;

    if ((SETTING_FLAGS & 0x10000000) != 0)
        return;
    if ((U32(r, 0x80) & 0x20000) != 0) {
        func_00180880(r);
        moved = 1;
        held = 0;
    } else {
        u32 f = U32(r, 0x84);

        moved = f & 0x40;
        U32(r, 0x84) = f & ~0x40;
        held = f & 0x80;
    }
    at.all = PLACE(r, 0x30).all;
    x = (int)at.v[0];
    z = (int)at.v[1];
    c1.v[0] = x / 1000;
    c1.v[1] = z / 1000;
    if (moved != 0 && held == 0 && func_0018C160(c1.v) != 0) {
        PLACE(r, 0x28).all = at.all;
        if (at.all == PLACE(r, 0x38).all && (U8(r, 0x7B) == 3 || U8(r, 0x7B) == 4) && PTR(r, 4) != 0)
            F32(r, 0x20) = wrapped(g_00424EC0[U8(PTR(r, 4), 0xE)]);
        if (c1.all != CELL(r, 0x46).all) {
            CELL(r, 0x46).all = c1.all;
            c5.v[0] = x / 5000;
            c5.v[1] = z / 5000;
            if (c5.all != CELL(r, 0x40).all) {
                func_001F1910(r);
                CELL(r, 0x40).all = c5.all;
                func_001F1A30(r);
            }
        }
    }
}

extern u8 g_00693970[];
extern int g_006AA5C8[], g_006AA5D0[];     /* per player: a joining record's timer, the officer called (0x1AD none) */
/* An officer record's fields read here. */
typedef struct MapRec {
    u8 pad00[0x28];
    float place[2];                      /* +0x28 its place on the map */
    float field[2];                      /* +0x30 its unit's, on the field */
    u8 pad38[0x64 - 0x38];
    int waited;                          /* +0x64 frames in state 2 */
    int frames;                          /* +0x68 frames alive */
    u8 pad6c[0x7A - 0x6C];
    u8 state;                            /* +0x7A */
    u8 pad7b[0x80 - 0x7B];
    u32 flags;                           /* +0x80 */
    u32 moves;                           /* +0x84 */
} MapRec;
/* Counts the timer down; whether it is at 0. */
static inline u8 timer_run_out(int *t)
{
    if (*t != 0)
        *t = *t - 1;
    return *t == 0;
}
/* The place of record `r`: +0x30 when it is on the field, else +0x28. */
static inline float *record_place(MapRec *r)
{
    return (r->flags & 0x20000) ? r->field : r->place;
}
/* The player who called record `r`. */
typedef enum { P_1ST, P_2ND } PlayerNo;
static inline PlayerNo called_by(MapRec *r)
{
    if (g_006AA5D0[0] == ((u8 *)r - g_00693970) / 0x88)
        return P_1ST;
    return P_2ND;
}

/* 0x001806C0, 0x1C0 bytes, matching. An officer record's counters: frames in state 2 (+0x64), frames
 * alive (+0x68); a record waiting to join a player (flag 0x200000 of +0x80) counts down that
 * player's timer (0x6AA5C8, the second player's unless it is the first one's officer at
 * 0x6AA5D0) and joins at 0 (func_001EE570); one heading for the player (flag 0x100 of +0x84)
 * stops heading when within 300 units. */
void func_001806C0(u8 *p)
{
    MapRec *r = (MapRec *)p;
    PlayerNo other;
    float *a;

    if (r->state == 2)
        r->waited++;
    else
        r->waited = 0;
    r->frames++;
    if ((r->flags & 0x200000) == 0)
        return;
    other = called_by(r);
    if (timer_run_out(&g_006AA5C8[other]) && (SETTING_FLAGS & 4) == 0) {
        func_001EE570(PS2_ADDR(r));
        r->flags &= ~0x200000;
        g_006AA5D0[other] = 0x1AD;
    }
    if ((r->moves & 0x100) != 0) {
        a = record_place(r);
        if (func_0018C3F0(a, record_place((MapRec *)func_0035DCD0(other))) <= 90000.0f)
            r->moves &= ~0x101;
    }
}

/* ---- projectiles against units (0x00174020) ---- */

void func_002A6D20(unsigned int who, int sound);
void func_0016B4A0(void *u);
void func_001AE090(unsigned char *b);
void func_001AD090(unsigned char *b);
void func_001AE1A0(unsigned char *b);
#define SP_D60 (*(int *)PS2_PTR(0x70000D60))           /* (scratchpad) a hit this frame */

/* A projectile (0xC0 bytes). */
typedef struct {
    u8 _0[0x10];
    float dir[4];                       /* +0x10 */
    float turn[4];                      /* +0x20 */
    float pos[4], old_pos[4];           /* +0x30, +0x40 */
    u8 _50[0x20];
    SW2E_PFIELD(u8 *) kind;             /* +0x70: +0x28, +0x30 its flags, +0x43 the kind it bursts into */
    u8 _74[4];
    float r;                            /* +0x78 */
    u8 _7c[4];
    float len;                          /* +0x80 */
    u8 _84[4];
    SW2E_PFIELD(UnitFrame *) owner;     /* +0x88 */
    Bits8 f8c;                          /* bit 0 on */
    u8 _8d[9];
    u16 side;                           /* +0x96 */
    u8 _98[0xC];
    int f_a4;
    u32 age;                            /* +0xA8 */
    u8 _ac[4];
    unsigned long long hit;             /* +0xB0: the models already struck */
    u8 _b8[8];
} Shot;

#define SHOTS ((Shot *)g_005ADD80)
#define SHOT_KIND(b) SW2E_PGET(u8 *, (b)->kind)
#define SHOT_FLAGS(b) U32(SHOT_KIND(b), 0x30)
#ifndef SW2E_PC
#define HIT_BIT(n) (1 << (n))
#else
#define HIT_BIT(n) (1 << ((n) & 0x1F))
#endif

/* Record `n` (0x48 bytes) of the projectile kinds' file. */
static inline u8 *shot_kind(u32 file, int n)
{
    u32 a = file;

    a = n * 0x48 + a;
    a += 0x10;
    return (u8 *)PS2_PTR(a);
}

/* The projectile ends: dropped, or (flag 0x400 of its kind) bursting into the follow-up kind. */
static inline void shot_end(Shot *b)
{
    if ((SHOT_FLAGS(b) & 0x400) != 0) {
        u8 *next = shot_kind(g_0045D2FC, U8(SHOT_KIND(b), 0x43));
        UnitFrame *by = SW2E_PGET(UnitFrame *, b->owner);

        func_001AD090((u8 *)b);
        func_001AE1A0((u8 *)b);
        func_001ACA70(b, next, b->pos, b->turn, by);
    } else {
        func_001AE090((u8 *)b);
    }
}

/* Projectile `b` becomes `u`'s (side 3 without one). */
static inline void shot_owner(Shot *b, UnitFrame *u)
{
    SW2E_PSET(b->owner, u);
    if (u != 0)
        b->side = u->side;
    else
        b->side = 3;
}

/* 0x00174020, 0x88C bytes. The 64 projectile records (0x5ADD80, 0xC0 each) against the units
 * around them (the unit grid, 200 beyond their radius +0x78): a player of the other side guards
 * one with a weapon (kinds with flag 0x40000: func_001AE230 turns it back for the player, with a
 * sound and sparks); else a unit it touches (func_0016B850, once per model: the mask +0xB0) is
 * struck (func_0016AA60 / func_0016A8A0 / func_0029F790), or healed / given an item by kinds of
 * its own side (flags 0x400000 / 0x100000); the projectile ends there unless it pierces (flag
 * 0x20, flag 0x40 through friends, 0x10000000 for 10 frames) or the unit turns it back
 * (func_00273940). With flag 8 of the settings the players' projectiles also stop on the stage
 * objects (func_001F3360). */
void func_00174020(void)
{
    Shot *b;
    UnitFrame *by, *v, *atk, *vic;
    u8 *kind;
    int k, i, r;
    u32 j;
    short out;
    float at[4];
    UnitList list;
    float box[4];
    float d[4];
    u32 probe[16];          /* the search's record: the callee fills the rest */
    float e;

    for (k = 0, b = SHOTS; k < 0x40; k++, b++) {
        if (!b->f8c.f0)
            continue;
        kind = SHOT_KIND(b);
        if ((U32(kind, 0x30) & 0x80) != 0)
            continue;
        by = SW2E_PGET(UnitFrame *, b->owner);
        e = 200.0f + b->r;
        list.count = 0;
        box[0] = b->pos[0] - e;
        box[1] = b->pos[0] + e;
        box[2] = b->pos[2] - e;
        box[3] = b->pos[2] + e;
        func_0017E560(g_005B2BB0, &list, box);
        for (j = 0; j < list.count; j++) {
            v = (UnitFrame *)list.found[j];
            if (!v->f198.f1)
                continue;
            if (by != 0 && by->state == 0x3C && by->rider == 0)
                continue;
            if ((SHOT_FLAGS(b) & 0x40000) != 0 && v->player < 2 && by != 0 && PTR(SW2E_PGET(u8 *, v->motion), 0x14) != 0
                && by->state < 0x3C && v->side != by->side) {
                for (i = 0; i < 2; i++) {
                    WeaponSlot *slot = &v->slots[i];

                    if (slot->f4c.f0 && !slot->f4c.f4 && func_001AE230(b, slot, d, at) != 0) {
                        if (!(0.0001f <= v_dist2(d, PS2_PTR(0x700000C0))))
                            v4_scale(b->dir, b->dir, -1.0f);
                        else
                            v4_copy(b->dir, d);
                        SW2E_PSET(b->owner, v);
                        b->side = v->side;
                        func_002A6D20(v->player, 0x22E);
                        SP_D60 = 1;
                        HIT_SPARKS(7, b->pos, d, 0x200);
                    }
                }
            }
            if (v == by || func_0016B9B0(v, by, kind, k) != 0)
                continue;
            if (v->state >= 0x3C && v->rider == 0
                && ((SHOT_FLAGS(b) & 0x100000) != 0 || (SHOT_FLAGS(b) & 0x400000) != 0 || (SHOT_FLAGS(b) & 0x2000) != 0
                    || (SHOT_FLAGS(b) & 0x1000) != 0))
                continue;
            if (v->target != 0 && (U32(kind, 0x28) & 0x80000000) == 0
                && (b->hit & HIT_BIT(U8(SW2E_PGET(u8 *, v->target), 0x202))) != 0)
                continue;
            if (SHOT_HITS(v, b->pos, b->old_pos, at, b->r, b->len) == 0)
                continue;
            r = 0;
            if (v->target != 0)
                b->hit |= HIT_BIT(U8(SW2E_PGET(u8 *, v->target), 0x202));
            if (by != 0 && by->state == 0x3C && by->rider != 0)
                atk = SW2E_PGET(UnitFrame *, by->rider);
            else
                atk = by;
            vic = v->state == 0x3C ? SW2E_PGET(UnitFrame *, v->rider) : v;
            if (vic == 0)
                continue;
            if ((SHOT_FLAGS(b) & 0x100000) != 0) {
                if (vic->side == b->side && (atk == 0 || b->side == vic->side))
                    func_0016AFE0(vic, k);
            } else if ((SHOT_FLAGS(b) & 0x400000) != 0) {
                if (atk != 0 && vic->side == b->side && b->side == vic->side && vic->player >= 2) {
                    func_0016B230(vic, k);
                    func_0016B4A0(atk);
                }
            } else if (vic->side != b->side && !vic->f19f.f5) {
                r = func_0016AA60(vic, atk, kind, at, &out, k);
                if (atk != 0) {
                    func_0016A8A0(atk, vic, kind, r, at);
                    func_0029F790(vic, atk, kind, U8(SHOT_KIND(b), 0x34));
                }
            }
            vic->f19f.f5 = 1;
            b->f_a4 = 0;
            if (r != 0 && atk != 0) {
                if (atk->player < 2 && (SHOT_FLAGS(b) & 0x2000) != 0)
                    func_001D1360(vic, atk);
                else if ((SHOT_FLAGS(b) & 0x1000) != 0)
                    THROWN_BACK(vic, atk);
            }
            if ((SHOT_FLAGS(b) & 0x40000) != 0 && func_00273940(vic) != 0) {
                v4_normal(b->dir, vic->facing);
                shot_owner(b, v);
                continue;
            }
            if (atk != 0 && func_00273560(atk, kind) != 0)
                continue;
            if ((SHOT_FLAGS(b) & 0x20) != 0)
                continue;
            if (atk != 0 && (SHOT_FLAGS(b) & 0x40) != 0 && vic->side == atk->side)
                continue;
            if ((SHOT_FLAGS(b) & 0x10000000) != 0 && b->age <= 10)
                continue;
            shot_end(b);
            break;
        }
        if ((SETTING_FLAGS & 8) != 0 && b->f8c.f0 && by != 0 && by->player < 2) {
            probe[0] = PS2_ADDR(b->old_pos);
            probe[1] = PS2_ADDR(b->pos);
            probe[2] = PS2_ADDR(by);
            *(float *)&probe[3] = b->r;
            *(float *)&probe[4] = b->len;
            if (func_001F3360(probe, kind) != 0)
                shot_end(b);
        }
    }
}
