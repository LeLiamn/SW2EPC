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

#ifdef SW2E_PC
#define __s_abs(x) __builtin_fabsf(x)
#define f_abs(x) __builtin_fabsf(x)
#endif

/* ---- small vector helpers (VU0 macro code in the original) ---- */

/* ---- the handlers ---- */

extern float g_004429F0[];               /* [0] the swing's speed, [1] its acceleration */

/* 0x002DF010, 0x78 bytes, matching. Swing angle at time `t`: asin(t * (a + b t / 2)) with a, b at
 * 0x004429F0 / 0x004429F4 (VU0 angle of (x, sqrt(1 - x^2))). */
static float func_002DF010(float t)
{
    float x = t * (g_004429F0[0] + 0.5f * g_004429F0[1] * t);

    return f_angle(x, v_sqrt(1.0f - x * x));
}

/* 0x002DF090, 0x68 bytes, matching. Its rate: asin(a + b t). */
static float func_002DF090(float t)
{
    float x = g_004429F0[0] + g_004429F0[1] * t;

    return f_angle(x, v_sqrt(1.0f - x * x));
}

/* The state of a hinged falling piece. */
typedef struct {
    float m[16];                         /* its matrix */
    u8 pad_40[0x10];
    float hinge[16];                     /* +0x50: the owner's matrix at the hinge node */
    float time;                          /* +0x90 */
    ps2ptr node;                         /* the hinge node */
} FallPiece;

typedef struct {
    u8 pad_00[0x10];
    ps2ptr piece;                        /* a FallPiece */
    ps2ptr owner;                        /* a MapObj */
} FallObj;

extern float g_004429D0[], g_004429E0[]; /* the hinge point (550, 0, 0, 1), its axis (0, 0, 1, 0) */
extern float g_004429F8[];               /* the time the piece breaks at (2.2) */

/* m = a x m (m4_mul with its out in place). */
#ifndef SW2E_PC
static inline void m4_mul_on(void *m, const void *a)
{
    void *out = m;
    const void *b = m;
    const void *c = a;

    asm {
        .set noreorder
        lqc2 vf4, 0(c)
        lqc2 vf5, 16(c)
        lqc2 vf6, 32(c)
        lqc2 vf7, 48(c)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi b, b, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_on(m, a) m4_mul(m, a, m)
#endif

/* 0x002DF230, 0x434 bytes, matching. Per-frame step of a hinged falling piece: its time a+0x90 runs on by
 * `dt`; while it is not negative, the piece's matrix (a+0x00) is rebuilt as a turn about the
 * hinge 0x004429D0 by the angle func_002DF010(time) then through the owner's matrix, a second
 * matrix a+0x50 copies the owner's rotation with the position of the hinge node a+0x94. Once the
 * time reaches 2.2 (0x004429F8) one splinter (class 0x004428C0) is started per model node and 1 is
 * returned (0 before). `o`: +0x10 the piece state `a`, +0x14 the owner object. */
int func_002DF230(float dt, u8 *o)
{
    FallPiece *a = (FallPiece *)PS2_PTR(((FallObj *)o)->piece);
    MapObj *b = (MapObj *)PS2_PTR(((FallObj *)o)->owner);
    FxParams prm;
    float v[4], back[4], rot0[4], m[16], at[4], rot1[4], rot2[4], d[4];
    ModelNodes *model;
    ModelNode *node;
    Splinter *p;
    int n;
    float k;

    a->time += dt;
    if (!(a->time < 0.0f)) {
        /* a turn by the time's angle about the hinge, then the owner's matrix */
        v3_scale(back, g_004429D0, -1.0f);
        m4_move(a->m, UNIT, back);
        k = func_002DF010(a->time);
        v4_scale(v, g_004429E0, k);
        func_002BA300(rot0, v);
        func_002B9FF0(m, rot0);
        m4_mul_on(a->m, m);
        m4_move(a->m, a->m, g_004429D0);
        m4_mul_on(a->m, b->m);
        /* the owner's rotation, placed at the hinge node seen through the piece */
        m4_copy(a->hinge, b->m);
        v4_copy(a->hinge + 12, UNIT + 12);
        {
            float *place = ((ModelNode *)PS2_PTR(a->node))->place, *to = at;

            m4_apply(to, a->m, place);
        }
        m4_move(a->hinge, a->hinge, at);
        if (!(a->time < g_004429F8[0])) {
            /* the piece breaks: one splinter per node */
            prm = g_0045CF90;
            model = (ModelNodes *)func_001FF140((u16)func_001FF120(b->model));
            n = model->count;
            node = (ModelNode *)model->nodes;
            v4_scale(v, UNIT + 4, b->scale);
            func_002BA300(rot1, v);
            func_002B9F40(rot2, rot1, rot0);
            while (n-- != 0) {
                prm.node = PS2_ADDR(node);
                p = (Splinter *)START_FX(b, &g_004428C0, &prm);
                if (p != 0) {
                    m4_apply(p->place, a->m, node->place);
                    if (node == (ModelNode *)PS2_PTR(a->node))
                        v4_copy(p->rot, rot1);
                    else
                        v4_copy(p->rot, rot2);
                    v4_copy(d, node->place);
                    d[3] = 0.0f;
                    m4_apply(d, a->m, d);            /* (not used) */
                    v4_sub(d, node->place, g_004429D0);
                    v4_cross(p->speed, d, g_004429E0);
                    k = func_002DF090(a->time);
                    v3_scale(p->speed, p->speed, k);
                    v4_copy(p->spin, ZERO4);
                }
                node = (ModelNode *)func_001FF230((u8 *)node);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

/* 0x002DBAF0, 0x80 bytes, matching. A random value in [lo, hi]. */
static float func_002DBAF0(float lo, float hi)
{
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    {
        float r = (float)(g_7000015C >> 0x10 & 0xFFFF);
        float d = hi - lo;

        return lo + (d * r) / 65535.0f;
    }
}

/* How a class 0x00442880 throw goes. */
typedef struct {
    u8 pad_00[0x14];
    float spin;                          /* +0x14 */
    u8 pad_18[8];
    float spread, side, speed, lift;     /* +0x20 */
    float turn;                          /* +0x30 */
} DebrisThrow;

/* 0x002DF7C0, 0x71C bytes, matching. Throws debris (class 0x00442880) from every node of model `id` at the
 * object `obj` (PS2 address), away from the point `target` (PS2 address of a vector): each piece
 * gets the node's place, a random spin, a speed along the horizontal way from the target to the
 * object's box centre spread sideways (parameters `cls`, a PS2 address: +0x14 spin, +0x20 side
 * spread, +0x24 random side, +0x28 speed, +0x2C lift, +0x30 turn) and turns about two random
 * axes. Below level 0x28 (func_001FF100(id, 7) - 1) the pieces' +0x10 is cleared. */
void func_002DF7C0(u8 *cls_at, u8 *obj, float *target, u32 id)
{
    DebrisThrow *cls = (DebrisThrow *)cls_at;
    MapObj *o = (MapObj *)obj;
    float *way;
    FxParams prm = { 0 };
    float scale;
    struct {
        float *a;
        float *b;
    } turn;                              /* the two turning axes (in `r`) */
    float ext[4], dir[4], side[4], to[4], mid[4], r[4], v[4], e[4], u[4], w[4];
    float k;
    int level;
    ModelNodes *box, *model;
    ModelNode *node;
    Debris *p;
    u32 i, n, lvl;

    prm.cls = PS2_ADDR(cls);
    lvl = (u8)func_001FF100(id, 7);
    level = lvl == 0 ? 0x28 : (int)lvl - 1;
    box = (ModelNodes *)func_001FF140(o->model);
    model = (ModelNodes *)func_001FF140(id);
    scale = o->scale;
    way = o->m + 12;
    v4_sub(ext, box->hi, box->lo);
    v4_lerp(mid, box->hi, box->lo, 0.5f);
    m4_apply(mid, o->m, mid);
    v4_sub(to, mid, target);
    to[1] = 0.0f;
    v4_normal(dir, to);
    v4_cross(side, UNIT + 4, dir);
    v4_normal(side, side);
    n = model->count;
    node = (ModelNode *)model->nodes;
#ifdef SW2E_PC
    turn.a = &r[0];                      /* (stale stack slots in the original for other kinds) */
    turn.b = &r[1];
#endif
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
            v4_scale(p->speed, r, cls->spin);
            p->speed[1] -= cls->lift;
            v4_sub(e, p->place, way);
            k = func_002DBAF0(-cls->side, cls->side);
            v4_scale(u, side, k);
            k = 2.0f * cls->spread * v_dot(e, side) / __s_abs(v_dot(ext, side));
            v4_scale(w, side, k);
            v4_add(v, dir, u);
            v4_add(v, v, w);
            v4_normal(v, v);
            v3_scale(r, v, cls->speed);
            v4_add(p->speed, p->speed, r);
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
            v4_scale(p->turn, r, cls->turn);
            if (level < 0x28)
                p->f10 = 0.0f;
        }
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

/* |x| through the integer side. */
#ifndef SW2E_PC
static inline float f_abs(float x)
{
    float r;

    asm {
        .set noreorder
        mfc1 $10, x
        lui $9, 0x7FFF
        ori $9, $9, 0xFFFF
        and $10, $10, $9
        mtc1 $10, r
        .set reorder
    }
    return r;
}
#endif

/* Is a length next to nothing? */
static inline int near_zero(float x)
{
    return 0.0001f <= f_abs(x) ? 0 : 1;
}

#pragma push
#pragma inline_depth(8)
/* The length of `v` set to `k` (straight along z when it is next to nothing). */
static inline void set_length(float *v, float k)
{
    float size, len;

    len = v_dist(v, ZERO4);
#ifndef SW2E_PC
    asm {                                /* size = |len|, as in f_abs */
        .set noreorder
        mfc1 $10, len
        lui $9, 0x7FFF
        ori $9, $9, 0xFFFF
        and $10, $10, $9
        mtc1 $10, size
        .set reorder
    }
#else
    size = f_abs(len);
#endif
    if (0.0001f <= size ? 0 : 1)
        v4_scale(v, UNIT + 8, k);
    else
        v4_scale(v, v, k / len);
}

/* 0x002E0AB0, 0x414 bytes, matching. Splinters (class 0x004428C0, parameters 0x0045CFA8) from the nodes of
 * the broken model of `o`, placed on unit model `u`'s node 0 matrix turned half a turn about Y
 * and then through u's matrix: each flies off in a random direction at 300 and spins about a
 * random axis by a random angle up to 2 pi. */
void func_002E0AB0(u8 *obj, u8 *u)
{
    FxParams prm;
    float m[16], rot[4];
    const void *head;
    ModelNodes *model;
    Splinter *p;
    u32 i;
    ModelNode *node;
    u32 n;
    float len, k;

    prm = g_0045CFA8;
    model = (ModelNodes *)func_001FF140((u16)func_001FF120(((MapObj *)obj)->model));
    n = model->count;
    node = (ModelNode *)model->nodes;
    i = 0;
    head = func_0016A190(u, 0);
    m4_turn_y(m, head, 3.1415927f);
    m4_mul(m, u, m);
    func_002BA3E0(rot, m);
    while (i < n) {
        prm.node = PS2_ADDR(node);
        p = (Splinter *)START_FX(obj, &g_004428C0, &prm);
        if (p != 0) {
            m4_apply(p->place, m, node->place);
            v4_copy(p->rot, rot);
            /* a random way at speed 300 (straight along z when it comes out too short) */
            p->speed[0] = func_002DBAF0(-1.0f, 1.0f);
            p->speed[1] = func_002DBAF0(-1.0f, 1.0f);
            p->speed[2] = func_002DBAF0(-1.0f, 1.0f);
            p->speed[3] = 0.0f;
            set_length(p->speed, 300.0f);
            /* a random spin axis, its length a random angle */
            p->spin[0] = func_002DBAF0(-1.0f, 1.0f);
            p->spin[1] = func_002DBAF0(-1.0f, 1.0f);
            p->spin[2] = func_002DBAF0(-1.0f, 1.0f);
            p->spin[3] = 0.0f;
            len = v_dist(p->spin, ZERO4);
            if (!near_zero(len)) {
                k = func_002DBAF0(0.0f, 6.2831855f) / len;
                v4_scale(p->spin, p->spin, k);
            }
        }
        node = (ModelNode *)func_001FF230((u8 *)node);
        i++;
    }
}
#pragma pop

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
