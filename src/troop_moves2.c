/*
 * troop_moves.c - troop route steps, facing/charge decisions, an army comment message and actor effect toggles.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TROOP_MOVES2_C
#include "sw2e_mem.h"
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
static u8 *tm_actor(u8 *s)
{
    return (u8 *)PS2_PTR(*(u32 *)(s + 0x14));
}

static u8 *tm_target(u8 *s)
{
    return (u8 *)PS2_PTR(*(u32 *)(s + 8));
}

/* Clears the order bits (6-18) of the troop state +0xBC and sets the order kind +0x7D. */
static void tm_set_order(u8 *s, int kind)
{
    *(u32 *)(s + 0xBC) &= 0xFFF8003F;
    s[0x7D] = (u8)kind;
}

/* Stops an actor's movement: speed? +0x13C = 0, move vector +0x1D0 = scratchpad zero vector. */
static void tm_stop_actor(u8 *act)
{
    const u32 *z = (const u32 *)PS2_PTR(0x700000C0);

    *(u32 *)(act + 0x13C) = 0;
    ((u32 *)(act + 0x1D0))[0] = z[0];
    ((u32 *)(act + 0x1D0))[1] = z[1];
    ((u32 *)(act + 0x1D0))[2] = z[2];
    ((u32 *)(act + 0x1D0))[3] = z[3];
}

static float tm_abs(float x)
{
    return x < 0.0f ? -x : x;
}

/* Squared distance on the ground plane (x, z). */
static float tm_dist2_xz(const float *a, const float *b)
{
    float dx = a[0] - b[0];
    float dz = a[2] - b[2];

    return dx * dx + dz * dz;
}

/* Field cell (5000 units) of a ground position. */
static void tm_cell(u8 *c, float x, float y)
{
    c[0] = (u8)((int)x / 5000);
    c[1] = (u8)((int)y / 5000);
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

/* 0x0022CE30, 0x4AC bytes. Advances route `r` one step and writes the point to head for in `out`.
 * Without a current node (+0x0C) it heads for the end point +0x00 when the field allows the move;
 * otherwise it moves along the node by the factor +0x24, re-plans from there and keeps or replaces
 * the route. Returns 1, or 0 when the route ends or fails (+0x28 = 0). */
int func_0022CE30(u8 *r, unsigned long long *out)
{
    union {
        unsigned long long q;
        float f[2];
    } pos, np;
    unsigned long long rt64[5];         /* re-planned route (0x22CD40), 0x20 bytes copied */
    u8 *rt = (u8 *)rt64;
    float a[4], b[4], l[4];
    u8 step[8];
    u8 c0[2], c1[2];
    u32 node;
    u32 nn;
    int ok;
    int again;
    int same;
    int i;
    float t;

    if (*(float *)(r + 0x28) == 0.0f)
        return 0;
    node = *(u32 *)(r + 0xC);
    if (node == 0) {
        tm_cell(c0, *(float *)(r + 0x28), *(float *)(r + 0x2C));
        tm_cell(c1, *(float *)(r + 0), *(float *)(r + 4));
        if (func_0018C420(c0, c1) == 1
            && func_0018F7D0(c0, func_0018C320(c0, c1), r[10]) == 0) {
            *(u32 *)(r + 0x28) = 0;
            ok = 0;
        } else {
            *(unsigned long long *)(r + 0x28) = *(unsigned long long *)r;
            ok = 1;
        }
    } else {
        pos.q = *(unsigned long long *)PS2_PTR(node);
        again = 1;
        if (*(float *)(r + 0x24) <= 1.0f) {
            /* Point a fraction +0x24 of the way from the current point to the node. */
            func_001911A0(a, (float *)(r + 0x28));
            func_001911A0(b, pos.f);
            t = *(float *)(r + 0x24);
            for (i = 0; i < 4; i++)
                l[i] = a[i] + (b[i] - a[i]) * t;
            func_00191200(pos.f, l);
            rt[10] = 0;
            if (func_0022CD40(PS2_ADDR(rt), PS2_ADDR(pos.f), PS2_ADDR(r)) == 0) {
                *(u32 *)(r + 0x28) = 0;
                return 0;
            }
            if (*(u32 *)(rt + 0x14) == node) {
                if (tm_abs(*(float *)(r + 0x24) - 1.0f) < 0.0001f) {
                    *(float *)(r + 0x24) = 1.0f;
                } else {
                    again = 0;
                    *(float *)(r + 0x24) = *(float *)(r + 0x24) / (1.0f - *(float *)(r + 0x24));
                }
            } else {
                *(float *)(r + 0x24) = *(float *)(r + 0x20);
                same = 0;
                nn = *(u32 *)(rt + 0x14);
                if (nn != 0) {
                    np.q = *(unsigned long long *)PS2_PTR(nn);
                    if (tm_abs(tm_abs(np.f[0] - pos.f[0]) + tm_abs(np.f[1] - pos.f[1])) < 0.0001f) {
                        same = 1;
                        *(float *)(r + 0x24) = *(float *)(r + 0x24) + 1.0f;
                    }
                }
                if (!same)
                    func_00118AC0((u32 *)r, rt, 0x20);
            }
        } else if (*(float *)(r + 0x20) != 0.0f) {
            *(float *)(r + 0x24) = *(float *)(r + 0x24) - 1.0f;
        }
        if (again && func_0022CD70(r, step) == 0) {
            *(u32 *)(r + 0x28) = 0;
            return 0;
        }
        tm_cell(c0, *(float *)(r + 0x28), *(float *)(r + 0x2C));
        tm_cell(c1, pos.f[0], pos.f[1]);
        if (func_0018C420(c0, c1) == 1
            && func_0018F7D0(c0, func_0018C320(c0, c1), r[10]) == 0) {
            *(u32 *)(r + 0x28) = 0;
            ok = 0;
        } else {
            *(unsigned long long *)(r + 0x28) = pos.q;
            ok = 1;
        }
    }
    if (!ok)
        return 0;
    *out = *(unsigned long long *)(r + 0x28);
    return 1;
}

/* 0x00237740, 0x80 bytes. Moves troop `s` to a point 90 units to the side of its target's actor
 * (+0x90), along the cross product of its own facing (+0x70) and the scratchpad up? vector. */
void func_00237740(u8 *s)
{
    const float *dir = (const float *)(tm_actor(s) + 0x70);
    const float *up = (const float *)PS2_PTR(0x70000010);
    const float *tp = (const float *)(tm_actor(tm_target(s)) + 0x90);
    float v[4];
    int i;

    v[0] = dir[1] * up[2] - up[1] * dir[2];
    v[1] = dir[2] * up[0] - up[2] * dir[0];
    v[2] = dir[0] * up[1] - up[0] * dir[1];
    v[3] = 0.0f;
    for (i = 0; i < 4; i++)
        v[i] = v[i] * 90.0f + tp[i];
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

/* 0x00237910, 0x200 bytes. Reacts to where troop `s`'s target is relative to its facing: on the
 * right? side (45-135 degrees) tries a charge (0x237800, else 0x206080); in front (within 45 degrees)
 * advances (0x204BB0, order 2, bit 0x8000); otherwise turns round (0x204CB0 with the reversed
 * facing, bit 0x10). */
void func_00237910(u8 *s)
{
    float dir[4];
    const float *me = (const float *)(tm_actor(s) + 0x40);
    const float *tp = (const float *)(tm_actor(tm_target(s)) + 0x40);
    float d[4];
    float a;
    int i;

    for (i = 0; i < 4; i++) {
        dir[i] = ((const float *)(tm_actor(s) + 0x70))[i];
        d[i] = tp[i] - me[i];
    }
    a = vu0_angle(d[0], d[2]) - vu0_angle(dir[0], dir[2]);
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
        for (i = 0; i < 4; i++)
            dir[i] *= -1.0f;
        func_00204CB0(s, dir);
        *(u32 *)(s + 0xBC) |= 0x10;
    }
}

/* 0x00237B70, 0x184 bytes. Checks troop `s`'s move point +0x20: when it is more than 400 units away
 * (ground plane) or not within 45 degrees ahead of its facing, stops (order 0, clears bit 0x8000,
 * stops the actor); otherwise keeps advancing (0x204BB0). */
void func_00237B70(u8 *s)
{
    u8 *act = tm_actor(s);
    const float *p = (const float *)(act + 0x40);
    const float *g = (const float *)(s + 0x20);
    const float *dir = (const float *)(act + 0x70);
    float d[4];
    float inv;
    float dot;
    int stop = 0;
    int i;

    if (tm_dist2_xz(g, p) > 160000.0f) {
        stop = 1;
    } else {
        for (i = 0; i < 4; i++)
            d[i] = g[i] - p[i];
        inv = 1.0f / sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        d[0] *= inv;
        d[1] *= inv;
        d[2] *= inv;
        dot = d[0] * dir[0] + d[1] * dir[1] + d[2] * dir[2];
        if (dot < 0.0f || dot * dot < 0.5f)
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

/* 0x00238200, 0x368 bytes. Guard reaction of troop `s` (state bit 0x80) toward the officer of its
 * base (group +0x10 -> base record +0x10): near (under 400 units) and the officer below half life
 * (max 100), a roll against character byte 1 sends it to the officer (0x24D380, order 2, 0x204D00);
 * far, it drops its target (beyond 800 units) and heads for him (order 1). Returns 1 when ordered. */
int func_00238200(u8 *s)
{
    u8 *grp;
    u8 *base;
    u8 *off;
    const float *op;
    const float *me;
    float d[4];
    float dd;
    u32 f;
    u32 idx;
    int half;
    int i;

    if ((*(u32 *)(s + 0xB8) & 0x80) == 0)
        return 0;
    grp = (u8 *)PS2_PTR(*(u32 *)(s + 0x10));
    if ((*(u32 *)(grp + 0x80) & 0x1800) != 0)
        return 0;
    idx = *(u32 *)(grp + 0x10);
    if (idx >= 0x47)
        return 0;
    base = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x006A1D58 + idx * 0x68));
    f = *(u32 *)(base + 0x80);
    if (!((f & 1) != 0 && (f & 0x08C40002) == 0))
        return 0;
    if ((f & 0x20000) == 0)
        return 0;
    off = (u8 *)PS2_PTR(0x006A3A30 + *(u32 *)(base + 0x14) * 0xC0);
    f = *(u32 *)(off + 0xB8);
    if ((f & 2) != 0)
        return 0;
    if ((f & 0x80) == 0)
        return 0;

    op = (const float *)((u8 *)PS2_PTR(*(u32 *)(off + 0x14)) + 0x40);
    me = (const float *)(tm_actor(s) + 0x40);
    for (i = 0; i < 4; i++)
        d[i] = op[i] - me[i];
    d[1] = 0.0f;
    dd = d[0] * d[0] + d[2] * d[2];

    if (dd < 160000.0f) {
        half = *(short *)(off + 0x80) / 2;
        if (half >= 100)
            half = 100;
        if (!(*(short *)(off + 0x82) < half))
            return 0;
        if (tm_roll100() >= func_001F14E0(s)[1])
            return 0;
        func_0024D380(1, *(u32 *)(off + 0x14));
        tm_set_order(s, 2);
        tm_stop_actor(tm_actor(s));
        func_00204CB0(s, d);
        func_00204D00(s, 2);
        return 1;
    }
    if (*(u32 *)(s + 8) != 0) {
        if (dd < 640000.0f)
            return 0;
        *(u32 *)(s + 0xBC) &= ~2u;
        *(u32 *)(s + 8) = 0;
    }
    tm_set_order(s, 1);
    tm_stop_actor(tm_actor(s));
    func_00204CB0(s, d);
    return 1;
}

/* 0x00238710, 0x220 bytes. Whether troop `s` keeps fighting its target: without a target it stops
 * (0x206080); a target in state 0x20+0x800 makes it give up by a roll on (25 - +0x7B)^2 * 3 / 10;
 * a guarding target with an engaged leader makes it back off (0x238AE0, 60) unless its group may
 * press (0x800), then by a roll from 0x238670. Returns 1 to keep going, else 0. */
int func_00238710(u8 *s)
{
    u8 *t;
    u8 *ta;
    u32 f;
    u32 c;
    int k;

    if (*(u32 *)(s + 8) == 0) {
        func_00206080(s);
        return 0;
    }
    t = tm_target(s);
    ta = tm_actor(t);
    f = *(u32 *)((u8 *)PS2_PTR(*(u32 *)(ta + 0x210)) + 0x18);
    if ((f & 0x20) != 0 && (f & 0x800) != 0) {
        k = 0x19 - s[0x7B];
        c = (u32)(k * k * 3) / 10;
        if (c > 100)
            c = 100;
        if (tm_roll100() < c) {
            func_00206080(s);
            return 0;
        }
    }
    if ((*(u32 *)(t + 0xB8) & 0x80) != 0
        && (*(u32 *)((u8 *)PS2_PTR(*(u32 *)(t + 0x10)) + 0x80) & 0x200) != 0
        && *(u32 *)(t + 8) != 0
        && (*(u32 *)((u8 *)PS2_PTR(*(u32 *)(t + 8)) + 0xB8) & 0xC) != 0) {
        if ((*(u32 *)((u8 *)PS2_PTR(*(u32 *)(s + 0x10)) + 0x80) & 0x800) == 0) {
            func_00238AE0(s, 0x3C);
            return 0;
        }
        switch (func_00238670(t)) {
        case 4:
            c = 20;
            break;
        case 3:
            c = 40;
            break;
        case 2:
            c = 65;
            break;
        case 1:
            c = 95;
            break;
        case 0:
            c = 100;
            break;
        default:
            c = 5;
            break;
        }
        if (tm_roll100() >= c) {
            func_00238AE0(s, 0x3C);
            return 0;
        }
    }
    return 1;
}

/* 0x002392D0, 0x248 bytes. Starts troop `s`'s attack (order 2) unless 0x239140 takes over: by a roll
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
        if (tm_roll100() < chance
            && tm_dist2_xz((const float *)(tm_actor(tm_target(s)) + 0x40),
                           (const float *)(tm_actor(s) + 0x40)) > 22500.0f) {
            func_00271A10(PS2_ADDR(s), 0x25);
            return;
        }
        func_00204B60(s, 2);
    } else {
        if (func_00240E20(*(u32 *)(s + 0x14)) != 0) {
            tm_stop_actor(tm_actor(s));
            return;
        }
        if (tm_roll100() < chance
            && tm_dist2_xz((const float *)(tm_actor(tm_target(s)) + 0x40),
                           (const float *)(tm_actor(s) + 0x40)) > 22500.0f) {
            func_00271A10(PS2_ADDR(s), 0x24);
            return;
        }
        func_00204B60(s, 1);
    }
}

/* 0x0023E1D0, 0x450 bytes. System message kind 2: an allied officer comment. Picks, among the 0x47
 * battle bases, an active allied unit of the speaker's side (a[0] -> 0x35DCD0) holding a base other
 * than the last one commented (0x5BA7BC), by rolls; chooses the comment kind (0x23C300, else 5/6/7),
 * formats its text from the base's text table (0x5BA6C4) into window `w`, points the camera? at the
 * unit (0x183670) and fills the window fields +0x114..+0x130, then shows it (0x22EF90). */
void func_0023E1D0(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *me;
    u8 *my_base;
    u8 *rec;
    u8 *u = 0;
    u8 *b = 0;
    u32 side;
    u32 f;
    u32 n;
    u32 tab;
    u32 bases;
    int kind;
    int picked = 0;
    int i;

    if ((TM_SETTINGS_FLAGS & 0x4000000) != 0)
        return;
    me = func_0035DCD0(a[0]);
    my_base = (u8 *)PS2_PTR(*(u32 *)(me + 8));
    side = me[0x79];
    for (i = 0; i < 0x47; i++) {
        u8 *cu;
        u8 *cb;

        rec = (u8 *)PS2_PTR(0x006A1D58 + i * 0x68);
        if ((*(u32 *)(rec + 100) & 1) == 0)
            continue;
        cu = (u8 *)PS2_PTR(*(u32 *)rec);
        f = *(u32 *)(cu + 0x80);
        if ((f & 0x30) != 0 || (f & 0x180) != 0)
            continue;
        if (!((f & 1) != 0 && (f & 0x08C40002) == 0))
            continue;
        if (side != cu[0x79])
            continue;
        if ((f & 0x400) == 0)
            continue;
        cb = (u8 *)PS2_PTR(*(u32 *)(cu + 8));
        if (*(u32 *)PS2_PTR(0x005BA7BC) == cb[6])
            continue;
        kind = 0xF;
        b = cb;
        u = cu;
        if (func_0023C300(&kind, cb, my_base) != 0 && tm_roll100() < 40) {
            picked = 1;
            break;
        }
        if ((*(u32 *)(cu + 0x80) & 0x200) != 0 && tm_roll100() < 40)
            break;
        bases = *(u32 *)PS2_PTR(0x005BA6A0);
        if ((u32)((int)(*(u32 *)(cu + 8) - bases) / 0x2C) < 40 && tm_roll100() < 40)
            break;
        if (tm_roll100() < 20)
            break;
    }
    if (u == 0)
        return;
    if (!picked) {
        kind = 0xF;
        if (func_0023C300(&kind, b, my_base) == 0) {
            if (b[4] < my_base[4]) {
                kind = 5;
            } else {
                TM_SEED = TM_SEED * 0x41C64E6D + 0x3039;
                kind = (TM_SEED >> 16 & 1) != 0 ? 6 : 7;
            }
        }
    }
    n = b[5];
    if (n >= 0x22)
        n -= 9;
    if (n >= 0x2A)
        return;
    if (*(u8 *)PS2_PTR(0x005BD740) != 0)
        return;
    tab = *(u32 *)PS2_PTR(0x005BA6C4 + n * 4);
    func_0022F120(w, (u8 *)text, (u8 *)PS2_PTR(tab + *(u32 *)PS2_PTR(tab + kind * 4 + 4)), 0, 0);
    if ((*(u32 *)(u + 0x84) & 0x8000) == 0)
        func_00183670(PS2_ADDR(u + ((*(u32 *)(u + 0x80) & 0x20000) != 0 ? 0x30 : 0x28)));
    *(u32 *)(w + 0x14C) = 1;
    *(int *)(w + 0x114) = (int)(PS2_ADDR(b) - *(u32 *)PS2_PTR(0x005BA6A0)) / 0x2C;
    *(u32 *)(w + 0x11C) = b[6];
    *(u32 *)(w + 0x120) = 1;
    *(u32 *)(w + 0x118) = 0;
    *(u32 *)(w + 0x124) = 0;
    *(u32 *)(w + 0x130) = u[0x79];
    *(u32 *)PS2_PTR(0x005BA7BC) = b[6];
    func_0022EF90(box, *(int *)(w + 0x110), 1);
}

/* 0x0023F730, 0x310 bytes. Actor `a`'s weapon-kind effects for bits `bits` (0x20-0x200) in effect slots
 * `slots`: by weapon kind (+0x110 -> +0x1C: 2, 8 or 0x15) starts parts 5/6 when their bit comes on
 * (with a burst effect and sound for kinds 2 and 0x15) and stops them when it goes off. */
void func_0023F730(u8 *a, void *slots, u32 bits)
{
    u8 *s = (u8 *)slots;
    u8 *wp = (u8 *)PS2_PTR(*(u32 *)(a + 0x110));
    u32 base_f;
    u32 f1, f2, f3;
    u32 on_bit = 0, burst_bit = 0;
    int id1 = 0, id2 = 0, id3 = 0;
    int layer1 = 0, layer2 = 0;
    int two_step = 0;
    int burst;
    u32 on;

    base_f = func_0016C040(a) != 0 ? 0x200 : 0;
    f1 = base_f;
    f2 = base_f;
    f3 = base_f;
    switch (wp[0x1C]) {
    case 2:
        on_bit = 0x20;
        burst_bit = 0x40;
        if (a[0x18B] != 0) {
            id1 = 0x3E;
            id2 = 0x3F;
            id3 = 0x40;
        } else {
            id1 = 0x3B;
            id2 = 0x3C;
            id3 = 0x3D;
        }
        layer2 = 0;
        layer1 = 0;
        f1 |= 0x100;
        two_step = 1;
        f2 |= 0x10100;
        f3 |= 0x10110;
        break;
    case 8:
        on_bit = 0x80;
        id1 = 0x1E;
        burst_bit = 0;
        layer1 = 3;
        id2 = 0x1F;
        id3 = 0x18B;
        layer2 = 0;
        two_step = 0;
        f2 |= 0x10000;
        break;
    case 0x15:
        id1 = 0x41;
        on_bit = 0x100;
        burst_bit = 0x200;
        id2 = 0x42;
        id3 = 0x18B;
        layer1 = 0;
        layer2 = 0;
        two_step = 1;
        f2 |= 0x10000;
        break;
    default:
        return;
    }

    if ((bits & burst_bit) != 0 && (*(u32 *)(s + 8) & burst_bit) == 0) {
        func_002401C0(a, slots, 5);
        burst = 1;
    } else {
        burst = 0;
    }
    on = bits & on_bit;
    if ((on != 0 && (*(u32 *)(s + 8) & on_bit) == 0) || burst) {
        TM_LAYER = layer1;
        *(u32 *)(s + 0x30) = func_001C87B0(id1, PS2_ADDR(a), 0x14, f1 | 0x10001);
        if (!two_step) {
            TM_LAYER = layer2;
            *(u32 *)(s + 0x34) = func_001C87B0(id2, PS2_ADDR(a), 0x14, f2 | 1);
        } else if (burst) {
            TM_LAYER = layer2;
            func_001C8780(id2, PS2_ADDR(a), 0x14, f2);
            if ((TM_SETTINGS_FLAGS & 2) == 0) {
                if (id3 == 0x18B)
                    func_0021A400(5, PS2_ADDR(a), 0x14);
                else
                    func_001C8780(id3, PS2_ADDR(a), 0x14, f3);
            }
        }
    } else if (on == 0 && (*(u32 *)(s + 8) & on_bit) != 0) {
        func_002401C0(a, slots, 5);
        func_002401C0(a, slots, 6);
    }
}

/* Midpoint of actor `a`'s points 7 and 6 (0x16A170, +0x30). */
static void tm_mid_points(u8 *a, float *mid)
{
    float *p7 = func_0016A170(a, 7);
    float *p6 = func_0016A170(a, 6);
    int i;

    for (i = 0; i < 4; i++)
        mid[i] = (p6[12 + i] - p7[12 + i]) * 0.5f + p7[12 + i];
}

/* 0x0023FA40, 0x31C bytes. Actor `a`'s effects for bits `bits` (0x400-0x20000) in slots `slots`
 * (parts 7/8): a burst at the midpoint of points 6 and 7 when 0x800/0x2000 comes on, the effect pair
 * 0xAB / 0xC0+0xC1 / 0xC3+0xC4 / 0x9A when 0x20000/0x400/0x1000/0x10000 comes on, stopped when it
 * goes off. */
void func_0023FA40(u8 *a, void *slots, u32 bits)
{
    u8 *s = (u8 *)slots;
    u32 base_f;
    u32 f1, f2, f3;
    u32 shown;
    u32 on_bit, burst_bit;
    int idb = 0, id1 = 0, id2 = 0x18B;
    int layer1 = 0, layer2 = 0;
    int cnt1 = 0, cnt2 = 0;
    float mid[4];
    u32 on;

    base_f = func_0016C040(a) != 0 ? 0x200 : 0;
    f1 = base_f;
    f2 = base_f;
    f3 = base_f;
    shown = *(u32 *)(s + 8);
    if ((bits & 0x20000) != 0 || (shown & 0x20000) != 0) {
        layer1 = 0;
        f1 |= 0x10000;
        id1 = 0xAB;
        cnt1 = 0x14;
        id2 = 0x18B;
        on_bit = 0x20000;
        burst_bit = 0;
    } else if ((bits & 0x400) != 0 || (shown & 0x400) != 0) {
        idb = 0xBF;
        layer1 = 3;
        id1 = 0xC0;
        layer2 = 0;
        id2 = 0xC1;
        on_bit = 0x400;
        burst_bit = 0x800;
        f1 |= 8;
        f2 |= 8;
        cnt1 = 0;
        cnt2 = 0;
    } else if ((bits & 0x1000) != 0 || (shown & 0x1000) != 0) {
        idb = 0xC2;
        layer1 = 0;
        id1 = 0xC3;
        layer2 = 0;
        id2 = 0xC4;
        on_bit = 0x1000;
        burst_bit = 0x2000;
        f1 |= 8;
        f2 |= 8;
        cnt1 = 0;
        cnt2 = 0;
    } else if ((bits & 0x10000) != 0 || (shown & 0x10000) != 0) {
        layer1 = 0;
        id1 = 0x9A;
        id2 = 0x18B;
        on_bit = 0x10000;
        burst_bit = 0;
        f1 |= 0x8000;
        cnt1 = 0;
    } else {
        on_bit = 0;
        burst_bit = 0;
    }

    if ((bits & burst_bit) != 0 && (*(u32 *)(s + 8) & burst_bit) == 0) {
        func_002401C0(a, slots, 7);
        func_002401C0(a, slots, 8);
        tm_mid_points(a, mid);
        TM_LAYER = 0;
        func_001C7FC0(idb, PS2_ADDR(mid), 0, f3);
    }
    on = bits & on_bit;
    if (on != 0 && (*(u32 *)(s + 8) & on_bit) == 0) {
        TM_LAYER = layer1;
        *(u32 *)(s + 0x38) = func_001C87B0(id1, PS2_ADDR(a), cnt1, f1 | 1);
        if (id2 != 0x18B) {
            TM_LAYER = layer2;
            *(u32 *)(s + 0x3C) = func_001C87B0(id2, PS2_ADDR(a), cnt2, f2 | 1);
        }
    } else if (on == 0 && (*(u32 *)(s + 8) & on_bit) != 0) {
        func_002401C0(a, slots, 7);
        func_002401C0(a, slots, 8);
    }
}

/* 0x0023FD60, 0x298 bytes. Actor `a`'s effects for bits `bits` (0x4000-0x80000) in slots `slots`
 * (parts 9/10): a burst (0xC5 / 0xD0) at the midpoint of points 6 and 7 when 0x8000/0x80000 comes on,
 * the effect pair 0xC6+0xC7 / 0xC9 when 0x4000/0x40000 comes on, stopped when it goes off. */
void func_0023FD60(u8 *a, void *slots, u32 bits)
{
    u8 *s = (u8 *)slots;
    u32 base_f;
    u32 f1, f2, f3;
    u32 on_bit, burst_bit;
    int idb = 0, id1 = 0, id2 = 0x18B;
    int layer1 = 0, layer2 = 0;
    int cnt1 = 0, cnt2 = 0;
    float mid[4];
    u32 on;

    base_f = func_0016C040(a) != 0 ? 0x200 : 0;
    f1 = base_f;
    f2 = base_f;
    f3 = base_f;
    if ((bits & 0x4000) != 0 || (*(u32 *)(s + 8) & 0x4000) != 0) {
        id1 = 0xC6;
        layer1 = 0;
        id2 = 0xC7;
        layer2 = 0;
        idb = 0xC5;
        on_bit = 0x4000;
        burst_bit = 0x8000;
        f1 |= 8;
        f2 |= 8;
        cnt1 = 0;
        cnt2 = 0;
    } else if ((bits & 0x40000) != 0 || (*(u32 *)(s + 8) & 0x40000) != 0) {
        id1 = 0xC9;
        layer1 = 0;
        id2 = 0x18B;
        idb = 0xD0;
        on_bit = 0x40000;
        burst_bit = 0x80000;
        f1 |= 0x10;
        cnt1 = 0;
    } else {
        on_bit = 0;
        burst_bit = 0;
    }

    if ((bits & burst_bit) != 0 && (*(u32 *)(s + 8) & burst_bit) == 0) {
        func_002401C0(a, slots, 9);
        func_002401C0(a, slots, 10);
        tm_mid_points(a, mid);
        TM_LAYER = 0;
        func_001C7FC0(idb, PS2_ADDR(mid), 0, f3);
    }
    on = bits & on_bit;
    if (on != 0 && (*(u32 *)(s + 8) & on_bit) == 0) {
        TM_LAYER = layer1;
        *(u32 *)(s + 0x40) = func_001C87B0(id1, PS2_ADDR(a), cnt1 & 0xFF, f1 | 1);
        if (id2 != 0x18B) {
            TM_LAYER = layer2;
            *(u32 *)(s + 0x44) = func_001C87B0(id2, PS2_ADDR(a), cnt2, f2 | 1);
        }
    } else if (on == 0 && (*(u32 *)(s + 8) & on_bit) != 0) {
        func_002401C0(a, slots, 9);
        func_002401C0(a, slots, 10);
    }
}
