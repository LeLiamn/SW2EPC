/*
 * duel_views.c - the split-screen views of a duel between two players, and two pop-up icon sprites of the battle HUD.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_DUEL_VIEWS_C
#define SW2E_OWN_PROTO_func_0025C3C0
#define SW2E_OWN_PROTO_func_0025C850
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC       /* the original callers here see these otherwise */
#define func_0020F1D0 old_0020F1D0
#define func_00254080 old_00254080
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0020F1D0
#undef func_00254080
void func_0020F1D0(float *view, float *quad, float a, float b, unsigned long long blend);
unsigned char *func_00254080(int k);
#define SCREEN_QUAD(view, quad, a, b, blend) func_0020F1D0(view, quad, a, b, blend)
#define CAMERA_K(k) func_00254080(k)
#else
#define SCREEN_QUAD(view, quad, a, b, blend) func_0020F1D0(a, b, view, quad, blend)
#define CAMERA_K(k) func_00254080(k)
#endif

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#define SP_CURSOR (*(ps2ptr *)PS2_PTR(0x70000158))   /* the packet write cursor */
#ifndef SW2E_PC
#define DMA_PUT(v) (*(*(u32 **)PS2_PTR(0x70000158))++ = (v))
#else
#define DMA_PUT(v) (*(u32 *)PS2_PTR(SP_CURSOR) = (v), SP_CURSOR += 4)
#endif
#define PI_F 3.1415927f


/* The angle of direction (x, z) (f_angle with its arguments taken in the default order). */
#ifndef SW2E_PC
static inline float f_heading(float x, float z)
{
    float r;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        mfc1 $9, z
        qmtc2 $9, vf2
        vcallms 0x30
        qmfc2.i $9, vf1
        mtc1 $9, r
        .set reorder
    }
    return r;
}
#else
#define f_heading(x, z) f_angle(x, z)
#endif

/* No player actor: the original reads address 0x90, in the PS2's low memory. */
#ifdef SW2E_PC
#define PICKED_OR_LOW_RAM(p) ((p) = (p) != 0 ? (p) : (u8 *)PS2_PTR(0))
#else
#define PICKED_OR_LOW_RAM(p) ((void)0)
#endif

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) IconVec;

/* `p` in the GS window (offset 1792, 1936, z from 65534 down), 12.4 fixed point: an XYZ2 value (z
 * back to whole units). */
static inline void icon_gs(u64 *out, const IconVec *p)
{
    int n[4] __attribute__((aligned(16)));
    IconVec g;

    v4_copy(&g, p);
    g.x += 1792.0f;
    g.y += 1936.0f;
    g.z = 65534.0f - g.z;
    v4_ftoi4(n, &g);
    n[2] >>= 4;
    *out = (u64)(long long)n[0] | (u64)(long long)n[1] << 16 | (u64)(long long)n[2] << 32;
}

/* The GS XYZ2 value of screen point (x, y) for these sprites: y squeezed by 7/12. */
static inline void icon_xyz(u64 *out, const IconVec *p)
{
    IconVec v;
    float y;

    v4_copy(&v, p);
    y = 1.1666666f * v.y;
    v.y = y * 0.5f;
    icon_gs(out, &v);
}

/* The RGBAQ value: grey 0x80, alpha `alpha`, Q 1.0. */
static inline u64 icon_rgbaq(int alpha)
{
    return 0x808080 | (u64)0x3F800000 << 32 | (u64)(long long)alpha << 24;
}

/* The two players' icon states (0x00732220 + 0x350). */
typedef struct {
    int flash;                          /* the frame's flash, 0..20 */
    u8 _4[0x10];
    u8 shown[4];                        /* +0x14 the markers' states */
    u8 stock_timer;                     /* +0x18 */
    u8 count;                           /* +0x19 */
    u8 count_timer;                     /* +0x1A */
    u8 _1B;
} IconState;
typedef struct {
    u8 _0[0x350];
    IconState icon[2];
} IconStates;
extern IconStates g_00732220;

/* The two icons' packets (in the panel packets, +0xB60 and +0xBD0). */
typedef struct {
    u8 _0[0x20];
    u64 rgbaq, _28, xyz0, _38, xyz1;
} IconPacket;

/* `a`, at most `top`. */
#ifndef SW2E_PC
static inline float at_most(float a, float top)
{
    float r;

    asm {
        min.s r, top, a
    }
    return r;
}
#else
#define at_most(a, top) f_min(top, a)
#endif

/* 0x0025C3C0, 0x384 bytes, matching. Player p's count icon (record 0x00732570 + p * 0x1C: +0x19 count,
 * +0x1A timer): when n rises above the count, a 150-frame pop of the newest icon (14 pixels per
 * icon from x + 8, y + 8): over the first 50 frames it shrinks from 80 to 16 pixels and fades in,
 * then pulses (sine) and fades out. Writes the sprite's RGBAQ / XYZ2 into the packet at +0xBF0,
 * +0xC00, +0xC10. Returns 1 during the pulse, 0 otherwise (also when n did not rise). */
static int func_0025C3C0(u8 *pkt, int n, int p, int x, int y)
{
    IconState *r = &g_00732220.icon[p];
    int ret = 0;
    IconPacket *out;
    float alpha, size, f;
    IconVec pos;

    if (r->count_timer == 0) {
        if (n <= r->count) {
            r->count = n;
            return 0;
        }
        r->count = n;
        r->count_timer = 150;
    }
    if (r->count_timer > 100) {
        f = (float)((int)r->count_timer - 100) / 50.0f;
        alpha = 128.0f * (1.0f - f);
        size = 16.0f * (1.0f + 4.0f * f);
    } else {
        f = f_sin(PI_F * ((float)(int)r->count_timer / 100.0f));
        alpha = at_most(192.0f * f, 128.0f);
        size = 16.0f * (1.0f + 0.5f * f);
        ret = 1;
    }
    out = (IconPacket *)(pkt + 0xBD0);
    pos.x = 8.0f + ((float)x + 14.0f * (float)(r->count - 1));
    pos.y = 8.0f + (float)y;
    pos.z = 1.0f;
    pos.w = 0.0f;
    pos.x -= 0.5f * size;
    pos.y -= 0.5f * size;
    icon_xyz(&out->xyz0, &pos);
    pos.x += size;
    pos.y += size;
    icon_xyz(&out->xyz1, &pos);
    out->rgbaq = icon_rgbaq((int)alpha);
    if (r->count_timer > 0)
        r->count_timer--;
    return ret;
}

/* The size of an icon `k` times as big as the usual one (16 pixels). */
static inline float icon_size(float k)
{
    return 16.0f * k;
}

/* 0x0025C850, 0x4F4 bytes, matching. Player p's other icon (timer +0x18 of the record 0x00732570 +
 * p * 0x1C, counting down from 50), drawn as icon n (14 pixels per icon from x + 8, y + 8): the
 * first 25 frames it slides in from 100 pixels to the right, shrinking from 48 to 16 pixels and
 * fading in; the last 25 it grows to 32 pixels and fades out. Writes RGBAQ / XYZ2 at +0xB80,
 * +0xB90, +0xBA0 of the packet (timer 0: the two corners cleared). Returns 1 when idle or in the
 * second half, 0 in the first. */
static int func_0025C850(u8 *pkt, int n, int p, int x, int y)
{
    IconState *r = &g_00732220.icon[p];
    int ret = 0;
    IconPacket *out;
    int k;
    float size, f, alpha;
    IconVec pos;

    pos.x = 8.0f + ((float)x + 14.0f * (float)(n - 1));
    pos.y = 8.0f + (float)y;
    pos.z = 1.0f;
    pos.w = 0.0f;
    out = (IconPacket *)(pkt + 0xB60);
    if (r->stock_timer == 0) {
        out->xyz0 = 0;
        out->xyz1 = 0;
        return 1;
    }
    k = 50 - r->stock_timer;
    if (k < 25) {
        f = (float)k / 25.0f;
        f = f * f;
        alpha = 128.0f * f;
        size = 1.0f + 2.0f * (1.0f - f);
        pos.x += 100.0f * (1.0f - f);
        size = icon_size(size);
        pos.x -= 0.5f * size;
        pos.y -= 0.5f * size;
        icon_xyz(&out->xyz0, &pos);
        pos.x += size;
        pos.y += size;
        icon_xyz(&out->xyz1, &pos);
        out->rgbaq = icon_rgbaq((int)alpha);
    } else if (k < 50) {
        f = (float)(k - 25) / 25.0f;
        f = f * f;
        alpha = 128.0f * (1.0f - f);
        size = 1.0f + f;
        size = icon_size(size);
        pos.x -= 0.5f * size;
        pos.y -= 0.5f * size;
        icon_xyz(&out->xyz0, &pos);
        pos.x += size;
        pos.y += size;
        icon_xyz(&out->xyz1, &pos);
        out->rgbaq = icon_rgbaq((int)alpha);
        ret = 1;
    }
    if (r->stock_timer > 0)
        r->stock_timer--;
    return ret;
}

/* ---- the HUD panels ---- */

extern u64 g_0068F0F0[];                 /* TEX0 of the HUD texture sets */

/* A HUD panel sprite: colour and two corners. */
typedef struct {
    u8 pad0[0x18];
    u64 tex0;                   /* +0x18 */
    u64 rgbaq;                  /* +0x20 */
    u64 pad1;
    u64 xyz0;                   /* +0x30 */
    u64 pad2;
    u64 xyz1;                   /* +0x40 */
    u64 pad3;
} HudSprite;

/* The part of an officer's battle record the gauges show (+0x80). */
typedef struct {
    short life_max;
    short life;
    short life_old;
    short gauge_max;
    short gauge;
} HudStats;

typedef struct {
    u8 pad0[0xC4];
    short gauge_unit;           /* +0xC4 */
} HudSettings;

extern u8 g_00669D60[];

/* A screen line (640 x 480) as a line of the 448-line display, and the GS XYZ value of (x, y). */
#define HUD_LINE(y) ((y) * 640 / 480 * 448 / 512)
#define HUD_XYZ(x, y) ((u64)(long long)((x) * 16 + 0x7000) | (u64)(long long)((y) * 8 + 0x7900) << 16 \
                       | (u64)0xFFFD << 32)
#define HUD_SPR(o) ((HudSprite *)(pkt + (o)))

/* 1 if the officer rides. */
static inline u8 hud_has_mount(u8 *o)
{
    return *(u32 *)(o + 0xC) != 0 ? 1 : 0;
}

#define HUD_RGBAQ(c) ((u64)(c) | (u64)0x3F800000 << 32)

/* The experience needed per officer level (0x00428348) is in this block, at +0x1D28. */
extern u8 g_00426620[];
extern u32 g_00428390[], g_00428394[];

/* The vertices of the experience dial's three parts (at +0x9B0 of the panel packets, 0x90 bytes each). */
typedef struct {
    u8 _0[0x40];
    struct { u64 xyz, uv; } v[5];
} DialPart;

/* The experience of each level, and what an officer of level `lv` needs for the next one. */
typedef struct {
    u8 _0[0x1D28];
    u32 exp[20];
} LevelTables;


static inline u32 exp_for_next(int lv)
{
    if (lv >= 0x13)
        return 100000;
    {
        u32 *cur = &((LevelTables *)g_00426620)->exp[(u8)lv];
        u32 *next = &((LevelTables *)g_00426620)->exp[(u8)(lv + 1)];

        return *next - *cur;
    }
}

/* f_min / f_max as the original has them before a call of the VU0 sine: `.set noreorder`, so that no
 * nop follows. */
#ifndef SW2E_PC
static inline float f_min_a(float a, float b)
{
    float r;

    asm {
        .set noreorder
        min.s r, a, b
        .set reorder
    }
    return r;
}

static inline float f_max_a(float a, float b)
{
    float r;

    asm {
        .set noreorder
        max.s r, a, b
        .set reorder
    }
    return r;
}
#else
#define f_min_a(a, b) f_min(a, b)
#define f_max_a(a, b) f_max(a, b)
#endif

/* Vertex `k` (at most `last`) of the experience dial: 12 steps over a quarter turn. */
#define DIAL_VERTEX(out, k, last) do {                                                         \
        float s_, c_;                                                                           \
        float a_ = 1.5707964f * (float)((k) < (last) ? (k) : (last)) / 12.0f;                   \
                                                                                               \
        a_ = f_min_a(f_max_a(a_, -PI_F), PI_F);                                                 \
        f_sincos(a_, &s_, &c_);                                                                 \
        pos.x = 0.0f + 48.0f - 32.0f * s_;                                                      \
        pos.y = 0.0f + 337.0f + 30.0f * c_;                                                     \
        icon_xyz(out, &pos);                                                                    \
    } while (0)

/* The musou gauge's unit of side `side`. */
#define HUD_UNIT(side) (((HudSettings *)(g_00669D60 + (side) * 0x48))->gauge_unit)

static inline int is_set(u32 v)
{
    int r = v != 0;

    return r;
}

/* 0x0025EE30, 0x1148 bytes, matching. Updates the panel packets `pkt` of the officer record `o` (1-player
 * HUD): mount life bar (from the record at o+0xC), musou gauge blocks, musou bar, life bar with its
 * colour (red under 1/4, yellow under 1/2), the experience dial (filled by experience / the
 * experience needed for the next level), the flashing frame and the musou stock icons. */
void func_0025EE30(u8 *pkt, u8 *o)
{
    float m86;
    float w86;
    int b84;
    float r82;
    int low;
    int b80;
    int x84;
    HudSprite *gauge;
    int mount_v;
    int b82;
    int stocks_ok;
    float max;
    int block_w;
    int x82;
    float need;
    float f;
    int x88;
    IconState *ps;
    int i;
    int full;
    int blocks;
    int none;
    int x;
    u32 officer;
    float old;
    int count;
    int red;
    int x86;
    float w80;
    int mount_w;
    int x80;
    int k;
    int stock;
    int n;
    int gauge_ok;
    IconVec pos;
    int alpha;
    HudSprite *s;
    int yellow;
    float r88;
    HudStats *st;
    float l80;
    int side;
    enum { STOCK_LINE = 0x16B } line;

    if (*(u32 *)(o + 0xB8) & 4)
        side = 0;
    else if (*(u32 *)(o + 0xB8) & 8)
        side = 1;
#ifdef SW2E_PC
    else
        side = 0;               /* the original leaves it unset */
#endif
    officer = *(u32 *)(g_00669D60 + side * 0x48 + 0x88);
    ps = &g_00732220.icon[side];
    if (is_set(*(u32 *)(o + 0xC))) {
        u8 *m = (u8 *)PS2_PTR(*(u32 *)(o + 0xC));
        float mmax = (float)*(short *)(m + 0x80);
        float r = mmax / 460.0f;

        mount_w = (int)(250.0f * r);
        mount_v = (int)(250.0f * (r * ((float)*(short *)(m + 0x82) / mmax)));
    } else {
        mount_w = 0;
        mount_v = 0;
    }
    st = (HudStats *)(o + 0x80);
    blocks = st->gauge_max / HUD_UNIT(side);
    max = (float)st->life_max;
    w80 = max / 460.0f;
    l80 = 250.0f * w80;
    old = (float)st->life_old;
    x80 = (int)l80;
    r82 = (float)st->life / max;
    x84 = (int)(l80 * old / max);
    x82 = (int)(250.0f * (w80 * r82));
    block_w = (int)(250.0f * ((float)HUD_UNIT(side) / 460.0f));
    m86 = (float)st->gauge_max;
    w86 = m86 / 460.0f;
    x86 = (int)(250.0f * w86);
    r88 = (float)st->gauge / m86;
    x88 = (int)(250.0f * (w86 * r88));

    /* the mount's life bar */
    if (mount_w > 0) {
        s = HUD_SPR(0x5A0);
        s->xyz0 = HUD_XYZ(0x3F, 379);
        s->xyz1 = HUD_XYZ(0x57, 379 + 14);
        s = HUD_SPR(0x5F0);
        s->xyz0 = HUD_XYZ(0x57, 379);
        n = mount_w + 0x57;
        s->xyz1 = HUD_XYZ(n, 379 + 14);
        s = HUD_SPR(0x640);
        s->xyz0 = HUD_XYZ(n, 379);
        s->xyz1 = HUD_XYZ(n + 0x20, 379 + 14);
        s = HUD_SPR(0x2D0);
        s->xyz0 = HUD_XYZ(0x57, 382);
        s->xyz1 = HUD_XYZ(mount_w + 0x5B, 382 + 5);
        s = HUD_SPR(0x410);
        s->xyz0 = HUD_XYZ(0x57, 382);
        s->xyz1 = HUD_XYZ(mount_v + 0x57, 382 + 5);
        s->rgbaq = HUD_RGBAQ(0x8008386B);
    } else {
        HUD_SPR(0x5A0)->xyz0 = 0;
        HUD_SPR(0x5A0)->xyz1 = 0;
        HUD_SPR(0x5F0)->xyz0 = 0;
        HUD_SPR(0x5F0)->xyz1 = 0;
        HUD_SPR(0x640)->xyz0 = 0;
        HUD_SPR(0x640)->xyz1 = 0;
        HUD_SPR(0x2D0)->xyz0 = 0;
        HUD_SPR(0x2D0)->xyz1 = 0;
        HUD_SPR(0x410)->xyz0 = 0;
        HUD_SPR(0x410)->xyz1 = 0;
    }

    /* the separators of the musou gauge's blocks */
    for (i = 0; i < 2; i++) {
        s = (HudSprite *)(pkt + i * 0x50 + 0x500);
        if (blocks <= i) {
            s->xyz0 = 0;
            s->xyz1 = 0;
        } else {
            x = block_w * (i + 1) + 0x53;
            s->xyz0 = HUD_XYZ(x, 409);
            s->xyz1 = HUD_XYZ(x + 8, 409 + 11);
        }
    }

    /* the musou gauge */
    x = x86 + 0x57;
    HUD_SPR(0x6E0)->xyz1 = HUD_XYZ(x, 424);
    s = HUD_SPR(0x730);
    s->xyz0 = HUD_XYZ(x, 406);
    s->xyz1 = HUD_XYZ(x + 0x20, 406 + 18);
    HUD_SPR(0x370)->xyz1 = HUD_XYZ(x + 4, 420);
    x = x88 + 0x57;
    s = HUD_SPR(0x4B0);
    s->xyz1 = HUD_XYZ(x, 420);
    func_0025C160((u8 *)s, st->gauge / HUD_UNIT(side));

    /* the life bar */
    b80 = x80 + 0x57;
    HUD_SPR(0x7E0)->xyz0 = HUD_XYZ(b80, 406);
    HUD_SPR(0x820)->xyz0 = HUD_XYZ(b80, 392);
    HUD_SPR(0x820)->xyz1 = HUD_XYZ(b80 + 0x20, 392 + 14);
    HUD_SPR(0x320)->xyz1 = HUD_XYZ(b80 + 4, 404);
    gauge = HUD_SPR(0x460);
    b82 = x82 + 0x57;
    gauge->xyz1 = HUD_XYZ(b82, 403);
    b84 = x84 + 0x57;
    s = HUD_SPR(0x3C0);
    s->xyz1 = HUD_XYZ(b84, 403);

    /* its colour: red under a quarter (at most 50), yellow under a half (at most 100) */
    yellow = 0;
    red = 0;
    low = st->life < (st->life_max / 4 < 50 ? st->life_max / 4 : 50);
    if (low) {
        s->rgbaq = HUD_RGBAQ(0x78272560);
        red = 1;
    } else {
        low = st->life < (st->life_max / 2 < 100 ? st->life_max / 2 : 100);
        if (low) {
            s->rgbaq = HUD_RGBAQ(0x781E5069);
            yellow = 1;
        } else {
            s->rgbaq = HUD_RGBAQ(0x78404F26);
        }
    }
    full = 0;
    n = st->life_max;
    if (st->life == n)
        full = 1;
    func_0025BE80((u8 *)gauge, red, yellow, full);

    /* the experience dial */
    f = (float)*(u32 *)(g_00669D60 + side * 0x48 + 0x98);
    if ((u8)func_002F41E0(officer) < 0x13)
        need = (float)exp_for_next((u8)func_002F41E0(officer));
    else
        need = (float)((g_00428394[0] - g_00428390[0]) >> 1);
    count = (int)(12.0f * (f / need));
    k = 0;
    pos.z = 1.0f;
    pos.w = 0.0f;
    for (i = 0; i < 3; i++) {
        DialPart *d = (DialPart *)(pkt + i * 0x90 + 0x9B0);

        DIAL_VERTEX(&d->v[0].xyz, k, count);
        k++;
        DIAL_VERTEX(&d->v[1].xyz, k, count);
        k++;
        DIAL_VERTEX(&d->v[2].xyz, k, count);
        k++;
        DIAL_VERTEX(&d->v[3].xyz, k, count);
        k++;
        DIAL_VERTEX(&d->v[4].xyz, k, count);
    }

    /* the frame's flash: grows while one of the 4 flags is set, shrinks otherwise */
    none = 1;
    for (i = 0; i < 4; i++) {
        if (ps->shown[i] != 0)
            none = 0;
    }
    if (none) {
        ps->flash = (ps->flash > 1 ? ps->flash : 1) - 1;
        alpha = 0;
    } else {
        ps->flash = ps->flash + 1 > 20 ? 20 : ps->flash + 1;
        alpha = (ps->flash << 7) / 10;
        alpha = alpha > 0x80 ? 0x80 : alpha;
    }
    f = 16.0f * f_cos(1.5707964f * (float)ps->flash / 20.0f);
    func_0025AD70(side, pkt, (int)-f, (int)f, alpha);

    /* the musou stocks */
    stock = st->gauge / HUD_UNIT(side);
    x = 0x44;
    stocks_ok = func_0025C850(pkt, blocks, side, x, 0x16B);
    gauge_ok = func_0025C3C0(pkt, stock, side, x, 0x16B);
    for (i = 0; blocks > i; i++) {
        s = (HudSprite *)(pkt + i * 0x50 + 0x8C0);
        gauge = (HudSprite *)(pkt + i * 0x50 + 0x8C0);
        if (stocks_ok != 0 || blocks - 1 != i) {
            if (gauge_ok == 0 && stock == i + 1) {
                gauge->tex0 = func_00106C90(g_0068F0F0[0], 0x3F40);
                func_0025C750((u8 *)gauge);
            } else if (i + 1 < stock) {
                gauge->tex0 = func_00106C90(g_0068F0F0[0], 0x3F40);
                func_0025C750((u8 *)gauge);
            } else {
                gauge->tex0 = func_00106C90(g_0068F0F0[0], 0x3F41);
                gauge->rgbaq = HUD_RGBAQ(0x80808080);
            }
            line = STOCK_LINE;
            gauge->xyz0 = HUD_XYZ(x, HUD_LINE(line));
            line = STOCK_LINE;
            gauge->xyz1 = HUD_XYZ(x + 16, HUD_LINE(line) + 18);
            x += 14;
        }
    }
}

/* 0x00261470, 0xCB8 bytes, matching. The same for the 2-player layout (the second player's panel
 * is 0xC0 lines lower): the packets `pkt` of the officer record `o`. */
void func_00261470(u8 *pkt, u8 *o)
{
    int sep_x;
    int sep;
    HudStats *st;
    short *unit;
    HudSprite *s;
    HudSprite *s2;
    HudSprite *gauge;
    int blocks;
    int block_w;
    float w86;
    int icon_x;
    int x;
    int full;
    int n;
    int low;
    int mount_v;
    int mount_w;
    int x80;
    int stocks_ok;
    int red;
    int side;
    int stock;
    int top;
    int x84;
    int x86;
    int x88;
    int x82;
    int x0;
    int yellow;
    int y;
    float w80;
    float max;
    float old;
    float r82;
    float r88;
    float l80;
    float m86;

    if (*(u32 *)(o + 0xB8) & 4)
        side = 0;
    else if (*(u32 *)(o + 0xB8) & 8)
        side = 1;
#ifdef SW2E_PC
    else
        side = 0;               /* the original leaves it unset */
#endif
    top = side == 0 ? 0 : 0xC0;
    if (hud_has_mount(o)) {
        u8 *m = (u8 *)PS2_PTR(*(u32 *)(o + 0xC));
        float mmax = (float)*(short *)(m + 0x80);
        float r = mmax / 460.0f;

        mount_w = (int)(250.0f * r);
        mount_v = (int)(250.0f * (r * ((float)*(short *)(m + 0x82) / mmax)));
    } else {
        mount_w = 0;
        mount_v = 0;
    }
    st = (HudStats *)(o + 0x80);
    old = (float)st->life_old;
    unit = &((HudSettings *)(g_00669D60 + side * 0x48))->gauge_unit;
    blocks = st->gauge_max / *unit;
    max = (float)st->life_max;
    r82 = (float)st->life / max;
    w80 = max / 460.0f;
    l80 = 250.0f * w80;
    x80 = (int)l80;
    x84 = (int)(l80 * old / max);
    x82 = (int)(250.0f * (w80 * r82));
    block_w = (int)(250.0f * ((float)*unit / 460.0f));
    m86 = (float)st->gauge_max;
    r88 = (float)st->gauge / m86;
    w86 = m86 / 460.0f;
    x = (int)(250.0f * w86);
    x88 = (int)(250.0f * (w86 * r88));

    x0 = 0x10;

    /* the mount's life bar */
    if (mount_w > 0) {
        s = HUD_SPR(0x5A0);
        y = HUD_LINE(top + 0x86);
        s->xyz0 = HUD_XYZ(-8, y);
        s->xyz1 = HUD_XYZ(0x10, y + 14);
        s2 = HUD_SPR(0x5F0);
        s2->xyz0 = HUD_XYZ(0x10, y);
        n = mount_w + x0;
        s2->xyz1 = HUD_XYZ(n, y + 14);
        s = HUD_SPR(0x640);
        s->xyz0 = HUD_XYZ(n, y);
        s->xyz1 = HUD_XYZ(n + 0x20, y + 14);
        s = HUD_SPR(0x2D0);
        y = HUD_LINE(top + 0x88);
        s->xyz0 = HUD_XYZ(0x10, y);
        s->xyz1 = HUD_XYZ(mount_w + 0x14, y + 5);
        s = HUD_SPR(0x410);
        s->xyz0 = HUD_XYZ(0x10, y);
        s->xyz1 = HUD_XYZ(mount_v + 0x10, y + 4);
        s->rgbaq = HUD_RGBAQ(0x8008386B);
    } else {
        HUD_SPR(0x5A0)->xyz0 = 0;
        HUD_SPR(0x5A0)->xyz1 = 0;
        HUD_SPR(0x5F0)->xyz0 = 0;
        HUD_SPR(0x5F0)->xyz1 = 0;
        HUD_SPR(0x640)->xyz0 = 0;
        HUD_SPR(0x640)->xyz1 = 0;
        HUD_SPR(0x2D0)->xyz0 = 0;
        HUD_SPR(0x2D0)->xyz1 = 0;
        HUD_SPR(0x410)->xyz0 = 0;
        HUD_SPR(0x410)->xyz1 = 0;
    }

    /* the separators of the musou gauge's blocks */
    for (sep = 0; sep < 2; sep++) {
        s = (HudSprite *)(pkt + sep * 0x50 + 0x500);
        if (blocks <= sep) {
            s->xyz0 = 0;
            s->xyz1 = 0;
        } else {
            sep_x = sep * block_w + block_w + 12;
            s->xyz0 = HUD_XYZ(sep_x, HUD_LINE(top + 0x9F));
            s->xyz1 = HUD_XYZ(sep_x + 8, HUD_LINE(top + 0x9F) + 11);
        }
    }

    /* the musou gauge */
    x86 = x + x0;
    s = HUD_SPR(0x6E0);
    s->xyz1 = HUD_XYZ(x86, HUD_LINE(top + 0xA8));
    s = HUD_SPR(0x730);
    y = HUD_LINE(top + 0x9D);
    s->xyz0 = HUD_XYZ(x86, y);
    s->xyz1 = HUD_XYZ(x86 + 0x20, y + 14);
    s = HUD_SPR(0x370);
    s->xyz1 = HUD_XYZ(x86 + 4, HUD_LINE(top + 0xA7));
    x = x88 + x0;
    s = HUD_SPR(0x4B0);
    s->xyz1 = HUD_XYZ(x, HUD_LINE(top + 0xA6));
    func_0025C160((u8 *)s, st->gauge / *unit);

    /* the life bar */
    x = x80 + x0;
    s = HUD_SPR(0x7E0);
    s->xyz0 = HUD_XYZ(x, HUD_LINE(top + 0x9D));
    s2 = HUD_SPR(0x820);
    y = HUD_LINE(top + 0x91);
    s2->xyz0 = HUD_XYZ(x, y);
    s2->xyz1 = HUD_XYZ(x + 0x20, y + 14);
    s = HUD_SPR(0x320);
    s->xyz1 = HUD_XYZ(x + 4, HUD_LINE(top + 0x9B));
    x = x82 + x0;
    gauge = HUD_SPR(0x460);
    gauge->xyz1 = HUD_XYZ(x, HUD_LINE(top + 0x9A));
    x = x84 + x0;
    s = HUD_SPR(0x3C0);
    s->xyz1 = HUD_XYZ(x, HUD_LINE(top + 0x9A));

    /* its colour: red under a quarter (at most 50), yellow under a half (at most 100) */
    red = 0;
    yellow = 0;
    low = st->life < (st->life_max / 4 < 50 ? st->life_max / 4 : 50);
    if (low) {
        s->rgbaq = HUD_RGBAQ(0x78272560);
        red = 1;
    } else {
        low = st->life < (st->life_max / 2 < 100 ? st->life_max / 2 : 100);
        if (low) {
            s->rgbaq = HUD_RGBAQ(0x781E5069);
            yellow = 1;
        } else {
            s->rgbaq = HUD_RGBAQ(0x78404F26);
        }
    }
    full = 0;
    if (st->life == st->life_max)
        full = 1;
    func_0025BE80((u8 *)gauge, red, yellow, full);
    if (mount_w > 0)
        func_0025B880(side, pkt, 0, top - 12);
    else
        func_0025B880(side, pkt, 0, top);

    /* the musou stocks */
    icon_x = 12;
    y = top + 0xA7;
    stock = st->gauge / *unit;
    stocks_ok = func_0025C850(pkt, blocks, side, icon_x, y);
    x = func_0025C3C0(pkt, stock, side, icon_x, y);
    for (n = 0; n < blocks; n++) {
        s2 = (HudSprite *)(pkt + n * 0x50 + 0x8C0);
        if (stocks_ok != 0 || blocks - 1 != n) {
            if (x == 0 && n < stock) {
                s2->tex0 = func_00106C90(g_0068F0F0[0], 0x3F40);
                func_0025C750((u8 *)s2);
            } else {
                s2->tex0 = func_00106C90(g_0068F0F0[0], 0x3F41);
                s2->rgbaq = HUD_RGBAQ(0x80808080);
            }
            s2->xyz0 = HUD_XYZ(icon_x, HUD_LINE(y));
            s2->xyz1 = HUD_XYZ(icon_x + 16, HUD_LINE(y) + 18);
            icon_x += 14;
        }
    }
}
