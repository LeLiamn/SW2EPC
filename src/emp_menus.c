/*
 * emp_menus.c - Empire mode menu pieces between 0x00398630 and 0x0039D768: the province command
 * menu (state at 0x007BA8B0: +0x08 the page, +0x0C its kind, +0x14 the selected entry, +0x1C
 * a timer, +0x20 a result, +0x24 the entries' availability), the item and gift menus (state at
 * FC2C0()[0x1AB]) and their small drawers. Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_MENUS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

extern int g_007BA8C4[], g_007BA8CC[];
extern int g_007BA8BC[];
extern int g_007BA8D0[];
extern int g_007BA8B8[];
extern int g_007BA8D4[];
extern short g_007BAA54[6];
extern u8 g_007BA8B0[];                 /* the menu state (g_007BAA54 is its +0x1A4) */
extern int g_007BAA64[];
extern u8 g_007BAA70[], g_0045D7E8[8];   /* (small data) */
extern int g_00459B60[][2];
#ifdef SW2E_PC
extern ps2ptr g_0043C5A8_a;
#define g_0043C5A8 ((u8 *)PS2_PTR(g_0043C5A8_a))
#define g_0043C5A8_SET(v) (g_0043C5A8_a = PS2_ADDR(v))
#else
extern u8 *g_0043C5A8[];
#define g_0043C5A8 (g_0043C5A8[0])
#define g_0043C5A8_a (*(ps2ptr *)&g_0043C5A8)
#define g_0043C5A8_SET(v) (g_0043C5A8 = (v))
#endif
extern u8 g_00500764, g_00500765;
extern u16 g_0050074C;

/* 0x00500700: the controllers' state, 0x88 bytes per controller (see scene_config.c). */
typedef struct {
    u8 unknown_00[0x4C];
    unsigned short pressed;
    unsigned short held;
    u8 unknown_50[0x14];
    u8 ready;
    u8 connected;
    u8 unknown_66[0x22];
} PadState;
extern PadState g_00500700[2];
#define pad1_ready() ((g_00500700[0].ready & 1) ? (g_00500700[0].connected & 1) == 1 : 0)
#define PAD1_PRESSED() ((unsigned short)(pad1_ready() ? g_00500700[0].pressed : 0))

void func_00397B10(int k);
int func_0039A630(void);
void func_00398ED0(void);
int func_002F7D90(int a, int (*fn)(), int b, int c, int d, int e);
void func_0039C540(int k);
void func_0039C490(int k);
int func_00374250(void);
void func_00388710(void);

#define MENU2() ((int *)PS2_PTR(func_002FC2C0()[0x1AB]))

/* 0x00398630, 0x20 bytes, matching. Whether the current entry is available. */
int func_00398630(void)
{
    return g_007BA8D4[(*g_007BA8B8)];
}

/* 0x00398650, 0x44 bytes, matching. */
void func_00398650(int v)
{
    (*g_007BAA64) = v;
    if (v == 1 && (*g_007BA8BC) == 1)
        func_00376100(4, 9, 0x15C);
}

/* 0x00398A80, 0x1C bytes, matching. */
void func_00398A80(void)
{
    func_00373B60();
}

/* 0x00398BD0, 0xC0 bytes. Draws entry `k`'s plate (dimmed when not available). */
void func_00398BD0(int x, int y, int k)
{
    int a = g_007BA8D4[k] == 0 ? 0x40 : 0x80;

    func_001ABE40(func_0030D7D0(), 0x5D, x + g_00459B60[k][0], func_00397B00(y + g_00459B60[k][1]),
                  0, 0x98, 0x14, a, 1, 0);
}

/* 0x0039A080, 0x34 bytes, matching. */
int func_0039A080(void)
{
    if (g_007BA8C4[0] >= 0xE && g_007BA8C4[0] <= 0x13)
        return 1;
    return 0;
}

/* 0x0039A0C0, 0x48 bytes, matching. */
int func_0039A0C0(void)
{
    if ((g_007BA8C4[0] >= 1 && g_007BA8C4[0] <= 3) || (g_007BA8C4[0] >= 8 && g_007BA8C4[0] <= 10))
        return 1;
    return 0;
}

/* 0x0039A110, 0x4C bytes, matching. */
int func_0039A110(void)
{
    if ((g_007BA8C4[0] >= 4 && g_007BA8C4[0] <= 6) || (g_007BA8C4[0] >= 0xB && g_007BA8C4[0] <= 0xD))
        return 1;
    return 0;
}

/* 0x0039A540, 0x30 bytes, matching. */
int func_0039A540(void)
{
    if ((*g_007BA8B8) == 0 || (*g_007BA8B8) == 7)
        return 1;
    return 0;
}

/* 0x0039A570, 0x34 bytes, matching. */
int func_0039A570(void)
{
    if ((*g_007BA8B8) >= 0xE && (*g_007BA8B8) <= 0x13)
        return 1;
    return 0;
}

/* 0x0039A5B0, 0x78 bytes, matching. */
int func_0039A5B0(void)
{
    int v = (*g_007BA8B8);

    if ((v >= 1 && v <= 3) || (v >= 8 && v <= 10) || (v >= 4 && v <= 6) || (v >= 0xB && v <= 0xD))
        return 1;
    return 0;
}

/* 0x0039AF30, 0x3C bytes, matching. The first free slot (from 0xE; -1: none). */
int func_0039AF30(void)
{
    int k;

    for (k = 0; k < 6; k++) {
        if (*(short *)(g_007BA8B0 + k * 2 + 0x1A4) == -1)
            return k + 0xE;
    }
    return -1;
}

/* 0x0039AF70, 0x30 bytes, matching. */
void func_0039AF70(void)
{
    func_0039A880(1);
    (*g_007BA8D0) = 1;
    func_00397B10(5);
}

/* 0x0039B6B0, 0x50 bytes, matching. */
void func_0039B6B0(void)
{
    int *p = func_003DB900(0xD);

    func_00380E80(PS2_ADDR(func_0030D7D0()), func_0039A630(), p[0], p[1]);
}

/* 0x0039B700, 0x74 bytes, matching. The command menu's drawing. */
void func_0039B700(void)
{
    switch ((*g_007BA8BC)) {
    case 1:
        func_00398A80();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
        func_00398ED0();
        break;
    case 6:
    case 7:
    case 8:
        func_00398ED0();
        func_0039B6B0();
        break;
    }
}

void func_0039B820(void);
void func_0039B890(void);

/* 0x0039B980, 0xC8 bytes, matching. Steps the officer arrangement by its window mode (0x007BA8BC):
 * 0 opens it (map redrawn, mode 4), 1 / 3 / 2, 4, 5 return their step's answer, 6, 8, 7, 9
 * their steps; 2 while it runs. Other modes return no value (as in the original). */
int func_0039B980(void)
{
    switch (*(int *)PS2_PTR(0x007BA8BC)) {
    case 0:
        func_0039A880(0);
        func_003A7B60();
        func_003A7FF0(1);
        func_00397B10(4);
        return 2;
    case 1:
        return func_0039ADA0();
    case 3:
        return func_0039AFA0();
    case 2:
    case 4:
    case 5:
        return func_0039B780();
    case 6:
    case 8:
        func_0039B820();
        return 2;
    case 7:
        func_0039B890();
        return 2;
    case 9:
        func_0039B920();
        return 2;
    }
}

/* 0x0039B820, 0x70 bytes, matching. */
void func_0039B820(void)
{
    g_007BA8CC[0]++;
    if (g_007BA8CC[0] > 5) {
        g_007BA8CC[0] = 0;
        if ((*g_007BA8BC) == 6)
            func_00397B10(7);
        else if ((*g_007BA8BC) == 8)
            func_00397B10(3);
    }
}

/* 0x0039B890, 0x8C bytes, matching. */
void func_0039B890(void)
{
    if ((PAD1_PRESSED() & 0x10) != 0) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00397B10(8);
    }
}

/* 0x0039BA50, 0x8 bytes, matching. */
u8 *func_0039BA50(void)
{
    return g_0045D7E8;
}

/* 0x0039BA60, 0x8 bytes, matching. */
void func_0039BA60(int *p)
{
    *p = 0;
}

/* 0x0039BB00, 0x40 bytes, matching. Leaves the command menu. */
void func_0039BB00(void)
{
    int *st = func_002FC2C0();

    func_0039BA60((int *)PS2_PTR(st[0x1A9]));
    func_002FC560();
    st[0] = 0;
    func_003A9480(0);
}

/* 0x0039BB40, 0x40 bytes, matching. */
void func_0039BB40(void)
{
    switch (*(int *)PS2_PTR(func_002FC2C0()[0x1A9])) {
    case 1:
        func_0039B700();
        break;
    }
}

/* 0x0039BC10, 0xC bytes, matching. */
u8 *func_0039BC10(void)
{
    return g_007BAA70;
}

/* 0x0039BC80, 0x2C bytes, matching. */
void func_0039BC80(void)
{
    func_00373970(8, (int)0x80000000, func_00327C00());
}

/* 0x0039BCB0, 0x2C bytes, matching. */
void func_0039BCB0(void)
{
    func_00373970(7, (int)0x80000000, func_00327C00());
}

/* 0x0039BCE0, 0x58 bytes, matching. Opens the list of the player force's officers. */
void func_0039BCE0(void)
{
    int n = func_002F7D90(0, func_002F8160, func_00327D50(), 0, 1, 0);

    func_0032D300(2, PS2_ADDR(func_002F7B10()), n);
}

/* Whether `v` is an item id (0-99). */
static inline int is_item_id(int v)
{
    return v >= 0 && v < 100;
}

/* 0x0039BEE0, 0x64 bytes, matching. Whether an item is held. */
int func_0039BEE0(void)
{
    int k;

    func_002FC2C0();
    for (k = 0; k < 5; k++) {
        if (is_item_id(func_00328330(k)))
            return 1;
    }
    return 0;
}

/* 0x0039BF50, 0x64 bytes, matching. Whether a reward item is held. */
int func_0039BF50(void)
{
    int k;

    func_002FC2C0();
    for (k = 0; k < 5; k++) {
        if (is_item_id(func_00328640(k)))
            return 1;
    }
    return 0;
}

/* 0x0039C3E0, 0x2C bytes, matching. */
void func_0039C3E0(void)
{
    func_00373970(9, (int)0x80000000, func_00327C00());
}

/* 0x0039C630, 0x60 bytes, matching. The item menu's step 0. */
void func_0039C630(void)
{
    int *st = func_002FC2C0();
    int v = func_00389050();

    if (v == 1) {
        func_0039C540(func_00389090() + 1);
    } else if (v == 0) {
        func_002FC560();
        st[0] = 0;
    }
}

/* 0x0039C690, 0xA4 bytes, matching. A yes (0), no (1) or nothing (2) from the pad. */
int func_0039C690(void)
{
    int v = PAD1_PRESSED();

    if ((v & 0x40) != 0)
        return 1;
    if ((v & 0x10) != 0) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    return 2;
}

/* 0x0039C740, 0x34 bytes, matching. */
void func_0039C740(void)
{
    *MENU2() = 0;
    func_0039C490(0);
    func_00388140(4);
}

/* Waits for the message box: closed goes back to the menu. */
static inline void box_step(void)
{
    int *m = MENU2();
    int v;

    func_00373790(1);
    v = func_00374250();
    func_00373790(0);
    if (v == 0) {
        m[2] = -1;
        func_0039C740();
        func_00373F60();
    } else if (v == 1) {
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00373F60();
    }
}

/* 0x0039C780, 0x94 bytes, matching. */
void func_0039C780(void)
{
    box_step();
}

/* 0x0039C820, 0x94 bytes, matching. */
void func_0039C820(void)
{
    box_step();
}

/* 0x0039C960, 0x38 bytes, matching. */
static int func_0039C960(int a, int b)
{
    int r;

    if (a == 0x1D) {
        if (b == 3)
            r = 0x78;
        else
            r = b + 0x68;
    } else {
        r = b + a * 4;
    }
    return r;
}

/* 0x0039C9A0, 0x38 bytes, matching. */
static int func_0039C9A0(int v)
{
    if (v == 0x1A)
        v = 0x1D;
    else if (v >= 0x1b && v < 0x1E)
        v--;
    return v;
}

/* 0x0039C9E0, 0x74 bytes, matching. The first of the four entries not yet unlocked (4: none). */
int func_0039C9E0(void)
{
    int a = func_0039C9A0(*(short *)((u8 *)MENU2() + 0x1C)), k;

    for (k = 0; k < 4; k++) {
        if (func_00328C00(func_0039C960(a, k)) == 0)
            return k;
    }
    return 4;
}

/* 0x0039D060, 0x1C bytes, matching. */
void func_0039D060(void)
{
    func_0039CE50();
}

/* The item menu's step (turn state +0x6AC points at it). */
#define ITEM_STEP (*(int *)PS2_PTR(func_002FC2C0()[0x1AB]))

/* 0x0039D4A0, 0xE8 bytes, matching. Command page 7 (the item menu): its steps 0-9; 5. */
int func_0039D4A0(void)
{
    switch (ITEM_STEP) {
    case 0: func_0039C630(); break;
    case 1: func_0039C780(); break;
    case 2: func_0039C820(); break;
    case 3: func_0039C8C0(); break;
    case 4: func_0039CA60(); break;
    case 6: func_0039D080(); break;
    case 7: func_0039CE50(); break;
    case 8: func_0039D060(); break;
    case 9: func_0039D130(); break;
    case 5: func_0039D260(); break;
    }
    return 5;
}

/* 0x0039D930, 0x18 bytes, matching. Officer 0x1D is shown as 0x1A. */
int func_0039D930(int o)
{
    if (o == 0x1D)
        o = 0x1A;
    return o;
}

/* 0x0039D950, 0x40 bytes, matching. A giver's name: the three merchants (0x1A-0x1C), else the officer's. */
static char *func_0039D950(int o)
{
    if ((u32)(o - 0x1A) < 3)
        return func_00372E30(o - 0x1A);
    return func_002F2890(func_0039D930(o));
}

/* 0x0039D990, 0x40 bytes, matching. The same with the officer's other name (0x002F2970). */
char *func_0039D990(int o)
{
    if ((u32)(o - 0x1A) < 3)
        return func_00372E30(o - 0x1A);
    return func_002F2970(func_0039D930(o));
}

/* The Empire screen texts (0x0043C120, PS2 addresses of strings). */
#ifdef SW2E_PC
#define MENU_TEXT(k) ((const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043C120 + (k) * 4)))
#else
extern u32 g_0043C120[];
#define MENU_TEXT(k) ((const char *)g_0043C120[k])
#endif

/* Item names by sub-entry (0x0042DC10, PS2 addresses). */
#ifdef SW2E_PC
#define ITEM_TEXT(k) (*(int *)PS2_PTR(0x0042DC10 + (k) * 4))
#else
extern int g_0042DC10[];
#define ITEM_TEXT(k) (g_0042DC10[k])
#endif

/* 0x0039DB70, 0x3B8 bytes, matching. Draws the memory card file list (menu st[0x1AB]: +4 mode, +8 chosen
 * sub-entry, +0x1C cursor, +0x1E top): 10 rows from the top (func_0039D9D0 with the row's text
 * func_0039D950), the scroll bar (func_001A3460), and its help line. Mode 0 places the rows
 * from the layout 0xC slots (func_003DC180) and highlights only when no window is open
 * (func_003DC2D0); mode 1 also lists the chosen file's sub-entries (func_0039C9E0 of them,
 * texts table 0x42DC10) and the file's description (func_002CFF50). */
void func_0039DB70(void)
{
    u8 *m = (u8 *)MENU2();
    short sel = *(short *)(m + 0x1C);
    int mode = *(int *)(m + 4);
    int chosen = *(int *)(m + 8);
    short top = *(short *)(m + 0x1E);
    short cur = func_0039C9A0(sel);
    int text;
    int slot[8];
    int i;
    int x;      /* mode 0: the row's left edge; mode 1: the row counter */
    int y2;
    int v;
    int y;
    int k;      /* mode 1: whether a row is highlighted, then the sub-entry counter */
    int row;
    int v2;
    int n;
    int hi;

    switch (mode) {
    case 0:
        for (i = 0, y = 0x54, row = top; i < 10; i++, y += 0x18, row++) {
            func_003DC180(0xC, i, slot);
            x = slot[0];
            v = func_0039C9A0(row);
            hi = (func_003DC2D0(0xC) != 0) ^ 1;
            if (hi)
                hi = cur == v;
            func_0039D9D0(x, y, 0, 0x8E, 0x16, 10, 3, 0x10, 6, 0x80, 1,
                          (int)PS2_ADDR(func_0039D950(v)), hi, 0);
        }
        if (func_003DC2D0(0xC) == 0)
            func_001A3460(0x90, 0x54, 0, 0x10, 0xEE, 0x80, 0x1E, 10, top, 1);
        text = 0x122;
        break;
    case 1: {
        for (x = 0, y = 0x54, row = top; x < 10; x++, y += 0x18, row++) {
            v = func_0039C9A0(row);
            k = cur == v;

            func_0039D9D0(8, y, 0, 0x8E, 0x16, 10, 3, 0x10, 6, 0x80, 1,
                          (int)PS2_ADDR(func_0039D950(v)), k, 1);
        }
        func_001A3460(0x90, 0x54, 0, 0x10, 0xEE, 0x80, 0x1E, 10, top, 1);
        n = func_0039C9E0();
        if (n > 0) {
            func_002C7310(0x9E, 0x54, 0, 0x82, n * 0x1A + 0xE, 0x80, 1);
            k = 0;
            if (0 < n) {
                y2 = 0x5D;
                do {
                    v2 = func_0039C960(cur, k);

                    func_0039D9D0(0xA6, y2, 0, 0x76, 0x18, 6, 3, 0x10, 6, 0x80, 1,
                                  ITEM_TEXT(v2), chosen == k, 0);
                    y2 += 0x1A;
                } while (++k < n);
            }
        }
        {
            u8 *desc = func_00328B30(func_0039C960(cur, chosen));
            u8 *a = (u8 *)func_0030D7D0();
            u8 *b = (u8 *)func_0030D7F0();

            func_002CFF50((int)PS2_ADDR(a), (int)PS2_ADDR(b), 0x124, 0x54, 0xDC, 200, 1, desc,
                          0, 0, 1);
        }
        text = n == 1 ? 0x10F : 0x14A;
        break;
    }
#ifdef SW2E_PC
    default:
        /* the original then shows the text its caller left in s0 (no defined value) */
        return;
#endif
    }
    func_001A7DC0(MENU_TEXT(text), 0x80, 1);
}

/* 0x0039D590, 0x30 bytes, matching. */
void func_0039D590(void)
{
    func_00388710();
    func_001A7DC0((const char *)(g_0043C5A8), 0x80, 1);
}

/* 0x0039D5C0, 0x1C bytes, matching. */
void func_0039D5C0(void)
{
    func_00373B60();
}

/* 0x0039D5E0, 0x24 bytes, matching. */
void func_0039D5E0(void)
{
    func_0032D3C0(PS2_ADDR(func_0030D7D0()));
}

/* 0x0039D610, 0x94 bytes, matching. Draws force `f`'s three values. */
void func_0039D610(u8 *a, int f, int c)
{
    int v[8], j;

    for (j = 0; j < 3; j++) {
        v[j] = func_002F9390(f, j);
        v[j + 3] = 0;
    }
    func_0037ED80(PS2_ADDR(a), 0x40, 0x50, f, v, 0, c);
}

/* 0x0039D6B0, 0x84 bytes, matching. */
void func_0039D6B0(int f)
{
    int v[8], j;

    for (j = 0; j < 3; j++) {
        v[j] = func_002F9390(f, j);
        v[j + 3] = 0;
    }
    func_0037ED80(PS2_ADDR(func_0030D7D0()), 0x40, 0x50, f, v, 0, 0);
}

/* 0x0039D740, 0x28 bytes, matching. */
void func_0039D740(void)
{
    func_0039D6B0(MENU2()[2]);
}

/* ---- The officer list by group (FC2C0()[0x1A5]: 12 groups of up to 10 officers from +0,
 * counts at +0x1E0, the counts' flags at +0x1FC, group +0x210, line +0x214, the group chosen
 * +0x218, its step +0x220) and a voice player (parts of 0x003E74B0-0x003E7C08). ---- */

extern u8 g_007BFB3D[];

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} MenuBits8;
#define MBIT(lv, n) (((MenuBits8 *)&(lv))->f##n)
extern float g_007BFB38[];
extern int g_0041D680[], g_0041D710[], g_0041D740[];
extern u16 g_0050074E;

#define PAD1_REPEAT() ((unsigned short)(pad1_ready() ? g_00500700[0].held : 0))
#define MENU5() ((u8 *)PS2_PTR(func_002FC2C0()[0x1A5]))

void func_00388200(int a, int k);
int func_00388DA0(void);
void func_0011ED38(void *p, int v, int n);

/* 0x003E74B0, 0x118 bytes, matching. Plays the current line's voice. */
void func_003E74B0(void)
{
    u8 *p = func_00391250();
    int s = -1, i = *(int *)(p + 0x94);
    int v = g_0041D680[i] * 0x100, j = *(short *)(p + 0x14C) + *(short *)(p + 0x14E);

    switch (*(int *)(p + 0xC)) {
    case 0:
        func_0023AA40();
        func_0023AC40();
        func_0023AD10(v + g_0041D710[j], 0, 0x2CDC, 0x2CDC, 0x1000);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        s = ((short *)(p + 0xF0))[j] + g_0041D740[i];
        break;
    }
    if (s != -1) {
        func_0023AC40();
        func_0023AB00(s, 1);
        func_0023A180(s, 0, 0);
    }
}

/* 0x003E75D0, 0x2C bytes, matching. */
void func_003E75D0(int v)
{
    *(int *)(MENU5() + 0x220) = v;
}

/* 0x003E7600, 0xB4 bytes, matching. Opens the group list on group `k` (or the next one with
 * officers). */
void func_003E7600(int k)
{
    u8 *m = MENU5();
    u32 t[4];
    int r = k, i;

    t[0] = *(int *)(m + 0x1FC) > 0;
    t[1] = *(int *)(m + 0x200) > 0;
    t[2] = *(int *)(m + 0x204) > 0;
    t[3] = *(int *)(m + 0x208) > 0;
    for (i = k; i < 4; i++) {
        if (!t[i])
            continue;
        r = i;
        break;
    }
    func_00388200(2, r);
    func_003882C0((int *)(t));
}

/* 0x003E76C0, 0xA8 bytes, matching. The group list's frame; whether it closed. */
int func_003E76C0(void)
{
    u8 *m = MENU5();
    int r = 0, v;

    if (!MBIT(g_007BFB3D[0], 0))
        return 0;
    v = func_00388DA0();
    if (v == 1) {
        int s = func_00389090();

        *(int *)(m + 0x214) = 0;
        *(int *)(m + 0x210) = s + 7;
        *(int *)(m + 0x218) = s + 7;
        *(int *)(m + 0x21C) = -1;
        func_003E75D0(1);
    } else if (v == 0) {
        func_003E75D0(9);
        r = 1;
    }
    return r;
}

/* 0x003E7770, 0x23C bytes, matching. The officer list's frame (up/down, wrapping with the pad). */
void func_003E7770(void)
{
    u8 *m = MENU5();
    int n = ((int *)(m + 0x1E0))[*(int *)(m + 0x210)];
    int a = PAD1_PRESSED(), b = PAD1_REPEAT();

#define LINE (*(int *)(m + 0x214))
    if ((a & 0x10) != 0) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_003E7600(*(int *)(m + 0x218) - 7);
        LINE = *(int *)(m + 0x210);
        *(int *)(m + 0x218) = -1;
        func_003E75D0(0);
    } else if ((a & 0x4000) != 0) {
        if (n > 1) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (LINE == n - 1)
                LINE = 0;
            else
                LINE = LINE + 1;
        }
    } else if ((a & 0x1000) != 0) {
        if (n > 1) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (LINE == 0)
                LINE = n - 1;
            else
                LINE = LINE - 1;
        }
    } else if ((b & 0x4000) != 0) {
        if (LINE < n - 1) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            LINE++;
        }
    } else if ((b & 0x1000) != 0 && LINE > 0) {
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        LINE--;
    }
#undef LINE
}

/* 0x003E79B0, 0x8 bytes, matching. */
void func_003E79B0(void)
{
}

/* 0x003E79C0, 0x23C bytes, matching. Sorts the officers into the 12 groups (100: none). */
#pragma push
#pragma opt_unroll_loops on
#define CNT(c) (*(int *)(m + 0x1E0 + (c) * 4))
void func_003E79C0(void)
{
    int o, c, j;
    u8 *m = MENU5();

    func_0011ED38(m + 0x1E0, 0, 0x30);
    for (o = 0; o < 100; o++) {
        if (o != 0x13 && func_003A01A0(o) != 0 && (c = func_00313CB0(o)) < 0xC) {
            *(int *)(m + c * 0x28 + CNT(c) * 4) = o;
            CNT(c)++;
        }
    }
    for (c = 0; c < 0xC; c++) {
        for (j = CNT(c); j < 10; j++)
            *(int *)(m + c * 0x28 + j * 4) = 100;
    }
    func_003E7600(0);
    func_003E75D0(0);
    MBIT(g_007BFB3D[0], 0) = 0;
    g_007BFB38[0] = 1.0f;
}
#undef CNT
#pragma pop

/* 0x003E7C00, 0x8 bytes, matching. */
void func_003E7C00(void)
{
}

void func_0039DB70(void);

/* 0x0039E380, 0xE4 bytes, matching. The item menu's drawing by its step. */
void func_0039E380(void)
{
    switch (ITEM_STEP) {
    case 0: func_0039D590(); break;
    case 1: func_0039D770(); break;
    case 2: func_0039D820(); break;
    case 3: func_0039D8D0(); break;
    case 4: func_0039DB70(); break;
    case 6: func_0039DF30(); break;
    case 7: func_0039E020(); break;
    case 8: func_0039E170(); break;
    case 9: func_0039E250(); break;
    case 5: func_0039E2F0(); break;
    }
}

/* 0x0039E470, 0x1C bytes, matching. */
void func_0039E470(void)
{
    func_0039E380();
}

/* 0x0039E500, 0xE8 bytes, matching. Report page 7 (the item menu, step 0 0x0039E490); 5. */
int func_0039E500(void)
{
    switch (ITEM_STEP) {
    case 0: func_0039E490(); break;
    case 1: func_0039C780(); break;
    case 2: func_0039C820(); break;
    case 3: func_0039C8C0(); break;
    case 4: func_0039CA60(); break;
    case 6: func_0039D080(); break;
    case 7: func_0039CE50(); break;
    case 8: func_0039D060(); break;
    case 9: func_0039D130(); break;
    case 5: func_0039D260(); break;
    }
    return 5;
}

