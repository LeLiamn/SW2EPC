/*
 * hud_dial.c - the battle HUD's packet set-up for one player's panel (0x0025CD80): a quarter dial
 * drawn as three triangle fans, and the panel's sprites. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly; VU0 code read with tools/vu0_c.py). Unknown functions and globals keep neutral
 * names (func_/g_ + address).
 */

#define SW2E_FILE_HUD_DIAL_C
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#ifdef SW2E_PC
extern u64 g_0068F0F0, g_0068F100;       /* the TEX0 values of the texture sets */
#else   /* not small data in the original */
extern u64 g_0068F0F0[], g_0068F100[];
#define g_0068F0F0 (g_0068F0F0[0])
#define g_0068F100 (g_0068F100[0])
#endif
extern u8 g_00732220[];                  /* the HUD object; +0x368 + p * 0x1C: a panel's state */

#define P64(o) (*(u64 *)(b + (o)))
#define LINE_STEP (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) the frame's line step */
#define GREY 0x3F80000080808080ULL          /* RGBAQ: 0x80 grey, Q 1 */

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

typedef struct {             /* a sprite's packet (0x50 bytes) */
    u64 head[4];
    u64 rgba, uv0, xyz0, uv1, xyz1, end;
} PanelSprite;
typedef struct {             /* a triangle fan: the hub and five rim vertices (0x90 bytes) */
    u64 head[4];
    u64 rgba, uv, xyz;
    struct { u64 uv, xyz; } rim[5];
    u64 end;
} DialFan;

#define AT(o) ((PanelSprite *)(b + (o)))

/* A screen corner of the dial at depth 0xFFFD (x 12.4, y in lines x 16). */
#define DIAL_XYZ(x, y) ((long long)(x) | (0xFFFDLL << 32) | (long long)((y) / LINE_STEP + 0x7FFF + 1) << 16)

/* A GS XYZ2 value. */
#define gs_xyz(x, y, z) ((long long)(x) | (long long)(y) << 16 | (long long)(z) << 32)

/* The same as DIAL_SPRITE for a letter. */
#define LETTER_SPRITE(set, clut, uv0_, uv1_, x0, y0, x1, y1) \
    func_001057F0((u8 *)s, func_00106C90(set, clut), 0); \
    s->rgba = GREY; \
    s->uv0 = uv0_; \
    s->uv1 = uv1_; \
    s->xyz0 = gs_xyz(x0, (y0) / LINE_STEP + 0x7FFF + 1, 0xFFFD); \
    s->xyz1 = gs_xyz(x1, (y1) / LINE_STEP + 0x7FFF + 1, 0xFFFD)

/* A grey sprite at depth 0xFFFD, at packet `s`. */
#define DIAL_SPRITE(set, clut, uv0_, uv1_, x0, y0, x1, y1) \
    func_001057F0((u8 *)s, func_00106C90(set, clut), 0); \
    s->rgba = GREY; \
    s->uv0 = uv0_; \
    s->uv1 = uv1_; \
    s->xyz0 = DIAL_XYZ(x0, y0); \
    s->xyz1 = DIAL_XYZ(x1, y1)

/* Its corners cleared (placed each frame). */
#define PANEL_HIDE() \
    s->xyz0 = 0; \
    s->xyz1 = 0

#define UV(u, v) ((u64)*(u32 *)&(u) | (u64)*(u32 *)&(v) << 32)

/* A 480 line y on the 448 lines of the picture. */
static inline int hud_y(short y)
{
    return y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
}

#define LETTER_X(x) ((x) * 0x10 + 0x7000)
#define LETTER_Y(y) ((y) * 0x10 - 0xE00)

/* Rim vertex n of the fan, at step k (12 steps over a quarter turn). */
#define DIAL_VERTEX(n) { \
    float sn; \
    float cs; \
    f_sincos(((float)k * 1.5707964f) / 12.0f, &sn, &cs); \
    u = 0.453125f - (32.0f * sn) / 512.0f; \
    v = 0.7578125f + (30.0f * cs) / 256.0f; \
    f->rim[n].uv = UV(u, v); \
    at.x = 48.0f - 32.0f * sn; \
    at.y = 337.0f + 30.0f * cs; \
    f->rim[n].xyz = screen_point(&at); \
}

/* 0x0025CD80, 0x1C14 bytes, matching. Builds player `p`'s panel packets in `b`: its state cleared, the
 * frame (set 0x0068F100), the dial (three fans of five rim vertices around (1840, 2132.6)), the
 * gauges and marks (set 0x0068F0F0; some with their corners cleared, to be placed each frame,
 * some tinted), two register headers, then 0x0025A890. */
void func_0025CD80(u8 *b, int p)
{
    PanelSprite *s;
    int i;
    int y;
    DialFan *f;
    ScrPoint at;
    float u;
    float v;
    int k;                 /* the dial's step, then the letters' x */
    u8 *h;

    h = g_00732220 + p * 0x1C;
    h[0x368] = 0;
    h[0x369] = 0;
    h[0x36A] = 0;
    s = AT(0x870);
    DIAL_SPRITE(g_0068F100, 0x3F93, 0x80008, 0x4C80508, 0x7050, 0x770, 0x7550, 0xCF0);
    at.z = 1.0f;
    at.w = 0.0f;
    k = 0;
    for (i = 0; i < 3; i++) {
        f = (DialFan *)(b + 0x9B0 + i * 0x90);
        func_00105D50((u8 *)f, func_00106C90(g_0068F0F0, 0x3F2C));
        f->rgba = GREY;
        u = 0.453125f;
        v = 0.7578125f;
        f->uv = UV(u, v);
        at.x = 48.0f;
        at.y = 337.0f;
        f->xyz = screen_point(&at);
        DIAL_VERTEX(0);
        k++;
        DIAL_VERTEX(1);
        k++;
        DIAL_VERTEX(2);
        k++;
        DIAL_VERTEX(3);
        k++;
        DIAL_VERTEX(4);
    }
    s = AT(0x5A0);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0x8C80388, 0x9880508, 0x73F0, 0x9B0, 0x7570, 0xA90);
    PANEL_HIDE();
    s = AT(0x5F0);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0x8C80508, 0x9880578, 0x7570, 0x9B0, 0x75F0, 0xA90);
    PANEL_HIDE();
    s = AT(0x640);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0x8C80588, 0x9880788, 0x75F0, 0x9B0, 0x77F0, 0xA90);
    PANEL_HIDE();
    s = AT(0x780);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0x9880388, 0xA3804F8, 0x73F0, 0xA80, 0x7570, 0xB60);
    s = AT(0x7D0);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0x9880508, 0xA380578, 0x7570, 0xA80, 0x75F0, 0xB60);
    s = AT(0x820);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0x9880588, 0xA380778, 0x75F0, 0xA80, 0x77F0, 0xB60);
    s = AT(0x690);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0xB080C08, 0xBF80D78, 0x73F0, 0xB60, 0x7570, 0xC80);
    s = AT(0x6E0);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0xB080D88, 0xBF80DF8, 0x7570, 0xB60, 0x75F0, 0xC80);
    s = AT(0x730);
    DIAL_SPRITE(g_0068F0F0, 0x3EF5, 0xB080E08, 0xBF80FF8, 0x75F0, 0xB60, 0x77F0, 0xC80);
    s = AT(0x2D0);
    DIAL_SPRITE(g_0068F0F0, 0x3F2A, 0xB080888, 0xB7808F8, 0x7570, 0x9E0, 0x75F0, 0xA20);
    PANEL_HIDE();
    s = AT(0x410);
    DIAL_SPRITE(g_0068F0F0, 0x3F29, 0xB080808, 0xB780878, 0x7570, 0x9E0, 0x75F0, 0xA20);
    s->rgba = 0x3F8000008008386BULL;
    PANEL_HIDE();
    s = AT(0x320);
    DIAL_SPRITE(g_0068F0F0, 0x3F2A, 0xB080888, 0xB7808F8, 0x7570, 0xAB0, 0x75F0, 0xB30);
    s = AT(0x460);
    DIAL_SPRITE(g_0068F0F0, 0x3F29, 0xB080808, 0xB780878, 0x7570, 0xAB0, 0x75F0, 0xB20);
    s->rgba = 0x3F80000080404F26ULL;
    s = AT(0x3C0);
    DIAL_SPRITE(g_0068F0F0, 0x3F2A, 0xB080888, 0xB7808F8, 0x7570, 0xAB0, 0x75F0, 0xB20);
    s->rgba = 0x3F80000078404F26ULL;
    s = AT(0x370);
    DIAL_SPRITE(g_0068F0F0, 0x3F2A, 0xB080888, 0xB7808F8, 0x7570, 0xB90, 0x75F0, 0xC40);
    s = AT(0x4B0);
    DIAL_SPRITE(g_0068F0F0, 0x3F29, 0xB080808, 0xB780878, 0x7570, 0xB90, 0x75F0, 0xC30);
    s->rgba = 0x3F800000803E265CULL;
    for (i = 0; i < 2; i++) {
        s = (PanelSprite *)(b + i * 0x50 + 0x500);
        DIAL_SPRITE(g_0068F0F0, 0x3EF8, 0x9C80788, 0xA3807F8, 0x7570, 0xB90, 0x75F0, 0xC40);
        PANEL_HIDE();
    }
    k = 0x44;
    y = 363;
    for (i = 0; i < 3; i++) {
        s = (PanelSprite *)(b + i * 0x50 + 0x8C0);
        LETTER_SPRITE(g_0068F0F0, 0x3F41, 0xC081588, 0xD081688, LETTER_X(k), LETTER_Y(hud_y(y)),
                    LETTER_X(k + 0x10), LETTER_Y(hud_y(y) + 0x12));
        k += 0xE;
        s->rgba = GREY;
        PANEL_HIDE();
    }
    s = AT(0xB60);
    LETTER_SPRITE(g_0068F0F0, 0x3F40, 0xC081588, 0xD081678, LETTER_X(k), LETTER_Y(hud_y(y)),
                LETTER_X(k + 0x10), LETTER_Y(hud_y(y) + 0x12));
    s->rgba = GREY;
    PANEL_HIDE();
    s = AT(0xBD0);
    LETTER_SPRITE(g_0068F0F0, 0x3F40, 0xC081588, 0xD081678, LETTER_X(k), LETTER_Y(hud_y(y)),
                LETTER_X(k + 0x10), LETTER_Y(hud_y(y) + 0x12));
    s->rgba = GREY;
    PANEL_HIDE();
    h = b + 0xC20;
    func_001050B0(h);
    *(u64 *)(h + 0x10) = 0x8000000044;
    *(u64 *)(h + 0x18) = 0x43;
    s = AT(0xBB0);
    func_001050B0((u8 *)s);
    s->head[2] = 0x48;
    s->head[3] = 0x43;
    func_0025A890(p, b, -0x10, 0x10);
}

#ifdef SW2E_PC
extern u64 g_004053F0, g_004053F8;       /* the names' font pages */
extern u16 g_00405418, g_0040541A;
#else   /* not small data in the original */
extern u64 g_004053F0[], g_004053F8[];
#define g_004053F0 (g_004053F0[0])
#define g_004053F8 (g_004053F8[0])
extern u16 g_00405418[], g_0040541A[];
#define g_00405418 (g_00405418[0])
#define g_0040541A (g_0040541A[0])
#endif
extern u8 g_007325A8[0x10];              /* the officer panel's state */

/* The name font's page: the second one unless it is unset (all ones) or the font has a size. */
static inline u64 font_page(void)
{
    int n = g_00405418 * g_0040541A;

    if (g_004053F8 == (u64)-1)
        return g_004053F0;
    if (n != 0)
        return g_004053F0;
    return g_004053F8;
}

typedef struct {             /* the officer panel's packets */
    PanelSprite bar[2];      /* +0 */
    PanelSprite name2[10];   /* +0xA0 */
    PanelSprite name[16];    /* +0x3C0 */
    PanelSprite frame2, mark2, mark1;            /* +0x8C0, +0x910, +0x960 */
    PanelSprite part0, part1, part2, back;       /* +0x9B0, +0xA00, +0xA50, +0xAA0 */
} OfficerPanel;
typedef struct { u16 h[7]; u8 b[2]; } PanelState;

/* A screen corner of the panel at depth 0xFFFE (x 12.4, y in lines x 16). */
#define PANEL_XYZ(x, y) ((long long)(x) | DEPTH_P | (long long)((y) / LINE_STEP + 0x7FFF + 1) << 16)
#define DEPTH_P (0xFFFELL << 32)

/* A sprite at depth 0xFFFE (the officer panel), at packet `s`. */
#define PANEL_SPRITE(clut, uv0_, uv1_, x0, y0, x1, y1) \
    func_001057F0((u8 *)s, func_00106C90(g_0068F0F0, clut), 0); \
    s->rgba = GREY; \
    s->uv0 = uv0_; \
    s->uv1 = uv1_; \
    s->xyz0 = PANEL_XYZ(x0, y0); \
    s->xyz1 = PANEL_XYZ(x1, y1)

/* 0x002622C0, 0x80C bytes, matching. Builds the officer panel's packets in `b` (state at 0x007325A8
 * cleared; its portrait frame `face` set up by 0x001A9450 / 0x001AA2B0): frame, gauge parts,
 * tinted marks, then 16 + 10 name letters on the font page (corners cleared). */
void func_002622C0(u8 *b, u8 *face)
{
    OfficerPanel *p = (OfficerPanel *)b;
    PanelState *st = (PanelState *)g_007325A8;
    PanelSprite *s;
    int i;

    st->h[0] = 0;
    st->h[1] = 0;
    st->h[2] = 0;
    st->h[3] = 0;
    st->h[4] = 0;
    st->h[6] = 0;
    st->h[5] = 0;
    st->b[0] = 0;
    st->b[1] = 0;
    s = &p->back;
    PANEL_SPRITE(0x3F3D, 0x7081B08, 0xA081E88, 0x7110, -0xC70, 0x7490, -0x8F0);
    PANEL_HIDE();
    func_001A9450(face, 0x13, 0x14, 0, 0x2D, 0x32, 0x80, 0, 1);
    func_001AA2B0(face);
    s = &p->part0;
    PANEL_SPRITE(0x3EF5, 0x9880388, 0xA4804F8, 0x72D0, -0xBD0, 0x7450, -0xAF0);
    PANEL_HIDE();
    s = &p->part1;
    PANEL_SPRITE(0x3EF5, 0x9880508, 0xA480588, 0x7450, -0xBD0, 0x74D0, -0xAF0);
    PANEL_HIDE();
    s = &p->part2;
    PANEL_SPRITE(0x3EF5, 0x9880588, 0xA480788, 0x7450, -0xBD0, 0x7650, -0xAF0);
    PANEL_HIDE();
    s = &p->frame2;
    PANEL_SPRITE(0x3F2A, 0xB080888, 0xB6808E8, 0x7430, -0xBA0, 0x74B0, -0xB20);
    PANEL_HIDE();
    s = &p->mark1;
    PANEL_SPRITE(0x3F29, 0xB080808, 0xB680878, 0x7430, -0xBA0, 0x74B0, -0xB20);
    s->rgba = 0x3F8000004E4E49C0ULL;
    PANEL_HIDE();
    s = &p->mark2;
    PANEL_SPRITE(0x3F29, 0xB080808, 0xB680868, 0x7430, -0xBA0, 0x74B0, -0xB20);
    s->rgba = 0x3F800000284E49C0ULL;
    PANEL_HIDE();
    s = &p->bar[0];
    func_001057F0((u8 *)s, func_00106C90(g_0068F0F0, 0x3F3F), 0);
    PANEL_HIDE();
    s = &p->bar[1];
    func_001057F0((u8 *)s, func_00106C90(g_0068F0F0, 0x3F3F), 0);
    PANEL_HIDE();
    for (i = 0; i < 16; i++) {
        s = &p->name[i];
        func_001057F0((u8 *)s, font_page(), 1);
        s->rgba = GREY;
        PANEL_HIDE();
    }
    for (i = 0; i < 10; i++) {
        s = &p->name2[i];
        func_001057F0((u8 *)s, font_page(), 1);
        s->rgba = GREY;
        PANEL_HIDE();
    }
}

typedef struct {             /* a quad's packet (0x60 bytes) */
    u64 head[3];
    struct { u64 rgba, xyz; } v[4];
    u64 end;
} NameQuad;
typedef struct {             /* a floating name tag's packets */
    u64 head[2];
    u64 reg[2];
    NameQuad quad;           /* +0x20 */
    PanelSprite frame;       /* +0x80 */
    PanelSprite name[16];    /* +0xD0 */
} NameTag;

/* 0x0024B790, 0x1A4 bytes, matching. Builds a floating name tag's packets in `b`: a register header (a
 * scissor-like value 0x00DF000001FF0000), a dark quad (four vertices, corners cleared), its frame
 * sprite and 16 letters on the font page. */
void func_0024B790(u8 *b)
{
    NameTag *t = (NameTag *)b;
    NameQuad *q;
    PanelSprite *s;
    int i;

    func_001050B0(b);
    t->reg[0] = 0x00DF000001FF0000ULL;
    t->reg[1] = 0x41;
    q = &t->quad;
    func_001055E0((u8 *)q);
    q->v[0].rgba = 0x3F80000040080808ULL;
    q->v[1].rgba = 0x3F80000040080808ULL;
    q->v[2].rgba = 0x3F80000040080808ULL;
    q->v[3].rgba = 0x3F80000040080808ULL;
    q->v[0].xyz = 0;
    q->v[1].xyz = 0;
    q->v[2].xyz = 0;
    q->v[3].xyz = 0;
    s = &t->frame;
    func_001057F0((u8 *)s, func_00106C90(g_0068F0F0, 0x3F24), 1);
    {
        float u, v;

        u = 0.5f;
        v = 0.6875f;
        s->uv0 = (u64)*(u32 *)&u | (u64)*(u32 *)&v << 32;
        u = 0.513671875f;
        v = 0.75f;
        s->uv1 = (u64)*(u32 *)&u | (u64)*(u32 *)&v << 32;
    }
    PANEL_HIDE();
    for (i = 0; i < 0x10; i++) {
        s = &t->name[i];
        func_001057F0((u8 *)s, font_page(), 1);
        s->rgba = GREY;
        PANEL_HIDE();
    }
}

extern u32 g_00732500[2];                /* the two frames' HUD packet buffers (PS2 addresses) */

/* The HUD's object at 0x00732220. */
typedef struct {
    u8 pad_000[0x2E0];
    ps2ptr buf[2];           /* +0x2E0 the two frames' packet buffers */
    u8 pad_2E8[0x138];
    u8 count[2][0x14];       /* +0x420 per player: the combo counter's state */
} Hud;

extern int g_00669F60[];
extern u64 g_0068F0F0_w[];

#define HUD_Y(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define XYZ(x, y) ((long long)(x) | DEPTH | (long long)(y) << 16)
#define DEPTH (0xFFFELL << 32)

/* A textured grey sprite between two corners, then hidden (both corners 0). */
#define BLANK_SPRITE(o, clut, uv0, uv1, xy0, xy1) { \
    u8 *b = (u8 *)PS2_PTR(hud->buf[j]) + o; \
    func_001057F0(b, func_00106C90(g_0068F0F0_w[0], clut), 0); \
    P64(0x20) = GREY; \
    P64(0x28) = uv0; \
    P64(0x38) = uv1; \
    P64(0x30) = (xy0); \
    P64(0x40) = (xy1); \
    P64(0x30) = 0; \
    P64(0x40) = 0; \
}

/* 0x001FAA60, 0x49C bytes, matching. Resets player `p`'s combo counter (state at 0x00732640) and builds its
 * packets in both frames' buffers (+0x1D600 + p * 400): three frame parts and two digits. */
#pragma push
#pragma opt_lifetimes off
void func_001FAA60(int p)
{
    u8 *s;
    Hud *hud;
    int o;
    int y;
    int yy;
    int y3;
    int y0;
    int y1;
    int d0;
    int d1;
    int j;
    int i;
    int k;
    u64 a0;
    u64 a1;
    u64 b0;
    u64 b1;
    u64 c0;
    u64 c1;

    s = ((Hud *)g_00732220)->count[p];
    hud = (Hud *)g_00732220;
    if ((g_00669F60[0] & 2) != 0)
        y = (p == 0 ? 0 : 0xC0) + 0x64;
    else
        y = 0xC8;
    s[0xC] = 0;
    *(u32 *)s = 0;
    *(u32 *)(s + 4) = 0;
    *(u32 *)(s + 8) = 0;
    s[0xD] = 0;
    s[0xE] = 0;
    s[0xF] = 0;
    s[0x10] = 1;
    o = p * 400;
    j = 0;
    yy = HUD_Y(y);
    y0 = yy * 8 + 0x7900;
    y1 = (yy + 0x12) * 8 + 0x7900;
    a0 = XYZ(0x78E0, y0);
    a1 = XYZ(0x79C0, y1);
    b0 = XYZ(0x79C0, y0);
    b1 = XYZ(0x8640, y1);
    c0 = XYZ(0x8640, y0);
    c1 = XYZ(0x8720, y1);
    y3 = HUD_Y(y + 3);
    d0 = y3 * 0x10 - 0xE00;
    d1 = (y3 + 8) * 0x10 - 0xE00;
    for (; j < 2; j++) {
        BLANK_SPRITE(o + 0x1D600, 0x3F22, 0xB081588, 0xC081668, a0, a1);
        BLANK_SPRITE(o + 0x1D650, 0x3F22, 0xB081668, 0xC081728, b0, b1);
        BLANK_SPRITE(o + 0x1D6A0, 0x3F22, 0xB081728, 0xC081808, c0, c1);
        for (i = 0, k = 0; i < 2; i++, k += 0x50)
            BLANK_SPRITE(o + k + 0x1D6F0, 0x3F24, 0xB081008, 0xC081088, XYZ(0x79C0, d0 / LINE_STEP + 0x8000),
                         XYZ(0x8640, d1 / LINE_STEP + 0x8000));
    }
}
#pragma pop

extern u8 g_007325F8[][0x2C];            /* per player: the message gauges' state */

/* A quad's texture corners set (0x80C88 / 0x3080F08) and its vertices cleared, from `o`: four
 * qwords from +8 (`n` 2: two, 4: four). */
static void quad_reset(u8 *b, u32 o, int n)
{
    int i;

    P64(o) = 0x80C88;
    P64(o + (n == 4 ? 0x30 : 0x10)) = 0x3080F08;
    for (i = 0; i < n; i++)
        P64(o + 8 + i * 0x10) = 0;
}

#define HUD_PART(o) ((u8 *)PS2_PTR(hud->buf[j]) + p * 0x1380 + (o))

/* A sprite's texture corners set and its vertices cleared. */
#define SPRITE_RESET(o) { \
    u8 *b = HUD_PART(o); \
    P64(0x28) = 0x80C88; \
    P64(0x38) = 0x3080F08; \
    P64(0x30) = 0; \
    P64(0x40) = 0; \
}

/* Only the vertices of a sprite cleared. */
#define SPRITE_HIDE(o) { \
    u8 *b = HUD_PART(o); \
    P64(0x30) = 0; \
    P64(0x40) = 0; \
}

#define HUD_PART(x) ((u8 *)PS2_PTR(hud->buf[j]) + o + x)

/* A sprite's texture corners set and its vertices cleared. */
#define SPRITE_RESET(o) { \
    u8 *b = HUD_PART(o); \
    P64(0x28) = 0x80C88; \
    P64(0x38) = 0x3080F08; \
    P64(0x30) = 0; \
    P64(0x40) = 0; \
}

/* Only the vertices of a sprite cleared. */
#define SPRITE_HIDE(o) { \
    u8 *b = HUD_PART(o); \
    P64(0x30) = 0; \
    P64(0x40) = 0; \
}

/* 0x00263AD0, 0xF8 bytes, matching. Resets player `p`'s second gauge set (state +4 / +0xC / +0x10 cleared,
 * +0x16 = 4) in both frames' buffers (+0x1B7A0 + p * 0x1380). */
void func_00263AD0(int p)
{
    u8 *s = (u8 *)g_00732220 + p * 0x2C + 0x3D8;
    Hud *hud = (Hud *)g_00732220;
    int o, j, i, k;

    *(u32 *)(s + 4) = 0;
    *(u32 *)(s + 0xC) = 0;
    *(u32 *)(s + 0x10) = 0;
    s[0x15] = 0;
    s[0x16] = 4;
    o = p * 0x1380;
    for (j = 0; j < 2; j++) {
        SPRITE_HIDE(0x1B770);
        for (i = 0, k = 0; i < 5; i++, k += 0x50) {
            SPRITE_RESET(k + 0x1B7C0);
            SPRITE_RESET(k + 0x1B970);
        }
    }
}

/* A quad's first and last texture corners set and its four vertices cleared. */
#define QUAD_RESET(o) { \
    u8 *b = HUD_PART(o); \
    P64(0x28) = 0x80C88; \
    P64(0x58) = 0x3080F08; \
    P64(0x30) = 0; \
    P64(0x40) = 0; \
    P64(0x50) = 0; \
    P64(0x60) = 0; \
}

/* 0x00264840, 0x174 bytes. Resets player `p`'s message gauges (state +0 / +8 / +0x14 / +0x17)
 * in both frames' buffers: their quads and marks cleared, then the second set (0x00263AD0). */
void func_00264840(int p)
{
    u8 *s = (u8 *)g_00732220 + p * 0x2C + 0x3D8;
    int o, j, i;
    Hud *hud = (Hud *)g_00732220;
    int k, l, m;

    s[0x14] = 0;
    *(u32 *)s = 0;
    *(u32 *)(s + 8) = 0;
    s[0x17] = 0;
    o = p * 0x1380;
    for (j = 0; j < 2; j++) {
        SPRITE_HIDE(0x1AF00);
        for (i = 0, k = 0, l = 0, m = 0; i < 5; i++, k += 0x70, l += 0xE0, m += 0x50) {
            QUAD_RESET(k + 0x1AF50);
            QUAD_RESET(l + 0x1B180);
            QUAD_RESET(l + 0x1B1F0);
            SPRITE_HIDE(m + 0x1B5E0);
        }
    }
    func_00263AD0(p);
}
