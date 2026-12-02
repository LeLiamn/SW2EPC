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

static float abs_f(float x)
{
    return x < 0.0f ? -x : x;
}

/* A GS XYZ-like value: (num / scratchpad 0x70000154 + 0x8000) sign-extended into bits 16-47,
 * or-ed with the low part. */
static u64 band_y(int num, u64 low)
{
    int y = num / MEM32(0x70000154) + 0x8000;

    return ((u64)(long long)y << 16) | low;
}

/* 0x0028D0D0, 0x4F4 bytes. Draws a post-battle result page of `player`: two strip sprites, the
 * title and body chosen by the result kind of the player's officer (0x0035DE00: 0, 1 or 2; kind
 * 1 has two looks by the table byte), four button sprites, the officer's portrait/name lines,
 * then, once in mode 2 of 0x7729D0, the result text in a message window. Only `d` (a3) and
 * `player` (t0) are read; the other arguments are what the original caller passes. */
void func_0028D0D0(u32 a, u32 b, int c, int d, int player, void *result)
{
    char text[264];
    u8 *strip[2];
    u32 officer;
    u32 *buttons;
    int level, rank, kind, side, i;

    (void)a;
    (void)b;
    (void)c;
    (void)result;
    officer = *(u32 *)PS2_PTR(0x00669DE8 + player * 0x48);

    /* level / 2, at most 6 */
    if ((int)func_003DCB00(player) / 2 < 7)
        level = (int)func_003DCB00(player) / 2;
    else
        level = 6;
    level &= 0xFF;
    /* rank byte / 2, at most 6 */
    if ((u8)func_002F41E0(officer) >> 1 < 7)
        rank = (u8)func_002F41E0(officer) >> 1;
    else
        rank = 6;
    rank &= 0xFF;

    for (i = 0; i < 2; i++) {
        strip[i] = func_00105860(func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), 0x3F61), 0);
        *(u64 *)(strip[i] + 0x18) = func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), 0x3F61);
    }
    *(u64 *)(strip[0] + 0x20) = 0x3F80000080808080ULL;
    *(u64 *)(strip[0] + 0x28) = 0x1D480008;
    *(u64 *)(strip[0] + 0x38) = 0x1D7805F8;
    *(u64 *)(strip[0] + 0x30) = band_y(-0xA00, 0xFFFE00007E00ULL);
    *(u64 *)(strip[0] + 0x40) = band_y(-0x7E0, 0xFFFE00008400ULL);
    *(u64 *)(strip[1] + 0x20) = 0x3F80000080808080ULL;
    *(u64 *)(strip[1] + 0x28) = 0x1D480608;
    *(u64 *)(strip[1] + 0x38) = 0x1D780678;
    *(u64 *)(strip[1] + 0x30) = band_y(-0xA00, 0xFFFE00008400ULL);
    *(u64 *)(strip[1] + 0x40) = band_y(-0x7E0, 0xFFFE00009000ULL);
    for (i = 0; i < 2; i++)
        func_00105900(strip[i], d);

    kind = 0;   /* left unset by the original when the result kind is not 0, 1 or 2 */
    switch (func_0035DE00((int)officer)) {
    case 2:
        func_002D2A80(0, 0, *(u8 *)PS2_PTR(0x0044062E + rank), 0, 3, 0x80);
        func_0028B730(0, rank, level, player);
        kind = 3;
        break;
    case 0:
        func_002D2A80(0, 0, *(u8 *)PS2_PTR(0x00440627 + rank), 0, 2, 0x80);
        func_0028B1D0(0, rank, level, player);
        kind = 2;
        break;
    case 1: {
        int title = *(u8 *)PS2_PTR(0x00440620 + rank);

        if (title < 10) {
            func_002D2A80(0, 0, title, 0, 0, 0x80);
            kind = 0;
        } else {
            func_002D2A80(0, 0, title, 0, 1, 0x80);
            kind = 1;
        }
        func_0028AD00(0, rank, level, player);
        break;
    }
    }

    /* four button sprites, (a, b) pairs from the table at 0x4110E0 (0x20 bytes per kind) */
    buttons = (u32 *)PS2_PTR(0x004110E0 + kind * 0x20);
    for (i = 0; i < 4; i++, buttons += 2)
        func_002D67E0(i + 0x1A, (int)buttons[0], (int)buttons[1], 0, d, 0x80);

    func_002D16E0(0xE0, 0x38, 0, 0x80, 0, (int)func_0035DE00((int)officer));
    func_002D32B0(0, 0, 0x80, 0, (int)officer, kind);

    if (MEM32(0x007729D0) == 2) {
        func_0028C4A0(0);
        MEM32(0x007729FC) = 0;
    } else {
        func_0028C4A0(0);
    }

    if (MEM32(0x007729D0) == 2 && MEM32(0x007729D8) == 0) {
        func_0028CC20(rank, level, (int)func_0035DE00((int)officer), text);
        side = 0;   /* left unset by the original for players other than 0 and 1 */
        if (player == 0)
            side = 0;
        else if (player == 1)
            side = 1;
        func_001AE9F0(0, text, 1);
        func_001AFC70(0, (unsigned int)side);
        MEM32(0x007729D8) = 1;
    }
}

/* 0x0028EED0, 0xF0 bytes. Converts the map point `pos` with 0x001911A0, projects it with the
 * camera matrix (+0x100 of the object at gp 0x45D2C0) and divides by w into `out`; returns 1 when
 * the screen point lies within 256 x 112 of the screen centre (2048, 2048). */
int func_0028EED0(float *out, float *pos)
{
    float v[4];
    float (*m)[4];
    float q;
    int i;

    func_001911A0(v, pos);
    for (i = 0; i < 4; i++)
        out[i] = v[i];
    m = (float (*)[4])PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x100);
    for (i = 0; i < 4; i++)
        out[i] = m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i] * v[3];
    q = 1.0f / out[3];
    for (i = 0; i < 4; i++)
        out[i] *= q;
    if (256.0f < abs_f(out[0] - 2048.0f))
        return 0;
    return !(112.0f < abs_f(out[1] - 2048.0f));
}

/* One turning marker: rows 0-2 of `base` turned about Y by `angle` (VU0 micro 0x70), placed at
 * `pos`, handed to 0x001FCAA0 with the drawing list `list`. As the original, row 3 is zeroed
 * (pos + -pos, w kept) before the turn and pos is added back after it. */
static void draw_marker(float base[4][4], float *pos, float angle, int list)
{
    float m[4][4], t[4][4], r[4][4], neg[4];
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = base[i][j];
    for (j = 0; j < 4; j++)
        m[3][j] = pos[j];
    for (j = 0; j < 4; j++)
        neg[j] = -m[3][j];
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            t[i][j] = m[i][j];
    for (j = 0; j < 3; j++)
        t[3][j] = m[3][j] + neg[j];
    t[3][3] = m[3][3];
    vu0_rotate(r, t, angle);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            t[i][j] = r[i][j];
    for (j = 0; j < 3; j++)
        t[3][j] = r[3][j] + m[3][j];
    t[3][3] = r[3][3];
    func_001FCAA0(list, (int)PS2_ADDR(t));
}

/* 0x00292A90, 0xCB4 bytes. Draws the turning markers of the battle map (`grid`: three group
 * lists, counts at +0/+4/+8, PS2 addresses at +0x180 + list * 0x78): each shown group (not
 * flag 0x8000 at +0x84 nor 0x2000000 at +0x80, and 0x00291F10 gives 0) gets a marker at the
 * centre of its cell (bytes +0x46/+0x47, 1000 units per cell), turned by its +0x20 angle, in
 * drawing list 0xB (flags 0x30), `list` (flag 0x200) or list + 3. In scene 8 the players' units
 * (0x6AA59C, and 0x6AA5A0 when settings bit 0x669F60 & 2 is set) get one too (list 6), unless
 * their officer (grid +0x2E8 / +0x2EC) has a +0xC word. Nothing is drawn while bit 2 of
 * 0x73DCA3 or 0x73DF33 is set. */
void func_00292A90(u8 *grid)
{
    float base[4][4];
    float xy[2], pos[4];
    int list, i, j, layer;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            base[i][j] = ((float *)PS2_PTR(0x00411770))[i * 4 + j];

    if ((*(u8 *)PS2_PTR(0x0073DCA3) >> 2) & 1)
        return;
    if ((*(u8 *)PS2_PTR(0x0073DF33) >> 2) & 1)
        return;

    for (list = 0; list < 3; list++) {
        for (i = 0; i < *(int *)(grid + list * 4); i++) {
            u8 *g = (u8 *)PS2_PTR(*(u32 *)(grid + list * 0x78 + i * 4 + 0x180));
            u32 flags;

            if ((*(u32 *)(g + 0x84) & 0x8000) != 0)
                continue;
            if ((*(u32 *)(g + 0x80) & 0x2000000) != 0)
                continue;
            if (func_00291F10(g, xy) != 0)
                continue;
            xy[0] = (float)g[0x46] * 1000.0f + 500.0f;
            xy[1] = (float)g[0x47] * 1000.0f + 500.0f;
            func_001911A0(pos, xy);
            flags = *(u32 *)(g + 0x80);
            if ((flags & 0x30) != 0)
                layer = 0xB;
            else if ((flags & 0x200) != 0)
                layer = list;
            else
                layer = list + 3;
            draw_marker(base, pos, *(float *)(g + 0x20), layer);
        }
    }

    if (MEM32(0x0045D898) != 8)
        return;
    {
        u8 *rec = (u8 *)PS2_PTR(*(u32 *)(grid + 0x2E8));
        u32 unit = *(u32 *)PS2_PTR(0x006AA59C);

        if (*(int *)PS2_PTR(0x006A3A3C + *(int *)(rec + 0x14) * 0xC0) == 0 && unit != 0) {
            u8 *actor = (u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(unit) + 0x14));

            draw_marker(base, (float *)(actor + 0x40), *(float *)(actor + 0x54), 6);
        }
    }
    if ((*(u32 *)PS2_PTR(0x00669F60) & 2) != 0) {
        u8 *rec = (u8 *)PS2_PTR(*(u32 *)(grid + 0x2EC));
        u32 unit;

        if (*(int *)PS2_PTR(0x006A3A3C + *(int *)(rec + 0x14) * 0xC0) != 0)
            return;
        unit = *(u32 *)PS2_PTR(0x006AA5A0);
        if (unit != 0) {
            u8 *actor = (u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(unit) + 0x14));

            draw_marker(base, (float *)(actor + 0x40), *(float *)(actor + 0x54), 6);
        }
    }
}

/* 0x00293F90, 0x538 bytes. Adds to the scratchpad packet (0x70000158) a gouraud triangle strip
 * ribbon arched from `from` to `to`: 9 steps x 2 edges (1600 wide), height following a parabola
 * peaking 6000 above the middle, turned along the line (pitch, then yaw), colours blended from
 * `col_from` to `col_to` (RGBA ints). A vertex whose last three points had one outside the clip
 * volume gets the ADC bit (no drawing kick). */
void func_00293F90(float *from, int *col_from, float *to, int *col_to)
{
    float d[4], m[4][4], v[4], scr[4], clip[4];
    float (*view)[4] = (float (*)[4])PS2_PTR(0x007A1D30);
    float (*clipm)[4] = (float (*)[4])PS2_PTR(0x007A1CF0);
    float len, pitch, yaw, z, y, t;
    int col[4];
    u32 *pk;
    u32 mask;
    int i, j, k, out;

    for (k = 0; k < 4; k++)
        d[k] = to[k] - from[k];
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    pitch = func_00136E00(-d[1], len);
    yaw = func_00136E00(d[0], d[2]);
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = i == j ? 1.0f : 0.0f;
    vu0_rot_x(m, pitch);
    vu0_rot_y(m, yaw);

    pk = (u32 *)PS2_PTR(*(u32 *)PS2_PTR(0x70000158));
    pk[0] = 0x10000025;                     /* DMA cnt, 0x25 qwords */
    pk[1] = 0;
    pk[2] = 0x13000000;                     /* VIF FLUSHA */
    pk[3] = 0x50000025;                     /* VIF DIRECT 0x25 */
    *(u64 *)(pk + 4) = 0x2022400000008012ULL;  /* GIF tag: 18 loops, PRIM 0x44, RGBAQ + XYZF2 */
    *(u64 *)(pk + 6) = 0x41;
    pk += 8;

    mask = 0;
    for (i = 0; i < 9; i++) {
        z = len * (float)i / 8.0f;
        t = z - len / 2.0f;
        y = -(6000.0f - 24000.0f * t * t / (len * len));
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++)
                col[k] = (col_to[k] * i + col_from[k] * (8 - i)) / 8;

            v[0] = -800.0f + 1600.0f * (float)j;
            v[1] = y;
            v[2] = z;
            v[3] = 1.0f;
            {
                float w[4];

                for (k = 0; k < 4; k++)
                    w[k] = m[0][k] * v[0] + m[1][k] * v[1] + m[2][k] * v[2] + m[3][k] * v[3];
                for (k = 0; k < 4; k++)
                    v[k] = w[k] + from[k];
            }
            v[3] = 1.0f;
            for (k = 0; k < 4; k++)
                scr[k] = view[0][k] * v[0] + view[1][k] * v[1] + view[2][k] * v[2] + view[3][k] * v[3];
            {
                float q = 1.0f / scr[3];

                for (k = 0; k < 4; k++)
                    scr[k] *= q;
            }
            for (k = 0; k < 4; k++)
                clip[k] = clipm[0][k] * v[0] + clipm[1][k] * v[1] + clipm[2][k] * v[2] +
                          clipm[3][k] * v[3];

            pk[0] = (u32)col[0];
            pk[1] = (u32)col[1];
            pk[2] = (u32)col[2];
            pk[3] = (u32)col[3];
            if (clip[0] < -clip[3] || clip[3] < clip[0])
                out = 1;
            else if (clip[1] < -clip[3] || clip[3] < clip[1])
                out = 1;
            else if (clip[2] < -clip[3] || clip[3] < clip[2])
                out = 1;
            else
                out = 0;
            if (out)
                mask |= 1;
            pk[4] = (u32)(int)(scr[0] * 16.0f);   /* VFTOI4 */
            pk[5] = (u32)(int)(scr[1] * 16.0f);
            pk[6] = (u32)(int)(scr[2] * 16.0f);
            pk[7] = (mask & 7) != 0 ? 0xFFFFFFFFu : 0;
            pk += 8;
            mask <<= 1;
        }
    }
    *(u32 *)PS2_PTR(0x70000158) = PS2_ADDR(pk);
}
