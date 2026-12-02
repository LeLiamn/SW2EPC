/*
 * hit_counter.c - the battle HUD's hit counter (combo count) of one player: a label sprite and
 * up to five large digits, with pop, roll, milestone and fade animations.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly; VU0 code read with tools/vu0_c.py). Unknown functions and globals keep neutral
 * names (func_/g_ + address); comments with a question mark are hypotheses.
 */

#define SW2E_FILE_HIT_COUNTER2_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* VU0 micro subroutine 0x70 */

#define Q(b, o) (*(u64 *)((b) + (o)))
#define GREY 0x3F80000080808080ULL          /* RGBAQ: 0x80 grey, alpha 0x80, Q 1 */

/* Per player record at 0x007325E8 + p * 0x2C. */
#define HC_TIMER(r) (*(int *)((r) + 0x04))  /* frames left in the current state */
#define HC_SHOWN(r) (*(int *)((r) + 0x08))  /* the count the digits show */
#define HC_COUNT(r) (*(int *)((r) + 0x0C))  /* the count to reach */
#define HC_HOLD(r) ((r)[0x26])              /* 1: keep the counter shown while in state 3? */
#define HC_STATE(r) ((r)[0x2A])             /* 0 pop in, 1 roll, 2 milestone, 3 hold, 4 fade, 5 off */

/* A screen vertex (XYZ2): x + 1792 and the line-scaled y + 1936 in 12.4 fixed point, z 65534. */
static u64 hc_xyz(float x, float y)
{
    int ix = (int)((x + 1792.0f) * 16.0f);
    int iy = (int)((y * 1.1666666f * 0.5f + 1936.0f) * 16.0f);
    int iz = (int)(65534.0f * 16.0f) >> 4;

    return (u64)(long long)iz << 32 | (u64)(long long)ix | (u64)(long long)iy << 16;
}

/* An RGBAQ value: grey 0x80 with alpha `a`, Q 1. */
static u64 hc_rgbaq(int a)
{
    return (u64)(long long)a << 24 | 0x3F80000000808080ULL;
}

/* The four corners of a w x h quad from (*x, *y), stored at o, o + 0x10, o + 0x20, o + 0x30 of
 * packet `d` in the order the original walks them; leaves (*x, *y) at the opposite corner. */
static void hc_quad(u8 *d, u32 o, float *x, float *y, float w, float h)
{
    Q(d, o) = hc_xyz(*x, *y);
    *x = *x + w;
    Q(d, o + 0x10) = hc_xyz(*x, *y);
    *x = *x - w;
    *y = *y + h;
    Q(d, o + 0x20) = hc_xyz(*x, *y);
    *x = *x + w;
    Q(d, o + 0x30) = hc_xyz(*x, *y);
}

/* The second (overlay) digit packet of a slot hidden: its four corners cleared. */
static void hc_clear_overlay(u8 *d)
{
    Q(d, 0x1BDF0) = 0;
    Q(d, 0x1BE00) = 0;
    Q(d, 0x1BE10) = 0;
    Q(d, 0x1BE20) = 0;
}

/* 0x0026CCD0, 0x2F0C bytes. Updates player p's hit counter: follows the hit count (settings
 * record 0x00669D60 + p * 0x48, +0x90), builds the label sprite (+0x1BB40 of the player's part
 * of the frame's packet buffer) and one digit packet per digit (slots of 0x70 from +0x1BB70,
 * lowest digit in slot 4, with a second digit packet at +0x1BDC0 for rolls and glows), then steps
 * the state timer: pop in (5 frames), roll to the next count (4 frames per step), a glow every 50
 * hits (25 frames), hold (75 frames), fade out (37 frames, then 0x002697C0). */
void func_0026CCD0(int p)
{
    u8 *rec = (u8 *)PS2_PTR(0x007325E8 + p * 0x2C);
    u8 *pk = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x00732500 + *(int *)PS2_PTR(0x70000150) * 4))
             + p * 0x1380;
    int hits = *(int *)PS2_PTR(0x00669D60 + p * 0x48 + 0x90);
    float y = 0.0f;
    float t, a, s, w, h, w2, h2, x, xa, ya, xb, yb;
    int digits, next, n, m, i;
    u8 *d;

    if (*(u32 *)PS2_PTR(0x00669F60) & 2)        /* two-player split screen: lower half for p 1 */
        y = (float)(p == 0 ? 0 : 0xC0);

    if (HC_STATE(rec) == 5) {
        if (HC_COUNT(rec) >= hits) {
            if (hits == 0)
                HC_COUNT(rec) = 1;
            return;
        }
        HC_COUNT(rec) = hits;
        HC_STATE(rec) = 0;
        HC_TIMER(rec) = 5;
    }
    if (HC_STATE(rec) == 3 && HC_COUNT(rec) < hits) {
        HC_COUNT(rec) = hits;
        HC_STATE(rec) = 1;
        HC_TIMER(rec) = 4;
    }
    if (HC_STATE(rec) != 4 && hits == 0) {
        HC_STATE(rec) = 4;
        HC_TIMER(rec) = 0x25;
        return;
    }

    digits = func_001A2970(HC_SHOWN(rec));
    next = HC_SHOWN(rec) + 1;
    if (HC_COUNT(rec) < next)
        next = HC_COUNT(rec);
    n = HC_SHOWN(rec);
    y = y + 157.0f;

    switch (HC_STATE(rec)) {
    case 0:     /* pop in: label and digits shrink from 1.2x to 1x and fade in */
        t = (float)(5 - HC_TIMER(rec)) / 5.0f;
        s = t * 0.2f + 1.0f;
        w = s * 20.0f;
        h = s * 17.0f;
        xa = 408.0f - (w - 20.0f) * 0.5f;
        ya = y - (h - 17.0f) * 0.5f;
        Q(pk, 0x1BB50) = hc_xyz(xa, ya);
        Q(pk, 0x1BB60) = hc_xyz(xa + w, ya + h);
        a = t * 2.0f;
        Q(pk, 0x1BB40) = hc_rgbaq((int)((1.0f < a ? 1.0f : a) * 128.0f));
        s = t * 0.2f + 1.0f;
        w = s * 14.0f;
        h = s * 17.0f;
        x = 408.0f - (w - 14.0f) * 0.5f;
        y = y - (h - 17.0f) * 0.5f;
        for (i = 0; i < digits; i++) {
            d = pk + (4 - i) * 0x70;
            func_001A29C0(n % 10, d + 0x1BB70);
            x = x - 10.0f;
            /* (the original does not step back after the quad: each digit lands w - 10 to the
             * right and h lower than the previous one) */
            hc_quad(d, 0x1BBA0, &x, &y, w, h);
            Q(d, 0x1BB90) = hc_rgbaq((int)(t * 128.0f));
            hc_clear_overlay(d);
            n = n / 10;
        }
        break;

    case 1:     /* roll: changed digits turn in (about Y) over the old ones, which fade out */
        t = (float)(4 - HC_TIMER(rec)) / 4.0f;
        Q(pk, 0x1BB50) = hc_xyz(408.0f, y);
        Q(pk, 0x1BB60) = hc_xyz(428.0f, y + 17.0f);
        Q(pk, 0x1BB40) = GREY;
        s = (1.0f - t) * 0.3f + 1.0f;
        w = s * 14.0f;
        x = 415.0f;
        y = y + 8.5f;
        m = next;
        for (i = 0; i < digits; i++) {
            x = x - 10.0f;
            d = pk + (4 - i) * 0x70;
            if (m % 10 == n % 10) {
                xa = x - 7.0f;
                ya = y - 8.5f;
                hc_quad(d, 0x1BBA0, &xa, &ya, 14.0f, 17.0f);
                Q(d, 0x1BB90) = GREY;
                func_001A29C0(n % 10, d + 0x1BB70);
                hc_clear_overlay(d);
            } else {
                float mat[4][4];
                float hw = w * 0.5f, hh = s * 17.0f * 0.5f, ox, oz;

                /* (VU0) the scratchpad matrix turned about Y by (1 - t) * 90 degrees, applied
                 * to the half-size vector (w / 2, 0, h / 2, 1) */
                vu0_rotate(mat, (float (*)[4])PS2_PTR(0x70000000), (1.0f - t) * 1.5707964f);
                ox = mat[0][0] * hw + mat[1][0] * 0.0f + mat[2][0] * hh + mat[3][0];
                oz = mat[0][2] * hw + mat[1][2] * 0.0f + mat[2][2] * hh + mat[3][2];
                func_001A29C0(m % 10, d + 0x1BDC0);
                Q(d, 0x1BDF0) = hc_xyz(x - ox, y - oz);
                Q(d, 0x1BE00) = hc_xyz(x + oz, y - ox);
                Q(d, 0x1BE10) = hc_xyz(x - oz, y + ox);
                Q(d, 0x1BE20) = hc_xyz(x + ox, y + oz);
                Q(d, 0x1BDE0) = hc_rgbaq((int)(t * 255.0f * t));
                func_001A29C0(n % 10, d + 0x1BB70);
                xa = x - 7.0f;
                ya = y - 8.5f;
                hc_quad(d, 0x1BBA0, &xa, &ya, 14.0f, 17.0f);
                Q(d, 0x1BB90) = hc_rgbaq((int)((1.0f - t) * 128.0f));
            }
            n = n / 10;
            m = m / 10;
        }
        break;

    case 2:     /* milestone: digits swell, a larger copy of each glows and fades */
        t = (float)(0x19 - HC_TIMER(rec)) / 25.0f;
        a = t + 1.0f;
        s = t * t * 3.0f + 1.0f;
        w2 = s * 14.0f;
        h2 = s * 17.0f;
        w = a * 14.0f;
        h = a * 17.0f;
        x = 415.0f;
        y = y + 8.5f;
        for (i = 0; i < digits; i++) {
            d = pk + (4 - i) * 0x70;
            func_001A29C0(n % 10, d + 0x1BB70);
            xa = (x - a * 10.0f) - w * 0.5f;
            ya = y - h * 0.5f;
            hc_quad(d, 0x1BBA0, &xa, &ya, w, h);
            Q(d, 0x1BB90) = GREY;
            func_001A29C0(n % 10, d + 0x1BDC0);
            xb = (xa - w * 0.5f) - w2 * 0.5f;
            yb = (ya - h * 0.5f) - h2 * 0.5f;
            hc_quad(d, 0x1BDF0, &xb, &yb, w2, h2);
            n = n / 10;
            x = xb - w2 * 0.5f;
            y = yb - h2 * 0.5f;
            Q(d, 0x1BDE0) = hc_rgbaq((int)((1.0f - t * t) * 192.0f));
        }
        break;

    case 3:     /* hold: plain digits, label and digits fade over 75 frames */
        t = (float)(0x4B - HC_TIMER(rec)) / 75.0f;
        Q(pk, 0x1BB50) = hc_xyz(408.0f, y);
        Q(pk, 0x1BB60) = hc_xyz(428.0f, y + 17.0f);
        Q(pk, 0x1BB40) = hc_rgbaq((int)((1.0f - t) * 128.0f));
        x = 408.0f;
        for (i = 0; i < digits; i++) {
            d = pk + (4 - i) * 0x70;
            x = x - 10.0f;
            hc_quad(d, 0x1BBA0, &x, &y, 14.0f, 17.0f);
            Q(d, 0x1BB90) = hc_rgbaq((int)((1.0f - t) * 128.0f));
            func_001A29C0(n % 10, d + 0x1BB70);
            x = x - 14.0f;
            hc_clear_overlay(d);
            y = y - 17.0f;
            n = n / 10;
        }
        break;

    case 4:     /* fade: label and digits flash up then out, with a growing copy of each digit */
        t = (float)(0x25 - HC_TIMER(rec)) / 37.0f;
        a = t * 2.0f;
        s = t * t + 1.0f;
        if (1.0f <= a)
            a = 2.0f - a;
        w = s * 14.0f;
        h = s * 17.0f;
        Q(pk, 0x1BB50) = hc_xyz(408.0f, y);
        Q(pk, 0x1BB60) = hc_xyz(428.0f, y + 17.0f);
        Q(pk, 0x1BB40) = hc_rgbaq((int)(a * 128.0f));
        y = y + 8.5f;
        x = 415.0f;
        for (i = 0; i < digits; i++) {
            d = pk + (4 - i) * 0x70;
            xa = (x - 10.0f) - 7.0f;
            ya = y - 8.5f;
            hc_quad(d, 0x1BBA0, &xa, &ya, 14.0f, 17.0f);
            Q(d, 0x1BB90) = hc_rgbaq((int)(a * 128.0f));
            func_001A29C0(n % 10, d + 0x1BB70);
            func_001A29C0(n % 10, d + 0x1BDC0);
            xb = (xa - 7.0f) - w * 0.5f;
            yb = (ya - 8.5f) - h * 0.5f;
            hc_quad(d, 0x1BDF0, &xb, &yb, w, h);
            n = n / 10;
            x = xb - w * 0.5f;
            y = yb - h * 0.5f;
            Q(d, 0x1BDE0) = hc_rgbaq((int)(a * 64.0f * a));
        }
        break;
    }

    if ((*(u32 *)PS2_PTR(0x00669F60) & 0x2800000) == 0
        && (HC_HOLD(rec) != 1 || HC_STATE(rec) != 3)
        && HC_TIMER(rec) > 0
        && --HC_TIMER(rec) == 0) {
        switch (HC_STATE(rec)) {
        case 0:
            HC_STATE(rec) = 1;
            HC_TIMER(rec) = 4;
            break;
        case 1:
            HC_SHOWN(rec) = next;
            if (next % 50 == 0 && next > 0) {
                HC_STATE(rec) = 2;
                HC_TIMER(rec) = 0x19;
            } else if (HC_SHOWN(rec) < HC_COUNT(rec)) {
                HC_TIMER(rec) = 4;
            } else {
                HC_STATE(rec) = 3;
                HC_TIMER(rec) = 0x4B;
            }
            break;
        case 2:
            if (HC_SHOWN(rec) < HC_COUNT(rec)) {
                HC_STATE(rec) = 1;
                HC_TIMER(rec) = 4;
                HC_SHOWN(rec) = HC_COUNT(rec);
            } else {
                HC_STATE(rec) = 3;
                HC_TIMER(rec) = 0x4B;
            }
            break;
        case 3:
            HC_STATE(rec) = 4;
            HC_TIMER(rec) = 0x25;
            break;
        case 4:
            HC_STATE(rec) = 5;
            func_002697C0(p);
            break;
        }
    }
}
