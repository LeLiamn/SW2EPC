/*
 * effect_parts.c - effect parts (effect.c, 0x001C15E0-0x001C755C): sprite and model part set-up,
 * their start velocity, forces and colour / alpha fades, their per-frame motion (swings, swirls, ground following), the parts' matrices and the effects'
 * distance tests against the players.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Effect runners (0x350 bytes, see effect.c): +0 / +4 the sprite part list (head, tail; parts link
 * through +0x10 / +0x14), +8 / +0xC the model part list (parts link through +0x14 / +0x18), +0x34
 * the flags, +0x60 + buffer * 0x50 the runner's matrix for this frame's buffer.
 */

#define SW2E_FILE_EFFECT_PARTS_C
#ifndef SW2E_PC
#pragma always_inline on            /* the vector helpers are inlined whatever their size */
#endif
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#define func_001C5040 func_001C5040_int   /* (defined below, with pointers) */
#include "sw2e_protos.h"
#undef func_001C5040

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define W32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define FP(o, off) ((float *)((u8 *)(o) + (off)))

#define g_70000150 (*(int *)PS2_PTR(0x70000150))    /* (scratchpad) the frame's buffer (0 / 1) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))    /* (scratchpad) the random seed */
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))    /* (scratchpad) the effect layer being drawn */
#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))    /* (scratchpad) time scale on */
#define g_70000D6C (*(float *)PS2_PTR(0x70000D6C))  /* (scratchpad) the effects' time scale */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

typedef struct {
    signed char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} Bits8;

typedef struct {                         /* the body of a sprite or model part */
    u8 pad0[0x268];
    ps2ptr shared;                       /* 0x268 the shared effect */
    u32 index;                           /* 0x26C */
    u32 look;                            /* 0x270 flags */
    u32 trail;                           /* 0x274 flags */
    u32 how;                             /* 0x278 flags */
    u32 texture;                         /* 0x27C */
    u8 pad280[0x10];
    float w, h;                          /* 0x290 */
    u8 pad298[8];
    float fade;                          /* 0x2A0 */
    u32 sound;                           /* 0x2A4 */
    u8 pad2A8[4];
    Bits8 bits;                          /* 0x2AC */
    u8 pad2AD[3];
    float pos[4];                        /* 0x2B0 */
    float dir[4];                        /* 0x2C0 */
    float rot[4];                        /* 0x2D0 */
    u8 pad2E0[0x1C];
    float alpha;                         /* 0x2FC */
    u8 pad300[0x20];
    float matrix[4][4];                  /* 0x320 */
} FxBody;

#define UNIT ((float *)PS2_PTR(0x70000000))         /* (scratchpad) the unit matrix */
#define ZERO4 ((float *)PS2_PTR(0x700000C0))        /* (scratchpad) the zero vector */
#define UP4 g_00424D00                              /* a fixed axis (up?) */
extern float g_00424D00[], g_00408530[], g_00408590[][3][4], g_004084F0[];
extern u8 g_00408570[];
#define P1_POS g_00574E20                           /* player 1's unit position */
#define P2_POS g_00575450                           /* player 2's unit position */
extern float g_00574E20[4], g_00575450[4];

typedef struct {                         /* an effect runner */
    ps2ptr sprite_head, sprite_tail;     /* 0x00 */
    ps2ptr model_head, model_tail;       /* 0x08 */
    u8 pad10[0x24];
    u32 flags;                           /* 0x34 */
    u8 pad38[0x28];
    struct { float m[16]; u8 pad[0x10]; } turn[2];   /* 0x60 its matrix, one for each frame buffer */
} FxRunner;

typedef struct {                         /* a sprite part */
    float time, a, b;                    /* 0x00 */
    ps2ptr def;                          /* 0x0C its description */
    ps2ptr prev, next;                   /* 0x10 */
    u8 pad18[8];
    FxBody body;                         /* 0x20 */
} FxSprite;

typedef struct {                         /* a model part */
    float time, a, b, step;              /* 0x00 */
    ps2ptr def;                          /* 0x10 its description */
    ps2ptr prev, next;                   /* 0x14 */
    u8 pad1C[8];
    float end;                           /* 0x24 the swing's width */
    u8 pad28[8];
    FxBody body;                         /* 0x30 */
} FxModel;

typedef struct { u8 pad0[0x14]; ps2ptr textures, looks, hows; } FxShared;   /* tables for each part */

/* A part's value: from the shared effect's table when it has one, else `def`. */
#define SET_VALUE(out, s, table, k, def)                        \
    if ((s) != 0 && (s)->table != 0)                            \
        out = ((u32 *)PS2_PTR((s)->table))[k];                  \
    else                                                        \
        out = def

/* A texture of kinds 13-16 needs its bank loaded, else texture 0 is used. */
#define CHECK_TEXTURE(t)                                        \
    {                                                           \
        u8 kind = g_00426070[t];                                \
                                                                \
        if (kind != 0x11) {                                     \
            int ok = 0;                                         \
                                                                \
            if (kind >= 13 && kind < 0x11)                      \
                ok = g_0072C82C[kind];                          \
            if (ok == 0)                                        \
                t = 0;                                          \
        }                                                       \
    }
extern u8 g_00426000[], g_00426070[];
extern int g_0072C82C[];

float sqrtf(float x), fabsf(float x);
float vu0_sin(float a);                  /* VU0 micro subroutine 0x00 */
float vu0_cos(float a);                  /* VU0 micro subroutine 0x10 */
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */
void vu0_rot_x(float m[4][4], float a);                          /* stand-in for VU0 micro 0x60 */
float func_00136AB0(float x);            /* cosf */

/* This file's functions used before their definition. */
static int func_001C4050(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow);
static int func_001C4200(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow);
extern u8 g_00425EB0[];                  /* factors of the four corners */
static void func_001C53F0(u8 *q, u8 *out, int flags);
static void func_001C5C70(float param_1, u8 *param_2, u8 *param_3, int param_4);
static void func_001C5D40(u8 *param_2, int param_3, float param_1);
void func_001C5040(u8 *runner, u8 *body);
void func_001C5230(u8 *q);
static void func_001C5E20(u8 *o, u8 *q);
static void func_001C43A0(u8 *q, u32 flags);
static void func_001C45E0(u8 *q, u32 flags);

/* Copies four words. */
static void copy4(void *d, const void *s)
{
    int i;

    for (i = 0; i < 4; i++)
        ((u32 *)d)[i] = ((const u32 *)s)[i];
}

#ifndef SW2E_PC
/* The absolute value (inline assembly in the original). */
static inline float f_abs(float a)
{
    float r;

    asm {
        .set noreorder
        abs.s r, a
        .set reorder
    }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif

static void func_001C2AF0(u8 *part, u8 *def, int mode);

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f
#define TIME_SCALED (g_70000D68 != 0)
#define TIME_SCALE g_70000D6C

/* The part's vectors are local to its matrix. */
#define PART_LOCAL(part) (((Bits8 *)((part) + 0x2AC))->b1)

/* An angle brought back into (-pi, pi]. */
#define WRAP_PI(a) (PI_F < (a) ? (a) - TWO_PI_F : -PI_F >= (a) ? TWO_PI_F + (a) : (a))

#define CLAMP01(v) f_max(0.0f, f_min(1.0f, v))

/* `mid`, at random up to half of `range` away. */
static inline float random_near(float mid, float range)
{
    float half = 0.5f * range;
    int n = RANDOM() % 0xFFFF;
    float t = range / 65535.0f * (float)n;

    return mid + half - t;
}

/* Scatters the first `n` values of `v` by +- half of `range`'s. (All in the loop's step: with a
 * loop body the compiler aligns the test that ends it, the original does not.) */
#define SCATTER(v, range, n)                                                               \
    {                                                                                      \
        u32 i;                                                                             \
                                                                                           \
        for (i = 0; i < n; (v)[i] = random_near((v)[i], (range)[i]), i++)                  \
            ;                                                                              \
    }

typedef struct {                         /* a sprite part's body (see effect_parts.c) */
    u8 pad0[0x268];
    ps2ptr shared;                       /* 0x268 the shared effect */
    u32 index;                           /* 0x26C */
    u8 pad270[0x10];
    float w0, h0, step_w, step_h;        /* 0x280 start size and its change */
    float w, h;                          /* 0x290 */
    float frame;                         /* 0x298 */
} FxSize;

typedef struct {                         /* a part's description */
    u32 pad0, rows, columns;             /* +4 / +8 its texture's frames */
    u8 padC[0x1C];
    float step_w, step_h;                /* 0x28 */
    u8 pad30[8];
    float w, h;                          /* 0x38 */
    float range_w, range_h;              /* 0x40 */
} FxSizeDef;

/* A random value around `mid`, `range` wide. */
static inline float around(float mid, float range)
{
    return mid + 0.5f * range - range / 65535.0f * (float)(int)(RANDOM() % 0xFFFF);
}

/* 0x001C15E0, 0x224 bytes, matching. A sprite part's size from its description `d` (+0x38 / +0x3C the
 * size, +0x40 / +0x44 random ranges; flag 0x40 keeps the proportions) and its first frame
 * (flag 0x20: a random one of +8 x +4). */
static void func_001C15E0(u8 *p, u8 *d, u32 flags)
{
    FxSize *o = (FxSize *)p;
    FxSizeDef *e = (FxSizeDef *)d;

    if (e->range_w > 0.0f || e->range_h > 0.0f) {
        if (flags & 0x40) {
            float k, h;

            o->w = around(e->w, e->range_w);
            k = (o->w - e->w) / e->w;
            h = e->h;
            o->h = h + k * h;
        } else {
            o->w = around(e->w, e->range_w);
            o->h = around(e->h, e->range_h);
        }
    } else {
        o->w = e->w;
        o->h = e->h;
    }
    if (flags & 0x20) {
        u32 n = e->columns * e->rows;

        o->frame = (float)(int)(n != 0 ? RANDOM() % n : 0);
    } else {
        o->frame = 0.0f;
    }
    o->w0 = o->w;
    o->h0 = o->h;
    o->step_w = e->step_w;
    o->step_h = e->step_h;
}

typedef struct { u8 pad0[8]; ps2ptr start, end; } FxColours;   /* +8: the two colour tables */

/* 0x001C1810, 0xE8 bytes, matching. A part's colours and motion from description `d`: four vectors, and
 * two more from the part's colour set (+0x268, entry +0x26C) or the description. */
static void func_001C1810(u8 *p, u8 *d)
{
    FxColours *set;
    volatile ps2ptr *row;                /* (the original loads its value twice) */

    v4_copy(p + 0x2B0, d + 0x50);
    v4_copy(p + 0x2C0, d + 0x60);
    v4_copy(p + 0x2D0, d + 0xA0);
    v4_copy(p + 0x2E0, d + 0xB0);
    set = PS2_LOADP(FxColours *, p + 0x268);
    if (set != 0 && *(row = &set->start) != 0) {
        u8 *from = (u8 *)PS2_PTR(*row) + W32(p, 0x26C) * 0x10;

        v4_copy(p + 0x2F0, from);
    }
    else
        v4_copy(p + 0x2F0, d + 0xF0);
    set = PS2_LOADP(FxColours *, p + 0x268);
    if (set != 0 && *(row = &set->end) != 0) {
        u8 *from = (u8 *)PS2_PTR(*row) + W32(p, 0x26C) * 0x10;

        v4_copy(p + 0x300, from);
    }
    else
        v4_copy(p + 0x300, d + 0x100);
}

typedef struct { u8 pad0[0x10]; ps2ptr steps; } FxKeys;    /* +0x10: a colour step for each part */

static inline float clamp01(float v)
{
    return 0.0f > (1.0f > v ? v : 1.0f) ? 0.0f : 1.0f > v ? v : 1.0f;
}

/* 0x001C1900, 0x824 bytes, matching. Gives a new effect part its start motion. `how` bits 0xF000: a
 * random push (+-250 on two or three axes; 0x2000 x/z, 0x4000 x/y, 0x8000 x/y around y -250)
 * normalised to the speed src +0x20 and added to the position; else bits 0x30000: a push of
 * src +0x20 along -y (0x10000: along z) turned about Z (0x10000: about Y) by an angle picked
 * from src +0x28..+0x2C in src +0x1C steps (step `pick` with 0x100000, else random), kept in
 * +0x29C; else `jitter` bit 4 scatters the position by def +0x80. Then with `src`: `jitter`
 * 0x2000 turns the position about src +0x30 by the angles src +0x40, and `how` 0x2C0000 keeps
 * src +0x30 as origin +0x310. `jitter` bits 8 / 0x40 / 0x80 / 0x400 / 0x800 scatter the
 * velocity, rotation, spin, colour and colour step by def +0x90 / +0xD0 / +0xE0 / +0x120 /
 * +0x130. */
static void func_001C1900(u8 *part, u8 *def, u8 *src, u32 how, u32 jitter_bits, int pick)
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
static void func_001C2130(u8 *part, u8 *def, u32 flags)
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
static int func_001C2270(u8 *part, u8 *def, u32 flags, float *push)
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

/* 0x001C2540, 0x200 bytes, matching. An effect part's alpha +0x2FC over its life: the full alpha comes
 * from the key table (+8, entry +0xC) or def +0xFC. While the fade-in `*fade` is below 1 it
 * ramps by bit 0x400 / 0x800 / 0x1000 and the fade advances by def +0x18; else from life `t` >=
 * def +0x1C it fades out by bit 0x2000 (linear) / 0x4000 (square) / 0x8000, and `*time` (or a
 * copy of `t`) advances by def +0x20. Both rates follow the scratchpad time scale. */
static void func_001C2540(float t, u8 *part, u8 *def, float *fade, float *time, u32 flags)
{
    float full;
    float rate_in = F32(def, 0x18), rate_out = F32(def, 0x20);
    float f, life, a, b;
    int fading_in = 0;
    u8 *keys = (u8 *)PS2_PTR(W32(part, 0x268));

    if (W32(part, 0x268) != 0 && W32(keys, 8) != 0) {
        u32 at = W32(part, 0x26C) * 0x10;

        at += W32(keys, 8);
        full = F32(PS2_PTR(at), 0xC);
    }
    else
        full = F32(def, 0xFC);
#ifdef SW2E_PC
    f = 0.0f;
#endif
    if (fade != 0) {
        f = *fade;
        if (f < 1.0f)
            fading_in = 1;
    }
    if (time == 0) {
        life = t;
        time = &t;
    } else {
        life = *time;
    }
    if (g_70000D68 != 0) {
        rate_in *= g_70000D6C;
        rate_out *= g_70000D6C;
    }
    if (fading_in == 1) {
        if (flags & 0x400) {
            F32(part, 0x2FC) = f_min(full, full * f);
        } else if (flags & 0x800) {
            a = full * f;
            b = full - f_max(0.0f, full - a + f * a);
            b += a;
            F32(part, 0x2FC) = f_min(full, b);
        } else if (flags & 0x1000) {
            a = full * f;
            F32(part, 0x2FC) = f_min(full, a - (full - f_max(0.0f, full - a + f * a)));
        }
        *fade += rate_in;
    } else if (!(t < F32(def, 0x1C))) {
        if (flags & 0x2000) {
            F32(part, 0x2FC) = f_max(0.0f, full - full * life);
        } else if (flags & 0x4000) {
            F32(part, 0x2FC) = f_max(0.0f, full - life * (full * life));
        } else if (flags & 0x8000) {
            a = full * life;
            b = f_max(0.0f, full - a);
            F32(part, 0x2FC) = f_max(0.0f, b - (f_max(0.0f, full - life * a) - b));
        }
        *time += rate_out;
    }
}

/* 0x001C2740, 0x78 bytes, matching. */
static void func_001C2740(u8 *param_1, u8 *param_2)
{
  if (g_70000D68 != 0)
    *(float *)(param_1 + 0x298) = 0.0f + *(float *)(param_1 + 0x298) + *(float *)(param_2 + 0x24) * g_70000D6C;
  else
    *(float *)(param_1 + 0x298) = *(float *)(param_1 + 0x298) + *(float *)(param_2 + 0x24);
  if (!(*(float *)(param_1 + 0x298) <= (float)(*(int *)(param_2 + 8) * *(int *)(param_2 + 4) - 1)))
    *(u32 *)(param_1 + 0x298) = 0;
  return;
}

/* 0x001C27C0, 0x11C bytes, matching. */
#define F1(o) (*(float *)(param_1 + (o)))
#define F2(o) (*(float *)(param_2 + (o)))
static void func_001C27C0(u8 *param_1, u8 *param_2)
{
    if (g_70000D68 != 0) {
        F1(0x288) = F2(0x30) * g_70000D6C + F1(0x288);
        F1(0x28C) = F2(0x34) * g_70000D6C + F1(0x28C);
        { float m = F1(0x280) * F1(0x288); F1(0x290) = m * g_70000D6C + F1(0x290); }
        { float m = F1(0x284) * F1(0x28C); F1(0x294) = m * g_70000D6C + F1(0x294); }
    } else {
        F1(0x288) = F1(0x288) + F2(0x30);
        F1(0x28C) = F1(0x28C) + F2(0x34);
        F1(0x290) = F1(0x280) * F1(0x288) + F1(0x290);
        F1(0x294) = F1(0x284) * F1(0x28C) + F1(0x294);
    }
    if (F1(0x290) < 0.0f)
        F1(0x290) = 0.0f;
    if (F1(0x294) < 0.0f)
        F1(0x294) = 0.0f;
}
#undef F1
#undef F2

/* 0x001C28E0, 0x210 bytes, matching. More forces on an effect part's velocity (unscaled time): bit 0x10
 * adds def +0x30, bit 0x40 pulls towards def +0x50 at speed def +4 (both through the part
 * matrix +0x320 when flag bit 1 of +0x2AC is set); bits 0x200 / 0x800 swirl around def +0x80 /
 * +0xA0 (func_001C2AF0). */
static void func_001C28E0(u8 *part, u8 *def, u32 flags)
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
static int func_001C2D30(u8 *part, u8 *def, u32 flags, float *push)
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
static void func_001C3250(u8 *part, u8 *def, u32 flags)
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

static void func_001C3800(u8 *p, u8 *d);

/* 0x001C3490, 0x368 bytes, matching. Starts sprite part `k` of runner `r` from description `d` (values
 * from the shared effect's tables when it has them): a new part at the end of the sprite list,
 * its texture (+0x29C), sizes and flags, its motion set up (0x1C3800); with runner flag 0x10 its
 * position and direction are taken into the runner's matrix (kept at +0x340). Layers 13 / 14 get
 * a sound (+0x2C4). */
void func_001C3490(u8 *r, u8 *d, u32 k, u8 *shared)
{
    FxRunner *o = (FxRunner *)r;
    FxShared *s = (FxShared *)shared;
    FxSprite *p;
    FxBody *b;

    p = (FxSprite *)func_001CB590();
    if (p == 0)
        return;
    p->prev = 0;
    p->next = 0;
    if (o->sprite_tail != 0) {
        ((FxSprite *)PS2_PTR(o->sprite_tail))->next = PS2_ADDR(p);
        p->prev = o->sprite_tail;
    } else {
        o->sprite_head = PS2_ADDR(p);
    }
    o->sprite_tail = PS2_ADDR(p);
    b = &p->body;
    SET_VALUE(b->texture, s, textures, k, W32(d, 0x10));
    if (o->flags & 0x80)
        b->texture = g_00426000[b->texture];
    CHECK_TEXTURE(b->texture);
    SET_VALUE(b->look, s, looks, k, W32(d, 0));
    SET_VALUE(b->how, s, hows, k, W32(d, 4));
    b->trail = 0;
    b->bits.b0 = 0;
    p->def = PS2_ADDR(d);
    b->index = k;
    b->shared = PS2_ADDR(s);
    func_001C3800((u8 *)p, d);
    func_001C5040(r, (u8 *)&p->body);
    if (o->flags & 0x10) {
        float *m = o->turn[g_70000150].m;

        m4_apply(b->pos, m, b->pos);
        m = o->turn[g_70000150].m;
        m4_copy(b->matrix, m);
        v4_copy(b->matrix[3], UNIT + 12);                    /* its turn only */
        m4_apply(b->dir, b->matrix, b->dir);
        b->bits.b1 = 1;
    } else {
        b->bits.b1 = 0;
    }
    func_001C5230((u8 *)b);
    if (g_70000D60 == 0xE)
        b->sound = func_002A7F20(4, (u8 *)o->turn[g_70000150].m);
    else if (g_70000D60 == 0xD)
        b->sound = func_002A7F20(0x10, (u8 *)o->turn[g_70000150].m);
    else
        b->sound = 0x30;
}

/* 0x001C3800, 0x84 bytes, matching. Sets up sprite part `p` (description `d`, its block from +0x10): size
 * and first frame, colours and motion, start values; time 0, its step from the description
 * (+0x24; below 1 the part starts with +0x31C cleared), fade +0x2C0 full. */
static void func_001C3800(u8 *p, u8 *d)
{
    u8 *q = p + 0x20, *e = d + 0x10;

    func_001C15E0(q, e, W32(p, 0x290));
    func_001C1810(q, e);
    func_001C1900(q, e, 0, 0, W32(q, 0x278), 0);
    F32(p, 0) = 0.0f;
    F32(p, 8) = 0.0f;
    F32(p, 4) = F32(e, 0x14);
    if (F32(p, 4) < 1.0f)
        F32(q, 0x2FC) = 0.0f;
    F32(q, 0x2A0) = 1.0f;
}

/* 0x001C3890, 0x10C bytes, matching. Steps effect model `p`: its parts (+0x20) against the definition
 * (+0xC, +0x10) by the step mode +0x298 (func_001C2270, or func_001C2D30 while the scratchpad time
 * scale 0x70000D68 is on), the emission (func_001C2540) and the flags +0x290 (1: func_001C2740,
 * 2: func_001C27C0); the time +0 advances by the definition's rate (scaled); a sound (+0x2C4,
 * 0x30: none) follows the position `list`. */
void func_001C3890(float *p, int *list)
{
    u8 *part = (u8 *)p + 0x20;
    u8 *def = (u8 *)PS2_PTR(*(u32 *)((u8 *)p + 0xC)) + 0x10;
    u32 snd;

    if (g_70000D68 != 0)
        func_001C2D30(part, def, *(u32 *)(part + 0x278), 0);
    else
        func_001C2270(part, def, *(u32 *)(part + 0x278), 0);
    func_001C2540(p[0], part, def, p + 1, p + 2, *(u32 *)(part + 0x270));
    if ((*(u32 *)(part + 0x270) & 1) != 0)
        func_001C2740(part, def);
    if ((*(u32 *)(part + 0x270) & 2) != 0)
        func_001C27C0(part, def);
    if (g_70000D68 != 0)
        p[0] = p[0] + *(float *)(def + 0x10) * g_70000D6C;
    else
        p[0] = p[0] + *(float *)(def + 0x10);
    snd = *(u32 *)(part + 0x2A4);
    if (snd != 0x30)
        func_002A8090(snd, (const float *)list);
}

/* 0x001C3AB0, 0x598 bytes, matching. Starts model part `k` of runner `r` from description `d` (emission
 * `x`; values from the shared effect's tables, a PS2 address, when it has them): a new part at
 * the end of the model list, its texture, a random swing speed (+0x24, runner flags 0x800000 /
 * 0x400000), its motion and step (+0xC, random around +0x14 with flag 0x80 of +0x2A0); with
 * runner flag 0x10 its position follows the runner's matrix (flag 0x2000: only its x / z, on the
 * ground) and its direction the runner's turn. */
void func_001C3AB0(u8 *r, u8 *d, int x, int k, u32 shared_a)
{
    FxRunner *o = (FxRunner *)r;
    FxShared *s = (FxShared *)PS2_PTR(shared_a);
    u8 *e = d + 0x50, *e2 = d + 0x190;
    u32 rflags = o->flags, a = W32(d, 4), flags;
    FxBody *b;
    FxModel *p;
    u32 look;

    SET_VALUE(flags, s, hows, k, W32(d, 8));
    p = (FxModel *)func_001CB660();
    if (p == 0)
        return;
    p->prev = 0;
    p->next = 0;
    if (o->model_tail != 0) {
        ((FxModel *)PS2_PTR(o->model_tail))->next = PS2_ADDR(p);
        p->prev = o->model_tail;
    } else {
        o->model_head = PS2_ADDR(p);
    }
    o->model_tail = PS2_ADDR(p);
    b = &p->body;
    SET_VALUE(b->texture, s, textures, k, W32(d, 0x50));
    if (rflags & 0x80)
        b->texture = g_00426000[b->texture];
    CHECK_TEXTURE(b->texture);
    if (o->flags & 0x800000) {
        float hi = 3.2f, t = 9.765774e-05f * (float)(int)(RANDOM() % 0xFFFF);

        p->end = hi - t;
    } else if (o->flags & 0x400000) {
        float hi = 2.35f, t = 7.17174e-05f * (float)(int)(RANDOM() % 0xFFFF);

        p->end = hi - t;
    }
    SET_VALUE(look = b->look, s, looks, k, W32(d, 0));
    b->how = flags;
    b->trail = a;
    b->bits.b0 = 0;
    b->fade = 1.0f;
    p->def = PS2_ADDR(d);
    b->index = k;
    b->shared = PS2_ADDR(s);
    func_001C15E0((u8 *)b, e, look);
    func_001C1810((u8 *)b, e);
    func_001C1900((u8 *)b, e, d, a, flags, x);

    p->time = 0.0f;
    p->a = F32(e, 0x14);
    p->b = 0.0f;
    if (look & 0x80) {
        p->step = random_near(F32(d, 0x14), F32(d, 0x18));
    } else {
        p->step = F32(d, 0x14);
        if (p->a < 1.0f && (look & 0x1C00))
            b->alpha = 0.0f;
    }
    if (flags & 0x1000)
        func_001C2130((u8 *)b, e2, a);
    if (rflags & 0x10) {
        float *m;

        if (rflags & 0x2000) {
            b->pos[0] += o->turn[g_70000150].m[12];
            b->pos[2] += o->turn[g_70000150].m[14];
            b->pos[1] += func_001F2B70((u8 *)b->pos);
        } else {
            m = o->turn[g_70000150].m;
            m4_apply(b->pos, m, b->pos);
        }
        m = o->turn[g_70000150].m;
        m4_copy(b->matrix, m);
        v4_copy(b->matrix[3], UNIT + 12);                    /* its turn only */
        m4_apply(b->dir, b->matrix, b->dir);
        b->bits.b1 = 1;
    } else {
        b->bits.b1 = 0;
    }
    func_001C5040(r, (u8 *)&p->body);
    func_001C5230((u8 *)b);
    b->sound = 0x30;
}

/* The swing offset of 0x1C4050 / 0x1C4200: (cos a * k, v.y * (-|cos a| - drop)) through the
 * matrix at 0x00408530, plus v's x / z. */
#define SWING(vec, c, k, v, drop)                       \
    v4_copy(vec, ZERO4);                                \
    vec[0] = c * k;                                     \
    vec[1] = v[1] * (drop + -1.0f * f_abs(c));          \
    m4_apply(vec, g_00408530, vec);                     \
    vec[0] += v[0];                                     \
    vec[2] += v[2]

/* Angle a brought into (-pi, pi]. */
static inline float wrap_pi(float a)
{
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}

/* 0x001C4050, 0x1AC bytes. Moves model part `q` (description block `d`) with a swing: phase a,
 * width k, base v (time-scaled), then its plain motion (flags without 0x100B; `slow` picks the
 * time-scaled step 0x1C2D30). Returns 0. */
static int func_001C4050(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow)
{
    float vec[4], c = func_00136AB0(wrap_pi(a));

    SWING(vec, c, k, v, -0.8f);
    v4_scale(vec, vec, g_70000D6C);
    if (slow != 0)
        func_001C2D30(q, d, flags & ~0x100Bu, vec);
    else
        func_001C2270(q, d, flags & ~0x100Bu, vec);
    return 0;
}

/* 0x001C4200, 0x19C bytes. The same with a faster phase (2.25 a), a deeper drop and no time
 * scale. Returns 1. */
static int func_001C4200(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow)
{
    float vec[4], c = func_00136AB0(wrap_pi(a * 2.25f));

    SWING(vec, c, k, v, -1.8f);
    if (slow != 0)
        func_001C2D30(q, d, flags & ~0x100Bu, vec);
    else
        func_001C2270(q, d, flags & ~0x100Bu, vec);
    return 1;
}

/* 0x001C43A0, 0x23C bytes, matching. Keeps model part `q` around the player (flag 0x80: player 2): beyond
 * 1600 it fades out (+0x2A0, flag 0x800000), then moves to 1500 from the player in the same
 * direction (same height above the ground) and fades back in (flag 0x1000000). */
static void func_001C43A0(u8 *q, u32 flags)
{
    FxBody *b = (FxBody *)q;
    float *pos = b->pos, *pl;

    if (b->trail & 0x800000) {
        b->fade -= 0.04176667f;
        if (b->fade <= 0.0f) {
            float h, dir[4];

            b->fade = 0.0f;
            b->trail &= ~0x800000u;
            b->trail |= 0x1000000;
            pl = (flags & 0x80) ? P2_POS : P1_POS;
            h = pos[1] - func_001F2B70((u8 *)pos);
            v4_sub(dir, pl, pos);
            dir[1] = 0.0f;
            v4_normal(dir, dir);
            v4_scale(dir, dir, 1500.0f);
            v4_add(pos, pl, dir);
            pos[1] = h + func_001F2B70((u8 *)pos);
        }
    } else if (b->trail & 0x1000000) {
        b->fade += 0.04176667f;
        if (!(b->fade < 1.0f)) {
            b->fade = 1.0f;
            b->trail &= ~0x1000000u;
        }
    } else {
        pl = (flags & 0x80) ? P2_POS : P1_POS;
        if (!(v_distxz2(q + 0x2B0, pl) < 2560000.0f))
            b->trail |= 0x800000;
    }
}

/* 0x001C45E0, 0x110 bytes, matching. Model part `q` beyond 1100 from the player (flag 0x80: player 2) is
 * moved to 1000 from the player in the same direction, keeping its height. */
static void func_001C45E0(u8 *q, u32 flags)
{
    float *pos = ((FxBody *)q)->pos, *pl = (flags & 0x80) ? P2_POS : P1_POS;

    if (!(v_distxz2(q + 0x2B0, pl) < 1210000.0f)) {
        float y = pos[1], dir[4];

        v4_sub(dir, pl, pos);
        dir[1] = 0.0f;
        v4_normal(dir, dir);
        v4_scale(dir, dir, 1000.0f);
        v4_add(pos, pl, dir);
        pos[1] = y;
    }
}

typedef struct {                         /* a model part being played */
    float time;                          /* 0x00 */
    float a, b;                          /* 0x04 */
    float step;                          /* 0x0C */
    ps2ptr def;                          /* 0x10 its description */
    u8 pad14[0x10];
    float end;                           /* 0x24 */
    u8 pad28[8];
    u8 body[0x270];                      /* 0x30 */
    u32 look;                            /* 0x2A0 */
    u32 trail;                           /* 0x2A4 */
    u32 flags;                           /* 0x2A8 */
    u8 pad2AC[0x44];
    float swing[1];                      /* 0x2F0 */
} FxPart;

/* 0x001C46F0, 0x310 bytes, matching. Steps model part `p` of runner `r`: its motion (runner flags
 * 0x800000 / 0x400000: the swings, else the plain motion; the time-scaled variants when the
 * scale is on), its trail (flag 0x1000), keeping near the player (runner flag 0x10000000), its
 * colour / size steps, then its time. */
void func_001C46F0(u8 *r, float *part)
{
    FxRunner *rr = (FxRunner *)r;
    FxPart *p = (FxPart *)part;
    u8 *q = p->body;
    u8 *def = (u8 *)PS2_PTR(p->def);
    u8 *d = def + 0x50, *t = def + 0x190;
    u32 look = p->look, trail = p->trail, flags = p->flags;
    int moved;

#ifdef SW2E_PC
    moved = 1;               /* (the original leaves it unset when a swing flag is missing) */
#endif
    if (g_70000D68 != 0) {
        if (rr->flags & 0xC00000) {
            if (rr->flags & 0x800000)
                moved = func_001C4050(p->time, p->end, q, d, FP(q, 0x2C0), flags, 1);
            else if (rr->flags & 0x400000)
                moved = func_001C4200(p->time, p->end, q, d, FP(q, 0x2C0), flags, 1);
        } else {
            if (flags != 0)
                func_001C2D30(q, d, flags, 0);
            moved = 1;
        }
        if ((flags & 0x1000) && moved != 0)
            func_001C3250(q, t, trail);
    } else {
        if (rr->flags & 0xC00000) {
            if (rr->flags & 0x800000)
                moved = func_001C4050(p->time, p->end, q, d, FP(q, 0x2C0), flags, 0);
            else if (rr->flags & 0x400000)
                moved = func_001C4200(p->time, p->end, q, d, FP(q, 0x2C0), flags, 0);
        } else {
            if (flags != 0)
                func_001C2270(q, d, flags, 0);
            moved = 1;
        }
        if ((flags & 0x1000) && moved != 0)
            func_001C28E0(q, t, trail);
    }
    if (rr->flags & 0x10000000) {
        if (rr->flags & 0x2000)
            func_001C43A0(q, rr->flags);
        else
            func_001C45E0(q, rr->flags);
    }
    if (look & 0x80)
        func_001C2540(p->time, q, d, 0, 0, look);
    else
        func_001C2540(p->time, q, d, &p->a, &p->b, look);
    if (look & 1)
        func_001C2740(q, d);
    if (look & 2)
        func_001C27C0(q, d);
    if (g_70000D68 != 0)
        p->time = 0.0f + p->time + p->step * g_70000D6C;
    else
        p->time += p->step;
}

typedef struct {                         /* a part's body as a link of the runner's drawing list */
    u8 pad0[0x260];
    ps2ptr prev, next;                   /* 0x260 */
    u8 pad268[8];
    u32 look;                            /* 0x270 */
    u8 pad274[8];
    u32 texture;                         /* 0x27C */
    u8 pad280[0x2C];
    Bits8 bits;                          /* 0x2AC */
} FxLink;

typedef struct { u8 pad0[0x18]; ps2ptr first, last; u8 pad20[0x14]; u32 flags; } FxList;

/* 0x001C5040, 0x158 bytes, matching. Puts body `b` into runner `r`'s drawing list (+0x18 / +0x1C): with
 * runner flag 0x100 before the first body whose look bit 0x40000 is set; else beside the bodies
 * of the same look bit 0x10, then of the same texture, then of the same look bits 0x3FF0000. */
void func_001C5040(u8 *runner, u8 *body)
{
    FxList *r = (FxList *)runner;
    FxLink *b = (FxLink *)body, *at, *first;

    b->prev = 0;
    b->next = 0;
    if (r->last != 0) {
        if (r->flags & 0x100) {
            for (at = first = (FxLink *)PS2_PTR(r->first); at != 0; at = (FxLink *)PS2_PTR(at->next)) {
                if (at->look & 0x40000)
                    break;
            }
        } else {
            for (at = first = (FxLink *)PS2_PTR(r->first); at != 0; at = (FxLink *)PS2_PTR(at->next)) {
                if ((b->look & 0x10) == (at->look & 0x10))
                    break;
            }
            for (; at != 0; at = (FxLink *)PS2_PTR(at->next)) {
                if (b->texture == at->texture)
                    break;
            }
            for (; at != 0; at = (FxLink *)PS2_PTR(at->next)) {
                if ((b->look & 0x3FF0000) == (at->look & 0x3FF0000))
                    break;
            }
        }
        if (at == 0) {
            ((FxLink *)PS2_PTR(r->last))->next = PS2_ADDR(b);
            b->prev = r->last;
            r->last = PS2_ADDR(b);
        } else if (at == first) {
            first->prev = PS2_ADDR(b);
            b->next = r->first;
            r->first = PS2_ADDR(b);
        } else {
            FxLink *before = (FxLink *)PS2_PTR(at->prev);

            at->prev = PS2_ADDR(b);
            b->next = PS2_ADDR(at);
            b->prev = PS2_ADDR(before);
            before->next = PS2_ADDR(b);
        }
    } else {
        r->first = PS2_ADDR(b);
        r->last = PS2_ADDR(b);
        b->bits.b2 = 1;
    }
}

typedef struct {                         /* a body's drawing block, one for each frame buffer */
    u8 pad0[0x50];
    u32 on[4];                           /* 0x50 look bits 4, 8, trail bit 0x400000, look bit 31 */
    u8 pad60[0x10];
    struct { float uv[4], pad[4], at[4]; } corner[4];   /* 0x70 (corner 0's pad: the colour) */
} FxBlock;

/* 0x001C5230, 0x1B8 bytes, matching. Fills both drawing blocks (0x130 bytes each) of a new body `q`: the
 * four flags, the corners' half sizes, texture corners, colours and scales; this frame's block
 * is built, then its corners copied to the other. */
void func_001C5230(u8 *q)
{
    FxBody *b = (FxBody *)q;
    u32 look = b->look, trail = b->trail, how = b->how;
    FxBlock *o = (FxBlock *)(q + g_70000150 * 0x130);
    FxBlock *o2 = (FxBlock *)(q + (g_70000150 ^ 1) * 0x130);
    u8 *v = (u8 *)o + 0x60, *v2 = (u8 *)o2 + 0x60;
    u32 *colour, *colour2;
    u8 *at2, *uv, *uv2, *at, *from, *to;
    float half_w, half_h;
    u32 k;

    o->on[0] = o2->on[0] = (look & 4) != 0;
    o->on[1] = o2->on[1] = (look & 8) != 0;
    o->on[2] = o2->on[2] = (trail & 0x400000) != 0;
    from = v + 0x30;
    o->on[3] = o2->on[3] = (look & 0x80000000) != 0;
    half_w = b->w / 2.0f;
    half_h = b->h / 2.0f;
    to = v + 0x60;
    o->corner[0].at[0] = half_w;
    o->corner[0].at[1] = half_h;
    o->corner[0].at[2] = 0.0f;
    for (k = 1; k < 4; k++) {
        v4_copy(to, from);
        to += 0x30;
    }
    func_001C53F0(q, v, look);
    func_001C5C70(b->fade, v, q, how | 0x10A);
    func_001C5D40(v, look | 2, half_h);
    colour = (u32 *)(v + 0x20);
    colour2 = (u32 *)(v2 + 0x20);
    at = v + 0x30;
    uv = v + 0x10;
    at2 = v2 + 0x30;
    uv2 = v2 + 0x10;
    for (k = 0; k < 4; k++) {
        v4_copy(at2, at);
        v4_copy(uv2, uv);
        *colour2 = *colour;
        at += 0x30;
        at2 += 0x30;
        uv += 0x30;
        uv2 += 0x30;
        colour++;
        colour2++;
    }
}

extern const u8 g_00425E90[16], g_00425EA0[16];   /* the corners' u and v picks, per turn */
extern const u8 g_004260E0[], g_00426150[];      /* the sheets' rows and columns */
#define UV_CORNER(out, k, u, v) \
    *(float *)((out) + 0x10 + (k) * 0x30) = (u); \
    *(float *)((out) + 0x14 + (k) * 0x30) = (v)
/* 0x001C53F0, 0x250 bytes, matching. The texture corners of sprite `q` for its picture (+0x298) of sheet
 * +0x27C: flag 0x4000000 mirrors it, 0x10000000-0x40000000 turn it. */
static void func_001C53F0(u8 *q, u8 *out, int flags)
{
    float uv[4];
    int cols = g_00426150[*(int *)(q + 0x27C)];
    int rows = g_004260E0[*(int *)(q + 0x27C)];
    int x = (int)*(float *)(q + 0x298) % cols;
    int y = (int)*(float *)(q + 0x298) / cols;
    int turn;
    const u8 *u, *v;

    if ((flags & 0x4000000) == 0) {
        uv[0] = (float)x / (float)cols;
        uv[1] = (float)y / (float)rows;
        uv[2] = (float)(x + 1) / (float)cols;
        uv[3] = (float)(y + 1) / (float)rows;
    } else {
        uv[0] = (float)(x + 1) / (float)cols;
        uv[1] = (float)y / (float)rows;
        uv[2] = (float)x / (float)cols;
        uv[3] = (float)(y + 1) / (float)rows;
    }
    if ((flags & 0x70000000) == 0)
        turn = 0;
    else if (flags & 0x10000000)
        turn = 4;
    else if (flags & 0x20000000)
        turn = 8;
    else if (flags & 0x40000000)
        turn = 12;
    u = &g_00425E90[turn];
    v = &g_00425EA0[turn];
    UV_CORNER(out, 0, uv[u[0]], uv[v[0]]);
    UV_CORNER(out, 1, uv[u[1]], uv[v[1]]);
    UV_CORNER(out, 2, uv[u[2]], uv[v[2]]);
    UV_CORNER(out, 3, uv[u[3]], uv[v[3]]);
}

/* 0x001C5640, 0x3BC bytes, matching. The facing matrix m of part `q` (+0x2B0 its position, +0x310 the
 * point it moves from): flag 0x40000 (along the motion, turned about the fixed axis at
 * 0x00424D00), 0x80000 (the same, other order) or 0x200000 (along the motion, turned about z);
 * unit rows, translation row of the unit matrix. Other flags leave m as it is. */
static void func_001C5640(u8 *q, u32 flags, float *m)
{
    if (flags & 0x40000) {
        v4_copy(m + 4, UP4);
        v4_sub(m, q + 0x2B0, q + 0x310);
        v4_cross(m + 8, m, m + 4);
        v4_cross(m + 4, m, m + 8);
        v4_normal(m, m);
        v4_normal(m + 4, m + 4);
        v4_normal(m + 8, m + 8);
        v4_copy(m + 12, UNIT + 12);
    } else if (flags & 0x80000) {
        v4_copy(m + 4, UP4);
        v4_sub(m + 8, q + 0x2B0, q + 0x310);
        v4_cross(m, m + 8, m + 4);
        v4_cross(m + 4, m, m + 8);
        v4_cross(m + 8, m + 4, m);
        v4_normal(m, m);
        v4_normal(m + 4, m + 4);
        v4_normal(m + 8, m + 8);
        v4_copy(m + 12, UNIT + 12);
    } else if (flags & 0x200000) {
        v4_copy(m + 4, ZERO4);
        m[6] = 1.0f;
        v4_sub(m, q + 0x2B0, q + 0x310);
        v4_cross(m + 8, m, m + 4);
        v4_cross(m + 4, m + 8, m);
        v4_normal(m, m);
        v4_normal(m + 4, m + 4);
        v4_normal(m + 8, m + 8);
        v4_copy(m + 12, UNIT + 12);
    }
}

/* 0x001C5A00, 0x268 bytes, matching. The turn of object `o` (matrix at +0x10) for part `q`: about z by
 * +0x2D8 (flags f1 0xC, or layers 6 / 14), the rotation +0x2D0 (then through the facing matrix m
 * with f2 0x2C0000), or with f2 0x400000 only its second row, from the turns about y (+0x29C)
 * and x (+0x2D0). */
static void func_001C5A00(u8 *o, u8 *q, u32 f1, u32 f2, float *m)
{
    if (f1 & 0xC) {
        m4_turn_z(o + 0x10, UNIT, F32(q, 0x2D8));
    } else if (f2 & 0x2C0000) {
        m4_rot(o + 0x10, q + 0x2D0);
        m4_mul(o + 0x10, m, o + 0x10);
    } else if (g_70000D60 == 6 || g_70000D60 == 0xE) {
        m4_turn_z(o + 0x10, UNIT, F32(q, 0x2D8));
    } else if (f2 & 0x400000) {
        float rx[16], ry[16];

        m4_turn_y(ry, UNIT, F32(q, 0x29C));
        m4_turn_x(rx, UNIT, F32(q, 0x2D0));
        m4_mul(ry, ry, rx);
        m4_apply(o + 0x20, ry, UNIT + 4);
    } else {
        m4_rot(o + 0x10, q + 0x2D0);
    }
}

/* 0x001C5C70, 0xCC bytes, matching. */
static void func_001C5C70(float param_1, u8 *param_2, u8 *param_3, int param_4)
{
  param_1 = param_1 * *(float *)(param_3 + 0x2fc);
  if (g_70000D60 == 3) {
    *(u32 *)(param_2 + 0x20) = 0;
    *(u32 *)(param_2 + 0x24) = 0;
    *(u32 *)(param_2 + 0x28) = 0;
    *(u32 *)(param_2 + 0x2c) = 0xff;
  }
  else if ((param_4 & 0x10a) != 0) {
    *(int *)(param_2 + 0x20) = (int)(*(float *)(param_3 + 0x2f0) * 128.0f);
    *(int *)(param_2 + 0x24) = (int)(*(float *)(param_3 + 0x2f4) * 128.0f);
    *(int *)(param_2 + 0x28) = (int)(*(float *)(param_3 + 0x2f8) * 128.0f);
    *(int *)(param_2 + 0x2c) = (int)(param_1 * 128.0f);
  } else {
    *(int *)(param_2 + 0x2c) = (int)(param_1 * 128.0f);
  }
  return;
}

#define T(k) ((float (*)[4])g_00425EB0)[k]
/* 0x001C5D40, 0xD4 bytes, matching. */
static void func_001C5D40(u8 *param_2, int param_3, float param_1)
{
    u32 k;

    for (k = 0; k < 4; k++) {
        if ((param_3 & 2) != 0) {
            float *v = (float *)(param_2 + 0x30), t;

            t = T(k)[0];
            v[0] = v[0] * t;
            if (g_70000D60 == 6 || g_70000D60 == 0xE) {
                union { u32 i; float f; } u;

                u.i = 0xFFFE0;
                v[1] = v[1] * (T(k)[1] * 0.54f);
                v[2] = u.f;
            } else {
                t = T(k)[1];
                v[1] = v[1] * t;
            }
            if ((param_3 & 0x100) != 0)
                v[1] = v[1] - param_1;
        }
        param_2 += 0x30;
    }
}
#undef T

/* 0x001C5E20, 0x124 bytes, matching. Builds drawing block `o` of part `q`: with flag 2 the four corners'
 * half sizes (+0x90.. every 0x30), the corners (flag 1), the facing and turn, its position
 * (+0x40; on the ground for layers 6 / 14), colour and corner scales. */
static void func_001C5E20(u8 *o, u8 *q)
{
    FxBody *b = (FxBody *)q;
    u8 *v = o + 0x60;
    u32 look = b->look, trail = b->trail, how = b->how;
    float m[16], half_w, half_h;
    u32 k;

#ifdef SW2E_PC
    half_h = 0.0f;                       /* (unset in the original without flag 2; unused then) */
#endif
    if (look & 2) {
        half_w = b->w / 2.0f;
        half_h = b->h / 2.0f;
        F32(v, 0x30) = half_w;
        F32(v, 0x34) = half_h;
        F32(v, 0x38) = 0.0f;
        for (k = 1; k < 4; k++)
            v4_copy(v + 0x30 + k * 0x30, v + 0x30);
    }
    if (look & 1)
        func_001C53F0(q, v, look);
    func_001C5640(q, trail, m);
    func_001C5A00(o, q, look, trail, m);
    v4_copy(o + 0x40, b->pos);
    if (g_70000D60 == 6 || g_70000D60 == 0xE)
        F32(o, 0x48) = 0.0f;
    func_001C5C70(b->fade, v, q, how);
    func_001C5D40(v, look, half_h);
}

/* 0x001C5F50, 0xB4 bytes, matching. */

void func_001C5F50(int *param_1)

{

    int iVar1;



    if ((param_1[0xE] & 0xcU) == 0) {

        for (iVar1 = *param_1; iVar1 != 0; iVar1 = *(int *)PS2_PTR((iVar1 + 0x14))) {

            func_001C5E20((u8 *)PS2_PTR(iVar1 + 0x20) + g_70000150 * 0x130, (u8 *)PS2_PTR(iVar1 + 0x20));

        }

        for (iVar1 = param_1[2]; iVar1 != 0; iVar1 = *(int *)PS2_PTR((iVar1 + 0x18))) {

            func_001C5E20((u8 *)PS2_PTR(iVar1 + 0x30) + g_70000150 * 0x130, (u8 *)PS2_PTR(iVar1 + 0x30));

        }

    }

}

/* 0x001C6010, 0x218 bytes, matching. The matrix of model object `o` for this frame's buffer (+0x60 +
 * buffer * 0x50) from its position (+0xF0; flag 0x2000: on the ground): with a rotation (+0xF4)
 * the node matrix, with a direction (+0xF8) a matrix facing it, else the unit matrix moved there.
 * Flags 0xC: only the position. */
void func_001C6010(u8 *o)
{
    FxRunner *r = (FxRunner *)o;
    u32 flags = r->flags;
    float *pos, local[4];
    float *m = r->turn[g_70000150].m;

    if (flags & 0x2000) {
        pos = local;
        v4_copy(pos, PS2_PTR(W32(o, 0xF0)));
        pos[1] = func_001F2B70((u8 *)pos);
    } else {
        pos = (float *)PS2_PTR(W32(o, 0xF0));
    }
    if (!(flags & 0xC)) {
        if (W32(o, 0xF8) == 0) {
            if (W32(o, 0xF4) == 0)
                m4_move(m, UNIT, pos);
            else
                m4_rot_pos(m, PS2_PTR(W32(o, 0xF4)), pos);
        } else {
            v4_copy(m + 12, pos);
            v4_copy(m + 8, PS2_PTR(W32(o, 0xF8)));
            v4_normal(m + 8, m + 8);
            v4_cross(m, m + 8, g_004084F0);
            v4_normal(m, m);
            v4_cross(m + 4, m, m + 8);
            v4_normal(m + 4, m + 4);
        }
    } else {
        v4_copy(m + 12, pos);
    }
}

/* 0x001C6230, 0x2B0 bytes, matching. Turns matrix m of an attached effect (flags 0x10000: a quarter turn
 * about z, 0x8000: a half turn about y; the translation then taken from `src` +0x30) and moves it
 * along its x axis (0x200000: 200, 0x100000: 100). */
void func_001C6230(u32 flags, float *m, u8 *src)
{
    float t[16];

    if (flags & 0x10000) {
        m4_turn_z(t, UNIT, 1.5707964f);
        v4_copy(m + 12, UNIT + 12);
        m4_mul(m, m, t);
        v4_copy(m + 12, src + 0x30);
    } else if (flags & 0x8000) {
        m4_turn_y(t, UNIT, 3.1415927f);
        v4_copy(m + 12, UNIT + 12);
        m4_mul(m, m, t);
        v4_copy(m + 12, src + 0x30);
    }
    if (flags & 0x200000) {
        m4_copy(t, UNIT);
        t[12] = 200.0f;
        t[13] = 0.0f;
        t[14] = 0.0f;
        t[15] = 1.0f;
        m4_mul(m, m, t);
    } else if (flags & 0x100000) {
        m4_copy(t, UNIT);
        t[12] = 100.0f;
        t[13] = 0.0f;
        t[14] = 0.0f;
        t[15] = 1.0f;
        m4_mul(m, m, t);
    }
}

/* 0x001C64E0, 0x1D4 bytes, matching. Moves matrix m of a weapon effect by the offset of weapon kind `kind`
 * (group from the bytes at 0x00408570; 0x2E: group 4, others 2) and slot `sel` (11, 13, 12:
 * offsets 0, 1, 2 of the group's three at 0x00408590), taken along m's facing on the ground; its
 * turn rows become the unit rows. */
void func_001C64E0(float *m, u32 kind, u32 sel)
{
    int g, k = kind & 0xFF, s;
    u8 i;                /* (the original reads an unset register for other slots) */
    float b[4][4], off[4];      /* the basis: side, up, forward, unit translation row */

#ifdef SW2E_PC
    i = 0;
#endif
    if (k < 0x1A)
        g = g_00408570[k];
    else if (k == 0x2E)
        g = 4;
    else
        g = 2;
    s = sel & 0xFF;
    if (s == 0xB)
        i = 0;
    else if (s == 0xD)
        i = 1;
    else if (s == 0xC)
        i = 2;
    v4_copy(b[1], UP4);
    v4_copy(b[2], m + 8);
    b[2][1] = 0.0f;
    v4_normal(b[2], b[2]);
    v4_cross(b[0], b[2], b[1]);
    v4_normal(b[0], b[0]);
    v4_copy(b[3], UNIT + 12);
    m4_apply(off, b, g_00408590[g][i]);
    v4_add(m + 12, m + 12, off);
    v4_copy(m, UNIT);
    v4_copy(m + 4, UNIT + 4);
    v4_copy(m + 8, UNIT + 8);
}

#define PLAYER2_ON (((struct { signed char b0 : 1, b1 : 1; } *)&g_005755A8)->b1)
extern u8 g_005755A8[16];

/* 0x001C73A0, 0x1BC bytes, matching. Whether point `pos` is near a player on the ground: closer than
 * near2 (squared), or closer than far2 with a random roll of 0-99 at least `chance`; player 2
 * counts when present (flag bit 1 of 0x005755A8). */
int func_001C73A0(float *pos, u32 chance, float near2, float far2)
{
    int hit = 0;
    float pl[4], at[4], d, *p1;

    p1 = P1_POS;
    v4_copy(pl, p1);
    v4_copy(at, pos);
    pl[1] = 0.0f;
    at[1] = 0.0f;
    d = v_dist2(pl, at);
    if (d < near2)
        hit = 1;
    else if (d < far2 && !(RANDOM() % 100 < chance))
        hit = 1;
    if (PLAYER2_ON && hit == 0) {
        v4_copy(pl, P2_POS);
        pl[1] = 0.0f;
        d = v_dist2(pl, at);
        if (d < near2)
            hit = 1;
        else if (d < far2 && !(RANDOM() % 100 < chance))
            hit = 1;
    }
    return hit;
}
