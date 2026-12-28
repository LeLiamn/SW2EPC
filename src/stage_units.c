/*
 * stage_units.c - the stage's placed units (map objects with models: houses, fences, gates...):
 * their tables live in a block whose pointers sit in the scratchpad at 0x70000180-0x7000019F.
 * Original file name unknown (0x00207CC0-0x00208268, parts of 0x0020A710-0x0020BF4C).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_STAGE_UNITS_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The scratchpad block. */
#define SU_INFO PS2_GETP(u8 *, 0x70000180)       /* 0x10 bytes per unit */
#define SU_INFO_SET(v) PS2_SETP(0x70000180, v)
/* PS2 addresses kept in the scratchpad, each pointing to a table of PS2 addresses */
#define SU_TAB(a) PS2_GETP(ps2ptr *, a)
#define SU_AT(tab, i) ((u8 *)PS2_PTR((tab)[i]))
#define SU_A SU_TAB(0x70000184)         /* three model lists */
#define SU_B SU_TAB(0x70000188)
#define SU_C SU_TAB(0x7000018C)
#define SU_SHAPE SU_TAB(0x70000190)     /* each unit's shape record */
#define SU_DATA SU_TAB(0x70000194)      /* each unit's data */
#define SU_COUNT (*(u16 *)PS2_PTR(0x70000198))
#define g_700001A0 ((u8 *)PS2_PTR(0x700001A0))      /* the empty shape */
#define g_700001B0 ((u8 *)PS2_PTR(0x700001B0))      /* the shape of size 0x20 */

extern u8 g_00669D60[];



extern int g_00424EF0[8], g_00424F10[8];   /* the eight directions: x and z steps */

/* A cell (x, z); copied as one halfword. */
typedef union { struct { u8 x, z; } c; u16 h; } Cell2;

/* 0x00206DF0, 0x394 bytes, matching. For a map position `p` (x, z) outside the walkable provinces: the
 * nearest walkable province around its own (5000-unit cells, by 0x00190480), then the nearest
 * walkable 1000-unit cell of that province (0x0018C160): its centre into `out`. 0 for none (or
 * when `p`'s own province is walkable). */
int func_00206DF0(float *p, float *out)
{
    Cell2 at, c, d, c2, best;
    float q[2], q2[2];
    float near, dist;
    int k, b;
    int j, n;

    at.c.x = (int)p[0] / 5000;
    at.c.z = (int)p[1] / 5000;
    if (func_00190480(&at.c.x) != 0)
        return 0;
    near = 1.5625e10f;
    b = 8;
    for (k = 0; k < 8; k++) {
        c.c.x = at.c.x + g_00424EF0[k];
        c.c.z = at.c.z + g_00424F10[k];
        if (func_00190480(&c.c.x) != 0) {
            q[0] = (float)(int)c.c.x * 5000.0f + 2500.0f;
            q[1] = (float)(int)c.c.z * 5000.0f + 2500.0f;
            dist = func_0018C3F0(p, q);
            if (dist < near) {
                near = dist;
                b = k;
            }
        }
    }
    if (b < 0 || b >= 8)
        return 0;
    d.c.x = at.c.x + g_00424EF0[b];
    d.c.z = at.c.z + g_00424F10[b];
    if (func_00190480(&d.c.x) == 0)
        return 0;
    near = 1.5625e10f;
    n = 0x19;
    for (j = 0; j < 0x19; j++) {
        c2.c.x = j % 5;
        c2.c.z = j / 5;
        c2.c.x += (u8)(d.c.x * 5);
        c2.c.z += (u8)(d.c.z * 5);
        if (func_0018C160(&c2.c.x) != 0) {
            q2[0] = (float)(int)c2.c.x * 1000.0f + 500.0f;
            q2[1] = (float)(int)c2.c.z * 1000.0f + 500.0f;
            dist = func_0018C3F0(p, q2);
            if (dist < near) {
                best = c2;
                near = dist;
                n = j;
            }
        }
    }
    if (n >= 0x19)
        return 0;
    out[0] = (float)(int)best.c.x * 1000.0f + 500.0f;
    out[1] = (float)(int)best.c.z * 1000.0f + 500.0f;
    return 1;
}

/* 0x002071F0, 0x68 bytes. Places battle record `b` at `pos` (moved onto the nearest walkable
 * cell when needed, 0x00207190): its map position +0x18, its position +0x20. */
void func_002071F0(u8 *b, float *pos)
{
    float q[4];

    if (func_00207190(PS2_ADDR(pos), PS2_ADDR(q)) == 0)
        v4_copy(q, pos);
    func_00191200((float *)(b + 0x18), q);
    v4_copy(b + 0x20, q);
}

void vu0_sincos(float a, float *s, float *c);   /* VU0 micro subroutine 0x20 */

/* 0x002075A0, 0x288 bytes, matching. Moves `out` to the formation place of battle officer record `r`
 * (+0x7F its place, 1-9; +0xB8 flags; +0x68 its troop kind, +0x28 its flags; +0x14 its unit)
 * for facing `yaw`: the formation kind (2 in battle flag 4; by the troop's flags with 0x2000;
 * 1 with 0x1000; else 0), and with `turn` set, a unit facing away (its forward +0x70 against the
 * yaw) takes the mirror place; the place's offset (0x001F15B0) turned by the yaw, kept when its
 * cell is on the map and the way there is free (0x001F4580). */
void func_002075A0(float yaw, u8 *r, float *out, int turn)
{
    u32 n = r[0x7F], kind;
    float s, c, *o, at[2], p[4], fw[4];

    if (n == 0)
        return;
    if ((*(u32 *)(g_00669D60 + 0x200) & 4) != 0) {
        kind = 2;
    } else if ((*(u32 *)(r + 0xB8) & 0x2000) != 0) {
        u32 f = *(u32 *)((u8 *)PS2_PTR(*(u32 *)(r + 0x68)) + 0x28);

        if ((f & 4) != 0)
            kind = 3;
        else if ((f & 0x20) != 0)
            kind = 5;
        else if ((f & 0x80) != 0)
            kind = 6;
        else
            kind = 4;
    } else if ((*(u32 *)(r + 0xB8) & 0x1000) != 0) {
        kind = 1;
    } else {
        kind = 0;
    }
    f_sincos(yaw, &s, &c);
    if (turn != 0) {
        fw[0] = s;
        fw[1] = 0.0f;
        fw[2] = c;
        fw[3] = 0.0f;
        if (v_dot((u8 *)PS2_PTR(*(u32 *)(r + 0x14)) + 0x70, fw) < 0.0f) {
            if (kind == 3 || kind == 5) {
                if (n > 1) {
                    if ((n & 1) == 0)
                        n++;
                    else
                        n--;
                }
            } else if (kind == 6) {
                if (n < 5) {
                    if ((n & 1) == 0)
                        n--;
                    else
                        n++;
                } else if (n > 5) {
                    if ((n & 1) == 0)
                        n++;
                    else
                        n--;
                }
            } else {
                if ((n & 1) == 0)
                    n--;
                else if (n < 9)
                    n++;
            }
            r[0x7F] = n;
        }
    }
    o = (float *)func_001F15B0(kind, n - 1);
    p[0] = out[0] + s * o[1] + c * o[0];
    p[1] = out[1];
    p[2] = out[2] + c * o[1] - s * o[0];
    p[3] = 1.0f;
    func_00191200(at, p);                /* its map position */
    if (func_0018C2A0(at) != 0 && func_001F4580(out, p) != 0) {
        out[0] = p[0];
        out[2] = p[2];
    }
}

/* 0x00207CC0, 0x20 bytes, matching. Byte `k` of unit `i`'s info. */
u8 func_00207CC0(u32 i, int k)
{
    u8 *b = SU_INFO + (i & 0xFFFF) * 0x10;

    return b[k];
}

/* 0x00207CE0, 0x1C bytes, matching. */
u8 *func_00207CE0(u32 i)
{
    return SU_AT(SU_A, i & 0xFFFF);
}

/* 0x00207D00, 0x1C bytes, matching. */
u8 *func_00207D00(u32 i)
{
    return SU_AT(SU_B, i & 0xFFFF);
}

/* 0x00207D20, 0x1C bytes, matching. */
u8 *func_00207D20(u32 i)
{
    return SU_AT(SU_C, i & 0xFFFF);
}

/* 0x00207D40, 0x20 bytes, matching. The 15 extra models after them. */
u8 *func_00207D40(int k)
{
    return SU_AT(SU_C, SU_COUNT + k);
}

/* 0x00207D60, 0x1C bytes, matching. */
u8 *func_00207D60(u32 i)
{
    return SU_AT(SU_DATA, i & 0xFFFF);
}

/* 0x00207D80, 0x20 bytes, matching. Unit `i`'s shape kind. */
u32 func_00207D80(u32 i)
{
    return *SU_AT(SU_SHAPE, i & 0xFFFF);
}

/* 0x00207DA0, 0x20 bytes, matching. */
u8 *func_00207DA0(u32 i)
{
    return SU_AT(SU_SHAPE, i & 0xFFFF) + 1;
}

/* 0x00207DC0, 0x30 bytes, matching. Unit `i`'s first model's box (+0x50). */
u8 *func_00207DC0(u32 i)
{
    u8 *m = func_00207CE0(i);

    return m == 0 ? 0 : m + 0x50;
}

/* 0x00207DF0, 0x94 bytes, matching. Moves model `m`'s box by its offset (+0x90, scaled by 100, y and z
 * negated). */
static void func_00207DF0(u8 *m)
{
    float *b = (float *)(m + 0x50), *o = (float *)(m + 0x90);

    b[0] = o[0] * 100.0f + b[0] + 0.0f;
    b[1] = o[1] * -100.0f + b[1] + 0.0f;
    b[2] = o[2] * -100.0f + b[2] + 0.0f;
    b[4] = o[0] * 100.0f + b[4] + 0.0f;
    b[5] = o[1] * -100.0f + b[5] + 0.0f;
    b[6] = o[2] * -100.0f + b[6] + 0.0f;
}

/* 0x00207E90, 0x104 bytes, matching. Places every unit's models (and the 15 extra ones). */
void func_00207E90(void)
{
    int k;

    for (k = 0; k < SU_COUNT; k = (u16)(k + 1)) {
        u8 *m;

        if ((m = func_00207CE0(k)) != 0) {
            func_00207DF0(m);
            func_001FEEC0(m, 1, k);
        }
        if ((m = func_00207D00(k)) != 0) {
            func_00207DF0(m);
            func_001FEEC0(m, 0, k);
        }
        if ((m = func_00207D20(k)) != 0) {
            func_00207DF0(m);
            func_001FEEC0(m, 1, k);
        }
    }
    for (k = 0; k < 0xF; k = (u16)(k + 1)) {
        u8 *m = func_00207D40((u16)k);

        if (m != 0) {
            func_00207DF0(m);
            func_001FEEC0(m, 1, k);
        }
    }
}

/* 0x00207FA0, 0xC8 bytes, matching. Finds each unit's shape and data in shape table `t` (sizes: 0 empty,
 * 0x20 the fixed one, else a record of that size). */
void func_00207FA0(u32 *t)
{
    ps2ptr *shape = SU_SHAPE;
    ps2ptr *data = SU_DATA;
    u32 base = (PS2_ADDR(t + 1) + t[0] * 4 + 0xF) & 0xFFFFFFF0;
    u32 off = 0;
    u32 k;

    g_700001A0[0] = 0;
    g_700001A0[1] = 4;
    g_700001B0[0] = 1;
    g_700001B0[1] = 4;
    for (k = 0; k < t[0]; k++, shape++, data++) {
        u32 n = t[k + 1];

        if (n == 0) {
            *shape = PS2_ADDR(g_700001A0);
            *data = 0;
        } else if (n == 0x20) {
            *shape = PS2_ADDR(g_700001B0);
            *data = base + off;
        } else {
            *shape = base + off;
            *data = base + off + 0x10;
        }
        off += n;
    }
}

/* 0x00208070, 0x68 bytes, matching. Turns a size table into pointers (the records follow it). */
static void func_00208070(u32 *t)
{
    u32 n = t[0], off = 0, k;
    u32 base = ((u32)PS2_ADDR(t + 1) + n * 4 + 0xF) & 0xFFFFFFF0;

    for (k = 0; k < t[0]; k++) {
        u32 s = t[k + 1];

        if (s != 0) {
            t[k + 1] = base + off;
            off += s;
        }
    }
}

/* 0x002080E0, 0x54 bytes, matching. Frees the shape and data lists. */
void func_002080E0(void)
{
    if (SU_DATA != 0) {
        func_00102EC0((void *)SU_DATA);
        PS2_SETP(0x70000194, 0);
    }
    if (SU_SHAPE != 0) {
        func_00102EC0((void *)SU_SHAPE);
        PS2_SETP(0x70000190, 0);
    }
}

/* 0x00208140, 0x12C bytes, matching. Sets up the stage units from file `f` (its offsets made into
 * pointers) with info table `info`. */
void func_00208140(u8 *info, u32 *f)
{
    u32 *a, *b, *c, *pa, *pb, *pc, k;
    int size;

    func_00118850((void *)PS2_PTR(0x70000180), 0x40);
    for (k = 0; k < f[0]; k++)
        f[k + 1] += (u32)PS2_ADDR(f);
    a = (u32 *)PS2_PTR(f[1]);
    func_00208070(a);
    pa = a + 1;
    b = (u32 *)PS2_PTR(f[2]);
    func_00208070(b);
    pb = b + 1;
    c = (u32 *)PS2_PTR(f[3]);
    func_00208070(c);
    pc = c + 1;
    size = *(int *)(g_00669D60 + 0x58) == 2 ? 2000 : a[0] << 2;
    SU_INFO_SET(info);
    PS2_SETP(0x70000184, pa);
    PS2_SETP(0x70000188, pb);
    PS2_SETP(0x7000018C, pc);
    PS2_SETP(0x70000190, func_00102D30(size));
    PS2_SETP(0x70000194, func_00102D30(size));
    SU_COUNT = a[0];
    func_00118850((void *)SU_SHAPE, size);
    func_00118850((void *)SU_DATA, size);
    func_00207E90();
    func_00207FA0((u32 *)PS2_PTR(f[4]));
}

/* The stage units' collision boxes (0x20 bytes each; parts of 0x0020A710-0x0020BF4C): a unit's
 * parts (+0x5C: the parts in place) each own func_00207D80 boxes of the kinds func_00207DA0
 * gives (0-3 a slope side, 4 and up flat). */

void func_0020A970(u8 *q, u8 *box, int side);
void func_0020AB00(u8 *q, u8 *box, int side);
void func_0020AD40(u8 *q, u8 *box);
void func_0020B110(u8 *q, u8 *box);

/* The slope side of box `j` of part `p` of unit `u`. */
#define BOX_SIDE(p, k, u) ((*(u8 *)((p) + 8) + ((k) + *(u8 *)((u) + 0x5B))) % 4)

/* 0x0020A710, 0xD0 bytes, matching. Actor `a` meets stage unit `u` (when it can break it). */
int func_0020A710(u8 *a, u8 *u)
{
    int v;

    if ((u[0x65] & 0x80) == 0)
        return 0;
    v = (u8)func_001FF100(*(u16 *)(u + 0x54), 0xC);
    if (v == 1)
        return 0;
    if (v > 1 && (int)(u8)func_001FF100(*(u16 *)(u + 0x54), 0xD) > 1)
        return 0;
    if ((u8)func_001FF100(*(u16 *)(u + 0x54), 0xB) == 2)
        return 0;
    func_00247530(u, PS2_ADDR(a), 0, 1);
    return 1;
}

/* 0x0020B530, 0xCC bytes. Checks query `q` against part `p`'s slope boxes from `box`; past them. */
u8 *func_0020B530(u8 *q, u8 *box, u8 *u, u16 *p)
{
    u32 n = func_00207D80(*p), k;
    u8 *kinds = func_00207DA0(*p);

    for (k = 0; k < n; k++, box += 0x20)
        func_002E18C0(q, (float *)(box), (u[0x5B] + (u8)p[4] + kinds[k]) % 4);
    return box;
}

/* 0x0020B7A0, 0xEC bytes, matching. The same with the slope or flat checks of another kind. */
u8 *func_0020B7A0(u8 *q, u8 *box, u8 *u, u16 *p)
{
    u32 n = func_00207D80(*p), k;
    u8 *kinds = func_00207DA0(*p);

    for (k = 0; k < n; k++, box += 0x20) {
        int kd = kinds[k];
        if (kd < 4)
            func_0020A970(q, box, ((u8)p[4] + (kd + u[0x5B])) % 4);
        else
            func_0020B110(q, box);
    }
    return box;
}

/* 0x0020B8F0, 0x70 bytes, matching. */
u8 *func_0020B8F0(u8 *q, u8 *box, u16 *p)
{
    u32 n = func_00207D80(*p), k;

    for (k = 0; k < n; k++, box += 0x20)
        func_0020AFF0(q, box);
    return box;
}

/* 0x0020B960, 0xEC bytes, matching. */
u8 *func_0020B960(u8 *q, u8 *box, u8 *u, u16 *p)
{
    u32 n = func_00207D80(*p), k;
    u8 *kinds = func_00207DA0(*p);

    for (k = 0; k < n; k++, box += 0x20) {
        int kd = kinds[k];
        if (kd < 4)
            func_0020AB00(q, box, ((u8)p[4] + (kd + u[0x5B])) % 4);
        else
            func_0020B2B0(q, box);
    }
    return box;
}

/* 0x0020BA50, 0x70 bytes, matching. */
u8 *func_0020BA50(u8 *q, u8 *box, u16 *p)
{
    u32 n = func_00207D80(*p), k;

    for (k = 0; k < n; k++, box += 0x20)
        func_0020B410(q, box);
    return box;
}

/* 0x0020BD00, 0xE0 bytes, matching. Checks query `q` against stage unit `u`'s parts in place. */
void func_0020BD00(u8 *q, u8 *box, u8 *u)
{
    u16 v = *(u16 *)(u + 0x54);
    u8 *d = func_001FF140(v), *p;
    u32 on = *(u32 *)(u + 0x5C), k;

    if ((u8)func_001FF100(v, 1) == 0)
        return;
    p = d + 0x30;
    for (k = 0; k < *(u16 *)(d + 4);) {
        if ((on & 1 << k) != 0)
            box = (u8 *)PS2_PTR(func_0020BAC0(PS2_ADDR(q), PS2_ADDR(box), PS2_ADDR(u), PS2_ADDR(p)));
        k++;
        p = func_001FF230(p);
    }
}

/* 0x0020BDE0, 0x170 bytes, matching. The same with the climbing checks. */
void func_0020BDE0(u8 *q, u8 *box, u8 *u)
{
    u16 v = *(u16 *)(u + 0x54);
    u8 *d = func_001FF140(v), *p;
    u32 on = *(u32 *)(u + 0x5C), k;

    if ((u8)func_001FF100(v, 5) == 0)
        return;
    p = d + 0x30;
    for (k = 0; k < *(u16 *)(d + 4); k++, p = func_001FF230(p)) {
        if ((on & 1 << k) != 0) {
            u32 n = func_00207D80(*(u16 *)p), j;
            u8 *kinds = func_00207DA0(*(u16 *)p);

            for (j = 0; j < n; j++, box += 0x20) {
                int kd = kinds[j];
                if (kd < 4)
                    func_0020AB00(q, box, BOX_SIDE(p, kd, u));
                else
                    func_0020AD40(q, box);
            }
        }
    }
}

/* Ground heights over the stage units (0x00209BB0-0x0020A04C; heights grow downward, so the
 * highest is the smallest). */

#define SU_BOXES PS2_GETP(float *, 0x700001D4)  /* (scratchpad) the collision boxes (8 floats each) */
#define SU_BOXES_SET(v) PS2_SETP(0x700001D4, v)
#define UNITS PS2_GETP(u8 *, 0x700001D0)        /* (scratchpad) the stage units (0x70 bytes each) */
#define UNITS_SET(v) PS2_SETP(0x700001D0, v)

/* The body of 0x00209310 (tagged in trail_fx.c: the original has it here, static, which the register
 * use of its callers shows). The height of slope box `b` at point `p`, rising toward side `side`
 * (0-3). */
static float slope_height(float *b, int side, float *p)
{
    float h = b[5] - b[1];
    float t;
    float q;
    if (side == 0) {
        q = p[0];
        t = (b[0] - b[4]);
        t = (b[4] - q) / t;
    } else if (side == 1) {
        q = p[2];
        t = (b[6] - q) / (b[2] - b[6]);
    } else if (side == 2) {
        q = p[0];
        t = (q - b[0]) / (b[0] - b[4]);
    } else {
        q = p[2];
        t = (q - b[2]) / (b[2] - b[6]);
    }
    return t * h + (0.0f + b[5]);
}

/* Whether point `p` lies over box `b`, 0.1 larger on each side (seen from above). */
static inline int over_box(float *b, float *p)
{
    int over = 0, west = 0, ok = 0;

    if (0.1f + b[4] > p[0] && 0.1f + b[6] > p[2])
        ok = 1;
    if (ok && p[0] > b[0] - 0.1f)
        west = 1;
    if (west && p[2] > b[2] - 0.1f)
        over = 1;
    return over;
}

/* 0x00209BB0, 0x250 bytes, matching. The highest ground of stage unit `u`'s boxes at point `p` (0 when
 * over none). */
float func_00209BB0(u8 *u, float *p)
{
    u32 k = *(u16 *)(u + 0x54);
    u8 *e = func_001FF140(k);
    u32 shown = *(u32 *)(u + 0x5C);
    float *b = SU_BOXES + *(u16 *)(u + 0x56) * 8;
    float h = 0.0f;
    int m0 = func_001FF100(k, 0) & 0xFF;
    u8 *n = e + 0x30;
    u8 *kinds;
    u32 count, i, j;
    int kd;

    for (i = 0; i < *(u16 *)(e + 4); i++, n = func_001FF230(n)) {
        if ((shown & 1 << i) == 0)
            continue;
        count = func_00207D80(*(u16 *)n);
        if (func_001FF290((u16 *)n, m0) != 1) {
            b += count * 8;
            continue;
        }
        kinds = func_00207DA0(*(u16 *)n);
        for (j = 0; j < count; j++, b += 8) {
            if (over_box(b, p)) {
                kd = kinds[j];
                if (kd == 4)
                    h = f_min(h, b[1]);
                else
                    h = f_min(h, slope_height(b, (n[8] + (kd + u[0x5B])) % 4, p));
            }
        }
    }
    return h;
}

/* Whether stage unit `u` is there and can be stood on. */
static inline int unit_stands(u8 *u)
{
    if ((u[0x64] & 1) == 0)
        return 0;
    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0
        && (u8)func_001FF100(*(u16 *)(u + 0x54), 4) == 1)
        return 0;
    if ((u[0x69] & 4) != 0)
        return 0;
    return 1;
}

/* 0x00209E00, 0x258 bytes, matching. The highest stage unit ground at point `p` (each unit once). */
float func_00209E00(float *p)
{
    u32 *c;
    float h = 0.0f;

    func_001185B0((u8 *)PS2_PTR(0x700001E0), 0x50);
    for (c = (u32 *)PS2_PTR(func_001946A0(p, 1)); c != 0; c = (u32 *)PS2_PTR(c[1])) {
        u32 i = c[0];
        u8 *seen = (u8 *)PS2_PTR(0x700001E0) + (i >> 3);
        u8 bit = 1 << (i & 7);
        u8 *u;

        if ((bit & *seen) == 0) {
            *seen |= bit;
            u = UNITS + i * 0x70;
            if (unit_stands(u)) {
                if ((u[0x64] & 4) != 0) {
                    float *b = SU_BOXES + *(u16 *)(u + 0x56) * 8;

                    h = f_min(h, over_box(b, p) ? b[1] : 0.0f);
                } else {
                    h = f_min(h, func_00209BB0(u, p));
                }
            }
        }
    }
    return h;
}

/* 0x0020A060, 0x290 bytes, matching. The top of stage unit `u`'s collision boxes under `pos` (0 for
 * none): for each node shown (+0x5C bits) of the right kinds (0x001FF290 / 0x001FF2C0 with the
 * unit's info bytes 0 and 2), each of its boxes holding `pos` (within 0.1 along x and z): kind 4
 * its flat top, else its slope (0x00209310, turned by the node's +8 and the unit's +0x5B). */
float func_0020A060(u8 *u, float *pos)
{
    u32 k = *(u16 *)(u + 0x54);
    u8 *e = func_001FF140(k);
    u32 shown = *(u32 *)(u + 0x5C);
    float *b = SU_BOXES + *(u16 *)(u + 0x56) * 8;
    float h = 0.0f;
    int m0 = func_001FF100(k, 0) & 0xFF;
    int m2 = func_001FF100(k, 2) & 0xFF;
    u8 *n = e + 0x30;
    u8 *kinds;
    u32 count, i, j;
    int kd;

    for (i = 0; i < *(u16 *)(e + 4); i++, n = func_001FF230(n)) {
        if ((shown & 1 << i) == 0)
            continue;
        count = func_00207D80(*(u16 *)n);
        if (func_001FF290((u16 *)n, m0) != 1) {
            b += count * 8;
            continue;
        }
        if (func_001FF2C0((u16 *)n, m2) != 1) {
            b += count * 8;
            continue;
        }
        kinds = func_00207DA0(*(u16 *)n);
        for (j = 0; j < count; j++, b += 8) {
            if (over_box(b, pos)) {
                kd = kinds[j];
                if (kd == 4)
                    h = f_min(h, b[1]);
                else
                    h = f_min(h, slope_height(b, (n[8] + (kd + u[0x5B])) % 4, pos));
            }
        }
    }
    return h;
}
