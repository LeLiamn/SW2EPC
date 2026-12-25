/*
 * custom_officer_draw.c - drawing of the officer creation screen between 0x003D3B50 and 0x003D7FF4
 * (screen state 0x003766C0, sprites of the bank 0x00376810): faces, icons, bars, the name header,
 * list pages of buttons (boxes at +0xAB0), slots, and the page frames. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00375C20   /* the original call here passes pointers */
#define SW2E_OWN_PROTO_func_003D4600   /* the original calls here pass a pointer */
#endif
#define SW2E_FILE_CUSTOM_OFFICER_DRAW_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

#ifndef SW2E_PC
void func_00375C20(int, u8 *, int, int *, int);
void func_003D4600(int, int, int, int, int, u8 *);
#define FRAME_PTR(p) (p)
#else
#define FRAME_PTR(p) PS2_ADDR(p)
#endif

extern int g_0045D0E0[2];                 /* (small data) */
extern int g_0041CBA0[];
extern int g_0041CBD0[0xD];
extern int g_0056CCA4[4];
extern float g_0056CCC0[], g_0056CCC4[];
extern char g_0045C480[];                /* "%s%s"? */

void func_0011ED38(void *p, int v, int n);
int func_001204B0(char *to, const char *f, ...);
void func_002C7310(int x, int y, int a, int w, int h, int c, int d);

#define FONT_COLOUR(c) (g_0056CCA4[0] = g_0056CCA4[1] = g_0056CCA4[2] = g_0056CCA4[3] = (c))

/* 0x003D3B50, 0xB8 bytes, matching. Draws the big face of officer record `k` (0..0x42). */
void func_003D3B50(int x, int y, int a, int b, int c, int k)
{
    if (k >= 0 && k < 0x43)
        func_001ABEA0(func_00376810(), k + 0x7A, x, y, 0, b, c, 0, 0, 0x40, 0x40, 0x80, a, 0);
}

/* 0x003D3C10, 0x44 bytes, matching. */
void func_003D3C10(void)
{
#ifdef SW2E_PC
    func_00375C20(0, PS2_ADDR(func_00376810()), 0, PS2_ADDR(g_0045D0E0), 1);
#else
    func_00375C20(0, func_00376810(), 0, g_0045D0E0, 1);
#endif
    func_00376100(1, 2, -1);
}

/* 0x003D3C60, 0x64 bytes, matching. The help line of the screen's page. */
void func_003D3C60(void)
{
    u8 *s = func_003766C0();

    if (*(int *)(s + 0xB0) == 0xC)
        func_00376100(-1, -1, -1);
    else
        func_00376100(1, g_0041CBA0[*(int *)(s + 0xB0)], -1);
}

/* 0x003D3CD0, 0x170 bytes, matching. Draws `a` then `b` in width 0x98 at size `size`, colour `col`. */
void func_003D3CD0(char *b, char *a, int x, int y, int al, int size, int col)
{
    char t[0x100];

    func_0011ED38(t, 0, 0xFF);
    func_001204B0(t, g_0045C480, a, b);
    g_0056CCA4[0] = col;
    g_0056CCA4[1] = col;
    g_0056CCA4[2] = col;
    g_0056CCA4[3] = col;
    g_0056CCC0[0] = (float)(u32)size;
    g_0056CCC4[0] = (float)(u32)size;
    func_00146B40((const unsigned char *)(t), x, y, 0x98, size, al, 0);
    g_0056CCC0[0] = 16.0f;
    g_0056CCC4[0] = 16.0f;
    g_0056CCA4[0] = 5;
    g_0056CCA4[1] = 5;
    g_0056CCA4[2] = 5;
    g_0056CCA4[3] = 5;
}

/* 0x003D3E40, 0x140 bytes, matching. A stat `v` as a gauge fraction (kinds 0/1 out of 350, 2/3 out of 250);
 * -1 for an unknown kind. */
float func_003D3E40(int v, int kind)
{
    switch (kind) {
    case 0:
        if (v < 0 || v > 0x15E)
            v = 0;
        return (float)v / 350.0f;
    case 1:
        if (v < 0 || v > 0x15E)
            v = 0;
        return (float)v / 350.0f;
    case 2:
        if (v < 0 || v > 0xFA)
            v = 0;
        return (float)v / 250.0f;
    case 3:
        if (v < 0 || v > 0xFA)
            v = 0;
        return (float)v / 250.0f;
    }
    return -1.0f;
}

/* 0x003D3F80, 0xFC bytes, matching. Draws icon `k` (0..0x8D), small or large. */
void func_003D3F80(int x, int y, int a, int b, int k, int big)
{
    if (k >= 0 && k < 0x8E) {
        int i;

        if (big != 0) {
            i = k + 0x14B;
            func_001ABEA0(func_00376810(), i, x, y, 0, 0x40, 0x40, 0, 0, 0x40, 0x40, (u8)a, b, 0);
        } else {
            i = k + 0xBD;
            func_001ABEA0(func_00376810(), i, x, y, 0, 0x20, 0x20, 0, 0, 0x20, 0x20, (u8)a, b, 0);
        }
    }
}

/* 0x003D43D0, 0x12C bytes, matching. A horizontal bar of width `w` (two caps and a middle). */
void func_003D43D0(int x, int y, int a, int w, int p4, int p5)
{
    int m = w - 8;

    func_001ABEA0(func_00376810(), 0x2C, x, y, a, 4, 4, 0, 0, 4, 4, p4, p5, 0);
    func_001ABEA0(func_00376810(), 0x2C, x + 4, y, a, m, 4, 4, 0, 8, 4, p4, p5, 0);
    func_001ABEA0(func_00376810(), 0x2C, x + 4 + m, y, a, 4, 4, 0xC, 0, 4, 4, p4, p5, 0);
}

/* 0x003D4770, 0x30 bytes, matching. */
void func_003D4770(u8 *g)
{
    func_002C5AC0(1.0f, g, 0x80, 0x80, 0x40, 1);
}

/* 0x003D4C70, 0xA4 bytes, matching. Draws the new save's header (name, face). */
void func_003D4C70(int x, int y, int alpha)
{
    u8 *s = func_003766C0() + 0x404;

    func_002C7310(x, y, 0, 0xEC, 0x48, alpha & 0xFF, 1);
    func_003D3CD0((char *)s + 1, (char *)s + 0xA, x + 0x11, y + 0x1D, 1, 0x14, 6);
    func_003D3B50(x + 0xA4, y + 4, 1, 0x40, 0x40, s[0x2E]);
}

/* 0x003D58F0, 0x1CC bytes, matching. Draws the ten slot buttons of the list page. */
void func_003D58F0(void)
{
    u8 *s = func_003766C0();
    int *w = (int *)(s + 0x30);
    int rows[13] = { 7, 9, 11, 8, 10, 12, 0, 1, 2, 3, 4, 5, 6 };
    short xy[4];                        /* (func_001AE550 writes a whole rectangle) */
    u8 al;
    int cur;
    int x, y;
    int k, i;

    cur = w[0];
    for (k = 0; k < 10; k++) {
        func_001AE550(1.0f, (int *)(s + k * 0x14 + 0xAB0), xy, &al, 0);
        x = xy[0];
        y = xy[1];
        i = k + w[1];
        if (cur == i)
            func_002C8500(x, y, 0, 0x50, 0x18, al, 1);
        else
            func_002C80A0(x, y, 0, 0x50, 0x18, al, 1);
        func_001ABEA0(func_00376810(), 0xF, x + 0x10, y, 0, 0x30, 0x18, 0, rows[i] * 0x18, 0x30, 0x18, al,
                      1, 0);
    }
    if (*(int *)(s + 0x9A4) == 3)
        func_001A3460(0x58, 0x48, 0, 0x10, 0xF0, al, 0xD, 10, w[1], 1);
}

/* 0x003D5AC0, 0x198 bytes, matching. Draws the ten colour buttons, the chosen one framed. */
#pragma push
#pragma opt_loop_invariants off
void func_003D5AC0(int x, int y, int alpha)
{
    u8 *s = func_003766C0();
    int k;
    u8 *t = s + 0x30;

    alpha = (u8)alpha;

    for (k = 0; k < 10; k++, x += 0x1A) {
        int c = k + 0x10;

        if (*(int *)(t + 8) == k && *(int *)(s + 0x9A4) == 3) {
            func_001ABEA0(func_00376810(), c, x + 1, y + 1, 0, 0x18, 0x18, 0, 0, 0x18, 0x18, alpha, 1, 0);
            func_003D4600(x - 6, y - 5, 0x26, 0x24, 1, FRAME_PTR(s + 0x974));
        } else {
            func_001ABEA0(func_00376810(), 0x1A, x, y, 0, 0x18, 0x18, 0, 0, 0x18, 0x18, alpha, 1, 0);
            func_001ABEA0(func_00376810(), c, x, y, 0, 0x18, 0x18, 0, 0, 0x18, 0x18, alpha, 1, 0);
        }
    }
}
#pragma pop

/* ---- Page drawers: list pages of ten buttons (boxes at +0xAB0, 0x14 bytes each) and the page
 * frames (box +0x9AC holds the officer card). ---- */

typedef struct { int v[0xD]; } Ints13;
typedef struct { int v[0x10]; } Ints16;
typedef struct { int v[0x12]; } Ints18;
typedef struct { int v[0xF]; } Ints15;
extern Ints16 g_0041CC10;
extern Ints18 g_0041CC50;
extern Ints15 g_0041CCA0;

extern int g_0041CDE0[0xC], g_0041CE10[0xC], g_0041CE40[0xC];
extern char *g_0043C120[];               /* screen texts */
#ifdef SW2E_PC
extern ps2ptr g_0043C524_a;
#define g_0043C524 ((char *)PS2_PTR(g_0043C524_a))
#define g_0043C524_SET(v) (g_0043C524_a = PS2_ADDR(v))
#else
extern char *g_0043C524[];
#define g_0043C524 (g_0043C524[0])
#define g_0043C524_a (*(ps2ptr *)&g_0043C524)
#define g_0043C524_SET(v) (g_0043C524 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C534_a;
#define g_0043C534 ((char *)PS2_PTR(g_0043C534_a))
#define g_0043C534_SET(v) (g_0043C534_a = PS2_ADDR(v))
#else
extern char *g_0043C534[];
#define g_0043C534 (g_0043C534[0])
#define g_0043C534_a (*(ps2ptr *)&g_0043C534)
#define g_0043C534_SET(v) (g_0043C534 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C738_a;
#define g_0043C738 ((u8 *)PS2_PTR(g_0043C738_a))
#define g_0043C738_SET(v) (g_0043C738_a = PS2_ADDR(v))
#else
extern u8 *g_0043C738[];
#define g_0043C738 (g_0043C738[0])
#define g_0043C738_a (*(ps2ptr *)&g_0043C738)
#define g_0043C738_SET(v) (g_0043C738 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C750_a;
#define g_0043C750 ((u8 *)PS2_PTR(g_0043C750_a))
#define g_0043C750_SET(v) (g_0043C750_a = PS2_ADDR(v))
#else
extern u8 *g_0043C750[];
#define g_0043C750 (g_0043C750[0])
#define g_0043C750_a (*(ps2ptr *)&g_0043C750)
#define g_0043C750_SET(v) (g_0043C750 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C754_a;
#define g_0043C754 ((u8 *)PS2_PTR(g_0043C754_a))
#define g_0043C754_SET(v) (g_0043C754_a = PS2_ADDR(v))
#else
extern u8 *g_0043C754[];
#define g_0043C754 (g_0043C754[0])
#define g_0043C754_a (*(ps2ptr *)&g_0043C754)
#define g_0043C754_SET(v) (g_0043C754 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C758_a;
#define g_0043C758 ((u8 *)PS2_PTR(g_0043C758_a))
#define g_0043C758_SET(v) (g_0043C758_a = PS2_ADDR(v))
#else
extern u8 *g_0043C758[];
#define g_0043C758 (g_0043C758[0])
#define g_0043C758_a (*(ps2ptr *)&g_0043C758)
#define g_0043C758_SET(v) (g_0043C758 = (v))
#endif

void func_003D47A0(int k, int x, int y, int alpha);
void func_003D54C0(void);
void func_003D5080(int x, int y, int w, int h, unsigned char alpha);
void func_003D5F60(int x, int y, int w, int h, int alpha);
void func_003D6510(void);

/* 0x003D5C60, 0x2FC bytes, matching. The weapon list page (scroll bar length by weapon kind). */
void func_003D5C60(void)
{
    u8 *s = func_003766C0();
    int *w = (int *)(s + 0x40);
    /* the weapons shown for the kinds that have 16, 18 and 15 of them */
    int rows16[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int rows18[18] = { 0, 1, 2, 4, 0x10, 5, 6, 0x11, 7, 8, 9, 10, 0x12, 12, 0x13, 14, 0x14, 15 };
    int rows15[15] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12, 13, 14, 15 };
    short xy[4];
    u8 al;
    int *r;
    int n;
    int cur, top;
    int x, y;
    int k, i;

#ifdef SW2E_PC
    r = rows15;             /* the original leaves both unset for other kinds */
    n = 0;
#endif
    cur = w[0];
    top = w[1];
    switch (*(int *)(s + 0x41C)) {
    case 0x33:
    case 0x34:
    case 0x35:
        n = 16;
        r = rows16;
        break;
    case 0x36:
    case 0x37:
    case 0x38:
        n = 18;
        r = rows18;
        break;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        n = 15;
        r = rows15;
        break;
    }
    for (k = 0; k < 10; k++) {
        func_001AE550(1.0f, (int *)(s + k * 0x14 + 0xAB0), xy, &al, 0);
        x = xy[0];
        y = xy[1];
        i = k + top;
        if (cur == i)
            func_002C8500(x, y, 0, 0x88, 0x18, al, 1);
        else
            func_002C80A0(x, y, 0, 0x88, 0x18, al, 1);
        func_001ABEA0(func_00376810(), 0x27, x + 0x10, y, 0, 0x68, 0x18, 0, r[i] * 0x18, 0x68, 0x18, al,
                      1, 0);
    }
    if (*(int *)(s + 0x9A4) == 3)
        func_001A3460(0x90, 0x48, 0, 0x10, 0xF0, al, n, 10, top, 1);
}

/* 0x003D67F0, 0x3A4 bytes, matching. The skill list page. */
void func_003D67F0(void)
{
    u8 *s = func_003766C0();
    int *w = (int *)(s + 0x5C);
    /* the skills shown for weapon kinds 2 / 0x15, 7 / 0xF and the others */
    int rows2[12] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12 };
    int rows7[12] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
    int rows[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 11 };
    short xy[4];
    u8 al;
    int y;
    int x;
    int cur;
    int k;
    int *r = rows;
    int n;
    int top;
    int i;

    switch (*(int *)(s + 0x424)) {
    case 2:
    case 0x15:
        n = 12;
        r = rows2;
        break;
    case 7:
    case 0xF:
        n = 12;
        r = rows7;
        break;
    default:
        n = 11;
        break;
    }
    cur = w[0];
    top = w[1];
    for (k = 0; k < 10; k++) {
        func_001AE550(1.0f, (int *)(s + k * 0x14 + 0xAB0), xy, &al, 0);
        x = xy[0];
        y = xy[1];
        i = k + top;
        if (cur == i)
            func_002C8500(x, y, 0, 0x68, 0x18, al, 1);
        else
            func_002C80A0(x, y, 0, 0x68, 0x18, al, 1);
        func_001ABEA0(func_00376810(), 0x24, x + 0x10, y, 0, 0x48, 0x18, 0, r[i] * 0x18, 0x48, 0x18, al,
                      1, 0);
    }
    if (*(int *)(s + 0x9A4) == 3)
        func_001A3460(0x70, 0x48, 0, 0x10, 0xF0, al, n, 10, top, 1);
}

/* 0x003D6BA0, 0x12C bytes, matching. A page of seven buttons (labels one 0x18 row each). */
void func_003D6BA0(void)
{
    u8 *s = func_003766C0();
    int cur = *(int *)(s + 0x74), k;
    int v;
    u8 al;
    short xy[4];
    int x, y;

    for (k = 0, v = 0; k < 7; k++, s += 0x14, v += 0x18) {
        func_001AE550(1.0f, (int *)(s + 0xAB0), xy, &al, 0);
        x = xy[0];
        y = xy[1];
        if (cur == k)
            func_002C8500(x, y, 0, 0x50, 0x18, al, 1);
        else
            func_002C80A0(x, y, 0, 0x50, 0x18, al, 1);
        func_001ABEA0(func_00376810(), 0x23, x + 0x10, y, 0, 0x30, 0x18, 0, v, 0x30, 0x18, al, 1, 0);
    }
}

/* 0x003D6CD0, 0x12C bytes, matching. A page of four buttons (labels one 0x18 row each). */
void func_003D6CD0(void)
{
    u8 *s = func_003766C0();
    int cur = *(int *)(s + 0x6C), k;
    int v;
    u8 al;
    short xy[4];
    int x, y;

    for (k = 0, v = 0; k < 4; k++, s += 0x14, v += 0x18) {
        func_001AE550(1.0f, (int *)(s + 0xAB0), xy, &al, 0);
        x = xy[0];
        y = xy[1];
        if (cur == k)
            func_002C8500(x, y, 0, 0x50, 0x18, al, 1);
        else
            func_002C80A0(x, y, 0, 0x50, 0x18, al, 1);
        func_001ABEA0(func_00376810(), 0xD, x + 0x10, y, 0, 0x30, 0x18, 0, v, 0x30, 0x18, al, 1, 0);
    }
}

/* 0x003D6E00, 0x18C bytes, matching. The face grid (0x43 faces, 14 a row), the chosen one framed. */
void func_003D6E00(void)
{
    u8 *s = func_003766C0();
    int cur = *(int *)(s + 0x7C), x, y, k, c;
#ifdef SW2E_PC
    int sx = 0, sy = 0;
#else
    int sx, sy;     /* (the original leaves them unset when no face is chosen) */
#endif
    u8 al;
    short xy[4];
#ifndef SW2E_PC
    void func_003D3A80(int, int, int, int, int, u8, int);
    int func_001AE550(void *, short *, unsigned char *, int, float);
#define ANIM_1(w, p, a, z) func_001AE550(w, p, a, z, 1.0f)
#else
#define ANIM_1(w, p, a, z) func_001AE550(1.0f, w, p, a, z)
#endif

    for (k = 0; k < 0x43; k++) {
        c = k % 0xE;
        if (c == 0)
            ANIM_1((int *)(s + (k / 0xE) * 0x14 + 0xA4C), xy, &al, 0);
        x = xy[0] + c * 0x22;
        y = xy[1];
        func_001ABEA0(func_00376810(), 0x22, x, y, 0, 0x20, 0x20, 0, 0, 0x20, 0x20, al, 1, 0);
        func_003D3A80(x, y, 1, 0x20, 0x20, al, k);
        if (k == cur) {
            sx = x;
            sy = y;
        }
    }
    if (*(int *)(s + 0x9A4) == 3)
        func_003D4600(sx - 7, sy - 7, 0x2E, 0x2E, 1, FRAME_PTR(s + 0x974));
#undef ANIM_1
}

/* 0x003D7400, 0x270 bytes, matching. The two weapon slots and the OK button. */
void func_003D7400(void)
{
    u8 *s = func_003766C0();
    short xy[4];
    u8 al;
    u8 *o;
    int cur;
    int k;
    int x, y;
    int v;

    cur = *(int *)(s + 0x88);
    o = s + 0x404;
    for (k = 0; k < 2; k++) {
        func_001AE550(1.0f, (int *)(s + k * 0x14 + 0x9E8), xy, &al, 0);
        x = xy[0];
        y = xy[1];
        if (cur == k) {
            func_002C8500(x, y, 0, 0xAC, 0x28, al, 1);
            v = 0x1B;
        } else {
            func_002C80A0(x, y, 0, 0xAC, 0x28, al, 1);
            v = 0x1C;
        }
        func_001ABEA0(func_00376810(), v, x + 0x10, y + 0x10, 0, 0x5E, 0x18, 0, k * 0x18, 0x5E, 0x18, al, 1,
                      0);
        if (k == 0)
            v = o[0x2F];
        else
            v = o[0x30];
        func_001ABEA0(func_00376810(), 0x22, x + 0x78, y + 3, 0, 0x20, 0x20, 0, 0, 0x20, 0x20, al, 1, 0);
        func_003D3F80(x + 0x78, y + 3, al, 1, v, 0);
    }
    func_001AE550(1.0f, (int *)(s + 0xA10), xy, &al, 0);
    if (cur == 2 && *(int *)(s + 0x9A4) == 3) {
        x = xy[0];
        y = xy[1];
        func_002C6040(-0x3C, y - 4, 0x100, 0x20, 1, al);
        func_003B4DE0(x, y, 0, al, 1, 1, 0);
    } else {
        func_003B4DE0(xy[0], xy[1], 0, al, 1, 0, 0);
    }
}

/* 0x003D7670, 0x23C bytes, matching. The main menu page: ten entries (some greyed) and the end button. */
void func_003D7670(void)
{
    u8 *s = func_003766C0();
    int x;
    int y;
    int k;
    int lit;
    int grey;
    int *cur = (int *)(s + 0x9C);
    u8 *b;
    int v;
    u8 al;
    short xy[4];

    for (k = 0, b = s, v = 0; k < 0xB; k++, b += 0x14, v += 0x18) {
        func_001AE550(1.0f, (int *)(b + 0xAB0), xy, &al, 0);
        x = xy[0];
        y = xy[1];
        if (*cur == k && *(int *)(s + 0x9A4) == 3) {
            func_002C6040(-0x3C, y - 4, 0x100, 0x20, 1, al);
            lit = 1;
            grey = 0;
        } else {
            lit = 0;
            if (k == 1 && func_00377D50() == 0)
                grey = 1;
            else if (k == 2 && func_00377D50() == 0)
                grey = 1;
            else if (k == 3 && func_00377D80() == 0)
                grey = 1;
            else if (k == 5 && func_00377D50() == 0)
                grey = 1;
            else if (k == 6 && func_00377DF0() == 0)
                grey = 1;
            else
                grey = 0;
        }
        if (k == 10)
            func_003B4740(x, y, 0, 1, lit, grey);
        else
            func_003D4D20(func_00376810(), 0xE, x, y, 0, 0x78, 0x18, 0, v, 0x78, 0x18, al, 1, lit, grey);
    }
}

/* 0x003D78B0, 0x154 bytes, matching. A save slot button (with its colour mark when used). */
void func_003D78B0(int x, int y, u8 alpha, int k, int lit, int used, int col)
{
    if (lit != 0)
        func_002C8500(x, y, 0, 0x78, 0x18, alpha, 1);
    else
        func_002C80A0(x, y, 0, 0x78, 0x18, alpha, 1);
    func_001ABEA0(func_00376810(), 0x21, x + 0x10, y, 0, 0x40, 0x18, 0, k * 0x18, 0x40, 0x18, alpha, 1, 0);
    if (used != 0) {
        func_001ABEA0(func_00376810(), 0x25, x + 0x51, y, 0, 0x18, 0x18, 0, 0, 0x18, 0x18, alpha, 1, 0);
        func_003B3970(x + 0x51, y, 1, col);
    }
}

/* 0x003D7A10, 0xF4 bytes, matching. The slot list page. */
void func_003D7A10(void)
{
    u8 *s = func_003766C0();
    int *sel = (int *)(s + 0xA4);           /* +0 the chosen slot, +4 the first one shown */
    int k, i;
    short xy[4];
    u8 al;

    for (k = 0; k < 10; k++) {
        func_001AE550(1.0f, (int *)(s + 0xAB0 + k * 0x14), xy, &al, 0);
        i = k + sel[1];
        func_003D78B0(xy[0], xy[1], al, i, sel[0] == i, s[i * 0x38 + 0xBC], s[i * 0x38 + 0xEA]);
    }
    if (*(int *)(s + 0x9A4) == 3)
        func_001A3460(0x80, 0x48, 0, 0x10, 0xF0, al, 0xF, 10, sel[1], 1);
}

/* 0x003D7B10, 0xC8 bytes, matching. The help line of the chosen skill (two name the pad button). */
void func_003D7B10(void)
{
    u8 *s = func_003766C0();
    u8 k = s[0x42E];
    int i = k + 0x101;                      /* the help lines (k 0: 0x0043C524, 4: 0x0043C534) */
    char t[0x40];

    if (k == 0)
        func_001204B0(t, g_0043C120[i], func_002C5980(0, 0));
    else if (k == 4)
        func_001204B0(t, g_0043C120[i], func_002C5980(0, 1));
    else
        func_001204B0(t, g_0043C120[i]);
    func_003838B0(PS2_ADDR(t), 1);
}

/* The officer card (box +0x9AC) under a page. */
static inline void card(u8 *s)
{
    short xy[4];
    u8 al;

    func_001AE550(1.0f, (int *)(s + 0x9AC), xy, &al, 0);
    func_003D47A0(0xF, xy[0], xy[1], al);
}

/* 0x003D7BE0, 0x5C bytes, matching. Draws the name page. */
void func_003D7BE0(void)
{
    u8 *s = func_003766C0();
    short xy[4];
    u8 al;

    func_003D54C0();
    func_001AE550(1.0f, (int *)(s + 0x9D4), xy, &al, 0);
    func_003D5080(xy[0], xy[1], xy[2], xy[3], al);
}

/* 0x003D7C40, 0x98 bytes, matching. Draws the list page with the colour buttons. */
void func_003D7C40(void)
{
    u8 *s = func_003766C0();
    short xy[4];
    u8 al;

    func_003D58F0();
    func_001AE550(1.0f, (int *)(s + 0xA24), xy, &al, 0);
    func_003D5AC0(xy[0], xy[1], al);
    func_001AE550(1.0f, (int *)(s + 0x9AC), xy, &al, 0);   /* the card, sharing the locals */
    func_003D47A0(0xF, xy[0], xy[1], al);
    func_001A7DC0((const char *)(g_0043C750), 0x80, 1);
}

/* 0x003D7CE0, 0x6C bytes, matching. Draws the weapon page. */
void func_003D7CE0(void)
{
    u8 *s = func_003766C0();

    func_003D5C60();
    card(s);
    func_001A7DC0((const char *)(g_0043C738), 0x80, 1);
}

/* 0x003D7D50, 0x64 bytes, matching. */
void func_003D7D50(void)
{
    u8 *s = func_003766C0();
    short xy[4];
    u8 al;

    func_001AE550(1.0f, (int *)(s + 0xA38), xy, &al, 0);
    func_003D5F60(xy[0], xy[1], xy[2], xy[3], al);
    func_001A7DC0((const char *)(g_0043C738), 0x80, 1);
}

/* 0x003D7DC0, 0x6C bytes, matching. */
void func_003D7DC0(void)
{
    u8 *s = func_003766C0();

    func_003D6510();
    card(s);
    func_001A7DC0((const char *)(g_0043C754), 0x80, 1);
}

/* 0x003D7E30, 0x74 bytes, matching. Draws the skill page. */
void func_003D7E30(void)
{
    u8 *s = func_003766C0();

    func_003D67F0();
    card(s);
    func_003D7B10();
    func_001A7DC0((const char *)(g_0043C738), 0x80, 1);
}

/* 0x003D7EB0, 0x6C bytes, matching. */
void func_003D7EB0(void)
{
    u8 *s = func_003766C0();

    func_003D6BA0();
    card(s);
    func_001A7DC0((const char *)(g_0043C738), 0x80, 1);
}

/* 0x003D7F20, 0x6C bytes, matching. */
void func_003D7F20(void)
{
    u8 *s = func_003766C0();

    func_003D6CD0();
    card(s);
    func_001A7DC0((const char *)(g_0043C738), 0x80, 1);
}

/* 0x003D7F90, 0x68 bytes, matching. Draws the face page. */
void func_003D7F90(void)
{
    u8 *s = func_003766C0();
    short xy[4];
    u8 al;

    func_003D6E00();
    func_001AE550(1.0f, (int *)(s + 0x9C0), xy, &al, 0);
    func_003D4C70(xy[0], xy[1], al);
    func_001A7DC0((const char *)(g_0043C758), 0x80, 1);
}
