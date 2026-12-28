/*
 * map_layers_bullets.c - the projectile set-up, per-frame update and two VU0 helpers of Bullet.c
 * (0x001ACA70-0x001AE4E0). The castle map layer rules once here are in field.c.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Projectile (0xC0 bytes, see bullet.c): +0x00 its base point, +0x10 its direction, +0x20 its
 * offset direction, +0x30 / +0x40 its points now and before, +0x50 / +0x60 a spread direction and
 * its sum, +0x70 its kind, +0x74 speed, +0x78 size, +0x7C offset length, +0x80 height?, +0x84 time
 * left, +0x88 the unit that shot it, +0x8C flags (bit 0 alive, 1 no time limit, 2 frozen, 3 the
 * effect goes through table 0x00410960), +0x96 side, +0x98 / +0x9C / +0xB8 its effect, +0xA0 its
 * model, +0xA4 its target, +0xA8 frames lived, +0xAC fall speed.
 */

#define SW2E_FILE_MAP_LAYERS_BULLETS_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* ---- Projectiles (Bullet.c) ---- */

#define BL_PI 3.14159274f
#define BL_2PI 6.28318548f
#define BF(b, o) (*(float *)((b) + (o)))
#define BV(b, o) ((float *)((b) + (o)))
#define BU(b, o) (*(u32 *)((b) + (o)))

void func_0029DF20(float angle, float m[4][4], float *axis);    /* a rotation about `axis` */

typedef unsigned long long u64;

/* A flag byte: signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
#define BL_BITS(b) ((Bits8 *)((b) + 0x8C))      /* bit 0 in flight, 1 no end, 2 not moved, 3 other effect */

extern float g_00424D00[4];              /* the world's up direction */
extern u8 g_00410960[];                  /* the effects replacing others (flag bit 3) */
extern u8 g_006C3590[][0x30], g_006C3598[][0x30];            /* the simple objects' records */

/* Whether the simple object `s` has a model. */
static inline int has_model(int s)
{
    return *(u32 *)g_006C3598[s] != 0 ? 1 : 0;
}

extern u8 g_00574DE0[][0x630];           /* the units */
#ifdef SW2E_PC
#define BL_SEED (*(u32 *)PS2_PTR(0x7000015C))
#else
#define BL_SEED (*(u32 *)0x7000015C)
#endif

/* `a` brought back into (-pi, pi]. */
#define BL_WRAP(a) (BL_PI < (a) ? (a) - 6.28318548f \
                    : -3.14159274f >= (a) ? 6.28318548f + (a) : (a))

/* |a|. */
#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm {
        .set noreorder
        abs.s r, a
        .set reorder
    }
    return r;
}
#else
#include <math.h>
#define f_abs(a) fabsf(a)
#endif

/* A random number below `n`. */
static inline u32 bl_random(u32 n)
{
    BL_SEED = BL_SEED * 0x41C64E6D + 0x3039;
    return (BL_SEED >> 0x10 & 0xFFFF) % n;
}

/* 0x001AC4E0, 0x110 bytes, matching. A random direction (sin, 0, cos, 0) at `base` plus an angle between
 * `lo` and `hi`. */
static void func_001AC4E0(float lo, float hi, float base, float *out)
{
    float s, c, a;

    a = base + (lo + (hi - lo) / 65535.0f * (float)bl_random(0xFFFF));
    a = BL_WRAP(a);
    f_sincos(a, &s, &c);
    out[0] = s;
    out[2] = c;
    out[1] = 0.0f;
    out[3] = 0.0f;
}

/* The side of a unit. */
static inline int bl_side(const u8 *u)
{
    return u[0x154];
}

/* The angle of (x, z), the arguments set in this order. */
#ifndef SW2E_PC
static inline float bl_angle(float x, float z)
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
#define bl_angle(x, z) f_angle(x, z)
#endif

/* 0x001AC5F0, 0x388 bytes, matching. The enemy unit (of another side than `self`, flag 2 of +0x198, with a
 * model) whose heading from `pos` is closest to that of `dir` (within `best`), farther than `dist`.
 * 0 for none or no `self`. */
static u8 *func_001AC5F0(float best, float dist, float *dir, float *pos, u8 *self)
{
    u8 *found = 0, *u;
    float d[4], to[4], h, a;
    int k;

    if (self == 0)
        return 0;
    v4_normal(d, dir);
    h = BL_WRAP(bl_angle(d[0], d[2]));
    for (k = 0, u = g_00574DE0[0]; k < 0x8F; k++, u += 0x630) {
        if (((Bits8 *)(u + 0x198))->f1 && BU(u, 0x11C) != 0 && u != self
            && bl_side(u) != bl_side(self)) {
            v4_sub(to, u + 0x90, pos);
            if (dist < v_dist(to, PS2_PTR(0x700000C0))) {
                v4_normal(to, to);
                a = BL_WRAP(bl_angle(to[0], to[2])) - h;
                if (a > 3.14159274f)
                    a -= 6.28318548f;
                else if (a < -3.14159274f)
                    a += 6.28318548f;
                a = f_abs(a);
                if (best > a) {
                    best = a;
                    found = u;
                }
            }
        }
    }
    return found;
}

/* v = 0. */
static inline void zero4(float *v)
{
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
}

/* 0x001ACA70, 0x614 bytes, matching. Sets projectile `b` up with kind `kind` at `pos` along `dir`, shot by
 * `unit` (0: none): nothing for a unit flagged +0x19C bit 7 in state 3 (+0x15A) or kinds with flag
 * 0x8000000; speeds and sizes from the kind, a direction turned by the kind's angles (+0x42 about
 * the side axis, +0x41 about Y), a random spread (+0x40), a target for homing kinds (0x8000: aim
 * straight at it once; 0x10000: keep it), its effect (+0x45) and its model (+0x26). */
void func_001ACA70(u8 *b, u8 *kind, float *pos, float *dir, u8 *unit)
{
    float off[4], ahead[4], m[4][4], axis[4];
    float a;
    u8 *by;
    int s;

    if (unit != 0 && ((Bits8 *)(unit + 0x19C))->f7) {
        if (unit[0x15A] == 3 || (BU(kind, 0x30) & 0x8000000))
            return;
    }
    PS2_STOREP(u8 *, b + 0x70, kind);
    BF(b, 0x74) = (float)(int)kind[0x39];
    BF(b, 0x78) = (float)(int)*(u16 *)(kind + 0x36);
    BF(b, 0x7C) = (float)(int)kind[0x3C];
    BF(b, 0x80) = (float)(int)kind[0x38];
    PS2_STOREP(u8 *, b + 0x88, unit);
    if (unit != 0)
        *(u16 *)(b + 0x96) = unit[0x154];
    else
        *(u16 *)(b + 0x96) = 3;
    if (kind[0x17] == 0xFF) {
        BF(b, 0x84) = 0.0f;
        BL_BITS(b)->f1 = 1;
    } else {
        BF(b, 0x84) = (float)(int)kind[0x17];
        BL_BITS(b)->f1 = 0;
    }
    v4_copy(b, pos);
    if (unit != 0 && ((signed char)kind[0x41] != 0 || (signed char)kind[0x42] != 0)) {
        v4_cross(axis, dir, g_00424D00);
        v4_normal(axis, axis);
        func_0029DF20(BL_PI * (float)(signed char)kind[0x42] / 180.0f, m, axis);
        a = BL_PI * (float)(signed char)kind[0x41] / 180.0f;
        m4_turn_y(m, m, a);
        m4_apply(b + 0x10, m, dir);
    } else {
        v4_copy(b + 0x10, dir);
    }
    v4_copy(b + 0x20, b + 0x10);
    if (kind[0x40] > 0) {
        func_001AC4E0(-3.14159274f, BL_PI, 0.0f, BV(b, 0x50));
    } else {
        zero4(BV(b, 0x50));
    }
    zero4(BV(b, 0x60));

    if (BU(kind, 0x30) & 0x8000) {
        u8 *t = func_001AC5F0(0.52359879f, 0.0f, BV(b, 0x10), pos, PS2_LOADP(u8 *, b + 0x88));

        PS2_STOREP(u8 *, b + 0xA4, t);
        if (t != 0) {
            u8 *at = t + 0x90;

            v4_sub(b + 0x10, at, b);
            v4_normal(b + 0x10, b + 0x10);
            v4_copy(b + 0x20, b + 0x10);
        }
        BU(b, 0xA4) = 0;            /* (cleared again in either case) */
    } else if (BU(kind, 0x30) & 0x10000) {
        PS2_STOREP(u8 *, b + 0xA4,
                   func_001AC5F0(0.52359879f, 0.0f, BV(b, 0x10), pos, PS2_LOADP(u8 *, b + 0x88)));
        v4_normal(b + 0x10, b + 0x10);
    } else {
        BU(b, 0xA4) = 0;
    }

    v4_scale(ahead, b + 0x10, BF(b, 0x74));       /* (not used) */
    v4_scale(off, b + 0x20, BF(b, 0x7C));
    v4_add(b + 0x30, off, b);
    v4_copy(b + 0x40, b + 0x30);
    BL_BITS(b)->f0 = 1;
    *(u64 *)(b + 0xB0) = 0;
    if (BU(kind, 0x30) & 1)
        BF(b, 0x04) = BF(b, 0x34) = func_001F2B70(b + 0x30);

    if (kind[0x45] != 0xFF) {
        int e = kind[0x45];

        if (BL_BITS(b)->f3)
            e = g_00410960[e];
        func_0024EB90(e, (u32 *)(b + 0x98), (u32 *)(b + 0x9C), (u32 *)(b + 0xB8),
                      (float *)(b + 0x30), (float *)(b + 0x10), PS2_LOADP(u8 *, b + 0x88));
    }

    s = *(u16 *)(kind + 0x26);
    if (s != 0xFFFF && s != 0) {
        by = PS2_LOADP(u8 *, b + 0x88);
        if (by != 0 && (by[0x158] == 0x58 || by[0x158] == 0x59 || by[0x158] == 0x5A
                        || by[0x158] == 0x5B))
            s += PS2_LOADP(u8 *, b + 0x88)[0x158] - 0x58;
        if (has_model(s)) {
            u8 *mdl;

            PS2_STOREP(u8 *, b + 0xA0, mdl = func_001BE720());
            if (mdl != 0) {
                func_0014FCA0(mdl, g_006C3590[s]);
                ((Bits8 *)(PS2_LOADP(u8 *, b + 0xA0) + 0x168))->f0 = 1;
            }
        }
    }
    BU(b, 0xA8) = 0;
    BF(b, 0xAC) = 0.0f;
}

/* The spread of projectile `b`: the spread sum +0x60 grows along the spread direction +0x50 by
 * `speed`; once it points the same way and leaves the circle of radius `r` around 0, a new random
 * direction turned back about Y. */
static inline void bl_spread(float dt, u8 *b, float r, float speed)
{
    float add[4];

    r = r * r;
    v4_scale(add, b + 0x50, speed * dt);
    v4_add(b + 0x60, b + 0x60, add);
    if (0.0f < v_dot(b + 0x60, b + 0x50) && r < v_distxz2(b + 0x60, PS2_PTR(0x700000C0)))
        func_001AC4E0(-1.57079637f, 1.57079637f,
                      BL_WRAP(BL_PI + bl_angle(BF(b, 0x50), BF(b, 0x58))), BV(b, 0x50));
}

/* A wall test (func_001F3320). */
typedef struct {
    ps2ptr from, to;
    u32 unknown_08;
    float radius, height;
    u32 unknown_14;
    union {
        u32 all;
        u8 kind;
    } hit;                   /* +0x18 */
    u32 unknown_1C;
    float stop[4];           /* +0x20: the point where it stopped */
    float normal[4];         /* +0x30: the wall's normal */
} WallTest;

#ifdef SW2E_PC
extern ps2ptr g_0045D2FC_a;              /* (small data) the projectile kinds' file */
#define g_0045D2FC ((u8 *)PS2_PTR(g_0045D2FC_a))
#else
extern u8 *g_0045D2FC;
#endif
extern float g_0045CC7C;                 /* the time rate */

/* The record of projectile kind `k`. */
static inline u8 *bl_kind(int k)
{
    u8 *list = g_0045D2FC + 0x10;

    return list + k * 0x48;
}

/* 0x001AD0F0, 0xF94 bytes, matching. One frame of projectile `b` (`dt` scaled by the shooter's time rate
 * +0x24C): growth of its speed / size / offset, its move (kind +0x35: 0 straight, 1 stuck to the
 * shooter), turn (+0x3D) and spread, gravity (flag 4), homing (0x10000), walls (0x80000 bounces,
 * else stops; none with 0x20000000) and ground (flag 1 follows it), the effect's direction (effect
 * 0x75), its time running out (then the next kind +0x43 with flag 0x400, else the end). */
void func_001AD0F0(float dt, u8 *b)
{
    float off[4], step[4], turn[4][4];
    float a, d, k, h, *v, lim;
    u8 *seat;
    u8 *kind, *t;
    int test;

    if (!BL_BITS(b)->f0)
        return;
    kind = PS2_LOADP(u8 *, b + 0x70);
    if (PS2_LOADP(u8 *, b + 0x88) != 0)
        dt *= BF(PS2_LOADP(u8 *, b + 0x88), 0x24C);
    else
        dt *= g_0045CC7C;
    if (BU(b, 0xA8) != 0)
        v4_copy(b + 0x40, b + 0x30);

    if (!BL_BITS(b)->f2) {
        BF(b, 0x78) = 0.0f + BF(b, 0x78) + (float)(int)kind[0x3A] * dt;
        BF(b, 0x80) = 0.0f + BF(b, 0x80) + (float)(int)kind[0x3B] * dt;
        BF(b, 0x7C) = BF(b, 0x7C) + (float)(int)kind[0x3E];
        switch (kind[0x35]) {
        case 0:
            v4_scale(step, b + 0x10, BF(b, 0x74) * dt);
            v4_add(b, b, step);
            a = BL_PI * (float)(signed char)kind[0x3D] / 180.0f;
            m4_turn_y(turn, PS2_PTR(0x70000000), a);
            m4_apply(b + 0x20, turn, b + 0x20);
            v4_scale(off, b + 0x20, BF(b, 0x7C));
            if (kind[0x40] > 0) {
                float g, r = (float)(int)kind[0x40];
                float add[4];

                r = r * r;
                g = (float)(int)kind[0x3F] * dt;
                v4_scale(add, b + 0x50, g);
                v4_add(b + 0x60, b + 0x60, add);
                if (v_dot(b + 0x60, b + 0x50) > 0.0f
                    && v_distxz2(b + 0x60, PS2_PTR(0x700000C0)) > r)
                    func_001AC4E0(-1.57079637f, 1.57079637f,
                                  BL_WRAP(BL_PI + bl_angle(BF(b, 0x50), BF(b, 0x58))), BV(b, 0x50));
            }
            v4_add(b + 0x30, off, b);
            v4_add(b + 0x30, b + 0x30, b + 0x60);
            break;
        case 1:
            v4_copy(b, PS2_LOADP(u8 *, b + 0x88) + 0x90);
            seat = PS2_LOADP(u8 *, b + 0x88) + 0x70;
            v4_copy(b + 0x10, seat);
            a = (float)(signed char)kind[0x3D] * dt;
            m4_turn_y(turn, PS2_PTR(0x70000000), BL_PI * a / 180.0f);
            m4_apply(b + 0x20, turn, b + 0x20);
            v4_scale(off, b + 0x20, BF(b, 0x7C));
            if (kind[0x40] > 0) {
                float g, r = (float)(int)kind[0x40];
                float add[4];

                r = r * r;
                g = (float)(int)kind[0x3F] * dt;
                v4_scale(add, b + 0x50, g);
                v4_add(b + 0x60, b + 0x60, add);
                if (v_dot(b + 0x60, b + 0x50) > 0.0f
                    && v_distxz2(b + 0x60, PS2_PTR(0x700000C0)) > r)
                    func_001AC4E0(-1.57079637f, 1.57079637f,
                                  BL_WRAP(BL_PI + bl_angle(BF(b, 0x50), BF(b, 0x58))), BV(b, 0x50));
            }
            v4_add(b + 0x30, off, b);
            v4_add(b + 0x30, b + 0x30, b + 0x60);
            break;
        }
    }

    if (BU(kind, 0x30) & 4) {
        BF(b, 0xAC) = BF(b, 0xAC) + dt;
        BF(b, 0x04) = BF(b, 0x04) + BF(b, 0xAC);
    }

    if (BU(kind, 0x30) & 0x10000) {
        t = PS2_LOADP(u8 *, b + 0xA4);
        if (t != 0) {
            if (BU(t, 0x11C) == 0 || !((Bits8 *)(t + 0x198))->f1) {
                BU(b, 0xA4) = 0;
            } else if (5.0f < (float)BU(b, 0xA8)) {
                float to[4];
                u8 *aim;

                aim = PS2_LOADP(u8 *, b + 0xA4) + 0x90;
                v4_sub(to, aim, b + 0x30);
                to[1] = 0.0f;
                v4_normal(to, to);
                k = ((float)BU(b, 0xA8) - 5.0f) / 60.0f;
                k = 1.0f - (1.0f > k ? k : 1.0f);
                lim = 0.0f;
                if (!(lim <= v_dot(to, b + 0x10))
                    || (BU(PS2_LOADP(u8 *, PS2_LOADP(u8 *, b + 0xA4) + 0x210), 0x18) & 0x800)) {
                    BU(b, 0xA4) = 0;
                    v4_scale(b + 0x50, b + 0x50, 0.25f * k);
                } else {
                    v4_scale(b + 0x50, to, 0.25f * k);
                }
            }
        }
        v4_add(b + 0x10, b + 0x50, b + 0x10);
        v4_normal(b + 0x10, b + 0x10);
    }

    if (!(BU(kind, 0x30) & 0x20000000)) {
        float at[4];

        test = (BU(kind, 0x30) & 0x4000000) ? 0 : 1;
        if (BU(kind, 0x30) & 0x80000) {
            if (0.0001f < v_dist2(b + 0x40, b + 0x30)) {
                WallTest w;

                w.from = PS2_ADDR(b + 0x40);
                w.to = PS2_ADDR(b + 0x30);
                w.unknown_08 = 0;
                w.radius = BF(b, 0x78);
                w.height = BF(b, 0x80);
                func_001F3320((int)PS2_ADDR(&w), test);
                if (w.hit.all & 0x8000) {
                    v4_copy(b + 0x30, b + 0x40);
                } else if (w.hit.all & 0xFF) {
                    /* bounce: the direction mirrored about the wall's normal, slowed to 0.6 */
                    float m[4][4];

                    m4_unit(m);
                    a = bl_angle(BF(b, 0x10), BF(b, 0x18));
                    a += BL_PI;
                    if (a > BL_PI)
                        a -= BL_2PI;
                    d = a - bl_angle(w.normal[0], w.normal[2]);
                    if (d > BL_PI)
                        d -= BL_2PI;
                    else if (d < -BL_PI)
                        d += BL_2PI;
                    d *= -2.0f;
                    BF(b, 0x10) = BF(b, 0x10) * -0.6f;
                    BF(b, 0x18) = BF(b, 0x18) * -0.6f;
                    m4_turn_y(m, m, d);
                    m4_apply(b + 0x10, m, b + 0x10);
                }
            }
        } else if (0.0001f < v_distxz2(b + 0x40, b + 0x30)) {
            WallTest w;
            float from[4], till[4];

            v4_copy(from, b + 0x40);
            v4_copy(till, b + 0x30);
            w.from = PS2_ADDR(from);
            w.to = PS2_ADDR(till);
            w.unknown_08 = 0;
            w.radius = BF(b, 0x78);
            w.height = 2.0f * BF(b, 0x80);
            func_001F3320((int)PS2_ADDR(&w), test);
            if (w.hit.kind != 0) {
                if (BU(kind, 0x30) & 0x100) {
                    v4_copy(b + 0x30, b + 0x40);
                } else {
                    v4_copy(b + 0x30, w.stop);
                    BF(b, 0x84) = 0.0f;
                }
            }
        }

        /* the ground under the new point, from the old height */
        v4_copy(at, b + 0x30);
        at[1] = BF(b, 0x44);
        if (BU(kind, 0x30) & 1) {
            BF(b, 0x34) = func_001F2B70((u8 *)at);
        } else if (BU(kind, 0x30) & 0x80000) {
            h = func_001F2B70((u8 *)at);
            if (h < BF(b, 0x34)) {
                h -= dt;
                BF(b, 0x34) = h;
                BF(b, 0x04) = h;
                BF(b, 0xAC) = 0.0f;
                v4_scale(b + 0x10, b + 0x10, 0.6f);
            }
        } else {
            h = func_001F2B70((u8 *)at);
            if (h < BF(b, 0x34)) {
                BF(b, 0x34) = h;
                BF(b, 0x84) = 0.0f;
            }
        }
    }

    /* effect 0x75 points along the move */
    if (PS2_LOADP(u8 *, b + 0x70)[0x45] == 0x75) {
        if (PS2_LOADP(u8 *, b + 0xB8) != 0) {
            v = PS2_LOADP(float *, PS2_LOADP(u8 *, b + 0xB8) + 4);
            v4_sub(v, b + 0x30, b + 0x40);
            v4_normal(v, v);
        } else if (PS2_LOADP(u8 *, b + 0x98) != 0) {
            v = PS2_LOADP(float *, PS2_LOADP(u8 *, b + 0x98) + 0xF8);
            v4_sub(v, b + 0x30, b + 0x40);
            v4_normal(v, v);
        }
    }

    if (!BL_BITS(b)->f1) {
        BF(b, 0x84) = BF(b, 0x84) - dt;
        if (BF(b, 0x84) <= 0.0f) {
            BF(b, 0x84) = 0.0f;
            if (BU(kind, 0x30) & 0x400) {
                u8 *by = PS2_LOADP(u8 *, b + 0x88);
                u16 side = *(u16 *)(b + 0x96);
                u8 *next = bl_kind(kind[0x43]);

                func_001AD090(b);
                func_001AE1A0(b);
                func_001ACA70(b, next, BV(b, 0x30), BV(b, 0x20), by);
                func_001AE1D0(b, next);
                *(u16 *)(b + 0x96) = side;
            } else {
                func_001AE090(b);
            }
        }
    }
    BU(b, 0xA8) = BU(b, 0xA8) + 1;
}

/* 0x001AE230, 0x19C bytes, matching. Whether projectile `b` (a sphere at its point raised by twice +0x80,
 * radii from +0x80 / +0x78) meets the weapon quad of slot `slot` (corners at +0x20..+0x50 of its
 * record +0x50; func_0016D780 gives the point in `at`); then `dir` is the quad's direction (middle
 * of +0x20/+0x30 minus middle of +0x40/+0x50, unit). */
int func_001AE230(u8 *b, u8 *slot, float *dir, float *at)
{
    u8 *w = PS2_LOADP(u8 *, slot + 0x50);
    float s[4], quad[5][4], mid[4], side[4];
    int r;

    v4_copy(quad[0], w + 0x40);
    v4_copy(quad[4], w + 0x40);
    v4_copy(quad[1], w + 0x50);
    v4_copy(quad[2], w + 0x30);
    v4_copy(quad[3], w + 0x20);
    v4_copy(s, b + 0x30);
    s[1] = 0.0f + s[1] + 2.0f * BF(b, 0x80);
    r = func_0016D780(2.0f * (2.0f * BF(b, 0x80)), 2.0f * BF(b, 0x78), quad[0], s, at);
    if (r != 0) {
        v4_sub(mid, w + 0x20, w + 0x30);
        v4_scale(mid, mid, 0.5f);
        v4_add(mid, mid, w + 0x30);
        v4_sub(side, w + 0x40, w + 0x50);
        v4_scale(side, side, 0.5f);
        v4_add(side, side, w + 0x50);
        v4_sub(dir, mid, side);
        v4_normal(dir, dir);
    }
    return r;
}

#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;              /* the current camera */
#define BL_CAMERA ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#define BL_CAMERA g_0045D2C0
#endif
extern float g_00574D90[];

/* The DMA packet cursor in the scratchpad. */
#define PKT PS2_LOADP(u32 *, PS2_PTR(0x70000158))
#ifdef SW2E_PC
#define PKT_SKIP(n) (*(ps2ptr *)PS2_PTR(0x70000158) += (n) * 4)
#define PKT_PUSH(v) (*PKT = (v), PKT_SKIP(1))
#else
#define PKT_SKIP(n) (*(u32 **)0x70000158 += (n))
#define PKT_PUSH(v) (*(*(u32 **)0x70000158)++ = (v))
#endif

/* 0x001AE3D0, 0x114 bytes, matching. Draws projectile `b`'s model (+0xA0): a VU1 batch setting the shadows'
 * colour (0x00574D90) with alpha from its depth in view (func_001BE7C0, `far`), its matrix (no
 * turn, at its point +0x30) into the model (+0x120), then the model (func_0014F970). */
void func_001AE3D0(float far, u8 *b)
{
    float v[4], alpha;
    u32 *p;
    u8 *mdl = PS2_LOADP(u8 *, b + 0xA0), *at, *cam;

    if (mdl == 0)
        return;
    at = mdl + 0x150;
    cam = BL_CAMERA;
    m4_apply(v, cam, at);
    alpha = func_001BE7C0(v[2], far);
    p = PKT;
    *p++ = 0x10000001;
    *p++ = 0;
    PS2_STOREP(u32 *, PS2_PTR(0x70000158), p);
    PKT_PUSH(0);
    PKT_PUSH(0x6C010001);
    g_00574D90[3] = alpha;
    v4_ftoi4(PKT, g_00574D90);
    PKT_SKIP(4);
    m4_rot_pos(PS2_LOADP(u8 *, b + 0xA0) + 0x120, PS2_PTR(0x700000C0), b + 0x30);
    func_0014F970(PS2_LOADP(u8 *, b + 0xA0));
}
