/*
 * swirl_routes.c - swirling ribbon effects (0x00219020-0x0021A318), unit group placement and a
 * screen effect release (0x002281B0, 0x002284E0), and field map route building
 * (0x0022A010-0x0022CC00).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SWIRL_ROUTES_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float cosf(float x), sinf(float x), sqrtf(float x);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */
void vu0_rot_x(float m[4][4], float a);          /* VU0 micro subroutine 0x60: rotation about X */

#define PI_F 3.1415927f

#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(int *)((u8 *)(p) + (o)))
#define F32(p, o) (*(float *)((u8 *)(p) + (o)))

/* The game's LCG random (scratchpad 0x7000015C): the new seed's high half. */
static u32 sw_rand16(void)
{
    u32 *seed = (u32 *)PS2_PTR(0x7000015C);

    *seed = *seed * 0x41C64E6D + 0x3039;
    return (*seed >> 16) & 0xFFFF;
}

/* ======================================================================================== */
/* ---- ribbon effects (0x00219020-0x0021A318) ----
 *
 * Effect object (0x1D00 bytes, 4 at 0x740530, taken by func_00218F30):
 *   +0x04 ring head, +0x08 ring length (points), +0x0C in use, +0x10 effect kind, +0x14 kind record,
 *   +0x18 life (0..1), +0x1C life step, +0x20 fade start, +0x24 fade step, +0x28 speed,
 *   +0x2C rise speed, +0x30 turn speed (degrees), +0x34 radius, +0x38 texture frame, +0x3C frame
 *   step, +0x40 fade accumulator, +0x44 frame count, +0x48 unit (PS2 address), +0x4C unit node,
 *   +0x50 matrix (4 rows), +0x90 centre, +0xA0/+0xB0 the two edge points (local), +0xC0 ring of
 *   64 points, +0x4C0 + buffer * 0xC20 vertex buffers (GIF tag +0x10, 64 x 0x30-byte vertices at
 *   +0x20: STQ, RGBA, XYZW).
 * Kind record (0x80 bytes at 0x40DB50 + kind * 0x80): +0x00/+0x10 edge points, +0x20 colour,
 *   +0x2C fade amount, +0x30 count, +0x34 sub-steps, +0x38 texture, +0x44 animated, +0x48 frame
 *   step on, +0x4C frame speed, +0x50/+0x54 tilt X/Z (degrees), +0x58 rise, +0x5C rise accel,
 *   +0x60 speed, +0x64 accel, +0x68 turn, +0x6C turn accel, +0x70 radius, +0x74 start tilt Z,
 *   +0x78 fade start, +0x7C life.
 */

/* Texture atlas columns and rows per texture (bytes at 0x426150 / 0x4260E0). */
#define TEX_COLS(t) (*(u8 *)PS2_PTR(0x00426150 + (t)))
#define TEX_ROWS(t) (*(u8 *)PS2_PTR(0x004260E0 + (t)))

/* A turn of matrix `m`'s rows about the Z axis (VU0 micro subroutine 0x80, assumed). */
static void sw_rot_z(float m[4][4], float a)
{
    float c = cosf(a), s = sinf(a);
    int i;

    for (i = 0; i < 4; i++) {
        float x = m[i][0], y = m[i][1];

        m[i][0] = x * c - y * s;
        m[i][1] = x * s + y * c;
    }
}

/* VU0 row vector times matrix: out = v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3]. */
static void sw_mat_vec(float *out, const float *m, const float *v)
{
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = m[i] * v[0] + m[4 + i] * v[1] + m[8 + i] * v[2] + m[12 + i] * v[3];
    for (i = 0; i < 4; i++)
        out[i] = r[i];
}

/* The identity matrix the scratchpad keeps at 0x70000000. */
static void sw_identity(float m[4][4])
{
    const float *id = (const float *)PS2_PTR(0x70000000);
    int i;

    for (i = 0; i < 16; i++)
        m[i >> 2][i & 3] = id[i];
}

/* Puts the effect's two edge points, through its matrix, at the ring head. */
static void sw_ring_push(u8 *o)
{
    sw_mat_vec((float *)(o + S32(o, 4) * 0x10 + 0xC0), (const float *)(o + 0x50),
               (const float *)(o + 0xA0));
    sw_mat_vec((float *)(o + (S32(o, 4) + 1) * 0x10 + 0xC0), (const float *)(o + 0x50),
               (const float *)(o + 0xB0));
}

/* 0x00219020, 0x660 bytes. Starts the `count` ribbons of effect kind `kind` (record `def`,
 * 0x40DB50 + kind * 0x80) round centre `pos` (the scratchpad's (0, 0, 0, 1) when null), spread
 * evenly round from a random angle; `unit` / `node` (or 0) is the unit the ribbons follow. Returns
 * 0 when there are fewer free effect objects than ribbons, else 1. */
int func_00219020(u8 *pos, u8 *unit, int node, u8 *def, int kind)
{
    const float *k = (const float *)PS2_PTR(0x0040DF00);
    float vec[4], m[4][4], step, angle, r;
    u32 n, i, j, v;
    int frame;
    u8 *o;

    vec[0] = k[0];
    vec[1] = k[1];
    vec[2] = k[2];
    vec[3] = k[3];
    if (pos == 0)
        pos = (u8 *)PS2_PTR(0x70000030);
    if (def == 0)
        return 1;

    n = U32(def, 0x30);
    step = 360.0f / (float)n;
    angle = (float)(sw_rand16() % 360);
    if (*(u32 *)PS2_PTR(0x0045CDAC) < n)          /* free effect objects */
        return 0;

    for (i = 0; i < U32(def, 0x30); i++) {
        int a = func_00218F30();

        if (a == 0)
            continue;
        o = (u8 *)PS2_PTR(a);
        U32(o, 4) = 0x3E;
        U32(o, 8) = 2;

        /* the edge points turned by the start tilt and the ribbon's angle */
        sw_identity(m);
        sw_rot_z(m, F32(def, 0x74) * PI_F / 180.0f);
        r = angle * PI_F / 180.0f;
        vu0_rot_y(m, r);
        sw_mat_vec((float *)(o + 0xA0), &m[0][0], (const float *)def);
        sw_mat_vec((float *)(o + 0xB0), &m[0][0], (const float *)(def + 0x10));

        for (j = 0; j < 4; j++)
            U32(o, 0x90 + j * 4) = U32(pos, j * 4);

        /* matrix: identity, translation = centre + turned start vector * radius */
        for (j = 0; j < 16; j++)
            F32(o, 0x50 + j * 4) = (j % 5 == 0) ? 1.0f : 0.0f;
        sw_identity(m);
        vu0_rot_y(m, r);
        sw_mat_vec((float *)(o + 0x80), &m[0][0], vec);
        for (j = 0; j < 4; j++)
            F32(o, 0x80 + j * 4) *= F32(def, 0x70);
        for (j = 0; j < 4; j++)
            F32(o, 0x80 + j * 4) += F32(o, 0x90 + j * 4);

        U32(o, 0x10) = kind;
        U32(o, 0x14) = PS2_ADDR(def);
        F32(o, 0x28) = F32(def, 0x60);
        F32(o, 0x2C) = F32(def, 0x58);
        F32(o, 0x30) = F32(def, 0x68);
        F32(o, 0x34) = F32(def, 0x70);
        F32(o, 0x18) = 0.0f;
        F32(o, 0x1C) = 0.02f / F32(def, 0x7C);
        F32(o, 0x20) = F32(def, 0x78) / F32(def, 0x7C);
        F32(o, 0x24) = (float)S32(def, 0x2C) * (F32(o, 0x1C) / (1.0f - F32(o, 0x20)));
        U32(o, 0x40) = 0;
        U32(o, 0x48) = unit != 0 ? PS2_ADDR(unit) : 0;
        U32(o, 0x4C) = node & 0xFF;
        U32(o, 0x44) = TEX_COLS(S32(def, 0x38)) * TEX_ROWS(S32(def, 0x38));
        if (U32(def, 0x44) == 0) {
            F32(o, 0x38) = 0.0f;
        } else {
            if (U32(o, 0x44) == 0)
                frame = 0;
            else
                frame = (int)(sw_rand16() % U32(o, 0x44));
            F32(o, 0x38) = (float)frame;
        }
        if (U32(def, 0x48) != 0)
            F32(o, 0x3C) = F32(def, 0x4C) / 50.0f;

        /* per sub-step amounts */
        F32(o, 0x28) /= (float)S32(def, 0x34);
        F32(o, 0x2C) /= (float)S32(def, 0x34);
        F32(o, 0x30) /= (float)S32(def, 0x34);
        F32(o, 0x3C) /= (float)S32(def, 0x34);
        F32(o, 0x1C) /= (float)S32(def, 0x34);

        sw_ring_push(o);

        /* the colour of every vertex of both buffers */
        for (v = 0; v < 0x40; v++) {
            for (j = 0; j < 4; j++) {
                U32(o, v * 0x30 + j * 4 + 0x4F0) = U32(def, 0x20 + j * 4);
                U32(o, v * 0x30 + j * 4 + 0x1110) = U32(def, 0x20 + j * 4);
            }
        }

        angle += step;
        if (!(angle < 180.0f))
            angle -= 360.0f;
        if (unit != 0)
            func_002405A0(unit[0x14E], o);
    }
    return 1;
}

/* 0x00219680, 0x4A0 bytes. One frame of ribbon effect `o` in sub-steps: speeds and turn grow,
 * the centre turns round its axis and widens, the texture frame advances, the ring takes two new
 * points; then the effect ends past its life (func_00218FB0) or fades its vertices past the fade
 * start (alpha of the buffer being built = the other buffer's minus the faded amount). */
void func_00219680(u8 *o)
{
    u8 *def;
    float m[4][4], a, *t, *c;
    int i, j, d;
    u32 v, b;

    if (o == 0)
        return;
    def = (u8 *)PS2_PTR(U32(o, 0x14));
    t = (float *)(o + 0x80);                     /* the matrix's translation row */
    c = (float *)(o + 0x90);                     /* the centre */

    for (i = 0; i < S32(def, 0x34); i++) {
        F32(o, 0x28) += F32(def, 0x64) / (float)S32(def, 0x34);
        F32(o, 0x2C) += F32(def, 0x5C) / (float)S32(def, 0x34);
        a = F32(o, 0x30) + F32(def, 0x6C) / (float)S32(def, 0x34);
        F32(o, 0x30) = a;
        if (!(a <= 180.0f))
            F32(o, 0x30) = a - 360.0f;
        else if (a < -180.0f)
            F32(o, 0x30) = a + 360.0f;

        sw_identity(m);
        vu0_rot_y(m, F32(o, 0x30) * PI_F / 180.0f);

        /* widen the circle by the speed */
        for (j = 0; j < 4; j++)
            t[j] -= c[j];
        a = (F32(o, 0x34) + F32(o, 0x28)) / F32(o, 0x34);
        for (j = 0; j < 4; j++)
            t[j] *= a;
        F32(o, 0x34) += F32(o, 0x28);
        for (j = 0; j < 4; j++)
            t[j] += c[j];

        /* turn the matrix round the centre */
        for (j = 0; j < 4; j++)
            t[j] -= c[j];
        for (j = 0; j < 4; j++)
            sw_mat_vec((float *)(o + 0x50 + j * 0x10), &m[0][0], (const float *)(o + 0x50 + j * 0x10));
        for (j = 0; j < 4; j++)
            t[j] += c[j];

        if (U32((u8 *)PS2_PTR(U32(o, 0x14)), 0x48) != 0) {
            F32(o, 0x38) += F32(o, 0x3C);
            if ((float)(int)(TEX_COLS(S32(def, 0x38)) * TEX_ROWS(S32(def, 0x38))) < F32(o, 0x38))
                F32(o, 0x38) = 0.0f;
        }
        F32(o, 0x84) += F32(o, 0x2C);
        F32(o, 0x18) += F32(o, 0x1C);
        if (U32(o, 8) < 0x40)
            U32(o, 8) += 2;
        if (S32(o, 4) == 0)
            U32(o, 4) = 0x3E;
        else
            U32(o, 4) -= 2;
        sw_ring_push(o);
    }

    if (1.0f < F32(o, 0x18)) {
        func_00218FB0(PS2_ADDR(o));
    } else if (F32(o, 0x20) < F32(o, 0x18)) {
        F32(o, 0x40) += F32(o, 0x24);
        for (v = 0; v < 0x40; v++) {
            b = *(u32 *)PS2_PTR(0x70000150);     /* the buffer being built */
            if (b == 0)
                d = S32(o, v * 0x30 + 0x111C) - (int)F32(o, 0x40);
            else
                d = S32(o, v * 0x30 + 0x4FC) - (int)F32(o, 0x40);
            if (d < 0)
                d = 0;
            S32(o, v * 0x30 + *(u32 *)PS2_PTR(0x70000150) * 0xC20 + 0x4FC) = d;
        }
        F32(o, 0x40) -= (float)(int)F32(o, 0x40);
    }
}

/* 0x00219B20, 0xB8 bytes. Whether point `p` falls outside the view: x, y or z of p through the
 * camera's matrix (camera 0x45D2C0 + 0x180) outside [-w, w]. */
int func_00219B20(const float *p)
{
    u8 *cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
    float v[4];

    sw_mat_vec(v, (const float *)(cam + 0x180), p);
    if (v[0] < -v[3] || !(v[0] <= v[3]))
        return 1;
    if (v[1] < -v[3] || !(v[1] <= v[3]))
        return 1;
    if (v[2] < -v[3] || !(v[2] <= v[3]))
        return 1;
    return 0;
}

/* 0x00219BE0, 0x73C bytes. Builds ribbon effect `o`'s draw packet at `p` (at least 3 ring points):
 * the vertex buffer of this frame (ring points as a strip, texture frame cells in u, the frame's
 * rows in v along the strip), a texture set-up, the camera matrices and the effect's own matrix
 * (tilts X/Z, placed between unit nodes 6 and 7 on the ground for node 0x2E, else through the unit
 * node's matrix, or at the centre without a unit), the depth, then a reference to the buffer.
 * Returns the address after the packet. */
u32 *func_00219BE0(u32 *p, u8 *o)
{
    u8 *def = (u8 *)PS2_PTR(U32(o, 0x14));
    int tex = S32(def, 0x38);
    int cols = TEX_COLS(tex), rows = TEX_ROWS(tex);
    int frame = (int)F32(o, 0x38);
    int col = frame % cols, row = frame / cols;
    float u0, v0, u1, v1, dv;
    float m[4][4];
    u8 *buf, *cam, *e, *r;
    u32 n = U32(o, 8), head, k, idx;
    int half, i, z;
    float *nm;

    u0 = (float)col / (float)cols;
    v0 = (float)row / (float)rows;
    u1 = (float)(col + 1) / (float)cols;
    v1 = (float)(row + 1) / (float)rows;
    if (n < 3)
        return p;

    idx = *(u32 *)PS2_PTR(0x70000150);
    buf = o + idx * 0xC20 + 0x4C0;
    half = (int)(n - 2) / 2;
    dv = (v1 - v0) / (float)half;

    for (i = 0; i < 16; i++)
        m[i >> 2][i & 3] = (i % 5 == 0) ? 1.0f : 0.0f;
    if (0.0f < F32(def, 0x50) || F32(def, 0x50) < 0.0f)
        vu0_rot_x(m, F32((u8 *)PS2_PTR(U32(o, 0x14)), 0x50) * PI_F / 180.0f);
    if (0.0f < F32(def, 0x54) || F32(def, 0x54) < 0.0f)
        sw_rot_z(m, F32((u8 *)PS2_PTR(U32(o, 0x14)), 0x54) * PI_F / 180.0f);

    if (U32(o, 0x48) != 0) {
        u8 *unit = (u8 *)PS2_PTR(U32(o, 0x48));

        if (*(u8 *)(o + 0x4C) == 0x2E) {
            /* half way between nodes 6 and 7, on the ground */
            float *a = func_0016A170(unit, 6) + 12, *b = func_0016A170(unit, 7) + 12, h[4];

            for (i = 0; i < 4; i++)
                h[i] = (b[i] - a[i]) * 0.5f;
            a = func_0016A170(unit, 6) + 12;
            for (i = 0; i < 4; i++)
                m[3][i] = h[i] + a[i];
            m[3][1] = func_001F2B70((u8 *)m[3]);
        } else {
            nm = func_0016A170(unit, *(u8 *)(o + 0x4C));
            for (i = 0; i < 4; i++)
                sw_mat_vec(m[i], nm, m[i]);
        }
    }

    /* the strip: ring points, s = column edge, t along the rows */
    head = U32(o, 4);
    for (k = 0; k < U32(o, 8); k++) {
        if (head >= 0x40)
            head = 0;
        r = o + head * 0x10;
        e = buf + k * 0x30;
        U32(e, 0x40) = U32(r, 0xC0);
        U32(e, 0x44) = U32(r, 0xC4);
        U32(e, 0x48) = U32(r, 0xC8);
        F32(e, 0x4C) = 1.0f;
        F32(e, 0x20) = (k & 1) != 0 ? u1 : u0;
        F32(e, 0x24) = v0 + dv * (float)(k >> 1);
        F32(e, 0x28) = 1.0f;
        U32(e, 0x2C) = 0;
        head++;
    }
    *(unsigned long long *)(buf + 0x10) = (unsigned long long)U32(o, 8) | 0x302E400000008000ULL;
    *(unsigned long long *)(buf + 0x18) = 0x412;

    /* texture set-up */
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000002;
    *(unsigned long long *)(p + 4) = 0x1000000000008001ULL;
    *(unsigned long long *)(p + 6) = 0xE;
    *(unsigned long long *)(p + 8) =
        *(unsigned long long *)PS2_PTR(0x0040C3F0 + S32((u8 *)PS2_PTR(U32(o, 0x14)), 0x38) * 8);
    *(unsigned long long *)(p + 10) = 6;
    p[12] = 0x1000000D;
    p[13] = 0;
    p[14] = 0x11000000;
    p[15] = 0x6C0D0000;
    p += 16;

    /* camera matrices, the effect's matrix, depth */
    if (U32(o, 0x48) != 0) {
        z = func_001CC6C0(0, m[3]);
        cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
        for (i = 0; i < 16; i++)
            p[i] = U32(cam, 0x100 + i * 4);
        cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
        for (i = 0; i < 16; i++)
            p[16 + i] = U32(cam, 0xC0 + i * 4);
        for (i = 0; i < 16; i++)
            p[32 + i] = *(u32 *)&m[i >> 2][i & 3];
    } else {
        z = func_001CC6C0(0, (const float *)(o + 0x90));
        cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
        for (i = 0; i < 16; i++)
            p[i] = U32(cam, 0x100 + i * 4);
        cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
        for (i = 0; i < 16; i++)
            p[16 + i] = U32(cam, 0xC0 + i * 4);
        for (i = 0; i < 12; i++)
            p[32 + i] = *(u32 *)&m[i >> 2][i & 3];
        for (i = 0; i < 4; i++)
            p[44 + i] = *(u32 *)PS2_PTR(0x70000030 + i * 4);
    }
    p[48] = z;
    p[49] = z | 0x8000;
    p[50] = 0;
    p[51] = 0x3F800000;                          /* 1.0f */
    p += 52;

    /* the vertex buffer by reference, then the end */
    p[0] = 0x300000C2;
    p[1] = PS2_ADDR(buf);
    p[2] = 0;
    p[3] = 0;
    p[4] = 0x10000000;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0x17000000;
    return p + 8;
}

/* ======================================================================================== */
/* ---- unit group placement, screen effect release ---- */

/* 0x002281B0, 0x164 bytes. Puts the 13 units of `group` (PS2 addresses, 0 = none) on base
 * `base`'s position for the first unit's side (func_00355BD0): same x, z for both position pairs,
 * map cells (/5000) and fine cells (/1000), movement cleared, flag 0x10 at +0x84 set; then
 * func_0028EFC0(0x7496F0). */
void func_002281B0(u32 *group, u8 *base)
{
    float xz[2];
    int x, zz;
    u8 cell[2], fine[2];
    u32 i;
    u8 *u;

    func_00355BD0(base, xz, *((u8 *)PS2_PTR(group[0]) + 0x79));
    x = (int)xz[0];
    zz = (int)xz[1];
    cell[0] = (u8)(x / 5000);
    cell[1] = (u8)(zz / 5000);
    fine[0] = (u8)(x / 1000);
    fine[1] = (u8)(zz / 1000);
    for (i = 0; i < 13; i++) {
        if (group[i] != 0) {
            u = (u8 *)PS2_PTR(group[i]);
            func_001F1910(u);
            F32(u, 0x28) = xz[0];
            F32(u, 0x2C) = xz[1];
            F32(u, 0x30) = xz[0];
            F32(u, 0x34) = xz[1];
            u[0x40] = cell[0];
            u[0x41] = cell[1];
            u[0x42] = 0;
            u[0x43] = 0;
            u[0x46] = fine[0];
            u[0x47] = fine[1];
            U32(u, 0x38) = 0;
            U32(u, 0x3C) = 0;
            U32(u, 0x84) |= 0x10;
            u[0x44] = 0;
            u[0x45] = 0;
            u[0x48] = 0;
            u[0x49] = 0;
            func_001F1A30(u);
            func_00354600(u);
        }
    }
    func_0028EFC0((int *)PS2_PTR(0x007496F0));
}

extern u32 g_0045D4A0;                   /* (small data) the lowest free index */
extern u32 g_0045CDB8;                   /* (small data) the free count */

/* 0x002284E0, 0xA0 bytes, matching. Frees screen effect object `o` (in-use word 0, lowest free index
 * 0x45D4A0, free count 0x45CDB8); a repeating one (+0x38) starts its kind (+0x34, record +0x30)
 * again with func_00228580 while its repeat time (+0x3C, step record +0x2C, end record +0x34) is
 * not over, else its time goes back to 0. */
#pragma push
#pragma opt_common_subs off
void func_002284E0(u8 *o)
{
    u32 def;
    u32 k;

    if (o == 0)
        return;
    U32(o, 0) = 0;
    k = U32(o, 4);
    if (!(g_0045D4A0 < k))
        g_0045D4A0 = k;
    g_0045CDB8 += 1;
    if (U32(o, 0x38) != 0) {
        def = U32(o, 0x30);
        if (F32(o, 0x3C) + F32((u8 *)PS2_PTR(def), 0x2C) < F32((u8 *)PS2_PTR(def), 0x34)) {
            func_00228580(S32(o, 0x34), def);
            F32(o, 0x3C) += F32((u8 *)PS2_PTR(U32(o, 0x30)), 0x2C);
            return;
        }
    }
    F32(o, 0x3C) = 0.0f;
}
#pragma pop

/* ======================================================================================== */
/* ---- field map routes (0x0022A010-0x0022CC00) ----
 *
 * Route work area `pf`: +0x00 map (PS2 address), +0x08 link list, +0x0C sorted list, +0x10 start
 * (x, z), +0x18 goal (x, z), +0x20/+0x24 first branch point / its node, +0x30.. links (0x10 each:
 * next, from node, to node, direction), nodes at +0x70, +0x100, +0x190, +0x220 (0x90 each) and the
 * branch node +0x2B0 (cell, first child, 1, then 0x10-byte children: next, cell entry, 0, 3).
 */

/* Turn table: the next direction from direction d for step kind k (0-10, else none). */
#define RT_TURN(d, k) (*(int *)PS2_PTR(0x00429FD0 + (d) * 0x40 + (k) * 4))
/* The province flag a direction needs (index into the cell's flag bytes +0x18, 0-7, else none). */
#define RT_NEED(d) (*(int *)PS2_PTR(0x0042A290 + (d) * 4))
#define RT_MASK (*(u8 *)PS2_PTR(0x004251F0))

/* The cell record at map cell (x, y bytes), 0 outside the 32 x 32 grid. */
static u32 rt_cell(u8 *map, const u8 *c)
{
    if (c[0] > 0x1F || c[1] > 0x1F)
        return 0;
    return *(u32 *)((u8 *)PS2_PTR(*(u32 *)(map + 4)) + (c[0] + c[1] * 0x20) * 4);
}

/* Map cell (x / 5000, z / 5000) as the two bytes of a u16. */
static u16 rt_cell_xy(const float *p)
{
    u8 c[2];

    c[0] = (u8)((int)p[0] / 5000);
    c[1] = (u8)((int)p[1] / 5000);
    return (u16)(c[0] | c[1] << 8);
}

/* The route query func_0018F1E0 takes (layout of the original's stack record). */
typedef struct {
    u32 side;
    u16 from;
    u16 to;
} RtQuery;

/* 0x0022A010, 0xD0 bytes. Makes branch node `node` for cell record `cell`: one child (after
 * +0x10, linked from +4) per cell entry (0x10 each) with a step of kind `kind` (0 = any) among
 * its four step bytes (+0xC, bit 7 = present, low nibble = kind). */
void func_0022A010(u8 *node, int cell, int kind)
{
    u8 *c = (u8 *)PS2_PTR(cell);
    u8 *link = node + 4, *child = node + 0x10, *e;
    u32 n, i, j;
    int found;
    u8 b;

    U32(node, 0) = cell;
    U32(node, 8) = 1;
    n = *((u8 *)PS2_PTR(U32(c, 0)) + 0x1D);
    for (i = 0; i < n; i++) {
        e = (u8 *)PS2_PTR(U32(c, 4)) + i * 0x10;
        found = 0;
        for (j = 0; j < 4; j++) {
            b = e[0xC + j];
            if ((b & 0x80) == 0)
                break;
            if (kind == 0 || kind == (b & 0xF)) {
                found = 1;
                break;
            }
        }
        if (found) {
            func_00229FA0(child, PS2_ADDR(e));
            U32(link, 0) = PS2_ADDR(child);
            link = child;
            child += 0x10;
        }
    }
    U32(link, 0) = 0;
}

/* 0x0022A0E0, 0x3C bytes. Makes branch node `node` for cell record `cell` with the single child
 * cell entry `entry`. */
void func_0022A0E0(u8 *node, int cell, int entry)
{
    u8 *child = node + 0x10;

    U32(node, 0) = cell;
    U32(node, 8) = 1;
    func_00229FA0(child, entry);
    U32(child, 0) = 0;
    U32(node, 4) = PS2_ADDR(child);
}

/* 0x0022A480, 0x160 bytes. Whether link `link` (+4 edge, +0xC/+0xD point indices) can be used:
 * its first point must be reachable from the start (func_0018D500, remembered in the point's
 * flags +0xC: bit 0 tested, bit 1 reachable), its second must reach the goal (with radius 500).
 * The first usable point of an edge ending at node +0x220 is kept at +0x20/+0x24. */
int func_0022A480(u8 *pf, u8 *link)
{
    u8 *map = (u8 *)PS2_PTR(U32(pf, 0));
    u8 *edge = (u8 *)PS2_PTR(U32(link, 4));
    u8 *a = (u8 *)PS2_PTR(U32(edge, 4)) + link[0xC] * 0x10 + 0x10;
    u8 *b = (u8 *)PS2_PTR(U32(edge, 8)) + link[0xD] * 0x10 + 0x10;
    u32 fa = U32(a, 0xC), fb, key[4];
    float pt[2];

    if ((fa & 1) == 0) {
        pt[0] = F32(PS2_PTR(U32(a, 4)), 0);
        pt[1] = F32(PS2_PTR(U32(a, 4)), 4);
        key[0] = PS2_ADDR(pf + 0x10);
        key[1] = PS2_ADDR(pt);
        key[2] = 0;
        key[3] = 0;                              /* (not set by the original; unused with flags 0) */
        if (func_0018D500(map, key) != 0)
            fa = 2;
        U32(a, 0xC) = fa | 1;
    }
    if ((fa & 2) == 0)
        return 0;

    fb = U32(b, 0xC);
    if (U32(pf, 0x20) == 0 && U32(edge, 8) == PS2_ADDR(pf + 0x220)) {
        U32(pf, 0x20) = U32(a, 4);
        U32(pf, 0x24) = PS2_ADDR(edge);
    }
    if ((fb & 1) == 0) {
        pt[0] = F32(PS2_PTR(U32(b, 4)), 0);
        pt[1] = F32(PS2_PTR(U32(b, 4)), 4);
        key[0] = PS2_ADDR(pt);
        key[1] = PS2_ADDR(pf + 0x18);
        key[2] = 3;
        key[3] = 0x43FA0000;                     /* 500.0f */
        if (func_0018D500(map, key) != 0)
            fb = 2;
        U32(b, 0xC) = fb | 1;
    }
    return (fb & 2) != 0;
}

/* 0x0022A780, 0x17C bytes. Sets up the route nodes for a one-step route `q` (side, from cell,
 * to cell): nodes +0x70/+0x190 on the from cell, +0x100/+0x220 on the to cell, links +0x30
 * (+0x70 -> +0x190), +0x40 (+0x100 -> +0x220, direction `dir`), +0x50 (+0x70 -> +0x220, `dir`,
 * the only one on the list +8), then sorts (func_0022A200, func_00229E50). */
void func_0022A780(u8 *pf, u8 *q, int dir)
{
    u8 *map = (u8 *)PS2_PTR(U32(pf, 0));
    u32 from = rt_cell(map, q + 4);
    u32 to = rt_cell(map, q + 6);

    func_0022A000((u32 *)(pf + 0x70), (int)from);
    func_0022A000((u32 *)(pf + 0x100), (int)to);
    func_0022A000((u32 *)(pf + 0x190), (int)from);
    func_0022A000((u32 *)(pf + 0x220), (int)to);
    func_0022A1F0(pf + 0x30, (int)PS2_ADDR(pf + 0x70), (int)PS2_ADDR(pf + 0x190), 0);
    func_0022A1F0(pf + 0x40, (int)PS2_ADDR(pf + 0x100), (int)PS2_ADDR(pf + 0x220), dir);
    func_0022A1F0(pf + 0x50, (int)PS2_ADDR(pf + 0x70), (int)PS2_ADDR(pf + 0x220), dir);
    U32(pf, 8) = PS2_ADDR(pf + 0x50);
    U32(pf, 0x50) = 0;
    U32(pf, 0xC) = 0;
    func_0022A200((int *)pf, pf + 0x30);
    func_0022A200((int *)pf, pf + 0x40);
    U32(pf, 0xC) = func_00229E50(S32(pf, 0xC), (u8 *)PS2_PTR(0x00229F60));
}

/* 0x0022AF70, 0x448 bytes. Follows route `r` (+8 goal cell, +0xA side, +0xC first cell entry)
 * from its first cell, step by step (func_0018F1E0, at most 0x100 steps), while the direction can
 * turn (table 0x429FD0) and the cells have the province flags the direction needs; where it
 * cannot turn it makes the branch node +0x2B0. Then sets up the start node +0x70 and its links
 * (to the branch node, or to the end nodes +0x220 / +0x190). Returns 0 when nothing came out. */
int func_0022AF70(u8 *pf, u8 *r)
{
    u8 *map = (u8 *)PS2_PTR(U32(pf, 0));
    u16 goal = *(u16 *)(r + 8);
    u16 first, next;
    u32 kind, steps = 0;
    int dir = 0, built = 0, ok, t;
    RtQuery q;
    u32 c;
    u8 mask;

    first = *(u16 *)((u8 *)PS2_PTR(U32(r, 0xC)) + 8);
    q.side = r[0xA];
    q.from = first;
    q.to = goal;
    ok = func_0018F1E0(map, &q, &next, &kind);
    if (ok != 0) {
        mask = RT_MASK;
        for (;;) {
            int need = RT_NEED(dir);

            if (steps >= 0x100)
                return 0;
            c = rt_cell(map, (u8 *)&q.from);
            if (need >= 0 && need < 8 && (mask & *((u8 *)PS2_PTR(c) + need + 0x18)) == 0) {
                ok = 0;
                break;
            }
            t = RT_TURN(dir, kind);
            if (t < 0 || t >= 11) {
                func_0022A010(pf + 0x2B0, (int)c, (int)kind);
                built = 1;
                break;
            }
            if (next != goal)
                dir = t;
            q.from = next;
            if (next == goal)
                break;
            steps++;
            ok = func_0018F1E0(map, &q, &next, &kind);
            if (ok == 0)
                break;
        }
    }

    if (!built) {
        if (ok != 0) {
            func_0022A000((u32 *)(pf + 0x190), (int)rt_cell(map, (u8 *)&q.from));
            func_0022A000((u32 *)(pf + 0x220), (int)rt_cell(map, (u8 *)&q.to));
        } else {
            if (kind == 0)
                return 0;
            func_0022A010(pf + 0x2B0, (int)rt_cell(map, (u8 *)&q.from), (int)kind);
            built = 1;
        }
    }

    U32(pf, 8) = 0;
    func_0022A0E0(pf + 0x70, (int)rt_cell(map, (u8 *)&first), S32(r, 0xC));
    if (built) {
        U32(pf, 0x30) = U32(pf, 8);
        U32(pf, 8) = PS2_ADDR(pf + 0x30);
        func_0022A1F0(pf + 0x30, (int)PS2_ADDR(pf + 0x70), (int)PS2_ADDR(pf + 0x2B0), dir);
        U32(pf, 0xC) = 0;
    } else {
        U32(pf, 0x30) = U32(pf, 8);
        U32(pf, 8) = PS2_ADDR(pf + 0x30);
        func_0022A1F0(pf + 0x30, (int)PS2_ADDR(pf + 0x70), (int)PS2_ADDR(pf + 0x220),
                      RT_TURN(dir, kind));
        U32(pf, 0x40) = U32(pf, 8);
        U32(pf, 8) = PS2_ADDR(pf + 0x40);
        func_0022A1F0(pf + 0x40, (int)PS2_ADDR(pf + 0x70), (int)PS2_ADDR(pf + 0x190), dir);
        U32(pf, 0xC) = 0;
    }
    return 1;
}

/* 0x0022C370, 0x320 bytes. Plans route `r` on map `map` from point `from` to point `to` (x, z):
 * straight when both are in one cell, or one step apart, and nothing is in the way (radius 500,
 * func_0022B800); else builds the route nodes in a work area (one cell func_0022A6B0, no step
 * func_0022A900, one step func_0022A780, longer ones func_0022A9D0 when the cell has the
 * province flag the first direction needs) and finishes with func_0022B3C0. */
int func_0022C370(u8 *map, u8 *r, float *from, float *to)
{
    unsigned long long area[0xBD8 / 8];
    u8 *pf = (u8 *)area;
    u16 cf = rt_cell_xy(from), ct = rt_cell_xy(to);
    u16 next;
    u32 kind, key[4], c;
    RtQuery q;
    int need;

    U32(pf, 0) = PS2_ADDR(map);
    U32(pf, 4) = 0;
    F32(pf, 0x10) = from[0];
    F32(pf, 0x14) = from[1];
    F32(pf, 0x18) = to[0];
    F32(pf, 0x1C) = to[1];

    key[0] = PS2_ADDR(from);
    key[1] = PS2_ADDR(to);
    key[2] = 1;
    key[3] = 0x43FA0000;                         /* 500.0f */

    if (cf == ct) {
        if (func_0018D500(map, key) != 0) {
            func_0022B800((unsigned long long *)r, (unsigned long long *)to);
            return 1;
        }
        func_0022A6B0((int)PS2_ADDR(pf), (int)PS2_ADDR(&cf));
        return func_0022B3C0(pf, (unsigned long long *)r);
    }

    q.side = r[10];
    q.from = cf;
    q.to = ct;
    if (func_0018F1E0(map, &q, &next, &kind) == 0) {
        if (kind == 0)
            return 0;
        func_0022A900((int)PS2_ADDR(pf), (int)PS2_ADDR(&cf), kind);
        return func_0022B3C0(pf, (unsigned long long *)r);
    }
    if (next == ct) {
        if (func_0018D500(map, key) != 0) {
            func_0022B800((unsigned long long *)r, (unsigned long long *)to);
            return 1;
        }
        func_0022A780(pf, (u8 *)&q, (int)kind);
        return func_0022B3C0(pf, (unsigned long long *)r);
    }
    c = rt_cell(map, (u8 *)&cf);
    need = RT_NEED(kind);
    if (need >= 0 && need < 8 && (RT_MASK & *((u8 *)PS2_PTR(c) + need + 0x18)) == 0)
        return 0;
    if (func_0022A9D0(pf, (u8 *)&q, &next, (int)kind) == 0)
        return 0;
    return func_0022B3C0(pf, (unsigned long long *)r) != 0;
}

/* 0x0022C950, 0x84 bytes. The distance between points a and b in the (x, z) plane (two floats
 * each). */
float func_0022C950(const float *a, const float *b)
{
    float dx = a[0] - b[0], dz = a[1] - b[1];

    return sqrtf(dx * dx + dz * dz);
}

/* 0x0022C9E0, 0x224 bytes. The next point of a route after cell entry `link` (PS2 address, +8 its
 * cell) toward direction byte *dir (low nibble, high nibble): unless the cell is blocked (bit
 * array map + 0xA0 by cell record index, records 0x88 bytes from map + 0x50), the step table
 * (map + 0xF4, 0x80 bytes per entry) gives the step (bit 0 = possible, bits 1-3 = which of the
 * entry's step bytes); the step function (table 0x42A2E0) moves to the next cell, whose entry
 * (bits 4-6 of the step byte) goes to out[0] and that index to byte 6 of out. Returns 1 then,
 * else 0. */
int func_0022C9E0(u8 *map, int link, u8 *dir, int *out)
{
    u8 *l = (u8 *)PS2_PTR(link);
    u16 cell_xy = *(u16 *)(l + 8), pos;
    u32 cell = rt_cell(map, (u8 *)&cell_xy);
    u8 *cr = (u8 *)PS2_PTR(cell);
    u8 *base = (u8 *)PS2_PTR(U32(cr, 0));
    u32 idx = (u32)((link - S32(cr, 4)) / 16) & 0xFF;
    u32 k = (u32)(((int)cell - S32(map, 0x50)) / 0x88) & 0xFF;
    u32 row = *(u16 *)(base + 0x1E) + idx;
    u8 b, *e;
    u32 step, next;
    int (*fn)(u8 *, u8 *, u8 *, int);

    if (((map[0xA0 + (k >> 3)] >> (k & 7)) & 1) != 0)
        return 0;
    b = *((u8 *)PS2_PTR(U32(map, 0xF4)) + row * 0x80 + (*dir & 0xF) * 8 + (*dir >> 4));
    if ((b & 1) == 0)
        return 0;

    pos = *(u16 *)(base + 4);
    e = l + ((b >> 1) & 7) + 0xC;
    step = e[0] & 0xF;
    fn = (int (*)(u8 *, u8 *, u8 *, int))PS2_FUNC(*(u32 *)PS2_PTR(0x0042A2E0 + step * 8));
    if (fn(map, (u8 *)&pos, (u8 *)&pos, *(int *)PS2_PTR(0x0042A2E4 + step * 8)) == 0)
        next = 0;
    else
        next = rt_cell(map, (u8 *)&pos);
    *((u8 *)out + 6) = (e[0] >> 4) & 7;
    out[0] = S32(PS2_PTR(next), 4) + *((u8 *)out + 6) * 0x10;
    return 1;
}
