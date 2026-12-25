/*
 * ui_layouts.c - the window boxes of a menu screen at 0x00794E30 (records of 0x14 bytes: from x, y,
 * w, h, to x, y, w, h, two alphas, the step count and the step) and its two pulsing gauges
 * (0x00794FAC, 0x00794FC4). 0x002B3CF0 sets them for page `k`. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly; the store widths come from the disassembly). Unknown functions and globals keep
 * neutral names (func_/g_ + address); comments with a question mark are hypotheses.
 */

#define SW2E_FILE_UI_LAYOUTS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* One window box: start and end rectangles, start and end alphas, step count, step. */
typedef struct {
    short x0, y0, w0, h0;
    short x1, y1, w1, h1;
    u8 a0, a1, steps, step;
} LayoutBox;

/* A pulsing gauge (func_002C5AC0): current value, top value, two run flags. */
typedef struct {
    u8 pad0[4];
    u8 value, pad5, top, pad7;
    int run, back;
    u8 pad10[8];
} LayoutGauge;

extern struct {
    LayoutBox page;               /* 0x00794E30 */
    LayoutBox back;               /* 0x00794E44 */
    LayoutBox line;               /* 0x00794E58 */
    LayoutBox mark;               /* 0x00794E6C */
    LayoutBox top[4];             /* 0x00794E80 */
    u8 pad_D0[0x64];              /* 0x00794ED0 */
    LayoutBox slide[2];           /* 0x00794F34 */
    u8 pad_12C[0x14];             /* 0x00794F5C */
    LayoutBox side[3];            /* 0x00794F70 */
    LayoutGauge gauge[2];         /* 0x00794FAC */
    LayoutBox pair[4];            /* 0x00794FDC */
    LayoutBox pop[2];             /* 0x0079502C */
    int limit;                    /* 0x00795054 */
} s_00794E30;

#define SET_BOX(b, X0, Y0, W0, H0, A0, X1, Y1, W1, H1, A1, N) \
    do { \
        (b).x0 = (X0); \
        (b).y0 = (Y0); \
        (b).w0 = (W0); \
        (b).h0 = (H0); \
        (b).step = 0; \
        (b).a0 = (A0); \
        (b).x1 = (X1); \
        (b).y1 = (Y1); \
        (b).w1 = (W1); \
        (b).h1 = (H1); \
        (b).a1 = (A1); \
        (b).steps = (N); \
    } while (0)

/* An empty box: both rectangles, then the four bytes. */
#define CLEAR_BOX(b, A0, A1, N) \
    do { \
        (b).x0 = 0; \
        (b).y0 = 0; \
        (b).w0 = 0; \
        (b).h0 = 0; \
        (b).x1 = 0; \
        (b).y1 = 0; \
        (b).w1 = 0; \
        (b).h1 = 0; \
        (b).step = 0; \
        (b).a0 = (A0); \
        (b).a1 = (A1); \
        (b).steps = (N); \
    } while (0)

#define L s_00794E30

/* 0x002B3CF0, 0xEB0 bytes, matching. Sets the boxes of page `k`. */
void func_002B3CF0(int k)
{
    L.limit = 0;
    CLEAR_BOX(L.back, 0x80, 0x80, 0x28);
    switch (k) {
    case 0x16:
        func_002C5A90((u8 *)&L.gauge[0]);
        break;
    case 0x17:
        func_002C5AC0(1.0f, (u8 *)&L.gauge[0], 0, 0x40, 0, 1);
        break;
    case 0x18:
        func_002C5AC0(1.0f, (u8 *)&L.gauge[0], 0, 0x40, 0, 1);
        break;
    case 0x19:
        L.gauge[0].value = L.gauge[0].top;
        L.gauge[0].run = 0;
        L.gauge[0].back = 1;
        break;
    case 0x1A:
        L.gauge[0].value = L.gauge[0].top;
        L.gauge[0].run = 1;
        L.gauge[0].back = 0;
        break;
    case 0x1B:
        func_002C5A90((u8 *)&L.gauge[1]);
        func_002C5AC0(1.0f, (u8 *)&L.gauge[1], 0, 0x20, 0, 1);
        break;
    case 0x1C:
        L.gauge[1].value = L.gauge[1].top;
        L.gauge[1].run = 0;
        L.gauge[1].back = 1;
        break;
    case 0x1D:
        L.gauge[1].value = L.gauge[1].top;
        L.gauge[1].run = 1;
        L.gauge[1].back = 0;
        break;
    case 0x15:
        SET_BOX(L.back, 0, 0, 0, 0, 0x80, 0, 0, 0, 0, 0, 0xC);
        break;
    case 0x14:
        SET_BOX(L.mark, -0x20, 0x30, 0x20, 0x18, 0x80, 0x10, 0x30, 0x20, 0x18, 0, 0xC);
        break;
    case 0:
        SET_BOX(L.top[0], 0, -0x28, 0x130, 0x38, 0, 0, 0, 0x130, 0x38, 0x80, 0xC);
        SET_BOX(L.top[1], 0, -0x10, 0x168, 0x28, 0, 0, 0, 0x168, 0x28, 0x80, 0xC);
        SET_BOX(L.top[2], 0xD0, 0x170, 0x130, 0x38, 0, 0xD0, 0x148, 0x130, 0x38, 0x80, 0xC);
        SET_BOX(L.top[3], 0x98, 0x168, 0x168, 0x28, 0, 0x98, 0x158, 0x168, 0x28, 0x80, 0xC);
        break;
    case 5:
        func_0028D5D0(0xC);
        break;
    case 6:
        func_0028D5D0(0xE);
        break;
    case 9:
        SET_BOX(L.slide[0], 0x200, 0x5C, 0xA4, 0x4E, 0, 0x154, 0x5C, 0xA4, 0x4E, 0x80, 10);
        SET_BOX(L.slide[1], 0x200, 0x58, 0xF0, 0xFE, 0, 0x108, 0x58, 0xF0, 0xFE, 0x80, 10);
        SET_BOX(L.side[1], 0xE8, 0x14C, -1, -1, 0, 0xE8, 0x14C, -1, -1, 0x70, 0x28);
        SET_BOX(L.side[0], -0x2C, 0x20, 0x100, 0x138, 0, -0x2C, 0x20, 0x100, 0x138, 0x53, 0x28);
        SET_BOX(L.side[2], -0x2C, 0x20, 0x100, 0x138, 0, -0x2C, 0x20, 0x100, 0x138, 0x70, 0x28);
        break;
    case 10:
        SET_BOX(L.side[1], 0xE8, 0x14C, -1, -1, 0, 0xE8, 0x14C, -1, -1, 0x80, 0x28);
        SET_BOX(L.side[0], -0x2C, 0x20, 0x100, 0x138, 0, -0x2C, 0x20, 0x100, 0x138, 0x53, 0x28);
        SET_BOX(L.side[2], -0x2C, 0x20, 0x100, 0x138, 0, -0x2C, 0x20, 0x100, 0x138, 0x80, 0x28);
        break;
    case 8:
        CLEAR_BOX(L.page, 0, 0x80, 0x28);
        break;
    case 0xB:
        SET_BOX(L.line, 0x338, 0x12, 0x138, 0x44, 0, 0xCC, 0x12, 0x138, 0x44, 0x80, 10);
        break;
    case 0xD:
        SET_BOX(L.pair[0], -0xB0, 0xAB, 0xB0, 0x80, 0x80, 0x3D, 0xAB, 0xB0, 0x80, 0x80, 10);
        SET_BOX(L.pair[1], 0x200, 0xAB, 0xB0, 0x80, 0x80, 0x111, 0xAB, 0xB0, 0x80, 0x80, 10);
        SET_BOX(L.pair[2], -0x8C, 0, 0, 0, 0x80, 0x4B, 0, 0, 0, 0x80, 10);
        SET_BOX(L.pair[3], 0x200, 0, 0, 0, 0x80, 0x11E, 0, 0, 0, 0x80, 10);
        break;
    case 0xE:
        CLEAR_BOX(L.page, 0, 0x80, 0x28);
        SET_BOX(L.pop[0], 0xA8, 0xAF, 0xB0, 0x80, 0x80, 0xA8, 0xAF, 0xB0, 0x80, 0x80, 10);
        SET_BOX(L.pop[1], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 10);
        break;
    case 0xF:
        CLEAR_BOX(L.page, 0, 0x80, 0x28);
        SET_BOX(L.pop[0], 0xA8, 0xAF, 0xB0, 0x80, 0x80, 0xA8, 0xAF, 0xB0, 0x80, 0x80, 10);
        SET_BOX(L.pop[1], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 10);
        break;
    case 0x10:
        CLEAR_BOX(L.page, 0, 0x80, 0x28);
        SET_BOX(L.pop[0], 0xA8, 0xAF, 0xB0, 0x80, 0x80, 0xA8, 0xAF, 0xB0, 0x80, 0x80, 10);
        SET_BOX(L.pop[1], 0, 0, 0, 0, 0x80, 0, 0, 0, 0, 0x80, 0);
        break;
    case 0x11:
        L.limit = 10000000;
        break;
    case 0x12:
        CLEAR_BOX(L.page, 0, 0x80, 0x28);
        break;
    }
}

