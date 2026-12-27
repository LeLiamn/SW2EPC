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
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003DD4F0
unsigned int func_003DD4F0(int);         /* not masked here */
#endif
#ifndef SW2E_PC       /* the original callers here see these with their floats last */
#define func_001D14B0 old_001D14B0
#define func_001AE3D0 old_001AE3D0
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
#undef func_001AE3D0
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

#ifndef SW2E_PC
/* f_angle with its arguments in the other order. */
static inline float f_heading(float x, float z)
{
    float r;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        mfc1 $9, z
        qmtc2 $9, vf2
        vcallms 0x30
        qmfc2.i $9, vf1
        mtc1 $9, r
        .set reorder
    }
    return r;
}
#else
#define f_heading(x, z) f_angle(x, z)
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
extern u8 g_005AC2B0[0x8F][0x10], g_005AD490[0x8F][0x10], g_005ACBA0[0x8F][0x10];   /* per unit: two cleared pairs */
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
    u8 _50[4];
    float heading;                      /* +0x54 */
    u8 _58[0x18];
    float facing[4];                    /* +0x70 */
    float offset[4];                    /* +0x80: from its position to its body */
    float ground[4];                    /* +0x90 */
    float old_pos[4], old_ground[4];    /* +0xA0, +0xB0: the frame before */
    u8 _c0[0x10];
    SW2E_PFIELD(float *) probe;         /* +0xD0: the ground search: its point */
    u8 _d4[0xC];
    float height;                       /* +0xE0: the ground's height found */
    u8 _e4[0x1C];
    float normal[4];                    /* +0x100: the ground's */
    SW2E_PFIELD(u8 *) model;            /* +0x110 */
    SW2E_PFIELD(u8 *) body;             /* +0x114: +0x80 its bottom, +0x88 its radius */
    int state;                          /* +0x118 */
    SW2E_PFIELD(u8 *) target;           /* +0x11C */
    u8 _120[0x10];
    SW2E_PFIELD(void *) pictures;       /* +0x130: its texture file */
    u8 _134[8];
    u32 buttons;                        /* +0x13C */
    u8 _140[0xD];
    u8 shade;                           /* +0x14D: its shadow's */
    u8 player;                          /* +0x14E */
    u8 colours;                         /* +0x14F: its palette */
    float range;                        /* +0x150: the square of its distance to the players */
    u8 side;                            /* +0x154 */
    u8 _155[0x23];
    short officer;                      /* +0x178 */
    u16 pushed;                         /* +0x17A: frames spent pushed */
    u8 _17c[4];
    u8 horse;                           /* +0x180: a horse's kind */
    u8 aloft;                           /* +0x181: its shadow lies flat */
    u8 _182[4];
    u8 alpha;                           /* +0x186: by its distance */
    u8 _187[0xB];
    u16 charge;                         /* +0x192: frames of a charge left? */
    u8 _194[3];
    Bits8 touch;                        /* +0x197: 0 touches, 1 charging, 2 horse charging, 3 riding up */
    Bits8 f198, f199;
    u8 _19a[2];
    Bits8 f19c;
    Bits8 f19d;
    Bits8 f19e, f19f;
    u8 _1a0[0x1A];
    u8 level;                           /* +0x1BA */
    u8 beyond;                          /* +0x1BB: frames spent beyond the views' depth */
    u8 _1bc;
    u8 rank, order;                     /* +0x1BD: among the units drawn, +0x1BE: among those seen */
    u8 _1bf;
    float depth[4];                     /* +0x1C0: per view; [2] its draw key */
    float move[4];                      /* +0x1D0 */
    u8 anim[0x30];                      /* +0x1E0 */
    SW2E_PFIELD(u8 *) motion;           /* +0x210: +0 its number, +0x18 its flags */
    u8 _214[0x61];
    u8 held;                            /* +0x275: 0xFF not */
    u8 _276[2];
    u16 next;                           /* +0x278: the action to start */
    u8 _27a[2];
    Bits8 f27c;
    u8 _27d[7];
    SW2E_PFIELD(void *) holder;         /* +0x284 */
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


extern u8 g_00693970[];                  /* the game state (officers from +0x100C0) */
typedef struct { u8 b[0x48]; } HitKind;

static inline u8 *hit_kind(int n)
{
    HitKind *t = (HitKind *)((u8 *)PS2_PTR(g_0045D2FC) + 0x10);

    return (u8 *)&t[n];
}
#define ZERO_VEC     ((float *)PS2_PTR(0x700000C0))        /* in the scratchpad */

typedef struct { u8 b[10]; } KindTable;

static inline int is_held(UnitFrame *u)
{
    return u->holder != 0 ? u->held < 0xFF : 0;
}

typedef struct { u8 _0[0x4C]; float speed; } AnimState;      /* a unit's +0x1E0 */

static inline int fast_enough(UnitFrame *u)
{
    AnimState *a = (AnimState *)u->anim;

    if ((U32(SW2E_PGET(u8 *, u->motion), 0x1C) & 0x8000000) != 0 && !(a->speed < 13.9999f))
        return 1;
    return 0;
}

/* An angle brought into [-pi, pi]. */
static inline float wrap_angle(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

/* The opposite of heading `a`. */
static inline float turned_back(float a)
{
    a += 3.1415927f;
    if (a > 3.1415927f)
        a -= 6.2831855f;
    return a;
}

/* The point of unit `u` the pushes use: its body's centre (+0x90, raised by half its height),
 * or its position in states 0x3D-0x3F. */
static inline void touch_point(float *c, UnitFrame *u, float half)
{
    if ((u32)(u->state - 0x3D) <= 2) {
        v4_copy(c, u->pos);
    } else {
        v4_copy(c, u->ground);
        c[1] += half;
    }
}

static inline int strong_action(UnitFrame *u)
{
    u32 f = U32(SW2E_PGET(u8 *, u->motion), 0x18);

    if ((f & 0x20) != 0 && (f & 0x800) != 0)
        return 1;
    return 0;
}

static inline u8 *officer_of(UnitFrame *u)
{
    return g_00693970 + u->officer * 0xC0 + 0x100C0;
}

/* Whether unit `v` gives way to unit `u` when they overlap (else `u` does): bodies on the ground
 * last, then pushed units, horses by their riders (none loses; players first, then the higher
 * kind, the first player), players, the stronger action, level, rank, the nearest to the players. */
static inline int other_gives_way(UnitFrame *u, UnitFrame *v)
{
    UnitFrame *a, *b;
    u32 ru, rv;

    if ((u32)(u->state - 0x3D) <= 2)
        return 1;
    if ((u32)(v->state - 0x3D) <= 2)
        return 0;
    if (u->f199.f3)
        return 1;
    if (v->f199.f3)
        return 0;
    if (u->state == 0x3C) {
        a = SW2E_PGET(UnitFrame *, u->rider);
        if (v->state == 0x3C) {
            b = SW2E_PGET(UnitFrame *, v->rider);
            if (a == 0)
                return 0;
            if (b == 0)
                return 1;
            if (a->player <= 1) {
                if (b->player <= 1) {
                    if (u->horse == v->horse)
                        return a->player == 0;
                    return u->horse > v->horse;
                }
                return 1;
            }
            if (b->player <= 1)
                return 0;
        }
        return 1;
    }
    if (v->state == 0x3C) {
        a = SW2E_PGET(UnitFrame *, v->rider);
        if (u->state == 0x3C) {
            b = SW2E_PGET(UnitFrame *, u->rider);
            if (a == 0)
                return 0;
            if (b == 0)
                return 1;
            if (a->player <= 1) {
                if (b->player <= 1) {
                    if (u->horse == v->horse)
                        return a->player == 0;
                    return u->horse <= v->horse;
                }
                return 0;
            }
            if (b->player <= 1)
                return 1;
        }
        return 0;
    }
    if (u->player <= 1)
        return 1;
    if (v->player <= 1)
        return 0;
    if (strong_action(u))
        return 1;
    if (strong_action(v))
        return 0;
    if ((u32)u->level < (u32)v->level)
        return 1;
    if ((u32)u->level > (u32)v->level)
        return 0;
    ru = U8(officer_of(u), 0x7B);
    rv = U8(officer_of(v), 0x7B);
    if (ru == rv)
        return u->range < v->range;
    return ru > rv;
}

/* The hit of a charge on a horse of kind `n`. */
static inline u8 *charge_hit(UnitFrame *u)
{
    if (u->horse <= 0xF)
        return hit_kind(g_004066D0[u->horse]);
    if (u->horse <= 0x13) {
        KindTable t = *(KindTable *)g_004066E0;
        u32 x = func_003DD4F0(u->horse);

        if (x <= 9)
            return hit_kind(t.b[x]);
    }
    return hit_kind(g_004066D0[0]);
}

static inline float times(float x, float k)
{
    return x * k;
}

/* 0x00172450, 0x64 bytes, matching. A horse's reach at angle `a`: an ellipse 45 wide and 140 long. */
static float func_00172450(float a)
{
    float s, c, r;

    f_sincos(a, &s, &c);
    s = times(s, 45.0f);
    r = s * s;
    c = times(c, 140.0f);
    return v_sqrt(r + c * c);
}

/* 0x001724C0, 0xF68 bytes, matching. The units touching each other this frame: which may (on the field,
 * with a body, not carried or riding, not in the actions or states that pass through: +0x197
 * bit 0; bit 1 running with a charge, bit 2 horses carrying a rider in a charge, bit 3 units
 * riding up); each pair closer than their radii (a horse's by its facing, 0x00172450) and
 * overlapping in height: the charges first (0x00172170 / 0x00171FE0 may take the touch over),
 * else the one giving way (bodies 0x3D-0x3F, then pushed units, horses by their riders, players,
 * the stronger action, level, rank, the nearest to the players) is pushed out (+0x90, +0x40 from it; bit 2 of +0x199 when
 * `u` is); a horse touching a player of its rider's side stops (0x0015FB50 9). Then frames spent
 * pushed are counted (+0x17A), and charging horses run into units ahead of them (within 1.1
 * times their radius, facing them within 0.75): the hit (0x00172280, by the mount kind's
 * record) stops the horse the same way. */
void func_001724C0(void)
{
    UnitFrame *u, *v, *w;
    int k;
    u32 j;
    float c[4], cv[4], d[4];
    UnitList list;
    float box[4];
    u8 *push = hit_kind(179), *charge = hit_kind(180);
    u8 side;
    float r, hu, hv, ru, rv, rr, d2, len, over;

    for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
        *(u8 *)&u->touch = 0;
        u->f199.f2 = 0;
        if (!u->f198.f1 || u->target == 0)
            continue;
        if ((U32(SW2E_PGET(u8 *, u->motion), 0x18) & 0x200) != 0 || u->mount != 0)
            continue;
        if (is_held(u) || u->f19e.f7 || u->f19c.f7 || u->f19d.f3)
            continue;
        u->touch.f0 = 1;
        if (u->state == 0x3C) {
            if (u->rider != 0 && (U32(SW2E_PGET(u8 *, u->motion), 0x1C) & 0x8000000) != 0)
                u->touch.f2 = 1;
        } else if (u->state <= 0x3B) {
            if (u->charge != 0)
                u->touch.f3 = 1;
            else if ((U32(SW2E_PGET(u8 *, u->motion), 0x18) & 0x8000000) == 0 && fast_enough(u))
                u->touch.f1 = 1;
        }
    }

    for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
        if (!u->touch.f0)
            continue;
        r = 22.0f + F32(SW2E_PGET(u8 *, u->body), 0x88);
        list.count = 0;
        box[0] = u->pos[0] - r;
        box[1] = u->pos[0] + r;
        box[2] = u->pos[2] - r;
        box[3] = u->pos[2] + r;
        func_0017E560(g_005B2BB0, &list, box);
        hu = times(0.5f, F32(SW2E_PGET(u8 *, u->body), 0x84));
        touch_point(c, u, hu);
        ru = F32(SW2E_PGET(u8 *, u->body), 0x88);
        for (j = 0; j < list.count; j++) {
            v = (UnitFrame *)list.found[j];
            if (v == u || !v->touch.f0 || v == SW2E_PGET(UnitFrame *, u->mount)
                || SW2E_PGET(UnitFrame *, v->mount) == u || v == SW2E_PGET(UnitFrame *, u->rider)
                || SW2E_PGET(UnitFrame *, v->rider) == u)
                continue;
            hv = times(0.5f, F32(SW2E_PGET(u8 *, v->body), 0x84));
            touch_point(cv, v, hv);
            v4_sub(d, cv, c);
            if (u->state == 0x3C) {
                ru = func_00172450(wrap_angle(f_heading(d[0], d[2]) - u->heading));
                rv = F32(SW2E_PGET(u8 *, v->body), 0x88);
            } else if (v->state == 0x3C) {
                rv = func_00172450(wrap_angle(turned_back(f_heading(-1.0f * d[0], -1.0f * d[2])) - v->heading));
            } else {
                rv = F32(SW2E_PGET(u8 *, v->body), 0x88);
            }
            rr = g_0045CC78 * (ru + rv);
            d2 = v_distxz2(d, ZERO_VEC);
            if (!(d2 <= rr * rr) || !(f_abs(d[1]) <= hu + hv))
                continue;
            if (u->touch.f3 && !v->f19f.f3 && func_00172170(u, v, charge) != 0)
                continue;
            if (u->touch.f1 && v->state <= 0x3B && func_00171FE0(u, v, push) != 0)
                continue;
            d[1] = 0.0f;
            len = v_sqrt(d2);
            over = rr - len;
            v4_div(d, d, len);
            if (other_gives_way(u, v)) {
                v4_scale(d, d, over);
                v4_add(v->ground, v->ground, d);
                v4_sub(v->pos, v->ground, v->offset);
            } else {
                v4_scale(d, d, -1.0f * over);
                v4_add(u->ground, u->ground, d);
                v4_sub(u->pos, u->ground, u->offset);
                u->f199.f2 = 1;
            }
            if (u->state == 0x3C && v->player <= 1) {
                w = SW2E_PGET(UnitFrame *, u->rider);
                if (w == 0)
                    w = u;
                if (w->player < 2)
                    continue;
                side = v->side;
                if (w->side == side && (U32(SW2E_PGET(u8 *, u->motion), 0x18) & 0x80) != 0) {
                    func_0015FB50(u, 9);
                    u->f19f.f7 = 1;
                }
            }
        }
    }

    for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
        if (u->f199.f2)
            u->pushed++;
        else
            u->pushed = 0;
        if (!u->touch.f2 || u->state != 0x3C)
            continue;
        r = 50.0f + F32(SW2E_PGET(u8 *, u->body), 0x88);
        list.count = 0;
        box[0] = u->pos[0] - r;
        box[1] = u->pos[0] + r;
        box[2] = u->pos[2] - r;
        box[3] = u->pos[2] + r;
        func_0017E560(g_005B2BB0, &list, box);
        hu = times(0.5f, F32(SW2E_PGET(u8 *, u->body), 0x84));
        v4_copy(c, u->ground);
        c[1] += hu;
        ru = times(1.1f, F32(SW2E_PGET(u8 *, u->body), 0x88));
        for (j = 0; j < list.count; j++) {
            v = (UnitFrame *)list.found[j];
            if (v == u || !v->touch.f0 || v->state > 0x3B || v == SW2E_PGET(UnitFrame *, u->mount)
                || SW2E_PGET(UnitFrame *, v->mount) == u || v == SW2E_PGET(UnitFrame *, u->rider)
                || SW2E_PGET(UnitFrame *, v->rider) == u)
                continue;
            hv = times(0.5f, F32(SW2E_PGET(u8 *, v->body), 0x84));
            v4_copy(cv, v->ground);
            cv[1] += hv;
            v4_sub(d, cv, c);
            rr = g_0045CC78 * (ru + F32(SW2E_PGET(u8 *, v->body), 0x88));
            d2 = v_distxz2(d, ZERO_VEC);
            if (!(d2 <= rr * rr) || !(f_abs(d[1]) <= hu + hv))
                continue;
            d[1] = 0.0f;
            v4_normal(d, d);
            if (v_dot(d, u->facing) < 0.75f)
                continue;
            if (func_00172280(u, v, charge_hit(u)) != 0) {
                if ((U32(SW2E_PGET(u8 *, u->motion), 0x18) & 0x80) != 0) {
                    func_0015FB50(u, 9);
                    u->f19f.f7 = 1;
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
extern float g_00574D90[4];              /* the shadows' colour (w: alpha) */
#define SHADOW_RGBA g_00574D90
void func_001794D0(float *a, float *b);
void func_0024CA80(void);
void func_001FC020(void);
void func_0024C5C0(float far);
#ifndef SW2E_PC
void func_001AE3D0(u8 *rec, float far);
#define SHOT_DRAW(rec, far) func_001AE3D0(rec, far)
#else
#define SHOT_DRAW(rec, far) func_001AE3D0(far, rec)
#endif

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

/* Starts a DMA chunk of one VIF unpack and puts the shadows' colour with alpha `a` in it. */
static inline void shadow_colour(float a)
{
    SHADOW_RGBA[3] = a;
    v4_ftoi4(g_70000158, SHADOW_RGBA);
}

static inline void shadow_header(void)
{
    dma_tag(0x10000001, 0, 0, 0x6C010001);      /* unpacks 1 quadword to 1 */
    shadow_colour(255.0f);
    g_70000158_SET(g_70000158 + 4);
}

/* A unit's shadow: the matrix (4 rows) and its colour (z: the shade) to VU1, then MSCAL 0. */
static inline void shadow_packet(const float *m, float alpha, float shade)
{
    union { float f; u32 u; } c;
    Mx *p, *n;

    dma_tag(0x10000005, 0, 0x13000000, 0x6C058000);     /* unpacks 5 quadwords to 0 (+TOPS) */
    p = (Mx *)g_70000158;
    n = p;
    p++;
    m4_copy(n, m);
    g_70000158_SET((u32 *)p);
    shadow_colour(alpha);
    c.f = shade / 128.0f;
    g_70000158[2] = c.u;
    g_70000158_SET(g_70000158 + 4);
    dma_tag(0x10000000, 0, 0, 0x14000000);
}

/* A shadow on the ground at `pos`, turned to the ground's normal `nrm` and the way `facing`. */
static inline void shadow_on_slope(const float *pos, const float *normal, const float *facing, float size,
                                   float alpha, float shade)
{
    const float *nrm = normal;
    float a[4], b[4], s[4][4], m[4][4];

    m4_unit(s);
    s[0][0] = s[1][1] = s[2][2] = size;
    v4_cross(a, nrm, facing);
    v4_cross(b, a, nrm);
    a[3] = b[3] = 0.0f;
    v4_copy(m[0], a);
    v4_copy(m[1], nrm);
    v4_copy(m[2], b);
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    m4_mul(m, s, m);
    m4_move(m, m, pos);
    shadow_packet(m[0], alpha, shade);
}

/* A shadow lying flat at `pos`. */
static inline void shadow_flat(const float *pos, float size, float alpha, float shade)
{
    float m[4][4];

    m4_move(m, PS2_PTR(0x70000000), pos);
    m[0][0] = m[1][1] = m[2][2] = size;
    shadow_packet(m[0], alpha, shade);
}

static inline void set_shown(UnitFrame *u, signed char v)
{
    u->f198.f3 = v;
}
static inline void set_lit(UnitFrame *u, signed char v)
{
    u->f19f.f2 = v;
}
static inline void set_both(UnitFrame *u, int v)
{
    u->f198.f3 = v;
    u->f19f.f2 = v;
}
typedef struct { u32 key; int unit; u32 _8[2]; } SeenUnit;      /* a view's list of units */
#pragma push
#pragma opt_unroll_loops on
#pragma inline_depth(8)
/* 0x00179700, 0xC50 bytes, matching. Draws player `player`'s view of the units (the list of the view:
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
    float *eye, *screen;
    float pos[4], scr[4], far, range, near, alpha, size;
    SeenUnit *seen, *list;
    UnitFrame *u, *last = 0;
    int n, k, cut;
    u8 tex;

    TIMER0_READ();
    shadow_header();
    far = F32(PS2_PTR(g_0045D2C0), 0x23C);
    cut = func_001F2450();
    if (SETTING_FLAGS & 2) {
        if (player == 0) {
            n = g_0045D2B0;
            list = (SeenUnit *)g_005ACBA0;
        } else {
            n = g_0045D2B4;
            list = (SeenUnit *)g_005AC2B0;
        }
    } else {
        n = g_0045D2AC;
        list = (SeenUnit *)g_005AD490;
    }
    eye = (float *)PS2_PTR(g_0045D2C0 + 0x1C0);
    range = v_distxz((float *)PS2_PTR(g_0045D2C0 + 0x1D0), eye);
    near = cut ? range : 100.0f;
    screen = (float *)PS2_PTR(g_0045D2C0 + 0x80);
    func_001794D0((float *)PS2_PTR(g_0045D2C0 + 0xC0), screen);
    for (k = 0, seen = list; k < n; k++, seen++) {
        u = &UNIT_FRAMES[seen->unit];
        if (!u->f198.f1 || u->target == 0)
            continue;
        m4_apply(scr, PS2_PTR(g_0045D2C0), u->ground);
        v4_div(scr, scr, SW2E_NZ(scr[3]));
        alpha = func_001BE7C0(scr[2], far);
        if (!cut && (SETTING_FLAGS & 2)) {
            set_both(u, 0);
        } else {
            if (u->state < 0x3C) {
                if (!(near <= scr[2]))
                    set_shown(u, !u->f198.f5);
                else
                    set_shown(u, 0);
            } else {
                if ((cut || u->rider == 0) && !(range <= scr[2]))
                    set_shown(u, !u->f198.f5);
                else
                    set_shown(u, 0);
            }
            if (g_0045D2A8 != 0 && !(range <= scr[2]))
                set_lit(u, !u->f198.f5);
            else
                set_lit(u, 0);
        }
        if (cut && u->player < 2)
            set_both(u, 0);
        if (!((u32)u->state - 0x3D <= 2) && !u->f19d.f3 && (MOTION_FLAGS(u) & 0x8000000) == 0) {
            if (u->state == 0x3C) {         /* a horse: its shadow 40 ahead, larger */
                v4_scale(pos, u->facing, 40.0f);
                v4_add(pos, pos, u->ground);
                size = 100.0f;
            } else {
                v4_copy(pos, u->ground);
                size = 50.0f;
            }
            pos[1] = u->height;
            if (u->aloft == 0)
                shadow_on_slope(pos, u->normal, u->facing, 0.75f * size, alpha,
                                (float)(u32)u->shade);
            else
                shadow_flat(pos, 0.75f * size, alpha, (float)(u32)u->shade);
        }
        u->alpha = alpha;
    }
    func_0024CA80();
    if (SETTING_VIEW != 4 && SETTING_VIEW != 2)
        func_001FC020();
    g_0045D2B8 = 0;
    for (k = 0; k < 0xF; k++)
        ((u32 *)g_00574DA0)[k] = 0;
    func_0014FCB0((u8 *)PS2_PTR(g_0045D2C0));
    func_0014FE00();
#ifdef SW2E_PC
    {
        int sw2e_dbg_opt(const char *name);

        func_001500E0(sw2e_dbg_opt("sw2e.dbg_noalpha") ? 0 : 100);
    }
#else
    func_001500E0(100);
#endif
    for (k = 0; k < n; k++, list++) {
        u = &UNIT_FRAMES[list->unit];
        if (!u->f198.f1 || u->target == 0 || (u32)(u->state - 0x3D) <= 2)
            continue;
        if (u->state == 0x3C && u->f198.f3 && g_0045D2B8 < 0xF) {
            ((u32 *)g_00574DA0)[g_0045D2B8++] = PS2_ADDR(u);
            continue;
        }
        if (u->state == 0x3C) {
            func_002AD960((u8 *)u);
            tex = u->colours;
            last = u;
        } else if (last == 0 || last->pictures != u->pictures) {
            func_00147F70(SW2E_PGET(void *, u->pictures), u->colours);
            tex = u->colours;
            last = u;
        } else if (tex != u->colours) {
            func_00148070(SW2E_PGET(void *, u->pictures), u->colours);
            tex = u->colours;
            last = u;
        }
        func_001698D0(u, cut);
    }
    shadow_header();
    func_001500E0(4);
    func_0024C5C0(far);
    for (k = 0; k < 0x40; k++) {
        u8 *rec = g_005ADD80[k];

        if (BIT(rec, 0x8C, 0))
            SHOT_DRAW(rec, far);
    }
    TIMER0_READ();
    TIMER0_READ();
}

/* ---- which units get a model this frame (0x00174CE0, 0x00175A60) ---- */

extern u32 g_0045D2C4;                   /* (small data) the most units with a model */
#pragma pop
#define VIEW_LIST0 ((UnitRec *)g_005ACBA0)      /* the units seen by view 0, by view 1; the ones drawn */
#define VIEW_LIST1 ((UnitRec *)g_005AC2B0)
#define DRAW_LIST  ((UnitRec *)g_005AD490)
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

/* Whether the point `p` lies outside the clip box of the view matrix `m`. `c`: work. */
static inline int outside_box(float *c, const float *m, const float *p)
{
    float w;

    m4_apply(c, m, p);
    w = c[3];
    if (c[0] < -w || c[0] > w)
        return 1;
    if (c[1] < -w || c[1] > w)
        return 1;
    if (c[2] < -w || c[2] > w)
        return 1;
    return 0;
}

/* The depth of `p` in the view: z / w of the view matrix `m`, cut to an integer. */
static inline float view_depth(float *c, const float *m, const float *p)
{
    m4_apply(c, m, p);
    return (float)(int)(c[2] / SW2E_NZ(c[3]));
}

/* A unit's hidden flag for a view: bit 6 (view 0) or bit 7 (view 1) of +0x198. */
static inline void set_bit6(UnitFrame *u, signed char on)
{
    u->f198.f6 = on;
}
static inline void set_bit7(UnitFrame *u, signed char on)
{
    u->f198.f7 = on;
}
static inline void set_hidden(UnitFrame *u, int view, int on)
{
    if (view == 0)
        set_bit6(u, on);
    else
        set_bit7(u, on);
}

static inline int is_guard(u32 n)
{
    return n >= 2 && n < 4;
}

/* The two ends of a horse with a model (nodes 0x11 and 0xE). */
static inline int horse_ends(UnitFrame *u, float *a, float *b)
{
    if (u->target != 0) {
        func_0016A0D0(u, a, 0x11);
        func_0016A0D0(u, b, 0xE);
        return 1;
    }
    return 0;
}
#pragma push
#pragma inline_depth(8)
/* 0x00174CE0, 0xD74 bytes, matching. Fills `out` with the units seen by view `view` (records of 16 bytes:
 * the unit's number at +4) and returns their count. Units that always count (players, their
 * guards, units in states 0x3D-0x3F, units held) are listed with depth 0; riders follow their
 * mounts; the others are clipped by the view's box (cursor +0x140; horses by two of their nodes
 * too) and kept between the near and far depths (32 / 10000, or 64 / 4500 with two players),
 * when they stand on a ground cell the view draws (func_00193450) or are marked. A unit dropped
 * with a model is marked to give it back (bit 0 of +0x199); +0x1BB counts its frames beyond. A listed
 * unit loses that mark. */
int func_00174CE0(int view, UnitRec *out)
{
    int n = 0, k, h, hid;
    UnitFrame *m, *mount, *u;
    u32 f;
    float near, far, depth;
    float p[4], a[4], b[4], see[16], clip[16], q[4], cp[4], cq[4], ca[4], cb[4];
    u8 *cur = g_005B4BC0[view];

    near = (SETTING_FLAGS & 2) ? 64.0f : 32.0f;
    far = (SETTING_FLAGS & 2) ? 4500.0f : 10000.0f;
    m4_copy(see, cur);
    m4_copy(clip, cur + 0x140);
    for (u = &UNIT_FRAMES[0x8E], k = 0x8E; k >= 0; k--, u--) {
        if (!u->f198.f1)
            continue;
        m = SW2E_PGET(UnitFrame *, u->rider);
        if (u->player < 2 || is_guard(u->player) || (m != 0 && m->player < 2)
            || (u32)u->state - 0x3D <= 2 || (u->f19c.f7 && u->_155[5] == 0)) {
            /* always listed, at depth 0 */
            u->depth[view] = 0.0f;
            v4_copy(p, u->ground);
            if ((U32(SW2E_PGET(u8 *, u->motion), 0x18) & 0x20) != 0)
                p[1] = u->pos[1];
            else
                p[1] = u->pos[1] - F32(SW2E_PGET(u8 *, u->body), 0x80);
            h = outside_box(cp, clip, p);
            depth = view_depth(cp, see, p);
            set_hidden(u, view, h);
            if (view == k) {
                set_hidden(u, view, 0);
            } else if (far < depth) {
                if ((u32)u->state - 0x3D <= 2 && (SETTING_FLAGS & 0x400000) != 0) {
                    set_hidden(u, view, 0);
                } else {
                    if (u->target != 0)
                        u->f199.f0 = 1;
                    u->beyond = 0;
                    continue;
                }
            }
        } else {
            mount = SW2E_PGET(UnitFrame *, u->mount);
            if (u->state <= 0x3B && mount != 0) {
                /* a rider: as its mount */
                u->beyond = mount->beyond;
                if (mount->target != 0) {
                    u->depth[view] = 10.0f + near;
                    if (view == 0) {
                        set_hidden(u, view, mount->f198.f6);
                        h = mount->f198.f6;
                    } else {
                        set_hidden(u, view, mount->f198.f7);
                        h = mount->f198.f7;
                    }
                    if (h)
                        continue;
                } else {
                    if (u->target != 0)
                        u->f199.f0 = 1;
                    if (view == 0)
                        set_hidden(u, view, mount->f198.f6);
                    else
                        set_hidden(u, view, mount->f198.f7);
                    continue;
                }
            } else {
                v4_copy(q, u->ground);
                f = U32(SW2E_PGET(u8 *, u->motion), 0x18);
                if ((f & 0x40000) == 0) {
                    if ((f & 0x20) != 0)
                        q[1] = u->pos[1];
                    else
                        q[1] = u->pos[1] - F32(SW2E_PGET(u8 *, u->body), 0x80);
                }
                hid = outside_box(cq, clip, q);
                u->depth[view] = view_depth(cq, see, q);
                if (u->state == 0x3C && horse_ends(u, a, b)) {      /* a horse: its two ends too */
                    h = outside_box(ca, clip, a);
                    view_depth(ca, see, a);
                    if (hid)
                        hid = h;
                    if (u->state == 0x3C && u->target != 0) {
                        h = outside_box(cb, clip, b);
                        view_depth(cb, see, b);
                        if (hid)
                            hid = h;
                    }
                }
                if (u->depth[view] > far || u->depth[view] < near) {
                    if (u->target != 0)
                        u->f199.f0 = 1;
                    set_hidden(u, view, 1);
                    if (u->depth[view] > far)
                        u->beyond++;
                    else
                        u->beyond = 0;
                    continue;
                }
                set_hidden(u, view, hid);
                if (hid)
                    u->beyond = 0;
                if (!u->f19f.f0 && u->holder == 0) {
                    if (BIT(g_005B4BC0[1], 0x230, 0)) {       /* two players */
                        if (hid || (func_00193450(2, (u8 *)&u->probe) == 0
                                    && func_00193450(3, (u8 *)&u->probe) == 0)) {
                            if (u->target != 0 && !u->f19f.f0)
                                u->f199.f0 = 1;
                            set_hidden(u, view, 1);
                            continue;
                        }
                    } else if (hid || func_00193450(0, (u8 *)&u->probe) == 0) {
                        if (u->target != 0 && !u->f19f.f0)
                            u->f199.f0 = 1;
                        set_hidden(u, view, 1);
                        continue;
                    }
                }
            }
        }
        if (u->f199.f0)
            u->f199.f0 = 0;
        out->unit = u->player;
        out++;
        n++;
    }
    return n;
}
#pragma pop

/* A unit slot's record per state (see unit_setup.c). */
typedef struct {
    u8 _0[0xE8];
    u32 table;                          /* +0xE8: its parts are shared */
    u8 _ec[0x64];
} KindRec;

extern KindRec g_006CDF50[];

/* The smaller of `a` and `b` (`b` is worked out first). */
static inline float less_of(float b, float a)
{
#ifndef SW2E_PC
    float r;

    asm {
        min.s r, a, b
    }
    return r;
#else
    return f_min(a, b);
#endif
}

/* The sort key of a listed unit (smaller first): 0 for the players and those that always count;
 * else by depth weighted by its importance (+0x1BA, those of side `side` later with two players). */
static inline float list_key(UnitFrame *u, float depth, float far, int side)
{
    UnitFrame *m = SW2E_PGET(UnitFrame *, u->rider);
    float d;
    int st, k;

    if (*(int *)g_00669F60 & 2) {        /* two players */
        if ((u->player <= 1 && side == u->side) || (m != 0 && m->player < 2) || (u32)(u->state - 0x3D) <= 2)
            return 0.0f;
        st = u->state;
        k = u->level;
        if (st == 0x3C) {
            if (m != 0) {
                k = m->level;
                if (k <= 4) {
                    st = m->state; d = 0.0f + depth + far * (float)(u32)k; return d + (float)st;
                }
                st = m->state; return (float)k * (far + depth) + (0.0f + (float)st);
            }
            return 4.0f * far + depth;
        }
        if (k <= 3) {
            if (side == u->side) {
                return 2.0f * (far + depth) + (0.0f + (float)st);
            }
            d = far + depth; return d + (float)st;
        }
        if (side == u->side) {
            return 2.0f * (10.0f * (far + depth)) + (0.0f + (float)st);
        }
        return 10.0f * (far + depth) + (0.0f + (float)st);
    }
    if (u->player < 2 || is_guard(u->player) || (m != 0 && m->player < 2) || (u32)(u->state - 0x3D) <= 2
        || (u->f19c.f7 && u->_155[5] == 0))
        return 0.0f;
    k = u->level;
    if (u->state == 0x3C) {
            if (m != 0) {
                k = m->level;
                if (k <= 4) {
                    st = m->state; d = 0.0f + depth + far * (float)(u32)k; return d + (float)st;
                }
                st = m->state; return (float)k * (far + depth) + (0.0f + (float)st);
            }
            return 4.0f * far + depth;
    }
    return (float)k * (far + depth) + (0.0f + (float)(int)*(u32 *)&u->state);
}
/* 0x00175A60, 0x1AC4 bytes, matching. Which units have a model this frame and in which order they are drawn:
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
    UnitRec own[0x8F];
    int two = (SETTING_FLAGS & 2) != 0;
    float near, far, d;
    UnitFrame *p0, *p1, *u, *m;
    UnitRec *o;
    int a, b, c, j, i, k;
    int wb, wa, wc;
    u32 n;
    u32 dropped, detail, budget, sum, given;
    u8 *model;

    near = two ? 64.0f : 32.0f;
    far = two ? 4500.0f : 10000.0f;
    if ((SETTING_FLAGS & 0x20000000) != 0)
        near = 300.0f;
    p0 = &UNIT_FRAMES[0];
    if (!UNIT_FRAMES[0].f198.f1)
        p0 = 0;
    p1 = &UNIT_FRAMES[1];
    if (!p1->f198.f1)
        p1 = 0;
    for (u = UNIT_FRAMES, k = 0; k < 0x8F; k++, u++) {
        if (!u->f198.f1)
            continue;
        u->f19c.f4 = 0;
        u->depth[0] = far;
        u->depth[1] = far;
        u->f198.f6 = 1;
        u->f198.f7 = 1;
        u->f199.f1 = 0;
        u->f199.f0 = 0;
    }

    if (two) {
        /* each view's list; units of kinds without a shared table past the sixth go last (and
         * give their models back) */
        g_0045D2B0 = func_00174CE0(0, VIEW_LIST0);
        {
            UnitRec *l;
            int i;

            l = VIEW_LIST0;
            for (i = 0; i < g_0045D2B0; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                l->key = list_key(u, u->depth[0], far, p0 != 0 ? p0->side : 3);
                u->f198.f6 = 0;
            }
        }
        func_001183D0(g_0045D2B0, VIEW_LIST0);
        dropped = 0;
        {
            int k, i;
            UnitRec *l;

            k = 0;
            l = VIEW_LIST0;
            for (i = 0; i < g_0045D2B0; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                l->key = (float)i;
                if (g_006CDF50[u->state].table == 0) {
                    if ((u32)k > 5) {
                        l->key += 100.0f;
                        if (u->target != 0)
                            u->f199.f0 = 1;
                        dropped++;
                    }
                    k++;
                }
            }
        }
        func_001183D0(g_0045D2B0, VIEW_LIST0);
        g_0045D2B0 -= dropped;

        g_0045D2B4 = func_00174CE0(1, VIEW_LIST1);
        {
            int i;
            UnitRec *l;

            l = VIEW_LIST1;
            for (i = 0; i < g_0045D2B4; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                l->key = list_key(u, u->depth[1], far, p1 != 0 ? p1->side : 3);
                u->f198.f7 = 0;
            }
        }
        func_001183D0(g_0045D2B4, VIEW_LIST1);
        dropped = 0;
        {
            int k, i;
            UnitRec *l;

            k = 0;
            l = VIEW_LIST1;
            for (i = 0; i < g_0045D2B4; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                l->key = (float)i;
                if (g_006CDF50[u->state].table == 0) {
                    if ((u32)k > 5) {
                        l->key += 100.0f;
                        if (u->target != 0)
                            u->f199.f0 = 1;
                        dropped++;
                    }
                    k++;
                }
            }
        }
        func_001183D0(g_0045D2B4, VIEW_LIST1);
        g_0045D2B4 -= dropped;

        /* both views' visible units, each once, up to 15 per view */
        g_0045D2AC = 0;
        o = own;
        {
            int i;
            UnitRec *l;

            l = VIEW_LIST0;
            for (i = 0; i < g_0045D2B0; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                if (!u->f198.f1)
                    continue;
                if (i <= 0xE) {
                    o->unit = u->player;
                    o++;
                    g_0045D2AC++;
                    u->f199.f0 = 0;
                } else if (u->target != 0 && !u->f19f.f0) {
                    u->f199.f0 = 1;
                }
            }
        }
        {
            int k, seen;
            UnitRec *q;
            int i;
            UnitRec *l;
            u32 n;

            l = VIEW_LIST1;
            for (i = 0; i < g_0045D2B4; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                if (!u->f198.f1)
                    continue;
                if (i <= 0xE) {
                    seen = 0;
                    k = 0;
                    n = g_0045D2AC;
                    if ((u32)k < n) {
                        q = own;
                        do {
                            if (u->player == q->unit)
                                seen = 1;
                            k++;
                            q++;
                        } while ((u32)k < n);
                    }
                    if (!seen) {
                        o->unit = u->player;
                        o++;
                        g_0045D2AC++;
                    }
                    u->f199.f0 = 0;
                } else if (u->target != 0 && !u->f19f.f0) {
                    u->f199.f0 = 1;
                }
            }
        }
        o = own;
        for (i = 0; i < g_0045D2AC; i++, o++) {
            u = &UNIT_FRAMES[o->unit];
            u->f199.f0 = 0;
            if (u->player <= 1) {
                o->key = 0.0f;
            } else if (u->f198.f6) {
                o->key = u->depth[1];
                o->key = f_max(near, o->key);
            } else if (u->f198.f7) {
                o->key = u->depth[0];
                o->key = f_max(near, o->key);
            } else {
                o->key = less_of(u->depth[1], u->depth[0]);
                o->key = f_max(near, o->key);
            }
        }
        func_001183D0(g_0045D2AC, own);
    } else {
        g_0045D2AC = func_00174CE0(0, own);
        {
            int i;
            UnitRec *o;

            o = own;
            for (i = 0; i < g_0045D2AC; i++, o++) {
                u = &UNIT_FRAMES[o->unit];
                o->key = list_key(u, u->depth[0], far, 3);
            }
        }
        func_001183D0(g_0045D2AC, own);
    }

    /* models given back */
    for (k = 0, u = UNIT_FRAMES; k < 0x8F; k++, u++) {
        if (u->f198.f1 && u->f199.f0 && u->target != 0) {
            func_00165560(u);
            func_001D1D10((u8 *)u);
        }
    }

    /* the budget */
    a = 0;
    b = 0;
    c = 0;
    if (SP_168 < g_0045D2C4)
        SP_168++;
    else
        SP_168 = g_0045D2C4;
    j = g_0045D2AC - 1;
    o = &own[j];
    for (; j >= 0; j--, o--) {
        u = &UNIT_FRAMES[o->unit];
        if ((u32)j <= SP_168) {
            if (g_006CDF50[u->state].table == 0) {
                if (u->state <= 0x1B)
                    a++;
                else
                    b++;
            }
            if (*(u32 *)&u->state == 0x3C)
                c++;
        }
        u->order = j;
    }
    if (two) {
        wa = a * 2 - a;
        wb = 0;
        wc = 0;
    } else {
        wa = a * 2;
        wb = b * 2 - b;
        wc = c * 2 - c;
    }
    sum = wc + (wa + wb);
    if (sum < SP_168) {
        budget = SP_168 - sum;
        budget = budget > 2 ? budget : 2;
    } else {
        budget = 2;
    }
    j = g_0045D2AC - 1;
    g_0045D2AC = 0;
    o = &own[j];
    for (; j >= 0; j--, o--) {
        u = &UNIT_FRAMES[o->unit];
        if (budget < (u32)j) {
            if (u->target != 0 && !u->f19f.f0 && u->holder == 0) {
                func_00165560(u);
                func_001D1D10((u8 *)u);
            }
            u->beyond++;
        } else {
            if (j < 5 || u->player < 2 || is_guard(u->player))
                u->aloft = 0;
            else if (j <= 0xE)
                u->aloft = 1;
            else
                u->aloft = 2;
            u->beyond = 0;
            g_0045D2AC++;
        }
    }

    /* models given, detail, distances and draw keys */
    given = 0;
    detail = 0;
    if (SP_174 != 0 && g_0045CC80 == 0)
        give = 1;
    if (g_0045D2A0 != 0)
        detail = 7;
    for (i = 0, o = own; i < (int)(n = g_0045D2AC); i++, o++) {
        u = &UNIT_FRAMES[o->unit];
        if (u->target == 0) {
            if (u->state >= 0x3C) {
                func_00164DA0(u, g_0045CC80 != 0);
            } else if (u->rider != 0) {
                m = SW2E_PGET(UnitFrame *, u->rider);
                if (m->target != 0)
                    func_00164DA0(u, g_0045CC80 != 0);
            } else if (u->level == 3) {
                func_00164DA0(u, g_0045CC80 != 0);
            } else if (given < give) {
                func_00164DA0(u, g_0045CC80 != 0);
                given++;
            }
        }
        model = SW2E_PGET(u8 *, u->target);
        if (model == 0)
            continue;
        if (g_006CDF50[u->state].table == 0) {
            BIT(model, 0x20C, 1) = 0;
            u->f19c.f4 = 0;
            detail += 2;
        } else if (!two && detail < (u32)g_0045CC84) {
            BIT(model, 0x20C, 1) = 0;
            detail++;
        } else {
            BIT(model, 0x20C, 1) = 1;
        }
        if (p0 != 0) {
            u->range = v_distxz2(p0->pos, u->pos);
            if (p1 != 0) {
                d = v_distxz2(p1->pos, u->pos);
                u->range = d > u->range ? u->range : d;
            }
        } else if (p1 != 0) {
            u->range = v_distxz2(p1->pos, u->pos);
        } else {
            u->range = 0.0f;
        }
        if (!two && u->f19c.f7)
            o->key = (float)(u->state + 1) * (100.0f * far);
        else if (u->player <= 1)
            o->key = 0.0f;
        else if (u->state == 0x3C)
            o->key = (float)(u->state + 1) * far;
        else if ((u32)u->level <= 4)
            o->key = (float)(u->state + 1) * (10.0f * far);
        else
            o->key = (float)(0x80 - u->state) * (10.0f * far);
        u->depth[2] = o->key;
    }

    /* the units drawn, in order */
    {
        UnitRec *o, *l;
        int i;

        o = own;
        l = DRAW_LIST;
        g_0045D2AC = 0;
        for (i = 0; i < n; i++, o++) {
            if (UNIT_FRAMES[o->unit].target != 0) {
                *l = *o;
                l++;
                g_0045D2AC++;
            }
        }
    }
    func_001183D0(g_0045D2AC, DRAW_LIST);
    if (two) {
        {
            int i;
            UnitRec *l;

            l = VIEW_LIST0;
            for (i = 0; i < g_0045D2B0; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                if (!u->f198.f1 || u->target == 0)
                    l->key = 1000000.0f;
                else
                    l->key = u->depth[2];
            }
        }
        func_001183D0(g_0045D2B0, VIEW_LIST0);
        {
            int i;
            UnitRec *l;

            l = VIEW_LIST1;
            for (i = 0; i < g_0045D2B4; i++, l++) {
                u = &UNIT_FRAMES[l->unit];
                if (!u->f198.f1 || u->target == 0)
                    l->key = 1000000.0f;
                else
                    l->key = u->depth[2];
            }
        }
        func_001183D0(g_0045D2B4, VIEW_LIST1);
    }
    {
        int j;
        UnitRec *l;

        for (j = 0, l = DRAW_LIST; j < (int)g_0045D2AC; j++, l++)
            UNIT_FRAMES[l->unit].rank = j;
    }
}

/* ---- the players' input (0x00177530) ---- */

float vu0_atan2(float y, float x);               /* VU0 micro subroutine 0x30 */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */
int func_0035F060(int p);
u32 func_00104130(int port);
void func_00150290(u8 *u, const float *dir, u32 flags);


typedef struct {                         /* a pad (see pad.c) */
    u8 pad0[4];
    u8 raw[0x20];                        /* 0x04 the state read (6, 7: the left stick) */
    u8 pad24[0x24];
    u16 held[2];                         /* 0x48 */
    u16 pressed[2];                      /* 0x4C */
    u8 pad50[0x14];
    u8 open, connected;                  /* 0x64 */
    u8 pad66[0x22];
} PadRec;
extern PadRec g_00500700[2];
typedef struct { u8 b[0x88]; } PadRaw;
extern PadRaw g_00500704[2];             /* the pads from +4: the state read (6, 7: the left stick) */
typedef enum { PAD_NO, PAD_YES } PadAnswer;
static inline PadAnswer pad_open(int n)
{
    PadRec *p = &g_00500700[n];

    return (p->open & 1) == 0 ? PAD_NO : PAD_YES;
}
static inline PadAnswer pad_read(int n)
{
    PadRec *p = &g_00500700[n];

    return (p->connected & 1) == 1 ? PAD_YES : PAD_NO;
}
/* Pad `n` plugged in and ready. */
static inline PadAnswer pad_on(int n)
{
    return pad_open(n) == PAD_NO ? PAD_NO : pad_read(n);
}
static inline u8 pad_raw(int n, int k)
{
    PadRaw *r = &g_00500704[n];

    return r->b[k];
}
static inline u8 same_u8(u8 v)
{
    return v;
}
#define PAD_STICK(n, k) ((u8)(pad_on(n) == PAD_NO ? same_u8(0x80) : pad_raw(n, k)))
#define PAD_PRESSED(n) ((u16)(pad_on(n) == PAD_NO ? 0 : g_00500700[n].pressed[0]))
#define PAD_HELD(n) ((u16)(pad_on(n) == PAD_NO ? 0 : g_00500700[n].held[0]))
#define SETTINGS_PAD(p) pad_port(p)
static inline u8 pad_map(int p, int k)
{
    u8 *map = g_00669D60 + p * 0x12 + 0x2C;

    return map[k];
}
static inline u8 pad_port(int p)
{
    u8 *q = g_00669D60 + p * 0x48;

    return q[0xCA];
}
typedef enum { PAD_I0 } PadIndex;
/* 0x00177530, 0x99C bytes, matching. Player p's input this frame (pad port at settings +0xCA + p * 0x48):
 * the direction (the left stick, or the D-pad when the settings say so) turned from the camera's
 * view to the field, the buttons through the player's button map (settings +0x2C, functions
 * 0-9: the new presses in bits 0-9, the held ones in bits 15-24), given to the unit
 * (func_00150290); the D-pad also in +0x13C (0x800 up, 0x1000 down, 0x2000 right, 0x4000
 * left); the bodyguards in follow mode copy the player's direction and buttons, the others stop. */
void func_00177530(int p)
{
    float v[4], d[4], m[4][4], z;
    u8 *u, *cam, *from;
    u32 bits = 0, now, held;
    int port = SETTINGS_PAD(p);
    PadIndex i, j;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    if (func_0035F060(p) != 0) {
        int x = PAD_STICK(port, 6);
        int y;

        if (x != 0x80)
            v[0] = 128.0f - (float)x;
        else
            v[0] = 0.0f;
        y = PAD_STICK(port, 7);
        if (y != 0x80)
            v[2] = 128.0f - (float)y;
        else
            v[2] = 0.0f;
        v[2] = v[2] * -1.0f;
    } else {
        if ((u16)func_00104130(port) & 0x8000)
            v[0] = 127.0f;
        else if ((u16)func_00104130(port) & 0x2000)
            v[0] = -128.0f;
        else
            v[0] = 0.0f;
        if ((u16)func_00104130(port) & 0x1000)
            v[2] = 127.0f;
        else if ((u16)func_00104130(port) & 0x4000)
            v[2] = -128.0f;
        else
            v[2] = 0.0f;
        v[2] = v[2] * -1.0f;
    }
    cam = (u8 *)PS2_PTR(g_0045D2C0);
    from = cam + 0x1C0;
    v4_sub(d, cam + 0x1D0, from);
    v4_scale(d, d, -1.0f);
    m4_unit(m);
    m4_turn_y(m, m, f_heading(d[0], d[2]));
    m4_apply(v, m, v);
    now = PAD_PRESSED(port);
    held = PAD_HELD(port);
    for (j = 0; j < 0x10; j++) {
        int f = pad_map(p, j);

        if (f < 10) {
            if (now & 1 << j)
                bits |= 1 << f;
            if (held & 1 << j)
                bits |= 1 << (f + 0xF);
        }
    }
    u = g_00574DE0[p];
    func_00150290(u, v, bits);
    if (PAD_PRESSED(port) & 0x1000)
        U32(u, 0x13C) |= 0x800;
    if (PAD_PRESSED(port) & 0x4000)
        U32(u, 0x13C) |= 0x1000;
    if (PAD_PRESSED(port) & 0x2000)
        U32(u, 0x13C) |= 0x2000;
    if (PAD_PRESSED(port) & 0x8000)
        U32(u, 0x13C) |= 0x4000;
    for (i = 0; i < 3; i++) {
        u8 *g = g_00574DE0[0x89 + p * 3 + i];

        if (BIT(g, 0x198, 1)) {
            if (U8(g, 0x15A) == 1) {
                v4_copy(g + 0x1D0, u + 0x1D0);
                U32(g, 0x13C) = U32(u, 0x13C);
            } else {
                U32(g, 0x13C) = 0;
                v4_copy(g + 0x1D0, PS2_PTR(0x700000C0));
            }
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

/* 0x00173A70, 0x5A4 bytes, matching. The units' attacks this frame: for each unit with a model and an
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
    int i, m;                /* m: struck already, then the second loop's slot or sphere */
    u8 *atk, *atk2;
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
            m = 0;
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

                if (!m && slot->f4c.f1 && func_0016B630((u8 *)slot, v, at) != 0) {
                    w = v->state == 0x3C ? SW2E_PGET(UnitFrame *, v->rider) : v;
                    weapon_hit(u, w, atk, at, &out);
                    m = 1;
                }
            }
            if (!v->f198.f1)
                continue;
            for (s = u->parts, i = 0; i < 10; i++, s++) {
                if (!m && s->f24.f0 && PART_HITS(v, s->to, at, s->r * size) != 0) {
                    by = attacker(u);
                    v = v->state == 0x3C ? SW2E_PGET(UnitFrame *, v->rider) : v;
                    weapon_hit(by, v, atk, at, &out);
                    break;
                }
            }
        }
    }
    for (k = 0, u = UNIT_FRAMES; k < 2; k++, u++) {
        if (!u->f198.f1 || u->target == 0 || (atk2 = PTR(SW2E_PGET(u8 *, u->motion), 0x14)) == 0)
            continue;
        for (m = 0; m < 2; m++) {
            WeaponSlot *slot = &u->slots[m];

            if (slot->f4c.f1) {
                u8 *o;

                for (i = 0; i < 2; i++)
                    if ((o = SW2E_PGET(u8 *, slot->near_objs[i])) != 0 && BIT(o, 0x60, 1))
                        func_001F34F0(o, (u8 *)u, atk2);
                for (i = 0; i < 2; i++)
                    if ((o = SW2E_PGET(u8 *, slot->far_objs[i])) != 0 && BIT(o, 0x60, 1))
                        func_001F34F0(o, (u8 *)u, atk2);
            }
        }
        for (s = u->parts, m = 0; m < 10; m++, s++) {
            if (s->f24.f0) {
                probe[0] = PS2_ADDR(s->from);
                probe[1] = PS2_ADDR(s->to);
                probe[2] = PS2_ADDR(u);
                *(float *)&probe[3] = s->r;
                probe[4] = 0;
                func_001F3360(probe, atk2);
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
static inline u8 *past_head(u8 *f)
{
    return f + 0x10;
}
static inline u8 *shot_kind(int n)
{
    u8 *f = (u8 *)PS2_PTR(g_0045D2FC);

    f = past_head(f) + n * 0x48;
    return f;
}

/* The projectile ends: dropped, or (flag 0x400 of its kind) bursting into the follow-up kind. */
static inline void shot_end(Shot *b)
{
    if ((SHOT_FLAGS(b) & 0x400) != 0) {
        u8 *next = shot_kind(U8(SHOT_KIND(b), 0x43));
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

/* 0x00174020, 0x88C bytes, matching. The 64 projectile records (0x5ADD80, 0xC0 each) against the units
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
