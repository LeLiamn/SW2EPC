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
#define func_001CF430 func_001CF430_hdr
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0016C810
#undef func_001CF430
void func_001CF430(unsigned char *, int, float);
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

typedef struct {             /* an action's hit record */
    u8 pad0[5], start, last; /* +5, +6 the action's first and last frames */
    s8 guard_push;           /* +7 the push when guarded, on a hit, and the lift */
    s8 push, lift;
    s8 air_push, air_lift;   /* +0xA the same in the air */
    u16 react, air_react;    /* +0xC the reactions */
    u8 pad10[2];
    u16 nodes;               /* +0x12 where its effects come from: body nodes, weapons (12-15) */
    s8 down_lift;            /* +0x14 */
    u8 slow;                 /* +0x15 the length of the hit stop */
    u8 fx_from, fx_to;       /* +0x16 the frames of its effects (0xFF: none) */
    u8 fx;                   /* +0x18 the effect */
    u8 pad19;
    u8 say, say_at;          /* +0x1A a voice and its frame (0xFF: none) */
    u16 w1C;
    u8 pad1E[2];
    short turn_end;          /* +0x20 the last frame it may turn (negative: never) */
    short cancel;            /* +0x22 the first frame another action may start (0: any) */
    u8 pad24[4];
    u32 flags, flags2;       /* +0x28 */
} ActHit;
typedef struct {             /* an action (0x20 bytes) */
    u16 id, motion, next;    /* 0xFFFF as next: stay on the last frame */
    u16 w6, slot1, slot0;    /* +8, +0xA the motions of the extra slots (0xFFFF: none) */
    u8 text0, text0_at, text1, text1_at;     /* +0xC two messages and their frames (0xFF: none) */
    float gravity;           /* +0x10 */
    SW2E_PFIELD(ActHit *) hit;       /* +0x14 */
    u32 flags18, flags;
} ActRec;
typedef struct { u8 pad0[8]; int length; } MotionHead;
typedef struct { SW2E_PFIELD(MotionHead *) m; u8 pad4[0x10]; float ground; u8 pad18[8]; } MotionRec;
typedef struct { u8 pad0[8]; u32 acts; } DescCount;
typedef struct { u32 w0; SW2E_PFIELD(DescCount *) head; SW2E_PFIELD(ActRec *) acts; u8 padC[0x10]; u8 weapon; } UnitDesc;
typedef struct { SW2E_PFIELD(MotionRec *) all; u8 pad4[0x4C]; SW2E_PFIELD(MotionRec *) more; u8 pad54[0x7C]; } WeaponMotions;
typedef struct { float left, len; } BlendTime;
typedef struct { float pos[4], rot[4]; u8 pad20[0x50]; } BlendNode;
typedef struct { u8 pad0[0x204]; u32 node_count; SW2E_PFIELD(BlendNode *) nodes; u32 w20C; BlendTime blend; } BlendActor;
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
    float push[4], run[4];
    SW2E_PFIELD(ActRec *) act;       /* +0x30 */
    SW2E_PFIELD(ActRec *) prev;      /* +0x34 the action before */
    SW2E_PFIELD(ActRec *) queued;    /* +0x38 */
    float frame;
    int loops;               /* +0x40 */
    float fall, gait;        /* +0x44 its falling and running speeds */
    float push_speed, turn_rate;     /* +0x4C */
    float speed;             /* +0x54 */
    float yaw;               /* +0x58 the direction it turns to */
    float time;              /* +0x5C */
    u8 pad60[4];
    float stop;              /* +0x64 the hit stop */
    float step, step2;       /* +0x68 this frame's time step */
    SW2E_PFIELD(ActRec *) extra;     /* +0x70 */
    float extra_frame;
    short held_shot;         /* +0x78 the effect kept while the hit lasts (-1: none) */
    u8 pad7A[6];
    short shots[6];          /* +0x80 the projectiles stored (-1: none) */
    u8 pad8C[4];
    ps2ptr w90, w94;         /* +0x90 the unit held */
    u16 h98, h9A;
    Bits8 bits;              /* +0x9C */
    u8 pad9D[3];
    ps2ptr other;            /* +0xA0 the unit it struggles with */
    ps2ptr wA4, link;        /* +0xA8 the unit it is attached to */
    ps2ptr rider;            /* +0xAC */
} UnitAct;
typedef struct {             /* a unit (the fields used by the functions rewritten on it) */
    u8 pad0[0x40];
    float pos[4], turn[4];   /* turn[1]: its yaw */
    u8 pad60[0x10];
    float dir[4];            /* +0x70 the way it faces */
    float root[4];           /* +0x80 the motion's root offset */
    float foot[4];           /* +0x90 */
    u8 padA0[0x30];
    u8 cell[0x10];           /* +0xD0 */
    float ground;            /* +0xE0 the ground's height */
    u8 padE4[4];
    FlagBits bE8;
    u8 padE9[7];
    float carried[4];        /* +0xF0 */
    u8 pad100[0x10];
    SW2E_PFIELD(UnitDesc *) desc;    /* +0x110 */
    u32 w114;
    int state;               /* +0x118 */
    SW2E_PFIELD(BlendActor *) actor;
    u8 pad120[0x1C];
    u32 controls;            /* +0x13C */
    u8 pad140[8];
    u16 w148, w14A;          /* the hits' flags: in their active frames, and always */
    u8 pad14C[2];
    u8 player;               /* +0x14E */
    u8 pad14F[6];
    u8 b155, b156, b157;
    u8 b158, b159;
    u8 guard_state;          /* +0x15A a bodyguard's: 0-3 */
    u8 b15B;
    u16 w15C, w15E;
    float guard_time;        /* +0x160 the frames it has left */
    u8 pad164[4];
    float boost;             /* +0x168 */
    int w16C;
    u8 pad170[2];
    u16 w172;
    u8 pad174[4];
    short officer;           /* +0x178 */
    u8 pad17A[4];
    u8 b17E, b17F, b180, b181, b182;
    u8 pad183[4];
    u8 b187;
    u8 pad188[2];
    u8 b18A, b18B;
    u8 pad18C[4];
    short w190;
    u16 w192, w194;
    u8 b196;                 /* the bodyguards called */
    u8 pad197;
    Bits8 b198;
    u8 pad199[3];
    Bits8 b19C, b19D, b19E, b19F;
    u8 pad1A0[0x2C];
    short w1CC, w1CE;
    float held[4];           /* +0x1D0 the direction held */
    UnitAct anim;            /* +0x1E0 */
} UnitFrame;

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

/* v_distxz2 with its first point evaluated first. */
#ifndef SW2E_PC
static inline float v_apart2(const void *a, const void *b)
{
    float r;

    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf2, vf1
        vnop
        vnop
        vnop
        vmulz.x vf6, vf31, vf3z
        vnop
        vnop
        vmulax.x ACC, vf3, vf3x
        vmaddz.x vf4, vf6, vf3z
        vnop
        vnop
        vnop
        qmfc2 $9, vf4
        mtc1 $9, r
        .set reorder
    }
    return r;
}
#else
#define v_apart2(a, b) v_distxz2(a, b)
#endif

float vu0_angle(float x, float z);
void vu0_sincos(float a, float *s, float *c);     /* VU0 micro subroutine 0x20 */               /* VU0 micro subroutine 0x30 (atan2?) */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70: rotation about Y */

extern u8 g_005B5078[][0xD0];            /* per weapon kind: motion tables (+0, +0x10, +0x20, +0x50) */
extern u8 g_00669D60[];                  /* the settings */
extern u8 g_005B5060[][0xD0];            /* the weapon kinds */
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
void func_00152250(Unit *u, u16 *act, u8 *hit, int other, u32 base)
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

/* An officer's record (0xC0 bytes, the fields used here). */
typedef struct {
    u8 pad0[0x80];
    short w0, w2, w4, w6, life;
    u8 pad8A[4];
    short turn_speed;        /* +0x8E degrees a frame, on a mount */
    float speed, jump;       /* +0x90 */
    u8 pad98[0x20];
    u32 flags, wBC;
} OfficerRec;

static inline OfficerRec *unit_officer(UnitFrame *u)
{
    return (OfficerRec *)(g_00693970 + u->officer * 0xC0 + 0x100C0);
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
void func_00153C40(Unit *u, u8 *hit, float *dir, u32 base)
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

/* The usual flinch: pushed back, the hit's reaction (+0xC, +1 from behind, some swapped for
 * officers with flag +0xAB, some varied at random), the lift (+9) and the hit stop by damage. */
static inline void unit_flinch(UnitFrame *u, ActHit *hit, float *dir, u32 back, short damage)
{
    UnitAct *m = &u->anim;
    u16 a, b;
    int dmg = damage;

    flat_normalise(dir);
    v4_scale(m->push, dir, -1.0f);
    m->push_speed = (float)hit->push;
    a = hit->react;
    b = officer_reaction((Unit *)u, a + (back & 0xFF));
    if (b == a) {
        if (a == 0x1A) {
            if ((RANDOM() & 0xFFFF) % 100 < 50)
                b = 0x7C;
        } else if (a == 0x20) {
            u32 r = (RANDOM() & 0xFFFF) % 100;

            if (r < 33)
                b = 0x7E;
            else if (r < 66)
                b = 0x90;
        } else if (a == 0x92) {
            if ((RANDOM() & 0xFFFF) % 100 < 50)
                b = 0x94;
        }
    }
    func_00156AF0((Unit *)u, b);
    if (hit->lift != 0 && (SW2E_PGET(ActRec *, m->act)->flags18 & 0x20)) {
        u->anim.fall = (float)hit->lift;
        u->anim.bits.f1 = 1;
    }
    if ((SW2E_PGET(ActRec *, m->act)->flags18 & 0x8000420) == 0) {
        int len = S32(act_motion((Unit *)u, PS2_PTR(m->act)), 8);

        m->speed = (float)len / (float)(len + (short)NOT_ABOVE((short)dmg / 2, 25));
    }
}

/* Lifted: pushed back slowly, action 0x2C (+1 from behind). */
static inline void unit_lift(UnitFrame *u, float *dir, u32 back)
{
    UnitAct *m = &u->anim;

    flat_normalise(dir);
    v4_scale(m->push, dir, -1.0f);
    m->push_speed = 3.0f;
    func_00156AF0((Unit *)u, (back & 0xFF) + 0x2C);
    u->anim.fall = 10.0f;
    u->anim.bits.f1 = 1;
}

/* Shortens the time (to 30 frames) of the first bodyguard called by player `u`. */
static inline void hurry_guard(UnitFrame *u)
{
    int k;

    for (k = 0; k < 3; k++) {
        UnitFrame *e = (UnitFrame *)g_00574DE0[k + (u->player * 3 + 0x89)];

        if (e != 0 && e->b198.f1 && e->guard_state != 2 && e->guard_state != 3
            && !(e->guard_time <= 30.0f)) {
            e->guard_time = 30.0f;
            break;
        }
    }
}

#pragma push
#pragma inline_depth(8)
#pragma opt_strength_reduction off
/* 0x00153E50, 0x12E8 bytes, matching. Takes hit `hit` from `v` along `dir` for `damage`: guard break
 * (the unit's description changes), stun, the reaction by the unit's state (on a mount, in the
 * air, knocked down, special officers...), the hit stop, the players' effect timers, then the
 * damage itself (func_0015EA30). The mount's result when riding. */
int func_00153E50(UnitFrame *u, Unit *v, ActHit *hit, int unused, float *dir, short damage, int quiet)
{
    UnitAct *m = &u->anim;
    int stunned = 0, ret = 0, broke = 0;
    ActRec *act = SW2E_PGET(ActRec *, m->act);
    OfficerRec *rec = unit_officer(u);
    float zero = 0.0f;
    int back = (u8)!(zero < v_dot(u->dir, dir));

    if (rec->flags & 2)
        u->w172 = 0;
    if (hit->flags2 & 0x400)
        u->w172 = 0;
    if (hit->w1C & 8)
        func_00245360(PS2_ADDR(u), PS2_ADDR((u8 *)hit));
    if (u->b19D.f3)
        u->b19D.f3 = 0;
    if (func_00153DA0((Unit *)u, v, (u8 *)rec) != 0) {
        int k;
        u8 *s;

        SW2E_PSET(u->desc, (UnitDesc *)g_005B7120);
        broke = 1;
        u->b19D.f0 = 0;
        for (k = 0, s = (u8 *)u; k < 4; k++, s += 0x70) {
            if (BIT(s, 0x2DC, 0))
                func_0016E910(s + 0x290);
        }
        u->b158 = 0x6C;
        func_00164B40((Unit *)u, 0);
        if (u->actor != 0) {
            float pos[4];

            func_0016A0D0((Unit *)u, pos, 0x15);
            g_70000D60 = 1;
            func_001C7F30(8, pos, dir, 0);
        }
    }
    if ((u32)(u->state - 0x3D) < 3) {
        func_002A6D20(u->player, 0x229);
        return 0;
    }
    if (u->anim.link != 0) {
        ret = func_00153610((Unit *)u, (u8 *)hit, back, dir, (u8 *)rec, quiet, &stunned);
    } else if (u->w172 > 0) {
        func_00153AB0((Unit *)u, (u8 *)hit, dir);
    } else if (!(rec->flags & 2) && func_00153990((Unit *)u, v, (u8 *)rec) != 0) {
        func_00153B30((Unit *)u, v, (u8 *)hit, dir);
    } else if (hit->flags2 & 0x400) {
        if (act->flags18 & 0x20)
            func_00153C40((Unit *)u, (u8 *)hit, dir, back);
        else
            unit_flinch(u, hit, dir, back, damage);
    } else if (!(act->flags18 & 0x60) && broke) {
        func_00151D60((Unit *)u);
    } else if (u->b19C.f5) {
        func_00152250((Unit *)u, (u16 *)act, (u8 *)hit, rec->flags & 2, back);
    } else if (rec->flags & 2) {
        if (act->flags18 & 0x20)
            func_00153C40((Unit *)u, (u8 *)hit, dir, back);
        else if ((act->flags18 & 0x40) && (hit->flags2 & 2))
            func_00152190((Unit *)u, (u8 *)act, (u8 *)hit);
        else
            func_00151EB0((Unit *)u, (u8 *)hit, back, dir);
    } else if (quiet) {
        m->stop = 5.0f;
        stunned = 1;
    } else if (act->flags18 & 0x20) {
        func_00153C40((Unit *)u, (u8 *)hit, dir, back);
    } else if ((act->flags18 & 0x40000) && !(hit->flags2 & 0x400)) {
        if (U32(PTR(DESC(u), 8) + hit->react * 0x20, 0x18) & 0x400)
            unit_flinch(u, hit, dir, back, damage);
        else
            unit_lift(u, dir, back);
    } else if ((act->flags18 & 0x40) && (hit->flags2 & 2)) {
        func_00152190((Unit *)u, (u8 *)act, (u8 *)hit);
        u->w190 = 10;
    } else {
        unit_flinch(u, hit, dir, back, damage);
    }
    if ((hit->flags & 0x10000) && !(SW2E_PGET(ActRec *, m->act)->flags18 & 0x8000420) && !stunned
        && hit->slow != 0)
        m->speed = (float)U32(act_motion((Unit *)u, PS2_PTR(m->act)), 8) / (float)hit->slow;
    if (u->player < 2 && !stunned)
        hurry_guard(u);
    if (!u->b19C.f7) {
        int charged = u->b19F.f4;
        int special = (rec->flags & 2) != 0;

        if (special)
            special = !(charged != 0);
        func_0015EA30((Unit *)u, v, (u8 *)hit, damage, charged, special, quiet);
        u->b19F.f4 = 0;
    }
    return ret;
}
#pragma pop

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
static int func_00155310(Unit *u, float dt, float speed)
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
static int func_00155360(Unit *u, float dt, float g)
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
static int func_00155980(Unit *u, float dt)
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
static int func_00155A80(Unit *u, float dt)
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
static int func_00155B20(float dt, Unit *u)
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

/* 0x00156070, 0x6B0 bytes, matching. Starts a transition to the new action: the length from the motion
 * pair, the pose saved (the root at its height only), and the same for the two extra motion
 * slots (+0x290 + 0x44 / +0x300 + 0x44) when the action uses them. */
void func_00156070(Unit *u)
{
    UnitMove *m;
    float *first;
    ActorUnit *w;
    u8 *q;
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
    if (U16(PS2_PTR(m->act), 0xA) != 0xFFFF) {
        q = u + 0x290;
        if (BIT(q, 0x4C, 2))
            slot_transition((ExtraSlot *)q, t);
    }
    if (U16(PS2_PTR(m->act), 8) != 0xFFFF) {
        q = u + 0x300;
        if (BIT(q, 0x4C, 2))
            slot_transition((ExtraSlot *)q, t);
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

typedef struct { u8 pad00[0xCA]; u8 vibration; } PadSettings;
#define VIBRATION(p) (((PadSettings *)(g_00669D60 + (p) * 0x48))->vibration)

/* The motion of the current action (a record of the weapon kind's tables, or a shared one). */
static inline MotionRec *motion_rec(UnitFrame *u, ActRec *act)
{
    u8 *d = (u8 *)SW2E_PGET(UnitDesc *, u->desc);
    u8 *a = PTR(d, 8) + act->id * 0x20;
    u8 *r;

    if ((U32(a, 0x1C) & 0x40000000) != 0) {
        int n = U16(a, 2);

        r = g_005BA688 + n * 0x20;
    } else if ((U32(a, 0x1C) & 0x80000000) != 0) {
        int n = U16(a, 2);

        r = PS2_LOADP(u8 *, g_005B50C8[U8(d, 0x1C)]) + n * 0x20;
    } else {
        int n = U16(a, 2);

        r = PS2_LOADP(u8 *, g_005B5078[U8(d, 0x1C)]) + n * 0x20;
    }
    return (MotionRec *)r;
}

/* Starts moving upwards at `v`. */
static inline void unit_rise(UnitFrame *u, float v)
{
    u->anim.fall = v;
    u->anim.bits.f1 = 1;
}

/* An angle turned by `a`, in (-pi, pi]. */
static inline float turned(float r, float a)
{
    r = r + a;
    return PI < r ? r - TWO_PI : -PI >= r ? TWO_PI + r : r;
}

/* Turns the unit by `turn` at once; `on`: flag 0 of +0x27C. */
static inline void unit_turn(UnitFrame *u, UnitAct *a, float turn, s8 on)
{
    float y = turned(u->turn[1], turn);

    a->yaw = y;
    u->turn[1] = y;
    a->turn_rate = 0.0f;
    a->bits.f0 = on;
}

/* Ends a transition; whether there was one. */
static inline int end_blend(BlendTime *b)
{
    if (!(b->len <= 0.0f)) {
        b->left = 0.0f;
        b->len = 0.0f;
        return 1;
    }
    return 0;
}

/* The frame an action starts at. */
static inline int first_frame(UnitFrame *u)
{
    ActHit *hit = SW2E_PGET(ActHit *, SW2E_PGET(ActRec *, u->anim.act)->hit);

    if (hit != 0 && (hit->flags & 0x800000))
        return hit->start;
    return 0;
}

typedef enum { SLOT_0, SLOTS = 4 } SlotIndex;

/* 0x00156AF0, 0xD60 bytes, matching. Starts action `id` (an index into the unit's description: ignored
 * when out of range, without motion, or a mounted action the weapon kind lacks): the root
 * movement settled, the previous action kept (+0x214), the speeds by the action's kind, getting
 * off or throwing, the turn the action makes (by the direction held or its flags), the model's
 * extra motion slots and the transition, and the action's state reset. */
void func_00156AF0(Unit *unit, u16 id)
{
    UnitFrame *u = (UnitFrame *)unit;
    UnitAct *a = &u->anim;
    float moved[4] = {0.0f};
    int keep = 0;
    UnitDesc *d = SW2E_PGET(UnitDesc *, u->desc);
    ActRec *act, *prev;
    ActHit *hit;
    MotionRec *was, *now;
    float turn;

    if (SW2E_PGET(DescCount *, d->head)->acts <= id
        || (act = &SW2E_PGET(ActRec *, d->acts)[id], act->motion == 0xFFFF))
        return;
    if ((act->flags & 0x80000000) && !BIT(g_005B5060[d->weapon], 0x6C, 0))
        return;
    if (id != 0x55 && id != 0x56)
        func_00155F70((Unit *)u, moved);
    a->prev = a->act;
    was = motion_rec(u, SW2E_PGET(ActRec *, a->act));
    SW2E_PSET(a->act, act);
    prev = SW2E_PGET(ActRec *, a->prev);
    if (prev != 0 && (!(prev->flags18 & 0x20) || (prev->flags18 & 0x800))
        && (prev->flags18 & 0x800) && !(prev->flags18 & 0x40) && id != 0x45)
        a->gait = a->push_speed;
    act = SW2E_PGET(ActRec *, a->act);
    hit = SW2E_PGET(ActHit *, act->hit);
    if (act->id == 0x34 || act->id == 0x35) {
        a->fall = 5.0f;
        a->bits.f1 = 1;
        a->gait *= 0.5f;
        a->push_speed *= 0.5f;
        if (u->player < 2)
            func_0016CB60((u8 *)u, VIBRATION(u->player), 1, 0xFF, 0xF);
    } else if (act->id == 0x36 || act->id == 0x37) {
        a->fall = 7.0f;
        a->bits.f1 = 1;
        a->gait *= 0.75f;
        a->push_speed *= 0.75f;
        if (u->player < 2)
            func_0016CB60((u8 *)u, VIBRATION(u->player), 1, 0xFF, 0xF);
    }
    prev = SW2E_PGET(ActRec *, a->prev);
    if (prev != 0 && !(act->flags18 & 0x8000000) && (prev->flags18 & 0x8000000))
        func_00155E50((Unit *)u);
    if (hit != 0 && (hit->flags2 & 0x800) && a->other != 0)
        func_00155DB0((Unit *)u, (u8 *)hit);
    if (!(act->flags18 & 0x800))
        u->w16C = 0;
    now = motion_rec(u, SW2E_PGET(ActRec *, a->act));
    if (((SW2E_PGET(ActRec *, a->prev)->flags18 & 0x40000000) && (SW2E_PGET(ActRec *, a->act)->flags18 & 0x20))
        || ((SW2E_PGET(ActRec *, a->prev)->flags18 & 0x40000) && (SW2E_PGET(ActRec *, a->act)->flags18 & 0x800)
            && (SW2E_PGET(ActRec *, a->act)->flags18 & 0x20))) {
        float y = u->foot[1] - now->ground;

        unit_rise(u, a->fall);
        v4_copy(a->run, u->held);
        if (g_00669DB8[0] != 4)
            if (!(y <= u->ground))
                u->pos[1] = u->ground;
            else
                u->pos[1] = y;
    }
    turn = 0.0f;
    if (g_00669DB8[0] != 4) {
        if ((SW2E_PGET(ActRec *, a->act)->id == 1 || SW2E_PGET(ActRec *, a->act)->id == 2
             || SW2E_PGET(ActRec *, a->act)->id == 3 || SW2E_PGET(ActRec *, a->act)->id == 4)
            && 0.0001f < v_distxz2(u->held, VEC_ZERO) && u->b155 == 0) {
            turn = wrap_angle(angle_xz(u->held[0], u->held[2]) - u->turn[1]);
        } else if (SW2E_PGET(ActRec *, a->act)->flags18 & 0x4000) {
            turn = PI;
            keep = u->b155 == 1;
        } else if (SW2E_PGET(ActRec *, a->act)->flags18 & 0x8000) {
            turn = -1.5707964f;
            keep = u->b155 == 1;
        } else if (SW2E_PGET(ActRec *, a->act)->flags18 & 0x10000) {
            turn = 1.5707964f;
            keep = u->b155 == 1;
        } else {
            turn = 0.0f;
        }
    }
    if (u->state == 0x3C)
        unit_turn(u, a, turn, 0);
    else
        unit_turn(u, a, turn, 1);
    if (SW2E_PGET(BlendActor *, u->actor) != 0 && u->b155 == 0) {
        BlendNode *n;

        n = &SW2E_PGET(BlendNode *, SW2E_PGET(BlendActor *, u->actor)->nodes)[1];
        n->rot[0] = turned(n->rot[0], -turn);
        n = &SW2E_PGET(BlendNode *, SW2E_PGET(BlendActor *, u->actor)->nodes)[8];
        n->rot[0] = turned(n->rot[0], turn);
    }
    if (SW2E_PGET(BlendActor *, u->actor) != 0) {
        SlotIndex i;

        if (SW2E_PGET(ActRec *, a->act)->flags & 0x2000000) {
            if (!u->b19D.f0) {
                for (i = 0; i < SLOTS; i++) {
                    if (BIT((u8 *)u + i * 0x70, 0x2DC, 0))
                        func_0016E910((u8 *)u + i * 0x70 + 0x290);
                }
                func_00164B40((Unit *)u, 1);
                u->b19D.f0 = 1;
            }
        } else if (u->b19D.f0) {
            for (i = 0; i < SLOTS; i++) {
                if (BIT((u8 *)u + i * 0x70, 0x2DC, 0))
                    func_0016E910((u8 *)u + i * 0x70 + 0x290);
            }
            func_00164B40((Unit *)u, 0);
            u->b19D.f0 = 0;
        }
        prev = SW2E_PGET(ActRec *, a->prev);
        if (prev != 0 && (prev->flags & 0x10) && SW2E_PGET(BlendActor *, u->actor) != 0)
            func_00148B60(SW2E_PGET(u8 *, u->actor), 0xE, 0x15);
    }
    if (SW2E_PGET(BlendActor *, u->actor) != 0) {
        AnimSlot *s;

        if (end_blend(&SW2E_PGET(BlendActor *, u->actor)->blend))
            a->bits.f5 = 0;
        if (SW2E_PGET(ActRec *, a->act)->slot0 != 0xFFFF) {
            s = (AnimSlot *)((u8 *)u + 0x290);
            if (s->on.f2)
                end_blend(&SW2E_PGET(BlendActor *, s->actor)->blend);
        }
        if (SW2E_PGET(ActRec *, a->act)->slot1 != 0xFFFF) {
            s = (AnimSlot *)((u8 *)u + 0x300);
            if (s->on.f2)
                end_blend(&SW2E_PGET(BlendActor *, s->actor)->blend);
        }
        if (!keep) {
            int blend = (short)SW2E_PGET(ActRec *, a->act)->w6 > 0;

            if (SW2E_PGET(ActRec *, a->prev)->next == SW2E_PGET(ActRec *, a->act)->id
                && (SW2E_PGET(ActRec *, a->prev)->flags18 & 0x80000))
                blend = 0;
            if (blend && was != now)
                func_00156070((Unit *)u);
        }
    }
    a->frame = (float)first_frame(u);
    a->time = 0.0f;
    a->loops = 0;
    a->speed = 1.0f;
    SW2E_PSET(a->queued, (ActRec *)0);
    a->bits.f4 = a->bits.f3;
    a->bits.f3 = 0;
    a->h98 = 0xFFFF;
    a->bits.f6 = 1;
    if (!(SW2E_PGET(ActRec *, a->act)->flags18 & 0x800))
        u->b19F.f0 = 0;
    if (!(SW2E_PGET(ActRec *, a->act)->flags18 & 0x8000000))
        u->b19F.f6 = 0;
    func_00150930((Unit *)u);
    func_0016A1C0((Unit *)u);
    func_00156720((Unit *)u);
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
void func_001580D0(Unit *u, u16 id, u8 *hit)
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
static void func_00159650(Unit *u, u8 *hit, float t)
{
    if (BIT(u, 0x19C, 5) == 0) {
        if ((hit[5] != 0 || hit[6] != 0) && !(t < (float)(int)hit[5]) && t <= (float)(int)hit[6])
            U16(u, 0x148) |= U16(hit, 0x12);
        U16(u, 0x14A) |= U16(hit, 0x12);
        U16(u, 0x14A) &= 0xFFC0;
    }
}

/* Whether the action passes frame `k` in this step. */
static inline int at_frame(UnitAct *a, int k, float dt)
{
    float f = (float)k;

    if (!(f < a->frame) && !(a->frame + dt <= f))
        return 1;
    return 0;
}
/* The same for a time already read. */
static inline int at_frame_f(float t, float k, float dt)
{
    if (!(k < t) && !(t + dt <= k))
        return 1;
    return 0;
}

/* Whether the actor is in a transition. */
static inline int is_blending(UnitFrame *u)
{
    BlendActor *actor = SW2E_PGET(BlendActor *, u->actor);

    if (actor != 0 && actor->blend.len > 0.0f)
        return 1;
    return 0;
}

extern u8 g_00406470[12][4];             /* the body nodes the hits come from (+0) */

float (*func_0014F810(u8 *actor, u32 node))[4];

typedef struct {             /* an effect in use (0xC0 bytes) */
    u8 pad0[0x30];
    float pos[4];
    u8 pad40[0x44];
    float f84;
    u8 pad88[4];
    Bits8 b8C;
    u8 pad8D[7];
    u16 id;                  /* +0x94 */
    u8 pad96[0x2A];
} EffectUse;
typedef struct {             /* an attack effect's record (0x48 bytes) */
    u8 pad0[0x30];
    u32 flags;
    u8 pad34[0x10];
    u8 reach;                /* +0x44 how far along its axis it starts */
    u8 pad45[3];
} HitEffect;

/* Emits attack effect `eff` from node matrix `m` (its offset along the axis the effect names),
 * facing along that axis (or the unit's facing), with its spreads, storing and musou gain. */
static inline void attack_effect(UnitFrame *u, ActHit *hit, HitEffect *eff, const void *m)
{
    float dir[4];
    float pos[4];
    float off[4];
    EffectUse *e;

    v4_copy(off, PS2_PTR(0x70000030));
    if (eff->flags & 0x200000)
        off[0] = (float)(int)eff->reach;
    else if (eff->flags & 0x800000)
        off[1] = (float)(int)eff->reach;
    else if (eff->flags & 0x1000000)
        off[2] = (float)(int)eff->reach;
    else
        off[0] = (float)(int)eff->reach;
    off[3] = 1.0f;
    m4_apply(pos, m, off);
    v4_div(pos, pos, pos[3]);
    if (eff->flags & 0x200000) {
        off[0] = 1.0f;
        off[3] = 0.0f;
        m4_apply(dir, m, off);
    } else if (eff->flags & 0x800000) {
        off[1] = 1.0f;
        off[3] = 0.0f;
        m4_apply(dir, m, off);
    } else if (eff->flags & 0x1000000) {
        off[2] = 1.0f;
        off[3] = 0.0f;
        m4_apply(dir, m, off);
    } else {
        v4_copy(dir, u->dir);
    }
    e = (EffectUse *)func_00177ED0();
    func_001AC980((u8 *)e, (u8 *)eff, pos, dir, (Unit *)u);
    if (!u->b19C.f7)
        func_001AE1D0((u8 *)e, (u8 *)eff);
    if (eff->flags & 0x20000)
        func_00158420((Unit *)u, (u8 *)eff, (u8 *)pos, dir);
    else if (eff->flags & 0x800)
        func_00158540((Unit *)u, (u8 *)eff, (u8 *)pos, dir);
    if (eff->flags & 8) {
        func_001580D0((Unit *)u, e->id, (u8 *)hit);
    } else if (hit->flags & 0x40000) {
        if (u->anim.held_shot != -1) {
            func_001AE090(g_005ADD80[u->anim.held_shot]);
            u->anim.held_shot = -1;
        }
        u->anim.held_shot = e->id;
        e->f84 = 0.0f;
        e->b8C.f1 = 1;
    }
    if (u->player < 2 && (eff->flags & 0x2000))
        func_001595B0((Unit *)u);
}

/* The attack effects of hit `hit` at frame `t` (+`dt`): once at its frame +0x16 (or each frame
 * of +0x16 to +0x17), from each body node (bits 0-11 of +0x12) and weapon (bits 12-15) it names,
 * or the stored projectiles. */
/* Whether the step enters a new whole frame. */
static inline int new_frame(float t, float dt)
{
    int old = (int)(t - dt);

    return old != (int)t;
}

static inline void attack_effects(UnitFrame *u, ActHit *hit, float t, float dt, int force)
{
    int fire = force;

    func_00159650((Unit *)u, (u8 *)hit, t);
    if (g_00669DB8[0] == 4) {
        fire = force;           /* as in the original: a branch each */
    } else if (hit->fx_from == 0xFF && hit->fx_to == 0xFF) {
        fire = force;
    } else if (hit->fx_from == hit->fx_to) {
        fire = at_frame_f(t, (float)(int)hit->fx_from, dt);
    } else if (new_frame(t, dt)) {
        fire = 1;
        if (t < (float)(int)hit->fx_from)
            fire = 0;
        if (fire)
            fire = t <= (float)(int)hit->fx_to;
    }
    if (fire) {
        HitEffect *eff = (HitEffect *)shot_of(hit->fx);

        if (hit->flags2 & 0x100) {
            func_00158270((Unit *)u, (u8 *)eff, (u8 *)hit);
        } else {
            int k;

            for (k = 0; k < 0x10; k++) {
                if (hit->nodes & (1 << k)) {
                    if (k < 0xC) {
                        attack_effect(u, hit, eff, func_0016A170((Unit *)u, g_00406470[k][0]));
                    } else {
                        int n = k - 0xC;
                        int s;
                        AnimSlot *slot = (AnimSlot *)((u8 *)u + 0x290);

                        for (s = 0; s < 4; s++, slot++) {
                            if (slot->on.f0 && slot->on.f2)
                                attack_effect(u, hit, eff, func_0014F810(PS2_PTR(slot->actor), (u8)n));
                        }
                    }
                }
            }
        }
    }
}

/* Drops the stored projectiles more than 10000 units away. */
static inline void drop_far_shots(UnitFrame *u)
{
    UnitAct *a = &u->anim;
    int any = 0;
    int i, j;

    for (i = 0; i < 6; i++) {
        if (a->shots[i] != -1) {
            u8 *e = g_005ADD80[a->shots[i]];

            if (100000000.0f < v_apart2(u->pos, ((EffectUse *)e)->pos)) {
                func_001AE090(e);
                any = 1;
                a->shots[i] = -1;
            }
        }
    }
    j = 0;
    if (any) {
        for (i = 0; i < 6; i++) {
            if (a->shots[i] != -1) {
                if (j != i) {
                    a->shots[j++] = a->shots[i];
                    a->shots[i] = -1;
                } else {
                    j++;
                }
            }
        }
    }
}

#pragma push
#pragma inline_depth(8)
/* 0x001596F0, 0x14DC bytes, matching. The attack effects of the unit's actions this frame (the main action
 * and the extra one at +0x250), unless the model is in a transition; the two shots of actions
 * 0x4E / 0x4F at frame 1; the held effect dropped when the hit ends; stored projectiles more
 * than 10000 units away dropped. */
void func_001596F0(Unit *unit, float dt)
{
    UnitFrame *u = (UnitFrame *)unit;
    UnitAct *a = &u->anim;
    ActHit *hit = SW2E_PGET(ActHit *, SW2E_PGET(ActRec *, a->act)->hit);

    u->w148 = 0;
    u->w14A = 0;
    if (u->actor != 0 && SW2E_PGET(BlendActor *, u->actor)->node_count >= 2 && !is_blending(u)) {
        if (hit != 0)
            attack_effects(u, hit, a->frame, dt, 0);
        if (a->extra != 0)
            attack_effects(u, SW2E_PGET(ActHit *, SW2E_PGET(ActRec *, a->extra)->hit), a->extra_frame, dt, 0);
    }
    if (!is_blending(u)) {
        if (SW2E_PGET(ActRec *, a->act)->id == 0x4E) {
            if (at_frame_f(a->frame, 1.0f, dt))
                func_00158660((Unit *)u, 0);
        } else if (SW2E_PGET(ActRec *, a->act)->id == 0x4F) {
            if (at_frame_f(a->frame, 1.0f, dt))
                func_00158660((Unit *)u, 7);
        }
    }
    if (a->held_shot != -1 && (hit == 0 || !(hit->flags & 0x40000))) {
        func_001AE090(g_005ADD80[a->held_shot]);
        a->held_shot = -1;
    }
    drop_far_shots(u);
}
#pragma pop

extern u32 g_00669FA4[];                  /* the battle's phase? */
extern int g_0045D37C;                   /* (small data) */
extern u8 g_0074B868[][0x70];            /* per player: the hints shown (+8) */
extern s8 g_00406430[0x1A][2];           /* per weapon kind: two frames of action 0xB4 */

#ifdef SW2E_PC
#define swing_sounds(u, side, dt) func_001CF430(dt, (Unit *)(u), side)
#else
#define swing_sounds(u, side, dt) func_001CF430((Unit *)(u), side, dt)
#endif
void func_001D0C20(Unit *u, int a);
void func_002409B0(Unit *u);
void func_002444A0(Unit *u, u8 *hit);
void func_00244490(Unit *u, u8 *hit);
void func_00245510(Unit *u, u8 *hit);
void func_002454E0(Unit *u, u8 *hit);
void func_001D1B50(Unit *u);
void func_00244540(Unit *u);

/* Whether an action still allows turning at frame `t` (its hit's +0x20; never when negative). */
static inline int turns_at(ActRec *act, float t)
{
    ActHit *hit = SW2E_PGET(ActHit *, act->hit);
    short s;

    if (hit == 0)
        return 1;
    s = hit->turn_end;
    if (s < 0)
        return 0;
    if (s >= 0 && s < (short)(int)t)
        return 0;
    return 1;
}

/* Calls 1, 2 or 3 bodyguards of `kind` (by the hit's +0x2C bits 0x10 / 0x20). */
static inline void call_guards(UnitFrame *u, ActHit *hit, u8 kind)
{
    func_00158CD0((Unit *)u, 4);
    if (hit->flags2 & 0x20) {
        func_001589B0((Unit *)u, kind, 0);
        func_001589B0((Unit *)u, kind, 1);
        func_001589B0((Unit *)u, kind, 2);
        u->b196 = 3;
    } else if (hit->flags2 & 0x10) {
        func_001589B0((Unit *)u, kind, 0);
        func_001589B0((Unit *)u, kind, 1);
        u->b196 = 2;
    } else {
        func_001589B0((Unit *)u, kind, 0);
        u->b196 = 1;
    }
}

/* Whether a player's hints are shown or have to be. */
static inline int has_hints(u8 p, u32 flags)
{
    int ok = flags != 0;

    if (!ok)
        ok = *(u32 *)(g_0074B868[p] + 8) != 0;
    return ok;
}

/* The weapon kind (0x6A without a description). */
static inline u8 unit_weapon(UnitFrame *u)
{
    if (SW2E_PGET(UnitDesc *, u->desc) != 0)
        return SW2E_PGET(UnitDesc *, u->desc)->weapon;
    return 0x6A;
}

/* 0x0015ABD0, 0x12D0 bytes, matching. A unit's action each frame (`dt`): a queued action (+0x278); the
 * mounted states (+0x155); struggles; the locked target's turning; the model's foot / ground
 * contacts; the hints shown to the players by what the hit allows; the hit's special moves at
 * its first frame (bodyguards, musou...); sounds at fixed frames. 0 while the hit stop (+0x244)
 * runs. */
int func_0015ABD0(Unit *unit, float dt)
{
    UnitFrame *u = (UnitFrame *)unit;
    UnitAct *a = &u->anim;
    ActRec *act = SW2E_PGET(ActRec *, a->act);
    UnitDesc *d = SW2E_PGET(UnitDesc *, u->desc);
    ActHit *hit = SW2E_PGET(ActHit *, act->hit);

    if (g_00669DB8[0] == 4 || g_00669DB8[0] == 2)
        return 1;
    if (a->h98 != 0xFFFF) {
        u8 *other;

        a->fall = -1.0f;
        a->bits.f1 = 1;
        a->gait = 0.0f;
        v4_copy(a->run, VEC_ZERO);
        func_00156AF0((Unit *)u, a->h98);
        a->bits.f7 = 1;
        other = PS2_PTR(a->other);
        if (other != 0) {
            func_0016BD30((Unit *)u);
            func_00150A10(other);
        }
    }
    switch (u->b155) {
    case 0: {
        float t;
        u32 flags;

        if (func_00240C00((Unit *)u) != 0)
            a->stop = 0.0f;
        if (u->anim.bits.f2) {
            int x, y;

            if (a->other != 0 && func_001578D0((Unit *)u, &x, &y) != 0)
                func_00157B60((Unit *)u, x, y);
            a->stop = 0.0f;
        }
        if (u->player < 2) {
            if (a->bits.f4) {
                float speed, turn;

                turn = func_00157EE0((Unit *)u, &speed);
                if (a->w90 != 0 && turns_at(act, a->frame)) {
                    a->yaw = turned(u->turn[1], turn);
                    a->turn_rate = speed;
                    a->bits.f0 = 0;
                }
            }
        } else {
            a->w90 = 0;
            a->bits.f4 = 0;
        }
        if (u->b181 == 0 && SW2E_PGET(BlendActor *, u->actor) != 0 && !u->b19C.f7) {
            if (act->id == 5)
                swing_sounds(u, 0, dt);
            else if (act->flags18 & 0x100)
                swing_sounds(u, 1, dt);
            else if ((act->flags18 & 0x10000000) && (act->flags18 & 0x80))
                swing_sounds(u, 2, dt);
        }
        if ((u32)(act->id - 0x6D) < 2 && (int)a->time > 0x19)
            func_001D0C20((Unit *)u, 1);
        else if (g_0076E700[u->player] & 1)
            func_001D0C20((Unit *)u, 0);
        t = a->frame;
        flags = 0;
        if (u->player < 2 && SW2E_PGET(BlendActor *, u->actor) != 0) {
            if ((act->flags18 & 1) && g_00669FA4[0] - 2 < 2 && func_00190610((u8 *)u + 0x40, 0x100) == 0)
                func_00253D20((Unit *)u);
        } else if (u->b181 == 0 && SW2E_PGET(BlendActor *, u->actor) != 0 && g_0045D37C == 0
                   && (act->flags18 & 1) && g_00669FA4[0] - 2 < 2
                   && func_00190610((u8 *)u + 0x40, 0x100) == 0) {
            func_00253D20((Unit *)u);
        }
        if (hit != 0) {
            if (t < (float)(int)hit->start && t < (float)(int)hit->fx_from) {
                if (hit->flags & 1)
                    flags |= 1;
                if (hit->flags2 & 0x8000000)
                    flags |= 2;
                if (hit->flags & 0x4000000)
                    flags |= 8;
                if (hit->flags & 0x8000000)
                    flags |= 4;
                if (hit->w1C & 0x40)
                    flags |= 0x10;
                if (u->b17F > 1 && u->b17E > 0)
                    flags |= 0x100000 << (u->b17E - 1);
                if ((hit->w1C & 0x20) && at_frame_f(t, 1.0f, dt) && u->player >= 2)
                    func_00253300(0xC, (Unit *)u);
            } else if (hit->w1C & 0x100) {
                if (d->weapon == 2) {
                    if (t < (float)(int)hit->last)
                        flags |= 0x10000;
                } else if (d->weapon != 8 && d->weapon != 0xF) {
                    flags |= 0x20000;
                }
            }
            if (d->weapon == 8 && !(hit->w1C & 0x100) && t < (float)(int)hit->last)
                flags |= 0x80;
            if (u->player < 2) {
                if (hit->flags2 & 0x80000) {
                    if (!(t < (float)(int)hit->start)) {
                        if (d->weapon == 2)
                            flags |= 0x60;
                        if (d->weapon == 0x15)
                            flags |= 0x300;
                    }
                } else if (!(u->boost <= 0.0001f)) {
                    if (d->weapon == 2)
                        flags |= 0x20;
                    if (d->weapon == 0x15)
                        flags |= 0x100;
                }
                if (hit->flags & 0x20000) {
                    if (!(t < (float)(int)hit->start))
                        flags |= 0xC00;
                } else if (u->b19E.f1) {
                    flags |= 0x400;
                } else if (hit->w1C & 0x80) {
                    if (!(t < (float)(int)hit->start))
                        flags |= 0x3000;
                } else if (u->w192 != 0) {
                    flags |= 0x1000;
                }
                if (hit->flags2 & 0x80) {
                    if (!(t < (float)(int)hit->start))
                        flags |= 0xC000;
                } else if (u->b19E.f0) {
                    flags |= 0x4000;
                } else if (hit->w1C & 0x10) {
                    if (!(t < (float)(int)hit->start))
                        flags |= 0xC0000;
                } else if (u->b19E.f3) {
                    flags |= 0x40000;
                }
                if (d->weapon == 0xF && (hit->w1C & 0x100))
                    flags &= 0xFE0FFFFF;
            }
        } else if (u->player < 2) {
            if (!(u->boost <= 0.0001f)) {
                if (d->weapon == 2)
                    flags |= 0x20;
                if (d->weapon == 0x15)
                    flags |= 0x100;
            }
            if (u->b19E.f1)
                flags |= 0x400;
            else if (u->w192 != 0)
                flags |= 0x1000;
            if (u->b19E.f0)
                flags |= 0x4000;
            else if (u->b19E.f3)
                flags |= 0x40000;
        }
        {
            int p = u->player;

            if (has_hints(p, flags) && !u->b19C.f7)
                func_00240790(p, flags);
        }
        if (d->weapon == 0x15)
            func_002409B0((Unit *)u);
        if (u->b19E.f5) {
            if (u->b17E > 0 && u->b17F > 0)
                flags |= 0x100000 << (u->b17E - 1);
            func_00240A60((Unit *)u, flags);
        }
        if (u->player < 2 && hit != 0 && at_frame(a, hit->start, dt)) {
            if (hit->flags2 & 0x400000) {
                call_guards(u, hit, 0);
            } else if (hit->flags2 & 0x800000) {
                call_guards(u, hit, 1);
            } else if (hit->flags & 0x10000000) {
                func_001D1610((Unit *)u, u->player);
            } else if (hit->flags2 & 0x10000000) {
                func_001589B0((Unit *)u, 3, 0);
                u->b196 = 1;
            } else if ((hit->w1C & 2) || (hit->flags2 & 1)) {
                func_00243DF0((Unit *)u, (u8 *)hit);
            } else if (hit->flags2 & 0x200) {
                func_002445A0((Unit *)u, (u8 *)hit);
            } else if (hit->flags2 & 0x80) {
                func_00244540((Unit *)u);
            } else if (hit->flags & 0x20000) {
                func_00244570(PS2_ADDR(u), PS2_ADDR(hit));
            } else if (hit->w1C & 4) {
                func_00244D20((Unit *)u, (u8 *)hit);
            } else if (hit->flags2 & 0x4000000) {
                func_001D1B50((Unit *)u);
            } else if (hit->w1C & 0x10) {
                func_002454E0((Unit *)u, (u8 *)hit);
            } else if (hit->flags2 & 0x40) {
                func_002453C0(PS2_ADDR(u), PS2_ADDR(hit));
            } else if (hit->w1C & 0x80) {
                func_00245510((Unit *)u, (u8 *)hit);
            } else if (hit->w1C & 0x1000) {
                func_00244490((Unit *)u, (u8 *)hit);
            } else if (hit->w1C & 0x2000) {
                func_002444A0((Unit *)u, (u8 *)hit);
            }
        }
        if (hit != 0) {
            if (hit->flags & 0x200000) {
                if (at_frame(a, hit->start, dt)) {
                    u->b19D.f3 = 1;
                    g_70000D60 = 0;
                    func_001C7F30(0x65, u->pos, 0, 0);
                    func_00253300(0x17, (Unit *)u);
                }
            } else if (hit->flags & 0x400000) {
                if (at_frame(a, hit->start, dt))
                    u->b19D.f3 = 0;
            }
        }
        if (u->player < 2) {
            if (act->id == 0xE || act->id == 0xF || act->id == 0xB1) {
                if (at_frame(a, 2, dt))
                    func_001CF3E0((Unit *)u, 0);
                else if (at_frame(a, 6, dt))
                    func_001CF3E0((Unit *)u, 1);
            } else if (act->id == 0x79) {
                if (at_frame(a, 20, dt))
                    func_001CF3E0((Unit *)u, 0);
                else if (at_frame(a, 23, dt))
                    func_001CF3E0((Unit *)u, 1);
            } else if (act->id == 0xB4) {
                u8 k = unit_weapon(u);

                if (k < 0x1A && k >= 0) {
                    if (g_00406430[k][0] >= 0 && at_frame(a, g_00406430[k][0], dt))
                        func_001CF3E0((Unit *)u, 1);
                    if (g_00406430[k][1] >= 0 && at_frame(a, g_00406430[k][1], dt))
                        func_001CF3E0((Unit *)u, 0);
                }
            }
        }
        break;
    }
    case 1:
        if (u->b181 == 0 && SW2E_PGET(BlendActor *, u->actor) != 0 && !u->b19C.f7) {
            switch (act->id) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 0x13:
            case 0x14:
            case 0x99:
            case 0x9A:
            case 0x1C:
                swing_sounds(u, 0, dt);
                break;
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
                swing_sounds(u, 1, dt);
                break;
            }
        }
        break;
    case 2:
        break;
    }
    if (!(a->stop <= 0.0001f)) {
        a->stop -= dt;
        a->stop = 0.0f > a->stop ? 0.0f : a->stop;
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

/* Whether the action's hit has bit 0x100. */
static inline u32 hit_bit_100(ActRec *act)
{
    ActHit *hit = SW2E_PGET(ActHit *, act->hit);

    return hit != 0 ? hit->flags & 0x100 : 0;
}

/* Whether the unit turns while it moves: its action does, or on a mount the actions 3 to 6. */
static inline int turns_freely(UnitFrame *u)
{
    if (SW2E_PGET(ActRec *, u->anim.act)->flags18 & 0x10000000)
        return 0;
    if (hit_bit_100(SW2E_PGET(ActRec *, u->anim.act)))
        return 0;
    if (SW2E_PGET(ActRec *, u->anim.act)->flags18 & 0x80)
        return 1;
    if (u->state == 0x3C && (SW2E_PGET(ActRec *, u->anim.act)->id == 3
                             || SW2E_PGET(ActRec *, u->anim.act)->id == 4
                             || SW2E_PGET(ActRec *, u->anim.act)->id == 5
                             || SW2E_PGET(ActRec *, u->anim.act)->id == 6))
        return 1;
    return 0;
}

/* Keeps the direction the unit has. */
static inline void stop_turning(UnitFrame *u, UnitAct *a)
{
    a->yaw = u->turn[1];
    a->turn_rate = 0.0f;
    a->bits.f0 = 0;
}

/* An angle from degrees. */
/* `d` degrees in radians. */
static inline float radians(int d)
{
    return PI * (float)d / 180.0f;
}

/* Whether the unit is on foot. */
/* Whether the unit is on foot. */
static inline int on_foot(UnitFrame *u)
{
    return u->state < 0x3C;
}

/* How far the unit turns a frame: `foot`, or its officer's rate on a mount. */
static inline float turn_rate(UnitFrame *u, float foot)
{
    return on_foot(u) ? foot : radians(unit_officer(u)->turn_speed);
}

/* Turns towards the direction held at `rate` a frame, when the action allows it. */
static inline void aim_held(UnitFrame *u, float rate)
{
    UnitAct *a = &u->anim;

    if (!turns_at(SW2E_PGET(ActRec *, u->anim.act), u->anim.frame)) {
        stop_turning(u, a);
    } else if (!(v_distxz2(u->held, VEC_ZERO) <= 0.0001f)) {
        a->yaw = angle_xz(u->held[0], u->held[2]);
        a->turn_rate = rate;
        a->bits.f0 = 0;
    } else {
        stop_turning(u, a);
    }
}

/* The angle left to turn. */
static inline float angle_left(UnitFrame *u, UnitAct *a)
{
    float y = u->turn[1];

    return wrap_angle(a->yaw - y);
}

/* Turns towards the aim at its rate for `dt` (at once with flag 0), the motion's root offset
 * turned with the unit. */
static inline void turn_to_aim(UnitFrame *u, float dt)
{
    UnitAct *a = &u->anim;
    float turn[4];
    float d;

    if (u->anim.link != 0)
        return;
    d = angle_left(u, a);

    if (f_abs(d) < 0.008726646f) {
        u->turn[1] = a->yaw;
        return;
    }
    v4_copy(turn, u->turn);
    if (a->bits.f0) {
        a->bits.f0 = 0;
    } else {
        if (d < -a->turn_rate)
            d = -a->turn_rate;
        else if (!(d <= a->turn_rate))
            d = a->turn_rate;
        else
            a->turn_rate = 0.0f;
        d *= dt;
        if (!(SW2E_PGET(ActRec *, a->act)->flags18 & 0x800000)) {
            float off[4], at[4], now[4], was[4], m[4][4];

            v4_copy(was, u->pos);
            v4_copy(off, u->root);
            off[1] = 0.0f;
            v4_add(at, u->pos, off);
            m4_turn_y(m, UNIT_MATRIX, d);
            m4_apply(off, m, off);
            v4_add(now, was, off);
            v4_sub(off, at, now);
            v4_add(u->pos, was, off);
        }
    }
    turn[1] = turned(turn[1], d);
    v4_copy(u->turn, turn);
}

/* The running speed: the officer's + 1.5 in the special state, else by its condition. */
static inline float run_speed(UnitFrame *u)
{
    u8 *rec = (u8 *)unit_officer(u);
    float *s = (float *)(rec + 0x80);

    if (special_plain(u))
        return 1.5f + s[4];
    return func_003B00A0(rec);
}

/* The jump speed: 14 in mode 4, else the officer's (by its distance when it is carried). */
static inline float jump_speed(UnitFrame *u)
{
    float *s;
    u8 *c;

    if (g_00669DB8[0] == 4)
        return 14.0f;
    s = (float *)((u8 *)unit_officer(u) + 0x80);
    c = u->cell;
    if (((FlagBits *)(c + 0x18))->f1 == 1) {
        if (v_distxz2(c + 0x20, VEC_ZERO) < 100.0f)
            return 0.75f * s[5];
        return 0.25f * s[5];
    }
    return s[5];
}

/* The row of a weapon item in the speed table. */
static inline int weapon_row(u16 item)
{
    switch (item) {
    case 0x633: return 0;
    case 0x635: return 1;
    case 0x637: return 2;
    case 0x639: return 3;
    case 0x63B: return 4;
    case 0x63D: return 5;
    case 0x63F: return 6;
    case 0x641: return 7;
    case 0x643: return 8;
    case 0x645: return 9;
    case 0x647: return 10;
    case 0x649: return 11;
    case 0x64B: return 12;
    case 0x64D: return 13;
    case 0x64F: return 14;
    case 0x651: return 15;
    case 0x653: return 16;
    case 0x655: return 17;
    case 0x657: return 18;
    case 0x659: return 19;
    case 0x65B: return 20;
    case 0x65D: return 21;
    case 0x65F: return 22;
    case 0x661: return 23;
    case 0x663: return 24;
    case 0x665: return 25;
    case 0x433: return 62;
    case 0x435: return 63;
    case 0x437: return 64;
    case 0x439: return 65;
    case 0x43B: return 66;
    case 0x43D: return 67;
    case 0x43F: return 68;
    case 0x441: return 69;
    case 0x443: return 70;
    case 0x445: return 71;
    case 0x447: return 72;
    case 0x449: return 73;
    case 0x44B: return 74;
    case 0x44D: return 75;
    case 0x44F: return 76;
    case 0x451: return 77;
    case 0x453: return 78;
    case 0x455: return 79;
    case 0x457: return 80;
    case 0x459: return 81;
    case 0x45B: return 82;
    case 0x45D: return 83;
    case 0x45F: return 84;
    case 0x461: return 85;
    case 0x463: return 86;
    case 0x465: return 87;
    case 0x467: return 88;
    case 0x469: return 89;
    case 0x46B: return 90;
    case 0x46D: return 91;
    case 0x46F: return 92;
    case 0x471: return 93;
    case 0x473: return 94;
    case 0x475: return 95;
    case 0x477: return 96;
    case 0x479: return 97;
    case 0x47B: return 98;
    case 0x47D: return 99;
    case 0x47F: return 100;
    case 0x481: return 101;
    case 0x483: return 102;
    case 0x485: return 103;
    case 0x4A7: return 0x68;
    case 0x4A9: return 0x69;
    }
    return 0;
}

/* The speed multiplier of a common weapon. */
static inline float kind_speed(u8 kind)
{
    return kind >= 0x1A ? 1.0f : g_00406380[kind];
}

/* The row of a special weapon. */
static inline u8 item_row(u8 kind)
{
    return weapon_row(func_001BE9B0(kind));
}

/* The speed multiplier of the unit's weapon. */
static inline float weapon_speed(UnitFrame *u)
{
    int kind = SW2E_PGET(UnitDesc *, u->desc)->weapon;

    if (kind >= 0x1A && u->player < 2) {
        u8 row;

        if (func_001BE9B0(kind) == 0xFFFF)
            return 1.0f;
        row = item_row(kind);
        if (row >= 0x3E)
            return g_00406380[0];
        return g_00406380[row];
    }
    return kind_speed(kind);
}

/* Moves at `speed` along the direction held, or where it faces when `free` and they differ. */
static inline void move_on(UnitFrame *u, float speed, float dt, int free)
{
    UnitAct *a = &u->anim;
    float d[4];
    float c = v_dot(u->held, u->dir);

    if (free && f_abs(c) < 0.9999f) {
        a->gait = speed * dt;
        v4_scale(d, u->dir, speed * dt);
        v4_add(u->pos, u->pos, d);
    } else {
        a->gait = speed * dt;
        v4_scale(d, u->held, speed * dt);
        v4_add(u->pos, u->pos, d);
    }
}

/* Turns the unit: the actions 1 to 4 aim at the direction held first. */
static inline void aim_step(UnitFrame *u, UnitAct *a, int id, float dt)
{
    if (!a->bits.f6) {
        id = (u16)id;
        if ((id == 1 || id == 2 || id == 3 || id == 4) && u->b155 == 0) {
            if (!(v_distxz2(u->held, VEC_ZERO) <= 0.0001f)) {
                a->yaw = angle_xz(u->held[0], u->held[2]);
                a->turn_rate = 0.05235988f;
                a->bits.f0 = 0;
                turn_to_aim(u, dt);
            }
        } else {
            turn_to_aim(u, dt);
        }
    }
}

/* Moves by the action: 0x100 slowly along the direction held, 0x80 a run. */
static inline void walk(UnitFrame *u, ActRec *act, ActHit *hit, float dt)
{
    if (act->flags18 & 0x100) {
        float k;

        if (u->state == 0x3C) {
            if (u->anim.rider != 0 && ((UnitFrame *)PS2_PTR(u->anim.rider))->player < 2)
                k = 0.5f;
            else
                k = 0.25f;
        } else {
            if (SW2E_PGET(UnitDesc *, u->desc)->weapon <= 0x19
                || (SW2E_PGET(UnitDesc *, u->desc)->weapon >= 0x3E && SW2E_PGET(UnitDesc *, u->desc)->weapon < 0x68)
                || SW2E_PGET(UnitDesc *, u->desc)->weapon == 0x68 || SW2E_PGET(UnitDesc *, u->desc)->weapon == 0x69)
                k = 0.4f;
            else
                k = 0.2f;
        }
        move_on(u, k * run_speed(u), dt, 0);
    } else if (act->flags18 & 0x80) {
        if (hit != 0) {
            if (g_00669DB8[0] != 4)
                func_00155310((Unit *)u, dt, 3.0f + run_speed(u));
        } else if (u->state < 0x3C) {
            float speed;
            int free;

            if (act->flags18 & 0x10000000) {
                float run = run_speed(u);

                speed = run * weapon_speed(u);
                free = 0;
            } else {
                speed = run_speed(u);
                free = 1;
            }
            move_on(u, speed, dt, free);
        } else {
            move_on(u, run_speed(u), dt, 1);
        }
    }
}

#pragma push
#pragma inline_depth(8)
/* 0x0015C2A0, 0x1B8C bytes, matching. A unit's movement each frame: aiming at the direction held (10 or
 * 5 degrees a frame on foot, the officer's +0x8E on a mount), turning towards the aim, the
 * facing vector, the run (by the weapon's or item's multiplier, along the held direction or the
 * facing), the push of the mount, jumps, gravity and pushes, being held, and the side placement
 * of actions 0x55 / 0x56. */
void func_0015C2A0(Unit *unit, float dt)
{
    UnitFrame *u = (UnitFrame *)unit;
    UnitAct *a = &u->anim;
    ActRec *act = SW2E_PGET(ActRec *, a->act);
    ActHit *hit = SW2E_PGET(ActHit *, act->hit);
    int id = act->id;
    float y;

    if (!(act->flags18 & 0x4000000)) {
        if (hit != 0 && !(hit->flags & 0x100)) {
            if (!(v_distxz2(u->held, VEC_ZERO) <= 0.0001f))
                aim_held(u, turn_rate(u, 0.08726647f));
            else if (a->w90 == 0)
                stop_turning(u, a);
        } else if (turns_freely(u)) {
            aim_held(u, turn_rate(u, 0.17453294f));
        }
    }
    aim_step(u, a, id, dt);
    y = u->turn[1];
    y = PI < y ? y - TWO_PI : -PI >= y ? TWO_PI + y : y;
    u->turn[1] = y;
    {
        float s, c;

        f_sincos(y, &s, &c);
        u->dir[0] = s;
        u->dir[2] = c;
        u->dir[1] = 0.0f;
    }
    if ((act->flags18 & 0x20) && !(act->flags18 & 0x800))
        func_00155980((Unit *)u, dt);
    else
        a->gait = 0.0f;
    if (u->state == 0x3C && a->rider != 0 && ((UnitFrame *)PS2_PTR(a->rider))->b19C.f1
        && (act->flags18 & 0x20000000) && (((UnitFrame *)PS2_PTR(a->rider))->controls & 0x20000)) {
        func_00155310((Unit *)u, dt, 20.0f);
    } else if (act->flags & 2) {
        func_00155310((Unit *)u, dt, jump_speed(u));
    } else {
        walk(u, act, hit, dt);
    }
    if (a->bits.f1)
        func_00155360((Unit *)u, dt, act->gravity);
    if (u->b19D.f1 || ((act->flags18 & 0x800) && !(act->flags18 & 0x40)))
        func_00155A80((Unit *)u, dt);
    if (SW2E_PGET(ActRec *, a->act)->id == 0x62)
        func_00155B20(dt, (Unit *)u);
    if ((SW2E_PGET(ActRec *, a->act)->id == 0x55 || SW2E_PGET(ActRec *, a->act)->id == 0x56)
        && u->anim.link != 0)
        func_00150FD0((Unit *)u, PS2_PTR(u->anim.link), SW2E_PGET(ActRec *, a->act)->id);
}
#pragma pop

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

/* a + b, in (-pi, pi]. */
static inline float wrap_sum(float a, float b)
{
    a = a + b;
    return PI < a ? a - TWO_PI : -PI >= a ? TWO_PI + a : a;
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

/* A time step, at most 1.44. */
static inline float cap_speed(float s)
{
    if (!(s <= 1.44f))
        return 1.44f;
    return s;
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

/* The speed of its own: towards the direction held, up to 5 (8 to its back left in action 0x61). */
static inline void own_speed(UnitFrame *u, float step)
{
    UnitAct *a = &u->anim;
    ActRec *act = SW2E_PGET(ActRec *, a->act);
    u32 flags = act->flags18;
    float *v = a->walk;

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

/* 0x0015EE10, 0xD40 bytes. A unit each frame (`dt`, scaled by `dt2`): its time scale (special
 * state, slow motion, being slowed, the players' boosts, stuns; at most 1.44), the controls
 * cleared when it cannot act, the action control, the timers (+0x15E, +0x168, +0x187...), the
 * velocity +0x1E0, the next action, messages and voices at the action's frames, the animation,
 * effects, movement, bodyguards, and the players' camera and path records. */
#pragma push
#pragma inline_depth(8)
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
        step = cap_speed(speed);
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
    own_speed(u, step);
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
#pragma pop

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
