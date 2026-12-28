/*
 * japan_map.c - the Empire mode's map of Japan (state at 0x007BAC40: the view, the cursor, the
 * province colours and marks, the alliance lines) and the end-of-turn officer records it is
 * shown with. Name from the "JapanMap.c" string the code references. Written so far: parts of
 * 0x003A4E20-0x003AF914.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_JAPAN_MAP_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#include "sw2e_draw.h"

extern int g_007BAD38[];

extern u8 g_007BAC40[];                  /* the map state */
extern u8 g_0045A830[];
extern u8 g_0045B3F0[], g_0045A940[], g_0041BFF0[];
/* One frame of a move's marks: rows of the pictures' strips and alphas (-1: not drawn). */
typedef struct { int v[10]; } MoveFrame;
extern const MoveFrame g_0045ADA0[2][20];
extern const u8 g_0045A930[], g_0045A938[];   /* the border alphas */
extern u8 g_0045A8B0[], g_007BAE22[], g_0045A894[];
extern const u32 g_0045A8B0_col[];           /* the same table as colours */
extern int g_007BAD5C[];                 /* the provinces' fade (0-100) */                  /* the move marks' frames (0x28 bytes each) */
extern int g_00459F80[][8];
extern int g_007BAE94[];
extern int g_007BAE7C[];
extern int g_007BAEAC[];
extern int g_007BAE84[];
extern int g_007BAE70[];
#ifdef SW2E_PC
extern ps2ptr g_0043C55C_a;
#define g_0043C55C ((u8 *)PS2_PTR(g_0043C55C_a))
#define g_0043C55C_SET(v) (g_0043C55C_a = PS2_ADDR(v))
#else
extern u8 *g_0043C55C[];
#define g_0043C55C (g_0043C55C[0])
#define g_0043C55C_a (*(ps2ptr *)&g_0043C55C)
#define g_0043C55C_SET(v) (g_0043C55C = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C5EC_a;
#define g_0043C5EC ((u8 *)PS2_PTR(g_0043C5EC_a))
#define g_0043C5EC_SET(v) (g_0043C5EC_a = PS2_ADDR(v))
#else
extern u8 *g_0043C5EC[];
#define g_0043C5EC (g_0043C5EC[0])
#define g_0043C5EC_a (*(ps2ptr *)&g_0043C5EC)
#define g_0043C5EC_SET(v) (g_0043C5EC = (v))
#endif

#define M32(o) (*(int *)(g_007BAC40 + (o)))
#define M8(o) (g_007BAC40[o])
#define MAP_TEX PS2_LOADP(u8 *, (g_007BAC40 + 0x84))
#define MAP_TEX_SET(v) PS2_STOREP(u8 *, (g_007BAC40 + 0x84), v)

void func_003A34C0(void);
void func_003A80B0(int p, int v);
void func_003A80F0(int p, int v);
void func_003A78E0(int p, int c, int mark);
void func_003A92D0(void);
void func_003ABC80(void);
void func_003AAD30(void);

/* 0x003A4E20, 0x28 bytes, matching. */
void func_003A4E20(void)
{
    func_003A34C0();
    func_003A2810(0, 1);
}

/* 0x003A4F00, 0x3C bytes, matching. */
void func_003A4F00(void)
{
    int o;

    for (o = 0; o < 0x19F; o++)
        func_003A54A0(o);
}

/* 0x003A5240, 0x50 bytes, matching. */
void func_003A5240(void)
{
    int o;

    func_003A4F00();
    func_003A4F40();
    func_003A5010();
    for (o = 400; o < 0x19F; o++)
        func_003A5650(o);
}

/* 0x003A5320, 0x38 bytes, matching. Stores officer `o`'s unlock record from `src`. */
void func_003A5320(const u8 *src, int o)
{
    func_00118AC0((unsigned int *)(func_0039FB00(o)), (u8 *)src, 0x48);
}

/* 0x003A5360, 0x38 bytes, matching. */
void func_003A5360(u8 *dst, int o)
{
    func_00118AC0((unsigned int *)(dst), func_0039FB00(o), 0x48);
}

/* 0x003A5BA0, 0x34 bytes, matching. Keeps the view (before a zoom). */
void func_003A5BA0(void)
{
    M32(0) = M32(0xFC);
    M32(0x6C) = M32(0x110);
    M32(0x70) = M32(0x19C);
}

/* 0x003A5BE0, 0x24 bytes, matching. Gets it back. */
void func_003A5BE0(void)
{
    M32(0xFC) = M32(0);
    M32(0x19C) = M32(0x70);
}

/* 0x003A5C10, 0x2C bytes, matching. */
void func_003A5C10(void)
{
    M32(0x74) = -1;
    M32(0x78) = -1;
    M32(0x7C) = -1;
    M32(0x80) = 1;
}

/* A place on the map view: per zoom step (7 rows, the last for a step out of range) and place. */
typedef struct { int x, y; } MapPlace;
extern const MapPlace g_0045A0E0[7][25];

/* 0x003A6060, 0x8C bytes, matching. Place `p`'s position on the view (0x0045A0E0 by the zoom step). */
void func_003A6060(int *x, int *y, int p)
{
    int step = M32(0x108);
    int k;

    if (step >= 0 && step < 6)
        k = step;
    else
        k = 6;
    *x = M32(0xF0) + g_0045A0E0[k][p].x;
    *y = M32(0xF4) + g_0045A0E0[k][p].y;
}

/* 0x003A60F0, 0x18 bytes, matching. */
u8 func_003A60F0(u32 v)
{
    return g_0045B3F0[v & 0xFF];
}

/* 0x003A61F0, 0x80 bytes, matching. Draws force `f`'s flag. */
void func_003A61F0(int x, int y, int f)
{
    if (f < func_0030AB90())
        func_001ABE40(MAP_TEX, f + 0xD, x, y, 0, 0x18, 0x18, 0x80, (*g_007BAD38), 0);
}

/* 0x003A6270, 0x64 bytes, matching. */
void func_003A6270(int x, int y, int k)
{
    func_001ABEA0(MAP_TEX, 5, x, y, 0, 0x18, 0x10, 0, k * 0x10, 0x18, 0x10, 0x80, (*g_007BAD38), 0);
}

/* 0x003A6380, 0x50 bytes, matching. Draws the cursor. */
void func_003A6380(int x, int y)
{
    func_001ABE40(MAP_TEX, 4, x, y, 0, 0x20, 0x20, M32(0xFC), (*g_007BAD38), 0);
}

/* 0x003A63D0, 0x7C bytes, matching. The TEX0 of the map file's picture `k` (uploaded on the map layer). */
u64 func_003A63D0(int k)
{
    u8 *tex = MAP_TEX + *(int *)(MAP_TEX + 8) * ((int *)(MAP_TEX + 0x10))[k * 2];
    u64 a;

    func_00106F10(tex);
    a = func_00104AC0(tex, 0x1D00, (*g_007BAD38));
    return func_00106C50(a, func_00104D00(tex, 0x3FFC, (*g_007BAD38)));
}

float sqrtf(float x);                    /* (VU0 vsqrt) */
float func_00136E00(float y, float x);   /* atan2f */
float func_00136C88(float x);            /* sinf */
float func_00136AB0(float x);            /* cosf */

/* One textured sprite of the arrow: four corners. */
typedef struct {
    u64 tag[3], tex;
    struct { u64 rgba, uv, xyz; } v[4];
} ArrowSprite;

#define ARROW_UV(u, v) ((u64)(u32)(v) << 16 | (u32)(u))
#define ARROW_LINE(y) ((y) * 640 / 480 * 448 / 512)

/* An XYZ2 value from a point in GS units, at depth `d`. */
static inline u64 arrow_xyz(int x, int y, float d)
{
    return (u64)(long long)(int)(65534.0f - d) << 32
           | ((u64)(long long)x
              | (u64)(long long)(y / *(int *)PS2_PTR(0x70000154) + 0x7FFF + 1) << 16);
}

#define SET_RGBA(q, c) ((q)->v[3].rgba = (q)->v[2].rgba = (q)->v[1].rgba = (q)->v[0].rgba = (c))

/* The point (x, y) turned by (s, c) about (cx, cy), in GS units. */
#define ARROW_TURN(px, py, x, y) \
    f = (float)cy; \
    ry = (y) - f; \
    f = (float)cx; \
    rx = (x) - f; \
    f = (float)cy; \
    v = (int)((s * rx + c * ry) + f); \
    py = ARROW_LINE(v) * 0x10 - 0xE00; \
    px = (int)((c * rx - s * ry) + (f = (float)cx)) * 0x10 + 0x7000;

/* 0x003A64A0, 0xB38 bytes, matching. Draws an arrow on the map from point `from` to point `to`
 * (0x003A6450): the head (picture 6, row `row` of 16-texel rows), the stretched shaft (picture 7)
 * and the tail (picture 8, 8 texels), turned along the line, with alpha `alpha`. */
void func_003A64A0(int from, int to, int row, int alpha)
{
    int x0, y0, x1, y1;
    float ry, rx, f;
    float s, c, a, depth;
    float t3, t2, t1, t0, r, l;
    int dx, dy, len, cx, cy, v, top;
    u64 rgba, uv0, uv1, uv2, uv3, tex;
    int ax0, ax1, ax2, ax3, ay0, ay1, ay2, ay3, bx0, bx1, bx2, bx3, by0, by1, by2, by3;
    ArrowSprite *q;

    func_003A6450(&x0, &y0, from);
    func_003A6450(&x1, &y1, to);
    dy = y1 - y0;
    dx = x1 - x0;
    len = (int)v_sqrt((float)(dx * dx + dy * dy)) - 4;
    len = len > 0x10 ? len : 0x10;
    a = func_00136E00((float)dy, (float)dx);
    a -= 1.5707964f;
    l = (float)(x0 - 8);
    r = 16.0f + l;
    t0 = (float)(y0 + 4);
    t1 = t0 + 8.0f;
    t2 = t1 + (float)(len - 0x18 > 0 ? len - 0x18 : 0);
    t3 = 16.0f + t2;
    cx = x0 + 1;
    cy = y0 + 1;
    s = func_00136C88(a);
    c = func_00136AB0(a);

    tex = func_003A63D0(6);                 /* the head */
    q = (ArrowSprite *)func_00105B40(tex, 0);
    rgba = 0x808080 | (u64)(long long)alpha << 24 | (u64)0x3F800000 << 32;
    top = row * 0x10;
    uv0 = ARROW_UV(8, top * 0x10 | 8);
    uv1 = ARROW_UV(0x108, top * 0x10 | 8);
    uv2 = ARROW_UV(8, (top + 0xF) * 0x10 | 8);
    uv3 = ARROW_UV(0x108, (top + 0xF) * 0x10 | 8);
    q->tex = tex;
    SET_RGBA(q, rgba);
    q->v[0].uv = uv0;
    q->v[1].uv = uv1;
    q->v[2].uv = uv2;
    q->v[3].uv = uv3;
    ARROW_TURN(ax2, ay2, l, t2)
    depth = 0.0f;
    q->v[0].xyz = arrow_xyz(ax2, ay2, depth);
    ARROW_TURN(bx2, by2, r, t2)
    q->v[1].xyz = arrow_xyz(bx2, by2, depth);
    ARROW_TURN(ax3, ay3, l, t3)
    q->v[2].xyz = arrow_xyz(ax3, ay3, depth);
    ARROW_TURN(bx3, by3, r, t3)
    q->v[3].xyz = arrow_xyz(bx3, by3, depth);
    func_00105BE0((u8 *)q, (*g_007BAD38));

    tex = func_003A63D0(7);                 /* the shaft */
    q = (ArrowSprite *)func_00105B40(tex, 0);
    q->tex = tex;
    SET_RGBA(q, rgba);
    q->v[0].uv = uv0;
    q->v[1].uv = uv1;
    q->v[2].uv = uv2;
    q->v[3].uv = uv3;
    ARROW_TURN(ax1, ay1, l, t1)
    q->v[0].xyz = arrow_xyz(ax1, ay1, depth);
    ARROW_TURN(bx1, by1, r, t1)
    q->v[1].xyz = arrow_xyz(bx1, by1, depth);
    q->v[2].xyz = arrow_xyz(ax2, ay2, depth);
    q->v[3].xyz = arrow_xyz(bx2, by2, depth);
    func_00105BE0((u8 *)q, (*g_007BAD38));

    tex = func_003A63D0(8);                 /* the tail */
    q = (ArrowSprite *)func_00105B40(tex, 0);
    q->tex = tex;
    SET_RGBA(q, rgba);
    q->v[0].uv = ARROW_UV(8, 8);
    q->v[1].uv = ARROW_UV(0x108, 8);
    q->v[2].uv = ARROW_UV(8, 0x88);
    q->v[3].uv = ARROW_UV(0x108, 0x88);
    ARROW_TURN(ax0, ay0, l, t0)
    q->v[0].xyz = arrow_xyz(ax0, ay0, depth);
    ARROW_TURN(bx0, by0, r, t0)
    q->v[1].xyz = arrow_xyz(bx0, by0, depth);
    q->v[2].xyz = arrow_xyz(ax1, ay1, depth);
    q->v[3].xyz = arrow_xyz(bx1, by1, depth);
    func_00105BE0((u8 *)q, (*g_007BAD38));
}

/* 0x003A7BF0, 0x14 bytes, matching. */
void func_003A7BF0(int p, u8 v)
{
    M8(0x1C9 + p) = v;
}

/* 0x003A7C10, 0x58 bytes, matching. Clears all province marks. */
void func_003A7C10(void)
{
    int p;

    for (p = 0; p < 0x19; p++) {
        func_003A78E0(p, 0x1E, 0);
        func_003A80B0(p, 0);
        func_003A80F0(p, 0);
    }
}

/* 0x003A7D90, 0xC bytes, matching. */
void func_003A7D90(void)
{
    M32(0x1AC) = 0;
}

/* 0x003A7FF0, 0xC bytes, matching. */
void func_003A7FF0(int v)
{
    M32(0x198) = v;
}

/* 0x003A8000, 0x30 bytes, matching. Province `p` without an owner. */
void func_003A8000(int p)
{
    M8(0x1B0 + p) = 0x43;
    func_003A6110(p, 0x19);
}

/* 0x003A8030, 0x64 bytes, matching. Province `p` in its owner's colours. */
void func_003A8030(int p)
{
    int f = func_0030AFF0(p);

    M8(0x1B0 + p) = func_002F6850(func_002F8F20(f));
    func_003A6110(p, func_002F9990(f));
}

/* 0x003A80A0, 0xC bytes, matching. */
void func_003A80A0(int v)
{
    M32(0x188) = v;
}

/* 0x003A80B0, 0x40 bytes, matching. */
void func_003A80B0(int p, int v)
{
    M8(0x1FB + p) = v;
    if (v == 0)
        func_003A78E0(p, (signed char)M8(0x1E2 + p), 0);
}

/* 0x003A80F0, 0x40 bytes, matching. */
void func_003A80F0(int p, int v)
{
    M8(0x214 + p) = v;
    if (v == 0)
        func_003A78E0(p, (signed char)M8(0x1E2 + p), 0);
}

/* 0x003A89B0, 0x38 bytes, matching. */
static u32 func_003A89B0(int k)
{
    return (g_0045A940 + ((u32)M32(0x180) / 5) * 8)[k];
}

#ifdef SW2E_PC
#define MAP_TEX_W ((u8 *)PS2_PTR(*(u32 *)(g_007BAC40 + 0x84)))
#else
extern u32 g_007BACC4[];   /* the map texture file (map state +0x84, reached with its own lui) */
#define MAP_TEX_W ((u8 *)g_007BACC4[0])
#endif

/* 0x003A89F0, 0xDC bytes, matching. Writes province `p`'s 8 palette entries in the map texture's CLUT:
 * its colour (table 0x0045A830 by the colour index +0x1E2) with the alpha steps of the current
 * blink frame (0x003A89B0), or alpha 0 for colour 0x1E. */
void func_003A89F0(int p)
{
    int c = (signed char)M8(0x1E2 + p);
    u8 *t = MAP_TEX_W, *tim = func_00106F10(t + *(int *)(t + 8) * *(int *)(t + 0x28));
    u32 *clut = (u32 *)(tim + *(u16 *)(tim + 0xC) + *(int *)(tim + 8));
    u32 col, a;
    int i;

    clut += func_003A60F0((p << 3) & 0xFF) & 0xFF;
    col = *(u32 *)(g_0045A830 + c * 4);
    for (i = 0; i < 8; i++) {
        if (c == 0x1E) {
            a = 0;
        } else {
            a = func_003A89B0(i);
            a <<= 24;
        }
        col = (col & 0xFFFFFF) | a;
        *clut++ = col;
    }
}

/* 0x003A8AD0, 0x28 bytes, matching. */
int func_003A8AD0(int k)
{
    return g_00459F80[M32(0x108)][k * 2];
}

/* The province range test the original inlines here. */
static inline int prov_valid_3A8B90(int p)
{
    int ok = p >= 0;

    if (ok)
        ok = p < func_0030AB90();
    return ok;
}

/* 0x003A8B90, 0x17C bytes, matching. The map step for a battle between provinces +0x78 and +0x7C (both
 * valid): step +0x1A8 0 starts (+0x188 cleared), 1 redraws the map (0x003A7C70) and clears the
 * provinces of every other owner (0x003A8000), 2 ends (+0x1AC -1). Otherwise it is reset. */
void func_003A8B90(void)
{
    int fa, fb, p;

    if (!(prov_valid_3A8B90(M32(0x78)) && prov_valid_3A8B90(M32(0x7C)))) {
        M32(0x1A8) = 0;
        M32(0x1AC) = -1;
    } else {
        fa = func_0030AFF0(M32(0x78));
        fb = func_0030AFF0(M32(0x7C));
        switch (M32(0x1A8)) {
        case 0:
            M32(0x188) = 0;
            M32(0x1A8)++;
            break;
        case 1:
            func_003A7C70();
            for (p = 0; p < func_0030AB90(); p++) {
                int f = func_0030AFF0(p);

                if (f != fa && f != fb)
                    func_003A8000(p);
            }
            M32(0x1A8)++;
            break;
        case 2:
            M32(0x1A8) = 0;
            M32(0x1AC) = -1;
            break;
        }
    }
}

/* 0x003A9010, 0x20 bytes, matching. */
void func_003A9010(int v)
{
    if (M32(0x114) != v)
        M32(0x114) = v;
}

/* 0x003A9030, 0x28 bytes, matching. */
void func_003A9030(int v)
{
    M32(0x110) = v;
    M32(0xF0) = func_003A8AD0(v);
}

/* 0x003A9060, 0xC bytes, matching. */
void func_003A9060(int v)
{
    M32(0x10C) = v;
}

/* 0x003A9070, 0x60 bytes, matching. Zooms in or out. */
void func_003A9070(int on)
{
    if (on != 0) {
        M32(0x1A0) = 1;
        func_003A5BA0();
        M32(0xFC) = 0x33;
        func_003A9010(1);
    } else {
        func_003A5BE0();
        M32(0x1A0) = 0;
        func_003A9010(M32(0x6C));
    }
}

/* 0x003A90D0, 0xC bytes, matching. */
void func_003A90D0(int v)
{
    M32(0x19C) = v;
}

/* 0x003A90E0, 0x28 bytes, matching. Alliance line `k`. */
void func_003A90E0(int k, int a, int b)
{
    ((int *)(g_007BAC40 + 0x88))[k * 2] = a;
    ((int *)(g_007BAC40 + 0x8C))[k * 2] = b;
}

/* 0x003A9110, 0x58 bytes, matching. */
void func_003A9110(void)
{
    int k, a, b;

    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &a, &b) != 0)
            func_003A90E0(k, a, b);
    }
}

/* 0x003A93A0, 0xC bytes, matching. */
void func_003A93A0(int v)
{
    M32(0xF8) = v;
}

/* 0x003A9440, 0x1C bytes, matching. */
void func_003A9440(void)
{
    func_003A5C10();
}

/* 0x003A9460, 0x14 bytes, matching. */
int func_003A9460(void)
{
    return M32(0x74) != -1;
}

/* 0x003A9480, 0x4C bytes, matching. */
int func_003A9480(int v)
{
    if (M32(0x1A0) == v)
        return 0;
    func_003A9070(v);
    M32(0x19C) = v;
    return 1;
}

/* 0x003A94D0, 0x3C bytes, matching. */
void func_003A94D0(void)
{
    if (M32(0x1A0) != 0) {
        func_003A5BE0();
        M32(0x1A0) = 0;
        M32(0x19C) = 0;
    }
}

/* 0x003A9610, 0x24 bytes, matching. */
void func_003A9610(void)
{
    func_003A80A0(0);
    func_003A7D90();
}

/* 0x003A99B0, 0x28 bytes, matching. */
void func_003A99B0(int v, int x)
{
    int t = v;

    func_003A97C0(&t, 1, x);
}

/* 0x003A99E0, 0x48 bytes, matching. */
void func_003A99E0(int v)
{
    func_003A92D0();
    func_003A80A0(0);
    func_003A9060(-1);
    M32(0x78) = v;
    M32(0x1AC) = 2;
}

/* 0x003A9AF0, 0xC bytes, matching. */
void func_003A9AF0(int v)
{
    M32(0x1A4) = v;
}

/* 0x003A9BA0, 0x78 bytes, matching. */
int func_003A9BA0(void)
{
    int v = func_0036B980(0) / 10;

    v = (v > 0 ? v : 0) > 999 ? 999 : (v > 0 ? v : 0);
    return -v;
}

/* 0x003AACB0, 0x74 bytes, matching. */
int func_003AACB0(void)
{
    int v = func_003625B0();
    int r = 0;

    switch (v) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        r = 1;
        break;
    case 3:
        r = 2;
        break;
    case 4:
        r = 2;
        break;
    }
    return r;
}

/* 0x003AB1E0, 0x14 bytes, matching. */
static u8 func_003AB1E0(int k)
{
    return g_0041BFF0[k];
}

#define SEED_3AB200 (*(u32 *)PS2_PTR(0x7000015C))    /* (scratchpad) the random seed */
#define STEP_3AB200() (SEED_3AB200 = SEED_3AB200 * 0x41C64E6D + 0x3039)
#define DRAW_3AB200() ((SEED_3AB200 >> 16) & 0xFFFF)
#define RANDOM_3AB200() (STEP_3AB200(), DRAW_3AB200())
#define MAX_3AB200(a, b) ((a) > (b) ? (a) : (b))

/* 0x003AB200, 0x2EC bytes, matching. A level drawn for region `p`: one of five from the chance bytes of
 * row func_003AAF80 (stride 7), raised by one with a chance of half the region's kind
 * (func_003ABAB0, 1 counted as 2) per draw, twice at most; then for kind 15 a value 21-50 (six per
 * level), for kinds 0-9 a value 1-20 (four per level), else 0. */
int func_003AB200(int p, int what)
{
    int kind;
    int k;
    int roll;
    int i;
    int sum;
    int lvl;
    int half;
    int v;
    int w;
    u8 *m;

    func_0036B330();
    kind = func_003ABAB0(p);
    m = func_0021A630();
    k = func_003AAF80(*(u32 *)(m + 0x1654), func_003625B0(), p);
    lvl = 0;
    STEP_3AB200();
    roll = DRAW_3AB200() % 100;
    for (i = 0, sum = 0; i < 5; i++) {
        if (roll >= sum && roll < sum + func_003AB1E0(k)) {
            lvl = i;
            break;
        }
        sum += func_003AB1E0(k);
        k += 7;
    }
    if (kind == 1)
        kind = 2;
    half = kind / 2;
    STEP_3AB200();
    if (DRAW_3AB200() % 100 < (u32)half)
        v = lvl + 1;
    else
        v = lvl;
    if (v < 4) {
        STEP_3AB200();
        lvl = DRAW_3AB200() % 100 < (u32)half ? lvl + 1 : lvl;
    } else {
        lvl = 4;
    }
    w = what & 0xFF;
    if (w == 0xF) {
        v = lvl * 6 + RANDOM_3AB200() % 6 + 0x15;
        v = MAX_3AB200(v, 0x15) > 0x32 ? 0x32 : MAX_3AB200(v, 0x15);
        return v & 0xFF;
    }
    if (w >= 0 && w < 10) {
        v = lvl * 4 + (RANDOM_3AB200() & 3) + 1;
        v = MAX_3AB200(v, 1) > 0x14 ? 0x14 : MAX_3AB200(v, 1);
        return v & 0xFF;
    }
    return 0;
}

/* 0x003AC340, 0x34 bytes, matching. */
void func_003AC340(void)
{
    func_003ABC80();
    func_003AB800();
    func_003AC220();
    func_003AAD30();
}

/* 0x003AE820, 0x1C bytes, matching. */
int func_003AE820(void)
{
    return func_00327A60();
}

/* 0x003AEC60, 0x6C bytes, matching. */
void func_003AEC60(void)
{
    int *p = func_003DB900(0xD);

    func_00380E80(PS2_ADDR(func_0030D7D0()), g_007BAE94[(*g_007BAE7C)], p[0], p[1]);
    func_001A7DC0((const char *)(g_0043C5EC), 0x80, 1);
}

/* 0x003AF1B0, 0x1C bytes, matching. */
void func_003AF1B0(void)
{
    func_0039B700();
}

/* 0x003AF1D0, 0x48 bytes, matching. */
void func_003AF1D0(void)
{
    func_002B7BA0(g_007BAE94[(*g_007BAE7C)]);
    func_001A7DC0((const char *)(g_0043C55C), 0x80, 1);
}

/* 0x003AF8D0, 0x44 bytes, matching. */
void func_003AF8D0(void)
{
    func_003986E0((*g_007BAE70), -1, g_007BAEAC, (*g_007BAE84));
    func_003A9480(1);
    func_003AE8E0(6);
}

/* Province colours, alliance lines and blinking provinces (0x003A7A10-0x003A9AE4). */

void func_003A8460(int p, int a, int b);
void func_003A86F0(int p);

/* 0x003A77C0, 0x118 bytes, matching. Writes province `p`'s 8 entries of picture 3's palette (the borders):
 * colour `c` (past 0x1F: 0x18) of the table at 0x0045A830 with the alphas at 0x0045A930 (last
 * first for colours 0x1A and 0x1F), alpha 0 for colour 0x1E. */
static void func_003A77C0(int p, int c)
{
    u8 *t;
    u8 *tim;
    u32 col;
    u32 a;
    int i;
    u32 *clut;

    t = MAP_TEX_W;
    tim = func_00106F10(t + *(int *)(t + 8) * *(int *)(t + 0x28));
    clut = (u32 *)(tim + *(u16 *)(tim + 0xC) + *(int *)(tim + 8));
    clut += func_003A60F0((p << 3) & 0xFF) & 0xFF;
    if (c >= 0x20)
        c = 0x18;
    col = *(u32 *)(g_0045A830 + c * 4);
    for (i = 0; i < 8; i++) {
        if (c == 0x1E) {
            a = 0;
        } else if (c == 0x1A || c == 0x1F) {
            a = g_0045A930[7 - i];
            a <<= 24;
        } else {
            a = g_0045A930[i];
            a <<= 24;
        }
        {
            u32 v = col;

            v &= 0xFFFFFF;
            v |= a;
            *clut++ = v;
        }
    }
}

/* 0x003A78E0, 0x128 bytes, matching. Province `p`'s colour becomes `c` (past 0x1F: 0x18; kept at
 * 0x007BAE22 + p): its 8 entries of picture 2's palette take colour c of the table at 0x0045A8B0
 * with the alphas at 0x0045A938 (alpha 0 for colour 0x1E); then its borders (func_003A77C0, with
 * 0x19 when not `mark`, or for colour 0x1E). */
void func_003A78E0(int p, int c, int mark)
{
    u8 *t;
    u8 *tim;
    u32 col;
    u32 a;
    int i;
    u32 *clut;

    t = MAP_TEX_W;
    tim = func_00106F10(t + *(int *)(t + 8) * *(int *)(t + 0x20));
    clut = (u32 *)(tim + *(u16 *)(tim + 0xC) + *(int *)(tim + 8));
    clut += func_003A60F0((p << 3) & 0xFF) & 0xFF;
    if (c >= 0x20)
        c = 0x18;
    g_007BAE22[p] = c;
    for (i = 0; i < 8; i++) {
        if (c == 0x1E) {
            a = 0;
        } else {
            a = g_0045A938[i];
            a <<= 24;
        }
        col = g_0045A8B0_col[c];
        col &= 0xFFFFFF;
        col |= a;
        *clut++ = col;
    }
    if (mark == 0)
        c = 0x19;
    if (c == 0x1E)
        c = 0x19;
    func_003A77C0(p, c);
}

/* 0x003A7A10, 0xAC bytes, matching. Every province's base colour (its owner's). */
void func_003A7A10(void)
{
    int p;

    for (p = 0; p < func_0030AB90(); p++) {
        int f, ok;

        func_003A80B0(p, 0);
        func_003A80F0(p, 0);
        f = func_0030AFF0(p);
        ok = f >= 0;
        if (ok)
            ok = f < func_0030AB90();
        if (ok)
            func_003A78E0(p, func_002F9990(f), 0);
    }
}

/* 0x003A7AC0, 0x94 bytes, matching. Every province's owner flag. */
void func_003A7AC0(void)
{
    int p;

    for (p = 0; p < func_0030AB90(); p++) {
        int f = func_0030AFF0(p);
        int ok = f >= 0;

        if (ok)
            ok = f < func_0030AB90();
        if (ok)
            func_003A6110(p, func_002F9990(f));
    }
}

/* 0x003A7B60, 0x84 bytes, matching. Every province's level mark (6 at most). */
void func_003A7B60(void)
{
    int p;

    for (p = 0; p < func_0030AB90(); p++)
        M8(0x1C9 + p) = func_0030C660(p) < 6 ? func_0030C660(p) : 6;
}

/* 0x003A7DA0, 0x70 bytes, matching. Province `p`'s colours (`all`: then every province again). */
void func_003A7DA0(int p, int all)
{
    ((signed char *)(g_007BAC40 + 0x1B0))[p] = -1;
    ((signed char *)(g_007BAC40 + 0x1B0))[p] = func_002F6850(func_002F8F20(func_0030AFF0(p)));
    if (all != 0)
        func_003A7A10();
    func_003A7AC0();
    func_003A7B60();
}

/* The map state seen as its province bytes (+0x1B0). */
typedef struct { u8 pad[0x1B0]; u8 prov[0x19]; } MapProv_3A7E10;
#ifdef SW2E_PC
#define MAP_PROV (((MapProv_3A7E10 *)g_007BAC40)->prov)
#else
extern MapProv_3A7E10 g_007BAC40_prov;   /* g_007BAC40 as one object */
#define MAP_PROV (g_007BAC40_prov.prov)
#endif

/* A force (-1: none), kept as an enum: the compiler does not fold its constants. */
typedef enum { MAP_FORCE_NONE = -1, MAP_FORCE_0 } MapForce;

/* The range test the original inlines. */
static inline int force_ok_3A7E10(MapForce f)
{
    return !(f < 0) && f < func_0030AB90();
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003A7E10, 0xBC bytes, matching. Resets the map's provinces. */
void func_003A7E10(void)
{
    int p;
    MapForce v = MAP_FORCE_NONE;
    MapForce f;

    for (p = 0; p < 0x19; p++) {
        MAP_PROV[p] = v;
        MAP_PROV[p] = 0x43;
    }
    func_003A7A10();
    func_003A7AC0();
    func_003A7B60();
    f = MAP_FORCE_0;
    if (force_ok_3A7E10(f))
        v = (MapForce)f;
    func_003A9060(v);
}
#pragma pop

/* The map state seen as its alliance lines (two ints each from +0x88; the kept copies from +4). */
typedef struct {
    u32 pad0;
    struct { int a, b; } kept[13];
    u8 pad1[0x1C];
    struct { int a, b; } line[13];
} MapLines_3A9170;
#ifdef SW2E_PC
#define MAP_LINES (((MapLines_3A9170 *)g_007BAC40)->line)
#define MAP_KEPT (((MapLines_3A9170 *)g_007BAC40)->kept)
#else
extern MapLines_3A9170 g_007BAC40_lines;   /* g_007BAC40 as one object */
#define MAP_LINES (g_007BAC40_lines.line)
#define MAP_KEPT (g_007BAC40_lines.kept)
#endif

/* 0x003A9170, 0x78 bytes, matching. Clears the alliance lines. */
#pragma push
#pragma opt_unroll_loops on
void func_003A9170(void)
{
    int k;

    for (k = 0; k < 13; k++) {
        MAP_LINES[k].a = -1;
        MAP_LINES[k].b = -1;
    }
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x003A91F0, 0xD8 bytes, matching. Keeps a copy of the alliance lines, then clears them. */
void func_003A91F0(void)
{
    int k;

    for (k = 0; k < 13; k++) {
        MAP_KEPT[k].a = MAP_LINES[k].a;
        MAP_KEPT[k].b = MAP_LINES[k].b;
    }
    func_003A9170();
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x003A92D0, 0xC4 bytes, matching. Sets them back from the kept ones. */
void func_003A92D0(void)
{
    int k;

    for (k = 0; k < 13; k++) {
        MAP_LINES[k].a = MAP_KEPT[k].a;
        MAP_LINES[k].b = MAP_KEPT[k].b;
    }
}
#pragma pop

/* 0x003A93B0, 0x84 bytes, matching. Starts a province blink. */
void func_003A93B0(int a, int b, int c)
{
    if (func_0023A760(9) != 0) {
        func_00102960(1);
        func_0023A7D0(9);
    }
    M32(0x78) = a;
    M32(0x74) = 0;
    M32(0x7C) = b;
    M32(0x80) = c;
    M32(0x1AC) = 1;
}

/* 0x003A9640, 0xC0 bytes, matching. Whether province `p` is the player's or an ally's (func_0030C250). */
int func_003A9640(int p)
{
    int k, a, b;

    if (func_00327D50() == func_0030AFF0(p))
        return 1;
    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &a, &b) != 0
            && ((a == p && func_0030C250(b) != 0) || (b == p && func_0030C250(a) != 0)))
            return 1;
    }
    return 0;
}

/* 0x003A9700, 0xB4 bytes, matching. Force `p`'s ally into `out` (its line drawn); whether it has one. */
int func_003A9700(int p, int *out)
{
    int k, a, b;

    func_00327D50();
    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &a, &b) != 0 && (a == p || b == p)) {
            if (a == p)
                *out = b;
            else
                *out = a;
            func_003A90E0(k, a, b);
            return 1;
        }
    }
    return 0;
}

/* 0x003A9A30, 0xB8 bytes, matching. Starts or stops province `p`'s blink. */
void func_003A9A30(int p, int on)
{
    int ok = p >= 0;

    if (ok)
        ok = p < func_0030AB90();
    if (!ok)
        return;
    if (on == 0) {
        func_003A78E0(p, 0x1E, 0);
        ((int *)(g_007BAC40 + 0x11C))[p] = 0;
    } else {
        if (((int *)(g_007BAC40 + 0x11C))[p] == 0)
            ((int *)(g_007BAC40 + 0x11C))[p] = 1;
        func_003A8460(p, 5, 1);
        func_003A86F0(p);
    }
}

/* 0x003A5FA0, 0xB8 bytes. Sets the map view (`a`, `b`: the cursor, `c`, `d`). */
void func_003A5FA0(int a, int b, int c, int d)
{
    M32(0x110) = 1;
    M32(0x114) = 1;
    M32(0xF8) = 0;
    M32(0xF4) = g_00459F80[M32(0x108)][3];
    M32(0xFC) = 0x80;
    M32(0x100) = 0x80;
    M32(0x104) = 0x80;
    M32(0x190) = c;
    M32(0xF0) = g_00459F80[M32(0x108)][2];
    M32(0x194) = d;
    M32(0x18C) = b;
    M32(0x188) = a;
    M32(0x1A4) = b;
    M32(0x10C) = -1;
}

void func_003A70D0(void);


extern const int g_00459F20[][2];              /* the pictures' sizes at each zoom */
extern const int g_0045A660[7][2];             /* the region marks' sizes */
typedef struct {
    u8 pad[0x1B0];
    signed char flag[0x19];              /* each province's banner ('C': none) */
    signed char label[0x19];
} MapMarks;
#define MARKS ((MapMarks *)g_007BAC40)
#define DRAW_MAP(pic, alpha)                                                    \
    func_001ABE40(MAP_TEX, pic, M32(0xF0), M32(0xF4), 0, g_00459F20[M32(0x108)][0], \
                  g_00459F20[M32(0x108)][1], alpha, M32(0xF8), 0)
static inline int on_province(int p)
{
    return p >= 0 && p < func_0030AB90();
}

/* 0x003A7360, 0x460 bytes, matching. Draws the map: the sea (picture 0, with +0x194) at the view (+0xF0,
 * +0xF4) sized by the zoom (+0x108, sizes at 0x00459F20), unless +0x1A0: the land (2, +0x188), the
 * borders (3, +0x18C, between two writes of register 0x43) and the names (1) with the seven
 * region marks (+0x1A4, sizes at 0x0045A660), the castles (+0x190: one per province, func_0030AB90
 * of them; flag 'C' at +0x1B0 has no banner; labels with +0x198; the cursor ring on +0x10C), then
 * the overlays (func_003A6FE0, func_003A70D0) and, with +0x19C, func_003A5A80. */
void func_003A7360(void)
{
    int x, y;
    int i;
    u8 *p;

    if (M32(0x194) != 0)
        DRAW_MAP(0, M32(0xFC));
    if (M32(0x1A0) != 0) {
        if (M32(0x19C) != 0)
            func_003A5A80();
        return;
    }
    if (M32(0x188) != 0)
        DRAW_MAP(2, M32(0x100));
    if (M32(0x18C) != 0) {
        p = func_001050F0();
        *(u64 *)(p + 0x10) = 0x48;
        *(u64 *)(p + 0x18) = 0x43;
        func_00105230(p, M32(0xF8));
        DRAW_MAP(3, M32(0x104));
        p = func_001050F0();
        *(u64 *)(p + 0x10) = 0x44 | (u64)0x80 << 32;
        *(u64 *)(p + 0x18) = 0x43;
        func_00105230(p, M32(0xF8));
    }
    if (M32(0x18C) != 0) {
        DRAW_MAP(1, M32(0x104));
        if (M32(0x1A4) != 0) {
            int mx, my;

            for (i = 0; i < 7; i++)
                if (func_003A62E0(i, &mx, &my) != 0)
                    func_001ABE40(MAP_TEX, i + 0x26, mx, my, 0, g_0045A660[i][0], g_0045A660[i][1],
                                  M32(0x104), M32(0xF8), 0);
        }
    }
    if (M32(0x190) != 0) {
        for (i = 0; i < func_0030AB90(); i++) {
            func_003A6060(&x, &y, i);
            if (MARKS->flag[i] != 'C')
                func_003A61F0(x, y, i);
            func_003B3970(x, y, M32(0xF8), MARKS->flag[i]);
            if (M32(0x198) != 0) {
                if (MARKS->flag[i] != 'C')
                    func_003A6270(x, y - 0x10, MARKS->label[i]);
            }
            if (on_province(M32(0x10C)) && M32(0x10C) == i && MARKS->flag[i] != 'C')
                func_003A6380(x - 4, y - 4);
        }
    }
    func_003A6FE0();
    func_003A70D0();
    if (M32(0x19C) != 0)
        func_003A5A80();
}

/* 0x003A70D0, 0x288 bytes, matching. The animated marks of a move between provinces +0x78 and +0x7C (frame
 * +0x74 / 5, 20 frames of 0x28 bytes at 0x0045ADA0, the other set when +0x80 is 0): a marker on the
 * target (picture 9), rings around the start (0xA, 0x48 square) and the target (0xB 0x38, 0xC
 * 0x28), each a row of its strip with its alpha, and the path (func_003A64A0). */
void func_003A70D0(void)
{
    int *m = &M32(0x74);
    int from, to, fx, fy, tx, ty;
    const int *f;
    int k;

    if (M32(0x74) == -1)
        return;
    from = m[1];
    to = m[2];
    k = M32(0x74) / 5 % 20;
    f = g_0045ADA0[m[3] ? 0 : 1][k].v;
    func_003A6060(&fx, &fy, from);
    func_003A6060(&tx, &ty, to);
    if (f[8] != -1)
        func_001ABE40(MAP_TEX, 9, tx, ty, 0, 0x18, 0x18, f[9], M32(0xF8), 0);
    if (f[0] != -1)
        func_001ABEA0(MAP_TEX, 0xA, fx - 0x1A, fy - 0x14, 0, 0x48, 0x48, 0, f[0] * 0x48, 0x48, 0x48, f[1], M32(0xF8), 0);
    if (f[2] != -1)
        func_001ABEA0(MAP_TEX, 0xB, tx - 0x13, ty - 0xF, 0, 0x38, 0x38, 0, f[2] * 0x38, 0x38, 0x38, f[3], M32(0xF8), 0);
    if (f[4] != -1)
        func_001ABEA0(MAP_TEX, 0xC, tx - 7, ty - 7, 0, 0x28, 0x28, 0, f[4] * 0x28, 0x28, 0x28, f[5], M32(0xF8), 0);
    if (f[6] != -1)
        func_003A64A0(from, to, f[6], f[7]);
}

extern const struct { int r, g, b; } g_0045B4F0;     /* the colour provinces blink to */
#define BLINK_STEP (*(u32 *)(g_007BAC40 + 0x118))    /* 0-0x3F */

/* 0x003A8130, 0x110 bytes, matching. Moves colour (r, g, b) towards the blink's (0x0045B4F0) by the map's
 * blink step +0x118 (0-0x3F: up to 0x20, then back) / 32. */
static void func_003A8130(int *r, int *g, int *b)
{
    if (BLINK_STEP < 0x20) {
        *r += BLINK_STEP * (g_0045B4F0.r - *r) >> 5;
        *g += BLINK_STEP * (g_0045B4F0.g - *g) >> 5;
        *b += BLINK_STEP * (g_0045B4F0.b - *b) >> 5;
    } else {
        *r += (0x40 - BLINK_STEP) * (g_0045B4F0.r - *r) >> 5;
        *g += (0x40 - BLINK_STEP) * (g_0045B4F0.g - *g) >> 5;
        *b += (0x40 - BLINK_STEP) * (g_0045B4F0.b - *b) >> 5;
    }
}

/* 0x003A8240, 0x160 bytes, matching. Writes province `p`'s border palette (picture 3) with its colour moved
 * towards the blink's (func_003A8130), with the alphas of func_003A77C0. */
void func_003A8240(int p)
{
    int c = (signed char)g_007BAE22[p];
    u8 *t = MAP_TEX_W, *tim = func_00106F10(t + *(int *)(t + 8) * *(int *)(t + 0x28));
    u32 *clut = (u32 *)(tim + *(u16 *)(tim + 0xC) + *(int *)(tim + 8));
    int r;
    int i;
    u32 a;
    u32 col;
    int g;
    int b;

    clut += func_003A60F0((p << 3) & 0xFF) & 0xFF;
    col = *(u32 *)(g_0045A830 + c * 4);
    r = col & 0xFF;
    g = col >> 8 & 0xFF;
    b = col >> 16 & 0xFF;
    func_003A8130(&r, &g, &b);
    col = r | (b << 16 | g << 8);
    for (i = 0; i < 8; i++) {
        if (c == 0x1E) {
            a = 0;
        } else if (c == 0x1A || c == 0x1F) {
            a = g_0045A930[7 - i];
            a <<= 24;
        } else {
            a = g_0045A930[i];
            a <<= 24;
        }
        col &= 0xFFFFFF;
        col |= a;
        *clut++ = col;
    }
}

/* 0x003A83A0, 0xC0 bytes, matching. Province `p`'s border colour: the base colour (0x0045A894) moved
 * towards colour `c` (0x0045A8B0) by the province's fade (0x007BAD5C, percent). */
static int func_003A83A0(int p, int c)
{
    u32 to = *(u32 *)(g_0045A8B0 + c * 4);
    int f = g_007BAD5C[p];
    u32 base = *(u32 *)g_0045A894;
    u32 r = base & 0xFF;
    u32 g = base >> 8 & 0xFF;
    u32 b = base >> 16 & 0xFF;

    r -= (u32)(f * (r - (to & 0xFF))) / 100;
    g -= (u32)(f * (g - (to >> 8 & 0xFF))) / 100;
    b -= (u32)(f * (b - (to >> 16 & 0xFF))) / 100;
    return r | (b << 16 | g << 8);
}

/* The 8 palette entries of province p in picture `pic` of the map's pack (CLUT of the TIM2,
 * position from func_003A60F0), from the texture file's own symbol 0x007BACC4 (map state +0x84). */
static inline u32 *province_clut(int pic, int p)
{
    u8 *f = MAP_TEX_W;
    u8 *info = func_00106F10(f + *(int *)(f + 8) * *(int *)(f + 0x10 + pic * 8));
    u8 *clut = info + *(u16 *)(info + 0xC) + *(int *)(info + 8);

    return (u32 *)(clut + (func_003A60F0((u32)(p << 3) & 0xFF) & 0xFF) * 4);
}

/* 0x003A8460, 0x288 bytes, matching. On the map screen (func_003B5E90 state 7): province p's colour becomes
 * c (past 0x1F: 0x18; kept at 0x007BAE22 + p): its 8 entries of the land picture's palette take
 * colour c of the table at 0x0045A8B0 with the alphas at 0x0045A938 scaled by its fade (0-100,
 * 0x007BAD5C + 4p); then func_003A77C0 (with 0x19 when not `mark`, or for colour 0x1E). */
#pragma push
#pragma opt_unroll_loops on
void func_003A8460(int p, int c, int mark)
{
    u32 *e, rgb, a;
    u32 *fade;
    int i;

    if (*(int *)(func_003B5E90() + 4) != 7)
        return;
    e = province_clut(2, p);
    if (c >= 0x20)
        c = 0x18;
    g_007BAE22[p] = c;
    func_003A83A0(p, c);
    fade = (u32 *)&g_007BAD5C[p];
    for (i = 0; i < 8; i++) {
        a = g_0045A938[i] * *fade / 100;
        a <<= 24;
        rgb = g_0045A8B0_col[c];
        rgb &= 0xFFFFFF;
        rgb |= a;
        e[i] = rgb;
    }
    if (mark == 0)
        c = 0x19;
    if (c == 0x1E)
        c = 0x19;
    func_003A77C0(p, c);
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x003A86F0, 0x2B4 bytes, matching. Fades province p's borders in (picture 3's palette): while its fade
 * (0x007BAD5C + 4p) runs, its colour is set again (func_003A8460 with 5) and its 8 entries take
 * func_003A83A0's colour with the alphas at 0x0045A930 (last first) scaled by the fade, which
 * steps up to 100. */
void func_003A86F0(int p)
{
    int c = (signed char)g_007BAE22[p];
    u32 *e, rgb, a;
    u32 *fade;
    int i;

    if (*(int *)(func_003B5E90() + 4) != 7)
        return;
    e = province_clut(3, p);
    fade = (u32 *)&g_007BAD5C[p];
    if (*fade != 0) {
        func_003A8460(p, 5, 1);
        rgb = (u32)func_003A83A0(p, c);
        for (i = 0; i < 8; i++) {
            a = g_0045A930[7 - i] * *fade / 100;
            a <<= 24;
            rgb &= 0xFFFFFF;
            rgb |= a;
            e[i] = rgb;
        }
        *fade = *fade + 1;
        if (*fade >= 100)
            *fade = 100;
    }
}
#pragma pop
