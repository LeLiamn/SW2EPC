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
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC
/* (declared with pointers below: the header's address versions are set aside) */
#define func_002456C0 func_002456C0_address
#define func_00246570 func_00246570_address
#define func_00246470 func_00246470_address
#define func_002BAE40 func_002BAE40_float_first
#define func_002BAF70 func_002BAF70_float_first
#define func_001FD4B0 func_001FD4B0_address
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_002456C0
#undef func_00246570
#undef func_00246470
#undef func_002BAE40
#undef func_002BAF70
#undef func_001FD4B0
#endif

#ifndef SW2E_PC
#pragma always_inline on                 /* (helpers inside helpers) */
#endif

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

/* (pointers here in the original, and the part's strength last) */
#ifndef SW2E_PC
void *func_002456C0(void *owner, const void *cls, void *prm);
void func_001FD4B0(void *o, u32 part, void *m, float f);
void func_00246570(int k, void *pos);
#define START_PIECE(owner, cls, prm) func_002456C0(owner, cls, prm)
#define DRAW_PART(o, part, m, f) func_001FD4B0(o, part, m, f)
#define BREAK_FX(k, pos) func_00246570(k, pos)
void func_00246470(int k, void *pos);
#define BREAK_SOUND(k, pos) func_00246470(k, pos)
void func_002BAE40(u8 *b, float dt);     /* (the float is written last by the callers) */
void func_002BAF70(u8 *b, float dt);
#define BODY_MOVE(b, dt) func_002BAE40(b, dt)
#define BODY_TOUCH(b, dt) func_002BAF70(b, dt)
#else
#define START_PIECE(owner, cls, prm) \
    PS2_PTR(func_002456C0(PS2_ADDR(owner), PS2_ADDR(cls), PS2_ADDR(prm)))
#define DRAW_PART(o, part, m, f) func_001FD4B0(f, PS2_ADDR(o), part, PS2_ADDR(m))
#define BREAK_FX(k, pos) func_00246570(k, PS2_ADDR(pos))
#define BREAK_SOUND(k, pos) func_00246470(k, PS2_ADDR(pos))
#define BODY_MOVE(b, dt) func_002BAE40(dt, b)
#define BODY_TOUCH(b, dt) func_002BAF70(dt, b)
#endif

#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(float *)((u8 *)(p) + (o)))

extern u8 g_004428C0[];                  /* the class of a thrown part (start 0x002DCD80) */
#define SPAD_IDENTITY 0x70000000         /* identity matrix */
#define SPAD_UP 0x70000010               /* (0, 1, 0, 0) */
#define SPAD_UNIT_W 0x70000030           /* (0, 0, 0, 1) */
#define SPAD_ZERO 0x700000C0             /* (0, 0, 0, 0) */
#define ZERO ((float *)PS2_PTR(SPAD_ZERO))

extern u32 g_0045CF78, g_0045CF7C;       /* (small data) what a piece is started with */
extern u8 g_00442900[], g_00442870[];    /* the second class's body material and shape */
extern float g_00442930[];               /* and its other body parameters */
extern u32 g_0045D2C0;                   /* (small data) the camera drawn for */
extern u32 g_0045D2FC;                   /* (small data) the ball models */

/* |x| by its sign bit. */
#ifdef SW2E_PC
#define f_absbit(x) fabsf(x)
#else
static inline float f_absbit(float x)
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

/* The absolute value of a float. */
#ifdef SW2E_PC
#define f_abs(a) fabsf(a)
#else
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
#endif

/* Whether `x` is zero, give or take 0.0001. */
static inline int near_zero(float x)
{
    return !(0.0001f <= f_absbit(x));
}


/* 0x002DCFA0, 0x144 bytes, matching. Draw function of the tipping classes: each part still attached
 * (record +0x44 mask) with its part matrix (0x002DC650) moved by its offset, times the record's
 * matrix, strength +0x40. */
void func_002DCFA0(u8 *o)
{
    u32 n;
    float m[4][4];
    float turn[4][4];
    u8 *from;
    float *to;
    u8 *obj = PS2_LOADP(u8 *, o + 0x14);
    u8 *rec = PS2_LOADP(u8 *, o + 0x10);
    u32 i;
    u32 mask = *(u32 *)(rec + 0x44);
    u8 *part;

    part = func_001FF140((u16)func_001FF120(*(u16 *)(obj + 0x54)));
    n = *(u16 *)(part + 4);
    for (i = 0, part += 0x30; i < n; i++, part = func_001FF230(part)) {
        if ((mask & 1 << i) != 0) {
            func_002DC650(part, (u8)func_00245DB0(PS2_ADDR(obj), i), turn[0]);
            to = m[0];
            from = part + 0x10;
            m4_move(to, turn, from);
            m4_mul(to, rec, to);
            DRAW_PART(obj, *(u16 *)part, m, *(float *)(rec + 0x40));
        }
    }
}

/* A rigid body object of rigid_body.c on the stack. */
typedef struct {
    float turn[4][4], back[4][4];    /* (both ways) */
    u8 pad_80[0x90];
    ps2ptr state, box;               /* +0x110 */
    u32 material, shape;
    float k;                         /* +0x120 (?) */
    float sound;                     /* sound scale */
    u32 pad_128, cached;
} Body;

/* The record's draw matrix: `m` with the box centre moved to the origin first (`t`: work matrix). */
static inline void centre_on(void *rec, void *m, const void *centre, float t[4][4])
{
    m4_unit(t);
    v4_sub(t[3], t[3], centre);
    t[3][3] = 1.0f;
    m4_mul(rec, m, t);
}

/* Only the spin `w` about the hinge axis stays, and no speed `v` along it (`along`: work vector). */
static inline void keep_hinge(float *w, float *v, const float *axis, float *along)
{
    float k;

    v4_scale(w, axis, v_dot(w, axis));
    k = v_dot(v, axis);
    v4_scale(along, axis, k);
    v4_sub(v, v, along);
}

/* The same on xyz only (the axis's w kept). */
static inline void keep_hinge3(float *w, float *v, const float *axis, float *along)
{
    float k;

    v3_scale(w, axis, v_dot(w, axis));
    k = v_dot(v, axis);
    v3_scale(along, axis, k);
    v4_sub(v, v, along);
}

/* The shape class's deepest-point function (+0xC) of body `b` along direction `dir`. */
static inline float body_deepest(Body *b, float *dir, float *out)
{
    return ((float (*)(u8 *, float *, float *))PS2_FUNC(*(u32 *)((u8 *)PS2_PTR(b->shape) + 0xC)))(
        (u8 *)b, dir, out);
}

/* How an object is hit over (class 0x004428E0). */
typedef struct {
    ps2ptr kind;                     /* {body parameters, time} */
    float kick, push, sink;          /* the parts' push, the body's, the pivot's depth */
    float reach;                     /* (squared) parts this near the hit fly off */
    ps2ptr from, to;                 /* the hit */
} TipHit;

/* A piece's state. */
typedef struct {
    float pos[4], turn[4], speed[4], spin[4];
} TipState;

extern u32 g_0045D604, g_0045D608;       /* (small data) free records of the two classes */
extern u32 g_0045CF70, g_0045CF74;       /* (small data) what a piece is started with */

/* 0x002DD130, 0x778 bytes, matching. Start function of class 0x004428E0: the object hit from a[5]
 * towards a[6] tips over as a rigid body. Takes a record (free list 0x0045D608, next +0xDC);
 * the box's long side picks the hinge axis (kept at +0xD4), the pivot sits on the ground below
 * the centre (minus a[3]); a push a[2] along the other side axis at the centre. Parts close to
 * the hit (squared distance under a[4]) fly off at once as pieces with a push a[1] along the
 * hit; the others stay attached (+0x44). a[0] points to {params, time limit}; params =
 * {+0x120 value, ?, material, shape class}. Returns the record or 0. */
int func_002DD130(u8 *o, int arg)
{
    u8 *prm;
    float zero;
    u8 *rec = (u8 *)PS2_PTR(g_0045D608);
    u8 *obj;
    float *to;
    u32 n;
    float *side;
    float t[4][4], centre[4], size[4], turn[4], q[4], along[4], at[4], away[4], kick[4], push[4];
    float dir[4];
    u8 *kind;
    TipHit *hit = (TipHit *)PS2_PTR(arg);
    float angle;
    Body body;
    TipState st;
    u32 id2;
    u32 mask;
    u8 *parts;
    float *axis;
    u8 *part;
    float m[4][4], pq[4], pos[4];
    float *state;
    float *from;
    u32 i;
    u32 id;
    u8 *box;
    u8 *piece;

    if (rec != 0)
        g_0045D608 = *(u32 *)(rec + 0xDC);
    to = PS2_LOADP(float *, &hit->to);
    from = PS2_LOADP(float *, &hit->from);
    if (rec != 0) {
        obj = PS2_LOADP(u8 *, o + 0x14);
        id = *(u16 *)(obj + 0x54);
        id2 = (u16)func_001FF120(id);
        {
            u32 ids[2] = {0, 0};

            ids[0] = *PS2_LOADP(u32 *, &hit->kind);
            kind = func_001FF140(id);
            parts = func_001FF140(id2);
            angle = *(float *)(obj + 0x50);

            /* the box's long side picks the hinge axis */
            v4_sub(size, kind + 0x20, kind + 0x10);
            axis = size[0] >= size[2] ? (float *)obj : (float *)(obj + 0x20);
            side = size[0] >= size[2] ? (float *)(obj + 0x20) : (float *)obj;
            PS2_STOREP(float *, rec + 0xD4, axis);

            /* centre, pivot on the ground below it, start state */
            v4_lerp(rec + 0x50, kind + 0x10, kind + 0x20, 0.5f);
            m4_apply(centre, obj, rec + 0x50);
            v4_copy(rec + 0x60, PS2_PTR(SPAD_ZERO));
            *(float *)(rec + 0x64) = func_001F2B70((u8 *)centre) - centre[1] - hit->sink;
            m4_apply(rec + 0x60, obj, rec + 0x60);
            v4_add(rec + 0x70, rec + 0x60, rec + 0x50);
            *(float *)(rec + 0x6C) = 1.0f;
            m4_apply(rec + 0x80, obj, rec + 0x70);
            v4_scale(turn, PS2_PTR(SPAD_UP), angle);
            func_002BA300(q, turn);
            v4_copy(rec + 0x90, centre);
            v4_copy(rec + 0xA0, q);
            v4_copy(rec + 0xB0, PS2_PTR(SPAD_ZERO));
            v4_copy(rec + 0xC0, PS2_PTR(SPAD_ZERO));

            /* hit direction and the pushes */
            v4_sub(away, to, from);
            v4_normal(dir, away);
            zero = 0.0f;
            v_dot(dir, to);          /* (unused, as in the original) */
            v3_scale(kick, dir, hit->kick);
            if (!(v_dot(dir, side) < zero))
                v3_scale(push, side, hit->push);
            else
                v3_scale(push, side, -hit->push);

            state = (float *)(rec + 0x90);
            PS2_STOREP(float *, &body.state, state);
            PS2_STOREP(u8 *, &body.box, kind + 0x10);
            prm = (u8 *)PS2_PTR(ids[0]);
            body.material = *(u32 *)(prm + 8);
            body.shape = *(u32 *)(prm + 0xC);
            body.sound = 0;
            body.k = *(float *)prm;
            body.cached = 0;
            func_002BA140(body.turn[0], body.back[0], state + 4);
            v4_sub(at, to, rec + 0x50);
            func_002BB270((u8 *)&body, ZERO, push);
            keep_hinge3((float *)(rec + 0xC0), (float *)(rec + 0xB0), axis, along);
            func_002BB1C0((u8 *)&body, (float *)(rec + 0x60));

            /* parts near the hit fly off */
            mask = 0;
            n = *(u16 *)(parts + 4);
            for (i = 0, part = parts + 0x30; i < n; i++, part = func_001FF230(part)) {
                box = func_00207DC0(*(u16 *)part);
                if (box != 0) {
                    int k = (u8)func_00245DB0(PS2_ADDR(obj), i);

                    v4_sub(size, box + 0x10, box);
                    v4_scale(size, size, 0.5f);
                    func_002DC650(part, k, m[0]);
                    func_002BA3E0(pq, m[0]);
                    v4_add(pos, part + 0x10, m[3]);
                    pos[3] = 1.0f;
                    m4_apply(st.pos, obj, pos);
                    v4_sub(at, to, st.pos);
                    func_002B9F40(st.turn, q, pq);
                    PS2_STOREP(float *, &body.state, state = st.pos);
                    PS2_STOREP(u8 *, &body.box, box);
                    body.cached = 0;
                    func_002BA140(body.turn[0], body.back[0], state + 4);
                    m4_apply(at, body.back, at);
                    if (func_002BB7E0(size, at) < hit->reach) {
                        ids[1] = PS2_ADDR(part);
                        piece = START_PIECE(obj, g_004428C0, ids);
                        if (piece != 0) {
                            v4_copy(st.speed, PS2_PTR(SPAD_ZERO));
                            v4_copy(st.spin, PS2_PTR(SPAD_ZERO));
                            body_deepest(&body, dir, at);
                            func_002BB270((u8 *)&body, at, kick);
                            func_00118AC0((u32 *)(piece + 0x10), (u8 *)&st, 0x40);
                        }
                    } else {
                        mask |= 1 << i;
                    }
                }
            }

            *(float *)(rec + 0xD0) = 0.0f;
            *(float *)(rec + 0x40) = 0.8f;
            *(u32 *)(rec + 0x44) = mask;
            *(u32 *)(rec + 0xD8) = hit->kind;
            func_002BB490(rec + 0x90, rec);
            centre_on(rec, rec, rec + 0x50, t);
        }
    }
    return PS2_ADDR(rec);
}

/* All the parts still attached fly off with the body's own motion. */
static inline void parts_off(u8 *rec, float *state, u8 *obj, int id, u32 *ids)
{
    float q[4], pos[4], turn[4][4];
    u32 n, i, mask;
    u8 *part, *o;

    part = func_001FF140(id);
    mask = *(u32 *)(rec + 0x44);
    n = *(u16 *)(part + 4);
    for (i = 0, part += 0x30; i < n; i++, part = func_001FF230(part)) {
        if ((mask & 1 << i) != 0) {
            ids[1] = PS2_ADDR(part);
            o = START_PIECE(obj, g_004428C0, ids);
            if (o != 0) {
                func_002DC650(part, (u8)func_00245DB0(PS2_ADDR(obj), i), turn[0]);
                func_002BA3E0(q, turn[0]);
                v4_add(pos, part + 0x10, turn[3]);
                pos[3] = 0.0f;
                m4_apply(pos, rec, pos);
                func_002BA5A0(state, pos, (float *)(o + 0x30));
                v4_copy(o + 0x40, PS2_PTR(SPAD_ZERO));
                v4_add(o + 0x10, rec + 0x30, pos);
                func_002B9F40((float *)(o + 0x20), state + 4, q);
            }
        }
    }
    BREAK_SOUND(id, rec + 0x30);
    BREAK_FX(id, rec + 0x30);
}

/* A step of the body: it moves and touches the ground, the draw matrix follows, the spin stays about
 * the hinge axis and the pivot point is stopped. */
static inline void tip_step(float dt, u8 *rec, u8 *kind, u32 params)
{
    u8 *prm;
    Body body;
    float m[4][4], t[4][4], along[4], at[4], d[4], *axis;

    axis = PS2_LOADP(float *, rec + 0xD4);
    PS2_STOREP(u8 *, &body.state, rec + 0x90);
    prm = (u8 *)PS2_PTR(params);
    PS2_STOREP(u8 *, &body.box, kind + 0x10);
    body.material = *(u32 *)(prm + 8);
    body.shape = *(u32 *)(prm + 0xC);
    body.sound = 0;
    body.k = *(float *)prm;
    body.cached = 0;
    BODY_MOVE((u8 *)&body, dt);
    BODY_TOUCH((u8 *)&body, dt);
    func_002BB490(rec + 0x90, (u8 *)m);
    centre_on(rec, m, rec + 0x50, t);
    keep_hinge((float *)(rec + 0xC0), (float *)(rec + 0xB0), axis, along);
    m4_apply(at, m, rec + 0x60);
    v4_sub(d, rec + 0x80, at);
    v3_scale(d, d, 0.5f);
    v4_add(rec + 0x90, rec + 0x90, d);
    func_002BB1C0((u8 *)&body, (float *)(rec + 0x60));
}

/* 0x002DD8D0, 0x418 bytes, matching. Update function of class 0x004428E0 (step `dt`): past the time limit
 * (record +0xD8 -> {params, limit}) the attached parts fly off (returns 1, done); before, the
 * body moves and touches the ground, the draw matrix follows, the spin stays about the hinge
 * axis, the body drifts halfway to the pivot's target and the pivot point is stopped. */
int func_002DD8D0(float dt, u8 *o)
{
    u8 *obj = PS2_LOADP(u8 *, o + 0x14);
    u8 *rec = PS2_LOADP(u8 *, o + 0x10);
    u32 *lim = PS2_LOADP(u32 *, rec + 0xD8);
    int id = *(u16 *)(obj + 0x54);
    u32 ids[2] = {0, 0};

    ids[0] = lim[0];
    *(float *)(rec + 0xD0) += dt;
    if (!(*(float *)(rec + 0xD0) <= *(float *)&lim[1])) {
        parts_off(rec, (float *)(rec + 0x90), obj, (u16)func_001FF120(id), ids);
        return 1;
    }
    tip_step(dt, rec, func_001FF140(id), ids[0]);
    return 0;
}

/* 0x002DDD30, 0x880 bytes, matching. Start function of class 0x00442910: the object hit at a[1] from a[0]
 * falls over away from the hit. Takes a record (free list 0x0045D604, next +0xBC); the hit side
 * (the box face nearest the hit in object space) gives the pivot edge on the ground and the
 * hinge axis (+0xB4); body parameters from 0x00442930. Parts in front of the object's centre
 * plane (within 100) and above a[0]'s height fly off as pieces pushed 25000 along the
 * horizontal hit direction at their deepest point; the others stay attached (+0x44). Returns
 * the record or 0. */
int func_002DDD30(u8 *o, int arg)
{
    ps2ptr *hit = (ps2ptr *)PS2_PTR(arg);
    u32 ids[2];
    float inv[4][4], t[4][4], local[4], centre[4], size[4], turn[4], q[4], along[4], foot[4];
    float pivot[4], ground[4], at[4], away[4], kick[4], none[4], dir[4], out[4];
    u32 mask;
    Body body;
    float *state;
    u8 *rec = (u8 *)PS2_PTR(g_0045D604);
    u8 *obj;
    u8 *kind;
    float pos[4], m[4][4], pq[4];
    u8 *parts;
    u8 *part;
    u8 *box;
    u8 *piece;
    float *from;
    float *to;
    float *axis;
    float angle;
    float front;
    u32 id;
    u32 id2;
    u32 n;
    u32 i;

    if (rec != 0)
        g_0045D604 = *(u32 *)(rec + 0xBC);
    from = PS2_LOADP(float *, &hit[0]);
    to = PS2_LOADP(float *, &hit[1]);
    if (rec != 0) {
        obj = PS2_LOADP(u8 *, o + 0x14);
        id = *(u16 *)(obj + 0x54);
        id2 = (u16)func_001FF120(id);
        ids[0] = g_0045CF70;
        ids[1] = g_0045CF74;
        kind = func_001FF140(id);
        parts = func_001FF140(id2);
        angle = *(float *)(obj + 0x50);
        v4_lerp(rec + 0x50, kind + 0x10, kind + 0x20, 0.5f);
        v4_sub(size, kind + 0x20, kind + 0x10);

        /* the hit point in box-centre space */
        m4_inverse(inv, obj);
        v4_sub(inv[3], inv[3], rec + 0x50);
        inv[3][3] = 1.0f;
        m4_apply(local, inv, to);

        /* pivot on the box face nearest the hit, at the centre's height */
        v4_copy(pivot, PS2_PTR(SPAD_UNIT_W));
        pivot[1] = *(float *)(rec + 0x54);
        if (!(f_abs(local[0]) < f_abs(local[2]))) {
            pivot[2] = *(float *)(rec + 0x58);
            axis = (float *)(obj + 0x20);
            if (!(local[0] <= 0.0f)) {
                pivot[0] = *(float *)(kind + 0x10);
                v4_copy(out, obj);
            } else {
                pivot[0] = *(float *)(kind + 0x20);
                v4_scale(out, obj, -1.0f);
            }
        } else {
            pivot[0] = *(float *)(rec + 0x50);
            axis = (float *)obj;
            if (!(local[2] <= 0.0f)) {
                pivot[2] = *(float *)(kind + 0x18);
                v4_copy(out, obj + 0x20);
            } else {
                pivot[2] = *(float *)(kind + 0x28);
                v4_scale(out, obj + 0x20, -1.0f);
            }
        }
        PS2_STOREP(float *, rec + 0xB4, axis);
        m4_apply(ground, obj, pivot);
        pivot[1] += func_001F2B70((u8 *)ground) - ground[1];
        v4_sub(rec + 0x60, pivot, rec + 0x50);

        /* start state */
        m4_apply(centre, obj, rec + 0x50);
        front = v_dot(out, centre);
        v4_scale(turn, PS2_PTR(SPAD_UP), angle);
        func_002BA300(q, turn);
        state = (float *)(rec + 0x70);
        v4_copy(state, centre);
        v4_copy(rec + 0x80, q);
        v4_copy(rec + 0x90, PS2_PTR(SPAD_ZERO));
        v4_copy(rec + 0xA0, PS2_PTR(SPAD_ZERO));

        /* horizontal hit direction */
        v4_sub(away, from, to);
        away[1] = 0.0f;
        v4_normal(dir, away);
        v3_scale(kick, dir, 25000.0f);
        v3_scale(none, out, 0.0f);

        PS2_STOREP(float *, &body.state, state);
        PS2_STOREP(u8 *, &body.box, kind + 0x10);
        body.material = *(u32 *)&g_00442930[2];
        body.shape = *(u32 *)&g_00442930[3];
        body.k = g_00442930[0];
        body.sound = 0.0f;
        body.cached = 0;
        func_002BA140(body.turn[0], body.back[0], state + 4);
        v4_sub(at, from, rec + 0x50);
        func_002BB270((u8 *)&body, ZERO, none);
        keep_hinge3((float *)(rec + 0xA0), (float *)(rec + 0x90), axis, along);
        m4_apply(foot, body.turn, rec + 0x60);
        func_002BB1C0((u8 *)&body, foot);

        /* parts in front fly off */
        n = *(u16 *)(parts + 4);
        mask = 0;
        for (i = 0, part = parts + 0x30; i < n; i++, part = func_001FF230(part)) {
            box = func_00207DC0(*(u16 *)part);
            if (box != 0) {
                float high = *(float *)(box + 0x14) - *(float *)(box + 4);

                func_002DC650(part, (u8)func_00245DB0(PS2_ADDR(obj), i), m[0]);
                v4_add(pos, part + 0x10, m[3]);
                pos[3] = 1.0f;
                m4_apply(pos, obj, pos);
                if (!(v_dot(out, pos) < front - 100.0f) && !(pos[1] + 0.5f * high < from[1])) {
                    ids[1] = PS2_ADDR(part);
                    piece = START_PIECE(obj, g_004428C0, ids);
                    if (piece != 0) {
                        func_002BA3E0(pq, m[0]);
                        v4_copy(piece + 0x10, pos);
                        func_002B9F40((float *)(piece + 0x20), q, pq);
                        v4_copy(piece + 0x30, PS2_PTR(SPAD_ZERO));
                        v4_copy(piece + 0x40, PS2_PTR(SPAD_ZERO));
                        state = (float *)(piece + 0x10);
                        PS2_STOREP(float *, &body.state, state);
                        PS2_STOREP(u8 *, &body.box, box);
                        body.cached = 0;
                        func_002BA140(body.turn[0], body.back[0], state + 4);
                        v4_sub(at, from, piece + 0x10);
                        body_deepest(&body, dir, at);
                        func_002BB270((u8 *)&body, at, kick);
                    }
                } else {
                    mask |= 1 << i;
                }
            }
        }

        *(float *)(rec + 0xB0) = 0.0f;
        *(float *)(rec + 0x40) = 0.8f;
        *(u32 *)(rec + 0x44) = mask;
        func_002BB490(rec + 0x70, rec);
        centre_on(rec, rec, rec + 0x50, t);
    }
    return PS2_ADDR(rec);
}

/* A step of the body: it moves and touches the ground, the draw matrix follows, the spin stays about
 * the hinge axis and the pivot point is stopped. */
static inline void fall_step(float dt, u8 *rec, u8 *kind)
{
    Body body;
    float along[4], at[4], m[4][4], t[4][4], *axis;

    axis = PS2_LOADP(float *, rec + 0xB4);
    PS2_STOREP(u8 *, &body.state, rec + 0x70);
    PS2_STOREP(u8 *, &body.box, kind + 0x10);
    body.material = PS2_ADDR(g_00442900);
    body.shape = PS2_ADDR(g_00442870);
    body.k = g_00442930[0];
    body.sound = 0;
    body.cached = 0;
    BODY_MOVE((u8 *)&body, dt);
    BODY_TOUCH((u8 *)&body, dt);
    func_002BB490(rec + 0x70, (u8 *)m);
    centre_on(rec, m, rec + 0x50, t);
    keep_hinge((float *)(rec + 0xA0), (float *)(rec + 0x90), axis, along);
    m4_apply(at, m, rec + 0x60);
    func_002BB1C0((u8 *)&body, at);
}

/* 0x002DE5D0, 0x3B0 bytes, matching. Update function of class 0x00442910 (step `dt`): after 0.95 the
 * attached parts fly off (returns 1, done); before, the body (parameters 0x00442930) moves and
 * touches the ground, the draw matrix follows, the spin stays about the hinge axis and the
 * pivot point is stopped. */
int func_002DE5D0(float dt, u8 *o)
{
    u8 *obj = PS2_LOADP(u8 *, o + 0x14);
    int id = *(u16 *)(obj + 0x54);
    u32 ids[2];
    u8 *rec = PS2_LOADP(u8 *, o + 0x10);

    *(float *)(rec + 0xB0) += dt;
    if (!(*(float *)(rec + 0xB0) <= 0.95f)) {
        ids[0] = g_0045CF78;
        ids[1] = g_0045CF7C;
        parts_off(rec, (float *)(rec + 0x70), obj, (u16)func_001FF120(id), ids);
        return 1;
    }
    fall_step(dt, rec, func_001FF140(id));
    return 0;
}

/* The time of a bursting object's record. */
#define BURST_TIME(o) (*(float *)(PS2_LOADP(u8 *, (o) + 0x10) + 4))

/* 0x002DEA00, 0x150 bytes, matching. Update function of the bursting class (0x00442950): time +4 grows by
 * `dt`, a creak (sound 0x70A at the object) every quarter; from 2.3 the object is marked broken
 * (+0x69 bits 0-2), bursts (0x002DED90, kind 0x7D) with its break effect at the box centre, and
 * the function returns 1 (done). */
int func_002DEA00(float dt, u8 *o)
{
    u8 *obj;
    int id;
    float c[4], t, old, *now;
    u8 *box;
    int fx;

    now = &BURST_TIME(o);
    old = *now;
    t = *(volatile float *)now + dt;
    *now = t;
    if ((int)(4.0f * old) != (int)(4.0f * t))
        func_002A6910(0x70A, 0, PS2_LOADP(u8 *, o + 0x14) + 0x40);
    if (!(t < 2.3f)) {
        obj = PS2_LOADP(u8 *, o + 0x14);
        id = *(u16 *)(obj + 0x54);
        fx = (u16)func_001FF120(id);
        box = func_001FF140(id);
        obj[0x69] |= 7;
        func_002DED90(obj, 0x7D);
        v4_lerp(c, box + 0x20, box + 0x10, 0.5f);
        m4_apply(c, obj, c);
        BREAK_FX(fx, c);
        return 1;
    }
    return 0;
}

/* `a` brought to -pi..pi. */
static inline float turn_part(float a)
{
    float n = (float)(int)(0.5f + a / 6.2831855f);

    a = 0.0f + a - 6.2831855f * n;
    a = f_max(a, -3.1415927f);
    return f_min(a, 3.1415927f);
}

/* 0x002DEB50, 0x1FC bytes, matching. Draw function of the bursting class: between times 1 and 2 the
 * object shakes sideways (across the view of the camera at 0x0045D2C0 + 0x1C0) by twice the
 * sine of a fast angle, the matrix translation moved for the draw only; else drawn plainly. */
void func_002DEB50(u8 *o)
{
    float t = *(float *)(PS2_LOADP(u8 *, o + 0x10) + 4);
    u8 *obj = PS2_LOADP(u8 *, o + 0x14), *cam, *at;
    float m[4][4], side[4], d[4], a;

    if (1.0f <= t && t < 2.0f) {
        cam = PS2_LOADP(u8 *, &g_0045D2C0);
        at = obj + 0x40;
        a = turn_part(81.68141f * (t - 1.0f));
        v4_sub(d, cam + 0x1C0, at);
        v4_normal(d, d);
        v4_cross(side, PS2_PTR(SPAD_UP), d);
        v4_scale(side, side, 2.0f * f_sin(a));
        m4_copy(m, obj);
        m4_move(obj, obj, side);
        func_001FF450(1.0f, obj);
        m4_copy(obj, m);
    } else {
        func_001FF450(1.0f, obj);
    }
}

typedef struct {
    u8 b[0x48];
} Model48;
typedef struct {
    u8 head[0x10];
    Model48 m[1];
} ModelTable;

extern u32 g_0045CF80, g_0045CF84;       /* (small data) what a piece is started with */

/* Ball model `k`. */
static inline u8 *ball_model(int k)
{
    Model48 *m = ((ModelTable *)PS2_PTR(g_0045D2FC))->m;

    return (u8 *)&m[k];
}

/* 0x002DED90, 0x280 bytes. Bursts map object `obj`: a projectile of kind `k` (table at
 * 0x0045D2FC + 0x10, 0x48 bytes each) from its position along (0, 0, 1)?, and every part flies
 * off as a piece from its place, outwards from the object's position at speed 1800 (none when
 * it sits on it), turned by the object's yaw. */
void func_002DED90(u8 *obj, int k)
{
    float rv[4], q[4], d[4], len;
    u8 *at;
    u32 n;
    u32 ids[2];
    u8 *kind;
    u8 *o;
    u8 *ball;
    u8 *parts;
    u32 id;

    ids[0] = g_0045CF80;
    ids[1] = g_0045CF84;
    id = *(u16 *)(obj + 0x54);
    func_001FF140(id);
    parts = func_001FF140((u16)func_001FF120(id));
    at = obj + 0x40;
    kind = ball_model(k);
    ball = func_00177ED0();
    v4_scale(rv, PS2_PTR(SPAD_UP), *(float *)(obj + 0x50));
    func_002BA300(q, rv);
    if (ball != 0)
        func_001ACA70(ball, kind, (float *)at, (float *)PS2_PTR(0x70000020), 0);

    n = *(u16 *)(parts + 4);
    parts += 0x30;
    for (; n != 0; n--) {
        ids[1] = PS2_ADDR(parts);
        o = START_PIECE(obj, g_004428C0, ids);
        if (o != 0) {
            m4_apply(o + 0x10, obj, parts + 0x10);
            v4_sub(d, o + 0x10, at);
            len = v_dist(d, PS2_PTR(SPAD_ZERO));
            if (near_zero(len))
                v4_copy(o + 0x30, PS2_PTR(SPAD_ZERO));
            else
                v4_scale(o + 0x30, d, 1800.0f / len);
            v4_copy(o + 0x20, q);
            v4_copy(o + 0x40, PS2_PTR(SPAD_ZERO));
        }
        parts = func_001FF230(parts);
    }
}

extern float g_004429F0[];               /* [0] the swing's speed, [1] its acceleration */
extern float g_004429FC[];               /* the start value */
extern u32 g_0045CF88;                   /* the record to take (a PS2 address) */

/* 0x002DF010, 0x78 bytes, matching. Swing angle at time `t`: asin(t * (a + b t / 2)) with a, b at
 * 0x004429F0 / 0x004429F4 (VU0 angle of (x, sqrt(1 - x^2))). */
float func_002DF010(float t)
{
    float x = t * (g_004429F0[0] + 0.5f * g_004429F0[1] * t);

    return f_angle(x, v_sqrt(1.0f - x * x));
}

/* 0x002DF090, 0x68 bytes, matching. Its rate: asin(a + b t). */
float func_002DF090(float t)
{
    float x = g_004429F0[0] + g_004429F0[1] * t;

    return f_angle(x, v_sqrt(1.0f - x * x));
}

/* 0x002DF100, 0x114 bytes, matching. Start function of class 0x00442990 (one at a time: the record at
 * 0x0045CF88 is taken and cleared): the record holds the object's matrix (+0x00), the first
 * part's matrix in world space (+0x50, part +0x94), a start value -0x004429FC (+0x90), all parts
 * but the first attached (+0x44 = -2) and strength 1 (+0x40). Returns the record or 0. */
int func_002DF100(u8 *o)
{
    u8 *rec, *obj, *part, *m, *at;

    rec = (u8 *)PS2_PTR(g_0045CF88);
    if (rec != 0)
        g_0045CF88 = 0;
    if (rec != 0) {
        obj = (u8 *)PS2_PTR(U32(o, 0x14));
        part = func_001FF140(func_001FF120(*(u16 *)(obj + 0x54)) & 0xFFFF);
        part += 0x30;
        U32(rec, 0x94) = PS2_ADDR(part);
        m = rec + 0x50;
        at = part + 0x10;
        m4_move(m, PS2_PTR(SPAD_IDENTITY), at);
        m4_mul(m, obj, m);
        m4_copy(rec, obj);
        F32(rec, 0x90) = -g_004429FC[0];
        U32(rec, 0x44) = 0xFFFFFFFE;
        F32(rec, 0x40) = 1.0f;
    }
    return PS2_ADDR(rec);
}
