/*
 * status_pages.c - troop volley orders, the officer status / skill pages of the options menu
 * (stats with gauges, the 28-entry skill strip, settings toggles) and two quaternion helpers.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
/* The original callers here pass the floats last (same registers: a0-a3 then f12..). */
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#define SW2E_OWN_PROTO_func_001A85D0
void func_001A85D0(int x, int y, int z, int a, int b, int c, int layer, float v, float lo, float hi);
#define GAUGE_AT(v, lo, hi, x, y, z, a, b, c, l) func_001A85D0(x, y, z, a, b, c, l, v, lo, hi)
#else
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#define GAUGE_AT(v, lo, hi, x, y, z, a, b, c, l) func_001A85D0(v, lo, hi, x, y, z, a, b, c, l)
#endif
#define SW2E_FILE_STATUS_PAGES_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

float sqrtf(float x);
int func_001204B0(char *out, const char *format, ...);     /* sprintf */
int func_002B2E40(u8 *o, u8 *l);
void func_0029C2D0(u32 officer, u8 cursor, int a);

void func_002B6120(u8 *pack, int image, int x, int y, int w, int h, int icon, int text,
                   int layer, u8 flag, u8 alpha);
void func_002B64D0(u8 *pack, int x, int y, int z, int w, int h, int alpha, int layer, int id);
void func_002B6A30(u8 *pack, int x, int y, int z, int w, int h, int alpha, int layer,
                   int unused, int mode, u8 sel, u8 cur);
void func_002B4BA0(int kind, u8 *pack, int x, int y, int z, int layer, int alpha);

extern u8 g_00693970[];
extern const u8 g_00441D40[];

/* The LCG random of the game (scratchpad 0x7000015C): the next 16-bit value. */
static inline u32 next_random(void)
{
    u32 *seed = (u32 *)PS2_PTR(0x7000015C);

    *seed = *seed * 0x41C64E6D + 0x3039;
    return (*seed >> 16) & 0xFFFF;
}

/* The object a 32-bit address field points to. */
static inline u8 *field_ptr(u8 *p, int off)
{
    return (u8 *)PS2_PTR(*(u32 *)(p + off));
}

#define ZERO_VEC ((float *)PS2_PTR(0x700000C0))      /* the zero vector of the scratchpad */

typedef struct {
    signed char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} Bits8;

/* Whether soldier `m` is shooting (its flag 0x10000). */
static inline int is_shooting(u8 *m)
{
    return *(u32 *)(m + 0xBC) & 0x10000 ? 1 : 0;
}

/* Whether soldier `o` has a target (+8). */
static inline int has_target(u8 *o)
{
    return *(u32 *)(o + 8) ? 1 : 0;
}

/* Soldier `o` waits `n` sixtieths of a second, counted in 1/50 s frames (+0x78, at least 1). */
static inline void set_wait(u8 *o, u8 n)
{
    if (n == 0) {
        *(u16 *)(o + 0x78) = 0;
    } else {
        int v = (u16)(n * 50 / 60);

        if (v <= 0)
            v = 1;
        *(u16 *)(o + 0x78) = v;
    }
}

/* The GS alpha register (0x43) of draw layer `layer` (a packet from func_001050F0). */
static inline void set_alpha(u64 value, int layer)
{
    u8 *p = func_001050F0();

    *(u64 *)(p + 0x10) = value;
    *(u64 *)(p + 0x18) = 0x43;
    func_00105230(p, layer);
}

/* The font state at 0x0056CCA4: the four corner colours, then the glyph size. */
#ifdef SW2E_PC
#define FONT_C0 (*(int *)PS2_PTR(0x0056CCA4))
#define FONT_C1 (*(int *)PS2_PTR(0x0056CCA8))
#define FONT_C2 (*(int *)PS2_PTR(0x0056CCAC))
#define FONT_C3 (*(int *)PS2_PTR(0x0056CCB0))
#define FONT_W (*(float *)PS2_PTR(0x0056CCC0))
#define FONT_H (*(float *)PS2_PTR(0x0056CCC4))
#else
extern int g_0056CCA4[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[];
extern float g_0056CCC0[], g_0056CCC4[];
#define FONT_C0 (g_0056CCA4[0])
#define FONT_C1 (g_0056CCA8[0])
#define FONT_C2 (g_0056CCAC[0])
#define FONT_C3 (g_0056CCB0[0])
#define FONT_W (g_0056CCC0[0])
#define FONT_H (g_0056CCC4[0])
#endif
static inline void font_style(int colour, float size)
{
    FONT_C0 = colour;
    FONT_C1 = colour;
    FONT_C2 = colour;
    FONT_C3 = colour;
    FONT_W = size;
    FONT_H = size;
}

/* 0x002B31A0, 0x1B8 bytes, matching. A troop member's volley step: a member (flags +0xB8 & 0x180 clear)
 * within 300 units of its target (+8) switches flag 0x2000 to 0x4000 and starts its move
 * (func_00206080); otherwise, unless flag 0x10000 (+0xBC, just cleared then) is set, it clears its
 * order bits and asks for a new order (func_002B27A0) by the order kind of its officer record
 * (+0x7C; kinds 0/1 first try func_002B2E40). */
void func_002B31A0(u8 *o)
{
    u8 *rec;
    u32 b8 = *(u32 *)(o + 0xB8), bc;

    if ((b8 & 0x180) != 0) {
        rec = o;
    } else {
        if (has_target(o)) {
            float d[4];
            u8 *from = field_ptr(o, 0x14) + 0x40;
            u8 *at = field_ptr(field_ptr(o, 8), 0x14) + 0x40;

            v4_sub(d, at, from);
            if (v_dist2(d, ZERO_VEC) <= 90000.0f) {
                b8 &= ~0x2000;
                *(u32 *)(o + 0xB8) = b8;
                *(u32 *)(o + 0xB8) = b8 | 0x4000;
                func_00206080(o);
                return;
            }
        }
        /* the officer record of the troop's officer (game state 0x693970 + 0x100C0) */
        rec = g_00693970 + *(int *)(field_ptr(o, 0x10) + 0x14) * 0xC0 + 0x100C0;
    }
    bc = *(u32 *)(o + 0xBC);
    if (bc & 0x10000) {
        *(u32 *)(o + 0xBC) = bc & ~0x10000;
        return;
    }
    *(u32 *)(o + 0xBC) = bc & 0xFFF8003F;
    o[0x7D] = 0;
    switch (rec[0x7C]) {
    case 0:
    case 1:
        if (func_002B2E40(o, rec) == 0)
            func_002B27A0(o);
        break;
    case 2:
    case 3:
        func_002B27A0(o);
        break;
    }
}

/* 0x002B3360, 0x3E0 bytes, matching. Starts a volley: with flag 0x200000 (+0xBC) set it is cleared, the
 * shot action started (func_00204B60 0x1008001) and 0x10000 set. Otherwise the body's aim is
 * cleared and either a member moves to its leader `l`'s spot (when `l` has 0x10000), or a leader
 * (+0xB8 & 0x180) with its kind's chance (table 0x441D40, 7-byte rows) aims 1500 units beyond its
 * target (or farther than the point 0x70000740 when that is blocked); unless a troop member is
 * already shooting (then `l` waits 50 frames). The mover gets 0x200000 and a wait of 1-16 frames
 * (+0x78). */
void func_002B3360(u8 *o, u8 *l)
{
    float p[4], d[4], step[4];
    u8 *t;

    if ((*(u32 *)(o + 0xBC) & 0x200000) == 0) {
        u8 *body = field_ptr(o, 0x14);

        *(u32 *)(body + 0x13C) = 0;
        v4_copy(body + 0x1D0, ZERO_VEC);
        if ((*(u32 *)(o + 0xB8) & 0x180) != 0) {
            u8 chance;
            float len, dist;
            float *from;

            chance = g_00441D40[o[0x7B] * 7];
            if (next_random() % 100 >= chance)
                return;
            if (!has_target(o))
                return;
            body = field_ptr(o, 0x14);
            if (*(u32 *)(body + 0x11C) == 0)
                return;
            t = field_ptr(field_ptr(o, 8), 0x14);
            if (((Bits8 *)(t + 0x27C))->b2)
                return;
            for (o = field_ptr(o, 4); o != 0; o = field_ptr(o, 4)) {  /* the troop's next members */
                int idle = !is_shooting(o);

                if (!idle) {
                    *(u16 *)(l + 0x78) = 50;
                    return;
                }
            }
            o = l;
            from = (float *)(body + 0x40);
            v4_sub(d, t + 0x40, from);
            len = v_dist(d, ZERO_VEC);
            v4_scale(step, d, (1500.0f + len) / SW2E_NZ(len));
            v4_add(p, from, step);
            if (func_001F45B0(from, p) == 0) {
                dist = v_dist(from, PS2_PTR(0x70000740));
                if (dist < 1000.0f + len)
                    return;
                v4_scale(step, d, (dist - 500.0f) / SW2E_NZ(len));
                v4_add(p, from, step);
            }
            func_002071F0(o, p);
        } else {
            if ((*(u32 *)(l + 0xBC) & 0x10000) == 0)
                return;
            t = l + 0x20;
            v4_copy(p, t);
            func_002075A0(*(float *)(field_ptr(l, 0x14) + 0x54), o, p, 1);
            func_002071F0(o, p);
        }
        *(u32 *)(o + 0xBC) |= 0x200000;
        set_wait(o, next_random() % 20 + 1);
        return;
    } else {
        u32 bc;

        func_00204B60(o, 0x1008001);
        bc = *(u32 *)(o + 0xBC) & ~0x200000;
        *(u32 *)(o + 0xBC) = bc;
        *(u32 *)(o + 0xBC) = bc | 0x10000;
    }
}

/* 0x002B4BA0, 0x38 bytes, matching. Draws image 0x38 + `kind` of `pack` at its own size, not centred. */
void func_002B4BA0(int kind, u8 *pack, int x, int y, int z, int layer, int alpha)
{
    func_001ABE40(pack, kind + 0x38, x, y, z, -1, -1, alpha & 0xFF, layer, 0);
}

/* The blink records in the window object at 0x00794E30. */
#ifdef SW2E_PC
#define BLINK_REC(a) ((u8 *)PS2_PTR(a))
#else
extern u8 g_00794E30[];
#define BLINK_REC(a) (g_00794E30 + ((a) - 0x00794E30))
#endif

/* The row drawers (0x00412020) and the row names (0x0042F910): tables of PS2 addresses. */
#ifdef SW2E_PC
#define ROW_DRAWERS ((u32 *)PS2_PTR(0x00412020))
#define ROW_TEXTS ((u32 *)PS2_PTR(0x0042F910))
#else
extern u32 g_00412020[], g_0042F910[];
#define ROW_DRAWERS g_00412020
#define ROW_TEXTS g_0042F910
#endif

/* 0x002B6120, 0x21C bytes, matching. One settings row: its frame (func_002B6000, drawn a second time
 * blended with the blink level of 0x794FAC when `flag` is set), its icon by the drawer table
 * 0x412020 (entry `icon`, 20 x 20) and its name (text table 0x42F910 entry `text`) in colour 6,
 * size 14. */
void func_002B6120(u8 *pack, int image, int x, int y, int w, int h, int icon, int text,
                   int layer, u8 flag, u8 alpha)
{
    /* (the original reads the stack argument `flag` again at each use) */
    func_002B6000(pack, image, x, y, 0, w, h, alpha, layer, (*(volatile u8 *)&flag));
    if ((*(volatile u8 *)&flag) != 0) {
        u8 blink = (u8)func_002C5AE0(BLINK_REC(0x00794FAC));

        set_alpha(0x48, 2);
        func_002B6000(pack, image, x, y, 0, w, h, blink, layer, (*(volatile u8 *)&flag));
        set_alpha(0x8000000044ULL, 2);
    }
    ((void (*)(int, int, int, int, int, int, int))PS2_FUNC(
        ROW_DRAWERS[icon]))(x + 8, y + 2, 0, alpha, layer, 0x14, 0x14);
    font_style(6, 14.0f);
    func_00146270((const u8 *)PS2_PTR(ROW_TEXTS[text & 0xFF]),
                  x + 0x1E, y + 6, layer, 0);
    FONT_W = 16.0f;
    FONT_H = 16.0f;
    FONT_C0 = 5;
    FONT_C1 = 5;
    FONT_C2 = 5;
    FONT_C3 = 5;
}

/* 0x002B6340, 0x104 bytes, matching. A 0xE8-wide bar filled to step `n` (1-16, 14 pixels a step): image
 * 0x31 up to the fill, image 0x30 for the rest. */
void func_002B6340(u8 *pack, int x, int y, int alpha, int n, int layer)
{
    int w;

    if (n < 0x10)
        w = (n - 1) * 0xE + 0x12;
#ifdef SW2E_PC
    else
        w = 0xE8;   /* only 16 is used; the original leaves w unset above 16 */
#else
    else if (n == 0x10)
        w = 0xE8;   /* only 16 is used; w stays unset above 16 */
#endif

    func_001ABEA0(pack, 0x31, x, y, 0, w, 0x18, 0, 0, w, 0x18, alpha, layer, 0);
    func_001ABEA0(pack, 0x30, x + w, y, 0, 0xE8 - w, 0x18, w, 0, 0xE8 - w, 0x18, alpha, layer, 0);
}

#ifdef SW2E_PC
#define EXP_AT(k) (((u32 *)PS2_PTR(0x00428348))[k])
#else
extern u8 g_00426620[];
#define EXP_AT(k) (*(u32 *)(g_00426620 + (k) * 4 + 0x1D28))      /* the experience table 0x00428348 */
#endif
typedef struct { int v[8]; } Icons8;
#ifdef SW2E_PC
#define ICONS_TAB (*(Icons8 *)PS2_PTR(0x004120A0))
#define STR_D "%d"
#define STR_3D "%3d"
#else
extern int g_004120A0[];
#define ICONS_TAB (*(Icons8 *)g_004120A0)
extern char g_00441820[], g_00441828[];   /* "%d", "%3d" */
#define STR_D g_00441820
#define STR_3D g_00441828
#endif

/* 0x002B64D0, 0x554 bytes, matching. The status page of officer (or weapon kind?) `id`: window
 * (func_002B5990), name and mark, level (experience table 0x428348, 20 steps) and experience
 * with a gauge (out of 99999), then the eight stats (current / base from func_003A0630.. /
 * func_002F5D30.., gauges out of 350 for the first two, 250 for the others; colour 6 when below
 * base) with their icons (a copy of table 0x4120A0), and the bottom line (func_003B55E0,
 * func_003B5300 when below 4). */
void func_002B64D0(u8 *pack, int x, int y, int z, int w, int h, int alpha, int layer, int id)
{
    Icons8 icons;
    char text[64];
    u32 exp;
    int level, colour, gauge, n;
    u8 i;
    int value, base, max;
    float ratio;

    icons = ICONS_TAB;
    func_002B5990(PS2_ADDR(pack), x, y, z, w, h, alpha, layer);
    func_003B4FE0(func_0030AAD0(func_002F5890(id)), x + 0x54, y + 8, 0, layer);
    if (func_003A0A30(id) != 0)
        func_003B52A0(x + 0x6C, y + 8, 0, layer);

    exp = func_003A05B0(id);
    level = 0;
    for (i = 0; i <= 0x13; i++) {
        if (EXP_AT(i) > exp)
            break;
        level++;
    }
    if (level >= 0x14)
        colour = 1;
    else
        colour = 6;
    func_001204B0(text, STR_D, level);
    TEXT_AT(14.0f, text, x + 0x54, y + 0x1F, layer, 0, colour);
    func_002D67E0(9, x + 0x10, y + 0x1E, 0, layer, 0x80);

    if (99999 <= (int)exp)
        colour = 1;
    else
        colour = 6;
    ratio = (float)(int)exp / 99999.0f;
    func_001204B0(text, STR_D, exp);
    TEXT_AT(14.0f, text, x + 0x54, y + 0x31, layer, 0, colour);
    GAUGE_AT(ratio, 0.0f, 1.0f, x + 0x54, y + 0x43, 0, 5, 0, 0x60, layer);
    func_002D67E0(8, x + 0x10, y + 0x30, 0, layer, 0x80);

    for (i = 0; i < 8; i++) {
        switch (i) {
        case 0:
            value = (int)func_003A0630(id);
            base = func_002F5D30(id);
            max = 350;
            break;
        case 1:
            value = (int)func_003A06B0(id);
            base = func_002F5E80(id);
            max = 350;
            break;
        case 2:
            value = (int)func_003A0730(id);
            base = func_002F5FD0(id);
            max = 250;
            break;
        case 3:
            value = (int)func_003A07B0(id);
            base = func_002F6120(id);
            max = 250;
            break;
        case 4:
            value = (int)func_003A0830(id);
            base = func_002F6270(id);
            max = 250;
            break;
        case 5:
            value = (int)func_003A08B0(id);
            base = func_002F63C0(id);
            max = 250;
            break;
        case 6:
            value = (int)func_003A0930(id);
            base = func_002F6510(id);
            max = 250;
            break;
        case 7:
            value = (int)func_003A09B0(id);
            base = func_002F6660(id);
            max = 250;
            break;
        }
        if (base <= value)
            colour = 1;
        else
            colour = 6;
        ratio = (float)value / (float)max;
        func_001204B0(text, STR_3D, value);
        TEXT_AT(14.0f, text, x + 0xBA, y + 0x53 + i * 0x12, layer, 0, colour);
        GAUGE_AT(ratio, 0.0f, 1.0f, x + 0x54, y + 0x56 + i * 0x12, 0, i + 6 > 10 ? 10 : i + 6, 0, 0x60, layer);
    }
    for (i = 0; i < 8; i++)   /* the stat icons (table 0x4120A0: 0..7) */
        func_002D67E0(icons.v[i], x + 0x10, y + 0x52 + i * 0x12, 0, layer, 0x80);
    func_003B55E0(x + 0x10, y + 0xE2, 0, layer);
    n = func_002F5AA0(id);
    if (n < 4)
        func_003B5300(n, x + 0x54, y + 0xE2, 0, layer);
}

/* set_alpha written out (inlined in the strip). */
#define SET_ALPHA(value, layer) do {                                    \
        u8 *p_ = func_001050F0();                                       \
        *(u64 *)(p_ + 0x10) = (value);                                  \
        *(u64 *)(p_ + 0x18) = 0x43;                                     \
        func_00105230(p_, (layer));                                     \
    } while (0)

/* 0x002B6A30, 0x54C bytes, matching. The 28-entry strip page (window func_002B5C60): mode 0-2 draw the two
 * scroll arrows (images 0x32/0x33, the one of the scroll direction blinking with 0x794FC4; mode 3
 * none), the cursor frame on slot `sel` (blinking with 0x794FAC), then six slots starting at entry
 * (cur - sel) mod 28, each a frame (func_001A93A0) with the entry's icon (func_002C5C10), the
 * selected one larger. */
void func_002B6A30(u8 *pack, int x, int y, int z, int w, int h, int alpha, int layer,
                   int unused, int mode, u8 sel, u8 cur)
{
    u8 blink;
    u8 left_alpha, right_alpha;
    u8 left, right;                    /* picture rows of the left / right arrows (0 or 1) */
    int i, k, sx;
    u8 *frames[6];
    u8 *f;
    int lay;

    func_002B5C60(pack, x, y, z, w, h, alpha, layer);
    blink = (u8)func_002C5AE0(BLINK_REC(0x00794FC4));
    switch (mode) {
    case 0:
        left_alpha = blink;
        left = 0;
        right = 0;
        right_alpha = blink;
        break;
    case 1:
        left = 1;
        right_alpha = blink;
        right = 0;
        left_alpha = 0x40;
        break;
    case 2:
        left_alpha = blink;
        left = 0;
        right = 1;
        right_alpha = 0x40;
        break;
    case 3:
        break;
    }
    if (mode != 3) {
        func_001ABEA0(pack, 0x33, x + 0x10C, y + 8, 0, 0x20, 0x28, 0, right * 0x28, 0x20, 0x28,
                      0x80, 2, 0);
        func_001ABEA0(pack, 0x32, x + 8, y + 8, 0, 0x20, 0x28, 0, left * 0x28, 0x20, 0x28,
                      0x80, 2, 0);
        SET_ALPHA(0x48, 2);
        func_001ABEA0(pack, 0x33, x + 0x10C, y + 8, 0, 0x20, 0x28, 0, ((right + 1) % 2) * 0x28,
                      0x20, 0x28, right_alpha, 2, 0);
        func_001ABEA0(pack, 0x32, x + 8, y + 8, 0, 0x20, 0x28, 0, ((left + 1) % 2) * 0x28,
                      0x20, 0x28, left_alpha, 2, 0);
        SET_ALPHA(0x8000000044ULL, 2);
    }

    blink = (u8)func_002C5AE0(BLINK_REC(0x00794FAC));
    sx = x + 0x34 + sel * 0x28;
    func_001ABE40(pack, 0, sx, y + 0x1F, -1, 0x40, 0x48, 0x80, 4, 1);
    SET_ALPHA(0x48, 4);
    func_001ABE40(pack, 0, sx, y + 0x1F, -1, 0x40, 0x48, blink, 4, 1);
    SET_ALPHA(0x8000000044ULL, 4);

    lay = layer;
    k = (cur + 0x1C - sel) % 0x1C;
    for (i = 0; i < 6; i++) {
        if (k == 0x1C) {   /* never true after the modulo (kept from the original) */
            if (i == sel)
                func_001ABE40(pack, 0x49, x + 0x34 + i * 0x28, y + 0x1F, lay, 0x34, 0x27, 0x80, 3, 1);
            else
                func_001ABE40(pack, 0x49, x + 0x34 + i * 0x28, y + 0x1F, lay, 0x28, 0x1E, 0x80, 2, 1);
        }
        if (k < 0x1D) {
            if (i == sel) {
                f = func_001A93A0(x + 0x1A + i * 0x28, y + 3, 0, 0x34, 0x3A, 0x80, 0, 0);
                frames[i] = f;
                func_001A9B30(frames[i], func_002C5C10(k) & 0xFF, 0);
                func_001AA2C0(frames[i], 3);
            } else {
                f = func_001A93A0(x + 0x20 + i * 0x28, y + 9, 0, 0x28, 0x2D, 0x80, 0, 0);
                frames[i] = f;
                func_001A9B30(frames[i], func_002C5C10(k) & 0xFF, 0);
                func_001AA2C0(frames[i], 2);
            }
        }
        k = (k + 1) % 0x1C;
    }
}

/* The window records at 0x00794E30.. (one object the game reaches by symbol). */
#ifdef SW2E_PC
#define WIN_REC(a) PS2_PTR(a)
#else
extern u8 g_00794E30[];
#define WIN_REC(a) ((void *)(g_00794E30 + ((a) - 0x00794E30)))
#endif
#ifdef SW2E_PC
#define PIC_OFF ((short (*)[2])PS2_PTR(0x004416D0))
#else
extern short g_004416D0[][2];                    /* the pictures' offsets by kind */
#define PIC_OFF g_004416D0
#endif

/* 0x002B6F80, 0x278 bytes, matching. Draws the officer page of kind `kind` (0-28): the windows slide by
 * their records (func_001AE550 at 0x794F70 / 0x794F84 / 0x794F48 / 0x794E58): portrait frame,
 * the kind's picture (offsets from table 0x4416D0; kind 0x11 fixed), its name (func_002B4BA0),
 * the status (func_002B64D0) and the strip (func_002B6A30). Returns 0. */
int func_002B6F80(u8 *pack, u8 *pack2, int a2, int mode, u8 sel, u8 cur)
{
    struct { short r[4]; u8 pad[7]; u8 alpha; } b;
    int kind = cur & 0xFF;

    kind = kind < 0x1C ? kind : 0x1C;
    func_001AE550(1.0f, WIN_REC(0x00794F70), b.r, &b.alpha, 0);
    func_001ABE40(pack2, kind, b.r[0], b.r[1], 0, b.r[2], b.r[3], b.alpha, 2, 0);
    func_001AE550(1.0f, WIN_REC(0x00794F84), b.r, &b.alpha, 0);
    if (kind == 0x11) {
        func_001ABE40(pack2, kind + 0x1C, b.r[0] - 0x46, b.r[1] - 0x10A, 0, b.r[2], b.r[3], b.alpha, 2, 0);
    } else {
        func_001ABE40(pack2, kind + 0x1C, b.r[0] - PIC_OFF[kind][0] - 8, b.r[1] - PIC_OFF[kind][1], 0, b.r[2],
                      b.r[3], b.alpha, 2, 0);
    }
    func_001AE550(1.0f, WIN_REC(0x00794F48), b.r, &b.alpha, 0);
    func_002B4BA0(kind, pack2, 0x32, 0x120, 0, 2, b.alpha);
    func_001AE550(1.0f, WIN_REC(0x00794F48), b.r, &b.alpha, 0);
    func_002B64D0(pack, b.r[0], b.r[1], 0, b.r[2], b.r[3], b.alpha, 2, kind);
    func_001AE550(1.0f, WIN_REC(0x00794E58), b.r, &b.alpha, 0);
    func_002B6A30(pack, b.r[0], b.r[1], 0, b.r[2], b.r[3], b.alpha, 2, a2, mode, sel, cur);
    return 0;
}

/* 0x002B7200, 0x120 bytes, matching. The skill page of kind `kind` (0-28): the 53 skill bytes
 * (func_003A0BA0, bit 7 when func_003A0CB0 says learnt?), the strip (func_002B6A30) and the skill
 * windows (func_0029C2D0). Returns 0. */
int func_002B7200(u8 *pack, int a1, int mode, u8 sel, u8 cursor, u8 cur)
{
    u8 skills[0x40];
    int kind;
    int i;

    kind = cur < 0x1C ? cur : 0x1C;

    for (i = 0; i < 0x35; i++) {
        skills[i] = (u8)func_003A0BA0(kind, i);
        if (func_003A0CB0(kind, i) != 0)
            skills[i] |= 0x80;
    }
    func_002B6A30(pack, 0xCC, 0x12, 0, 0x138, 0x44, 0x80, 2, a1, mode, (u8)sel, (u8)cur);
    func_0029C2D0(kind, (u8)cursor, PS2_ADDR(skills));
    return 0;
}

/* 0x002B7C30, 0x170 bytes, matching. The record page of `id`: its level (experience table 0x428348,
 * halved, at most 6) and text (func_0019B2E0 when `alt`, else func_0019B280) drawn by
 * func_002B7320, then the strip (func_002B6A30). Returns func_002B7320's result. */
int func_002B7C30(u8 *pack, int a1, int mode, u8 sel, u8 id, int alt)
{
    struct { short r[4]; u8 pad[7]; u8 alpha; } b;
    char text[0x80];
    u32 exp;
    u8 level;
    int i;
    u8 n;
    int result, l;
    u32 who = id;

    exp = func_003A05B0(who);
    n = 0;
    for (i = 0; i <= 0x13; i++) {
        if (EXP_AT((u8)i) > exp)
            break;
        n++;
    }
    l = (u8)((u32)n >> 1);
    if (l > 6)
        l = 6;
    level = (u8)l;
    if (alt != 0)
        func_0019B2E0(text, who);
    else
        func_0019B280(text, who);
    result = func_002B7320(PS2_ADDR(text), level, who, 1);
    func_001AE550(1.0f, WIN_REC(0x00794E58), b.r, &b.alpha, 0);
    func_002B6A30(pack, b.r[0], b.r[1], 0, 0x138, 0x44, 0x80, 2, a1, mode, sel, id);
    return result;
}

typedef struct { int w[15]; } Words15;
#ifdef SW2E_PC
#define SCR_Y (*(short *)PS2_PTR(0x0045CF1A))
#define SCR_X (*(short *)PS2_PTR(0x0045CF20))
#define SCR_W (*(short *)PS2_PTR(0x0045CF24))
#define SCR_H (*(short *)PS2_PTR(0x0045CF1E))
#define WORDS_4121F0 PS2_PTR(0x004121F0)
#else
extern short g_0045CF1A, g_0045CF1E, g_0045CF20, g_0045CF24;   /* (small data) */
extern u8 g_004121F0[];
#define SCR_Y g_0045CF1A
#define SCR_X g_0045CF20
#define SCR_W g_0045CF24
#define SCR_H g_0045CF1E
#define WORDS_4121F0 g_004121F0
#endif

/* 0x002B8BC0, 0x480 bytes, matching. Options page 9: the page window (func_002B4E80 with the 15 words of
 * 0x4121F0), the frame, three sliders (bytes +0x20..+0x22 of `s` pick the halves of images
 * 0x2B..0x2C) with their scales (func_002B5870), the list box and the eight settings rows (words
 * s[0..7], func_002B6120). Returns 0. */
int func_002B8BC0(u8 *pack, u8 *s, int cursor)
{
    short r[4];
    u8 alpha;
    short rect[4];
    Words15 words;
    int i;

    rect[0] = SCR_X;
    rect[2] = SCR_W;
    rect[1] = SCR_Y;
    rect[3] = SCR_H + 4;
    words = *(Words15 *)WORDS_4121F0;
    func_002B4E80(pack, words.w, (u16 *)rect, 5, cursor, 2, 1);

    func_001AE550(1.0f, WIN_REC(0x0079502C), r, &alpha, 0);
    func_001ABE40(pack, 0x36, r[0], r[1], 0, r[2], r[3], alpha, 2, 0);

    func_001AE550(1.0f, WIN_REC(0x00794E30), 0, &alpha, 0);
    func_001ABEA0(pack, 0x2C - s[0x20], 200, 0x7F, 0, 0x80, 0x24, 0, 0, 0x80, 0x24, alpha, 2, 0);
    func_001ABEA0(pack, s[0x20] + 0x2B, 0x14E, 0x7F, 0, 0x80, 0x24, 0, 0x24, 0x80, 0x24, alpha,
                  2, 0);
    func_002B5870(pack, 1, 8, 0x7D, 0, 0x1F0, 8, alpha, 2);

    func_001AE550(1.0f, WIN_REC(0x00794E30), 0, &alpha, 0);
    func_001ABEA0(pack, 0x2C - s[0x21], 200, 0x37, 0, 0x80, 0x28, 0, 0xE8, 0x80, 0x28, alpha,
                  2, 0);
    func_001ABEA0(pack, s[0x21] + 0x2B, 0x14E, 0x37, 0, 0x80, 0x28, 0, 0x110, 0x80, 0x28, alpha,
                  2, 0);
    func_002B5870(pack, 1, 8, 0x9D, 0, 0x1F0, 8, alpha, 2);
    func_001ABEA0(pack, 0x2C - s[0x22], 200, 0x5F, 0, 0x80, 0x24, 0, 0, 0x80, 0x24, alpha, 2, 0);
    func_001ABEA0(pack, s[0x22] + 0x2B, 0x14E, 0x5F, 0, 0x80, 0x24, 0, 0x24, 0x80, 0x24, alpha,
                  2, 0);
    func_002B5870(pack, 1, 8, 0x5D, 0, 0x1F0, 8, alpha, 2);

    func_001ABE40(pack, 0x34, 0x9F, 0x98, 0, 0xC0, 0xA0, alpha, 2, 0);
    for (i = 0; i < 2; i++)
        func_002B6120(pack, 0x43, 0xD, 0xC6 + i * 0x1A, 0x96, 0x1C, i, *(int *)(s + i * 4), 2, 0,
                      alpha);
    for (i = 0; i < 6; i++)
        func_002B6120(pack, 0x43, 0x15A, 0xA8 + i * 0x1A - -(i % 3 == 2), 0x96, 0x1C, i + 2,
                      *(int *)(s + 8 + i * 4), 2, 0, alpha);
    return 0;
}

/* 0x002B9190, 0x1D0 bytes, matching. Options page 10: the frame, the list box and the eight settings rows
 * (words s[0..7]; row `cursor` highlighted), plus the choice window (func_002B9040 with `choice`)
 * when `open` is 1. Returns 0. */
int func_002B9190(u8 *pack, u8 *s, u8 cursor, int choice, int open)

{
    int i;

    func_001ABE40(pack, 0x36, 0xA8, 0xAF, 0, 0xB0, 0x80, 0x80, 2, 0);
    func_001ABE40(pack, 0x34, 0x9F, 0x98, 0, 0xC0, 0xA0, 0x80, 2, 0);
    for (i = 0; i < 2; i++)
        func_002B6120(pack, 0x43, 0xD, 0xC6 + i * 0x1A, 0x96, 0x1C, i, *(int *)(s + i * 4), 2,
                      i == cursor, 0x80);
    for (i = 0; i < 6; i++)
        func_002B6120(pack, 0x43, 0x15A, 0xA8 + i * 0x1A - -(i % 3 == 2), 0x96, 0x1C, i + 2,
                      *(int *)(s + 8 + i * 4), 2, i + 2 == cursor, 0x80);
    if (open == 1)
        func_002B9040(PS2_ADDR(pack), 0xB0, 0x5B, 0, 0xA0, 0xC8, 0x80, 2, choice);
    return 0;
}

extern short g_00441800[];               /* help texts by options page */

/* 0x002B9CC0, 0x0A8 bytes, matching. Shows the button help of options page `page`: help text from table
 * 0x441800 (0x4B..0x4E, -1 outside 0-13) and a second line by page (0x52-0x55, else -1); page 14
 * uses func_003762C0 instead. */
void func_002B9CC0(int page)
{
    int first = -1;
    int second = -1;

    if (page >= 0 && (u32)page < 0xE)
        first = g_00441800[page];
    switch (page) {
    case 5:
        second = 0x52;
        break;
    case 8:
        second = 0x53;
        break;
    case 6:
    case 9:
    case 10:
        second = 0x54;
        break;
    case 7:
        second = 0x55;
        break;
    case 14:
        func_003762C0();
        return;
    }
    func_00376100(first, second, -1);
}

/* 0x002B9F40, 0x0A8 bytes, matching. Quaternion product out = a * b (x, y, z, w):
 * out.xyz = a.xyz * b.w + b.xyz * a.w + a.xyz x b.xyz, out.w = a.w * b.w - a.xyz . b.xyz.
 * `out` may be `a` or `b`. */
void func_002B9F40(float *out, const float *a, const float *b)
{
    float p[4], q[4], r[4], w;

    v3_scale(p, b, a[3]);
    v3_scale(q, a, b[3]);
    v4_cross(r, a, b);
    w = a[3] * b[3] - v_dot(a, b);
    v4_add(out, p, q);
    v4_add(out, out, r);
    out[3] = w;
}

/* 0x002B9FF0, 0x148 bytes. The rotation matrix (4 x 4 floats, row-major, rest identity) of unit
 * quaternion `q` (x, y, z, w). */
void func_002B9FF0(float *m, const float *q)
{
    float c[3];   /* 2xy, 2yz, 2zx */
    float b[3];   /* 2wx, 2wy, 2wz */
    float a[3];   /* 2xx, 2yy, 2zz */
    int i, j, k;

    a[0] = 2.0f * q[0] * q[0];
    a[1] = 2.0f * q[1] * q[1];
    a[2] = 2.0f * q[2] * q[2];
    b[0] = 2.0f * q[3] * q[0];
    b[1] = 2.0f * q[3] * q[1];
    b[2] = 2.0f * q[3] * q[2];
    c[0] = 2.0f * q[0] * q[1];
    c[1] = 2.0f * q[1] * q[2];
    c[2] = 2.0f * q[2] * q[0];
    for (i = 0; i < 16; i++)
        m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    for (i = 0; i < 3; i++) {
        j = (i + 1) % 3;
        k = (i + 2) % 3;
        m[i * 4 + i] = m[i * 4 + i] - (a[j] + a[k]);
        m[j * 4 + i] = c[i] - b[k];
        m[k * 4 + i] = c[k] + b[j];
    }
}
