/*
 * cmnparts.c - common interface parts (original source file cmnparts.c: its name is passed to
 * the file loader at 0x001A9030 and 0x001A9140, which open LINKDATA entry 6, the portraits).
 * Written: 0x001A8F00-0x001AC970 (portraits, glyph and name sprites, TIM2 drawing, window layouts,
 * interface textures, target search); the projectile code after it is likely Bullet.c.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Portraits: 0xB1 images of 0x1600 bytes (64 x 72, 8-bit, then a 256-colour palette) kept in a
 * 0x70A40-byte buffer; officer portraits 0-0x21 and 0x33-0x38 have four variants each,
 * 0x22-0x32 one. A portrait object (0x170 bytes) holds two GS uploads (image, palette) and a
 * sprite packet at +0x120.
 */

#define SW2E_FILE_CMNPARTS_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00104600   /* the original callers here pass the image as an int */
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC
void func_00104600(unsigned char *, int, unsigned int, int, int, int, int, int, int, int);
#define IMG_ARG(p) ((int)(p))
#else
#define IMG_ARG(p) (p)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"
typedef unsigned long long u64;

#define g_70000154 (*(int *)PS2_PTR(0x70000154))    /* (scratchpad) the vertical scale */

/* A texture coordinate pair (texel centres). */
#define GS_UV(u, v) ((u64)(long long)((u) << 4 | 8) | (u64)(long long)((v) << 4 | 8) << 16)

#ifdef SW2E_PC
extern ps2ptr g_0068F3D0_a;                   /* the portraits' buffer */
#define g_0068F3D0 ((u8 *)PS2_PTR(g_0068F3D0_a))
#define g_0068F3D0_SET(v) (g_0068F3D0_a = PS2_ADDR(v))
#else
extern u8 *g_0068F3D0[];
#define g_0068F3D0 (g_0068F3D0[0])
#define g_0068F3D0_a (*(ps2ptr *)&g_0068F3D0)
#define g_0068F3D0_SET(v) (g_0068F3D0 = (v))
#endif
extern u8 *g_0068F10C[0xB1];             /* the portraits loaded */
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;                   /* the officer table (0x2C bytes each; +6 portrait) */
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
extern const char g_00425D40[];          /* "cmnparts.c" */

void func_001A9030(void);
void func_001A9450(u8 *f, int x, int y, int z, int w, int h, int alpha, int flip, int half);

/* A screen point; `half` gives it in half lines (unscaled). */
static inline u64 face_xyz(int x, int sy, int z, int half)
{
    if (half != 0)
        return (u64)(long long)(x * 0x10 + 0x7000) | (u64)(long long)(sy * 8 + 0x7900) << 16
               | (u64)(long long)(0xFFFE - z) << 32;
    return (u64)(long long)(x * 0x10 + 0x7000)
           | (u64)(long long)((sy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
           | (u64)(long long)(0xFFFE - z) << 32;
}

static inline int scale_y(int y)
{
    return y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
}

/* 0x001A8F00, 0x30 bytes, matching. Takes the portraits' buffer and loads the main portraits. */
void func_001A8F00(void)
{
    g_0068F3D0_SET(func_00102DB0(0x10, 0x70A40));
    func_001A9030();
}

/* 0x001A8F30, 0xF8 bytes, matching. Copies portrait `k` (variant `v`) from the portraits' file `f` (+0
 * the file, +4 its table) to `dst` and records it. Returns the next free place. */
u8 *func_001A8F30(u8 **f, u8 *dst, int k, int v)
{
    int i;

    if ((k >= 0 && k < 0x1C) || (k >= 0x1C && k < 0x22))
        i = v + k * 4;
    else if (k >= 0x22 && k < 0x33)
        i = k + 0x66;
    else if (k >= 0x33 && k < 0x39)
        i = v + ((k - 0x33) * 4 + 0x99);
    else
        return dst;
    func_00118AC0((unsigned int *)(dst), f[0] + *(int *)(f[0] + 8) * *(int *)(f[1] + i * 8) + 0x40, 0x1600);
    g_0068F10C[i] = dst;
    return dst + 0x1600;
}

/* 0x001A9030, 0x104 bytes, matching. Loads the first variant of portraits 0-0x21, 0x30 and 0x33-0x38. */
void func_001A9030(void)
{
    u8 *f[2], *p;
    u8 *file;
    int k;

    func_00118850((unsigned char *)(g_0068F10C), 0x2C4);
    file = func_001026D0(1, 6, 0, 1, 0, 0, g_00425D40, 0x56D);
    f[0] = file;
    f[1] = file + 0x10;
    p = g_0068F3D0;
    for (k = 0; k < 0x1C; k++)
        p = func_001A8F30(f, p, k, 0);
    for (k = 0x1C; k < 0x22; k++)
        p = func_001A8F30(f, p, k, 0);
    p = func_001A8F30(f, p, 0x30, 0);
    for (k = 0x33; k < 0x39; k++)
        p = func_001A8F30(f, p, k, 0);
    func_00102EC0(file);
}

#ifndef SW2E_PC
extern u64 g_0068F0F0[];                /* reached from 0x0068F0F0: +0x2E0 the portraits' buffer */
#endif

#pragma push
#pragma opt_unroll_loops on
/* 0x001A9140, 0x204 bytes, matching. Loads the portraits needed by the players' officers (eight each, all
 * four variants) and 0x22-0x32. */
void func_001A9140(void)
{
    int p;
    u32 s;
    int v;
    int used[0x40];
    u8 *file;
    u32 n;
    u8 *d;
    u8 *f[2];
#ifndef SW2E_PC
    u8 *por = (u8 *)g_0068F0F0;
#endif

    func_00118850((u8 *)g_0068F10C, 0x2C4);
    func_00118850((u8 *)used, 0x100);
    n = 0;
    for (p = 0; (u32)p < 2; p++) {
        for (s = 0; s < 8; s++) {
            int o = func_003620E0(p, s);

            if (o >= 0 && o <= 0x19E) {
                o = g_005BA6A0[func_002F27D0(o) * 0x2C + 6];
                used[o] = 1;
                n += 4;
            }
        }
    }
    for (p = 0x22; p < 0x33; p++, n++)
        used[p] = 1;
    if ((int)n > 0) {
        file = func_001026D0(1, 6, 0, 1, 0, 0, g_00425D40, 0x5AE);
#ifndef SW2E_PC
        d = *(u8 **)(por + 0x2E0);
#else
        d = g_0068F3D0;
#endif
        f[0] = file;
        f[1] = file + 0x10;
        for (p = 0; p < 0x39; p++) {
            if (used[p] == 0)
                continue;
            if (p >= 0x22 && p < 0x33) {
                d = func_001A8F30(f, d, p, 0);
            } else {
                for (v = 0; v < 4; v++)
                    d = func_001A8F30(f, d, p, v);
            }
        }
        func_00102EC0(file);
    }
}
#pragma pop

/* 0x001A9350, 0x48 bytes, matching. Frees the portraits. */
void func_001A9350(void)
{
#ifndef SW2E_PC
    u8 *b = (u8 *)g_0068F10C - 0x1C;      /* one object: the list at +0x1C, the buffer at +0x2E0 */

    if (g_0068F3D0 != 0) {
        func_00102EC0(*(u8 **)(b + 0x2E0));
        *(u8 **)(b + 0x2E0) = 0;
    }
    func_00118850(b + 0x1C, 0x2C4);
#else
    if (g_0068F3D0 != 0) {
        func_00102EC0(g_0068F3D0);
        g_0068F3D0_SET(0);
    }
    func_00118850((unsigned char *)(g_0068F10C), 0x2C4);
#endif
}

/* 0x001A93A0, 0xAC bytes, matching. A new portrait object. */
u8 *func_001A93A0(int x, int y, int z, int w, int h, int alpha, int flip, int half)
{
    u8 *f = func_00104250(0x170);

    func_001A9450(f, x, y, z, w, h, alpha, flip, half);
    return f;
}

/* Sets the portrait's sprite: (0, 0)-(0x40, 0x47), mirrored with `flip`, at (x, y), w x h. */
static inline void face_set(u8 *f, int x, int y, int z, int w, int h, int alpha, u64 uv0,
                            u64 uv1, int half)
{
    *(u64 *)(f + 0x140) = (u64)(long long)alpha << 24 | 0x3F80000000808080ULL;
    *(u64 *)(f + 0x148) = uv0;
    *(u64 *)(f + 0x158) = uv1;
    *(u64 *)(f + 0x150) = face_xyz(x, scale_y(y), z, half);
    *(u64 *)(f + 0x160) = face_xyz(w + x, scale_y(h) + scale_y(y), z, half);
}

/* (the original writes the four cases out) */
static inline void face_sprite(u8 *f, int x, int y, int z, int w, int h, int alpha, int flip,
                               int half)
{
    if (flip == 0) {
        if (half != 0)
            face_set(f, x, y, z, w, h, alpha, 0x80008, 0x4780408, 1);
        else
            face_set(f, x, y, z, w, h, alpha, 0x80008, 0x4780408, 0);
    } else {
        if (half != 0)
            face_set(f, x, y, z, w, h, alpha, 0x803F8, 0x4780008, 1);
        else
            face_set(f, x, y, z, w, h, alpha, 0x803F8, 0x4780008, 0);
    }
}

/* 0x001A9450, 0x6DC bytes, matching. Sets portrait object `f` up: its two uploads, its texture (at 0x1D04,
 * or 0x1324 with `half`) and its sprite. */
void func_001A9450(u8 *f, int x, int y, int z, int w, int h, int alpha, int flip, int half)
{
    func_00104520(f);
    func_00104520(f + 0x90);
    if (flip == 0) {
        if (half != 0) {
            func_001057F0(f + 0x120, 0x20026405D9309324ULL, 0);
            face_set(f, x, y, z, w, h, alpha, 0x80008, 0x4780408, 1);
        } else {
            func_001057F0(f + 0x120, 0x2003A005D9309D04ULL, 0);
            face_set(f, x, y, z, w, h, alpha, 0x80008, 0x4780408, 0);
        }
    } else {
        if (half != 0) {
            func_001057F0(f + 0x120, 0x20026405D9309324ULL, 0);
            face_set(f, x, y, z, w, h, alpha, 0x803F8, 0x4780008, 1);
        } else {
            func_001057F0(f + 0x120, 0x2003A005D9309D04ULL, 0);
            face_set(f, x, y, z, w, h, alpha, 0x803F8, 0x4780008, 0);
        }
    }
}

/* 0x001A9B30, 0x1A8 bytes, matching. Puts portrait `id` (low byte the portrait, high byte the variant;
 * the first loaded one when it is not) into object `f`'s uploads. */
#ifndef SW2E_PC
extern u64 g_0068F0F0[];                 /* (the block the portraits belong to: +0x1C) */
typedef struct {
    u8 pad[0x1C];
    u8 *loaded[0xB1];                    /* g_0068F10C */
} PortraitBlock;
#endif
void func_001A9B30(u8 *f, u32 id, int half)
{
#ifdef SW2E_PC
#define POR(i) g_0068F10C[i]             /* (a table of PS2 addresses: never through a native u8 **) */
#else
    PortraitBlock *por = (PortraitBlock *)g_0068F0F0;
#define POR(i) por->loaded[i]
#endif
    int v = (u16)id;
    int i;
    u8 *img;

    id = (u8)id;
    v = (u8)(v >> 8);
    i = 0;
    if ((int)id < 0x22)
        i = v + id * 4;
    else if ((int)id < 0x33)
        i = id + 0x66;
    else if ((int)id < 0x39)
        i = v + ((id - 0x33) * 4 + 0x99);
    if (POR(i) == 0) {
        for (i = 0; i < 0xB1; i++) {
            if (POR(i) != 0)
                break;
        }
    }
    img = POR(i);
    if (img == 0)
        return;
    if (half != 0) {
        func_00104600(f, IMG_ARG(img), 0x1200, 0x1324, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104600(f + 0x90, IMG_ARG(img + 0x1200), 0x400, 0x1320, 0, 0x10, 0, 0, 0x10, 0x10);
    } else {
        func_00104600(f, IMG_ARG(img), 0x1200, 0x1D04, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104600(f + 0x90, IMG_ARG(img + 0x1200), 0x400, 0x1D00, 0, 0x10, 0, 0, 0x10, 0x10);
    }
#undef POR
}

/* 0x001A9CE0, 0x5C4 bytes, matching. Moves portrait object `f`'s sprite. */
void func_001A9CE0(u8 *f, int x, int y, int z, int w, int h, int alpha, int flip, int half)
{
    face_sprite(f, x, y, z, w, h, alpha, flip, half);
}

/* 0x001AA2B0, 0xC bytes, matching. Hides it. */
void func_001AA2B0(u8 *f)
{
    *(u64 *)(f + 0x150) = 0;
    *(u64 *)(f + 0x160) = 0;
}

/* 0x001AA2C0, 0x54 bytes, matching. Draws it on layer `layer` (when shown). */
void func_001AA2C0(u8 *f, int layer)
{
    if (*(u64 *)(f + 0x150) != 0) {
        func_001046E0(f, layer);
        func_001046E0(f + 0x90, layer);
        func_00105900(f + 0x120, layer);
    }
}

/* 0x001AA320, 0xD8 bytes, matching. The width at size `size` of character `c` of font `font` (+0x14 its
 * count, +0x18 its widths, +0x20 / +0x24 the scale), or above 0x2D0 of officer name `c`.
 * The original lists the float last (same registers: a0-a1 then f12; its callers schedule the
 * f12 move last); the PC build keeps the order of sw2e_protos.h. Same body twice. */
#ifndef SW2E_PC
int func_001AA320(u8 *font, u32 c, float size)
{
    if (c <= 0x2D0) {
        if (*(u32 *)(font + 0x14) <= c)
            return 0;
        {
            float w = (float)(*(u16 *)(font + 0x24) * (PS2_LOADP(u8 *, (font + 0x18)))[c]
                              / *(u16 *)(font + 0x20));
            return (int)(w * size / 20.0f);
        }
    }
    return func_00146D00(size, (const unsigned char *)(func_0019B0C0(c)), (int)(size * 72.0f / 20.0f));
}
#define CHAR_W(f, font, c) func_001AA320(font, c, f)
#else
int func_001AA320(float size, u8 *font, u32 c)
{
    if (c <= 0x2D0) {
        if (*(u32 *)(font + 0x14) <= c)
            return 0;
        {
            float w = (float)(*(u16 *)(font + 0x24) * (PS2_LOADP(u8 *, (font + 0x18)))[c]
                              / *(u16 *)(font + 0x20));
            return (int)(w * size / 20.0f);
        }
    }
    return func_00146D00(size, (const unsigned char *)(func_0019B0C0(c)), (int)(size * 72.0f / 20.0f));
}
#define CHAR_W(f, font, c) func_001AA320(f, font, c)
#endif

/* A font (0x004053C0 the text font, 0x004053F0 the names' font). */
typedef struct {
    u64 tex0[2];          /* the two texture pages (the second for glyphs past 400) */
    ps2ptr uv;            /* +0x10 u16 *: the extra glyphs' texels */
    u32 count;            /* +0x14 glyphs with a width */
    ps2ptr widths;        /* +0x18 u8 * */
    u16 tex_w, tex_h;     /* +0x1C */
    u16 cell_w, cell_h;   /* +0x20 */
    u16 scale;            /* +0x24 */
    u16 pad;
    u16 cols, rows;       /* +0x28 glyphs per row and rows per page */
} Font;

#define FONT_UV(f) ((u16 *)PS2_PTR((f)->uv))
#define FONT_WIDTHS(f) ((u8 *)PS2_PTR((f)->widths))

extern Font g_004053C0, g_004053F0;
extern const u8 g_004248F0[][4];         /* text colours (RGB) */

typedef struct { float x, y, z, w; } NamePoint;

/* The width of glyph `c` in the font's own size. */
static inline int glyph_w(const Font *f, u32 c) { return FONT_WIDTHS(f)[c]; }

/* The texture page of glyph `code` (bit 31: a glyph of the font's table). */
static inline u64 glyph_tex(const Font *f, u32 code)
{
    u32 n = f->cols * f->rows;

    if (code & 0x80000000) {
        if ((code & 0x7FFFFFFF) <= 400)
            return f->tex0[0];
    } else {
        if (f->tex0[1] == (u64)-1)
            return f->tex0[0];
        if (code < n)
            return f->tex0[0];
    }
    return f->tex0[1];
}

/* The code of glyph `c` of the font's table. */
static inline u32 table_code(u32 c) { return c | 0x80000000; }

/* The texels of glyph `code`. */
static inline void glyph_cell(const Font *f, u32 c, u32 *u, u32 *v)
{
    u32 code = c;

    if (code & 0x80000000) {
        *u = FONT_UV(f)[(code & 0x7FFFFFFF) * 2];
        *v = FONT_UV(f)[(code & 0x7FFFFFFF) * 2 + 1];
    } else if (f->tex0[1] == (u64)-1) {
        *u = f->cell_w * (code % f->cols);
        *v = f->cell_h * (code / f->cols);
    } else {
        u32 n = f->cols * f->rows;

        *u = f->cell_w * (code % n % f->cols);
        *v = f->cell_h * (code % n / f->cols);
    }
}

/* The floats `s` and `t` as one 64-bit ST register. */
#define ST_REG(s, t) ((u64)*(u32 *)&(s) | (u64)*(u32 *)&(t) << 32)

/* The GS position of `p` (already in GS units). */
static inline u64 name_gs(const NamePoint *p)
{
    int i[4];

    v4_ftoi4(i, p);
    i[2] >>= 4;
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

/* The GS position of `p`, a screen point. */
static inline u64 name_screen(const NamePoint *p)
{
    return (u64)(long long)((int)p->x * 0x10 + 0x7000)
           | (u64)(long long)((scale_y((int)p->y) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
           | (u64)(long long)(int)(65534.0f - p->z) << 32;
}

/* The colour `k` of the text palette with alpha `a`, Q 1.0. */
#define NAME_RGBA(k, a)                                                         \
    ((u64)g_004248F0[k][0] | (u64)g_004248F0[k][1] << 8                         \
     | (u64)g_004248F0[k][2] << 16 | (u64)(long long)(a) << 24 | (u64)0x3F800000 << 32)

/* 0x001AA400, 0x5A4 bytes, matching. Glyph `c` of the names' font at size `size` (height `h`) at point
 * `pos` into packet `p` (colour `col`, alpha `a`; `flat` for screen coordinates, else GS ones
 * with narrower glyphs at half height). Returns its width. */
static float func_001AA400(float size, float h, u8 *p, int c, float *pos, int col, int a, int flat)
{
    u32 v;
    const Font *f;
    NamePoint lo __attribute__((aligned(16)));
    float s, t;
    NamePoint hi __attribute__((aligned(16)));
    float w;
    u32 u;
    u32 code;

    w = 0.0f;
    f = &g_004053F0;
    if ((u32)c <= 0x2D0)
        w = size * (float)(u32)glyph_w(f, c) / 20.0f;
    v4_copy(&lo, pos);
    v4_copy(&hi, pos);
    if (flat != 0) {
        hi.y += h;
    } else {
        w = w * 0.8f;
        hi.y = 0.5f * h + hi.y + 0.0f;
    }
    hi.x += w;
    code = table_code(c);
    *(u64 *)(p + 0x18) = glyph_tex(&g_004053F0, code);
    *(u64 *)(p + 0x20) = NAME_RGBA(col, a);
    glyph_cell(f, table_code(c), &u, &v);
    s = (float)(int)u / (float)(int)f->tex_w + 0.001f;
    t = (float)(int)(v + 1) / (float)(int)f->tex_h;
    *(u64 *)(p + 0x28) = ST_REG(s, t);
    s = (float)(int)(u + glyph_w(f, c)) / (float)(int)f->tex_w;
    t = (float)(int)(v + f->cell_h) / (float)(int)f->tex_h - 0.001f;
    *(u64 *)(p + 0x38) = ST_REG(s, t);
    if (flat != 0) {
        *(u64 *)(p + 0x30) = name_screen(&lo);
        *(u64 *)(p + 0x40) = name_screen(&hi);
    } else {
        *(u64 *)(p + 0x30) = name_gs(&lo);
        *(u64 *)(p + 0x40) = name_gs(&hi);
    }
    return w;
}

/* The colour `k` of the text palette with alpha `a`, Q 1.0. */
static inline u64 name_rgbaq(int k, int a)
{
    const u8 *c = g_004248F0[k];

    return (u64)c[0] | (u64)c[1] << 8 | (u64)c[2] << 16 | (u64)(long long)a << 24 | (u64)0x3F800000 << 32;
}

/* The GS position of the screen point `at` (half lines). */
static inline u64 name_half(const NamePoint *at)
{
    int i[4];
    NamePoint v;

    v4_copy(&v, at);
    v.x += 1792.0f;
    v.y += 1936.0f;
    v.z = 65534.0f - v.z;
    v4_ftoi4(i, &v);
    i[2] >>= 4;
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

/* The same, 480 lines squeezed to 448 half lines. */
static inline u64 name_flat(const NamePoint *at)
{
    NamePoint v;

    v4_copy(&v, at);
    {
        float y = 1.1666666f * v.y;

        v.y = y * 0.5f;
    }
    return name_half(&v);
}

/* Whether `c` leads a two-byte (Shift-JIS) character. */
#define IS_LEAD(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xEF) \
                    || ((c) >= 0xFA && (c) <= 0xFC))

/* The width at size `size` of glyph `g`. */
static inline int glyph_width(const Font *f, u32 g, const float size)
{
    if (f->count <= g) {
        return 0;
    } else {
        float w = (float)(f->scale * FONT_WIDTHS(f)[(int)g] / f->cell_w);

        return (int)(w * size / 20.0f);
    }
}

/* 0x001AA9B0, 0x7D4 bytes, matching. Officer `id`'s name (0x2F9: func_003724C0's text) in the text font,
 * one packet per glyph from `p` (shrunk to fit size x 72 / 20); two-byte characters are drawn
 * as '@'. The width goes to `out` (when given). Returns the number of glyphs. */
static int func_001AA9B0(float size, float h, u8 *p, u32 id, float *pos, int col, int a, int flat,
                  float *out)
{
    Font *f;
    NamePoint lo __attribute__((aligned(16)));
    NamePoint hi __attribute__((aligned(16)));
    u32 g;
    u32 code;
    u32 v;
    float m;
    float w;
    const u8 *text;
    u32 u;
    float s, t;
    float adv;
    float cw;
    int n = 0;

    f = &g_004053C0;
    v4_copy(&lo, pos);
    v4_copy(&hi, pos);
    if (flat != 0)
        hi.y += h;
    else
        hi.y = 0.5f * h + hi.y + 0.0f;
    if (id == 0x2F9)
        text = (const u8 *)func_003724C0();
    else
        text = (const u8 *)func_0019B0C0(id);
#ifdef SW2E_PC
    w = (float)func_00146CA0(size, text);
#else
    {
        int func_00146CA0(const u8 *, float);   /* the original's caller sets the text first */

        w = (float)func_00146CA0(text, size);
    }
#endif
    m = 72.0f * size / 20.0f;
    if (w > m)
        size = size * m / w;
    cw = size * (float)(u32)f->scale / (float)(u32)f->cell_w;
    for (; (u8)*(const signed char *)text != 0; text++, n++, p += 0x50) {
        int c = *text;

        if (c >= 0x20 && c < 0x7F) {
            code = c;
        } else if (IS_LEAD(c)) {
            text++;
            code = '@';
        }
        g = func_00145FB0(&g_004053C0, code);
        if (g == 0xFFU)
            break;
        *(u64 *)(p + 0x18) = glyph_tex(&g_004053C0, g);
        *(u64 *)(p + 0x20) = name_rgbaq(col, a);
        glyph_cell(f, g, &u, &v);
        s = (float)(int)u / (float)(int)f->tex_w;
        t = (float)(int)v / (float)(int)f->tex_h;
        *(u64 *)(p + 0x28) = ST_REG(s, t);
        s = (float)(int)(u + f->cell_w) / (float)(int)f->tex_w;
        t = (float)(int)(v + f->cell_h - 1) / (float)(int)f->tex_h;
        *(u64 *)(p + 0x38) = ST_REG(s, t);
        adv = (float)glyph_width(f, g, size);
        if (flat != 0) {
            hi.x = lo.x + cw;
            *(u64 *)(p + 0x30) = name_flat(&lo);
            *(u64 *)(p + 0x40) = name_flat(&hi);
            lo.x += adv;
        } else {
            hi.x = 0.8f * cw + lo.x + 0.0f;
            *(u64 *)(p + 0x30) = name_gs(&lo);
            *(u64 *)(p + 0x40) = name_gs(&hi);
            lo.x = 0.8f * adv + lo.x + 0.0f;
        }
    }
    if (out != 0)
        *out = lo.x - pos[0];
    return n;
}

/* 0x001AB190, 0x3C bytes, matching. Character `id` (below 0x2D1: one glyph of the names' font) or
 * officer name `id`. Returns the number of packets used. */
int func_001AB190(float size, float h, u8 *p, u32 id, float *pos, int col, int a, int flat,
                  float *out)
{
    if (id <= 0x2D0) {
        *out = func_001AA400(size, h, p, id, pos, col, a, flat);
        return 1;
    }
    return func_001AA9B0(size, h, p, id, pos, col, a, flat, out);
}

/* 0x001AB1D0, 0x1C4 bytes, matching. Name `n`, a gap and title `t` (when they differ) from point `pos`
 * (moved past them). The width goes to `out` (when given). Returns the packets used. */
#ifndef SW2E_PC
/* The original order (floats among the ints): its callers set the arguments up in this order. */
int func_001AB1D0(u8 *p, u32 t, u32 n, float *pos, int col, int a, float size, int flat, float h, float *out)
{
    float x = pos[0], w;
    int k = func_001AB190(size, h, p, n, pos, col, a, flat, &w);

    if (flat != 0)
        pos[0] += w + (float)(int)(size * 8.0f / 20.0f);
    else
        pos[0] += (float)(int)(size * 8.0f / 20.0f) * 0.8f + w + 0.0f;

    if (t != n) {
        k += func_001AB190(size, h, p + k * 0x50, func_0019AE90(t), pos, col, a, flat, &w);
        pos[0] = pos[0] + w;
    }
    if (out != 0)
        *out = pos[0] - x;
    return k;
}
#define NAME_TITLE(size, h, p, t, n, pos, col, a, flat, out) \
    func_001AB1D0(p, t, n, pos, col, a, size, flat, h, out)
#else
/* The PC build keeps the order of sw2e_protos.h (same body). */
int func_001AB1D0(float size, float h, u8 *p, u32 t, u32 n, float *pos, int col, int a,
                  int flat, float *out)
{
    float x = pos[0], w;
    int k = func_001AB190(size, h, p, n, pos, col, a, flat, &w);

    if (flat != 0)
        pos[0] += w + (float)(int)(size * 8.0f / 20.0f);
    else
        pos[0] += (float)(int)(size * 8.0f / 20.0f) * 0.8f + w + 0.0f;

    if (t != n) {
        k += func_001AB190(size, h, p + k * 0x50, func_0019AE90(t), pos, col, a, flat, &w);
        pos[0] = pos[0] + w;
    }
    if (out != 0)
        *out = pos[0] - x;
    return k;
}
#define NAME_TITLE(size, h, p, t, n, pos, col, a, flat, out) \
    func_001AB1D0(size, h, p, t, n, pos, col, a, flat, out)
#endif

/* 0x001AB3A0, 0x88 bytes, matching. The width of record `rec`'s title with a gap and character 0x1DD. */
int func_001AB3A0(float size, u8 *font, u8 *rec)
{
    u32 t = func_0019AE90(func_003629E0(PS2_ADDR(rec)));

    int w = CHAR_W(size, font, t);

    w += (int)(size * 8.0f / 20.0f);
    return w + CHAR_W(size, font, 0x1DD);
}

/* 0x001AB430, 0xB0 bytes, matching. Draws record `rec`'s title and character 0x1DD. */
int func_001AB430(float size, float h, u8 *p, u8 *rec, float *pos, int col, int a, int flat,
                  float *out)
{
    return NAME_TITLE(size, h, p, 0x1DD, func_0019AE90(func_003629E0(PS2_ADDR(rec))), pos, col, a, flat, out);
}

extern int g_0045D1C8;                   /* (small data) 1: textures at the second place */

/* Image `k` of a pack `f` (+8 the unit, +0x10 the offsets). */
#define PACK_IMAGE(f, k) ((f) + *(int *)((f) + 8) * ((int *)((f) + 0x10))[(k) * 2])

/* 0x001AB4E0, 0x4B4 bytes, matching. Draws TIM2 image `img` (with the palette of `pal`) on layer `layer`:
 * texels (u, v) `uw` x `vh` (-1: all) at (x, y) `w` x `h` (-1: its size), centred on (x, y)
 * with `centred`, colour `rgba`. */
void func_001AB4E0(u8 *img, u8 *pal, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, const u32 *rgba, int layer, int centred)
{
#ifdef SW2E_PC
    /* a picture whose bank is not loaded (a part not decompiled yet left it out): not drawn */
    if (img < sw2e_ram || img + 0x40 > sw2e_ram + PS2_RAM_SIZE || pal < sw2e_ram
        || pal + 0x40 > sw2e_ram + PS2_RAM_SIZE || img[0] != 'T' || img[1] != 'I' || img[2] != 'M' || img[3] != '2'
        || pal[0] != 'T' || pal[1] != 'I' || pal[2] != 'M' || pal[3] != '2')
        return;
#endif
    u8 *info = func_00106F10(img);
    u64 t;
    u8 *p;

    if (g_0045D1C8 == 1)
        t = func_00104AC0(img, 0x1320, layer);
    else
        t = func_00104AC0(img, 0x1D00, layer);

    t = func_00106C50(t, func_00104D00(pal, 0x3FFC, layer));
    p = func_00105860(t, 0);
    *(u64 *)(p + 0x20) = ((u64)((const u8 *)rgba)[0] | (u64)((const u8 *)rgba)[1] << 8 | (u64)((const u8 *)rgba)[2] << 16 | (u64)((const u8 *)rgba)[3] << 24) | 0x3F80000000000000ULL;
    if (uw == -1)
        uw = *(u16 *)(info + 0x14) - 1;
    if (vh == -1)
        vh = *(u16 *)(info + 0x16) - 1;
    *(u64 *)(p + 0x28) = GS_UV(u, v);
    *(u64 *)(p + 0x38) = GS_UV(uw + u, vh + v);
    if (w == -1)
        w = *(u16 *)(info + 0x14);
    if (h == -1)
        h = *(u16 *)(info + 0x16);
    if (centred != 0) {
        y = y - h / 2;
        x = x - w / 2;
        *(u64 *)(p + 0x30) = (u64)(long long)(0xFFFE - z) << 32
                             | ((u64)(long long)(x * 0x10 + 0x7000)
                                | (u64)(long long)((scale_y(y) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
        *(u64 *)(p + 0x40) = (u64)(long long)(0xFFFE - z) << 32
                             | ((u64)(long long)((w + x) * 0x10 + 0x7000)
                                | (u64)(long long)((scale_y(h + y) * 0x10 - 0xE00) / g_70000154 + 0x8000)
                                      << 16);
    } else {
        *(u64 *)(p + 0x30) = (u64)(long long)(0xFFFE - z) << 32
                             | ((u64)(long long)(x * 0x10 + 0x7000)
                                | (u64)(long long)((scale_y(y) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
        *(u64 *)(p + 0x40) = (u64)(long long)(0xFFFE - z) << 32
                             | ((u64)(long long)((w + x) * 0x10 + 0x7000)
                                | (u64)(long long)((scale_y(h + y) * 0x10 - 0xE00) / g_70000154 + 0x8000)
                                      << 16);
    }
    func_00105900(p, layer);
}

/* 0x001AB9A0, 0x60 bytes, matching. The same in grey 0x80 with alpha `alpha`. */
void func_001AB9A0(u8 *img, u8 *pal, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, int alpha, int layer, int centred)
{
    u8 c[4];

    c[0] = 0x80;
    c[3] = (u8)alpha;
    c[1] = 0x80;
    c[2] = 0x80;
    func_001AB4E0(img, pal, x, y, z, w, h, u, v, uw, vh, (const u32 *)c, layer, centred);
}

/* 0x001ABA00, 0x70 bytes, matching. With its own palette. */
void func_001ABA00(u8 *img, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   int alpha, int layer, int centred)
{
    func_001AB9A0(img, img, x, y, z, w, h, u, v, uw, vh, alpha, layer, centred);
}

/* 0x001ABA70, 0x3C bytes, matching. The whole image. */
void func_001ABA70(u8 *img, int x, int y, int z, int w, int h, int alpha, int layer, int centred)
{
    func_001ABA00(img, x, y, z, w, h, 0, 0, -1, -1, alpha, layer, centred);
}

/* 0x001ABAB0, 0x50 bytes, matching. The size of TIM2 image `img`. */
void func_001ABAB0(u8 *img, u32 *w, u32 *h)
{
    u8 *info = func_00106F10(img);

    if (w != 0)
        *w = *(u16 *)(info + 0x14);
    if (h != 0)
        *h = *(u16 *)(info + 0x16);
}

/* 0x001ABB00, 0x90 bytes, matching. Image `i` of pack `f` with the palette of image `j`. */
void func_001ABB00(u8 *f, int i, int j, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, const u32 *rgba, int layer, int centred)
{
    u8 *t = f + 0x10;

    func_001AB4E0(f + *(int *)(f + 8) * *(int *)(t + i * 8), f + *(int *)(f + 8) * *(int *)(t + j * 8),
                  x, y, z, w, h, u, v, uw, vh, rgba, layer, centred);
}

/* 0x001ABB90, 0x150 bytes, matching. Image `i` of pack `f` at point `pos`, scaled by (sx, sy). */
void func_001ABB90(float sx, float sy, u8 *f, int i, float *pos, int alpha, int layer,
                   int centred)
{
    u8 *img = PACK_IMAGE(f, i), *info = func_00106F10(img);

    func_001ABA00(img, (int)pos[0], (int)pos[1], (int)pos[2],
                  (int)((float)*(u16 *)(info + 0x14) * sx), (int)((float)*(u16 *)(info + 0x16) * sy),
                  0, 0, -1, -1, alpha, layer, centred);
}

/* 0x001ABCE0, 0x154 bytes, matching. The same with colour `rgba`. */
void func_001ABCE0(float sx, float sy, u8 *f, int i, float *pos, const u32 *rgba, int layer,
                   int centred)
{
    u8 *img = PACK_IMAGE(f, i), *info = func_00106F10(img);

    func_001AB4E0(img, img, (int)pos[0], (int)pos[1], (int)pos[2],
                  (int)((float)*(u16 *)(info + 0x14) * sx), (int)((float)*(u16 *)(info + 0x16) * sy),
                  0, 0, -1, -1, rgba, layer, centred);
}

/* 0x001ABE40, 0x54 bytes, matching. The whole image `i` of pack `f`. */
void func_001ABE40(u8 *f, int i, int x, int y, int z, int w, int h, int alpha, int layer,
                   int centred)
{
    func_001ABA70(PACK_IMAGE(f, i), x, y, z, w, h, alpha, layer, centred);
}

/* 0x001ABEA0, 0x74 bytes, matching. Part of image `i` of pack `f`. */
void func_001ABEA0(u8 *f, int i, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   int alpha, int layer, int centred)
{
    func_001ABA00(PACK_IMAGE(f, i), x, y, z, w, h, u, v, uw, vh, alpha, layer, centred);
}

typedef struct {
    int offset, size;        /* in units of the pack's word 2 */
} PackEntry;

/* 0x001ABF20, 0x174 bytes, matching. Image `i` of pack `f` with the palette of image `j`, scaled. */
void func_001ABF20(float sx, float sy, u8 *f, int i, int j, float *pos, int alpha, int layer,
                   int centred)
{
    PackEntry *t = (PackEntry *)(f + 0x10);
    u8 *img = f + t[i].offset * *(int *)(f + 8), *pal = f + t[j].offset * *(int *)(f + 8);
    u8 *info = func_00106F10(img);

    func_001AB9A0(img, pal, (int)pos[0], (int)pos[1], (int)pos[2],
                  (int)((float)*(u16 *)(info + 0x14) * sx), (int)((float)*(u16 *)(info + 0x16) * sy),
                  0, 0, -1, -1, alpha, layer, centred);
}

/* 0x001AC0A0, 0x38 bytes, matching. The size of image `i` of pack `f`. */
void func_001AC0A0(u8 *f, int i, u32 *w, u32 *h)
{
    func_001ABAB0(PACK_IMAGE(f, i), w, h);
}

/* A window layout: its place when hidden and shown (x, y, w, h each) and three bytes. */
typedef struct {
    short from[4];
    short to[4];
    u8 b[4];
} Layout;

extern Layout g_0068F070[4];             /* the top, bottom and two side windows' layouts */
#ifdef SW2E_PC
extern u64 g_0068F0F0, g_0068F0F8, g_0068F100;   /* the TEX0 values of the texture sets */
extern u32 g_0068F108;
#else
extern u64 g_0068F0F0[], g_0068F0F8[], g_0068F100[];   /* (lui, not gp) */
extern u32 g_0068F108[];
#define g_0068F0F0 (g_0068F0F0[0])
#define g_0068F0F8 (g_0068F0F8[0])
#define g_0068F100 (g_0068F100[0])
#define g_0068F108 (g_0068F108[0])
#endif
extern u8 g_00574DE0[][0x630];           /* the units */

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* (scratchpad) the random seed */

void vu0_sincos(float a, float *s, float *c);    /* VU0 micro subroutine 0x20 */
float vu0_atan2(float y, float x);                /* VU0 micro subroutine 0x30 */
float sqrtf(float x);

/* Where window layout `l` slides in from. */
static inline void layout_from(Layout *l, int x, int y, int w, int h)
{
    l->from[0] = x;
    l->from[1] = y;
    l->from[2] = w;
    l->from[3] = h;
    l->b[3] = 0;
    l->b[0] = 0x80;
}

/* Where it stops. */
static inline void layout_to(Layout *l, int x, int y, int w, int h)
{
    l->to[0] = x;
    l->to[1] = y;
    l->to[2] = w;
    l->to[3] = h;
    l->b[1] = 0x80;
    l->b[2] = 0xC;
}

/* 0x001AC0E0, 0x1B8 bytes, matching. The four windows' layouts (sliding in from above, below and the
 * sides). */
void func_001AC0E0(void)
{
    layout_from(&g_0068F070[0], 0, -0x10, 0x168, 0x28);
    layout_from(&g_0068F070[2], 0, -0x28, 0x130, 0x38);
    layout_from(&g_0068F070[1], 0x98, 0x168, 0x168, 0x28);
    layout_from(&g_0068F070[3], 0xD0, 0x170, 0x130, 0x38);

    layout_to(&g_0068F070[0], 0, 0, 0x168, 0x28);
    layout_to(&g_0068F070[2], 0, 0, 0x130, 0x38);
    layout_to(&g_0068F070[1], 0x98, 0x158, 0x168, 0x28);
    layout_to(&g_0068F070[3], 0xD0, 0x148, 0x130, 0x38);
}


/* 0x001AC2A0, 0xFC bytes, matching. Uploads officer `id`'s large portrait (LINKDATA entry 9 + portrait,
 * 0x2B for 0x22-0x32, entry - 7 for 0x33-0x38). */
void func_001AC2A0(u32 id)
{
    u32 k = ((u8 (*)[0x2C])g_005BA6A0)[func_002F27D0(id)][6];
    int e;
    u8 *f;

    if (k < 0x1C)
        e = k + 9;
    else if (k >= 0x1C && k < 0x22)
        e = k + 9;
    else if (k >= 0x22 && k < 0x33)
        e = 0x2B;
    else if (k >= 0x33 && k < 0x39)
        e = k - 7;
    else
        e = 9;
    f = func_001026D0(1, e, 0, 1, 0, 0, g_00425D40, 0xC76);
    func_00107440(f, 0x3860, 0x3F93);
    func_00102EC0(f);
}

/* 0x001AC3A0, 0x118 bytes, matching. Loads the interface textures (LINKDATA entry 7: the two main sets and
 * two plates, the second replacing the first) and the portraits. */
void func_001AC3A0(void)
{
    u8 *f = func_001026D0(1, 7, 0, 1, 0, 0, g_00425D40, 0xC89);
    int *o = (int *)(f + 0x10);           /* the images' offsets (in units of +8) */

    g_0068F0F0 = func_00107440(f + *(int *)(f + 8) * o[0], 0x3560, 0x3EE3);
    g_0068F0F8 = func_00107440(f + *(int *)(f + 8) * o[2], 0x3660, 0x3F53);
    g_0068F100 = func_00107420(f + *(int *)(f + 8) * o[4], 0, 0x4C, 0x80, 0x80, 0x3860, 0x3F97);
    g_0068F100 = func_00107420(f + *(int *)(f + 8) * o[6], 0, 0x4C, 0x80, 0x80, 0x3860, 0x3F9B);
    func_00102EC0(f);
    g_0068F108 = 0;
    func_001A8F00();
}

/* 0x001AC4C0, 0x1C bytes, matching. Frees the portraits. */
void func_001AC4C0(void)
{
    func_001A9350();
}

