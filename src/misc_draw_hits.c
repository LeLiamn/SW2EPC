/*
 * misc_draw_hits.c - the outlined glyph drawer of the movie subtitles.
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


