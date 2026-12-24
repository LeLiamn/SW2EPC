/*
 * emp_relations.c - Empire screen pieces between 0x003E0290 and 0x003E1258: the after-battle
 * reward cards (state func_0021A630: cards from +0x13E4, 0x24 bytes each, their windows from
 * +0x13E4 too, 0x14 bytes each) and the force relations list (state at 0x007BF680: the force,
 * position, cursor, top line, count and the list of other forces). Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#else
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#endif
#define SW2E_FILE_EMP_RELATIONS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"
typedef unsigned long long u64;

typedef struct {
    short x0, y0, w0, h0;
    short x1, y1, w1, h1;
    u8 alpha0, alpha1;
    u8 frames;
    u8 timer;
} WindowAnim;

/* The relations list. */
extern struct {
    int a;
    int force;
    int x, y;
    int z;
    int w;
    int flag;
    short cursor, top;
    short count, shown;
    u8 list[0x19];
} g_007BF680;

#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0;
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
extern int g_0056CCA4[4];                /* the text colours */
extern float g_0056CCC0[], g_0056CCC4[]; /* the text size */
extern char g_0045C588[], g_0045C598[];
extern short g_0045C590[];                

#define FONT_COLOUR(c) (g_0056CCA4[0] = g_0056CCA4[1] = g_0056CCA4[2] = g_0056CCA4[3] = (c))
#define FONT_SIZE(s) (g_0056CCC0[0] = (s), g_0056CCC4[0] = (s))

u8 *func_0021A630(void);
void func_003DFD80(int k, int a, int b, int x, int y, int c, u8 *d, u8 *e);
int func_001204B0(char *buf, const char *fmt, ...);
void func_002C7310(int x, int y, int a, int w, int h, int b, int c);
void func_00287A10(int a, int b, int c, int x, int y, int d);
void func_00286420(int a, int b, int c, int d, int e, int f, u8 *g, int sel);
void func_002CFF20(int a, int b, int x, int y, int w, int h, int c, u8 *d, int p8, int p9);

/* 0x003E0290, 0x90 bytes, matching. Draws the player's item card. */
void func_003E0290(void)
{
    u8 *p = func_0021A630();
    int k;
    u8 *c = p + 0x1384;

    k = func_003294A0(*(int *)(p + 0x1C));
    if (k < 4) {
        func_0019FBC0(k);
        func_003DFD80(k, *(int *)(p + 0x38), *(int *)(p + 0x34), 0x96, 0x4E, 0,
                      p + *(int *)(p + 0x1C) * 0x24 + 0x1B10, c);
    }
}

/* 0x003E0320, 0x130 bytes, matching. The cards come in (three per row). */
void func_003E0320(int k)
{
    u8 *p = func_0021A630();
    u8 *e = p + 0x13E4;
    int i;
    u8 *c;
    WindowAnim *w;

    switch (k) {
    case 1:
        i = 0;
        if (0 < *(int *)(e + 0x1F8)) {
            c = e;
            w = (WindowAnim *)e;
            do {
                if (*(int *)(c + 0xD0) != 0) {
                    int x = i % 3 * 0x9E + 0x66;
                    int y;

                    w->x0 = x;
                    y = i / 3 * 0x5E + 0x83;
                    w->y0 = y; w->w0 = 0; w->h0 = 0;
                    w->x1 = x; w->y1 = y; w->w1 = 0; w->h1 = 0;
                    w->frames = 0; w->timer = 0;
                    w->alpha0 = 0x80; w->alpha1 = 0x80;
                    w->x1 = x - 0x4C; w->y1 = y - 0x1C; w->w1 = 0x98; w->h1 = 0x38;
                    w->alpha1 = 0x80;
                    w->frames = 0xF;
                }
                i++;
                c += 0x24;
                w++;
            } while (i < *(int *)(e + 0x1F8));
        }
        break;
    }
}

/* 0x003E0450, 0xA4 bytes, matching. The screen's title and the gold. */
void func_003E0450(void)
{
    u8 *p = func_0021A630();
    char buf[32];

    func_001ABE40(PS2_LOADP(u8 *, (p + 0x24)), 0xF, 0x144, 0x20, 0, -1, -1, 0x80, 0, 0);
    func_001204B0(buf, g_0045C588, *(int *)(p + 0x1AEC));
    TEXT_AT(16.0f, buf, 0x1A4, 0x20, 0, 0, 6);
    func_003B5480(0xFC, 0x2E, 0, 0x200, 0x80, 0);
}

/* 0x003E0500, 0x230 bytes. Draws officer `o`'s card (two values) at (x, y). */
void func_003E0500(int o, int a, int b, int x, int y)
{
    char buf[32];
    u8 *r, *h;
    int c;

    func_002C7310(x, y, 0, 0x9C, 0x44, 0x80, 0);
    r = ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0))) + func_002F27D0(o) * 0x2C;
    c = r[6];
    h = func_001A93A0(x + 3, y - 0x1E, 0, 0x28, 0x2D, 0x80, 0, 0);
    func_001A9B30(h, c, 0);
    func_001AA2C0(h, 0);
    func_0019B170(buf, ((u16 *)r)[0], ((u16 *)r)[1]);
    FONT_COLOUR(6);
    FONT_SIZE(16.0f);
    func_00146B40((const unsigned char *)(buf), x + 0x10, y + 0xD, 0x7A, 0x10, 0, 0);
    FONT_SIZE(16.0f);
    FONT_COLOUR(5);
    func_003B55A0(x + 0x18, y + 0x1E, 0, 0);
    func_001204B0(buf, g_0045C588, a);
    TEXT_AT(16.0f, buf, x + 0x50, y + 0x1E, 0, 0, 6);
    func_002D67E0(8, x + 0x18, y + 0x2F, 0, 0, 0x80);
    func_001204B0(buf, g_0045C588, b);
    TEXT_AT(16.0f, buf, x + 0x50, y + 0x2E, 0, 0, 6);
}

/* 0x003E0730, 0x1E0 bytes, matching. Draws the reward screen. */
void func_003E0730(void)
{
    u8 *p = func_0021A630();
    u8 *e = p + 0x13E4, *sel = e + *(int *)(p + 0x1638) * 8 + 0x208;
    int step, i;
    short pos[4];
    u8 alpha;

    func_003E0450();
    if (*(int *)(e + 0x204) < 3) {
        for (i = 0; i < *(int *)(e + 0x1F8); i++) {
            u8 *c = e + i * 0x24;

            func_003E0500(*(int *)(c + 0xBC), *(int *)(c + 0xC0), *(int *)(c + 0xC4),
                          i % 3 * 0x9E + 0x18, i / 3 * 0x5E + 0x58);
        }
    }
    step = *(int *)(e + 0x204);
    if (step >= 3 && step < 7)
        func_00287A10(*(int *)(e + 0x1FC), *(int *)sel, *(int *)(sel + 4), 0xEC, 0x20, 0);
    if (*(int *)(p + 0x1654) == 0 && *(int *)(e + 0x200) != 0
        && (u32)(*(int *)(e + 0x204) - 1) < 2) {
        for (i = 0; i < *(int *)(e + 0x1F8); i++) {
            if (*(int *)(e + i * 0x24 + 0xD0) != 0) {
                func_001AE550(1.0f, (WindowAnim *)(e + i * 0x14), pos, &alpha, 0);
                func_001ABE40(PS2_LOADP(u8 *, (p + 0x24)), 0, pos[0], pos[1], 0, pos[2], pos[3], 0x80, 2, 0);
            }
        }
    }
}

/* 0x003E0910, 0x138 bytes, matching. The two choice buttons and the description box. */
void func_003E0910(void)
{
    u8 *p = func_0021A630();
    u8 *b = p + 0x115C;
    u8 *t = p + 0x137C;
    u8 *s;
    int i;

    for (i = 0; i < 2; i++) {
        int on = *(int *)(t + 4) == i;

        if (i == 0)
            s = b + 0x3C;
        else if (i == 1)
            s = b + *(int *)(p + 0x1C) * 0x14 + 0x1CC;
        func_00286420(*(int *)(p + 0x28), *(int *)(p + 0x2C), *(int *)(p + 0x20), 0xC,
                      g_0045C590[i], 0, s, on);
    }
    if (*(int *)(t + 4) == 0)
        s = b + 0x3C;
    else if (*(int *)(t + 4) == 1)
        s = b + *(int *)(p + 0x1C) * 0x14 + 0x1CC;
    func_002CFF20(*(int *)(p + 0x28), *(int *)(p + 0x2C), 0x114, 0x4E, 0xDC, 0xD6, 0, s, 0, 0);
}

/* 0x003E0AE0, 0x1A8 bytes, matching. Lists the forces the force has relations with and marks the map. */
void func_003E0AE0(void)
{
    int k, n = 0, prov;

    for (k = 0; k < 0x19; k++) {
        if (func_002F8CB0(k) != 0 && k != g_007BF680.force && func_002F9C90(g_007BF680.force, k) != 0) {
            g_007BF680.list[n] = k;
            n++;
        }
    }
    g_007BF680.count = n;
    g_007BF680.shown = n < 7 ? n : 7;
    func_003A7C10();
    for (prov = 0; prov < func_0030AB90(); prov++) {
        int f = func_0030AFF0(prov), r = func_002F9C90(g_007BF680.force, f);

        if (f == g_007BF680.force)
            func_003A78E0(prov, 0x1A, 1);
        else if (r == 1)
            func_003A78E0(prov, 0x1C, 1);
        else if (r == 2)
            func_003A78E0(prov, 0x1D, 1);
        else if (r == 3)
            func_003A78E0(prov, 0x1B, 1);
        else if (r == 0)
            func_003A8000(prov);
    }
    func_003E0A50();
    func_003A80A0(1);
    func_003A9010(0);
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003E0C90, 0xA8 bytes, matching. Opens the relations list of force `f`. */
void func_003E0C90(int a, int f)
{
    int k;

    g_007BF680.a = a;
    g_007BF680.force = f;
    g_007BF680.x = 8;
    g_007BF680.y = 0x50;
    g_007BF680.z = 0;
    g_007BF680.w = 0xC0;
    g_007BF680.flag = 1;
    g_007BF680.cursor = 0;
    g_007BF680.top = 0;
    for (k = 0; k < 0x19; k++)
        ((signed char *)&g_007BF680)[k + 0x24] = -1;     /* list[k]: none */
    func_003E0AE0();
}
#pragma pop

/* 0x003E0D40, 0x128 bytes, matching. The legend. */
void func_003E0D40(void)
{
    int i, y, v, u, y2;

    func_002C7310(-0x10, 0x108, 0, 0x84, 0x40, 0x80, 1);
    for (i = 0, y = 0x10A, v = 0, u = 0, y2 = 0x10C; i < 3; i++, y += 0x14, v += 0x14, u += 0x10, y2 += 0x14) {
        func_001ABEA0(func_0030D7D0(), 300, 0x18, y, 0, 0x38, 0x14, 0, v + 0x28, 0x38, 0x14, 0x80, 1, 0);
        func_001ABEA0(func_0030D7D0(), 0x128, 0x54, y2, 0, 0x10, 0x10, 0, u, 0x10, 0x10, 0x80, 1, 0);
    }
}

/* 0x003E0E70, 0xC0 bytes, matching. A relation's mark (1, 2, 3). */
void func_003E0E70(int k, int x, int y, int a, int b, int p5)
{
    int s;

#ifdef SW2E_PC
    s = 0;                               /* the original leaves it unset for other kinds */
#endif
    if (k == 1)
        s = 0x12A;
    else if (k == 2)
        s = 0x129;
    else if (k == 3)
        s = 299;
    func_001ABE40(func_0030D7D0(), s, x, y, a, -1, -1, b, p5, 0);
}

/* 0x003E0F30, 0x328 bytes, matching. Draws the relations list. */
void func_003E0F30(void)
{
    int i;
    char buf[16];
    u64 *pk;
    char *list;
    int cnt;
    int x;
    int y;
    int f;
    int n;
    u32 r;
    int xx;

    cnt = g_007BF680.count;
    x = g_007BF680.x;
    y = g_007BF680.y;
    list = (char *)g_007BF680.list;
    if (g_007BF680.shown < cnt)
        n = g_007BF680.shown;
    else
        n = cnt;
    if ((u8)(g_007BF680.shown < cnt))
        func_001A3460(x + 0xC0, y - 0x10, g_007BF680.z, g_007BF680.w, 0x9E, 0x80, cnt, 7,
                      g_007BF680.top - g_007BF680.cursor, g_007BF680.flag);
    FONT_SIZE(16.0f);
    for (i = 0; i < n; i++, y += 0x12) {
        f = list[i + (g_007BF680.top - g_007BF680.cursor)];
        r = func_002F9C90(g_007BF680.force, f);
        func_003E0E70(r, x, y, g_007BF680.z, 0x80, g_007BF680.flag);
        if (g_007BF680.cursor == i)
            func_002C7A30(x, y, g_007BF680.z, 0xC0, 0x10, 0, g_007BF680.flag);
        g_0056CCA4[0] = 6;
        xx = x + 0x10;
        g_0056CCA4[1] = 6;
        g_0056CCA4[2] = 6;
        g_0056CCA4[3] = 6;
        FONT_SIZE(16.0f);
        func_00146B40((const unsigned char *)(func_002F8DB0(f)), xx, y, 0x48, 0x10,
                      g_007BF680.flag, 0);
        FONT_SIZE(16.0f);
        g_0056CCA4[0] = 5;
        g_0056CCA4[1] = 5;
        g_0056CCA4[2] = 5;
        g_0056CCA4[3] = 5;
        if (r == 1) {
            xx = x + 0x60;
            func_001ABEA0(func_0030D7D0(), 300, xx, y - 2, 0, 0x38, 0x14, 0, 0, 0x38, 0x14, 0x80, 1, 0);
            xx = x + 0x9C;
            func_001204B0(buf, g_0045C598, func_002F9D50(g_007BF680.force, f));
            TEXT_AT(16.0f, buf, xx, y, g_007BF680.flag, 0, 6);
        }
    }
    pk = (u64 *)(func_001050F0());
    pk[2] = 0x8000000044ULL;
    pk[3] = 0x43;
    func_00105230((unsigned char *)(pk), g_007BF680.flag);
    func_003E0D40();
}
