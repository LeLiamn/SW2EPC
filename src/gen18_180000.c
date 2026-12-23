/*
 * gen18_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 25 % of the original (calls and return values checked against the machine code). Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_007BABE0[0x18];
extern u8 g_007BAC0C[0x18];
extern u8 g_007BFB20[0x18];
extern u8 g_007BFB3C[0x18];
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_00411590[];
extern u8 g_004593A8[0x400];
extern u8 g_00669F60[];
extern u8 g_00669F9C[];
extern u8 g_0068F0F8[];
extern u8 g_006939DC[];
extern u8 g_006939F0[];
extern u8 g_006AA574[];
extern u8 g_00730DE0[];
extern u8 g_00730DE4[];
extern u8 g_00730DE8[];
extern u8 g_00730DF0[];
extern u8 g_00730DF4[];
extern u8 g_00730E14[];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[];
extern u8 g_007BA8B0[0x10];
extern u8 g_007BAA64[];
extern u8 g_007BAC00[0x14];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern u8 g_007BFB30[0x14];
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_70000130 (*(int *)PS2_PTR(0x70000130))   /* (scratchpad) */
#define g_70000134 (*(int *)PS2_PTR(0x70000134))   /* (scratchpad) */
#define g_70000138 (*(int *)PS2_PTR(0x70000138))   /* (scratchpad) */
#define g_7000013C (*(int *)PS2_PTR(0x7000013C))   /* (scratchpad) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */
#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */
#define g_700001D4 (*(int *)PS2_PTR(0x700001D4))   /* (scratchpad) */
#define g_700001E0 (*(int *)PS2_PTR(0x700001E0))   /* (scratchpad) */


#ifndef SW2E_PC
extern u8 g_00693970[];
#endif

/* Whether unit record `r` is alive (+0x80 bit 0, none of 0x08C40002). */
static inline int alive_1EC790(u8 *r)
{
    int ok = 0;

    if (*(u32 *)(r + 0x80) & 1) {
        int v = !(*(u32 *)(r + 0x80) & 0x8C40002);

        if (v)
            ok = 1;
    }
    return ok;
}

/* 0x001EC790, 0x16C bytes, matching. Steps the unit records (0x1AD of 0x88 bytes at 0x00693970) in
 * turn from the saved position 0x006AA574 until the time budget runs out (func_00102360 sets
 * `stop`): for each alive one (+0x80 bit 0, none of 0x08C40002) its state (func_001EC5C0 /
 * func_001EC620 by flags) and func_001EC650, then +0x6C gets the clock 0x00669F9C. */
void func_001EC790(void)
{
    u32 n;
    u32 i;
    u32 h;
    u8 *r;
    int stop;
    int ok;

    stop = 0;
#ifdef SW2E_PC
    h = func_00102360(48000, (void *)PS2_PTR(0x1BB750), &stop);
#else
    h = func_00102360(48000, (void *)func_001BB750, &stop);
#endif
    n = 0;
    i = *(u32 *)g_006AA574;
    do {
        if (stop != 0)
            break;
#ifdef SW2E_PC
        r = (u8 *)PS2_PTR(0x00693970) + i * 0x88;
#else
        r = g_00693970 + i * 0x88;
#endif
        if (i < 0x1AC)
            i++;
        else
            i = 0;
        ok = alive_1EC790(r);
        if (ok) {
            if (!(*(u32 *)(r + 0x80) & 0x10C1B0)) {
                if (*(u32 *)(r + 0x80) & 0x20000)
                    func_001EC620(PS2_ADDR(r));
                else
                    func_001EC5C0(r);
            } else if (*(u32 *)(r + 0x80) & 0x40) {
                func_001EC620(PS2_ADDR(r));
            }
            func_001EC650(r);
            *(u32 *)(r + 0x6C) = *(u32 *)g_00669F9C;
        }
        n++;
    } while (n < 0x1AD);
    *(u32 *)g_006AA574 = i;
    func_00102340((void *)PS2_PTR(h));
}

/* 0x0020A7E0, 0x184 bytes, matching. Where segment `seg` (two PS2 points, x +0, y +4, z +8) crosses the
 * side `side` of box `b` (x0 +0, y0 +4, z0 +8, x1 +0x10, y1 +0x14, z1 +0x18): the crossed face
 * (side bit 0 picks the axis; +4 when the first point lies below it), or 8 when the segment
 * stays outside or passes above the slope's height. */
int func_0020A7E0(int *seg, float *b, int side)
{
    float h = b[5] - b[1];
    float *p0;
    u8 a;
    u8 c;
    float *p1;
    int r;
    float t, v, d, den;
    float *q;

    if ((side & 1) != 0) {
        c = 2;
        a = 0;
        r = 0;
    } else {
        c = 0;
        r = 2;
        a = 2;
    }
    q = b + a;
    p0 = (float *)PS2_PTR(seg[0]);
    if (t = q[0], p0[a] < t) {
        p1 = (float *)PS2_PTR(seg[1]);
        r += 4;
        t = (p0[a] - q[0]) / (p1[a] - p0[a]);
    } else if (!(p0[a] <= q[4])) {
        p1 = (float *)PS2_PTR(seg[1]);
        t = (q[4] - p0[a]) / (p1[a] - p0[a]);
    } else {
        return 8;
    }
    v = 0.0f + p0[c] + t * (p1[c] - p0[c]);
    den = b[c] - (b + c)[4];
    if (side == 0)
        d = b[4] - v;
    else if (side == 1)
        d = b[6] - v;
    else if (side == 2)
        d = v - b[0];
    else
        d = v - b[2];
    v = b[5] + d * h / den;
    if (p0[1] < v && p1[1] < v)
        r = 8;
    return r;
}

/* A cell coordinate (0-31) (the original tests it as an int). */
static inline int cell_in(int v)
{
    return v >= 0 && v < 0x20;
}
#ifdef SW2E_PC
#define CELL_CMP ((unsigned char *)PS2_PTR(0x229F60))
#else
#define CELL_CMP ((unsigned char *)func_00229F60)
#endif

/* 0x0022A6B0, 0xC4 bytes. */
void func_0022A6B0(int param_1, int param_2)
{
    int *piVar4 = (int *)PS2_PTR(param_1);
    int base = *piVar4;
    int a, c;
    u32 uVar5;
    int iVar3;

    if (param_2 == 0 || (a = *(u8 *)PS2_PTR(param_2)) < 0 || a >= 0x20
        || (c = ((u8 *)PS2_PTR(param_2))[1]) < 0 || c >= 0x20)
        uVar5 = 0;
    else
        uVar5 = *(u32 *)PS2_PTR(*(int *)PS2_PTR(base + 4) + (a + c * 0x20) * 4);
    func_0022A000((u32 *)(piVar4 + 0x1C), uVar5);
    func_0022A000((u32 *)(piVar4 + 0x88), uVar5);  /* a1 left from the call above */
    func_0022A1F0((u8 *)(piVar4 + 0xC), PS2_ADDR(piVar4 + 0x1C), PS2_ADDR(piVar4 + 0x88), 0);
    piVar4[2] = 0;
    piVar4[3] = 0;
    func_0022A200((int *)PS2_PTR(param_1), (unsigned char *)(piVar4 + 0xC));
    iVar3 = func_00229E50(piVar4[3], CELL_CMP);
    piVar4[3] = iVar3;
}

/* 0x0022A900, 0xC4 bytes. */
void func_0022A900(int param_1, int param_2, int param_3)
{
    int *piVar4 = (int *)PS2_PTR(param_1);
    int base = *piVar4;
    int a, c;
    u32 uVar5;
    int iVar3;

    if (param_2 != 0 && (a = *(u8 *)PS2_PTR(param_2), cell_in(a))
        && (c = ((u8 *)PS2_PTR(param_2))[1], cell_in(c)))
        uVar5 = *(u32 *)PS2_PTR(*(int *)PS2_PTR(base + 4) + (a + c * 0x20) * 4);
    else
        uVar5 = 0;
    func_0022A000((u32 *)(piVar4 + 0x1C), uVar5);
    func_0022A010((u8 *)(piVar4 + 0xAC), (int)uVar5, param_3);
    func_0022A1F0((u8 *)(piVar4 + 0xC), PS2_ADDR(piVar4 + 0x1C), PS2_ADDR(piVar4 + 0xAC), 0);
    piVar4[2] = 0;
    piVar4[3] = 0;
    func_0022A200((int *)PS2_PTR(param_1), (unsigned char *)(piVar4 + 0xC));
    iVar3 = func_00229E50(piVar4[3], CELL_CMP);
    piVar4[3] = iVar3;
}

/* 0x002911C0, 0x488 bytes. Draws the twelve sprites of the table at 0x00411590 (x, y, w, h,
 * u, v, uw, vh, flip, -: 10 words each) with texture 0x3F55; flipped ones (+0x20 != 0) are
 * mirrored left to right. */
typedef struct { int x, y, w, h, u, v, uw, vh, flip, pad; } Sprite_2911C0;
#define SY_2911C0(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define UV_2911C0(u, v) ((long long)(int)((u) << 4 | 8) | (long long)(int)((v) << 4 | 8) << 16)
#define XY_2911C0(x, yy) ((long long)((x) * 16 + 0x7000) | \
                          (long long)(((yy) * 16 - 0xE00) / g_70000154 + 0x8000) << 16 | (unsigned long long)0xFFFE << 32)
static inline void sprite_2911C0(unsigned long long *d, int x, int u, int y, int w, int v, int vh, int h, int uw)
{
    int yy;
    int yy2;

    d[5] = UV_2911C0(u, v + 0x48);
    d[4] = 0x3F80000080808080;
    d[7] = UV_2911C0(uw - 1 + u, vh - 1 + (v + 0x48));
    yy = SY_2911C0(y);
    d[6] = XY_2911C0(x, yy);
    yy2 = SY_2911C0(h + y);
    d[8] = XY_2911C0(w + x, yy2);
}
void func_002911C0(void)
{
    unsigned long long *p[12];
    Sprite_2911C0 *r;
    int x, y, w, h, u, v, uw, vh;
    int i;

    for (i = 0; i < 12; i++) {
        u8 *g = func_001050F0();

        *(unsigned long long *)(g + 0x10) = 0x8000000044;
        *(unsigned long long *)(g + 0x18) = 0x43;
        func_00105390(g);
        p[i] = (unsigned long long *)func_00105860(func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F55), 0);
        p[i][3] = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F55);
    }
    r = (Sprite_2911C0 *)g_00411590;
    for (i = 0; i < 12; i++, r++) {
        if (r->flip == 0) {
            sprite_2911C0(p[i], r->x, r->u, r->y, r->w, r->v, r->vh, r->h, r->uw);
        } else {
            x = r->x + r->w;
            sprite_2911C0(p[i], x, r->u, r->y, -r->w, r->v, r->vh, r->h, r->uw);
        }
    }
    for (i = 0; i < 12; i++)
        func_001059B0((u8 *)p[i]);
}

/* 0x002DF670, 0x48 bytes, matching. */
void func_002DF670(u8 *param_1)
{
    u8 *iVar1;
    u32 uVar2;

    uVar2 = *(u32 *)(param_1 + 0x14);
    iVar1 = (u8 *)PS2_PTR(*(int *)(param_1 + 0x10));
    func_002DCFA0(param_1);
    func_001FD4B0(*(float *)(iVar1 + 0x40), uVar2, *((u16 *)PS2_PTR(*(ps2ptr *)(iVar1 + 0x94))), PS2_ADDR(iVar1 + 0x50));
}

/* 0x003820C0, 0x120 bytes, matching. */
void func_003820C0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int iVar2;
    int uVar1;

    iVar2 = (int)param_2;
    if (param_5 != 0) {
        func_002C8500(param_2, param_3, 0, 0xDA, 0x18, 0x80, 1);
    } else {
        func_002C80A0(param_2, param_3, 0, 0xDA, 0x18, 0x80, 1);
    }
    func_003B5820(param_4, iVar2 + 0x10, param_3, 0, 0x80, 1);
    func_00381CA0(param_1, iVar2 + 0x29, param_3, param_4, 0);
    if (param_4 != 0x65) {
        func_003B5DF0(PS2_ADDR(((u8 *)PS2_PTR(((ps2ptr *)g_004593A8)[(int)param_4]))), iVar2 + 0x84, (int)param_3 + 3, 0, 0x80, 1);
    }
    uVar1 = func_00313F20(param_4);
    func_003B5CA0(uVar1, iVar2 + 0xA8, (int)param_3 + 8, 0, 0x80, 1);
}

/* 0x003853A0, 0x1174 bytes. */
void func_003853A0(void)
{
    int zb_8[4];
    u8 * iVar2;
    int iVar7;
    int iVar8;
    int sVar6;
    int uVar1;
    int uVar3;
    int uVar4;
    int uVar5;
    int uVar9;

    iVar2 = (u8 *)(func_00365450());
    iVar7 = *(int *)(iVar2 + 0x48);
    if (iVar7 == 4) {
        func_003B2390((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), 1);
        sVar6 = (*(short *)((u8 *)zb_8 + 2)) + -0x30;
        *(u16 *)(iVar2 + 0x100) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0x102) = (*(short *)((u8 *)zb_8 + 2));
        *(u16 *)(iVar2 + 0x104) = 0x98;
        *(u16 *)(iVar2 + 0x106) = 0x30;
        *(u16 *)(iVar2 + 0x108) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0x10A) = (*(short *)((u8 *)zb_8 + 2));
        *(u16 *)(iVar2 + 0x10C) = 0x98;
        *(u16 *)(iVar2 + 0x10E) = 0x30;
        *(u8 *)(iVar2 + 0x112) = 0;
        *(u8 *)(iVar2 + 0x113) = 0;
        *(u8 *)(iVar2 + 0x110) = 0x80;
        *(u8 *)(iVar2 + 0x111) = 0x80;
        *(u16 *)(iVar2 + 0x108) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0x10A) = (*(short *)((u8 *)zb_8 + 2)) - sVar6;
        *(u16 *)(iVar2 + 0x10C) = 0x98;
        *(u16 *)(iVar2 + 0x10E) = 0x30;
        *(u8 *)(iVar2 + 0x111) = 0x80;
        *(u8 *)(iVar2 + 0x112) = 0xF;
        func_003B2360((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), 1);
        *(u16 *)(iVar2 + 0x60) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0x62) = (*(short *)((u8 *)zb_8 + 2));
        *(u16 *)(iVar2 + 100) = 0xE0;
        *(u16 *)(iVar2 + 0x66) = 0x28;
        *(u16 *)(iVar2 + 0x68) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0x6A) = (*(short *)((u8 *)zb_8 + 2));
        *(u16 *)(iVar2 + 0x6C) = 0xE0;
        *(u16 *)(iVar2 + 0x6E) = 0x28;
        *(u8 *)(iVar2 + 0x72) = 0;
        *(u8 *)(iVar2 + 0x73) = 0;
        *(u8 *)(iVar2 + 0x70) = 0x80;
        *(u8 *)(iVar2 + 0x71) = 0x80;
        *(u16 *)(iVar2 + 0x68) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0x6A) = (*(short *)((u8 *)zb_8 + 2)) - sVar6;
        *(u16 *)(iVar2 + 0x6C) = 0xE0;
        *(u16 *)(iVar2 + 0x6E) = 0x28;
        *(u8 *)(iVar2 + 0x71) = 0x80;
        *(u8 *)(iVar2 + 0x72) = 0xF;
        func_00383C10((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), 1);
        *(u16 *)(iVar2 + 0xB0) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0xB2) = (*(short *)((u8 *)zb_8 + 2));
        *(u16 *)(iVar2 + 0xB4) = 0x50;
        *(u16 *)(iVar2 + 0xB6) = 0x20;
        *(u16 *)(iVar2 + 0xB8) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0xBA) = (*(short *)((u8 *)zb_8 + 2));
        *(u16 *)(iVar2 + 0xBC) = 0x50;
        *(u16 *)(iVar2 + 0xBE) = 0x20;
        *(u8 *)(iVar2 + 0xC2) = 0;
        *(u8 *)(iVar2 + 0xC3) = 0;
        *(u8 *)(iVar2 + 0xC0) = 0x80;
        *(u8 *)(iVar2 + 0xC1) = 0x80;
        *(u16 *)(iVar2 + 0xB8) = (*(u16 *)((u8 *)zb_8 + 0));
        *(short *)(iVar2 + 0xBA) = (*(short *)((u8 *)zb_8 + 2)) - sVar6;
        *(u16 *)(iVar2 + 0xBC) = 0x50;
        *(u16 *)(iVar2 + 0xBE) = 0x20;
        *(u8 *)(iVar2 + 0xC1) = 0x80;
        *(u8 *)(iVar2 + 0xC2) = 0xF;
    }
    else if (iVar7 == 2) {
        iVar7 = 0;
        do {
            if (iVar7 == 0) {
                iVar8 = 0;
            }
            else {
                iVar8 = iVar7 + -1;
            }
            uVar5 = 0x80;
            if (iVar8 == 3) {
                uVar5 = 0x4C;
            }
            else if (iVar8 == 2) {
                uVar5 = 0x60;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar5 = 0x60;
            }
            uVar9 = 0x80;
            if (iVar7 == 3) {
                uVar9 = 0x4C;
            }
            else if (iVar7 == 2) {
                uVar9 = 0x60;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar9 = 0x60;
            }
            func_003B2390((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar8);
            uVar4 = 0x98;
            if (iVar8 == 3) {
                uVar4 = 0x5B;
            }
            else if (iVar8 == 2) {
                uVar4 = 0x72;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar4 = 0x72;
            }
            uVar3 = 0x30;
            if (iVar8 == 3) {
                uVar3 = 0x1C;
            }
            else if (iVar8 == 2) {
                uVar3 = 0x24;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar3 = 0x24;
            }
            *(u16 *)(iVar2 + 0xEC) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xEE) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF0) = uVar4;
            *(u16 *)(iVar2 + 0xF2) = uVar3;
            *(u16 *)(iVar2 + 0xF4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xF6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF8) = uVar4;
            *(u16 *)(iVar2 + 0xFA) = uVar3;
            *(u8 *)(iVar2 + 0xFE) = 0;
            *(u8 *)(iVar2 + 0xFF) = 0;
            uVar1 = uVar5;
            if (iVar7 == 0) {
                uVar1 = 0;
            }
            *(u8 *)(iVar2 + 0xFC) = uVar1;
            uVar1 = uVar5;
            if (iVar7 == 0) {
                uVar1 = 0;
            }
            *(u8 *)(iVar2 + 0xFD) = uVar1;
            func_003B2390((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0x98;
            if (iVar7 == 3) {
                uVar4 = 0x5B;
            }
            else if (iVar7 == 2) {
                uVar4 = 0x72;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0x72;
            }
            uVar3 = 0x30;
            if (iVar7 == 3) {
                uVar3 = 0x1C;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x24;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x24;
            }
            *(u16 *)(iVar2 + 0xF4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xF6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF8) = uVar4;
            *(u16 *)(iVar2 + 0xFA) = uVar3;
            *(u8 *)(iVar2 + 0xFD) = uVar9;
            *(u8 *)(iVar2 + 0xFE) = 0xF;
            func_003B2360((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar8);
            uVar4 = 0xE0;
            if (iVar8 == 3) {
                uVar4 = 0x86;
            }
            else if (iVar8 == 2) {
                uVar4 = 0xA8;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar4 = 0xA8;
            }
            uVar3 = 0x28;
            if (iVar8 == 3) {
                uVar3 = 0x18;
            }
            else if (iVar8 == 2) {
                uVar3 = 0x1E;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar3 = 0x1E;
            }
            *(u16 *)(iVar2 + 0x4C) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x4E) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x50) = uVar4;
            *(u16 *)(iVar2 + 0x52) = uVar3;
            *(u16 *)(iVar2 + 0x54) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x56) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x58) = uVar4;
            *(u16 *)(iVar2 + 0x5A) = uVar3;
            *(u8 *)(iVar2 + 0x5E) = 0;
            *(u8 *)(iVar2 + 0x5F) = 0;
            uVar1 = uVar5;
            if (iVar7 == 0) {
                uVar1 = 0;
            }
            *(u8 *)(iVar2 + 0x5C) = uVar1;
            uVar1 = uVar5;
            if (iVar7 == 0) {
                uVar1 = 0;
            }
            *(u8 *)(iVar2 + 0x5D) = uVar1;
            func_003B2360((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0xE0;
            if (iVar7 == 3) {
                uVar4 = 0x86;
            }
            else if (iVar7 == 2) {
                uVar4 = 0xA8;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0xA8;
            }
            uVar3 = 0x28;
            if (iVar7 == 3) {
                uVar3 = 0x18;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x1E;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x1E;
            }
            *(u16 *)(iVar2 + 0x54) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x56) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x58) = uVar4;
            *(u16 *)(iVar2 + 0x5A) = uVar3;
            *(u8 *)(iVar2 + 0x5D) = uVar9;
            *(u8 *)(iVar2 + 0x5E) = 0xF;
            func_00383C10((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar8);
            uVar4 = 0x50;
            if (iVar8 == 3) {
                uVar4 = 0x30;
            }
            else if (iVar8 == 2) {
                uVar4 = 0x3C;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar4 = 0x3C;
            }
            uVar3 = 0x20;
            if (iVar8 == 3) {
                uVar3 = 0x13;
            }
            else if (iVar8 == 2) {
                uVar3 = 0x18;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar3 = 0x18;
            }
            *(u16 *)(iVar2 + 0x9C) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x9E) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xA0) = uVar4;
            *(u16 *)(iVar2 + 0xA2) = uVar3;
            *(u16 *)(iVar2 + 0xA4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xA6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xA8) = uVar4;
            *(u16 *)(iVar2 + 0xAA) = uVar3;
            *(u8 *)(iVar2 + 0xAE) = 0;
            *(u8 *)(iVar2 + 0xAF) = 0;
            uVar1 = uVar5;
            if (iVar7 == 0) {
                uVar1 = 0;
            }
            *(u8 *)(iVar2 + 0xAC) = uVar1;
            if (iVar7 == 0) {
                uVar5 = 0;
            }
            *(u8 *)(iVar2 + 0xAD) = uVar5;
            func_00383C10((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0x50;
            if (iVar7 == 3) {
                uVar4 = 0x30;
            }
            else if (iVar7 == 2) {
                uVar4 = 0x3C;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0x3C;
            }
            uVar3 = 0x20;
            if (iVar7 == 3) {
                uVar3 = 0x13;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x18;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x18;
            }
            *(u16 *)(iVar2 + 0xA4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xA6) = (*(short *)((u8 *)zb_8 + 2));
            iVar7 = iVar7 + 1;
            *(u16 *)(iVar2 + 0xA8) = uVar4;
            *(u16 *)(iVar2 + 0xAA) = uVar3;
            *(u8 *)(iVar2 + 0xAD) = uVar9;
            *(u8 *)(iVar2 + 0xAE) = 0xF;
            iVar2 = iVar2 + 0x14;
        } while (iVar7 < 4);
    }
    else if (iVar7 == 1) {
        iVar7 = 0;
        do {
            iVar8 = 3;
            if (iVar7 != 3) {
                iVar8 = iVar7 + 1;
            }
            uVar5 = 0x80;
            if (iVar8 == 3) {
                uVar5 = 0x4C;
            }
            else if (iVar8 == 2) {
                uVar5 = 0x60;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar5 = 0x60;
            }
            uVar9 = 0x80;
            if (iVar7 == 3) {
                uVar9 = 0x4C;
            }
            else if (iVar7 == 2) {
                uVar9 = 0x60;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar9 = 0x60;
            }
            func_003B2390((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar8);
            uVar4 = 0x98;
            if (iVar8 == 3) {
                uVar4 = 0x5B;
            }
            else if (iVar8 == 2) {
                uVar4 = 0x72;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar4 = 0x72;
            }
            uVar3 = 0x30;
            if (iVar8 == 3) {
                uVar3 = 0x1C;
            }
            else if (iVar8 == 2) {
                uVar3 = 0x24;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar3 = 0x24;
            }
            *(u16 *)(iVar2 + 0xEC) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xEE) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF0) = uVar4;
            *(u16 *)(iVar2 + 0xF2) = uVar3;
            *(u16 *)(iVar2 + 0xF4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xF6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF8) = uVar4;
            *(u16 *)(iVar2 + 0xFA) = uVar3;
            *(u8 *)(iVar2 + 0xFE) = 0;
            *(u8 *)(iVar2 + 0xFF) = 0;
            uVar1 = uVar5;
            if (iVar7 == 3) {
                uVar1 = 0;
            }
            *(u8 *)(iVar2 + 0xFC) = uVar1;
            uVar1 = uVar5;
            if (iVar7 == 3) {
                uVar1 = 0;
            }
            *(u8 *)(iVar2 + 0xFD) = uVar1;
            func_003B2390((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0x98;
            if (iVar7 == 3) {
                uVar4 = 0x5B;
            }
            else if (iVar7 == 2) {
                uVar4 = 0x72;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0x72;
            }
            uVar3 = 0x30;
            if (iVar7 == 3) {
                uVar3 = 0x1C;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x24;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x24;
            }
            *(u16 *)(iVar2 + 0xF4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xF6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF8) = uVar4;
            *(u16 *)(iVar2 + 0xFA) = uVar3;
            *(u8 *)(iVar2 + 0xFD) = uVar9;
            *(u8 *)(iVar2 + 0xFE) = 0xF;
            func_003B2360((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar8);
            uVar4 = 0xE0;
            if (iVar8 == 3) {
                uVar4 = 0x86;
            }
            else if (iVar8 == 2) {
                uVar4 = 0xA8;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar4 = 0xA8;
            }
            uVar3 = 0x28;
            if (iVar8 == 3) {
                uVar3 = 0x18;
            }
            else if (iVar8 == 2) {
                uVar3 = 0x1E;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar3 = 0x1E;
            }
            *(u16 *)(iVar2 + 0x4C) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x4E) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x50) = uVar4;
            *(u16 *)(iVar2 + 0x52) = uVar3;
            *(u16 *)(iVar2 + 0x54) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x56) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x58) = uVar4;
            *(u16 *)(iVar2 + 0x5A) = uVar3;
            *(u8 *)(iVar2 + 0x5E) = 0;
            *(u8 *)(iVar2 + 0x5F) = 0;
            *(u8 *)(iVar2 + 0x5C) = uVar5;
            *(u8 *)(iVar2 + 0x5D) = uVar5;
            func_003B2360((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0xE0;
            if (iVar7 == 3) {
                uVar4 = 0x86;
            }
            else if (iVar7 == 2) {
                uVar4 = 0xA8;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0xA8;
            }
            uVar3 = 0x28;
            if (iVar7 == 3) {
                uVar3 = 0x18;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x1E;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x1E;
            }
            *(u16 *)(iVar2 + 0x54) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x56) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x58) = uVar4;
            *(u16 *)(iVar2 + 0x5A) = uVar3;
            *(u8 *)(iVar2 + 0x5D) = uVar9;
            *(u8 *)(iVar2 + 0x5E) = 0xF;
            func_00383C10((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar8);
            uVar4 = 0x50;
            if (iVar8 == 3) {
                uVar4 = 0x30;
            }
            else if (iVar8 == 2) {
                uVar4 = 0x3C;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar4 = 0x3C;
            }
            uVar3 = 0x20;
            if (iVar8 == 3) {
                uVar3 = 0x13;
            }
            else if (iVar8 == 2) {
                uVar3 = 0x18;
            }
            else if ((iVar8 != 1) && (iVar8 == 0)) {
                uVar3 = 0x18;
            }
            *(u16 *)(iVar2 + 0x9C) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x9E) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xA0) = uVar4;
            *(u16 *)(iVar2 + 0xA2) = uVar3;
            *(u16 *)(iVar2 + 0xA4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xA6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xA8) = uVar4;
            *(u16 *)(iVar2 + 0xAA) = uVar3;
            *(u8 *)(iVar2 + 0xAE) = 0;
            *(u8 *)(iVar2 + 0xAF) = 0;
            *(u8 *)(iVar2 + 0xAC) = uVar5;
            *(u8 *)(iVar2 + 0xAD) = uVar5;
            func_00383C10((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0x50;
            if (iVar7 == 3) {
                uVar4 = 0x30;
            }
            else if (iVar7 == 2) {
                uVar4 = 0x3C;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0x3C;
            }
            uVar3 = 0x20;
            if (iVar7 == 3) {
                uVar3 = 0x13;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x18;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x18;
            }
            *(u16 *)(iVar2 + 0xA4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xA6) = (*(short *)((u8 *)zb_8 + 2));
            iVar7 = iVar7 + 1;
            *(u16 *)(iVar2 + 0xA8) = uVar4;
            *(u16 *)(iVar2 + 0xAA) = uVar3;
            *(u8 *)(iVar2 + 0xAD) = uVar9;
            *(u8 *)(iVar2 + 0xAE) = 0xF;
            iVar2 = iVar2 + 0x14;
        } while (iVar7 < 4);
    }
    else if (iVar7 == 3) {
        iVar7 = 0;
        do {
            uVar5 = 0x80;
            if (iVar7 == 3) {
                uVar5 = 0x4C;
            }
            else if (iVar7 == 2) {
                uVar5 = 0x60;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar5 = 0x60;
            }
            func_003B2390((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0x98;
            if (iVar7 == 3) {
                uVar4 = 0x5B;
            }
            else if (iVar7 == 2) {
                uVar4 = 0x72;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0x72;
            }
            uVar3 = 0x30;
            if (iVar7 == 3) {
                uVar3 = 0x1C;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x24;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x24;
            }
            *(u16 *)(iVar2 + 0xEC) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xEE) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF0) = uVar4;
            *(u16 *)(iVar2 + 0xF2) = uVar3;
            *(u16 *)(iVar2 + 0xF4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xF6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF8) = uVar4;
            *(u16 *)(iVar2 + 0xFA) = uVar3;
            *(u8 *)(iVar2 + 0xFE) = 0;
            *(u8 *)(iVar2 + 0xFF) = 0;
            *(u8 *)(iVar2 + 0xFC) = 0;
            *(u8 *)(iVar2 + 0xFD) = 0;
            *(u16 *)(iVar2 + 0xF4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xF6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xF8) = uVar4;
            *(u16 *)(iVar2 + 0xFA) = uVar3;
            *(u8 *)(iVar2 + 0xFD) = uVar5;
            *(u8 *)(iVar2 + 0xFE) = 0;
            func_003B2360((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0xE0;
            if (iVar7 == 3) {
                uVar4 = 0x86;
            }
            else if (iVar7 == 2) {
                uVar4 = 0xA8;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0xA8;
            }
            uVar3 = 0x28;
            if (iVar7 == 3) {
                uVar3 = 0x18;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x1E;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x1E;
            }
            *(u16 *)(iVar2 + 0x4C) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x4E) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x50) = uVar4;
            *(u16 *)(iVar2 + 0x52) = uVar3;
            *(u16 *)(iVar2 + 0x54) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x56) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x58) = uVar4;
            *(u16 *)(iVar2 + 0x5A) = uVar3;
            *(u8 *)(iVar2 + 0x5E) = 0;
            *(u8 *)(iVar2 + 0x5F) = 0;
            *(u8 *)(iVar2 + 0x5C) = 0;
            *(u8 *)(iVar2 + 0x5D) = 0;
            *(u16 *)(iVar2 + 0x54) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x56) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0x58) = uVar4;
            *(u16 *)(iVar2 + 0x5A) = uVar3;
            *(u8 *)(iVar2 + 0x5D) = uVar5;
            *(u8 *)(iVar2 + 0x5E) = 0;
            func_00383C10((short unsigned int *)(((void *)((u8 *)zb_8 + 0))), iVar7);
            uVar4 = 0x50;
            if (iVar7 == 3) {
                uVar4 = 0x30;
            }
            else if (iVar7 == 2) {
                uVar4 = 0x3C;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar4 = 0x3C;
            }
            uVar3 = 0x20;
            if (iVar7 == 3) {
                uVar3 = 0x13;
            }
            else if (iVar7 == 2) {
                uVar3 = 0x18;
            }
            else if ((iVar7 != 1) && (iVar7 == 0)) {
                uVar3 = 0x18;
            }
            *(u16 *)(iVar2 + 0x9C) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0x9E) = (*(short *)((u8 *)zb_8 + 2));
            iVar7 = iVar7 + 1;
            *(u16 *)(iVar2 + 0xA0) = uVar4;
            *(u16 *)(iVar2 + 0xA2) = uVar3;
            *(u16 *)(iVar2 + 0xA4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xA6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xA8) = uVar4;
            *(u16 *)(iVar2 + 0xAA) = uVar3;
            *(u8 *)(iVar2 + 0xAE) = 0;
            *(u8 *)(iVar2 + 0xAF) = 0;
            *(u8 *)(iVar2 + 0xAC) = 0;
            *(u8 *)(iVar2 + 0xAD) = 0;
            *(u16 *)(iVar2 + 0xA4) = (*(u16 *)((u8 *)zb_8 + 0));
            *(short *)(iVar2 + 0xA6) = (*(short *)((u8 *)zb_8 + 2));
            *(u16 *)(iVar2 + 0xA8) = uVar4;
            *(u16 *)(iVar2 + 0xAA) = uVar3;
            *(u8 *)(iVar2 + 0xAD) = uVar5;
            *(u8 *)(iVar2 + 0xAE) = 0;
            iVar2 = iVar2 + 0x14;
        } while (iVar7 < 4);
    }
}

/* 0x0039F590, 0x24C bytes. The seven-line Empire window's step (the twin of 0x003E7C10): its box
 * animation (0x001AE550 on the window 0x002EE5E0, state 0x007BAC00: x +0, y +4, speed +8, flag bit
 * 0 of +0xD, window +0x10) and, by the screen mode +0x220 of 0x002FC2C0()'s +0x694: 0 the seven
 * lines' slide offsets (0x007BABE0) and the cursor, 1 the description box. */
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } Bits8_3E7C10;
extern float g_007BAC08[];                 /* the box speed */
extern u32 g_007BAC10[];                   /* the window (PS2 address) */
void func_0039F590(void)
{
    u8 *m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    int w = func_002EE5E0();
    char done;

    g_007BAC10[0] = w;
    done = func_001AE550(g_007BAC08[0], (void *)PS2_PTR(w), (short *)g_007BAC00, g_007BAC0C, 0);
    ((Bits8_3E7C10 *)(g_007BAC00 + 0xD))->f0 = done;
    if (((Bits8_3E7C10 *)(g_007BAC00 + 0xD))->f0) {
        int n = func_002ED160();

        if (n < 0x18) {
            ((Bits8_3E7C10 *)(g_007BAC00 + 0xD))->f0 = 0;
            ((u8 *)PS2_PTR(g_007BAC10[0]))[0x13] = n;
        } else {
            ((u8 *)PS2_PTR(g_007BAC10[0]))[0x13] = 0x18;
        }
    }
    switch (*(int *)(m + 0x220)) {
    case 0: {
        short y;
        short x;
        u8 *c;
        int k;
        int i;
        int *out;
        int v;

        c = (u8 *)PS2_PTR(g_007BAC10[0]) + 0x13;
        i = 0;
        k = 0;
        out = (int *)g_007BABE0;
        y = *(short *)(g_007BAC00 + 4);
        x = *(short *)g_007BAC00;
        for (; i < 7; i++, k += 2, out++) {
            v = x - y * (k - (*c - 10)) / 10;
            if (v > 0x10)
                v = 0x10;
            *out = 0x10 - v;
        }
        func_003889B0((int *)g_007BABE0, 7, (func_002ED150() != 0) ^ 1);
        if (((Bits8_3E7C10 *)(g_007BAC00 + 0xD))->f0)
            func_0037EB40((u8 *)func_0030D7D0(), func_003890A0(), -1);
        break;
    }
    case 1:
        func_00388710();
        func_0037EB40((u8 *)func_0030D7D0(), func_003890A0(), *(u32 *)(m + 0x214));
        func_0037EAA0(PS2_ADDR(func_0030D7D0()), func_0031D690(m), 0x154, 0x68, 0x80);
        break;
    }
}
/* MISSING ['0x7bac08'] */

/* 0x003E7C10, 0x24C bytes. The Empire command window's step: its box animation (0x001AE550 on
 * the window 0x002EE5E0, state 0x007BFB30: x +0, y +4, speed +8, flag bit 0 of +0xD, window +0x10)
 * and, by the screen mode +0x220 of 0x002FC2C0()'s +0x694: 0 the four lines' slide offsets
 * (0x007BFB20) and the cursor, 1 the description box. */
extern float g_007BFB38[];                 /* the box speed */
extern u32 g_007BFB40[];                   /* the window (PS2 address) */
void func_003E7C10(void)
{
    u8 *m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    int w = func_002EE5E0();
    char done;

    g_007BFB40[0] = w;
    done = func_001AE550(g_007BFB38[0], (void *)PS2_PTR(w), (short *)g_007BFB30, g_007BFB3C, 0);
    ((Bits8_3E7C10 *)(g_007BFB30 + 0xD))->f0 = done;
    if (((Bits8_3E7C10 *)(g_007BFB30 + 0xD))->f0) {
        int n = func_002ED160();

        if (n < 0x12) {
            ((Bits8_3E7C10 *)(g_007BFB30 + 0xD))->f0 = 0;
            ((u8 *)PS2_PTR(g_007BFB40[0]))[0x13] = n;
        } else {
            ((u8 *)PS2_PTR(g_007BFB40[0]))[0x13] = 0x12;
        }
    }
    switch (*(int *)(m + 0x220)) {
    case 0: {
        short y;
        short x;
        u8 *c;
        int k;
        int i;
        int *out;
        int v;

        c = (u8 *)PS2_PTR(g_007BFB40[0]) + 0x13;
        i = 0;
        k = 0;
        out = (int *)g_007BFB20;
        y = *(short *)(g_007BFB30 + 4);
        x = *(short *)g_007BFB30;
        for (; i < 4; i++, k += 2, out++) {
            v = x - y * (k - (*c - 10)) / 10;
            if (v > 0x10)
                v = 0x10;
            *out = 0x10 - v;
        }
        func_003889B0((int *)g_007BFB20, 4, (func_002ED150() != 0) ^ 1);
        if (((Bits8_3E7C10 *)(g_007BFB30 + 0xD))->f0)
            func_0037EB40((u8 *)func_0030D7D0(), func_003890A0() + 7, -1);
        break;
    }
    case 1:
        func_00388710();
        func_0037EB40((u8 *)func_0030D7D0(), func_003890A0() + 7, *(u32 *)(m + 0x214));
        func_0037EAA0(PS2_ADDR(func_0030D7D0()), func_0031D690(m), 0x154, 0x68, 0x80);
        break;
    }
}
/* MISSING ['0x7bfb38'] */
