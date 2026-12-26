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
#include "sw2e_mem.h"
#include "sw2e_protos.h"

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

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define BIT(o, off, n) (((Bits8 *)((u8 *)PS2_ANYPTR(o) + (off)))->f##n)

float sqrtf(float x);
float vu0_angle(float x, float z);
void vu0_sincos(float a, float *s, float *c);     /* VU0 micro subroutine 0x20 */               /* VU0 micro subroutine 0x30 (atan2?) */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70: rotation about Y */

extern u8 g_005B5078[][0xD0];            /* per weapon kind: motion tables (+0, +0x10, +0x20, +0x50) */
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

/* 0x00150FD0, 0x1E8 bytes. Places a unit beside `other`: on its left or right (`side` 0x55:
 * left; 0xFFFF: the side it already is on), 100 units aside, 2.3 up, 11.9 ahead, facing as it does.
 * Whether it went left (?). */
int func_00150FD0(Unit *u, Unit *other, u16 side)
{
    float d[4], m[4][4], off[4], v[4];
    int left, i, k;

    for (i = 0; i < 4; i++)
        d[i] = F32(u, 0x40 + i * 4) - F32(other, 0x40 + i * 4);
    if (side == 0xFFFF) {
        float a = vu0_angle(d[0], d[2]) - F32(other, 0x54);

        if (PI < a)
            a -= TWO_PI;
        else if (a < -PI)
            a += TWO_PI;
        left = !(0.0f <= a);
    } else {
        left = side == 0x55;
    }
    off[0] = left ? -100.0f : 100.0f;
    off[1] = 2.3260002f;
    off[2] = 11.947499f;
    off[3] = 0.0f;
    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i][k] = ((float *)PS2_PTR(0x70000000))[i * 4 + k];
    vu0_rot_y(m, F32(other, 0x54));
    for (k = 0; k < 4; k++)
        v[k] = m[0][k] * off[0] + m[1][k] * off[1] + m[2][k] * off[2] + m[3][k] * off[3];
    for (k = 0; k < 4; k++)
        F32(u, 0x40 + k * 4) = F32(other, 0x40 + k * 4) + v[k];
    F32(u, 0x54) = F32(other, 0x54);
    F32(u, 0x238) = F32(other, 0x54);
    BIT(u, 0x27C, 0) = 1;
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

typedef struct { u32 w[4]; } __attribute__((aligned(16))) UQ16;   /* a quadword (lq/sq copies) */

/* 0x00151DE0, 0xC4 bytes. A fall at speed 14 or more in the air: action 0x30 / 0x31, moving
 * along `v`, speed divided by 16. */
int func_00151DE0(Unit *u, const u32 *v)
{
    u32 f = U32(ACT(u), 0x18);
    struct {
        u8 pad0[0x10];
        UQ16 move;           /* +0x10 */
        u8 pad20[0x24];
        float fall;          /* +0x44 */
        u8 pad48[4];
        float speed;         /* +0x4C */
    } *m = (void *)((u8 *)u + 0x1E0);

    if ((f & 0x20) == 0 || (f & 0x800) == 0)
        return 0;
    if (m->speed < 14.0f)
        return 0;
    if (f & 0x1000000)
        func_00156AF0(u, 0x31);
    else
        func_00156AF0(u, 0x30);
    m->move = *(const UQ16 *)v;
    m->speed = m->speed / 16.0f;
    m->fall = 0.0f;
    return 1;
}

/* Turns a unit to face away from `dir` (flattened and normalised in place), pushed along it. */
static inline void unit_face_hit(Unit *u, float *dir)
{
    float len;
    int i;

    dir[1] = 0.0f;
    len = SW2E_NZ(sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] + dir[3] * dir[3]));
    for (i = 0; i < 4; i++)
        dir[i] = dir[i] / len;
    F32(u, 0x238) = vu0_angle(dir[0], dir[2]);
    BIT(u, 0x27C, 0) = 1;
    for (i = 0; i < 4; i++)
        F32(u, 0x1F0 + i * 4) = dir[i] * -1.0f;
}

/* 0x00151EB0, 0x2D8 bytes. Reacts to hit `hit` coming along `dir`: a random reaction among five
 * (the last, 44, knocks the unit back), or the hit's own reaction with its push (+8) and lift
 * (+9); `base` is added to the reaction. */
int func_00151EB0(Unit *u, u8 *hit, u32 base, float *dir)
{
    u16 a = U16(hit, 0xC);
    u8 *act = PTR(DESC(u), 8) + a * 0x20;

    if ((U32(act, 0x18) & 0x400) == 0) {
        u32 r = RANDOM() % 5;

        if (g_004063E8[r] == 44) {
            unit_face_hit(u, dir);
            F32(u, 0x22C) = 10.0f;
        }
        func_00156AF0(u, ((base & 0xFF) + g_004063E8[r]) & 0xFFFF);
        if (g_004063E8[r] == 44) {
            F32(u, 0x224) = 8.0f;
            BIT(u, 0x27C, 1) = 1;
        }
    } else {
        unit_face_hit(u, dir);
        F32(u, 0x22C) = (float)(s8)hit[8];
        func_00156AF0(u, (a + (base & 0xFF)) & 0xFFFF);
        if ((s8)hit[9] != 0 && (U32(act, 0x18) & 0x20)) {
            F32(u, 0x224) = (float)(s8)hit[9];
            BIT(u, 0x27C, 1) = 1;
        }
    }
    if (PLAYER(u) < 2)
        func_00158CD0(u, 4);
    return 1;
}

/* 0x00152190, 0xC0 bytes. Knocked down: pushed backwards, action 0x76 / 0x77, 30 frames on the
 * ground, lifted by the hit's +0x14. */
int func_00152190(Unit *u, u8 *act, u8 *hit)
{
    int i;

    for (i = 0; i < 4; i++)
        F32(u, 0x1F0 + i * 4) = F32(u, 0x70 + i * 4) * -1.0f;
    F32(u, 0x22C) = 0.0f;
    func_00156AF0(u, (U32(act, 0x18) & 0x1000000) == 0 ? 0x76 : 0x77);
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

/* 0x00152560, 0x2E0 bytes. Whether `u` guards against `v`'s hit coming along `dir`: not while
 * protected or busy; `v`'s guard-break chance; a weapon kind ':' with no guard left; only in a
 * guarding action, facing the hit, and not against a much stronger attacker. *out is set when
 * the guard is a special one (func_00272E40). */
int func_00152560(Unit *u, Unit *v, u8 *hit, float *dir, int *out)
{
    u32 f;
    u8 *rv, *ru;
    float a, b;

    *out = 0;
    if (v == 0 || (U32(ACT(v), 0x1C) & 0x8000000))
        return 0;
    if ((U32(hit, 0x28) & 0x4000000) || BIT(u, 0x19D, 3))
        return 0;
    if (func_003E2DC0(PS2_ADDR(v)) != 0) {
        u32 p = func_003E2FE0(PS2_ADDR(v));

        if (RANDOM() % 100 < p)
            return 0;
    }
    if (func_001D0FF0(u, v, hit, dir) != 0)
        return 1;
    if (U8(DESC(u), 0x1C) == ':' && S16(u, 0x1B8) < 1)
        return 0;
    f = U32(ACT(u), 0x18);
    if (((f & 2) == 0 || (U32(u, 0x13C) & 0x80000) == 0) && (f & 0x10) == 0)
        return 0;
    rv = (g_00693970 + S16(v, 0x178) * 0xC0 + 0x100C0);
    ru = (g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0);
    a = func_003AFE50(rv);
    b = func_003AFF70(ru);
    if (4.0f <= a / b) {
        a = func_003AFE50(rv);
        b = func_003AFF70(ru);
        if ((float)hit[4] * a / b < 80.0f)
            return 0;
    }
    if (func_00272E40(u) != 0) {
        *out = 1;
        return 1;
    }
    return F32(u, 0x70) * dir[0] + F32(u, 0x74) * dir[1] + F32(u, 0x78) * dir[2]
           + F32(u, 0x7C) * dir[3] > 0.0f;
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

/* Wraps an angle into (-pi, pi]. */
static inline float wrap_angle(float a)
{
    if (PI < a)
        a -= TWO_PI;
    else if (a < -PI)
        a += TWO_PI;
    return a;
}

/* 0x00152840, 0x6A0 bytes. Whether `u`'s current hit and `v`'s hit `hit` clash: 0 no; 1 they
 * face each other within 200 units (a weapon lock); 2 / 3 one of them wins (by their officers'
 * flags, their attacks' kinds or a special state); 4 neither. */
int func_00152840(Unit *u, Unit *v, u8 *hit)
{
    u8 *e = PTR(ACT(u), 0x14);
    u32 fu, fv;
    float d[4];

    if (g_00669DB8[0] == 4)
        return 0;
    if (v == 0 || hit == 0)
        return 0;
    if (S32(v, 0x118) > 0x3B || S32(u, 0x118) > 0x3B)
        return 0;
    if (U32(hit, 0x28) & 0x40000000)
        return 0;
    if (e == 0 || (s8)U8(u, 0x19C) < 0 || (s8)U8(v, 0x19C) < 0)
        return 0;
    if (BIT(u, 0x19C, 1) == 0 && BIT(v, 0x19C, 1) == 0) {
        u8 *e2;

        if (e == 0 || F32(u, 0x21C) < (float)e[5] || (float)e[6] < F32(u, 0x21C))
            return 0;
        e2 = PTR(ACT(v), 0x14);
        if (e2 == 0 || F32(v, 0x21C) < (float)e2[5] || (float)e2[6] < F32(v, 0x21C))
            return 0;
    }
    if ((U8(u, 0xE8) & 3) >> 1 == 1 || (U8(v, 0xE8) & 3) >> 1 == 1)
        return 0;
    if (U32(hit, 0x2C) & 0x400)
        return 0;
    if (BIT(v, 0x27C, 2))
        return 0;
    if (BIT(u, 0x19E, 2) || BIT(v, 0x19E, 2))
        return 0;
    if ((U32(ACT(u), 0x18) & 0x8000020) || (U32(ACT(v), 0x18) & 0x8000020))
        return 2;
    fu = U32(OFFICER(u), 0xB8) & 0x26C;
    fv = U32(OFFICER(v), 0xB8) & 0x26C;
    if (fu != 0 && fv == 0)
        return 2;
    if (fu == 0 && fv != 0)
        return 3;
    if (fu == 0 || fv == 0) {
        if (fu == 0 && fv == 0) {
            u32 ku = U32(e, 0x28) & 0x1C, kv = U32(hit, 0x28) & 0x1C;

            if (ku != 0 && kv == 0)
                return 2;
            if (kv != 0 && ku == 0)
                return 3;
            if (kv == 0 && ku == 0)
                return 4;
        }
    } else {
        if (BIT(u, 0x19C, 1) && BIT(v, 0x19C, 1) == 0)
            return 2;
        if (BIT(v, 0x19C, 1) && BIT(u, 0x19C, 1) == 0)
            return 3;
    }
    if (BIT(u, 0x19C, 1) == 0 && BIT(v, 0x19C, 1) == 0) {
        if ((U32(hit, 0x28) & 2) == 0 || (U32(e, 0x28) & 2) == 0)
            return 0;
        if ((U32(hit, 0x28) & 1) || (U32(e, 0x28) & 1))
            return 0;
    }
    for (fu = 0; fu < 4; fu++)
        d[fu] = F32(v, 0x40 + fu * 4) - F32(u, 0x40 + fu * 4);
    if (fabsf(d[1]) < 20.0f && d[0] * d[0] + d[2] * d[2] < 40000.0f) {
        float a = vu0_angle(d[0], d[2]);
        float f = wrap_angle(a - F32(u, 0x54));

        if (fabsf(f) < 0.7853982f) {
            f = a + PI;
            if (PI < f)
                f -= TWO_PI;
            else if (f <= -PI)
                f += TWO_PI;
            f = wrap_angle(f - F32(v, 0x54));
            if (fabsf(f) < 0.7853982f)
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

/* A direction flattened and normalised in place. */
static inline void flat_normalise(float *dir)
{
    float len;
    int i;

    dir[1] = 0.0f;
    len = SW2E_NZ(sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] + dir[3] * dir[3]));
    for (i = 0; i < 4; i++)
        dir[i] = dir[i] / len;
}

/* 0x00153110, 0x80 bytes. Turns towards `dir` and goes on to the next action. */
void func_00153110(Unit *u, float *dir)
{
    flat_normalise(dir);
    F32(u, 0x238) = func_00136E00(dir[0], dir[2]);
    func_00151CF0(u);
}

/* 0x00153190, 0x1C bytes, matching. */
void func_00153190(Unit *u)
{
    func_00156AF0(u, 0x78);
}

/* 0x001531B0, 0x78 bytes. Lifted and pushed back (action 0x2A). */
void func_001531B0(Unit *u)
{
    int i;

    for (i = 0; i < 4; i++)
        F32(u, 0x1F0 + i * 4) = F32(u, 0x70 + i * 4) * -1.0f;
    F32(u, 0x22C) = 3.0f;
    func_00156AF0(u, 0x2A);
    F32(u, 0x224) = 10.0f;
    BIT(u, 0x27C, 1) = 1;
}

/* 0x00153230, 0x3D4 bytes. Blocks hit `hit` from `v` coming along `dir` for `damage`: the guard
 * sound and spark, the guard action (0x10, or 100 for a guard break), the push, and the hit
 * stop (the animation slowed by the damage). 0 for a guard break. */
int func_00153230(Unit *u, Unit *v, u8 *hit, float *dir, short damage, int keep_dir,
                  int no_action)
{
    int ret = 1, special, action, snd;
    float got;

    flat_normalise(dir);
    if (keep_dir == 0)
        F32(u, 0x238) = func_00136E00(dir[0], dir[2]);
    if (U32(ACT(u), 0x18) & 0x8000000) {
        func_0027A080(500.0f, u + 0x90, 2, 0x10);
        if (no_action == 0)
            func_00156AF0(u, 0x5D);
        goto end;
    }
    special = v == 0 ? 0 : func_00272ED0(u, v);
    if ((U32(hit, 0x28) & 0x8000000) == 0 || U8(u, 0x157) != 0 || S16(u, 0x194) != 0) {
        action = 0x10;
        snd = 2;
    } else {
        action = 100;
        g_70000D60 = 1;
        func_001C7FC0(6, PS2_ADDR(u + 0x90), PS2_ADDR(dir), func_0016C040(u) == 0 ? 0 : 0x200);
        snd = (U32(hit, 0x28) & 0x40000000) == 0 ? 3 : 0;
        ret = 0;
    }
    func_0027A080(500.0f, u + 0x90, snd, 0x10);
    if (no_action == 0)
        func_00156AF0(u, action);
    BIT(u, 0x19D, 1) = 1;
    {
        int i;

        for (i = 0; i < 4; i++)
            F32(u, 0x1F0 + i * 4) = dir[i] * -1.0f;
    }
    F32(u, 0x22C) = (float)(s8)hit[7];
    if (special == 0) {
        u8 *d = DESC(u);
        u8 *a = PTR(d, 8) + U16(ACT(u), 0) * 0x20;
        u8 **r;
        int k;

        if ((U32(a, 0x1C) & 0x40000000) == 0) {
            if ((U32(a, 0x1C) & 0x80000000) == 0)
                r = (u8 **)(PS2_LOADP(u8 *, (g_005B5078[U8(d, 0x1C)])) + U16(a, 2) * 0x20);
            else
                r = (u8 **)(PS2_LOADP(u8 *, (g_005B5078[U8(d, 0x1C)] + 0x50)) + U16(a, 2) * 0x20);
        } else {
            r = (u8 **)(g_005BA688 + U16(a, 2) * 0x20);
        }
        k = damage / 2;
        if (k > 10)
            k = 10;
        F32(u, 0x234) = (float)S32(PS2_LOADP(u8 *, r), 8) / (float)(S32(PS2_LOADP(u8 *, r), 8) + (short)k / 2);
    } else {
        F32(u, 0x234) = 1.5f;
    }
end:
    if (func_00273770(u, damage, &got) != 0)
        func_0016C180(got, u);
    if (U8(DESC(u), 0x1C) == ':')
        S16(u, 0x1B8) -= damage;
    return ret;
}

/* Knocked back along `dir` by hit `hit` (action record `act`). */
static inline void unit_knock(Unit *u, u8 *hit, u8 *act, float *dir)
{
    int i;

    flat_normalise(dir);
    for (i = 0; i < 4; i++)
        F32(u, 0x1F0 + i * 4) = dir[i] * -1.0f;
    if ((U32(act, 0x18) & 0x20) == 0) {
        F32(u, 0x22C) = 12.0f;
        F32(u, 0x224) = 10.0f;
        BIT(u, 0x27C, 1) = 1;
    } else {
        F32(u, 0x22C) = (float)(s8)hit[10];
        if ((s8)hit[0xB] != 0) {
            F32(u, 0x224) = (float)(s8)hit[0xB];
            BIT(u, 0x27C, 1) = 1;
        }
    }
}

/* 0x00153610, 0x380 bytes. Knocked off (reaction 0x2C + `base`): on foot at once; on a mount
 * (+0x288) only when the attacker's hit (`other`, +0xB8) unseats riders or the mount is spent,
 * else reaction 0x5E (or, with `quiet`, a timer and *out = 1). 1 when knocked off. */
int func_00153610(Unit *u, u8 *hit, u32 base, float *dir, u8 *other, int quiet, int *out)
{
    u8 *act = PTR(DESC(u), 8) + U16(hit, 0xC) * 0x20;

    if ((U32(ACT(u), 0x18) & 0x8000000) == 0) {
        func_00156AF0(u, (base & 0xFF) + 0x2C);
        unit_knock(u, hit, act, dir);
        return 1;
    } else {
        Unit *mount = PTR(u, 0x288);
        u32 f = U32(other, 0xB8) & 0x800;
        int live = 0;

        if (f == 0)
            live = S16(OFFICER(mount), 0x82);
        else
            live = 1;
        if ((U32(other, 0xB8) & 2) == 0 && live != 0) {
            if (quiet == 0) {
                func_00156AF0(u, (base & 0xFF) + 0x5E);
            } else {
                F32(u, 0x244) = 5.0f;
                *out = 1;
            }
            return 0;
        }
        if (f == 0) {
            if ((U32(ACT(mount), 0x18) & 0x40020) == 0)
                func_00156AF0(mount, 8);
        } else {
            func_00156AF0(mount, (RANDOM() & 1) + 0x18);
            func_001CCFA0(mount);
        }
        func_00156AF0(u, (base & 0xFF) + 0x2C);
        unit_knock(u, hit, act, dir);
        return 1;
    }
}

extern u8 g_00574DE0[][0x630];           /* the units (0x630 bytes each); the players' bodyguards from 0x89 */
extern u8 g_005B7120[];                  /* the description used once a unit's guard is broken */

void func_0015EA30(Unit *u, Unit *v, u8 *hit, short damage, int charged, int special, int quiet);

/* The current action's motion record (the weapon kind's tables, or the shared ones). */
static inline u8 *unit_motion(Unit *u)
{
    u8 *d = DESC(u);
    u8 *a = PTR(d, 8) + U16(ACT(u), 0) * 0x20;
    u8 *r;

    if ((U32(a, 0x1C) & 0x40000000) != 0)
        r = g_005BA688 + U16(a, 2) * 0x20;
    else if ((U32(a, 0x1C) & 0x80000000) != 0)
        r = PS2_LOADP(u8 *, (g_005B5078[U8(d, 0x1C)] + 0x50)) + U16(a, 2) * 0x20;
    else
        r = PS2_LOADP(u8 *, (g_005B5078[U8(d, 0x1C)])) + U16(a, 2) * 0x20;
    return PS2_LOADP(u8 *, r);
}

/* Pushed back along `dir` (flattened and normalised in place), at the hit's speed (+8). */
static inline void unit_push(Unit *u, u8 *hit, float *dir)
{
    int i;

    flat_normalise(dir);
    for (i = 0; i < 4; i++)
        F32(u, 0x1F0 + i * 4) = dir[i] * -1.0f;
    F32(u, 0x22C) = (float)(s8)hit[8];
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

/* 0x00153AB0, 0x78 bytes. Only pushed back (while stunned). */
void func_00153AB0(Unit *u, u8 *hit, float *dir)
{
    unit_push(u, hit, dir);
}

/* 0x00153B30, 0x104 bytes. Stunned by `v` (action 0x13) for its level x 60 frames. */
void func_00153B30(Unit *u, Unit *v, u8 *hit, float *dir)
{
    unit_push(u, hit, dir);
    func_00156AF0(u, 0x13);
    S16(u, 0x15C) = 0;
    U16(u, 0x172) = U8(v, 0x17F) * 0x3C;
    U16(u, 0x174) = U8(v, 0x17F) * 0x3C;
    func_00253300(U8(v, 0x17F) < 3 ? 0xF : 0x10, u);
}

/* 0x00153C40, 0x160 bytes. Hit in the air: the hit's air reaction (+0xE, swapped as above),
 * speed +0xA, lift +0xB. */
void func_00153C40(Unit *u, u8 *hit, float *dir, u16 base)
{
    u16 b;
    int i;

    flat_normalise(dir);
    for (i = 0; i < 4; i++)
        F32(u, 0x1F0 + i * 4) = dir[i] * -1.0f;
    F32(u, 0x22C) = (float)(s8)hit[10];
    b = U16(hit, 0xE) + (base & 0xFF);
    if (g_00669DB8[0] != 4 && U8(OFFICER(u), 0xAB) != 0) {
        if (b == 0x22)
            b = 0x13;
        else if (b == 0x23)
            b = 0x14;
    }
    func_00156AF0(u, b);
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

#define VEC_ZERO ((float *)PS2_PTR(0x700000C0))   /* (0, 0, 0, 0) in the scratchpad */

/* 0x00155140, 0x118 bytes. Grabs `v` with hit `hit`: the follow-up action, facing `target`
 * (+0x1D0), and the hold (+0x280 / +0x284, the hit's two bytes for the held one). */
void func_00155140(Unit *u, Unit *v, u8 *hit, const float *target)
{
    u16 a = U16(ACT(u), 0);
    u8 *r = PTR(DESC(u), 0xC);
    int n = S32(PTR(DESC(u), 4), 0xC), i;
    float d[4], len;

    for (i = 0; i < n; i++, r += 0x30) {
        if (U16(r, 0x26) == a) {
            a = U16(r, 2);
            break;
        }
    }
    d[0] = target[0] - F32(u, 0x90);
    d[1] = 0.0f;
    d[2] = target[2] - F32(u, 0x98);
    d[3] = 0.0f;
    len = SW2E_NZ(sqrtf(d[0] * d[0] + d[2] * d[2]));
    for (i = 0; i < 4; i++)
        F32(u, 0x1D0 + i * 4) = d[i] / len;
    func_00156AF0(u, a);
    func_001649C0(u);
    func_001649C0(v);
    PTR_SET(u, 0x280, v);
    PTR_SET(v, 0x284, u);
    U8(v, 0x275) = hit[8];
    U8(v, 0x276) = hit[9];
}

/* 0x00155260, 0xAC bytes. Thrown along `v` (the hit's speed +8, lift +9, reaction +0x10). */
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16U;   /* a quadword (lq/sq copies) */

void func_00155260(Unit *u, u8 *hit, const u32 *v)
{
    float *m = (float *)((u8 *)u + 0x1E0);
    Q16U *d = (Q16U *)&m[4];

    BIT(u, 0x27C, 0) = 1;
    *d = *(const Q16U *)v;
    m[0x13] = (float)(s8)hit[8];
    *(Q16U *)((u8 *)u + 0x1D0) = *d;
    func_00156AF0(u, U16(hit, 0x10));
    if ((s8)hit[9] != 0) {
        F32(u, 0x224) = (float)(s8)hit[9];
        ((Bits8 *)(u + 0x27C))->f1 = 1;
    }
}

/* 0x00155310, 0x48 bytes. Moves forward (+0x70) at `speed` for `dt`. */
int func_00155310(float dt, float speed, Unit *u)
{
    int i;

    F32(u, 0x228) = speed * dt;
    for (i = 0; i < 4; i++)
        F32(u, 0x40 + i * 4) += F32(u, 0x70 + i * 4) * (speed * dt);
    return 0;
}

/* The jump speed: 14 in mode 4, else the officer's (+0x94), a quarter of it (three quarters
 * close by) in the special state (+0xE8). */
static inline void unit_jump_speed(Unit *u)
{
    if (g_00669DB8[0] == 4) {
        F32(u, 0x224) = 14.0f;
    } else {
        u8 *rec = OFFICER(u);
        float s;

        if ((U8(u, 0xE8) & 3) >> 1 == 1) {
            float x = F32(u, 0xF0), z = F32(u, 0xF8);

            s = x * x + z * z < 100.0f ? F32(rec, 0x94) * 0.75f : F32(rec, 0x94) * 0.25f;
        } else {
            s = F32(rec, 0x94);
        }
        F32(u, 0x224) = s;
    }
}

/* 0x00155360, 0x614 bytes. Gravity for `dt` (`g`): starts a jump in the jumping actions, falls
 * (at most 30), and lands on the ground (+0xE0): the landing reaction, its dust and the mount's
 * effect. Whether it landed. */
int func_00155360(float dt, float g, Unit *u)
{
    float ground = 0.0f, saved = 0.0f, v;
    int fast, landing;

    if (S32(u, 0x118) < 0x3C && S16(ACT(u), 0) == 0xB) {
        if (U32(u, 0x13C) & 0x100000)
            unit_jump_speed(u);
    } else if (S32(u, 0x118) == 0x3C && S16(ACT(u), 0) == 0xF && (U32(u, 0x13C) & 0x10000)) {
        unit_jump_speed(u);
    }
    if (g_00669DB8[0] == 4) {
        saved = F32(u, 0x44);
        F32(u, 0x44) = (float)S16(u, 0x25A);
    }
    F32(u, 0x44) = (F32(u, 0x44) + 0.0f) - F32(u, 0x224) * dt;
    v = (F32(u, 0x224) + 0.0f) - g * dt;
    F32(u, 0x224) = v;
    if (v < -25.0f) {
        F32(u, 0x224) = -30.0f < v ? v : -30.0f;
        fast = 1;
    } else {
        fast = 0;
    }
    if (g_00669DB8[0] != 4)
        ground = F32(u, 0xE0);
    landing = F32(u, 0x224) < -0.0001f && !(F32(u, 0x44) <= ground + 0.0001f);
    if (g_00669DB8[0] == 4) {
        S16(u, 0x25A) = (short)(int)F32(u, 0x44);
        F32(u, 0x44) = saved;
    }
    if (!landing)
        return 0;
    {
        int hard = 0;
        u32 f = U32(ACT(u), 0x18);

        if (g_00669DB8[0] != 4)
            F32(u, 0x44) = ground;
        if ((U32(ACT(u), 0x18) & 0x40) == 0) {
            hard = 1;
            if (fast)
                func_00150E10(u);
            else
                func_00150C50(u);
            if (U8(u, 0x181) == 0)
                func_001D0970(u);
        } else {
            F32(u, 0x224) = 0.0f;
            F32(u, 0x228) = 0.0f;
            BIT(u, 0x27C, 1) = 0;
            if (U8(u, 0x181) == 0)
                func_001D0B20(u);
        }
        if ((f & 0x800) && hard && U32(u, 0x16C) != 0) {
            float *pos = S32(u, 0x11C) == 0 ? &F32(u, 0x40) : &F32(u, 0x90);

            func_001ACA70(func_00177ED0(), g_0045D2FC + 0x5F8, pos, (float *)(u + 0x70), (u8 *)PS2_PTR(U32(u, 0x16C)));
            U32(u, 0x16C) = 0;
        }
        if (S32(u, 0x118) == 0x3C && S32(u, 0x11C) != 0 && (s8)U8(u, 0x27C) >= 0
            && U32(u, 0x28C) != 0) {
            float *m = func_0016A170(u, 0x11);
            float *t = (float *)PS2_PTR(0x70000030);
            float p[4];
            int k;

            for (k = 0; k < 4; k++)
                p[k] = m[k] * t[0] + m[4 + k] * t[1] + m[8 + k] * t[2] + m[12 + k] * t[3];
            func_001ACA70(func_00177ED0(), g_0045D2FC + 0x5B0, p, (float *)(u + 0x70), (u8 *)PS2_PTR(U32(u, 0x28C)));
        }
        U8(u, 0x27C) &= 0x7F;
        return 1;
    }
}

/* 0x00155980, 0x100 bytes. Moves for `dt`: along +0x200 at the speed +0x228, plus the
 * velocity +0x1E0. */
int func_00155980(float dt, Unit *u)
{
    float v[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    int i;

    if (0.0001f < F32(u, 0x228)) {
        for (i = 0; i < 4; i++)
            v[i] = F32(u, 0x200 + i * 4) * (F32(u, 0x228) * dt);
    }
    if (0.0001f < F32(u, 0x1E0) * F32(u, 0x1E0) + F32(u, 0x1E8) * F32(u, 0x1E8)) {
        for (i = 0; i < 4; i++)
            v[i] += F32(u, 0x1E0 + i * 4) * dt;
    }
    for (i = 0; i < 4; i++)
        F32(u, 0x40 + i * 4) += v[i];
    return 1;
}

/* 0x00155A80, 0x98 bytes. The push (+0x1F0 at +0x22C) for `dt`, halved each frame on the
 * ground. */
int func_00155A80(float dt, Unit *u)
{
    int i;

    if (0.0001f <= F32(u, 0x22C)) {
        for (i = 0; i < 4; i++)
            F32(u, 0x40 + i * 4) += F32(u, 0x1F0 + i * 4) * (F32(u, 0x22C) * dt);
        if ((U32(ACT(u), 0x18) & 0x20) == 0)
            F32(u, 0x22C) = F32(u, 0x22C) * 0.5f;
    }
    return 1;
}

/* A direction normalised and scaled to 120 units. */
static inline void at_120(float *d)
{
    float len = SW2E_NZ(sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]));
    int i;

    for (i = 0; i < 4; i++)
        d[i] = d[i] / len * 120.0f;
}

/* Faces the other way from `d`. */
static inline void face_away(Unit *u, const float *d)
{
    float a = vu0_angle(d[0], d[2]);

    F32(u, 0x238) = a;
    a = a + PI;
    if (PI < a)
        a -= TWO_PI;
    F32(u, 0x238) = a;
    BIT(u, 0x27C, 0) = 1;
}

/* 0x00155B20, 0x284 bytes. Held 120 units from the one holding it (+0x280; or held by +0x284,
 * from its hand +0xA0 when +0x188 is set), facing it. */
int func_00155B20(Unit *u)
{
    float d[4];
    int i;

    if (PTR(u, 0x280) == 0) {
        Unit *h = PTR(u, 0x284);

        if (h != 0) {
            int hand = S16(h, 0x188) != 0;

            for (i = 0; i < 4; i++)
                d[i] = F32(u, 0x40 + i * 4) - F32(h, (hand ? 0xA0 : 0x40) + i * 4);
            at_120(d);
            if (!hand) {
                for (i = 0; i < 4; i++)
                    d[i] = F32(u, 0x40 + i * 4) - F32(h, 0x40 + i * 4);
            } else {
                for (i = 0; i < 4; i++)
                    F32(u, 0x40 + i * 4) = F32(h, 0xA0 + i * 4) + d[i];
            }
            face_away(u, d);
        }
    } else {
        float *c = &F32(PTR(u, 0x280), 0x40);

        for (i = 0; i < 4; i++)
            d[i] = F32(u, 0x40 + i * 4) - c[i];
        at_120(d);
        for (i = 0; i < 4; i++)
            F32(u, 0x40 + i * 4) = c[i] + d[i];
        face_away(u, d);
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

/* 0x00155E50, 0xA0 bytes. Gets off what it carries (+0x288): placed at its seat, falling, and
 * the carried one's positions kept at +0xA0 / +0xB0. */
void func_00155E50(Unit *u)
{
    Unit *v = func_0016BE40(u);
    int i;

    func_001CF2A0(u, v, U32(ACT(u), 0x18) & 0x800);
    if (S32(v, 0x11C) != 0) {
        for (i = 0; i < 4; i++)
            U32(u, 0x40 + i * 4) = U32(u, 0x90 + i * 4);
        F32(u, 0x44) = F32(u, 0x44) + F32(PTR(u, 0x114), 0x80);
        F32(u, 0x224) = -5.0f;
    }
    for (i = 0; i < 4; i++)
        U32(u, 0xB0 + i * 4) = U32(v, 0x90 + i * 4);
    for (i = 0; i < 4; i++)
        U32(u, 0xA0 + i * 4) = U32(v, 0x40 + i * 4);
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

/* 0x00155F70, 0x54 bytes. The motion's root movement (+0x80 times +0x60) applied in x and z,
 * then cleared; the movement in *out. */
void func_00155F70(Unit *u, float *out)
{
    int i;

    for (i = 0; i < 4; i++)
        out[i] = F32(u, 0x80 + i * 4) * F32(u, 0x60);
    F32(u, 0x40) = F32(u, 0x40) + out[0];
    F32(u, 0x48) = F32(u, 0x48) + out[2];
    for (i = 0; i < 4; i++)
        F32(u, 0x80 + i * 4) = VEC_ZERO[i];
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

/* An angle brought into (-pi, pi] after fmodf by 2 pi. */
static inline float angle_mod(float a)
{
    float f = func_00136E18(a, TWO_PI);

    if (PI < f)
        return func_00136E18(a, TWO_PI) - TWO_PI;
    if (f <= -PI)
        return func_00136E18(a, TWO_PI) + TWO_PI;
    return func_00136E18(a, TWO_PI);
}

/* Saves the pose of a model object's nodes for a transition (see model.c, func_0014E380). */
static inline void save_pose(u8 *actor)
{
    float *n = PS2_LOADP(float *, (actor + 0x208));
    float *s = PS2_LOADP(float *, (actor + 0x218));
    u8 *m = (actor[0x20C] & 2) ? PTR(actor, 0x1EC) : PTR(actor, 0x1E8);
    u32 i, count = m[0x29];

    for (i = 0; i < count; i++, n += 0x1C, s += 8) {
        s[4] = n[0];
        s[5] = n[1];
        s[6] = n[2];
        s[7] = n[3];
        s[0] = angle_mod(n[4]);
        s[1] = angle_mod(n[5]);
        s[2] = angle_mod(n[6]);
    }
}

void func_00156070(Unit *u);

/* 0x00156070, 0x6B0 bytes. Starts a transition to the new action: the length from the motion
 * pair, the pose saved (the root at its height only), and the same for the two extra motion
 * slots (+0x290 + 0x44 / +0x300 + 0x44) when the action uses them. */
void func_00156070(Unit *u)
{
    u8 *a = PTR(u, 0x11C);
    float *s;
    float len;

    if (PTR(a, 0x208) == 0)
        return;
    len = func_00155FD0(u, u + 0x1E0);
    F32(a, 0x214) = len;
    F32(a, 0x210) = len;
    U8(a, 0x21D) = (U32(PTR(u, 0x214), 0x18) & 0x40000000) != 0;
    if (g_00669DB8[0] == 4)
        U8(a, 0x21D) = 0;
    U8(a, 0x21E) = (U32(ACT(u), 0x18) & 0x8000000) != 0;
    save_pose(a);
    s = PS2_LOADP(float *, (a + 0x218));
    s[4] = 0.0f;
    s[5] = F32(PTR(PTR(u, 0x11C), 0x208), 4);
    s[6] = 0.0f;
    s[7] = 1.0f;
    if (S16(ACT(u), 0xA) != -1 && BIT(u, 0x2DC, 2)) {
        u8 *b = PTR(u, 0x2D4);

        F32(b, 0x214) = F32(a, 0x214);
        F32(b, 0x210) = F32(a, 0x214);
        U8(b, 0x21D) = 0;
        U8(b, 0x21E) = 1;
        save_pose(b);
    }
    if (S16(ACT(u), 8) != -1 && BIT(u, 0x34C, 2)) {
        u8 *b = PTR(u, 0x344);

        F32(b, 0x214) = F32(a, 0x214);
        F32(b, 0x210) = F32(a, 0x214);
        U8(b, 0x21D) = 0;
        U8(b, 0x21E) = 1;
        save_pose(b);
    }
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
extern float g_00424A58[2];              /* two spread angles */
extern float g_00424A60[4];              /* four spread angles */
extern float g_00406410[4];              /* the forward vector */
extern float g_00406420[4];
extern float g_00424D00[4];              /* the up vector */

void vu0_rot_x(float m[4][4], float a);          /* VU0 micro subroutine 0x60: rotation about X */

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

/* 0x00157850, 0x74 bytes. Whether the unit is on the right of its player's camera (the
 * original: the whole vector times the matrix on the VU0, then its x). */
static int func_00157850(Unit *u)
{
    float *p = &F32(u, 0x90);
    float (*m)[4] = (float (*)[4])g_005B4BC0[PLAYER(u)];
    float x = 0.0f;
    int k;

    for (k = 0; k < 4; k++)
        x += m[k][0] * p[k];
    return 0.0f < x;
}

extern u8 g_005B50C8[][0xD0];            /* g_005B5078 + 0x50 */
typedef struct {             /* an action's hit record */
    u8 pad0[6], last;        /* +6 the action's last frame */
    u8 pad7[0x15];
    u16 w1C;
    u8 pad1E[4];
    short cancel;            /* +0x22 the first frame another action may start (0: any) */
    u8 pad24[4];
    u32 flags;               /* +0x28 */
} ActHit;
typedef struct {             /* an action (0x20 bytes) */
    u16 id, motion, next;    /* 0xFFFF as next: stay on the last frame */
    u16 w6, slot1, slot0;    /* +8, +0xA the motions of the extra slots (0xFFFF: none) */
    u8 pad0C[8];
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
    u8 pad0[0x30];
    SW2E_PFIELD(ActRec *) act;       /* +0x30 */
    u32 w34;
    SW2E_PFIELD(ActRec *) queued;    /* +0x38 */
    float frame;
    int loops;               /* +0x40 */
    u8 pad44[0x10];
    float speed;             /* +0x54 */
    u32 w58;
    float time;              /* +0x5C */
    u8 pad60[0x10];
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
static inline void officer_ko(u8 *rec)
{
    short v = S16(rec, 0x86);
    short l = v < 0 ? v : 0;
    short s;

    if (l < 1) {
        s = 0;
    } else {
        s = v;
        if (s >= 0)
            s = 0;
    }
    S16(rec, 0x88) = s;
}

/* 0x00157B60, 0x374 bytes. Ends a struggle with results `mine` / `theirs` (3: knocked out; 2: the
 * winner throws the other 120 units away, facing it), and lets go. */
void func_00157B60(Unit *u, int mine, int theirs)
{
    Unit *o;

    func_00152410(u, mine);
    if (mine == 3)
        officer_ko(OFFICER(u));
    o = PTR(u, 0x280);
    if (BIT(o, 0x198, 1)) {
        func_00152410(PTR(u, 0x280), theirs);
        o = PTR(u, 0x280);
        if (PLAYER(u) < 2 && mine == 2) {
            float d[4], a, len;
            int i;

            for (i = 0; i < 4; i++)
                d[i] = F32(o, 0x40 + i * 4) - F32(u, 0x40 + i * 4);
            d[1] = 0.0f;
            len = SW2E_NZ(sqrtf(d[0] * d[0] + d[2] * d[2] + d[3] * d[3]));
            for (i = 0; i < 4; i++)
                d[i] = d[i] / len;
            a = vu0_angle(d[0], d[2]);
            F32(u, 0x54) = a;
            F32(u, 0x238) = a;
            F32(u, 0x230) = 0.0f;
            BIT(u, 0x27C, 0) = 1;
            a = F32(u, 0x54) + PI;
            if (PI < a)
                a -= TWO_PI;
            F32(PTR(u, 0x280), 0x54) = a;
            for (i = 0; i < 4; i++)
                F32(PTR(u, 0x280), 0x40 + i * 4) = F32(u, 0x40 + i * 4) + d[i] * 120.0f;
            F32(o, 0x238) = F32(PTR(u, 0x280), 0x54);
            F32(o, 0x230) = 0.0f;
            BIT(o, 0x27C, 0) = 1;
        }
        if (theirs == 3)
            officer_ko(OFFICER(PTR(u, 0x280)));
        PTR_SET(o, 0x284, 0);
        U8(o, 0x275) = 0xFF;
        U8(o, 0x276) = 0xFF;
        BIT(PTR(u, 0x280), 0x27C, 2) = 0;
    }
    PTR_SET(u, 0x280, 0);
    BIT(u, 0x27C, 2) = 0;
    if (PLAYER(u) < 2) {
        func_0029EE00(g_005B49E0[PLAYER(u)], 0);
        func_001FAA60(PLAYER(u));
    }
}

/* 0x00157EE0, 0x1EC bytes. The locked target (+0x270): the angle to it from the unit's facing,
 * and in *turn the turning speed (5 or 10 degrees) while it stays within 60 (or 90) degrees;
 * else the lock is dropped and 0 returned. */
float func_00157EE0(Unit *u, float *turn)
{
    u8 *hit;

    if (PTR(u, 0x270) != 0) {
        hit = PTR(ACT(u), 0x14);
        if (hit != 0 && PTR(u, 0x280) == 0) {
            float lim, speed, a;

            if ((U32(hit, 0x2C) & 4) == 0) {
                lim = 1.0471976f;
                speed = 0.08726646f;
            } else {
                lim = 1.5707964f;
                speed = 0.17453292f;
            }
            a = wrap_angle(vu0_angle(F32(PTR(u, 0x270), 0x90) - F32(u, 0xB0),
                                     F32(PTR(u, 0x270), 0x98) - F32(u, 0xB8))
                           - F32(u, 0x54));
            if ((U32(ACT(u), 0x1C) & 0x20) || fabsf(a) <= lim) {
                *turn = speed;
                return a;
            }
        }
        PTR_SET(u, 0x270, 0);
    }
    BIT(u, 0x27C, 4) = 0;
    return 0.0f;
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

/* 0x00158270, 0x1AC bytes. Fires the stored projectiles (1-3 by the hit), with a sound, then
 * packs the slots. */
void func_00158270(Unit *u, u8 *b, u8 *hit)
{
    short *slot = &S16(u, 0x260);
    int n = (U32(hit, 0x2C) & 0x20) ? 3 : (U32(hit, 0x2C) & 0x10) ? 2 : 1;
    int fired = 0, any = 0, i, j;

    for (i = 0; i < 6; i++) {
        if (slot[i] != -1) {
            u8 *e = g_005ADD80[slot[i]];
            float pos[4], dir[4];
            int k;

            for (k = 0; k < 4; k++) {
                pos[k] = F32(e, 0x30 + k * 4);
                dir[k] = F32(e, 0x20 + k * 4);
            }
            func_002A6910(0x231, 0, (u8 *)pos);
            func_001AD090(e);
            func_001AE1A0(e);
            func_001ACA70((u8 *)e, b, pos, (float *)dir, (u8 *)u);
            fired++;
            any = 1;
            slot[i] = -1;
            if (fired >= n)
                break;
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

/* Fires `n` effects spread by `angles` about `dir`. */
static inline void fire_spread(Unit *u, u8 *a, u8 *b, const float *dir, const float *angles, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        float m[4][4], v[4];
        u32 e;

        scratch_unit(m);
        vu0_rot_y(m, angles[i]);
        mat_vec(v, m, dir);
        e = PS2_ADDR(func_00177ED0());
        BIT(e, 0x8C, 3) = 1;
        func_001AC980((unsigned char *)PS2_PTR(e), a, (float *)(b), v, u);
    }
}

/* 0x00158420, 0x114 bytes. Fires two effects spread about `dir`. */
void func_00158420(Unit *u, u8 *a, u8 *b, const float *dir)
{
    fire_spread(u, a, b, dir, g_00424A58, 2);
}

/* 0x00158540, 0x114 bytes. Fires four. */
void func_00158540(Unit *u, u8 *a, u8 *b, const float *dir)
{
    fire_spread(u, a, b, dir, g_00424A60, 4);
}

/* 0x00158660, 0x350 bytes. Fires effect `k` from the weapon (kind 0: weapons ',' and 0x1F, from
 * node 0x13; kind 1: '-' and 0x1E, node 0x14; kind 2: node 0x12; without a model, from the
 * unit's height), aimed by its pitch (+0x240) and yaw. */
void func_00158660(Unit *u, int k)
{
    u8 c = DESC(u) == 0 ? 'j' : U8(DESC(u), 0x1C);
    int kind, i;
    float pos[4], dir[4], m[4][4];

    if (c == ',' || c == 0x1F)
        kind = 0;
    else if (c == '-' || c == 0x1E)
        kind = 1;
    else
        kind = 2;
    if (PTR(u, 0x11C) == 0) {
        for (i = 0; i < 4; i++)
            pos[i] = F32(u, 0x40 + i * 4);
        pos[1] = pos[1] - F32(PTR(u, 0x114), 0x80);
    } else {
        float (*n)[4] = (float (*)[4])func_0016A170(u, kind == 0 ? 0x13 : kind == 1 ? 0x14 : 0x12);

        mat_vec(pos, n, kind == 1 ? g_00406420 : (float *)PS2_PTR(0x70000030));
        for (i = 0; i < 4; i++)
            pos[i] = pos[i] / pos[3];
    }
    scratch_unit(m);
    vu0_rot_x(m, F32(u, 0x240));
    vu0_rot_y(m, F32(u, 0x54));
    mat_vec(dir, m, g_00406410);
    func_001ACA70(func_00177ED0(), g_0045D2FC + 0x10 + (k + kind) * 0x48, pos, (float *)dir, (u8 *)u);
}

/* 0x001589B0, 0x318 bytes. Calls bodyguard `slot` of the unit's player (units 0x89 + player * 3
 * + slot) as `kind` 0-3: placed at the unit, beside it (left, right, behind or ahead by the
 * slot), with its timer (600, 600, 60 frames copying the unit's action, or 630 at size 1.5). */
void func_001589B0(Unit *u, u8 kind, u8 slot)
{
    Unit *e = g_00574DE0[slot + PLAYER(u) * 3 + 0x89];
    float side[4], len;
    int i;

    if (e == 0)
        return;
    if (BIT(e, 0x198, 1))
        func_00166160(e);
    func_001656E0(e, S32(u, 0x118), U8(DESC(u), 0x1C), U8(u, 0x158), U8(u, 0x156), U8(u, 0x154),
                  U8(u, 0x14F), 0);
    func_001660C0(e, (float *)(u + 0x40));
    F32(e, 0x238) = F32(u, 0x54);
    BIT(e, 0x27C, 0) = 0;
    for (i = 0; i < 4; i++)
        U32(e, 0x50 + i * 4) = U32(u, 0x50 + i * 4);
    U8(e, 0x17C) = slot;
    U8(e, 0x15B) = PLAYER(u);
    side[0] = F32(u, 0x74) * g_00424D00[2] - F32(u, 0x78) * g_00424D00[1];
    side[1] = F32(u, 0x78) * g_00424D00[0] - F32(u, 0x70) * g_00424D00[2];
    side[2] = F32(u, 0x70) * g_00424D00[1] - F32(u, 0x74) * g_00424D00[0];
    side[3] = 0.0f;
    len = SW2E_NZ(sqrtf(side[0] * side[0] + side[1] * side[1] + side[2] * side[2]));
    if (U8(e, 0x17C) == 0) {
        for (i = 0; i < 4; i++)
            F32(e, 0xC0 + i * 4) = side[i] / len;
    } else if (U8(e, 0x17C) == 1) {
        for (i = 0; i < 4; i++)
            F32(e, 0xC0 + i * 4) = side[i] / len * -1.0f;
    } else if (U8(e, 0x17C) == 2) {
        for (i = 0; i < 4; i++)
            U32(e, 0xC0 + i * 4) = U32(u, 0x70 + i * 4);
    } else {
        for (i = 0; i < 4; i++)
            F32(e, 0xC0 + i * 4) = F32(e, 0x70 + i * 4) * -1.0f;
    }
    U8(e, 0x19C) = (U8(e, 0x19C) & 0x7F) | 0x80;
    S16(e, 0x178) = S16(u, 0x178);
    U8(e, 0x15A) = kind;
    F32(e, 0x164) = 0.0f;
    func_00253CB0(e, U8(e, 0x15A));
    if (U8(e, 0x15A) == 3) {
        F32(e, 0x160) = 630.0f;
        F32(e, 0x60) = 1.5f;
        F32(e, 0x64) = 1.5f;
        F32(e, 0x68) = 1.5f;
        F32(e, 0x6C) = 0.0f;
    } else if (U8(e, 0x15A) == 2) {
        F32(e, 0x160) = 60.0f;
        func_00156AF0(e, U16(ACT(u), 0));
        F32(e, 0x21C) = F32(u, 0x21C);
        F32(e, 0x234) = 0.0f;
        U8(e, 0x14D) = 0x80;
    } else if (U8(e, 0x15A) == 1) {
        F32(e, 0x160) = 600.0f;
    } else if (U8(e, 0x15A) == 0) {
        F32(e, 0x160) = 600.0f;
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
    u32 radius;
    u32 a;
    u32 b;
    u8 blocked;
} MoveTest;

/* 0x00158E00, 0x1A8 bytes. A bodyguard's appearance: kind 1 steps out of its player 4 units a
 * frame for 25 frames (on the ground, facing as the player does; it vanishes when blocked);
 * kinds 2 and others only set their alpha. */
void func_00158E00(Unit *e)
{
    Unit *m = g_00574DE0[U8(e, 0x15B)];

    if (U8(e, 0x15A) == 1) {
        if (F32(e, 0x164) < 25.0f) {
            float pos[4], from[4], to[4], h;
            MoveTest t;
            int i;

            for (i = 0; i < 4; i++)
                pos[i] = F32(e, 0x40 + i * 4) + F32(e, 0xC0 + i * 4) * 4.0f;
            pos[1] = func_001F2B70((u8 *)pos);
            func_001660C0(e, (float *)((u8 *)pos));
            F32(e, 0x238) = F32(m, 0x54);
            BIT(e, 0x27C, 0) = 0;
            for (i = 0; i < 4; i++)
                U32(e, 0x50 + i * 4) = U32(m, 0x50 + i * 4);
            h = F32(PTR(m, 0x114), 0x80);
            for (i = 0; i < 4; i++) {
                from[i] = F32(m, 0x40 + i * 4);
                to[i] = pos[i];
            }
            from[1] = F32(m, 0x44) - h;
            to[1] = pos[1] - h;
            SW2E_PSET(t.from, from);
            SW2E_PSET(t.to, to);
            SW2E_PSET(t.who, m);
            t.radius = U32(PTR(m, 0x114), 0x88);
            t.a = 0;
            func_001F2EF0((u8 *)&t);
            if (t.blocked)
                F32(e, 0x160) = 0.0f;
            U32(e, 0x13C) = 0;
            for (i = 0; i < 4; i++)
                F32(e, 0x1D0 + i * 4) = VEC_ZERO[i];
        }
    } else if (U8(e, 0x15A) == 2) {
        U8(e, 0x14D) = 0x30;
    } else {
        U8(e, 0x14D) = 0x60;
    }
}

/* Places a unit at `pos` (its points of reference with it), facing `yaw` with angles +0x50. */
static inline void unit_place(Unit *e, const u32 *pos, const u32 *angles)
{
    int i;

    for (i = 0; i < 4; i++) {
        U32(e, 0x40 + i * 4) = pos[i];
        U32(e, 0x80 + i * 4) = 0;
    }
    for (i = 0; i < 4; i++)
        F32(e, 0x90 + i * 4) = F32(e, 0x40 + i * 4) + F32(e, 0x80 + i * 4);
    for (i = 0; i < 4; i++) {
        U32(e, 0xB0 + i * 4) = U32(e, 0x90 + i * 4);
        U32(e, 0xA0 + i * 4) = U32(e, 0x40 + i * 4);
    }
    F32(e, 0x238) = ((float *)angles)[1];
    BIT(e, 0x27C, 0) = 0;
    for (i = 0; i < 4; i++)
        U32(e, 0x50 + i * 4) = angles[i];
}

/* A bodyguard's timer (+0x160) running down by `dt`, its alpha from it (at most `max`); it is
 * dismissed at 0. */
static inline void bodyguard_timer(Unit *e, float dt, float max, u8 full)
{
    float t;

    F32(e, 0x164) = F32(e, 0x164) + dt;
    t = F32(e, 0x160) - dt;
    F32(e, 0x160) = t;
    if (t < max)
        U8(e, 0x14D) = (u8)(u32)t;
    else
        U8(e, 0x14D) = full;
    if (F32(e, 0x160) < 0.0f)
        func_00166160(e);
}

/* 0x00158FB0, 0x600 bytes. A bodyguard each frame, by kind: 3 copies its player's action 50
 * units behind it; 2 fades out; 1 waits; 0 follows its player's path (the position its player
 * had (slot + 1) x 9 frames before). */
void func_00158FB0(float dt, Unit *e)
{
    u8 kind = U8(e, 0x15A);
    Unit *m = g_00574DE0[U8(e, 0x15B)];

    if (kind == 3) {
        float p[4];
        int i;

        if (S16(ACT(e), 0) != S16(ACT(m), 0)) {
            for (i = 0; i < 4; i++)
                U32(e, 0x1D0 + i * 4) = U32(m, 0x1D0 + i * 4);
            func_00156AF0(e, U16(ACT(m), 0));
        }
        F32(e, 0x21C) = F32(m, 0x21C);
        func_00161520(p, m);
        for (i = 0; i < 4; i++)
            p[i] = p[i] * -50.0f;
        p[1] = p[1] - 20.0f;
        for (i = 0; i < 4; i++)
            p[i] = p[i] + F32(m, 0x90 + i * 4);
        unit_place(e, (u32 *)p, (u32 *)(m + 0x50));
        if (90.0f < F32(e, 0x160) && (U32(ACT(m), 0x18) & 0x440))
            F32(e, 0x160) = 90.0f;
        bodyguard_timer(e, dt, 90.0f, 0x5A);
    } else if (kind == 2) {
        float t;

        F32(e, 0x164) = F32(e, 0x164) + 1.0f;
        t = F32(e, 0x160) - 1.0f;
        F32(e, 0x160) = t;
        if (t < 32.0f) {
            u8 a = (u8)(u32)(t * 4.0f);

            U8(e, 0x14D) = a;
            U8(e, 0x14D) = 0x30 < a ? 0x30 : a;
        }
        if (F32(e, 0x160) < 0.0f)
            func_00166160(e);
    } else if (kind == 1) {
        bodyguard_timer(e, dt, 96.0f, 0x60);
    } else if (kind == 0) {
        u8 *r = func_0016C980(U8(e, 0x15B), (U8(e, 0x17C) + 1) * 9);
        float x = F32(r, 0), y = F32(r, 4), z = F32(r, 8);

        if (1.0f < sqrtf(x * x + y * y + z * z)) {
            int i;

            if (S16(ACT(e), 0) != S16(r, 0x2C)) {
                for (i = 0; i < 4; i++)
                    U32(e, 0x1D0 + i * 4) = U32(r, 0x30 + i * 4);
                func_00156AF0(e, U16(r, 0x2C));
            }
            F32(e, 0x21C) = F32(r, 0x20);
            U8(e, 0x27C) = (U8(e, 0x27C) & ~2) | ((S16(r, 0x2E) != 0) << 1);
            unit_place(e, (u32 *)r, (u32 *)(r + 0x10));
        }
        bodyguard_timer(e, dt, 96.0f, 0x60);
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
void func_001596F0(float dt, Unit *u, int unused, int force)
{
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
int func_0015ABD0(float dt, Unit *u)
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
void func_0015BEA0(float dt, Unit *unit)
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
void func_0015C2A0(float dt, Unit *u)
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
void func_0015DE30(float dt, Unit *unit)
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

void func_002A6A00(u8 player, int voice);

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

/* Whether the unit is in its special state with a plain hit. */
#define SPECIAL_PLAIN(u) (BIT(u, 0x19C, 1) && (U32(ACT(u), 0x18) & 0x8000000) == 0 \
                          && (PTR(ACT(u), 0x14) == 0 || (U32(PTR(ACT(u), 0x14), 0x28) & 0x1C) == 0))

/* 0x0015EE10, 0xD40 bytes. A unit each frame (`dt`, scaled by `dt2`): its time scale (special
 * state, slow motion, being slowed, the players' boosts, stuns; at most 1.44), the controls
 * cleared when it cannot act, the action control, the timers (+0x15E, +0x168, +0x187...), the
 * velocity +0x1E0, the next action, messages and voices at the action's frames, the animation,
 * effects, movement, bodyguards, and the players' camera and path records. */
void func_0015EE10(float dt, float dt2, Unit *u)
{
    float speed = dt, r, s;
    u8 *hit;
    u32 f;
    int i;

    if ((g_00669F60[0] & 0x800000) == 0) {
        BIT(u, 0x19C, 5) = 0;
        if (SPECIAL_PLAIN(u)) {
            dt = dt * func_00271360(U8(u, 0x182));
        } else {
            int slow;

            if ((g_00669F60[0] & 8) == 0 && g_0045D2A4 != 0) {
                Unit *w = (S32(u, 0x118) == 0x3C && PTR(u, 0x28C) != 0) ? PTR(u, 0x28C) : u;

                slow = (U32(OFFICER(w), 0xB8) & 0x100000) == 0;
            } else {
                slow = 0;
            }
            if (slow) {
                dt = dt * g_0045CC7C;
                U8(u, 0x19C) = (U8(u, 0x19C) & ~0x20) | ((dt < 0.9999f) << 5);
            } else if (U8(u, 0x187) != 0) {
                char c = U8(u, 0x18A);

                dt = dt * (c == 1 ? 0.3f : c == 2 ? 0.2f : c == 3 ? 0.1f : 1.0f);
            }
        }
        if (PLAYER(u) < 2 && 0.0001f < F32(u, 0x168) && PTR(ACT(u), 0x14) != 0) {
            dt = dt * 1.1f;
            if (func_00273A20(u) != 0)
                dt = dt * 1.1f;
        }
        if (S16(u, 0x172) != 0)
            dt = dt * func_0029FB30(u);
        speed = dt <= 1.44f ? dt : 1.44f;
    }
    r = speed;
    F32(u, 0x24C) = r;
    F32(u, 0x248) = r;
    s = r * dt2;
    if (g_00669F60[0] & 0x80000)
        U32(u, 0x13C) &= 0x3C000000;
    if ((g_00669F60[0] & 0xC) == 0 || (g_00669F60[0] & 0x4000000) == 0) {
        u8 *rec = OFFICER(u);

        if (BIT(u, 0x19C, 1) && S16(rec, 0x88) == 0) {
            U32(u, 0x13C) &= 0x3C000000;
        } else if (S16(rec, 0x82) == 0) {
            U32(u, 0x13C) = 0;
            for (i = 0; i < 4; i++)
                F32(u, 0x1D0 + i * 4) = VEC_ZERO[i];
        }
    } else {
        U32(u, 0x13C) = 0;
        for (i = 0; i < 4; i++)
            F32(u, 0x1D0 + i * 4) = VEC_ZERO[i];
    }
    if (func_0015ABD0(s, u) == 0)
        BIT(u, 0x27C, 6) = 0;
    if ((s8)U8(u, 0x19C) < 0)
        func_00158E00(u);
    hit = PTR(ACT(u), 0x14);
    if (0.0001f < F32(u, 0x168)) {
        F32(u, 0x168) = F32(u, 0x168) - s;
        if (U32(ACT(u), 0x18) & 0x40)
            F32(u, 0x168) = 0.0f;
        if (F32(u, 0x168) <= 0.0001f) {
            F32(u, 0x168) = 0.0f;
            U8(u, 0x18B) = 0;
        }
    }
    if (hit != 0 && (U32(hit, 0x2C) & 0x80000) && AT_FRAME(hit[5], F32(u, 0x21C), s)) {
        F32(u, 0x168) = 600.0f;
        if (func_00273A20(u) != 0)
            F32(u, 0x168) = F32(u, 0x168) * 1.2f;
        U8(u, 0x18B) = (U32(hit, 0x2C) & 0x20) ? 2 : (U32(hit, 0x2C) & 0x10) ? 1 : 0;
    }
    if (g_0045D2A8 == 0 && (g_00669F60[0] & 0x2800000) == 0) {
        if (S16(u, 0x15E) != 0) {
            if (BIT(u, 0x19D, 6) || (s8)U8(u, 0x19D) < 0)
                func_00244430(u);
            S16(u, 0x15E) -= 1;
            if (S16(u, 0x15E) == 0) {
                u8 b;

                BIT(u, 0x19E, 1) = 0;
                b = U8(u, 0x19D);
                U8(u, 0x19D) = b & 0xBF;
                U8(u, 0x19D) = b & 0x3F;
                b = U8(u, 0x19E);
                U8(u, 0x19E) = b & 0xFE;
                U8(u, 0x19E) = b & 0xF6;
            }
        }
        if (U8(u, 0x187) != 0 && --U8(u, 0x187) == 0)
            U8(u, 0x18A) = 0;
        if (U16(u, 0x192) != 0)
            U16(u, 0x192) -= 1;
        if (U16(u, 0x194) != 0 && --U16(u, 0x194) == 0)
            U8(u, 0x157) = 0;
        if (S16(u, 0x1CC) != -1 || S16(u, 0x1CE) != -1) {
            func_002444B0(PS2_ADDR(u));
            if (BIT(u, 0x19C, 1) == 0) {
                S16(u, 0x1CC) = -1;
                S16(u, 0x1CE) = -1;
            }
        }
    }
    if (BIT(u, 0x19E, 2) && func_0016C070(u) == 0 && (U32(ACT(u), 0x18) & 0x800))
        func_002450D0(u);
    f = U32(ACT(u), 0x18);
    if ((f & 0x20) == 0 || (f & 0x800)) {
        F32(u, 0x1E0) = 0.0f;
        F32(u, 0x1E8) = 0.0f;
    } else if (S16(ACT(u), 0) == 0x61) {
        float a = F32(u, 0x54) + -2.3561945f, sn, cs;

        if (PI < a)
            a -= TWO_PI;
        else if (a <= -PI)
            a += TWO_PI;
        vu0_sincos(a, &sn, &cs);
        F32(u, 0x1E0) = sn;
        F32(u, 0x1E8) = cs;
        F32(u, 0x1E4) = 0.0f;
        for (i = 0; i < 4; i++)
            F32(u, 0x1E0 + i * 4) = F32(u, 0x1E0 + i * 4) * 8.0f;
    } else {
        float len;

        for (i = 0; i < 4; i++)
            F32(u, 0x1E0 + i * 4) += F32(u, 0x1D0 + i * 4) * (s * 0.2f);
        len = SW2E_NZ(sqrtf(F32(u, 0x1E0) * F32(u, 0x1E0) + F32(u, 0x1E4) * F32(u, 0x1E4)
                    + F32(u, 0x1E8) * F32(u, 0x1E8)));
        if (5.0f < len) {
            for (i = 0; i < 4; i++)
                F32(u, 0x1E0 + i * 4) = F32(u, 0x1E0 + i * 4) / len * 5.0f;
        }
    }
    if (g_00669DB8[0] == 4)
        func_003E9380(u);
    func_0015BEA0(s, u);
    if ((s8)U8(u, 0x19C) >= 0
        && (PTR(u, 0x11C) == 0 || F32(PTR(u, 0x11C), 0x214) <= 0.0f)) {
        u8 *a = ACT(u), *h = PTR(a, 0x14);

        if (g_00669DB8[0] != 4) {
            int m;

            if (a[0xD] != 0xFF && AT_FRAME(a[0xD], F32(u, 0x21C), s)) {
                func_0015E890(&m, a[0xC]);
                if (func_0015ED30(u, m) != 0)
                    func_002A6D20(PLAYER(u), m);
            }
            if (a[0xF] != 0xFF && AT_FRAME(a[0xF], F32(u, 0x21C), s)) {
                func_0015E890(&m, a[0xE]);
                if (func_0015ED30(u, m) != 0)
                    func_002A6D20(PLAYER(u), m);
            }
            if (S32(u, 0x118) < 0x3C && (s8)U8(u, 0x19C) >= 0 && h != 0 && h[0x1B] != 0xFF
                && AT_FRAME(h[0x1B], F32(u, 0x21C), s)) {
                if (h[0x1A] == 0xE) {
                    if (PLAYER(u) > 1) {
                        func_002A6A00(PLAYER(u), 0x16);
                        goto animate;
                    }
                } else {
                    int k = func_0015E8F0(h[0x1A]);

                    if (k != -1)
                        func_002A6A00(PLAYER(u), k);
                }
            }
        }
    }
animate:
    if (BIT(u, 0x27C, 6) == 0)
        func_0015DE30(s, u);
    func_001596F0(s, u, 0, 0);
    func_0015C2A0(s, u);
    if ((s8)U8(u, 0x19C) < 0)
        func_00158FB0(s, u);
    if (BIT(u, 0xE8, 1) && (U32(ACT(u), 0x18) & 0x20) == 0) {
        F32(u, 0x40) += F32(u, 0xF0) * s;
        F32(u, 0x48) += F32(u, 0xF8) * s;
    }
    if (PLAYER(u) < 2) {
        if (((U32(u, 0x13C) & 0x10) || (U32(u, 0x13C) & 0x400)) && func_0016C020(u) != 0)
            func_00162130((int *)(g_005B49E0[PLAYER(u)]));
        if (func_00158D90(u) == 0)
            func_0016C7A0(PLAYER(u));
        else
            func_0016C810(F32(u, 0x21C), PLAYER(u), (float *)(u + 0x40), (float *)(u + 0x50), (float *)(u + 0x1D0),
                          S16(ACT(u), 0), (U8(u, 0x27C) & 2) ? -1 : 0);
    }
    BIT(u, 0x27C, 6) = 0;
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

/* 0x0015FBD0, 0x1A0 bytes. Locks on to `t` (when the action allows it): at once without a
 * target, else when `t` is nearer the unit's facing than the current one. (The target's own
 * +0x270 is set to itself, as in the original.) */
void func_0015FBD0(Unit *u, Unit *t)
{
    if (U32(ACT(u), 0x1C) & 0x20)
        return;
    if (PTR(u, 0x270) == 0) {
        PTR_SET(u, 0x270, t);
        PTR_SET(t, 0x270, t);
    } else {
        Unit *c = PTR(u, 0x270);
        float a1 = wrap_angle(vu0_angle(F32(c, 0x40) - F32(u, 0x40), F32(c, 0x48) - F32(u, 0x48))
                              - F32(u, 0x54));
        float a2 = wrap_angle(vu0_angle(F32(t, 0x40) - F32(u, 0x40), F32(t, 0x48) - F32(u, 0x48))
                              - F32(u, 0x54));

        if (fabsf(a2) < fabsf(a1)) {
            PTR_SET(u, 0x270, t);
            PTR_SET(t, 0x270, t);
        }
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
