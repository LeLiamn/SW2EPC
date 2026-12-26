/*
 * effect_parts.c - effect parts (effect.c, 0x001C3490-0x001C755C): sprite and model part set-up,
 * their per-frame motion (swings, swirls, ground following), the parts' matrices and the effects'
 * distance tests against the players.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Effect runners (0x350 bytes, see effect.c): +0 / +4 the sprite part list (head, tail; parts link
 * through +0x10 / +0x14), +8 / +0xC the model part list (parts link through +0x14 / +0x18), +0x34
 * the flags, +0x60 + buffer * 0x50 the runner's matrix for this frame's buffer.
 */

#define SW2E_FILE_EFFECT_PARTS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define W32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define FP(o, off) ((float *)((u8 *)(o) + (off)))

#define g_70000150 (*(int *)PS2_PTR(0x70000150))    /* (scratchpad) the frame's buffer (0 / 1) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))    /* (scratchpad) the random seed */
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))    /* (scratchpad) the effect layer being drawn */
#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))    /* (scratchpad) time scale on */
#define g_70000D6C (*(float *)PS2_PTR(0x70000D6C))  /* (scratchpad) the effects' time scale */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

#define UNIT ((float *)PS2_PTR(0x70000000))         /* (scratchpad) the unit matrix */
#define ZERO4 ((float *)PS2_PTR(0x700000C0))        /* (scratchpad) the zero vector */
#define UP4 ((float *)PS2_PTR(0x00424D00))          /* a fixed axis (up?) */
#define P1_POS ((float *)PS2_PTR(0x00574E20))       /* player 1's unit position */
#define P2_POS ((float *)PS2_PTR(0x00575450))       /* player 2's unit position */

/* The runner's matrix for this frame's buffer. */
#define RUN_MATRIX(r) ((float *)((u8 *)(r) + 0x60 + g_70000150 * 0x50))

float sqrtf(float x);
float vu0_sin(float a);                  /* VU0 micro subroutine 0x00 */
float vu0_cos(float a);                  /* VU0 micro subroutine 0x10 */
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */
void vu0_rot_x(float m[4][4], float a);                          /* stand-in for VU0 micro 0x60 */
float func_00136AB0(float x);            /* cosf */

/* This file's functions used before their definition. */
void func_001C3800(u8 *p, u8 *d);
static int func_001C4050(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow);
static int func_001C4200(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow);
static void func_001C43A0(u8 *q, u32 flags);
static void func_001C45E0(u8 *q, u32 flags);
void func_001C5640(u8 *q, u32 flags, float *m);
void func_001C5A00(u8 *o, u8 *q, u32 f1, u32 f2, float *m);

/* The matrix of rotation `rot` (VU0 micro subroutine 0x40) into m. */
#ifdef SW2E_PC
#include "sw2e_pc.h"
#define ROT_MATRIX(m, rot) sw2e_vu0_rotation((float *)(m), (const float *)(rot))
#define POS_MATRIX(m, rot, pos) sw2e_vu0_matrix((float *)(m), (const float *)(rot), (const float *)(pos))
#else
#define ROT_MATRIX(m, rot)                                              \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "vcallms 0x40\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot) : "$9", "memory")
/* The matrix of rotation `rot` and position `pos` (VU0 micro subroutine 0x50) into m. */
#define POS_MATRIX(m, rot, pos)                                         \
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

/* Copies four words. */
static void copy4(void *d, const void *s)
{
    int i;

    for (i = 0; i < 4; i++)
        ((u32 *)d)[i] = ((const u32 *)s)[i];
}

/* Copies a 4 x 4 matrix. */
static void copy16(void *d, const void *s)
{
    int i;

    for (i = 0; i < 16; i++)
        ((u32 *)d)[i] = ((const u32 *)s)[i];
}

/* out = v x m (rows m[0..3] weighted by v's four components; out may be v). */
static void mv(float *out, const float *m, const float *v)
{
    float x = v[0], y = v[1], z = v[2], w = v[3];
    int i;

    for (i = 0; i < 4; i++)
        out[i] = m[i] * x + m[4 + i] * y + m[8 + i] * z + m[12 + i] * w;
}

/* out = a x m: each row of a through m (out may be a or m). */
static void mat_mul(float *out, const float *a, const float *m)
{
    float t[16], mm[16];
    int i;

    copy16(mm, m);
    for (i = 0; i < 4; i++)
        mv(t + i * 4, mm, a + i * 4);
    copy16(out, t);
}

/* out = a cross b (w 0). */
static void cross(float *out, const float *a, const float *b)
{
    float x = a[1] * b[2] - b[1] * a[2];
    float y = a[2] * b[0] - b[2] * a[0];
    float z = a[0] * b[1] - b[0] * a[1];

    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = 0.0f;
}

/* v's x, y, z made unit (VU0 sqrt and divide), w 0. */
static void norm3(float *v)
{
    float q = 1.0f / SW2E_NZ(sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]));

    v[0] *= q;
    v[1] *= q;
    v[2] *= q;
    v[3] = 0.0f;
}

/* The square of the distance from a to b on the ground (x, z). */
static float dist2_xz(const float *a, const float *b)
{
    float dx = b[0] - a[0], dz = b[2] - a[2];

    return dx * dx + dz * dz;
}

/* The unit matrix turned about Y by angle a (VU0 micro subroutine 0x70). */
static void unit_rot_y(float *m, float a)
{
    vu0_rotate((float (*)[4])m, (float (*)[4])UNIT, a);
}

/* The unit matrix turned about X by angle a (VU0 micro subroutine 0x60). */
static void unit_rot_x(float *m, float a)
{
    copy16(m, UNIT);
    vu0_rot_x((float (*)[4])m, a);
}

/* The unit matrix turned about Z by angle a (VU0 micro subroutine 0x80; assumed: same
 * convention as 0x60, the microcode is not decompiled). */
static void unit_rot_z(float *m, float a)
{
    float c = vu0_cos(a), s = vu0_sin(a);
    int i;

    copy16(m, UNIT);
    for (i = 0; i < 4; i++) {
        float x = m[i * 4], y = m[i * 4 + 1];

        m[i * 4] = x * c - y * s;
        m[i * 4 + 1] = x * s + y * c;
    }
}

/* The part's texture `*t` checked: textures of kinds 13-16 need their bank loaded (words at
 * 0x0072C860..), else texture 0. */
static void check_texture(u32 *t)
{
    u8 kind = ((u8 *)PS2_PTR(0x00426070))[*t];

    if (kind != 0x11) {
        int ok = 0;

        if (kind > 12 && kind < 0x11)
            ok = *(int *)PS2_PTR(0x0072C82C + kind * 4);
        if (ok == 0)
            *t = 0;
    }
}

/* The value of shared table `off` (+0x14, +0x18, +0x1C of the shared effect) for part k, if
 * any. */
static int shared_value(u8 *shared, int off, u32 k, u32 *out)
{
    if (shared == 0 || W32(shared, off) == 0)
        return 0;
    *out = ((u32 *)PS2_PTR(W32(shared, off)))[k];
    return 1;
}

#define TIME_SCALED (g_70000D68 != 0)
#define TIME_SCALE g_70000D6C

/* 0x001C2540, 0x200 bytes. An effect part's alpha +0x2FC over its life: the full alpha comes
 * from the key table (+8, entry +0xC) or def +0xFC. While the fade-in `*fade` is below 1 it
 * ramps by bit 0x400 / 0x800 / 0x1000 and the fade advances by def +0x18; else from life `t` >=
 * def +0x1C it fades out by bit 0x2000 (linear) / 0x4000 (square) / 0x8000, and `*time` (or a
 * copy of `t`) advances by def +0x20. Both rates follow the scratchpad time scale. */
static void func_001C2540(float t, u8 *part, u8 *def, float *fade, float *time, u32 flags)
{
    float rate_in = *(float *)(def + 0x18);
    float rate_out = *(float *)(def + 0x20);
    float full, f = 0.0f, life, a, b, c;
    float own = t;
    int fading_in = 0;
    u8 *keys;

    keys = *(u32 *)(part + 0x268) != 0 ? (u8 *)PS2_PTR(*(u32 *)(part + 0x268)) : 0;
    if (keys != 0 && *(u32 *)(keys + 8) != 0)
        full = *(float *)PS2_PTR(*(int *)(part + 0x26C) * 0x10 + *(u32 *)(keys + 8) + 0xC);
    else
        full = *(float *)(def + 0xFC);
    if (fade != 0) {
        f = *fade;
        if (f < 1.0f)
            fading_in = 1;
    }
    if (time == 0) {
        time = &own;
        life = t;
    } else {
        life = *time;
    }
    if (TIME_SCALED) {
        rate_in = rate_in * TIME_SCALE;
        rate_out = rate_out * TIME_SCALE;
    }

    if (fading_in == 1) {
        if ((flags & 0x400) != 0) {
            a = full * f;
            *(float *)(part + 0x2FC) = full < a ? full : a;
        } else if ((flags & 0x800) != 0) {
            a = full * f;
            b = full - a + f * a;
            b = b < 0.0f ? 0.0f : b;
            c = full - b + a;
            *(float *)(part + 0x2FC) = full < c ? full : c;
        } else if ((flags & 0x1000) != 0) {
            a = full * f;
            b = full - a + f * a;
            b = b < 0.0f ? 0.0f : b;
            c = a - (full - b);
            *(float *)(part + 0x2FC) = full < c ? full : c;
        }
        *fade = *fade + rate_in;
    } else if (!(t < *(float *)(def + 0x1C))) {
        if ((flags & 0x2000) != 0) {
            a = full - full * life;
            *(float *)(part + 0x2FC) = a < 0.0f ? 0.0f : a;
        } else if ((flags & 0x4000) != 0) {
            a = full - life * (full * life);
            *(float *)(part + 0x2FC) = a < 0.0f ? 0.0f : a;
        } else if ((flags & 0x8000) != 0) {
            a = full * life;
            b = full - a;
            b = b < 0.0f ? 0.0f : b;
            c = full - life * a;
            c = c < 0.0f ? 0.0f : c;
            c = b - (c - b);
            *(float *)(part + 0x2FC) = c < 0.0f ? 0.0f : c;
        }
        *time = *time + rate_out;
    }
}

/* 0x001C3890, 0x10C bytes. Steps effect model `p`: its parts (+0x20) against the definition
 * (+0xC, +0x10) by the step mode +0x298 (func_001C2270, or func_001C2D30 while the scratchpad time
 * scale 0x70000D68 is on), the emission (func_001C2540) and the flags +0x290 (1: func_001C2740,
 * 2: func_001C27C0); the time +0 advances by the definition's rate (scaled); a sound (+0x2C4,
 * 0x30: none) follows the position `list`. */
void func_001C3890(float *p, int *list)
{
    u8 *part = (u8 *)p + 0x20;
    u8 *def = (u8 *)PS2_PTR(*(u32 *)((u8 *)p + 0xC)) + 0x10;
    u32 snd;

    if (*(int *)PS2_PTR(0x70000D68) == 0)
        func_001C2270(part, def, *(u32 *)(part + 0x278), 0);
    else
        func_001C2D30(part, def, *(u32 *)(part + 0x278), 0);
    func_001C2540(p[0], part, def, p + 1, p + 2, *(u32 *)(part + 0x270));
    if ((*(u32 *)(part + 0x270) & 1) != 0)
        func_001C2740(part, def);
    if ((*(u32 *)(part + 0x270) & 2) != 0)
        func_001C27C0(part, def);
    if (*(int *)PS2_PTR(0x70000D68) == 0)
        p[0] = p[0] + *(float *)(def + 0x10);
    else
        p[0] = *(float *)(def + 0x10) * *(float *)PS2_PTR(0x70000D6C) + p[0] + 0.0f;
    snd = *(u32 *)(part + 0x2A4);
    if (snd != 0x30)
        func_002A8090(snd, (const float *)list);
}

/* 0x001C3490, 0x368 bytes. Starts sprite part `k` of runner `r` from description `d` (values
 * from the shared effect's tables when it has them): a new part at the end of the sprite list,
 * its texture (+0x29C), sizes and flags, its motion set up (0x1C3800); with runner flag 0x10 its
 * position and direction are taken into the runner's matrix (kept at +0x340). Layers 13 / 14 get
 * a sound (+0x2C4). */
void func_001C3490(u8 *r, u8 *d, u32 k, u8 *shared)
{
    u8 *p = func_001CB590();

    if (p == 0)
        return;
    W32(p, 0x10) = 0;
    W32(p, 0x14) = 0;
    if (W32(r, 4) == 0) {
        W32(r, 0) = PS2_ADDR(p);
    } else {
        W32(PS2_PTR(W32(r, 4)), 0x14) = PS2_ADDR(p);
        W32(p, 0x10) = W32(r, 4);
    }
    W32(r, 4) = PS2_ADDR(p);
    if (!shared_value(shared, 0x14, k, &W32(p, 0x29C)))
        W32(p, 0x29C) = W32(d, 0x10);
    if (W32(r, 0x34) & 0x80)
        W32(p, 0x29C) = ((u8 *)PS2_PTR(0x00426000))[W32(p, 0x29C)];
    check_texture(&W32(p, 0x29C));
    if (!shared_value(shared, 0x18, k, &W32(p, 0x290)))
        W32(p, 0x290) = W32(d, 0);
    if (!shared_value(shared, 0x1C, k, &W32(p, 0x298)))
        W32(p, 0x298) = W32(d, 4);
    W32(p, 0x294) = 0;
    p[0x2CC] &= ~1;
    W32(p, 0xC) = PS2_ADDR(d);
    W32(p, 0x28C) = k;
    W32(p, 0x288) = shared != 0 ? PS2_ADDR(shared) : 0;
    func_001C3800(p, d);
    func_001C5040(PS2_ADDR(r), PS2_ADDR(p + 0x20));
    if (W32(r, 0x34) & 0x10) {
        mv(FP(p, 0x2D0), RUN_MATRIX(r), FP(p, 0x2D0));
        copy16(p + 0x340, RUN_MATRIX(r));
        copy4(p + 0x370, UNIT + 12);                    /* its turn only */
        mv(FP(p, 0x2E0), FP(p, 0x340), FP(p, 0x2E0));
        p[0x2CC] = (p[0x2CC] & ~2) | 2;
    } else {
        p[0x2CC] &= ~2;
    }
    func_001C5230(p + 0x20);
    if (g_70000D60 == 0xE)
        W32(p, 0x2C4) = func_002A7F20(4, (u8 *)RUN_MATRIX(r));
    else if (g_70000D60 == 0xD)
        W32(p, 0x2C4) = func_002A7F20(0x10, (u8 *)RUN_MATRIX(r));
    else
        W32(p, 0x2C4) = 0x30;
}

/* 0x001C3800, 0x84 bytes. Sets up sprite part `p` (description `d`, its block from +0x10): size
 * and first frame, colours and motion, start values; time 0, its step from the description
 * (+0x24; below 1 the part starts with +0x31C cleared), fade +0x2C0 full. */
void func_001C3800(u8 *p, u8 *d)
{
    u8 *q = p + 0x20, *e = d + 0x10;

    func_001C15E0(q, e, W32(p, 0x290));
    func_001C1810(q, e);
    func_001C1900(q, e, 0, 0, W32(q, 0x278), 0);
    W32(p, 0) = 0;
    W32(p, 8) = 0;
    F32(p, 4) = F32(e, 0x14);
    if (F32(p, 4) < 1.0f)
        F32(q, 0x2FC) = 0.0f;
    F32(q, 0x2A0) = 1.0f;
}

/* 0x001C3AB0, 0x598 bytes. Starts model part `k` of runner `r` from description `d` (emission
 * `x`; values from the shared effect's tables, a PS2 address, when it has them): a new part at
 * the end of the model list, its texture, a random swing speed (+0x24, runner flags 0x800000 /
 * 0x400000), its motion and step (+0xC, random around +0x14 with flag 0x80 of +0x2A0); with
 * runner flag 0x10 its position follows the runner's matrix (flag 0x2000: only its x / z, on the
 * ground) and its direction the runner's turn. */
void func_001C3AB0(u8 *r, u8 *d, int x, int k, u32 shared_a)
{
    u8 *shared = shared_a != 0 ? (u8 *)PS2_PTR(shared_a) : 0;
    u32 rflags = W32(r, 0x34), a = W32(d, 4), flags, m;
    u8 *p, *q;

    if (!shared_value(shared, 0x1C, k, &flags))
        flags = W32(d, 8);
    p = func_001CB660();
    if (p == 0)
        return;
    W32(p, 0x14) = 0;
    W32(p, 0x18) = 0;
    if (W32(r, 0xC) == 0) {
        W32(r, 8) = PS2_ADDR(p);
    } else {
        W32(PS2_PTR(W32(r, 0xC)), 0x18) = PS2_ADDR(p);
        W32(p, 0x14) = W32(r, 0xC);
    }
    W32(r, 0xC) = PS2_ADDR(p);
    q = p + 0x30;
    if (!shared_value(shared, 0x14, k, &W32(p, 0x2AC)))
        W32(p, 0x2AC) = W32(d, 0x50);
    if (rflags & 0x80)
        W32(p, 0x2AC) = ((u8 *)PS2_PTR(0x00426000))[W32(p, 0x2AC)];
    check_texture(&W32(p, 0x2AC));
    if (W32(r, 0x34) & 0x800000)
        F32(p, 0x24) = 3.2f - 9.765774e-05f * (float)(RANDOM() % 0xFFFF);
    else if (W32(r, 0x34) & 0x400000)
        F32(p, 0x24) = 2.35f - 7.17174e-05f * (float)(RANDOM() % 0xFFFF);
    if (!shared_value(shared, 0x18, k, &W32(p, 0x2A0)))
        W32(p, 0x2A0) = W32(d, 0);
    W32(p, 0x2A8) = flags;
    W32(p, 0x2A4) = a;
    p[0x2DC] &= ~1;
    F32(p, 0x2D0) = 1.0f;
    W32(p, 0x10) = PS2_ADDR(d);
    W32(p, 0x29C) = k;
    W32(p, 0x298) = shared_a;
    func_001C15E0(q, d + 0x50, W32(p, 0x2A0));
    func_001C1810(q, d + 0x50);
    func_001C1900(q, d + 0x50, d, a, flags, x);
    m = W32(p, 0x2A0);      /* (the original tests v0, untouched by the three calls: this value) */
    W32(p, 0) = 0;
    F32(p, 4) = F32(d, 0x64);
    W32(p, 8) = 0;
    if (m & 0x80) {
        F32(p, 0xC) = (F32(d, 0x14) + 0.5f * F32(d, 0x18))
                      - F32(d, 0x18) / 65535.0f * (float)(RANDOM() % 0xFFFF);
    } else {
        F32(p, 0xC) = F32(d, 0x14);
        if (F32(p, 4) < 1.0f && (m & 0x1C00) != 0)
            F32(q, 0x2FC) = 0.0f;
    }
    if (flags & 0x1000)
        func_001C2130(q, d + 0x190, a);
    if (rflags & 0x10) {
        if (rflags & 0x2000) {
            F32(q, 0x2B0) += RUN_MATRIX(r)[12];
            F32(q, 0x2B8) += RUN_MATRIX(r)[14];
            F32(q, 0x2B4) += func_001F2B70(q + 0x2B0);
        } else {
            mv(FP(q, 0x2B0), RUN_MATRIX(r), FP(q, 0x2B0));
        }
        copy16(q + 0x320, RUN_MATRIX(r));
        copy4(q + 0x350, UNIT + 12);                    /* its turn only */
        mv(FP(q, 0x2C0), FP(q, 0x320), FP(q, 0x2C0));
        q[0x2AC] = (q[0x2AC] & ~2) | 2;
    } else {
        q[0x2AC] &= ~2;
    }
    func_001C5040(PS2_ADDR(r), PS2_ADDR(q));
    func_001C5230(q);
    W32(q, 0x2A4) = 0x30;
}

/* The swing offset of 0x1C4050 / 0x1C4200: (cos a * k, v.y * (-|cos a| - drop)) through the
 * matrix at 0x00408530, plus v's x / z. */
static void swing(float *vec, float c, float k, const float *v, float drop)
{
    copy4(vec, ZERO4);
    vec[0] = c * k;
    vec[1] = v[1] * ((c < 0.0f ? -c : c) * -1.0f + drop);
    mv(vec, (float *)PS2_PTR(0x00408530), vec);
    vec[0] += v[0];
    vec[2] += v[2];
}

/* Angle a brought into (-pi, pi]. */
static float wrap_pi(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a <= -3.1415927f)
        a += 6.2831855f;
    return a;
}

/* 0x001C4050, 0x1AC bytes. Moves model part `q` (description block `d`) with a swing: phase a,
 * width k, base v (time-scaled), then its plain motion (flags without 0x100B; `slow` picks the
 * time-scaled step 0x1C2D30). Returns 0. */
static int func_001C4050(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow)
{
    float vec[4];
    int i;

    swing(vec, func_00136AB0(wrap_pi(a)), k, v, -0.8f);
    for (i = 0; i < 4; i++)
        vec[i] *= g_70000D6C;
    if (slow != 0)
        func_001C2D30(q, d, flags & ~0x100Bu, vec);
    else
        func_001C2270(q, d, flags & ~0x100Bu, vec);
    return 0;
}

/* 0x001C4200, 0x19C bytes. The same with a faster phase (2.25 a), a deeper drop and no time
 * scale. Returns 1. */
static int func_001C4200(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow)
{
    float vec[4];

    swing(vec, func_00136AB0(wrap_pi(a * 2.25f)), k, v, -1.8f);
    if (slow != 0)
        func_001C2D30(q, d, flags & ~0x100Bu, vec);
    else
        func_001C2270(q, d, flags & ~0x100Bu, vec);
    return 1;
}

/* 0x001C43A0, 0x23C bytes. Keeps model part `q` around the player (flag 0x80: player 2): beyond
 * 1600 it fades out (+0x2A0, flag 0x800000), then moves to 1500 from the player in the same
 * direction (same height above the ground) and fades back in (flag 0x1000000). */
static void func_001C43A0(u8 *q, u32 flags)
{
    float *pos = FP(q, 0x2B0), *pl;

    if (W32(q, 0x274) & 0x800000) {
        F32(q, 0x2A0) -= 0.04176667f;
        if (F32(q, 0x2A0) <= 0.0f) {
            float h, dir[4];

            F32(q, 0x2A0) = 0.0f;
            W32(q, 0x274) &= ~0x800000u;
            W32(q, 0x274) |= 0x1000000;
            pl = (flags & 0x80) ? P2_POS : P1_POS;
            h = pos[1] - func_001F2B70((u8 *)pos);
            dir[0] = pl[0] - pos[0];
            dir[1] = 0.0f;
            dir[2] = pl[2] - pos[2];
            dir[3] = pl[3] - pos[3];
            norm3(dir);
            pos[0] = pl[0] + dir[0] * 1500.0f;
            pos[1] = pl[1] + dir[1] * 1500.0f;
            pos[2] = pl[2] + dir[2] * 1500.0f;
            pos[3] = pl[3] + dir[3] * 1500.0f;
            pos[1] = h + func_001F2B70((u8 *)pos);
        }
    } else if (W32(q, 0x274) & 0x1000000) {
        F32(q, 0x2A0) += 0.04176667f;
        if (!(F32(q, 0x2A0) < 1.0f)) {
            F32(q, 0x2A0) = 1.0f;
            W32(q, 0x274) &= ~0x1000000u;
        }
    } else {
        pl = (flags & 0x80) ? P2_POS : P1_POS;
        if (!(dist2_xz(pos, pl) < 2560000.0f))
            W32(q, 0x274) |= 0x800000;
    }
}

/* 0x001C45E0, 0x110 bytes. Model part `q` beyond 1100 from the player (flag 0x80: player 2) is
 * moved to 1000 from the player in the same direction, keeping its height. */
static void func_001C45E0(u8 *q, u32 flags)
{
    float *pos = FP(q, 0x2B0), *pl = (flags & 0x80) ? P2_POS : P1_POS;

    if (!(dist2_xz(pos, pl) < 1210000.0f)) {
        float y = pos[1], dir[4];
        int i;

        for (i = 0; i < 4; i++)
            dir[i] = pl[i] - pos[i];
        dir[1] = 0.0f;
        norm3(dir);
        for (i = 0; i < 4; i++)
            pos[i] = pl[i] + dir[i] * 1000.0f;
        pos[1] = y;
    }
}

typedef struct { u8 pad0[0x34]; u32 flags; } FxRunner;
typedef struct {                         /* a model part being played */
    float time;                          /* 0x00 */
    float a, b;                          /* 0x04 */
    float step;                          /* 0x0C */
    ps2ptr def;                          /* 0x10 its description */
    u8 pad14[0x10];
    float end;                           /* 0x24 */
    u8 pad28[8];
    u8 body[0x270];                      /* 0x30 */
    u32 look;                            /* 0x2A0 */
    u32 trail;                           /* 0x2A4 */
    u32 flags;                           /* 0x2A8 */
    u8 pad2AC[0x44];
    float swing[1];                      /* 0x2F0 */
} FxPart;

/* 0x001C46F0, 0x310 bytes, matching. Steps model part `p` of runner `r`: its motion (runner flags
 * 0x800000 / 0x400000: the swings, else the plain motion; the time-scaled variants when the
 * scale is on), its trail (flag 0x1000), keeping near the player (runner flag 0x10000000), its
 * colour / size steps, then its time. */
void func_001C46F0(u8 *r, float *part)
{
    FxRunner *rr = (FxRunner *)r;
    FxPart *p = (FxPart *)part;
    u8 *q = p->body;
    u8 *def = (u8 *)PS2_PTR(p->def);
    u8 *d = def + 0x50, *t = def + 0x190;
    u32 look = p->look, trail = p->trail, flags = p->flags;
    int moved;

#ifdef SW2E_PC
    moved = 1;               /* (the original leaves it unset when a swing flag is missing) */
#endif
    if (g_70000D68 != 0) {
        if (rr->flags & 0xC00000) {
            if (rr->flags & 0x800000)
                moved = func_001C4050(p->time, p->end, q, d, FP(q, 0x2C0), flags, 1);
            else if (rr->flags & 0x400000)
                moved = func_001C4200(p->time, p->end, q, d, FP(q, 0x2C0), flags, 1);
        } else {
            if (flags != 0)
                func_001C2D30(q, d, flags, 0);
            moved = 1;
        }
        if ((flags & 0x1000) && moved != 0)
            func_001C3250(q, t, trail);
    } else {
        if (rr->flags & 0xC00000) {
            if (rr->flags & 0x800000)
                moved = func_001C4050(p->time, p->end, q, d, FP(q, 0x2C0), flags, 0);
            else if (rr->flags & 0x400000)
                moved = func_001C4200(p->time, p->end, q, d, FP(q, 0x2C0), flags, 0);
        } else {
            if (flags != 0)
                func_001C2270(q, d, flags, 0);
            moved = 1;
        }
        if ((flags & 0x1000) && moved != 0)
            func_001C28E0(q, t, trail);
    }
    if (rr->flags & 0x10000000) {
        if (rr->flags & 0x2000)
            func_001C43A0(q, rr->flags);
        else
            func_001C45E0(q, rr->flags);
    }
    if (look & 0x80)
        func_001C2540(p->time, q, d, 0, 0, look);
    else
        func_001C2540(p->time, q, d, &p->a, &p->b, look);
    if (look & 1)
        func_001C2740(q, d);
    if (look & 2)
        func_001C27C0(q, d);
    if (g_70000D68 != 0)
        p->time = 0.0f + p->time + p->step * g_70000D6C;
    else
        p->time += p->step;
}

/* 0x001C5640, 0x3BC bytes. The facing matrix m of part `q` (+0x2B0 its position, +0x310 the
 * point it moves from): flag 0x40000 (along the motion, turned about the fixed axis at
 * 0x00424D00), 0x80000 (the same, other order) or 0x200000 (along the motion, turned about z);
 * unit rows, translation row of the unit matrix. Other flags leave m as it is. */
void func_001C5640(u8 *q, u32 flags, float *m)
{
    float *m0 = m, *m1 = m + 4, *m2 = m + 8;
    int i;

    if (flags & 0x40000) {
        copy4(m1, UP4);
        for (i = 0; i < 4; i++)
            m0[i] = F32(q, 0x2B0 + i * 4) - F32(q, 0x310 + i * 4);
        cross(m2, m0, m1);
        cross(m1, m0, m2);
    } else if (flags & 0x80000) {
        copy4(m1, UP4);
        for (i = 0; i < 4; i++)
            m2[i] = F32(q, 0x2B0 + i * 4) - F32(q, 0x310 + i * 4);
        cross(m0, m2, m1);
        cross(m1, m0, m2);
        cross(m2, m1, m0);
    } else if (flags & 0x200000) {
        copy4(m1, ZERO4);
        m1[2] = 1.0f;
        for (i = 0; i < 4; i++)
            m0[i] = F32(q, 0x2B0 + i * 4) - F32(q, 0x310 + i * 4);
        cross(m2, m0, m1);
        cross(m1, m2, m0);
    } else {
        return;
    }
    norm3(m0);
    norm3(m1);
    norm3(m2);
    copy4(m + 12, UNIT + 12);
}

/* 0x001C5A00, 0x268 bytes. The turn of object `o` (matrix at +0x10) for part `q`: about z by
 * +0x2D8 (flags f1 0xC, or layers 6 / 14), the rotation +0x2D0 (then through the facing matrix m
 * with f2 0x2C0000), or with f2 0x400000 only its second row, from the turns about y (+0x29C)
 * and x (+0x2D0). */
void func_001C5A00(u8 *o, u8 *q, u32 f1, u32 f2, float *m)
{
    float *out = FP(o, 0x10);

    if (f1 & 0xC) {
        unit_rot_z(out, F32(q, 0x2D8));
    } else if (f2 & 0x2C0000) {
        ROT_MATRIX(out, q + 0x2D0);
        mat_mul(out, out, m);
    } else if (g_70000D60 == 6 || g_70000D60 == 0xE) {
        unit_rot_z(out, F32(q, 0x2D8));
    } else if (f2 & 0x400000) {
        float ry[16], rx[16];

        unit_rot_y(ry, F32(q, 0x29C));
        unit_rot_x(rx, F32(q, 0x2D0));
        mat_mul(ry, rx, ry);
        mv(FP(o, 0x20), ry, UNIT + 4);
    } else {
        ROT_MATRIX(out, q + 0x2D0);
    }
}

/* 0x001C5E20, 0x124 bytes. Builds drawing block `o` of part `q`: with flag 2 the four corners'
 * half sizes (+0x90.. every 0x30), the corners (flag 1), the facing and turn, its position
 * (+0x40; on the ground for layers 6 / 14), colour and corner scales. */
void func_001C5E20(u8 *o, u8 *q)
{
    u32 f1 = W32(q, 0x270), f2 = W32(q, 0x274), f3 = W32(q, 0x278);
    u8 *v = o + 0x60;
    float m[16], half_h = 0.0f;     /* (unset in the original without flag 2; unused then) */
    u32 k;

    if (f1 & 2) {
        F32(v, 0x30) = F32(q, 0x290) / 2.0f;
        half_h = F32(q, 0x294) / 2.0f;
        F32(v, 0x34) = half_h;
        W32(v, 0x38) = 0;
        for (k = 1; k < 4; k++)
            copy4(v + 0x30 + k * 0x30, v + 0x30);
    }
    if (f1 & 1)
        func_001C53F0(q, v, (int)f1);
    func_001C5640(q, f2, m);
    func_001C5A00(o, q, f1, f2, m);
    copy4(o + 0x40, q + 0x2B0);
    if (g_70000D60 == 6 || g_70000D60 == 0xE)
        W32(o, 0x48) = 0;
    func_001C5C70(F32(q, 0x2A0), v, q, (int)f3);
    func_001C5D40(half_h, v, (int)f1);
}

/* 0x001C6010, 0x218 bytes. The matrix of model object `o` for this frame's buffer (+0x60 +
 * buffer * 0x50) from its position (+0xF0; flag 0x2000: on the ground): with a rotation (+0xF4)
 * the node matrix, with a direction (+0xF8) a matrix facing it, else the unit matrix moved there.
 * Flags 0xC: only the position. */
void func_001C6010(u8 *o)
{
    u32 flags = W32(o, 0x34);
    float *m = FP(o, 0x60 + g_70000150 * 0x50);
    float *pos, local[4];

    if (flags & 0x2000) {
        copy4(local, PS2_PTR(W32(o, 0xF0)));
        local[1] = func_001F2B70((u8 *)local);
        pos = local;
    } else {
        pos = (float *)PS2_PTR(W32(o, 0xF0));
    }
    if (flags & 0xC) {
        copy4(m + 12, pos);
    } else if (W32(o, 0xF8) != 0) {
        copy4(m + 12, pos);
        copy4(m + 8, PS2_PTR(W32(o, 0xF8)));
        norm3(m + 8);
        cross(m, m + 8, (float *)PS2_PTR(0x004084F0));
        norm3(m);
        cross(m + 4, m, m + 8);
        norm3(m + 4);
    } else if (W32(o, 0xF4) != 0) {
        POS_MATRIX(m, PS2_PTR(W32(o, 0xF4)), pos);
    } else {
        copy4(m, UNIT);
        copy4(m + 4, UNIT + 4);
        copy4(m + 8, UNIT + 8);
        m[12] = UNIT[12] + pos[0];
        m[13] = UNIT[13] + pos[1];
        m[14] = UNIT[14] + pos[2];
        m[15] = UNIT[15];
    }
}

/* 0x001C6230, 0x2B0 bytes. Turns matrix m of an attached effect (flags 0x10000: a quarter turn
 * about z, 0x8000: a half turn about y; the translation then taken from `src` +0x30) and moves it
 * along its x axis (0x200000: 200, 0x100000: 100). */
void func_001C6230(u32 flags, float *m, u8 *src)
{
    float t[16];

    if (flags & 0x10000) {
        unit_rot_z(t, 1.5707964f);
        copy4(m + 12, UNIT + 12);
        mat_mul(m, t, m);
        copy4(m + 12, src + 0x30);
    } else if (flags & 0x8000) {
        unit_rot_y(t, 3.1415927f);
        copy4(m + 12, UNIT + 12);
        mat_mul(m, t, m);
        copy4(m + 12, src + 0x30);
    }
    if (flags & 0x200000) {
        copy16(t, UNIT);
        t[12] = 200.0f;
        t[13] = 0.0f;
        t[14] = 0.0f;
        t[15] = 1.0f;
        mat_mul(m, t, m);
    } else if (flags & 0x100000) {
        copy16(t, UNIT);
        t[12] = 100.0f;
        t[13] = 0.0f;
        t[14] = 0.0f;
        t[15] = 1.0f;
        mat_mul(m, t, m);
    }
}

/* 0x001C64E0, 0x1D4 bytes. Moves matrix m of a weapon effect by the offset of weapon kind `kind`
 * (group from the bytes at 0x00408570; 0x2E: group 4, others 2) and slot `sel` (11, 13, 12:
 * offsets 0, 1, 2 of the group's three at 0x00408590), taken along m's facing on the ground; its
 * turn rows become the unit rows. */
void func_001C64E0(float *m, u32 kind, u32 sel)
{
    u32 g, i = 0;     /* (the original reads an unset register for other slots) */
    float b[20];      /* offset, then the basis: side, up, forward, unit translation row */

    kind &= 0xFF;
    if (kind < 0x1A)
        g = ((u8 *)PS2_PTR(0x00408570))[kind];
    else if (kind == 0x2E)
        g = 4;
    else
        g = 2;
    sel &= 0xFF;
    if (sel == 0xB)
        i = 0;
    else if (sel == 0xD)
        i = 1;
    else if (sel == 0xC)
        i = 2;
    copy4(b + 8, UP4);
    copy4(b + 12, m + 8);
    b[13] = 0.0f;
    norm3(b + 12);
    cross(b + 4, b + 12, b + 8);
    norm3(b + 4);
    copy4(b + 16, UNIT + 12);
    mv(b, b + 4, (float *)PS2_PTR(0x00408590 + g * 0x30 + (i & 0xFF) * 0x10));
    m[12] += b[0];
    m[13] += b[1];
    m[14] += b[2];
    m[15] += b[3];
    copy4(m, UNIT);
    copy4(m + 4, UNIT + 4);
    copy4(m + 8, UNIT + 8);
}

/* 0x001C73A0, 0x1BC bytes. Whether point `pos` is near a player on the ground: closer than
 * near2 (squared), or closer than far2 with a random roll of 0-99 at least `chance`; player 2
 * counts when present (flag bit 1 of 0x005755A8). */
int func_001C73A0(float near2, float far2, float *pos, u32 chance)
{
    int hit = 0;
    float d = dist2_xz(pos, P1_POS);

    if (d < near2)
        hit = 1;
    else if (d < far2 && !(RANDOM() % 100 < chance))
        hit = 1;
    if ((*(u8 *)PS2_PTR(0x005755A8) & 2) && hit == 0) {
        d = dist2_xz(pos, P2_POS);
        if (d < near2)
            hit = 1;
        else if (d < far2 && !(RANDOM() % 100 < chance))
            hit = 1;
    }
    return hit;
}
