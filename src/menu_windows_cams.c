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
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_002CFB80(int a, u8 *b, int x, int y, int z, u8 *item, int equipped);
void func_002CEF60(int x, int y, int z, int w, int h, int alpha, int layer, int cursor,
                   int officer, int moving, int a, int b);
void func_002969B0(int x, int y, int z, int w, int alpha, int layer, u8 *map, int a, int moving);
void func_00296F20(int x, int y, int z, int w, int alpha, int layer, u8 *map, int a, int moving);
void func_00299B90(int x, int y, int z, int w, int layer, int kind, u8 *list, int count,
                   int shown, int cursor, int top, int page, int alpha);
void func_0029DF20(float angle, float *m, float *axis);   /* rotation about `axis` into m */
void vu0_rot_y(float m[4][4], float yaw);                 /* VU0 micro subroutine 0x70 */
float sqrtf(float x);
float fabsf(float x);

/* The matrix of rotation `rot` and position `pos` (VU0 micro subroutine 0x50) into m. */
#ifdef SW2E_PC
#define MW_MATRIX(m, rot, pos) sw2e_vu0_matrix((float *)(m), (const float *)(rot), (const float *)(pos))
#else
#define MW_MATRIX(m, rot, pos)                                          \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "lqc2 $vf2, 0(%2)\n"                               \
                     "vcallms 0x50\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot), "r"(pos) : "$9", "memory")
#endif

/* Window animation state of the menu pages (battle_menu_draw.c). */
#define WIN_MOVING (*(int *)PS2_PTR(0x00772D54))    /* a page's window is still moving */
#define WIN_ROWS (*(u32 *)PS2_PTR(0x00772D48))      /* list rows shown so far, times 2 */
#define WIN_REC(a) PS2_PTR(a)                       /* a window's animation record */

/* Steps window record `rec` (func_001AE550: position pos[4], alpha), keeping WIN_MOVING set while
 * any window of the page still moves. */
#define WIN_STEP(rec) (WIN_MOVING = func_001AE550(1.0f, WIN_REC(rec), pos, &alpha, 0) == 0 || WIN_MOVING != 0)

/* The battle mode setting (4 and 2: no ground tests for the free camera). */
#define VIEW_MODE (*(int *)PS2_PTR(0x00669DB8))

/* Motion frames of the weapon kinds' replay views: 5 per kind, 0xFFFF = none. */
#define VIEW_FRAME(kind, i) (((u16 *)PS2_PTR(0x00411B60))[func_0029E370(kind) * 5 + (i)])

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

static void ray_test(Ray *r, float *from, float *to, float range)
{
    SW2E_PSET(r->from, from);
    SW2E_PSET(r->to, to);
    SW2E_PSET(r->who, 0);
    r->radius = 30.0f;
    r->range = range;
    func_001F3930((u8 *)r);
}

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
#ifndef SW2E_PC
    void func_002CEF60(int, int, int, int, int, int, int, u8, int, int, int, int);
#endif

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
#ifndef SW2E_PC
    void func_002CEF60(int, int, int, int, int, int, int, u8, int, int, int, int);
#endif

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

/* 0x0029E070, 0x2F8 bytes. Turns free camera `cam` (eye +0x1C0, target +0x1D0) about its target:
 * move[2] degrees up / down about the flat side axis, move[0] * 2 degrees about Y. Unless the
 * battle mode is 4 or 2, the eye stays 60 above the ground, and when the way there meets a soft
 * ceiling (func_001F3930 flag 0x100) in the target's area the eye rises at most 6 per call up to
 * that ceiling. */
void func_0029E070(u8 *cam, float *move)
{
    float *eye = (float *)(cam + 0x1C0), *at = (float *)(cam + 0x1D0);
    float *up = (float *)PS2_PTR(0x00424D00);
    float old[4], off[4], dir[4], axis[4], v[4], pos[4], m[4][4];
    float h, q;
    Ray r;
    int k;

    for (k = 0; k < 4; k++) {
        old[k] = eye[k];
        off[k] = eye[k] - at[k];
        dir[k] = at[k] - eye[k];
    }
    dir[1] = 0.0f;
    axis[0] = dir[1] * up[2] - up[1] * dir[2];
    axis[1] = dir[2] * up[0] - up[2] * dir[0];
    axis[2] = dir[0] * up[1] - up[0] * dir[1];
    q = 1.0f / SW2E_NZ(sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]));
    axis[0] *= q;
    axis[1] *= q;
    axis[2] *= q;
    axis[3] = 0.0f;
    /* (the original also normalizes cross(up, axis) into dir, then never uses it) */
    func_0029DF20(move[2] * -0.017453292f, &m[0][0], axis);
    vu0_rot_y(m, move[0] * 0.034906585f);
    for (k = 0; k < 4; k++)
        v[k] = m[0][k] * off[0] + m[1][k] * off[1] + m[2][k] * off[2] + m[3][k] * off[3];
    for (k = 0; k < 4; k++)
        pos[k] = at[k] + v[k];

    if (VIEW_MODE == 4 || VIEW_MODE == 2)
        h = 0.0f;
    else
        h = func_0029DEF0(pos, 0);
    if (h - 60.0f < pos[1])
        pos[1] = h - 60.0f;

    if (VIEW_MODE != 4 && VIEW_MODE != 2) {
        ray_test(&r, old, pos, 100.0f);
        if ((r.result & 0x100) != 0) {
            float tmp[4];
            Probe p;
            u8 area;

            for (k = 0; k < 4; k++)
                tmp[k] = pos[k];
            tmp[1] += 100.0f;
            SW2E_PSET(p.pos, tmp);
            func_001F2BF0((u8 *)&p);
            area = p.area;
            SW2E_PSET(p.pos, at);
            func_001F2BF0((u8 *)&p);
            if (area == p.area) {
                float y = old[1] + 6.0f;

                pos[1] = y < r.height ? y : r.height;    /* min.s */
            }
        }
    }
    for (k = 0; k < 4; k++)
        eye[k] = pos[k];
}

/* The replay view kind of weapon motion id `id` (func_001BE9B0): ids 0x633 + 2k give k (0-25),
 * 0x433 + 2k give 0x3E + k (0x3E-0x67), 0x4A7 / 0x4A9 give 0x68 / 0x69, others 0. */
static int view_kind(u32 id)
{
    if (id >= 0x633 && id <= 0x665 && (id & 1) != 0)
        return (id - 0x633) >> 1;
    if (id >= 0x433 && id <= 0x485 && (id & 1) != 0)
        return 0x3E + ((id - 0x433) >> 1);
    if (id == 0x4A7)
        return 0x68;
    if (id == 0x4A9)
        return 0x69;
    return 0;
}

/* 0x0029E3C0, 0x8A4 bytes. Sets up camera `cam`'s replay of its unit's (+4) weapon motion: of
 * the kind's three motion views (0x005B5060 + kind * 0xD0 + view * 0x20 + 0x70) the first whose
 * eye and target at every listed frame (func_001479D0, placed by the unit's rotation +0x50 at its
 * position +0x40 on the ground) have a clear way between them and stay less than 50 under the
 * ground is chosen: +0x28 the view, +0x30 its time 0, +0xA0 / +0x90 the unit's rotation and
 * position. */
void func_0029E3C0(u8 *cam, u8 kind)
{
    u8 *unit = (u8 *)PS2_PTR(*(u32 *)(cam + 4));
    float pos[4], rot[4], m[4][4], o[8], a[4], at[4], eye[4];
    int k, view, i, n;

    *(u32 *)PS2_PTR(0x0045D518) = 0;
    *(u32 *)PS2_PTR(0x0045D4F8) = 0;
    func_00254030();
    k = view_kind(func_001BE9B0(kind));
    for (n = 0; n < 4; n++)
        pos[n] = *(float *)(unit + 0x40 + n * 4);
    pos[1] = func_0029DEF0(pos, 1);
    for (n = 0; n < 4; n++)
        rot[n] = *(float *)(unit + 0x50 + n * 4);
    MW_MATRIX(m, rot, pos);

    for (view = 0; view < 3; view++) {
        u32 mot = 0x005B5060 + k * 0xD0 + view * 0x20 + 0x70;
        int blocked = 0;

        for (i = 0; i < 5; i++) {
            Ray r;

            if (VIEW_FRAME(k, i) == 0xFFFF)
                continue;
            func_001479D0((float)VIEW_FRAME(k, i), PS2_PTR(mot), o);
            a[0] = o[0];
            a[1] = o[1];
            a[2] = o[2];
            a[3] = 0.0f;
            for (n = 0; n < 4; n++)
                at[n] = m[0][n] * a[0] + m[1][n] * a[1] + m[2][n] * a[2] + m[3][n] * a[3] + pos[n];
            a[0] = o[3];
            a[1] = o[4];
            a[2] = o[5];
            a[3] = 0.0f;
            for (n = 0; n < 4; n++)
                eye[n] = m[0][n] * a[0] + m[1][n] * a[1] + m[2][n] * a[2] + m[3][n] * a[3] + pos[n];
            ray_test(&r, eye, at, 0.0f);
            if ((u8)r.result != 0) {
                blocked = 1;
                break;
            }
            if (func_0029DEF0(at, 0) + 50.0f < at[1]) {
                blocked = 1;
                break;
            }
        }
        if (!blocked) {
            *(u32 *)(cam + 0x28) = mot;
            *(u32 *)(cam + 0x30) = 0;
            for (n = 0; n < 4; n++) {
                *(float *)(cam + 0xA0 + n * 4) = rot[n];
                *(float *)(cam + 0x90 + n * 4) = pos[n];
            }
            return;
        }
    }
}

/* 0x0029EC70, 0x17C bytes. Per step `dt` of replay camera `cam`: when one of its weapon kind's
 * view frames falls in [time +0x30, time + dt), the camera's place follows the unit again
 * (+0x94 the ground under +0x90, +0xA0 the unit's rotation), turned half a turn when the unit's
 * action (+0x210) has flag 0x4000 and its second action (+0x214) has not. */
void func_0029EC70(float dt, int *cam)
{
    u8 *c = (u8 *)cam;
    u8 *unit = (u8 *)PS2_PTR(*(u32 *)(c + 4));
    int kind = *((u8 *)PS2_PTR(*(u32 *)(unit + 0x110)) + 0x1C);
    float t = *(float *)(c + 0x30);
    int i, n;

    for (i = 0; i < 5; i++) {
        float v = (float)VIEW_FRAME(kind, i);
        u32 second, flag;

        if (v < t || t + dt <= v)
            continue;
        *(float *)(c + 0x94) = func_0029DEF0((float *)(c + 0x90), 1);
        unit = (u8 *)PS2_PTR(*(u32 *)(c + 4));
        for (n = 0; n < 4; n++)
            *(float *)(c + 0xA0 + n * 4) = *(float *)(unit + 0x50 + n * 4);
        second = *(u32 *)(unit + 0x214);
        flag = second == 0 ? 0 : *(u32 *)((u8 *)PS2_PTR(second) + 0x18) & 0x4000;
        if (flag != 0)
            return;
        if ((*(u32 *)((u8 *)PS2_PTR(*(u32 *)(unit + 0x210)) + 0x18) & 0x4000) == 0)
            return;
        {
            float y = *(float *)(c + 0xA4) + 3.1415927f;

            if (!(y <= 3.1415927f))
                y -= 6.2831855f;
            *(float *)(c + 0xA4) = y;
        }
        return;
    }
}

/* A random step of 0..100 (the LCG, as the original: (seed >> 16) % 0xFFFF * 1/655.35). */
static float rand_rise(void)
{
    SEED = SEED * 0x41C64E6D + 0x3039;
    return (float)(((SEED >> 16) & 0xFFFF) % 0xFFFF) * 0.0015259022f;
}

/* 0x0029EE20, 0x578 bytes. Places camera `cam` for a kill shot of `a` and `b` (units, points at
 * +0x90): +0x20 / +0x24 the two units. Near each other (flat distance under 500): the eye is put
 * 500 away from their middle along g_00440C10 turned by 0, 45, 90, 135 degrees, at a random
 * height up to 100 above, 50 over the ground at most; the first place with a clear way from the
 * middle that is less than 300 above / under it is taken (+0xE0, flag +0x3C bit 0 clear). Far
 * apart (bit 0 set): the current eye (+0x1C0 of +0) moved 100 to one side then the other, its
 * height randomized from b's; the first with a clear way is taken. */
void func_0029EE20(u8 *cam, u8 *a, u8 *b)
{
    float *pa = (float *)(a + 0x90), *pb = (float *)(b + 0x90);
    float *eye_now = (float *)((u8 *)PS2_PTR(*(u32 *)cam) + 0x1C0);
    float *out = (float *)(cam + 0xE0);
    float mid[4], v[4], m[4][4], d0, d2, h, y, ang = 0.0f;
    Ray r;
    int i, k, n;

    func_0029EDF0(cam);
    *(u32 *)(cam + 0x20) = PS2_ADDR(a);
    *(u32 *)(cam + 0x24) = PS2_ADDR(b);
    for (k = 0; k < 4; k++)
        mid[k] = pa[k] - pb[k];
    d0 = -mid[0];
    d2 = -mid[2];
    if (d0 * d0 + d2 * d2 < 250000.0f) {
        float *dir = (float *)PS2_PTR(0x00440C10);

        cam[0x3C] &= ~1;
        for (k = 0; k < 4; k++)
            mid[k] = mid[k] * 0.5f + pb[k];
        for (k = 0; k < 4; k++)
            out[k] = eye_now[k];
        for (i = 0; i < 4; i++) {
            for (n = 0; n < 4; n++)
                for (k = 0; k < 4; k++)
                    m[n][k] = n == k ? 1.0f : 0.0f;
            vu0_rot_y(m, ang);
            for (k = 0; k < 4; k++)
                v[k] = (m[0][k] * dir[0] + m[1][k] * dir[1] + m[2][k] * dir[2] + m[3][k] * dir[3])
                       * 500.0f + mid[k];
            h = func_0029DEF0(v, 0) - 50.0f;
            y = mid[1] + 50.0f + 0.0f - rand_rise();
            v[1] = h < y ? h : y;
            ray_test(&r, mid, v, 0.0f);
            if ((u8)r.result == 0 && fabsf(v[1] - mid[1]) < 300.0f) {
                for (k = 0; k < 4; k++)
                    out[k] = v[k];
                return;
            }
            ang += 0.7853982f;
        }
        return;
    }

    cam[0x3C] |= 1;
    for (k = 0; k < 4; k++)
        mid[k] = pb[k];
    for (n = 0; n < 2; n++) {
        for (k = 0; k < 4; k++)
            v[k] = eye_now[k];
        h = func_0029DEF0(v, 0);
        y = rand_rise();
        v[0] += n == 0 ? 100.0f : -100.0f;
        h -= 50.0f;
        y = 0.0f + mid[1] + y;
        v[1] = h < y ? h : y;
        ray_test(&r, mid, v, 0.0f);
        if ((u8)r.result == 0) {
            for (k = 0; k < 4; k++)
                out[k] = v[k];
            return;
        }
    }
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

/* 0x002A63E0, 0x50 bytes. Sets sound point k (0x0077BE70 + k * 0x20): +0 the position `v`
 * (16 bytes), +0x10 a free 3D sound channel for it (func_002A5C40), +0x14 a, +0x18 b. */
void func_002A63E0(int k, u8 *v, int a, int b)
{
    u8 *p = (u8 *)PS2_PTR(0x0077BE70 + k * 0x20);
    int n;

    for (n = 0; n < 4; n++)
        *(u32 *)(p + n * 4) = *(u32 *)(v + n * 4);
    *(u32 *)(p + 0x10) = func_002A5C40(PS2_ADDR(p));
    *(u32 *)(p + 0x14) = a;
    *(u32 *)(p + 0x18) = b;
}

extern u8 g_0077BE70[];                 /* the four sound points (0x20 bytes each) */

/* 0x002A6430, 0x38 bytes, matching. The first of the four sound points whose +0x18 is 0 or less (4 when
 * none). */
int func_002A6430(void)
{
    int i;

    for (i = 0; i < 4; i++)
        if (*(int *)(g_0077BE70 + i * 0x20 + 0x18) <= 0)
            break;
    return i;
}
