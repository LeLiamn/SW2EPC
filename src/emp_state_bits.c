/*
 * emp_state_bits.c - Empire game state bits and pairs between 0x003280F0 and 0x0032958C: event
 * flags (100 bits from 0x0068F007), province bits (0x0068F035, 0x0068F039), twelve province
 * pairs (0x0068DDE0), ten (value, kind) records (0x0068DF50) and seen bits (0x0068DE40).
 * Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_STATE_BITS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_0068F007[], g_0068F035[], g_0068F039[];
extern u8 g_00669D60[];                  /* the settings block (0x0068F007 = +0x252A7) */
extern int g_0068DDE0[0xC][2];
extern int g_0068DF50[10][2];
extern u32 g_0068DE40[];

static inline int province_ok(int p)
{
    return p >= 0 && p < func_0030AB90();
}
#define PROVINCE_OK(p) province_ok(p)

/* 0x003280F0, 0xA0 bytes, matching. Sets event flag `k`. */
void func_003280F0(int k, int on)
{
    u8 *b;

    if (k >= 100)
        return;
    b = g_00669D60 + k / 8 + 0x252A7;    /* = &g_0068F007[k / 8] */
    if (on != 0)
        *b |= 1 << k % 8;
    else
        *b &= ~(1 << k % 8);
}

/* 0x00328190, 0x5C bytes, matching. */
u32 func_00328190(int k)
{
    int ok = k < 100;

    if (ok == 0)
        return 0;
    return g_0068F007[k / 8] & 1 << k % 8;
}

/* 0x00328DE0, 0x8C bytes, matching. */
u32 func_00328DE0(int p)
{
    u32 r;

    if (p >= 0) {
        if (p >= func_0030AB90())
            return 0;
        r = g_0068F035[p / 8] & 1 << p % 8;
    } else
        r = 0;
    return r;
}

/* 0x00328FA0, 0x8C bytes, matching. */
u32 func_00328FA0(int p)
{
    u32 r;

    if (p >= 0) {
        if (p >= func_0030AB90())
            return 0;
        r = g_0068F039[p / 8] & 1 << p % 8;
    } else
        r = 0;
    return r;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00329030, 0x58 bytes, matching. Clears the province pairs (0x19: none). */
void func_00329030(void)
{
    int k;

    for (k = 0; k < 0xC; k++) {
        g_0068DDE0[k][0] = 0x19;
        g_0068DDE0[k][1] = 0x19;
    }
}
#pragma pop

/* `f` is a fief, or 0x19 (none) */
static inline int fief_or_none(int f)
{
    return (f >= 0 && f < func_0030AB90()) || f == 0x19;
}

/* 0x00329090, 0xC8 bytes, matching. Sets pair `k`. */
void func_00329090(int k, int a, int b)
{
    u8 *r;

    if (k >= 0xC || !fief_or_none(a) || !fief_or_none(b))
        return;
    r = (u8 *)g_0068DDE0;
    r += k * 8;
    ((int *)r)[0] = a;
    ((int *)r)[1] = b;
}

/* 0x00329160, 0xB8 bytes, matching. Gets it; whether both are provinces. */
int func_00329160(int k, int *a, int *b)
{
    int *r;

    if (k >= 0xC)
        return 0;
    r = g_0068DDE0[0];
    r += k * 2;
    *a = r[0];
    *b = r[1];
    return PROVINCE_OK(*a) && PROVINCE_OK(*b);
}

/* 0x00329220, 0xA4 bytes, matching. The number of pairs in use. */
int func_00329220(void)
{
    int k;

    for (k = 0; k < 0xC; k++) {
        if (!PROVINCE_OK(g_0068DDE0[k][0]) || !PROVINCE_OK(g_0068DDE0[k][1]))
            return k;
    }
    return 0xC;
}

typedef struct { u8 pad[0x170]; int kinds[10][2]; } StBits;
#define KINDS(i, k) (s->kinds[i][k])
/* 0x003292D0, 0x98 bytes, matching. Sets `a`'s kind `v` (a new record when it has none). */
void func_003292D0(int a, int v)
{
    StBits *s;
    int i;

    if (v >= 8)
        return;
    s = (StBits *)g_0068DDE0;
    for (i = 0; i < 10; i++) {
        if (KINDS(i, 0) == a) {
            KINDS(i, 1) = v;
            break;
        }
    }
    if (i == 10) {
        for (i = 0; i < 10; i++) {
            if (KINDS(i, 0) == -1) {
                KINDS(i, 0) = a;
                KINDS(i, 1) = v;
                break;
            }
        }
    }
}


/* 0x003294E0, 0x60 bytes, matching. Marks `k` seen. */
void func_003294E0(int k)
{
    g_0068DE40[k / 32] |= 1 << k % 32;
    func_00329590();
}

/* 0x00329540, 0x4C bytes, matching. */
int func_00329540(int k)
{
    return (1 << k % 32 & g_0068DE40[k / 32]) != 0;
}
