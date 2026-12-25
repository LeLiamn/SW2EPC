/*
 * map_obj_debris.c - effect spawners of breaking map objects (0x002DF230-0x002E1810): a falling
 * piece turned about a hinge, debris and splinters thrown from a model's nodes, a spark spawner,
 * the wall pushes around a broken object's box and the end test of a unit's push.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The object `o` these handlers get (effect class tables at 0x00442990, 0x00442BA4, 0x00442C4C,
 * 0x00442C8C): +0x00 its matrix (rows, row 3 = position), +0x50 a scale, +0x54 its model id.
 * func_001FF140(id) gives the model's node table (+0x04 node count, +0x10 / +0x20 the bounding
 * box corners, nodes from +0x30, next node func_001FF230); func_002456C0(owner, class, params)
 * starts a child effect of `class` and returns its PS2 address (0 = none).
 */

#define SW2E_FILE_MAP_OBJ_DEBRIS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define W32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define H16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define FP(o, off) ((float *)((u8 *)(o) + (off)))

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))    /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)
/* A random value in [-1, 1] in steps of 1/180. */
#define RAND_SIGNED() ((float)(RANDOM() % 0x169) / 360.0f * 2.0f - 1.0f)

#define UNIT ((float *)PS2_PTR(0x70000000))         /* (scratchpad) the unit matrix */
#define ZERO4 ((float *)PS2_PTR(0x700000C0))        /* (scratchpad) the zero vector */
#define HINGE ((float *)PS2_PTR(0x004429D0))        /* (550, 0, 0, 1): the hinge point? */
#define HINGE_AXIS ((float *)PS2_PTR(0x004429E0))   /* (0, 0, 1, 0) */

#define g_0045CF90 (*(u32 *)PS2_PTR(0x0045CF90))    /* (gp) child effect parameter words */
#define g_0045CF98 (*(u32 *)PS2_PTR(0x0045CF98))
#define g_0045CF9C (*(u32 *)PS2_PTR(0x0045CF9C))
#define g_0045CFA0 (*(u32 *)PS2_PTR(0x0045CFA0))
#define g_0045CFA4 (*(u32 *)PS2_PTR(0x0045CFA4))
#define g_0045CFA8 (*(u32 *)PS2_PTR(0x0045CFA8))
#define g_0045CFAC (*(u32 *)PS2_PTR(0x0045CFAC))
#define g_0045CF94 (*(u32 *)PS2_PTR(0x0045CF94))

float sqrtf(float x);
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* VU0 micro subroutine 0x70 */

/* Callees not decompiled yet (float in f12, result in f0). */
float func_002DF010(float t);
float func_002DF090(float t);

/* ---- small vector helpers (VU0 macro code in the original) ---- */

static void copy4(float *d, const float *s)
{
    int i;

    for (i = 0; i < 4; i++)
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

    for (i = 0; i < 16; i++)
        mm[i] = m[i];
    for (i = 0; i < 4; i++)
        mv(t + i * 4, mm, a + i * 4);
    for (i = 0; i < 16; i++)
        out[i] = t[i];
}

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* 1 / l as the VU0 divides (a division by zero gives the largest float). */
static float vu_inv(float l)
{
    return l != 0.0f ? 1.0f / l : 3.4028235e38f;
}

/* v = v / |v| over x, y, z; w = 0. */
static void normalize3(float *v)
{
    float k = vu_inv(sqrtf(dot3(v, v)));

    v[0] *= k;
    v[1] *= k;
    v[2] *= k;
    v[3] = 0.0f;
}

static float absf(float x)
{
    return x < 0.0f ? -x : x;
}

/* ---- the handlers ---- */

/* 0x002DF230, 0x434 bytes. Per-frame step of a hinged falling piece: its time a+0x90 runs on by
 * `dt`; while it is not negative, the piece's matrix (a+0x00) is rebuilt as a turn about the
 * hinge 0x004429D0 by the angle func_002DF010(time) then through the owner's matrix, a second
 * matrix a+0x50 copies the owner's rotation with the position of the hinge node a+0x94. Once the
 * time reaches 2.2 (0x004429F8) one splinter (class 0x004428C0) is started per model node and 1 is
 * returned (0 before). `o`: +0x10 the piece state `a`, +0x14 the owner object. */
int func_002DF230(float dt, u8 *o)
{
    u8 *a = (u8 *)PS2_PTR(W32(o, 0x10));
    u8 *b = (u8 *)PS2_PTR(W32(o, 0x14));
    float *ma = FP(a, 0);
    float t, s, v[4], d[4], m[16], rot0[4], rot1[4], rot2[4];
    u32 prm[2], q;
    u8 *node, *p;
    u32 n;
    int i;

    t = F32(a, 0x90) + dt;
    F32(a, 0x90) = t;
    if (t < 0.0f)
        return 0;

    /* a = a move by -hinge ... */
    for (i = 0; i < 12; i++)
        ma[i] = UNIT[i];
    for (i = 0; i < 3; i++)
        ma[12 + i] = UNIT[12 + i] + HINGE[i] * -1.0f;
    ma[15] = UNIT[15];
    /* ... a turn by the time's angle about the hinge axis ... */
    s = func_002DF010(F32(a, 0x90));
    for (i = 0; i < 4; i++)
        v[i] = HINGE_AXIS[i] * s;
    func_002BA300(rot0, v);
    func_002B9FF0(m, rot0);
    mat_mul(ma, ma, m);
    /* ... the move back, then the owner's matrix */
    for (i = 0; i < 3; i++)
        ma[12 + i] += HINGE[i];
    mat_mul(ma, ma, FP(b, 0));

    /* a+0x50: the owner's rotation, placed at the hinge node seen through the piece */
    for (i = 0; i < 16; i++)
        W32(a, 0x50 + i * 4) = W32(b, i * 4);
    copy4(FP(a, 0x80), UNIT + 12);
    mv(v, ma, FP(PS2_PTR(W32(a, 0x94)), 0x10));
    for (i = 0; i < 3; i++)
        F32(a, 0x80 + i * 4) += v[i];

    if (F32(a, 0x90) < *(float *)PS2_PTR(0x004429F8))
        return 0;

    /* the piece breaks: one splinter per node */
    prm[0] = g_0045CF90;
    prm[1] = g_0045CF94;
    node = func_001FF140(func_001FF120(H16(b, 0x54)) & 0xFFFF);
    n = H16(node, 4);
    node += 0x30;
    for (i = 0; i < 4; i++)
        v[i] = UNIT[4 + i] * F32(b, 0x50);
    func_002BA300(rot1, v);
    func_002B9F40(rot2, rot1, rot0);
    while (n-- != 0) {
        prm[1] = PS2_ADDR(node);
        q = (u32)func_002456C0((int)PS2_ADDR(b), 0x004428C0, (int)PS2_ADDR(prm));
        if (q != 0) {
            p = (u8 *)PS2_PTR(q);
            mv(FP(p, 0x10), ma, FP(node, 0x10));
            copy4(FP(p, 0x20), PS2_ADDR(node) == W32(a, 0x94) ? rot1 : rot2);
            /* (the original also puts the node through the piece's matrix with w = 0 and drops
             * the result) */
            for (i = 0; i < 4; i++)
                d[i] = F32(node, 0x10 + i * 4) - HINGE[i];
            /* spin = (node - hinge) x axis, scaled by func_002DF090(time) */
            F32(p, 0x30) = d[1] * HINGE_AXIS[2] - HINGE_AXIS[1] * d[2];
            F32(p, 0x34) = d[2] * HINGE_AXIS[0] - HINGE_AXIS[2] * d[0];
            F32(p, 0x38) = d[0] * HINGE_AXIS[1] - HINGE_AXIS[0] * d[1];
            F32(p, 0x3C) = 0.0f;
            s = func_002DF090(F32(a, 0x90));
            for (i = 0; i < 3; i++)
                F32(p, 0x30 + i * 4) *= s;
            copy4(FP(p, 0x40), ZERO4);
        }
        node = func_001FF230(node);
    }
    return 1;
}

/* 0x002DF7C0, 0x71C bytes. Throws debris (class 0x00442880) from every node of model `id` at the
 * object `obj` (PS2 address), away from the point `target` (PS2 address of a vector): each piece
 * gets the node's place, a random spin, a speed along the horizontal way from the target to the
 * object's box centre spread sideways (parameters `cls`, a PS2 address: +0x14 spin, +0x20 side
 * spread, +0x24 random side, +0x28 speed, +0x2C lift, +0x30 turn) and turns about two random
 * axes. Below level 0x28 (func_001FF100(id, 7) - 1) the pieces' +0x10 is cleared. */
void func_002DF7C0(u32 cls, u32 obj, u32 target, u32 id)
{
    u8 *prm_c = (u8 *)PS2_PTR(cls);
    u8 *o = (u8 *)PS2_PTR(obj);
    float *tgt = (float *)PS2_PTR(target);
    u32 prm[2];
    u32 lvl, n, i, q;
    int level, c;
    u8 *box, *node, *p;
    float scale, ext[4], mid[4], dir[4], side[4], r[4], e[4], u[4], w[4], v[4];
    float k, d1, d2;
    float *pa = &r[0], *pb = &r[1];      /* (stale stack slots in the original for other kinds) */

    prm[0] = 0;
    prm[1] = 0;
    prm[0] = cls;
    lvl = func_001FF100(id, 7) & 0xFF;
    level = lvl == 0 ? 0x28 : (int)lvl - 1;
    box = func_001FF140(H16(o, 0x54));
    node = func_001FF140(id);
    scale = F32(o, 0x50);

    /* the object's box size and its centre in the world */
    for (c = 0; c < 4; c++) {
        ext[c] = F32(box, 0x20 + c * 4) - F32(box, 0x10 + c * 4);
        mid[c] = F32(box, 0x20 + c * 4) * 0.5f + F32(box, 0x10 + c * 4) * (1.0f - 0.5f);
    }
    mv(mid, FP(o, 0), mid);
    /* the horizontal way from the target to it, and the side way */
    for (c = 0; c < 4; c++)
        dir[c] = mid[c] - tgt[c];
    dir[1] = 0.0f;
    normalize3(dir);
    side[0] = UNIT[5] * dir[2] - dir[1] * UNIT[6];
    side[1] = UNIT[6] * dir[0] - dir[2] * UNIT[4];
    side[2] = UNIT[4] * dir[1] - dir[0] * UNIT[5];
    side[3] = 0.0f;
    normalize3(side);

    n = H16(node, 4);
    node += 0x30;
    for (i = 0; i < n; i++) {
        prm[1] = PS2_ADDR(node);
        q = (u32)func_002456C0((int)obj, 0x00442880, (int)PS2_ADDR(prm));
        if (q != 0) {
            p = (u8 *)PS2_PTR(q);
            mv(FP(p, 0x20), FP(o, 0), FP(node, 0x10));
            for (c = 0; c < 4; c++)
                F32(p, 0x30 + c * 4) = UNIT[4 + c] * scale;
            /* random spin */
            r[0] = RAND_SIGNED();
            r[1] = RAND_SIGNED();
            r[2] = RAND_SIGNED();
            r[3] = 0.0f;
            for (c = 0; c < 4; c++)
                F32(p, 0x40 + c * 4) = r[c] * F32(prm_c, 0x14);
            F32(p, 0x44) -= F32(prm_c, 0x2C);
            /* the speed: away from the target, spread by the piece's side offset */
            for (c = 0; c < 4; c++)
                e[c] = F32(p, 0x20 + c * 4) - F32(o, 0x30 + c * 4);
            k = func_002DBAF0(-F32(prm_c, 0x24), F32(prm_c, 0x24));
            for (c = 0; c < 4; c++)
                u[c] = side[c] * k;
            d1 = dot3(e, side);
            d2 = dot3(ext, side);
            k = 2.0f * F32(prm_c, 0x20) * d1 / absf(d2);
            for (c = 0; c < 4; c++)
                w[c] = side[c] * k;
            for (c = 0; c < 4; c++)
                v[c] = dir[c] + u[c] + w[c];
            normalize3(v);
            for (c = 0; c < 3; c++)
                r[c] = v[c] * F32(prm_c, 0x28);
            r[3] = v[3];
            for (c = 0; c < 4; c++)
                F32(p, 0x40 + c * 4) += r[c];
            F32(p, 0x30) = 0.0f;
            F32(p, 0x34) = scale;
            F32(p, 0x38) = 0.0f;
            F32(p, 0x3C) = 0.0f;
            /* the turn: two random axes chosen by the piece's kind (+6) */
            copy4(r, ZERO4);
            if (p[6] == 1) {
                pa = &r[2];
                pb = &r[1];
            } else if (p[6] == 0) {
                pa = &r[0];
                pb = &r[1];
            }
            *pa = RAND_SIGNED();
            *pb = RAND_SIGNED();
            for (c = 0; c < 4; c++)
                F32(p, 0x50 + c * 4) = r[c] * F32(prm_c, 0x30);
            if (level < 0x28)
                F32(p, 0x10) = 0.0f;
        }
        node = func_001FF230(node);
    }
}

/* 0x002E0080, 0x4B8 bytes. Throws debris (class 0x00442880, parameters 0x0045CF98) from the
 * nodes of the broken model of `o` (func_001FF120 of its id): node places through o's matrix,
 * a random spin (x 4 * 0x00442BC4) with a 300 lift and turns of 1800 about two random axes. */
void func_002E0080(u8 *o)
{
    u32 prm[2];
    u32 id, lvl, n, i, q;
    int level, c;
    u8 *node, *p;
    float scale, r[4];
    float *pa = &r[0], *pb = &r[1];      /* (stale stack slots in the original for other kinds) */

    prm[0] = g_0045CF98;
    prm[1] = g_0045CF9C;
    id = H16(o, 0x54);
    lvl = func_001FF100(id, 7) & 0xFF;
    level = lvl == 0 ? 0x28 : (int)lvl - 1;
    func_001FF140(id);                   /* (result not used) */
    node = func_001FF140(func_001FF120(id) & 0xFFFF);
    n = H16(node, 4);
    scale = F32(o, 0x50);
    node += 0x30;
    for (i = 0; i < n; i++) {
        prm[1] = PS2_ADDR(node);
        q = (u32)func_002456C0((int)PS2_ADDR(o), 0x00442880, (int)PS2_ADDR(prm));
        if (q != 0) {
            p = (u8 *)PS2_PTR(q);
            mv(FP(p, 0x20), FP(o, 0), FP(node, 0x10));
            for (c = 0; c < 4; c++)
                F32(p, 0x30 + c * 4) = UNIT[4 + c] * scale;
            r[0] = RAND_SIGNED();
            r[1] = RAND_SIGNED();
            r[2] = RAND_SIGNED();
            r[3] = 0.0f;
            for (c = 0; c < 4; c++)
                F32(p, 0x40 + c * 4) = r[c] * (4.0f * *(float *)PS2_PTR(0x00442BC4));
            F32(p, 0x44) -= 300.0f;
            F32(p, 0x30) = 0.0f;
            F32(p, 0x34) = scale;
            F32(p, 0x38) = 0.0f;
            F32(p, 0x3C) = 0.0f;
            copy4(r, ZERO4);
            if (p[6] == 1) {
                pa = &r[2];
                pb = &r[1];
            } else if (p[6] == 0) {
                pa = &r[0];
                pb = &r[1];
            }
            *pa = RAND_SIGNED();
            *pb = RAND_SIGNED();
            for (c = 0; c < 4; c++)
                F32(p, 0x50 + c * 4) = r[c] * 1800.0f;
            if (level < 0x28)
                F32(p, 0x10) = 0.0f;
        }
        node = func_001FF230(node);
    }
}

/* 0x002E05C0, 0x78 bytes, matching. Starts a spark effect (class 0x004428E0) from `o` with the parameter
 * block {0x00442BF0, 25000, 10000000, 50, 10000, place, arg}: the place is u+0x90 (a unit's
 * position?) or the zero vector when `u` is null. */
extern u8 g_00442BF0[], g_004428E0[];   /* the spark's parameter set and its effect class */

void func_002E05C0(u8 *o, u8 *u, u32 arg)
{
    struct {
        u32 cls;
        float a, b, c, d;
        u32 pos;
        u32 arg;
    } prm;

    prm.cls = PS2_ADDR(g_00442BF0);
    prm.a = 25000.0f;
    prm.b = 10000000.0f;
    prm.c = 50.0f;
    prm.d = 10000.0f;
    prm.pos = u == 0 ? 0x700000C0 : PS2_ADDR(u + 0x90);
    prm.arg = arg;
    func_002456C0((int)PS2_ADDR(o), (int)PS2_ADDR(g_004428E0), (int)PS2_ADDR(&prm));
}

/* 0x002E0720, 0x390 bytes. Splinters (class 0x004428C0, parameters 0x0045CFA0) from the nodes
 * of the broken model of `o`: each at its node's place, turned by o's scale about the up axis
 * (func_002BA300 into +0x20), thrown along that turn's z axis at 2000-3600 (every second one
 * backwards) with a 800 drop, and spinning at random angles (+0x40). */
void func_002E0720(u8 *o)
{
    u32 prm[2];
    u32 n, i, q;
    int c;
    u8 *node, *p;
    float scale, speed, v[4], m[16];

    prm[0] = g_0045CFA0;
    prm[1] = g_0045CFA4;
    node = func_001FF140(func_001FF120(H16(o, 0x54)) & 0xFFFF);
    n = H16(node, 4);
    scale = F32(o, 0x50);
    node += 0x30;
    for (i = 0; i < n; i++) {
        prm[1] = PS2_ADDR(node);
        q = (u32)func_002456C0((int)PS2_ADDR(o), 0x004428C0, (int)PS2_ADDR(prm));
        if (q != 0) {
            p = (u8 *)PS2_PTR(q);
            mv(FP(p, 0x10), FP(o, 0), FP(node, 0x10));
            for (c = 0; c < 4; c++)
                v[c] = UNIT[4 + c] * scale;
            func_002BA300(FP(p, 0x20), v);
            func_002B9FF0(m, FP(p, 0x20));
            speed = 2000.0f + 1600.0f * (float)RANDOM() / 65535.0f;
            for (c = 0; c < 3; c++)
                F32(p, 0x30 + c * 4) = UNIT[8 + c] * speed;
            F32(p, 0x3C) = UNIT[11];
            if ((i & 1) == 0)
                for (c = 0; c < 3; c++)
                    F32(p, 0x30 + c * 4) *= -1.0f;
            F32(p, 0x34) = -800.0f;
            mv(FP(p, 0x30), m, FP(p, 0x30));
            F32(p, 0x40) = 6.2831855f * (float)RANDOM() / 65535.0f;
            F32(p, 0x44) = 6.2831855f * (float)RANDOM() / 65535.0f;
            F32(p, 0x48) = 6.2831855f * (float)RANDOM() / 65535.0f;
            F32(p, 0x4C) = 0.0f;
        }
        node = func_001FF230(node);
    }
}

/* 0x002E0AB0, 0x414 bytes. Splinters (class 0x004428C0, parameters 0x0045CFA8) from the nodes of
 * the broken model of `o`, placed on unit model `u`'s node 0 matrix turned half a turn about Y
 * and then through u's matrix: each flies off in a random direction at 300 and spins about a
 * random axis by a random angle up to 2 pi. */
void func_002E0AB0(u8 *o, u8 *u)
{
    u32 prm[2];
    u32 n, i, q;
    int c;
    u8 *node, *p;
    float m[4][4], rot[4], l, k;

    prm[0] = g_0045CFA8;
    prm[1] = g_0045CFAC;
    node = func_001FF140(func_001FF120(H16(o, 0x54)) & 0xFFFF);
    n = H16(node, 4);
    node += 0x30;
    vu0_rotate(m, (float (*)[4])func_0016A190(u, 0), 3.1415927f);
    mat_mul(&m[0][0], &m[0][0], FP(u, 0));
    func_002BA3E0(rot, &m[0][0]);
    for (i = 0; i < n; i++) {
        prm[1] = PS2_ADDR(node);
        q = (u32)func_002456C0((int)PS2_ADDR(o), 0x004428C0, (int)PS2_ADDR(prm));
        if (q != 0) {
            p = (u8 *)PS2_PTR(q);
            mv(FP(p, 0x10), &m[0][0], FP(node, 0x10));
            copy4(FP(p, 0x20), rot);
            /* a random way at speed 300 (straight along z when it comes out too short) */
            F32(p, 0x30) = func_002DBAF0(-1.0f, 1.0f);
            F32(p, 0x34) = func_002DBAF0(-1.0f, 1.0f);
            F32(p, 0x38) = func_002DBAF0(-1.0f, 1.0f);
            W32(p, 0x3C) = 0;
            l = SW2E_NZ(sqrtf(dot3(FP(p, 0x30), FP(p, 0x30))));
            if (absf(l) < 0.0001f) {
                for (c = 0; c < 4; c++)
                    F32(p, 0x30 + c * 4) = UNIT[8 + c] * 300.0f;
            } else {
                k = 300.0f / l;
                for (c = 0; c < 4; c++)
                    F32(p, 0x30 + c * 4) *= k;
            }
            /* a random spin axis, its length a random angle */
            F32(p, 0x40) = func_002DBAF0(-1.0f, 1.0f);
            F32(p, 0x44) = func_002DBAF0(-1.0f, 1.0f);
            F32(p, 0x48) = func_002DBAF0(-1.0f, 1.0f);
            W32(p, 0x4C) = 0;
            l = SW2E_NZ(sqrtf(dot3(FP(p, 0x40), FP(p, 0x40))));
            if (absf(l) >= 0.0001f) {
                k = func_002DBAF0(0.0f, 6.2831855f) / l;
                for (c = 0; c < 4; c++)
                    F32(p, 0x40 + c * 4) *= k;
            }
        }
        node = func_001FF230(node);
    }
}

/* The sphere way record func_001F3340 takes: from / to (PS2 addresses), +0x8, radius, +0x10;
 * the test writes +0x14 and +0x18. */
typedef struct {
    u32 from;
    u32 to;
    u32 zero;
    float radius;
    float f10;
    u32 out[3];
} WayRec;

/* `out` = the point (x, y, z, 1) through o's matrix. */
static void place(float *out, u8 *o, float x, float y, float z)
{
    float v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    mv(out, FP(o, 0), v);
}

/* 0x002E0ED0, 0x2F8 bytes. Pushes things out of the box of object `o`'s model: four ways of 398
 * (radius 50) run inwards across each side of the box, starting 51 outside it, 100 above its
 * floor, through the box centre's line (func_001F3340, sight flag 1). */
void func_002E0ED0(u8 *o)
{
    u8 *box = func_001FF140(H16(o, 0x54));
    float ext[4], mid[4], a[4], b[4], x, y, z;
    WayRec rec;
    int c;

    for (c = 0; c < 4; c++) {
        ext[c] = F32(box, 0x20 + c * 4) - F32(box, 0x10 + c * 4);   /* (not used) */
        mid[c] = F32(box, 0x20 + c * 4) * 0.5f + F32(box, 0x10 + c * 4) * (1.0f - 0.5f);
    }
    (void)ext;
    rec.from = PS2_ADDR(a);
    rec.to = PS2_ADDR(b);
    rec.zero = 0;
    rec.radius = 50.0f;
    rec.f10 = 100.0f;
    y = F32(box, 0x14) + 100.0f;

    /* the low x side, then the high x side */
    x = F32(box, 0x10) - 51.0f;
    place(a, o, x, y, mid[2]);
    place(b, o, x + 398.0f, y, mid[2]);
    func_001F3340((int)PS2_ADDR(&rec), 1);
    x = 51.0f + F32(box, 0x20);
    place(a, o, x, y, mid[2]);
    place(b, o, x - 398.0f, y, mid[2]);
    func_001F3340((int)PS2_ADDR(&rec), 1);

    /* the low z side, then the high z side */
    z = F32(box, 0x18) - 51.0f;
    place(a, o, mid[0], y, z);
    place(b, o, mid[0], y, z + 398.0f);
    func_001F3340((int)PS2_ADDR(&rec), 1);
    z = 51.0f + F32(box, 0x28);
    place(a, o, mid[0], y, z);
    place(b, o, mid[0], y, z - 398.0f);
    func_001F3340((int)PS2_ADDR(&rec), 1);
}

/* 0x002E11D0, 0x304 bytes. Pushes things out of the box of object `o`'s model with ways of
 * radius 100 across its short side (start 101 outside, length 202 + the short side), repeated in
 * equal steps along the long side; the step count comes from the 298 reach left beside the way
 * (func_001F3340, sight flag 1). */
void func_002E11D0(u8 *o)
{
    u8 *box = func_001FF140(H16(o, 0x54));
    float ext[4], mid[4], a[4], b[4], va[4], vb[4], step[4];
    float span, room, rest;
    WayRec rec;
    int c, s, l;
    u32 n, i;

    for (c = 0; c < 4; c++) {
        ext[c] = F32(box, 0x20 + c * 4) - F32(box, 0x10 + c * 4);
        mid[c] = F32(box, 0x20 + c * 4) * 0.5f + F32(box, 0x10 + c * 4) * (1.0f - 0.5f);
    }
    (void)mid;
    rec.from = PS2_ADDR(a);
    rec.to = PS2_ADDR(b);
    rec.zero = 0;
    rec.radius = 100.0f;
    rec.f10 = 100.0f;
    /* s: the short axis (crossed), l: the long axis (stepped along) */
    if (ext[0] < ext[2]) {
        s = 0;
        l = 2;
    } else {
        s = 2;
        l = 0;
    }
    span = 202.0f + ext[s];
    rest = ext[l] - 202.0f;
    room = sqrtf(88804.0f - span * span);
    n = (u32)(rest / room) + 1;

    step[s] = 0.0f;
    step[l] = rest / (float)n;
    step[1] = 0.0f;
    step[3] = 0.0f;
    va[s] = F32(box, 0x10 + s * 4) - 101.0f;
    va[l] = 101.0f + F32(box, 0x10 + l * 4);
    va[1] = 0.0f;
    va[3] = 1.0f;
    vb[s] = span + va[s];
    vb[l] = va[l];
    vb[1] = 0.0f;
    vb[3] = 1.0f;
    mv(a, FP(o, 0), va);
    mv(b, FP(o, 0), vb);
    mv(step, FP(o, 0), step);
    for (i = 0; i < n; i++) {
        for (c = 0; c < 4; c++)
            b[c] += step[c];
        func_001F3340((int)PS2_ADDR(&rec), 1);
        for (c = 0; c < 4; c++)
            a[c] += step[c];
    }
}

/* 0x002E1700, 0x114 bytes. Ends unit `u`'s push: clears its state bits 6-18 (+0xBC) and +0x7D,
 * the body's +0x13C and its push speed (+0x1D0). Unless the unit has a target (+0x8) in front of
 * it (facing +0x70 within 45 degrees of the horizontal way to it), it gets flag 0x80000
 * (func_00204CD0). */
void func_002E1700(u8 *u)
{
    u8 *body, *tb;
    float v[4], d;

    W32(u, 0xBC) &= 0xFFF8003F;
    u[0x7D] = 0;
    body = (u8 *)PS2_PTR(W32(u, 0x14));
    W32(body, 0x13C) = 0;
    copy4(FP(body, 0x1D0), ZERO4);
    if (W32(u, 8) != 0) {
        tb = (u8 *)PS2_PTR(W32((u8 *)PS2_PTR(W32(u, 8)), 0x14));
        v[0] = F32(tb, 0x90) - F32(body, 0x90);
        v[1] = 0.0f;
        v[2] = F32(tb, 0x98) - F32(body, 0x98);
        v[3] = F32(tb, 0x9C) - F32(body, 0x9C);
        normalize3(v);
        d = dot3(v, FP(body, 0x70));
        if (d < 0.0f)
            return;
        if (d * d < 0.5f)
            return;
    }
    func_00204CD0(u, 0x80000);
}

/* 0x002E1EF0 (0x244 bytes) is already in terrain_hits.c (wall(), the +x straight wall). */
