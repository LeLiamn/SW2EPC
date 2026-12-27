/*
 * trail_box_hits.c - weapon trail vertices, stage unit box tests (walls, slopes, sparks), the
 * camera blend steps of the battle intro, a model-cache request wrapper and a GS sprite quad.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TRAIL_BOX_HITS_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);

/* Callees not in sw2e_protos.h (arguments from what their code reads). */
void func_002E4AD0(int which, float *out);       /* writes a point (vec4) to out */

extern u32 g_00442D20[8];                         /* the wall and corner tests (code addresses) */

#define SP(o) ((u8 *)PS2_PTR(0x70000000 + (o)))
#define SPF(o) (*(float *)SP(o))
#define SPU(o) (*(u32 *)SP(o))

/* A float from its bit pattern (constants the original keeps as words). */
static float bits_f(u32 b)
{
    union { u32 u; float f; } c;

    c.u = b;
    return c.f;
}

/* m (four columns of four) times v, into out (out may not alias m; it may alias v). */
static void g09_mat_vec(float *out, const float *m, const float *v)
{
    float t[4];
    int k;

    for (k = 0; k < 4; k++)
        t[k] = m[k] * v[0] + m[4 + k] * v[1] + m[8 + k] * v[2] + m[12 + k] * v[3];
    for (k = 0; k < 4; k++)
        out[k] = t[k];
}

static void copy_qword(void *dst, const void *src)
{
    u32 *d = (u32 *)dst;
    const u32 *s = (const u32 *)src;
    int k;

    for (k = 0; k < 4; k++)
        d[k] = s[k];
}

/* ---------------------------------------------------------------------------------------- */
/* Weapon trails. Record (hypotheses): +0 u64 mask of the live points, +9 point count, +0xA live
 * count, +0xB buffer in use, +0x10 still emitting?, +0x14 / +0x18 PS2 addresses of the colour
 * tables, +0x20 / +0x30 the two edge points (local), +0x40 two buffers of 0xBC0 bytes: two
 * qwords of header then 62 vertices of three qwords (ST, RGBA, XYZW). */

#define TR_MASK(t) (*(unsigned long long *)(t))
#define TR_VTX(buf, i) ((buf) + 0x20 + (i) * 0x30)
#define TR_XYZ(buf, i) ((float *)(TR_VTX(buf, i) + 0x20))

/* The edge point v through m, divided by its w (all four components). */
static void tr_project(float *out, const float *m, const float *v)
{
    float r;
    int k;

    g09_mat_vec(out, m, v);
    r = 1.0f / out[3];
    for (k = 0; k < 4; k++)
        out[k] = out[k] * r;
}

/* 0x00208980, 0x670 bytes. Moves a weapon trail one step with matrix `m` and colour `colour`
 * (0-6): flips to the other vertex buffer, shifts the old points ten places (mask too), puts the
 * edge points (+0x20, +0x30) projected at vertices 0/1, fills 2-9 with them and 12-19 with a
 * curve through vertices 0/1, 10/11, 20/21, 30/31 (weights at 0x733510); on the first step all
 * 62 vertices take the new points. Then counts the live points, copies the colour into vertex
 * 0 and sets the s coordinates (i/2 over count/2). */
void func_00208980(u8 *trail, void *m, int colour)
{
    const float *mat = (const float *)m;
    u8 *buf, *old;
    int b, i, j, k, n;

    if (trail == 0 || m == 0)
        return;
    if ((u32)colour < 7) {
        *(u32 *)(trail + 0x14) = 0x0040D040 + colour * 0x40;
        *(u32 *)(trail + 0x18) = 0x0040D200 + colour * 0x10;
    } else {
        *(u32 *)(trail + 0x14) = 0x0040D040;
        *(u32 *)(trail + 0x18) = 0x0040D200;
    }
    trail[0xB] = (trail[0xB] + 1) & 1;
    b = trail[0xB];
    TR_MASK(trail) = TR_MASK(trail) << 10;
    buf = trail + 0x40 + b * 0xBC0;
    old = trail + 0x40 + (b ^ 1) * 0xBC0;

    if (trail[9] == 0) {
        trail[9] = 2;
        TR_MASK(trail) |= 1;
        TR_MASK(trail) |= 2;
        tr_project(TR_XYZ(buf, 0), mat, (const float *)(trail + 0x20));
        tr_project(TR_XYZ(buf, 1), mat, (const float *)(trail + 0x30));
        for (i = 2; i < 62; i += 2) {
            copy_qword(TR_XYZ(buf, i), TR_XYZ(buf, 0));
            copy_qword(TR_XYZ(buf, i + 1), TR_XYZ(buf, 1));
        }
    } else {
        n = trail[9] + 10;
        if (n > 62)
            n = 62;
        trail[9] = n;
        if (*(u32 *)(trail + 0x10) != 0) {
            for (i = 0; i < 10; i++)
                TR_MASK(trail) |= 1ULL << i;
        }
        copy_qword(TR_XYZ(buf, 10), TR_XYZ(old, 0));
        copy_qword(TR_XYZ(buf, 11), TR_XYZ(old, 1));
        for (i = 20, j = 10; i < 62; i++, j++)
            copy_qword(TR_XYZ(buf, i), TR_XYZ(old, j));
        tr_project(TR_XYZ(buf, 0), mat, (const float *)(trail + 0x20));
        tr_project(TR_XYZ(buf, 1), mat, (const float *)(trail + 0x30));
        for (i = 2; i < 10; i++)
            copy_qword(TR_XYZ(buf, i), TR_XYZ(buf, i & 1));
        for (i = 12; i < 20; i++) {
            const float *w = (const float *)PS2_PTR(0x00733510 + ((i - 12) >> 1) * 0x10);
            const float *p0 = TR_XYZ(buf, i & 1);
            const float *p1 = TR_XYZ(buf, (i & 1) + 10);
            const float *p2 = TR_XYZ(buf, (i & 1) + 20);
            const float *p3 = TR_XYZ(buf, (i & 1) + 30);
            float *out = TR_XYZ(buf, i);

            for (k = 0; k < 3; k++)
                out[k] = p0[k] * w[0] + p1[k] * w[1] + p2[k] * w[2] + p3[k] * w[3];
        }
    }

    trail[0xA] = 0;
    for (i = 0; i < 62; i++) {
        if ((TR_MASK(trail) & (1ULL << i)) != 0)
            trail[0xA]++;
    }
    func_00118AC0((u32 *)(buf + 0x30), (u8 *)PS2_PTR(*(u32 *)(trail + 0x18)), 0x10);
    n = trail[9];
    if (n != 0) {
        float step = 1.0f / (float)(n >> 1);

        for (i = 0; i < trail[9]; i++)
            *(float *)TR_VTX(buf, i) = step * (float)(i / 2);
    }
}

/* 0x00209190, 0x17C bytes. The two points a weapon trail follows for player `player`'s unit
 * and trail kind `c` (node pairs at 0x429A80): `a` = the first node's position; `b` = the
 * second node's position, or 10 units along its x axis for nodes 6, 7, 0x12 and 0x13. */
void func_00209190(float *a, float *b, u8 player, int c)
{
    static const float tip[4] = { 10.0f, 0.0f, 0.0f, 1.0f };
    void *u = PS2_PTR(0x00574DE0 + player * 0x630);
    const u8 *pair = (const u8 *)PS2_PTR(0x00429A80 + (c & 0xFF) * 2);
    u32 node = pair[1];
    float *m;
    int k;

    m = func_0016A170(u, pair[0]);
    for (k = 0; k < 4; k++)
        a[k] = m[12 + k];
    m = func_0016A170(u, pair[1]);
    if (node == 0x12 || node == 0x13 || node - 6 < 2) {
        g09_mat_vec(b, m, tip);
    } else {
        for (k = 0; k < 4; k++)
            b[k] = m[12 + k];
    }
}

/* ---------------------------------------------------------------------------------------- */
/* Stage unit boxes (0x20 bytes: low corner, high corner). Moving record `q` (hypotheses): +0 /
 * +4 PS2 addresses of the start and end positions, +8 the actor (PS2 address), +0xC radius, +0x10
 * / +0x14 floor heights, +0x18 flags, +0x20 hit position, +0x30 hit normal. */

#define Q_POS(q, o) ((float *)PS2_PTR(*(u32 *)((q) + (o))))

/* Box `b` grown by r on x and z, into g (8 floats). */
static void box_grow(float *g, const float *b, float r)
{
    int k;

    for (k = 0; k < 8; k++)
        g[k] = b[k];
    g[0] -= r;
    g[2] -= r;
    g[4] += r;
    g[6] += r;
}

/* Whether p is strictly inside box b. */
static int box_inside(const float *p, const float *b)
{
    return p[0] < b[4] && p[1] < b[5] && p[2] < b[6] && b[0] < p[0] && b[1] < p[1] && b[2] < p[2];
}

/* 0x002093E0, 0x1F0 bytes. Slope side `side` (0 +x, 1 +z, 2 -x, 3 -z) of box `box` under the
 * start position of `q`: the height there; if it is below +0x10, with flag 1 it becomes the
 * floor (+0x10, bit 0 of +0x18) with the slope's normal at +0x30, and with flag 2 it is kept at
 * +0x14 and the result is 1. */
int func_002093E0(u8 *q, float *box, int side, int flags)
{
    float *p = Q_POS(q, 0);
    float dy = box[5] - box[1];
    float n[4], t, h, len, r;

    n[1] = box[0] - box[4];
    n[3] = 1.0f;
    if (side == 0) {
        n[0] = dy;
        n[2] = 0.0f;
        t = (box[4] - p[0]) / (box[0] - box[4]);
    } else if (side == 1) {
        n[0] = 0.0f;
        n[2] = dy;
        t = (box[6] - p[2]) / (box[2] - box[6]);
    } else if (side == 2) {
        n[0] = -dy;
        n[2] = 0.0f;
        t = (p[0] - box[0]) / (box[0] - box[4]);
    } else {
        n[0] = 0.0f;
        n[2] = -dy;
        t = (p[2] - box[2]) / (box[2] - box[6]);
    }
    h = (0.0f + box[5]) + t * dy;
    if (h < *(float *)(q + 0x10)) {
        if (flags & 1) {
            float *out = (float *)(q + 0x30);

            *(float *)(q + 0x10) = h;
            q[0x18] |= 1;
            len = SW2E_NZ(sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]));
            r = 1.0f / len;
            out[0] = n[0] * r;
            out[1] = n[1] * r;
            out[2] = n[2] * r;
            out[3] = 0.0f;
        }
        if (flags & 2) {
            *(float *)(q + 0x14) = h;
            return 1;
        }
    }
    return 0;
}

/* 0x0020A970, 0x18C bytes. Pushes `q` (radius at least 0.1, no blocking flags) out of box
 * `box` when its end position is inside the box grown by the radius: the wall it crosses
 * (func_0020A7E0) is resolved by func_002E1A20 with the box sizes plus 0.2 and both boxes in
 * the scratchpad (0x70000710..0x7000071C). */
void func_0020A970(u8 *q, u8 *box, int side)
{
    float *b = (float *)box;
    float g[8];
    float r = *(float *)(q + 0xC);

    if (!(0.1f <= r))
        return;
    if ((*(u32 *)(q + 0x18) & 0x80FF) != 0)
        return;
    box_grow(g, b, r);
    if (!box_inside(Q_POS(q, 4), g))
        return;
    if (func_0020A7E0((int *)q, b, side) == 8)
        return;
    SPF(0x710) = 0.2f + (b[4] - b[0]);
    SPF(0x714) = 0.2f + (b[6] - b[2]);
    SPU(0x718) = PS2_ADDR(b);
    SPU(0x71C) = PS2_ADDR(g);
    func_002E1A20(q);
}

/* 0x0020AB00, 0x238 bytes. The same for a solid box: in mode 2 (settings +0x58) a player's
 * actor standing inside it sets 0x5BD744; the wall `q` crosses is resolved by its test in the
 * table at 0x442D20, and once more with the box grown by 0.1 when flag 0x4000 is set. */
void func_0020AB00(u8 *q, u8 *box, int side)
{
    float *b = (float *)box;
    float g[8];
    int s;

    if (*(int *)PS2_PTR(0x00669DB8) == 2 && *(u32 *)(q + 8) != 0
        && *((u8 *)PS2_PTR(*(u32 *)(q + 8)) + 0x14E) < 2) {
        if (box_inside(Q_POS(q, 0), b))
            *(u8 *)PS2_PTR(0x005BD744) = 1;
    }
    s = func_0020A7E0((int *)q, b, side);
    if (s == 8)
        return;
    box_grow(g, b, *(float *)(q + 0xC));
    SPF(0x710) = 0.2f + (b[4] - b[0]);
    SPF(0x714) = 0.2f + (b[6] - b[2]);
    SPU(0x718) = PS2_ADDR(b);
    SPU(0x71C) = PS2_ADDR(g);
    ((int (*)(u8 *))PS2_FUNC(g_00442D20[s]))(q);
    if ((*(u32 *)(q + 0x18) & 0x4000) != 0) {
        box_grow(g, b, 0.1f);
        SPU(0x718) = PS2_ADDR(g);
        SPU(0x71C) = PS2_ADDR(g);
        ((int (*)(u8 *))PS2_FUNC(g_00442D20[s]))(q);
    }
}

/* 0x0020B600, 0x198 bytes. Tests `q` against the func_00207D80(*kind) boxes from `box` (only
 * for an actor and without blocking flags): actor kind 0x3C uses func_0020B410, others
 * func_0020AD40; a hit (+0x18 byte set) throws a spark 30 units along the direction at
 * 0x700006F0 from the hit position, 30 above the box top, and clears the hit. Returns the box
 * after the last one. */
u8 *func_0020B600(u8 *q, u8 *box, u16 *kind)
{
    u32 n = func_00207D80(*kind);
    u32 i;
    int k;

    if ((*(u32 *)(q + 0x18) & 0x80FF) != 0 || *(u32 *)(q + 8) == 0)
        return box + n * 0x20;
    for (i = 0; i < n; i++, box += 0x20) {
        if (*(int *)((u8 *)PS2_PTR(*(u32 *)(q + 8)) + 0x118) == 0x3C)
            func_0020B410(q, box);
        else
            func_0020AD40(q, box);
        if (q[0x18] != 0) {
            const float *d = (const float *)SP(0x6F0);
            const float *c = (const float *)(q + 0x20);
            u8 *bank = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2FC) + 0x1F48);
            float pos[4];
            u8 *o;

            for (k = 0; k < 4; k++)
                pos[k] = d[k] * 30.0f + c[k];
            pos[1] = 30.0f + *(float *)(box + 0x14);
            o = func_00177ED0();
            if (o != 0) {
                func_001ACA70(o, bank, pos, (float *)SP(0x130), 0);
                *(u16 *)(o + 0x96) = func_0027E460(0);
                *(u32 *)(q + 0x18) = 0;
                *(float *)(q + 0x14) = 1.0f;
            }
        }
    }
    return box;
}

/* 0x0020C4D0, 0x310 bytes. Marks `q` (flag 0x10, position copied to +0x20) when its start
 * position, or its end position unless bit 0 of 0x70000708 is set, lies inside one of the boxes
 * of the parts in place (+0x5C) of stage unit `u`; parts of kind 4 (or a unit of kind 4) are
 * skipped. The original also builds the boxes grown by the radius but never reads them. */
void func_0020C4D0(u8 *q, u8 *u)
{
    u8 *shape = func_001FF140(*(u16 *)(u + 0x54));
    u32 parts = *(u32 *)(u + 0x5C);
    u8 *part = shape + 0x30;
    float *box = (float *)PS2_PTR(*(u32 *)SP(0x1D4)) + *(u16 *)(u + 0x56) * 8;
    u32 i, j, n;

    for (i = 0; i < *(u16 *)(shape + 4); i++) {
        if ((parts & (1u << (i & 31))) != 0) {
            n = func_00207D80(*(u16 *)part);
            if (u[0x5B] == 4 || part[8] == 4) {
                box += n * 8;
            } else {
                for (j = 0; j < n; j++, box += 8) {
                    int start_only = *SP(0x708) & 1;
                    float *p = Q_POS(q, 0);

                    if (box_inside(p, box)) {
                        *(u32 *)(q + 0x18) |= 0x10;
                        copy_qword(q + 0x20, p);
                    }
                    if (!start_only) {
                        p = Q_POS(q, 4);
                        if (box_inside(p, box)) {
                            *(u32 *)(q + 0x18) |= 0x10;
                            copy_qword(q + 0x20, p);
                        }
                    }
                }
            }
        }
        part = func_001FF230(part);
    }
}

/* ---------------------------------------------------------------------------------------- */

extern u32 g_0073C484[];                 /* the model files (PS2 addresses) */
extern int g_0073C790[];                 /* the model file asked for */
extern u8 g_0073C799[];                  /* its priority */

/* 0x0020E740, 0x6C bytes, matching. Runs func_0020E5C0(a, b, c), then asks for model file `model` with
 * priority `v` (0x73C790 / 0x73C799) when its slot (0x73C484) is empty or holds a higher value. */
void func_0020E740(int a, int b, int c, int model, u32 v)
{
    u32 e;

    func_0020E5C0(a, b, c);
    e = g_0073C484[model];
    if (e == 0 || v < *(u32 *)PS2_PTR(e)) {
        g_0073C790[0] = model;
        g_0073C799[0] = (u8)v;
    }

}

/* 0x0020EFF0, 0x4C bytes. Runs down a timer (+0x20) by `step`, not below 0, and scales the
 * vector at +0x10 by it into +0. */
void func_0020EFF0(float step, u8 *p)
{
    float *f = (float *)p;
    float v = f[8] - step;

    f[8] = v;
    if (v > 0.0f) {
        f[8] = v;
    } else {
        v = 0.0f;
        f[8] = v;
    }
    v4_scale(f, f + 4, v);
}

/* 0x0020F1D0, 0x24C bytes. Builds a sprite quad packet (func_00105B40 kind `kind`, sent by
 * func_00105C90): Q 1.0 and RGBA words, texture coordinates from u and v ((u,u), (v,u), (u,v),
 * (v,v)), and the four corners `quad` (x, y pairs) moved by `off` as GS XYZ (12.4 fixed, x +
 * 0x7000, y halved + 0x7900, z 0). */
void func_0020F1D0(float u, float v, float *off, float *quad, int kind)
{
    u8 *p = func_00105B40((unsigned long long)kind, 1);
    union { float f; u32 u; } cu, cv;
    unsigned long long su, sv;
    int k;

    cu.f = u;
    cv.f = v;
    su = cu.u;
    sv = cv.u;
    for (k = 0; k < 4; k++)
        *(unsigned long long *)(p + 0x20 + k * 0x18) = 0x3F80000080000000ULL;
    *(unsigned long long *)(p + 0x28) = su | (su << 32);
    *(unsigned long long *)(p + 0x40) = sv | (su << 32);
    *(unsigned long long *)(p + 0x58) = su | (sv << 32);
    *(unsigned long long *)(p + 0x70) = sv | (sv << 32);
    for (k = 0; k < 4; k++) {
        int x = (int)((off[0] + quad[k * 2]) * 16.0f);
        int y = (int)((off[1] + quad[k * 2 + 1]) * 16.0f);
        long long xx = (long long)(x + 0x7000);
        long long yy = (long long)((y >> 1) + 0x7900);

        *(unsigned long long *)(p + 0x30 + k * 0x18) = (unsigned long long)(xx | (yy << 16));
    }
    func_00105C90(p);
}

/* 0x0020F690, 0x390 bytes. Adds the sky/sun? flare packet to the VIF list (0x70000158) for
 * the current camera (0x45D2C0): the point from func_002E4AD0 (1 for the second view mode) is
 * projected with the view rows (x scaled 4, y scaled 7); when it falls inside the frame, the
 * count at 0x45D464 is below 5 and func_00190610 accepts it, a DMA/VIF packet with the camera matrices
 * (+0x100, +0xC0), the point, +0x1C0/+0x1D0, +0x210 and the colour words of entry 0x73D500
 * (0xE0 each, index 0x70000150) is written. Not in modes 2 and 3 or with setting bit 0x669F60&2. */
void func_0020F690(void)
{
    u32 *w = (u32 *)PS2_PTR(SPU(0x158));
    u8 *ent = (u8 *)PS2_PTR(0x0073D500 + *(int *)SP(0x150) * 0xE0);
    int mode = *(int *)PS2_PTR(0x00669DB8);
    float pt[4], m[16], r[16], v[4];
    u8 *cam;
    int i, out;

    if (mode == 2 || mode == 3 || (*(u32 *)PS2_PTR(0x00669F60) & 2) != 0)
        return;
    if (*(int *)PS2_PTR(0x0045D378) == 1)
        func_002E4AD0(1, pt);
    else
        func_002E4AD0(0, pt);
    cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
    for (i = 0; i < 16; i++)
        m[i] = *(float *)(cam + 0x40 + i * 4);
    m[0] = m[0] * 4.0f;
    m[5] = m[5] * 7.0f;
    for (i = 0; i < 4; i++)
        g09_mat_vec(r + i * 4, m, (const float *)(cam + i * 0x10));
    g09_mat_vec(v, r, pt);
    if (v[0] < -v[3] || v[0] > v[3])
        out = 1;
    else if (v[1] < -v[3] || v[1] > v[3])
        out = 1;
    else
        out = 0;
    if (!out && *(int *)PS2_PTR(0x0045D464) < 5
        && func_00190610(PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x1C0), 0x2000) != 0) {
        cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
        w[0] = 0x30000003;
        w[1] = 0x0073D6C0;
        w[2] = 0x13000000;
        w[3] = 0x51000003;
        w[4] = 0x50000000;
        w[5] = 0x003FD770;
        w[6] = 0x13000000;
        w[7] = 0;
        w[8] = 0x1000000D;
        w[9] = 0;
        w[10] = 0x13000000;
        w[11] = 0x6C0D0000;
        for (i = 0; i < 4; i++)
            copy_qword(&w[12 + i * 4], cam + 0x100 + i * 0x10);
        for (i = 0; i < 4; i++)
            copy_qword(&w[28 + i * 4], cam + 0xC0 + i * 0x10);
        copy_qword(&w[44], pt);
        copy_qword(&w[48], cam + 0x1C0);
        copy_qword(&w[52], cam + 0x1D0);
        w[56] = *(u32 *)(cam + 0x210);
        for (i = 0; i < 7; i++)
            w[57 + i] = *(u32 *)(ent + 0xC4 + i * 4);
        w[64] = 0x30000032;
        w[65] = 0x0073D6F0;
        w[66] = 0;
        w[67] = 0;
        w[68] = 0x10000000;
        w[69] = 0;
        w[70] = 0;
        w[71] = 0x14000000;
        w += 0x48;
    }
    SPU(0x158) = PS2_ADDR(w);
}

/* ---------------------------------------------------------------------------------------- */
/* Camera point blends: six (or four) arrays of 30 vec4 (current at 0x73EDB0 + j*0x1E0, steps
 * at 0x73F8F0 + j*0x1E0), per point a timer 0x73E160, a flag 0x7404B0 and a rate 0x73E0E0. */

#define CAM_CUR(j, i) ((float *)PS2_PTR(0x0073EDB0 + (j) * 0x1E0 + (i) * 0x10))
#define CAM_STEP(j, i) ((float *)PS2_PTR(0x0073F8F0 + (j) * 0x1E0 + (i) * 0x10))

static void cam_point_start(int i, u32 rate)
{
    *(float *)PS2_PTR(0x0073E160 + i * 4) = 0.0f;
    *(int *)PS2_PTR(0x007404B0 + i * 4) = 1;
    *(u32 *)PS2_PTR(0x0073E0E0 + i * 4) = rate;
}

/* 0x00217C40, 0x238 bytes. Starts camera set `k` of the intro table (0x45D460, 0x70 each):
 * keeps its kind (+0xA0) at 0x669FA4 / 0x45D48C and `k` at 0x45D488, switches func_002E6A60 on
 * for kinds 2-3 (off otherwise), and sets points 0-4 to move to its six vectors (+0xB0..) at
 * rate ~1/75. */
void func_00217C40(int k)
{
    u8 *base = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D460)) + k * 0x70;
    int kind = *(int *)(base + 0xA0);
    int i, j, l;

    *(int *)PS2_PTR(0x0045D488) = k;
    *(int *)PS2_PTR(0x00669FA4) = kind;
    *(int *)PS2_PTR(0x0045D48C) = kind;
    if ((u32)(kind - 2) < 2) {
        func_002E6A60(1);
        func_002E73B0();
    } else if (func_002E6A50() != 0) {
        func_002E6A60(0);
    }
    for (i = 0; i < 5; i++) {
        float rate;

        cam_point_start(i, 0x3C5A740E);
        rate = *(float *)PS2_PTR(0x0073E0E0 + i * 4);
        for (j = 0; j < 6; j++) {
            const float *src = (const float *)(base + 0xB0 + j * 0x10);
            const float *cur = CAM_CUR(j, i);
            float *step = CAM_STEP(j, i);

            for (l = 0; l < 4; l++)
                step[l] = (src[l] - cur[l]) * rate;
        }
    }
}

/* 0x002181A0, 0x1AC bytes. Starts camera set `k` (0x40 each from +0x180 of the intro table) for
 * side `side` (kept at 0x45D480 + side*4): points 10-19 (side 0) or 20-29 move their four
 * vectors toward it at rate ~1/15 (point index table 0x40DA40 gives which current point the
 * step starts from). */
void func_002181A0(int side, int k)
{
    u8 *base = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D460)) + k * 0x40;
    float rate = bits_f(0x3D888888);
    int i, j, l, lo, hi, from;

    *(int *)PS2_PTR(0x0045D480 + side * 4) = k;
    if (side == 0) {
        lo = 10;
        hi = 20;
    } else {
        lo = 20;
        hi = 30;
    }
    for (i = lo; i < hi; i++) {
        cam_point_start(i, 0x3D888888);
        from = *(int *)PS2_PTR(0x0040DA40 + i * 4);
        for (j = 0; j < 4; j++) {
            const float *src = (const float *)(base + 0x180 + j * 0x10);
            const float *cur = CAM_CUR(j, from);
            float *step = CAM_STEP(j, i);

            for (l = 0; l < 4; l++)
                step[l] = (src[l] - cur[l]) * rate;
        }
    }
}

/* 0x00218350, 0x178 bytes. Sends points 10-19 (side 0) or 20-29 of side `side` back toward the
 * current points the table 0x40DA40 names, at rate ~1/15. */
void func_00218350(int side)
{
    float rate = bits_f(0x3D888888);
    int i, j, l, lo, hi, from;

    if (side == 0) {
        lo = 10;
        hi = 20;
    } else {
        lo = 20;
        hi = 30;
    }
    for (i = lo; i < hi; i++) {
        cam_point_start(i, 0x3D888888);
        from = *(int *)PS2_PTR(0x0040DA40 + i * 4);
        for (j = 0; j < 4; j++) {
            const float *src = CAM_CUR(j, from);
            const float *cur = CAM_CUR(j, i);
            float *step = CAM_STEP(j, i);

            for (l = 0; l < 4; l++)
                step[l] = (src[l] - cur[l]) * rate;
        }
    }
}
