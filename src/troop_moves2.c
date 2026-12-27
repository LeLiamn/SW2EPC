/*
 * troop_moves.c - troop route steps, facing/charge decisions, an army comment message and actor effect toggles.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TROOP_MOVES2_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not in sw2e_protos.h (arguments as the machine code reads them). */
float vu0_angle(float x, float z);                  /* VU0 micro subroutine 0x30 */
float sqrtf(float x);
u8 *func_001C7FC0(int k, int a, int b, u32 f);      /* as declared in battle_units.c / draw_lists.c */

/* Own functions used before their definition. */
int func_00237800(u8 *s);

#define TM_SEED (*(u32 *)PS2_PTR(0x7000015C))        /* scratchpad LCG seed */
#define TM_LAYER (*(int *)PS2_PTR(0x70000D60))       /* scratchpad effect layer */
#define TM_SETTINGS_FLAGS (*(u32 *)PS2_PTR(0x00669F60))

/* Next LCG value, as a 0..99 roll. */
static inline u32 tm_roll100(void)
{
    TM_SEED = TM_SEED * 0x41C64E6D + 0x3039;
    return (TM_SEED >> 16 & 0xFFFF) % 100;
}

/* The troop's actor (+0x14) and its target troop (+0x08). */
static inline u8 *tm_actor(u8 *s)
{
    return (u8 *)PS2_PTR(*(u32 *)(s + 0x14));
}

/* Clears the order bits (6-18) of the troop state +0xBC and sets the order kind +0x7D. */
static inline void tm_set_order(u8 *s, int kind)
{
    *(u32 *)(s + 0xBC) &= 0xFFF8003F;
    s[0x7D] = (u8)kind;
}

/* Stops an actor's movement: speed? +0x13C = 0, move vector +0x1D0 = scratchpad zero vector. */
static inline void tm_stop_actor(u8 *act)
{
    *(u32 *)(act + 0x13C) = 0;
    v4_copy(act + 0x1D0, PS2_PTR(0x700000C0));
}

/* |x|: f_abs = the abs.s instruction, f_absbit = the sign bit cleared. */
#ifdef SW2E_PC
#define f_abs(x) fabsf(x)
#define f_absbit(x) fabsf(x)
float fabsf(float x);
#else
static inline float f_abs(float x)
{
    float r;

    asm {
        .set noreorder
        abs.s r, x
        .set reorder
    }
    return r;
}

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

/* Whether `x` is zero, give or take 0.0001. */
static inline int near_zero(float x)
{
    return !(0.0001f <= f_absbit(x));
}

/* Field cell (5000 units) of a ground position. */
static inline void tm_cell(u8 *c, const float *p)
{
    c[0] = (u8)((int)p[0] / 5000);
    c[1] = (u8)((int)p[1] / 5000);
}

/* 0x0022CDA0, 0x8C bytes, matching. Starts route `r` from `start` toward `goal`: plans it (0x22CD40) and takes
 * its first step (0x22CD70); on success sets the step speed? +0x24 (+0x20, else 1000) and the current
 * point +0x28 to `goal`. Returns 1, or 0 with the route cleared (+0x28 = 0). */
int func_0022CDA0(u8 *r, unsigned long long *goal, int start)
{
    u8 step[8];

    if (func_0022CD40(PS2_ADDR(r), PS2_ADDR(goal), start) != 0 && func_0022CD70(r, step) != 0) {
        if (*(float *)(r + 0x20) == 0.0f)
            *(float *)(r + 0x24) = 1000.0f;
        else
            *(float *)(r + 0x24) = *(float *)(r + 0x20);
        *(unsigned long long *)(r + 0x28) = *goal;
        return 1;
    }
    *(u32 *)(r + 0x28) = 0;
    return 0;
}

/* A ground point (x, z), copied whole. */
typedef union {
    unsigned long long q;
    float f[2];
} Ground;

/* A route as 0x22CD40 plans it. */
typedef struct {
    unsigned long long goal;
    u8 pad_08[2], kind, pad_0B[9];
    u32 node;
    unsigned long long pad_18[2];
} Route;

/* Moves the current point (+0x28) of route `r` to `p` when the field allows it; else ends the route. */
static inline int route_goto(u8 *r, const Ground *p)
{
    u8 from[2], to[2];

    tm_cell(from, (float *)(r + 0x28));
    tm_cell(to, p->f);
    if (func_0018C420(from, to) == 1 && func_0018F7D0(from, func_0018C320(from, to), r[10]) == 0) {
        *(u32 *)(r + 0x28) = 0;
        return 0;
    }
    *(unsigned long long *)(r + 0x28) = p->q;
    return 1;
}

/* 0x0022CE30, 0x4AC bytes, matching. Advances route `r` one step and writes the point to head for in `out`.
 * Without a current node (+0x0C) it heads for the end point +0x00 when the field allows the move;
 * otherwise it moves along the node by the factor +0x24, re-plans from there and keeps or replaces
 * the route. Returns 1, or 0 when the route ends or fails (+0x28 = 0). */
int func_0022CE30(u8 *r, unsigned long long *out)
{
    u8 step[8];
    Ground pos, next;
    Route route;                        /* re-planned route, 0x20 bytes copied */
    float a[4], b[4], l[4];
    u32 node;
    int again, same, ok;
    float *dl, *at, *to;

    if (*(float *)(r + 0x28) == 0.0f)
        return 0;
    node = *(u32 *)(r + 0xC);
    if (node == 0) {
        ok = route_goto(r, (Ground *)r);
    } else {
        pos.q = *(unsigned long long *)PS2_PTR(node);
        again = 1;
        if (*(float *)(r + 0x24) <= 1.0f) {
            /* Point a fraction +0x24 of the way from the current point to the node. */
            func_001911A0(a, (float *)(r + 0x28));
            func_001911A0(b, pos.f);
            dl = l;
            to = b;
            at = a;
            v4_sub(dl, to, at);
            v4_scale(dl, dl, *(float *)(r + 0x24));
            v4_add(to, at, dl);
            func_00191200(pos.f, b);
            route.kind = 0;
            if (func_0022CD40(PS2_ADDR(&route), PS2_ADDR(pos.f), PS2_ADDR(r)) != 0) {
                if (node == route.node) {
                    if (near_zero(*(float *)(r + 0x24) - 1.0f)) {
                        *(float *)(r + 0x24) = 1.0f;
                    } else {
                        again = 0;
                        *(float *)(r + 0x24) = *(float *)(r + 0x24) / (1.0f - *(float *)(r + 0x24));
                    }
                } else {
                    *(float *)(r + 0x24) = *(float *)(r + 0x20);
                    same = 0;
                    if (route.node != 0) {
                        next.q = *(unsigned long long *)PS2_PTR(route.node);
                        if (near_zero(f_abs(next.f[0] - pos.f[0]) + f_abs(next.f[1] - pos.f[1]))) {
                            same = 1;
                            *(float *)(r + 0x24) = *(float *)(r + 0x24) + 1.0f;
                        }
                    }
                    if (!same)
                        func_00118AC0((u32 *)r, (u8 *)&route, 0x20);
                }
            } else {
                *(u32 *)(r + 0x28) = 0;
                return 0;
            }
        } else if (*(float *)(r + 0x20) != 0.0f) {
            *(float *)(r + 0x24) = *(float *)(r + 0x24) - 1.0f;
        }
        if (again && func_0022CD70(r, step) == 0) {
            *(u32 *)(r + 0x28) = 0;
            return 0;
        }
        ok = route_goto(r, &pos);
    }
    if (ok) {
        *out = *(unsigned long long *)(r + 0x28);
        return 1;
    }
    return 0;
}

/* 0x00237740, 0x80 bytes, matching. Moves troop `s` to a point 90 units to the side of its target's actor
 * (+0x90), along the cross product of its own facing (+0x70) and the scratchpad up? vector. */
void func_00237740(u8 *s)
{
    float v[4];

    u8 *dir = PS2_LOADP(u8 *, s + 0x14) + 0x70;

    v4_cross(v, dir, PS2_PTR(0x70000010));
    v4_scale(v, v, 90.0f);
    v4_add(v, v, PS2_LOADP(u8 *, PS2_LOADP(u8 *, s + 8) + 0x14) + 0x90);
    func_002071F0(s, v);
}

/* 0x00237800, 0x108 bytes, matching. Charge decision of troop `s`: with a chance factor from 0x238930, rolls
 * against its character bytes 0 then 1 (0x1F14E0) and starts the charge (0x2377C0); otherwise asks
 * 0x238F50. Returns 1 when the troop got an order (or 0x238930 refused), else 0. */
int func_00237800(u8 *s)
{
    float k;
    u8 *ch;
    u32 t;

    if (func_00238930(s, &k) == 0)
        return 1;
    ch = func_001F14E0(s);
    t = (int)((float)(int)ch[0] * k);
    if (t > tm_roll100()) {
        func_002377C0(PS2_ADDR(s));
        return 1;
    }
    t = (int)((float)(int)ch[1] * k);
    if (t > tm_roll100()) {
        func_002377C0(PS2_ADDR(s));
        return 1;
    }
    return func_00238F50(s) != 0;
}

/* 0x00237910, 0x200 bytes, matching. Reacts to where troop `s`'s target is relative to its facing: on the
 * right? side (45-135 degrees) tries a charge (0x237800, else 0x206080); in front (within 45 degrees)
 * advances (0x204BB0, order 2, bit 0x8000); otherwise turns round (0x204CB0 with the reversed
 * facing, bit 0x10). */
void func_00237910(u8 *s)
{
    float dir[4], d[4], a;

    u8 *from = PS2_LOADP(u8 *, s + 0x14) + 0x70;

    v4_copy(dir, from);
    v4_sub(d, PS2_LOADP(u8 *, PS2_LOADP(u8 *, s + 8) + 0x14) + 0x40, PS2_LOADP(u8 *, s + 0x14) + 0x40);
    a = f_angle(d[0], d[2]) - f_angle(dir[0], dir[2]);
    if (!(a <= 3.1415927f))
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;

    if (0.7853982f <= a && a <= 2.3561945f) {
        if (func_00237800(s) == 0)
            func_00206080(s);
    } else if (-0.7853982f <= a && a <= 0.7853982f) {
        func_00204BB0(s);
        tm_set_order(s, 2);
        *(u32 *)(s + 0xBC) |= 0x8000;
    } else {
        v4_scale(dir, dir, -1.0f);
        func_00204CB0(s, dir);
        *(u32 *)(s + 0xBC) |= 0x10;
    }
}

/* 0x00237B70, 0x184 bytes, matching. Checks troop `s`'s move point +0x20: when it is more than 400 units away
 * (ground plane) or not within 45 degrees ahead of its facing, stops (order 0, clears bit 0x8000,
 * stops the actor); otherwise keeps advancing (0x204BB0). */
void func_00237B70(u8 *s)
{
    float d[4], dot, zero;
    int stop = 0;
    u8 *act = PS2_LOADP(u8 *, s + 0x14);
    u8 *at = act + 0x40;
    u8 *goal = s + 0x20;

    if (!(v_distxz2(at, goal) <= 160000.0f)) {
        stop = 1;
    } else {
        v4_sub(d, goal, at);
        v4_normal(d, d);
        zero = 0.0f;
        dot = v_dot(d, act + 0x70);
        if (dot < zero || dot * dot < 0.5f)
            stop = 1;
    }
    if (stop) {
        tm_set_order(s, 0);
        *(u32 *)(s + 0xBC) &= 0xFFFF7FFF;
        tm_stop_actor(tm_actor(s));
    } else {
        func_00204BB0(s);
    }
}

/* The game state object (0x693970): base records from +0xE3E8, battle officers from +0x100C0. */
typedef struct {
    ps2ptr group;
    u8 pad_04[0x64];
} Base;
typedef struct {
    u8 pad_0000[0xE3E8];
    Base base[71];
    struct {
        u8 b[0xC0];
    } officer[1];
} GameState;
extern GameState g_00693970;

/* Life and full life of an officer. */
typedef struct {
    short full, now;
} Life;

static inline u32 has(u32 v)
{
    return v != 0;
}

/* Whether the group with flags `f` still holds its base. */
static inline int group_stands(u8 *g)
{
    int ok = 0;

    if ((*(u32 *)(g + 0x80) & 1) != 0 && (has(*(u32 *)(g + 0x80) & 0x08C40002) ^ 1))
        ok = 1;
    return ok;
}

/* 0x00238200, 0x368 bytes, matching. Guard reaction of troop `s` (state bit 0x80) toward the officer of its
 * base (group +0x10 -> base record +0x10): near (under 400 units) and the officer below half life
 * (max 100), a roll against character byte 1 sends it to the officer (0x24D380, order 2, 0x204D00);
 * far, it drops its target (beyond 800 units) and heads for him (order 1). Returns 1 when ordered. */
int func_00238200(u8 *s)
{
    float d[4], dist;
    u8 *off, *grp;
    Life *life;
    Base *base;
    u32 k, chance;
    int half;

    if ((*(u32 *)(s + 0xB8) & 0x80) == 0)
        return 0;
    grp = PS2_LOADP(u8 *, s + 0x10);
    if ((*(u32 *)(grp + 0x80) & 0x1800) != 0)
        return 0;
    k = *(u32 *)(grp + 0x10);
    if (k >= 0x47)
        return 0;
    base = &g_00693970.base[k];
    grp = (u8 *)PS2_PTR(base->group);
    if (!group_stands(grp))
        return 0;
    if ((*(u32 *)(grp + 0x80) & 0x20000) == 0)
        return 0;
    off = g_00693970.officer[*(int *)(grp + 0x14)].b;
    if ((*(u32 *)(off + 0xB8) & 2) != 0)
        return 0;
    if ((*(u32 *)(off + 0xB8) & 0x80) == 0)
        return 0;

    v4_sub(d, PS2_LOADP(u8 *, off + 0x14) + 0x40, PS2_LOADP(u8 *, s + 0x14) + 0x40);
    d[1] = 0.0f;
    dist = v_distxz2(d, PS2_PTR(0x700000C0));
    if (dist < 160000.0f) {
        life = (Life *)(off + 0x80);
        half = life->full / 2;
        half = half < 100 ? half : 100;
        if (life->now >= half)
            return 0;
        chance = func_001F14E0(s)[1];
        if (!(tm_roll100() < chance))
            return 0;
        func_0024D380(1, *(u32 *)(off + 0x14));
        tm_set_order(s, 2);
        tm_stop_actor(tm_actor(s));
        func_00204CB0(s, d);
        func_00204D00(s, 2);
        return 1;
    }
    if (has(*(u32 *)(s + 8))) {
        if (dist < 640000.0f)
            return 0;
        if (*(u32 *)(s + 8) != 0)
            *(u32 *)(s + 0xBC) &= ~2u;
        *(u32 *)(s + 8) = 0;
    }
    tm_set_order(s, 1);
    tm_stop_actor(tm_actor(s));
    func_00204CB0(s, d);
    return 1;
}

extern u8 g_006A3A30[][0xC0];            /* the officers (0xC0 bytes each) */
#define FL_B8_238670(o) (*(u32 *)((o) + 0xB8))
#define TARGET_238670(o) PS2_LOADP(u8 *, ((o) + 8))

/* 0x00238670, 0x98 bytes, matching. How many enemy officers on horseback attack `t`. */
static int func_00238670(u8 *t)
{
    u32 side = (PS2_LOADP(u8 *, (t + 0x10)))[0x79];
    int n;
    u32 k;
    u8 *o = g_006A3A30[4];

    n = 0;

    for (k = 0; k < 0x76; k++, o += 0xC0) {
        if ((FL_B8_238670(o) & 1) != 0 && (FL_B8_238670(o) & 0x80) != 0 && (TARGET_238670(o) ? 1 : 0)
            && TARGET_238670(o) == t && (int)o[0x7C] <= 0
            && (*(u32 *)(PS2_LOADP(u8 *, (o + 0x10)) + 0x80) & 0x1800) != 0
            && side != (PS2_LOADP(u8 *, (o + 0x10)))[0x79])
            n++;
    }
    return n;
}

/* The next random value. */
#define TM_RANDOM() (TM_SEED = TM_SEED * 0x41C64E6D + 0x3039, TM_SEED >> 16 & 0xFFFF)

/* Whether a group state's flags `f` have both 0x20 and 0x800. */
static inline int state_gives_up(u32 f)
{
    int r;

    if ((f & 0x20) != 0 && (f & 0x800) != 0)
        r = 1;
    else
        r = 0;
    return r;
}

/* 0x00238710, 0x220 bytes, matching. Whether troop `s` keeps fighting its target: without a target it stops
 * (0x206080); a target in state 0x20+0x800 makes it give up by a roll on (25 - +0x7B)^2 * 3 / 10;
 * a guarding target with an engaged leader makes it back off (0x238AE0, 60) unless its group may
 * press (0x800), then by a roll from 0x238670. Returns 1 to keep going, else 0. */
int func_00238710(u8 *s)
{
    u8 *t;
    u8 *e;
    u32 c;
    u32 n;
    int k;

    t = (u8 *)PS2_PTR(*(u32 *)(s + 8));
    if ((u8)(t != 0)) {
        if (state_gives_up(*(u32 *)((u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(t + 0x14)) + 0x210)) + 0x18))) {
            k = 0x19 - s[0x7B];
            c = (u32)(k * k * 3) / 10;
            c = c > 100 ? 100 : c;
            if (TM_RANDOM() % 100 < c) {
                func_00206080(s);
                return 0;
            }
        }
        if ((*(u32 *)(t + 0xB8) & 0x80) != 0
            && (*(u32 *)((u8 *)PS2_PTR(*(u32 *)(t + 0x10)) + 0x80) & 0x200) != 0) {
            e = (u8 *)PS2_PTR(*(u32 *)(t + 8));
            if ((u8)(e != 0) && (*(u32 *)(e + 0xB8) & 0xC) != 0) {
                if ((*(u32 *)((u8 *)PS2_PTR(*(u32 *)(s + 0x10)) + 0x80) & 0x800) != 0) {
                    switch (func_00238670(t)) {
                    case 0:
                        n = 100;
                        break;
                    case 1:
                        n = 95;
                        break;
                    case 2:
                        n = 65;
                        break;
                    case 3:
                        n = 40;
                        break;
                    case 4:
                        n = 20;
                        break;
                    default:
                        n = 5;
                        break;
                    }
                    if (TM_RANDOM() % 100 >= n) {
                        func_00238AE0(s, 0x3C);
                        return 0;
                    }
                } else {
                    func_00238AE0(s, 0x3C);
                    return 0;
                }
            }
        }
    } else {
        func_00206080(s);
        return 0;
    }
    return 1;
}

/* Whether the target of troop `s` is more than 150 units away (ground plane). */
#define TARGET_FAR(s)                                                                    \
    (!(v_distxz2(PS2_LOADP(u8 *, (s) + 0x14) + 0x40,                                     \
                 PS2_LOADP(u8 *, PS2_LOADP(u8 *, (s) + 8) + 0x14) + 0x40) <= 22500.0f))

/* 0x002392D0, 0x248 bytes, matching. Starts troop `s`'s attack (order 2) unless 0x239140 takes over: by a roll
 * against 3 x the setting 0x669F88, a target farther than 150 units gets a rush (0x271A10, 0x24 or
 * 0x25 for `second`); otherwise 0x204B60 with 1 (first) or 2 (second). A first attack while
 * 0x240E20 holds the actor just stops it. */
void func_002392D0(u8 *s, int second)
{
    u32 chance;

    tm_set_order(s, 2);
    if (func_00239140(s, 0) != 0)
        return;
    chance = *(int *)PS2_PTR(0x00669F88) * 3;
    if (second != 0) {
        if (tm_roll100() < chance && TARGET_FAR(s)) {
            func_00271A10(PS2_ADDR(s), 0x25);
            return;
        }
        func_00204B60(s, 2);
    } else if (func_00240E20(*(u32 *)(s + 0x14)) != 0) {
        tm_stop_actor(tm_actor(s));
    } else if (tm_roll100() < chance && TARGET_FAR(s)) {
        func_00271A10(PS2_ADDR(s), 0x24);
    } else {
        func_00204B60(s, 1);
    }
}

/* The effects of weapon `wp` of actor `a`; 0 when its kind has none. */
static inline int weapon_fx(u8 *a, u8 *wp, int *id1, u32 *f1, int *layer2, u32 *f3, u32 *on_bit, int *two_step, u32 *burst, int *id3, u32 *f2, int *id2, int *layer1)
{
    int found;

    if (wp[0x1C] == 2) {
        *on_bit = 0x20;
        *burst = 0x40;
        if (a[0x18B] > 0) {
            *id1 = 0x3E;
            *id2 = 0x3F;
            *id3 = 0x40;
        } else {
            *id1 = 0x3B;
            *id2 = 0x3C;
            *id3 = 0x3D;
        }
        found = 1;
        *layer1 = 0;
        *layer2 = 0;
        *f1 |= 0x100;
        *f2 |= 0x10100;
        *f3 |= 0x10110;
        *two_step = 1;
    } else if (wp[0x1C] == 8) {
        *on_bit = 0x80;
        *burst = 0;
        *id1 = 0x1E;
        *id2 = 0x1F;
        *id3 = 0x18B;
        *layer1 = 3;
        *layer2 = 0;
        found = 1;
        *f2 |= 0x10000;
        *two_step = 0;
    } else if (wp[0x1C] == 0x15) {
        *on_bit = 0x100;
        *burst = 0x200;
        *id1 = 0x41;
        *id2 = 0x42;
        *id3 = 0x18B;
        found = 1;
        *layer1 = 0;
        *layer2 = 0;
        *f2 |= 0x10000;
        *two_step = 1;
    } else {
        found = 0;
    }
    return found;
}

/* 0x0023F730, 0x310 bytes, matching. Actor `a`'s weapon-kind effects for bits `bits` (0x20-0x200) in effect slots
 * `slots`: by weapon kind (+0x110 -> +0x1C: 2, 8 or 0x15) starts parts 5/6 when their bit comes on
 * (with a burst effect and sound for kinds 2 and 0x15) and stops them when it goes off. */
void func_0023F730(u8 *a, void *slots, u32 bits)
{
    u8 *wp = (u8 *)PS2_PTR(*(u32 *)(a + 0x110));
    int two_step;
    u32 on_bit;
    u32 burst;
    u32 f1;
    u32 on;
    u32 f3;
    int id2;
    int id1;
    int layer2;
    u32 f2;
    int id3;
    int layer1;

    if (func_0016C040(a) != 0) {
        f1 = 0x200;
        f2 = 0x200;
        f3 = 0x200;
    } else {
        f1 = 0;
        f2 = 0;
        f3 = 0;
    }
    if (weapon_fx(a, wp, &id1, &f1, &layer2, &f3, &on_bit, &two_step, &burst, &id3, &f2, &id2, &layer1) == 0)
        return;
    if ((bits & burst) != 0 && (*(u32 *)((u8 *)slots + 8) & burst) == 0) {
        func_002401C0(a, slots, 5);
        burst = 1;
    } else {
        burst = 0;
    }
    on = bits & on_bit;
    if ((on != 0 && (*(u32 *)((u8 *)slots + 8) & on_bit) == 0) || burst != 0) {
        TM_LAYER = layer1;
        *(u32 *)((u8 *)slots + 0x30) = func_001C87B0(id1, PS2_ADDR(a), 0x14, f1 | 0x10001);
        if (two_step != 0) {
            if (burst != 0) {
            TM_LAYER = layer2;
            func_001C8780(id2, PS2_ADDR(a), 0x14, f2);
            if ((TM_SETTINGS_FLAGS & 2) == 0) {
                if (id3 != 0x18B)
                    func_001C8780(id3, PS2_ADDR(a), 0x14, f3);
                else
                    func_0021A400(5, PS2_ADDR(a), 0x14);
            }
            }
        } else {
            TM_LAYER = layer2;
            *(u32 *)((u8 *)slots + 0x34) = func_001C87B0(id2, PS2_ADDR(a), 0x14, f2 | 1);
        }
    } else if (on == 0 && (*(u32 *)((u8 *)slots + 8) & on_bit) != 0) {
        func_002401C0(a, slots, 5);
        func_002401C0(a, slots, 6);
    }
}

/* Midpoint of actor `a`'s points 7 and 6 (0x16A170, +0x30). */
static inline void tm_mid_points(u8 *a, float *mid)
{
    float *p7 = func_0016A170(a, 7);
    float *p6 = func_0016A170(a, 6);

    p6 += 12;
    p7 += 12;
    v4_sub(mid, p6, p7);
    v4_scale(mid, mid, 0.5f);
    v4_add(mid, mid, p7);
}

/* 0x0023FA40, 0x31C bytes, matching. Actor `a`'s effects for bits `bits` (0x400-0x20000) in slots `slots`
 * (parts 7/8): a burst at the midpoint of points 6 and 7 when 0x800/0x2000 comes on, the effect pair
 * 0xAB / 0xC0+0xC1 / 0xC3+0xC4 / 0x9A when 0x20000/0x400/0x1000/0x10000 comes on, stopped when it
 * goes off. */
void func_0023FA40(u8 *a, void *slots, u32 bits)
{
    int layer2;
    int layer1;
    int id1;
    int id;
    u32 f3;
    u32 on;
    u32 burst_bit;
    int id2;
    float mid[4];
    u8 n1;
    u8 n2;
    u32 f1;
    u32 f2;
    u32 on_bit;

    if (func_0016C040(a) != 0) {
        f1 = 0x200;
        f2 = 0x200;
        f3 = 0x200;
    } else {
        f1 = 0;
        f2 = 0;
        f3 = 0;
    }
    if ((bits & 0x20000) != 0 || (*(u32 *)((u8 *)slots + 8) & 0x20000) != 0) {
        layer1 = 0;
        f1 |= 0x10000;
        id1 = 0xAB;
        id2 = 0x18B;
        on_bit = 0x20000;
        burst_bit = 0;
        n1 = 0x14;
    } else if ((bits & 0x400) != 0 || (*(u32 *)((u8 *)slots + 8) & 0x400) != 0) {
        layer1 = 3;
        id1 = 0xC0;
        layer2 = 0;
        id2 = 0xC1;
        id = 0xBF;
        on_bit = 0x400;
        burst_bit = 0x800;
        f1 |= 8;
        f2 |= 8;
        n1 = 0;
        n2 = 0;
    } else if ((bits & 0x1000) != 0 || (*(u32 *)((u8 *)slots + 8) & 0x1000) != 0) {
        layer1 = 0;
        id1 = 0xC3;
        layer2 = 0;
        id2 = 0xC4;
        id = 0xC2;
        on_bit = 0x1000;
        burst_bit = 0x2000;
        f1 |= 8;
        f2 |= 8;
        n1 = 0;
        n2 = 0;
    } else if ((bits & 0x10000) != 0 || (*(u32 *)((u8 *)slots + 8) & 0x10000) != 0) {
        layer1 = 0;
        id1 = 0x9A;
        id2 = 0x18B;
        on_bit = 0x10000;
        burst_bit = 0;
        f1 |= 0x8000;
        n1 = 0;
    } else {
        on_bit = 0;
        burst_bit = 0;
    }

    if ((bits & burst_bit) != 0 && (*(u32 *)((u8 *)slots + 8) & burst_bit) == 0) {
        func_002401C0(a, slots, 7);
        func_002401C0(a, slots, 8);
        tm_mid_points(a, mid);
        TM_LAYER = 0;
        func_001C7FC0(id, PS2_ADDR(mid), 0, f3);
    }
    on = bits & on_bit;
    if (on != 0 && (*(u32 *)((u8 *)slots + 8) & on_bit) == 0) {
        TM_LAYER = layer1;
        *(u32 *)((u8 *)slots + 0x38) = func_001C87B0(id1, PS2_ADDR(a), n1, f1 | 1);
        if (id2 != 0x18B) {
            TM_LAYER = layer2;
            *(u32 *)((u8 *)slots + 0x3C) = func_001C87B0(id2, PS2_ADDR(a), n2, f2 | 1);
        }
    } else if (on == 0 && (*(u32 *)((u8 *)slots + 8) & on_bit) != 0) {
        func_002401C0(a, slots, 7);
        func_002401C0(a, slots, 8);
    }
}

/* 0x0023FD60, 0x298 bytes, matching. Actor `a`'s effects for bits `bits` (0x4000-0x80000) in slots `slots`
 * (parts 9/10): a burst (0xC5 / 0xD0) at the midpoint of points 6 and 7 when 0x8000/0x80000 comes on,
 * the effect pair 0xC6+0xC7 / 0xC9 when 0x4000/0x40000 comes on, stopped when it goes off. */
void func_0023FD60(u8 *a, void *slots, u32 bits)
{
    float mid[4];
    int layer2;
    int layer1;
    int id2;
    int id1;
    int id;
    u32 f1;
    u32 f3;
    u8 n2;
    u32 on;
    u32 f2;
    u8 n1;
    u32 burst_bit;
    u32 on_bit;

    if (func_0016C040(a) != 0) {
        f1 = 0x200;
        f2 = 0x200;
        f3 = 0x200;
    } else {
        f1 = 0;
        f2 = 0;
        f3 = 0;
    }
    if ((bits & 0x4000) != 0 || (*(u32 *)((u8 *)slots + 8) & 0x4000) != 0) {
        id1 = 0xC6;
        layer1 = 0;
        id2 = 0xC7;
        layer2 = 0;
        id = 0xC5;
        on_bit = 0x4000;
        burst_bit = 0x8000;
        f1 |= 8;
        f2 |= 8;
        n1 = 0;
        n2 = 0;
    } else if ((bits & 0x40000) != 0 || (*(u32 *)((u8 *)slots + 8) & 0x40000) != 0) {
        id1 = 0xC9;
        layer1 = 0;
        id2 = 0x18B;
        id = 0xD0;
        on_bit = 0x40000;
        burst_bit = 0x80000;
        f1 |= 0x10;
        n1 = 0;
    } else {
        on_bit = 0;
        burst_bit = 0;
    }

    if ((bits & burst_bit) != 0 && (*(u32 *)((u8 *)slots + 8) & burst_bit) == 0) {
        func_002401C0(a, slots, 9);
        func_002401C0(a, slots, 10);
        tm_mid_points(a, mid);
        TM_LAYER = 0;
        func_001C7FC0(id, PS2_ADDR(mid), 0, f3);
    }
    on = bits & on_bit;
    if (on != 0 && (*(u32 *)((u8 *)slots + 8) & on_bit) == 0) {
        TM_LAYER = layer1;
        *(u32 *)((u8 *)slots + 0x40) = func_001C87B0(id1, PS2_ADDR(a), n1, f1 | 1);
        if (id2 != 0x18B) {
            TM_LAYER = layer2;
            *(u32 *)((u8 *)slots + 0x44) = func_001C87B0(id2, PS2_ADDR(a), n2, f2 | 1);
        }
    } else if (on == 0 && (*(u32 *)((u8 *)slots + 8) & on_bit) != 0) {
        func_002401C0(a, slots, 9);
        func_002401C0(a, slots, 10);
    }
}
