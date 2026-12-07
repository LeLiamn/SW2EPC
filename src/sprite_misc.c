/*
 * sprite_misc.c - assorted 2D sprite drawers (edit screen button sprite, post-battle scrolling
 * background, movie picture) and the map object event dispatcher.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SPRITE_MISC_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* Not decompiled yet: a full-screen sprite set-up (8 register args + 5 stack args; the 12th is
 * read as a byte). */
void func_002CB550(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3,
                   int s0, int s1, int s2, u8 s3, int s4);

#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) the screen's vertical scale */
#define g_70000158 (*(u32 *)PS2_PTR(0x70000158))   /* (scratchpad) the DMA chain's write cursor */

/* A sign-extended 32-bit value, as the original builds the 64-bit GS register words. */
#define SX(v) ((u64)(s64)(int)(v))

/* Screen y (in 640 x 480 units) to a GS Y coordinate (12.4 fixed point, offset 0x8000). */
static int gs_y(int y)
{
    int v = ((y * 0x280) / 0x1E0) * 0x1C0 / 0x200;

    return (v * 0x10 - 0xE00) / g_70000154 + 0x8000;
}

/* 0x003D4D20, 0x360 bytes. Draws texture `index` of the pack `pack` as a sprite at (x, y), depth
 * z, size w x h, texels (u, v) .. (u + tw - 1, v + th - 1), alpha `alpha` (scaled by 0x50 / 0x80
 * when `faded`), colour 0x80 when `lit` else 0x56 (0.675 x 128), drawing context `ctx`. */
void func_003D4D20(u8 *pack, int index, int x, int y, int z, int w, int h, int u, int v,
                   int tw, int th, u8 alpha, int ctx, int lit, int faded)
{
    u8 *tex;
    u8 *prim;
    float scale;
    u32 c;
    u64 zpart;

    if (faded != 0)
        alpha = (u8)((alpha * 0x50) / 0x80);
    if (lit != 0)
        scale = 1.0f;
    else
        scale = 0.675f;
    /* The pack: +8 entry unit, +0x10 + i*8 entry offsets (in units). */
    tex = pack + *(int *)(pack + 8) * *(int *)(pack + index * 8 + 0x10);
    func_00106F10(tex);
    prim = func_00105860(func_00106C50(func_00104AC0(tex, 0x1D00, ctx),
                                       func_00104D00(tex, 0x3FFC, ctx)), 0);
    c = (u32)(scale * 128.0f) & 0xFF;
    /* RGBAQ (Q = 1.0) */
    *(u64 *)(prim + 0x20) = ((u64)alpha << 24) | ((u64)c << 16) | c | (c << 8)
                            | 0x3F80000000000000ULL;
    /* UV of both corners */
    *(u64 *)(prim + 0x28) = SX(u << 4 | 8) | SX(v << 4 | 8) << 16;
    zpart = (u64)(u32)(0xFFFE - z) << 32;
    *(u64 *)(prim + 0x38) = SX((tw - 1 + u) * 0x10 | 8) | SX((th - 1 + v) * 0x10 | 8) << 16;
    /* XYZ2 of both corners */
    *(u64 *)(prim + 0x30) = zpart | SX(x * 0x10 + 0x7000) | SX(gs_y(y)) << 16;
    *(u64 *)(prim + 0x40) = zpart | SX((x + w) * 0x10 + 0x7000) | SX(gs_y(y + h)) << 16;
    func_00105900(prim, ctx);
}

/* 0x00285E50, 0x360 bytes. Post-battle background: the picture `back` over the whole screen,
 * then the texture `scroll` as three bands (y 74-154, 154-234, 234-314) of two 512-pixel-wide
 * sprites scrolling left with `time` (period 0x1400 frames, 0.1 pixel per frame); the right copy
 * moves its left edge one sixteenth of a pixel left to hide the seam. Then the drawing mode is
 * reset and the two packets at 0x00411260 / 0x0041127C are sent. `c` and `d` are not read. */
void func_00285E50(u32 back, u32 scroll, u32 c, int d, int time)
{
    u8 *packet;
    u8 *prim;
    u64 tex;
    float shift, left, right, x;
    int i, half, row;

    (void)c;
    (void)d;
    func_002CB550((int)back, 0, 0, 0, 2, 0x200, 0x180, 0, 0, -1, -1, 0x80, 0);
    packet = func_001050F0();
    *(u64 *)(packet + 0x10) = 0x2CC005FC00AULL;   /* CLAMP? (register 9): region clamp */
    *(u64 *)(packet + 0x18) = 9;
    func_00105390(packet);

    shift = 0.1f * (float)(time % 0x1400);
    tex = func_00104ED0((u8 *)PS2_PTR(scroll), 0x1D00, 0x3FFC);
    left = -shift;
    right = 512.0f - shift;
    for (i = 0; i < 6; i++) {
        prim = func_00105B40(tex, 0);
        half = i / 3;
        x = half != 0 ? right : left;
        row = i % 3;
        if (row == 0) {
            func_002CBE60(prim, 0x80, 0x80, 0x80, 0, 0x80);
            *(u64 *)(prim + 0x28) = 0x80008;
            *(u64 *)(prim + 0x40) = 0x817F8;
            *(u64 *)(prim + 0x58) = 0x3B80008;
            *(u64 *)(prim + 0x70) = 0x3B817F8;
            func_002CBA50(x, 74.0f, x + 512.0f, 154.0f, prim, half != 0);
        } else if (row == 1) {
            func_002CBE60(prim, 0x80, 0x80, 0x80, 0x80, 0x80);
            *(u64 *)(prim + 0x28) = 0x3C80008;
            *(u64 *)(prim + 0x40) = 0x3C817F8;
            *(u64 *)(prim + 0x58) = 0x7780008;
            *(u64 *)(prim + 0x70) = 0x77817F8;
            func_002CBA50(x, 154.0f, x + 512.0f, 234.0f, prim, half != 0);
        } else {
            func_002CBE60(prim, 0x80, 0x80, 0x80, 0x80, 0);
            *(u64 *)(prim + 0x28) = 0x7880008;
            *(u64 *)(prim + 0x40) = 0x78817F8;
            *(u64 *)(prim + 0x58) = 0xB380008;
            *(u64 *)(prim + 0x70) = 0xB3817F8;
            func_002CBA50(x, 234.0f, x + 512.0f, 314.0f, prim, half != 0);
        }
        if (half == 1) {
            *(u64 *)(prim + 0x30) -= 1;   /* the left vertices' XYZ */
            *(u64 *)(prim + 0x60) -= 1;
        }
        func_00105C90(prim);
    }

    packet = func_001050F0();
    *(u64 *)(packet + 0x10) = 0;
    *(u64 *)(packet + 0x18) = 9;
    func_00105390(packet);
    func_002CB500(0x00411260);
    func_002CB500(0x0041127C);
}

/* 0x00396160, 0x268 bytes, matching. Draws the IPU picture `pic` (a PS2 address of an IpuPicture, see
 * ipu_picture.c) of the movie being played: the current movie record (+0x30 picture index, +0x20
 * size in percent) gives a sprite centred on (480, 224) - (pct * 480 / 100, pct * 224 / 100) of
 * size 512 x 448 x pct / 100; the sprite's packet is added to the DMA chain as a REF tag followed
 * by FLUSHA and DIRECTHL 5. */
void func_00396160(u32 pic)
{
    u8 *p = (u8 *)PS2_PTR(pic);
    u8 *movie;
    u8 *header;
    u8 *prim;
    u32 *d;
    int index, pct, x, y;

    movie = func_00397160();
    if (movie == 0)
        return;
    index = *(int *)(movie + 0x30);
    header = (u8 *)PS2_PTR(*(u32 *)(p + 8));
    if (func_003A17A0(index) == 0)
        return;
    func_00143CC0(p, index);
    prim = func_00105860(func_00106CD0(*(int *)(p + 0x10), 0, 0, 0, *(u16 *)(header + 8),
                                       *(u16 *)(header + 10)), 0);
    pct = *(int *)(movie + 0x20);
    x = 0x1E0 - (pct * 0x1E0) / 100;
    y = 0xE0 - (pct * 0xE0) / 100;
    *(u64 *)(prim + 0x30) = SX(x * 0x10 + 0x7000)
                            | SX((y * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
                            | 0xFFFF00000000ULL;
    *(u64 *)(prim + 0x40) = SX(((pct << 9) / 100 + x) * 0x10 + 0x7000)
                            | SX((((pct * 0x1C0) / 100 + (0xE0 - (pct * 0xE0) / 100)) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
                            | 0xFFFF00000000ULL;
    *(u64 *)(prim + 0x20) = 0x3F80000080808080ULL;
    *(u64 *)(prim + 0x28) = 0x80008;
    *(u64 *)(prim + 0x38) = SX((*(u16 *)(header + 8) - 1) * 0x10 | 8)
                            | SX((*(u16 *)(header + 10) - 1) * 0x10 | 8) << 16;

    d = (u32 *)PS2_PTR(g_70000158);
    d[0] = 0x30000005;             /* DMA REF, 5 quadwords */
    d[1] = PS2_ADDR(prim);
    {
        u32 *q = d + 2;

        g_70000158 = PS2_ADDR(q);
        g_70000158 = PS2_ADDR(q + 1);
    }
    d[2] = 0x13000000;             /* VIF FLUSHA */
    d = (u32 *)PS2_PTR(g_70000158);
    g_70000158 = PS2_ADDR(d + 1);
    d[0] = 0x51000005;             /* VIF DIRECTHL 5 */

}
