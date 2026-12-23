/*
 * stage_nodes.c - a battlefield file of node lists (0x001FF140-0x001FFF10 helpers): an offset table
 * turned into addresses, node angles snapped to right angles. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 *
 * Scratchpad state at 0x700001C0: +0 owner, +4 address of the entry table, +8 entry count.
 */

#define SW2E_FILE_STAGE_NODES_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001F6070   /* the original caller here passes no argument (see 0x001F62C0) */
int func_001F6070();
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define SPAD(off) ((u8 *)PS2_PTR(0x70000000) + (off))
#define SP32(off) (*(u32 *)SPAD(off))

void func_003BECE0(void);

/* 0x001FF0C0, 0x8 bytes, matching. Empty. */
void func_001FF0C0(void)
{
}

/* 0x001FFF00, 0x8 bytes, matching. Empty. */
void func_001FFF00(void)
{
}

/* 0x001FF140, 0x1C bytes, matching. Entry k of the loaded node file. */
u8 *func_001FF140(u32 k)
{
    return PS2_LOADP(u8 *, (u8 *)PS2_PTR(SP32(0x1C4)) + (k & 0xFFFF) * 4);
}

/* 0x001FF230, 0x24 bytes, matching. The node after this one (0x10 or 0x20 bytes long, by flag bit 0). */
u8 *func_001FF230(u8 *n)
{
    if (*(u32 *)(n + 0xC) & 1)
        return n + 0x10;
    return n + 0x20;
}

#define NEAR(v, c) (((v) - (c) < 0.0f ? (c) - (v) : (v) - (c)) < 0.0001f)

/* 0x001FFF10, 0x200 bytes. Takes a node file (count, then offsets from its start): the offsets
 * become addresses, and each node's angle (+4) close to 0, +-pi/2 or pi is set to it exactly, with
 * its quarter in +8 (0-3, else 4) and bit 1 of +0xC for 0. Then sets up the banners. */
void func_001FFF10(u32 owner, u32 file)
{
    u32 *d = (u32 *)PS2_PTR(file);
    u32 i, j;

    func_00118850(SPAD(0x1C0), 0x10);
    SP32(0x1C4) = file + 4;
    SP32(0x1C8) = d[0];
    SP32(0x1C0) = owner;
    for (i = 0; i < d[0]; i++)
        d[i + 1] += file;
    for (i = 0; i < SP32(0x1C8); i++) {
        u8 *e = func_001FF140(i);
        u8 *n = e + 0x30;

        for (j = 0; j < *(u16 *)(e + 4); j++) {
            float a;

            n[8] = 4;
            a = *(float *)(n + 4);
            if (NEAR(a, 0.0f)) {
                *(float *)(n + 4) = 0.0f;
                n[8] = 0;
                *(u32 *)(n + 0xC) |= 2;
            } else if (NEAR(a, 1.5707964f)) {
                *(float *)(n + 4) = 1.5707964f;
                n[8] = 1;
            } else if (NEAR(a, -1.5707964f)) {
                *(float *)(n + 4) = -1.5707964f;
                n[8] = 3;
            } else if (NEAR(a, 3.1415927f) || NEAR(a, -3.1415927f)) {
                *(float *)(n + 4) = 3.1415927f;
                n[8] = 2;
            }
            n = func_001FF230(n);
        }
    }
    func_003BECE0();
}

/* 0x001FEEC0, 0x1FC bytes, matching. Prepares a stage unit's model `m` (unit `k`): its kind (+0x2E, from
 * the unit's info byte 5) and flags (+0x2F: bits 0/1 when info bytes 2/4 are clear, 2 for
 * `second`, 4 or 5 by kind), its part list (+0x3C, +0x38 entries of 0x10 bytes) turned from
 * indexes into addresses, each part getting the flags (shifted by 1) in +0x10. */
void func_001FEEC0(u8 *m, int second, u32 k)
{
    u8 f = 0;
    u32 i;
    u32 *e;

    if (func_00207CC0(k, 2) == 0)
        f |= 1;
    if (func_00207CC0(k, 4) == 0)
        f |= 2;
    if (second != 0)
        f |= 4;
    m[0x2E] = 9;
    switch (func_00207CC0(k, 5)) {
    case 7: m[0x2E] = 1; f |= 0x10; break;
    case 1: m[0x2E] = 2; f |= 0x20; break;
    case 2: m[0x2E] = 3; f |= 0x20; break;
    case 3: m[0x2E] = 4; f |= 0x20; break;
    case 4: m[0x2E] = 5; f |= 0x20; break;
    case 5: m[0x2E] = 6; f |= 0x20; break;
    case 6: m[0x2E] = 7; f |= 0x20; break;
    case 9: m[0x2E] = 8; f |= 0x20; break;
    case 0: case 8: break;
    }
    *(u32 *)(m + 0x3C) = PS2_ADDR(m) + *(u32 *)(m + 0x3C) * 0x10;
    m[0x2F] = f;
    e = (u32 *)PS2_PTR(*(u32 *)(m + 0x3C));
    for (i = 0; i < *(u32 *)(m + 0x38); i++) {
        u8 *p = m + e[0] * 0x10;

        e[0] = PS2_ADDR(p);
        if ((u8)((*(u32 *)(p + 8) & 0x38000) >> 15) == 3)
            *(u32 *)(p + 0x10) = 1;
        *(u32 *)(p + 0x10) |= f << 1;
        e += 4;
    }
}

/* ---- Stage objects (records of 0x70 bytes at the scratchpad pointer 0x700001D0) ----
 * +0x00 matrix (4 rows), +0x40 centre of its box, +0x50 angle about Y, +0x54 kind (entry of the
 * node file), +0x56 -1, +0x58 handle (0x00245B00), +0x5A effect, +0x5B quarter (0-3, 4 other),
 * +0x60 raised to the ground, +0x62 8, +0x68 type, +0x69 flags, +0x6A/6B, +0x6C..0x6F the grid
 * cells covered (x0, z0, x1, z1). The scratchpad matrix 0x70000000 is the stage's base
 * transform; VU0 micro subroutine 0x70 turns it about Y. */

void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */

#define SCR_MATRIX ((float (*)[4])PS2_PTR(0x70000000))
#define NEAR3(v, c) (((v) - (c) < 0.0f ? (c) - (v) : (v) - (c)) < 0.05235988f)
#define CELL_MAX(v) ((v) < 249.0001f ? (v) : 249.0001f)

/* 0x001FF100, 0x20 bytes, matching. Byte `o` of kind k's 0x10-byte info record. */
u32 func_001FF100(u32 k, int o)
{
    u8 *p = (u8 *)PS2_PTR(SP32(0x1C0)) + (k & 0xFFFF) * 0x10;

    return p[o];
}

/* 0x001F5900, 0x160 bytes. Snaps the object's angle to the nearest right angle within 3
 * degrees (quarter in +0x5B), then rebuilds its matrix at that angle. */
float func_001F5900(u8 *r)
{
    float a = *(float *)(r + 0x50);

    if (NEAR3(a, 0.0f)) {
        *(float *)(r + 0x50) = 0.0f;
        r[0x5B] = 0;
    } else if (NEAR3(a, 1.5707964f)) {
        *(float *)(r + 0x50) = 1.5707964f;
        r[0x5B] = 3;
    } else if (NEAR3(a, -1.5707964f)) {
        *(float *)(r + 0x50) = -1.5707964f;
        r[0x5B] = 1;
    } else if (NEAR3(a, 3.1415927f) || NEAR3(a, -3.1415927f)) {
        *(float *)(r + 0x50) = 3.1415927f;
        r[0x5B] = 2;
    }
    if (r[0x5B] != 4) {
        float m[4][4], *row = (float *)r;
        int i;

        a = *(float *)(r + 0x50);
        vu0_rotate(m, SCR_MATRIX, a);
        for (i = 0; i < 12; i++)
            row[i] = m[i >> 2][i & 3];
        row[12] += m[3][0];
        row[13] += m[3][1];
        row[14] += m[3][2];
    }
    return a;
}

/* 0x001F62C0, 0xDC bytes, matching. The object's type (+0x68) by its kind; 1 for the kinds placed on the
 * grid (snapped, then 0x001F6070 / 0x001F5EB0), 0 for the others (+0x69 |= 7). */
int func_001F62C0(u8 *r)
{
    u8 k;

    if (func_001FF1B0(*(u16 *)(r + 0x54)) != 0) {
        k = func_001FF100(*(u16 *)(r + 0x54), 10);
        if (k == 0x1C)
            r[0x68] = 0xF;
        else if (k == 0x23)
            r[0x68] = 0xD;
        else if (k == 0x40)
            r[0x68] = 0xE;
        else
            r[0x68] = 0x10;
        r[0x69] |= 7;
        return 0;
    }
    if (func_001FF200(*(u16 *)(r + 0x54)) != 0)
        r[0x68] = 0xC;
    func_001F5900(r);
#ifdef SW2E_PC
    func_001F5EB0(r, func_001F6070(r));
#else
    /* the original calls it without setting a0: it still holds r after the leaf 0x001F5900 */
    func_001F5EB0(r, func_001F6070());
#endif
    return 1;

}

/* 0x001F67B0, 0x1B8 bytes. Starts the object's effects (info byte 7: kind + 1, 0 none) at each
 * of its effect nodes (after its plain nodes), in place on the battlefield; 1 for effect kind
 * 0x17. The first effect's index goes to +0x5A. */
int func_001F67B0(u8 *r)
{
    u8 *e = func_001FF140(*(u16 *)(r + 0x54));
    u32 k = func_001FF100(*(u16 *)(r + 0x54), 7);
    u8 *n = e + 0x30;
    float *m = (float *)r, *s = (float *)SCR_MATRIX;
    int kind;
    u32 i;

    if (*(u16 *)(e + 2) == 0)
        return 0;
    if ((k & 0xFF) == 0)
        return 0;
    kind = (k & 0xFF) - 1;
    if (func_00196B00() == 0) {
        for (i = 0; i < *(u16 *)(e + 4); i++)
            n = func_001FF230(n);
        for (i = 0; i < *(u16 *)(e + 2); i++) {
            float l[4], v[4];
            int c;
            u32 x;

            for (c = 0; c < 4; c++)
                l[c] = s[12 + c] + ((float *)n)[c];
            for (c = 0; c < 4; c++)
                v[c] = m[c] * l[0] + m[4 + c] * l[1] + m[8 + c] * l[2] + m[12 + c] * l[3];
            x = func_002AED00(*(float *)(r + 0x50), kind, (u32 *)v, PS2_ADDR(n + 0x10));
            if (i == 0)
                r[0x5A] = (u8)x;
            n += 0x20;
        }
    }
    return kind == 0x17;
}

/* 0x001F6970, 0x1F0 bytes. The object's box on the battlefield: centre (+0x40), the grid cells
 * it covers (+0x6C..0x6F, grown by half a cell when `grow`, else shrunk a little) and its centre
 * cell (out). */
void func_001F6970(u8 *r, u8 *out, int grow)
{
    float b[8], c[4], d;
    u8 lo[2], hi[2];
    int k;

    func_00196850(b, (float *)r, (float *)(func_001FF140(*(u16 *)(r + 0x54)) + 0x10));
    for (k = 0; k < 4; k++)
        ((float *)(r + 0x40))[k] = b[k] * 0.5f + b[4 + k] * 0.5f;
    for (k = 0; k < 8; k++)
        b[k] *= 0.002f;
    d = grow != 0 ? 0.5f : -0.0001f;
    b[0] -= d;
    b[2] -= d;
    b[4] += d;
    b[6] += d;
    for (k = 0; k < 4; k++)
        c[k] = b[k] * 0.5f + b[4 + k] * 0.5f;
    func_00194330(lo, (int)CELL_MAX(b[0]), (int)CELL_MAX(b[2]));
    func_00194330(hi, (int)CELL_MAX(b[4]), (int)CELL_MAX(b[6]));
    func_00194330(out, (int)CELL_MAX(c[0]), (int)CELL_MAX(c[2]));
    r[0x6C] = lo[0];
    r[0x6D] = lo[1];
    r[0x6E] = hi[0];
    r[0x6F] = hi[1];
}

/* 0x001F6CA0, 0x34C bytes. Places stage object `id` at `pos` turned by `angle` (raised to the
 * ground when `ground`): a new record (or a scratch one while 0x00196B00 says so), its effects,
 * grid cells and sub-cells. */
void func_001F6CA0(float angle, u16 id, float *pos, u32 ground)
{
    float p[4], m[4][4];
    u8 tmp[0x70], cell[2];
    u8 *r;
    int on, grow;
    int x, z;

    p[0] = pos[0]; p[1] = pos[1]; p[2] = pos[2]; p[3] = pos[3];
    if ((ground & 0xFF) != 0)
        p[1] += func_001934E0(ground & 0xFF);
    vu0_rotate(m, SCR_MATRIX, angle);
    m[3][0] += p[0];
    m[3][1] += p[1];
    m[3][2] += p[2];
    if (func_00196B00() != 0) {
        r = tmp;
        func_00118850(r, 0x70);
    } else {
        r = (u8 *)PS2_PTR(SP32(0x1D0)) + func_00196A10() * 0x70;
    }
    for (x = 0; x < 16; x++)
        ((float *)r)[x] = m[x >> 2][x & 3];
    *(float *)(r + 0x50) = angle;
    *(u16 *)(r + 0x54) = id;
    *(u16 *)(r + 0x56) = 0xFFFF;
    r[0x5A] = 0xFF;
    r[0x5B] = 4;
    r[0x60] = (u8)ground;
    r[0x62] = 8;
    r[0x6A] = 0xFF;
    r[0x6B] = 0x8F;
    if (func_00196B00() != 0)
        *(u16 *)(r + 0x58) = 0xFFFF;
    else
        *(u16 *)(r + 0x58) = func_00245B00(PS2_ADDR(r));
    on = func_001F62C0(r);
    grow = func_001F67B0(r);
    func_001F6970(r, cell, grow);
    if (on != 0) {
        for (z = r[0x6D]; z <= r[0x6F]; z++)
            for (x = r[0x6C]; x <= r[0x6E]; x++) {
                u8 v = func_001F64F0(r, ground & 0xFF, x, z, grow);

                if (cell[0] == x && cell[1] == z)
                    func_001F63A0(r, ground & 0xFF, x, z, v);
            }
        for (z = r[0x6D] / 10; z <= r[0x6F] / 10; z++)
            for (x = r[0x6C] / 10; x <= r[0x6E] / 10; x++)
                func_001F66B0(r, x, z);
    }
    if (func_00196B00() == 0) {
        func_001F6B60(PS2_ADDR(r));
        func_00196A20();
    }
}

/* 0x001FF310, 0x138 bytes. The matrix of node `n` (+4 angle, +0xC type, +0x10 offset) on the
 * stage: type 3 the base transform, 1 turned, 2 moved, other turned and moved. */
void func_001FF310(float m[4][4], u8 *n)
{
    float (*s)[4] = SCR_MATRIX;
    int t = *(int *)(n + 0xC), i;

    if (t == 3 || t == 2) {
        for (i = 0; i < 16; i++)
            m[i >> 2][i & 3] = s[i >> 2][i & 3];
    } else {
        vu0_rotate(m, s, *(float *)(n + 4));
    }
    if (t != 3 && t != 1) {
        float *o = (float *)(n + 0x10), r[4];

        for (i = 0; i < 4; i++)
            r[i] = (t == 2 ? s[3][i] : m[3][i]) + o[i];
        for (i = 0; i < 4; i++)
            m[3][i] = r[i];
    }
}

/* 0x001F5A60, 0x160 bytes. A collision box (0x20 bytes at the scratchpad pointer 0x700001D4)
 * for object `r`: `box` (min, max) placed by node `n` (if any) and by the object's matrix, grown
 * by 3 across when `grow`. The object keeps its first box's index (+0x56). Returns the index
 * counted (0x00196AB0). */
u32 func_001F5A60(u8 *r, u8 *n, float *box, int grow)
{
    if (func_00196B00() == 0) {
        u32 i = func_00196AA0();
        float *b = (float *)PS2_PTR(SP32(0x1D4)) + i * 8;

        if (*(u16 *)(r + 0x56) == 0xFFFF)
            *(u16 *)(r + 0x56) = (u16)i;
        if (n == 0) {
            func_00196850(b, (float *)r, box);
        } else {
            float m[4][4];
            int k, c;

            func_001FF310(m, n);
            for (k = 0; k < 2; k++)
                for (c = 0; c < 4; c++)
                    b[k * 4 + c] = m[0][c] * box[k * 4] + m[1][c] * box[k * 4 + 1]
                                 + m[2][c] * box[k * 4 + 2] + m[3][c] * box[k * 4 + 3];
            func_00196850(b, (float *)r, b);
        }
        if (grow != 0) {
            b[0] -= 3.0f;
            b[2] -= 3.0f;
            b[4] += 3.0f;
            b[6] += 3.0f;
        }
    }
    return func_00196AB0();
}

extern u8 g_00732670[0xEA0];
extern u8 g_005BBF18[];                  /* the battle message state */

/* 0x001FF0D0, 0x24 bytes, matching. Clears the block at 0x732670 (0xEA0 bytes). */
void func_001FF0D0(void)
{
    func_00118850(g_00732670, 0xEA0);
}

/* 0x001FF120, 0x1C bytes, matching. The halfword at +0xE of kind k's info record (its model). */
u32 func_001FF120(u32 k)
{
    return *(u16 *)((u8 *)PS2_PTR(SP32(0x1C0)) + (k & 0xFFFF) * 0x10 + 0xE);
}

/* v = m * p (rows of m weighted by p's components) */
static void node_xform(float *v, float m[4][4], const float *p)
{
    float t[4];
    int c;

    for (c = 0; c < 4; c++)
        t[c] = m[0][c] * p[0] + m[1][c] * p[1] + m[2][c] * p[2] + m[3][c] * p[3];
    for (c = 0; c < 4; c++)
        v[c] = t[c];
}

/* 0x001F5570, 0x2FC bytes. The collision boxes of a gate object's two doors (nodes whose bit is
 * set in +0x5C), shut or `open` (each door turned a quarter by its table entry at 0x004298F8,
 * narrowed by 25 across and moved back by its depth). Sets the object's open flag (+0x65 bit 4;
 * shut gates keep it when their info byte 2 is 2). */
void func_001F5570(u8 *r, int open)
{
    u16 id = *(u16 *)(r + 0x54);
    u8 *e = func_001FF140(id);
    u32 bits = *(u32 *)(r + 0x5C);
    float *b = (float *)PS2_PTR(SP32(0x1D4)) + *(u16 *)(r + 0x56) * 8;
    u8 *n;
    u32 i;

    if (open == 0) {
        if (func_001FF100(id, 2) == 2)
            r[0x65] |= 0x10;
        else
            r[0x65] &= 0xEF;
    } else {
        r[0x65] |= 0x10;
    }
    n = e + 0x30;
    for (i = 0; i < 2; i++) {
        if ((bits & 1 << (i & 0x1F)) != 0) {
            float *src = (float *)func_00207D60(*(u16 *)n);
            float m[4][4];

            func_001FF310(m, n);
            if (open == 0) {
                node_xform(b, m, src);
                node_xform(b + 4, m, src + 4);
            } else {
                float q[4][4], t[4][4];
                int k;

                vu0_rotate(q, SCR_MATRIX, ((float *)PS2_PTR(0x004298F8))[i] * 1.5707964f);
                for (k = 0; k < 4; k++)
                    node_xform(t[k], m, q[k]);
                t[3][2] -= src[6] - src[2];
                for (k = 0; k < 8; k++)
                    b[k] = src[k];
                b[4] -= 25.0f;
                b[0] += 25.0f;
                node_xform(b, t, b);
                node_xform(b + 4, t, b + 4);
            }
            func_00196850(b, (float *)r, b);
            b += 8;
        }
        n = func_001FF230(n);
    }
}

/* 0x0022FF10, 0x18 bytes, matching. Clears three fields of the battle message state (0x005BBF18 +0x12C,
 * +0x12E, +0x144). */
void func_0022FF10(void)
{
#ifdef SW2E_PC
    u8 *m = (u8 *)PS2_PTR(0x005BBF18);
#else
    extern struct { int w[0x60]; } g_005BBF18_obj[];
    u8 *m = (u8 *)g_005BBF18_obj;
#endif

    *(u16 *)(m + 0x12C) = 0;
    *(u16 *)(m + 0x12E) = 0;
    *(u32 *)(m + 0x144) = 0;
}

/* 0x0020A060, 0x290 bytes. The top of stage unit `u`'s collision boxes under `pos` (0 for
 * none): for each node shown (+0x5C bits) of the right kinds (0x001FF290 / 0x001FF2C0 with the
 * unit's info bytes 0 and 2), each of its boxes holding `pos` (within 0.1 along x and z): kind 4
 * its flat top, else its slope (0x00209310, turned by the node's +8 and the unit's +0x5B). */
float func_0020A060(u8 *u, float *pos)
{
    u16 k = *(u16 *)(u + 0x54);
    u8 *e = func_001FF140(k);
    u32 shown = *(u32 *)(u + 0x5C), i, j;
    float h = 0.0f, *b = (float *)PS2_PTR(SP32(0x1D4)) + *(u16 *)(u + 0x56) * 8;
    int m0 = func_001FF100(k, 0), m2 = func_001FF100(k, 2);
    u8 *n = e + 0x30;

    for (i = 0; i < *(u16 *)(e + 4); i++, n = func_001FF230(n)) {
        u32 count;

        if ((shown & 1 << i) == 0)
            continue;
        count = func_00207D80(*(u16 *)n);
        if (func_001FF290((u16 *)n, m0) != 1 || func_001FF2C0((u16 *)n, m2) != 1) {
            b += count * 8;
            continue;
        }
        {
            u8 *kinds = func_00207DA0(*(u16 *)n);

            for (j = 0; j < count; j++, b += 8) {
                float v;

                if (!(pos[0] < b[4] + 0.1f && pos[2] < b[6] + 0.1f && b[0] - 0.1f < pos[0]
                      && b[2] - 0.1f < pos[2]))
                    continue;
                if (kinds[j] == 4)
                    v = b[1];
                else
                    v = func_00209310(b, (((char *)n)[8] + (char)kinds[j] + (char)u[0x5B]) & 3, pos);
                h = h < v ? v : h;
            }
        }
    }
    return h;
}

/* 0x001FF450, 0x290 bytes. Map object kind 0 draw handler: each node of object `o`'s kind
 * (0x001FF140, nodes from +0x30) whose model is loaded (0x00207CE0) drawn (0x001FD4B0,
 * strength `f`): type 3 with the object's matrix, else with the node's matrix (0x001FF310)
 * times the object's. Then, not hidden (+0x69 bit 0x10), its sound points (+0x5A, the kind's
 * +2 of them) on (0x002AEE90: 1 when fading, else 2). */
void func_001FF450(float f, u8 *o)
{
    u8 *d = func_001FF140(*(u16 *)(o + 0x54)), *n = d + 0x30;
    u32 cnt = *(u16 *)(d + 4), i;

    for (i = 0; i < cnt; i++) {
        u32 id = *(u16 *)n;

        if (func_00207CE0(id) != 0) {
            if (*(int *)(n + 0xC) == 3) {
                func_001FD4B0(f, PS2_ADDR(o), id, PS2_ADDR(o));
            } else {
                float m[4][4], r[4][4], *w = (float *)o;
                int k, c;

                func_001FF310(m, n);
                for (k = 0; k < 4; k++)
                    for (c = 0; c < 4; c++)
                        r[k][c] = w[c] * m[k][0] + w[4 + c] * m[k][1] + w[8 + c] * m[k][2]
                                + w[12 + c] * m[k][3];
                func_001FD4B0(f, PS2_ADDR(o), id, PS2_ADDR(r));
            }
        }
        n = func_001FF230(n);
    }
    if ((o[0x69] & 0x10) == 0 && o[0x5A] != 0xFF) {
        int k = (o[0x69] & 0x20) == 0 ? 2 : 1;

        for (i = 0; i < *(u16 *)(d + 2); i++)
            func_002AEE90(f, o[0x5A] + i, k);
    }
}
