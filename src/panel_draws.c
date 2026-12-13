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
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int func_001204B0(char *to, const char *f, ...);   /* sprintf */

/* Message strings of the officer creation screen (table of PS2 string addresses). */
#define EDIT_MSG(i) ((const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043C120 + (i) * 4)))
/* Weapon kind names ("Cross Spear", ...). */
#define WEAPON_NAME(i) ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0042DC10 + (i) * 4)))
/* Font colour bytes (r, g, b, a) and the font size ints / scale floats. */
#define FONT_RGBA(i) (*(u8 *)PS2_PTR(0x0056CCC8 + (i)))
#define FONT_SIZE(i) (*(int *)PS2_PTR(0x0056CCA4 + (i) * 4))
#define FONT_SCALE(i) (*(float *)PS2_PTR(0x0056CCC0 + (i) * 4))
/* Sprite bank of the frames (small data 0x0045D838 holds its PS2 address). */
#define FRAME_BANK() ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D838)))

/* First byte of a two-byte (Shift-JIS like) character. */
static int is_lead_byte(int c)
{
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xF0) || (c >= 0xFA && c < 0xFD);
}

/* Copies 9 (a, b) int pairs of a table in game data. */
static void copy_pairs(int (*d)[2], u32 addr)
{
    const int *s = (const int *)PS2_PTR(addr);
    int k;

    for (k = 0; k < 9; k++) {
        d[k][0] = s[k * 2];
        d[k][1] = s[k * 2 + 1];
    }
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

/* 0x003D5080, 0x43C bytes. Name entry page of the officer creation screen: the window, the
 * title image, the 6 x 17 character grid with the cursor box, and the help message. Outside
 * state 3 only the empty window and message 0x187 are drawn. */
void func_003D5080(int x, int y, int w, int h, int alpha)
{
    u8 *st = func_003766C0();
    int no_cursor = 0;
    int msg = 0;            /* the original leaves it unset when the mode is not 0 or 1 */
    int cx = 0, cy = 0, cw = 0, ch = 0;
    const u8 *chars;
    int r, c, row_y, col_x, id;
    u8 buf[2];

    if (*(int *)(st + 0x9A4) != 3) {
        func_003D4080(x, y, 0, w, h, (alpha & 0xFF) >> 1, 1);
        func_001A7DC0(EDIT_MSG(0x187), 0x80, 1);
        return;
    }

    if (*(int *)st != 1) {
        if (*(int *)st != 0) {
            func_001A7DC0(EDIT_MSG(msg), 0x80, 1);
            return;
        }
        no_cursor = 1;
        alpha = (alpha & 0xFF) >> 1;
        msg = *(int *)(st + 8) == 2 ? 0x188 : 0x187;
    }

    func_003D4080(x, y, 0, 0x1F8, 0x98, alpha, 1);
    id = *(int *)st == 1 ? 0x29 : 0x28;
    func_001ABEA0(func_00376810(), id, x + 0x2C, y + 0x71, 0, 0x50, 0x18, 0, 0x60, 0x50, 0x18,
                  alpha & 0xFF, 1, 0);

    if (*(int *)(st + 0xC) == 0) {
        /* cursor on the "done" button? */
        cy = y + 0x71 - 8;
        cx = x + 0x2C - 8;
        cw = 0x60;
        ch = 0x28;
    }

    chars = (const u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045C478));
    row_y = y + 0x11;
    for (r = 0; r < 6; r++, row_y += 0x14) {
        col_x = x + 0x99;
        for (c = 0; c < 0x11; c++) {
            int code = chars[r * 0x11 + c];

            if (is_lead_byte(code) || code == 0x40 || code == 0) {
                col_x += 0x10;
                continue;
            }
            FONT_RGBA(0) = (u8)alpha;
            FONT_RGBA(1) = (u8)alpha;
            FONT_RGBA(2) = (u8)alpha;
            FONT_RGBA(3) = (u8)alpha;
            buf[0] = (u8)code;
            buf[1] = 0;
            func_002C4F40(16.0f, (char *)buf, col_x + 2, row_y, 1, 0, 6);
            FONT_RGBA(0) = 0x80;
            FONT_RGBA(1) = 0x80;
            FONT_RGBA(2) = 0x80;
            FONT_RGBA(3) = 0x80;
            if (*(int *)(st + 0xC) - 1 == c && *(int *)(st + 0x10) == r) {
                cy = row_y - 8;
                cw = 0x20;
                cx = col_x - 8;
                ch = 0x20;
            }
            col_x += 0x16;
        }
    }

    if (!no_cursor)
        func_003D4600(cx, cy, cw, ch, 1, PS2_ADDR(st + 0x98C));

    if (*(int *)st == 1) {
        u8 *name = st + 0x404 + (st[0x21] == 1 ? 1 : 10);

        msg = func_00147070(name) > 0 ? 0x18A : 0x189;
    }
    func_001A7DC0(EDIT_MSG(msg), 0x80, 1);
}

/* 0x003D54C0, 0x430 bytes. The two name boxes of the officer creation screen (sliding boxes at
 * +0x9E8, names at +0x405 / +0x40E, 8 characters each, empty places as dashes), the cursor box
 * and the bottom button line (box at +0xA10). */
void func_003D54C0(void)
{
    u8 *st = func_003766C0();
    int sel = *(int *)(st + 8);
    short xy[4];                        /* (func_001AE550 writes a whole rectangle) */
    u8 al;
    u8 buf[4];
    int k, i, n, x, y, px, id, u;

    for (k = 0; k < 2; k++) {
        u8 *name;

        func_001AE550(1.0f, st + 0x9E8 + k * 0x14, xy, &al, 0);
        x = xy[0];
        y = xy[1];
        if (sel == k)
            func_002C8500(x, y, 0, 0xDC, 0x18, al, 1);
        else
            func_002C80A0(x, y, 0, 0xDC, 0x18, al, 1);
        id = sel == k ? 0x1F : 0x1E;
        switch (k) {
        case 0:
            u = 0x18;
            break;
        case 1:
            u = 0;
            break;
        default:
            u = 0x30;
            break;
        }
        func_001ABEA0(func_00376810(), id, x + 0x10, y, 0, 0x38, 0x18, 0, u, 0x38, 0x18, al, 1, 0);

        name = st + 0x404 + (k == 1 ? 1 : 10);
        n = func_00147070(name);
        px = x + 0x4C;
        for (i = 0; i < 8; i++, px += 0x10) {
            if (i < n) {
                int c = name[i];

                buf[0] = (u8)c;
                if (is_lead_byte(c)) {
                    buf[1] = name[i + 1];
                    buf[2] = 0;
                } else {
                    buf[1] = 0;
                }
                func_002C4F40(16.0f, (char *)buf, px + 2, y + 4, 1, 0, 6);
            } else {
                func_003D43D0(px, y + 0x10, 0, 0x10, al, 1);
            }
        }
    }

    if (*(int *)st == 1 && *(int *)(st + 0x9A4) == 3)
        func_003D4600(st[0x22 + sel] * 0x10 + 0x4C, sel * 0x18 + 0x44, 0x20, 0x20, 1,
                      PS2_ADDR(st + 0x974));

    func_001AE550(1.0f, st + 0xA10, xy, &al, 0);
    if (sel == 2 && *(int *)(st + 0x9A4) == 3) {
        func_002C6040(-0x3C, xy[1] - 4, 0x100, 0x20, 1, al);
        func_003B4DE0(xy[0], xy[1], 0, al, 1, 1, 0);
    } else if (func_00378960() == 0) {
        func_003B4DE0(xy[0], xy[1], 0, al, 1, 0, 1);
    } else {
        func_003B4DE0(xy[0], xy[1], 0, al, 1, 0, 0);
    }
}

/* 0x003D6510, 0x2D8 bytes. Button list of the officer creation screen's sub pages (sliding
 * boxes at +0xAB0, selection +0x4C): 4 buttons from the (image, row) table 0x0041CDC0 or
 * 0x0041CDA0 depending on the page state +0x41C. */
void func_003D6510(void)
{
    u8 *st = func_003766C0();
    int state = *(int *)(st + 0x41C);
    const int *list = 0;
    int count = 0;          /* the original leaves it unset for other states */
    int sel, k;
    short xy[4];                        /* (func_001AE550 writes a whole rectangle) */
    u8 al;

    switch (state) {
    case 0x30:
    case 0x21:
    case 0x20:
    case 0x1F:
    case 0x1E:
    case 0x1D:
    case 0x1C:
    case 0x35:
    case 0x34:
    case 0x33:
        list = (const int *)PS2_PTR(0x0041CDC0);
        count = 4;
        break;
    case 0x38:
    case 0x37:
    case 0x36:
        list = (const int *)PS2_PTR(0x0041CDA0);
        count = 4;
        break;
    }
    sel = *(int *)(st + 0x4C);

    for (k = 0; k < count; k++) {
        int id, row, x, y;

        func_001AE550(1.0f, st + 0xAB0 + k * 0x14, xy, &al, 0);
        x = xy[0];
        y = xy[1];
        id = list[k * 2];
        row = list[k * 2 + 1];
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

/* 0x003DDBD0, 0x3D8 bytes. Post-battle weapon panel: window, "new" mark (mark == 1), weapon
 * name, picture, level stars, attack value, and its skill slots (rec[0x12] of them) with the
 * selection box. `bank` / `tex` are PS2 addresses of sprite banks. Nothing but the window when
 * `hide` is set. */
void func_003DDBD0(int bank, int tex, int x, int y, int w, int h, int layer, u8 *rec, int mark,
                   int hide)
{
    u8 *s = func_0021A630();
    u8 *box = s + 0x115C;
    char text[64];
    int kind, i;

    func_002C7310(x, y, 0, w, h, 0x80, layer);
    if (hide != 0)
        return;

    if (mark == 1)
        func_001ABE40((u8 *)PS2_PTR(bank), 0x28, x + 0x9A, y - 0xF, 0, -1, -1, 0x80, layer, 0);

    kind = rec[0] == 0x78 ? 3 : (rec[0] & 3);
    if ((kind & 0xFF) < 3) {
        FONT_SIZE(0) = 6;
        FONT_SIZE(1) = 6;
        FONT_SIZE(2) = 6;
        FONT_SIZE(3) = 6;
        FONT_SCALE(0) = 20.0f;
        FONT_SCALE(1) = 20.0f;
        func_00146B40(WEAPON_NAME(rec[0]), x + 0x10, y + 8, 0xBC, 0x14, layer, 0);
        FONT_SCALE(0) = 16.0f;
        FONT_SCALE(1) = 16.0f;
        FONT_SIZE(0) = 5;
        FONT_SIZE(1) = 5;
        FONT_SIZE(2) = 5;
        FONT_SIZE(3) = 5;
    } else {
        func_002C5160(20.0f, (char *)WEAPON_NAME(rec[0]), x + 0x10, y + 8, 0xBC, layer, 0, 0);
    }

    func_002CDD40(tex, x + 0x10, y + 0x20, 0x68, 0x4E, 0, rec[0]);
    func_002D6930(0, x + 0x7C, y + 0x20, 0, -1, -1, layer, 0x80);
    func_002CDD90(bank, x + 0xB8, y + 0x1C, 0x18, 0x14, layer, rec[1]);
    func_002D6930(1, x + 0x7C, y + 0x32, 0, -1, -1, layer, 0x80);
    func_001204B0(text, (const char *)PS2_PTR(0x0045C578),
                  *(u8 *)PS2_PTR(0x00428138 + rec[0]) + (signed char)rec[0x13]);
    func_002C4F40(16.0f, text, x + 0xAC, y + 0x44, layer, 0, 6);

    for (i = 0; i < rec[0x12]; i++) {
        int yy = y + (i / 2) * 0x14 + 0x72;
        int xx = x + (i % 2) * 0x50 + 0x10;

        func_002CFA00(bank, xx, yy, 0, -1, -1, 0x80, layer, rec[2 + i], rec[10 + i],
                      *(int *)(box + 0x84 + i * 4), 0);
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

/* 0x003DF5C0, 0x3A4 bytes. Three value bars (maxima at 0x0041D008; the third value is offset by
 * 0x78): old value `from[k]`, new value `to[k]` and the gain between them, as ratios. */
void func_003DF5C0(int x, int y, int layer, u32 *from, u32 *to)
{
    const u32 *max = (const u32 *)PS2_PTR(0x0041D008);
    float a[3], b[3], d[3];
    int k;

    for (k = 0; k < 3; k++) {
        u32 f = from[k];
        u32 t = to[k];

        if (k == 2) {
            f -= 0x78;
            t -= 0x78;
        }
        a[k] = clamp01((float)f / (float)max[k]);
        b[k] = clamp01((float)t / (float)max[k]);
        d[k] = clamp01((float)(t - f) / (float)max[k]);
    }

    func_002C5AE0((u8 *)PS2_PTR(0x00772670));
    for (k = 0; k < 3; k++)
        func_001A8EB0(a[k], d[k], b[k], 1.0f, x + 0x50, y + 0x76 + k * 0x12, 0, 10, 0x11, 0x11,
                      0x60, layer, 0x80, *(u8 *)PS2_PTR(0x00772674));
}

/* 0x003E1930, 0x4A0 bytes. Fills `out` (PS2 addresses) with up to 3 units near unit `u` within
 * distance `r`, from the 9-slot list 0x007BF6F0 (dead entries are removed from it): units with
 * byte +0x14E < 2 go first, the others sorted by distance. Returns how many were found. */
u32 func_003E1930(float r, u8 *u, u32 *out)
{
    float dist[3];
    float r2, d;
    u32 count = 0;
    u32 k, at;

    if (u[0x19E] & 4)
        return 0;

    r2 = r * r;
    dist[0] = 125000.0f;
    dist[1] = 125000.0f;
    dist[2] = 125000.0f;

    for (k = 0; k < 9; k++) {
        u32 e = *(u32 *)PS2_PTR(0x007BF6F0 + k * 4);
        u8 *o, *t;
        float *pa, *pb;
        float dx, dy, dz;
        u32 flags;

        if (e == 0)
            continue;
        o = (u8 *)PS2_PTR(e);
        if (func_003E1800(o) == 0) {
            func_003E18F0(e);
            continue;
        }
        if (*(u32 *)(o + 0x14) == PS2_ADDR(u))
            continue;
        t = (u8 *)PS2_PTR(*(u32 *)(o + 0x14));
        if (func_00271300(t) == 0)
            continue;
        if (t[0x19E] & 4)
            continue;
        flags = *(u32 *)((u8 *)PS2_PTR(*(u32 *)(t + 0x210)) + 0x18);
        if (!(flags & 0x400000) || (flags & 0x8000000))
            continue;
        if (t[0x19C] & 2)
            continue;
        if (func_003E2130(u, t) == 0)
            continue;

        pa = (float *)(u + 0x90);
        pb = (float *)(t + 0x90);
        dx = pb[0] - pa[0];
        dy = pb[1] - pa[1];
        dz = pb[2] - pa[2];
        d = dx * dx + dy * dy + dz * dz;
        if (!(d <= r2))
            continue;

        at = 0;
        if (t[0x14E] >= 2) {
            for (at = 0; at < count; at++) {
                u8 *q = (u8 *)PS2_PTR(out[at]);

                if (q[0x14E] >= 2 && d < dist[at])
                    break;
            }
        }
        if (at >= 3)
            continue;
        if ((int)at < 2) {
            int j;

            for (j = 1; j >= (int)at; j--) {
                out[j + 1] = out[j];
                dist[j + 1] = dist[j];
            }
        }
        out[at] = PS2_ADDR(t);
        dist[at] = d;
        if (count < 3)
            count++;
    }
    return count;
}

/* 0x003E3520, 0x24C bytes. Gauge: border, black back, and the filled part of `value` out of
 * 45000 in colour `kind` (two colours at 0x0045D0F0); kind 0 fills from the right. Above 45000
 * the bar is full in a darker shade and the excess is drawn over it lighter. */
void func_003E3520(int x, int y, int z, int w, int h, int layer, u32 kind, int value)
{
    const u8 *col = (const u8 *)PS2_PTR(0x0045D0F0) + kind * 4;
    int len, left;

    func_003E3470(x - 1, y - 1, z, w + 2, h + 2, 0x80, 0x80, 0x80, 0x40, layer);
    func_003E3470(x, y, z, w, h, 0, 0, 0, 0x80, layer);

    if (value < 45001) {
        len = w * value / 45000;
        left = kind == 0 ? x + w - len : x;
        func_003E3470(left, y, 0, len, h, col[0] - 8, col[1] - 8, col[2] - 8, col[3], layer);
    } else {
        func_003E3470(x, y, 0, w, h, col[0] - 8, col[1] - 8, col[2] - 8, col[3], layer);
        len = w * (value - 45000) / 45000;
        left = kind == 0 ? x + w - len : x;
        func_003E3470(left, y, 0, len, h, col[0] + 0x10, col[1] + 0x10, col[2] + 0x10, col[3],
                      layer);
    }
}

/* 0x003E3770, 0x214 bytes. Nine-part window frame (corners, edges, middle) of size w x h from
 * images 0xB / kind + 0xC of the frame bank; tables 0x0041D060 (places), 0x0041D0B0 (sizes),
 * 0x0041D100 / 0x0041D150 (texture parts). */
void func_003E3770(int x, int y, int z, int w, int h, int layer, int kind, int alpha)
{
    int pos[9][2], size[9][2], uv[9][2], uvs[9][2];
    u32 rgba;
    u8 *c = (u8 *)&rgba;
    int k;

    c[0] = (u8)alpha;
    c[1] = (u8)alpha;
    c[2] = (u8)alpha;
    c[3] = *(u8 *)PS2_PTR(0x0045D0FB);

    copy_pairs(pos, 0x0041D060);
    pos[2][0] = pos[5][0] = pos[8][0] = w - 8;
    pos[6][1] = pos[7][1] = pos[8][1] = h - 8;
    copy_pairs(size, 0x0041D0B0);
    size[1][0] = size[4][0] = size[7][0] = w - 0x18;
    size[3][1] = size[4][1] = size[5][1] = h - 0x18;
    copy_pairs(uv, 0x0041D100);
    copy_pairs(uvs, 0x0041D150);

    for (k = 0; k < 9; k++)
        func_001ABB00(FRAME_BANK(), 0xB, kind + 0xC, x + pos[k][0], y + pos[k][1], z, size[k][0],
                      size[k][1], uv[k][0], uv[k][1], uvs[k][0], uvs[k][1], &rgba, layer, 0);
}

/* 0x003E3ED0, 0x264 bytes. Thinner nine-part frame in one of 4 styles (image ids at 0x0041D2E0);
 * tables 0x0041D1A0 (places), 0x0041D1F0 (sizes), 0x0041D240 / 0x0041D290 (texture parts). */
void func_003E3ED0(int x, int y, int z, int w, int h, int layer, int kind, int alpha)
{
    int pos[9][2], size[9][2], uv[9][2], uvs[9][2];
    u32 rgba;
    u8 *c = (u8 *)&rgba;
    int k, id;

    c[0] = (u8)alpha;
    c[1] = (u8)alpha;
    c[2] = (u8)alpha;
    c[3] = *(u8 *)PS2_PTR(0x0045D0FF);

    copy_pairs(pos, 0x0041D1A0);
    pos[2][0] = pos[5][0] = pos[8][0] = w - 5;
    pos[6][1] = pos[7][1] = pos[8][1] = h - 5;
    copy_pairs(size, 0x0041D1F0);
    size[1][0] = size[4][0] = size[7][0] = w - 9;
    size[3][1] = size[4][1] = size[5][1] = h - 9;
    copy_pairs(uv, 0x0041D240);
    copy_pairs(uvs, 0x0041D290);

    if (kind < 0 || kind >= 4)
        return;
    id = *(int *)PS2_PTR(0x0041D2E0 + kind * 4);
    for (k = 0; k < 9; k++)
        func_001ABB00(FRAME_BANK(), id, id, x + pos[k][0], y + pos[k][1], z, size[k][0],
                      size[k][1], uv[k][0], uv[k][1], uvs[k][0], uvs[k][1], &rgba, layer, 0);
}
