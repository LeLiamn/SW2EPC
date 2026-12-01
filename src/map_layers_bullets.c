/*
 * map_layers_bullets.c - the hand-made layer rules of two more castle maps (0x001924E0,
 * 0x001929D0, next to field.c's 0x00191830 / 0x00191DE0) and the projectile set-up, per-frame
 * update and two VU0 helpers of Bullet.c (0x001ACA70-0x001AE4E0).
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
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* ---- Castle map layer rules (same scheme as field.c's 0x00191830) ---- */

/* A fixed rectangle of the layer rules tables (0x00425308..). */
#define LR(a) ((u8 *)PS2_PTR(a))

/* Sets rectangle `r` to (x0, z0, x1, z1). */
static u8 *layer_rect(u8 *r, u8 x0, u8 z0, u8 x1, u8 z1)
{
    r[0] = x0;
    r[1] = z0;
    r[2] = x1;
    r[3] = z1;
    return r;
}

/* 0x001924E0, 0x4F0 bytes. The hand-made layer rules of a castle map (stage kind 5), for bank
 * `bank` when the eye stands on layer `layer` at cell `c`: which layers show (the result: bit per
 * layer, 0x40 the bottom, 0x80 fogged) and which cells of the layer grids (0x005BF440 + bank *
 * 0x98D0, 0x1E90 bytes per layer) are drawn or hidden, by the rectangles the cell is in. */
int func_001924E0(int bank, int layer, u8 *c)
{
    u8 *grid = (u8 *)PS2_PTR(0x005BF440) + bank * 0x98D0, r[4];
    int on = 0;

    if (layer >= 1) {
        if (layer == 1) {
            if (func_00191330(LR(0x00425318), c) != 0) {
                on |= 1;
                func_00191450(grid, LR(0x00425318));
                func_00191450(grid, LR(0x00425310));
            } else if (func_00191330(LR(0x00425320), c) != 0) {
                on |= 1;
                func_00191450(grid, LR(0x00425318));
            }
            layer_rect(r, 0x96, 0x47, 0xA0, 0x4A);
            if (func_00191330(LR(0x00425328), c) != 0 || func_00191330(r, c) != 0) {
                on |= 4;
                func_00191450(grid + 0x3D20, LR(0x00425330));
            }
        } else {
            func_00191450(grid, LR(0x00425358));
            func_00191450(grid, LR(0x00425360));
            grid += 0x1E90;
            on |= 3;
            func_00191450(grid, LR(0x00425328));
            if (func_00191330(LR(0x00425328), c) == 0)
                func_001913B0(grid, layer_rect(r, 0x95, 0x47, 0x99, 0x48));
        }
        return on;
    }

    on = 0x40;
    if (layer == -1)
        on = 0xC0;
    else if (func_00191330(LR(0x00425318), c) == 0)
        on |= 0x80;
    if (func_00191330(LR(0x00425308), c) != 0) {
        func_001913B0(grid, layer_rect(r, 0xA1, 0x3B, 0xAA, 0x5A));
        func_001913B0(grid, layer_rect(r, 0x8C, 0x3B, 0x96, 0x47));
        func_001913B0(grid, layer_rect(r, 0x8C, 0x2F, 0xAA, 0x3B));
    }
    func_001914F0(grid, LR(0x00425338), LR(0x00425340), c);
    func_001914F0(grid, LR(0x00425338), LR(0x00425350), c);
    func_001914F0(grid, LR(0x00425348), LR(0x00425340), c);
    func_001914F0(grid, LR(0x00425338), layer_rect(r, 0x8C, 0x59, 0xAC, 0x66), c);
    func_001914F0(grid, LR(0x00425340), layer_rect(r, 0x80, 0x5A, 0x96, 0x66), c);
    func_001914F0(grid, LR(0x00425340), layer_rect(r, 0x80, 0x30, 0x8C, 0x5B), c);
    func_001914F0(grid, LR(0x00425348), layer_rect(r, 0x76, 0x5A, 0x96, 0x70), c);
    func_001914F0(grid, LR(0x00425348), layer_rect(r, 0x76, 0x3A, 0x8C, 0x5A), c);
    func_001914F0(grid, LR(0x00425350), r, c);      /* (the same rectangle again) */
    if (func_00191330(LR(0x00425348), c) != 0 || func_00191330(LR(0x00425338), c) != 0)
        func_00191450(grid, layer_rect(r, 0x97, 0x4D, 0x98, 0x4E));
    grid += 0x1E90;
    if (func_00191330(LR(0x00425318), c) != 0) {
        on |= 2;
        func_00191450(grid, LR(0x00425318));
        func_00191450(grid, LR(0x00425320));
    } else if (func_00191330(LR(0x00425310), c) != 0) {
        on |= 2;
        func_00191450(grid, LR(0x00425318));
    }
    return on;
}

/* 0x001929D0, 0x578 bytes. The same for another castle map (stage kind 6), with the rectangles
 * of 0x00425368..0x004253C8. */
int func_001929D0(int bank, int layer, u8 *c)
{
    u8 *grid = (u8 *)PS2_PTR(0x005BF440) + bank * 0x98D0, r[4], q[4];
    int on = 0;

    if (layer >= 1) {
        if (layer == 1) {
            if (func_00191330(LR(0x004253A0), c) != 0) {
                on |= 1;
                func_00191450(grid, LR(0x004253A0));
                func_00191450(grid, LR(0x00425398));
            } else if (func_00191330(LR(0x004253A8), c) != 0) {
                on |= 1;
                func_00191450(grid, LR(0x004253A0));
            }
            layer_rect(r, 0x32, 0x3D, 0x3C, 0x40);
            if (func_00191330(LR(0x004253B0), c) != 0 || func_00191330(r, c) != 0) {
                on |= 4;
                func_00191450(grid + 0x3D20, LR(0x004253B8));
            }
        } else {
            func_00191450(grid, LR(0x004253C0));
            func_00191450(grid, LR(0x004253C8));
            grid += 0x1E90;
            on |= 3;
            func_00191450(grid, LR(0x004253B0));
            if (func_00191330(LR(0x004253B0), c) == 0)
                func_001913B0(grid, layer_rect(r, 0x31, 0x3D, 0x35, 0x3E));
        }
        return on;
    }

    on = 0xC0;
    func_001914F0(grid, LR(0x00425368), layer_rect(r, 0x28, 0x25, 0x3C, 0x31), c);
    func_001914F0(grid, layer_rect(q, 0x46, 0x40, 0x4F, 0x4B), layer_rect(r, 0x30, 0x42, 0x3B, 0x57), c);
    func_001914F0(grid, layer_rect(q, 0x46, 0x4B, 0x4F, 0x56), layer_rect(r, 0x30, 0x35, 0x3B, 0x50), c);
    func_001914F0(grid, LR(0x00425370), LR(0x00425378), c);
    func_001914F0(grid, LR(0x00425370), LR(0x00425388), c);
    func_001914F0(grid, LR(0x00425380), LR(0x00425378), c);
    func_001914F0(grid, LR(0x00425370), layer_rect(r, 0x28, 0x4F, 0x46, 0x5C), c);
    func_001914F0(grid, LR(0x00425378), layer_rect(r, 0x1C, 0x50, 0x32, 0x5C), c);
    func_001914F0(grid, LR(0x00425378), layer_rect(r, 0x1C, 0x26, 0x28, 0x51), c);
    func_001914F0(grid, LR(0x00425380), layer_rect(r, 0x12, 0x50, 0x32, 0x66), c);
    func_001914F0(grid, LR(0x00425380), layer_rect(r, 0x12, 0x30, 0x28, 0x50), c);
    func_001914F0(grid, LR(0x00425388), r, c);      /* (the same rectangle again) */
    if (func_00191330(LR(0x00425380), c) != 0 || func_00191330(LR(0x00425370), c) != 0)
        func_00191450(grid, layer_rect(r, 0x33, 0x43, 0x34, 0x44));
    func_001913B0(grid, LR(0x00425390));
    if (func_00191330(layer_rect(q, 0x28, 0x46, 0x50, 0x50), c) != 0)
        func_00191450(grid, layer_rect(r, 0x3E, 0x47, 0x50, 0x4F));
    grid += 0x1E90;
    if (func_00191330(LR(0x004253A0), c) != 0) {
        on |= 2;
        func_00191450(grid, LR(0x004253A0));
        func_00191450(grid, LR(0x004253A8));
    } else if (func_00191330(LR(0x00425398), c) != 0) {
        on |= 2;
        func_00191450(grid, LR(0x004253A0));
    }
    return on;
}

/* ---- Projectiles (Bullet.c) ---- */

#define BL_PI 3.14159274f
#define BL_2PI 6.28318548f
#define BF(b, o) (*(float *)((b) + (o)))
#define BV(b, o) ((float *)((b) + (o)))
#define BU(b, o) (*(u32 *)((b) + (o)))

float sqrtf(float x);
void func_0029DF20(float angle, float m[4][4], float *axis);    /* a rotation about `axis` */
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */
float vu0_angle(float x, float z);                               /* VU0 micro subroutine 0x30 */
void func_0024EB90(int effect, int *a, u32 *b, int *c, int *pos, int *dir, int unit);

/* The matrix of rotation `rot` and position `pos` (VU0 micro subroutine 0x50) into m. */
#ifdef SW2E_PC
#include "sw2e_pc.h"
#define BL_MATRIX(m, rot, pos) sw2e_vu0_matrix((float *)(m), (const float *)(rot), (const float *)(pos))
#else
#define BL_MATRIX(m, rot, pos)                                          \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "lqc2 $vf2, 0(%2)\n"                               \
                     "vcallms 0x50\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot), "r"(pos) : "$9", "memory")
#endif

static void bl_copy4(float *d, const float *s)
{
    int k;

    for (k = 0; k < 4; k++)
        d[k] = s[k];
}

/* d = s * f (all four components) */
static void bl_scale4(float *d, const float *s, float f)
{
    int k;

    for (k = 0; k < 4; k++)
        d[k] = s[k] * f;
}

/* v = v / |v.xyz| (VU0 sqrt + div), w = 0 */
static void bl_norm3(float *v)
{
    float q = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

    v[0] *= q;
    v[1] *= q;
    v[2] *= q;
    v[3] = 0.0f;
}

static float bl_dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* out = v x m (VU0 vmula / vmadda over the four rows); out may be v */
static void bl_mat_vec(float *out, float m[4][4], const float *v)
{
    float t[4];
    int j;

    for (j = 0; j < 4; j++)
        t[j] = m[0][j] * v[0] + m[1][j] * v[1] + m[2][j] * v[2] + m[3][j] * v[3];
    bl_copy4(out, t);
}

/* a + pi brought back into (-pi, pi] (the original computes the angle again in each branch) */
static float bl_back_angle(float a)
{
    float f = a + BL_PI;

    if (BL_PI < f)
        return f - BL_2PI;
    if (-BL_PI < f)
        return f;
    return f + BL_2PI;
}

/* 0x001ACA70, 0x614 bytes. Sets projectile `b` up with kind `kind` at `pos` along `dir`, shot by
 * `unit` (0: none): nothing for a unit flagged +0x19C bit 7 in state 3 (+0x15A) or kinds with flag
 * 0x8000000; speeds and sizes from the kind, a direction turned by the kind's angles (+0x42 about
 * the side axis, +0x41 about Y), a random spread (+0x40), a target for homing kinds (0x8000: aim
 * straight at it once; 0x10000: keep it), its effect (+0x45) and its model (+0x26). */
void func_001ACA70(u8 *b, u8 *kind, float *pos, float *dir, u8 *unit)
{
    float m[4][4], axis[4], off[4];
    u32 flags, s;
    u8 *t, *by;
    int k;

    if (unit != 0 && (unit[0x19C] & 0x80)) {
        if (unit[0x15A] == 3)
            return;
        if (BU(kind, 0x30) & 0x8000000)
            return;
    }
    BU(b, 0x70) = PS2_ADDR(kind);
    BF(b, 0x74) = (float)kind[0x39];
    BF(b, 0x78) = (float)*(u16 *)(kind + 0x36);
    BF(b, 0x7C) = (float)kind[0x3C];
    BF(b, 0x80) = (float)kind[0x38];
    BU(b, 0x88) = PS2_ADDR(unit);
    if (unit != 0)
        *(u16 *)(b + 0x96) = unit[0x154];
    else
        *(u16 *)(b + 0x96) = 3;
    if (kind[0x17] == 0xFF) {
        BU(b, 0x84) = 0;
        b[0x8C] = (b[0x8C] & 0xFD) | 2;
    } else {
        BF(b, 0x84) = (float)kind[0x17];
        b[0x8C] &= 0xFD;
    }
    bl_copy4(BV(b, 0x00), pos);
    if (unit != 0 && ((signed char)kind[0x41] != 0 || (signed char)kind[0x42] != 0)) {
        float *up = (float *)PS2_PTR(0x00424D00);           /* the world's up direction */

        axis[0] = dir[1] * up[2] - up[1] * dir[2];
        axis[1] = dir[2] * up[0] - up[2] * dir[0];
        axis[2] = dir[0] * up[1] - up[0] * dir[1];
        axis[3] = 0.0f;
        bl_norm3(axis);
        func_0029DF20((float)(signed char)kind[0x42] * BL_PI / 180.0f, m, axis);
        vu0_rotate(m, m, (float)(signed char)kind[0x41] * BL_PI / 180.0f);
        bl_mat_vec(BV(b, 0x10), m, dir);
    } else {
        bl_copy4(BV(b, 0x10), dir);
    }
    bl_copy4(BV(b, 0x20), BV(b, 0x10));
    if (kind[0x40] != 0) {
        func_001AC4E0(-BL_PI, BL_PI, 0.0f, BV(b, 0x50));
    } else {
        for (k = 0; k < 4; k++)
            BU(b, 0x50 + k * 4) = 0;
    }
    for (k = 0; k < 4; k++)
        BU(b, 0x60 + k * 4) = 0;

    flags = BU(kind, 0x30);
    if (flags & 0x8000) {
        t = func_001AC5F0(0.52359879f, 0.0f, BV(b, 0x10), pos, (u8 *)PS2_PTR(BU(b, 0x88)));
        BU(b, 0xA4) = PS2_ADDR(t);
        if (t != 0) {
            for (k = 0; k < 4; k++)
                BV(b, 0x10)[k] = BV(t, 0x90)[k] - BV(b, 0x00)[k];
            bl_norm3(BV(b, 0x10));
            bl_copy4(BV(b, 0x20), BV(b, 0x10));
        }
        BU(b, 0xA4) = 0;            /* (the original clears it again in either case) */
    } else if (flags & 0x10000) {
        t = func_001AC5F0(0.52359879f, 0.0f, BV(b, 0x10), pos, (u8 *)PS2_PTR(BU(b, 0x88)));
        BU(b, 0xA4) = PS2_ADDR(t);
        bl_norm3(BV(b, 0x10));
    } else {
        BU(b, 0xA4) = 0;
    }

    /* (the original also scales +0x10 by the speed into an unused local) */
    bl_scale4(off, BV(b, 0x20), BF(b, 0x7C));
    for (k = 0; k < 4; k++)
        BV(b, 0x30)[k] = off[k] + BV(b, 0x00)[k];
    bl_copy4(BV(b, 0x40), BV(b, 0x30));
    b[0x8C] = (b[0x8C] & 0xFE) | 1;
    BU(b, 0xB0) = 0;
    BU(b, 0xB4) = 0;
    if (BU(kind, 0x30) & 1) {
        float h = func_001F2B70(b + 0x30);

        BF(b, 0x34) = h;
        BF(b, 0x04) = h;
    }

    if (kind[0x45] != 0xFF) {
        u32 e = kind[0x45];

        if (b[0x8C] & 8)
            e = *(u8 *)PS2_PTR(0x00410960 + e);
        func_0024EB90((int)e, (int *)(b + 0x98), (u32 *)(b + 0x9C), (int *)(b + 0xB8),
                      (int *)(b + 0x30), (int *)(b + 0x10), (int)BU(b, 0x88));
    }

    s = *(u16 *)(kind + 0x26);
    if (s != 0xFFFF && s != 0) {
        by = (u8 *)PS2_PTR(BU(b, 0x88));
        if (by != 0 && (by[0x158] == 0x58 || by[0x158] == 0x59 || by[0x158] == 0x5A
                        || by[0x158] == 0x5B))
            s += by[0x158] - 0x58;
        if (*(u32 *)PS2_PTR(0x006C3598 + s * 0x30) != 0) {
            u8 *mdl = func_001BE720();

            BU(b, 0xA0) = PS2_ADDR(mdl);
            if (mdl != 0) {
                func_0014FCA0(mdl, PS2_PTR(0x006C3590 + s * 0x30));
                mdl = (u8 *)PS2_PTR(BU(b, 0xA0));
                mdl[0x168] = (mdl[0x168] & 0xFE) | 1;
            }
        }
    }
    BU(b, 0xA8) = 0;
    BU(b, 0xAC) = 0;
}

/* The spread of projectile `b` (kinds with +0x40): the spread sum +0x60 grows along the spread
 * direction +0x50 by +0x3F per frame; once it points the same way and leaves the circle of radius
 * +0x40 around 0, a new random direction turned back about Y (func_001AC4E0). */
static void bl_spread(float dt, u8 *b, u8 *kind)
{
    float r = (float)kind[0x40], *s = BV(b, 0x50), *p = BV(b, 0x60);
    float *zero = (float *)PS2_PTR(0x700000C0);             /* (scratchpad) zero vector */
    float g = (float)kind[0x3F] * dt, dx, dz;
    int k;

    r = r * r;
    for (k = 0; k < 4; k++)
        p[k] += s[k] * g;
    if (bl_dot3(p, s) > 0.0f) {
        dx = zero[0] - p[0];
        dz = zero[2] - p[2];
        if (r < dx * dx + dz * dz)
            func_001AC4E0(-1.57079637f, 1.57079637f, bl_back_angle(vu0_angle(s[0], s[2])), s);
    }
}

/* 0x001AD0F0, 0xF94 bytes. One frame of projectile `b` (`dt` scaled by the shooter's time rate
 * +0x24C): growth of its speed / size / offset, its move (kind +0x35: 0 straight, 1 stuck to the
 * shooter), turn (+0x3D) and spread, gravity (flag 4), homing (0x10000), walls (0x80000 bounces,
 * else stops; none with 0x20000000) and ground (flag 1 follows it), the effect's direction (effect
 * 0x75), its time running out (then the next kind +0x43 with flag 0x400, else the end). */
void func_001AD0F0(float dt, u8 *b)
{
    u8 *kind, *unit, *t;
    float m[4][4], off[4], d[4], turn, n, k, f, h;
    u32 flags;
    int c;

    if (!(b[0x8C] & 1))
        return;
    kind = (u8 *)PS2_PTR(BU(b, 0x70));
    unit = (u8 *)PS2_PTR(BU(b, 0x88));
    if (unit != 0)
        dt = dt * BF(unit, 0x24C);
    else
        dt = dt * *(float *)PS2_PTR(0x0045CC7C);
    if (BU(b, 0xA8) != 0)
        bl_copy4(BV(b, 0x40), BV(b, 0x30));

    if (!(b[0x8C] & 4)) {
        BF(b, 0x78) = BF(b, 0x78) + (float)kind[0x3A] * dt;
        BF(b, 0x80) = BF(b, 0x80) + (float)kind[0x3B] * dt;
        BF(b, 0x7C) = BF(b, 0x7C) + (float)kind[0x3E];
        if (kind[0x35] == 1 || kind[0x35] == 0) {
            if (kind[0x35] == 1) {
                bl_copy4(BV(b, 0x00), BV(unit, 0x90));
                bl_copy4(BV(b, 0x10), BV(unit, 0x70));
                turn = BL_PI * ((float)(signed char)kind[0x3D] * dt) / 180.0f;
            } else {
                f = BF(b, 0x74) * dt;
                for (c = 0; c < 4; c++)
                    BV(b, 0x00)[c] += BV(b, 0x10)[c] * f;
                turn = BL_PI * (float)(signed char)kind[0x3D] / 180.0f;
            }
            vu0_rotate(m, (float (*)[4])PS2_PTR(0x70000000), turn);
            bl_mat_vec(BV(b, 0x20), m, BV(b, 0x20));
            bl_scale4(off, BV(b, 0x20), BF(b, 0x7C));
            if (kind[0x40] != 0)
                bl_spread(dt, b, kind);
            for (c = 0; c < 4; c++)
                BV(b, 0x30)[c] = off[c] + BV(b, 0x00)[c];
            for (c = 0; c < 4; c++)
                BV(b, 0x30)[c] += BV(b, 0x60)[c];
        }
    }

    flags = BU(kind, 0x30);
    if (flags & 4) {
        BF(b, 0xAC) = BF(b, 0xAC) + dt;
        BF(b, 0x04) = BF(b, 0x04) + BF(b, 0xAC);
    }

    if (BU(kind, 0x30) & 0x10000) {
        if (BU(b, 0xA4) != 0) {
            t = (u8 *)PS2_PTR(BU(b, 0xA4));
            if (BU(t, 0x11C) == 0 || !(t[0x198] & 2)) {
                BU(b, 0xA4) = 0;
            } else {
                n = (float)BU(b, 0xA8);
                if (5.0f < n) {
                    for (c = 0; c < 4; c++)
                        d[c] = BV(t, 0x90)[c] - BV(b, 0x30)[c];
                    d[1] = 0.0f;
                    bl_norm3(d);
                    k = (n - 5.0f) / 60.0f;
                    if (1.0f <= k)
                        k = 1.0f;
                    f = 0.25f * (1.0f - k);
                    if (!(0.0f <= bl_dot3(d, BV(b, 0x10)))
                        || (*(u32 *)((u8 *)PS2_PTR(BU(t, 0x210)) + 0x18) & 0x800)) {
                        BU(b, 0xA4) = 0;
                        bl_scale4(BV(b, 0x50), BV(b, 0x50), f);
                    } else {
                        bl_scale4(BV(b, 0x50), d, f);
                    }
                }
            }
        }
        for (c = 0; c < 4; c++)
            BV(b, 0x10)[c] = BV(b, 0x50)[c] + BV(b, 0x10)[c];
        bl_norm3(BV(b, 0x10));
    }

    flags = BU(kind, 0x30);
    if (!(flags & 0x20000000)) {
        int test = (flags & 0x4000000) ? 0 : 1;
        float rec[16], ground[4];            /* the wall test record (see troop_misc.c 0x001F3FC0) */
        u32 *rw = (u32 *)rec;

        if (BU(kind, 0x30) & 0x80000) {
            for (c = 0; c < 4; c++)
                d[c] = BV(b, 0x30)[c] - BV(b, 0x40)[c];
            if (0.0001f < d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) {
                rw[0] = PS2_ADDR(b + 0x40);
                rw[1] = PS2_ADDR(b + 0x30);
                rw[2] = 0;
                rec[3] = BF(b, 0x78);
                rec[4] = BF(b, 0x80);
                func_001F3320((int)PS2_ADDR(rec), test);
                if (rw[6] & 0x8000) {
                    bl_copy4(BV(b, 0x30), BV(b, 0x40));
                } else if (rw[6] & 0xFF) {
                    /* bounce: the direction mirrored about the wall's normal (+0x30 / +0x38),
                     * slowed to 0.6 */
                    float id[4][4] = { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f },
                                       { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } };
                    float a = vu0_angle(BF(b, 0x10), BF(b, 0x18)) + BL_PI;

                    if (!(a <= BL_PI))
                        a = a - BL_2PI;
                    a = a - vu0_angle(rec[12], rec[14]);
                    if (!(a <= BL_PI))
                        a = a - BL_2PI;
                    else if (a < -BL_PI)
                        a = a + BL_2PI;
                    BF(b, 0x10) = BF(b, 0x10) * -0.6f;
                    BF(b, 0x18) = BF(b, 0x18) * -0.6f;
                    vu0_rotate(id, id, a * -2.0f);
                    bl_mat_vec(BV(b, 0x10), id, BV(b, 0x10));
                }
            }
        } else {
            for (c = 0; c < 4; c++)
                d[c] = BV(b, 0x30)[c] - BV(b, 0x40)[c];
            if (0.0001f < d[0] * d[0] + d[2] * d[2]) {
                float from[4], to[4];

                bl_copy4(from, BV(b, 0x40));
                bl_copy4(to, BV(b, 0x30));
                rw[0] = PS2_ADDR(from);
                rw[1] = PS2_ADDR(to);
                rw[2] = 0;
                rec[3] = BF(b, 0x78);
                rec[4] = 2.0f * BF(b, 0x80);
                func_001F3320((int)PS2_ADDR(rec), test);
                if (((u8 *)rec)[0x18] != 0) {
                    if (BU(kind, 0x30) & 0x100) {
                        bl_copy4(BV(b, 0x30), BV(b, 0x40));
                    } else {
                        bl_copy4(BV(b, 0x30), rec + 8);     /* the point where it stopped */
                        BU(b, 0x84) = 0;
                    }
                }
            }
        }

        /* the ground under the new point at the old height */
        bl_copy4(ground, BV(b, 0x30));
        ground[1] = BF(b, 0x44);
        flags = BU(kind, 0x30);
        if (flags & 1) {
            BF(b, 0x34) = func_001F2B70((u8 *)ground);
        } else if (flags & 0x80000) {
            h = func_001F2B70((u8 *)ground);
            if (h < BF(b, 0x34)) {
                h = h - dt;
                BF(b, 0x34) = h;
                BF(b, 0x04) = h;
                BU(b, 0xAC) = 0;
                bl_scale4(BV(b, 0x10), BV(b, 0x10), 0.6f);
            }
        } else {
            h = func_001F2B70((u8 *)ground);
            if (h < BF(b, 0x34)) {
                BF(b, 0x34) = h;
                BU(b, 0x84) = 0;
            }
        }
    }

    /* effect 0x75 points along the move */
    if (((u8 *)PS2_PTR(BU(b, 0x70)))[0x45] == 0x75) {
        float *v = 0;

        if (BU(b, 0xB8) != 0)
            v = (float *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(BU(b, 0xB8)) + 4));
        else if (BU(b, 0x98) != 0)
            v = (float *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(BU(b, 0x98)) + 0xF8));
        if (v != 0) {
            for (c = 0; c < 4; c++)
                v[c] = BV(b, 0x30)[c] - BV(b, 0x40)[c];
            bl_norm3(v);
        }
    }

    if (!(b[0x8C] & 2)) {
        BF(b, 0x84) = BF(b, 0x84) - dt;
        if (BF(b, 0x84) <= 0.0f) {
            BF(b, 0x84) = 0.0f;
            if (BU(kind, 0x30) & 0x400) {
                u8 *by = (u8 *)PS2_PTR(BU(b, 0x88));
                u16 side = *(u16 *)(b + 0x96);
                u8 *next = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2FC)) + 0x10 + kind[0x43] * 0x48;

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

/* 0x001AE230, 0x19C bytes. Whether projectile `b` (a sphere at its point raised by twice +0x80,
 * radii from +0x80 / +0x78) meets the weapon quad of slot `slot` (corners at +0x20..+0x50 of its
 * record +0x50; func_0016D780 gives the point in `at`); then `dir` is the quad's direction (middle
 * of +0x20/+0x30 minus middle of +0x40/+0x50, unit). */
int func_001AE230(u8 *b, u8 *slot, float *dir, float *at)
{
    u8 *w = (u8 *)PS2_PTR(BU(slot, 0x50));
    float quad[5][4], s[4], m1[4], m2[4];
    int r, c;

    bl_copy4(quad[0], BV(w, 0x40));
    bl_copy4(quad[4], BV(w, 0x40));
    bl_copy4(quad[1], BV(w, 0x50));
    bl_copy4(quad[2], BV(w, 0x30));
    bl_copy4(quad[3], BV(w, 0x20));
    bl_copy4(s, BV(b, 0x30));
    s[1] = 0.0f + s[1] + 2.0f * BF(b, 0x80);
    r = func_0016D780(2.0f * (2.0f * BF(b, 0x80)), 2.0f * BF(b, 0x78), quad[0], s, at);
    if (r != 0) {
        for (c = 0; c < 4; c++) {
            m1[c] = (BV(w, 0x20)[c] - BV(w, 0x30)[c]) * 0.5f + BV(w, 0x30)[c];
            m2[c] = (BV(w, 0x40)[c] - BV(w, 0x50)[c]) * 0.5f + BV(w, 0x50)[c];
        }
        for (c = 0; c < 4; c++)
            dir[c] = m1[c] - m2[c];
        bl_norm3(dir);
    }
    return r;
}

/* 0x001AE3D0, 0x114 bytes. Draws projectile `b`'s model (+0xA0): a VU1 batch setting the shadows'
 * colour (0x00574D90) with alpha from its depth in view (func_001BE7C0, `far`), its matrix (no
 * turn, at its point +0x30) into the model (+0x120), then the model (func_0014F970). */
void func_001AE3D0(float far, u8 *b)
{
    u8 *mdl;
    float v[4], *rgba = (float *)PS2_PTR(0x00574D90);
    u32 *p;
    int k;

    if (BU(b, 0xA0) == 0)
        return;
    mdl = (u8 *)PS2_PTR(BU(b, 0xA0));
    bl_mat_vec(v, (float (*)[4])PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0)), BV(mdl, 0x150));
    rgba[3] = func_001BE7C0(v[2], far);
    p = (u32 *)PS2_PTR(*(u32 *)PS2_PTR(0x70000158));       /* (scratchpad) DMA write cursor */
    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x6C010001;
    for (k = 0; k < 4; k++)
        p[4 + k] = (u32)(int)(rgba[k] * 16.0f);              /* (VU0 vftoi4) */
    *(u32 *)PS2_PTR(0x70000158) += 0x20;
    mdl = (u8 *)PS2_PTR(BU(b, 0xA0));
    BL_MATRIX(mdl + 0x120, PS2_PTR(0x700000C0), b + 0x30);
    func_0014F970((u8 *)PS2_PTR(BU(b, 0xA0)));
}
