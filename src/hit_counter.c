/*
 * hit_counter.c - the battle's big hit counter (up to five large digits near (465, 197) on the
 * 640 x 448 screen, with a label sprite and a second "glow" sprite per digit), animated by a small
 * state machine per player; and the same counter at half size near (408, 157), whose player 1 is
 * drawn in the lower half of a split screen.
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
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern u8 g_00732220[];
extern u32 g_00669F60[];
extern u8 g_00669D60[];                  /* settings; a hit count per player at +0x90 */
extern int g_00669DF0[];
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

#define P64(p, o) (*(u64 *)((p) + (o)))
/* RGBAQ value: grey 0x80, alpha a, Q = 1.0. */
#define ALPHA(a) ((long long)(int)(a) << 24 | 0x3F80000000808080)
#define HC_TIMER(r) (*(int *)((r) + 0x04))
#define HC_SHOWN(r) (*(int *)((r) + 0x08))
#define HC_TARGET(r) (*(int *)((r) + 0x0C))
#define HC_HOLD(r) ((r)[0x26])
#define HC_STATE(r) ((r)[0x2A])

/* The four corners of a w x h sprite from `at`, which ends on the last corner. */
#define PUT_QUAD(s, at, w, h) \
    do { \
        P64(s, 0x30) = screen_point(&at); \
        at.x += w; \
        P64(s, 0x40) = screen_point(&at); \
        at.x -= w; \
        at.y += h; \
        P64(s, 0x50) = screen_point(&at); \
        at.x += w; \
        P64(s, 0x60) = screen_point(&at); \
    } while (0)

/* Moves a point back by half a sprite. */
static inline void half_back(ScrPoint *at, float w, float h)
{
    at->x -= 0.5f * w;
    at->y -= 0.5f * h;
}

/* Four cleared quadwords at +0x30..+0x60 (the low doubleword of each). */
typedef struct { u8 pad[0x30]; unsigned long long q0, x0, q1, x1, q2, x2, q3; } Clear4_2697C0;

/* 0x002697C0, 0xE0 bytes, matching. Clears the two lists' quadword slots of entry `param_1`
 * (the 0x1380-byte records reached through +0x2E0 / +0x2E4) and resets its 0x2C-byte state. */
static void func_002697C0(int param_1)
{
    u8 *r = g_00732220 + param_1 * 0x2C;
    u8 *b = g_00732220;
    int j;
    int k;
    Clear4_2697C0 *c;

    *(u32 *)(r + 0x3CC) = 0;
    r[0x3F2] = 5;
    *(u32 *)(r + 0x3D0) = 1;
    for (j = 0; j < 2; j++) {
        c = (Clear4_2697C0 *)((u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380) + 0x1BB20);
        c->q0 = 0;
        c->q1 = 0;
        for (k = 0; k < 5; k++) {
            c = (Clear4_2697C0 *)((u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380 + k * 0x70) + 0x1BB70);
            c->q0 = 0;
            c->q1 = 0;
            c->q2 = 0;
            c->q3 = 0;
            c = (Clear4_2697C0 *)((u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380 + k * 0x70) + 0x1BDC0);
            c->q0 = 0;
            c->q1 = 0;
            c->q2 = 0;
            c->q3 = 0;
        }
        b += 4;
    }
}

/* 0x00269DF0, 0x2ED8 bytes, matching. Per frame for player p: follows the live hit count (0x00669DF0),
 * writes the counter's sprites (label, one large digit per decimal place and its glow copy) for
 * the current state's animation, then counts the state timer down and moves to the next state
 * (pop in -> count up one by one -> flash every 50 -> shown -> fade out -> hidden, which calls
 * func_002697C0). */
void func_00269DF0(int p)
{
    u8 *r = g_00732220 + p * 0x2C + 0x3C8;
    u8 *pk = (u8 *)PS2_PTR(g_00732500[FRAME_SET]);
    int count = g_00669DF0[0];
    ScrPoint base;         /* the anchor */
    float a;               /* strength */
    float zoom;            /* scale of states 2 and 4 */
    float cw;
    float t;
    ScrPoint v;
    int nxt;
    int i;
    int next;
    ScrPoint o;
    u8 *s;
    float w;
    float h;
    int shown;
    float k;               /* a scale; the width of the glow in states 2 and 4 */
    float m[16];
    float ch;              /* height of the turning digit or of the glow */
    int digits;
    u8 *g;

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
    next = HC_SHOWN(r) + 1 > HC_TARGET(r) ? HC_TARGET(r) : HC_SHOWN(r) + 1;
    nxt = next;
    base.x = 465.0f;
    shown = HC_SHOWN(r);
    base.y = 197.0f;
    base.z = 0.0f;
    base.w = 0.0f;
    switch (HC_STATE(r)) {
    case 0: /* pop in: everything shrinks from 1.2x and fades in */
        t = (float)(5 - HC_TIMER(r)) / 5.0f;
        k = 1.0f + 0.2f * t;
        w = 41.0f * k;
        h = 34.0f * k;
        v4_copy(&v, &base);
        v.x -= 0.5f * (w - 41.0f);
        v.y -= 0.5f * (h - 34.0f);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * f_min(1.0f, 2.0f * t));
        k = 1.0f + 0.2f * t;
        w = 28.0f * k;
        h = 34.0f * k;
        v4_copy(&v, &base);
        v.x -= 0.5f * (w - 28.0f);
        v.y -= 0.5f * (h - 34.0f);
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 20.0f;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            func_001A29C0(shown % 10, s);
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = ALPHA(128.0f * t);
            g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            P64(g, 0x30) = 0;
            P64(g, 0x40) = 0;
            P64(g, 0x50) = 0;
            P64(g, 0x60) = 0;
        }
        break;
    case 1: /* count up: digits that change turn away (glow) while the new one fades in */
        t = (float)(4 - HC_TIMER(r)) / 4.0f;
        w = 41.0f;
        h = 34.0f;
        v4_copy(&v, &base);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = 0x3F80000080808080;
        k = 1.0f + 0.3f * (1.0f - t);
        base.x += 14.0f;
        base.y += 17.0f;
        w = 28.0f * k;
        h = 34.0f * k;
        for (i = 0; digits > i; i++) {
            base.x -= 20.0f;
            if (nxt % 10 == shown % 10) {
                v4_copy(&v, &base);
                cw = 28.0f;
                ch = 34.0f;
                s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
                half_back(&v, cw, ch);
                PUT_QUAD(s, v, cw, ch);
                P64(s, 0x20) = 0x3F80000080808080;
                func_001A29C0(shown % 10, s);
                g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
                P64(g, 0x30) = 0;
                P64(g, 0x40) = 0;
                P64(g, 0x50) = 0;
                P64(g, 0x60) = 0;
            } else {
                k = 1.5707964f * (1.0f - t);
                m4_turn_y(m, (float *)PS2_PTR(0x70000000), k);
                v.x = 0.5f * w;
                v.w = 1.0f;
                v.y = 0.0f;
                v.z = 0.5f * h;
                m4_apply(&o, m, &v);
                g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
                v.x = base.x - o.x;
                v.w = 0.0f;
                v.y = base.y - o.z;
                v.z = base.z;
                func_001A29C0(nxt % 10, g);
                P64(g, 0x30) = screen_point(&v);
                v.x = base.x + o.z;
                v.y = base.y - o.x;
                v.z = base.z;
                v.w = 0.0f;
                P64(g, 0x40) = screen_point(&v);
                v.x = base.x - o.z;
                v.z = base.z;
                v.w = 0.0f;
                v.y = base.y + o.x;
                P64(g, 0x50) = screen_point(&v);
                v.w = 0.0f;
                v.z = base.z;
                v.x = base.x + o.x;
                v.y = base.y + o.z;
                P64(g, 0x60) = screen_point(&v);
                P64(g, 0x20) = ALPHA(255.0f * t * t);
                v4_copy(&v, &base);
                cw = 28.0f;
                ch = 34.0f;
                s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
                func_001A29C0(shown % 10, s);
                half_back(&v, cw, ch);
                PUT_QUAD(s, v, cw, ch);
                P64(s, 0x20) = ALPHA(128.0f * (1.0f - t));
            }
            shown /= 10;
            nxt /= 10;
        }
        break;
    case 2: /* flash on a multiple of 50: digits grow, a glow copy blows up and fades */
        t = (float)(25 - HC_TIMER(r)) / 25.0f;
        a = 1.0f + 3.0f * (t * t);
        k = 28.0f * a;
        ch = 34.0f * a;
        zoom = 1.0f + t;
        w = 28.0f * zoom;
        h = 34.0f * zoom;
        v4_copy(&v, &base);
        v.x += 14.0f;
        v.y += 17.0f;
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 20.0f * zoom;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            func_001A29C0(shown % 10, s);
            half_back(&v, w, h);
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = 0x3F80000080808080;
            half_back(&v, w, h);
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            func_001A29C0(shown % 10, s);
            half_back(&v, k, ch);
            PUT_QUAD(s, v, k, ch);
            P64(s, 0x20) = ALPHA(192.0f * (1.0f - t * t));
            half_back(&v, k, ch);
        }
        break;
    case 3: /* shown: the counter fades out over 75 frames */
        t = (float)(75 - HC_TIMER(r)) / 75.0f;
        w = 41.0f;
        h = 34.0f;
        v4_copy(&v, &base);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * (1.0f - t));
        v4_copy(&v, &base);
        w = 28.0f;
        h = 34.0f;
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 20.0f;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = ALPHA(128.0f * (1.0f - t));
            func_001A29C0(shown % 10, s);
            v.x -= w;
            v.y -= h;
            g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            P64(g, 0x30) = 0;
            P64(g, 0x40) = 0;
            P64(g, 0x50) = 0;
            P64(g, 0x60) = 0;
        }
        break;
    case 4: /* fade out (also the way in after a reset): the glow copy grows */
        t = (float)(37 - HC_TIMER(r)) / 37.0f;
        zoom = 1.0f + t * t;
        a = t;
        a *= 2.0f;
        if (1.0f <= a)
            a = 2.0f - a;
        w = 28.0f;
        h = 34.0f;
        k = w * zoom;
        ch = h * zoom;
        v4_copy(&v, &base);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += 41.0f;
        v.y += 34.0f;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * a);
        v4_copy(&v, &base);
        v.x += 0.5f * w;
        v.y += 0.5f * h;
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 20.0f;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            half_back(&v, w, h);
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = ALPHA(128.0f * a);
            func_001A29C0(shown % 10, s);
            half_back(&v, w, h);
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            func_001A29C0(shown % 10, s);
            half_back(&v, k, ch);
            PUT_QUAD(s, v, k, ch);
            P64(s, 0x20) = ALPHA(64.0f * a * a);
            half_back(&v, k, ch);
        }
        break;
    case 5:
        break;
    }
    if (g_00669F60[0] & 0x2800000)
        return;
    if (HC_HOLD(r) == 1 && HC_STATE(r) == 3)
        return;
    if (HC_TIMER(r) > 0 && --HC_TIMER(r) == 0) {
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
            } else if (HC_SHOWN(r) >= HC_TARGET(r)) {
                HC_STATE(r) = 3;
                HC_TIMER(r) = 0x4B;
            } else {
                HC_TIMER(r) = 4;
            }
            break;
        case 2:
            if (HC_SHOWN(r) >= HC_TARGET(r)) {
                HC_STATE(r) = 3;
                HC_TIMER(r) = 0x4B;
            } else {
                HC_STATE(r) = 1;
                HC_TIMER(r) = 4;
                HC_SHOWN(r) = HC_TARGET(r);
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
        case 5:
            break;
        }
    }
}

/* 0x0026CCD0, 0x2F0C bytes, matching. Updates player p's hit counter: follows the hit count (settings
 * record 0x00669D60 + p * 0x48, +0x90), builds the label sprite (+0x1BB40 of the player's part
 * of the frame's packet buffer) and one digit packet per digit (slots of 0x70 from +0x1BB70,
 * lowest digit in slot 4, with a second digit packet at +0x1BDC0 for rolls and glows), then steps
 * the state timer: pop in (5 frames), roll to the next count (4 frames per step), a glow every 50
 * hits (25 frames), hold (75 frames), fade out (37 frames, then 0x002697C0). */
void func_0026CCD0(int p)
{
    u8 *r = g_00732220 + p * 0x2C + 0x3C8;
    u8 *pk = (u8 *)PS2_PTR(g_00732500[FRAME_SET]);
    int hits = *(int *)((u8 *)g_00669D60 + p * 0x48 + 0x90);
    float y;
    ScrPoint base;         /* the anchor */
    float a;               /* strength */
    float zoom;            /* scale of states 2 and 4 */
    float cw;
    float t;
    ScrPoint v;
    int nxt;
    int i;
    int next;
    ScrPoint o;
    u8 *s;
    float w;
    float h;
    int shown;
    float k;               /* a scale; the width of the glow in states 2 and 4 */
    float m[16];
    float ch;              /* height of the turning digit or of the glow */
    int digits;
    u8 *g;

    y = 0.0f;
    if (g_00669F60[0] & 2)              /* two-player split screen: lower half for player 1 */
        y = p == 0 ? 0 : 0xC0;
    if (HC_STATE(r) == 5) {
        if (HC_TARGET(r) < hits) {
            HC_TARGET(r) = hits;
            HC_STATE(r) = 0;
            HC_TIMER(r) = 5;
        } else {
            if (hits == 0)
                HC_TARGET(r) = 1;
            return;
        }
    }
    if (HC_STATE(r) == 3 && HC_TARGET(r) < hits) {
        HC_TARGET(r) = hits;
        HC_STATE(r) = 1;
        HC_TIMER(r) = 4;
    }
    if (HC_STATE(r) != 4 && hits == 0) {
        HC_STATE(r) = 4;
        HC_TIMER(r) = 0x25;
        return;
    }
    digits = func_001A2970(HC_SHOWN(r));
    next = HC_SHOWN(r) + 1 > HC_TARGET(r) ? HC_TARGET(r) : HC_SHOWN(r) + 1;
    nxt = next;
    base.x = 408.0f;
    shown = HC_SHOWN(r);
    base.y = 157.0f + y;
    base.z = 0.0f;
    base.w = 0.0f;
    switch (HC_STATE(r)) {
    case 0: /* pop in: everything shrinks from 1.2x and fades in */
        t = (float)(5 - HC_TIMER(r)) / 5.0f;
        k = 1.0f + 0.2f * t;
        w = 20.0f * k;
        h = 17.0f * k;
        v4_copy(&v, &base);
        v.x -= 0.5f * (w - 20.0f);
        v.y -= 0.5f * (h - 17.0f);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * f_min(1.0f, 2.0f * t));
        k = 1.0f + 0.2f * t;
        w = 14.0f * k;
        h = 17.0f * k;
        v4_copy(&v, &base);
        v.x -= 0.5f * (w - 14.0f);
        v.y -= 0.5f * (h - 17.0f);
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 10.0f;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            func_001A29C0(shown % 10, s);
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = ALPHA(128.0f * t);
            g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            P64(g, 0x30) = 0;
            P64(g, 0x40) = 0;
            P64(g, 0x50) = 0;
            P64(g, 0x60) = 0;
        }
        break;
    case 1: /* hits up: digits that change turn away (glow) while the new one fades in */
        t = (float)(4 - HC_TIMER(r)) / 4.0f;
        w = 20.0f;
        h = 17.0f;
        v4_copy(&v, &base);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = 0x3F80000080808080;
        k = 1.0f + 0.3f * (1.0f - t);
        base.x += 7.0f;
        base.y += 8.5f;
        w = 14.0f * k;
        h = 17.0f * k;
        for (i = 0; digits > i; i++) {
            base.x -= 10.0f;
            if (nxt % 10 == shown % 10) {
                v4_copy(&v, &base);
                cw = 14.0f;
                ch = 17.0f;
                s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
                half_back(&v, cw, ch);
                PUT_QUAD(s, v, cw, ch);
                P64(s, 0x20) = 0x3F80000080808080;
                func_001A29C0(shown % 10, s);
                g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
                P64(g, 0x30) = 0;
                P64(g, 0x40) = 0;
                P64(g, 0x50) = 0;
                P64(g, 0x60) = 0;
            } else {
                k = 1.5707964f * (1.0f - t);
                m4_turn_y(m, (float *)PS2_PTR(0x70000000), k);
                v.x = 0.5f * w;
                v.w = 1.0f;
                v.y = 0.0f;
                v.z = 0.5f * h;
                m4_apply(&o, m, &v);
                g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
                v.x = base.x - o.x;
                v.w = 0.0f;
                v.y = base.y - o.z;
                v.z = base.z;
                func_001A29C0(nxt % 10, g);
                P64(g, 0x30) = screen_point(&v);
                v.x = base.x + o.z;
                v.y = base.y - o.x;
                v.z = base.z;
                v.w = 0.0f;
                P64(g, 0x40) = screen_point(&v);
                v.x = base.x - o.z;
                v.z = base.z;
                v.w = 0.0f;
                v.y = base.y + o.x;
                P64(g, 0x50) = screen_point(&v);
                v.w = 0.0f;
                v.z = base.z;
                v.x = base.x + o.x;
                v.y = base.y + o.z;
                P64(g, 0x60) = screen_point(&v);
                P64(g, 0x20) = ALPHA(255.0f * t * t);
                v4_copy(&v, &base);
                cw = 14.0f;
                ch = 17.0f;
                s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
                func_001A29C0(shown % 10, s);
                half_back(&v, cw, ch);
                PUT_QUAD(s, v, cw, ch);
                P64(s, 0x20) = ALPHA(128.0f * (1.0f - t));
            }
            shown /= 10;
            nxt /= 10;
        }
        break;
    case 2: /* flash on a multiple of 50: digits grow, a glow copy blows up and fades */
        t = (float)(25 - HC_TIMER(r)) / 25.0f;
        a = 1.0f + 3.0f * (t * t);
        k = 14.0f * a;
        ch = 17.0f * a;
        zoom = 1.0f + t;
        w = 14.0f * zoom;
        h = 17.0f * zoom;
        v4_copy(&v, &base);
        v.x += 7.0f;
        v.y += 8.5f;
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 10.0f * zoom;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            func_001A29C0(shown % 10, s);
            half_back(&v, w, h);
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = 0x3F80000080808080;
            half_back(&v, w, h);
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            func_001A29C0(shown % 10, s);
            half_back(&v, k, ch);
            PUT_QUAD(s, v, k, ch);
            P64(s, 0x20) = ALPHA(192.0f * (1.0f - t * t));
            half_back(&v, k, ch);
        }
        break;
    case 3: /* shown: the counter fades out over 75 frames */
        t = (float)(75 - HC_TIMER(r)) / 75.0f;
        w = 20.0f;
        h = 17.0f;
        v4_copy(&v, &base);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * (1.0f - t));
        v4_copy(&v, &base);
        w = 14.0f;
        h = 17.0f;
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 10.0f;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = ALPHA(128.0f * (1.0f - t));
            func_001A29C0(shown % 10, s);
            v.x -= w;
            v.y -= h;
            g = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            P64(g, 0x30) = 0;
            P64(g, 0x40) = 0;
            P64(g, 0x50) = 0;
            P64(g, 0x60) = 0;
        }
        break;
    case 4: /* fade out (also the way in after a reset): the glow copy grows */
        t = (float)(37 - HC_TIMER(r)) / 37.0f;
        zoom = 1.0f + t * t;
        a = t;
        a *= 2.0f;
        if (1.0f <= a)
            a = 2.0f - a;
        w = 14.0f;
        h = 17.0f;
        k = w * zoom;
        ch = h * zoom;
        v4_copy(&v, &base);
        s = pk + p * 0x1380 + 0x1BB20;
        P64(s, 0x30) = screen_point(&v);
        v.x += 20.0f;
        v.y += 17.0f;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * a);
        v4_copy(&v, &base);
        v.x += 0.5f * w;
        v.y += 0.5f * h;
        for (i = 0; digits > i; i++, shown /= 10) {
            v.x -= 10.0f;
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BB70;
            half_back(&v, w, h);
            PUT_QUAD(s, v, w, h);
            P64(s, 0x20) = ALPHA(128.0f * a);
            func_001A29C0(shown % 10, s);
            half_back(&v, w, h);
            s = pk + p * 0x1380 + (4 - i) * 0x70 + 0x1BDC0;
            func_001A29C0(shown % 10, s);
            half_back(&v, k, ch);
            PUT_QUAD(s, v, k, ch);
            P64(s, 0x20) = ALPHA(64.0f * a * a);
            half_back(&v, k, ch);
        }
        break;
    case 5:
        break;
    }
    if (g_00669F60[0] & 0x2800000)
        return;
    if (HC_HOLD(r) == 1 && HC_STATE(r) == 3)
        return;
    if (HC_TIMER(r) > 0 && --HC_TIMER(r) == 0) {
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
            } else if (HC_SHOWN(r) >= HC_TARGET(r)) {
                HC_STATE(r) = 3;
                HC_TIMER(r) = 0x4B;
            } else {
                HC_TIMER(r) = 4;
            }
            break;
        case 2:
            if (HC_SHOWN(r) >= HC_TARGET(r)) {
                HC_STATE(r) = 3;
                HC_TIMER(r) = 0x4B;
            } else {
                HC_STATE(r) = 1;
                HC_TIMER(r) = 4;
                HC_SHOWN(r) = HC_TARGET(r);
            }
            break;
        case 3:
            HC_STATE(r) = 4;
            HC_TIMER(r) = 0x25;
            break;
        case 4:
            HC_STATE(r) = 5;
            func_002697C0(p);
            break;
        case 5:
            break;
        }
    }
}
