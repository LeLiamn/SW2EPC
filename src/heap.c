/*
 * heap.c - the memory allocator (original source file unknown; it follows main, 0x00102A80-
 * 0x00103090).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * One memory area (from 0x007C1000, after the BSS, to 0x01FFF000) is shared by two heaps: heap 0
 * allocates from its start upwards, heap 1 from its end downwards (g_005004D8 picks the one in
 * use; the game uses heap 1). Every block has a 16-byte header (its neighbours, its data, its
 * size); a free block has no data. Allocation is first fit from a cursor; freeing merges a block
 * with free neighbours. The state can be saved (func_00102B80), e.g. before a scene.
 */

#define SW2E_FILE_HEAP_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned int u32;

/* A block's header (16 bytes). The links are PS2 addresses (docs/port.md). */
typedef struct Block {
    ps2ptr prev;             /* Block */
    ps2ptr next;             /* Block */
    ps2ptr data;             /* 0 = free */
    u32 size;                /* with the header */
} Block;

/* A heap (0x14 bytes); every field is the PS2 address of a Block. */
typedef struct {
    ps2ptr first;
    ps2ptr cursor;           /* where the next search starts */
    ps2ptr last;             /* the farthest block used */
    ps2ptr saved_cursor;
    ps2ptr saved_last;
} Heap;

#define BLK(a) ((Block *)PS2_PTR(a))   /* the block at PS2 address a */

#ifdef SW2E_PC
void sw2e_heap_miss(unsigned int data, int which, void *caller);   /* (port) reports a bad free */
void sw2e_heap_freed(unsigned int data, void *caller);              /* (port) keeps the frees */
#endif

extern struct {
    Heap heap[2];            /* 0x005004A0, 0x005004B4 */
    u32 size;                /* 0x005004C8 the area */
    u32 free;                /* 0x005004CC bytes free */
    u32 saved_size;
    u32 saved_free;
    int which;               /* 0x005004D8 0 upwards, 1 downwards */
} g_005004A0;

extern int g_0045D200;                    /* (small data) 1 once set up */
extern u8 g_007C0000[];                   /* the end of the program's data (bss) */

void *func_0011DFB0(u32 size);
void func_0011E008(void *data);
int func_00103000(u32 which);

/* 0x00102A80, 0x58 bytes, matching. The heap in use (a bad choice is reset to heap 1). */
Heap *func_00102A80(void)
{
    if (g_005004A0.which == 0)
        return &g_005004A0.heap[0];
    if (g_005004A0.which == 1)
        return &g_005004A0.heap[1];
    func_00103000(1);
    return func_00102A80();
}

/* 0x00102AE0, 0x7C bytes, matching. Sets the area up: one free block at each end, both of all the free
 * space. */
void func_00102AE0(u8 *base, u32 size)
{
    Block *start = (Block *)base;
    Block *end;
    Heap *h;
    u32 free;

    g_005004A0.heap[0].first = PS2_ADDR(start);
    h = &g_005004A0.heap[1];
    end = (Block *)(base + ((size - 0x10) & ~0xF));
    free = size & 0xF;
    free = size - 0x20 - free;
    end->prev = 0;
    start->prev = 0;
    end->next = 0;
    start->next = 0;
    end->data = 0;
    start->data = 0;
    end->size = free;
    start->size = free;
    g_005004A0.heap[0].last = PS2_ADDR(start);
    g_005004A0.heap[0].cursor = PS2_ADDR(start);
    g_005004A0.size = size;
    g_005004A0.free = free;
    h->last = PS2_ADDR(end);
    h->cursor = PS2_ADDR(end);
    h->first = PS2_ADDR(end);
}

/* 0x00102B60, 0x14 bytes, matching. */
void func_00102B60(Heap *h)
{
    h->saved_cursor = h->cursor;
    h->saved_last = h->last;
}

/* 0x00102B80, 0x4C bytes, matching. Saves both heaps' state. */
void func_00102B80(void)
{
    func_00102B60(&g_005004A0.heap[0]);
    func_00102B60(&g_005004A0.heap[1]);
    g_005004A0.saved_size = g_005004A0.size;
    g_005004A0.saved_free = g_005004A0.free;
}

/* 0x00102BD0, 0x15C bytes. Finds a free block of at least *need bytes from the cursor and takes
 * it (splitting off the rest: after it in heap 0, before it in heap 1). The block, or 0. */
Block *func_00102BD0(u32 *need)
{
    Heap *h = func_00102A80();
    Block *b = BLK(h->cursor);
    Block *n;
    u32 size;
    u32 want;

    do {
        if (b->data == 0) {
            size = b->size;
            want = *need;
            if (want < size) {
                /* 32-bit addresses: the rest is after the block in heap 0, before it in heap 1 */
                n = BLK(g_005004A0.which == 0 ? PS2_ADDR(b) + want : PS2_ADDR(b) - want);
                n->size = size - want;
                n->prev = PS2_ADDR(b);
                n->next = b->next;
                n->data = 0;
                if (n->next != 0)
                    BLK(n->next)->prev = PS2_ADDR(n);
                b->size = *need;
                b->next = PS2_ADDR(n);
                b->data = g_005004A0.which == 0 ? PS2_ADDR(b) + sizeof(Block) : PS2_ADDR(n) + sizeof(Block);
                if (h->cursor == PS2_ADDR(b))
                    h->cursor = PS2_ADDR(n);
                goto found;
            }
            if (want == size) {
                b->size = want;
                n = BLK(b->next);
                b->data = g_005004A0.which == 0 ? PS2_ADDR(b) + sizeof(Block) : PS2_ADDR(n) + sizeof(Block);
                for (;;) {
                    if (n->data == 0)
                        break;
                    n = BLK(n->next);
                }
                h->cursor = PS2_ADDR(n);
                goto found;
            }
        }
        b = BLK(b->next);
    } while (b != 0);
    return 0;
found:
    size = h->last;
    if (g_005004A0.which == 0 ? size < PS2_ADDR(n) : PS2_ADDR(n) < size)
        h->last = PS2_ADDR(n);
    return b;
}

/* 0x00102D30, 0x80 bytes, matching. Allocates `size` bytes (16-aligned). */
u8 *func_00102D30(u32 size)
{
    Block *b;

    if (size == 0)
        return 0;
    size = (size + 0x2F) & ~0xF;
    if (g_005004A0.free < size)
        return 0;
    b = func_00102BD0(&size);
    if (b == 0)
        return 0;
    g_005004A0.free -= size;
    return (u8 *)PS2_PTR(b->data);
}

/* 0x00102DB0, 0xB4 bytes, matching. Allocates `size` bytes aligned to `align`. */
u8 *func_00102DB0(int align, u32 size)
{
    Block *b;
    u32 pad;
    u32 data;

    if (size == 0)
        return 0;
    size = (size + (align - 1) + 0x2F) & ~0xF;
    if (g_005004A0.free < size)
        return 0;
    b = func_00102BD0(&size);
    if (b == 0)
        return 0;
    g_005004A0.free -= size;
    data = b->data;
    pad = data % align;
    if (pad != 0)
        pad = align - pad;
    data += pad;
    b->data = data;
    return (u8 *)PS2_PTR(data);
}

/* 0x00102E70, 0x50 bytes, matching. Merges a block with its next one when that one is free. */
static void func_00102E70(Heap *h, Block *b)
{
    Block *n = BLK(b->next);

    if (n != 0 && n->data == 0) {
        b->size += n->size;
        n->size = 0;
        n->prev = 0;
        b->next = n->next;
        if (b->next != 0)
            BLK(b->next)->prev = PS2_ADDR(b);
        else
            h->last = PS2_ADDR(b);
    }
}

/* 0x00102EC0, 0xF4 bytes, matching. Frees a block by its data (searched back from the last block), merges
 * it with its free neighbours and moves the cursor back to it. */
void func_00102EC0(u8 *data)
{
    Heap *h;
    Block *b, *p;
    u32 cur;

    if (data == 0)
        return;
    h = func_00102A80();
#ifdef SW2E_PC
    /* The original walks back until it finds the block (it always does there); the PC checks
     * that it is in this heap and reports it otherwise. */
    for (b = BLK(BLK(h->last)->prev); b != 0 && PS2_ADDR(data) != b->data; b = BLK(b->prev))
        ;
    if (b == 0) {
        sw2e_heap_miss(PS2_ADDR(data), g_005004A0.which, __builtin_return_address(0));
        return;
    }
    sw2e_heap_freed(PS2_ADDR(data), __builtin_return_address(0));
    b->data = 0;
#else
    b = BLK(BLK(h->last)->prev);
    for (;;) {
        if (PS2_ADDR(data) == b->data) {
            b->data = 0;
            break;
        }
        b = BLK(b->prev);
    }
#endif
    if (BLK(h->last)->prev == PS2_ADDR(b))
        h->last = PS2_ADDR(b);
    g_005004A0.free += b->size;
    p = BLK(b->prev);
    if (p != 0 && p->data == 0) {
        p->size += b->size;
        b = BLK(b->next);
        p->next = PS2_ADDR(b);
        if (b != 0)
            b->prev = PS2_ADDR(p);
        else
            h->last = PS2_ADDR(p);
        b = p;
    }
    func_00102E70(h, b);
    cur = h->cursor;
    if (g_005004A0.which == 0 ? PS2_ADDR(b) < cur : cur < PS2_ADDR(b))
        h->cursor = PS2_ADDR(b);
}

/* 0x00102FC0, 0x40 bytes, matching. The end of the area: the top of the memory (the C library's heap is
 * touched once, func_0011DFB0 / func_0011E008). */
u8 *func_00102FC0(void)
{
    u32 size = 0x2000000 - (PS2_ADDR(g_007C0000) + 0x1000);

    func_0011E008(func_0011DFB0(size - 0x10));
    return (u8 *)PS2_PTR(0x1FFF000);
}

/* 0x00103000, 0x20 bytes, matching. Picks the heap in use (0 or 1); the previous choice. */
int func_00103000(u32 which)
{
    int old = g_005004A0.which;

    if (which < 2)
        g_005004A0.which = which;
    return old;
}

/* 0x00103020, 0x3C bytes. Sets the area up from 0x007C1000, heap 1 in use. */
void func_00103020(void)
{
    u8 *end;
    u32 start;

    func_00103000(1);
    end = func_00102FC0();
    start = PS2_ADDR(g_007C0000) + 0x1000;
    func_00102AE0((u8 *)PS2_PTR(start), PS2_ADDR(end) - start);
}

/* 0x00103060, 0x2C bytes, matching. The same, once. */
void func_00103060(void)
{
    if (g_0045D200 == 0) {
        g_0045D200 = 1;
        func_00103020();
    }
}
