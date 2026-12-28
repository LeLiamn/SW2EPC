/*
 * unit_setup.c - setting up battlefield units (original source file unknown; 0x00164680-0x0016CD24,
 * after camera.c, up to Weapon.c at 0x0016CD30).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses. Units (0x630 bytes) are reached by offset as in unit.c:
 * +0x40 position, +0x50 rotation, +0x60 scale, +0x118 state, +0x14E player, +0x290 four motion
 * slots of 0x70, +0x450 ten records of 0x30.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002F57F0   /* the original callers here see it this way */
int func_002F57F0(int k);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001BEA50   /* the original callers here see it this way */
int func_001BEA50(unsigned char);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00103630   /* the original callers here see it this way */
void func_00103630(int, int, int, int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001BEA70   /* the original callers here see it this way */
int func_001BEA70(int);
#endif
#define SW2E_FILE_UNIT_SETUP_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#ifndef SW2E_PC
#pragma always_inline on            /* the vector helpers are inlined whatever their size */
#endif
#include "sw2e_asm.h"
#ifndef SW2E_PC
#define func_001C8130 func_001C8130_a  /* the original callers here pass its point as a pointer */
#define func_0014D9A0 func_0014D9A0_a  /* and the float of this one last */
#define func_0014F0E0 func_0014F0E0_a  /* and the opacities as bytes */
#define func_001700A0 func_001700A0_a
#include "sw2e_protos.h"
#undef func_001C8130
#undef func_0014D9A0
#undef func_0014F0E0
#undef func_001700A0
void func_0014F0E0(void *, unsigned char);
void func_001700A0(unsigned char *, unsigned char);
void func_001C8130(int, float *, int, unsigned int, int);
#define UNIT_FX(k, at, dir, f, player) func_001C8130(k, at, dir, f, player)
void func_0014D9A0(void *, void *, float);
#define POSE_MOTION(actor, motion, t) func_0014D9A0(actor, motion, t)
#else
#include "sw2e_protos.h"
#define UNIT_FX(k, at, dir, f, player) func_001C8130(k, PS2_ADDR(at), dir, f, player)
#define POSE_MOTION(actor, motion, t) func_0014D9A0(t, actor, motion)
#endif
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

typedef u8 Unit;

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

#define ZERO4 ((float *)PS2_PTR(0x700000C0))        /* (scratchpad) the zero vector */

float fabsf(float x);
float sqrtf(float x);

#ifndef SW2E_PC
/* The absolute value (inline assembly in the original). */
static inline float f_abs(float a)
{
    float r;

    asm volatile {
        abs.s r, a
    }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif

extern u32 g_00424B30[10];               /* the ten records' kinds */

void func_00166160(Unit *u);
void func_00165560(Unit *u);
u8 *func_001BE4F0(void);
u8 *func_001BE540(void);
u8 *func_001BE770(void);
void func_001649C0(Unit *u);

/* The matrix of rotation `rot` and position `pos` (VU0 micro subroutine 0x50) into m. */
#ifdef SW2E_PC
#define UNIT_MATRIX(m, rot, pos) sw2e_vu0_matrix((float *)(m), (const float *)(rot), (const float *)(pos))
#else
#define UNIT_MATRIX(m, rot, pos)                                        \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "lqc2 $vf2, 0(%2)\n"                               \
                     "vcallms 0x50\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot), "r"(pos) : "$9", "memory")
#endif

/* A unit (0x630 bytes; the fields used by the functions rewritten on it). */
typedef struct {
    float m[4][4];
    float pos[4], turn[4];   /* +0x40 turn[1]: its yaw */
    float colour[4];         /* +0x60 its scale / colour */
    float dir[4];            /* +0x70 the way it faces */
    float root[4];           /* +0x80 the motion's root offset */
    float foot[4];           /* +0x90 */
    float posA0[4], posB0[4], posC0[4];      /* +0xA0 kept positions */
    ps2ptr probe;            /* +0xD0 the ground probe: the point */
    u8 padD4[0xC];
    float ground;            /* +0xE0 the ground's height */
    u8 padE4[4];
    Bits8 bE8;
    u8 padE9[7];
    float carried[4];        /* +0xF0 */
    u8 pad100[0x10];
    ps2ptr desc;             /* +0x110 its description */
    ps2ptr state_desc;
    int state;               /* +0x118 */
    ps2ptr actor;
    unsigned long long d120; /* +0x120 */
    int w128;
    u16 h12C, h12E;
    ps2ptr model, weapon;    /* +0x130 */
    int frames;              /* +0x138 */
    u32 controls;            /* +0x13C */
    ps2ptr target, other;    /* +0x140 */
    u16 h148, h14A;
    u8 b14C, alpha;
    u8 player;               /* +0x14E */
    u8 b14F, b150[4], b154;
    u8 mount_kind;           /* +0x155 1 horse, 2 states 0x3D-0x3F */
    u8 b156, b157;
    u8 slot_kind;            /* +0x158 */
    u8 b159, guard_state, b15B;
    u16 h15C, h15E;
    float f160, f164, boost;
    int w16C;
    u16 h170, h172, h174, h176;
    short officer;           /* +0x178 */
    u8 b17A[3], b17D, b17E, b17F, b180, b181, b182, b183, b184, b185, b186, b187;
    u16 h188;
    u8 b18A, b18B, b18C[4];
    u16 h190, h192, h194;
    u8 b196, b197;
    Bits8 b198, b199, b19A, b19B;
    union {
        u32 all;
        struct { Bits8 b19C, b19D, b19E, b19F; } b;
    } flags;                 /* +0x19C */
    u32 reins[5];            /* +0x1A0 */
    u32 w1B4;
    short guard_life;        /* +0x1B8 the extra life of kind ':' */
    u8 level;                /* +0x1BA */
    u8 b1BB, b1BC, b1BD[0xF];
    short w1CC, w1CE;
    float held[4];           /* +0x1D0 the direction held */
} UnitState;

/* An officer's record (0xC0 bytes, the fields used here). */
typedef struct {
    u8 pad00[0x10];
    ps2ptr info;             /* +0x10 (+0x7C: the level) */
    u8 pad14[0x6C];
    short w80, life;         /* +0x80 */
    u8 pad84[0x34];
    u32 flags, wBC;
} OfficerRec;

/* 0x00164680, 0x34 bytes, matching. Clears a unit and gives it its defaults. */
void func_00164680(Unit *u)
{
    func_001185E0(u, 0x630, 0);
    func_00150B20(u);
}

#define VEC_SET(v, a, b, c, d) \
    (F32(v, 0) = (a), F32(v, 4) = (b), F32(v, 8) = (c), F32(v, 0xC) = (d))

/* m4_mul with the arguments evaluated in order. */
#ifndef SW2E_PC
static inline void m4_mul_f(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi b, b, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_f(out, a, b) m4_mul(out, a, b)
#endif

/* The unit's matrix, scaled by +0x60 with flag 0x80 of +0x19C (or for +0x1BA > 3 on foot). */
static inline void unit_matrix(Unit *u)
{
    if (!BIT(u, 0x19C, 7) && (U8(u, 0x1BA) <= 3u || S32(u, 0x118) >= 0x3C)) {
        m4_rot_pos(u, u + 0x50, u + 0x40);
    } else {
        float s[4][4];

        m4_rot_pos(u, u + 0x50, u + 0x40);
        m4_unit(s);
        s[0][0] = F32(u, 0x60);
        s[1][1] = F32(u, 0x64);
        s[2][2] = F32(u, 0x68);
        m4_mul_f(u, u, s);
    }
}

/* 0x001646C0, 0x2C4 bytes, matching. Resets a unit for `player`: at the origin, no rotation, scale 1; its
 * matrix (+0, scaled when flag 0x80 of +0x19C is set or +0x1BA > 3 on foot); state 0x40; its
 * counters and links cleared; the four motion slots and the ten records reset. */
void func_001646C0(Unit *u, u8 player)
{
    int i;
    u8 *r;

    VEC_SET(u + 0x40, 0.0f, 0.0f, 0.0f, 1.0f);
    VEC_SET(u + 0x80, 0.0f, 0.0f, 0.0f, 0.0f);
    VEC_SET(u + 0x90, 0.0f, 0.0f, 0.0f, 1.0f);
    VEC_SET(u + 0xA0, 0.0f, 0.0f, 0.0f, 1.0f);
    VEC_SET(u + 0xB0, 0.0f, 0.0f, 0.0f, 1.0f);
    VEC_SET(u + 0x60, 1.0f, 1.0f, 1.0f, 0.0f);
    unit_matrix(u);
    S32(u, 0x118) = 0x40;
    U16(u, 0x12C) = 0;
    U16(u, 0x12E) = 0;
    S32(u, 0x128) = -1;
    U16(u, 0x15E) = 0;
    U8(u, 0x187) = 0;
    U8(u, 0x18A) = 0;
    U8(u, 0x18B) = 0;
    U8(u, 0x157) = 0;
    U16(u, 0x194) = 0;
    U8(u, 0x14D) = 0x80;
    U8(u, 0x185) = 0x17;
    *(unsigned long long *)(u + 0x120) = 0;
    U8(u, 0x14C) = 0x40;
    U16(u, 0x188) = 0;
    U16(u, 0x190) = 0;
    U16(u, 0x192) = 0;
    U8(u, 0x1BC) = 0;
    U8(u, 0x1BA) = 7;
    U32(u, 0x19C) = 0;
    U8(u, 0x14E) = player;
    U8(u, 0x14F) = 0;
    BIT(u, 0x198, 0) = 1;
    S16(u, 0x178) = -1;
    for (i = 0; i < 4; i++)
        func_0016E2E0(u + 0x290 + i * 0x70);
    r = u + 0x450;
    for (i = 0; i < 10; i++) {
        func_001185E0(r, 0x30, 0);
        *(float *)(r + 0x20) = ((float *)g_00424B30)[i];
        BIT(r, 0x24, 0) = 0;
        r += 0x30;
    }
    func_001649C0(u);
}

/* 0x00164990, 0x2C bytes, matching. Drops a unit's links, then clears it. */
void func_00164990(Unit *u)
{
    func_00166160(u);
    func_00164680(u);
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001649C0, 0xC0 bytes, matching. Turns off the four motion slots (flag 2) and the ten records
 * (flag 1). */
void func_001649C0(Unit *u)
{
    int i;
    u8 *r;

    BIT(u, 0x2DC, 1) = 0;
    BIT(u, 0x34C, 1) = 0;
    BIT(u, 0x3BC, 1) = 0;
    BIT(u, 0x42C, 1) = 0;
    r = u + 0x450;
    for (i = 0; i < 10; i++) {
        BIT(r, 0x24, 0) = 0;
        r += 0x30;
    }
}
#pragma pop

/* 0x00164A80, 0x54 bytes, matching. The model actor for state `s`: mounted (0x3C), 0x3D-0x3F,
 * or on foot. */
u8 *func_00164A80(int s)
{
    if (s == 0x3C)
        return func_001BE540();
    else if ((u32)(s - 0x3D) < 3)
        return func_001BE770();
    else
        return func_001BE4F0();
}

/* 0x00164AE0, 0x60 bytes, matching. The same for 0x3C and 0x3D-0x3E; the mounted set otherwise (as in
 * the original). */
u8 *func_00164AE0(int s)
{
    if (s == 0x3C)
        return func_001BE540();
    else if (s == 0x3D || (u32)(s - 0x3D) < 2)
        return func_001BE770();
    else
        return func_001BE540();
}

extern u8 g_006CDF60[][0x150];           /* per unit state: models (+0xA0, +0xD0, variant flag +0xD8) */
#ifdef SW2E_PC
extern u32 g_00669DB8;                   /* the game mode */
#else
extern u32 g_00669DB8[];                   /* the game mode */
#define g_00669DB8 (g_00669DB8[0])
#endif

typedef u8 Actor;
typedef u8 Model;

/* An actor (the fields used here). */
typedef struct {
    u8 unknown_00[0x1F4];
    SW2E_PFIELD(u8 *) variant;       /* +0x1F4 */
    u8 unknown_1F8[0x10];
    u32 owner;                       /* +0x208 */
    Bits8 flags;                     /* +0x20C */
    u8 unknown_20D[3];
    float now, length;               /* +0x210 the transition */
} UnitActor;

typedef struct {
    u8 unknown_00[0x1FC];
    ps2ptr actor;                    /* +0x1FC the actor it follows */
    u8 unknown_200;
    u8 node;                         /* +0x201 */
} TrailObject;

typedef struct {
    u8 unknown_00[0x44];
    SW2E_PFIELD(TrailObject *) object; /* +0x44 */
    u8 unknown_48[4];
    Bits8 flags;                     /* +0x4C */
    u8 unknown_4D[0x23];
} UnitTrail;

/* What the actor set-up touches of a unit. */
typedef struct {
    u8 unknown_000[0x118];
    int state;                       /* +0x118 */
    SW2E_PFIELD(UnitActor *) actor;  /* +0x11C */
    u8 unknown_120[0x0C];
    u16 fade, fade_end;              /* +0x12C */
    SW2E_PFIELD(u8 *) model;         /* +0x130 */
    SW2E_PFIELD(u8 *) weapon;        /* +0x134 */
    u32 frames;                      /* +0x138 */
    u8 unknown_13C[8];
    SW2E_PFIELD(u8 *) other;         /* +0x144 */
    u8 unknown_148[5];
    u8 alpha;                        /* +0x14D */
    u8 unknown_14E[8];
    u8 weapon_kind;                  /* +0x156 0x11 = none */
    u8 unknown_157;
    u8 kind;                         /* +0x158 */
    u8 unknown_159[0x13];
    u32 unknown_16C;                 /* +0x16C */
    u8 unknown_170[6];
    u16 timer_176;                   /* +0x176 */
    short officer;                   /* +0x178 */
    u8 unknown_17A[3];
    u8 unknown_17D;                  /* +0x17D */
    u8 unknown_17E[2];
    u8 horse;                        /* +0x180 */
    u8 unknown_181;                  /* +0x181 */
    u8 unknown_182[0x16];
    Bits8 flags_198;                 /* +0x198 */
    u8 unknown_199[3];
    Bits8 flags;                     /* +0x19C */
    Bits8 flags_19D;                 /* +0x19D */
    u8 unknown_19E;
    Bits8 flags_19F;                 /* +0x19F */
    u32 reins[5];                    /* +0x1A0 */
    u32 unknown_1B4;                 /* +0x1B4 */
    u8 unknown_1B8[3];
    u8 unknown_1BB;                  /* +0x1BB */
    u8 unknown_1BC[0x54];
    SW2E_PFIELD(u8 *) motion;        /* +0x210 */
    u8 unknown_214[0x7C];
    UnitTrail trails[4];             /* +0x290 */
} UnitModel;

/* 0x00164B40, 0x258 bytes, matching. Starts the motions of the four slots for set `set` of the unit's
 * kind (+0x158): per slot a motion and a node (-1: none); the set's two modes (+0x13, +0x15)
 * decide the three flags passed for each slot. A slot's object follows the unit's actor. Whether
 * all of them started. In the original, a mode outside its cases keeps the flags of the slot
 * before (undefined for the first). The kind byte is unsigned (0xFF = none). */
int func_00164B40(Unit *u, int set)
{
    int k;
    int c;
    int a;
    int b;
    u8 *r = func_0016CF30(U8(u, 0x158));
    u8 *p = r + set * 8 + 3;
    UnitModel *m = (UnitModel *)u;

#ifdef SW2E_PC
    a = b = c = 0;                  /* the original leaves them unset for a mode outside its cases */
#endif
    for (k = 0; k < 4; k++) {
        if (p[k * 2] == 0xFF)
            continue;
        switch (r[set + 0x13]) {
        case 0:
            a = 1;
            b = 0;
            break;
        case 1:
            a = k != 0;
            b = 0;
            break;
        case 2:
            a = k != 1;
            b = 0;
            break;
        case 3:
            a = !(k == 0 || k == 1);
            b = 0;
            break;
        case 4:
            a = k != 0;
            b = k == 0;
            break;
        case 5:
            a = k != 1;
            b = k == 1;
            break;
        case 6:
            a = !(k == 0 || k == 1);
            b = k == 0 || k == 1;
            break;
        }
        switch (r[set + 0x15]) {
        case 0:
            c = 0;
            break;
        case 1:
            c = k == 0;
            break;
        case 2:
            c = k == 1;
            break;
        case 3:
            c = k == 0 || k == 1;
            break;
        }
        if (func_0016E300((u8 *)&m->trails[k], p[k * 2], p[k * 2 + 1], c, b, a) == 0)
            return 0;
        if (m->trails[k].flags.f2) {
            TrailObject *o = SW2E_PGET(TrailObject *, m->trails[k].object);

            o->actor = PS2_ADDR(SW2E_PGET(UnitActor *, m->actor));
            o->node = p[k * 2 + 1];
        }
    }
    func_00150930(u);
    return 1;
}

/* The state records (0x150 bytes each). */
typedef struct {
    u32 unknown_00;
    ps2ptr first;                    /* +4 its first model, 0: none */
    u8 unknown_08[8];
    u8 model[0xA0];                  /* +0x10 */
    u8 body[0x30];                   /* +0xB0 */
    u8 variant[8];                   /* +0xE0 */
    u32 has_variant;                 /* +0xE8 */
    u8 unknown_EC[0x64];
} StateRecord;
extern StateRecord g_006CDF50[];

/* No model after all: the actor and the weapon trails are given back. */
static inline int drop_model(UnitModel *m)
{
    int k;

    SW2E_PGET(UnitActor *, m->actor)->flags.f0 = 0;
    SW2E_PSET(m->actor, 0);
    SW2E_PSET(m->model, 0);
    for (k = 0; k < 4; k++)
        if (m->trails[k].flags.f0)
            func_0016E910((u8 *)&m->trails[k]);
    return 0;
}

/* Starts the entry pause (`n` frames). */
static inline void enter(UnitModel *m, int n)
{
    m->flags.f3 = 1;
    m->flags.f2 = 0;
    m->fade = 0;
    m->fade_end = n;
    m->alpha = 0;
}

/* Ends an actor's motion transition. */
static inline void end_transition(UnitActor *a)
{
    float *t = &a->now;

    if (!(a->length <= 0.0f)) {
        t[0] = 0.0f;
        t[1] = 0.0f;
    }
}

/* 0x00164DA0, 0x3D8 bytes, matching. Gives a unit its model actor for its state (+0x118), the state's
 * model (and its variant's), its slots' motions, weapon and horse; `keep`: no entry pause.
 * Whether it worked. */
int func_00164DA0(Unit *u, int keep)
{
    UnitModel *m = (UnitModel *)u;
    u8 *w;
    int s = m->state;
    u8 *body = g_006CDF50[s].body;

    if (g_006CDF50[s].has_variant != 0)
        SW2E_PSET(m->actor, (UnitActor *)func_00164AE0(s));
    else
        SW2E_PSET(m->actor, (UnitActor *)func_00164A80(s));
    if (SW2E_PGET(UnitActor *, m->actor) == 0)
        return 0;
    SW2E_PGET(UnitActor *, m->actor)->flags.f0 = 1;
    SW2E_PGET(UnitActor *, m->actor)->owner = 0;
    SW2E_PGET(UnitActor *, m->actor)->flags.f2 = 1;
    if (g_006CDF50[s].has_variant != 0) {
        if (SW2E_PGET(u8 *, SW2E_PGET(UnitActor *, m->actor)->variant) == 0) {
            SW2E_PGET(UnitActor *, m->actor)->flags.f0 = 0;
            SW2E_PSET(m->actor, 0);
            return 0;
        }
        func_00149620(SW2E_PGET(UnitActor *, m->actor), body, g_006CDF50[s].variant);
    } else {
        func_00149620(SW2E_PGET(UnitActor *, m->actor), body, 0);
    }
    SW2E_PSET(m->model, g_006CDF50[s].model);
    if (m->kind < 0x8D) {
        if (func_00164B40(u, 0) == 0)
            return drop_model(m);
        m->flags_19D.f0 = 0;
    }
    if (m->weapon_kind < 0x11) {
        w = (u8 *)PS2_PTR(func_002A7E70());
        SW2E_PSET(m->weapon, w);
        if (w != 0) {
            BIT(w, 0x168, 0) = 1;
            U8(SW2E_PGET(u8 *, m->weapon), 0x165) = 9;
            func_0014FCA0(SW2E_PGET(u8 *, m->weapon), (void *)PS2_PTR(func_002A7E30(m->weapon_kind)));
        } else {
            m->weapon_kind = 0x11;
        }
    }
    if (m->state == 0x3C)
        func_002AD760(m->horse, (unsigned char **)m->reins);
    m->unknown_16C = 0;
    m->unknown_1B4 = 0;
    end_transition(SW2E_PGET(UnitActor *, m->actor));
    m->unknown_181 = 0;
    if (g_00669DB8 != 4 && g_00669DB8 != 2)
        func_00240B30(u);
    if (m->flags.f2 == 0 && keep == 0 && (U32(SW2E_PGET(u8 *, m->motion), 0x18) & 0x40020) == 0) {
        if (m->unknown_1BB < 5 && m->frames > 5)
            enter(m, 5);
        else
            enter(m, 0x10);
    }
    func_00149720(SW2E_PGET(UnitActor *, m->actor));
    m->unknown_1BB = 0;
    m->flags_198.f4 = 1;
    return 1;
}

/* 0x00165180, 0x3DC bytes, matching. The same with the model of state +0x118 + `add` (the
 * variant's second model still from the unit's own state), without func_00240B30. */
int func_00165180(Unit *u, int keep, int add)
{
    UnitModel *m = (UnitModel *)u;
    u8 *w;
    int s = m->state;
    u8 *body = g_006CDF50[s + add].body;

    if (g_006CDF50[s].has_variant != 0)
        SW2E_PSET(m->actor, (UnitActor *)func_00164AE0(s + add));
    else
        SW2E_PSET(m->actor, (UnitActor *)func_00164A80(s + add));
    if (SW2E_PGET(UnitActor *, m->actor) == 0)
        return 0;
    SW2E_PGET(UnitActor *, m->actor)->flags.f0 = 1;
    SW2E_PGET(UnitActor *, m->actor)->owner = 0;
    SW2E_PGET(UnitActor *, m->actor)->flags.f2 = 1;
    if (g_006CDF50[s].has_variant != 0) {
        if (SW2E_PGET(u8 *, SW2E_PGET(UnitActor *, m->actor)->variant) == 0) {
            SW2E_PGET(UnitActor *, m->actor)->flags.f0 = 0;
            SW2E_PSET(m->actor, 0);
            return 0;
        }
        func_00149620(SW2E_PGET(UnitActor *, m->actor), body, g_006CDF50[s].variant);
    } else {
        func_00149620(SW2E_PGET(UnitActor *, m->actor), body, 0);
    }
    SW2E_PSET(m->model, g_006CDF50[s + add].model);
    if (m->kind < 0x8D) {
        if (func_00164B40(u, 0) == 0)
            return drop_model(m);
        m->flags_19D.f0 = 0;
    }
    if (m->weapon_kind < 0x11) {
        w = (u8 *)PS2_PTR(func_002A7E70());
        SW2E_PSET(m->weapon, w);
        if (w != 0) {
            BIT(w, 0x168, 0) = 1;
            U8(SW2E_PGET(u8 *, m->weapon), 0x165) = 9;
            func_0014FCA0(SW2E_PGET(u8 *, m->weapon), (void *)PS2_PTR(func_002A7E30(m->weapon_kind)));
        } else {
            m->weapon_kind = 0x11;
        }
    }
    if (m->state == 0x3C)
        func_002AD760(m->horse, (unsigned char **)m->reins);
    m->unknown_16C = 0;
    m->unknown_1B4 = 0;
    end_transition(SW2E_PGET(UnitActor *, m->actor));
    m->unknown_181 = 0;
    if (m->flags.f2 == 0 && keep == 0 && (U32(SW2E_PGET(u8 *, m->motion), 0x18) & 0x40020) == 0) {
        if (m->unknown_1BB < 5 && m->frames > 5)
            enter(m, 5);
        else
            enter(m, 0x10);
    }
    func_00149720(SW2E_PGET(UnitActor *, m->actor));
    m->unknown_1BB = 0;
    m->flags_198.f4 = 1;
    return 1;
}

extern u8 g_00693970[];                 /* the game state: the officers at +0x100C0 */
extern u8 g_006A3A30[][0xC0];            /* the officers (+0x10 record, +0x82 life, +0xB8 flags) */
#ifdef SW2E_PC
extern ps2ptr g_0045D300_a;                   /* (small data) the state descriptions (0xA0 each) */
#define g_0045D300 ((u8 *)PS2_PTR(g_0045D300_a))
#define g_0045D300_SET(v) (g_0045D300_a = PS2_ADDR(v))
#else
extern u8 *g_0045D300;
#define g_0045D300_a (*(ps2ptr *)&g_0045D300)
#define g_0045D300_SET(v) (g_0045D300 = (v))
#endif
extern float g_004064D0[4][4];           /* the unit colours by player (the first: the default) */
extern float g_00406510[4][4], g_00406550[4][4], g_00406590[4][4];  /* states 0x2E, 0x31, 0x32 */

void func_0016BD30(Unit *u);

/* 0x00165560, 0x17C bytes, matching. Takes a unit's model away: the actor, the partner (+0x270), the
 * grab (+0x280), the slots, the weapon model, the records and the horse. */
void func_00165560(Unit *u)
{
    u8 *a = PTR(u, 0x11C), *v, *t;
    int k;

    PTR_SET(a, 0x1FC, 0);
    U8(a, 0x201) = 0;
    BIT(PTR(u, 0x11C), 0x20C, 0) = 0;
    PTR_SET(PTR(u, 0x11C), 0x1E8, 0);
    PTR_SET(u, 0x11C, 0);
    t = u + 0x1E0;                        /* +0x90 = the partner (+0x270), +0xA0 = the grab */
    v = PTR(u, 0x270);
    if (v != 0) {
        PTR_SET(t, 0x90, 0);
        PTR_SET(v, 0x270, 0);
    }
    v = PTR(t, 0xA0);
    if (v != 0) {
        func_0016BD30(u);
        func_00150A10(v);
        func_00150A10(u);
    }
    BIT(u, 0x19D, 0) = 0;
    for (k = 0; k < 4; k++) {
        if (BIT(u + k * 0x70, 0x2DC, 0))
            func_0016E910(u + k * 0x70 + 0x290);
    }
    PTR_SET(u, 0x130, 0);
    if (PTR(u, 0x134) != 0) {
        func_0014FCA0(PTR(u, 0x134), 0);
        BIT(PTR(u + 0x130, 4), 0x168, 0) = 0;
        PTR_SET(u + 0x130, 4, 0);
    }
    func_001649C0(u);
    func_002AD8B0((unsigned char **)(u + 0x1A0));
    U32(u, 0x16C) = 0;
    BIT(u, 0x19E, 5) = 0;
    U32(u, 0x1B4) = 0;
    if (g_00669DB8 != 4 && g_00669DB8 != 2)
        func_002406D0(U8(u, 0x14E));
}

/* A unit description's record (from 0x40 bytes before it). */
typedef struct {
    u8 pad00[0x40];
    u8 desc[0x10];           /* +0x40 the description (+0x1C weapon kind) */
    Bits8 on;                /* +0x50 bit 0: usable */
    u8 pad51[0x7F];
} DescRecord;
extern DescRecord g_005B5060[];

/* Whether there is a model for state `s`. */
static inline int no_model(int s)
{
    return !(g_006CDF50[s].first != 0);
}

/* The common part of setting a unit up: its fields cleared, its mount kind (+0x155: 1 horse, 2
 * states 0x3D-0x3F), the officer's level (+0x1BA, at most 3; 7 = none), the extra life of kind
 * ':' (+0x1B8, `life8`: an eighth of the officer's, else scaled by func_003E6EC0), the colour
 * (+0x60: by player for a set state with `coloured`). */
/* Gives a unit colour `c`. */
static inline void unit_colour(UnitState *u, float *c)
{
    v4_copy(u->colour, c);
}

static inline void unit_init(UnitState *u, int state, int slot_kind, int weapon, int b154, int b14f,
                             int coloured, int life8)
{
    OfficerRec *o;

    func_00150B20((Unit *)u);
    u->b156 = weapon;
    u->b154 = b154;
    u->b14F = b14f;
    u->b198.f1 = 1;
    u->flags.b.b19C.f4 = 1;
    if (state == 0x3C)
        u->mount_kind = 1;
    else if ((u32)(state - 0x3D) < 3)
        u->mount_kind = 2;
    else
        u->mount_kind = 0;
    u->slot_kind = slot_kind;
    u->frames = 0;
    u->b17D = 0;
    u->h15C = 0;
    u->h172 = 0;
    u->h174 = 0;
    u->h170 = 0;
    u->h176 = 0;
    u->b17F = 0;
    u->b17E = 0;
    u->w16C = 0;
    u->h12C = 0;
    u->h12E = 0;
    u->w128 = -1;
    u->h15E = 0;
    u->b187 = 0;
    u->b18A = 0;
    u->b18B = 0;
    u->b157 = 0;
    u->h194 = 0;
    u->b185 = 0x17;
    u->alpha = 0x80;
    u->d120 = 0;
    u->b14C = 0x40;
    u->h188 = 0;
    u->h190 = 0;
    u->h192 = 0;
    u->b1BC = 0;
    u->b1BB = 0;
    u->w1B4 = 0;
    u->b198.f5 = 0;
    u->w1CC = -1;
    u->w1CE = -1;
    o = (OfficerRec *)(g_00693970 + u->officer * 0xC0 + 0x100C0);
    if (o != 0 && (o->flags & 0x200)) {
        if (o->info != 0) {
            u->level = U8(PS2_PTR(o->info), 0x7C);
            u->level = u->level < 3 ? u->level : 3;
        } else {
            u->level = 7;
        }
    } else {
        u->level = 7;
    }
    if (U8(PS2_PTR(u->desc), 0x1C) == ':') {
        int life = o->life;

        if (life8)
            u->guard_life = o->life / 8;
        else
            u->guard_life = (short)(int)((float)life * func_003E6EC0((u8 *)o));
    } else {
        u->guard_life = 0;
    }
    u->flags.all = 0;
    if (u->level <= 3u || u->state >= 0x3C || coloured == 0)
        v4_copy(u->colour, g_004064D0[0]);
    else if (state == 0x2E)
        unit_colour(u, g_00406510[u->player % 4]);
    else if (state == 0x31)
        unit_colour(u, g_00406550[u->player % 4]);
    else if (state == 0x32)
        unit_colour(u, g_00406590[u->player % 4]);
    else
        unit_colour(u, g_004064D0[u->player % 4]);
    if (u->state != 0x3C)
        u->b180 = 0x10;
    if ((u32)(u->state - 0x3D) < 3)
        func_001F5370((Unit *)u);
}

/* 0x001656E0, 0x578 bytes, matching. Sets a unit up in `state` with description `kind`: a state without
 * a model falls back to the first one that has one (0x22-0x37, then 0-0x20; not for
 * 0x3D-0x3F); an unusable description becomes 0x26 or 0x24 (slot kind 0x6F). Returns 1. */
int func_001656E0(UnitState *u, int state, int kind, int slot_kind, u8 weapon, u8 b154, u8 b14f,
                  int coloured)
{
    u->state = state;
    if (g_006CDF50[state].first == 0) {
        if (state != 0x3D && state != 0x3E && state != 0x3F) {
            int k;

            for (k = 0x22; k < 0x38; k++) {
                if (!no_model(k)) {
                    state = k;
                    break;
                }
            }
            if (g_006CDF50[state].first == 0) {
                for (k = 0; k < 0x21; k++) {
                    if (!no_model(k)) {
                        state = k;
                        break;
                    }
                }
            }
        }
        u->state = state;
    }
    if (!g_005B5060[kind].on.f0) {
        if (g_005B5060[0x26].on.f0)
            kind = 0x26;
        else
            kind = 0x24;
        slot_kind = 0x6F;
    }
    u->state_desc = PS2_ADDR(g_0045D300 + state * 0xA0);
    u->desc = PS2_ADDR(g_005B5060[kind].desc);
    unit_init(u, state, slot_kind, weapon, b154, b14f, coloured, 0);
    return 1;
}

/* 0x00165C60, 0x41C bytes, matching. The same without the fallbacks; the extra life is an eighth of the
 * officer's. */
int func_00165C60(UnitState *u, int state, int kind, u32 slot_kind, u32 weapon, u32 b154, u32 b14f,
                  int coloured)
{
    u->state = state;
    u->state_desc = PS2_ADDR(g_0045D300 + state * 0xA0);
    u->desc = PS2_ADDR(g_005B5060[kind].desc);
    unit_init(u, state, slot_kind, weapon, b154, b14f, coloured, 1);
    return 1;
}

/* 0x00166080, 0x38 bytes, matching. Sets a unit up as a horse (state 0x3C, description 0x36) of kind
 * `horse`. */
void func_00166080(Unit *u, u8 b154, u8 horse)
{
    U8(u, 0x180) = horse;
    func_001656E0((UnitState *)u, 0x3C, 0x36, 0x8D, 0x11, b154, 0, 0);
}

/* 0x001660C0, 0x98 bytes, matching. Places a unit at `pos`, on the ground (the probe at +0xD0) unless
 * flag 0x40 of +0x19E is set; its offsets cleared and its kept positions set. */
void func_001660C0(Unit *unit, float *pos)
{
    UnitState *u = (UnitState *)unit;

    v4_copy(u->pos, pos);
    u->probe = PS2_ADDR(u->pos);
    func_001F2BF0((u8 *)&u->probe);
    if (!u->flags.b.b19E.f6)
        u->pos[1] = u->ground;
    VEC_SET(u->root, 0.0f, 0.0f, 0.0f, 0.0f);
    v4_add(u->foot, u->pos, u->root);
    v4_copy(u->posB0, u->foot);
    v4_copy(u->posA0, u->pos);
}

extern u8 g_005ADD80[0x40][0xC0];        /* 64 effect records (+0x88 owner, +0x8C flag 1: on) */
#define g_700000C0 ((float *)PS2_PTR(0x700000C0))  /* (scratchpad) a zero vector */

int func_0016C070(Unit *u);
void func_0016C620(Unit *u);
int func_0016C470(float amount, Unit *u);

/* Turns off the four motion slots (flag 2) and the ten records (flag 1). */
static inline void slots_off(Unit *u)
{
    u8 *r;
    int i;

    BIT(u, 0x2DC, 1) = 0;
    BIT(u, 0x34C, 1) = 0;
    BIT(u, 0x3BC, 1) = 0;
    BIT(u, 0x42C, 1) = 0;
    r = u + 0x450;
    for (i = 2; i < 12; i++) {
        BIT(r, 0x24, 0) = 0;
        r += 0x30;
    }
}

/* A unit that is gone: no state, no description, its fields cleared. */
static inline void unit_empty(UnitState *u)
{
    u->state_desc = 0;
    u->desc = 0;
    u->state = 0x40;
    u->b156 = 0x11;
    u->b154 = 3;
    u->b14F = 0xFF;
    u->b198.f1 = 0;
    u->flags.b.b19E.f5 = 0;
    u->mount_kind = 4;
    u->slot_kind = 0x8D;
    u->frames = 0;
    u->b17D = 0;
    u->h15C = 0;
    u->h172 = 0;
    u->h174 = 0;
    u->h170 = 0;
    u->h176 = 0;
    u->b17F = 0;
    u->b17E = 0;
    u->w16C = 0;
    u->b180 = 0x10;
    u->h15E = 0;
    u->b187 = 0;
    u->b18A = 0;
    u->b18B = 0;
    u->b157 = 0;
    u->h194 = 0;
    u->d120 = 0;
    u->h188 = 0;
    u->h190 = 0;
    u->h192 = 0;
    u->b1BC = 0;
    u->level = 7;
    u->w1B4 = 0;
    u->guard_life = 0;
    u->b198.f5 = 0;
    u->w1CC = -1;
    u->w1CE = -1;
    u->flags.all = 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00166160, 0x3B0 bytes, matching. Takes a unit off the field: its mount links (states 0x3D-0x3F), its
 * hold and grabs, the effects it owns; with flag 2 of +0x198 its model too, and it becomes an
 * empty unit (state 0x40, no description). */
void func_00166160(Unit *unit)
{
    UnitState *u = (UnitState *)unit;
    Unit *a, *b;
    int k;

    if ((u32)(u->state - 0x3D) < 3) {
        if (func_0016C070(unit) != 0 && u->actor != 0)
            func_001F54B0(unit);
        else
            func_001F5420(unit);
    }
    if (u->flags.b.b19C.f1)
        func_00151A90(unit, 1);
    if (BIT(u, 0x27C, 2))
        func_0015FB70(unit);
    a = PTR(u, 0x280);
    b = PTR(u, 0x284);
    if (a != 0) {
        func_0016BD30(unit);
        func_00150A10(a);
        func_00150A10(unit);
    }
    if (b != 0) {
        func_0016BD30(b);
        func_00150A10(b);
        func_00150A10(unit);
    }
    u->controls = 0;
    v4_copy(u->held, ZERO4);
    func_00150BB0(unit);
    for (k = 0; k < 0x40; k++) {
        if (BIT(g_005ADD80[k], 0x8C, 0) && unit == PTR(g_005ADD80[k], 0x88))
            func_001AE090(g_005ADD80[k]);
    }
    if (u->b198.f1) {
        if (u->actor != 0)
            func_00165560(unit);
        if (g_00669DB8 != 4 && g_00669DB8 != 2)
            func_00253800(unit);
        if (u->flags.b.b19C.f1) {
            func_00151A90(unit, 1);
            u->flags.b.b19C.f1 = 0;
        }
        unit_empty(u);
        if (u->w128 != -1) {
            func_002A5B10(u->w128);
            u->w128 = -1;
        }
        slots_off(unit);
    }
}
#pragma pop

/* An officer's life (+0x80 of its battle record). */
typedef struct {
    short full, life;
} OfficerLife;

/* Ends the entry pause or the way out. */
static inline void fade_over(UnitModel *m)
{
    m->flags.f3 = 0;
    m->flags.f2 = 0;
    m->fade = 0;
    m->fade_end = 0;
}

/* Whether an officer is under a quarter of its life (50 at most). */
static inline u8 weak(OfficerLife *o)
{
    int lim = o->full / 4;

    lim = lim < 0x32 ? lim : 0x32;
    return o->life < lim;
}

/* 0x00166510, 0x4E8 bytes, matching. A unit's bookkeeping each frame (`dt`, at least one frame counted):
 * an officer under a quarter of its life (at most 50) heals 1 every 8 frames; timers; leaving
 * (flag 4: the timer runs out, then the model is taken away, or func_001CEBC0 for a beaten
 * unit); appearing (flag 8: the timer runs up); the fade (+0x14D, 0-0x80) from them; the frame
 * count +0x138. */
void func_00166510(float dt, Unit *u)
{
    UnitModel *m = (UnitModel *)u;
    short n = (int)(dt > 1.0f ? dt : 1.0f);
    float f;

    func_0016C620(u);
    if (m->flags.f1 == 0) {
        if (weak((OfficerLife *)(g_00693970 + m->officer * 0xC0 + 0x10140)) && (m->frames & 7) == 0)
            func_0016C470(1.0f, u);
    }
    if (U32(SW2E_PGET(u8 *, m->motion), 0x18) & 0x2014)
        m->unknown_17D = 0;
    if (SW2E_PGET(u8 *, m->other) != 0 && SW2E_PGET(u8 *, m->other)[0x17D] == 0)
        SW2E_PSET(m->other, 0);
    func_0029F930(dt, u);
    if (m->timer_176 > n)
        m->timer_176 -= n;
    else
        m->timer_176 = 0;
    if (m->flags.f2) {
        if (m->fade > 0) {
            short v = m->fade;

            v -= n;
            m->fade = v > 0 ? v : 0;
        } else if (func_0016C070(u) != 0) {
            fade_over(m);
            func_001CEBC0(u);
        } else if (SW2E_PGET(UnitActor *, m->actor) != 0) {
            fade_over(m);
            func_00165560(u);
        }
    }
    if (m->fade_end != 0) {
        if (m->flags.f2 && func_0016C070(u) != 0) {
            f = 128.0f * (float)m->fade / ((float)m->fade_end - 16.0f);
            f = 128.0f > f ? f : 128.0f;
        } else {
            f = 128.0f * (float)m->fade / (float)m->fade_end;
        }
        m->alpha = (int)f < 0x80 ? (int)f : 0x80;
    } else if (m->flags.f7 == 0) {
        m->alpha = 0x80;
    }
    if (m->flags.f3 && SW2E_PGET(UnitActor *, m->actor) != 0) {
        if (m->fade_end > m->fade)
            m->fade++;
        if (m->fade_end == m->fade)
            fade_over(m);
    }
    m->frames++;
    m->flags.f0 = 1;
    m->flags_19F.f5 = 0;
}

#ifdef SW2E_PC
extern ps2ptr g_005B5040_a;                  /* (small data) the face motion: header +4 tracks, +0xC the tracks */
#define g_005B5040 ((u32 *)PS2_PTR(g_005B5040_a))
#define g_005B5040_SET(v) (g_005B5040_a = PS2_ADDR(v))
#else
extern u32 *g_005B5040[];
#define g_005B5040 (g_005B5040[0])
#define g_005B5040_a (*(ps2ptr *)&g_005B5040)
#define g_005B5040_SET(v) (g_005B5040 = (v))
#endif
extern u8 g_005B50C8[][0xD0];            /* (the +0x50 of the next) */
extern u8 g_005B5078[][0xD0];            /* weapon kinds (+0: the kind's motions, +0x50 the mounted ones) */
#ifdef SW2E_PC
extern ps2ptr g_005BA688_a;                   /* (small data) the shared motions */
#define g_005BA688 ((u8 *)PS2_PTR(g_005BA688_a))
#define g_005BA688_SET(v) (g_005BA688_a = PS2_ADDR(v))
#else
extern u8 *g_005BA688[];
#define g_005BA688 (g_005BA688[0])
#define g_005BA688_a (*(ps2ptr *)&g_005BA688)
#define g_005BA688_SET(v) (g_005BA688 = (v))
#endif
extern int g_0045D2C8;                   /* (small data) the side in the duel view */

float *func_0016A170(Unit *u, int node);

/* The motion record of action `act` (its weapon kind's, the mounted set's, or the shared one). */
extern u8 g_005B50C8[][0xD0];            /* g_005B5078 + 0x50 */
typedef struct { ps2ptr m; u8 pad4[0x1C]; } ActionMotion;
typedef struct { u8 pad0[8]; ps2ptr acts; u8 padC[0x10]; u8 weapon; } WeaponDesc;

/* A weapon kind (0xD0 bytes): its motions. */
typedef struct {
    ps2ptr motions;
    u8 pad04[0x4C];
    ps2ptr mounted;          /* +0x50 */
    u8 pad54[0x7C];
} WeaponKind;

/* A motion file (0x51): its tracks follow. */
typedef struct {
    u32 id, tracks, length;
    float keys[1];
} MotionFile;

/* An action being played (its record). */
typedef struct {
    u16 id, motion;
    u8 pad04[0x10];
    ps2ptr hit;              /* +0x14 */
    u32 flags, flags1C;
} ActRec;

/* The motion record of an action (its weapon kind's, the mounted set's, or the shared one). */
static inline ActionMotion *motion_of(UnitState *u, ActRec *act)
{
    WeaponDesc *d = (WeaponDesc *)PS2_PTR(u->desc);
    ActRec *a = &((ActRec *)PS2_PTR(d->acts))[act->id];
    ActionMotion *r;

    if (a->flags1C & 0x40000000)
        r = &((ActionMotion *)g_005BA688)[a->motion];
    else if (a->flags1C & 0x80000000)
        {
            u32 k = a->motion;

            r = &PS2_LOADP(ActionMotion *, g_005B50C8[d->weapon])[k];
        }
    else
        {
            u32 k = a->motion;

            r = &PS2_LOADP(ActionMotion *, g_005B5078[d->weapon])[k];
        }
    return r;
}

/* A track's value at frame `t` (`p` on its first key: end frame, then the four factors). */
static inline float key_at(float t, const float *p, int size)
{
    float prev, s, s2;
    int n;

    if (size == 0)
        return 0.0f;
    if (size == 1)
        return p[0];
    n = 0;
    prev = 0.0f;
    while (p[n] <= t) {
        prev = p[n];
        n += size;
    }
    s = (t - prev) / (p[n] - prev);
    return p[n + 1] * (s * s * s) + p[n + 2] * (s * s) + p[n + 3] * s + p[n + 4];
}

/* A model's node (0x70 bytes). */
typedef struct {
    float pos[4], rot[4];
    float m[4][4];           /* +0x20 */
    u8 pad60[8];
    u8 posed;                /* +0x68 */
    u8 pad69[7];
} PoseNode;

/* A state's description (0xA0 bytes). */
typedef struct {
    u8 pad00[0x80];
    float height;            /* +0x80 */
    u8 pad84[0x1C];
} StateDesc;
#define STATE_DESCS ((StateDesc *)g_0045D300)

/* The actor's root node (the variant's when it has one). */
static inline PoseNode *actor_root(UnitState *u)
{
    u8 *a = (u8 *)PS2_PTR(u->actor);

    if (BIT(a, 0x20C, 1) && PTR(a, 0x1F4) != 0)
        return (PoseNode *)PTR(a, 0x1F4);
    return (PoseNode *)PTR(a, 0x1F0);
}

/* Gives component `comp` of a node its value. */
static inline void node_put(PoseNode *n, int comp, float v)
{
    n->posed = 1;
    switch (comp) {
    case 0:
        n->rot[0] = v;
        break;
    case 1:
        n->rot[1] = v;
        break;
    case 2:
        n->rot[2] = v;
        break;
    case 3:
        n->pos[0] = v;
        break;
    case 4:
        n->pos[1] = v;
        break;
    case 5:
        n->pos[2] = v;
        break;
    }
}

/* Poses nodes 0 to `last` from motion `m` at frame `t`. */
static inline void pose_nodes(UnitState *u, ActionMotion *r, u32 last)
{
    PoseNode *nodes = actor_root(u);
    const MotionFile *m = (const MotionFile *)PS2_PTR(r->m);
    float t = F32(u, 0x21C);
    const float *p = m->keys;
    u32 i;

    for (i = 0; i < m->tracks; i++) {
        u32 w = *(const u32 *)p;
        u32 node = w & 0xFF;
        int size = w >> 13 & 7, count = w >> 18 & 0x3FFF;
        const float *k = p + 1;

        if (!(last < node)) {
            int comp = w >> 8 & 0x1F;
            float v = key_at(t, k, size);

            node_put(&nodes[node], comp, v);
        }
        p = k + size * count;
    }
}

/* Whether state `s` uses the common motions. */
static inline int common_state(int s)
{
    switch (s) {
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x30:
        return 1;
    default:
        return 0;
    }
}

/* The unit's weapon kind, and whether it is from `lo` to `hi`. */
#define UNIT_KIND(u) (((WeaponDesc *)PS2_PTR((u)->desc))->weapon)
#define KIND_IN(u, lo, hi) (!(UNIT_KIND(u) < (lo)) && UNIT_KIND(u) <= (hi))

/* The state the motion of an action was made for (state 0x1A). */
static inline StateDesc *made_for_1a(u32 f)
{
    if (f & 0x80)
        return &STATE_DESCS[3];
    if (f & 0x100)
        return &STATE_DESCS[0x12];
    if (f & 0x200)
        return &STATE_DESCS[9];
    if (f & 0x800)
        return &STATE_DESCS[0x13];
    if (f & 0x4000)
        return &STATE_DESCS[0xC];
    if (f & 0x10000)
        return &STATE_DESCS[2];
    if (f & 0x20000000)
        return &STATE_DESCS[1];
    return &STATE_DESCS[4];
}

/* The same for state 0x1B. */
static inline StateDesc *made_for_1b(u32 f)
{
    if (f & 4)
        return &STATE_DESCS[0];
    if (f & 0x100000)
        return &STATE_DESCS[0x14];
    return &STATE_DESCS[1];
}

/* The root's height scaled from the height the motion was made for to the state's. */
static inline void fit_root(UnitState *u, ActRec *act)
{
    if (u->actor != 0) {
        PoseNode *n = actor_root(u);
        ActRec *a = act;
        float h = ((StateDesc *)PS2_PTR(u->state_desc))->height;

        if (a->flags1C & 0x40000000) {
            n->pos[1] = n->pos[1] * (h / 117.468f);
        } else if (common_state(u->state)) {
            if (KIND_IN(u, 0, 0x19))
                n->pos[1] = n->pos[1] * (h / STATE_DESCS[UNIT_KIND(u)].height);
            else if (KIND_IN(u, 0x3E, 0x48) || KIND_IN(u, 0x49, 0x53) || KIND_IN(u, 0x54, 0x5C))
                n->pos[1] = n->pos[1] * (h / 114.2966f);
            else if (KIND_IN(u, 0x5D, 0x67))
                n->pos[1] = n->pos[1] * (h / 107.5364f);
        } else if (u->state == 0x1A) {
            n->pos[1] = n->pos[1] * (h / made_for_1a(a->flags1C)->height);
        } else if (u->state == 0x1B) {
            n->pos[1] = n->pos[1] * (h / made_for_1b(a->flags1C)->height);
        }
        if (!(a->flags & 0x40020) && n->pos[1] < -1.0f * h)
            n->pos[1] = -1.0f * h;
    }
}

/* Whether the unit's motion is played this frame: not for the duel view's resting side. */
static inline int is_playing(UnitState *u)
{
    int side;

    if (u->state == 0x3C)
        return 1;
    side = g_0045D2C8;
    if (u->player % 2 == (side & 1)) {
        if (u->b181 > 1 && (((ActRec *)PTR(u, 0x210))->flags & 0x20101))
            return 0;
    }
    return 1;
}

typedef struct {
    ps2ptr m;
    u8 pad[0x1C];
} FaceMot;

/* Poses the face (nodes 0x1A-0x2E) from motion `m` at time 0. */
static inline void pose_face(PoseNode *nodes, const MotionFile *m)
{
    const float *p = m->keys;
    u32 i;

    for (i = 0; i < m->tracks; i++) {
        u32 w = *(const u32 *)p;
        u32 node = w & 0xFF;
        int size = w >> 13 & 7, count = w >> 18 & 0x3FFF;
        const float *k = p + 1;

        if (!(node < 0x1A) && node <= 0x2E) {
            int comp = w >> 8 & 0x1F;
            float v = key_at(0.0f, k, size);

            node_put(&nodes[node], comp, v);
        }
        p = k + size * count;
    }
}

/* The actor's model (the variant's when it has one). */
static inline u8 *actor_model(u8 *a)
{
    if (BIT(a, 0x20C, 1))
        return PTR(a, 0x1EC);
    return PTR(a, 0x1E8);
}

#define ACTOR(u) ((u8 *)PS2_PTR((u)->actor))
#define ACTOR_NODES(u) ((PoseNode *)PTR(ACTOR(u), 0x208))

static inline void node_reset(PoseNode *n)
{
    func_00118850((u8 *)n->m, 0x40);
    n->m[3][3] = 1.0f;
}

static inline void vec_put(float *v, float x, float y, float z, float w)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

/* `a` as an angle from -pi to pi. */
static inline float angle_wrap(float a)
{
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}

/* The root offset turned with the unit, and the point above the position. */
static inline void turn_root(UnitState *u)
{
    PoseNode *n = ACTOR_NODES(u);
    float m[4][4];

    m4_rot(m, u->turn);
    m4_mul(m, m, PS2_PTR(0x70000080));
    m4_apply(u->root, m, n->pos);
    u->root[3] = 0.0f;
    v4_add(u->foot, u->pos, u->root);
}

/* 0x00166A00, 0xD30 bytes, matching. Poses a unit's model this frame: the face (nodes 0x1A-0x2E from the
 * face motion at time 0, for models with more than 0x1A nodes); the action's motion and the
 * extra one (+0x250); the expression (+0x1B4, three parts); the root held in place (flag 0x80
 * of +0x19C with +0x15A = 3, flag 0x80 of +0x19F, modes 2 and 4); the root's height scaled to
 * the state's height (+0x114 +0x80) against the height the motion was made for; a turn of the
 * head node (+0x240); the transition and the matrices; the root offset turned with the unit,
 * or, for a rider, taken from its mount's node +0x274. */
void func_00166A00(Unit *unit)
{
    UnitState *u = (UnitState *)unit;
    u8 *st = unit + 0x1E0;
    int still = 0;
    UnitState *v;

    if (u->flags.b.b19C.f7 && u->guard_state == 3)
        still = 1;
    if (U8(PTR(ACTOR(u), 0x1E8), 0x29) > 0x1A
#ifdef SW2E_PC
        /* the face motion not loaded: no face pose */
        && g_005B5040_a != 0 && ((MotionFile *)g_005B5040)->tracks < 0x200
#endif
        )
        {
            FaceMot *x = (FaceMot *)&g_005B5040_a;
            PoseNode *y = (PoseNode *)PTR(ACTOR(u), 0x1F0);

            pose_face(y, (MotionFile *)PS2_PTR(x->m));
        }
    if (is_playing(u)) {
        POSE_MOTION(ACTOR(u), motion_of(u, (ActRec *)PTR(st, 0x30)), F32(st, 0x3C));
    }
    if (PTR(st, 0x70) != 0) {
        ActionMotion *r = motion_of(u, (ActRec *)PTR(st, 0x70));

        func_0014D7E0(F32(st, 0x74), ACTOR(u), r, 8, U16(actor_model(ACTOR(u)), 0x24));
    }
    if (u->w1B4 != 0) {
        u8 *rec = (u8 *)&g_006CDF50[u->state] + 0x110;

        func_0014DFC0(0.0f, ACTOR(u), rec, (void *)PS2_PTR(u->w1B4), 0);
        func_0014DFC0(0.0f, ACTOR(u), rec, (void *)PS2_PTR(u->w1B4), 1);
        func_0014DFC0(0.0f, ACTOR(u), rec, (void *)PS2_PTR(u->w1B4), 2);
        u->w1B4 = 0;
    }
    if (still) {
        vec_put(actor_root(u)->pos, 0.0f, 0.0f, 0.0f, 1.0f);
    } else if (u->flags.b.b19F.f7) {
        PoseNode *n = actor_root(u);

        n->pos[0] = 0.0f;
        n->pos[2] = 0.0f;
    }
    if (g_00669DB8 == 4 || g_00669DB8 == 2) {
        PoseNode *n = actor_root(u);

        n->pos[0] = 0.0f;
        n->pos[1] = n->pos[1];
        n->pos[2] = 0.0f;
        n->pos[3] = 1.0f;
    }
    fit_root(u, (ActRec *)PTR(st, 0x30));
    if (((ActRec *)PTR(u, 0x210))->flags & 0x80000000) {
        PoseNode *n = &ACTOR_NODES(u)[8];

        float d = F32(u, 0x240);

        n->rot[2] = angle_wrap(n->rot[2] + d);
    }
    if (!(F32(ACTOR(u), 0x214) <= 0.0f))
        func_0014E380(ACTOR(u));
    if (is_playing(u))
        func_0014D6C0(ACTOR(u));
    if (still) {
        node_reset(&ACTOR_NODES(u)[3]);
        node_reset(&ACTOR_NODES(u)[2]);
    }
    v = (UnitState *)PTR(u, 0x288);
    if ((((ActRec *)PTR(u, 0x210))->flags & 0x8000000) && v != 0 && v->actor != 0) {
        PoseNode *n = ACTOR_NODES(u);

        v4_copy(u->root, n->pos);
        u->root[3] = 0.0f;
        if (U32(ACTOR(v), 0x204) > 2) {
            float *m = func_0016A170((Unit *)v, U8(st, 0x94));

            u->root[3] = 1.0f;
            m4_apply(u->foot, m, u->root);
            u->root[3] = 0.0f;
        } else {
            turn_root(u);
            u->foot[1] = u->foot[1] - ((StateDesc *)PS2_PTR(v->state_desc))->height;
        }
    } else {
        turn_root(u);
    }
}

/* Turns the offset +0x80 with the unit (rotation +0x50 by the scratchpad matrix at 0x70000080). */
static inline void turn_offset(Unit *u)
{
    float m[4][4];

    m4_rot(m, u + 0x50);
    m4_mul(m, m, PS2_PTR(0x70000080));
    m4_apply(u + 0x80, m, u + 0x80);
    F32(u, 0x8C) = 0.0f;
}

/* The unit's matrix (+0) from its rotation and position, scaled by +0x60 when flag 0x80 of
 * +0x19C is set or +0x1BA > 3 on foot. */

/* The root offset from node 0's translation in motion `m` at frame `t`. */
static inline void root_at(UnitState *u, const MotionFile *m, float t)
{
    u32 i, got;
    const float *p = m->keys;

    if (!((float)(int)m->length > t))
        return;
    got = 0;
    for (i = 0; i < m->tracks; i++) {
        u32 w = *(const u32 *)p;
        int node = w & 0xFF, size = w >> 13 & 7, count = w >> 18 & 0x3FFF, comp;
        const float *k = p + 1;

        if (node == 0) {
            float v;

            comp = w >> 8 & 0x1F;
            v = key_at(t, k, size);
            switch (comp) {
            case 3:
                got++;
                u->root[0] = v;
                break;
            case 4:
                got++;
                u->root[1] = v;
                break;
            case 5:
                got++;
                u->root[2] = v;
                break;
            }
            if (got > 2)
                return;
        }
        p = k + size * count;
    }
}

/* 0x00167730, 0x374 bytes, matching. The root offset (+0x80) of a unit without its model: the root
 * node's translation in the action's motion at the frame (turned with the unit), or, standing
 * still, just the state's height; +0x90 the point above the position (150 lower for riders). */
void func_00167730(Unit *unit)
{
    UnitState *u = (UnitState *)unit;

    if ((U32(PTR(u, 0x210), 0x18) & 0x40020) || PTR(PTR(u, 0x210), 0x14) != 0) {
        u8 *st = unit + 0x1E0;
        ActionMotion *r = motion_of(u, (ActRec *)PTR(u, 0x210));
        float t = F32(st, 0x3C);
        MotionFile *m = (MotionFile *)PS2_PTR(r->m);

        root_at(u, m, t);
        turn_offset(unit);
    } else {
        u->root[0] = 0.0f;
        {
            float h = F32(PS2_PTR(u->state_desc), 0x80);

            u->root[1] = -1.0f * h;
        }
        u->root[2] = 0.0f;
        u->root[3] = 0.0f;
    }
    v4_add(u->foot, u->pos, u->root);
    if (U32(PTR(u, 0x210), 0x18) & 0x8000000)
        u->foot[1] = u->foot[1] - 150.0f;
}

/* 0x00167AB0, 0x6DC bytes, matching. Poses only the first nodes (6 for state 0x3E, else 8) of a unit's
 * model from the action's motion at its frame (a cheap pose for far units), the root's height
 * scaled, those nodes' matrices; no root offset. */
void func_00167AB0(Unit *unit)
{
    UnitState *u = (UnitState *)unit;
    u8 *st = unit + 0x1E0;
    PoseNode *nodes;
    u32 n, i;
    ActionMotion *r;

    if (u->state == 0x3E)
        n = 6;
    else
        n = 8;
    r = motion_of(u, (ActRec *)PTR(u, 0x210));
    pose_nodes(u, r, n);
    fit_root(u, (ActRec *)PTR(st, 0x30));
    nodes = actor_root(u);
    PTR_SET(PS2_PTR(u->actor), 0x208, (u8 *)nodes);
    for (i = 0; i < n; i++, nodes++) {
        if (nodes->posed) {
            nodes->posed = 0;
            m4_rot_pos(nodes->m, nodes->rot, nodes->pos);
        }
    }
    VEC_SET(u->root, 0.0f, 0.0f, 0.0f, 0.0f);
    v4_copy(u->foot, u->pos);
}

/* 0x00168190, 0x268 bytes, matching. A unit carried by another: its position and rotation from its mount
 * (+0x288, for riders) or its carrier (+0x284: the carrier's node +0x275, or the carrier itself
 * without a model); then its matrix. */
void func_00168190(Unit *u)
{
    u8 *act = u + 0x1E0, *c;

    if (U32(PTR(u, 0x210), 0x18) & 0x8000000) {
        c = PTR(act, 0xA8) + 0x40;
        v4_copy(u + 0x40, c);
        c = PTR(act, 0xA8) + 0x50;
        v4_copy(u + 0x50, c);
    } else if ((PTR(u, 0x284) != 0 ? U8(u, 0x275) < 0xFF : 0) != 0) {
        c = PTR(act, 0xA4);
        if (PTR(c, 0x11C) != 0) {
            float *m = func_0016A170(c, U8(act, 0x95));

            m4_apply(u + 0x40, m, PS2_PTR(0x70000030));
            v4_div(u + 0x40, u + 0x40, F32(u, 0x4C));
            c = PTR(act, 0xA4) + 0x50;
            v4_copy(u + 0x50, c);
        } else {
            c = c + 0x40;
            v4_copy(u + 0x40, c);
            c = PTR(act, 0xA4) + 0x50;
            v4_copy(u + 0x50, c);
        }
    }
    unit_matrix(u);
    BIT(u, 0x19C, 0) = 0;
}

void func_00209190(float *a, float *b, u8 player, int c);

/* 0x00168400, 0xB8 bytes, matching. Turns a weapon part's trail (+0x68) on (func_0016F8E0, part flag 4
 * cleared) or off: a trail still drawing (+0xA) is only told to stop (+0x10). */
void func_00168400(int player, u8 *part, int on, float f)
{
    u8 *t = PS2_LOADP(u8 *, (part + 0x68));

    if (on && t == 0) {
        func_0016F8E0(f, (float *)(part), player);
        (((Bits8 *)(part + 0x60))->f2) = 0;
    } else if (!on) {
        if (t != 0) {
            u32 n = *(u8 *)(t + 10);
            if ((int)(0 < (int)n) != 0) {
                *(u32 *)(t + 0x10) = 0;
            } else {
                func_002088C0(t);
                PS2_STOREP(u8 *, (part + 0x68), 0);
            }
        }
    } else if (t != 0 && *(u32 *)(t + 0x10) == 0) {
        func_002088C0(t);
        PS2_STOREP(u8 *, (part + 0x68), 0);
    }
}

typedef struct {
    u8 unknown_00[0x48];
    u8 kind;                 /* +0x48 */
    u8 unknown_49[7];
    SW2E_PFIELD(u8 *) part[2];   /* +0x50 */
    SW2E_PFIELD(u8 *) tip[2];    /* +0x58 */
    u8 unknown_60[8];
    float link;              /* +0x68 */
} Trailer;

/* 0x001684C0, 0x270 bytes, matching. The trails of a weapon `w`'s parts (kind +0x48): one part (+0x5C)
 * for kinds 0x6C-0x6F and 0x3C-0x3F; else the part +0x50 (or the two +0x50 / +0x54, by `mask`)
 * and, except kinds 0x14-0x1B and 0x30-0x37, the two +0x58 / +0x5C. `second` gates the single
 * ones; `link` links new trails to +0x68. Whether a part was handled. */
int func_001684C0(float f, int player, u8 *w, int on, int second, int link, u16 mask)
{
    Trailer *t = (Trailer *)w;
    u32 i;
    u8 *p;
    int done = 0;

    if ((u32)(t->kind - 0x6C) <= 3 || (u32)(t->kind - 0x3C) <= 3) {
        p = SW2E_PGET(u8 *, t->tip[1]);
        if (p != 0 && BIT(p, 0x60, 0)) {
            func_00168400(player, p, on, f);
            done = 1;
        }
    } else {
        if (SW2E_PGET(u8 *, t->part[1]) != 0 && BIT(SW2E_PGET(u8 *, t->part[1]), 0x60, 0)) {
            for (i = 0; i < 2; i++) {
                p = SW2E_PGET(u8 *, t->part[i]);
                if (p != 0 && BIT(p, 0x60, 0)) {
                    func_00168400(player, p, on && (mask & 1 << i), f);
                    done = 1;
                }
            }
        } else {
            p = SW2E_PGET(u8 *, t->part[0]);
            if (p != 0 && BIT(p, 0x60, 0)) {
                func_00168400(player, p, on && second, f);
                done = 1;
                if (link && PTR(p, 0x68) != 0)
                    func_0016EAB0(t->link, (float *)p);
            }
        }
        if ((u32)(t->kind - 0x30) > 7 && (u32)(t->kind - 0x14) > 7) {
            for (i = 0; i < 2; i++) {
                p = SW2E_PGET(u8 *, t->tip[i]);
                if (p != 0 && BIT(p, 0x60, 0)) {
                    func_00168400(player, p, on && second, f);
                    done = 1;
                    if (link && PTR(p, 0x68) != 0)
                        func_0016EAB0(t->link, (float *)p);
                }
            }
        }
    }
    return done;
}

/* 0x00168730, 0x90 bytes, matching. Starts a trail for a unit's slot (+0x28) between the two points of
 * `c` (func_00209190). Whether it started. */
int func_00168730(Unit *u, u8 *slot, int c)
{
    float a[4], b[4];
    u8 *t;

    if (PTR(u, 0x11C) == 0)
        return 0;
    if (slot == 0)
        return 0;
    func_00209190(a, b, *(u8 *)(u + 0x14E), c);
    t = func_002087A0();
    PTR_SET(slot, 0x28, t);
    if (t != 0) {
        func_00208820(t, (unsigned int *)(a), (unsigned int *)(b), *(u8 *)(u + 0x14E));
        return 1;
    }
    return 0;
}

/* 0x001687C0, 0x10C bytes, matching. Keeps a slot's trail going (`on`) or stops it; while it lives, its
 * points follow `c` and, with `colour`, it gets the unit's colour (+0x184). */
void func_001687C0(Unit *u, u8 *slot, int c, int on, int colour)
{
    u8 *t = PTR(slot, 0x28);

    if (on && t == 0) {
        func_00168730(u, slot, c);
    } else if (!on) {
        if (t != 0) {
            int live = U8(t, 10) > 0;

            if (live) {
                U32(t, 0x10) = 0;
                func_00209190((float *)(t + 0x20), (float *)(t + 0x30), U8(u, 0x14E), c);
                if (colour)
                    func_00208980(t, (void *)PS2_PTR(0x70000000), U8(u, 0x184));
            } else if (!live) {
                func_002088C0(t);
                PTR_SET(slot + 0x28, 0, 0);
            }
        }
    } else if (t != 0) {
        U32(t, 0x10) = 1;
        func_00209190((float *)(t + 0x20), (float *)(t + 0x30), U8(u, 0x14E), c);
        if (colour)
            func_00208980(t, (void *)PS2_PTR(0x70000000), U8(u, 0x184));
    }
}

extern u32 g_004065D0[12];               /* the nodes the ten records follow (from index 2) */

float func_0016BF10(Unit *u);
int func_0016BE50(Unit *u, float *rate);
u8 *func_0014F810(Actor *a, int node);    /* (u8 node in model.c: callers pass it as is) */

/* Something that can be shown (a weapon's part). */
typedef struct {
    u8 pad00[0x60];
    Bits8 on;                /* +0x60 bit 1: shown */
} ShownPart;

/* A weapon slot of a unit. */
typedef struct {
    float m[4][4];
    u8 pad40[4];
    ps2ptr model;            /* +0x44 its animated model */
    u8 kind, node;           /* +0x48 */
    u8 pad4A[2];
    Bits8 on;                /* +0x4C bit 0 used, 1 shown, 2 animated, 3 both hands, 4 held elsewhere */
    Bits8 trails;            /* +0x4D */
    u8 pad4E[2];
    ps2ptr parts[2];         /* +0x50 */
    ps2ptr extra[2];         /* +0x58 */
    ps2ptr motion;           /* +0x60 */
    float time;              /* +0x64 */
    u8 pad68[8];
} HeldSlot;

/* A point following a node. */
typedef struct {
    float at[4], before[4];
    u8 pad20[4];
    Bits8 on;                /* +0x24 bit 0: placed */
    u8 pad25[0xB];
} NodePoint;

/* A hit of an action. */
typedef struct {
    u8 pad00[5];
    u8 from, to;             /* +5 its frames */
    u8 pad07[0xB];
    u16 slots;               /* +0x12 the trails it shows */
    u8 pad14[0x18];
    u32 flags;               /* +0x2C */
} TrailHit;

/* What a unit is doing, and what carries it. */
typedef struct {
    u8 pad00[0x30];
    ps2ptr act;              /* +0x30 */
    u8 pad34[8];
    float time;              /* +0x3C */
    u8 pad40[0x54];
    u8 mount_node, carrier_node;     /* +0x94 */
    u8 pad96[0xE];
    ps2ptr carrier, mount;   /* +0xA4 */
    u8 padAC[4];
} UnitAct;

typedef struct {
    UnitState u;
    UnitAct a;               /* +0x1E0 */
    HeldSlot slots[4];       /* +0x290 */
    NodePoint points[10];    /* +0x450 */
} HoldingUnit;

/* An actor's base matrix and what it follows. */
typedef struct {
    u8 pad000[0x1A0];
    float base[4][4];        /* +0x1A0 */
    u8 pad1E0[0x1C];
    ps2ptr parent;           /* +0x1FC */
    u8 pad200;
    u8 parent_node;          /* +0x201 */
    u8 pad202[0xA];
    Bits8 b20C;
    u8 pad20D[7];
    float blend;             /* +0x214 */
} BaseActor;

#define ACT_OF(h) ((ActRec *)PS2_PTR((h)->a.act))
#define BASE_OF(h) ((BaseActor *)PS2_PTR((h)->u.actor))

/* A node's point (its matrix's origin) into `out`, through `tmp`. */
static inline void node_at(float *out, float *tmp, const float *m)
{
    m4_apply(tmp, m, (float *)PS2_PTR(0x70000030));
    v4_div(out, tmp, tmp[3]);
}

static inline int is_carried(HoldingUnit *h)
{
    return h->a.carrier != 0 ? h->a.carrier_node < 0xFF : 0;
}

static inline int is_blending(HoldingUnit *h)
{
    if (BASE_OF(h) != 0 && !(BASE_OF(h)->blend <= 0.0f))
        return 1;
    return 0;
}

/* The base of an actor follows a node of another one (0: none). */
static inline void follow(BaseActor *a, ps2ptr parent, u8 node)
{
    a->parent = parent;
    a->parent_node = node;
}

/* Shows (or hides) a slot, and its parts but the second. */
static inline void show_slot(HeldSlot *s, char on, char parts)
{
    int i;

    s->on.f1 = on;
    ((ShownPart *)PS2_PTR(s->parts[0]))->on.f1 = parts;
    for (i = 0; i < 2; i++)
        if (PS2_PTR(s->extra[i]) != 0)
            ((ShownPart *)PS2_PTR(s->extra[i]))->on.f1 = parts;
}

static inline void show_second(HeldSlot *s, char on)
{
    ((ShownPart *)PS2_PTR(s->parts[1]))->on.f1 = on;
}

/* Notes that a slot is about to appear. */
static inline void slot_appears(HeldSlot *s)
{
    if (!s->on.f1) {
        s->on.f5 = 1;
        s->on.f6 = 1;
    }
}

static inline int is_bow(u8 k)
{
    if (k == 0x30 || k == 0x31 || k == 0x32 || k == 0x33 || k == 0x34 || k == 0x35 || k == 0x36 || k == 0x37)
        return 1;
    return 0;
}

static inline int is_chain(u8 k)
{
    if (k == 0x14 || k == 0x15 || k == 0x16 || k == 0x17 || k == 0x18 || k == 0x19 || k == 0x1A || k == 0x1B)
        return 1;
    return 0;
}

/* Whether the frame is inside the action's hit. */
static inline int during_hit(HoldingUnit *h)
{
    TrailHit *t = (TrailHit *)PS2_PTR(ACT_OF(h)->hit);
    float now = h->a.time;

    if (t != 0)
        if ((float)(int)t->from <= now)
            if (!((float)(int)t->to < now))
                return 1;
    return 0;
}

/* (the original caller sees func_0016EC90 with its second float after the pointers, and the float of
 * func_001684C0 last) */
#ifndef SW2E_PC
#define HOLD_WEAPON(rate, f, s, node, colour, moving, hit) \
    func_0016EC90(rate, (u8 *)(s), node, f, colour, moving, hit)
#define TRAIL_WEAPON(f, player, w, on, second, link, mask) \
    func_001684C0(player, (u8 *)(w), on, second, link, mask, f)
#else
#define HOLD_WEAPON(rate, f, s, node, colour, moving, hit) \
    func_0016EC90(rate, f, (u8 *)(s), (u8 *)(node), colour, moving, hit)
#define TRAIL_WEAPON(f, player, w, on, second, link, mask) \
    func_001684C0(f, player, (u8 *)(w), on, second, link, mask)
#endif

#pragma push
#pragma opt_propagation off
/* 0x001688D0, 0xFF8 bytes, matching. A unit's matrices and attached things each frame: its place from
 * its carrier or mount; its matrix; the actor's base matrix (the unit's, or the identity with a
 * parent: the carrier's node +0x275 or the mount's +0x274); the motion's matrices; on foot, the
 * two weapon slots (their own motions, shown by the weapon mask +0x148 bits 0 / 1, placed on the
 * hand nodes, special kinds 0x30-0x37 and 0x14-0x1B held between two nodes during their
 * hits); the ten records following their nodes (mask bits 2-11, previous point kept); the
 * weapon trails during hits with flag 0x2000000 (+0x2C), by the hit's mask +0x12. */
void func_001688D0(Unit *u)
{
    HoldingUnit *h = (HoldingUnit *)u;
    int left;
    NodePoint *r;
    UnitAct *c = &h->a;
    float *a;
    TrailHit *hit = (TrailHit *)PS2_PTR(ACT_OF(h)->hit);
    int k;
    HeldSlot *s;
    int right;
    void *o;
    float ft, rate, tmp[4];
    float *from;
#ifndef SW2E_PC
    void func_0014D390(void *, u8);
    void *func_0014F810(void *, u8);
    float *func_0016A170(void *, u8);
    void func_0016EC90(float, u8 *, void *, float, int, int, int);
    int func_001684C0(u8, u8 *, int, int, int, u16, float);
#endif

    if (ACT_OF(h)->flags & 0x8000000) {
        from = ((UnitState *)PS2_PTR(c->mount))->pos;
        v4_copy(h->u.pos, from);
        from = ((UnitState *)PS2_PTR(c->mount))->turn;
        v4_copy(h->u.turn, from);
    } else if (is_carried(h)) {
        node_at(h->u.pos, h->u.pos, func_0016A170(PS2_PTR(c->carrier), c->carrier_node));
        from = ((UnitState *)PS2_PTR(c->carrier))->turn;
        v4_copy(h->u.turn, from);
    }
    unit_matrix(u);
    if (ACT_OF(h)->flags & 0x8000000) {
        m4_unit(BASE_OF(h)->base);
        follow(BASE_OF(h), ((UnitState *)PS2_PTR(c->mount))->actor, c->mount_node);
    } else if (is_carried(h)) {
        m4_unit(BASE_OF(h)->base);
        follow(BASE_OF(h), ((UnitState *)PS2_PTR(c->carrier))->actor, c->carrier_node);
    } else {
        m4_copy(BASE_OF(h)->base, h);
        follow(BASE_OF(h), 0, 0);
    }
    BASE_OF(h)->b20C.f4 = h->u.flags.b.b19C.f0;
    if (is_playing(&h->u))
        func_0014D390(BASE_OF(h), h->u.mount_kind);
    else
        func_0014D3B0(BASE_OF(h));
    if (h->u.state < 0x3C) {
        ft = func_0016BF10(u);
        s = h->slots;
        right = h->u.h148 & 1 ? 1 : 0;
        left = h->u.h148 & 2 ? 1 : 0;
        for (k = 0; k < 2; k++, s++) {
            if (!s->on.f0)
                continue;
            if (s->on.f2) {
                    o = PS2_PTR(s->model);
                if (o != 0) {
                    POSE_MOTION(o, PS2_PTR(s->motion), s->time);
                    if (is_blending(h))
                        func_0014E380(o);
                    func_0014D6C0(o);
                    func_0014D390(o, 3);
                }
            }
            if (!s->on.f4) {
                if (s->on.f3) {
                    if (!s->on.f1 && (right | left)) {
                        s->on.f5 = 1;
                        s->on.f6 = 1;
                    }
                    show_slot(s, right | left, right);
                    show_second(s, left);
                } else if (h->u.h148 & (1 << k)) {
                    slot_appears(s);
                    show_slot(s, 1, 1);
                } else {
                    show_slot(s, 0, 0);
                }
                if (func_0016BE50(u, &rate)) {
                    int hits = ACT_OF(h)->hit != 0;

                    HOLD_WEAPON(rate, ft, s, func_0014F810((void *)BASE_OF(h), s->node),
                                h->u.b184, h->u.flags.b.b19C.f0, hits);
                } else {
                    int hits = ACT_OF(h)->hit != 0;

                    HOLD_WEAPON(1.0f, ft, s, func_0014F810((void *)BASE_OF(h), s->node),
                                h->u.b184, h->u.flags.b.b19C.f0, hits);
                }
            }
            if (is_bow(s->kind)) {
                int in = during_hit(h);

                if (in && (right || left) && (ACT_OF(h)->flags1C & 0x2000)) {
                    slot_appears(s);
                    s->on.f1 = 1;
                    a = func_0016A170(u, 0x12);
                    func_001700F0((u8 *)s, 1, a, func_0016A170(u, 0x14), 1);
                } else if (in && (ACT_OF(h)->flags1C & 0x1000)) {
                    slot_appears(s);
                    s->on.f1 = 1;
                    a = func_0016A170(u, 0x13);
                    func_001700F0((u8 *)s, 1, a, func_0016A170(u, 0x15), 0);
                } else {
                    func_001700F0((u8 *)s, 0, 0, 0, 1);
                }
            }
            if (is_chain(h->slots[k].kind)) {
                if (during_hit(h) && left && (ACT_OF(h)->flags1C & 0x3000)) {
                    slot_appears(s);
                    s->on.f1 = 1;
                    a = func_0016A170(u, 0x15);
                    func_00170510((u8 *)&h->slots[k], 1, a, func_0016A170(u, 0x14));
                } else {
                    func_00170510((u8 *)s, 0, 0, 0);
                }
            }
        }
        r = h->points;
        for (k = 2; k < 12; k++, r++) {
            if (h->u.h148 & (1 << k)) {
                u32 node = g_004065D0[k];

                v4_copy(r->before, r->at);
                node_at(r->at, tmp, func_0016A170(u, (u8)node));
                if (!r->on.f0)
                    v4_copy(r->before, r->at);
                r->on.f0 = 1;
            } else {
                r->on.f0 = 0;
            }
        }
        if ((h->u.b181 == 0 || h->u.flags.b.b19E.f5)
            && (h->u.player < 2 || func_00209160() || h->u.flags.b.b19E.f5)) {
            int on = 0, longer = 0, mine, mask;

            if (hit != 0 && (hit->flags & 0x2000000))
                longer = 1;
            if (longer && c->time <= (float)(int)hit->to)
                on = 1;
            for (k = 0; k < 2; k++) {
                if (h->slots[k].on.f0 && !h->slots[k].on.f4) {
                    mine = hit != 0 ? hit->slots & (1 << k) : 0;
                    mask = hit != 0 ? hit->slots : 0;
                    TRAIL_WEAPON(ft, h->u.player, &h->slots[k], on, mine, c->time <= 1.0f, mask);
                }
            }
            for (k = 0; k < 10; k++) {
                mine = hit != 0 ? hit->slots & (1 << (k + 2)) : 0;
                if (!on)
                    mine = 0;
                func_001687C0(u, (u8 *)&h->points[k], (u8)k, h->points[k].on.f0 && mine,
                              h->u.flags.b.b19C.f0);
            }
            for (k = 0; k < 2; k++)
                h->slots[k].trails.f0 = h->u.flags.b.b19E.f5;
        }
    }
    h->u.flags.b.b19C.f0 = 0;
}
#pragma pop

typedef unsigned long long u64;

#define g_70000158 PS2_GETP(u32 *, 0x70000158)         /* the DMA chain's write cursor */
#define g_70000158_SET(v) PS2_SETP(0x70000158, v)

extern int g_0045D2A8;                   /* (small data) slow motion: its timer */
#ifdef SW2E_PC
extern ps2ptr g_005B4A00_a;      /* the two duelling units */
#define g_005B4A00 ((u8 *)PS2_PTR(g_005B4A00_a))
#define g_005B4A00_SET(v) (g_005B4A00_a = PS2_ADDR(v))
#else
extern u8 *g_005B4A00[];
#define g_005B4A00 (g_005B4A00[0])
#define g_005B4A00_a (*(ps2ptr *)&g_005B4A00)
#define g_005B4A00_SET(v) (g_005B4A00 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005B4A04_a;      /* the two duelling units */
#define g_005B4A04 ((u8 *)PS2_PTR(g_005B4A04_a))
#define g_005B4A04_SET(v) (g_005B4A04_a = PS2_ADDR(v))
#else
extern u8 *g_005B4A04[];
#define g_005B4A04 (g_005B4A04[0])
#define g_005B4A04_a (*(ps2ptr *)&g_005B4A04)
#define g_005B4A04_SET(v) (g_005B4A04 = (v))
#endif
extern u32 g_0076E700[];                 /* per player: state flags */
extern float g_00574D90[4];              /* the units' colour (w: the brightness) */

void func_0027A210(Unit *u);

/* Writes four words into the DMA chain, the last two one at a time through the cursor. */
static inline void dma_put(u32 a, u32 b, u32 c, u32 d)
{
#ifndef SW2E_PC
    u32 *p = g_70000158;
    u32 **cur = (u32 **)0x70000158;

    p[0] = a;
    p[1] = b;
    *cur = p + 2;
    *(*cur)++ = c;
    *(*cur)++ = d;
#else
    u32 *p = g_70000158;

    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    g_70000158_SET(p + 4);
#endif
}

/* A unit with its action and its weapon slots. */
typedef struct {
    UnitState u;
    u8 pad1E0[0x30];
    ps2ptr act;              /* +0x210 */
    u8 pad214[0x7C];
    struct {
        u8 pad00[0x48];
        u8 kind;             /* +0x48 */
        u8 pad49[3];
        Bits8 flags;         /* +0x4C bit 0: used */
        u8 pad4D[0x23];
    } slots[4];              /* +0x290 */
} DrawnUnit;

static inline char holds_still(UnitState *u)
{
    return u->flags.b.b19C.f7;
}

static inline int is_player(u8 p)
{
    return p < 2;
}

static inline int is_guard(u32 p)
{
    int ok = p >= 2;

    if (ok)
        ok = p < 4;
    return ok;
}

static inline int is_horse(UnitState *u)
{
    return u->state == 0x3C;
}

/* The units' colour (its brightness the unit's) to VU1. */
static inline void colour_packet(u8 b)
{
    float f = b;

    dma_put(0x10000001, 0, 0, 0x6C010001);      /* VIF UNPACK V4-32, 1 to 1 */
    g_00574D90[3] = f;
    v4_ftoi4(g_70000158, g_00574D90);
    g_70000158_SET(g_70000158 + 4);
}

/* Opacity `a` fading out with the slow motion's time (100: gone). */
static inline u8 faded(u8 a, u32 time)
{
    float f = 1.0f - (float)time / 100.0f;

    if (f < 0.75f) {
        f = 0.0f;
    } else {
        float g = (f - 0.75f) / 0.25f;

        g = 1.0f > g ? g : 1.0f;
        f = 0.0f > g ? 0.0f : g;
    }
    a = (float)a * f;
    return a;
}

/* 0x001698D0, 0x7F8 bytes, matching. Draws a unit (not with flag 8 of +0x19D): its opacity (players
 * always solid; hidden ones (flag 8 of +0x198) faint or invisible; during the slow-motion duel
 * the others fade out; in `mode` hidden others are dropped unless func_003E1F80 says otherwise);
 * a GS packet setting the alpha test (and, for a unit held still, the alpha blend), the colour
 * and brightness (+0x186) for VU1; the model, the weapon slots (two-handed kinds between their
 * nodes during their hits), the weapon model, the horse; the blend set back. */
void func_001698D0(Unit *unit, int mode)
{
    UnitState *u = (UnitState *)unit;
    DrawnUnit *d = (DrawnUnit *)unit;
    int still = 0;
    float *x;
    int i;
    u64 *q;
    u8 alpha;
    DrawnUnit *s;
    int n;
    float *y;
    u8 p;
    char hold = u->flags.b.b19C.f7;

    if (hold && u->guard_state == 3)
        still = 1;
    if (u->flags.b.b19D.f3)
        return;
    p = u->player;
    {
        u8 a = p < 2 ? 0x80 : u->alpha;

        alpha = a;
    }
    if (mode) {
        if (u->b198.f3 && !is_player(p) && !is_guard(p) && !func_003E1F80(PS2_ADDR(unit)))
            alpha = 0;
        if (u->flags.b.b19C.f7)
            alpha = 0;
    } else {
        u32 time = g_0045D2A8;

        if (time != 0) {
            u8 *a = g_005B4A00, *b = g_005B4A04;

            if (unit != a && unit != b) {
                int horse = is_horse(u);

                if (!horse || (a != PTR(u, 0x28C) && b != PTR(u, 0x28C))) {
                    if (u->b198.f3) {
                        u8 lim = horse ? 0x40 : 0x20;

                        if (lim < alpha)
                            alpha = lim;
                    } else if (u->flags.b.b19F.f2) {
                        alpha = faded(alpha, time);
                    }
                }
            }
        } else if (u->b198.f3) {
            if (p < 2)
                alpha = 0;
            else if (alpha > 0x20)
                alpha = 0x20;
        }
    }
    if (mode) {
        if (g_0076E700[u->player] & 0x3E640)
            func_002538C0(u->player, alpha);
        if (alpha == 0 || u->player < 2)
            func_001C8ED0(u->player);
    }
    func_0027A210(unit);
    if (still)
        n = 2;
    else
        n = 1;
    dma_put((n + 1) | 0x10000000, 0, 0, (n + 1) | 0x50000000);
    q = (u64 *)g_70000158;
    q[0] = (u32)n | (0x8000 | (u64)0x10000000 << 32);
    q[1] = 0xE;
    q += 2;
    if (alpha < 0x80)
        *q++ = 0x5001B;
    else
        *q++ = (u64)U8(PTR(ACTOR(u), 0x1E8), 0x2F) << 4 | 0x5000B;
    *q++ = 0x47;
    if (still) {
        if (u->b186 < 0x80)
            *q++ = 0x44;
        else
            *q++ = 0x48;
        *q++ = 0x42;
    }
    g_70000158_SET((u32 *)q);
    colour_packet(u->b186);
    func_0014F0E0(ACTOR(u), alpha);
    for (i = 0, s = d; i < 4; i++, s = (DrawnUnit *)((u8 *)s + 0x70)) {
        if (!(((ActRec *)PS2_PTR(d->act))->flags1C & (1 << (i + 0x15))) && s->slots[0].flags.f0) {
            func_001700A0((u8 *)&s->slots[0], alpha);
            if ((u32)(s->slots[0].kind - 0x30) < 8) {
                u32 f = ((ActRec *)PS2_PTR(d->act))->flags1C;

                if (f & 0x2000) {
                    x = func_0016A170(unit, 0x12);
                    y = func_0016A170(unit, 0x15);
                    func_00170300((u8 *)&s->slots[0], x, y, func_0016A170(unit, 0x14));
                } else if (f & 0x1000) {
                    x = func_0016A170(unit, 0x13);
                    y = func_0016A170(unit, 0x15);
                    func_00170300((u8 *)&s->slots[0], x, y, func_0016A170(unit, 0x14));
                }
            }
            if ((u32)(s->slots[0].kind - 0x14) < 8
                && (((ActRec *)PS2_PTR(d->act))->flags1C & 0x3000)) {
                y = func_0016A170(unit, 0x15);
                func_001706A0((u8 *)&s->slots[0], y, func_0016A170(unit, 0x14));
            }
        }
    }
    if (u->weapon != 0)
        func_0014F970((u8 *)PS2_PTR(u->weapon));
    if (u->state == 0x3C && u->b180 < 0x14)
        func_002AD9A0((unsigned char **)u->reins);
    if (still) {
        u64 *q;

        dma_put(0x10000002, 0, 0, 0x50000002);
        q = (u64 *)g_70000158;
        q[0] = 0x8001 | (u64)0x10000000 << 32;
        q[1] = 0xE;
        q[2] = 0x44;
        q[3] = 0x42;
        g_70000158_SET((u32 *)(q + 4));
    }
    dma_put(0x10000000, 0, 0x13000000, 0);
}

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)

/* 0x0016A0D0, 0x94 bytes, matching. The point of the unit's node `node` (its matrix's translation). */
void func_0016A0D0(Unit *u, float *out, u8 node)
{
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
    m4_apply(out, func_0014F810(PTR(u, 0x11C), node), out);
    v4_scale(out, out, 1.0f / out[3]);
}

/* 0x0016A170, 0x1C bytes, matching. The world matrix of the unit's node `node`. */
float *func_0016A170(Unit *u, int node)
{
    return (float *)func_0014F810(PTR(u, 0x11C), node);
}

/* 0x0016A190, 0x24 bytes, matching. The local matrix of the unit's node `node`. */
u8 *func_0016A190(Unit *u, u32 node)
{
    return PTR(PTR(u, 0x11C), 0x208) + (node & 0xFF) * 0x70 + 0x20;
}

/* 0x0016A1C0, 0x50 bytes, matching. Clears the unit's weapon mask and its related fields. */
void func_0016A1C0(Unit *u)
{
    BIT(u, 0x19D, 1) = 0;
    U16(u, 0x148) = 0;
    U16(u, 0x14A) = 0;
    U32(u, 0x140) = 0;
    U8(u, 0x14C) = 0x40;
    *(u64 *)(u + 0x120) = 0;
    BIT(u, 0x19F, 7) = 0;
}

/* 0x0016A210, 0x12C bytes, matching. Whether `v` guards a hit from `u` (0 no, 1 yes): its chance is
 * skill² / 8000 + the officer's +0xA7 percent (skill from its record +0x68, or func_0034A530
 * for some officers); 2 for an unguardable hit (+0x2C flag 0x80000000 during an attack). */
int func_0016A210(Unit *u, Unit *v, u8 *hit)
{
    u8 *o;
    u8 *p;
    short s;
    u32 c;

    if (v == 0)
        return 0;
    o = (g_00693970 + S16(v, 0x178) * 0xC0 + 0x100C0);
    p = o + 0x98;
    if (PTR(PTR(u, 0x210), 0x14) != 0 && (U32(hit, 0x2C) & 0x80000000))
        return 2;
    s = S16(PTR(o, 0x68), 0x1A);
    if (PTR(o, 0x10) != 0 && U8(o, 0x7F) == 0)
        s = func_0034A530(PTR(o, 0x10));
    c = (s * s) / 8000;
    c += U8(p, 0xF);
    if (c == 0)
        c = 1;
    if ((RANDOM() & 0xFFFF) % 100 <= c)
        return 1;
    return 0;
}

/* 0x0016A340, 0x88 bytes, matching. How `v` is hit by `hit`: 5 nobody, 3 hit flag 0x400, 4 a unit whose
 * action has flag 0x8000000 (+0x1C), 1 hit flag 0x40000000 (+0x28), 2 a mounted unit, else 0. */
static int func_0016A340(Unit *v, u8 *hit)
{
    u8 *act;

    if (v == 0)
        return 5;
    if (U16(hit, 0x1C) & 0x400)
        return 3;
    act = PTR(v, 0x210);
    if (U32(act, 0x1C) & 0x8000000)
        return 4;
    if (U32(hit, 0x28) & 0x40000000)
        return 1;
    if (U32(act, 0x18) & 0x8000000)
        return 2;
    return 0;
}

#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))          /* (scratchpad) */

float func_003AFF70(u8 *officer);
float func_003AFE50(u8 *officer);
int func_0016C040(Unit *u);

/* 0x0016A3D0, 0x310 bytes, matching. Whether `u` withstands `v`'s hit `hit` (keeps its footing): hits
 * with flag 0x20 during its own attack; officers of rank 2 (+0xAB) against flag 0x20000000,
 * rank 3 during an armoured attack; func_00273620; an officer under a quarter of its life with
 * flag 1 of +0x19E; actions with flag 0x4000000; otherwise when its strength beats the
 * attacker's by 2.2 times (4 times for a minor unit against a major one). */
int func_0016A3D0(Unit *u, Unit *v, u8 *hit)
{
    u32 f;
    u8 *o;
    u32 *b = (u32 *)((u8 *)u + 0x1E0);   /* +0x30: the action (+0x210) */

    if (v == 0)
        return 0;
    f = U32(hit, 0x28);
    if ((f & 0x20) && PTR(PTR(u, 0x210), 0x14) != 0)
        return 1;
    if (U32(PTR(v, 0x210), 0x1C) & 0x20)
        return 0;
    o = (g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0);
    if (U8(o, 0xAB) >= 2 && (f & 0x20000000))
        return 1;
    if (U8(o, 0xAB) >= 3) {
        u8 *h = PTR(PTR(u, 0x210), 0x14);

        if ((h != 0 ? U32(h, 0x28) & 1 : 0) != 0 && (f & 0x400001D) == 0)
            return 1;
    }
    if (U32(PS2_LOADP(u8 *, &b[12]), 0x18) & 0x200000)
        return 0;
    if (f & 0x400001D)
        return 0;
    if (func_00273620(u, hit) != 0)
        return 1;
    {
        int ok = BIT(u, 0x19E, 0);

        if (ok) {
            short *l = (short *)(o + 0x80);
            int lim = l[0] / 4;

            lim = lim < 0x32 ? lim : 0x32;
            ok = lim > l[1];
            if (ok)
                return 1;
        }
    }
    if (U32(PS2_LOADP(u8 *, &b[12]), 0x18) & 0x420)
        return 0;
    if (U32(PS2_LOADP(u8 *, &b[12]), 0x1C) & 0x4000000)
        return 1;
    {
        short a = (short)(int)func_003AFF70(o);
        int minor = U8(u, 0x1BA) < 5;
        short c = (short)(int)func_003AFE50((g_00693970 + S16(v, 0x178) * 0xC0 + 0x100C0));

        if (minor && U8(v, 0x1BA) > 4) {
            if ((float)a / (float)c < 4.0f)
                return 0;
        } else if ((float)a / (float)c < 2.2f) {
            return 0;
        }
    }
    return 1;
}

/* 0x0016A6E0, 0x134 bytes, matching. Wears down a struggle (+0x157 by 1-3 per hit, +0x194 by 5 x `n`);
 * when either runs out, the unit breaks free (an effect of kind 6 at its point). */
void func_0016A6E0(Unit *u, u8 *hit, void *a, short n)
{
    u8 *h = PTR(PS2_LOADP(u8 *, u + 0x210), 0x14);
    u8 d;
    short m;
    int fl;

    if ((h != 0 ? *(u32 *)(h + 0x28) & 0x1C : 0) != 0)
        d = 3;
    else if (*(u32 *)(hit + 0x28) & 1)
        d = 2;
    else
        d = 1;
    if (*(u8 *)(u + 0x157) > (u8)d)
        *(u8 *)(u + 0x157) -= d;
    else
        *(u8 *)(u + 0x157) = 0;
    m = n * 5;
    if (m < *(u16 *)(u + 0x194))
        *(u16 *)(u + 0x194) = *(u16 *)(u + 0x194) - (u16)m;
    else
        *(u16 *)(u + 0x194) = 0;
    if (*(u8 *)(u + 0x157) == 0 || *(u16 *)(u + 0x194) == 0) {
        *(u8 *)(u + 0x157) = 0;
        *(u16 *)(u + 0x194) = 0;
        func_00151D60(u);
        fl = func_0016C040(u) != 0 ? 0x200 : 0;
        g_70000D60 = 1;
        func_001C7FC0(6, PS2_ADDR(&*(float *)(u + 0x90)), PS2_ADDR(a), fl);
    }
}

/* 0x0016A820, 0x74 bytes, matching. Lowers +0x168 by 5 x `n`; at 0 it ends (+0x18B cleared). */
void func_0016A820(Unit *u, short n)
{
    if (!(*(float *)(u + 0x168) <= (float)(int)(short)(n * 5)))
        *(float *)(u + 0x168) = *(float *)(u + 0x168) - (float)(int)(short)(n * 5);
    else
        *(float *)(u + 0x168) = 0.0f;
    if (*(float *)(u + 0x168) <= 0.0001f) {
        *(float *)(u + 0x168) = 0.0f;
        *(u8 *)(u + 0x18B) = 0;
    }
}

/* 0x0016A8A0, 0x1C0 bytes, matching. Notes that `v` hit `u` with `hit`: the attacker's weapon kind bit in
 * +0x120, flag 8 of +0x27C and the player's hit counter (`counted`; not for kind ':' unless
 * mounted), the last attacker (+0x144); grabs (actions 0x87-0x8A with hit flag 0x400) go on in
 * func_00155140. */
void func_0016A8A0(Unit *u, Unit *v, u8 *hit, int counted, void *x)
{
    u8 *prev = PTR(v, 0x214);
    u8 *b = u + 0x1E0;
    u8 *vb;
    u16 id;

    if ((U32(hit, 0x28) & 0xC0000000) == 0 && PTR(v, 0x11C) != 0)
        *(u64 *)(u + 0x120) |= (u64)(long long)(1 << U8(PTR(v, 0x11C), 0x202));
    if ((U8(PTR(v, 0x110), 0x1C) != ':' || (U32(PTR(v, 0x210), 0x18) & 0x800)) && counted) {
        BIT(b, 0x9C, 3) = 1;
        if (U8(u, 0x14E) < 2)
            func_001D2260(U8(u, 0x14E), 1);
        else if (BIT(u, 0x19C, 7))
            func_001D2260(U8(u, 0x15B), 1);
    }
    PTR_SET(u, 0x144, v);
    if (prev != 0 && (U32(prev, 0x1C) & 0x80000))
        func_00151D60(u);
    if (v == 0)
        return;
    if ((U32(hit, 0x2C) & 0x400) == 0)
        return;
    if (BIT(u, 0x19C, 7))
        return;
    id = U16(PTR(v, 0x210), 0);
    vb = v + 0x1E0;
    if (id >= 0x87 && id < 0x8B && PTR(vb, 0xA0) == 0 && PTR(vb, 0xA4) == 0
        && BIT(v, 0x19C, 7) == 0)
        func_00155140(u, v, hit, x);
}


int func_001D1170(Unit *u, Unit *v, u8 *hit, float *dir);
Unit *func_0016BE40(Unit *u);
void func_0016CB60(Unit *u, int port, int motor, int power, int frames);

/* The vibration setting of player `p` (0x48 bytes each). */
extern u8 g_00669D60[];
typedef struct {
    u8 pad00[0xCA];
    u8 vibrates;             /* +0xCA */
} PadSettings;
#define VIBRATION(p) (((PadSettings *)(g_00669D60 + (p) * 0x48))->vibrates)

/* Whether the unit cannot be broken (+0x157, or its timer +0x194). */
static inline int is_protected(UnitState *u)
{
    return u->b157 != 0 || u->h194 != 0;
}

/* 0x0016AA60, 0x574 bytes, matching. `u` takes `hit` from `v` (or from the point `pos` without one):
 * clashes (func_00152840: 1 a clash, 2-4 one or both knocked back), counters (func_001D1170),
 * dodges (func_001524D0), guards (func_00152560: a guarded hit only pushes, vibrating 10
 * frames); else a real hit: in a struggle it wears the struggle down, otherwise the damage
 * (func_001CD060, by the guard chance and whether it withstands); the reaction
 * (func_00153E50); the player's pad vibrates. *damage gets the damage; `alpha` the hit's flash
 * (+0x14C) for hits with flag 0x80000000. Whether it was a real hit. */
int func_0016AA60(Unit *unit, Unit *from, u8 *hit, void *pos, short *damage, int alpha)
{
    UnitState *u = (UnitState *)unit, *v = (UnitState *)from;
    float dir[4];
    int guard_kind;
    int r, got = 0;

    *damage = 0;
    if (v != 0)
        v4_sub(dir, v->foot, u->foot);
    else
        v4_sub(dir, pos, u->foot);
    r = func_00152840(unit, from, hit);
    if (r == 1) {
        if (u->flags.b.b19C.f1) {
            func_00151A90(unit, 1);
            u->flags.b.b19C.f1 = 0;
        }
        func_00152EE0(unit, from);
    } else if (r == 2) {
        func_00151D60(from);
    } else if (r == 3) {
        func_00151D60(unit);
    } else if (r == 4) {
        func_00151D60(from);
        func_00151D60(unit);
    } else if (v != 0 && func_001D1170(unit, from, hit, dir) != 0) {
        func_00153190(unit);
    } else if (func_001524D0(unit, from, hit) != 0) {
        func_00153110(unit, dir);
    } else if (func_00152560(unit, from, hit, dir, &guard_kind) != 0) {
        short d = func_001CCD60(unit, PS2_ADDR(from), hit, pos);

        if (func_00153230(unit, from, hit, dir, d, guard_kind, 0) != 0) {
            g_70000D60 = 1;
            UNIT_FX(5, u->foot, 0, 8, u->player);
        }
        if (u->player < 2) {
            int port = VIBRATION(u->player);

            func_0016CB60(unit, port, 1, 0x80, 10);
            func_0016CB60(unit, port, 0, 1, 10);
        }
    } else {
        int guard = func_0016A210(unit, from, hit);
        int stand = func_0016A3D0(unit, from, hit);
        int kind, charge, level, off;

        if (v != 0) {
            if (U16(hit, 0x1C) & 0x200) {
                if (PTR(v, 0x288) != 0 && func_003DD5B0(U8(PTR(v, 0x288), 0x180), 3) != 0) {
                    charge = 1;
                    level = 1;
                } else {
                    charge = v->b17E;
                    level = v->b17F;
                }
            } else {
                charge = v->b17E;
                level = v->b17F;
            }
        } else {
            charge = 0;
            level = 0;
        }
        kind = func_0016A340(from, hit);
        if (is_protected(u)) {
            short d = func_001CCD60(unit, PS2_ADDR(from), hit, pos);

            func_00153230(unit, from, hit, dir, d, guard_kind, 1);
            u->flags.b.b19D.f1 = 0;
            F32(u, 0x22C) = 0.0f;
            g_70000D60 = 1;
            UNIT_FX(5, u->foot, 0, 8, u->player);
            func_0016A6E0(unit, hit, dir, d);
            *damage = 0;
            stand = 1;
        } else {
            *damage = func_001CD060(unit, from, hit, dir, pos, kind, guard, stand, charge, level);
        }
        if (!(u->boost <= 0.0001f))
            func_0016A820(unit, *damage);
        off = func_00153E50(unit, from, hit, PS2_ADDR(pos), dir, *damage, stand);
        u->b17D++;
        if (off && PTR(u, 0x288) != 0)
            func_001CF2A0(unit, func_0016BE40(unit), 1);
        if (u->player < 2) {
            int port = VIBRATION(u->player);

            if (stand)
                func_0016CB60(unit, port, 1, 0, 0);
            else
                func_0016CB60(unit, port, 1, 0xA0, 0x14);
            func_0016CB60(unit, port, 0, 1, 0xF);
        }
        got = 1;
    }
    u->target = PS2_ADDR(v);
    if (U32(hit, 0x28) & 0x80000000)
        u->b14C = alpha;
    else
        u->b14C = 0x40;
    return got;
}

extern u32 g_00669DE8[][0x12];           /* per player (0x48 bytes): +0 the officer's item list */
extern u8 g_00669D60[];                  /* the settings */
#ifdef SW2E_PC
extern u8 g_004282AF;                    /* the item effect's divisor */
#else
extern u8 g_004282AF[];                    /* the item effect's divisor */
#define g_004282AF (g_004282AF[0])
#endif

int func_0016C180(float amount, Unit *u);
int func_0016D780(float a, float b, float *part, float *point, float *out);

/* An officer's life raised by `n`, at most its maximum (+0x80) and at least 0; the highest
 * reached is kept (+0x84). */
static inline void officer_heal(u8 *o, short n)
{
    short max = S16(o, 0x80), v = S16(o, 0x82) + n;

    if (max < v)
        v = max;
    if (v < 1)
        v = 0;
    S16(o, 0x82) = v;
    if (S16(o, 0x84) < v)
        S16(o, 0x84) = v;
}

/* 0x0016AFE0, 0x250 bytes, matching. A unit picks up a healing item: its officer heals 50 (more with the
 * players' item 0x1E: 1 + its level / g_004282AF times); not for officers with flag 2. */
#pragma push
#pragma opt_propagation off
void func_0016AFE0(Unit *u, u8 alpha)
{
    u8 *o = (g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0);
    u32 f = U32(o, 0xB8);
    short *g;
    u32 list;
    int src, msg;
    float k;
    short n, t, w;

    if (f & 2) {
        U8(u, 0x14C) = alpha;
        return;
    }
    g = (short *)(o + 0x80);   /* +0 the life's top, +2 the life, +4 the highest life */
    src = 2;
    list = 0x1A;
    if (f & 4) {
        src = 0;
        list = *(u32 *)(g_00669D60 + src * 0x48 + 0x88);
    } else if (f & 8) {
        src = 1;
        list = *(u32 *)(g_00669D60 + src * 0x48 + 0x88);
    }
    k = 1.0f;
    msg = 6;
    if (src != 2 && func_0036DC80(list, 0x1E) != 0) {
        k = k + (float)func_0036DBA0(list, 0x1E) / (float)g_004282AF;
        msg = func_0036DBA0(list, 0x1E) - 1;
    }
    n = (short)(int)(50.0f * k);
    t = n + g[1] < g[0] ? n + g[1] : g[0];
    w = (short)(g[0] < t ? g[0] : t) > 0 ? (short)(g[0] < t ? g[0] : t) : 0;
    g[1] = w;
    if (g[2] < w)
        g[2] = w;
    func_00247FA0(U8(u, 0x14E), 1, msg);
    U8(u, 0x14C) = alpha;
}
#pragma pop

/* 0x0016B230, 0x26C bytes, matching. A unit opens a box: at random 10% heals 50, 40% doubles its attack
 * (+0x98, flag 0x8000000), 40% its defence (+0x9C, flag 0x10000000), 10% +0xA9 (flag
 * 0x20000000), each for 500 frames (+0xA4); a message, and the players' display. */
void func_0016B230(Unit *u, u8 alpha)
{
    u8 *o = (g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0);
    short *g;
    u8 *p;
    u32 r;
    short t, w;

    if (U32(o, 0xB8) & 2) {
        U8(u, 0x14C) = alpha;
        return;
    }
    g = (short *)(o + 0x80);   /* +0 the life's top, +2 the life, +4 the highest life */
    p = o + 0x98;              /* +0 attack, +4 defence, +0xC timer, +0x11 */
    r = (RANDOM() & 0xFFFF) % 100;
    if (r < 10) {
        short top = g[0];

        t = (short)(g[1] + 0x32) < top ? (short)(g[1] + 0x32) : top;
        w = (short)(top < t ? top : t) > 0 ? (short)(top < t ? top : t) : 0;
        g[1] = w;
        if (g[2] < w)
            g[2] = w;
        func_00247FA0(u[0x14E], 1, 6);
    } else if (r < 0x32) {
        U32(o, 0xBC) |= 0x8000000;
        F32(p, 0) = 2.0f;
        U16(p, 0xC) = 500;
        func_00247FA0(u[0x14E], 9, 6);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 0);
    } else if (r < 0x5A) {
        U32(o, 0xBC) |= 0x10000000;
        F32(p, 4) = 2.0f;
        U16(p, 0xC) = 500;
        func_00247FA0(u[0x14E], 0xB, 6);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 1);
    } else {
        U32(o, 0xBC) |= 0x20000000;
        U8(p, 0x11) = 1;
        U16(p, 0xC) = 500;
        func_00247FA0(u[0x14E], 0xF, 6);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 2);
    }
    U8(u, 0x14C) = alpha;
}

/* 0x0016B4A0, 0xA4 bytes, matching. A player's unit (not held) gains musou: 21 + the item level / 49. */
void func_0016B4A0(Unit *u)
{
    u8 p = U8(u, 0x14E);

    if (p < 2 && BIT(u, 0x19C, 1) == 0) {
        u8 b = func_002F41E0(*(u32 *)(g_00669D60 + p * 0x48 + 0x88));

        func_0016C180((float)(int)b / 49.0f + 1.0f + 20.0f, u);
    }
}

/* 0x0016B550, 0xD8 bytes, matching. Tests a weapon part (its point +0x40, rotation +0x50 and its edge
 * +0x20 to +0x30) against the unit's body (a cylinder from +0x90 up by the state's height,
 * radius / height +0x84 / +0x88 of the state description); *out: the edge's end. Whether it
 * touches. */
int func_0016B550(Unit *u, u8 *part, float *out)
{
    float pt[4], s[5][4], high;
    int r;

    v4_copy(s[0], part + 0x40);
    v4_copy(s[4], part + 0x40);
    v4_copy(s[1], part + 0x50);
    v4_copy(s[2], part + 0x30);
    v4_copy(s[3], part + 0x20);
    v4_copy(pt, u + 0x90);
    pt[1] = pt[1] + F32(PTR(u, 0x114), 0x80);
    high = F32(PTR(u, 0x114), 0x88);
    r = func_0016D780(F32(PTR(u, 0x114), 0x84), high, s[0], pt, out);
    v4_sub(out, part + 0x30, part + 0x20);
    v4_add(out, out, part + 0x20);
    return r;
}

/* 0x0016B630, 0xE8 bytes, matching. Whether a drawn part of weapon `w` (+0x50 / +0x54, +0x58 / +0x5C)
 * touches unit `u`. */
int func_0016B630(u8 *w, Unit *u, float *out)
{
    int r = 0, i;
    u8 *q = w;

    for (i = 0; i < 2; i++, q += 4) {
        u8 *p = PTR(q, 0x50);

        if (p != 0 && BIT(p, 0x60, 1))
            r |= func_0016B550(u, p, out);
    }
    for (i = 0; i < 2; i++, w += 4) {
        u8 *p = PTR(w, 0x58);

        if (p != 0 && BIT(p, 0x60, 1))
            r |= func_0016B550(u, p, out);
    }
    return r;
}

#ifdef SW2E_PC
extern u32 g_00669F60;                   /* battle flags */
#else
extern u32 g_00669F60[];                   /* battle flags */
#define g_00669F60 (g_00669F60[0])
#endif


static inline float half_of(float x)
{
    return 0.5f * x;
}

/* 0x0016B720, 0x130 bytes, matching. Whether a sphere of radius `r` at `p` touches the unit's body. */
int func_0016B720(float r, Unit *u, float *p, float *out)
{
    float d[4], half, wide, reach;

    wide = F32(PTR(u, 0x114), 0x88);
    reach = r + wide;
    half = half_of(F32(PTR(u, 0x114), 0x84));
    v4_copy(d, u + 0x90);
    v4_sub(d, p, d);
    if (half + r > f_abs(d[1])) {
        half = v_distxz2(d, ZERO4);
        if (half < reach * reach) {
            half = v_sqrt(half);
            v4_div(d, d, half);
            v4_scale(out, d, wide);
            v4_add(out, u + 0x90, out);
            out[1] = p[1];
            out[3] = 1.0f;
            return 1;
        }
    }
    return 0;
}

/* 0x0016B850, 0x15C bytes, matching. The same for an ellipsoid (`r` across, `up` high; a sphere when they
 * differ by less than 10). */
int func_0016B850(float r, float up, Unit *u, float *p, void *unused, float *out)
{
    float half, wide, reach, d[4];

    if (10.0f > f_abs(r - up))
        return func_0016B720(r, u, p, out);
    wide = F32(PTR(u, 0x114), 0x88);
    reach = r + wide;
    half = half_of(F32(PTR(u, 0x114), 0x84));
    v4_sub(d, p, u + 0x90);
    if (half + up > f_abs(d[1])) {
        half = v_distxz2(d, ZERO4);
        if (half < reach * reach) {
            half = v_sqrt(half);
            v4_div(d, d, half);
            v4_scale(out, d, wide);
            v4_add(out, u + 0x90, out);
            out[1] = p[1];
            out[3] = 1.0f;
            return 1;
        }
    }
    return 0;
}

/* 0x0016B9B0, 0x374 bytes, matching. Whether `u` cannot be hit by `v`'s hit `hit` (`alpha`: the hit's
 * flash): held units, players in some battle states, units leaving, units with flag 8 of +0x19D
 * (unless the hit has flag 2), players and their mounts during the duel, grabs on mounts,
 * guarding units (+0x13C flag 0x40), a unit already hit by this attack (flash, or the weapon kind
 * bit in +0x120 of `v`), carried units, actions with flag 0x2000; a mount follows its rider. */
int func_0016B9B0(Unit *u, Unit *v, u8 *hit, u8 alpha)
{
    u8 *b = u + 0x1E0;
    int k;

    if (BIT(u, 0x19C, 1))
        return 1;
    if (U8(u, 0x14E) < 2 && (g_00669F60 & 0x4000000))
        return 1;
    if (BIT(u + 0x19C, 0, 7))
        return 1;
    if (BIT(u, 0x19D, 3) && (U32(hit, 0x2C) & 2) == 0)
        return 1;
    if (g_0045D2A8 != 0) {
        if (U8(u, 0x14E) < 2)
            return 1;
        if (S32(u, 0x118) == 0x3C || (u32)(S32(u, 0x118) - 0x3D) < 3)
            k = 1;
        else
            k = 0;
        if (k && PTR(u, 0x28C) != 0 && U8(PTR(u, 0x28C), 0x14E) < 2)
            return 1;
    }
    if ((u32)(S32(u + 0x118, 0) - 0x3D) < 3 && (U32(hit, 0x2C) & 0x400))
        return 1;
    if (U32(u, 0x13C) & 0x40) {
        u8 kind = PTR(u, 0x110) != 0 ? U8(PTR(u, 0x110), 0x1C) : 0x6A;

        if (func_001BEA70(kind) == 0
            && (func_002732F0(u) != 0
                || ((U32(PTR(b, 0x30), 0x1C) & 0x400) && (U32(PTR(b, 0x30), 0x18) & 0x20) == 0)))
            return 1;
    }
    if (U32(hit, 0x28) & 0x80000000) {
        if (U8(u, 0x14C) == alpha)
            return 1;
    } else if ((U32(hit, 0x28) & 0x40000000) == 0 && v != 0) {
        if (BIT(v, 0x19C, 7) && (U32(hit, 0x2C) & 0x400))
            return 1;
        if (PTR(u, 0x11C) != 0
            && (*(u64 *)(v + 0x120) & (u64)(long long)(1 << U8(PTR(u, 0x11C), 0x202))))
            return 1;
    }
    {
        u8 *g = PTR(b, 0xA0);

        if (g != 0 && (PTR(g, 0x284) != 0 ? U8(g, 0x275) < 0xFF : 0))
            return 1;
    }
    if (PTR(u, 0x284) != 0 ? U8(u, 0x275) < 0xFF : 0)
        return 1;
    {
        u32 f = U32(PTR(b, 0x30), 0x18);
        u8 *m;

        if (f & 0x2000) {
            if (!((f & 0x40) && (U32(hit, 0x2C) & 2)))
                return 1;
        }
        m = PTR(u, 0x28C);
        if (m != 0) {
            if (m == v)
                return 1;
            return func_0016B9B0(m, v, hit, alpha);
        }
        return S32(u, 0x118) == 0x3C;
    }
}

/* 0x0016BD30, 0x48 bytes, matching. Lets go of the unit held (+0x280): its kept positions set to where
 * the holder is, the links cleared. */
typedef struct { u32 w[4]; } __attribute__((aligned(16))) UQuad;   /* a quadword (lq / sq) */
void func_0016BD30(Unit *u)
{
    u8 *h = u + 0x1E0;
    u8 *g;

    v4_copy(PTR(u, 0x280) + 0xB0, u + 0x90);
    v4_copy(PTR(h, 0xA0) + 0xA0, u + 0x40);
    g = PTR(h, 0xA0);
    PTR_SET(h, 0xA0, 0);
    PTR_SET(g, 0x284, 0);
    U8(g, 0x275) = 0xFF;
    U8(g, 0x276) = 0xFF;
}

/* 0x0016BD80, 0xB4 bytes, matching. Puts a rider on mount `m` (seat node `node`): action 0x57, its
 * place and rotation the mount's, its root offset; func_001CF000. */
void func_0016BD80(Unit *u, Unit *m, u8 node)
{
    u8 *act = u + 0x1E0;

    func_00150BB0(u);
    PTR_SET(act, 0xA8, m);
    U8(act, 0x94) = node;
    PTR_SET(m, 0x28C, u);
    func_0015FB50(u, 0x57);
    v4_copy(u + 0x40, m + 0x40);
    v4_copy(u + 0x50, m + 0x50);
    func_00167730(u);
    func_001CF000(u, m);
    v4_copy(u + 0xB0, u + 0x90);
    v4_copy(u + 0xA0, u + 0x40);
}

/* 0x0016BE40, 0x10 bytes, matching. Gets off the mount; returns it. */
Unit *func_0016BE40(Unit *u)
{
    u8 *m = PTR(u, 0x288);

    PTR_SET(u, 0x288, 0);
    PTR_SET(m, 0x28C, 0);
    return m;
}

/* 0x0016BE50, 0xB8 bytes, matching. The unit's speed-up (*rate): 2 during hits with flag 0x1000; on foot
 * while held, 1.5 / 1.7 / 2 by +0x182; else 1. Whether it is sped up. */
int func_0016BE50(Unit *u, float *rate)
{
    u8 *h = PTR(PTR(u, 0x210), 0x14);

    if ((h != 0 ? U32(h, 0x28) & 0x1000 : 0) != 0) {
        *rate = 2.0f;
        return 1;
    }
    if ((U32(PTR(u, 0x210), 0x18) & 0x8000000) == 0 && BIT(u, 0x19C, 1)) {
        if (U8(u, 0x182) == 0)
            *rate = 1.5f;
        else if (U8(u, 0x182) == 1)
            *rate = 1.7f;
        else
            *rate = 2.0f;
        return 1;
    }
    *rate = 1.0f;
    return 0;
}

/* 0x0016BF10, 0xB4 bytes, matching. The unit's weapon reach: the officer's (+0xA0), +30 (+50 with
 * +0x18B) while +0x168 lasts, +20 more with func_00273A20. */
float func_0016BF10(Unit *u)
{
    float r = F32((g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0), 0xA0);

    if (F32(u, 0x168) > 0.0001f) {
        if (U8(u, 0x18B) == 0)
            r = r + 30.0f;
        else if (U8(u, 0x18B) > 0)
            r = r + 50.0f;
        if (func_00273A20(u) != 0)
            r = r + 20.0f;
    }
    return r;
}

/* 0x0016BFD0, 0x50 bytes, matching. Forgets the target `x` (its id +0x94) in the unit's target slots
 * (+0x258, +0x260-0x26A). */
void func_0016BFD0(Unit *u, u8 *x)
{
    short *t = (short *)(u + 0x1E0);
    int k;

    if (*(u16 *)(x + 0x94) == S16(u, 0x258))
        t[0x3C] = -1;
    for (k = 0; k < 6; k++, t++) {
        if (*(u16 *)(x + 0x94) == t[0x40])
            t[0x40] = -1;
    }
}

/* 0x0016C020, 0x20 bytes, matching. Whether the unit's action can be interrupted. */
int func_0016C020(Unit *u)
{
    return ((U32(PTR(u, 0x210), 0x18) & 0x40000860) != 0) ^ 1;
}

/* 0x0016C040, 0x30 bytes, matching. The officer's flag 0x200 (a major officer). */
int func_0016C040(Unit *u)
{
    return U32(g_00693970 + S16(u, 0x178) * 0xC0, 0x100C0 + 0xB8) & 0x200;
}

/* 0x0016C070, 0x34 bytes, matching. Whether the officer is beaten (flag 2). */
int func_0016C070(Unit *u)
{
    return (U32(g_00693970 + S16(u, 0x178) * 0xC0, 0x100C0 + 0xB8) & 2) != 0;
}

typedef struct {
    u8 pad_00[0x90];
    float pos[4];                       /* +0x90 */
    u8 pad_a0[0x19D - 0xA0];
    signed char f0 : 1, hit : 1, rest : 6;   /* +0x19D */
    u8 pad_19e[0x1E0 - 0x19E];
    u8 act[0x50];                       /* +0x1E0 */
} HitUnit;

/* 0x0016C0B0, 0xCC bytes, matching. Knocks the last unit hit (+0x140) away from this one: its push
 * direction (+0x1F0, flat), and speed (120 on foot, 5 and 5 in the air). */
void func_0016C0B0(Unit *u)
{
    HitUnit *v = (HitUnit *)PTR(u, 0x140);
    u8 *act;

    if (v == 0)
        return;
    switch (v->hit) {
    case 0:
        break;
    default:
        return;
    }
    v->hit = 1;
    act = v->act;
    v4_sub(act + 0x10, v->pos, u + 0x90);
    F32(act, 0x14) = 0.0f;
    v4_normal(act + 0x10, act + 0x10);
    if (U32(PTR(act, 0x30), 0x18) & 0x20) {
        F32(act, 0x44) = 5.0f;
        F32(act, 0x4C) = 5.0f;
    } else {
        F32(act, 0x4C) = 120.0f;
    }
}

#ifdef SW2E_PC
extern int g_00669F9C;                   /* the battle's frame counter */
#else
extern int g_00669F9C[];                   /* the battle's frame counter */
#define g_00669F9C (g_00669F9C[0])
#endif

static inline short least(short a, short b)
{
    return a < b ? a : b;
}

/* `s` times `x` (an inline keeps the original's operand order). */
static inline float times(float s, float x)
{
    return s * x;
}

/* 0x0016C180, 0x2F0 bytes, matching. Adds `amount` to the officer's musou gauge (+0x88, at most +0x86),
 * times 1 + its +0xA8 / 10 (and the players' item 8 percent); fractions in sixteenths kept at
 * +0x1BC. A player hears a sound when a bar fills (another one for the last); full bars start
 * func_002539F0. Whether the gauge is full. */
int func_0016C180(float amount, Unit *u)
{
    short max;
    short n;
    short v;
    short *g;
    u8 *p;
    float k;
    short bar;
    u8 *o;
    int cur;

    if (BIT(u, 0x19C, 7))
        return 0;
    o = (g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0);
    g = (short *)(o + 0x80);   /* +6 the gauge's top, +8 the gauge */
    p = o + 0x98;
    if (U32(o, 0xB8) & 2)
        return 0;
    cur = g[4];
    max = g[3];
    k = (float)U8(p, 0x10) * 0.1f + 1.0f;
    if (u[0x14E] < 2)
        k = k * ((float)func_0019B410(*(u32 *)(g_00669D60 + u[0x14E] * 0x48 + 0x88), 8) * 0.01f + 1.0f);
    n = (short)(int)(amount * k);
    v = cur + n;
    u[0x1BC] = u[0x1BC] + (u8)(int)times(amount * k - (float)(int)n, 16.0f);
    if (u[0x1BC] >= 0x10) {
        v++;
        u[0x1BC] &= 0xF;
    }
    v = least(max, v);
    g[4] = (g[3] < v ? g[3] : v) > 0 ? (g[3] < v ? g[3] : v) : 0;
    if (u[0x14E] < 2) {
        bar = func_00271210(u);

        if (v >= bar)
            func_002539F0(u);
        if (v / bar != (short)cur / bar)
            func_002A6D20(u[0x14E], v / bar == (short)max / bar ? 0x23B : 0x248);
    }
    return v == max;
}

/* 0x0016C470, 0x44 bytes, matching. func_0016C180, then func_00253A60 when the gauge is full. */
int func_0016C470(float amount, Unit *u)
{
    int r = func_0016C180(amount, u);

    if (r != 0)
        func_00253A60(u);
    return r;
}

/* 0x0016C4C0, 0x15C bytes, matching. Spends `n` of the musou gauge (not during hits with flag 0x200 or
 * the slow-motion duel). Whether it ran out (then 0). */
int func_0016C4C0(Unit *u, int n)
{
    u8 *h, *o;
    short v;

    if (BIT(u, 0x19C, 7))
        return 0;
    h = PTR(PTR(u, 0x210), 0x14);
    if ((h != 0 ? U32(h, 0x28) & 0x200 : 0) != 0)
        return 0;
    if (g_0045D2A8 != 0)
        return 0;
    {
        short *g = (short *)(g_00693970 + S16(u, 0x178) * 0xC0 + 0x10140);   /* +6 max, +8 gauge */

        v = g[4] - n;
        if (v <= 0) {
            g[4] = (short)(g[3] < 0 ? g[3] : 0) > 0 ? (short)(g[3] < 0 ? g[3] : 0) : 0;
            return 1;
        }
        g[4] = (short)(g[3] < v ? g[3] : v) > 0 ? (short)(g[3] < v ? g[3] : v) : 0;
        return 0;
    }
}

/* 0x0016C620, 0x174 bytes, matching. The musou gauge each frame: while the musou attack runs (flag 2 of
 * +0x19C) it drains by 1 (every other frame with func_003E2DC0) and the attack ends when empty
 * (on foot after func_00271610, mounted for actions with flag 0x400000); func_002715C0 ends it at
 * once. Otherwise some hits (+0x28 flags 0x1C) cost 1. */
void func_0016C620(Unit *u)
{
    if (((Bits8 *)(u + 0x19C))->f1 == 0) {
        u8 *h = PTR(PS2_LOADP(u8 *, u + 0x210), 0x14);

        if ((h != 0 ? U32(h, 0x28) & 0x1C : 0) != 0)
            func_0016C4C0(u, 1);
        return;
    }
    if (func_003E2DC0(PS2_ADDR(u)) != 0 && g_00669F9C % 2 != 0)
        return;
    if (func_002715C0(u) != 0) {
        int v = 0;

        func_00151A90(u, 0);
        ((Bits8 *)(u + 0x19C))->f1 = v;
    } else if ((U32(PS2_LOADP(u8 *, u + 0x210), 0x18) & 0x8000000) != 0) {
        if (func_0016C4C0(u, 1) != 0 && (U32(PS2_LOADP(u8 *, u + 0x210), 0x18) & 0x400000)
            && (U32(u, 0x13C) & 0x20000) == 0)
            func_00151C60(u);
    } else if (func_0016C4C0(u, 1) != 0 && func_00271610(F32(u, 0x248), u) != 0) {
        func_00151C60(u);
    }
}

extern u8 g_0056CCE0[][0x1E][0x40];      /* the players' lists of 30 records */

/* 0x0016C7A0, 0x64 bytes, matching. Clears the 30 records (0x40 bytes) of player `p`'s list at
 * 0x56CCE0 (+0x2C: none). */
void func_0016C7A0(int p)
{
    int k;
    u8 *r = g_0056CCE0[p][0];

    for (k = 0; k < 0x1E; k++) {
        func_00118850(r, 0x40);
        *(u16 *)(r + 0x2C) = 0xFFFF;
        r += 0x40;
    }
}

extern u8 g_00574DE0[][0x630];           /* the units */

#ifndef SW2E_PC
#define ALIGN16 __attribute__((aligned(16)))
#else
#define ALIGN16
#endif
typedef struct {
    float a[4], b[4], t;
    u8 pad24[8];
    short id;
    u16 flag;
    float c[4];
} ALIGN16 TrailRec;                      /* 0x40 bytes */

#pragma push
#pragma opt_unroll_loops on
/* 0x0016C810, 0x16C bytes, matching. Pushes a record at the front of player `p`'s list of 30 (the others
 * move back one; the last drops): points `a`, `b`, `c`, value `t`, `id` and `flag`. */
void func_0016C810(float t, int p, float *a, float *b, float *c, short id, int flag)
{
    int k;
    TrailRec *q, *r;

    r = (TrailRec *)g_0056CCE0[p];
    q = &r[29];
    for (k = 0; k < 29; k++, q--)
        q[0] = q[-1];
    v4_copy(r->a, a);
    v4_copy(r->b, b);
    v4_copy(r->c, c);
    r->id = id;
    r->t = t;
    r->flag = flag != 0;
}
#pragma pop

/* 0x0016C980, 0x24 bytes, matching. Record `k` of player `p`'s list. */
extern u8 g_0056CCE0[][0x1E][0x40];      /* the players' lists of 30 records */

u8 *func_0016C980(int p, int k)
{
    return g_0056CCE0[p][k];
}

/* 0x0016C9B0, 0x4C bytes, matching. Stops the unit's sound (+0x128) and plays sound 0x23E. */
void func_0016C9B0(Unit *u)
{
    if (*(int *)(u + 0x128) != -1) {
        func_002A5B10(*(int *)(u + 0x128));
        *(int *)(u + 0x128) = -1;
    }
    func_002A6770(U8(u, 0x14E), 0x23E);
}

/* 0x0016CA00, 0x10 bytes, matching. Bit 2 of +0xE8. */
typedef struct {
    u8 low : 2;
    u8 bit2 : 1;
} Bits_E8;

u32 func_0016CA00(u8 *x)
{
    return ((Bits_E8 *)(x + 0xE8))->bit2;
}

#pragma push
#pragma opt_dead_assignments off
/* 0x0016CA10, 0x104 bytes, matching. A bodyguard's share (+0x15A: its kind; +0x15B its leader): 1/3 for
 * kind 3, by the leader's +0x196 for kinds 0 and 1 (1/3, 1/4, else 1/5), else 1; halved when the
 * leader's officer has flag 0x8000000. */
float func_0016CA10(Unit *u)
{
    u8 k = U8(u, 0x15A);
    float f = 1.0f;
    u8 *l = g_00574DE0[U8(u, 0x15B)];

    switch (k) {
    case 0:
    case 1:
        if (U8(l, 0x196) == 1)
            f = 0.33333f;
        else if (U8(l, 0x196) == 2)
            f = 0.25f;
        else
            f = 0.2f;
        break;
    case 3:
        f = 0.33333f;
        break;
    }
    if (U32((g_00693970 + S16(l, 0x178) * 0xC0 + 0x100C0), 0xBC) & 0x8000000)
        f = f * 0.5f;
    return f;
}
#pragma pop

/* 0x0016CB20, 0x34 bytes, matching. func_001BEA50 for the unit's weapon kind (0x6A without one). */
int func_0016CB20(Unit *u)
{
    return func_001BEA50(PTR(u, 0x110) != 0 ? U8(PTR(u, 0x110), 0x1C) : 0x6A);
}

/* 0x0016CB60, 0x70 bytes, matching. Vibrates a pad, unless vibration is off (battle flag 0x10) or flag
 * 0x10 is set on the officer numbered like the player (as in the original). */
void func_0016CB60(Unit *u, int port, int motor, int power, int frames)
{
    if ((g_00669F60 & 0x10) == 0 && (U32(g_00693970 + U8(u, 0x14E) * 0xC0, 0x100C0 + 0xB8) & 0x10) == 0)
        func_00103630(port, motor, power, frames);
}

/* 0x0016CBD0, 0xA4 bytes, matching. The weapon kind shown for kinds 0x85-0x8C. */
int func_0016CBD0(int k)
{
    if (k == 0x85)
        k = 0x68;
    else if (k == 0x86)
        k = 0x69;
    else if (k == 0x87)
        k = 0x6A;
    else if (k == 0x88)
        k = 0x78;
    else if (k == 0x89)
        k = 0x6C;
    else if (k == 0x8A)
        k = 0x6D;
    else if (k == 0x8B)
        k = 0x6E;
    else if (k == 0x8C)
        k = 0x6F;
    return k;
}

/* 0x0016CC80, 0x58 bytes, matching. The same by arithmetic (0x85-0x87 and 0x89-0x8C minus 0x1D). */
int func_0016CC80(int k)
{
    if (!(k < 0x85 || k > 0x87)) {
        k = k - 0x1D;
    } else {
        if (k == 0x88)
            k = 0x78;
        else if (k >= 0x89 && k < 0x8D)
            k = k - 0x1D;
    }
    return k;
}

/* 0x0016CCE0, 0x48 bytes, matching. The kind of an extra weapon: for kinds 0x1B / 0x1A, func_002F57F0
 * of `b` plus 0x89 / 0x85; else `b`. */
int func_0016CCE0(int a, int b)
{
    if (a == 0x1B)
        b = func_002F57F0(b) + 0x89;
    else if (a == 0x1A)
        b = func_002F57F0(b) + 0x85;
    return b;
}
