/*
 * panel_draws.c - window frames, name entry and save slots of the officer creation screen, the
 * post-battle item and weapon panels, value bars and gauges, nine-part frames, and the search for
 * the nearest units of an actor.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_PANEL_DRAWS_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original callers set the floats up last (the callee's real order). */
#define SW2E_OWN_PROTO_func_001A8EB0
void func_001A8EB0(int, int, int, int, int, int, int, int, unsigned char, unsigned char, float, float, float, float);
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *, int, int, int, int, int, float);
#define VALUE_TEXT(size, ...) func_002C4F40(__VA_ARGS__, size)
#define SW2E_OWN_PROTO_func_002C5160   /* (and no last argument) */
void func_002C5160(char *, int, int, int, int, int, float);
#define SPACED_TEXT(size, ...) func_002C5160(__VA_ARGS__, size)
#define SW2E_OWN_PROTO_func_003D4080   /* an alpha byte */
void func_003D4080(int, int, int, int, int, unsigned char, int);
#define SW2E_OWN_PROTO_func_003D4600   /* the original calls here pass a pointer */
void func_003D4600(int, int, int, int, int, unsigned char *);
#define CURSOR_BOX func_003D4600
#define SW2E_OWN_PROTO_func_003E3470   /* no byte masks */
void func_003E3470(int, int, int, int, int, int, int, int, int, int);
#define VALUE_BAR(a, b, c, d, ...) func_001A8EB0(__VA_ARGS__, a, b, c, d)
#else
#define VALUE_BAR func_001A8EB0
#define CURSOR_BOX(x, y, w, h, layer, p) func_003D4600(x, y, w, h, layer, PS2_ADDR(p))
#define VALUE_TEXT func_002C4F40
#define SPACED_TEXT(size, ...) func_002C5160(size, __VA_ARGS__, 0)
#endif
#define func_003E1800 func_003E1800_shared   /* (static here) */
#include "sw2e_protos.h"
#undef func_003E1800
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_007BF6F0[];

int func_001204B0(char *to, const char *f, ...);   /* sprintf */

/* First byte of a two-byte (Shift-JIS like) character. */
static inline int is_lead_byte(int c)
{
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xF0) || (c >= 0xFA && c < 0xFD);
}

/* 0x003D4500, 0xF4 bytes, matching. Draws part (u, v, uw, vh) of image 0x2A of the creation screen's
 * sprite bank at (x, y, w, h) with normal blending, on layer `layer` + 1. */
void func_003D4500(int x, int y, int w, int h, int u, int v, int uw, int vh, int layer, u8 alpha)
{
    u8 *p = func_001050F0();

    /* A+D: ALPHA_2? = 0x8000000044 (normal blending). */
    *(unsigned long long *)(p + 0x10) = 0x8000000044ULL;
    *(unsigned long long *)(p + 0x18) = 0x43;
    func_00105230(p, layer + 1);
    func_001ABEA0(func_00376810(), 0x2A, x, y, 0, w, h, u, v, uw, vh, alpha, layer + 1, 0);
}

extern u32 g_0043C120[];                /* message strings of the creation screen */
extern u32 g_0045C478[];                /* the character grid's text */
extern u8 g_0056CCC8[];                 /* the font's colour bytes */
#define TEXT_ALPHA(a) (g_0056CCC8[0] = (a), g_0056CCC8[1] = (a), g_0056CCC8[2] = (a), g_0056CCC8[3] = (a))
#define MSG(i) ((char *)PS2_PTR(g_0043C120[i]))
static inline int no_letter(u8 c)
{
    return is_lead_byte(c) || c == 0x40 || c == 0;
}
static inline u8 *first_name(u8 *st, int k)
{
    u8 *names = st + 0x404;

    return k == 1 ? names + 1 : names + 10;
}

/* 0x003D5080, 0x43C bytes, matching. Name entry page of the officer creation screen: the window, the
 * title image, the 6 x 17 character grid with the cursor box, and the help message. Outside
 * state 3 only the empty window and message 0x187 are drawn. */
void func_003D5080(int x, int y, int w, int h, u8 alpha)
{
    u8 buf[4];
    int r;
    int px;
    int py;
    u8 *base;
    int c;
    u8 *st;
    int no_cursor;
    int cx;
    u32 cw;
    int cy;
    u32 ch;
    int msg;
    const u8 *chars;
    u8 code;

    base = func_003766C0();
    st = base;
    no_cursor = 0;
#ifdef SW2E_PC
    msg = cx = cy = cw = ch = 0;        /* the original leaves them unset in some states */
#endif
    if (*(int *)(st + 0x9A4) != 3) {
        func_003D4080(x, y, 0, w, h, (u8)alpha / 2u, 1);
        func_001A7DC0(MSG(0x187), 0x80, 1);
        return;
    }
    switch (*(int *)st) {
    case 0:
        no_cursor = 1;
        alpha = (u8)((alpha & 0xFFu) >> 1);
        msg = *(int *)(st + 8) == 2 ? 0x188 : 0x187;
    case 1:
        func_003D4080(x, y, 0, 0x1F8, 0x98, alpha, 1);
        px = x + 0x2C;
        py = y + 0x71;
        r = *(int *)st == 1 ? 0x29 : 0x28;
        func_001ABEA0(func_00376810(), r, px, py, 0, 0x50, 0x18, 0, 0x60, 0x50, 0x18,
                      alpha & 0xFF, 1, 0);
        if (*(int *)(st + 0xC) == 0) {
            cx = px - 8;
            cy = py - 8;
            cw = 0x60;
            ch = 0x28;
        }
        chars = (const u8 *)PS2_PTR(g_0045C478[0]);
        py = y + 0x11;
        px = x + 0x99;
        for (r = 0; r < 6; r++) {
            for (c = 0; c < 0x11; c++) {
                code = chars[r * 0x11 + c];
                if (no_letter(code)) {
                    px += 0x10;
                } else {
                    TEXT_ALPHA(alpha);
                    buf[0] = code;
                    buf[1] = 0;
                    VALUE_TEXT(16.0f, (char *)buf, px + 2, py, 1, 0, 6);
                    TEXT_ALPHA(0x80);
                    if (*(int *)(st + 0xC) - 1 == c && *(int *)(st + 0x10) == r) {
                        cx = px - 8;
                        cy = py - 8;
                        cw = 0x20;
                        ch = 0x20;
                    }
                    px += 0x16;
                }
            }
            px = x + 0x99;
            py += 0x14;
        }
        if (!no_cursor)
            CURSOR_BOX(cx, cy, cw, ch, 1, st + 0x98C);
        if (*(int *)st == 1)
            msg = func_00147070(first_name(st, st[0x21])) > 0 ? 0x18A : 0x189;
        break;
    }
    func_001A7DC0(MSG(msg), 0x80, 1);
}

/* 0x003D54C0, 0x430 bytes, matching. The two name boxes of the officer creation screen (sliding boxes at
 * +0x9E8, names at +0x405 / +0x40E, 8 characters each, empty places as dashes), the cursor box
 * and the bottom button line (box at +0xA10). */
#define LEAD_BYTE(c) (((c) >= 0x80 && (c) < 0xA0) || ((c) >= 0xE0 && (c) < 0xF0) || ((c) >= 0xFA && (c) < 0xFD))
static inline int name_label(int k)
{
    switch (k) {
    case 0:
        return 0x18;
    case 1:
        return 0;
    case 2:
        break;
    }
    return 0x30;
}

void func_003D54C0(void)
{
    u8 buf[15];                         /* the character to draw */
    short xy[4];                        /* (func_001AE550 writes a whole rectangle) */
    u8 al;
    u8 *base;
    u8 *st;
    int sel;
    int k;
    int i;
    int x4;
    int y1;
    u8 *name;
    int n;
    int y2;
    u8 *w;
    u8 *names;
    int id;
    int x0;
    int y0;

    base = func_003766C0();
    st = base;
    names = st + 0x404;
    sel = *(int *)(st + 8);
    for (k = 0, w = st; k < 2; k++, w += 0x14) {
        func_001AE550(1.0f, w + 0x9E8, xy, &al, 0);
        x0 = xy[0];
        y1 = xy[1];
        if (sel == k)
            func_002C8500(x0, y1, 0, 0xDC, 0x18, al, 1);
        else
            func_002C80A0(x0, y1, 0, 0xDC, 0x18, al, 1);
        id = sel == k ? 0x1F : 0x1E;
        func_001ABEA0(func_00376810(), id, x0 + 0x10, y1, 0, 0x38, 0x18, 0, name_label(k), 0x38, 0x18, al, 1, 0);
        name = k == 1 ? names + 1 : names + 10;
        n = func_00147070(name);
        y2 = y1 + 4;
        x0 = x0 + 0x4C;
        for (i = 0; i < 8; i++) {
            if (i < n) {
                if (LEAD_BYTE(name[i]) == 1) {
                    buf[0] = name[i];
                    buf[1] = name[i + 1];
                    buf[2] = 0;
                } else {
                    buf[0] = name[i];
                    buf[1] = 0;
                }
                VALUE_TEXT(16.0f, (char *)buf, x0 + 2, y2, 1, 0, 6);
            } else {
                func_003D43D0(x0, y2 + 0xC, 0, 0x10, al, 1);
            }
            x0 += 0x10;
        }
    }
    if (*(int *)st == 1 && *(int *)(st + 0x9A4) == 3) {
        x0 = st[0x22 + sel] * 0x10 + 0x54;
        y0 = sel * 0x18 + 0x4C;
        CURSOR_BOX(x0 - 8, y0 - 8, 0x20, 0x20, 1, st + 0x974);
    }
    func_001AE550(1.0f, st + 0xA10, xy, &al, 0);
    if (sel == 2 && *(int *)(st + 0x9A4) == 3) {
        x4 = xy[0];
        y0 = xy[1];
        func_002C6040(-0x3C, y0 - 4, 0x100, 0x20, 1, al);
        func_003B4DE0(x4, y0, 0, al, 1, 1, 0);
    } else {
        x0 = xy[0];
        y0 = xy[1];
        if (func_00378960() == 0)
            func_003B4DE0(x0, y0, 0, al, 1, 0, 1);
        else
            func_003B4DE0(x0, y0, 0, al, 1, 0, 0);
    }
}

/* 0x003D6510, 0x2D8 bytes, matching. Button list of the officer creation screen's sub pages (sliding
 * boxes at +0xAB0, selection +0x4C): 4 buttons from the (image, row) table 0x0041CDC0 or
 * 0x0041CDA0 depending on the page state +0x41C. */
void func_003D6510(void)
{
    u8 *st = func_003766C0();
    int *cur = (int *)(st + 0x4C);
    u8 al;
    short xy[4];                        /* (func_001AE550 writes a whole rectangle) */
    int a[4][2] = {{38, 1}, {38, 2}, {38, 3}, {38, 4}};
    int b[4][2] = {{15, 0}, {15, 1}, {15, 4}, {38, 0}};
    int y;
    int sel;
    int k;
    int (*list)[2];
    int count;
    int id;
    int row;
    int x;

#ifdef SW2E_PC
                          /* the original leaves it unset for other states */
#endif
    switch (*(int *)(st + 0x41C)) {
    case 0x36:
    case 0x37:
    case 0x38:
        list = a;
        count = 4;
        break;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        list = b;
        count = 4;
        break;
    }
    sel = *cur;
    for (k = 0; k < count; k++) {
        func_001AE550(1.0f, st + 0xAB0 + k * 0x14, xy, &al, 0);
        x = xy[0];
        y = xy[1];
        id = list[k][0];
        row = list[k][1];
        if (sel == k)
            func_002C8500(x, y, 0, 0x50, 0x18, al, 1);
        else
            func_002C80A0(x, y, 0, 0x50, 0x18, al, 1);
        func_001ABEA0(func_00376810(), id, x + 0x10, y, 0, 0x30, 0x18, 0, row * 0x18, 0x30, 0x18,
                      al, 1, 0);
    }
}

/* 0x003DAF70, 0x138 bytes, matching. Post-battle: builds the item record of the current player's found
 * item (19-byte records at 0x00428B78; record 0x1D for result 0x1A) and draws its panel. */
void func_003DAF70(void)
{
    u8 *s = func_0021A630();
    int cur = *(int *)(s + 0x1C);
    u8 *p = s + cur * 0x52 + 0x1008;
    const u8 *rec;
    u8 buf[20];
    int k, i;

    k = func_002F57A0(p[p[0x51] * 0x14]);
    if (((int *)(s + 0x1674))[*(int *)(s + 0x1C)] == 0x1A)
        k = 0x1D;
#ifdef SW2E_PC
    rec = (const u8 *)PS2_PTR(0x00428B78 + k * 0x13);
#else
    {
        extern u8 g_00426620[];

        rec = g_00426620 + k * 0x13 + 0x2558;
    }
#endif

    buf[0] = rec[0];
    buf[1] = rec[1];
    for (i = 0; i < 8; i++) {
        if (rec[3 + i] < 10) {
            buf[2 + i] = rec[3 + i];
            buf[10 + i] = rec[11 + i];
        } else {
            buf[2 + i] = 10;
            buf[10 + i] = 0;
        }
    }
    buf[18] = rec[2];
    buf[19] = 0;
    func_0019DDC0(buf);
    func_002CFF20(*(int *)(s + 0x28), *(int *)(s + 0x2C), 0x92, 0x4E, 0xDC, 200, 0, buf, 0, 0);
}

extern char g_0045C578[];               /* "%d" */
extern u32 g_0042DC10[];                /* weapon kind names: PS2 string addresses */
extern u8 g_00428138[];                 /* attack value of each weapon kind */
#define NAME_OF(i) ((u8 *)PS2_PTR(g_0042DC10[i]))
extern int g_0056CCA4[];                /* the font's colour ints and scales */
extern float g_0056CCC0[];
#define SET_COLOUR(c) (g_0056CCA4[3] = g_0056CCA4[2] = g_0056CCA4[1] = g_0056CCA4[0] = (c))

/* 0x003DDBD0, 0x3D8 bytes, matching. Post-battle weapon panel: window, "new" mark (mark == 1), weapon
 * name, picture, level stars, attack value, and its skill slots (rec[0x12] of them) with the
 * selection box. `bank` / `tex` are PS2 addresses of sprite banks. Nothing but the window when
 * `hide` is set. */
void func_003DDBD0(int bank, int tex, int x, int y, int w, int h, int layer, u8 *rec, int mark,
                   int hide)
{
    char text[64];
    u8 *box;
    int kind;
    int i;
    int xx;
    int yy;
    u8 *r;

    box = func_0021A630() + 0x115C;
    func_002C7310(x, y, 0, w, h, 0x80, layer);
    if (hide != 0)
        return;
    if (mark == 1)
        func_001ABE40((u8 *)PS2_PTR(bank), 0x28, x + 0x9A, y - 0xF, 0, -1, -1, 0x80, layer, 0);
    if ((u8)(rec[0] == 0x78 ? 3 : rec[0] % 4) >= 3) {
        SPACED_TEXT(20.0f, (char *)NAME_OF((int)rec[0]), x + 0x10, y + 8, 0xBC, layer, 0);
    } else {
        SET_COLOUR(6);
        g_0056CCC0[0] = 20.0f;
        g_0056CCC0[1] = 20.0f;
        func_00146B40(NAME_OF(rec[0]), x + 0x10, y + 8, 0xBC, 0x14, layer, 0);
        g_0056CCC0[0] = 16.0f;
        g_0056CCC0[1] = 16.0f;
        SET_COLOUR(5);
    }
    func_002CDD40(tex, x + 0x10, y + 0x20, 0x68, 0x4E, 0, rec[0]);
    func_002D6930(0, x + 0x7C, y + 0x20, 0, -1, -1, layer, 0x80);
    func_002CDD90(bank, x + 0xB8, y + 0x1C, 0x18, 0x14, layer, rec[1]);
    func_002D6930(1, x + 0x7C, y + 0x32, 0, -1, -1, layer, 0x80);
    func_001204B0(text, g_0045C578, g_00428138[rec[0]] + (signed char)rec[0x13]);
    VALUE_TEXT(16.0f, text, x + 0xAC, y + 0x44, layer, 0, 6);
    for (i = 0; i < rec[0x12]; i++) {
        r = &rec[i];
        yy = y + (i / 2 * 0x14 + 0x72);
        xx = x + (i % 2 * 0x50 + 0x10);
        func_002CFA00(bank, x + (i % 2 * 0x50 + 0x10), y + (i / 2 * 0x14 + 0x72), 0, -1, -1,
                      0x80, layer, r[2], r[10], ((int *)box)[i + 0x21], 0);
        if (*(int *)(box + 0x18) == 1 && i == *(int *)(box + 0x20))
            func_002C69D0(xx - 2, yy - 1, 0, 0x4C, 0x16, 0x80, layer);
    }
}

/* 0x003DE580, 0x180 bytes, matching. Post-battle weapon page: draws the weapon panel (box at +0x115C) and
 * puts the help line of the selected item or skill (message 0..15 from table 0x0041CF00). */
void func_003DE580(void)
{
    u8 *s = func_0021A630();
    u8 *box = s + 0x115C;
    u8 c = *(u8 *)PS2_PTR(0x0069395E);
    short xy[4];                        /* (func_001AE550 writes a whole rectangle) */
    u8 al;
    int v;
#ifdef SW2E_PC
#define HELP_MSG ((int *)PS2_PTR(0x0041CF00))
#else
    extern int g_0041CF00[];
#define HELP_MSG g_0041CF00
#endif

    if (c == 0 || c == 0xFF)
        v = 0;
    else
        v = 1;
    if (v != 0)
        return;

    func_003DDA00();
    func_001AE550(1.0f, box, xy, &al, 0);
    func_003DE3A0(0x18, 0x4E);
    func_003DDBD0(*(int *)(s + 0x28), *(int *)(s + 0x2C), 0x10C, 0x4E, 0xDC, 200, 0, box + 0x3C, 0,
                  0);

    v = 0x10;
    if (*(int *)(box + 0x18) == 0) {
        int k = *(int *)(box + 0x1C);

        if (k != 6) {
            typedef struct { float a, b; } F2;
            F2 r = ((F2 (*)[6])(s + 0x16EC))[*(int *)(s + 0x1C)][k];
            int e = *(int *)&r.a;

            if (e < 0x10)
                v = HELP_MSG[e];
        }
    } else if (*(int *)(box + 0x18) == 1) {
        u8 b = box[*(int *)(box + 0x20) + 0x3E];

        if (b < 10)
            v = HELP_MSG[b];
    }
    if (v < 0x10)
        func_003838B0(PS2_ADDR(func_00373030(v)), 2);
#undef HELP_MSG
}

/* Clamps a ratio to [0, 1] the way the original tests it. */
static float clamp01(float v)
{
    float t = v > 0.0f ? v : 0.0f;

    if (t > 1.0f)
        return 1.0f;
    if (v <= 0.0f)
        return 0.0f;
    return v;
}

extern u8 g_00772670[];

/* 0x003DF5C0, 0x3A4 bytes, matching. Three value bars (maxima at 0x0041D008; the third value is offset by
 * 0x78): old value `from[k]`, new value `to[k]` and the gain between them, as ratios. */
void func_003DF5C0(int x, int y, int layer, u32 *from, u32 *to)
{
    u32 max[3] = {100, 50, 120};
    float a[3];
    float b[3];
    float d[3];
    int k;
    int t;
    u8 *o;
    int f;

    o = g_00772670;
    for (k = 0; k < 3; k++) {
        f = from[k];
        t = to[k];
        if (k == 2) {
            f -= 0x78;
            t -= 0x78;
        }
        a[k] = (float)(u32)f / (float)max[k];
        a[k] = (a[k] > 0.0f ? a[k] : 0.0f) > 1.0f ? 1.0f : (a[k] > 0.0f ? a[k] : 0.0f);
        b[k] = (float)(u32)t / (float)max[k];
        b[k] = (b[k] > 0.0f ? b[k] : 0.0f) > 1.0f ? 1.0f : (b[k] > 0.0f ? b[k] : 0.0f);
        d[k] = (float)(u32)(t - f) / (float)max[k];
        d[k] = (d[k] > 0.0f ? d[k] : 0.0f) > 1.0f ? 1.0f : (d[k] > 0.0f ? d[k] : 0.0f);
    }
    func_002C5AE0(o);
    for (k = 0; k < 3; k++)
        VALUE_BAR(a[k], d[k], b[k], 1.0f, x + 0x50, y + (0x76 + k * 0x12), 0, 10, 0x11, 0x11,
                  0x60, layer, 0x80, o[4]);
}

/* The nine shown officers (PS2 addresses, 0 = none). */
#define SHOWN ((ps2ptr *)g_007BF6F0)

/* 0x003E1800, 0x78 bytes, matching. Whether battle officer `o` is a first-side commander in play. */
static int func_003E1800(u8 *o)
{
    u32 f;
    u8 *u;

    if (o == 0)
        return 0;
    f = *(u32 *)(o + 0xB8);
    if ((f & 1) == 0)
        return 0;
    if ((f & 2) != 0)
        return 0;
    if ((f & 0x200) == 0)
        return 0;
    u = PS2_LOADP(u8 *, (o + 0x10));
    if (u == 0)
        return 0;
    return u[0x79] == 0;
}

/* 0x003E1880, 0x64 bytes, matching. Puts battle officer `o` (when 0x003E1800 shows it) in the first free
 * one of the nine shown-officer slots (PS2 addresses). */
void func_003E1880(u8 *o)
{
    u32 k;

    if (func_003E1800(o) == 0)
        return;
    for (k = 0; k < 9; k++) {
        if (SHOWN[k] == 0) {
            SHOWN[k] = PS2_ADDR(o);
            return;
        }
    }
}

/* 0x003E18F0, 0x38 bytes, matching. Empties the slot that holds `p`. */
void func_003E18F0(int p)
{
    u32 k;

    for (k = 0; k < 9; k++) {
        int x = SHOWN[k];

        if (x == p)
            SHOWN[k] = 0;
    }
}

#define NEAR_MAX 3

typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 5; } SBits8_3E1930;
#define SFLAG(u, o) ((SBits8_3E1930 *)((u) + (o)))

#pragma push
#pragma opt_unroll_loops on
/* 0x003E1930, 0x4A0 bytes, matching. Fills `out` (PS2 addresses) with up to 3 units near unit `u` within
 * distance `r`, from the 9-slot list 0x007BF6F0 (dead entries are removed from it): units with
 * byte +0x14E < 2 go first, the others sorted by distance. Returns how many were found. */
u32 func_003E1930(float r, u8 *u, u32 *out)
{
    float dist[NEAR_MAX];
    float r2;
    float d;
    u32 count;
    u32 k;
    int at;
    int j;
    u8 *o;
    u8 *t;
    u32 n;     /* the motion flags of `t`, then its place */

    if (SFLAG(u, 0x19E)->f2)
        return 0;
    r2 = r * r;

    dist[0] = 125000.0f;
    dist[1] = 125000.0f;
    dist[2] = 125000.0f;
    count = 0;
    for (k = 0; k < 9; k++) {
        if (SHOWN[k] == 0)
            continue;
        o = (u8 *)PS2_PTR(SHOWN[k]);
        if (!func_003E1800(o)) {
            func_003E18F0(PS2_ADDR(o));
            continue;
        }
        t = (u8 *)PS2_PTR(*(ps2ptr *)(o + 0x14));
        if (t == u)
            continue;
        if (!func_00271300(t))
            continue;
        if (SFLAG(t, 0x19E)->f2)
            continue;
        n = *(u32 *)((u8 *)PS2_PTR(*(ps2ptr *)(t + 0x210)) + 0x18);
        if (!(n & 0x400000) || (n & 0x8000000))
            continue;
        if (SFLAG(t, 0x19C)->f1)
            continue;
        if (!func_003E2130(u, t))
            continue;
        d = v_dist2(u + 0x90, t + 0x90);
        if (d <= r2) {
            if (t[0x14E] < 2) {
                n = 0;
            } else {
                for (n = 0; n < count; n++) {
                    if (((u8 *)PS2_PTR(out[n]))[0x14E] >= 2 && d < dist[n])
                        break;
                }
            }
            at = n;
            if ((u32)at < NEAR_MAX) {
                for (j = 1; j >= at; j--) {
                    out[j + 1] = out[j];
                    dist[j + 1] = dist[j];
                }
                out[at] = PS2_ADDR(t);
                dist[at] = d;
                if (count < NEAR_MAX)
                    count++;
            }
        }
    }
    return count;
}
#pragma pop

/* 0x003E3520, 0x24C bytes, matching. Gauge: border, black back, and the filled part of `value` out of
 * 45000 in colour `kind` (two colours at 0x0045D0F0); kind 0 fills from the right. Above 45000
 * the bar is full in a darker shade and the excess is drawn over it lighter. */
void func_003E3520(int x, int y, int z, int w, int h, int layer, u32 kind, int value)
{
    u8 col[2][4] = {{0x24, 0x2B, 0x6A, 0x80}, {0x55, 0x20, 0x2A, 0x80}};
    u8 *c;
    int len;
    int left;

    func_003E3470(x - 1, y - 1, z, w + 2, h + 2, 0x80, 0x80, 0x80, 0x40, layer);
    func_003E3470(x, y, z, w, h, 0, 0, 0, 0x80, layer);
    left = x;
    if (value > 45000) {
        if (kind == 0) {
            left += w;
            left -= w;
        }
        c = col[kind];
        func_003E3470(left, y, 0, w, h, c[0] - 8, c[1] - 8, c[2] - 8, c[3], layer);
        len = w * (value - 45000) / 45000;
        if (kind == 0) {
            x += w;
            x -= len;
        }
        func_003E3470(x, y, 0, len, h, c[0] + 0x10, c[1] + 0x10, c[2] + 0x10, c[3], layer);
    } else {
        len = w * value / 45000;
        if (kind == 0) {
            left += w;
            left -= len;
        }
        c = col[kind];
        func_003E3470(left, y, 0, len, h, c[0] - 8, c[1] - 8, c[2] - 8, c[3], layer);
    }
}

#ifdef SW2E_PC
extern ps2ptr g_0045D838_a;              /* the frames' sprite bank */
#define g_0045D838 ((u8 *)PS2_PTR(g_0045D838_a))
#else
extern u8 *g_0045D838;
#endif

/* 0x003E3770, 0x214 bytes, matching. Nine-part window frame (corners, edges, middle) of size w x h from
 * images 0xB / kind + 0xC of the frame bank; tables 0x0041D060 (places), 0x0041D0B0 (sizes),
 * 0x0041D100 / 0x0041D150 (texture parts). */
void func_003E3770(int x, int y, int z, int w, int h, int layer, int kind, int alpha)
{
        int w2 = w - 24;
    int h2 = h - 24;
    struct { u8 r, g, b, a; } rgba = {alpha, alpha, alpha, 0x80};
    int pos[9][2] = {{0, 0}, {16, 0}, {w2 + 16, 0}, {0, 16}, {16, 16}, {w2 + 16, 16}, {0, h2 + 16}, {16, h2 + 16}, {w2 + 16, h2 + 16}};
    int size[9][2] = {{16, 16}, {w2, 16}, {8, 16}, {16, h2}, {w2, h2}, {8, h2}, {16, 8}, {w2, 8}, {8, 8}};
    int uv[9][2] = {{0, 0}, {16, 0}, {32, 0}, {0, 16}, {16, 16}, {32, 16}, {0, 32}, {16, 32}, {32, 32}};
    int uvs[9][2] = {{16, 16}, {16, 16}, {8, 16}, {16, 16}, {16, 16}, {8, 16}, {16, 8}, {16, 8}, {8, 8}};
    int k;
    int id;

    id = kind + 0xC;
    for (k = 0; k < 9; k++)
        func_001ABB00(g_0045D838, 0xB, id, x + pos[k][0], y + pos[k][1], z, size[k][0],
                      size[k][1], uv[k][0], uv[k][1], uvs[k][0], uvs[k][1], (u32 *)&rgba, layer, 0);
}

/* 0x003E3ED0, 0x264 bytes, matching. Thinner nine-part frame in one of 4 styles (image ids at 0x0041D2E0);
 * tables 0x0041D1A0 (places), 0x0041D1F0 (sizes), 0x0041D240 / 0x0041D290 (texture parts). */
void func_003E3ED0(int x, int y, int z, int w, int h, int layer, int kind, int alpha)
{
        int w2 = w - 9;
    int h2 = h - 9;
    struct { u8 r, g, b, a; } rgba = {alpha, alpha, alpha, 0x80};
    int pos[9][2] = {{0, 0}, {4, 0}, {w2 + 4, 0}, {0, 4}, {4, 4}, {w2 + 4, 4}, {0, h2 + 4}, {4, h2 + 4}, {w2 + 4, h2 + 4}};
    int size[9][2] = {{4, 4}, {w2, 4}, {5, 4}, {4, h2}, {w2, h2}, {5, h2}, {4, 5}, {w2, 5}, {5, 5}};
    int uv[9][2] = {{0, 0}, {4, 0}, {11, 0}, {0, 4}, {4, 4}, {11, 4}, {0, 11}, {4, 11}, {11, 11}};
    int uvs[9][2] = {{4, 4}, {7, 4}, {5, 4}, {4, 7}, {7, 7}, {5, 7}, {4, 5}, {7, 5}, {5, 5}};
    int k;
    int id;
    int ids[4] = {0x35, 0x38, 0x37, 0x36};

    if (kind < 0 || kind > 3)
        return;
    id = ids[kind];
    for (k = 0; k < 9; k++)
        func_001ABB00(g_0045D838, id, id, x + pos[k][0], y + pos[k][1], z, size[k][0],
                      size[k][1], uv[k][0], uv[k][1], uvs[k][0], uvs[k][1], (u32 *)&rgba, layer, 0);
}
