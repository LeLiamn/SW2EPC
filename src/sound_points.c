/*
 * sound_points.c - sounds placed in the battlefield (parts of 0x002A5A60-0x002A69C4): the
 * channels 0xF3-0x106 of the sound records (0x70 bytes at 0x007732B0), each following a point
 * (its address at record +0x190, or a copy in the 16-byte slots at 0x0077BF00). Original file
 * name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_SOUND_POINTS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u32 g_7000015C;                   /* (scratchpad) the random seed */

#define RAND16() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)
#define SOUND_REC(h) ((u8 *)PS2_PTR(0x007732B0) + (h) * 0x70)
#define POINT_SOUNDS (*(int *)PS2_PTR(0x0077BEF0))   /* point channels in use */

/* 0x00114470, 0x14 bytes (sound library). Sets a voice's distance curve: +0x20 near, +0x24
 * far, +0x40 / +0x44. */
void func_00114470(u8 *v, float near, float far, float a, float b)
{
    *(float *)(v + 0x20) = near;
    *(float *)(v + 0x24) = far;
    *(float *)(v + 0x40) = a;
    *(float *)(v + 0x44) = b;
}

void func_002A5B10(u32 h);

/* 0x002A5A60, 0xB0 bytes. Sets channel h's distance curve (near, far, a, b), level `vol` and a
 * random pitch offset (-50..49). */
void func_002A5A60(u32 h, float a, float near, float far, float b, float vol)
{
    if (h < 0x107) {
        u8 *r = SOUND_REC(h);

        *(int *)(r + 0x198) = RAND16() % 100 - 0x32;
        *(u32 *)(r + 0x1A0) = 0;
        *(u32 *)(r + 0x19C) = 0;
        *(u32 *)(r + 0x1A4) = 0xFF;
        func_00114470(r + 0x140, near, far, a, b);
        *(float *)(r + 0x168) = vol;
    }
}

/* 0x002A5B10, 0xCC bytes. Frees point channel h (0xF3-0x106): curve back to the default, its
 * point cleared, one channel fewer in use. */
void func_002A5B10(u32 h)
{
    if (h >= 0xF3 && h < 0x107) {
        u8 *r;

        func_002A5A60(h, 100.0f, 600.0f, 3000.0f, 3600.0f, 1.0f);
        r = SOUND_REC(h);
        if (*(u32 *)(r + 0x190) != 0) {
            *(u32 *)(r + 0x190) = 0;
            if (POINT_SOUNDS > 0)
                POINT_SOUNDS--;
        }
    }
}

/* 0x002A6910, 0xB4 bytes. Plays sound `id` on a free point channel at `pos` (followed when
 * `follow`, else a copy of it); the channel, or 0x107 for none. */
u32 func_002A6910(u32 id, int follow, u8 *pos)
{
    u32 h = func_002A5C40(PS2_ADDR(pos));

    if (h == 0x107)
        return 0x107;
    if (follow == 0) {
        u8 *slot = (u8 *)PS2_PTR(0x0077BF00) + (h - 0xF3) * 0x10;

        *(u32 *)slot = *(u32 *)pos;
        *(u32 *)(slot + 4) = *(u32 *)(pos + 4);
        *(u32 *)(slot + 8) = *(u32 *)(pos + 8);
        *(u32 *)(slot + 0xC) = *(u32 *)(pos + 0xC);
        *(u32 *)(SOUND_REC(h) + 0x190) = PS2_ADDR(slot);
    }
    if (func_002A6550(h, id, 1) != 0)
        return h;
    func_002A5B10(h);
    return 0x107;
}

/* 0x002A62B0, 0x20 bytes. Sets listener `k`'s point (an address; 0xA0-byte records at
 * 0x00773340). */
void func_002A62B0(int k, u32 pos)
{
    *(u32 *)((u8 *)PS2_PTR(0x00773340) + k * 0xA0) = pos;
}

/* 0x002A5FD0, 0x6C bytes. Makes channel `h` (below 0x8F, a unit's voice) follow point `pos` (an
 * address), with the unit voices' distance curve. */
void func_002A5FD0(u32 h, u32 pos)
{
    if (h < 0x8F) {
        *(u32 *)(SOUND_REC(h) + 0x190) = pos;
        *(u32 *)(SOUND_REC(h) + 0x194) = 0;
        func_002A5A60(h, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
    }
}
