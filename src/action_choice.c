/*
 * action_choice.c - the unit's next action from the controls (0x00241250), projectile volleys
 * aimed at a unit (0x00243F10, 0x00244260), copying the action of another unit (0x00244BE0,
 * 0x00244D20), a per-player seen bit (0x00245ED0) and a wobbling object draw (0x002468A0).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_ACTION_CHOICE_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001BEA30     /* the original does not mask these three here */
#define SW2E_OWN_PROTO_func_001BEA50
#define SW2E_OWN_PROTO_func_001BEA70
int func_001BEA30(int);
int func_001BEA50(int);
int func_001BEA70(int);
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_002DCAF0(float f, u8 *obj);         /* reads f12, a0 */
float sqrtf(float x);
float fabsf(float x);

/* Functions of this file used before their definition. */
static u8 *func_00244BE0(u8 *self, int lo1, int hi1, int lo2, int hi2);
void func_00244D20(u8 *u, u8 *hit);

#define U8(p, o)  (*(u8 *)((p) + (o)))
#define S8(p, o)  (*(signed char *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
#define S16(p, o) (*(short *)((p) + (o)))
#define U32(p, o) (*(u32 *)((p) + (o)))
#define S32(p, o) (*(int *)((p) + (o)))
#define F32(p, o) (*(float *)((p) + (o)))

/* Units: 0x630 bytes each from 0x574DE0. */
#define UNIT(i) ((u8 *)PS2_PTR(0x00574DE0 + (i) * 0x630))

#define PI_F     3.1415927f
#define TWO_PI_F 6.2831855f

float fabsf(float x);

/* 0x00240E70, 0x3D8 bytes, matching. The action unit `p` goes on to from `act` when command `cmd` comes
 * (`step` = its place in the chain): the follow-up entries of the unit's action table are tried
 * from the last one (0x30 bytes each), by the weapon kind and the state asked at +0x26 (a kind,
 * or 5 / 0xB / 0x48 for three special states). 0xAE = the finishing blow. */
typedef struct {             /* a follow-up entry */
    u16 w0, act;             /* +2 the action it gives */
    u8 pad_4[0x24 - 4];
    short cmd;               /* +0x24 */
    u16 kind;                /* +0x26 */
    u32 flags;               /* +0x28 */
    u32 when;                /* +0x2C: bits 12-18 = the chain places it is for */
} ChainEntry;
typedef struct {             /* the unit's present action (its +0x210) */
    u16 kind;
    u8 pad_2[0x14 - 2];
    ps2ptr attack;           /* +0x14 */
    u32 flags;               /* +0x18 */
    u32 flags2;              /* +0x1C */
} ChainAct;
typedef struct {             /* the unit's action state (its +0x1E0) */
    u8 pad_0[0x40];
    int combo;               /* +0x40 */
} ChainState;
typedef struct { signed char f0 : 1, down : 1, f2 : 6; } ChainBits;
extern int g_00669DB8_w[];
/* Whether entry `e` is allowed at place `step` (settings 4 = all are). */
static inline int chain_open(ChainEntry *e, int step, int mode)
{
    if (mode == 4)
        return 1;
    if ((e->when & 0x7F000) == 0)
        return 1;
    if (step > 0) {
        u32 bit = 1;

        bit = bit << (step + 0xB);
        if ((e->when & bit) != 0)
            return 1;
    }
    return 0;
}
static u16 func_00240E70(u8 *p, u16 act, int cmd, int step)
{
    ChainState *st = (ChainState *)(p + 0x1E0);
    ChainAct *a = (ChainAct *)PS2_PTR(*(ps2ptr *)(p + 0x210));
    u8 *atk = (u8 *)PS2_PTR(a->attack);
    int n = *(int *)PS2_PTR(*(u32 *)PS2_PTR(*(u32 *)(p + 0x110) + 4) + 0xC);
    ChainEntry *e;
    int i;

    if (n == 0)
        return act;
    e = (ChainEntry *)PS2_PTR(*(u32 *)PS2_PTR(*(u32 *)(p + 0x110) + 0xC)) + (n - 1);
    i = 0;
    if (n > 0) {
        int mode = g_00669DB8_w[0];

        do {
            if (e->cmd != cmd || (e->flags & 0x800) != 0)
                goto next;
            if (atk != 0) {
                if (cmd == 1 && (a->flags2 & 0x40) != 0) {
                    act = 0xAE;
                    break;
                }
                if (chain_open(e, step, mode) && e->kind == a->kind) {
                    act = e->act;
                    break;
                }
                if ((*(u16 *)(atk + 0x1C) & 1) != 0 && e->kind == 0 && (a->flags & 4) != 0
                    && (a->flags & 0x10000000) == 0 && (a->flags & 0x20) == 0) {
                    act = e->act;
                    break;
                }
            } else if (e->kind == 0) {
                if ((a->flags & 4) != 0 && (a->flags & 0x10000000) == 0 && (a->flags & 0x20) == 0) {
                    act = e->act;
                    break;
                }
            } else if (e->kind == 5) {
                if (cmd == 1 && a->kind == 5 && st->combo >= 3) {
                    act = 0xAE;
                    break;
                }
            } else if (e->kind == 0xB) {
                if ((a->flags & 4) != 0 && (a->flags & 0x20) != 0) {
                    int down;

                    if (((ChainBits *)(p + 0x27C))->down) {
                        down = *(float *)(p + 0x224) <= 0.0f;
                    } else {
                        down = 0;
                    }
                    if (!down || fabsf(*(float *)(p + 0x44) - *(float *)(p + 0xE0)) > 50.0f) {
                        act = e->act;
                        break;
                    }
                }
            } else if (e->kind == 0x48) {
                if ((*(u32 *)(p + 0x13C) & 0x40000) != 0 && (a->flags & 4) != 0 && (a->flags & 0x10000000) != 0
                    && chain_open(e, step, mode)) {
                    act = e->act;
                    break;
                }
            } else {
                if (chain_open(e, step, mode) && e->kind == a->kind) {
                    act = e->act;
                    break;
                }
            }
next:
            i++;
            e--;
        } while (i < n);
    }
    return act;
}

/* A flag byte: the original tests and sets its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8_244D20;
#define BITS(p, o) ((Bits8_244D20 *)((p) + (o)))
/* The units again, from their symbol (lui / addiu). */
extern u8 g_00574DE0[];
#define UNIT_AT(i) (g_00574DE0 + (i) * 0x630)
/* The random seed and the LCG step as the original inlines it here. */
#define g_7000015C_AC (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM_AC() (g_7000015C_AC = g_7000015C_AC * 0x41C64E6D + 0x3039, g_7000015C_AC >> 0x10 & 0xFFFF)

/* unit_kind as the original inlines it here (the byte passed on). */
static inline u8 unit_kind_byte(u8 *u)
{
    u32 m = U32(u, 0x110);

    return m != 0 ? U8((u8 *)PS2_PTR(m), 0x1C) : 0x6A;
}

/* |a|, the FPU instruction. */
#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm volatile { abs.s r, a }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif

/* The game settings: the mode (+0x58), the players' officer (+0x88 + n * 0x48) and kind (+0xC8 + n * 0x48). */
extern u8 g_00669D60[];
#define SETTINGS_MODE     S32(g_00669D60, 0x58)
#define PLAYER_OFFICER(n) S32(g_00669D60 + (n) * 0x48, 0x88)
#define PLAYER_KIND(n)    U16(g_00669D60 + (n) * 0x48, 0xC8)
/* The players' action records (0xF0 bytes): flags at +0x3C. */
extern u8 g_005B49E0[][0xF0];
extern u8 g_00693970[];                  /* the game state: battle officers at +0x100C0 (0xC0 each) */
extern u16 g_0043D488[];                 /* the four "stand" actions */

/* The unit's animation block (+0x1E0): +0x30 action entry, +0x38 the attack's one, +0x40 frame,
 * +0x44 / +0x48 jump speeds, +0x58 heading, +0x60, +0x64, +0x70 queued entry, +0x74, +0x9C flags. */
#define MOVE(u) ((u) + 0x1E0)
#define PTR_AT(p, o) ((u8 *)PS2_PTR(U32(p, o)))

/* The unit's model kind (+0x1C of the model at +0x110), 0x6A without a model. */
static inline u8 unit_kind_of(u8 *u)
{
    u8 k;

    if (U32(u, 0x110) != 0)
        k = U8(PTR_AT(u, 0x110), 0x1C);
    else
        k = 0x6A;
    return k;
}

/* The angle a - b brought back to half a turn. */
static inline float turn_of(float a, float b)
{
    float d = a - b;

    if (d > PI_F)
        d -= TWO_PI_F;
    else if (d < -PI_F)
        d += TWO_PI_F;
    return d;
}

#define IS_PLAYER(u) (U8(u, 0x14E) < 2)

/* f_angle with its two operands read in the other order (as without SW2E_ASM_OUT_LAST). */
#ifndef SW2E_PC
static inline float heading_of(float x, float z)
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
#define heading_of(x, z) f_angle(x, z)
#endif

/* A bodyguard's number (0x89-0x8E). */
static inline int is_bodyguard(u32 n)
{
    int r = 0;

    if (n >= 0x89 && n < 0x8F)
        r = 1;
    return r;
}

/* The attack strength level from the player's officer (0-7). */
static inline int attack_level(u8 *u)
{
    u32 n = U8(u, 0x14E);
    int v;

    if (SETTINGS_MODE == 4)
        return 6;
    if (F32(u, 0x168) > 0.0001f && U8(u, 0x18B) == 2)
        return 7;
    if (n < 2)
        v = (u8)func_002F41E0(PLAYER_OFFICER(n));
    else if (BITS(u, 0x19C)->f7)
        v = (u8)func_002F41E0(PLAYER_OFFICER(U8(u, 0x15B)));
    else
        v = 0x13;
    v /= 2;
    return v < 6 ? v : 6;
}

static inline int is_guard_action(u16 a)
{
    if (a == 6 || a == 7 || a == 8 || a == 9 || a == 10)
        return 1;
    return 0;
}

static inline int is_ride_action(u16 a)
{
    if (a == 0x48 || a == 0x49 || a == 0x4A || a == 0x4B || a == 0x4C)
        return 1;
    return 0;
}

/* Whether the action entry can go to a stand (+0x18 bit 3 without bit 5). */
static inline int can_stand(u8 *act)
{
    return (U32(act, 0x18) & 8) && !(U32(act, 0x18) & 0x20);
}

/* Whether the unit may jump now (control bit 4). */
static inline int can_leap(u8 *u)
{
    u8 *m = MOVE(u);
    u8 *act;

    if (U32(u, 0x13C) & 0x10) {
        act = PTR_AT(m, 0x30);
        if (F32(m, 0x44) <= 0.0f) {
            if (func_00273010(u) != 0)
                return 1;
            if ((U32(act, 0x18) & 0x20) && (U32(act, 0x18) & 0x1000))
                return 1;
        }
    }
    return 0;
}

/* Starts the jump: the forward speed times the squared ground distance of the position +0x1D0 from
 * the origin, the position kept at +0x200, a 4.0 blend (?). */
static inline void leap_on(u8 *u, u8 *m)
{
    float *pos = (float *)(u + 0x1D0);

    F32(m, 0x48) *= v_distxz2(pos, PS2_PTR(0x700000C0));
    v4_copy(m + 0x20, pos);
    func_00155EF0(4.0f, u);
}

/* The game's random number (upper 16 bits), and a "stand" action picked with it. */
static inline u32 ac_random(void)
{
    return RANDOM_AC();
}
#define STAND_ACTION() g_0043D488[ac_random() & 3]

static inline int one_chance(int percent)
{
    if (ac_random() % 100 < (u32)percent)
        return 1;
    return 0;
}

/* Whether officer `who` has skill 0x27; in mode 4 three kinds have it. */
static inline int is_leaper(u32 k)
{
    if (k == 0xB || k == 0x18 || k == 0x17)
        return 1;
    return 0;
}

static inline int has_double_jump(u8 *u, int who)
{
    if (SETTINGS_MODE == 4) {
        if (PLAYER_KIND(U8(u, 0x14E)) == 0xB || PLAYER_KIND(U8(u, 0x14E)) == 0x18 || PLAYER_KIND(U8(u, 0x14E)) == 0x17)
            return 1;
        return 0;
    }
    return func_0036DC80(who, 0x27);
}

#pragma push
#pragma always_inline on
/* 0x00241250, 0x16B0 bytes, matching. Picks the unit's next action from its current action (+0x210),
 * the control bits (+0x13C) and the unit state; `*queue` is set when the new action must start
 * at once (?). `late` skips the attack button tests. Returns the action id; the caller compares
 * it with the current one. */
u16 func_00241250(u8 *u, int *queue, int late)
{
    u8 *m = MOVE(u);
    u8 *act = PTR_AT(u, 0x210);
    u16 a = U16(act, 0);
    int special = func_001BEA30(U8(PTR_AT(u, 0x110), 0x1C));
    int level = attack_level(u);

    *queue = 0;
    if (!is_guard_action(a) && (U32(act, 0x18) & 2) && (U32(u, 0x13C) & 0x80000))
        a = 6;
    if (BITS(u, 0x19E)->f2) {
        if ((U32(u, 0x13C) & 8) && !is_ride_action(a) && (U32(act, 0x18) & 0x2000000))
            a = func_002450D0(u);
    } else if ((!BITS(u, 0x19C)->f7 || U8(u, 0x15A) != 1) && (U32(u, 0x13C) & 0x40000)
               && !is_ride_action(a) && (U32(act, 0x18) & 0x2000000)) {
        a = 0x47;
    }

    if (*(int *)PS2_PTR(0x70000174) == 0 || U8(u, 0x14E) < 2 || U8(u, 0x1BA) < 5) {
        if (late == 0) {
            u8 *q = PTR_AT(m, 0x38);

            if (U32(m, 0x38) == 0 || U32(q, 0x14) == 0 || !(U32(PTR_AT(q, 0x14), 0x28) & 1)) {
                if (U32(u, 0x13C) & 0x8000)
                    a = func_00240E70(u, a, -1, level);
                if (U32(u, 0x13C) & 1)
                    a = func_00240E70(u, a, 1, level);
            }
            if (U32(u, 0x13C) & 0x10000)
                a = func_00240E70(u, a, -2, level);
            if (U32(u, 0x13C) & 2) {
                a = func_00240E70(u, a, 2, level);
                if (func_002730E0(u) != 0)
                    a = 0xCD;
            }
            if (U32(u, 0x13C) & 0x100000)
                a = func_00240E70(u, a, -0x20, level);
            if (U32(u, 0x13C) & 0x20)
                a = func_00240E70(u, a, 0x20, level);
            if (U8(u, 0x14E) >= 2 && (U32(u, 0x13C) & 0x1000000) && !BITS(u, 0x19E)->f2) {
                if (U32(u, 0x13C) & 0x8000)
                    a = func_00240E70(u, a, -0x41, level);
                if (U32(u, 0x13C) & 1)
                    a = func_00240E70(u, a, 0x41, level);
                if (U32(u, 0x13C) & 0x10000)
                    a = func_00240E70(u, a, -0x42, level);
                if (U32(u, 0x13C) & 2)
                    a = func_00240E70(u, a, 0x42, level);
                if (U32(u, 0x13C) & 0x100000)
                    a = func_00240E70(u, a, -0x60, level);
                if (U32(u, 0x13C) & 0x20)
                    a = func_00240E70(u, a, 0x60, level);
            }
        }

        if (special != 0) {
            if ((U32(u, 0x13C) & 0x20000) && func_00271300(u) == 0 && (U32(act, 0x18) & 8)
                && !(U32(act, 0x18) & 0x20)) {
                a = 0x6D;
            } else if (func_00240C00(u) != 0) {
                a = func_00240E70(u, a, 4, level);
                U8(u, 0x182) = 0;
            }
        } else if (BITS(u, 0x19C)->f1) {
            if (U32(u, 0x13C) & 0x20000)
                a = func_00240E70(u, a, -4, level);
        } else if (func_00240C00(u) != 0) {
            BITS(u, 0x19C)->f1 = 1;
            S32(m, 0x64) = 0;
            *queue = 1;
            func_001514C0(u);
            a = func_00271440(u);
        } else if (func_00271300(u) == 0 && can_stand(PTR_AT(u, 0x210)) && (U32(u, 0x13C) & 0x20000)) {
            a = 0x6D;
        }
    }

    /* A new action: forget the move speed unless the new action keeps it. */
    if (a != U16(PTR_AT(m, 0x30), 0)) {
        u8 *e = PTR_AT(PTR_AT(u, 0x110), 8) + a * 0x20;

        if (U32(e, 0x14) == 0 || !(U32(PTR_AT(e, 0x14), 0x28) & 0x80) || (U32(PTR_AT(e, 0x14), 0x28) & 1))
            S32(m, 0x48) = 0;
        return a;
    }

    if (can_leap(u)) {
        F32(m, 0x44) = 20.0f;
        BITS(m, 0x9C)->f1 = 1;
        v4_copy(m + 0x20, u + 0x1D0);
        func_00155EF0(8.0f, u);
        a = 0x45;
    }

    if ((U32(u, 0x13C) & 0x40) && func_001BEA70(unit_kind_of(u)) == 0
        && (func_002732F0(u) != 0 || ((U32(act, 0x1C) & 0x400) && !(U32(act, 0x18) & 0x20)))) {
        if (f_abs(F32(u, 0x1D0)) > 0.0001f && f_abs(F32(u, 0x1D8)) > 0.0001f)
            F32(u, 0x54) = heading_of(F32(u, 0x1D0), F32(u, 0x1D8));
        a = 0x78;
        *queue = 1;
    }

    if (IS_PLAYER(u)) {
        if ((U32(u, 0x13C) & 0x80000) && (U32(u, 0x13C) & 1) && func_00272D50(u) != 0) {
            func_0016C0B0(u);
            *(int *)PS2_PTR(0x70000D60) = 1;
            func_001C7F30(9, (float *)(u + 0x90), 0, 0x208);
        }
        if ((U32(u, 0x13C) & 0x40000) && func_00273420(u) != 0) {
            a = 0x47;
            *queue = 1;
        }
    }

    if (U32(u, 0x13C) & 0x20) {
        int done = 0;
        u8 *near = func_00240CA0(u);

        if (near != 0) {
            if (BITS(u, 0x19E)->f2)
                a = func_002450D0(u);
            else
                a = func_001511C0(u, near, 1);
            done = 1;
        }
        if (!done && func_001BEA50(unit_kind_of(u)) == 0) {
            if (func_002731E0(u) != 0 && !(U32(act, 0x18) & 0x20)) {
                BITS(m, 0x9C)->f1 = 1;
                F32(m, 0x44) = 0.0f;
                BITS(m, 0x9C)->f7 = 0;
                leap_on(u, m);
                a = 0xB;
                *queue = 1;
            } else if (U32(act, 0x18) & 8) {
                if (U32(act, 0x18) & 0x20) {
                    if (!BITS(u, 0x19E)->f2 && (U8(u, 0x14E) < 2 || is_bodyguard(U8(u, 0x14E)))) {
                        u8 *leap = PTR_AT(PTR_AT(u, 0x110), 8) + 0x1000;
                        int who = is_bodyguard(U8(u, 0x14E)) ? PLAYER_OFFICER(U8(u, 0x15B))
                                                              : PLAYER_OFFICER(U8(u, 0x14E));
                        int has = has_double_jump(u, who);

                        if (U16(leap, 2) != 0xFFFF && (unit_kind_of(u) == 6 || has != 0)) {
                            if (unit_kind_of(u) == 6 && has == 0) {
                                F32(m, 0x44) = 0.0f;
                                a = 0x82;
                            } else {
                                a = 0x80;
                                F32(m, 0x44) = 24.0f;
                            }
                            if (BITS(m, 0x9C)->f7) {
                                BITS(g_005B49E0[U8(u, 0x14E)], 0x3C)->f1 = 1;
                                BITS(m, 0x9C)->f7 = 0;
                            }
                            func_00155EF0(4.0f, u);
                            func_001D0FD0(PS2_ADDR(u));
                        }
                    }
                } else {
                    BITS(m, 0x9C)->f1 = 1;
                    BITS(m, 0x9C)->f7 = 0;
                    F32(m, 0x44) = 0.0f;
                    leap_on(u, m);
                    a = 0xB;
                }
            }
        }
    }

    /* The others switch between the plain move (5) and its three variants. */
    if (U8(u, 0x14E) >= 2 && !BITS(u, 0x19E)->f2) {
        if (a == 5) {
            if (U32(u, 0x13C) & 0x1000000)
                a = ac_random() % 3 + 0x8D;
        } else if ((a == 0x8D || a == 0x8E || a == 0x8F) && !(U32(u, 0x13C) & 0x1000000)) {
            a = 5;
        }
    }

    if (U32(act, 0x18) & 0x4000000) {
        if (U32(u, 0x13C) & 1)
            a = 0x4E;
        else if (U32(u, 0x13C) & 2)
            a = 0x4F;
    }
    if (!(U32(act, 0x18) & 0x80000000))
        S32(m, 0x60) = 0;

    /* The follow-up of the attack buttons (+8 / +10 of the action entry). */
    if ((U32(act, 0x1C) & 0x10000000) && U32(m, 0x70) == 0) {
        if (U32(u, 0x13C) & 1) {
            if (U16(act, 8) != 0xFFFF) {
                U32(m, 0x70) = U32(PTR_AT(u, 0x110), 8) + U16(act, 8) * 0x20;
                S32(m, 0x74) = 0;
            }
        } else if ((U32(u, 0x13C) & 2) && U16(act, 10) != 0xFFFF) {
            U32(m, 0x70) = U32(PTR_AT(u, 0x110), 8) + U16(act, 10) * 0x20;
            S32(m, 0x74) = 0;
        }
    }

    if (a != U16(PTR_AT(m, 0x30), 0))
        return a;

    /* Still the same action: the follow-ups of a few actions. */
    switch (U16(PTR_AT(m, 0x30), 0)) {
    default:
        return a;
    case 0:
    case 0x73:
    case 0x74:
    case 0x75:
        if (U32(u, 0x13C) & 0x4000000)
            a = 1;
        else if (U32(u, 0x13C) & 0x8000000)
            a = 2;
        else if (U32(u, 0x13C) & 0x10000000)
            a = 3;
        else if (U32(u, 0x13C) & 0x20000000)
            a = 4;
        break;
    case 5:
    case 0x8D:
    case 0x8E:
    case 0x8F:
    case 1:
    case 2:
    case 3:
    case 4:
        if (!(U32(u, 0x13C) & 0x4000000) && !(U32(u, 0x13C) & 0x8000000)
            && !(U32(u, 0x13C) & 0x10000000) && !(U32(u, 0x13C) & 0x20000000))
            a = STAND_ACTION();
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (U32(u, 0x13C) & 0x4000000)
            a = 7;
        else if (U32(u, 0x13C) & 0x8000000)
            a = 8;
        else if (U32(u, 0x13C) & 0x10000000)
            a = 9;
        else if (U32(u, 0x13C) & 0x20000000)
            a = 10;
        else
            a = 6;
        if (!(U32(u, 0x13C) & 0x80000))
            a = STAND_ACTION();
        break;
    case 0xB:
        if (!(U32(u, 0x13C) & 0x100000))
            a = 0xC;
        break;
    case 0x24:
        if (S32(m, 0x40) > 3)
            a = 0x3E;
        else if (S32(m, 0x40) > 0 && (U32(u, 0x13C) & 0x783F))
            a = 0x3E;
        break;
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
        if (U32(act, 0x18) & 0x4000000) {
            float d = turn_of(F32(m, 0x58), F32(u, 0x54));

            if (f_abs(d) < 0.008726646f)
                a = 0x48;
            else
                a = 0x49;
        } else if (U32(u, 0x13C) & 0x4000000) {
            a = 0x49;
        } else if (U32(u, 0x13C) & 0x8000000) {
            a = 0x4A;
        } else if (U32(u, 0x13C) & 0x10000000) {
            a = 0x4B;
        } else if (U32(u, 0x13C) & 0x20000000) {
            a = 0x4C;
        } else {
            a = 0x48;
        }
        if (!(U32(u, 0x13C) & 0x40000))
            a = 0x4D;
        break;
    case 0x6D:
        if (func_00271300(u) != 0 || !(U32(u, 0x13C) & 0x20000))
            a = STAND_ACTION();
        break;
    case 0x38:
        if (func_0016C070(u) != 0 || BITS(u, 0x19C)->f5)
            a = 0x38;
        else if (S32(m, 0x40) > 5)
            a = 0x6F;
        else if (U16(u, 0x190) == 0 && (U32(u, 0x13C) & 0x783F))
            a = 0x6F;
        if (U16(u, 0x190) != 0)
            U16(u, 0x190)--;
        break;
    case 0x39:
        if (func_0016C070(u) != 0 || BITS(u, 0x19C)->f5)
            a = 0x39;
        else if (S32(m, 0x40) > 5)
            a = 0x71;
        else if (U16(u, 0x190) == 0 && (U32(u, 0x13C) & 0x783F))
            a = 0x71;
        if (U16(u, 0x190) != 0)
            U16(u, 0x190)--;
        break;
    case 0x62:
        if (U32(u, 0x13C) & 1) {
            U8(u, 0x159)++;
            if (IS_PLAYER(u)) {
                int k = func_003B0310(g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0);

                if (k >= 0 && k < 0x19F && func_0036DC80(k, 0x22) != 0) {
                    int v = func_0036DBA0(k, 0x22);

                    if (v > 0 && one_chance(v * 30))
                        U8(u, 0x159)++;
                }
            }
        }
        break;
    }
    return a;
}
#pragma pop

/* The volley table (0x48-byte entries after 0x10 bytes). */
typedef struct {
    u8 _0[0x1A];
    u8 sound;                            /* +0x1A, 0xFF = none */
    u8 _1B[0x2D];
} Volley;
typedef struct {
    u8 _0[0x10];
    Volley entry[1];
} VolleyFile;
extern ps2ptr g_0045D2FC;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) AcVec;

static inline Volley *volley(int idx)
{
    Volley *v = (Volley *)((u8 *)PS2_PTR(g_0045D2FC) + 0x10);

    return &v[idx];
}

/* A random number from -half to half (whole steps). */
#define AC_SPREAD(half) ((float)(ac_random() % ((half) * 2)) - (float)(half))

/* 0x00243F10, 0x34C bytes, matching. Fires a projectile of the volley entry `idx` down onto the unit: it starts 400
 * above and 400 behind the unit's facing (+0x70) with a random +-50 spread and flies to a point 600 ahead
 * with a random +-200 spread; plays the entry's sound (+0x1A) at the start. */
void func_00243F10(u8 *u, int idx)
{
    Volley *e = volley(idx);
    int snd;
    AcVec start;
    AcVec target;
    AcVec v;

    v4_scale(&v, u + 0x70, -400.0f);
    start.x = AC_SPREAD(50);
    start.z = AC_SPREAD(50);
    start.y = 0.0f;
    start.w = 0.0f;
    start.y -= 400.0f;
    v4_add(&v, &v, u + 0x40);
    v4_add(&start, &start, &v);
    v4_scale(&v, u + 0x70, 600.0f);
    target.x = AC_SPREAD(200);
    target.z = AC_SPREAD(200);
    target.y = 0.0f;
    target.w = 0.0f;
    v4_add(&v, &v, u + 0x40);
    v4_add(&target, &target, &v);
    v4_sub(&v, &target, &start);
    v4_normal(&v, &v);
    if (e->sound != 0xFF) {
        func_0015E890(&snd, e->sound);
        func_002A6910(snd, 0, (u8 *)&start);
    }
    func_001ACA70(func_00177ED0(), (u8 *)e, (float *)&start, (float *)&v, u);
}

/* 0x00244260, 0x1C4 bytes, matching. Fires a projectile of the volley entry `idx` from a point 300 along
 * the unit's facing with a random +-400 spread on the ground plane, in the facing direction;
 * plays the entry's sound (+0x1A) there. */
void func_00244260(u8 *u, int idx)
{
    Volley *e = volley(idx);
    int snd;
    AcVec start;
    AcVec ahead;

    v4_scale(&ahead, u + 0x70, 300.0f);
    start.x = AC_SPREAD(400);
    start.z = AC_SPREAD(400);
    start.y = 0.0f;
    start.w = 0.0f;
    v4_add(&ahead, &ahead, u + 0x40);
    v4_add(&start, &start, &ahead);
    if (e->sound != 0xFF) {
        func_0015E890(&snd, e->sound);
        func_002A6910(snd, 0, (u8 *)&start);
    }
    func_001ACA70(func_00177ED0(), (u8 *)e, (float *)&start, (float *)(u + 0x70), u);
}

typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } SBits8g_x;
/* 0x00244AC0, 0x120 bytes, matching. */
static int func_00244AC0(u8 *param_1)
{
    int a;
    u8 k;

    if (((SBits8g_x *)(param_1 + 0x19C))->f7 != 0)
        return 1;
    a = *(int *)(param_1 + 0x118);
    if (a == 0x27 || a == 0x28 || a == 0x2F || (u32)(a - 0x39) < 7)
        return 1;
    k = *(int *)(param_1 + 0x110) != 0 ? *(u8 *)PS2_PTR((*(int *)(param_1 + 0x110) + 0x1C)) : 0x6A;
    if (k == 0x1C || k == 0x1D || k == 0x22 || k == 0x23 || k == 0x2E || k == 0x2F || k == 0x1E
        || k == 0x1F || k == 0x2C || k == 0x2D || k == 0x33 || (u32)(k - 0x36) < 4)
        return 1;
    return 0;
}

/* One candidate of func_00244BE0 (16 bytes on the original stack). */
typedef struct {
    float action;   /* the unit's action (+0x118) as a float, never read back */
    int index;      /* the unit's number (+0x14E) */
    int pad[2];
} Candidate;

/* 0x00244BE0, 0x138 bytes, matching. Picks at random one of the 0x8F units, other than `self`, that is
 * active (+0x198 bit 1), passes func_00244AC0 == 0 and whose action (+0x118) lies in [lo1, hi1]
 * or [lo2, hi2]. Returns that unit, or 0 when there is none. */
static u8 *func_00244BE0(u8 *self, int lo1, int hi1, int lo2, int hi2)
{
    Candidate list[0x8F];
    int n = 0;
    int i;
    Candidate *c = list;
    u8 *o;

    for (i = 0; i < 0x8F; i++) {
        o = UNIT_AT(i);
        if (!BITS(o, 0x198)->f1)
            continue;
        if (self == o)
            continue;
        if (func_00244AC0(o) != 0)
            continue;
        if (S32(o, 0x118) < lo1 || hi1 < S32(o, 0x118)) {
            if (S32(o, 0x118) < lo2 || S32(o, 0x118) > hi2)
                continue;
        }
        c->action = (float)S32(o, 0x118);
        c->index = U8(o, 0x14E);
        n++;
        c++;
    }
    if (n == 0)
        return 0;
    return UNIT_AT(list[n != 0 ? RANDOM_AC() % n : 0].index);
}


/* 0x00244D20, 0x3B0 bytes, matching. Makes the unit take the look and action of another unit: the unit
 * at +0x15B when +0x19C bit 7 is set (its +0x15A/+0x15B/+0x160/+0x164 are kept), else one picked
 * by func_00244BE0 in an order set by the hit's flags (+0x2C bits 0x20 / 0x10). Without one it
 * only goes to state 0xF. Its bodyguards follow. */
void func_00244D20(u8 *u, u8 *hit)
{
    int keep = 0;
    u8 *o;
    u8 s2;
    u8 s1;
    float f160;
    float f164;

#ifdef SW2E_PC
    s1 = s2 = 0;   /* the original leaves them unset when not kept */
    f160 = f164 = 0.0f;
#endif
    if (BITS(u, 0x19C)->f7) {
        s2 = U8(u, 0x15A);
        s1 = U8(u, 0x15B);
        f160 = F32(u, 0x160);
        f164 = F32(u, 0x164);
        keep = 1;
        o = UNIT_AT(s1);
    } else if (U32(hit, 0x2C) & 0x20) {
        o = func_00244BE0(u, 0, 0x1B, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0x1C, 0x21, 0x2E, 0x38);
        if (o == 0)
            o = func_00244BE0(u, 0x22, 0x32, 0x40, 0x40);
    } else if (U32(hit, 0x2C) & 0x10) {
        o = func_00244BE0(u, 0x1C, 0x21, 0x2E, 0x38);
        if (o == 0)
            o = func_00244BE0(u, 0, 0x1B, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0x22, 0x32, 0x40, 0x40);
    } else {
        o = func_00244BE0(u, 0x22, 0x32, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0, 0x1B, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0x1C, 0x21, 0x2E, 0x38);
    }

    if (o == 0) {
        func_0015FB50(u, 0xF);
        return;
    }

    {
        int act = S32(o, 0x118);
        u8 b156 = U8(u, 0x156);
        u8 b154 = U8(u, 0x154);
        u8 b14f = U8(u, 0x14F);
        int i;
        u8 kind;

        if (act >= 0 && act < 0x1C)
            b14f = 0;
        else if (!(act < 0x1C) && act < 0x39)
            b14f = U8(o, 0x14F);

        func_00166160(u);
        kind = unit_kind_byte(o);
        func_001656E0(u, S32(o, 0x118), kind, U8(o, 0x158), b156, b154, b14f, 0);
        func_00164DA0(u, 1);
        if (keep) {
            BITS(u, 0x19C)->f7 = 1;
            F32(u, 0x160) = f160;
            F32(u, 0x164) = f164;
            U8(u, 0x15A) = s2;
            U8(u, 0x15B) = s1;
            func_00253CB0(u, s2);
        }
        BITS(u, 0x19E)->f2 = 1;
        func_0015FB50(u, 0xF);
        func_00253C70(u);
        if (U8(u, 0x14E) < 2)
            func_0016C7A0(U8(u, 0x14E));

        if (!BITS(u, 0x19C)->f7) {
            for (i = 0; i < 3; i++) {
                u8 *g = UNIT_AT(i + (U8(u, 0x14E) * 3 + 0x89));

                if (g != 0 && BITS(g, 0x198)->f1)
                    func_00244D20(g, hit);
            }
        }
    }
}

extern ps2ptr g_0045D2C0;                /* the camera (small data) */
extern u32 g_00412C60[];                 /* the kinds' flags */

/* The angle brought back to half a turn. */
static inline float half_turn(float a)
{
    a -= (float)(int)(0.5f + a / TWO_PI_F) * TWO_PI_F;
    a = f_max(a, -PI_F);
    return f_min(a, PI_F);
}

/* 0x002468A0, 0x22C bytes, matching. Draws the object of the draw record `rec` (+0x10 timing, +0x14 the
 * object matrix and data, +0x1C strength) shaken sideways (to the camera at 0x45D2C0 + 0x1C0)
 * by a decaying sine of time +4: the matrix translation is moved for the draw and put back. */
void func_002468A0(u8 *rec)
{
    u8 *t = PTR_AT(rec, 0x10);
    u8 *obj = PTR_AT(rec, 0x14);
    u32 flags = g_00412C60[(u8)func_001FF100(U16(obj, 0x54), 0xB)];
    u8 *cam = (u8 *)PS2_PTR(g_0045D2C0);
    u8 *pos = obj + 0x30;
    float saved[4][4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float amp = 4.0f - 20.0f * F32(t, 4);
    float a = half_turn(81.68141f * F32(t, 4));

    v4_sub(d, cam + 0x1C0, pos);
    v4_normal(d, d);
    v4_cross(side, PS2_PTR(0x70000010), d);
    v4_scale(side, side, amp * f_sin(a));
    m4_copy(saved, obj);
    m4_move(obj, obj, side);
    if (!(flags & 0x4000))
        func_001FF450(F32(rec, 0x1C), obj);
    else
        func_002DCAF0(F32(rec, 0x1C), obj);
    m4_copy(obj, saved);
}
