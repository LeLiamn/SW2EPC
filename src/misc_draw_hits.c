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

/* ---- 0x0017CCE0: the movie subtitles' glyph drawer (text style 5, set at 0x0017D8E0) ---- */

extern int g_0045D2E0;                   /* (small data) the frame buffer index of the movie */
extern ps2ptr g_0045D2DC;                /* (small data) u32 *: the movie's DMA chain cursor */
extern u32 g_00560810[];                 /* the packet buffer's use (gs_packet.c) */
extern u8 g_00500810[2][0x30000];        /* the frames' packet buffers */

/* A font, a character to draw and the text state (text_draw.c). */
typedef struct {
    u64 tex0[2];             /* the second is -1 when there is one texture */
    ps2ptr cells;            /* +0x10 u16 *: each cell's position (u, v), or 0: a grid */
    u32 count;
    ps2ptr widths;
    u32 pad;
    u16 cell_w;              /* +0x20 */
    u16 cell_h;
    u16 draw_w;
    u16 draw_h;
    u16 columns;             /* +0x28 */
    u16 rows;                /* +0x2A per texture */
} Font;
typedef struct {
    ps2ptr outline;          /* here int *: the glyph is drawn outlined when it is not 0 */
    ps2ptr font;             /* +4 Font * */
    u32 code;                /* +8 the cell (bit 31: from the font's table) */
    int x, y;                /* +0xC */
    int w, h;                /* +0x14 */
    int layer;
    u8 colour[4][4];         /* +0x20 RGBA */
} Glyph;
typedef struct {
    ps2ptr custom;
    int colour[4];
    int outline;
    int style;
    int depth;               /* 0x0056CCBC */
} TextState;
extern TextState g_0056CCA0[];

#define FONT(g) ((Font *)PS2_PTR((g)->font))
#define FONT_CELLS(f) ((u16 *)PS2_PTR((f)->cells))

/* GS vertex fields: x (pixels) and y (lines) sign-extended, texel centres zero-extended, the
 * depth from the text state in the high word. */
#define GX(x) ((u64)(int)((x) * 16 + 0x6C00))
#define GY(y) ((u64)(int)((y) * 16 + 0x7000) << 16)
#define GZ ((u64)st->depth << 32)
#define XYZ(x, y) (GZ | (GX(x) | GY(y)))
#define XYZ_YX(x, y) (GZ | (GY(y) | GX(x)))
#define GU(u) ((u64)(u32)((u) * 16 | 8))
#define GV(v) ((u64)(u32)((v) * 16 | 8) << 16)

/* A corner colour with Q = 1.0. */
#define COLOUR(g, c)                                                            \
    ((u64)(g)->colour[c][0] | (u64)(g)->colour[c][1] << 8                       \
     | (u64)(g)->colour[c][2] << 16 | (u64)(g)->colour[c][3] << 24 | (u64)0x3F800000 << 32)

/* The texture holding a cell. */
static inline u64 glyph_tex(const Font *f, u32 code)
{
    u32 n = f->columns * f->rows;

    if (code & 0x80000000) {
        if ((code & 0x7FFFFFFF) < 0x191)
            return f->tex0[0];
    } else {
        if (f->tex0[1] == (u64)-1)
            return f->tex0[0];
        if (code < n)
            return f->tex0[0];
    }
    return f->tex0[1];
}

#pragma inline_depth(4)
/* A 0x80-byte packet of the frame's buffer (its start again when full). */
static inline u8 *take_packet(u32 size, int frame)
{
    u32 used = g_00560810[0];
    u32 end = used + size;

    if (end >= 0x30000)
        return g_00500810[frame];
    g_00560810[0] = end;
    return (u8 *)PS2_PTR(used + PS2_ADDR(g_00500810[frame]));
}

/* A textured quad's packet: GIF tag (REGLIST, 14 registers), PRIM 0x15C, TEX0; the four corners'
 * RGBAQ / UV / XYZ2 are left to the caller. */
static inline u8 *open_quad(u64 tex)
{
    u8 *p = take_packet(0x80, g_0045D2E0);

    *(u64 *)(p + 0x00) = 0xE400000000008001ULL;
    *(u64 *)(p + 0x08) = 0x0053153153153160ULL;
    *(u64 *)(p + 0x10) = 0x15C;
    *(u64 *)(p + 0x18) = tex;
    return p;
}

/* A DMA "ref" tag of 8 quadwords (FLUSHA, DIRECT 8) in the movie's chain. */
static inline void chain_quad(u8 *p)
{
    u32 *t = (u32 *)PS2_PTR(g_0045D2DC);

    t[0] = 0x30000008;
    t[1] = PS2_ADDR(p);
    g_0045D2DC = PS2_ADDR(t + 2);
    *(u32 *)PS2_PTR(g_0045D2DC) = 0x13000000;
    g_0045D2DC = PS2_ADDR((u32 *)PS2_PTR(g_0045D2DC) + 1);
    *(u32 *)PS2_PTR(g_0045D2DC) = 0x51000008;
    g_0045D2DC = PS2_ADDR((u32 *)PS2_PTR(g_0045D2DC) + 1);
}

/* 0x0017CCE0, 0x8A8 bytes, matching. Draws glyph `g` straight into the movie's DMA chain: when the int
 * at `outline` is set, four copies in the second colour 2 pixels around, then the glyph in the
 * first colour. Nothing when `outline` is 0. */
void func_0017CCE0(Glyph *g)
{
    u32 u;
    TextState *st;
    u32 v;
    int outline;
    int i;
    int x;
    int y;
    u64 tex;
    u8 *p;
    Font *f;
    u32 code;
    u32 n;
    u8 *q;

    st = g_0056CCA0;
    if (g->outline == 0)
        return;
    outline = *(int *)PS2_PTR(g->outline);
    code = g->code;
    f = FONT(g);

    /* the cell's place in its texture */
    if (code & 0x80000000) {
        u = FONT_CELLS(f)[(code & 0x7FFFFFFF) * 2];
        v = FONT_CELLS(f)[(code & 0x7FFFFFFF) * 2 + 1];
    } else if (f->tex0[1] == (u64)-1) {
        u = f->cell_w * (code % f->columns);
        v = f->cell_h * (code / f->columns);
    } else {
        u = f->cell_w * (code % (f->columns * f->rows) % f->columns);
        v = f->cell_h * (code % (f->columns * f->rows) / f->columns);
    }

    n = f->columns * f->rows;
    if (code & 0x80000000) {
        if ((code & 0x7FFFFFFF) < 0x191) {
            tex = f->tex0[0];
            goto found;
        }
    } else {
        if (f->tex0[1] == (u64)-1) {
            tex = f->tex0[0];
            goto found;
        }
        if (code < n) {
            tex = f->tex0[0];
            goto found;
        }
    }
    tex = f->tex0[1];
found:

    if (outline != 0) {
        for (i = 0; i < 4; i++) {
            x = g->x - 2 + i % 2 * 4;
            y = g->y - 2 + i / 2 * 4;
            p = open_quad(tex);
            *(u64 *)(p + 0x20) = COLOUR(g, 1);
            *(u64 *)(p + 0x38) = COLOUR(g, 1);
            *(u64 *)(p + 0x50) = COLOUR(g, 1);
            *(u64 *)(p + 0x68) = COLOUR(g, 1);
            *(u64 *)(p + 0x28) = GU(u) | GV(v);
            *(u64 *)(p + 0x40) = GV(v) | GU(FONT(g)->cell_w + u);
            *(u64 *)(p + 0x58) = GU(u) | GV(FONT(g)->cell_h + v);
            *(u64 *)(p + 0x70) = GU(FONT(g)->cell_w + u) | GV(FONT(g)->cell_h + v);
            *(u64 *)(p + 0x30) = XYZ(x, ((int)y));
            *(u64 *)(p + 0x48) = XYZ_YX(((int)x) + g->w, ((int)y));
            *(u64 *)(p + 0x60) = XYZ(x, ((int)y) + g->h);
            *(u64 *)(p + 0x78) = XYZ(((int)x) + g->w, y + g->h);
            chain_quad(p);
        }
    }
    q = open_quad(tex);
    *(u64 *)(q + 0x20) = COLOUR(g, 0);
    *(u64 *)(q + 0x38) = COLOUR(g, 0);
    *(u64 *)(q + 0x50) = COLOUR(g, 0);
    *(u64 *)(q + 0x68) = COLOUR(g, 0);
    *(u64 *)(q + 0x28) = GU(u) | GV(v);
    *(u64 *)(q + 0x40) = GV(v) | GU(FONT(g)->cell_w + u);
    *(u64 *)(q + 0x58) = GU(u) | GV(FONT(g)->cell_h + v);
    *(u64 *)(q + 0x70) = GU(FONT(g)->cell_w + u) | GV(FONT(g)->cell_h + v);
    *(u64 *)(q + 0x30) = XYZ(g->x, g->y);
    *(u64 *)(q + 0x48) = XYZ_YX(g->x + g->w, g->y);
    *(u64 *)(q + 0x60) = XYZ(g->x, g->y + g->h);
    *(u64 *)(q + 0x78) = XYZ(g->x + g->w, g->y + g->h);
    chain_quad(q);
}
