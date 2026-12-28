/*
 * menu_windows_cams.c - sliding-window drawers of the pre-battle / shop / Empire menus (item, skill,
 * mount and setting lists), the officer list window wrappers, the free camera turn, the battle
 * cameras' replay placement (weapon motion views, kill shots), a 3D sound slot set-up and the
 * sound point table.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MENU_WINDOWS_CAMS_C
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_002CFB80(int a, u8 *b, int x, int y, int z, u8 *item, int equipped);
void func_002CEF60(int x, int y, int z, int w, int h, int alpha, int layer, u8 cursor,
                   int officer, int moving, int a, int b);
void func_002969B0(int x, int y, int z, int w, int alpha, int layer, u8 *map, int a, int moving);
void func_00296F20(int x, int y, int z, int w, int alpha, int layer, u8 *map, int a, int moving);
void func_00299B90(int x, int y, int z, int w, int layer, int kind, u8 *list, int count,
                   int shown, u8 cursor, u8 top, int page, u8 alpha);
void func_0029DF20(float angle, float *m, float *axis);   /* rotation about `axis` into m */
/* Window animation state of the menu pages (battle_menu_draw.c). */
#define WIN_MOVING (*(int *)PS2_PTR(0x00772D54))    /* a page's window is still moving */
#define WIN_ROWS (*(u32 *)PS2_PTR(0x00772D48))      /* list rows shown so far, times 2 */
#define WIN_REC(a) PS2_PTR(a)                       /* a window's animation record */

/* Steps window record `rec` (func_001AE550: position pos[4], alpha), keeping WIN_MOVING set while
 * any window of the page still moves. */
#define WIN_STEP(rec) (WIN_MOVING = func_001AE550(1.0f, WIN_REC(rec), pos, &alpha, 0) == 0 || WIN_MOVING != 0)

/* The LCG random (scratchpad 0x7000015C). */
#define SEED (*(u32 *)PS2_PTR(0x7000015C))

/* A ray (or swept sphere) test against the scenery (func_001F3930). */
typedef struct {
    SW2E_PFIELD(float *) from;
    SW2E_PFIELD(float *) to;
    SW2E_PFIELD(void *) who;
    float radius;
    float range;
    u32 pad;
    u32 result;              /* +0x18: low byte hit, bit 0x100 a soft hit */
    float height;            /* +0x1C: the ceiling met */
    float hit[4];            /* +0x20 */
    float normal[4];         /* +0x30 */
} Ray;

/* A ground probe (func_001F2BF0): the area under a point. */
typedef struct {
    SW2E_PFIELD(float *) pos;
    u32 pad[6];
    u8 area;                 /* +0x1C */
    u8 pad2[0x23];
} Probe;

/* The list windows' globals (separate symbols: the original reaches each through its own lui). */
extern int g_00772D54_l[];              /* (= WIN_MOVING) */
extern u32 g_00772D48_l[];              /* (= WIN_ROWS) */
extern u8 g_00772A10_l[];               /* the page's window records (rows from +0x118) */
extern u8 g_00772BF0_l[];
extern u8 g_00772B14_l[];
extern u8 g_00772C18_l[];

/* 0x0029BEC0, 0x278 bytes, matching. Draws an item list window (list of 0x14-byte entries, +0x50 count,
 * +0x51 the equipped one): rows slide in two frames apart (one more each call), each row
 * (func_002CF370) marked equipped / selected; then the selected entry's details (func_002CFB80)
 * and, unless `extra` is 0xFF, a side box (func_0029BDC0). */
void func_0029BEC0(void *a, u8 *b, u8 sel, u8 extra, u8 *list)
{
    short pos[4];
    u8 alpha;
    u8 equipped;
    u8 rows;
    int i;
    int r;
    int cur;
    int eq;
#ifndef SW2E_PC
    void func_0029BDC0(int, int, int, int, int, int, int, u8, int);
#endif

    equipped = list[0x51];
    g_00772D54_l[0] = 0;
    rows = g_00772D48_l[0] >> 1;
    if (rows < list[0x50])
        g_00772D48_l[0] = g_00772D48_l[0] + 1;
    for (i = 0; i < rows; i++) {
        cur = i == sel;
        eq = i == equipped;
        r = !(func_001AE550(1.0f, g_00772A10_l + i * 0x14 + 0x118, pos, &alpha, 0) != 0);
        g_00772D54_l[0] = r != 0 || g_00772D54_l[0] != 0;
        func_002CF370(PS2_ADDR(a), b, pos[0], pos[1], 0xE8, 0x18, 0, list + i * 0x14,
                      eq, cur);
    }
    r = !(func_001AE550(1.0f, g_00772BF0_l, pos, &alpha, 0) != 0);
    g_00772D54_l[0] = r != 0 || g_00772D54_l[0] != 0;
    func_002CFB80(PS2_ADDR(a), b, pos[0], pos[1], 0, list + sel * 0x14, sel == equipped);
    if (extra != 0xFF) {
        r = !(func_001AE550(1.0f, g_00772B14_l, pos, &alpha, 0) != 0);
        g_00772D54_l[0] = r != 0 || g_00772D54_l[0] != 0;
        func_0029BDC0(pos[0], pos[1], 0, pos[2], pos[3], 0, alpha, extra, r);
    }
}

/* The skill page's window records (separate symbols: the original reaches each through its own lui). */
extern u8 g_00772CB8_r[];
extern u8 g_00772CA4_r[];
extern u8 g_00772CCC_r[];

/* 0x0029C140, 0x190 bytes, matching. Draws officer `officer`'s skill windows: three sliding windows
 * (func_002CE8B0, func_002CEF60, func_002CE1B0) with the cursor row `cursor`. */
void func_0029C140(u32 officer, u8 cursor, int a)
{
    short pos[4];
    u8 alpha;
    int r;

    r = !(func_001AE550(1.0f, (void *)g_00772CB8_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r;
    func_002CE8B0(pos[0], pos[1], 0, pos[2], pos[3], alpha, 0, cursor, officer, r, a, 0);
    r = !(func_001AE550(1.0f, (void *)g_00772CA4_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r != 0 || WIN_MOVING != 0;
    func_002CEF60(pos[0], pos[1], 0, pos[2], pos[3], alpha, 0, cursor, officer, r, a, 0);
    r = !(func_001AE550(1.0f, (void *)g_00772CCC_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r != 0 || WIN_MOVING != 0;
    func_002CE1B0(pos[0], pos[1], pos[2], pos[3], alpha, 0, officer, cursor, r, a, 0);
}

/* 0x0029C2D0, 0x190 bytes, matching. The same windows as func_0029C140 with `a` passed one argument later
 * (a 0 before it) to each drawer. */
void func_0029C2D0(u32 officer, u8 cursor, int a)
{
    short pos[4];
    u8 alpha;
    int r;

    r = !(func_001AE550(1.0f, (void *)g_00772CB8_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r;
    func_002CE8B0(pos[0], pos[1], 0, pos[2], pos[3], alpha, 0, cursor, officer, r, 0, a);
    r = !(func_001AE550(1.0f, (void *)g_00772CA4_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r != 0 || WIN_MOVING != 0;
    func_002CEF60(pos[0], pos[1], 0, pos[2], pos[3], alpha, 0, cursor, officer, r, 0, a);
    r = !(func_001AE550(1.0f, (void *)g_00772CCC_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r != 0 || WIN_MOVING != 0;
    func_002CE1B0(pos[0], pos[1], pos[2], pos[3], alpha, 0, officer, cursor, r, 0, a);
}

/* 0x0029C460, 0x22C bytes, matching. Draws the mount list window (list +4 count, +5 + player the player's
 * mount, entries from +0): rows slide in as in func_0029BEC0 (func_002D0540, marked when it is
 * the player's mount / the selection), then the selected mount's details (func_002D07E0 with its
 * record from func_0019FBC0). */
void func_0029C460(void *a, void *b, u8 sel, int player, u8 *list)
{
    short pos[4];
    u8 alpha;
    u8 rows;
    int i;
    int r;
    int cur;
    int eq;

    g_00772D54_l[0] = 0;
    rows = g_00772D48_l[0] >> 1;
    if (rows < list[4])
        g_00772D48_l[0] = g_00772D48_l[0] + 1;
    for (i = 0; i < rows; i++) {
        cur = i == sel;
        eq = list[player + 5] == list[i];
        r = !(func_001AE550(1.0f, g_00772A10_l + i * 0x14 + 0x118, pos, &alpha, 0) != 0);
        g_00772D54_l[0] = r != 0 || g_00772D54_l[0] != 0;
        func_002D0540(PS2_ADDR(a), PS2_ADDR(b), 0, pos[0], pos[1], 0, 0x118, 0x18, 0x80, 0,
                      list[i], eq, cur, 1);
    }
    r = !(func_001AE550(1.0f, g_00772C18_l, pos, &alpha, 0) != 0);
    g_00772D54_l[0] = r != 0 || g_00772D54_l[0] != 0;
    /* (the header declares the 5th argument u8 *: it is the window's y, an int) */
    eq = list[player + 5] == list[sel];
    func_002D07E0(PS2_ADDR(a), PS2_ADDR(b), 0, pos[0], pos[1], 0, list[sel], 1,
                  (u32 *)func_0019FBC0(list[sel]), eq);
}

/* The map page's window records (separate symbols: the original reaches each through its own lui). */
extern u8 g_00772C68_r[];
extern u8 g_00772C7C_r[];
extern u8 g_00772C54_r[];

/* 0x0029C690, 0x164 bytes, matching. Draws the map page's three sliding windows (func_002969B0,
 * func_00296F20, func_002966E0) for map `map`. */
void func_0029C690(u8 *map, u8 *frame, int a)
{
    short pos[4];
    u8 alpha;
    int r;

    (void)frame;
    r = !(func_001AE550(1.0f, (void *)g_00772C68_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r;
    func_002969B0(pos[0], pos[1], 0, pos[2], alpha, 0, map, a, r);
    r = !(func_001AE550(1.0f, (void *)g_00772C7C_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r != 0 || WIN_MOVING != 0;
    func_00296F20(pos[0], pos[1], 0, pos[2], alpha, 0, map, a, r);
    r = !(func_001AE550(1.0f, (void *)g_00772C54_r, pos, &alpha, 0) != 0);
    WIN_MOVING = r != 0 || WIN_MOVING != 0;
    func_002966E0(map, pos[0], pos[1], 0, pos[2], pos[3], 0, alpha, r);
}

/* 0x0029C800, 0x0A8 bytes, matching. The officer list window (func_00298A00) of list kind st[0]: counts at
 * base + kind * 4, lists of 0x78 bytes from base + 0x180; at most 11 rows; cursor st[2], top
 * st[1], page arrows st[3], the map marker unless st[4]. */
void func_0029C800(int a, u8 *base, u8 *st)
{
    int kind = st[0];
    int count = *(int *)(base + kind * 4);

    (void)a;
    func_00298A00(0, 0x3C, 0, 0x98, 0, (u8)kind, base + (u8)kind * 0x78 + 0x180, count,
                  count < 11 ? count : 11, st[2], st[1], st[3], 0x80, st[4] == 0, 1);
}

/* 0x0029C8B0, 0x80 bytes, matching. The officer list window of state `p` (+0xC kind, +0xD top, +0xE cursor,
 * +0xF page, +0x10 list, +0x34 count): no map marker. */
void func_0029C8B0(u8 *p)
{
    int count = p[0x34];
    u8 *w = p + 0xC;

    func_00298A00(0, 0x3C, 0, 0x98, 0, w[0], w + 4, count, count < 11 ? count : 11,
                  w[2], w[1], w[3], 0x80, 1, 0);
}

/* 0x0029C930, 0x74 bytes, matching. Another list window (func_00299B90) of state `p` (+0x38 kind, +0x39
 * top, +0x3A cursor, +0x3B page, +0x3C list, +0x50 count). */
void func_0029C930(u8 *p)
{
    int count = p[0x50];
    u8 *w = p + 0x38;

    func_00299B90(0, 0x3C, 0, 0x98, 0, w[0], w + 4, count, count < 11 ? count : 11,
                  w[2], w[1], w[3], 0x80);
}

/* 0x0029D430, 0x7C bytes. The five setting slots of state `st` (slot k shows value
 * st[0xD + st[3 + k]], or 10 when st[3 + k] is 9 or more) drawn by func_0029AE90 with cursor
 * st[1]. */
void func_0029D430(int x, int y, int z, int w, u8 *st, int active)
{
    u8 vals[5];
    u8 *d = vals;
    u32 k;

    for (k = 0; k < 5; k++) {
        u32 v = st[k + 3];

        if (v < 9)
            *d = st[v + 0xD];
        else
            *d = 10;
        d++;
    }
    func_0029AE90(x, y, z, w, vals, 5, st[1], (int *)0, active);
}

/* 0x0029D4B0, 0x68 bytes. The nine values st[0xD..0x15] drawn by func_0029ABA0 with cursor
 * st[2]. */
#pragma push
#pragma opt_unroll_loops on
void func_0029D4B0(int x, int y, int z, int w, u8 *st)
{
    u8 vals[9];
    u8 *d = vals;
    u32 k;

    for (k = 0; k < 9; k++)
        *d++ = st[k + 0xD];
    func_0029ABA0(x, y, z, w, vals, 9, st[2], (int *)0, 1);
}
#pragma pop

/* The settings page's window records and help text state, as separate symbols here (the
 * original reaches each through its own lui). */
extern int g_00772D54_m[];               /* (= WIN_MOVING) */
extern u8 g_00772DC0_r[];
extern u8 g_00772DAC_r[];
extern u8 g_00772D30_r[];

/* 0x0029D520, 0x1D0 bytes, matching. Draws the settings page of state `st` (st[0]: 0 choosing a slot,
 * 1 choosing a value): the slots, the value list while choosing one, the picture of the value
 * under the cursor (func_0029B1C0), a help box once the window has arrived (when func_0029D210
 * says so) and the bottom window (func_003B4740). */
void func_0029D520(int a, u8 *b, u8 *st, void *d)
{
    short pos[4];
    u8 alpha;
    u32 slot;
    u32 v;

    (void)a;
    (void)b;
    (void)d;
    g_00772D54_m[0] = 0;
    g_00772D54_m[0] = (!(func_001AE550(1.0f, (void *)g_00772DC0_r, pos, &alpha, 0) != 0)) != 0 || g_00772D54_m[0] != 0;
    func_0029D430(pos[0], pos[1], 0, 0, st, st[0] == 0);
    if (st[0] == 1)
        func_0029D4B0(0xA5, 0x40, 0, 0, st);
    if (st[0] == 0) {
        if (st[1] < 5)
            slot = st[st[1] + 3];
        else
            slot = 0xFF;
    } else {
        slot = st[2];
    }
    v = slot == 0xFF ? 10 : st[slot + 0xD];
    if (v < 10)
        func_0029B1C0(0x160, 0x68, 0, 0, v, 0, 1, 1, 1, 0);
    if (!(!(func_001AE550(1.0f, (void *)g_00772DAC_r, pos, &alpha, 0) != 0) != 0) && func_0029D210(st) != 0) {
        alpha = func_002C5AE0(g_00772D30_r);
        func_002C65C0(-0x3C, 300, 0x100, 0x20, 0, alpha);
    }
    func_003B4740(pos[0], pos[1], 0, 0, func_0029D210(st), 0);
}

/* ---- The battle cameras ---- */

#ifdef SW2E_PC
extern int g_00669DB8;                   /* the battle mode (4 and 2: no ground tests) */
#else
extern int g_00669DB8[];                 /* (reached with lui) */
#define g_00669DB8 (g_00669DB8[0])
#endif
extern float g_00424D00[];               /* straight up */
extern float g_00440C10[];               /* a kill shot's first direction */
extern int g_0045D2A8, g_0045D2C8;       /* (small data) */
extern u16 g_00411B60[][5];              /* frames of the weapon kinds' replay views (0xFFFF = none) */
extern u8 g_005B5060[][0xD0];            /* the weapon kinds (+0x70: 3 motion views of 0x20) */

#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm volatile { abs.s r, a }
    return r;
}
#else
#define f_abs(a) __builtin_fabsf(a)
#endif

/* A ray test from `a` to `b` for any unit (three stores in the original's order). */
#define RAY_TEST(r, a, b, how_far) do {                                 \
        SW2E_PSET((r).from, a);                                         \
        SW2E_PSET((r).who, 0);                                          \
        SW2E_PSET((r).to, b);                                           \
        (r).radius = 30.0f;                                             \
        (r).range = (how_far);                                          \
        func_001F3930((u8 *)&(r));                                      \
    } while (0)

/* Point `p` no lower than height `h` (Y goes down). */
static inline void keep_under(float *p, float h)
{
    if (!(p[1] <= h))
        p[1] = h;
}

/* 0x0029E070, 0x2F8 bytes, matching. Turns free camera `cam` (eye +0x1C0, target +0x1D0) about its target:
 * move[2] degrees up / down about the flat side axis, move[0] * 2 degrees about Y. Unless the
 * battle mode is 4 or 2, the eye stays 60 above the ground, and when the way there meets a soft
 * ceiling (func_001F3930 flag 0x100) in the target's area the eye rises at most 6 per call up to
 * that ceiling. */
void func_0029E070(u8 *cam, float *move)
{
    float *eye = (float *)(cam + 0x1C0);
    float off[4], side[4], ahead[4], m[4][4], pos[4], old[4];
    float h;

    v4_copy(old, eye);
    v4_sub(off, eye, cam + 0x1D0);
    v4_sub(ahead, cam + 0x1D0, eye);
    ahead[1] = 0.0f;
    v4_cross(side, ahead, g_00424D00);
    v4_cross(ahead, g_00424D00, side);
    v4_normal(side, side);
    v4_normal(ahead, ahead);
    func_0029DF20(-0.017453292f * move[2], m[0], side);
    {
        float turn = 0.034906585f * move[0];

        m4_turn_y(m, m, turn);
    }
    m4_apply(off, m, off);
    v4_add(pos, cam + 0x1D0, off);
    if (g_00669DB8 == 4 || g_00669DB8 == 2)
        h = 0.0f;
    else
        h = func_0029DEF0(pos, 0);
    keep_under(pos, h - 60.0f);
    if (g_00669DB8 != 4 && g_00669DB8 != 2) {
        Ray r;

        RAY_TEST(r, old, pos, 100.0f);
        if ((r.result & 0x100) != 0) {
            Probe p;
            float over[4];
            u8 area;

            v4_copy(over, pos);
            over[1] += 100.0f;
            SW2E_PSET(p.pos, over);
            func_001F2BF0((u8 *)&p);
            area = p.area;
            SW2E_PSET(p.pos, (float *)(cam + 0x1D0));
            func_001F2BF0((u8 *)&p);
            if (area == p.area)
                pos[1] = f_min(6.0f + old[1], r.height);
        }
    }
    v4_copy(cam + 0x1C0, pos);
}

/* The replay view kind of weapon motion id `id` (func_001BE9B0). */
static inline int view_kind(int id)
{
    switch (id) {
    case 0x633: return 0x0;
    case 0x635: return 0x1;
    case 0x637: return 0x2;
    case 0x639: return 0x3;
    case 0x63B: return 0x4;
    case 0x63D: return 0x5;
    case 0x63F: return 0x6;
    case 0x641: return 0x7;
    case 0x643: return 0x8;
    case 0x645: return 0x9;
    case 0x647: return 0xA;
    case 0x649: return 0xB;
    case 0x64B: return 0xC;
    case 0x64D: return 0xD;
    case 0x64F: return 0xE;
    case 0x651: return 0xF;
    case 0x653: return 0x10;
    case 0x655: return 0x11;
    case 0x657: return 0x12;
    case 0x659: return 0x13;
    case 0x65B: return 0x14;
    case 0x65D: return 0x15;
    case 0x65F: return 0x16;
    case 0x661: return 0x17;
    case 0x663: return 0x18;
    case 0x665: return 0x19;
    case 0x433: return 0x3E;
    case 0x435: return 0x3F;
    case 0x437: return 0x40;
    case 0x439: return 0x41;
    case 0x43B: return 0x42;
    case 0x43D: return 0x43;
    case 0x43F: return 0x44;
    case 0x441: return 0x45;
    case 0x443: return 0x46;
    case 0x445: return 0x47;
    case 0x447: return 0x48;
    case 0x449: return 0x49;
    case 0x44B: return 0x4A;
    case 0x44D: return 0x4B;
    case 0x44F: return 0x4C;
    case 0x451: return 0x4D;
    case 0x453: return 0x4E;
    case 0x455: return 0x4F;
    case 0x457: return 0x50;
    case 0x459: return 0x51;
    case 0x45B: return 0x52;
    case 0x45D: return 0x53;
    case 0x45F: return 0x54;
    case 0x461: return 0x55;
    case 0x463: return 0x56;
    case 0x465: return 0x57;
    case 0x467: return 0x58;
    case 0x469: return 0x59;
    case 0x46B: return 0x5A;
    case 0x46D: return 0x5B;
    case 0x46F: return 0x5C;
    case 0x471: return 0x5D;
    case 0x473: return 0x5E;
    case 0x475: return 0x5F;
    case 0x477: return 0x60;
    case 0x479: return 0x61;
    case 0x47B: return 0x62;
    case 0x47D: return 0x63;
    case 0x47F: return 0x64;
    case 0x481: return 0x65;
    case 0x483: return 0x66;
    case 0x485: return 0x67;
    case 0x4A7: return 0x68;
    case 0x4A9: return 0x69;
    }
    return 0;
}

/* 0x0029E370, 0x4C bytes, matching. The view frame table row of replay view kind `param_1`
 * (0x3E-0x67 -> 0x1A.., 0x68 / 0x69 -> 0x44 / 0x45). (Moved here from gen_280000.c: the
 * original calls it as a file-local function.) */
static int func_0029E370(int param_1)
{
    if (!((param_1 < 0x3E) || (0x67 < param_1))) {
        param_1 = param_1 + -0x24;
    } else {
        if (param_1 == 0x68) {
            param_1 = 0x44;
        }
        else if (param_1 == 0x69) {
            param_1 = 0x45;
        }
    }
    return param_1;
}

/* 0x0029E3C0, 0x8A4 bytes, matching. Sets up camera `cam`'s replay of its unit's (+4) weapon motion: of
 * the kind's three motion views (0x005B5060 + kind * 0xD0 + view * 0x20 + 0x70) the first whose
 * eye and target at every listed frame (func_001479D0, placed by the unit's rotation +0x50 at its
 * position +0x40 on the ground) have a clear way between them and stay less than 50 under the
 * ground is chosen: +0x28 the view, +0x30 its time 0, +0xA0 / +0x90 the unit's rotation and
 * position. */
void func_0029E3C0(u8 *cam, u8 kind)
{
    u8 *unit = (u8 *)PS2_PTR(*(u32 *)(cam + 4));
    Ray r;
    float pos[4], rot[4], m[4][4], v[4], at[4], eye[4], o[8];
    u8 *mot;
    int blocked, view, i;
    u8 k;

    g_0045D2C8 = 0;
    g_0045D2A8 = 0;
    func_00254030();
    k = view_kind(func_001BE9B0(kind));
    v4_copy(pos, unit + 0x40);
    pos[1] = func_0029DEF0(pos, 1);
    v4_copy(rot, unit + 0x50);
    m4_rot_pos(m, rot, pos);
    for (view = 0; view < 3; view++) {
        mot = g_005B5060[k] + view * 0x20 + 0x70;
        blocked = 0;
        for (i = 0; i < 5; i++) {
            if (g_00411B60[func_0029E370(k)][i] == 0xFFFF)
                continue;
            func_001479D0((float)(u32)g_00411B60[func_0029E370(k)][i], mot, o);
            v[0] = o[0];
            v[1] = o[1];
            v[2] = o[2];
            v[3] = 0.0f;
            m4_apply(v, m, v);
            v4_add(at, v, pos);
            v[0] = o[3];
            v[1] = o[4];
            v[2] = o[5];
            v[3] = 0.0f;
            m4_apply(v, m, v);
            v4_add(eye, v, pos);
            RAY_TEST(r, eye, at, 0.0f);
            if ((u8)r.result != 0) {
                blocked = 1;
                break;
            }
            if (50.0f + func_0029DEF0(at, 0) < at[1]) {
                blocked = 1;
                break;
            }
        }
        if (blocked == 0) {
            *(u32 *)(cam + 0x28) = PS2_ADDR(mot);
            *(u32 *)(cam + 0x30) = 0;
            v4_copy(cam + 0xA0, rot);
            v4_copy(cam + 0x90, pos);
            return;
        }
    }
}

/* Whether `v` is in the step [time +0x30, + dt) of camera `c`. */
static inline int time_in(float v, u8 *c, float dt)
{
    if (!(v < *(float *)(c + 0x30)) && !(*(float *)(c + 0x30) + dt <= v))
        return 1;
    return 0;
}

/* Flag 0x4000 of the action at `p` (none: 0). */
static inline int act_turned(u8 *p)
{
    if (*(u32 *)p == 0)
        return 0;
    return *(u32 *)((u8 *)PS2_PTR(*(u32 *)p) + 0x18) & 0x4000;
}

/* 0x0029EC70, 0x17C bytes, matching. Per step `dt` of replay camera `cam`: when one of its weapon kind's
 * view frames falls in [time +0x30, time + dt), the camera's place follows the unit again
 * (+0x94 the ground under +0x90, +0xA0 the unit's rotation), turned half a turn when the unit's
 * action (+0x210) has flag 0x4000 and its second action (+0x214) has not. */
void func_0029EC70(float dt, int *cam)
{
    u8 *c = (u8 *)cam;
    u8 kind = *((u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(c + 4)) + 0x110)) + 0x1C);
    int i;

    for (i = 0; i < 5; i++) {
        if (time_in((float)(u32)g_00411B60[func_0029E370(kind)][i], c, dt)) {
            *(float *)(c + 0x94) = func_0029DEF0((float *)(c + 0x90), 1);
            {
                u8 *from = (u8 *)PS2_PTR(*(u32 *)(c + 4)) + 0x50, *to = c + 0xA0;

                v4_copy(to, from);
            }
            if (act_turned((u8 *)PS2_PTR(*(u32 *)(c + 4)) + 0x214) == 0
                && (*(u32 *)((u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(c + 4)) + 0x210)) + 0x18) & 0x4000) != 0) {
                float y = *(float *)(c + 0xA4);

                y += 3.1415927f;
                if (!(y <= 3.1415927f))
                    y -= 6.2831855f;
                *(float *)(c + 0xA4) = y;
            }
            return;
        }
    }
}

/* Camera byte +0x3C. */
typedef struct {
    char far : 1, other : 7;
} CamBits;

#define RANDOM() ((SEED = SEED * 0x41C64E6D + 0x3039) >> 16 & 0xFFFF)

/* 0x0029EE20, 0x578 bytes, matching. Places camera `cam` for a kill shot of `a` and `b` (units, points at
 * +0x90): +0x20 / +0x24 the two units. Near each other (flat distance under 500): the eye is put
 * 500 away from their middle along g_00440C10 turned by 0, 45, 90, 135 degrees, at a random
 * height up to 100 above, 50 over the ground at most; the first place with a clear way from the
 * middle that is less than 300 above / under it is taken (+0xE0, flag +0x3C bit 0 clear). Far
 * apart (bit 0 set): the current eye (+0x1C0 of +0) moved 100 to one side then the other, its
 * height randomized from b's; the first with a clear way is taken. */
void func_0029EE20(u8 *cam, u8 *a, u8 *b)
{
    float mid[4], v[4];
    Ray r;
    float m[4][4];
    float h, turn = 0.0f;
    int i;

    func_0029EDF0(cam);
    *(u32 *)(cam + 0x20) = PS2_ADDR(a);
    *(u32 *)(cam + 0x24) = PS2_ADDR(b);
    v4_sub(mid, a + 0x90, b + 0x90);
    if (!(250000.0f <= v_distxz2(mid, PS2_PTR(0x700000C0)))) {
        ((CamBits *)(cam + 0x3C))->far = 0;
        v4_scale(mid, mid, 0.5f);
        v4_add(mid, mid, b + 0x90);
        {
            u8 *from = (u8 *)PS2_PTR(*(u32 *)cam) + 0x1C0, *to = cam + 0xE0;

            v4_copy(to, from);
        }
        for (i = 0; i < 4; i++, turn += 0.7853982f) {
            m4_unit(m);
            m4_turn_y(m, m, turn);
            m4_apply(v, m, g_00440C10);
            v4_scale(v, v, 500.0f);
            v4_add(v, mid, v);
            h = func_0029DEF0(v, 0);
            {
                u32 n = RANDOM() % 0xFFFF;

                v[1] = 0.0f + (50.0f + mid[1]) - 0.0015259022f * (float)n;
                h -= 50.0f;
                if (h < v[1])
                    v[1] = h;
            }
            RAY_TEST(r, mid, v, 0.0f);
            if ((u8)r.result == 0 && f_abs(v[1] - mid[1]) < 300.0f) {
                v4_copy(cam + 0xE0, v);
                return;
            }
        }
        return;
    }
    ((CamBits *)(cam + 0x3C))->far = 1;
    v4_copy(mid, b + 0x90);
    v4_copy(v, (u8 *)PS2_PTR(*(u32 *)cam) + 0x1C0);
    h = func_0029DEF0(v, 0);
    {
        u32 n = RANDOM() % 0xFFFF;
        float rise = 0.0f + mid[1] + 0.0015259022f * (float)n;

        v[0] = v[0] + 100.0f;
        h -= 50.0f;
        v[1] = rise;
        if (h < v[1])
            v[1] = h;
    }
    RAY_TEST(r, mid, v, 0.0f);
    if ((u8)r.result == 0) {
        v4_copy(cam + 0xE0, v);
        return;
    }
    v4_copy(v, (u8 *)PS2_PTR(*(u32 *)cam) + 0x1C0);
    h = func_0029DEF0(v, 0);
    {
        u32 n = RANDOM() % 0xFFFF;
        float rise = 0.0f + mid[1] + 0.0015259022f * (float)n;

        v[0] = v[0] - 100.0f;
        h -= 50.0f;
        v[1] = rise;
        if (h < v[1])
            v[1] = h;
    }
    RAY_TEST(r, mid, v, 0.0f);
    if ((u8)r.result == 0)
        v4_copy(cam + 0xE0, v);
}

extern u8 g_007732B0[];   /* the 3D sound channel records (0x007732B0) */

/* 0x002A5D70, 0x160 bytes, matching. Gives map sound point `e` 3D sound channel `idx` (0x8F-0xF2): the
 * channel record (0x007732B0 + idx * 0x70) +0x190 the point, +0x194 cleared, and its distance
 * curve by sound kind `v` (0x600-0x606: 600-4000 / 7500; 0x403: 300-23000 / 25000, a = 1;
 * others 600-3000 / 5000), level 0.5. */
void func_002A5D70(u32 idx, u8 *e, int v)
{
    u8 *rec;

    if (idx < 0x8F || idx >= 0xF3)
        return;
    rec = g_007732B0 + idx * 0x70;
    *(u32 *)(rec + 0x190) = PS2_ADDR(e);
    *(u32 *)(rec + 0x194) = 0;
    switch (v) {
    case 0x403:
        func_002A5A60(idx, 1.0f, 300.0f, 23000.0f, 25000.0f, 0.5f);
        break;
    case 0x600:
    case 0x601:
    case 0x602:
    case 0x603:
    case 0x604:
    case 0x605:
    case 0x606:
        func_002A5A60(idx, 0.0f, 600.0f, 4000.0f, 7500.0f, 0.5f);
        break;
    default:
        func_002A5A60(idx, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
        break;
    }
}

extern u8 g_0077BE70[];                 /* the four sound points (0x20 bytes each) */

