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
float sqrtf(float x);
#define H(c) ((float)*(short *)((c) + 4))  /* a grid corner's height */

/* 0x002E38D0, 0x27C bytes, matching. The ground height under `pos` (x, y, z): the height area of
 * 0x00193620 when the stage has some (0x001934D0; game mode 2: area 0), else the terrain grid
 * (500 units a cell; 0 outside): its cell is flat (corner flag 2) or two triangles, split along
 * one diagonal or the other (corner flag 1). */
float func_002E38D0(float *pos)
{
    float fx = pos[0] * 0.0019999999f, fz = pos[2] * 0.0019999999f;
    int x = (int)fx, z = (int)fz;
    u8 *c[4];
    u8 f;
    float dx, dz;
    float h0, h1, h2, h3;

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
    dx = fx - (float)x;
    dz = fz - (float)z;
    if ((f & 1) != 0) {
        h3 = H(c[3]);
        h0 = H(c[0]);
        if (dx < dz) {
            h2 = H(c[2]);
            return dz * h2 + (1.0f - dz) * h0 + dx * h3 + (1.0f - dx) * h2 - h2;
        }
        h1 = H(c[1]);
        return dz * h3 + (1.0f - dz) * h1 + dx * h1 + (1.0f - dx) * h0 - h1;
    }
    h2 = H(c[2]);
    h1 = H(c[1]);
    if (1.0f > dx + dz) {
        h0 = H(c[0]);
        return dz * h2 + (1.0f - dz) * h0 + dx * h1 + (1.0f - dx) * h0 - h0;
    }
    h3 = H(c[3]);
    return dz * h3 + (1.0f - dz) * h1 + dx * h3 + (1.0f - dx) * h2 - h3;
}

extern float g_00442D70[8][4];           /* the eight slope directions */

#define SPAD_F(a) (*(float *)PS2_PTR(a))

/* A ground probe (0x40 bytes): +0 its position (address), +4 / +5 ground kinds, +0x10 the
 * height, +0x18 flags (2 sliding, 4 from the corner's bit 7), +0x1C area, +0x1D the corner's
 * kind, +0x1E / +0x1F its terrain cell, +0x20 the slide push, +0x30 the ground's normal. */

/* 0x002E3B50, 0x17C bytes. Takes probe `p`'s ground from grid corner `c`: its ground kind (by
 * the corner's +6 entry), kind byte (+0xC), the slide push for sliding corners (+0xE bit 3: 2000
 * or, with bit 4, 200 times the scratchpad slope factor along direction bits 0-2) and the
 * corner's +0 value's kind (bit 6). */
void func_002E3B50(u8 *p, u8 *c)
{
    u16 e = *(u16 *)(c + 6);
    u8 f;

    if (e != 0xFFFF)
        p[4] = func_001F4870(*(u16 *)((u8 *)PS2_PTR(func_00194560()) + e * 0xC));
    p[0x1D] = c[0xC] & 0x7F;
    f = c[0xE];
    if ((f & 8) != 0) {
        float k = (f & 0x10) != 0 ? SPAD_F(0x70000878) * 2000.0f : SPAD_F(0x70000878) * 200.0f;
        int i;

        for (i = 0; i < 4; i++)
            ((float *)(p + 0x20))[i] = g_00442D70[f & 7][i] * k;
        p[0x18] = (p[0x18] & 0xFD) | 2;
    }
    if ((c[0xE] & 0x40) != 0)
        p[5] = func_001F50C0((int *)PS2_PTR(*(u32 *)c));   /* the corner's +0: its object list */
    p[0x18] = (p[0x18] & 0xFB) | (c[0xC] >> 7) << 2;
}

/* A normal from two height differences across a cell (500 units), normalized. */
static void cell_normal(float *n, float dx, float dz)
{
    float q = 1.0f / sqrtf(dx * dx + 250000.0f + dz * dz);

    n[0] = dx * q;
    n[1] = -500.0f * q;
    n[2] = dz * q;
    n[3] = 0.0f;
}

/* 0x002E3D90, 0x458 bytes. Probes the ground under probe `p`'s position: the height area's
 * height (and its ground, 0x002E3CD0) when the stage has some, else the terrain grid: its
 * corner's ground (0x002E3B50), then the height and normal of the cell's triangle (as
 * 0x002E38D0). */
void func_002E3D90(u8 *p)
{
    float *pos = (float *)PS2_PTR(*(u32 *)p);
    float fx = pos[0] * 0.002f, fz = pos[2] * 0.002f;
    int x = (int)fx, z = (int)fz, a = -1;
    float *h = (float *)(p + 0x10), *n = (float *)(p + 0x30);
    u8 *c[4];

    p[0x1E] = (u8)x;
    p[0x1F] = (u8)z;
    if (func_001934D0() == 0) {
        if (GAME_MODE == 2) {
            *h = func_001934E0(0);
            func_002E3CD0(PS2_ADDR(p), 0);
            return;
        }
    } else {
        a = func_00193620(pos);
        if (a != -1) {
            *h = func_001934E0(a);
            if (a > 0) {
                func_002E3CD0(PS2_ADDR(p), a);
                return;
            }
        }
    }
    if (func_001942E0(x, z) == 0)
        return;
    func_001943F0(c, x, z);
    func_002E3B50(p, c[0]);
    if (a != -1)
        return;
    if ((c[0][0xD] & 2) != 0) {
        *h = H(c[0]);
        return;
    }
    fx -= (float)x;
    fz -= (float)z;
    if ((c[0][0xD] & 1) == 0) {
        if (fx + fz < 1.0f) {
            *h = (1.0f - fx) * H(c[0]) + fx * H(c[1]) + fz * H(c[2]) + (1.0f - fz) * H(c[0])
                 - H(c[0]);
            cell_normal(n, H(c[1]) - H(c[0]), H(c[2]) - H(c[0]));
        } else {
            *h = (1.0f - fx) * H(c[2]) + fx * H(c[3]) + fz * H(c[3]) + (1.0f - fz) * H(c[1])
                 - H(c[3]);
            cell_normal(n, H(c[3]) - H(c[2]), H(c[3]) - H(c[1]));
        }
    } else if (fx < fz) {
        *h = (1.0f - fx) * H(c[2]) + fx * H(c[3]) + fz * H(c[2]) + (1.0f - fz) * H(c[0])
             - H(c[2]);
        cell_normal(n, H(c[3]) - H(c[2]), H(c[2]) - H(c[0]));
    } else {
        *h = (1.0f - fx) * H(c[0]) + fx * H(c[1]) + fz * H(c[3]) + (1.0f - fz) * H(c[1])
             - H(c[1]);
        cell_normal(n, H(c[1]) - H(c[0]), H(c[3]) - H(c[1]));
    }
}
