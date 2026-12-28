/*
 * gen12_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 25 % of the original (calls and return values checked against the machine code). Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_007A2034[0x18];
#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#else
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_004124E0[0x80];
extern u8 g_0056CCA4[0x24];
extern u8 g_0056CCC8[0x4];
extern u8 g_00669F60[];
extern u8 g_0068F0F8[0x8];
extern u8 g_00730DE0[0x4];
extern u8 g_00730E04[0x4];
extern u8 g_00730E14[0x4];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[0x4];
extern u8 g_00795054[0x4];
extern u8 g_007A22B8[];
extern u8 g_007BAE7C[];
extern u8 g_007BAE88[];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */
#define g_700001DC (*(int *)PS2_PTR(0x700001DC))   /* (scratchpad) */
#define g_7000088C (*(int *)PS2_PTR(0x7000088C))   /* (scratchpad) */
#define g_70000B98 (*(int *)PS2_PTR(0x70000B98))   /* (scratchpad) */

int func_001204B0();
void *func_00120928();

/* A signed byte of one-bit flags, and the parts of a unit and of a camera used here. */
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } FlagByte;
typedef struct {
    u8 pad_0[0x12C];
    u16 h_12C;
    u16 h_12E;
    u8 pad_130[0x48];
    short officer;                       /* +0x178 */
    u8 pad_17A[0x22];
    FlagByte b_19C;
    u8 pad_19D[2];
    FlagByte b_19F;
    u8 pad_1A0[0xE0];
    int p_280, p_284, p_288, p_28C;
} UnitView;
typedef struct {
    u8 pad[0x230];
    FlagByte b_230;
    u8 end[0xF];
} CameraView;
extern u8 g_00693970[];                  /* the game state (officer records at +0x100C0) */
extern CameraView g_005B4BC0[];          /* the cameras */

static inline int unit_linked(UnitView *u)
{
    if (u->p_288 != 0 || u->p_28C != 0 || u->p_280 != 0 || u->p_284 != 0)
        return 1;
    return 0;
}

/* 0x001D1D10, 0x170 bytes, matching. Starts 0x001CEBC0 on a unit of an officer with
 * flag 2 (not 0x200), free of links, while no camera holds bits 0 and 1 of its +0x230. */
void func_001D1D10(u8 *unit)
{
    UnitView *u = (UnitView *)unit;
    CameraView *cam = &g_005B4BC0[0];
    CameraView *cam2 = &g_005B4BC0[1];
    u32 flags = *(u32 *)(g_00693970 + u->officer * 0xC0 + 0x10178);

    if (flags & 0x200)
        return;
    if ((flags & 2) == 0)
        return;
    if (u->b_19F.f0)
        return;
    if (unit_linked(u))
        return;
    if (u->b_19C.f5)
        return;
    if (*(u32 *)g_00669F60 & 0x2800000)
        return;
    if (cam->b_230.f0 && cam->b_230.f1)
        return;
    if (cam2->b_230.f0 && cam2->b_230.f1)
        return;
    u->b_19C.f3 = 0;
    u->b_19C.f2 = 0;
    u->h_12C = 0;
    u->h_12E = 0;
    func_001CEBC0(unit);
}

/* A list of event objects (0x38 bytes, 0x00730DE0) and the flags of an event (0x174 bytes). */
typedef struct {
    int used;                                   /* PS2 address: one word per object */
    int unknown_04[8];
    int flags;                                  /* (+0x24) PS2 address: one word per object */
    int unknown_28[3];
    int count;                                  /* (+0x34) */
} EventObjects_1DFA70;
typedef struct {
    int unknown_00[26];
    u32 bits;                                   /* (+0x68) */
    int unknown_6C[66];
} EventFlags_1DFA70;
extern EventObjects_1DFA70 g_00730DE0_o[];
extern EventFlags_1DFA70 g_00730A20_o[];

/* Notes the bit of object `n` for the running event. */
static inline void note_bit_1DFA70(unsigned short n)
{
    EventFlags_1DFA70 *f = &g_00730A20_o[g_0045D3E0];

    f->bits |= 1 << n;
}

/* Whether the list has an object `n`. */
static inline int has_object_1DFA70(EventObjects_1DFA70 *o, int n)
{
    return n < o->count ? ((int *)PS2_PTR(o->used))[n] != 0 : 0;
}

/* Flag 2 of object `n` (0: no such object). */
static inline u32 object_ready_1DFA70(EventObjects_1DFA70 *o, unsigned short n)
{
    return has_object_1DFA70(o, n) ? ((u32 *)PS2_PTR(o->flags))[n] & 2 : 0;
}

static inline void set_flag_1DFA70(EventObjects_1DFA70 *o, unsigned short n)
{
    ((u32 *)PS2_PTR(o->flags))[n] |= 0x10;
}

static inline void clear_flag_1DFA70(EventObjects_1DFA70 *o, unsigned short n)
{
    ((u32 *)PS2_PTR(o->flags))[n] &= ~0x10;
}

/* 0x001DFA70, 0x1A8 bytes, matching. Reads an object number and a value: sets or clears flag 0x10 of the
 * object, or notes its bit when the command has no flag 0x10. */
void func_001DFA70(u32 *param_1)
{
    unsigned short n;
    unsigned short on;
    u8 *a;
    u8 *b;

    a = (u8 *)PS2_PTR(param_1[4]);
    param_1[4] = PS2_ADDR(a + 1);
    b = (u8 *)PS2_PTR(param_1[5]);
    param_1[5] = PS2_ADDR(b + 1);
    param_1[3] = func_001D6BD0((u32 *)&n, (u32 *)PS2_PTR(param_1[3]), *a, *b);
    a = (u8 *)PS2_PTR(param_1[4]);
    param_1[4] = PS2_ADDR(a + 1);
    b = (u8 *)PS2_PTR(param_1[5]);
    param_1[5] = PS2_ADDR(b + 1);
    param_1[3] = func_001D6BD0((u32 *)&on, (u32 *)PS2_PTR(param_1[3]), *a, *b);
    if ((param_1[0] & 0x10) == 0) {
        if (on != 0)
            note_bit_1DFA70(n);
        return;
    } else {
        unsigned short k;
        EventObjects_1DFA70 *o;

        k = n;
        o = &g_00730DE0_o[g_0045D3E0];
        if (object_ready_1DFA70(o, k)) {
            if (on != 0)
                set_flag_1DFA70(o, k);
            else
                clear_flag_1DFA70(o, k);
        }
    }
}

/* 0x001FE540, 0x110 bytes, matching. */
#pragma push
#pragma opt_strength_reduction off
void func_001FE540(int param_1)
{
    int i;
    int j;
    int k;
    u32 *rows;
    u32 *row;
    u32 *list;

    rows = (u32 *)((u8 *)PS2_PTR(0x70000C80) + g_7000088C * 0x70);
    for (k = 0; k < 5; k++) {
        if (((u8)(1 << k) & *((u8 *)PS2_PTR(0x70000000) + g_7000088C + 0xB98)) != 0) {
            list = (u32 *)PS2_PTR(g_700001DC);
            for (j = 0; j < 0x19; j++) {
                for (i = 0, row = &rows[j]; i < 0x19; i++) {
                    if ((1 << i & *row) != 0)
                        func_001FE3E0((u32 *)PS2_PTR(*list), k, param_1);
                    list++;
                }
            }
        }
    }
}
#pragma pop

/* 0x00299F60, 0x204 bytes, matching. */
#pragma push
#pragma opt_propagation off
#pragma push
#pragma opt_lifetimes off
void func_00299F60(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int sel;
    int i;
    int off;
    int style;
    int yy;
    char buf[128];
#ifndef SW2E_PC
    void func_002C4C50(char *, int, int, float, int, int, int, int);   /* the original order */
#endif

    i = 0;
    func_002C80A0(param_1, param_2, param_3, 0xc0, 0x18, 0x80, param_4);

#ifdef SW2E_PC
    style = 0;
#endif
    switch (i) {
    case 0:
        style = 3;
        break;
    case 1:
        style = 1;
        break;
    case 2:
        style = 4;
        break;
    }
    func_00120928(buf, func_00362A20(i));
#ifdef SW2E_PC
    func_002C4C50(16.0f, buf, param_1 + 0x18, param_2 + 4, 0x90, param_4, 0, style);
#else
    func_002C4C50(buf, param_1 + 0x18, param_2 + 4, 16.0f, 0x90, param_4, 0, style);
#endif
    sel = param_5 & 0xFF;
    i = 0;
    off = 0;
    do {
        yy = param_2 + (off + 0x18);
        func_002C80A0(param_1 + 8, yy, param_3, 0xB0, 0x18, 0x80, param_4);
        if (i == sel)
            func_002C8500(param_1 + 8, yy, param_3, 0xB0, 0x18, 0x80, param_4);
        *(u32 *)(g_0056CCA4) = 6;
        *(u32 *)(g_0056CCA4 + 0x4) = 6;
        *(u32 *)(g_0056CCA4 + 0x8) = 6;
        *(u32 *)(g_0056CCA4 + 0xC) = 6;
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        func_00146B40((u8 *)func_003DD7B0(i), param_1 + 0x2E, yy + 3, 0x7A, 0x10, param_4, 0);
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        *(u32 *)(g_0056CCA4) = 5;
        *(u32 *)(g_0056CCA4 + 0x4) = 5;
        *(u32 *)(g_0056CCA4 + 0x8) = 5;
        *(u32 *)(g_0056CCA4 + 0xC) = 5;
        i++;
        off += 0x18;
    } while (i < 5);
}
#pragma pop
#pragma pop

#ifdef SW2E_PC
#define TIME_2B4E80 (*(u32 *)g_00795054)
#define TEX_SKIP_2B4E80(b, k) (*(int *)((b) + 0x10 + (k) * 8))
#else
extern u32 g_00795054_t[];
#define TIME_2B4E80 (g_00795054_t[0])
#define TEX_SKIP_2B4E80(b, k) (*(int *)((k) * 8 + (int)((b) + 0x10)))
#endif

/* One line of the list: its place and its texture. */
typedef struct {
    int x;
    int y;
    int tex;
} LineRec_2B4E80;

/* A corner of a sprite at screen place (`x`, `y`), y from 480 to 448 lines. */
#define CORNER_2B4E80(x, y) \
    ((long long)((x) * 0x10 + 0x7000) \
     | (long long)(((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 \
     | 0xFFFE00000000LL)
/* The same with y already scaled (`yy`). */
#define CORNER_YY_2B4E80(x, yy) \
    ((long long)((x) * 0x10 + 0x7000) | (long long)((yy) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000LL)
/* Draws texture `src` at (`x`, `y`), grey `a` (the function's locals d, tx, tex, p, g). */
#define SPRITE_2B4E80(src, x, y, a, layer) do { \
    d = (src); \
    tx = func_00106F10(d); \
    tex = func_00104AC0(d, 0x1D00, (layer)); \
    p = func_00105860(func_00106C50(tex, func_00104D00(d, 0x3FFC, (layer))), 0); \
    g = (a); \
    *(unsigned long long *)(p + 0x20) = g << 0x10 | (g | g << 8) \
        | ((unsigned long long)0x8000 << 0x10 | (unsigned long long)0x3F80 << 0x30); \
    *(unsigned long long *)(p + 0x28) = 0x80008; \
    *(unsigned long long *)(p + 0x38) = (long long)((*(u16 *)(tx + 0x14) - 1) * 0x10 | 8) \
                         | (long long)((*(u16 *)(tx + 0x16) - 1) * 0x10 | 8) << 0x10; \
    yy = (y) * 0x280 / 0x1E0 * 0x1C0 / 0x200 * 0x10 - 0xE00; \
    *(unsigned long long *)(p + 0x30) = CORNER_YY_2B4E80(x, yy); \
    *(unsigned long long *)(p + 0x40) = CORNER_2B4E80(*(u16 *)(tx + 0x14) + x, *(u16 *)(tx + 0x16) + y); \
    func_00105900(p, (layer)); \
} while (0)

/* 0x002B4E80, 0x758 bytes, matching. */
void func_002B4E80(u8 *param_1, int *param_2, u16 *param_3, int param_4, int param_5, int param_6, int param_7)
{
    LineRec_2B4E80 *r;
    int x;
    int i;
    int yy;
    u8 a;
    u8 n;
    float v;
    u8 *d;
    u8 *tx;
    unsigned long long tex;
    u8 *p;
    unsigned long long g;

    r = (LineRec_2B4E80 *)param_2;
    n = (TIME_2B4E80 >> 1) + 1 < (u32)param_4 ? (TIME_2B4E80 >> 1) + 1 : param_4;
    if (TIME_2B4E80 < param_4 * 2 + 10)
        TIME_2B4E80++;
    if (param_7 == 1 && (u8)param_5 < param_4)
        func_002C6040(((short *)param_3)[0], r[(u8)param_5].y, ((short *)param_3)[2], 0x1C, param_6, 0x80);
    i = 0;
    if (i < n) {
        for (; i < n; r++, i++) {
            a = (u8)(128.0f * (i == (u8)param_5 ? 1.0f : 0.675f));
            if (r->tex == 0xF) {
                v = ((float)r->x - -258.0f) / 10.0f * (float)(TIME_2B4E80 - i * 2) + -258.0f;
                v = (float)r->x > v ? v : (float)r->x;
                x = (int)v;
                SPRITE_2B4E80(param_1 + *(int *)(param_1 + 8) * *(int *)(param_1 + 0x68), x + 0x6C, 0xBD, a, 2);
            } else {
                v = ((float)r->x - -168.0f) / 10.0f * (float)(TIME_2B4E80 - i * 2) + -168.0f;
                v = (float)r->x > v ? v : (float)r->x;
                x = (int)v;
            }
            SPRITE_2B4E80(param_1 + *(int *)(param_1 + 8) * TEX_SKIP_2B4E80(param_1, r->tex), x, r->y, a, param_6);
        }
    }
}

extern int g_004124E0_t[][2];
extern unsigned long long g_0068F0F8_t[];
extern u8 g_004421E0_t[], g_004421E4_t[], g_004421E8_t[];

/* Fills sprite packet `p`: texture place `uv0` - `uv1`, screen corners (`x0`, `y0`) - (`x1`, `y1`)
 * (y from 480 to 448 lines). */
#define CORNER_2D2A80(x, y) \
    ((long long)((x) * 0x10 + 0x7000) \
     | (long long)(((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200 * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 \
     | 0xFFFE00000000LL)
#define FILL_2D2A80(p, uv0, uv1, x0, y0, x1, y1) do { \
    *(unsigned long long *)((p) + 0x20) = 0x3F80000080808080ULL; \
    *(unsigned long long *)((p) + 0x28) = (uv0); \
    *(unsigned long long *)((p) + 0x38) = (uv1); \
    *(unsigned long long *)((p) + 0x30) = CORNER_2D2A80(x0, y0); \
    *(unsigned long long *)((p) + 0x40) = CORNER_2D2A80(x1, y1); \
} while (0)

/* 0x002D2A80, 0x830 bytes, matching. */
void func_002D2A80(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    u8 *p[8];
    int i;
    int y;
    int h;
    int k;
    u8 *q;

    k = param_5 * 4;
    p[0] = func_00105860(func_00106C90(g_0068F0F8_t[0], 0x3F61), 0);
    *(unsigned long long *)(p[0] + 0x18) = func_00106C90(g_0068F0F8_t[0], 0x3F61);
    for (i = 1; i < 8; i++) {
        p[i] = func_00105860(func_00106C90(g_0068F0F8_t[0], 0x3F61), 0);
        *(unsigned long long *)(p[i] + 0x18) = func_00106C90(g_0068F0F8_t[0], 0x3F61);
    }
    h = g_004124E0_t[k][1];
    y = param_2 + g_004124E0_t[k][0];
    FILL_2D2A80(p[0], 0x81988, 0x5F819F8, param_1 + 0x200, y, param_1, h + y);
    for (i = 1; i < 4; i++) {
        y = g_004124E0_t[k + i][0];
        h = g_004124E0_t[k + i][1];
        y = param_2 + (int)y;
        q = p[i];
        FILL_2D2A80(q, 0x1D480608, 0x1D780678, param_1 + 0x200, y, param_1, h + y);
    }
    for (i = 0; i < 2; i++) {
        y = param_2 + g_004124E0_t[k + i + 2][0] + 0x1C;
        q = p[i * 2 + 4];
        FILL_2D2A80(q, 0x1D480008, 0x1D7805F8, param_1 + 0x210, y, param_1 + 0x1B0, y + 0x14);
        y = param_2 + g_004124E0_t[k + i + 2][0] + 0x1C;
        q = p[i * 2 + 5];
        FILL_2D2A80(q, 0x1D480608, 0x1D780678, param_1 + 0x1B0, y, param_1, y + 0x14);
    }
    for (i = 0; i < 8; i++)
        func_00105900(p[i], param_4);
    if (param_5 == 0 || param_5 == 1) {
        func_002D2790(param_1, param_2 + g_004124E0_t[k][0] + g_004124E0_t[k][1] - 0x28, 0, 0x200,
                      0x28, (int *)g_004421E0_t, 0, 0x33);
    } else if (param_5 == 2) {
        func_002D2790(param_1, param_2 + g_004124E0_t[k + 1][0] + g_004124E0_t[k + 1][1] - 0x28, 0, 0x200,
                      0x28, (int *)g_004421E4_t, 0, 0x33);
    } else if (param_5 == 3) {
        func_002D2790(param_1, param_2 + g_004124E0_t[k + 2][0] + g_004124E0_t[k + 2][1] - 0x28, 0, 0x200,
                      0x28, (int *)g_004421E8_t, 0, 0x33);
        func_002D2790(param_1, param_2 + g_004124E0_t[k + 3][0] + g_004124E0_t[k + 3][1] - 0x28, 0, 0x200,
                      0x28, (int *)g_004421E8_t, 0, 0x33);
    }
}
/* MISSING ['0x412528', '0x41252c', '0x412550', '0x412554', '0x412558', '0x41255c'] */

/* 0x002EE610, 0x548 bytes, matching. */
void func_002EE610(int param_1, int sel)
{
    u8 *list;
    u8 alpha;
    u8 n;
    int i;

    list = func_003BD290();
    *(u32 *)(g_007A22B8 + 4) = func_001AE550(1.0f, g_007A2034, 0, &alpha, 0);
    n = (*(u32 *)g_007A22B8 >> 1) + 1 < 10 ? (*(u32 *)g_007A22B8 >> 1) + 1 : 10;
    if (*(u32 *)g_007A22B8 < 0x1E) {
        *(u32 *)(g_007A22B8 + 4) = 1;
        *(u32 *)g_007A22B8 = *(u32 *)g_007A22B8 + 1;
    } else {
        *(u32 *)(g_007A22B8 + 4) = 0;
    }
    if (func_002ED150() == 0)
        func_002C6040(-0x3C, (u8)sel * 0x1C + 0x3E, 0x100, 0x1C, 3, 0x80);
    for (i = 0; i < n; i++) {
        u8 *pack = (u8 *)PS2_PTR(*(int *)(list + 0x30));
        u8 *img = pack + *(int *)(pack + 8) * *(int *)(pack + 0xD0);
        u8 *t = func_00106F10(img);
        u8 *s;
        unsigned long long tex0;
        u8 g;
        float f, x;
        int xi, yy;

        f = func_002ED150() == 0 && i == (u8)sel ? 1.0f : 0.675f;
        g = (u8)(f * 128.0f);
        x = ((float)*(u16 *)(t + 0x14) + 16.0f) / 10.0f * (float)(*(u32 *)g_007A22B8 - i * 2)
            + ((float)(int)-(u32)*(u16 *)(t + 0x14) + 0.0f);
        xi = (int)(16.0f > x ? x : 16.0f);
        if (((int *)list)[i] != 0)
            alpha = 0x80;
        else
            alpha = 0x50;
        tex0 = func_00104AC0(img, 0x1D00, 3);
        tex0 = func_00106C50(tex0, func_00104D00(img, 0x3FFC, 3));
        s = func_00105860(tex0, 0);
        *(unsigned long long *)(s + 0x20) = (unsigned long long)alpha << 24 | ((unsigned long long)g << 16 | ((unsigned long long)g | (unsigned long long)g << 8)) | 0x3F80000000000000ULL;
        *(unsigned long long *)(s + 0x28) = (unsigned long long)(long long)(i * 0x18 << 4 | 8) << 16 | 8;
        *(unsigned long long *)(s + 0x38) = (unsigned long long)(long long)((*(u16 *)(t + 0x14) - 1) * 0x10 | 8)
                                          | (unsigned long long)(long long)((i * 0x18 + 0x17) << 4 | 8) << 16;
        yy = (i * 0x1C + 0x40) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        *(unsigned long long *)(s + 0x30) = (unsigned long long)(long long)(xi * 0x10 + 0x7000)
            | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
            | 0xFFFE00000000ULL;
        yy = (i * 0x1C + 0x58) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        {
            int xx = (*(u16 *)(t + 0x14) + xi) * 0x10 + 0x7000;

            *(unsigned long long *)(s + 0x40) = (unsigned long long)(long long)xx
                | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
                | 0xFFFE00000000ULL;
        }
        func_00105900(s, 3);
    }
}

/* 0x002EEB60, 0x520 bytes, matching. */
void func_002EEB60(int param_1, int sel)
{
    u8 *list;
    u8 alpha;
    u8 n;
    int i;

    list = func_003BD290();
    *(u32 *)(g_007A22B8 + 4) = func_001AE550(1.0f, g_007A2034, 0, &alpha, 0);
    n = (*(u32 *)g_007A22B8 >> 1) + 1 < 3 ? (*(u32 *)g_007A22B8 >> 1) + 1 : 3;
    if (*(u32 *)g_007A22B8 < 0x10) {
        *(u32 *)(g_007A22B8 + 4) = 1;
        *(u32 *)g_007A22B8 = *(u32 *)g_007A22B8 + 1;
    } else {
        *(u32 *)(g_007A22B8 + 4) = 0;
    }
    if (func_002ED150() == 0)
        func_002C6040(-0x3C, (u8)sel * 0x1C + 0x3E, 0x100, 0x1C, 3, 0x80);
    for (i = 0; i < n; i++) {
        u8 *pack = (u8 *)PS2_PTR(*(int *)(list + 0x30));
        u8 *img = pack + *(int *)(pack + 8) * *(int *)(pack + 0xD8);
        u8 *t = func_00106F10(img);
        u8 *s;
        unsigned long long tex0;
        u8 g;
        float f, x;
        int xi, yy;

        f = func_002ED150() == 0 && i == (u8)sel ? 1.0f : 0.675f;
        g = (u8)(f * 128.0f);
        x = ((float)*(u16 *)(t + 0x14) + 16.0f) / 10.0f * (float)(*(u32 *)g_007A22B8 - i * 2)
            + ((float)(int)-(u32)*(u16 *)(t + 0x14) + 0.0f);
        xi = (int)(16.0f > x ? x : 16.0f);
        tex0 = func_00104AC0(img, 0x1D00, 3);
        tex0 = func_00106C50(tex0, func_00104D00(img, 0x3FFC, 3));
        s = func_00105860(tex0, 0);
        *(unsigned long long *)(s + 0x20) = (unsigned long long)alpha << 24 | ((unsigned long long)g << 16 | ((unsigned long long)g | (unsigned long long)g << 8)) | 0x3F80000000000000ULL;
        *(unsigned long long *)(s + 0x28) = (unsigned long long)(long long)(i * 0x18 << 4 | 8) << 16 | 8;
        *(unsigned long long *)(s + 0x38) = (unsigned long long)(long long)((*(u16 *)(t + 0x14) - 1) * 0x10 | 8)
                                          | (unsigned long long)(long long)((i * 0x18 + 0x17) << 4 | 8) << 16;
        yy = (i * 0x1C + 0x40) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        *(unsigned long long *)(s + 0x30) = (unsigned long long)(long long)(xi * 0x10 + 0x7000)
            | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
            | 0xFFFE00000000ULL;
        yy = (i * 0x1C + 0x58) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        {
            int xx = (*(u16 *)(t + 0x14) + xi) * 0x10 + 0x7000;

            *(unsigned long long *)(s + 0x40) = (unsigned long long)(long long)xx
                | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
                | 0xFFFE00000000ULL;
        }
        func_00105900(s, 3);
    }
}

/* 0x0037FB60, 0x1F0 bytes, matching. */
extern char g_00459558[];
void func_0037FB60(int param_1, int x, int y, int param_4, int param_5)
{
    char buf[32];

    func_002C7310(x, y, 0, 0xC0, 0xA0, 0x80, 1);
    func_002C4C50(20.0f, func_002F8DE0(param_4), x + 0x10, y + 0x10, 0xA0, 1, 0, 6);
    func_003B5970(x + 0x14, y + 0x78, 0, 0x98, 0x18, 0x80, 1);
    func_001ABEA0((u8 *)PS2_PTR(param_1), 300, x + 0x1E, y + 0x79, 0, 0x38, 0x14, 0, 0, 0x38, 0x14, 0x80, 1, 0);
    func_001204B0(buf, g_00459558, param_5);
    TEXT_AT(16.0f, buf, x + 0x60, y + 0x7C, 1, 0, 6);
    *(u32 *)(g_0056CCA4) = 6;
    *(u32 *)(g_0056CCA4 + 0x4) = 6;
    *(u32 *)(g_0056CCA4 + 0x8) = 6;
    *(u32 *)(g_0056CCA4 + 0xC) = 6;
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    func_00146270((u8 *)func_00372650(), x + 0x78, y + 0x7C, 1, 0);
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    *(u32 *)(g_0056CCA4) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    func_00382690(x + 0x40, y + 0x2A, 0, 0x40, 0x48, 1, func_002F8F20(param_4));
}

/* Whether k is a valid officer index (0x0 .. 0x19E); inlined in 0x003876C0. */
static inline int officer_ok_003876C0(int k)
{
    return k >= 0 && k < 0x19F;
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
/* 0x003876C0, 0x348 bytes. */
void func_003876C0(int param_1, u32 *param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
    int i;
    int k;
    int y;
    int f;
    int py;
    int by;
    int x;
    int bx;

    py = param_4;
    i = 0;
    do {
        k = *param_2;
        if (i == param_7)
            func_002C8500(param_3, py, param_5, 0xC4, 0x1A, 0x80, param_6);
        else
            func_002C80A0(param_3, py, param_5, 0xC4, 0x1A, 0x80, param_6);
        bx = param_3 + 0x12;
        by = py - 2;
        if (i == 0)
            func_001ABEA0((u8 *)PS2_PTR(param_1), 0x51, bx, by, param_5, 0x28, 0x18, 0, 0, 0x28, 0x18, 0x80, param_6, 0);
        else if (i < 4)
            func_001ABEA0((u8 *)PS2_PTR(param_1), 0x51, bx, by, param_5, 0x28, 0x18, 0, 0x30, 0x28, 0x18, 0x80, param_6, 0);
        else
            func_001ABEA0((u8 *)PS2_PTR(param_1), 0x51, bx, by, param_5, 0x28, 0x18, 0, 0x48, 0x28, 0x18, 0x80, param_6, 0);
        if (officer_ok_003876C0(k)) {
            x = param_3 + 0x3A;
            *(u32 *)(g_0056CCA4) = 6;
            *(u32 *)(g_0056CCA4 + 0x4) = 6;
            *(u32 *)(g_0056CCA4 + 0x8) = 6;
            *(u32 *)(g_0056CCA4 + 0xC) = 6;
            *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
            func_00146B40((u8 *)func_002F2890(k), x, py, 0x7A, 0x10, param_6, 0);
            *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x4) = 5;
            *(u32 *)(g_0056CCA4) = 5;
            *(u32 *)(g_0056CCA4 + 0xC) = 5;
            *(u32 *)(g_0056CCA4 + 0x8) = 5;
            y = py + 0xE;
            func_001A85D0((float)func_002F3770(k) / (float)func_002F38F0(k), 0, 1.0f, x, y, param_5, 2, 0,
                          0x60, 1);
        }
        param_2++;
        py += 0x1E;
    } while (++i < 7);
    if (param_7 == 7) {
        f = 1;
        func_002C6040(param_3 - 0x2E, 0x122, 0x100, 0x1C, f, 0x80);
    } else {
        f = 0;
    }
    func_003B4740(param_3 + 0xE, 0x124, 0, 1, f, (param_8 != 0) ^ 1);
}
#pragma pop
/* 0x003AECD0, 0xF0 bytes, matching. */
extern char g_0045B520[];
void func_003AECD0(void)
{
    char buf[8];
    int box[6];
    int v;
    int x;

    func_003DC180(9, 0, box);
    x = box[0];
    func_002C7310(x, 0xD6, 0, 0xA2, 0x20, 0x80, 1);
    func_001ABEA0((u8 *)func_0030D7D0(), 0x11E, x + 0x10, 0xDE, 0, 0x50, 0x10, 0, 0, 0x50, 0x10, 0x80, 1, 0);
    v = *(int *)g_007BAE88;
    v = v < 6 ? v : 6;
    func_001204B0(buf, g_0045B520, v);
    func_002C5020(14.0f, buf, x + 0x8A, 0xE0, 1, 0, 6);
}

/* 0x003AEDC0, 0x168 bytes, matching. */
extern u8 g_007BAE70[];
void func_003AEDC0(void)
{
    char buf[8];
    int box[6];
    int x;
    int k;
    u32 *p;

    func_003DC180(9, 1, box);
    x = box[0];
    func_002C7310(x, 0xF8, 0, 0xA2, 0x38, 0x80, 1);
    func_001ABEA0((u8 *)func_0030D7D0(), 0x11E, x + 0x10, 0x100, 0, 0x50, 0x10, 0, 0x10, 0x50, 0x10, 0x80, 1, 0);
    func_001204B0(buf, g_0045B520, *(int *)(g_007BAE7C + 4) - (*(int *)g_007BAE7C + 1));
    func_002C5020(14.0f, buf, x + 0x8A, 0x101, 1, 0, 6);
    k = *(int *)g_007BAE7C + 1;
    if (k < *(int *)(g_007BAE7C + 4)) {
        x += 0x10;
        p = (u32 *)(g_007BAE70 + k * 4);
        do {
            func_00382690(x, 0x112, 0, 0x14, 0x16, 1, p[9]);
            k++;
            x += 0x16;
            p++;
        } while (k < *(int *)(g_007BAE7C + 4));
    }
}

/* Officer ids of the table (0x19F of them) and the special ones from 0x190. */
static inline int id_ok(int i)
{
    return i >= 0 && i < 0x19F;
}

static inline int id_special(int i)
{
    return i >= 0x190 && i < 0x19F;
}

/* 0x003F0020, 0x60C bytes, matching. */
extern char g_0045C990[];
void func_003F0020(int param_1, int id, int mode, int row, int alt)
{
    u8 buf[16];
    int y;
    int v;
    int ok;
    int t;
    int w;
    int ok2;

    if (param_1 == 0 || !id_ok(id))
        return;
    y = row * 0x20 + 0x62;
    if (alt != 0)
        func_002C7A30(0, y, 0, 0x200, 0x1C, 0x80, 1);
    else
        func_002C7310(0, y, 0, 0x200, 0x1C, 0x80, 1);
    if (id_special(id) || (!id_special(id) && func_003A0040(id) != 0))
        func_003B5930(0x10, y + 6, 0, 1);
    t = y + 6;
    *(u32 *)(g_0056CCA4) = 6;
    *(u32 *)(g_0056CCA4 + 0x4) = 6;
    *(u32 *)(g_0056CCA4 + 0x8) = 6;
    *(u32 *)(g_0056CCA4 + 0xC) = 6;
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    func_00146B40((u8 *)func_002F2890(id), 0x20, y + 6, 0x7A, 0x10, 1, 0);
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    *(u32 *)(g_0056CCA4) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    if (mode == 0) {
        v = func_002F5CC0(id);
        ok = 0;
        if (v < 0)
            ;
        else if (v < func_0030AB90())
            ok = 1;
        if (ok)
            func_002C4C50(16.0f, func_0030ABF0(v), 0xA0, t, 0x48, 1, 0, 6);
        w = func_002F4080(id);
        t = y + 6;
        ok2 = 0;
        if (w < 0)
            ;
        else if (w < func_0030AB90())
            ok2 = 1;
        if (ok2)
            func_002C4C50(16.0f, func_002F8DB0(w), 0xF0, t, 0x48, 1, 0, 6);
        t = y + 4;
        func_003B5070(func_002F4660(id), 0x140, t, 0, 1);
        t = y + 3;
        func_003EF980(param_1, func_002F3770(id), func_002F38F0(id), 0x168, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F3770(id) / (float)func_002F38F0(id), 0, 1.0f, 0x168, t, 0, 2, 0, 0x58, 1);
        func_001204B0(buf, g_0045C990, func_002F41E0(id) + 1);
        func_002C5020(16.0f, (char *)buf, 0x1E8, y + 6, 1, 0, 6);
    } else {
        int i, x;

        t = y + 3;
        func_003EFB90(param_1, func_002F39F0(id), 0xB8, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F39F0(id) / 350.0f, 0, 1.0f, 0xA0, t, 0, 6, 0, 0x30, 1);
        t = y + 3;
        func_003EFB90(param_1, func_002F4C40(id), 0xF6, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F4C40(id) / 350.0f, 0, 1.0f, 0xDE, t, 0, 7, 0, 0x30, 1);
        t = y + 3;
        func_003EFB90(param_1, func_002F4DD0(id), 0x134, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F4DD0(id) / 250.0f, 0, 1.0f, 0x11C, t, 0, 8, 0, 0x30, 1);
        t = y + 3;
        func_003EFB90(param_1, func_002F4F60(id), 0x172, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F4F60(id) / 250.0f, 0, 1.0f, 0x15A, t, 0, 9, 0, 0x30, 1);
        if (id == func_00327870()) {
            t = y + 4;
            for (i = 0, x = 0x198; i < 4; i++, x += 0x16)
                func_003B5300(i, x, t, 0, 1);
        } else {
            t = y + 4;
            func_003B5300(func_002F5AA0(id), 0x198, t, 0, 1);
        }
    }
}

/* 0x002ED150, 0xC bytes, matching. The word at 0x007A22BC (1 once func_002ED190 has set the screen up). */
int func_002ED150(void)
{
    return *(int *)PS2_PTR(0x007A22BC);
}
