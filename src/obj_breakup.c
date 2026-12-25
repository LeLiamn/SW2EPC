/*
 * obj_breakup.c - map objects breaking apart: battle object classes that tip an object over as a
 * rigid body (rigid_body.c) and then throw its parts out as separate pieces (class 0x004428C0),
 * a shaking object before it bursts, and the burst itself.
 *
 * Battle object (field_particles.c, 0x002456F0): +0x10 the class's record (PS2 address), +0x14
 * the map object. Map object: +0x00 matrix (4 rows), +0x40 position, +0x50 yaw, +0x54 id.
 * Tipping record (classes 0x004428E0 / 0x00442910, hypotheses): +0x00 draw matrix, +0x40 draw
 * strength, +0x44 mask of the parts still attached, +0x50 box centre (object space), +0x60 pivot
 * offset, then a rigid body state (position, quaternion, velocity, angular velocity: +0x90 in the
 * first class, +0x70 in the second), the time, the axis row kept free and the free-list link.
 * Part records come from the object's second id (count +4, records from +0x30, next by
 * 0x001FF230): +0 model id, +0x10 offset.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_OBJ_BREAKUP_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Not decompiled yet (arguments from the registers they read). */
void func_002DC650(u8 *part, int kind, float *m);       /* matrix of part `part` in state `kind` */

/* VU0 micro subroutines (stand-ins in the port). */
float vu0_sin(float a);                                 /* 0x00 */
float vu0_angle(float x, float z);                      /* 0x30 */
float sqrtf(float x), fabsf(float x);

/* Defined below. */
void func_002DED90(u8 *obj, int k);

#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(float *)((u8 *)(p) + (o)))
#define VEC(p, o) ((float *)((u8 *)(p) + (o)))

#define PIECE_CLASS 0x004428C0           /* a thrown part (start 0x002DCD80) */
#define SPAD_IDENTITY 0x70000000         /* identity matrix */
#define SPAD_UP 0x70000010               /* (0, 1, 0, 0) */
#define SPAD_UNIT_W 0x70000030           /* (0, 0, 0, 1) */
#define SPAD_ZERO 0x700000C0             /* (0, 0, 0, 0) */
#define ZERO ((float *)PS2_PTR(SPAD_ZERO))

#define BODY_SIZE 0x130                  /* a rigid body object of rigid_body.c */

static void vcopy(float *d, const float *s)
{
    int i;

    for (i = 0; i < 4; i++)
        d[i] = s[i];
}

static void vadd(float *d, const float *a, const float *b)
{
    int i;

    for (i = 0; i < 4; i++)
        d[i] = a[i] + b[i];
}

static void vsub(float *d, const float *a, const float *b)
{
    int i;

    for (i = 0; i < 4; i++)
        d[i] = a[i] - b[i];
}

static void vscale(float *d, const float *s, float k)
{
    int i;

    for (i = 0; i < 4; i++)
        d[i] = s[i] * k;
}

/* xyz scaled, w copied. */
static void vscale3(float *d, const float *s, float k)
{
    d[0] = s[0] * k;
    d[1] = s[1] * k;
    d[2] = s[2] * k;
    d[3] = s[3];
}

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* xyz of `v` over its length, w = 0. */
static void normalize3(float *d, const float *v)
{
    float q = 1.0f / SW2E_NZ(sqrtf(dot3(v, v)));
    float x = v[0] * q, y = v[1] * q, z = v[2] * q;

    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = 0.0f;
}

/* Halfway between `a` and `b` (VU0: a * 0.5 + b * (1 - 0.5)). */
static void midpoint(float *d, const float *a, const float *b)
{
    int i;

    for (i = 0; i < 4; i++)
        d[i] = a[i] * 0.5f + b[i] * (1.0f - 0.5f);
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

/* out[i] = m * in[i] for the four rows (m read first: `out` may be `m` or `in`). */
static void mat_rows(float *out, const float *m, const float *in)
{
    float k[16];
    int i;

    for (i = 0; i < 16; i++)
        k[i] = m[i];
    for (i = 0; i < 4; i++)
        mat_vec(out + i * 4, k, in + i * 4);
}

/* out = m with the box centre `c` moved to the origin first: rows of an identity whose
 * translation is -c (w 1), each times `m`. */
static void recentre(float *out, const float *m, const float *c)
{
    float t[16];
    int i;

    for (i = 0; i < 16; i++)
        t[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    vsub(t + 12, t + 12, c);
    t[15] = 1.0f;
    mat_rows(out, m, t);
}

/* Keeps only the part of the angular velocity `w` about the free axis `axis` and removes the
 * velocity `v` along it (w of the results from the axis, as in the original: `all` scales the
 * four components, else xyz with the axis's w). */
static void hinge(float *w, float *v, const float *axis, int all)
{
    float t[4];

    if (all) {
        vscale(w, axis, dot3(w, axis));
        vscale(t, axis, dot3(v, axis));
    } else {
        vscale3(w, axis, dot3(w, axis));
        vscale3(t, axis, dot3(v, axis));
    }
    vsub(v, v, t);
}

/* A rigid body object of rigid_body.c on the stack: state, box, material, shape class, +0x120
 * value (?), sound scale 0, cache flags 0. */
static void body_init(u8 *b, float *state, u8 *box, u32 material, u32 cls, float k)
{
    U32(b, 0x110) = PS2_ADDR(state);
    U32(b, 0x114) = PS2_ADDR(box);
    U32(b, 0x118) = material;
    U32(b, 0x11C) = cls;
    F32(b, 0x120) = k;
    U32(b, 0x124) = 0;
    U32(b, 0x12C) = 0;
}

/* The shape class's deepest-point function (+0xC) of body `b` along plane `pl`. */
static float body_deepest(u8 *b, float *pl, float *out)
{
    u8 *cls = (u8 *)PS2_PTR(U32(b, 0x11C));

    return ((float (*)(u8 *, float *, float *))PS2_FUNC(U32(cls, 0xC)))(b, pl, out);
}

/* The object's part records (second id). */
static u8 *object_parts(u8 *obj, u32 *id2)
{
    *id2 = func_001FF120(*(u16 *)(obj + 0x54)) & 0xFFFF;
    return func_001FF140(*id2);
}

/* 0x002DCFA0, 0x144 bytes. Draw function of the tipping classes: each part still attached
 * (record +0x44 mask) with its part matrix (0x002DC650) moved by its offset, times the record's
 * matrix, strength +0x40. */
void func_002DCFA0(u8 *o)
{
    u8 *rec = (u8 *)PS2_PTR(U32(o, 0x10));
    u32 objp = U32(o, 0x14);
    u8 *obj = (u8 *)PS2_PTR(objp);
    u32 mask = U32(rec, 0x44), id2, n, i;
    u8 *part = object_parts(obj, &id2);
    float m[16];

    n = *(u16 *)(part + 4);
    part += 0x30;
    for (i = 0; i < n; i++) {
        if ((mask & (1u << i)) != 0) {
            func_002DC650(part, func_00245DB0(objp, i) & 0xFF, m);
            m[12] += F32(part, 0x10);
            m[13] += F32(part, 0x14);
            m[14] += F32(part, 0x18);
            mat_rows(m, (float *)rec, m);
            func_001FD4B0(F32(rec, 0x40), objp, *(u16 *)part, PS2_ADDR(m));
        }
        part = func_001FF230(part);
    }
}

/* 0x002DD130, 0x778 bytes. Start function of class 0x004428E0: the object hit from a[5]
 * towards a[6] tips over as a rigid body. Takes a record (free list 0x0045D608, next +0xDC);
 * the box's long side picks the hinge axis (kept at +0xD4), the pivot sits on the ground below
 * the centre (minus a[3]); a push a[2] along the other side axis at the centre. Parts close to
 * the hit (squared distance under a[4]) fly off at once as pieces with a push a[1] along the
 * hit; the others stay attached (+0x44). a[0] points to {params, time limit}; params =
 * {+0x120 value, ?, material, shape class}. Returns the record or 0. */
int func_002DD130(u8 *o, int arg)
{
    u32 *a = (u32 *)PS2_PTR(arg);
    u32 r = *(u32 *)PS2_PTR(0x0045D608);
    u32 objp, id, id2, n, i, mask, piece;
    u32 blk[2];
    u8 *rec, *obj, *kind, *parts, *part, *axis, *side, *b, *prm;
    float body[BODY_SIZE / 4];
    float size[4], c[4], rv[4], q[4], t[4], dir[4], push[4], kick[4];
    float m[16], st[16], pq[4], half[4], loc[4];
    float *from, *to, h;

    if (r != 0)
        *(u32 *)PS2_PTR(0x0045D608) = U32(PS2_PTR(r), 0xDC);
    if (r == 0)
        return 0;
    from = (float *)PS2_PTR(a[5]);
    to = (float *)PS2_PTR(a[6]);
    rec = (u8 *)PS2_PTR(r);
    b = (u8 *)body;
    objp = U32(o, 0x14);
    obj = (u8 *)PS2_PTR(objp);
    id = *(u16 *)(obj + 0x54);
    id2 = func_001FF120(id) & 0xFFFF;
    blk[0] = 0;
    blk[1] = 0;
    blk[0] = *(u32 *)PS2_PTR(a[0]);
    prm = (u8 *)PS2_PTR(blk[0]);
    kind = func_001FF140(id);
    parts = func_001FF140(id2);

    vsub(size, VEC(kind, 0x20), VEC(kind, 0x10));
    if (size[0] < size[2]) {
        axis = obj + 0x20;
        side = obj;
    } else {
        axis = obj;
        side = obj + 0x20;
    }
    U32(rec, 0xD4) = PS2_ADDR(axis);

    /* centre, pivot on the ground below it, start state */
    midpoint(VEC(rec, 0x50), VEC(kind, 0x10), VEC(kind, 0x20));
    mat_vec(c, (float *)obj, VEC(rec, 0x50));
    vcopy(VEC(rec, 0x60), ZERO);
    h = func_001F2B70((u8 *)c);
    F32(rec, 0x64) = h - c[1] - *(float *)&a[3];
    mat_vec(VEC(rec, 0x60), (float *)obj, VEC(rec, 0x60));
    vadd(VEC(rec, 0x70), VEC(rec, 0x60), VEC(rec, 0x50));
    F32(rec, 0x6C) = 1.0f;
    mat_vec(VEC(rec, 0x80), (float *)obj, VEC(rec, 0x70));
    vscale(rv, (float *)PS2_PTR(SPAD_UP), F32(obj, 0x50));
    func_002BA300(q, rv);
    vcopy(VEC(rec, 0x90), c);
    vcopy(VEC(rec, 0xA0), q);
    vcopy(VEC(rec, 0xB0), ZERO);
    vcopy(VEC(rec, 0xC0), ZERO);

    /* hit direction and the pushes */
    vsub(t, to, from);
    normalize3(dir, t);
    vscale3(kick, dir, *(float *)&a[1]);
    if (dot3(dir, (float *)side) < 0.0f)
        vscale3(push, (float *)side, -*(float *)&a[2]);
    else
        vscale3(push, (float *)side, *(float *)&a[2]);

    body_init(b, VEC(rec, 0x90), kind + 0x10, U32(prm, 8), U32(prm, 0xC), F32(prm, 0));
    func_002BA140(body, body + 16, VEC(rec, 0xA0));
    vsub(loc, to, VEC(rec, 0x50));
    func_002BB270(b, ZERO, push);
    hinge(VEC(rec, 0xC0), VEC(rec, 0xB0), (float *)axis, 0);
    func_002BB1C0(b, VEC(rec, 0x60));

    /* parts near the hit fly off */
    mask = 0;
    n = *(u16 *)(parts + 4);
    part = parts + 0x30;
    for (i = 0; i < n; i++) {
        u8 *pk = func_00207DC0(*(u16 *)part);

        if (pk != 0) {
            int k = func_00245DB0(objp, i) & 0xFF;

            vsub(half, VEC(pk, 0x10), (float *)pk);
            vscale(half, half, 0.5f);
            func_002DC650(part, k, m);
            func_002BA3E0(pq, m);
            vadd(t, VEC(part, 0x10), m + 12);
            t[3] = 1.0f;
            mat_vec(st, (float *)obj, t);
            vsub(loc, to, st);
            func_002B9F40(st + 4, q, pq);
            U32(b, 0x110) = PS2_ADDR(st);
            U32(b, 0x114) = PS2_ADDR(pk);
            U32(b, 0x12C) = 0;
            func_002BA140(body, body + 16, st + 4);
            mat_vec(loc, body + 16, loc);
            if (func_002BB7E0(half, loc) < *(float *)&a[4]) {
                blk[1] = PS2_ADDR(part);
                piece = func_002456C0(objp, PIECE_CLASS, PS2_ADDR(blk));
                if (piece != 0) {
                    vcopy(st + 8, ZERO);
                    vcopy(st + 12, ZERO);
                    body_deepest(b, dir, loc);
                    func_002BB270(b, loc, kick);
                    func_00118AC0((u32 *)((u8 *)PS2_PTR(piece) + 0x10), (u8 *)st, 0x40);
                }
            } else {
                mask |= 1u << i;
            }
        }
        part = func_001FF230(part);
    }

    F32(rec, 0xD0) = 0.0f;
    F32(rec, 0x40) = 0.8f;
    U32(rec, 0x44) = mask;
    U32(rec, 0xD8) = a[0];
    func_002BB490(rec + 0x90, rec);
    recentre((float *)rec, (float *)rec, VEC(rec, 0x50));
    return r;
}

/* Throws the attached parts (+0x44) of a tipping record as pieces: each at its place in the
 * record's matrix, with the body's point velocity, no spin, turned by the body's quaternion.
 * `st` is the body state inside the record. Then the object's break effects (0x00246470,
 * 0x00246570) at the record's translation. */
static void throw_parts(u8 *rec, float *st, u32 objp, u32 blk0)
{
    u8 *obj = (u8 *)PS2_PTR(objp);
    u32 mask = U32(rec, 0x44), id2, n, i, piece;
    u32 blk[2];
    u8 *part = object_parts(obj, &id2);
    float m[16], pq[4], p[4];

    blk[0] = blk0;
    blk[1] = 0;
    n = *(u16 *)(part + 4);
    part += 0x30;
    for (i = 0; i < n; i++) {
        if ((mask & (1u << i)) != 0) {
            blk[1] = PS2_ADDR(part);
            piece = func_002456C0(objp, PIECE_CLASS, PS2_ADDR(blk));
            if (piece != 0) {
                u8 *pc = (u8 *)PS2_PTR(piece);

                func_002DC650(part, func_00245DB0(objp, i) & 0xFF, m);
                func_002BA3E0(pq, m);
                vadd(p, VEC(part, 0x10), m + 12);
                p[3] = 0.0f;
                mat_vec(p, (float *)rec, p);
                func_002BA5A0(st, p, VEC(pc, 0x30));
                vcopy(VEC(pc, 0x40), ZERO);
                vadd(VEC(pc, 0x10), VEC(rec, 0x30), p);
                func_002B9F40(VEC(pc, 0x20), st + 4, pq);
            }
        }
        part = func_001FF230(part);
    }
    func_00246470(id2, PS2_ADDR(rec + 0x30));
    func_00246570(id2, PS2_ADDR(rec + 0x30));
}

/* 0x002DD8D0, 0x418 bytes. Update function of class 0x004428E0 (step `dt`): past the time limit
 * (record +0xD8 -> {params, limit}) the attached parts fly off (returns 1, done); before, the
 * body moves and touches the ground, the draw matrix follows, the spin stays about the hinge
 * axis, the body drifts halfway to the pivot's target and the pivot point is stopped. */
int func_002DD8D0(float dt, u8 *o)
{
    u8 *rec = (u8 *)PS2_PTR(U32(o, 0x10));
    u32 objp = U32(o, 0x14);
    u8 *obj = (u8 *)PS2_PTR(objp);
    u32 *lim = (u32 *)PS2_PTR(U32(rec, 0xD8));
    u32 id = *(u16 *)(obj + 0x54);
    u32 blk0;
    float t;

    blk0 = lim[0];
    t = F32(rec, 0xD0) + dt;
    F32(rec, 0xD0) = t;
    if (t <= *(float *)&lim[1]) {
        u8 *kind = func_001FF140(id);
        float *axis = (float *)PS2_PTR(U32(rec, 0xD4));
        u8 *prm = (u8 *)PS2_PTR(blk0);
        float body[BODY_SIZE / 4], m[16], p[4], d[4];
        u8 *b = (u8 *)body;

        body_init(b, VEC(rec, 0x90), kind + 0x10, U32(prm, 8), U32(prm, 0xC), F32(prm, 0));
        func_002BAE40(dt, b);
        func_002BAF70(dt, b);
        func_002BB490(rec + 0x90, (u8 *)m);
        recentre((float *)rec, m, VEC(rec, 0x50));
        hinge(VEC(rec, 0xC0), VEC(rec, 0xB0), axis, 1);
        mat_vec(p, m, VEC(rec, 0x60));
        vsub(d, VEC(rec, 0x80), p);
        d[0] *= 0.5f;
        d[1] *= 0.5f;
        d[2] *= 0.5f;
        vadd(VEC(rec, 0x90), VEC(rec, 0x90), d);
        func_002BB1C0(b, VEC(rec, 0x60));
        return 0;
    }
    throw_parts(rec, VEC(rec, 0x90), objp, blk0);
    return 1;
}

/* The VU0 inverse of a rotation + translation matrix: transposed 3 x 3 rows (w 0) and the
 * translation -(R^T t), w from the matrix. */
static void inverse_rt(float *out, const float *m)
{
    float t0 = m[12], t1 = m[13], t2 = m[14];
    int c;

    for (c = 0; c < 3; c++) {
        out[c * 4 + 0] = m[0 + c];
        out[c * 4 + 1] = m[4 + c];
        out[c * 4 + 2] = m[8 + c];
        out[c * 4 + 3] = 0.0f;
    }
    for (c = 0; c < 3; c++)
        out[12 + c] = 0.0f - (out[c] * t0 + out[4 + c] * t1 + out[8 + c] * t2);
    out[15] = m[15];
}

/* 0x002DDD30, 0x880 bytes. Start function of class 0x00442910: the object hit at a[1] from a[0]
 * falls over away from the hit. Takes a record (free list 0x0045D604, next +0xBC); the hit side
 * (the box face nearest the hit in object space) gives the pivot edge on the ground and the
 * hinge axis (+0xB4); body parameters from 0x00442930. Parts in front of the object's centre
 * plane (within 100) and above a[0]'s height fly off as pieces pushed 25000 along the
 * horizontal hit direction at their deepest point; the others stay attached (+0x44). Returns
 * the record or 0. */
int func_002DDD30(u8 *o, int arg)
{
    u32 *a = (u32 *)PS2_PTR(arg);
    u32 r = *(u32 *)PS2_PTR(0x0045D604);
    u32 objp, id, id2, n, i, mask, piece;
    u32 blk[2];
    u8 *rec, *obj, *kind, *parts, *part, *axis, *b;
    float body[BODY_SIZE / 4];
    float inv[16], loc[4], pv[4], wp[4], c[4], dir[4], rv[4], q[4], d[4], hit[4], kick[4];
    float none[4], t[4], m[16], pq[4], p[4];
    float *p0, *p1, front;

    if (r != 0)
        *(u32 *)PS2_PTR(0x0045D604) = U32(PS2_PTR(r), 0xBC);
    if (r == 0)
        return 0;
    p1 = (float *)PS2_PTR(a[1]);
    p0 = (float *)PS2_PTR(a[0]);
    rec = (u8 *)PS2_PTR(r);
    b = (u8 *)body;
    objp = U32(o, 0x14);
    obj = (u8 *)PS2_PTR(objp);
    id = *(u16 *)(obj + 0x54);
    id2 = func_001FF120(id) & 0xFFFF;
    blk[0] = *(u32 *)PS2_PTR(0x0045CF70);
    blk[1] = *(u32 *)PS2_PTR(0x0045CF74);
    kind = func_001FF140(id);
    parts = func_001FF140(id2);

    midpoint(VEC(rec, 0x50), VEC(kind, 0x10), VEC(kind, 0x20));

    /* the hit point in box-centre space */
    inverse_rt(inv, (float *)obj);
    vsub(inv + 12, inv + 12, VEC(rec, 0x50));
    inv[15] = 1.0f;
    mat_vec(loc, inv, p1);

    /* pivot on the box face nearest the hit, at the centre's height */
    vcopy(pv, (float *)PS2_PTR(SPAD_UNIT_W));
    pv[1] = F32(rec, 0x54);
    if (fabsf(loc[0]) < fabsf(loc[2])) {
        pv[0] = F32(rec, 0x50);
        axis = obj;
        if (loc[2] <= 0.0f) {
            pv[2] = F32(kind, 0x28);
            vscale(dir, VEC(obj, 0x20), -1.0f);
        } else {
            pv[2] = F32(kind, 0x18);
            vcopy(dir, VEC(obj, 0x20));
        }
    } else {
        pv[2] = F32(rec, 0x58);
        axis = obj + 0x20;
        if (loc[0] <= 0.0f) {
            pv[0] = F32(kind, 0x20);
            vscale(dir, (float *)obj, -1.0f);
        } else {
            pv[0] = F32(kind, 0x10);
            vcopy(dir, (float *)obj);
        }
    }
    U32(rec, 0xB4) = PS2_ADDR(axis);
    mat_vec(wp, (float *)obj, pv);
    pv[1] = pv[1] + (func_001F2B70((u8 *)wp) - wp[1]);
    vsub(VEC(rec, 0x60), pv, VEC(rec, 0x50));

    /* start state */
    mat_vec(c, (float *)obj, VEC(rec, 0x50));
    front = dot3(dir, c);
    vscale(rv, (float *)PS2_PTR(SPAD_UP), F32(obj, 0x50));
    func_002BA300(q, rv);
    vcopy(VEC(rec, 0x70), c);
    vcopy(VEC(rec, 0x80), q);
    vcopy(VEC(rec, 0x90), ZERO);
    vcopy(VEC(rec, 0xA0), ZERO);

    /* horizontal hit direction */
    vsub(d, p0, p1);
    d[1] = 0.0f;
    normalize3(hit, d);
    vscale3(kick, hit, 25000.0f);
    vscale3(none, dir, 0.0f);

    body_init(b, VEC(rec, 0x70), kind + 0x10, *(u32 *)PS2_PTR(0x00442938),
              *(u32 *)PS2_PTR(0x0044293C), *(float *)PS2_PTR(0x00442930));
    func_002BA140(body, body + 16, VEC(rec, 0x80));
    vsub(t, p0, VEC(rec, 0x50));
    func_002BB270(b, ZERO, none);
    hinge(VEC(rec, 0xA0), VEC(rec, 0x90), (float *)axis, 0);
    mat_vec(t, body, VEC(rec, 0x60));
    func_002BB1C0(b, t);

    /* parts in front fly off */
    mask = 0;
    n = *(u16 *)(parts + 4);
    part = parts + 0x30;
    for (i = 0; i < n; i++) {
        u8 *pk = func_00207DC0(*(u16 *)part);

        if (pk != 0) {
            float hgt = F32(pk, 0x14) - F32(pk, 4);
            int k = func_00245DB0(objp, i) & 0xFF;

            func_002DC650(part, k, m);
            vadd(p, VEC(part, 0x10), m + 12);
            p[3] = 1.0f;
            mat_vec(p, (float *)obj, p);
            if (dot3(dir, p) < front - 100.0f || 0.0f + p[1] + 0.5f * hgt < p0[1]) {
                mask |= 1u << i;
            } else {
                blk[1] = PS2_ADDR(part);
                piece = func_002456C0(objp, PIECE_CLASS, PS2_ADDR(blk));
                if (piece != 0) {
                    u8 *pc = (u8 *)PS2_PTR(piece);

                    func_002BA3E0(pq, m);
                    vcopy(VEC(pc, 0x10), p);
                    func_002B9F40(VEC(pc, 0x20), q, pq);
                    vcopy(VEC(pc, 0x30), ZERO);
                    vcopy(VEC(pc, 0x40), ZERO);
                    U32(b, 0x110) = PS2_ADDR(pc + 0x10);
                    U32(b, 0x114) = PS2_ADDR(pk);
                    U32(b, 0x12C) = 0;
                    func_002BA140(body, body + 16, VEC(pc, 0x20));
                    vsub(t, p0, VEC(pc, 0x10));
                    body_deepest(b, hit, t);
                    func_002BB270(b, t, kick);
                }
            }
        }
        part = func_001FF230(part);
    }

    F32(rec, 0xB0) = 0.0f;
    F32(rec, 0x40) = 0.8f;
    U32(rec, 0x44) = mask;
    func_002BB490(rec + 0x70, rec);
    recentre((float *)rec, (float *)rec, VEC(rec, 0x50));
    return r;
}

/* 0x002DE5D0, 0x3B0 bytes. Update function of class 0x00442910 (step `dt`): after 0.95 the
 * attached parts fly off (returns 1, done); before, the body (parameters 0x00442930) moves and
 * touches the ground, the draw matrix follows, the spin stays about the hinge axis and the
 * pivot point is stopped. */
int func_002DE5D0(float dt, u8 *o)
{
    u8 *rec = (u8 *)PS2_PTR(U32(o, 0x10));
    u32 objp = U32(o, 0x14);
    u8 *obj = (u8 *)PS2_PTR(objp);
    u32 id = *(u16 *)(obj + 0x54);
    float t;

    t = F32(rec, 0xB0) + dt;
    F32(rec, 0xB0) = t;
    if (t <= 0.95f) {
        u8 *kind = func_001FF140(id);
        float *axis = (float *)PS2_PTR(U32(rec, 0xB4));
        float body[BODY_SIZE / 4], m[16], p[4];
        u8 *b = (u8 *)body;

        body_init(b, VEC(rec, 0x70), kind + 0x10, 0x00442900, 0x00442870,
                  *(float *)PS2_PTR(0x00442930));
        func_002BAE40(dt, b);
        func_002BAF70(dt, b);
        func_002BB490(rec + 0x70, (u8 *)m);
        recentre((float *)rec, m, VEC(rec, 0x50));
        hinge(VEC(rec, 0xA0), VEC(rec, 0x90), axis, 1);
        mat_vec(p, m, VEC(rec, 0x60));
        func_002BB1C0(b, p);
        return 0;
    }
    throw_parts(rec, VEC(rec, 0x70), objp, *(u32 *)PS2_PTR(0x0045CF78));
    return 1;
}

/* 0x002DEA00, 0x150 bytes. Update function of the bursting class (0x00442950): time +4 grows by
 * `dt`, a creak (sound 0x70A at the object) every quarter; from 2.3 the object is marked broken
 * (+0x69 bits 0-2), bursts (0x002DED90, kind 0x7D) with its break effect at the box centre, and
 * the function returns 1 (done). */
int func_002DEA00(float dt, u8 *o)
{
    u8 *rec = (u8 *)PS2_PTR(U32(o, 0x10));
    float old = F32(rec, 4), t = old + dt;
    u8 *obj, *kind;
    u32 id, id2;
    float c[4];

    F32(rec, 4) = t;
    if ((int)(old * 4.0f) != (int)(t * 4.0f))
        func_002A6910(0x70A, 0, (u8 *)PS2_PTR(U32(o, 0x14)) + 0x40);
    if (t < 2.3f)
        return 0;
    obj = (u8 *)PS2_PTR(U32(o, 0x14));
    id = *(u16 *)(obj + 0x54);
    id2 = func_001FF120(id) & 0xFFFF;
    kind = func_001FF140(id);
    obj[0x69] |= 7;
    func_002DED90(obj, 0x7D);
    midpoint(c, VEC(kind, 0x20), VEC(kind, 0x10));
    mat_vec(c, (float *)obj, c);
    func_00246570(id2, PS2_ADDR(c));
    return 1;
}

/* 0x002DEB50, 0x1FC bytes. Draw function of the bursting class: between times 1 and 2 the
 * object shakes sideways (across the view of the camera at 0x0045D2C0 + 0x1C0) by twice the
 * sine of a fast angle, the matrix translation moved for the draw only; else drawn plainly. */
void func_002DEB50(u8 *o)
{
    float t = F32(PS2_PTR(U32(o, 0x10)), 4);
    u8 *obj = (u8 *)PS2_PTR(U32(o, 0x14));
    float *up = (float *)PS2_PTR(SPAD_UP);
    float *eye, d[4], side[4], saved[16], ang, k;
    int i;

    if (!(1.0f <= t) || !(t < 2.0f)) {
        func_001FF450(1.0f, obj);
        return;
    }
    ang = (t - 1.0f) * 81.68141f;
    k = (float)(int)(ang / 6.2831855f + 0.5f);
    ang = (0.0f + ang) - 6.2831855f * k;
    if (ang < -3.1415927f)
        ang = -3.1415927f;
    if (ang > 3.1415927f)
        ang = 3.1415927f;

    eye = (float *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x1C0);
    vsub(d, eye, VEC(obj, 0x40));
    normalize3(d, d);
    side[0] = up[1] * d[2] - d[1] * up[2];
    side[1] = up[2] * d[0] - d[2] * up[0];
    side[2] = up[0] * d[1] - d[0] * up[1];
    side[3] = 0.0f;
    vscale(side, side, vu0_sin(ang) * 2.0f);

    for (i = 0; i < 16; i++)
        saved[i] = F32(obj, i * 4);
    F32(obj, 0x30) += side[0];
    F32(obj, 0x34) += side[1];
    F32(obj, 0x38) += side[2];
    func_001FF450(1.0f, obj);
    for (i = 0; i < 16; i++)
        F32(obj, i * 4) = saved[i];
}

/* 0x002DED90, 0x280 bytes. Bursts map object `obj`: a projectile of kind `k` (table at
 * 0x0045D2FC + 0x10, 0x48 bytes each) from its position along (0, 0, 1)?, and every part flies
 * off as a piece from its place, outwards from the object's position at speed 1800 (none when
 * it sits on it), turned by the object's yaw. */
void func_002DED90(u8 *obj, int k)
{
    u32 blk[2], id, id2, n, piece;
    u8 *parts, *part, *kinds, *bl;
    float rv[4], q[4], d[4], l;

    blk[0] = *(u32 *)PS2_PTR(0x0045CF80);
    blk[1] = *(u32 *)PS2_PTR(0x0045CF84);
    id = *(u16 *)(obj + 0x54);
    func_001FF140(id);
    id2 = func_001FF120(id) & 0xFFFF;
    parts = func_001FF140(id2);
    kinds = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2FC) + 0x10 + k * 0x48);
    bl = func_00177ED0();
    vscale(rv, (float *)PS2_PTR(SPAD_UP), F32(obj, 0x50));
    func_002BA300(q, rv);
    if (bl != 0)
        func_001ACA70(bl, kinds, VEC(obj, 0x40), (float *)PS2_PTR(0x70000020), 0);

    n = *(u16 *)(parts + 4);
    part = parts + 0x30;
    while (n != 0) {
        blk[1] = PS2_ADDR(part);
        piece = func_002456C0(PS2_ADDR(obj), PIECE_CLASS, PS2_ADDR(blk));
        if (piece != 0) {
            u8 *pc = (u8 *)PS2_PTR(piece);

            mat_vec(VEC(pc, 0x10), (float *)obj, VEC(part, 0x10));
            vsub(d, VEC(pc, 0x10), VEC(obj, 0x40));
            l = SW2E_NZ(sqrtf(dot3(d, d)));
            if (fabsf(l) < 0.0001f)
                vcopy(VEC(pc, 0x30), ZERO);
            else
                vscale(VEC(pc, 0x30), d, 1800.0f / l);
            vcopy(VEC(pc, 0x20), q);
            vcopy(VEC(pc, 0x40), ZERO);
        }
        part = func_001FF230(part);
        n--;
    }
}

/* 0x002DF010, 0x78 bytes. Swing angle at time `t`: asin(t * (a + b t / 2)) with a, b at
 * 0x004429F0 / 0x004429F4 (VU0 angle of (x, sqrt(1 - x^2))). */
float func_002DF010(float t)
{
    float x = t * ((0.0f + *(float *)PS2_PTR(0x004429F0)) + 0.5f * *(float *)PS2_PTR(0x004429F4) * t);

    return vu0_angle(x, sqrtf(1.0f - x * x));
}

/* 0x002DF090, 0x68 bytes. Its rate: asin(a + b t). */
float func_002DF090(float t)
{
    float x = (0.0f + *(float *)PS2_PTR(0x004429F0)) + *(float *)PS2_PTR(0x004429F4) * t;

    return vu0_angle(x, sqrtf(1.0f - x * x));
}

/* 0x002DF100, 0x114 bytes. Start function of class 0x00442990 (one at a time: the record at
 * 0x0045CF88 is taken and cleared): the record holds the object's matrix (+0x00), the first
 * part's matrix in world space (+0x50, part +0x94), a start value -0x004429FC (+0x90), all parts
 * but the first attached (+0x44 = -2) and strength 1 (+0x40). Returns the record or 0. */
int func_002DF100(u8 *o)
{
    u32 r = *(u32 *)PS2_PTR(0x0045CF88);
    u8 *rec, *obj, *part;
    float *pm;
    u32 id2;
    int i;

    if (r != 0)
        *(u32 *)PS2_PTR(0x0045CF88) = 0;
    if (r == 0)
        return 0;
    rec = (u8 *)PS2_PTR(r);
    obj = (u8 *)PS2_PTR(U32(o, 0x14));
    part = object_parts(obj, &id2) + 0x30;
    U32(rec, 0x94) = PS2_ADDR(part);
    pm = VEC(rec, 0x50);
    for (i = 0; i < 16; i++)
        pm[i] = ((float *)PS2_PTR(SPAD_IDENTITY))[i];
    pm[12] += F32(part, 0x10);
    pm[13] += F32(part, 0x14);
    pm[14] += F32(part, 0x18);
    mat_rows(pm, (float *)obj, pm);
    for (i = 0; i < 16; i++)
        F32(rec, i * 4) = F32(obj, i * 4);
    F32(rec, 0x90) = -*(float *)PS2_PTR(0x004429FC);
    U32(rec, 0x44) = 0xFFFFFFFE;
    F32(rec, 0x40) = 1.0f;
    return r;
}
