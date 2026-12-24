/*
 * emp_lists.c - Empire screen lists between 0x00390760 and 0x00392568: the officer text table
 * (gp 0x0045D7DC), the officer voice/line list (state at 0x007BA600: mode +0xC, officer +0x94,
 * lines +0x9C/+0xF0, count +0x144, cursor +0x14C/+0x14E; per officer flags at 0x00418D80) and
 * the four sliding list windows (0x007BA7D0-0x007BA830). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_001AE550
int func_001AE550(void *w, short *pos, unsigned char *alpha, int z, float speed);
#define WIN_ANIM(f, w, p, a, z) func_001AE550(w, p, a, z, f)
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#else
#define WIN_ANIM(f, w, p, a, z) func_001AE550(f, w, p, a, z)
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#endif
#define SW2E_FILE_EMP_LISTS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

#ifdef SW2E_PC
extern ps2ptr g_0045D7DC_a;      /* (small data) */
#define g_0045D7DC ((u8 *)PS2_PTR(g_0045D7DC_a))
#define g_0045D7DC_SET(v) (g_0045D7DC_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7DC;
#define g_0045D7DC_a (*(ps2ptr *)&g_0045D7DC)
#define g_0045D7DC_SET(v) (g_0045D7DC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D7E0_a;      /* (small data) */
#define g_0045D7E0 ((u8 *)PS2_PTR(g_0045D7E0_a))
#define g_0045D7E0_SET(v) (g_0045D7E0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7E0;
#define g_0045D7E0_a (*(ps2ptr *)&g_0045D7E0)
#define g_0045D7E0_SET(v) (g_0045D7E0 = (v))
#endif
extern u8 g_007BA600[], g_007BA870[];
extern u8 g_007BA7D0[], g_007BA7F0[], g_007BA810[], g_007BA830[];
extern float g_007BA7D8[], g_007BA7F8[], g_007BA818[], g_007BA838[];
extern u8 g_007BA7DD[], g_007BA7FD[], g_007BA81D[], g_007BA83D[];

/* Flag bytes the original tests as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} SBits8;

#define SBIT(lv, n) (((SBits8 *)&(lv))->f##n)
#ifdef SW2E_PC
extern ps2ptr g_007BA840_a;
#define g_007BA840 ((u8 *)PS2_PTR(g_007BA840_a))
#define g_007BA840_SET(v) (g_007BA840_a = PS2_ADDR(v))
#else
extern u8 *g_007BA840[];
#define g_007BA840 (g_007BA840[0])
#define g_007BA840_a (*(ps2ptr *)&g_007BA840)
#define g_007BA840_SET(v) (g_007BA840 = (v))
#endif
extern u8 g_00418D80[][4];
extern short g_00418B80[][0x2A];
extern int g_0056CCA4[4];
#ifdef SW2E_PC
extern float g_0056CCC0;
#else
extern float g_0056CCC0[];
#define g_0056CCC0 (g_0056CCC0[0])
#endif
#ifdef SW2E_PC
extern float g_0056CCC4;
#else
extern float g_0056CCC4[];
#define g_0056CCC4 (g_0056CCC4[0])
#endif

#define FONT_COLOUR(c) (g_0056CCA4[3] = g_0056CCA4[2] = g_0056CCA4[1] = g_0056CCA4[0] = (c))
#define FONT_SIZE(s) (g_0056CCC0 = (s), g_0056CCC4 = (s))

void func_00391A10(void);

/* 0x00390760, 0x14 bytes, matching. Officer text `k`. */
u8 *func_00390760(int k)
{
#ifdef SW2E_PC
    return PS2_LOADP(u8 *, (g_0045D7DC + 4 + k * 4));     /* a table of 4-byte addresses */
#else
    return ((u8 **)(g_0045D7DC + 4))[k];
#endif
}

/* 0x00390780, 0x2C bytes, matching. */
void func_00390780(void)
{
    if (g_0045D7E0 != 0) {
        func_00102EC0(g_0045D7E0);
        g_0045D7E0_SET(0);
    }
}

/* 0x00391250, 0xC bytes, matching. */
u8 *func_00391250(void)
{
    return g_007BA600;
}

/* 0x00391260, 0x128 bytes, matching. A special officer's portrait (0x7F: none). */
int func_00391260(int k)
{
    if (k == 0x22 || k == 0x2D)
        return 0x68;
    if (k == 0x23 || k == 0x24 || (u32)(k - 0x2B) < 2)
        return 0x6C;
    if (k == 0x25)
        return 0x7F;
    if (k == 0x26)
        return 0x70;
    if (k == 0x27)
        return 0x7D;
    if (k == 0x28)
        return 0x7E;
    if (k == 0x29 || k == 0x2A || k == 0x32)
        return 0x74;
    if (k == 0x2E)
        return 0x79;
    if (k == 0x2F)
        return 0x7A;
    if (k == 0x30)
        return 0x7B;
    if (k == 0x31)
        return 0x7C;
    return 0x7F;
}

/* 0x00391700, 0x130 bytes, matching. Whether officer `o` has line `k`. */
int func_00391700(int o, int k)
{
    func_00391250();
    if (k == 6)
        return SBIT(g_00418D80[o][0], 0);
    if (k == 10)
        return SBIT(g_00418D80[o][0], 1);
    if (k == 0x5A)
        return SBIT(g_00418D80[o][0], 2);
    if (!(k < 0xB) && k < 0xE)
        return k < g_00418D80[o][1] + 0xB;
    if (!(k < 0xE) && k < 0x1A)
        return k < g_00418D80[o][2] * 3 + 0xE;
    return 1;
}

/* 0x00391830, 0xD8 bytes, matching. Line `k`'s index among officer `o`'s lines (-1: none). */
short func_00391830(int o, int k)
{
    short s;

    func_00391250();
    s = -1;
    if (func_00391700(o, k) != 0) {
        s = k;
        if (k > 0xD)
            s -= 3 - g_00418D80[o][1];
        if (k > 0x19)
            s -= 0xC - g_00418D80[o][2] * 3;
    }
    return s;
}

/* 0x00391910, 0x100 bytes, matching. Keeps the lines the officer has. */
void func_00391910(void)
{
    u8 *p = func_00391250();
    short n = *(short *)(p + 0x144);
    int v;
    int j = 0;
    short i;

    for (i = 0; i < n; i++) {
        v = g_00418B80[*(int *)(p + 0xC)][i];

        if (*(int *)(p + 0xC) == 0) {
            *(short *)(p + 0x9C + j * 2) = i;
            *(short *)(p + 0xF0 + j * 2) = i;
            j++;
        } else if (func_00391700(*(int *)(p + 0x94), v) != 0) {
            *(short *)(p + 0x9C + j * 2) = i;
            *(short *)(p + 0xF0 + j * 2) = func_00391830(*(int *)(p + 0x94), v);
            j++;
        }
    }
    *(short *)(p + 0x144) = j;
}

/* 0x00391B10, 0x11C bytes, matching. The portraits of officer kind `k` (up to four). */
void func_00391B10(int k)
{
    int n = 0;
    int i;
    int v;
    u8 *p = func_00391250();

    for (i = 0; i < 4; i++) {

        if (k >= 0x1C && k <= 0x21)
            v = func_003E7EC0(k, func_003E7FA0(k), i);
        else
            v = func_00328C80(k, i);
        if (v != 0x7F && (i < 1 || func_003A02F0(v) != 0)) {
            *(int *)(p + 0x14 + n * 4) = v;
            n++;
        }
    }
    *(int *)(p + 0x28) = n;
    if (k >= 0x22 && k < 0x33) {
        *(int *)(p + 0x14) = func_00391260(k);
        *(int *)(p + 0x28) = 1;
    }
    *(int *)(p + 0x24) = 0;
}

/* 0x00391C30, 0x2C bytes, matching. */
void func_00391C30(void)
{
    u8 *p = func_00391250();

    *(int *)(p + 0xC) = 0;
    *(short *)(p + 0x14C) = 0;
    *(short *)(p + 0x14E) = 0;
    func_00391A10();
}

/* 0x00391C60, 0x1C bytes, matching. */
int func_00391C60(int k)
{
    int ok;

    ok = k >= 0 && k < 0x22;
    return ok;
}

/* 0x00391C80, 0xC bytes, matching. */
u8 *func_00391C80(void)
{
    return g_007BA830;
}

/* 0x00391C90, 0xC bytes, matching. */
u8 *func_00391C90(void)
{
    return g_007BA810;
}

/* 0x00391CA0, 0xC bytes, matching. */
u8 *func_00391CA0(void)
{
    return g_007BA7F0;
}

/* 0x00391CB0, 0xC bytes, matching. */
u8 *func_00391CB0(void)
{
    return g_007BA7D0;
}

/* 0x00391E60, 0x48 bytes, matching. */
void func_00391E60(void)
{
    func_002ED190(0x20);
    SBIT(g_007BA83D[0], 0) = 0;
    g_007BA838[0] = 1.0f;
}

/* 0x00391EB0, 0x48 bytes, matching. */
void func_00391EB0(void)
{
    func_002ED190(0x21);
    SBIT(g_007BA81D[0], 0) = 0;
    g_007BA818[0] = 1.0f;
}

/* 0x00391F00, 0x48 bytes, matching. */
void func_00391F00(void)
{
    func_002ED190(0x2A);
    SBIT(g_007BA7FD[0], 0) = 0;
    g_007BA7F8[0] = 1.0f;
}

/* 0x00391F50, 0x48 bytes, matching. */
void func_00391F50(void)
{
    func_002ED190(0x22);
    SBIT(g_007BA7DD[0], 0) = 0;
    g_007BA7D8[0] = 1.0f;
}

/* 0x00392340, 0x60 bytes, matching. The list's arrows. */
void func_00392340(int on)
{
    if (func_00391250() != 0 && SBIT(g_007BA83D[0], 0) && on != 0)
        func_003BD640(0x1A, 0xAE, 0x40, 0);
}

/* 0x00392440, 0x128 bytes, matching. Draws officer `o`'s name on line `i` (sliding in). */
void func_00392440(int o, int i)
{
    int x = *(short *)g_007BA830 - *(short *)(g_007BA830 + 4) * (i * 2 - (g_007BA840[0x13] - 10)) / 10;
    char *s;

    if (x > 0x10)
        x = 0x10;
    s = func_002F2970(o);
    FONT_COLOUR(6);
    FONT_SIZE(20.0f);
    func_00146B40((const unsigned char *)(s), x + 0x10, i * 0x18 + 0x5E, 0x98, 0x14, 2, 0);
    FONT_SIZE(16.0f);
    FONT_COLOUR(5);
}

/* The four list windows: x (+0), slide (+4), speed (+8), alpha (+0xC), flags (+0xD: bit 0
 * still moving), window animation (+0x10). Line `i` slides in two frames after the one above. */
#define LW_X(b) (*(short *)(b))
#define LW_D(b) (*(short *)((b) + 4))
#define LW_SPEED(b) (*(float *)((b) + 8))
#define LW_FLAGS(b) ((b)[0xD])
#define LW_WIN(b) PS2_LOADP(u8 *, ((b) + 0x10))
#define LW_WIN_SET(b, v) PS2_STOREP(u8 *, ((b) + 0x10), v)

static inline int slide_x(u8 *b, int i)
{
    int x = LW_X(b) - LW_D(b) * (i * 2 - (LW_WIN(b)[0x13] - 10)) / 10;

    return x > 0x10 ? 0x10 : x;
}

/* Steps list window `b` (`last`: the last line's frame count). */
#define LW_STEP(b, w, last, rest) do {                                  \
    int r_;                                                             \
    u8 *w_ = (w);                                                       \
    LW_WIN_SET(b, w_);                                                  \
    r_ = WIN_ANIM(LW_SPEED(b), w_, (short *)(b), (b) + 0xC, 0);    \
    SBIT(LW_FLAGS(b), 0) = r_;                                          \
    if (SBIT(LW_FLAGS(b), 0) != 0) {                                    \
        int t_ = func_002ED160();                                       \
        if (t_ < (last)) {                                              \
            SBIT(LW_FLAGS(b), 0) = 0;                                        \
            LW_WIN(b)[0x13] = t_;                                       \
        } else {                                                        \
            LW_WIN(b)[0x13] = (rest);                                   \
        }                                                               \
    }                                                                   \
} while (0)

void func_00397700(int o, int i);
int func_002ED160(void);
u8 *func_002EE560(void);
u8 *func_002EE570(void);
u8 *func_002EE580(void);
u8 *func_002EE5D0(void);

#pragma push
#pragma opt_propagation off
/* 0x00392570, 0x218 bytes. Draws the officer list (`k`: names or the other column). */
void func_00392570(int k)
{
    u8 *p = func_00391250();
    short n = *(short *)(p + 0x144);
    int m = (short)(*(short *)(p + 0x146) < n ? *(short *)(p + 0x146) : n);
    int h = 0x18;
    int i;

    i = 0;
    if (*(short *)(p + 0x146) > 0) {
        do {
        int o, x = slide_x(g_007BA830, i);

        o = *(int *)(p + (*(short *)(p + 0x14A) + i) * 4 + 0x38);
        if (o != 0x40) {
            func_002C80A0(x, i * h + 0x5C, 0, 0xB8, h, 0x80, 0);
            if (k == 0)
                func_00392440(o, i);
            else
                func_00397700(o, i);
            if (i == *(short *)(p + 0x148))
                func_002C8500(x, i * h + 0x5C, 0, 0xB8, h, 0x80, 1);
        }
        } while (++i < *(short *)(p + 0x146));
    }
    if (SBIT(g_007BA83D[0], 0) && *(short *)(p + 0x146) < n)
        func_001A3460(200, 0x50, 0, 0x10, 0x102, 0x80, n, m, *(short *)(p + 0x14A), 1);
}
#pragma pop

/* 0x00392850, 0x1B4 bytes, matching. Draws the two choices. */
void func_00392850(void)
{
    int *p = (int *)func_00391250(), sel = p[0], i;

    for (i = 0; i < 2; i++) {
        int x = slide_x(g_007BA810, i), y = 0x58 + i * 0x18;

        func_002C80A0(x, y, 0, 0x78, 0x18, 0x80, 0);
        FONT_COLOUR(6);
        FONT_SIZE(20.0f);
        func_00146B40((const unsigned char *)PS2_PTR(func_00372750(i)), x + 0x10, i * 0x18 + 0x5A, 0x58, 0x14, 2, 0);
        FONT_SIZE(16.0f);
        FONT_COLOUR(5);
        if (sel == i)
            func_002C8500(x, y, 0, 0x78, 0x18, 0x80, 1);
    }
}

/* 0x00392AF0, 0x284 bytes, matching. Draws the lines list (nine at most). */
void func_00392AF0(void)
{
    u8 *p = func_00391250();
    int n = *(short *)(p + 0x144), m = 9 < n ? 9 : n, i;

    for (i = 0; i < m; i++) {
        int x = slide_x(g_007BA7D0, i), t;
        int v = *(short *)(p + (*(short *)(p + 0x14E) + i) * 2 + 0x9C);

        func_002C80A0(x, i * 0x18 + 0x7A, 0, 0xE8, 0x18, 0x80, 0);
        t = func_003728D0(*(int *)(p + 0xC), v);
        FONT_COLOUR(6);
        FONT_SIZE(20.0f);
        func_00146B40((const unsigned char *)PS2_PTR(t), x + 0xC, i * 0x18 + 0x7C, 0xD0, 0x14, 2, 0);
        FONT_SIZE(16.0f);
        FONT_COLOUR(5);
        if (i == *(short *)(p + 0x14C))
            func_002C8500(x, *(short *)(p + 0x14C) * 0x18 + 0x7A, 0, 0xE8, 0x18, 0x80, 1);
    }
    if (SBIT(g_007BA7DD[0], 0)) {
        if (n > 9)
            func_001A3460(0xF8, 0x72, 0, 0x10, 0xE8, 0x80, n < 9 ? 9 : n, 9, *(short *)(p + 0x14E), 0);
        func_003BD640(0x28, 0xD0, 0x5C, 0);
    }
}

/* 0x00392D80, 0x12C bytes, matching. The officer list window's frame. */
void func_00392D80(void)
{
    u8 *p = func_00391250();
    int n = (short)(*(short *)(p + 0x146) < *(short *)(p + 0x144) ? *(short *)(p + 0x146)
                                                                   : *(short *)(p + 0x144));
    LW_STEP(g_007BA830, func_002EE560(), (n - 1) * 2 + 10, n * 2 + 10);
    func_00392340(1);
    func_003923A0();
    func_00392570(0);
}

/* 0x00392EB0, 0x140 bytes, matching. The choices window's frame. */
void func_00392EB0(void)
{
    int r;

    LW_STEP(g_007BA810, func_002EE570(), 0xC, 0xE);
    LW_WIN_SET(g_007BA7F0, func_002EE5D0());
    r = WIN_ANIM(LW_SPEED(g_007BA7F0), LW_WIN(g_007BA7F0), (short *)g_007BA7F0,
                      g_007BA7F0 + 0xC, 0);
    SBIT(g_007BA7FD[0], 0) = r;
    func_00392790(0);
    func_00392850();
}

/* 0x00393560, 0x11C bytes, matching. The lines window's frame. */
void func_00393560(void)
{
    u8 *p = func_00391250();
    int n = *(short *)(p + 0x144);

    if (n > 9)
        n = 9;
    LW_STEP(g_007BA7D0, func_002EE580(), (n - 1) * 2 + 10, n * 2 + 10);
    func_00392790(0);
    func_00392A10();
    func_00392AF0();
}

/* ---- The lists screen's set-up and the movie gallery grid (5 x 10 entries per page; state
 * func_00397160: page +0x24, column +0x28, row +0x2C), parts of 0x00395330-0x003964E0. ---- */

typedef unsigned long long u64;

extern char g_00459AE0[], g_00459B08[], g_00459B20[];
#ifdef SW2E_PC
extern short g_007BA850;
#else
extern short g_007BA850[];
#define g_007BA850 (g_007BA850[0])
#endif
#ifdef SW2E_PC
extern short g_007BA852;
#else
extern short g_007BA852[];
#define g_007BA852 (g_007BA852[0])
#endif
#ifdef SW2E_PC
extern u8 g_007BA85C;
#else
extern u8 g_007BA85C[];
#define g_007BA85C (g_007BA85C[0])
#endif
#ifdef SW2E_PC
extern u8 g_007BA85D;
#else
extern u8 g_007BA85D[];
#define g_007BA85D (g_007BA85D[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D0B0_a;                   /* (small data) */
#define g_0045D0B0 ((u8 *)PS2_PTR(g_0045D0B0_a))
#define g_0045D0B0_SET(v) (g_0045D0B0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D0B0;
#define g_0045D0B0_a (*(ps2ptr *)&g_0045D0B0)
#define g_0045D0B0_SET(v) (g_0045D0B0 = (v))
#endif
extern u8 g_0056CCC8[];

#define SP_PKT PS2_GETP(u32 *, 0x70000158)
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)

void func_003914C0(void);
void func_00392FF0(int a);
u8 *func_00397160(void);
u8 *func_002EE530(void);
int func_001204B0(char *buf, const char *fmt, ...);
void func_0011EB80(void *to, const void *from, int n);
int func_0011EAE8(const void *a, const void *b, int n);
void func_00396160(u32 a);

/* 0x00395330, 0xEC bytes, matching. Opens the lists screen. */
void func_00395330(void)
{
    u8 *p = func_00391250();

    func_00118850(p, 0x1CC);
    PS2_STOREP(u8 *, (p + 0x2C), func_001026D0(1, 0x84, 0, 1, 0, 0, g_00459AE0, 0x74D));
    func_003914C0();
    SBIT(g_007BA83D[0], 0) = 0;
    g_007BA838[0] = 1.0f;
    SBIT(g_007BA81D[0], 0) = 0;
    g_007BA818[0] = 1.0f;
    SBIT(g_007BA7FD[0], 0) = 0;
    g_007BA7F8[0] = 1.0f;
    SBIT(g_007BA7DD[0], 0) = 0;
    g_007BA7D8[0] = 1.0f;
}

/* 0x00395420, 0x38 bytes, matching. */
void func_00395420(void)
{
    u8 *p = func_00391250();

    if (PS2_LOADP(u8 *, (p + 0x2C)) != 0) {
        func_00102EC0(PS2_LOADP(u8 *, (p + 0x2C)));
        PS2_STOREP(u8 *, (p + 0x2C), 0);
    }
}

/* 0x00395460, 0xB0 bytes, matching. Draws the lists screen by its step. */
void func_00395460(void)
{
    switch (*(int *)(func_00391250() + 4)) {
    case 0:
        func_00392D80();
        break;
    case 1:
        func_003E8940();
        func_00392EB0();
        break;
    case 3:
    case 2:
        func_00392FF0(0);
        func_003E8940();
        break;
    case 4:
        func_00393560();
        func_003E8940();
        break;
    }
}
/* 0x00395510, 0x88 bytes, matching. */
void func_00395510(void)
{
    switch (*(int *)(func_00391250() + 4)) {
    case 0:
        break;
    case 1:
        func_003E95D0();
        break;
    case 2:
    case 3:
        func_003E95D0();
        break;
    case 4:
        func_003E95D0();
        break;
    }
}
/* 0x003956B0, 0x128 bytes, matching.The selected movie's picture. */
int func_003956B0(void)
{
    int *q = (int *)func_00397160();
    int v = q[0x28 / 4] + (q[0x2C / 4] * 5 + q[0x24 / 4] * 0x32);

    if (v >= 0 && v <= 0x37)
        return v % 0x1C;
    if (v >= 0x38 && v <= 0x8B)
        return v % 0x1C + 0x1C;
    if (v >= 0x8C && v <= 0xA8)
        return (v - 0x8C) % 0x1D + 0x38;
    if (v >= 0xA9 && v <= 0xBF)
        return 0x55;
    if (v == 0xC0)
        return 0x56;
    if (v >= 0xC1 && v <= 0xC6)
        return 0x57;
    return 0x58;
}

/* 0x003957E0, 0x160 bytes, matching. Draws the grid's cells (the cursor's glows). */
void func_003957E0(void)
{
    u8 *q = func_00397160();
    int c, r;

    if (q == 0)
        return;
    for (r = 0; r < 10; r++) {
        for (c = 0; c < 5; c++) {
            u8 a = g_007BA85C;

            func_001ABE40(PS2_LOADP(u8 *, (q + 0x14)), 0, g_007BA850 + c * 0x28, g_007BA852 + r * 0x18, 0,
                          0x28, 0x18, g_007BA85C, 0, 0);
            if (*(int *)(q + 0x28) == c && *(int *)(q + 0x2C) == r) {
                u8 *g = func_002EE530();
                u8 b;

                func_002C5AE0(g);
                b = g[4];
                if (SBIT(g_007BA85D, 0) == 0)
                    b = a;
                func_001ABE40(PS2_LOADP(u8 *, (q + 0x14)), 1, g_007BA850 + c * 0x28, g_007BA852 + r * 0x18,
                              0, 0x28, 0x18, b, 1, 0);
            }
        }
    }
}

/* 0x00395940, 0x178 bytes, matching. Draws the grid's numbers (dim: locked, plain: not seen). */
void func_00395940(void)
{
    u8 *q = func_00397160();
    char buf[4];
    int c;
    int r;

    if (q == 0)
        return;
    for (r = 0; r < 10; r++) {
        for (c = 0; c < 5; c++) {
            int k = c + (r * 5 + *(int *)(q + 0x24) * 0x32), col;
            u32 a;

            func_001204B0(buf, g_00459B08, k + 1);
            a = g_007BA85C;
            if (func_003A17A0(k) == 0) {
                col = 6;
                a = (u8)((a & 0xFF) >> 1);
            } else if (func_003A1930(k) != 0) {
                col = 1;
            } else {
                col = 6;
            }
            g_0056CCC8[0] = a;
            g_0056CCC8[1] = a;
            g_0056CCC8[2] = a;
            g_0056CCC8[3] = a;
            TEXT_AT(12.0f, buf, g_007BA850 + c * 0x28 + 2, g_007BA852 + r * 0x18 + 8, 2, 0,
                          col);
        }
    }
}

/* 0x00395E20, 0x9C bytes, matching. Loads the gallery's files (`k`: only the save copy). */
void func_00395E20(u8 *p, int k)
{
    u8 *q;

    if (k == 0) {
        PS2_STOREP(u8 *, (p + 0x14), func_001026D0(1, 0x86, 0, 1, 0, 0, g_00459B20, 0x118));
        PS2_STOREP(void *, (p + 0xC), func_00102DB0(0x40, 0x24));
    }
    q = func_001026D0(1, 0x83, 0, 0, 0, 0, g_00459B20, 0x11C);
    PS2_STOREP(u8 *, (p + 0x10), q);
    func_0011EB80(q, g_0045D0B0, 4);
}

/* A full screen rectangle with GS ALPHA value `a` and TEST `t`. */
static inline void full_screen(u64 a, u64 t, int k)
{
    u64 *q = (u64 *)(func_00105190());

    q[2] = a;
    q[3] = 0x43;
    q[4] = t;
    q[5] = 0x48;
    q[6] = 0;
    q[7] = 9;
    q[8] = 0x8000008001ULL;
    q[9] = 0x3B;
    if (k == 4) {
#ifndef SW2E_PC
        u32 **c = (u32 **)0x70000158;
        u32 *p = *c;

        p[0] = 0x30000005;
        p[1] = (u32)q;
        *c = p + 2;
        *(*c)++ = 0x13000000;
        *(*c)++ = 0x51000005;
#else
        u32 *p = SP_PKT;

        p[0] = 0x30000005;
        p[1] = (u32)PS2_ADDR(q);
        p[2] = 0x13000000;
        p[3] = 0x51000005;
        SP_PKT_SET(p + 4);
#endif
    } else {
        func_001052E0((unsigned char *)(q), k);
    }
}

/* 0x00395EC0, 0xD4 bytes, matching. */
void func_00395EC0(int k)
{
    full_screen(0x8000000044ULL, 0x5000D, k);
}

/* 0x00395FA0, 0xD4 bytes, matching. */
void func_00395FA0(u32 a, int k)
{
    full_screen(0x8000000049ULL, 0x43001, k);
}

/* 0x00396080, 0xD4 bytes, matching. */
void func_00396080(u32 a, int k)
{
    full_screen(0x8000000042ULL, 0x43001, k);
}

/* 0x003963D0, 0x40 bytes, matching. */
void func_003963D0(void)
{
    u8 *q = func_00397160();

    *(int *)(q + 0x1C) = 0;
    *(int *)(q + 0x20) = 0x32;
    *(int *)(q + 0x24) = 0;
    *(int *)(q + 0x28) = 0;
    *(int *)(q + 0x2C) = 0;
    *(int *)(q + 0x30) = 0;
    *(int *)(q + 0x34) = 5;
}

/* 0x00396410, 0x8 bytes, matching. (Its caller passes the block at 0x007BA870.) */
void func_00396410(u8 *p)
{
    (void)p;
}

/* 0x00396420, 0x5C bytes, matching. Draws the movie being played. */
void func_00396420(u32 *p)
{
    if ((p[0] & 0x10) == 0)
        return;
    func_00395EC0(4);
    func_00396160(p[3]);
    func_00395FA0(p[1], 4);
    func_00396080(p[1], 4);
    func_00143C90();
}

/* 0x00396480, 0xA4 bytes, matching. Waits for the movie file (reloading it when its header is wrong). */
void func_00396480(u32 *p)
{
    if ((p[0] & 0x10) != 0)
        return;
    if (func_00102960(0) == 0)
        return;
    if (func_0011EAE8((u8 *)PS2_PTR(p[4]), g_0045D0B0, 4) != 0) {
        func_00143DA0((void *)PS2_PTR(p[3]), (unsigned char *)PS2_PTR(p[4]), 0x1300);
        p[0] |= 0x10;
        func_001037F0(1);
    } else {
        if (p[4] != 0) {
            func_00102EC0((u8 *)PS2_PTR(p[4]));
            p[4] = 0;
        }
        func_00395E20((u8 *)p, 1);
    }
}

/* ---- The movie gallery's frame, the special officers list (the same windows) and the command
 * menu's checks (parts of 0x00397160-0x00397F3C). ---- */

extern u8 g_007BA870[0x38];              /* the movie gallery */
#ifdef SW2E_PC
extern float g_007BA858;
#else
extern float g_007BA858[];
#define g_007BA858 (g_007BA858[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_007BA860_a;
#define g_007BA860 ((u8 *)PS2_PTR(g_007BA860_a))
#define g_007BA860_SET(v) (g_007BA860_a = PS2_ADDR(v))
#else
extern u8 *g_007BA860[];
#define g_007BA860 (g_007BA860[0])
#define g_007BA860_a (*(ps2ptr *)&g_007BA860)
#define g_007BA860_SET(v) (g_007BA860 = (v))
#endif
extern u8 g_007BA8B0[];                  /* the command menu */
int func_002F7D90(int k, int (*keep)(), int a, int b, int sort, int unused);

int func_001265F0(int a, int b);
u8 *func_002EE540(void);
void func_00395AC0(void);

/* 0x00397160, 0xC bytes, matching. */
u8 *func_00397160(void)
{
    return g_007BA870;
}

/* 0x00397170, 0x38 bytes, matching. */
void func_00397170(void)
{
    u8 *q = func_00397160();

    func_00118850(q, 0x38);
    *(int *)(q + 0x18) = 0;
    func_003963D0();
}

/* 0x003971B0, 0x80 bytes, matching. Opens the gallery (once), then resets the list window's speed and flag. */
void func_003971B0(void)
{
    u8 *q = func_00397160();

    if (*(int *)(q + 0x18) == 0) {
        func_00395E20(g_007BA870, 0);
        func_00102960(0);
        *(int *)(q + 0x18) = 1;
        func_001037F0(0);
    }
    SBIT(g_007BA85D, 0) = 0;
    g_007BA858 = 1.0f;
}
/* 0x00397230, 0x28 bytes, matching. */
void func_00397230(void)
{
    func_00397160();
    func_00396410(g_007BA870);
}

/* 0x00397260, 0xC8 bytes, matching. Closes the gallery (stopping the movie). */
void func_00397260(void)
{
    u32 *q = (u32 *)func_00397160();
    volatile int r;     /* the original keeps the result on the stack, unused */

    if (q[6] == 0)
        return;
    func_00102990();
    func_00102960(1);
    r = func_001265F0(0, 1);
    if ((q[0] & 0x10) != 0) {
        func_00143D60((void *)PS2_PTR(q[3]));
        q[0] &= ~0x10;
    }
    if (q[3] != 0) {
        func_00102EC0((u8 *)PS2_PTR(q[3]));
        q[3] = 0;
    }
    if (q[4] != 0) {
        func_00102EC0((u8 *)PS2_PTR(q[4]));
        q[4] = 0;
    }
    if (q[5] != 0) {
        func_00102EC0((u8 *)PS2_PTR(q[5]));
        q[5] = 0;
    }
    q[6] = 0;
    func_001037F0(1);
}

/* 0x00397330, 0xB0 bytes, matching. Draws the gallery. */
void func_00397330(void)
{
    u8 *q = func_00397160();
    int r;

    if (q == 0)
        return;
    g_007BA860_SET(func_002EE540());
    r = WIN_ANIM(g_007BA858, g_007BA860, &g_007BA850, &g_007BA85C, 0);
    SBIT(g_007BA85D, 0) = r;
    func_00396420((u32 *)q);
    func_003957E0();
    func_00395940();
    func_00395AC0();
    func_00395C90();
}

/* 0x003973E0, 0x48 bytes, matching. The gallery's frame. */
int func_003973E0(void)
{
    u8 *q = func_00397160();

    if (q == 0)
        return 0;
    func_00396480((u32 *)q);
    func_003967D0(PS2_ADDR((u32 *)q));
    return 0;
}

/* 0x00397430, 0x10C bytes, matching. The special officers list window's frame. */
void func_00397430(void)
{
    u8 *p = func_00391250();
    int n = (short)(*(short *)(p + 0x146) < *(short *)(p + 0x144) ? *(short *)(p + 0x146)
                                                                   : *(short *)(p + 0x144));
    u8 *b = func_00391C80();
    LW_STEP(b, func_002EE560(), (n - 1) * 2 + 10, n * 2 + 10);
    func_00392340(0);
    func_00392570(1);
}

/* 0x00397540, 0x11C bytes, matching. */
void func_00397540(void)
{
    u8 *b = func_00391C90(), *c = func_00391CA0();
    int r;

    LW_STEP(b, func_002EE570(), 0xC, 0xE);
    LW_WIN_SET(c, func_002EE5D0());
    r = WIN_ANIM(LW_SPEED(c), LW_WIN(c), (short *)c, c + 0xC, 0);
    SBIT(LW_FLAGS(c), 0) = r;
    func_00392790(1);
    func_00392850();
}

/* 0x00397660, 0x94 bytes, matching. The special officers (0x1C-0x32). */
#pragma push
#pragma opt_unroll_loops on
void func_00397660(void)
{
    int *p = (int *)func_00391250();
    int k;

    for (k = 0; k < 0x17; k++)
        p[k + 0xE] = k + 0x1C;
    *(short *)((u8 *)p + 0x144) = 0x17;
    *(short *)((u8 *)p + 0x146) = 10;
}
#pragma pop

/* 0x00397700, 0x12C bytes, matching. Draws special officer `o`'s name on line `i`. */
void func_00397700(int o, int i)
{
    int x = slide_x(func_00391C80(), i);
    char *s = func_003727B0(o - 0x1C);

    FONT_COLOUR(6);
    FONT_SIZE(20.0f);
    func_00146270((const unsigned char *)(s), x + 0x10, i * 0x18 + 0x5E, 2, 0);
    FONT_SIZE(16.0f);
    FONT_COLOUR(5);
}

/* 0x00397830, 0xB4 bytes, matching. */
void func_00397830(void)
{
    u8 *a = func_00391C80(), *b = func_00391C90(), *c = func_00391CA0(), *d = func_00391CB0();

    func_00397660();
    SBIT(LW_FLAGS(a), 0) = 0;
    LW_SPEED(a) = 1.0f;
    SBIT(LW_FLAGS(b), 0) = 0;
    LW_SPEED(b) = 1.0f;
    SBIT(LW_FLAGS(c), 0) = 0;
    LW_SPEED(c) = 1.0f;
    SBIT(LW_FLAGS(d), 0) = 0;
    LW_SPEED(d) = 1.0f;
}

/* 0x003978F0, 0x8 bytes, matching. */
void func_003978F0(void)
{
}

/* 0x00397900, 0x104 bytes, matching. */
void func_00397900(void)
{
    u8 *p = func_00391250(), *b = func_00391CB0();
    int n = *(short *)(p + 0x144);

    if (n > 9)
        n = 9;
    LW_STEP(b, func_002EE580(), (n - 1) * 2 + 10, n * 2 + 10);
    func_00392790(1);
    func_00392A10();
    func_00392AF0();
}

/* 0x00397A10, 0xB0 bytes, matching. Draws the special officers screen by its step. */
void func_00397A10(void)
{
    switch (*(int *)(func_00391250() + 4)) {
    case 0:
        func_00397430();
        break;
    case 1:
        func_003E8940();
        func_00397540();
        break;
    case 3:
    case 2:
        func_00392FF0(1);
        func_003E8940();
        break;
    case 4:
        func_00397900();
        func_003E8940();
        break;
    }
}
/* 0x00397AC0, 0x1C bytes, matching. */
void func_00397AC0(void)
{
    func_00395510();
}

/* 0x00397AE0, 0x1C bytes, matching. */
int func_00397AE0(float dt)
{
    return func_003955A0(dt);
}

/* 0x00397B00, 0x8 bytes, matching. */
static int func_00397B00(int v)
{
    return v;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00397E00, 0x44 bytes, matching. Makes every command available. */
void func_00397E00(void)
{
    int k;

    for (k = 0; k < 0x15; k++)
        *(int *)(g_007BA8B0 + 0x24 + k * 4) = 1;
}
#pragma pop

/* A force number in range (the original keeps the test result in a register). */
static inline int el_force_ok(int f)
{
    return f >= 0 && f < func_0030AB90();
}

/* Whether `v` is non-zero, as a value. */
static inline int el_is_set(int v)
{
    return !!v;
}

/* 0x00397E50, 0xA8 bytes, matching. Whether the chosen province has a force to act on. */
int func_00397E50(void)
{
    int v = *(int *)g_007BA8B0, r = 0, k;

    if (!el_force_ok(v))
        return 0;
    func_0030BBD0(v, 0);
    for (k = 0; k < 0x19; k++) {
        if (el_is_set(func_0030B2F0(k))) {
            r = 1;
            break;
        }
    }
    func_0030B330();
    return r;
}
/* 0x00397F00, 0x40 bytes, matching. Whether a slot is in use. */
int func_00397F00(void)
{
    int k;

    for (k = 0; k < 6; k++) {
        if (*(short *)(g_007BA8B0 + 0x1A4 + k * 2) != -1)
            return 1;
    }
    return 0;
}

/* The officer arrangement state (g_007BA8B0): +0 the chosen province, +4 the other one, +8 the
 * step, +0xC the window mode, +0x10 the chosen officer, +0x14 the command, +0x18 the player's
 * officers, +0x20 2, +0x24.. the 0x15 commands' availability (0x00397E00), per province (6 bytes
 * each) three officers at +0x78 and three at +0x10E, six free officers at +0x1A4; +0x1B0 /
 * +0x1B4 cleared. */
#define AR32(o) (*(int *)(g_007BA8B0 + (o)))
#define AR16(o) (*(short *)(g_007BA8B0 + (o)))
#define AR_OFFICER(v) ((v) >= 0 && (v) < 0x19F)
#define AR_PROV(p) ((p) >= 0 && (p) < func_0030AB90())

/* `o` is an officer (the test kept as a value). */
static inline int ar_officer_ok(int o)
{
    int ok = o >= 0;

    if (ok)
        ok = o < 0x19F;
    return ok;
}

/* `o` is an officer (the test kept as a value, branch form). */
static inline int ar_officer(int o)
{
    int ok = 0;

    if (o < 0) ;
    else if (o < 0x19F)
        ok = 1;
    return ok;
}

/* `p` is a valid province (the test kept as a value). */
static inline int ar_prov_ok(int p)
{
    int ok = p >= 0;

    if (ok)
        ok = p < func_0030AB90();
    return ok;
}


/* 0x00397B10, 0x2EC bytes, matching. Sets the arrangement's window mode `m`: 1 shows the province(s)
 * (0x0030BBD0, texts 0x00373970 / 0x003737E0 by whether one or two provinces), 4 / 2 / 5 open,
 * close, close and redraw the map window 10, 6 / 8 open / close window 0xD. */
void func_00397B10(int m)
{
    int w[5];
    int b;

    if (m == 1) {
        if (AR32(0x1B4) == 1)
            func_00376100(4, 9, 0x15C);
        if (AR32(8) == 0) {
            func_003A9480(0);
            if (AR32(0) != -1) {
                if (ar_prov_ok(AR32(4))) {
                    func_0030BBD0(AR32(4), 0);
                    func_003737E0(0xB, 8, func_00327C00(), AR32(0));
                } else {
                    func_003737E0(10, 8, func_00327C00(), AR32(0));
                }
            } else if (ar_prov_ok(AR32(4))) {
                func_0030BBD0(AR32(4), 0);
                func_00373970(0xB, 8, func_00327C00());
            } else {
                func_00373970(10, 8, func_00327C00());
            }
        } else if (AR32(8) == 7) {
            func_003A9480(0);
            func_0030BBD0(AR32(0), 0);
            b = AR32(4);
            if (b != -1)
                func_003737E0(0xB, 8, func_00327C00(), b);
            else
                func_00373970(0xB, 8, func_00327C00());
        }
    }
    if (m == 4) {
        func_003A90D0(1);
        w[0] = 8;
        w[1] = 0x50;
        w[2] = 0x1EA;
#ifdef SW2E_PC
        w[3] = 0;
        w[4] = 0;
#endif
        func_003DB220(10, w);
        func_003DB460(10, 1);
    }
    if (m == 2) {
        func_003A90D0(0);
        func_003DB480(10, 2);
    }
    if (m == 5) {
        func_003A90D0(0);
        func_003DB480(10, 2);
        func_003A7FF0(0);
        func_003A7B60();
    }
    if (m == 6) {
        w[0] = 0x80;
        w[1] = 0x40;
        w[2] = 0x100;
#ifdef SW2E_PC
        w[3] = 0;
        w[4] = 0;
#endif
        func_003DB220(0xD, w);
        func_003DB460(0xD, 1);
    }
    if (m == 8)
        func_003DB480(0xD, 2);
    AR32(0xC) = m;
}

/* The arrangement's officer slot `k` (0-2) of province `p`'s list at `o` (+0x78 / +0x10E). */
#define AR_SLOT(p, o, k) AR16((p) * 6 + (o) + (k) * 2)

/* `p` is a valid province (the test as one `&&` expression). */
static inline int ar_prov_ok2(int p)
{
    return p >= 0 && p < func_0030AB90();
}

/* 0x00397F40, 0x6E4 bytes, matching. Which arrangement commands are available (+0x24.., 1 each by
 * 0x00397E00): the chosen officer's and the slots' moves are off for officers 0x002F3F20
 * refuses (with a command 4-6 or 0xB-0xD), empty slots are off once a command is picked
 * without an officer, the province commands are off without a valid province, the swap
 * (+0x40) without a force to act on (0x00397E50), the first (+0x24) while a slot is used
 * (0x00397F00), and the last (+0x74) with more officers than allowed or one that refuses
 * (0x002F3E70). */
void func_00397F40(void)
{
    int k, n;

    func_00397E00();
    if (ar_officer_ok(AR32(0x10)) && func_002F3F20(AR32(0x10)) != 0) {
        AR32(0x34) = 0;
        AR32(0x38) = 0;
        AR32(0x3C) = 0;
        AR32(0x50) = 0;
        AR32(0x54) = 0;
        AR32(0x58) = 0;
    }
    {
        int c = AR32(0x14);

        if ((!(c < 4) && 6 >= c) || (!(c < 0xB) && c < 0xE)) {
            for (k = 0; k < 3; k++) {
                if (ar_prov_ok2(AR32(0))) {
                    int o = *(short *)(g_007BA8B0 + AR32(0) * 6 + k * 2 + 0x78);

                    if (ar_officer(o) && func_002F3F20(o) != 0)
                        *(int *)(g_007BA8B0 + k * 4 + 0x28) = 0;
                }
                if (ar_prov_ok2(AR32(4))) {
                    int o = *(short *)(g_007BA8B0 + AR32(4) * 6 + k * 2 + 0x78);

                    if (ar_officer(o) && func_002F3F20(o) != 0)
                        *(int *)(g_007BA8B0 + k * 4 + 0x44) = 0;
                }
            }
            for (k = 0; k < 6; k++) {
                int o = *(short *)(g_007BA8B0 + k * 2 + 0x1A4);

                if (ar_officer(o) && func_002F3F20(o) != 0)
                    *(int *)(g_007BA8B0 + k * 4 + 0x5C) = 0;
            }
        }
    }
    if (AR32(0x14) != -1 && AR32(0x10) == -1) {
        for (k = 0; k < 3; k++) {
            if (ar_prov_ok2(AR32(0)) && !ar_officer(*(short *)(g_007BA8B0 + AR32(0) * 6 + k * 2 + 0x78)))
                *(int *)(g_007BA8B0 + k * 4 + 0x28) = 0;
            if (ar_prov_ok2(AR32(4)) && !ar_officer(*(short *)(g_007BA8B0 + AR32(4) * 6 + k * 2 + 0x78)))
                *(int *)(g_007BA8B0 + k * 4 + 0x44) = 0;
        }
        for (k = 0; k < 3; k++) {
            if (ar_prov_ok2(AR32(0)) && !ar_officer(*(short *)(g_007BA8B0 + AR32(0) * 6 + k * 2 + 0x10E)))
                *(int *)(g_007BA8B0 + k * 4 + 0x34) = 0;
            if (ar_prov_ok2(AR32(4)) && !ar_officer(*(short *)(g_007BA8B0 + AR32(4) * 6 + k * 2 + 0x10E)))
                *(int *)(g_007BA8B0 + k * 4 + 0x50) = 0;
        }
        for (k = 0; k < 6; k++) {
            if (!ar_officer(*(short *)(g_007BA8B0 + k * 2 + 0x1A4)))
                *(int *)(g_007BA8B0 + k * 4 + 0x5C) = 0;
        }
    }
    if (!ar_prov_ok2(AR32(0))) {
        AR32(0x28) = 0;
        AR32(0x2C) = 0;
        AR32(0x30) = 0;
        AR32(0x34) = 0;
        AR32(0x38) = 0;
        AR32(0x3C) = 0;
        AR32(0x40) = 0;
    }
    if (!ar_prov_ok2(AR32(4))) {
        AR32(0x44) = 0;
        AR32(0x48) = 0;
        AR32(0x4C) = 0;
        AR32(0x50) = 0;
        AR32(0x54) = 0;
        AR32(0x58) = 0;
    }
    if (AR32(0x14) != -1) {
        AR32(0x24) = 0;
        AR32(0x40) = 0;
    }
    if (func_00397E50() == 0)
        AR32(0x40) = 0;
    if (func_00397F00() != 0)
        AR32(0x24) = 0;
    if (AR32(0x14) != -1)
        AR32(0x74) = 0;
    n = AR32(0x18);
    if ((int)func_00327E50() < n)
        AR32(0x74) = 0;
    for (k = 0; k < 6; k++) {
        int o = *(short *)(g_007BA8B0 + k * 2 + 0x1A4);

        if (ar_officer(o) && func_002F3E70(o) != 0)
            AR32(0x74) = 0;
    }
}

/* The arrangement's officer lists (province p's at +0x78 and +0x10E, three each; the six free
 * officers at +0x1A4), reached by the game as their own symbols. */
#ifdef SW2E_PC
#define AR_SLOT78(p, i) AR16(0x78 + (p) * 6 + (i) * 2)
#define AR_SLOT10E(p, i) AR16(0x10E + (p) * 6 + (i) * 2)
#define AR_FREE(i) AR16(0x1A4 + (i) * 2)
#else
extern short g_007BA928[][3];
extern short g_007BA9BE[][3];
extern short g_007BAA54[];
#define AR_SLOT78(p, i) (g_007BA928[p][i])
#define AR_SLOT10E(p, i) (g_007BA9BE[p][i])
#define AR_FREE(i) (g_007BAA54[i])
#endif

/* The officer of the arrangement slot picked by AR32(o) (commands 1-3 / 4-6: the chosen
 * province's two lists, 8-10 / 0xB-0xD: the other province's, 0xE-0x13: the free officers), -1
 * if none. The game re-reads the selector for the index. */
static inline int ar_slot_officer(int o)
{
    int c = AR32(o), r = -1;

    if (c > 0 && c < 4) {
        if (ar_prov_ok2(AR32(0)))
            r = AR_SLOT78(AR32(0), AR32(o) - 1);
    } else if (!(c < 8) && c < 0xB) {
        if (ar_prov_ok2(AR32(4)))
            r = AR_SLOT78(AR32(4), AR32(o) - 8);
    } else if (!(c < 4) && c < 7) {
        if (ar_prov_ok2(AR32(0)))
            r = AR_SLOT10E(AR32(0), AR32(o) - 4);
    } else if (!(c < 0xB) && c < 0xE) {
        if (ar_prov_ok2(AR32(4)))
            r = AR_SLOT10E(AR32(4), AR32(o) - 0xB);
    } else if (!(c < 0xE) && c < 0x14) {
        r = AR_FREE(c - 0xE);
    }
    return r;
}

/* 0x0039A160, 0x248 bytes, matching. The officer of the picked command's slot (+0x14). */
int func_0039A160(void)
{
    return ar_slot_officer(0x14);
}

/* 0x0039A3B0, 0x188 bytes, matching. The province of the picked command's slot: the chosen or
 * the other province (when valid), -1 for the free officers, -2 for none. */
int func_0039A3B0(void)
{
    int c = AR32(0x14), r = -2;

    if (c > 0 && c < 4) {
        if (ar_prov_ok2(AR32(0)))
            r = AR32(0);
    } else if (!(c < 8) && c < 0xB) {
        if (ar_prov_ok2(AR32(4)))
            r = AR32(4);
    } else if (!(c < 4) && c < 7) {
        if (ar_prov_ok2(AR32(0)))
            r = AR32(0);
    } else if (!(c < 0xB) && c < 0xE) {
        if (ar_prov_ok2(AR32(4)))
            r = AR32(4);
    } else if (!(c < 0xE) && c < 0x14) {
        r = -1;
    }
    return r;
}

/* 0x0039A630, 0x248 bytes, matching. The officer of the current step's slot (+0x8). */
int func_0039A630(void)
{
    return ar_slot_officer(8);
}

/* 0x003986A0, 0x3C bytes, matching. Whether `v` is in `list`. (Moved here from emp_menus.c: only
 * called by func_003986E0, which keeps a3 across it.) */
static int func_003986A0(int v, int *list, int n)
{
    int k;

    for (k = 0; k < n; k++) {
        if (v == list[k])
            return 1;
    }
    return 0;
}

/* 0x003986E0, 0x394 bytes, matching. Starts the officer arrangement for province `a` (and `b`): the
 * provinces' officers by lists 0x002F80C0 and 0x002F8110 (three each; officers in `l` (n) are
 * sent away instead: 0x002F3CF0 4, province 0x19), the player's count (+0x18), the free
 * officers `l` (+0x1A4, six), window mode 0 when `a` is valid, the commands, the map. Matches
 * once func_003986A0 is a static helper of this file (the caller keeps a3 across it). */
void func_003986E0(int a, int b, void *l, int n)
{
    int p, k, cnt, pv, ok;
    u32 *o;
    u8 *row;

    AR32(0) = -1;
    AR32(4) = -1;
    AR32(8) = 0;
    AR32(0x10) = -1;
    AR32(0x14) = -1;
    AR32(0x18) = 0;
    AR32(0x1C) = 0;
    AR32(0x20) = 2;
    AR32(0x1B4) = 0;
    AR32(0x1B0) = 0;
    for (p = 0; p < func_0030AB90(); p++) {
        row = g_007BA8B0 + p * 6;
        cnt = func_002F7D90(0, func_002F80C0, p, -1, 1, 0);
        o = func_002F7B10();
        for (k = 0; k < 3; k++) {
            *(short *)(row + k * 2 + 0x78) = -1;
            if (k < cnt) {
                if (func_003986A0(*o, (int *)l, n) != 0) {
                    func_002F3CF0(*o, 4);
                    func_002F5BE0(*o, 0x19);
                    cnt--;
                    k--;
                    o++;
                } else {
                    *(short *)(row + k * 2 + 0x78) = *o;
                    o++;
                }
            }
        }
        pv = func_0030AFF0(p);
        if (func_002FB2A0(pv) != 0)
            AR32(0x18) += cnt;
        cnt = func_002F7D90(0, func_002F8110, p, -1, 1, 0);
        o = func_002F7B10();
        for (k = 0; k < 3; k++) {
            *(short *)(row + k * 2 + 0x10E) = -1;
            if (k < cnt) {
                if (func_003986A0(*o, (int *)l, n) != 0) {
                    func_002F3CF0(*o, 4);
                    func_002F5BE0(*o, 0x19);
                    cnt--;
                    k--;
                    o++;
                } else {
                    *(short *)(row + k * 2 + 0x10E) = *o;
                    o++;
                }
            }
        }
        if (func_002FB2A0(pv) != 0)
            AR32(0x18) += cnt;
    }
    for (k = 0; k < 6; k++) {
        *(short *)(g_007BA8B0 + k * 2 + 0x1A4) = -1;
        if (k < n) {
            *(short *)(g_007BA8B0 + k * 2 + 0x1A4) = *(int *)l;
            l = (int *)l + 1;
        }
    }
    ok = 0;
    if (a < 0) ;
    else if (a < func_0030AB90())
        ok = 1;
    if (ok) {
        AR32(0) = a;
        ok = 0;
        if (b < 0) ;
        else if (b < func_0030AB90())
            ok = 1;
        if (ok && a != b)
            AR32(4) = b;
        func_00397B10(0);
    }
    func_00397F40();
    if (AR32(0) >= 0)
        func_0030AB90();
    func_003A7B60();
    func_003A7FF0(1);
}

extern const int g_00459B40[][2], g_00459B60[][2];     /* the title plates' and the places' x, y */
extern int g_007BA8C4[], g_007BA8D4[];           /* the arrangement's +0x14 and +0x24 */
extern const char g_00459D60[];                  /* "%d" */
extern unsigned long long g_0068F0F8[];
extern u8 g_00799A20[];

/* 0x00398AA0, 0x124 bytes, matching. Draws the plate of officer `o` at place `k` (dimmed when not available, lit
 * when it is the selected entry or the officer has moved). */
void func_00398AA0(int x, int y, int k, int o)
{
    int f = 0x5B;
    int a = 0x80;

    if (g_007BA8D4[k] == 0)
        a = 0x40;
    if (ar_officer(o) && func_002F3F20(o) != 0)
        f = 0x5A;
    if (g_007BA8C4[0] != -1 && g_007BA8C4[0] == k)
        f = 0x5C;
    func_001ABE40(func_0030D7D0(), f, x + g_00459B60[k][0], func_00397B00(y + g_00459B60[k][1]), 0, 0x98, 0x14, a,
                  1, 0);
}

/* 0x00398BD0, 0xC0 bytes, matching. Draws entry `k`'s plate (dimmed when not available). */
void func_00398BD0(int x, int y, int k)
{
    int a = 0x80;

    if (g_007BA8D4[k] == 0)
        a = 0x40;
    func_001ABE40(func_0030D7D0(), 0x5D, x + g_00459B60[k][0], func_00397B00(y + g_00459B60[k][1]), 0, 0x98, 0x14, a,
                  1, 0);
}

/* 0x00398C90, 0xD0 bytes, matching. Draws mark `m` of place `k` (4: none). */
void func_00398C90(int x, int y, int k, int m)
{
    if (m != 4)
        func_001ABEA0(func_0030D7D0(), 0x51, x + g_00459B60[k][0], func_00397B00(y + g_00459B60[k][1] - 4), 0, 0x28,
                      0x18, 0, m * 0x18, 0x28, 0x18, 0x80, 1, 0);
}

/* 0x00398D60, 0x164 bytes, matching. Draws the cursor over place `k`. */
void func_00398D60(int x, int y, int k)
{
    u8 a;
    int cy;
    int cx;
    u8 *p;

    func_00106C90(g_0068F0F8[0], 0x3F5B);
    a = func_002C5AE0(g_00799A20);
    cy = y + g_00459B60[k][1] - 4;
    cx = x + g_00459B60[k][0] - 4;
    func_001ABE40(func_0030D7D0(), 0x59, cx, func_00397B00(cy), 0, 0xA0, 0x1C, 0x80, 1, 0);
    p = func_001050F0();
    *(unsigned long long *)(p + 0x10) = 0x48;
    *(unsigned long long *)(p + 0x18) = 0x43;
    func_00105230(p, 1);
    func_001ABE40(func_0030D7D0(), 0x59, cx, func_00397B00(cy), 0, 0xA0, 0x1C, a, 1, 0);
    p = func_001050F0();
    *(unsigned long long *)(p + 0x10) = (unsigned long long)0x80 << 32 | 0x44;
    *(unsigned long long *)(p + 0x18) = 0x43;
    func_00105230(p, 1);
}

#define AR_NAME(o, k)                                                                                   \
    FONT_COLOUR(6);                                                                                     \
    FONT_SIZE(16.0f);                                                                                   \
    func_00146B40((const unsigned char *)func_002F2890(o), x + g_00459B60[k][0] + 0x1C,                 \
                  func_00397B00(y + g_00459B60[k][1] + 2), 0x7A, 0x10, 1, 0);                           \
    FONT_SIZE(16.0f);                                                                                   \
    FONT_COLOUR(5)
#define AR_PROVINCE(p, k)                                                                               \
    FONT_COLOUR(6);                                                                                     \
    FONT_SIZE(16.0f);                                                                                   \
    func_00146270((const unsigned char *)func_0030ABF0(p), x + g_00459B60[k][0] + 0x1C,                 \
                  func_00397B00(y + g_00459B60[k][1] + 2), 1, 0);                                       \
    FONT_SIZE(16.0f);                                                                                   \
    FONT_COLOUR(5)

/* `p` is a valid province. */
static inline int ar_prov_is(int p)
{
    return p >= 0 && p < func_0030AB90();
}

/* 0x00398ED0, 0xE00 bytes. Draws the officer arrangement: the two provinces with their six officers
 * each, the free officers, the cursor, the price and the money. */
void func_00398ED0(void)
{
    int col;
    char s[8];
    int done;
    int i3;
    int i;
    int x;
    int y;
    int none;
    int o;
    int m;
    int *pos;

    col = 6;
    pos = (int *)func_003DB900(10);
    x = pos[0];
    done = 0;
    y = pos[1];
    none = 0;

    func_00382D80(PS2_ADDR(func_0030D7D0()), x, y, 0, 1, 0x146, 0xD8);
    func_00382D80(PS2_ADDR(func_0030D7D0()), x + 0x14A, y + 0x26, 0, 1, 0xA4, 0xB2);
    for (i = 0; i < 3; i++)
        func_001ABEA0(func_0030D7D0(), 0x57, x + g_00459B40[i][0], y + g_00459B40[i][1], 0, 0x68, 0x18, 0, i * 0x18,
                      0x68, 0x18, 0x80, 1, 0);
    func_00398BD0(x, y, 0);
    func_00398C90(x, y, 0, 1);
    if (ar_prov_is(AR32(0))) {
        AR_PROVINCE(AR32(0), 0);
    }
    for (i = 0; i < 3; i++) {
        m = 2;
        if (ar_prov_is(AR32(0))) {
            o = *(short *)(g_007BA8B0 + AR32(0) * 6 + i * 2 + 0x78);
            func_00398AA0(x, y, i + 1, o);
            if (ar_officer(o)) {
                if (func_002F3E70(o) != 0)
                    m = 0;
                AR_NAME(o, i + 1);
            }
        } else {
            func_00398AA0(x, y, i + 1, 0x19F);
        }
        func_00398C90(x, y, i + 1, m);
    }
    for (i = 0; i < 3; i++) {
        if (ar_prov_is(AR32(0))) {
            o = *(short *)(g_007BA8B0 + AR32(0) * 6 + i * 2 + 0x10E);
            func_00398AA0(x, y, i + 4, o);
            if (ar_officer(o)) {
                AR_NAME(o, i + 4);
            }
        } else {
            func_00398AA0(x, y, i + 4, 0x19F);
        }
        func_00398C90(x, y, i + 4, 3);
    }
    func_00398BD0(x, y, 7);
    func_00398C90(x, y, 7, 1);
    if (ar_prov_is(AR32(4))) {
        AR_PROVINCE(AR32(4), 7);
    }
    for (i3 = 0; i3 < 3; i3++) {
        m = 2;
        if (ar_prov_is(AR32(4))) {
            o = *(short *)(g_007BA8B0 + AR32(4) * 6 + i3 * 2 + 0x78);
            func_00398AA0(x, y, i3 + 8, o);
            if (ar_officer(o)) {
                if (func_002F3E70(o) != 0)
                    m = 0;
                AR_NAME(o, i3 + 8);
            }
        } else {
            func_00398AA0(x, y, i3 + 8, 0x19F);
        }
        func_00398C90(x, y, i3 + 8, m);
    }
    for (i = 0; i < 3; i++) {
        if (ar_prov_is(AR32(4))) {
            o = *(short *)(g_007BA8B0 + AR32(4) * 6 + i * 2 + 0x10E);
            func_00398AA0(x, y, i + 0xB, o);
            if (ar_officer(o)) {
                AR_NAME(o, i + 0xB);
            }
        } else {
            func_00398AA0(x, y, i + 0xB, 0x19F);
        }
        func_00398C90(x, y, i + 0xB, 3);
    }
    for (i = 0; i < 6; i++) {
        o = *(short *)(g_007BA8B0 + i * 2 + 0x1A4);
        func_00398AA0(x, y, i + 0xE, o);
        if (ar_officer(o)) {
            if (func_002F3E70(o) != 0)
                func_00398C90(x, y, i + 0xE, 0);
            else if (func_002F3F20(o) != 0)
                func_00398C90(x, y, i + 0xE, 2);
            AR_NAME(o, i + 0xE);
        }
    }
    if (AR32(8) == 0x14)
        func_002C6040(x - 0x3C, y + g_00459B60[0x14][1] - 4, 0x100, 0x20, 1, 0x80);
    else
        func_00398D60(x, y, AR32(8));
    if (AR32(8) == 0x14)
        done = 1;
    if (AR32(0x74) == 0)
        none = 1;
    func_003B4740(x + 8, y + 0xE0, 0, 1, done, none);
    func_003B5970(x + 0x158, y - 0x14, 0, 0xB0, 0x14, 0x80, 1);
    func_001ABEA0(func_0030D7D0(), 0x58, x + 0x160, y - 0x15, 0, 0x58, 0x18, 0, 0, 0x58, 0x18, 0x80, 1, 0);
    func_001ABEA0(func_0030D7D0(), 0x58, x + 0x1E8, y - 0x15, 0, 0x58, 0x18, 0, 0x30, 0x58, 0x18, 0x80, 1, 0);
    func_001204B0(s, g_00459D60, AR32(0x18));
    if (AR32(0x18) > (int)func_00327E50())
        col = 1;
    TEXT_AT(16.0f, s, x + 0x1C4, y - 0x10, 1, 0, col);
    func_003B5970(x + 0x158, y + 2, 0, 0xB0, 0x14, 0x80, 1);
    func_001ABEA0(func_0030D7D0(), 0x58, x + 0x160, y, 0, 0x58, 0x18, 0, 0x18, 0x58, 0x18, 0x80, 1, 0);
    func_001ABEA0(func_0030D7D0(), 0x58, x + 0x1E8, y, 0, 0x58, 0x18, 0, 0x30, 0x58, 0x18, 0x80, 1, 0);
    func_001204B0(s, g_00459D60, (int)func_00327E50());
    TEXT_AT(16.0f, s, x + 0x1C4, y + 5, 1, 0, 6);
    if (func_003F1160(0) == 0) {
        func_00399CD0();
        func_00399EE0();
    }
}
