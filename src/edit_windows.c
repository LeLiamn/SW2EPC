/*
 * edit_windows.c - the edit screens' sliding windows (parts of 0x003D8030-0x003DFFFF). The edit
 * state (func_003766C0) holds window animation records from +0x9AC (0x14 bytes each: start
 * rectangle, end rectangle, start and end alpha, frames, timer) and the current page's frame
 * count at +0x9A8. Each page has an opening and a closing set-up. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EDIT_WINDOWS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

typedef struct {
    short x0, y0, w0, h0;
    short x1, y1, w1, h1;
    u8 alpha0, alpha1;
    u8 frames;
    u8 timer;
} WindowAnim;

extern u8 *g_0043C120[];                 /* the edit screens' texts */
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


#define EDIT() func_003766C0()
#define WIN(e, o) ((WindowAnim *)((e) + (o)))
#define FRAMES(e) (*(int *)((e) + 0x9A8))

/* Puts window `w` at a rectangle (start = end), alpha `a`. */
#define WIN_SET(w, X, Y, W, H, a) do {                                  \
    (w)->x0 = (X); (w)->y0 = (Y); (w)->w0 = (W); (w)->h0 = (H);         \
    (w)->x1 = (X); (w)->y1 = (Y); (w)->w1 = (W); (w)->h1 = (H);         \
    (w)->frames = 0; (w)->timer = 0;                                    \
    (w)->alpha0 = (a); (w)->alpha1 = (a);                               \
} while (0)

/* Sends window `w` to a rectangle in `f` frames, ending at alpha `a`. */
#define WIN_TO(w, X, Y, W, H, a, f) do {                                \
    (w)->x1 = (X); (w)->y1 = (Y); (w)->w1 = (W); (w)->h1 = (H);         \
    (w)->alpha1 = (a); (w)->frames = (f);                               \
} while (0)

/* 0x003D8030, 0x6C bytes, matching. Draws the help window. */
void func_003D8030(void)
{
    u8 *e = EDIT();
    short pos[4];                 /* func_001AE550 writes 4 shorts */
    u8 alpha;

    func_003D7670();
    func_001AE550(1.0f, WIN(e, 0x9AC), pos, &alpha, 0);
    func_003D47A0(0xF, pos[0], pos[1], alpha);
    func_001A7DC0((const char *)(g_0043C738), 0x80, 1);
}

/* 0x003D80A0, 0x184 bytes, matching. Draws the page's side window (or only its help text when the entry
 * has none). */
void func_003D80A0(void)
{
    u8 *e = EDIT();
    short pos[4];                 /* func_001AE550 writes 4 shorts */
    u8 alpha;
    int t;
    int *cur;

    cur = (int *)(e + 0xA4);
    func_003D7A10();
#ifdef SW2E_PC
    if (e[*cur * 0x38 + 0xBC] > 0) {
#else
    if (((u8 *)((int)e + *cur * 0x38))[0xBC] > 0) {
#endif
        if (*(int *)(e + 0x9A4) == 3) {
            WIN_SET(WIN(e, 0x9AC), 0x104, 0x67, 0xEC, 0xD1, 0x80);
            WIN_TO(WIN(e, 0x9AC), 0x104, 0x67, 0xEC, 0xD1, 0x80, 0);
        }
        func_001AE550(1.0f, WIN(e, 0x9AC), pos, &alpha, 0);
        func_003D47A0(*cur, pos[0], pos[1], alpha);
        t = 0x185;
    } else {
        if (*(int *)(e + 0x9A4) == 3) {
            WIN_SET(WIN(e, 0x9AC), 0x200, 0x67, 0xEC, 0xD1, 0);
            WIN_TO(WIN(e, 0x9AC), 0x200, 0x67, 0xEC, 0xD1, 0, 0);
        }
        t = 0x116;
    }
    func_001A7DC0((const char *)(g_0043C120[t]), 0x80, 1);
}

/* 0x003D8280, 0x74 bytes, matching. */
void func_003D8280(void)
{
    u8 *e = EDIT();

    func_003D3C10();
    WIN_SET(WIN(e, 0x9AC), 0x2EC, 0x67, 0xEC, 0xD1, 0);
    func_002C59F0();
    func_002C5A30();
}

/* 0x003D8300, 0xBC bytes, matching. The ten list lines slide in from the left, one after the other. */
void func_003D8300(void)
{
    u8 *e = EDIT();
    int k;

    for (k = 0; k < 10; k++, e += sizeof(WindowAnim)) {
        WindowAnim *w = WIN(e, 0xAB0);
        short x = -0xF8 - k * 0x100 / 10, y = 0x48 + k * 0x18;

        WIN_SET(w, x, y, 0, 0, 0);
        WIN_TO(w, 8, y, 0, 0, 0x80, k + 10);
    }
}

/* 0x003D83C0, 0x94 bytes, matching. They slide out. */
void func_003D83C0(void)
{
    u8 *e = EDIT();
    int k;

    for (k = 0; k < 10; k++, e += sizeof(WindowAnim)) {
        WindowAnim *w = WIN(e, 0xAB0);
        short y = 0x48 + k * 0x18;

        WIN_SET(w, 8, y, 0, 0, 0x80);
        WIN_TO(w, -0xC4, y, 0, 0, 0, 5);
    }
}

/* The side window comes in. */
#define SIDE_IN(e) WIN_TO(WIN(e, 0x9AC), 0x104, 0x67, 0xEC, 0xD1, 0x80, 0xC)

/* 0x003D8460, 0x178 bytes, matching. */
void func_003D8460(void)
{
    u8 *e = EDIT();
    int k;

    FRAMES(e) = 0xC;
    WIN_SET(WIN(e, 0x9D4), 0x100, 0x112, 0, 0, 0);
    WIN_TO(WIN(e, 0x9D4), 4, 0xC6, 0x1F8, 0x98, 0x80, 0xC);
    for (k = 0; k < 2; k++) {
        short x = -0xF8 - k * 0x100 / 10;

        WIN_SET(WIN(e + k * 0x14, 0x9E8), x, 0x48 + k * 0x18, 0, 0, 0);
        WIN_TO(WIN(e + k * 0x14, 0x9E8), 8, 0x48 + k * 0x18, 0, 0, 0x80, k + 10);
    }
    WIN_SET(WIN(e, 0xA10), -0x147, 0x80, 0, 0, 0);
    WIN_TO(WIN(e, 0xA10), 0x10, 0x80, 0, 0, 0x80, 0xD);
}

/* 0x003D85E0, 0xBC bytes, matching. */
void func_003D85E0(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0x14;
    func_003D8300();
    WIN_SET(WIN(e, 0xA24), 0x200, 0x146, 0xF0, 0x18, 0);
    WIN_TO(WIN(e, 0xA24), 0x7F, 0x146, 0xF0, 0x18, 0x80, 0xC);
    SIDE_IN(e);
}

/* 0x003D86A0, 0x60 bytes, matching. */
void func_003D86A0(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0x14;
    func_003D8300();
    SIDE_IN(e);
}

/* 0x003D8700, 0xB0 bytes, matching. */
void func_003D8700(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0xC;
    WIN_SET(WIN(e, 0xA38), 0x100, 0xDD, 0, 0, 0);
    WIN_TO(WIN(e, 0xA38), 4, 0x5D, 0x1F8, 0x101, 0x80, 0xC);
    SIDE_IN(e);
}

/* 0x003D87B0, 0x60 bytes, matching. */
void func_003D87B0(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0xE;
    func_003D8300();
    SIDE_IN(e);
}

/* 0x003D8810, 0x60 bytes, matching. */
void func_003D8810(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0x14;
    func_003D8300();
    SIDE_IN(e);
}

/* 0x003D8870, 0x60 bytes, matching. */
void func_003D8870(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0x11;
    func_003D8300();
    SIDE_IN(e);
}

/* 0x003D88D0, 0x60 bytes, matching. */
void func_003D88D0(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0xE;
    func_003D8300();
    SIDE_IN(e);
}

/* 0x003D8930, 0x134 bytes, matching. The five buttons slide in from the right. */
void func_003D8930(void)
{
    u8 *e = EDIT();
    int k;

    FRAMES(e) = 0xF;
    WIN_SET(WIN(e, 0x9C0), 0x2EC, 0x67, 0xEC, 0x48, 0);
    WIN_TO(WIN(e, 0x9C0), 0x104, 0x67, 0xEC, 0x48, 0x80, 0xC);
    for (k = 0; k < 5; k++) {
        int d;

        switch (k) {
        case 0:
        case 1:
            d = -1;
            break;
        default:
            d = 0;
            break;
        }
        WIN_SET(WIN(e + k * 0x14, 0xA4C), 0x200 + k * 0x40, d + (0xB4 + k * 0x22), 0, 0, 0);
        WIN_TO(WIN(e + k * 0x14, 0xA4C), 0x13, d + (0xB4 + k * 0x22), 0, 0, 0x80, k + 10);
    }
}

/* 0x003D8A70, 0x224 bytes, matching. */
void func_003D8A70(void)
{
    u8 *e = EDIT();
    int k;

    FRAMES(e) = 0xC;
    for (k = 0; k < 2; k++) {
        short x = -0xF8 - k * 0x100 / 10;

        WIN_SET(WIN(e + k * 0x14, 0x9E8), x, 0x48 + k * 0x2A, 0, 0, 0);
        WIN_TO(WIN(e + k * 0x14, 0x9E8), 8, 0x48 + k * 0x2A, 0, 0, 0x80, k + 10);
    }
    WIN_SET(WIN(e, 0xA10), -0x147, 0xA4, 0, 0, 0);
    WIN_TO(WIN(e, 0xA10), 0x10, 0xA4, 0, 0, 0x80, 0xD);
    WIN_SET(WIN(e, 0x9C0), 0x2D8, 0x8A, 0xD8, 0x48, 0);
    WIN_TO(WIN(e, 0x9C0), 0xF6, 0x8A, 0xD8, 0x48, 0x80, 0xC);
    for (k = 0; k < 4; k++) {
        int d;

        switch (k) {
        case 0:
            d = -1;
            break;
        default:
            d = 0;
            break;
        }
        WIN_SET(WIN(e + k * 0x14, 0xA4C), 0x200 + k * 0x40, d + (0xD6 + k * 0x22), 0, 0, 0);
        WIN_TO(WIN(e + k * 0x14, 0xA4C), 0x13, d + (0xD6 + k * 0x22), 0, 0, 0x80, k + 10);
    }
}

/* 0x003D8CA0, 0xE8 bytes, matching. Eleven lines (the last one lower) slide in. */
void func_003D8CA0(void)
{
    u8 *e = EDIT();
    int k;

    FRAMES(e) = 0xC;
    for (k = 0; k < 11; k++) {
        short y = k == 10 ? 0x148 : 0x37 + k * 0x1A, x = -0x78 - k * 0x40;

        WIN_SET(WIN(e + k * 0x14, 0xAB0), x, y, 0, 0, 0);
        WIN_TO(WIN(e + k * 0x14, 0xAB0), 0x10, y, 0, 0, 0x80, 0xC);
    }
    SIDE_IN(e);
}

/* 0x003D8D90, 0x60 bytes, matching. */
void func_003D8D90(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 0x14;
    func_003D8300();
    SIDE_IN(e);
}

/* 0x003D8E40, 0x9C bytes, matching. Closes func_003D8460's windows. */
void func_003D8E40(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 5;
    WIN_TO(WIN(e, 0x9D4), 0x100, 0x112, 0, 0, 0, 5);
    WIN_TO(WIN(e, 0x9E8), -0xC4, 0x48, 0, 0, 0, 5);
    WIN_TO(WIN(e, 0x9FC), -0xC4, 0x60, 0, 0, 0, 5);
    WIN_TO(WIN(e, 0xA10), -0xC4, 0x80, 0, 0, 0, 5);
}

/* 0x003D8EE0, 0x5C bytes, matching. */
void func_003D8EE0(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 5;
    func_003D83C0();
    WIN_TO(WIN(e, 0xA24), 0x200, 0x146, 0xF0, 0x18, 0, 5);
}

/* 0x003D8F70, 0x44 bytes, matching. */
void func_003D8F70(void)
{
    u8 *e = EDIT();

    FRAMES(e) = 5;
    WIN_TO(WIN(e, 0xA38), 0x100, 0xDD, 0, 0, 0, 5);
}

/* 0x003D9080, 0xBC bytes, matching. */
void func_003D9080(void)
{
    u8 *e = EDIT();
    int k;

    FRAMES(e) = 5;
    WIN_TO(WIN(e, 0x9C0), 0x2EC, 0x67, 0xEC, 0x48, 0, 5);
    for (k = 0; k < 5; k++) {
        int d;

        switch (k) {
        case 0:
        case 1:
            d = -1;
            break;
        default:
            d = 0;
            break;
        }
        WIN_TO(WIN(e + k * 0x14, 0xA4C), 0x200, d + (0xB4 + k * 0x22), 0, 0, 0, 5);
    }
}

/* 0x003D9140, 0x104 bytes, matching. */
void func_003D9140(void)
{
    u8 *e = EDIT();
    int k;

    FRAMES(e) = 5;
    WIN_TO(WIN(e, 0x9E8), -0xC4, 0x48, 0, 0, 0, 5);
    WIN_TO(WIN(e, 0x9FC), -0xC4, 0x72, 0, 0, 0, 5);
    WIN_TO(WIN(e, 0xA10), -0xC4, 0xA4, 0, 0, 0, 5);
    WIN_TO(WIN(e, 0x9C0), 0x2D8, 0x8A, 0xD8, 0x48, 0, 5);
    for (k = 0; k < 4; k++, e += sizeof(WindowAnim)) {
        int d;

        switch (k) {
        case 0:
            d = -1;
            break;
        default:
            d = 0;
            break;
        }
        WIN_TO(WIN(e, 0xA4C), 0x200, d + (0xD6 + k * 0x22), 0, 0, 0, 5);
    }
}

/* 0x003D9250, 0x108 bytes, matching. */
void func_003D9250(void)
{
    u8 *e = EDIT();
    int k, v;

    FRAMES(e) = 5;
    for (k = 0; k < 11; k++) {
        short y = k == 10 ? 0x148 : 0x37 + k * 0x1A;

        WIN_SET(WIN(e + k * 0x14, 0xAB0), 0x10, y, 0, 0, 0x80);
        WIN_TO(WIN(e + k * 0x14, 0xAB0), -0xC4, y, 0, 0, 0, 5);
    }
    v = *(int *)(e + 0xB0);
    if (v == 0 || v == 3 || (u32)(v - 8) < 2)
        WIN_TO(WIN(e, 0x9AC), 0x2EC, 0x67, 0xEC, 0xD1, 0, 5);
}

/* 0x003D9360, 0x90 bytes, matching. */
void func_003D9360(void)
{
    u8 *e = EDIT();

    if (*(int *)(e + 0xB0) == 0xC) {
        FRAMES(e) = 5;
        func_003D83C0();
        WIN_TO(WIN(e, 0x9AC), 0x2EC, 0x67, 0xEC, 0xD1, 0, 5);
        func_001B8F60(0, 6, 8);
    } else {
        FRAMES(e) = 5;
        func_003D83C0();
    }
}

/* ---- A picture shown full screen with a fade (state at 0x007BEC38). ---- */

typedef unsigned long long u64;

#ifdef SW2E_PC
extern int g_007BEC38;                   /* frames shown (-1: none) */
#else
extern int g_007BEC38[];
#define g_007BEC38 (g_007BEC38[0])
#endif
#ifdef SW2E_PC
extern int g_007BEC3C;                   /* its kind (1 and 3: additive) */
#else
extern int g_007BEC3C[];                 /* its kind (1 and 3: additive) */
#define g_007BEC3C (g_007BEC3C[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_007BEC40_a;                   /* its textures */
#define g_007BEC40 ((u8 *)PS2_PTR(g_007BEC40_a))
#define g_007BEC40_SET(v) (g_007BEC40_a = PS2_ADDR(v))
#else
extern u8 *g_007BEC40[];
#define g_007BEC40 (g_007BEC40[0])
#define g_007BEC40_a (*(ps2ptr *)&g_007BEC40)
#define g_007BEC40_SET(v) (g_007BEC40 = (v))
#endif
#ifdef SW2E_PC
extern u8 g_00500764, g_00500765;
extern u16 g_0050074C;
#else
extern u8 g_00500764[], g_00500765[];      /* pad 1 (lui, not gp) */
extern u16 g_0050074C[];
#define g_00500764 (g_00500764[0])
#define g_00500765 (g_00500765[0])
#define g_0050074C (g_0050074C[0])
#endif

/* 0x003DA8D0, 0x188 bytes, matching. Draws it (fading in over 12 frames, out after 32). */
void func_003DA8D0(void)
{
    int t, f, a;
    u64 *p;

    t = g_007BEC38;
    if (t == -1)
        return;
    if (g_007BEC40 == 0)
        return;
    f = t / 4 % 0xF + g_007BEC3C * 0xF;
    a = 0x80;
    if (t < 0xC)
        a = (t << 7) / 0xC;
    else if (t >= 0x20)
        a = 0x80 - (t - 0x20) * 0x80 / 0x18;
    if (a < 0)
        a = 0;
    if (g_007BEC3C == 1 || g_007BEC3C == 3) {
        p = (u64 *)(func_001050F0());
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105230((unsigned char *)(p), 4);
    }
    func_001ABE40(g_007BEC40, f, 0, 0, 0, 0x200, 0x180, a, 4, 0);
    p = (u64 *)(func_001050F0());
    p[2] = 0x8000000044ULL;
    p[3] = 0x43;
    func_00105230((unsigned char *)(p), 4);
}

/* 0x003DAA60, 0xC4 bytes, matching. Its frame: whether it is over (one second or the cancel button). */
int func_003DAA60(void)
{
    int v = (u16)(((g_00500764 & 1) ? (g_00500765 & 1) == 1 : 0) ? g_0050074C : 0);

    if (g_007BEC38 == -1)
        return 1;
    if ((v & 0x40) != 0) {
        func_003DA890();
        return 1;
    }
    g_007BEC38++;
    if (g_007BEC38 >= 0x3C) {
        func_003DA890();
        return 1;
    }
    return 0;
}

/* 0x003DAC30, 0x6C bytes, matching. */
int func_003DAC30(int k)
{
    int r = 0;

    switch (k) {
    case 0:
        r = 9;
        break;
    case 1:
        r = 7;
        break;
    case 2:
        r = 5;
        break;
    case 3:
        r = 4;
        break;
    case 4:
        r = 6;
        break;
    }
    return r;
}

/* ---- Sliding boxes, first kind: a pool of 0x4C-byte records (gp 0x0045D830). ---- */

typedef struct { int x, y, w, h, a; } Box5;

typedef struct {
    Box5 to;                 /* where it rests */
    Box5 from;               /* where it comes from */
    Box5 cur;
    int id;                  /* -1: free */
    int t;
    int kind;                /* 1 left, 2 right, 3 up, 4 down, 5 fade (0: at once) */
    int state;               /* 1 opening, 2 open, 3 closing */
} SlideBox;

#ifdef SW2E_PC
extern ps2ptr g_0045D830_a;             /* (small data) */
#define g_0045D830 ((SlideBox *)PS2_PTR(g_0045D830_a))
#define g_0045D830_SET(v) (g_0045D830_a = PS2_ADDR(v))
#else
extern SlideBox *g_0045D830;
#define g_0045D830_a (*(ps2ptr *)&g_0045D830)
#define g_0045D830_SET(v) (g_0045D830 = (v))
#endif
extern int g_0045D834;
extern Box5 g_0045C4C0;

/* 0x003DB0C0, 0x54 bytes, matching. */
static void func_003DB0C0(SlideBox *b)
{
    b->to.x = 0; b->to.y = 0; b->to.w = 0; b->to.h = 0; b->to.a = 0;
    b->from.x = 0; b->from.y = 0; b->from.w = 0; b->from.h = 0; b->from.a = 0;
    b->cur.x = 0; b->cur.y = 0; b->cur.w = 0; b->cur.h = 0; b->cur.a = 0;
    b->id = -1;
    b->t = 0;
    b->kind = 0;
    b->state = 0;
}

/* 0x003DB120, 0x88 bytes, matching. Makes a pool of `n` boxes. */
void func_003DB120(int n)
{
    int k;
    SlideBox *b;

    if (g_0045D830 != 0) {
        func_00102EC0((unsigned char *)(g_0045D830));
        g_0045D830_SET(0);
    }
    g_0045D834 = n;
    g_0045D830_SET((SlideBox *)(func_00102DB0(0x10, n * 0x4C)));
    b = g_0045D830;
    for (k = 0; k < n; k++, b++)
        func_003DB0C0(b);
}

/* 0x003DB1E0, 0x3C bytes, matching. */
void func_003DB1E0(SlideBox *b, int id, Box5 *to)
{
    b->to = *to;
    b->id = id;
    b->t = 0;
    b->kind = 0;
    b->state = 0;
}

/* 0x003DB220, 0x84 bytes, matching. Sets box `id` (or takes a free one). */
void func_003DB220(int id, Box5 *to)
{
    int k;
    SlideBox *f = 0, *b;

    if (g_0045D830 == 0)
        return;
    for (k = 0, b = g_0045D830; k < g_0045D834; k++, b++) {
        if (b->id == -1)
            f = b;
        if (b->id == id) {
            f = b;
            break;
        }
    }
    if (f != 0) {
        func_003DB0C0(f);
        func_003DB1E0(f, id, to);
    }
}

/* 0x003DB2B0, 0x144 bytes, matching. Opens (`open`) or closes a box. */
static void func_003DB2B0(SlideBox *b, int open, int kind)
{
    if (open != 0) {
        if (b->state == 1)
            return;
        b->state = 1;
    } else {
        if (b->state == 3)
            return;
        b->state = 3;
    }
    b->t = 0;
    b->kind = kind;
    b->from = b->to;              /* where the box comes from (x for the vertical kinds too) */
    switch (kind) {
    case 1:
        b->from.x = -b->to.w;
        break;
    case 2:
        b->from.x = 0x200;
        break;
    case 3:
        b->from.x = -b->to.h;
        break;
    case 4:
        b->from.x = 0x1C0;
        break;
    case 5:
        b->from.a = 0;
        break;
    }
    if (open != 0)
        b->cur = b->from;
    else
        b->cur = b->to;
}

/* 0x003DB400, 0x5C bytes, matching. */
void func_003DB400(int id, int open, int kind)
{
    int k;
    SlideBox *b;

    if (g_0045D830 == 0)
        return;
    for (k = 0, b = g_0045D830; k < g_0045D834; k++, b++) {
        if (b->id == id) {
            func_003DB2B0(b, open, kind);
            return;
        }
    }
}

/* 0x003DB4A0, 0x264 bytes, matching. An opening box's frame (5 frames). */
static void func_003DB4A0(SlideBox *b)
{
    Box5 *f = &b->from;
    Box5 *c = &b->cur;
    int f0, e, v;

    switch (b->kind) {
    case 0:
        b->t = 5;
        break;
    case 1:
        f0 = f->x;
        e = b->to.x;
        v = f0 + b->t * (e - f0) / 5;
        c->x = v < e ? v : e;
        break;
    case 2:
        f0 = f->x;
        e = b->to.x;
        v = f0 + b->t * (e - f0) / 5;
        c->x = v < e ? e : v;
        break;
    case 3:
        f0 = f->y;
        e = b->to.y;
        v = f0 + b->t * (e - f0) / 5;
        c->y = v < e ? v : e;
        break;
    case 4:
        f0 = f->y;
        e = b->to.y;
        v = f0 + b->t * (e - f0) / 5;
        c->y = v < e ? e : v;
        break;
    case 5:
        f0 = f->a;
        e = b->to.a;
        v = f0 + b->t * (e - f0) / 5;
        c->a = v < e ? v : e;
        break;
    }
    b->t++;
    if (b->t > 5) {
        b->t = 0;
        b->state = 2;
        c->x = b->to.x;
        c->y = b->to.y;
        c->w = b->to.w;
        c->h = b->to.h;
        c->a = b->to.a;
    }
}

/* 0x003DB710, 0x14C bytes, matching. A closing box's frame (freed at the end). */
static void func_003DB710(SlideBox *b)
{
    Box5 *f = &b->from;
    Box5 *c = &b->cur;
    int e, f0, v;

    switch (b->kind) {
    case 0:
        b->t = 5;
        break;
    case 1:
    case 2:
        e = b->to.x;
        c->x = e - b->t * (e - f->x) / 5;
        break;
    case 3:
    case 4:
        e = b->to.y;
        c->y = e - b->t * (e - f->y) / 5;
        break;
    case 5:
        f0 = f->a;
        e = b->to.a;
        v = e - b->t * (e - f0) / 5;
        c->a = v < f0 ? f0 : v;
        break;
    }
    b->t++;
    if (b->t > 5)
        func_003DB0C0(b);
}

/* 0x003DB860, 0x94 bytes, matching. Steps every box. */
void func_003DB860(void)
{
    int k;
    SlideBox *b = g_0045D830;

    if (b == 0)
        return;
    for (k = 0; k < g_0045D834; k++) {
        if (b->id == -1) {
            b++;
        } else {
            if (b->state == 1)
                func_003DB4A0(b);
            if (b->state == 3)
                func_003DB710(b);
            b++;
        }
    }
}

/* 0x003DB900, 0x48 bytes, matching. Box `id`'s current rectangle. */
Box5 *func_003DB900(int id)
{
    int k;
    SlideBox *b = g_0045D830;

    for (k = 0; k < g_0045D834; k++, b++) {
        if (b->id == id)
            return &b->cur;
    }
    return &g_0045C4C0;
}

/* ---- Sliding boxes, second kind: 26 records of 0x58 bytes at 0x007BEC50, whose lines come in
 * one after the other (2 frames apart). ---- */

typedef struct {
    Box5 to, from, cur;
    int id;
    int lines;
    int t;
    int end;                 /* last frame (the last line's) */
    int step;                /* frames per line (10) */
    int kind;
    int state;
} LineBox;

extern LineBox g_007BEC50[0x1A];

/* 0x003DB950, 0x60 bytes, matching. */
static void func_003DB950(LineBox *b)
{
    b->to.x = 0; b->to.y = 0; b->to.w = 0; b->to.h = 0; b->to.a = 0;
    b->from.x = 0; b->from.y = 0; b->from.w = 0; b->from.h = 0; b->from.a = 0;
    b->cur.x = 0; b->cur.y = 0; b->cur.w = 0; b->cur.h = 0; b->cur.a = 0;
    b->id = -1;
    b->lines = 0;
    b->t = 0;
    b->end = 0;
    b->step = 0;
    b->kind = 0;
    b->state = 0;
}

/* 0x003DB9B0, 0x3C bytes, matching. */
static void func_003DB9B0(LineBox *b, int id, Box5 *to)
{
    b->to = *to;
    b->id = id;
    b->t = 0;
    b->kind = 0;
    b->state = 0;
}

/* 0x003DB9F0, 0x160 bytes, matching. Opens (`open`) or closes a box of `n` lines. */
static void func_003DB9F0(LineBox *b, int open, int kind, int n)
{
    if (open != 0) {
        if (b->state == 1)
            return;
        b->state = 1;
    } else {
        if (b->state == 3)
            return;
        b->state = 3;
    }
    b->t = 0;
    b->lines = n;
    b->step = 10;
    b->end = (n - 1) * 2 + 10;
    b->kind = kind;
    b->from = b->to;              /* where the box comes from (x for the vertical kinds too) */
    switch (kind) {
    case 1:
        b->from.x = -b->to.w;
        break;
    case 2:
        b->from.x = 0x200;
        break;
    case 3:
        b->from.x = -b->to.h;
        break;
    case 4:
        b->from.x = 0x1C0;
        break;
    case 5:
        b->from.a = 0;
        break;
    }
    if (open != 0)
        b->cur = b->from;
    else
        b->cur = b->to;
}

/* 0x003DBB50, 0x38 bytes, matching. */
static void func_003DBB50(int k, int a, int b, int c)
{
    func_003DB9F0(&g_007BEC50[k], a, b, c);
}

/* 0x003DBB90, 0x1B0 bytes, matching. Box `b` opening at frame `t` of `d`, into `out`. */
static void func_003DBB90(Box5 *out, LineBox *b, int t, int d)
{
    Box5 *f = &b->from;
    int f0, e, v;

    switch (b->kind) {
    case 1:
        f0 = f->x;
        e = b->to.x;
        v = f0 + t * (e - f0) / d;
        out->x = v < e ? v : e;
        break;
    case 2:
        f0 = f->x;
        e = b->to.x;
        v = f0 + t * (e - f0) / d;
        out->x = v < e ? e : v;
        break;
    case 3:
        f0 = f->y;
        e = b->to.y;
        v = f0 + t * (e - f0) / d;
        out->y = v < e ? v : e;
        break;
    case 4:
        f0 = f->y;
        e = b->to.y;
        v = f0 + t * (e - f0) / d;
        out->y = v < e ? e : v;
        break;
    case 5:
        f0 = f->a;
        e = b->to.a;
        v = f0 + t * (e - f0) / d;
        out->a = v < e ? v : e;
        break;
    }
}

/* 0x003DBD40, 0xB0 bytes, matching. */
static void func_003DBD40(LineBox *b)
{
    Box5 *c = &b->cur;

    switch (b->kind) {
    case 0:
        b->t = b->end;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_003DBB90(c, b, b->t, b->step);
        break;
    }
    b->t++;
    if (b->t > b->end) {
        b->t = 0;
        b->state = 2;
        c->x = b->to.x;
        c->y = b->to.y;
        c->w = b->to.w;
        c->h = b->to.h;
        c->a = b->to.a;
    }
}

/* 0x003DBDF0, 0x1B0 bytes, matching. Closing. */
static void func_003DBDF0(Box5 *out, LineBox *b, int t, int d)
{
    Box5 *f = &b->from;
    int e, v;

    switch (b->kind) {
    case 1:
        e = b->to.x;
        v = e - t * (e - f->x) / d;
        out->x = v < e ? e : v;
        break;
    case 2:
        e = b->to.x;
        v = e - t * (e - f->x) / d;
        out->x = v < e ? v : e;
        break;
    case 3:
        e = b->to.y;
        v = e - t * (e - f->y) / d;
        out->y = v < e ? e : v;
        break;
    case 4:
        e = b->to.y;
        v = e - t * (e - f->y) / d;
        out->y = v < e ? v : e;
        break;
    case 5:
        e = f->a;
        v = b->to.a - t * (b->to.a - e) / d;
        out->a = v < e ? e : v;
        break;
    }
}

/* 0x003DBFA0, 0x84 bytes, matching. */
static void func_003DBFA0(LineBox *b)
{
    Box5 *c = &b->cur;

    switch (b->kind) {
    case 0:
        b->t = b->end;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_003DBDF0(c, b, b->t, b->step);
        break;
    }
    b->t++;
    if (b->t > b->end)
        func_003DB950(b);
}

/* 0x003DC040, 0x40 bytes, matching. */
void func_003DC040(void)
{
    int k;

    for (k = 0; k < 0x1A; k++)
        func_003DB950(&g_007BEC50[k]);
}

/* 0x003DC090, 0x48 bytes, matching. */
void func_003DC090(int k, Box5 *to)
{
    func_003DB950(&g_007BEC50[k]);
    func_003DB9B0(&g_007BEC50[k], k, to);
}

/* 0x003DC110, 0x64 bytes, matching. */
void func_003DC110(void)
{
    int k;
    LineBox *b;

    for (k = 0, b = g_007BEC50; k < 0x1A; k++, b++) {
        if (b->state == 1)
            func_003DBD40(b);
        if (b->state == 3)
            func_003DBFA0(b);
    }
}

/* 0x003DC0E0, 0x28 bytes, matching. Opens window `k`'s box. */
void func_003DC0E0(int k, int a, int b)
{
    func_003DBB50(k, 1, a, b);
}

/* 0x003DC180, 0x14C bytes. Line `line`'s rectangle in box `k` (each line 2 frames late). */
void func_003DC180(int k, int line, Box5 *out)
{
    int t;
    int step;

    t = g_007BEC50[k].t - (line - 1) * 2;
    step = g_007BEC50[k].step;
    if (t < 0)
        t = 0;
    if (step < t)
        t = step;
    out->x = g_007BEC50[k].cur.x;
    out->y = g_007BEC50[k].cur.y;
    out->w = g_007BEC50[k].cur.w;
    out->h = g_007BEC50[k].cur.h;
    out->a = g_007BEC50[k].cur.a;
    if (g_007BEC50[k].lines > 1) {
        if (g_007BEC50[k].state == 1)
            func_003DBB90(out, &g_007BEC50[k], t, step);
        else if (g_007BEC50[k].state == 3)
            func_003DBDF0(out, &g_007BEC50[k], t, step);
    }
}

/* 0x003DA750, 0x9C bytes, matching. */
void func_003DA750(void)
{
    Box5 b;

    b.x = 0xC; b.y = 0x32; b.w = 0xD0; b.h = 0x28; b.a = 0x80;
    func_003DC090(0x15, &b);
    func_003DC0E0(0x15, 1, 1);
    b.x = 0xF8; b.y = 0x5C; b.w = 0x100; b.h = 0xE2; b.a = 0x80;
    func_003DC090(0x16, &b);
    func_003DC0E0(0x16, 2, 1);
}
