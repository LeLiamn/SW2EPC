/*
 * weapon.c - weapons held by battlefield units (original source file Weapon.c: its name is passed
 * to the file loader at 0x0016CD30).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses. Units are reached by offset as in unit.c.
 *
 * Two tables come from LINKDATA_BNS: entry 0x56B, per unit kind 0x20 bytes (two sets of four
 * (motion, node) pairs from +3, then their modes at +0x13 / +0x15), and entry 0x56C, 0x30-byte
 * weapon records. 160 weapon objects of 0xB0 bytes live at 0x0056DC00; a flag per kind at
 * 0x00574A00 says whether its motions are loaded.
 *
 * Unlike most of the game, this file was built with CodeWarrior's loop unroller on (its clearing
 * loops are unrolled by 8), hence the pragma below.
 */

#define SW2E_FILE_WEAPON_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#define SW2E_OWN_PROTO_func_0016D220
#ifndef SW2E_PC
/* The original caller does not mask the last argument of this one. */
#define func_00208820 func_00208820_byte
#endif
#define func_0016D3F0 shared_0016D3F0   /* (static in this file) */
#define func_0016D580 shared_0016D580
#include "sw2e_protos.h"
#undef func_0016D3F0
#undef func_0016D580
#ifndef SW2E_PC
#undef func_00208820
void func_00208820(unsigned char *, unsigned int *, unsigned int *, int);
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

typedef u8 Unit;

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

#pragma opt_unroll_loops on

float fabsf(float x);
float sqrtf(float x);

#ifdef SW2E_PC
extern ps2ptr g_0045D294_a;                   /* (small data) the kinds' slot table (entry 0x56B) */
#define g_0045D294 ((u8 *)PS2_PTR(g_0045D294_a))
#define g_0045D294_SET(v) (g_0045D294_a = PS2_ADDR(v))
#else
extern u8 *g_0045D294;
#define g_0045D294_a (*(ps2ptr *)&g_0045D294)
#define g_0045D294_SET(v) (g_0045D294 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D298_a;                   /* (small data) the weapon records (entry 0x56C) */
#define g_0045D298 ((u8 *)PS2_PTR(g_0045D298_a))
#define g_0045D298_SET(v) (g_0045D298_a = PS2_ADDR(v))
#else
extern u8 *g_0045D298;
#define g_0045D298_a (*(ps2ptr *)&g_0045D298)
#define g_0045D298_SET(v) (g_0045D298 = (v))
#endif
extern u32 g_0045D29C;                   /* (small data) their count */
extern int g_0045D898[];                 /* the current scene (reached by lui/addiu here) */
extern u8 g_0056DC00[0xA0][0xB0];        /* the weapon objects */
extern u8 g_00574A00[0x8D];              /* per kind: motions loaded */
extern const char g_00424BB8[];          /* "Weapon.c" */

void func_0016D160(u8 *w);

/* 0x0016CD30, 0x150 bytes, matching. Loads the two weapon tables and clears the weapon objects and the
 * loaded flags. */
void func_0016CD30(void)
{
    int k;

    func_00102680(1, 0x56B);
    g_0045D294_SET(func_001026D0(1, 0x56B, 0, 1, 0, 0, g_00424BB8, 0x61));
    g_0045D29C = func_00102680(1, 0x56C) / 0x30;
    g_0045D298_SET(func_001026D0(1, 0x56C, 0, 1, 0, 0, g_00424BB8, 0x68));
    {
        u8 *p = g_0056DC00[0];

        for (k = 0; k < 0xA0; k++, p += 0xB0)
            func_0016D160(p);
    }
    for (k = 0; k < 0x8D; k++)
        g_00574A00[k] = 0;
}

/* 0x0016CE80, 0x30 bytes, matching. Frees the two weapon tables. */
void func_0016CE80(void)
{
    func_00102EC0(g_0045D294);
    g_0045D294_SET(0);
    func_00102EC0(g_0045D298);
    g_0045D298_SET(0);
    g_0045D29C = 0;
}

/* 0x0016CEB0, 0x80 bytes, matching. Clears the loaded flags. */
void func_0016CEB0(void)
{
    int k;

    for (k = 0; k < 0x8D; k++)
        g_00574A00[k] = 0;
}

/* 0x0016CF30, 0x10 bytes, matching. The slot record of unit kind `k`. */
u8 *func_0016CF30(int k)
{
    return g_0045D294 + k * 0x20;
}

/* 0x0016CF40, 0x70 bytes, matching. Weapon record `k` (0xCE-0xD5 map to 0x8B-0x92); 0 past the end. */
u8 *func_0016CF40(u32 k)
{
    if ((int)k >= 0xCE && (int)k <= 0xD1)
        k = k - 0x43;
    else if ((int)k >= 0xD2 && (int)k < 0xD6)
        k = k - 0x43;
    if (k < g_0045D29C)
        return g_0045D298 + k * 0x30;
    return 0;
}

/* 0x0016CFB0, 0xA4 bytes, matching. Whether all the slot motions of kind `k` are ready (func_001BD9B0). */
int func_0016CFB0(int k, void *a)
{
    int s;
    int i;
    u8 *r = func_0016CF30(k);

    for (s = 0; s < 2; s++, r += 8) {
        for (i = 0; i < 4; i++) {
            u8 m = r[3 + i * 2];

            if (m != 0xFF && func_001BD9B0(m, PS2_ADDR(a)) == 0)
                return 0;
        }
    }
    return 1;
}

/* 0x0016D060, 0xFC bytes, matching. Loads the slot motions of kind `k` (by func_001BDDB0 in scene 0x14,
 * the officer editor); marks the kind loaded. Whether all loaded. */
int func_0016D060(int k, void *a, void *b)
{
    int s;
    int i;
    u8 *r = func_0016CF30(k);

    for (s = 0; s < 2; s++, r += 8) {
        for (i = 0; i < 4; i++) {
            u8 m = r[3 + i * 2];

            if (m != 0xFF) {
                if (g_0045D898[0] == 0x14) {
                    if (func_001BDDB0(m, PS2_ADDR(a)) == 0)
                        return 0;
                } else if (func_001BDAE0(m, PS2_ADDR(a), PS2_ADDR(b)) == 0) {
                    return 0;
                }
            }
        }
    }
    g_00574A00[k] = 1;
    return 1;
}

/* 0x0016D160, 0x20 bytes, matching. Clears a weapon object. */
void func_0016D160(u8 *w)
{
    func_001185E0(w, 0xB0, 0);
}

/* 0x0016D180, 0x98 bytes, matching. Sets a weapon part's edge from six floats: its base (+0, w 1), its
 * direction (+0x10), the current (+0x20, +0x30) and previous (+0x40, +0x50) ends; +0x64 = 1. */
static void func_0016D180(u8 *e, const float *p)
{
    float end[4];

    F32(e, 0) = p[0];
    F32(e, 4) = p[1];
    F32(e, 8) = p[2];
    F32(e, 0xC) = 1.0f;
    F32(e, 0x10) = p[3];
    F32(e, 0x14) = p[4];
    F32(e, 0x18) = p[5];
    F32(e, 0x1C) = 0.0f;
    v4_add(end, e + 0x10, e);
    v4_copy(e + 0x20, e);
    v4_copy(e + 0x40, e);
    v4_copy(e + 0x30, end);
    v4_copy(e + 0x50, end);
    F32(e, 0x64) = 1.0f;
}

#define SCRATCH_W ((float *)PS2_PTR(0x70000030))   /* (scratchpad) the point (0, 0, 0, 1) */

/* Keeps an edge's ends as its previous ones (+0x20 / +0x30 into +0x40 / +0x50). */
static inline void keep_ends(u8 *w)
{
    int i;

    for (i = 0; i < 2; i++)
        v4_copy(w + i * 0x10 + 0x40, w + i * 0x10 + 0x20);
}

/* Point `v` placed by matrix `m` (divided by its w) into `out`. */
#define place(out, m, v)                                \
    do {                                                \
        m4_apply(out, m, v);                            \
        v4_div(out, out, (out)[3]);                     \
    } while (0)

/* 0x0016D220, 0x1C4 bytes, matching. Moves a weapon edge with matrix `m` (kept at +0x70): the previous
 * ends (+0x40, +0x50) kept; the base (+0) and its end (along x: the length +0x10 lengthened by
 * `grow`, times `scale` plus `add`, times `k`) placed into +0x20 / +0x30; `scale` kept at +0x64.
 * The divide by w of the second point is tested with the first point's w, as in the original. */
static void func_0016D220(float grow, float scale, float add, float k, float *e, const float *m)
{
    float end[4], x;
    u32 i;

    for (i = 0; i < 2; i++)
        v4_copy(e + i * 4 + 0x10, e + i * 4 + 8);
    m4_copy(e + 0x1C, m);
    e[0x19] = scale;
    if (e[3] != 1.0f)
        e[3] = 1.0f;
    x = e[4] < 0.0f ? e[4] - grow : e[4] + grow;
    x *= scale;
    x += add;
    x *= k;
    end[0] = e[0] + x;
    end[1] = e[1] + e[5];
    end[2] = e[2] + e[6];
    end[3] = 1.0f;
    v4_copy(e + 8, e);
    m4_apply(e + 8, e + 0x1C, e + 8);
    if (e[0xB] != 0.0f)
        v4_div(e + 8, e + 8, e[0xB]);
    v4_copy(e + 0xC, end);
    m4_apply(e + 0xC, e + 0x1C, e + 0xC);
    if (e[0xB] != 0.0f)
        v4_div(e + 0xC, e + 0xC, e[0xF]);
}

/* 0x0016D3F0, 0x18C bytes, matching. Whether a circle of radius `r` at `p` touches the segment a-b. */
static int func_0016D3F0(float r, const float *p, const float *a, const float *b)
{
    float r2 = r * r, dx, dy, t, q[4];
    int hit = 0;

    if (!(r2 < v_distxy2(p, a)) || !(r2 < v_distxy2(p, b)))
        return 1;
    dx = b[0] - a[0];
    dy = b[1] - a[1];
    t = (dx * (p[0] - a[0]) + dy * (p[1] - a[1])) / (dx * dx + dy * dy);
    if (0.0f <= t && !(1.0f < t)) {
        q[0] = dx * t + a[0];
        q[1] = dy * t + a[1];
        if (!(r2 < v_distxy2(p, q)))
            hit = 1;
    }
    return hit;
}

#define SEG_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SEG_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SEG_IN(v, lo, hi) (!((v) < (lo)) && (v) <= (hi))

/* 0x0016D580, 0x200 bytes, matching. Whether the segment a-b crosses the rectangle (x, y, width,
 * height). */
static int func_0016D580(const float *rc, const float *a, const float *b)
{
    float ax, bx, ay, y0, x1, y1, x0, by;
    float dx, dy, s, c, v0, v1;
    int hit = 0;

    bx = b[0];
    ax = a[0];
    if (!(SEG_MAX(ax, bx) < (x0 = rc[0])) && SEG_MIN(ax, bx) <= (x1 = x0 + rc[2])) {
        by = b[1];
        ay = a[1];
        if (!(SEG_MAX(ay, by) < (y0 = rc[1])) && SEG_MIN(ay, by) <= (y1 = y0 + rc[3])) {
            if ((SEG_IN(ax, x0, x1) && SEG_IN(ay, y0, y1)) || (SEG_IN(bx, x0, x1) && SEG_IN(by, y0, y1))) {
                hit = 1;
            } else if ((dy = by - ay) == 0.0f) {
                if (SEG_IN(ay, y0, y1))
                    hit = 1;
            } else if ((dx = bx - ax) == 0.0f) {
                if (SEG_IN(ax, x0, x1))
                    hit = 1;
            } else {
                s = dy / dx;
                c = 0.0f + ay - ax * s;
                v0 = 0.0f + c + s * x0;
                v1 = 0.0f + c + s * x1;
                if (!(SEG_MAX(v0, v1) < y0) && SEG_MIN(v0, v1) <= y1)
                    hit = 1;
            }
        }
    }
    return hit;
}

/* The least and the greatest coordinate k of the first four points of q. */
#define SEG_MIN4(q, k) SEG_MIN(q[0][k], SEG_MIN(q[1][k], SEG_MIN(q[2][k], q[3][k])))
#define SEG_MAX4(q, k) SEG_MAX(q[0][k], SEG_MAX(q[1][k], SEG_MAX(q[2][k], q[3][k])))
/* The box of the first four points of q reaches past (x0, y0)-(x1, y1) on every side. */
#define BOX_AROUND(q, x0, x1, y0, y1) \
    (SEG_MIN4(q, 1) < (y0) && SEG_MAX4(q, 1) > (y1) && SEG_MIN4(q, 0) < (x0) && SEG_MAX4(q, 0) > (x1))
/* 0x0016D780, 0xB58 bytes, matching. Whether the weapon quad `quad` (five points of 4 floats, the fifth
 * closing it) hits a body standing at `p`: an upright cylinder of height `h` and radius `r`.
 * Seen from the front (x, y) and from the side (z, y), an edge must cross the body's rectangle or
 * the quad must reach past it on every side; then seen from above (x, z), the quad reaching past
 * the body's square gives the hit point quad[0], else an edge touching the circle of radius `r`
 * gives (p.x, p.z, p.z, p.w). The hit point goes to `out`; 1 on a hit. */
int func_0016D780(float h, float r, float *quad, float *p, float *out)
{
    float q[5][4];
    float rc[4];
    float c[4];
    u32 i;
    int hit = 0;

    rc[0] = p[0] - r;
    rc[1] = p[1] - h;
    rc[2] = 2.0f * r;
    rc[3] = h;
    for (i = 0; i < 5; i++) {
        q[i][0] = quad[i * 4];
        q[i][1] = quad[i * 4 + 1];
    }
    for (i = 0; i < 4; i++) {
        if (func_0016D580(rc, q[i], q[i + 1]))
            break;
    }
    if (i >= 4 && !BOX_AROUND(q, rc[0], rc[0] + rc[2], rc[1], rc[1] + rc[3]))
        goto end;
    rc[0] = p[2] - r;
    for (i = 0; i < 5; i++) {
        q[i][0] = quad[i * 4 + 2];
        q[i][1] = quad[i * 4 + 1];
    }
    for (i = 0; i < 4; i++) {
        if (func_0016D580(rc, q[i], q[i + 1]))
            break;
    }
    if (i >= 4 && !BOX_AROUND(q, rc[0], rc[0] + rc[2], rc[1], rc[1] + rc[3]))
        goto end;
    for (i = 0; i < 5; i++) {
        q[i][0] = quad[i * 4];
        q[i][1] = quad[i * 4 + 2];
    }
    if (BOX_AROUND(q, p[0] - r, p[0] + r, p[2] - r, p[2] + r)) {
        hit = 1;
        v4_copy(out, quad);
    } else {
        v4_copy(c, p);
        c[1] = c[2];
        for (i = 0; i < 4; i++) {
            if (func_0016D3F0(r, c, q[i], q[i + 1])) {
                hit = 1;
                v4_copy(out, c);
                break;
            }
        }
    }
end:
    return hit;
}

extern float g_0056DBE0[6];              /* the edge of kinds 0x14-0x1B and 0x30-0x37 */
extern u8 g_006C3590[][0x30];            /* the weapon models */

u8 *func_001BE5E0(void);
u8 *func_001BE630(void);
void func_0016E910(u8 *slot);
void func_0016E860(u8 *slot);

/* 0x0016E2E0, 0x20 bytes, matching. Clears a weapon slot. */
void func_0016E2E0(u8 *slot)
{
    func_001185E0(slot, 0x70, 0);
}

/* A weapon slot (in the unit's slot records). */
typedef struct {
    float m[16];             /* the matrix given */
    u8 pad40[4];
    ps2ptr actor;            /* +0x44 the actor holding it */
    u8 kind, node;           /* +0x48 */
    u8 pad4A[2];
    Bits8 on;                /* +0x4C bit 5: keep the parts' ends */
    Bits8 trails;            /* +0x4D bit 0: with trails */
    u8 pad4E[2];
    ps2ptr parts[2];         /* +0x50 its two parts */
    ps2ptr extra[2];         /* +0x58 the extra parts (both hands, chains) */
    u8 pad60[8];
    float grow, scale;       /* +0x68 the motion's values */
} WeaponSlot;

/* A weapon object: an edge of a slot's weapon. */
typedef struct {
    float e[24];
    Bits8 on;                /* +0x60 bit 0 used, bit 1 (?), bit 2 (?) */
} WeaponPart;

/* The number of extra parts of weapon kind `k`. */
static inline int extra_parts(u8 k)
{
    if ((u32)(k - 0x3C) < 4)
        return 2;
    if ((u32)(k - 0x6C) < 4)
        return 2;
    if ((u32)(k - 0x64) < 4)
        return 2;
    if ((u32)(k - 0x68) < 4)
        return 1;
    return 0;
}

/* A free weapon object (flag 1 of +0x60 clear), taken and reset; 0 when all are in use. */
static inline u8 *take_weapon(void)
{
    u8 *w = g_0056DC00[0];
    int k;

    for (k = 0; k < 0xA0; k++, w += 0xB0) {
        if (BIT(w, 0x60, 0) == 0)
            return w;
    }
    return 0;
}

/* Marks weapon object `w` used and not drawn. */
#define weapon_use(w)                                   \
    do {                                                \
        ((WeaponPart *)PS2_PTR(w))->on.f0 = 1;          \
        ((WeaponPart *)PS2_PTR(w))->on.f1 = 0;          \
        ((WeaponPart *)PS2_PTR(w))->on.f2 = 0;          \
    } while (0)

/* 0x0016E300, 0x55C bytes, matching. Gives a slot weapon `kind` on node `node`: its parts (one or, with
 * `pair`, two edges from the weapon record; extra edges for kinds 0x3C-0x3F, 0x64-0x6F; the
 * shared edge for kinds 0x14-0x1B and 0x30-0x37), unless `no_parts`; its object (a plain one
 * with the kind's model, or with `actor` a model actor); flags +0x4C (1 on, 4 actor, 8 pair,
 * 0x10 no parts). Whether it worked. */
int func_0016E300(u8 *slot, int kind, u8 node, int actor, int pair, int no_parts)
{
    WeaponSlot *s = (WeaponSlot *)slot;
    int n, i;

    m4_unit(s->m);
    s->kind = kind;
    s->node = node;
    if (pair)
        n = 2;
    else
        n = 1;
    if (no_parts == 0) {
        const float *rec = (const float *)func_0016CF40(s->kind);

        for (i = 0; i < n; i++) {
            s->parts[i] = PS2_ADDR(take_weapon());
            weapon_use(s->parts[i]);
            func_0016D180((u8 *)PS2_PTR(s->parts[i]), rec + i * 6);
        }
        if ((u32)(s->kind - 0x3C) <= 3 || (u32)(s->kind - 0x6C) <= 3 || (u32)(s->kind - 0x64) <= 3
            || (u32)(s->kind - 0x68) <= 3) {
            int m = extra_parts(s->kind);

            for (i = 0; i < m; i++) {
                s->extra[i] = PS2_ADDR(take_weapon());
                weapon_use(s->extra[i]);
                func_0016D180((u8 *)PS2_PTR(s->extra[i]), rec);
            }
        }
        if ((u32)(s->kind - 0x30) <= 7 || (u32)(s->kind - 0x14) <= 7) {
            s->extra[0] = PS2_ADDR(take_weapon());
            weapon_use(s->extra[0]);
            func_0016D180((u8 *)PS2_PTR(s->extra[0]), g_0056DBE0);
        }
    }
    if (actor) {
        u8 *o = func_001BE630();

        s->actor = PS2_ADDR(o);
        if (o == 0) {
            func_0016E910(slot);
            return 0;
        }
        BIT(o, 0x20C, 0) = 1;
        func_00149620(PS2_PTR(s->actor), g_006C3590[kind], 0);
    } else {
        u8 *o;

        s->actor = PS2_ADDR(func_001BE5E0());
        o = PS2_PTR(s->actor);
        if (o == 0) {
            func_0016E910(slot);
            return 0;
        }
        BIT(o, 0x168, 0) = 1;
        func_0014FCA0(o, g_006C3590[kind]);
        U8(o, 0x165) = s->node;
    }
    s->on.f0 = 1;
    s->on.f1 = 0;
    s->on.f2 = (signed char)actor;
    s->on.f3 = (signed char)pair;
    s->on.f4 = (signed char)no_parts;
    s->on.f7 = 0;
    s->trails.f0 = 0;
    return 1;
}

typedef struct { u8 u[0x50]; ps2ptr a[2], b[2]; } PartSlots;
#define PART_A(q) ((u8 *)PS2_PTR(((PartSlots *)(q))->a[0]))
#define PART_B(q) ((u8 *)PS2_PTR(((PartSlots *)(q))->b[0]))
/* 0x0016E860, 0xB0 bytes, matching. Stops the trails of a weapon's parts. */
void func_0016E860(u8 *slot)
{
    u32 i, k;
    u8 *q;

    for (i = 0, q = slot; i < 2; i++, q += 4) {
        u8 *p = PTR(q, 0x50);

        if (p != 0 && PTR(p, 0x68) != 0) {
            func_002088C0(PTR(p, 0x68));
            PTR_SET(PART_A(q), 0x68, 0);
        }
    }
    for (i = 0; i < 2; i++, slot += 4) {
        u8 *p = PTR(slot, 0x58);

        if (p != 0 && PTR(p, 0x68) != 0) {
            func_002088C0(PTR(p, 0x68));
            PTR_SET(PART_B(slot), 0x68, 0);
        }
    }
}

void func_00208980(u8 *trail, void *m, int colour);

/* Frees weapon object `w` (flags 1, 2, 4 of +0x60). */
#define weapon_free(w)                                  \
    do {                                                \
        ((WeaponPart *)PS2_PTR(w))->on.f0 = 0;          \
        ((WeaponPart *)PS2_PTR(w))->on.f1 = 0;          \
        ((WeaponPart *)PS2_PTR(w))->on.f2 = 0;          \
    } while (0)

/* 0x0016E910, 0x198 bytes, matching. Empties a weapon slot: its object released, its trails stopped
 * (flag 1 of +0x4D), its parts freed, the slot cleared. */
void func_0016E910(u8 *slot)
{
    WeaponSlot *s = (WeaponSlot *)slot;
    int i;

    if (s->actor != 0) {
        if (s->on.f2) {
            U32(PS2_PTR(s->actor), 0x1E8) = 0;
            BIT(PS2_PTR(s->actor), 0x20C, 0) = 0;
        } else {
            U32(PS2_PTR(s->actor), 0x160) = 0;
            BIT(PS2_PTR(s->actor), 0x168, 0) = 0;
        }
    }
    s->actor = 0;
    if (s->trails.f0)
        func_0016E860(slot);
    for (i = 0; i < 2; i++) {
        if (s->parts[i] != 0)
            weapon_free(s->parts[i]);
    }
    for (i = 0; i < 2; i++) {
        if (s->extra[i] != 0)
            weapon_free(s->extra[i]);
    }
    func_0016E2E0(slot);
}

/* A 16-byte vector copied as one quadword (lq/sq). */
#ifdef SW2E_PC
typedef struct { u32 w[4]; } Q16W;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16W;
#endif

/* 0x0016EAB0, 0x68 bytes, matching. Starts a part's trail (+0x68) on its edge: from the base to the base
 * plus the length (lengthened by `grow`) times the scale +0x64. */
void func_0016EAB0(float grow, float *e)
{
    u8 *t = PS2_LOADP(u8 *, &e[0x1A]);
    float len;

    v4_copy(t + 0x20, SCRATCH_W);
    v4_copy(t + 0x30, SCRATCH_W);
    len = e[4] < 0.0f ? e[4] - grow : e[4] + grow;
    len *= e[0x19];
    F32(t, 0x20) = e[0] + len;
    F32(t, 0x30) = e[0];
}

/* 0x0016EB20, 0x6C bytes, matching. The same without the scale, when the part has a trail. */
static void func_0016EB20(float grow, float *e)
{
    u8 *t = PS2_LOADP(u8 *, &e[0x1A]);

    if (t == 0)
        return;
    v4_copy(t + 0x20, SCRATCH_W);
    v4_copy(t + 0x30, SCRATCH_W);
    F32(t, 0x20) = e[0] + (e[4] < 0.0f ? e[4] - grow : e[4] + grow);
    F32(t, 0x30) = e[0];
}

/* 0x0016EB90, 0x20 bytes, matching. Sets a trail's matrix and colour, if there is one. */
static void func_0016EB90(u8 *trail, void *m, int colour)
{
    if (trail != 0)
        func_00208980(trail, m, colour);
}

/* 0x0016EBB0, 0xDC bytes, matching. Sets the matrix and colour of a slot's trails (+0x58 not for the
 * kinds held between two hands). */
static void func_0016EBB0(u8 *slot, void *m, int colour)
{
    u32 i;
    u8 *p;

    for (i = 0, p = slot; i < 2; i++, p += 4) {
        if (PTR(p, 0x50) != 0)
            func_0016EB90(PTR(PTR(p, 0x50), 0x68), m, colour);
    }
    if (PTR(slot, 0x58) != 0 && (u32)(U8(slot, 0x48) - 0x30) > 7 && (u32)(U8(slot, 0x48) - 0x14) > 7)
        func_0016EB90(PTR(PTR(slot, 0x58), 0x68), m, colour);
    if (PTR(slot, 0x5C) != 0)
        func_0016EB90(PTR(PTR(slot, 0x5C), 0x68), m, colour);
}

typedef unsigned long long u64;

#define g_70000158 PS2_GETP(u32 *, 0x70000158)         /* the DMA chain's write cursor */
#define g_70000158_SET(v) PS2_SETP(0x70000158, v)

/* ---- Weapon slots: the parts follow the holder's nodes ---- */

float sqrtf(float x);
void *func_0014F810(void *actor, u32 node);   /* (model.c) a node's world matrix */

#define SLOT_NODE(s, n) ((float *)func_0014F810(PS2_PTR((s)->actor), (u8)(n)))
#define PART_TRAIL(p) PTR(p, 0x68)

/* The distance between the world positions of two node matrices (times the point (0, 0, 0, 1),
 * divided by w), placed into `p` and `q`. */
static inline float node_dist(float *p, float *q, const float *a, const float *b)
{
    place(p, a, SCRATCH_W);
    place(q, b, SCRATCH_W);
    return v_dist(q, p);
}

/* Moves part `e` with node matrix `m`. */
static inline void part_move(WeaponSlot *s, float *e, float *m, int colour)
{
    func_0016D220(s->grow, s->scale, 0.0f, 1.0f, e, m);
    if (s->trails.f0)
        func_0016EB90(PART_TRAIL(e), m, colour);
    if (s->on.f5)
        keep_ends((u8 *)e);
}

/* The same for a chain's part, `len` long. */
static inline void chain_move(WeaponSlot *s, float *e, float *m, float len, int colour)
{

    func_0016D220(0.0f, len, s->grow, s->scale, e, m);
    if (s->trails.f0) {
        func_0016EB20(len, e);
        func_0016EB90(PART_TRAIL(e), m, colour);
    }
    if (s->on.f5)
        keep_ends((u8 *)e);
}

/* Only the trail of a chain's part. */
static inline void chain_trail(WeaponSlot *s, float *e, float *m, float len, int colour)
{

    if (s->trails.f0) {
        func_0016EB20(len, e);
        func_0016EB90(PART_TRAIL(e), m, colour);
    }
}

/* 0x0016EC90, 0xC44 bytes, matching. Places weapon slot `slot` for the frame: the matrix `node` kept,
 * then by kind: 0x3C-0x3F (a weapon in each hand: parts on nodes 1, 2, 3), 0x64-0x6B (parts on
 * nodes 0, 1(, 2)), 0x6C-0x6F (a chain: each part spans from one node to the next, its length
 * the distance), others (the parts on the slot's own matrix). When `moving` and `hit` the parts'
 * edges move (0x0016D220, with `rate` / `f`), else only the trails follow; trails get the node
 * matrix and `colour`. */
#pragma push
#pragma inline_depth(8)
void func_0016EC90(float rate, float f, WeaponSlot *s, u8 *node, int colour, int moving, int hit)
{
    int i, n;
    float *e, *m;

    s->grow = f;
    s->scale = rate;
    m4_copy(s->m, node);
    if ((u32)(s->kind - 0x3C) < 4) {
        e = (float *)PS2_PTR(s->parts[0]);
        if (moving && hit) {
            m = SLOT_NODE(s, 1);
            part_move(s, e, m, colour);
            for (i = 0; i < 2; i++) {
                e = (float *)PS2_PTR(s->extra[i]);
                m = SLOT_NODE(s, i + 2);
                part_move(s, e, m, colour);
            }
        } else if (s->trails.f0) {
            func_0016EB90(PART_TRAIL(e), SLOT_NODE(s, 1), colour);
            for (i = 0; i < 2; i++) {
                e = (float *)PS2_PTR(s->extra[i]);
                m = SLOT_NODE(s, i + 2);
                func_0016EB90(PART_TRAIL(e), m, colour);
            }
        }
    } else if ((u32)(s->kind - 0x64) <= 3 || (u32)(s->kind - 0x68) <= 3) {
        e = (float *)PS2_PTR(s->parts[0]);
        if (moving && hit) {
            m = SLOT_NODE(s, 0);
            part_move(s, e, m, colour);
            n = extra_parts(s->kind);
            for (i = 0; i < n; i++) {
                float *e = (float *)PS2_PTR(s->extra[i]);
                float *m = SLOT_NODE(s, i + 1);

                part_move(s, e, m, colour);
            }
        } else if (s->trails.f0) {
            func_0016EB90(PART_TRAIL(e), SLOT_NODE(s, 0), colour);
            n = extra_parts(s->kind);
            for (i = 0; i < n; i++) {
                e = (float *)PS2_PTR(s->extra[i]);
                m = SLOT_NODE(s, i + 1);
                func_0016EB90(PART_TRAIL(e), m, colour);
            }
        }
    } else if ((u32)(s->kind - 0x6C) < 4) {
        e = (float *)PS2_PTR(s->parts[0]);
        if (moving && hit) {
            float p[4], q[4];

            m = SLOT_NODE(s, 1);
            chain_move(s, e, m, node_dist(p, q, m, SLOT_NODE(s, 0)), colour);
            for (i = 0; i < 2; i++) {
                e = (float *)PS2_PTR(s->extra[i]);
                m = SLOT_NODE(s, i + 2);
                chain_move(s, e, m, node_dist(p, q, m, SLOT_NODE(s, i + 1)), colour);
            }
        } else if (s->trails.f0) {
            float p[4], q[4];

            m = SLOT_NODE(s, 1);
            chain_trail(s, e, m, node_dist(p, q, m, SLOT_NODE(s, 0)), colour);
            for (i = 0; i < 2; i++) {
                e = (float *)PS2_PTR(s->extra[i]);
                m = SLOT_NODE(s, i + 2);
                chain_trail(s, e, m, node_dist(p, q, m, SLOT_NODE(s, i + 1)), colour);
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            e = (float *)PS2_PTR(s->parts[i]);
            if (e != 0 && moving && hit) {
                func_0016D220(s->grow, s->scale, 0.0f, 1.0f, e, s->m);
                if (s->on.f5)
                    keep_ends((u8 *)e);
            }
        }
        if (moving && s->trails.f0)
            func_0016EBB0((u8 *)s, s->m, colour);
    }
    s->on.f5 = 0;
}
#pragma pop

extern float g_00406580[0x38];           /* per kind: the reach of a two-handed weapon's end */
extern float g_004065A0[0x38];           /* the same, on the other side */

u32 *func_0016F9B0(u32 *d, float *a, float *b, int r, int g, int bl, int al);
u32 *func_0016FD00(u32 *d, float *a, float *b, int r, int g, int bl, int al);

/* 0x0016F8E0, 0xD0 bytes, matching. Starts a trail for an edge: from its end (the length lengthened by
 * `grow`, times the scale) to its base. Whether it started. */
int func_0016F8E0(float grow, float *e, int player)
{
    float a[4], b[4];
    u8 *t;

    if (e == 0)
        return 0;
    v4_copy(a, SCRATCH_W);
    v4_copy(b, SCRATCH_W);
    a[0] = e[4];
    if (a[0] < 0.0f)
        a[0] = a[0] - grow;
    else
        a[0] = a[0] + grow;
    a[0] *= e[0x19];
    b[0] = e[0];
    a[0] += b[0];
    t = func_002087A0();
    PS2_STOREP(u8 *, &e[0x1A], t);
    if (t != 0) {
        func_00208820(t, (u32 *)a, (u32 *)b, player);
        return 1;
    }
    return 0;
}

/* 0x001700A0, 0x50 bytes, matching. Draws a slot's weapon object (not with flag 0x80): a model actor
 * (flag 4) or a plain object. */
void func_001700A0(u8 *slot, u32 alpha)
{
    if (!BIT(slot, 0x4C, 7)) {
        if (BIT(slot, 0x4C, 2))
            func_0014F0E0(PTR(slot, 0x44), alpha);
        else
            func_0014F970(PTR(slot, 0x44));
    }
}

/* Whether an edge is drawn (+0x60 bit 1). */
static inline void edge_on(u8 *w, signed char on)
{
    BIT(w, 0x60, 1) = on;
}

/* The slot's first frame (+0x4C bit 6). */
static inline void first_frame(u8 *slot, int on)
{
    BIT(slot, 0x4C, 6) = on;
}

/* 0x001700F0, 0x20C bytes, matching. Places the edge (+0x58) of a two-handed weapon held between two
 * nodes (`on`): from node `ma` to the kind's reach along node `mb` (the table by `side`); on
 * the first frame (flag 0x40 of +0x4C) the previous ends too. */
void func_001700F0(u8 *slot, int on, float *ma, float *mb, int side)
{
    u8 *w = PTR(slot, 0x58);
    float a[4], b[4];

    edge_on(w, on);
    if (on == 0)
        return;
    keep_ends(w);
    v4_copy(b, SCRATCH_W);
    m4_apply(a, ma, SCRATCH_W);
    v4_div(w + 0x20, a, a[3]);
    if (side != 0) {
        b[0] = g_004065A0[U8(slot, 0x48)];
        m4_apply(b, mb, b);
        v4_div(w + 0x30, b, b[3]);
    } else {
        b[0] = g_00406580[U8(slot, 0x48)];
        m4_apply(b, mb, b);
        v4_div(w + 0x30, b, b[3]);
    }
    if (BIT(slot, 0x4C, 6))
        keep_ends(w);
    first_frame(slot, 0);
}

/* Appends a DMA tag, a VIF word to the frame's packet (SP 0x158). */
#ifdef SW2E_PC
#define PK_WORD(v) ((*(u32 *)PS2_PTR(0x70000158)) += 4, *(u32 *)PS2_PTR((*(u32 *)PS2_PTR(0x70000158)) - 4) = (v))
#define PK_TAG(v) (PK_WORD(v), PK_WORD(0))
#else
#define PK_AT (*(u32 **)0x70000158)
#define PK_WORD(v) (*PK_AT++ = (v))
#define PK_TAG(v)                                        \
    do {                                                \
        u32 *w_ = PK_AT;                                \
                                                        \
        w_[0] = (v);                                    \
        w_[1] = 0;                                      \
        PK_AT = w_ + 2;                                 \
    } while (0)
#endif

/* 0x00170300, 0x204 bytes, matching. Draws a two-handed weapon's two lines (from node `ma` to the reaches
 * along `mb` and `mc`) as a GS packet. */
void func_00170300(u8 *slot, float *ma, float *mb, float *mc)
{
    float a[4], b[4], c[4];

    v4_copy(b, SCRATCH_W);
    v4_copy(c, SCRATCH_W);
    b[0] = g_00406580[U8(slot, 0x48)];
    c[0] = g_004065A0[U8(slot, 0x48)];
    m4_apply(a, ma, SCRATCH_W);
    v4_div(a, a, a[3]);
    place(b, mb, b);
    place(c, mc, c);
    PK_TAG(0x10000002);
    PK_WORD(0x11000000);
    PK_WORD(0x50000002);
    {
        u64 *q = (u64 *)g_70000158;

        q[0] = 0x1000000000008001ULL;
        q[1] = 0xE;
        q[2] = 0;
        q[3] = 8;
        g_70000158_SET((u32 *)(q + 4));
    }
    g_70000158_SET(func_0016FD00(g_70000158, a, b, 0x80, 0x80, 0x80, 0x80));
    g_70000158_SET(func_0016FD00(g_70000158, a, c, 0x80, 0x80, 0x80, 0x80));
}

/* 0x00170510, 0x18C bytes, matching. The edge of the kinds held at both ends (0x14-0x1B): from 16 along
 * node `ma` to 14 along `mb`. */
void func_00170510(u8 *slot, int on, float *ma, float *mb)
{
    u8 *w = PTR(slot, 0x58);
    float a[4], b[4];

    edge_on(w, on);
    if (on == 0)
        return;
    keep_ends(w);
    v4_copy(a, SCRATCH_W);
    v4_copy(b, SCRATCH_W);
    a[0] = 16.0f;
    b[0] = 14.0f;
    m4_apply(a, ma, a);
    v4_div(w + 0x20, a, a[3]);
    m4_apply(b, mb, b);
    v4_div(w + 0x30, b, b[3]);
    if (BIT(slot, 0x4C, 6))
        keep_ends(w);
    first_frame(slot, 0);
}

/* 0x001706A0, 0x100 bytes, matching. Draws that weapon's line (16 along `ma` to 14 along `mb`). */
void func_001706A0(u8 *slot, float *ma, float *mb)
{
    float a[4], b[4];

    v4_copy(a, SCRATCH_W);
    v4_copy(b, SCRATCH_W);
    a[0] = 16.0f;
    b[0] = 14.0f;
    place(a, ma, a);
    place(b, mb, b);
    g_70000158_SET(func_0016F9B0(g_70000158, a, b, 0xBE, 0x80, 0x80, 0x42));
}

/* The kinds' groups (inlined in the original). */
static inline int weapon_group(int k)
{
    if (k <= 0x19)
        return k;
    if (!(k < 0x3E) && k < 0x49)
        return 0x26;
    if (!(k < 0x49) && k < 0x54)
        return 0x2A;
    if (!(k < 0x54) && k < 0x5D)
        return 0x20;
    if (!(k < 0x5D) && k < 0x68)
        return 0x21;
    return k;
}

/* 0x001707A0, 0x104 bytes, matching. The entry for weapon kind `k` in a table at `base` (kinds 0-0x19
 * 4 bytes each; the groups 0x3E-0x48, 0x49-0x53, 0x54-0x5C, 0x5D-0x67 at +0x68 / +0x6C /
 * +0x70 / +0x70); 0x6A for the others, as in the original. */
int func_001707A0(int k, int base)
{
    k = weapon_group(k);
    if (k >= 0 && k < 0x1A)
        return base + k * 4;
    switch (k) {
    case 0x26:
        return base + 0x68;
    case 0x2A:
        return base + 0x6C;
    case 0x20:
    case 0x21:
        return base + 0x70;
    }
    return 0x6A;
}
