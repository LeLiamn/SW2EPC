/*
 * battle_officer.c - officers joining a battle (0x001B92B0-0x001BC8B4, before ModelManager.c; the
 * original file's name is unknown). Written: all but the battle state save / load (0x001BB7F0,
 * 0x001BBEA0).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Battle officers are 0xC0 bytes at 0x006A3A30 (the game state +0x100C0); 15 spare ones at
 * 0x006A95B0 serve as reinforcements. +0x14 their unit, +0x68 their table record, +0x80 life
 * max, +0x82 life, +0x84 life shown, +0x86 / +0x88 musou, +0x8A-+0x8E attack, defence, ...,
 * +0x90 / +0x94 speeds, +0xB8 flags (1 used), +0xBC more flags.
 */

#define SW2E_FILE_BATTLE_OFFICER_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#ifndef SW2E_PC                          /* byte arguments passed on without a mask */
#define SW2E_OWN_PROTO_func_00253B50
#define SW2E_OWN_PROTO_func_001F0540
void func_00253B50(unsigned char *, unsigned char);
int func_001F0540(unsigned char);
#define SW2E_OWN_PROTO_func_001656E0
int func_001656E0(void *, int, int, unsigned char, int, unsigned char, unsigned char, int);
#define SW2E_OWN_PROTO_func_0034A4D0
#define func_0034A4D0 func_0034A4D0_masked
#define SW2E_OWN_PROTO_func_003DD3C0
#define func_003DD3C0 func_003DD3C0_int
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0034A4D0
#undef func_003DD3C0
int func_0034A4D0(unsigned char *);      /* its result is kept as it comes */
unsigned char *func_003DD3C0(unsigned char);
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

extern u8 g_006A3A30[][0xC0];            /* the battle officers */
extern u8 g_006A95B0[15][0xC0];          /* the spare battle officers */
extern u8 *g_006AA580[6];                /* records that can be picked */
extern int g_006AA598[];                 /* their count */
extern int g_006AA5C8[], g_006AA5D0[];   /* per player: a timer and a record */
extern u8 g_00693970[][0x88];

void func_001BA3D0(u8 *b);
void func_001F0CD0(u8 *u, u8 *cell);
void func_00347F20(u8 *rec, u8 *o, u32 k, u32 f);
void func_001BAF20(u8 *o);
void func_00180D10(u8 *o);

#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))

/* 0x001B92B0, 0x40 bytes, matching. The number of free spare battle officers. */
int func_001B92B0(void)
{
    int n = 0;
    u32 k;
    u8 *p = (u8 *)g_006A95B0;

    for (k = 0; k < 0xF; k++, p += 0xC0) {
        if ((U32(p, 0xB8) & 1) == 0)
            n++;
    }
    return n;
}

/* 0x001B92F0, 0x40 bytes, matching. A free spare battle officer (0 for none). */
u8 *func_001B92F0(void)
{
    u8 *p = g_006A95B0[0];
    u32 k;

    for (k = 0; k < 0xF; k++, p += 0xC0) {
        if ((U32(p, 0xB8) & 1) == 0)
            return p;
    }
    return 0;
}

static inline int can_pick(u32 f)
{
    int ok = 0;

    if ((f & 1) && ((f & 0x8C40002) ? 1 : 0) ^ 1)
        ok = 1;
    return ok;
}

/* 0x001B9330, 0xF4 bytes, matching. A random record of side `side` (on the field, present) among the
 * records that can be picked, starting at a random one (0 for none). */
u8 *func_001B9330(u32 side)
{
    u32 i;
    u32 count;
    u8 *o;
    u32 f;
    u32 first;

    count = U32(g_00693970[0], 0x16C28);
    if (count != 0)
        first = RANDOM() % count;
    else
        first = 0;
    for (i = 0; i < count; i++) {
        o = PS2_LOADP(u8 *, g_00693970[0] + ((first + i) % count) * 4 + 0x16C10);
        f = U32(o, 0x80);
        if (can_pick(f) && (f & 4) == 0 && side == o[0x79])
            return o;
    }
    return 0;
}

#define MAX_OF(a, b) ((a) > (b) ? (a) : (b))
#define MIN_OF(a, b) ((a) > (b) ? (b) : (a))
typedef struct {
    float x, z;
} __attribute__((aligned(8))) Point;
typedef struct { signed char f0 : 1, f1 : 7; } SBits8;

/* A battle officer's stats (+0x80). */
typedef struct {
    short max, life, shown;     /* +0, +2, +4 */
    short musou_max, musou;     /* +6, +8 */
    short attack, defence;      /* +0xA, +0xC */
    short range;                /* +0xE */
    float speed[2];             /* +0x10 */
} Stats;

typedef struct { u8 unknown_0[0xA]; u8 count; u8 unknown_B[0x15]; float rate; u8 unknown_24[0xC]; } Think;

/* A battle officer, a record and a table record: the fields used here (PS2 addresses). */
typedef struct {
    ps2ptr prev, next, host;    /* +0, +4, +8 */
    u32 unknown_C;
    ps2ptr rec, unit;           /* +0x10, +0x14 */
    Point goal;                 /* +0x18 */
    u8 unknown_20[0x10];
    Point at;                   /* +0x30 */
    Think think;                /* +0x38 */
    ps2ptr def;                 /* +0x68 */
    int unknown_6C, unknown_70, unknown_74;
    u16 unknown_78;
    u8 kind, level;             /* +0x7A, +0x7B */
    u8 unknown_7C, unknown_7D, unknown_7E, troop;
    u8 unknown_80[0x38];
    u32 flags, state;           /* +0xB8, +0xBC */
} Bo;
#define HOST_SET(b, h) \
    do { \
        if ((b)->host != (h)) \
            (b)->state &= ~2; \
        (b)->host = (h); \
    } while (0)

static inline void unit_turn(u8 *u, float yaw, int f)
{
    *(float *)(u + 0x238) = yaw;
    ((SBits8 *)(u + 0x27C))->f0 = f;
    *(float *)(u + 0x54) = yaw;
}

static inline void officer_free(Bo *b)
{
    b->state = 0;
    b->flags = 0;
}

/* The setters keep each value within its range. */
static inline void musou_set(Stats *s, short v)
{
    s->musou = MAX_OF(MIN_OF(v, s->musou_max), 0);
}

static inline void max_set(Stats *s, short max)
{
    s->max = max;
}

static inline void life_set(Stats *s, short v, short max)
{
    s->life = MAX_OF(MIN_OF(v, max), 0);
    if (s->shown < s->life)
        s->shown = s->life;
}

static inline void shown_set(Stats *s, short v)
{
    s->shown = MAX_OF(MIN_OF(v, s->max), 0);
}

static inline void attack_set(Stats *s, short v)
{
    s->attack = MAX_OF(MIN_OF(v, 1000), 1);
}

static inline void defence_set(Stats *s, short v)
{
    s->defence = MAX_OF(MIN_OF(v, 1000), 1);
}

static inline void range_set(Stats *s, short v)
{
    s->range = MAX_OF(MIN_OF(v, 0x15E), 1);
}

/* f_min that keeps its first operand in a register of its own. */
#ifndef SW2E_PC
static inline float f_min_first(float a, float b)
{
    register float p = a, q = b, r;

    asm {
        min.s r, p, q
    }
    return r;
}
#else
#define f_min_first(a, b) f_min(a, b)
#endif

/* Speed `k`, kept within 1-24. */
static inline void speed_set(Stats *s, int k, float v)
{
    s->speed[k] = f_max(f_min_first(v, 24.0f), 1.0f);
}

/* 0x001B9430, 0x3A8 bytes, matching. Brings in a spare battle officer for record `o` (at its point) or as
 * a copy of battle officer `from` (at its unit's point): its stats from its troop kind, its unit
 * placed and set up. 0 when none is free or the place is blocked. */
u8 *func_001B9430(u8 *o, u8 *from)
{
    Bo *B;
    u32 add;
    u8 *u;
    Bo *F;
    Stats *s;
    int busy;
    int hit;
    u8 cell[16];
    u8 *at;
    u8 *t;
    u8 kind;

    F = (Bo *)from;
    if (from != 0) {
        at = PS2_LOADP(u8 *, from + 0x14) + 0x40;
        busy = F->flags & 0xC;
    } else {
        func_001911A0((float *)cell, (float *)((U32(o, 0x80) & 0x20000) ? o + 0x30 : o + 0x28));
        at = cell;
        busy = 0;
    }
    hit = func_00190610(at, 8);
    if (hit != 0 && busy == 0)
        return 0;
    B = (Bo *)func_001B92F0();
    if (B == 0)
        return 0;
    officer_free(B);
    add = 0x401;
    if (from != 0)
        kind = ((u8 *)PS2_PTR(F->def))[8];
    else if (PS2_LOADP(u8 *, o + 8) != 0)
        kind = PS2_LOADP(u8 *, o + 8)[8];
    else
        kind = 0;
    t = func_003DD3C0(kind);
    B->def = PS2_ADDR(t);
    s = (Stats *)((u8 *)B + 0x80);
    s->life = s->shown = s->max = S16(t, 0xC);
    s->musou_max = S16(t, 0xE);
    musou_set(s, 0);
    attack_set(s, S16(t, 0x10));
    defence_set(s, S16(t, 0x12));
    range_set(s, S16(t, 0x14));
    speed_set(s, 0, 0.1f * S16(t, 0x16));
    speed_set(s, 1, 0.1f * S16(t, 0x18));
    func_001BA3D0((u8 *)B);
    B->state &= 0xFFF8003F;
    B->unknown_7D = 0;
    u = (u8 *)PS2_PTR(B->unit);
    func_00166080(u, o[0x79], kind);
    unit_turn(u, *(float *)(o + 0x20), 0);
    func_001660C0(u, (float *)at);
    func_002071F0((u8 *)B, (float *)at);
    B->at = B->goal;
    if (from != 0) {
        if (F->flags & 0x800)
            add |= 0x800;
        B->flags |= add;
        if (hit == 0)
            func_0016BD80((u8 *)PS2_PTR(F->unit), u, 1);
    } else {
        HOST_SET(B, 0);
        B->flags |= 0x401;
    }
    return (u8 *)B;
}

extern struct {                          /* the players' helpers */
    int timer[2];                        /* +0x6AA5C8 */
    int record[2];                       /* +0x6AA5D0 (0x1AD none) */
} s_006AA5C8;
/* A map coordinate in hundredths, kept within 0-0x63F. */
static inline short map_unit(float v)
{
    short n = (int)(v / 100.0f);

    return (n > 0x63F ? 0x63F : n) > 0 ? (n > 0x63F ? 0x63F : n) : 0;
}

/* 0x001B97E0, 0x25C bytes, matching. Player `p`'s helper (a record found by func_0034AD10) joins the battle
 * next to the player's unit `u`: its record copied with its place, set up, and kept as the
 * player's helper (+0x6AA5D0, with a timer of 1500). Whether one came. */
int func_001B97E0(int p, u8 *u)
{
    u8 rec[0x20];
    u8 cell[2];
    float x, z;
    u32 k;
    u8 *o;

    o = func_0034AD10();
    if (o == 0)
        return 0;
    k = func_003489E0(0, 0);
    if (k >= 0x25)
        return 0;
    func_001F0CD0(u, cell);
    if (cell[0] == 0 || cell[1] == 0)
        return 0;
    func_00118AC0((u32 *)rec, PS2_LOADP(u8 *, PS2_LOADP(u8 *, u + 0x10) + 4), 0x20);
    rec[0x17] = 1;
    *(u16 *)(rec + 6) = 500;
    x = 0.0f + 500.0f + 1000.0f * (int)cell[0];
    z = 0.0f + 500.0f + 1000.0f * (int)cell[1];
    rec[0x11] = 0;
    *(short *)(rec + 2) = map_unit(x);
    *(short *)(rec + 4) = map_unit(z);
    func_00347F20(rec, o, k, 0x200000);
    o[0x7F] = func_0033B970(func_0035DD10(p));
    func_001F1A30(o);
    s_006AA5C8.record[p] = (o - g_00693970[0]) / 0x88;
    s_006AA5C8.timer[p] = 1500;
    func_001BAF20(o);
    return 1;
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
/* 0x001B9A40, 0x194 bytes, matching. Takes record `o` out of the battle: its musou goes back to its base,
 * its point is kept, and its battle officer and the ones following it are freed. */
void func_001B9A40(u8 *u)
{
    u8 *o = u;
    u8 *b;
    u8 *x;
    u64 pt;
    u32 fl;
    int ok;

    b = g_00693970[0] + 0x100C0 + U32(o, 0x14) * 0xC0;
    func_00180D10(u);
    if ((U32(o, 0x80) & 0x800) && (U32(b, 0xB8) & 0x80)) {
        u8 *base = func_0034A740(o);

        if (func_0033B050((unsigned char **)(base)) != 0) {
            short n = S16(b, 0x88);

            S16(func_00338410((base - (g_00693970[0] + 0xE3E8)) / 0x68), 0x20) = n;
        }
    }
    func_00191200((float *)&pt, (float *)(PS2_LOADP(u8 *, (b + 0x14)) + 0x90));
    *(u64 *)(o + 0x30) = pt;
    for (x = b; x != 0; x = PS2_LOADP(u8 *, (x + 4))) {
        u8 *y;

        func_003E18F0(PS2_ADDR(x));
        func_003E3050(x);
        y = PS2_LOADP(u8 *, (x + 0xC));
        ok = y != 0;
        y = ok ? y : 0;
        func_00182960(x);
        if (y != 0)
            func_00182960(y);
    }
    func_00180E90(o);
    fl = U32(o, 0x80);
    if ((fl & 4) && (fl & 2) == 0 && o[0x74] == 0 && o[0x7A] != 3)
        U32(o, 0x80) = fl | 2;
}
#pragma pop

/* 0x001B9BE0, 0x7EC bytes, matching. Battle officer `b`'s stats for record `o` (kind `t` for troops):
 * life `max` / `cur`, musou, attack and defence (scaled by the battle's modifiers and its kind's
 * factor), the rest, kept within their ranges. */
void func_001B9BE0(u8 *b, u8 *o, u8 *t, short max, short cur)
{
    Stats *s = (Stats *)(b + 0x80);
    Bo *B = (Bo *)b;
    int lead = B->troop == 0;
    float ka, kd, kk, sp1, sp2;
    int at, df;
    int v;

    if (B->flags & 0x6C) {
        kd = ka = 1.0f;
    } else {
        ka = func_001ECC10(o, 2);
        kd = func_001ECC10(o, 3);
    }
    if (B->flags & 0x80)
        func_001F11E0(o[0x7E], &kk);
    else
        kk = 1.0f;
    if (B->flags & 0x8000) {
        at = S16(o, 0x54);
        df = S16(o, 0x56);
    } else if (lead) {
        at = kk * (ka * func_0034A490(o));
        df = kk * (kd * func_0034A4B0(o));
    } else {
        at = kk * (ka * func_0034A570(o));
        df = kk * (kd * func_0034A590(o));
    }
    if (at > 1000)
        at = 1000;
    if (df > 1000)
        df = 1000;
    if (lead) {
        v = func_0034A4D0(o);
        sp1 = 0.1f * func_0034A4F0(o);
        sp2 = 0.1f * func_0034A510(o);
    } else {
        v = S16(t, 0x14);
        sp1 = 0.1f * S16(t, 0x16);
        sp2 = 0.1f * S16(t, 0x18);
    }
    max_set(s, max);
    life_set(s, MAX_OF(MIN_OF(cur, max), 1), s->max);
    shown_set(s, s->life);
    if (lead)
        s->musou_max = func_0034A470(o);
    else
        s->musou_max = S16(t, 0xE);
    musou_set(s, 0);
    if ((U32(o, 0x80) & 0x800) && (B->flags & 0x80)) {
        u8 *base = func_0034A740(o);

        if (func_0033B050((unsigned char **)(base)) != 0)
            musou_set(s, *(short *)(func_00338410((base - (g_00693970[0] + 0xE3E8)) / 0x68) + 0x20));
    }
    attack_set(s, at);
    defence_set(s, df);
    range_set(s, v);
    s->speed[0] = f_max(f_min(sp1, 24.0f), 1.0f);
    s->speed[1] = f_max(f_min(sp2, 24.0f), 1.0f);
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001BA3D0, 0xA4 bytes, matching. Clears battle officer `b`'s skill values (the players' own get theirs
 * back). */
void func_001BA3D0(u8 *b)
{
    int k;

    *(float *)(b + 0x98) = 1.0f;
    *(float *)(b + 0x9C) = 1.0f;
    b[0xA9] = 0;
    b[0xB5] = 0;
    *(u32 *)(b + 0xA0) = 0;
    b[0xA7] = 0;
    b[0xA6] = 0;
    b[0xA8] = 0;
    for (k = 0xAA; k <= 0xB1; k++)
        b[k] = 0;
    b[0xB2] = 0x9F;
    b[0xB3] = 1;
    b[0xB4] = 0;
    *(u16 *)(b + 0xA4) = 0;
    if (U32(b, 0xB8) & 4)
        func_0019BD90(0);
    else if (U32(b, 0xB8) & 8)
        func_0019BD90(1);
}
#pragma pop

#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;                   /* the officer table (0x2C bytes each) */
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7C8_a;                   /* the unit records (0x20 bytes each) */
#define g_005BA7C8 ((u8 *)PS2_PTR(g_005BA7C8_a))
#define g_005BA7C8_SET(v) (g_005BA7C8_a = PS2_ADDR(v))
#else
extern u8 *g_005BA7C8[];
#define g_005BA7C8 (g_005BA7C8[0])
#define g_005BA7C8_a (*(ps2ptr *)&g_005BA7C8)
#define g_005BA7C8_SET(v) (g_005BA7C8 = (v))
#endif
extern u32 g_00669F60[4];
extern int g_00669F6C[4];
extern u8 g_00669D81[0x10];
extern int g_00669F88[4];
extern ps2ptr g_006AA59C[];                 /* the two sides' leading reinforcements */


#define PTR(o, off) PS2_LOADP(u8 *, (u8 *)(o) + (off))
/* The worth word of the base: the original reads address 2 (its base pointer is null there). */
#ifdef SW2E_PC
#define BASE_WORTH(o) (*(short *)(PTR(o, 4) + 2))
#else
#define BASE_WORTH(o) (((short *)0)[1])
#endif

typedef struct {
    u8 unknown_0[0x1C];
    u8 kind, level;             /* +0x1C, +0x1D */
    u8 unknown_1E[0xA];
    u32 flags;                  /* +0x28 */
} Def;
typedef enum { PLAYER_1, PLAYER_2 } PlayerNo;

/* The model kind of a table record's unit. */
static inline int model_kind(u32 flags, u8 side)
{
    if (flags & 1)
        return func_001F0540(side);
    return 0x11;
}

/* How often a battle officer thinks: 0 always, 1, 2. */
static inline int think_kind(Bo *b)
{
    if (g_00669F60[0] & 8)
        return 0;
    if (b->flags & 0x8000)
        return 0;
    if (b->flags & 0x260)
        return 2;
    return RANDOM() & 1;
}

/* The rate of think kind `n`: 0, 1 or 1/2. */
static inline void think_rate(Think *t, float n)
{
    if (n == 0.0f)
        t->rate = 0.0f;
    else
        t->rate = 1.0f / n;
}

static inline void level_set(Bo *b, u8 lv)
{
    b->level = MAX_OF(MIN_OF(lv, 0x13), 0);
}

/* The number of base `p` (a PS2 address), -1 for none. */
static inline int base_no(u8 *p)
{
    if (p != 0)
        return (p - g_005BA7C8) / 0x20;
    return -1;
}

static inline int base_worth(u8 *o)
{
    if (U32(o, 0x10) < 0x47) {
        u8 *base = g_00693970[0] + U32(o, 0x10) * 0x68 + 0xE3E8;

        return (g_00669F60[0] & 0xC) ? PTR(base, 0)[0x79] == 0 ? 0x15E : 0x28A : *(int *)(base + 0x4C);
    }
    return 1;
}

static inline int base_value(u8 *o)
{
    int v = base_worth(o) - 1;

    return v > 0 ? v : 0;
}

/* The model used for look `v` in the unit slots that share models. */
static inline int look_of(int v)
{
    if (v <= 0x19)
        return v;
    if (v >= 0x3E && v <= 0x48)
        v = 0x26;
    else if (v >= 0x49 && v <= 0x53)
        v = 0x2A;
    else if (v >= 0x54 && v <= 0x5C)
        v = 0x20;
    else if (v >= 0x5D && v <= 0x67)
        v = 0x21;
    return v;
}

/* Side `k`'s leading reinforcement: none, then `b`. */
static inline void leader_free(int k)
{
    ps2ptr *l = &g_006AA59C[k];

    if (*l ? 1 : 0) {
        ((Bo *)PS2_PTR(*l))->flags &= 0xFFF9FFFF;
        ((Bo *)PS2_PTR(*l))->state &= 0xFEFFFFFF;
        *l = 0;
    }
}

static inline void leader_set(int k, Bo *b)
{
    leader_free(k);
    b->flags |= k == 0 ? 0x20000 : 0x40000;
    g_006AA59C[k] = PS2_ADDR(b);
}

typedef enum { MARKED, PLAIN } Plain;

/* 0x001BA480, 0xAA0 bytes, matching. Sets battle officer `b` up for record `o` with table record `t`
 * (life `max` / `cur`, `troop` for a troop): its links and random think rate, skills cleared,
 * stats, its kind from the table (+0x1C: officers 0-3, troops 5-10), its level (in Empire battles
 * from the record's unit and its base's value), its unit's model and colours, its place on the
 * map, and for officers with followers a reinforcement brought in at its side. */
void func_001BA480(u8 *o, u8 *b, u8 *t, short max, short cur, int troop)
{
    Point pt;
    float at[6];
    u8 side = o[0x79];
    ps2ptr r;
    Bo *B = (Bo *)b;
    int kind;
    float yaw;
    Def *T = (Def *)t;
    int ti = (t - g_005BA6A0) / 0x2C;
    u8 skin;
    int p;
    u8 *u;
    Plain plain;

    B->next = 0;
    B->prev = 0;
    B->rec = PS2_ADDR(o);
    B->def = PS2_ADDR(t);
    HOST_SET(B, 0);
    B->unknown_7C = 3;
    {
        int n = think_kind(B);
        Think *q;

        B->think.count = 0;
        q = &B->think;
        think_rate(q, n);
    }
    B->unknown_6C = 0;
    B->unknown_74 = -1;
    B->state &= 0xFFF8003F;
    B->unknown_7D = 0;
    B->unknown_78 = 0;
    B->unknown_7E = 0;
    B->troop = troop;
    func_001BA3D0(b);
    func_001B9BE0(b, o, t, max, cur);
    if (B->flags & 0x60) {
        switch (((u8 *)PS2_PTR(B->def))[0x1C]) {
        case 0xC: B->kind = 5; break;
        case 0xD: B->kind = 6; break;
        case 0xE: B->kind = 7; B->flags |= 0x1000; break;
        case 0xF: B->kind = 8; break;
        case 0x10: B->kind = 9; break;
        case 0x11: B->kind = 10; break;
        default: B->kind = 5; break;
        }
    } else {
        switch (((u8 *)PS2_PTR(B->def))[0x1C]) {
        default: B->kind = 0; break;
        case 9: B->kind = 1; break;
        case 0xA: B->kind = 2; break;
        case 0xB: B->kind = 3; break;
        case 1: B->flags |= 0x1000; B->kind = 0; break;
        }
    }
    if (B->flags & 0xC) {
        B->level = 0x13;
    } else if (g_00669F60[0] & 8) {
        int lv = t[0x1D];
        int no = base_no(PTR(o, 4));

        if ((g_00669F60[0] & 2) && (u32)no < 0x1B) {
            int n = BASE_WORTH(o) / 400;

            lv += MIN_OF(n, 3);
        }
        level_set(B, lv);
    } else {
        int lv = t[0x1D];
        int v = base_value(o), n;

        if (g_00669D81[0] == 4)
            n = v / 250;
        else
            n = v / 200 - 2;
        n += g_00669F88[0] / 3 - 2;
        if (g_00669D81[0] == 0)
            n -= 2;
        n = MAX_OF(MIN_OF(n, 4), -4);
        n += func_003E6F90(b);
        {
            int tab[20] = { 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 6, 7, 7, 8,
                            8, 9, 9, 10, 10 };
            u8 c;

            n = lv + (n + tab[g_00669F88[0]]);
            n = MIN_OF(n, 0x13);
            c = MAX_OF(n, 0);
            level_set(B, c);
        }
    }
    u = (u8 *)PS2_PTR(B->unit);
    kind = model_kind(T->flags, side);
    if (((u8 (*)[0x2C])g_005BA6A0)[ti][6] < 0x1Cu)
        skin = 0;
    else if ((U32(o, 0x80) & 0x400) && (U32(o, 0x80) & 0x800) && troop == 0)
        skin = (u8)func_002F6980(*(u16 *)func_00338410((func_0034A740(o) - (g_00693970[0] + 0xE3E8)) / 0x68));
    else
        skin = o[0x7F];
    if ((T->flags & 0x10) || (T->flags & 0x20))
        plain = MARKED;
    else
        plain = PLAIN;
    func_001656E0(u, t[6], u[0x14E] >= 2 ? (u8)look_of(t[7]) : t[7], t[9], kind, side, skin, plain);
    if (B->flags & 0xC)
        func_00164DA0(u, 1);
    yaw = *(float *)(o + 0x20);
    unit_turn(u, yaw, 0);
    if (g_00669F60[0] & 8) {
        pt = (U32(o, 0x80) & 0x20000) ? *(Point *)(o + 0x30) : *(Point *)(o + 0x28);
    } else if (B->flags & 0x60) {
        pt = (U32(o, 0x80) & 0x20000) ? *(Point *)(o + 0x30) : *(Point *)(o + 0x28);
    } else {
        pt.x = (int)o[0x46] * 1000.0f + 500.0f;
        pt.z = (int)o[0x47] * 1000.0f + 500.0f;
    }
    func_001911A0(at, (float *)&pt);
    func_002075A0(yaw, b, at, 0);
    func_001660C0(u, at);
    func_002071F0(b, at);
    B->at = B->goal;
    if (B->flags & 0x80)
        func_00253B50(u, o[0x7E]);
    if (func_0032E7B0() != 0)
        return;
    if (B->flags & 0x800) {
        if (func_001B9430(o, b) == 0)
            B->flags &= ~0x2800;
    } else if ((B->flags & 0x80) && (U32(o, 0x80) & 0x80000) && !(g_00669F60[0] & 0x10)) {
        if (B->flags & 0xC) {
            if (g_00669F6C[0] != 1) {
                r = PS2_ADDR(func_001B9430(o, b));

                if (r != 0) {
                    p = (B->flags & 4) ? PLAYER_1 : PLAYER_2;

                    if (!(B->unknown_C ? 1 : 0)) {
                        func_00355D60(at, (u8 *)at, p);
                        func_001660C0((u8 *)PS2_PTR(((Bo *)PS2_PTR(r))->unit), at);
                    }
                    leader_set(p, (Bo *)PS2_PTR(r));
                }
            }
        } else {
            func_001B9430(o, b);
        }
    }
}

void func_003E1880(u8 *b);

/* A record: the fields used here. */
typedef struct {
    ps2ptr base, unknown_4, lead, troop;    /* +8 / +0xC: the table records */
    u8 unknown_10[0x3C];
    short max0, cur, max1, life;            /* +0x4C-+0x52 */
    u8 unknown_54[0x20];
    u8 followers;                           /* +0x74 */
    u8 unknown_75[4];
    u8 side;                                /* +0x79 */
    u8 unknown_7A[6];
    u32 flags;                              /* +0x80 */
} Record;

#pragma push
#pragma opt_unroll_loops on
/* 0x001BAF20, 0x5C8 bytes, matching. Brings record `o`'s group into the battle: its leader (the record's
 * officer table entry +8, with its life +0x4C / +0x4E and flags for players, bases and Empire
 * officers) and its followers (+0x74, of troop kind +0xC, sharing the rest of the life +0x50 /
 * +0x52), linked in a list; all freed again when one cannot be had. A lone reinforcement
 * (flag 0x4000) comes through func_001B9430. */
void func_001BAF20(u8 *o)
{
    Bo *g[10], *b;
    Record *R = (Record *)o;
    int no, many, k;
    Def *lead, *troop, *t;
    short life, cur, max0, max1, m, c;
    u32 i, n, parts, f;

    if (R->flags & 0x4000) {
#ifdef SW2E_PC                           /* (the original leaves the other places unset) */
        for (i = 0; i < 10; i++)
            g[i] = 0;
#endif
        g[0] = (Bo *)func_001B9430(o, 0);
        if (g[0] == 0)
            return;
    } else {
        if ((R->flags & 0x80000) && func_001B92F0() == 0)
            return;
        lead = (Def *)PS2_PTR(R->lead);
        parts = R->followers;
        if ((lead->flags & 4) && (u32)func_001B92B0() < parts + 2)
            return;
        troop = (Def *)PS2_PTR(R->troop);
        life = R->life;
        cur = R->cur;
        max0 = R->max0;
        max1 = R->max1;
        k = func_0034A5F0(o);
        n = parts + 1;
        no = 0;
        if (cur == 0)
            parts = n;
        if (n > 10)
            n = 10;
        for (i = 0; i < n; i++) {
            b = (Bo *)func_001828C0();

            if (b == 0) {
                u32 j;

                for (j = 0; j < i; j++)
                    officer_free(g[j]);
                return;
            }
            g[i] = b;
        }
        for (; i < 10; i++)
            g[i] = 0;
        many = 0;
        for (i = 0; i < n; i++, no++) {
            b = g[i];
            if (b == 0)
                break;
            f = 0;
            if (i == 0) {
                if (cur > 0) {
                    t = lead;
                    c = cur;
                    f |= 0x80;
                    m = max0;
                    if (R->flags & 0x400)
                        f |= 0x200;
                    if (R->flags & 0x800)
                        f |= 0x100000;
                    if (R->side != 0 && ((R->flags & 0x200)
                                         || ((R->flags & 0x400) && (u32)(((u8 *)lead - g_005BA6A0) / 0x2C) < 0x28)))
                        f |= 0x80000;
                    if ((lead->flags & 0xFC) && n >= (u32)(k * 4 / 5))
                        many = 1;
                } else {
                    t = troop;
                    c = life / (int)parts;
                    if (k > 0)
                        m = (max1 - max0) / k;
                    else
                        m = c;
                    if (m <= 0)
                        m = max0 < 100 ? max0 : 100;
                    f |= 0x100;
                }
            } else {
                t = troop;
                c = (life - cur) / (int)parts;
                if (k > 0)
                    m = (max1 - max0) / k;
                else
                    m = c;
            }
            if (R->flags & 0x8000)
                f |= 0x8000;
            if (R->flags & 0x200000)
                f |= 0x10000;
            if (t->flags & 0xFC) {
                if (many)
                    f |= 0x2000;
                if (t->flags & 4)
                    f |= 0x800;
            }
            b->flags |= f;
            func_001BA480(o, (u8 *)b, (u8 *)t, m, c, no);
            if (i == 0) {
                b->next = PS2_ADDR(g[i + 1]);
            } else if (i == n - 1) {
                b->prev = PS2_ADDR(g[i - 1]);
            } else {
                b->prev = PS2_ADDR(g[i - 1]);
                b->next = PS2_ADDR(g[i + 1]);
            }
        }
    }
    func_00180EC0(o, ((u8 *)g[0] - g_006A3A30[0]) / 0xC0);
    for (i = 0; i < 10; i++) {
        if (g[i] != 0)
            func_003E1880((u8 *)g[i]);
    }
}
#pragma pop

#define g_70000164 (*(int *)PS2_PTR(0x70000164))    /* (scratchpad) how many units can be in battle */
#define g_7000016C (*(float *)PS2_PTR(0x7000016C))  /* (scratchpad) the drawing distance */
#define g_70000170 (*(float *)PS2_PTR(0x70000170))  /* (scratchpad) its square */

extern int g_006AA5A4[], g_006AA5B0[];   /* three pairs of counters */
extern int g_006AA5D8[];
extern float g_006AA5DC[];               /* a difficulty factor */
extern int g_006AA5E0[];
extern int g_00669F84[];
extern int g_00669F98[4];

/* A slot keyed by an id (0xFFFF: free). */
typedef struct {
    u32 id;
    u32 pad;
    u32 a, b;
} Slot;

extern Slot g_006AAAE0[0xD6];
extern Slot g_006AA9B0[0x12];
extern Slot g_006AA630[0x38];
extern u8 g_006AAAD0[0x10];

void func_001817E0(void); void func_00204920(void); void func_001EC790(void);
void func_00182C30(void);

#pragma push
#pragma opt_common_subs off

/* 0x001BB4F0, 0xD0 bytes, matching. Brings record `o` (a player's officer) in as battle officer `b`: flag
 * 4 or 8 by its side (+0x80 bit 4), a player, in use, linked to the record. */
void func_001BB4F0(u8 *o, u8 *b)
{
    u32 f;
    u32 v;

    f = 0x280;
    v = U32(o, 0x80);
    f |= (v & 0x10) ? (u32)4 : (u32)8;

    if (v & 0x40)
        f |= 0x10;
    U32(b, 0xB8) |= f | 0x100000;
    func_001BA480(o, b, PS2_LOADP(u8 *, (o + 8)), S16(o, 0x4C), S16(o, 0x4E), 0);
    U32(b, 0xB8) |= 1;
    func_00180EC0(o, (b - g_006A3A30[0]) / 0xC0);
    func_003E1880(b);
}
#pragma pop

/* 0x001BB5C0, 0x114 bytes, matching. Puts record `o` into the first free of the 13 places of base `base`
 * (a base's commander, flags 0x1800, also sets its strength from `t`, 500 without, within
 * 1-1000). */
void func_001BB5C0(u8 *t, u8 *o, int *base)
{
    u32 k;

    if (U32(o, 0x80) & 0x1800) {
        int v;

        func_001D5AC0(base);
        v = t == 0 ? 500 : *(u16 *)(t + 6);
        base[0x12] = (v > 1000 ? 1000 : v) > 1 ? (v > 1000 ? 1000 : v) : 1;
        base[0x19] |= 1;
    }
    for (k = 0; k < 0xD; k++) {
        if (base[k] == 0) {
            base[k] = (int)PS2_ADDR(o);
            break;
        }
    }
    U32(o, 0x10) = ((u8 *)base - (g_00693970[0] + 0xE3E8)) / 0x68;
}

/* 0x001BB6E0, 0x6C bytes, matching. Sets the drawing distance (by at most 50 a call when `smooth`). */
void func_001BB6E0(float d, int smooth)
{
    if (smooth != 0) {
        if (g_7000016C > d) {
            d = f_max(d, g_7000016C - 50.0f);
        } else if (g_7000016C < d) {
            d = f_min(d, g_7000016C + 50.0f);
        }
    }
    g_7000016C = d;
    g_70000170 = d * d;
}

/* 0x001BB760, 0x84 bytes, matching. Each frame's battle steps. */
void func_001BB760(void)
{
    func_001817E0();
    func_00204920();
    func_001EC790();
    func_00347790();
    func_0034EBE0();
    func_001827F0();
    func_00180BF0();
    func_001D58C0();
    func_0033AFB0();
    func_0034B9A0();
    func_0033E820();
    if (func_001902A0() != 0)
        func_001902B0();
}

/* 0x001BC280, 0x34 bytes, matching. */
void func_001BC280(void)
{
    func_00182C20();
    func_001D5DA0();
    func_00182340();
    func_0034B980();
}

/* 0x001BC2C0, 0x274 bytes, matching. Resets the battle's officers: the drawing distance (7500), the
 * pickable records, reinforcements and helpers, and by the game mode the number of units in
 * battle and a difficulty factor (Empire stages: more with the stage, at most 5). */
void func_001BC2C0(void)
{
    float f;

    func_00182350();
    func_001D5DC0();
    func_00182C30();
    func_0034B8B0();
    func_001BB6E0(7500.0f, 0);
    g_006AA598[0] = 0;
    g_006AA59C[0] = 0;
    g_006AA5C8[0] = 0;
    g_006AA5D0[0] = 0x1AD;
    g_006AA59C[1] = 0;
    g_006AA5C8[1] = 0;
    g_006AA5D0[1] = 0x1AD;
    g_006AA5D8[0] = 0x1AD;
    g_006AA5A4[0] = 0;
    g_006AA5B0[0] = 0;
    g_006AA5A4[1] = 0;
    g_006AA5B0[1] = 0;
    g_006AA5A4[2] = 0;
    g_006AA5B0[2] = 0;
    if (g_00669F60[0] & 4) {
        g_70000164 = 0x8F;
        f = f_min_first(5.0f, 0.01f * f_max(0.0f, (float)(g_00669F98[0] - 0x3C)) + 1.0f);
    } else if (g_00669F60[0] & 8) {
        g_70000164 = 0x8F;
        f = 1.0f;
    } else {
        switch (g_00669D81[0]) {
        case 0:
            g_70000164 = 0x23;
            f = 0.3f;
            break;
        case 1:
            g_70000164 = 0x23;
            f = 0.5f;
            break;
        case 2:
            g_70000164 = 0x2F;
            f = 1.0f;
            break;
        case 3:
            g_70000164 = 0x47;
            f = 1.0f;
            break;
        case 4:
            g_70000164 = 0x8F;
            f = (float)g_00669F84[0];
            f *= 0.5f;
            f = f_max(1.0f, 1.0f + f);
            break;
        default:
            g_70000164 = 0x8F;
            f = 1.0f;
            break;
        }
    }
    g_006AA5DC[0] = f;
    g_006AA5E0[0] = 1;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001BC540, 0x104 bytes, matching. Frees the 0xD6 slots at 0x006AAAE0. */
void func_001BC540(void)
{
    int k;
    Slot *s = g_006AAAE0;

    for (k = 0; k < 0xD6; k++, s++) {
        s->id = 0;
        s->a = 0;
        s->pad = 0xFFFF;
        s->b = 0xFFFF;
    }
}
#pragma pop

/* 0x001BC650, 0x3C bytes, matching. The slot whose +4 is `id` (0 for none). */
Slot *func_001BC650(u32 id)
{
    Slot *s = g_006AAAE0;
    int k;

    for (k = 0; k < 0xD6; k++, s++) {
        if (s->pad == id)
            return s;
    }
    return 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001BC690, 0x74 bytes, matching. Frees the 0x12 slots at 0x006AA9B0. */
void func_001BC690(void)
{
    int k;

    func_00118850(g_006AAAD0, 0x10);
    for (k = 0; k < 0x12; k++) {
        g_006AA9B0[k].id = 0xFFFF;
        *(u64 *)&g_006AA9B0[k].a = 0;               /* a and b together */
    }
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x001BC710, 0x84 bytes, matching. Frees the 0x38 slots at 0x006AA630. */
void func_001BC710(void)
{
    int k;

    func_00118850(g_006AAAD0, 0x10);
    for (k = 0; k < 0x38; k++) {
        g_006AA630[k].id = 0xFFFF;
        *(u64 *)&g_006AA630[k].a = 0;               /* a and b together */
    }
}
#pragma pop

/* 0x001BC7A0, 0x88 bytes, matching. The slot of id `id` among the 0x12, else a free one (0 for none). */
Slot *func_001BC7A0(u32 id)
{
    int k;

    for (k = 0; k < 0x12; k++) {
        if (id == g_006AA9B0[k].id)
            return &g_006AA9B0[k];
    }
    for (k = 0; k < 0x12; k++) {
        if (g_006AA9B0[k].id == 0xFFFF)
            return &g_006AA9B0[k];
    }
    return 0;
}

/* 0x001BC830, 0x88 bytes, matching. The same among the 0x38. */
Slot *func_001BC830(u32 id)
{
    int k;

    for (k = 0; k < 0x38; k++) {
        if (id == g_006AA630[k].id)
            return &g_006AA630[k];
    }
    for (k = 0; k < 0x38; k++) {
        if (g_006AA630[k].id == 0xFFFF)
            return &g_006AA630[k];
    }
    return 0;
}
