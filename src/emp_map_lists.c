/*
 * emp_map_lists.c - Empire screen windows around the map of Japan: the map marker arrow linking a
 * list line to a place on the map, officer lists with their markers, an officer's skill panel,
 * a base list, a pick panel, a strategy card and the pre-battle formation panel.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_MAP_LISTS_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original callers set the float up last (same registers). */
#define SW2E_OWN_PROTO_func_002C4C50
void func_002C4C50(char *, int, int, int, int, int, int, float);
#define TITLE_TEXT(s, text, x, y, w, layer, a, style) func_002C4C50(text, x, y, w, layer, a, style, s)
#else
#define TITLE_TEXT func_002C4C50
#endif
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

float sqrtf(float x);

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_002D37C0(int x, int y, int z, int w, int h, int a5, int a6, int layer, int kind,
                   int level);   /* passes everything on to func_002D3490 */
void func_003E3770(int x, int y, int z, int w, int h, int layer, int colour, int alpha);
char *func_00120928(char *to, const char *from);  /* strcpy */

/* Our own functions, in address order. */
void func_00295070(int x, int y, int w, float *mark, int layer, int kind, int mode, int marked);
void func_002969B0(int x, int y, int z, int unused3, int unused4, int layer, u8 *rec, int unused7,
                   int hide);
void func_00296F20(int x, int y, int z, int unused3, int unused4, int layer, u8 *rec, int unused7,
                   int hide);
void func_00298670(int player, u8 *officer, int x, int y, int layer);
void func_00299B90(int x, int y, int z, int unused3, int layer, int kind, u8 *list, int total,
                   int shown, u8 cursor, u8 sel, int unused11, u8 alpha);
void func_0029A540(int x, int y, int z, int w, u8 *st);
void func_0029A8F0(int x, int y, int z, int layer, u32 value, int refused);
u8 *func_0029B100(int k);
void func_0029BBC0(void *a, u8 *b, void *c, u8 d, int e, u8 *f);

/* The text style (0x0056CCA4: the four corners' colours, 0x0056CCC0/C4 the glyph size). */
#define TEXT_COLOUR(i) (((int *)PS2_PTR(0x0056CCA4))[i])
#define TEXT_SIZE_X (*(float *)PS2_PTR(0x0056CCC0))
#define TEXT_SIZE_Y (*(float *)PS2_PTR(0x0056CCC4))
#define TEXT_SPACING (*(u8 *)PS2_PTR(0x0056CCCC))   /* ? */

static void text_colour(int c)
{
    TEXT_COLOUR(0) = c;
    TEXT_COLOUR(1) = c;
    TEXT_COLOUR(2) = c;
    TEXT_COLOUR(3) = c;
}

static inline void text_size(float s)
{
    TEXT_SIZE_X = s;
    TEXT_SIZE_Y = s;
}

/* Settings words. */
#define SETTING(a) (*(int *)PS2_PTR(a))

/* The side whose turn it is (index into the 0x290-byte side records at 0x0073DA20). */
#define CUR_SIDE (*(int *)PS2_PTR(0x00772D4C))

/* The map in use (one of five when the setting at 0x00669DB8 is 2). */
static int current_map(void)
{
    if (SETTING(0x00669DB8) == 2)
        return SETTING(0x00669DC0 + (SETTING(0x00669F98) % 5) * 4);
    return SETTING(0x00669DC0);
}

/* A GS XYZ2 value from screen floats (12.4 fixed point, z = 0), built as the original does
 * (vftoi4, each part a sign-extended 32-bit int). */
static inline u64 gs_xyz_f(float x, float y)
{
    int ix = (int)(x * 16.0f);
    int iy = (int)(y * 16.0f);

    return (u64)(long long)ix | ((u64)(long long)iy << 16);
}

/* A GS UV value for texel cell `cu`, `cv` (the centre of a 16-texel cell). */
static u64 gs_uv_cell(int cu, int cv)
{
    return (u64)(long long)(cu * 16 | 8) | ((u64)(long long)(cv * 16 | 8) << 16);
}

/* Fills the colours and texture corners of a 4-vertex sprite packet (vertices at +0x20 + i*0x18:
 * RGBAQ, UV, XYZ2) with the marker cell of kind `kind` (table 0x00440BA0, 12 bytes each). */
static void marker_uvs(u8 *spr, int kind)
{
    const int *cell = (const int *)PS2_PTR(0x00440BA0 + kind * 12);
    u64 rgba = 0x3F80000080808080ULL;
    int u = cell[0], v = cell[1];

    *(u64 *)(spr + 0x28) = gs_uv_cell(u + 1, v + 1);
    *(u64 *)(spr + 0x40) = gs_uv_cell(u + 3, v + 1);
    *(u64 *)(spr + 0x58) = gs_uv_cell(u + 1, v + 3);
    *(u64 *)(spr + 0x70) = gs_uv_cell(u + 3, v + 3);
    *(u64 *)(spr + 0x20) = rgba;
    *(u64 *)(spr + 0x38) = rgba;
    *(u64 *)(spr + 0x50) = rgba;
    *(u64 *)(spr + 0x68) = rgba;
}

#define MARK_STEP_X 2.1428573f   /* 0x40092493: 15/7, half the arrow's width? */

/* 0x00295070, 0xBF8 bytes. Draws a map marker bar of width `w` at (x, y) with the cell of kind
 * `kind`, and with `marked` an arrow from the bar's left (mode 0) or right (mode 1) end to the
 * screen point `mark` (which is moved by the arrow's width as the original does). */
void func_00295070(int x, int y, int w, float *mark, int layer, int kind, int mode, int marked)
{
    u8 *spr[2];
    u8 *pk;
    int i, tex;
    float ybase, x0, x1, bx, by, dx, dy, len, ny, nx;

    y += 0x1C;
    pk = func_001050F0();
    *(u64 *)(pk + 0x10) = 0x3000D;
    *(u64 *)(pk + 0x18) = 0x48;
    func_00105230(pk, layer);

    tex = *(int *)PS2_PTR(0x00440BA8 + kind * 12) + 0x3F53;
    for (i = 0; i < 2; i++) {
        spr[i] = func_00105B40(func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), tex), 0);
        *(u64 *)(spr[i] + 0x18) = func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), tex);
    }

    /* the bar */
    ybase = 1920.0f + 1.1666666f * ((float)y * 0.5f);
    x0 = (float)x + 1792.0f;
    x1 = (float)(x + w) + 1792.0f;
    *(u64 *)(spr[0] + 0x30) = gs_xyz_f(x0, ybase + 1.0f);
    *(u64 *)(spr[0] + 0x48) = gs_xyz_f(x1, ybase + 1.0f);
    *(u64 *)(spr[0] + 0x60) = gs_xyz_f(x0, ybase);
    *(u64 *)(spr[0] + 0x78) = gs_xyz_f(x1, ybase);
    marker_uvs(spr[0], kind);
    func_00105BE0(spr[0], layer);

    if (marked == 0)
        return;

    if (mark != 0) {
        mark[2] = 0.0f;
        if (mode == 1) {
            bx = x1;
        } else if (mode == 0) {
            bx = x0;
        } else {
            bx = x1;   /* the original reads stale values here; callers pass 0 or 1 */
        }
        by = ybase + 1.0f;
        dx = mark[0] - bx;
        dy = mark[1] - by;
        if (mode != 0 && mode != 1)
            dx = dy = 0.0f;

        len = SW2E_NZ(sqrtf(dx * dx + dy * dy));
        ny = (dy / len) * 2.0f;
        len = SW2E_NZ(sqrtf(dx * dx + dy * dy));
        nx = (dx / len) * 2.0f;

        if (mode == 1) {
            if (ny * nx < 0.0f) {
                *(u64 *)(spr[1] + 0x30) = gs_xyz_f(bx, by);
                *(u64 *)(spr[1] + 0x48) = gs_xyz_f(mark[0], mark[1]);
                bx -= MARK_STEP_X;
                by -= 1.0f;
                *(u64 *)(spr[1] + 0x60) = gs_xyz_f(bx, by);
                mark[0] -= MARK_STEP_X;
                mark[1] -= 1.0f;
                *(u64 *)(spr[1] + 0x78) = gs_xyz_f(mark[0], mark[1]);
            } else {
                bx -= MARK_STEP_X;
                *(u64 *)(spr[1] + 0x30) = gs_xyz_f(bx, by);
                mark[0] -= MARK_STEP_X;
                *(u64 *)(spr[1] + 0x48) = gs_xyz_f(mark[0], mark[1]);
                bx += MARK_STEP_X;
                by -= 1.0f;
                *(u64 *)(spr[1] + 0x60) = gs_xyz_f(bx, by);
                mark[0] += MARK_STEP_X;
                mark[1] -= 1.0f;
                *(u64 *)(spr[1] + 0x78) = gs_xyz_f(mark[0], mark[1]);
            }
        } else if (mode == 0) {
            if (0.0f < ny * nx) {
                *(u64 *)(spr[1] + 0x30) = gs_xyz_f(bx, by);
                *(u64 *)(spr[1] + 0x48) = gs_xyz_f(mark[0], mark[1]);
                bx += MARK_STEP_X;
                by -= 1.0f;
                *(u64 *)(spr[1] + 0x60) = gs_xyz_f(bx, by);
                mark[0] += MARK_STEP_X;
                mark[1] -= 1.0f;
                *(u64 *)(spr[1] + 0x78) = gs_xyz_f(mark[0], mark[1]);
            } else {
                bx += MARK_STEP_X;
                *(u64 *)(spr[1] + 0x30) = gs_xyz_f(bx, by);
                mark[0] += MARK_STEP_X;
                *(u64 *)(spr[1] + 0x48) = gs_xyz_f(mark[0], mark[1]);
                bx -= MARK_STEP_X;
                by -= 1.0f;
                *(u64 *)(spr[1] + 0x60) = gs_xyz_f(bx, by);
                mark[0] -= MARK_STEP_X;
                mark[1] -= 1.0f;
                *(u64 *)(spr[1] + 0x78) = gs_xyz_f(mark[0], mark[1]);
            }
        }
        marker_uvs(spr[1], kind);
        func_00105BE0(spr[1], layer);
    }

    pk = func_001050F0();
    *(u64 *)(pk + 0x10) = 0x8000000044ULL;
    *(u64 *)(pk + 0x18) = 0x43;
    func_00105230(pk, layer);
}

/* The screen point (x, y, ?, 1) of officer `o`'s place on the map: a fixed point for the two
 * special areas of maps 3 and 4 (when the byte at 0x00669FB3 is set), else his position, put
 * through func_001911A0 then the camera's projection matrix (+0x100 of the camera at
 * 0x0045D2C0) and divided by w. */
static inline void officer_mark(u8 *o, float out[4])
{
    float pos[2], v[4];
    float (*m)[4];
    float fx = (float)o[0x46] * 1000.0f + 500.0f + 0.0f;
    float fy = (float)o[0x47] * 1000.0f + 500.0f + 0.0f;
    int map = current_map();
    int inside = 0, i;

    if (map == 3 || map == 4) {
        const int *r = (const int *)PS2_PTR(0x00440B70);

        for (i = 0; i < 2; i++, r += 4) {
            if ((float)r[0] < fx && fx < (float)r[2] && (float)r[1] < fy && fy < (float)r[3]) {
                inside = 1;
                break;
            }
        }
    }
    if (inside && *(u8 *)PS2_PTR(0x00669FB3) != 0) {
        pos[0] = *(float *)PS2_PTR(0x00440B90);
        pos[1] = *(float *)PS2_PTR(0x00440B94);
    } else {
        func_00291F10(o, pos);
    }
    func_001911A0(v, pos);

    m = (float (*)[4])PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x100);
    for (i = 0; i < 4; i++)
        out[i] = m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i] * v[3];
    {
        float inv = 1.0f / out[3];

        for (i = 0; i < 4; i++)
            out[i] *= inv;
    }
    /* The original then computes |x - 2048| > 256 and |y - 2048| (an off-screen test?) but
     * ignores the result. */
}

/* Whether officer `o` gets a map marker (flags at +0x80; +8 his record in the table at
 * 0x005BA6A0, 0x2C bytes each, record 0x215 special). */
static inline int officer_marked(u8 *o)
{
    u32 f = *(u32 *)(o + 0x80);

    if (!(f & 0x400000) &&
        (int)(*(u32 *)(o + 8) - *(u32 *)PS2_PTR(0x005BA6A0)) / 0x2C != 0x215 && (f & 0x40000))
        return 0;
    if (f & 0x8000000)
        return 1;
    return (f & 1) && !(f & 0x8C40002);
}

/* The officer list drawn by func_002969B0 / func_00296F20: up to `count` lines (stopping at an
 * empty slot) with the officer's name in his side's colour. */
static inline void officer_lines(int x, int y, int z, int layer, u8 *rec, int list, int count_at)
{
    char text[136];
    u8 colour;
    int i;

    for (i = 0; i < rec[count_at]; i++) {
        u32 o = *(u32 *)(rec + list + i * 4);

        if (o == 0)
            break;
        func_002C80A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, layer);
        func_00296930(PS2_ADDR(text), (u8 *)PS2_PTR(o), &colour);
        text_colour(colour);
        text_size(16.0f);
        func_00146B40((const u8 *)text, x + 0x10, y + 3 + i * 0x18, 0x80, 0x10, layer, 0);
        text_size(16.0f);
        text_colour(5);
    }
}

/* 0x002969B0, 0x564 bytes. Draws the first officer list of record `rec` (count +0x1B8, officers
 * +0x180) and, unless `hide` or the current side's flag bit 2 (+0x283), a map marker arrow from
 * each marked officer's line to his place on the map. */
void func_002969B0(int x, int y, int z, int unused3, int unused4, int layer, u8 *rec, int unused7,
                   int hide)
{
    float mark[4];
    int i;

    if (rec[0x1B8] == 0)
        return;
    officer_lines(x, y, z, layer, rec, 0x180, 0x1B8);
    if (hide != 0)
        return;
    if (*(u8 *)PS2_PTR(0x0073DA20 + CUR_SIDE * 0x290 + 0x283) & 4)
        return;
    for (i = 0; i < rec[0x1B8]; i++) {
        u8 *o = (u8 *)PS2_PTR(*(u32 *)(rec + 0x180 + i * 4));

        officer_mark(o, mark);
        o = (u8 *)PS2_PTR(*(u32 *)(rec + 0x180 + i * 4));
        if (officer_marked(o))
            func_00295070(x + 8, y + 0x13 + i * 0x18, 0xA8, mark, layer, o[0x79], 1, 1);
    }
}

/* 0x00296F20, 0x57C bytes. As func_002969B0 for the second officer list of `rec` (count +0x1B9,
 * officers +0x198), with markers in kind 1 pointing from the line's left end, and none for
 * officers with flag 0x8000 at +0x84. */
void func_00296F20(int x, int y, int z, int unused3, int unused4, int layer, u8 *rec, int unused7,
                   int hide)
{
    float mark[4];
    int i;

    if (rec[0x1B9] == 0)
        return;
    officer_lines(x, y, z, layer, rec, 0x198, 0x1B9);
    if (hide != 0)
        return;
    if (*(u8 *)PS2_PTR(0x0073DA20 + CUR_SIDE * 0x290 + 0x283) & 4)
        return;
    for (i = 0; i < rec[0x1B9]; i++) {
        u8 *o = (u8 *)PS2_PTR(*(u32 *)(rec + 0x198 + i * 4));

        officer_mark(o, mark);
        o = (u8 *)PS2_PTR(*(u32 *)(rec + 0x198 + i * 4));
        if (officer_marked(o) && !(*(u32 *)(o + 0x84) & 0x8000))
            func_00295070(x - 0x10, y + 0x13 + i * 0x18, 0xA8, mark, layer, 1, 0, 1);
    }
}

extern int g_0056CCA4_t[];
extern int g_0056CCA8_t[];
extern int g_0056CCAC_t[];
extern int g_0056CCB0_t[];
extern float g_0056CCC0_t[];
extern float g_0056CCC4_t[];
extern u8 g_00426620_t[];
extern u8 g_00669D60_t[];
extern u8 g_006A1D58_t[];
#define TEXT_COLOUR_T(c) (g_0056CCA4_t[0] = (c), g_0056CCA8_t[0] = (c), g_0056CCAC_t[0] = (c), g_0056CCB0_t[0] = (c))
#define TEXT_SIZE_T(s) (g_0056CCC0_t[0] = (s), g_0056CCC4_t[0] = (s))

/* 0x00298670, 0x2D8 bytes, matching. Draws officer `officer`'s panel for player `player`: frame, portrait,
 * name, then up to three skills (ids at +0x22, levels at +0x25 of his name record) with a check
 * mark when the player's level of that skill reaches it. Kind-3 skills of level 3+ are hidden
 * for officers with +0x79 set while the byte at 0x00669D81 is 3 or more. */
void func_00298670(int player, u8 *officer, int x, int y, int layer)
{
    char text[128];
    u8 *names;
    int i;
    int kind;
    int row_y;
    int face;
    u8 *box;
    int mark_y;
    int level;
    int side;

    side = officer[0x79];
    func_00338410((func_0034A740(officer) - g_006A1D58_t) / 0x68);
    names = PS2_LOADP(u8 *, officer + 8);
    func_002C7310(x, y, 0, 0xD8, 0x70, 0x80, layer);
    face = names[6];
    box = func_001A93A0(x - 0x10, y - 0x1E, 0, 0x40, 0x48, 0x80, 0, 1);
    func_001A9B30(box, face, 1);
    func_001AA2C0(box, 0);

    TEXT_COLOUR_T(6);
    TEXT_SIZE_T(20.0f);
    func_00146B40((const u8 *)func_0019B170(text, ((u16 *)names)[0], ((u16 *)names)[1]), x + 0x34, y + 0x16, 0x7A,
                  0x14, layer, 0);
    TEXT_SIZE_T(16.0f);
    TEXT_COLOUR_T(5);
    func_002D67E0(0x10, x + 0xE, y + 0x2E, 0, layer, 0x80);

    for (i = 0, row_y = y + 0x2E, mark_y = y + 0x2F; i < 3; i++) {
        kind = PS2_LOADP(u8 *, officer + 8)[i + 0x22];
        level = PS2_LOADP(u8 *, officer + 8)[i + 0x25];

        if (kind >= 0x28)
            continue;
        if (g_00426620_t[kind * 8 + 0x1B9D] == 3 && level >= 3 && side != 0 && g_00669D60_t[0x21] <= 2)
            continue;
        func_002D37C0(x + 0x44, row_y, 0, 0x70, 0x12, 0x80, 0x80, layer, kind, (u8)level);
        if (func_002F47A0(*(u32 *)(g_00669D60_t + 0x88 + player * 0x48), kind) >= level)
            func_00298470(x + 0xB6, mark_y, 0, layer);
        row_y += 0x14;
        mark_y += 0x14;
    }
}

/* The font's colours and glyph size, by address. */
extern int g_0056CCA4[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[];
extern float g_0056CCC0[], g_0056CCC4[];
#define FONT_COLOUR(c)                                                          \
    do {                                                                        \
        g_0056CCA4[0] = (c);                                                    \
        g_0056CCA8[0] = (c);                                                    \
        g_0056CCAC[0] = (c);                                                    \
        g_0056CCB0[0] = (c);                                                    \
    } while (0)
#define FONT_SIZE(s) (g_0056CCC0[0] = (s), g_0056CCC4[0] = (s))
/* A point on the map, and the middle of a base's cell (cells of 5,000 units). */
typedef struct { float x, z; } MapPoint;
static inline void cell_middle(MapPoint *p, const u8 *cell)
{
    float x = (float)(int)cell[0] * 5000.0f + 2500.0f + 0.0f;
    float z = (float)(int)cell[1] * 5000.0f + 2500.0f + 0.0f;

    p->x = x;
    p->z = z;
}

/* 0x00299B90, 0x3CC bytes, matching. Draws a list window of bases: a scroll bar when `total` > `shown`,
 * the title of list kind `kind`, `shown` lines from entry `sel` - `cursor` of the index list
 * `list` (the cursor line highlighted), then a map marker arrow from the cursor line to the
 * chosen base's place on the map. */
void func_00299B90(int x, int y, int z, int unused3, int layer, int kind, u8 *list, int total,
                   int shown, u8 cursor, u8 sel, int unused11, u8 alpha)
{
    int w, h;
    u8 cell[2];
    MapPoint pos;
    float mark[4];
    char text[128];
    int first, scroll, i;
#ifdef SW2E_PC
    int style = 0;    /* (for other kinds the original passes a stale register) */
#else
    int style;
#endif

    first = sel - cursor;
    scroll = total > shown;
    if (scroll)
        func_001A3460(x + 0xB8, y + 0x1B, z, 0x10, 0x100, alpha, total, shown, first, layer);
    if (scroll)
        func_002C80A0(x, y, z, 0xD0, 0x18, 0x80, layer);
    else
        func_002C80A0(x, y, z, 0xC0, 0x18, 0x80, layer);
    switch (kind) {
    case 0:
        style = 3;
        break;
    case 1:
        style = 1;
        break;
    case 2:
        style = 4;
        break;
    }
    func_00120928(text, func_00362A20(kind));
    TITLE_TEXT(16.0f, text, x + 0x18, y + 4, scroll ? 0xA0 : 0x90, layer, 0, style);
    for (i = 0; i < shown; i++) {
        int base = func_0034EC80(list[first + i]);
        u32 ly = y + (u32)(i * 0x18 + 0x18);

        func_002C80A0(x + 8, ly, z, 0xB0, 0x18, 0x80, layer);
        if (i == cursor)
            func_002C8500(x + 8, ly, z, 0xB0, 0x18, 0x80, layer);
        FONT_COLOUR(6);
        FONT_SIZE(16.0f);
        func_00146B40((const u8 *)PS2_PTR(func_003DD750(base)), x + 0x2E, ly + 3, 0x7A, 0x10, layer, 0);
        FONT_SIZE(16.0f);
        FONT_COLOUR(5);
    }
    if (total > 0) {
        func_0034ED90((u8 *)PS2_PTR(func_0034EC80(list[sel])), cell);
        cell_middle(&pos, cell);
        func_0028EED0(mark, (float *)&pos);
        FONT_SIZE(16.0f);
        func_00146D80((const u8 *)text, &w, &h);
        FONT_SIZE(16.0f);
        func_00295070(x + 0xE, y + 0x13 + (cursor + 1) * 0x18, 0xB0, mark, layer, kind, 1, 1);
    }
}

/* 0x0029A540, 0x80 bytes. Draws the pick panel of state `st`: the two picks (+4, +5) as entries
 * of the table at +6 (0x1F for none), through func_0029A1C0 with +1 and +0. */
void func_0029A540(int x, int y, int z, int w, u8 *st)
{
    u8 picks[2];
    u8 *out = picks;
    u32 i;

    for (i = 0; i < 2; i++) {
        u32 k = st[4 + i];
        int v = 0x1F;

        if (k < 0x1F)
            v = st[6 + k];
        *out++ = v;
    }
    func_0029A1C0(x, y, z, w, picks, 2, st[1], 0, st[0], 1, 1);
}

extern u8 g_004118D0[0x7C];

typedef struct {
    int v[0x1F];
} CardColours;

/* 0x0029A890, 0x58 bytes, matching. The colour of card `k` (0 when not one of the 31). */
static int func_0029A890(int k)
{
    CardColours t = *(CardColours *)g_004118D0;

    if ((u32)k < 0x1F)
        return t.v[k];
    return 0;
}

/* 0x0029A8F0, 0x214 bytes, matching. Draws card `value` (one of 31; colour from the table read by
 * func_0029A890): its frame, a box, its picture, its name, and with `refused` a refusal mark. */
extern u8 g_0056CCCC_t[];

typedef struct {
    int x, y, w, h;
    int kind;
    u8 r, g, b, a;
    u8 flag;
} FrameBox;

void func_0029A8F0(int x, int y, int z, int layer, u32 value, int refused)
{
    FrameBox box;
    u8 out[128];
    u8 *pk;

    func_003E3770(x, y, z, 0x98, 0x94, layer, func_0029A890(value), 0x80);
    pk = func_001050F0();
    *(u64 *)(pk + 0x10) = 0x48;
    *(u64 *)(pk + 0x18) = 0x43;
    func_00105230(pk, layer);

    box.x = x + 0x10;
    box.y = y + 0x10;
    box.w = 0x78;
    box.h = 0x10;
    box.kind = 3;
    box.r = 0x80;
    box.g = 0x80;
    box.b = 0x80;
    box.a = 0x80;
    box.flag = 0;
    func_002CB4B0(PS2_ADDR(&box));

    pk = func_001050F0();
    *(u64 *)(pk + 0x10) = ((u64)0x80 << 32) | 0x44;
    *(u64 *)(pk + 0x18) = 0x43;
    func_00105230(pk, layer);

    func_003E3990((u8 *)PS2_PTR(value + 0x3B), x + 0x1C, y + 0xA, layer, 0x80);
    func_00147520(15.0f, (const u8 *)func_003DD7F0((u8 *)PS2_PTR(value)), out, 0x80, 0, 0);
    g_0056CCCC_t[0] = 0x10;
    TEXT_COLOUR_T(6);
    TEXT_SIZE_T(15.0f);
    func_00146270(out, x + 0xC, y + 0x24, layer, 0);
    TEXT_SIZE_T(16.0f);
    TEXT_COLOUR_T(5);
    g_0056CCCC_t[0] = 0x14;
    if (refused != 0)
        func_003E3DB0(x + 0x60, y - 0x14, 0, layer);
}

/* 0x0029B100, 0xB8 bytes, matching. The name text of entry `k` (0-9) of the text id table at 0x00411980,
 * or the empty text at 0x00440950. */
typedef struct { int v[10]; } Ids10;
#ifndef SW2E_PC
extern Ids10 g_00411980[];
extern u8 g_00440950[];
#define EMPTY_TEXT g_00440950
#define NAME_IDS (*g_00411980)
#else
#define EMPTY_TEXT ((u8 *)PS2_PTR(0x00440950))
#define NAME_IDS (*(Ids10 *)PS2_PTR(0x00411980))
#endif
u8 *func_0029B100(int k)
{
    Ids10 ids;

    ids = NAME_IDS;
    if (k < 0 || k >= 10)
        return EMPTY_TEXT;
    return (u8 *)func_00372580(ids.v[k]);
}

/* 0x0029BBC0, 0x1F8 bytes, matching. Draws the pre-battle panel of kind `d`: a title band that grows over
 * the first frames (counter 0x00772D48, busy flag 0x00772D54), then two sliding parts (slides
 * 0x00772AEC and 0x00772B00) for entry `e` (`b` + e*16, value `f`[e + 5]). */
extern u32 g_00772D48_t[];
extern u32 g_00772D54_t[];
extern u8 g_00772D30_t[];
extern u8 g_00772AEC_t[];
extern u8 g_00772B00_t[];
extern int g_00411440_t[][3];

void func_0029BBC0(void *a, u8 *b, void *c, u8 d, int e, u8 *f)
{
    short pos[4];                       /* (func_001AE550 writes a whole rectangle) */
    u8 alpha;
    u8 steps;
    int moving;
    u32 n;

    n = (g_00772D48_t[0] >> 1) + 1;
    steps = n < 4 ? n : 4;
    if (g_00772D48_t[0] < 0x12) {
        g_00772D48_t[0]++;
        g_00772D54_t[0] = 1;
    } else {
        g_00772D54_t[0] = 0;
    }
    alpha = func_002C5AE0(g_00772D30_t);
    func_002C65C0(-0x3C, g_00411440_t[(u8)d][1] - 2, 0x100, 0x1C, 0, alpha);
    func_00294C30((u8 *)a, g_00411440_t[0], steps, d, 0);
    moving = !func_001AE550(1.0f, g_00772AEC_t, pos, &alpha, 0);
    g_00772D54_t[0] = moving || g_00772D54_t[0];
    func_00295C70(e, pos[0], pos[1], 0);
    moving = !func_001AE550(1.0f, g_00772B00_t, pos, &alpha, 0);
    g_00772D54_t[0] = moving || g_00772D54_t[0];
    func_00296340(PS2_ADDR(b + e * 16), PS2_ADDR(c), pos[0], pos[1], 0, e, f[e + 5] + 0x10);
}
