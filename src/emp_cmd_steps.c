/*
 * emp_cmd_steps.c - the Empire commands' step handlers and their drawers (parts of 0x00380810-
 * 0x0038BA98): each command menu `m` (+0x08 its kind, +0x68C the current entry, +0x690 the step,
 * entries of 0x184 bytes from +0x80) runs a notice step 0, a message step 1 and a window step 2.
 * Also the selection list (0x007B9E58) and a few value drawers. Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
/* The original callers here pass the floats last (same registers: a0-a3 then f12..). */
#define SW2E_OWN_PROTO_func_002C4F40
#define SW2E_OWN_PROTO_func_001A85D0
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#else
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#endif
#define SW2E_FILE_EMP_CMD_STEPS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#ifndef SW2E_PC
#define func_001A85D0 func_001A85D0_draw   /* the original callers here pass the floats last */
#endif
#include "sw2e_draw.h"
#ifndef SW2E_PC
#undef func_001A85D0
void func_001A85D0(int x, int y, int z, int a, int b, int c, int layer, float v, float lo, float hi);
#define GAUGE_AT(v, lo, hi, x, y, z, a, b, c, l) func_001A85D0(x, y, z, a, b, c, l, v, lo, hi)
#else
#define GAUGE_AT(v, lo, hi, x, y, z, a, b, c, l) func_001A85D0(v, lo, hi, x, y, z, a, b, c, l)
#endif

extern char g_00459540[];
extern char g_00459578[];                /* "%d" style format of the soldiers */
extern int g_00459650[0xB][4];
extern u8 g_00459724[][0x18];            /* the selection list layouts (+0 count, +4 x, +6 y) */
extern int g_00417650[];
extern u8 g_007B9E58[];
extern u8 g_00459598[], g_004595A8[];      /* page width steps */
extern u8 g_007B9F40[];                  /* the turn's commands */
#ifdef SW2E_PC
extern u8 g_007B9E59, g_007B9E5A;
#else
extern u8 g_007B9E59[], g_007B9E5A[];   /* reached by lui/addiu */
#define g_007B9E59 (g_007B9E59[0])
#define g_007B9E5A (g_007B9E5A[0])
#endif
extern u8 g_007B9E5C[];
extern u8 g_007B9E5B[];        /* the selected entry, the bar style */
extern u8 g_007B9E5D[];                  /* its entries' availability */
extern int g_0045D898[];                 /* the scene (reached by lui/addiu here) */
extern int g_007B9F30[], g_007B9F34[], g_007B9F38[], g_007B9F3C[];   /* the value animation: on, sound, frame, frames */

/* The selection list (0x007B9E58) seen as a structure: +5 its entries' availability. */
typedef struct {
    u8 head[5];
    u8 avail[0x20];
} SelList;
#define SEL ((SelList *)g_007B9E58)

#define STEP(m) (*(int *)((m) + 0x690))
#define ENTRY(m) ((m) + *(int *)((m) + 0x68C) * 0x184)
#define E32(m, o) (*(int *)(ENTRY(m) + (o)))
#define LAYOUT_COUNT() (*(int *)g_00459724[(*g_007B9E58)])
extern u8 g_00459720[][0x18], g_00459728[][0x18], g_0045972A[][0x18];            /* = g_00459724 - 4 (the layouts seen from their start) */
#define LAYOUT_COUNT2() (*(int *)(g_00459720[(*g_007B9E58)] + 4))

void func_0037FD50(int a, int x, int y, int o);
void func_00381CA0(int a, int x, int y, int k, int b);
void func_001204B0(char *buf, char *fmt, ...);
char *func_00120928(char *to, const char *from);          /* strcpy */
void func_002CD780(int v, int a, int x, int y, int b, int w, int h, int c, int p8);
int func_00382620(int k);
int func_00330650(int k);
void func_0038B5C0(void);

/* 0x00380810, 0xBC bytes, matching. Draws officer `o` with value func_0030B090 raised by `d` (at most
 * func_0030ACE0), then puts it back. */
void func_00380810(int a, int x, int y, int o, int d)
{
    int v = func_0030B090(o);
    int t = v + d;

    func_0030B030(o, func_0030ACE0(o) < t ? func_0030ACE0(o) : t);
    func_0037FD50(a, x, y, o);
    func_0030B030(o, v);

}

/* 0x003808D0, 0xBC bytes, matching. The same with func_0030AD80. */
void func_003808D0(int a, int x, int y, int o, int d)
{
    int v = func_0030AD80(o);
    int t = v + d;

    func_0030ADC0(o, func_0030AE80(o) < t ? func_0030AE80(o) : t);

    func_0037FD50(a, x, y, o);
    func_0030ADC0(o, v);
}

/* 0x00380990, 0xA4 bytes, matching. Draws officer `o`'s gauge (func_002F3770 out of 10000). */
void func_00380990(int a, int o, int x, int y)
{
    int ok = 0;
    float v = 0.0f;

    if (o >= 0 && o < 0x19F)
        ok = 1;
    if (ok)
        v = (float)func_002F3770(o) / 10000.0f;
    GAUGE_AT(v, 0, 1.0f, x, y, 0, 2, 0, 0x5C, 1);
}

/* 0x00381FF0, 0xC4 bytes, matching. Draws an item row (`sel`: highlighted). */
void func_00381FF0(int a, int x, int y, int item, int sel)
{
    if (sel != 0)
        func_002C8500(x, y, 0, 0x96, 0x18, 0x80, 1);
    else
        func_002C80A0(x, y, 0, 0x96, 0x18, 0x80, 1);
    func_003B5820(item, x + 10, y, 0, 0x80, 1);
    func_00381CA0(a, x + 0x2C, y, item, 0);
}

/* 0x00382310, 0x9C bytes, matching. */
void func_00382310(int a, int v, int w)
{
    char buf[16];

    func_003B5480(0x158, 0x2E, 0, 200, 0x80, 1);
    func_001204B0(buf, g_00459540, v);
    TEXT_AT(16.0f, buf, 0x178, 0xE, 1, 0, 6);
    func_003B53C0(0x1AC, 8, 0, 0x80, 1, w);
}

/* 0x00382590, 0x90 bytes, matching. */
void func_00382590(u8 *t, int v)
{
    func_002CD780(v, 0, 0x1E2, 0x23, 0, 0xC, 0xC, 0x80, 1);
    func_001ABEA0(t, 7, 0x1E2, 0x1D, 0, 0x80, 0x18, 0, 0xd8, 0x80, 0x18, 0x80, 1, 0);
}

/* 0x00382690, 0xD8 bytes, matching. */
void func_00382690(int x, int y, int a, int w, int h, int b, int k)
{
    u8 *t = g_0045D898[0] == 0x13 ? func_00365480() : func_0030D7E0();

    if (t != 0)
        func_001ABE40(t, func_00382620(k), x, y, a, w, h, 0x80, b, 0);
}

/* 0x00383D70, 0x8 bytes, matching. Restarts a slide (time +0x24 = 0). */
void func_00383D70(u8 *p)
{
    *(int *)(p + 0x24) = 0;
}

/* 0x00383D80, 0x7C bytes, matching. Moves a slide's time (+0x24) on by 1.2 up to its end (+0x2C); with
 * bit 0 of +0 set it loops back to 0 past the end. */
void func_00383D80(u8 *p)
{
    if ((*(u32 *)p & 1) != 0) {
        *(float *)(p + 0x24) = *(float *)(p + 0x24) + 1.2f;
        if (*(float *)(p + 0x2C) < *(float *)(p + 0x24))
            *(float *)(p + 0x24) = 0;
    } else {
        if (!(*(float *)(p + 0x2C) < *(float *)(p + 0x24)))
            *(float *)(p + 0x24) = *(float *)(p + 0x24) + 1.2f;
    }
}

u32 func_0037DA70(int o);

/* 0x00382620, 0x68 bytes, matching. The picture of mark k (func_0037DA70): kept up to 0x21, 0x33-0x38 move
 * down by 0x11, 0x30 becomes 0x28, the others 0. */
int func_00382620(int k)
{
    int i = func_0037DA70(k);

    if (i <= 0x21)
        return i;
    if (i >= 0x33 && i <= 0x38)
        i = i - 0x11;
    else if (i == 0x30)
        i = 0x28;
    else
        i = 0;
    return i;
}

/* 0x00383880, 0x28 bytes, matching. Picture 0xDB + i of `pack` (a mark), with its layer before its alpha. */
void func_00383880(int pack, int i, int x, int y, int z, int w, int h, int layer, int alpha)
{
    func_001ABE40((u8 *)PS2_PTR(pack), i + 0xDB, x, y, z, w, h, alpha, layer, 0);
}

/* 0x00383AF0, 0x14 bytes, matching. A width step of page `k` (bytes at 0x00459598). */
int func_00383AF0(int k)
{
    return g_00459598[k];
}

/* 0x00383B10, 0x14 bytes, matching. The number of text lines of page `k` (bytes at 0x004595A8). */
int func_00383B10(int k)
{
    return g_004595A8[k];
}

/* 0x00383B30, 0x7C bytes, matching. */
int func_00383B30(int k)
{
    int v = 0x395;

    switch (k) {
    case 0:
        v = 0x359;
        break;
    case 1:
        v = 0x35E;
        break;
    case 2:
        v = 0x363;
        break;
    case 3:
        v = 0x368;
        break;
    case 4:
        v = 0x36D;
        break;
    case 5:
        v = 0x372;
        break;
    case 6:
        v = 0x377;
        break;
    case 7:
        v = 0x37F;
        break;
    case 8:
        v = 0x387;
        break;
    case 9:
        v = 0x38E;
        break;
    case 10:
        break;
    }
    return v;
}

/* 0x00387A10, 0xAC bytes. */
void func_00387A10(int k, int unused, u8 b)
{
    if (k < 0xB)
        func_001ABE40(func_00365470(), k + 0x11, g_00459650[k][0], g_00459650[k][1], 0,
                      g_00459650[k][2], g_00459650[k][3], b, unused, 0);
}

/* 0x00388140, 0xBC bytes. Opens the selection list window `k`. */
void func_00388140(int k)
{
    int r[5];

    r[1] = 0x58;
    r[0] = 0;
    r[4] = 0x80;
    r[2] = *(short *)g_00459728[(*g_007B9E58)] + 0x10;
    r[3] = *(short *)g_0045972A[(*g_007B9E58)];
    func_003DC090(g_00417650[k], r);
    func_003DC0E0(g_00417650[k], 1, LAYOUT_COUNT());
}

/* 0x003882C0, 0x80 bytes. Sets the entries' availability. */
void func_003882C0(int *v)
{
    int j;

    for (j = 0; j < *(int *)((u8 *)g_00459720 + SEL->head[0] * 0x18 + 4); j++)
        (g_007B9E58 + 5)[j] = *v++;
}

/* 0x003886D0, 0x34 bytes, matching. Whether the selection list's window is still moving (0x003DC2D0). */
int func_003886D0(void)
{
    return func_003DC2D0(g_00417650[(*g_007B9E58)]);
}

/* 0x00388710, 0x29C bytes, matching. Draws the selection list: per entry (from y 0x58, 0x1A apart; +4
 * after entry 4 in layout 0, +8 after entry 2 in layout 5, the last at 0x130 in layouts 0 and 3)
 * the cursor bar on the selected entry once the window stands (0x002C6040, or 0x002C65C0 while
 * +0x5C is set), then the entry (0x00388340, style +0 of the layout: 0 after entry 3 in layout
 * 3, 2 for entries 3 and 4 in layout 0; style 4's entry 2 only with 0x00327A60). */
void func_00388710(void)
{
    int ok;
    int r[8];
    int k;
    int n;
    int yy;
    int style;
    int lx;
    int y;
    int ly;
    int x;
    int sel;

    sel = (*g_007B9E58);
    n = *(int *)g_00459724[sel];
    lx = *(short *)g_00459728[sel];
    ly = *(short *)g_0045972A[sel];
    k = 0;
    if (n > 0) {
        y = 0x58;
        do {
            func_003DC180(g_00417650[(*g_007B9E58)], k, r);
            x = r[0];
            sel = (*g_007B9E58);
            style = *(int *)g_00459720[sel];
            yy = y;
            if (sel == 0 && k >= 5)
                yy = y + 4;
            if (sel == 5 && k >= 3)
                yy += 8;
            if ((sel == 0 || sel == 3) && k == n - 1)
                yy = 0x130;
            if (sel == 3 && k > 3)
                style = 0;
            if (sel == 0 && k == 3)
                style = 2;
            if (sel == 0 && k == 4)
                style = 2;
            if (g_007B9E59 == k && func_003886D0() == 0) {
                if ((*g_007B9E5C) == 0)
                    func_002C6040(x - 0x3C, yy - 4, 0x100, 0x20, 1, 0x80);
                else
                    func_002C65C0(x - 0x3C, yy - 4, 0x100, 0x20, 1, 0);
            }
            if (style != 4 || k != 2 || func_00327A60() != 0) {
                ok = (func_003886D0() != 0) ^ 1;
                if (ok)
                    ok = g_007B9E59 == k;
                func_00388340(x + 0x10, yy, 0, lx, ly, k, style, ok);
            }
            y += 0x1A;
        } while (++k < n);
    }
}

/* 0x00388BB0, 0xB4 bytes, matching. The first and last available entries. */
static void func_00388BB0(u8 *first, u8 *last)
{
    int j;
    int a = -1;
    int n = LAYOUT_COUNT();
    int b = -1;

    for (j = 0; j < n; j++) {
        if (SEL->avail[j] != 0 && a < 0)
            a = j;
    }
    for (j = n - 1; j >= 0; j--) {
        if (SEL->avail[j] != 0 && b < 0)
            b = j;
    }
    *first = a;
    *last = b;
}

/* The first pad: ready flags (0x00500764 / 0x00500765), pressed and held buttons. */
extern u8 g_00500764[], g_00500765[];
extern u16 g_0050074C[], g_0050074E[];
#define SEL_PAD_READY() ((g_00500764[0] & 1) ? (g_00500765[0] & 1) == 1 : 0)

/* 0x00388C70, 0x12C bytes, matching. The next available entry (flags at 0x007B9E5D) from `cur` in
 * direction `dir` (1 / -1) between `lo` and `hi`, wrapping to the other end; for 0, `cur`
 * or `lo`. */
static u8 func_00388C70(int cur, int dir, int lo, int hi)
{
    u8 r = 0xFF;
    u8 i;

    switch (dir) {
    case 1:
        for (i = (u8)cur + 1; i <= (u8)hi; i++) {
            if ((!((g_007B9E58 + 5)[i] ? 1 : 0)) == 0) {
                r = i;
                break;
            }
        }
        if ((u8)r == 0xFF)
            r = (u8)lo;
        break;
    case -1:
        for (i = (u8)cur - 1; i >= (u8)lo; i--) {
            if ((!((g_007B9E58 + 5)[i] ? 1 : 0)) == 0) {
                r = i;
                break;
            }
        }
        if ((u8)r == 0xFF)
            r = (u8)hi;
        break;
    default:
        if ((g_007B9E58 + 5)[(u8)cur] != 0)
            r = (u8)cur;
        else
            r = (u8)lo;
        break;
    }
    return r;
}

/* 0x00388DA0, 0x2A4 bytes, matching. The selection list's input: cross picks the selected entry (sound 1,
 * returns 1, kept in +0x02) when it is available (else sound 4), triangle leaves (sound 2 unless
 * +0x03; returns 0); down / up held move to the next / previous available entry (0x00388C70),
 * wrapping to the first / last on a fresh press. Returns 2 while choosing. */
int func_00388DA0(void)
{
    int pressed = (u16)(SEL_PAD_READY() ? g_0050074C[0] : 0);
    int held = (u16)(SEL_PAD_READY() ? g_0050074E[0] : 0);
    u8 first, last;

    func_00388BB0(&first, &last);
    g_007B9E59 = func_00388C70(g_007B9E59, 0, first, last);
    if ((pressed & 0x40) != 0) {
        if (g_007B9E5D[g_007B9E59] != 0) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_007B9E5A = g_007B9E59;
            return 1;
        }
        func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 2;
    }
    if ((pressed & 0x10) != 0) {
        if ((*g_007B9E5B) == 0)
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    if ((held & 0x4000) != 0) {
        if (g_007B9E59 < last) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_007B9E59 = func_00388C70(g_007B9E59, 1, first, last);
        } else if ((pressed & 0x4000) != 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_007B9E59 = first;
        }
    } else if ((held & 0x1000) != 0) {
        if (first < g_007B9E59) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_007B9E59 = func_00388C70(g_007B9E59, -1, first, last);
        } else if ((pressed & 0x1000) != 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_007B9E59 = last;
        }
    }
    return 2;
}

/* 0x003890B0, 0x10 bytes, matching. Sets the selection list's flag +0x03 (0x007B9E5B). */
void func_003890B0(int v)
{
    (*g_007B9E5B) = v != 0;
}

/* 0x003890C0, 0x10 bytes, matching. Sets the cursor bar's style (0x007B9E5C). */
void func_003890C0(int v)
{
    (*g_007B9E5C) = v != 0;
}

/* 0x003891D0, 0xF0 bytes, matching. */
int func_003891D0(u8 *m)
{
    int o = E32(m, 0x80), r[5], v;

    switch (STEP(m)) {
    case 0:
        func_0032E910(o);
        v = func_00330650(6);
        if (v != -1)
            func_0030E140(v, o, -1, -1);
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        r[0] = 0x80;
        r[1] = 0x40;
#ifdef SW2E_PC
        r[2] = r[3] = r[4] = 0;          /* (the original leaves them unset) */
#endif
        func_003DB220(2, r);
        func_003DB460(2, 2);
        break;
    case 2:
        func_003DB480(2, 2);
        break;
    }
    return 0;

}

/* 0x003895B0, 0x8C bytes, matching. */
int func_003895B0(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;

    switch (STEP(m)) {
    case 0:
        func_0030E140(0x2B, *(int *)(e + 8), -1, -1);
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        break;
    }
    return 0;

}

/* 0x00389640, 0x98 bytes, matching. */
int func_00389640(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;

    switch (STEP(m)) {
    case 0:
        if (*(int *)(e + 4) != 0)
            func_0030E140(0x2D, *(int *)(e + 8), -1, -1);
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        break;
    }
    return 0;

}

/* A command's window step (written out in each step function): closes window `k` at step 2,
 * opens it at (`x`, `y`) at step 0; the original sets only the first two words of the box. */
#ifdef SW2E_PC
#define UNSET_REST(r) ((r)[2] = (r)[3] = (r)[4] = 0)
#else
#define UNSET_REST(r) ((void)0)
#endif

/* 0x003896E0, 0x84 bytes, matching. */
int func_003896E0(u8 *m)
{
    int r[5];

    switch (STEP(m)) {
    case 0:
        r[0] = 0x80;
        r[1] = 0x40;
        UNSET_REST(r);
        func_003DB220(4, r);
        func_003DB460(4, 2);
        func_0038B5C0();
        break;
    case 1:
        break;
    case 2:
        func_003DB480(4, 2);
        break;
    }
    return 0;
}

/* 0x003897F0, 0x7C bytes, matching. */
int func_003897F0(u8 *m)
{
    int r[5];

    switch (STEP(m)) {
    case 0:
        r[0] = 0x80;
        r[1] = 0x40;
        UNSET_REST(r);
        func_003DB220(6, r);
        func_003DB460(6, 2);
        break;
    case 1:
        break;
    case 2:
        func_003DB480(6, 2);
        break;
    }
    return 0;
}

/* 0x00389870, 0x7C bytes, matching. */
int func_00389870(u8 *m)
{
    int r[5];

    switch (STEP(m)) {
    case 0:
        r[0] = 0x40;
        r[1] = 0x50;
        UNSET_REST(r);
        func_003DB220(7, r);
        func_003DB460(7, 2);
        break;
    case 1:
        break;
    case 2:
        func_003DB480(7, 2);
        break;
    }
    return 0;
}

/* 0x00389960, 0x7C bytes, matching. */
int func_00389960(u8 *m)
{
    int r[5];

    switch (STEP(m)) {
    case 0:
        r[0] = 0x40;
        r[1] = 0x50;
        UNSET_REST(r);
        func_003DB220(7, r);
        func_003DB460(7, 2);
        break;
    case 1:
        break;
    case 2:
        func_003DB480(7, 2);
        break;
    }
    return 0;
}

/* 0x0038AA30, 0x7C bytes, matching. */
int func_0038AA30(u8 *m)
{
    switch (STEP(m)) {
    case 0:
        func_0030E140(0x44, -1, -1, -1);
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        break;
    case 2:
        break;
    }
    return 0;

}

/* 0x0038AAB0, 0xB4 bytes, matching. */
int func_0038AAB0(u8 *m)
{
    int r[5];

    switch (STEP(m)) {

    case 0:
        func_0030E140(0x45, -1, -1, -1);
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        r[0] = 0x93;
        r[1] = 0x48;
#ifdef SW2E_PC
        r[2] = r[3] = r[4] = 0;          /* (the original leaves them unset) */
#endif
        func_003DB220(9, r);
        func_003DB460(9, 2);
        break;

    case 2:
        func_003DB480(9, 2);
        break;
    }
    return 0;

}

/* 0x0038B1E0, 0xBC bytes, matching. */
void func_0038B1E0(u8 *m)
{
    int o = E32(m, 0x80);
    int *p = func_003DB900(2);

    switch (STEP(m)) {
    case 0:
        break;
    case 1:
        func_00380E80(PS2_ADDR(func_0030D7D0()), o, p[0], p[1]);
        break;
    case 2:
        func_00380E80(PS2_ADDR(func_0030D7D0()), o, p[0], p[1]);
        break;
    }
}


/* 0x0038B2A0, 0xD0 bytes, matching. */
void func_0038B2A0(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;
    int o = *(int *)e;
    int *p = func_003DB900(3);

    switch (STEP(m)) {
    case 0:
        break;
    case 1:
        func_0037FB60(PS2_ADDR(func_0030D7D0()), p[0], p[1], o, *(int *)(e + 4));
        break;
    case 2:
        func_0037FB60(PS2_ADDR(func_0030D7D0()), p[0], p[1], o, *(int *)(e + 4));
        break;
    }
}

/* Command page drawers with nothing to draw (table 0x004176D0). */
/* 0x0038B370, 0x8 bytes, matching. */
void func_0038B370(u8 *m)
{
    (void)m;
}

/* 0x0038B380, 0x8 bytes, matching. */
void func_0038B380(u8 *m)
{
    (void)m;
}

/* 0x0038B390, 0x8 bytes, matching. */
void func_0038B390(u8 *m)
{
    (void)m;
}

/* 0x0038B3A0, 0x8 bytes, matching. */
void func_0038B3A0(u8 *m)
{
    (void)m;
}


void func_00381390(float t, int c, int o, int x, int y, int delta, int *rec);

/* 0x0038B3B0, 0x1B0 bytes, matching. Draws a command's gold change (0x00381390, window 4) moving over 30
 * frames in step 1 (shown whole in step 2, with sound 7 once). */
#ifdef SW2E_PC
#define CMD_VALUES ((int *)PS2_PTR(0x007B9E70))
#else
extern int g_007B9E70[];                 /* the command's values (0x00381390's record) */
#define CMD_VALUES g_007B9E70
#endif

void func_0038B3B0(u8 *m)
{
    int *e = (int *)(ENTRY(m) + 0x80), *p = (int *)func_003DB900(4);

    g_007B9F3C[0] = 0x1E;
    switch (STEP(m)) {
    case 0:
        g_007B9F38[0] = 0;
        g_007B9F30[0] = 0;
        func_00381390(0.0f, PS2_ADDR(func_0030D7D0()), e[0], p[0], p[1], e[1], CMD_VALUES);
        break;
    case 1:
        g_007B9F30[0] = 1;
        g_007B9F38[0]++;
        {
            int w = PS2_ADDR(func_0030D7D0());

            func_00381390((float)g_007B9F38[0] / 30.0f, w, e[0], p[0], p[1], e[1], CMD_VALUES);
        }
        break;
    case 2:
        if (g_007B9F34[0] == 1) {
            g_007B9F34[0] = 2;
            func_0023AD10(7, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        g_007B9F30[0] = 0;
        g_007B9F38[0] = 0x1E;
        func_00381390(1.0f, PS2_ADDR(func_0030D7D0()), e[0], p[0], p[1], e[1], CMD_VALUES);
        break;
    }
}

/* 0x0038B780, 0xB0 bytes, matching. */
void func_0038B780(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;
    int *p = func_003DB900(5);

    switch (STEP(m)) {
    case 0:
        func_00380E80(PS2_ADDR(func_0030D7D0()), *(int *)e, p[0], p[1]);
        break;
    case 1:
        func_00380E80(PS2_ADDR(func_0030D7D0()), *(int *)e, p[0], p[1]);
        break;
    }
}

/* 0x0038B9B0, 0xE8 bytes, matching. */
void func_0038B9B0(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;
    int *p = func_003DB900(7);

    switch (STEP(m)) {
    case 0:
        func_0037FD50(PS2_ADDR(func_0030D7D0()), p[0], p[1], *(int *)e);
        break;
    case 1:
        func_00380810(PS2_ADDR(func_0030D7D0()), p[0], p[1], *(int *)e, *(int *)(e + 4));
        break;
    case 2:
        func_00380810(PS2_ADDR(func_0030D7D0()), p[0], p[1], *(int *)e, *(int *)(e + 4));
        break;
    }

}

/* More command drawers, the officer list screen and the save screen texts (parts of
 * 0x0038BAA0-0x00392AE8). */

extern u8 g_007B9EA0[], g_007B9ED0[];
extern int g_007B9F3C[];
extern void (*g_004176D0[0x16])(u8 *m);      /* page drawers (get the command state in a0) */
#ifdef SW2E_PC
extern ps2ptr g_0045D7D4_a;      /* (small data) the list screen textures */
#define g_0045D7D4 ((u8 *)PS2_PTR(g_0045D7D4_a))
#define g_0045D7D4_SET(v) (g_0045D7D4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7D4;
#define g_0045D7D4_a (*(ps2ptr *)&g_0045D7D4)
#define g_0045D7D4_SET(v) (g_0045D7D4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D7D8_a;      /* (small data) the list screen textures */
#define g_0045D7D8 ((u8 *)PS2_PTR(g_0045D7D8_a))
#define g_0045D7D8_SET(v) (g_0045D7D8_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7D8;
#define g_0045D7D8_a (*(ps2ptr *)&g_0045D7D8)
#define g_0045D7D8_SET(v) (g_0045D7D8 = (v))
#endif
extern char g_00459A10[];                /* the allocations' source name */
extern u8 *g_0043C120[];                 /* message texts ("Checking the memory card ...") */
extern short g_007BA7D0[], g_007BA7D4[];
extern short g_007BA7F0[];
extern short g_007BA830[];
#ifdef SW2E_PC
extern ps2ptr g_007BA7E0_a;
#define g_007BA7E0 ((u8 *)PS2_PTR(g_007BA7E0_a))
#define g_007BA7E0_SET(v) (g_007BA7E0_a = PS2_ADDR(v))
#else
extern u8 *g_007BA7E0[];
#define g_007BA7E0 (g_007BA7E0[0])
#define g_007BA7E0_a (*(ps2ptr *)&g_007BA7E0)
#define g_007BA7E0_SET(v) (g_007BA7E0 = (v))
#endif

void func_003DFD80(int a, int b, int c, int x, int y, int d, u8 *e, u8 *f);
u8 *func_0038C6E0(void);
int func_0038FB10(void);
void func_003BCDD0(void);
void func_002C7310(int x, int y, int a, int w, int h, int b, int c);

/* 0x0038BAA0, 0xA4 bytes, matching. */
void func_0038BAA0(u8 *m)
{
    int k = *(int *)(m + 8);
    u8 *p = (u8 *)func_003DB900(8);

    switch (STEP(m)) {
    case 0:
        func_0037E9F0(PS2_ADDR(func_0030D7D0()), k, 0xB4, 0x4A, *(int *)(p + 0x10), 1);
        break;
    case 1:
        func_0037E9F0(PS2_ADDR(func_0030D7D0()), k, 0xB4, 0x4A, *(int *)(p + 0x10), 1);
        break;
    }
}


/* 0x0038BE00, 0x90 bytes, matching. */
void func_0038BE00(int a, int b, int c)
{
    int v = *(int *)func_0019FBC0(a);
    int *q = (int *)func_0019FBC0(a);
    int r = func_001A11F0(b, a, c + *q, v, g_007B9EA0);

    func_003DF970(a, g_007B9ED0, c, r, g_007B9EA0);
}

/* 0x0038C230, 0x8 bytes, matching. */
void func_0038C230(u8 *m)
{
    (void)m;
}

/* 0x0038C240, 0x108 bytes, matching. */
void func_0038C240(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;
    int *p = func_003DB900(9);

    g_007B9F3C[0] = 0x1E;
    switch (STEP(m)) {
    case 1:
        func_003DFD80(*(int *)(e + 4), PS2_ADDR(func_0030D7D0()), PS2_ADDR(func_0030D810()), p[0], p[1], 1, g_007B9EA0, g_007B9ED0);
        break;
    case 2:
        func_003DFD80(*(int *)(e + 4), PS2_ADDR(func_0030D7D0()), PS2_ADDR(func_0030D810()), p[0], p[1], 1, g_007B9EA0, g_007B9ED0);
        break;
    }

}

/* 0x0038C350, 0x8 bytes, matching. */
void func_0038C350(u8 *m)
{
    (void)m;
}

/* 0x0038C360, 0x8 bytes, matching. */
void func_0038C360(u8 *m)
{
    (void)m;
}

/* 0x0038C370, 0x8C bytes, matching. */
int func_0038C370(int v)
{
    int r = 0;

    switch (v) {
    case 3:
    case 4:
    case 2:
    case 6:
    case 7:
    case 5:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0xF:
        r = 1;
        break;
    }
    return r;

}

/* 0x0038C800, 0x68 bytes, matching. Draws the current command's page. */
void func_0038C800(void)
{
    u8 *m = func_0038C6E0();
    int k = E32(m, 0x7C);

    if (k < 0x16)
        g_004176D0[k](m);
}

/* 0x0038C870, 0x9C bytes, matching. Shows the provinces flagged in `p` on the map. */
void func_0038C870(u8 *p)
{
    int list[28], f, n = 0;

    for (f = 0; f < func_0030AB90(); f++) {
        if (*(int *)(p + 0x14 + f * 4) != 0)
            list[n++] = f;
    }
    func_003A9510(list, n, 0);
    func_003A9010(1);
}

/* 0x0038D180, 0xD4 bytes, matching. */
int func_0038D180(int a, int b)
{
    switch (a) {
    case 0:
        if (func_003635F0() == 0)
            return b == 0 ? 0xD : 8;
        return b == 0 ? 8 : 0xD;
    case 1:
        return 10;
    case 2:
        if (func_003635F0() == 0)
            return b == 0 ? 8 : 0xD;
        return b == 0 ? 0xD : 8;
    }
    return 10;
}

/* 0x0038F4B0, 0xA8 bytes, matching. Loads the officer list screen. */
void func_0038F4B0(void)
{
    g_0045D7D4_SET(0);
    g_0045D7D8_SET(0);
    g_0045D7D4_SET(func_001026D0(1, 0x81, 0, 1, 0, 0, g_00459A10, 0x2F));
    func_00102960(1);
    g_0045D7D8_SET(func_001026D0(1, 0x82, 0, 1, 0, 0, g_00459A10, 0x33));
    func_00102960(1);
    func_003A5C40(10);
    func_003A5FA0(1, 1, 0, 1);
    func_003A9AF0(0);
}

/* 0x0038F9D0, 0x88 bytes, matching. */
void func_0038F9D0(void)
{
    int k;

    for (k = 0; k < 0x1E; k++) {
        if (k < 0x19)
            func_0038FA80(k, 1);
        else if (func_0039FEE0(k) != 0)
            func_0038FA80(k, 1);
        else
            func_0038FA80(k, 0);
    }
}

/* 0x003906F0, 0x6C bytes, matching. */
void func_003906F0(void)
{
    u8 *m = func_00390940();

    func_0038FB10();
    func_003B24F0();
    if (*(int *)(m + 0x8E6C) == 3)
        func_003BCDD0();
    else if (*(int *)(m + 0x8E6C) == 4)
        func_003BD230();
}

/* 0x00391CC0, 0xD8 bytes, matching. The save screen's title and help. */
void func_00391CC0(void)
{
    int b = -1, c = b;
    u8 *s = func_00391250();
    int v = *(int *)(s + 0x94), a;

    if (v < 0x1C) {
        a = 5;
        b = 0xF;
    } else if (!(v < 0x1B) && v < 0x33) {
        a = 6;
        b = 0x10;
    } else {
        a = -1;
    }
    switch (*(int *)(s + 4)) {
    case 0:
        b = -1;
        break;
    case 1:
        break;
    case 2:
    case 3:
        c = 0x15;
        break;
    case 4:
        c = 0x16;
        break;
    }
    func_00376100(a, b, c);
}

/* 0x00391DA0, 0xB8 bytes, matching. The save screen's help line. */
void func_00391DA0(void)
{
    int k = 0x116;
    u8 *s = func_00391250();

    switch (*(int *)(s + 4)) {

    case 0:
        switch (*(int *)(s + 0x34)) {
        case 0:
            k = 0x191;
            break;
        }
        break;
    case 1:
        break;
    case 2:
        k = 0x192;
        break;
    case 3:
        k = 0x193;
        break;
    case 4:
        k = 0x194;
        break;
    }
    func_001A7DC0((const char *)(g_0043C120[k]), 0x80, 2);
}

/* 0x003923A0, 0x94 bytes, matching. */
void func_003923A0(void)
{
    u8 *s = func_00391250();
    char *t = func_00372780(*(int *)(s + 8));
    int x = (*g_007BA830);

    if (x > 0x10)
        x = 0x10;
    func_002C7310(x + 10, 0x3C, 0, 0xA4, 0x18, 0x80, 0);
    func_002C4C50(20.0f, t, x + 0x1C, 0x3F, 0x80, 1, 0, 6);
}

/* 0x00392790, 0xB4 bytes, matching. */
void func_00392790(int alt)
{
    u8 *s = func_00391250();
    int o = *(int *)(s + 0x94);
    char *t;

    func_002C7310((*g_007BA7F0), 0x24, 0, 0xA8, 0x18, 0x80, 0);
    if (!alt)
        t = func_002F2970(o);
    else
        t = func_003727B0(*(int *)(s + 0x94) - 0x1C);
    func_002C4C50(20.0f, t, (*g_007BA7F0) + 8, 0x28, 0x98, 2, 0, 6);
}

#pragma push
#pragma opt_propagation off
/* 0x00392A10, 0xD8 bytes, matching. */
void func_00392A10(void)
{
    u8 *s = func_00391250();
    char *t = func_003728A0(*(int *)(s + 0xC));
    int x = g_007BA7D0[0] - (-(g_007BA7E0[0x13] - 10) * g_007BA7D4[0]) / 10;

    if (x > 0x10)
        x = 0x10;
    x -= 0x10;
    func_002C7310(x + 0x28, 0x58, 0, 0xB8, 0x18, 0x80, 0);
    func_002C4C50(20.0f, t, x + 0x40, 0x5A, 0x88, 1, 0, 6);
}
#pragma pop

/* Item rows, gauges and two more command steps (0x00381DF0, 0x00382410, 0x00383050,
 * 0x00389E40, 0x0038A8F0, 0x0038AB80). */

extern int g_0056CCA4[];                 /* the text style: colours */
extern float g_0056CCC0[];               /* the text style: sizes */
extern char g_00459590[], g_00459500[];
extern u32 g_00459910[], g_00459914[];
extern u8 g_00459870[][0x14];
extern int g_007B9F30[], g_007B9F34[], g_007B9F38[];

void func_00120B78(char *to, const char *from, int n);
void func_0037DDD0(int a, int b, int c, int d);

static inline void text_style(int col, float size)
{
    g_0056CCA4[0] = col;
    g_0056CCA4[1] = col;
    g_0056CCA4[2] = col;
    g_0056CCA4[3] = col;
    g_0056CCC0[0] = size;
    g_0056CCC0[1] = size;
}

/* The same, the sizes written first. */
static inline void text_style_sizes_first(int col, float size)
{
    g_0056CCC0[0] = size;
    g_0056CCC0[1] = size;
    g_0056CCA4[0] = col;
    g_0056CCA4[1] = col;
    g_0056CCA4[2] = col;
    g_0056CCA4[3] = col;
}

/* 0x00381DF0, 0x1F8 bytes, matching. Draws an item row with its target's name (items 0x2D, 0x34, 0x37). */
void func_00381DF0(int a, int x, int y, int item, int sel, int w)
{
    u8 *m = (u8 *)PS2_PTR(func_002FC2C0()[0x1AB]);
    char buf[64];

    if (sel != 0)
        func_002C8500(x, y, 0, 0x118, 0x18, 0x80, 1);
    else
        func_002C80A0(x, y, 0, 0x118, 0x18, 0x80, 1);
    func_003B5820(item, x + 10, y, 0, 0x80, 1);
    func_00381CA0(a, x + 0x2C, y, item, w);
    buf[0] = 0;
    if (item == 0x2D)
        func_00120B78(buf, func_002F8DE0(*(int *)(m + 0x10)), 0x40);
    else if (item == 0x34)
        func_00120B78(buf, func_002F2890(*(int *)(m + 0x14)), 0x40);
    else if (item == 0x37)
        func_00120B78(buf, func_002F8DE0(*(int *)(m + 0x18)), 0x40);
    text_style(6, 16.0f);
    func_00146B40((const unsigned char *)(buf), x + 0x90, y + 4, 0x7A, 0x10, 1, 0);
    text_style_sizes_first(5, 16.0f);
}

/* 0x00382410, 0x180 bytes, matching. Draws window 1's rank stars (`n` of 5 lit). */
void func_00382410(u8 *t, int n)
{
    int j;
    int y;
    int v;
    int x;
    int r[5];
    u8 *p;

    func_003DC180(1, 0, r);
    x = r[0];
    y = r[1];
    func_003B5480(x - 0x14, y + 0x16, 0, 0xB8, 0x80, 1);
    func_001ABEA0(t, 7, x, y, 0, 0x80, 0x18, 0, 0x18, 0x80, 0x18, 0x80, 1, 0);
    p = func_001050F0();
    *(unsigned long long *)(p + 0x10) = 0x13C00000009ULL;
    *(unsigned long long *)(p + 0x18) = 9;
    func_00105230(p, 1);
    x += 0x4A;
    for (j = 0, v = 0; j < 5; j++, v += 0x10, x += 0xC) {
        int k = 0xD3;

        if (j >= n)
            k = 0xD2;
        func_001ABEA0(t, k, x, y + 4, 0, 0x10, 0x10, 0, v, 0x10, 0x10, 0x80, 1, 0);
    }
    p = func_001050F0();
    *(unsigned long long *)(p + 0x10) = 0;
    *(unsigned long long *)(p + 0x18) = 9;
    func_00105230(p, 1);
}

/* 0x00383050, 0x1E4 bytes, matching. Draws a value box (`v` -1: the empty text). */
void func_00383050(u8 *t, int x, int y, int a, int b, int v)
{
    char buf[16];

    func_003B5970(x, y, a, 0xD0, 0x14, 0x80, b);
    func_001ABEA0(t, 7, x + 0x18, y - 2, a, 0x80, 0x18, 0, 0x30, 0x80, 0x18, 0x80, 1, 0);
    if (v != -1) {
        func_001204B0(buf, g_00459500, v);
        func_002CD780(v, 0, x + 0xA1, y + 4, 0, 0xC, 0xC, 0x80, 1);
    } else {
        func_001204B0(buf, g_00459590);
        text_style(5, 12.0f);
        func_00146270((const unsigned char *)(buf), x + 0xA1, y + 4, 1, 0);
        text_style_sizes_first(5, 16.0f);
    }
    func_001ABEA0(t, 7, x + 0xA0, y - 2, a, 0x80, 0x18, 0, 0xd8, 0x80, 0x18, 0x80, 1, 0);
}

/* 0x00389E40, 0x150 bytes. Colours the map texture's palette: all provinces (`k` -1), or the
 * first 3-5 provinces of route `k`. */
void func_00389E40(u8 *m, u8 *t, int k)
{
    int n = E32(m, 0xB8), j, all;
    u8 *img, *pal;
    u32 v;

    all = 0;
    if (k == -1)
        all = 1;
    n = n < 4 ? 3 : n < 6 ? 4 : 5;
    img = func_00106F10(t + *(int *)(t + 8) * *(int *)(t + 0xA78));
    pal = img + *(u16 *)(img + 0xC) + *(int *)(img + 8);
    if (all) {
        for (v = 1; (int)v < 0x1B; v++)
            *(u32 *)(pal + func_003A60F0(v & 0xFF) * 4) = g_00459910[0];
    } else {
        for (j = 0; j < n; j++)
            *(u32 *)(pal + func_003A60F0(g_00459870[k][j * 4]) * 4) = g_00459914[0];
    }
}

/* 0x0038A8F0, 0x138 bytes, matching. A command step (messages 0x36-0x39 by the item, window 1). */
int func_0038A8F0(u8 *m)
{
    int o = E32(m, 0x80), v = E32(m, 0x84), k = 0x36;
    int r[5];

    if (v == 0x62)
        k = 0x38;
    else if (v == 0x61)
        k = 0x39;
    else if (v == 99)
        k = 0x37;
    switch (STEP(m)) {
    case 0:
        if (func_002FB2A0(o) != 0)
            func_0030E140(k, func_002F8F20(o), -1, -1);
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        r[0] = 0x40;
        r[1] = 0x50;
#ifdef SW2E_PC
        r[2] = r[3] = r[4] = 0;          /* (the original leaves them unset) */
#endif
        func_003DB220(1, r);
        func_003DB460(1, 2);
        break;
    case 2:
        func_003DB480(1, 2);
        break;
    }
    return 0;

}

/* 0x0038AB80, 0x1E0 bytes, matching. Draws a gold count moving into the force's purse over 30 frames. */
void func_0038AB80(u8 *m)
{
    int f = *(int *)(m + 4);
    int *e = (int *)(ENTRY(m) + 0x80);
    u8 *p = (u8 *)func_003DB900(0);
    int v, t;

    g_007B9F3C[0] = 0x1E;
    switch (STEP(m)) {
    case 0:
        g_007B9F30[0] = 0;
        g_007B9F38[0] = 0;
        func_0037DDD0(PS2_ADDR(func_0030D7D0()), *(int *)(p + 0x10), e[0], func_002F9060(f));
        break;
    case 1:
        g_007B9F30[0] = 1;
        g_007B9F38[0]++;
        v = e[0];
        t = v * g_007B9F38[0] / 0x1E;
        v = v < t ? v : t;
        func_0037DDD0(PS2_ADDR(func_0030D7D0()), *(int *)(p + 0x10), e[0] - v, v / 10 + func_002F9060(f));
        break;
    case 2:
        g_007B9F30[0] = 0;
        g_007B9F38[0] = 0x1E;
        func_0037DDD0(PS2_ADDR(func_0030D7D0()), *(int *)(p + 0x10), 0, e[0] / 10 + func_002F9060(f));
        break;
    }
}

/* Rising value drawers and the gallery lists (0x0038BB50, 0x0038BCA0, 0x0038C0F0, 0x0038DE60). */


/* 0x0038BB50, 0x148 bytes, matching. Draws an officer value rising by the command's gain over 10 frames. */
void func_0038BB50(u8 *m)
{
    int *e = (int *)(ENTRY(m) + 0x80);
    int *p = func_003DB900(7);

    g_007B9F3C[0] = 10;
    switch (STEP(m)) {
    case 0:
        g_007B9F38[0] = 0;
        g_007B9F30[0] = 0;
        func_0037FD50(PS2_ADDR(func_0030D7D0()), p[0], p[1], e[0]);
        break;
    case 1:
        g_007B9F30[0] = 1;
        g_007B9F38[0]++;
        func_003808D0(PS2_ADDR(func_0030D7D0()), p[0], p[1], e[0], e[1] * g_007B9F38[0] / g_007B9F3C[0]);
        break;
    case 2:
        g_007B9F30[0] = 0;
        g_007B9F38[0] = 10;
        func_003808D0(PS2_ADDR(func_0030D7D0()), p[0], p[1], e[0], e[1]);
        break;
    }

}

/* 0x0038BCA0, 0x154 bytes, matching. */
void func_0038BCA0(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;
    int *p = func_003DB900(9);

    g_007B9F3C[0] = 0x1E;
    switch (STEP(m)) {
    case 0:
        func_003DFD80(*(int *)(e + 4), PS2_ADDR(func_0030D7D0()), PS2_ADDR(func_0030D810()), p[0], p[1], 1, g_007B9EA0, g_007B9ED0);
        break;
    case 1:
        func_003DFD80(*(int *)(e + 4), PS2_ADDR(func_0030D7D0()), PS2_ADDR(func_0030D810()), p[0], p[1], 1, g_007B9EA0, g_007B9ED0);
        break;
    case 2:
        func_003DFD80(*(int *)(e + 4), PS2_ADDR(func_0030D7D0()), PS2_ADDR(func_0030D810()), p[0], p[1], 1, g_007B9EA0, g_007B9ED0);
        break;
    }

}

/* 0x0038C0F0, 0x13C bytes, matching. Draws force `f`'s three values. */
void func_0038C0F0(u8 *m)
{
    int f = E32(m, 0x80), v[8], j;
    int *p = func_003DB900(1);

    int ok = f >= 0;

    if (ok)
        ok = f < func_0030AB90();
    if (!ok)
        return;
    for (j = 0; j < 3; j++) {
        v[j] = func_002F9390(f, j);
        v[j + 3] = 0;
    }
    switch (STEP(m)) {
    case 0:
        break;
    case 1:
        func_0037ED80(PS2_ADDR(func_0030D7D0()), p[0], p[1], f, v, 0, 0);
        break;
    case 2:
        func_0037ED80(PS2_ADDR(func_0030D7D0()), p[0], p[1], f, v, 0, 0);
        break;
    }

}

/* 0x0038DE60, 0x124 bytes, matching. Builds the gallery's officer lists: the seen officers (then the
 * custom ones), and the seen generic ones. */
void func_0038DE60(void)
{
    u8 *q = (u8 *)PS2_PTR(func_0038DC40());
    u32 o;

#define N1 (*(int *)(q + 0x4E68))
#define N2 (*(int *)(q + 0x54EC))
    *(int *)(q + 0x5B6C) = 0;
    N1 = 0;
    for (o = 0; o < 400; o++) {
        if (func_003A0040(o) != 0)
            *(u32 *)(q + N1++ * 4 + 0x47EC) = o;
    }
    N2 = 0;
    for (o = 0; o < 0x19F; o++) {
        if (o >= 0x1C && (o < 400 || o >= 0x19F) && func_003A0040(o) != 0)
            *(u32 *)(q + N2++ * 4 + 0x4E70) = o;
    }
    *(int *)(q + 0x4E6C) = N1;
    for (o = 400; o < 0x19F; o++) {
        if (func_0039E650(o - 400) != 0)
            *(u32 *)(q + N1++ * 4 + 0x47EC) = o;
    }
#undef N1
#undef N2
}

extern int g_004169D0[];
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

/* 0x0037DA70, 0x40 bytes, matching. Officer `o`'s look kind. */
u32 func_0037DA70(int o)
{
    int k = func_002F27D0(o);

    return ((u8 (*)[0x2C])g_005BA6A0)[k][6];
}

/* 0x0037DAB0, 0x18 bytes, matching. */
int func_0037DAB0(int k)
{
    return g_004169D0[k];
}

/* 0x0037E950, 0x94 bytes, matching. Draws command `k`'s label (0x65 uses text 0x7F). */
void func_0037E950(int a, int k, int x, int y, int z)
{
    int t = k;

    if (k == 0x65)
        t = 0x7F;
    func_0037E480(a, k, x, y, z, func_00372580(t), 0, 0, 1);
}

/* 0x0037EAA0, 0x94 bytes, matching. */
void func_0037EAA0(int a, int k, int x, int y, int z)
{
    int t = k;

    if (k == 0x65)
        t = 0x7F;
    func_0037E480(a, k, x, y, z, func_00372580(t), 0, 0, 1);
}

extern u8 g_00459510[];                  /* the picture rows of commands 0x5A-0x65 */

/* 0x0037EB60, 0x220 bytes. Draws command group `g`'s list at x `x` (from the command menu
 * +0x694: counts at +0x1E0, ten commands per group at +g * 0x28), entry `sel` highlighted:
 * a frame, then per command its name (0x003B5820) and its picture (row by 0x00313D50, or by
 * table 0x00459510 for commands 0x5A-0x62 and 0x65). */
static void cmd_list_draw(u8 *pic, int g, int sel, int x)
{
    u8 *m = (u8 *)PS2_PTR(func_002FC2C0()[0x1A5]);
    int *count = (int *)(m + g * 4 + 0x1E0);
    int *cmd = (int *)(m + g * 0x28);
    int i, y;

    if (*count == 0)
        return;
    func_002C7310(x, 0x48, 0, 0xA8, *count * 0x18 + 0x10, 0x80, 1);
    for (i = 0, y = 0; i < 10; i++, y += 0x18, cmd++) {
        int c, row;

        if (i >= *count)
            continue;
        if (sel == i)
            func_002C8500(x + 8, y + 0x50, 0, 0x96, 0x18, 0x80, 1);
        else
            func_002C80A0(x + 8, y + 0x50, 0, 0x96, 0x18, 0x80, 1);
        c = *cmd;
        func_003B5820(c, x + 0x12, y + 0x50, 0, 0x80, 1);
        row = func_00313D50(c);
        if ((c >= 0x5A && c < 0x63) || c == 0x65)
            row = *(int *)(g_00459510 + (c - 0x5A) * 4);
        func_001ABEA0(pic, g + 0x1E, x + 0x34, y + 0x50, 0, 0x60, 0x18, 0, row * 0x18, 0x60, 0x18, 0x80, 1, 0);
    }
}

/* 0x0037EB40, 0x1C bytes, matching. The command list at x 0xA8. */
void func_0037EB40(u8 *pic, int g, int sel)
{
    cmd_list_draw(pic, g, sel, 0xA8);
}

/* ---- The command runner (0x00389AC0-0x00389D84, 0x0038A330-0x0038A548, 0x0038C400-0x0038D02C) ---- */

#define CMDS() ((u8 *)g_007B9F40)               /* the turn's commands (0x0038C6E0) */
#define PHASE(m) (*(int *)((m) + 0x694))
#define KIND(m) (*(int *)(ENTRY(m) + 0x7C))
#define PAD1_PRESSED() ((*(u8 *)PS2_PTR(0x00500764) & 1) != 0 && (*(u8 *)PS2_PTR(0x00500765) & 1) == 1 \
                        ? *(u16 *)PS2_PTR(0x0050074C) : 0)

/* 0x00389AC0, 0x8 bytes, matching. The lines of a command's report (always 5). */
static int func_00389AC0(int k)
{
    (void)k;
    return 5;
}

/* The report kind of command `k` (0x24-0x26 for 0x28-0x2A). */
static int cmd_report(int k)
{
    if (k == 0x2A)
        return 0x26;
    if (k == 0x29)
        return 0x25;
    return 0x24;
}

/* 0x00389AD0, 0x68 bytes, matching. The steps of command `k`'s report: 7 x (its lines + 2) + 4. */
static int func_00389AD0(int k)
{
    int r = 0x24;

    switch (k) {
    case 0x28:
        break;
    case 0x29:
        r = 0x25;
        break;
    case 0x2A:
        r = 0x26;
        break;
    }
    return (func_00389AC0(r) + 2) * 7 + 4;

}

/* 0x00389B40, 0x190 bytes, matching. Report step `n` of command `k` (0x27: the kind at +0x18 of `v`;
 * entries 0x00389A50: event, value slot, choices): step 1 plays the report's music (7 for
 * 0x24, 8 for 0x25, else 6) and opens window 0xB; step 2 closes it; later steps start the
 * entry's event (plus a random choice) about value `v[slot]`. A pending event's answer is
 * cleared first. */
void func_00389B40(int k, int n, u8 *v)
{
    int *e, m, r;

    if (k == 0x27)
        k = *(int *)(v + 0x18);
    m = k == 0x24 ? 7 : k == 0x25 ? 8 : 6;
    e = (int *)PS2_PTR(func_00389A50(k, n));
    if (func_0030E1F0() == 2)
        func_0030E100();
    if (n == 1) {
        int b[5];

        if (func_0023A760(m) != 0) {
            func_00102960(1);
            func_0023A7D0(m);
        }
        b[0] = 0x94;
        b[1] = 0x78;
#ifdef SW2E_PC
        b[2] = 0;                        /* (the original leaves them unset) */
        b[3] = 0;
#endif
        b[4] = 0x80;

        func_003DB220(0xB, b);
        func_003DB460(0xB, 5);
    } else if (n == 2) {
        func_0023AA40();
        func_003DB480(0xB, 5);
    } else if (n < func_00389AC0(k)) {
        r = 0;
        if (e[2] > 1)
            r = func_0030CB00(e[2]);
        if (e[0] != -1)
            func_0030E140(e[0] + r, *(u32 *)(v + e[1] * 4), -1, 1);
    }
}

/* 0x00389D60, 0x28 bytes, matching. The step where report part `n` of kind `k` starts. */
static int func_00389D60(int k, int n)
{
    int s = 4;

    s += n * (func_00389AC0(k) + 2);
    return s;

}

/* 0x0038A010, 0x31C bytes, matching. Command step of the current menu (m: menu, +0x68C entry, 0x184
 * bytes each from +0x7C, +0x690 step): from step 4, while the step lies in the window of the
 * command's message (func_00389D60 start, func_00389AC0 length), copies the chosen pair (+0x80
 * of the entry, index func_00389D90) to `pair`; when its order (pair[2]) is not set yet, sorts
 * the pair (func_00318A90), keeps it in the entry, notes whether the bigger value is at least
 * twice the smaller (+0x78) and refreshes the window (func_00389E40). Then formats the
 * message with the two names (func_002F2890) into the entry (+0xFC), stores the steps left
 * in *left and returns 1; otherwise returns 0. Kinds 0x28-0x2A of the menu force *kind to
 * 0x24-0x26. */
/* Whether `v` is an officer id (0-0x19E). */
static inline int officer_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

int func_0038A010(u8 *m, u32 *kind, u32 *left, int *pair)
{
    char name1[32];
    int who;
    int a;
    int cur;
    int big = 1;
    int b;
    u8 *e = m + *(int *)(m + 0x68C) * 0x184 + 0x7C;
    u8 *s2 = e + 4;
    int i;
    int start;
    char name2[32];
    int step = *(int *)(m + 0x690);

    if (step < 4)
        return 0;
    switch (*(int *)(m + 8)) {
    case 0x28: *kind = 0x24; break;
    case 0x29: *kind = 0x25; break;
    case 0x2A: *kind = 0x26; break;
    }
    start = func_00389D60((int)*kind, *(int *)(s2 + 0x38));
    if (step >= start && step < start + func_00389AC0((int)*kind)) {
        i = func_00389D90((int)PS2_ADDR(m));
        pair[0] = *(int *)(s2 + i * 4);
        pair[1] = *(int *)(s2 + i * 4 + 4);
        if (!officer_ok(pair[2])) {
            int hi, lo;

            if (func_00318A90((u32)pair[0], (u32)pair[0], *(int *)(m + 8), &a, &b) != 0) {
                pair[2] = pair[0];
                pair[3] = pair[1];
                cur = func_00389DE0((int)PS2_ADDR(m), pair[0]);
            } else {
                pair[2] = pair[1];
                pair[3] = pair[0];
                cur = func_00389DE0((int)PS2_ADDR(m), pair[1]);
            }
            ((int *)(s2 + 0x3C))[*(int *)(s2 + 0x38)] = pair[2];
            ((int *)(s2 + 0x58))[*(int *)(s2 + 0x38)] = pair[3];
            if (func_0030CB00(2) != 0) {
                *(int *)(s2 + 0x10) = pair[0];
                *(int *)(s2 + 0x14) = pair[1];
            } else {
                *(int *)(s2 + 0x10) = pair[1];
                *(int *)(s2 + 0x14) = pair[0];
            }
            hi = a;
            lo = b;
            if (a < b) {
                hi = b;
                lo = a;
            }
            if (!(hi < lo * 2))
                big = 0;
            *(int *)(s2 + 0x74) = big;
            func_00389E40(m, (u8 *)func_0030D7D0(), cur);
        }
        func_00120928(name1, func_002F2890((u32)pair[0]));
        func_00120928(name2, func_002F2890((u32)pair[1]));
        {
            int t = func_00389F90(*(int *)(m + 8), *(int *)(s2 + 0x38), &who);
            int w = who;

            if (w != 0) {
                const char *fmt = (const char *)func_00390760(t);

                func_001204B0((char *)(e + 0x80), (char *)fmt, func_0030CB80(w), name1, name2);
            } else {
                func_001204B0((char *)(e + 0x80), (char *)func_00390760(t), name1, name2);
            }
        }
        *left = (u32)(step - start);
        return 1;
    }
    return 0;
}

/* 0x0038A550, 0x80 bytes, matching. */
static int func_0038A550(u8 *m)
{
    u8 *q = ENTRY(m) + 0x80;
    int k = 0x24;

    switch (*(int *)(m + 8)) {
    case 0x28:
        break;
    case 0x29:
        k = 0x25;
        break;
    case 0x2A:
        k = 0x26;
        break;
    }
    return func_00389D60(k, *(int *)(q + 0x38)) + 1;
}

/* 0x0038BFD0, 0x118 bytes, matching. Draws a report command's page: its list (window 0xC, after step 0)
 * and, from its last step (0x0038A550), the end mark (window 0xB; 0x152 / 0x153 / 0x154 for
 * kinds 0x28 / 0x29 / others). */
void func_0038BFD0(u8 *m)
{
    u8 *e = ENTRY(m) + 0x80;
    int *a = (int *)func_003DB900(0xC), *b = (int *)func_003DB900(0xB);
    int k = *(int *)(m + 8), icon = k == 0x28 ? 0x152 : k == 0x29 ? 0x153 : 0x154;

    if (STEP(m) > 0)
        func_00383650(PS2_ADDR(func_0030D7D0()), a[0], a[1], 1, a[4], (int *)(e + 0x18), (int *)(e + 0x58));
    if (STEP(m) >= func_0038A550(m))
        func_003835D0(PS2_ADDR(func_0030D7D0()), b[0], b[1], 1, b[4], icon);
}

/* 0x0038A330, 0x98 bytes, matching. Whether the current command's step is the end of its report part
 * (entry +0xB8). */
static int func_0038A330(u8 *m)
{
    u8 *q = ENTRY(m) + 0x80;
    int step = STEP(m);
    int k;

#ifdef SW2E_PC
    k = 0x24;                            /* (the original leaves it unset; the callees ignore it) */
#endif
    switch (*(int *)(m + 8)) {
    case 0x28:
        k = 0x24;
        break;
    case 0x29:
        k = 0x25;
        break;
    case 0x2A:
        k = 0x26;
        break;
    }
    return step == func_00389D60(k, *(int *)(q + 0x38)) + func_00389AC0(k);

}

/* 0x0038A470, 0xDC bytes, matching. Whether the current command's step (from 4) is a report part's first
 * line, or the end of part 6. */
int func_0038A470(u8 *m)
{
    u8 *q = ENTRY(m) + 0x80;
    int step = STEP(m);
    int k;

    if (step < 4)
        return 0;
#ifdef SW2E_PC
    k = 0x24;                            /* (the original leaves it unset; the callees ignore it) */
#endif
    switch (*(int *)(m + 8)) {
    case 0x28:
        k = 0x24;
        break;
    case 0x29:
        k = 0x25;
        break;
    case 0x2A:
        k = 0x26;
        break;
    }
    if (step == func_00389D60(k, *(int *)(q + 0x38)) + 1)
        return 1;
    if (func_0038A330(m) != 0 && *(int *)(q + 0x38) == 6)
        return 1;
    return 0;
}

int func_0038A3D0(u8 *m);   /* (defined further down) */

/* 0x0038A5D0, 0x320 bytes, matching. One step of the menu block `p` (step +0x690, current entry +0x68C,
 * 0x184-byte entries from +0x7C). Always 0. */
int func_0038A5D0(u8 *p)
{
    u32 a, b;
    int box[5];
    u8 *e = p + *(int *)(p + 0x68C) * 0x184 + 0x7C;
    int step = *(int *)(p + 0x690);
    u8 *q = e + 4;

    if (step == 0) {
        func_0030E140(func_00389D20(*(u32 *)(p + 8)), -1, -1, 1);
        return 0;
    }
    if (step == 1) {
        if (func_0030E1F0() == 2)
            func_0030E100();
        func_0030E140(func_00389D20(*(u32 *)(p + 8)) + 1, -1, -1, 1);
        return 0;
    }
    if (step == 2) {
        if (func_0030E1F0() == 2)
            func_0030E100();
        box[0] = 0;
        box[1] = 0x40;
        box[4] = 0x80;
        box[2] = 0x200;
        func_00389E40(p, (u8 *)func_0030D7D0(), -1);
        func_003DB220(0xC, box);
        func_003DB460(0xC, 1);
        return 0;
    }
    if (step == 3) {
        func_003DB480(0xC, 2);
        return 0;
    }
    if (func_0038A010(p, &a, &b, (int *)q) != 0) {
        func_00389B40(a, b, q);
        return 0;
    }
    if (func_0038A330(p) != 0) {
        if (func_0030E1F0() == 2)
            func_0030E100();
        box[1] = 0x40;
        box[0] = 0;
        box[4] = 0x80;
        box[2] = 0x200;
        func_003DB220(0xC, box);
        func_003DB460(0xC, 1);
        if (*(int *)(e + 0x3C) == 6) {
            u8 *s = func_00390760(0x31);

            func_001204B0((char *)(e + 0x80), (char *)s, func_002F2890(*(u32 *)(e + 0x58)));
            func_0030E390(0x13, *(u32 *)(p + 8), -1, -1, 0, 0);
        }
        return 0;
    }
    if (func_0038A3D0(p) != 0) {
        func_003DB480(0xC, 2);
        if (++*(int *)(e + 0x3C) >= 7) {
            switch (*(int *)(p + 8)) {
            case 0x28:
                func_003BA8F0(0x15, *(u32 *)(q + 0x54), -1, -1, -1);
                break;
            case 0x29:
                func_003BA8F0(0x16, *(u32 *)(q + 0x54), -1, -1, -1);
                break;
            case 0x2A:
                func_003BA8F0(0x14, *(u32 *)(q + 0x54), -1, -1, -1);
                break;
            }
            *(int *)(e + 0x3C) = 0;
        }
        *(int *)(e + 0xC) = 0x19F;
        *(int *)(e + 0x10) = 0x19F;
        return 0;
    }
    return 0;
}

/* 0x0038C400, 0x20 bytes, matching. */
int func_0038C400(int k)
{
    int v = 0;

    switch (k) {
    case 0xF:
        v = 1;
        break;
    }
    return v;

}

/* 0x0038C5A0, 0x110 bytes, matching. Whether the current command is at its last step (2 for most kinds,
 * its report's for 0xF / 0x10, 0 for 0x14, else 1). */
int func_0038C5A0(u8 *m)
{
    int v = 1;

    switch (KIND(m)) {
    case 0x0:
        v = 2;
        break;
    case 0x1:
        v = 2;
        break;
    case 0x5:
        v = 2;
        break;
    case 0x6:
        v = 2;
        break;
    case 0x7:
        v = 2;
        break;
    case 0x8:
        v = 2;
        break;
    case 0xA:
        v = 2;
        break;
    case 0xB:
        v = 2;
        break;
    case 0xD:
        v = 2;
        break;
    case 0x2:
        v = 2;
        break;
    case 0x3:
        v = 2;
        break;
    case 0x4:
        v = 2;
        break;
    case 0xF:
        v = func_00389AC0(*(int *)(m + 8));
        break;
    case 0x10:
        v = func_00389AD0(*(int *)(m + 8));
        break;
    case 0x11:
        v = 2;
        break;
    case 0x12:
        v = 2;
        break;
    case 0x13:
        v = 2;
        break;
    case 0x14:
        v = 0;
        break;
    case 0xE:
        v = 2;
        break;
    }
    return v == STEP(m);
}

/* 0x0038C6E0, 0xC bytes, matching. The turn's commands. */
u8 *func_0038C6E0(void)
{
    return CMDS();
}

/* Sound 1 (0x0023AD10) and the next step. */
static inline void cmd_sound(int s)
{
    func_0023AD10(s, 0, 0x2CDC, 0x2CDC, 0x1000);
}

extern u8 g_00500764[], g_00500765[];
extern u16 g_0050074C[];
#define CMD_PAD_READY() ((g_00500764[0] & 1) ? (g_00500765[0] & 1) == 1 : 0)
#define KIND_AT(m, k) (((int *)((m) + 0x7C))[(k) * 0x61])

/* Item ranges of a command's found item (kept in a register by the original). */
static inline int cmd_item_a(int i)
{
    return i >= 0x3B && i < 0x5A;
}

static inline int cmd_item_b(int i)
{
    return (i >= 0x5A && i < 0x63) || i == 0x65;
}

/* 0x0038C910, 0x720 bytes, matching. Runs the turn's commands (up to 4 entries): phase 0 shows the
 * provinces involved; 1 picks what the current entry's step needs (2 wait for a message or the
 * cross button, 3 next step, 4 all done; the next entry when this one is at its last step);
 * 4 shows the forces' changes (0x0031C5C0, one each 6 frames); 5-7 the item found (notice 0xE /
 * 0x18 when the force is the player's, kept by 0x00328360 / 0x00328670); 8 ends. */
void func_0038C910(void)
{
    u8 *m = func_0038C6E0();
    int *kind = (int *)(ENTRY(m) + 0x7C), k;
    int pad = (u16)(CMD_PAD_READY() ? g_0050074C[0] : 0);

    switch (PHASE(m)) {
    case 0:
        func_0038C870(m + 4);
        PHASE(m) = 1;
        break;
    case 1:
        if (func_0038C420(m) != 0)
            break;
        if (KIND_AT(m, *(int *)(m + 0x68C)) == 0x16)
            break;
        if (func_0038C5A0(m) != 0) {
            k = *(int *)(m + 0x68C);
            if (k < 3) {
                if (((int *)(m + 0x200))[k * 0x61] != 0x16) {
                    *(int *)(m + 0x68C) = k + 1;
                    STEP(m) = 0;
                    PHASE(m) = 1;
                } else {
                    PHASE(m) = 4;
                }
            } else {
                PHASE(m) = 4;
            }
        } else if (func_0038C370(KIND_AT(m, *(int *)(m + 0x68C))) != 0 && STEP(m) == 0) {
            PHASE(m) = 3;
        } else if (func_0038C400(KIND_AT(m, *(int *)(m + 0x68C))) != 0) {
            if (STEP(m) == 1)
                PHASE(m) = 2;
            else
                PHASE(m) = 3;
        } else if (KIND_AT(m, *(int *)(m + 0x68C)) == 0x10) {
            if (STEP(m) == 2)
                PHASE(m) = 2;
            else if (func_0038A330(m) != 0)
                PHASE(m) = 2;
            else if (func_0038A470(m) != 0)
                PHASE(m) = 2;
            else
                PHASE(m) = 3;
        } else {
            PHASE(m) = 2;
        }
        break;
    case 2:
        if (func_00375BF0() != 0) {
            if (func_00375B90() == 1) {
                func_0023AA40();
                STEP(m)++;
                PHASE(m) = 1;
            }
            break;
        }
        k = *kind;
        if (k == 1 || k == 10 || k == 8 || k == 0 || k == 0xD) {
            if (g_007B9F30[0] != 0 && g_007B9F3C[0] < g_007B9F38[0]) {
                STEP(m)++;
            } else if (pad == 0x40) {
                if (STEP(m) == 1 || STEP(m) == 1 || STEP(m) == 1 || STEP(m) == 1) {
                    cmd_sound(1);
                    STEP(m)++;
                } else {
                    func_0023AA40();
                    cmd_sound(1);
                    PHASE(m) = 1;
                }
            } else if (g_007B9F38[0] % 2 == 1) {
                cmd_sound(3);
            }
        } else if (k == 0xE) {
            if (func_003DFAB0(g_007B9ED0, 0) != 0) {
                func_0023AA40();
                cmd_sound(1);
                STEP(m)++;
                PHASE(m) = 1;
            }
        } else if (pad == 0x40) {
            func_0023AA40();
            cmd_sound(1);
            STEP(m)++;
            PHASE(m) = 1;
        }
        break;
    case 3:
        STEP(m)++;
        PHASE(m) = 1;
        break;
    case 4:
        if (*(int *)(m + 0x69C) < 5) {
            (*(int *)(m + 0x69C))++;
            break;
        }
        func_0031C5C0((void *)(m + 4), *(int *)(m + 0x698));
        if (++*(int *)(m + 0x698) >= 4) {
            *(int *)(m + 0x69C) = 0;
            PHASE(m) = 5;
        }
        func_0039F960();
        break;
    case 5:
        if (func_002FB2A0(*(int *)(m + 4)) != 0 && func_00328190(*(int *)(m + 8)) == 0
            && *(int *)(m + 8) != 99)
            func_0030E390(0xE, *(int *)(m + 8), -1, -1, 0, 0);
        PHASE(m) = 6;
        break;
    case 6:
        func_003280F0(*(int *)(m + 8), 1);
        PHASE(m) = 7;
        break;
    case 7:
        if (func_002FB2A0(*(int *)(m + 4)) != 0) {
            if ((cmd_item_a(*(int *)(m + 8)) && func_003285D0(*(int *)(m + 8)) != 0)
                || (cmd_item_b(*(int *)(m + 8)) && func_003289D0() != 0)) {
                func_0030E390(0x18, *(int *)(m + 8), -1, -1, 0, 0);
            } else if (cmd_item_a(*(int *)(m + 8)) && func_003285D0(*(int *)(m + 8)) == 0) {
                func_00328360(*(int *)(m + 8));
            } else if (cmd_item_b(*(int *)(m + 8)) && func_003289D0() == 0) {
                func_00328670(*(int *)(m + 8));
            }
        }
        PHASE(m) = 8;
        break;
    case 8:
        func_0038C7D0(0);
        if (*(int *)(m + 8) == 0x31)
            func_0030CC20(0xE);
        break;
    }
}

/* ---- More command steps (table 0x00417670) ---- */

/* 0x00389150, 0x78 bytes, matching. A command step: window 1 opens at (0x40, 0x50) in step 0, closes in
 * step 2. */
int func_00389150(u8 *m)
{
    int b[5];

    switch (STEP(m)) {
    case 0:
        b[0] = 0x40;
        b[1] = 0x50;
#ifdef SW2E_PC
        b[2] = b[3] = b[4] = 0;          /* (the original leaves them unset) */
#endif
        func_003DB220(1, b);

        func_003DB460(1, 2);
        break;
    case 1:
        break;
    case 2:
        func_003DB480(1, 2);
        break;
    }
    return 0;

}

/* 0x003892C0, 0xFC bytes, matching. A command step: in step 0 (for the player's force) notice 0x30 about
 * the entry's officer (0x0032E960); step 1 clears the answered notice and opens window 3 at
 * (0xA0, 0x60); step 2 closes it. */
int func_003892C0(u8 *m)
{
    int o = E32(m, 0x80), b[5];
    int f = *(int *)(m + 4);

    switch (STEP(m)) {
    case 0:
        if (func_002FB2A0(f) != 0) {
            func_0032E960(o);
            func_0030E140(0x30, func_002F8F20(o), -1, -1);
        }
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        b[0] = 0xA0;
        b[1] = 0x60;
#ifdef SW2E_PC
        b[2] = b[3] = b[4] = 0;          /* (the original leaves them unset) */
#endif
        func_003DB220(3, b);
        func_003DB460(3, 2);
        break;
    case 2:
        func_003DB480(3, 2);
        break;
    }
    return 0;

}

/* 0x003893C0, 0xCC bytes, matching. A command step: in step 0 notice 0x31 (+0x84 unset), 0x20 (+0x88
 * unset) or 0x21 about the entry's officer's force; step 1 clears the answered notice. */
int func_003893C0(u8 *m)
{
    int *e = (int *)(ENTRY(m) + 0x80);
    int o = e[0], k;

    switch (STEP(m)) {
    case 0:
        if (e[1] != 0) {
            if (e[2] != 0)
                k = 0x21;
            else
                k = 0x20;
        } else {
            k = 0x31;
        }
        func_0030E140(k, func_002F8F20(o), -1, -1);
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        break;
    }
    return 0;

}

/* 0x003899E0, 0x70 bytes, matching. A command step: window 9 opens at (0x93, 0x48) in step 0, closes in
 * step 2. */
int func_003899E0(u8 *m)
{
    int b[5];

    switch (STEP(m)) {
    case 0:
        b[0] = 0x93;
        b[1] = 0x48;
#ifdef SW2E_PC
        b[2] = b[3] = b[4] = 0;          /* (the original leaves them unset) */
#endif
        func_003DB220(9, b);
        func_003DB460(9, 2);
        break;
    case 2:
        func_003DB480(9, 2);

        break;
    }
    return 0;

}

/* 0x0038A3D0, 0x9C bytes, matching. Whether the current command's step is one past the end of its
 * report part (entry +0xB8). */
int func_0038A3D0(u8 *m)
{
    u8 *q = ENTRY(m) + 0x80;
    int step = STEP(m);
    int k;

#ifdef SW2E_PC
    k = 0x24;                            /* (the original leaves it unset; the callees ignore it) */
#endif
    switch (*(int *)(m + 8)) {
    case 0x28:
        k = 0x24;
        break;
    case 0x29:
        k = 0x25;
        break;
    case 0x2A:
        k = 0x26;
        break;
    }
    return step == func_00389D60(k, *(int *)(q + 0x38)) + func_00389AC0(k) + 1;

}

/* 0x0038AB70, 0x8 bytes, matching. A command step with nothing to do. */
int func_0038AB70(u8 *m)
{
    (void)m;
    return 0;
}

/* 0x00381390, 0x648 bytes, matching. Draws officer `o`'s card (0x00380A40) while a command changes it, at
 * step `t` (0-1) of the change: its soldiers rec[0] + delta x t (at most 99999, as text and
 * gauge), the special mark (officers 400-0x19E or 0x003A0040), and its four values: once the
 * change is over and its level changed (rec[9] / rec[10]) the new values blink against the old
 * ones (rec[5]-rec[8] / 0x002F39F0, 0x002F4C40, 0x002F4DD0, 0x002F4F60; the level-up marks), else
 * the old ones (rec[1]-rec[4]); the skill mark for the first 0x1C officers from level 10. */
/* Whether officer `o` is one of the special ones (400-0x19E). */
static inline int special_officer(int o)
{
    return o >= 400 && o < 0x19F;
}

static inline int special_a(int o)
{
    int ok = 0;

    if (o >= 400 && o < 0x19F)
        ok = 1;
    return ok;
}

void func_00381390(float t, int c, int o, int x, int y, int delta, int *rec)
{
    char buf[16];
    int plain;
    int old = rec[0], v = old + (int)((float)delta * t);
    int sp;

    if (v < 0)
        v = 0;
    v = v < 99999 ? v : 99999;
    func_001204B0(buf, g_00459578, v);
    func_00380A40(c, o, x, y, 0, t >= 1.0f ? 0 : rec[9] - rec[10], 1);
    TEXT_AT(14.0f, buf, x + 0x54, y + 0x61, 1, 0, 6);
    GAUGE_AT((float)old / 99999.0f, (float)v / 99999.0f, 1.0f, x + 0x54, y + 0x70, 0, 5, 0xC, 0x5C, 1);
    sp = 0;
    if (!(o < 400) && o < 0x19F)
        sp = 1;
    if (sp || (!special_officer(o) && func_003A0040(o) != 0))
        func_003B5930(x + 0x3C, y + 0x3C, 0, 1);
    plain = 1;
    if (!(t < 1.0f) && rec[9] != rec[10]) {
        int n;
        u8 a;

        plain = 0;
        func_001ABE40((u8 *)PS2_PTR(c), 0x121, x + 100, y + 0x3C, 0, -1, -1, 0x80, 1, 0);
        if (o < 0x1C && rec[9] < 10 && rec[10] >= 10) {
            func_003B56E0(1, 0, x + 0x6A, y + 0xC8, 0, 1);
            func_001ABE40((u8 *)PS2_PTR(c), 0x170, x + 0x84, y + 0xC0, 0, -1, -1, 0x80, 1, 0);
        }
        n = ++rec[0xB];
        if (n % 60 > 30)
            n = 60 - n;
        a = (u8)((n << 7) / 30);
        func_001A8EB0((float)func_002F39F0(o) / 350.0f, (float)rec[5] / 350.0f, 0.0f, 1.0f, x + 0x54, y + 0x84, 0, 6, 0xD, 0, 0x5C, 1, a, a);
        func_001A8EB0((float)func_002F4C40(o) / 350.0f, (float)rec[6] / 350.0f, 0.0f, 1.0f, x + 0x54, y + 0x96, 0, 7, 0xE, 0, 0x5C, 1, a, a);
        func_001A8EB0((float)func_002F4DD0(o) / 250.0f, (float)rec[7] / 250.0f, 0.0f, 1.0f, x + 0x54, y + 0xA8, 0, 8, 0xF, 0, 0x5C, 1, a, a);
        func_001A8EB0((float)func_002F4F60(o) / 250.0f, (float)rec[8] / 250.0f, 0.0f, 1.0f, x + 0x54, y + 0xBA, 0, 9, 0x10, 0, 0x5C, 1, a, a);
    }
    if (plain) {
        GAUGE_AT((float)rec[1] / 350.0f, 0.0f, 1.0f, x + 0x54, y + 0x84, 0, 6, 0, 0x5C, 1);
        GAUGE_AT((float)rec[2] / 350.0f, 0.0f, 1.0f, x + 0x54, y + 0x96, 0, 7, 0, 0x5C, 1);
        GAUGE_AT((float)rec[3] / 250.0f, 0.0f, 1.0f, x + 0x54, y + 0xA8, 0, 8, 0, 0x5C, 1);
        GAUGE_AT((float)rec[4] / 250.0f, 0.0f, 1.0f, x + 0x54, y + 0xBA, 0, 9, 0, 0x5C, 1);
    }
    if (o < 0x1C && rec[9] >= 10)
        func_003B56E0(1, func_00328B00(o) == 1, x + 0x6A, y + 0xC8, 0, 1);
}
