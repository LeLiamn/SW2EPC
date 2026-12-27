/*
 * fx_part_motion.c - battle officer restore from a save block, and the effect particle motion
 * steps (start velocity, forces, colour / alpha fades) of effect model parts.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Effect part fields used here (part = effect model + 0x20, def = its definition + 0x10):
 *   part +0x268 PS2 address of a key table? (+8 alpha keys, +0x10 colour step keys), +0x26C key
 *   index, +0x29C spread angle, +0x2AC flag byte (bit 1: def vectors are local to the matrix
 *   +0x320), +0x2B0 position, +0x2C0 velocity, +0x2D0 rotation, +0x2E0 spin, +0x2F0 colour
 *   (r, g, b, alpha in 0..1), +0x300 colour step, +0x310 origin, +0x320 4x4 matrix.
 *   Scratchpad 0x70000D68 / 0x70000D6C: time scale switch / time scale.
 */

#define SW2E_FILE_FX_PART_MOTION_C
#ifndef SW2E_PC
#pragma always_inline on            /* the vector helpers are inlined whatever their size */
#endif
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

static void func_001C2AF0(u8 *part, u8 *def, int mode);

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

#define TIME_SCALED (*(int *)PS2_PTR(0x70000D68) != 0)
#define TIME_SCALE (*(float *)PS2_PTR(0x70000D6C))

#define ZERO4 PS2_PTR(0x700000C0)               /* the scratchpad's zero vector */
#define UNIT PS2_PTR(0x70000000)                /* the scratchpad's unit matrix */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))

typedef struct {
    signed char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} Bits8;

/* The part's vectors are local to its matrix. */
#define PART_LOCAL(part) (((Bits8 *)((part) + 0x2AC))->b1)

/* An angle brought back into (-pi, pi]. */
#define WRAP_PI(a) (PI_F < (a) ? (a) - TWO_PI_F : -PI_F >= (a) ? TWO_PI_F + (a) : (a))

#define CLAMP01(v) f_max(0.0f, f_min(1.0f, v))

#define RANDOM() (((g_7000015C = g_7000015C * 0x41C64E6D + 0x3039) >> 16) & 0xFFFF)

/* Scatters the first `n` values of `v` by +- half of `range`'s. */
#define SCATTER(v, range, n)                                                    \
    {                                                                           \
        u32 i;                                                                  \
                                                                                \
        for (i = 0; i < n; i++) {                                               \
            float half = 0.5f * (range)[i];                                     \
                                                                                \
            (v)[i] = (v)[i] + half                                              \
                     - (range)[i] / 65535.0f * (float)(int)(RANDOM() % 0xFFFF); \
        }                                                                       \
    }

typedef struct {
    float x, z;
} __attribute__((aligned(8))) SavePoint;
typedef struct {
    u8 unknown_0[8];
    u32 def;                    /* +8 table record (PS2 address) */
    u8 unknown_C[8];
    int slot;                   /* +0x14 battle officer */
    u8 unknown_18[8];
    float yaw;                  /* +0x20 */
    u8 unknown_24[4];
    SavePoint home;             /* +0x28 */
    SavePoint at;               /* +0x30 */
    u8 way[8];                  /* +0x38 */
    u8 unknown_40[0x39];
    u8 side;                    /* +0x79 */
    u8 unknown_7A[6];
    u32 flags;                  /* +0x80 */
    u32 state;                  /* +0x84 */
} SaveRecord;
typedef struct {
    u8 unknown_0[8];
    u8 skin;                    /* +8 */
    u8 unknown_9[0x1F];
    u32 flags;                  /* +0x28 */
} SaveDef;
typedef struct { signed char f0 : 1, f1 : 7; } SBits8;
extern SaveRecord g_00693970[];
extern u8 g_00574DE0[][0x630];
extern u32 g_005BA6A0[];
/* A battle officer (0xC0 bytes, the fields used here). */
typedef struct {
    u8 unknown_0[8];
    u32 host;                   /* +8 (PS2 address) */
    u8 unknown_C[8];
    u32 unit;                   /* +0x14 (PS2 address) */
    u8 unknown_18[0x18];
    SavePoint at;               /* +0x30 */
    u8 unknown_38[0x80];
    u32 flags;                  /* +0xB8 */
    u32 state;                  /* +0xBC */
} SaveUnit;
#define GAME(o) ((u32 *)((u8 *)g_00693970 + (o)))
#define GAME_AT(k, o) (*(u32 *)((u8 *)&((u32 *)g_00693970)[k] + (o)))

/* The game state object's part behind the battle officers. */
typedef struct {
    u8 unknown_0[0x16C10];
    u32 pick[6];                /* the records that can be picked (PS2 addresses) */
    u32 picks;                  /* their count */
} SaveGame;
extern SaveGame g_00693970_t;

/* Sets the appearance of a changed table record. */
static inline void def_skin(SaveDef *d, u32 v)
{
    if (d->flags & 0x80000000)
        d->skin = v;
}

/* Side `k`'s leading reinforcement: none, then `b`. */
static inline void leader_free(int k)
{
    u32 *l = &GAME_AT(k, 0x16C2C);

    if (*l ? 1 : 0) {
        ((SaveUnit *)PS2_PTR(*l))->flags &= 0xFFF9FFFF;
        ((SaveUnit *)PS2_PTR(*l))->state &= 0xFEFFFFFF;
        *l = 0;
    }
}

static inline void leader_set(int k, SaveUnit *b)
{
    leader_free(k);
    b->flags |= k == 0 ? 0x20000 : 0x40000;
    GAME_AT(k, 0x16C2C) = PS2_ADDR(b);
}

/* Player `k`'s table record. */
static inline SaveDef *def_of(int k)
{
    return (SaveDef *)PS2_PTR(g_005BA6A0[0] + (k + 0x24E) * 0x2C);
}

/* Player `k`'s unit. */
static inline u8 *player_unit(int k)
{
    return g_00574DE0[k];
}

/* An angle brought back into (-pi, pi]. */
static inline float yaw_wrap(float a)
{
    return PI_F < a ? a - TWO_PI_F : -PI_F >= a ? TWO_PI_F + a : a;
}

#define HOST_SET(b, h) \
    do { \
        u32 h_ = (h); \
        if (b->host != h_) \
            b->state &= ~2; \
        b->host = h_; \
    } while (0)

static inline void unit_turn(u8 *u, float yaw, int f)
{
    *(float *)(u + 0x238) = yaw;
    ((SBits8 *)(u + 0x27C))->f0 = f;
    *(float *)(u + 0x54) = yaw;
}

/* 0x001BB7F0, 0x6A8 bytes, matching. Restores the battle officers from the save block: the four counters, the
 * records that can be picked (g_006AA598 of six), the two players' reinforcements (0x2C bytes
 * each: the unit is made again by func_001B9430 at its place, then taken by the player's
 * bodyguards or kept as the side's leading one), the timers and difficulty words, the officer
 * under player control, put back where he was, and the base state. With `skip` set only the
 * plain words are read. */
void func_001BB7F0(int skip)
{
    int id, owned, with_unit, unused;
    SavePoint cell;
    SaveRecord rec;
    float pos[4], rot[4];
    u8 *cur;
    u32 k;

#ifdef SW2E_PC
    for (k = 0; k < sizeof rec; k++)
        ((u8 *)&rec)[k] = 0;        /* (left as it was in the original) */
#endif
    cur = func_001D5B40((u8 *)PS2_PTR(func_002EFB00(2)));
    func_00338F50();
    cur = (u8 *)PS2_PTR(func_001829E0(func_00181F20(PS2_ADDR(cur))));
    func_00118AC0(GAME(0x16C00), cur, 4);
    func_00118AC0(GAME(0x16C04), cur + 4, 4);
    func_00118AC0(GAME(0x16C08), cur + 8, 4);
    func_00118AC0(GAME(0x16C0C), cur + 0xC, 4);
    cur += 0x10;
    for (k = 0; k < g_00693970_t.picks; k++) {
        func_00118AC0((u32 *)&id, cur, 4);
        cur += 4;
        g_00693970_t.pick[k] = PS2_ADDR(&g_00693970[id]);
    }
    for (; k < 6; k++)
        cur += 4;
    func_00118AC0(GAME(0x16C28), cur, 4);
    cur += 4;
    for (k = 0; k < 2; k++) {
        func_00118AC0((u32 *)&id, cur, 4);
        if (id != -1) {
            func_00118AC0((u32 *)&with_unit, cur + 4, 4);
            func_00118AC0((u32 *)&owned, cur + 8, 4);
            func_00118AC0((u32 *)pos, cur + 0xC, 0x10);
            func_00118AC0((u32 *)rot, cur + 0x1C, 0x10);
            cur += 0x2C;
            if (skip == 0) {
                SaveDef *d;
                SaveUnit *b;

                func_00191200((float *)&cell, pos);
                rec.home = cell;
                rec.at = cell;
                rec.yaw = yaw_wrap(rot[1]);
                rec.side = 0;
                rec.state = 0;
                rec.flags = 0;
                d = def_of(k);
                d->flags |= 0x80000000;
                if ((u32)id >= 0x23C && (u32)id < 0x24C)
                    def_skin(d, (u8)(id - 0x23C));
                else if ((u32)id >= 0x1B3 && (u32)id < 0x1B7)
                    def_skin(d, (u8)(id - 0x1A3));
                d->flags &= 0x7FFFFFFF;
                rec.def = PS2_ADDR(d);
                b = (SaveUnit *)func_001B9430((u8 *)&rec, 0);
                b->at = (rec.flags & 0x20000) ? rec.at : rec.home;
                if (with_unit != 0)
                    func_0016BD80(player_unit(k), PS2_PTR(b->unit), 1);
                else
                    leader_set(k, b);
                if (owned != 0) {
                    b->state |= 0x1000000;
                    HOST_SET(b, PS2_ADDR((u8 *)g_00693970 + k * 0xC0 + 0x100C0));
                }
            }
        } else {
            cur += 0x2C;
        }
    }
    func_00118AC0(GAME(0x16C34), cur, 0xC);
    func_00118AC0(GAME(0x16C40), cur + 0xC, 0xC);
    func_00118AC0(GAME(0x16C4C), cur + 0x18, 0xC);
    func_00118AC0(GAME(0x16C58), cur + 0x24, 8);
    func_00118AC0(GAME(0x16C60), cur + 0x2C, 8);
    if (skip == 0) {
        func_00118AC0((u32 *)&id, cur + 0x34, 4);
        if (id != -1) {
            SaveRecord *o = &g_00693970[id];
            SaveUnit *b;

            func_001BAF20((u8 *)o);
            b = (SaveUnit *)((u8 *)g_00693970 + o->slot * 0xC0 + 0x100C0);
            func_00118AC0((u32 *)pos, cur + 0x38, 0x10);
            func_00118AC0((u32 *)rot, cur + 0x48, 0x10);
            cur += 0x58;
            if (o->state & 0x40000) {
                func_002D7C60((u8 *)b, pos, rot[1]);
                func_002071F0((u8 *)b, pos);
            } else {
                u8 *u = (u8 *)PS2_PTR(b->unit);

                func_001660C0(u, pos);
                unit_turn(u, rot[1], 0);
                func_00207260((u8 *)b, o->way);
            }
            func_00191200((float *)&cell, pos);
            b->at = cell;
            o->home = cell;
            o->at = cell;
            b->state &= 0xFFEFFFF5;
            b->state |= 4;
        } else {
            cur += 0x58;
        }
        for (k = 0; k < 0x1AD; k++)
            func_001F1A30((u8 *)&g_00693970[k]);
    } else {
        cur += 0x58;
    }
    func_00118AC0(GAME(0x16C80), cur, 4);
    func_00118AC0(GAME(0x16CB4), func_0034B840(cur + 4), 4);
}

typedef struct { u8 pad0[0x10]; ps2ptr steps; } FxKeys;    /* +0x10: a colour step for each part */

static inline float clamp01(float v)
{
    return 0.0f > (1.0f > v ? v : 1.0f) ? 0.0f : 1.0f > v ? v : 1.0f;
}

/* 0x001C1900, 0x824 bytes. Gives a new effect part its start motion. `how` bits 0xF000: a
 * random push (+-250 on two or three axes; 0x2000 x/z, 0x4000 x/y, 0x8000 x/y around y -250)
 * normalised to the speed src +0x20 and added to the position; else bits 0x30000: a push of
 * src +0x20 along -y (0x10000: along z) turned about Z (0x10000: about Y) by an angle picked
 * from src +0x28..+0x2C in src +0x1C steps (step `pick` with 0x100000, else random), kept in
 * +0x29C; else `jitter` bit 4 scatters the position by def +0x80. Then with `src`: `jitter`
 * 0x2000 turns the position about src +0x30 by the angles src +0x40, and `how` 0x2C0000 keeps
 * src +0x30 as origin +0x310. `jitter` bits 8 / 0x40 / 0x80 / 0x400 / 0x800 scatter the
 * velocity, rotation, spin, colour and colour step by def +0x90 / +0xD0 / +0xE0 / +0x120 /
 * +0x130. */
void func_001C1900(u8 *part, u8 *def, u8 *src, u32 how, u32 jitter_bits, int pick)
{
    float base[4], range[4], d[4], m[4][4];

    if (how & 0xF000) {
        float k;

        if (how & 0x2000) {
            base[0] = 0.0f;
            base[1] = 0.0f;
            base[2] = 0.0f;
            base[3] = 0.0f;
            range[0] = 500.0f;
            range[1] = 0.0f;
            range[2] = 500.0f;
            range[3] = 0.0f;
        } else if (how & 0x4000) {
            base[0] = 0.0f;
            base[1] = 0.0f;
            base[2] = 0.0f;
            base[3] = 0.0f;
            range[0] = 500.0f;
            range[1] = 500.0f;
            range[2] = 0.0f;
            range[3] = 0.0f;
        } else if (how & 0x8000) {
            base[0] = 0.0f;
            base[1] = -250.0f;
            base[2] = 0.0f;
            base[3] = 0.0f;
            range[0] = 500.0f;
            range[1] = 500.0f;
            range[2] = 0.0f;
            range[3] = 0.0f;
        } else {
            base[0] = 0.0f;
            base[1] = 0.0f;
            base[2] = 0.0f;
            base[3] = 0.0f;
            range[0] = 500.0f;
            range[1] = 500.0f;
            range[2] = 500.0f;
            range[3] = 0.0f;
        }
        SCATTER(base, range, 3);
        k = *(float *)(src + 0x20) / SW2E_NZ(v_dist(base, ZERO4));
        v4_scale(base, base, k);
        v4_add(part + 0x2B0, part + 0x2B0, base);
    } else if (how & 0x30000) {
        float step;
        u32 n;

        if (how & 0x10000) {
            base[0] = 0.0f;
            base[1] = 0.0f;
            base[2] = *(float *)(src + 0x20);
            base[3] = 0.0f;
        } else {
            base[0] = 0.0f;
            base[1] = -1.0f * *(float *)(src + 0x20);
            base[2] = 0.0f;
            base[3] = 0.0f;
        }
        n = *(u32 *)(src + 0x1C);
        step = (*(float *)(src + 0x2C) - *(float *)(src + 0x28)) / (float)(int)n;
        if (!(how & 0x100000)) {
            if (n != 0)
                pick = RANDOM() % n;
            else
                pick = 0;
        }
        *(float *)(part + 0x29C) = *(float *)(src + 0x28) + step * (float)pick;
        if (how & 0x10000)
            m4_turn_y(m, UNIT, *(float *)(part + 0x29C));
        else
            m4_turn_z(m, UNIT, *(float *)(part + 0x29C));
        m4_apply(base, m, base);
        v4_add(part + 0x2B0, part + 0x2B0, base);
    } else if (jitter_bits & 4) {
        SCATTER((float *)(part + 0x2B0), (float *)(def + 0x80), 3);
    }

    if (src != 0) {
        if (jitter_bits & 0x2000) {
            v4_sub(d, part + 0x2B0, src + 0x30);
            m4_rot(m, src + 0x40);
            m4_apply(d, m, d);
            v4_add(part + 0x2B0, d, src + 0x30);
        }
        if (how & 0x2C0000)
            v4_copy(part + 0x310, src + 0x30);
    }

    if (jitter_bits & 0xCC8) {
        if (jitter_bits & 8)
            SCATTER((float *)(part + 0x2C0), (float *)(def + 0x90), 3);
        if (jitter_bits & 0x40)
            SCATTER((float *)(part + 0x2D0), (float *)(def + 0xD0), 3);
        if (jitter_bits & 0x80)
            SCATTER((float *)(part + 0x2E0), (float *)(def + 0xE0), 3);
        if (jitter_bits & 0x400)
            SCATTER((float *)(part + 0x2F0), (float *)(def + 0x120), 4);
        if (jitter_bits & 0x800)
            SCATTER((float *)(part + 0x300), (float *)(def + 0x130), 4);
    }
}

/* 0x001C2130, 0x140 bytes, matching. Forces on an effect part's velocity (unscaled time): bit 8 adds
 * the constant def +0x20, bit 0x20 pulls towards the point def +0x40 at speed def +0; bits
 * 0x100 / 0x400 swirl around def +0x70 / +0x90 (func_001C2AF0). */
void func_001C2130(u8 *part, u8 *def, u32 flags)
{
    if (flags & 8)
        v4_add(part + 0x2C0, part + 0x2C0, def + 0x20);
    if (flags & 0x20) {
        float d[4], v[4], k;

        v4_sub(d, def + 0x40, part + 0x2B0);
        k = *(float *)def / SW2E_NZ(v_dist(d, ZERO4));
        v4_scale(v, d, k);
        v4_add(part + 0x2C0, part + 0x2C0, v);
    }
    if (flags & 0x100)
        func_001C2AF0(part, def, 0x100);
    if (flags & 0x400)
        func_001C2AF0(part, def, 0x400);
}

/* 0x001C2270, 0x2CC bytes, matching. Moves an effect part one frame (unscaled time): velocity += def
 * +0x70 (bit 2), position += velocity (bits 0x100B), spin += def +0xC0 (0x20), position +=
 * `push` when given, rotation += spin wrapped to -pi..pi (0xB0), colour step += the part's key
 * table entry or def +0x110 (0x200), colour += step clamped to 0..1 (0xB00). Returns 1. */
int func_001C2270(u8 *part, u8 *def, u32 flags, float *push)
{
    float *pos = (float *)(part + 0x2B0);
    float *vel = (float *)(part + 0x2C0);
    float *rot = (float *)(part + 0x2D0);
    float *spin = (float *)(part + 0x2E0);
    float *col = (float *)(part + 0x2F0);
    float *step = (float *)(part + 0x300);
    float t[4];

    if (flags & 2)
        v4_add(vel, vel, def + 0x70);
    if (flags & 0x100B)
        v4_add(pos, pos, vel);
    if (flags & 0x20)
        v4_add(spin, spin, def + 0xC0);
    if (push != 0)
        v4_add(pos, pos, push);
    if (flags & 0xB0) {
        v4_add(t, rot, part + 0x2E0);
        rot[0] = WRAP_PI(t[0]);
        rot[1] = WRAP_PI(t[1]);
        rot[2] = WRAP_PI(t[2]);
    }
    if (flags & 0x200) {
        FxKeys *keys = (FxKeys *)PS2_PTR(*(u32 *)(part + 0x268));
        volatile u32 *steps;

        if (keys != 0 && *(steps = &keys->steps) != 0)
            v4_add(step, step, PS2_PTR(*steps + *(int *)(part + 0x26C) * 0x10));
        else
            v4_add(step, step, def + 0x110);
    }
    if (flags & 0xB00) {
        v4_add(t, col, step);
        col[0] = CLAMP01(t[0]);
        col[1] = CLAMP01(t[1]);
        col[2] = CLAMP01(t[2]);
        col[3] = CLAMP01(t[3]);
    }
    return 1;
}

/* 0x001C28E0, 0x210 bytes, matching. More forces on an effect part's velocity (unscaled time): bit 0x10
 * adds def +0x30, bit 0x40 pulls towards def +0x50 at speed def +4 (both through the part
 * matrix +0x320 when flag bit 1 of +0x2AC is set); bits 0x200 / 0x800 swirl around def +0x80 /
 * +0xA0 (func_001C2AF0). */
void func_001C28E0(u8 *part, u8 *def, u32 flags)
{
    float d[4], push[4], v[4], k;

    if (flags & 0x10) {
        if (!PART_LOCAL(part)) {
            v4_add(part + 0x2C0, part + 0x2C0, def + 0x30);
        } else {
            m4_apply(v, part + 0x320, def + 0x30);
            v4_add(part + 0x2C0, part + 0x2C0, v);
        }
    }
    if (flags & 0x40) {
        if (!PART_LOCAL(part)) {
            v4_sub(d, def + 0x50, part + 0x2B0);
        } else {
            m4_apply(v, part + 0x320, def + 0x50);
            v4_sub(d, v, part + 0x2B0);
        }
        k = *(float *)(def + 4) / SW2E_NZ(v_dist(d, ZERO4));
        v4_scale(push, d, k);
        v4_add(part + 0x2C0, part + 0x2C0, push);
    }
    if (flags & 0x200)
        func_001C2AF0(part, def, 0x200);
    if (flags & 0x800)
        func_001C2AF0(part, def, 0x800);
}

/* 0x001C2AF0, 0x234 bytes, matching. A swirl force on an effect part's velocity: around the centre def
 * +0x70 / +0x90 / +0x80 / +0xA0 (mode 0x100 / 0x400 / 0x200 / other; through the part matrix
 * +0x320 when flag bit 1 of +0x2AC is set) about the axis z (0x100, 0x200) or y, with the
 * strength def +0xC / +0x14 / +0x10 / +0x18 (times the scratchpad time scale when on): the
 * tangent built from cross products, normalised to the strength. */
static void func_001C2AF0(u8 *part, u8 *def, int mode)
{
    float side[4], axis[4], d[4], back[4], r[4], push[4], local[4];
    float k = TIME_SCALED ? TIME_SCALE : 1.0f;
    float *centre;

    if (mode == 0x100) {
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[2] = 1.0f;
        axis[3] = 0.0f;
        k *= *(float *)(def + 0xC);
        centre = (float *)(def + 0x70);
    } else if (mode == 0x400) {
        axis[0] = 0.0f;
        axis[1] = 1.0f;
        axis[2] = 0.0f;
        axis[3] = 0.0f;
        k *= *(float *)(def + 0x14);
        centre = (float *)(def + 0x90);
    } else if (mode == 0x200) {
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[2] = 1.0f;
        axis[3] = 0.0f;
        k *= *(float *)(def + 0x10);
        centre = (float *)(def + 0x80);
    } else {
        axis[0] = 0.0f;
        axis[1] = 1.0f;
        axis[2] = 0.0f;
        axis[3] = 0.0f;
        k *= *(float *)(def + 0x18);
        centre = (float *)(def + 0xA0);
    }
    if (PART_LOCAL(part)) {
        m4_apply(local, part + 0x320, centre);
        centre = local;
    }
    v4_sub(d, centre, part + 0x2B0);
    v4_cross(side, axis, d);
    d[1] = 0.0f;
    v4_cross(axis, d, side);
    v4_sub(back, part + 0x2B0, centre);
    v4_cross(r, back, axis);
    k = k / SW2E_NZ(v_dist(r, ZERO4));
    v4_scale(push, r, k);
    v4_add(part + 0x2C0, part + 0x2C0, push);
}

/* 0x001C2D30, 0x51C bytes, matching. func_001C2270 with every step times the scratchpad time scale
 * (0x70000D6C). Bit 0x200 adds the colour step twice as the original does: the key table entry
 * scaled twice, or def +0x110 unscaled then scaled. Returns 1. */
int func_001C2D30(u8 *part, u8 *def, u32 flags, float *push)
{
    float *pos = (float *)(part + 0x2B0);
    float *vel = (float *)(part + 0x2C0);
    float *rot = (float *)(part + 0x2D0);
    float *spin = (float *)(part + 0x2E0);
    float *step = (float *)(part + 0x300);
    float r[4], t[4], k;

    if (flags & 2) {
        k = TIME_SCALE;
        v4_scale(t, def + 0x70, k);
        v4_add(vel, vel, t);
    }
    if (flags & 0x100B) {
        k = TIME_SCALE;
        v4_scale(t, vel, k);
        v4_add(pos, pos, t);
    }
    if (flags & 0x20) {
        k = TIME_SCALE;
        v4_scale(t, def + 0xC0, k);
        v4_add(spin, spin, t);
    }
    if (push != 0)
        v4_add(pos, pos, push);
    if (flags & 0xB0) {
        k = TIME_SCALE;
        v4_scale(t, spin, k);
        v4_add(r, rot, t);
        rot[0] = WRAP_PI(r[0]);
        rot[1] = WRAP_PI(r[1]);
        rot[2] = WRAP_PI(r[2]);
    }
    if (flags & 0x200) {
        FxKeys *keys = (FxKeys *)PS2_PTR(*(u32 *)(part + 0x268));
        volatile u32 *steps;

        if (keys != 0 && *(steps = &keys->steps) != 0) {
            float *src = (float *)PS2_PTR(*steps + *(int *)(part + 0x26C) * 0x10);

            k = TIME_SCALE;
            v4_scale(t, src, k);
            v4_add(step, step, t);
        } else {
            k = TIME_SCALE;
            v4_scale(t, def + 0x110, k);
            v4_add(step, step, def + 0x110);
        }
    }
    if (flags & 0x200)
        v4_add(step, step, t);
    if (flags & 0xB00) {
        k = TIME_SCALE;
        v4_scale(t, step, k);
        *(float *)(part + 0x2F0) = clamp01(*(float *)(part + 0x2F0) + t[0]);
        *(float *)(part + 0x2F4) = clamp01(*(float *)(part + 0x2F4) + t[1]);
        *(float *)(part + 0x2F8) = clamp01(*(float *)(part + 0x2F8) + t[2]);
        *(float *)(part + 0x2FC) = clamp01(*(float *)(part + 0x2FC) + t[3]);
    }
    return 1;
}

/* 0x001C3250, 0x234 bytes, matching. func_001C28E0 with the forces times the scratchpad time scale. */
void func_001C3250(u8 *part, u8 *def, u32 flags)
{
    float d[4], push[4], v[4], t[4], k;

    if (flags & 0x10) {
        if (!PART_LOCAL(part)) {
            k = TIME_SCALE;
            v4_scale(t, def + 0x30, k);
            v4_add(part + 0x2C0, part + 0x2C0, t);
        } else {
            m4_apply(v, part + 0x320, def + 0x30);
            k = TIME_SCALE;
            v4_scale(t, v, k);
            v4_add(part + 0x2C0, part + 0x2C0, t);
        }
    }
    if (flags & 0x40) {
        float ts;

        if (!PART_LOCAL(part)) {
            v4_sub(d, def + 0x50, part + 0x2B0);
        } else {
            m4_apply(v, part + 0x320, def + 0x50);
            v4_sub(d, v, part + 0x2B0);
        }
        k = SW2E_NZ(v_dist(d, ZERO4));
        ts = TIME_SCALE;
        k = *(float *)(def + 4) * ts / k;
        v4_scale(push, d, k);
        v4_add(part + 0x2C0, part + 0x2C0, push);
    }
    if (flags & 0x200)
        func_001C2AF0(part, def, 0x200);
    if (flags & 0x800)
        func_001C2AF0(part, def, 0x800);
}
