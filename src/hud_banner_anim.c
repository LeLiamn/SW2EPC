/*
 * hud_banner_anim.c - the 200-frame HUD banner animation (nine letter sprites and a spinning quad).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_HUD_BANNER_ANIM_C
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* The banner's state. */
typedef struct {
    int left;                /* frames left (starts at 200) */
    short x[9], y[9];        /* where each sprite starts */
    u8 count;                /* below 10: 8 sprites, else 9 */
    u8 fire_a, fire_b;       /* fire func_0024A400 / func_0024A270 once */
    u8 arg;                  /* their argument */
} Banner;
extern u8 g_007325B8[];
extern short g_0040CDA0[];               /* the sprites' resting x */
extern u32 g_00732500[];                 /* packet of each frame (PS2 addresses) */
#define FRAME_SET (*(int *)PS2_PTR(0x70000150))

/* A point of the 640 x 480 screen. */
typedef struct {
    float x, y, z, w;
} ScrPoint;

/* The GS XYZ2 value of a point. */
static inline u64 gs_point(const ScrPoint *at)
{
    int i[4];
    ScrPoint v;

    v4_copy(&v, at);
    v.x += 1792.0f;
    v.y += 1936.0f;
    v.z = 65534.0f - v.z;
    v4_ftoi4(i, &v);
    i[2] >>= 4;
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

/* The same with y squeezed from 384 lines to the 448 of the half height picture. */
static inline u64 screen_point(const ScrPoint *at)
{
    ScrPoint p;
    float y;

    v4_copy(&p, at);
    y = 1.1666666f * p.y;
    p.y = 0.5f * y;
    return gs_point(&p);
}

#define Q(s, o) (*(u64 *)((s) + (o)))

/* RGBAQ: grey 0x80 (0x40), alpha a, Q = 1.0. */
#define ALPHA(a) ((long long)(int)(a) << 24 | 0x3F80000000808080)
#define ALPHA40(a) ((long long)(int)(a) << 24 | 0x3F80000000404040)

/* RGBAQ with Q = 1.0 and the same value in all four bytes. */
static inline u64 grey(long long v)
{
    return v | v << 8 | v << 16 | v << 24 | 0x3F80000000000000;
}

/* A 480 line y on the 448 lines of the picture. */
static inline int hud_y(int y)
{
    return y * 640 / 480 * 448 / 512;
}

static inline int int_min(int a, int b)
{
    return a < b ? a : b;
}

/* x brought into 0..1. */
#ifndef SW2E_PC
static inline float f_clamp(float x, float lo, float hi)
{
    float r;
    float w = x;
    float l = lo;
    float h = hi;

    asm {
        .set noreorder
        max.s r, w, l
        min.s r, r, h
        .set reorder
    }
    return r;
}
#else
static inline float f_clamp(float x, float lo, float hi)
{
    return f_min(f_max(x, lo), hi);
}
#endif
#define unit_clamp(x) f_clamp(x, 0.0f, 1.0f)

/* Sprite i's packet in the HUD's `b` (RGBAQ +0x20, corners +0x30 / +0x40), its trail copy k, and
 * the spinning quad's (RGBAQ +0x20, corners +0x30..+0x60). */
#define SPRITE(b, i) ((b) + (i) * 0x50 + 0x1DEC0)
#define TRAIL(b, i, k) ((b) + (i) * 0xA0 + (k) * 0x50 + 0x1D920)
#define SPINNER(b) ((b) + 0x1E1B0)

/* The two corners of a w x h sprite at (x, y). */
static inline long long corner(int x, int y)
{
    long long q = (long long)(y * 8 + 0x7900) << 16;
    long long r = x * 16 + 0x7000;

    return r | q | 0xFFFELL << 32;
}
static inline void put_sprite(u8 *s, float x, float y, float w, float h)
{
    int hy;

    Q(s, 0x30) = corner((int)x, hud_y((int)y));
    hy = hud_y((int)h);
    Q(s, 0x40) = corner((int)(w + x), hy + hud_y((int)y));
}

#define HIDE_TRAILS(s, k, i) \
    for (k = 0; k < 2; k++) { \
        s = TRAIL(b, i, k); \
        Q(s, 0x30) = 0; \
        Q(s, 0x40) = 0; \
    }

#define SET_POINT(at, x_, y_) \
    at.x = x_; \
    at.y = y_; \
    at.z = 0.0f; \
    at.w = 0.0f

/* The spinning quad around (cx, cy): the corner vector (r, 0, r, 1) turned about Y by the angle
 * of phase t (-180..180 degrees as t goes 0..1). */
#define SPIN_QUAD(s, h, cx, cy, r, t, colour) \
    h = 3.1415927f * (360.0f * t - 180.0f) / 180.0f; \
    v.x = r; \
    v.y = 0.0f; \
    v.z = r; \
    v.w = 1.0f; \
    m4_turn_y(m, (float *)PS2_PTR(0x70000000), h); \
    m4_apply(&v, m, &v); \
    s = SPINNER(b); \
    SET_POINT(at, cx - v.x, cy - v.z); \
    Q(s, 0x30) = screen_point(&at); \
    SET_POINT(at, cx + v.z, cy - v.x); \
    Q(s, 0x40) = screen_point(&at); \
    SET_POINT(at, cx - v.z, cy + v.x); \
    Q(s, 0x50) = screen_point(&at); \
    SET_POINT(at, cx + v.x, cy + v.z); \
    Q(s, 0x60) = screen_point(&at); \
    Q(s, 0x20) = colour

/* 0x001F7980, 0x2140 bytes, matching. Runs one frame of the HUD banner animation (200 frames, counted
 * down at 0x007325B8; when none is running it clears the sprites with func_001F78E0). At frame
 * 160 / 60 it fires the pending func_0024A270 / func_0024A400 call. The phases (frames left):
 * 200-181 the seven small sprites slide from their start places to the row (resting x + 60,
 * y 196) with two fading trail copies; 180-161 the large sprites 7.. slide from their start
 * places to their resting places (y 176), shrinking and fading in, while the small ones step
 * back 60 pixels; 160-121 the quad spins in, moving from sprite 8's place to sprite 1's;
 * 120-61 nothing moves (quad hidden); 60-41 the small sprites slide back to their start places
 * and the large ones move 73 pixels left; 40-1 the quad spins out (growing, fading) and the
 * large sprites fade.
 */
void func_001F7980(void)
{
    Banner *n = (Banner *)g_007325B8;
    u8 *b;
    u8 *s;
    int t;
    int num;
    int i;
    int k;
    int u;
    int c;
    float f;
    float g;
    float x;
    float y;
    float w;
    float h;
    ScrPoint v;
    ScrPoint at;
    float m[16];

    t = n->left;
    if (t <= 0) {
        func_001F78E0();
        return;
    }
    n->left = t - 1;
    b = (u8 *)PS2_PTR(g_00732500[FRAME_SET]);
    num = n->count >= 10 ? 9 : 8;
    if (t == 160) {
        if (n->fire_b == 1) {
            func_0024A270(n->arg, n->arg);
            n->fire_b = 0;
        } else if (n->fire_a == 1) {
            func_0024A400(n->arg, n->arg);
            n->fire_a = 0;
        }
    }
    if (t == 60 && n->fire_a == 1) {
        func_0024A400(n->arg, n->arg);
        n->fire_a = 0;
    }
    if (t <= 40) {
        /* the large sprites fade, the quad spins out */
        f = (float)(40 - t) / 40.0f;
        for (i = 7; num > i; i++) {
            s = SPRITE(b, i);
            Q(s, 0x20) = ALPHA(128.0f * (1.0f - f * f));
            for (k = 0; k < 2; k++) {
                u = int_min(t + 1 + k, 200);
                /* (the original writes the sprite's own colour again, not a trail copy's) */
                Q(s, 0x20) = grey((int)((1.0f - (float)(40 - u) / 40.0f) * (float)(0x80 - k * 0x30)));
            }
        }
        x = (float)g_0040CDA0[8] - 73.0f;
        y = 209.5f;
        c = (int)(128.0f * (1.0f - f));
        SPIN_QUAD(s, h, x, y, 96.0f * f, f, ALPHA(c));
        for (i = 0; i < 7; i++) {
            s = SPRITE(b, i);
            x = (float)n->x[i];
            y = (float)n->y[i];
            Q(s, 0x20) = 0x3F80000000808080;
            put_sprite(s, x, y, 34.0f, 45.0f);
            HIDE_TRAILS(s, k, i)
        }
    } else if (t <= 60) {
        /* the small sprites slide from the row back to their start places, the large ones move
         * 73 pixels left */
        f = 1.0f - (float)(60 - t) / 20.0f;
        for (i = 0; i < 7; i++) {
            s = SPRITE(b, i);
            c = (int)(128.0f * f);
            x = f * (float)g_0040CDA0[i] + (float)n->x[i] * (1.0f - f);
            y = 196.0f * f + (float)n->y[i] * (1.0f - f);
            Q(s, 0x20) = ALPHA(c);
            put_sprite(s, x, y, 34.0f, 45.0f);
            for (k = 0; k < 2; k++) {
                u = int_min(t + 1 + k, 200);
                g = 1.0f - (float)(60 - u) / 20.0f;
                x = g * (float)g_0040CDA0[i] + (float)n->x[i] * (1.0f - g);
                y = 196.0f * g + (float)n->y[i] * (1.0f - g);
                s = TRAIL(b, i, k);
                Q(s, 0x20) = grey((int)(g * (float)(0x80 - k * 0x30)));
                put_sprite(s, x, y, 34.0f, 45.0f);
            }
        }
        g = 2.0f * (1.0f - f);
        for (i = 7; num > i; i++) {
            s = SPRITE(b, i);
            x = (float)g_0040CDA0[i] - 73.0f * unit_clamp(2.0f * (1.0f - f));
            y = 176.0f;
            w = 56.0f;
            h = 67.0f;
            put_sprite(s, x, y, w, h);
            HIDE_TRAILS(s, k, i)
        }
    } else if (t <= 120) {
        /* the quad is hidden */
        s = SPINNER(b);
        Q(s, 0x30) = 0;
        Q(s, 0x40) = 0;
        Q(s, 0x50) = 0;
        Q(s, 0x60) = 0;
    } else if (t <= 160) {
        /* the quad spins in, moving from sprite 8's place to sprite 1's */
        f = (float)(160 - t) / 40.0f;
        x = (float)g_0040CDA0[8] * (1.0f - f) + (float)g_0040CDA0[1] * f;
        y = 216.0f;
        c = (int)(128.0f * (1.0f - f * f));
        SPIN_QUAD(s, h, x, y, 160.0f, f, ALPHA40(c));
        for (i = 7; num > i; i++) {
            s = SPRITE(b, i);
            x = (float)g_0040CDA0[i];
            y = 176.0f;
            w = 56.0f;
            h = 67.0f;
            put_sprite(s, x, y, w, h);
            HIDE_TRAILS(s, k, i)
        }
    } else if (t <= 180) {
        /* the large sprites slide from their start places to y 176, shrinking from 280 x 335 to
         * 56 x 67 and fading in; the small ones step back 60 pixels to their resting places */
        f = (float)(180 - t) / 20.0f;
        for (i = 7; num > i; i++) {
            s = SPRITE(b, i);
            c = (int)(128.0f * f);
            x = f * (float)g_0040CDA0[i] + (float)n->x[i] * (1.0f - f);
            y = 176.0f * f + (float)n->y[i] * (1.0f - f);
            w = 56.0f + 224.0f * (1.0f - f);
            h = 67.0f + 268.0f * (1.0f - f);
            Q(s, 0x20) = ALPHA(c);
            put_sprite(s, x, y, w, h);
            for (k = 0; k < 2; k++) {
                u = int_min(t + 1 + k, 200);
                g = (float)(180 - u) / 20.0f;
                x = g * (float)g_0040CDA0[i] + (float)n->x[i] * (1.0f - g);
                y = 176.0f * g + (float)n->y[i] * (1.0f - g);
                s = TRAIL(b, i, k);
                w = 56.0f + 224.0f * (1.0f - f);
                h = 67.0f + 268.0f * (1.0f - f);
                Q(s, 0x20) = ALPHA(f * (float)(0x80 - k * 0x30));
                put_sprite(s, x, y, w, h);
            }
        }
        for (i = 0; i < 7; i++) {
            s = SPRITE(b, i);
            x = (float)g_0040CDA0[i] + 60.0f * unit_clamp(1.0f - 2.0f * f);
            y = 196.0f;
            Q(s, 0x20) = 0x3F80000080808080;
            put_sprite(s, x, y, 34.0f, 45.0f);
            HIDE_TRAILS(s, k, i)
        }
    } else if (t <= 200) {
        /* the small sprites slide from their start places into the row, 60 pixels right of their
         * resting places, fading in (the trail copies in reverse order) */
        f = (float)(200 - t) / 20.0f;
        for (i = 0; i < 7; i++) {
            s = SPRITE(b, i);
            c = (int)(128.0f * f);
            x = f * (float)(g_0040CDA0[i] + 60) + (float)n->x[i] * (1.0f - f);
            y = 196.0f * f + (float)n->y[i] * (1.0f - f);
            Q(s, 0x20) = ALPHA(c);
            put_sprite(s, x, y, 34.0f, 45.0f);
            for (k = 0; k < 2; k++) {
                u = int_min(t + 1 + k, 200);
                g = (float)(200 - u) / 20.0f;
                x = g * (float)(g_0040CDA0[i] + 60) + (float)n->x[i] * (1.0f - g);
                y = 196.0f * g + (float)n->y[i] * (1.0f - g);
                s = TRAIL(b, i, 1 - k);
                Q(s, 0x20) = ALPHA(g * (float)(0x80 - k * 0x30));
                put_sprite(s, x, y, 34.0f, 45.0f);
            }
        }
    }
}
