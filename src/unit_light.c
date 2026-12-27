/*
 * unit_light.c - the lights of a unit's model each frame (0x0027A210, between preload.c and the
 * troop choices).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_UNIT_LIGHT_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))

#define SP_FRAME (*(int *)PS2_PTR(0x70000150))          /* (scratchpad) the frame index */
#define SP_ZERO PS2_PTR(0x700000C0)                     /* (scratchpad) the zero vector */

extern u8 g_00669D60[];                  /* the settings */
extern int g_00669DB8[];                 /* (settings) 2, 4: special battle views */
extern u32 g_00669F60[];                 /* (settings) the flags */
extern u8 g_00693970[];                  /* the game state (the officer records at +0x100C0) */
extern u8 g_006A1D58[];                  /* the group records, 0x68 bytes each */
extern u8 g_0078E010[];                  /* the area lights, 0x40 bytes each */
extern float g_0040DB30[];               /* the area light's colour */
extern int g_00410DAC[];                 /* the pulse's length by the number of colours */
extern float g_00410D50[], g_00410D60[], g_00410D70[], g_00410D80[], g_00410D90[], g_00410DA0[];
extern float g_00410DD0[];               /* the clash's colour */

/* The fire or blast light. */
typedef struct {
    float pos[4], colour[4];
    int frames, left;                    /* +0x20 */
    float radius;                        /* +0x28 */
} FireLight;
extern FireLight g_0076F790;

/* A flag byte (signed one-bit fields, LSB first). */
typedef struct {
    signed char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} Bits8;
#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->b##n)

extern ps2ptr g_0045D460;                /* the stage light record (its direction at +0x10) */
extern ps2ptr g_0073DFA0[];              /* the directional light's colour by ground kind (float[4]) */
extern ps2ptr g_0073DFD0[];              /* the ambient light by ground kind (float[4]) */

#define SET4(o, a, b, c, d)  \
    (o)[0] = a;              \
    (o)[1] = b;              \
    (o)[2] = c;              \
    (o)[3] = d;

/* 0x0027A0C0, 0xE4 bytes, matching. The stage's directional light over ground kind `k`: direction into
 * `dir`, colour into `colour` (the special battle views set three in turn; the last one stays). */
static void func_0027A0C0(float *dir, float *colour, int k)
{
    if (g_00669DB8[0] == 4 || g_00669DB8[0] == 2) {
        SET4(dir, -0.04f, 0.47f, 0.88f, 0.0f)
        SET4(colour, 179.0f, 179.0f, 179.0f, 1.0f)
        SET4(dir, 1.0f, 0.0f, 0.0f, 0.0f)
        SET4(colour, 0.0f, 0.0f, 0.0f, 1.0f)
        SET4(dir, -0.54f, 1.0f, 0.0f, 0.0f)
        SET4(colour, 0.0f, 0.0f, 0.0f, 1.0f)
    } else {
        v4_copy(dir, PS2_PTR(g_0045D460 + 0x10));
        v4_copy(colour, PS2_PTR(g_0073DFA0[k]));
    }
}

/* 0x0027A1B0, 0x60 bytes, matching. The ambient light over ground kind `k`, into `colour`. */
static void func_0027A1B0(float *colour, int k)
{
    if (g_00669DB8[0] == 4 || g_00669DB8[0] == 2) {
        SET4(colour, 128.0f, 128.0f, 128.0f, 1.0f)
    } else {
        v4_copy(colour, PS2_PTR(g_0073DFD0[k]));
    }
}

/* An officer's record (0xC0 bytes, the fields used here). */
typedef struct {
    u8 pad_0[0x10];
    ps2ptr officer;                      /* +0x10 */
    u8 pad_14[0xA4];
    u32 flags;                           /* +0xB8 */
    u32 states;                          /* +0xBC */
} OfficerRec;

/* Whether unit `u` is a player's bodyguard (?). */
static inline signed char is_guard(u8 *u)
{
    return BIT(u, 0x19C, 7);
}

/* No light: from nowhere, black. */
#define NO_LIGHT(dir, colour)                                           \
    dir[0] = 0.0f;                                                      \
    dir[1] = 0.0f;                                                      \
    dir[2] = 0.0f;                                                      \
    dir[3] = 0.0f;                                                      \
    colour[0] = 0.0f;                                                   \
    colour[1] = 0.0f;                                                   \
    colour[2] = 0.0f;                                                   \
    colour[3] = 1.0f;

/* The same, the colour first. */
#define NO_LIGHT2(dir, colour)                                          \
    colour[0] = 0.0f;                                                   \
    colour[1] = 0.0f;                                                   \
    colour[2] = 0.0f;                                                   \
    colour[3] = 1.0f;                                                   \
    dir[0] = 0.0f;                                                      \
    dir[1] = 0.0f;                                                      \
    dir[2] = 0.0f;                                                      \
    dir[3] = 0.0f;

/* Draws the ambient towards `colour` by `k` (`d`: a work vector). */
#define BLEND_TO(amb, colour, k, d)                                     \
    {                                                                   \
        float *o = d;                                                   \
        const float *to = colour;                                       \
        float *m = amb;                                                 \
                                                                        \
        v4_sub(o, to, m);                                               \
        v4_scale(o, o, k);                                              \
        v4_add(m, m, o);                                                \
    }

#ifndef SW2E_PC
static inline void v4_copy_a(void *out, const void *a)
{
    asm {
        .set noreorder
        lq $6, 0(a)
        sq $6, 0(out)
        .set reorder
    }
}
/* As v4_sub, the output's address first. */
static inline void v4_sub_o(void *out, const void *a, const void *b)
{
    void *o = out;
    const void *x = a;
    asm {
        .set noreorder
        lqc2 vf1, 0(x)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(o)
        .set reorder
    }
}
#else
#define v4_copy_a(out, a) v4_copy(out, a)
#define v4_sub_o(out, a, b) v4_sub(out, a, b)
#endif

/* The place of the area light unit `u` stands in (none: 0). */
static inline float *area_light(u8 *u)
{
    u8 *a = &g_0078E010[U8(u, 0xD5) * 0x40];

    return a[0xC] != 0 ? (float *)(a + 0x30) : 0;
}

/* The status colours a unit's ambient light pulses between (officer record +0xBC, its unit's
 * command states, its group's order): the ambient is drawn to each in turn, by the unit's frame
 * count +0x138. Returns 0 when there is none. */
static inline int status_pulse(u8 *u, float *amb)
{
    OfficerRec *rec = (OfficerRec *)(g_00693970 + S16(u, 0x178) * 0xC0 + 0x100C0);
    float d[4], w[8];
    int a, b, c, own, held, late, len, i, n;
    float t, x, f, q;
    u8 *o;

    if ((rec->flags & 0xC) != 0) {
        u32 st = rec->states;
        int p;

        a = st & 0x8000000;
        b = st & 0x10000000;
        c = st & 0x20000000;
        if (is_guard(u))
            p = U8(u, 0x15B);
        else
            p = U8(u, 0x14E);
        if ((*(u32 *)(g_00669D60 + p * 0x48 + 0xA4) & 8) != 0)
            own = 1;
        else
            own = 0;
    } else {
        u32 st = rec->states;

        own = 0;
        a = st & 0x8000000;
        b = st & 0x10000000;
        c = st & 0x20000000;
    }
    o = PS2_PTR(rec->officer);
    held = 0;
    late = 0;
    if (o != 0) {
        u8 id = o[0x79];
        u8 *g;

        if (func_003AFB00(id, 0) != 0)
            a = 1;
        if (func_003AFB00(id, 1) != 0)
            b = 1;
        if (func_003AFB00(id, 2) != 0)
            c = 1;
        if (func_003AFB00(id, 3) != 0)
            held = 1;
        if ((rec->flags & 0xC) != 0 && func_003AFB00(id, 4) != 0)
            late = 1;
        g = func_0034A740(o);
        if (g != 0 && func_0033B050((void *)g) != 0) {
            switch (func_00338410((g - g_006A1D58) / 0x68)[0x27]) {
            case 0:
                a = 1;
                break;
            case 1:
                b = 1;
                break;
            case 2:
                c = 1;
                break;
            }
        }
    }
    n = 0;
    if (a)
        n++;
    if (b)
        n++;
    if (own)
        n++;
    if (c)
        n++;
    if (held)
        n++;
    if (late)
        n++;
    if (n == 0)
        return 0;
    len = g_00410DAC[n];
    i = S32(u, 0x138) % len;
    q = (float)len;
    f = 1.0f / (float)n;
    t = (float)i / q;
    x = 0.0f;
    for (i = 0; i < n; i++) {
        if (t > x && t <= x + f) {
            w[i] = 2.0f * ((t - x) / f);
            if (w[i] > 1.0f)
                w[i] = 2.0f - w[i];
        } else {
            w[i] = 0.0f;
        }
        x += f;
    }
    i = 0;
    if (a) {
        BLEND_TO(amb, g_00410D50, w[i++], d)
    }
    if (b) {
        BLEND_TO(amb, g_00410D60, w[i++], d)
    }
    if (own) {
        BLEND_TO(amb, g_00410D80, w[i++], d)
    }
    if (c) {
        BLEND_TO(amb, g_00410D70, w[i++], d)
    }
    if (held) {
        BLEND_TO(amb, g_00410D90, w[i++], d)
    }
    if (late) {
        BLEND_TO(amb, g_00410DA0, w[i++], d)
    }
    return 1;
}

/* Flashes the ambient while the unit clashes (32 frames up and down). */
static inline void clash_flash(u8 *u, float *amb)
{
    int t = S32(u, 0x138) % 0x20;
    float d[4];

    if (BIT(u, 0x19C, 1) && g_00669DB8[0] != 4) {
        float k;

        if (t > 0x10)
            t = 0x20 - t;
        k = (float)t / 16.0f;
        BLEND_TO(amb, g_00410DD0, k, d)
    }
}

/* 0x0027A210, 0xC60 bytes, matching. A unit's model lights for this frame (and its four weapon slots'):
 * the stage's light (func_0027A0C0 by the unit's ground cell +0xED); the area light the unit
 * stands in (+0xD5, 0x78E010: lights the players by their distance, under 500); the fire or
 * blast light at 0x76F790 within its radius; the ambient of the ground cell (func_0027A1B0),
 * tripled for a unit holding still, pulsing between its status colours, or flashing while it
 * clashes; a unit fixed in place (+0x15A 3) is lit flat. Written to the model's packet for this
 * frame (+0x40 the directions, +0x80 the colours) by func_00143268 / func_00143328. */
void func_0027A210(u8 *u)
{
    float l2[4], l1[4], l0[4], c2[4], c1[4], c0[4], amb[4];
    int fixed = 0;
    int guard;
    u8 *cell = u + 0xD0;
    int i;
    u8 *m;
    u8 k;
    FireLight *fire;

    guard = is_guard(u);
    if (guard && U8(u, 0x15A) == 3)
        fixed = 1;
    if (PTR(u, 0x11C) == 0)
        return;
    func_0027A0C0(l0, c0, cell[0x1D]);
    if (cell[5] != 0xFF) {
        float *lp = area_light(u);

#ifdef SW2E_PC
        NO_LIGHT(l1, c1)                 /* (the original leaves them unset without a place) */
#endif
        if (g_00669DB8[0] == 4 || g_00669DB8[0] == 2) {
            NO_LIGHT2(l1, c1)
        } else if (lp != 0) {
            v4_sub_o(l1, u + 0x40, lp);
            l1[1] = 0.0f;
            if (U8(u, 0x14E) < 2) {
                float k = (500.0f - v_distxz(l1, SP_ZERO)) / 500.0f;

                k = f_min(1.0f, k);
                k = f_max(0.0f, k);
                v4_scale(c1, g_0040DB30, k);
            } else {
                v4_copy_a(c1, g_0040DB30);
            }
            v4_normal(l1, l1);
        }
    } else {
        NO_LIGHT(l1, c1)
    }
    fire = &g_0076F790;
    if ((g_00669F60[0] & 0x800000) == 0 && (g_00669F60[0] & 0x2000000) == 0) {
        if (fire->frames > 0) {
            float d[4], len, k, *o, *q;

            v4_sub_o(d, u + 0x90, fire);
            len = v_dist(d, SP_ZERO);
            if (len > 0.0001f)
                v4_div(d, d, len);
            k = 0.0f;
            if (fire->radius > len)
                k = 1.0f - len / fire->radius;
            k *= (float)fire->left / (float)fire->frames;
            v4_copy(l2, d);
            o = c2;
            q = fire->colour;
            v4_scale(o, q, 128.0f * k);
        } else {
            NO_LIGHT(l2, c2)
        }
    } else {
        NO_LIGHT(l2, c2)
    }
    if (fixed) {
        amb[0] = 242.25f;
        amb[1] = 242.25f;
        amb[2] = 242.25f;
        amb[3] = 1.0f;
    } else {
        func_0027A1B0(amb, cell[0x1D]);
        if ((g_00669F60[0] & 0x800000) == 0 && (g_00669F60[0] & 0x2000000) == 0) {
            if (is_guard(u) && (U8(u, 0x15A) == 0 || U8(u, 0x15A) == (u32)1)) {
                amb[0] *= 3.0f;
                amb[0] = 255.0f > amb[0] ? amb[0] : 255.0f;
                amb[1] *= 3.0f;
                amb[1] = 255.0f > amb[1] ? amb[1] : 255.0f;
                amb[2] *= 3.0f;
                amb[2] = 255.0f > amb[2] ? amb[2] : 255.0f;
            } else if (status_pulse(u, amb) == 0) {
                clash_flash(u, amb);
            }
        }
    }
    m = PTR(u, 0x11C) + SP_FRAME * 0xD0;
    func_00143268((float *)(m + 0x40), l0, l1, l2);
    func_00143328((float *)(m + 0x80), c0, c1, c2, amb);
    for (i = 0; i < 4; i++, u += 0x70) {
        if (BIT(u, 0x2DC, 0) && BIT(u, 0x2DC, 2)) {
            m = PTR(u, 0x2D4) + SP_FRAME * 0xD0;
            func_00143268((float *)(m + 0x40), l0, l1, l2);
            func_00143328((float *)(m + 0x80), c0, c1, c2, amb);
        }
    }
}
