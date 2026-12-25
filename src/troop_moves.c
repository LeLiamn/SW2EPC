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
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x), fabsf(float x);
float vu0_angle(float x, float z);                    /* VU0 micro subroutine 0x30 */
void vu0_sincos(float a, float *s, float *c);         /* VU0 micro subroutine 0x20 */

int func_0027D340(float lim, u8 *s, u8 *cmd);
int func_0027B350(float lim, u8 *s, u8 *cmd);
int func_0027BB70(float lim, u8 *s, u8 *cmd);
int func_0027CD70(float lim, u8 *s, u8 *cmd);
int func_0027C690(float lim, u8 *s, u8 *cmd);

void func_00202000(u8 *s);
void func_00204300(u8 *s);
void func_002040C0(u8 *s);
int func_00206290(u8 *s);
int func_00207830(u8 *s);

#define SEED (*(u32 *)PS2_PTR(0x7000015C))               /* (scratchpad) the random seed */
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)
#define P(p, o) ((u8 *)PS2_PTR(*(u32 *)((p) + (o))))     /* the record a 32-bit field points to */
#define F(p, o) (*(float *)((p) + (o)))
#define FLAGS(s) (*(u32 *)((s) + 0xB8))
#define ORDERS(s) (*(u32 *)((s) + 0xBC))
#define REC(i) ((u8 *)PS2_PTR(0x006A3A30 + (i) * 0xC0))  /* battle officer i (0, 1: the commanders) */
#define TWO_PLAYERS ((*(u32 *)PS2_PTR(0x00669F60) & 2) != 0)
#define NEAR_LIMIT (*(float *)PS2_PTR(0x70000170))       /* (scratchpad) a squared distance */

#define PI 3.1415927f
#define TWO_PI 6.2831855f

/* The actor `a` forgets its move target (zero vector from the scratchpad). */
static void stop_target(u8 *a)
{
    *(u32 *)(a + 0x13C) = 0;
    *(u32 *)(a + 0x1D0) = *(u32 *)PS2_PTR(0x700000C0);
    *(u32 *)(a + 0x1D4) = *(u32 *)PS2_PTR(0x700000C4);
    *(u32 *)(a + 0x1D8) = *(u32 *)PS2_PTR(0x700000C8);
    *(u32 *)(a + 0x1DC) = *(u32 *)PS2_PTR(0x700000CC);
}

/* Sets soldier `s`'s order (its order bits 6-18 cleared). */
static void set_order(u8 *s, int o)
{
    ORDERS(s) &= 0xFFF8003F;
    s[0x7D] = o;
}

/* Soldier `s` targets record `t` (bit 1 of its orders cleared when the target changes). */
static void set_target(u8 *s, u8 *t)
{
    if (*(u32 *)(s + 8) != PS2_ADDR(t))
        ORDERS(s) &= ~2;
    *(u32 *)(s + 8) = PS2_ADDR(t);
}

/* Soldier `s` drops its target. */
static void clear_target(u8 *s)
{
    if (*(u32 *)(s + 8) != 0)
        ORDERS(s) &= ~2;
    *(u32 *)(s + 8) = 0;
}

/* Squared flat (x, z) distance between the points `a` and `b`. */
static float hdist2(const u8 *a, const u8 *b)
{
    float x = F(b, 0) - F(a, 0), z = F(b, 8) - F(a, 8);

    return x * x + z * z;
}

/* Squared distance between the points `a` and `b`. */
static float dist2(const u8 *a, const u8 *b)
{
    float x = F(b, 0) - F(a, 0), y = F(b, 4) - F(a, 4), z = F(b, 8) - F(a, 8);

    return x * x + y * y + z * z;
}

/* out = b - a (four components). */
static void vsub(float *out, const u8 *b, const u8 *a)
{
    int i;

    for (i = 0; i < 4; i++)
        out[i] = F(b, i * 4) - F(a, i * 4);
}

static void vcopy(float *out, const u8 *a)
{
    int i;

    for (i = 0; i < 4; i++)
        out[i] = F(a, i * 4);
}

static void vscale(float *v, float k)
{
    int i;

    for (i = 0; i < 4; i++)
        v[i] *= k;
}

/* out = a x b, w = 0 (out may be a or b). */
static void vcross(float *out, const float *a, const float *b)
{
    float x = a[1] * b[2] - b[1] * a[2];
    float y = a[2] * b[0] - b[2] * a[0];
    float z = a[0] * b[1] - b[0] * a[1];

    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = 0.0f;
}

static float vdot3(const float *a, const u8 *b)
{
    return a[0] * F(b, 0) + a[1] * F(b, 4) + a[2] * F(b, 8);
}

/* Whether the actor `a`'s value +0x21C lies in the range of hit range record `r` (+5, +6). */
static int in_range(u8 *a, u8 *r)
{
    float v = F(a, 0x21C);

    return (float)r[5] <= v && v <= (float)r[6];
}

/* 0x00201990, 0x29C bytes. Order 0x200 (step aside): until its wait runs out, soldier `s` backs
 * off, circles left or right of its target or keeps its line, chosen once by chance from its
 * stance (order bits 0x400-0x2000). */
void func_00201990(u8 *s)
{
    u8 *a, *t;
    float d[4];
    u32 c1, c2, f;

    if (*(u16 *)(s + 0x78) == 0) {
        ORDERS(s) &= 0xFFFFC1FF;
        stop_target(P(s, 0x14));
        return;
    }
    a = P(s, 0x14) + 0x40;
    t = P(P(s, 8), 0x14) + 0x40;
    /* (the original also works out the flat distance between them here and drops it) */
    vsub(d, t, a);
    d[1] = 0.0f;
    if ((ORDERS(s) & 0x3C00) == 0) {
        switch (s[0x7C]) {
        case 0:
            c1 = 1;
            c2 = 90;
            break;
        case 1:
            c1 = 25;
            c2 = 20;
            break;
        case 2:
            c1 = 20;
            c2 = 10;
            break;
        default:
            c1 = 10;
            c2 = 1;
            break;
        }
        if (RANDOM() % 100 < c1)
            ORDERS(s) |= 0x400;
        else if (RANDOM() % 100 < c2)
            ORDERS(s) |= 0x800;
        else
            ORDERS(s) |= (RANDOM() & 1) != 0 ? 0x1000 : 0x2000;
    }
    f = ORDERS(s);
    if ((f & 0x800) != 0) {
        vscale(d, -1.0f);
    } else if ((f & 0x1000) != 0) {
        vcross(d, d, (const float *)PS2_PTR(0x70000010));
    } else if ((f & 0x2000) != 0) {
        vcross(d, d, (const float *)PS2_PTR(0x70000010));
        vscale(d, -1.0f);
    }
    func_00204CB0(s, d);
}

/* 0x00202000, 0x408 bytes. Soldier `s` turns toward its target (or its group's facing / heading),
 * at most a few degrees a frame; with order bit 1 it also aims up or down at the target. A turn
 * beyond 45 degrees becomes a move (order bit 0x10). */
void func_00202000(u8 *s)
{
    u32 tt = *(u32 *)(s + 8);
    u8 *a, *g, *t;
    float d[4], ang, diff, adiff, step, pitch, sn, cs;
    const float *zero = (const float *)PS2_PTR(0x700000C0);

    g = P(s, 0x10);
    if (tt == 0) {
        if ((FLAGS(s) & 0x180) == 0) {
            vcopy(d, P(REC(*(int *)(g + 0x14)), 0x14) + 0x70);
        } else {
            if (g[0x7B] != 4 && g[0x7B] != 3)
                return;
            vu0_sincos(F(g, 0x20), &sn, &cs);
            d[0] = sn;
            d[1] = 0.0f;
            d[2] = cs;
            d[3] = 0.0f;
        }
    } else {
        t = (u8 *)PS2_PTR(tt);
        if (g[0x79] == P(t, 0x10)[0x79])
            vcopy(d, P(t, 0x14) + 0x70);
        else
            vsub(d, P(t, 0x14) + 0x40, P(s, 0x14) + 0x40);
    }
    a = P(s, 0x14);
    ang = vu0_angle(d[0], d[2]);
    diff = ang - F(a, 0x54);
    if (PI < diff)
        diff -= TWO_PI;
    else if (diff < -PI)
        diff += TWO_PI;
    adiff = fabsf(diff);
    step = 0.06981317f * F(a, 0x24C);
    if (step < adiff) {
        if (diff < 0.0f)
            step = -step;
        ang = F(a, 0x54) + step;
        if (PI < ang)
            ang -= TWO_PI;
        else if (ang <= -PI)
            ang += TWO_PI;
    }
    if ((ORDERS(s) & 1) != 0) {
        if (adiff <= 0.06981317f) {
            float x = zero[0] - d[0], z = zero[2] - d[2];

            pitch = -vu0_angle(d[1], sqrtf(x * x + z * z));
        } else {
            pitch = 0.0f;
        }
        F(a, 0x238) = ang;
        a[0x27C] &= ~1;
        F(a, 0x230) = 0.034906585f;
        F(a, 0x240) = pitch;
        if (0.5235988f <= pitch)
            pitch = 0.5235988f;
        F(a, 0x240) = pitch;
        F(a, 0x240) = -0.5235988f <= pitch ? pitch : -0.5235988f;
    } else if (adiff <= 0.7853982f) {
        F(a, 0x238) = ang;
        a[0x27C] &= ~1;
        F(a, 0x54) = ang;
    } else {
        d[1] = 0.0f;
        func_00204CB0(s, d);
        ORDERS(s) |= 0x10;
    }
}

/* 0x00202410, 0x200 bytes. Soldier `s` may answer an attacking enemy target that is close (and
 * in its hit range) with order 6 (counter). */
void func_00202410(u8 *s)
{
    u32 tt = *(u32 *)(s + 8);
    u8 *t, *a, *ta;
    u32 chance;

    if (tt == 0)
        return;
    t = (u8 *)PS2_PTR(tt);
    if ((FLAGS(t) & 1) == 0)
        return;
    if (P(s, 0x10)[0x79] == P(t, 0x10)[0x79])
        return;
    if ((FLAGS(t) & 0x2000) != 0)
        return;
    a = P(s, 0x14);
    if ((*(u32 *)(P(a, 0x210) + 0x18) & 2) == 0)
        return;
    func_001F14E0(s);
    chance = (u32)func_002051F0(s, 0);
    if (RANDOM() % 100 >= chance)
        return;
    ta = P(t, 0x14);
    if (*(u32 *)(P(ta, 0x210) + 0x14) == 0)
        return;
    if (!in_range(ta, P(P(ta, 0x210), 0x14)))
        return;
    if (dist2(a + 0x40, ta + 0x40) <= 250000.0f) {
        stop_target(a);
        func_00204CD0(s, 0x80000);
        set_order(s, 6);
        ORDERS(s) &= ~0x80000;
    }
}

/* 0x00202610, 0x1E0 bytes. Soldier `s` (attacking or guarding) reacts to a target that faces it
 * while charging: order 6 (counter) for kinds 8-11 when its actor can, a dodge (0x206080)
 * otherwise. Whether it reacted. */
int func_00202610(u8 *s)
{
    u8 *ta, *a, *k;
    float d[4], len, dot;

    if ((FLAGS(s) & 0x2000) != 0)
        return 0;
    if (*(u32 *)(s + 8) == 0)
        return 0;
    if (s[0x7C] >= 2)
        return 0;
    ta = P(P(s, 8), 0x14);
    if ((ta[0x19C] & 2) == 0)
        return 0;
    a = P(s, 0x14);
    vsub(d, ta + 0x90, a + 0x90);
    d[1] = 0.0f;
    len = SW2E_NZ(sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
    d[0] = d[0] * (1.0f / len);
    d[1] = d[1] * (1.0f / len);
    d[2] = d[2] * (1.0f / len);
    d[3] = 0.0f;
    dot = vdot3(d, a + 0x70);
    if (dot < 0.0f || dot * dot < 0.5f)
        return 0;
    k = P(s, 0x68);
    if (k[0x1C] >= 8 && k[0x1C] < 12) {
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

/* 0x002027F0, 0x304 bytes. While soldier `s`'s actor plays motion 0x70 or 0x72, a close enemy
 * attacker (in its hit range) may make it turn and counter (order 6) when in front, or step
 * aside when behind. Whether it reacted. */
int func_002027F0(u8 *s)
{
    u8 *a = P(s, 0x14), *t, *ta;
    u32 tt;
    u16 motion;
    u32 chance;
    float d[4];

    motion = *(u32 *)(a + 0x214) == 0 ? 0xFFFF : *(u16 *)P(a, 0x214);
    if (motion != 0x70 && motion != 0x72)
        return 0;
    tt = *(u32 *)(s + 8);
    if (tt == 0)
        return 0;
    t = (u8 *)PS2_PTR(tt);
    if ((FLAGS(t) & 1) == 0)
        return 0;
    if (P(s, 0x10)[0x79] == P(t, 0x10)[0x79])
        return 0;
    func_001F14E0(s);
    chance = (u32)func_002051F0(s, 1);
    if (RANDOM() % 100 >= chance)
        return 0;
    ta = P(t, 0x14);
    if (*(u32 *)(P(ta, 0x210) + 0x14) == 0)
        return 0;
    if (!in_range(ta, P(P(ta, 0x210), 0x14)))
        return 0;
    if (!(dist2(a + 0x90, ta + 0x90) <= 250000.0f))
        return 0;
    stop_target(a);
    vsub(d, ta + 0x90, a + 0x90);
    if (!(vdot3(d, a + 0x70) < 0.0f)) {
        func_00202000(s);
        func_00204CD0(s, 0x80000);
        set_order(s, 6);
        ORDERS(s) &= ~0x80000;
    } else {
        vcross(d, d, (const float *)PS2_PTR(0x70000010));
        if ((RANDOM() & 1) != 0)
            vscale(d, -1.0f);
        d[1] = 0.0f;
        func_00204C90(s, d, 0x40);
    }
    return 1;
}

/* 0x00202C50, 0x254 bytes. When its actor is hit (state flag 0x1000), soldier `s` may answer its
 * target by chance (table byte 10): order 2 with move 0x22/0x23 when close, a charge
 * (0x204D00) when farther. Whether it reacted. */
int func_00202C50(u8 *s)
{
    u8 *a = P(s, 0x14), *t, *tab;
    u32 tt;
    float d2;
    u32 div;

    if ((*(u32 *)(P(a, 0x210) + 0x18) & 0x1000) == 0)
        return 0;
    tt = *(u32 *)(s + 8);
    if (tt == 0)
        return 0;
    t = (u8 *)PS2_PTR(tt);
    tab = func_001F14E0(s);
    d2 = dist2(P(t, 0x14) + 0x40, P(s, 0x14) + 0x40);
    if (d2 <= 160000.0f) {
        if (RANDOM() % 100 >= (u32)tab[10] / 3)
            return 0;
        set_order(s, 2);
        if (!(fabsf(F(a, 0x94) - F(a, 0xE0)) <= 200.0f) || (RANDOM() & 1) != 0)
            func_00271A10(PS2_ADDR(s), 0x23);
        else
            func_00271A10(PS2_ADDR(s), 0x22);
        return 1;
    }
    div = d2 <= 640000.0f ? 10 : 3;
    if (RANDOM() % 100 >= (u32)tab[10] / div)
        return 0;
    func_00204D00(s, 0x10);
    return 1;
}

/* 0x002040C0, 0x240 bytes. Officer order 0x400 (escort?): officer `s` stays by a commander
 * (moving toward it with 0x182960 while too far), or follows its own route under flags
 * 0x60000. */
void func_002040C0(u8 *s)
{
    u8 *a;
    float lim;

    if (*(u32 *)(s + 0xC) != 0) {
        stop_target(P(s, 0x14));
        return;
    }
    if ((FLAGS(s) & 0x60000) != 0) {
        if ((ORDERS(s) & 0x1000000) == 0) {
            stop_target(P(s, 0x14));
            set_order(s, 0);
            return;
        }
        if (func_00206290(s) == 0) {
            set_order(s, 0);
            ORDERS(s) &= ~0x1000000;
            return;
        }
        if (func_00206C70(s) == 0) {
            func_00207930(s);
            return;
        }
        stop_target(P(s, 0x14));
        ORDERS(s) &= ~0x1000000;
        return;
    }
    a = P(s, 0x14);
    lim = NEAR_LIMIT;
    if (hdist2(a + 0x40, P(REC(0), 0x14) + 0x40) <= lim
        || (TWO_PLAYERS && hdist2(a + 0x40, P(REC(1), 0x14) + 0x40) <= lim))
        stop_target(a);
    else
        func_00182960(s);
}

/* 0x00204300, 0x2D4 bytes. Officer orders 0x20/0x40 (guard the commander?): officer `s` goes
 * back to its side's commander when beyond its range (func_001F1360), else keeps its target or
 * picks one by its kind; with none it stops (order 0). */
void func_00204300(u8 *s)
{
    u8 *c = REC((FLAGS(s) & 0x20) == 0), *t;
    float lim = func_001F1360(s, 1), d2;
    u32 tt;
    int r;

    d2 = hdist2(P(s, 0x14) + 0x40, P(c, 0x14) + 0x40);
    if (!(d2 <= lim)) {
        s[0xA9] = !(d2 <= NEAR_LIMIT);
        set_target(s, c);
        ORDERS(s) |= 0x2000000;
        if (func_00206290(s) != 0)
            func_00207930(s);
        return;
    }
    ORDERS(s) &= ~0x2000000;
    tt = *(u32 *)(s + 8);
    t = (u8 *)PS2_PTR(tt);
    if (tt != 0 && (FLAGS(t) & 1) != 0 && (FLAGS(t) & 2) == 0 && t != c
        && func_00190610(P(t, 0x14) + 0x40, 2) == 0) {
        r = 1;
    } else {
        switch (P(s, 0x68)[0x1C]) {
        case 0xC:
            r = func_0027D340(lim, s, c);
            break;
        case 0xD:
            r = func_0027B350(lim, s, c);
            break;
        case 0xE:
        case 0xF:
            r = func_0027BB70(lim, s, c);
            break;
        case 0x10:
            r = func_0027CD70(lim, s, c);
            break;
        case 0x11:
            r = func_0027C690(lim, s, c);
            break;
        default:
            r = 0;
            break;
        }
    }
    if (r != 0) {
        func_002039F0(s, 0);
    } else {
        stop_target(P(s, 0x14));
        set_order(s, 0);
        clear_target(s);
    }
}

/* 0x00204920, 0x23C bytes. Steps the battle officers' orders, a few records a frame (count at
 * scratchpad 0x70000164, resumed from 0x006AA57C) while the time budget lasts. */
void func_00204920(void)
{
    int stop = 0;
    u32 h, n, k, f;
    u8 *r;

    h = func_00102360(0x8340, (void *)PS2_PTR(0x1BB750), &stop);
    k = *(u32 *)PS2_PTR(0x006AA57C);
    for (n = 0; n < *(u32 *)PS2_PTR(0x70000164); n++) {
        if (stop != 0)
            break;
        r = REC(k);
        k = k < 0x8E ? k + 1 : 0;
        f = FLAGS(r);
        if ((f & 1) == 0 || (f & 2) != 0 || r[0x7D] >= 3)
            continue;
        if ((f & 0xB000) == 0 && (ORDERS(r) & 0x200) == 0 && r[0x7D] == 0)
            stop_target(P(r, 0x14));
        f = FLAGS(r);
        if ((f & 0xA46C) == 0)
            func_00203C70(r);
        else if ((f & 0x60) != 0)
            func_00204300(r);
        else if ((f & 0x2000) != 0)
            func_00203E40(PS2_ADDR(r));
        else if ((f & 0x400) != 0)
            func_002040C0(r);
        else if ((f & 0x8000) != 0)
            func_00204000(PS2_ADDR(r));
        else if ((f & 0x10) != 0)
            func_00203F90(r);
    }
    *(u32 *)PS2_PTR(0x006AA57C) = k;
    func_00102340((void *)PS2_PTR(h));
}

/* 0x00204B60, 0x44 bytes. Soldier `s`'s actor moves toward its point +0x20 (flat), with move
 * flags `f`. */
void func_00204B60(u8 *s, u32 f)
{
    float d[4];

    vsub(d, s + 0x20, P(s, 0x14) + 0x40);
    d[1] = 0.0f;
    func_00150290(P(s, 0x14), d, f);
}

/* 0x00204BF0, 0x60 bytes. Soldier `s`'s actor circles its point +0x20 (the axis vector at
 * 0x00424D00 crossed with the flat offset). */
void func_00204BF0(u8 *s)
{
    float d[4];

    vsub(d, P(s, 0x14) + 0x40, s + 0x20);
    d[1] = 0.0f;
    vcross(d, (const float *)PS2_PTR(0x00424D00), d);
    func_001505B0(P(s, 0x14), d);
}

/* 0x00204F70, 0x228 bytes. Whether soldier `s` may leave its group's formation: the group must
 * not be holding (mode 3), enough members must stay, and in mode 2 the target must be ahead
 * (or, under flag 0x1000, beyond 300). */
int func_00204F70(u8 *s)
{
    u8 *g = P(s, 0x10), *k;
    u32 fl, o;
    int need, check, n, members, away;
    float d[4];

    if (g[0x7A] == 3)
        return 0;
    if ((g[0x7B] == 3 || g[0x7B] == 4) && func_003498B0(g, g) == 0)
        return 0;
    k = P(s, 0x68);
    fl = *(u32 *)(k + 0x28);
    if ((fl & 4) != 0) {
        need = 2;
        check = 0;
    } else if ((fl & 0x20) != 0) {
        need = 3;
        check = 0;
    } else {
        need = 3;
        check = g[0x7A] == 2;
    }
    n = (int)func_0034A5F0(g);
    members = 1;
    away = 0;
    for (o = *(u32 *)(s + 4); o != 0; o = *(u32 *)((u8 *)PS2_PTR(o) + 4)) {
        if ((FLAGS((u8 *)PS2_PTR(o)) & 0x4000) != 0)
            away++;
        members++;
    }
    if (away + (n + 1 - members) >= need)
        return 0;
    if (check && *(u32 *)(s + 8) != 0) {
        vsub(d, P(P(s, 8), 0x14) + 0x40, P(s, 0x14) + 0x40);
        if ((FLAGS(s) & 0x1000) != 0) {
            const float *zero = (const float *)PS2_PTR(0x700000C0);
            float x = zero[0] - d[0], y = zero[1] - d[1], z = zero[2] - d[2];

            if (x * x + y * y + z * z <= 90000.0f)
                return 0;
        } else if (vdot3(d, P(s, 0x14) + 0x70) < 0.0f) {
            return 0;
        }
    }
    return 1;
}

/* Soldier `s` heads for the route point of map object `o` (+0x30 under flag 0x20000, else
 * +0x28). */
static void go_to_object(u8 *s, u8 *o)
{
    u8 *p = (*(u32 *)(o + 0x80) & 0x20000) != 0 ? o + 0x30 : o + 0x28;
    u32 xz[2];

    xz[0] = *(u32 *)p;
    xz[1] = *(u32 *)(p + 4);
    func_00207260(s, (u8 *)xz);
}

/* 0x00206290, 0x1E8 bytes. Gives soldier `s` its next route goal: its group's commander place
 * (0x207830), its target, else its group's objects or point. Marks a new goal (order bit 4) and
 * drops bit 1 when it is beyond 1000. Whether it has one. */
int func_00206290(u8 *s)
{
    union { u32 w[2]; float f[2]; } before, now;
    u8 *g = P(s, 0x10), *t;
    float p[4];

    before.w[0] = *(u32 *)(s + 0x18);
    before.w[1] = *(u32 *)(s + 0x1C);
    if (func_00207830(s) == 0) {
        if (*(u32 *)(s + 8) != 0) {
            if ((FLAGS(s) & 0x2000) == 0) {
                if ((FLAGS(s) & 0x400) != 0 || *(u32 *)(s + 0xC) == 0) {
                    t = P(s, 8);
                    vcopy(p, P(t, 0x14) + 0x90);
                    func_002071F0(s, p);
                } else {
                    func_00237740(s);
                }
            }
        } else if (*(u32 *)(g + 0x18) != 0) {
            go_to_object(s, P(g, 0x18));
        } else if (F(g, 0x38) != 0.0f) {
            u32 xz[2];

            xz[0] = *(u32 *)(g + 0x38);
            xz[1] = *(u32 *)(g + 0x3C);
            func_00207260(s, (u8 *)xz);
        } else if (*(u32 *)(g + 0x1C) != 0) {
            go_to_object(s, P(g, 0x1C));
        } else {
            return 0;
        }
    }
    now.w[0] = *(u32 *)(s + 0x18);
    now.w[1] = *(u32 *)(s + 0x1C);
    if (now.w[0] != before.w[0] || now.w[1] != before.w[1]) {
        ORDERS(s) |= 4;
        if (!(func_0018C3F0((float *)(s + 0x38), now.f) <= 1e6f))
            ORDERS(s) &= ~2;
    }
    return 1;
}

/* 0x00206590, 0x3B4 bytes. Soldier `s` picks a target in the group its own group attacks (+0x18):
 * that group's officer, the member next to its own place, the nearest member, or (flag 0x2000)
 * the nearest commander. Whether it found one. */
int func_00206590(u8 *s)
{
    u8 *g, *og, *r, *c, *a, *o, *pick;
    u32 f, oa;
    u32 k, want;
    float best, d2;

    clear_target(s);
    g = P(s, 0x10);
    og = P(g, 0x18);
    f = *(u32 *)(og + 0x80);
    if ((f & 0x20000) == 0)
        return 0;
    if (g[0x79] == og[0x79])
        return 0;
    r = REC(*(int *)(og + 0x14));
    if ((FLAGS(s) & 0x2000) != 0) {
        if (g[0x79] == 0 || (f & 0x400) != 0) {
            if ((FLAGS(r) & 2) != 0)
                return 0;
            set_target(s, r);
        } else {
            a = P(s, 0x14) + 0x40;
            c = REC(0);
            if (TWO_PLAYERS) {
                float d0 = hdist2(a, P(REC(0), 0x14) + 0x40);
                float d1 = hdist2(a, P(REC(1), 0x14) + 0x40);

                if (d1 < d0)
                    c = REC(1);
            }
            if ((FLAGS(c) & 2) != 0)
                return 0;
            set_target(s, c);
        }
        return 1;
    }
    if (((f & 0x30) != 0 || (FLAGS(s) & 0x180) != 0 || (*(u32 *)(g + 0x80) & 0x180) != 0)
        && (FLAGS(r) & 2) == 0) {
        set_target(s, r);
        return 1;
    }
    k = s[0x7F];
    if (k != 0) {
        want = (k & 1) != 0 ? k + 1 : k - 1;
        for (oa = PS2_ADDR(r); oa != 0; oa = *(u32 *)(o + 4)) {
            o = (u8 *)PS2_PTR(oa);
            if (want == o[0x7F] && (FLAGS(o) & 2) == 0) {
                set_target(s, o);
                return 1;
            }
        }
    }
    best = 1.5625e10f;
    pick = 0;
    a = P(s, 0x14) + 0x40;
    oa = k < 4 ? PS2_ADDR(r) : *(u32 *)(r + 4);
    for (; oa != 0; oa = *(u32 *)(o + 4)) {
        o = (u8 *)PS2_PTR(oa);
        d2 = hdist2(a, P(o, 0x14) + 0x40);
        if (d2 < best && (FLAGS(o) & 2) == 0) {
            best = d2;
            pick = o;
        }
    }
    if (pick == 0)
        return 0;
    set_target(s, pick);
    return 1;
}

/* 0x00206950, 0x22C bytes. Soldier `s` switches to the nearest enemy commander when it is closer
 * than its current (charging or flag 0x2000) target and within a range that grows with its place
 * in the group. Whether it switched. */
int func_00206950(u8 *s)
{
    u32 tt = *(u32 *)(s + 8);
    u8 side = P(s, 0x10)[0x79], *a = P(s, 0x14) + 0x40, *t, *c;
    float best = 1.5625e10f, cur = 1.5625e10f, d2, r, lim;

    if (tt != 0) {
        t = (u8 *)PS2_PTR(tt);
        if ((FLAGS(t) & 0x200) != 0 || (FLAGS(s) & 0x2000) != 0)
            cur = hdist2(a, P(t, 0x14) + 0x90);
    }
    c = REC(0);
    if (side != P(c, 0x10)[0x79])
        best = hdist2(a, P(c, 0x14) + 0x90);
    if (TWO_PLAYERS && side != P(REC(1), 0x10)[0x79]) {
        d2 = hdist2(a, P(REC(1), 0x14) + 0x90);
        if (d2 < best) {
            best = d2;
            c = REC(1);
        }
    }
    if (!(best < cur))
        return 0;
    if ((FLAGS(c) & 2) != 0)
        return 0;
    r = (float)(10 - (int)s[0x7F]);
    lim = 300.0f + 0.75f * (r * (r * r));
    if (!(best <= lim * lim))
        return 0;
    set_target(s, c);
    return 1;
}

/* 0x00207830, 0x100 bytes. When its group follows its officer (modes 0-1, or 2 for stance 3),
 * soldier `s` heads for the officer's place (0x2075A0, then 0x2071F0) and marks a new goal.
 * Whether it did. */
int func_00207830(u8 *s)
{
    u8 *g, *r, *ra;
    u8 m;
    float p[4];
    int busy;

    if ((FLAGS(s) & 0xC5EC) != 0)
        return 0;
    g = P(s, 0x10);
    if ((*(u32 *)(g + 0x80) & 0x4000000) != 0)
        return 0;
    m = g[0x7A];
    if (!(m == 0 || m == 1 || (m == 2 && s[0x7C] == 3)))
        return 0;
    r = REC(*(int *)(g + 0x14));
    ra = P(r, 0x14);
    vcopy(p, ra + 0x90);
    busy = func_00206C70(r) != 0;
    func_002075A0(F(ra, 0x54), s, p, !busy);
    func_002071F0(s, p);
    ORDERS(s) |= 4;
    return 1;
}
