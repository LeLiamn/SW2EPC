/*
 * ground.c - the ground height under a battlefield position (0x002E38D0-0x002E41E8). Original
 * file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_GROUND_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00669D60[];                  /* the settings */

#define GAME_MODE (*(int *)(g_00669D60 + 0x58))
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

/* A grid corner (0x10 bytes; bit fields LSB first). */
typedef struct {
    ps2ptr list;                         /* its object list */
    short height;
    u16 entry;                           /* its ground entry (0xFFFF = none) */
    u8 pad_08[4];
    u8 kind : 7, f7 : 1;                 /* +0xC */
    u8 shape;                            /* +0xD: bit 1 flat, bit 0 the diagonal */
    u8 way : 3, slide : 1, fast : 1, e5 : 1, has_list : 1, e7 : 1;
} Corner;

/* A ground probe. */
typedef struct {
    u8 pad_00[0x18];
    u8 f0 : 1, slide : 1, f2 : 1, f3 : 5;     /* +0x18 */
} Probe;

#define PROBE(p) ((Probe *)(p))
#define CORNER(c) ((Corner *)(c))

/* 0x002E3B50, 0x17C bytes, matching. Takes probe `p`'s ground from grid corner `c`: its ground kind (by
 * the corner's +6 entry), kind byte (+0xC), the slide push for sliding corners (+0xE bit 3: 2000
 * or, with bit 4, 200 times the scratchpad slope factor along direction bits 0-2) and the
 * corner's +0 value's kind (bit 6). */
void func_002E3B50(u8 *p, u8 *c)
{
    u16 e = CORNER(c)->entry;

    if (e != 0xFFFF)
        p[4] = func_001F4870(*(u16 *)((u8 *)PS2_PTR(func_00194560()) + e * 0xC));
    p[0x1D] = CORNER(c)->kind;
    if (CORNER(c)->slide) {
        if (CORNER(c)->fast) {
            float k = SPAD_F(0x70000878) * 2000.0f;
            const float *way = g_00442D70[CORNER(c)->way];

            v3_scale(p + 0x20, way, k);
        } else {
            float k = SPAD_F(0x70000878) * 200.0f;
            const float *way = g_00442D70[CORNER(c)->way];

            v3_scale(p + 0x20, way, k);
        }
        PROBE(p)->slide = 1;
    }
    if (CORNER(c)->has_list)
        p[5] = func_001F50C0((int *)PS2_PTR(*(u32 *)c));   /* the corner's +0: its object list */
    PROBE(p)->f2 = CORNER(c)->f7;
}

/* The normal of a height change of `dx` / `dz` across a cell (500 units); `v` is work space. */
static inline void cell_normal(float *n, float *v, float dx, float dz)
{
    v[0] = dx;
    v[1] = -500.0f;
    v[2] = dz;
    v[3] = 0.0f;
    v4_normal(n, v);
}

#define HEIGHT (*(float *)(p + 0x10))     /* probe `p`'s height and ground normal */
#define NORMAL ((float *)(p + 0x30))

#pragma push
#pragma inline_depth(8)
/* 0x002E3D90, 0x458 bytes, matching. Probes the ground under probe `p`'s position: the height area's
 * height (and its ground, 0x002E3CD0) when the stage has some, else the terrain grid: its
 * corner's ground (0x002E3B50), then the height and normal of the cell's triangle (as
 * 0x002E38D0). */
void func_002E3D90(u8 *p)
{
    float *pos = (float *)PS2_PTR(*(u32 *)p);
    float fx = 0.0019999999f * pos[0], fz = 0.0019999999f * pos[2];
    int x = (int)fx, z = (int)fz, a = -1;
    u8 *c[4];
    float v[4];
    float h0, h1, h2, h3;
    u8 f;

    p[0x1E] = x;
    p[0x1F] = z;
    if (func_001934D0() != 0) {
        a = func_00193620((float *)PS2_PTR(*(u32 *)p));
        if (a != -1) {
            HEIGHT = func_001934E0(a);
            if (a > 0) {
                func_002E3CD0(PS2_ADDR(p), a);
                return;
            }
        }
    } else if (GAME_MODE == 2) {
        HEIGHT = func_001934E0(0);
        func_002E3CD0(PS2_ADDR(p), 0);
        return;
    }
    if (func_001942E0(x, z) != 0) {
        func_001943F0(c, x, z);
        func_002E3B50(p, c[0]);
        if (a == -1) {
            f = c[0][0xD] & 3;
            if ((f & 2) != 0) {
                HEIGHT = H(c[0]);
            } else {
                float dx = fx - (float)x, dz = fz - (float)z;

                if ((f & 1) != 0) {
                    h3 = H(c[3]);
                    h0 = H(c[0]);
                    if (dx < dz) {
                        h2 = H(c[2]);
                        HEIGHT = dz * h2 + (1.0f - dz) * h0 + dx * h3 + (1.0f - dx) * h2 - h2;
                        cell_normal(NORMAL, v, h3 - h2, h2 - h0);
                    } else {
                        h1 = H(c[1]);
                        HEIGHT = dz * h3 + (1.0f - dz) * h1 + dx * h1 + (1.0f - dx) * h0 - h1;
                        cell_normal(NORMAL, v, h1 - h0, h3 - h1);
                    }
                } else {
                    h2 = H(c[2]);
                    h1 = H(c[1]);
                    if (1.0f > dx + dz) {
                        h0 = H(c[0]);
                        HEIGHT = dz * h2 + (1.0f - dz) * h0 + dx * h1 + (1.0f - dx) * h0 - h0;
                        cell_normal(NORMAL, v, h1 - h0, h2 - h0);
                    } else {
                        h3 = H(c[3]);
                        HEIGHT = dz * h3 + (1.0f - dz) * h1 + dx * h3 + (1.0f - dx) * h2 - h3;
                        cell_normal(NORMAL, v, h3 - h2, h3 - h1);
                    }
                }
            }
        }
    }
}
#pragma pop
