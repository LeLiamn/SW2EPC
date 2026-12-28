/*
 * rigid_body.c - rigid body physics of scripted map objects (falling and tumbling pieces):
 * quaternion and matrix helpers, inertia tensors, impulses at a contact point, ground
 * contacts, box / ellipsoid shape classes, scripted part moves and spawned projectiles.
 *
 * Object layout (hypotheses): +0x00 rotation matrix (4 rows), +0x40 its transpose,
 * +0x80 the class's scale vector (cached, 0x002BA740), +0x90 world inertia (cached, flag 4),
 * +0xD0 inverse world inertia (cached, flag 8), +0x110 state (pos +0x00, quaternion +0x10,
 * velocity +0x20, angular velocity +0x30), +0x114 box (min, max), +0x118 material (density
 * +0, friction +4, friction impulse +8, restitution +0xC), +0x11C class, +0x124 sound scale,
 * +0x128 cached mass, +0x12C cache flags.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_RIGID_BODY_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"
float func_002B9DC0(float a, float b);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Not decompiled yet (arguments from the registers they read). */
int func_001904E0(int (*fn)(u16 *cell, void *a), void *a);

/* VU0 micro subroutines (stand-ins in the port). */
void vu0_sincos(float a, float *s, float *c);           /* 0x20 */

float func_002BA5E0(u8 *o, float *r, float *n);
u8 *func_002BA790(u8 *o);
u8 *func_002BA8B0(u8 *o);
void func_002BA9E0(float dt, u8 *o, float *r, float *n);
void func_002BB270(u8 *o, float *r, float *j);
void func_002BBDB0(u8 *obj, float *m, float f);
u32 *func_002BD770(float t, u8 *rec, float *pos, float *dir);

#define SPAD_IDENTITY 0x70000000         /* identity matrix; row 3 = (0, 0, 0, 1) */
#define SPAD_UNIT_Q 0x70000030           /* (0, 0, 0, 1) */
#define SPAD_ZERO 0x700000C0             /* (0, 0, 0, 0) */
#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define V_ZERO ((float *)PS2_PTR(SPAD_ZERO))

/* sn = sin(x), cs = cos(x), straight into two variables (f_sincos goes through pointers, which changes
 * the registers). */
#ifndef SW2E_PC
#define F_SINCOS(x, sn, cs)             \
    do {                                \
        float x_ = x;                   \
                                        \
        asm {                           \
            .set noreorder;             \
            mfc1 $9, x_;                \
            qmtc2 $9, vf1;              \
            vcallms 0x20;               \
            qmfc2.i $9, vf1;            \
            mtc1 $9, sn;                \
            qmfc2 $9, vf2;              \
            mtc1 $9, cs;                \
            .set reorder                \
        }                               \
    } while (0)
#else
#define F_SINCOS(x, sn, cs) vu0_sincos(x, &(sn), &(cs))
#endif

/* |x| */
#ifndef SW2E_PC
static inline float f_abs(float x)
{
    asm volatile { abs.s x, x }
    return x;
}
#else
float fabsf(float x);
#define f_abs(x) fabsf(x)
#endif

#define STATE(o) ((float *)PS2_PTR(*(u32 *)((o) + 0x110)))
#define BOX(o) ((float *)PS2_PTR(*(u32 *)((o) + 0x114)))
#define MATERIAL(o) ((float *)PS2_PTR(*(u32 *)((o) + 0x118)))

#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, SEED >> 16 & 0xFFFF)

/* 0x002BA140, 0x1B8 bytes. Rotation matrix `a` of quaternion `q` (x, y, z, w) and its
 * transpose `b`. */
void func_002BA140(float *a, float *b, float *q)
{
    float (*ma)[4] = (float (*)[4])a, (*mb)[4] = (float (*)[4])b;
    float sq[4], wq[4], cr[4];
    float x2, w2 = 2.0f * q[3], y2, z2;
    u32 i;

    sq[0] = 2.0f * q[0] * q[0];
    cr[0] = 2.0f * q[0] * q[1];
    wq[0] = w2 * q[0];
    z2 = 2.0f * q[2];
    cr[2] = z2 * q[0];
    sq[2] = z2 * q[2];
    y2 = 2.0f * q[1];
    sq[1] = y2 * q[1];
    wq[1] = w2 * q[1];
    cr[1] = y2 * q[2];
    wq[2] = w2 * q[2];
    m4_unit(a);
    m4_unit(b);
    for (i = 0; i < 3; i++) {
        u32 j = (i + 1) % 3, k = (i + 2) % 3;

        ma[i][i] -= sq[j] + sq[k];
        ma[j][i] = cr[i] - wq[k];
        ma[k][i] = cr[k] + wq[j];
        mb[i][i] -= sq[j] + sq[k];
        mb[j][i] = cr[i] + wq[k];
        mb[k][i] = cr[k] - wq[j];
    }
}

/* 0x002BA300, 0xD4 bytes, matching. Quaternion `out` of rotation vector `v` (axis times angle); the unit
 * quaternion for a null vector. */
void func_002BA300(float *out, float *v)
{
    float l = v_dist(v, V_ZERO), s, c;

    if (l == 0.0f) {
        v4_copy(out, (float *)PS2_PTR(SPAD_UNIT_Q));
    } else {
        F_SINCOS(0.5f * l, s, c);
        v3_scale(out, v, s / l);
        out[3] = c;
    }
}

/* 0x002BA3E0, 0x1C0 bytes, matching. Quaternion `out` of rotation matrix `m`. The last case (z largest)
 * uses 1 - m00 + m11 - m22 like the y case (kept as in the original). */
void func_002BA3E0(float *out, float *m)
{
    float q[4], t;

    t = m[10] + (1.0f + m[0] + m[5]);
    if (t > 0.0f) {
        q[0] = m[6] - m[9];
        q[1] = m[8] - m[2];
        q[2] = m[1] - m[4];
        q[3] = t;
    } else if (m[0] > m[5] && m[0] > m[10]) {
        t = 1.0f + m[0] - m[5] - m[10];
        q[0] = t;
        q[1] = m[4] + m[1];
        q[2] = m[8] + m[2];
        q[3] = m[9] - m[6];
    } else if (m[5] > m[10]) {
        t = 1.0f - m[0] + m[5] - m[10];
        q[0] = m[4] + m[1];
        q[1] = t;
        q[2] = m[9] + m[6];
        q[3] = m[8] - m[2];
    } else {
        t = 1.0f - m[0] + m[5] - m[10];
        q[0] = m[8] + m[2];
        q[1] = m[9] + m[6];
        q[2] = t;
        q[3] = m[4] - m[1];
    }
    t = 0.5f / v_sqrt(t);
    v4_scale(q, q, t);
    v4_copy(out, q);
}

/* 0x002BA5A0, 0x40 bytes, matching. Velocity `out` of the body point at offset `r` from the centre:
 * velocity + angular velocity x r. */
void func_002BA5A0(float *st, float *r, float *out)
{
    float t[4];

    v4_cross(t, st + 12, r);
    v4_add(out, st + 8, t);
}

/* 0x002BA5E0, 0xFC bytes, matching. The effective mass along direction `n` at offset `r`:
 * 1 / (1 / mass + n . ((Iinv (r x n)) x r)). */
float func_002BA5E0(u8 *o, float *r, float *n)
{
    float inv_mass = 1.0f / func_002BA6E0(o);
    float *ii = (float *)func_002BA8B0(o);
    float t[4];

    v4_cross(t, r, n);
    m4_apply(t, ii, t);
    v4_cross(t, t, r);
    return 1.0f / (inv_mass + v_dot(n, t));
}

/* m4_mul that keeps its last operand in a register of its own */
#ifndef SW2E_PC
static inline void m4_mul_first(void *out, const void *a, const void *b)
{
    const void *q = b;

    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(q)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi q, q, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_first(out, a, b) m4_mul(out, a, b)
#endif

/* 0x002BA790, 0x114 bytes, matching. The object's world inertia tensor (cached at +0x90, flag 4). */
u8 *func_002BA790(u8 *o)
{
    if ((*(u32 *)(o + 0x12C) & 4) == 0) {
        float *s = (float *)func_002BA740(o);
        float d[4][4];

        m4_unit(d);
        d[0][0] = s[0];
        d[1][1] = s[1];
        d[2][2] = s[2];
        {
            u8 *w = o + 0x90, *r = o + 0x40;

            m4_mul_first(w, d, r);
        }
        m4_mul_first(o + 0x90, o, o + 0x90);
        *(u32 *)(o + 0x12C) |= 4;
    }
    return o + 0x90;
}

/* 0x002BA8B0, 0x128 bytes, matching. The object's inverse world inertia tensor (cached at +0xD0,
 * flag 8). */
u8 *func_002BA8B0(u8 *o)
{
    if ((*(u32 *)(o + 0x12C) & 8) == 0) {
        float *s = (float *)func_002BA740(o);
        float d[4][4];

        m4_unit(d);
        d[0][0] = 1.0f / s[0];
        d[1][1] = 1.0f / s[1];
        d[2][2] = 1.0f / s[2];
        m4_mul(o + 0xD0, d, o + 0x40);
        m4_mul_first(o + 0xD0, o, o + 0xD0);
        *(u32 *)(o + 0x12C) |= 8;
    }
    return o + 0xD0;
}

/* One plus the restitution of `o`'s material. */
static inline float bounce(u8 *o)
{
    return 1.0f + MATERIAL(o)[3];
}

/* 0x002BA9E0, 0x460 bytes, matching. Collision response at contact offset `r` with ground normal `n`
 * over step `dt`: bounce impulse (restitution), friction impulse along the sliding direction,
 * spin damping about `r`, then the impulse applied (0x002BB270). */
void func_002BA9E0(float dt, u8 *o, float *r, float *n)
{
    float v[4], vn_n[4], vt[4], j[4], tj[4], t[4], jt[4], dw[4], ia[4], a[4];
    float vn, slide, jn, inv_dt, k, w, e, zero;

    inv_dt = 1.0f / dt;
    func_002BA6E0(o);
    func_002BA5A0(STATE(o), r, v);
    zero = 0.0f;
    vn = v_dot(v, n);
    v4_scale(vn_n, n, vn);
    v4_sub(vt, v, vn_n);
    if (vn < zero) {
        k = func_002BA5E0(o, r, n);
        e = -bounce(o);
        v4_scale(j, vn_n, inv_dt * (e * k));
    } else {
        v4_copy(j, V_ZERO);
    }
    slide = v_dist(vt, V_ZERO);
    zero = 0.0f;
    jn = v_dot(j, n);
    if (jn > zero) {
        float *inertia = (float *)func_002BA790(o);

        v4_normal(t, vt);
        v4_scale(t, t, -1.0f);
        k = func_002BA5E0(o, r, t);
        if (slide * k > dt * (MATERIAL(o)[1] * jn))
            v4_scale(jt, t, MATERIAL(o)[2] * jn);
        else
            v4_scale(jt, vt, -inv_dt * k);
        v4_add(j, j, jt);

        /* spin about the contact direction, damped by friction */
        v4_normal(a, r);
        zero = 0.0f;
        w = v_dot(STATE(o) + 12, a);
        if (w < zero) {
            v4_scale(a, a, -1.0f);
            w = -w;
        }
        m4_apply(ia, inertia, a);
        k = v_dot(ia, a);
        if (w > k * (dt * (MATERIAL(o)[1] * jn)))
            v4_scale(dw, a, k * (dt * (-MATERIAL(o)[2] * jn)));
        else
            v4_scale(dw, a, -w);
        v4_add(STATE(o) + 12, STATE(o) + 12, dw);
    }
    v4_scale(tj, j, dt);
    func_002BB270(o, r, tj);
}

/* 0x002BAE40, 0x128 bytes, matching. Integrates the object's state over `dt`: position by velocity,
 * orientation by angular velocity (renormalised), then its rotation matrices. */
void func_002BAE40(float dt, u8 *o)
{
    float dv[4], rv[4], dq[4], s[16], q2[4];
    float *q;

    func_00118AC0((u32 *)s, (u8 *)STATE(o), 0x40);
    v4_scale(dv, s + 8, dt);
    v4_add(STATE(o), s, dv);
    v4_scale(rv, s + 12, dt);
    func_002BA300(dq, rv);
    func_002B9F40(STATE(o) + 4, dq, s + 4);
    q = STATE(o) + 4;
    v4_mul(q2, q, q);
    v4_div(q, q, v_sqrt(q2[3] + (q2[2] + (q2[0] + q2[1]))));
    func_002BA140((float *)o, (float *)(o + 0x40), STATE(o) + 4);
}

/* 0x002BAF90, 0x224 bytes, matching. Ground contact of the object over step `dt`: probes the ground,
 * asks the class (+0xC) for the deepest point; plays an impact sound when hitting hard and, when
 * the body is below the ground, applies the collision response and pushes it out. Writes the
 * ground normal to `normal` (when given) and returns 1 on contact. */
int func_002BAF90(float dt, u8 *o, float *normal)
{
    u32 probe[16];                       /* ground probe: +0 position (PS2), +4 kind,
                                            +0x10 / +0x14 heights, +0x30 normal */
    float p[4], contact[4], plane[4], v[4], pt[4], out[4];
    float depth, h, vn;

    probe[0] = *(u32 *)(o + 0x110);
    func_001F2BF0((u8 *)probe);
    v4_copy(p, STATE(o));
    v4_copy(plane, &probe[12]);
    p[1] = *(float *)&probe[4];
    plane[3] = v_dot(p, &probe[12]);
    depth = ((float (*)(u8 *, float *, float *))PS2_FUNC(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(o + 0x11C)) + 0xC)))(o, plane, contact);
    p[1] = *(float *)&probe[5];
    h = v_dot(p, &probe[12]) - plane[3];
    if (depth <= h) {
        func_002BA5A0(STATE(o), contact, v);
        vn = v_dot(v, &probe[12]);
        if (h < depth - vn) {
            float m, e;

            float g = h - depth;
            m = func_002BA6E0(o);
            e = vn * (vn * m);
            v4_scale(pt, &probe[12], g);
            v4_add(pt, contact, pt);
            v4_add(pt, STATE(o), pt);
            func_002B9E40(e * *(float *)(o + 0x124), *(u8 *)&probe[1], PS2_ADDR(pt));
        }
    }
    if (depth < 0.0f) {
        func_002BA9E0(dt, o, contact, (float *)&probe[12]);
        v4_scale(out, &probe[12], -depth);
        v4_add(STATE(o), STATE(o), out);
        if (normal != 0)
            v4_copy(normal, &probe[12]);
        return 1;
    }
    return 0;
}

/* 0x002BB1C0, 0xB0 bytes, matching. Stops the body point at offset `r`: an impulse cancelling its
 * velocity. */
void func_002BB1C0(u8 *o, float *r)
{
    float v[4], n[4], j[4], k;

    func_002BA5A0(STATE(o), r, v);
    v4_normal(n, v);
    k = -func_002BA5E0(o, r, n);
    v4_scale(j, v, k);
    func_002BB270(o, r, j);
}

/* 0x002BB270, 0x218 bytes, matching. Applies impulse `j` at offset `r`: velocity += j / mass (length
 * clamped to 6250000), angular velocity += Iinv (r x j) (length clamped to 100 pi). */
void func_002BB270(u8 *o, float *r, float *j)
{
    float *ii = (float *)func_002BA8B0(o);
    float dv[4], t[4], dw[4];
    float *vel, *ang, l;

    l = func_002BA6E0(o);
    v4_div(dv, j, l);
    vel = STATE(o) + 8;
    v4_add(vel, vel, dv);
    vel = STATE(o) + 8;
    l = v_dist(vel, V_ZERO);
    if (l > 6250000.0f)
        v4_scale(vel, vel, 6250000.0f / l);
    v4_cross(t, r, j);
    m4_apply(dw, ii, t);
    ang = STATE(o) + 12;
    v4_add(ang, ang, dw);
    ang = STATE(o) + 12;
    l = v_dist(ang, V_ZERO);
    if (l > 314.15927f)
        v4_scale(ang, ang, 314.15927f / l);
}

/* 0x002BB490, 0x64 bytes, matching. Matrix `m` of state `st` (position + quaternion at +0x10). */
void func_002BB490(u8 *st, u8 *m)
{
    float t[16];

    func_002B9FF0(t, (float *)st + 4);
    m4_move(m, t, st);
}

/* 0x002BB500, 0x8C bytes, matching. Box class: bounding radius (half the diagonal). */
float func_002BB500(u8 *o)
{
    float *b = BOX(o);
    float d[4];

    v4_sub(d, b + 4, b);
    return 0.5f * v_dist(d, V_ZERO);
}

/* 0x002BB590, 0x48 bytes, matching. Box class: mass (volume times density). */
float func_002BB590(u8 *o)
{
    float *b = BOX(o), *hi = b + 4;
    float d[4];

    v4_sub(d, b + 4, b);
    return d[2] * (d[1] * (MATERIAL(o)[0] * d[0]));
}

/* 0x002BB5E0, 0xC0 bytes, matching. Box class: diagonal inertia `out` (xyz) from the half sizes and
 * the mass (divided by 0.3, as in the original). */
void func_002BB5E0(u8 *o, float *out)
{
    float *b = BOX(o);
    float d[4];

    v4_sub(d, b + 4, b);
    v3_scale(d, d, 0.5f);
    d[0] = d[0] * d[0];
    d[1] = d[1] * d[1];
    d[2] = d[2] * d[2];
    out[0] = d[1] + d[2];
    out[1] = d[2] + d[0];
    out[2] = d[0] + d[1];
    v3_scale(out, out, func_002BA6E0(o) / 0.3f);
}

/* 0x002BB6A0, 0x140 bytes, matching. Box class: the corner deepest along plane `pl` (normal xyz, distance
 * w): its offset from the centre in `out` (w = 0), and its signed distance to the plane. */
float func_002BB6A0(u8 *o, float *pl, float *out)
{
    float *b = BOX(o), *st;
    float h[4], ln[4], p[4];
    u32 i;

    v4_sub(h, b + 4, b);
    v3_scale(h, h, 0.5f);
    m4_apply(ln, o + 0x40, pl);
    for (i = 0; i < 3; i++) {
        if (ln[i] > 0.0f)
            out[i] = -h[i];
        else if (ln[i] < 0.0f)
            out[i] = h[i];
        else
            out[i] = 0.0f;
    }
    out[3] = 0.0f;
    m4_apply(out, o, out);
    st = STATE(o);
    v4_add(p, st, out);
    return v_dot(pl, p) - pl[3];
}

/* 0x002BB7E0, 0xC8 bytes, matching. Squared distance of point `d` outside a box of half sizes `half`
 * (0 inside). */
float func_002BB7E0(float *half, float *d)
{
    float a[4];
    u32 i;

    for (i = 0; i < 3; i++)
        a[i] = f_abs(d[i]);
    v4_sub(a, a, half);
    for (i = 0; i < 3; i++) {
        if (a[i] < 0.0f)
            a[i] = 0.0f;
    }
    return v_dist2(a, V_ZERO);
}

/* f_max whose first operand is evaluated first (the original's order here). */
#ifndef SW2E_PC
static inline float f_max_ba(float b, float a)
{
    float r;

    asm {
        max.s r, a, b
    }
    return r;
}

#define f_max_l(a, b) f_max_ba(b, a)
#else
#define f_max_l(a, b) f_max(a, b)
#endif

/* 0x002BB8B0, 0x4C bytes, matching. Ellipsoid class: bounding radius (half the largest size). */
float func_002BB8B0(u8 *o)
{
    float *b = BOX(o), *hi = b + 4;
    float d[4];

    v4_sub(d, b + 4, b);
    return 0.5f * f_max(f_max_l(d[0], d[1]), d[2]);
}

/* 0x002BB900, 0x58 bytes, matching. Ellipsoid class: mass (4/3 pi * 8 * sizes, times density). */
float func_002BB900(u8 *o)
{
    float *b = BOX(o), *hi = b + 4;
    float d[4];

    v4_sub(d, b + 4, b);
    return d[2] * (d[1] * (33.510323f * MATERIAL(o)[0] * d[0]));
}

/* 0x002BB960, 0xC0 bytes, matching. Ellipsoid class: diagonal inertia `out` (xyz), mass / 5 times the
 * sums of squared half sizes. */
void func_002BB960(u8 *o, float *out)
{
    float *b = BOX(o);
    float d[4];

    v4_sub(d, b + 4, b);
    v3_scale(d, d, 0.5f);
    d[0] = d[0] * d[0];
    d[1] = d[1] * d[1];
    d[2] = d[2] * d[2];
    out[0] = d[1] + d[2];
    out[1] = d[2] + d[0];
    out[2] = d[0] + d[1];
    v3_scale(out, out, 0.2f * func_002BA6E0(o));
}

/* 0x002BBA20, 0x240 bytes, matching. Matrix `out` = `in` turned by rotation vector `rv` (rows times the
 * rotation of its quaternion); unchanged (not written) for a null vector. */
void func_002BBA20(float *out, float *in, float *rv)
{
    float s;
    float c;
    float l;
    float m[4][4];
    float q[4];
    float sq[4];
    u32 i;
    float wq[4];
    float cr[4];

    l = v_dist(rv, V_ZERO);
    if (l != 0.0f) {
        float w2;

        F_SINCOS(0.5f * l, s, c);
        v3_scale(q, rv, s / l);
        q[3] = c;
        w2 = 2.0f * c;
        for (i = 0; i < 3; i++) {
            float f = 2.0f * q[i];

            sq[i] = f * q[i];
            wq[i] = 2.0f * c * q[i];
            cr[i] = f * q[(i + 1) % 3];
        }
        m4_unit(m);
        for (i = 0; i < 3; i++) {
            u32 j = (i + 1) % 3, k = (i + 2) % 3;

            m[i][i] -= sq[j] + sq[k];
            m[j][i] = cr[i] - wq[k];
            m[k][i] = cr[k] + wq[j];
        }
        m4_mul(out, m, in);
    }
}

/* 0x002BBDB0, 0xB4 bytes, matching. Draws object `obj` (0x001FF450, strength `f`) with its matrix
 * multiplied by `m` for the call only. */
void func_002BBDB0(u8 *obj, float *m, float f)
{
    float save[4][4];
    float *m2 = (float *)obj;

    m4_copy(save, obj);
    m4_mul(m2, m2, m);
    func_001FF450(f, obj);
    m4_copy(m2, save);
}

/* 0x002BC3B0, 0x2A4 bytes, matching. Draws object `a` moved by scripted part `t`: an amount (fixed, or the
 * object kind's height; from the swing record when there is one, else skipped when the part's
 * player mask +1 matches the screen mode) then by kind t[0]: 0 a slide along +0x20, 1 a turn
 * about +0x20, 2 the same with the amount as a sine. */
void func_002BC3B0(float f, u8 *t, u8 *a)
{
    float d[4], m[4][4], q[4];
    u8 *k = (u8 *)func_0027E660(a);
    float v;

    if (t[3] == 0) {
        v = *(float *)(t + 4);
    } else {
        u8 *kind = func_001FF140(*(u16 *)(a + 0x54));

        v = *(float *)(kind + 0x24) - *(float *)(kind + 0x14);
    }
    if (k == 0) {
        u8 bit = (*(u32 *)PS2_PTR(0x00669F60) & 0x100000) ? 2 : 1;

        if (t[1] & bit)
            return;
    } else {
        int open;
        float s, x, c1, c2;

        switch (k[9]) {
        default:
            open = 0;
            break;
        case 0:
        case 2:
            open = 1;
            break;
        case 1:
        case 3:
            open = 0;
            break;
        }
        s = *(float *)(k + 4);
        c1 = open ? *(float *)(t + 0x10) : *(float *)(t + 0x18);
        c2 = open ? *(float *)(t + 0x14) : *(float *)(t + 0x1C);
        x = s * (0.0f + c1 + 0.5f * c2 * s);
        if (open) {
            if (f_abs(x) < f_abs(v))
                v = x;
        } else {
            if (f_abs(x) > f_abs(v))
                v = 0.0f;
            else
                v = v + x;
        }
    }
    switch (t[0]) {
    case 0:
        v4_scale(d, t + 0x20, v);
        m4_move(m, (float *)PS2_PTR(SPAD_IDENTITY), d);
        break;
    case 2:
        v = f_angle(v, v_sqrt(1.0f - v * v));
        /* fall through */
    case 1:
        v4_scale(d, t + 0x20, v);
        func_002BA300(q, d);
        func_002B9FF0(m[0], q);
        break;
    default:
        return;
    }
    func_002BBDB0(a, m[0], f);
}

typedef enum { PLAYER_1, PLAYER_2, PLAYERS } Player;

typedef struct {                         /* the cells an area holds (0x002BC9F0 fills it) */
    ps2ptr rec;                          /* the projectile record */
    u16 n;
    u8 cells[21][2];
} CellList;

typedef struct {
    u8 pad00[0x230];
    signed char on : 1;
    u8 pad231[0xF];
} Camera;

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    u8 pad50[0x5E0];
} UnitPos;

extern Camera g_005B4BC0[];              /* each player's camera */
extern UnitPos g_00574DE0[];             /* the units */
extern ps2ptr g_0045D2FC;                /* the projectile kinds: 0x48 bytes each from +0x10 */
/* The map cell (5000 x 5000) of point `at` (x, z). */
#define CELL_OF(c, at) ((c)[0] = (int)(at)[0] / 5000, (c)[1] = (int)(at)[1] / 5000)

/* Projectile kind `i`. */
static inline u8 *projectile_kind(int i)
{
    u8 *k = (u8 *)PS2_PTR(g_0045D2FC) + 0x10;

    return k + i * 0x48;
}

/* The position of a random unit among the `n` of `list`. */
static inline float *random_unit_pos(const int *list, int n)
{
    return g_00574DE0[list[n != 0 ? RANDOM() % (u32)n : 0]].pos;
}

/* 0x002BD220, 0x504 bytes, matching. Spawns projectile record `e` (kind e[0x15] in the table at
 * 0x0045D2FC): at a random cell of its area (e[0x16] == 0) or near a random player inside the
 * area, aimed horizontally away from (e+8, e+0xC). Returns the projectile or 0. */
u8 *func_002BD220(u8 *e)
{
    u8 *rec;
    int list[2];
    float start[4];
    float pos[4];
    float dir[4];
    CellList ctx;
    float at[2];
    u8 c[2];

    rec = projectile_kind(e[0x15]);
    if (e[0x16] == 0) {
        u8 *cell;
        u16 n;

        ctx.n = 0;
        ctx.rec = PS2_ADDR(e);
        func_001904E0((int (*)(u16 *, void *))func_002BC9F0, &ctx);
        n = ctx.n;
        if (n > 0) {
            cell = ctx.cells[n != 0 ? RANDOM() % n : 0];
            pos[0] = (float)(u32)(cell[0] * 5000 + RANDOM() * 5000 / 0xFFFF);
            pos[1] = func_001934E0(0);
            pos[2] = (float)(u32)(cell[1] * 5000 + RANDOM() * 5000 / 0xFFFF);
            pos[3] = 1.0f;
            pos[1] = func_001F2B70((u8 *)pos);
        } else {
            return 0;
        }
    } else {
        Player s;
        int n = 0;

        for (s = 0; s < 2; s++) {
            if (g_005B4BC0[s].on) {
                func_00191200(at, g_00574DE0[s].pos);
                CELL_OF(c, at);
                if (func_00190C40(c, e[0x13]) != 0)
                    list[n++] = s;
            }
        }
        if (n != 0) {
            {
                float *at = random_unit_pos(list, n);

                v4_copy(pos, at);
            }
            pos[0] = 0.0f + pos[0] + 2000.0f * func_002B9DC0(-1.0f, 1.0f);
            pos[2] = 0.0f + pos[2] + 2000.0f * func_002B9DC0(-1.0f, 1.0f);
            at[0] = pos[0];
            at[1] = pos[2];
            CELL_OF(c, at);
            if (func_00190C40(c, e[0x13]) != 0)
                pos[1] = func_001F2B70((u8 *)pos);
            else
                return 0;
        } else {
            return 0;
        }
    }
    v4_copy(start, PS2_PTR(SPAD_UNIT_Q));
    start[0] = *(float *)(e + 8);
    start[2] = *(float *)(e + 0xC);
    v4_sub(dir, pos, start);
    dir[1] = 0.0f;
    v4_normal(dir, dir);
    return (u8 *)func_002BD770(*(float *)(e + 0x2C), rec, pos, dir);
}

/* 0x002BD770, 0xA8 bytes, matching. A new projectile of kind record `rec` falling for time `t` (x 50)
 * onto `pos` along `dir`: starts above `pos` (0.5 g t^2) and back along `dir` by speed
 * rec[0x39] (0x002BBC60). */
u32 *func_002BD770(float t, u8 *rec, float *pos, float *dir)
{
    float p[4], v[4], s = 50.0f * t;

    t = 50.0f * t;
    v4_copy(p, pos);
    p[1] = 0.0f + p[1] - (0.5f * t) * t;
    v3_scale(v, dir, (float)-rec[0x39] * t);
    v4_add(v, p, v);
    *(u32 *)&v[1] = *(u32 *)&p[1];
    return func_002BBC60(PS2_ADDR(rec), PS2_ADDR(p), (u32 *)v, PS2_ADDR(dir));
}
