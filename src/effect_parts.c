/*
 * effect_parts.c - effect parts (effect.c, 0x001C3490-0x001C755C): sprite and model part set-up,
 * their per-frame motion (swings, swirls, ground following), the parts' matrices and the effects'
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
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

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

float sqrtf(float x), fabsf(float x);float vu0_sin(float a);                  /* VU0 micro subroutine 0x00 */
float vu0_cos(float a);                  /* VU0 micro subroutine 0x10 */
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */
void vu0_rot_x(float m[4][4], float a);                          /* stand-in for VU0 micro 0x60 */
float func_00136AB0(float x);            /* cosf */

/* This file's functions used before their definition. */
void func_001C3800(u8 *p, u8 *d);
static int func_001C4050(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow);
static int func_001C4200(float a, float k, u8 *q, u8 *d, float *v, u32 flags, int slow);
static void func_001C43A0(u8 *q, u32 flags);
static void func_001C45E0(u8 *q, u32 flags);
void func_001C5640(u8 *q, u32 flags, float *m);
void func_001C5A00(u8 *o, u8 *q, u32 f1, u32 f2, float *m);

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

/* 0x001C3890, 0x10C bytes. Steps effect model `p`: its parts (+0x20) against the definition
 * (+0xC, +0x10) by the step mode +0x298 (func_001C2270, or func_001C2D30 while the scratchpad time
 * scale 0x70000D68 is on), the emission (func_001C2540) and the flags +0x290 (1: func_001C2740,
 * 2: func_001C27C0); the time +0 advances by the definition's rate (scaled); a sound (+0x2C4,
 * 0x30: none) follows the position `list`. */
void func_001C3890(float *p, int *list)
{
    u8 *part = (u8 *)p + 0x20;
    u8 *def = (u8 *)PS2_PTR(*(u32 *)((u8 *)p + 0xC)) + 0x10;
    u32 snd;

    if (*(int *)PS2_PTR(0x70000D68) == 0)
        func_001C2270(part, def, *(u32 *)(part + 0x278), 0);
    else
        func_001C2D30(part, def, *(u32 *)(part + 0x278), 0);
    func_001C2540(p[0], part, def, p + 1, p + 2, *(u32 *)(part + 0x270));
    if ((*(u32 *)(part + 0x270) & 1) != 0)
        func_001C2740(part, def);
    if ((*(u32 *)(part + 0x270) & 2) != 0)
        func_001C27C0(part, def);
    if (*(int *)PS2_PTR(0x70000D68) == 0)
        p[0] = p[0] + *(float *)(def + 0x10);
    else
        p[0] = *(float *)(def + 0x10) * *(float *)PS2_PTR(0x70000D6C) + p[0] + 0.0f;
    snd = *(u32 *)(part + 0x2A4);
    if (snd != 0x30)
        func_002A8090(snd, (const float *)list);
}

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
    func_001C5040(PS2_ADDR(r), PS2_ADDR(&p->body));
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

/* 0x001C3800, 0x84 bytes. Sets up sprite part `p` (description `d`, its block from +0x10): size
 * and first frame, colours and motion, start values; time 0, its step from the description
 * (+0x24; below 1 the part starts with +0x31C cleared), fade +0x2C0 full. */
void func_001C3800(u8 *p, u8 *d)
{
    u8 *q = p + 0x20, *e = d + 0x10;

    func_001C15E0(q, e, W32(p, 0x290));
    func_001C1810(q, e);
    func_001C1900(q, e, 0, 0, W32(q, 0x278), 0);
    W32(p, 0) = 0;
    W32(p, 8) = 0;
    F32(p, 4) = F32(e, 0x14);
    if (F32(p, 4) < 1.0f)
        F32(q, 0x2FC) = 0.0f;
    F32(q, 0x2A0) = 1.0f;
}

/* 0x001C3AB0, 0x598 bytes. Starts model part `k` of runner `r` from description `d` (emission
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
    u32 rflags = o->flags, a = W32(d, 4), flags, m;
    FxBody *b;
    FxModel *p;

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
    SET_VALUE(b->look, s, looks, k, W32(d, 0));
    b->how = flags;
    b->trail = a;
    b->bits.b0 = 0;
    b->fade = 1.0f;
    p->def = PS2_ADDR(d);
    b->index = k;
    b->shared = PS2_ADDR(s);
    func_001C15E0((u8 *)b, e, b->look);
    func_001C1810((u8 *)b, e);
    func_001C1900((u8 *)b, e, d, a, flags, x);
    m = b->look;      /* (the original tests v0, untouched by the three calls: this field) */
    p->time = 0.0f;
    p->a = F32(e, 0x14);
    p->b = 0.0f;
    if (m & 0x80) {
        p->step = F32(d, 0x14) + 0.5f * F32(d, 0x18)
                  - F32(d, 0x18) / 65535.0f * (float)(int)(RANDOM() % 0xFFFF);
    } else {
        p->step = F32(d, 0x14);
        if (p->a < 1.0f && (m & 0x1C00))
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
    func_001C5040(PS2_ADDR(r), PS2_ADDR(&p->body));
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

/* 0x001C5640, 0x3BC bytes, matching. The facing matrix m of part `q` (+0x2B0 its position, +0x310 the
 * point it moves from): flag 0x40000 (along the motion, turned about the fixed axis at
 * 0x00424D00), 0x80000 (the same, other order) or 0x200000 (along the motion, turned about z);
 * unit rows, translation row of the unit matrix. Other flags leave m as it is. */
void func_001C5640(u8 *q, u32 flags, float *m)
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
void func_001C5A00(u8 *o, u8 *q, u32 f1, u32 f2, float *m)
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

/* 0x001C5E20, 0x124 bytes. Builds drawing block `o` of part `q`: with flag 2 the four corners'
 * half sizes (+0x90.. every 0x30), the corners (flag 1), the facing and turn, its position
 * (+0x40; on the ground for layers 6 / 14), colour and corner scales. */
void func_001C5E20(u8 *o, u8 *q)
{
    u32 f1 = W32(q, 0x270), f2 = W32(q, 0x274), f3 = W32(q, 0x278);
    u8 *v = o + 0x60;
    float m[16], half_h = 0.0f;     /* (unset in the original without flag 2; unused then) */
    u32 k;

    if (f1 & 2) {
        F32(v, 0x30) = F32(q, 0x290) / 2.0f;
        half_h = F32(q, 0x294) / 2.0f;
        F32(v, 0x34) = half_h;
        W32(v, 0x38) = 0;
        for (k = 1; k < 4; k++)
            copy4(v + 0x30 + k * 0x30, v + 0x30);
    }
    if (f1 & 1)
        func_001C53F0(q, v, (int)f1);
    func_001C5640(q, f2, m);
    func_001C5A00(o, q, f1, f2, m);
    copy4(o + 0x40, q + 0x2B0);
    if (g_70000D60 == 6 || g_70000D60 == 0xE)
        W32(o, 0x48) = 0;
    func_001C5C70(F32(q, 0x2A0), v, q, (int)f3);
    func_001C5D40(half_h, v, (int)f1);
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
