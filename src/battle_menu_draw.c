/*
 * battle_menu_draw.c - the windows and page drawers of the battle menu (scene 0x08, see
 * scene_battle_menu.c). Original source file unknown. Decompiled: 0x0027FD20 (probable start:
 * the code before it handles object actions, ObjAction.c) to 0x002856CC.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The menu's windows slide and fade: each one is an animation record (WindowAnim, 0x14 bytes)
 * in the tables at 0x00772320 (34 records) and 0x007725F8 (6). func_0027FE60(layer) sets up the
 * records of a page's windows; func_001AE550 steps one and gives its current position and
 * alpha. The drawers build GS sprite packets themselves (TEX0, RGBAQ, UV, XYZ2 pairs) for the
 * textures of (*g_0068F0F8) / g_0068F0F0, and use the font state at 0x0056CCA4 for text.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002F47A0   /* the original callers here see it this way */
unsigned char func_002F47A0(unsigned int, int);
#define SW2E_OWN_PROTO_func_0029A1C0   /* the original callers here see it this way */
void func_0029A1C0(int, int, int, int, unsigned char *, int, int, int *, int, int, int);
#define SW2E_OWN_PROTO_func_00234B50   /* the original callers here see it this way */
unsigned int func_00234B50(int);
#define SW2E_OWN_PROTO_func_002C5160   /* the same: the float last, no last argument */
void func_002C5160(char *, int, int, int, int, int, float);
#define SW2E_OWN_PROTO_func_001A85D0   /* the same: the floats last */
void func_001A85D0(int, int, int, int, int, int, int, float, float, float);
#endif
#define SW2E_FILE_BATTLE_MENU_DRAW_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
#define func_001FCAA0 shared_001FCAA0   /* the original caller here passes the matrix as a pointer */
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_001FCAA0
void func_001FCAA0(int, void *);
#define DRAW_MARK(kind, m) func_001FCAA0(kind, m)
#else
#define DRAW_MARK(kind, m) func_001FCAA0(kind, (int)PS2_ADDR(m))
#endif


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

/* A window's animation (0x14 bytes): from a rectangle and alpha to another over `frames`. */
typedef struct {
    short x0, y0, w0, h0;
    short x1, y1, w1, h1;
    u8 alpha0, alpha1;
    u8 frames;
    u8 timer;
} WindowAnim;

extern WindowAnim g_00772320[34];
extern u8 g_007725C8[];                   /* a gauge (func_002C5AC0 / func_002C5AE0) */
#define G_7725C8 g_007725C8
extern float g_007725E0[];                 /* page 5's marker angle */
extern u32 g_007725E4[];                 /* frames since the page opened (lines slide in) */
extern int g_007725F4[];
extern WindowAnim g_007725F8[6];
extern int g_00772D54[];

/* The game state (0x00669D60), the fields used here. */
extern struct {
    u8 unknown_0[0x58];
    int g_00669DB8;          /* game mode */
    u8 unknown_5c[0x2C];
    u32 g_00669DE8;          /* player 1's officer (player 2's at +0x48) */
    u8 unknown_8c[0x138];
    u8 g_00669F24[0x3C];     /* 8 entries of 8 bytes (byte 1: a side) */
    u32 g_00669F60;          /* flags (bit 1: two armies) */
    u8 unknown_204[0x8];
    int g_00669F6C;          /* 1: an Empire battle */
    u8 unknown_210[0x2C];
    int g_00669F9C;
} g_00669D60;
#define g_00669DB8 (g_00669D60.g_00669DB8)
#define g_00669F24 (g_00669D60.g_00669F24)
#define g_00669F60 (g_00669D60.g_00669F60)
#define g_00669F6C (g_00669D60.g_00669F6C)
#define g_00669F9C (g_00669D60.g_00669F9C)
#define PLAYER_OFFICER(p) (*(u32 *)((u8 *)&g_00669D60 + (p) * 0x48 + 0x88))

/* The font state (0x0056CCA4): the four corners' colours, then the size. */
extern struct {
    int colour[4];
    u8 unknown_10[0xC];
    float width, height;     /* 0x0056CCC0 */
    u8 unknown_c8[4];
    u8 g_0056CCCC;           /* line spacing? */
} s_0056CCA4;
#define FONT_COLOUR(c) do {                                             \
        s_0056CCA4.colour[0] = (c);                                     \
        s_0056CCA4.colour[1] = (c);                                     \
        s_0056CCA4.colour[2] = (c);                                     \
        s_0056CCA4.colour[3] = (c);                                     \
    } while (0)
#define FONT_SIZE(s) do {                                               \
        s_0056CCA4.width = (s);                                         \
        s_0056CCA4.height = (s);                                        \
    } while (0)
/* Text in colour 6 (16 points), then back to colour 5 (inlined). */
#define DRAW_TEXT(text, x, y, a) do {                                   \
        FONT_COLOUR(6);                                                 \
        FONT_SIZE(16.0f);                                               \
        func_00146270((const unsigned char *)((text)), (x), (y), (a), 0);                        \
        FONT_SIZE(16.0f);                                               \
        FONT_COLOUR(5);                                                 \
    } while (0)

/* GS packets (see the GS manual: XYZ2 is x, y in 1/16 pixel with a 0x8000 offset, z). */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))    /* (scratchpad) the vertical scale */
#define SCALE_Y(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define GS_XYZ(x, y, z) ((u64)(long long)((x) * 16 + 0x7000) |                  \
                         (u64)(long long)(((y) * 16 - 0xE00) / g_70000154 + 0x8000) << 16 | \
                         (u64)(z) << 32)
#define GS_XY(x, y) GS_XYZ((x), SCALE_Y(y), 0xFFFE)
#define GS_UV(u, v) ((u64)(long long)((u) << 4 | 8) | (u64)(long long)((v) << 4 | 8) << 16)
#define GS_RGBAQ(r, g, b, a) ((u64)(r) | (u64)(g) << 8 | (u64)(b) << 16 | (u64)(a) << 24 | \
                              0x3F80000000000000ULL)
#define GREY(a) GS_RGBAQ(0x80, 0x80, 0x80, (a))

/* A sprite of texture `tex` of `ctx` (inlined): p[3] TEX0, p[4] RGBAQ, p[5] / p[7] UV, p[6] /
 * p[8] XYZ2. */
#define SPRITE_BEGIN(p, ctx, tex) do {                                  \
        (p) = (u64 *)func_00105860(func_00106C90((ctx), (tex)), 0);     \
        (p)[3] = func_00106C90((ctx), (tex));                           \
    } while (0)
/* The blending register (0x8000000044: normal, 0x48: additive?). */
#define SET_BLEND(value, arg) do {                                      \
        u64 *b_ = (u64 *)(func_001050F0());                                      \
        b_[2] = (value);                                                \
        b_[3] = 0x43;                                                   \
        func_00105230((unsigned char *)(b_), (arg));                                       \
    } while (0)
#define BLEND_NORMAL 0x8000000044ULL
#define BLEND_ADD    0x48ULL

extern u64 g_0068F0F0_a[];   /* a TEX0 */
extern u64 g_0068F0F8[];     /* the TEX0 values of the texture sets */

/* Icon rectangles (u, v, w, h) of the menu textures (0x00440450). */
extern struct { int u, v, w, h; } g_00440450[];
/* A menu: its lines (x, y, icon). */
typedef struct { int x, y, icon; } MenuLine;
extern MenuLine g_00410E60[4], g_00410E90[8], g_00410EF0[2], g_00410F10[4];
extern int g_00410F40[22], g_00410FA0[22];            /* per page: help kinds */
extern struct { int x, y, tex; } g_00442030[2];       /* per player: a marker */
extern int g_00442034[], g_00442038[];   /* its y and texture, reached as separate tables */
#define MARKER_X ((int *)g_00442030)
#define MARKER_Y g_00442034
#define MARKER_TEX g_00442038

void func_002911C0(void);
void func_00290390(int x, int y, int a, int b);
void func_00290770(int x, int y, int a, int b);
void func_001204B0(char *to, const char *format, ...);

/* 0x0027FD20, 0x64 bytes. Whether player `player`'s item `i` is above func_003DCB30's level. */
int func_0027FD20(int player, int i)
{
    u32 officer = PLAYER_OFFICER(player);
    u8 level = func_003DCB30(player, i);

    return level < func_002F47A0(officer, i);
}

/* 0x0027FD90, 0x68 bytes, matching. The same for the officer's own item (func_002F6A60). */
int func_0027FD90(int player)
{
    u32 officer = PLAYER_OFFICER(player);
    u8 level = func_003DCB70(player);

    return level < func_002F47A0(officer, func_002F6A60(officer));
}

/* 0x0027FE00, 0x60 bytes, matching. How many of the eight entries at 0x00669F24 belong to side `side`
 * (byte 1, and not 2). */
int func_0027FE00(u32 side)
{
    struct Entry8 { int a, b; } e;
    int n = 0, i;
    u8 *p;

    for (i = 0, p = (u8 *)&g_00669D60; i < 8; i++) {
        e = *(struct Entry8 *)(p + 0x1C0);
        if (((u8 *)&e)[5] == side && p[0x1C5] != 2)
            n++;
        p += 8;
    }
    return n;
}

/* Window record `r` slides from the rectangle a to b, its alpha from aa to ab, in n frames. */
#define SLIDE(r, xa, ya, wa, ha, aa, xb, yb, wb, hb, ab, n)             \
    do {                                                                \
        (r).x0 = (xa);                                                  \
        (r).y0 = (ya);                                                  \
        (r).w0 = (wa);                                                  \
        (r).h0 = (ha);                                                  \
        (r).timer = 0;                                                  \
        (r).alpha0 = (aa);                                              \
        (r).x1 = (xb);                                                  \
        (r).y1 = (yb);                                                  \
        (r).w1 = (wb);                                                  \
        (r).h1 = (hb);                                                  \
        (r).alpha1 = (ab);                                              \
        (r).frames = (n);                                               \
    } while (0)

/* 0x0027FE60, 0x10CC bytes, matching. Sets up the windows of layer `layer` (a page, see scene_battle_menu.c): each
 * record slides and fades from its first rectangle and alpha to its second; odd layers only
 * close (func_0028D5D0). */
void func_0027FE60(int layer)
{
    int x;

    g_007725E4[0] = 0;
    switch (layer) {
    case 0x0:
        if (g_00669DB8 != 2) {
            SLIDE(g_00772320[4], 0x258, 0x34, 0, 0, 0x80, 0x80, 0x34, 0, 0, 0x80, 0xA);
            SLIDE(g_00772320[6], 0x200, 0x46, 0, 0, 0x80, 0xC4, 0x46, 0, 0, 0x80, 0xA);
            SLIDE(g_007725F8[0], 0x258, 8, 0, 0, 0x80, 0xF0, 8, 0, 0, 0x80, 0xA);
            SLIDE(g_007725F8[1], 0x258, 0x4C, 0, 0, 0x80, 0x140, 0x4C, 0, 0, 0x80, 0xA);
            SLIDE(g_007725F8[2], 0x258, 0xA8, 0, 0, 0x80, 0x140, 0xA8, 0, 0, 0x80, 0xA);
        }
        SLIDE(g_00772320[0], 0x10, -0x28, 0xC8, 0x28, 0x80, 0x10, 0x10, 0xC8, 0x28, 0x80, 0xA);
        SLIDE(g_00772320[3], 0x200, 0x4E, 0x60, 0, 0x80, 0x18A, 0x4E, 0x60, 0, 0x80, 0xA);
        SLIDE(g_00772320[5], 0x200, 0x144, 0, 0, 0x80, 0xFC, 0x144, 0, 0, 0x80, 0xA);
        SLIDE(g_00772320[8], 0x200, 0x4E, 0x100, 0xAC, 0x80, 0xF8, 0x4E, 0x100, 0xAC, 0x80, 0xA);
        SLIDE(g_00772320[7], 0x200, 0xFC, 0x160, 0x34, 0x80, 0x98, 0xFC, 0x160, 0x34, 0x80, 0xA);
        func_002C5AC0(1.0f, g_007725C8, 0x40, 0x40, 0, 1);
        break;
    case 0x1:
        if (g_00669DB8 != 2) {
            SLIDE(g_00772320[4], 0x258, 0x34, 0, 0, 0x80, 0x80, 0x34, 0, 0, 0x80, 0xA);
            SLIDE(g_00772320[6], 0x200, 0x46, 0, 0, 0x80, 0xC4, 0x46, 0, 0, 0x80, 0xA);
            SLIDE(g_007725F8[0], 0x258, 8, 0, 0, 0x80, 0xF0, 8, 0, 0, 0x80, 0xA);
            SLIDE(g_007725F8[1], 0x258, 0x4C, 0, 0, 0x80, 0x140, 0x4C, 0, 0, 0x80, 0xA);
            SLIDE(g_007725F8[2], 0x258, 0xA8, 0, 0, 0x80, 0x140, 0xA8, 0, 0, 0x80, 0xA);
        }
        SLIDE(g_00772320[5], 0x200, 0x144, 0, 0, 0x80, 0xFC, 0x144, 0, 0, 0x80, 0xA);
        SLIDE(g_00772320[3], 0x200, 0x4E, 0x60, 0, 0x80, 0x18A, 0x4E, 0x60, 0, 0x80, 0xA);
        SLIDE(g_00772320[8], 0x200, 0x4E, 0x100, 0xAC, 0x80, 0xF8, 0x4E, 0x100, 0xAC, 0x80, 0xA);
        func_002C5AC0(1.0f, g_007725C8, 0x40, 0x40, 0, 1);
        break;
    case 0x3:
        SLIDE(g_00772320[13], 0x200, 0x4E, 0, 0, 0x80, 0xF4, 0x4E, 0x104, 0xFC, 0x80, 0xA);
        break;
    case 0x5:
        func_0028D5D0(0xc);
        SLIDE(g_00772320[30], 0x200, 0x38, 0, 0, 0x80, 0x184, 0x38, 0, 0, 0x80, 0xA);
        func_002C5AC0(1.0f, g_007725C8, 0x40, 0x40, 0, 0);
        func_002C5AC0(1.0f, g_007725C8, 0x40, 0x40, 0, 1);
        break;
    case 0x7:
        SLIDE(g_00772320[26], 0x100, 0x128, 0, 0, 0x80, 0x20, 0xF8, 0x1C0, 0x60, 0x80, 0xA);
        func_0028D5D0(0x16);
        break;
    case 0x9:
        func_0028D5D0(0x18);
        break;
    case 0xB:
        g_007725E0[0] = 0.0f;
        SLIDE(g_00772320[27], 0xF8, 0x10E, 0, 0, 0x80, 0x18, 0xBC, 0x1C0, 0xA4, 0x80, 0xA);
        func_002C5AC0(1.0f, g_007725C8, 0x40, 0x40, 0, 1);
        break;
    case 0xD:
        func_0028D5D0(0x1a);
        break;
    case 0xF:
        func_0028D5D0(0x1c);
        break;
    case 0x11:
        func_0028D5D0(0x1e);
        break;
    case 0x13:
        func_002C5AC0(1.0f, g_007725C8, 0x40, 0x40, 0, 1);
        break;
    case 0x14:
        SLIDE(g_00772320[1], 0x68, -0x20, 0xA8, 0x20, 0x80, 0x68, 0x10, 0xA8, 0x20, 0x80, 0xA);
        SLIDE(g_00772320[12], 0x288, 0x18, 0x88, 0x18, 0x80, 0x1D8, 0x18, 0x88, 0x18, 0x80, 0xA);
        SLIDE(g_00772320[33], -0xC8, 0x50, 0, 0, 0x80, 8, 0x50, 0, 0, 0x80, 0xA);
        break;
    case 0x15:
        x = 0x10;
        if ((g_00669F60 & 2) != 0)
            x += 0x20;
        SLIDE(g_00772320[2], x, -0x18, 0x80, 0x18, 0x80, x, 0x34, 0x80, 0x18, 0x80, 0xA);
        break;
    case 0x16:
        SLIDE(g_00772320[13], 0x200, 0x34, 0xF0, 0xE2, 0x80, 0x108, 0x34, 0xF0, 0xE2, 0x80, 0xA);
        SLIDE(g_00772320[14], 0x302, 0x118, 0xF0, 0x8A, 0x80, 0x108, 0x118, 0xFA, 0x8A, 0x80, 0xA);
        break;
    case 0x18:
        func_002C5AC0(1.0f, g_007725C8, 0x40, 0x40, 0, 1);
        break;
    case 0x19:
        SLIDE(g_007725F8[3], 0x100, 0xCE, 0, 0, 0, 0x24, 0x58, 0x1B8, 0xEC, 0x80, 0xA);
        break;
    case 0x1A:
        SLIDE(g_007725F8[4], -0xB0, 0x4E, 0, 0, 0x80, 8, 0x4E, 0, 0, 0x80, 0xA);
        SLIDE(g_007725F8[5], 0x200, 0x38, 0, 0, 0x80, 0xB8, 0x38, 0, 0, 0x80, 0xA);
        SLIDE(g_00772320[12], 0x288, 0x18, 0x88, 0x18, 0x80, 0x1D8, 0x18, 0x88, 0x18, 0x80, 0xA);
        break;
    }
}

extern u8 g_00411350[], g_00411360[], g_00411370[];

/* 0x00280F30, 0x158 bytes, matching. The menu's background (texture 0x3F63) between func_00290F90 layers. */
void func_00280F30(void)
{
    u64 *b, *p;

    func_00290F90((int *)(g_00411350));
    b = (u64 *)(func_001050F0());
    b[2] = BLEND_NORMAL;
    b[3] = 0x43;
    func_00105390((unsigned char *)(b));
    SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F63);
    p[4] = GREY(0x80);
    p[5] = 0x0B081708;
    p[7] = 0x10F81CF8;
    p[6] = GS_XYZ(13, 57, 0xFFFE);
    p[8] = GS_XYZ(166, 236, 0xFFFE);
    func_001059B0((unsigned char *)(p));
    func_002911C0();
    func_00290F90((int *)(g_00411360));
    func_00290F90((int *)(g_00411370));
}

#define ICON_BOX(line) g_00440450[(line)->icon]
/* One menu line, sliding in from the left with the frames since the page opened. */
static inline void draw_line(const MenuLine *line, int i, int bright, int offered, int arg)
{
    u64 *p;
    u8 grey = (bright ? 1.0f : 0.675f) * 128.0f;
    u8 alpha = offered ? 0x80 : 0x50;
    float x = -160.0f + (160.0f + (float)line->x) / 10.0f * (float)(g_007725E4[0] - i * 2);
    int xi;

    xi = (int)((float)line->x > x ? x : (float)line->x);
    SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F60);
    p[4] = GS_RGBAQ(grey, grey, grey, alpha);
    p[5] = GS_UV(ICON_BOX(line).u, ICON_BOX(line).v);
    p[7] = GS_UV(ICON_BOX(line).w - 1 + ICON_BOX(line).u, ICON_BOX(line).h - 1 + ICON_BOX(line).v);
    p[6] = GS_XY(xi, line->y);
    p[8] = GS_XY(xi + ICON_BOX(line).w, line->y + ICON_BOX(line).h);
    func_00105900((unsigned char *)(p), arg);
}

/* 0x00281090, 0x538 bytes, matching. Draws `n` lines of a menu with the cursor's bar on line `cursor`. */
void func_00281090(const MenuLine *lines, u8 n, u8 cursor, int arg)
{
    int i;
    int bright;
    int offered;

    SET_BLEND(BLEND_NORMAL, arg);
    func_002C65C0(-0x3C, lines[cursor].y - 2, 0x100, 0x1C, 0, (u8)func_002C5AE0(g_007725C8));
    for (i = 0; i < n; i++) {
        bright = i == cursor;
        offered = 1;
        switch (lines->icon) {
        case 1:
            offered = func_0022FF30();
            break;
        case 0xD:
            offered = func_0022FF90();
            break;
        case 5:
            offered = func_00230010();
            break;
        case 0xE:
            offered = func_00230050();
            break;
        }
        draw_line(lines, i, bright, offered, arg);
        lines++;
    }
}

/* 0x002815D0, 0x668 bytes, matching. The same with the two players' cursors (two armies). */
void func_002815D0(const MenuLine *lines, u8 n, const u8 *cursors, int arg, const int *ready)
{
    int i;
    int bright;
    int offered;
    u8 alpha;
    u8 a;

    SET_BLEND(BLEND_NORMAL, arg);
    alpha = func_002C5AE0(g_007725C8);
    a = ready[0] != 0 ? 0 : alpha;
    func_002C5C60(-0x3C, lines[cursors[0]].y - 2, 0x100, 0x1C, 0, 0x9E, lines[cursors[0]].y, 0, (u8)a);
    a = ready[1] != 0 ? 0 : alpha;
    func_002C5C60(-0x3C, lines[cursors[1]].y - 2, 0x100, 0x1C, 1, 0xBE, lines[cursors[1]].y, 0, (u8)a);
    for (i = 0; i < n; i++) {
        switch (lines->icon) {
        case 1:
            bright = i == cursors[0];
            if (!bright)
                bright = i == cursors[1];
            offered = func_0022FF30();
            break;
        case 0xD:
            bright = i == cursors[0];
            if (!bright)
                bright = i == cursors[1];
            offered = func_0022FF90();
            break;
        case 5:
            bright = i == cursors[0];
            if (!bright)
                bright = i == cursors[1];
            offered = func_00230010();
            break;
        case 0xE:
            bright = i == cursors[0];
            if (!bright)
                bright = i == cursors[1];
            offered = func_00230050();
            break;
        case 9:
        default:
            bright = i == cursors[0];
            if (!bright)
                bright = i == cursors[1];
            offered = 1;
            break;
        }
        draw_line(lines, i, bright, offered, arg);
        lines++;
    }
}

typedef struct { int k[22]; } HelpKinds;

/* 0x00281C40, 0x90 bytes, matching. The help kind of page `page` (3 becomes 6 in an Empire battle or with
 * func_0036D310). */
int func_00281C40(int page)
{
    HelpKinds kinds = *(HelpKinds *)g_00410F40;
    int kind = kinds.k[page];

    if (kind == 3 && (g_00669F6C == 1 || func_0036D310() != 0))
        kind = 6;
    return kind;
}

/* 0x00281CD0, 0x48 bytes, matching. */
int func_00281CD0(int page)
{
    HelpKinds kinds = *(HelpKinds *)g_00410FA0;

    return kinds.k[page];
}

/* 0x00281D20, 0x2F8 bytes, matching. Steps the frame window; on a page other than 0 with two armies, also
 * the marker of the player using the menu. */
void func_00281D20(int page, int player)
{
    short pos[4];
    u8 alpha;

    (*g_007725F4) = !func_001AE550(1.0f, &g_00772320[0], pos, &alpha, 0);
    if (page != 0 && (g_00669F60 & 2) != 0) {
        u64 *p;
        int tex = MARKER_TEX[player * 3] + 0x3F53;
        int u, v, yy, xx, x, y;

        p = (u64 *)func_00105860(func_00106C90((*g_0068F0F8), tex), 0);
        p[3] = func_00106C90((*g_0068F0F8), tex);
        (*g_007725F4) = !func_001AE550(1.0f, &g_00772320[12], pos, &alpha, 0) || (*g_007725F4) != 0;
        y = pos[1];
        v = MARKER_Y[player * 3];
        x = pos[0];
        u = MARKER_X[player * 3];
        p[4] = GREY(0x80);
        p[5] = GS_UV(u, v);
        p[7] = GS_UV(u + 0x1E, v + 0x16);
        yy = SCALE_Y(y);
        p[6] = (long long)(x * 16 + 0x7000) | (long long)((yy * 16 - 0xE00) / g_70000154 + 0x8000) << 16 | (u64)0xFFFE << 32;
        yy = SCALE_Y(y + 0x18);
        xx = (x + 0x20) * 16 + 0x7000;
        p[8] = (long long)xx | (long long)((yy * 16 - 0xE00) / g_70000154 + 0x8000) << 16 | (u64)0xFFFE << 32;
        func_00105900((unsigned char *)(p), 0);
    }
}

/* 0x00282020, 0x1CC bytes, matching. Page 0: the main menu's lines (sliding in), then its windows. */
void func_00282020(u8 *cursors, u8 *frame, u8 *grid, int *ready)
{
    const MenuLine *lines;
    unsigned short count;
    u32 n;
    u8 c, k;
    short pos[4];
    u8 alpha;

    if (g_00669F6C == 1) {
        count = 4;
        lines = g_00410E60;
    } else {
        count = 8;
        lines = g_00410E90;
    }
    c = count;
    n = (g_007725E4[0] >> 1) + 1;
    n = n < c ? n : c;
    k = n;
    if (g_007725E4[0] < c * 2 + 10)
        g_007725E4[0]++;
    if (g_00669F60 & 2)
        func_002815D0(lines, k, cursors, 0, ready);
    else
        func_00281090(lines, k, cursors[0], 0);
    (*g_007725F4) = !func_001AE550(1.0f, &g_00772320[5], pos, &alpha, 0) || (*g_007725F4) != 0;
    func_0028FBD0(pos[0], pos[1], 0, 0, alpha);
    func_001AE550(1.0f, &g_007725F8[0], pos, &alpha, 0);
    func_0028FE20(pos[0], pos[1], 0, 0, alpha);
    func_001AE550(1.0f, &g_007725F8[1], pos, &alpha, 0);
    func_00290390(pos[0], pos[1], 0, 0);
    func_001AE550(1.0f, &g_007725F8[2], pos, &alpha, 0);
    func_00290770(pos[0], pos[1], 0, 0);
}

/* A text shrunk to the width `w`, and a gauge (0 to 1). */
#ifdef SW2E_PC
#define LONG_TEXT(text, x, y, w, a) func_002C5160(16.0f, (char *)(text), (x), (y), (w), (a), 0, 0)
#define GAUGE(v, x, y, colour, w, a)                                    \
    func_001A85D0((v), 0.0f, 1.0f, (x), (y), 0, (colour), 0, (w), (a))
#else
#define LONG_TEXT(text, x, y, w, a) func_002C5160((char *)(text), (x), (y), (w), (a), 0, 16.0f)
#define GAUGE(v, x, y, colour, w, a)                                    \
    func_001A85D0((x), (y), 0, (colour), 0, (w), (a), (v), 0.0f, 1.0f)
#endif

/* Page 1's tables: the icons and stats shown, and their heights. */
typedef struct { int v[10]; } Ten;
typedef struct { int v[5]; } Five;
typedef struct { u8 v[20]; } WeaponRecord;       /* a weapon of the inventory (+0 its kind) */
extern int g_00411000[10], g_00411030[5], g_00411050[10], g_00411080[5];
extern const char *g_0042DC10[];          /* weapon kind names ("Cross Spear", ...) */
extern const char *g_0042DF00[];          /* item names */
extern const u8 g_00426620[];             /* a table block: +0x1D07 the items' levels (2 bytes each) */
extern const char g_00440540[];           /* "%d"? */
extern int g_0056CCA4_c[4];               /* the font's colours, seen apart */
void func_00120928(char *to, const char *from);
/* The item shown under the weapon: 0x10, none (nothing here sets another one). */
typedef enum { ITEM_FIRST, ITEM_NONE = 0x10 } ShownItem;

/* 0x002821F0, 0x890 bytes, matching. Page 1, the officer: window frame, then (unless `hidden`) name,
 * portrait, ten stat icons, level and experience, the weapon kind and five values. */
void func_002821F0(int x, int y, int w, int h, int a, int player, int hidden)
{
    Ten icons;
    Five stats;
    Ten icon_y;
    Five stat_y;
    WeaponRecord weapon;
    char text[128];
    ShownItem item;
    u32 officer;
    int i, colour, exp;
    int shown;
    u8 level, kind;
    u8 *portrait;

    icons = *(Ten *)g_00411000;
    stats = *(Five *)g_00411030;
    icon_y = *(Ten *)g_00411050;
    stat_y = *(Five *)g_00411080;
    officer = PLAYER_OFFICER(player);
    item = ITEM_NONE;
    func_002C7310(x, y, 0, w, h, 0x80, a);
    if (hidden != 0)
        return;
    FONT_COLOUR(6);
    FONT_SIZE(20.0f);
    func_00146270((const unsigned char *)(func_0019B280(text, officer)), x + 0x10, y + 0x16, a, 0);
    FONT_SIZE(16.0f);
    FONT_COLOUR(5);
    portrait = (u8 *)func_001A93A0(x + 0x10, y + 0x2E, 0, 0x3C, 0x44, 0x80, 0, 1);
    func_001A9B30(portrait, (u8)func_002C5C10(officer), 1);
    func_001AA2C0(portrait, 0);
    for (i = 0; i < 10; i++)
        func_002D67E0(icons.v[i], x + 0x50, y + icon_y.v[i], 0, a, 0x80);
    func_002F39F0(officer);
    func_002F4C40(officer);
    func_002F4DD0(officer);
    func_002F4F60(officer);
    level = (u8)func_002F41E0(officer) + 1;
    exp = func_002F34E0(officer);
    colour = func_002CAA90(officer, 9) != 0 ? 1 : 6;
    func_001204B0(text, g_00440540, level);
    FONT_COLOUR(colour);
    FONT_SIZE(14.0f);
    func_00146270((const unsigned char *)(text), x + 0x94, y + 0x2E, a, 0);
    FONT_SIZE(16.0f);
    FONT_COLOUR(5);
    colour = func_002CAA90(officer, 8) != 0 ? 1 : 6;
    func_001204B0(text, g_00440540, exp);
    FONT_COLOUR(colour);
    FONT_SIZE(14.0f);
    func_00146270((const unsigned char *)(text), x + 0x94, y + 0x40, a, 0);
    FONT_SIZE(16.0f);
    FONT_COLOUR(5);
    func_001204B0(text, g_00440540, exp);
    func_00120928(text, func_0019B340(officer));
    DRAW_TEXT(text, x + 0x94, y + 0x5C, a);
    func_002CA490(x + 0x40, y + 0xBB, 0, 0xC4, 8, 0x80, a);
    weapon = *(WeaponRecord *)func_0035DEC0(officer, (u8)func_002F5730(officer));
    shown = weapon.v[0];
    kind = shown == 0x78 ? 3 : shown % 4;
    if (kind >= 3) {
        LONG_TEXT(g_0042DC10[shown], x + 0x94, y + 0xC0, 0x70, a);
    } else {
        DRAW_TEXT(g_0042DC10[shown], x + 0x94, y + 0xC0, a);
    }
    if (item < ITEM_NONE && g_00669DB8 != 2) {
        if (*(u8 *)(g_00426620 + item * 2 + 0x1D07) >= 4) {
            LONG_TEXT(g_0042DF00[item], x + 0x94, y + 0xE4, 0x70, a);
        } else {
            DRAW_TEXT(g_0042DF00[item], x + 0x94, y + 0xE4, a);
        }
    }
    g_0056CCA4_c[0] = 5;
    g_0056CCA4_c[1] = 5;
    g_0056CCA4_c[2] = 5;
    g_0056CCA4_c[3] = 5;
    for (i = 5; i < 10; i++)
        GAUGE(func_002CA730(officer, stats.v[i - 5]), x + 0x94, y + stat_y.v[i - 5], i, 0x60, a);
}

/* 0x00282A80, 0x78 bytes, matching. Page 1's drawer. */
void func_00282A80(int player)
{
    short pos[4];
    u8 alpha;
    int done = !func_001AE550(1.0f, &g_00772320[13], pos, &alpha, 0);

    func_002821F0(pos[0], pos[1], pos[2], pos[3], 0, player, done);
    (*g_007725F4) = !done;

}

/* Page 8's title rectangles (0x004405C8, 0x004405D4) and per-kind ones (0x00440550). */
extern const struct { int u, v, w; } g_004405C8, g_004405D4, g_00440550[];

/* Three sprites of texture 0x3EE5 (inlined twice): the title's two parts and the kind's. */
#define TITLE_XYZ(x, y, z) ((u64)((x) * 16 + 0x7000) |                   \
                            (long long)(((y) * 16 - 0xE00) / g_70000154 + 0x8000) << 16 | \
                            (u64)(z) << 32)
#define TITLE_SPRITES(rgba, x2a, x2b, x2c) do {                          \
        for (i = 0; i < 3; i++)                                          \
            SPRITE_BEGIN(p[i], g_0068F0F0_a[0], 0x3EE5);                 \
        p[0][4] = (rgba);                                                \
        p[0][5] = GS_UV(g_004405D4.u, g_004405D4.v);                     \
        p[0][7] = GS_UV(g_004405D4.w + g_004405D4.u, g_004405D4.v + 0x10); \
        p[0][6] = TITLE_XYZ(x, y, 0xFFFE - z);                           \
        x2a = (int)((float)g_004405D4.w * 1.2f) + x;                     \
        p[0][8] = TITLE_XYZ(x2a, y + 0x13, 0xFFFE - z);                   \
        p[1][4] = (rgba);                                                \
        p[1][5] = GS_UV(g_004405C8.u, g_004405C8.v);                     \
        p[1][7] = GS_UV(g_004405C8.w + g_004405C8.u, g_004405C8.v + 0x10); \
        p[1][6] = TITLE_XYZ(x + 0x4D, y, 0xFFFE - z);                    \
        x2b = (int)((float)g_004405C8.w * 1.2f) + (x + 0x4D);            \
        p[1][8] = TITLE_XYZ(x2b, y + 0x13, 0xFFFE - z);                   \
        p[2][4] = (rgba);                                                \
        p[2][5] = GS_UV(g_00440550[kind].u, g_00440550[kind].v);         \
        p[2][7] = GS_UV(g_00440550[kind].w + g_00440550[kind].u, g_00440550[kind].v + 0x10); \
        p[2][6] = TITLE_XYZ(x + 0x5E, y + 2, 0xFFFE - z);                \
        x2c = (int)((float)g_00440550[kind].w * 1.2f) + (x + 0x5E);      \
        p[2][8] = TITLE_XYZ(x2c, y + 0x15, 0xFFFE - z);                   \
        for (i = 0; i < 3; i++)                                          \
            func_00105900((unsigned char *)(p[i]), arg);                 \
    } while (0)

/* 0x00282B00, 0x774 bytes, matching. Page 8's title; with a kind, drawn again additively at `alpha`. */
void func_00282B00(int x, int y, int z, int arg, u8 alpha, int kind)
{
    int glow_x2;
    int first_x0;
    int first_x1;
    u64 *p[3];
    int glow_x0;
    int i;
    int glow_x1;
    int first_x2;

    TITLE_SPRITES(GREY(0x80), first_x0, first_x1, first_x2);
    if (kind != 0) {
        SET_BLEND(BLEND_ADD, arg);
        TITLE_SPRITES(GREY(alpha), glow_x0, glow_x1, glow_x2);
        SET_BLEND(BLEND_NORMAL, arg);
    }
}

/* One sprite of texture 0x3F7C (u 0xE0-0xFF, v 0x30-0x3F) at (x, y), 32 x 16 (inlined). */
#define MARK_SPRITE(rgba) do {                                          \
        SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F7C);                            \
        p[4] = (long long)(int)(alpha & 0xFF) << 24 | 0x3F80000000808080LL; \
        p[5] = 0x03080E08;                                              \
        p[7] = 0x03F80FF8;                                              \
        p[6] = GS_XY(x, y);                                             \
        p[8] = GS_XY(x + 0x20, y + 0x10);                               \
        p[4] = (rgba);                                                  \
        func_00105900((unsigned char *)(p), arg);                                          \
    } while (0)

/* 0x00283280, 0x374 bytes, matching. A mark, then the same added at `alpha`. */
void func_00283280(int x, int y, int w, int h, u8 alpha, int arg)
{
    u64 *p;

    MARK_SPRITE(GREY(0x80));
    SET_BLEND(BLEND_ADD, arg);
    MARK_SPRITE(GREY(alpha));
    SET_BLEND(BLEND_NORMAL, arg);
}


/* An item's slot (u 0x100-0x16F, v 0xC0-0xD3) lit when func_002F4900 is 1 (inlined; the
 * sprite is begun by the caller). */
#define ITEM_GREY(a) ((long long)(int)((a) & 0xFF) << 24 | 0x3F80000000808080LL)
#define ITEM_SPRITE(xy0, xy1, lit) do {                                \
        u64 g_;                                                         \
        p[4] = ITEM_GREY(alpha);                                        \
        p[5] = 0x0C081008;                                              \
        p[7] = 0x0D3816F8;                                              \
        p[6] = (xy0);                                                   \
        p[8] = (xy1);                                                   \
        g_ = (u8)((lit) == 1 ? 0x80 : 0x4A);                            \
        p[4] = g_ | g_ << 8 | g_ << 16 | (u64)alpha << 24 | 0x3F80000000000000ULL; \
        func_00105900((unsigned char *)(p), 0);                         \
        SET_BLEND(BLEND_NORMAL, 0);                                     \
    } while (0)

#pragma push
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
/* 0x00283600, 0x6C0 bytes, matching. Page 8 (the items, 4 columns of 10): the list (func_0029C140), its
 * title, and the slots above func_003DCB30's level lit. */
void func_00283600(int player, u8 cursor)
{
    u64 *p;
    u32 officer = PLAYER_OFFICER(player);
    short pos[4];
    u8 alpha;
    int done, col, row, k, x, y, i;

    func_0029C140(officer, cursor, 1);
    (*g_007725F4) = (*g_00772D54);
    done = (func_001AE550(1.0f, &g_00772320[30], pos, &alpha, 0) != 0) ^ 1;
    alpha = func_002C5AE0(G_7725C8);
    func_00282B00(pos[0], pos[1], 0, 0, alpha, func_0027FE00(player));
    (*g_007725F4) = (*g_00772D54) != 0 || done != 0;
    if (done == 0) {
        if (func_0027FD90(player) != 0) {
            SET_BLEND(BLEND_ADD, 0);
            SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F67);
            ITEM_SPRITE(GS_XYZ(20, 115, 0xFFFE), GS_XYZ(132, 138, 0xFFFE),
                        func_002F4900(officer, func_002F6A60(officer)));
            func_00283280(7, 0x66, 0x20, 0x10, alpha, 0);
        }
        for (col = 0, k = 0, x = 0x14; col < 4; col++, k += 10, x += 0x78) {
            for (row = 0, y = 0x90; row < 10; row++, y += 0x14) {
                i = row + k;
                if (func_0027FD20(player, i) == 0)
                    continue;
                SET_BLEND(BLEND_ADD, 0);
                switch (col) {
                case 0:
                    SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F65);
                    break;
                case 1:
                    SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F69);
                    break;
                case 2:
                    SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F68);
                    break;
                case 3:
                    SPRITE_BEGIN(p, (*g_0068F0F8), 0x3F66);
                    break;
                }
                ITEM_SPRITE(GS_XY(x, y), GS_XY(x + 0x70, y + 0x14),
                            func_002F47A0(officer, i) == 0 ? 0 : func_002F4900(officer, i));
                func_00283280(x - 0x0D, y + 3, 0x20, 0x10, alpha, 1);
            }
        }
    }
}
#pragma pop

extern u8 g_00440430[], g_00440437[], g_0044043E[];   /* per level: a picture */
extern struct { int x, y; } g_00410DE0[][4];             /* per kind: four icons */
void func_002D15C0(int x, int y, int a, int alpha, int b, int kind);

/* 0x00283CC0, 0x2AC bytes, matching. Page 6 (the bodyguards): by the officer's kind (func_0035DE00), a
 * picture of the level (0-6) and the guards. */
void func_00283CC0(int player)
{
    u8 level;
    u8 n;
    int kind;
    u32 officer = PLAYER_OFFICER(player);
    int i;
    u8 type;

    level = (u8)((u8)((u32)(u8)func_002F41E0(officer) >> 1) > 6 ? 6 : (u8)((u32)(u8)func_002F41E0(officer) >> 1));
    type = func_0035DE00(officer);
    n = (u8)((u8)((int)func_003DCB00(player) / 2) > 6 ? 6 : (u8)((int)func_003DCB00(player) / 2));
    (*g_00772D54) = 0;
    switch (type) {
    case 1:
        if (g_00440430[(u8)level] < 10) {
            func_002D2A80(0, 0, g_00440430[(u8)level], 0, 0, 0x80);
            kind = 0;
        } else {
            func_002D2A80(0, 0, g_00440430[(u8)level], 0, 1, 0x80);
            kind = 1;
        }
        func_0028AD00(0, level, n, player);
        break;
    case 0:
        func_002D2A80(0, 0, g_00440437[(u8)level], 0, 2, 0x80);
        func_0028B1D0(0, level, n, player);
        kind = 2;
        break;
    case 2:
        func_002D2A80(0, 0, g_0044043E[(u8)level], 0, 3, 0x80);
        func_0028B730(0, level, n, player);
        kind = 3;
        break;
    }
    for (i = 0; i < 4; i++)
        func_002D67E0(i + 0x1A, g_00410DE0[kind][i].x, g_00410DE0[kind][i].y, 0, 0, 0x80);
    func_002D32B0(0, 0, 0x80, 0, officer, kind);
    func_002D15C0(0xE0, 0x38, 0, 0x80, 0, type);
    (*g_007725F4) = 0;
}

void func_0029C690(u8 *map, u8 *frame, int a);

/* 0x00283F70, 0x2C bytes, matching. Page 2's drawer (the map). */
void func_00283F70(u8 *map, u8 *frame, int a)
{
    func_0029C690(map, frame, a);
    (*g_007725F4) = (*g_00772D54);
}

/* 0x00283FA0, 0x2C bytes, matching. Page 3's drawer (the units). */
void func_00283FA0(int player, u8 *grid, u8 *page)
{
    func_0029CC10(player, PS2_ADDR(grid), page);
    (*g_007725F4) = (*g_00772D54);
}

#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"

/* A 4 x 4 matrix, its rows and its 16 numbers. */
typedef union {
    float f[4] __attribute__((aligned(16)));
    struct { float x, y, z, w; } s;
    struct { float r, g, b, a; } c;
} Row;
typedef union {
    float f[4][4] __attribute__((aligned(16)));
    struct { Row x, y, z, w; } v;
    struct {
        float xx, xy, xz, xw, yx, yy, yz, yw;
        float zx, zy, zz, zw, wx, wy, wz, ww;
    } m;
} Mat;

/* t = m turned by `angle` about its own place. */
static inline void turn_in_place(Mat *t, Mat *m, float angle)
{
    Mat r;
    Row back = { { 0.0f } };

    back.s.x = -m->m.wx;
    back.s.y = -m->m.wy;
    back.s.z = -m->m.wz;
    back.s.w = -m->m.ww;
    m4_move(t, m, &back);
    m4_turn_y(&r, t, angle);
    m4_move(t, &r, &m->v.w);
}

static inline void place(Mat *m, const float *at)
{
    m->m.wx = at[0];
    m->m.wy = at[1];
    m->m.wz = at[2];
    m->m.ww = at[3];
}

void func_002CDB70(float time, int x, int y, int a, int layer, int col);

/* Page 5's record `i` (0x110 bytes: +0 its time, +8 its position, +0x10 its text). */
#define RECORD(records, i) ((records) + (i) * 0x110)

typedef enum { NO, YES } Flag;
/* The two players' maps: the look byte. */
typedef struct {
    u8 unknown_0[0x283];
    struct { u8 f0 : 1, f1 : 1, f2 : 1, f3 : 5; } flags;    /* +0x283 */
    u8 unknown_284[0xC];
} PlayerMap;
extern PlayerMap g_0073DA20[];
extern int g_007725E8_m[];               /* the player of page 5 */
extern float g_007725E0_m[];             /* its marker's angle */
static inline Flag map_hidden(int p) { return g_0073DA20[p].flags.f2 == 0 ? NO : YES; }

#define RECORDS PS2_LOADP(u8 *, records)
#define RECORD_COUNT (*(u32 *)(RECORDS + 0x1100))
#define RECORD_HEAD (*(int *)(RECORDS + 0x1104))
/* Record i's time at height y1, and its text. */
#define SHOW_RECORD(i, y1) \
    do { \
        func_002CDB70((float)*(int *)RECORD(RECORDS, i), x + 0x10, y1, 0x0C, blend, 6); \
        func_00147160(RECORD(RECORDS, i) + 0x10, (unsigned char *)text, 400, 0, 0); \
    } while (0)

#pragma push
#pragma inline_depth(8)
#pragma opt_propagation off
/* 0x00283FD0, 0x974 bytes, matching. Page 5, the battle records: the window frame, then (unless
 * `hidden`) a turning marker at the chosen record's position, three records (the newest first
 * once there are 16) and a scroll bar. */
void func_00283FD0(int x, int y, int z, int w, int h, int blend, int a, u8 **records, int one,
                   u8 cursor, int scroll, int hidden)
{
    Mat base = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f },
                   { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } } };
    Mat t;
    float pos[4];
#ifndef SW2E_PC
    char text[256];
#else
    char text[400];             /* (the size handed to 0x00147160) */
#endif
    u8 shown;
    int i, j;

    SET_BLEND(BLEND_NORMAL, blend);
    func_002C7310(x, y, z, w, h, 0x80, blend);
    if (hidden != 0)
        return;
    shown = RECORD_COUNT < 3 ? RECORD_COUNT : 3;
    if (shown > 0) {
        u8 k = (RECORD_HEAD - cursor + 0x0F) & 0x0F;
        float *at = (float *)(RECORD(RECORDS, k) + 8);

        if (at[0] > 0.0f || at[1] > 0.0f) {
            func_0028EED0(pos, at);
            if (!map_hidden(g_007725E8_m[0])) {
                func_001911A0(pos, (float *)(RECORD(RECORDS, k) + 8));
                place(&base, pos);
                turn_in_place(&t, &base, g_007725E0_m[0]);
                DRAW_MARK(7, &t);
                g_007725E0_m[0] += 0.05f;
            }
        }
        func_002C99F0(x + 8, y + 0x38, 0, 0x1A0, 0x34, 0x80, blend);
    }
    s_0056CCA4.g_0056CCCC = 0x12;
    if (shown == 1) {
        func_002CDB70((float)*(int *)RECORDS, x + 0x10, y + 0x3A, 0x0C, blend, 6);
        func_00147160(RECORDS + 0x10, (unsigned char *)(text), 400, 0, 0);
        DRAW_TEXT(text, x + 0x10, y + 0x48, blend);
    } else if (RECORD_COUNT < 0x10) {
        for (i = 0; i < 3; i++) {
            j = RECORD_COUNT - ((cursor - 1) + i) - 1;
            if (j >= 0 && j < RECORD_COUNT) {
                SHOW_RECORD(j, y + 8 + (2 - i) * 0x32);
                DRAW_TEXT(text, x + 0x10, y + 0x16 + (2 - i) * 0x32, blend);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            j = (cursor - 1) + i;
            if (j >= 0 && j < RECORD_COUNT) {
                j = (RECORD_HEAD - j + 0x0F) & 0x0F;
                SHOW_RECORD(j, y + 8 + (2 - i) * 0x32);
                DRAW_TEXT(text, x + 0x10, y + 0x16 + (2 - i) * 0x32, blend);
            }
        }
    }
    s_0056CCA4.g_0056CCCC = 0x14;
    if (RECORD_COUNT > 2) {
        u32 n = RECORD_COUNT;

        if (n == 0)
            n = 1;
        func_001A3460(x + 0x1A8, y + 8, 0, 0x10, 0x97, 0x80, n, 1, n - 1 - cursor, blend);
    }
}
#pragma pop

/* 0x00284950, 0xC0 bytes, matching. Page 5's drawer. */
void func_00284950(u8 **records)
{
    u8 *state = (u8 *)records;
    short pos[4];
    u8 alpha;
    u8 cursor = state[4];
    int scroll = (u8)(state[5] - cursor);
    int done = !func_001AE550(1.0f, &g_00772320[27], pos, &alpha, 0);

    (*g_007725F4) = done != 0 || (*g_007725F4) != 0;
    func_00283FD0(pos[0], pos[1], 0, pos[2], pos[3], 0, 0, records, 1, cursor, scroll, done);
}

/* 0x00284A10, 0x6C bytes, matching. Page 7's drawer: two lines. */
void func_00284A10(u8 cursor)
{
    u32 n = (g_007725E4[0] >> 1) + 1;
    u8 c;

    n = n < 2 ? n : 2;
    c = n;
    if (g_007725E4[0] < 0x0E)
        g_007725E4[0]++;
    func_00281090(g_00410EF0, c, cursor, 0);
}


/* 0x00284A80, 0xDC bytes, matching. Page 9's list: two values and whether each can be used. */
void func_00284A80(int x, int y, int a, int b, int cursor)
{
    u8 values[2];
    int offered[2];
    u32 i;

    for (i = 0; i < 2; i++) {
        values[i] = func_0036DD30(0, i);
        offered[i] = func_0036F290(0, i);
    }
#ifdef SW2E_PC
    func_0029A1C0(x, y, a, b, values, 2, cursor, PS2_ADDR(offered), 0, 0, 1);
#else
    func_0029A1C0(x, y, a, b, values, 2, cursor, offered, 0, 0, 1);
#endif
}

/* 0x00284B60, 0xD4 bytes, matching. Page 9's drawer: the list and the chosen value. */
void func_00284B60(int player, u8 *grid, u8 *page)
{
    short pos[4];
    u8 alpha;
    u32 value;

    (*g_00772D54) = 0;
    (*g_00772D54) = !func_001AE550(1.0f, &g_00772320[33], pos, &alpha, 0) || (*g_00772D54) != 0;
    func_00284A80(pos[0], pos[1], 0, 0, page[0]);
    value = func_0036DD30(0, page[0]);
    if (value < 0x1F)
        func_0029A8F0(0x154, 0x68, 0, 0, value, !func_0036F290(0, page[0]));
}


/* 0x00284C40, 0xF8 bytes, matching. Page 10's list: its entries' values and whether each can be used. */
void func_00284C40(int x, int y, int a, int b, int cursor)
{
    u8 values[6];
    int offered[6];
    u32 entry;
    u32 i;

    for (i = 0; i < 6; i++) {
        entry = func_00234B50(i);

        if (entry > 5)
            break;
        values[i] = func_003F6CA0(0, entry);
        offered[i] = func_003F77F0(0, entry);
    }
    func_0029ABA0(x, y, a, b, (unsigned char *)(values), func_003F7AE0(0), cursor, offered, 0);
}

/* 0x00284D40, 0x1AC bytes, matching. Page 10's drawer: the list, then the chosen entry against the
 * current one (func_003F7090: which is better). */
void func_00284D40(int player, u8 *grid, u8 *page)
{
    short pos[4];
    u8 alpha;
    u32 chosen, current;
    int diff;
    int entry, now;
    int same, differ, first;

    (*g_00772D54) = 0;
    (*g_00772D54) = !func_001AE550(1.0f, &g_007725F8[4], pos, &alpha, 0) || (*g_00772D54) != 0;
    func_00284C40(pos[0], pos[1], 0, 0, page[0]);
    func_001AE550(1.0f, &g_007725F8[5], pos, &alpha, 0);
    func_0029B5A0(pos[0], pos[1], 0, 0, 0);
    chosen = func_003F6CA0(0, func_00234B50(page[0]));
    current = func_003F6C10(1);
    diff = func_003F7090(chosen, current);
    entry = page[page[0] + 2];
    now = func_003F6BE0(0);
    same = entry == now;
    differ = (same != 0) ^ 1;
    first = 0;
    if (!differ || diff <= 0)
        ;
    else
        first = 1;
    func_0029B1C0(pos[0] + 0x0C, pos[1] + 0x30, 0, 0, chosen, first, 1, diff > 0, 0, same);
    func_0029B1C0(pos[0] + 0xAC, pos[1] + 0x30, 0, 0, current, differ && diff < 0, 1, diff < 0, 0, 0);
}

/* 0x00284EF0, 0x8 bytes, matching. Page 11's drawer: empty. */
void func_00284EF0(void)
{
}

void func_002989E0(int player, int x, int y, int a);
void func_002966C0(int a, int b, int x, int y, int c, int player, int d);

/* 0x00284F00, 0xF4 bytes, matching. Page 12's drawer: four lines and two windows. */
void func_00284F00(int player, u8 cursor)
{
    u32 n = (g_007725E4[0] >> 1) + 1;
    short pos[4];
    u8 alpha;
    u8 c;

    n = n < 4 ? n : 4;
    c = n;
    if (g_007725E4[0] < 0x12)
        g_007725E4[0]++;
    func_00281090(g_00410F10, c, cursor, 0);
    func_001AE550(1.0f, &g_00772320[13], pos, &alpha, 0);
    func_002989E0(player, pos[0], pos[1], 0);
    func_001AE550(1.0f, &g_00772320[14], pos, &alpha, 0);
    func_002966C0(0, 0, pos[0], pos[1], 0, player, func_003DD680(player) + 0x10);
}

/* 0x00285000, 0x8 bytes, matching. Page 13's drawer: empty. */
void func_00285000(int k)
{
}

/* 0x00285010, 0x8 bytes, matching. Page 14's drawer: empty. */
void func_00285010(void)
{
}

extern char g_007B4E60[], g_007B5062[];   /* text buffers */
extern const char g_004405F0[];
u32 func_003F55E0(void);
extern u8 g_006A1D58[][0x68];             /* the soldier groups */
extern u8 g_00693970[];                  /* the game state (the groups at +0xE3E8) */

/* 0x00285020, 0x564 bytes, matching. Page 15 (a mission?): the window, the group's name in messages 0-3,
 * its state (messages 4-11 by func_003F55E0) and a timer mark. */
void func_00285020(int x, int y, int w, int h, u8 alpha, int a, int hidden)
{
    char name[32];
    char *buf = g_007B4E60, *out = g_007B5062;
    u32 state;
    int limit, entry, i;
    u8 *group;

    if (func_003F5650() == 0)
        return;
    func_002C7310(x, y, 0, w, h, alpha, a);
    if (hidden != 0)
        return;
    i = func_003F5560();
    state = func_003F55E0();
    limit = func_003F55F0();
    entry = func_003F5600();
    group = g_00693970 + 0xE3E8 + i * 0x68;
    func_003DD730(PS2_ADDR(name), group);
    func_003E41A0(x + 0x10, y + 0x48, 0, a, 0);
    func_003E41A0(x + 0x10, y + 0x88, 0, a, 1);
    func_003E41A0(x + 0x10, y + 0xAC, 0, a, 2);
    if (PS2_LOADP(u8 *, group)[0x79] == 0)
        func_001204B0(buf, func_00372CF0(2), name, name);
    else
        func_001204B0(buf, func_00372CF0(0), name, name);
    func_00147160((u8 *)buf, (unsigned char *)(out), 400, 0, 0);
    DRAW_TEXT(out, x + 0x18, y + 8, a);
    if (PS2_LOADP(u8 *, group)[0x79] == 0)
        func_001204B0(buf, func_00372CF0(3), name);
    else
        func_001204B0(buf, func_00372CF0(1), name);
    func_00147160((u8 *)buf, (unsigned char *)(out), 400, 0, 0);
    DRAW_TEXT(out, x + 0x18, y + 0xC0, a);
    switch (state) {
    case 0:
        func_001204B0(buf, func_00372CF0(4), func_0030CB80(entry));
        break;
    case 1:
        func_001204B0(buf, func_00372CF0(5), func_0030CB80(entry));
        break;
    case 2:
        func_001204B0(buf, func_00372CF0(6));
        break;
    case 3:
        func_001204B0(buf, func_00372CF0(7), func_0030CB80(entry));
        break;
    case 4:
        func_001204B0(buf, func_00372CF0(8), func_0030CB80(entry));
        break;
    case 5:
        func_001204B0(buf, func_00372CF0(9), name);
        break;
    case 6:
        func_001204B0(buf, func_00372CF0(10), name);
        break;
    case 7:
        func_001204B0(buf, func_00372CF0(11));
        break;
    default:
        func_001204B0(buf, g_004405F0);
        break;
    }
    func_00147160((u8 *)buf, (unsigned char *)(out), 400, 0, 0);
    DRAW_TEXT(out, x + 0x18, y + 0x5C, a);
    if (limit * 3000 - g_00669F9C >= 0)
        func_003E3270(x + 0x18, y + 0x9C, 0, 0x80, a, limit * 3000 - g_00669F9C);
}

/* 0x00285590, 0x80 bytes, matching. Page 15's drawer. */
void func_00285590(void)
{
    short pos[4];
    u8 alpha;

    int done;

    (*g_00772D54) = 0;
    done = !func_001AE550(1.0f, &g_007725F8[3], pos, &alpha, 0);
    (*g_00772D54) = done != 0 || (*g_00772D54) != 0;
    func_00285020(pos[0], pos[1], pos[2], pos[3], alpha, 0, done);
}

/* 0x00285610, 0x6C bytes, matching. Page 16's drawer: two lines. */
void func_00285610(u8 cursor)
{
    u32 n = (g_007725E4[0] >> 1) + 1;
    u8 c;

    n = n < 2 ? n : 2;
    c = n;
    if (g_007725E4[0] < 0x0E)
        g_007725E4[0]++;
    func_00281090(g_00410EF0, c, cursor, 0);
}


/* 0x00285680, 0x1C bytes, matching. Page 17's drawer. */
void func_00285680(void)
{
    func_002DB9A0();
}

/* 0x002856A0, 0x2C bytes, matching. Page 18's drawer: page 16's lines with line 1 chosen. */
void func_002856A0(void)
{
    func_00281090(g_00410EF0, 2, 1, 0);
}
