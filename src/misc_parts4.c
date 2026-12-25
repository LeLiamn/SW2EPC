/*
 * misc_parts4.c - assorted functions: a save list page (0x003D5F60), a camera move step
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

/* ======================================================================================== */
/* ---- a save list page (0x003D5F60) ---- */

extern u8 g_0056CCA4[];
extern u8 g_00669F60[];
extern int g_0041CCE0[22], g_0041CD40[22];
extern int g_0043C120[];
extern u8 g_00799A38[];

/* Shadow size (words +0 to +0xC) and letter size of the font state. */
#define FONT_EDGE(n) do {                                               \
    *(int *)(g_0056CCA4 + 0x0) = (n);                                   \
    *(int *)(g_0056CCA4 + 0x4) = (n);                                   \
    *(int *)(g_0056CCA4 + 0x8) = (n);                                   \
    *(int *)(g_0056CCA4 + 0xC) = (n);                                   \
} while (0)
#define FONT_SIZE(s) do {                                               \
    *(float *)(g_0056CCA4 + 0x1C) = (s);                                \
    *(float *)(g_0056CCA4 + 0x20) = (s);                                \
} while (0)

typedef struct { int pair[11][2]; } RowTexts;
#define ROW_TEXT(id) ((const u8 *)PS2_PTR(g_0043C120[id]))
#define ROW_LOWER (*(int *)(row_state + 0xC))      /* set while the lower half of a row is drawn */

/* The third row sits one line higher. */
static inline int row_shift(int row)
{
    switch (row) {
    case 2:
        return -1;
    }
    return 0;
}

/* 0x003D5F60, 0x5B0 bytes, matching. Draws the page window at (x, y); when the state's page +0x9A4 is not
 * 3 only the plain window (func_003D4080 with the caller's size). Page 3 draws four two-line rows
 * from the scroll position +0x68 (the cursor +0x64 highlighted), their texts from a pair table
 * picked by kind +0x424 (0x5D/0x54/0x49: 0x41CD40, 0x3E: 0x41CCE0), separators, and a scroll bar
 * whose icon depends on +0x41C. */
void func_003D5F60(int x, int y, int w, int h, int alpha)
{
    int i, icon, row_x, top, fade, dy, sel, row_y, line_y, line_x;
    int *cur;
    int (*tab)[2];
    u8 *st, *info, *row_state;
    RowTexts tab_a, tab_b;

    st = func_003766C0();
    cur = (int *)(st + 0x64);
    tab_a = *(RowTexts *)g_0041CCE0;
    tab_b = *(RowTexts *)g_0041CD40;
    if (*(int *)(st + 0x9A4) != 3) {
        func_003D4080(x, y, 0, w, h, alpha, 1);
        return;
    }
#ifdef SW2E_PC
    tab = tab_a.pair;       /* the original leaves both unset for other values */
    icon = 0;
#endif
    info = st + 0x404;
    top = cur[1];
    sel = cur[0];
    switch (*(int *)(st + 0x424)) {
    case 0x3E:
        tab = tab_a.pair;
        break;
    case 0x49:
    case 0x54:
    case 0x5D:
        tab = tab_b.pair;
        break;
    }
    switch (*(int *)(info + 0x18)) {
    case 0x36:
    case 0x37:
    case 0x38:
        icon = 0xB;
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
        icon = 9;
        break;
    }
    func_003D4080(x, y, 0, 0x1F8, 0x101, alpha, 1);

    row_state = g_00799A38;
    fade = alpha & 0xFF;
    sel -= top;
    tab += top;
    for (i = 0, row_x = x + 0x14, row_y = y + 0x11; i < 4; i++, row_y += 0x3B, tab++) {
        dy = row_shift(i);
        if (i == sel)
            func_002C8500(row_x, row_y + dy, 0, 0x1B8, 0x18, fade, 1);
        else
            func_002C80A0(row_x, row_y + dy, 0, 0x1B8, 0x18, fade, 1);
        func_001ABEA0(func_00376810(), 0x1D, row_x + 0x10, row_y + 1, 0, 0x48, 0x14, 0,
                      0, 0x48, 0x14, fade, 1, 0);
        FONT_EDGE(6);
        FONT_SIZE(16.0f);
        func_00146B40(ROW_TEXT(tab[0][0]), row_x + 0x68, row_y + 3, 0x140, 0x10, 1, 0);
        FONT_SIZE(16.0f);
        FONT_EDGE(5);

        ROW_LOWER = 1;
        if (i == sel)
            func_002C8500(row_x, row_y + 0x18, 0, 0x1B8, 0x18, fade, 1);
        else
            func_002C80A0(row_x, row_y + 0x18, 0, 0x1B8, 0x18, fade, 1);
        ROW_LOWER = 0;
        func_001ABEA0(func_00376810(), 0x1D, row_x + 0x10, row_y + 0x19, 0, 0x48, 0x14, 0,
                      0x14, 0x48, 0x14, fade, 1, 0);
        FONT_EDGE(6);
        FONT_SIZE(16.0f);
        func_00146B40(ROW_TEXT(tab[0][1]), row_x + 0x68, row_y + 0x1B, 0x140, 0x10, 1, 0);
        FONT_SIZE(16.0f);
        FONT_EDGE(5);
    }
    for (i = 0, line_x = x + 0x14, line_y = y + 0x43; i < 3; i++, line_y += 0x3B)
        func_003D43D0(line_x, line_y, 0, 0x1B8, fade, 1);
    if (*(int *)(st + 0x9A4) == 3)
        func_001A3460(x + 0x1D4, y + 9, 0, 0x10, 0xEF, fade, icon, 4, top, 1);
}

/* ======================================================================================== */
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

/* Where a text of w x h at scale (sx, sy) starts so that it is centred (0x0026FBE0, static in the original). */
static void letters_origin(float w, float h, float sx, float sy, int x, int y)
{
    if (x != 0)
        *(float *)PS2_PTR(x) = (512.0f - w * sx) * 0.5f;
    if (y != 0) {
        if ((*(u32 *)(g_00669F60 + 0x0) & 2) != 0)
            *(float *)PS2_PTR(y) = (192.0f - h * sy) * 0.5f;
        else
            *(float *)PS2_PTR(y) = (384.0f - h * sy) * 0.5f;
    }
}

/* Shared body of 0x0026FF00 / 0x002705B0: the letters of row `idx` (count +0x28), 40 x 48 each
 * at scale (sx, sy), 36 apart, centred by letters_origin and moved down by `dy`, written as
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
    letters_origin(span + 40.0f, 48.0f, sx, sy, (int)PS2_ADDR(&pos[0]), (int)PS2_ADDR(&pos[1]));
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
