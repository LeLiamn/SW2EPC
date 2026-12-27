/*
 * shop_windows.c - unit voices with stereo placement, trail strip packets, the shop's list
 * windows (goods, mounts, officers for hire, their cards) and a map object effect draw.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Shop window slides: 0x007802A0 + 0x98 + i * 0x14 (list rows), 0x00780338 (first row of an
 * empty list), 0x007803D8 (the card / details box); 0x00780490 = some slide still moving.
 * String table 0x0043C120 (u32 addresses). Font settings 0x0056CCA4..0x0056CCC4.
 */

#define SW2E_FILE_SHOP_WINDOWS_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original callers set the floats up in the callee's real order (same registers). */
#define SW2E_OWN_PROTO_func_001ABCE0
void func_001ABCE0(unsigned char *, int, float *, const unsigned int *, float, float, int, int);
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(p, id, pos, rgba, f1, f2, a, b)
#define SW2E_OWN_PROTO_func_002C5020
void func_002C5020(char *, int, int, int, int, int, float);
#define TEXT_2C5020(size, s, x, y, a, b, c) func_002C5020(s, x, y, a, b, c, size)
#define SW2E_OWN_PROTO_func_002C98E0
void func_002C98E0(int, int, int, int, int, unsigned char *, int, int, int);
#define SW2E_OWN_PROTO_func_002AA7B0
void func_002AA7B0(unsigned char *, int, int, int, int, int, unsigned char *, int, int, int);
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *, int, int, int, int, int, float);
#define TEXT_2C4F40(size, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, size)
#define SW2E_OWN_PROTO_func_002C5160
void func_002C5160(char *, int, int, int, int, int, float);
#define TEXT_2C5160(size, s, x, y, w, a, b, c) func_002C5160(s, x, y, w, a, b, size)
#define SW2E_OWN_PROTO_func_001A85D0
void func_001A85D0(int, int, int, int, int, int, int, float, float, float);
#define GAUGE(v, lo, hi, x, y, z, a, b, c, layer) func_001A85D0(x, y, z, a, b, c, layer, v, lo, hi)
#define SW2E_OWN_PROTO_func_002AA020
void func_002AA020(int, char *, int, int, int, int, int, int);
#define NUMBER_LINE func_002AA020
#define WORD_LINE(f, n, x, y, w, a, b, c)                                                           \
    func_002AA020(f, *(char **)&g_0043C120[n], x, y, w, a, b, c)
#define RGB_ARG(g) (g)
#else
#define TEXT_2C4F40 func_002C4F40
#define TEXT_2C5160 func_002C5160
#define GAUGE func_001A85D0
#define NUMBER_LINE(f, s, x, y, w, a, b, c) func_002AA020(f, PS2_ADDR(s), x, y, w, a, b, c)
#define WORD_LINE(f, n, x, y, w, a, b, c) func_002AA020(f, *(int *)&g_0043C120[n], x, y, w, a, b, c)
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(f1, f2, p, id, pos, rgba, a, b)
#define TEXT_2C5020(size, s, x, y, a, b, c) func_002C5020(size, s, x, y, a, b, c)
#define RGB_ARG(g) ((int)PS2_ADDR(g))
#endif
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"
unsigned int *func_001CAC90(unsigned int *p, unsigned char *o, float f, unsigned int fog);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int func_001204B0(char *buf, const char *fmt, ...);          /* sprintf */
int func_002A6430(void);
void func_002D37C0(int x, int y, int z, int w, int h, int r, int g, int layer, int id, int extra);

void func_002A85F0(int unused, int x, int y, int z, int layer, int alpha);
void func_002AB0E0(u32 faces, u32 f, u32 unused, int x, int y, int w, int h, u8 *rec, int mode,
                   int layer);
void func_002ABB40(int x, int y, int w, int h, int officer, int layer);

/* What a unit is playing (0x70 bytes). */
typedef struct {
    u8 _0[0x50];
    ps2ptr pos;                         /* +0x50: its place (four floats) */
    u8 _54[0x10];
    int voice;                          /* +0x64: its voice, 0xFF: none */
    u8 _68[8];
} UnitSound;
/* A 3D voice slot (0x20 bytes). */
typedef struct {
    u8 _0[0x18];
    int taken;                          /* +0x18 */
    u8 _1C[4];
} VoiceSlot;
extern struct {
    u8 _0[0x140];
    UnitSound unit[0x13C];
    u8 _8B80[0x40];
    VoiceSlot slot[4];                  /* +0x8BC0 */
} g_007732B0;
extern int g_0074B7DC[];                /* the players' voice banks */
extern struct { u8 _0[0x28]; u32 said; } g_0074B7F8;
extern u8 g_005B4BC0[];                 /* the cameras (0x240 bytes each) */
extern u8 g_00693970[];                 /* the game's state */
#define OFFICER_OF(unit) (*(ps2ptr *)(g_00693970 + (unit) * 0xC0 + 0x10000 + 0x128))
#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM() ((SEED = SEED * 0x41C64E6D + 0x3039) >> 16 & 0xFFFF)

/* Packet writing: two words, or a quadword; both return the place after. */
static inline u32 *put2(u32 *p, u32 a, u32 b)
{
    p[0] = a;
    p[1] = b;
    p += 2;
    return p;
}
static inline u32 *put4(u32 *p, const void *q)
{
    u32 *next = p + 4;

    v4_copy(p, q);
    return next;
}

/* A trail: a ring of points (0x110 bytes, 0x30 of them). */
typedef struct {
    u8 _0[8];
    u8 head;                            /* +8: the newest point */
    u8 points;                          /* +9: the ring's size */
    u8 segments;                        /* +0xA */
    u8 _B[5];
    float at[16][4];                    /* +0x10 */
} Trail;
extern Trail g_0077CFA0[0x30];

/* 0x002A81C0, 0x1FC bytes, matching. Adds the strip packets of trail `k` (0x0077CFA0, 0x30 x 0x110: +8
 * head, +9 points in the ring, +0xA segments, points from +0x10) at strength `a`: per segment a
 * GIF tag, (a, step/3, ?, a), the point and a third of the way to the previous point; `a` goes
 * down by a/points each segment. */
u32 *func_002A81C0(float a, u32 *p, u8 *m, u32 k)
{
    Trail *t;
    u32 i;
    int cur, prev;
    float step;
    float q[4] __attribute__((aligned(16))), d[4] __attribute__((aligned(16)));

    if (k < 0x30 && a > 0.01f) {
        t = &g_0077CFA0[k];
        cur = t->head;
        prev = cur - 1;
        step = a / (float)(int)t->points;
        q[0] = q[3] = a;                /* (q[2] is never set) */
        q[1] = step / 3.0f;
#ifdef SW2E_PC
        q[2] = 0.0f;
#endif
        if (prev < 0)
            prev = t->points - 1;
        for (i = 0; i < t->segments; i++) {
            if (cur < 0)
                cur = t->points - 1;
            else if (prev < 0)
                prev = t->points - 1;
            v4_sub(d, t->at[prev], t->at[cur]);
            v4_scale(d, d, (1.0f / 3.0f));
            p = put2(p, 0x10000003, 0);          /* DMA cnt, 3 quadwords */
            p = put2(p, 0x11000000, 0x6C038000);          /* VIF FLUSH, UNPACK V4-32 */
            p = put4(p, q);
            p = put4(p, t->at[cur]);
            p = put4(p, d);
            p = func_001CC9A0(func_001CC970(p, m));
            cur--;
            prev--;
            q[0] -= step;
            q[3] -= step;
        }
    }
    return p;
}

/* 0x002A83C0, 0x1FC bytes, matching. Same as func_002A81C0 with a sixteenth instead of a third, and the
 * other strip packet helpers (func_001CCBB0 / func_001CCBE0). */
u32 *func_002A83C0(float a, u32 *p, u8 *m, u32 k)
{
    Trail *t;
    u32 i;
    int cur, prev;
    float step;
    float q[4] __attribute__((aligned(16))), d[4] __attribute__((aligned(16)));

    if (k < 0x30 && a > 0.01f) {
        t = &g_0077CFA0[k];
        cur = t->head;
        prev = cur - 1;
        step = a / (float)(int)t->points;
        q[0] = q[3] = a;                /* (q[2] is never set) */
        q[1] = step / 16.0f;
#ifdef SW2E_PC
        q[2] = 0.0f;
#endif
        if (prev < 0)
            prev = t->points - 1;
        for (i = 0; i < t->segments; i++) {
            if (cur < 0)
                cur = t->points - 1;
            else if (prev < 0)
                prev = t->points - 1;
            v4_sub(d, t->at[prev], t->at[cur]);
            v4_scale(d, d, 0.0625f);
            p = put2(p, 0x10000003, 0);          /* DMA cnt, 3 quadwords */
            p = put2(p, 0x11000000, 0x6C038000);          /* VIF FLUSH, UNPACK V4-32 */
            p = put4(p, q);
            p = put4(p, t->at[cur]);
            p = put4(p, d);
            p = func_001CCBE0(func_001CCBB0(p, m));
            cur--;
            prev--;
            q[0] -= step;
            q[3] -= step;
        }
    }
    return p;
}

#pragma push
#pragma opt_propagation off
/* 0x002A85F0, 0xA4 bytes, matching. Draws the money mark (image 7 of the common pack, 0x80 x 0x18 from (0, 0xD8),
 * drawn 0x80 x 0x18) at (x, y - 4). The first argument is not used. */
void func_002A85F0(int unused, int x, int y, int z, int layer, int alpha)
{
    int image = 7;

    func_001ABEA0((u8 *)func_0030D7D0(), image, x, y - 4, z, 0x80, 0x18, 0, 0xD8, 0x80, 0x18,
                  alpha & 0xFF, layer, 0);
}
#pragma pop

/* 0x002AA8D0, 0x374 bytes, matching. Draws one goods row of the shop: the row box (`selected` = 1 draws
 * the selected one), a "not enough money" / kind 3 overlay, the item icon, its price with the
 * money mark, the "owned" mark when rec[3] == 1 and its name. `rec`: [0] item, [1] price, +8
 * icon flag, [3] owned. `unused` is not read. */
extern u32 g_0056CCA4_t[];
extern u32 g_0056CCA8_t[];
extern u32 g_0056CCAC_t[];
extern u32 g_0056CCB0_t[];
extern int g_0056CCB4_t[];
extern int g_0056CCB8_t[];
extern float g_0056CCC0_t[];
extern float g_0056CCC4_t[];
extern u8 g_00426620_t[];
extern u8 g_0045CEB0_t[4];
extern u8 g_0045CEB4_t[4];
extern char g_00441230_t[];
extern u32 g_0043C120_t[];
#define FONT_COLOUR_T(c) (g_0056CCA4_t[0] = (c), g_0056CCA8_t[0] = (c), g_0056CCAC_t[0] = (c), g_0056CCB0_t[0] = (c))
#define FONT_SIZE_T(s) (g_0056CCC0_t[0] = (s), g_0056CCC4_t[0] = (s))

typedef struct {
    u8 pad[0x1B9D];
    struct {
        u8 kind, rest[7];
    } goods[0x100];
} GoodsTable;

/* The number of digits of a price (never used by the callers). */
static inline int price_digits(int v)
{
    int n = 1;

    while ((v /= 10) > 0)
        n++;
    return n;
}

static inline int too_dear(int price)
{
    return func_0029FB70() < price;
}

static inline u32 shop_text(int k)
{
    return g_0043C120_t[k];
}

void func_002AA8D0(u8 *f, int unused, int *rec, int x, int y, int w, int h, int selected,
                   int layer)
{
    char text[16];
    int kind;
    int colour;
    int digits;
    int alpha;

    kind = ((GoodsTable *)g_00426620_t)->goods[rec[0]].kind;
    digits = price_digits(rec[1]);
    if (selected == 1) {
        func_002C7A30(x, y, 0, w, h, 0x80, layer);
    } else {
        func_002C7310(x, y, 0, w, h, 0x80, layer);
        if (too_dear(rec[1])) {
            func_002AA7B0(f, x, y, 0, w, h, RGB_ARG(g_0045CEB4_t), 0x4A, 0x4A, layer);
        } else if (kind == 3) {
            func_002AA7B0(f, x, y, 0, w, h, RGB_ARG(g_0045CEB0_t), 0, 0x32, layer);
            g_0056CCB8_t[0] = 3;
            g_0056CCB4_t[0] = 0x16;
        }
    }
    colour = kind == 3 ? 0x17 : 6;
    if (too_dear(rec[1]))
        alpha = 0x70;
    else
        alpha = 0x80;
    func_002D37C0(x + 0x10, y + 5, 0, 0x70, 0x14, (u8)alpha, 0x80, layer, rec[0],
                  ((u8 *)rec)[8]);
    func_001204B0(text, g_00441230_t, rec[1]);
    TEXT_2C5020(16.0f, text, x + 0x140, y + 7, layer, 0, colour);
    func_002A85F0(0x18, x + 0x140, y + 7, 0, layer, 0x80);
    if (rec[3] == 1)
        func_001ABE40(f, 0x11, x + 0x146, y - 1, 0, -1, -1, 0x80, layer, 0);
    FONT_COLOUR_T(colour);
    FONT_SIZE_T(16.0f);
    func_00146B40((const unsigned char *)PS2_PTR(shop_text(rec[0] + 0xD9)), x + 0x10, y + 0x19, 0x140, 0x10, layer,
                  0);
    FONT_SIZE_T(16.0f);
    FONT_COLOUR_T(5);
    g_0056CCB8_t[0] = 1;
}

/* 0x002AB0E0, 0x36C bytes, matching. Draws one mount row of the shop: row box, "not enough money" overlay,
 * the mount's portrait (pack `faces`), its name, its price with the money mark and the "owned"
 * mark (image 0x11 of pack `f`) when rec[2] == 1. `rec` (12 bytes): [0] price, +4 mount id, [2]
 * owned. */
extern u8 g_0045CEBF_t[4];

/* Clears `n` bytes at `d` (when given). */
static inline void zero_bytes(void *d, u32 n)
{
    u8 *p;
    u32 k = n;
    p = d;

    if (p != 0) {
        do {
            *p = 0;
            k--;
            p++;
        } while (k != 0);
    }
}

void func_002AB0E0(u32 faces, u32 f, u32 unused, int x, int y, int w, int h, u8 *rec, int mode,
                   int layer)
{
    u8 none[4];
    u8 rgba[4];
    char text[12];
    u8 *mount;
    int price;
    int digits;
    int alpha;
    int al;

    price = *(int *)rec;
    zero_bytes(none, 4);
    mount = func_0029FD90(rec[4]);
    digits = price_digits(price);
    if (mode == 1) {
        func_002C8500(x, y, 0, w, h, 0x80, layer);
    } else {
        func_002C80A0(x, y, 0, w, h, 0x80, layer);
        if (too_dear(*(int *)rec))
            func_002C98E0(x, y, 0, w, h, RGB_ARG(g_0045CEB4_t), 0x4A, 0x4A, layer);
    }
    if (too_dear(w = *(int *)rec))
        alpha = 0x70;
    else
        alpha = 0x80;
    al = g_0045CEBF_t[0];
    rgba[3] = al;
    rgba[0] = alpha;
    rgba[1] = alpha;
    rgba[2] = alpha;
    {
        float pos[4] = { (float)(x + 0x10), (float)y };

        DRAW_IMAGE_RGBA(0.30769232f, 0.275f, (unsigned char *)PS2_PTR(faces), func_002D07A0(mount[5]), pos,
                        (const unsigned int *)rgba, layer, 0);
        FONT_COLOUR_T(6);
        FONT_SIZE_T(16.0f);
        func_00146B40(mount + 0x13, x + 0x34, y + 3, 0x70, 0x10, layer, 0);
        FONT_SIZE_T(16.0f);
        FONT_COLOUR_T(5);
        func_001204B0(text, g_00441230_t, *(int *)rec);
        TEXT_2C5020(16.0f, text, x + 0xD8, y + 3, layer, 0, 6);
        func_002A85F0(0x18, x + 0xD8, y + 3, 0, layer, 0x80);
        if (*(int *)(rec + 8) == 1)
            func_001ABE40((unsigned char *)PS2_PTR(f), 0x11, x + 0xE2, y - 5, 0, 0x20, 0x20, 0x80, layer, 0);
    }
}

extern char g_004412C8[];                /* the level's format */
extern char g_004412D0[];                /* the experience's */

/* 0x002ABB40, 0x48C bytes, matching. Draws the card of `officer` for hire: box, portrait, frame, name
 * (smaller when the name is long), kind marks, 9 = the level line with its level and the
 * experience gauge, then the 8 stat lines with gauges and values. */
void func_002ABB40(int x, int y, int w, int h, int officer, int layer)
{
    char text[128];
    int i;
    int colour;
    int bar;

    func_002C7310(x, y, 0, w, h, 0x80, layer);
    func_00382690(x + 8, y, 0, 0x3C, 0x44, layer, officer);
    func_002AB450(x + 0x34, y + 0x34, officer, layer);
    if ((int)func_002A85C0(officer) >= 5) {
        TEXT_2C5160(20.0f, func_002A85D0(officer), x + 0x48, y + 0x16, 0x8A, layer, 0, 0);
    } else {
        FONT_COLOUR_T(6);
        FONT_SIZE_T(20.0f);
        func_00146B40((const unsigned char *)func_002A85D0(officer), x + 0x48, y + 0x16, 0x8A,
                      0x14, layer, 0);
        FONT_SIZE_T(16.0f);
        FONT_COLOUR_T(5);
    }
    func_003B4FE0(func_0030AAD0(func_002F5890(officer)), x + 0x48, y + 0x2C, 0, layer);
    func_003B5070(func_002F4660(officer), x + 0x62, y + 0x2C, 0, layer);
    if (func_0036D3B0(officer) != 0)
        func_003B51E0(x + 0x7C, y + 0x2C, 0, layer);
    else if (func_0036D400(officer) != 0)
        func_003B5240(x + 0x7C, y + 0x2C, 0, layer);
    if (func_002F59A0(officer) != 0)
        func_003B52A0(x + 0x96, y + 0x2C, 0, layer);
    func_002D67E0(9, x + 0x10, y + 0x42, 0, layer, 0x80);
    colour = func_002ABA70(officer, 9) != 0 ? 1 : 6;
    func_001204B0(text, g_004412C8, func_002AB820(officer, 9) + 1);
    TEXT_2C4F40(16.0f, text, x + 0x4C, y + 0x42, layer, 0, colour);
    func_003B55A0(x + 0x10, y + 0x54, 0, layer);
    func_001204B0(text, g_004412D0, func_002F3770(officer), func_002F38F0(officer));
    TEXT_2C4F40(16.0f, text, x + 0x4C, y + 0x54, layer, 0, 6);
    GAUGE((float)func_002F3770(officer) / 10000.0f, 0.0f, 1.0f, x + 0x4C, y + 0x66, 0, 3,
                  0, 0x50, 1);
    for (i = 0; i < 8; i++) {
        func_002D67E0(i, x + 0x10, y + 0x76 + i * 0x12, 0, layer, 0x80);
        bar = i + 6 > 10 ? 10 : i + 6;
        GAUGE(func_002AB900(officer, i), 0.0f, 1.0f, x + 0x4C, y + 0x7A + i * 0x12, 0, bar, 0,
                      0x50, layer);
        colour = func_002ABA70(officer, i) != 0 ? 1 : 6;
        func_001204B0(text, g_00441230_t, func_002AB820(officer, i));
        TEXT_2C5020(14.0f, text, x + 0xC9, y + 0x78 + i * 0x12, layer, 0, colour);
    }
}

extern u8 g_007802A0[];                  /* the shop windows' slides */
extern u8 g_007803D8[];                  /* the details box's slide */
extern int g_00780490[];                 /* some shop slide still moving */
extern u8 g_00411EF0[];                  /* the page titles' string numbers by weapon kind */
extern u32 g_0043C120[];                 /* the string table (addresses) */

typedef struct {
    int k[6];
} KindTitles;

/* Steps the shop slide `s` (its rectangle in `r`) and keeps the "moving" flag. */
static inline void slide_step(u8 *s, short *r, u8 *alpha)
{
    int moving = !func_001AE550(1.0f, s, r, alpha, 0);
    int any = moving != 0;

    if (!any)
        any = g_00780490[0] != 0;
    g_00780490[0] = any;
}

/* The same as a macro (the original's loops have it so). */
#define SLIDE_STEP(s, r, alpha)                                                                     \
    {                                                                                               \
        int moving = !func_001AE550(1.0f, s, r, alpha, 0);                                          \
                                                                                                    \
        g_00780490[0] = moving || g_00780490[0];                                                    \
    }

extern u8 g_00411ED0[];                  /* the mount kinds' title string numbers */
extern u8 g_00780338[];                  /* the slide of an empty list's row */
/* String `n` of the shop's table as the text drawers take it. */
#define TITLE_WORD(n) (*(int *)&g_0043C120[n])

/* A mount row of the shop. */
typedef struct {
    u8 pad_0[4];
    u8 id;                               /* +4, 0x10 = the "back" row */
    u8 pad_5[7];
} MountRow;

/* An officer row of the shop. */
typedef struct {
    int k;
    int officer;                         /* +4, 0x19F = the "back" row */
    int c;
} OfficerRow;

/* 0x002AC7F0, 0x434 bytes, matching. Draws the mount shop page: window, its title (by the selected
 * mount's kind) or "no mounts left", the `count` mount rows of `list` (12-byte records, +4 id;
 * 0x10 = a "back" row, below = mounts), then the selected mount's card or the empty card. `f` is
 * the shop pack, `f2` the portraits, `f3` another pack (PS2 addresses). */
void func_002AC7F0(u32 f, u32 f2, u32 f3, MountRow *l, u8 count, u8 sel)
{
    KindTitles titles = *(KindTitles *)g_00411ED0;
    short r[4];
    u8 alpha;
    int i;

    g_00780490[0] = g_00780490[0] != 0;
    func_002A9610(f, 9, 0x4C, 0x60, 0x60, 0x80, 0);
    if (count > 0) {
        u8 *mount = (u8 *)func_0029FD90(l[sel].id);

        func_002A9EC0(f, TITLE_WORD(titles.k[mount[6]]), 0x58, 0x7E, 0, 0x80, 0);
    } else {
        func_002A9EC0(f, TITLE_WORD(0xD8), 0x58, 0x7E, 0, 0x80, 0);
    }
    if (count == 0) {
        int on = sel == 0;

        SLIDE_STEP(g_00780338, r, &alpha)
        func_002AAC50((u8 *)PS2_PTR(f), r[0], r[1], r[2], r[3], on, 0);
        SLIDE_STEP(g_007803D8, r, &alpha)
        func_002AAD40((u8 *)PS2_PTR(f), r[0], r[1], r[2], r[3], 0);
        return;
    }
    for (i = 0; i < count; i++) {
        int on = i == sel;

        SLIDE_STEP(g_007802A0 + i * 0x14 + 0x98, r, &alpha)
        if (l[i].id == 0x10)
            func_002AAC50((u8 *)PS2_PTR(f), r[0], r[1], r[2], r[3], on, 0);
        else if (l[i].id < 0x10)
            func_002AB0E0(f2, f, f3, r[0], r[1], r[2], r[3], (u8 *)&l[i], on, 0);
    }
    SLIDE_STEP(g_007803D8, r, &alpha)
    if (l[sel].id < 0x10)
        func_002D07E0(f3, f2, 0, r[0], r[1], 0, l[sel].id, 0,
                      (unsigned int *)func_0029FD90(l[sel].id), 0);
    else
        func_002AAD40((u8 *)PS2_PTR(f), r[0], r[1], 0xC4, 0xBC, 0);
}

/* 0x002ACC30, 0x284 bytes, matching. Draws a weapon choice page of the shop: window, title by the selected
 * weapon's kind, the list->[4] (1-4) weapon rows (ids list[0..3], 4 or more = none) and the
 * selected weapon's card. `unused` is not read. */
void func_002ACC30(u32 f, u32 f2, u32 f3, u8 sel, void *list, int unused)
{
    u8 *l = (u8 *)list;
    KindTitles titles = *(KindTitles *)g_00411EF0;
    short r[4];
    u8 alpha;
    u8 *weapon;
    int i;
    int on;
    int n;
    u8 *row;

    n = l[4];
    if (n <= 0 || n > 4)
        return;
    n = l[sel];
    if (n < 0 || !(n < 4))
        return;
    weapon = func_0019FBC0(n);
    g_00780490[0] = 0;
    func_002A9610(f, 9, 0x4C, 0x60, 0x60, 0x80, 0);
    func_002A9EC0(f, g_0043C120[titles.k[weapon[6]]], 0x58, 0x7E, 0, 0x80, 0);
    for (i = 0; i < l[4]; i++) {
        on = i == sel;
        row = l + i;
        SLIDE_STEP(g_007802A0 + i * 0x14 + 0x98, r, &alpha)
        func_002AAE10(f3, r[0], r[1], r[2], r[3], *row, on, 0);
    }
    slide_step(g_007803D8, r, &alpha);
    func_002D07E0(f2, f3, 0, r[0], r[1], 0, l[sel], 1, (unsigned int *)weapon, 0);
}

/* 0x002ACEC0, 0x1EC bytes, matching. Draws a weapon list without the window: the list->[4] rows (marking
 * the one equal to list[5 + `cur`] and the selected one) and the selected weapon's card. */
void func_002ACEC0(u32 f, u32 f2, u32 f3, u8 sel, void *list, int cur)
{
    u8 *l = (u8 *)list;
    short r[4];
    u8 alpha;
    u8 *weapon;
    int i;
    int mine;
    int on;

    weapon = func_0019FBC0(l[sel]);
    for (i = 0; i < l[4]; i++) {
        on = i == sel;
        mine = l[5 + cur] == l[i];
        SLIDE_STEP(g_007802A0 + i * 0x14 + 0x98, r, &alpha)
        func_002D0540(f2, f3, 0, r[0], r[1], 0, r[2], r[3], 0x80, 0, l[i], mine, on, 1);
    }
    slide_step(g_007803D8, r, &alpha);
    func_002D07E0(f2, f3, 0, r[0], r[1], 0, l[sel], 1, (unsigned int *)weapon, 0);
}

/* 0x002AD0B0, 0x40C bytes, matching. Draws the officer hire page: window, "you may hire N more officers"
 * (or "none available"), a scroll bar past 8, up to 8 rows of `list` (12-byte records, +4
 * officer; 0x19F = a "back" row) starting at `cur` - `sel`, then the officer card of `cur` or
 * the empty card. `b` and `c` are not read. */
void func_002AD0B0(u32 f, int b, u32 c, void *list, u8 count, u8 sel, u8 cur)
{
    OfficerRow *l = (OfficerRow *)list;
    char text[128];
    short r[4];
    u8 alpha;
    u8 shown = count > 8 ? 8 : count;
    int i;

    g_00780490[0] = 0;
    func_002A9610(f, 9, 0x4C, 0x60, 0x60, 0x80, 0);
    if (count <= 0) {
        WORD_LINE(f, 0xD7, 0x58, 0x94, 0xA0, 0, 0x80, 0);
    } else {
        func_001204B0(text, (const char *)PS2_PTR(g_0043C120[0xBF]), count);
        NUMBER_LINE(f, text, 0x58, 0x94, 0xA0, 0, 0x80, 0);
    }
    if (count == 0) {
        int on = sel == 0;

        SLIDE_STEP(g_00780338, r, &alpha)
        func_002AAC50((u8 *)PS2_PTR(f), r[0], r[1], r[2], r[3], on, 0);
        SLIDE_STEP(g_007803D8, r, &alpha)
        func_002AAD40((u8 *)PS2_PTR(f), r[0], r[1], r[2], r[3], 0);
        return;
    }
    if (count > 8)
        func_001A3460(0x102, 0x7E, 0, 0x10, 0xBE, 0x80, count, 8, cur - sel, 0);
    for (i = 0; i < shown; i++) {
        int on = i == sel;

        SLIDE_STEP(g_007802A0 + i * 0x14 + 0x98, r, &alpha)
        if (l[cur - sel + i].officer == 0x19F)
            func_002AAC50((u8 *)PS2_PTR(f), r[0], r[1], r[2], r[3], on, 0);
        else if (l[cur - sel + i].officer < 0x19F)
            func_002AB4E0(f, r[0], r[1], r[2], r[3], (int *)&l[cur - sel + i], on, 0);
    }
    SLIDE_STEP(g_007803D8, r, &alpha)
    if (l[cur].officer < 0x19F)
        func_002ABB40(r[0], r[1], r[2], r[3], l[cur].officer, 0);
    else
        func_002AAD40((u8 *)PS2_PTR(f), r[0], r[1], r[2], r[3], 0);
}

extern ps2ptr g_00791FD0[];               /* the loaded models by kind (PS2 addresses) */
extern int g_004412F0[];                /* their model ids */
extern u32 g_004415A0[];                /* their flags */
extern ps2ptr g_0045D2C0;               /* the camera in use */
#define CAMERA ((u8 *)PS2_PTR(g_0045D2C0))

/* Whether the clip space point `v` is outside the view. */
static inline int out_of_view(const float *v)
{
    float w = v[3], x;

    x = v[0];
    if (x < -w || x > w)
        return 1;
    x = v[1];
    if (x < -w || x > w)
        return 1;
    x = v[2];
    if (x < -w || x > w)
        return 1;
    return 0;
}

/* The strength at depth `z`: cam[0] x (cam[3] - z), kept in 0..1. */
static inline float depth_fade(const float *cam, float z)
{
    float k = cam[0] * (cam[3] - z);

    k = f_min(1.0f, k);
    return f_max(0.0f, k);
}

/* 0x002AE2A0, 0x310 bytes, matching. Adds the draw packet of map object effect `slot` (+0x10 load args,
 * +0x40 position, +0x58 kind; models cached at 0x00791FD0 by kind, loaded on first use) at
 * strength `s`: skipped when outside the view (unless model flag 0x20) or hidden (+0x38 & 0xC);
 * `s` fades with the depth (cam[0] * (cam[3] - z), clamped to 0..1) and, for kind 1, with the
 * distance to the camera (nothing below 2000, full from 3000). */
u32 *func_002AE2A0(float s, u32 *p, u8 *slot, float *cam)
{
    float v[4] __attribute__((aligned(16)));
    u32 kind = slot[0x58];
    ps2ptr *model = &g_00791FD0[kind];
    ps2ptr at = *model;
    u8 *m;
    float *view, *eye;
    int out;
    u32 fog, flags;
    float d;

    if (at == 0) {
        *(int *)PS2_PTR(0x70000D60) = 2;
        flags = g_004415A0[kind] | 1;
        at = PS2_ADDR(func_001C7DB0(g_004412F0[kind], (float *)(slot + 0x10), flags));
        *model = at;
    }
    if (at != 0) {
        m = (u8 *)PS2_PTR(at);
        view = (float *)(CAMERA + 0x180);
        m4_apply(v, view, slot + 0x40);
        out = out_of_view(v);
        if (out && (*(u32 *)(m + 0x34) & 0x20) == 0)
            out = 1;
        else
            out = 0;
        if (!out && (*(u32 *)(m + 0x38) & 0xC) == 0) {
            s *= depth_fade(cam, v[2]);
            if (kind == 1) {
                eye = (float *)(CAMERA + 0x1C0);
                d = v_dist(slot + 0x40, eye);
                if (d < 2000.0f)
                    s = 0.0f;
                else if (d < 3000.0f)
                    s *= (d - 2000.0f) / 1000.0f;
            }
            fog = func_001CC6C0(*(u32 *)((u8 *)PS2_PTR(at) + 0x34), (float *)(slot + 0x40));
            p = put2(p, 0x30000005, PS2_ADDR(slot));    /* DMA ref, 5 quadwords: the slot itself */
            p = put2(p, 0, 0);
            p = put2(p, 0x10000001, 0);                 /* DMA cnt, 1 quadword */
            p = put2(p, 0x11000000, 0x6C010017);        /* VIF FLUSH, UNPACK V4-32 to 0x17 */
            p = put4(p, PS2_PTR(0x700000C0));
            *(int *)PS2_PTR(0x70000D64) = 0;
            p = func_001CAC90(p, m, s, fog);
        }
    }
    return p;
}
