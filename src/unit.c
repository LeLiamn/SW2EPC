/*
 * unit.c - the characters on the battlefield (original source file unknown; from 0x001508F0,
 * after the model code).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * A character (a "unit") is a large object whose layout is still mostly unknown: its fields are
 * reached here by offset (U8 / S16 / U32 / F32 ... below). Known so far:
 * +0x040 position (vec4), +0x054 yaw, +0x110 its description (+0x1C: weapon kind?), +0x118 state,
 * +0x13C direction flags, +0x14E player (0, 1: others), +0x1E0 its model object, +0x210 its
 * current action (+0 id, +8 / +0xA motions, +0x18 flags), +0x224-0x22C speeds, +0x27C flags,
 * +0x280 / +0x288 linked units (rider, mount?).
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001BE930   /* the original callers here see it this way */
int func_001BE930(int);
#endif
#define SW2E_FILE_UNIT_C
#ifndef SW2E_PC
#define func_0016C810 func_0016C810_hdr
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0016C810
void func_0016C810(float, int, float *, float *, float *, unsigned short, int);
#endif

/* 0x002A5A60 (not decompiled yet): sets sound `h` up at a position (floats in f12-f16). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)PS2_ANYPTR(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)PS2_ANYPTR(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

#define PI     3.1415927f
#define TWO_PI 6.2831855f

typedef u8 Unit;

#define NOT_ABOVE_0(v) ((short)((v) < 0 ? (v) : 0))

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

typedef struct {
    u8 f0 : 1, f1 : 1;
} FlagBits;

#define BIT(o, off, n) (((Bits8 *)((u8 *)PS2_ANYPTR(o) + (off)))->f##n)

typedef struct {             /* a unit's movement state (+0x1E0) */
    float walk[4];           /* its own speed */
    float push[4];           /* +0x10 the direction it is pushed in */
    float run[4];            /* +0x20 */
    ps2ptr act;              /* +0x30 the current action */
    u8 pad34[0x10];
    float fall, speed;       /* +0x44 */
    float push_speed;        /* +0x4C */
    u8 pad50[8];
    float yaw;               /* +0x58 the direction it turns to */
    u8 pad5C[0x24];
    short shots[6];          /* +0x80 the effects it has ready (index in g_005ADD80, -1: none) */
    u8 pad8C[0x10];
    Bits8 bits;              /* +0x9C */
} UnitMove;

#define MOVE(u) ((UnitMove *)((u8 *)(u) + 0x1E0))
#define UNIT_MATRIX PS2_PTR(0x70000000)          /* in the scratchpad */
#define VEC_ZERO ((float *)PS2_PTR(0x700000C0))  /* (0, 0, 0, 0) */

typedef struct { u8 pad00[0x28]; u32 flags; } HitRec;

/* A direction flattened and normalised in place. */
#define flat_normalise(dir) ((dir)[1] = 0.0f, v4_normal(dir, dir))

/* |x| */
#ifndef SW2E_PC
static inline float f_abs(float x)
{
    float r;

    asm volatile { abs.s r, x }
    return r;
}
#else
#define f_abs(x) fabsf(x)
#endif

/* The angle of (x, z): f_angle with z evaluated first. */
#ifndef SW2E_PC
static inline float angle_xz(float x, float z)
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
#define angle_xz(x, z) f_angle(x, z)
#endif

float vu0_angle(float x, float z);
void vu0_sincos(float a, float *s, float *c);     /* VU0 micro subroutine 0x20 */               /* VU0 micro subroutine 0x30 (atan2?) */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70: rotation about Y */

extern u8 g_005B5078[][0xD0];            /* per weapon kind: motion tables (+0, +0x10, +0x20, +0x50) */
extern u8 g_005B50C8[][0xD0];            /* g_005B5078 + 0x50 */
extern u8 g_005B5088[];                  /* g_005B5078 + 0x10 */
extern u8 g_005B5098[];                  /* g_005B5078 + 0x20 */
extern u8 g_005ADD80[][0xC0];            /* effects in use */
extern int g_0045D374;                   /* (small data) */
extern u32 g_0072C750[][2];
extern u8 g_0072CEB0[][0x120];
extern u8 g_005B4D80[][0x240];
extern u8 g_005B4BC0[][0x240];   /* per player: the camera (+0 its matrix; +0x1C0 the effect table) */

void func_00156AF0(Unit *u, u16 id_arg);
void func_00158CD0(Unit *u, u32 kind);
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))

/* 0x001508F0, 0x20 bytes, matching. Sets the low direction flags (bits 0-14). */
void func_001508F0(Unit *u, u32 flags)
{
    u32 v = U32(u, 0x13C) & 0x3FFF8000;

    U32(u, 0x13C) = v;
    U32(u, 0x13C) = v | flags;
}

/* 0x00150910, 0x20 bytes, matching. Sets the middle direction flags (bits 15-25). */
void func_00150910(Unit *u, u32 flags)
{
    u32 v = U32(u, 0x13C) & 0x3C007FFF;

    U32(u, 0x13C) = v;
    U32(u, 0x13C) = v | flags;
}

/* 0x00150930, 0xDC bytes, matching. Takes the current action's two extra motions (+0xA, +8; 0xFFFF: none)
 * from the weapon kind's tables, for the two motion slots that want one (+0x2DC, +0x34C). */
void func_00150930(Unit *u)
{
    struct { u8 pad[0x30]; ps2ptr act; } *a = (void *)((u8 *)u + 0x1E0);
    u16 m;
    u8 *s;

    if (U8(u, 0x155) != 0)
        return;
    m = U16(PS2_PTR(a->act), 0xA);
    if (m != 0xFFFF) {
        s = (u8 *)u + 0x290;
        if (BIT(s, 0x4C, 2)) {
            u8 kind = U8(PTR(u, 0x110), 0x1C);

            U32(s, 0x60) = *(u32 *)(g_005B5098 + kind * 0xD0) + m * 0x20;
            U32(s, 0x64) = 0;
        }
    }
    m = U16(PS2_PTR(a->act), 8);
    if (m != 0xFFFF) {
        s = (u8 *)u + 0x300;
        if (BIT(s, 0x4C, 2)) {
            u8 kind = U8(PTR(u, 0x110), 0x1C);

            U32(s, 0x60) = *(u32 *)(g_005B5088 + kind * 0xD0) + m * 0x20;
            U32(s, 0x64) = 0;
        }
    }
}

static inline void unit_clear_effects2(u8 *m, u8 *desc)
{
    func_001185E0(m, 0xB0, 0);
    S16(m, 0x78) = -1;
    S16(m, 0x80) = -1;
    S16(m, 0x82) = -1;
    S16(m, 0x84) = -1;
    S16(m, 0x86) = -1;
    S16(m, 0x88) = -1;
    S16(m, 0x8A) = -1;
    U8(m, 0x94) = 0xFF;
    U8(m, 0x95) = 0xFF;
    F32(m, 0x54) = 1.0f;
    U16(m, 0x98) = 0xFFFF;
    if (desc != 0)
        PTR_SET(m, 0x30, PTR(desc, 8));
}

/* Clears a unit's effect slots and the state that goes with them. */
static inline void unit_clear_effects(Unit *u)
{
    u8 *desc = PTR(u, 0x110);
    u8 *m = (u8 *)u + 0x1E0;

    func_001185E0(m, 0xB0, 0);
    S16(m, 0x78) = -1;
    S16(m, 0x80) = -1;
    S16(m, 0x82) = -1;
    S16(m, 0x84) = -1;
    S16(m, 0x86) = -1;
    S16(m, 0x88) = -1;
    S16(m, 0x8A) = -1;
    U8(m, 0x94) = 0xFF;
    U8(m, 0x95) = 0xFF;
    F32(m, 0x54) = 1.0f;
    U16(m, 0x98) = 0xFFFF;
    if (desc != 0)
        PTR_SET(m, 0x30, PTR(desc, 8));
}

/* 0x00150A10, 0x104 bytes, matching. Ends a unit's effects (+0x258, +0x260-0x26A), then clears them. */
void func_00150A10(Unit *u)
{
    int i;
    u8 *m = (u8 *)u + 0x1E0;
    u8 *desc = PTR(u, 0x110);

    if (S16(u, 0x258) != -1)
        func_001AE090(g_005ADD80[S16(u, 0x258)]);
    for (i = 0; i < 6; i++) {
        if (S16(m + i * 2, 0x80) != -1)
            func_001AE090(g_005ADD80[S16(m + i * 2, 0x80)]);
    }
    unit_clear_effects2(m, desc);
}

/* 0x00150B20, 0x84 bytes, matching. Clears them without ending them. */
void func_00150B20(Unit *u)
{
    unit_clear_effects(u);
}

/* 0x00150BB0, 0x98 bytes, matching. Unlinks a unit (+0x270 both ways), its rider (+0x280) and what it
 * carries (+0x288), ending their effects. */
void func_00150BB0(Unit *u)
{
    Unit *v = PTR(u, 0x270);
    u8 *m = (u8 *)u + 0x1E0;

    if (v != 0) {
        PTR_SET(m, 0x90, 0);
        PTR_SET(v, 0x270, 0);
    }
    v = PTR(m, 0xA0);
    if (v != 0) {
        func_0016BD30(u);
        func_00150A10(v);
    }
    if (PTR(m, 0xA8) != 0) {
        v = func_0016BE40(u);
        func_001CF2A0(u, v, 0);
        func_00150A10(v);
    }
    func_00150A10(u);
}

/* The action after a hit while in action `id` (flags `f`): 0 for none. Shared by the two
 * functions below, which differ only in the default (0xE or 0xF). */
static inline int unit_hit(Unit *u, int dflt)
{
    u16 next;
    u8 *m = u + 0x1E0;

    if (S32(u, 0x118) == 0x3C) {
        next = (u16)(BIT(m, 0x9C, 7) ? 0x1D : 0x12);
    } else {
        u16 *act = (u16 *)PTR(m, 0x30);
        u32 f = *(u32 *)(act + 0xC);

        if ((f & 0x800) == 0) {
            if (act[0] == 0x84)
                next = (u16)(0x85);
            else if ((u32)(act[0] - 0xAF) < 2)
                next = (u16)(0xB1);
            else if (act[0] == 0xB3)
                next = (u16)(0xB4);
            else
                next = (u16)(dflt);
        } else {
            u32 id = act[0];

            if (id - 0x76 < 2) {
                F32(m, 0x44) = 0.0f;
                F32(m, 0x48) = 0.0f;
                BIT(m, 0x9C, 1) = 0;
                return 0;
            }
            if (F32(m, 0x4C) < 14.0f && !(F32(m, 0x44) <= -20.0f)) {
                if (id == 0x34) {
                    next = (u16)(0x38);
                } else if (id == 0x35) {
                    next = (u16)(0x39);
                } else {
                    next = (u16)((f & 0x1000000) != 0 ? 0x35 : 0x34);
                }
            } else {
                next = (u16)((f & 0x1000000) != 0 ? 0x37 : 0x36);
            }
        }
    }
    F32(m, 0x44) = 0.0f;
    F32(m, 0x48) = 0.0f;
    BIT(m, 0x9C, 1) = 0;
    func_00156AF0(u, next);
    return 1;
}

/* 0x00150C50, 0x1C0 bytes, matching. Reacts to a hit from the front (?): 1, or 0 in the actions 0x76-0x77
 * (which only stop). */
int func_00150C50(Unit *u)
{
    return unit_hit(u, 0xE);
}

/* 0x00150E10, 0x1C0 bytes, matching. The same from behind (?). */
int func_00150E10(Unit *u)
{
    return unit_hit(u, 0xF);
}

/* Wraps an angle into (-pi, pi]. */
static inline float wrap_angle(float a)
{
    if (a > PI)
        a -= TWO_PI;
    else if (a < -PI)
        a += TWO_PI;
    return a;
}

/* 0x00150FD0, 0x1E8 bytes, matching. Places a unit beside `other`: on its left or right (`side` 0x55:
 * left; 0xFFFF: the side it already is on), 100 units aside, 2.3 up, 11.9 ahead, facing as it does.
 * Whether it went left (?). */
int func_00150FD0(Unit *u, Unit *other, u16 side)
{
    UnitMove *m = MOVE(u);
    float off[4], d[4], turn[4][4];
    int left;

    v4_sub(d, u + 0x40, other + 0x40);
    if (side == 0xFFFF)
        left = wrap_angle(angle_xz(d[0], d[2]) - F32(other, 0x54)) < 0.0f;
    else
        left = side == 0x55;
    if (left) {
        off[0] = -100.0f;
        off[1] = 2.326f;
        off[2] = 11.9475f;
        off[3] = 0.0f;
    } else {
        off[0] = 100.0f;
        off[1] = 2.326f;
        off[2] = 11.9475f;
        off[3] = 0.0f;
    }
    m4_turn_y(turn, UNIT_MATRIX, F32(other, 0x54));
    m4_apply(off, turn, off);
    v4_add(u + 0x40, other + 0x40, off);
    m->yaw = F32(u, 0x54) = F32(other, 0x54);
    m->bits.f0 = 1;
    return left;
}

/* 0x001511C0, 0x130 bytes, matching. Links a unit with `other` (+0x288 / +0x28C), placed beside it; the
 * unit's action is 0x55 or 0x56 by the side; for the first two units, part of the state is
 * reset. */
int func_001511C0(Unit *u, Unit *other, u8 kind)
{
    int action;

    PTR_SET(u, 0x288, other);
    U8(u, 0x274) = kind;
    PTR_SET(other, 0x28C, u);
    action = (u16)(func_00150FD0(u, other, 0xFFFF) != 0 ? 0x55 : 0x56);
    func_001CF000(u, other);
    U8(other, 0x154) = U8(u, 0x154);
    if (U8(u, 0x14E) < 2) {
        U8(u, 0x157) = 0;
        S16(u, 0x194) = 0;
        func_00158CD0(u, 4);
        if (BIT(u + 0x19E, 0, 1)) {
            BIT(u, 0x19E, 1) = 0;
            BIT(u, 0x19D, 6) = 0;
            BIT(u, 0x19D, 7) = 0;
            BIT(u, 0x19E, 0) = 0;
            BIT(u, 0x19E, 3) = 0;
            S16(u, 0x15E) = 0;
        }
    }
    return action;
}

/* 0x001512F0, 0x1C8 bytes, matching. Starts a player's special effects (+0x182: 0, 1 or 2 levels?): the
 * effects 0x167 / 0x168 into the slots at 0x0072C750, the aura at 0x0072CEB0 and its sound. */
void func_001512F0(Unit *u)
{
    u32 mask;
    int a;
    int b;
    u8 *tab;
    u32 k;

    tab = g_005B4BC0[*(u8 *)(u + 0x14E)] + 0x1C0;
    g_0045D374 = 2;
    k = U8(u, 0x182);
    mask = *(u8 *)(u + 0x14E) == 0 ? 0x40 : 0x80;
    g_70000D60 = 0;
    if (k == 2) {
        a = 0x14E;
        b = 0x14F;
        g_0072C750[*(u8 *)(u + 0x14E)][0] = PS2_ADDR(func_001C8340(0x168, tab, 0, mask | 0x4325));
        g_0072C750[U8(u, 0x14E)][1] = PS2_ADDR(func_001C8340(0x168, tab, 0, mask | 0x4325));
    } else if (k == 1) {
        a = 0x14A;
        b = 0x14B;
        g_0072C750[*(u8 *)(u + 0x14E)][0] = PS2_ADDR(func_001C8340(0x167, tab, 0, mask | 0x4325));
        g_0072C750[U8(u, 0x14E)][1] = 0;
    } else {
        a = 0x146;
        b = 0x147;
    }
    g_70000D60 = 5;
    func_001C8620(g_0072CEB0[U8(u, 0x14E)], a, tab, 0, mask | 0x324);
    g_70000D60 = 0;
    func_001C8780(b, PS2_ADDR(u), 0, mask | 0x208);
    func_00253300(3, u);
}

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* the random seed */
#define RANDOM()   (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)

extern u8 g_00693970[];                 /* the game state: the officers at +0x100C0 */
extern u8 g_006A3A30[][0xC0];            /* the officers (+0x86 maximum, +0x88 current: life?) */
extern u32 g_0076E700[];
extern u32 g_00669DB8[];                 /* the game mode (4: ?) */
extern u32 g_00669F60[];                 /* battle flags */
extern int g_0045D2C8;                   /* (small data) */
extern float g_0045CC7C;                 /* (small data) */
extern u16 g_0045CC58[4];                /* (small data) four reactions */
extern u16 g_0045CC60[4];                /* (small data) four more */
extern u16 g_004063E8[5];                /* 101, 103, 105, 107, 44 */
extern u16 g_004063F8[];
extern u8 g_0072CEE8[][0x120];
extern u8 g_006CDF50[];                  /* the unit set-up records (0x150 bytes each) */
extern u8 g_005B49E0[][0xF0];

void func_0029E3C0(u8 *a, u8 b);
void func_0029EDF0(u8 *a);
int func_001D0FF0(Unit *u, Unit *v, u8 *hit, float *dir);
float func_003AFE50(u8 *officer);
float func_003AFF70(u8 *officer);
void func_001512F0(Unit *u);

#define PLAYER(u) U8(u, 0x14E)
#define ACT(u)    PTR(u, 0x210)
#define DESC(u)   PTR(u, 0x110)

extern u8 g_006CDF50_m[][0x150];
#define LV_MIN(v)   ((v) > 1 ? (v) : 1)
#define LV_CLAMP(v) (LV_MIN(v) > 3 ? 3 : LV_MIN(v))
#define LOWER(a, b) ((a) < (b) ? (a) : (b))
#define ABOVE_0(v)  ((short)(v) > 0 ? (v) : 0)

/* A unit, seen as a structure (0x630 bytes in all). */
typedef struct {
    u8 pad_000[0x118];
    int stage, stage_part;            /* +0x118 */
    u8 pad_120[0x14E - 0x120];
    u8 player;                        /* +0x14E */
    u8 pad_14F[0x178 - 0x14F];
    short officer;                    /* +0x178 */
    u8 pad_17A[0x182 - 0x17A];
    u8 level;                         /* +0x182 */
    u8 pad_183[0x19C - 0x183];
    Bits8 flags[4];                   /* +0x19C */
    u8 pad_1A0[0x1B4 - 0x1A0];
    int link;                         /* +0x1B4 */
} UnitView;

/* An officer's record from +0x80 on. */
typedef struct { u8 pad_00[6]; short life_max, life; } RecView;

/* 0x001514C0, 0x5C4 bytes, matching. A unit is defeated (?): its level from its officer's value, the
 * battle's reaction to it (end-of-battle events, the defeat message, the effects for the
 * players), and the lowest value seen so far for the players. */
void func_001514C0(Unit *unit)
{
    UnitView *u = (UnitView *)unit;
    RecView *rec;
    ps2ptr list[4];
    int players, n;
    UnitView *v;
    u32 cnt, k;
    float f;
    short part;

    u->flags[0].f6 = 0;
    rec = (RecView *)(g_00693970 + u->officer * 0xC0 + 0x10140);
    if (g_00669DB8[0] != 4) {
        u->level = rec->life / func_00271210((Unit *)u);
        u->level = LV_CLAMP(u->level);
        u->level -= 1;
        func_00253690(1, (Unit *)u);
        g_0076E700[u->player] &= ~2;
    }
    u->flags[1].f5 = 0;
    u->flags[3].f1 = (signed char)(func_002713A0((Unit *)u) != 0 && !u->flags[2].f2);
    if (u->player < 2 && func_001BE930(u->stage) != 0 && u->stage_part != 0)
        u->link = PS2_ADDR(&g_006CDF50_m[u->stage][0x130]);
    if (U32(ACT(u), 0x18) & 0x8000000) {
        u->flags[1].f4 = 1;
        part = (int)((float)rec->life * 0.7f);
        rec->life = ABOVE_0(LOWER(rec->life_max, part));
        func_001D0E60(PS2_ADDR(u));
        if (u->player < 2)
            func_001512F0((Unit *)u);
    } else {
        func_00118850((unsigned char *)(list), 0x10);
        list[0] = PS2_ADDR(u);
        n = 1;
        players = 0;
        u->flags[1].f4 = 0;
        if (u->player < 2) {
            players = n;
            cnt = func_003E2000(u->player);
            if (cnt != 0) {
                for (k = 0; k < cnt; k++) {
                    v = (UnitView *)PS2_PTR(func_003E1F60(u->player, k));
                    func_001D1A40((Unit *)v);
                    list[k + 1] = PS2_ADDR(v);
                    if (v->player < 2)
                        players++;
                }
                u->flags[1].f5 = 1;
            }
            n += cnt;
        }
        if ((g_00669F60[0] & 0x14000000) == 0 && func_001F2680(PS2_ADDR(u)) != 0) {
            func_001F2810(PS2_ADDR(u));
            g_0045D2C8 = 0;
            u->flags[1].f5 = 1;
        } else if ((g_00669F60[0] & 0x14000000) == 0 && u->flags[1].f5 && func_001F2AD0() == 0) {
            g_00669F60[0] |= 0x800000;
            if (players == 1)
                func_001F1EC0((unsigned int *)(list), n, 3);
            else
                func_001F1EC0((unsigned int *)(list), n, 4);
            g_0045D2C8 = 0;
            func_001C8950(1);
        } else if ((g_00669F60[0] & 0x14000002) == 0 && func_002713A0((Unit *)u) != 0 && !u->flags[2].f2) {
            if (g_00669DB8[0] != 4) {
                if (u->player < 2) {
                    g_00669F60[0] |= 0x800000;
                    func_001F1EC0((unsigned int *)(list), n, 0);
                    g_0045D2C8 = 0;
                    func_001C8950(1);
                }
            } else {
                func_001D0E60(PS2_ADDR(u));
            }
        } else if (g_00669DB8[0] != 4) {
            func_001D0E60(PS2_ADDR(u));
            if (u->player < 2)
                func_001512F0((Unit *)u);
        }
    }
    if (u->player < 2 && (g_00669F60[0] & 8) == 0 && g_00669DB8[0] != 4) {
        f = func_00271380(u->level);
        if (g_0045CC7C > f)
            g_0045CC7C = f;
    }
}

/* 0x00151A90, 0x1D0 bytes, matching. A unit gets up again (?): the end of the defeat state, and the
 * battle's reaction (or, with `quiet`, a flag for the player's aura). */
void func_00151A90(Unit *u, int quiet)
{
    struct {
        u8 pad0[0x118];
        int id;              /* +0x118 */
        int on;              /* +0x11C */
        u8 pad120[0x2E];
        u8 player;           /* +0x14E */
        u8 pad14F[0x65];
        u32 aura;            /* +0x1B4 */
    } *w = (void *)u;

    func_001D0F20(PS2_ADDR(u));
    if (w->player < 2 && func_001BE930(w->id) != 0 && w->on != 0)
        w->aura = PS2_ADDR(g_006CDF50 + w->id * 0x150 + 0x140);
    if (g_00669DB8[0] != 4) {
        func_00271870();
        if (quiet != 0)
            *(u32 *)(g_0072CEB0[w->player] + 0x38) |= 8;
        if (quiet == 0) {
            if ((BIT(u, 0x19F, 1) || BIT(u, 0x19D, 5)) && BIT(u, 0x19E, 2) == 0
                && w->player < 2 && (U32(ACT(u), 0x18) & 0x8000000) == 0
                && (g_00669F60[0] & 0x14080002) == 0) {
                g_00669F60[0] |= 0x2000000;
                func_001F20E0(PS2_ADDR(u), 1);
                g_0045D2C8 = 0;
                func_001C8950(1);
            }
        }
        if (w->player < 2)
            g_0045CC7C = 1.0f;
        BIT(u, 0x19C, 6) = 0;
        if (w->player < 2)
            func_003E2D30(w->player);
    }
}

/* 0x00151C60, 0x84 bytes, matching. Starts the action the AI chose (when it exists and is not the current
 * one). */
int func_00151C60(Unit *u)
{
    u8 *m = (u8 *)u + 0x1E0;
    u16 a = func_00271540(u);
    u8 *d = DESC(u);

    if (a < U32(PTR(d, 4), 8) && U16(PTR(d, 8) + a * 0x20, 2) != 0xFFFF && a != U16(PTR(m, 0x30), 0))
        func_00156AF0(u, a);
    return 1;
}

/* 0x00151CF0, 0x68 bytes, matching. Goes on to the action that follows the current one (the weapon's
 * table of 0x30-byte records: +0x26 the action, +2 the next). */
int func_00151CF0(Unit *u)
{
    u8 *d = DESC(u);
    int i;
    u8 *r = PTR(d, 0xC);
    u32 cur = U16(ACT(u), 0);
    u16 a = cur;
    int n = S32(PTR(d, 4), 0xC);

    for (i = 0; i < n; i++, r += 0x30) {
        if (U16(r, 0x26) == cur) {
            a = U16(r, 2);
            break;
        }
    }
    func_00156AF0(u, a);
    return 1;
}

/* 0x00151D60, 0x7C bytes, matching. Starts action 100 (guard?) when the current action allows it. */
int func_00151D60(Unit *u)
{
    u8 *e;

    if ((U32(ACT(u), 0x18) & 0x8000020) != 0
        || (e = PTR(ACT(u), 0x14), (e != 0 ? U32(e, 0x2C) & 0x400 : 0) != 0)
        || BIT(u, 0x19C, 1) != 0)
        return 0;
    func_00156AF0(u, 100);
    return 1;
}

/* 0x00151DE0, 0xC4 bytes, matching. A fall at speed 14 or more in the air: action 0x30 / 0x31, moving
 * along `v`, speed divided by 16. */
int func_00151DE0(Unit *u, const u32 *v)
{
    UnitMove *m = MOVE(u);
    u32 f = U32(ACT(u), 0x18);

    if ((f & 0x20) == 0 || (f & 0x800) == 0)
        return 0;
    if (m->push_speed < 14.0f)
        return 0;
    if (f & 0x1000000)
        func_00156AF0(u, 0x31);
    else
        func_00156AF0(u, 0x30);
    v4_copy(m->push, v);
    m->push_speed = m->push_speed / 16.0f;
    m->fall = 0.0f;
    return 1;
}

/* Turns a unit to face away from `dir` (flattened and normalised in place), pushed along it. */
#define unit_face_hit(u, dir)                           \
    do {                                                \
        UnitMove *mv_ = MOVE(u);                        \
                                                        \
        flat_normalise(dir);                            \
        mv_->yaw = angle_xz(dir[0], dir[2]);            \
        mv_->bits.f0 = 1;                               \
        v4_scale(mv_->push, dir, -1.0f);                \
    } while (0)

/* 0x00151EB0, 0x2D8 bytes, matching. Reacts to hit `hit` coming along `dir`: a random reaction among five
 * (the last, 44, knocks the unit back), or the hit's own reaction with its push (+8) and lift
 * (+9); `base` is added to the reaction. */
int func_00151EB0(Unit *u, u8 *hit, u32 base, float *dir)
{
    UnitMove *m = MOVE(u);
    u16 a = U16(hit, 0xC);
    u8 *act = PTR(DESC(u), 8) + a * 0x20;

    if (U32(act, 0x18) & 0x400) {
        unit_face_hit(u, dir);
        m->push_speed = (float)(s8)hit[8];
        func_00156AF0(u, a + (base & 0xFF));
        if ((s8)hit[9] != 0 && (U32(act, 0x18) & 0x20)) {
            F32(u, 0x224) = (float)(s8)hit[9];
            BIT(u, 0x27C, 1) = 1;
        }
    } else {
        u32 r = (RANDOM() & 0xFFFF) % 5;

        if (g_004063E8[r] == 44) {
            unit_face_hit(u, dir);
            m->push_speed = 10.0f;
        }
        func_00156AF0(u, (base & 0xFF) + g_004063E8[r]);
        if (g_004063E8[r] == 44) {
            F32(u, 0x224) = 8.0f;
            BIT(u, 0x27C, 1) = 1;
        }
    }
    if (PLAYER(u) < 2)
        func_00158CD0(u, 4);
    return 1;
}

/* 0x00152190, 0xC0 bytes, matching. Knocked down: pushed backwards, action 0x76 / 0x77, 30 frames on the
 * ground, lifted by the hit's +0x14. */
int func_00152190(Unit *u, u8 *act, u8 *hit)
{
    UnitMove *m = MOVE(u);

    v4_scale(m->push, u + 0x70, -1.0f);
    m->push_speed = 0.0f;
    if (U32(act, 0x18) & 0x1000000)
        func_00156AF0(u, 0x77);
    else
        func_00156AF0(u, 0x76);
    S16(u, 0x190) = 0x1E;
    if ((s8)hit[0x14] != 0) {
        F32(u, 0x224) = (float)(s8)hit[0x14];
        BIT(u, 0x27C, 1) = 1;
    }
    return 1;
}

void func_001523C0(Unit *u);

/* 0x00152250, 0x170 bytes, matching. Reacts to a hit by the current action's kind (`act` flags +0x18):
 * in the air, knocked down, lifted, or one of four reactions (not the one under way). */
void func_00152250(Unit *u, u16 *act, u8 *hit, int other, u16 base)
{
    u32 f = *(u32 *)(act + 0xC);
    u8 *m = u + 0x1E0;

    if ((f & 0x20) != 0) {
        if (act[0] != 0x34 && act[0] != 0x35) {
            func_00156AF0(u, 0x2A);
            F32(m, 0x3C) = 8.0f;
        }
        F32(m, 0x4C) = 0.0f;
        F32(u, 0x224) = 3.0f;
        BIT(u, 0x27C, 1) = 1;
    } else if ((f & 0x40) != 0) {
        func_00152190(u, (u8 *)act, hit);
    } else if ((f & 0x40000) != 0) {
        func_00156AF0(u, 0x2A);
        F32(m, 0x4C) = 0.0f;
        F32(u, 0x224) = 10.0f;
        BIT(u, 0x27C, 1) = 1;
    } else if (other != 0) {
        func_001523C0(u);
    } else {
        u16 r = RANDOM() & 3;

        if (act[0] == g_0045CC58[r])
            r = (r + 1) & 3;
        func_00156AF0(u, (u16)((base & 0xFF) + g_0045CC58[r]));
    }
}

/* 0x001523C0, 0x4C bytes, matching. One of four other reactions, at random. */
void func_001523C0(Unit *u)
{
    func_00156AF0(u, g_0045CC60[RANDOM() & 3]);
}

/* 0x00152410, 0xB4 bytes, matching. Reaction `k` (table at 0x004063F8); for the players, the message box
 * of their weapon (`k` 2) or its closing. */
int func_00152410(Unit *u, int k)
{
    u8 p;

    func_00156AF0(u, g_004063F8[k]);
    p = PLAYER(u);
    if (p < 2) {
        if (k == 2) {
            func_0029E3C0(g_005B49E0[p], U8(DESC(u), 0x1C));
            func_001C8950(1);
        } else {
            func_0029EDF0(g_005B49E0[p]);
        }
    }
    return 1;
}

/* 0x001524D0, 0x88 bytes, matching. Whether `v` can be caught by `u`'s current hit (a unit in states
 * below 0x3C, not protected, the hit not blocked). */
int func_001524D0(Unit *u, Unit *v, u8 *hit)
{
    if (v == 0 || S32(v, 0x118) > 0x3B || (U32(ACT(v), 0x1C) & 0x8000000))
        return 0;
    if (U32(hit, 0x2C) & 0x400)
        return 0;
    if (U32(hit, 0x28) & 0x40000000)
        return 0;
    return (U32(ACT(u), 0x1C) & 0x80000) != 0;
}

/* 0x00152560, 0x2E0 bytes, matching. Whether `u` guards against `v`'s hit coming along `dir`: not while
 * protected or busy; `v`'s guard-break chance; a weapon kind ':' with no guard left; only in a
 * guarding action, facing the hit, and not against a much stronger attacker. *out is set when
 * the guard is a special one (func_00272E40). */
int func_00152560(Unit *u, Unit *v, u8 *hit, float *dir, int *out)
{
    u32 f;
    u8 *ru, *rv;
    float a, b;

    *out = 0;
    if (v == 0 || (U32(ACT(v), 0x1C) & 0x8000000))
        return 0;
    if ((U32(hit, 0x28) & 0x4000000) || BIT(u, 0x19D, 3))
        return 0;
    if (func_003E2DC0(PS2_ADDR(v)) != 0) {
        u32 p = func_003E2FE0(PS2_ADDR(v));

        if ((RANDOM() & 0xFFFF) % 100 < p)
            return 0;
    }
    if (func_001D0FF0(u, v, hit, dir) != 0)
        return 1;
    if (U8(DESC(u), 0x1C) == ':' && S16(u, 0x1B8) <= 0)
        return 0;
    f = U32(ACT(u), 0x18);
    if (((f & 2) == 0 || (U32(u, 0x13C) & 0x80000) == 0) && (f & 0x10) == 0)
        return 0;
    ru = g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0;
    rv = g_00693970 + S16(v, 0x178) * 0xC0 + 0x100C0;
    a = func_003AFE50(rv);
    if (!(a / func_003AFF70(ru) < 4.0f)) {
        a = (float)(u32)hit[4] * func_003AFE50(rv);
        if (a / func_003AFF70(ru) < 80.0f)
            goto no;
    }
    if (func_00272E40(u) != 0) {
        *out = 1;
        return 1;
    }
    b = 0.0f;
    if (b < v_dot(u + 0x70, dir))
        return 1;
no:
    return 0;
}

#ifdef SW2E_PC
extern ps2ptr g_005BA688_a;                   /* the shared motion records (+n * 0x20) */
#define g_005BA688 ((u8 *)PS2_PTR(g_005BA688_a))
#define g_005BA688_SET(v) (g_005BA688_a = PS2_ADDR(v))
#else
extern u8 *g_005BA688[];                      /* not small data in the original */
#define g_005BA688 (g_005BA688[0])
#define g_005BA688_a (*(ps2ptr *)&g_005BA688)
#define g_005BA688_SET(v) (g_005BA688 = (v))
#endif
#define OFFICER(u) (g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0)

float fabsf(float x);
float func_00136E00(float y, float x);   /* atan2f */
void func_0027A080(float a, u8 *pos, int b, int c);

/* Whether time `t` is in the hit window of `e` (+5 to +6). */
static inline int in_window(float t, u8 *e)
{
    if (e != 0 && (float)(int)e[5] <= t && !((float)(int)e[6] < t))
        return 1;
    return 0;
}

/* `a` turned by half a turn, in (-pi, pi]. */
static inline float opposite_angle(float a)
{
    float b = PI + a;

    return PI < b ? b - TWO_PI : -PI >= b ? TWO_PI + b : b;
}

/* Whether |a| < k. */
static inline int is_below(float a, float k)
{
    float r = f_abs(a);

    return r < k;
}

/* 0x00152840, 0x6A0 bytes, matching. Whether `u`'s current hit and `v`'s hit `hit` clash: 0 no; 1 they
 * face each other within 200 units (a weapon lock); 2 / 3 one of them wins (by their officers'
 * flags, their attacks' kinds or a special state); 4 neither. */
int func_00152840(Unit *u, Unit *v, u8 *hit)
{
    UnitMove *m = MOVE(u), *n = MOVE(v);
    u8 *e = PTR(ACT(u), 0x14);
    u32 fu, fv;
    float d[4];

    if (g_00669DB8[0] == 4)
        return 0;
    if (v == 0 || hit == 0)
        return 0;
    if (S32(v, 0x118) >= 0x3C || S32(u, 0x118) >= 0x3C)
        return 0;
    if (U32(hit, 0x28) & 0x40000000)
        return 0;
    if (e == 0 || BIT(u, 0x19C, 7) || BIT(v, 0x19C, 7))
        return 0;
    if (!BIT(u, 0x19C, 1) && !BIT(v, 0x19C, 1)) {
        if (!in_window(F32(u, 0x21C), e) || !in_window(F32(v, 0x21C), PTR(ACT(v), 0x14)))
            return 0;
    }
    if (((FlagBits *)(u + 0xE8))->f1 == 1 || ((FlagBits *)(v + 0xE8))->f1 == 1)
        return 0;
    if (U32(hit, 0x2C) & 0x400)
        return 0;
    if (BIT(v, 0x27C, 2))
        return 0;
    if (BIT(u, 0x19E, 2) || BIT(v, 0x19E, 2))
        return 0;
    if ((U32(PS2_PTR(m->act), 0x18) & 0x8000020) || (U32(PS2_PTR(n->act), 0x18) & 0x8000020))
        return 0;
    {u8 *a = OFFICER(u), *b = OFFICER(v);
    fu = U32(a, 0xB8) & 0x26C;
    fv = U32(b, 0xB8) & 0x26C;}
    if (fu != 0 && fv == 0)
        return 2;
    if (fu == 0 && fv != 0)
        return 3;
    if (fu != 0 && fv != 0) {
        if (BIT(u, 0x19C, 1) && !BIT(v, 0x19C, 1))
            return 2;
        if (BIT(v, 0x19C, 1) && !BIT(u, 0x19C, 1))
            return 3;
    } else if (fu == 0 && fv == 0) {
        if ((U32(e, 0x28) & 0x1C) != 0 && (U32(hit, 0x28) & 0x1C) == 0)
            return 2;
        if ((U32(hit, 0x28) & 0x1C) != 0 && (U32(e, 0x28) & 0x1C) == 0)
            return 3;
        if ((U32(hit, 0x28) & 0x1C) == 0 && (U32(e, 0x28) & 0x1C) == 0)
            return 4;
    }
    if (!BIT(u, 0x19C, 1) && !BIT(v, 0x19C, 1)) {
        if ((U32(hit, 0x28) & 2) == 0 || (U32(e, 0x28) & 2) == 0)
            return 0;
        if ((U32(hit, 0x28) & 1) || (U32(e, 0x28) & 1))
            return 0;
    }
    v4_sub(d, v + 0x40, u + 0x40);
    if (is_below(d[1], 20.0f) && v_distxz2(d, VEC_ZERO) < 40000.0f) {
        float a = angle_xz(d[0], d[2]);

        if (is_below(wrap_angle(a - F32(u, 0x54)), 0.7853982f)) {
            a = opposite_angle(a);
            if (is_below(wrap_angle(a - F32(v, 0x54)), 0.7853982f))
                return 1;
        }
    }
    return 0;
}

/* 0x00152EE0, 0x228 bytes, matching. Two units grab each other (a throw?): both start reaction 0, the
 * player's side holds the other (+0x280 / +0x284), their message boxes, and both leave any
 * defeat state. */
void func_00152EE0(Unit *u, Unit *v)
{
    struct GrabV {
        u8 pad0[0x95];
        u8 a;                /* +0x275 */
        u8 b;                /* +0x276 */
        u8 pad277[9];
        ps2ptr held;         /* +0x280 */
        ps2ptr holds;        /* +0x284 */
    } *mu = (void *)((u8 *)u + 0x1E0), *mv = (void *)((u8 *)v + 0x1E0);
    struct UnitV {
        u8 pad0[0x14E];
        u8 player;           /* +0x14E */
        u8 pad14F[0xA];
        u8 f159;             /* +0x159 */
        u8 pad15A[0x42];
        Bits8 f19C;          /* +0x19C */
    } *wu = (void *)u, *wv = (void *)v;

    func_00152410(u, 0);
    func_00152410(v, 0);
    if (wv->player < 2) {
        mu->holds = PS2_ADDR(v);
        mu->a = 0xFF;
        mu->b = 0xFF;
        mv->held = PS2_ADDR(u);
    } else {
        mv->holds = PS2_ADDR(u);
        mv->a = 0xFF;
        mv->b = 0xFF;
        mu->held = PS2_ADDR(v);
    }
    BIT(u, 0x27C, 2) = 1;
    BIT(v, 0x27C, 2) = 1;
    if (wu->player < 2)
        func_0029EE00(g_005B49E0[wu->player], PS2_ADDR(v));
    else if (wv->player < 2)
        func_0029EE00(g_005B49E0[wv->player], PS2_ADDR(u));
    if (PTR(u, 0x284) != 0)
        func_001CEA40(u);
    else
        func_001CEA40(v);
    if (wu->f19C.f1) {
        func_00151A90(u, 1);
        wu->f19C.f1 = 0;
    }
    func_001649C0(u);
    if (wu->player < 2)
        func_00158CD0(u, 4);
    if (wv->f19C.f1) {
        func_00151A90(v, 1);
        wv->f19C.f1 = 0;
    }
    func_001649C0(v);
    if (wv->player < 2)
        func_00158CD0(v, 4);
    wu->f159 = 0;
    wv->f159 = 0;
    func_001CEA60(u, v);
    func_001CEA60(v, u);
}

/* 0x00153110, 0x80 bytes, matching. Turns towards `dir` and goes on to the next action. */
void func_00153110(Unit *u, float *dir)
{
    UnitMove *m = MOVE(u);

    flat_normalise(dir);
    m->yaw = func_00136E00(dir[0], dir[2]);
    func_00151CF0(u);
}

/* 0x00153190, 0x1C bytes, matching. */
void func_00153190(Unit *u)
{
    func_00156AF0(u, 0x78);
}

/* 0x001531B0, 0x78 bytes, matching. Lifted and pushed back (action 0x2A). */
void func_001531B0(Unit *u)
{
    UnitMove *m = MOVE(u);

    v4_scale(m->push, u + 0x70, -1.0f);
    m->push_speed = 3.0f;
    func_00156AF0(u, 0x2A);
    F32(u, 0x224) = 10.0f;
    BIT(u, 0x27C, 1) = 1;
}

/* The current action's motion record (the weapon kind's tables, or the shared ones). */
static inline u8 *act_motion(Unit *u, u8 *act)
{
    u8 *d = DESC(u);
    u8 *a = PTR(d, 8) + U16(act, 0) * 0x20;
    u8 *r;

    if ((U32(a, 0x1C) & 0x40000000) != 0)
        r = g_005BA688 + U16(a, 2) * 0x20;
    else if ((U32(a, 0x1C) & 0x80000000) != 0)
        r = PS2_LOADP(u8 *, g_005B50C8[U8(d, 0x1C)]) + U16(a, 2) * 0x20;
    else
        r = PS2_LOADP(u8 *, (g_005B5078[U8(d, 0x1C)])) + U16(a, 2) * 0x20;
    return PS2_LOADP(u8 *, r);
}

#define unit_motion(u) act_motion(u, ACT(u))

/* Whether the unit cannot be broken (+0x157, or its timer +0x194). */
static inline int is_protected(Unit *u)
{
    return U8(u, 0x157) != 0 || U16(u, 0x194) != 0;
}

#define NOT_ABOVE(v, n) ((v) > (n) ? (n) : (v))

/* 0x00153230, 0x3D4 bytes, matching. Blocks hit `hit` from `v` coming along `dir` for `damage`: the guard
 * sound and spark, the guard action (0x10, or 100 for a guard break), the push, and the hit
 * stop (the animation slowed by the damage). 0 for a guard break. */
int func_00153230(Unit *u, Unit *v, u8 *hit, float *dir, int damage, int keep_dir,
                  int no_action)
{
    HitRec *h = (HitRec *)hit;
    int ret = 1, special, snd;
    u16 action;
    UnitMove *m = MOVE(u);
    float got;

    flat_normalise(dir);
    if (keep_dir == 0)
        m->yaw = func_00136E00(dir[0], dir[2]);
    if (U32(PS2_PTR(m->act), 0x18) & 0x8000000) {
        func_0027A080(500.0f, u + 0x90, 2, 0x10);
        if (no_action == 0)
            func_00156AF0(u, 0x5D);
    } else {
        special = v != 0 ? func_00272ED0(u, v) : 0;
        if ((h->flags & 0x8000000) && !is_protected(u)) {
            u32 f;

            action = 100;
            f = func_0016C040(u) != 0 ? 0x200 : 0;
            func_001C7FC0((g_70000D60 = 1, 6), PS2_ADDR(u + 0x90), PS2_ADDR(dir), f);
            snd = (h->flags & 0x40000000) ? 0 : 3;
            ret = 0;
        } else {
            action = 0x10;
            snd = 2;
        }
        func_0027A080(500.0f, u + 0x90, snd, 0x10);
        if (no_action == 0)
            func_00156AF0(u, action);
        BIT(u, 0x19D, 1) = 1;
        v4_scale(m->push, dir, -1.0f);
        m->push_speed = (float)(s8)hit[7];
        if (special != 0) {
            F32(m, 0x54) = 1.5f;
        } else {
            int len = S32(act_motion(u, PS2_PTR(m->act)), 8);

            F32(m, 0x54) = (float)len / (float)(len + (short)NOT_ABOVE((short)damage / 2, 10) / 2);
        }
    }
    if (func_00273770(u, damage, &got) != 0)
        func_0016C180(got, u);
    if (U8(DESC(u), 0x1C) == ':')
        S16(u, 0x1B8) = S16(u, 0x1B8) - damage;
    return ret;
}

/* Knocked back along `dir` by hit `hit` (action record `act`). */
#define unit_knock(u, hit, act, dir)                    \
    do {                                                \
        UnitMove *mv_ = MOVE(u);                        \
                                                        \
        flat_normalise(dir);                            \
        v4_scale(mv_->push, dir, -1.0f);                \
        if (U32(act, 0x18) & 0x20) {                    \
            mv_->push_speed = (float)(s8)(hit)[10];     \
            if ((s8)(hit)[0xB] != 0) {                  \
                F32(u, 0x224) = (float)(s8)(hit)[0xB];  \
                BIT(u, 0x27C, 1) = 1;                   \
            }                                           \
        } else {                                        \
            mv_->push_speed = 12.0f;                    \
            F32(u, 0x224) = 10.0f;                      \
            BIT(u, 0x27C, 1) = 1;                       \
        }                                               \
    } while (0)

/* 0x00153610, 0x380 bytes, matching. Knocked off (reaction 0x2C + `base`): on foot at once; on a mount
 * (+0x288) only when the attacker's hit (`other`, +0xB8) unseats riders or the mount is spent,
 * else reaction 0x5E (or, with `quiet`, a timer and *out = 1). 1 when knocked off. */
int func_00153610(Unit *u, u8 *hit, u32 base, float *dir, u8 *other, int quiet, int *out)
{
    UnitMove *m = MOVE(u);
    int id = U16(hit, 0xC);
    u8 *act = PTR(DESC(u), 8) + id * 0x20;

    if ((U32(ACT(u), 0x18) & 0x8000000) == 0) {
        func_00156AF0(u, (base & 0xFF) + 0x2C);
        unit_knock(u, hit, act, dir);
        return 1;
    } else {
        Unit *mount = PTR(u, 0x288);
        u8 *rec = OFFICER(mount);
        UnitMove *mm;
        u16 live;

        if (U32(other, 0xB8) & 0x800)
            live = 1;
        else if (rec != 0)
            live = U16(rec, 0x82);
        if ((U32(other, 0xB8) & 2) || live == 0) {
            mm = MOVE(mount);
            if (U32(other, 0xB8) & 0x800) {
                func_00156AF0(mount, (RANDOM() & 1) + 0x18);
                func_001CCFA0(mount);
            } else {
                if ((U32(PS2_PTR(mm->act), 0x18) & 0x40020) == 0)
                    func_00156AF0(mount, 8);
            }
            func_00156AF0(u, (base & 0xFF) + 0x2C);
            unit_knock(u, hit, act, dir);
            return 1;
        }
        if (quiet != 0) {
            F32(m, 0x64) = 5.0f;
            *out = 1;
        } else {
            func_00156AF0(u, (base & 0xFF) + 0x5E);
        }
        return 0;
    }
}

extern u8 g_00574DE0[][0x630];           /* the units (0x630 bytes each); the players' bodyguards from 0x89 */
extern u8 g_005B7120[];                  /* the description used once a unit's guard is broken */

void func_0015EA30(Unit *u, Unit *v, u8 *hit, short damage, int charged, int special, int quiet);

/* Pushed back along `dir` (flattened and normalised in place), at the hit's speed (+8). */
#define unit_push(u, hit, dir)                          \
    do {                                                \
        UnitMove *mv_ = MOVE(u);                        \
                                                        \
        flat_normalise(dir);                            \
        v4_scale(mv_->push, dir, -1.0f);                \
        mv_->push_speed = (float)(s8)(hit)[8];          \
    } while (0)

/* Reaction `a`, or the lighter one of the officers with flag +0xAB. */
static inline u16 officer_reaction(Unit *u, u16 a)
{
    if (g_00669DB8[0] == 4)
        return a;
    if (U8(OFFICER(u), 0xAB) > 0) {
        if (a == 0x22)
            return 0x13;
        if (a == 0x23)
            return 0x14;
    }
    return a;
}

/* The usual flinch: pushed back, the hit's reaction (+0xC, +1 from behind, some swapped for
 * officers with flag +0xAB, some varied at random), the lift (+9) and the hit stop by damage. */
static inline void unit_flinch(Unit *u, u8 *hit, float *dir, int back, short damage)
{
    u16 a, b;

    unit_push(u, hit, dir);
    a = U16(hit, 0xC);
    b = a + back;
    if (g_00669DB8[0] != 4 && U8(OFFICER(u), 0xAB) != 0) {
        if (b == 0x22)
            b = 0x13;
        else if (b == 0x23)
            b = 0x14;
    }
    if (b == a) {
        if (a == 0x1A) {
            if (RANDOM() % 100 < 0x32)
                b = 0x7C;
        } else if (a == 0x20) {
            u32 r = RANDOM() % 100;

            if (r < 0x21)
                b = 0x7E;
            else if (r < 0x42)
                b = 0x90;
        } else if (a == 0x92 && RANDOM() % 100 < 0x32) {
            b = 0x94;
        }
    }
    func_00156AF0(u, b);
    if ((s8)hit[9] != 0 && (U32(ACT(u), 0x18) & 0x20)) {
        F32(u, 0x224) = (float)(s8)hit[9];
        BIT(u, 0x27C, 1) = 1;
    }
    if ((U32(ACT(u), 0x18) & 0x8000420) == 0) {
        u8 *r = unit_motion(u);
        int k = damage / 2;

        if (k > 0x19)
            k = 0x19;
        F32(u, 0x234) = (float)S32(r, 8) / (float)(S32(r, 8) + (short)k);
    }
}

/* 0x00153990, 0x114 bytes, matching. Whether `v`'s charged attack (+0x17E = 2, level +0x17F) stuns `u`:
 * a chance of level x 33% (x 16% against officers with special flags). */
int func_00153990(Unit *u, Unit *v, u8 *rec)
{
    u8 *act = ACT(u);
    u32 chance;

    if (v == 0)
        return 0;
    if (U8(v, 0x17E) != 2)
        return 0;
    if (U32(act, 0x18) & 0x8040020)
        return 0;
    if (U32(rec, 0xB8) & 0x26C)
        chance = U8(v, 0x17F) * 100 / 6;
    else
        chance = U8(v, 0x17F) * 100 / 3;
    if (((RANDOM() & 0xFFFF) % 100) < chance)
        return 1;
    return 0;
}

/* 0x00153AB0, 0x78 bytes, matching. Only pushed back (while stunned). */
void func_00153AB0(Unit *u, u8 *hit, float *dir)
{
    unit_push(u, hit, dir);
}

/* 0x00153B30, 0x104 bytes, matching. Stunned by `v` (action 0x13) for its level x 60 frames. */
void func_00153B30(Unit *u, Unit *v, u8 *hit, float *dir)
{
    unit_push(u, hit, dir);
    func_00156AF0(u, 0x13);
    S16(u, 0x15C) = 0;
    U16(u, 0x172) = U8(v, 0x17F) * 0x3C;
    U16(u, 0x174) = U8(v, 0x17F) * 0x3C;
    if (U8(v, 0x17F) > 2)
        func_00253300(0x10, u);
    else
        func_00253300(0xF, u);
}

/* 0x00153C40, 0x160 bytes, matching. Hit in the air: the hit's air reaction (+0xE, swapped as above),
 * speed +0xA, lift +0xB. */
void func_00153C40(Unit *u, u8 *hit, float *dir, u16 base)
{
    UnitMove *m = MOVE(u);

    flat_normalise(dir);
    v4_scale(m->push, dir, -1.0f);
    m->push_speed = (float)(s8)hit[10];
    func_00156AF0(u, officer_reaction(u, U16(hit, 0xE) + (base & 0xFF)));
    if ((s8)hit[0xB] != 0) {
        F32(u, 0x224) = (float)(s8)hit[0xB];
        BIT(u, 0x27C, 1) = 1;
    }
}

/* 0x00153DA0, 0xA4 bytes, matching. Whether a weapon kind ':' unit's guard breaks: when it has none left,
 * or its officer is below a quarter of its life (+0x82 / +0x80), unless `v` is in a special
 * state. */
int func_00153DA0(Unit *u, Unit *v, u8 *rec)
{
    if (U8(DESC(u), 0x1C) != ':')
        return 0;
    if (v != 0 && BIT(v, 0x19C, 1))
        return 1;
    if (S16(u, 0x1B8) < 1)
        return 1;
    return 0.25f >= (float)S16(rec, 0x82) / (float)S16(rec, 0x80);
}

/* 0x00153E50, 0x12E8 bytes. Takes hit `hit` from `v` along `dir` for `damage`: guard break
 * (the unit's description changes), stun, the reaction by the unit's state (on a mount, in the
 * air, knocked down, special officers...), the hit stop, the players' effect timers, then the
 * damage itself (func_0015EA30). The mount's result when riding. */
int func_00153E50(Unit *u, Unit *v, u8 *hit, int unused, float *dir, short damage, int quiet)
{
    int stunned = 0, ret = 0, broke = 0, back;
    u8 *act = ACT(u);
    u8 *rec = OFFICER(u);
    u32 f;

    back = !(F32(u, 0x70) * dir[0] + F32(u, 0x74) * dir[1] + F32(u, 0x78) * dir[2]
             + F32(u, 0x7C) * dir[3] > 0.0f);
    if (U32(rec, 0xB8) & 2)
        S16(u, 0x172) = 0;
    if (U32(hit, 0x2C) & 0x400)
        S16(u, 0x172) = 0;
    if (U16(hit, 0x1C) & 8)
        func_00245360(PS2_ADDR(u), PS2_ADDR(hit));
    if (BIT(u, 0x19D, 3))
        BIT(u, 0x19D, 3) = 0;
    if (func_00153DA0(u, v, rec) != 0) {
        int k;

        broke = 1;
        PTR_SET(u, 0x110, g_005B7120);
        BIT(u, 0x19D, 0) = 0;
        for (k = 0; k < 4; k++) {
            if (U8(u, 0x2DC + k * 0x70) & 1)
                func_0016E910(u + 0x290 + k * 0x70);
        }
        U8(u, 0x158) = 0x6C;
        func_00164B40(u, 0);
        if (S32(u, 0x11C) != 0) {
            float pos[4];

            func_0016A0D0(u, pos, 0x15);
            g_70000D60 = 1;
            func_001C7F30(8, pos, dir, 0);
        }
    }
    if ((u32)(S32(u, 0x118) - 0x3D) < 3) {
        func_002A6D20(PLAYER(u), 0x229);
        return 0;
    }
    if (PTR(u, 0x288) == 0) {
        if (S16(u, 0x172) != 0) {
            func_00153AB0(u, hit, dir);
            f = U32(hit, 0x28);
            goto tail;
        }
        if ((U32(rec, 0xB8) & 2) == 0 && func_00153990(u, v, rec) != 0) {
            func_00153B30(u, v, hit, dir);
        } else if ((U32(hit, 0x2C) & 0x400) == 0) {
            u32 af = U32(act, 0x18), f2 = U32(hit, 0x2C);

            if ((af & 0x60) == 0 && broke) {
                func_00151D60(u);
            } else if (BIT(u, 0x19C, 5)) {
                func_00152250(u, (u16 *)act, hit, U32(rec, 0xB8) & 2, back);
            } else if ((U32(rec, 0xB8) & 2) == 0) {
                if (quiet == 0) {
                    if ((af & 0x20) == 0) {
                        if ((af & 0x40000) == 0) {
                            if ((af & 0x40) == 0 || (f2 & 2) == 0) {
                                unit_flinch(u, hit, dir, back, damage);
                            } else {
                                func_00152190(u, act, hit);
                                S16(u, 0x190) = 10;
                            }
                        } else if ((U32(PTR(DESC(u), 8) + U16(hit, 0xC) * 0x20, 0x18) & 0x400)
                                   == 0) {
                            int i;

                            flat_normalise(dir);
                            for (i = 0; i < 4; i++)
                                F32(u, 0x1F0 + i * 4) = dir[i] * -1.0f;
                            F32(u, 0x22C) = 3.0f;
                            func_00156AF0(u, back + 0x2C);
                            F32(u, 0x224) = 10.0f;
                            BIT(u, 0x27C, 1) = 1;
                        } else {
                            unit_flinch(u, hit, dir, back, damage);
                        }
                    } else {
                        func_00153C40(u, hit, dir, back);
                    }
                } else {
                    F32(u, 0x244) = 5.0f;
                    stunned = 1;
                }
            } else if ((af & 0x20) == 0) {
                if ((af & 0x40) == 0 || (f2 & 2) == 0)
                    func_00151EB0(u, hit, back, dir);
                else
                    func_00152190(u, act, hit);
            } else {
                func_00153C40(u, hit, dir, back);
            }
        } else if ((U32(act, 0x18) & 0x20) == 0) {
            unit_flinch(u, hit, dir, back, damage);
        } else {
            func_00153C40(u, hit, dir, back);
        }
    } else {
        ret = func_00153610(u, hit, back, dir, rec, quiet, &stunned);
    }
    f = U32(hit, 0x28);
tail:
    if ((f & 0x10000) && (U32(ACT(u), 0x18) & 0x8000420) == 0 && stunned == 0 && hit[0x15] != 0)
        F32(u, 0x234) = (float)U32(unit_motion(u), 8) / (float)hit[0x15];
    if (PLAYER(u) < 2 && stunned == 0) {
        int k;

        for (k = 0; k < 3; k++) {
            u8 *e = g_00574DE0[k + PLAYER(u) * 3 + 0x89];

            if (e != 0 && BIT(e, 0x198, 1) && U8(e, 0x15A) != 2 && U8(e, 0x15A) != 3
                && 30.0f < F32(e, 0x160)) {
                F32(e, 0x160) = 30.0f;
                break;
            }
        }
    }
    if ((s8)U8(u, 0x19C) >= 0) {
        int charged = (U8(u, 0x19F) & 0x10) != 0;

        func_0015EA30(u, v, hit, damage, charged ? -1 : 0, (U32(rec, 0xB8) & 2) != 0 && !charged,
                      quiet);
        BIT(u, 0x19F, 4) = 0;
    }
    return ret;
}

#ifdef SW2E_PC
extern ps2ptr g_0045D2FC_a;                   /* (small data) the effects' resources */
#define g_0045D2FC ((u8 *)PS2_PTR(g_0045D2FC_a))
#define g_0045D2FC_SET(v) (g_0045D2FC_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2FC;
#define g_0045D2FC_a (*(ps2ptr *)&g_0045D2FC)
#define g_0045D2FC_SET(v) (g_0045D2FC = (v))
#endif

void func_001D0970(Unit *u);


/* 0x00155140, 0x118 bytes, matching. Grabs `v` with hit `hit`: the follow-up action, facing `target`
 * (+0x1D0), and the hold (+0x280 / +0x284, the hit's two bytes for the held one). */
void func_00155140(Unit *u, Unit *v, u8 *hit, const float *target)
{
    float d[4];
    UnitMove *m = MOVE(u);
    u8 *w = DESC(u);
    u32 cur = U16(ACT(u), 0);
    u16 a = cur;
    int i;
    u8 *r = PTR(w, 0xC);
    int n = S32(PTR(w, 4), 0xC);

    for (i = 0; i < n; i++, r += 0x30) {
        if (U16(r, 0x26) == cur) {
            a = U16(r, 2);
            break;
        }
    }
    v4_sub(d, target, u + 0x90);
    d[1] = 0.0f;
    d[3] = 0.0f;
    v4_normal(u + 0x1D0, d);
    func_00156AF0(u, a);
    func_001649C0(u);
    func_001649C0(v);
    PTR_SET(m, 0xA0, v);
    PTR_SET(v, 0x284, u);
    *(s8 *)(v + 0x275) = *(s8 *)&hit[8];
    *(s8 *)(v + 0x276) = *(s8 *)&hit[9];
}

/* 0x00155260, 0xAC bytes, matching. Thrown along `v` (the hit's speed +8, lift +9, reaction +0x10). */
void func_00155260(Unit *u, u8 *hit, const u32 *v)
{
    UnitMove *m = MOVE(u);

    BIT(u, 0x27C, 0) = 1;
    v4_copy(m->push, v);
    m->push_speed = (float)(s8)hit[8];
    v4_copy(u + 0x1D0, m->push);
    func_00156AF0(u, U16(hit, 0x10));
    if ((s8)hit[9] != 0) {
        F32(u, 0x224) = (float)(s8)hit[9];
        BIT(u, 0x27C, 1) = 1;
    }
}

/* 0x00155310, 0x48 bytes, matching. Moves forward (+0x70) at `speed` for `dt`. */
int func_00155310(float dt, float speed, Unit *u)
{
    float d[4];

    F32(u, 0x228) = speed * dt;
    v4_scale(d, u + 0x70, speed * dt);
    v4_add(u + 0x40, u + 0x40, d);
    return 0;
}

/* The jump speed: 14 in mode 4, else the officer's (+0x94), a quarter of it (three quarters
 * close by) in the special state (+0xE8). */
#define unit_jump_speed(u, m)                                           \
    do {                                                                \
        float s_;                                                       \
                                                                        \
        if (g_00669DB8[0] == 4) {                                       \
            s_ = 14.0f;                                                 \
        } else {                                                        \
            u8 *rec_, *st_;                                             \
            rec_ = OFFICER(u);                                          \
            rec_ += 0x80;                                               \
            st_ = (u) + 0xD0;                                           \
            if (((FlagBits *)((u) + 0xE8))->f1 == 1) {                  \
                if (v_distxz2(st_ + 0x20, VEC_ZERO) < 100.0f)           \
                    s_ = 0.75f * F32(rec_, 0x14);                       \
                else                                                    \
                    s_ = 0.25f * F32(rec_, 0x14);                       \
            } else {                                                    \
                s_ = F32(rec_, 0x14);                                   \
            }                                                           \
        }                                                               \
        (m)->fall = s_;                                                 \
    } while (0)

/* Gravity `g` for `dt` on the fall speed, at most 30; whether it falls fast (25). */
static inline int unit_fall(UnitMove *m, float g, float dt)
{
    m->fall = (m->fall + 0.0f) - g * dt;
    if (!(-25.0f <= m->fall)) {
        m->fall = m->fall > -30.0f ? m->fall : -30.0f;
        return 1;
    }
    return 0;
}

/* Record `i` of the projectile kinds (0x48 bytes each from +0x10). */
static inline u8 *projectile_kind(int i)
{
    u8 *k = g_0045D2FC;

    k += 0x10;
    return k + i * 0x48;
}

typedef struct { u8 pad000[0x16C]; SW2E_PFIELD(u8 *) trail; } Dust;        /* the effect of its landing */

/* 0x00155360, 0x614 bytes, matching. Gravity for `dt` (`g`): starts a jump in the jumping actions, falls
 * (at most 30), and lands on the ground (+0xE0): the landing reaction, its dust and the mount's
 * effect. Whether it landed. */
int func_00155360(float dt, float g, Unit *u)
{
    float ground = 0.0f, saved, below[4];
    UnitMove *m = MOVE(u);
    int fast, landing;
    Dust *d = (Dust *)u;

    if (S32(u, 0x118) < 0x3C && U16(PS2_PTR(m->act), 0) == 0xB) {
        if (U32(u, 0x13C) & 0x100000)
            unit_jump_speed(u, m);
    } else if (S32(u, 0x118) == 0x3C && U16(PS2_PTR(m->act), 0) == 0xF) {
        if (U32(u, 0x13C) & 0x10000)
            unit_jump_speed(u, m);
    }
    if (g_00669DB8[0] == 4) {
        saved = F32(u, 0x44);
        F32(u, 0x44) = (float)S16(m, 0x7A);
    }
    F32(u, 0x44) = (F32(u, 0x44) + 0.0f) - m->fall * dt;
    fast = unit_fall(m, g, dt);
    v4_add(below, u + 0x40, u + 0x80);
    if (g_00669DB8[0] != 4)
        ground = F32(u, 0xE0);
    landing = m->fall < -0.0001f;
    if (landing) {
        landing = 1;
        if (F32(u, 0x44) <= ground + 0.0001f)
            landing = 0;
    }
    if (g_00669DB8[0] == 4) {
        S16(m, 0x7A) = (short)(int)F32(u, 0x44);
        F32(u, 0x44) = saved;
    }
    if (landing) {
        int hard = 0;
        u32 f = U32(PS2_PTR(m->act), 0x18) & 0x800;

        if (*(volatile u32 *)g_00669DB8 != 4)
            F32(u, 0x44) = ground;
        if (U32(PS2_PTR(m->act), 0x18) & 0x40) {
            m->fall = 0.0f;
            m->speed = 0.0f;
            m->bits.f1 = 0;
            if (U8(u, 0x181) == 0)
                func_001D0B20(u);
        } else if (fast) {
            hard = 1;
            func_00150E10(u);
            if (U8(u, 0x181) == 0)
                func_001D0970(u);
        } else {
            hard = 1;
            func_00150C50(u);
            if (U8(u, 0x181) == 0)
                func_001D0970(u);
        }
        if (f && hard && d->trail != 0) {
            u8 *kind = projectile_kind(0x15);
            float pos[4];

            if (S32(u, 0x11C) != 0)
                v4_copy(pos, u + 0x90);
            else
                v4_copy(pos, u + 0x40);
            func_001ACA70(func_00177ED0(), kind, pos, (float *)(u + 0x70), SW2E_PGET(u8 *, d->trail));
            d->trail = 0;
        }
        if (S32(u, 0x118) == 0x3C && S32(u, 0x11C) != 0 && !m->bits.f7) {
            u8 *rider = PTR(u, 0x28C);

            if (rider != 0) {
                u8 *list, *kind = projectile_kind(0x14);
                float *node, p[4];

                list = func_00177ED0();

                node = func_0016A170(u, 0x11);
                m4_apply(p, node, PS2_PTR(0x70000030));
                func_001ACA70(list, kind, p, (float *)(u + 0x70), rider);
            }
        }
        m->bits.f7 = 0;
        return 1;
    }
    return 0;
}

/* 0x00155980, 0x100 bytes, matching. Moves for `dt`: along +0x200 at the speed +0x228, plus the
 * velocity +0x1E0. */
int func_00155980(float dt, Unit *u)
{
    UnitMove *m = MOVE(u);
    float v[4], d[4];

    if (F32(u, 0x228) > 0.0001f) {
        v4_scale(v, m->run, F32(u, 0x228) * dt);
    } else {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
    }
    if (v_distxz2(m->walk, VEC_ZERO) > 0.0001f) {
        v4_scale(d, m->walk, dt);
        v4_add(v, v, d);
    }
    v4_add(u + 0x40, u + 0x40, v);
    return 1;
}

/* 0x00155A80, 0x98 bytes, matching. The push (+0x1F0 at +0x22C) for `dt`, halved each frame on the
 * ground. */
int func_00155A80(float dt, Unit *u)
{
    UnitMove *m = MOVE(u);
    float d[4];

    if (F32(u, 0x22C) < 0.0001f)
        return 1;
    v4_scale(d, m->push, F32(u, 0x22C) * dt);
    v4_add(u + 0x40, u + 0x40, d);
    if ((U32(PTR(m, 0x30), 0x18) & 0x20) == 0)
        m->push_speed = m->push_speed * 0.5f;
    return 1;
}

/* A direction normalised and scaled to 120 units. */
/* The angle opposite to `a`. */
static inline float half_turn(float a)
{
    a += PI;
    if (a > PI)
        a -= TWO_PI;
    return a;
}

#define at_120(d)                                       \
    do {                                                \
        v4_normal(d, d);                                \
        v4_scale(d, d, 120.0f);                         \
    } while (0)

/* Faces the other way from `d`. */
#define face_away(m, d)                                 \
    do {                                                \
        (m)->yaw = angle_xz((d)[0], (d)[2]);            \
        (m)->yaw = half_turn((m)->yaw);                 \
        (m)->bits.f0 = 1;                               \
    } while (0)

/* 0x00155B20, 0x284 bytes, matching. Held 120 units from the one holding it (+0x280; or held by +0x284,
 * from its hand +0xA0 when +0x188 is set), facing it. */
int func_00155B20(Unit *u)
{
    UnitMove *m = MOVE(u);
    float d[4];

    if (PTR(u, 0x280) != 0) {
        Unit *h = PTR(u, 0x280);

        v4_sub(d, u + 0x40, h + 0x40);
        at_120(d);
        v4_add(u + 0x40, h + 0x40, d);
        face_away(m, d);
    } else {
        Unit *h = PTR(m, 0xA4);

        if (h != 0) {
            if (U16(h, 0x188) > 0)
                v4_sub(d, u + 0x40, h + 0xA0);
            else
                v4_sub(d, u + 0x40, h + 0x40);
            at_120(d);
            if (U16(h, 0x188) > 0)
                v4_add(u + 0x40, h + 0xA0, d);
            else
                v4_sub(d, u + 0x40, h + 0x40);
            face_away(m, d);
        }
    }
    return 1;
}

/* 0x00155DB0, 0x9C bytes, matching. Throws the unit it holds with hit `hit`, then lets go. */
void func_00155DB0(Unit *u, u8 *hit)
{
    Unit *h = PTR(u, 0x280);
    Unit *s = u + 0x1E0;                 /* (the original reads the held unit again from here) */

    if (h == 0 || PTR(h, 0x284) != u) {
        func_0016BD30(u);
    } else {
        func_001CD060(h, u, hit, (float *)(u + 0x70), u + 0x90, 0, 0, 0, 0, 0);
        func_00155260(PTR(s, 0xA0), hit, (u32 *)(u + 0x70));
        func_0016BD30(u);
    }
}

/* 0x00155E50, 0xA0 bytes, matching. Gets off what it carries (+0x288): placed at its seat, falling, and
 * the carried one's positions kept at +0xA0 / +0xB0. */
void func_00155E50(Unit *u)
{
    Unit *v = func_0016BE40(u);

    func_001CF2A0(u, v, U32(ACT(u), 0x18) & 0x800);
    if (S32(v, 0x11C) != 0) {
        v4_copy(u + 0x40, u + 0x90);
        F32(u, 0x44) = F32(u, 0x44) + F32(PTR(u, 0x114), 0x80);
        F32(u, 0x224) = -5.0f;
    }
    v4_copy(u + 0xB0, v + 0x90);
    v4_copy(u + 0xA0, v + 0x40);
}

/* 0x00155EF0, 0x80 bytes, matching. Speeds up by `dt` (at most 12) while a direction is held. */
void func_00155EF0(float dt, Unit *u)
{
    float *m = (float *)((u8 *)u + 0x1E0);
    u32 f = U32(u, 0x13C);

    if ((f & 0x4000000) || (f & 0x8000000) || (f & 0x10000000) || (f & 0x20000000)) {
        float s = m[0x12] + dt;

        m[0x12] = s;
        m[0x12] = (s > 12.0f) ? 12.0f : s;
    }
}

/* 0x00155F70, 0x54 bytes, matching. The motion's root movement (+0x80 times +0x60) applied in x and z,
 * then cleared; the movement in *out. */
void func_00155F70(Unit *u, float *out)
{
    v4_scale(out, u + 0x80, F32(u, 0x60));
    F32(u, 0x40) = F32(u, 0x40) + out[0];
    F32(u, 0x48) = F32(u, 0x48) + out[2];
    v4_copy(u + 0x80, VEC_ZERO);
}

/* 0x00155FD0, 0x98 bytes, matching. The frame count of a motion pair (+0x30, +0x34): +0x44 for the jump's
 * (0xB / 0xC, mounted 0xF / 0x10), else the first motion's (+6). */
float func_00155FD0(Unit *u, u8 *m)
{
    if (S32(u, 0x118) < 0x3C) {
        if (U16(PTR(m, 0x34), 0) == 0xB && U16(PTR(m, 0x30), 0) == 0xC)
            return F32(m, 0x44);
    } else if (S32(u, 0x118) == 0x3C && U16(PTR(m, 0x34), 0) == 0xF
               && U16(PTR(m, 0x30), 0) == 0x10) {
        return F32(m, 0x44);
    }
    return (float)S16(PTR(m, 0x30), 6);
}

extern u8 g_00669E2A[][0x48];            /* per player: the controller's vibration level? */

float func_00136E18(float x, float y);   /* fmodf */
void func_001589B0(Unit *u, u8 kind, u8 slot);

/* Saves the pose of a model object's nodes for a transition (see model.c, func_0014E380). */
typedef struct {             /* the transition of an actor (+0x210) */
    float left, length;
    SW2E_PFIELD(float *) pose;           /* +8 the pose it starts from (0x20 bytes per node) */
    u8 b0C, from_air, special;           /* +0xD, +0xE */
} Transition;

/* `x` in (-pi, pi]. */
#define ANGLE_MOD(out, x)                                               \
    (out = PI < F(x) ? F(x) - TWO_PI : -PI >= F(x) ? TWO_PI + F(x) : F(x))
#define F(x) func_00136E18(x, TWO_PI)

/* The model shown by an actor (+0x1E8, or +0x1EC when flagged). */
static inline u8 *actor_model(u8 *actor)
{
    return BIT(actor, 0x20C, 1) ? PTR(actor, 0x1EC) : PTR(actor, 0x1E8);
}

/* Saves the pose of nodes `n` (0x70 bytes each) in `s`. */
#define SAVE_POSE(n, s, count)                          \
    for (i = 0; i < (count); i++) {                     \
        v4_copy(s + 4, n);                              \
        ANGLE_MOD(s[0], n[4]);                        \
        ANGLE_MOD(s[1], n[5]);                        \
        ANGLE_MOD(s[2], n[6]);                        \
        n += 0x1C;                                      \
        s += 8;                                         \
    }

typedef struct { u8 pad00[0x44]; SW2E_PFIELD(u8 *) actor; } ExtraSlot;       /* +0x290, +0x300 */
typedef struct { u8 pad000[0x11C]; SW2E_PFIELD(u8 *) actor; } ActorUnit;

/* The transition of an extra motion slot, as long as the actor's. */
static inline void slot_transition(ExtraSlot *slot, Transition *of)
{
    int i;
    u8 count;
    Transition *t;
    u8 *a;
    float *s;
    float *n;

    a = (u8 *)slot;
    a = SW2E_PGET(u8 *, ((ExtraSlot *)a)->actor);
    s = PS2_LOADP(float *, a + 0x218);
    n = PS2_LOADP(float *, a + 0x208);
    t = (Transition *)(a + 0x210);
    t->left = t->length = of->length;
    t->from_air = 0;
    t->special = 1;
    count = actor_model(a)[0x29];
    SAVE_POSE(n, s, count)
}

void func_00156070(Unit *u);

/* 0x00156070, 0x6B0 bytes. Starts a transition to the new action: the length from the motion
 * pair, the pose saved (the root at its height only), and the same for the two extra motion
 * slots (+0x290 + 0x44 / +0x300 + 0x44) when the action uses them. */
void func_00156070(Unit *u)
{
    UnitMove *m;
    float *first;
    ActorUnit *w;
    u8 *a;
    u32 i;
    u8 count;
    float *s;
    float *n;
    Transition *t;

    m = MOVE(u);
    w = (ActorUnit *)u;
    a = SW2E_PGET(u8 *, w->actor);
    n = PS2_LOADP(float *, a + 0x208);
    s = PS2_LOADP(float *, a + 0x218);
    t = (Transition *)(a + 0x210);
    if (n == 0)
        return;
    t->left = t->length = func_00155FD0(u, (u8 *)m);
    t->from_air = (U32(PTR(m, 0x34), 0x18) & 0x40000000) != 0;
    if (g_00669DB8[0] == 4)
        t->from_air = 0;
    t->special = (U32(PS2_PTR(m->act), 0x18) & 0x8000000) != 0;
    a = SW2E_PGET(u8 *, w->actor);
    count = actor_model(a)[0x29];
    SAVE_POSE(n, s, count)
    n = PS2_LOADP(float *, SW2E_PGET(u8 *, w->actor) + 0x208);
    first = SW2E_PGET(float *, t->pose);
    first[4] = 0.0f;
    first[5] = n[1];
    first[6] = 0.0f;
    first[7] = 1.0f;
    if (U16(PS2_PTR(m->act), 0xA) != 0xFFFF && BIT(u, 0x2DC, 2))
        slot_transition((ExtraSlot *)(u + 0x290), t);
    if (U16(PS2_PTR(m->act), 8) != 0xFFFF && BIT(u, 0x34C, 2))
        slot_transition((ExtraSlot *)(u + 0x300), t);
}

/* 0x00156720, 0x3D0 bytes, matching. After an action change: the lift kept or dropped by the hits'
 * flags, entering / leaving the air and the 0x200000 states, the players' looping sound for the
 * actions 0x6D-0x6E, the nodes to rebuild, the hit's messages and effect timers. */
#pragma push
#pragma opt_strength_reduction off
void func_00156720(Unit *u)
{
    struct UnitV {
        u8 pad0[0x11C];
        ps2ptr rider;        /* +0x11C */
        u8 pad120[8];
        int loop_se;         /* +0x128 */
        u8 pad12C[0x22];
        u8 player;           /* +0x14E */
        u8 pad14F[8];
        u8 f157;             /* +0x157 */
        u8 pad158[0x3C];
        short f194;          /* +0x194 */
        u8 f196;             /* +0x196 */
    };
    struct ActV {
        u16 id;
        u8 pad2[0x12];
        ps2ptr hit;          /* +0x14 */
        u32 flags;           /* +0x18 */
        u32 flags2;          /* +0x1C */
    };
    struct HitV {
        u8 pad0[0x1C];
        u16 f1C;             /* +0x1C */
        u8 pad1E[0xA];
        u32 f28;             /* +0x28 */
        u32 f2C;             /* +0x2C */
    };
    struct MoveV { u8 pad[0x44]; float lift; u8 pad48[4]; float speed; };
    struct ActV *prev = (void *)PTR(u, 0x214);
    struct HitV *ph;
    struct MoveV *m = (void *)((u8 *)u + 0x1E0);
    struct ActV *act = (void *)ACT(u);
    struct HitV *hit = PS2_PTR(act->hit);
    struct UnitV *w = (void *)u;

    if (hit != 0 && (prev->flags & 0x20)) {
        if (hit->f28 & 1) {
            m->lift = 0.0f;
        } else if (hit->f28 & 0x80) {
            if (m->lift > 0.0f)
                m->lift = m->lift * 0.5f;
            else
                m->lift = 0.0f;
        }
    }
    ph = PS2_PTR(prev->hit);
    if (hit != 0 && ph != 0 && (ph->f28 & 0x80) && (hit->f28 & 1))
        m->lift = 0.0f;
    if ((prev->flags & 0x40) == 0 && (act->flags & 0x40)) {
        m->speed = 0.0f;
        func_001CE800(u);
    }
    if ((prev->flags & 0x200000) == 0 && (act->flags & 0x200000))
        func_001CE9A0(u);
    if ((prev->flags & 0x200000) && (act->flags & 0x200000) == 0)
        func_001CEA20(u);
    if (w->player < 2) {
        u8 *a;

        if (w->loop_se == -1) {
            if ((u32)(act->id - 0x6D) < 2) {
                int s = func_002A6910(0x23A, 0, u + 0x40);

                w->loop_se = s;
                if (s != 0x107)
                    func_002A5A60(s, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
            }
        } else if (act->id != 0x6D && act->id != 0x6E) {
            if (w->loop_se != 0x107)
                func_002A5B10(w->loop_se);
            w->loop_se = -1;
        }
        a = PS2_PTR(w->rider);
        if (a != 0) {
            if (prev != 0 && prev->hit != 0 && (((struct HitV *)PS2_PTR(prev->hit))->f1C & 1))
                func_001489F0(a, PTR(a, 0x1E8));
            if (prev != 0 && (prev->flags2 & 0x20000))
                func_001489F0(PS2_PTR(w->rider), PTR(PS2_PTR(w->rider), 0x1E8));
        }
    }
    if (hit != 0 && BIT(u, 0x19C, 7) == 0) {
        if ((hit->f2C & 0x1000000) && g_00669DB8[0] != 4)
            func_002A6D20(w->player, 0x239);
        if (w->player < 2) {
            if (hit->f2C & 0x40000000) {
                u32 k;

                for (k = 0; (int)k < 3; k++) {
                    u8 *e = g_00574DE0[k + (w->player * 3 + 0x89)];

                    if (e != 0 && BIT(e, 0x198, 1) == 0) {
                        func_001589B0(u, 2, k);
                        w->f196 = 1;
                        break;
                    }
                }
            }
            if (hit->f2C & 0x40) {
                w->f157 = 0;
                w->f194 = 0;
            }
        }
    }
    if ((act->flags & 0x800) == 0)
        BIT(u, 0x19F, 3) = 0;
    func_0029F3C0(u);
}
#pragma pop
/* 0x00156AF0, 0xD60 bytes. Starts action `id` (an index into the unit's description: ignored
 * when out of range, without motion, or a mounted action the weapon kind lacks): the root
 * movement settled, the previous action kept (+0x214), the speeds by the action's kind, getting
 * off or throwing, the turn the action makes (by the direction held or its flags), the model's
 * extra motion slots and the transition, and the action's state reset. */
void func_00156AF0(Unit *u, u16 id_arg)
{
    u8 tmp[16];
    u8 *d = DESC(u);
    u8 *act, *prev, *hit, *oldrec, *newrec;
    float turn = 0.0f;
    int keep = 0, i;
    short aid;
    u16 id = id_arg;

    for (i = 0; i < 16; i++)
        tmp[i] = 0;
    if (U32(PTR(d, 4), 8) <= id)
        return;
    act = PTR(d, 8) + id * 0x20;
    if (S16(act, 2) == -1)
        return;
    if ((U32(act, 0x1C) & 0x80000000) && BIT(g_005B5078[U8(d, 0x1C)], 0x54, 0) == 0)
        return;
    if (id != 0x55 && id != 0x56)
        func_00155F70(u, (float *)tmp);
    PTR_SET(u, 0x214, PTR(u, 0x210));
    oldrec = unit_motion(u);
    PTR_SET(u, 0x210, act);
    prev = PTR(u, 0x214);
    if (prev != 0 && (U32(prev, 0x18) & 0x800) && (U32(prev, 0x18) & 0x40) == 0 && id != 0x45)
        F32(u, 0x228) = F32(u, 0x22C);
    act = ACT(u);
    aid = S16(act, 0);
    hit = PTR(act, 0x14);
    if (aid == 0x34 || aid == 0x35) {
        F32(u, 0x224) = 5.0f;
        BIT(u, 0x27C, 1) = 1;
        F32(u, 0x228) = F32(u, 0x228) * 0.5f;
        F32(u, 0x22C) = F32(u, 0x22C) * 0.5f;
        if (PLAYER(u) < 2)
            func_0016CB60(u, g_00669E2A[PLAYER(u)][0], 1, 0xFF, 0xF);
    } else if (aid == 0x36 || aid == 0x37) {
        F32(u, 0x224) = 7.0f;
        BIT(u, 0x27C, 1) = 1;
        F32(u, 0x228) = F32(u, 0x228) * 0.75f;
        F32(u, 0x22C) = F32(u, 0x22C) * 0.75f;
        if (PLAYER(u) < 2)
            func_0016CB60(u, g_00669E2A[PLAYER(u)][0], 1, 0xFF, 0xF);
    }
    prev = PTR(u, 0x214);
    if (prev != 0 && (U32(act, 0x18) & 0x8000000) == 0 && (U32(prev, 0x18) & 0x8000000))
        func_00155E50(u);
    if (hit != 0 && (U32(hit, 0x2C) & 0x800) && PTR(u, 0x280) != 0)
        func_00155DB0(u, hit);
    if ((U32(act, 0x18) & 0x800) == 0)
        U32(u, 0x16C) = 0;
    newrec = unit_motion(u);
    if (((U32(PTR(u, 0x214), 0x18) & 0x40000000) && (U32(ACT(u), 0x18) & 0x20))
        || ((U32(PTR(u, 0x214), 0x18) & 0x40000) && (U32(ACT(u), 0x18) & 0x800)
            && (U32(ACT(u), 0x18) & 0x20))) {
        float y = F32(u, 0x94) - F32(newrec, 0x14);

        BIT(u, 0x27C, 1) = 1;
        for (i = 0; i < 4; i++)
            U32(u, 0x200 + i * 4) = U32(u, 0x1D0 + i * 4);
        if (g_00669DB8[0] != 4)
            F32(u, 0x44) = F32(u, 0xE0) < y ? F32(u, 0xE0) : y;
    }
    if (g_00669DB8[0] != 4) {
        short a = S16(ACT(u), 0);
        int turned = 0;

        if (a == 1 || a == 2 || a == 3 || a == 4) {
            float x = F32(u, 0x1D0), z = F32(u, 0x1D8);

            if (0.0001f < x * x + z * z && U8(u, 0x155) == 0) {
                turn = wrap_angle(vu0_angle(x, z) - F32(u, 0x54));
                turned = 1;
            }
        }
        if (!turned) {
            u32 f = U32(ACT(u), 0x18);

            if (f & 0x4000) {
                turn = PI;
                keep = U8(u, 0x155) == 1;
            } else if (f & 0x8000) {
                turn = -1.5707964f;
                keep = U8(u, 0x155) == 1;
            } else if (f & 0x10000) {
                turn = 1.5707964f;
                keep = U8(u, 0x155) == 1;
            } else {
                turn = 0.0f;
            }
        }
    }
    {
        float y = F32(u, 0x54) + turn;

        if (PI < y)
            y -= TWO_PI;
        else if (y <= -PI)
            y += TWO_PI;
        F32(u, 0x238) = y;
        F32(u, 0x54) = y;
        F32(u, 0x230) = 0.0f;
        if (S32(u, 0x118) == 0x3C)
            BIT(u, 0x27C, 0) = 0;
        else
            BIT(u, 0x27C, 0) = 1;
    }
    if (PTR(u, 0x11C) != 0 && U8(u, 0x155) == 0) {
        u8 *nodes = PTR(PTR(u, 0x11C), 0x208);
        float r = F32(nodes, 0x80) - turn;

        if (PI < r)
            r -= TWO_PI;
        else if (r <= -PI)
            r += TWO_PI;
        F32(nodes, 0x80) = r;
        nodes = PTR(PTR(u, 0x11C), 0x208);
        r = F32(nodes, 0x390) + turn;
        if (PI < r)
            r -= TWO_PI;
        else if (r <= -PI)
            r += TWO_PI;
        F32(nodes, 0x390) = r;
    }
    if (PTR(u, 0x11C) != 0) {
        if ((U32(ACT(u), 0x1C) & 0x2000000) == 0) {
            if (BIT(u, 0x19D, 0)) {
                for (i = 0; i < 4; i++) {
                    if (U8(u, 0x2DC + i * 0x70) & 1)
                        func_0016E910(u + 0x290 + i * 0x70);
                }
                func_00164B40(u, 0);
                BIT(u, 0x19D, 0) = 0;
            }
        } else if (BIT(u, 0x19D, 0) == 0) {
            for (i = 0; i < 4; i++) {
                if (U8(u, 0x2DC + i * 0x70) & 1)
                    func_0016E910(u + 0x290 + i * 0x70);
            }
            func_00164B40(u, 1);
            BIT(u, 0x19D, 0) = 1;
        }
        if (PTR(u, 0x214) != 0 && (U32(PTR(u, 0x214), 0x1C) & 0x10) && PTR(u, 0x11C) != 0)
            func_00148B60(PTR(u, 0x11C), 0xE, 0x15);
    }
    if (PTR(u, 0x11C) != 0) {
        u8 *a = PTR(u, 0x11C);

        if (0.0f < F32(a, 0x214)) {
            F32(a, 0x210) = 0.0f;
            F32(a, 0x214) = 0.0f;
            BIT(u, 0x27C, 5) = 0;
        }
        if (S16(ACT(u), 0xA) != -1 && BIT(u, 0x2DC, 2)) {
            u8 *b = PTR(u, 0x2D4);

            if (0.0f < F32(b, 0x214)) {
                F32(b, 0x210) = 0.0f;
                F32(b, 0x214) = 0.0f;
            }
        }
        if (S16(ACT(u), 8) != -1 && BIT(u, 0x34C, 2)) {
            u8 *b = PTR(u, 0x344);

            if (0.0f < F32(b, 0x214)) {
                F32(b, 0x210) = 0.0f;
                F32(b, 0x214) = 0.0f;
            }
        }
        if (!keep) {
            int blend = 0 < S16(ACT(u), 6);

            if (S16(PTR(u, 0x214), 4) == S16(ACT(u), 0) && (U32(PTR(u, 0x214), 0x18) & 0x80000))
                blend = 0;
            if (blend && oldrec != newrec)
                func_00156070(u);
        }
    }
    hit = PTR(ACT(u), 0x14);
    F32(u, 0x21C) = (float)(hit == 0 || (U32(hit, 0x28) & 0x800000) == 0 ? 0 : hit[5]);
    F32(u, 0x23C) = 0.0f;
    F32(u, 0x220) = 0.0f;
    F32(u, 0x234) = 1.0f;
    F32(u, 0x218) = 0.0f;
    {
        u8 b = U8(u, 0x27C);
        u8 was = (b >> 3 & 1) << 4;

        U8(u, 0x27C) = (b & 0xEF) | was;
        U8(u, 0x27C) = (b & 0xE7) | was;
    }
    S16(u, 0x278) = -1;
    BIT(u, 0x27C, 6) = 1;
    if ((U32(ACT(u), 0x18) & 0x800) == 0)
        BIT(u, 0x19F, 0) = 0;
    if ((U32(ACT(u), 0x18) & 0x8000000) == 0)
        BIT(u, 0x19F, 6) = 0;
    func_00150930(u);
    func_0016A1C0(u);
    func_00156720(u);
}

extern u8 g_00732644[][0x14];            /* per player: the struggle display */
extern u8 g_00732220[];                  /* (its object: the display entries from +0x424) */
extern float g_00424A58[];              /* two spread angles */
extern float g_00424A60[4];              /* four spread angles */
/* The original's vector type: the copies its initialisers make follow the members. */
typedef union {
    float f[4];
    struct { float x, y, z, w; } p;
    struct { float r, g, b, a; } c;
} __attribute__((aligned(16))) Vec4;

extern float g_00424D00[4];              /* the up vector */

/* The unit matrix from the scratchpad. */
static inline void scratch_unit(float m[4][4])
{
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i][k] = ((float *)PS2_PTR(0x70000000))[i * 4 + k];
}

/* m * v (column vectors). */
static inline void mat_vec(float out[4], float m[4][4], const float v[4])
{
    int k;

    for (k = 0; k < 4; k++)
        out[k] = m[0][k] * v[0] + m[1][k] * v[1] + m[2][k] * v[2] + m[3][k] * v[3];
}

/* 0x00157850, 0x74 bytes, matching. Whether the unit is on the right of its player's camera. */
static int func_00157850(Unit *u)
{
    float v[4];

    u8 *c = g_005B4BC0[PLAYER(u)];

    m4_apply(v, c, u + 0x90);
    return v[0] > 0.0f;
}

typedef struct {             /* an action's hit record */
    u8 pad0[5], start, last; /* +5, +6 the action's first and last frames */
    u8 pad7[0x13];
    u8 say, say_at;          /* +0x1A a voice and its frame (0xFF: none) */
    u16 w1C;
    u8 pad1E[4];
    short cancel;            /* +0x22 the first frame another action may start (0: any) */
    u8 pad24[4];
    u32 flags, flags2;       /* +0x28 */
} ActHit;
typedef struct {             /* an action (0x20 bytes) */
    u16 id, motion, next;    /* 0xFFFF as next: stay on the last frame */
    u16 w6, slot1, slot0;    /* +8, +0xA the motions of the extra slots (0xFFFF: none) */
    u8 text0, text0_at, text1, text1_at;     /* +0xC two messages and their frames (0xFF: none) */
    u8 pad10[4];
    SW2E_PFIELD(ActHit *) hit;       /* +0x14 */
    u32 flags18, flags;
} ActRec;
typedef struct { u8 pad0[8]; int length; } MotionHead;
typedef struct { SW2E_PFIELD(MotionHead *) m; u8 pad4[0x1C]; } MotionRec;
typedef struct { u8 pad0[8]; SW2E_PFIELD(ActRec *) acts; u8 padC[0x10]; u8 weapon; } UnitDesc;
typedef struct { SW2E_PFIELD(MotionRec *) all; u8 pad4[0x4C]; SW2E_PFIELD(MotionRec *) more; u8 pad54[0x7C]; } WeaponMotions;
typedef struct { float left, len; } BlendTime;
typedef struct { u8 pad0[0x210]; BlendTime blend; } BlendActor;
typedef struct {             /* an extra motion slot (0x70 bytes) */
    u8 pad0[0x44];
    SW2E_PFIELD(BlendActor *) actor;
    u8 pad48[4];
    Bits8 on;                /* +0x4C */
    u8 pad4D[0x13];
    SW2E_PFIELD(MotionRec *) rec;    /* +0x60 */
    float frame;
    u8 pad68[8];
} AnimSlot;
typedef struct {             /* a unit's action state (+0x1E0) */
    float walk[4];           /* its own speed */
    u8 pad10[0x20];
    SW2E_PFIELD(ActRec *) act;       /* +0x30 */
    u32 w34;
    SW2E_PFIELD(ActRec *) queued;    /* +0x38 */
    float frame;
    int loops;               /* +0x40 */
    u8 pad44[0x10];
    float speed;             /* +0x54 */
    u32 w58;
    float time;              /* +0x5C */
    u8 pad60[8];
    float step, step2;       /* +0x68 this frame's time step */
    SW2E_PFIELD(ActRec *) extra;     /* +0x70 */
    float extra_frame;
    u8 pad78[0x18];
    ps2ptr w90, w94, w98;    /* +0x90 the unit held */
    Bits8 bits;              /* +0x9C */
    u8 pad9D[3];
    ps2ptr other;            /* +0xA0 the unit it struggles with */
    u8 padA4[0xC];
} UnitAct;
typedef struct {
    u8 pad0[0x110];
    SW2E_PFIELD(UnitDesc *) desc;
    u32 w114;
    int state;               /* +0x118 */
    SW2E_PFIELD(BlendActor *) actor; /* +0x11C */
    u8 pad120[0x2E];
    u8 player;               /* +0x14E */
    u8 pad14F[0xA];
    u8 presses;              /* +0x159 */
    u8 b15A;
    u8 pad15B[0x41];
    Bits8 b19C;
    u8 pad19D[0x43];
    UnitAct anim;           /* +0x1E0 (the linked unit +0x288 is its +0xA8) */
    AnimSlot slot[2];        /* +0x290 */
} AnimUnit;
#define ANIM_MOUNT(u) PS2_LOADP(AnimUnit *, (u8 *)(u) + 0x288)

/* The last frame of action `act`: its hit's +6, or its motion's length - 1. */
static inline int act_last(AnimUnit *u, ActRec *act)
{
    ActHit *hit = SW2E_PGET(ActHit *, act->hit);
    UnitDesc *d;
    ActRec *a;
    MotionRec *r;

    if (hit != 0 && (hit->flags & 0x800000))
        return hit->last;
    d = SW2E_PGET(UnitDesc *, u->desc);
    a = &SW2E_PGET(ActRec *, d->acts)[act->id];
    if (a->flags & 0x40000000)
        r = &((MotionRec *)g_005BA688)[a->motion];
    else if (a->flags & 0x80000000)
        r = &PS2_LOADP(MotionRec *, g_005B50C8[d->weapon])[a->motion];
    else
        r = &PS2_LOADP(MotionRec *, g_005B5078[d->weapon])[a->motion];
    return SW2E_PGET(MotionHead *, r->m)->length - 1;
}

/* The last frame of action `act`: its hit's +6, or its motion's length - 1. */
typedef struct {             /* a player's struggle display (0x14 bytes, 0x00732644) */
    int left, right;         /* the two counts of presses */
    u8 shown;
    u8 pad9[2];
    u8 b, c;                 /* +0xB, +0xC which side is the player's */
    u8 padD[7];
} StruggleShow;
typedef struct { u8 pad0[0x424]; StruggleShow show[2]; } StruggleObj;
static inline void struggle_show(u8 p, u8 l, u8 r, int b, int c)
{
    StruggleShow *e = &((StruggleObj *)g_00732220)->show[p];

    e->shown = 1;
    e->left = l;
    e->right = r;
    e->b = b;
    e->c = c;
}

/* 0x001578D0, 0x288 bytes, matching. A struggle between two units (the button presses counted at +0x159):
 * the players' display, and the outcome (*mine / *theirs: 1-4) once one leads by more than 12
 * or the struggle's time is up. Whether it is over. */
int func_001578D0(Unit *unit, int *mine, int *theirs)
{
    AnimUnit *u = (AnimUnit *)unit;
    UnitAct *a = &u->anim;
    int end;

    if (u->player < 2) {
        u8 oc = ((AnimUnit *)PS2_PTR(a->other))->presses;

        if (func_00157850(unit) != 0) {
            struggle_show(u->player, u->presses, oc, 0, 1);
        } else {
            struggle_show(u->player, oc, u->presses, 1, 0);
        }
        if (u->presses - oc > 12) {
            *mine = 2;
            *theirs = 4;
            a->w90 = a->other;
            return 1;
        }
        if (u->presses - oc < -12) {
            *mine = 4;
            *theirs = 1;
            return 1;
        }
    }
    end = act_last(u, SW2E_PGET(ActRec *, u->anim.act));
    if (end <= (int)a->frame) {
        u8 own = u->presses, oc = ((AnimUnit *)PS2_PTR(a->other))->presses;

        if (own > oc) {
            *mine = 1;
            *theirs = 3;
        } else if (own < oc) {
            *mine = 3;
            *theirs = 1;
        } else {
            *mine = 3;
            *theirs = 3;
        }
        return 1;
    }
    return 0;
}

/* An officer's life set to 0 (as the original computes it from +0x86, always 0). */
/* An officer's life (+8) to 0: a clamp to 0..0 of its maximum (+6). */
static inline void officer_ko(u8 *rec)
{
    short *s = (short *)(rec + 0x80);

    s[4] = 0 < NOT_ABOVE_0(s[3]) ? NOT_ABOVE_0(s[3]) : 0;
}

/* 0x00157B60, 0x374 bytes, matching. Ends a struggle with results `mine` / `theirs` (3: knocked out; 2: the
 * winner throws the other 120 units away, facing it), and lets go. */
void func_00157B60(Unit *u, int mine, int theirs)
{
    UnitMove *m = MOVE(u), *n;
    float d[4];

    func_00152410(u, mine);
    if (mine == 3)
        officer_ko(OFFICER(u));
    if (BIT(PTR(m, 0xA0), 0x198, 1)) {
        func_00152410(PTR(m, 0xA0), theirs);
        n = MOVE(PTR(m, 0xA0));
        if (PLAYER(u) < 2 && mine == 2) {
            {
                u8 *o = PTR(m, 0xA0) + 0x40;

                v4_sub(d, o, u + 0x40);
            }
            d[1] = 0.0f;
            v4_normal(d, d);
            m->yaw = F32(u, 0x54) = angle_xz(d[0], d[2]);
            F32(m, 0x50) = 0.0f;
            m->bits.f0 = 1;
            F32(PTR(m, 0xA0), 0x54) = half_turn(F32(u, 0x54));
            v4_scale(d, d, 120.0f);
            v4_add(PTR(m, 0xA0) + 0x40, u + 0x40, d);
            n->yaw = F32(PTR(m, 0xA0), 0x54);
            F32(n, 0x50) = 0.0f;
            n->bits.f0 = 1;
        }
        if (theirs == 3)
            officer_ko(OFFICER(PTR(m, 0xA0)));
        PTR_SET(n, 0xA4, 0);
        U8(n, 0x95) = 0xFF;
        U8(n, 0x96) = 0xFF;
        BIT(PTR(m, 0xA0), 0x27C, 2) = 0;
    }
    PTR_SET(m, 0xA0, 0);
    BIT(u, 0x27C, 2) = 0;
    if (PLAYER(u) < 2) {
        func_0029EE00(g_005B49E0[PLAYER(u)], 0);
        func_001FAA60(PLAYER(u));
    }
}

/* The lock flag. */
static inline void lock_flag(UnitMove *m, u8 on)
{
    m->bits.f4 = on;
}

/* 0x00157EE0, 0x1EC bytes, matching. The locked target (+0x270): the angle to it from the unit's facing,
 * and in *turn the turning speed (5 or 10 degrees) while it stays within 60 (or 90) degrees;
 * else the lock is dropped and 0 returned. */
float func_00157EE0(Unit *u, float *turn)
{
    UnitMove *m = MOVE(u);
    u8 *hit;
    float d[4], lim, speed, a;

    if (PTR(u, 0x270) == 0) {
        lock_flag(m, 0);
        return 0.0f;
    }
    hit = PTR(PTR(m, 0x30), 0x14);
    if (hit == 0) {
        PTR_SET(m, 0x90, 0);
        lock_flag(m, 0);
        return 0.0f;
    }
    if (PTR(u, 0x280) != 0) {
        PTR_SET(m, 0x90, 0);
        lock_flag(m, 0);
        return 0.0f;
    }
    if (U32(hit, 0x2C) & 4) {
        lim = 1.5707964f;
        speed = 0.17453293f;
    } else {
        lim = 1.0471976f;
        speed = 0.087266468f;
    }
    {
        u8 *s = PTR(m, 0x90) + 0x90;
        float *o = d;

        v4_sub(o, s, u + 0xB0);
    }
    a = wrap_angle(angle_xz(d[0], d[2]) - F32(u, 0x54));
    if ((U32(PTR(m, 0x30), 0x1C) & 0x20) == 0 && fabsf(a) > lim) {
        PTR_SET(m, 0x90, 0);
        lock_flag(m, 0);
        return 0.0f;
    }
    *turn = speed;
    return a;
}

/* The hit's number of stored projectiles: 6, 4 or 2 (fired 3, 2 or 1 at a time). */
#define STORE_COUNT(hit) ((U32(hit, 0x2C) & 0x20) ? 6 : (U32(hit, 0x2C) & 0x10) ? 4 : 2)

/* 0x001580D0, 0x19C bytes, matching. Stores projectile effect `id` (slots +0x260); when they are full the
 * oldest is dropped. */
#pragma push
#pragma opt_unroll_loops on
void func_001580D0(Unit *u, short id, u8 *hit)
{
    u8 *m;
    int n;
    int i;
    int done;

    m = u + 0x1E0;
    done = 0;
    if (U32(hit, 0x2C) & 0x20)
        n = 6;
    else if (U32(hit, 0x2C) & 0x10)
        n = 4;
    else
        n = 2;
    for (i = 0; i < n; i++) {
        if (S16(m + i * 2, 0x80) == -1) {
            done = 1;
            ((short *)(m + 0x80))[i] = id;
            break;
        }
    }
    if (done == 0) {
        BIT(g_005ADD80[S16(m, 0x80)], 0x8C, 1) = 0;
        for (i = 0; i < n - 1; i++)
            S16(m + i * 2, 0x80) = S16(m + i * 2, 0x82);
        ((short *)(m + 0x80))[i] = id;
    }
}
#pragma pop

/* 0x00158270, 0x1AC bytes, matching. Fires the stored projectiles (1-3 by the hit), with a sound, then
 * packs the slots. */
void func_00158270(Unit *u, u8 *b, u8 *hit)
{
    UnitMove *m = MOVE(u);
    int any = 0, i, fired = 0, j, n;

    if (U32(hit, 0x2C) & 0x20)
        n = 3;
    else if (U32(hit, 0x2C) & 0x10)
        n = 2;
    else
        n = 1;
    for (i = 0; i < 6; i++) {
        if (m->shots[i] != -1) {
            u8 *e = g_005ADD80[m->shots[i]];
            float pos[4], dir[4];

            v4_copy(pos, e + 0x30);
            v4_copy(dir, e + 0x20);
            func_002A6910(0x231, 0, (u8 *)pos);
            func_001AD090(e);
            func_001AE1A0(e);
            func_001ACA70(e, b, pos, dir, (u8 *)u);
            m->shots[i] = -1;
            any |= 1;
            fired++;
            if (fired >= n)
                break;
        }
    }
    j = 0;
    if (any != 0) {
        for (i = 0; i < 6; i++) {
            if (m->shots[i] != -1) {
                if (j != i) {
                    m->shots[j++] = m->shots[i];
                    m->shots[i] = -1;
                } else {
                    j++;
                }
            }
        }
    }
}

/* Fires `n` effects spread by `angles` about `dir`. */
#define fire_spread(u, a, b, dir, angles, n)            \
    do {                                                \
        float v[4], m[4][4];                            \
        u32 i;                                          \
                                                        \
        for (i = 0; i < n; i++) {                       \
            float a_ = angles[i];                       \
            u8 *e;                                      \
                                                        \
            m4_turn_y(m, UNIT_MATRIX, a_);              \
            m4_apply(v, m, dir);                        \
            e = (u8 *)func_00177ED0();                  \
            BIT(e, 0x8C, 3) = 1;                        \
            func_001AC980(e, a, (float *)b, v, u);      \
        }                                               \
    } while (0)

/* 0x00158420, 0x114 bytes, matching. Fires two effects spread about `dir`. */
void func_00158420(Unit *u, u8 *a, u8 *b, const float *dir)
{
    fire_spread(u, a, b, dir, g_00424A58, 2);
}

/* 0x00158540, 0x114 bytes, matching. Fires four. */
void func_00158540(Unit *u, u8 *a, u8 *b, const float *dir)
{
    fire_spread(u, a, b, dir, g_00424A60, 4);
}

/* The kind of shot of the unit's weapon. */
static inline u8 weapon_letter(Unit *u)
{
    u8 c;

    if (DESC(u) != 0)
        c = U8(DESC(u), 0x1C);
    else
        c = 'j';
    return c;
}

static inline int either(u8 c, u8 a, u8 b)
{
    return c == a || c == b;
}

static inline int shot_kind(Unit *u)
{
    if (either(weapon_letter(u), ',', 0x1F))
        return 0;
    if (either(weapon_letter(u), '-', 0x1E))
        return 1;
    return 2;
}

static inline u8 *shot_of(int i)
{
    u8 *k = g_0045D2FC;

    k += 0x10;
    return k + i * 0x48;
}

/* 0x00158660, 0x350 bytes, matching. Fires effect `k` from the weapon (kind 0: weapons ',' and 0x1F, from
 * node 0x13; kind 1: '-' and 0x1E, node 0x14; kind 2: node 0x12; without a model, from the
 * unit's height), aimed by its pitch (+0x240) and yaw. */
void func_00158660(Unit *u, int k)
{
    float m[4][4], pos[4], (*node)[4];
    Vec4 dir = { { 0.0f, 0.0f, 1.0f, 0.0f } };
    int kind = shot_kind(u);
    u8 *shot = shot_of(k + kind);

    if (PTR(u, 0x11C) != 0) {
        if (kind == 0) {
            node = (float (*)[4])func_0016A170(u, 0x13);
            m4_apply(pos, node, PS2_PTR(0x70000030));
        } else if (kind == 1) {
            Vec4 tip = { { 120.0f, 0.0f, 5.0f, 1.0f } };

            node = (float (*)[4])func_0016A170(u, 0x14);
            m4_apply(pos, node, &tip);
        } else {
            node = (float (*)[4])func_0016A170(u, 0x12);
            m4_apply(pos, node, PS2_PTR(0x70000030));
        }
        v4_div(pos, pos, pos[3]);
    } else {
        v4_copy(pos, u + 0x40);
        pos[1] = pos[1] - F32(PTR(u, 0x114), 0x80);
    }
    m4_turn_x(m, UNIT_MATRIX, F32(u, 0x240));
    m4_turn_y(m, m, F32(u, 0x54));
    m4_apply(&dir, m, &dir);
    func_001ACA70(func_00177ED0(), shot, pos, dir.f, (u8 *)u);
}

/* 0x001589B0, 0x318 bytes, matching. Calls bodyguard `slot` of the unit's player (units 0x89 + player * 3
 * + slot) as `kind` 0-3: placed at the unit, beside it (left, right, behind or ahead by the
 * slot), with its timer (600, 600, 60 frames copying the unit's action, or 630 at size 1.5). */
void func_001589B0(Unit *u, u8 kind, u8 slot)
{
    Unit *e = g_00574DE0[slot + (PLAYER(u) * 3 + 0x89)];
    float pos[4], side[4];

    if (e == 0)
        return;
    if (BIT(e, 0x198, 1))
        func_00166160(e);
    func_001656E0(e, (int)U32(u, 0x118), U8(DESC(u), 0x1C), U8(u, 0x158), U8(u, 0x156), U8(u, 0x154),
                  U8(u, 0x14F), 0);
    func_001660C0(e, (float *)(u + 0x40));
    F32(e, 0x238) = F32(u, 0x54);
    BIT(e, 0x27C, 0) = 0;
    v4_copy(e + 0x50, u + 0x50);
    U8(e, 0x17C) = slot;
    U8(e, 0x15B) = PLAYER(u);
    v4_copy(pos, u + 0x40);
    v4_cross(side, u + 0x70, g_00424D00);
    if (U8(e, 0x17C) == 0) {
        v4_normal(e + 0xC0, side);
    } else if (U8(e, 0x17C) == 1) {
        v4_normal(e + 0xC0, side);
        v4_scale(e + 0xC0, e + 0xC0, -1.0f);
    } else if (U8(e, 0x17C) == 2) {
        v4_copy(e + 0xC0, u + 0x70);
    } else {
        v4_scale(e + 0xC0, e + 0x70, -1.0f);
    }
    BIT(e, 0x19C, 7) = 1;
    S16(e, 0x178) = S16(u, 0x178);
    U8(e, 0x15A) = kind;
    F32(e, 0x164) = 0.0f;
    func_00253CB0(e, U8(e, 0x15A));
    switch (e[0x15A]) {
    case 0:
        F32(e, 0x160) = 600.0f;
        break;
    case 1:
        F32(e, 0x160) = 600.0f;
        break;
    case 2:
        F32(e, 0x160) = 60.0f;
        func_00156AF0(e, U16(ACT(u), 0));
        F32(e, 0x21C) = F32(u, 0x21C);
        F32(e, 0x234) = 0.0f;
        U8(e, 0x14D) = 0x80;
        break;
    case 3:
        F32(e, 0x160) = 630.0f;
        F32(e, 0x60) = 1.5f;
        F32(e, 0x64) = 1.5f;
        F32(e, 0x68) = 1.5f;
        F32(e, 0x6C) = 0.0f;
        break;
    }
}

extern u8 g_00669D60[];                  /* the settings */
extern u32 g_00669DE8[][0x12];           /* per player (0x48 bytes): +0 a level */


/* A player's bodyguard `slot` (units 0x89 + player * 3 + slot), or 0. */
#define BODYGUARD(p, slot) g_00574DE0[(slot) + (p) * 3 + 0x89]

#pragma push
#pragma opt_loop_invariants off
/* 0x00158CD0, 0xB8 bytes, matching. Dismisses the player's bodyguards of kind `kind` (4: all). */
void func_00158CD0(Unit *u, u32 kind)
{
    int i;

    for (i = 0; i < 3; i++) {
        Unit *e = g_00574DE0[i + (PLAYER(u) * 3 + 0x89)];

        if (e != 0 && BIT(e, 0x198, 1) && (kind == 4 || kind == U8(e, 0x15A)))
            func_00166160(e);
    }
}
#pragma pop

/* 0x00158D90, 0x70 bytes, matching. The number of the player's bodyguards present. */
int func_00158D90(Unit *u)
{
    int n = 0, i, p = PLAYER(u);

    for (i = 0; i < 3; i++) {
        Unit *e = g_00574DE0[p * 3 + 0x89 + i];

        if (e != 0 && BIT(e, 0x198, 1))
            n++;
    }
    return n;
}

/* A move test (func_001F2EF0): from `from` to `to` for unit `who`. */
typedef struct {
    SW2E_PFIELD(float *) from;
    SW2E_PFIELD(float *) to;
    SW2E_PFIELD(Unit *) who;
    float radius;
    u32 a;
    u32 b;
    u8 blocked;
    u8 pad19[0x27];
} MoveTest;

/* 0x00158E00, 0x1A8 bytes, matching. A bodyguard's appearance: kind 1 steps out of its player 4 units a
 * frame for 25 frames (on the ground, facing as the player does; it vanishes when blocked);
 * kinds 2 and others only set their alpha. */
void func_00158E00(Unit *e, float dt)
{
    int one = 1;
    Unit *m = g_00574DE0[U8(e, 0x15B)];
    MoveTest t;
    float pos[4], step[4], from[4], to[4];

    if (U8(e, 0x15A) == one) {
        if (!(25.0f <= F32(e, 0x164))) {
            v4_scale(step, e + 0xC0, 4.0f);
            v4_add(pos, e + 0x40, step);
            pos[1] = func_001F2B70((u8 *)pos);
            func_001660C0(e, pos);
            F32(e, 0x238) = F32(m, 0x54);
            BIT(e, 0x27C, 0) = 0;
            v4_copy(e + 0x50, m + 0x50);
            v4_copy(from, m + 0x40);
            v4_copy(to, pos);
            from[1] -= F32(PTR(m, 0x114), 0x80);
            to[1] -= F32(PTR(m, 0x114), 0x80);
            SW2E_PSET(t.from, from);
            SW2E_PSET(t.to, to);
            SW2E_PSET(t.who, m);
            t.radius = F32(PTR(m, 0x114), 0x88);
            t.a = 0;
            func_001F2EF0((u8 *)&t);
            if (t.blocked != 0)
                F32(e, 0x160) = 0.0f;
            U32(e, 0x13C) = 0;
            v4_copy(e + 0x1D0, VEC_ZERO);
        }
    } else if (U8(e, 0x15A) == 2) {
        U8(e, 0x14D) = 0x30;
    } else {
        U8(e, 0x14D) = 0x60;
    }
}

/* Places a unit at `pos` (its points of reference with it), facing `yaw` with angles +0x50. */
#define unit_place(e, pos, angles)                      \
    do {                                                \
        v4_copy(e + 0x40, pos);                         \
        F32(e, 0x80) = 0.0f;                            \
        F32(e, 0x84) = 0.0f;                            \
        F32(e, 0x88) = 0.0f;                            \
        F32(e, 0x8C) = 0.0f;                            \
        v4_add(e + 0x90, e + 0x40, e + 0x80);           \
        v4_copy(e + 0xB0, e + 0x90);                    \
        v4_copy(e + 0xA0, e + 0x40);                    \
        F32(e, 0x238) = F32(angles, 4);                 \
        BIT(e, 0x27C, 0) = 0;                           \
        v4_copy(e + 0x50, angles);                      \
    } while (0)

typedef struct {
    u8 pad00[0x14D];
    u8 alpha;                /* +0x14D */
    u8 pad14E[0x12];
    float left, age;         /* +0x160 frames left and passed */
} Fade;

/* A bodyguard's timer (+0x160) running down by `dt`, its alpha from it (at most `max`); it is
 * dismissed at 0. */
static inline void bodyguard_timer(Unit *e, float dt, float max, u8 full)
{
    Fade *f = (Fade *)e;

    f->age += dt;
    f->left -= dt;
    if (f->left < max)
        f->alpha = f->left;
    else
        f->alpha = full;
    if (f->left < 0.0f)
        func_00166160(e);
}

static inline void set_bit1(UnitMove *m, u8 on)
{
    m->bits.f1 = on;
}

/* 0x00158FB0, 0x600 bytes, matching. A bodyguard each frame, by kind: 3 copies its player's action 50
 * units behind it; 2 fades out; 1 waits; 0 follows its player's path (the position its player
 * had (slot + 1) x 9 frames before). */
void func_00158FB0(Unit *e, float dt)
{
    Unit *m = g_00574DE0[U8(e, 0x15B)];
    UnitMove *mm = MOVE(m), *me;
    Fade *f = (Fade *)e;
    float p[4];
    u8 *r;

    switch (U8(e, 0x15A)) {
    case 0:
        me = MOVE(e);
        r = func_0016C980(U8(e, 0x15B), (U8(e, 0x17C) + 1) * 9);
        if (1.0f < v_dist(r, VEC_ZERO)) {
            if (U16(PS2_PTR(me->act), 0) != U16(r, 0x2C)) {
                v4_copy(e + 0x1D0, r + 0x30);
                func_00156AF0(e, U16(r, 0x2C));
            }
            F32(me, 0x3C) = F32(r, 0x20);
            set_bit1(me, U16(r, 0x2E) != 0);
            unit_place(e, r, r + 0x10);
        }
        bodyguard_timer(e, dt, 96.0f, 0x60);
        break;
    case 1:
        bodyguard_timer(e, dt, 96.0f, 0x60);
        break;
    case 2:
        f->age += 1.0f;
        f->left -= 1.0f;
        if (f->left < 32.0f) {
            f->alpha = 4.0f * f->left;
            f->alpha = f->alpha > 0x30 ? 0x30 : f->alpha;
        }
        if (f->left < 0.0f)
            func_00166160(e);
        break;
    case 3:
        me = MOVE(e);
        if (U16(ACT(e), 0) != U16(PS2_PTR(mm->act), 0)) {
            v4_copy(e + 0x1D0, m + 0x1D0);
            func_00156AF0(e, U16(PS2_PTR(mm->act), 0));
        }
        F32(me, 0x3C) = F32(mm, 0x3C);
        func_00161520(p, m);
        v4_scale(p, p, -50.0f);
        p[1] -= 20.0f;
        v4_add(p, p, m + 0x90);
        unit_place(e, p, m + 0x50);
        if (f->left > 90.0f && (U32(PS2_PTR(mm->act), 0x18) & 0x440))
            f->left = 90.0f;
        bodyguard_timer(e, dt, 90.0f, 0x5A);
        break;
    }
}

/* 0x001595B0, 0x94 bytes, matching. Gives musou (?) for a hit: 30 to 60 by the player's level. */
void func_001595B0(Unit *u)
{
    if (BIT(u, 0x19C, 1) == 0) {
        int b = (u8)func_002F41E0(*(u32 *)(g_00669D60 + PLAYER(u) * 0x48 + 0x88));

        func_0016C180(((float)b / 49.0f + 1.0f) * 30.0f, u);
    }
}

/* 0x00159650, 0x94 bytes, matching. Collects the hit's flags (+0x12) while within its active frames (+5 to
 * +6) into +0x148, and always into +0x14A (low six bits cleared). */
void func_00159650(float t, Unit *u, u8 *hit)
{
    if (BIT(u, 0x19C, 5) == 0) {
        if ((hit[5] != 0 || hit[6] != 0) && !(t < (float)(int)hit[5]) && t <= (float)(int)hit[6])
            U16(u, 0x148) |= U16(hit, 0x12);
        U16(u, 0x14A) |= U16(hit, 0x12);
        U16(u, 0x14A) &= 0xFFC0;
    }
}

extern u32 g_00406470[12][4];            /* the body nodes the hits come from (+0) */

float (*func_0014F810(u8 *actor, u32 node))[4];

/* Emits attack effect `eff` from node matrix `m` (its offset along the axis the effect names,
 * +0x30 / +0x44), facing along that axis (or the unit's facing), with its spreads, storing and
 * musou gain. */
static inline void attack_effect(Unit *u, u8 *hit, u8 *eff, float (*m)[4])
{
    float off[4], pos[4], dir[4];
    u32 f = U32(eff, 0x30), e;
    int i;

    off[0] = ((float *)PS2_PTR(0x70000030))[0];
    off[1] = ((float *)PS2_PTR(0x70000030))[1];
    off[2] = ((float *)PS2_PTR(0x70000030))[2];
    off[3] = 1.0f;
    if (f & 0x200000)
        off[0] = (float)eff[0x44];
    else if (f & 0x800000)
        off[1] = (float)eff[0x44];
    else if (f & 0x1000000)
        off[2] = (float)eff[0x44];
    else
        off[0] = (float)eff[0x44];
    mat_vec(pos, m, off);
    for (i = 0; i < 4; i++)
        pos[i] = pos[i] / pos[3];
    if (f & 0x200000) {
        float v[4] = { 1.0f, off[1], off[2], 0.0f };

        mat_vec(dir, m, v);
    } else if (f & 0x800000) {
        float v[4] = { off[0], 1.0f, off[2], 0.0f };

        mat_vec(dir, m, v);
    } else if (f & 0x1000000) {
        float v[4] = { off[0], off[1], 1.0f, 0.0f };

        mat_vec(dir, m, v);
    } else {
        for (i = 0; i < 4; i++)
            dir[i] = F32(u, 0x70 + i * 4);
    }
    e = PS2_ADDR(func_00177ED0());
    func_001AC980((unsigned char *)PS2_PTR(e), eff, (float *)((u8 *)pos), dir, u);
    if ((s8)U8(u, 0x19C) >= 0)
        func_001AE1D0((unsigned char *)PS2_PTR(e), eff);
    if (U32(eff, 0x30) & 0x20000)
        func_00158420(u, eff, (u8 *)pos, dir);
    else if (U32(eff, 0x30) & 0x800)
        func_00158540(u, eff, (u8 *)pos, dir);
    if ((U32(eff, 0x30) & 8) == 0) {
        if (U32(hit, 0x28) & 0x40000) {
            if (S16(u, 0x258) != -1) {
                func_001AE090(g_005ADD80[S16(u, 0x258)]);
                S16(u, 0x258) = -1;
            }
            S16(u, 0x258) = S16(e, 0x94);
            U32(e, 0x84) = 0;
            BIT(e, 0x8C, 1) = 1;
        }
    } else {
        func_001580D0(u, S16(e, 0x94), hit);
    }
    if (PLAYER(u) < 2 && (U32(eff, 0x30) & 0x2000))
        func_001595B0(u);
}

/* The attack effects of hit `hit` at frame `t` (+`dt`): once at its frame +0x16 (or each frame
 * of +0x16 to +0x17), from each body node (bits 0-11 of +0x12) and weapon (bits 12-15) it names,
 * or the stored projectiles. Without a frame (or in mode 4), as `force` says. */
static inline void attack_effects(Unit *u, u8 *hit, float t, float dt, int force)
{
    int fire = force;

    func_00159650(t, u, hit);
    if (g_00669DB8[0] != 4 && (hit[0x16] != 0xFF || hit[0x17] != 0xFF)) {
        float a = (float)hit[0x16];

        if (hit[0x16] == hit[0x17])
            fire = !(a < t || t + dt <= a);
        else
            fire = (int)(t - dt) != (int)t && a <= t && !((float)hit[0x17] < t);
    }
    if (fire) {
        u8 *eff = g_0045D2FC + 0x10 + hit[0x18] * 0x48;

        if ((U32(hit, 0x2C) & 0x100) == 0) {
            u32 k;

            for (k = 0; (int)k < 0x10; k++) {
                if ((U16(hit, 0x12) & (1 << k)) == 0)
                    continue;
                if ((int)k < 0xC) {
                    attack_effect(u, hit, eff,
                                  (float (*)[4])func_0016A170(u, g_00406470[k][0]));
                } else {
                    int s;

                    for (s = 0; s < 4; s++) {
                        u8 *slot = u + 0x290 + s * 0x70;

                        if (BIT(slot, 0x4C, 0) && BIT(slot, 0x4C, 2))
                            attack_effect(u, hit, eff,
                                          func_0014F810(PTR(slot, 0x44), (k - 0xC) & 0xFF));
                    }
                }
            }
        } else {
            func_00158270(u, eff, hit);
        }
    }
}

/* 0x001596F0, 0x14DC bytes. The attack effects of the unit's actions this frame (the main action
 * and the extra one at +0x250), unless the model is in a transition; the two shots of actions
 * 0x4E / 0x4F at frame 1; the held effect dropped when the hit ends; stored projectiles more
 * than 10000 units away dropped. */
void func_001596F0(Unit *u, float dt)
{
    int force = 0;
    u8 *hit = PTR(ACT(u), 0x14);
    u8 *a = PTR(u, 0x11C);
    short *slot = &S16(u, 0x260);
    int any = 0, i, j;

    U16(u, 0x148) = 0;
    U16(u, 0x14A) = 0;
    if (a != 0 && U32(a, 0x204) > 1 && !(F32(a, 0x214) > 0.0f)) {
        if (hit != 0)
            attack_effects(u, hit, F32(u, 0x21C), dt, force);
        if (PTR(u, 0x250) != 0)
            attack_effects(u, PTR(PTR(u, 0x250), 0x14), F32(u, 0x254), dt, force);
    }
    if (PTR(u, 0x11C) == 0 || F32(PTR(u, 0x11C), 0x214) <= 0.0f) {
        float t = F32(u, 0x21C);

        if (S16(ACT(u), 0) == 0x4E) {
            if (!(1.0f < t || t + dt <= 1.0f))
                func_00158660(u, 0);
        } else if (S16(ACT(u), 0) == 0x4F) {
            if (!(1.0f < t || t + dt <= 1.0f))
                func_00158660(u, 7);
        }
    }
    if (S16(u, 0x258) != -1 && (hit == 0 || (U32(hit, 0x28) & 0x40000) == 0)) {
        func_001AE090(g_005ADD80[S16(u, 0x258)]);
        S16(u, 0x258) = -1;
    }
    for (i = 0; i < 6; i++) {
        if (slot[i] != -1) {
            float x = F32(g_005ADD80[slot[i]], 0x30) - F32(u, 0x40);
            float z = F32(g_005ADD80[slot[i]], 0x38) - F32(u, 0x48);

            if (1e+08f < x * x + z * z) {
                func_001AE090(g_005ADD80[slot[i]]);
                any = 1;
                slot[i] = -1;
            }
        }
    }
    if (any) {
        for (i = 0, j = 0; i < 6; i++) {
            if (slot[i] != -1) {
                if (j == i) {
                    j++;
                } else {
                    slot[j++] = slot[i];
                    slot[i] = -1;
                }
            }
        }
    }
}

extern u32 g_00669FA4;                   /* the battle's phase? */
extern int g_0045D37C;                   /* (small data) */
extern u8 g_0074B870[][0x70];            /* per player: the hints shown (+0) */
extern s8 g_00406430[0x1A][2];           /* per weapon kind: two frames of action 0xB4 */

void func_001CF430(float dt, Unit *u, int a);
void func_001D0C20(Unit *u, int a);
void func_002409B0(Unit *u);
void func_002444A0(Unit *u, u8 *hit);
void func_00244490(Unit *u, u8 *hit);
void func_00245510(Unit *u, u8 *hit);
void func_002454E0(Unit *u, u8 *hit);
void func_001D1B50(Unit *u);
void func_00244540(Unit *u);

/* Whether frame `x` falls within this frame (t to t + dt). */
#define AT_FRAME(x, t, dt) (!((float)(x) < (t) || (t) + (dt) <= (float)(x)))

/* Calls 1, 2 or 3 bodyguards of `kind` (by the hit's +0x2C bits 0x10 / 0x20). */
static inline void call_bodyguards(Unit *u, u8 *hit, u8 kind)
{
    func_00158CD0(u, 4);
    if ((U32(hit, 0x2C) & 0x20) == 0) {
        if ((U32(hit, 0x2C) & 0x10) == 0) {
            func_001589B0(u, kind, 0);
            U8(u, 0x196) = 1;
        } else {
            func_001589B0(u, kind, 0);
            func_001589B0(u, kind, 1);
            U8(u, 0x196) = 2;
        }
    } else {
        func_001589B0(u, kind, 0);
        func_001589B0(u, kind, 1);
        func_001589B0(u, kind, 2);
        U8(u, 0x196) = 3;
    }
}

/* 0x0015ABD0, 0x12D0 bytes. A unit's action each frame (`dt`): a queued action (+0x278); the
 * mounted states (+0x155); struggles; the locked target's turning; the model's foot / ground
 * contacts; the hints shown to the players by what the hit allows; the hit's special moves at
 * its first frame (bodyguards, musou...); sounds at fixed frames. 0 while the hit stop (+0x244)
 * runs. */
int func_0015ABD0(Unit *u, float dt)
{
    u8 *act = ACT(u), *d = DESC(u), *hit = PTR(act, 0x14);
    u32 flags = 0, p;
    float t;
    u16 id;
    u8 kind;
    char c;

    if (g_00669DB8[0] == 4 || g_00669DB8[0] == 2)
        return 1;
    if (S16(u, 0x278) != -1) {
        int i;

        F32(u, 0x224) = -1.0f;
        BIT(u, 0x27C, 1) = 1;
        F32(u, 0x228) = 0.0f;
        for (i = 0; i < 4; i++)
            F32(u, 0x200 + i * 4) = VEC_ZERO[i];
        func_00156AF0(u, U16(u, 0x278));
        U8(u, 0x27C) = (U8(u, 0x27C) & 0x7F) | 0x80;
        if (PTR(u, 0x280) != 0) {
            Unit *v = PTR(u, 0x280);

            func_0016BD30(u);
            func_00150A10(v);
        }
    }
    c = U8(u, 0x155);
    if (c == 2)
        goto end;
    if (c == 1) {
        if (U8(u, 0x181) == 0 && PTR(u, 0x11C) != 0 && (s8)U8(u, 0x19C) >= 0) {
            id = U16(act, 0);
            if (id == 0xD || id == 0xC || id == 0xB || id == 10)
                func_001CF430(dt, u, 1);
            else if (id == 0x1C || id == 0x9A || id == 0x99 || id == 0x14 || id == 0x13 || id == 7
                     || id == 6 || id == 5 || id == 4 || id == 3)
                func_001CF430(dt, u, 0);
        }
        goto end;
    }
    if (c != 0)
        goto end;
    if (func_00240C00(u) != 0)
        F32(u, 0x244) = 0.0f;
    if (BIT(u, 0x27C, 2)) {
        int a, b;

        if (PTR(u, 0x280) != 0 && func_001578D0(u, &a, &b) != 0)
            func_00157B60(u, a, b);
        F32(u, 0x244) = 0.0f;
    }
    if (PLAYER(u) < 2) {
        float speed, turn;

        if (BIT(u, 0x27C, 4) && (turn = func_00157EE0(u, &speed), PTR(u, 0x270) != 0)) {
            int ok;

            if (hit == 0) {
                ok = 1;
            } else {
                short s = S16(hit, 0x20);

                ok = s >= 0 && (short)(int)F32(u, 0x21C) <= s;
            }
            if (ok) {
                F32(u, 0x238) = wrap_angle(F32(u, 0x54) + turn);
                F32(u, 0x230) = speed;
                BIT(u, 0x27C, 0) = 0;
            }
        }
    } else {
        PTR_SET(u, 0x270, 0);
        BIT(u, 0x27C, 4) = 0;
    }
    if (U8(u, 0x181) == 0 && PTR(u, 0x11C) != 0 && (s8)U8(u, 0x19C) >= 0) {
        if (U16(act, 0) != 5) {
            u32 f = U32(act, 0x18);

            if ((f & 0x100) == 0) {
                if ((f & 0x10000000) && (f & 0x80))
                    func_001CF430(dt, u, 2);
            } else {
                func_001CF430(dt, u, 1);
            }
        } else {
            func_001CF430(dt, u, 0);
        }
    }
    id = U16(act, 0);
    if ((u16)(id - 0x6D) < 2 && (int)F32(u, 0x23C) > 0x19)
        func_001D0C20(u, 1);
    else if (g_0076E700[PLAYER(u)] & 1)
        func_001D0C20(u, 0);
    t = F32(u, 0x21C);
    if (PLAYER(u) < 2 && PTR(u, 0x11C) != 0) {
        if ((U32(act, 0x18) & 1) && g_00669FA4 - 2 < 2 && func_00190610(u + 0x40, 0x100) == 0)
            func_00253D20(u);
    } else if (U8(u, 0x181) == 0 && PTR(u, 0x11C) != 0 && g_0045D37C == 0 && (U32(act, 0x18) & 1)
               && g_00669FA4 - 2 < 2 && func_00190610(u + 0x40, 0x100) == 0) {
        func_00253D20(u);
    }
    kind = U8(d, 0x1C);
    if (hit == 0) {
        if (PLAYER(u) < 2) {
            if (0.0001f < F32(u, 0x168)) {
                if (kind == 2)
                    flags = 0x20;
                if (kind == 0x15)
                    flags |= 0x100;
            }
            if (BIT(u, 0x19E, 1))
                flags |= 0x400;
            else if (S16(u, 0x192) != 0)
                flags |= 0x1000;
            if (BIT(u, 0x19E, 0))
                flags |= 0x4000;
            else if (BIT(u, 0x19E, 3))
                flags |= 0x40000;
        }
    } else {
        if ((float)hit[5] <= t || (float)hit[0x16] <= t) {
            if (U16(hit, 0x1C) & 0x100) {
                if (kind == 2) {
                    if (t < (float)hit[6])
                        flags = 0x10000;
                } else if (kind != 8 && kind != 0xF) {
                    flags = 0x20000;
                }
            }
        } else {
            u32 f28 = U32(hit, 0x28);

            flags = (f28 & 1) != 0;
            if (U32(hit, 0x2C) & 0x8000000)
                flags |= 2;
            if (f28 & 0x4000000)
                flags |= 8;
            if (f28 & 0x8000000)
                flags |= 4;
            if (U16(hit, 0x1C) & 0x40)
                flags |= 0x10;
            if (U8(u, 0x17F) > 1 && U8(u, 0x17E) != 0)
                flags |= 0x100000 << (U8(u, 0x17E) - 1);
            if ((U16(hit, 0x1C) & 0x20) && AT_FRAME(1, t, dt) && PLAYER(u) >= 2)
                func_00253300(0xC, u);
        }
        kind = U8(d, 0x1C);
        if (kind == 8 && (U16(hit, 0x1C) & 0x100) == 0 && t < (float)hit[6])
            flags |= 0x80;
        if (PLAYER(u) < 2) {
            if ((U32(hit, 0x2C) & 0x80000) == 0) {
                if (0.0001f < F32(u, 0x168)) {
                    if (kind == 2)
                        flags |= 0x20;
                    if (kind == 0x15)
                        flags |= 0x100;
                }
            } else if ((float)hit[5] <= t) {
                if (kind == 2)
                    flags |= 0x60;
                if (kind == 0x15)
                    flags |= 0x300;
            }
            if ((U32(hit, 0x28) & 0x20000) == 0) {
                if (BIT(u, 0x19E, 1))
                    flags |= 0x400;
                else if ((U16(hit, 0x1C) & 0x80) == 0) {
                    if (S16(u, 0x192) != 0)
                        flags |= 0x1000;
                } else if ((float)hit[5] <= t) {
                    flags |= 0x3000;
                }
            } else if ((float)hit[5] <= t) {
                flags |= 0xC00;
            }
            if ((U32(hit, 0x2C) & 0x80) == 0) {
                if (BIT(u, 0x19E, 0))
                    flags |= 0x4000;
                else if ((U16(hit, 0x1C) & 0x10) == 0) {
                    if (BIT(u, 0x19E, 3))
                        flags |= 0x40000;
                } else if ((float)hit[5] <= t) {
                    flags |= 0xC0000;
                }
            } else if ((float)hit[5] <= t) {
                flags |= 0xC000;
            }
            if (kind == 0xF && (U16(hit, 0x1C) & 0x100))
                flags &= 0xFE0FFFFF;
        }
    }
    p = PLAYER(u);
    if ((flags != 0 || *(u32 *)g_0074B870[p] != 0) && (s8)U8(u, 0x19C) >= 0)
        func_00240790(p, flags);
    if (U8(d, 0x1C) == 0x15)
        func_002409B0(u);
    if (BIT(u, 0x19E, 5)) {
        if (U8(u, 0x17E) != 0 && U8(u, 0x17F) != 0)
            flags |= 0x100000 << (U8(u, 0x17E) - 1);
        func_00240A60(u, flags);
    }
    if (PLAYER(u) < 2 && hit != 0 && AT_FRAME(hit[5], F32(u, 0x21C), dt)) {
        u32 f2C = U32(hit, 0x2C);
        u16 f1C = U16(hit, 0x1C);

        if (f2C & 0x400000)
            call_bodyguards(u, hit, 0);
        else if (f2C & 0x800000)
            call_bodyguards(u, hit, 1);
        else if (U32(hit, 0x28) & 0x10000000)
            func_001D1610(u, PLAYER(u));
        else if (f2C & 0x10000000) {
            func_001589B0(u, 3, 0);
            U8(u, 0x196) = 1;
        } else if ((f1C & 2) || (f2C & 1))
            func_00243DF0(u, hit);
        else if (f2C & 0x200)
            func_002445A0(u, hit);
        else if (f2C & 0x80)
            func_00244540(u);
        else if (U32(hit, 0x28) & 0x20000)
            func_00244570(PS2_ADDR(u), PS2_ADDR(hit));
        else if (f1C & 4)
            func_00244D20(u, hit);
        else if (f2C & 0x4000000)
            func_001D1B50(u);
        else if (f1C & 0x10)
            func_002454E0(u, hit);
        else if (f2C & 0x40)
            func_002453C0(PS2_ADDR(u), PS2_ADDR(hit));
        else if (f1C & 0x80)
            func_00245510(u, hit);
        else if (f1C & 0x1000)
            func_00244490(u, hit);
        else if (f1C & 0x2000)
            func_002444A0(u, hit);
    }
    if (hit != 0) {
        if (U32(hit, 0x28) & 0x200000) {
            if (AT_FRAME(hit[5], F32(u, 0x21C), dt)) {
                BIT(u, 0x19D, 3) = 1;
                g_70000D60 = 0;
                func_001C7F30(0x65, &F32(u, 0x40), 0, 0);
                func_00253300(0x17, u);
            }
        } else if (U32(hit, 0x28) & 0x400000) {
            if (AT_FRAME(hit[5], F32(u, 0x21C), dt))
                BIT(u, 0x19D, 3) = 0;
        }
    }
    if (PLAYER(u) < 2) {
        id = U16(act, 0);
        t = F32(u, 0x21C);
        if (id == 0xE || id == 0xF || id == 0xB1) {
            if (AT_FRAME(2, t, dt))
                func_001CF3E0(u, 0);
            else if (AT_FRAME(6, t, dt))
                func_001CF3E0(u, 1);
        } else if (id == 0x79) {
            if (AT_FRAME(20, t, dt))
                func_001CF3E0(u, 0);
            else if (AT_FRAME(23, t, dt))
                func_001CF3E0(u, 1);
        } else if (id == 0xB4) {
            u32 k = DESC(u) == 0 ? 0x6A : U8(DESC(u), 0x1C);

            if (k < 0x1A) {
                if (g_00406430[k][0] >= 0 && AT_FRAME(g_00406430[k][0], t, dt))
                    func_001CF3E0(u, 1);
                if (g_00406430[k][1] >= 0 && AT_FRAME(g_00406430[k][1], t, dt))
                    func_001CF3E0(u, 0);
            }
        }
    }
end:
    if (0.0001f < F32(u, 0x244)) {
        float v = F32(u, 0x244) - dt;

        F32(u, 0x244) = v;
        F32(u, 0x244) = v < 0.0f ? 0.0f : v;
        return 0;
    }
    return 1;
}

/* Plays the queued action (+0x218) when the hit allows it; whether one was started. */
static inline int play_next(AnimUnit *u)
{
    UnitAct *a = &u->anim;
    int r = 0;

    if (SW2E_PGET(ActRec *, a->queued) != 0) {
        ActHit *hit = SW2E_PGET(ActHit *, SW2E_PGET(ActRec *, a->queued)->hit);

        if (hit != 0 && (hit->flags & 0x2000)) {
            if (a->bits.f3) {
                func_00156AF0((Unit *)u, SW2E_PGET(ActRec *, a->queued)->id);
                r = 1;
            }
            SW2E_PSET(a->queued, (ActRec *)0);
        } else {
            func_00156AF0((Unit *)u, SW2E_PGET(ActRec *, a->queued)->id);
            SW2E_PSET(a->queued, (ActRec *)0);
            r = 1;
        }
    }
    return r;
}

/* The action the controls (or the AI) ask for, by the unit's state. */
static inline u16 unit_pick(AnimUnit *u, int *queue, int late)
{
    if (u->state < 0x3C) {
        if (SW2E_PGET(ActRec *, u->anim.act)->flags18 & 0x8000000)
            return func_00242C40((Unit *)u, (unsigned int *)queue, late);
        return func_00241250((Unit *)u, queue, late);
    }
    if (u->state == 0x3C)
        return func_002434F0((Unit *)u);
    return func_00243C50((Unit *)u);
}

/* Starts the action asked for, when it is another one. */
static inline void pick_now(AnimUnit *u, UnitAct *a)
{
    int now;
    u16 next = unit_pick(u, &now, 0);

    if (SW2E_PGET(ActRec *, a->act)->id != next)
        func_00156AF0((Unit *)u, next);
}

/* Starts it or, when it has to wait, queues it. */
static inline void pick_queue(AnimUnit *u, UnitAct *a, int late)
{
    int now;
    u16 next = unit_pick(u, &now, late);

    if (SW2E_PGET(ActRec *, a->act)->id != next) {
        if (now != 0)
            func_00156AF0((Unit *)u, next);
        else
            SW2E_PSET(a->queued, &SW2E_PGET(ActRec *, SW2E_PGET(UnitDesc *, u->desc)->acts)[next]);
    }
}

/* 0x0015BEA0, 0x3F8 bytes, matching. Takes the next action from the controls: at once without a cancel
 * frame (+0x22 of the hit), else from that frame on (earlier ones queued at +0x218, played when
 * the hit allows: +0x28 bit 0x2000 and the unit's flag 8). */
void func_0015BEA0(Unit *unit, float dt)
{
    AnimUnit *u = (AnimUnit *)unit;
    UnitAct *a = &u->anim;
    ActHit *hit = SW2E_PGET(ActHit *, SW2E_PGET(ActRec *, a->act)->hit);

    if (u->b19C.f7 && u->b15A != 1)
        return;
    if (hit != 0 && hit->cancel > 0) {
        if (hit->w1C & 1) {
            if ((short)(a->frame + dt) >= hit->cancel)
                pick_now(u, a);
        } else if ((short)(a->frame + dt) >= hit->cancel) {
            pick_queue(u, a, 1);
            play_next(u);
        } else {
            pick_queue(u, a, 0);
        }
    } else {
        pick_now(u, a);
    }
}

extern float g_00406380[0x3E];           /* speed multipliers by weapon kind / item */


/* The flat length (squared) of +0x1D0, the direction held. */
#define HELD_LEN2(u) (F32(u, 0x1D0) * F32(u, 0x1D0) + F32(u, 0x1D8) * F32(u, 0x1D8))

/* Whether the hit still allows turning (until its frame +0x20; never when negative). */
static inline int can_turn(Unit *u)
{
    u8 *hit = PTR(ACT(u), 0x14);
    short s;

    if (hit == 0)
        return 1;
    s = S16(hit, 0x20);
    return s >= 0 && (short)(int)F32(u, 0x21C) <= s;
}

/* Aims at the direction held (at `rate` a frame), when it is allowed. */
static inline void aim_held(Unit *u, float rate)
{
    if (can_turn(u) && 0.0001f < HELD_LEN2(u)) {
        F32(u, 0x238) = vu0_angle(F32(u, 0x1D0), F32(u, 0x1D8));
        F32(u, 0x230) = rate;
    } else {
        F32(u, 0x238) = F32(u, 0x54);
        F32(u, 0x230) = 0.0f;
    }
    BIT(u, 0x27C, 0) = 0;
}

/* Turns towards the aim (+0x238) at its rate (+0x230) for `dt` (at once when flag 1 is set),
 * turning the motion's root offset with the unit. */
static inline void turn_to_aim(Unit *u, float dt)
{
    float d = wrap_angle(F32(u, 0x238) - F32(u, 0x54)), a;

    if (fabsf(d) < 0.008726646f) {
        F32(u, 0x54) = F32(u, 0x238);
        return;
    }
    if (BIT(u, 0x27C, 0)) {
        BIT(u, 0x27C, 0) = 0;
        a = d;
    } else {
        float r = F32(u, 0x230), s = -r;

        if (s <= d) {
            if (r < d) {
                s = r;
            } else {
                F32(u, 0x230) = 0.0f;
                s = d;
            }
        }
        a = s * dt;
        if ((U32(ACT(u), 0x18) & 0x800000) == 0) {
            float off[4], m[4][4], r2[4];
            int i;

            off[0] = F32(u, 0x80);
            off[1] = 0.0f;
            off[2] = F32(u, 0x88);
            off[3] = F32(u, 0x8C);
            scratch_unit(m);
            vu0_rot_y(m, a);
            mat_vec(r2, m, off);
            for (i = 0; i < 4; i++)
                F32(u, 0x40 + i * 4) += off[i] - r2[i];
        }
    }
    a = F32(u, 0x54) + a;
    if (PI < a)
        a -= TWO_PI;
    else if (a <= -PI)
        a += TWO_PI;
    F32(u, 0x54) = a;
}

/* The running speed: the officer's (+0x90) + 1.5 in its special state, else func_003B00A0. */
static inline float run_speed(Unit *u)
{
    u8 *hit = PTR(ACT(u), 0x14);

    if (BIT(u, 0x19C, 1) && (U32(ACT(u), 0x18) & 0x8000000) == 0
        && (hit == 0 || (U32(hit, 0x28) & 0x1C) == 0))
        return F32(OFFICER(u), 0x90) + 1.5f;
    return func_003B00A0((u8 *)OFFICER(u));
}

/* The speed index of an item (0x633-0x665 and 0x433-0x485, 0x4A7, 0x4A9). */
static inline u32 item_speed_index(short id)
{
    if (id >= 0x633 && id <= 0x665 && (id & 1))
        return (id - 0x633) / 2;
    if (id >= 0x433 && id <= 0x485 && (id & 1))
        return (id - 0x433) / 2 + 0x3E;
    if (id == 0x4A7)
        return 0x68;
    if (id == 0x4A9)
        return 0x69;
    return 0;
}

/* Moves at `speed` for `dt` along `dir`. */
static inline void move_along(Unit *u, float speed, float dt, float *dir)
{
    int i;

    F32(u, 0x228) = speed * dt;
    for (i = 0; i < 4; i++)
        F32(u, 0x40 + i * 4) += dir[i] * (speed * dt);
}

/* 0x0015C2A0, 0x1B8C bytes. A unit's movement each frame: aiming at the direction held (10 or
 * 5 degrees a frame on foot, the officer's +0x8E on a mount), turning towards the aim, the
 * facing vector, the run (by the weapon's or item's multiplier, along the held direction or the
 * facing), the push of the mount, jumps, gravity and pushes, being held, and the side placement
 * of actions 0x55 / 0x56. */
void func_0015C2A0(Unit *u, float dt)
{
    u8 *act = ACT(u), *hit = PTR(act, 0x14);
    u16 aid = U16(act, 0);
    u32 f;
    u8 c;

    if ((U32(act, 0x18) & 0x4000000) == 0) {
        float rate;

        if (hit == 0 || (U32(hit, 0x28) & 0x100)) {
            int follow;

            f = U32(ACT(u), 0x18);
            if ((f & 0x10000000) == 0) {
                u8 *h = PTR(ACT(u), 0x14);

                if ((h != 0 ? U32(h, 0x28) & 0x100 : 0) == 0)
                    follow = (f & 0x80) || (S32(u, 0x118) == 0x3C
                                            && (aid == 3 || aid == 4 || aid == 5 || aid == 6));
                else
                    follow = 0;
            } else {
                follow = 0;
            }
            if (follow) {
                rate = S32(u, 0x118) < 0x3C
                           ? 0.17453294f
                           : (float)S16(OFFICER(u), 0x8E) * PI / 180.0f;
                aim_held(u, rate);
            }
        } else if (0.0001f < HELD_LEN2(u)) {
            rate = S32(u, 0x118) < 0x3C ? 0.08726647f
                                        : (float)S16(OFFICER(u), 0x8E) * PI / 180.0f;
            aim_held(u, rate);
        } else if (PTR(u, 0x270) == 0) {
            F32(u, 0x238) = F32(u, 0x54);
            F32(u, 0x230) = 0.0f;
            BIT(u, 0x27C, 0) = 0;
        }
    }
    if (BIT(u, 0x27C, 6) == 0) {
        if (!(aid == 1 || aid == 2 || aid == 3 || aid == 4) || U8(u, 0x155) != 0) {
            if (PTR(u, 0x288) == 0)
                turn_to_aim(u, dt);
        } else if (0.0001f < HELD_LEN2(u)) {
            F32(u, 0x238) = vu0_angle(F32(u, 0x1D0), F32(u, 0x1D8));
            F32(u, 0x230) = 0.05235988f;
            BIT(u, 0x27C, 0) = 0;
            if (PTR(u, 0x288) == 0)
                turn_to_aim(u, dt);
        }
    }
    {
        float y = F32(u, 0x54), s, co;

        if (PI < y)
            y -= TWO_PI;
        else if (y <= -PI)
            y += TWO_PI;
        F32(u, 0x54) = y;
        vu0_sincos(y, &s, &co);
        F32(u, 0x70) = s;
        F32(u, 0x78) = co;
        F32(u, 0x74) = 0.0f;
    }
    f = U32(act, 0x18);
    if ((f & 0x20) == 0 || (f & 0x800))
        F32(u, 0x228) = 0.0f;
    else
        func_00155980(dt, u);
    if (S32(u, 0x118) == 0x3C && PTR(u, 0x28C) != 0 && (U8(PTR(u, 0x28C), 0x19C) & 2)
        && (f & 0x20000000) && (U32(PTR(u, 0x28C), 0x13C) & 0x20000)) {
        func_00155310(dt, 20.0f, u);
        goto tail;
    }
    if (U32(act, 0x1C) & 2) {
        float s;

        if (g_00669DB8[0] == 4) {
            s = 14.0f;
        } else if ((U8(u, 0xE8) & 3) >> 1 == 1) {
            float x = F32(u, 0xF0), z = F32(u, 0xF8);

            s = x * x + z * z < 100.0f ? F32(OFFICER(u), 0x94) * 0.75f
                                       : F32(OFFICER(u), 0x94) * 0.25f;
        } else {
            s = F32(OFFICER(u), 0x94);
        }
        func_00155310(dt, s, u);
        goto tail;
    }
    if ((f & 0x100) == 0) {
        if (f & 0x80) {
            if (hit == 0) {
                float spd = run_speed(u), cosa;
                int strafe;

                if (S32(u, 0x118) < 0x3C) {
                    if ((f & 0x10000000) == 0) {
                        strafe = 1;
                    } else {
                        u8 k = U8(DESC(u), 0x1C);
                        float mult;

                        if (k < 0x1A || PLAYER(u) > 1) {
                            mult = k < 0x1A ? g_00406380[k] : 1.0f;
                        } else if (func_001BE9B0(k) != -1) {
                            u32 idx = item_speed_index(func_001BE9B0(k));

                            mult = idx < 0x3E ? g_00406380[idx] : g_00406380[0];
                        } else {
                            mult = 1.0f;
                        }
                        spd = spd * mult;
                        strafe = 0;
                    }
                    cosa = F32(u, 0x1D0) * F32(u, 0x70) + F32(u, 0x1D4) * F32(u, 0x74)
                           + F32(u, 0x1D8) * F32(u, 0x78) + F32(u, 0x1DC) * F32(u, 0x7C);
                    if (!strafe || 0.9999f <= fabsf(cosa))
                        move_along(u, spd, dt, &F32(u, 0x1D0));
                    else
                        move_along(u, spd, dt, &F32(u, 0x70));
                } else {
                    cosa = F32(u, 0x1D0) * F32(u, 0x70) + F32(u, 0x1D4) * F32(u, 0x74)
                           + F32(u, 0x1D8) * F32(u, 0x78) + F32(u, 0x1DC) * F32(u, 0x7C);
                    if (fabsf(cosa) < 0.9999f)
                        move_along(u, spd, dt, &F32(u, 0x70));
                    else
                        move_along(u, spd, dt, &F32(u, 0x1D0));
                }
            } else if (g_00669DB8[0] != 4) {
                func_00155310(dt, run_speed(u) + 3.0f, u);
            }
        }
    } else {
        float k;

        if (S32(u, 0x118) == 0x3C) {
            k = (PTR(u, 0x28C) == 0 || PLAYER(PTR(u, 0x28C)) > 1) ? 0.25f : 0.5f;
        } else {
            u8 kk = U8(DESC(u), 0x1C);

            k = (kk < 0x1A || (0x3D < kk && kk < 0x68) || kk == 'h' || kk == 'i') ? 0.4f : 0.2f;
        }
        k = k * run_speed(u) * dt;
        F32(u, 0x228) = k;
        {
            int i;

            for (i = 0; i < 4; i++)
                F32(u, 0x40 + i * 4) += F32(u, 0x1D0 + i * 4) * k;
        }
    }
tail:
    c = U8(u, 0x27C);
    if (c & 2)
        func_00155360(dt, F32(act, 0x10), u);
    if (BIT(u, 0x19D, 1) || ((U32(act, 0x18) & 0x800) && (U32(act, 0x18) & 0x40) == 0))
        func_00155A80(dt, u);
    if (S16(ACT(u), 0) == 0x62)
        func_00155B20(u);
    if ((S16(ACT(u), 0) == 0x55 || S16(ACT(u), 0) == 0x56) && PTR(u, 0x288) != 0)
        func_00150FD0(u, PTR(u, 0x288), S16(ACT(u), 0));
}

extern int g_0045CC68[2];                /* (small data) the two extra motion slots: 0, 1 */

/* The same for the current action, its description read first. */
static inline int act_last2(AnimUnit *u)
{
    ActRec *act;
    UnitDesc *d;
    ActHit *hit;
    ActRec *acts;
    ActRec *a;
    MotionRec *r;

    d = SW2E_PGET(UnitDesc *, u->desc);
    acts = SW2E_PGET(ActRec *, d->acts);
    act = SW2E_PGET(ActRec *, u->anim.act);
    hit = SW2E_PGET(ActHit *, act->hit);
    if (hit != 0 && (hit->flags & 0x800000))
        return hit->last;
    a = &acts[act->id];
    if (a->flags & 0x40000000)
        r = &((MotionRec *)g_005BA688)[a->motion];
    else if (a->flags & 0x80000000)
        r = &PS2_LOADP(MotionRec *, g_005B50C8[d->weapon])[a->motion];
    else
        r = &PS2_LOADP(MotionRec *, g_005B5078[d->weapon])[a->motion];
    return SW2E_PGET(MotionHead *, r->m)->length - 1;
}

/* Loops the frame back past `end` (counting the loops at +0x220). */
static inline void frame_loop(UnitAct *a, int end, float dt)
{
    if ((float)end < a->frame) {
        if (dt > (float)end)
            a->frame = 0.0f;
        else
            a->frame = a->frame - (float)(end + 1);
        a->loops++;
    }
}

static inline void slot_blend(AnimSlot *s, float dt)
{
    BlendTime *b = &SW2E_PGET(BlendActor *, s->actor)->blend;

    b->left -= dt;
    if (b->left < 0.0001f) {
        b->left = 0.0f;
        b->len = 0.0f;
    }
}

static inline void slot_step(AnimSlot *s, MotionRec *rec, float dt)
{
    int n;

    s->frame += dt;
    n = SW2E_PGET(MotionHead *, rec->m)->length;
    if ((float)n <= s->frame)
        s->frame = (float)(n - 1);
}
static inline void slot_step2(AnimSlot *s, MotionHead *h, float dt)
{
    s->frame += dt;
    if ((float)h->length <= s->frame)
        s->frame = (float)(h->length - 1);
}
static inline void slot_step3(AnimSlot *s, int n, float dt)
{
    s->frame += dt;
    if ((float)n <= s->frame)
        s->frame = (float)(n - 1);
}

/* 0x0015DE30, 0xA54 bytes, matching. Advances the animation by `dt` (times the speed +0x234): the
 * transition first; then the frame, and at the end the next action (+4: a random idle among
 * three when mounted, the queued action, or a loop; actions with flag 0x40 loop four times); the
 * extra motion slots; the extra action (+0x250) and its chain; a rider's frame following its
 * mount (action 0x58). */
void func_0015DE30(Unit *unit, float dt)
{
    AnimUnit *u = (AnimUnit *)unit;
    UnitAct *a = &u->anim;
    ActRec *act = SW2E_PGET(ActRec *, u->anim.act);
    BlendTime *tr = 0;
    int blending, done = 0, end;

    dt = dt * u->anim.speed;
    if (SW2E_PGET(BlendActor *, u->actor) != 0)
        tr = &SW2E_PGET(BlendActor *, u->actor)->blend;
    if (tr != 0 && tr->len > 0.0f)
        blending = 1;
    else
        blending = 0;
    if (blending) {
        tr->left -= dt;
        if (tr->left < 0.0001f) {
            tr->left = 0.0f;
            tr->len = 0.0f;
            a->bits.f5 = 0;
        }
        if (SW2E_PGET(ActRec *, a->act)->slot0 != 0xFFFF) {
            AnimSlot *s = &u->slot[0];

            if (s->on.f2)
                slot_blend(s, dt);
        }
        if (SW2E_PGET(ActRec *, a->act)->slot1 != 0xFFFF) {
            AnimSlot *s = &u->slot[1];

            if (s->on.f2)
                slot_blend(s, dt);
        }
    }
    if (!blending || a->bits.f5) {
        end = act_last(u, SW2E_PGET(ActRec *, u->anim.act));
        a->frame += dt;
        if (act->flags & 0x40) {
            if (a->loops >= 4) {
                func_00156AF0(unit, act->next);
                done = 1;
            } else {
                frame_loop(a, end, dt);
            }
        } else if (u->state == 0x3C && act->next == 0) {
            if ((float)end < a->frame) {
                a->frame = (float)end;
                if (!play_next(u)) {
                    u32 r = (RANDOM() & 0xFFFF) % 100;

                    if (r < 50)
                        func_00156AF0(unit, 0);
                    else if (r < 75)
                        func_00156AF0(unit, 1);
                    else
                        func_00156AF0(unit, 2);
                }
                done = 1;
            }
        } else if (act->next != 0xFFFF && act->id != act->next) {
            if ((float)end < a->frame) {
                a->frame = (float)end;
                if (!play_next(u))
                    func_00156AF0(unit, act->next);
                done = 1;
            }
        } else if (act->next != 0xFFFF) {
            frame_loop(a, end, dt);
        } else {
            if ((float)end < a->frame)
                a->frame = (float)end;
        }
        if (!done) {
            u32 k;

            for (k = 0; k < 2; k++) {
                AnimSlot *s = &u->slot[g_0045CC68[k]];
                MotionRec *rec;

                if (s->on.f2 && (rec = SW2E_PGET(MotionRec *, s->rec)) != 0) {
                    int n = SW2E_PGET(MotionHead *, rec->m)->length;
                    s->frame += dt;
                    if ((float)n <= s->frame)
                        s->frame = (float)(n - 1);
                }
            }
        }
    }
    if (!blending && !a->bits.f5 && SW2E_PGET(ActRec *, a->extra) != 0) {
        end = act_last(u, SW2E_PGET(ActRec *, a->extra));
        a->extra_frame += dt;
        if (SW2E_PGET(ActRec *, a->extra)->next != 0xFFFF
            && SW2E_PGET(ActRec *, a->extra)->id != SW2E_PGET(ActRec *, a->extra)->next) {
            if ((float)end <= a->extra_frame) {
                SW2E_PSET(a->extra, &SW2E_PGET(ActRec *, SW2E_PGET(UnitDesc *, u->desc)->acts)[SW2E_PGET(ActRec *, a->extra)->next]);
                a->extra_frame = 0.0f;
                if (SW2E_PGET(ActRec *, a->extra)->flags & 0x10000000)
                    SW2E_PSET(a->extra, (ActRec *)0);
                if (SW2E_PGET(BlendActor *, u->actor) != 0) {
                    func_00156070(unit);
                    a->bits.f5 = 1;
                }
            }
        } else if ((float)end <= a->extra_frame) {
            a->extra_frame = (float)end;
        }
        if (!(SW2E_PGET(ActRec *, a->act)->flags & 0x10000000)) {
            SW2E_PSET(a->extra, (ActRec *)0);
            a->extra_frame = 0.0f;
            if (SW2E_PGET(BlendActor *, u->actor) != 0) {
                func_00156070(unit);
                a->bits.f5 = 1;
            }
        }
    }
    if (u->player < 2 && u->state < 0x3C && SW2E_PGET(ActRec *, a->act)->id == 0x58
        && SW2E_PGET(BlendActor *, u->actor) != 0 && ANIM_MOUNT(u) != 0) {
        AnimUnit *mount = ANIM_MOUNT(u);

        if (SW2E_PGET(ActRec *, mount->anim.act)->id == 7 || SW2E_PGET(ActRec *, mount->anim.act)->id == 0x13) {
            end = act_last2(u);
            a->frame = dt + mount->anim.frame;
            frame_loop(a, end, dt);
        }
    }
    a->time += dt;
}

/* 0x0015E890, 0x60 bytes, matching. The text of message `k` (*out: 0x100 + k, 0x1D8 + k from 0x28,
 * 0x664 + k from 0x71); 1 for 0xFF (none). */
int func_0015E890(int *out, int k)
{
    if (k < 0x28) {
        *out = k + 0x100;
        return 0;
    }
    if (k < 0x71) {
        *out = k + 0x1D8;
        return 0;
    }
    if (k != 0xFF) {
        *out = k + 0x664;
        return 0;
    }
    return 1;
}

/* 0x0015E8F0, 0x138 bytes, matching. The reaction kind of situation `k` (0-13; some at random); -1 for
 * none. */
int func_0015E8F0(u32 k)
{
    u32 r;
    int v;

    switch (k) {
    case 0:
    case 1:
        r = (RANDOM() & 0xFFFF) % 100;
        if (r < 0x19)
            v = -1;
        else if (r < 0x32)
            v = 1;
        else
            v = 0;
        break;
    case 2:
        r = (RANDOM() & 0xFFFF) % 100;
        if (r < 0x32)
            v = 1;
        else
            v = 0;
        break;
    case 3:
        v = 2;
        break;
    case 4:
        v = 3;
        break;
    case 5:
        v = 1;
        break;
    case 6:
        v = 4;
        break;
    case 7:
        v = 5;
        break;
    case 8:
        v = 6;
        break;
    case 9:
        v = 7;
        break;
    case 10:
        v = 8;
        break;
    case 11:
        v = 9;
        break;
    case 12:
        v = 10;
        break;
    case 13:
        v = 11;
        break;
    default:
        v = -1;
        break;
    }
    return v;
}

extern u8 g_00669FB1[], g_00669FB2[];    /* the players' "hit" voice switches? */
extern int g_0045D2A4;                   /* (small data) slow motion on */
extern int g_0045D2A8;                   /* (small data) timers frozen */

void func_002A6A00(u32 player, int voice);

#define RANDOM_M() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

/* 0x0015EA30, 0x2F4 bytes, matching. The messages and voices of a hit taken: the charged attacks' (by
 * level), a guard break, the hit's own message (+0x1E), and the player's pain voice by damage. */
void func_0015EA30(Unit *u, Unit *v, u8 *hit, short damage, int charged, int special, int quiet)
{
    struct UV15 { u8 pad[0x14E]; u8 player; } *w = (void *)u;
    int said = 0;

    if (g_00669DB8[0] == 4)
        return;
    if (v != 0) {
        if ((w->player < 2 && g_00669FB1[0] != 0) || (PLAYER(v) < 2 && g_00669FB2[0] != 0))
            func_002A6D20(w->player, 0xD);
        if (quiet != 0 && U8(DESC(u), 0x1C) == ':') {
            func_002A6D20(w->player, 0x229);
            said = 1;
        } else {
            int k = U8(v, 0x17E);

            if (U8(v, 0x17F) > 0 && k != 0 && k < 6) {
                if (k == 1) {
                    if (U16(u, 0x15C) <= 0) {
                        func_002A6D20(w->player, 0x233);
                        said = 1;
                    }
                } else if (k == 2) {
                    if (U16(u, 0x172) > 0) {
                        func_002A6D20(w->player, 0x234);
                        said = 1;
                    }
                } else {
                    func_002A6D20(w->player, k + 0x232);
                    said = 1;
                }
            }
        }
    }
    if (!said && hit[0x1E] != 0xFF) {
        int m;

        func_0015E890(&m, hit[0x1E]);
        func_002A6D20(w->player, m);
    }
    if (S32(u, 0x118) < 0x3C && quiet == 0 && special == 0) {
        if (charged != 0) {
            func_002A6A00(w->player, 10);
        } else {
            if (damage < 6)
                func_002A6A00(w->player, 7);
            else if (damage < 0x10)
                { u32 r = RANDOM_M() % 100; u8 p = w->player; func_002A6A00(p, r < 0x28 ? 7 : 8); }
            else if (damage < 0x1F)
                { u32 r = RANDOM_M() % 100; u8 p = w->player; func_002A6A00(p, r < 0x3C ? 8 : 9); }
            else
                func_002A6A00(w->player, 9);
        }
    }
}

/* 0x0015ED30, 0xE0 bytes, matching. Whether message `m` may be shown (0x23C / 0x23F only for the
 * players, or while the players are not in the state that hides them). */
int func_0015ED30(Unit *u, int m)
{
    if (m != 0x23F && m != 0x23C)
        return 1;
    if (PLAYER(u) < 2)
        return 1;
    if (U8(u, 0x154) != 0)
        return 1;
    if (BIT(g_00574DE0[0], 0x19D, 5) && func_003E1F80(PS2_ADDR(u)) != 0)
        return 0;
    if ((g_00669F60[0] & 2) != 0 && BIT(g_00574DE0[1], 0x19D, 5)
        && func_003E1F80(PS2_ADDR(u)) != 0)
        return 0;
    return 1;
}

typedef struct {             /* a unit (the fields its frame function uses) */
    u8 pad0[0x40];
    float pos[4], turn[4];   /* turn[1]: its yaw */
    u8 pad60[0x70];
    u8 cell[0x18];           /* +0xD0 */
    FlagBits bE8;
    u8 padE9[7];
    float carried[4];        /* +0xF0 */
    u8 pad100[0x18];
    int state;               /* +0x118 */
    SW2E_PFIELD(BlendActor *) actor;
    u8 pad120[0x1C];
    u32 controls;            /* +0x13C */
    u8 pad140[0xE];
    u8 player;               /* +0x14E */
    u8 pad14F[8];
    u8 b157;
    u8 pad158[6];
    u16 w15E;
    u8 pad160[8];
    float boost;             /* +0x168 */
    u8 pad16C[6];
    u16 w172;
    u8 pad174[4];
    short officer;           /* +0x178 */
    u8 pad17A[8];
    u8 b182;
    u8 pad183[4];
    u8 b187;
    u8 pad188[2];
    u8 b18A, b18B;
    u8 pad18C[6];
    u16 w192, w194;
    u8 pad196[6];
    Bits8 b19C, b19D, b19E, b19F;
    u8 pad1A0[0x2C];
    short w1CC, w1CE;
    float held[4];           /* +0x1D0 the direction held */
    UnitAct anim;            /* +0x1E0 */
} UnitFrame;

/* The value a global has now (read again each time). */
#define NOW(g) (*(volatile u32 *)(g))

/* The bits 0x1C of an action's hit (0 without a hit). */
static inline u32 hit_bits_1C(ActRec *act)
{
    ActHit *hit = SW2E_PGET(ActHit *, act->hit);

    return hit != 0 ? hit->flags & 0x1C : 0;
}

/* Whether the unit is in its special state with a plain hit. */
static inline int special_plain(UnitFrame *u)
{
    if (!u->b19C.f1 || (SW2E_PGET(ActRec *, u->anim.act)->flags18 & 0x8000000))
        return 0;
    if (hit_bits_1C(SW2E_PGET(ActRec *, u->anim.act)))
        return 0;
    return 1;
}

/* An officer's life and more (record +0x80). */
static inline u8 *officer_life(u8 *rec)
{
    return rec + 0x80;
}

/* An officer's record (0xC0 bytes, the fields used here). */
typedef struct { u8 pad0[0x80]; short w0, w2, w4, w6, life; u8 pad8A[0x2E]; u32 flags, wBC; } OfficerRec;

static inline OfficerRec *unit_officer(UnitFrame *u)
{
    return (OfficerRec *)(g_00693970 + u->officer * 0xC0 + 0x100C0);
}

typedef enum { NO, YES } Yes;
static inline Yes is_slowable(UnitFrame *u)
{
    if (unit_officer(u)->flags & 0x100000)
        return NO;
    return YES;
}

/* Whether the slow motion takes this unit (or the one that holds it) too. */
static inline int is_slowed(UnitFrame *u)
{
    if (NOW(g_00669F60) & 8)
        return 0;
    if (g_0045D2A4 != 0) {
        UnitFrame *w;

        if (u->state == 0x3C && PTR(u, 0x28C) != 0)
            w = (UnitFrame *)PTR(u, 0x28C);
        else
            w = u;
        return is_slowable(w);
    }
    return 0;
}

static inline void set_slowed(UnitFrame *u, s8 on)
{
    u->b19C.f5 = on;
}

/* Whether the action passes frame `k` in this step. */
static inline int at_frame(UnitAct *a, int k, float dt)
{
    float f = (float)k;

    if (!(f < a->frame) && !(a->frame + dt <= f))
        return 1;
    return 0;
}

/* a + b, in (-pi, pi]. */
static inline float wrap_sum(float a, float b)
{
    a = a + b;
    return PI < a ? a - TWO_PI : -PI >= a ? TWO_PI + a : a;
}

/* The unit's timers, and what its hit does to them. */
static inline void unit_timers(UnitFrame *u, float dt)
{
    UnitAct *a = &u->anim;
    ActHit *hit;

    if (u->b19C.f7)
        func_00158E00((Unit *)u, dt);
    hit = SW2E_PGET(ActHit *, SW2E_PGET(ActRec *, a->act)->hit);
    if (u->boost > 0.0001f) {
        u->boost -= dt;
        if (SW2E_PGET(ActRec *, a->act)->flags18 & 0x40)
            u->boost = 0.0f;
        if (u->boost <= 0.0001f) {
            u->boost = 0.0f;
            u->b18B = 0;
        }
    }
    if (hit != 0 && (hit->flags2 & 0x80000) && at_frame(&u->anim, hit->start, dt)) {
        u->boost = 600.0f;
        if (func_00273A20((u8 *)u) != 0)
            u->boost *= 1.2f;
        if (hit->flags2 & 0x20)
            u->b18B = 2;
        else if (hit->flags2 & 0x10)
            u->b18B = 1;
        else
            u->b18B = 0;
    }
    if (g_0045D2A8 == 0 && (NOW(g_00669F60) & 0x2800000) == 0) {
        if (u->w15E > 0) {
            if (u->b19D.f6 || u->b19D.f7)
                func_00244430((u8 *)u);
            u->w15E--;
            if (u->w15E == 0) {
                u->b19E.f1 = 0;
                u->b19D.f6 = 0;
                u->b19D.f7 = 0;
                u->b19E.f0 = 0;
                u->b19E.f3 = 0;
            }
        }
        if (u->b187 != 0) {
            u->b187--;
            if (u->b187 == 0)
                u->b18A = 0;
        }
        if (u->w192 != 0)
            u->w192--;
        if (u->w194 != 0) {
            u->w194--;
            if (u->w194 == 0)
                u->b157 = 0;
        }
        if (u->w1CC != -1 || u->w1CE != -1) {
            func_002444B0(PS2_ADDR(u));
            if (!u->b19C.f1) {
                u->w1CC = -1;
                u->w1CE = -1;
            }
        }
    }
    if (u->b19E.f2 && func_0016C070((u8 *)u) == 0
        && (SW2E_PGET(ActRec *, a->act)->flags18 & 0x800))
        func_002450D0((u8 *)u);
}

/* Whether the actor is in a transition. */
static inline int is_blending(UnitFrame *u)
{
    BlendActor *actor = SW2E_PGET(BlendActor *, u->actor);

    if (actor != 0 && actor->blend.len > 0.0f)
        return 1;
    return 0;
}

/* The messages and voices at the action's frames (+0xC-0xF of the action, +0x1A of its hit). */
static inline void unit_messages(UnitFrame *u, float dt)
{
    UnitAct *a = &u->anim;
    ActRec *act = SW2E_PGET(ActRec *, a->act);
    ActHit *hit = SW2E_PGET(ActHit *, act->hit);
    int m;

    if (g_00669DB8[0] == 4)
        return;
    if (act->text0_at != 0xFF && at_frame(a, act->text0_at, dt)) {
        func_0015E890(&m, act->text0);
        if (func_0015ED30((u8 *)u, m) != 0)
            func_002A6D20(u->player, m);
    }
    if (act->text1_at != 0xFF && at_frame(a, act->text1_at, dt)) {
        func_0015E890(&m, act->text1);
        if (func_0015ED30((u8 *)u, m) != 0)
            func_002A6D20(u->player, m);
    }
    if (u->state < 0x3C && !u->b19C.f7 && hit != 0 && hit->say_at != 0xFF
        && at_frame(a, hit->say_at, dt)) {
        if (hit->say == 0xE) {
            if (u->player >= 2)
                func_002A6A00(u->player, 0x16);
        } else {
            int k = func_0015E8F0(hit->say);

            if (k != -1)
                func_002A6A00(u->player, k);
        }
    }
}

/* The push the unit is given (+0xD0: on, +0xF0 its speed), while it does not walk. */
static inline void unit_carried(UnitFrame *u, float dt)
{
    u8 *cell = u->cell;
    float d[4];

    if (((FlagBits *)(cell + 0x18))->f1 && !(SW2E_PGET(ActRec *, u->anim.act)->flags18 & 0x20)) {
        v4_scale(d, cell + 0x20, dt);
        d[3] = 0.0f;
        d[1] = 0.0f;
        v4_add(u->pos, u->pos, d);
    }
}

/* 0x0015EE10, 0xD40 bytes. A unit each frame (`dt`, scaled by `dt2`): its time scale (special
 * state, slow motion, being slowed, the players' boosts, stuns; at most 1.44), the controls
 * cleared when it cannot act, the action control, the timers (+0x15E, +0x168, +0x187...), the
 * velocity +0x1E0, the next action, messages and voices at the action's frames, the animation,
 * effects, movement, bodyguards, and the players' camera and path records. */
void func_0015EE10(float dt, float dt2, UnitFrame *u)
{
    UnitAct *a = &u->anim;
    float step = dt;
    float speed = dt;
    u32 f;

    if ((NOW(g_00669F60) & 0x800000) == 0) {
        u->b19C.f5 = 0;
        if (special_plain(u)) {
            speed *= func_00271360(u->b182);
        } else if (is_slowed(u)) {
            speed *= g_0045CC7C;
            set_slowed(u, speed < 0.9999f);
        } else if (u->b187 != 0) {
            u8 k = u->b18A;

            speed *= k == 1 ? 0.3f : k == 2 ? 0.2f : k == 3 ? 0.1f : 1.0f;
        }
        if (u->player < 2 && u->boost > 0.0001f && SW2E_PGET(ActHit *, SW2E_PGET(ActRec *, u->anim.act)->hit) != 0) {
            speed *= 1.1f;
            if (func_00273A20((u8 *)u) != 0)
                speed *= 1.1f;
        }
        if (u->w172 > 0)
            speed *= func_0029FB30((u8 *)u);
        if (!(speed <= 1.44f))
            step = 1.44f;
        else
            step = speed;
    }
    a->step2 = step;
    a->step = step;
    step *= dt2;
    if (NOW(g_00669F60) & 0x80000)
        u->controls &= 0x3C000000;
    f = NOW(g_00669F60);
    if ((f & 0xC) && (f & 0x4000000)) {
        u->controls = 0;
        v4_copy(u->held, VEC_ZERO);
    } else {
        u8 *life = officer_life((u8 *)unit_officer(u));

        if (u->b19C.f1 && S16(life, 8) == 0) {
            u->controls &= 0x3C000000;
        } else if (S16(life, 2) == 0) {
            u->controls = 0;
            v4_copy(u->held, VEC_ZERO);
        }
    }
    if (func_0015ABD0((Unit *)u, step) == 0) {
        a->bits.f6 = 0;
        return;
    }
    unit_timers(u, step);
    /* its own speed: towards the direction held, up to 5 (8 to its back left in action 0x61) */
    {
        ActRec *act = SW2E_PGET(ActRec *, u->anim.act);
        u32 flags = act->flags18;
        float *v = u->anim.walk;

        if ((flags & 0x20) && !(flags & 0x800)) {
            if (act->id == 0x61) {
                float *z = &v[2], y = wrap_sum(-2.3561945f, u->turn[1]);

                f_sincos(y, &v[0], z);
                v[1] = 0.0f;
                v4_scale(v, v, 8.0f);
            } else {
                float d[4], len;

                v4_scale(d, u->held, 0.2f * step);
                v4_add(v, v, d);
                len = v_distxz(v, VEC_ZERO);
                if (len > 5.0f) {
                    v4_div(v, v, len);
                    v4_scale(v, v, 5.0f);
                }
            }
        } else {
            v[0] = 0.0f;
            v[2] = 0.0f;
        }
    }
    if (g_00669DB8[0] == 4)
        func_003E9380((u8 *)u);
    func_0015BEA0((Unit *)u, step);
    if (!u->b19C.f7 && !is_blending(u))
        unit_messages(u, step);
    if (!a->bits.f6)
        func_0015DE30((Unit *)u, step);
    func_001596F0((Unit *)u, step);
    func_0015C2A0((Unit *)u, step);
    if (u->b19C.f7)
        func_00158FB0((Unit *)u, step);
    unit_carried(u, step);
    if (u->player < 2) {
        if (((u->controls & 0x10) || (u->controls & 0x400)) && func_0016C020((u8 *)u) != 0)
            func_00162130((int *)g_005B49E0[u->player]);
        if (func_00158D90((u8 *)u) != 0)
            func_0016C810(a->frame, u->player, u->pos, u->turn,
                          u->held, SW2E_PGET(ActRec *, a->act)->id, a->bits.f1);
        else
            func_0016C7A0(u->player);
    }
    a->bits.f6 = 0;
}

/* 0x0015FB50, 0x1C bytes, matching. */
void func_0015FB50(Unit *u, u16 id)
{
    func_00156AF0(u, id);
}

/* 0x0015FB70, 0x54 bytes, matching. Ends the struggle the unit is in (as the holder, or held: both
 * knocked out). */
void func_0015FB70(Unit *u)
{
    Unit *h = 0;
    u8 *s = (u8 *)u + 0x1E0;

    if (PTR(u, 0x280) != 0)
        h = u;
    else if (PTR(s, 0xA4) != 0)
        h = (Unit *)PTR(s, 0xA4);
    if (h != 0)
        func_00157B60(h, 3, 3);
}

/* 0x0015FBD0, 0x1A0 bytes, matching. Locks on to `t` (when the action allows it): at once without a
 * target, else when `t` is nearer the unit's facing than the current one. (The target's own
 * +0x270 is set to itself, as in the original.) */
void func_0015FBD0(Unit *u, Unit *t)
{
    UnitMove *m = MOVE(u);

    if (U32(ACT(u), 0x1C) & 0x20)
        return;
    if (PTR(m, 0x90) != 0) {
        float c[4], d[4], a1, a2;

        {
            u8 *o = PTR(m, 0x90) + 0x40;

            v4_sub(c, o, u + 0x40);
        }
        v4_sub(d, t + 0x40, u + 0x40);
        a1 = wrap_angle(angle_xz(c[0], c[2]) - F32(u, 0x54));
        a2 = wrap_angle(angle_xz(d[0], d[2]) - F32(u, 0x54));
        if (f_abs(a1) > f_abs(a2)) {
            PTR_SET(m, 0x90, t);
            PTR_SET(t, 0x270, t);
        }
    } else {
        PTR_SET(m, 0x90, t);
        PTR_SET(t, 0x270, t);
    }
}

/* 0x0015FD70, 0x20 bytes, matching. Clears a description (0x20 bytes). */
void func_0015FD70(void *d)
{
    func_001185E0(d, 0x20, 0);
}

/* 0x0015FD90, 0xC8 bytes, matching. Sets a unit description up from its file (header: +8 actions, +0xC
 * hits): the actions (0x20 bytes, from +0x10) get their hit (+0x14) from the hit records (0x30
 * bytes, +2 the action); weapon kind `kind`. 0 when the file was already set up. */
typedef struct { u32 file, hdr, acts, hits; } DescHead;
#define DH_HDR(d) ((u32 *)PS2_PTR((d)->hdr))

int func_0015FD90(u32 *file, u8 *desc, u8 kind)
{
    DescHead *d = (DescHead *)desc;
    u32 *p, *h, i;

    d->file = PS2_ADDR(file);
    d->hdr = PS2_ADDR(file);
    if (file[0] != 0)
        return 0;
    p = file + 4;
    d->acts = PS2_ADDR(p);
    h = p + DH_HDR(d)[2] * 0x20 / 4;
    for (i = 0; i < DH_HDR(d)[2]; i++, p += 8)
        p[5] = 0;
    d->hits = PS2_ADDR(h);
    for (i = 0; i < DH_HDR(d)[3]; i++, h += 0xC)
        PTR_SET((u8 *)PS2_PTR(d->acts) + U16(h, 2) * 0x20, 0x14, (u8 *)h);
    BIT(desc, 0x10, 0) = 1;
    U8(desc, 0x1C) = kind;
    return 1;
}
