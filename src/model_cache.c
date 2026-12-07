/*
 * model_cache.c - the battle's model file cache (0xB6 entries at 0x0073C484, with "keep" and
 * "wanted" bit sets), the small linear heaps used while loading (0x0045D418, 0x0045D424) and the
 * minimap cell colour table (0x0073DA10). Original file name unknown (parts of 0x0020DF00-
 * 0x0020FFB8).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MODEL_CACHE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern u8 *g_0073C484[0xB6];             /* the model files */
extern u32 g_0073C75C[6], g_0073C774[6];   /* the keep and wanted bits */
extern u8 g_0073C460[];
#ifdef SW2E_PC
extern ps2ptr g_0073C480_a;
#define g_0073C480 ((u8 *)PS2_PTR(g_0073C480_a))
#define g_0073C480_SET(v) (g_0073C480_a = PS2_ADDR(v))
#else
extern u8 *g_0073C480[];
#define g_0073C480 (g_0073C480[0])
#define g_0073C480_a (*(ps2ptr *)&g_0073C480)
#define g_0073C480_SET(v) (g_0073C480 = (v))
#endif
extern int g_0073C790[];
extern int g_0073C78C[];
extern u8 g_0073C798[];
extern u8 g_0073C79F[];
extern u8 g_0073C79E[];
extern u8 g_0073C79A[];
#ifdef SW2E_PC
extern ps2ptr g_0073C7AC_a;
#define g_0073C7AC ((u8 *)PS2_PTR(g_0073C7AC_a))
#define g_0073C7AC_SET(v) (g_0073C7AC_a = PS2_ADDR(v))
#else
extern u8 *g_0073C7AC[];
#define g_0073C7AC (g_0073C7AC[0])
#define g_0073C7AC_a (*(ps2ptr *)&g_0073C7AC)
#define g_0073C7AC_SET(v) (g_0073C7AC = (v))
#endif
extern u8 g_00730570[];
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
extern int g_0045D430, g_0045D434;       /* (small data) */
#ifdef SW2E_PC
extern ps2ptr g_0045D418_a;   /* (small data) the load heap */
#define g_0045D418 ((u8 *)PS2_PTR(g_0045D418_a))
#define g_0045D418_SET(v) (g_0045D418_a = PS2_ADDR(v))
#else
extern u8 *g_0045D418;
#define g_0045D418_a (*(ps2ptr *)&g_0045D418)
#define g_0045D418_SET(v) (g_0045D418 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D41C_a;   /* (small data) the load heap */
#define g_0045D41C ((u8 *)PS2_PTR(g_0045D41C_a))
#define g_0045D41C_SET(v) (g_0045D41C_a = PS2_ADDR(v))
#else
extern u8 *g_0045D41C;
#define g_0045D41C_a (*(ps2ptr *)&g_0045D41C)
#define g_0045D41C_SET(v) (g_0045D41C = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D420_a;   /* (small data) the load heap */
#define g_0045D420 ((u8 *)PS2_PTR(g_0045D420_a))
#define g_0045D420_SET(v) (g_0045D420_a = PS2_ADDR(v))
#else
extern u8 *g_0045D420;
#define g_0045D420_a (*(ps2ptr *)&g_0045D420)
#define g_0045D420_SET(v) (g_0045D420 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D424_a;
#define g_0045D424 ((u8 *)PS2_PTR(g_0045D424_a))
#define g_0045D424_SET(v) (g_0045D424_a = PS2_ADDR(v))
#else
extern u8 *g_0045D424;
#define g_0045D424_a (*(ps2ptr *)&g_0045D424)
#define g_0045D424_SET(v) (g_0045D424 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D428_a;
#define g_0045D428 ((u8 *)PS2_PTR(g_0045D428_a))
#define g_0045D428_SET(v) (g_0045D428_a = PS2_ADDR(v))
#else
extern u8 *g_0045D428;
#define g_0045D428_a (*(ps2ptr *)&g_0045D428)
#define g_0045D428_SET(v) (g_0045D428 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0073DA10_a;
#define g_0073DA10 ((u8 *)PS2_PTR(g_0073DA10_a))
#define g_0073DA10_SET(v) (g_0073DA10_a = PS2_ADDR(v))
#else
extern u8 *g_0073DA10[];
#define g_0073DA10 (g_0073DA10[0])
#define g_0073DA10_a (*(ps2ptr *)&g_0073DA10)
#define g_0073DA10_SET(v) (g_0073DA10 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0073DA14_a;
#define g_0073DA14 ((u8 *)PS2_PTR(g_0073DA14_a))
#define g_0073DA14_SET(v) (g_0073DA14_a = PS2_ADDR(v))
#else
extern u8 *g_0073DA14[];
#define g_0073DA14 (g_0073DA14[0])
#define g_0073DA14_a (*(ps2ptr *)&g_0073DA14)
#define g_0073DA14_SET(v) (g_0073DA14 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0073DA1C_a;
#define g_0073DA1C ((u8 *)PS2_PTR(g_0073DA1C_a))
#define g_0073DA1C_SET(v) (g_0073DA1C_a = PS2_ADDR(v))
#else
extern u8 *g_0073DA1C[];
#define g_0073DA1C (g_0073DA1C[0])
#define g_0073DA1C_a (*(ps2ptr *)&g_0073DA1C)
#define g_0073DA1C_SET(v) (g_0073DA1C = (v))
#endif

#define SP_PKT PS2_GETP(u8 *, 0x70000158)
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)

void func_0020E9D0(int k);
void func_0020ED30(void);
u8 *func_0020EEC0(u8 *p);

/* 0x0020DF00, 0x20 bytes, matching. The two models kept for the whole battle. */
static int func_0020DF00(int k)
{
    return k == 0x1C || k == 0x24;
}

/* 0x0020DF20, 0x4C bytes, matching. */
void func_0020DF20(u32 k, int on, u32 *bits)
{
    u32 b = k & 0x1F;
    u32 *w = bits + (k >> 5);

    if (on != 0)
        *w |= 1 << b;
    else
        *w &= ~(1 << b);
}

/* 0x0020DF70, 0x24 bytes, matching. */
u32 func_0020DF70(u32 k, u32 *bits)
{
    u32 b = k & 0x1F;
    u32 *w = bits + (k >> 5);

    return *w & 1 << b;
}

/* 0x0020DFA0, 0x1C bytes, matching. */
void func_0020DFA0(u32 *bits)
{
    bits[0] = 0;
    bits[1] = 0;
    bits[2] = 0;
    bits[3] = 0;
    bits[4] = 0;
    bits[5] = 0;
}

/* 0x0020DFC0, 0x20 bytes, matching. */
void func_0020DFC0(u32 k, int on)
{
    func_0020DF20(k, on, g_0073C75C);
}

/* 0x0020DFE0, 0x48 bytes, matching. Whether model `k` is loaded and kept. */
u32 func_0020DFE0(int k)
{
    if (!g_0073C484[k])
        return 0;
    return func_0020DF70(k, g_0073C75C);
}

void func_0020EB40(void);

/* 0x0020E030, 0x44 bytes, matching. */
void func_0020E030(void)
{
    func_0020EB40();
    func_0020DFA0(g_0073C75C);
    (*g_0073C78C) = 0xB6;
    g_0045D434 = 0;
    g_0045D430 = 0;
    (*g_0073C790) = 0xB6;
}

/* 0x0020E080, 0x48 bytes, matching. Frees the two battle-long models. */
void func_0020E080(void)
{
    int k;

    for (k = 0; k < 0xB6; k++) {
        if (func_0020DF00(k) != 0)
            func_0020E9D0(k);
    }
}

/* 0x0020E140, 0x2C bytes, matching. */
int func_0020E140(void)
{
    int r = 0;

    if (*g_0073C78C >= 0x28 && *g_0073C78C < 0x45)
        r = 1;
    return r;
}

/* 0x0020E170, 0x2C bytes, matching. */
int func_0020E170(void)
{
    int r = 0;

    if (*g_0073C78C >= 0x45 && *g_0073C78C < 0x62)
        r = 1;
    return r;
}

/* 0x0020E1A0, 0x4C bytes, matching. */
int func_0020E1A0(void)
{
    int r = 0;
    int a = 0;

    if (*g_0073C78C >= 0x62 && *g_0073C78C < 0xB6)
        a = 1;
    if (a != 0 && g_0073C798[0] == 0)
        r = 1;
    return r;
}

/* 0x0020E1F0, 0x34 bytes, matching. */
int func_0020E1F0(void)
{
    int on = func_0020E140() != 0;

    if (!on)
        on = func_0020E170() != 0;
    return on;
}

/* 0x0020E440, 0x34 bytes, matching. */
int func_0020E440(u32 v)
{
    int c = v & 0xFF;
    u16 d = 0;

    if (c < 0x1C)
        d = 0;
    else if (c < 0x40)
        d = 4;
    return c + d;
}

/* 0x0020E480, 0x24 bytes, matching. */
int func_0020E480(void)
{
    return func_0020E440(g_005BA6A0[0x656E]);
}

/* 0x0020E4B0, 0x24 bytes, matching. */
int func_0020E4B0(void)
{
    return func_0020E440(g_005BA6A0[0x659A]);
}

/* 0x0020E4E0, 0x3C bytes, matching. */
void func_0020E4E0(void)
{
    func_00118850(g_0073C460, 0x10A0);
    func_0020E030();
    g_0073C480_SET(g_00730570);
}

/* 0x0020E520, 0x1C bytes, matching. */
void func_0020E520(void)
{
    func_0020E080();
}

void func_0020EA40(void);

/* 0x0020E540, 0x24 bytes, matching. */
void func_0020E540(void)
{
    func_0020EA40();
    func_0020E030();
}

/* 0x0020E570, 0x30 bytes, matching. */
void func_0020E570(void)
{
    (*g_0073C79E) = func_0020E480();
    (*g_0073C79F) = func_0020E4B0();
}

/* 0x0020E5A0, 0x20 bytes, matching. */
void func_0020E5A0(u8 v)
{
    (*g_0073C79A) = v;
    func_0020E570();
}

/* 0x0020E8B0, 0xC bytes, matching. */
u8 *func_0020E8B0(void)
{
    return g_0073C7AC;
}

/* 0x0020E960, 0x70 bytes, matching. Loads the wanted models. */
void func_0020E960(int a, int b)
{
    int k;

    for (k = 0; k < 0xB6; k++) {
        if (func_0020DF70(k, g_0073C774) != 0)
            func_0020E8C0(k, a, b);
    }
}

/* 0x0020E9D0, 0x6C bytes, matching. Frees model `k` unless kept. */
void func_0020E9D0(int k)
{
    if (g_0073C484[k] != 0) {
        if (func_0020DFE0(k) == 0)
            func_00102EC0(g_0073C484[k]);
        g_0073C484[k] = 0;
        func_0020DFC0(k, 0);
    }
}

/* 0x0020EA40, 0x5C bytes, matching. Frees all but the battle-long models. */
void func_0020EA40(void)
{
    int k;

    for (k = 0; k < 0xB6; k++) {
        if (func_0020DF00(k) == 0)
            func_0020E9D0(k);
    }
    if (g_0045D424 != 0)
        func_0020ED30();
}

/* 0x0020EB10, 0x24 bytes, matching. */
void func_0020EB10(u32 k)
{
    func_0020DF20(k, 1, g_0073C774);
}

/* 0x0020EB40, 0x20 bytes, matching. */
void func_0020EB40(void)
{
    func_0020DFA0(g_0073C774);
}

/* 0x0020EB60, 0x44 bytes, matching. */
void func_0020EB60(int k, int a, int on)
{
    if (on != 0)
        func_0020EB10(k);
    func_0020EAA0(k, a);
}

void func_0020EC20(void);
void func_0020EBE0(int n);
void func_0020EC70(void);

/* 0x0020EBB0, 0x30 bytes, matching. (Re)takes the 0x2800-byte load heap. */
void func_0020EBB0(void)
{
    if (g_0045D418 != 0)
        func_0020EC20();
    func_0020EBE0(0x2800);
}

/* 0x0020EBE0, 0x34 bytes, matching. Takes the load heap (`n` bytes). */
void func_0020EBE0(int n)
{
    g_0045D418_SET(func_00102D30(n));
    g_0045D41C_SET(g_0045D418 + n);
    func_0020EC70();
}

/* 0x0020EC20, 0x28 bytes, matching. */
void func_0020EC20(void)
{
    func_00102EC0(g_0045D418);
    g_0045D418_SET(0);
    g_0045D420_SET(0);
    g_0045D41C_SET(0);
}

/* 0x0020EC50, 0x1C bytes, matching. Takes `n` bytes of it (16-aligned). */
u8 *func_0020EC50(int n)
{
    u8 *r = (u8 *)PS2_PTR((((u32)PS2_ADDR(g_0045D420) + 0xF) & 0xFFFFFFF0));

    g_0045D420_SET(r + n);
    return r;
}

/* 0x0020EC70, 0x2C bytes, matching. Empties it. */
void func_0020EC70(void)
{
    func_00118850(g_0045D418, g_0045D41C - g_0045D418);
    g_0045D420_SET(g_0045D418);
}

/* 0x0020ECA0, 0x3C bytes, matching. */
void func_0020ECA0(int n)
{
    g_0045D424_SET(func_00102DB0(0x40, n));
    g_0045D428_SET(g_0045D424 + n);
    func_0020EE50();
}

/* 0x0020F130, 0x54 bytes, matching. */
void func_0020F130(void)
{
    u8 *p = func_001050F0();

    SP_PKT_SET(func_0020EEC0(SP_PKT));
    *(u64 *)(p + 0x10) = 0x3000D;
    *(u64 *)(p + 0x18) = 0x48;
    func_00105390(p);
}

/* 0x0020F190, 0x38 bytes, matching. */
void func_0020F190(void)
{
    u8 *p = func_001050F0();

    *(u64 *)(p + 0x10) = 0x5000D;
    *(u64 *)(p + 0x18) = 0x48;
    func_00105390(p);
}

u8 *func_0020FE60(u8 *base, u32 v);

/* 0x0020FCF0, 0x54 bytes, matching. Sets map cell `q`'s colour. */
#pragma push
#pragma opt_propagation off
void func_0020FCF0(u8 *q, int v)
{
    u8 *b = g_0073DA1C;
    u8 *t = g_0073DA14 + q[0] * 0x20;

    *(int *)func_0020FE60(b, t[q[1]]) = v;
}
#pragma pop

/* 0x0020FE60, 0x4C bytes, matching. The palette slot of index `v` (CSM1 order: 8-15 and 16-23 swapped). */
u8 *func_0020FE60(u8 *base, u32 v)
{
    u32 u = v & 0x1F;

    if (!(u <= 7 || u > 0xF)) {
        v += 8;
    } else {
        if (u > 0xF && u < 0x18)
            v -= 8;
    }
    return base + v * 4;
}

/* 0x0020FEB0, 0x3C bytes, matching. */
void func_0020FEB0(void)
{
    if (g_0073DA10 != 0)
        func_00102EC0(g_0073DA10);
    func_00118850((unsigned char *)(&g_0073DA10_a), 0x10);   /* cleared in any case */
}

/* 0x0020FF60, 0x4C bytes, matching. */
void func_0020FF60(u8 *q)
{
    int v;

    if (func_00190480(q) != 0)
        v = func_0020FD50(PS2_ADDR(q));
    else
        v = 0;
    func_0020FCF0(q, v);
}

/* 0x0020FFB0, 0x8 bytes, matching. */
void func_0020FFB0(u8 *p)
{
}

extern u64 g_0073DA20[];                 /* each screen's minimap (0x290 bytes): 8 bytes first */
extern int g_0073DA28[], g_0073DA2C[];
typedef struct { u64 a; int b, c; } MapHead;   /* a minimap's first 16 bytes */
extern MapHead g_0073DCB0[];             /* the second screen's minimap */
#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;                   /* (small data) the stage map */
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#define g_0045D2F0_SET(v) (g_0045D2F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F0;
#define g_0045D2F0_a (*(ps2ptr *)&g_0045D2F0)
#define g_0045D2F0_SET(v) (g_0045D2F0 = (v))
#endif
extern u8 g_00669D60[];

void func_0020FA70(void);
void func_00213B40(int k, int a);
void func_00214E50(int k);

/* 0x00210E50, 0x80 bytes, matching. The minimap's scale by stage. */
float func_00210E50(void)
{
    switch (func_003623B0()) {
    case 0:
        return 0.74f;
    case 5:
    case 0x16:
    case 0x19:
        return 0.7f;
    }
    return 0.8f;
}

/* 0x00213F40, 0x4C bytes, matching. Builds both screens' minimaps once. */
void func_00213F40(int a)
{
    if (g_0073DA20[0] == 0) {
        func_0020FA70();
        func_00213B40(0, a);
        func_00213B40(1, a);
    }
}

/* 0x00214F40, 0x4C bytes, matching. */
void func_00214F40(void)
{
    if ((*(u32 *)(g_00669D60 + 0x200) & 0x200) == 0) {
        func_00214E50(0);
        if ((*(u32 *)(g_00669D60 + 0x200) & 2) != 0)
            func_00214E50(1);
    }
}

/* 0x00214F90, 0x30 bytes, matching. */
void func_00214F90(void)
{
    g_0073DA20[0] = 0;
    g_0073DA28[0] = 0;
    g_0073DA2C[0] = 0;
    {
        u8 *m = (u8 *)g_0073DCB0;
        *(u64 *)m = 0;
        *(int *)(m + 8) = 0;
        *(int *)(m + 12) = 0;
    }
}

/* 0x00215450, 0xC bytes, matching. */
u8 func_00215450(void)
{
    return g_0045D2F0[0x55];
}

/* 0x00215460, 0x18 bytes, matching. */
u8 *func_00215460(u32 k)
{
    return g_0045D2F0 + (k & 0xFF) * 4 + 0x10;
}

/* 0x00215520, 0x2C bytes, matching. */
void func_00215520(u8 *c, u16 *out)
{
    *out = *(u16 *)(PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (g_0045D2F0 + 0x50)) + c[0] * 0x88)) + 4);
}
