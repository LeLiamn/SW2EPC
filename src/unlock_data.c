/*
 * unlock_data.c - the gallery and encyclopedia unlock data (the 0x8220-byte block func_0019FBF0
 * gives, saved with the system data): officer, province and event records, bit arrays of what was
 * seen, and their updates after a game or a battle (parts of 0x0039FAB0-0x003A4DE0). Original
 * file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002F57F0   /* the original callers here see it this way */
int func_002F57F0(int);
#define SW2E_OWN_PROTO_func_002F5840   /* 0x3A0F60 sees an int result */
int func_002F5840(int);
#define SW2E_OWN_PROTO_func_0035DB20   /* 0x3A3DB0 passes the result on unmasked */
int func_0035DB20(int, int);
#endif
#define SW2E_FILE_UNLOCK_DATA_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00459EB8[];
extern u8 g_00426620[];                  /* "" */

u8 *func_0039FAB0(int a, int b);
u8 *func_0039FB00(int o);
u8 *func_0039FB40(int p);
u8 *func_0039FB80(void);
u8 *func_0039FBB0(int k);
static int func_0039FC30(int k);
static int func_0039FBF0(int k);
void func_003A0220(int k, int on);
void func_00120928(u8 *to, const u8 *from);
void func_0039FF60(int k, int on);

extern u32 g_00428348[0x14];             /* the rank thresholds */
extern int g_0041BFB0[0x10];
static int func_0039FC70(int k);
void func_0039FCA0(int k, int on);
int func_0039FD80(int k);
void func_0039FE00(int k, int on);
int func_0039FEE0(int k);
int func_003A0040(int k);
int func_003A01A0(int k);
int func_003A0280(int k);
int func_003A02F0(int x);
int func_003A0380(int a, int b);
u16 func_003A0440(int a, int b);
int func_003A0500(int a, int b);
void func_003A0560(int k, int v);
int func_003A05B0(int k);
void func_003A05F0(int k, int v);
u32 func_003A0630(int k);
void func_003A0670(int k, int v);
u32 func_003A06B0(int k);
void func_003A06F0(int k, int v);
u32 func_003A0730(int k);
void func_003A0770(int k, int v);
u32 func_003A07B0(int k);
void func_003A07F0(int k, int v);
u32 func_003A0830(int k);
void func_003A0870(int k, int v);
u32 func_003A08B0(int k);
void func_003A08F0(int k, int v);
u32 func_003A0930(int k);
void func_003A0970(int k, int v);
u32 func_003A09B0(int k);
void func_003A09F0(int k, int v);
u32 func_003A0A30(int k);
void func_003A0A70(int k, int v);
u8 func_003A0AB0(int k);
static void func_003A0AF0(u8 *r, int k, int v);
void func_003A0B20(int o, int k, int v);
u32 func_003A0BA0(int o, int k);
static void func_003A0C10(u8 *r, int k, int on);
void func_003A0C50(int o, int k, int on);
int func_003A0CB0(int o, int k);
void func_003A0D10(int k, int v);
u32 func_003A0D50(int k);
void func_003A0D90(int k, int v);
u32 func_003A0DD0(int k);
void func_003A0E10(int k, int v);
u8 func_003A0E50(int k);
void func_003A0E90(int x, int v);
u8 func_003A0EC0(int x);
void func_003A0EF0(int k, int v);
void func_003A0F30(int x, int v);
u8 func_003A0F60(int x);
void func_003A0F90(int k, int j, int v);
u8 func_003A0FF0(int k, int j);
void func_003A1040(int x, int j, int v);
u8 func_003A1070(int x, int j);
void func_003A10A0(int k, int j, int v);
u8 func_003A1100(int k, int j);
void func_003A1150(int x, int j, int v);
u8 func_003A1180(int x, int j);
void func_003A11B0(int k, int v);
u8 func_003A11F0(int k);
void func_003A1230(int x, int v);
u8 func_003A1260(int x);
int func_003A12F0(int k);
void func_003A1350(int k, int v);
u8 func_003A13B0(int k);
int func_003A1510(int k);
void func_003A15A0(int k, int on);
int func_003A17A0(int k);
int func_003A1930(int k);
int func_003A1A80(void);
int func_003A1AC0(void);
int func_003A1B00(void);
int func_003A1B40(void);
int func_003A1C60(int k);
void func_003A1CF0(int k, int on);
int func_003A1DF0(int k);
void func_003A1E80(int k, int on);
void func_003A1F80(int k, int v);
u32 func_003A1FC0(int k);
void func_003A2000(int k, const u8 * s);
u8 *func_003A2050(int k);
void func_003A2090(int k, int v);
u8 func_003A20D0(int k);
void func_003A2110(int k, int v);
u8 func_003A2150(int k);
void func_003A2190(int k, int v);
u8 func_003A21D0(int k);
void func_003A2230(int k, u32 v);
u32 func_003A2290(int k);
void func_003A22E0(int k, int v);
u8 func_003A2320(int k);
void func_003A2360(int k, int v);
u8 func_003A23A0(int k);
void func_003A23E0(int k, int j, int v);
u8 func_003A2450(int k, int j);
void func_003A24C0(int k, int v);
u8 func_003A2500(int k);
void func_003A2540(int k, int v);
u8 func_003A2580(int k);
void func_003A25C0(int k, int v);
u8 func_003A2600(int k);
void func_003A2640(int k, int j, int on);
int func_003A26E0(int k, int j);
void func_003A2750(int k, int v);
u8 func_003A27B0(int k);
int func_003A28B0(int k);
int func_003A2910(int a, int b);
int func_003A2A00(void);
int func_003A2A60(void);
int func_003A2AC0(void);
void func_003A3260(void);
void func_003A3690(void);
void func_003A3710(void);
void func_003A3760(void);
void func_003A3920(int a, int b, int v);
void func_003A3C10(void);
void func_003A3EB0(void);
void func_003A3EC0(int k, int on);
void func_003A47E0(int v);
void func_003A4800(void);
void func_003A4830(void);
void func_003A4860(void);
void func_003A4890(void);
void func_003A4980(void);
void func_003A4BA0(void);
void func_003A4D10(int all);
void func_003A4D70(void);
void func_003A4E50(int o);
void func_003A5290(int o);

/* 0x0039FAB0, 0x4C bytes, matching. */
u8 *func_0039FAB0(int a, int b)
{
    return func_0019FBF0() + (b + a * 2) * 0xC + 0x54;
}

/* 0x0039FB00, 0x38 bytes, matching. Officer `o`'s record (0x48 bytes). */
u8 *func_0039FB00(int o)
{
    return func_0019FBF0() + o * 0x48 + 0x324;
}

/* 0x0039FB40, 0x38 bytes, matching. Province entry `p` (0x14 bytes). */
u8 *func_0039FB40(int p)
{
    return func_0019FBF0() + p * 0x14 + 0x77DC;
}

/* 0x0039FB80, 0x24 bytes, matching. */
u8 *func_0039FB80(void)
{
    return func_0019FBF0() + 0x816E;
}

/* 0x0039FBB0, 0x38 bytes, matching. Save slot record `k` (0x21 bytes). */
u8 *func_0039FBB0(int k)
{
    return func_0019FBF0() + k * 0x21 + 0x8197;
}

/* 0x0039FBF0, 0x34 bytes, matching. Entry -> province (0x74 is province 0x78). */
static int func_0039FBF0(int k)
{
    if (k < 0x74)
        return k;
    if (k == 0x74)
        return 0x78;
    return 0;
}

/* 0x0039FC30, 0x34 bytes, matching. Province -> entry. */
static int func_0039FC30(int k)
{
    if (k < 0x74)
        return k;
    if (k == 0x78)
        return 0x74;
    return 0;
}

/* 0x0039FC70, 0x2C bytes, matching. */
static int func_0039FC70(int k)
{
    if (k < 0x74 || k == 0x78)
        return 1;
    return 0;
}

/* 0x0039FCA0, 0xDC bytes, matching. Sets or clears bit `k` of the array at +0x0. */
void func_0039FCA0(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0xB)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x0 + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x0 + k / 8] &= m;
    }
}

/* 0x0039FD80, 0x80 bytes, matching. */
int func_0039FD80(int k)
{
    if (k < 0 || k >= 0xB)
        return 0;
    return (func_0019FBF0()[0x0 + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x0039FE00, 0xDC bytes, matching. Sets or clears bit `k` of the array at +0x2. */
void func_0039FE00(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0x1E)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x2 + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x2 + k / 8] &= m;
    }
}

/* 0x0039FEE0, 0x80 bytes, matching. */
int func_0039FEE0(int k)
{
    if (k < 0 || k >= 0x1E)
        return 0;
    return (func_0019FBF0()[0x2 + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x0039FF60, 0xDC bytes, matching. Sets or clears bit `k` of the array at +0x6. */
void func_0039FF60(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0x190)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x6 + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x6 + k / 8] &= m;
    }
}

/* 0x003A0040, 0x80 bytes, matching. */
int func_003A0040(int k)
{
    if (k < 0 || k >= 0x190)
        return 0;
    return (func_0019FBF0()[0x6 + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x003A00C0, 0xDC bytes, matching. Sets or clears bit `k` of the array at +0x38. */
void func_003A00C0(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0x64)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x38 + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x38 + k / 8] &= m;
    }
}

/* 0x003A01A0, 0x80 bytes, matching. */
int func_003A01A0(int k)
{
    if (k < 0 || k >= 0x64)
        return 0;
    return (func_0019FBF0()[0x38 + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x003A0220, 0x54 bytes, matching. */
void func_003A0220(int param_1, int param_2)
{
    int v;

    if (param_1 < 0 || param_1 >= 0x75)
        return;
    if (param_2 != 0)
        v = func_0039FBF0(param_1);
    else
        v = 0x7F;
    func_003A0D90(param_1, v);
}

/* 0x003A0280, 0x40 bytes, matching. Whether province entry `k` is unlocked. */
int func_003A0280(int k)
{
    if (k < 0 || k >= 0x75)
        return 0;
    return !(func_003A0DD0(k) == 0x7F);
}

/* 0x003A02C0, 0x24 bytes, matching. */
void func_003A02C0(int x, int on)
{
    func_003A0220(func_0039FC30(x), on);
}

/* 0x003A02F0, 0x24 bytes, matching. */
int func_003A02F0(int x)
{
    return func_003A0280(func_0039FC30(x));
}

/* 0x003A0320, 0x60 bytes, matching. */
void func_003A0320(int a, int b, int v)
{
    if (a < 0 || a >= 0x1E)
        return;
    if (b < 0 || b >= 2)
        return;
    *(int *)(func_0039FAB0(a, b) + 0x4) = v;
}

/* 0x003A0380, 0x54 bytes, matching. */
int func_003A0380(int a, int b)
{
    if (a < 0 || a >= 0x1e)
        return -1;
    if (b < 0 || b >= 2)
        return -1;
    return *(int *)(func_0039FAB0(a, b) + 0x4);
}

/* 0x003A03E0, 0x5C bytes, matching. */
void func_003A03E0(int a, int b, int v)
{
    if (a < 0 || a >= 0x1E)
        return;
    if (b < 0 || b >= 2)
        return;
    *(u16 *)(func_0039FAB0(a, b) + 0x8) = (u16)v;
}

/* 0x003A0440, 0x54 bytes, matching. */
u16 func_003A0440(int a, int b)
{
    if (a < 0 || a >= 0x1e)
        return 0;
    if (b < 0 || b >= 2)
        return 0;
    return *(u16 *)(func_0039FAB0(a, b) + 0x8);
}

/* 0x003A04A0, 0x5C bytes, matching. */
void func_003A04A0(int a, int b, int v)
{
    if (a < 0 || a >= 0x1E)
        return;
    if (b < 0 || b >= 2)
        return;
    *(u16 *)(func_0039FAB0(a, b) + 0xA) = (u16)v;
}

/* 0x003A0500, 0x54 bytes, matching. */
int func_003A0500(int a, int b)
{
    if (a < 0 || a >= 0x1e)
        return 0;
    if (b < 0 || b >= 2)
        return 0;
    return *(u16 *)(func_0039FAB0(a, b) + 0xA);
}

/* 0x003A0560, 0x44 bytes, matching. */
void func_003A0560(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(int *)(func_0039FB00(k) + 0x0) = v;
}

/* 0x003A05B0, 0x38 bytes, matching. */
int func_003A05B0(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(int *)(func_0039FB00(k) + 0x0);
}

/* 0x003A05F0, 0x40 bytes, matching. */
void func_003A05F0(int k, int v)
{
    if (k < 0 || k >= 0x19f)
        return;
    *(u16 *)(func_0039FB00(k) + 0x6) = (u16)v;
}

/* 0x003A0630, 0x38 bytes, matching. */
u32 func_003A0630(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u16 *)(func_0039FB00(k) + 0x6);
}

/* 0x003A0670, 0x40 bytes, matching. */
void func_003A0670(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u16 *)(func_0039FB00(k) + 0x8) = (u16)v;
}

/* 0x003A06B0, 0x38 bytes, matching. */
u32 func_003A06B0(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u16 *)(func_0039FB00(k) + 0x8);
}

/* 0x003A06F0, 0x40 bytes, matching. */
void func_003A06F0(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0xA) = (u8)v;
}

/* 0x003A0730, 0x38 bytes, matching. */
u32 func_003A0730(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0xA);
}

/* 0x003A0770, 0x40 bytes, matching. */
void func_003A0770(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0xB) = (u8)v;
}

/* 0x003A07B0, 0x38 bytes, matching. */
u32 func_003A07B0(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0xB);
}

/* 0x003A07F0, 0x40 bytes, matching. */
void func_003A07F0(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0xC) = (u8)v;
}

/* 0x003A0830, 0x38 bytes, matching. */
u32 func_003A0830(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0xC);
}

/* 0x003A0870, 0x40 bytes, matching. */
void func_003A0870(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0xD) = (u8)v;
}

/* 0x003A08B0, 0x38 bytes, matching. */
u32 func_003A08B0(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0xD);
}

/* 0x003A08F0, 0x40 bytes, matching. */
void func_003A08F0(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0xE) = (u8)v;
}

/* 0x003A0930, 0x38 bytes, matching. */
u32 func_003A0930(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0xE);
}

/* 0x003A0970, 0x40 bytes, matching. */
void func_003A0970(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0xF) = (u8)v;
}

/* 0x003A09B0, 0x38 bytes, matching. */
u32 func_003A09B0(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0xF);
}

/* 0x003A09F0, 0x40 bytes, matching. */
void func_003A09F0(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0x10) = (u8)v;
}

/* 0x003A0A30, 0x38 bytes, matching. */
u32 func_003A0A30(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0x10);
}

/* 0x003A0A70, 0x40 bytes, matching. */
void func_003A0A70(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0x11) = (u8)v;
}

/* 0x003A0AB0, 0x38 bytes, matching. */
u8 func_003A0AB0(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0x11);
}

/* 0x003A0AF0, 0x24 bytes, matching. */
static void func_003A0AF0(u8 *r, int k, int v)
{
    r[k + 0x12] &= 0x80;
    r[k + 0x12] |= v & 0x7F;
}

/* 0x003A0B20, 0x7C bytes, matching. An officer's level `k` (0-4). */
void func_003A0B20(int o, int k, int v)
{
    int n = v;

    if (o < 0 || o >= 0x19F)
        return;
    if (v < 0)
        n = 0;
    else if (v >= 5)
        n = 4;
    func_003A0AF0(func_0039FB00(o), k, n);
}

/* 0x003A0BA0, 0x70 bytes, matching. */
u32 func_003A0BA0(int o, int k)
{
    int v;

    if (o < 0 || o >= 0x19f)
        return 0;
    v = func_0039FB00(o)[k + 0x12] & 0x7F;
    if ((int)v < 0)
        v = 0;
    else if (v >= 5)
        v = 4;
    return v;
}

/* 0x003A0C10, 0x34 bytes, matching. */
static void func_003A0C10(u8 *r, int k, int on)
{
    if (on != 0)
        r[k + 0x12] |= 0x80;
    else
        r[k + 0x12] &= 0x7F;
}

/* 0x003A0C50, 0x5C bytes, matching. */
void func_003A0C50(int o, int k, int on)
{
    if (o < 0 || o >= 0x19F)
        return;
    func_003A0C10(func_0039FB00(o), k, on);
}

/* 0x003A0CB0, 0x54 bytes, matching. */
int func_003A0CB0(int o, int k)
{
    if (o < 0 || o >= 0x19f)
        return 0;
    return (func_0039FB00(o)[k + 0x12] & 0x80) != 0;
}

/* 0x003A0D10, 0x40 bytes, matching. */
void func_003A0D10(int k, int v)
{
    if (k < 0 || k >= 0x19F)
        return;
    *(u8 *)(func_0039FB00(k) + 0x47) = (u8)v;
}

/* 0x003A0D50, 0x38 bytes, matching. */
u32 func_003A0D50(int k)
{
    if (k < 0 || k >= 0x19f)
        return 0;
    return *(u8 *)(func_0039FB00(k) + 0x47);
}

/* 0x003A0D90, 0x40 bytes, matching. */
void func_003A0D90(int k, int v)
{
    if (k < 0 || k >= 0x75)
        return;
    *(u8 *)(func_0039FB40(k) + 0x0) = (u8)v;
}

/* 0x003A0DD0, 0x38 bytes, matching. */
u32 func_003A0DD0(int k)
{
    if (k < 0 || k >= 0x75)
        return 0x7F;
    return *(u8 *)(func_0039FB40(k) + 0x0);
}

/* 0x003A0E10, 0x40 bytes, matching. */
void func_003A0E10(int k, int v)
{
    if (k < 0 || k >= 0x75)
        return;
    *(u8 *)(func_0039FB40(k) + 0x1) = (u8)v;
}

/* 0x003A0E50, 0x38 bytes, matching. */
u8 func_003A0E50(int k)
{
    if (k < 0 || k >= 0x75)
        return 0;
    return *(u8 *)(func_0039FB40(k) + 0x1);
}

/* 0x003A0E90, 0x24 bytes, matching. */
void func_003A0E90(int x, int v)
{
    func_003A0E10(func_0039FC30(x), v);
}

/* 0x003A0EC0, 0x24 bytes, matching. */
u8 func_003A0EC0(int x)
{
    return func_003A0E50(func_0039FC30(x));
}

/* 0x003A0EF0, 0x40 bytes, matching. */
void func_003A0EF0(int k, int v)
{
    if (k < 0 || k >= 0x75)
        return;
    *(u8 *)(func_0039FB40(k) + 0x2) = (u8)v;
}

/* 0x003A0F30, 0x24 bytes, matching. */
void func_003A0F30(int x, int v)
{
    func_003A0EF0(func_0039FC30(x), v);
}

/* 0x003A0F60, 0x28 bytes, matching. */
u8 func_003A0F60(int x)
{
    return func_002F5840(func_002F57F0(x));
}

/* 0x003A0F90, 0x54 bytes, matching. */
void func_003A0F90(int k, int j, int v)
{
    if (k < 0 || k >= 0x75)
        return;
    func_0039FB40(k)[j + 0x3] = (u8)v;
}

/* 0x003A0FF0, 0x4C bytes, matching. */
u8 func_003A0FF0(int k, int j)
{
    if (k < 0 || k >= 0x75)
        return 0;
    return func_0039FB40(k)[j + 0x3];
}

/* 0x003A1040, 0x24 bytes, matching. */
void func_003A1040(int x, int j, int v)
{
    func_003A0F90(func_0039FC30(x), j, v);
}

/* 0x003A1070, 0x24 bytes, matching. */
u8 func_003A1070(int x, int j)
{
    return func_003A0FF0(func_0039FC30(x), j);
}

/* 0x003A10A0, 0x54 bytes, matching. */
void func_003A10A0(int k, int j, int v)
{
    if (k < 0 || k >= 0x75)
        return;
    func_0039FB40(k)[j + 0xB] = (u8)v;
}

/* 0x003A1100, 0x4C bytes, matching. */
u8 func_003A1100(int k, int j)
{
    if (k < 0 || k >= 0x75)
        return 0;
    return func_0039FB40(k)[j + 0xB];
}

/* 0x003A1150, 0x24 bytes, matching. */
void func_003A1150(int x, int j, int v)
{
    func_003A10A0(func_0039FC30(x), j, v);
}

/* 0x003A1180, 0x24 bytes, matching. */
u8 func_003A1180(int x, int j)
{
    return func_003A1100(func_0039FC30(x), j);
}

/* 0x003A11B0, 0x40 bytes, matching. */
void func_003A11B0(int k, int v)
{
    if (k < 0 || k >= 0x75)
        return;
    *(u8 *)(func_0039FB40(k) + 0x13) = (u8)v;
}

/* 0x003A11F0, 0x38 bytes, matching. */
u8 func_003A11F0(int k)
{
    if (k < 0 || k >= 0x75)
        return 0;
    return *(u8 *)(func_0039FB40(k) + 0x13);
}

/* 0x003A1230, 0x24 bytes, matching. */
void func_003A1230(int x, int v)
{
    func_003A11B0(func_0039FC30(x), v);
}

/* 0x003A1260, 0x24 bytes, matching. */
u8 func_003A1260(int x)
{
    return func_003A11F0(func_0039FC30(x));
}

/* 0x003A1290, 0x58 bytes, matching. */
void func_003A1290(int k, int v)
{
    if (k < 0 || k >= 0x1C)
        return;
    func_0019FBF0()[k + 0x8100] = (u8)v;
}

/* 0x003A12F0, 0x54 bytes, matching. */
int func_003A12F0(int k)
{
    if (k < 0 || k >= 0x1c)
        return 0;
    return func_0019FBF0()[k + 0x8100];
}

/* 0x003A1350, 0x58 bytes, matching. */
void func_003A1350(int k, int v)
{
    if (k < 0 || k >= 0x1C)
        return;
    func_0019FBF0()[k + 0x811C] = (u8)v;
}

/* 0x003A13B0, 0x54 bytes, matching. */
u8 func_003A13B0(int k)
{
    if (k < 0 || k >= 0x1c)
        return 0;
    return func_0019FBF0()[k + 0x811C];
}

/* 0x003A1410, 0xF8 bytes, matching. Sets or clears bit `k` of the array at +0x8138. */
void func_003A1410(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0x10)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x8138 + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x8138 + k / 8] &= m;
    }
}

/* 0x003A1510, 0x88 bytes, matching. */
int func_003A1510(int k)
{
    if (k < 0 || k >= 0x10)
        return 0;
    return (func_0019FBF0()[0x8138 + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x003A15A0, 0xF8 bytes, matching. Sets or clears bit `k` of the array at +0x813A. */
void func_003A15A0(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0x10)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x813A + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x813A + k / 8] &= m;
    }
}

/* 0x003A16A0, 0xF8 bytes, matching. Sets or clears bit `k` of the array at +0x813C. */
void func_003A16A0(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0xC8)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x813C + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x813C + k / 8] &= m;
    }
}

/* 0x003A17A0, 0x88 bytes, matching. */
int func_003A17A0(int k)
{
    if (k < 0 || k >= 0xC8)
        return 0;
    return (func_0019FBF0()[0x813C + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x003A1830, 0xF8 bytes, matching. Sets or clears bit `k` of the array at +0x8155. */
void func_003A1830(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0xC8)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x8155 + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x8155 + k / 8] &= m;
    }
}

/* 0x003A1930, 0x88 bytes, matching. */
int func_003A1930(int k)
{
    if (k < 0 || k >= 0xC8)
        return 0;
    return (func_0019FBF0()[0x8155 + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x003A19C0, 0x60 bytes, matching. The four gallery sections' flags. */
void func_003A19C0(int b, int on)
{
    if (on != 0)
        *func_0039FB80() |= 1 << b;
    else
        *func_0039FB80() &= ~(1 << b);
}

/* 0x003A1A20, 0x3C bytes, matching. */
int func_003A1A20(int b)
{
    return (*func_0039FB80() & (u8)(1 << b)) != 0;
}

/* 0x003A1A60, 0x20 bytes, matching. */
void func_003A1A60(int on)
{
    func_003A19C0(0, on);
}

/* 0x003A1A80, 0x1C bytes, matching. */
int func_003A1A80(void)
{
    return func_003A1A20(0);
}

/* 0x003A1AA0, 0x20 bytes, matching. */
void func_003A1AA0(int on)
{
    func_003A19C0(1, on);
}

/* 0x003A1AC0, 0x1C bytes, matching. */
int func_003A1AC0(void)
{
    return func_003A1A20(1);
}

/* 0x003A1AE0, 0x20 bytes, matching. */
void func_003A1AE0(int on)
{
    func_003A19C0(2, on);
}

/* 0x003A1B00, 0x1C bytes, matching. */
int func_003A1B00(void)
{
    return func_003A1A20(2);
}

/* 0x003A1B20, 0x20 bytes, matching. */
void func_003A1B20(int on)
{
    func_003A19C0(3, on);
}

/* 0x003A1B40, 0x1C bytes, matching. */
int func_003A1B40(void)
{
    return func_003A1A20(3);
}

/* 0x003A1B60, 0xF8 bytes, matching. Sets or clears bit `k` of the array at +0x816F. */
void func_003A1B60(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0xE6)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x816F + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x816F + k / 8] &= m;
    }
}

/* 0x003A1C60, 0x88 bytes, matching. */
int func_003A1C60(int k)
{
    if (k < 0 || k >= 0xE6)
        return 0;
    return (func_0019FBF0()[0x816F + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x003A1CF0, 0xF8 bytes, matching. Sets or clears bit `k` of the array at +0x818C. */
void func_003A1CF0(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0x18)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x818C + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x818C + k / 8] &= m;
    }
}

/* 0x003A1DF0, 0x88 bytes, matching. */
int func_003A1DF0(int k)
{
    if (k < 0 || k >= 0x18)
        return 0;
    return (func_0019FBF0()[0x818C + k / 8] & 1 << (k % 8)) != 0;
}

/* 0x003A1E80, 0xF8 bytes, matching. Sets or clears bit `k` of the array at +0x818F. */
void func_003A1E80(int k, int on)
{
    u8 m;

    if (k < 0 || k >= 0x3E)
        return;
    if (on != 0) {
        m = 1 << (k % 8);
        func_0019FBF0()[0x818F + k / 8] |= m;
    } else {
        m = ~(1 << (k % 8));
        func_0019FBF0()[0x818F + k / 8] &= m;
    }
}

/* 0x003A1F80, 0x40 bytes, matching. */
void func_003A1F80(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x0) = (u8)v;
}

/* 0x003A1FC0, 0x38 bytes, matching. */
u32 func_003A1FC0(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x0);
}

/* 0x003A2000, 0x4C bytes, matching. A save slot's name. */
void func_003A2000(int k, const u8 * s)
{
    if (k < 0 || k >= 4)
        return;
    func_00120928(func_0039FBB0(k) + 1, s);
}

/* 0x003A2050, 0x3C bytes, matching. */
u8 *func_003A2050(int k)
{
    if (k < 0 || k >= 4)
        return g_00459EB8;
    return func_0039FBB0(k) + 1;
}

/* 0x003A2090, 0x40 bytes, matching. */
void func_003A2090(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x12) = (u8)v;
}

/* 0x003A20D0, 0x38 bytes, matching. */
u8 func_003A20D0(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x12);
}

/* 0x003A2110, 0x40 bytes, matching. */
void func_003A2110(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x13) = (u8)v;
}

/* 0x003A2150, 0x38 bytes, matching. */
u8 func_003A2150(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x13);
}

/* 0x003A2190, 0x40 bytes, matching. */
void func_003A2190(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x14) = (u8)v;
}

/* 0x003A21D0, 0x38 bytes, matching. */
u8 func_003A21D0(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x14);
}

/* 0x003A2210, 0x20 bytes, matching. */
u8 *func_003A2210(int k)
{
    return func_0039FAB0(k, 0) + 1;
}

/* 0x003A2230, 0x60 bytes, matching. A 24-bit value. */
void func_003A2230(int k, u32 v)
{
    u8 *p;

    if (k < 0 || k >= 4)
        return;
    p = func_003A2210(k);
    p[0] = v;
    p[1] = (int)(v & 0xFF00) >> 8;
    p[2] = (int)(v & 0xFF0000) >> 0x10;
}

/* 0x003A2290, 0x50 bytes, matching. */
u32 func_003A2290(int k)
{
    u8 *p;

    if (k < 0 || k >= 4)
        return 0;
    p = func_003A2210(k);
    {
        u32 v = p[0];

        v |= p[1] << 8;
        return v | p[2] << 0x10;
    }
}

/* 0x003A22E0, 0x40 bytes, matching. */
void func_003A22E0(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x16) = (u8)v;
}

/* 0x003A2320, 0x38 bytes, matching. */
u8 func_003A2320(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x16);
}

/* 0x003A2360, 0x40 bytes, matching. */
void func_003A2360(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x17) = (u8)v;
}

/* 0x003A23A0, 0x38 bytes, matching. */
u8 func_003A23A0(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x17);
}

/* 0x003A23E0, 0x70 bytes, matching. */
void func_003A23E0(int k, int j, int v)
{
    if (k < 0 || k >= 4)
        return;
    if (j < 0 || j >= 5)
        return;
    func_0039FBB0(k)[j + 0x18] = (u8)v;
}

/* 0x003A2450, 0x68 bytes, matching. */
u8 func_003A2450(int k, int j)
{
    if (k < 0 || k >= 4)
        return 0;
    if (j < 0 || j >= 5)
        return 0;
    return func_0039FBB0(k)[j + 0x18];
}

/* 0x003A24C0, 0x40 bytes, matching. */
void func_003A24C0(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x1D) = (u8)v;
}

/* 0x003A2500, 0x38 bytes, matching. */
u8 func_003A2500(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x1D);
}

/* 0x003A2540, 0x40 bytes, matching. */
void func_003A2540(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x1E) = (u8)v;
}

/* 0x003A2580, 0x38 bytes, matching. */
u8 func_003A2580(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x1E);
}

/* 0x003A25C0, 0x40 bytes, matching. */
void func_003A25C0(int k, int v)
{
    if (k < 0 || k >= 0x4)
        return;
    *(u8 *)(func_0039FBB0(k) + 0x1F) = (u8)v;
}

/* 0x003A2600, 0x38 bytes, matching. */
u8 func_003A2600(int k)
{
    if (k < 0 || k >= 0x4)
        return 0;
    return *(u8 *)(func_0039FBB0(k) + 0x1F);
}

/* 0x003A2640, 0x98 bytes, matching. */
void func_003A2640(int k, int j, int on)
{
    if (k < 0 || !(k < 4))
        return;
    if (j < 0 || !(j < 4))
        return;
    if (on != 0)
        func_0039FBB0(k)[0x20] |= 1 << j;
    else
        func_0039FBB0(k)[0x20] &= ~(1 << j);

}

/* 0x003A26E0, 0x70 bytes, matching. */
int func_003A26E0(int k, int j)
{
    if (k < 0 || !(k < 4))
        return 0;
    if (j < 0 || !(j < 4))
        return 0;
    return (1 << j & func_0039FBB0(k)[0x20]) != 0;
}


/* 0x003A2750, 0x58 bytes, matching. */
void func_003A2750(int k, int v)
{
    if (k < 0 || k >= 0x2)
        return;
    func_0019FBF0()[k + 0x821B] = (u8)v;
}

/* 0x003A27B0, 0x54 bytes, matching. */
u8 func_003A27B0(int k)
{
    if (k < 0 || k >= 0x2)
        return 0;
    return func_0019FBF0()[k + 0x821B];
}

/* 0x003A2810, 0x98 bytes, matching. */
void func_003A2810(int k, int on)
{
    if (k < 0 || k >= 1)
        return;
    if (on != 0)
        func_0019FBF0()[0x821D] |= 1 << k;
    else
        func_0019FBF0()[0x821D] &= ~(1 << k);

}

/* 0x003A28B0, 0x60 bytes, matching. */
int func_003A28B0(int k)
{
    if (k < 0 || k > 0)
        return 0;
    return (func_0019FBF0()[0x821D] & (u8)(1 << k)) != 0;
}

/* 0x003A2910, 0x28 bytes, matching. */
int func_003A2910(int a, int b)
{
    return !(func_003A0380(a, b) == -1);
}

/* 0x003A2940, 0xC0 bytes, matching. */
void func_003A2940(int param_1, int param_2)
{
    int iVar4;
    int lVar2;
    u8 * puVar5;
    int uVar1;
    u32 uVar3;

  
  lVar2 = func_0039FC70(param_1);
  if ((lVar2 != 0) && (param_2 != 0)) {
    uVar3 = func_0039FC30(param_1);
    uVar1 = func_003A0DD0(uVar3);
    puVar5 = (u8 *)PS2_PTR(param_2);
    *puVar5 = uVar1;
    uVar1 = func_003A0EC0(param_1);
    puVar5[1] = uVar1;
    iVar4 = 0;
    do {
      puVar5[iVar4 + 2] = func_003A1070(param_1,iVar4);
      puVar5[iVar4 + 10] = func_003A1180(param_1,iVar4);
      iVar4 = iVar4 + 1;
    } while (iVar4 < 8);
    uVar1 = func_003A0F60(param_1);
    puVar5[0x12] = uVar1;
    uVar1 = func_003A1260(param_1);
    puVar5[0x13] = uVar1;
  }
  return;
}

/* 0x003A2A00, 0x58 bytes, matching. How many of the 400 entries are seen. */
int func_003A2A00(void)
{
    int k, n = 0;

    for (k = 0; k < 400; k++) {
        if (func_003A0040(k) != 0)
            n++;
    }
    return n;
}

/* 0x003A2A60, 0x58 bytes, matching. How many province entries are unlocked. */
int func_003A2A60(void)
{
    int k, n = 0;

    for (k = 0; k < 0x75; k++) {
        if (func_003A0280(k) != 0)
            n++;
    }
    return n;
}

/* 0x003A2AC0, 0x58 bytes, matching. */
int func_003A2AC0(void)
{
    int k, n = 0;

    for (k = 0; k < 100; k++) {
        if (func_003A01A0(k) != 0)
            n++;
    }
    return n;
}

/* 0x003A2B20, 0x7C bytes, matching. Clears the 0x1E x 2 records. */
void func_003A2B20(void)
{
    int a, b;

    for (a = 0; a < 0x1E; a++) {
        for (b = 0; b < 2; b++) {
            func_003A0320(a, b, -1);
            func_003A03E0(a, b, 0);
            func_003A04A0(a, b, 0);
        }
    }
}

/* 0x003A2D20, 0x1B0 bytes, matching. */
#pragma push
#pragma opt_loop_invariants off
void func_003A2D20(void)
{
    int k;
    u32 id;
    int j;
    u8 *q;

    for (k = 0; k < 0x75; k++) {
        id = func_0039FBF0(k);
        if (func_002F57F0(id) == 0)
            func_003A0D90(k, id);
        else
            func_003A0D90(k, 0x7F);
        if (func_002F57F0(id) == 3)
            func_003A0E90(id, (g_00426620 + func_002F57A0(id & 0xFF) * 0x13)[0x2559]);
        else
            func_003A0E90(id, 0);
        func_003A0F30(id, (u8)func_002F5840(func_002F57F0(id)));
        for (j = 0; j < 8; j++) {
            if (func_002F57F0(id) == 3) {
                q = g_00426620 + func_002F57A0(id & 0xFF) * 0x13 + j + 0x2558;
                func_003A1040(id, j, q[3]);
                func_003A1150(id, j, q[11]);
            } else {
                func_003A1040(id, j, 10);
                func_003A1150(id, j, 0);
            }
        }
        func_003A1230(id, 0);
    }
}
#pragma pop

/* 0x003A2ED0, 0x34 bytes, matching. */
void func_003A2ED0(void)
{
    func_003A1A60(0);
    func_003A1AA0(0);
    func_003A1AE0(0);
    func_003A1B20(0);
}

/* 0x003A3020, 0x23C bytes, matching. */
void func_003A3020(void)
{
    int iVar2;
    int uVar1;

    iVar2 = 0;
    do {
        func_0039FCA0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0xB);
    func_0039FCA0(0, 1);
    func_0039FCA0(1, 1);
    func_0039FCA0(2, 1);
    func_0039FCA0(3, 1);
    func_0039FCA0(4, 1);
    func_0039FCA0(5, 1);
    func_0039FCA0(6, 1);
    iVar2 = 0;
    do {
        func_0039FE00(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x1E);
    iVar2 = 0;
    do {
        func_0039FE00(iVar2, 1);
        iVar2 = iVar2 + 1;
    } while (iVar2 <= 0x18);
    iVar2 = 0;
    do {
        func_0039FF60(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 400);
    iVar2 = 0;
    do {
        func_003A00C0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 100);
    iVar2 = 0;
    do {
        uVar1 = func_0039FBF0(iVar2);
        func_003A02C0(uVar1, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x75);
    iVar2 = 0;
    do {
        func_003A1290(iVar2, 0);
        func_003A1350(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x1C);
    iVar2 = 0;
    do {
        func_003A1410(iVar2, 0);
        func_003A15A0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    iVar2 = 0;
    do {
        func_003A16A0(iVar2, 0);
        func_003A1830(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 200);
    iVar2 = 0;
    do {
        func_003A1B60(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0xE6);
    iVar2 = 0;
    do {
        func_003A1CF0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x18);
    iVar2 = 0;
    do {
        func_003A1E80(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x3E);
    iVar2 = 0;
    do {
        func_003A2750(iVar2, 4);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 2);
}

/* 0x003A3260, 0x58 bytes, matching. Resets the whole block. */
void func_003A3260(void)
{
    func_00118850(func_0019FBF0(), 0x8220);
    func_003A3020();
    func_003A2B20();
    func_003A2BA0();
    func_003A2D20();
    func_003A2ED0();
    func_003A2F10();
}

/* 0x003A3690, 0x7C bytes, matching. Marks the player force's officers as met. */
void func_003A3690(void)
{
    int f = func_00327D50(), o;

    for (o = 0; o < 0x19F; o++) {
        if ((o < 400 || o >= 0x19f) && f == func_002F4080(o))
            func_0039FF60(o, 1);
    }
}

/* 0x003A3710, 0x50 bytes, matching. */
void func_003A3710(void)
{
    int k;

    for (k = 0; k < 100; k++) {
        if (func_00328190(k) != 0)
            func_003A00C0(k, 1);
    }
}

/* 0x003A3760, 0x64 bytes, matching. */
void func_003A3760(void)
{
    int k;

    for (k = 0; k < 0x75; k++) {
        int p = func_0039FBF0(k);

        if (func_00328C00(p) != 0)
            func_003A02C0(p, 1);
    }
}

/* 0x003A3920, 0x58 bytes, matching. Keeps the best value. */
void func_003A3920(int a, int b, int v)
{
    if (func_003A0500(a, b) < v)
        func_003A04A0(a, b, v);
}

/* 0x003A3C10, 0x5C bytes, matching. */
void func_003A3C10(void)
{
    int f = func_00327D50(), o;

    for (o = 0; o < 0x19F; o++) {
        if (f == func_002F4080(o))
            func_003A3980(o);
    }
}

/* 0x003A3C70, 0x68 bytes, matching. */
void func_003A3C70(void)
{
    int list[16], n = func_0036BA80(list, 0), k;

    for (k = 0; k < n; k++)
        func_003A3980(list[k]);
}

/* 0x003A3CE0, 0xC8 bytes, matching. */
void func_003A3CE0(int param_1)
{
    u8 * puVar2;
    int uVar1;
    int uVar3;
    int iVar5;
    int uVar4;

    uVar3 = func_0039FBF0(param_1);
    puVar2 = (u8 *)func_00328B30(uVar3);
    uVar4 = func_002F57F0(uVar3);
    uVar1 = func_002F5840(uVar4);
    puVar2[0x12] = uVar1;
    func_003A0D90(param_1, *puVar2);
    func_003A0E90(uVar3, puVar2[1]);
    iVar5 = 0;
    do {
        func_003A1040(uVar3, iVar5, puVar2[iVar5 + 2]);
        func_003A1150(uVar3, iVar5, puVar2[iVar5 + 10]);
        iVar5 = iVar5 + 1;
    } while (iVar5 < 8);
    func_003A0F30(uVar3, puVar2[0x12]);
    func_003A11B0(uVar3, ((signed char *)puVar2)[0x13]);
}

/* 0x003A3DB0, 0x7C bytes, matching. */
void func_003A3DB0(void)
{
    int iVar4;
    int lVar1;
    int uVar2;
    int uVar3;

    iVar4 = 0;
    do {
        lVar1 = func_003636F0(iVar4);
        if (lVar1 != 0) {
            uVar2 = func_00363720(iVar4);
            uVar3 = func_002F5730(uVar2);
            uVar2 = func_0035DB20(uVar2, uVar3);
            uVar2 = func_0039FC30(uVar2);
            func_003A3CE0(uVar2);
        }
        iVar4 = iVar4 + 1;
    } while (iVar4 < 2);
}

/* 0x003A3E30, 0x78 bytes, matching. */
void func_003A3E30(void)
{
    int k;

    for (k = 0; k < 0x1C; k++) {
        int c = func_003A12F0(k);
        int v = func_00328A60(k);

        if (c < v)
            func_003A1290(k, v);
        func_003A1350(k, func_00328B00(k));
    }
}

/* 0x003A3EB0, 0x8 bytes, matching. */
void func_003A3EB0(void)
{
}

/* 0x003A3EC0, 0x58 bytes, matching. */
void func_003A3EC0(int k, int on)
{
    if (on != 0 && func_003A17A0(k) == 0)
        func_003A1830(k, on);
    func_003A16A0(k, on);
}

/* 0x003A47E0, 0x20 bytes, matching. */
void func_003A47E0(int v)
{
    if (v != 0)
        func_003A1A60(1);
}

/* 0x003A4800, 0x30 bytes, matching. Section 1 opens with 100 entries seen. */
void func_003A4800(void)
{
    if (func_003A2A00() >= 100)
        func_003A1AA0(1);
}

/* 0x003A4830, 0x30 bytes, matching. */
void func_003A4830(void)
{
    if (func_003A2AC0() >= 0x32)
        func_003A1AE0(1);
}

/* 0x003A4860, 0x30 bytes, matching. */
void func_003A4860(void)
{
    if (func_003A2A60() >= 0x32)
        func_003A1B20(1);
}

/* 0x003A4890, 0x50 bytes, matching. */
void func_003A4890(void)
{
    int k;

    for (k = 0; k < 0xE6; k++) {
        if (func_00329540(k + 0x87) != 0)
            func_003A1B60(k, 1);
    }
}

/* 0x003A4970, 0x8 bytes, matching. */
void func_003A4970(void)
{
}

/* 0x003A4980, 0x8 bytes, matching. */
void func_003A4980(void)
{
}

/* 0x003A4B00, 0x3C bytes, matching. */
void func_003A4B00(void)
{
    int k;

    for (k = 0; k < 4; k++)
        func_003A4990(k);
}

/* 0x003A4B40, 0x58 bytes, matching. */
void func_003A4B40(void)
{
    int p;

    for (p = 0; p < 2; p++) {
        if (func_003636F0(p) != 0)
            func_003A2750(p, func_003294A0(p));
    }
}

/* 0x003A4BA0, 0x1C bytes, matching. */
void func_003A4BA0(void)
{
    func_003A4970();
}

/* 0x003A4D10, 0x60 bytes, matching. Updates after a free-mode battle. */
void func_003A4D10(int all)
{
    func_003A3C70();
    func_003A3E30();
    func_003A48E0();
    func_003A4970();
    if (all != 0) {
        func_003A4B00();
        func_003A4B40();
    }
    func_003A2810(0, 1);
}

/* 0x003A4D70, 0x30 bytes, matching. */
void func_003A4D70(void)
{
    func_003A3E30();
    func_003A4970();
    func_003A2810(0, 1);
}

typedef struct { u8 pad[0x1D28]; u32 t[0x14]; } RankBlock;   /* g_00428348 = g_00426620 + 0x1D28 */

/* 0x003A4E50, 0xA4 bytes, matching. Sets officer `o`'s rank by his merit. */
void func_003A4E50(int o)
{
    u32 v = func_002F34E0(o);
    int k;
    u8 r = 0;

    for (k = 0; k < 0x13; k++) {
        u32 *q = &((RankBlock *)g_00426620)->t[(u8)(k + 1)];
        u8 i = k;

        if (v >= ((RankBlock *)g_00426620)->t[i] && v < *q) {
            r = i;
            break;
        }
    }
    if (k >= 0x13)
        r = 0x13;
    func_002F40F0(o, r);
}




typedef struct { int v[16]; } Int16s;

/* 0x003A4F40, 0xD0 bytes, matching. */
void func_003A4F40(void)
{
    int iVar4;
    u8 * puVar2;
    int uVar1;
    int uVar3;
    int iVar5;

    iVar4 = 0;
    do {
        uVar3 = func_0039FBF0(iVar4);
        puVar2 = (u8 *)func_00328B30(uVar3);
        uVar1 = func_003A0DD0(iVar4);
        *puVar2 = uVar1;
        uVar1 = func_003A0EC0(uVar3);
        puVar2[1] = uVar1;
        for (iVar5 = 0; iVar5 < 8; iVar5++) {
            puVar2[iVar5 + 2] = func_003A1070(uVar3, iVar5);
            puVar2[iVar5 + 10] = func_003A1180(uVar3, iVar5);
        }
        uVar1 = func_003A0F60(uVar3);
        puVar2[0x12] = uVar1;
        uVar1 = func_003A1260(uVar3);
        iVar4 = iVar4 + 1;
        puVar2[0x13] = uVar1;
    } while (iVar4 < 0x75);
}

/* 0x003A5290, 0x90 bytes, matching. Marks the special pages of officer `o`. */
void func_003A5290(int o)
{
    Int16s t = *(Int16s *)g_0041BFB0;
    int k;

    for (k = 0; k <= 0xF; k++) {
        if (o == t.v[k])
            func_003A1410(k, 1);
    }
}

/* 0x003A53A0, 0x30 bytes, matching. Sets an edit entry's motion (0x003A0AF0) and its second value (0x003A0C10). */
void func_003A53A0(u8 *a, int b, int c, int d)
{
    func_003A0AF0(a, b, c);
    func_003A0C10(a, b, d);
}

typedef enum { EDIT_FLAG_0, EDIT_FLAGS = 0x35 } EditFlag;

/* 0x003A53D0, 0xCC bytes, matching. Clears the 0x48-byte record `p` and fills it from entry `k`
 * (0x0039EE80-0x0039EF60), then marks its 0x35 flags (0x003A0C10). */
void func_003A53D0(u8 *p, int k)
{
    EditFlag i;

    func_00118850(p, 0x48);
    *(u32 *)p = 0;
    *(u16 *)(p + 6) = func_0039EE80(k);
    *(u16 *)(p + 8) = func_0039EEA0(k);
    p[0xA] = func_0039EEC0(k);
    p[0xB] = func_0039EEE0(k);
    p[0xC] = func_0039EF00(k);
    p[0xD] = func_0039EF20(k);
    p[0xE] = func_0039EF40(k);
    p[0xF] = func_0039EF60(k);
    p[0x10] = 0;
    p[0x11] = 0;
    for (i = EDIT_FLAG_0; i < EDIT_FLAGS; i++)
        func_003A0C10(p, i, 1);
}
