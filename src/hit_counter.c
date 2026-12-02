/*
 * hit_counter.c - the battle's big hit counter (up to five large digits near (465, 197) on the
 * 640 x 448 screen, with a label sprite and a second "glow" sprite per digit), animated by a small
 * state machine per player.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Counter record (0x2C bytes at 0x007325E8 + p * 0x2C): +0x04 timer (frames left in the state),
 * +0x08 value shown, +0x0C value to reach, +0x26 a flag byte (1 = hold the "done" state?), +0x2A
 * state: 0 pop in, 1 count up one step, 2 flash on a multiple of 50, 3 shown, 4 fade out, 5 hidden.
 * The live count is the int at 0x00669DF0 (settings object +0x90?).
 *
 * Packet (address in the double-buffered table 0x00732500, index = scratchpad 0x70000150), player
 * p at +p * 0x1380: label sprite RGBAQ +0x1BB40, XYZ2 +0x1BB50 / +0x1BB60; digit i (0 = ones) in
 * the 0x70-byte block +0x1BB70 + (4 - i) * 0x70 (RGBAQ +0x20, UVs +0x28.. set by func_001A29C0,
 * XYZ2 +0x30 / +0x40 / +0x50 / +0x60), its glow copy 0x250 bytes further.
 */

#define SW2E_FILE_HIT_COUNTER_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

#define HC_REC(p) ((u8 *)PS2_PTR(0x007325E8 + (p) * 0x2C))
#define HC_TIMER(r) (*(int *)((r) + 0x04))
#define HC_SHOWN(r) (*(int *)((r) + 0x08))
#define HC_TARGET(r) (*(int *)((r) + 0x0C))
#define HC_HOLD(r) (*(u8 *)((r) + 0x26))
#define HC_STATE(r) (*(u8 *)((r) + 0x2A))

#define HC_COUNT (*(int *)PS2_PTR(0x00669DF0))

/* A GS XYZ2 value for screen point (x, y): x + 1792, y * 7/12 + 1936 (half height), 4-bit
 * fixed point; z is always 65534 (VU0 vftoi4 of 65534.0 - 0, shifted back by 4). */
static u64 hc_xyz(float x, float y)
{
    int ix = (int)((x + 1792.0f) * 16.0f);
    int iy = (int)((y * 1.1666666f * 0.5f + 1936.0f) * 16.0f);
    int iz = (int)(65534.0f * 16.0f) >> 4;

    return ((u64)(long long)iz << 32) | (u64)(long long)ix | ((u64)(long long)iy << 16);
}

/* An RGBAQ value: grey 0x80, alpha a, Q = 1.0. */
static u64 hc_rgbaq(int a)
{
    return 0x3F80000000808080ULL | ((u64)(long long)a << 24);
}

/* The four corners of a w x h sprite at (*x, *y) into v + 0x30 .. v + 0x60, computed in the
 * original's order (x + w, - w, + w); leaves *x = right edge, *y = bottom edge. */
static void hc_quad(u8 *v, float *x, float *y, float w, float h)
{
    float px = *x, py = *y;

    *(u64 *)(v + 0x30) = hc_xyz(px, py);
    px = px + w;
    *(u64 *)(v + 0x40) = hc_xyz(px, py);
    px = px - w;
    py = py + h;
    *(u64 *)(v + 0x50) = hc_xyz(px, py);
    px = px + w;
    *(u64 *)(v + 0x60) = hc_xyz(px, py);
    *x = px;
    *y = py;
}

/* Hides a sprite block (its four corners at 0). */
static void hc_clear(u8 *v)
{
    *(u64 *)(v + 0x30) = 0;
    *(u64 *)(v + 0x40) = 0;
    *(u64 *)(v + 0x50) = 0;
    *(u64 *)(v + 0x60) = 0;
}

/* 0x00269DF0, 0x2ED8 bytes. Per frame for player p: follows the live hit count (0x00669DF0),
 * writes the counter's sprites (label, one large digit per decimal place and its glow copy) for
 * the current state's animation, then counts the state timer down and moves to the next state
 * (pop in -> count up one by one -> flash every 50 -> shown -> fade out -> hidden, which calls
 * func_002697C0). */
void func_00269DF0(int p)
{
    u8 *r = HC_REC(p);
    int count = HC_COUNT;
    u8 *buf = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x00732500 + *(int *)PS2_PTR(0x70000150) * 4));
    u8 *base = buf + p * 0x1380;
    int digits, next, shown, nxt, i;
    float t, a, s, w, h, gw, gh, x, y, cx, cy;

    if (HC_STATE(r) == 5) {
        if (HC_TARGET(r) < count) {
            HC_TARGET(r) = count;
            HC_STATE(r) = 0;
            HC_TIMER(r) = 5;
        } else {
            if (count == 0)
                HC_TARGET(r) = 1;
            return;
        }
    }
    if (HC_STATE(r) == 3 && HC_TARGET(r) < count) {
        HC_TARGET(r) = count;
        HC_STATE(r) = 1;
        HC_TIMER(r) = 4;
    }
    if (HC_STATE(r) != 4 && count == 0) {
        HC_STATE(r) = 4;
        HC_TIMER(r) = 0x25;
        return;
    }

    digits = func_001A2970(HC_SHOWN(r));
    next = HC_TARGET(r) < HC_SHOWN(r) + 1 ? HC_TARGET(r) : HC_SHOWN(r) + 1;
    shown = HC_SHOWN(r);
    cx = 465.0f;            /* the anchor (a stack vector the cases reuse) */
    cy = 197.0f;

    switch (HC_STATE(r)) {
    case 0: /* pop in: everything shrinks from 1.2x and fades in */
        t = (float)(5 - HC_TIMER(r)) / 5.0f;
        s = t * 0.2f + 1.0f;
        w = s * 41.0f;
        h = s * 34.0f;
        x = cx - (w - 41.0f) * 0.5f;
        y = cy - (h - 34.0f) * 0.5f;
        *(u64 *)(base + 0x1BB50) = hc_xyz(x, y);
        *(u64 *)(base + 0x1BB60) = hc_xyz(x + w, y + h);
        a = t * 2.0f;
        if (a > 1.0f)
            a = 1.0f;
        *(u64 *)(base + 0x1BB40) = hc_rgbaq((int)(a * 128.0f));
        s = t * 0.2f + 1.0f;
        w = s * 28.0f;
        h = s * 34.0f;
        x = cx - (w - 28.0f) * 0.5f;
        y = cy - (h - 34.0f) * 0.5f;
        for (i = 0; i < digits; i++) {
            u8 *d = base + (4 - i) * 0x70 + 0x1BB70;

            x = x - 20.0f;
            func_001A29C0(shown % 10, d);
            hc_quad(d, &x, &y, w, h);           /* y is not reset per digit (original) */
            *(u64 *)(d + 0x20) = hc_rgbaq((int)(t * 128.0f));
            hc_clear(d + 0x250);
            shown = shown / 10;
        }
        break;

    case 1: { /* count up: digits that change turn away (glow) while the new one fades in */
        float m[4][4], v[4], out[4];
        int k;

        t = (float)(4 - HC_TIMER(r)) / 4.0f;
        x = cx;
        y = cy;
        *(u64 *)(base + 0x1BB50) = hc_xyz(x, y);
        *(u64 *)(base + 0x1BB60) = hc_xyz(x + 41.0f, y + 34.0f);
        *(u64 *)(base + 0x1BB40) = hc_rgbaq(0x80);
        s = (1.0f - t) * 0.3f + 1.0f;
        cx = cx + 14.0f;                        /* 479 */
        cy = cy + 17.0f;                        /* 214 */
        gw = s * 28.0f;
        gh = s * 34.0f;
        nxt = next;
        for (i = 0; i < digits; i++) {
            u8 *d = base + (4 - i) * 0x70 + 0x1BB70;

            cx = cx - 20.0f;
            if (nxt % 10 == shown % 10) {
                x = cx - 28.0f * 0.5f;
                y = cy - 34.0f * 0.5f;
                hc_quad(d, &x, &y, 28.0f, 34.0f);
                *(u64 *)(d + 0x20) = hc_rgbaq(0x80);
                func_001A29C0(shown % 10, d);
                hc_clear(d + 0x250);
            } else {
                /* the old digit's half sizes turned by (1 - t) * 90 degrees about Y */
                for (k = 0; k < 16; k++)
                    m[k >> 2][k & 3] = ((float *)PS2_PTR(0x70000000))[k];
                vu0_rot_y(m, (1.0f - t) * 1.5707964f);
                v[0] = gw * 0.5f;
                v[1] = 0.0f;
                v[2] = gh * 0.5f;
                v[3] = 1.0f;
                for (k = 0; k < 4; k++)
                    out[k] = v[0] * m[0][k] + v[1] * m[1][k] + v[2] * m[2][k] + v[3] * m[3][k];
                func_001A29C0(nxt % 10, d + 0x250);
                *(u64 *)(d + 0x250 + 0x30) = hc_xyz(cx - out[0], cy - out[2]);
                *(u64 *)(d + 0x250 + 0x40) = hc_xyz(cx + out[2], cy - out[0]);
                *(u64 *)(d + 0x250 + 0x50) = hc_xyz(cx - out[2], cy + out[0]);
                *(u64 *)(d + 0x250 + 0x60) = hc_xyz(cx + out[0], cy + out[2]);
                *(u64 *)(d + 0x250 + 0x20) = hc_rgbaq((int)(t * 255.0f * t));
                func_001A29C0(shown % 10, d);
                x = cx - 28.0f * 0.5f;
                y = cy - 34.0f * 0.5f;
                hc_quad(d, &x, &y, 28.0f, 34.0f);
                *(u64 *)(d + 0x20) = hc_rgbaq((int)((1.0f - t) * 128.0f));
            }
            shown = shown / 10;
            nxt = nxt / 10;
        }
        break;
    }

    case 2: /* flash on a multiple of 50: digits grow, a glow copy blows up and fades */
        t = (float)(25 - HC_TIMER(r)) / 25.0f;
        s = t + 1.0f;
        a = t * t * 3.0f + 1.0f;
        gw = a * 28.0f;
        gh = a * 34.0f;
        w = s * 28.0f;
        h = s * 34.0f;
        cx = 479.0f;
        cy = 214.0f;
        for (i = 0; i < digits; i++) {
            u8 *d = base + (4 - i) * 0x70 + 0x1BB70;
            float step = s * 20.0f;

            func_001A29C0(shown % 10, d);
            x = ((cx + 0.0f) - step + 0.0f) - w * 0.5f;
            y = (cy + 0.0f) - h * 0.5f;
            hc_quad(d, &x, &y, w, h);
            *(u64 *)(d + 0x20) = hc_rgbaq(0x80);
            func_001A29C0(shown % 10, d + 0x250);
            x = ((x + 0.0f) - w * 0.5f + 0.0f) - gw * 0.5f;
            y = ((y + 0.0f) - h * 0.5f + 0.0f) - gh * 0.5f;
            hc_quad(d + 0x250, &x, &y, gw, gh);
            shown = shown / 10;
            cx = (x + 0.0f) - gw * 0.5f;
            cy = (y + 0.0f) - gh * 0.5f;
            *(u64 *)(d + 0x250 + 0x20) = hc_rgbaq((int)((1.0f - t * t) * 192.0f));
        }
        break;

    case 3: /* shown: the counter fades out over 75 frames */
        t = (float)(75 - HC_TIMER(r)) / 75.0f;
        *(u64 *)(base + 0x1BB50) = hc_xyz(465.0f, 197.0f);
        *(u64 *)(base + 0x1BB60) = hc_xyz(465.0f + 41.0f, 197.0f + 34.0f);
        *(u64 *)(base + 0x1BB40) = hc_rgbaq((int)((1.0f - t) * 128.0f));
        cx = 465.0f;
        cy = 197.0f;
        for (i = 0; i < digits; i++) {
            u8 *d = base + (4 - i) * 0x70 + 0x1BB70;

            x = cx - 20.0f;
            y = cy;
            hc_quad(d, &x, &y, 28.0f, 34.0f);
            *(u64 *)(d + 0x20) = hc_rgbaq((int)((1.0f - t) * 128.0f));
            func_001A29C0(shown % 10, d);
            cx = x - 28.0f;
            hc_clear(d + 0x250);
            cy = y - 34.0f;
            shown = shown / 10;
        }
        break;

    case 4: /* fade out (also the way in after a reset): the glow copy grows */
        t = (float)(37 - HC_TIMER(r)) / 37.0f;
        a = t * 2.0f;
        s = t * t + 1.0f;
        if (1.0f <= a)
            a = 2.0f - a;
        gw = s * 28.0f;
        gh = s * 34.0f;
        *(u64 *)(base + 0x1BB50) = hc_xyz(465.0f, 197.0f);
        *(u64 *)(base + 0x1BB60) = hc_xyz(465.0f + 41.0f, 197.0f + 34.0f);
        *(u64 *)(base + 0x1BB40) = hc_rgbaq((int)(a * 128.0f));
        cx = 479.0f;
        cy = 214.0f;
        for (i = 0; i < digits; i++) {
            u8 *d = base + (4 - i) * 0x70 + 0x1BB70;

            x = ((cx - 20.0f) + 0.0f) - 28.0f * 0.5f;
            y = (cy + 0.0f) - 17.0f;
            hc_quad(d, &x, &y, 28.0f, 34.0f);
            *(u64 *)(d + 0x20) = hc_rgbaq((int)(a * 128.0f));
            func_001A29C0(shown % 10, d);
            func_001A29C0(shown % 10, d + 0x250);
            x = ((x + 0.0f) - 28.0f * 0.5f + 0.0f) - gw * 0.5f;
            y = ((y + 0.0f) - 17.0f + 0.0f) - gh * 0.5f;
            hc_quad(d + 0x250, &x, &y, gw, gh);
            shown = shown / 10;
            cx = (x + 0.0f) - gw * 0.5f;
            cy = (y + 0.0f) - gh * 0.5f;
            *(u64 *)(d + 0x250 + 0x20) = hc_rgbaq((int)(a * 64.0f * a));
        }
        break;
    }

    if ((*(u32 *)PS2_PTR(0x00669F60) & 0x2800000) != 0)
        return;
    if (HC_HOLD(r) == 1 && HC_STATE(r) == 3)
        return;
    if (HC_TIMER(r) <= 0)
        return;
    if (--HC_TIMER(r) != 0)
        return;
    switch (HC_STATE(r)) {
    case 0:
        HC_STATE(r) = 1;
        HC_TIMER(r) = 4;
        break;
    case 1:
        HC_SHOWN(r) = next;
        if (next % 50 == 0 && next > 0) {
            HC_STATE(r) = 2;
            HC_TIMER(r) = 0x19;
        } else if (HC_SHOWN(r) < HC_TARGET(r)) {
            HC_TIMER(r) = 4;
        } else {
            HC_STATE(r) = 3;
            HC_TIMER(r) = 0x4B;
        }
        break;
    case 2:
        if (HC_SHOWN(r) < HC_TARGET(r)) {
            HC_STATE(r) = 1;
            HC_TIMER(r) = 4;
            HC_SHOWN(r) = HC_TARGET(r);
        } else {
            HC_STATE(r) = 3;
            HC_TIMER(r) = 0x4B;
        }
        break;
    case 3:
        HC_STATE(r) = 4;
        HC_TIMER(r) = 0x25;
        break;
    case 4:
        HC_STATE(r) = 5;
        func_002697C0(p);
        HC_TARGET(r) = count;
        break;
    }
}
