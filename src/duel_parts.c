/*
 * duel_parts.c - the flashing player markers (0x0025B880) and an officer list window of the
 * Empire screens (0x00298A00).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_DUEL_PARTS_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002C4C50
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
char *func_00120928(char *to, const char *from);  /* strcpy */
float vu0_sin(float a);                       /* VU0 micro subroutine 0x00 */

/* Scratchpad words. */
#define SPAD32(a) (*(int *)PS2_PTR(a))

/* ---- flashing markers (0x0025B880) ---- */

extern u8 g_00732220[];
extern u8 g_0076F360[];
extern u8 g_0076F380[];
extern u8 g_0068F0F0[];

/* A textured sprite's packet (0x50 bytes). */
typedef struct {
    u8 pad_00[0x18];
    u64 tex0;                /* +0x18 */
    u64 colour;              /* +0x20 */
    u64 uv0, xyz0;           /* +0x28, +0x30 */
    u64 uv1, xyz1;           /* +0x38, +0x40 */
    u8 pad_48[8];
} MarkSprite;

/* A set of four markers (0x1C bytes; at 0x00732220 + 0x350). */
typedef struct {
    int f00;
    int time[4];             /* +0x04 */
    u8 state[4];             /* +0x14: 1 slow, 2 fast */
    int f18;
} MarkSet;
typedef struct {
    u8 pad_000[0x350];
    MarkSet sets[2];
} MarkState;
#define MARK_SET(k) (&((MarkState *)(g_00732220))->sets[k])

typedef struct { short x, y; } MarkPlace;
typedef struct { u16 u, v, tex; } MarkIcon;
extern MarkPlace g_0043F540[4];
extern MarkIcon g_0043F550[4];
#define MARK_X ((int (*)[4])g_0076F380)
#define MARK_Y ((int (*)[4])g_0076F360)

/* GS vertex fields: a texel centre, a position (x in pixels, y in lines of the 448-line screen). */
#define MARK_UV(u, v) ((u64)(int)((u) << 4 | 8) | (u64)(int)((v) << 4 | 8) << 16)
#define MARK_XYZ(x, y) ((u64)(int)((x) * 16 + 0x7000) | (u64)(int)((y) * 8 + 0x7900) << 16 | (u64)0xFFFD << 32)
#define MARK_LINE(y) ((y) * 640 / 480 * 448 / 512)

/* The grey of a flashing marker: a sine over `period` frames; steps its time on. */
#define MARK_FLASH(s, set, i, period)                                                     \
    {                                                                                     \
        int g;                                                                            \
                                                                                          \
        (set)->time[i] %= period;                                                         \
        g = (int)(95.0f * f_sin(3.1415927f * (float)(set)->time[i] / (float)period)) + 0x20; \
        (s)->colour = (u64)g << 24 | ((u64)g << 16 | ((u64)g | (u64)g << 8)) | 0x3F80000000000000ULL; \
        (set)->time[i] = ((set)->time[i] + 1) % period;                                   \
    }

/* 0x0025B880, 0x5FC bytes, matching. Places the four markers of set `slot` around (x, y) in the sprite
 * packet `pkt` (0xA0 bytes per marker): each marker's frame corners (+0x80 / +0x90), its centre
 * kept at 0x0076F380 / 0x0076F360; a marker turned on this frame (state byte +0x14 of the set at
 * 0x00732570, 1 slow or 2 fast) gets its icon (texture 0x3EE3+) and a grey level that pulses with
 * a sine; then every state byte is cleared. */
void func_0025B880(int slot, u8 *pkt, int x, int y)
{
    MarkSet *set = MARK_SET(slot);
    int i;

    for (i = 0; i < 4; i++) {
        int px = x + g_0043F540[i].x;
        int py = y + g_0043F540[i].y;
        MarkSprite *s = (MarkSprite *)(pkt + i * 0xA0 + 0x50);

        s->xyz0 = MARK_XYZ(px, MARK_LINE(py));
        s->xyz1 = MARK_XYZ(px + 16, MARK_LINE(py) + 0x12);
        s = (MarkSprite *)(pkt + i * 0xA0 + 0xA0);
        MARK_X[slot][i] = px + 8;
        MARK_Y[slot][i] = MARK_LINE(py + 8);
        if (set->state[i] != 0) {
            u16 u, v;

            s->tex0 = func_00106C90(*(u64 *)g_0068F0F0, g_0043F550[i].tex + 0x3EE3);
            u = g_0043F550[i].u;
            v = g_0043F550[i].v;
            s->uv0 = MARK_UV(u, v);
            s->uv1 = MARK_UV(u + 16, v + 16);
            s->xyz0 = MARK_XYZ(px, MARK_LINE(py));
            s->xyz1 = MARK_XYZ(px + 16, MARK_LINE(py) + 0x12);
            if (set->state[i] == 2) {
                MARK_FLASH(s, set, i, 25)
            } else {
                MARK_FLASH(s, set, i, 50)
            }
        } else {
            s->xyz0 = 0;
            s->xyz1 = 0;
            set->time[i] = 0;
        }
        set->state[i] = 0;
    }
}

/* ---- an officer list window (0x00298A00) ---- */

typedef struct { int x0, y0, x1, y1; } MapRect;
typedef struct { u8 b[0x68]; } GroupRec;
typedef struct { u8 u0[0x283]; u8 b0 : 1, b1 : 1, b2 : 1, b3 : 5; u8 u284[0xC]; } MapSide;
extern MapSide g_0073DA20_s[];
extern u8 g_00772D30_b[];
extern int g_00772D4C_b[4];
extern int g_00669DB8_b[4];
extern int g_00669DC0_b[8];
extern int g_00669F98_b[4];
extern u8 g_00669FB3_b[16];
extern const MapRect g_00440B70_r[2];
extern const float g_00440B90_f[4], g_00440B94_f[4];
extern GroupRec g_006A1D58_g[];
extern int g_0056CCA4_c[4], g_0056CCA8_c[4], g_0056CCAC_c[4], g_0056CCB0_c[4];
extern float g_0056CCC0_f[4], g_0056CCC4_f[4];
extern u64 g_0068F0F8_q[4];
#define LIST_COLOUR(c) do { g_0056CCA4_c[0] = (c); g_0056CCA8_c[0] = (c); g_0056CCAC_c[0] = (c); g_0056CCB0_c[0] = (c); } while (0)
#define LIST_SIZE(s) do { g_0056CCC0_f[0] = (s); g_0056CCC4_f[0] = (s); } while (0)
#define LIST_MAP (g_00669DB8_b[0] == 2 ? g_00669DC0_b[g_00669F98_b[0] % 5] : g_00669DC0_b[0])
#define LIST_XYZ(x, y) ((u64)(long long)((x) * 16 + 0x7000) | (u64)(long long)((y) / SPAD32(0x70000154) + 0x8000) << 16 | (u64)0xFFFE << 32)
#define LIST_Y(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define LIST_UV(u, v) ((u64)(long long)((u) << 4 | 8) | (u64)(long long)((v) << 4 | 8) << 16)
#define LIST_BLEND(v) do { u64 *b_ = (u64 *)func_001050F0(); b_[2] = (v); b_[3] = 0x43; func_00105230((u8 *)b_, layer); } while (0)
#define LIST_ARROW_TEX(k) do { \
    p = (u64 *)func_00105860(func_00106C90(g_0068F0F8_q[0], sprites[k][2] + 0x3F53), 0); \
    p[3] = func_00106C90(g_0068F0F8_q[0], sprites[k][2] + 0x3F53); } while (0)
#define LIST_ARROW(k, a, x0, x1) do { \
    v = sprites[k][1]; u = sprites[k][0]; \
    p[4] = (long long)(int)((a) & 0xFF) << 24 | 0x3F80000000808080ULL; \
    p[5] = LIST_UV(u, v); \
    p[7] = LIST_UV(u + 0xF, v + 0xF); \
    p[6] = LIST_XYZ(x0, LIST_Y(y + 3) * 16 - 0xE00); \
    p[8] = LIST_XYZ(x1, LIST_Y(y + 0x13) * 16 - 0xE00); } while (0)
static inline int in_side_map(float fx, float fy)
{
    int i;

    if (LIST_MAP == 3 || LIST_MAP == 4) {
        for (i = 0; i < 2; i++) {
            if (fx > g_00440B70_r[i].x0 && fx < g_00440B70_r[i].x1 && fy > g_00440B70_r[i].y0 && fy < g_00440B70_r[i].y1)
                return 1;
        }
    }
    return 0;
}

static inline float *mark_place(u8 *officer, float *pos, int inside, int fixed)
{
    if (inside != 0 && fixed != 0) {
        pos[0] = g_00440B90_f[0];
        pos[1] = g_00440B94_f[0];
        return pos;
    }
    func_00291F10(officer, pos);
    return pos;
}

#ifdef SW2E_PC
#define LIST_TITLE func_002C4C50
#else
/* (the callers see the float last) */
void func_002C4C50(char *text, int x, int y, int w, int layer, int a, int kind, float size);
#define LIST_TITLE(size, text, x, y, w, layer, a, kind) func_002C4C50(text, x, y, w, layer, a, kind, size)
#endif

/* 0x00298A00, 0x118C bytes, matching. Draws a list window at (x, y): its frame (with a scroll bar when
 * `count` officers do not fit in the `shown` rows), the title of list kind `kind`, then one row
 * per shown officer of `list` (32-bit officer addresses; the window starts at `top - cursor`,
 * row `cursor` highlighted): row frame, a status icon, the officer's name. With `marker`, the
 * chosen officer's place on the map (or a fixed place) is shown by func_00295070; with `arrows`,
 * four flashing arrow sprites (page arrows `page`: 1 or 2 lit) are drawn. */
void func_00298A00(int x, int y, int z, int w, int layer, int kind, u8 *list, int count,
                   int shown, int cursor, int top, int page, int alpha, int marker, int arrows)
{
    int sprites[4][3] = {{256, 292, 25}, {432, 336, 25}, {256, 324, 25}, {256, 308, 25}};
    u8 left[3][2] = {{0, 2}, {1, 2}, {0, 3}};
    u8 right[3][2] = {{1, 3}, {0, 3}, {1, 2}};
    int i;
    u8 glow;
    int title_kind;                      /* (unset for other kinds, as in the original) */
    u8 a;
    float *at;
    u8 *officer;
    u8 *group;
    int width_or_y;                      /* the title's width, then a row's y */
    u8 *chosen;
    float mark[4];
    int first;
    u64 *p;
    int v;
    char name[128];
    int scroll;
    int size_w;
    int inside;
    float fx;
    int u;
    float pos[2];
    int size_h;
    float fy;

    scroll = count > shown;
    first = (u8)top - (u8)cursor;
    if (scroll)
        func_001A3460(x + 0xB8, y + 0x1B, z, 0x10, 0x100, (u8)alpha, count, shown, first, layer);
    if (scroll)
        func_002C80A0(x, y, z, 0xD0, 0x18, 0x80, layer);
    else
        func_002C80A0(x, y, z, 0xC0, 0x18, 0x80, layer);
    switch (kind) {
    case 0:
        title_kind = 3;
        break;
    case 1:
        title_kind = 1;
        break;
    case 2:
        title_kind = 4;
        break;
    }
    func_00120928(name, func_00362A20(kind));
    switch (scroll) {
    case 0:
        width_or_y = 0x90;
        break;
    default:
        width_or_y = 0xA0;
        break;
    }
    LIST_TITLE(16.0f, name, x + 0x18, y + 4, width_or_y, layer, 0, title_kind);

    for (i = 0; i < shown; i++) {
        officer = (u8 *)PS2_PTR(((ps2ptr *)list)[first + i]);
        group = func_0034A740(officer);
        width_or_y = y;
        width_or_y += i * 0x18 + 0x18;
        func_002C80A0(x + 8, width_or_y, z, 0xB0, 0x18, 0x80, layer);
        if (i == (u8)cursor)
            func_002C8500(x + 8, width_or_y, z, 0xB0, 0x18, 0x80, layer);
        if (func_0033B3B0((u8 **)group) != 0) {
            func_003B39A0(x + 0x18, width_or_y + 1, layer, 0x14, 0x14,
                          func_002F6850(*(u16 *)func_00338410((GroupRec *)group - g_006A1D58_g)));
        } else if (func_0033B440((u8 **)group) != 0) {
            func_003B51E0(x + 0x18, width_or_y + 1, 0, layer);
        } else if (func_0033B4E0((u8 **)group) != 0) {
            func_003B5240(x + 0x18, width_or_y + 1, 0, layer);
        }
        LIST_COLOUR(6);
        LIST_SIZE(16.0f);
        func_00146B40((const u8 *)func_0019B170(name, ((u16 *)PS2_PTR(*(ps2ptr *)(officer + 8)))[0], ((u16 *)PS2_PTR(*(ps2ptr *)(officer + 8)))[1]),
                      x + 0x2E, width_or_y + 3, 0x7A, 0x10, layer, 0);
        LIST_SIZE(16.0f);
        LIST_COLOUR(5);
    }

    if (marker != 0 && count > 0) {
        chosen = (u8 *)PS2_PTR(((ps2ptr *)list)[(u8)top]);
        if ((*(u32 *)(chosen + 0x84) & 0x8000) || g_0073DA20_s[g_00772D4C_b[0]].b2) {
            func_00295070(x + 0xE, y + 0x13 + ((u8)cursor + 1) * 0x18, 0xA0, 0, layer, kind, 1, 0);
        } else {
            fx = 500.0f + 1000.0f * (int)chosen[0x46];
            fy = 500.0f + 1000.0f * (int)chosen[0x47];
            inside = in_side_map(fx, fy);
            at = mark_place(chosen, pos, inside, g_00669FB3_b[0]);
            func_0019B170(name, ((u16 *)PS2_PTR(*(ps2ptr *)(chosen + 8)))[0], ((u16 *)PS2_PTR(*(ps2ptr *)(chosen + 8)))[1]);
            func_0028EED0(mark, at);
            LIST_SIZE(16.0f);
            func_00146D80((const u8 *)name, &size_w, &size_h);
            LIST_SIZE(16.0f);
            func_00295070(x + 0xE, y + 0x13 + ((u8)cursor + 1) * 0x18, 0xB0, mark, layer, kind, 1, 1);
        }
    }

    if (arrows != 0) {
        glow = func_002C5AE0(g_00772D30_b);
        LIST_ARROW_TEX(left[(u8)page][0]);
        LIST_ARROW(left[(u8)page][0], (u8)alpha, x + 6, x + 0x16);
        func_00105900((u8 *)p, layer);
        a = (u8)page == 1 ? 0x80 : glow;
        LIST_BLEND(0x48);
        LIST_ARROW_TEX(right[(u8)page][0]);
        LIST_ARROW(right[(u8)page][0], a, x + 6, x + 0x16);
        func_00105900((u8 *)p, layer);
        LIST_BLEND(0x8000000044ULL);
        LIST_ARROW_TEX(left[(u8)page][1]);
        if (scroll)
            LIST_ARROW(left[(u8)page][1], (u8)alpha, x + 0xBA, x + 0xCA);
        else
            LIST_ARROW(left[(u8)page][1], (u8)alpha, x + 0xAA, x + 0xBA);
        func_00105900((u8 *)p, layer);
        a = (u8)page == 2 ? 0x80 : glow;
        LIST_BLEND(0x48);
        LIST_ARROW_TEX(right[(u8)page][1]);
        if (scroll)
            LIST_ARROW(right[(u8)page][1], a, x + 0xBA, x + 0xCA);
        else
            LIST_ARROW(right[(u8)page][1], a, x + 0xAA, x + 0xBA);
        func_00105900((u8 *)p, layer);
        LIST_BLEND(0x8000000044ULL);
    }
}
