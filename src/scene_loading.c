/*
 * scene_loading.c - scene 0x0F, the loading screen (original source file SceneLoading.c: the
 * screen's pictures are loaded with that file name).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly; the floating-point and VU0 instructions decoded by hand). Unknown functions and
 * globals keep neutral names (func_/g_ + address); comments with a question mark are hypotheses.
 *
 * The loading screen (0x007A2640) draws a black screen and up to six animated layers. Each layer
 * moves, scales and fades between two values over a time window (in frames, advanced by 1.2 a
 * frame), can rotate and can loop. Its pictures come from one LINKDATA pack per stage (entry
 * 0x5E + stage). The scene itself only waits for the loading and fades out.
 */

#define SW2E_FILE_SCENE_LOADING_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#define SW2E_ASM_OUT_LAST          /* the vector helpers evaluate the result last */
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

/* The scene manager (0x0045D880, see main.c): one object, reached through lui / %lo. */
extern struct {
    float update_arg;
    u32 result;
    int quit, skip_update_test, force_draw;
    int previous;            /* 0x0045D894 */
    int current;             /* 0x0045D898 */
    int return_to;           /* 0x0045D89C state to return to */
    int requested;           /* 0x0045D8A0 requested state (0x18 = none) */
} g_0045D880;
#define g_0045D894 (g_0045D880.previous)
#define g_0045D898 (g_0045D880.current)
#define g_0045D89C (g_0045D880.return_to)
#define g_0045D8A0 (g_0045D880.requested)

/* The message boxes' object (0x0068F3E0, see scene_shop.c), up to the bytes used here. */
extern struct {
    u8 unknown_0[0x457C];
    u8 g_0069395C;
    u8 unknown_457D;
    u8 g_0069395E;           /* message box 1 open when neither 0 nor 0xFF */
} s_0068F3E0;
#define g_0069395C (s_0068F3E0.g_0069395C)
#define g_0069395E (s_0068F3E0.g_0069395E)

/* The game state (0x00669D60), the flags word (bit 4: demo, see scene_demo.c). */
extern struct {
    u8 unknown_0[0x200];
    u32 g_00669F60;
} g_00669D60;
#define g_00669F60 (g_00669D60.g_00669F60)

/* (scratchpad) screen scale divisor? */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))
extern u8 g_0045D678;                     /* 1 once the fade-out started */
extern const char g_00445AE8[];           /* "SceneLoading.c" */

/* A layer of the loading screen (0x34 bytes). Every value goes from `from` to `to` while `time`
 * goes from `start` to `end`. */
typedef struct {
    u32 flags;               /* +0x00: see LAYER_* */
    float alpha_from, alpha_to;          /* +0x04 (0-128, more is clamped) */
    float x_from, x_to;                  /* +0x0C */
    float y_from, y_to;                  /* +0x14 */
    float scale_from, scale_to;          /* +0x1C */
    float time;                          /* +0x24 */
    float start, end;                    /* +0x28 */
    SW2E_PFIELD(u8 *) texture;           /* +0x30: a TIM2 picture */
} LoadLayer;
#define LAYER_LOOP      0x01             /* time back to 0 after `end` */
#define LAYER_ROTATE    0x02             /* turns by -0.06 rad per frame of time */
#define LAYER_W256      0x04             /* 256 wide, drawn twice (mirrored copy on the right) */
#define LAYER_W512      0x08             /* 512 wide */
#define LAYER_FADE_OUT  0x20             /* after half the window, the fade goes back */
#define LAYER_ADDITIVE  0x40             /* drawn with another blending (ALPHA 0x43) */
#define LAYER_EASE      0x80             /* progress = square root of the time ratio */

typedef struct {
    float speed;             /* +0x0: time added each frame (1.2) */
    SW2E_PFIELD(LoadLayer *) layers; /* +0x4: six layers */
    int unknown_8;
    SW2E_PFIELD(u8 *) data;  /* +0xC: the stage's LINKDATA pack (entry 0x5E + stage) */
} LoadingScreen;
extern LoadingScreen g_007A2640;

#define TEX_W(h) (*(unsigned short *)((h) + 0x14))
#define TEX_H(h) (*(unsigned short *)((h) + 0x16))

/* 0x002F0810, 0x38 bytes, matching. The smallest power of two (2 or more, up to 0x20000) not below
 * `value`. */
static u32 func_002F0810(u32 value)
{
    u32 p = 1;

    do {
        p <<= 1;
        if (p >= (value & 0xFFFF))
            break;
    } while (p < 0x1FFFE);
    return p;
}

/* 0x002F0850, 0x9C bytes, matching. Turns the point (*x, *y) by `angle` around (cx, cy). */
static void func_002F0850(float *x, float *y, float cx, float cy, float angle)
{
    float dx = *x - cx;
    float dy = *y - cy;

    *x = dx * f_cos(angle) + dy * f_sin(angle);
    *y = dy * f_cos(angle) + 0.0f - dx * f_sin(angle);
    *x = *x + cx;
    *y = *y + cy;
}

/* A point of the screen (floats) and in GS units (12.4 fixed point). */
typedef struct { float v[4]; } LoadPoint;
typedef struct { int v[4]; } LoadFixed;

/* The packet of one layer: four corners. */
typedef struct {
    u64 tag[3], tex;
    struct { u64 rgbaq, st, xyz; } v[4];
} LoadSprite;

/* The GS position of the point (x, y): the 480-line picture scaled to 448 lines. */
static inline u64 load_xyz(LoadPoint *p, LoadFixed *i)
{
    p->v[2] = 0.0f;
    p->v[3] = 0.0f;
    v4_ftoi4(i, p);
    return (u64)0xFFFE << 32
           | ((u64)(long long)((i->v[1] * 640 / 480 * 448 / 512 - 0xE00) / g_70000154 + 0x7FFF + 1) << 16
              | (u64)(long long)(i->v[0] + 0x7000));
}

#define LERP(t, from, to) ((t) * ((to) - (from)) + (from) + 0.0f)
#define UP_TO_1(x) (1.0f > (x) ? (x) : 1.0f)
#define ST(s, t) ((u64)*(u32 *)&(s) | (u64)*(u32 *)&(t) << 32)

/* How far the layer is in its window, which starts at `start`. */
static inline float layer_progress(const LoadLayer *layer, float start)
{
    return (layer->time - start) / (layer->end - start);
}

/* The square root of that progress (v_sqrt written in place: the root is declared before its operand). */
static inline float layer_progress_root(const LoadLayer *layer, float start)
{
#ifndef SW2E_PC
    float r, x;

    x = layer_progress(layer, start);
    asm {
        .set noreorder
        mfc1 $8, x
        qmtc2 $8, vf1
        vsqrt Q, vf1x
        vwaitq
        cfc2 $8, $vi22
        mtc1 $8, r
        .set reorder
    }
    return r;
#else
    return v_sqrt(layer_progress(layer, start));
#endif
}

/* 0x002F08F0, 0x818 bytes, matching. Fills the sprite packet of `layer` at its current time (four corners:
 * colour, texture coordinates and position); `mirrored` draws the right-hand copy of a 256-wide
 * layer, with the texture flipped. Returns 0 before the layer's window. */
int func_002F08F0(u8 *packet, LoadLayer *layer, int mirrored)
{
    LoadSprite *q = (LoadSprite *)packet;
    float s0, t0, s1, t1, px, py;
    LoadFixed i __attribute__((aligned(16)));
    LoadPoint p __attribute__((aligned(16)));
    float t, x, y, w, h, tw, th, scale, cx, cy, start, angle = 0.0f;
    int alpha;
    u8 *tex = func_00106F10(SW2E_PGET(u8 *, layer->texture));

    s0 = 1.0f / (float)(u32)TEX_W(tex);
    t0 = 1.0f / (float)(u32)TEX_H(tex);
    s1 = (float)(TEX_W(tex) - 1) / (float)func_002F0810(TEX_W(tex));
    t1 = (float)(TEX_H(tex) - 1) / (float)func_002F0810(TEX_H(tex));
    start = layer->start;
    t = UP_TO_1((layer->time - start) / (layer->end - start));
    if (t < 0.0f)
        return 0;
    if (layer->flags & LAYER_EASE)
        t = UP_TO_1(layer_progress_root(layer, start));
    scale = LERP(t, layer->scale_from, layer->scale_to);
    alpha = (int)LERP(t, layer->alpha_from, layer->alpha_to);
    if (alpha > 0x80)
        alpha = 0x80;
    if ((layer->flags & LAYER_FADE_OUT) && 0.5f < t)
        alpha = (int)LERP(1.0f - t, layer->alpha_from, layer->alpha_to);
    tw = (float)(int)TEX_W(tex);
    th = (float)(int)TEX_H(tex);
    w = tw * scale;
    h = th * scale;
    x = LERP(t, layer->x_from, layer->x_to);
    y = LERP(t, layer->y_from, layer->y_to);
    if (layer->flags & LAYER_W512) {
        w = 512.0f;
    } else if (layer->flags & LAYER_W256) {
        w = 256.0f;
    } else {                                       /* scaled around the picture's centre */
        x = x + 0.0f - 0.5f * (w - tw);
        y = y + 0.0f - 0.5f * (h - th);
    }
    if (mirrored)
        x += w;
    cx = 0.5f * w + x + 0.0f;
    cy = 0.5f * h + y + 0.0f;
    if (layer->flags & LAYER_ROTATE) {
        angle = -0.06f * layer->time;
        if (angle < -3.1415927f)
            angle += 6.2831855f;
    }
    px = x;
    py = y;
    func_002F0850(&px, &py, cx, cy, angle);
    p.v[0] = px;
    p.v[1] = py;
    q->v[0].xyz = load_xyz(&p, &i);
    px = x + w;
    py = y;
    func_002F0850(&px, &py, cx, cy, angle);
    p.v[0] = px;
    p.v[1] = py;
    q->v[1].xyz = load_xyz(&p, &i);
    px = x;
    py = y + h;
    func_002F0850(&px, &py, cx, cy, angle);
    p.v[0] = px;
    p.v[1] = py;
    q->v[2].xyz = load_xyz(&p, &i);
    px = x + w;
    py = y + h;
    func_002F0850(&px, &py, cx, cy, angle);
    p.v[0] = px;
    p.v[1] = py;
    q->v[3].xyz = load_xyz(&p, &i);
    q->v[0].st = ST(s0, t0);
    q->v[1].st = ST(s1, t0);
    q->v[2].st = ST(s0, t1);
    q->v[3].st = ST(s1, t1);
    if (mirrored) {
        q->v[1].st = ST(s0, t0);
        q->v[0].st = ST(s1, t0);
        q->v[3].st = ST(s0, t1);
        q->v[2].st = ST(s1, t1);
    }
    q->v[3].rgbaq = q->v[2].rgbaq = q->v[1].rgbaq = q->v[0].rgbaq =
        (u64)(long long)alpha << 24 | (0x808080 | (u64)0x3F800000 << 32);
    return 1;
}
#undef ST

/* 0x002F1110, 0x248 bytes, matching. Sets up the six layers: pictures 0-4 of the pack, then per layer its
 * place, scale, fade and time window (defaults: alpha to 128, scale 1, window 0-60 frames). */
void func_002F1110(LoadingScreen *screen)
{
    u8 *tex;
    LoadLayer *ls;
    int i;
    LoadLayer *wide;

    for (i = 0; i < 6; i++) {
        LoadLayer *l = &SW2E_PGET(LoadLayer *, screen->layers)[i];

        l->alpha_to = 128.0f;
        l->scale_from = 1.0f;
        l->scale_to = 1.0f;
        l->end = 60.0f;
        if (i < 5) {
            SW2E_PSET(l->texture, SW2E_PGET(u8 *, screen->data) + *(int *)(SW2E_PGET(u8 *, screen->data) + 4 + (u32)i * 4));
            func_00106F10(SW2E_PGET(u8 *, l->texture));
        }
        switch (i) {
        case 0:
            l->flags = LAYER_W512;
            l->x_from = 0.0f;
            l->y_from = 316.0f;
            l->x_to = l->x_from;
            l->y_to = l->y_from;
            l->end = 120.0f;
            l->start = 60.0f;
            break;
        case 1:
            l->flags = LAYER_ADDITIVE | LAYER_FADE_OUT | LAYER_W256;   /* 100 */
            l->x_from = 0.0f;
            l->y_from = 328.0f;
            l->x_to = l->x_from;
            l->y_to = l->y_from;
            l->alpha_to = 255.0f;
            l->end = 120.0f;
            l->start = 60.0f;
            break;
        case 2:                                     /* x set after the loop */
            l->flags = LAYER_ADDITIVE | LAYER_FADE_OUT | LAYER_ROTATE | LAYER_LOOP;   /* 99 */
            l->y_from = 284.0f;
            l->y_to = l->y_from;
            l->alpha_to = 255.0f;
            l->end = 105.0f;
            l->start = 60.0f;
            break;
        case 3:
            l->x_from = 128.0f;
            l->y_from = 102.0f;
            l->x_to = l->x_from;
            l->y_to = l->y_from;
            l->scale_from = 2.3f;
            l->scale_to = 2.0f;
            l->end = 50.0f;
            break;
        case 4:
            l->x_from = 258.0f;
            l->y_from = 229.0f;
            l->x_to = l->x_from;
            l->y_to = l->y_from;
            l->scale_from = 1.2f;
            l->end = 90.0f;
            l->start = 60.0f;
            wide = l;
            break;
        }
    }
    tex = func_00106F10(SW2E_PGET(u8 *, wide->texture));             /* layer 2 runs along layer 4's picture */
    ls = SW2E_PGET(LoadLayer *, screen->layers);
    ls[2].x_from = wide->x_to - 64.0f;
    ls[2].x_to = wide->x_to + (float)(int)(TEX_W(tex) - 0x20);
}

/* 0x002F1360, 0x60 bytes, matching. Advances the six layers' time (looping layers restart after `end`). */
void func_002F1360(LoadingScreen *screen)
{
    int i;

    for (i = 0; i < 6; i++) {
        LoadLayer *l = &SW2E_PGET(LoadLayer *, screen->layers)[i];

        l->time = l->time + screen->speed;
        if ((l->flags & LAYER_LOOP) && l->end < l->time)
            l->time = 0.0f;
    }
}

/* 0x002F13C0, 0x138 bytes, matching. Draws one layer (twice for a 256-wide one), with the other blending
 * set around it for LAYER_ADDITIVE layers. */
void func_002F13C0(LoadLayer *layer)
{
    u8 *packet;

    if (layer->flags & LAYER_ADDITIVE) {
        packet = func_001050F0();
        *(u64 *)(packet + 0x10) = 0x48;
        *(u64 *)(packet + 0x18) = 0x43;
        func_00105230(packet, 1);
    }
    packet = func_00105B40(func_00104E70(SW2E_PGET(u8 *, layer->texture), 0x1320, 0x3FFC, 1), 1);
    if (func_002F08F0(packet, layer, 0) != 0)
        func_00105BE0(packet, 1);
    if (layer->flags & LAYER_W256) {
        packet = func_00105B40(func_00104E70(SW2E_PGET(u8 *, layer->texture), 0x1320, 0x3FFC, 1), 1);
        if (func_002F08F0(packet, layer, 1) != 0)
            func_00105BE0(packet, 1);
    }
    if (layer->flags & LAYER_ADDITIVE) {
        packet = func_001050F0();
        *(u64 *)(packet + 0x10) = 0x8000000044ULL;
        *(u64 *)(packet + 0x18) = 0x43;
        func_00105230(packet, 1);
    }
}

/* 0x002F1500, 0x4C bytes, matching. Draws layers 0, 4, 1 and 2 (3 and 5 are not drawn). */
void func_002F1500(LoadingScreen *screen)
{
    func_002F13C0(&SW2E_PGET(LoadLayer *, screen->layers)[0]);
    func_002F13C0(&SW2E_PGET(LoadLayer *, screen->layers)[4]);
    func_002F13C0(&SW2E_PGET(LoadLayer *, screen->layers)[1]);
    func_002F13C0(&SW2E_PGET(LoadLayer *, screen->layers)[2]);
}

/* 0x002F1550, 0x44 bytes, matching. Allocates and clears the six layers. */
void func_002F1550(LoadingScreen *screen)
{
    SW2E_PSET(screen->layers, (LoadLayer *)(func_00102D30(0x138)));
    func_00118850((unsigned char *)(SW2E_PGET(LoadLayer *, screen->layers)), 0x138);
    screen->speed = 1.2f;
}

/* 0x002F15A0, 0x34 bytes, matching. Frees the layers and clears the object. */
void func_002F15A0(LoadingScreen *screen)
{
    func_00102EC0((unsigned char *)(SW2E_PGET(LoadLayer *, screen->layers)));
    func_00118850((unsigned char *)(screen), 0x10);
}

/* 0x002F15E0, 0x78 bytes, matching. Opens the loading screen for `stage` (its pictures: LINKDATA entry
 * 0x5E + stage); the first argument is unused. Called when a battle starts (scene_demo.c). */
void func_002F15E0(u32 unused, int stage)
{
    func_00103000(0);
    func_002F1550(&g_007A2640);
    SW2E_PSET(g_007A2640.data, func_001026D0(1, stage + 0x5E, 0, 1, 0, 0, g_00445AE8, 0x161));
    func_002F1110(&g_007A2640);
    func_00103000(1);
}

/* 0x002F1660, 0x50 bytes, matching. Closes the loading screen if it is open. */
void func_002F1660(void)
{
    LoadingScreen *screen = &g_007A2640;

    if (SW2E_PGET(LoadLayer *, screen->layers) != 0) {
        func_00103000(0);
        func_00102EC0(SW2E_PGET(u8 *, screen->data));
        func_002F15A0(screen);
        func_00103000(1);
    }
}

/* 0x002F16B0, 0x20 bytes, matching. */
void func_002F16B0(void)
{
    func_002F1360(&g_007A2640);
}

/* 0x002F16D0, 0xC0 bytes, matching. Draws the loading screen: a black full-screen rectangle, then the
 * layers. */
void func_002F16D0(void)
{
    u8 *packet = func_00105410();

    *(u64 *)(packet + 0x20) = (u64)(-0xE00 / g_70000154 + 0x8000) << 16 | 0xFFFE00007000ULL;
    *(u64 *)(packet + 0x28) = (u64)(0xE00 / g_70000154 + 0x8000) << 16 | 0xFFFE00009000ULL;
    *(u64 *)(packet + 0x18) = 0x3F80000080000000ULL;
    func_001054B0(packet, 1);
    func_002F1500(&g_007A2640);
}

/* ---- Scene 0x0F -------------------------------------------------------------------------------- */

/* 0x002F1790, 0x3C bytes, matching. Scene 0x0F enter. */
void func_002F1790(void)
{
    func_00101470(1);
    func_001037F0(0);
    g_0069395E = 0;
    g_0045D678 = 0;
    g_0069395C = 1;
}

/* 0x002F17D0, 0x24 bytes, matching. Scene 0x0F leave: closes the loading screen. */
void func_002F17D0(void)
{
    g_0069395E = 0xFF;
    func_002F1660();
}

/* 0x002F1800, 0x11C bytes, matching. Scene 0x0F update: animates the layers; once the loading is done
 * (func_00102960) starts the fade-out, and when it is over leaves (outside a demo, also calls
 * func_001037F0(1)). */
int func_002F1800(void)
{
    func_002F16B0();
    if (g_0045D678 != 0) {
        int open;

        if (g_0069395E == 0 || g_0069395E == 0xFF)
            open = 0;
        else
            open = 1;
        if (!open) {
            if (g_0045D8A0 < 0x18 && g_0045D898 != g_0045D8A0) {
                g_0045D894 = g_0045D898;
                g_0045D898 = g_0045D8A0;
                g_0045D89C = 0x18;
            } else {
                g_0045D894 = g_0045D898;
                g_0045D898 = g_0045D89C;
                g_0045D89C = g_0045D8A0;
            }
            if ((g_00669F60 & 0x10) == 0)
                func_001037F0(1);
            goto done;
        }
    }
    if (func_00102960(0) != 0) {
        func_001B8F60(0, 6, 0x20);
        g_0045D678 = 1;
    }
done:
    return 1;
}

/* 0x002F1920, 0x8 bytes, matching. Scene 0x0F step: empty. */
void func_002F1920(void)
{
}

/* 0x002F1930, 0x1C bytes, matching. Scene 0x0F draw. */
void func_002F1930(void)
{
    func_002F16D0();
}
