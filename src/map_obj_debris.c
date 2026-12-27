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
#ifndef SW2E_PC
/* The original callers here pass addresses, not integers. */
#define SW2E_OWN_PROTO_func_001F3340
#define SW2E_OWN_PROTO_func_002456C0
void func_001F3340(void *way, int flags);
void *func_002456C0(void *owner, const void *cls, void *prm);
#define PUSH_WAY(way) func_001F3340(way, 1)
#define START_FX(owner, cls, prm) func_002456C0(owner, cls, prm)
#else
#define PUSH_WAY(way) func_001F3340((int)PS2_ADDR(way), 1)
#define START_FX(owner, cls, prm) \
    PS2_PTR(func_002456C0((int)PS2_ADDR(owner), (int)PS2_ADDR(cls), (int)PS2_ADDR(prm)))
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"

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
#define RAND_SIGNED() (2.0f * ((float)(RANDOM() % 0x169) / 360.0f) - 1.0f)

#define UNIT ((float *)PS2_PTR(0x70000000))         /* (scratchpad) the unit matrix */
#define ZERO4 ((float *)PS2_PTR(0x700000C0))        /* (scratchpad) the zero vector */
#define HINGE ((float *)PS2_PTR(0x004429D0))        /* (550, 0, 0, 1): the hinge point? */
#define HINGE_AXIS ((float *)PS2_PTR(0x004429E0))   /* (0, 0, 1, 0) */

typedef struct {
    u32 cls;                             /* the effect's parameter set (a PS2 address) */
    u32 node;                            /* the model node it starts from */
} FxParams;

typedef struct {
    float m[16];                         /* its matrix */
    u8 pad_40[0x10];
    float scale;
    u16 model;
} MapObj;

typedef struct {
    u8 pad_00[4];
    u16 count;                           /* the nodes, from +0x30 */
    u8 pad_06[0xA];
    float lo[4];                         /* the bounding box */
    float hi[4];
    u8 nodes[4];
} ModelNodes;

typedef struct {
    u8 pad_00[0x10];
    float place[4];
} ModelNode;

typedef struct {                         /* a piece of class 0x00442880 */
    u8 pad_00[6];
    u8 kind;
    u8 pad_07[9];
    float f10;
    u8 pad_14[0xC];
    float place[4];
    float rot[4];
    float speed[4];
    float turn[4];
} Debris;

typedef struct {                         /* a piece of class 0x004428C0 */
    u8 pad_00[0x10];
    float place[4];
    float rot[4];
    float speed[4];
    float spin[4];
} Splinter;

typedef struct {
    u32 word[16];
} FxClass;

static inline ModelNodes *model_nodes(u32 id)
{
    return (ModelNodes *)func_001FF140(id);
}

extern FxParams g_0045CF90, g_0045CF98, g_0045CFA0, g_0045CFA8;   /* child effect parameters */
extern FxClass g_00442880, g_004428C0;   /* the effect classes: debris, splinter */
extern float g_00442BC4[];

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
    prm[0] = g_0045CF90.cls;
    prm[1] = g_0045CF90.node;
    node = func_001FF140(func_001FF120(H16(b, 0x54)) & 0xFFFF);
    n = H16(node, 4);
    node += 0x30;
    for (i = 0; i < 4; i++)
        v[i] = UNIT[4 + i] * F32(b, 0x50);
    func_002BA300(rot1, v);
    func_002B9F40(rot2, rot1, rot0);
    while (n-- != 0) {
        prm[1] = PS2_ADDR(node);
        q = PS2_ADDR(START_FX(b, &g_004428C0, prm));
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
        q = PS2_ADDR(START_FX(o, &g_00442880, prm));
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

/* 0x002E0080, 0x4B8 bytes, matching. Throws debris (class 0x00442880, parameters 0x0045CF98) from the
 * nodes of the broken model of `o` (func_001FF120 of its id): node places through o's matrix,
 * a random spin (x 4 * 0x00442BC4) with a 300 lift and turns of 1800 about two random axes. */
void func_002E0080(u8 *obj)
{
    MapObj *o = (MapObj *)obj;
    FxParams prm;
    struct {
        float *a;
        float *b;
    } turn;                              /* the two turning axes (in `r`) */
    float r[4];
    int level;
    Debris *p;
    ModelNodes *model;
    ModelNode *node;
    u32 i;
    u32 n;
    u32 id;
    u32 lvl;
    float scale;

#ifdef SW2E_PC
    turn.a = &r[0];                      /* (unset in the original for other kinds) */
    turn.b = &r[1];
#endif
    prm = g_0045CF98;
    id = o->model;
    lvl = (u8)func_001FF100(id, 7);
    level = lvl == 0 ? 0x28 : (int)lvl - 1;
    func_001FF140(id);                   /* (result not used) */
    model = (ModelNodes *)func_001FF140((u16)func_001FF120(id));
    n = model->count;
    scale = o->scale;
    node = (ModelNode *)model->nodes;
    for (i = 0; i < n; i++, node = (ModelNode *)func_001FF230((u8 *)node)) {
        prm.node = PS2_ADDR(node);
        p = (Debris *)START_FX(o, &g_00442880, &prm);
        if (p != 0) {
            m4_apply(p->place, o->m, node->place);
            v4_scale(p->rot, UNIT + 4, scale);
            r[0] = RAND_SIGNED();
            r[1] = RAND_SIGNED();
            r[2] = RAND_SIGNED();
            r[3] = 0.0f;
            v4_scale(p->speed, r, 4.0f * g_00442BC4[0]);
            p->speed[1] -= 300.0f;
            p->rot[0] = 0.0f;
            p->rot[1] = scale;
            p->rot[2] = 0.0f;
            p->rot[3] = 0.0f;
            v4_copy(r, ZERO4);
            switch (p->kind) {
            case 0:
                turn.a = &r[0];
                turn.b = &r[1];
                break;
            case 1:
                turn.a = &r[2];
                turn.b = &r[1];
                break;
            }
            *turn.a = RAND_SIGNED();
            *turn.b = RAND_SIGNED();
            v4_scale(p->turn, r, 1800.0f);
            if (level < 0x28)
                p->f10 = 0.0f;
        }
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
    START_FX(o, g_004428E0, &prm);
}

/* 0x002E0720, 0x390 bytes, matching. Splinters (class 0x004428C0, parameters 0x0045CFA0) from the nodes
 * of the broken model of `o`: each at its node's place, turned by o's scale about the up axis
 * (func_002BA300 into +0x20), thrown along that turn's z axis at 2000-3600 (every second one
 * backwards) with a 800 drop, and spinning at random angles (+0x40). */
void func_002E0720(u8 *obj)
{
    MapObj *o = (MapObj *)obj;
    FxParams prm;
    float v[4];
    float m[16];
    Splinter *p;
    ModelNodes *model;
    ModelNode *node;
    u32 i;
    u32 n;
    float scale;
    float speed;

    prm = g_0045CFA0;
    model = (ModelNodes *)func_001FF140((u16)func_001FF120(o->model));
    n = model->count;
    scale = o->scale;
    node = (ModelNode *)model->nodes;
    for (i = 0; i < n; i++, node = (ModelNode *)func_001FF230((u8 *)node)) {
        prm.node = PS2_ADDR(node);
        p = (Splinter *)START_FX(o, &g_004428C0, &prm);
        if (p != 0) {
            m4_apply(p->place, o->m, node->place);
            v4_scale(v, UNIT + 4, scale);
            func_002BA300(p->rot, v);
            func_002B9FF0(m, p->rot);
            speed = 2000.0f + 1600.0f * (float)RANDOM() / 65535.0f;
            v3_scale(p->speed, UNIT + 8, speed);
            if ((i & 1) == 0)
                v3_scale(p->speed, p->speed, -1.0f);
            p->speed[1] = -800.0f;
            m4_apply(p->speed, m, p->speed);
            p->spin[0] = 6.2831855f * (float)RANDOM() / 65535.0f;
            p->spin[1] = 6.2831855f * (float)RANDOM() / 65535.0f;
            p->spin[2] = 6.2831855f * (float)RANDOM() / 65535.0f;
            p->spin[3] = 0.0f;
        }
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

    prm[0] = g_0045CFA8.cls;
    prm[1] = g_0045CFA8.node;
    node = func_001FF140(func_001FF120(H16(o, 0x54)) & 0xFFFF);
    n = H16(node, 4);
    node += 0x30;
    vu0_rotate(m, (float (*)[4])func_0016A190(u, 0), 3.1415927f);
    mat_mul(&m[0][0], &m[0][0], FP(u, 0));
    func_002BA3E0(rot, &m[0][0]);
    for (i = 0; i < n; i++) {
        prm[1] = PS2_ADDR(node);
        q = PS2_ADDR(START_FX(o, &g_004428C0, prm));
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
 * the test writes the rest (nearest hit, flags, point, normal). */
typedef struct {
    u32 from;
    u32 to;
    u32 zero;
    float radius;
    float f10;
    float near;
    u32 flags;
    u32 f1c;
    float point[4];
    float normal[4];
} WayRec;

/* 0x002E0ED0, 0x2F8 bytes, matching. Pushes things out of the box of object `o`'s model: four ways of 398
 * (radius 50) run inwards across each side of the box, starting 51 outside it, 100 above its
 * floor, through the box centre's line (func_001F3340, sight flag 1). */
void func_002E0ED0(u8 *obj)
{
    WayRec rec;
    float ext[4];                        /* (made, not used) */
    float mid[4];
    float va[4];
    float a[4];
    float vb[4];
    float b[4];
    u16 id = ((MapObj *)obj)->model;
    MapObj *o = (MapObj *)obj;
    ModelNodes *box = model_nodes(id);

    v4_sub(ext, box->hi, box->lo);
    v4_lerp(mid, box->hi, box->lo, 0.5f);
    rec.from = PS2_ADDR(a);
    rec.to = PS2_ADDR(b);
    rec.zero = 0;
    rec.f10 = 100.0f;
    rec.radius = 50.0f;

    /* the low x side, then the high x side */
    va[1] = 100.0f + box->lo[1];
    va[3] = 1.0f;
    va[2] = mid[2];
    va[0] = box->lo[0] - 51.0f;
    vb[0] = 398.0f + va[0];
    vb[2] = va[2];
    vb[3] = 1.0f;
    vb[1] = va[1];
    m4_apply(a, FP(o, 0), va);
    m4_apply(b, FP(o, 0), vb);
    PUSH_WAY(&rec);
    va[0] = 51.0f + box->hi[0];
    vb[0] = va[0] - 398.0f;
    m4_apply(a, FP(o, 0), va);
    m4_apply(b, FP(o, 0), vb);
    PUSH_WAY(&rec);

    /* the low z side, then the high z side */
    va[0] = mid[0];
    va[2] = box->lo[2] - 51.0f;
    vb[0] = va[0];
    vb[2] = 398.0f + va[2];
    m4_apply(a, FP(o, 0), va);
    m4_apply(b, FP(o, 0), vb);
    PUSH_WAY(&rec);
    va[2] = 51.0f + box->hi[2];
    vb[2] = va[2] - 398.0f;
    m4_apply(a, FP(o, 0), va);
    m4_apply(b, FP(o, 0), vb);
    PUSH_WAY(&rec);
}

/* 0x002E11D0, 0x304 bytes, matching. Pushes things out of the box of object `o`'s model with ways of
 * radius 100 across its short side (start 101 outside, length 202 + the short side), repeated in
 * equal steps along the long side; the step count comes from the 298 reach left beside the way
 * (func_001F3340, sight flag 1). */
void func_002E11D0(u8 *obj)
{
    WayRec rec;
    float ext[4];
    float mid[4];                        /* (made, not used) */
    float va[4];
    float a[4];
    float vb[4];
    float b[4];
    float step[4];
    float span;
    float rest;
    int s;                               /* the short axis (crossed) */
    int l;                               /* the long axis (stepped along) */
    u32 n;
    u32 i;
    u16 id = ((MapObj *)obj)->model;
    MapObj *o = (MapObj *)obj;
    ModelNodes *box = model_nodes(id);

    v4_sub(ext, box->hi, box->lo);
    v4_lerp(mid, box->hi, box->lo, 0.5f);
    rec.from = PS2_ADDR(a);
    rec.to = PS2_ADDR(b);
    rec.zero = 0;
    rec.f10 = 100.0f;
    rec.radius = 100.0f;
    if (!(ext[0] < ext[2])) {
        s = 2;
        l = 0;
    } else {
        s = 0;
        l = 2;
    }
    span = 202.0f + ext[s];
    rest = ext[l] - 202.0f;
    n = (u32)(rest / v_sqrt(88804.0f - span * span)) + 1;
    step[s] = 0.0f;
    step[l] = rest / (float)n;
    step[1] = 0.0f;
    step[3] = 0.0f;
    va[s] = box->lo[s] - 101.0f;
    va[l] = 101.0f + box->lo[l];
    va[1] = 0.0f;
    va[3] = 1.0f;
    vb[s] = span + va[s];
    vb[l] = va[l];
    vb[1] = 0.0f;
    vb[3] = 1.0f;
    m4_apply(a, o->m, va);
    m4_apply(b, o->m, vb);
    m4_apply(step, o->m, step);
    for (i = 0; i < n; i++) {
        v4_add(b, b, step);
        PUSH_WAY(&rec);
        v4_add(a, a, step);
    }
}

/* Whether unit `u` has a target. */
static inline int has_target(u8 *u)
{
    u32 target = W32(u, 8);

    return target != 0;
}

static inline float square(float x)
{
    return x * x;
}

/* 0x002E1700, 0x114 bytes, matching. Ends unit `u`'s push: clears its state bits 6-18 (+0xBC) and +0x7D,
 * the body's +0x13C and its push speed (+0x1D0). Unless the unit has a target (+0x8) in front of
 * it (facing +0x70 within 45 degrees of the horizontal way to it), it gets flag 0x80000
 * (func_00204CD0). */
void func_002E1700(u8 *u)
{
    float v[4];
    u8 *body;
    u8 *target;
    u8 *tb;
    float *from;
    float d;

    W32(u, 0xBC) &= 0xFFF8003F;
    u[0x7D] = 0;
    body = (u8 *)PS2_PTR(W32(u, 0x14));
    W32(body, 0x13C) = 0;
    v4_copy(FP(body, 0x1D0), ZERO4);
    if (has_target(u) != 0) {
        target = (u8 *)PS2_PTR(W32(u, 8));
        tb = (u8 *)PS2_PTR(W32(target, 0x14));
        body = (u8 *)PS2_PTR(W32(u, 0x14));
        from = FP(body, 0x90);
        v4_sub(v, FP(tb, 0x90), from);
        v[1] = 0.0f;
        v4_normal(v, v);
        d = v_dot(v, FP(body, 0x70));
        if (d < 0.0f || square(d) < 0.5f)
            return;
    }
    func_00204CD0(u, 0x80000);
}

/* 0x002E1EF0 (0x244 bytes) is already in terrain_hits.c (wall(), the +x straight wall). */
