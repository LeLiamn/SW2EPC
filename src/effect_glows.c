/*
 * effect_glows.c - item drops, effect spawning with glows (0x0024EB90) and their release, glow
 * drawing, the link status effect, and the duel camera helpers (camera points in a unit's space,
 * unit push-apart, the duel camera place search).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EFFECT_GLOWS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);
float vu0_sin(float a);                          /* VU0 micro subroutine 0x00 */
float vu0_cos(float a);                          /* VU0 micro subroutine 0x10 */
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

/* Small data and scratchpad words. */
#define ITEM_NEXT (*(u32 *)PS2_PTR(0x0045D500))       /* the next item record (0..15) */
#define FREE_POS (*(u32 *)PS2_PTR(0x0045D50C))        /* free position slots */
#define VIEW_CAMERA (*(u32 *)PS2_PTR(0x0045D2C0))     /* the camera drawn with */
#define SETTINGS_F60 (*(u32 *)PS2_PTR(0x00669F60))
#define SP_D60 (*(u32 *)PS2_PTR(0x70000D60))
#define SP_D64 (*(u32 *)PS2_PTR(0x70000D64))
#define SP_RANDOM (*(u32 *)PS2_PTR(0x7000015C))

/* The effect object kept per glow kind (0x10 kinds). */
#define GLOW_OBJ(k) (((u32 *)PS2_PTR(0x00755020))[k])

/* A ray / way test record (func_001F3930, func_001F2EF0). */
typedef struct {
    u32 from;                /* +0x00 PS2 address of the start point */
    u32 to;                  /* +0x04 PS2 address of the end point */
    u32 who;                 /* +0x08 PS2 address of the unit (0: none) */
    float radius;            /* +0x0C */
    float range;             /* +0x10 */
    u32 unknown_14;
    u32 result;              /* +0x18 low byte: hit */
    u32 unknown_1c[9];
} WayTest;

static void copy16(void *to, const void *from)
{
    u32 *d = (u32 *)to;
    const u32 *s = (const u32 *)from;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

/* o = m x v (row vectors: m's rows weighted by v's components). */
static void mat_vec(float *o, const float *m, const float *v)
{
    float t[4];
    int i;

    for (i = 0; i < 4; i++)
        t[i] = m[i] * v[0] + m[4 + i] * v[1] + m[8 + i] * v[2] + m[12 + i] * v[3];
    for (i = 0; i < 4; i++)
        o[i] = t[i];
}

/* o = v / |v| (xyz; w cleared). */
static void normalize3(float *o, const float *v)
{
    float q = 1.0f / SW2E_NZ(sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]));

    o[0] = v[0] * q;
    o[1] = v[1] * q;
    o[2] = v[2] * q;
    o[3] = 0.0f;
}

/* o = a x b (w cleared). */
static void cross3(float *o, const float *a, const float *b)
{
    float x = a[1] * b[2] - b[1] * a[2];
    float y = a[2] * b[0] - b[2] * a[0];
    float z = a[0] * b[1] - b[0] * a[1];

    o[0] = x;
    o[1] = y;
    o[2] = z;
    o[3] = 0.0f;
}

/* Whether point `p` falls outside the view of clip matrix `m` (any of x, y, z beyond +-w). */
static int outside_view(const float *m, const float *p)
{
    float c[4], w;

    mat_vec(c, m, p);
    w = c[3];
    if (c[0] < -w || c[0] > w)
        return 1;
    if (c[1] < -w || c[1] > w)
        return 1;
    if (c[2] < -w || c[2] > w)
        return 1;
    return 0;
}

/* An angle brought back into (-pi, pi]. */
static float wrap_angle(float a)
{
    if (PI_F < a)
        return a - TWO_PI_F;
    if (a <= -PI_F)
        return a + TWO_PI_F;
    return a;
}

/* Gives object `o` a position slot of its own (its number into o + `slot`): the position its
 * pointer at o + `ptr` followed is copied there and the pointer moved to it, so the effect stays
 * where it was. */
static void detach_pos(u8 *o, int slot, int ptr)
{
    u8 *p = func_0024E5C0((u32 *)(o + slot));

    copy16(p, PS2_PTR(*(u32 *)(o + ptr)));
    *(u32 *)(o + ptr) = PS2_ADDR(p);
}

/* 0x0024CE50, 0x218 bytes. Drops item `kind` at `pos` (ground height `y`, facing `dir` or the
 * default 0x00424D00): takes the next of the 16 item records (0x00753190, 0x1A0 bytes each),
 * sets its matrix and model (0x00754B90 + kind * 0x30), starts its two effects (0x2F and the
 * kind's from 0x004108A0; the previous record's effect kept at 0x00754FE0 is told to end) and
 * returns it; 0 when the kind cannot drop now (0x0024BC60) or in the flagged modes. */
u8 *func_0024CE50(float y, int kind, u32 *pos, u32 *dir)
{
    u8 *it, *e;
    u32 *slots = (u32 *)PS2_PTR(0x00754FE0);
    float *m;
    int i;

    if (func_0024BC60(kind) != 0)
        return 0;
    if ((SETTINGS_F60 & 0x4000010) != 0)
        return 0;
    it = (u8 *)PS2_PTR(0x00753190 + ITEM_NEXT * 0x1A0);
    func_0014FCA0(it, PS2_PTR(0x00754B90 + kind * 0x30));
    m = (float *)(it + 0x120);                   /* a unit matrix */
    for (i = 0; i < 16; i++)
        m[i] = i % 5 == 0 ? 1.0f : 0.0f;
    copy16(it + 0x150, pos);
    copy16(it + 0x170, pos);
    if (dir != 0)
        copy16(it + 0x180, dir);
    else
        copy16(it + 0x180, PS2_PTR(0x00424D00));
    *(float *)(it + 0x174) = y;
    SP_D60 = 0;
    func_001C7F30(0x2F, (float *)pos, 0, 0x208);
    if (slots[ITEM_NEXT] != 0) {
        *(u32 *)((u8 *)PS2_PTR(slots[ITEM_NEXT]) + 0x34) |= 0x800;
        slots[ITEM_NEXT] = 0;
    }
    e = func_001C7F30(*(u16 *)PS2_PTR(0x004108A0 + kind * 2), (float *)pos, 0, 0x209);
    it[0x19D] = (u8)kind;
    slots[ITEM_NEXT] = PS2_ADDR(e);
    ITEM_NEXT++;
    *(u32 *)(it + 0x190) = pos[1];
    *(float *)(it + 0x198) = 3000.0f;
    it[0x19F] = (it[0x19F] & ~1) | 1;
    if (ITEM_NEXT >= 0x10)
        ITEM_NEXT = 0;
    return it;
}

/* 0x0024E790, 0x2EC bytes. Draws glow `g` (+0 position, +4 direction, +8 size, +0x1F kind)
 * into the packet at `pkt` when its kind's effect object (0x00755020) is shown and in view: a
 * GIF tag, a basis built from the direction (side, up, forward), the position, then the object
 * (0x001CAC90). Returns the packet's end. */
u32 func_0024E790(u32 pkt, u8 *g)
{
    u8 *o, *cam;
    u32 *p;
    float *side, *up, *fwd, *pos, *at, *dir;
    float upv[4];
    int fog;
    u32 *end;

    copy16(upv, PS2_PTR(0x004109F0));
    if (GLOW_OBJ(g[0x1F]) == 0)
        return pkt;
    o = (u8 *)PS2_PTR(GLOW_OBJ(g[0x1F]));
    cam = (u8 *)PS2_PTR(VIEW_CAMERA);
    at = (float *)PS2_PTR(*(u32 *)(g + 0));
    if (outside_view((float *)(cam + 0x180), at) && (*(u32 *)(o + 0x34) & 0x20) == 0)
        return pkt;
    if ((*(u32 *)(o + 0x38) & 0xC) != 0)
        return pkt;
    fog = func_001CC6C0(*(u32 *)(o + 0x34), (const float *)PS2_PTR(*(u32 *)(g + 0)));
    p = (u32 *)PS2_PTR(pkt);
    p[0] = 0x10000005;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x6C050013;
    side = (float *)(p + 4);
    up = (float *)(p + 8);
    fwd = (float *)(p + 12);
    pos = (float *)(p + 16);
    copy16(pos, PS2_PTR(*(u32 *)(g + 0)));
    dir = (float *)PS2_PTR(*(u32 *)(g + 4));
    normalize3(fwd, dir);
    cross3(side, fwd, upv);
    cross3(up, side, fwd);
    normalize3(side, side);
    normalize3(up, up);
    copy16(p + 20, PS2_PTR(0x700000C0));
    SP_D64 = 0;
    end = func_001CAC90(*(float *)(g + 8), p + 24, o, (u32)fog);
    return PS2_ADDR(end);
}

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
    int player, ok, culled, eff, i;
    u32 flag, kind, flags;
    u8 slot, ukind;
    u8 *rec, *o;
    float c[4], *at;
    float mat[4][4];
    float basis[4][4], v[4], pt[4], radius;

    if (unit != 0) {
        player = func_0016C040(unit);
        ukind = unit[0xD4];
        if (effect == 0x45 || effect == 0x48)
            effect += unit[0x182];
        if (*(int *)(unit + 0x118) == 0x3C && *(u32 *)(unit + 0x28C) != 0)
            player = func_0016C040(PS2_PTR(*(u32 *)(unit + 0x28C)));
    } else {
        player = 0;
        ukind = 0xF;
    }
    if (effect >= 0x83 || effect >= 0xFF)
        return;
    if (player == 0)
        ok = func_001C8BE0(*(u8 *)PS2_PTR(0x0043E280 + effect), (int)PS2_ADDR(pos));
    else
        ok = 1;
    if (ok == 0)
        return;
    flag = player != 0 ? 0x200 : 0;
    kind = *(u8 *)PS2_PTR(0x0043E310 + effect);
    eff = *(int *)PS2_PTR(0x0043D590 + effect * 8);
    SP_D60 = kind;
    if (eff == 0x18B) {
        *out1 = 0;
    } else {
        slot = *(u8 *)PS2_PTR(0x0043E4C0 + effect);
        if (slot != 0x10) {
            if (GLOW_OBJ(slot) == 0) {
                flags = *(u32 *)PS2_PTR(0x0043D9B0 + effect * 8);
                o = func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | 0x20000000 | flags);
                GLOW_OBJ(slot) = PS2_ADDR(o);
            }
            if (GLOW_OBJ(slot) != 0) {
                rec = func_0024E660();
                *glow = PS2_ADDR(rec);
                if (rec != 0) {
                    *(u32 *)(rec + 0) = PS2_ADDR(pos);
                    *(u32 *)(rec + 4) = PS2_ADDR(dir);
                    rec[0x1F] = slot;
                    ok = 0;
                    if (kind == 0xD) {
                        for (i = 0; i < 16; i++)
                            mat[i / 4][i % 4] = i % 5 == 0 ? 1.0f : 0.0f;
                        copy16(mat[3], pos);
                        *(u32 *)(rec + 0x14) = (u32)func_002A7F20(0x10, (u8 *)mat);
                    }
                    if (effect == 0x75) {
                        if (FREE_POS < 2) {
                            func_0024E6D0(rec);
                            *glow = 0;
                        } else {
                            detach_pos(rec, 0x10, 4);
                        }
                    }
                }
            }
        }
        flags = *(u32 *)PS2_PTR(0x0043D9B0 + effect * 8);
        if (ok == 0) {
            *out1 = 0;
        } else if ((flags & 1) != 0) {
            o = func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
            *out1 = PS2_ADDR(o);
            if (effect == 0x75 && *out1 != 0) {
                o = (u8 *)PS2_PTR(*out1);
                if (FREE_POS < 2) {
                    *(u32 *)(o + 0x38) |= 8;
                    *out1 = 0;
                } else {
                    detach_pos(o, 0x114, 0xF8);
                }
            }
        } else {
            func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
            *out1 = 0;
        }
    }

    SP_D60 = 0;
    eff = *(int *)PS2_PTR(0x0043D594 + effect * 8);
    if (eff == 0x18B) {
        *out2 = 0;
    } else {
        flags = *(u32 *)PS2_PTR(0x0043D9B4 + effect * 8);
        if ((flags & 1) != 0) {
            o = func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
            *out2 = PS2_ADDR(o);
        } else {
            func_001C84B0(eff, (u8 *)pos, (int)PS2_ADDR(dir), flag | flags);
            *out2 = 0;
        }
    }

    /* In view of the camera (and of the second player's when the screen is split)? */
    culled = outside_view((float *)PS2_PTR(0x005B4C80), pos);
    if ((*(u8 *)PS2_PTR(0x005755A8) & 2) != 0) {
        if (culled)
            culled = outside_view((float *)PS2_PTR(0x005B4EC0), pos);
    }
    if (kind == 0xD && (SETTINGS_F60 & 2) != 0)
        culled = 1;

    at = pos;
    if (!culled) {
        eff = *(int *)PS2_PTR(0x0043DDD0 + effect * 4);
        if (eff != 0x18B) {
            flags = *(u32 *)PS2_PTR(0x0043DFE0 + effect * 4);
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
                func_001C7FC0(0xBD, (int)PS2_ADDR(pos), (int)PS2_ADDR(dir), flag | flags);
            } else if (effect == 0x65 || effect == 0x69) {
                radius = effect == 0x65 ? 150.0f : 130.0f;
                /* basis rows: side, up, forward (the direction), the scratchpad's last unit row */
                normalize3(basis[2], dir);
                copy16(basis[1], PS2_PTR(0x00424D00));
                cross3(basis[0], basis[2], basis[1]);
                normalize3(basis[0], basis[0]);
                copy16(basis[3], PS2_PTR(0x70000030));
                for (i = 0; i < 2; i++) {
                    float turn[4][4], m2[4][4];
                    int r, k;

                    v[0] = 0.0f;
                    v[1] = 0.0f;
                    v[2] = radius;
                    v[3] = 0.0f;
                    for (r = 0; r < 4; r++)
                        for (k = 0; k < 4; k++)
                            turn[r][k] = ((float *)PS2_PTR(0x70000000))[r * 4 + k];
                    vu0_rot_y(turn, i == 0 ? 2.0943952f : -2.0943952f);
                    for (r = 0; r < 4; r++)
                        mat_vec(m2[r], &turn[0][0], basis[r]);
                    mat_vec(pt, &m2[0][0], v);
                    for (k = 0; k < 4; k++)
                        pt[k] += pos[k];
                    func_001C7FC0(eff, (int)PS2_ADDR(pt), 0, flag | flags);
                }
                v[0] = 0.0f;
                v[1] = 0.0f;
                v[2] = radius;
                v[3] = 0.0f;
                mat_vec(c, &basis[0][0], v);
                for (i = 0; i < 4; i++)
                    pt[i] = pos[i] + c[i];
                at = pt;
            }
            if (*(u8 *)PS2_PTR(0x0043E1F0 + effect) != 0)
                func_001C7FC0(eff, (int)PS2_ADDR(at), (int)PS2_ADDR(dir), flag | flags);
            else
                func_001C7FC0(eff, (int)PS2_ADDR(at), 0, flag | flags);
        }
    }
    if (*(u8 *)PS2_PTR(0x0043E3A0 + effect) != 7)
        func_0021A3B0(*(u8 *)PS2_PTR(0x0043E3A0 + effect), (int)PS2_ADDR(at));
    if (player != 0 && !culled && *(u8 *)PS2_PTR(0x0043E430 + effect) != 0x1F &&
        (*(u8 *)PS2_PTR(0x005B5030) & 1) == 0)
        func_00229050(*(u8 *)PS2_PTR(0x0043E430 + effect));
}

/* 0x0024F6B0, 0x194 bytes. Lets effect objects `a`, `b` and glow `c` (PS2 addresses, 0: none)
 * end: with fewer than 3 free position slots they stop at once (flag 8 / the glow freed); else
 * each keeps its last position in a slot of its own and fades (flag 0x400 / glow +0x1E). */
void func_0024F6B0(u32 a, u32 b, u32 c)
{
    u8 *o;

    if (a != 0) {
        o = (u8 *)PS2_PTR(a);
        if (FREE_POS < 3) {
            *(u32 *)(o + 0x38) |= 8;
        } else {
            detach_pos(o, 0x110, 0xF0);
            if (*(u32 *)(o + 0xF8) != 0 && *(u32 *)(o + 0x114) >= 0x40)
                detach_pos(o, 0x114, 0xF8);
            *(u32 *)(o + 0x34) |= 0x400;
        }
    }
    if (b != 0) {
        o = (u8 *)PS2_PTR(b);
        if (FREE_POS < 3) {
            *(u32 *)(o + 0x38) |= 8;
        } else {
            detach_pos(o, 0x110, 0xF0);
            if (*(u32 *)(o + 0xF8) != 0 && *(u32 *)(o + 0x114) >= 0x40)
                detach_pos(o, 0x114, 0xF8);
            *(u32 *)(o + 0x34) |= 0x400;
        }
    }
    if (c != 0) {
        o = (u8 *)PS2_PTR(c);
        if (FREE_POS < 3) {
            func_0024E6D0(o);
        } else {
            detach_pos(o, 0xC, 0);
            if (*(u32 *)(o + 4) != 0 && *(u32 *)(o + 0x10) >= 0x40)
                detach_pos(o, 0x10, 4);
            o[0x1E] = 1;
        }
    }
}

/* 0x002510F0, 0x274 bytes. The link status between actor `a` and its partner (st +0x2C) each
 * frame: its point (st +0x70) halfway between both chests (node 1); when the waiting effect
 * (st +0x30) has ended, or the actor's flag 0x27C bit 2 is set, a 5% chance of a rumble?
 * (0x00229050) when either is a player; else that effect is ended and the link effect started
 * (0xD with a player, else 0xCE) into st +0x34, which is let go once done. */
void func_002510F0(u8 *a, u32 *st)
{
    u8 *s = (u8 *)st;
    u8 *b;
    float *mid = (float *)(s + 0x70);
    int i, kind;
    u32 flag;

    if (*(u32 *)(s + 0x2C) != 0 && *(u32 *)(a + 0x11C) != 0 &&
        *(u32 *)((u8 *)PS2_PTR(*(u32 *)(s + 0x2C)) + 0x11C) != 0) {
        float *p = (float *)((u8 *)func_0016A170(a, 1) + 0x30);
        float *q = (float *)((u8 *)func_0016A170(PS2_PTR(*(u32 *)(s + 0x2C)), 1) + 0x30);

        for (i = 0; i < 4; i++)
            mid[i] = (p[i] - q[i]) * 0.5f + q[i];
    }
    if (*(u32 *)(s + 0x30) != 0) {
        u8 *e = (u8 *)PS2_PTR(*(u32 *)(s + 0x30));

        b = (u8 *)PS2_PTR(*(u32 *)(s + 0x2C));
        if ((*(u32 *)(e + 0x34) & 1) == 0 || (a[0x27C] & 4) != 0) {
            if (func_002292F0(0) == 0) {
                SP_RANDOM = SP_RANDOM * 0x41C64E6D + 0x3039;
                if (((SP_RANDOM >> 16) & 0xFFFF) % 100 < 5 && (a[0x14E] < 2 || b[0x14E] < 2))
                    func_00229050(0);
            }
        } else {
            u8 *o;

            if (a[0x14E] < 2 || b[0x14E] < 2)
                kind = 0xD;
            else
                kind = 0xCE;
            if (func_0016C040(a) != 0 || func_0016C040(b) != 0)
                flag = 0x200;
            else
                flag = 0;
            SP_D60 = 0;
            *(u32 *)(e + 0x34) &= ~1u;
            *(u32 *)(e + 0x34) |= 0x800;
            *(u32 *)(s + 0x30) = 0;
            o = func_001C8340(kind, (u8 *)mid, 0, flag | 8);
            *(u32 *)(s + 0x34) = PS2_ADDR(o);
        }
    } else if (*(u32 *)(s + 0x34) != 0) {
        u8 *e = (u8 *)PS2_PTR(*(u32 *)(s + 0x34));
        int done = 0;

        if (*(float *)(e + 0x28) >= 1.0f)
            done = (*(u32 *)(e + 0x34) & 1) == 0;
        if (done || (*(u32 *)(e + 0x38) & 0xC) != 0)
            *(u32 *)(s + 0x34) = 0;
    }
}

/* 0x00254330, 0x134 bytes. Puts camera `cam`'s two points (+0x1C0 eye?, +0x1D0 target?) into
 * the space of matrix `mat` placed at `pos` (the inverse of 0x00254470): out[0..2] and out[3..5],
 * then the camera's +0x224 and +0x220 into out[6] and out[7]. Arguments are PS2 addresses. */
void func_00254330(u8 *out, u32 cam, u32 mat, u32 pos)
{
    float *o = (float *)out;
    u8 *c = (u8 *)PS2_PTR(cam);
    float *m = (float *)PS2_PTR(mat);
    float *p = (float *)PS2_PTR(pos);
    float inv[16], v[4], r[4];
    int i, k;

    /* the transposed rotation, and the matrix's translation turned back */
    for (i = 0; i < 3; i++) {
        inv[i * 4 + 0] = m[0 + i];
        inv[i * 4 + 1] = m[4 + i];
        inv[i * 4 + 2] = m[8 + i];
        inv[i * 4 + 3] = 0.0f;
    }
    for (k = 0; k < 3; k++)
        inv[12 + k] = -(inv[0 + k] * m[12] + inv[4 + k] * m[13] + inv[8 + k] * m[14]);
    inv[15] = m[15];

    for (i = 0; i < 2; i++) {
        float *at = (float *)(c + 0x1C0 + i * 0x10);

        for (k = 0; k < 4; k++)
            v[k] = at[k] - p[k];
        mat_vec(r, inv, v);
        o[i * 3 + 0] = r[0];
        o[i * 3 + 1] = r[1];
        o[i * 3 + 2] = r[2];
    }
    o[6] = *(float *)(c + 0x224);
    o[7] = *(float *)(c + 0x220);
}

/* 0x00254470, 0xE0 bytes. Places camera `cam`'s two points from `src` (0: the one at
 * 0x0076EC40) given in the space of matrix `mat` at `pos`: +0x1C0 and +0x1D0 = mat x point
 * (no translation) + pos, then +0x224 = src[6] and +0x220 = src[7]. */
void func_00254470(u8 *cam, float *src, u8 *mat, u8 *pos)
{
    float v[4], r[4];
    float *p = (float *)pos;
    int i, k;

    if (src == 0)
        src = (float *)PS2_PTR(0x0076EC40);
    for (i = 0; i < 2; i++) {
        float *at = (float *)(cam + 0x1C0 + i * 0x10);

        v[0] = src[i * 3 + 0];
        v[1] = src[i * 3 + 1];
        v[2] = src[i * 3 + 2];
        v[3] = 0.0f;
        mat_vec(r, (float *)mat, v);
        for (k = 0; k < 4; k++)
            at[k] = r[k] + p[k];
    }
    *(float *)(cam + 0x224) = src[6];
    *(float *)(cam + 0x220) = src[7];
}

/* 0x00254610, 0x270 bytes. Turns unit `u` to face angle `a` (+0x54, also +0x238; flag 0x27C
 * bit 0 cleared) about its point +0x90, moving its position +0x40 by the same turn, then sets
 * both on the ground (query at +0xD0; +0x94 = ground + 0x84) and copies them to +0xB0 / +0xA0. */
void func_00254610(float a, u8 *u)
{
    float d = a - *(float *)(u + 0x54);
    float s, c, dx, dz;

    *(float *)(u + 0x238) = wrap_angle(a);
    u[0x27C] &= ~1;
    *(float *)(u + 0x54) = wrap_angle(a);
    s = vu0_sin(wrap_angle(d));
    c = vu0_cos(wrap_angle(d));
    dz = *(float *)(u + 0x48) - *(float *)(u + 0x98);
    dx = *(float *)(u + 0x40) - *(float *)(u + 0x90);
    *(float *)(u + 0x40) = s * dz + c * dx;
    *(float *)(u + 0x48) = c * dz - s * dx;
    *(float *)(u + 0x40) += *(float *)(u + 0x90);
    *(float *)(u + 0x48) += *(float *)(u + 0x98);
    *(u32 *)(u + 0xD0) = PS2_ADDR(u + 0x90);
    func_001F2BF0(u + 0xD0);
    *(float *)(u + 0x44) = *(float *)(u + 0xE0);
    *(float *)(u + 0x94) = *(float *)(u + 0xE0) + *(float *)(u + 0x84);
    copy16(u + 0xB0, u + 0x90);
    copy16(u + 0xA0, u + 0x40);
}

/* 0x00254880, 0x1D4 bytes. Scores a camera place `b` looking at `a` (higher is better, as an
 * unsigned number): -1 - (1..32 random); minus 100000 when the way from a to b is blocked
 * (0x001F3930) or when the ground along it (four steps from b) rises more than 50 above a's. */
int func_00254880(u8 *a, u8 *b)
{
    float *pa = (float *)a, *pb = (float *)b;
    float d[4], p[4], top, h, low;
    WayTest t;
    int n, i, k;

    SP_RANDOM = SP_RANDOM * 0x41C64E6D + 0x3039;
    n = ((SP_RANDOM >> 16) & 0x1F) + 1;
    t.from = PS2_ADDR(a);
    t.to = PS2_ADDR(b);
    t.who = 0;
    t.radius = 30.0f;
    t.range = 0.0f;
    func_001F3930((u8 *)&t);
    if ((u8)t.result != 0)
        n += 100000;
    top = func_001F2B70(a);
    for (k = 0; k < 4; k++)
        d[k] = (pa[k] - pb[k]) * 0.25f;
    copy16(p, pb);
    h = func_001F2B70((u8 *)p);
    low = top <= h ? top : h;
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 4; k++)
            p[k] += d[k];
        h = func_001F2B70((u8 *)p);
        if (!(low <= h))
            low = h;
    }
    if (50.0f < top - low)
        n += 100000;
    return -1 - n;
}

/* 0x00254A60, 0x200 bytes. Pushes unit `b` away from unit `a` until their circles (record +0x114
 * +0x88) just touch, when the way there is free (0x001F2EF0); then turns `a` toward `b` and `b`
 * the other way (0x00254610). Returns 1 when moved. */
int func_00254A60(u8 *a, u8 *b)
{
    float *pa = (float *)(a + 0x90), *pb = (float *)(b + 0x90);
    u8 *ra = (u8 *)PS2_PTR(*(u32 *)(a + 0x114));
    u8 *rb = (u8 *)PS2_PTR(*(u32 *)(b + 0x114));
    float r = *(float *)(ra + 0x88) + *(float *)(rb + 0x88);
    float d[4], n[4], to[4], turn;
    WayTest t;
    int k;

    for (k = 0; k < 4; k++)
        d[k] = pa[k] - pb[k];
    normalize3(n, d);
    for (k = 0; k < 4; k++)
        d[k] += n[k] * -r;
    for (k = 0; k < 4; k++)
        to[k] = d[k] + pb[k];
    t.from = PS2_ADDR(pa);
    t.to = PS2_ADDR(to);
    t.who = PS2_ADDR(b);
    t.radius = *(float *)(rb + 0x88);
    t.range = *(float *)(rb + 0x84) - 50.0f;
    func_001F2EF0((u8 *)&t);
    if ((u8)t.result != 0)
        return 0;
    for (k = 0; k < 4; k++)
        pb[k] += d[k];
    for (k = 0; k < 4; k++)
        ((float *)(b + 0x40))[k] += d[k];
    turn = vu0_angle(d[0], d[2]) - *(float *)(a + 0x54);
    if (!(turn <= PI_F))
        turn -= TWO_PI_F;
    else if (turn < -PI_F)
        turn += TWO_PI_F;
    func_00254610(*(float *)(a + 0x54) + turn, a);
    func_00254610(*(float *)(a + 0x54) + PI_F, b);
    return 1;
}

/* The kind byte (+0x1C) of unit `u`'s record (+0x110), 0x6A without one. */
static u8 unit_kind(u8 *u)
{
    if (*(u32 *)(u + 0x110) == 0)
        return 0x6A;
    return *((u8 *)PS2_PTR(*(u32 *)(u + 0x110)) + 0x1C);
}

/* 0x00254C60, 0x6AC bytes. Places duel camera `cam` for sequence `o` (units +0x38 and +0x3C):
 * tries six places on a circle about the two units' middle (45-degree steps, its radius from the
 * view angle 0.9 x cam +0x224 and the units' distance, at least 260, or 380 when either is of
 * kind 0x0B / 0x14 or the second of kind 0x22), 65 above the ground, and keeps the best scored
 * (0x00254880, minus 33 for each unit whose way is blocked, minus 100000 more when the second
 * unit is a player's or the height differs by more than 170). Without a good place the camera
 * takes the default points at 0x0076EC60; else it looks at the middle, raised by the units'
 * heights. */
void func_00254C60(u8 *o, u8 *cam)
{
    u8 *a = (u8 *)PS2_PTR(*(u32 *)(o + 0x38));
    u8 *b = (u8 *)PS2_PTR(*(u32 *)(o + 0x3C));
    float *pa = (float *)(a + 0x90), *pb = (float *)(b + 0x90);
    float mid[4], d[4], v[4], p[4], best_p[4];
    float span, low_r, fov, ang, t, r, s, c, x, z;
    u32 best = 0, score;
    WayTest w;
    int i, k;

    func_0017A920(cam);
    for (k = 0; k < 4; k++)
        mid[k] = (pa[k] + pb[k]) * 0.5f;
    for (k = 0; k < 4; k++)
        d[k] = pb[k] - mid[k];
    span = 2.0f * sqrtf(d[0] * d[0] + d[2] * d[2]);
    d[1] = 0.0f;
    if (unit_kind(a) == 0x0B || unit_kind(b) == 0x0B || unit_kind(a) == 0x14 ||
        unit_kind(b) == 0x14 || unit_kind(b) == 0x22)
        low_r = 380.0f;
    else
        low_r = 260.0f;
    fov = 0.9f * *(float *)(cam + 0x224);

    for (i = 0; i < 6; i++) {
        if (i < 3)
            ang = (float)(i + 1) * 0.7853982f;
        else
            ang = PI_F - (float)(i + 2) * 0.7853982f;
        t = ang < 0.0f ? -ang : ang;
        if (1.5707964f < t)
            t = t - fov;
        else
            t = (PI_F - fov) - t;
        r = 0.5f * (span * vu0_sin(t)) / vu0_sin(fov);
        if (r <= low_r)
            r = low_r;
        normalize3(v, d);
        for (k = 0; k < 4; k++)
            v[k] *= r;
        ang = wrap_angle(ang);
        c = vu0_cos(ang);
        s = vu0_sin(ang);
        x = v[0];
        z = v[2];
        v[0] = s * z + c * x;
        v[2] = c * z - s * x;
        for (k = 0; k < 4; k++)
            p[k] = v[k] + mid[k];
        p[1] = func_001F2B70((u8 *)p) - 65.0f;
        score = (u32)func_00254880((u8 *)mid, (u8 *)p);

        w.from = PS2_ADDR(pa);
        w.to = PS2_ADDR(p);
        w.who = 0;
        w.radius = 30.0f;
        w.range = 0.0f;
        func_001F3930((u8 *)&w);
        if ((u8)w.result != 0) {
            score -= 0x21;
            if (b[0x14E] >= 2)
                score -= 100000;
        }
        w.to = PS2_ADDR(p);
        w.from = PS2_ADDR(pb);
        w.who = 0;
        w.range = 0.0f;
        w.radius = 30.0f;
        func_001F3930((u8 *)&w);
        if ((u8)w.result != 0)
            score -= 0x21;
        t = mid[1] - p[1];
        if (170.0f < (t < 0.0f ? -t : t))
            score -= 100000;
        if (best < score) {
            best = score;
            copy16(best_p, p);
        }
    }

    if (best < 0xFFFE795Fu) {
        float *def = (float *)PS2_PTR(0x0076EC60);

        *(float *)(cam + 0x1C0) = def[0];
        *(float *)(cam + 0x1C4) = def[1];
        *(float *)(cam + 0x1C8) = def[2];
        *(float *)(cam + 0x1CC) = 1.0f;
        *(float *)(cam + 0x1D0) = def[3];
        *(float *)(cam + 0x1D4) = def[4];
        *(float *)(cam + 0x1D8) = def[5];
        *(float *)(cam + 0x1DC) = 1.0f;
        return;
    }
    if (*(u32 *)(a + 0x11C) != 0 && *(u32 *)(b + 0x11C) != 0) {
        float m;

        if (func_002545C0(a) <= func_002545C0(b))
            m = func_002545C0(b);
        else
            m = func_002545C0(a);
        mid[1] = (0.0f + mid[1]) - 2.5f * (m - 40.0f);
    } else {
        float ha = *(float *)((u8 *)PS2_PTR(*(u32 *)(a + 0x114)) + 0x84);
        float hb = *(float *)((u8 *)PS2_PTR(*(u32 *)(b + 0x114)) + 0x84);
        float m = ha <= hb ? hb : ha;

        mid[1] = (0.0f + mid[1]) - 0.5f * (m - 170.0f);
    }
    copy16(cam + 0x1D0, mid);
    copy16(cam + 0x1C0, best_p);
}
