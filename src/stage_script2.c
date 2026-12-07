/*
 * stage_script2.c - more of the battlefield's scripted objects (parts of 0x002B9D70-0x002BF9DC):
 * four object kinds sharing one set of handlers (their states at 0x007993E0, 0x00799450,
 * 0x00799480 and 0x007994B0), the 32-entry effect slot list (0x00799520), and small helpers.
 * Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00375C20   /* the original call here passes a pointer */
#endif
#define SW2E_FILE_STAGE_SCRIPT2_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))                   /* (scratchpad) the random seed */
extern u8 g_007993E0[], g_00799450[], g_00799480[], g_007994B0[];
extern u8 g_00799520[0x20][0x20];        /* the effect slots */
extern u8 g_007994E0[], g_007993A0[], g_00796040[];
extern float g_007993C8[];
extern float g_007993CC[];
extern float g_007993C4[];
#ifdef SW2E_PC
extern ps2ptr g_0045D5E4_a;                   /* (small data) the free effect slots */
#define g_0045D5E4 ((u8 *)PS2_PTR(g_0045D5E4_a))
#define g_0045D5E4_SET(v) (g_0045D5E4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5E4;
#define g_0045D5E4_a (*(ps2ptr *)&g_0045D5E4)
#define g_0045D5E4_SET(v) (g_0045D5E4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D5D4_a;
#define g_0045D5D4 ((u8 *)PS2_PTR(g_0045D5D4_a))
#define g_0045D5D4_SET(v) (g_0045D5D4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5D4;
#define g_0045D5D4_a (*(ps2ptr *)&g_0045D5D4)
#define g_0045D5D4_SET(v) (g_0045D5D4 = (v))
#endif
extern u32 g_0045D5E0;
extern u8 g_00412290[];
#ifndef SW2E_PC
void func_00375C20(int, int, int, u8 *, int);
#endif
extern int g_00412294[];

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

void func_002BC3B0(float f, u8 *t, u8 *a);  /* (f12 passes through) */

/* 0x002BDFF0, 0x24 bytes, matching. */
void func_002BDFF0(float f, u8 *a)
{
    func_002BC3B0(f, g_007994B0, a);
}

/* 0x002BE020, 0x2C bytes, matching. */
void func_002BE020(const u8 *a, int b)
{
    func_002BC660(g_007994B0, (const void *)a, b);
}

/* 0x002BE050, 0x24 bytes, matching. */
void func_002BE050(u8 *a)
{
    func_002BC680(g_007994B0, (int *)a);
}

/* 0x002BE080, 0x60 bytes, matching. Map object kind handler (apply, called through the kind table with
 * unit `u`): whether 0x002BC770 lets it through, then 0x002BC880. */
int func_002BE080(u8 *u, int b)
{
    if (func_002BC770(u, b, 1, 5) != 0)
        return func_002BC880(PS2_ADDR(g_007994B0), PS2_ADDR(u), b);
    return 0;
}

/* 0x002BE0E0, 0x24 bytes, matching. */
void func_002BE0E0(float f, u8 *a)
{
    func_002BC3B0(f, g_00799480, a);
}

/* 0x002BE110, 0x2C bytes, matching. */
void func_002BE110(const u8 *a, int b)
{
    func_002BC660(g_00799480, (const void *)a, b);
}

/* 0x002BE140, 0x24 bytes, matching. */
void func_002BE140(u8 *a)
{
    func_002BC680(g_00799480, (int *)a);
}

/* 0x002BE170, 0x60 bytes, matching. */
int func_002BE170(u8 *a, int b)
{
    if (func_002BC770(a, b, 2, 6) != 0)
        return func_002BC880(PS2_ADDR(g_00799480), PS2_ADDR(a), b);
    return 0;
}

/* 0x002BE1D0, 0x24 bytes, matching. */
void func_002BE1D0(float f, u8 *a)
{
    func_002BC3B0(f, g_00799450, a);
}

/* 0x002BE200, 0x2C bytes, matching. */
void func_002BE200(const u8 *a, int b)
{
    func_002BC660(g_00799450, (const void *)a, b);
}

/* 0x002BE230, 0x24 bytes, matching. */
void func_002BE230(u8 *a)
{
    func_002BC680(g_00799450, (int *)a);
}

/* 0x002BE260, 0x60 bytes, matching. */
int func_002BE260(u8 *a, int b)
{
    if (func_002BC770(a, b, 4, 7) != 0)
        return func_002BC880(PS2_ADDR(g_00799450), PS2_ADDR(a), b);
    return 0;
}

/* 0x002BEEE0, 0x24 bytes, matching. */
void func_002BEEE0(float f, u8 *a)
{
    func_002BC3B0(f, g_007993E0, a);
}

/* 0x002BEF10, 0x2C bytes, matching. */
void func_002BEF10(const u8 *a, int b)
{
    func_002BC660(g_007993E0, (const void *)a, b);
}

/* 0x002BEF40, 0x24 bytes, matching. */
void func_002BEF40(u8 *a)
{
    func_002BC680(g_007993E0, (int *)a);
}

/* 0x002BEF70, 0x60 bytes, matching. */
int func_002BEF70(u8 *a, int b)
{
    if (func_002BC770(a, b, 11, 9) != 0)
        return func_002BC880(PS2_ADDR(g_007993E0), PS2_ADDR(a), b);
    return 0;
}

/* 0x002B9D70, 0x44 bytes, matching. */
void func_002B9D70(int t)
{
#ifdef SW2E_PC
    func_00375C20(0, t, 0x4A, (int)PS2_ADDR(g_00412290), 7);
#else
    func_00375C20(0, t, 0x4A, g_00412290, 7);
#endif
    func_00376100(g_00412294[0], -1, -1);
}

/* 0x002B9DC0, 0x80 bytes, matching. A random value between `a` and `b`. */
float func_002B9DC0(float a, float b)
{
    u32 r = RANDOM();
    float d = b - a;

    return a + d * (float)r / 65535.0f;
}

/* 0x002BAF70, 0x20 bytes, matching. */
void func_002BAF70(float f, u8 *p)
{
    float *v = (float *)(PS2_LOADP(u8 *, (p + 0x110)) + 0x24);

    *v = *(float *)(p + 0x120) * f + *v + 0.0f;
}

/* 0x002BBD00, 0x8C bytes, matching. Counts the stage units passing `fn`. */
int func_002BBD00(u8 *a, u32 fn, u32 b)
{
    int c = 0;
    u32 k = 0, n = func_00196A10();

    for (; k < n; k++) {
        if (((int (*)(u32, u32))PS2_FUNC(fn))(k, b) != 0)
            c++;
    }
    return c;
}

/* 0x002BBD90, 0x1C bytes, matching. */
void func_002BBD90(int k)
{
    func_0027F160(k, 3);
}

/* 0x002BBE70, 0x40 bytes, matching. Chains the free effect slots. */
void func_002BBE70(void)
{
    u8 *p;
    int n;

#ifdef SW2E_PC
    g_0045D5E4_SET(g_00799520[0]);
    p = g_00799520[0];
#else
    p = g_0045D5E4 = g_00799520[0];
#endif
    n = 0x20;
    while (--n != 0) {
        PS2_STOREP(u8 *, p, p + 0x20);
        p += 0x20;
    }
    PS2_STOREP(u8 *, p, 0);
}

/* 0x002BBF00, 0x34 bytes, matching. Gives slot `k` back. */
void func_002BBF00(u32 k)
{
    if ((k & 0xFF) != 0xFF) {
        u8 *e = g_00799520[k & 0xFF];

        PS2_STOREP(u8 *, e, g_0045D5E4);
        g_0045D5E4_SET(e);
    }
}

/* 0x002BBF40, 0x18 bytes, matching. */
u8 *func_002BBF40(u32 k)
{
    return g_00799520[k & 0xFF];
}

/* 0x002BCBF0, 0x10 bytes, matching. */
int func_002BCBF0(u8 *p, u8 *q)
{
    p[5] = *q;
    return 1;
}

/* 0x002BD730, 0x1C bytes, matching. */
void func_002BD730(u8 *p, u8 *q, u32 v)
{
    ((u8 (*)[0x30])p)[*q][0x11] = v;
}

/* 0x002BD750, 0x1C bytes, matching. */
u8 func_002BD750(u8 *p, u8 *q)
{
    return ((u8 (*)[0x30])p)[*q][0x11];
}

/* 0x002BD820, 0x34 bytes, matching. */
void func_002BD820(const u8 *src, u32 n)
{
    g_0045D5E0 = n >> 5;
    func_00118AC0((unsigned int *)(g_007994E0), (u8 *)src, n);
}

/* 0x002BEFD0, 0x28 bytes, matching. */
void func_002BEFD0(const u8 *src)
{
    func_00118AC0((unsigned int *)(g_007993A0), (u8 *)src, 0x40);
}

/* 0x002BF000, 0x50 bytes, matching. A rise then fall curve. */
float func_002BF000(float f)
{
    if (f < (*g_007993C4) / (*g_007993CC))
        return (*g_007993CC) * f;
    return (*g_007993C4) + 0.0f - (*g_007993C8) * (f - (*g_007993C4) / (*g_007993CC));
}

/* 0x002BF990, 0x4C bytes, matching. Chains the four 0xC60-byte object slots. */
void func_002BF990(void)
{
    u8 *p;

    func_00118850(g_00796040, 0x3180);
#ifdef SW2E_PC
    g_0045D5D4_SET(g_00796040);
    p = g_00796040;
#else
    p = g_0045D5D4 = g_00796040;
#endif
    PS2_STOREP(u8 *, p, p + 0xC60);
    *(int *)(p + 0x2520) = 0;
    PS2_STOREP(u8 *, (p + 0xC60), p + 0x18C0);
    PS2_STOREP(u8 *, (p + 0x18C0), p + 0x2520);
}
