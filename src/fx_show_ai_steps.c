/*
 * fx_show_ai_steps.c - stage object effect requests made visible (0x002AE5B0-0x002AEBAC: a drawn
 * slot or a placed model per request, see obj_effects.c) and battle officer AI steps
 * (0x002AFC20-0x002B319C: dodges, attack runs, charges toward the target, group members turning
 * to face it; officers are the 0xC0-byte records at 0x006A3A30, see troop_ai3.c).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_FX_SHOW_AI_STEPS_C
#ifndef SW2E_PC
#pragma always_inline on
#define SW2E_ASM_OUT_LAST
#endif
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float fabsf(float x);

extern u8 g_00693970[];                  /* the game state (battle officers at +0x100C0) */
typedef struct { u8 n[7]; } Chances;
extern const Chances g_00441D40[];             /* the chances of each officer kind */
extern int g_005BA6A0[];                 /* the scenario's officer records (address) */

#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)
#define F32(p, o) (*(float *)((p) + (o)))
#define FL_B8(o) (*(u32 *)((o) + 0xB8))
#define FL_BC(o) (*(u32 *)((o) + 0xBC))
#define TARGET(o) PS2_LOADP(u8 *, ((o) + 8))
#define UNIT(o) PS2_LOADP(u8 *, ((o) + 0x14))
#define VEC_ZERO PS2_PTR(0x700000C0)
#define VEC_UP PS2_PTR(0x70000010)

typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f
#define QUARTER_PI_F 0.7853982f
#define DEG4_F 0.06981317f

/* The officer leading `o`'s troop. */
static inline u8 *leader_of(u8 *o)
{
    return g_00693970 + *(int *)(PS2_LOADP(u8 *, (o + 0x10)) + 0x14) * 0xC0 + 0x100C0;
}

/* The position of actor `u`. */
static inline float *pos_of(u8 *u)
{
    return (float *)(u + 0x40);
}

static inline u32 has_target(u8 *o)
{
    return TARGET(o) != 0;
}

/* Actor `u` stops its move. */
static inline void stop_move(u8 *u)
{
    *(int *)(u + 0x13C) = 0;
    v4_copy(u + 0x1D0, VEC_ZERO);
}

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

#define WRAP_PI(a) (PI_F < (a) ? (a) - TWO_PI_F : -PI_F >= (a) ? TWO_PI_F + (a) : (a))

/* A chance of `n` in 100. */
static inline int chance(u32 n)
{
    return RANDOM() % 100 < n;
}

/* ---------------------------------------------------------------------------------------- */
/* Officer AI steps. */

/* 0x002AFC20, 0x1A4 bytes, matching. A side step by the chance table of the officer's kind: away from a
 * close target (within 100), sideways (random side) within 200, toward it beyond; otherwise
 * waits 60 frames. */
void func_002AFC20(u8 *o)
{
    u32 n = func_001F14E0(o)[10];
    float v[4];

    if (RANDOM() % 100 < n) {
        float *own = pos_of(UNIT(o));
        float *tp = pos_of(UNIT(TARGET(o)));
        float d = v_distxz(tp, own);

        v4_sub(v, tp, own);
        v[1] = 0.0f;
        if (d <= 100.0f) {
            v4_scale(v, v, -1.0f);
        } else if (d <= 200.0f) {
            v4_cross(v, v, VEC_UP);
            if ((RANDOM() & 1) == 0)
                v4_scale(v, v, -1.0f);
        }
        func_00204C90(o, v, 0x40);
    } else {
        func_00238AE0(o, 0x3C);
    }
}

/* 0x002AFDD0, 0x174 bytes, matching. A combo whose length (6 + the dice successes, up to 12) comes from
 * the kind's chance table; with no success: runs at a far target (action 0x25, beyond 150) or
 * attacks (2). Stops when the unit is busy (0x00240E20). */
void func_002AFDD0(u8 *o)
{
    u32 c = func_001F14E0(o)[4];
    int n = 6;
    u32 i;

    for (i = 0; i < 6; i++) {
        if (!(RANDOM() % 100 < c))
            break;
        n++;
    }
    if (n < 7) {
        if (o[0x7C] == 0) {
            float *tp = pos_of(UNIT(TARGET(o)));
            float *own = pos_of(UNIT(o));

            if (!(v_distxz2(own, tp) <= 22500.0f)) {
                func_00271A10(PS2_ADDR(o), 0x25);
                return;
            }
        }
        func_00204B60(o, 2);
    } else if (func_00240E20(*(int *)(o + 0x14)) != 0) {
        stop_move(UNIT(o));
    } else {
        func_00271A10(PS2_ADDR(o), n);
    }
}

/* 0x002AFF50, 0x180 bytes, matching. A combo of up to `k` - 1 hits by the kind's chance table (action =
 * successes - 1); with no success: runs at a far target (action 0x24, beyond 150) or attacks
 * (1). Stops when the unit is busy. */
void func_002AFF50(u8 *o, int k)
{
    u32 c;
    int n;
    u32 i;

    if (func_00240E20(*(int *)(o + 0x14)) != 0) {
        stop_move(UNIT(o));
        return;
    }
    c = func_001F14E0(o)[4];
    n = -1;
    for (i = 0; i < k - 1; i++) {
        if (!(RANDOM() % 100 < c))
            break;
        n++;
    }
    if (n < 0) {
        if (o[0x7C] == 0) {
            float *tp = pos_of(UNIT(TARGET(o)));
            float *own = pos_of(UNIT(o));

            if (!(v_distxz2(own, tp) <= 22500.0f)) {
                func_00271A10(PS2_ADDR(o), 0x24);
                return;
            }
        }
        func_00204B60(o, 1);
    } else {
        func_00271A10(PS2_ADDR(o), n);
    }
}

/* Officer `o` goes to its place around the spot of its leader `l` (kept in `dst`). */
static inline void follow(u8 *o, u8 *l, float *dst)
{
    float *at = (float *)(l + 0x20);

    v4_copy(dst, at);
    func_002075A0(F32(UNIT(l), 0x54), o, dst, 1);
    func_002071F0(o, dst);
}

/* 0x002B13F0, 0x240 bytes, matching. A move toward the target: a group member goes to its leader `l`'s
 * spot (when the leader has flag 0x10000); a leader runs 1.2 times the distance along its facing
 * when the target is ahead, within 500 of that line and the way is free (0x001F4580). 1 when a
 * move was set. */
int func_002B13F0(u8 *o, u8 *l)
{
    float v[4], dst[4];

    if (FL_B8(o) & 0x180) {
        float *own, *tp, *dir, d;
        u8 *tu, *u;
        float zero;
    
        if (!has_target(o))
            return 0;
        tu = UNIT(TARGET(o));
        if (BIT(tu, 0x27C, 2))
            return 0;
        u = UNIT(o);
        own = pos_of(u);
        dir = (float *)(u + 0x70);
        tp = pos_of(tu);
        v4_sub(v, tp, own);
        zero = 0.0f;
        d = v_dot(v, dir);
        v4_cross(v, v, dir);
        /* squared distance of the target from the facing line */
        if (d < zero || !(v_dist2(v, VEC_ZERO) <= 250000.0f))
            return 0;
        v4_scale(v, dir, 1.2f * v_dist(own, tp));
        v4_add(dst, own, v);
        if (func_001F4580(own, dst) == 0)
            return 0;
        func_002071F0(o, dst);
    } else {
        if ((FL_BC(l) & 0x10000) == 0)
            return 0;
        follow(o, l, dst);
    }
    return 1;
}

/* Wraps angle `a` into -pi..pi. */
/* Degrees to radians. */
static inline float rad(float d)
{
    return 0.017453292f * d;
}

/* 0x002B19A0, 0x208 bytes, matching. Turns the unit toward its target by at most its turn speed (+0x24C,
 * degrees) when within 45 degrees (and stops its move), else starts a turn (0x00204BB0); the
 * angle left (0 without target). */
float func_002B19A0(u8 *o)
{
    float v[4];
    float *tp, *own, *rot;
    float a, diff, ad, step;
    u8 *u;

    if (!has_target(o))
        return 0.0f;
    u = UNIT(o);
    own = pos_of(u);
    tp = pos_of(UNIT(TARGET(o)));
    v4_sub(v, tp, own);
    a = f_angle(v[0], v[2]);
    rot = (float *)(u + 0x50);
    diff = a - rot[1];
    diff = WRAP_PI(diff);
    ad = f_abs(diff);
    if (!(ad <= QUARTER_PI_F)) {
        func_00204BB0(o);
        return ad;
    }
    stop_move(UNIT(o));
    step = rad(F32(UNIT(o), 0x24C));
    if (!(ad <= step)) {
        if (diff >= 0.0f)
            step = step;             /* as in the original: both branches are kept */
        else
            step = -step;
        a = rot[1] + step;
        a = WRAP_PI(a);
    }
    u = UNIT(o);
    F32(u, 0x238) = a;
    BIT(u, 0x27C, 0) = 0;
    F32(u, 0x54) = a;
    return ad;
}

/* 0x002B1D00, 0x28C bytes, matching. A charge: a group member follows its leader `l`'s spot (when the
 * leader has flag 0x10000); a leader, by its kind's chance (byte 1), runs along its facing to
 * 500 short of a target ahead and within 500 of that line. Then state 0x1010002 and flag
 * 0x10000. */
void func_002B1D00(u8 *o, u8 *l)
{
    float dst[4], v[4];
    const u8 *c;

    if (FL_B8(o) & 0x180) {
        float *own, *tp, *dir, d;
        u8 *tu, *u;
        float zero;
    
        c = g_00441D40[o[0x7B]].n;
        if (!chance(c[1]))
            return;
        if (!has_target(o))
            return;
        tu = UNIT(TARGET(o));
        if (BIT(tu, 0x27C, 2))
            return;
        u = UNIT(o);
        own = pos_of(u);
        dir = (float *)(u + 0x70);
        tp = pos_of(tu);
        v4_sub(v, tp, own);
        zero = 0.0f;
        d = v_dot(v, dir);
        v4_cross(v, v, dir);
        /* squared distance of the target from the facing line */
        if (d < zero || !(v_dist2(v, VEC_ZERO) <= 250000.0f))
            return;
        v4_scale(v, dir, v_dist(own, tp) - 500.0f);
        v4_add(dst, own, v);
        if (func_001F4580(own, dst) == 0)
            return;
        func_002071F0(o, dst);
    } else {
        if ((FL_BC(l) & 0x10000) == 0)
            return;
        follow(o, l, dst);
    }
    func_00204B60(o, 0x1010002);
    FL_BC(o) |= 0x10000;
}

/* `d` times 4 degrees. */
static inline float deg4(float d)
{
    return DEG4_F * d;
}

/* Turns `o`'s unit toward direction `d` (x, z) by at most 4 degrees times its turn speed when
 * within 45 degrees; with flag 1 of +0xBC it also aims up or down (+0x240, within 30 degrees)
 * at `d` once nearly facing it, and keeps +0x54. */
static inline void face_dir(u8 *o, float *d)
{
    float a = f_angle(d[0], d[2]);
    float *rot = (float *)(UNIT(o) + 0x50);
    float diff = a - rot[1], ad, step, p;
    u8 *u;

    diff = WRAP_PI(diff);
    ad = f_abs(diff);
    if (ad <= QUARTER_PI_F) {
        step = deg4(F32(UNIT(o), 0x24C));
        if (!(ad <= step)) {
            if (diff >= 0.0f)
                step = step;
            else
                step = -step;
            a = rot[1] + step;
            a = WRAP_PI(a);
        }
        u = UNIT(o);
        if (FL_BC(o) & 1) {
            p = ad <= DEG4_F ? -f_angle(d[1], v_distxz(d, VEC_ZERO)) : 0.0f;
            F32(u, 0x238) = a;
            BIT(u, 0x27C, 0) = 0;
            F32(u, 0x230) = 0.034906585f;       /* 2 degrees */
            F32(u, 0x240) = p;
            F32(u, 0x240) = p = 0.5235988f > p ? p : 0.5235988f;
            F32(u, 0x240) = -0.5235988f > p ? -0.5235988f : p;
        } else {
            F32(u, 0x238) = a;
            BIT(u, 0x27C, 0) = 0;
            F32(u, 0x54) = a;
        }
    }
}

/* The point `tp` beside the target, `off` away sideways from the direction `d` of soldier `o`
 * (at `own`) to it, on the side away from the leader; `d` becomes the direction to it. */
static inline void beside(u8 *o, float *d, float *tp, float *own, float *w, float off)
{
    float *lp = pos_of(UNIT(leader_of(o)));
    float zero;

    v4_sub(w, own, lp);
    zero = 0.0f;
    if (v_dot(d, w) < zero)
        off = off * -1.0f;
    v4_scale(d, d, off);
    v4_add(tp, tp, d);
    v4_sub(d, tp, own);
}

/* 0x002B20A0, 0x468 bytes, matching. A group member (place +0x7F 1-6, in rows of 2 spaced 30) turns
 * toward a point beside the target. */
void func_002B20A0(u8 *o)
{
    float own[4], tp[4], d[4], w[4], *from;
    int k;

    if (!has_target(o))
        return;
    v4_copy(own, pos_of(UNIT(o)));
    from = pos_of(UNIT(TARGET(o)));
    v4_copy(tp, from);
    v4_sub(d, tp, own);
    k = o[0x7F];
    if (0 < k && k < 7) {
        v4_cross(d, d, VEC_UP);
        v4_normal(d, d);
        beside(o, d, tp, own, w, (k + 1) / 2 * 30);
    }
    face_dir(o, d);
}

/* The angle from actor `u`'s heading to the point `tp`, seen from its position `own`. */
static inline float angle_to(u8 *u, const float *tp, const float *own)
{
    float v[4], a, d;
    const float *rot;

    v4_sub(v, tp, own);
    rot = (float *)(u + 0x50);
    a = f_angle(v[0], v[2]);
    d = a - rot[1];
    if (!(d <= PI_F))
        d -= TWO_PI_F;
    else if (d < -PI_F)
        d += TWO_PI_F;
    return d;
}

/* Soldier `o` waits `t` 60ths of a second (+0x78, counted at 50 a second). */
static inline void set_wait(u8 *o, u16 t)
{
    if (t == 0) {
        *(u16 *)(o + 0x78) = 0;
    } else {
        int n;

        t = t * 50 / 60;
        n = t;
        if (n <= 0)
            n = 1;
        *(u16 *)(o + 0x78) = n;
    }
}

/* A chance of `n` in 100 (as 1 / 0). */
static inline int chance_01(u32 n)
{
    if (RANDOM() % 100 < n)
        return 1;
    return 0;
}

/* 0x002B2510, 0x28C bytes, matching. A leader's charge order by its kind's chance (byte 2 when its record
 * +0x68 is scenario record 0x22F, else byte 3): when the target is within 45 degrees ahead and
 * reachable (0x001F45E0), plays a shout (0x14 or 0x15) and sets the whole group charging. 1 when
 * ordered. */
int func_002B2510(u8 *o)
{
    float *own, *tp;
    const u8 *c;
    u8 *u;
    u32 n;
    int who;

    if ((FL_B8(o) & 0x180) == 0)
        return 0;
    who = *(int *)(o + 0x68);
    c = g_00441D40[o[0x7B]].n;
    if ((who - g_005BA6A0[0]) / 0x2C == 0x22F)
        n = c[2];
    else
        n = c[3];
    if (!chance_01(n))
        return 0;
    if (!has_target(o))
        return 0;
    u = UNIT(o);
    own = pos_of(u);
    tp = pos_of(UNIT(TARGET(o)));
    if (!(f_abs(angle_to(u, tp, own)) <= QUARTER_PI_F))
        return 0;
    if (func_001F45E0(own, tp) == 0)
        return 0;
    u = UNIT(o);
    func_002A6A00(u[0x14E], (RANDOM() & 1) ? 0x14 : 0x15);
    for (; o != 0; o = PS2_LOADP(u8 *, (o + 4))) {
        FL_BC(o) |= 0x10000;
        func_00204CD0(o, 0x40000);
        func_00204D00(o, 1);
        FL_BC(o) &= ~1;
    }
    return 1;
}

/* 0x002B27F0, 0x1B8 bytes, matching. The step after an attack: a group member close to its target
 * (within 300) switches to flag 0x4000 and moves on (0x00206080); otherwise, unless flag 0x10000
 * was set (then cleared), the state is reset and by the leader's behaviour (+0x7C) it waits
 * (0x002B27A0) or tries a charge order first (0x002B2510). */
void func_002B27F0(u8 *o)
{
    float v[4];
    u8 *l;

    if (FL_B8(o) & 0x180) {
        l = o;
    } else {
        if (has_target(o)) {
            float *own; float *tp;

            own = pos_of(UNIT(o));
            tp = pos_of(UNIT(TARGET(o)));
            v4_sub(v, tp, own);
            if (v_dist2(v, VEC_ZERO) <= 90000.0f) {
                FL_B8(o) &= ~0x2000;
                FL_B8(o) |= 0x4000;
                func_00206080(o);
                return;
            }
        }
        l = leader_of(o);
    }
    if (FL_BC(o) & 0x10000) {
        FL_BC(o) &= ~0x10000;
        return;
    }
    FL_BC(o) &= 0xFFF8003F;
    o[0x7D] = 0;
    switch (l[0x7C]) {
    case 0:
    case 1:
        if (func_002B2510(o) == 0)
            func_002B27A0(o);
        break;
    case 2:
    case 3:
        func_002B27A0(o);
        break;
    }
}

/* 0x002B29B0, 0x490 bytes, matching. A group member (places +0x7F 1-4 and 6-9, two rows of 5 in pairs
 * spaced 40) turns toward a point beside the target. */
void func_002B29B0(u8 *o)
{
    float own[4], tp[4], d[4], w[4], *from;
    int k;

    if (!has_target(o))
        return;
    v4_copy(own, pos_of(UNIT(o)));
    from = pos_of(UNIT(TARGET(o)));
    v4_copy(tp, from);
    v4_sub(d, tp, own);
    k = o[0x7F];
    if ((0 < k && k <= 4) || (6 <= k && k < 10)) {
        v4_cross(d, d, VEC_UP);
        v4_normal(d, d);
        beside(o, d, tp, own, w, (k % 5 + 1) / 2 * 40);
    }
    face_dir(o, d);
}

/* 0x002B2E40, 0x360 bytes, matching. A volley order (flag 0x200000): when set, it is cleared and the
 * shot started (0x40000, state 2; back row waits 100 frames); else a leader orders it by its
 * kind's chance (byte 5) at a reachable target within 45 degrees (with a shout), a member
 * follows a leader `l` that has it (front row waits 100 frames). 1 when done. */
int func_002B2E40(u8 *o, u8 *l)
{
    if ((FL_BC(o) & 0x200000) == 0) {
        if (FL_B8(o) & 0x180) {
            float *own, *tp;
            u8 *u;

            const u8 *c = g_00441D40[o[0x7B]].n;

            if (!chance_01(c[5]))
                return 0;
            if (!has_target(o))
                return 0;
            u = UNIT(o);
            own = pos_of(u);
            tp = pos_of(UNIT(TARGET(o)));
            if (!(f_abs(angle_to(u, tp, own)) <= QUARTER_PI_F))
                return 0;
            if (func_001F45E0(own, tp) == 0)
                return 0;
            u = UNIT(o);
            func_002A6A00(u[0x14E], (RANDOM() & 1) ? 0x14 : 0x15);
        } else {
            if ((FL_BC(l) & 0x200000) == 0)
                return 0;
        }
        FL_BC(o) |= 0x200000;
        if (o[0x7F] < 5)
            set_wait(o, 120);
    } else {
        FL_BC(o) &= ~0x200000;
        FL_BC(o) |= 0x10000;
        func_00204CD0(o, 0x40000);
        func_00204D00(o, 2);
        if (o[0x7F] >= 5)
            set_wait(o, 120);
        FL_BC(o) &= ~1;
    }
    return 1;
}
