/*
 * text_window.c - the battle's text windows (0x001AE550-0x001B92A4, after Bullet.c; the original file's
 * name is unknown). Complete: the windows, a menu and the screen fade.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Five windows of 0x128 bytes at 0x00693394: 0 and 1 plain, 2 a list (state at 0x00693390),
 * 3 one with two small portraits (0x00692AC0), 4 one with four portraits (0x00692DC0).
 */

#define SW2E_FILE_TEXT_WINDOW_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#ifndef SW2E_PC
/* The original callers set the floats up in the callee's real order (same registers). */
#define SW2E_OWN_PROTO_func_001AB1D0
int func_001AB1D0(unsigned char *, unsigned int, unsigned int, float *, int, int, float, float, int, float *);
#define NAME_TITLE(size, h, p, t, n, pos, col, a, flat, out) func_001AB1D0(p, t, n, pos, col, a, size, h, flat, out)
#else
#define NAME_TITLE(size, h, p, t, n, pos, col, a, flat, out) func_001AB1D0(size, h, p, t, n, pos, col, a, flat, out)
#endif
#ifndef SW2E_PC
/* The original callers set the floats up in the callee's real order (same registers). */
#define SW2E_OWN_PROTO_func_001AB430
int func_001AB430(unsigned char *, unsigned char *, float *, int, int, float, int, float, float *);
#define REC_TITLE(size, h, p, rec, pos, col, a, flat, out) func_001AB430(p, rec, pos, col, a, size, flat, h, out)
#else
#define REC_TITLE(size, h, p, rec, pos, col, a, flat, out) func_001AB430(size, h, p, rec, pos, col, a, flat, out)
#endif
#ifndef SW2E_PC
/* The glyph drawers' argument is a pointer for the original callers. */
#define SW2E_OWN_PROTO_func_00146270
void func_00146270(const unsigned char *, int, int, int, void *);
#define DRAW_TEXT(s, x, y, layer, arg) func_00146270((const unsigned char *)(s), x, y, layer, arg)
#else
#define DRAW_TEXT(s, x, y, layer, arg) func_00146270((const unsigned char *)(s), x, y, layer, (int)PS2_ADDR(arg))
#endif
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* A text window. */
typedef struct {
    int x, y, z;          /* -1: centred */
    int w, h;             /* -1: from the text */
    int tw, th;           /* the text's size */
    char text[0xFF];
    u8 pad[4];            /* +0x11B top, bottom, left, right margins */
    u8 state;             /* +0x11F */
    u8 b[8];              /* +0x120: speed, timer, opened, lines, style... */
} TextWindow;

extern TextWindow g_00693394[5];
extern u8 g_0068F3E0[2][0x370];
/* The text windows seen from the message block they follow (the original addresses them so). */
typedef struct {
    u8 before[0x3FB4];
    TextWindow w[5];
} TextWindowBlock;
#define TWIN (((TextWindowBlock *)g_0068F3E0)->w)
extern u8 g_00693390[];                  /* window 2 (4 bytes): its mode, kind, a time, a flag */
extern u8 g_00693968[];
#ifdef SW2E_PC
extern float g_0056CCC4;
#else
extern float g_0056CCC4[];
#define g_0056CCC4 (g_0056CCC4[0])
#endif
extern float g_0056CCC0[];     /* (font state) the character width and height */

/* Window 2's list (0x006935E8...), window 3's (0x00692DA0...), window 4's (0x00693380...). */
#ifdef SW2E_PC
extern int g_006934BC, g_006934C8, g_006934CC;
#else
extern int g_006934BC[], g_006934C8[], g_006934CC[];
#define g_006934BC (g_006934BC[0])
#define g_006934C8 (g_006934C8[0])
#define g_006934CC (g_006934CC[0])
#endif
#ifdef SW2E_PC
extern int g_006935E8, g_006935F0, g_006935F4, g_006935F8, g_006935FC;
#else
extern int g_006935E8[], g_006935F0[], g_006935F4[], g_006935F8[], g_006935FC[];
#define g_006935E8 (g_006935E8[0])
#define g_006935F0 (g_006935F0[0])
#define g_006935F4 (g_006935F4[0])
#define g_006935F8 (g_006935F8[0])
#define g_006935FC (g_006935FC[0])
#endif
#ifdef SW2E_PC
extern u8 g_006936FF, g_00693700, g_00693701, g_00693706, g_00693708;
#else
extern u8 g_006936FF[], g_00693700[], g_00693701[], g_00693706[], g_00693708[];
#define g_006936FF (g_006936FF[0])
#define g_00693700 (g_00693700[0])
#define g_00693701 (g_00693701[0])
#define g_00693706 (g_00693706[0])
#define g_00693708 (g_00693708[0])
#endif
#ifdef SW2E_PC
extern int g_00693834, g_00693840, g_00693844, g_00693848, g_0069384C;
#else
extern int g_00693834[], g_00693840[], g_00693844[], g_00693848[], g_0069384C[];
#define g_00693834 (g_00693834[0])
#define g_00693840 (g_00693840[0])
#define g_00693844 (g_00693844[0])
#define g_00693848 (g_00693848[0])
#define g_0069384C (g_0069384C[0])
#endif
#ifdef SW2E_PC
extern u8 g_0069382E, g_0069394F, g_00693950, g_00693951, g_00693952, g_00693956, g_00693958;
#else
extern u8 g_0069382E[], g_0069394F[], g_00693950[], g_00693951[], g_00693952[], g_00693956[], g_00693958[];
#define g_0069382E (g_0069382E[0])
#define g_0069394F (g_0069394F[0])
#define g_00693950 (g_00693950[0])
#define g_00693951 (g_00693951[0])
#define g_00693952 (g_00693952[0])
#define g_00693956 (g_00693956[0])
#define g_00693958 (g_00693958[0])
#endif
#ifdef SW2E_PC
extern u8 g_0069338C;
#else
extern u8 g_0069338C[];
#define g_0069338C (g_0069338C[0])
#endif
extern u16 g_00693384[], g_00693386[], g_00693388[], g_0069338A[];   /* window 4's name and faces */
#ifdef SW2E_PC
extern u32 g_00692DA0, g_00692DA4;
#else
extern u32 g_00692DA0[], g_00692DA4[];
#define g_00692DA0 (g_00692DA0[0])
#define g_00692DA4 (g_00692DA4[0])
#endif
#ifdef SW2E_PC
extern u16 g_00692DA8, g_00692DAA;
#else
extern u16 g_00692DA8[], g_00692DAA[];
#define g_00692DA8 (g_00692DA8[0])
#define g_00692DAA (g_00692DAA[0])
#endif
#ifdef SW2E_PC
extern u8 g_00692DAC, g_00692DAD, g_00692DAE, g_00692DAF, g_00692DB0;
#else
extern u8 g_00692DAC[], g_00692DAD[], g_00692DAE[], g_00692DAF[], g_00692DB0[];
#define g_00692DAC (g_00692DAC[0])
#define g_00692DAD (g_00692DAD[0])
#define g_00692DAE (g_00692DAE[0])
#define g_00692DAF (g_00692DAF[0])
#define g_00692DB0 (g_00692DB0[0])
#endif
extern u8 g_00692AC0[2][0x170], g_00692DC0[4][0x170];   /* portrait objects */
#ifdef SW2E_PC
extern u32 g_0068F6E0, g_0068F6F0, g_0068F730, g_0068F740;
#else
extern u32 g_0068F6E0[], g_0068F6F0[], g_0068F730[], g_0068F740[];
#define g_0068F6E0 (g_0068F6E0[0])
#define g_0068F6F0 (g_0068F6F0[0])
#define g_0068F730 (g_0068F730[0])
#define g_0068F740 (g_0068F740[0])
#endif
#ifdef SW2E_PC
extern u32 g_0068FA50, g_0068FA60, g_0068FAA0, g_0068FAB0;
#else
extern u32 g_0068FA50[], g_0068FA60[], g_0068FAA0[], g_0068FAB0[];
#define g_0068FA50 (g_0068FA50[0])
#define g_0068FA60 (g_0068FA60[0])
#define g_0068FAA0 (g_0068FAA0[0])
#define g_0068FAB0 (g_0068FAB0[0])
#endif
extern u8 g_0073DCA3[];
#ifdef SW2E_PC
extern float g_0073DC6C;
#else
extern float g_0073DC6C[];
#define g_0073DC6C (g_0073DC6C[0])
#endif
#ifdef SW2E_PC
extern int g_00693710;
#else
extern int g_00693710[];
#define g_00693710 (g_00693710[0])
#endif
#ifdef SW2E_PC
extern u64 g_0068F0F0, g_0068F100;     /* TEX0 values of texture sets */
#else
extern u64 g_0068F0F0[], g_0068F100[];
#define g_0068F0F0 (g_0068F0F0[0])
#define g_0068F100 (g_0068F100[0])
#endif
#ifdef SW2E_PC
extern u64 g_004053F0, g_004053F8;       /* the names' font pages */
#else
extern u64 g_004053F0[], g_004053F8[];
#define g_004053F0 (g_004053F0[0])
#define g_004053F8 (g_004053F8[0])
#endif
#ifdef SW2E_PC
extern u16 g_00405418, g_0040541A;
#else
extern u16 g_00405418[], g_0040541A[];
#define g_00405418 (g_00405418[0])
#define g_0040541A (g_0040541A[0])
#endif

void func_00120928(char *to, const char *from);

/* A moving rectangle: from, to (x, y, w, h; -1 kept), alpha from / to, frames and frame. */
typedef struct {
    short from[4];
    short to[4];
    u8 a0, a1;
    u8 frames, frame;
} Slide;

/* Coordinate `n` of slide `s` at time `t`. */
#define SLIDE_AT(n) (short)(int)(0.0f + (float)s->from[n] + k * (t * (float)(s->to[n] - s->from[n])))

/* 0x001AE550, 0x494 bytes, matching. Steps slide `s` (eased unless `linear`: 80% of the way in the first
 * 30% of the time), putting its rectangle (scaled by `k`) in `out` and its alpha in `alpha`.
 * Whether it has ended (then it rests at its end). */
int func_001AE550(float k, Slide *s, short *out, u8 *alpha, int linear)
{
    u8 i;
    u8 n;
    u8 fast;
    float t;
    float e;

    s->frame++;
    n = s->frames;
    i = s->frame;
    if (i >= n) {
        if (out != 0) {
            out[0] = s->to[0];
            out[1] = s->to[1];
            out[2] = s->to[2];
            out[3] = s->to[3];
        }
        s->from[0] = s->to[0];
        s->from[1] = s->to[1];
        s->from[2] = s->to[2];
        s->from[3] = s->to[3];
        s->a0 = s->a1;
        s->frame = 0;
        s->frames = 0;
        if (alpha != 0)
            *alpha = s->a1;
        return 1;
    }
    if (linear != 0) {
        t = n == 0 ? 0.0f : (float)i / (float)n;
    } else {
        if (n == 0) {
            t = 0.0f;
        } else {
            e = 0.3f * (float)n;
            fast = (u8)e;
            if (i < fast)
                t = 0.8f * (float)i / e;
            else
                t = 0.8f + 0.19999999f * ((float)i - e) / ((float)n - e);
        }
    }
    if (out != 0) {
        out[0] = SLIDE_AT(0);
        out[1] = SLIDE_AT(1);
        if (s->from[2] != -1 && s->to[2] != -1)
            out[2] = SLIDE_AT(2);
        else
            out[2] = -1;
        if (s->from[3] != -1 && s->to[3] != -1)
            out[3] = SLIDE_AT(3);
        else
            out[3] = -1;
    }
    if (alpha != 0)
        *alpha = (u8)(0.0f + (float)s->a0 + t * (float)(s->a1 - s->a0));
    return 0;
}

/* Window `w`'s size from its text and margins. */
#define FIT_WIDTH(w) (w)->w = (w)->pad[3] + ((w)->tw + (w)->pad[2])
#define FIT_HEIGHT(w) (w)->h = (w)->pad[1] + ((w)->th + (w)->pad[0])

/* 0x001AE9F0, 0x3B8 bytes, matching. Puts text `s` in window `k` (wrapped to its width with `wrap`),
 * sizing the window from the text and its margins when it has no size, and placing it centred
 * when it has no place; then the special windows' own layouts. */
void func_001AE9F0(int k, const char *s, int wrap)
{
    TextWindow *w;
    int fit;
    int h;

    fit = 0;
    w = &TWIN[k];
    if (w->w == -1) {
        fit = 1;
        w->w = 0x1AC;
    }
    w->b[3] = func_00147070((const unsigned char *)(s));
    if (wrap != 0) {
        (*g_0056CCC0) = 16.0f;
        g_0056CCC4 = 16.0f;
        func_00147160((const unsigned char *)(s), (unsigned char *)(w->text), w->w - w->pad[2] - w->pad[3], &w->tw, &w->th);
        (*g_0056CCC0) = 16.0f;
        g_0056CCC4 = 16.0f;
        if (fit != 0)
            FIT_WIDTH(w);
    } else {
        func_00120928(w->text, s);
        (*g_0056CCC0) = 16.0f;
        g_0056CCC4 = 16.0f;
        func_00146D80((const unsigned char *)(s), &w->tw, &w->th);
        (*g_0056CCC0) = 16.0f;
        g_0056CCC4 = 16.0f;
        if (fit != 0)
            FIT_WIDTH(w);
    }
    if (w->h == -1) {
        FIT_HEIGHT(w);
        if (k == 1) {
            w->h += 0x20;
        } else if (k == 2) {
            if ((*g_00693968) == 1)
                w->y = 0xCC - w->h;
            else
                w->y = 0x120 - w->h;
        }
    }
    if (w->x == -1)
        w->x = (0x200 - w->w) >> 1;
    if (w->y == -1)
        w->y = (0x180 - w->h) >> 1;
    if (k == 3)
        return;
    if (k == 2) {
        if (g_00693390[1] == 0) {
            w->pad[2] = (w->w - w->tw) >> 1;
            h = w->pad[1] + (w->th + w->pad[0]);
            if (w->h < h)
                w->h = h;
        } else if (g_00693390[1] == 1 || g_00693390[1] == 2) {
            w->pad[2] = (w->w - w->tw) >> 1;
        }
    } else if (k == 4) {
        if (g_0069338C == 0) {
            w->pad[2] = 0x10;
            w->pad[3] = 0xC;
            FIT_WIDTH(w);
            FIT_HEIGHT(w);
            w->x = 0x3E;
        } else {
            w->pad[2] = 0xC;
            w->pad[3] = 0x10;
            FIT_WIDTH(w);
            FIT_HEIGHT(w);
            w->x = 0x1C2 - w->w;
        }
    } else if (k == 1) {
        w->w = w->w > 0x1AC ? w->w : 0x1AC;
        w->x = (0x200 - w->w) >> 1;
    }
}

/* 0x001AEDB0, 0x30 bytes, matching. */
void func_001AEDB0(int k, int x, int y, int z)
{
    TWIN[k].x = x;
    TWIN[k].y = y;
    TWIN[k].z = z;
}

/* 0x001AEDE0, 0x28 bytes, matching. */
void func_001AEDE0(int k, int y)
{
    TWIN[k].y = y;
}

/* 0x001AEE10, 0x2C bytes, matching. */
void func_001AEE10(int k, int w, int h)
{
    TWIN[k].w = w;
    TWIN[k].h = h;
}

/* 0x001AEE40, 0x34 bytes, matching. */
void func_001AEE40(int k, u8 top, u8 bottom, u8 left, u8 right)
{
    TWIN[k].pad[0] = top;
    TWIN[k].pad[1] = bottom;
    TWIN[k].pad[2] = left;
    TWIN[k].pad[3] = right;
}

/* Window `k`'s default margins, size and place. */
static inline void window_defaults(TextWindow *w)
{
    w->pad[0] = 0xC;
    w->pad[1] = 0xC;
    w->pad[2] = 0x20;
    w->pad[3] = 0x20;
    w->w = -1;
    w->h = -1;
}

/* What lies just before the windows in the message block, as the original reaches it here. */
typedef struct {
    u8 before[0x3FA0];
    u16 name[4];            /* 0x00693380: the four-portrait window's */
    u16 face[2];            /* 0x00693388 */
    u8 mode;                /* 0x0069338C */
    u8 pad[3];
    u8 list[4];             /* 0x00693390: the list window's */
} WindowStates;
#define WIN_STATE ((WindowStates *)g_0068F3E0)

/* 0x001AEE80, 0x408 bytes, matching. Resets window `k` (and the special windows' portraits). */
void func_001AEE80(int k)
{
    TextWindow *w = &TWIN[k];

    window_defaults(w);
    w->tw = -1;
    w->th = -1;
    w->x = -1;
    w->y = -1;
    w->z = 0;
    w->text[0] = 0;
    w->state = 0;
    w->b[0] = 8;
    w->b[1] = 5;
    w->b[2] = 0;
    w->b[3] = 0;
    w->b[4] = 6;
    w->b[5] = 0;
    w->b[6] = 0;
    w->b[7] = 0;
    switch (k) {
    case 2:
        w->b[4] = 6;
        WIN_STATE->list[0] = 3;
        WIN_STATE->list[1] = 0;
        WIN_STATE->list[2] = 0x14;
        WIN_STATE->list[3] = 0;
        break;
    case 3:
        g_00692DA0 = 0;
        g_00692DA4 = 0;
        g_00692DA8 = 0x2F9;
        g_00692DAA = 0x2F9;
        g_00692DAC = 0xB1;
        if ((*g_00693968) == 1) {
            func_001A9450(g_00692AC0[0], 0x224, 0xA5, 0, 0x20, 0x24, 0x80, 0, 1);
            func_001A9450(g_00692AC0[1], 0x224, 0xA5, 0, 0x20, 0x24, 0x80, 0, 1);
        } else {
            func_001A9450(g_00692AC0[0], 0x224, 0x92, 0, 0x20, 0x24, 0x80, 0, 1);
            func_001A9450(g_00692AC0[1], 0x224, 0x92, 0, 0x20, 0x24, 0x80, 0, 1);
        }
        g_00692DAD = 8;
        g_00692DAE = 3;
        g_00692DAF = 0;
        g_00692DB0 = 3;
        break;
    case 4:
        w->b[4] = 6;
        WIN_STATE->name[0] = 0x2F9;
        WIN_STATE->name[1] = 0x2F9;
        g_00693384[0] = 0x2F9;
        g_00693386[0] = 0x2F9;
        g_00693388[0] = 0xB1;
        g_0069338A[0] = 0xB1;
        g_0069338C = 2;
        g_00693388[0] |= 0x8000;
        g_0069338A[0] |= 0x8000;
        if ((*g_00693968) == 1) {
            func_001A9450(g_00692DC0[0], 0xC, 0xA4, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001A9450(g_00692DC0[1], 0xC, 0xA4, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001A9450(g_00692DC0[2], 0x1C2, 0xA4, 0, 0x80, 0x32, 0x39, 1, 1);
            func_001A9450(g_00692DC0[3], 0x1C2, 0xA4, 0, 0x80, 0x32, 0x39, 1, 1);
        } else {
            func_001A9450(g_00692DC0[0], 0xC, 0xE6, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001A9450(g_00692DC0[1], 0xC, 0xE6, 0, 0x80, 0x32, 0x39, 0, 1);
            func_001A9450(g_00692DC0[2], 0x1C2, 0xE6, 0, 0x80, 0x32, 0x39, 1, 1);
            func_001A9450(g_00692DC0[3], 0x1C2, 0xE6, 0, 0x80, 0x32, 0x39, 1, 1);
        }
        break;
    }
}

/* 0x001AF290, 0x18C bytes, matching. Empties window `k` (windows 0 and 1 also lose their size and
 * place). */
static void func_001AF290(int k)
{
    TextWindow *w = &TWIN[k];

    w->state = 0;
    w->b[0] = 0;
    w->text[0] = 0;
    w->b[1] = 5;
    w->b[2] = 0;
    w->b[3] = 0;
    w->b[4] = 6;
    w->tw = -1;
    w->th = -1;
    w->b[7] = 0;
    switch (k) {
    case 0:
    case 1:
        window_defaults(w);
        w->x = -1;
        w->y = -1;
        w->z = 0;
        /* +0x300..+0x360 of both message blocks (64-bit stores) */
        *(u64 *)&g_0068F3E0[0][0x350] = 0;
        *(u64 *)&g_0068F3E0[0][0x360] = 0;
        *(u64 *)&g_0068F3E0[0][0x300] = 0;
        *(u64 *)&g_0068F3E0[0][0x310] = 0;
        {
            u8 *m = g_0068F3E0[1];
            *(u64 *)(m + 0x350) = 0;
            *(u64 *)(m + 0x360) = 0;
            *(u64 *)(m + 0x300) = 0;
            *(u64 *)(m + 0x310) = 0;
        }
        break;
    case 2:
        w->b[4] = 6;
        ((TextWindowBlock *)g_0068F3E0)->before[0x3FB0] = 0;   /* g_00693390[0..3] */
        ((TextWindowBlock *)g_0068F3E0)->before[0x3FB1] = 0;
        ((TextWindowBlock *)g_0068F3E0)->before[0x3FB2] = 0x14;
        ((TextWindowBlock *)g_0068F3E0)->before[0x3FB3] = 0;
        break;
    case 3:
        g_00692DA0 = 0;
        g_00692DA4 = 0;
        g_00692DA8 = 0x2F9;
        g_00692DAA = 0x2F9;
        g_00692DAC = 0;
        g_00692DAD = 8;
        g_00692DAE = 3;
        g_00692DAF = 0;
        g_00692DB0 = 3;
        break;
    case 4:
        w->b[4] = 6;
        break;
    }
}

/* 0x001AF420, 0xA8 bytes, matching. A window's packets: nine frame parts (texture 0x3EF4) and two arrows
 * (0x3F39, at +0x2D0 and +0x320). */
void func_001AF420(u8 *p)
{
    int k;
    u64 t = func_00106C90(g_0068F0F0, 0x3EF4);

    for (k = 0; k < 9; k++)
        func_001057F0(p + k * 0x50, t, 0);
    t = func_00106C90(g_0068F0F0, 0x3F39);
    func_001057F0(p + 800, t, 0);
    func_001057F0(p + 0x2D0, t, 0);
}

#define g_70000154 (*(int *)PS2_PTR(0x70000154))    /* (scratchpad) the vertical scale */

/* A gradient packet (blue-grey from top to bottom). */
static inline void gradient(u8 *p)
{
    func_001055E0(p);
    *(u64 *)(p + 0x18) = 0x3F80000080B0BAC1ULL;
    *(u64 *)(p + 0x28) = 0x3F80000080B0BAC1ULL;
    *(u64 *)(p + 0x38) = 0x3F800000806D7A81ULL;
    *(u64 *)(p + 0x48) = 0x3F800000806D7A81ULL;
    *(u64 *)(p + 0x20) = 0;
    *(u64 *)(p + 0x30) = 0;
    *(u64 *)(p + 0x40) = 0;
    *(u64 *)(p + 0x50) = 0;
}

/* A corner: `x` pixels, `y` lines (scaled to the 448-line screen), depth `z`. */
static inline u64 arrow_xyz(int x, int y, int z)
{
    return (u64)(long long)(x * 0x10 + 0x7000) | (u64)(long long)((y * 0x10 - 0xE00) / g_70000154 + 0x7FFF + 1) << 16
           | (u64)(long long)(0xFFFE - z) << 32;
}

/* A sprite packet's fixed part: grey, its texels, both corners at the screen's. */
#define PLAIN_SPRITE(p, tex, uv0, uv1)                                                              \
    func_001057F0(p, func_00106C90(g_0068F0F0, tex), 0);                                            \
    *(u64 *)((p) + 0x20) = 0x3F80000080808080ULL;                                                   \
    *(u64 *)((p) + 0x28) = uv0;                                                                     \
    *(u64 *)((p) + 0x38) = uv1;                                                                     \
    *(u64 *)((p) + 0x30) = arrow_xyz(0, 0, 0);                                                        \
    *(u64 *)((p) + 0x40) = arrow_xyz(0, 0, 0);

/* 0x001AF4D0, 0x3FC bytes, matching. The list window's packets: two gradients, two bar ends (0x3F21),
 * sixteen glyphs, a cursor (0x3F0F) and four marks (0x3EED). */
void func_001AF4D0(u8 *p)
{
    u64 t;
    u32 n;
    int j;
    u8 *q;
    int k;
    u8 *r;

    gradient(p);
    gradient(p + 0x60);
    PLAIN_SPRITE(p + 0xC0, 0x3F21, 0x9880808, 0xB080E88)
    PLAIN_SPRITE(p + 0x110, 0x3F21, 0x9880E88, 0xB080EF8)
    for (k = 0; k < 0x10; k++) {
        q = p + 0x160 + k * 0x50;
        n = g_00405418 * g_0040541A;
        if (g_004053F8 == (u64)-1)
            t = g_004053F0;
        else if (n != 0)
            t = g_004053F0;
        else
            t = g_004053F8;
        func_001057F0(q, t, 1);
        *(u64 *)(q + 0x20) = 0x3F80000080808080ULL;
        *(u64 *)(q + 0x30) = 0;
        *(u64 *)(q + 0x40) = 0;
    }
    PLAIN_SPRITE(p + 0x660, 0x3F0F, 0x7480808, 0x9880988)
    for (j = 0; j < 4; j++) {
        r = p + 0x6B0 + j * 0x50;
        func_001057F0(r, func_00106C90(g_0068F0F0, 0x3EED), 0);
        *(u64 *)(r + 0x20) = 0x3F80000080808080ULL;
        *(u64 *)(r + 0x30) = 0;
        *(u64 *)(r + 0x40) = 0;
    }
}

/* 0x001AF8D0, 0x194 bytes, matching. The portrait window's packets: three gradients with plates, two
 * frames (0x3EE5) and the two alpha settings around them. */
void func_001AF8D0(u8 *p)
{
    u64 t = func_00106C90(g_0068F100, 0x3F97);
    int k;

    for (k = 0; k < 3; k++) {
        func_001055E0(p + k * 0x60);
        func_001057F0(p + 0x120 + k * 0x50, t, 0);
        func_001057F0(p + 0x280 + k * 0x50, t, 0);
    }
    t = func_00106C90(g_0068F0F0, 0x3EE5);
    {
        u8 *q, *r;

        q = p + 0x210;
        func_001057F0(q, t, 0);
        *(u64 *)(q + 0x20) = 0x3F80000080808080ULL;
        *(u64 *)(q + 0x28) = 0x6080248;
        *(u64 *)(q + 0x38) = 0x7480C88;
        *(u64 *)(q + 0x30) = 0;
        *(u64 *)(q + 0x40) = 0;
        r = p + 0x370;
        func_001057F0(r, t, 0);
        *(u64 *)(r + 0x20) = 0x3F80000080808080ULL;
        *(u64 *)(r + 0x28) = 0x6080248;
        *(u64 *)(r + 0x38) = 0x7480C88;
        *(u64 *)(r + 0x30) = 0;
        *(u64 *)(r + 0x40) = 0;
        q = p + 0x260;
        func_001050B0(q);
        *(u64 *)(q + 0x10) = 0x48;
        *(u64 *)(q + 0x18) = 0x43;
        r = p + 0x3C0;
        func_001050B0(r);
        *(u64 *)(r + 0x10) = 0x8000000044ULL;
        *(u64 *)(r + 0x18) = 0x43;
    }
}

/* name_page() in the shape of the four-portrait window's code. */
static inline u64 name_page_b(void)
{
    int n = g_00405418 * g_0040541A;
    u64 pg = g_004053F8;

    if (pg == (u64)-1)
        return g_004053F0;
    if (n != 0)
        return g_004053F0;
    return pg;
}

/* 0x001AFA70, 0x1E0 bytes, matching. The four-portrait window's packets: header parts (0x3F3E), tabs
 * (0x3EF3) and two lines of sixteen glyphs. */
void func_001AFA70(u8 *p)
{
    int k;
    u64 tab = func_00106C90(g_0068F0F0, 0x3EF3);
    u64 bar = func_00106C90(g_0068F0F0, 0x3F3E);

    for (k = 0; k < 3; k++)
        func_001057F0(p + 0xB40 + k * 0x50, bar, 0);
    for (k = 0; k < 2; k++) {
        func_001057F0(p + k * 0x50, tab, 0);
        func_001057F0(p + 0xA0 + k * 0x50, tab, 0);
    }
    for (k = 0; k < 0x10; k++, p += 0x50) {
        u8 *q = p + 0x140;

        func_001057F0(q, name_page_b(), 1);
        *(u64 *)(q + 0x20) = 0x3F80000080808080ULL;
        *(u64 *)(q + 0x30) = 0;
        *(u64 *)(q + 0x40) = 0;
        q = p + 0x640;
        func_001057F0(q, name_page_b(), 1);
        *(u64 *)(q + 0x20) = 0x3F80000080808080ULL;
        *(u64 *)(q + 0x30) = 0;
        *(u64 *)(q + 0x40) = 0;
    }
}

void func_001AFC70(int k, u32 mode);

/* 0x001AFC50, 0x1C bytes, matching. Opens window `k`. */
void func_001AFC50(int k)
{
    func_001AFC70(k, 0);
}

/* The switches of a mini-map (bits from the lowest). */
typedef struct {
    u8 large : 1;
    u8 b1 : 1;
    u8 hidden : 1;
    u8 framed : 1;                       /* only its middle is drawn */
    u8 b4 : 4;
} MapBits;

/* A player's mini-map (0x290 bytes, the fields used here). */
typedef struct {
    u8 pad_0[0x240];
    float zoom;                          /* +0x240 */
    float step;                          /* +0x244, pixels per unit */
    float pad_248[2];
    float x, y;                          /* +0x250, on screen */
    float cx, cz;                        /* +0x258, its middle on the map */
    u8 pad_260[0x23];
    MapBits flags;                       /* +0x283 */
    u8 pad_284[0xC];
} MiniMap;
#define MAPS ((MiniMap *)g_0073DA20)
extern u8 g_0073DA20[];

/* The extra record of window `k` (2: 0x00693390, 3 / 4: the portrait objects); none for the
 * others. */
static inline u8 *win_extra(int k)
{
    u8 *p = 0;

    switch (k) {
    case 3:
        p = g_00692AC0[0];
        break;
    case 2:
        p = g_00693390;
        break;
    case 4:
        p = g_00692DC0[0];
        break;
    }
    return p;
}

/* The larger of `x` and `lo` (the operands in the original's order). */
#ifndef SW2E_PC
static inline float f_at_least(float x, float lo)
{
    float r;

    asm {
        max.s r, lo, x
    }
    return r;
}
#else
#define f_at_least(x, lo) f_max(lo, x)
#endif

/* Where window 3 goes under player `p`'s mini-map (both windows on one side of the screen). */
static inline void under_map(int p, int *x, int *y)
{
    MiniMap *m = &MAPS[p];

    if (y != 0) {
        if (((MapBits *)&g_0073DCA3[p * 0x290])->framed)
            *y = 0xAC;
        else
            *y = (int)(52.0f + f_at_least(m->pad_248[1], 100.0f));
    }
}

/* 0x001AFC70, 0x1A4 bytes, matching. Opens window `k` in mode `mode` (window 3 also starts its sound and
 * its height from the player's record). */
void func_001AFC70(int k, u32 mode)
{
    TextWindow *w = &TWIN[k];

    switch (k) {
    case 0:
    case 1:
        w->b[2] = 1;
        break;
    case 2:
        if (win_extra(k)[1] == 0)
            w->b[2] = 10;
        else
            w->b[2] = 0x14;
        break;
    case 3:
        func_0023AD10(0xC, 0, 0, 0x3FFF, 0x1000);
        w->b[2] = 0;
        if (((TextWindowBlock *)g_0068F3E0)->before[0x4588] != 1)
            under_map(0, 0, &w->y);
        break;
    case 4:
        w->b[2] = 10;
        break;
    }
    w->state = 1;
    w->b[7] = mode;
}

/* 0x001AFE20, 0x94 bytes, matching. Closes window `k`. */
void func_001AFE20(int k)
{
    TextWindow *w = &TWIN[k];

    switch (k) {   /* b[2]: windows 2-4's own modes are this byte too */
    case 0:
    case 1:
        w->b[2] = 1;
        break;
    case 2:
        w->b[2] = 10;
        break;
    case 3:
        w->b[2] = 0;
        break;
    case 4:
        w->b[2] = 5;
        break;
    }
    w->state = 8;
}

/* A 480-line y as one of the 448 drawn. */
static inline int scale_y(int y)
{
    return y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
}

#ifdef SW2E_PC
extern u8 g_00693957;
#else
extern u8 g_00693957[];
#define g_00693957 (g_00693957[0])
#endif
extern u8 g_00500700[][0x88];            /* the pads (+0x4C pressed, +0x4E held, +0x64/+0x65 ready) */
extern int g_0045D1C8;                   /* (small data) 1: half-line drawing */
#ifdef SW2E_PC
extern int g_0056CCBC;                   /* (font state) the depth */
#else
extern int g_0056CCBC[];
#define g_0056CCBC (g_0056CCBC[0])
#endif

/* 0x001AFEC0, 0xF0 bytes, matching. Shows window `k` again (state 2). */
void func_001AFEC0(int k)
{
    TextWindow *w = &TWIN[k];

    switch (k) {   /* b[2]: windows 2-4's own modes are this byte too */
    case 0:
    case 1:
        w->b[2] = w->b[3];
        break;
    case 2:
        if (win_extra(k)[1] == 0)
            w->b[2] = 10;
        else
            w->b[2] = 0x14;
        break;
    case 3:
        w->b[2] = 10;
        break;
    case 4:
        w->b[2] = w->b[3];
        break;
    }
    w->state = 2;
}

/* 0x001AFFB0, 0x98 bytes, matching. Starts closing window `k` (state 7). */
void func_001AFFB0(int k)
{
    TextWindow *w = &TWIN[k];

    switch (k) {   /* b[2]: windows 2-4's own modes are this byte too */
    case 0:
    case 1:
        w->b[2] = 1;
        break;
    case 2:
        w->b[2] = 5;
        break;
    case 3:
        w->b[2] = 5;
        break;
    case 4:
        w->b[2] = 5;
        break;
    }
    w->state = 7;
}

/* Pad `p`'s word at `off` when it is ready (else 0). */
static inline u32 pad_word(int p, int off)
{
    u8 *d = g_00500700[p];
    int ready = (d[0x64] & 1) ? (d[0x65] & 1) == 1 : 0;

    return ready ? *(u16 *)(d + off) : 0;
}

typedef struct {
    u8 unknown_00[0x4C];
    unsigned short press;    /* +0x4C */
    unsigned short held;     /* +0x4E */
    u8 unknown_50[0x14];
    u8 ready, connected;     /* +0x64 */
    u8 unknown_66[0x22];
} TwPad;
extern TwPad g_00500700_tw[];

/* Whether pad `p` can be read; its held (repeated) and newly pressed buttons. */
static inline int pad_ready(int p)
{
    TwPad *pad = &g_00500700_tw[p];

    return (pad->ready & 1) ? (pad->connected & 1) == 1 : 0;
}

static inline int pad_held(int p)
{
    return pad_ready(p) ? g_00500700_tw[p].held : 0;
}

static inline int pad_press(int p)
{
    return pad_ready(p) ? g_00500700_tw[p].press : 0;
}

#pragma push
#pragma opt_propagation off
/* 0x001B0050, 0x2C0 bytes, matching. Window `w`'s answer from its pad (+0x127): yes / no windows (`k` 1)
 * move between states 5 and 6 with left / right (or up / down) and answer 4 (yes) or 5 (no) with
 * a confirm, plain ones (`k` 0) 1 or 2. 0 while waiting or when input is off (+0x125). */
int func_001B0050(TextWindow *w, int k)
{
    u16 held = (u16)pad_held(w->b[7]);
    u16 press = (u16)pad_press(w->b[7]);
    int r;

    if (w->b[5] != 0)
        return 0;
    r = 0;
    if (k == 1) {
        if (press & 0x40) {
            if (w->state == 6) {
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                r = 5;
            } else {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                r = 4;
            }
            w->state = 7;
            w->b[2] = 1;
        } else if (press & 0x10) {
            if (w->state == 5)
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            r = 3;
            w->state = 6;
        } else if (held & 0x2000) {
            if (w->state == 5)
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            r = 3;
            w->state = 6;
        } else if (held & 0x8000) {
            if (w->state == 6)
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            r = 3;
            w->state = 5;
        }
    } else if (k == 0) {
        if (press & 0x40) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            r = 1;
            w->state = 7;
            w->b[2] = 1;
        } else if (press & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            r = 2;
            w->state = 7;
            w->b[2] = 1;
        }
    }
    return r;
}
#pragma pop

/* 0x001B0310, 0x3A0 bytes, matching. Each frame: steps the five windows' states (1 opening, 2 shown,
 * 3 idle, 4 waiting, 6 asking, 7 closing, 8 closed) with their timers (+0x122), and their answers
 * (+0x120: 6 / 7 while the opening or closing runs). */
void func_001B0310(void)
{
    int k;

    for (k = 0; k < 5; k++) {
        TextWindow *w = &TWIN[k];
        int press = (u16)pad_word(w->b[7], 0x4C);
        u8 s;

        w->b[0] = 0;
        s = w->state;
        if (s == 0)
            continue;
        if (s & 0x80)
            continue;
        {
            u8 d = w->b[2] > 1 ? 1 : w->b[2];
            w->b[2] -= d;
        }
        if (w->b[2] > 0) {
            if (w->b[6] == 1 || ((u32)k < 2 && press != 0)) {
                w->b[2] = 0;
            } else {
                s = w->state;
                if (s == 8 || s == 1)
                    w->b[0] = 6;
                else if (s == 7 || s == 2)
                    w->b[0] = 7;
                continue;
            }
        }
        s = w->state;
        if (s == 1) {
            if ((u32)k < 2) {
                w->state = 2;
                w->b[2] = 1;
            } else {
                w->state = 3;
            }
        } else if (s == 2) {
            if (k == 1) {
                w->state = 6;
            } else {
                w->state = 4;
                if (k == 2)
                    if (g_00693390[3] > 0)
                        w->b[2] = 0xFA;
                    else
                        w->b[2] = 0x96;
                else if (k == 3)
                    w->b[2] = 0x96;
                else if (k == 4)
                    w->b[2] = 100;
            }
        } else if (s == 4) {
            if (k == 2) {
                if (g_00693390[1] == 1) {
                    if (func_0023A410() == 0) {
                        w->state = 7;
                        w->b[2] = 5;
                    }
                } else {
                    w->state = 7;
                    w->b[2] = 5;
                }
            } else if (k == 3) {
                w->state = 7;
                w->b[2] = 5;
            } else if (k == 4) {
                if (func_0023A410() == 0) {
                    w->state = 7;
                    w->b[2] = 5;
                }
            }
        } else if (s == 7) {
            if ((u32)k < 2) {
                w->state = 8;
                w->b[2] = 1;
            } else if (k == 4) {
                w->state = 8;
                w->b[2] = 5;
            } else {
                w->state = 3;
            }
        } else if (s == 8) {
            func_001AF290(k);
            if (k == 2)
                w->h = -1;      /* +0x10: the height comes from the text again */
        }
        if ((u32)k < 2 && (u32)(w->state - 4) < 3)
            w->b[0] = (u8)func_001B0050(w, k);
    }
}

/* The font state (0x0056CCA0) as the glyph drawers see it. */
typedef struct {
    u32 draw, colour[4], more[2];
    int depth;              /* +0x1C */
} FontState;
extern FontState g_0056CCA0_state;

/* A font: two texture pages (the second one -1 when unused), the wide glyphs' texels, the cell. */
typedef struct {
    u64 tex0[2];
    SW2E_PFIELD(u16 *) uv;  /* +0x10 */
    u32 more[3];
    u16 cell_w, cell_h;     /* +0x20 */
    u16 tex_w, tex_h;
    u16 cols, rows;         /* +0x28 */
} GlyphFont;

/* A glyph to draw (Glyph of text_draw.c). */
typedef struct {
    u32 arg;                /* the caller's argument: a PS2 address */
    GlyphFont *font;
    u32 glyph;              /* +8 the cell (bit 31: from the font's table) */
    int x, y;
    u32 w, h;
    int layer;              /* +0x1C */
    u8 c[4];                /* +0x20 its colour */
    u8 corners[12];
    u32 drawn;              /* +0x30 the glyph's number */
} Glyph;

/* A 480-line y as one of the 448 drawn. */
#define SCALE_Y(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
/* A screen point in half lines (y scaled first) at the font's depth. */
#define XYZ_HALF(x, y)                                                                              \
    ((long long)(0xFFFE - fs->depth) << 32 | ((long long)(int)((x) * 0x10 + 0x7000)                     \
     | (long long)(SCALE_Y(y) * 8 + 0x7900) << 16))
/* The glyph's colour, with Q = 1. */
#define GLYPH_RGBA(g)                                                                               \
    ((u64)(g)->c[0] | (u64)(g)->c[1] << 8 | (u64)(g)->c[2] << 16 | (u64)(g)->c[3] << 24 | 0x3F80000000000000ULL)

/* The texels (u, v) of glyph `c` of font `f`. */
#define GLYPH_CELL                                                                                  \
    if (c & 0x80000000) {                                                                           \
        u = SW2E_PGET(u16 *, f->uv)[(c & 0x7FFFFFFF) * 2];                                          \
        v = SW2E_PGET(u16 *, f->uv)[(c & 0x7FFFFFFF) * 2 + 1];                                      \
    } else if (f->tex0[1] == (u64)-1) {                                                             \
        u = f->cell_w * (c % f->cols);                                                              \
        v = f->cell_h * (c / f->cols);                                                              \
    } else {                                                                                        \
        u32 k = c % (f->cols * f->rows);                                                            \
                                                                                                    \
        u = f->cell_w * (k % f->cols);                                                              \
        v = f->cell_h * (k / f->cols);                                                              \
    }

/* The strip packet with glyph `g`'s colours and texels in `p`. */
#define GLYPH_STRIP                                                                                 \
    GLYPH_CELL                                                                                      \
    p = func_00105B40(glyph_page(f, c), 0);                                                         \
    *(u64 *)(p + 0x20) = GLYPH_RGBA(g);                                                             \
    *(u64 *)(p + 0x38) = GLYPH_RGBA(g);                                                             \
    *(u64 *)(p + 0x50) = GLYPH_RGBA(g);                                                             \
    *(u64 *)(p + 0x68) = GLYPH_RGBA(g);                                                             \
    *(u64 *)(p + 0x28) = (u64)(u << 4 | 8) | (u64)(v << 4 | 8) << 16;                               \
    *(u64 *)(p + 0x40) = (u64)((g->font->cell_w - 1 + u) << 4 | 8) | (u64)(v << 4 | 8) << 16;       \
    *(u64 *)(p + 0x58) = (u64)(u << 4 | 8) | (u64)((g->font->cell_h - 1 + v) << 4 | 8) << 16;       \
    *(u64 *)(p + 0x70) = (u64)((g->font->cell_w - 1 + u) << 4 | 8)                                  \
                         | (u64)((g->font->cell_h - 1 + v) << 4 | 8) << 16;

/* The texture page of glyph `c`. */
static inline u64 glyph_page(GlyphFont *f, u32 c)
{
    u32 n = f->cols * f->rows;

    if (c & 0x80000000) {
        if ((c & 0x7FFFFFFF) <= 400)
            return f->tex0[0];
    } else if (f->tex0[1] == (u64)-1) {
        return f->tex0[0];
    } else if (c < n) {
        return f->tex0[0];
    }
    return f->tex0[1];
}

/* A screen point at the font's depth, its line `l` drawn in half lines (K 8, 0x7900) or full ones. */
#define XYZ_LINE(x, l, k, off)                                                                      \
    ((long long)(0xFFFE - fs->depth) << 32 | ((long long)(int)((x) * 0x10 + 0x7000)                \
     | (long long)((l) * (k) + (off)) << 16))

/* Draws glyph `g`, its lines given by LINE() (scaled to 448 or not). */
#define DRAW_GLYPH(LINE)                                                                            \
    fs = &g_0056CCA0_state;                                                                         \
    c = g->glyph;                                                                                   \
    f = g->font;                                                                                    \
    GLYPH_CELL                                                                                      \
    p = func_00105860(glyph_page(f, c), 0);                                                         \
    *(u64 *)(p + 0x20) = GLYPH_RGBA(g);                                                             \
    *(u64 *)(p + 0x28) = (long long)(int)(u << 4 | 8) | (long long)(int)(v << 4 | 8) << 16;         \
    *(u64 *)(p + 0x38) = (long long)(int)((g->font->cell_w + u) << 4 | 8)                           \
                         | (long long)(int)((g->font->cell_h + v) << 4 | 8) << 16;                  \
    q = p;                                                                                          \
    x = g->x;                                                                                       \
    y = g->y;                                                                                       \
    if (g_0045D1C8 == 1) {                                                                          \
        *(u64 *)(q + 0x30) = XYZ_LINE(x, LINE(y), 8, 0x7900);                                       \
        *(u64 *)(q + 0x40) = XYZ_LINE(g->w + x, LINE((int)(g->h + y)), 8, 0x7900);                  \
    } else {                                                                                        \
        *(u64 *)(q + 0x30) = XYZ_LINE(x, LINE(y), 0x10, 0x7200);                                    \
        *(u64 *)(q + 0x40) = XYZ_LINE(g->w + x, LINE((int)(g->h + y)), 0x10, 0x7200);               \
    }                                                                                               \
    func_00105900(q, g->layer);

/* 0x001B06B0, 0x494 bytes, matching. Draws glyph `g` (its y scaled to 448 lines). */
void func_001B06B0(Glyph *g)
{
    FontState *fs;
    GlyphFont *f;
    u32 c;
    u32 u;
    u32 v;
    u8 *p;
    u8 *q;
    int x;
    int y;

    DRAW_GLYPH(SCALE_Y)
}

#define LINE_AS_IS(y) (y)

/* 0x001B0B50, 0x364 bytes, matching. Draws glyph `g` (its y as given). */
void func_001B0B50(Glyph *g)
{
    FontState *fs;
    GlyphFont *f;
    u32 c;
    u32 u;
    u32 v;
    u8 *p;
    u8 *q;
    int x;
    int y;

    DRAW_GLYPH(LINE_AS_IS)
}

/* A screen point (on 480 lines). */
typedef struct {
    float x, y, z, w;
} WinPoint;

/* The GS point of `at` (448 half lines / 448 full lines). */
#define WIN_XYZ_OF(at, offset)                                          \
    int i[4];                                                           \
    WinPoint v;                                                         \
                                                                        \
    v4_copy(&v, &at);                                                   \
    v.x += 1792.0f;                                                     \
    v.y += offset;                                                      \
    v.z = 65534.0f - v.z;                                               \
    v4_ftoi4(i, &v);                                                    \
    i[2] >>= 4;                                                         \
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;

static inline u64 win_xyz_half(const WinPoint *at)
{
    WIN_XYZ_OF((*at), 1936.0f)
}

static inline u64 win_xyz_full(const WinPoint *at)
{
    WIN_XYZ_OF((*at), 1824.0f)
}

/* A line of 480 among the 448 drawn. */
static inline float to_448(float y)
{
    return 1.1666666f * y;
}

/* The GS point of `at`, in half lines (with 1:1 drawing) or full ones. */
static inline u64 win_xyz(const WinPoint *at)
{
    WinPoint p;

    v4_copy(&p, at);
    if (g_0045D1C8 == 1) {
        p.y = 0.5f * to_448(p.y);
        return win_xyz_half(&p);
    }
    p.y = to_448(p.y);
    return win_xyz_full(&p);
}

/* The screen point (x, y) at depth `z`. */
static inline void win_place(WinPoint *o, int z, int y, int x)
{
    o->x = (float)x;
    o->y = (float)y;
    o->z = (float)z;
    o->w = 0.0f;
}

/* The four corners of glyph `g`, `pos` its top left and `high` its height, into packet `p`. */
#define WIN_CORNERS(high)                                               \
    *(u64 *)(p + 0x30) = win_xyz(&pos);                                 \
    pos.x += (float)g->w;                                               \
    *(u64 *)(p + 0x48) = win_xyz(&pos);                                 \
    pos.x -= (float)g->w;                                               \
    pos.y = high;                                                       \
    *(u64 *)(p + 0x60) = win_xyz(&pos);                                 \
    pos.x += (float)g->w;                                               \
    *(u64 *)(p + 0x78) = win_xyz(&pos);

/* 0x001B0EC0, 0x16D8 bytes, matching. Draws glyph `g` of a window (`g->arg` points at the window's number)
 * as a four-corner strip: whole while it is shown (states 2, 4-6), squeezed towards its middle
 * line by the window's timer (+0x122) while it closes (state 7). */
void func_001B0EC0(Glyph *g)
{
    WinPoint pos;
    FontState *fs = &g_0056CCA0_state;
    TextWindow *w = &TWIN[*(int *)PS2_PTR(g->arg)];
    u32 c = g->glyph;
    GlyphFont *f = g->font;
    u32 u, v;
    u8 *p;

    GLYPH_STRIP
    if (w->state == 2) {
        win_place(&pos, fs->depth, g->y, g->x);
        WIN_CORNERS(pos.y + (float)g->h)
    } else if (w->state == 7) {
        float t = (float)w->b[2];

        int x = g->x;
        float h = (float)g->h;

        pos.x = (float)x;
        pos.y = (float)(g->y + (int)(h * (1.0f - t)));
        pos.z = (float)fs->depth;
        pos.w = 0.0f;
        WIN_CORNERS(0.0f + pos.y + (float)g->h * t)
    } else if ((u32)(w->state - 4) <= 2) {
        win_place(&pos, fs->depth, g->y, g->x);
        WIN_CORNERS(pos.y + (float)g->h)
    } else {
        return;
    }
    func_00105BE0(p, g->layer);
}

#define g_70000150 (*(int *)PS2_PTR(0x70000150))    /* (scratchpad) the frame's buffer (0 / 1) */

#ifdef SW2E_PC
extern ps2ptr g_0056CCA0_a;     /* (font state) the glyph drawer */
#define g_0056CCA0 ((void (*)(Glyph *g))PS2_FUNC(g_0056CCA0_a))
#define g_0056CCA0_SET(f) (g_0056CCA0_a = PS2_CODE(f))
#else
extern void (*g_0056CCA0[])(Glyph *g);
#define g_0056CCA0 (g_0056CCA0[0])
#define g_0056CCA0_a (*(ps2ptr *)&g_0056CCA0)
#define g_0056CCA0_SET(f) (g_0056CCA0 = (f))
#endif
#ifdef SW2E_PC
extern u32 g_0056CCA4, g_0056CCA8, g_0056CCAC, g_0056CCB0, g_0056CCB8;   /* colours, layer */
#else
extern u32 g_0056CCA4[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[], g_0056CCB8[];
#define g_0056CCA4 (g_0056CCA4[0])
#define g_0056CCA8 (g_0056CCA8[0])
#define g_0056CCAC (g_0056CCAC[0])
#define g_0056CCB0 (g_0056CCB0[0])
#define g_0056CCB8 (g_0056CCB8[0])
#endif
extern u8 g_0068F3E0[2][0x370];

/* Window `k`'s own data (2: its mode bytes, 3 / 4: its portrait objects), else 0 (inlined). */
static inline u8 *window_data(int k)
{
    u8 *p = 0;

    switch (k) {
    case 3:
        p = g_00692AC0[0];
        break;
    case 2:
        p = g_00693390;
        break;
    case 4:
        p = g_00692DC0[0];
        break;
    }
    return p;
}

/* The windows' packets, two frames each. */
typedef struct {
    u8 plain[2][0x370];
    u8 half[2][0x7F0];
    u8 list[2][0x3E0];
    u8 four[2][0xC30];
} WindowPackets;
#define PACKETS ((WindowPackets *)g_0068F3E0)
/* p = this frame's packets of window `k` (as a macro where the original has it so). */
#define FRAME_PACKETS(p, k)                                             \
    p = 0;                                                              \
    switch (k) {                                                        \
    case 0:                                                             \
    case 1:                                                             \
        p = PACKETS->plain[g_70000150];                                 \
        break;                                                          \
    case 3:                                                             \
        p = PACKETS->half[g_70000150];                                  \
        break;                                                          \
    case 2:                                                             \
        p = PACKETS->list[g_70000150];                                  \
        break;                                                          \
    case 4:                                                             \
        p = PACKETS->four[g_70000150];                                  \
        break;                                                          \
    }

/* This frame's packets of window `k`. */
static inline u8 *frame_packets(int k)
{
    u8 *p = 0;

    switch (k) {
    case 0:
    case 1:
        p = PACKETS->plain[g_70000150];
        break;
    case 3:
        p = PACKETS->half[g_70000150];
        break;
    case 2:
        p = PACKETS->list[g_70000150];
        break;
    case 4:
        p = PACKETS->four[g_70000150];
        break;
    }
    return p;
}

/* Draws window `w`'s text with glyph drawer `draw` (states 2, 7 and 4). */
static inline void window_text(TextWindow *w, void (*draw)(Glyph *g))
{
    if (w->state == 2 || w->state == 7 || w->state == 4) {
        u32 layer, c0;

        g_0056CCA0_SET(draw);
        layer = g_0056CCB8;
        g_0056CCB8 = 5;
        c0 = g_0056CCA4;
        g_0056CCB0 = g_0056CCAC = g_0056CCA8 = g_0056CCA4 = w->b[4];
        DRAW_TEXT(w->text, w->x + w->pad[2], w->y + w->pad[0], w->b[1], w);
        g_0056CCA4 = c0;
        g_0056CCA8 = c0;
        g_0056CCAC = c0;
        g_0056CCB0 = c0;
        g_0056CCB8 = layer;
    }
}

/* The two arrows of a yes / no window (packets +0x320 and +0x2D0), textures `t0` and `t1`. */
#define ARROWS(t0, t1)                                                                              \
    *(u64 *)(p + 0x338) = func_00106C90(g_0068F0F0, t0);                                            \
    q = p + 0x320;                                                                                  \
    *(u64 *)(p + 0x340) = 0x3F80000080808080ULL;                                                    \
    *(u64 *)(p + 0x348) = 0x81B48;                                                                  \
    *(u64 *)(p + 0x358) = 0x1B81FC8;                                                                \
    half = ww / 2;                                                                                  \
    *(u64 *)(q + 0x30) = arrow_xyz(w->x + half - 0x4C, scale_y(w->y + hh - 0x28), w->z);            \
    *(u64 *)(q + 0x40) = arrow_xyz(w->x + half - 4, scale_y(w->y + hh - 0x28) + 0x20, w->z);        \
    *(u64 *)(p + 0x2E8) = func_00106C90(g_0068F0F0, t1);                                            \
    q = p + 0x2D0;                                                                                  \
    *(u64 *)(p + 0x2F0) = 0x3F80000080808080ULL;                                                    \
    *(u64 *)(p + 0x2F8) = 0x1C81B48;                                                                \
    *(u64 *)(p + 0x308) = 0x3781FC8;                                                                \
    *(u64 *)(q + 0x30) = arrow_xyz(w->x + half + 4, scale_y(w->y + hh - 0x28), w->z);               \
    *(u64 *)(q + 0x40) = arrow_xyz(w->x + half + 0x4C, scale_y(w->y + hh - 0x28) + 0x20, w->z);

/* 0x001B25A0, 0xAC4 bytes, matching. Draws window `w` (number `k`) with this frame's packets: its frame
 * (growing while it opens, shrinking when closed, at least 32 x 16, centred), its text through
 * the window glyph drawer, and for questions the yes / no arrows (the chosen one lit). */
void func_001B25A0(TextWindow *w, int k)
{
    u8 *p = frame_packets(k), *q;
    int ww, hh, half;

    if (w->state == 1) {
        ww = w->w * (1 - w->b[2]);
        hh = w->h * (1 - w->b[2]);
        if (w->b[6] == 1) {
            ww = w->w;
            hh = w->h;
        }
    } else if (w->state == 8) {
        ww = w->w * w->b[2];
        hh = w->h * w->b[2];
    } else {
        ww = w->w;
        hh = w->h;
    }
    if (ww < 0x20)
        ww = 0x20;
    if (hh < 0x10)
        hh = 0x10;
    func_001A3D20(p, w->x + (w->w - ww) / 2, w->y + (w->h - hh) / 2, w->z, ww, hh, 0x80);
    func_00104F60(p, 0x370, w->b[1]);
    if (w->state == 2 || w->state == 4 || w->state == 5 || w->state == 6 || w->state == 7) {
        u32 layer, c0;

        g_0056CCA0_SET(func_001B0EC0);
        layer = g_0056CCB8;
        g_0056CCB8 = 5;
        c0 = g_0056CCA4;
        g_0056CCB0 = g_0056CCAC = g_0056CCA8 = g_0056CCA4 = w->b[4];
        if (k == 1) {
            DRAW_TEXT(w->text, w->x + w->pad[2], w->y + w->pad[0], w->b[1], &k);
            if (w->state == 5) {
                ARROWS(0x3F3A, 0x3F39)
            } else if (w->state == 6) {
                ARROWS(0x3F39, 0x3F3A)
            }
        } else {
            DRAW_TEXT(w->text, w->x + w->pad[2], w->y + w->pad[0], w->b[1], &k);
        }
        g_0056CCA4 = c0;
        g_0056CCA8 = c0;
        g_0056CCAC = c0;
        g_0056CCB0 = c0;
        g_0056CCB8 = layer;
    }
}

/* 0x001B3070, 0xA1C bytes, matching. Draws glyph `g` of the list window (`g->arg` points at the window):
 * its top edge slides in from the right while the window opens (state 2, by its timer / 10), the
 * glyph slides out to the left while it closes (state 7, timer / 5), still when waiting
 * (state 4); nothing otherwise. */
void func_001B3070(Glyph *g)
{
    FontState *fs;
    TextWindow *w;
    GlyphFont *f;
    u32 c;
    u32 u;
    u32 v;
    u8 *p;
    u8 *q;
    float t;
    fs = &g_0056CCA0_state;
    c = g->glyph;
    w = (TextWindow *)PS2_PTR(g->arg);
    f = g->font;
    GLYPH_STRIP
    q = p;
    if (w->state == 2) {
        int x, y, x1;

        t = (float)w->b[2] / 10.0f;
        y = g->y;
        x = g->x;
        x1 = x + (int)(640.0f * t);

        *(u64 *)(q + 0x30) = XYZ_HALF(x1, y);
        *(u64 *)(q + 0x48) = XYZ_HALF(x1 + g->w, y);
        *(u64 *)(q + 0x60) = XYZ_HALF(x, (int)(y + g->h));
        *(u64 *)(q + 0x78) = XYZ_HALF(x + g->w, (int)(y + g->h));
    } else if (w->state == 7) {
        int x;
        int y;
        int x1;
        int y1;
        int lim;
        int left;
        u32 h;
        t = 1.0f - (float)w->b[2] / 5.0f;
        x = g->x;
        left = x - (int)(640.0f * t);
        lim = -(int)g->w;
        x1 = left < lim ? lim : left;
        h = g->h;
        y = g->y;
        y1 = y + h;
        y += (int)((float)h * t);
        *(u64 *)(q + 0x30) = XYZ_HALF(x1, y);
        *(u64 *)(q + 0x48) = XYZ_HALF(x1 + g->w, y);
        *(u64 *)(q + 0x60) = XYZ_HALF(x, y1);
        *(u64 *)(q + 0x78) = XYZ_HALF(x + g->w, y1);
    } else if (w->state == 4) {
        int x, y;

        y = g->y;
        x = g->x;
        *(u64 *)(q + 0x30) = XYZ_HALF(x, y);
        *(u64 *)(q + 0x48) = XYZ_HALF(x + g->w, y);
        *(u64 *)(q + 0x60) = XYZ_HALF(x, (int)(y + g->h));
        *(u64 *)(q + 0x78) = XYZ_HALF(x + g->w, (int)(y + g->h));
    } else {
        return;
    }
    func_00105BE0(q, g->layer);
}

#define GLYPH_RGB(g) ((u64)(g)->c[0] | (u64)(g)->c[1] << 8 | (u64)(g)->c[2] << 16)
/* Glyph `g`'s sprite growing to w2 x h2 around its place (as in the original, the vertical offset uses the width), with alpha `a`. */
#define ZOOM_GLYPH(a)                                                                               \
    *(u64 *)(q + 0x20) = GLYPH_RGB(g) | (long long)(int)(a) << 24 | 0x3F80000000000000ULL;          \
    *(u64 *)(q + 0x30) = XYZ_HALF(x - (w2 - (int)g->w) / 2, y - (h2 - (int)g->w) / 2);              \
    *(u64 *)(q + 0x40) = (long long)(0xFFFE - fs->depth) << 32                                      \
                         | ((long long)((w2 + (x - (w2 - (int)g->w) / 2)) * 0x10 + 0x7000)          \
                            | (long long)((SCALE_Y(h2) + SCALE_Y(y - (h2 - (int)g->w) / 2)) * 8 + 0x7900) << 16);

/* 0x001B3A90, 0x9C4 bytes, matching. Draws glyph `g` of the portrait windows (`g->arg` points at the
 * window): it shrinks into place and fades in while the window opens (timer / 20), grows and
 * fades out while it closes (timer / 10), half transparent when waiting. */
void func_001B3A90(Glyph *g)
{
    FontState *fs;
    TextWindow *w;
    GlyphFont *f;
    u32 c;
    u32 u;
    u32 v;
    u8 *p;
    u8 *q;
    int x;
    int y;
    int w2;
    int h2;
    float t;
    int a;

    fs = &g_0056CCA0_state;
    c = g->glyph;
    w = (TextWindow *)PS2_PTR(g->arg);
    f = g->font;
    GLYPH_CELL
    p = func_00105860(glyph_page(f, c), 0);
    *(u64 *)(p + 0x28) = (u64)(u << 4 | 8) | (u64)(v << 4 | 8) << 16;
    *(u64 *)(p + 0x38) = (u64)((g->font->cell_w + u) << 4 | 8) | (u64)((g->font->cell_h + v) << 4 | 8) << 16;
    q = p;
    x = g->x;
    y = g->y;
    if (w->state == 2) {
        t = (float)w->b[2] / 20.0f;
        w2 = g->w + (int)(t * ((float)g->w * t));
        h2 = g->h + (int)((float)g->h * t);
        a = (int)(128.0f * (1.0f - t));
        ZOOM_GLYPH(a)
    } else if (w->state == 7) {
        t = (float)w->b[2] / 10.0f;
        w2 = g->w + (int)((float)g->w * (1.0f - t * t));
        h2 = (int)((float)g->h * t);
        a = (int)(128.0f * t);
        ZOOM_GLYPH(a)
    } else if (w->state == 4) {
        *(u64 *)(q + 0x20) = GLYPH_RGB(g) | 0x3F80000080000000ULL;
        *(u64 *)(q + 0x30) = XYZ_HALF(x, y);
        *(u64 *)(q + 0x40) = (long long)(0xFFFE - fs->depth) << 32
                             | ((long long)(int)((g->w + x) * 0x10 + 0x7000)
                                | (long long)((SCALE_Y((int)g->h) + SCALE_Y(y)) * 8 + 0x7900) << 16);
    } else {
        return;
    }
    func_00105900(q, g->layer);
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001B4460, 0x340 bytes, matching. Draws the list window: its gradient (of the window's style) growing
 * up from the bottom while it opens (timer / 10) and shrinking when closed, no bar ends or
 * marks, and its text. */
void func_001B4460(TextWindow *w, int k)
{
    u8 *st = window_data(k), *p = frame_packets(k);
    int ww, h;
    int i;

    if (w->state == 1 || w->state == 2) {
        ww = w->w;
        h = w->h * (10 - w->b[2]) / 10;
    } else if (w->state == 8) {
        ww = w->w;
        h = w->h * w->b[2] / 10;
    } else {
        ww = w->w;
        h = w->h;
    }
    func_001A4440(p, w->x, w->y + (w->h - h), w->z, ww, h, st[0]);
    for (i = 0; i < 4; i++) {
        u8 *q = p + i * 0x50;

        *(u64 *)(q + 0x150) = 0;
        *(u64 *)(q + 0x160) = 0;
        *(u64 *)(q + 0x2B0) = 0;
        *(u64 *)(q + 0x2C0) = 0;
    }
    func_00104F60(p, 0x3E0, w->b[1]);
    window_text(w, func_001B3070);
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x001B47A0, 0x564 bytes, matching. Draws a portrait window's plate: shrinking into place and fading in
 * while it opens (timer / 20), growing and fading out when it closes (timer / 10), and once
 * shown a wider plate fading out over 20 frames; then its text. */
void func_001B47A0(TextWindow *w, int k)
{
    u8 *p, *st;
    int ww, hh, a, i;

    st = window_data(k);
    FRAME_PACKETS(p, k)
    if (w->state == 1 || w->state == 2) {
        float f = (float)w->b[2] / 20.0f;

        ww = w->w + (int)(f * ((float)w->w * f));
        hh = w->h + (int)((float)w->h * f);
        st[2] = 0;
        a = (int)(96.0f * (1.0f - f));
    } else if (w->state == 7 || w->state == 8) {
        float f = (float)w->b[2] / 10.0f;

        ww = w->w + (int)((float)w->w * (1.0f - f * f));
        a = (int)(96.0f * f);
        hh = (int)((float)w->h * f);
    } else {
        ww = w->w;
        a = 0x60;
        hh = w->h;
    }
    func_001A5060(p + 0x120, w->x - (ww - w->w) / 2, w->y - (hh - w->h) / 2, w->z, ww, hh, a);
    if (w->state == 4 && st[2] < 0x14) {
        float f;
        int ww, a;

        st[2]++;
        f = (float)st[2] / 20.0f;
        a = (int)(64.0f * (1.0f - f));
        ww = w->w + (int)(0.5f * (float)w->w * f);
        hh = w->h;
        func_001A5060(p + 0x280, w->x - (ww - w->w) / 2, w->y, w->z, ww, hh, a);
    } else {
        for (i = 0; i < 3; i++) {
            u8 *q = p + i * 0x50;

            *(u64 *)(q + 0x2B0) = 0;
            *(u64 *)(q + 0x2C0) = 0;
        }
    }
    *(u64 *)(p + 0x240) = 0;
    *(u64 *)(p + 0x250) = 0;
    *(u64 *)(p + 0x3A0) = 0;
    *(u64 *)(p + 0x3B0) = 0;
    for (i = 0; i < 3; i++) {
        u8 *q = p + i * 0x60;

        *(u64 *)(q + 0x20) = 0;
        *(u64 *)(q + 0x30) = 0;
        *(u64 *)(q + 0x40) = 0;
        *(u64 *)(q + 0x50) = 0;
    }
    func_00104F60(p, 0x3E0, w->b[1]);
    window_text(w, func_001B3A90);
}
#pragma pop

/* A sprite corner: `x` pixels, `y` lines, depth `z`. */
static inline u64 corner_xyz(int x, int y, int z)
{
    return (u64)(long long)(x * 0x10 + 0x7000) | (u64)(long long)(y * 8 + 0x7900) << 16
           | (u64)(long long)(0xFFFE - z) << 32;
}

/* 0x001B4D10, 0x6EC bytes, matching. Draws the portrait window with its title frame (0xA4 x 0x14 at
 * (0x18, 0xF0), 0xB4 in the half-screen layout, 20 higher for two-line texts) growing and fading
 * like the plate, and once shown a wider frame fading out. */
void func_001B4D10(TextWindow *w, int k)
{
    u8 *p, *st, *q;
    int two = 0, i, fw, fh, a, x, y;

    for (i = 0; (u8)w->text[i] != 0; i++) {
        if ((u8)w->text[i] == '\n') {
            two = 1;
            break;
        }
    }
    func_001B47A0(w, k);
    st = window_data(k);
    p = frame_packets(k);
    if (w->state == 1 || w->state == 2) {
        float f = (float)w->b[2] / 20.0f;

        fw = (int)(164.0f * f * f) + 0xA4;
        fh = (int)(20.0f * f) + 0x14;
        a = (int)(128.0f * (1.0f - f));
    } else if (w->state == 7 || w->state == 8) {
        float f = (float)w->b[2] / 10.0f;

        fw = (int)(164.0f * (1.0f - f * f)) + 0xA4;
        fh = (int)(20.0f * f);
        a = (int)(128.0f * f);
    } else {
        fw = 0xA4;
        fh = 0x14;
        a = 0x60;
    }
    x = 0x18 - (fw - 0xA4) / 2;
    if (g_00693968[0] == 1)
        y = 0xB4 - (fh - 0x14) / 2;
    else
        y = 0xF0 - (fh - 0x14) / 2;
    if (two)
        y -= 0x14;
    q = p + 0x210;
    *(u64 *)(p + 0x230) = (u64)(long long)a << 24 | 0x3F80000000808080ULL;
    *(u64 *)(q + 0x30) = corner_xyz(x, scale_y(y), w->z);
    *(u64 *)(q + 0x40) = corner_xyz(fw + x, scale_y(fh) + scale_y(y), w->z);
    if (w->state == 4 && st[2] < 0x14) {
        float f = (float)st[2] / 20.0f;

        fw = (int)(82.0f * f) + 0xA4;
        a = (int)(64.0f * (1.0f - f));
        x = 0x18 - (fw - 0xA4) / 2;
        if (*(volatile u8 *)g_00693968 == 1 /* read again */)
            y = 0xB4;
        else
            y = 0xF0;
        if (two)
            y -= 0x14;
        q = p + 0x370;
        *(u64 *)(p + 0x390) = (u64)(long long)a << 24 | 0x3F80000000808080ULL;
        *(u64 *)(q + 0x30) = corner_xyz(x, scale_y(y), w->z);
        *(u64 *)(q + 0x40) = corner_xyz(fw + x, scale_y(y) + 0x16, w->z);
    } else {
        *(u64 *)(p + 0x3A0) = 0;
        *(u64 *)(p + 0x3B0) = 0;
    }
}

/* A line point in half lines. */
static inline u64 line_xyz(int x, int sy, int z)
{
    return (u64)(long long)(x * 0x10 + 0x7000) | (u64)(long long)(sy * 8 + 0x7900) << 16
           | (u64)(long long)(0xFFFE - z) << 32;
}

#define NO_POINTER(p)                                                                               \
    *(u64 *)((p) + 0x20) = 0;                                                                       \
    *(u64 *)((p) + 0x30) = 0;                                                                       \
    *(u64 *)((p) + 0x40) = 0;                                                                       \
    *(u64 *)((p) + 0x50) = 0;

/* The pointer line from the place `pos` of the map `m` to the box at (x, y). */
#define POINTER_LINE(p, m)                                                                          \
    pos[0] = *(float *)(st + 0x2E0) * (m)->step + (m)->x + 0.0f;                                    \
    pos[1] = (m)->y + 0.0f - *(float *)(st + 0x2E4) * (m)->step;                                    \
    *(u64 *)((p) + 0x20) = line_xyz((int)pos[0], scale_y((int)pos[1]), w->z);                        \
    *(u64 *)((p) + 0x30) = line_xyz((int)(pos[0] + 1.0f), scale_y((int)pos[1]), w->z);               \
    *(u64 *)((p) + 0x40) = line_xyz(x + 0x16, scale_y(y), w->z);                                     \
    *(u64 *)((p) + 0x50) = line_xyz(x + 0x1A, scale_y(y), w->z);

/* The pointer line from the record's place on mini-map `m` to the box into the four vertices at
 * `p` + 0x20 (cleared when the place is not shown). */
#define MAP_POINTER(p, side, bits)                                                                  \
    if ((bits).large || (bits).hidden) {                                                            \
        NO_POINTER(p)                                                                               \
    } else if (!(0.0f <= *(float *)(st + 0x2E0) && 0.0f <= *(float *)(st + 0x2E4))) {               \
        NO_POINTER(p)                                                                               \
    } else if (m = &MAPS[side], (bits).framed) {                                                    \
        pos[0] = m->cx + 0.0f - 500.0f * (40.0f * m->zoom);                                         \
        pos[1] = m->cx + 0.0f + 500.0f * (40.0f * m->zoom);                                         \
        pos[2] = m->cz + 0.0f - 500.0f * (20.0f * m->zoom);                                         \
        pos[3] = m->cz + 0.0f + 500.0f * (20.0f * m->zoom);                                         \
        if (pos[0] <= *(float *)(st + 0x2E0) && pos[1] >= *(float *)(st + 0x2E0)                    \
            && pos[2] <= *(float *)(st + 0x2E4) && pos[3] >= *(float *)(st + 0x2E4)) {              \
            POINTER_LINE(p, m)                                                                      \
        } else {                                                                                    \
            NO_POINTER(p)                                                                           \
        }                                                                                           \
    } else {                                                                                        \
        POINTER_LINE(p, m)                                                                          \
    }

/* A texture coordinate pair (texel centres). */
#define GS_UV2(u, v) ((u64)(long long)((u) << 4 | 8) | (u64)(long long)((v) << 4 | 8) << 16)
/* Glyph packets `n`-15 of the name line off. */
#define CLEAR_NAME(p, n)                                                                            \
    for (i = n; i < 0x10; i++) {                                                                    \
        *(u64 *)((p) + i * 0x50 + 0x190) = 0;                                                       \
        *(u64 *)((p) + i * 0x50 + 0x1A0) = 0;                                                       \
    }
/* The box's icon: texture `tex`, texels from `uv0` to `uv1`. */
#define ICON(tex, uv0, uv1)                                                                         \
    *(u64 *)(q + 0x18) = func_00106C90(g_0068F0F0, tex);                                            \
    *(u64 *)(q + 0x28) = uv0;                                                                       \
    *(u64 *)(q + 0x38) = uv1;                                                                       \
    *(u64 *)(q + 0x30) = line_xyz(x + 10, scale_y(y - 0xF), w->z);                                   \
    *(u64 *)(q + 0x40) = line_xyz(x + 0x22, scale_y(y - 0xF) + 0x2A, w->z);
/* A digit's corner: (x, line y) at depth `z`. */
#define DIGIT_XYZ(x, y, z)                                                                          \
    ((u64)(long long)((x) * 0x10 + 0x7000)                                                          \
     | (u64)(long long)(((y) * 0x10 - 0xE00) / g_70000154 + 0x7FFF + 1) << 16                       \
     | (u64)(long long)(z) << 32)
/* The names of the icons' textures. */
static inline u32 icon_tex(u32 n)
{
    return n + 0x3EE3;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001B5400, 0x1E70 bytes, matching. Draws the news box (window `w`, the portrait window's packets):
 * by its kind (+0x2ED; 0, 6, 7 a record's title, 1-4 an officer with a portrait, 5 a count x 50)
 * its width and place on the right, sliding in from the right while it opens (timer / 10) and
 * out when it closes (timer / 5); the pointer lines to the place on each player's minimap, its
 * frame, the name line (16 glyphs), the kind's icon (coloured by +0x2EE) or the count's digits,
 * and the officer's portrait. */
void func_001B5400(TextWindow *w, int k)
{
    int port;
    u8 *p;
    u8 *st;
    u8 *q;
    int digits;
    int left;
    int width;
    int x;
    int y;
    int n;
    int col;
    int i;
    int v;
    int sy;
    int dx;
    int cx;
    MiniMap *m;
    float pos[4];

    FRAME_PACKETS(p, k)
    st = window_data(k);
    port = 0;
    switch (st[0x2ED]) {
    case 0:
    case 6:
    case 7:
        left = 0x28;
        break;
    case 5:
        v = st[0x2EF] * 0x32;
        digits = 1;
        for (i = 0; i < 4; i++) {
            v /= 10;
            if (v == 0)
                break;
            digits++;
        }
        left = digits * 0x10 + 0x24;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        port = 1;
        left = 0x48;
        break;
    }
    switch (st[0x2ED]) {
    case 0:
    case 6:
    case 7:
        w->tw = func_001AB3A0(16.0f, (u8 *)&g_004053F0, (u8 *)PS2_PTR(st[0x2F0]));
        w->x = 0x1F0 - w->tw - left;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        w->tw = func_0019AF10(16.0f, *(u16 *)(st + 0x2E8), *(u16 *)(st + 0x2EA));
        w->x = 0x1F0 - w->tw - left;
        break;
    }
    width = w->tw + left + 0x10;
    if (width < 0x68)
        width = 0x68;
    if (w->state == 2) {
        x = w->x + (int)((float)w->b[2] / 10.0f * (float)width);
        y = w->y;
    } else if (w->state == 7) {
        x = w->x + (int)((1.0f - (float)w->b[2] / 5.0f) * (float)width);
        y = w->y;
    } else if (w->state == 4) {
        x = w->x;
        y = w->y;
    } else {
        return;
    }
    MAP_POINTER(p, 0, *(MapBits *)g_0073DCA3)
    if (g_00693968[0] == 1) {
        q = p + 0x60;
        MAP_POINTER(q, 1, MAPS[1].flags)
    }
    q = p + 0xC0;
    *(u64 *)(q + 0x30) = line_xyz(x, scale_y(y), w->z);
    *(u64 *)(q + 0x40) = line_xyz(x + 0x68, scale_y(y) + 0x1C, w->z);
    *(u64 *)(p + 0x140) = line_xyz(x + 0x68, scale_y(y), w->z);
    *(u64 *)(p + 0x150) = line_xyz(x + width, scale_y(y) + 0x1C, w->z);
    switch (st[0x2EE]) {
    case 0:
        col = 3;
        break;
    case 1:
        col = 1;
        break;
    case 2:
        col = 4;
        break;
    }
    pos[0] = (float)(x + left);
    pos[1] = (float)(y + 4);
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    switch (st[0x2ED]) {
    case 0:
    case 6:
    case 7:
        n = REC_TITLE(16.0f, 16.0f, p + 0x160, (u8 *)PS2_PTR(st[0x2F0]), pos, col, 0x80, 1, 0);
        CLEAR_NAME(p, n)
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        n = NAME_TITLE(16.0f, 16.0f, p + 0x160, *(u16 *)(st + 0x2E8), *(u16 *)(st + 0x2EA), pos,
                       col, 0x80, 1, 0);
        CLEAR_NAME(p, n)
        break;
    }
    for (i = 0; i < 4; i++) {
        *(u64 *)(p + (3 - i) * 0x50 + 0x6E0) = 0;
        *(u64 *)(p + (3 - i) * 0x50 + 0x6F0) = 0;
    }
    q = p + 0x660;
    switch (st[0x2ED]) {
    case 0:
        ICON(icon_tex(st[0x2EE] + 0x34), 0x7480808, 0x9880988)
        break;
    case 1:
        ICON(0x3F1A, 0x7480988, 0x9880B08)
        break;
    case 2:
        ICON(icon_tex(st[0x2EE] + 0x31), 0x7480B08, 0x9880C88)
        break;
    case 3:
    case 6:
        ICON(icon_tex(st[0x2EE] + 0x3B), 0x7480C88, 0x9880E08)
        break;
    case 4:
    case 7:
        ICON(icon_tex(st[0x2EE] + 0x38), 0x7480E08, 0x9880F88)
        break;
    case 5:
        sy = scale_y(y);
        dx = x + 10 + digits * 0x10;
        *(u64 *)(q + 0x18) = func_00106C90(g_0068F0F0, 0x3EF2);
        *(u64 *)(q + 0x28) = 0x7480008;
        *(u64 *)(q + 0x38) = 0xA480388;
        *(u64 *)(q + 0x30) = line_xyz(dx, sy, w->z);
        *(u64 *)(q + 0x40) = line_xyz(dx + 0x1C, sy + 0x1C, w->z);
        cx = dx - 0x10;
        v = st[0x2EF] * 0x32;
        for (i = 0; i < digits; i++) {
            int tu;
            int tv;
            u8 *q;
            int z;
            int d;
            int j;

            j = 3 - i;
            d = v % 10;
            tu = d % 5 * 0x28 + 200;
            tv = d / 5 * 0x30;
            v /= 10;
            q = p + j * 0x50;
            z = 0xFFFE - w->z;
            *(u64 *)(q + 0x6D0) = 0x3F80000080808080ULL;
            *(u64 *)(q + 0x6D8) = GS_UV2(tu, tv);
            *(u64 *)(q + 0x6E8) = GS_UV2(tu + 0x28, tv + 0x30);
            *(u64 *)(q + 0x6E0) = DIGIT_XYZ(cx, sy, z);
            *(u64 *)(q + 0x6F0) = DIGIT_XYZ(cx + 0x14, sy + 0x1C, z);
            cx -= 0x10;
        }
        break;
    }
    func_00104F60(p, 0x7F0, w->b[1]);
    if (port != 0 && st[0x2EC] != 0xB1) {
        q = st + g_70000150 * 0x170;
        func_001A9B30(q, st[0x2EC], 1);
        *(u64 *)(q + 0x150) = line_xyz(x + 0x24, scale_y(w->y - 0xF), w->z);
        *(u64 *)(q + 0x160) = line_xyz(x + 0x44, scale_y(w->y - 0xF) + 0x2A, w->z);
        func_001AA2C0(q, w->b[1]);
    }
}
#pragma pop

/* 0x001B7270, 0xA80 bytes, matching. Draws glyph `g` of the four-portrait window (`g->arg` points at the
 * window; +0x30 of the job is the glyph's number): typed out while the window opens (glyphs up
 * to its lines less its timer), squeezed down while it closes (timer / 5), whole when shown. */
void func_001B7270(Glyph *g)
{
    FontState *fs;
    TextWindow *w;
    GlyphFont *f;
    u32 c;
    u32 u;
    u32 v;
    u8 *p;
    u8 *q;
    fs = &g_0056CCA0_state;
    c = g->glyph;
    w = (TextWindow *)PS2_PTR(g->arg);
    f = g->font;

    GLYPH_STRIP
    q = p;
    if (w->state == 2) {
        int x, y;

        if ((u32)(w->b[3] - w->b[2]) < g->drawn)
            return;
        y = g->y;
        x = g->x;
        *(u64 *)(q + 0x30) = XYZ_HALF(x, y);
        *(u64 *)(q + 0x48) = XYZ_HALF(x + g->w, y);
        *(u64 *)(q + 0x60) = XYZ_HALF(x, (int)(y + g->h));
        *(u64 *)(q + 0x78) = XYZ_HALF(x + g->w, (int)(y + g->h));
    } else if (w->state == 7) {
        float t = (float)w->b[2] / 5.0f;
        int x = g->x, y = g->y + (int)((float)g->h * (1.0f - t));

        *(u64 *)(q + 0x30) = XYZ_HALF(x, y);
        *(u64 *)(q + 0x48) = XYZ_HALF(x + g->w, y);
        *(u64 *)(q + 0x60) = XYZ_HALF(x, y + (int)((float)g->h * t));
        *(u64 *)(q + 0x78) = XYZ_HALF(x + g->w, y + (int)((float)g->h * t));
    } else if (w->state == 4 || w->state == 5 || w->state == 6) {
        int x, y;

        y = g->y;
        x = g->x;

        *(u64 *)(q + 0x30) = XYZ_HALF(x, y);
        *(u64 *)(q + 0x48) = XYZ_HALF(x + g->w, y);
        *(u64 *)(q + 0x60) = XYZ_HALF(x, (int)(y + g->h));
        *(u64 *)(q + 0x78) = XYZ_HALF(x + g->w, (int)(y + g->h));
    } else {
        return;
    }
    func_00105BE0(q, g->layer);
}

/* 0x001B7CF0, 0x30 bytes, matching. A side's text colour (1: 0xD, 0: 0xC, others 5). */
static int func_001B7CF0(int side)
{
    switch (side) {
    case 0:
        return 0xC;
    case 1:
        return 0xD;
    }
    return 5;
}

/* Clears the 16 glyph packets of a name line from `p` (xyz at +0x30 / +0x40). */
static inline void clear_name(u8 *p, int n)
{
    for (; n < 0x10; n++) {
        *(u64 *)(p + n * 0x50 + 0x170) = 0;
        *(u64 *)(p + n * 0x50 + 0x180) = 0;
    }
}

#pragma push
#pragma opt_unroll_loops on
#pragma opt_dead_assignments off
/* 0x001B7D20, 0xAD4 bytes, matching. Draws the four-portrait window: the left and right officers' names
 * (+0x5C0 / +0x5C4, bit 15 of their portraits +0x5C8 / +0x5CA meaning none) on tabs coloured by
 * their sides (+0x5CD / +0x5CE), the header bar (from the side +0x5CC, growing while it opens,
 * shrinking when closed), the two portraits and the text (typed out). */
void func_001B7D20(TextWindow *w, int k)
{
    u8 *st = window_data(k), *p = frame_packets(k), *f, *q;
    float pos[4], tw, tab;
    int n, bw, i;
    u32 l;

    pos[2] = 0.0f;
    pos[3] = 0.0f;
    if ((*(u16 *)(st + 0x5C8) & 0x8000) == 0) {
        pos[0] = 74.0f;
        if (g_00693968[0] == 1)
            pos[1] = 173.0f;
        else
            pos[1] = 239.0f;
        q = p + 0x140;
        n = NAME_TITLE(16.0f, 16.0f, q, *(u16 *)(st + 0x5C2), *(u16 *)(st + 0x5C0), pos,
                       func_001B7CF0(st[0x5CD]), 0x80, 1, &tw);
        for (i = n; i < 0x10; i++) {
            u8 *s = p + 0x140 + i * 0x50;

            *(u64 *)(s + 0x30) = 0;
            *(u64 *)(s + 0x40) = 0;
        }
        tab = 6.0f;
        tw += tab;
        bw = (u32)tw + 0x26;
        if (g_00693968[0] == 1)
            func_001A4C40(p, 0x32, 0xAA, 0, bw, 0x18, 0x80, 1, 0);
        else
            func_001A4C40(p, 0x32, 0xEC, 0, bw, 0x18, 0x80, 1, 0);
    } else {
        *(u64 *)(p + 0x30) = 0;
        *(u64 *)(p + 0x40) = 0;
        *(u64 *)(p + 0x80) = 0;
        *(u64 *)(p + 0x90) = 0;
        for (i = 0; i < 0x10; i++) {
            u8 *s = p + 0x140 + i * 0x50;

            *(u64 *)(s + 0x30) = 0;
            *(u64 *)(s + 0x40) = 0;
        }
    }
    if ((*(u16 *)(st + 0x5CA) & 0x8000) == 0) {
        l = func_0019AF10(16.0f, *(u16 *)(st + 0x5C6), *(u16 *)(st + 0x5C4));
        pos[0] = 438.0f - (float)l;
        if (g_00693968[0] == 1)
            pos[1] = 173.0f;
        else
            pos[1] = 239.0f;
        q = p + 0x640;
        n = NAME_TITLE(16.0f, 16.0f, q, *(u16 *)(st + 0x5C6), *(u16 *)(st + 0x5C4), pos,
                       func_001B7CF0(st[0x5CE]), 0x80, 1, &tw);
        for (i = n; i < 0x10; i++) {
            *(u64 *)(p + i * 0x50 + 0x670) = 0;
            *(u64 *)(p + i * 0x50 + 0x680) = 0;
        }
        tab = 6.0f;
        tw += tab;
        bw = (u32)tw + 0x26;
        if (g_00693968[0] == 1)
            func_001A4C40(p + 0xA0, 0x1CE - bw, 0xAA, 0, bw, 0x18, 0x80, 0, 0);
        else
            func_001A4C40(p + 0xA0, 0x1CE - bw, 0xEC, 0, bw, 0x18, 0x80, 0, 0);
    } else {
        *(u64 *)(p + 0xD0) = 0;
        *(u64 *)(p + 0xE0) = 0;
        *(u64 *)(p + 0x120) = 0;
        *(u64 *)(p + 0x130) = 0;
        for (i = 0; i < 0x10; i++) {
            *(u64 *)(p + i * 0x50 + 0x670) = 0;
            *(u64 *)(p + i * 0x50 + 0x680) = 0;
        }
    }
    if (w->state == 1)
        bw = w->w * (10 - w->b[2]) / 10;
    else if (w->state == 8)
        bw = w->w * w->b[2] / 5;
    else
        bw = w->w;
    if (st[0x5CC] == 0)
        func_001A4780(p + 0xB40, w->x, w->y, w->z, bw, w->h, 0x80, 1);
    else
        func_001A4780(p + 0xB40, w->x + (w->w - bw), w->y, w->z, bw, w->h, 0x80, 0);
    func_00104F60(p, 0xC30, w->b[1]);
    f = st + g_70000150 * 0x170;
    if ((*(u16 *)(st + 0x5C8) & 0x8000) == 0) {
        func_001A9B30(f, *(u16 *)(st + 0x5C8) & ~0x8000, 1);
        if (g_00693968[0] == 1)
            func_001A9CE0(f, 0xC, 0xA4, 0, 0x32, 0x39, 0x80, 0, 1);
        else
            func_001A9CE0(f, 0xC, 0xE6, 0, 0x32, 0x39, 0x80, 0, 1);
        func_001AA2C0(f, w->b[1]);
    } else {
        func_001AA2B0(f);
    }
    f = st + g_70000150 * 0x170 + 0x2E0;
    if ((*(u16 *)(st + 0x5CA) & 0x8000) == 0) {
        func_001A9B30(f, *(u16 *)(st + 0x5CA) & ~0x8000, 1);
        if (g_00693968[0] == 1)
            func_001A9CE0(f, 0x1C2, 0xA4, 0, 0x32, 0x39, 0x80, 1, 1);
        else
            func_001A9CE0(f, 0x1C2, 0xE6, 0, 0x32, 0x39, 0x80, 1, 1);
        func_001AA2C0(f, w->b[1]);
    } else {
        func_001AA2B0(f);
    }
    if (w->state == 2 || w->state == 7 || w->state == 4) {
        u32 c0, layer;

        g_0056CCA0_SET(func_001B7270);
        c0 = g_0056CCA4;
        g_0056CCA4 = w->b[4];
        g_0056CCA8 = w->b[4];
        g_0056CCAC = w->b[4];
        g_0056CCB0 = w->b[4];
        layer = g_0056CCB8;
        g_0056CCB8 = 5;
        DRAW_TEXT(w->text, w->x + w->pad[2], w->y + w->pad[0], w->b[1], w);
        g_0056CCB8 = layer;
        g_0056CCA4 = c0;
        g_0056CCA8 = c0;
        g_0056CCAC = c0;
        g_0056CCB0 = c0;
    }
}
#pragma pop

/* A menu line: its normal and chosen parts (packet lists or texts) and its kind (1 packets,
 * 0 a text). */
typedef struct {
    SW2E_PFIELD(u32 *) normal;
    SW2E_PFIELD(u32 *) chosen;
    u8 kind;
    u8 pad[3];
} MenuLine;

/* The menu (0x00693960): its lines, count, chosen line and colours, reached from one base. */
typedef struct {
    SW2E_PFIELD(MenuLine *) lines;
    u8 count, chosen, col_normal, col_chosen;
    u8 pad[8];
} MenuState;

#ifdef SW2E_PC
extern ps2ptr g_00693960_a;             /* the menu's lines */
#define g_00693960 ((MenuLine *)PS2_PTR(g_00693960_a))
#define g_00693960_SET(v) (g_00693960_a = PS2_ADDR(v))
extern u8 g_00693964, g_00693965, g_00693966, g_00693967;   /* count, chosen, colours */
#define MENU_STATE ((MenuState *)PS2_PTR(0x00693960))
#else
extern MenuState g_00693960_m[];
#define MENU_STATE ((MenuState *)(void *)g_00693960_m)
#define g_00693960 (g_00693960_m[0].lines)
#define g_00693960_a (*(ps2ptr *)&g_00693960)
#define g_00693960_SET(v) (g_00693960 = (v))
#define g_00693964 (g_00693960_m[0].count)
#define g_00693965 (g_00693960_m[0].chosen)
#define g_00693966 (g_00693960_m[0].col_normal)
#define g_00693967 (g_00693960_m[0].col_chosen)
#endif
extern u8 g_0069395C[], g_0069395D[], g_0069395F[];               /* fade: mode, layer, speed */
extern signed char g_0069395E[];           /* fade: its alpha (also read by sc_ubase.c) */
extern u32 g_00669F60[4];

/* Draws text `s` at (x, y) with glyph drawer `draw`, its characters 4/5 as wide. */
static inline void narrow_text(void (*draw)(Glyph *g), const char *s, int x, int y, int z, int a)
{
    float cw = (*g_0056CCC0);
    u32 layer = g_0056CCB8;

    g_0056CCB8 = 5;
    g_0056CCA0_SET(draw);
    (*g_0056CCC0) = (*g_0056CCC0) * 512.0f / 640.0f;
    func_00146270((const unsigned char *)(s), x, y, z, 0);   /* the original passes 0, not `a` */
    g_0056CCB8 = layer;
    (*g_0056CCC0) = cw;
}

/* 0x001B8800, 0x90 bytes, matching. Draws text `s` (y scaled), its characters 4/5 as wide. */
void func_001B8800(const char *s, int x, int y, int z, int a)
{
    narrow_text(func_001B06B0, s, x, y, z, a);
}

/* 0x001B8890, 0x90 bytes, matching. The same with y as given. */
void func_001B8890(const char *s, int x, int y, int z, int a)
{
    narrow_text(func_001B0B50, s, x, y, z, a);
}

/* 0x001B8920, 0x60 bytes, matching. The size of text `s` drawn that way. */
void func_001B8920(const char *s, int *w, int *h)
{
    float cw = (*g_0056CCC0);

    (*g_0056CCC0) = (*g_0056CCC0) * 512.0f / 640.0f;
    func_00146D80((const unsigned char *)(s), w, h);
    (*g_0056CCC0) = cw;
}

/* 0x001B8980, 0x16C bytes, matching. Draws the five windows (window 2 by its kind: list, plate or titled
 * plate). */
void func_001B8980(void)
{
    int k;

    for (k = 0; k < 5; k++) {
        TextWindow *w = &TWIN[k];

        if (w->state == 0 || (w->state & 0x80))
            continue;
        switch (k) {
        case 0:
        case 1:
            func_001B25A0(w, k);
            break;
        case 2: {
            u8 *d = window_data(k);

            if (d[1] == 0)
                func_001B4460(w, k);
            else if (d[1] == 1)
                func_001B47A0(w, k);
            else if (d[1] == 2)
                func_001B4D10(w, k);
            break;
        }
        case 3:
            func_001B5400(w, k);
            break;
        case 4:
            func_001B7D20(w, k);
            break;
        }
    }
}

void func_001B8C20(int half);

/* 0x001B8AF0, 0xC0 bytes, matching. Sets up both frames' window packets and resets the five windows, for
 * one or two players. */
void func_001B8AF0(void)
{
    int k;

    for (k = 0; k < 2; k++) {
        func_001AF420(g_0068F3E0[k]);
        func_001AF4D0(g_0068F3E0[0] + 0x6E0 + k * 0x7F0);
        func_001AF8D0(g_0068F3E0[0] + 0x16C0 + k * 0x3E0);
        func_001AFA70(g_0068F3E0[0] + 0x1E80 + k * 0xC30);
    }
    for (k = 0; k < 5; k++)
        func_001AEE80(k);
    func_001B8C20(g_00669F60[0] & 2);
}

/* 0x001B8BB0, 0x34 bytes, matching. Empties the five windows. */
void func_001B8BB0(void)
{
    int k;

    for (k = 0; k < 5; k++)
        func_001AF290(k);
}

/* 0x001B8BF0, 0x24 bytes, matching. */
void func_001B8BF0(void)
{
    func_001B8BB0();
    func_001B8AF0();
}

/* 0x001B8C20, 0xE8 bytes, matching. The portrait windows' margins, sizes and places for one or two
 * players. */
void func_001B8C20(int half)
{
    (*g_00693968) = half != 0;
    func_001AEE40(3, 4, 4, 0x28, 0x10);
    func_001AEE10(3, 0xB2, 0x18);
    if ((*g_00693968) == 1)
        func_001AEDB0(3, 0x200, 0xB4, 0);
    else
        func_001AEDB0(3, 0x200, 0xA1, 0);
    func_001AEE40(4, 6, 6, 0x10, 0xC);
    if ((*g_00693968) == 1)
        func_001AEDB0(4, 0x3E, 0xC4, 0);
    else
        func_001AEDB0(4, 0x3E, 0x106, 0);
}

/* 0x001B8D10, 0x28 bytes, matching. Empties the menu. */
void func_001B8D10(void)
{
    MenuState *m = MENU_STATE;

    m->col_normal = 5;
    SW2E_PSET(m->lines, 0);
    m->col_chosen = 1;
    m->count = 0;
    m->chosen = 0;
}

/* 0x001B8D40, 0x28 bytes, matching. The same. */
void func_001B8D40(void)
{
    MenuState *m = MENU_STATE;

    m->col_normal = 5;
    SW2E_PSET(m->lines, 0);
    m->col_chosen = 1;
    m->count = 0;
    m->chosen = 0;
}

/* 0x001B8D70, 0x1BC bytes, matching. Draws the menu's lines, the chosen one in its own colour (texts) or
 * its own packets. */
/* A line's packet list: its packets (0x50 bytes each), their count and layer. */
typedef struct {
    u32 packets;
    u8 n, layer;
} PacketList;

/* A text line of a menu entry: position and text (PS2 view). */
typedef struct { int x, y, _8, _c; char *text; } TextAt;

void func_001B8D70(void)
{
    MenuState *m = MENU_STATE;
    int k;

    for (k = 0; k < m->count; k++) {
        MenuLine *l = &SW2E_PGET(MenuLine *, m->lines)[k];

        switch (l->kind) {
        case 0: {
            u32 c0, c;
            u32 *t;

            if (k == m->chosen) {
                c0 = g_0056CCA4;
                t = SW2E_PGET(u32 *, l->chosen);
                c = m->col_chosen;
                g_0056CCA4 = c;
                g_0056CCA8 = c;
                g_0056CCAC = c;
                g_0056CCB0 = c;
#ifdef SW2E_PC
                func_00146270((const unsigned char *)((const char *)PS2_PTR(t[4])), t[0], t[1], 5, 0);
#else
                func_00146270((const unsigned char *)((TextAt *)t)->text, ((TextAt *)t)->x, ((TextAt *)t)->y, 5, 0);
#endif
            } else {
                c = m->col_normal;
                c0 = g_0056CCA4;
                g_0056CCA4 = c;
                g_0056CCA8 = c;
                g_0056CCAC = c;
                g_0056CCB0 = c;
                t = SW2E_PGET(u32 *, l->normal);
#ifdef SW2E_PC
                func_00146270((const unsigned char *)((const char *)PS2_PTR(t[4])), t[0], t[1], 5, 0);
#else
                func_00146270((const unsigned char *)((TextAt *)t)->text, ((TextAt *)t)->x, ((TextAt *)t)->y, 5, 0);
#endif
            }
            g_0056CCA4 = c0;
            g_0056CCA8 = c0;
            g_0056CCAC = c0;
            g_0056CCB0 = c0;
            break;
        }
        case 1: {
            PacketList *e = k == m->chosen ? (PacketList *)SW2E_PGET(u32 *, l->chosen) : (PacketList *)SW2E_PGET(u32 *, l->normal);
            int i;

            for (i = 0; i < e->n; i++)
                func_00105900((u8 *)PS2_PTR(e->packets) + i * 0x50, e->layer);
            break;
        }
        }
    }
}

/* 0x001B8F30, 0x2C bytes, matching. Resets the screen fade (mode 1, layer 6). */
void func_001B8F30(void)
{
    g_0069395C[0] = 1;
    g_0069395D[0] = 6;
    g_0069395E[0] = 0;
    g_0069395F[0] = 0;
}

/* The screen fade (0x0069395C): mode, layer, alpha (-1 / 0: not running), speed. */
typedef struct {
    u8 mode, layer, alpha, speed;
} Fade;

static inline int fade_running(u8 a)
{
    if (a == 0 || a == 0xFF)
        return 0;
    return 1;
}

/* 0x001B8F60, 0x98 bytes, matching. Starts a fade (`mode` 0 / 2 in, 1 / 3 out, 4 cancels one running) on
 * layer `layer` at speed `speed`. Whether none was running. */
int func_001B8F60(u8 mode, u8 layer, u8 speed)
{
    Fade *f = (void *)g_0069395C;
    int busy = 1;

    if (!fade_running((u8)g_0069395E[0])) {
        busy = 0;
        if (mode != 4)
            f->mode = mode;
        f->speed = speed;
        f->layer = layer;
    } else if (mode == 4) {
        f->speed = speed;
        f->layer = layer;
        f->alpha = 0;
    } else {
        if (mode != 4)
            f->mode = mode;
        f->speed = speed;
        f->layer = layer;
    }
    return !busy;
}

#define FADE_UP() f->alpha = f->alpha + f->speed < 0xFF ? f->alpha + f->speed : 0xFF
#define FADE_DOWN() f->alpha = f->alpha - f->speed < 0 ? 0 : f->alpha - f->speed

/* 0x001B9000, 0x1FC bytes, matching. Steps the fade and draws it: a full-screen grey sprite whose alpha
 * goes up (modes 0, 2) or down (1, 3), blended by subtraction (0x68, modes 2-3) or addition
 * (0x62). */
void func_001B9000(void)
{
    Fade *f = (void *)g_0069395C;
    u64 blend;
    u8 *s;
    u8 *r0;
    u8 *r1;

    switch (f->mode) {
    case 0:
        FADE_UP();
        blend = (u64)f->alpha << 32 | 0x62;
        break;
    case 1:
        FADE_DOWN();
        blend = (u64)f->alpha << 32 | 0x62;
        break;
    case 2:
        FADE_UP();
        blend = (u64)f->alpha << 32 | 0x68;
        break;
    case 3:
        FADE_DOWN();
        blend = (u64)f->alpha << 32 | 0x68;
        break;
    }
    if (f->alpha != 0) {
        s = func_00105410();
        r0 = func_001050F0();
        r1 = func_001050F0();
        *(u64 *)(r0 + 0x10) = blend;
        *(u64 *)(r0 + 0x18) = 0x43;
        func_00105230(r0, f->layer);
        *(u64 *)(s + 0x20) = 0xFFFF72007000ULL;
        *(u64 *)(s + 0x28) = 0xFFFF8E009000ULL;
        *(u64 *)(s + 0x18) = (u64)f->alpha << 24 | 0x3F80000000808080ULL;
        func_001054B0(s, f->layer);
        *(u64 *)(r1 + 0x10) = 0x8000000044ULL;
        *(u64 *)(r1 + 0x18) = 0x43;
        func_00105230(r0, f->layer);   /* (as in the original: the first register packet) */
    }
}

/* 0x001B9200, 0x30 bytes, matching. Sets the windows, the menu and the fade up. */
void func_001B9200(void)
{
    (*g_00693968) = 0;
    func_001B8AF0();
    func_001B8D10();
    func_001B8F30();
}

/* 0x001B9230, 0x24 bytes, matching. Empties the windows and the menu. */
void func_001B9230(void)
{
    func_001B8BB0();
    func_001B8D40();
}

/* 0x001B9260, 0x48 bytes, matching. Each frame (unless paused by flag 0x200): steps and draws the
 * windows, the menu and the fade. */
void func_001B9260(void)
{
    if ((g_00669F60[0] & 0x200) == 0) {
        func_001B0310();
        func_001B8D70();
        func_001B8980();
        func_001B9000();
    }
}
