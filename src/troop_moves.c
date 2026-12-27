/*
 * troop_moves.c - foot soldiers' moves in battle: turning toward their target, stepping aside,
 * reacting to a charge, picking a target (an officer of the enemy group, the nearest member, the
 * nearest commander), following their group's route and the per-frame order pass of the battle
 * officers (0x00201990-0x00207930, parts).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Soldier record (`s`, 0xC0 bytes, the same records as the battle officers at 0x006A3A30): +0x04
 * the next record of its group, +0x08 its target record, +0x0C ?, +0x10 its group, +0x14 its
 * actor, +0x18 its route goal (x, z), +0x38 its position (x, z)?, +0x68 its kind data (+0x1C kind,
 * +0x28 flags), +0x78 a wait (u16), +0x7C its stance, +0x7D its order, +0x7F its place in the
 * group, +0xB8 flags, +0xBC order bits. Actor: +0x40 position, +0x54 heading, +0x70 facing,
 * +0x90 foot position?, +0x210 its state (+0x14 hit range record, +0x18 flags), +0x214 its motion.
 */

#define SW2E_FILE_TROOP_MOVES_C
#ifndef SW2E_PC
/* The original callers here pass the float last. */
#define SW2E_OWN_PROTO_func_0027D340
#define SW2E_OWN_PROTO_func_0027B350
#define SW2E_OWN_PROTO_func_0027BB70
#define SW2E_OWN_PROTO_func_0027CD70
#define SW2E_OWN_PROTO_func_0027C690
int func_0027D340(unsigned char *s, unsigned char *cmd, float lim);
int func_0027B350(unsigned char *s, unsigned char *cmd, float lim);
int func_0027BB70(unsigned char *s, unsigned char *cmd, float lim);
int func_0027CD70(unsigned char *s, unsigned char *cmd, float lim);
int func_0027C690(unsigned char *s, unsigned char *cmd, float lim);
#define guard_0027D340(lim, s, c) func_0027D340(s, c, lim)
#define guard_0027B350(lim, s, c) func_0027B350(s, c, lim)
#define guard_0027BB70(lim, s, c) func_0027BB70(s, c, lim)
#define guard_0027CD70(lim, s, c) func_0027CD70(s, c, lim)
#define guard_0027C690(lim, s, c) func_0027C690(s, c, lim)
#else
#define guard_0027D340 func_0027D340
#define guard_0027B350 func_0027B350
#define guard_0027BB70 func_0027BB70
#define guard_0027CD70 func_0027CD70
#define guard_0027C690 func_0027C690
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x), fabsf(float x);
float vu0_angle(float x, float z);                    /* VU0 micro subroutine 0x30 */
void vu0_sincos(float a, float *s, float *c);         /* VU0 micro subroutine 0x20 */


int func_001BB750(int a, int b, int c, int *done);
void func_00202000(u8 *s);
void func_00204300(u8 *s);
void func_002040C0(u8 *s);
int func_00206290(u8 *s);
int func_00207830(u8 *s);

extern u8 g_00693970[];                                /* the game state (battle officers at +0x100C0) */
extern u8 g_006A3A30[][0xC0];                          /* the battle officers */
extern u8 g_00669F60[];
extern float g_00424D00[];                             /* the vertical axis */

#define SEED (*(u32 *)PS2_PTR(0x7000015C))               /* (scratchpad) the random seed */
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)
#define P(p, o) PS2_LOADP(u8 *, (p) + (o))               /* the record a field points to */
#define F(p, o) (*(float *)((p) + (o)))
#define FLAGS(s) (*(u32 *)((s) + 0xB8))
#define ORDERS(s) (*(u32 *)((s) + 0xBC))
#define REC(i) (g_00693970 + (i) * 0xC0 + 0x100C0)       /* battle officer i (0, 1: the commanders) */
#define CMD(i) (g_006A3A30[i])                           /* the commanders */
#define TWO_PLAYERS ((*(u32 *)g_00669F60 & 2) != 0)
#define NEAR_LIMIT (*(float *)PS2_PTR(0x70000170))       /* (scratchpad) a squared distance */
#define VEC_ZERO PS2_PTR(0x700000C0)                     /* (scratchpad) the zero vector */
#define VEC_UP PS2_PTR(0x70000010)                       /* (scratchpad) the vertical axis */

typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } Bits8;
#define BIT(o, off, n) (((Bits8 *)((o) + (off)))->f##n)

/* A place on the map (x, z), copied and compared as one doubleword. */
typedef union {
    unsigned long long q;
    float f[2];
} Place;
#define PLACE(p, o) (*(Place *)((p) + (o)))

#define PI 3.1415927f
#define TWO_PI 6.2831855f

/* The actor `a` forgets its move target. */
static inline void stop_target(u8 *a)
{
    *(u32 *)(a + 0x13C) = 0;
    v4_copy(a + 0x1D0, VEC_ZERO);
}

/* Sets soldier `s`'s order (its order bits 6-18 cleared). */
static inline void set_order(u8 *s, int o)
{
    ORDERS(s) &= 0xFFF8003F;
    s[0x7D] = o;
}

/* Soldier `s` targets record `t` (bit 1 of its orders cleared when the target changes). */
static inline void set_target(u8 *s, u8 *t)
{
    if (P(s, 8) != t)
        ORDERS(s) &= ~2;
    PS2_STOREP(u8 *, s + 8, t);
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

/* Whether record `t` is in use. */
static inline u32 in_use(u8 *t)
{
    return FLAGS(t) & 1;
}

/* The side of soldier `s`'s group. */
static inline u8 side_of(u8 *s)
{
    return P(s, 0x10)[0x79];
}

/* Whether the pointer `p` is set. */
static inline u32 is_set(u8 *p)
{
    return p != 0;
}

/* Whether `v` (an actor's value +0x21C) lies in the range of hit range record `r` (+5, +6). */
static inline int in_range(float v, u8 *r)
{
    if (r != 0 && (float)(int)r[5] <= v && (float)(int)r[6] >= v)
        return 1;
    return 0;
}

/* 0x00201990, 0x29C bytes, matching. Order 0x200 (step aside): until its wait runs out, soldier `s` backs
 * off, circles left or right of its target or keeps its line, chosen once by chance from its
 * stance (order bits 0x400-0x2000). */
void func_00201990(u8 *s)
{
    u8 *a, *t;
    float d[4];
    u32 c2, c1;

    if (*(u16 *)(s + 0x78) > 0) {
        a = P(s, 0x14) + 0x40;
        t = P(P(s, 8), 0x14) + 0x40;
        v_distxz(t, a);                         /* (the original drops this distance) */
        v4_sub(d, t, a);
        d[1] = 0.0f;
        if ((ORDERS(s) & 0x3C00) == 0) {
            if (s[0x7C] == 0) {
                c1 = 1;
                c2 = 90;
            } else if (s[0x7C] == 1) {
                c1 = 25;
                c2 = 20;
            } else if (s[0x7C] == 2) {
                c1 = 20;
                c2 = 10;
            } else {
                c1 = 10;
                c2 = 1;
            }
            if (RANDOM() % 100 < c1)
                ORDERS(s) |= 0x400;
            else if (RANDOM() % 100 < c2)
                ORDERS(s) |= 0x800;
            else
                ORDERS(s) |= (RANDOM() & 1) != 0 ? 0x1000 : 0x2000;
        }
        if ((ORDERS(s) & 0x800) != 0) {
            v4_scale(d, d, -1.0f);
        } else if ((ORDERS(s) & 0x1000) != 0) {
            v4_cross(d, d, VEC_UP);
        } else if ((ORDERS(s) & 0x2000) != 0) {
            v4_cross(d, d, VEC_UP);
            v4_scale(d, d, -1.0f);
        }
        func_00204CB0(s, d);
    } else {
        ORDERS(s) &= 0xFFFFC1FF;
        stop_target(P(s, 0x14));
    }
}

/* 0x00202000, 0x408 bytes. Soldier `s` turns toward its target (or its group's facing / heading),
 * at most a few degrees a frame; with order bit 1 it also aims up or down at the target. A turn
 * beyond 45 degrees becomes a move (order bit 0x10). */
void func_00202000(u8 *s)
{
    u8 *a, *g, *t;
    float d[4], ang, diff, adiff, step, pitch, *rot;

    t = P(s, 8);
    if (!is_set(t)) {
        if ((FLAGS(s) & 0x180) != 0) {
            float sn, cs;

            g = P(s, 0x10);
            if (g[0x7B] != 4 && g[0x7B] != 3)
                return;
            f_sincos(F(g, 0x20), &sn, &cs);
            d[0] = sn;
            d[1] = 0.0f;
            d[2] = cs;
            d[3] = 0.0f;
        } else {
            v4_copy(d, P(REC(*(int *)(P(s, 0x10) + 0x14)), 0x14) + 0x70);
        }
    } else if (side_of(s) == side_of(t)) {
        v4_copy(d, P(t, 0x14) + 0x70);
    } else {
        v4_sub(d, P(t, 0x14) + 0x40, P(s, 0x14) + 0x40);
    }
    rot = (float *)(P(s, 0x14) + 0x50);
    ang = f_angle(d[0], d[2]);
    diff = ang - rot[1];
    if (diff > PI)
        diff -= TWO_PI;
    else if (diff < -PI)
        diff += TWO_PI;
    adiff = f_abs(diff);
    step = 0.06981317f * F(P(s, 0x14), 0x24C);
    if (adiff > step) {
        if (diff < 0.0f)
            step = -step;
        ang = rot[1] + step;
        ang = PI < ang ? ang - TWO_PI : -PI >= ang ? TWO_PI + ang : ang;
    }
    if ((ORDERS(s) & 1) != 0) {
        if (adiff <= 0.06981317f)
            pitch = -f_angle(d[1], v_distxz(d, VEC_ZERO));
        else
            pitch = 0.0f;
        a = P(s, 0x14);
        F(a, 0x238) = ang;
        BIT(a, 0x27C, 0) = 0;
        F(a, 0x230) = 0.034906585f;
        F(a, 0x240) = pitch;
        F(a, 0x240) = 0.5235988f > F(a, 0x240) ? F(a, 0x240) : 0.5235988f;
        F(a, 0x240) = -0.5235988f > F(a, 0x240) ? -0.5235988f : F(a, 0x240);
    } else if (adiff <= 0.7853982f) {
        a = P(s, 0x14);
        F(a, 0x238) = ang;
        BIT(a, 0x27C, 0) = 0;
        F(a, 0x54) = ang;
    } else {
        d[1] = 0.0f;
        func_00204CB0(s, d);
        ORDERS(s) |= 0x10;
    }
}

/* 0x00202410, 0x200 bytes, matching. Soldier `s` may answer an attacking enemy target that is close (and
 * in its hit range) with order 6 (counter). */
void func_00202410(u8 *s)
{
    u8 *t, *a, *ta;
    u32 chance;

    t = P(s, 8);
    if (t == 0 || !in_use(t))
        return;
    {
        if (side_of(s) != side_of(t) && (FLAGS(t) & 0x2000) == 0) {
            a = P(s, 0x14);
            if ((*(u32 *)(P(a, 0x210) + 0x18) & 2) != 0) {
                func_001F14E0(s);
                chance = func_002051F0(s, 0);
                if (RANDOM() % 100 < chance) {
                    ta = P(t, 0x14);
                    if (P(P(ta, 0x210), 0x14) != 0 && in_range(F(ta, 0x21C), P(P(ta, 0x210), 0x14))
                        && v_dist2(a + 0x40, ta + 0x40) <= 250000.0f) {
                        stop_target(a);
                        func_00204CD0(s, 0x80000);
                        set_order(s, 6);
                        ORDERS(s) &= ~0x80000;
                    }
                }
            }
        }
    }
}

/* 0x00202610, 0x1E0 bytes, matching. Soldier `s` (attacking or guarding) reacts to a target that faces it
 * while charging: order 6 (counter) for kinds 8-11 when its actor can, a dodge (0x206080)
 * otherwise. Whether it reacted. */
int func_00202610(u8 *s)
{
    u8 *t, *ta, *a;
    float d[4], dot;
    u8 *q;
    int kind, counters;

    if ((FLAGS(s) & 0x2000) != 0)
        return 0;
    t = P(s, 8);
    if (!is_set(t))
        return 0;
    if (s[0x7C] >= 2)
        return 0;
    ta = P(t, 0x14);
    if (!BIT(ta, 0x19C, 1))
        return 0;
    a = P(s, 0x14);
    q = a + 0x90;
    v4_sub(d, ta + 0x90, q);
    d[1] = 0.0f;
    v4_normal(d, d);
    dot = v_dot(d, a + 0x70);
    if (dot < 0.0f || dot * dot < 0.5f)
        return 0;
    kind = P(s, 0x68)[0x1C];
    counters = 0;
    if (!(kind < 8) && kind <= 11)
        counters = 1;
    if (counters) {
        if ((*(u32 *)(P(a, 0x210) + 0x18) & 2) == 0)
            return 0;
        stop_target(a);
        func_00204CD0(s, 0x80000);
        set_order(s, 6);
        ORDERS(s) &= ~0x80000;
    } else {
        func_00206080(s);
    }
    return 1;
}

/* 0x002027F0, 0x304 bytes, matching. While soldier `s`'s actor plays motion 0x70 or 0x72, a close enemy
 * attacker (in its hit range) may make it turn and counter (order 6) when in front, or step
 * aside when behind. Whether it reacted. */
int func_002027F0(u8 *s)
{
    u8 *a = P(s, 0x14), *t, *ta;
    u16 motion;
    u32 chance;
    float d[4], lim;

    motion = P(a, 0x214) == 0 ? 0xFFFF : *(u16 *)P(a, 0x214);
    if (motion != 0x70 && motion != 0x72)
        return 0;
    t = P(s, 8);
    if (t == 0 || (FLAGS(t) & 1) == 0)
        return 0;
    if (side_of(s) == side_of(t))
        return 0;
    func_001F14E0(s);
    chance = func_002051F0(s, 1);
    if (!(RANDOM() % 100 < chance))
        return 0;
    ta = P(t, 0x14);
    if (P(P(ta, 0x210), 0x14) == 0)
        return 0;
    if (!in_range(F(ta, 0x21C), P(P(ta, 0x210), 0x14)))
        return 0;
    if (!(v_dist2(a + 0x90, ta + 0x90) <= 250000.0f))
        return 0;
    stop_target(a);
    v4_sub(d, ta + 0x90, a + 0x90);
    lim = 0.0f;
    if (v_dot(d, a + 0x70) >= lim) {
        func_00202000(s);
        func_00204CD0(s, 0x80000);
        set_order(s, 6);
        ORDERS(s) &= ~0x80000;
    } else {
        v4_cross(d, d, VEC_UP);
        if ((RANDOM() & 1) != 0)
            v4_scale(d, d, -1.0f);
        d[1] = 0.0f;
        func_00204C90(s, d, 0x40);
    }
    return 1;
}

/* 0x00202C50, 0x254 bytes, matching. When its actor is hit (state flag 0x1000), soldier `s` may answer its
 * target by chance (table byte 10): order 2 with move 0x22/0x23 when close, a charge
 * (0x204D00) when farther. Whether it reacted. */
int func_00202C50(u8 *s)
{
    u8 *a = P(s, 0x14), *t, *g;
    float q[4], p[4], d2;
    u32 chance;
    int act;

    if ((*(u32 *)(P(a, 0x210) + 0x18) & 0x1000) == 0)
        return 0;
    t = P(s, 8);
    if (!is_set(t))
        return 0;
    chance = func_001F14E0(s)[10];
    v4_copy(q, P(s, 0x14) + 0x40);
    g = P(t, 0x14) + 0x40;
    v4_copy(p, g);
    d2 = v_dist2(p, q);
    if (d2 <= 160000.0f) {
        if (!(RANDOM() % 100 < chance / 3))
            return 0;
        set_order(s, 2);
        if (!(f_abs(F(a, 0x94) - F(a, 0xE0)) <= 200.0f) || (RANDOM() & 1) != 0)
            act = 0x23;
        else
            act = 0x22;
        func_00271A10(PS2_ADDR(s), act);
        return 1;
    }
    chance = chance / (d2 <= 640000.0f ? 10 : 3);
    if (!(RANDOM() % 100 < chance))
        return 0;
    func_00204D00(s, 0x10);
    return 1;
}

/* 0x002040C0, 0x240 bytes, matching. Officer order 0x400 (escort?): officer `s` stays by a commander
 * (moving toward it with 0x182960 while too far), or follows its own route under flags
 * 0x60000. */
void func_002040C0(u8 *s)
{
    u8 *a;

    if (is_set(P(s, 0xC))) {
        stop_target(P(s, 0x14));
        return;
    }
    if ((FLAGS(s) & 0x60000) != 0) {
        if ((ORDERS(s) & 0x1000000) != 0) {
            if (func_00206290(s) != 0) {
                if (func_00206C70(s) != 0) {
                    stop_target(P(s, 0x14));
                    ORDERS(s) &= ~0x1000000;
                } else {
                    func_00207930(s);
                }
            } else {
                set_order(s, 0);
                ORDERS(s) &= ~0x1000000;
            }
        } else {
            stop_target(P(s, 0x14));
            set_order(s, 0);
        }
    } else {
        a = P(s, 0x14);
        if (v_distxz2(a + 0x40, P(REC(0), 0x14) + 0x40) > NEAR_LIMIT
            && (!TWO_PLAYERS || v_distxz2(a + 0x40, P(REC(1), 0x14) + 0x40) > NEAR_LIMIT))
            func_00182960(s);
        else
            stop_target(a);
    }
}

/* Keeps the guard `s`'s target `t` when it is still a valid one, else picks one by its kind. */
static inline int find_guard_target(float lim, u8 *s, u8 *c, u8 *t)
{
    if (is_set(P(s, 8)) && (FLAGS(t) & 1) != 0 && (FLAGS(t) & 2) == 0 && t != c
        && func_00190610(P(t, 0x14) + 0x40, 2) == 0)
        return 1;
    switch (P(s, 0x68)[0x1C]) {
    case 0xC:
        return guard_0027D340(lim, s, c);
    case 0x10:
        return guard_0027CD70(lim, s, c);
    case 0xD:
        return guard_0027B350(lim, s, c);
    case 0xE:
    case 0xF:
        return guard_0027BB70(lim, s, c);
    case 0x11:
        return guard_0027C690(lim, s, c);
    }
    return 0;
}

/* 0x00204300, 0x2D4 bytes, matching. Officer orders 0x20/0x40 (guard the commander?): officer `s` goes
 * back to its side's commander when beyond its range (func_001F1360), else keeps its target or
 * picks one by its kind; with none it stops (order 0). */
void func_00204300(u8 *s)
{
    u8 *c, *t, *a;
    float lim, d2;
    enum { MINE, THEIRS } side;

if ((FLAGS(s) & 0x20) != 0)
        side = MINE;
    else
        side = THEIRS;
    c = REC(side);
    lim = func_001F1360(s, 1);
    a = P(c, 0x14) + 0x40;
    d2 = v_distxz2(P(s, 0x14) + 0x40, a);
    if (d2 > lim) {
        u8 *w = s + 0x98;

        w[0x11] = d2 > NEAR_LIMIT ? 1 : 0;
        set_target(s, c);
        ORDERS(s) |= 0x2000000;
        if (func_00206290(s) != 0)
            func_00207930(s);
        return;
    }
    t = P(s, 8);
    ORDERS(s) &= ~0x2000000;
    if (find_guard_target(lim, s, c, t) != 0) {
        func_002039F0(s, 0);
    } else {
        stop_target(P(s, 0x14));
        set_order(s, 0);
        set_target(s, 0);
    }
}

/* 0x00204920, 0x23C bytes, matching. Steps the battle officers' orders, a few records a frame (count at
 * scratchpad 0x70000164, resumed from 0x006AA57C) while the time budget lasts. */
void func_00204920(void)
{
    u32 n;
    u32 k;
    u8 *r;
    int stop = 0;
    u32 h;

    h = func_00102360(0x8340, (void *)func_001BB750, &stop);
    k = *(u32 *)(g_00693970 + 0x16C0C);
    for (n = 0; n < *(u32 *)PS2_PTR(0x70000164); n++) {
        if (stop != 0)
            break;
        r = REC(k);
        if (k < 0x8E)
            k++;
        else
            k = 0;
        if ((FLAGS(r) & 1) != 0 && (FLAGS(r) & 2) == 0 && r[0x7D] < 3) {
            if ((FLAGS(r) & 0xB000) == 0 && (ORDERS(r) & 0x200) == 0 && r[0x7D] == 0)
                stop_target(P(r, 0x14));
            if ((FLAGS(r) & 0xA46C) == 0)
                func_00203C70(r);
            else if ((FLAGS(r) & 0x60) != 0)
                func_00204300(r);
            else if ((FLAGS(r) & 0x2000) != 0)
                func_00203E40(PS2_ADDR(r));
            else if ((FLAGS(r) & 0x400) != 0)
                func_002040C0(r);
            else if ((FLAGS(r) & 0x8000) != 0)
                func_00204000(PS2_ADDR(r));
            else if ((FLAGS(r) & 0x10) != 0)
                func_00203F90(r);
        }
    }
    *(u32 *)(g_00693970 + 0x16C0C) = k;
    func_00102340((void *)PS2_PTR(h));
}

/* 0x00204B60, 0x44 bytes, matching. Soldier `s`'s actor moves toward its point +0x20 (flat), with move
 * flags `f`. */
void func_00204B60(u8 *s, u32 f)
{
    float d[4];
    u8 *t, *a;

    a = P(s, 0x14) + 0x40;
    t = s + 0x20;
    v4_sub(d, t, a);
    d[1] = 0.0f;
    func_00150290(P(s, 0x14), d, f);
}

/* 0x00204BF0, 0x60 bytes, matching. Soldier `s`'s actor circles its point +0x20 (the axis vector at
 * 0x00424D00 crossed with the flat offset). */
void func_00204BF0(u8 *s)
{
    float d[4];
    u8 *a, *b;

    b = s + 0x20;
    a = P(s, 0x14) + 0x40;
    v4_sub(d, a, b);
    d[1] = 0.0f;
    v4_cross(d, g_00424D00, d);
    func_001505B0(P(s, 0x14), d);
}

/* 0x00204F70, 0x228 bytes, matching. Whether soldier `s` may leave its group's formation: the group must
 * not be holding (mode 3), enough members must stay, and in mode 2 the target must be ahead
 * (or, under flag 0x1000, beyond 300). */
int func_00204F70(u8 *s)
{
    int members, need;
    float d[4];
    u8 *t;
    float lim;
    u8 *q;
    int away, check;
    u8 *k, *o;
    u8 *g = P(s, 0x10);
    int n;

    if (g[0x7A] == 3)
        return 0;
    switch (g[0x7B]) {
    case 4:
    case 3:
        if (func_003498B0(g, g) == 0)
            return 0;
        break;
    }
    k = P(s, 0x68);
    if ((*(u32 *)(k + 0x28) & 4) != 0) {
        need = 2;
        check = 0;
    } else if ((*(u32 *)(k + 0x28) & 0x20) != 0) {
        need = 3;
        check = 0;
    } else {
        need = 3;
        check = g[0x7A] == 2;
    }
    n = func_0034A5F0(g) + 1;
    members = 1;
    away = 0;
    for (o = P(s, 4); o != 0; o = P(o, 4)) {
        if ((FLAGS(o) & 0x4000) != 0)
            away++;
        members++;
    }
    if (away + (n - members) >= need)
        return 0;
    if (check) {
        t = P(s, 8);
        if (is_set(t)) {
            q = P(s, 0x14) + 0x40;
            v4_sub(d, P(t, 0x14) + 0x40, q);
            if ((FLAGS(s) & 0x1000) != 0) {
                if (v_dist2(d, VEC_ZERO) <= 90000.0f)
                    return 0;
            } else {
                lim = 0.0f;
                if (v_dot(P(s, 0x14) + 0x70, d) < lim)
                    return 0;
            }
        }
    }
    return 1;
}

/* The route point of map object `o`. */
static inline Place *object_place(u8 *o)
{
    if ((*(u32 *)(o + 0x80) & 0x20000) != 0)
        return &PLACE(o, 0x30);
    return &PLACE(o, 0x28);
}

/* Whether the group `g` has a place to go to. */
static inline int has_place(u8 *g)
{
    int ok = 1;

    if (0.0f == F(g, 0x38))
        ok = 0;
    return ok;
}

/* 0x00206290, 0x1E8 bytes, matching. Gives soldier `s` its next route goal: its group's commander place
 * (0x207830), its target, else its group's objects or point. Marks a new goal (order bit 4) and
 * drops bit 1 when it is beyond 1000. Whether it has one. */
int func_00206290(u8 *s)
{
    Place before, now, to;
    u8 *g, *t;
    float p[4];

    g = P(s, 0x10);
    before = PLACE(s, 0x18);
    if (func_00207830(s) == 0) {
        t = P(s, 8);
        if (is_set(t)) {
            if ((FLAGS(s) & 0x2000) == 0) {
                if ((FLAGS(s) & 0x400) != 0 || !is_set(P(s, 0xC))) {
                    v4_copy(p, P(t, 0x14) + 0x90);
                    func_002071F0(s, p);
                } else {
                    func_00237740(s);
                }
            }
        } else if (is_set(P(g, 0x18))) {
            to.q = object_place(P(g, 0x18))->q;
            func_00207260(s, (u8 *)&to);
        } else if (has_place(g)) {
            to.q = PLACE(g, 0x38).q;
            func_00207260(s, (u8 *)&to);
        } else if (is_set(P(g, 0x1C))) {
            to.q = object_place(P(g, 0x1C))->q;
            func_00207260(s, (u8 *)&to);
        } else {
            return 0;
        }
    }
    now.q = PLACE(s, 0x18).q;
    if (now.q != before.q) {
        ORDERS(s) |= 4;
        if (!(func_0018C3F0((float *)(s + 0x38), now.f) <= 1e6f))
            ORDERS(s) &= ~2;
    }
    return 1;
}

/* 0x00206590, 0x3B4 bytes, matching. Soldier `s` picks a target in the group its own group attacks (+0x18):
 * that group's officer, the member next to its own place, the nearest member, or (flag 0x2000)
 * the nearest commander. Whether it found one. */
int func_00206590(u8 *s)
{
    u8 *g, *og, *r, *c, *a, *b, *o, *pick;
    u32 want, n;
    float best, d2;

    set_target(s, 0);
    g = P(s, 0x10);
    og = P(g, 0x18);
    if ((*(u32 *)(og + 0x80) & 0x20000) == 0)
        return 0;
    if (g[0x79] == og[0x79])
        return 0;
    r = REC(*(int *)(og + 0x14));
    if ((FLAGS(s) & 0x2000) != 0) {
        if (g[0x79] == 0 || (*(u32 *)(og + 0x80) & 0x400) != 0) {
            if ((FLAGS(r) & 2) != 0)
                return 0;
            set_target(s, r);
        } else {
            a = P(s, 0x14) + 0x40;
            c = CMD(0);
            if (TWO_PLAYERS) {
                best = v_distxz2(a, P(c, 0x14) + 0x40);
                o = CMD(1);
                if (v_distxz2(a, P(o, 0x14) + 0x40) < best)
                    c = o;
            }
            if ((FLAGS(c) & 2) != 0)
                return 0;
            set_target(s, c);
        }
        return 1;
    }
    if (((*(u32 *)(og + 0x80) & 0x30) != 0 || (FLAGS(s) & 0x180) != 0 || (*(u32 *)(g + 0x80) & 0x180) != 0)
        && (FLAGS(r) & 2) == 0) {
        set_target(s, r);
        return 1;
    }
    n = s[0x7F];
    if (n != 0) {
        if ((n & 1) == 0)
            want = n - 1;
        else
            want = n + 1;
        for (o = r; o != 0; o = P(o, 4)) {
            if (want == o[0x7F] && (FLAGS(o) & 2) == 0) {
                set_target(s, o);
                return 1;
            }
        }
    }
    best = 1.5625e10f;
    b = P(s, 0x14) + 0x40;
    if (n >= 4)
        r = P(r, 4);
    pick = 0;
    for (; r != 0; r = P(r, 4)) {
        d2 = v_distxz2(b, P(r, 0x14) + 0x40);
        if (d2 < best && (FLAGS(r) & 2) == 0) {
            best = d2;
            pick = r;
        }
    }

    if (pick != 0) {
        set_target(s, pick);
        return 1;
    }
    return 0;
}

/* 0x00206950, 0x22C bytes, matching. Soldier `s` switches to the nearest enemy commander when it is closer
 * than its current (charging or flag 0x2000) target and within a range that grows with its place
 * in the group. Whether it switched. */
int func_00206950(u8 *s)
{
    u8 *c;
    float lim;
    u8 *o;
    u8 side = P(s, 0x10)[0x79];
    u8 *a = P(s, 0x14) + 0x40;
    u8 *t = P(s, 8);
    float d2;
    float best = 1.5625e10f;
    float r;
    float cur = 1.5625e10f;

    if (is_set(t) && ((FLAGS(t) & 0x200) != 0 || (FLAGS(s) & 0x2000) != 0))
        cur = v_distxz2(a, P(t, 0x14) + 0x90);
    c = REC(0);
    if (side != P(c, 0x10)[0x79])
        best = v_distxz2(a, P(c, 0x14) + 0x90);
    if (TWO_PLAYERS) {
        o = REC(1);
        if (side != P(o, 0x10)[0x79]) {
            d2 = v_distxz2(a, P(o, 0x14) + 0x90);
            if (d2 < best) {
                best = d2;
                c = o;
            }
        }
    }
    if (!(best < cur))
        return 0;
    if ((FLAGS(c) & 2) != 0)
        return 0;
    r = (float)(10 - s[0x7F]);
    lim = 0.75f * (r * (r * r)) + 300.0f;
    if (!(best <= lim * lim))
        return 0;
    set_target(s, c);
    return 1;
}

/* 0x00207830, 0x100 bytes, matching. When its group follows its officer (modes 0-1, or 2 for stance 3),
 * soldier `s` heads for the officer's place (0x2075A0, then 0x2071F0) and marks a new goal.
 * Whether it did. */
int func_00207830(u8 *s)
{
    float p[4] __attribute__((aligned(16)));
    u8 *g, *r, *from;
    float *turn;
    int busy;

    if ((FLAGS(s) & 0xC5EC) == 0) {
        g = P(s, 0x10);
        if ((*(u32 *)(g + 0x80) & 0x4000000) == 0
            && (g[0x7A] == 0 || g[0x7A] == 1 || (g[0x7A] == 2 && s[0x7C] == 3))) {
            r = REC(*(int *)(g + 0x14));
            from = P(r, 0x14);
            from += 0x90;
            v4_copy(p, from);
            turn = (float *)(P(r, 0x14) + 0x50);
            busy = func_00206C70(r) != 0;
            func_002075A0(turn[1], s, p, busy ^ 1);
            func_002071F0(s, p);
            ORDERS(s) |= 4;
            return 1;
        }
    }
    return 0;
}
