/*
 * battle_menu_marks.c - battle menu pieces: the post-battle result page (0x0028D0D0), the
 * on-screen test of a map point (0x0028EED0), the turning markers over the battle map's groups
 * and players (0x00292A90) and the arched ribbon drawn between two points (0x00293F90).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_BATTLE_MENU_MARKS_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
float func_00136E00(float y, float x);                /* atan2f */
float sqrtf(float x);
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* VU0 micro subroutine 0x70 */
void vu0_rot_x(float m[4][4], float a);                         /* VU0 micro subroutine 0x60 */
void vu0_rot_y(float m[4][4], float yaw);                       /* VU0 micro subroutine 0x70 */

/* Own functions, declared before use. */
void func_0028D0D0(u32 a, u32 b, int c, int d, int player, void *result);
int func_0028EED0(float *out, float *pos);
void func_00292A90(u8 *grid);
void func_00293F90(float *from, int *col_from, float *to, int *col_to);

#define MEM32(a) (*(int *)PS2_PTR(a))

#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm volatile { abs.s r, a }
    return r;
}
#else
float fabsf(float x);
#define f_abs(a) fabsf(a)
#endif

/* 0x0028D0D0, 0x4F4 bytes, matching. Draws a post-battle result page of `player`: two strip sprites, the
 * title and body chosen by the result kind of the player's officer (0x0035DE00: 0, 1 or 2; kind
 * 1 has two looks by the table byte), four button sprites, the officer's portrait/name lines,
 * then, once in mode 2 of 0x7729D0, the result text in a message window. Only `d` (a3) and
 * `player` (t0) are read; the other arguments are what the original caller passes. */
extern u8 g_00669D60[];
extern u64 g_0068F0F8_m[];
#define TEX_68F0F8_M (g_0068F0F8_m[0])
extern u8 g_00440620[], g_00440627[], g_0044062E[];
extern int g_004110E0_m[][4][2];
extern int g_007729D0_m[], g_007729D8_m[], g_007729FC_m[];
#define PAGE_SPRITE 0x3F61
#define MIN_M(a, b) ((a) > (b) ? (b) : (a))
void func_0028D0D0(u32 a, u32 b, int c, int d, int player, void *result)
{
    int side;               /* (left unset by the original for a player past 1) */
    int kind;               /* (and this one for an unknown result) */
    int i;
    u8 level;
    u8 rank;
    u8 *strip[2];
    char text[264];
    int officer;
    u8 *p;

    (void)a;
    (void)b;
    (void)c;
    (void)result;
#ifdef SW2E_PC
    side = 0;
    kind = 0;
#endif
    officer = *(int *)(g_00669D60 + player * 0x48 + 0x88);
    level = MIN_M((int)func_003DCB00(player) / 2, 6);
    rank = MIN_M((int)((u32)(u8)func_002F41E0(officer) >> 1), 6);
    for (i = 0; i < 2; i++) {
        strip[i] = func_00105860(func_00106C90(TEX_68F0F8_M, PAGE_SPRITE), 0);
        *(u64 *)(strip[i] + 0x18) = func_00106C90(TEX_68F0F8_M, PAGE_SPRITE);
    }
    p = strip[0];
    *(u64 *)(p + 0x20) = 0x3F80000080808080;
    *(u64 *)(p + 0x28) = 0x1D480008;
    *(u64 *)(p + 0x38) = 0x1D7805F8;
    *(u64 *)(p + 0x30) = (long long)(-0xA00 / (*(int *)PS2_PTR(0x70000154)) + 0x8000) << 0x10 | 0xFFFE00007E00;
    *(u64 *)(p + 0x40) = (long long)(-0x7E0 / (*(int *)PS2_PTR(0x70000154)) + 0x8000) << 0x10 | 0xFFFE00008400;
    p = strip[1];
    *(u64 *)(p + 0x20) = 0x3F80000080808080;
    *(u64 *)(p + 0x28) = 0x1D480608;
    *(u64 *)(p + 0x38) = 0x1D780678;
    *(u64 *)(p + 0x30) = (long long)(-0xA00 / (*(int *)PS2_PTR(0x70000154)) + 0x8000) << 0x10 | 0xFFFE00008400;
    *(u64 *)(p + 0x40) = (long long)(-0x7E0 / (*(int *)PS2_PTR(0x70000154)) + 0x8000) << 0x10 | 0xFFFE00009000;
    for (i = 0; i < 2; i++)
        func_00105900(strip[i], d);
    switch (func_0035DE00(officer)) {
    case 1:
        if (g_00440620[rank] < 10) {
            func_002D2A80(0, 0, g_00440620[rank], 0, 0, 0x80);
            kind = 0;
        } else {
            func_002D2A80(0, 0, g_00440620[rank], 0, 1, 0x80);
            kind = 1;
        }
        func_0028AD00(0, rank, level, player);
        break;
    case 0:
        func_002D2A80(0, 0, g_00440627[rank], 0, 2, 0x80);
        func_0028B1D0(0, rank, level, player);
        kind = 2;
        break;
    case 2:
        func_002D2A80(0, 0, g_0044062E[rank], 0, 3, 0x80);
        func_0028B730(0, rank, level, player);
        kind = 3;
        break;
    }
    /* four button sprites, (a, b) pairs of the kind */
    for (i = 0; i < 4; i++)
        func_002D67E0(i + 0x1A, g_004110E0_m[kind][i][0], g_004110E0_m[kind][i][1], 0, d, 0x80);
    func_002D16E0(0xE0, 0x38, 0, 0x80, 0, func_0035DE00(officer));
    func_002D32B0(0, 0, 0x80, 0, officer, kind);
    if (g_007729D0_m[0] == 2) {
        func_0028C4A0(0);
        g_007729FC_m[0] = 0;
    } else {
        func_0028C4A0(0);
    }
    if (g_007729D0_m[0] == 2 && g_007729D8_m[0] == 0) {
        func_0028CC20(rank, level, func_0035DE00(officer), text);
        if (player == 0)
            side = 0;
        else if (player == 1)
            side = 1;
        func_001AE9F0(0, text, 1);
        func_001AFC70(0, side);
        g_007729D8_m[0] = 1;
    }
}

#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;              /* the current camera */
#define MARK_CAMERA ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#define MARK_CAMERA g_0045D2C0
#endif

/* 0x0028EED0, 0xF0 bytes, matching. Converts the map point `pos` with 0x001911A0, projects it with the
 * camera matrix (+0x100 of the object at gp 0x45D2C0) and divides by w into `out`; returns 1 when
 * the screen point lies within 256 x 112 of the screen centre (2048, 2048). */
int func_0028EED0(float *out, float *pos)
{
    float v[4], w;

    func_001911A0(v, pos);
    v4_copy(out, v);
    m4_apply(out, MARK_CAMERA + 0x100, out);
    w = 1.0f / out[3];
    v4_scale(out, out, w);
    if (256.0f < f_abs(out[0] - 2048.0f))
        return 0;
    return !(112.0f < f_abs(out[1] - 2048.0f));
}

/* One turning marker: rows 0-2 of `base` turned about Y by `angle` (VU0 micro 0x70), placed at
 * `pos`, handed to 0x001FCAA0 with the drawing list `list`. As the original, row 3 is zeroed
 * (pos + -pos, w kept) before the turn and pos is added back after it. */
/* A 4 x 4 matrix, its rows and its 16 numbers. */
typedef union {
    float f[4];
    struct { float x, y, z, w; } s;
    struct { float r, g, b, a; } c;
} Row;
typedef union {
    float f[4][4];
    struct { Row x, y, z, w; } v;
    struct {
        float xx, xy, xz, xw, yx, yy, yz, yw;
        float zx, zy, zz, zw, wx, wy, wz, ww;
    } m;
} Mat;
typedef enum { NO, YES } Flag;
/* The two players' maps: the look byte. */
typedef struct {
    u8 unknown_0[0x283];
    struct { u8 f0 : 1, f1 : 1, f2 : 1, f3 : 5; } flags;    /* +0x283 */
    u8 unknown_284[0xC];
} PlayerMap;
extern PlayerMap g_0073DA20[];
extern u8 g_00693970[];
extern int g_0045D898_m[], g_00669F60_m[];
extern u32 g_006AA59C_m[];
/* The markers' lists: three counts, at +0x180 three lists of groups, at +0x2E8 the two players'
 * records (PS2 addresses). */
typedef struct {
    ps2ptr group[0x1E];
} MarkList;
#define MARK_COUNT(l) (((int *)grid)[l])
#define MARK_PLAYER(p) ((u8 *)PS2_PTR(((ps2ptr *)(grid + 0x2E8))[p]))
#define MARK_GROUP(l, i) ((u8 *)PS2_PTR(((MarkList *)(grid + 0x180))[l].group[i]))
#define UNIT_OBJECT(u) PS2_LOADP(u8 *, (u8 *)PS2_PTR(u) + 0x14)

#pragma push
#pragma inline_depth(8)
static inline Flag map_hidden(int p) { return g_0073DA20[p].flags.f2 == 0 ? NO : YES; }

/* The battle officer `k`; is it out of the battle (its +0xC word)? */
static inline u8 *mark_officer(int k)
{
    u8 *base = g_00693970 + k * 0xC0;

    return base + 0x100C0;
}

static inline int officer_out(u8 *o) { return (u8)(*(int *)(o + 0xC) != 0); }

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

static inline void place(Mat *m, float *at)
{
    m->m.wx = at[0];
    m->m.wy = at[1];
    m->m.wz = at[2];
    m->m.ww = at[3];
}

/* 0x00292A90, 0xCB4 bytes, matching. Draws the turning markers of the battle map (`grid`: three group
 * lists, counts at +0/+4/+8, PS2 addresses at +0x180 + list * 0x78): each shown group (not
 * flag 0x8000 at +0x84 nor 0x2000000 at +0x80, and 0x00291F10 gives 0) gets a marker at the
 * centre of its cell (bytes +0x46/+0x47, 1000 units per cell), turned by its +0x20 angle, in
 * drawing list 0xB (flags 0x30), `list` (flag 0x200) or list + 3. In scene 8 the players' units
 * (0x6AA59C, and 0x6AA5A0 when settings bit 0x669F60 & 2 is set) get one too (list 6), unless
 * their officer (grid +0x2E8 / +0x2EC) has a +0xC word; the original works out their turned
 * matrix but draws the unturned one. Nothing is drawn while bit 2 of a player's map flags
 * (0x73DCA3, 0x73DF33) is set. */
void func_00292A90(u8 *grid)
{
    float xy[2];
    Mat m;
    Mat t;
    Mat base = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f },
                   { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } } };
    float pos[4];
    int list, i;
    u32 unit;

    if (map_hidden(0) || map_hidden(1))
        return;
    for (list = 0; list < 3; list++) {
        for (i = 0; i < MARK_COUNT(list); i++) {
            u8 *g = MARK_GROUP(list, i);

            if ((*(u32 *)(g + 0x84) & 0x8000) || (*(u32 *)(g + 0x80) & 0x2000000))
                continue;
            if (func_00291F10(g, xy))
                continue;
            xy[0] = 1000.0f * (float)(int)MARK_GROUP(list, i)[0x46] + 500.0f;
            xy[1] = 1000.0f * (float)(int)MARK_GROUP(list, i)[0x47] + 500.0f;
            func_001911A0(pos, xy);
            m = base;
            place(&m, pos);
            turn_in_place(&t, &m, *(float *)(MARK_GROUP(list, i) + 0x20));
            if (*(u32 *)(MARK_GROUP(list, i) + 0x80) & 0x30)
                func_001FCAA0(0xB, (int)PS2_ADDR(&t));
            else if (*(u32 *)(MARK_GROUP(list, i) + 0x80) & 0x200)
                func_001FCAA0(list, (int)PS2_ADDR(&t));
            else
                func_001FCAA0(list + 3, (int)PS2_ADDR(&t));
        }
    }
    if (g_0045D898_m[0] != 8)
        return;
    if (!officer_out(mark_officer(*(int *)(MARK_PLAYER(0) + 0x14)))) {
        unit = g_006AA59C_m[0];
        if (unit != 0) {
            u8 *o = UNIT_OBJECT(unit);

            m = base;
            place(&m, (float *)(o + 0x40));
            turn_in_place(&t, &m, *(float *)(UNIT_OBJECT(unit) + 0x54));
            func_001FCAA0(6, (int)PS2_ADDR(&m));
        }
    }
    if (g_00669F60_m[0] & 2) {
        if (!officer_out(mark_officer(*(int *)(MARK_PLAYER(1) + 0x14)))) {
            unit = g_006AA59C_m[1];
            if (unit != 0) {
                u8 *o = UNIT_OBJECT(unit);

                m = base;
                place(&m, (float *)(o + 0x40));
                turn_in_place(&t, &m, *(float *)(UNIT_OBJECT(unit) + 0x54));
                func_001FCAA0(6, (int)PS2_ADDR(&m));
            }
        }
    }
}
#pragma pop

extern u8 g_007A1C30[];                  /* the camera: +0xC0 to the clip box, +0x100 to the screen */

/* A point outside the clip box. */
static inline Flag clip_off(const float *v)
{
    if (v[0] < -v[3] || v[0] > v[3])
        return YES;
    if (v[1] < -v[3] || v[1] > v[3])
        return YES;
    if (v[2] < -v[3] || v[2] > v[3])
        return YES;
    return NO;
}

static inline void set_point(float *v, float x, float y, float z)
{
    v[0] = x;
    v[1] = -y;
    v[2] = z;
    v[3] = 1.0f;
}

/* 0x00293F90, 0x538 bytes, matching. Adds to the scratchpad packet (0x70000158) a gouraud triangle strip
 * ribbon arched from `from` to `to`: 9 steps x 2 edges (1600 wide), height following a parabola
 * peaking 6000 above the middle, turned along the line (pitch, then yaw), colours blended from
 * `col_from` to `col_to` (RGBA ints). A vertex whose last three points had one outside the clip
 * volume gets the ADC bit (no drawing kick). */
void func_00293F90(float *from, int *col_from, float *to, int *col_to)
{
    float v[4], scr[4], clip[4];
    int fix[4], col[4];
    float m[16], d[4];
    u8 *cam = g_007A1C30;
    u8 *view = cam + 0x100, *box = cam + 0xC0;
    u32 *pk;
    float two;
    float wide;
    float pitch;
    float t;
    int j;
    int i;
    float left;
    float len;
    u32 mask;
    float eight;
    float y;
    float z;

    v4_sub(d, to, from);
    len = v_dist(d, PS2_PTR(0x700000C0));
    pitch = func_00136E00(-d[1], len);
    y = func_00136E00(d[0], d[2]);
    m4_unit(m);
    m4_turn_x(m, m, pitch);
    m4_turn_y(m, m, y);

    pk = PS2_LOADP(u32 *, PS2_PTR(0x70000158));
    *pk++ = 0x10000025;                     /* DMA cnt, 0x25 qwords */
    *pk++ = 0;
    *pk++ = 0x13000000;                     /* VIF FLUSHA */
    *pk++ = 0x50000025;                     /* VIF DIRECT 0x25 */
    *(u64 *)pk = 0x2022400000008012ULL;     /* GIF tag: 18 loops, PRIM 0x44, RGBAQ + XYZF2 */
    pk += 2;
    *(u64 *)pk = 0x41;
    pk += 2;

    mask = 0;
    left = -800.0f;
    wide = 1600.0f;
    two = 2.0f;
    eight = 8.0f;
    i = 0;
    for (; i < 9; i++) {
        z = len * (float)i / eight;
        j = 0;
        for (; j < 2; j++) {
            col[0] = (i * col_to[0] + col_from[0] * (8 - i)) / 8;
            col[1] = (i * col_to[1] + col_from[1] * (8 - i)) / 8;
            col[2] = (i * col_to[2] + col_from[2] * (8 - i)) / 8;
            col[3] = (i * col_to[3] + col_from[3] * (8 - i)) / 8;
            v[0] = wide * (float)j + left;
            v[2] = z;
            v[1] = -(6000.0f - 24000.0f * (z - len / two) * (z - len / two) / (len * len));
            v[3] = 1.0f;
            m4_apply(v, m, v);
            v4_add(v, v, from);
            v[3] = 1.0f;
            m4_apply(scr, view, v);
            v4_scale(scr, scr, 1.0f / scr[3]);
            v4_ftoi4(fix, scr);
            m4_apply(clip, box, v);
            *pk++ = col[0];
            *pk++ = col[1];
            *pk++ = col[2];
            *pk++ = col[3];
            if (clip_off(clip))
                mask |= 1;
            *pk++ = fix[0];
            *pk++ = fix[1];
            *pk++ = fix[2];
            if (mask & 7)
                *pk++ = 0xFFFFFFFF;
            else
                *pk++ = 0;
            mask <<= 1;
        }
    }
    PS2_STOREP(u32 *, PS2_PTR(0x70000158), pk);
}
