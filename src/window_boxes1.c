/*
 * window_boxes1.c - window box set-ups between 0x00276B30 and 0x002784EC: each function fills
 * the boxes (records of 0x14 bytes: from x, y, w, h, to x, y, w, h, two alphas, the step count and
 * the step) and gauges of one screen. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_WINDOW_BOXES1_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { short x, y, w, h; } WbRect;   /* a rectangle of the layout tables */
#ifdef SW2E_PC
#define WB0 g_0076F3D0
#define WA0 (g_0076F3B8 - 0x18)
#else
extern struct { u8 b[0x26C]; } s_0076F3D0;       /* the menu screen's state (0x0076F3D0) */
extern struct { u8 b[0x30]; } s_0076F3A0;        /* (the object before it) */
#define WB0 ((u8 *)&s_0076F3D0)
#define WA0 ((u8 *)&s_0076F3A0)
#endif

/* One box: where it comes from, where it goes, the two alphas, the step count and the step. */
typedef struct { short x, y, w, h, x1, y1, w1, h1; u8 alpha, alpha1, count, step; } WbBox;

extern const WbRect g_0043FA80[80];   /* the menu screen's layout table */
#ifdef SW2E_PC
extern u8 g_0076F3D0[0x26C];
#endif
extern u8 g_0076F3B0[0x28C];          /* its boxes (records of 0x14 bytes) */
extern u8 g_0076F3B8[0x280];
extern u8 g_0076F3C5[0x1D7];

#define MENU_BOX(o) (*(WbBox *)(g_0076F3B0 + (o)))
#define LOAD_RECT(i) \
    r = (const short *)&g_0043FA80[i]; \
    h = r[3]; \
    w = r[2]; \
    y = r[1]; \
    x = r[0]
#define PUT_FROM(b) (b).x = x; (b).y = y; (b).w = w; (b).h = h
#define PUT_TO(b) (b).x1 = x; (b).y1 = y; (b).w1 = w; (b).h1 = h

/* Box `b` goes from rectangle `i` (alpha `a0`) to rectangle `j` (alpha `a1`) in `n` steps. */
#define BOX_MOVE(b, i, j, a0, a1, n) \
    LOAD_RECT(i); \
    PUT_FROM(b); \
    (b).step = 0; \
    (b).alpha = (a0); \
    LOAD_RECT(j); \
    PUT_TO(b); \
    (b).alpha1 = (a1); \
    (b).count = (n)
/* Box `b` goes from where it is to rectangle `i`. */
#define BOX_GO(b, i, a1, n) \
    LOAD_RECT(i); \
    PUT_TO(b); \
    (b).alpha1 = (a1); \
    (b).count = (n)
/* Box `b` stands still at the rectangle last read. */
#define BOX_STAND(b, a) \
    PUT_FROM(b); \
    PUT_TO(b); \
    (b).count = 0; \
    (b).step = 0; \
    (b).alpha = (a); \
    (b).alpha1 = (a)
#define BOX_AT(b, i, a) \
    LOAD_RECT(i); \
    BOX_STAND(b, a)
#define BOX_LOCALS \
    const short *r; \
    short x, y, w, h

void func_00276B30(void);
void func_00276C80(void);
void func_00278150(int param_1);
static void func_00276DD0(void);
static void func_002771E0(void);
static void func_00277420(void);
static void func_00277670(void);
static void func_00277960(void);
static void func_00277C60(void);
static void func_00277E30(void);
static void func_00277FB0(void);
void func_00278300(void);

/* 0x00276B30, 0x150 bytes, matching. Turns the menu's wheel by one entry (back): the closing box
 * and the two banners start moving, the entry shown becomes w[7] + 6. */
void func_00276B30(void)
{
    u8 *m = WB0;
    u8 *v = WA0;
    BOX_LOCALS;

    if (WB0[4] >= 6) {
        m[6] = 1;
        m[5] = 0xC;
        *(u32 *)(m + 0x264) = 0x43CC0000;
        m[7] = (m[7] + 4) % 5;
        m[4] = m[7] + 6;
        BOX_MOVE(*(WbBox *)(m + 0xB4), 19, 19, 0, 0x80, 0xC);
        BOX_GO(*(WbBox *)(v + 0x10), 3, 0x80, 0xC);
        BOX_MOVE(*(WbBox *)(m + 0x1B8), 76, 77, 0x80, 0x80, 0xC);
        func_00277C60();
    }
}

/* 0x00276C80, 0x150 bytes, matching. Turns the menu's wheel by one entry (forward): the closing box
 * and the two banners start moving, the entry shown becomes w[7] + 6. */
void func_00276C80(void)
{
    u8 *m = WB0;
    u8 *v = WA0;
    BOX_LOCALS;

    if (WB0[4] >= 6) {
        m[6] = 2;
        m[5] = 0xC;
        *(u32 *)(m + 0x264) = 0x43CC0000;
        m[7] = (m[7] + 1) % 5;
        m[4] = m[7] + 6;
        BOX_MOVE(*(WbBox *)(m + 0xB4), 19, 19, 0, 0x80, 0xC);
        BOX_GO(*(WbBox *)(v + 0x10), 3, 0x80, 0xC);
        BOX_MOVE(*(WbBox *)(m + 0x1B8), 76, 77, 0x80, 0x80, 0xC);
        func_00277C60();
    }
}

/* 0x00276DD0, 0x410 bytes, matching. The menu's boxes at rest at their starting places. */
static void func_00276DD0(void)
{
    BOX_LOCALS;

    h = g_0043FA80[0].h;
    w = g_0043FA80[0].w;
    y = g_0043FA80[0].y;
    x = g_0043FA80[0].x;
    BOX_STAND(MENU_BOX(0x0), 0x50);
    BOX_AT(MENU_BOX(0x84), 1, 0x33);
    BOX_AT(MENU_BOX(0x34), 5, 0x80);
    BOX_AT(MENU_BOX(0x48), 7, 0x80);
    BOX_AT(MENU_BOX(0x5C), 8, 0x80);
    BOX_AT(MENU_BOX(0x70), 9, 0x80);
    BOX_AT(MENU_BOX(0xD4), 18, 0);
    BOX_AT(MENU_BOX(0xE8), 66, 0);
}

/* 0x002771E0, 0x23C bytes, matching. The boxes that open the menu's second level. */
static void func_002771E0(void)
{
    BOX_LOCALS;

    g_0076F3C5[0] = 1;
    BOX_MOVE(MENU_BOX(0x0), 2, 3, 0x50, 0x80, 0x19);
    BOX_GO(MENU_BOX(0x84), 1, 0x33, 0x19);
    BOX_GO(MENU_BOX(0x34), 6, 0, 0x19);
    BOX_GO(MENU_BOX(0x48), 7, 0, 5);
    BOX_GO(MENU_BOX(0x5C), 8, 0, 5);
    BOX_GO(MENU_BOX(0x70), 9, 0, 5);
}

/* 0x00277420, 0x248 bytes, matching. The boxes of the menu's third level. */
static void func_00277420(void)
{
    BOX_LOCALS;

    g_0076F3C5[0] = 0;
    BOX_GO(MENU_BOX(0xD4), 19, 0x80, 0xC);
    BOX_MOVE(MENU_BOX(0x1D8), 76, 77, 0x80, 0x80, 0xC);
    BOX_AT(MENU_BOX(0x84), 1, 0x33);
    BOX_AT(MENU_BOX(0x34), 6, 0);
    BOX_GO(MENU_BOX(0xE8), 67, 0x80, 0xC);
}

/* 0x00277670, 0x2F0 bytes, matching. The boxes that go back to the menu's second level. */
static void func_00277670(void)
{
    BOX_LOCALS;

    g_0076F3C5[0] = 0;
    BOX_GO(MENU_BOX(0x98), 11, 0, 0xC);
    BOX_GO(MENU_BOX(0xAC), 13, 0, 0xC);
    BOX_GO(MENU_BOX(0x0), 3, 0x80, 0xC);
    BOX_GO(MENU_BOX(0xD4), 19, 0x80, 0xC);
    BOX_AT(MENU_BOX(0x84), 1, 0x33);
    BOX_AT(MENU_BOX(0x34), 6, 0);
    BOX_GO(MENU_BOX(0xFC), 21, 0x80, 0x19);
    BOX_GO(MENU_BOX(0xE8), 67, 0x80, 0xC);
    func_00277C60();
}

/* 0x00277960, 0x228 bytes, matching. The seven boxes of the menu's entries go to their places. */
static void func_00277960(void)
{
    BOX_LOCALS;

    BOX_GO(MENU_BOX(0x124), 23, 0x80, 0x19);
    BOX_GO(MENU_BOX(0x138), 28, 0x80, 0x19);
    BOX_GO(MENU_BOX(0x14C), 46, 0x80, 0xC);
    BOX_GO(MENU_BOX(0xC0), 15, 0x80, 0xC);
    BOX_GO(MENU_BOX(0xD4), 19, 0x80, 0xC);
    BOX_GO(MENU_BOX(0xFC), 21, 0x80, 0x19);
    BOX_GO(MENU_BOX(0xE8), 67, 0x80, 0xC);
}

/* 0x00277C60, 0x1CC bytes, matching. The three boxes of the wheel's entries appear. */
static void func_00277C60(void)
{
    BOX_LOCALS;

    BOX_MOVE(MENU_BOX(0x214), 72, 73, 0, 0x80, 0xC);
    BOX_MOVE(MENU_BOX(0x1EC), 68, 69, 0, 0x80, 0xC);
    BOX_MOVE(MENU_BOX(0x200), 70, 71, 0, 0x80, 0xC);
}

/* 0x00277E30, 0x178 bytes, matching. The three glows light up at the same place (two rectangles for the three). */
static void func_00277E30(void)
{
    BOX_LOCALS;

    BOX_MOVE(MENU_BOX(0x228), 74, 74, 0x40, 0x80, 0xC);
    BOX_MOVE(MENU_BOX(0x23C), 75, 75, 0x40, 0x80, 0xC);
    BOX_MOVE(MENU_BOX(0x250), 74, 74, 0x40, 0x80, 0xC);
}

/* 0x00277FB0, 0x198 bytes, matching. The two boxes of the menu screen set up from the layout table 0x0043FA80 (the first branches test a byte below 0: never taken, as in the original), then the step counts. */
static void func_00277FB0(void)
{
    u8 *w = WB0;
    u8 *a = WA0;
    const short *t;

    if (WB0[5] <= -1) {
        a[0x22] = 0; a[0x23] = 0;
        *(short *)(a + 0x16) = g_0043FA80[0].h; *(short *)(a + 0x1E) = g_0043FA80[0].h;
        *(short *)(a + 0x14) = g_0043FA80[0].w; *(short *)(a + 0x1C) = g_0043FA80[0].w;
        *(short *)(a + 0x12) = g_0043FA80[0].y; *(short *)(a + 0x1A) = g_0043FA80[0].y;
        *(short *)(a + 0x10) = g_0043FA80[0].x; *(short *)(a + 0x18) = g_0043FA80[0].x;
        a[0x20] = 0x80; a[0x21] = 0x80;
    } else {
        a[0x22] = WB0[5];
        *(short *)(a + 0x18) = g_0043FA80[0].x;
        *(short *)(a + 0x1A) = g_0043FA80[0].y;
        *(short *)(a + 0x1C) = g_0043FA80[0].w;
        *(short *)(a + 0x1E) = g_0043FA80[0].h;
        a[0x21] = 0x80;
    }
    if (w[5] <= -1) {
        short x, y, ww, h;

        t = (const short *)&g_0043FA80[-1];
        h = t[3];
        ww = t[2];
        y = t[1];
        x = t[0];
        w[0xEC] = 0x80; w[0xED] = 0x80;
        w[0xEE] = 0; w[0xEF] = 0;
        *(short *)(w + 0xE0) = ww; *(short *)(w + 0xE8) = ww;
        *(short *)(w + 0xDC) = x; *(short *)(w + 0xE4) = x;
        *(short *)(w + 0xDE) = y; *(short *)(w + 0xE6) = y;
        *(short *)(w + 0xE2) = h; *(short *)(w + 0xEA) = h;
    } else {
        w[0xEE] = w[5];
        w[0xED] = 0x80;
    }
    w[0x101] = 0;
    w[0x102] = 0xC;
    g_0076F3B8[0x25E] = 0;
    w[0x115] = 0;
    w[0x116] = 0xC;
    w[0x129] = 0;
    w[0x12A] = 0xC;
    w[0x151] = 0;
    w[0x152] = 0xC;
    w[0x13D] = 0;
    w[0x13E] = 0xC;
    w[0x165] = 0;
    w[0x166] = 0xC;
    w[0x179] = 0;
    w[0x17A] = 0xC;
    w[0x18D] = 0;
    w[0x18E] = 0xC;
    w[0x1A1] = 0;
    w[0x1A2] = 0xC;
    w[0x1B5] = 0;
    w[0x1B6] = 0xC;
    w[0xB1] = 0;
    w[0xB2] = 0xC;
    w[0xC5] = 0;
    w[0xC6] = 0xC;
    w[0xDA] = 0xC;
    w[0xD9] = 0;
}

/* 0x00278300, 0x1EC bytes, matching. */
#pragma push
#pragma opt_unroll_loops on
void func_00278300(void)
{
    u8 *w = WB0;
    int iVar1;
    int lVar2;

  (*(u32 *)(WB0 + 0x10)) = 0;
  if ((*(u32 *)(WB0 + 0x0)) == 0) {
    func_00101400(0);
    (*(u8 *)(w + 0x4)) = 0;
    (*(u8 *)(w + 0x5)) = 0;
    lVar2 = func_002EFBB0();
    (*(u8 *)(w + 0x245)) = (lVar2 != 0) ^ 1;
    (*(u8 *)(w + 0x246)) = 0;
    (*(u8 *)(w + 0x7)) = func_002782D0((*(u8 *)(w + 0x7)));
    (*(u32 *)(w + 0x8)) = 1;
    (*(u32 *)(w + 0xC)) = 1;
    (*(u8 *)(w + 0x6)) = 3;
    for (iVar1 = 0; iVar1 < 0x17; iVar1++)
      w[0x247 + iVar1] = 0;
    (*(u8 *)(w + 0x25F)) = 0;
    (*(u32 *)(w + 0x264)) = 0x43cc0000;
    (*(u8 *)(w + 0x260)) = 0;
    (*(u8 *)(w + 0x268)) = 0;
    (*(u8 *)(w + 0x269)) = 0;
    (*(u8 *)(w + 0x244)) = 0;
    func_00273B10();
    (*(u16 *)(w + 0x64)) = 0;
    (*(u16 *)(w + 0x66)) = 0;
    (*(u16 *)(w + 0x68)) = 0;
    (*(u16 *)(w + 0x6A)) = 0;
    (*(u16 *)(w + 0x6C)) = 0;
    (*(u16 *)(w + 0x6E)) = 0;
    (*(u16 *)(w + 0x70)) = 0;
    (*(u16 *)(w + 0x72)) = 0;
    (*(u8 *)(w + 0x76)) = 0;
    (*(u8 *)(w + 0x77)) = 0;
    (*(u8 *)(w + 0x74)) = 0;
    (*(u8 *)(w + 0x75)) = 0;
    (*(u16 *)(w + 0x14)) = 0;
    (*(u16 *)(w + 0x16)) = 0;
    (*(u16 *)(w + 0x18)) = 0;
    (*(u16 *)(w + 0x1A)) = 0;
    (*(u16 *)(w + 0x1C)) = 0;
    (*(u16 *)(w + 0x1E)) = 0;
    (*(u16 *)(w + 0x20)) = 0;
    (*(u16 *)(w + 0x22)) = 0;
    (*(u8 *)(w + 0x26)) = 0;
    (*(u8 *)(w + 0x27)) = 0;
    (*(u8 *)(w + 0x24)) = 0;
    (*(u8 *)(w + 0x25)) = 0;
    (*(u16 *)(w + 0x28)) = 0;
    (*(u16 *)(w + 0x2A)) = 0;
    (*(u16 *)(w + 0x2C)) = 0;
    (*(u16 *)(w + 0x2E)) = 0;
    (*(u16 *)(w + 0x30)) = 0;
    (*(u16 *)(w + 0x32)) = 0;
    (*(u16 *)(w + 0x34)) = 0;
    (*(u16 *)(w + 0x36)) = 0;
    (*(u8 *)(w + 0x3A)) = 0;
    (*(u8 *)(w + 0x3B)) = 0;
    (*(u8 *)(w + 0x38)) = 0;
    (*(u8 *)(w + 0x39)) = 0;
    (*(u16 *)(w + 0x3C)) = 0;
    (*(u16 *)(w + 0x3E)) = 0;
    (*(u16 *)(w + 0x40)) = 0;
    (*(u16 *)(w + 0x42)) = 0;
    (*(u16 *)(w + 0x44)) = 0;
    (*(u16 *)(w + 0x46)) = 0;
    (*(u16 *)(w + 0x48)) = 0;
    (*(u16 *)(w + 0x4A)) = 0;
    (*(u8 *)(w + 0x4E)) = 0;
    (*(u8 *)(w + 0x4F)) = 0;
    (*(u8 *)(w + 0x4C)) = 0;
    (*(u8 *)(w + 0x4D)) = 0;
    (*(u16 *)(w + 0x50)) = 0;
    (*(u16 *)(w + 0x52)) = 0;
    (*(u16 *)(w + 0x54)) = 0;
    (*(u16 *)(w + 0x56)) = 0;
    (*(u16 *)(w + 0x58)) = 0;
    (*(u16 *)(w + 0x5A)) = 0;
    (*(u16 *)(w + 0x5C)) = 0;
    (*(u16 *)(w + 0x5E)) = 0;
    (*(u8 *)(w + 0x62)) = 0;
    (*(u8 *)(w + 0x63)) = 0;
    (*(u8 *)(w + 0x60)) = 0;
    (*(u8 *)(w + 0x61)) = 0;
    func_00274A10();
    func_00276DD0();
    func_00278150((*(u8 *)(w + 0x4)));
    (*(u32 *)(w + 0x0)) = 1;
  }
  return;
}
#pragma pop

extern u8 g_0076F3D0[0x26C];

/* 0x00278150, 0x16C bytes, matching. Sets the menu mode (+4 of 0x0076F3D0) and runs its set-up; +5 a
 * timer, +6 a sub-step, +7 the selected entry. */
void func_00278150(int param_1)
{
    u8 *s = g_0076F3D0;
    u32 prev = g_0076F3D0[4];

    g_0076F3D0[4] = param_1;
    switch (g_0076F3D0[4]) {
    case 0:
        func_00273B10();
        func_00276DD0();
        return;
    case 1:
        s[5] = 0xc;
        func_002771E0();
        break;
    case 2:
        s[5] = 0xc;
        break;
    case 3:
        s[5] = 0xc;
        func_00277420();
        func_00277C60();
        break;
    case 4:
        func_00277670();
        s[5] = 0;
        s[6] = 3;
        s[4] = s[7] + 6;
        break;
    case 5:
        s[6] = 3;
        s[5] = 0xc;
        func_00277960();
        func_00277C60();
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        #ifdef SW2E_PC
        func_00277B90();
#else
        {
            extern void func_00277B90(int);

            func_00277B90(prev);   /* the original passes the old mode (unused) */
        }
#endif
        break;
    case 11:
        s[5] = 0xc;
        s[6] = 4;
        break;
    case 12:
        s[5] = 0xc;
        break;
    case 13:
        s[5] = 0x32;
        func_00277E30();
        break;
    case 14:
        s[5] = 0x19;
        break;
    case 15:
        s[5] = 0xc;
        func_001B8F60(0, 6, 8);
        func_00277FB0();
        break;
    case 16:
        break;
    }
}
