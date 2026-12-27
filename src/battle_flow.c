/*
 * battle_flow.c - battle helpers between 0x00180880 and 0x00183EFC: troop headings and leaders,
 * the troop records' reset, the battle's end states (game state +0x210), the script message
 * queues (0x005BC3A0/0x005BC3A4) and the battle frame's order. Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_BATTLE_FLOW_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern u8 g_00669D60[];
extern u8 g_006A3A30[][0xC0];
extern u8 g_00693970[];
extern int g_006AA574[];
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7CC_a;                  /* the stage's script file */
#define g_005BA7CC ((u32 *)PS2_PTR(g_005BA7CC_a))
#define g_005BA7CC_SET(v) (g_005BA7CC_a = PS2_ADDR(v))
#else
extern u32 *g_005BA7CC[];
#define g_005BA7CC (g_005BA7CC[0])
#define g_005BA7CC_a (*(ps2ptr *)&g_005BA7CC)
#define g_005BA7CC_SET(v) (g_005BA7CC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7E0_a;
#define g_005BA7E0 ((u8 **)PS2_PTR(g_005BA7E0_a))
#define g_005BA7E0_SET(v) (g_005BA7E0_a = PS2_ADDR(v))
#else
extern u8 **g_005BA7E0[];
#define g_005BA7E0 (g_005BA7E0[0])
#define g_005BA7E0_a (*(ps2ptr *)&g_005BA7E0)
#define g_005BA7E0_SET(v) (g_005BA7E0 = (v))
#endif
extern u8 g_005BC3A0[], g_005BC3A4[];
extern u8 g_005BC2A0[0x40][4];

#define GAME_FLAGS (*(u32 *)(g_00669D60 + 0x200))
#define BATTLE_END (*(int *)(g_00669D60 + 0x210))

void func_0022F510(void);
void func_0018AF30(void);

/* `a` brought back between -pi and pi. */
static inline float heading_wrap(float a)
{
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}

/* 0x00180880, 0x140 bytes, matching. A troop record follows its leader (officer +0x14): it takes the
 * leader's place (+0x30); when the leader is down, it also faces like the leader's unit and the
 * province there is blocked (func_0018EFC0). */
void func_00180880(u8 *t)
{
    union {
        u64 all;
        float v[2];
    } at;                                /* the leader's place (x, z) */
    u8 cell[2];
    u8 *o = g_00693970 + *(int *)(t + 0x14) * 0xC0 + 0x100C0;

    func_00191200(at.v, PS2_PTR(*(u32 *)(o + 0x14) + 0x90));   /* (no model: low memory on the PS2) */
    if ((*(u32 *)(o + 0xB8) & 0xC) != 0) {
        cell[0] = (int)at.v[0] / 5000;
        cell[1] = (int)at.v[1] / 5000;
        func_0018EFC0(cell);
        *(float *)(t + 0x20) = heading_wrap(*(float *)(PS2_LOADP(u8 *, o + 0x14) + 0x54));
    }
    *(u64 *)(t + 0x30) = at.all;
}

/* 0x00180E90, 0x2C bytes, matching. Troop `t` loses its leader. */
void func_00180E90(u8 *t)
{
    *(int *)(t + 0x14) = 0x8F;
    *(u32 *)(t + 0x80) &= ~0x20000;
    *(u32 *)(t + 0x84) |= 0x10;
}

/* 0x00180EC0, 0x40 bytes, matching. Troop `t` follows leader `v`. */
void func_00180EC0(u8 *t, int v)
{
    u64 *s = (*(u32 *)(t + 0x80) & 0x20000) != 0 ? (u64 *)(t + 0x30) : (u64 *)(t + 0x28);

    *(u64 *)(t + 0x30) = *s;
    *(int *)(t + 0x14) = v;
    *(u32 *)(t + 0x80) |= 0x20000;
}

/* 0x00182340, 0x8 bytes, matching. */
void func_00182340(void)
{
}

/* 0x00182350, 0x50 bytes, matching. Clears the troop records. */
void func_00182350(void)
{
    func_00118850(g_00693970, 0xE3E8);
    (*g_006AA574) = 0;
    *(int *)PS2_PTR(0x70000160) = !(GAME_FLAGS & 2) ? 0x50 : 0x3C;
}

/* 0x00182C20, 0x8 bytes, matching. */
void func_00182C20(void)
{
}

/* 0x00182E30, 0x40 bytes, matching. The battle is lost. */
void func_00182E30(void)
{
    GAME_FLAGS |= 0x4000000;
    BATTLE_END = 3;
    func_001EE4A0(1);
}

/* 0x00182E70, 0x8C bytes, matching. The battle is won (or a special end). */
void func_00182E70(void)
{
    GAME_FLAGS |= 0x4000000;
    if (GAME_FLAGS & 4) {
        if (*(int *)(g_00669D60 + 0x238) % 5 == 4)
            BATTLE_END = 8;
        else
            BATTLE_END = 9;
    } else {
        BATTLE_END = 0;
        func_001EE4A0(0);
    }
}

/* 0x00182F00, 0x44 bytes, matching. */
int func_00182F00(u8 *e)
{
    if (func_0023E840(e) == 0)
        return 0;
    e[0] &= 0xFC;
    return 1;
}

#ifndef SW2E_PC
typedef struct { u32 *file; u32 w[4]; u8 **lists; } ScObj;
#endif

/* 0x00182F50, 0x98 bytes. Runs the next command of script event `e` (done after the last). */
void func_00182F50(u8 *e)
{
#ifdef SW2E_PC
    u8 *s = (u8 *)g_005BA7CC + g_005BA7CC[3 + e[2]];

    func_0018A290((short int *)(PS2_LOADP(u8 *, (u8 *)g_005BA7E0 + e[2] * 4) + e[3] * 0x10), e[1], 0);
#else
    ScObj *o = (ScObj *)&g_005BA7CC;     /* the script object: file +0, command lists +0x14 */
    int k = e[2];
    u8 *s = (u8 *)o->file + *(int *)((u8 *)o->file + k * 4 + 12);

    func_0018A290((short int *)(o->lists[k] + e[3] * 0x10), e[1], 0);
#endif
    e[3]++;
    if (e[3] >= s[5])
        e[0] &= 0xFE;
}

/* 0x00182FF0, 0x20 bytes, matching. */
static void func_00182FF0(u8 *d, u8 *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = 0;
}

/* 0x00183010, 0x38 bytes, matching. Queues script event `s` (queue `k`). */
static void func_00183010(u8 *s, int k)
{
    func_00182FF0(k != 0 ? g_005BC3A4 : g_005BC3A0, s);
}

/* 0x00183050, 0xDC bytes, matching. */
void func_00183050(int param_1)
{
    u8 *t = (u8 *)&g_005BA7CC_a;
    u8 *r, *o;
    u8 *c = (u8 *)PS2_PTR(param_1);

    r = (u8 *)PS2_PTR(*(u32 *)t + *(int *)PS2_PTR(*(u32 *)t + c[2] * 4 + 0xC));
    o = (u8 *)PS2_PTR(*(int *)PS2_PTR(*(u32 *)(t + 0x10) + c[2] * 4));
    if (c[3] < 7)
        func_0019A4F0(o, 2);
    if ((o[1] & 3) == 0) {
        r[0] &= 0xFC;
    } else {
        if (r[5] > 0)
            func_00182FF0(g_005BC3A0, c);
        else if (c[0] & 0x40)
            func_002D6D70();
        r[0] |= 2;
    }
}

#ifdef SW2E_PC
#define OBJ_183130(a) ((u8 *)PS2_PTR(0x##a))
#else
typedef struct { u8 b[0x100]; } Obj183130;
extern Obj183130 g_005BC3A4_obj, g_005BC2A0_obj;
#define OBJ_183130(a) ((u8 *)(void *)&g_##a##_obj)
#endif
/* 0x00183130, 0x110 bytes, matching. */
void func_00183130(void)
{
    u32 uVar2;
    u8 *m;
    u8 *pbVar1;

    if ((*(u8 *)g_005BC3A0 & 0x20) != 0)
        return;
    m = OBJ_183130(005BC3A4);
    for (;;) {
        if ((*m & 8) != 0)
            return;
        if ((*m & 1) != 0) {
            func_00182F00(m);
        } else {
            pbVar1 = OBJ_183130(005BC2A0);
            for (uVar2 = 0; uVar2 < 0x40; uVar2++) {
                if (pbVar1[3] == 1)
                    break;
                pbVar1 += 4;
            }
            if (uVar2 >= 0x40)
                return;
            if ((*pbVar1 & 1) == 0)
                return;
            func_00183010(pbVar1, 1);
            for (; uVar2 < 0x3F; uVar2++) {
                func_00118AC0((u32 *)(pbVar1), pbVar1 + 4, 4);
                pbVar1 += 4;
            }
            *pbVar1 = 0;
            pbVar1[3] = 0;
        }
    }
}

extern u8 g_00669F60[];

/* 0x00183240, 0x180 bytes, matching. Runs the message window 0x5BC3A0 and its queue (0x5BC2A0, 64
 * entries of 4 bytes: flags, ..., busy byte +3) until one of them has to wait. */
void func_00183240(void)
{
    u32 f, k;
    u8 *win = g_005BC3A0;
    u8 *q;
    u8 b;

    for (;;) {
        f = *(u32 *)g_00669F60;
        if ((f & 0x8000000) != 0)
            return;
        b = *win;
        if (b & 0x38)
            return;
        if (b & 1) {
            if (b & 2) {
                if (func_0035D510(win) == 0)
                    return;
            }
            else
                func_00182F50(win);
            continue;
        }
        if (b & 0x40) {
            if ((f & 8) == 0)
                func_002D6D70();
            return;
        }
        for (k = 0, q = (u8 *)g_005BC2A0; k < 0x40; k++, q += 4) {
            if (q[3] != 1)
                break;
        }
        if (0x3F < k)
            return;
        if ((*q & 1) == 0)
            return;
        if (*q & 2)
            func_00183010(q, 0);
        else
            func_00183050(PS2_ADDR(q));
        for (; k < 0x3F; k++, q += 4)
            func_00118AC0((u32 *)q, q + 4, 4);
        q[0] = 0;
        q[3] = 0;
    }
}

/* 0x001833C0, 0x48 bytes, matching. */
void func_001833C0(int k)
{
    if (k == 0 || (u32)(BATTLE_END - 1) > 1) {
        func_0022F510();
        func_00183240();
        func_00183130();
    }
}

/* 0x001835E0, 0xC bytes, matching. */
void func_001835E0(void)
{
    g_005BC3A4[0] = 0;
}

/* 0x001835F0, 0xC bytes, matching. */
void func_001835F0(void)
{
    g_005BC3A0[0] = 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00183600, 0x64 bytes, matching. Clears the script event records. */
void func_00183600(void)
{
    u32 k;

    for (k = 0; k < 0x40; k++) {
        g_005BC2A0[k][0] = 0;
        g_005BC2A0[k][3] = 0;
    }
}
#pragma pop

/* 0x001839B0, 0x20 bytes, matching. Doubles `v` in two-army battles. */
int func_001839B0(int v)
{
    if ((GAME_FLAGS & 2) != 0)
        v <<= 1;
    return v;
}

/* 0x001839D0, 0x6C bytes, matching. The sum of the battle's counted values. */
int func_001839D0(void)
{
    int s = 0;
    u32 k;
    u32 n = *(u32 *)(g_00669D60 + 0x214);

    for (k = 0; k < 3; k++) {
        if (g_00669D60[0x248 + k] == 0)
            s += k >= n ? 0 : *(int *)(g_00669D60 + 0x218 + k * 4);
    }
    return s;
}

extern u8 g_006A1D58[][0x68];            /* the soldier groups */
extern int g_005BD738[];                   /* the sides' shares are to be counted again */

#define GRP_LEADER(g) PS2_LOADP(u8 *, (g))
#define GRP_STRENGTH(g) (*(int *)((g) + 0x48))
#define GRP_FLAGS(g) (*(u32 *)((g) + 0x64))
#define SIDE_SHARE(k) (*(int *)(g_00669D60 + 0x218 + (k) * 4))

extern int g_005BD734_c[4];              /* frames to the next strength step */
extern int g_005BD738_c[4];              /* the sides' shares are to be counted again */
extern u32 g_00669F60_c[4];              /* settings: battle flags */
extern u32 g_00669F74_c[4];              /* the number of sides */
extern int g_00669F78_c[4], g_00669F7C_c[4], g_00669F80_c[4];    /* the sides' shares */
#define SHARE_CAP(v)   ((v) > 1000 ? 1000 : (v))
#define SHARE_CLAMP(v) (SHARE_CAP(v) > 1 ? SHARE_CAP(v) : 1)

/* Whether the 300 frames are over. */
static inline int shares_timer(void)
{
    if (g_005BD734_c[0] != 0 && --g_005BD734_c[0] == 0)
        return 1;
    return 0;
}

static inline int without(u32 f, u32 m)
{
    return !(f & m);
}

/* Whether a leader with flags `f` counts (bit 0 set, none of 0x8C40002). */
static inline int leader_ready(u32 f)
{
    int ok = 0;

    switch (f & 1) {
    case 0:
        break;
    default:
        if (without(f, 0x8C40002))
            ok = 1;
    }
    return ok;
}

static inline int side_share(u32 k)
{
    if (k >= g_00669F74_c[0])
        return 0;
    return SIDE_SHARE(k);
}
/* The original copies the shares into a local it never reads. */
#ifdef SW2E_PC
#define COPY_SHARES() ((void)0)
#else
#define COPY_SHARES() do {                                              \
        for (k = 0; k < g_00669F74_c[0]; k++)                           \
            sums[k] = side_share(k);                                    \
    } while (0)
#endif

/* 0x00183A40, 0x3A0 bytes, matching. Every 300 frames, the living groups of sides 1 and 2 (not flags
 * 0x1180) grow by 1 (1000 at most); then the sides' shares (settings +0x218, per thousand of all
 * the counted groups' strength) are counted again: fixed 100 / 450 / 450 with battle flag 4,
 * 200 / 800 with flag 8. */
static void func_00183A40(int unused)
{
    u32 f;
    u8 *l2;
    u8 *l;
    int sums[3];
    int total;
    u8 *g2;
    u32 k;
    int v;
    u8 *g;

    if (shares_timer()) {
        g = g_006A1D58[0];
        for (k = 0; k < 0x47; k++, g += 0x68) {
            if (GRP_FLAGS(g) & 1) {
                l2 = GRP_LEADER(g);
                f = *(u32 *)(l2 + 0x80);
                if (leader_ready(f) && (f & 0x1180) == 0 && l2[0x79] != 0) {
                    v = GRP_STRENGTH(g) + 1;
                    GRP_STRENGTH(g) = SHARE_CLAMP(v);
                }
            }
        }
        g_005BD738_c[0] = 1;
        g_005BD734_c[0] = 300;
    }
    if (g_005BD738_c[0] != 0) {
        sums[0] = 0;
        sums[1] = 0;
        sums[2] = 0;
        total = 0;
        g2 = g_006A1D58[0];
        for (k = 0; k < 0x47; k++, g2 += 0x68) {
            if (GRP_FLAGS(g2) & 1) {
                l = GRP_LEADER(g2);
                f = *(u32 *)(l + 0x80);
                if ((f & 0x40002) == 0 && (f & 0xC01180) == 0) {
                    total += GRP_STRENGTH(g2);
                    sums[l[0x79]] += GRP_STRENGTH(g2);
                }
            }
        }
        if ((g_00669F60_c[0] & 4) != 0) {
            g_00669F78_c[0] = 100;
            g_00669F7C_c[0] = 0x1C2;
            g_00669F80_c[0] = 0x1C2;
            COPY_SHARES();
        } else if ((g_00669F60_c[0] & 8) != 0) {
            g_00669F78_c[0] = 200;
            g_00669F7C_c[0] = 800;
            COPY_SHARES();
        } else {
            sums[2] = 0;
            for (k = 0; k < 2; k++) {
                if (g_00669D60[0x248 + k] == 0) {
#ifdef SW2E_PC
                    if (total == 0)      /* (MIPS divides by 0 without a trap) */
                        continue;
#endif
                    v = sums[k] * 1000 / total;
                    v = SHARE_CLAMP(v);
                    if (v > 0 || v <= 1000)      /* (always) */
                        SIDE_SHARE(k) = v;
                    sums[k] = v;
                }
            }
        }
        g_005BD738_c[0] = 0;
    }
}

/* 0x00183DE0, 0x84 bytes, matching. The battle frame's script and end steps. */
void func_00183DE0(void)
{
    if ((GAME_FLAGS & 0x4000000) != 0) {
        func_001833C0(1);
    } else if ((GAME_FLAGS & 0x10000000) != 0) {
        func_0018BDE0();
    } else {
        func_00186050();
        func_001833C0(0);
        func_0018BDE0();
        func_00183A40(0);
    }
    func_0018AF30();
}

/* 0x00183E70, 0x8C bytes, matching. Keeps officer `o`'s models, motions and voices loaded. */
void func_00183E70(u8 *o)
{
    u8 *r = g_005BA6A0 + *(u16 *)(o + 0x20) * 0x2C;

    func_00279380(o[6], 2);
    func_00279380(r[6], 2);
    func_00279450(o[7], 0);
    func_00279450(r[7], 0);
    func_002795A0(o[9]);
    func_002795A0(r[9]);
}

extern u32 g_006AA578[];                 /* the next free battle officer (outside small data) */

void func_001823A0(u8 *o);
void func_002A69D0(int k);
void func_00279240(void);
void func_002796A0(u32 a);
void func_0022FF00(void);
void func_002D6FC0(void);
void func_001BB7F0(int a);

#define OFF_FL(o) (*(u32 *)((o) + 0xB8))

/* 0x001827F0, 0xC4 bytes, matching. The battle officers' frame (the shown life follows the life). */
void func_001827F0(void)
{
    u32 k;

    for (k = 0; k < 0x8F; k++) {
        u8 *o = g_006A3A30[k];
        u32 f;

        if ((OFF_FL(o) & 1) == 0)
            continue;
        if ((OFF_FL(o) & 0x6000C) != 0)
            func_001823A0(o);
        f = OFF_FL(o);
        if ((f & 0xC) != 0 && (f & 0x10) == 0) {
            short *l = (short *)(o + 0x80);
            short v = l[2];

            if (l[1] < v)
                l[2] = v - 1;
        } else if ((f & 2) == 0) {
            func_002045E0(o);
        }
    }
}

/* 0x001828C0, 0x94 bytes, matching. Takes a free battle officer record (from 4 on; 0: none). */
u8 *func_001828C0(void)
{
    u8 *r = 0;
    u32 n;
    u32 i = g_006AA578[0];

    for (n = 4; n < 0x7A; n++) {
        u8 *o = g_00693970 + i * 0xC0 + 0x100C0;

        if ((OFF_FL(o) & 1) == 0) {
            OFF_FL(o) |= 1;
            r = o;
            break;
        }
        if (i < 0x79)
            i++;
        else
            i = 4;
    }
    g_006AA578[0] = i;
    return r;
}

/* 0x00182960, 0x7C bytes, matching. Frees battle officer `o`. */
void func_00182960(u8 *o)
{
    if ((OFF_FL(o) & 0x8000) != 0)
        func_00204D20(o);
    else
        func_002A69D0((o - g_006A3A30[0]) / 0xC0);
    func_00166160(PS2_LOADP(u8 *, (o + 0x14)));
    *(u32 *)(o + 0xBC) = 0;
    OFF_FL(o) = 0;
}

/* 0x00182B40, 0xDC bytes, matching. Saves the four players' officers into `p`; its end. */
u8 *func_00182B40(u8 *p)
{
    u32 k;

    for (k = 0; k < 4; k++) {
        u8 *o = g_006A3A30[k];

        if ((OFF_FL(o) & 1) != 0) {
            func_00118AC0((unsigned int *)(p), PS2_LOADP(u8 *, (o + 0x14)) + 0x90, 0x10);
            func_00118AC0((unsigned int *)(p + 0x10), PS2_LOADP(u8 *, (o + 0x14)) + 0x50, 0x10);
            func_00118AC0((unsigned int *)(p + 0x20), o + 0x80, 0x18);
            func_00118AC0((unsigned int *)(p + 0x38), o + 0x98, 0x20);
            func_00118AC0((unsigned int *)(p + 0x58), o + 0xB8, 4);
            func_00118AC0((unsigned int *)(p + 0x5C), o + 0xBC, 4);
            p += 0x60;
        } else {
            p += 0x60;
        }
    }
    return p;
}

/* 0x00183F00, 0xF0 bytes, matching. Keeps troop `t`'s two officers loaded (by its kind), unless the troop
 * has flag 0x400 and func_00362F40 marks it. */
void func_00183F00(u8 *t)
{
    int kind = 2;
    u8 *a;
    u8 *b;
    u32 f;

    if ((*(u32 *)(t + 0x80) & 0x400) != 0) {
        u32 i = (t - g_00693970) / 0x88;

        if (func_00362F40(i >> 3, i & 7) != 0)
            return;
    }
    b = PS2_LOADP(u8 *, (t + 8));
    a = PS2_LOADP(u8 *, (t + 0xC));
    f = *(u32 *)(t + 0x80);
    if ((f & 0x10) != 0)
        kind = 0;
    else if ((f & 0x20) != 0)
        kind = 1;
    func_00279380(b[6], kind);
    func_00279380(a[6], kind);
    func_00279450(b[7], 0);
    func_00279450(a[7], 0);
    func_002795A0(b[9]);
    func_002795A0(a[9]);
}

/* 0x00184270, 0x8C bytes, matching. */
void func_00184270(void)
{
    u32 k;

    for (k = 0; k < 0x1AD; k++) {
        u8 *t = g_00693970 + k * 0x88;
        u32 f = *(u32 *)(t + 0x80);

        if ((f & 1) != 0 && (f & 0x30) == 0 && (f & 0x180) == 0 && (k < 0x166 || k >= 0x170))
            func_00183F00(t);
    }
}

/* 0x00184980, 0x6C bytes, matching. */
void func_00184980(void)
{
    u32 k;

    func_00279240();
    for (k = 0x166; k < 0x170; k++) {
        u8 *t = g_00693970 + k * 0x88;

        if ((*(u32 *)(t + 0x80) & 1) != 0)
            func_00183F00(t);
    }
    func_002796A0(GAME_FLAGS & 2);
}

/* 0x00185160, 0xA4 bytes, matching. Frees the battle. */
void func_00185160(void)
{
    func_0018C080();
    func_0018BF10();
    func_002C4BF0();
    func_0023ED10();
    func_00356050();
    func_003577D0();
    func_0022FF00();
    func_0018BD40();
    func_0018B890();
    func_003E5DE0();
    func_003E5D20();
    func_00354560();
    func_001BC280();
    func_0036FEE0();
    func_0035E0D0();
    func_003F66B0();
    func_003F81D0();
    func_002D6FC0();
}

/* 0x00185300, 0x84 bytes, matching. */
void func_00185300(void)
{
    if (*(int *)(g_00669D60 + 0x20C) == 1) {
        func_00184410();
        func_001BB7F0(0);
    } else {
        func_00183600();
        func_001835F0();
        func_001835E0();
        func_00184550();
        g_005BD738[0] = 1;
        func_00183A40(0);
    }
    func_003E5610();
    func_00184980();
}

#pragma push
#pragma opt_propagation off
/* 0x00184300, 0x10C bytes, matching. Chooses what stays loaded for the battle (`how` 3: 0x00183FF0
 * alone): the keep lists cleared, both players' officers (the second's with its flags 0x30),
 * the troops (2: 0x00184100, else 0x00184270 or the Empire's 0x0032FC80), the players' motion
 * packs, then the list is applied. */
void func_00184300(int how)
{
    u8 *u;
    u32 k;
    int f = 2;

    if (how == 3) {
        func_00183FF0();
        return;
    }
    func_00279240();
    u = func_0035DCD0(0);
    func_00279450(((u8 *)PS2_PTR(*(u32 *)(u + 8)))[7], f);
    if ((GAME_FLAGS & 2) != 0) {
        u = func_0035DCD0(1);
        func_00279450(((u8 *)PS2_PTR(*(u32 *)(u + 8)))[7], *(u32 *)(u + 0x80) & 0x30);
    }
    if (how == 2)
        func_00184100();
    else if (func_0032E7B0() != 0)
        func_0032FC80();
    else
        func_00184270();
    k = 0;
    do {
        func_00279620(func_001F0540(k));
        k++;
    } while (k < 2);
    func_002798B0(GAME_FLAGS & 2);
}
#pragma pop

typedef enum { MODE_NONE = -1, MODE_0 } BattleMode;
typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} Bits1854;
typedef struct {
    u8 pad_00[0x10];
    u8 events[0x10];           /* +0x10 (0x00669D70) */
    u8 pad_20[0x38];
    int mode;                  /* +0x58 */
    u8 pad_5C[0x1EC];
    u8 out[6];                 /* +0x248: player slot not in use */
    u8 officer[8];             /* +0x24E */
} Settings1854;
extern Settings1854 s_00669D60;
#define SET1854 s_00669D60
#define ITEM_BITS g_00669D7F[0]
extern int g_00669DB8_n[], g_00669DC0_n[], g_00669F74_n[], g_00669F98_n[];
extern u8 g_00669FB1_n[], g_00669FB2_n[], g_00669FB3_n[];
extern int g_005BA694_n[], g_005BD728_n[], g_005BD72C_n[], g_005BD734_n[], g_005BD738_n[], g_005BD73C_n[];
extern u32 g_005BD724_n[];
extern u8 g_005BD740_n[], g_005BD741_n[], g_005BD742_n[], g_005BD743_n[], g_005BD744_n[], g_005BD745_n[];
extern u8 g_00669D7F[];
extern Bits1854 g_0073DCA3_n[], g_0073DF33_n[];
static inline void clear_event(u8 *p, int n)
{
    p[n >> 3] &= (u8)~(u8)(1 << n % 8);
}
#pragma push
#pragma opt_unroll_loops on
/* 0x001854C0, 0x7D8 bytes, matching. Starts a battle: picks its scenario entry (modes 2 and 3 have their
 * own), copies the entry's player list to the settings, clears the counters and, for the first
 * battle, the settings' event bits; in mode 2, every fifth battle takes the unlocked items; then
 * sets every battle module up. */
void func_001854C0(void)
{
    int id;
    int round;
    u32 k;
    int entry;
    u32 n;
    BattleMode mode;
    u8 *e;
    u32 i;

    if (*(volatile int *)g_00669DB8_n == 2)
        id = g_00669DC0_n[g_00669F98_n[0] % 5];
    else
        id = g_00669DC0_n[0];
    mode = g_00669DB8_n[0];
    entry = id;
    round = mode == 2 ? g_00669F98_n[0] % 5 : 0;

    func_00354500();
    func_003E5970();
    func_003E5D80();
    if (g_00669DB8_n[0] == 2)
        entry = 0x54;
    else if (g_00669DB8_n[0] == 3)
        entry = 0x55;
    e = (u8 *)PS2_PTR(g_005BA694_n[0] + entry * 100);
    g_005BD724_n[0] = PS2_ADDR(e);
    n = e[7];
    g_00669F74_n[0] = n;
    for (k = 0; k < n; k++) {
        SET1854.out[k] = 0;
        SET1854.officer[k] = e[8 + k];
    }
    for (; k < 3; k++)
        SET1854.out[k] = 1;
    g_005BD734_n[0] = 300;
    func_003E6C10();
    func_003E68D0();
    func_003E6C60();
    func_003E6CA0();
    g_005BD72C_n[0] = 0;
    g_005BD728_n[0] = 0;
    g_005BD740_n[0] = 0;
    g_005BD741_n[0] = 0;
    g_005BD742_n[0] = 0;
    g_005BD743_n[0] = 0;
    g_005BD744_n[0] = 0;
    g_005BD745_n[0] = 0;
    g_00669FB1_n[0] = 0;
    g_00669FB2_n[0] = 0;
    g_00669FB3_n[0] = 0;
    k = 0;
    g_0073DCA3_n[0].b2 = k;
    g_0073DF33_n[0].b2 = k;
    if (round == 0) {
        for (i = 0; i < 0x81; i++)
            clear_event(SET1854.events, i);
    }
    if (mode == 2 && round % 5 == 0) {
        ITEM_BITS |= 0x1;
        if (func_0019EDA0() != 0)
            ITEM_BITS |= 0x2;
        else
            ITEM_BITS &= 0xFD;
        if (func_0019EDC0() != 0)
            ITEM_BITS |= 0x4;
        else
            ITEM_BITS &= 0xFB;
        if (func_0019EDE0() != 0)
            ITEM_BITS |= 0x8;
        else
            ITEM_BITS &= 0xF7;
        if (func_0019EE00() != 0)
            ITEM_BITS |= 0x10;
        else
            ITEM_BITS &= 0xEF;
        if (func_0019EE20() != 0)
            ITEM_BITS |= 0x20;
        else
            ITEM_BITS &= 0xDF;
        if (func_0019EE70() != 0)
            ITEM_BITS |= 0x40;
        else
            ITEM_BITS &= 0xBF;
        if (func_0019EEC0() != 0)
            ITEM_BITS |= 0x80;
        else
            ITEM_BITS &= 0x7F;
    }
    func_0018BF20();
    func_0018C090();
    func_0018B8A0();
    func_0022FF10();
    func_0023ED20();
    func_00355FE0();
    func_00357770();
    func_002C4C00();
    func_0018BDA0();
    func_003E5E00();
    g_005BD73C_n[0] = func_00184AE0(e, mode, id);
    func_001BC2C0();
    func_001849F0();
    func_00347AC0();
    func_003E5690();
    func_00355490();
    func_00186190();
    func_003E5570();
    func_003E55F0();
    g_005BD738_n[0] = 1;
    func_00183A40(1);
    if (round == 0) {
        if (mode != 3)
            func_00184300(mode);
        func_002D7080(mode, id);
    }
}
#pragma pop
