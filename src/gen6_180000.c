/*
 * gen6_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 10 % of the original. Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00799A20[0x18];
#include "sw2e_mem.h"
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003A7BF0   /* the original caller here passes a full int */
void func_003A7BF0(int, int);
#define SW2E_OWN_PROTO_func_001F17D0   /* the original caller here passes the count as an int */
void func_001F17D0(u8 *, unsigned char, int);
#define SW2E_OWN_PROTO_func_00242900   /* the original caller here (0x00242C40) passes the action as a u16 */
int func_00242900(unsigned char *, unsigned short, int);
#define SW2E_OWN_PROTO_func_001BEA30   /* (its caller here takes the byte result as an int) */
int func_001BEA30(int);
#endif
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_00442420[];
extern u8 g_00442424[];
extern u8 g_00442428[];
extern u8 g_0044242C[];
extern int g_004479B0[], g_004479E0[];   /* ranks of kinds 0x5A.., values by rank */
extern u8 g_00459B60[0x8];
extern u8 g_0045D898[0x4];
extern u8 g_0056CCA4[0x24];
extern u8 g_00669DB8[];

/* One-bit signed views of a flag byte. */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} SBits8g;
extern u8 g_00669F60[];
extern u8 g_0068F0F8[];
extern u8 g_00693703[];
extern u8 g_0069382B[];
extern u8 g_00693953[];
extern u8 g_0073C79D[];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[0x4];
extern u8 g_00799A74[0x4];
extern u8 g_00799A70[];
extern u8 g_007BA8B0[0x10];
extern u8 g_007BA8C8[];
extern u8 g_007BAC0D[];
extern u8 g_007BAE74[0x1C];
extern u8 g_007BAE94[];
extern u8 g_007BAE7C[0x4];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045D5F0;   /* (small data) */
extern int g_0045D5F4;   /* (small data) */
extern int g_0045D5FC;   /* (small data) */
extern int g_0045D6DC;   /* (small data) */
extern int g_0045D6E0;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
extern int g_70000150;   /* (small data) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
extern u32 g_7000015C;   /* (scratchpad) */

int func_001204B0();
int func_002F7D90();

/* 0x001DEFB0, 0x15C bytes, matching. Slot `k` (below 0x20; + the event side byte 0x0073C79D when
 * func_0020E1F0) of the officer table 0x00730E50 gets the officer picked by event id `id`
 * (0x3B6-0x3BA and 900: func_00337A10 of func_0032F420; 1000: the leader of the side's base). */
extern u8 g_006A1D58[], g_00730E50[];

void func_001DEFB0(int k, int id)
{
    u32 who = 0x19F;
    u32 side = 0;

    if (func_0020E1F0() != 0)
        side = g_0073C79D[0];
    if ((k & 0xFFFF) < 0x20) {
        switch (id) {
        case 1000:
            who = *(u16 *)func_00338410(((int)PS2_ADDR(func_0035DD10(side)) - (int)PS2_ADDR(g_006A1D58)) / 0x68);
            break;
        case 900:
            who = func_00337A10(func_0032F420(0));
            break;
        case 0x3B6:
        case 0x3B7:
        case 0x3B8:
        case 0x3B9:
        case 0x3BA:
            who = func_00337A10(func_0032F420(id - 0x3B5));
            break;
        }
        if (who != 0x19F)
            *(u32 *)(g_00730E50 + ((k & 0xFFFF) + side) * 4) = func_002F6980(who);
    }
}

/* 0x001EA680, 0x1DC bytes, matching. One step of a unit's countdown (+0x74 steps left, +0x4E start,
 * +0x52 value, +0x50 limit): with steps left, a random draw may use one step up, the value is
 * moved by the rate of func_001ECEA0 and the steps used are reported to func_001F17D0 and
 * `out`; without, the first time (+0x4E zero) sets flag 2 of +0x80 and returns 1 unless flag 4. */
#define EA_SEED (*(u32 *)PS2_PTR(0x7000015C))
#define EA_RANDOM() (EA_SEED = EA_SEED * 0x41C64E6D + 0x3039, EA_SEED >> 0x10 & 0xFFFF)
#define EA_MIN(a, b) ((a) > (b) ? (b) : (a))
int func_001EA680(u8 *u, u32 *out)
{
    short lim;
    int e;
    u32 r;
    int v;
    int m;
    int rate;
    int w;
    int cnt;
    int d;
    int cur;
    int n;
    int ret;

    ret = 0;
    n = u[0x74];
    cur = *(short *)(u + 0x52);
    d = *(short *)(u + 0x4E);
    cnt = 0;
    if (n > 0) {
        w = cur - d;
        rate = func_001ECEA0(u, 0);
        r = n != 0 ? EA_RANDOM() % n : 0;
        if (r == 0) {
            m = n - 1;
            if (w <= rate * m) {
                cnt++;
                n = m;
                v = m & 0xFF;
                if (v > 9)
                    v = 9;
                u[0x74] = v;
            }
        }
        if (w < n) {
            v = w & 0xFF;
            if (v > 9)
                v = 9;
            u[0x74] = v;
            cnt += n - w;
        } else if (rate * n < w) {
            e = d + rate * n;
            lim = *(short *)(u + 0x50);
            *(short *)(u + 0x52) = EA_MIN((short)e, lim) > 0 ? EA_MIN((short)e, lim) : 0;
        }
        func_001F17D0(u + 0x40, u[0x79], (u8)cnt);
        *out = cnt;
    } else {
        if (d == 0) {
            *(u32 *)(u + 0x80) |= 2;
            cnt++;
            if ((*(u32 *)(u + 0x80) & 4) == 0)
                ret = 1;
        }
        *out = cnt;
    }
    return ret;
}
#undef EA_SEED
#undef EA_RANDOM
#undef EA_MIN

extern u8 g_00732220[0x10];
/* Clears two of a player's quadword pairs (inlined in 0x001FA710). */
static inline void clr_001FA710(u8 *x)
{
    *(unsigned long long *)(x + 0x30) = 0;
    *(unsigned long long *)(x + 0x40) = 0;
}

extern u32 g_007325E4[];

/* 0x001FA710, 0x74 bytes. */
static void func_001FA710(void)
{
    u8 *b = (u8 *)&g_00732220;
    u8 *q;

    q = (u8 *)PS2_PTR(*(u32 *)(b + 0x2E0)) + 0x1AE60;
    g_007325E4[0] = 0;
    clr_001FA710(q);
    clr_001FA710((u8 *)PS2_PTR(*(u32 *)(b + 0x2E0)) + 0x1AEB0);
    clr_001FA710((u8 *)PS2_PTR(*(u32 *)(b + 0x2E4)) + 0x1AE60);
    clr_001FA710((u8 *)PS2_PTR(*(u32 *)(b + 0x2E4)) + 0x1AEB0);
}

typedef struct {             /* a GS sprite packet */
    u8 tag[0x20];
    unsigned long long rgba, uv0, xyz0, uv1, xyz1, end;
} TipSprite;
extern ps2ptr g_00732500[];  /* the two draw packets */
#define TEXT_COLOUR(c) \
    *(u32 *)(g_0056CCA4) = (c); \
    *(u32 *)(g_0056CCA4 + 0x4) = (c); \
    *(u32 *)(g_0056CCA4 + 0x8) = (c); \
    *(u32 *)(g_0056CCA4 + 0xC) = (c)
#define TIP_XYZ(x, y) ((long long)(x) | (long long)((y) / g_70000154 + 0x7FFF + 1) << 16 | 0xFFFELL << 32)
#define TIP_UV(u, v) ((unsigned long long)((u) * 16 + 8) | (unsigned long long)((v) * 16 + 8) << 16)

/* 0x001FA790, 0x2C8 bytes, matching. The mission tip on the battle screen: nothing to say, or the
 * window is covered in two-player mode (0x001FA710 hides it); else its text right-aligned, drawn
 * twice (shadow then text colour), and the two sprites of its band placed behind it. */
void func_001FA790(void)
{
    u8 *b = (u8 *)PS2_PTR(g_00732500[*(int *)PS2_PTR(0x70000150)]);
    char *text;
    TipSprite *s;
    int w, x, y;

    func_003F55E0();
    func_003F5620();
    if (func_003F5650() == 0) {
        func_001FA710();
        return;
    }
    if ((*(u32 *)g_00669F60 & 2) != 0 && (g_00693703[0] != 0 || g_0069382B[0] != 0 || g_00693953[0] != 0)) {
        func_001FA710();
        return;
    }
    text = func_003F5760();
    w = func_00146D80((u8 *)text, 0, 0);
    TEXT_COLOUR(6);
    if ((*(u32 *)g_00669F60 & 2) != 0) {
        x = 0x1F0 - w;
        func_00146270((u8 *)text, x, 0xB8, 1, 0);
        y = 0xD2;
    } else {
        x = 0x1F0 - w;
        func_00146270((u8 *)text, x, 0x122, 1, 0);
        y = 0x14D;
    }
    TEXT_COLOUR(5);
    s = (TipSprite *)(b + 0x1AE60);
    s->xyz0 = TIP_XYZ(x * 16 + 0x7000, y * 16 - 0xE00);
    s->xyz1 = TIP_XYZ(0x9000, (y + 0x20) * 16 - 0xE00);
    s->uv0 = 0x4C80488;
    s->uv1 = 0x68804F8;
    s = (TipSprite *)(b + 0x1AEB0);
    s->xyz0 = TIP_XYZ((0x1A8 - w) * 16 + 0x7000, y * 16 - 0xE00);
    s->xyz1 = TIP_XYZ(x * 16 + 0x7000, (y + 0x20) * 16 - 0xE00);
    s->uv0 = 0x4C80008;
    s->uv1 = 0x6880488;
}

/* 0x0020BF50, 0x124 bytes, matching. */
void func_0020BF50(int param_1, int param_2, u8 *param_3)
{
    u8 cVar4;
    u8 * iVar5;
    int iVar6;
    int lVar7;
    u16 * puVar9;
    int uVar1;
    u32 uVar2;
    int uVar3;
    u32 uVar8;

    uVar1 = *(u16 *)(param_3 + 0x54);
    iVar5 = func_001FF140(uVar1);
    uVar2 = *(u32 *)(param_3 + 0x5C);
    uVar3 = (u8)func_001FF100(uVar1, 2);
    cVar4 = func_001FF100(uVar1, 1);
    if (cVar4 != 0) {
        puVar9 = (u16 *)(iVar5 + 0x30);
        uVar8 = 0;
        if (*(u16 *)(iVar5 + 4) != 0) {
            do {
                if ((uVar2 & 1 << uVar8) != 0) {
                    lVar7 = func_001FF2C0(puVar9, uVar3);
                    if (lVar7 != 1) {
                        iVar6 = func_00207D80(*puVar9);
                        param_2 = param_2 + iVar6 * 0x20;
                    }
                    else {
                        param_2 = func_0020BAC0(param_1, param_2, PS2_ADDR(param_3), PS2_ADDR(puVar9));
                    }
                }
                uVar8 = uVar8 + 1;
                puVar9 = (u16 *)func_001FF230((u8 *)puVar9);
            } while (uVar8 < *(u16 *)(iVar5 + 4));
        }
    }
}

/* 0x00240A60, 0xC8 bytes, matching. */
void func_00240A60(u8 *param_1, int param_2)
{
    if (((SBits8g *)(param_1 + 0x19C))->f1 != 0) {
        param_1[0x184] = 1;
    } else if (param_2 & 0x1F00000) {
        if (param_2 & 0x100000)
            param_1[0x184] = 2;
        else if (param_2 & 0x400000)
            param_1[0x184] = 3;
        else if (param_2 & 0x200000)
            param_1[0x184] = 4;
        else if (param_2 & 0x800000)
            param_1[0x184] = 5;
        else if (param_2 & 0x1000000)
            param_1[0x184] = 6;
    } else {
        param_1[0x184] = 0;
    }
}

/* 0x00240C00, 0xA0 bytes, matching. */
int func_00240C00(u8 *param_1)
{
    u8 *u = param_1 + 0x1E0;

    if (((SBits8g *)(param_1 + 0x19C))->f7 != 0)
        return 0;
    if ((*(u32 *)(param_1 + 0x13C) & 4) == 0)
        return 0;
    if (*(u32 *)g_00669DB8 != 4 && func_002711F0(param_1) == 0)
        return 0;
    if (*(u32 *)((u8 *)PS2_PTR(*(int *)(u + 0x30)) + 0x18) & 0x400000)
        return 1;
    return 0;
}

/* 0x00242C40, 0x5AC bytes, matching. Unit `u`'s next action from its current one (+0x210) and its flags
 * +0x13C (func_00242900 steps), *out = 1 when it took the one of func_00271440; actions 0x60 and
 * 0x6E are kept, others follow the action of the unit at +0x288 when the current one goes on. */
u16 func_00242C40(u8 *u, u32 *out, int late)
{
    typedef struct { signed char b0 : 1; signed char b1 : 1; } SB2_242C40;
    u8 *cur;
    u8 *w;
    u8 *other;
    int busy;
    int r;
    u16 act;
    u32 f;
    u16 now;

    w = u + 0x1E0;
    cur = PS2_LOADP(u8 *, (u + 0x210));
    act = *(u16 *)cur;
    busy = *(int *)(cur + 0x14);
    r = func_001BEA30(*(u8 *)PS2_PTR((*(int *)(u + 0x110) + 0x1C)));
    *out = 0;
    other = PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (w + 0xA8)) + 0x210));
    if (act == 0x60)
        return act;
    f = *(u32 *)(u + 0x13C);
    if ((f & 0x20) != 0 && (*(u32 *)(cur + 0x18) & 2) != 0)
        act = 0x60;
    if (late == 0 && ((f & 0x1000000) == 0 || u[0x14E] < 2)) {
        if ((f & 0x8000) != 0)
            act = func_00242900(u, act, -1);
        if ((*(u32 *)(u + 0x13C) & 1) != 0)
            act = func_00242900(u, act, 1);
        if ((*(u32 *)(u + 0x13C) & 0x10000) != 0)
            act = func_00242900(u, act, -2);
        if ((*(u32 *)(u + 0x13C) & 2) != 0)
            act = func_00242900(u, act, 2);
        if ((*(u32 *)(u + 0x13C) & 0x100000) != 0)
            act = func_00242900(u, act, -0x20);
        if ((*(u32 *)(u + 0x13C) & 0x20) != 0)
            act = func_00242900(u, act, 0x20);
    }
    if (r != 0) {
        if ((*(u32 *)(u + 0x13C) & 0x20000) != 0)
            act = func_00242900(u, act, -4);
        if (func_00240C00(u) != 0) {
            act = func_00242900(u, act, 4);
            u[0x182] = 0;
        }
    } else if (((SB2_242C40 *)(u + 0x19C))->b1) {
        if ((*(u32 *)(u + 0x13C) & 0x20000) != 0)
            act = func_00242900(u, act, -4);
    } else if (func_00240C00(u) != 0) {
        ((SB2_242C40 *)(u + 0x19C))->b1 = 1;
        *(u32 *)(w + 0x64) = 0;
        *out = 1;
        func_001514C0(u);
        act = func_00271440(u);
    } else if (busy == 0 && func_00271300(u) == 0 && (*(u32 *)(cur + 0x18) & 4) != 0 &&
               (*(u32 *)(other + 0x18) & 0x20) == 0 && (*(u32 *)(u + 0x13C) & 0x20000) != 0) {
        act = 0x6E;
    }
    if (act != *PS2_LOADP(u16 *, (w + 0x30)))
        *(u32 *)(w + 0x48) = 0;
    if (act == 0x6E) {
        if (func_00271300(u) != 0 || (*(u32 *)(u + 0x13C) & 0x20000) == 0)
            act = *PS2_LOADP(u16 *, (w + 0x30));
        else
            return act;
    }
    now = *PS2_LOADP(u16 *, (w + 0x30));
    if (act != now)
        return act;
    if (busy != 0)
        return act;
    if ((*(u32 *)(cur + 0x18) & 0x800) != 0 || now == 0x5D)
        return act;
    switch (*(u16 *)other) {
    case 0:
    case 1:
    case 2:
    case 0x14:
        act = 0x57;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1D:
    case 0x13:
    case 0x1C:
        act = 0x58;
        break;
    case 8:
        act = 0x57;
        break;
    case 9:
    case 0xE:
        act = 0x5C;
        break;
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
        act = 0x5A;
        break;
    case 0x15:
        act = 0x59;
        break;
    case 0x16:
        act = 0x5E;
        break;
    case 0x17:
        act = 0x5F;
        break;
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
        act = 0x57;
        break;
    case 0x97:
        act = 0x5C;
        break;
    case 0x98:
    case 0x99:
    case 0x9A:
        act = 0x58;
        break;
    }
    return act;
}

/* 0x00244430, 0x58 bytes, matching. */
void func_00244430(u8 *param_1)
{
    if ((int)*(u16 *)(param_1 + 0x15E) % 0xD == 0) {
        if (((SBits8g *)(param_1 + 0x19D))->f6 != 0) {
            func_00243F10(param_1, *(u8 *)(param_1 + 0x183));
        }
        else {
            func_00244260(param_1, *(u8 *)(param_1 + 0x183));
        }
    }
}

/* 0x002CBE60, 0x58 bytes, matching. Sets the RGBAQ words (Q = 1.0) of a quad's two top and two bottom
 * vertices: colour (r, g, b), alpha a0 on top and a1 at the bottom. */
void func_002CBE60(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    unsigned long long c, t, b;

    c = (unsigned long long)(u8)param_4 << 16 | ((unsigned long long)(u8)param_2 | (unsigned long long)(u8)param_3 << 8);
    t = (unsigned long long)(u8)param_5 << 24 | c | (unsigned long long)0x3F800000 << 32;
    b = (unsigned long long)(u8)param_6 << 24 | c | (unsigned long long)0x3F800000 << 32;
    *(unsigned long long *)(param_1 + 0x20) = t;
    *(unsigned long long *)(param_1 + 0x38) = t;
    *(unsigned long long *)(param_1 + 0x50) = b;
    *(unsigned long long *)(param_1 + 0x68) = b;
}

/* 0x002D6560, 0x27C bytes. */
void func_002D6560(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int u;
    int v;
    int w;
    int h;
    int y0;
    int yh;
    int xx;
    unsigned long long zz;

    param_2 = param_2 * 0x10;
    *(unsigned long long *)(param_1 + 0x18) = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F6D);
    v = *(int *)(g_00442424 + param_2);
    *(unsigned long long *)(param_1 + 0x20) = (long long)(int)(param_6 & 0xFF) << 0x18 | 0x3F80000000808080;
    u = *(int *)(g_00442420 + param_2);
    h = *(int *)(g_0044242C + param_2);
    *(unsigned long long *)(param_1 + 0x28) = (long long)(u << 4 | 8) | (long long)(v << 4 | 8) << 0x10;
    w = *(int *)(g_00442428 + param_2);
    *(unsigned long long *)(param_1 + 0x38) = (long long)((w + u) * 0x10 | 8) | (long long)((h + v) * 0x10 | 8) << 0x10;
    y0 = param_4 * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    zz = (long long)(0xFFFE - param_5) << 0x20;
    *(unsigned long long *)(param_1 + 0x30) = zz | ((long long)(param_3 * 0x10 + 0x7000)
        | (long long)((y0 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
    yh = h * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    xx = (w + param_3) * 0x10 + 0x7000;
    *(unsigned long long *)(param_1 + 0x40) = zz | ((long long)xx
        | (long long)(((yh + y0) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10);
}

/* 0x002D8370, 0x64 bytes, matching. */
int func_002D8370(void)
{
    int r = 1;

    if (func_0022DD60() == -1) {
        func_0022DD70(0);
        func_0022DD50();
    }
    func_0022DCD0();
    if (func_0022DD60() == 2)
        r = 0;
    return r;
}

/* 0x002DB680, 0x7C bytes, matching. */
void func_002DB680(void)
{
    u8 buf[208];
    u8 *st = (u8 *)func_003C0070();

    switch (func_002DAC30()) {
    case 0:
        break;
    case 1:
        g_0045D5FC = 4;
        func_002DB3C0((u32 *)buf);
        func_003BFCF0((u32 *)buf);
        *(u32 *)(st + 4) = 1;
        break;
    case 2:
        g_0045D5FC = 4;
        break;
    }
}

/* 0x002DB8A0, 0x5C bytes, matching. */
void func_002DB8A0(void)
{
    u8 *b = g_00799A70;
    int r = func_003BFDF0();

    if (r == 1) {
        *(u32 *)(b + 4) = func_003C0060();   /* = g_00799A74 */
        g_0045D5F4 = 2;
    } else if (r == 0) {
        g_0045D5F4 = 3;
    }
}

/* 0x002DB900, 0x8C bytes, matching. */
void func_002DB900(void)
{
    u8 buf[208];
    u8 *st = (u8 *)func_003C0070();

    switch (func_002DAC30()) {
    case 0:
        break;
    case 1:
        g_0045D5F4 = 3;
        if (g_0045D5F0 == 7) {
            func_002DB3C0((u32 *)buf);
            func_003BFCF0((u32 *)buf);
            *(u32 *)(st + 4) = 1;
        }
        break;
    case 2:
        g_0045D5F4 = 3;
        break;
    }
}

/* 0x002E5F80, 0xE8 bytes. A scissor packet: XYZ words of the corners (x, y) and (x + w, y + h)
 * in GS units (offset 0x7000 / 0x7900) at depth z. */
void func_002E5F80(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    u8 *p = func_00105E10();
    long long z;

    func_00105EB0(p, param_5);
    z = (long long)param_5 << 32;
    *(unsigned long long *)(p + 0x40) = z | ((long long)(param_2 * 0x10 + 0x7900) << 16 | (long long)(param_1 * 0x10 + 0x7000));
    *(unsigned long long *)(p + 0x48) = z | ((long long)((param_2 + param_4) * 0x10 + 0x7900) << 16 |
                                             (long long)((param_1 + param_3) * 0x10 + 0x7000));
    func_00105F70(p);
}

/* 0x003253F0, 0x108 bytes, matching. Command step: when func_003296F0 is 0x13, fills the command record (+8 / +0xC from func_00325110, +0x10, +0x14) and sends message 9 with four values; next step 2 (else 0xC). */
void func_003253F0(void)
{
    int n;
    u8 list[108];
    int box[4];
    u8 *c;
    int r;

    func_002FC2C0();
    c = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6A8));
    if (func_003296F0() != 0x13) {
        func_00325360(0xC);
        return;
    }
    func_00325110((int *)(c + 8), (int *)(c + 0xC));
    if (func_002F8CB0(*(int *)(c + 0xC)) != 0)
        *(u32 *)(c + 0x10) = func_002F8F20(*(int *)(c + 0xC));
    *(int *)(c + 0x14) = func_0030D150();
    func_0030AFF0(*(int *)(c + 0x14));
    r = func_003251B0(*(int *)(c + 8), *(int *)(c + 0xC), *(int *)(c + 0x14), &n, list);
    func_00324060(*(int *)(c + 8), (int *)list, n);
    box[0] = *(int *)(c + 8);
    box[1] = *(int *)(c + 0xC);
    box[2] = *(int *)(c + 0x14);
    box[3] = r;
    func_0030E390(9, func_00362570(), func_0036B260(), 0, box, 4);
    func_00325360(2);
}

/* Kinds 0x5A-0x62 (with 0x64 and 0x65, the sorted ones). */
static inline int sort_kind(int v)
{
    return v >= 0x5A && v < 0x63;
}

/* 0x00328820, 0x150 bytes, matching. Sorts the five slots (func_00328640 kinds 0x5A-0x62, 0x64, 0x65) by the rank table 0x004479B0: swaps a slot with the first later one of lower rank (func_00328600 with the value of 0x004479E0 by rank) and looks at it again. */
void func_00328820(void)
{
    int i;
    int j;
    int v;
    int rank;
    int ok;

    for (i = 0; i < 5; i++) {
        v = func_00328640(i);
        ok = sort_kind(v) || v == 0x65;
        if (ok || v == 100) {
            rank = g_004479B0[v - 0x5A];
            for (j = i + 1; j < 5; j++) {
                v = func_00328640(j);
                ok = sort_kind(v) || v == 0x65;
                if ((ok || v == 100) && g_004479B0[v - 0x5A] < rank) {
                    func_00328600(g_004479E0[g_004479B0[v - 0x5A]], i);
                    func_00328600(g_004479E0[rank], j);
                    i--;
                    break;
                }
            }
        }
    }
}

/* 0x0032AE60, 0x19C bytes, matching. */
u16 *func_0032AE60(u16 *param_1)
{
    char buf[1040];
    int mode = func_0032EAA0();
    u8 *a = func_0032C050();
    u8 *b = func_0032C9D0();
    char *m;
    int o;
    int ok;

    *(u32 *)(b + 0xC2C4) = 2;
    *(u32 *)(a + 0x4EC8) = 2;
    *(u32 *)(a + 0x4ECC) = 2;
    func_00369880(0);
    func_0023AA10(0);
    switch (mode) {
    case 0:
        m = (char *)func_00390760(0x5C);
        break;
    case 1:
        m = (char *)func_00390760(0x5D);
        break;
    case 2:
        m = (char *)func_00390760(0x5E);
        break;
    case 3:
        *(u32 *)(a + 0x4ECC) = 2;
        func_00329D80(1);
        return param_1 + 0x10;
    case 4:
        *(u32 *)(a + 0x4ECC) = 2;
        func_00329D80(1);
        return param_1 + 0x10;
    default:
        return param_1 + 0x10;
    }
    o = func_0032E8E0(0);
    ok = o >= 0;
    if (ok)
        ok = o < 0x19F;
    if (!ok)
        return param_1 + 0x10;
    func_001204B0(buf, m, PS2_ADDR(func_002F2890(func_0032E8E0(0))));
    func_001AE9F0(1, buf, 1);
    g_0045D6DC = 2;
    func_0032A750(func_002F4080(func_0032E8E0(0)));
    g_0045D6E0 = 0x3C;
    return param_1 + 0x10;               /* (0x20 bytes) */
}

/* 0x00396530, 0x14C bytes, matching. The next set entry after the current one (wrapping). */
void func_00396530(u8 *param_1)
{
    int cur = *(int *)(param_1 + 0x28) + (*(int *)(param_1 + 0x2C) * 5 + *(int *)(param_1 + 0x24) * 0x32);
    int k;
    int r = cur;

    for (k = cur + 1; k < 200; k++) {
        if (!func_003A17A0(k) == 0) {
            r = k;
            break;
        }
    }
    if (r == cur) {
        for (k = 0; k < cur; k++) {
            if (!func_003A17A0(k) == 0) {
                r = k;
                break;
            }
        }
    }
    *(int *)(param_1 + 0x24) = r / 0x32;
    *(int *)(param_1 + 0x28) = r % 5;
    *(int *)(param_1 + 0x2C) = r % 0x32 / 5;
}

/* 0x00396680, 0x14C bytes, matching. The previous set entry before the current one (wrapping). */
void func_00396680(u8 *param_1)
{
    int cur = *(int *)(param_1 + 0x28) + (*(int *)(param_1 + 0x2C) * 5 + *(int *)(param_1 + 0x24) * 0x32);
    int k;
    int r = cur;

    for (k = cur - 1; k >= 0; k--) {
        if (!func_003A17A0(k) == 0) {
            r = k;
            break;
        }
    }
    if (r == cur) {
        for (k = 199; k > cur; k--) {
            if (!func_003A17A0(k) == 0) {
                r = k;
                break;
            }
        }
    }
    *(int *)(param_1 + 0x24) = r / 0x32;
    *(int *)(param_1 + 0x28) = r % 5;
    *(int *)(param_1 + 0x2C) = r % 0x32 / 5;
}

/* 0x0039AC20, 0x130 bytes, matching. Counts, per force (func_0030AB90 of them, func_002FB2A0 of func_0030AFF0), the valid officer numbers in its two rows of three (shorts at 0x007BA8B0 + force * 6 + 0x78 / + 0x10E) into func_003A7BF0, and all of them in 0x007BA8C8. */
static inline int ofc_ok_39A(int i)
{
    return i >= 0 && i < 0x19F;
}

void func_0039AC20(void)
{
    int f;
    int n;
    int j;
    u8 *t;

    *(int *)g_007BA8C8 = 0;
    f = 0;
    if (func_0030AB90() > 0) {
        t = g_007BA8B0;
        do {
            n = 0;
            if (func_002FB2A0(func_0030AFF0(f)) != 0) {
                for (j = 0; j < 3; j++) {
                    if (ofc_ok_39A(*(short *)(t + j * 2 + 0x78))) {
                        n++;
                        (*(int *)g_007BA8C8)++;
                    }
                }
                for (j = 0; j < 3; j++) {
                    if (ofc_ok_39A(*(short *)(t + j * 2 + 0x10E))) {
                        n++;
                        (*(int *)g_007BA8C8)++;
                    }
                }
                func_003A7BF0(f, n);
            }
            t += 6;
            f++;
        } while (f < func_0030AB90());
    }
}

#pragma push
#pragma opt_propagation off
/* 0x0039F040, 0xA4 bytes, matching. */
int func_0039F040(void)
{
    u8 * iVar2;
    int lVar4;
    u32 uVar3;
    int r;

    iVar2 = (u8 *)(func_002FC2C0());
    iVar2 = (u8 *)PS2_PTR(*(int *)(iVar2 + 0x694));
    r = 0;
    if (((SBits8g *)g_007BAC0D)->f0 == 0)
        return 0;
    lVar4 = func_00388DA0();
    if (lVar4 == 1) {
        uVar3 = func_00389090();
        *(u32 *)(iVar2 + 0x214) = 0;
        *(u32 *)(iVar2 + 0x210) = uVar3;
        *(u32 *)(iVar2 + 0x218) = uVar3;
        *(u32 *)(iVar2 + 0x21C) = 0xFFFFFFFF;
        func_0039EF80(1);
        return r;
    }
    if (lVar4 == 0) {
        func_0039EF80(9);
        r = 1;
    }
    return r;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003A48E0, 0x90 bytes, matching. */
void func_003A48E0(void)
{
    int k;

    for (k = 0; k < 0x1C; k++) {
        if (func_003A0A30(k) == 0)
            return;
    }
    k = 0;
    do {
        func_003A1B60(k, 1);
        k++;
    } while (k < 0xE6);
    k = 0x38;
    do {
        func_003A3EC0(k, 1);
        k++;
    } while (k <= 0x8B);
}
#pragma pop

/* 0x003AE8E0, 0x104 bytes, matching. */
void func_003AE8E0(int param_1)
{
    int zb_10[4];
    int zb_30[8];
    int lVar2;
    u32 uVar1;

    if (param_1 == 2) {
        *(u32 *)(g_007BAE74 + 0x4) = 4;
        *(u32 *)(g_007BAE74 + 0x18) = 0;
        uVar1 = *(u32 *)(g_007BAE94 + *(u32 *)(g_007BAE74 + 0x8) * 4);
        *(u32 *)(g_007BAE74 + 0x18) = func_002F7160(uVar1);
        lVar2 = func_003AE840(uVar1);
        if (lVar2 != 0) {
            *(u32 *)(g_007BAE74 + 0x18) = 0;
        }
        (*(u32 *)((u8 *)zb_10 + 0)) = 1;
        (*(u32 *)((u8 *)zb_10 + 4)) = 1;
        (*(u32 *)((u8 *)zb_10 + 0x8)) = 1;
        (*(u32 *)((u8 *)zb_10 + 0xc)) = 1;
        lVar2 = func_003AE790();
        if (lVar2 == 0) {
            (*(u32 *)((u8 *)zb_10 + 0)) = 0;
        }
        lVar2 = func_003AE820();
        if (lVar2 == 0) {
            (*(u32 *)((u8 *)zb_10 + 0x8)) = 0;
        }
        func_003882C0((int *)(((void *)((u8 *)zb_10 + 0))));
        (*(u32 *)((u8 *)zb_30 + 0)) = 0xF0;
        (*(u32 *)((u8 *)zb_30 + 4)) = 0x4E;
        func_003DB220(0xD, ((void *)((u8 *)zb_30 + 0)));
        func_003DB460(0xD, 2);
        func_003F1070(0xC);
    }
    *(u32 *)(g_007BAE74) = param_1;
}

/* 0x003AEAE0, 0x9C bytes, matching. */
int func_003AEAE0(void)
{
    u8 auStack_60[96];
    int zb_80[8];
    u32 uVar1;
    u32 uVar2;

    uVar1 = PS2_ADDR(func_00390760(0xBC));
    uVar2 = PS2_ADDR(func_002F2890(*(u32 *)(g_007BAE94 + *(u32 *)(g_007BAE74 + 0x8) * 4)));
    func_001204B0(auStack_60, PS2_PTR(uVar1), uVar2);
    func_00374EE0(PS2_ADDR(auStack_60));
    (*(u32 *)((u8 *)zb_80 + 0)) = 0x80;
    (*(u32 *)((u8 *)zb_80 + 4)) = 0x40;
    (*(u32 *)((u8 *)zb_80 + 0x8)) = 0x100;
    func_003DB220(0xD, ((void *)((u8 *)zb_80 + 0)));
    func_003DB460(0xD, 1);
    func_003AE8E0(1);
    return 2;
}

/* 0x003AF5B0, 0xB8 bytes, matching. */
int func_003AF5B0(void)
{
    int v = func_00375B90();

    switch (*(u32 *)(g_007BAE74 + 0x4)) {
    case 0:
        if (v == 1)
            *(u32 *)(g_007BAE74) = 2;
        else if (v == 2)
            func_003AE8E0(4);
        else if (v == 3)
            *(u32 *)(g_007BAE74) = 2;
        break;
    case 2:
        if (v == 2)
            func_003AE8E0(4);
        else if (v == 3)
            *(u32 *)(g_007BAE74) = 2;
        break;
    }
    return 2;
}

/* An officer id (0-0x19E). */
static inline int officer_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

/* 0x003EC130, 0xE8 bytes, matching. */
void func_003EC130(int param_1)
{
    u32 list[8];
    int k, n, i, c;
    int *p;

    k = func_002F5CC0(param_1);
    c = 0;
#ifdef SW2E_PC
    n = func_002F7D90(0, PS2_FUNC(0x2F7F80), k, 0, 0, 0);
#else
    n = func_002F7D90(0, func_002F7F80, k, 0, 0, 0);
#endif
    p = (int *)func_002F7B10();
    for (i = 0; i < n; i++) {
        if (officer_ok(*(u32 *)p) && param_1 != *p) {
            list[c] = *(u32 *)p;
            c++;
        }
        p++;
    }
    func_0030A870(1, param_1, k, list, c, 1);
    func_002F4080(param_1);
}
