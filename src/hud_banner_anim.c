/*
 * hud_banner_anim.c - the 200-frame HUD banner animation (nine letter sprites and a spinning quad).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_HUD_BANNER_ANIM_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

/* The banner state at 0x007325B8: +0 frames left (starts at 200), +4 nine start x, +0x16 nine
 * start y (shorts), +0x28 a value deciding 8 or 9 sprites (letter count?), +0x29 / +0x2A flags
 * that fire func_0024A400 / func_0024A270 once, +0x2B their argument. */
#define BANNER ((u8 *)PS2_PTR(0x007325B8))
#define B_TIMER (*(int *)BANNER)
#define B_X(i) (*(short *)(BANNER + 4 + (i) * 2))
#define B_Y(i) (*(short *)(BANNER + 0x16 + (i) * 2))
/* The sprites' resting x positions (nine shorts). */
#define TAB_X(i) (*(short *)PS2_PTR(0x0040CDA0 + (i) * 2))

#define Q(b, o) (*(u64 *)((b) + (o)))

/* Sprite records in this frame's HUD packet: sprite i at +0x1DEE0 + i * 0x50 (RGBAQ, XYZ top
 * left, XYZ bottom right), its two trail copies at +0x1D940 + i * 0xA0 + k * 0x50; the spinning
 * quad's RGBAQ at +0x1E1D0 and its four corners at +0x1E1E0..+0x1E210. */
#define SPR(b, i) ((b) + (i) * 0x50)
#define TRAIL(b, i, k) ((b) + (i) * 0xA0 + (k) * 0x50)

/* A 480-line y turned into the 448-line screen (integer steps as in the original). */
static int sy(int y)
{
    return y * 640 / 480 * 448 / 512;
}

/* GS XYZ of a sprite corner: x in pixels, y already in screen lines, depth 0xFFFE. */
static u64 sxy(int x, int y)
{
    return (u64)(long long)(x * 16 + 0x7000) | (u64)(long long)(y * 8 + 0x7900) << 16 | 0xFFFE00000000ULL;
}

/* RGBAQ with Q = 1.0, colour rgb and alpha a. */
static u64 rgba(int a, u32 rgb)
{
    return (u64)(long long)a << 24 | 0x3F80000000000000ULL | rgb;
}

/* RGBAQ with Q = 1.0 and the same value in all four bytes. */
static u64 grey(int v)
{
    return (u64)(long long)v << 24 | (u64)(long long)v << 16 | (u64)(long long)v |
           (u64)(long long)v << 8 | 0x3F80000000000000ULL;
}

/* GS XYZ of a float position (VU0 ftoi4: 12.4 fixed point), the depth given in 1/16 steps. */
static u64 xyz16(float x, float y, float z)
{
    int ix = (int)(x * 16.0f), iy = (int)(y * 16.0f), iz = (int)(z * 16.0f);

    return (u64)(long long)(iz >> 4) << 32 | (u64)(long long)ix | (u64)(long long)iy << 16;
}

/* A corner of the spinning quad: field-like position (x, y) moved onto the screen. */
static u64 quad_xyz(float x, float y)
{
    return xyz16(x + 1792.0f, y * 1.1666666f * 0.5f + 1936.0f, 65534.0f - 0.0f);
}

/* The spinning quad: the corner vector (r, 0, r, 1) turned about Y by the angle of phase t
 * (-180..180 degrees as t goes 0..1) with the scratchpad matrix (VU0 0x70, then a vector-matrix
 * product), its four corners around (cx, cy), and its colour. */
static void spin_quad(u8 *b, float cx, float cy, float r, float t, u64 colour)
{
    float m[4][4], v[4], rx, rz;
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i][k] = ((float *)PS2_PTR(0x70000000))[i * 4 + k];
    vu0_rot_y(m, ((t * 360.0f - 180.0f) * 3.1415927f) / 180.0f);
    v[0] = r;
    v[1] = 0.0f;
    v[2] = r;
    v[3] = 1.0f;
    rx = m[0][0] * v[0] + m[1][0] * v[1] + m[2][0] * v[2] + m[3][0] * v[3];
    rz = m[0][2] * v[0] + m[1][2] * v[1] + m[2][2] * v[2] + m[3][2] * v[3];
    Q(b, 0x1E1E0) = quad_xyz(cx - rx, cy - rz);
    Q(b, 0x1E1F0) = quad_xyz(cx + rz, cy - rx);
    Q(b, 0x1E200) = quad_xyz(cx - rz, cy + rx);
    Q(b, 0x1E210) = quad_xyz(cx + rx, cy + rz);
    Q(b, 0x1E1D0) = colour;
}

static void clear_trails(u8 *b, int i)
{
    int k;

    for (k = 0; k < 2; k++) {
        Q(TRAIL(b, i, k), 0x1D950) = 0;
        Q(TRAIL(b, i, k), 0x1D960) = 0;
    }
}

/* A small (34-wide, 0x34-line) sprite corner pair at (x, y). */
static void small_sprite(u8 *s, int o, float x, float y)
{
    Q(s, o) = sxy((int)x, sy((int)y));
    Q(s, o + 0x10) = sxy((int)(x + 34.0f), sy((int)y) + 0x34);
}

/* 0x001F7980, 0x2134 bytes. Runs one frame of the HUD banner animation (200 frames, counted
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
    u8 *b;
    int t, n, i, k;
    float f, g;

    t = B_TIMER;
    if (t < 1) {
        func_001F78E0();
        return;
    }
    B_TIMER = t - 1;
    b = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x00732500 + *(int *)PS2_PTR(0x70000150) * 4));
    n = BANNER[0x28] < 10 ? 8 : 9;

    if (t == 0xA0) {
        if (BANNER[0x2A] == 1) {
            func_0024A270(BANNER[0x2B], BANNER[0x2B]);
            BANNER[0x2A] = 0;
        } else if (BANNER[0x29] == 1) {
            func_0024A400(BANNER[0x2B], BANNER[0x2B]);
            BANNER[0x29] = 0;
        }
    }
    if (t == 0x3C && BANNER[0x29] == 1) {
        func_0024A400(BANNER[0x2B], BANNER[0x2B]);
        BANNER[0x29] = 0;
    }

    if (t < 0x29) {
        /* Last 40 frames: the large sprites fade, the quad spins out. */
        f = (float)(40 - t) / 40.0f;
        for (i = 7; i < n; i++) {
            u8 *s = SPR(b, i);

            Q(s, 0x1DEE0) = rgba((int)((1.0f - f * f) * 128.0f), 0x808080);
            for (k = 0; k < 2; k++) {
                int u = t + 1 + k, v;

                if (u >= 200)
                    u = 200;
                v = (int)((1.0f - (float)(40 - u) / 40.0f) * (float)(0x80 - k * 0x30));
                /* The original writes the sprite's own colour here again (not a trail copy at
                 * +0x1D940 as the other phases do), so the k = 1 value is what stays. */
                Q(s, 0x1DEE0) = grey(v);
            }
        }
        spin_quad(b, (float)TAB_X(8) - 73.0f, 209.5f, f * 96.0f, f,
                  rgba((int)((1.0f - f) * 128.0f), 0x808080));
        for (i = 0; i < 7; i++) {
            u8 *s = SPR(b, i);

            Q(s, 0x1DEE0) = 0x3F80000000808080ULL;
            small_sprite(s, 0x1DEF0, (float)B_X(i), (float)B_Y(i));
            clear_trails(b, i);
        }
    } else if (t < 0x3D) {
        /* Frames 60-41: the small sprites slide from the row (y 196) back to their start places;
         * the large ones move up to 73 pixels left. */
        f = 1.0f - (float)(60 - t) / 20.0f;
        for (i = 0; i < 7; i++) {
            u8 *s = SPR(b, i);
            float x, y;

            Q(s, 0x1DEE0) = rgba((int)(f * 128.0f), 0x808080);
            x = f * (float)TAB_X(i) + (float)B_X(i) * (1.0f - f);
            y = f * 196.0f + (float)B_Y(i) * (1.0f - f);
            small_sprite(s, 0x1DEF0, x, y);
            for (k = 0; k < 2; k++) {
                u8 *tr = TRAIL(b, i, k);
                int u = t + 1 + k;

                if (u >= 200)
                    u = 200;
                g = 1.0f - (float)(60 - u) / 20.0f;
                Q(tr, 0x1D940) = grey((int)(g * (float)(0x80 - k * 0x30)));
                x = g * (float)TAB_X(i) + (float)B_X(i) * (1.0f - g);
                y = g * 196.0f + (float)B_Y(i) * (1.0f - g);
                small_sprite(tr, 0x1D950, x, y);
            }
        }
        g = (1.0f - f) * 2.0f;
        for (i = 7; i < n; i++) {
            u8 *s = SPR(b, i);
            float c = g, x;

            if (c < 0.0f)
                c = 0.0f;
            if (c > 1.0f)
                c = 1.0f;
            x = ((float)TAB_X(i) + 0.0f) - c * 73.0f;
            Q(s, 0x1DEF0) = sxy((int)x, sy(176));
            Q(s, 0x1DF00) = sxy((int)(x + 56.0f), sy(67) + sy(176));
            clear_trails(b, i);
        }
    } else if (t < 0x79) {
        /* Frames 120-61: the quad is hidden. */
        Q(b, 0x1E1E0) = 0;
        Q(b, 0x1E1F0) = 0;
        Q(b, 0x1E200) = 0;
        Q(b, 0x1E210) = 0;
    } else if (t < 0xA1) {
        /* Frames 160-121: the quad spins in, moving from sprite 8's place to sprite 1's. */
        f = (float)(0xA0 - t) / 40.0f;
        spin_quad(b, (float)TAB_X(8) * (1.0f - f) + (float)TAB_X(1) * f, 216.0f, 160.0f, f,
                  rgba((int)((1.0f - f * f) * 128.0f), 0x404040));
        for (i = 7; i < n; i++) {
            u8 *s = SPR(b, i);
            float x = (float)TAB_X(i);

            Q(s, 0x1DEF0) = sxy((int)x, sy(176));
            Q(s, 0x1DF00) = sxy((int)(x + 56.0f), sy(67) + sy(176));
            clear_trails(b, i);
        }
    } else if (t < 0xB5) {
        /* Frames 180-161: the large sprites slide from their start places to y 176, shrinking
         * from 280 x 335 to 56 x 67 (480-line units) and fading in; the small ones step back
         * from resting x + 60 to their resting places. */
        g = (float)(0xB4 - t) / 20.0f;
        f = 1.0f - g;
        for (i = 7; i < n; i++) {
            u8 *s = SPR(b, i);
            float x, y, h;

            Q(s, 0x1DEE0) = rgba((int)(g * 128.0f), 0x808080);
            x = g * (float)TAB_X(i) + (float)B_X(i) * f;
            y = g * 176.0f + (float)B_Y(i) * f;
            Q(s, 0x1DEF0) = sxy((int)x, sy((int)y));
            Q(s, 0x1DF00) = sxy((int)(f * 224.0f + 56.0f + x), sy((int)(f * 268.0f + 67.0f)) + sy((int)y));
            for (k = 0; k < 2; k++) {
                u8 *tr = TRAIL(b, i, k);
                int u = t + 1 + k;

                if (u >= 200)
                    u = 200;
                h = (float)(0xB4 - u) / 20.0f;
                Q(tr, 0x1D940) = rgba((int)(g * (float)(0x80 - k * 0x30)), 0x808080);
                x = h * (float)TAB_X(i) + (float)B_X(i) * (1.0f - h);
                y = h * 176.0f + (float)B_Y(i) * (1.0f - h);
                Q(tr, 0x1D950) = sxy((int)x, sy((int)y));
                Q(tr, 0x1D960) = sxy((int)(f * 224.0f + 56.0f + x), sy((int)(f * 268.0f + 67.0f)) + sy((int)y));
            }
        }
        for (i = 0; i < 7; i++) {
            u8 *s = SPR(b, i);
            float c = 1.0f - g * 2.0f, x;

            if (c < 0.0f)
                c = 0.0f;
            if (c > 1.0f)
                c = 1.0f;
            Q(s, 0x1DEE0) = 0x3F80000080808080ULL;
            x = c * 60.0f + (float)TAB_X(i) + 0.0f;
            Q(s, 0x1DEF0) = sxy((int)x, sy(196));
            Q(s, 0x1DF00) = sxy((int)(x + 34.0f), sy(196) + 0x34);
            clear_trails(b, i);
        }
    } else if (t < 0xC9) {
        /* Frames 200-181: the small sprites slide from their start places into the row (resting
         * x + 60, y 196), fading in, with two trail copies (the trail order is swapped here). */
        f = (float)(200 - t) / 20.0f;
        for (i = 0; i < 7; i++) {
            u8 *s = SPR(b, i);
            float x, y;

            Q(s, 0x1DEE0) = rgba((int)(f * 128.0f), 0x808080);
            x = f * (float)(TAB_X(i) + 60) + (float)B_X(i) * (1.0f - f);
            y = f * 196.0f + (float)B_Y(i) * (1.0f - f);
            small_sprite(s, 0x1DEF0, x, y);
            for (k = 0; k < 2; k++) {
                u8 *tr = TRAIL(b, i, 1 - k);
                int u = t + 1 + k;

                if (u >= 200)
                    u = 200;
                g = (float)(200 - u) / 20.0f;
                Q(tr, 0x1D940) = rgba((int)(g * (float)(0x80 - k * 0x30)), 0x808080);
                x = g * (float)(TAB_X(i) + 60) + (float)B_X(i) * (1.0f - g);
                y = g * 196.0f + (float)B_Y(i) * (1.0f - g);
                small_sprite(tr, 0x1D950, x, y);
            }
        }
    }
}
