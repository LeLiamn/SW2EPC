/*
 * camera.c - the battle camera (original source file unknown; from 0x00161490, after
 * scene_initialize.c).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses. Units are reached by offset as in unit.c.
 *
 * Range 0x00161490-0x0016467C. The camera follows a unit from behind: its eye sits at a
 * distance behind the unit's facing, pitched up by an angle that follows the slope of the ground,
 * kept above the ground and out of the scenery (ray tests). Other views: turning to a set yaw,
 * looking down at a beaten unit, between two units, a motion-driven camera, the slow-motion duel
 * view; func_00164440 picks the view each frame and adds the shake. The camera's state (an
 * array of words) holds: +0 the 3D camera object (eye at +0x1C0, target at +0x1D0, view angle
 * +0x224), +4 the unit, +8 the yaw, +0xC the distance, +0x14 the height offset, +0x18 a timer,
 * +0x20 / +0x24 / +0x2C other units, +0x28 a camera motion (frame +0x30), +0x38 the slope angle,
 * +0x3C flags, +0x40 the shake, +0x90 / +0xB0 / +0xC0 the targets and eye kept, +0xE0 a set eye.
 */

#define SW2E_FILE_CAMERA_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#ifndef SW2E_PC
#pragma always_inline on            /* the vector helpers are inlined whatever their size */
#endif
#include "sw2e_asm.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;

#define U8(o, off)  (*(u8 *)((u8 *)PS2_ANYPTR(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)PS2_ANYPTR(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)PS2_ANYPTR(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

#define PI     3.1415927f
#define TWO_PI 6.2831855f

typedef u8 Unit;

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define BIT(o, off, n) (((Bits8 *)((u8 *)PS2_ANYPTR(o) + (off)))->f##n)

#define ACT(u) PTR(u, 0x210)
#define ZERO4 ((float *)PS2_PTR(0x700000C0))        /* (scratchpad) the zero vector */
#define UNIT ((float *)PS2_PTR(0x70000000))         /* (scratchpad) the unit matrix */

float sqrtf(float x);
float fabsf(float x);
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 (atan2?) */
void vu0_sincos(float a, float *s, float *c);    /* VU0 micro subroutine 0x20 */

extern float g_004064A0[4];              /* the model's forward vector */
extern float g_00424D00[4];              /* the up vector */
/* battle flags (2: two players) */
#ifndef SW2E_PC
extern u32 g_00669F60[];
#define g_00669F60 (g_00669F60[0])
#else
extern u32 g_00669F60;
#endif
/* (small data) camera settings */
extern float g_0045CE58, g_0045CE5C, g_0045CE60, g_0045CE64, g_0045CE68, g_0045CE6C;
extern float g_0045CE70, g_0045CE80, g_0045CE84;
extern u8 g_0045CE8C, g_0045CE90;
extern float g_0045D568;

float func_0029DEF0(float *pos, int a);          /* the ground's height under `pos` */
void func_0029DF20(float angle, float m[4][4], float *axis);   /* a rotation about `axis` */
void func_0029DD40(void *out, void *to, void *last, void *cur, float rate, float dt);
int func_00162C30(int *cam, float *eye, float *target, float *closeness, int free);
void func_00164440(float a, float b, int *cam);

#ifndef SW2E_PC
/* f_angle with its arguments in the usual order (this file's OUT_LAST reverses the shared one's). */
static inline float f_angle_xz(float x, float z)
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
#undef f_angle
#define f_angle(x, z) f_angle_xz(x, z)

/* The smaller one (the argument evaluated last comes first here). */
static inline float f_min_ab(float b, float a)
{
    float r;

    asm {
        min.s r, a, b
    }
    return r;
}
#undef f_min
#define f_min(a, b) f_min_ab(b, a)

/* The absolute value (inline assembly in the original). */
static inline float f_abs(float a)
{
    float r;

    asm volatile {
        abs.s r, a
    }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif

/* `c` kept at or above / at or below the limit `a`. */
static inline float clamp_min(float a, float c)
{
    if (a > c)
        return a;
    return c;
}

static inline float clamp_max(float a, float c)
{
    if (a > c)
        return c;
    return a;
}

/* 0x00161490, 0x8C bytes, matching. The point a camera looks at on a unit (its centre; on foot while
 * running, at its feet); 0 for a rider whose mount is not set up. */
/* A 16-byte vector copied as one quadword. */
#ifdef SW2E_PC
typedef struct { u32 w[4]; } Q16C;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16C;
#endif

static int func_00161490(float *out, Unit *u)
{
    float h = F32(PTR(u, 0x114), 0x80);
    u32 f;
    Unit *m;

    v4_copy(out, u + 0x90);
    f = U32(ACT(u), 0x18);
    if (f & 0x8000000) {
        m = PTR(u, 0x288);
        if (m != 0 && PTR(m, 0x11C) != 0 && ((Bits8 *)(m + 0x198))->f1)
            return 1;
        return 0;
    }
    if (f & 0x80)
        out[1] = F32(u, 0x44) - h;
    return 1;
}

/* 0x00161520, 0xE0 bytes, matching. A unit's forward direction: from its yaw, or (with a model) its root
 * node's, flattened. */
void func_00161520(float *out, Unit *u)
{
    Q16C ahead = *(const Q16C *)g_004064A0;

    if (PTR(u, 0x11C) != 0) {
        m4_apply(out, func_0016A170(u, 0), &ahead);
        out[1] = 0.0f;
        v4_normal(out, out);
    } else {
        f_sincos(F32(u, 0x54), &out[0], &out[2]);
        out[1] = 0.0f;
        out[3] = 0.0f;
    }
}

/* 0x00161600, 0x44 bytes, matching. That direction's angle. */
float func_00161600(Unit *u)
{
    float v[4];

    func_00161520(v, u);
    return f_angle(v[0], v[2]);
}

/* 0x00161650, 0x138 bytes, matching. The ground under `from` (*ground) and the lowest height the ground
 * between `from` and `eye` asks for (*low: four samples, the rise scaled by distance). */
void func_00161650(float *eye, float *from, float *low, float *ground)
{
    float step[4], p[4];
    int i;

    *ground = func_0029DEF0(from, 1);
    v4_sub(step, eye, from);
    step[1] = 0.0f;
    v4_scale(step, step, 0.25f);
    v4_copy(p, from);
    p[1] = *ground;
    *low = 100000.0f;
    for (i = 0; i < 4; i++) {
        float v;

        v4_add(p, p, step);
        p[1] = eye[1];
        p[1] = func_0029DEF0(p, 0);
        v = *ground + (p[1] - *ground) / (float)(i + 1) * 4.0f;
        if (*low > v)
            *low = v;
    }
}

/* 0x00161790, 0x5F4 bytes, matching. Places the eye from the target: the pitch (by mode, mount, two
 * players, the action) plus the slope angle (followed at 0.1 degree a frame; the original also
 * lowers it when the difference is small and positive), the eye turned up by it about the side
 * axis, kept above the ground, and lowered by `scale` (looking up) by the setting's way. Whether
 * the ground pushed the eye. */
int func_00161790(Unit *u, float scale, int *cam, float *eye, float *target, int mode)
{
    float ground, low, side[4], d[4], v[4], m[4][4], pitch, cur, delta;
    int hit = 0;
    int c4, c3;
    if (scale > 0.9f)
        scale = 0.9f;
    eye[1] = target[1];
    func_00161650(eye, target, &low, &ground);
    if (mode != 0) {
        if (U32(ACT(u), 0x18) & 0x8000000)
            pitch = g_0045CE6C;
        else
            pitch = g_0045CE5C;
    } else {
        if (U32(ACT(u), 0x18) & 0x8000000)
            pitch = g_0045CE68;
        else
            pitch = g_0045CE58;
    }
    if (g_00669F60 & 2)
        pitch = pitch * 0.5f;
    if (U32(ACT(u), 0x1C) & 1)
        pitch = pitch + 0.34906587f;
    else if (U32(ACT(u), 0x1C) & 0x40000)
        pitch = pitch - 0.08726647f;
    v4_sub(d, target, eye);
    d[1] = 0.0f;
    v4_cross(side, d, g_00424D00);
    v4_normal(side, side);
    delta = g_0045CE80 * f_angle(ground - low, v_distxz(d, ZERO4));
    cur = F32(cam, 0x38);
    delta -= cur;
    if (delta < 0.0017453294f)
        F32(cam, 0x38) = cur - 0.0017453294f;
    else if (delta > 0.0017453294f)
        F32(cam, 0x38) = F32(cam, 0x38) + 0.0017453294f;
    else
        F32(cam, 0x38) = cur + delta;
    pitch = clamp_max(1.5707964f, clamp_min(0.0f, F32(cam, 0x38) + pitch));
    func_0029DF20(-1.0f * pitch, m, side);
    v4_sub(v, eye, target);
    m4_apply(v, m, v);
    v4_add(eye, v, target);
    if (eye[1] > low - 50.0f) {
        eye[1] = low - 50.0f;
        hit = 1;
    }
    target[1] = target[1] + F32(cam, 0x14);
    if (U32(ACT(u), 0x1C) & 0x40000)
        target[1] = target[1] - 120.0f;
    if (U32(ACT(u), 0x18) & 0x8000000) {
        c4 = 0;
        c3 = 0;
    } else {
        c4 = g_0045CE8C;
        c3 = g_0045CE90;
    }
    if (BIT(cam, 0x3C, 1)) {
        float to[4];

        eye[1] = F32(PS2_PTR(cam[0]), 0x1C4);
        v4_sub(to, eye, target);
        v4_normal(to, to);
        v4_scale(to, to, g_0045CE60);
        v4_add(eye, target, to);
    } else if (f_abs(scale) > 0.0001f) {
        if (mode != 0) {
            if (c3 == 0) {
                eye[1] = eye[1] - g_0045CE60 * scale;
            } else if (c3 == 1) {
                eye[1] = eye[1] - 100.0f * scale;
                target[1] = target[1] - 100.0f * scale;
                target[1] = f_max(target[1], eye[1]);
            } else {
                eye[1] = eye[1] - 300.0f * scale;
            }
        } else {
            if (c4 == 0) {
                eye[1] = eye[1] - g_0045CE60 * scale;
            } else if (c4 == 1) {
                eye[1] = eye[1] - 100.0f * scale;
                target[1] = target[1] - 100.0f * scale;
                if ((U32(ACT(u), 0x1C) & 0x40000) == 0)
                    target[1] = f_max(target[1], eye[1]);
            } else {
                eye[1] = eye[1] - 300.0f * scale;
            }
        }
    }
    return hit;
}

/* 0x00161D90, 0x80 bytes, matching. The camera's distance (the setting on foot or mounted), eased from
 * `cur` by at most 1 a frame unless `at_once`. */
static float func_00161D90(Unit *u, float cur, int at_once)
{
    float d = (U32(ACT(u), 0x18) & 0x8000000) != 0 ? g_0045CE70 : g_0045CE60;
    float t;

    if (at_once != 0)
        return d;
    t = d - cur;
    if (t < -1.0f)
        t = -1.0f;
    else if (t > 1.0f)
        t = 1.0f;
    return cur + t;
}

/* 0x00161E10, 0x314 bytes, matching. Starts a camera on unit `u` (and its mount): the unit (and mount)
 * settled, the eye placed behind it at the distance, the camera object's eye and target, and 30
 * steps of the camera's smoothing. */
void func_00161E10(int *cam, Unit *u, u8 *obj)
{
    Unit *m = PTR(u, 0x288);
    float x, eye[4], target[4], fwd[4], h, back;
    int k;

    if (m != 0 && BIT(u, 0x198, 1)) {
        func_00164DA0(m, 1);
        func_00178AC0(m);
        func_00166A00(m);
        func_00178AC0(m);
        func_001688D0(m);
        if (PTR(m, 0x11C) != 0)
            func_0014D560(PTR(m, 0x11C), 1, 0x3C);
    }
    func_00178AC0(u);
    func_00166A00(u);
    func_00178AC0(u);
    func_001688D0(u);
    if (PTR(u, 0x11C) != 0)
        func_0014D560(PTR(u, 0x11C), 0, 0x3C);
    v4_copy(target, u + 0x40);
    target[1] = target[1] - F32(PTR(u, 0x114), 0x80);
    h = (U32(ACT(u), 0x18) & 0x8000000) ? g_0045CE64 : g_0045D568;
    if (g_00669F60 & 2)
        h = h + 50.0f;
    target[1] = target[1] - h;
    F32(cam, 0xC) = func_00161D90(u, 0.0f, 1);
    v4_copy(eye, target);
    func_00161520(fwd, u);
    back = -F32(cam, 0xC);
    eye[0] = eye[0] + fwd[0] * back;
    eye[1] = eye[1] + fwd[1] * back;
    eye[2] = eye[2] + fwd[2] * back;
    eye[3] = 1.0f;
    h = g_0045CE84;
    if (g_00669F60 & 2)
        h = h * 0.3f;
    F32(cam, 0x14) = -1.0f * h;
    cam[6] = 0;
    cam[0] = (int)PS2_ADDR(obj);
    cam[1] = (int)PS2_ADDR(u);
    cam[7] = 0;
    U16(cam, 0x36) = 0;
    cam[0xF] = 0;
    cam[0xE] = 0;
    BIT(cam, 0x3C, 2) = 0;
    func_00162C30(cam, eye, target, &x, 0);
    func_00161790(u, x, cam, eye, target, 0);
    v4_copy(obj + 0x1C0, eye);
    v4_copy(obj + 0x1D0, target);
    v4_copy(&F32(cam, 0x90), target);
    v4_copy(&F32(cam, 0xB0), target);
    v4_copy(&F32(cam, 0xC0), eye);
    F32(cam, 0x10) = eye[1];
    cam[10] = 0;
    cam[0xC] = 0;
    cam[0xB] = 0;
    cam[8] = 0;
    cam[9] = 0;
    func_0017C0D0((unsigned int *)(cam + 0x10));
    for (k = 0; k < 0x1E; k++)
        func_00164440(1.0f, 50.0f, cam);
}

/* 0x00162130, 0x118 bytes, matching. Turns the camera to behind the unit (in 30 frames): by its model's
 * facing, or its yaw when mounted or in actions with flag 8. */
/* The camera's yaw set to `y` + PI, wrapped to -PI..PI. */
static inline void cam_face(int *cam, float y)
{
    y += PI;
    if (!(y <= PI))
        y -= TWO_PI;
    F32(cam, 8) = y;
}

void func_00162130(int *cam)
{
    Unit *u = (Unit *)PS2_PTR(cam[1]);

    cam[6] = 0x1E;
    if ((U32(ACT(u), 0x1C) & 8) != 0)
        cam_face(cam, F32(u, 0x54));
    else if ((U32(ACT((Unit *)PS2_PTR(cam[1])), 0x18) & 0x8000000) != 0)
        cam_face(cam, F32(u, 0x54));
    else
        cam_face(cam, func_00161600(u));
}

/* A ray (or swept sphere) test against the scenery (func_001F3930). */
typedef struct {
    SW2E_PFIELD(float *) from;
    SW2E_PFIELD(float *) to;
    SW2E_PFIELD(void *) who;
    float radius;
    float range;
    u32 pad;
    u32 result;              /* +0x18: low byte hit, bit 0x8000 a soft hit */
    float height;            /* +0x1C: the ceiling met */
    float hit[4];            /* +0x20 */
    float normal[4];         /* +0x30 */
} Ray;

extern float g_0045CE88;                 /* (small data) the height offset's rate */

float func_0029DD90(float a, float b, float c, float d, float e);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

/* A test from `from` to `to` (radius 30, range 100). */
static inline void ray_test(Ray *r, float *from, float *to)
{
    SW2E_PSET(r->from, from);
    SW2E_PSET(r->to, to);
    SW2E_PSET(r->who, 0);
    r->radius = 30.0f;
    r->range = 100.0f;
    func_001F3930((u8 *)r);
}

/* 0x00162250, 0x488 bytes, matching. The camera's target this frame (*out): the unit's point, lowered by
 * the height; the height offset (+0x14) moved by how much the unit runs across the view; the
 * target kept at +0x90 follows it outside a dead zone of (`mx`, `my`, `mz`) in view space
 * (150, 70, 50 during hits with flag 0x800; 100 high with flag 4). */
void func_00162250(float mx, float my, float mz, int *cam, float *out)
{
    float d[4], back[4], v[4], to_view[4][4], to_world[4][4], dt[4], view[4], h, yaw;
    u8 *obj = (u8 *)PS2_PTR(cam[0]);
    u8 *hit;

    if (func_00161490(out, (Unit *)PS2_PTR(cam[1])) == 0)
        v4_copy(out, (u8 *)PS2_PTR(cam[0]) + 0x1D0);
    h = (U32(ACT((Unit *)PS2_PTR(cam[1])), 0x18) & 0x8000000) ? g_0045CE64 : g_0045D568;
    if (g_00669F60 & 2)
        h = h + 50.0f;
    out[1] = out[1] - h;
    hit = PTR(ACT((Unit *)PS2_PTR(cam[1])), 0x14);
    if ((hit != 0 ? U16(hit, 0x1C) & 0x800 : 0) != 0) {
        mx = 150.0f;
        my = 70.0f;
        mz = 50.0f;
    }
    if (BIT(cam, 0x3C, 2))
        my = 100.0f;
    v4_sub(dt, out, obj + 0x1D0);
    v4_sub(view, obj + 0x1D0, obj + 0x1C0);
    if (PTR(ACT((Unit *)PS2_PTR(cam[1])), 0x14) != 0
        || (U32(ACT((Unit *)PS2_PTR(cam[1])), 0x18) & 0x40)
        || (U32(ACT((Unit *)PS2_PTR(cam[1])), 0x18) & 0x400)) {
        float s, r;

        r = 2.0f * g_0045CE88;
        s = *(float *)&cam[5];
        if (r < s)
            *(float *)&cam[5] = s - r;
        else if (-r > s)
            *(float *)&cam[5] = s + r;
        else
            *(float *)&cam[5] = 0.0f;
    } else if (1.0f < v_distxz2(dt, ZERO4) && (U32(ACT((Unit *)PS2_PTR(cam[1])), 0x18) & 0x80)) {
        dt[1] = 0.0f;
        view[1] = 0.0f;
        v4_normal(dt, dt);
        v4_normal(view, view);
        h = g_0045CE88 * v_dot(dt, view);
        *(float *)&cam[5] = *(float *)&cam[5] - h;
        *(float *)&cam[5] = clamp_max(0.0f, *(float *)&cam[5]);
        h = g_0045CE84;
        if (g_00669F60 & 2)
            h = h * 0.3f;
        *(float *)&cam[5] = clamp_min(-h, *(float *)&cam[5]);
    }
    v4_sub(back, obj + 0x1D0, obj + 0x1C0);
    v4_sub(d, out, cam + 0x24);
    yaw = f_angle(back[0], back[2]);
    m4_turn_y(to_view, UNIT, -1.0f * yaw);
    m4_turn_y(to_world, UNIT, yaw);
    m4_apply(v, to_view, d);
    func_0029DE30(mx, my, mz, v);
    m4_apply(v, to_world, v);
    v4_add(cam + 0x24, cam + 0x24, v);
    v4_copy(out, cam + 0x24);
}

/* 0x001626E0, 0x158 bytes, matching. Moves the camera object's target and eye towards `t` / `e` by the
 * smoothing helper (rates `a` / `b` over `d`); far from each other (more than 100), the eye's
 * height follows by its own rate `c`. The positions are kept for the next frame. */
void func_001626E0(int *cam, float *t, float *e, float a, float b, float c, float d)
{
    float ne[4], nt[4];
    u8 *obj = (u8 *)PS2_PTR(cam[0]);

    func_0029DD40(nt, t, cam + 0x2C, obj + 0x1D0, a, d);
    func_0029DD40(ne, e, cam + 0x30, obj + 0x1C0, b, d);
    if (v_distxz2(nt, ne) > 10000.0f)
        ne[1] = func_0029DD90(e[1], F32(cam, 0x10), F32(obj, 0x1C4), c, d);
    v4_copy(&F32(cam, 0xB0), t);
    v4_copy(&F32(cam, 0xC0), e);
    F32(cam, 0x10) = e[1];
    v4_copy(obj + 0x1C0, ne);
    v4_copy(obj + 0x1D0, nt);
}

/* 0x00162840, 0x2B8 bytes, matching. Looks for a free place for the eye when the scenery is in the way:
 * straight behind the unit at the same distance, or (if that is blocked) beside the obstacle
 * along its surface; the offset found goes to +0xD0 and is used for 15 frames (+0x36). */
int func_00162840(int *cam, float *eye, float *target)
{
    float d[4], back[4], p[4], side[4], q[4], dist;
    Ray r2, r1;
    Unit *u;

    v4_sub(d, target, eye);
    dist = v_dist(d, ZERO4);
    u = (Unit *)PS2_PTR(cam[1]);
    v4_scale(back, u + 0x70, -1.0f * dist);
    v4_add(p, back, target);
    ray_test(&r1, target, p);
    if ((u8)r1.result == 0) {
        v4_copy(cam + 0x34, back);
        v4_add(q, cam + 0x34, target);
        ray_test(&r2, q, eye);
        if ((u8)r2.result == 0) {
            U16(cam, 0x36) = 0xF;
            return 1;
        }
    } else {
        v4_cross(side, d, r1.normal);
        v4_cross(back, side, r1.normal);
        v4_normal(back, back);
        v4_scale(back, back, dist);
        v4_add(p, back, target);
        ray_test(&r1, target, p);
        if ((u8)r1.result == 0) {
            v4_copy(cam + 0x34, back);
            v4_add(q, cam + 0x34, target);
            ray_test(&r2, q, eye);
            if ((u8)r2.result == 0) {
                U16(cam, 0x36) = 0xF;
                return 1;
            }
        }
    }
    U16(cam, 0x36) = 0;
    return 0;
}

/* 0x00162B00, 0x124 bytes, matching. Pulls the eye in to where the ray hit the scenery; *closeness =
 * 1 - distance / the camera's distance (0 to 1); the height offset eases back by 5. */
void func_00162B00(int *cam, float *eye, float *target, Ray *r, float *closeness)
{
    float d = func_00161D90((Unit *)PS2_PTR(cam[1]), *(float *)&cam[3], 0), step, c;

    v4_copy(eye, r->hit);
    c = 1.0f - v_distxz(target, eye) / d;
    *closeness = clamp_min(0.0f, clamp_max(1.0f, c));
    step = 5.0f;
    c = *(float *)&cam[5];
    if (step < c)
        *(float *)&cam[5] = c - step;
    else if (-step > c)
        *(float *)&cam[5] = c + step;
    else
        *(float *)&cam[5] = 0.0f;
}

/* 0x00162C30, 0x418 bytes, matching. Keeps the scenery out of the view: the target pulled back to the
 * unit if a wall stands between; the free place found earlier followed for its 15 frames (the
 * eye moved there by at most 60 a frame, until the view turns less than 2 degrees); else the eye
 * pulled in in front of the obstacle (`free`: first look for a free place). Whether something
 * was in the way; *closeness for the pull. */
int func_00162C30(int *cam, float *eye, float *target, float *closeness, int free)
{
    Ray r;
    float p[4], a[4], d[4], v1[4], v2[4], len, x;

    *closeness = 0.0f;
    if (BIT(cam, 0x3C, 1)) {
        U16(cam, 0x36) = 0;
        return 0;
    }
    if (func_00161490(p, (Unit *)PS2_PTR(cam[1])) == 0)
    {
        float *from = (float *)((u8 *)PS2_PTR(cam[0]) + 0x1D0), *to = p;

        v4_copy(to, from);
    }
    ray_test(&r, p, target);
    if ((r.result & 0xFF) && !(r.result & 0x8000))
        v4_copy(target, p);
    if (free == 0)
        U16(cam, 0x36) = 0;
    if (U16(cam, 0x36) != 0) {
        v4_add(a, cam + 0x34, target);
        v4_sub(d, a, eye);
        len = v_distxz(d, ZERO4);
        if (len > 60.0f) {
            v4_div(d, d, len);
            v4_scale(d, d, 60.0f);
            v4_add(eye, d, eye);
        } else {
            v4_copy(eye, a);
        }
        ray_test(&r, target, eye);
        if ((u8)r.result == 0)
            U16(cam, 0x36) = U16(cam, 0x36) - 1;
        v4_sub(v1, target, a);
        v4_sub(v2, target, eye);
        x = f_angle(v1[0], v1[2]);
        x = x - f_angle(v2[0], v2[2]);
        if (x > PI)
            x = x - TWO_PI;
        else if (x < -PI)
            x = x + TWO_PI;
        x = f_abs(x);
        if (0.034906585f > x) {
            U16(cam, 0x36) = 0;
            return 1;
        }
    }
    if (0.0001f > v_dist2(eye, target))
        return 0;
    ray_test(&r, target, eye);
    if ((r.result & 0xFF) == 0 || (r.result & 0x8000))
        return 0;
    if (free != 0 && func_00162840(cam, eye, target) != 0)
        return 1;
    func_00162B00(cam, eye, target, &r, closeness);
    return 1;
}

/* A ground probe (func_001F2BF0): the area under a point. */
typedef struct {
    SW2E_PFIELD(float *) pos;
    u32 pad[6];
    u8 area;                 /* +0x1C */
    u8 pad2[0x23];
} Probe;

extern float g_0045CE74, g_0045CE78, g_0045CE7C;   /* (small data) the target's dead zone */

float func_0029DDE0(float cur, float prev, float want, float rate, float dt);

/* 0x00163050, 0x328 bytes, matching. The camera turning to a set yaw (+8) around the target: the eye's
 * direction from the target eased towards the yaw (rate 4), at the camera's distance (+0xC);
 * the turn timer (+0x18) runs out, or ends once within 5 degrees. */
void func_00163050(float dt, int *cam)
{
    float close, e[4], t[4], d[4], m[4][4], ang, want, left, turn;
    int hit = 0;
    u8 *obj = (u8 *)PS2_PTR(cam[0]);

    func_00162250(g_0045CE74, g_0045CE78, g_0045CE7C, cam, t);
    v4_sub(d, obj + 0x1C0, obj + 0x1D0);
    ang = f_angle(d[0], d[2]);
    want = func_0029DDE0(*(float *)&cam[2], *(float *)&cam[2], ang, 4.0f, dt);
    left = *(float *)&cam[2] - ang;
    if (left > PI)
        left = left - TWO_PI;
    else if (left < -PI)
        left = left + TWO_PI;
    turn = want - ang;
    if (turn > PI)
        turn = turn - TWO_PI;
    else if (turn < -PI)
        turn = turn + TWO_PI;
    m4_turn_y(m, UNIT, turn);
    m4_apply(d, m, d);
    v4_normal(d, d);
    v4_scale(d, d, *(float *)&cam[3]);
    v4_add(e, t, d);
    if (func_00162C30(cam, e, t, &close, 0) != 0)
        hit = 1;
    if ((hit | func_00161790((Unit *)PS2_PTR(cam[1]), close, cam, e, t, 0)) != 0)
        func_001626E0(cam, t, e, 6.0f, 6.0f, 3.0f, dt);
    else
        func_001626E0(cam, t, e, 6.0f, 6.0f, 1.0f, dt);
    left = f_abs(left);
    if (left < 0.08726647f)
        cam[6] = 0;
    else
        cam[6] = cam[6] - 1;
}

/* 0x00163380, 0x268 bytes, matching. The usual camera: behind the unit along the flat line from the eye
 * to the target, at the camera's distance (1.25 times for actions with flag 1); eased at 2.5
 * (4 when mounted), or 5 when the scenery was in the way. */
void func_00163380(float dt, int *cam)
{
    float close, e[4], t[4], f[4], dist, len;
    int hit = 0;
    u8 *obj = (u8 *)PS2_PTR(cam[0]);

    *(float *)&cam[3] = func_00161D90((Unit *)PS2_PTR(cam[1]), *(float *)&cam[3], 0);
    func_00162250(g_0045CE74, g_0045CE78, g_0045CE7C, cam, t);
    v4_sub(f, t, obj + 0x1C0);
    f[1] = 0.0f;
    len = v_dist(t, obj + 0x1C0);
    if (len > 0.0001f)
        v4_div(f, f, len);
    dist = *(float *)&cam[3];
    if (U32(ACT((Unit *)PS2_PTR(cam[1])), 0x1C) & 1)
        dist = dist * 1.25f;
    v4_scale(e, f, -1.0f * dist);
    v4_add(e, e, t);
    e[3] = 1.0f;
    if (func_00162C30(cam, e, t, &close, 1) != 0)
        hit = 1;
    if ((hit | func_00161790((Unit *)PS2_PTR(cam[1]), close, cam, e, t, 0)) != 0)
        func_001626E0(cam, t, e, 5.0f, 5.0f, 3.0f, dt);
    else if (U32(ACT((Unit *)PS2_PTR(cam[1])), 0x18) & 0x8000000)
        func_001626E0(cam, t, e, 4.0f, 4.0f, 1.0f, dt);
    else
        func_001626E0(cam, t, e, 2.5f, 2.5f, 1.0f, dt);
}

/* 0x001635F0, 0x1BC bytes, matching. The camera straight behind the unit's facing (func_00161520), for
 * actions that keep their direction; the height offset eases back to 0. */
void func_001635F0(float dt, int *cam)
{
    float close, e[4], t[4], f[4], s, r, back;
    Unit *u = (Unit *)PS2_PTR(cam[1]);
    int hit = 0;

    *(float *)&cam[3] = func_00161D90(u, *(float *)&cam[3], 0);
    func_00162250(g_0045CE74, g_0045CE78, g_0045CE7C, cam, t);
    r = 2.0f * g_0045CE88;
    s = *(float *)&cam[5];
    if (r < s)
        *(float *)&cam[5] = s - r;
    else if (-r > s)
        *(float *)&cam[5] = s + r;
    else
        *(float *)&cam[5] = 0.0f;
    func_00161520(f, u);
    back = -*(float *)&cam[3];
    e[0] = t[0] + f[0] * back;
    e[1] = t[1] + f[1] * back;
    e[2] = t[2] + f[2] * back;
    e[3] = 1.0f;
    if (func_00162C30(cam, e, t, &close, 0) != 0)
        hit = 1;
    if ((hit | func_00161790((Unit *)PS2_PTR(cam[1]), close, cam, e, t, 1)) != 0)
        func_001626E0(cam, t, e, 5.0f, 5.0f, 3.0f, dt);
    else
        func_001626E0(cam, t, e, 2.5f, 2.5f, 0.5f, dt);
}

/* 0x001637B0, 0x270 bytes, matching. The battle camera each frame: the mode for the unit's action (none
 * with flag 0x8000; turning while the timer +0x18 runs; behind the facing for actions with flag
 * 8, or 0x20000 / 0x100 kept from the previous action +0x1C; else the usual one); the view angle
 * (15 degrees, 10 with two players); then, if the eye went through the scenery, the eye kept
 * under the ceiling when it stays in the target's area. */
void func_001637B0(float dt, int *cam)
{
    float old[4];
    Ray r;
    float q[4];
    Probe p;
    u8 *obj = (u8 *)PS2_PTR(cam[0]);
    u8 *act;

    v4_copy(old, obj + 0x1C0);
    act = ACT((Unit *)PS2_PTR(cam[1]));
    if (!(U32(act, 0x1C) & 0x8000)) {
        if (cam[6] != 0) {
            func_00163050(dt, cam);
        } else if (act != 0 && (U32(act, 0x1C) & 8)) {
            func_00162130(cam);
        } else if (act != 0 && ((U32(act, 0x18) & 0x20000) || (U32(act, 0x18) & 0x100))) {
            if (cam[7] != 0 && ((U32(cam[7], 0x18) & 0x20000) || (U32(cam[7], 0x18) & 0x100)))
                func_001635F0(dt, cam);
            else
                func_00162130(cam);
        } else {
            func_00163380(dt, cam);
        }
    }
    if (g_00669F60 & 2)
        F32(obj, 0x224) = 0.17453294f;
    else
        F32(obj, 0x224) = 0.2617994f;
    F32(obj, 0x220) = 0.0f;
    cam[7] = (int)PS2_ADDR(act);
    if (((Bits8 *)&cam[0xF])->f1 && !(U32(act, 0x18) & 0x20))
        ((Bits8 *)&cam[0xF])->f1 = 0;
    SW2E_PSET(r.from, old);
    SW2E_PSET(r.to, &F32(obj, 0x1C0));
    SW2E_PSET(r.who, 0);
    r.radius = 30.0f;
    r.range = 100.0f;
    BIT(cam, 0x3C, 2) = 0;
    func_001F3930((u8 *)&r);
    if (r.result & 0x100) {
        u8 area;

        v4_copy(q, obj + 0x1C0);
        q[1] = q[1] + 100.0f;
        SW2E_PSET(p.pos, q);
        func_001F2BF0((unsigned char *)(&p));
        area = p.area;
        SW2E_PSET(p.pos, &F32(obj, 0x1D0));
        func_001F2BF0((unsigned char *)(&p));
        if (area == p.area)
        {
            F32(obj, 0x1C4) = f_min(6.0f + old[1], r.height);
        }
        BIT(cam, 0x3C, 2) = 1;
    }
}

typedef struct MotionState MotionState;

extern float g_004064B0[3][2];           /* view angle and +0x220 of the three two-unit views */

void func_0029EC70(float dt, int *cam);

/* 0x00163A20, 0x17C bytes, matching. The camera looking down at the unit's point (+0x90) from 300 away
 * along the flat line from it, at least 200 above it and 50 above the ground (Y points down);
 * eased at 0.25; the eye kept in front of the scenery. */
void func_00163A20(float dt, int *cam)
{
    float d[4], e[4], t[4], h;
    Ray r;
    u8 *u = (u8 *)PS2_PTR(cam[1]), *obj = (u8 *)PS2_PTR(cam[0]);

    v4_copy(t, u + 0x90);
    v4_sub(d, obj + 0x1C0, t);
    d[1] = 0.0f;
    v4_normal(d, d);
    v4_scale(d, d, 300.0f);
    v4_add(e, t, d);
    e[1] = F32(obj, 0x1C4);
    h = func_0029DEF0(e, 0);
    e[1] = t[1] - 200.0f;
    h -= 50.0f;
    if (h < e[1])
        e[1] = h;
    func_001626E0(cam, t, e, 0.25f, 0.25f, 0.25f, dt);
    ray_test(&r, &F32(obj, 0x1D0), &F32(obj, 0x1C0));
    if ((u8)r.result != 0)
        v4_copy(obj + 0x1C0, r.hit);
}

/* 0x00163BA0, 0x35C bytes, matching. The camera on two units (+4 and +0x2C): the target halfway between
 * them, 100 above the ground; the eye 400 to the side of the line between them, on the side
 * nearer the eye (the other one if the scenery is in the way), at least 50 above the ground. */
void func_00163BA0(float dt, int *cam)
{
    float half[4], mid[4], side[4], p[4], q[4], e[4], h;
    u8 *obj = (u8 *)PS2_PTR(cam[0]), *a = (u8 *)PS2_PTR(cam[1]), *b = (u8 *)PS2_PTR(cam[0xB]);
    v4_sub(half, a + 0x90, b + 0x90);
    v4_scale(half, half, 0.5f);
    v4_add(mid, half, b + 0x90);
    mid[1] = func_0029DEF0(mid, 1) - 100.0f;
    v4_cross(side, half, g_00424D00);
    v4_normal(side, side);
    v4_scale(p, side, 400.0f);
    v4_add(p, p, mid);
    v4_scale(q, side, -400.0f);
    v4_add(q, q, mid);
    if (v_distxz2(p, obj + 0x1C0) < v_distxz2(q, obj + 0x1C0)) {
        Ray to_p;

        ray_test(&to_p, mid, p);
        if ((u8)to_p.result != 0)
            v4_copy(e, q);
        else
            v4_copy(e, p);
    } else {
        Ray to_q;

        ray_test(&to_q, mid, q);
        if ((u8)to_q.result != 0)
            v4_copy(e, p);
        else
            v4_copy(e, q);
    }
    {
        Ray to_eye;

        ray_test(&to_eye, mid, e);
        if ((u8)to_eye.result != 0)
            v4_copy(e, obj + 0x1C0);
    }
    h = func_0029DEF0(e, 1);
    if (e[1] > h - 50.0f)
        e[1] = h - 50.0f;
    func_001626E0(cam, mid, e, 1.0f, 1.0f, 1.0f, dt);
}

/* 0x00163F00, 0x368 bytes, matching. A camera played from a motion (+0x28, frame +0x30): eye and target
 * (components 9-14) placed by the rotation +0xA0 and position +0x90, the view angle and +0x220
 * (15, 16); kept 50 above the ground. When the scenery stands between the unit and the eye or
 * the target, the camera goes back to where it was and the motion ends; it also ends with its
 * last frame. The unit (and +0x270) gets flag 8 at +0x199 meanwhile. */
void func_00163F00(float dt, int *cam)
{
    float v[4], o[8], m[4][4], t0[4], e0[4], h;
    Ray r;
    int cut = 0;
    u8 *obj = (u8 *)PS2_PTR(cam[0]);
    MotionState *motion;

    v4_copy(t0, obj + 0x1D0);
    v4_copy(e0, obj + 0x1C0);
    motion = (MotionState *)PS2_PTR(cam[0xA]);
    func_001479D0(*(float *)&cam[0xC], motion, o);
    m4_rot_pos(m, cam + 0x28, cam + 0x24);
    v[0] = o[0];
    v[1] = o[1];
    v[2] = o[2];
    v[3] = 0.0f;
    m4_apply(v, m, v);
    v4_add(obj + 0x1C0, v, cam + 0x24);
    v[0] = o[3];
    v[1] = o[4];
    v[2] = o[5];
    v[3] = 0.0f;
    m4_apply(v, m, v);
    v4_add(obj + 0x1D0, v, cam + 0x24);
    F32(obj, 0x224) = o[6];
    F32(obj, 0x220) = o[7];
    func_0029EC70(dt, cam);
    h = func_0029DEF0(&F32(obj, 0x1C0), 1) - 50.0f;
    if (h < F32(obj, 0x1C4))
        F32(obj, 0x1C4) = h;
    if (cam[1] != 0) {
        SW2E_PSET(r.from, &F32(PS2_PTR(cam[1]), 0x90));
        SW2E_PSET(r.to, &F32(obj, 0x1D0));
        SW2E_PSET(r.who, 0);
        r.radius = 30.0f;
        r.range = 0.0f;
        func_001F3930((u8 *)&r);
        if ((u8)r.result != 0) {
            cut = 1;
            if (g_00669F60 & 2)
                F32(obj, 0x224) = 0.17453294f;
            else
                F32(obj, 0x224) = 0.2617994f;
            F32(obj, 0x220) = 0.0f;
            v4_copy(obj + 0x1D0, t0);
            v4_copy(obj + 0x1C0, e0);
        }
        SW2E_PSET(r.from, &F32(PS2_PTR(cam[1]), 0x90));
        SW2E_PSET(r.to, &F32(obj, 0x1C0));
        SW2E_PSET(r.who, 0);
        r.radius = 30.0f;
        r.range = 0.0f;
        func_001F3930((u8 *)&r);
        if ((u8)r.result != 0) {
            cut = 1;
            if (g_00669F60 & 2)
                F32(obj, 0x224) = 0.17453294f;
            else
                F32(obj, 0x224) = 0.2617994f;
            F32(obj, 0x220) = 0.0f;
            v4_copy(obj + 0x1D0, t0);
            v4_copy(obj + 0x1C0, e0);
        }
        BIT(cam[1], 0x199, 3) = 1;
        if (PTR(PS2_PTR(cam[1]), 0x270) != 0)
            BIT(PTR(PS2_PTR(cam[1]), 0x270), 0x199, 3) = 1;
    }
    *(float *)&cam[0xC] = *(float *)&cam[0xC] + dt;
    if (cut || (float)(U32(PS2_LOADP(u8 *, PS2_PTR(cam[0xA])), 8) - 1) < *(float *)&cam[0xC]) {
        cam[0xA] = 0;
        cam[0xC] = 0;
    }
}

/* 0x00164270, 0x1C4 bytes, matching. The camera between two units (+0x20, +0x24), from a set eye (+0xE0):
 * the target halfway between them (on the second with flag 1), jumping there when it is more
 * than 400 away; the view angle from a table of three (indexed by the second unit's address,
 * as in the original). The first float argument is not used. */
void func_00164270(float unused, float dt, int *cam)
{
    u8 *obj = (u8 *)PS2_PTR(cam[0]);
    float t[4];
    u8 *a, *b;
    int kind;

    if (cam[8] == 0 || cam[9] == 0)
        return;
    if (BIT(cam, 0x3C, 0)) {
        b = (u8 *)PS2_PTR(cam[9]) + 0x90;
        v4_copy(t, b);
    } else {
        b = (u8 *)PS2_PTR(cam[9]) + 0x90;
        a = (u8 *)PS2_PTR(cam[8]) + 0x90;
        v4_sub(t, a, b);
        v4_scale(t, t, 0.5f);
        v4_add(t, t, (u8 *)PS2_PTR(cam[9]) + 0x90);
    }
    func_001626E0(cam, t, &F32(cam, 0xE0), 0.25f, 1.0f, 1.0f, dt);
    if (160000.0f < v_distxz2(t, obj + 0x1D0)) {
        v4_copy(obj + 0x1D0, t);
        v4_copy(&F32(cam, 0xB0), t);
    }
    v4_copy(obj + 0x1C0, &F32(cam, 0xE0));
    if (!BIT(cam, 0x3C, 0)) {
        kind = cam[9] % 3;
        F32(obj, 0x224) = g_004064B0[kind][0];
        F32(obj, 0x220) = g_004064B0[kind][1];
    }
}

extern int g_0045D2A8;                   /* (small data) non-zero: slow motion (the duel view) */
extern int g_0045CC80;                   /* (small data) */
extern int g_0045D2C8;                   /* (small data) */

/* 0x00164440, 0x240 bytes, matching. The battle camera's update: the shake (+0x40, offsets +0x60 eye,
 * +0x80 target) taken out, the view for the situation (looking down at a beaten unit; between two
 * units +0x2C; a motion; the slow-motion duel view; else the usual dispatcher), then the shake
 * advanced and put back. Byte +0x230 of the camera object gets flag 2 for the special views. */
void func_00164440(float step, float dt, int *cam)
{
#define CAM_OBJ ((u8 *)PS2_PTR(cam[0]))
    int *shake;
    if (cam[0x10] != 0) {
        shake = cam + 0x18;
        v4_sub(CAM_OBJ + 0x1C0, CAM_OBJ + 0x1C0, shake);
        shake = cam + 0x20;
        v4_sub(CAM_OBJ + 0x1D0, CAM_OBJ + 0x1D0, shake);
    }
    if (func_0016C070((Unit *)PS2_PTR(cam[1])) != 0) {
        g_0045D2A8 = 0;
        func_00254030();
        func_00163A20(dt, cam);
        BIT(CAM_OBJ, 0x230, 1) = 1;
    } else if (cam[0xB] != 0) {
        g_0045CC80 = 8;
        g_0045D2C8 = 0;
        func_00163BA0(dt, cam);
        BIT(CAM_OBJ, 0x230, 1) = 1;
        if (BIT(cam[0xB], 0x27C, 2) == 0) {
            func_0029EE00((unsigned char *)(cam), 0);
            if (cam[1] != 0)
                func_001FAA60(U8(cam[1], 0x14E));
        }
    } else if (cam[0xA] != 0) {
        g_0045CC80 = 8;
        g_0045D2C8 = 0;
        func_00163F00(step, cam);
        BIT(CAM_OBJ, 0x230, 1) = 1;
    } else if (g_0045D2A8 != 0) {
        g_0045CC80 = 8;
        g_0045D2C8 = 0;
        func_00164270(step, dt, cam);
        BIT(CAM_OBJ, 0x230, 1) = 1;
    } else {
        func_001637B0(dt, cam);
        BIT(CAM_OBJ, 0x230, 1) = 0;
    }
    if (cam[0x10] != 0) {
        func_0017C230((unsigned int *)(&cam[0x10]));
        shake = cam + 0x18;
        v4_add(CAM_OBJ + 0x1C0, CAM_OBJ + 0x1C0, shake);
        shake = cam + 0x20;
        v4_add(CAM_OBJ + 0x1D0, CAM_OBJ + 0x1D0, shake);
    }
#undef CAM_OBJ
}

float vu0_cos(float a);                  /* VU0 micro subroutine 0x10 */
float vu0_sin(float a);                  /* VU0 micro subroutine 0x00 */

/* 0x0029DF20, 0x14C bytes, matching. `m` = the rotation by `angle` about the unit vector `axis`. */
void func_0029DF20(float angle, float m[4][4], float *axis)
{
    float c = f_cos(angle), s = f_sin(angle), k;

    m[0][0] = axis[0] * axis[0] + c * (1.0f - axis[0] * axis[0]);
    m[0][1] = (1.0f - c) * (axis[0] * axis[1]) + axis[2] * s;
    k = 1.0f - c;
    m[0][2] = k * (axis[0] * axis[2]) - axis[1] * s;
    m[0][3] = 0.0f;
    m[1][0] = k * (axis[0] * axis[1]) - axis[2] * s;
    m[1][1] = axis[1] * axis[1] + c * (1.0f - axis[1] * axis[1]);
    m[1][2] = k * (axis[1] * axis[2]) + axis[0] * s;
    m[1][3] = 0.0f;
    m[2][0] = k * (axis[0] * axis[2]) + axis[1] * s;
    m[2][1] = k * (axis[1] * axis[2]) - axis[0] * s;
    m[2][2] = axis[2] * axis[2] + c * (1.0f - axis[2] * axis[2]);
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

/* 0x0029D9F0, 0x160 bytes. A damped spring: `out` = `cur` moved along its direction from
 * `anchor` by (stiff * (rest - distance) + damp * (the velocity `move - anchor` times `k` along
 * it, over the distance)) * k; `anchor` itself when they are within 0.0001. */
static void func_0029D9F0(float k, float stiff, float damp, float rest, u8 *out, u8 *cur, u8 *anchor,
                   u8 *move)
{
    float d[4], v[4], len, f;

    v4_sub(d, cur, anchor);
    v4_sub(v, move, anchor);
    v4_scale(v, v, k);
    len = v_dist(cur, anchor);
    if (0.0001f > f_abs(len)) {
        v4_copy(out, anchor);
    } else {
        f = stiff * (rest - len) + damp * (v_dot(d, v) / len);
        v4_normal(d, d);
        v4_scale(d, d, f * k);
        v4_add(out, cur, d);
    }
}

/* 0x0029DD40, 0x48 bytes, matching. The spring above for a camera point: `out` = `cur` drawn towards `to`
 * (whose last place was `last`), `rate` / `dt` steps. */
void func_0029DD40(void *out, void *to, void *last, void *cur, float rate, float dt)
{
    func_0029D9F0(rate / dt, 4.0f, 0.25f, 0.0f, (u8 *)out, (u8 *)cur, (u8 *)to, (u8 *)last);
}

/* A 1-D damped spring: `cur` moved towards `t`. */
static inline float spring(float t, float cur, float want, float k, float stiff, float damp, float rest)
{
    float d = t - cur, ad = f_abs(d);

    if (0.0001f > ad)
        return cur;
    cur = t + k * (d * (stiff * (rest - ad) + damp * (d * (k * (want - cur)) / ad))) / ad;
    return cur;
}

/* 0x0029DB50, 0x64 bytes, matching. A 1-D damped spring: `cur` moved towards `target` by `k` *
 * (stiff * (rest - distance) + damp * (the velocity `want - cur` times `k`, along it)). */
float func_0029DB50(float target, float cur, float want, float k, float stiff, float damp, float rest)
{
    return spring(target, cur, want, k, stiff, damp, rest);
}

/* An angle difference brought into -pi..pi. */
static inline float wrap_pi(float a)
{
    if (a > PI)
        a = a - TWO_PI;
    else if (a < -PI)
        a = a + TWO_PI;
    return a;
}

/* 0x0029DBC0, 0x180 bytes, matching. The same for angles (differences and the result wrapped). */
float func_0029DBC0(float target, float cur, float want, float k, float stiff, float damp, float rest)
{
    float d = wrap_pi(target - cur), ad = f_abs(d), w, r;

    if (0.0001f > ad)
        return cur;
    w = wrap_pi(want - cur);
    r = target + k * (d * (stiff * (rest - ad) + damp * (d * (k * w) / ad))) / ad;
    if (PI < r)
        return r - TWO_PI;
    if (-PI >= r)
        return TWO_PI + r;
    return r;
}

/* 0x0029DD90, 0x48 bytes, matching. `cur` follows `target` (spring 4, damping 0.25, rest 0; rate /
 * dt). */
float func_0029DD90(float cur, float prev, float target, float rate, float dt)
{
    return func_0029DB50(target, cur, prev, rate / dt, 4.0f, 0.25f, 0.0f);
}

/* 0x0029DDE0, 0x48 bytes, matching. The same for an angle. */
float func_0029DDE0(float cur, float prev, float target, float rate, float dt)
{
    return func_0029DBC0(target, cur, prev, rate / dt, 4.0f, 0.25f, 0.0f);
}
