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
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Not decompiled yet (arguments from the registers they read). */
int func_001904E0(int (*fn)(u16 *cell, void *a), void *a);

/* VU0 micro subroutines (stand-ins in the port). */
void vu0_sincos(float a, float *s, float *c);           /* 0x20 */
float vu0_angle(float x, float z);                      /* 0x30 */
float sqrtf(float x), fabsf(float x);

float func_002BA5E0(u8 *o, float *r, float *n);
u8 *func_002BA790(u8 *o);
u8 *func_002BA8B0(u8 *o);
void func_002BA9E0(float dt, u8 *o, float *r, float *n);
void func_002BB270(u8 *o, float *r, float *j);
void func_002BBDB0(float f, u8 *obj, float *m);
u32 *func_002BD770(float t, u8 *rec, float *pos, float *dir);

#define SPAD_IDENTITY 0x70000000         /* identity matrix; row 3 = (0, 0, 0, 1) */
#define SPAD_UNIT_Q 0x70000030           /* (0, 0, 0, 1) */
#define SPAD_ZERO 0x700000C0             /* (0, 0, 0, 0) */
#define SEED (*(u32 *)PS2_PTR(0x7000015C))

#define STATE(o) ((float *)PS2_PTR(*(u32 *)((o) + 0x110)))
#define BOX(o) ((float *)PS2_PTR(*(u32 *)((o) + 0x114)))
#define MATERIAL(o) ((float *)PS2_PTR(*(u32 *)((o) + 0x118)))

static u32 rnd16(void)
{
    SEED = SEED * 0x41C64E6D + 0x3039;
    return (SEED >> 16) & 0xFFFF;
}

static void vcopy(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static void vscale(float *d, const float *s, float k)
{
    d[0] = s[0] * k;
    d[1] = s[1] * k;
    d[2] = s[2] * k;
    d[3] = s[3] * k;
}

static void vadd(float *d, const float *a, const float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
    d[3] = a[3] + b[3];
}

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static float len3(const float *a)
{
    return sqrtf(dot3(a, a));
}

/* a x b in xyz, w = 0 (VU0 vopmula/vopmsub + vsub.w). */
static void cross(float *d, const float *a, const float *b)
{
    float x = a[1] * b[2] - b[1] * a[2];
    float y = a[2] * b[0] - b[2] * a[0];
    float z = a[0] * b[1] - b[0] * a[1];

    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = 0.0f;
}

/* xyz of `v` over its length, w = 0. */
static void normalize3(float *d, const float *v)
{
    float q = 1.0f / SW2E_NZ(len3(v));
    float x = v[0] * q, y = v[1] * q, z = v[2] * q;

    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = 0.0f;
}

/* Row vector times matrix: out = v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3]. */
static void mat_vec(float *out, const float *m, const float *v)
{
    float t[4];
    int c;

    for (c = 0; c < 4; c++)
        t[c] = m[c] * v[0] + m[4 + c] * v[1] + m[8 + c] * v[2] + m[12 + c] * v[3];
    vcopy(out, t);
}

static void identity(float *m)
{
    int k;

    for (k = 0; k < 16; k++)
        m[k] = (k % 5 == 0) ? 1.0f : 0.0f;
}

/* 0x002BA140, 0x1B8 bytes. Rotation matrix `a` of quaternion `q` (x, y, z, w) and its
 * transpose `b`. */
void func_002BA140(float *a, float *b, float *q)
{
    float cr[3], wq[3], sq[3];
    float x = q[0], y = q[1], z = q[2], w2 = q[3] * 2.0f;
    u32 i;

    sq[0] = x * 2.0f * x;
    cr[0] = x * 2.0f * y;
    wq[0] = w2 * x;
    cr[2] = z * 2.0f * x;
    sq[2] = z * 2.0f * z;
    sq[1] = y * 2.0f * y;
    wq[1] = w2 * y;
    cr[1] = y * 2.0f * z;
    wq[2] = w2 * z;
    identity(a);
    identity(b);
    for (i = 0; i < 3; i++) {
        u32 j = (i + 1) % 3, k = (i + 2) % 3;

        a[i * 4 + i] -= sq[j] + sq[k];
        a[j * 4 + i] = cr[i] - wq[k];
        a[k * 4 + i] = cr[k] + wq[j];
        b[i * 4 + i] -= sq[j] + sq[k];
        b[j * 4 + i] = cr[i] + wq[k];
        b[k * 4 + i] = cr[k] - wq[j];
    }
}

/* 0x002BA300, 0xD4 bytes. Quaternion `out` of rotation vector `v` (axis times angle); the unit
 * quaternion for a null vector. */
void func_002BA300(float *out, float *v)
{
    float l = len3(v), s, c, k;

    if (l == 0.0f) {
        vcopy(out, (float *)PS2_PTR(SPAD_UNIT_Q));
        return;
    }
    vu0_sincos(l * 0.5f, &s, &c);
    k = s / l;
    out[0] = v[0] * k;
    out[1] = v[1] * k;
    out[2] = v[2] * k;
    out[3] = c;
}

/* 0x002BA3E0, 0x1C0 bytes. Quaternion `out` of rotation matrix `m`. The last case (z largest)
 * uses 1 - m00 + m11 - m22 like the y case (kept as in the original). */
void func_002BA3E0(float *out, float *m)
{
    float q[4], t;
    float m00 = m[0], m11 = m[5], m22 = m[10];
    int c;

    t = m22 + (1.0f + m00 + m11);
    if (t > 0.0f) {
        q[0] = m[6] - m[9];
        q[1] = m[8] - m[2];
        q[2] = m[1] - m[4];
        q[3] = t;
    } else if (m00 > m11 && m00 > m22) {
        t = 1.0f + m00 - m11 - m22;
        q[0] = t;
        q[1] = m[4] + m[1];
        q[2] = m[8] + m[2];
        q[3] = m[9] - m[6];
    } else if (m11 > m22) {
        t = 1.0f - m00 + m11 - m22;
        q[0] = m[4] + m[1];
        q[1] = t;
        q[2] = m[9] + m[6];
        q[3] = m[8] - m[2];
    } else {
        t = 1.0f - m00 + m11 - m22;
        q[0] = m[8] + m[2];
        q[1] = m[9] + m[6];
        q[2] = t;
        q[3] = m[4] - m[1];
    }
    t = 0.5f / sqrtf(t);
    for (c = 0; c < 4; c++)
        out[c] = q[c] * t;
}

/* 0x002BA5A0, 0x40 bytes. Velocity `out` of the body point at offset `r` from the centre:
 * velocity + angular velocity x r. */
void func_002BA5A0(float *st, float *r, float *out)
{
    float t[4];

    cross(t, st + 12, r);
    vadd(out, st + 8, t);
}

/* 0x002BA5E0, 0xFC bytes. The effective mass along direction `n` at offset `r`:
 * 1 / (1 / mass + n . ((Iinv (r x n)) x r)). */
float func_002BA5E0(u8 *o, float *r, float *n)
{
    float inv_mass = 1.0f / func_002BA6E0(o);
    float *ii = (float *)func_002BA8B0(o);
    float t[4];

    cross(t, r, n);
    mat_vec(t, ii, t);
    cross(t, t, r);
    return 1.0f / (inv_mass + dot3(n, t));
}

/* The world tensor of a diagonal tensor `d`: R^T * diag(d) * R written into `out`. */
static void world_tensor(u8 *o, float *out, const float *d)
{
    float *rt = (float *)(o + 0x40), *rot = (float *)o;
    int i;

    for (i = 0; i < 4; i++) {
        out[i * 4 + 0] = rt[i * 4 + 0] * d[0];
        out[i * 4 + 1] = rt[i * 4 + 1] * d[1];
        out[i * 4 + 2] = rt[i * 4 + 2] * d[2];
        out[i * 4 + 3] = rt[i * 4 + 3];
    }
    for (i = 0; i < 4; i++)
        mat_vec(out + i * 4, rot, out + i * 4);
}

/* 0x002BA790, 0x114 bytes. The object's world inertia tensor (cached at +0x90, flag 4). */
u8 *func_002BA790(u8 *o)
{
    if ((*(u32 *)(o + 0x12C) & 4) == 0) {
        float *s = (float *)func_002BA740(o);
        float d[3];

        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        world_tensor(o, (float *)(o + 0x90), d);
        *(u32 *)(o + 0x12C) |= 4;
    }
    return o + 0x90;
}

/* 0x002BA8B0, 0x128 bytes. The object's inverse world inertia tensor (cached at +0xD0,
 * flag 8). */
u8 *func_002BA8B0(u8 *o)
{
    if ((*(u32 *)(o + 0x12C) & 8) == 0) {
        float *s = (float *)func_002BA740(o);
        float d[3];

        d[0] = 1.0f / s[0];
        d[1] = 1.0f / s[1];
        d[2] = 1.0f / s[2];
        world_tensor(o, (float *)(o + 0xD0), d);
        *(u32 *)(o + 0x12C) |= 8;
    }
    return o + 0xD0;
}

/* 0x002BA9E0, 0x460 bytes. Collision response at contact offset `r` with ground normal `n`
 * over step `dt`: bounce impulse (restitution), friction impulse along the sliding direction,
 * spin damping about `r`, then the impulse applied (0x002BB270). */
void func_002BA9E0(float dt, u8 *o, float *r, float *n)
{
    float inv_dt = 1.0f / dt;
    float v[4], vn_n[4], vt[4], j[4], jt[4], t[4], a[4], ia[4], dw[4];
    float vn, slide, jn, k, w;
    float *st, *mat;

    func_002BA6E0(o);
    func_002BA5A0(STATE(o), r, v);
    vn = dot3(v, n);
    vscale(vn_n, n, vn);
    vt[0] = v[0] - vn_n[0];
    vt[1] = v[1] - vn_n[1];
    vt[2] = v[2] - vn_n[2];
    vt[3] = v[3] - vn_n[3];
    if (vn < 0.0f) {
        k = func_002BA5E0(o, r, n);
        vscale(j, vn_n, inv_dt * (-(1.0f + MATERIAL(o)[3]) * k));
    } else {
        vcopy(j, (float *)PS2_PTR(SPAD_ZERO));
    }
    slide = len3(vt);
    jn = dot3(j, n);
    if (jn > 0.0f) {
        float *inertia = (float *)func_002BA790(o);

        normalize3(t, vt);
        vscale(t, t, -1.0f);
        k = func_002BA5E0(o, r, t);
        mat = MATERIAL(o);
        if (slide * k > dt * (mat[1] * jn))
            vscale(jt, t, mat[2] * jn);
        else
            vscale(jt, vt, -inv_dt * k);
        vadd(j, j, jt);

        /* spin about the contact direction, damped by friction */
        normalize3(a, r);
        st = STATE(o);
        w = dot3(st + 12, a);
        if (w < 0.0f) {
            vscale(a, a, -1.0f);
            w = -w;
        }
        mat_vec(ia, inertia, a);
        k = dot3(ia, a);
        mat = MATERIAL(o);
        if (w > k * (dt * (mat[1] * jn)))
            vscale(dw, a, k * (dt * (-mat[2] * jn)));
        else
            vscale(dw, a, -w);
        st = STATE(o);
        vadd(st + 12, st + 12, dw);
    }
    vscale(t, j, dt);
    func_002BB270(o, r, t);
}

/* 0x002BAE40, 0x128 bytes. Integrates the object's state over `dt`: position by velocity,
 * orientation by angular velocity (renormalised), then its rotation matrices. */
void func_002BAE40(float dt, u8 *o)
{
    float s[16], dv[4], rv[4], dq[4], q2[4];
    float *st, *q, l;

    func_00118AC0((u32 *)s, (u8 *)STATE(o), 0x40);
    vscale(dv, s + 8, dt);
    vadd(STATE(o), s, dv);
    vscale(rv, s + 12, dt);
    func_002BA300(dq, rv);
    func_002B9F40(STATE(o) + 4, dq, s + 4);
    st = STATE(o);
    q = st + 4;
    vcopy(q2, q);
    q2[0] *= q[0];
    q2[1] *= q[1];
    q2[2] *= q[2];
    q2[3] *= q[3];
    l = SW2E_NZ(sqrtf(q2[3] + (q2[2] + (q2[0] + q2[1]))));
    vscale(q, q, 1.0f / l);
    func_002BA140((float *)o, (float *)(o + 0x40), STATE(o) + 4);
}

/* 0x002BAF90, 0x224 bytes. Ground contact of the object over step `dt`: probes the ground,
 * asks the class (+0xC) for the deepest point; plays an impact sound when hitting hard and, when
 * the body is below the ground, applies the collision response and pushes it out. Writes the
 * ground normal to `normal` (when given) and returns 1 on contact. */
int func_002BAF90(float dt, u8 *o, float *normal)
{
    u32 probe[16];                       /* ground probe: +0 position (PS2), +4 kind,
                                            +0x10 / +0x14 heights, +0x30 normal */
    float p[4], plane[4], contact[4], v[4], pt[4];
    float *gn = (float *)&probe[12];
    float depth, h, vn;

    probe[0] = *(u32 *)(o + 0x110);
    func_001F2BF0((u8 *)probe);
    vcopy(p, STATE(o));
    vcopy(plane, gn);
    p[1] = *(float *)&probe[4];
    plane[3] = dot3(p, gn);
    depth = ((float (*)(u8 *, float *, float *))PS2_FUNC(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(o + 0x11C)) + 0xC)))(o, plane, contact);
    p[1] = *(float *)&probe[5];
    h = dot3(p, gn) - plane[3];
    if (depth <= h) {
        func_002BA5A0(STATE(o), contact, v);
        vn = dot3(v, gn);
        if (h < depth - vn) {
            float m;

            h = h - depth;
            m = func_002BA6E0(o);
            vscale(pt, gn, h);
            vadd(pt, contact, pt);
            vadd(pt, STATE(o), pt);
            func_002B9E40(vn * (vn * m) * *(float *)(o + 0x124), *(u8 *)&probe[1], PS2_ADDR(pt));
        }
    }
    if (depth < 0.0f) {
        func_002BA9E0(dt, o, contact, gn);
        vscale(pt, gn, -depth);
        vadd(STATE(o), STATE(o), pt);
        if (normal != 0)
            vcopy(normal, gn);
        return 1;
    }
    return 0;
}

/* 0x002BB1C0, 0xB0 bytes. Stops the body point at offset `r`: an impulse cancelling its
 * velocity. */
void func_002BB1C0(u8 *o, float *r)
{
    float v[4], n[4], j[4];

    func_002BA5A0(STATE(o), r, v);
    normalize3(n, v);
    vscale(j, v, -func_002BA5E0(o, r, n));
    func_002BB270(o, r, j);
}

/* 0x002BB270, 0x218 bytes. Applies impulse `j` at offset `r`: velocity += j / mass (length
 * clamped to 6250000), angular velocity += Iinv (r x j) (length clamped to 100 pi). */
void func_002BB270(u8 *o, float *r, float *j)
{
    float *ii = (float *)func_002BA8B0(o);
    float m = func_002BA6E0(o);
    float t[4], *vel, *ang, l;

    vscale(t, j, 1.0f / m);
    vel = STATE(o) + 8;
    vadd(vel, vel, t);
    vel = STATE(o) + 8;
    l = len3(vel);
    if (l > 6250000.0f)
        vscale(vel, vel, 6250000.0f / l);
    cross(t, r, j);
    mat_vec(t, ii, t);
    ang = STATE(o) + 12;
    vadd(ang, ang, t);
    ang = STATE(o) + 12;
    l = len3(ang);
    if (l > 314.15927f)
        vscale(ang, ang, 314.15927f / l);
}

/* 0x002BB490, 0x64 bytes. Matrix `m` of state `st` (position + quaternion at +0x10). */
void func_002BB490(u8 *st, u8 *m)
{
    float t[16];
    float *s = (float *)st, *d = (float *)m;
    int k;

    func_002B9FF0(t, s + 4);
    for (k = 0; k < 12; k++)
        d[k] = t[k];
    d[12] = t[12] + s[0];
    d[13] = t[13] + s[1];
    d[14] = t[14] + s[2];
    d[15] = t[15];
}

/* 0x002BB500, 0x8C bytes. Box class: bounding radius (half the diagonal). */
float func_002BB500(u8 *o)
{
    float *b = BOX(o);
    float d[3];

    d[0] = b[4] - b[0];
    d[1] = b[5] - b[1];
    d[2] = b[6] - b[2];
    return len3(d) * 0.5f;
}

/* 0x002BB590, 0x48 bytes. Box class: mass (volume times density). */
float func_002BB590(u8 *o)
{
    float *b = BOX(o);

    return (b[6] - b[2]) * ((b[5] - b[1]) * (MATERIAL(o)[0] * (b[4] - b[0])));
}

/* 0x002BB5E0, 0xC0 bytes. Box class: diagonal inertia `out` (xyz) from the half sizes and
 * the mass (divided by 0.3, as in the original). */
void func_002BB5E0(u8 *o, float *out)
{
    float *b = BOX(o);
    float x = (b[4] - b[0]) * 0.5f, y = (b[5] - b[1]) * 0.5f, z = (b[6] - b[2]) * 0.5f;
    float k;

    x *= x;
    y *= y;
    z *= z;
    out[0] = y + z;
    out[1] = z + x;
    out[2] = x + y;
    k = func_002BA6E0(o) / 0.3f;
    out[0] *= k;
    out[1] *= k;
    out[2] *= k;
}

/* 0x002BB6A0, 0x140 bytes. Box class: the corner deepest along plane `pl` (normal xyz, distance
 * w): its offset from the centre in `out` (w = 0), and its signed distance to the plane. */
float func_002BB6A0(u8 *o, float *pl, float *out)
{
    float *b = BOX(o);
    float h[3], ln[4], p[4];
    u32 i;

    h[0] = (b[4] - b[0]) * 0.5f;
    h[1] = (b[5] - b[1]) * 0.5f;
    h[2] = (b[6] - b[2]) * 0.5f;
    mat_vec(ln, (float *)(o + 0x40), pl);
    for (i = 0; i < 3; i++) {
        if (ln[i] > 0.0f)
            out[i] = -h[i];
        else if (ln[i] < 0.0f)
            out[i] = h[i];
        else
            out[i] = 0.0f;
    }
    out[3] = 0.0f;
    mat_vec(out, (float *)o, out);
    vadd(p, STATE(o), out);
    return dot3(pl, p) - pl[3];
}

/* 0x002BB7E0, 0xC8 bytes. Squared distance of point `d` outside a box of half sizes `half`
 * (0 inside). */
float func_002BB7E0(float *half, float *d)
{
    float a[3];
    u32 i;

    for (i = 0; i < 3; i++)
        a[i] = fabsf(d[i]);
    for (i = 0; i < 3; i++) {
        a[i] -= half[i];
        if (a[i] < 0.0f)
            a[i] = 0.0f;
    }
    return a[0] * a[0] + a[1] * a[1] + a[2] * a[2];
}

/* 0x002BB8B0, 0x4C bytes. Ellipsoid class: bounding radius (half the largest size). */
float func_002BB8B0(u8 *o)
{
    float *b = BOX(o);
    float x = b[4] - b[0], y = b[5] - b[1], z = b[6] - b[2];
    float m = x > y ? x : y;

    m = m > z ? m : z;
    return 0.5f * m;
}

/* 0x002BB900, 0x58 bytes. Ellipsoid class: mass (4/3 pi * 8 * sizes, times density). */
float func_002BB900(u8 *o)
{
    float *b = BOX(o);

    return (b[6] - b[2]) * ((b[5] - b[1]) * ((b[4] - b[0]) * (33.510323f * MATERIAL(o)[0])));
}

/* 0x002BB960, 0xC0 bytes. Ellipsoid class: diagonal inertia `out` (xyz), mass / 5 times the
 * sums of squared half sizes. */
void func_002BB960(u8 *o, float *out)
{
    float *b = BOX(o);
    float x = (b[4] - b[0]) * 0.5f, y = (b[5] - b[1]) * 0.5f, z = (b[6] - b[2]) * 0.5f;
    float k;

    x *= x;
    y *= y;
    z *= z;
    out[0] = y + z;
    out[1] = z + x;
    out[2] = x + y;
    k = 0.2f * func_002BA6E0(o);
    out[0] *= k;
    out[1] *= k;
    out[2] *= k;
}

/* 0x002BBA20, 0x240 bytes. Matrix `out` = `in` turned by rotation vector `rv` (rows times the
 * rotation of its quaternion); unchanged (not written) for a null vector. */
void func_002BBA20(float *out, float *in, float *rv)
{
    float q[4], cr[3], wq[3], sq[3], m[16], s, c;
    float l = len3(rv);
    u32 i;

    if (l == 0.0f)
        return;
    vu0_sincos(l * 0.5f, &s, &c);
    q[0] = rv[0] * (s / l);
    q[1] = rv[1] * (s / l);
    q[2] = rv[2] * (s / l);
    q[3] = c;
    for (i = 0; i < 3; i++) {
        float f = 2.0f * q[i];

        sq[i] = f * q[i];
        wq[i] = 2.0f * c * q[i];
        cr[i] = f * q[(i + 1) % 3];
    }
    identity(m);
    for (i = 0; i < 3; i++) {
        u32 j = (i + 1) % 3, k = (i + 2) % 3;

        m[i * 4 + i] -= sq[j] + sq[k];
        m[j * 4 + i] = cr[i] - wq[k];
        m[k * 4 + i] = cr[k] + wq[j];
    }
    for (i = 0; i < 4; i++)
        mat_vec(out + i * 4, m, in + i * 4);
}

/* 0x002BBDB0, 0xB4 bytes. Draws object `obj` (0x001FF450, strength `f`) with its matrix
 * multiplied by `m` for the call only. */
void func_002BBDB0(float f, u8 *obj, float *m)
{
    float save[16], *om = (float *)obj;
    int k;

    for (k = 0; k < 16; k++)
        save[k] = om[k];
    for (k = 0; k < 4; k++)
        mat_vec(om + k * 4, save, m + k * 4);
    func_001FF450(f, obj);
    for (k = 0; k < 16; k++)
        om[k] = save[k];
}

/* 0x002BC3B0, 0x2A4 bytes. Draws object `a` moved by scripted part `t`: an amount (fixed, or the
 * object kind's height; from the swing record when there is one, else skipped when the part's
 * player mask +1 matches the screen mode) then by kind t[0]: 0 a slide along +0x20, 1 a turn
 * about +0x20, 2 the same with the amount as a sine. */
void func_002BC3B0(float f, u8 *t, u8 *a)
{
    u8 *k = (u8 *)func_0027E660(a);
    float v, m[16], d[4], q[4];

    if (t[3] == 0) {
        v = *(float *)(t + 4);
    } else {
        u8 *kind = func_001FF140(*(u16 *)(a + 0x54));

        v = *(float *)(kind + 0x24) - *(float *)(kind + 0x14);
    }
    if (k == 0) {
        u8 bit = (*(u32 *)PS2_PTR(0x00669F60) & 0x100000) == 0 ? 1 : 2;

        if ((t[1] & bit) != 0)
            return;
    } else {
        u8 c = k[9];
        int open = (c == 3 || c == 1) ? 0 : (c == 2 || c == 0) ? 1 : 0;
        float s = *(float *)(k + 4), x;

        if (open)
            x = s * (0.0f + *(float *)(t + 0x10) + 0.5f * *(float *)(t + 0x14) * s);
        else
            x = s * (0.0f + *(float *)(t + 0x18) + 0.5f * *(float *)(t + 0x1C) * s);
        if (open) {
            if (fabsf(x) < fabsf(v))
                v = x;
        } else if (fabsf(v) < fabsf(x)) {
            v = 0.0f;
        } else {
            v = v + x;
        }
    }
    switch (t[0]) {
    case 0: {
        float *id = (float *)PS2_PTR(SPAD_IDENTITY);
        int i;

        vscale(d, (float *)(t + 0x20), v);
        for (i = 0; i < 12; i++)
            m[i] = id[i];
        m[12] = id[12] + d[0];
        m[13] = id[13] + d[1];
        m[14] = id[14] + d[2];
        m[15] = id[15];
        break;
    }
    case 2:
        v = vu0_angle(v, sqrtf(1.0f - v * v));
        /* fall through */
    case 1:
        vscale(d, (float *)(t + 0x20), v);
        func_002BA300(q, d);
        func_002B9FF0(m, q);
        break;
    default:
        return;
    }
    func_002BBDB0(f, a, m);
}

/* 0x002BD220, 0x504 bytes. Spawns projectile record `e` (kind e[0x15] in the table at
 * 0x0045D2FC): at a random cell of its area (e[0x16] == 0) or near a random player inside the
 * area, aimed horizontally away from (e+8, e+0xC). Returns the projectile or 0. */
u8 *func_002BD220(u8 *e)
{
    u8 *rec = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2FC) + 0x10) + e[0x15] * 0x48;
    float pos[4], start[4], dir[4];

    if (e[0x16] == 0) {
        u32 ctx[12];                     /* +0 the record (PS2), +4 count, +6 cells (2 bytes) */
        u8 *cell;
        u16 n;
        u32 r;

        ctx[0] = PS2_ADDR(e);
        *(u16 *)((u8 *)ctx + 4) = 0;
        func_001904E0((int (*)(u16 *, void *))func_002BC9F0, ctx);
        n = *(u16 *)((u8 *)ctx + 4);
        if (n == 0)
            return 0;
        r = rnd16() % n;
        cell = (u8 *)ctx + 6 + r * 2;
        r = rnd16();
        pos[0] = (float)(u32)(cell[0] * 5000 + (r * 5000) / 0xFFFF);
        pos[1] = func_001934E0(0);
        r = rnd16();
        pos[2] = (float)(u32)(cell[1] * 5000 + (r * 5000) / 0xFFFF);
        pos[3] = 1.0f;
        pos[1] = func_001F2B70((u8 *)pos);
    } else {
        int list[2], n = 0, s;
        float at[2], rf;
        u8 c[2];

        for (s = 0; s < 2; s++) {
            if ((*(u8 *)PS2_PTR(0x005B4DF0 + s * 0x240) & 1) != 0) {
                func_00191200(at, PS2_PTR(0x00574E20 + s * 0x630));
                c[0] = (u8)((int)at[0] / 5000);
                c[1] = (u8)((int)at[1] / 5000);
                if (func_00190C40(c, e[0x13]) != 0)
                    list[n++] = s;
            }
        }
        if (n == 0)
            return 0;
        s = list[rnd16() % (u32)n];
        vcopy(pos, (float *)PS2_PTR(0x00574E20 + s * 0x630));
        rf = func_002B9DC0(-1.0f, 1.0f);
        pos[0] = 0.0f + pos[0] + 2000.0f * rf;
        rf = func_002B9DC0(-1.0f, 1.0f);
        pos[2] = 0.0f + pos[2] + 2000.0f * rf;
        c[0] = (u8)((int)pos[0] / 5000);
        c[1] = (u8)((int)pos[2] / 5000);
        if (func_00190C40(c, e[0x13]) == 0)
            return 0;
        pos[1] = func_001F2B70((u8 *)pos);
    }
    vcopy(start, (float *)PS2_PTR(SPAD_UNIT_Q));
    start[0] = *(float *)(e + 8);
    start[2] = *(float *)(e + 0xC);
    dir[0] = pos[0] - start[0];
    dir[1] = 0.0f;
    dir[2] = pos[2] - start[2];
    dir[3] = pos[3] - start[3];
    normalize3(dir, dir);
    return (u8 *)func_002BD770(*(float *)(e + 0x2C), rec, pos, dir);
}

/* 0x002BD770, 0xA8 bytes. A new projectile of kind record `rec` falling for time `t` (x 50)
 * onto `pos` along `dir`: starts above `pos` (0.5 g t^2) and back along `dir` by speed
 * rec[0x39] (0x002BBC60). */
u32 *func_002BD770(float t, u8 *rec, float *pos, float *dir)
{
    float p[4], v[4];

    t = t * 50.0f;
    vcopy(p, pos);
    p[1] = 0.0f + p[1] - (0.5f * t) * t;
    vcopy(v, dir);
    v[0] *= (float)-(int)rec[0x39] * t;
    v[1] *= (float)-(int)rec[0x39] * t;
    v[2] *= (float)-(int)rec[0x39] * t;
    vadd(v, p, v);
    v[1] = p[1];
    return func_002BBC60(PS2_ADDR(rec), PS2_ADDR(p), (u32 *)v, PS2_ADDR(dir));
}
