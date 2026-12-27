/*
 * troop_ai3.c - battle officer AI steps between 0x002B00D0 and 0x002B3CEC (officers are the
 * 0xC0-byte records at 0x006A3A30: +0x04 the next one of the group, +0x08 the target, +0x10 the
 * troop, +0x14 the unit, +0x78 a timer, +0x7B the kind, +0x7C the behaviour, +0x7D the state,
 * +0x80/+0x82 life and its maximum?, +0xB8/+0xBC flags): attack choices by the chance table of
 * the officer's kind (0x001F14E0), guard breaks, and groups facing their target. Original file
 * name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TROOP_AI3_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_006A3A30[][0xC0];
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
#define g_70000D60 (*(u32 *)PS2_PTR(0x70000D60))   /* (scratchpad) */
extern u32 g_700000C0[4];                /* (scratchpad) a zero vector */
extern u32 g_00669F60[];                 /* settings flags */
extern u8 g_00669D81[];                  /* the difficulty */
extern int g_00441660[][4];

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)
#define FL_B8(o) (*(u32 *)((o) + 0xB8))
#define FL_BC(o) (*(u32 *)((o) + 0xBC))
#define TARGET(o) PS2_LOADP(u8 *, ((o) + 8))
#define TARGET_SET(o, v) PS2_STOREP(u8 *, ((o) + 8), v)
#define UNIT(o) PS2_LOADP(u8 *, ((o) + 0x14))
#define UNIT_SET(o, v) PS2_STOREP(u8 *, ((o) + 0x14), v)
#define NEXT(o) PS2_LOADP(u8 *, ((o) + 4))
#define NEXT_SET(o, v) PS2_STOREP(u8 *, ((o) + 4), v)
#define S16(o, k) (*(short *)((o) + (k)))
#define SET_STATE(o, s) do { FL_BC(o) &= 0xFFF8003F; (o)[0x7D] = (s); } while (0)
/* The officer leading `o`'s troop (itself when it is a leader). */
#define LEADER(o) ((FL_B8(o) & 0x180) == 0 ? g_006A3A30[*(int *)(PS2_LOADP(u8 *, ((o) + 0x10)) + 0x14)] : (o))
/* The same as the group steps write it (officer records from the game state object). */
extern u8 g_00693970[];
#define LEADER2(o) ((FL_B8(o) & 0x180) != 0 ? (o) : \
    g_00693970 + *(int *)(PS2_LOADP(u8 *, ((o) + 0x10)) + 0x14) * 0xC0 + 0x100C0)

/* A 16-byte vector copied as one quadword. */
#ifdef SW2E_PC
typedef struct { u32 w[4]; } Q16T;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16T;
#endif

/* Stops the unit's move. */
#define STOP_MOVE(u) do {                                               \
    *(int *)((u) + 0x13C) = 0;                                          \
    v4_copy((u) + 0x1D0, PS2_PTR(0x700000C0));                          \
} while (0)

/* A timer of `n` frames at 50 per 60. */
#define TIMER_SET(o, n) do {                                            \
    if ((n) == 0) {                                                     \
        S16(o, 0x78) = 0;                                               \
    } else {                                                            \
        u16 t_ = (int)((n) * 0x32) / 0x3C;                              \
        S16(o, 0x78) = t_ <= 0 ? 1 : t_;                                \
    }                                                                   \
} while (0)

void func_002AFF50(u8 *o, int k);
void func_002AFDD0(u8 *o);
void func_002AFC20(u8 *o);
void func_00206080(u8 *o);
void func_00207930(u8 *o);
int func_002B13F0(u8 *o, u8 *l);
void func_002B3BF0(u8 *o);
float func_002B19A0(u8 *o);
void func_002B1D00(u8 *o, u8 *l);

int func_002B00D0(u8 *o);
int func_002B0210(u8 *o, int a, int b);
void func_002B1040(u8 *o, int a);

#define CHANCE(v) (RANDOM() % 100 < (u32)(v))

/* 0x002B00D0, 0xAC bytes, matching. A counter attack (action 0x19) when the unit can and the dice say so. */
int func_002B00D0(u8 *o)
{
    if ((*(u32 *)(PS2_LOADP(u8 *, (UNIT(o) + 0x210)) + 0x18) & 8) && (*(int *)(TARGET(o) + 0xC) ? 1 : 0) == 0) {
        u8 *c = func_001F14E0(o);
        u32 v = c[7];

        v >>= 1;

        if (RANDOM() % 100 < v) {
            func_00271A10(PS2_ADDR(o), 0x19);
            return 1;
        }
    }
    return 0;
}

/* 0x002B0180, 0x8C bytes, matching. Attacks (combo or charge). */
void func_002B0180(u8 *o, int b)
{
    SET_STATE(o, 2);
    if (func_00239140(o, 1) == 0 && func_002B00D0(o) == 0) {
        if (b != 0)
            func_002AFDD0(o);
        else
            func_002AFF50(o, 8);
    }
}

/* 0x002B0210, 0x104 bytes, matching. The guard chance: higher when `a` is small next to `b`. */
int func_002B0210(u8 *o, int a, int b)
{
    u8 *c = func_001F14E0(o);
    float m = ((50.0f - ((float)a * 100.0f) / (float)b) * 0.01f + 1.0f);
    int v = (int)(m * ((float)c[9] * 0.5f));

    return RANDOM() % 100 < (u32)v;
}

/* 0x002B0320, 0x13C bytes, matching. Maybe uses an item (kinds 1-4 by the difficulty's table). */
void func_002B0320(u8 *o)
{
    u32 k;
    int *t, d;
    u8 *g;

    if (g_00669F60[0] & 8)
        return;
    g = TARGET(o);
    if ((g ? 1 : 0) == 0)
        return;
    if ((FL_B8(g) & 0xC) == 0)
        return;
    if (S16(o, 0x82) * 2 > S16(o, 0x80))
        return;
    if (func_002B0210(o, S16(o, 0x82), S16(o, 0x80)) == 0)
        return;
    d = RANDOM() % 100 + 1;
    t = g_00441660[g_00669D81[0]];
    for (k = 0; k < 4; k++) {
        if (d <= t[k])
            break;
    }
    switch (k) {
    case 0:
        k = 1;
        break;
    case 1:
        k = 2;
        break;
    case 2:
        k = 3;
        break;
    case 3:
        k = 4;
        break;
    default:
        return;
    }
    func_0024D380(k, PS2_ADDR(UNIT(o)));
}

/* The officer's 0xA4 counter is running. */
static inline int busy_a4(u8 *o)
{
    return (int)(*(u16 *)(o + 0xA4) > 0);
}

/* The unit's state allows a guard. */
static inline int can_guard(u32 f)
{
    int ok = 0;
    if (f & 8)
        if ((!((f & 0x20) ? 1 : 0)) != 0)
            ok = 1;
    return ok;
}

/* 0x002B0460, 0x210 bytes, matching. A guard (state 2, flag 0x20000) against the target's attack. */
int func_002B0460(u8 *o)
{
    u8 *u, *c, *t;
    short *h;
    u32 f;
    int ok;

    if (g_00669F60[0] & 8)
        return 0;
    t = TARGET(o);
    if ((t ? 1 : 0) == 0)
        return 0;
    if ((FL_B8(t) & 0xC) == 0)
        return 0;
    if (busy_a4(o))
        return 0;
    u = UNIT(o);
    f = *(u32 *)(PS2_LOADP(u8 *, (u + 0x210)) + 0x18);
    if (!can_guard(f))
        return 0;
    h = (short *)(o + 0x80);
    if (S16(o, 0x80) < S16(o, 0x82) * 2)
        return 0;
    if (func_002B0210(o, S16(o, 0x82), S16(o, 0x80)) == 0)
        return 0;
    SET_STATE(o, 2);
    h[4] = (short)(h[3] < 0 ? h[3] : 0) > 0 ? (short)(h[3] < 0 ? h[3] : 0) : 0;
    func_00204CD0(o, 0x20000);
    c = func_001F14E0(o);
    TIMER_SET(o, c[0xE]);
    FL_BC(o) |= 0x20000;
    g_70000D60 = 0;
    func_00253300(0xB, u);
    return 1;
}

/* 0x002B0670, 0x280 bytes, matching. Chooses an attack (kind A). */
void func_002B0670(u8 *o)
{
    float f;
    u8 *c;
    int v;

    if (func_002B0460(o) != 0)
        return;
    if (func_00238930(o, &f) == 0)
        return;
    c = func_001F14E0(o);
    if ((g_00669F60[0] & 8) && (FL_B8(o) & 0x10)) {
        if (func_00238F50(o) != 0)
            return;
        if ((v = (int)((float)(int)c[0] * f), RANDOM() % 100 < (u32)v)) {
            func_002B0180(o, 0);
            return;
        }
        if ((v = (int)((float)(int)c[1] * f), RANDOM() % 100 < (u32)v)) {
            func_002B0180(o, 1);
            return;
        }
    } else {
        if ((v = (int)((float)(int)c[0] * f), RANDOM() % 100 < (u32)v)) {
            func_002B0180(o, 0);
            return;
        }
        if ((v = (int)((float)(int)c[1] * f), RANDOM() % 100 < (u32)v)) {
            func_002B0180(o, 1);
            return;
        }
        if (func_00238F50(o) != 0)
            return;
    }
    v = c[3];
    if (RANDOM() % 100 < (u32)v)
        func_002AFC20(o);
    else
        func_00206080(o);
}

/* 0x002B08F0, 0x1C bytes, matching. */
void func_002B08F0(u8 *o)
{
    func_00207930(o);
}

/* 0x002B0910, 0x6C bytes, matching. */
int func_002B0910(u8 *o)
{
    u8 *t;
    u8 ok;

    func_002B0320(o);
    t = TARGET(o);
    ok = t != 0;
    if (ok && (FL_B8(t) & 0xC) != 0)
        return 0;
    if (func_00238DE0(o, 1) == 0)
        func_00206080(o);
    return 1;
}

/* 0x002B0980, 0x9C bytes, matching. The behaviour step (kind A). */
void func_002B0980(u8 *o)
{
    switch (o[0x7C]) {
    case 0:
        func_002B0670(o);
        break;
    case 1:
        func_002396B0(PS2_ADDR(o), 1);
        break;
    case 2:
        func_002B08F0(o);
        break;
    case 3:
        if (func_002B0910(o) == 0)
            func_002B08F0(o);
        break;
    }
}

/* 0x002B0A20, 0x94 bytes. A special attack (actions 0x15-0x18). */
void func_002B0A20(u8 *o, u8 *c)
{
    u32 b, hit;
    int v;

    SET_STATE(o, 2);
    b = RANDOM() & 1;
    v = c[1];
    hit = RANDOM() % 100 < (u32)v;
    func_00271A10(PS2_ADDR(o), b == 0 ? hit + 0x15 : hit + 0x17);
}

/* 0x002B0AC0, 0x374 bytes, matching. Chooses an attack (kind B). */
void func_002B0AC0(u8 *o)
{
    float f;
    u8 *c;
    int v;
    u32 w;

    if (func_002B0460(o) != 0)
        return;
    if (func_00238930(o, &f) == 0)
        return;
    c = func_001F14E0(o);
    if ((v = (int)((float)(int)c[1] * f), RANDOM() % 100 < (u32)v)) {
        func_002B0A20(o, c);
        return;
    }
    if ((g_00669F60[0] & 8) && (FL_B8(o) & 0x10)) {
        if (func_00238F50(o) != 0)
            return;
        if ((v = (int)((float)(int)c[0] * f), RANDOM() % 100 < (u32)v)) {
            func_002B1040(o, 0);
            return;
        }
        w = (u32)((float)(int)c[1] * f);
        if (RANDOM() % 100 < w) {
            func_002B0180(o, 1);
            return;
        }
    } else {
        if ((v = (int)((float)(int)c[0] * f), RANDOM() % 100 < (u32)v)) {
            func_002B1040(o, 0);
            return;
        }
        w = (u32)((float)(int)c[1] * f);
        if (RANDOM() % 100 < w) {
            func_002B0180(o, 1);
            return;
        }
        if (func_00238F50(o) != 0)
            return;
    }
    v = c[3];
    if (RANDOM() % 100 < (u32)v)
        func_002AFC20(o);
    else
        func_00206080(o);
}

/* 0x002B0E40, 0x9C bytes, matching. The behaviour step (kind B). */
void func_002B0E40(u8 *o)
{
    switch (o[0x7C]) {
    case 0:
        func_002B0AC0(o);
        break;
    case 1:
        func_002396B0(PS2_ADDR(o), 1);
        break;
    case 2:
        func_002B08F0(o);
        break;
    case 3:
        if (func_002B0910(o) == 0)
            func_002B08F0(o);
        break;
    }
}

static inline int rolls(u32 v, u32 max)
{
    int n = 0;
    u32 i;

    for (i = 0; i < max; i++, n++) {
        if (!CHANCE(v))
            break;
    }
    return n;
}

/* 0x002B0EE0, 0x158 bytes, matching. A combo: its length by two dice rows of the chance table. */
void func_002B0EE0(u8 *o)
{
    u8 *c = func_001F14E0(o);
    int a, b, act;

    a = rolls(c[4], 3);
    b = rolls(c[5], 2);
    if (a == 0) {
        if (b == 0) {
            func_00204B60(o, 2);
            return;
        }
        act = b + 6;
    } else if (a == 1) {
        act = b + 0xD;
    } else {
        act = b + 0x11;
    }
    if (func_00240E20(PS2_ADDR(UNIT(o))) != 0) {
        u8 *u = UNIT(o);

        STOP_MOVE(u);
    } else {
        func_00271A10(PS2_ADDR(o), act);
    }
}

/* 0x002B1040, 0x8C bytes, matching. Attacks (combo or charge, kind B). */
void func_002B1040(u8 *o, int b)
{
    SET_STATE(o, 2);
    if (func_00239140(o, 1) == 0 && func_002B00D0(o) == 0) {
        if (b != 0)
            func_002B0EE0(o);
        else
            func_002AFF50(o, 6);
    }
}

/* 0x002B10D0, 0x280 bytes, matching. Chooses an attack (kind C). */
void func_002B10D0(u8 *o)
{
    float f;
    u8 *c;
    int v;

    if (func_002B0460(o) != 0)
        return;
    if (func_00238930(o, &f) == 0)
        return;
    c = func_001F14E0(o);
    if ((g_00669F60[0] & 8) && (FL_B8(o) & 0x10)) {
        if (func_00238F50(o) != 0)
            return;
        if ((v = (int)((float)(int)c[1] * f), RANDOM() % 100 < (u32)v)) {
            func_002B1040(o, 1);
            return;
        }
        if ((v = (int)((float)(int)c[0] * f), RANDOM() % 100 < (u32)v)) {
            func_002B1040(o, 0);
            return;
        }
    } else {
        if ((v = (int)((float)(int)c[1] * f), RANDOM() % 100 < (u32)v)) {
            func_002B1040(o, 1);
            return;
        }
        if ((v = (int)((float)(int)c[0] * f), RANDOM() % 100 < (u32)v)) {
            func_002B1040(o, 0);
            return;
        }
        if (func_00238F50(o) != 0)
            return;
    }
    v = c[3];
    if (RANDOM() % 100 < (u32)v)
        func_002AFC20(o);
    else
        func_00206080(o);
}

/* 0x002B1350, 0x9C bytes, matching. The behaviour step (kind C). */
void func_002B1350(u8 *o)
{
    switch (o[0x7C]) {
    case 0:
        func_002B10D0(o);
        break;
    case 1:
        func_002396B0(PS2_ADDR(o), 1);
        break;
    case 2:
        func_002B08F0(o);
        break;
    case 3:
        if (func_002B0910(o) == 0)
            func_002B08F0(o);
        break;
    }
}

/* 0x002B1630, 0x29C bytes, matching. A group member's move while its leader `l` acts (flag 0x200000: on the
 * way, 0x10000: in place). */
void func_002B1630(u8 *o, u8 *l)
{
    u8 *u;

    if (!(FL_BC(o) & 0x200000)) {
        if ((FL_B8(o) & 0x180) == 0 && !(FL_BC(l) & 0x200000)) {
            u = UNIT(o);
            STOP_MOVE(u);
        } else {
            u32 fl = 0x200000;
            int n;
            u8 t;

            if (func_002B13F0(o, l) != 0) {
                n = 10;
                fl |= 0x10000;
            } else {
                n = 0x14;
            }
            FL_BC(o) |= fl;
            t = (n != 0 ? RANDOM() % n : 0) + 1;
            TIMER_SET(o, t);
        }
    } else if ((FL_B8(o) & 0x180) == 0 && !(FL_BC(l) & 0x200000)) {
        u = UNIT(o);
        STOP_MOVE(u);
    } else if (FL_BC(o) & 0x10000) {
        if (*(int *)(UNIT(o) + 0x13C) == 0) {
            func_00204D00(o, 1);
            func_00204CD0(o, 0x1008000);
            S16(o, 0x78) = 100;
        } else if (func_00206C70(o) != 0 || !(FL_BC(l) & 0x10000)) {
            u = UNIT(o);
            STOP_MOVE(u);
            FL_BC(o) &= 0xFFDEFFFF;
        } else {
            u = UNIT(o);
            STOP_MOVE(u);
            func_00204D00(o, 2);
            func_00204CD0(o, 0x1010000);
        }
    } else {
        func_00204D00(o, 1);
        func_00204CD0(o, 0x1008000);
    }
}

/* 0x002B18D0, 0xD0 bytes, matching. A group member's step. */
void func_002B18D0(u8 *o)
{
    u8 *l = LEADER2(o);

    if (!(FL_BC(o) & 0x10000))
        SET_STATE(o, 0);
    switch (l[0x7C]) {
    case 0:
    case 1:
        func_002B1630(o, l);
        break;
    case 2:
    case 3:
        func_002B3BF0(o);
        break;
    }
}

/* 0x002B1BB0, 0x144 bytes, matching. A leader turns toward its target; its group follows the angle (and
 * swaps sides when it has to turn far). */
void func_002B1BB0(u8 *o)
{
    u8 *u;
    float d, a;
    int far;
    u32 s;

    if ((FL_B8(o) & 0x180) == 0)
        return;
    u = UNIT(o);
    if (FL_BC(o) & 0x10000) {
        if ((*(u32 *)(PS2_LOADP(u8 *, (u + 0x210)) + 0x18) & 1) && *(int *)(u + 0x13C) == 0) {
            func_00204EA0(o);
            return;
        }
    } else {
        if ((TARGET(o) ? 1 : 0) == 0)
            return;
        d = func_002B19A0(o);
        far = d > 1.5707964f;
        a = *(float *)(u + 0x54);
        for (o = NEXT(o); o != 0; o = NEXT(o)) {
            if (!(FL_BC(o) & 0x10000)) {
                u8 *mu = UNIT(o);

                *(float *)(mu + 0x238) = a;
                ((struct { signed char b0 : 1; } *)(mu + 0x27C))->b0 = 0;
                *(float *)(mu + 0x54) = a;
            }
            if (far) {
                s = o[0x7F];
                if (1 < s) {
                    if ((s & 1) == 0)
                        s++;
                    else
                        s--;
                }
                o[0x7F] = s;
            }
        }
    }
}

/* 0x002B1F90, 0x10C bytes, matching. A group member's step (archers?). */
void func_002B1F90(u8 *o)
{
    u8 *l = LEADER2(o);

    if (FL_BC(o) & 0x10000) {
        if (func_00206C70(o) != 0) {
            u8 *u = UNIT(o);

            STOP_MOVE(u);
        }
    } else {
        SET_STATE(o, 0);
        switch (l[0x7C]) {
        case 0:
        case 1:
            func_002B1D00(o, l);
            break;
        case 2:
        case 3:
            func_002B3BF0(o);
            break;
        }
    }
}

/* 0x002B27A0, 0x4C bytes, matching. */
void func_002B27A0(u8 *o)
{
    if (func_00236F30(o) != 0) {
        func_00204CD0(o, 0x40000);
        FL_BC(o) |= 1;
        func_00206080(o);
    }
}

/* ---- Group members following a mounted leader (+0x0C the horse?). ---- */

void func_002B3360(u8 *o, u8 *l);
void func_002B3740(u8 *o, u8 *l);

#define HORSE_READY(o) (*(u32 *)(PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (PS2_LOADP(u8 *, ((o) + 0xC)) + 0x14)) + 0x210)) + 0x18) & 1)

/* 0x002B3740, 0xD8 bytes, matching. */
void func_002B3740(u8 *o, u8 *l)
{
    if (FL_BC(o) & 0x200000) {
        if (HORSE_READY(o) && HORSE_READY(l))
            FL_BC(o) &= 0xFFDEFFFF;
    } else if (func_00206C70(o) != 0 || (FL_BC(l) & 0x200000)) {
        u8 *u = UNIT(o);

        STOP_MOVE(u);
        FL_BC(o) |= 0x200000;
    }
}

/* 0x002B3820, 0x118 bytes, matching. A mounted group member's step. */
void func_002B3820(u8 *o)
{
    u8 *l;

    if (!(*(int *)(o + 0xC) ? 1 : 0)) {
        FL_B8(o) &= 0xFFFF9FFF;
        FL_BC(o) &= 0xFFDEFFFF;
        return;
    }
    l = LEADER2(o);
    if (FL_BC(o) & 0x10000) {
        func_002B3740(o, l);
    } else {
        SET_STATE(o, 0);
        switch (l[0x7C]) {
        case 0:
        case 1:
            func_002B3360(o, l);
            break;
        case 2:
        case 3:
            func_002B3BF0(o);
            break;
        }
    }
}

/* 0x002B3B00, 0xE8 bytes, matching. Waits a random time (1-20), then moves on. */
void func_002B3B00(u8 *o)
{
    u8 t;

    if (!(FL_BC(o) & 0x200000)) {
        FL_BC(o) |= 0x200000;
        t = RANDOM() % 0x14 + 1;
        TIMER_SET(o, t);
    } else {
        func_00204D00(o, 1);
        func_00204CD0(o, 0x1008000);
    }
}

/* 0x002B3BF0, 0x34 bytes, matching. Stops. */
void func_002B3BF0(u8 *o)
{
    u8 *u = UNIT(o);

    STOP_MOVE(u);
    FL_BC(o) &= 0xFFDEFFFF;
}

/* 0x002B3C30, 0xC0 bytes, matching. A group member's step (waiting kind). */
void func_002B3C30(u8 *o)
{
    u8 *l = LEADER2(o);

    SET_STATE(o, 0);
    switch (l[0x7C]) {
    case 0:
    case 1:
        func_002B3B00(o);
        break;
    case 2:
    case 3:
        func_002B3BF0(o);
        break;
    }
}
