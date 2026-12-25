/*
 * text_draw.c - drawing text (original source file unknown, probably the start of font.c, whose
 * name the code right after it passes; 0x00144080-0x00147574).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * A font (0x004053C0) is a texture of fixed-size cells (one or two textures: the second one holds
 * the cells after the first page), with an optional table of cell positions and of character
 * widths. Each character is one textured sprite (gs_packet.c), drawn in one of six styles:
 * a quad with a colour per corner, flat, with a shadow, outlined (two kinds), or by a callback.
 * The text state (0x0056CCA0) holds the style, the colours (indices into the palette at
 * 0x004248F0, alphas apart), the scales (20.0 = the font's size), the line height and the
 * depth.
 *
 * In a string, "[NN" sets the colour NN, "]" goes back to the state's colours, TAB moves to the
 * next tab stop, LF starts a new line, 0xF0 + a letter draws a button icon, and the lead byte of a
 * two-byte character is shown as '@'.
 *
 * Screen coordinates: x is in pixels from the left (x * 16 + 0x7000), y in 480-line units scaled
 * to the 448 lines of the display (y * 640 / 480 * 448 / 512) and halved for a field.
 */

#define SW2E_FILE_TEXT_DRAW_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Flag bytes the original tests as one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
typedef struct {
    unsigned char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} UBits8;

#define SBIT(lv, n) (((Bits8 *)&(lv))->f##n)
#define UBIT(lv, n) (((UBits8 *)&(lv))->f##n)
typedef unsigned long long u64;

#define g_70000154 (*(int *)PS2_PTR(0x70000154))          /* 1 or 2 (field mode?) */

/* A font. */
typedef struct {
    u64 tex0[2];             /* the second is -1 when there is one texture */
    ps2ptr cells;            /* +0x10 u16 *: each cell's position (u, v), or 0: a grid from ' ' */
    u32 count;               /* +0x14 characters in the grid */
    ps2ptr widths;           /* +0x18 u8 *: each character's width, or 0 */
    u32 pad;
    u16 cell_w;              /* +0x20 */
    u16 cell_h;
    u16 draw_w;              /* +0x24 the size drawn at scale 20 */
    u16 draw_h;
    u16 columns;             /* +0x28 */
    u16 rows;                /* +0x2A per texture */
} Font;

#define FONT_CELLS(f) ((u16 *)PS2_PTR((f)->cells))
#define FONT_WIDTHS(f) ((u8 *)PS2_PTR((f)->widths))
/* A cell from func_00145FB0 may carry bit 31 (a table entry): on the PS2 the address it gives
 * falls in kseg0, a mirror of the same RAM; on the PC it is masked off. */
#ifdef SW2E_PC
#define CELL(c) ((c) & 0x7FFFFFFF)
#else
#define CELL(c) (c)
#endif

/* A character to draw. */
typedef struct {
    int kind;                /* (icons: unused) */
    Font *font;              /* +4 */
    u32 code;                /* +8 the cell (bit 31: from the font's table), or the icon */
    int x, y;                /* +0xC */
    int w, h;                /* +0x14 */
    int layer;               /* +0x1C */
    u8 colour[4][4];         /* +0x20 RGBA for each corner */
    int drawn;               /* +0x30 characters drawn so far */
} Glyph;

/* The text state (0x0056CCA0). */
typedef struct {
    ps2ptr custom;               /* style 5: void (Glyph *g), a code address */
    int colour[4];           /* 0x0056CCA4 palette indices, one per corner */
    int outline;             /* 0x0056CCB4 */
    int style;               /* 0x0056CCB8 0-5 */
    int depth;               /* 0x0056CCBC */
    float scale_x;           /* 0x0056CCC0 20.0 = the font's size */
    float scale_y;
    u8 alpha[4];             /* 0x0056CCC8 */
    u8 line_h;               /* 0x0056CCCC */
    u8 pad[2];
    u8 flags;                /* 0x0056CCCF 1 fixed width, 2 12-pixel steps */
} TextState;
extern TextState g_0056CCA0;

extern Font g_004053C0;                  /* the font */
extern u8 g_004248F0[][4];               /* the palette */
extern void (*g_00424950[6])(Glyph *g);  /* the styles */
extern int g_00405420[8][2];             /* the outline's eight offsets */

int func_00146D80(const u8 *text, int *w, int *h);

/* A y coordinate scaled to the display's lines. */
#define SCREEN_Y(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 512)

/* A vertex position (x in pixels, y in display lines), with `st` the text state. */
#define XYZ(x, sy)                                                              \
    ((u64)(0xFFFE - st->depth) << 32                                            \
     | ((u64)((x) * 16 + 0x7000)                                                \
        | (u64)(((sy) * 16 - 0xE00) / g_70000154 + 0x8000) << 16))

/* A texture position (texel centres), from int or unsigned coordinates. */
#define UV(u, v) ((u64)(int)((u) << 4 | 8) | (u64)(int)((v) << 4 | 8) << 16)
#define UV_U32(u, v) ((u64)(u32)((u) << 4 | 8) | (u64)(u32)((v) << 4 | 8) << 16)
/* The same as UV; the original computes it again after a loop that has its own copy. */
#define UV_AGAIN(u, v) UV((u32)(u), (u32)(v))

/* A sum the original adds in this order. */
#define PLUS(a, b) ((int)((a) + (u32)(b)))

/* The colour of corner `c` with Q = 1.0; the same at half alpha; one from four values. */
#define Q_ONE ((u64)0x3F800000 << 32)
#define COLOUR(g, c)                                                            \
    ((u64)(g)->colour[c][0] | (u64)(g)->colour[c][1] << 8                       \
     | (u64)(g)->colour[c][2] << 16 | (u64)(g)->colour[c][3] << 24 | Q_ONE)
#define COLOUR_HALF(g, c)                                                       \
    ((u64)(g)->colour[c][0] | (u64)(g)->colour[c][1] << 8                       \
     | (u64)(g)->colour[c][2] << 16 | (u64)0x40 << 24 | Q_ONE)
static inline u64 rgbaq(int r, int g, int b, int a)
{
    return (u64)r | (u64)g << 8 | (u64)b << 16 | (u64)a << 24 | Q_ONE;
}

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

/* The position of a cell in its texture. */
#define GLYPH_CELL(f, code, u, v)                                               \
    if ((code) & 0x80000000) {                                                  \
        u = FONT_CELLS(f)[((code) & 0x7FFFFFFF) * 2];                           \
        v = FONT_CELLS(f)[((code) & 0x7FFFFFFF) * 2 + 1];                       \
    } else if ((f)->tex0[1] == (u64)-1) {                                       \
        u = (f)->cell_w * ((code) % (f)->columns);                              \
        v = (f)->cell_h * ((code) / (f)->columns);                              \
    } else {                                                                    \
        u = (f)->cell_w * ((code) % ((f)->columns * (f)->rows) % (f)->columns); \
        v = (f)->cell_h * ((code) % ((f)->columns * (f)->rows) / (f)->columns); \
    }
static inline void glyph_cell(const Font *f, u32 code, int *u, int *v)
{
    GLYPH_CELL(f, code, *u, *v)
}
static inline void glyph_cell_u32(const Font *f, u32 code, u32 *u, u32 *v)
{
    GLYPH_CELL(f, code, *u, *v)
}

/* 0x00144080, 0x4C0 bytes, matching. Style 0: a quad with a colour per corner. Only two of its four
 * positions are written (as in the original). */
void func_00144080(Glyph *g)
{
    TextState *st;
    u8 *p;
    u32 u;
    u32 v;

    st = &g_0056CCA0;
    p = func_00105B40(glyph_tex(g->font, g->code), 0);
    *(u64 *)(p + 0x20) = COLOUR(g, 0);
    *(u64 *)(p + 0x38) = COLOUR(g, 1);
    *(u64 *)(p + 0x50) = COLOUR(g, 2);
    *(u64 *)(p + 0x68) = COLOUR(g, 3);
    *(u64 *)(p + 0x30) = XYZ(g->x, SCREEN_Y(g->y + 1));
    /* (x read through volatile: the original loads it before the width) */
    *(u64 *)(p + 0x78) = XYZ(g->w + *(volatile int *)&g->x, SCREEN_Y(g->h) + SCREEN_Y(g->y + 1));
    glyph_cell_u32(g->font, g->code, &u, &v);
    *(u64 *)(p + 0x28) = UV_U32(u, v);
    *(u64 *)(p + 0x40) = UV_U32(g->font->cell_w + u, v);
    *(u64 *)(p + 0x58) = UV_U32(u, g->font->cell_h - 1 + v);
    *(u64 *)(p + 0x70) = UV_U32(g->font->cell_w + u, g->font->cell_h - 1 + v);
    func_00105BE0(p, g->layer);
}

/* 0x00144540, 0x3E0 bytes, matching. Style 1: a flat sprite of the first corner's colour. */
void func_00144540(Glyph *g)
{
    int u;
    int v;
    TextState *st;
    u8 *p;
    Font *f;
    u32 code;

    st = &g_0056CCA0;
    code = g->code;
    f = g->font;
    glyph_cell(f, code, &u, &v);
    p = func_00105860(glyph_tex(f, code), 0);
    *(u64 *)(p + 0x20) = COLOUR(g, 0);
    *(u64 *)(p + 0x28) = UV(u, v);
    *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
    *(u64 *)(p + 0x30) = XYZ(g->x, SCREEN_Y(g->y + 1));
    *(u64 *)(p + 0x40) = XYZ(g->w + g->x, SCREEN_Y(g->h) + SCREEN_Y(g->y + 1));
    func_00105900(p, g->layer);
}

/* 0x00144920, 0x400 bytes, matching. Style 2: a black shadow (2 pixels right, 2 lines down, in the
 * layer above), then the character in the first corner's colour. */
void func_00144920(Glyph *g)
{
    u64 tex;
    int i;
    int u;
    int v;
    int d;
    TextState *st;
    u8 *p;
    Font *f;
    u32 code;
    int x;
    int y;

    st = &g_0056CCA0;
    code = g->code;
    f = g->font;
    tex = glyph_tex(f, code);
    glyph_cell(f, code, &u, &v);
    for (i = 0, d = 0; i < 2; i++, d += 2) {
        p = func_00105860(tex, 0);
        x = g->x + 2 - d;
        y = g->y + 3 - d;
        *(u64 *)(p + 0x20) = rgbaq(g->colour[0][0] * i, g->colour[0][1] * i,
                                     g->colour[0][2] * i, g->colour[0][3]);
        *(u64 *)(p + 0x28) = UV(u, v);
        *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
        *(u64 *)(p + 0x30) = XYZ(x, SCREEN_Y(y));
        *(u64 *)(p + 0x40) = XYZ(g->w + x, SCREEN_Y(g->h) + SCREEN_Y(y));
        func_00105900(p, i == 0 ? g->layer + 1 : g->layer);
    }
}

/* 0x00144D20, 0xB78 bytes, matching. Style 3: an outline of the second corner's colour (at half
 * alpha: four copies 2 pixels around, two stretched ones), then the character. */
void func_00144D20(Glyph *g)
{
    u64 tex;
    int i;
    int x;
    int u;
    int v;
    TextState *st;
    int y;
    u8 *p;
    Font *f;
    u32 code;

    st = &g_0056CCA0;
    code = g->code;
    f = g->font;
    tex = glyph_tex(f, code);
    glyph_cell(f, code, &u, &v);
    for (i = 0; i < 4; i++) {
        x = g->x - 2 + i % 2 * 4;
        y = g->y - 1 + i / 2 * 4;
        p = func_00105860(tex, 0);
        *(u64 *)(p + 0x20) = COLOUR_HALF(g, 1);
        *(u64 *)(p + 0x28) = UV(u, v);
        *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
        *(u64 *)(p + 0x30) = XYZ(x, SCREEN_Y(y));
        *(u64 *)(p + 0x40) = XYZ(g->w + x, SCREEN_Y(g->h) + SCREEN_Y(y));
        func_00105900(p, g->layer);
    }
    p = func_00105860(tex, 0);
    *(u64 *)(p + 0x20) = COLOUR_HALF(g, 1);
    *(u64 *)(p + 0x28) = UV_AGAIN(u, v);
    *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
    *(u64 *)(p + 0x30) = XYZ(g->x - 2, SCREEN_Y(g->y - 1));
    *(u64 *)(p + 0x40) = XYZ(PLUS(g->w + 4, g->x - 2), SCREEN_Y(g->h + 4) + SCREEN_Y(g->y - 1));
    func_00105900(p, g->layer);
    p = func_00105860(tex, 0);
    *(u64 *)(p + 0x20) = COLOUR(g, 1);
    *(u64 *)(p + 0x20) = COLOUR_HALF(g, 1);
    *(u64 *)(p + 0x28) = UV_AGAIN(u, v);
    *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
    *(u64 *)(p + 0x30) = XYZ(g->x - 1, SCREEN_Y(g->y));
    *(u64 *)(p + 0x40) = XYZ(PLUS(g->w + 2, g->x - 1), SCREEN_Y(g->h + 2) + SCREEN_Y(g->y));
    func_00105900(p, g->layer);
    p = func_00105860(tex, 0);
    *(u64 *)(p + 0x20) = COLOUR(g, 0);
    *(u64 *)(p + 0x28) = UV_AGAIN(u, v);
    *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
    *(u64 *)(p + 0x30) = XYZ(g->x, SCREEN_Y(g->y + 1));
    *(u64 *)(p + 0x40) = XYZ(g->w + g->x, SCREEN_Y(g->h) + SCREEN_Y(g->y + 1));
    func_00105900(p, g->layer + 1);
}

/* 0x001458A0, 0x664 bytes, matching. Style 4: an outline of the second corner's colour (eight copies
 * around, offsets at 0x00405420), then the character one pixel right, in the layer above. */
void func_001458A0(Glyph *g)
{
    u64 tex;
    int u;
    int v;
    int i;
    TextState *st;
    int x;
    int y;
    u8 *p;
    Font *f;
    u32 code;

    st = &g_0056CCA0;
    code = g->code;
    f = g->font;
    tex = glyph_tex(f, code);
    glyph_cell(f, code, &u, &v);
    for (i = 0; i < 8; i++) {
        x = g->x + g_00405420[i][0];
        y = g->y + g_00405420[i][1] + 1;
        p = func_00105860(tex, 0);
        *(u64 *)(p + 0x20) = COLOUR(g, 1);
        *(u64 *)(p + 0x28) = UV(u, v);
        *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
        *(u64 *)(p + 0x30) = XYZ(x, SCREEN_Y(y));
        *(u64 *)(p + 0x40) = XYZ(g->w + x, SCREEN_Y(g->h) + SCREEN_Y(y));
        func_00105900(p, g->layer);
    }
    p = func_00105860(tex, 0);
    *(u64 *)(p + 0x20) = COLOUR(g, 0);
    *(u64 *)(p + 0x28) = UV_AGAIN(u, v);
    *(u64 *)(p + 0x38) = UV(g->font->cell_w + u, g->font->cell_h - 1 + v);
    *(u64 *)(p + 0x30) = XYZ(g->x + 1, SCREEN_Y(g->y));
    *(u64 *)(p + 0x40) = XYZ(PLUS(g->w, g->x + 1), SCREEN_Y(g->h) + SCREEN_Y(g->y));
    func_00105900(p, g->layer + 1);
}

/* 0x00145F10, 0x34 bytes, matching. Style 5: the callback. */
void func_00145F10(Glyph *g)
{
    ps2ptr *c = &g_0056CCA0.custom;

    if (g_0056CCA0.custom != 0)
        ((void (*)(Glyph *))PS2_FUNC(*c))(g);
}

/* 0x00145F50, 0x58 bytes, matching. Before a string: the alpha blending (ALPHA_2 = 0x44), except for
 * style 5. */
void func_00145F50(int layer)
{
    if (g_0056CCA0.style != 5) {
        u8 *p = func_001050F0();

        *(u64 *)(p + 0x10) = 0x44;
        *(u64 *)(p + 0x18) = 0x43;
        func_00105230(p, layer);
    }
}

/* 0x00145FB0, 0x3C bytes, matching. A character's cell: from ' ' in a grid (0xFF past its end), or the
 * table's entry (bit 31). */
u32 func_00145FB0(Font *f, u32 c)
{
    if (f->cells != 0)
        return c | 0x80000000;
    c -= 0x20;
    if (c >= f->count)
        return 0xFF;
    return c;
}
/* 0x00145FF0, 0x27C bytes, matching. Draws a button icon (`code` = the letter after 0xF0, minus '@');
 * icons 8, 10 and 15 are twice as wide. */
void func_00145FF0(Glyph *g)
{
    TextState *st = &g_0056CCA0;

    switch (g->code) {
    case 0:
        func_001A5890(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 1:
        func_001A5B50(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 2:
        func_001A55D0(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 3:
        func_001A5E10(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 4:
        func_001A6910(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 5:
        func_001A6BD0(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 6:
        func_001A6E90(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 7:
        func_001A7150(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 8:
        func_001A7410(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w * 2, (u32)g->h);
        break;
    case 10:
        func_001A74D0(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w * 2, (u32)g->h);
        break;
    case 12:
        func_001A6650(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 13:
        func_001A6390(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 14:
        func_001A60D0(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w, (u32)g->h);
        break;
    case 15:
        func_001A76E0(g->x, g->y, st->depth, g->colour[0][3], g->layer,
                      (u32)g->w * 2, (u32)g->h);
        break;
    }
}

/* Whether a byte leads a two-byte (Shift-JIS) character. */
#define IS_LEAD(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xEF) \
                    || ((c) >= 0xFA && (c) <= 0xFC))

/* 0x00146270, 0x8C8 bytes, matching. Draws a string at (`x`, `y`) in layer `layer`: '[nn' sets the four
 * corners to a palette colour and ']' back to the state's, 0xF0 leads an icon, a two-byte
 * character shows as '@'. */
typedef struct { u8 v[4]; } Rgba146;
#define CORNER(k) (*(Rgba146 *)g.colour[k])
#define PALETTE(k) (*(Rgba146 *)g_004248F0[k])
static inline float scale_of(int w, float s)
{
    return (float)w * s / 20.0f;
}
void func_00146270(const u8 *text, int x, int y, int layer, int kind)
{
    Glyph g;
    int cw;
    float sx;
    TextState *t;
    int ch;
    int start;
    float sy;
    u8 *p;
    int c;
    u32 one;

    sx = g_0056CCA0.scale_x;
    g.kind = kind;
    g.y = y;
    g.layer = layer;
    g.drawn = 0;
    sy = g_0056CCA0.scale_y;
    g.x = x;
    t = &g_0056CCA0;
    p = (u8 *)text;
    g.font = &g_004053C0;
    cw = (u16)((float)g.font->draw_w * sx / 20.0f);
    ch = (u16)((float)g.font->draw_h * sy / 20.0f);
    CORNER(0) = PALETTE(g_0056CCA0.colour[0]);
    g.colour[0][3] = g_0056CCA0.alpha[0];
    CORNER(1) = PALETTE(g_0056CCA0.colour[1]);
    g.colour[1][3] = g_0056CCA0.alpha[1];
    CORNER(2) = PALETTE(g_0056CCA0.colour[2]);
    g.colour[2][3] = g_0056CCA0.alpha[2];
    CORNER(3) = PALETTE(g_0056CCA0.colour[3]);
    g.colour[3][3] = g_0056CCA0.alpha[3];
    if (g_0056CCA0.style == 3 || t->style == 4 || t->style == 5) {
        CORNER(1) = PALETTE(t->outline);
        g.colour[1][3] = t->alpha[1];
    }
    func_00145F50(layer);
    for (; (c = *p) != 0; p++) {
        switch (c) {
        case '\n':
            g.x = x;
            g.y += t->line_h;
            break;
        case '\t': {
            int tab = ((int)sx >> 1) * 4;

            g.x = tab * ((g.x + tab - 1) / tab);
            break;
        }
        case '[': {
            int n = (p[1] - '0') * 10;

            p += 2;
            n += *p - '0';
            CORNER(0) = CORNER(1) = CORNER(2) = CORNER(3) = PALETTE(n);
            g.colour[0][3] = t->alpha[0];
            g.colour[1][3] = t->alpha[1];
            g.colour[2][3] = t->alpha[2];
            g.colour[3][3] = t->alpha[3];
            break;
        }
        case ']':
            CORNER(0) = PALETTE(t->colour[0]);
            CORNER(1) = PALETTE(t->colour[1]);
            CORNER(2) = PALETTE(t->colour[2]);
            CORNER(3) = PALETTE(t->colour[3]);
            g.colour[0][3] = t->alpha[0];
            g.colour[1][3] = t->alpha[1];
            g.colour[2][3] = t->alpha[2];
            g.colour[3][3] = t->alpha[3];
            break;
        default:
            if (c >= 0x20 && c < 0x7F) {
                one = (u8)c;
            } else if (IS_LEAD(c)) {
                p++;
                one = '@';
            } else {
                if (c == 0xF0) {
                    p++;
                    g.code = *p - 0x40;
                    g.w = (u32)sx;
                    g.h = (u32)sy;
                    func_00145FF0(&g);
                    g.x += (u32)g.w;
                    if (g.code == 8 || g.code == 10 || g.code == 15) {
                        p += 2;
                        g.x += (u32)g.w;
                    }
                }
                break;
            }
            g.code = func_00145FB0(g.font, one);
            g.w = cw;
            g.h = ch;
            if (g.font->widths != 0) {
                start = g.x;
                if (UBIT(g_0056CCA0.flags, 0))
                    g.x += (g.w - (int)scale_of(g.font->draw_w * FONT_WIDTHS(g.font)[(int)CELL(g.code)]
                                               / g.font->cell_w, sx)) / 2;
                else if (UBIT(g_0056CCA0.flags, 1))
                    g.x += (0xC - FONT_WIDTHS(g.font)[(int)CELL(g.code)]) / 2;
            }
            g_00424950[t->style](&g);
            g.drawn++;
            if (g.font->widths == 0)
                g.x += (u32)g.w;
            else if (UBIT(g_0056CCA0.flags, 0))
                g.x = start + g.w;
            else if (UBIT(g_0056CCA0.flags, 1))
                g.x = start + 0xC;
            else
                g.x += (int)scale_of(g.font->draw_w * FONT_WIDTHS(g.font)[(int)CELL(g.code)]
                                     / g.font->cell_w, sx);
            break;
        }
    }
}

/* 0x00146B40, 0x158 bytes, matching. Draws a string squeezed into `max_w` x `max_h`; its width. */
int func_00146B40(const u8 *text, int x, int y, int max_w, int max_h, int layer, int kind)
{
    float sx0 = g_0056CCA0.scale_x;
    float sy0 = g_0056CCA0.scale_y;
    float sx = sx0, sy = sy0;
    int w, h;

    func_00146D80(text, &w, &h);
    if (max_w < w)
        sx = (float)max_w * sx0 / (float)w;
    if (max_h < h)
        sy = (float)max_h * sy0 / (float)h;
    g_0056CCA0.scale_x = sx;
    g_0056CCA0.scale_y = sy;
    func_00146270(text, x, y, layer, kind);
    func_00146D80(text, &w, &h);
    g_0056CCA0.scale_x = sx0;
    g_0056CCA0.scale_y = sy0;
    return w;
}

/* 0x00146CA0, 0x60 bytes, matching. A string's width at scale `scale`. */
#ifndef SW2E_PC
/* The original lists the float last (same registers: a0 then f12; its callers schedule the f12
 * move last). */
int func_00146CA0(const u8 *text, float scale)
{
    float sx = g_0056CCA0.scale_x;
    float sy = g_0056CCA0.scale_y;
    int w;

    g_0056CCA0.scale_x = scale;
    g_0056CCA0.scale_y = scale;
    w = func_00146D80(text, 0, 0);
    g_0056CCA0.scale_x = sx;
    g_0056CCA0.scale_y = sy;
    return w;
}
#define TEXT_W(scale, text) func_00146CA0(text, scale)
#else
/* The PC build keeps the order of sw2e_protos.h (same body). */
int func_00146CA0(float scale, const u8 *text)
{
    float sx = g_0056CCA0.scale_x;
    float sy = g_0056CCA0.scale_y;
    int w;

    g_0056CCA0.scale_x = scale;
    g_0056CCA0.scale_y = scale;
    w = func_00146D80(text, 0, 0);
    g_0056CCA0.scale_x = sx;
    g_0056CCA0.scale_y = sy;
    return w;
}
#define TEXT_W(scale, text) func_00146CA0(scale, text)
#endif

/* 0x00146D00, 0x74 bytes, matching. The same, the scale reduced to fit `max` pixels. */
int func_00146D00(float scale, const u8 *text, int max)
{
    int w = TEXT_W(scale, text);

    if (max < w)
        scale = (float)max * scale / (float)w;
    return TEXT_W(scale, text);
}

/* The width of one character. */
static inline int char_width(u8 c, float sx)
{
    if (g_004053C0.widths == 0 || UBIT(g_0056CCA0.flags, 0))
        return (int)((float)g_004053C0.draw_w * sx / 20.0f);
    if UBIT(g_0056CCA0.flags, 1)
        return 0xC;
    return (int)((float)(g_004053C0.draw_w * FONT_WIDTHS(&g_004053C0)[CELL(func_00145FB0(&g_004053C0, c))]
                         / g_004053C0.cell_w) * sx / 20.0f);
}

/* 0x00146D80, 0x2E8 bytes, matching. A string's size: its widest line, and its height; the width. */
int func_00146D80(const u8 *text, int *w, int *h)
{
    float sx = g_0056CCA0.scale_x;
    int c = *text;
    Font *f;
    TextState *st = &g_0056CCA0;
    int x = 0;
    int widest = 0;
    int height = 0;

    if (c != 0)
        height = (int)st->scale_y;
    f = &g_004053C0;
    while (c != 0) {
        u32 k;

        switch (c) {
        case '\n':
            x = widest < x ? x : widest;
            widest = x;
            x = 0;
            height += st->line_h;
            break;
        case '\t':
            break;
        case '[':
            text += 2;
            break;
        case ']':
            break;
        default:
            if (c >= 0x20 && c <= 0x7E) {
                k = (u8)c;
            } else if (IS_LEAD(c)) {
                text++;
                k = '@';
            } else {
                if (c == 0xF0) {
                    text++;
                    x += (int)sx;
                }
                break;
            }
            if (f->widths == 0 || UBIT(g_0056CCA0.flags, 0))
                x += (int)((float)f->draw_w * sx / 20.0f);
            else if UBIT(g_0056CCA0.flags, 1)
                x += 0xC;
            else {
                int i = CELL(func_00145FB0(f, k));

                float v = (float)(f->draw_w * *(u8 *)PS2_PTR(f->widths + i) / f->cell_w);

                x += (int)(v * sx / 20.0f);
            }
            break;
        }
        text++;
        c = *text;
    }
    x = widest < x ? x : widest;
    if (w != 0)
        *w = x;
    if (h != 0)
        *h = height;
    return x;
}

/* 0x00147070, 0xF0 bytes, matching. The number of characters drawn by a string (icons included). */
int func_00147070(const u8 *text)
{
    int n = 0;
    u8 c = *text;

    while (c != 0) {
        switch (c) {
        case '\n':
            break;
        case '\t':
            break;
        case '[':
            text += 2;
            break;
        case ']':
            break;
        default:
            if (c >= 0x20 && c <= 0x7E) {
                n++;
            } else if (IS_LEAD(c)) {
                n++;
                text++;
            } else if (c == 0xF0) {
                n++;
                text++;
            }
            break;
        }
        text++;
        c = *text;
    }
    return n;
}

/* 0x00147160, 0x3B4 bytes, matching. Copies a string to `out`, breaking lines at spaces so that none is
 * wider than `max` (the space becomes LF); the size in *w / *h, the width. The lead byte of a
 * two-byte character is not copied (as in the original). */
int func_00147160(const u8 *text, u8 *out, int max, int *w, int *h)
{
    float sx;
    TextState *st;
    const u8 *s;
    u8 *d;
    u8 *space;
    int height;
    int x;
    int widest;
    int space_x;
    int c;

    s = text;
    d = out;
    sx = g_0056CCA0.scale_x;
    st = &g_0056CCA0;
    height = 0;
    x = 0;
    widest = 0;
    space_x = 0;
    space = (u8 *)text;
    c = *s;
    if (c != 0)
        height = (int)st->scale_y;
    while (c != 0) {
        if (c != '\n' && max < x) {
            *space = '\n';
            widest = space_x < widest ? widest : space_x;
            x -= space_x;
            height += st->line_h;
        }
        c = *s;
        switch (c) {
        case '\n':
            x = widest < x ? x : widest;
            widest = x;
            x = 0;
            height += st->line_h;
            break;
        case '\t':
            break;
        case '[':
            d[0] = c;
            d[1] = s[1];
            s += 2;
            d += 2;
            break;
        case ']':
            break;
        case ' ':
            space = d;
            space_x = x;
        default: {
            u32 k;
            Font *f;

            if (c >= 0x20 && c <= 0x7E) {
                k = (u8)c;
            } else if (IS_LEAD(c)) {
                s++;
                k = '@';
            } else {
                if (c == 0xF0) {
                    s++;
                    *d++ = c;
                    x += (int)sx;
                }
                break;
            }
            f = &g_004053C0;
            if (g_004053C0.widths == 0 || UBIT(g_0056CCA0.flags, 0))
                x += (int)((float)f->draw_w * sx / 20.0f);
            else {
                int i = CELL(func_00145FB0(f, k));
                float v = (float)(f->draw_w * *(u8 *)PS2_PTR(f->widths + i) / f->cell_w);

                x += (int)(v * sx / 20.0f);
            }
            break;
        }
        }
        *d++ = *s++;
        c = *s;
    }
    if (max < x) {
        *space = '\n';
        widest = space_x < widest ? widest : space_x;
        x -= space_x;
        height += st->line_h;
    }
    *d = *s;
    x = widest < x ? x : widest;
    if (w != 0)
        *w = x;
    if (h != 0)
        *h = height;
    return x;
}

/* 0x00147520, 0x58 bytes, matching. The same at scale `scale`. */
int func_00147520(float scale, const u8 *text, u8 *out, int max, int *w, int *h)
{
    float sx = g_0056CCA0.scale_x;
    float sy = g_0056CCA0.scale_y;
    int r;

    g_0056CCA0.scale_x = scale;
    g_0056CCA0.scale_y = scale;
    r = func_00147160(text, out, max, w, h);
    g_0056CCA0.scale_x = sx;
    g_0056CCA0.scale_y = sy;
    return r;
}
