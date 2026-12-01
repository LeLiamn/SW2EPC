/*
 * misc_parts4.c - assorted functions: the Empire ending chronology lines (0x003BB8E0), a save
 * list page (0x003D5F60), route branches of the field map (0x0022A9D0), a camera move step
 * (0x002EC150) and two zooming letter rows (0x0026FF00 / 0x002705B0).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MISC_PARTS4_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* Text style block of the text drawer (weights and letter size). */
#define TEXT_STYLE(o) (*(u32 *)PS2_PTR(0x0056CCA0 + (o)))

static void text_style(u32 w)
{
    TEXT_STYLE(4) = w;
    TEXT_STYLE(8) = w;
    TEXT_STYLE(0xC) = w;
    TEXT_STYLE(0x10) = w;
    TEXT_STYLE(0x20) = 0x41800000;          /* 16.0f */
    TEXT_STYLE(0x24) = 0x41800000;
}

/* Same stores, size first (the order some callers use). */
static void text_style_size_first(u32 w)
{
    TEXT_STYLE(0x20) = 0x41800000;
    TEXT_STYLE(0x24) = 0x41800000;
    TEXT_STYLE(4) = w;
    TEXT_STYLE(8) = w;
    TEXT_STYLE(0xC) = w;
    TEXT_STYLE(0x10) = w;
}

/* ======================================================================================== */
/* ---- Empire ending: chronology lines of one kind (0x003BB8E0, emp_ending_nenpyou.c) ---- */

#define END_FLAG_BIG (*(int *)PS2_PTR(0x0045D804))   /* (gp) set when a line 0x22-0x29 is listed */

/* 0x003BB8E0, 0x5C8 bytes. Lists the chronology lines of kind `kind` (lines 0-0x2C of the line
 * table func_00329850, 0x20 bytes each: +0 set, +5 kind), at most 5, in pass order
 * (func_003BAE30) and sorted by func_003BB660; stores the count at state +0x74C and returns it.
 * Mode 2 draws the lines (box, date, text) fading in with the state's timer +0x748; another
 * non-zero mode loads the picture file of the kind's first entry into state +0xC + kind * 4. */
int func_003BB8E0(u8 kind, int mode)
{
    u8 *lines = func_00329850();
    u8 *st = func_003B5E90();
    u8 list[8];
    int count = 0;
    int pass, j;
    u32 k;

    for (j = 0; j < 5; j++)
        list[j] = *(u8 *)PS2_PTR(0x0045D0C0 + j);          /* 5 x 0xFF */
    if (st == 0)
        return 0;

    END_FLAG_BIG = 0;
    for (pass = 0; pass < 4; pass++) {
        for (k = 0; k < 0x2D; k = (k + 1) & 0xFF) {
            u8 *e = lines + k * 0x20;
            int at = -1;

            if (*(u32 *)e == 0 || kind != e[5] || count >= 5 || pass != func_003BAE30(k))
                continue;
            switch (k) {
            case 0x22: case 0x23: case 0x24: case 0x25:
            case 0x26: case 0x27: case 0x28: case 0x29:
                END_FLAG_BIG = 1;
                break;
            }
            /* insertion: a free slot takes the line, else it goes before the first line it
             * sorts ahead of */
            for (j = 0; j < 5; j++) {
                if (list[j] == 0xFF) {
                    list[j] = (u8)k;
                    break;
                }
                if (func_003BB660(list[j], k) != 0) {
                    at = j;
                    break;
                }
            }
            if (at != -1) {
                int m;

                if (at < 5) {
                    for (m = 5; m > at; m--)
                        list[m] = list[m - 1];    /* list[5] is a spare byte past the five */
                }
                list[at] = (u8)k;
            }
            count++;
        }
    }

    *(int *)(st + 0x74C) = count;
    if (mode == 0)
        return count;

    {
        int y = 0;
        u8 *text, *date;
        u32 alpha = 0;              /* the original keeps a register value here (s7) */
        int fade = 0;

        for (j = 0; j < count; j++) {
            int h = func_003BB6F0((char *)PS2_PTR(func_003BB060(list[j])), &date, &text);
            y += h + 8;
        }
        y = 0x130 - y;
        if (y > 0x8F)
            y = 0x90;

        for (j = 0; j < count; j++, fade += 0x78) {
            if (mode == 2) {
                int a = *(int *)(st + 0x748) - 0x3C - fade;
                int t, h;

                if (a < 0)
                    a = 0;
                if (a > 0x80)
                    a = 0x80;
                t = *(int *)(st + 0x73C);
                if (t == 1 || t == 0)
                    alpha = a & 0xFF;
                else if (t == 4)
                    st[0x764] = 0x80;
                else if (t == 3 || t == 2)
                    alpha = st[0x764];
                *(u8 *)PS2_PTR(0x0056CCC8) = (u8)alpha;
                *(u8 *)PS2_PTR(0x0056CCC9) = (u8)alpha;
                *(u8 *)PS2_PTR(0x0056CCCA) = (u8)alpha;
                *(u8 *)PS2_PTR(0x0056CCCB) = (u8)alpha;
                h = func_003BB6F0((char *)PS2_PTR(func_003BB060(list[j])), &date, &text);
                func_003BB7B0(0x20, y + 0x40, h, (int)alpha);
                func_002C4F40(16.0f, (char *)date, 0x30, y + 0x48, 3, 0, 5);
                text_style(5);
                func_00146270(text, 0x70, y + 0x48, 3, 0);
                y += h + 8;
                text_style_size_first(5);
            } else if (j == 0) {
                u32 id = func_002F27D0(*(u32 *)(lines + kind * 0x18 + 0x5A8));
                int v = func_0032D180((int)id);

                *(u32 *)(st + kind * 4 + 0xC) =
                    PS2_ADDR(func_001026D0(1, v + 0xD85, 0, 1, 0, 0, "emp_ending_nenpyou.c", 0x36D));
            }
        }
    }
    return count;
}

/* ======================================================================================== */
/* ---- a save list page (0x003D5F60) ---- */

#define MSG_TEXT(id) ((const u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0043C120 + (id) * 4)))
#define ROW_LOWER_FLAG (*(int *)PS2_PTR(0x00799A44))   /* set while the lower half of a row is drawn */

/* 0x003D5F60, 0x5A8 bytes. Draws the page window at (x, y); when the state's page +0x9A4 is not
 * 3 only the plain window (func_003D4080 with the caller's size). Page 3 draws four two-line rows
 * from the scroll position +0x68 (the cursor +0x64 highlighted), their texts from a pair table
 * picked by kind +0x424 (0x5D/0x54/0x49: 0x41CD40, 0x3E: 0x41CCE0), separators, and a scroll bar
 * whose icon depends on +0x41C. */
void func_003D5F60(int x, int y, int w, int h, int alpha)
{
    u8 *st = func_003766C0();
    int tab_a[22], tab_b[22];
    int *tab = tab_a;           /* the original leaves this register unset for other kinds */
    int icon = 0;               /* likewise unset for other +0x41C values */
    int top, sel, i, k, row_y, kind;
    int a8;

    for (i = 0; i < 22; i++)
        tab_a[i] = *(int *)PS2_PTR(0x0041CCE0 + i * 4);
    for (i = 0; i < 22; i++)
        tab_b[i] = *(int *)PS2_PTR(0x0041CD40 + i * 4);

    if (*(int *)(st + 0x9A4) != 3) {
        func_003D4080(x, y, 0, w, h, alpha, 1);
        return;
    }

    top = *(int *)(st + 0x68);
    sel = *(int *)(st + 0x64);
    kind = *(int *)(st + 0x424);
    if (kind == 0x5D || kind == 0x54 || kind == 0x49)
        tab = tab_b;
    else if (kind == 0x3E)
        tab = tab_a;

    k = *(int *)(st + 0x41C);
    if (k == 0x30 || k == 0x21 || k == 0x20 || k == 0x1F || k == 0x1E || k == 0x1D
        || k == 0x1C || k == 0x35 || k == 0x34 || k == 0x33)
        icon = 9;
    else if (k == 0x38 || k == 0x37 || k == 0x36)
        icon = 0xB;

    func_003D4080(x, y, 0, 0x1F8, 0x101, alpha, 1);

    a8 = alpha & 0xFF;
    sel -= top;
    row_y = y + 0x11;
    tab += top * 2;
    for (i = 0; i < 4; i++, row_y += 0x3B, tab += 2) {
        int dy = (i == 2) ? -1 : 0;

        if (i == sel)
            func_002C8500(x + 0x14, row_y + dy, 0, 0x1B8, 0x18, a8, 1);
        else
            func_002C80A0(x + 0x14, row_y + dy, 0, 0x1B8, 0x18, a8, 1);
        func_001ABEA0(func_00376810(), 0x1D, x + 0x24, row_y + 1, 0, 0x48, 0x14, 0,
                      0, 0x48, 0x14, a8, 1, 0);
        text_style(6);
        func_00146B40(MSG_TEXT(tab[0]), x + 0x7C, row_y + 3, 0x140, 0x10, 1, 0);
        text_style_size_first(5);

        ROW_LOWER_FLAG = 1;
        if (i == sel)
            func_002C8500(x + 0x14, row_y + 0x18, 0, 0x1B8, 0x18, a8, 1);
        else
            func_002C80A0(x + 0x14, row_y + 0x18, 0, 0x1B8, 0x18, a8, 1);
        ROW_LOWER_FLAG = 0;
        func_001ABEA0(func_00376810(), 0x1D, x + 0x24, row_y + 0x19, 0, 0x48, 0x14, 0,
                      0x14, 0x48, 0x14, a8, 1, 0);
        text_style(6);
        func_00146B40(MSG_TEXT(tab[1]), x + 0x7C, row_y + 0x1B, 0x140, 0x10, 1, 0);
        text_style_size_first(5);
    }

    for (i = 0, row_y = y + 0x43; i < 3; i++, row_y += 0x3B)
        func_003D43D0(x + 0x14, row_y, 0, 0x1B8, a8, 1);

    if (*(int *)(st + 0x9A4) == 3)
        func_001A3460(x + 0x1D4, y + 9, 0, 0x10, 0xEF, a8, icon, 4, top, 1);
}

/* ======================================================================================== */
/* ---- field map routes: the branches of a route (0x0022A9D0) ---- */

void func_0022A010(u8 *node, int cell, int kind);   /* a branch node from a cell (not yet in C) */

/* Turn table: the next direction from direction d for step kind k (0-10, else none). */
#define ROUTE_TURN(d, k) (*(int *)PS2_PTR(0x00429FD0 + (d) * 0x40 + (k) * 4))

/* The province record at a cell (x, y bytes), 0 outside the 32 x 32 grid. */
static u32 route_cell(u8 *map, u8 *cell)
{
    if (cell == 0 || cell[0] > 0x1F || cell[1] > 0x1F)
        return 0;
    return *(u32 *)((u8 *)PS2_PTR(*(u32 *)(map + 4)) + (cell[0] + cell[1] * 0x20) * 4);
}

/* Takes link `n` (0x10 bytes at +0x30) and pushes it on the link list +8. */
static u8 *route_push_link(u8 *pf, int n)
{
    u8 *link = pf + 0x30 + n * 0x10;

    *(u32 *)link = *(u32 *)(pf + 8);
    *(u32 *)(pf + 8) = PS2_ADDR(link);
    return link;
}

/* 0x0022A9D0, 0x594 bytes. Follows the route `route` (side u32, from, to cells) from cell *pos
 * (at most 0x100 steps, func_0018F1E0) with two direction trackers (first starts at `first`)
 * until both are blocked, the goal is reached or a step needs a province flag (table 0x42A290,
 * mask byte 0x4251F0) the cell lacks; blocked trackers make branch nodes (func_0022A010). Then
 * sets up the six nodes at +0x70 (0x90 bytes each) and the links between them (list +8). Returns
 * 0 when nothing could be made (too many steps, or no step at all). */
int func_0022A9D0(u8 *pf, u8 *route, u16 *pos, int first)
{
    u8 *map = (u8 *)PS2_PTR(*(u32 *)pf);
    struct { u32 side; u16 from; u16 to; } q;       /* RouteQuery layout */
    u16 ends[2];
    u16 next;
    u32 kind;
    int done[2], dir[2];
    u16 goal = *(u16 *)(route + 6);
    int blocked = 0;
    u32 steps = 0;
    int r, i, n;

    q.side = *(u32 *)route;
    q.from = *pos;
    q.to = goal;
    ends[0] = *(u16 *)(route + 4);
    ends[1] = *pos;
    done[0] = 0;
    done[1] = 0;
    dir[0] = first;
    dir[1] = 0;

    r = func_0018F1E0(map, &q, &next, &kind);
    if (r != 0) {
        u8 mask = *(u8 *)PS2_PTR(0x004251F0);

        for (;;) {
            int need;
            u32 c;

            if (steps >= 0x100)
                return 0;
            need = *(int *)PS2_PTR(0x0042A290 + first * 4);
            c = route_cell(map, (u8 *)&q.from);
            if (need >= 0 && need < 8 && (mask & *(u8 *)PS2_PTR(c + need + 0x18)) == 0) {
                r = 0;
                break;
            }
            blocked = 1;
            for (i = 0; i < 2; i++) {
                if (done[i] == 0) {
                    int t = ROUTE_TURN(dir[i], kind);

                    if (t >= 0 && t < 11) {
                        blocked = 0;
                        if (next != goal)
                            dir[i] = t;
                    } else {
                        func_0022A010(pf + 0x70 + (i + 4) * 0x90, (int)c, (int)kind);
                        done[i] = 1;
                    }
                }
            }
            if (blocked || next == goal)
                break;
            q.from = next;
            steps++;
            r = func_0018F1E0(map, &q, &next, &kind);
            if (r == 0)
                break;
        }
    }

    if (r != 0) {
        if (!blocked) {
            u32 a = route_cell(map, (u8 *)&q.from);
            u32 b = route_cell(map, (u8 *)&q.to);

            func_0022A000((u32 *)(pf + 0x190), (int)a);
            func_0022A000((u32 *)(pf + 0x220), (int)b);
        }
    } else {
        u32 c;

        if (kind == 0)
            return 0;
        c = route_cell(map, (u8 *)&q.from);
        for (i = 0; i < 2; i++) {
            if (done[i] == 0) {
                func_0022A010(pf + 0x70 + (i + 4) * 0x90, (int)c, (int)kind);
                done[i] = 1;
            }
        }
    }

    *(u32 *)(pf + 8) = 0;
    n = 0;
    for (i = 0; i < 2; i++) {
        u8 *node = pf + 0x70 + i * 0x90;
        u8 *link;

        func_0022A000((u32 *)node, (int)route_cell(map, (u8 *)&ends[i]));
        if (done[i] != 0) {
            link = route_push_link(pf, n++);
            func_0022A1F0(link, (int)PS2_ADDR(node), (int)PS2_ADDR(pf + 0x70 + (i + 4) * 0x90),
                          dir[i]);
        } else {
            link = route_push_link(pf, n);
            func_0022A1F0(link, (int)PS2_ADDR(node), (int)PS2_ADDR(pf + 0x220),
                          ROUTE_TURN(dir[i], kind));
            link = route_push_link(pf, n + 1);
            func_0022A1F0(link, (int)PS2_ADDR(node), (int)PS2_ADDR(pf + 0x190), dir[i]);
            n += 2;
        }
    }
    *(u32 *)(pf + 0xC) = 0;
    return 1;
}

/* ======================================================================================== */
/* ---- a camera move step (0x002EC150) ---- */

int func_002EB270(u8 *obj, float *out);     /* (not yet in C) step of the sub-object; out vector */
int func_002EB5F0(u8 *obj, float *out);     /* (not yet in C) */

#define CMV_F(o) (*(float *)PS2_PTR(0x007A1B70 + (o)))
#define CMV_U(o) (*(u32 *)PS2_PTR(0x007A1B70 + (o)))
#define CMV_MODE (*(int *)PS2_PTR(0x007A1C28))
#define CMV_OBJ ((u8 *)PS2_PTR(0x007A1BC0))

static float cmv_u2f(u32 v)
{
    return (float)v;            /* unsigned int to float (the original's two-way conversion) */
}

/* The position part: from +0x00 to +0x10 over step +0x34 of +0x38; sets 0x7A1E00 (the step
 * counter grows while it is not past the end). Whether it is still moving. */
static int cmv_position(void)
{
    float v[4];
    u32 cur = CMV_U(0x34), total = CMV_U(0x38);
    int moving;

    if (total < cur) {
        v[0] = CMV_F(0x10);
        v[1] = CMV_F(0x14);
        v[2] = CMV_F(0x18);
        v[3] = CMV_F(0x1C);
        moving = 0;
    } else {
        if (cur == total) {
            v[0] = CMV_F(0x10);
            v[1] = CMV_F(0x14);
            v[2] = CMV_F(0x18);
            v[3] = CMV_F(0x1C);
        } else {
            float t = cmv_u2f(cur) / cmv_u2f(total);

            v[0] = (CMV_F(0x10) - CMV_F(0x00)) * t + CMV_F(0x00);
            v[1] = (CMV_F(0x14) - CMV_F(0x04)) * t + CMV_F(0x04);
            v[2] = (CMV_F(0x18) - CMV_F(0x08)) * t + CMV_F(0x08);
            v[3] = (CMV_F(0x1C) - CMV_F(0x0C)) * t + CMV_F(0x0C);
        }
        CMV_U(0x34) = CMV_U(0x34) + 1;
        moving = 1;
    }
    *(float *)PS2_PTR(0x007A1E00) = v[0];
    *(float *)PS2_PTR(0x007A1E04) = v[1];
    *(float *)PS2_PTR(0x007A1E08) = v[2];
    *(float *)PS2_PTR(0x007A1E0C) = v[3];
    return moving;
}

/* The second counter (+0x94 of +0x98) grows by one; whether it did. */
static int cmv_count(void)
{
    u32 c = CMV_U(0x94);

    if (c < CMV_U(0x98)) {
        CMV_U(0x94) = c + 1;
        return 1;
    }
    return 0;
}

/* 0x002EC150, 0x91C bytes. One step of a camera move (mode 0x7A1C28: 0, 1 or 2): moves the
 * position 0x7A1E00 (cmv_position), the counter +0x94 and the sub-object 0x7A1BC0
 * (func_002EB270 / func_002EB5F0, which give an offset); the result 0x7A1DF0 = position +
 * offset. Mode 1 stops early once the turn left (+0x80 * the remaining part of +0x90) is at most
 * pi/4. Returns whether anything is still moving. */
int func_002EC150(void)
{
    float off[4] = { 0.0f, 0.0f, 0.0f, 0.0f };   /* the original leaves it unset for other modes */
    int busy = 0;
    float *dst, *pos;

    if (CMV_MODE == 2) {
        int moving = cmv_position();
        int counting = cmv_count();

        busy = func_002EB270(CMV_OBJ, off) != 0 || counting || moving;
        if (!busy)
            busy = func_002EB5F0(CMV_OBJ, off) != 0;
    } else if (CMV_MODE == 1) {
        int a = func_002EB270(CMV_OBJ, off) != 0;
        int b = func_002EB5F0(CMV_OBJ, off) != 0;
        int any, counting, moving;

        any = b || a;
        if (any) {
            u32 total = CMV_U(0x90);
            float t = cmv_u2f(total - CMV_U(0x8C)) / cmv_u2f(total);
            float turn = CMV_F(0x80) * t;

            if (turn < 0.0f)
                turn = -turn;
            busy = 1;
            if ((double)turn <= (double)0.785398185253143)   /* (float)(pi / 4) */
                goto done;
        }
        counting = cmv_count();
        moving = cmv_position();
        busy = moving || counting || any;
    } else if (CMV_MODE == 0) {
        int counting = cmv_count();
        int a, b, moving;

        a = func_002EB270(CMV_OBJ, off) != 0 || counting;
        b = func_002EB5F0(CMV_OBJ, off) != 0 || a;
        moving = cmv_position();
        busy = moving || b;
    }

done:
    pos = (float *)PS2_PTR(0x007A1E00);
    dst = (float *)PS2_PTR(0x007A1DF0);
    dst[0] = pos[0] + off[0];
    dst[1] = pos[1] + off[1];
    dst[2] = pos[2] + off[2];
    dst[3] = pos[3] + off[3];
    return busy;
}

/* ======================================================================================== */
/* ---- zooming letter rows (0x0026FF00 / 0x002705B0) ---- */

#define FT4(v) ((int)((v) * 16.0f))          /* VU0 vftoi4 */
#define SP_FRAME (*(int *)PS2_PTR(0x70000150))  /* (scratchpad) the frame index */
#define LETTERS(i) ((u8 *)PS2_PTR(0x007325E8 + (i) * 0x2C))   /* +0x28 count, +0x29 timer */
#define LETTER_BUF(f) (*(u32 *)PS2_PTR(0x00732500 + (f) * 4)) /* packet buffer per frame */

/* A GS XYZ2 value from a float point (screen offset 1792 / 1936, y halved for the frame). */
static u64 letter_xyz(const float *p)
{
    float x = p[0] + 1792.0f;
    float y = p[1] * 1.1666666f * 0.5f + 1936.0f;
    float z = 65534.0f - p[2];
    int ix = FT4(x), iy = FT4(y), iz = FT4(z) >> 4;

    return (u64)(s64)ix | ((u64)(s64)iy << 16) | ((u64)(s64)iz << 32);
}

/* Shared body of 0x0026FF00 / 0x002705B0: the letters of row `idx` (count +0x28), 40 x 48 each
 * at scale (sx, sy), 36 apart, centred by func_0026FBE0 and moved down by `dy`, written as
 * sprites into the frame's packet (row block idx * 0x1380, letter (4 - i) * 0x70: RGBAQ then four
 * XYZ2) with alpha `alpha`; the timer +0x29 counts up to 0x57, where both packets' letters are
 * cleared. */
static void letters_draw(int idx, float sx, float sy, int alpha, float dy, int add_dy)
{
    u8 *r = LETTERS(idx);
    u8 *buf = (u8 *)PS2_PTR(LETTER_BUF(SP_FRAME));
    int n = r[0x28];
    float span = (float)(n - 1) * 36.0f;
    float pos[4], v[4];
    int i;

    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_0026FBE0(span + 40.0f, 48.0f, sx, sy, (int)PS2_ADDR(&pos[0]), (int)PS2_ADDR(&pos[1]));
    if (add_dy)
        pos[1] = pos[1] + dy;
    pos[0] = span * sx + pos[0];

    for (i = 0; i < n; i++) {
        u8 *q = buf + idx * 0x1380 + (4 - i) * 0x70 + 0x1C030;

        v[0] = pos[0];
        v[1] = pos[1];
        v[2] = pos[2];
        v[3] = pos[3];
        *(u64 *)(q + 0x20) = ((u64)(s64)alpha << 24) | 0x3F80000000808080ULL;
        *(u64 *)(q + 0x30) = letter_xyz(v);
        v[0] = 40.0f * sx + v[0];
        *(u64 *)(q + 0x40) = letter_xyz(v);
        v[0] = v[0] - 40.0f * sx;
        v[1] = 48.0f * sy + v[1];
        *(u64 *)(q + 0x50) = letter_xyz(v);
        v[0] = 40.0f * sx + v[0];
        *(u64 *)(q + 0x60) = letter_xyz(v);
        pos[0] = pos[0] - 36.0f * sx;
    }

    if (r[0x29] < 0x57) {
        r[0x29] = r[0x29] + 1;
        if (r[0x29] == 0x57) {
            int f, j;

            for (f = 0; f < 2; f++) {
                for (j = 0; j < 5; j++) {
                    u8 *q = (u8 *)PS2_PTR(LETTER_BUF(f)) + idx * 0x1380 + 0x1C030 + j * 0x70;

                    *(u64 *)(q + 0x30) = 0;
                    *(u64 *)(q + 0x40) = 0;
                    *(u64 *)(q + 0x50) = 0;
                    *(u64 *)(q + 0x60) = 0;
                }
            }
        }
    }
}

/* 0x0026FF00, 0x6A8 bytes. Letter row `idx`, big version: timer < 25 zooms in from 12.8 to 3.2
 * (cube ease, alpha 0-80), < 75 grows slowly to 3.5 (alpha 80 to 50), then stretches out wide
 * and flat (sx 3.5 to 9.6, sy 3.5 to 0, alpha 50 to 0). */
void func_0026FF00(int idx)
{
    u8 *r = LETTERS(idx);
    int t = r[0x29];
    int alpha;
    float sx, sy;

    if (t < 0x19) {
        float f = (float)t / 25.0f;
        float c = f * (f * f);

        alpha = (int)(80.0f * c);
        sy = -9.6f * c + 12.8f;
        sx = sy;
    } else if (t < 0x4B) {
        float f = (float)(t - 0x19) / 50.0f;

        alpha = (int)(-30.0f * f) + 0x50;
        sy = 0.29999995f * f + 3.2f;
        sx = sy;
    } else {
        float f = (float)(t - 0x4B) / 12.0f;
        float c = f * (f * f);

        alpha = (int)(-50.0f * c) + 0x32;
        sx = 6.1000004f * c + 3.5f;
        sy = -3.5f * c + 3.5f;
    }
    letters_draw(idx, sx, sy, alpha, 0.0f, 0);
}

/* 0x002705B0, 0x6E0 bytes. Letter row `idx`, small version (half the scales: 6.4 to 1.6, then
 * 2.0, then sx 2.0 to 5.0, sy 2.0 to 0); with the split screen flag (0x669F60 bit 1) row 1 is
 * moved down by 192. */
void func_002705B0(int idx)
{
    u8 *r = LETTERS(idx);
    float dy = 0.0f;
    int t, alpha;
    float sx, sy;

    if (*(u32 *)PS2_PTR(0x00669F60) & 2)
        dy = (float)(idx != 0 ? 0xC0 : 0);
    t = r[0x29];
    if (t < 0x19) {
        float f = (float)t / 25.0f;
        float c = f * (f * f);

        alpha = (int)(80.0f * c);
        sy = -4.8f * c + 6.4f;
        sx = sy;
    } else if (t < 0x4B) {
        float f = (float)(t - 0x19) / 50.0f;

        alpha = (int)(-30.0f * f) + 0x50;
        sy = 0.39999998f * f + 1.6f;
        sx = sy;
    } else {
        float f = (float)(t - 0x4B) / 12.0f;
        float c = f * (f * f);

        alpha = (int)(-50.0f * c) + 0x32;
        sx = 3.0f * c + 2.0f;
        sy = -2.0f * c + 2.0f;
    }
    letters_draw(idx, sx, sy, alpha, dy, 1);
}
