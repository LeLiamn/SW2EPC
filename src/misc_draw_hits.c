/*
 * misc_draw_hits.c - a weapon-vs-body quad hit test, the outlined glyph drawer of the movie
 * subtitles, a battle cut-in sequence and the hand-made layer rules of a second castle map.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MISC_DRAW_HITS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not decompiled yet (arguments from the registers they read). */
int func_00254470(u8 *cam, float *pos, u8 *m, u8 *t);   /* pos 0: the one at 0x0076EC40 */
int func_0020EFF0(float step, u8 *p);
int func_00254A60(u8 *a, u8 *b);
int func_00254C60(u8 *obj, u8 *cam);
int func_00257CD0(u8 *obj);
int func_00258310(u8 *obj, u8 *cam);
int func_002586E0(u8 *obj, u8 *cam);
int func_0017AA80(u8 *cam, int k);

/* ---- 0x0016D780: a weapon quad against a body (weapon.c's neighbours) ---- */

static float min_le(float a, float b)
{
    return a <= b ? a : b;
}

static float max_le(float a, float b)
{
    return a <= b ? b : a;
}

/* Whether the bounding box of the first four 2-D points q[0..3] reaches strictly past the box
 * (x0, y0)-(x1, y1) on every side. */
static int box_around(float q[5][4], float x0, float x1, float y0, float y1)
{
    float lo, hi;

    lo = min_le(q[0][1], min_le(q[1][1], min_le(q[2][1], q[3][1])));
    if (!(lo < y0))
        return 0;
    hi = max_le(q[0][1], max_le(q[1][1], max_le(q[2][1], q[3][1])));
    if (hi <= y1)
        return 0;
    lo = min_le(q[0][0], min_le(q[1][0], min_le(q[2][0], q[3][0])));
    if (!(lo < x0))
        return 0;
    hi = max_le(q[0][0], max_le(q[1][0], max_le(q[2][0], q[3][0])));
    if (hi <= x1)
        return 0;
    return 1;
}

/* Whether one of the four edges q[i]-q[i+1] crosses the rectangle `rc` (x, y, width, height). */
static int edges_cross(const float *rc, float q[5][4])
{
    int i;

    for (i = 0; i < 4; i++) {
        if (func_0016D580(rc, q[i], q[i + 1]) != 0)
            return 1;
    }
    return 0;
}

/* 0x0016D780, 0xB58 bytes. Whether the weapon quad `quad` (five points of 4 floats, the fifth
 * closing it) hits a body standing at `p`: an upright cylinder of height `h` and radius `r`.
 * Seen from the front (x, y) and from the side (z, y), an edge must cross the body's rectangle or
 * the quad must enclose it; then seen from above (x, z), the quad enclosing the body's square
 * gives the hit point quad[0], else an edge touching the circle of radius `r` gives (p.x, p.z,
 * p.z, p.w). The hit point goes to `out`; 1 on a hit. */
int func_0016D780(float h, float r, float *quad, float *p, float *out)
{
    float rc[4], q[5][4], c[4];
    int i;

    /* front view */
    rc[0] = p[0] - r;
    rc[1] = p[1] - h;
    rc[2] = r * 2.0f;
    rc[3] = h;
    for (i = 0; i < 5; i++) {
        q[i][0] = quad[i * 4 + 0];
        q[i][1] = quad[i * 4 + 1];
    }
    if (!edges_cross(rc, q)
        && !box_around(q, rc[0], rc[0] + rc[2], rc[1], rc[1] + rc[3]))
        return 0;

    /* side view */
    rc[0] = p[2] - r;
    for (i = 0; i < 5; i++) {
        q[i][0] = quad[i * 4 + 2];
        q[i][1] = quad[i * 4 + 1];
    }
    if (!edges_cross(rc, q)
        && !box_around(q, rc[0], rc[0] + rc[2], rc[1], rc[1] + rc[3]))
        return 0;

    /* top view */
    for (i = 0; i < 5; i++) {
        q[i][0] = quad[i * 4 + 0];
        q[i][1] = quad[i * 4 + 2];
    }
    if (box_around(q, p[0] - r, p[0] + r, p[2] - r, p[2] + r)) {
        for (i = 0; i < 4; i++)
            ((u32 *)out)[i] = ((u32 *)quad)[i];
        return 1;
    }
    for (i = 0; i < 4; i++)
        ((u32 *)c)[i] = ((u32 *)p)[i];
    c[1] = c[2];
    for (i = 0; i < 4; i++) {
        if (func_0016D3F0(r, c, q[i], q[i + 1]) != 0) {
            for (i = 0; i < 4; i++)
                ((u32 *)out)[i] = ((u32 *)c)[i];
            return 1;
        }
    }
    return 0;
}

/* ---- 0x0017CCE0: the movie subtitles' glyph drawer (text style 5, set at 0x0017D8E0?) ---- */

extern int g_0045D2E0;                   /* (small data) the frame buffer index of the movie */
extern ps2ptr g_0045D2DC;                /* (small data) u32 *: the movie's DMA chain cursor */
extern u32 g_00560810;                   /* the packet buffer's use (gs_packet.c) */

#define G32(g, o) (*(int *)((g) + (o)))
#define F16(f, o) (*(u16 *)((f) + (o)))

/* GS vertex fields: x (pixels) and y (lines) as the original builds them (sign-extended 32-bit
 * values ORed together), texel centres zero-extended, the depth from the text state
 * (0x0056CCBC) in the high word. */
#define GX(x) ((u64)(long long)(int)((x) * 16 + 0x6C00))
#define GY(y) ((u64)(long long)(int)((y) * 16 + 0x7000) << 16)
#define GU(u) ((u64)(u32)((u) * 16 | 8))
#define GV(v) ((u64)(u32)((v) * 16 | 8) << 16)

/* A 0x80-byte packet of the frame's buffer (its start again when full). */
static u8 *take_packet(void)
{
    u32 used = g_00560810;
    u32 base = 0x00500810 + g_0045D2E0 * 0x30000;

    if (used + 0x80 < 0x30000) {
        g_00560810 = used + 0x80;
        return (u8 *)PS2_PTR(base + used);
    }
    return (u8 *)PS2_PTR(base);
}

/* One textured quad: GIF tag (REGLIST, 14 registers: PRIM 0x15C, TEX0, then RGBAQ / UV / XYZ2
 * for four corners), cell (u, v) of size (cell_w, cell_h) of font `f`, drawn at (x, y) size
 * (w, h); then a DMA "ref" tag of 8 quadwords (FLUSHA, DIRECT 8) in the movie's chain. */
static void glyph_quad(u64 tex, u32 rgba, u8 *f, u32 u, u32 v, int x, int y, int w, int h)
{
    u8 *p = take_packet();
    u64 z = (u64)(u32)*(int *)PS2_PTR(0x0056CCBC) << 32;
    u64 c = (u64)rgba | 0x3F80000000000000ULL;
    u32 u1 = F16(f, 0x20) + u, v1 = F16(f, 0x22) + v;
    u32 *t;

    *(u64 *)(p + 0x00) = 0xE400000000008001ULL;
    *(u64 *)(p + 0x08) = 0x0053153153153160ULL;
    *(u64 *)(p + 0x10) = 0x15C;
    *(u64 *)(p + 0x18) = tex;
    *(u64 *)(p + 0x20) = c;
    *(u64 *)(p + 0x38) = c;
    *(u64 *)(p + 0x50) = c;
    *(u64 *)(p + 0x68) = c;
    *(u64 *)(p + 0x28) = GU(u) | GV(v);
    *(u64 *)(p + 0x40) = GV(v) | GU(u1);
    *(u64 *)(p + 0x58) = GU(u) | GV(v1);
    *(u64 *)(p + 0x70) = GU(u1) | GV(v1);
    *(u64 *)(p + 0x30) = z | GX(x) | GY(y);
    *(u64 *)(p + 0x48) = GY(y) | z | GX(x + w);
    *(u64 *)(p + 0x60) = GX(x) | z | GY(y + h);
    *(u64 *)(p + 0x78) = GX(x + w) | GY(y + h) | z;
    t = (u32 *)PS2_PTR(g_0045D2DC);
    t[0] = 0x30000008;
    t[1] = PS2_ADDR(p);
    t[2] = 0x13000000;
    t[3] = 0x51000008;
    g_0045D2DC += 16;
}

/* 0x0017CCE0, 0x8A8 bytes. Draws glyph `g` (text_draw.c's Glyph: +0 here a pointer to an int,
 * +4 the font, +8 the cell, +0xC x, +0x10 y, +0x14 w, +0x18 h, +0x20 RGBA per corner) straight
 * into the movie's DMA chain: when the int at +0 is set, four copies in the second colour
 * 2 pixels around (an outline), then the glyph in the first colour. Nothing when +0 is 0. */
void func_0017CCE0(u8 *g)
{
    u8 *f;
    u32 code, u, v;
    u64 tex;
    int i;

    if (*(u32 *)g == 0)
        return;
    f = (u8 *)PS2_PTR(*(u32 *)(g + 4));
    code = *(u32 *)(g + 8);

    /* the cell's place in its texture */
    if (code & 0x80000000) {
        u16 *cell = (u16 *)((u8 *)PS2_PTR(*(u32 *)(f + 0x10)) + (code & 0x7FFFFFFF) * 4);

        v = cell[1];
        u = cell[0];
    } else if (*(u64 *)(f + 8) == (u64)-1) {
        u = F16(f, 0x20) * (code % F16(f, 0x28));
        v = F16(f, 0x22) * (code / F16(f, 0x28));
    } else {
        u32 k = code % (u32)(F16(f, 0x28) * F16(f, 0x2A));

        u = F16(f, 0x20) * (k % F16(f, 0x28));
        v = F16(f, 0x22) * (k / F16(f, 0x28));
    }

    /* its texture */
    if ((code & 0x80000000) == 0) {
        if (*(u64 *)(f + 8) == (u64)-1 || code < (u32)(F16(f, 0x28) * F16(f, 0x2A)))
            tex = *(u64 *)(f + 0);
        else
            tex = *(u64 *)(f + 8);
    } else if ((code & 0x7FFFFFFF) < 0x191) {
        tex = *(u64 *)(f + 0);
    } else {
        tex = *(u64 *)(f + 8);
    }

    if (*(int *)PS2_PTR(*(u32 *)g) != 0) {
        for (i = 0; i < 4; i++)
            glyph_quad(tex, *(u32 *)(g + 0x24), f, u, v, G32(g, 0xC) - 2 + i % 2 * 4,
                       G32(g, 0x10) - 2 + i / 2 * 4, G32(g, 0x14), G32(g, 0x18));
    }
    glyph_quad(tex, *(u32 *)(g + 0x20), f, u, v, G32(g, 0xC), G32(g, 0x10), G32(g, 0x14),
               G32(g, 0x18));
}

/* ---- 0x00258AC0: a battle cut-in sequence of up to four units (called at 0x001F22C4) ---- */

#define SPAD_D60 (*(int *)PS2_PTR(0x70000D60))
#define SETTINGS_F60 (*(u32 *)PS2_PTR(0x00669F60))
#define CAM_5B4BC0 ((u8 *)PS2_PTR(0x005B4BC0))
#define SEQ_UNIT(s, i) ((u8 *)PS2_PTR(*(u32 *)((s) + 0x38 + (i) * 4)))

/* 0x00258AC0, 0x764 bytes. One frame of a sequence object `s` (+4 / +0x34 camera place
 * indices, +8 step, +0xC timer, +0x1C / +0x20 times, +0x24 phase, +0x38 four unit pointers,
 * +0x5C a float per unit, +0x6D busy, +0x90 a second camera?, +0x150 / +0x5D0 effect slots?):
 * phases 0-7 show an effect, wait, place the camera and the units (phase 4, by how many units
 * take part), then end by putting the camera back and giving the side's units their effects
 * (by the lead unit's kind +0x182). Each frame the units are updated (0x0015EE10, with the step
 * frozen in phases 4-5 and slowed in phase 3). Returns 1. */
int func_00258AC0(u8 *s)
{
    u8 *lead = SEQ_UNIT(s, 0), *u;
    u32 flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    float step;
    int fx_a, fx_b, count, fx_n;
    int tab[4];
    u32 i;
    char kind;

    if (*(u32 *)(s + 0x24) < 5) {
        func_00254470((u8 *)PS2_PTR(func_00254080(0)),
                      (float *)PS2_PTR(0x0076E9C0 + lead[0x14E] * 0x140 + *(int *)(s + 4) * 0x20),
                      lead, lead + 0x40);
        func_0017A920(CAM_5B4BC0);
        func_00254470(CAM_5B4BC0,
                      (float *)PS2_PTR(0x0076EA40 + lead[0x14E] * 0x140 + *(int *)(s + 0x34) * 0x20),
                      lead, lead + 0x40);
        func_0017AC50(CAM_5B4BC0);   /* (a0 still holds 0x005B4BC0 after 0x00254470) */
    }

    kind = lead[0x182];
    step = *(float *)(s + 8);
    if (kind == 2) {
        fx_a = 0x15C;
        fx_b = 0x15E;
    } else if (kind == 1) {
        fx_a = 0x157;
        fx_b = 0x159;
    } else {
        fx_a = 0x152;
        fx_b = 0x154;
    }
    if (func_003E2640(lead) != 0)
        fx_a++;

    /* the effect for the number of units taking part (0x00410B10: 0x164, 0x164, 0x165, 0x166) */
    for (i = 0; i < 4; i++)
        tab[i] = *(int *)PS2_PTR(0x00410B10 + i * 4);
    count = 0;
    for (i = 0; i < 4; i++) {
        if (*(u32 *)(s + 0x38 + i * 4) != 0)
            count++;
    }
    /* (with no unit the original reads the stack word before the table) */
    fx_n = count > 0 ? tab[count - 1] : 0;

    switch (*(u32 *)(s + 0x24)) {
    case 0:
        SPAD_D60 = 5;
        func_001C8620((u8 *)PS2_PTR(0x0072CEB0 + lead[0x14E] * 0x120), fx_a,
                      (u8 *)PS2_PTR(0x005B4D80), 0, 0x324);
        s[0x6D] = 1;
        if (SETTINGS_F60 & 2)
            SETTINGS_F60 |= 0x200;
        (*(int *)(s + 0x24))++;
        *(float *)(s + 0xC) = 0.0f;
        break;
    case 1:
        if (25.0f <= *(float *)(s + 0xC)) {
            (*(int *)(s + 0x24))++;
            *(float *)(s + 0xC) = 0.0f;
        }
        break;
    case 2:
        SPAD_D60 = 7;
        func_001C8620(s + 0x150, fx_n, (u8 *)PS2_PTR(func_002540A0()),
                      0x00410AD0 + *(int *)(s + 4) * 0x10, 0x221);
        (*(int *)(s + 0x24))++;
        *(float *)(s + 0xC) = 0.0f;
        break;
    case 3:
        step = step * 0.054545455f;   /* 3 / 55 */
        func_0020EFF0(*(float *)(s + 8), s + 0x90);
        if (55.0f <= *(float *)(s + 0xC)) {
            (*(int *)(s + 0x24))++;
            *(float *)(s + 0xC) = 0.0f;
        }
        break;
    case 4:
        step = 0.0f;
        func_00258050(s);
        lead = SEQ_UNIT(s, 0);
        if (func_00254550(PS2_ADDR(s)) == 2) {
            if (*(u32 *)(s + 0x38) != 0) {
                for (i = 0; i < 4; i++) {
                    if (*(u32 *)(s + 0x38 + i * 4) != 0) {
                        u = SEQ_UNIT(s, i);
                        *(float *)(s + 0x5C + i * 4) = func_002545C0(u);
                        if (u != lead)
                            func_00254A60(lead, u);
                    }
                }
            }
            func_00254C60(s, CAM_5B4BC0);
        } else {
            func_00257CD0(s);
            func_00258310(s, CAM_5B4BC0);
        }
        s[0x6D] = 1;
        SPAD_D60 = 7;
        func_001C8620(s + 0x5D0, fx_n, (u8 *)PS2_PTR(func_002540A0()), 0x00410AD0, 0x221);
        (*(int *)(s + 0x24))++;
        *(float *)(s + 0xC) = 0.0f;
        if (func_00254550(PS2_ADDR(s)) == 2)
            *(float *)(s + 0xC) = 60.0f;
        break;
    case 5:
        step = 0.0f;
        func_002586E0(s, CAM_5B4BC0);
        if (120.0f <= *(float *)(s + 0xC)) {
            (*(int *)(s + 0x24))++;
            *(float *)(s + 0xC) = 0.0f;
        }
        break;
    case 6:
        *(float *)(s + 0x20) = *(float *)(s + 0x1C) + 15.0f;
        if (SETTINGS_F60 & 2)
            func_0017AA80(CAM_5B4BC0, 0);
        else
            func_0017A920(CAM_5B4BC0);
        /* the camera back to its saved place (0x0076EC60 -> 0x005B4D80..) */
        *(float *)PS2_PTR(0x005B4D80) = *(float *)PS2_PTR(0x0076EC60);
        *(float *)PS2_PTR(0x005B4D84) = *(float *)PS2_PTR(0x0076EC64);
        *(float *)PS2_PTR(0x005B4D8C) = 1.0f;
        *(float *)PS2_PTR(0x005B4D88) = *(float *)PS2_PTR(0x0076EC68);
        *(float *)PS2_PTR(0x005B4D90) = *(float *)PS2_PTR(0x0076EC6C);
        *(float *)PS2_PTR(0x005B4D9C) = 1.0f;
        *(float *)PS2_PTR(0x005B4D94) = *(float *)PS2_PTR(0x0076EC70);
        *(float *)PS2_PTR(0x005B4D98) = *(float *)PS2_PTR(0x0076EC74);
        *(float *)PS2_PTR(0x005B4DE4) = *(float *)PS2_PTR(0x0076EC78);
        *(float *)PS2_PTR(0x005B4DE0) = *(float *)PS2_PTR(0x0076EC7C);
        s[0x6D] = 0;
        *(int *)PS2_PTR(0x0045CC80) = 8;
        SPAD_D60 = 0;
        func_001C8780(fx_b, PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        if (kind == 2) {
            SPAD_D60 = 9;
            *(u32 *)PS2_PTR(0x0072C750 + lead[0x14E] * 8) = PS2_ADDR(
                func_001C8340(0x168, (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x1C0), 0,
                              flag | 0x325));
            *(u32 *)PS2_PTR(0x0072C754 + lead[0x14E] * 8) = PS2_ADDR(
                func_001C8340(0x168, (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x1C0), 0,
                              flag | 0x325));
        } else if (kind == 1) {
            SPAD_D60 = 9;
            *(u32 *)PS2_PTR(0x0072C750 + lead[0x14E] * 8) = PS2_ADDR(
                func_001C8340(0x167, (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x1C0), 0,
                              flag | 0x325));
            *(u32 *)PS2_PTR(0x0072C754 + lead[0x14E] * 8) = 0;
        }
        func_002580C0(s);
        (*(int *)(s + 0x24))++;
        *(float *)(s + 0xC) = 0.0f;
        break;
    case 7:
        if (SETTINGS_F60 & 2)
            SETTINGS_F60 |= 0x200;
        func_00164440(*(float *)(s + 8), 50.0f, (int *)PS2_PTR(0x005B49E0));
        break;
    }

    for (i = 0; i < 4; i++) {
        if (*(u32 *)(s + 0x38 + i * 4) == 0)
            continue;
        u = SEQ_UNIT(s, i);
        func_00150290(u, (const float *)PS2_PTR(0x700000C0), 0);
        if (i != 0 && u[0x14E] < 2) {
            func_00177530(u[0x14E]);
            *(u32 *)(u + 0x13C) &= 4;
        }
        func_0015EE10(step, 1.0f, u);
    }
    func_0020F040((float *)(s + 0x90), (u8 *)PS2_PTR(func_00254080(0)), 0, 0);
    func_001C8A00();
    return 1;
}

/* ---- 0x00191DE0: hand-made layer rules of a second castle map (as func_00191830) ---- */

/* The fixed rectangles of this map (0x00425270..0x00425300, 4 bytes each: x0, z0, x1, z1). */
#define MR(a) ((u8 *)PS2_PTR(a))

/* Sets rectangle `r` to (x0, z0, x1, z1). */
static u8 *rect_set(u8 *r, u8 x0, u8 z0, u8 x1, u8 z1)
{
    r[0] = x0;
    r[1] = z0;
    r[2] = x1;
    r[3] = z1;
    return r;
}

/* 0x00191DE0, 0x6F4 bytes. The hand-made layer rules of a castle map, for bank `bank` when the
 * eye stands on layer `layer` at cell `c`: which layers show (the result: bit per layer, 0x40 the
 * bottom, 0x80 fogged) and which cells of the three layer grids (0x005BF440 + bank * 0x98D0,
 * 0x1E90 bytes per layer) are drawn or hidden, by the rectangles the cell is in. */
int func_00191DE0(int bank, int layer, u8 *c)
{
    u8 *grid = (u8 *)PS2_PTR(0x005BF440) + bank * 0x98D0, r[4];
    int on = 0;

    if (layer >= 1) {
        if (layer == 1) {
            u8 *g1 = grid + 0x1E90, *g2 = grid + 0x3D20;

            func_001914F0(g1, MR(0x004252E8), MR(0x004252D0), c);
            func_001914F0(g1, MR(0x004252E8), MR(0x004252D8), c);
            func_001914F0(g1, MR(0x004252E8), MR(0x004252E0), c);
            func_001914F0(g1, MR(0x004252D0), MR(0x004252D8), c);
            func_001914F0(g1, MR(0x004252D0), MR(0x004252E0), c);
            if (func_00191330(MR(0x004252E8), c) != 0)
                func_00191450(g1, rect_set(r, 0x50, 0x65, 0x64, 0x66));
            if (func_00191330(MR(0x004252B0), c) != 0 || func_00191330(MR(0x00425290), c) != 0) {
                on |= 1;
                func_00191450(grid, MR(0x00425290));
            } else if (func_00191330(MR(0x004252C8), c) != 0
                       || func_00191330(MR(0x004252A8), c) != 0) {
                on |= 1;
                func_00191450(grid, MR(0x004252A8));
            }
            if (func_00191330(MR(0x004252B8), c) != 0 || func_00191330(MR(0x00425298), c) != 0) {
                on |= 1;
                func_00191450(grid, MR(0x00425298));
            }
            if (func_00191330(MR(0x004252C0), c) != 0 || func_00191330(MR(0x004252A0), c) != 0) {
                on |= 1;
                func_00191450(grid, MR(0x004252A0));
            }
            if (func_00191330(MR(0x004252F8), c) != 0) {
                on |= 4;
                func_00191450(g2, rect_set(r, 0x51, 0x5A, 0x62, 0x64));
                /* (the second byte is what the original finds in v0: the 0x64 just stored) */
                func_00191450(g2, rect_set(r, 0x51, 0x64, 0x59, 0x6B));
            } else if (func_00191330(MR(0x00425300), c) != 0) {
                on |= 4;
                func_00191450(g2, rect_set(r, 0x53, 0x64, 0x63, 0x6B));
            }
        } else {
            on = 2;
            func_00191450(grid + 0x1E90, MR(0x004252F8));
            func_00191450(grid + 0x1E90, MR(0x00425300));
        }
        return on;
    }

    on = 0xC0;
    func_001914F0(grid, MR(0x00425270), rect_set(r, 0x50, 0x41, 0x73, 0x5A), c);
    func_001914F0(grid, MR(0x00425270), rect_set(r, 0x5A, 0x5B, 0x73, 0x7D), c);
    func_001914F0(grid, MR(0x00425270), rect_set(r, 0x46, 0x6E, 0x5A, 0x7D), c);
    func_001914F0(grid, MR(0x00425278), rect_set(r, 0x37, 0x6E, 0x73, 0x87), c);
    func_001914F0(grid, MR(0x00425278), rect_set(r, 0x50, 0x4B, 0x5A, 0x5A), c);
    func_001914F0(grid, MR(0x00425278), rect_set(r, 0x5A, 0x4B, 0x73, 0x87), c);
    func_001914F0(grid, MR(0x00425280), rect_set(r, 0x64, 0x5A, 0x7D, 0x7D), c);
    func_001914F0(grid, MR(0x00425280), rect_set(r, 0x41, 0x5B, 0x59, 0x7D), c);
    func_001914F0(grid, MR(0x00425288), rect_set(r, 0x41, 0x4B, 0x59, 0x87), c);
    grid += 0x1E90;
    if (func_00191330(MR(0x00425290), c) != 0) {
        on |= 2;
        func_00191450(grid, MR(0x004252E8));
        func_00191450(grid, MR(0x004252F0));
        if (func_00191330(rect_set(r, 0x53, 0x5B, 0x5A, 0x5D), c) != 0)
            on &= 0x7F;
    } else if (func_00191330(MR(0x00425298), c) != 0) {
        on |= 2;
        func_00191450(grid, MR(0x004252E8));
        func_00191450(grid, MR(0x004252F0));
    } else if (func_00191330(MR(0x004252A0), c) != 0) {
        on |= 2;
        func_00191450(grid, MR(0x004252D8));
        func_00191450(grid, MR(0x004252F0));
        if (func_00191330(rect_set(r, 0x56, 0x67, 0x5A, 0x6D), c) != 0)
            on &= 0x7F;
    } else if (func_00191330(MR(0x004252A8), c) != 0) {
        on |= 2;
        func_00191450(grid, MR(0x004252D0));
        if (func_00191330(rect_set(r, 0x58, 0x67, 0x5C, 0x6D), c) != 0)
            on &= 0x7F;
    }
    return on;
}
