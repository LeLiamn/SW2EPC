/*
 * trail_box_hits.c - weapon trail vertices, stage unit box tests (walls, slopes, sparks), the
 * camera blend steps of the battle intro, a model-cache request wrapper and a GS sprite quad.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TRAIL_BOX_HITS_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027E460
int func_0027E460(int k);                         /* (the original caller masks nothing) */
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);

/* Callees not in sw2e_protos.h (arguments from what their code reads). */
void func_002E4AD0(int which, float *out);       /* writes a point (vec4) to out */

#ifdef SW2E_PC
extern u32 g_00442D20[8];                         /* the wall and corner tests (code addresses) */
#define WALL_TEST(s, q) (((int (*)(u8 *))PS2_FUNC(g_00442D20[s]))(q))
#else
extern int (*const g_00442D20[8])(u8 *);          /* the wall and corner tests */
#define WALL_TEST(s, q) (g_00442D20[s](q))
#endif

#define SP(o) ((u8 *)PS2_PTR(0x70000000 + (o)))
#define SPF(o) (*(float *)SP(o))
#define SPU(o) (*(u32 *)SP(o))
#define P(p, o) PS2_LOADP(u8 *, (u8 *)(p) + (o))   /* the record a field points to */

extern u32 g_0045D2C0;                            /* the current camera (a PS2 address) */
extern u32 g_0045D460;                            /* the intro's camera table (a PS2 address) */
extern u32 g_0045D2FC;                            /* the effect texture bank (a PS2 address) */
extern int g_0045D378, g_0045D464, g_0045D488, g_0045D48C;
extern int g_0045D480[2];
extern u32 g_00669F60[];
extern int g_00669DB8[], g_00669FA4[];
extern u8 g_005BD744[];
extern u8 g_00574DE0[][0x630];                    /* the units */
extern const u8 g_00429A80[][2];                        /* the node pair of each trail kind */
#define CAMERA ((u8 *)PS2_PTR(g_0045D2C0))

/* ---------------------------------------------------------------------------------------- */
/* Weapon trails. Record (hypotheses): +0 u64 mask of the live points, +9 point count, +0xA live
 * count, +0xB buffer in use, +0x10 still emitting?, +0x14 / +0x18 PS2 addresses of the colour
 * tables, +0x20 / +0x30 the two edge points (local), +0x40 two buffers of 0xBC0 bytes: two
 * qwords of header then 62 vertices of three qwords (ST, RGBA, XYZW). */

typedef struct { float x, y, z, w; } Vec4;
typedef struct { Vec4 st, rgba, pos; } Vertex;    /* (ST and RGBA hold more than floats) */

typedef struct {
    u8 head[0x20];
    Vertex v[62];
} TrailBuffer;

typedef struct {
    unsigned long long mask;                      /* bit i: vertex i is alive */
    u8 unk8, count, alive, cur;
    u8 unkC[4];
    u32 on, colours, head, unk1C;
    Vec4 edge[2];
    TrailBuffer buffer[2];
} Trail;

extern u8 g_0040D040[][0x40];                     /* the trail colours */
extern u8 g_0040D200[][0x10];
extern Vec4 g_00733510[];                         /* the weights of the curve */

/* The point where the four points `a`-`d` blend by the weights `w` (w of out kept). */
#ifndef SW2E_PC
static inline void v3_blend4_(const void *w, const void *d, const void *c, const void *b, const void *a, void *out)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        lqc2 vf3, 0(c)
        lqc2 vf4, 0(d)
        lqc2 vf5, 0(w)
        lqc2 vf6, 0(out)
        vmulax.xyz ACC, vf1, vf5x
        vmadday.xyz ACC, vf2, vf5y
        vmaddaz.xyz ACC, vf3, vf5z
        vmaddw.xyz vf6, vf4, vf5w
        sqc2 vf6, 0(out)
        .set reorder
    }
}
#define v3_blend4(out, a, b, c, d, w) v3_blend4_(w, d, c, b, a, out)
#else
static inline void v3_blend4(void *out, const void *a, const void *b, const void *c, const void *d, const void *w)
{
    const float *p = a, *q = b, *r = c, *s = d, *k = w;
    float *o = out;
    int i;

    for (i = 0; i < 3; i++)
        o[i] = p[i] * k[0] + q[i] * k[1] + r[i] * k[2] + s[i] * k[3];
}
#endif


/* 0x00208980, 0x670 bytes, matching. Moves a weapon trail one step with matrix `m` and colour `colour`
 * (0-6): flips to the other vertex buffer, shifts the old points ten places (mask too), puts the
 * edge points (+0x20, +0x30) projected at vertices 0/1, fills 2-9 with them and 12-19 with a
 * curve through vertices 0/1, 10/11, 20/21, 30/31 (weights at 0x733510); on the first step all
 * 62 vertices take the new points. Then counts the live points, copies the colour into vertex
 * 0 and sets the s coordinates (i/2 over count/2). */
#ifndef SW2E_PC
#pragma push
#pragma opt_unroll_loops on
#endif
void func_00208980(u8 *trail, void *m, int colour)
{
    Trail *t;
    TrailBuffer *buf;
    float step;
    TrailBuffer *old;
    int n, b, i, a;

    t = (Trail *)trail;
    if (t != 0 && m != 0) {
        switch (colour) {
        case 0:
            t->colours = PS2_ADDR(g_0040D040[0]);
            t->head = PS2_ADDR(g_0040D200[0]);
            break;
        case 1:
            t->colours = PS2_ADDR(g_0040D040[1]);
            t->head = PS2_ADDR(g_0040D200[1]);
            break;
        case 2:
            t->colours = PS2_ADDR(g_0040D040[2]);
            t->head = PS2_ADDR(g_0040D200[2]);
            break;
        case 4:
            t->colours = PS2_ADDR(g_0040D040[4]);
            t->head = PS2_ADDR(g_0040D200[4]);
            break;
        case 3:
            t->colours = PS2_ADDR(g_0040D040[3]);
            t->head = PS2_ADDR(g_0040D200[3]);
            break;
        case 5:
            t->colours = PS2_ADDR(g_0040D040[5]);
            t->head = PS2_ADDR(g_0040D200[5]);
            break;
        case 6:
            t->colours = PS2_ADDR(g_0040D040[6]);
            t->head = PS2_ADDR(g_0040D200[6]);
            break;
        default:
            t->colours = PS2_ADDR(g_0040D040[0]);
            t->head = PS2_ADDR(g_0040D200[0]);
            break;
        }
        t->cur = (t->cur + 1) % 2;
        buf = &t->buffer[t->cur];
        old = &t->buffer[t->cur ^ 1];
        t->mask <<= 10;
        if (t->count == 0) {
            t->count = 2;
            t->mask |= 1;
            t->mask |= 2;
            m4_apply(&buf->v[0].pos, m, &t->edge[0]);
            m4_apply(&buf->v[1].pos, m, &t->edge[1]);
            v4_scale(&buf->v[0].pos, &buf->v[0].pos, 1.0f / SW2E_NZ(buf->v[0].pos.w));
            v4_scale(&buf->v[1].pos, &buf->v[1].pos, 1.0f / SW2E_NZ(buf->v[1].pos.w));
            for (i = 2; i < 62; i += 2) {
                v4_copy(&buf->v[i].pos, &buf->v[0].pos);
                v4_copy(&buf->v[i + 1].pos, &buf->v[1].pos);
            }
        } else {
            n = t->count + 10;
            if (n > 62)
                n = 62;
            t->count = n;
            if (t->on != 0) {
                for (i = 0; i < 10; i++)
                    t->mask |= (long long)1 << i;
            }
            v4_copy(&buf->v[10].pos, &old->v[0].pos);
            v4_copy(&buf->v[11].pos, &old->v[1].pos);
            for (a = 10, b = 20; b < 62; a++, b++)
                v4_copy(&buf->v[b].pos, &old->v[a].pos);
            m4_apply(&buf->v[0].pos, m, &t->edge[0]);
            m4_apply(&buf->v[1].pos, m, &t->edge[1]);
            v4_scale(&buf->v[0].pos, &buf->v[0].pos, 1.0f / SW2E_NZ(buf->v[0].pos.w));
            v4_scale(&buf->v[1].pos, &buf->v[1].pos, 1.0f / SW2E_NZ(buf->v[1].pos.w));
            for (i = 2; i < 10; i++) {
                n = i % 2;
                v4_copy(&buf->v[i].pos, &buf->v[n].pos);
            }
            for (i = 12; i < 20; i++) {
                n = i % 2;
                v3_blend4(&buf->v[i].pos, &buf->v[n].pos, &buf->v[n + 10].pos, &buf->v[n + 20].pos,
                          &buf->v[n + 30].pos, &g_00733510[(i - 12) / 2]);
            }
        }
        t->alive = 0;
        for (i = 0; i < 62; i++) {
            if ((t->mask & ((long long)1 << i)) != 0)
                t->alive++;
        }
        func_00118AC0((u32 *)&buf->v[0].rgba, PS2_PTR(t->head), 0x10);
        step = 1.0f / (float)(int)(t->count / 2u);
        for (i = 0; i < t->count; i++) {
            union { float f; u32 u; } s;

            s.f = step * (float)(i / 2);
            *(u32 *)&buf->v[i].st = s.u;
        }
    }
}
#ifndef SW2E_PC
#pragma pop
#endif

/* The unit of player `p`. */
static inline u8 *player_unit(u8 p)
{
    return g_00574DE0[p];
}

/* 0x00209190, 0x17C bytes, matching. The two points a weapon trail follows for player `player`'s unit
 * and trail kind `c` (node pairs at 0x429A80): `a` = the first node's position; `b` = the
 * second node's position, or 10 units along its x axis for nodes 6, 7, 0x12 and 0x13. */
void func_00209190(float *a, float *b, u8 player, int c)
{
    u8 *u = player_unit(player);
    int node = g_00429A80[(u8)c][1];
    float tip[4];

    if (node == 0x12 || node == 0x13 || (u32)(node - 6) < 2) {
        tip[0] = 10.0f;
        tip[1] = 0.0f;
        tip[2] = 0.0f;
        tip[3] = 1.0f;
        v4_copy(a, func_0016A170(u, g_00429A80[(u8)c][0]) + 12);
        m4_apply(b, func_0016A170(u, g_00429A80[(u8)c][1]), tip);
    } else {
        v4_copy(a, func_0016A170(u, g_00429A80[(u8)c][0]) + 12);
        v4_copy(b, func_0016A170(u, g_00429A80[(u8)c][1]) + 12);
    }
}

/* ---------------------------------------------------------------------------------------- */
/* Stage unit boxes (0x20 bytes: low corner, high corner). Moving record `q` (hypotheses): +0 /
 * +4 PS2 addresses of the start and end positions, +8 the actor (PS2 address), +0xC radius, +0x10
 * / +0x14 floor heights, +0x18 flags, +0x20 hit position, +0x30 hit normal. */

#define Q_POS(q, o) PS2_LOADP(float *, (q) + (o))

typedef struct { unsigned long long f0 : 1; } Bits8;

/* Whether p is strictly inside box b. */
static inline int box_inside(const float *p, const float *b)
{
    return b[4] > p[0] && b[5] > p[1] && b[6] > p[2] && p[0] > b[0] && p[1] > b[1] && p[2] > b[2];
}

/* 0x002093E0, 0x1F0 bytes, matching. Slope side `side` (0 +x, 1 +z, 2 -x, 3 -z) of box `box` under the
 * start position of `q`: the height there; if it is below +0x10, with flag 1 it becomes the
 * floor (+0x10, bit 0 of +0x18) with the slope's normal at +0x30, and with flag 2 it is kept at
 * +0x14 and the result is 1. */
int func_002093E0(u8 *q, float *box, int side, int flags)
{
    float n[4];
    float h;                                      /* first the height of the slope, then at the point */
    float w;
    float t;

    h = box[5] - box[1];
    if (side == 0) {
        n[0] = h;
        t = (box[4] - Q_POS(q, 0)[0]) / (box[0] - box[4]);
        n[1] = box[0] - box[4];
        n[2] = 0.0f;
        n[3] = 1.0f;
    } else if (side == 1) {
        n[0] = 0.0f;
        t = (box[6] - Q_POS(q, 0)[2]) / (box[2] - box[6]);
        n[1] = box[0] - box[4];
        n[2] = h;
        n[3] = 1.0f;
    } else if (side == 2) {
        n[1] = box[0] - box[4];
        n[0] = -h;
        t = (Q_POS(q, 0)[0] - box[0]) / (box[0] - box[4]);
        n[2] = 0.0f;
        n[3] = 1.0f;
    } else {
        w = box[2] - box[6];
        n[0] = 0.0f;
        t = (Q_POS(q, 0)[2] - box[2]) / w;
        n[1] = box[0] - box[4];
        n[2] = -h;
        n[3] = 1.0f;
    }
    h = 0.0f + box[5] + t * h;
    if (h < *(float *)(q + 0x10)) {
        if (((u8)flags & 1) != 0) {
            *(float *)(q + 0x10) = h;
            ((Bits8 *)(q + 0x18))->f0 = 1;
            v4_normal(q + 0x30, n);
        }
        if (((u8)flags & 2) != 0) {
            *(float *)(q + 0x14) = h;
            return 1;
        }
    }
    return 0;
}

/* 0x0020A7E0, 0x184 bytes, matching. Where segment `seg` (two PS2 points, x +0, y +4, z +8) crosses the
 * side `side` of box `b` (x0 +0, y0 +4, z0 +8, x1 +0x10, y1 +0x14, z1 +0x18): the crossed face
 * (side bit 0 picks the axis; +4 when the first point lies below it), or 8 when the segment
 * stays outside or passes above the slope's height. */
static int func_0020A7E0(int *seg, float *b, int side)
{
    float h = b[5] - b[1];
    float *p0;
    u8 a;
    u8 c;
    float *p1;
    int r;
    float t, v, d, den;
    float *q;

    if ((side & 1) != 0) {
        c = 2;
        a = 0;
        r = 0;
    } else {
        c = 0;
        r = 2;
        a = 2;
    }
    q = b + a;
    p0 = (float *)PS2_PTR(seg[0]);
    if (t = q[0], p0[a] < t) {
        p1 = (float *)PS2_PTR(seg[1]);
        r += 4;
        t = (p0[a] - q[0]) / (p1[a] - p0[a]);
    } else if (!(p0[a] <= q[4])) {
        p1 = (float *)PS2_PTR(seg[1]);
        t = (q[4] - p0[a]) / (p1[a] - p0[a]);
    } else {
        return 8;
    }
    v = 0.0f + p0[c] + t * (p1[c] - p0[c]);
    den = b[c] - (b + c)[4];
    if (side == 0)
        d = b[4] - v;
    else if (side == 1)
        d = b[6] - v;
    else if (side == 2)
        d = v - b[0];
    else
        d = v - b[2];
    v = b[5] + d * h / den;
    if (p0[1] < v && p1[1] < v)
        r = 8;
    return r;
}

/* 0x0020A970, 0x18C bytes, matching. Pushes `q` (radius at least 0.1, no blocking flags) out of box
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

/* 0x0020AB00, 0x238 bytes, matching. The same for a solid box: in mode 2 (settings +0x58) a player's
 * actor standing inside it sets 0x5BD744; the wall `q` crosses is resolved by its test in the
 * table at 0x442D20, and once more with the box grown by 0.1 when flag 0x4000 is set. */
void func_0020AB00(u8 *q, u8 *box, int side)
{
    float *b = (float *)box;
    float room[8];
    float *g;
    int s;

    if (*(int *)PS2_PTR(0x00669DB8) == 2 && *(u32 *)(q + 8) != 0
        && *((u8 *)PS2_PTR(*(u32 *)(q + 8)) + 0x14E) < 2) {
        if (box_inside(Q_POS(q, 0), b))
            *(u8 *)PS2_PTR(0x005BD744) = 1;
    }
    s = func_0020A7E0((int *)q, b, side);
    if (s == 8)
        return;
    g = room;
    box_grow(g, b, *(float *)(q + 0xC));
    SPF(0x710) = 0.2f + (b[4] - b[0]);
    SPF(0x714) = 0.2f + (b[6] - b[2]);
    SPU(0x718) = PS2_ADDR(b);
    SPU(0x71C) = PS2_ADDR(g);
    WALL_TEST(s, q);
    if ((*(u32 *)(q + 0x18) & 0x4000) != 0) {
        g = room;
        box_grow(g, b, 0.1f);
        SPU(0x718) = PS2_ADDR(g);
        SPU(0x71C) = PS2_ADDR(g);
        WALL_TEST(s, q);
    }
}

/* 0x0020B600, 0x198 bytes, matching. Tests `q` against the func_00207D80(*kind) boxes from `box` (only
 * for an actor and without blocking flags): actor kind 0x3C uses func_0020B410, others
 * func_0020AD40; a hit (+0x18 byte set) throws a spark 30 units along the direction at
 * 0x700006F0 from the hit position, 30 above the box top, and clears the hit. Returns the box
 * after the last one. */
u8 *func_0020B600(u8 *q, u8 *box, u16 *kind)
{
    u32 n = func_00207D80(*kind);
    u32 i;
    float pos[4];
    u8 *o, *bank;

    if ((*(u32 *)(q + 0x18) & 0x80FF) != 0)
        return box + n * 0x20;
    if (P(q, 8) == 0)
        return box + n * 0x20;
    for (i = 0; i < n; i++, box += 0x20) {
        if (*(int *)(P(q, 8) + 0x118) == 0x3C)
            func_0020B410(q, box);
        else
            func_0020AD40(q, box);
        if (q[0x18] != 0) {
            v4_scale(pos, SP(0x6F0), 30.0f);
            v4_add(pos, pos, q + 0x20);
            pos[1] = 30.0f + *(float *)(box + 0x14);
            bank = (u8 *)PS2_PTR(g_0045D2FC) + 0x1F48;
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

/* 0x0020C4D0, 0x310 bytes, matching. Marks `q` (flag 0x10, position copied to +0x20) when its start
 * position, or its end position unless bit 0 of 0x70000708 is set, lies inside one of the boxes
 * of the parts in place (+0x5C) of stage unit `u`; parts of kind 4 (or a unit of kind 4) are
 * skipped. The original also builds the boxes grown by the radius but never reads them. */
void func_0020C4D0(u8 *q, u8 *u)
{
    u8 *shape = func_001FF140(*(u16 *)(u + 0x54));
    float *box = PS2_LOADP(float *, SP(0x1D4)) + *(u16 *)(u + 0x56) * 8;
    u32 parts = *(u32 *)(u + 0x5C);
    u8 *part = shape + 0x30;
    float grown[8];
    float *p;
    u32 i, j, n;
    int start_only;

    for (i = 0; i < *(u16 *)(shape + 4); i++, part = func_001FF230(part)) {
        if ((parts & (1 << i)) != 0) {
            n = func_00207D80(*(u16 *)part);
            if (u[0x5B] == 4 || part[8] == 4) {
                box += n * 8;
            } else {
                for (j = 0; j < n; j++, box += 8) {
                    start_only = *SP(0x708) & 1;
                    box_grow(grown, box, *(float *)(q + 0xC));
                    p = Q_POS(q, 0);
                    if (box_inside(p, box)) {
                        *(u32 *)(q + 0x18) |= 0x10;
                        v4_copy(q + 0x20, p);
                    }
                    if (!start_only) {
                        p = Q_POS(q, 4);
                        if (box_inside(p, box)) {
                            *(u32 *)(q + 0x18) |= 0x10;
                            v4_copy(q + 0x20, p);
                        }
                    }
                }
            }
        }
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

/* 0x0020EFF0, 0x4C bytes, matching. Runs down a timer (+0x20) by `step`, not below 0, and scales the
 * vector at +0x10 by it into +0. */
void func_0020EFF0(float step, u8 *p)
{
    float *f = (float *)p;
    float v;

    f[8] = f[8] - step;
    f[8] = v = f[8] > 0.0f ? f[8] : 0.0f;
    v4_scale(f, f + 4, v);
}


/* The registers of corner n of a sprite quad packet (0x18 bytes each). */
typedef unsigned long long u64;
#define QUAD_RGBAQ(p, n) (*(u64 *)((p) + 0x20 + (n) * 0x18))
#define QUAD_ST(p, n) (*(u64 *)((p) + 0x28 + (n) * 0x18))
#define QUAD_XYZ(p, n) (*(u64 *)((p) + 0x30 + (n) * 0x18))
#define GREY ((u64)0x3F800000 << 32 | (u64)0x8000 << 16)         /* Q 1.0, black, alpha 0x80 */

/* 0x0020F1D0, 0x24C bytes, matching. Builds a sprite quad packet (func_00105B40 with texture `tex0`, sent by
 * func_00105C90): Q 1.0 and RGBA words, texture coordinates from u and v ((u,u), (v,u), (u,v),
 * (v,v)), and the four corners `quad` (x, y pairs) moved by `off` as GS XYZ (12.4 fixed, x +
 * 0x7000, y halved + 0x7900, z 0). */
void func_0020F1D0(float u, float v, float *off, float *quad, u64 tex0)
{
    float at[4];
    int xy[4];
    u8 *p;
    u64 s, t;

    at[2] = 0.0f;
    at[3] = 0.0f;
    p = func_00105B40(tex0, 1);
    QUAD_RGBAQ(p, 0) = GREY;
    QUAD_RGBAQ(p, 1) = GREY;
    QUAD_RGBAQ(p, 2) = GREY;
    QUAD_RGBAQ(p, 3) = GREY;
    s = *(u32 *)&u;
    t = *(u32 *)&v;
    QUAD_ST(p, 0) = s | s << 32;
    QUAD_ST(p, 1) = t | s << 32;
    QUAD_ST(p, 2) = s | t << 32;
    QUAD_ST(p, 3) = t | t << 32;
#define CORNER(n) \
    at[0] = quad[(n) * 2] + off[0]; \
    at[1] = quad[(n) * 2 + 1] + off[1]; \
    v4_ftoi4(xy, at); \
    QUAD_XYZ(p, n) = (long long)(xy[0] + 0x7000) | (long long)((xy[1] >> 1) + 0x7900) << 16 | (u64)xy[2] << 32
    CORNER(0);
    CORNER(1);
    CORNER(2);
    CORNER(3);
#undef CORNER
    func_00105C90(p);
}

/* ---------------------------------------------------------------------------------------- */
/* Camera point blends: six (or four) arrays of 30 vec4 (current at 0x73EDB0 + j*0x1E0, steps
 * at 0x73F8F0 + j*0x1E0), per point a timer 0x73E160, a flag 0x7404B0 and a rate 0x73E0E0. */

extern float g_0073E0E0[30];                      /* the rate, */
extern float g_0073E160[30];                      /* the timer */
extern int g_007404B0[30];                        /* and the running flag of each point */
extern Vec4 g_0073EDB0[6][30];                    /* the current vectors */
extern Vec4 g_0073F8F0[6][30];                    /* their steps */
extern int g_0040DA40[30];                        /* the point each point starts from */

/* Point `i` moves its vector `j` from `from` to `to` at `rate`. */
#define CAM_MOVE(j, i, to, from, rate) \
    v4_sub(d, to, from); \
    v4_scale(&g_0073F8F0[j][i], d, rate)

/* 0x00217C40, 0x238 bytes, matching. Starts camera set `k` of the intro table (0x45D460, 0x70 each):
 * keeps its kind (+0xA0) at 0x669FA4 / 0x45D48C and `k` at 0x45D488, switches func_002E6A60 on
 * for kinds 2-3 (off otherwise), and sets points 0-4 to move to its six vectors (+0xB0..) at
 * rate ~1/75. */
void func_00217C40(int k)
{
    u32 table, at;
    u8 *set;
    float d[4];
    enum { FIRST, END = 5 } i;
    int kind;

    table = g_0045D460;
    g_0045D488 = k;
    at = k * 0x70;
    set = (u8 *)PS2_PTR(at + table);
    kind = *(int *)(set + 0xA0);
    g_00669FA4[0] = kind;
    g_0045D48C = kind;
    set += 0xA0;
    if ((u32)(kind - 2) < 2) {
        func_002E6A60(1);
        func_002E73B0();
    } else if (func_002E6A50() != 0) {
        func_002E6A60(0);
    }
    for (i = FIRST; i < END; i++) {
        g_0073E160[i] = 0.0f;
        g_0073E0E0[i] = 0.013333334f;
        g_007404B0[i] = 1;
        CAM_MOVE(0, i, set + 0x10, &g_0073EDB0[0][i], g_0073E0E0[i]);
        CAM_MOVE(1, i, set + 0x20, &g_0073EDB0[1][i], g_0073E0E0[i]);
        CAM_MOVE(2, i, set + 0x30, &g_0073EDB0[2][i], g_0073E0E0[i]);
        CAM_MOVE(3, i, set + 0x40, &g_0073EDB0[3][i], g_0073E0E0[i]);
        CAM_MOVE(4, i, set + 0x50, &g_0073EDB0[4][i], g_0073E0E0[i]);
        CAM_MOVE(5, i, set + 0x60, &g_0073EDB0[5][i], g_0073E0E0[i]);
    }
}

/* 0x002181A0, 0x1AC bytes, matching. Starts camera set `k` (0x40 each from +0x180 of the intro table) for
 * side `side` (kept at 0x45D480 + side*4): points 10-19 (side 0) or 20-29 move their four
 * vectors toward it at rate ~1/15 (point index table 0x40DA40 gives which current point the
 * step starts from). */
void func_002181A0(int side, int k)
{
    u8 *set;
    float d[4];
    int i, end, from;

    g_0045D480[side] = k;
    set = (u8 *)PS2_PTR(g_0045D460) + k * 0x40 + 0x180;
    if (side == 0) {
        i = 10;
        end = 20;
    } else {
        i = 20;
        end = 30;
    }
    for (; i < end; i++) {
        g_0073E160[i] = 0.0f;
        g_0073E0E0[i] = 0.06666666f;
        g_007404B0[i] = 1;
        from = g_0040DA40[i];
        CAM_MOVE(0, i, set, &g_0073EDB0[0][from], 0.06666666f);
        CAM_MOVE(1, i, set + 0x10, &g_0073EDB0[1][from], 0.06666666f);
        CAM_MOVE(2, i, set + 0x20, &g_0073EDB0[2][from], 0.06666666f);
        CAM_MOVE(3, i, set + 0x30, &g_0073EDB0[3][from], 0.06666666f);
    }
}

/* 0x00218350, 0x178 bytes, matching. Sends points 10-19 (side 0) or 20-29 of side `side` back toward the
 * current points the table 0x40DA40 names, at rate ~1/15. */
void func_00218350(int side)
{
    float d[4];
    int i, end, from;

    if (side == 0) {
        i = 10;
        end = 20;
    } else {
        i = 20;
        end = 30;
    }
    for (; i < end; i++) {
        g_0073E160[i] = 0.0f;
        g_0073E0E0[i] = 0.06666666f;
        g_007404B0[i] = 1;
        from = g_0040DA40[i];
        CAM_MOVE(0, i, &g_0073EDB0[0][from], &g_0073EDB0[0][i], 0.06666666f);
        CAM_MOVE(1, i, &g_0073EDB0[1][from], &g_0073EDB0[1][i], 0.06666666f);
        CAM_MOVE(2, i, &g_0073EDB0[2][from], &g_0073EDB0[2][i], 0.06666666f);
        CAM_MOVE(3, i, &g_0073EDB0[3][from], &g_0073EDB0[3][i], 0.06666666f);
    }
}
