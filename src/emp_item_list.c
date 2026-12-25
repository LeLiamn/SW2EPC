/*
 * emp_item_list.c - an Empire screen list of item kinds (tabs) with a pick window: drawing and
 * pad control (0x003EE4E0, 0x003EEAE0) and its two helpers 0x003EE460, 0x003EE4A0.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_ITEM_LIST_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int pad_0;
    int mode;                /* +0x04 0 the tabs, 1 the pick window */
    int row;                 /* +0x08 the picked row, -1 none */
    int pad_c[4];
    short kind;              /* +0x1C the current kind */
    short first;             /* +0x1E the first kind shown in the tab column */
} ItemList;

/* Screen state block (func_002FC2C0()[0x1AB]): +4 mode (0 tabs, 1 pick window), +8 picked row
 * (-1 none), +0x1C current kind, +0x1E first kind shown in the tab column. */
#define LIST_STATE() ((u8 *)PS2_PTR((u32)func_002FC2C0()[0x1AB]))

/* Item ids: 0x1E kinds x 4 rows. */
extern int g_007BFBE0[][4];
#define KIND_ENTRY(kind, row) g_007BFBE0[kind][row]

extern int g_007BFB60[];                     /* entries of each kind */

/* 0x003EE460, 0x38 bytes, matching. The kind shown at place `v` of the tab column. */
static int func_003EE460(int v)
{
    if (v == 0x1A)
        v = 0x1D;
    else if (v >= 0x1b && v < 0x1E)
        v--;
    return v;
}

/* 0x003EE4A0, 0x3C bytes, matching. */
int func_003EE4A0(void)
{
    u8 *m = (u8 *)PS2_PTR(func_002FC2C0()[0x1AB]);

    return g_007BFB60[func_003EE460(*(short *)(m + 0x1C))];
}

/* 0x003EE4E0, 0x358 bytes, matching. Draws the list screen: in mode 1 the pick window with one row per entry
 * of the current kind (the picked row highlighted) and the entry's item panel, then the column of
 * 10 kind tabs from +0x1E (current kind highlighted, x slides with the open animation) and the
 * scroll mark when bit 0 of 0x7BFDCD is set. */
extern int g_0042DC10[];                     /* item names (PS2 addresses) */
extern short g_007BFDC0[], g_007BFDC2[], g_007BFDC4[];   /* the tabs' x, y, slide width */
extern signed char g_007BFDCD[];
extern u32 g_007BFDD0[];                     /* the open animation */
typedef struct { signed char on : 1; } ScrollMark;
void func_003EE4E0(void)
{
    ItemList *l = (ItemList *)LIST_STATE();
    int mode = l->mode;
    int row = l->row;
    short first = l->first;
    short kind = func_003EE460(l->kind);
    int window = 0;
    int i;
    int y;
    int step;
    int dy;
    int tab;
    int k;
    int j;
    int on;
    int e;
    int x;

    switch (mode) {
    default:
        return;
    case 1: {
        int n;
        u8 *item;
        int id;
        void *a;

        n = func_003EE4A0();
        if (n > 0) {
            func_002C7310(0x9E, 0x54, 0, 0x82, n * 0x1A + 0xE, 0x80, 1);
            for (i = 0; i < n; i++) {
                y = i * 0x1A + 0x5D;
                e = func_003EE420(kind, KIND_ENTRY(kind, i));
                func_0039D9D0(0xA6, y, 0, 0x76, 0x18, 6, 3, 0x10, 6, 0x80, 1, g_0042DC10[e], row == i, 0);
            }
        }
        id = func_003EE420(kind, KIND_ENTRY(kind, row));
        item = func_00328B30(id);
        a = func_0030D7D0();
        func_002CFF90(PS2_ADDR(a), PS2_ADDR(func_0030D7F0()), 0x124, 0x54, 0xDC, 200, 1, item, 0, 0, 1, id);
        window = 1;
        break;
    }
    case 0:
        break;
    }
    for (j = 0, step = 0, dy = 0, k = first; j < 10; j++, step += 2, dy += 0x18, k++) {
        x = g_007BFDC0[0] - g_007BFDC4[0] * (step - (((u8 *)PS2_PTR(g_007BFDD0[0]))[0x13] - 10)) / 10;
        x = x > 8 ? 8 : x;
        y = g_007BFDC2[0] + dy;
        tab = func_003EE460(k);
        on = kind == tab;
        tab = PS2_ADDR(func_0039D990(tab));
        func_0039D9D0(x, y, 0, 0x8E, 0x16, 10, 3, 0x10, 6, 0x80, 1, tab, on, window);
    }
    if (((ScrollMark *)g_007BFDCD)->on)
        func_001A3460(0x90, 0x54, 0, 0x10, 0xEE, 0x80, 0x1E, 10, first, 1);
}

/* 0x003EEAE0, 0x2F0 bytes, matching. Pad control of the pick window: triangle (0x10) closes it (mode 0,
 * row -1); up / down pressed (0x1000 / 0x4000) move the row with wrap-around, held (the repeat
 * word) they move it without wrap. Nothing moves with a single entry. */
extern u8 g_00500764[], g_00500765[];        /* pad 1: plugged in, ready */
extern u16 g_0050074C[], g_0050074E[];       /* pad 1: pressed, repeat */
#define LIST_PAD_READY() ((g_00500764[0] & 1) ? (g_00500765[0] & 1) == 1 : 0)
/* One row up; from the first one to the last when up was just pressed. */
static inline void list_row_up(ItemList *l, int pressed, int n)
{
    if (l->row == 0) {
        if (pressed & 0x1000) {
            l->row = n - 1;
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else {
        l->row = l->row - 1;
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
}
/* One row down; from the last one to the first when down was just pressed. */
static inline void list_row_down(ItemList *l, int pressed, int n)
{
    if (l->row == n - 1) {
        if (pressed & 0x4000) {
            l->row = 0;
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else {
        l->row = l->row + 1;
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
}
void func_003EEAE0(void)
{
    ItemList *l = (ItemList *)LIST_STATE();
    int pressed = (u16)(LIST_PAD_READY() ? g_0050074C[0] : 0);
    int repeat = (u16)(LIST_PAD_READY() ? g_0050074E[0] : 0);
    int n = func_003EE4A0();

    if (pressed & 0x10) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        l->row = -1;
        l->mode = 0;
    } else if (pressed & 0x1000) {
        if (n != 1)
            list_row_up(l, pressed, n);
    } else if (pressed & 0x4000) {
        if (n != 1)
            list_row_down(l, pressed, n);
    } else if (repeat & 0x1000) {
        if (n != 1 && l->row > 0)
            list_row_up(l, pressed, n);
    } else if (repeat & 0x4000) {
        if (n != 1 && l->row < n - 1)
            list_row_down(l, pressed, n);
    }
}
