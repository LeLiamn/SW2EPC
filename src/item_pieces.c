/*
 * item_pieces.c - item detail windows (weapons, horses), the gauge-bar sprite packet, a gate
 * object's opening move, and three map-object effect classes: tumbling pieces, swinging parts
 * and rigid-body pieces.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_ITEM_PIECES_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#define SW2E_OWN_PROTO_func_002C4F40   /* the original callers set the size (f12) last */
#define SW2E_OWN_PROTO_func_002C5160   /* the same, and without its unused last argument */
#ifndef SW2E_PC
/* The original callers do not mask these results. */
#define SW2E_OWN_PROTO_func_003A0EC0
#define SW2E_OWN_PROTO_func_003A0F60
#define SW2E_OWN_PROTO_func_003A1070
/* They set the strength (f12) of these last. */
#define SW2E_OWN_PROTO_func_001FD4B0
#define func_002AEE90 func_002AEE90_strength_first
#define func_002BD770 func_002BD770_time_first
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_002AEE90
#undef func_002BD770
void func_001FD4B0(unsigned int, unsigned int, float *, float);
#define DRAW_1FD4B0(f, obj, id, m) func_001FD4B0(obj, id, m, f)
void func_002AEE90(int, int, float);
#define DRAW_2AEE90(f, k, mode) func_002AEE90(k, mode, f)
unsigned int *func_002BD770(unsigned char *, float *, float *, float);
#define THROW_2BD770(t, rec, pos, dir) func_002BD770(rec, pos, dir, t)
int func_003A0EC0(int);
int func_003A0F60(int);
int func_003A1070(int, int);
void func_002C4F40(char *, int, int, int, int, int, float);
#define TEXT_2C4F40(size, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, size)
void func_002C5160(char *, int, int, int, int, int, float);
#define TEXT_2C5160(size, s, x, y, w, h, a) func_002C5160(s, x, y, w, h, a, size)
#else
void func_002C4F40(float, char *, int, int, int, int, int);
#define TEXT_2C4F40(size, s, x, y, a, b, c) func_002C4F40(size, s, x, y, a, b, c)
void func_002C5160(float, char *, int, int, int, int, int, int);
#define TEXT_2C5160(size, s, x, y, w, h, a) func_002C5160(size, s, x, y, w, h, a, 0)
#define DRAW_1FD4B0(f, obj, id, m) func_001FD4B0(f, obj, id, PS2_ADDR(m))
#define DRAW_2AEE90(f, k, mode) func_002AEE90(f, k, mode)
#define THROW_2BD770(t, rec, pos, dir) func_002BD770(t, rec, pos, dir)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not in sw2e_protos.h (arguments as the machine code reads them). */
int func_001204B0(char *out, const char *format, ...);          /* sprintf */
void vu0_sincos(float a, float *s, float *c);                   /* VU0 micro subroutine 0x20 */
float vu0_cos(float a);                                         /* VU0 micro subroutine 0x10 */
float sqrtf(float x), fabsf(float x);

/* Own functions, declared before use. */
void func_002CFF50(int a, int tex, int x, int y, int w, int h, int layer, u8 *item, int mark,
                   int skip, int alt);
void func_002CFFD0(int a, int tex, int x, int y, int w, int h, int layer, u8 *item, int mark,
                   int skip, int alt, int id);
void func_002D3490(int x, int y, int z, int w, int h, int grey, int alpha, int layer, int kind,
                   u8 level, int extra);
void func_002DC650(u8 *part, int stage, float *m);
void func_002DC770(u8 *o, float *m);

#define W32(a) (*(u32 *)PS2_PTR(a))
#define F32(a) (*(float *)PS2_PTR(a))
#define FW(p, o) (*(float *)((u8 *)(p) + (o)))
#define UW(p, o) (*(u32 *)((u8 *)(p) + (o)))

#define PI_F 3.14159274f
#define TWO_PI_F 6.28318548f
#define HALF_PI_F 1.57079637f

/* m = the rows of m through a, in place (m4_mul with one matrix argument less). */
#ifndef SW2E_PC
static inline void m4_through(void *m, const void *a)
{
    void *row = m;

    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(row)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(m)
        addi $7, $7, -1
        addi row, row, 16
        addi m, m, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_through(m, a) m4_mul(m, a, m)
#endif

/* f_max / f_min whose first operand is evaluated first (the original's order here). */
#ifndef SW2E_PC
static inline float f_max_ba(float b, float a)
{
    float r;

    asm {
        max.s r, a, b
    }
    return r;
}

static inline float f_min_ba(float b, float a)
{
    float r;

    asm {
        min.s r, a, b
    }
    return r;
}
#define f_max_l(a, b) f_max_ba(b, a)
#define f_min_l(a, b) f_min_ba(b, a)
#else
#define f_max_l(a, b) f_max(a, b)
#define f_min_l(a, b) f_min(a, b)
#endif

/* a < b as 1 or 0. */
static inline int less(float a, float b)
{
    if (!(a < b))
        return 0;
    return 1;
}

/* Copies `n` floats from PS2 memory `a` (the scratchpad's identity matrix 0x70000000 or zero
 * vector 0x700000C0). */
static void spad_copy(float *d, u32 a, int n)
{
    int i;

    for (i = 0; i < n; i++)
        d[i] = F32(a + i * 4);
}

/* ---- item detail windows ---- */

#define TEXT_STYLE(o) W32(0x0056CCA0 + (o))
#define ITEM_NAME(k) ((const unsigned char *)PS2_PTR(W32(0x0042DC10 + (k) * 4)))
#define ITEM_BASE_LEVEL(k) (*(u8 *)PS2_PTR(0x00428138 + (k)))
#define LEVEL_FORMAT ((const char *)PS2_PTR(0x00442198))
#define MARK_IDS W32(0x0045CF50)   /* (small data) address of the two mark sprite ids in use */

/* The item's kind for its frame: 3 for item 0x78 (a horse?), else the weapon's level k % 4. */
static int item_kind(int k)
{
    return k == 0x78 ? 3 : k % 4;
}

/* The big name style: weight 6 on the four sides, 20 x 20 letters. */
static void big_name_style(void)
{
    TEXT_STYLE(4) = 6;
    TEXT_STYLE(8) = 6;
    TEXT_STYLE(0xC) = 6;
    TEXT_STYLE(0x10) = 6;
    TEXT_STYLE(0x20) = 0x41A00000;   /* 20.0f */
    TEXT_STYLE(0x24) = 0x41A00000;
}

/* Back to the normal style: weight 5, 16 x 16 letters. */
static void normal_style(void)
{
    TEXT_STYLE(0x20) = 0x41800000;   /* 16.0f */
    TEXT_STYLE(0x24) = 0x41800000;
    TEXT_STYLE(4) = 5;
    TEXT_STYLE(8) = 5;
    TEXT_STYLE(0xC) = 5;
    TEXT_STYLE(0x10) = 5;
}

/* The item's name at (x + 0x10, y + 8): plain big letters for kinds 0-2, outlined (0x002C5160)
 * for kind 3. */
static void item_name(int k, int x, int y, int layer)
{
    if ((u8)item_kind(k) < 3) {
        big_name_style();
        func_00146B40(ITEM_NAME(k), x + 0x10, y + 8, 0xBC, 0x14, layer, 0);
        normal_style();
    } else {
        TEXT_2C5160(20.0f, (char *)ITEM_NAME(k), x + 0x10, y + 8, 0xBC, layer, 0);
    }
}

/* 0x002CFB80, 0x398 bytes, matching. Draws the details window of item record `item` (0x14 bytes: +0 item
 * id, +1 value, +2.. skills, +0xA.. their levels, +0x12 skill count, +0x13 level bonus) at
 * (x, y) on layer `layer`: the window (func_002C7310), an "equipped" mark when `equipped` is 1,
 * the name, the kind's picture (from the four sprite handles at `tex`), two labels, the value,
 * the level ("%d"-like format at 0x442198: base level of the item + bonus) and the skill lines
 * (func_002CFA00) two per row. */
extern int g_0056CCA4_t[];
extern int g_0056CCA8_t[];
extern int g_0056CCAC_t[];
extern int g_0056CCB0_t[];
extern float g_0056CCC0_t[];
extern float g_0056CCC4_t[];
extern ps2ptr g_0042DC10_t[];
extern u8 g_00428138_t[];
extern char g_00442198_t[];
#define TEXT_COLOUR_T(c) (g_0056CCA4_t[0] = (c), g_0056CCA8_t[0] = (c), g_0056CCAC_t[0] = (c), g_0056CCB0_t[0] = (c))
#define TEXT_SIZE_T(s) (g_0056CCC0_t[0] = (s), g_0056CCC4_t[0] = (s))

/* As item_kind, inlined by the original. */
static inline u8 item_rank(u8 k)
{
    int r;

    if (k == 0x78)
        r = 3;
    else
        r = k % 4;
    return r;
}

/* As item_name, inlined by the original. */
static inline void draw_item_name(u8 *item, int x, int y, int layer)
{
    int k = item[0];

    if (item_rank(k) >= 3) {
        TEXT_2C5160(20.0f, (char *)PS2_PTR(g_0042DC10_t[k]), x + 0x10, y + 8, 0xBC, layer, 0);
    } else {
        TEXT_COLOUR_T(6);
        TEXT_SIZE_T(20.0f);
        func_00146B40((const u8 *)PS2_PTR(g_0042DC10_t[item[0]]), x + 0x10, y + 8, 0xBC, 0x14, layer, 0);
        TEXT_SIZE_T(16.0f);
        TEXT_COLOUR_T(5);
    }
}

void func_002CFB80(int a, u8 *tex, int x, int y, int layer, u8 *item, int equipped)
{
    char text[64];
    int i;

    func_002C7310(x, y, 0, 0xDC, 200, 0x80, layer);
    if (equipped == 1)
        func_001ABE40((u8 *)PS2_PTR(a), 0x2A, x + 0x9A, y - 0xF, 0, -1, -1, 0x80, layer, 0);
    draw_item_name(item, x, y, layer);
    func_002CBEC0(*(int *)(tex + item_rank(item[0]) * 4), x + 0x10, y + 0x20, 0, 0x68, 0x4E, layer, 0x80);
    func_002D6930(0, x + 0x7C, y + 0x20, 0, -1, -1, layer, 0x80);
    func_002CDD90(a, x + 0xB8, y + 0x1C, 0x18, 0x14, layer, item[1]);
    func_002D6930(1, x + 0x7C, y + 0x32, 0, -1, -1, layer, 0x80);
    func_001204B0(text, g_00442198_t, g_00428138_t[item[0]] + (signed char)item[0x13]);
    TEXT_2C4F40(16.0f, text, x + 0xAC, y + 0x44, layer, 0, 6);
    for (i = 0; i < item[0x12]; i++)
        func_002CFA00(a, x + 0x10 + (i % 2) * 0x50, y + 0x72 + (i / 2) * 0x14, 0, -1, -1, 0x80, 0,
                      item[2 + i], item[0xA + i], 1, 1);
}

/* 0x002CFF20, 0x2C bytes, matching. func_002CFF50 with `alt` 0. */
void func_002CFF20(int a, int tex, int x, int y, int w, int h, int layer, u8 *item, int mark,
                   int skip)
{
    func_002CFF50(a, tex, x, y, w, h, layer, item, mark, skip, 0);
}

/* 0x002CFF50, 0x38 bytes, matching. func_002CFFD0 for the item record `item` (id -1). */
void func_002CFF50(int a, int tex, int x, int y, int w, int h, int layer, u8 *item, int mark,
                   int skip, int alt)
{
    func_002CFFD0(a, tex, x, y, w, h, layer, item, mark, skip, alt, -1);
}

/* 0x002CFF90, 0x38 bytes, matching. Passes everything on to func_002CFFD0. */
void func_002CFF90(int a, int tex, int x, int y, int w, int h, int layer, u8 *item, int mark,
                   int skip, int alt, int id)
{
    func_002CFFD0(a, tex, x, y, w, h, layer, item, mark, skip, alt, id);
}

/* 0x002CFFD0, 0x568 bytes, matching. Item details window of size (w, h) at (x, y): the window, then
 * unless `skip` the same parts as func_002CFB80 for either the item record `item` (`id` < 0) or
 * the item `id` from the tables (value 0x003A0EC0, skills 0x003A0F60 / 0x003A1070 / 0x003A1180).
 * `alt` switches the mark ids (0x45CF48 instead of 0x45CF40, put back at the end) and draws the
 * two labels as sprites 0x12E / 0x12F of `a`; `mark` 1 draws the mark. */
extern short g_0045CF40_t[4];
extern short g_0045CF48_t[4];
extern ps2ptr g_0045CF50_t[1];

/* item_name for an item id, inlined by the original. */
static inline void draw_kind_name(int k, int x, int y, int layer)
{
    int r;

    if (k == 0x78)
        r = 3;
    else
        r = k % 4;
    if ((u8)r >= 3) {
        TEXT_2C5160(20.0f, (char *)PS2_PTR(g_0042DC10_t[k]), x + 0x10, y + 8, 0xBC, layer, 0);
    } else {
        TEXT_COLOUR_T(6);
        TEXT_SIZE_T(20.0f);
        func_00146B40((const u8 *)PS2_PTR(g_0042DC10_t[k]), x + 0x10, y + 8, 0xBC, 0x14, layer, 0);
        TEXT_SIZE_T(16.0f);
        TEXT_COLOUR_T(5);
    }
}

void func_002CFFD0(int a, int tex, int x, int y, int w, int h, int layer, u8 *item, int mark,
                   int skip, int alt, int id)
{
    char text[64];
    int k;
    int i;
    int n;

    if (alt != 0)
        g_0045CF50_t[0] = PS2_ADDR(g_0045CF48_t);
    else
        g_0045CF50_t[0] = PS2_ADDR(g_0045CF40_t);
    func_002C7310(x, y, 0, w, h, 0x80, layer);
    if (skip != 0)
        return;
    k = id < 0 ? item[0] : id;
    if (mark == 1)
        func_001ABE40((u8 *)PS2_PTR(a), *(short *)PS2_PTR(g_0045CF50_t[0]), x + 0x9A, y - 0xF, 0, -1, -1,
                      0x80, layer, 0);
    draw_kind_name(k, x, y, layer);
    func_002CDD40(tex, x + 0x10, y + 0x20, 0x68, 0x4E, layer, k & 0xFF);
    if (alt != 0)
        func_001ABE40((u8 *)PS2_PTR(a), 0x12E, x + 0x7C, y + 0x20, 0, -1, -1, 0x80, layer, 0);
    else
        func_002D6930(0, x + 0x7C, y + 0x20, 0, -1, -1, layer, 0x80);
    if (id < 0)
        func_002CDD90(a, x + 0xB8, y + 0x1C, 0x18, 0x14, layer, item[1]);
    else
        func_002CDD90(a, x + 0xB8, y + 0x1C, 0x18, 0x14, layer, func_003A0EC0(id));
    if (alt != 0)
        func_001ABE40((u8 *)PS2_PTR(a), 0x12F, x + 0x7C, y + 0x32, 0, -1, -1, 0x80, layer, 0);
    else
        func_002D6930(1, x + 0x7C, y + 0x32, 0, -1, -1, layer, 0x80);
    if (id < 0)
        func_001204B0(text, g_00442198_t, g_00428138_t[item[0]] + (signed char)item[0x13]);
    else
        func_001204B0(text, g_00442198_t, g_00428138_t[id]);
    TEXT_2C4F40(16.0f, text, x + 0xAC, y + 0x44, layer, 0, 6);
    if (id < 0) {
        for (i = 0; i < item[0x12]; i++)
            func_002CFA00(a, x + 0x10 + (i % 2) * 0x50, y + 0x72 + (i / 2) * 0x14, 0, -1, -1, 0x80,
                          layer, item[2 + i], item[0xA + i], 1, 1);
    } else {
        n = func_003A0F60(id);
        for (i = 0; i < n; i++) {
            int skill = func_003A1070(id, i);
            int level = func_003A1180(id, i);

            func_002CFA00(a, x + 0x10 + (i % 2) * 0x50, y + 0x72 + (i / 2) * 0x14, 0, -1, -1, 0x80,
                          layer, skill, level & 0xFF, 1, 1);
        }
    }
    if (alt != 0)
        g_0045CF50_t[0] = PS2_ADDR(g_0045CF40_t);
}

/* ---- the gauge bar sprite ---- */

extern int g_00442370[];               /* texture ids of the bar styles (- 0x3F53) */

#define BAR_TEX0 (*(u64 *)PS2_PTR(0x0068F0F8))
/* A line of the 480-line layout on the screen; GS positions (1/16 of a pixel). */
#define BAR_LINE(v) ((v) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define BAR_SX(x) (long long)((x) * 0x10 + 0x7000)
#define BAR_SY(y) (long long)((BAR_LINE(y) * 0x10 - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x7FFF + 1)

/* 0x002D3490, 0x324 bytes, matching. Draws a bar sprite of size (w, h) at (x, y), depth `z`, grey `grey`
 * and alpha `alpha` on layer `layer`: a GS packet (func_001050F0 / 0x00105230 / 0x00105860 /
 * 0x00105900) with the texture of the bar style (table 0x442370 by kind / 10, entry + 0x3F53),
 * a sprite from (x, y) to (x + w, y + h); then the gauge itself (func_002D37F0, scale w / 112)
 * one layer above. */
void func_002D3490(int x, int y, int z, int w, int h, int grey, int alpha, int layer, int kind,
                   u8 level, int extra)
{
    u8 *p, *q;
    int tex;
    u64 zz;
#ifndef SW2E_PC
    void func_002D37F0(float, int, int, int, int, int, int, int, u8, int, int);
#endif

    p = func_001050F0();
    *(u64 *)(p + 0x10) = 0x8000000044ULL;
    *(u64 *)(p + 0x18) = 0x43;
    func_00105230(p, layer);
    tex = g_00442370[kind / 10] + 0x3F53;
    q = func_00105860(func_00106C90(BAR_TEX0, tex), 0);
    *(u64 *)(q + 0x18) = func_00106C90(BAR_TEX0, tex);
    *(u64 *)(q + 0x20) = (long long)(int)(alpha & 0xFF) << 24 | 0x3F80000000808080ULL;
    *(u64 *)(q + 0x28) = 0xC081008;
    *(u64 *)(q + 0x38) = 0xD3816F8;
    zz = (long long)(0xFFFE - z) << 32;
    *(u64 *)(q + 0x30) = zz | (BAR_SX(x) | BAR_SY(y) << 16);
    *(u64 *)(q + 0x40) = zz | (BAR_SX(w + x) | BAR_SY(h + y) << 16);
    *(u64 *)(q + 0x20) = (u64)(u8)alpha << 24 | ((u64)(u8)grey << 16 | ((u64)(u8)grey | (u64)(u8)grey << 8))
                         | 0x3F80000000000000ULL;
    func_00105900(q, layer);
    func_002D37F0((float)w / 112.0f, x + 0xC, y + 1, z, grey, alpha, layer + 1, kind, level,
                  extra, 1);
}

/* 0x002D37C0, 0x2C bytes, matching. func_002D3490 with `level` as a byte and `extra` 0. */
void func_002D37C0(int x, int y, int z, int w, int h, int grey, int alpha, int layer, int kind,
                   int level)
{
    func_002D3490(x, y, z, w, h, grey, alpha, layer, kind, (u8)level, 0);
}

/* 0x002D5C90, 0x20 bytes, matching. func_002D37F0 with its last two arguments 0, 0. */
void func_002D5C90(float scale, int x, int y, int a, int b, int c, int layer, int skill, int level)
{
    func_002D37F0(scale, x, y, a, b, c, layer, skill, level, 0, 0);
}

/* 0x002D5CB0, 0x24 bytes, matching. func_002D37F0 with its last two arguments 1, 0. */
void func_002D5CB0(float scale, int x, int y, int a, int b, int c, int layer, int skill, int level)
{
    func_002D37F0(scale, x, y, a, b, c, layer, skill, level, 1, 0);
}

/* ---- a gate officer's moves ---- */

extern u8 g_00669DB8[], g_00669DD4[], g_00669F98[];
extern u8 g_006A3A30[];                  /* the officer records (0xC0 bytes each) */
extern u8 g_00442650[];                  /* where the effects of kind 0x23B start from */
extern float g_00424EE0[3];              /* the speeds of a gate officer's end of move */
extern u32 g_0045D2FC;                   /* (small data) PS2 address of the projectile records */
#define SPAD_SEED (*(u32 *)PS2_PTR(0x7000015C))      /* (scratchpad) the random seed */
#define RANDOM(n) ((SPAD_SEED = SPAD_SEED * 0x41C64E6D + 0x3039, (SPAD_SEED >> 16) & 0xFFFF) % (n))

/* The field setting read by the gates: entry 0x669DD4 (with two players, mode 2, the entry of
 * player slot 0x669F98 % 5). */
static inline int field_setting(void)
{
    return *(int *)g_00669DB8 != 2 ? *(int *)g_00669DD4 : ((int *)g_00669DD4)[*(int *)g_00669F98 % 5];
}

/* The officer record's goal (+0x38, +0x3C), given (+0x84 bit 4). */
static inline void set_goal(u8 *rec, float x, float z)
{
    FW(rec, 0x38) = x;
    FW(rec, 0x3C) = z;
    UW(rec, 0x84) |= 0x10;
}

/* An officer's fields used here. */
typedef struct {
    u8 x_00[0x10];
    u32 rec, unit;                       /* PS2 addresses of its record and its unit */
    u8 x_18[0x78 - 0x18];
    u16 wait;
    u8 x_7a[0xBC - 0x7A];
    u32 flags;
} Officer;

/* 0x002D73D0, 0x1F0 bytes, matching. Step of officer `o` (record at 0x6A3A30 + i * 0xC0) for map object
 * kind 0x23B: unless done (+0xBC bit 0x100000) or waiting (+0x78), clears its unit's +0x13C and
 * +0x1D0; the first time marks it (bit 0x10000, its +0x10 record +0x84 bit 2) and starts
 * func_00204D20; later, once its record has bit 0x40000, stops (func_00204D00), plays sound
 * 0x219 and throws an effect (func_002BD770, strength 3.0) from a random point of table 0x442650
 * (func_001911A0) towards the unit's level direction, then waits 0x96 frames. */
void func_002D73D0(u8 *o)
{
    Officer *q = (Officer *)o;

    if ((q->flags & 0x100000) == 0 && q->wait <= 0) {
        u8 *u = (u8 *)PS2_PTR(q->unit);

        UW(u, 0x13C) = 0;
        v4_copy(u + 0x1D0, PS2_PTR(0x700000C0));
        if ((q->flags & 0x10000) == 0) {
            q->flags |= 0x10000;
            UW(PS2_PTR(q->rec), 0x84) |= 2;
            func_00204D20(o);
        } else if (UW(PS2_PTR(q->rec), 0x84) & 0x40000) {
            float x, z;
            float pos[4], dir[4], off[2], *d;
            u8 *fx;

            func_00204D00(o, 1);
            func_002A6D20((o - g_006A3A30) / 0xC0, 0x219);
            x = FW(g_00442650 + RANDOM(10) * 8, 0);
            z = FW(g_00442650 + RANDOM(10) * 8, 4);
            off[0] = x;
            off[1] = z;
            func_001911A0(pos, off);
            d = dir;
            v4_sub(d, pos, (u8 *)PS2_PTR(q->unit) + 0x40);
            dir[1] = 0.0f;
            v4_normal(d, d);
            fx = (u8 *)THROW_2BD770(3.0f, (u8 *)PS2_PTR(g_0045D2FC) + 0xB50, pos, d);
            if (fx != 0)
                *(u16 *)(fx + 0x96) = ((u8 *)PS2_PTR(q->rec))[0x79];
            q->wait = 0x96;
        }
    }
}

/* 0x002D7630, 0x2B0 bytes, matching. Step of the gate officer `o` (map object kind 0x239): its record's
 * goal (+0x38 / +0x3C, chosen by the field setting and, for setting 5, record +0x41 < 8), flag
 * 0x10 of +0x84; at the goal (current +0x28, or +0x30 with +0x80 bit 0x20000) the move ends
 * (func_002D7230 with speed 0x424EE0 / 0x424EE8) and 1 is returned; else its unit walks to +0x20
 * (within 3.0) or one unit towards it (func_001660C0), func_00204CD0 0x30000000, bit 0x100000
 * of +0xBC, and 0 is returned. */
int func_002D7630(u8 *o)
{
    u8 *rec = PS2_LOADP(u8 *, o + 0x10), *u = PS2_LOADP(u8 *, o + 0x14), *cur, *goal, *w = u;
    float d[4], *p;

    if (field_setting() == 5) {
        if (rec[0x41] < 8)
            set_goal(rec, 54090.0f, 22750.0f);
        else
            set_goal(rec, 59090.0f, 57750.0f);
    } else {
        set_goal(rec, 60910.0f, 22250.0f);
    }
    goal = rec + 0x38;
    cur = UW(rec, 0x80) & 0x20000 ? rec + 0x30 : rec + 0x28;
    if (*(u64 *)cur != *(u64 *)goal) {
        p = d;
        v4_sub(p, o + 0x20, u + 0x40);
        if (v_distxz(p, PS2_PTR(0x700000C0)) < 3.0f) {
            func_001660C0(w, (float *)(o + 0x20));
        } else {
            v4_normal(p, p);
            v4_add(p, w + 0x40, p);
            func_001660C0(w, p);
        }
        func_00204CD0(o, 0x30000000);
        UW(o, 0xBC) |= 0x100000;
        return 0;
    }
    func_002D7230(field_setting() == 5 ? g_00424EE0[0] : g_00424EE0[2], o, u);
    return 1;
}

/* ---- effect class 0x442880: tumbling pieces ---- */

/* Piece records (free list at 0x45D614, link +0): +4 model id, +6 axis (height < depth), +7 has
 * moved, +8 parameters (gravity +0, spin damping +4, bounce +8, friction +0xC, mass factor
 * +0x10, life +0x14), +0xC time, +0x10 mass, +0x14 half height, +0x18 half width, +0x20
 * position, +0x30 / +0x34 / +0x38 angles, +0x40 velocity, +0x50 / +0x54 / +0x58 spins
 * (degrees per time unit). */
extern u32 g_0045D614;                   /* (small data) PS2 address of the first free piece record */

/* 0x002DBBB0, 0x104 bytes. Class start: takes a free piece record for the arguments at `arg`
 * (+0 parameters, +4 address of the model id) sized by the model's box (func_00207DC0); returns
 * its address, 0 when none is free or the model has no box. */
int func_002DBBB0(u8 *o, int arg)
{
    u8 *n = (u8 *)PS2_PTR(g_0045D614), *a, *box;
    float d[4];
    u32 par;
    int id;

    (void)o;
    if (n != 0) {
        a = (u8 *)PS2_PTR(arg);
        par = UW(a, 0);
        id = *PS2_LOADP(u16 *, a + 4);
        box = (u8 *)func_00207DC0(id);
        if (box == 0) {
            n = 0;
        } else {
            float *p;

            g_0045D614 = UW(n, 0);
            p = d;
            *(u16 *)(n + 4) = id;
            UW(n, 8) = par;
            UW(n, 0xC) = 0;
            v4_sub(p, box + 0x10, box);
            FW(n, 0x10) = d[2] * (d[1] * (FW(PS2_PTR(par), 0x10) * d[0]));
            n[6] = less(d[1], d[2]);
            {
                float one = 1.0f, half = 0.5f;

                FW(n, 0x14) = f_max_l(one, half * d[1]);
                FW(n, 0x18) = f_max_l(one, half * f_min_l(d[0], d[2]));
            }
            n[7] = 0;
        }
    }
    return PS2_ADDR(n);
}

static float wrap_angle(float a)
{
    if (PI_F < a)
        a -= TWO_PI_F;
    else if (a <= -PI_F)
        a += TWO_PI_F;
    return a;
}

/* 0x002DBCE0, 0x6EC bytes. Class step over `dt`: ends (1) when the piece's life is over; else
 * applies gravity, moves the piece against the walls (func_001F3340: a capsule of the piece's
 * turned size), spins it (damped), lands it on the ground (func_001F2BF0; impact sound
 * func_002B9E40 when crossing the ground) and on any contact bounces its velocity off the
 * summed contact normals (bounce, friction) and slows / rights its spins. Returns 0. */
int func_002DBCE0(float dt, u8 *o)
{
    u8 *n = (u8 *)PS2_PTR(UW(o, 0x10));
    float *p = (float *)PS2_PTR(UW(n, 8));
    float *pos = (float *)(n + 0x20), *vel = (float *)(n + 0x40), *spin = (float *)(n + 0x50);
    float *ang_a = 0, *ang_b = 0, *spin_a = 0, *spin_b = 0;
    float push[4], step[4], from[4], to[4], hit_pos[4], proj[4], tang[4];
    float s, cs, old_y, hh, ex, ez, k, lean, top, ground, floor_y, v, l2, dot;
    u32 req[16], probe[16];
    int hit = 0, c;

    FW(n, 0xC) += dt;
    if (!(FW(n, 0xC) < p[5]))
        return 1;
    if (n[6] == 1) {
        ang_a = (float *)(n + 0x38);
        ang_b = (float *)(n + 0x34);
    } else if (n[6] == 0) {
        ang_a = (float *)(n + 0x30);
        ang_b = (float *)(n + 0x34);
    }
    if (n[6] == 1) {
        spin_a = (float *)(n + 0x58);
        spin_b = (float *)(n + 0x54);
    } else if (n[6] == 0) {
        spin_a = (float *)(n + 0x50);
        spin_b = (float *)(n + 0x54);
    }
    spad_copy(push, 0x700000C0, 4);
    old_y = pos[1];
    vel[1] = 0.0f + vel[1] + p[0] * dt;
    for (c = 0; c < 3; c++)
        step[c] = vel[c] * dt;
    step[3] = vel[3];
    for (c = 0; c < 4; c++) {
        to[c] = pos[c] + step[c];
        from[c] = pos[c];
    }
    hh = FW(n, 0x14);
    from[1] += hh;
    to[1] += hh;
    vu0_sincos(*ang_a, &s, &cs);
    ez = hh * cs;
    ex = FW(n, 0x18) * s;
    req[0] = PS2_ADDR(from);
    req[1] = PS2_ADDR(to);
    req[2] = 0;
    FW(req, 0xC) = sqrtf(ex * ex + ez * ez);
    FW(req, 0x10) = 2.0f * hh;
    func_001F3340(PS2_ADDR(req), 0);
    if (n[7] == 1 || (req[6] & 0x4000) == 0) {
        if ((u8)req[6] != 0) {
            hit = 1;
            for (c = 0; c < 4; c++) {
                push[c] += FW(req, 0x30 + c * 4);
                pos[c] = FW(req, 0x20 + c * 4);
            }
        } else {
            for (c = 0; c < 4; c++)
                pos[c] = to[c];
        }
        pos[1] -= FW(n, 0x14);
        n[7] = 1;
    } else {
        vel[0] *= -1.0f;
        vel[1] *= -1.0f;
        vel[2] *= -1.0f;
        n[7] = 1;
    }
    k = 1.0f - p[1] * dt;
    spin[0] *= k;
    spin[1] *= k;
    spin[2] *= k;
    *ang_a += (PI_F * (*spin_a * dt)) / 180.0f;
    *ang_b += (PI_F * (*spin_b * dt)) / 180.0f;
    *ang_a = wrap_angle(*ang_a);
    *ang_b = wrap_angle(*ang_b);
    lean = FW(n, 0x14) * fabsf(vu0_cos(*ang_a));
    top = 10.0f + (pos[1] + lean);
    probe[0] = PS2_ADDR(pos);
    func_001F2BF0((u8 *)probe);
    ground = FW(probe, 0x14);
    if (old_y < ground && ground <= top) {
        v = (top - old_y) / dt;
        for (c = 0; c < 4; c++)
            hit_pos[c] = pos[c];
        hit_pos[1] = ground;
        func_002B9E40(FW(n, 0x10) * (v * v) * (1.0f - FW(n, 0xC) / p[5]), ((u8 *)probe)[4],
                      PS2_ADDR(hit_pos));
    }
    floor_y = FW(probe, 0x10);
    if (!(top < floor_y)) {
        hit = 1;
        for (c = 0; c < 4; c++)
            push[c] += FW(probe, 0x30 + c * 4);
        pos[1] = (floor_y - lean) - 10.0f;
    }
    if (hit) {
        l2 = push[0] * push[0] + push[1] * push[1] + push[2] * push[2];
        dot = push[0] * vel[0] + push[1] * vel[1] + push[2] * vel[2];
        for (c = 0; c < 4; c++) {
            proj[c] = push[c] * (dot / l2);
            tang[c] = vel[c] - proj[c];
        }
        for (c = 0; c < 4; c++) {
            proj[c] *= -p[2];
            tang[c] *= p[3];
            vel[c] = tang[c] + proj[c];
        }
        *spin_a *= 0.3f;
        *spin_b *= 0.5f;
        if (0.0f < *ang_a)
            *spin_a = 0.0f + *spin_a + 500.0f * (HALF_PI_F - *ang_a);
        else
            *spin_a = (0.0f + *spin_a) - 500.0f * (HALF_PI_F + *ang_a);
    }
    return 0;
}

/* 0x002DC3D0, 0x100 bytes, matching. Class draw: unless faded out (strength 0.8 * (1 - time / life)^2),
 * draws the piece's model turned by its angles +0x30 (about X) and +0x34 (about Y) at its
 * position, for the object's owner (+0x14) (func_001FD4B0). */
void func_002DC3D0(u8 *o)
{
    u8 *n = PS2_LOADP(u8 *, o + 0x10);
    float k = 1.0f - FW(n, 0xC) / FW(PS2_LOADP(u8 *, n + 8), 0x14), f = 0.8f * (k * k);

    if (f != 0.0f) {
        float m[16];

        {
            float a = FW(n, 0x30), *p = m;
            m4_turn_x(p, PS2_PTR(0x70000000), a);
        }
        m4_turn_y(m, m, FW(n, 0x34));
        m4_move(m, m, n + 0x20);
        DRAW_1FD4B0(f, UW(o, 0x14), *(u16 *)(n + 4), m);
    }
}

/* ---- swinging parts of map objects (table 0x412B50) ---- */

extern u8 g_00412B50[];

/* The pivot offset of model `id`: its box size times the swing scale (zero without a box). */
#define swing_pivot(c, id, tab)                         \
    do {                                                \
        u8 *b_ = (u8 *)func_00207DC0(id);               \
                                                        \
        if (b_ == 0) {                                  \
            v4_copy(c, PS2_PTR(0x700000C0));            \
        } else {                                        \
            float d_[4];                                \
                                                        \
            v4_sub(d_, b_ + 0x10, b_);                  \
            v4_mul(c, d_, tab);                         \
        }                                               \
    } while (0)

/* 0x002DC650, 0x11C bytes, matching. Matrix `m` of part `part` (+0 model id) at swing stage `stage`:
 * identity for stage 0, else the stage's matrix moved by the model's pivot offset. */
void func_002DC650(u8 *part, int stage, float *m)
{
    m4_unit(m);
    if ((u8)stage != 0) {
        u8 *tab = g_00412B50, *rec = tab + (u8)((u8)stage - 1) * 0x50 + 0x10;
        float c[4], *p;

        swing_pivot(c, *(u16 *)part, tab);
        p = m + 12;
        v4_sub(p, p, c);
        m4_move(m, rec, c);
    }
}

/* Row `o` of d = b + (a - b) * t. */
#define row_lerp(d, a, b, o, t)                                     \
    do {                                                            \
        u8 *d_ = (u8 *)(d) + (o), *a_ = (a) + (o), *b_ = (b) + (o); \
                                                                    \
        v4_lerp(d_, a_, b_, t);                                     \
    } while (0)

/* 0x002DC770, 0x380 bytes, matching. Matrix `m` of the swinging part of object `o` (+0x10 state: +4 time,
 * +0xC from-stage flag, +0xD stage; +0x18 the part: +0 model id, +0x10 position): a blend of the
 * stage's matrix with the previous stage's (or the identity) by a damped sine of the time,
 * moved by the pivot offset and the part's position. */
void func_002DC770(u8 *o, float *m)
{
    u8 *part = PS2_LOADP(u8 *, o + 0x18), *st = PS2_LOADP(u8 *, o + 0x10), *tab, *to, *from, *goal;
    float c[4], b[16], *p, t, a, s, f;

    func_00207DC0(*(u16 *)part);
    tab = g_00412B50;
    to = tab + (u8)(st[0xD] - 1) * 0x50 + 0x10;
    swing_pivot(c, *(u16 *)part, tab);
    m4_unit(m);
    p = m + 12;
    v4_sub(p, p, c);
    from = st[0xC] == 0 ? (u8 *)PS2_PTR(0x70000000) : tab + (st[0xD] - 2) * 0x50 + 0x10;
    goal = tab + (st[0xD] - 1) * 0x50 + 0x10;
    a = TWO_PI_F * FW(to, 0x40) * (t = FW(st, 4));
    a = a - TWO_PI_F * (float)(int)(0.5f + a / TWO_PI_F);
    a = f_min(f_max(a, -PI_F), PI_F);
    if (st[0xC] == st[0xD]) {
        s = f_sin(a);
        f = 1.0f + FW(to, 0x44) * s * v_sqrt(t / FW(to, 0x48));
    } else {
        s = f_sin(a);
        f = (1.0f + FW(to, 0x44) * s) * v_sqrt(t / FW(to, 0x48));
    }
    row_lerp(b, goal, from, 0, f);
    row_lerp(b, goal, from, 0x10, f);
    row_lerp(b, goal, from, 0x20, f);
    row_lerp(b, goal, from, 0x30, f);
    m4_move(m, b, c);
    m4_move(m, m, part + 0x10);
}

/* 0x002DCAF0, 0x1A8 bytes, matching. Draws map object `obj` (draw table 0x412490, strength `f`): each
 * part of its kind's part list (func_001FF120 / 0x001FF140, +4 count, parts from +0x30, next
 * 0x001FF230) not at stage 3 (func_00245DB0) at its swing matrix and position through the
 * object's matrix (func_001FD4B0); then, unless +0x69 bit 0x10, its sub-objects from +0x5A
 * (count +2 of the kind's list, func_002AEE90 mode 2), and its owned effects (func_002478E0). */
void func_002DCAF0(float f, u8 *obj)
{
    u32 kind = *(u16 *)(obj + 0x54);
    u8 *list = func_001FF140(func_001FF120(kind) & 0xFFFF), *part;
    u32 n = *(u16 *)(list + 4), i;
    int k, cnt;

    part = list + 0x30;
    for (i = 0; i < n; i++, part = func_001FF230(part)) {
        int stage = func_00245DB0(PS2_ADDR(obj), i) & 0xFF;

        if (stage != 3) {
            float m[16], *p;

            func_002DC650(part, stage, m);
            p = m;
            m4_move(p, p, part + 0x10);
            m4_through(p, obj);
            DRAW_1FD4B0(f, PS2_ADDR(obj), *(u16 *)part, m);
        }
    }
    if ((obj[0x69] & 0x10) == 0 && (k = obj[0x5A]) != 0xFF) {
        for (cnt = *(u16 *)(func_001FF140(kind) + 2); cnt > 0; cnt = (u16)(cnt - 1)) {
            DRAW_2AEE90(f, k, 2);
            k++;
        }
    }
    func_002478E0(f, PS2_ADDR(obj));
}

/* 0x002DCCA0, 0x9C bytes, matching. Class draw of a swinging part: its matrix (func_002DC770) through
 * the owner's (+0x14) matrix, drawn with the object's value +0x1C (func_001FD4B0). */
void func_002DCCA0(u8 *o)
{
    u8 *owner = PS2_LOADP(u8 *, o + 0x14), *part = PS2_LOADP(u8 *, o + 0x18);
    float m[16];

    func_002DC770(o, m);
    m4_through(m, owner);
    DRAW_1FD4B0(FW(o, 0x1C), PS2_ADDR(owner), *(u16 *)part, m);
}

/* ---- effect class 0x4428C0: rigid-body pieces ---- */

/* A rigid-body piece: its parameters, its state (+0x10 of the object) and the record of a step. */
typedef struct { float sound, life; u32 material, cls; } PieceArg;
typedef struct { u8 pad_00[4]; u16 model, pad_06; float time; ps2ptr arg; } PieceState;
typedef struct { u8 pad_000[0x110]; ps2ptr state, box; u32 material, cls; float sound, fade; u32 pad_128, value_12c; } PieceBody;

#ifndef SW2E_PC
/* (the original sees the float parameter last) */
#define PIECE_MOVE(dt, body) func_002BAE40(body, dt)
#define PIECE_GROUND(dt, body) func_002BAF90(body, 0, dt)
#else
#define PIECE_MOVE(dt, body) func_002BAE40(dt, body)
#define PIECE_GROUND(dt, body) func_002BAF90(dt, body, 0)
#endif

/* 0x002DCE20, 0xD4 bytes, matching. Class step over `dt` of a rigid-body piece (+0x10 state: +4 model id,
 * +8 time, +0xC parameters: +0 sound value, +4 life, +8 material, +0xC shape class; +0x10 body
 * state): ends (1) when its life is over; else runs a body record over its state (the model's
 * box, material, class, fade 1 - time / life): integrates it (func_002BAE40), ground contact
 * (func_002BAF90) and func_002BAF70. Returns 0. */
int func_002DCE20(float dt, u8 *o)
{
    PieceBody body;
    PieceState *n = (PieceState *)PS2_PTR(UW(o, 0x10));
    PieceArg *p = (PieceArg *)PS2_PTR(n->arg);
#ifndef SW2E_PC
    void func_002BAE40(u8 *body, float dt);
    int func_002BAF90(u8 *body, float *out, float dt);
#endif

    n->time += dt;
    if (!(n->time < p->life))
        return 1;
    body.state = PS2_ADDR((u8 *)n + 0x10);
    body.box = PS2_ADDR(func_00207DC0(n->model));
    body.material = p->material;
    body.cls = p->cls;
    body.fade = 1.0f - n->time / p->life;
    body.sound = p->sound;
    body.value_12c = 0;
    PIECE_MOVE(dt, (u8 *)&body);
    PIECE_GROUND(dt, (u8 *)&body);
    func_002BAF70(dt, (u8 *)&body);
    return 0;
}
