/*
 * item_glow.c - pools behind the battle's hit effects and item drops: 0x40 glows of 0x20 bytes at
 * 0x00755060, 0x40 position slots of 0x10 bytes at 0x00755860 (used flags at 0x00755C60), and
 * the saved item drops (16 of 0x20 bytes at 0x00752F90) of the 16 items at 0x00753190 (0x1A0
 * bytes each); item drops, effect spawning with glows (0x0024EB90) and their release, glow drawing.
 * Probably part of ItemModel.c (whose name is used at 0x0024BCA0): 0x0024BC60-0x0024F89C.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Glow record: +0x00 / +0x04 position pointers, +0x08 scale (1.0), +0x0C / +0x10 position slots
 * (0x40 = none), +0x14 its layer (0x30 = none), +0x1C its index, +0x1D in use, +0x1E fading,
 * +0x1F its effect group (0x10 = none).
 */

#define SW2E_FILE_ITEM_GLOW_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#ifndef SW2E_PC
#define func_0019E820 func_0019E820_void   /* the original passes it the player (unused) */
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0019E820
void func_0019E820(int side);
#define GIVE_WEAPON(side) func_0019E820(side)
#else
#define GIVE_WEAPON(side) func_0019E820()
#endif
unsigned char *func_0024CE50(float y, int kind, unsigned int *pos, unsigned int *dir);
unsigned int *func_001CAC90(unsigned int *p, unsigned char *o, float f, unsigned int fog);

typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} IgBits8;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00669D60[];                  /* the settings */
extern u8 g_00755060[0x40][0x20];        /* the glows */
extern u8 g_00755860[0x40][0x10];        /* the position slots */
extern u8 g_00755C60[0x40];              /* their used flags */
extern u8 *g_00755020[0x10];             /* the glow effect groups */
extern u8 g_00752F90[0x10][0x20];        /* the saved item drops */
extern u8 g_00753190[0x10][0x1A0];       /* the items */
extern int g_0045D504;                   /* (small data) free glows */
extern u32 g_0045D508;                   /* (small data) the first free glow */
extern u32 g_0045D50C;                   /* (small data) free position slots */
extern u32 g_0045D510;                   /* (small data) the first free position slot */

#define U(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(float *)((u8 *)(p) + (o)))
#define P(p, o) ((u8 *)PS2_PTR(U(p, o)))
#define BIT(p, o, n) (((IgBits8 *)((u8 *)(p) + (o)))->f##n)
#define SP_UNIT PS2_PTR(0x70000000)          /* the unit matrix kept in the scratchpad */
#define SP_D60 (*(u32 *)PS2_PTR(0x70000D60))
#define SP_D64 (*(u32 *)PS2_PTR(0x70000D64))

void func_0011EB80(void *to, const void *from, int n);
void func_0024F850(u32 k);

/* A ground height query (func_001F2BF0). */
typedef struct {
    SW2E_PFIELD(u32 *) pos;
    u32 unknown_04[3];
    float ground;            /* +0x10 the ground height found */
    u32 unknown_14[11];
} GroundQuery;

typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16I;   /* a quadword (lq/sq copies) */

/* 0x0024E3C0, 0x74 bytes, matching. Drops item `kind` (value `v`) on the ground at `pos`. */
void func_0024E3C0(float v, int kind, u32 *pos)
{
    u8 out[16];
    struct {
        SW2E_PFIELD(u32 *) pos;
        u32 unknown_04[3];
        float ground;
        u32 unknown_14[7];
    } q;                     /* a 0x30-byte ground query here */
    Q16I p;
    u8 *it;

    v4_copy(&p, pos);
    SW2E_PSET(q.pos, p.w);
    func_001F2BF0((unsigned char *)(&q));
    *(float *)&p.w[1] = q.ground - 50.0f;
    it = func_0024CE50(q.ground, kind, p.w, (u32 *)out);
    if (it != 0)
        *(float *)(it + 0x198) = v;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0024E440, 0x68 bytes, matching. Clears the saved item drops. */
void func_0024E440(void)
{
    u8 *p = g_00752F90[0];
    int k;

    for (k = 0; k < 0x10; k++, p += 0x20) {
        *(int *)(p + 0x10) = 0x17;
        *(int *)(p + 0x14) = 0;
    }
}
#pragma pop

/* 0x0024E4B0, 0x9C bytes, matching. Saves the items lying around into save image `p`; its end. */
u8 *func_0024E4B0(u8 *p)
{
    int k;
    u8 *it;
    u8 *d;

    func_0024E440();
    it = g_00753190[0];
    d = g_00752F90[0];
    for (k = 0; k < 0x10; k++) {
        if (((IgBits8 *)(it + 0x19F))->f0) {
            *(u32 *)(d + 0x10) = it[0x19D];
            *(float *)(d + 0x14) = *(float *)(it + 0x198);
            v4_copy(d, it + 0x170);
        }
        it += 0x1A0;
        d += 0x20;
    }
    func_0011EB80(p, g_00752F90, 0x200);
    func_0024E440();
    return p + 0x200;
}

/* 0x0024E550, 0x64 bytes, matching. Drops again the items of saved list `d`. */
void func_0024E550(u8 *d)
{
    int k;
    u8 *p = d;

    for (k = 0; k < 0x10; k++, p += 0x20) {
        int kind = *(int *)(p + 0x10);

        if (kind < 0x17 && kind >= 0)
            func_0024E3C0(*(float *)(p + 0x14), kind, (u32 *)p);
    }
}

/* 0x0024E5C0, 0x94 bytes, matching. Takes a position slot (its number into `*k`; 0x40 when none). */
static u8 *func_0024E5C0(u32 *k)
{
    u8 *p = 0;

    if (g_0045D510 < 0x40) {
        p = g_00755860[g_0045D510];
        g_00755C60[g_0045D510] = 1;
        g_0045D50C--;
        *k = g_0045D510;
        while (g_0045D510 < 0x40) {
            if (g_00755C60[g_0045D510] == 0)
                break;
            g_0045D510++;
        }
    } else {
        *k = 0x40;
    }
    return p;
}

/* 0x0024E660, 0x70 bytes, matching. Takes a glow. */
u8 *func_0024E660(void)
{
    u8 *g = 0;

    if (g_0045D508 < 0x40) {
        g = g_00755060[g_0045D508];
        g[0x1D] = 1;
        g_0045D504--;
        while (g_0045D508 < 0x40) {
            if (g_00755060[g_0045D508][0x1D] == 0)
                break;
            g_0045D508++;
        }
    }
    return g;
}

/* 0x0024E6D0, 0xB4 bytes, matching. Frees glow `g` (and its position slots and layer). */
void func_0024E6D0(u8 *g)
{
    if (g == 0)
        return;
    if (g[0x1D] == 0)
        return;
    g[0x1D] = 0;
    *(u32 *)(g + 0) = 0;
    *(u32 *)(g + 4) = 0;
    func_0024F850(*(u32 *)(g + 0xC));
    func_0024F850(*(u32 *)(g + 0x10));
    *(u32 *)(g + 0xC) = 0x40;
    *(u32 *)(g + 0x10) = 0x40;
    g[0x1E] = 0;
    *(float *)(g + 8) = 1.0f;
    g[0x1F] = 0x10;
    if (*(u32 *)(g + 0x14) < 0x30) {
        func_002A8030(*(u32 *)(g + 0x14));
        *(u32 *)(g + 0x14) = 0x30;
    }
    if (g_0045D508 >= g[0x1C])
        g_0045D508 = g[0x1C];
    g_0045D504++;
}

extern u32 g_0045D2C0;                   /* (small data) the camera drawn with */

/* Whether clip position `c` lies outside the view (any of x, y, z beyond +-w). */
static inline int clipped(const float *c)
{
    float w = c[3];

    if (c[0] < -w || c[0] > w)
        return 1;
    if (c[1] < -w || c[1] > w)
        return 1;
    if (c[2] < -w || c[2] > w)
        return 1;
    return 0;
}

/* Whether effect object `o` is out of view, its clip position being `c` (never with its flag 0x20). */
static inline int hidden_at(u8 *o, const float *c)
{
    int out;
    float w = c[3];
    float x = c[0];

    if (x < -w || x > w)
        out = 1;
    else if (c[1] < -w || c[1] > w)
        out = 1;
    else if (c[2] < -w || c[2] > w)
        out = 1;
    else
        out = 0;
    if (out && !(U(o, 0x34) & 0x20))
        return 1;
    return 0;
}

/* A vector seen as numbers, coordinates or a colour. */
typedef union {
    float f[4];
    struct { float x, y, z, w; } p;
    struct { float r, g, b, a; } c;
} Vec;

/* 0x0024E790, 0x2EC bytes, matching. Draws glow `g` (+0 position, +4 direction, +8 size, +0x1F kind)
 * into the packet at `pkt` when its kind's effect object (0x00755020) is shown and in view: a
 * GIF tag, a basis built from the direction (side, up, forward), the position, then the object
 * (0x001CAC90). Returns the packet's end. */
u32 func_0024E790(u32 pkt, u8 *g)
{
    float c[4];
    int kind = g[0x1F];
    Vec up = {{0.0f, 1.0f, 0.0f, 0.0f}};   /* the up vector the glows are built with */
    u8 *o = g_00755020[kind];

    if (o != 0) {
        m4_apply(c, (u8 *)PS2_PTR(g_0045D2C0) + 0x180, P(g, 0));
        if (!hidden_at(o, c) && (U(o, 0x38) & 0xC) == 0) {
            u32 fog = func_001CC6C0(U(o, 0x34), (const float *)P(g, 0));
            u32 *p = (u32 *)PS2_PTR(pkt);
            u32 *v;
            float *m;
            float *last;
            u32 *end;
            const void *at;
            const void *row;

            p[0] = 0x10000005;
            p[1] = 0;
            v = p + 2;
            v[0] = 0x11000000;
            v[1] = 0x6C050013;
            m = (float *)(v + 2);
            at = P(g, 0);
            v4_copy(m + 12, at);
            v4_normal(m + 8, P(g, 4));
            v4_cross(m, m + 8, up.f);
            v4_cross(m + 4, m, m + 8);
            v4_normal(m, m);
            v4_normal(m + 4, m + 4);
            last = m + 16;
            end = (u32 *)(last + 4);
            row = PS2_PTR(0x700000C0);
            v4_copy(last, row);
            SP_D64 = 0;
            pkt = PS2_ADDR(func_001CAC90(end, o, F(g, 8), fog));
        }
    }
    return pkt;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0024EA80, 0x108 bytes, matching. Resets the pools. */
void func_0024EA80(void)
{
    u32 k;

    g_0045D510 = 0;
    g_0045D50C = 0x40;
    for (k = 0; k < 0x40; k++)
        g_00755C60[k] = 0;
    g_0045D508 = 0;
    g_0045D504 = 0x40;
    for (k = 0; k < 0x40; k++) {
        u8 *g = g_00755060[k];

        func_00118850(g, 0x20);
        g[0x1C] = k;
        *(float *)(g + 8) = 1.0f;
        *(u32 *)(g + 0xC) = 0x40;
        *(u32 *)(g + 0x10) = 0x40;
        g[0x1E] = 0;
        g[0x1F] = 0x10;
        *(u32 *)(g + 0x14) = 0x30;
    }
    for (k = 0; k < 0x10; k++)
        g_00755020[k] = 0;
}
#pragma pop

/* Whether unit `u` plays / camera `c` is off? */
static inline int plays(u8 *u)
{
    return BIT(u, 0x198, 1);
}
static inline int camera_off(u8 *c)
{
    return BIT(c, 0x230, 0);
}

/* Effect tables, by effect number (0..0x82). */
typedef struct { int first, second; } EffectPair;
extern EffectPair g_0043D590[];          /* the two effect objects (0x18B: none) */
extern EffectPair g_0043D9B0[];          /* their flags */
extern int g_0043DDD0[];                 /* the hit spark (0x18B: none) */
extern u32 g_0043DFE0[];                 /* its flags */
extern u8 g_0043E1F0[];                  /* the spark follows the direction */
extern u8 g_0043E280[];
extern u8 g_0043E310[];                  /* the effect's kind */
extern u8 g_0043E3A0[];                  /* its sound (7: none) */
extern u8 g_0043E430[];                  /* a player's rumble? (0x1F: none) */
extern u8 g_0043E4C0[];                  /* its glow group (0x10: none) */
extern float g_00424D00[4];              /* the up vector (0, 1, 0, 0)? */
extern float g_005B4C80[4][4];           /* the first camera's clip matrix */
extern float g_005B4EC0[4][4];           /* the second camera's */
extern u8 g_005B4BC0[][0x240];           /* the cameras */
extern u8 g_00574DE0[][0x630];           /* the units */

/* 0x0024EB90, 0xB1C bytes. Starts effect `effect` (0..0x82) at `pos` going `dir` for `unit`
 * (0: none; kinds 0x45/0x48 add the unit's +0x182; a unit or its mount with 0x0016C040 set
 * plays it as a player's, flag 0x200): its two effect objects (tables 0x0043D590 / 0x0043D594
 * with flags 0x0043D9B0 / 0x0043D9B4; kept into *out1 / *out2 when flag bit 0 is set), a glow
 * of kind 0x0043E4C0 (record into *glow; effect 0x75 copies its direction into a slot of its
 * own), and, in view, the hit spark of 0x0043DDD0 (unit kinds 5 and 11 use other sparks for
 * effects 9/100, 10, 11, 0x1D; 0x60 adds 0xBD; 0x65 / 0x69 throw two more sparks 120 degrees
 * apart on a circle of 150 / 130 about the direction), its sound 0x0043E3A0 and a player's
 * rumble? 0x0043E430. */
void func_0024EB90(int effect, u32 *out1, u32 *out2, u32 *glow, float *pos, float *dir, u8 *unit)
{
    float mat[4][4], basis[4][4], v[4], c[4];
    int player, ok, culled, eff, ukind;
    u32 flag, flags, slot, kind;
    u8 *o;
    float radius, *turn;

    if (unit != 0) {
        player = func_0016C040(unit);
        ukind = unit[0xD4];
        if (effect == 0x45 || effect == 0x48)
            effect += unit[0x182];
        if (*(int *)(unit + 0x118) == 0x3C && U(unit, 0x28C) != 0)
            player = func_0016C040(P(unit, 0x28C));
    } else {
        player = 0;
        ukind = 0xF;
    }
    if (effect >= 0x83)
        return;
    if (effect >= 0xFF)
        return;
    if (player == 0)
        ok = func_001C8BE0(g_0043E280[effect], (int)PS2_ADDR(pos));
    else
        ok = 1;
    if (!ok)
        return;
    flag = player != 0 ? 0x200 : 0;
    eff = g_0043D590[effect].first;
    SP_D60 = kind = g_0043E310[effect];
    if (eff != 0x18B) {
        slot = g_0043E4C0[effect];
        if (slot != 0x10) {
            if (g_00755020[slot] == 0)
                g_00755020[slot] = func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir),
                                                 flag | 0x20000000 | g_0043D9B0[effect].first);
            if (g_00755020[slot] != 0) {
                o = func_0024E660();
                *glow = PS2_ADDR(o);
                if (o != 0) {
                    U(PS2_PTR(*glow), 0) = PS2_ADDR(pos);
                    U(PS2_PTR(*glow), 4) = PS2_ADDR(dir);
                    ((u8 *)PS2_PTR(*glow))[0x1F] = slot;
                    ok = 0;
                    if (kind == 0xD) {
                        m4_unit(mat);
                        v4_copy(mat[3], pos);
                        U(PS2_PTR(*glow), 0x14) = (u32)func_002A7F20(0x10, (u8 *)mat);
                    }
                    if (effect == 0x75) {
                        if (g_0045D50C > 1) {
                            o = func_0024E5C0((u32 *)((u8 *)PS2_PTR(*glow) + 0x10));
                            v4_copy(o, P(PS2_PTR(*glow), 4));
                            U(PS2_PTR(*glow), 4) = PS2_ADDR(o);
                        } else {
                            func_0024E6D0((u8 *)PS2_PTR(*glow));
                            *glow = 0;
                        }
                    }
                }
            }
        }
        if (ok) {
            flags = g_0043D9B0[effect].first;
            if ((flags & 1) != 0) {
                o = func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
                *out1 = PS2_ADDR(o);
                if (effect == 0x75 && *out1 != 0) {
                    if (g_0045D50C > 1) {
                        o = func_0024E5C0((u32 *)((u8 *)PS2_PTR(*out1) + 0x114));
                        v4_copy(o, P(PS2_PTR(*out1), 0xF8));
                        U(PS2_PTR(*out1), 0xF8) = PS2_ADDR(o);
                    } else {
                        U(PS2_PTR(*out1), 0x38) |= 8;
                        *out1 = 0;
                    }
                }
            } else {
                func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
                *out1 = 0;
            }
        } else {
            *out1 = 0;
        }
    } else {
        *out1 = 0;
    }

    SP_D60 = 0;
    eff = g_0043D590[effect].second;
    if (eff != 0x18B) {
        flags = g_0043D9B0[effect].second;
        if ((flags & 1) != 0) {
            o = func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
            *out2 = PS2_ADDR(o);
        } else {
            func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
            *out2 = 0;
        }
    } else {
        *out2 = 0;
    }

    /* In view of the camera (and of the second player's when the screen is split)? */
    m4_apply(c, g_005B4C80, pos);
    culled = clipped(c);
    if (plays(g_00574DE0[1])) {
        m4_apply(c, g_005B4EC0, pos);
        culled = culled && clipped(c);
    }
    if (kind == 0xD && (U(g_00669D60, 0x200) & 2) != 0)
        culled = 1;

    if (!culled) {
        eff = g_0043DDD0[effect];
        if (eff != 0x18B) {
            if (effect == 100 || effect == 9) {
                if (ukind == 5 || ukind == 0xB)
                    eff = 0x68;
            } else if (effect == 10) {
                if (ukind == 5 || ukind == 0xB)
                    eff = 0x69;
            } else if (effect == 0xB) {
                if (ukind == 5 || ukind == 0xB)
                    eff = 0x6A;
            } else if (effect == 0x1D) {
                if (ukind == 5 || ukind == 0xB)
                    eff = 0x7D;
            } else if (effect == 0x60) {
                func_001C7FC0(0xBD, (int)PS2_ADDR(pos), (int)PS2_ADDR(dir), flag | g_0043DFE0[effect]);
            } else if (effect == 0x65 || effect == 0x69) {
                radius = effect == 0x65 ? 150.0f : 130.0f;
                /* basis rows: side, up, forward (the direction), the unit matrix's last row */
                v4_normal(basis[2], dir);
                v4_copy(basis[1], g_00424D00);
                v4_cross(basis[0], basis[2], basis[1]);
                v4_normal(basis[0], basis[0]);
                v4_copy(basis[3], (u8 *)SP_UNIT + 0x30);

                v[0] = 0.0f;
                v[1] = 0.0f;
                v[2] = radius;
                v[3] = 0.0f;
                turn = mat[0];
                m4_turn_y(turn, SP_UNIT, 2.0943952f);
                m4_mul(turn, turn, basis);
                m4_apply(v, mat, v);
                v4_add(v, pos, v);
                func_001C7FC0(eff, (int)PS2_ADDR(v), 0, flag | g_0043DFE0[effect]);

                v[0] = 0.0f;
                v[1] = 0.0f;
                v[2] = radius;
                v[3] = 0.0f;
                turn = mat[0];
                m4_turn_y(turn, SP_UNIT, -2.0943952f);
                m4_mul(turn, turn, basis);
                m4_apply(v, mat, v);
                v4_add(v, pos, v);
                func_001C7FC0(eff, (int)PS2_ADDR(v), 0, flag | g_0043DFE0[effect]);

                v[0] = 0.0f;
                v[1] = 0.0f;
                v[2] = radius;
                v[3] = 0.0f;
                m4_apply(v, basis, v);
                v4_add(v, pos, v);
                pos = v;
            }
            if (g_0043E1F0[effect] != 0)
                func_001C7FC0(eff, (int)PS2_ADDR(pos), (int)PS2_ADDR(dir), flag | g_0043DFE0[effect]);
            else
                func_001C7FC0(eff, (int)PS2_ADDR(pos), 0, flag | g_0043DFE0[effect]);
        }
    }
    if (g_0043E3A0[effect] != 7)
        func_0021A3B0(g_0043E3A0[effect], (int)PS2_ADDR(pos));
    if (player != 0 && !culled && g_0043E430[effect] != 0x1F && !camera_off(g_005B4BC0[1]))
        func_00229050(g_0043E430[effect]);
}

/* An effect object's position and direction, and a glow's. */
typedef struct {
    u8 unknown_00[0x34];
    u32 flags;               /* +0x34 */
    u32 stop;                /* +0x38 */
    u8 unknown_3c[0xB4];
    u32 pos;                 /* +0xF0 PS2 address of its position */
    u32 unknown_f4;
    u32 dir;                 /* +0xF8 PS2 address of its direction */
    u8 unknown_fc[0x14];
    u32 pos_slot, dir_slot;  /* +0x110 position slots of its own (0x40: none) */
} EffectObject;
typedef struct {
    u32 pos, dir;            /* PS2 addresses */
    float size;
    u32 pos_slot, dir_slot;
    u8 unknown_14[10];
    u8 fading;               /* +0x1E */
} Glow;

/* Gives object `o` a position slot of its own (its number into `slot`): the position its pointer
 * `ptr` followed is copied there and the pointer moved to it, so the effect stays where it was. */
#define DETACH_POS(o, slot, ptr) \
    p = func_0024E5C0(&(o)->slot); \
    v4_copy(p, PS2_PTR((o)->ptr)); \
    (o)->ptr = PS2_ADDR(p)

/* 0x0024F6B0, 0x194 bytes, matching. Lets effect objects `a`, `b` and glow `c` (PS2 addresses, 0: none)
 * end: with fewer than 3 free position slots they stop at once (flag 8 / the glow freed); else
 * each keeps its last position in a slot of its own and fades (flag 0x400 / glow +0x1E). */
void func_0024F6B0(u32 a, u32 b, u32 c)
{
    EffectObject *o1, *o2;
    Glow *g;
    u8 *p;

    o1 = (EffectObject *)PS2_PTR(a);
    if (o1 != 0) {
        if (g_0045D50C > 2) {
            DETACH_POS(o1, pos_slot, pos);
            if (o1->dir != 0 && o1->dir_slot >= 0x40) {
                DETACH_POS(o1, dir_slot, dir);
            }
            o1->flags |= 0x400;
        } else {
            o1->stop |= 8;
        }
    }
    o2 = (EffectObject *)PS2_PTR(b);
    if (o2 != 0) {
        if (g_0045D50C > 2) {
            DETACH_POS(o2, pos_slot, pos);
            if (o2->dir != 0 && o2->dir_slot >= 0x40) {
                DETACH_POS(o2, dir_slot, dir);
            }
            o2->flags |= 0x400;
        } else {
            o2->stop |= 8;
        }
    }
    g = (Glow *)PS2_PTR(c);
    if (g != 0) {
        if (g_0045D50C > 2) {
            DETACH_POS(g, pos_slot, pos);
            if (g->dir != 0 && g->dir_slot >= 0x40) {
                DETACH_POS(g, dir_slot, dir);
            }
            g->fading = 1;
        } else {
            func_0024E6D0((u8 *)g);
        }
    }
}

/* 0x0024F850, 0x4C bytes, matching. Frees position slot `k`. */
void func_0024F850(u32 k)
{
    if (k < 0x40 && g_00755C60[k] != 0) {
        g_00755C60[k] = 0;
        if (g_0045D510 >= k)
            g_0045D510 = k;
        g_0045D50C++;
    }
}

extern u8 g_006A3A30[][0xC0];            /* the battle officers */
extern u8 g_00693970[];                  /* the game state (battle officers at +0x100C0) */
extern u8 *g_00754FE0[0x10];             /* the items' glow effects */
extern u8 g_00754B90[][0x30];            /* the item models */
extern int g_0045D4F8;                   /* (small data) their number */
#ifdef SW2E_PC
extern ps2ptr g_0045D4FC_a;                   /* (small data) the item model data */
#define g_0045D4FC ((u8 *)PS2_PTR(g_0045D4FC_a))
#define g_0045D4FC_SET(v) (g_0045D4FC_a = PS2_ADDR(v))
#else
extern u8 *g_0045D4FC;
#define g_0045D4FC_a (*(ps2ptr *)&g_0045D4FC)
#define g_0045D4FC_SET(v) (g_0045D4FC = (v))
#endif
extern int g_00669F6C[];

void func_0024D3A0(int kind, u8 *u, int sound);

/* 0x0024BC60, 0x38 bytes, matching. Whether item kind `k` is one of 0x11-0x16. */
static int func_0024BC60(int k)
{
    int v = 0;

    switch (k) {
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        v = 1;
        break;
    }
    return v;
}

extern unsigned long long g_0045D4F0;    /* (small data) the item textures (func_00107440) */
extern u32 g_0045D500;                   /* (small data) the next item record (0..15) */
extern u16 g_004108A0[];                 /* the items' effects, per kind */
extern const char g_0043D518[];          /* this file's name, for the loader's messages */
extern float g_00752F50[4][4];           /* the items' turn per frame: 2 degrees about Y */
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */

#ifndef SW2E_PC
/* m4_turn_y with its arguments in another order (the order decides the registers). */
static inline void turn_y_to(float a, const void *m, void *out)
{
    asm {
        .set noreorder
        lqc2 vf16, 0(m)
        lqc2 vf17, 16(m)
        lqc2 vf18, 32(m)
        lqc2 vf19, 48(m)
        mfc1 $9, a
        qmtc2 $9, vf1
        vcallms 0x70
        qmfc2.i $9, vf1
        sqc2 vf16, 0(out)
        sqc2 vf17, 16(out)
        sqc2 vf18, 32(out)
        sqc2 vf19, 48(out)
        .set reorder
    }
}
#else
#define turn_y_to(a, m, out) m4_turn_y(out, m, a)
#endif

/* 0x0024BCA0, 0x1EC bytes, matching. Starts the items: their textures (LINKDATA 0x7EB) and models (0x7EA:
 * a count, then each model's offset), the 16 item slots, the saved drops, and the turn matrix
 * (the unit matrix kept in the scratchpad, turned by 2 degrees). */
void func_0024BCA0(void)
{
    int k;
    u32 *t;
    u8 *it;
    u8 *m;
    u8 *tex;

    tex = (u8 *)func_001026D0(1, 0x7EB, 0, 1, 0, 0, (const char *)g_0043D518, 0x72);
    g_0045D4F0 = func_00107440(tex, 0x28A0, 0x3FA3);
    func_00102EC0(tex);
    t = (u32 *)func_001026D0(1, 0x7EA, 0, 1, 0, 0, (const char *)g_0043D518, 0x7C);
    g_0045D4FC_SET((u8 *)t);
    g_0045D4F8 = *t++;
    m = g_00754B90[0];
    for (k = 0; k < g_0045D4F8; k++, t++, m += 0x30) {
        if (func_0024BC60(k) == 0) {
            u32 *f = (u32 *)(g_0045D4FC + (*t & ~3));

            func_00148130(m);
            func_001482F0(f, m, g_0045D4F0);
        }
    }
    it = g_00753190[0];
    for (k = 0; k < 0x10; k++, it += 0x1A0) {
        func_0014F850(it);
        func_0014F8B0((u32 *)it, 0);
        it[0x19C] = k;
        BIT(it, 0x19F, 0) = 0;
        U(it, 0x198) = 0;
        it[0x19D] = 0x17;
        g_00754FE0[k] = 0;
    }
    func_0024E440();
    g_0045D500 = 0;
    turn_y_to(0.034906585f, SP_UNIT, g_00752F50);
}

/* 0x0024BE90, 0x90 bytes, matching. Frees the items and their models. */
void func_0024BE90(void)
{
    int k;
    u8 *m;

    func_0024E440();
    for (k = 0; k < 0x10; k++)
        func_0014F950(g_00753190[k]);
    m = g_00754B90[0];
    for (k = 0; k < g_0045D4F8; k++, m += 0x30)
        func_001483B0(m);
    func_00102EC0(g_0045D4FC);
    g_0045D4FC_SET(0);
}

/* 0x0024BF20, 0x34 bytes, matching. When resuming, drops the saved items again. */
void func_0024BF20(void)
{
    if ((*g_00669F6C) != 0)
        func_0024E550((u8 *)PS2_PTR(func_002EFB00(3)));
}

/* 0x0024C070, 0x54 bytes, matching. Removes item `k` (`it`). */
void func_0024C070(u8 *it, int k)
{
    *(u32 *)(it + 0x198) = 0;
    ((IgBits8 *)(it + 0x19F))->f0 = 0;
    it[0x19D] = 0x17;
    if (g_00754FE0[k] != 0)
        *(u32 *)(g_00754FE0[k] + 0x34) |= 0x800;
    g_00754FE0[k] = 0;
}

/* 0x0024C0D0, 0x168 bytes, matching. Removes the items lying on base `b`'s centre. */
void func_0024C0D0(u8 *b)
{
    int k;

    if (b == 0 || func_0034EE50(b) == 0)
        return;
    for (k = 0; k < 0x10; k++) {
        u8 *it = g_00753190[k];

        if (((IgBits8 *)(it + 0x19F))->f0) {
            float xy[2];
            u8 s[2], c[2];

            func_00191200(xy, it + 0x170);
            c[0] = (int)xy[0] / 5000;
            c[1] = (int)xy[1] / 5000;
            if (func_0034ECA0(c) == b) {
                s[0] = (int)xy[0] / 1000;
                s[1] = (int)xy[1] / 1000;
                if (func_00352CA0(s) != 0)
                    func_0024C070(it, k);
            }
        }
    }
}

/* 0x0024CE50, 0x218 bytes, matching. Drops item `kind` at `pos` (ground height `y`, facing `dir` or the
 * default 0x00424D00): takes the next of the 16 item records (0x00753190, 0x1A0 bytes each),
 * sets its matrix and model (0x00754B90 + kind * 0x30), starts its two effects (0x2F and the
 * kind's from 0x004108A0; the previous record's effect kept at 0x00754FE0 is told to end) and
 * returns it; 0 when the kind cannot drop now (0x0024BC60) or in the flagged modes. */
u8 *func_0024CE50(float y, int kind, u32 *pos, u32 *dir)
{
    u8 *it, *e;

    if (func_0024BC60(kind) != 0)
        return 0;
    if ((U(g_00669D60, 0x200) & 0x4000010) != 0)
        return 0;
    it = g_00753190[g_0045D500];
    func_0014FCA0(it, g_00754B90[kind]);
    m4_unit(it + 0x120);
    v4_copy(it + 0x150, pos);
    v4_copy(it + 0x170, pos);
    if (dir != 0)
        v4_copy(it + 0x180, dir);
    else
        v4_copy(it + 0x180, g_00424D00);
    F(it, 0x174) = y;
    SP_D60 = 0;
    func_001C7F30(0x2F, (float *)pos, 0, 0x208);
    if (g_00754FE0[g_0045D500] != 0) {
        U(g_00754FE0[g_0045D500], 0x34) |= 0x800;
        g_00754FE0[g_0045D500] = 0;
    }
    e = func_001C7F30(g_004108A0[kind], (float *)pos, 0, 0x209);
    g_00754FE0[g_0045D500] = e;
    it[0x19D] = kind;
    F(it, 0x190) = ((float *)pos)[1];
    F(it, 0x198) = 3000.0f;
    BIT(it, 0x19F, 0) = 1;
    g_0045D500++;
    if (g_0045D500 >= 0x10)
        g_0045D500 = 0;
    return it;
}

/* 0x0024D070, 0x94 bytes, matching. Drops item `kind` on the ground at `pos` (not kinds 0x11-0x16, nor in
 * the flagged modes), with a sound. */
void func_0024D070(int kind, u32 *pos)
{
    u8 out[16];
    struct {
        SW2E_PFIELD(u32 *) pos;
        u32 unknown_04[3];
        float ground;
        u32 unknown_14[7];
    } q;                     /* a 0x30-byte ground query here */
    Q16I p;

    if (func_0024BC60(kind) == 0 && (U(g_00669D60, 0x200) & 0x4000010) == 0) {
        v4_copy(&p, pos);
        SW2E_PSET(q.pos, p.w);
        func_001F2BF0((unsigned char *)(&q));
        *(float *)&p.w[1] = q.ground - 50.0f;
        func_0024CE50(q.ground, kind, p.w, (u32 *)out);
        func_002A6910(8, 0, (u8 *)p.w);
    }
}

/* The smaller of `v` and `most`, and `v` kept between 0 and `most`. */
#define AT_MOST(v, most) ((most) < (v) ? (most) : (v))
#define KEEP_IN(v, most) (AT_MOST(v, most) > 0 ? AT_MOST(v, most) : 0)
#define S16(p, o) (*(short *)((u8 *)(p) + (o)))
#define OFFICER_AT(k) (g_00693970 + (k) * 0xC0 + 0x100C0)
/* Sets officer `o`'s life / musou to `v`, kept between 0 and its most. */
static inline void set_life(u8 *o, short v)
{
    short *g = (short *)(o + 0x80);

    g[1] = KEEP_IN(v, S16(o, 0x80));
    if (g[2] < g[1])
        g[2] = g[1];
}
static inline void set_musou(u8 *o, short v)
{
    short *g = (short *)(o + 0x80);

    g[4] = KEEP_IN(v, S16(o, 0x86));
}

/* 0x0024D110, 0xEC bytes, matching. Heals battle officer `k + 2` by `v` (up to its most life). */
static void func_0024D110(float v, int k)
{
    u8 *o = OFFICER_AT(k + 2);
    short *g = (short *)(o + 0x80);          /* most life, life, life shown */

    if ((U(o, 0xB8) & 1) != 0) {
        int n = (int)v + g[1];

        set_life(o, n < g[0] ? n : g[0]);
    }
}

/* 0x0024D200, 0xD0 bytes, matching. Fills its musou gauge by `v` (up to its most). */
void func_0024D200(float v, int k)
{
    u8 *o = OFFICER_AT(k + 2);
    short *g = (short *)(o + 0x80);          /* +6 most musou, +8 musou */

    if ((U(o, 0xB8) & 1) != 0) {
        int n = (int)v + g[4];

        set_musou(o, n < g[3] ? n : g[3]);
    }
}

/* 0x0024D2D0, 0xA4 bytes, matching. The gauge sound when actor `a`'s musou crosses a step (0x23B when it
 * reaches the top, else 0x248). */
void func_0024D2D0(short now, short before, short most, u8 *a)
{
    short step;
    int s;

    if (now == before)
        return;
    step = func_00271210(a);
    s = before / step;
    if (s != now / step)
        func_002A6D20(a[0x14E], s == most / step ? 0x23B : 0x248);
}

/* 0x0024D380, 0x1C bytes, matching. */
void func_0024D380(int kind, int model)
{
    func_0024D3A0(kind, (u8 *)PS2_PTR(model), 1);
}

/* ---- the items lying on the field each frame (0x0024C240) ---- */

int func_0016C070(void *u);
float vu0_sin(float a);                  /* VU0 micro subroutine 0x00 */

/* 0x0024C240, 0x37C bytes, matching. The items on the field: a player on foot or riding that comes within
 * 160 of one, at most 300 below it, takes it (func_0024D380 with the item's kind +0x19D) and it
 * goes (func_0024C070); each item turns (its matrix +0x120 by the turn at 0x752F50), bobs 20 up
 * and down around its height +0x190 with its timer, fades in its last 750 (+0x19E) and goes when
 * the timer +0x198 runs out. */
void func_0024C240(float dt)
{
    int i, p;
    u8 *it, *u, *from;

    it = g_00753190[0];
    for (i = 0; i < 0x10; i++, it += 0x1A0) {
        if (!BIT(it, 0x19F, 0))
            continue;
        u = g_00574DE0[0];
        for (p = 0; p < 2; p++, u += 0x630) {
            if (BIT(u, 0x198, 1) && func_0016C070(u) == 0) {
                float at[4], h;

                v4_copy(at, u + 0x90);
                if (U(u, 0x288) != 0)
                    at[1] = F(P(u, 0x288), 0x44);
                at[1] += F(P(u, 0x114), 0x80);
                from = it + 0x150;
                if (v_distxz2(from, at) < 25600.0f) {
                    h = F(it, 0x154) - at[1];
                    if (-300.0f < h && h < 0.0f) {
                        func_0024D380(it[0x19D], PS2_ADDR(u));
                        func_0024C070(it, i);
                    }
                }
            }
        }
    }
    it = g_00753190[0];
    for (i = 0; i < 0x10; i++, it += 0x1A0) {
        float a, *spin;

        if (!BIT(it, 0x19F, 0))
            continue;
        a = (int)F(it, 0x198) % 0x168 - 0xB4;
        from = it + 0x120;
        m4_mul(from, from, g_00752F50);
        F(it, 0x154) = 0.0f + F(it, 0x190) + 20.0f * f_sin(3.1415927f * a / 180.0f);
        F(it, 0x198) -= dt;
        if (750.0f > F(it, 0x198))
            it[0x19E] = (u8)(128.0f * (F(it, 0x198) / 750.0f));
        else
            it[0x19E] = 0x80;
        if (0.0001f > F(it, 0x198))
            func_0024C070(it, i);
    }
}

/* ---- an item taken (0x0024D3A0) ---- */

void func_0033E290(int side, int v);
void func_0024D200(float v, int side);
void func_0024D2D0(short old, short now, short max, unsigned char *u);
void func_00253A60(unsigned char *u);
void func_002539F0(unsigned char *u);
void func_00247FA0(int who, int what, int level);
void func_002F00F0(int who, int k);
void func_0035F7B0(int side, int k);
int func_0019CD70(int side, unsigned int v, int k);
void func_0019E1E0(int side);
int func_0036DC80(int officer, int skill);
int func_0036DBA0(int officer, int skill);
void func_002A6D20(unsigned int who, int sound);

#define PLAYER_SET(side) (g_00669D60 + (side) * 0x48)

#define S32(p, o) (*(int *)((u8 *)(p) + (o)))
/* A battle officer's gauges (record +0x80) and its power-ups (+0x98). */
typedef struct { short most_life, life, shown, most_musou, musou; } Gauges;
typedef struct { float attack, defence; u32 unknown_08; short timer; u8 unknown_0E[3], fast; } Powers;
typedef struct { u8 b[0xC0]; } OfficerRec;
extern u8 g_004281B8[][8];               /* the skills' values by level (+7: the divisor) */
extern u8 g_005BD745[0x10];

/* Adds `n` to the life / musou gauge. */
static inline void add_life(Gauges *g, int n)
{
    short v = n + g->life < g->most_life ? n + g->life : g->most_life;
    short w = KEEP_IN(v, g->most_life);

    g->life = w;
    if (g->shown < w)
        g->shown = w;
}
/* Power-up `k` of player `side` for at least `t` frames. */
static inline void power_up(int side, int k, u32 bit, float t)
{
    u8 *p = PLAYER_SET(side);
    u32 *left = (u32 *)(p + k);
    u32 n;

    U(p, 0xA4) |= bit;
    n = (u32)t;
    if (*left < n)
        *left = n;
}
typedef enum { PLAYER_1, PLAYER_2, NO_PLAYER } Side;

/* Kinds `k` that heal / fill the musou gauge. */
#define HEAL(k, amount)                                                      \
    case k:                                                                  \
        n = (amount) * boost;                                                \
        if (side != NO_PLAYER)                                               \
            func_0033E290(side, (int)n);                                     \
        add_life(g, (int)n);                                                 \
        func_00247FA0(u[0x14E], k, level);                                   \
        if (side != NO_PLAYER) {                                             \
            float part = 0.4f;                                               \
                                                                             \
            func_0024D110(n * part, side);                                   \
        }                                                                    \
        break
#define FILL(k, amount)                                                      \
    case k:                                                                  \
        old = g->musou;                                                      \
        n = amount;                                                          \
        v = old + (int)n < g->most_musou ? old + (int)n : g->most_musou;     \
        g->musou = KEEP_IN(v, g->most_musou);                                \
        func_00253A60(u);                                                    \
        func_00247FA0(u[0x14E], k, level);                                   \
        if (side != NO_PLAYER) {                                             \
            float part = 0.4f;                                               \
                                                                             \
            func_0024D200(n * part, side);                                   \
            func_0024D2D0(old, v, g->most_musou, u);                         \
        }                                                                    \
        break

/* 0x0024D3A0, 0x1018 bytes, matching. Unit `u` takes an item of kind `kind` (not 0x11-0x16: those are
 * taken elsewhere), with a sound when `sound`: the player's skills (0x1E: more from food,
 * 0x26: longer power-ups) set the strength; kinds 0-3 heal 20 / 50 / 100 / 200 life (4: all),
 * 5 / 6 fill the musou gauge (6 by the player's amount +0xC4), 7 fills both, 8 / 9 / 0xC are the
 * attack / defence / speed power-ups (a player's timer +0xAC / +0xB0 / +0xB8 of 1500 frames,
 * an officer's factor 2), 0xA / 0xB a shorter or longer invincibility (+0xB4), 0xD-0x10 the
 * player's points, 0x11-0x13 money, 0x14 / 0x16 weapons and items found, 0x15 a counter. Each
 * gets its notice (func_00247FA0) and, for a player, the gauge's number (func_0024D110 /
 * func_0024D200). */
void func_0024D3A0(int kind, u8 *u, int sound)
{
    u8 *rec;
    Gauges *g;
    Powers *pw;
    Side side;
    int officer, level;
    float boost, longer, n;
    short old, v;

    if (func_0024BC60(kind) != 0)
        return;
    rec = OFFICER_AT(S16(u, 0x178));
    g = (Gauges *)(rec + 0x80);
    pw = (Powers *)(rec + 0x98);
    if ((U(rec, 0xB8) & 4) != 0) {
        side = PLAYER_1;
        officer = S32(PLAYER_SET(side), 0x88);
    } else if ((U(rec, 0xB8) & 8) != 0) {
        side = PLAYER_2;
        officer = S32(PLAYER_SET(side), 0x88);
    } else {
        side = NO_PLAYER;
        officer = 0x19F;
    }
    if (sound != 0)
        func_002A6D20((OfficerRec *)rec - (OfficerRec *)g_006A3A30, 9);
    level = 6;
    boost = 1.0f;
    longer = 1.0f;
    if (officer >= 0 && officer < 0x19F) {
        if ((kind == 0 || kind == 1 || kind == 2 || kind == 3 || (u32)(kind - 5) < 2)
            && func_0036DC80(officer, 0x1E) != 0) {
            boost += (float)func_0036DBA0(officer, 0x1E) / (float)(u32)g_004281B8[0x1E][7];
            level = func_0036DBA0(officer, 0x1E) - 1;
        }
        if ((u32)(kind - 8) < 5 && func_0036DC80(officer, 0x26) != 0) {
            switch (func_0036DBA0(officer, 0x26)) {
            case 1:
                level = 1;
                break;
            case 2:
                level = 3;
                break;
            case 3:
                level = 4;
                break;
            case 4:
                level = 5;
                break;
            }
            longer += (float)func_0036DBA0(officer, 0x26) / (float)(u32)g_004281B8[0x26][7];
        }
    }
    switch (kind) {
    HEAL(0, 20.0f);
    HEAL(1, 50.0f);
    HEAL(2, 100.0f);
    HEAL(3, 200.0f);
    case 4:
        if (side != NO_PLAYER)
            func_0033E290(side, g->most_life - g->life);
        g->life = g->shown = g->most_life;
        func_00247FA0(u[0x14E], 4, level);
        n = 200.0f * boost;
        if (side != NO_PLAYER) {
            float part = 0.4f;

            func_0024D110(n * part, side);
        }
        break;
    FILL(5, 20.0f * boost);
    case 6:
        n = boost * (float)S16(PLAYER_SET(side), 0xC4);
        old = g->musou;
        v = old + (int)n < g->most_musou ? old + (int)n : g->most_musou;
        g->musou = KEEP_IN(v, g->most_musou);
        func_00253A60(u);
        func_00247FA0(u[0x14E], 6, level);
        if (side != NO_PLAYER) {
            float part = 0.4f;

            func_0024D200(n * part, side);
            func_0024D2D0(old, v, g->most_musou, u);
        }
        break;
    case 7:
        old = g->musou;
        g->life = g->shown = g->most_life;
        g->musou = g->most_musou;
        func_00253A60(u);
        func_00247FA0(u[0x14E], 7, level);
        n = 200.0f * boost;
        n = 0.4f * n;
        if (side != NO_PLAYER) {
            func_0024D110(n, side);
            func_0024D200(n, side);
            func_0024D2D0(old, g->most_musou, g->most_musou, u);
        }
        break;
    case 8:
        if (side != NO_PLAYER) {
            power_up(side, 0xAC, 2, 1500.0f * longer);
        } else {
            pw->attack = 2.0f;
            pw->timer = 0x5DC;
        }
        U(rec, 0xBC) |= 0x8000000;
        func_00247FA0(u[0x14E], 8, level);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 0);
        break;
    case 9:
        if (side != NO_PLAYER) {
            power_up(side, 0xB0, 4, 1500.0f * longer);
        } else {
            pw->defence = 2.0f;
            pw->timer = 0x5DC;
        }
        U(rec, 0xBC) |= 0x10000000;
        func_00247FA0(u[0x14E], 10, level);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 1);
        break;
    case 0xA:
        if (side != NO_PLAYER) {
            power_up(side, 0xB4, 8, 250.0f * longer);
            func_00247FA0(u[0x14E], 0xC, level);
            func_0024D2D0(g->musou, g->most_musou, g->most_musou, u);
            func_002539F0(u);
        }
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 3);
        break;
    case 0xB:
        if (side != NO_PLAYER) {
            power_up(side, 0xB4, 8, 500.0f * longer);
            func_00247FA0(u[0x14E], 0xD, level);
            func_0024D2D0(g->musou, g->most_musou, g->most_musou, u);
            func_002539F0(u);
        }
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 3);
        break;
    case 0xC:
        if (side != NO_PLAYER) {
            power_up(side, 0xB8, 0x10, 1500.0f * longer);
        } else {
            pw->fast = 1;
            pw->timer = 0x5DC;
        }
        U(rec, 0xBC) |= 0x20000000;
        func_00247FA0(u[0x14E], 0xE, level);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 2);
        break;
    case 0xD:
        func_0035F7B0(side, 5);
        func_00247FA0((u8)side, 0x10, level);
        break;
    case 0xE:
        func_0035F7B0(side, 0x19);
        func_00247FA0((u8)side, 0x11, level);
        break;
    case 0xF:
        func_0035F7B0(side, 0x32);
        func_00247FA0((u8)side, 0x12, level);
        break;
    case 0x10:
        func_0035F7B0(side, 100);
        func_00247FA0((u8)side, 0x13, level);
        break;
    case 0x11:
        if (side != NO_PLAYER)
            func_0019CD70(side, 0x32, 0);
        break;
    case 0x12:
        if (side != NO_PLAYER)
            func_0019CD70(side, 100, 0);
        break;
    case 0x13:
        if (side != NO_PLAYER)
            func_0019CD70(side, 200, 0);
        break;
    case 0x14:
        if (side != NO_PLAYER) {
            func_0019E1E0(side);
            func_00247FA0(u[0x14E], 0x1B, 6);
        }
        break;
    case 0x15:
        if (g_005BD745[0] < 0xFF)
            g_005BD745[0]++;
        break;
    case 0x16:
        if (side != NO_PLAYER) {
            GIVE_WEAPON(side);
            func_00247FA0(u[0x14E], 0x1B, 6);
        }
        break;
    }
}
