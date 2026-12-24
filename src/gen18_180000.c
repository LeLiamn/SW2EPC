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
#ifndef SW2E_PC      /* the original callers set the speed (f12) up last */
#define SW2E_OWN_PROTO_func_001AE550
int func_001AE550(void *w, short *pos, unsigned char *alpha, int z, float speed);
#define BOX_ANIM(f, w, p, a, z) func_001AE550(w, p, a, z, f)
#else
#define BOX_ANIM(f, w, p, a, z) func_001AE550(f, w, p, a, z)
#endif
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

/* The side windows' moves (state 0x00365450: mode +0x48, boxes at +0x4C, +0x9C and +0xEC, 0x14 bytes each:
 * from (x, y, w, h), to (x, y, w, h), alphas, steps, step). */
typedef struct {
    short x0, y0, w0, h0, x1, y1, w1, h1;
    u8 a0, a1, steps, step;
} SideMove;

typedef struct {
    u8 pad_00[0x48];
    int mode;
    SideMove m2[4], m3[4], m1[4];
} SideWindows;

static inline void box_from(SideMove *r, short bx, short by, short bw, short bh, u8 a0, u8 a1)
{
    r->x0 = bx;
    r->y0 = by;
    r->w0 = bw;
    r->h0 = bh;
    r->x1 = bx;
    r->y1 = by;
    r->w1 = bw;
    r->h1 = bh;
    r->steps = 0;
    r->step = 0;
    r->a0 = a0;
    r->a1 = a1;
}

static inline void box_to(SideMove *r, short bx, short by, short bw, short bh, u8 a1, u8 steps)
{
    r->x1 = bx;
    r->y1 = by;
    r->w1 = bw;
    r->h1 = bh;
    r->a1 = a1;
    r->steps = steps;
}

/* The windows' alphas and sizes by place (0 and 2 middle, 3 far, 1 front). */
static inline int place_alpha(int i)
{
    int v = 0x80;

    switch (i) {
    case 0:
        v = 0x60;
        break;
    case 1:
        break;
    case 2:
        v = 0x60;
        break;
    case 3:
        v = 0x4C;
        break;
    }
    return v;
}

static inline int place_w1(int i)
{
    int v = 0x98;

    switch (i) {
    case 0:
        v = 0x72;
        break;
    case 1:
        break;
    case 2:
        v = 0x72;
        break;
    case 3:
        v = 0x5B;
        break;
    }
    return v;
}

static inline int place_h1(int i)
{
    int v = 0x30;

    switch (i) {
    case 0:
        v = 0x24;
        break;
    case 1:
        break;
    case 2:
        v = 0x24;
        break;
    case 3:
        v = 0x1C;
        break;
    }
    return v;
}

static inline int place_w2(int i)
{
    int v = 0xE0;

    switch (i) {
    case 0:
        v = 0xA8;
        break;
    case 1:
        break;
    case 2:
        v = 0xA8;
        break;
    case 3:
        v = 0x86;
        break;
    }
    return v;
}

static inline int place_h2(int i)
{
    int v = 0x28;

    switch (i) {
    case 0:
        v = 0x1E;
        break;
    case 1:
        break;
    case 2:
        v = 0x1E;
        break;
    case 3:
        v = 0x18;
        break;
    }
    return v;
}

static inline int place_w3(int i)
{
    int v = 0x50;

    switch (i) {
    case 0:
        v = 0x3C;
        break;
    case 1:
        break;
    case 2:
        v = 0x3C;
        break;
    case 3:
        v = 0x30;
        break;
    }
    return v;
}

static inline int place_h3(int i)
{
    int v = 0x20;

    switch (i) {
    case 0:
        v = 0x18;
        break;
    case 1:
        break;
    case 2:
        v = 0x18;
        break;
    case 3:
        v = 0x13;
        break;
    }
    return v;
}

extern short g_004595F0[], g_004595F2[];

#pragma push
#pragma opt_propagation off
/* 0x00383C10, 0x30 bytes, matching. The third side window's place. */
static void func_00383C10(u16 *p, int k)
{
    int y;
    int x;

    x = g_004595F0[k * 2];
    y = g_004595F2[k * 2];
    p[0] = x;
    p[1] = y;
}
#pragma pop

/* 0x003853A0, 0x1174 bytes, matching. Sets the windows' moves for mode +0x48: 4 open, 2 / 1 turn one way or
 * the other, 3 show. */
void func_003853A0(void)
{
    SideWindows *s = (SideWindows *)func_00365450(), *r;
    int i, j, d, a, b;
    short x, y;
    int w, h;
    short p[4];                          /* (8 bytes reserved; the callees fill 2) */

    switch (s->mode) {
    case 3:
        for (i = 0, r = s; i < 4; i++, r = (SideWindows *)((u8 *)r + 0x14)) {
            a = place_alpha(i);
            func_003B2390((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w1(i);
            h = place_h1(i);
            box_from(r->m1, x, y, w, h, 0, 0);
            box_to(r->m1, x, y, w, h, a, 0);
            func_003B2360((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w2(i);
            h = place_h2(i);
            box_from(r->m2, x, y, w, h, 0, 0);
            box_to(r->m2, x, y, w, h, a, 0);
            func_00383C10((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w3(i);
            h = place_h3(i);
            box_from(r->m3, x, y, w, h, 0, 0);
            box_to(r->m3, x, y, w, h, a, 0);
        }
        break;
    case 1:
        for (i = 0, r = s; i < 4; i++, r = (SideWindows *)((u8 *)r + 0x14)) {
            j = i == 3 ? 3 : i + 1;
            a = place_alpha(j);
            b = place_alpha(i);
            func_003B2390((unsigned short *)p, j);
            x = p[0];
            y = p[1];
            w = place_w1(j);
            h = place_h1(j);
            box_from(r->m1, x, y, w, h, i == 3 ? 0 : (u8)a, i == 3 ? 0 : (u8)a);
            func_003B2390((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w1(i);
            h = place_h1(i);
            box_to(r->m1, x, y, w, h, b, 0xF);
            func_003B2360((unsigned short *)p, j);
            x = p[0];
            y = p[1];
            w = place_w2(j);
            h = place_h2(j);
            box_from(r->m2, x, y, w, h, a, a);
            func_003B2360((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w2(i);
            h = place_h2(i);
            box_to(r->m2, x, y, w, h, b, 0xF);
            func_00383C10((unsigned short *)p, j);
            x = p[0];
            y = p[1];
            w = place_w3(j);
            h = place_h3(j);
            box_from(r->m3, x, y, w, h, a, a);
            func_00383C10((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w3(i);
            h = place_h3(i);
            box_to(r->m3, x, y, w, h, b, 0xF);
        }
        break;
    case 2:
        for (i = 0, r = s; i < 4; i++, r = (SideWindows *)((u8 *)r + 0x14)) {
            j = i == 0 ? 0 : i - 1;
            a = place_alpha(j);
            b = place_alpha(i);
            func_003B2390((unsigned short *)p, j);
            x = p[0];
            y = p[1];
            w = place_w1(j);
            h = place_h1(j);
            box_from(r->m1, x, y, w, h, i == 0 ? 0 : (u8)a, i == 0 ? 0 : (u8)a);
            func_003B2390((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w1(i);
            h = place_h1(i);
            box_to(r->m1, x, y, w, h, b, 0xF);
            func_003B2360((unsigned short *)p, j);
            x = p[0];
            y = p[1];
            w = place_w2(j);
            h = place_h2(j);
            box_from(r->m2, x, y, w, h, i == 0 ? 0 : (u8)a, i == 0 ? 0 : (u8)a);
            func_003B2360((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w2(i);
            h = place_h2(i);
            box_to(r->m2, x, y, w, h, b, 0xF);
            func_00383C10((unsigned short *)p, j);
            x = p[0];
            y = p[1];
            w = place_w3(j);
            h = place_h3(j);
            box_from(r->m3, x, y, w, h, i == 0 ? 0 : (u8)a, i == 0 ? 0 : (u8)a);
            func_00383C10((unsigned short *)p, i);
            x = p[0];
            y = p[1];
            w = place_w3(i);
            h = place_h3(i);
            box_to(r->m3, x, y, w, h, b, 0xF);
        }
        break;
    case 4:
        func_003B2390((unsigned short *)p, 1);
        d = p[1] - 0x30;
        x = p[0];
        box_from(&s->m1[1], x, p[1], 0x98, 0x30, 0x80, 0x80);
        box_to(&s->m1[1], x, p[1] - d, 0x98, 0x30, 0x80, 0xF);
        func_003B2360((unsigned short *)p, 1);
        x = p[0];
        box_from(&s->m2[1], x, p[1], 0xE0, 0x28, 0x80, 0x80);
        box_to(&s->m2[1], x, p[1] - d, 0xE0, 0x28, 0x80, 0xF);
        func_00383C10((unsigned short *)p, 1);
        x = p[0];
        box_from(&s->m3[1], x, p[1], 0x50, 0x20, 0x80, 0x80);
        box_to(&s->m3[1], x, p[1] - d, 0x50, 0x20, 0x80, 0xF);
        break;
    }
}

/* 0x0039F590, 0x24C bytes, matching. The seven-line Empire window's step (the twin of 0x003E7C10): its box
 * animation (0x001AE550 on the window 0x002EE5E0, state 0x007BAC00: x +0, y +4, speed +8, flag bit
 * 0 of +0xD, window +0x10) and, by the screen mode +0x220 of 0x002FC2C0()'s +0x694: 0 the seven
 * lines' slide offsets (0x007BABE0) and the cursor, 1 the description box. */
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } Bits8_3E7C10;
#define MIN_16(v) (0x10 < (v) ? 0x10 : (v))
extern short g_007BAC00_xy[];              /* x, -, y */
extern float g_007BAC08[];                 /* the box speed */
extern u32 g_007BAC10[];                   /* the window (PS2 address) */
void func_0039F590(void)
{
    u8 *m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    int w = func_002EE5E0();
    char done;

    g_007BAC10[0] = w;
    done = BOX_ANIM(g_007BAC08[0], (void *)PS2_PTR(w), (short *)g_007BAC00, g_007BAC0C, 0);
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
        int i;

        for (i = 0; i < 7; i++)
            ((int *)g_007BABE0)[i] = 0x10 - MIN_16(g_007BAC00_xy[0]
                    - g_007BAC00_xy[2] * (i * 2 - (((u8 *)PS2_PTR(g_007BAC10[0]))[0x13] - 10)) / 10);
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

/* 0x003E7C10, 0x24C bytes, matching. The Empire command window's step: its box animation (0x001AE550 on
 * the window 0x002EE5E0, state 0x007BFB30: x +0, y +4, speed +8, flag bit 0 of +0xD, window +0x10)
 * and, by the screen mode +0x220 of 0x002FC2C0()'s +0x694: 0 the four lines' slide offsets
 * (0x007BFB20) and the cursor, 1 the description box. */
extern short g_007BFB30_xy[];              /* x, -, y */
extern float g_007BFB38[];                 /* the box speed */
extern u32 g_007BFB40[];                   /* the window (PS2 address) */
void func_003E7C10(void)
{
    u8 *m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    int w = func_002EE5E0();
    char done;

    g_007BFB40[0] = w;
    done = BOX_ANIM(g_007BFB38[0], (void *)PS2_PTR(w), (short *)g_007BFB30, g_007BFB3C, 0);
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
        int i;

        for (i = 0; i < 4; i++)
            ((int *)g_007BFB20)[i] = 0x10 - MIN_16(g_007BFB30_xy[0]
                    - g_007BFB30_xy[2] * (i * 2 - (((u8 *)PS2_PTR(g_007BFB40[0]))[0x13] - 10)) / 10);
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
