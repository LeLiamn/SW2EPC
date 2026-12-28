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
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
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

#define MARK_STEP_X 2.1428573f   /* 0x40092493: 15/7, half the arrow's width? */
/* ---- the map marker (0x00295070) ---- */

typedef struct { float x, y, z, w; } MarkPoint;
/* The marker cells: first texel column and row, texture. */
typedef struct { int u, v, tex; } MarkCell;
extern const MarkCell g_00440BA0_c[];
extern u64 g_0068F0F8_q[4];

/* The GS XYZ2 value of a screen point (12.4 fixed point). */
static inline u64 mark_gs(const MarkPoint *p)
{
    int i[4];

    v4_ftoi4(i, p);
    i[2] >>= 4;
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

/* The GS UV value of texel (u, v). */
#define MARK_UV(u, v) ((u64)(long long)((u) << 4 | 8) | (u64)(long long)((v) << 4 | 8) << 16)
#define MARK_RGBA ((u64)0x80808080 | (u64)0x3F800000 << 32)
#define MARK_X(x) (1792.0f + (float)(x))
#define MARK_Y(y) (0.0f + 1920.0f + 1.1666666f * (0.5f * (float)(y)))

static inline void mark_at(MarkPoint *p, float x, float y)
{
    p->x = x;
    p->y = y;
    p->z = 0.0f;
    p->w = 1.0f;
}

/* The texture corners and the colours of the 4-vertex sprite packet `spr` (vertices at
 * +0x20 + i * 0x18: RGBAQ, UV, XYZ2). */
#define MARK_UVS(spr) do { \
    *(u64 *)((spr) + 0x28) = MARK_UV(g_00440BA0_c[kind].u + 1, g_00440BA0_c[kind].v + 1); \
    *(u64 *)((spr) + 0x40) = MARK_UV(g_00440BA0_c[kind].u + 3, g_00440BA0_c[kind].v + 1); \
    *(u64 *)((spr) + 0x58) = MARK_UV(g_00440BA0_c[kind].u + 1, g_00440BA0_c[kind].v + 3); \
    *(u64 *)((spr) + 0x70) = MARK_UV(g_00440BA0_c[kind].u + 3, g_00440BA0_c[kind].v + 3); } while (0)
#define MARK_COLOURS(spr) do { \
    *(u64 *)((spr) + 0x20) = MARK_RGBA; \
    *(u64 *)((spr) + 0x38) = MARK_RGBA; \
    *(u64 *)((spr) + 0x50) = MARK_RGBA; \
    *(u64 *)((spr) + 0x68) = MARK_RGBA; } while (0)
#define SPRITE_XYZ(spr, k) (*(u64 *)((spr) + 0x30 + (k) * 0x18))

#define MARK ((MarkPoint *)mark)
/* 0x00295070, 0xBF8 bytes, matching. Draws a map marker bar of width `w` at (x, y) with the cell of kind
 * `kind`, and with `marked` an arrow from the bar's left (mode 0) or right (mode 1) end to the
 * screen point `mark` (which is moved by the arrow's width as the original does). */
void func_00295070(int x, int y, int w, float *mark, int layer, int kind, int mode, int marked)
{
    u8 *spr[2];
    float n[4];
    float d[4];
    MarkPoint at __attribute__((aligned(16)));
    int i;
    u8 *p;

    y += 0x1C;
    p = func_001050F0();
    *(u64 *)(p + 0x10) = 0x3000D;
    *(u64 *)(p + 0x18) = 0x48;
    func_00105230(p, layer);
    for (i = 0; i < 2; i++) {
        spr[i] = func_00105B40(func_00106C90(g_0068F0F8_q[0], g_00440BA0_c[kind].tex + 0x3F53), 0);
        *(u64 *)(spr[i] + 0x18) = func_00106C90(g_0068F0F8_q[0], g_00440BA0_c[kind].tex + 0x3F53);
    }

    /* the bar */
    mark_at(&at, MARK_X(x), 1.0f + MARK_Y(y));
    SPRITE_XYZ(spr[0], 0) = mark_gs(&at);
    mark_at(&at, MARK_X(x + w), 1.0f + MARK_Y(y));
    SPRITE_XYZ(spr[0], 1) = mark_gs(&at);
    mark_at(&at, MARK_X(x), MARK_Y(y));
    SPRITE_XYZ(spr[0], 2) = mark_gs(&at);
    mark_at(&at, MARK_X(x + w), MARK_Y(y));
    SPRITE_XYZ(spr[0], 3) = mark_gs(&at);
    MARK_UVS(spr[0]);
    MARK_COLOURS(spr[0]);
    func_00105BE0(spr[0], layer);

    if (marked == 0)
        return;
    if (MARK != 0) {
        MARK->z = 0.0f;
        if (mode == 1) {
            mark_at(&at, MARK_X(x + w), 1.0f + MARK_Y(y));
            d[1] = n[1] = MARK->x - at.x;
            d[0] = n[0] = MARK->y - at.y;
        } else if (mode == 0) {
            mark_at(&at, MARK_X(x), 1.0f + MARK_Y(y));
            d[1] = n[1] = MARK->x - at.x;
            d[0] = n[0] = MARK->y - at.y;
        }
        n[0] = 2.0f * (n[0] / SW2E_NZ(v_sqrt(d[0] * d[0] + d[1] * d[1])));
        n[1] = 2.0f * (n[1] / SW2E_NZ(v_sqrt(d[0] * d[0] + d[1] * d[1])));
        if (mode == 1) {
            if (n[0] * n[1] < 0.0f) {
                SPRITE_XYZ(spr[1], 0) = mark_gs(&at);
                SPRITE_XYZ(spr[1], 1) = mark_gs(MARK);
                at.x -= MARK_STEP_X;
                at.y -= 1.0f;
                SPRITE_XYZ(spr[1], 2) = mark_gs(&at);
                MARK->x -= MARK_STEP_X;
                MARK->y -= 1.0f;
                SPRITE_XYZ(spr[1], 3) = mark_gs(MARK);
            } else {
                at.x -= MARK_STEP_X;
                SPRITE_XYZ(spr[1], 0) = mark_gs(&at);
                MARK->x -= MARK_STEP_X;
                SPRITE_XYZ(spr[1], 1) = mark_gs(MARK);
                at.x += MARK_STEP_X;
                at.y -= 1.0f;
                SPRITE_XYZ(spr[1], 2) = mark_gs(&at);
                MARK->x += MARK_STEP_X;
                MARK->y -= 1.0f;
                SPRITE_XYZ(spr[1], 3) = mark_gs(MARK);
            }
        } else if (mode == 0) {
            if (n[0] * n[1] > 0.0f) {
                SPRITE_XYZ(spr[1], 0) = mark_gs(&at);
                SPRITE_XYZ(spr[1], 1) = mark_gs(MARK);
                at.x += MARK_STEP_X;
                at.y -= 1.0f;
                SPRITE_XYZ(spr[1], 2) = mark_gs(&at);
                MARK->x += MARK_STEP_X;
                MARK->y -= 1.0f;
                SPRITE_XYZ(spr[1], 3) = mark_gs(MARK);
            } else {
                at.x += MARK_STEP_X;
                SPRITE_XYZ(spr[1], 0) = mark_gs(&at);
                MARK->x += MARK_STEP_X;
                SPRITE_XYZ(spr[1], 1) = mark_gs(MARK);
                at.x -= MARK_STEP_X;
                at.y -= 1.0f;
                SPRITE_XYZ(spr[1], 2) = mark_gs(&at);
                MARK->x -= MARK_STEP_X;
                MARK->y -= 1.0f;
                SPRITE_XYZ(spr[1], 3) = mark_gs(MARK);
            }
        }
        MARK_COLOURS(spr[1]);
        MARK_UVS(spr[1]);
        func_00105BE0(spr[1], layer);
    }
    p = func_001050F0();
    *(u64 *)(p + 0x10) = 0x8000000044ULL;
    *(u64 *)(p + 0x18) = 0x43;
    func_00105230(p, layer);
}

/* ---- officer lines with map markers (0x002969B0, 0x00296F20) ---- */
#pragma push
#pragma inline_depth(8)

typedef struct { int x0, y0, x1, y1; } MapRect;
typedef struct { u8 u0[0x283]; u8 b0 : 1, b1 : 1, b2 : 1, b3 : 5; u8 u284[0xC]; } MapSide;
typedef struct { u8 b[0x2C]; } OfficerRec;
/* An officer record (0xC0 bytes), the fields used here. */
typedef struct {
    u8 u0[8];
    ps2ptr rec;                              /* +8 */
    u8 uC[0x3A];
    u8 cell_x, cell_y;                       /* +0x46 */
    u8 u48[0x31];
    u8 side;                                 /* +0x79 */
    u8 u7A[6];
    u32 flags, flags2;                       /* +0x80 */
} MarkOfficer;
/* A base record: its two officer lists. */
typedef struct {
    u8 u0[0x180];
    ps2ptr first[6], second[8];              /* +0x180, +0x198 */
    u8 first_n, second_n;                    /* +0x1B8 */
} ListRec;
extern MapSide g_0073DA20_s[];
extern int g_00772D4C_b[4];
extern int g_00669DB8_b[4];
extern int g_00669DC0_b[8];
extern int g_00669F98_b[4];
extern u8 g_00669FB3_b[16];
extern const MapRect g_00440B70_r[2];
extern const float g_00440B90_f[4], g_00440B94_f[4];
typedef struct { u8 u0[0x60]; int maps[5]; } MapSettings;
extern MapSettings g_00669D60_o[];
extern int g_0056CCA4_c[4], g_0056CCA8_c[4], g_0056CCAC_c[4], g_0056CCB0_c[4];
extern float g_0056CCC0_f[4], g_0056CCC4_f[4];
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
extern ps2ptr g_0045D2C0_a;              /* the current camera */
#define OFFICER_RECS ((OfficerRec *)PS2_PTR(g_005BA6A0_a))
#define MARK_CAMERA ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern OfficerRec *g_005BA6A0_r[];
#define OFFICER_RECS g_005BA6A0_r[0]
extern u8 *g_0045D2C0;
#define MARK_CAMERA g_0045D2C0
#endif
#define LIST_COLOUR(c) do { g_0056CCA4_c[0] = (c); g_0056CCA8_c[0] = (c); g_0056CCAC_c[0] = (c); g_0056CCB0_c[0] = (c); } while (0)
#define LIST_SIZE(s) do { g_0056CCC0_f[0] = (s); g_0056CCC4_f[0] = (s); } while (0)
#define LIST_MAP (g_00669DB8_b[0] == 2 ? g_00669D60_o[0].maps[g_00669F98_b[0] % 5] : g_00669DC0_b[0])

/* Whether (fx, fy) lies in one of the two special areas of maps 3 and 4. */
static inline int in_side_map(const float *at)
{
    int i;

    if (LIST_MAP == 3 || LIST_MAP == 4) {
        for (i = 0; i < 2; i++) {
            if (at[0] > g_00440B70_r[i].x0 && at[0] < g_00440B70_r[i].x1 && at[1] > g_00440B70_r[i].y0 && at[1] < g_00440B70_r[i].y1)
                return 1;
        }
    }
    return 0;
}

/* Officer `o`'s place on the map: a fixed point in the two special areas (when the byte at
 * 0x00669FB3 is set), else his position. */
static inline float *mark_place(MarkOfficer *o, float *pos)
{
    float at[2];

    at[0] = 0.0f + 500.0f + 1000.0f * (float)(int)o->cell_x;
    at[1] = 0.0f + 500.0f + 1000.0f * (float)(int)o->cell_y;
    if (in_side_map(at) && g_00669FB3_b[0]) {
        pos[0] = g_00440B90_f[0];
        pos[1] = g_00440B94_f[0];
        return pos;
    }
    func_00291F10((u8 *)o, pos);
    return pos;
}

#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm {
        .set noreorder
        abs.s r, a
        .set reorder
    }
    return r;
}
#else
float fabsf(float x);
#define f_abs(a) fabsf(a)
#endif

/* As func_0028EED0: the screen point of the map point `pos`; 1 near the screen centre. */
static inline int mark_screen(float *out, float *pos, float *v)
{
    float w;

    func_001911A0(v, pos);
    v4_copy(out, v);
    m4_apply(out, MARK_CAMERA + 0x100, out);
    w = 1.0f / out[3];
    v4_scale(out, out, w);
    if (256.0f < f_abs(out[0] - 2048.0f))
        return 0;
    return !(112.0f < f_abs(out[1] - 2048.0f));
}

static inline int mark_active(u32 f)
{
    return (f & 1) != 0 && !((f & 0x8C40002) != 0);
}

/* Whether an officer (flags `f`) gets a map marker (his record 0x215 is special). */
#define OFFICER_MARKED(o, f) \
    (((f) & 0x400000) || (OfficerRec *)PS2_PTR((o)->rec) - OFFICER_RECS == 0x215 || !((f) & 0x40000)) \
    && (((f) & 0x8000000) || mark_active(f))

/* The officer list drawn by func_002969B0 / func_00296F20: up to `n` lines (stopping at an
 * empty slot) with the officer's name in his side's colour. */
#define OFFICER_LINES(list, n) \
    for (i = 0; i < rec->n; i++) { \
        if (rec->list[i] == 0) \
            break; \
        func_002C80A0(x, y + i * 0x18, z, 0xA0, 0x18, 0x80, layer); \
        func_00296930(PS2_ADDR(text), (u8 *)PS2_PTR(rec->list[i]), &colour); \
        LIST_COLOUR(colour); \
        LIST_SIZE(16.0f); \
        func_00146B40((const u8 *)text, x + 0x10, y + 3 + i * 0x18, 0x80, 0x10, layer, 0); \
        LIST_SIZE(16.0f); \
        LIST_COLOUR(5); \
    }

/* 0x002969B0, 0x564 bytes, matching. Draws the first officer list of base record `rec` and, unless `hide`
 * or the current side's flag bit 2 (+0x283), a map marker arrow from each marked officer's line
 * to his place on the map. */
void func_002969B0(int x, int y, int z, int unused3, int unused4, int layer, u8 *base, int unused7,
                   int hide)
{
    ListRec *rec = (ListRec *)base;
    char text[128];
    float v[4];
    float mark[4];
    float pos[2];
    u8 colour;
    int i;
    MarkOfficer *o;
    u32 f;

    if (rec->first_n > 0) {
        OFFICER_LINES(first, first_n)
        if (hide != 0 || g_0073DA20_s[g_00772D4C_b[0]].b2)
            return;
        for (i = 0; i < rec->first_n; i++) {
            mark_screen(mark, mark_place((MarkOfficer *)PS2_PTR(rec->first[i]), pos), v);
            o = (MarkOfficer *)PS2_PTR(rec->first[i]);
            f = o->flags;
            if (OFFICER_MARKED(o, f))
                func_00295070(x + 8, y + 0x13 + i * 0x18, 0xA8, mark, layer, o->side, 1, 1);
        }
    }
}

/* 0x00296F20, 0x57C bytes, matching. As func_002969B0 for the second officer list of `base`, with markers
 * in kind 1 pointing from the line's left end, and none for officers with flag 0x8000 at +0x84. */
void func_00296F20(int x, int y, int z, int unused3, int unused4, int layer, u8 *base, int unused7,
                   int hide)
{
    ListRec *rec = (ListRec *)base;
    char text[128];
    float v[4];
    float mark[4];
    float pos[2];
    u8 colour;
    int i;
    MarkOfficer *o;
    u32 f;

    if (rec->second_n > 0) {
        OFFICER_LINES(second, second_n)
        if (hide != 0 || g_0073DA20_s[g_00772D4C_b[0]].b2)
            return;
        for (i = 0; i < rec->second_n; i++) {
            mark_screen(mark, mark_place((MarkOfficer *)PS2_PTR(rec->second[i]), pos), v);
            o = (MarkOfficer *)PS2_PTR(rec->second[i]);
            f = o->flags;
            if (OFFICER_MARKED(o, f) && !(o->flags2 & 0x8000))
                func_00295070(x - 0x10, y + 0x13 + i * 0x18, 0xA8, mark, layer, 1, 0, 1);
        }
    }
}

#pragma pop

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
    float v[4];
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
