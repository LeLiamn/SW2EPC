/*
 * effect_glows.c - the link status effect and the duel camera helpers (camera points in a unit's
 * space, unit push-apart, the duel camera place search).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EFFECT_GLOWS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);
float fabsf(float x);
float vu0_sin(float a);                          /* VU0 micro subroutine 0x00 */
float vu0_cos(float a);                          /* VU0 micro subroutine 0x10 */
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

/* Small data and scratchpad words. */
extern u32 g_0045D500;                           /* the next item record (0..15) */
extern u32 g_0045D50C;                           /* free position slots */
extern u32 g_0045D2C0;                           /* the camera drawn with */
extern u8 g_00753190[][0x1A0];                   /* item records */
extern u8 g_00754B90[][0x30];                    /* item models */
extern u16 g_004108A0[];                         /* item effects per kind */
extern float g_00424D00[];                       /* the up vector (0, 1, 0, 0)? */
extern float g_0076EC40[];
extern float g_0076EC60[];
#define ITEM_NEXT g_0045D500
#define FREE_POS g_0045D50C
#define VIEW_CAMERA g_0045D2C0
#define VEC_ZERO PS2_PTR(0x700000C0)
#define U(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(float *)((u8 *)(p) + (o)))
#define P(p, o) ((u8 *)PS2_PTR(U(p, o)))
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } Bits8;
#define BIT(p, o, n) (((Bits8 *)((u8 *)(p) + (o)))->f##n)
#define SETTINGS_F60 (*(u32 *)PS2_PTR(0x00669F60))
#define SP_D60 (*(u32 *)PS2_PTR(0x70000D60))
#define SP_D64 (*(u32 *)PS2_PTR(0x70000D64))
#define SP_RANDOM (*(u32 *)PS2_PTR(0x7000015C))

/* The effect kept per item record. */
extern u32 g_00754FE0[];
#define ITEM_FX g_00754FE0

/* The effect object kept per glow kind (0x10 kinds). */
#define GLOW_OBJ(k) (((u32 *)PS2_PTR(0x00755020))[k])

/* A ray / way test record (func_001F3930, func_001F2EF0). */
typedef struct {
    u32 from;                /* +0x00 PS2 address of the start point */
    u32 to;                  /* +0x04 PS2 address of the end point */
    u32 who;                 /* +0x08 PS2 address of the unit (0: none) */
    float radius;            /* +0x0C */
    float range;             /* +0x10 */
    u32 unknown_14;
    u32 result;              /* +0x18 low byte: hit */
    u32 unknown_1c[9];
} WayTest;

/* An angle brought back into [-pi, pi]. */
static inline float wrap_angle(float a)
{
    return PI_F < a ? a - TWO_PI_F : -PI_F >= a ? TWO_PI_F + a : a;
}

#ifndef SW2E_PC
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
#else
#define f_abs(a) fabsf(a)
#endif

/* The next pseudo-random number (0..0xFFFF). */
static inline u32 next_random(void)
{
    SP_RANDOM = SP_RANDOM * 0x41C64E6D + 0x3039;
    return (SP_RANDOM >> 16) & 0xFFFF;
}

static inline float smaller(float a, float b)
{
    if (a > b)
        return b;
    return a;
}
static inline float larger(float a, float b)
{
    if (a > b)
        return a;
    return b;
}

/* Whether effect object `o` is shown / has run its time. */
static inline u32 effect_shown(u8 *o)
{
    return U(o, 0x34) & 1;
}
static inline int effect_done(u8 *o)
{
    int done = F(o, 0x28) >= 1.0f;

    if (done)
        done = !effect_shown(o);
    return done;
}

/* The link status of an actor. */
typedef struct {
    u8 unknown_00[0x2C];
    u32 partner;             /* +0x2C PS2 address of the other actor */
    u32 wait;                /* +0x30 the effect shown while waiting */
    u32 link;                /* +0x34 the link effect */
    u8 unknown_38[0x38];
    float mid[4];            /* +0x70 the point between both */
} LinkStatus;

/* 0x002510F0, 0x274 bytes, matching. The link status between actor `a` and its partner (st +0x2C) each
 * frame: its point (st +0x70) halfway between both chests (node 1); when the waiting effect
 * (st +0x30) has ended, or the actor's flag 0x27C bit 2 is set, a 5% chance of a rumble?
 * (0x00229050) when either is a player; else that effect is ended and the link effect started
 * (0xD with a player, else 0xCE) into st +0x34, which is let go once done. */
void func_002510F0(u8 *a, u32 *st)
{
    LinkStatus *s = (LinkStatus *)st;
    float *mid = s->mid;
    int kind;
    u32 flag;

    if (s->partner != 0 && U(a, 0x11C) != 0 && U(((u8 *)PS2_PTR(s->partner)), 0x11C) != 0) {
        float *p = func_0016A170(a, 1);
        float *q = func_0016A170(((u8 *)PS2_PTR(s->partner)), 1);

        v4_sub(mid, p + 12, q + 12);
        v4_scale(mid, mid, 0.5f);
        v4_add(mid, q + 12, mid);
    }
    if (s->wait != 0) {
        if ((U(((u8 *)PS2_PTR(s->wait)), 0x34) & 1) != 0 && BIT(a, 0x27C, 2) == 0) {
            u8 *o;

            if (a[0x14E] < 2 || ((u8 *)PS2_PTR(s->partner))[0x14E] < 2)
                kind = 0xD;
            else
                kind = 0xCE;
            if (func_0016C040(a) != 0 || func_0016C040(((u8 *)PS2_PTR(s->partner))) != 0)
                flag = 0x200;
            else
                flag = 0;
            flag |= 8;
            SP_D60 = 0;
            U(((u8 *)PS2_PTR(s->wait)), 0x34) &= ~1;
            U(((u8 *)PS2_PTR(s->wait)), 0x34) |= 0x800;
            s->wait = 0;
            o = func_001C8340(kind, (u8 *)mid, 0, flag);
            s->link = PS2_ADDR(o);
        } else if (func_002292F0(0) == 0 && next_random() % 100 < 5 &&
                   (a[0x14E] < 2 || ((u8 *)PS2_PTR(s->partner))[0x14E] < 2)) {
            func_00229050(0);
        }
    } else if (s->link != 0) {
        if (effect_done(((u8 *)PS2_PTR(s->link))) || (U(((u8 *)PS2_PTR(s->link)), 0x38) & 0xC) != 0)
            s->link = 0;
    }
}

/* 0x00254330, 0x134 bytes, matching. Puts camera `cam`'s two points (+0x1C0 eye?, +0x1D0 target?) into
 * the space of matrix `mat` placed at `pos` (the inverse of 0x00254470): out[0..2] and out[3..5],
 * then the camera's +0x224 and +0x220 into out[6] and out[7]. Arguments are PS2 addresses. */
void func_00254330(u8 *out, u32 cam, u32 mat, u32 pos)
{
    float *o = (float *)out;
    u8 *c = (u8 *)PS2_PTR(cam);
    float inv[4][4], v[4];

    m4_inverse(inv, PS2_PTR(mat));
    v4_sub(v, c + 0x1C0, PS2_PTR(pos));
    m4_apply(v, inv, v);
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
    v4_sub(v, c + 0x1D0, PS2_PTR(pos));
    m4_apply(v, inv, v);
    o[3] = v[0];
    o[4] = v[1];
    o[5] = v[2];
    o[6] = F(c, 0x224);
    o[7] = F(c, 0x220);
}

/* 0x00254470, 0xE0 bytes, matching. Places camera `cam`'s two points from `src` (0: the one at
 * 0x0076EC40) given in the space of matrix `mat` at `pos`: +0x1C0 and +0x1D0 = mat x point
 * (no translation) + pos, then +0x224 = src[6] and +0x220 = src[7]. */
void func_00254470(u8 *cam, float *src, u8 *mat, u8 *pos)
{
    float v[4];

    if (src == 0)
        src = g_0076EC40;
    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = 0.0f;
    m4_apply(v, mat, v);
    v4_add(cam + 0x1C0, v, pos);
    v[0] = src[3];
    v[1] = src[4];
    v[2] = src[5];
    v[3] = 0.0f;
    m4_apply(v, mat, v);
    v4_add(cam + 0x1D0, v, pos);
    F(cam, 0x224) = src[6];
    F(cam, 0x220) = src[7];
}

/* 0x00254610, 0x270 bytes, matching. Turns unit `u` to face angle `a` (+0x54, also +0x238; flag 0x27C
 * bit 0 cleared) about its point +0x90, moving its position +0x40 by the same turn, then sets
 * both on the ground (query at +0xD0; +0x94 = ground + 0x84) and copies them to +0xB0 / +0xA0. */
void func_00254610(float a, u8 *u)
{
    float d, s, c, x, z, cx, cz, dx, dz, ground;

    d = a - F(u, 0x54);
    F(u, 0x238) = wrap_angle(a);
    BIT(u, 0x27C, 0) = 0;
    F(u, 0x54) = wrap_angle(a);
    cz = F(u, 0x98);
    cx = F(u, 0x90);
    x = F(u, 0x40);
    z = F(u, 0x48);
    s = f_sin(wrap_angle(d));
    c = f_cos(wrap_angle(d));
    dx = x - cx;
    dz = z - cz;
    F(u, 0x40) = c * dx + s * dz;
    F(u, 0x48) = c * dz - s * dx;
    F(u, 0x40) += cx;
    F(u, 0x48) += cz;
    U(u, 0xD0) = PS2_ADDR(u + 0x90);
    func_001F2BF0(u + 0xD0);
    ground = F(u, 0xE0);
    F(u, 0x44) = ground;
    F(u, 0x94) = ground + F(u, 0x84);
    v4_copy(u + 0xB0, u + 0x90);
    v4_copy(u + 0xA0, u + 0x40);
}


/* 0x00254880, 0x1D4 bytes, matching. Scores a camera place `b` looking at `a` (higher is better, as an
 * unsigned number): -1 - (1..32 random); minus 100000 when the way from a to b is blocked
 * (0x001F3930) or when the ground along it (four steps from b) rises more than 50 above a's. */
int func_00254880(u8 *a, u8 *b)
{
    WayTest t;
    float p[4], d[4], top, h, low;
    int n;

    SP_RANDOM = SP_RANDOM * 0x41C64E6D + 0x3039;
    n = ((SP_RANDOM >> 16) & 0x1F) + 1;
    t.to = PS2_ADDR(b);
    t.from = PS2_ADDR(a);
    t.who = 0;
    t.radius = 30.0f;
    t.range = 0.0f;
    func_001F3930((u8 *)&t);
    if ((u8)t.result != 0)
        n += 100000;
    top = func_001F2B70(a);
    v4_sub(d, a, b);
    v4_scale(d, d, 0.25f);
    v4_copy(p, b);
    h = func_001F2B70((u8 *)p);
    low = smaller(top, h);
    v4_add(p, p, d);
    h = func_001F2B70((u8 *)p);
    low = smaller(low, h);
    v4_add(p, p, d);
    h = func_001F2B70((u8 *)p);
    low = smaller(low, h);
    v4_add(p, p, d);
    h = func_001F2B70((u8 *)p);
    low = smaller(low, h);
    if (50.0f < top - low)
        n += 100000;
    return -1 - n;
}

/* The angle of direction (x, z) (f_angle with its arguments taken in the default order). */
#ifndef SW2E_PC
static inline float f_heading(float x, float z)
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
#else
#define f_heading(x, z) f_angle(x, z)
#endif

/* 0x00254A60, 0x200 bytes, matching. Pushes unit `b` away from unit `a` until their circles (record +0x114
 * +0x88) just touch, when the way there is free (0x001F2EF0); then turns `a` toward `b` and `b`
 * the other way (0x00254610). Returns 1 when moved. */
int func_00254A60(u8 *a, u8 *b)
{
    float d[4];
    float r;
    float to[4];
    float turn;
    float ra;
    float rb;
    WayTest t;

    rb = F(P(b, 0x114), 0x88);
    ra = F(P(a, 0x114), 0x88);
    r = ra + rb;
    v4_sub(d, a + 0x90, b + 0x90);
    v4_normal(to, d);
    v4_scale(to, to, -r);
    v4_add(d, d, to);
    v4_add(to, d, b + 0x90);
    t.to = PS2_ADDR(to);
    t.from = PS2_ADDR(a + 0x90);
    t.who = PS2_ADDR(b);
    t.radius = F(P(b, 0x114), 0x88);
    t.range = F(P(b, 0x114), 0x84) - 50.0f;
    func_001F2EF0((u8 *)&t);
    if ((u8)t.result != 0)
        return 0;
    v4_add(b + 0x90, b + 0x90, d);
    v4_add(b + 0x40, b + 0x40, d);
    turn = f_heading(d[0], d[2]) - F(a, 0x54);
    if (!(turn <= PI_F))
        turn -= TWO_PI_F;
    else if (turn < -PI_F)
        turn += TWO_PI_F;
    func_00254610(F(a, 0x54) + turn, a);
    func_00254610(F(a, 0x54) + PI_F, b);
    return 1;
}

/* The kind byte (+0x1C) of unit `u`'s record (+0x110), 0x6A without one. */
static inline u8 unit_kind(u8 *u)
{
    if (U(u, 0x110) != 0)
        return P(u, 0x110)[0x1C];
    return 0x6A;
}

/* How near the duel camera may come to units `a` and `b` (further for the large kinds). */
static inline float least_range(u8 *a, u8 *b)
{
    if (unit_kind(a) == 0x0B || unit_kind(b) == 0x0B || unit_kind(a) == 0x14 ||
        unit_kind(b) == 0x14 || unit_kind(b) == 0x22)
        return 380.0f;
    return 260.0f;
}

/* 0x00254C60, 0x6AC bytes. Places duel camera `cam` for sequence `o` (units +0x38 and +0x3C):
 * tries six places on a circle about the two units' middle (45-degree steps, its radius from the
 * view angle 0.9 x cam +0x224 and the units' distance, at least 260, or 380 when either is of
 * kind 0x0B / 0x14 or the second of kind 0x22), 65 above the ground, and keeps the best scored
 * (0x00254880, minus 33 for each unit whose way is blocked, minus 100000 more when the second
 * unit is a player's or the height differs by more than 170). Without a good place the camera
 * takes the default points at 0x0076EC60; else it looks at the middle, raised by the units'
 * heights. */
void func_00254C60(u8 *o, u8 *cam)
{
    u8 *a = P(o, 0x38);
    u8 *b = P(o, 0x3C);
    float d[4], mid[4], p[4], best_p[4];
    WayTest w;
    float span, low_r, fov, ang, t, r, s, c, x, z;
    u32 best = 0, score;
    int i;

    func_0017A920(cam);
    v4_add(mid, a + 0x90, b + 0x90);
    v4_scale(mid, mid, 0.5f);
    v4_sub(d, b + 0x90, mid);
    span = 2.0f * v_distxz(d, VEC_ZERO);
    d[1] = 0.0f;
    low_r = least_range(a, b);
    fov = 0.9f * F(cam, 0x224);

    for (i = 0; i < 6; i++) {
        if (i < 3)
            ang = 0.7853982f * (float)(i + 1);
        else
            ang = 0.0f + PI_F - 0.7853982f * (float)(i + 2);
        t = f_abs(ang);
        if (1.5707964f < t)
            t = t - fov;
        else
            t = PI_F - fov - t;
        r = 0.5f * (span * f_sin(t)) / f_sin(fov);
        r = larger(r, low_r);
        v4_normal(p, d);
        v4_scale(p, p, r);
        ang = wrap_angle(ang);
        c = f_cos(ang);
        s = f_sin(ang);
        x = p[0];
        z = p[2];
        p[0] = c * x + s * z;
        p[2] = c * z - s * x;
        v4_add(p, p, mid);
        p[1] = func_001F2B70((u8 *)p) - 65.0f;
        score = func_00254880((u8 *)mid, (u8 *)p);

        w.to = PS2_ADDR(p);
        w.from = PS2_ADDR(a + 0x90);
        w.who = 0;
        w.radius = 30.0f;
        w.range = 0.0f;
        func_001F3930((u8 *)&w);
        if ((u8)w.result != 0) {
            score -= 0x21;
            if (b[0x14E] >= 2)
                score -= 100000;
        }
        w.to = PS2_ADDR(p);
        w.from = PS2_ADDR(b + 0x90);
        w.who = 0;
        w.radius = 30.0f;
        w.range = 0.0f;
        func_001F3930((u8 *)&w);
        if ((u8)w.result != 0)
            score -= 0x21;
        if (170.0f < f_abs(mid[1] - p[1]))
            score -= 100000;
        if (score > best) {
            best = score;
            v4_copy(best_p, p);
        }
    }

    if (best < 0xFFFE795F) {
        float *def = g_0076EC60;

        F(cam, 0x1C0) = def[0];
        F(cam, 0x1C4) = def[1];
        F(cam, 0x1C8) = def[2];
        F(cam, 0x1CC) = 1.0f;
        F(cam, 0x1D0) = def[3];
        F(cam, 0x1D4) = def[4];
        F(cam, 0x1D8) = def[5];
        F(cam, 0x1DC) = 1.0f;
        return;
    }
    if (U(a, 0x11C) != 0 && U(b, 0x11C) != 0) {
        if (func_002545C0(a) > func_002545C0(b))
            t = func_002545C0(a);
        else
            t = func_002545C0(b);
        mid[1] = 0.0f + mid[1] - 2.5f * (t - 40.0f);
    } else {
        t = larger(F(P(a, 0x114), 0x84), F(P(b, 0x114), 0x84));
        mid[1] = 0.0f + mid[1] - 0.5f * (t - 170.0f);
    }
    v4_copy(cam + 0x1D0, mid);
    v4_copy(cam + 0x1C0, best_p);
}
