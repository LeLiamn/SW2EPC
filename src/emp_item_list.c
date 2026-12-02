/*
 * emp_item_list.c - an Empire screen list of item kinds (tabs) with a pick window: drawing and
 * pad control (0x003EE4E0, 0x003EEAE0; helpers 0x003EE420-0x003EE4A0 are in officer_sort.c).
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

/* Screen state block (func_002FC2C0()[0x1AB]): +4 mode (0 tabs, 1 pick window), +8 picked row
 * (-1 none), +0x1C current kind, +0x1E first kind shown in the tab column. */
#define LIST_STATE() ((u8 *)PS2_PTR((u32)func_002FC2C0()[0x1AB]))

/* Entries per kind: 0x1E kinds x 4 ids (g_007BFBE0[kind][row]). */
#define KIND_ENTRY(kind, row) (*(int *)PS2_PTR(0x007BFBE0 + (kind) * 0x10 + (row) * 4))

/* 0x003EE4E0, 0x358 bytes. Draws the list screen: in mode 1 the pick window with one row per entry
 * of the current kind (the picked row highlighted) and the entry's item panel, then the column of
 * 10 kind tabs from +0x1E (current kind highlighted, x slides with the open animation) and the
 * scroll mark when bit 0 of 0x7BFDCD is set. */
void func_003EE4E0(void)
{
    u8 *st = LIST_STATE();
    int picked = *(int *)(st + 8);
    short first = *(short *)(st + 0x1E);
    short kind = (short)func_003EE460(*(short *)(st + 0x1C));
    int mode = *(int *)(st + 4);   /* a1 kept across func_003EE460 (it does not touch a1) */
    int window = 0;
    int i;

    if (mode != 0) {
        int n, id;
        u8 *item;
        void *a, *b;

        if (mode != 1)
            return;
        n = func_003EE4A0();
        if (n > 0) {
            int y = 0x5D;

            func_002C7310(0x9E, 0x54, 0, 0x82, n * 0x1A + 0xE, 0x80, 1);
            for (i = 0; i < n; i++) {
                id = func_003EE420(kind, KIND_ENTRY(kind, i));
                func_0039D9D0(0xA6, y, 0, 0x76, 0x18, 6, 3, 0x10, 6, 0x80, 1,
                              *(int *)PS2_PTR(0x0042DC10 + id * 4), picked == i, 0);
                y += 0x1A;
            }
        }
        id = func_003EE420(kind, KIND_ENTRY(kind, picked));
        item = func_00328B30(id);
        a = func_0030D7D0();
        b = func_0030D7F0();
        func_002CFF90(PS2_ADDR(a), PS2_ADDR(b), 0x124, 0x54, 0xDC, 200, 1, item, 0, 0, 1, id);
        window = 1;
    }

    {
        int k = first;
        int step = 0;
        int dy = 0;

        for (i = 0; i < 10; i++) {
            short x0 = *(short *)PS2_PTR(0x007BFDC0);
            short y0 = *(short *)PS2_PTR(0x007BFDC2);
            short dx = *(short *)PS2_PTR(0x007BFDC4);
            u8 *anim = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x007BFDD0));
            int x = x0 - (dx * (step - (anim[0x13] - 10))) / 10;
            int tab;

            if (x > 8)
                x = 8;
            tab = func_003EE460(k);
            func_0039D9D0(x, y0 + dy, 0, 0x8E, 0x16, 10, 3, 0x10, 6, 0x80, 1,
                          PS2_ADDR(func_0039D990(tab)), kind == tab, window);
            step += 2;
            dy += 0x18;
            k++;
        }
    }

    if (*(u8 *)PS2_PTR(0x007BFDCD) & 1)
        func_001A3460(0x90, 0x54, 0, 0x10, 0xEE, 0x80, 0x1E, 10, first, 1);
}

/* 0x003EEAE0, 0x2F0 bytes. Pad control of the pick window: triangle (0x10) closes it (mode 0,
 * row -1); held up/down (0x1000/0x4000) move the row with wrap-around, repeat up/down
 * (second word, 0x1000/0x4000) move it without wrap. Nothing moves with a single entry. */
void func_003EEAE0(void)
{
    u8 *st = LIST_STATE();
    u8 *pad = (u8 *)PS2_PTR(0x00500700);
    int ready = (pad[0x64] & 1) != 0 && (pad[0x65] & 1) == 1;
    u16 pressed = ready ? *(u16 *)(pad + 0x4C) : 0;
    u16 repeat = ready ? *(u16 *)(pad + 0x4E) : 0;
    int n = func_003EE4A0();
    int row;

    if (pressed & 0x10) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(int *)(st + 8) = -1;
        *(int *)(st + 4) = 0;
        return;
    }
    if (pressed & 0x1000) {
        if (n == 1)
            return;
        row = *(int *)(st + 8);
        *(int *)(st + 8) = row == 0 ? n - 1 : row - 1;
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        return;
    }
    if (pressed & 0x4000) {
        if (n == 1)
            return;
        row = *(int *)(st + 8);
        *(int *)(st + 8) = row == n - 1 ? 0 : row + 1;
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        return;
    }
    if (repeat & 0x1000) {
        if (n == 1)
            return;
        row = *(int *)(st + 8);
        if (row > 0) {
            *(int *)(st + 8) = row - 1;
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if (repeat & 0x4000) {
        if (n == 1)
            return;
        row = *(int *)(st + 8);
        if (row < n - 1) {
            *(int *)(st + 8) = row + 1;
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    }
}
