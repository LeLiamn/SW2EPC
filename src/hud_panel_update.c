/*
 * hud_panel_update.c - per-frame update of one player's battle HUD panel (1-player layout):
 * life, mount and musou gauges, experience dial and the musou stock icons.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_HUD_PANEL_UPDATE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern u64 g_0068F0F0;                   /* TEX0 of the HUD texture set */

void vu0_sincos(float a, float *s, float *c);   /* VU0 micro subroutine 0x20 */
float vu0_cos(float a);                         /* VU0 micro subroutine 0x10 */


#define P64(o) (*(u64 *)(b + (o)))
#define S16(p, o) (*(short *)((p) + (o)))

/* Per-player settings record (0x669D60 + side * 0x48). */
#define SETTINGS(side) ((u8 *)PS2_PTR(0x00669D60 + (side) * 0x48))

/* A GS XYZ value: x in pixels (12.4 with the 0x7000 offset added here), y already in GS units
 * (16 bits), z 0xFFFD. */
#define XYZ(x, y16) ((u64)(long long)(int)((x) * 16 + 0x7000) | 0xFFFD00000000ULL \
                     | (u64)(u32)(y16) << 16)

/* A screen line converted to GS y (448 of 480 lines, offset 0x7900). */
static int line_y(int y)
{
    return ((0x5AC + y) * 128 / 480) * 448 / 512 * 8 + 0x7900;
}

/* A dial vertex position for step k (12 steps over a quarter turn), 12.4 fixed point, z 65533. */
static u64 dial_pos(int k)
{
    float a = ((float)k * 1.5707964f) / 12.0f;
    float s, c;
    int x, y, z;

    if (a < -3.1415927f)
        a = -3.1415927f;
    if (a > 3.1415927f)
        a = 3.1415927f;
    vu0_sincos(a, &s, &c);
    x = (int)(((48.0f - s * 32.0f) + 1792.0f) * 16.0f);
    y = (int)(((c * 30.0f + 337.0f) * 1.1666666f * 0.5f + 1936.0f) * 16.0f);
    z = (int)(65533.0f * 16.0f) >> 4;
    return (u64)(u32)z << 32 | (u32)x | (u64)(long long)y << 16;
}

/* 0x0025EE30, 0x1148 bytes. Updates the panel packets `b` of the officer record `o` (1-player
 * HUD): mount life bar (from the record at o+0xC), musou gauge blocks, musou bar, life bar with its
 * colour (red under 1/4, yellow under 1/2), the experience dial (filled by experience / the
 * experience needed for the next level), the flashing frame and the musou stock icons. */
void func_0025EE30(u8 *b, u8 *o)
{
    u32 flags = *(u32 *)(o + 0xB8);
    int side = 0;                       /* the original leaves it unset when neither bit is set */
    u8 *st, *set;
    u32 officer, exp, need;
    int mount_w = 0, mount_v = 0;
    int unit, blocks, block_w;
    float max_life, f;
    int x80, x82, x84, x86, x88;
    int red, yellow, lim;
    int i, j, k, count, alpha, stock, full, empty;
    int stocks_ok, gauge_ok, x;

    if (flags & 4)
        side = 0;
    else if (flags & 8)
        side = 1;
    st = (u8 *)PS2_PTR(0x00732570 + side * 0x1C);
    set = SETTINGS(side);
    officer = *(u32 *)(set + 0x88);

    if (*(u32 *)(o + 0xC) != 0) {
        u8 *m = (u8 *)PS2_PTR(*(u32 *)(o + 0xC));
        float mmax = (float)S16(m, 0x80);
        float r = mmax / 460.0f;

        mount_w = (int)(250.0f * r);
        mount_v = (int)(250.0f * (r * ((float)S16(m, 0x82) / mmax)));
    }

    unit = S16(set, 0xC4);
    blocks = S16(o, 0x86) / unit;
    max_life = (float)S16(o, 0x80);
    block_w = (int)(250.0f * ((float)unit / 460.0f));
    {
        float r82 = (float)S16(o, 0x82) / max_life;
        float m86 = (float)S16(o, 0x86);
        float r88 = (float)S16(o, 0x88) / m86;
        float w86 = m86 / 460.0f;
        float w80 = max_life / 460.0f;
        float l80 = 250.0f * w80;

        x82 = (int)(250.0f * (w80 * r82));
        x80 = (int)l80;
        x84 = (int)((l80 * (float)S16(o, 0x84)) / max_life);
        x86 = (int)(250.0f * w86);
        x88 = (int)(250.0f * (w86 * r88));
    }

    /* mount life bar */
    if (mount_w > 0) {
        P64(0x5D0) = 0xFFFD84D873F0ULL;
        P64(0x5E0) = 0xFFFD85487570ULL;
        P64(0x620) = 0xFFFD84D87570ULL;
        P64(0x630) = XYZ(mount_w + 0x57, 0x8548);
        P64(0x670) = XYZ(mount_w + 0x57, 0x84D8);
        P64(0x680) = XYZ(mount_w + 0x77, 0x8548);
        P64(0x300) = 0xFFFD84F07570ULL;
        P64(0x310) = XYZ(mount_w + 0x5B, 0x8518);
        P64(0x440) = 0xFFFD84F07570ULL;
        P64(0x450) = XYZ(mount_v + 0x57, 0x8518);
        P64(0x430) = 0x3F8000008008386BULL;
    } else {
        P64(0x5D0) = 0;
        P64(0x5E0) = 0;
        P64(0x620) = 0;
        P64(0x630) = 0;
        P64(0x670) = 0;
        P64(0x680) = 0;
        P64(0x300) = 0;
        P64(0x310) = 0;
        P64(0x440) = 0;
        P64(0x450) = 0;
    }

    /* musou gauge block separators */
    for (i = 0; i < 2; i++) {
        u32 q = 0x500 + i * 0x50;

        if (i < blocks) {
            int w = (i + 1) * block_w;

            P64(q + 0x30) = XYZ(w + 0x53, 0x85C8);
            P64(q + 0x40) = XYZ(w + 0x5B, 0x8620);
        } else {
            P64(q + 0x30) = 0;
            P64(q + 0x40) = 0;
        }
    }

    /* musou bar */
    P64(0x720) = XYZ(x86 + 0x57, 0x8640);
    P64(0x760) = XYZ(x86 + 0x57, 0x85B0);
    P64(0x770) = XYZ(x86 + 0x77, 0x8640);
    P64(0x3B0) = XYZ(x86 + 0x5B, 0x8620);
    P64(0x4F0) = XYZ(x88 + 0x57, 0x8620);
    func_0025C160(b + 0x4B0, S16(o, 0x88) / S16(set, 0xC4));

    /* life bar */
    P64(0x810) = XYZ(x80 + 0x57, 0x85B0);
    P64(0x850) = XYZ(x80 + 0x57, 0x8540);
    P64(0x860) = XYZ(x80 + 0x77, 0x85B0);
    P64(0x360) = XYZ(x80 + 0x5B, 0x85A0);
    P64(0x4A0) = XYZ(x82 + 0x57, 0x8598);
    P64(0x400) = XYZ(x84 + 0x57, 0x8598);

    /* life colour: red under a quarter (at most 50), yellow under a half (at most 100) */
    red = 0;
    yellow = 0;
    lim = S16(o, 0x80) / 4 < 50 ? S16(o, 0x80) / 4 : 50;
    if (S16(o, 0x82) < lim) {
        red = 1;
        P64(0x3E0) = 0x3F80000078272560ULL;
    } else {
        lim = S16(o, 0x80) / 2 < 100 ? S16(o, 0x80) / 2 : 100;
        if (S16(o, 0x82) < lim) {
            yellow = 1;
            P64(0x3E0) = 0x3F800000781E5069ULL;
        } else {
            P64(0x3E0) = 0x3F80000078404F26ULL;
        }
    }
    func_0025BE80(b + 0x460, red, yellow, S16(o, 0x82) == S16(o, 0x80));

    /* experience dial: experience over the experience needed for the next level (table of
     * experience per level at 0x428348) */
    exp = *(u32 *)(set + 0x98);
    if ((u8)func_002F41E0(officer) < 0x13) {
        u32 lv = (u8)func_002F41E0(officer);

        if (lv < 0x13)
            need = *(u32 *)PS2_PTR(0x00428348 + ((lv + 1) & 0xFF) * 4)
                   - *(u32 *)PS2_PTR(0x00428348 + lv * 4);
        else
            need = 100000;
    } else {
        need = (*(u32 *)PS2_PTR(0x00428394) - *(u32 *)PS2_PTR(0x00428390)) >> 1;
    }
    count = (int)(((float)exp / (float)need) * 12.0f);
    k = 0;
    for (i = 0; i < 3; i++) {
        u32 q = 0x9B0 + i * 0x90;

        for (j = 0; j < 5; j++) {
            P64(q + 0x40 + j * 0x10) = dial_pos(k < count ? k : count);
            if (j < 4)
                k++;
        }
    }

    /* frame flash: grows while one of the 4 flags is set, shrinks otherwise */
    empty = 1;
    for (i = 0; i < 4; i++) {
        if (st[0x14 + i] != 0)
            empty = 0;
    }
    if (empty) {
        *(int *)st = *(int *)st < 2 ? 0 : *(int *)st - 1;
        alpha = 0;
    } else {
        int c = *(int *)st + 1;

        if (c > 20)
            c = 20;
        *(int *)st = c;
        alpha = (c << 7) / 10;
        if (alpha > 0x80)
            alpha = 0x80;
    }
    f = vu0_cos(((float)*(int *)st * 1.5707964f) / 20.0f) * 16.0f;
    func_0025AD70(side, b, (int)-f, (int)f, alpha);

    /* musou stock icons */
    x = 0x44;
    stock = S16(o, 0x88) / S16(set, 0xC4);
    stocks_ok = func_0025C850(b, blocks, side, 0x44, 0x16B);
    gauge_ok = func_0025C3C0(b, stock, side, 0x44, 0x16B);
    for (i = 0; i < blocks; i++) {
        u8 *e = b + 0x8C0 + i * 0x50;

        if (stocks_ok == 0 && i == blocks - 1)
            continue;
        full = 0;
        if (gauge_ok == 0 && stock == i + 1)
            full = 1;
        else if (i + 1 < stock)
            full = 1;
        if (full) {
            *(u64 *)(e + 0x18) = func_00106C90(g_0068F0F0, 0x3F40);
            func_0025C750(e);
        } else {
            *(u64 *)(e + 0x18) = func_00106C90(g_0068F0F0, 0x3F41);
            *(u64 *)(e + 0x20) = 0x3F80000080808080ULL;
        }
        *(u64 *)(e + 0x30) = XYZ(x, line_y(0x16B));
        *(u64 *)(e + 0x40) = XYZ(x + 0x10, line_y(0x16B) + 0x12 * 8);
        x += 0xE;
    }
}
