/*
 * ground.c - the ground height under a battlefield position (0x002E38D0-0x002E3B4C). Original
 * file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_GROUND_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00669D60[];                  /* the settings */

#define GAME_MODE (*(int *)(g_00669D60 + 0x58))
#define H(c) ((float)*(short *)((c) + 4))  /* a grid corner's height */

/* 0x002E38D0, 0x27C bytes. The ground height under `pos` (x, y, z): the height area of
 * 0x00193620 when the stage has some (0x001934D0; game mode 2: area 0), else the terrain grid
 * (500 units a cell; 0 outside): its cell is flat (corner flag 2) or two triangles, split along
 * one diagonal or the other (corner flag 1). */
float func_002E38D0(float *pos)
{
    float fx = pos[0] * 0.002f, fz = pos[2] * 0.002f;
    int x = (int)fx, z = (int)fz;
    u8 *c[4];
    u8 f;

    if (func_001934D0() != 0) {
        int a = func_00193620(pos);

        if (a != -1)
            return func_001934E0(a);
    } else if (GAME_MODE == 2) {
        return func_001934E0(0);
    }
    if (func_001942E0(x, z) == 0)
        return 0.0f;
    func_001943F0(c, x, z);
    f = c[0][0xD] & 3;
    if ((f & 2) != 0)
        return H(c[0]);
    fx -= (float)x;
    fz -= (float)z;
    if ((f & 1) != 0) {
        if (fx < fz)
            return (1.0f - fz) * H(c[0]) + fz * H(c[2]) + fx * H(c[3]) + (1.0f - fx) * H(c[2])
                   - H(c[2]);
        return (1.0f - fz) * H(c[1]) + fz * H(c[3]) + fx * H(c[1]) + (1.0f - fx) * H(c[0])
               - H(c[1]);
    }
    if (fx + fz < 1.0f)
        return (1.0f - fz) * H(c[0]) + fz * H(c[2]) + fx * H(c[1]) + (1.0f - fx) * H(c[0])
               - H(c[0]);
    return (1.0f - fz) * H(c[1]) + fz * H(c[3]) + fx * H(c[3]) + (1.0f - fx) * H(c[2]) - H(c[3]);
}
