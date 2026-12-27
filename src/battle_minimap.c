/*
 * battle_minimap.c - the battle's mini-map (original source file MiniMap.c; its name string is
 * referenced from 0x0020FA70). One state per player, 0x290 bytes from 0x0073DA20.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_BATTLE_MINIMAP_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define MM(p) ((u8 *)PS2_PTR(0x0073DA20 + (p) * 0x290))
#define MMF(p, o) (*(float *)(MM(p) + (o)))
#define MM32(p, o) (*(int *)(MM(p) + (o)))
#define MM8(p, o) (MM(p)[o])
#define SETTING_MODE (*(int *)PS2_PTR(0x00669DB8))     /* 2, 3: special battle views */
#define SETTING_FLAGS (*(u32 *)PS2_PTR(0x00669F60))    /* bit 1: scaled mini-map */
#define STAGE_DATA (*(ps2ptr *)PS2_PTR(0x005BA694))     /* u8 *: the stage records, 100 bytes each */
#define SP_FRAME (*(int *)PS2_PTR(0x70000150))         /* (scratchpad) the frame index */

void func_00212C00(int p);
void func_002136F0(int p);
void func_00210580(int p, int a, int frame);
static void func_002102C0(float r, int p, float *pos);
static void func_0020FFC0(int p, int frame);

typedef struct { u8 f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } MapFlags;

/* A player's mini-map: the fields used here. */
typedef struct {
    u8 unknown_0[8];
    ps2ptr packet[2];                       /* +8 */
    u8 unknown_10[0x230];
    float scale, step;                      /* +0x240, +0x244 */
    float w, h;                             /* +0x248: the map size */
    float x, z;                             /* +0x250: the frame */
    float mid_x, mid_z;                     /* +0x258: the map's middle */
    float unit_x, unit_z;                   /* +0x260: the player's place */
    int icons;                              /* +0x268 */
    int unknown_26C, unknown_270;
    ps2ptr piece;                           /* +0x274: the land pieces' records */
    u8 unknown_278, unknown_279, unknown_27A, unknown_27B, unknown_27C, unknown_27D;
    volatile u8 pieces; u8 unknown_27F;                 /* +0x27E */
    u8 unknown_280, unknown_281, unknown_282;
    MapFlags flags;                         /* +0x283 */
    u8 unknown_284[0xC];
} MiniMap;
/* A land piece: its rectangle on the map and in the texture. */
typedef struct {
    u8 x0, y0, x1, y1;
    u8 u0, v0, u1, v1;
    u8 unknown_8[4];
} MapPiece;
#define PIECE(m, k) (&((MapPiece *)PS2_PTR((m)->piece))[k])
typedef struct {
    int unknown_0;
    ps2ptr stages;                          /* the stage records, 100 bytes each */
    int unknown_8[2];
} StageData;
extern StageData g_005BA690;
extern MiniMap g_0073DA20[2];
extern int g_00669DB8[];                    /* (settings) the game mode; 2, 3: special views */
extern u32 g_00669F60[];                    /* (settings) bit 1: scaled mini-map */

/* The special views: far (flag 6) or near (flag 7). */
static inline void map_view(MapFlags *f, int a, int b)
{
    f->f6 = a;
    f->f7 = b;
}

/* The frame's place: at the right, the second player's lower. */
static inline void map_place(MiniMap *m, int p)
{
    m->step = m->scale / 500.0f;
    m->x = 496.0f - m->w * m->scale * 0.5f - m->w * m->scale * 0.5f;
    m->z = 52.0f + m->h * m->scale * 0.5f + m->h * m->scale * 0.5f;
    if (p == 1)
        m->z += 192.0f;
}

typedef unsigned long long u64;
int func_00100FB0(void);                 /* the screen width */
int func_00100FC0(void);                 /* the screen height */
#define TEX_TABLE (*(u64 *)PS2_PTR(0x0068F0F0))
#define Q(b, o) (*(u64 *)((b) + (o)))

void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */
void func_00210ED0(int p, int big);
void func_002128B0(int p, int frame);
void func_00212790(int p, int cell, int frame);
void func_00211110(int p, int frame);
void func_00211BF0(int p, int a);
void func_00212380(int p, int *mark, u8 *s);
void func_002116F0(int p);
void func_00211FB0(int p, int *mark, u8 *s);

#define UNIT_AT(p) ((u8 *)PS2_PTR(0x00574DE0 + (p) * 0x630))   /* the player's unit */
#define PAD_AT(port) ((u8 *)PS2_PTR(0x00500700 + (port) * 0x88))

/* A sprite of the mini-map's packet: texture `pic` of the common table, its colour and two ST
 * corners (floats, as 0x3F.. pairs). */
static void mm_sprite(u8 *s, int pic, int kind, u64 rgbaq, u64 st0, u64 st1)
{
    if (kind == 0)
        func_00105A30(s, func_00106C90(TEX_TABLE, pic), 1);
    else
        func_001057F0(s, func_00106C90(TEX_TABLE, pic), kind == 2 ? 0 : 1);
    s[1] = s[1] & 0x7F;
    Q(s, 0x20) = rgbaq;
    Q(s, 0x28) = st0;
    Q(s, 0x38) = st1;
    Q(s, 0x30) = 0;
    Q(s, 0x40) = 0;
}

unsigned long long func_001247B0(float x);   /* __fixunssfdi */

#define FT4(v) ((int)((v) * 16.0f))           /* VU0 vftoi4 */
#define MM_XYZ(x, y, z) ((u64)(long long)(FT4(z) >> 4) << 32 | (u64)(long long)FT4(x) | (u64)(long long)FT4(y) << 16)

/* The GS XYZ2 value of the screen point `point` (x and y from the screen's corner, y before the
 * squeeze to half height done by MM_POINT, z the depth). */
static inline u64 mm_point_xyz(const float *point)
{
    int i[4];
    float q[4], *w = q;
    const float *p = point;
    int *o = i;

#ifndef SW2E_PC
    asm {
        .set noreorder
        lq $6, 0(p)
        sq $6, 0(w)
        .set reorder
    }
#else
    v4_copy(w, p);
#endif
    q[0] = q[0] + 1792.0f;
    q[1] = q[1] + 1936.0f;
    q[2] = 65534.0f - q[2];
#ifndef SW2E_PC
    asm {
        .set noreorder
        lqc2 vf1, 0(w)
        vftoi4.xyzw vf2, vf1
        sqc2 vf2, 0(o)
        .set reorder
    }
#else
    v4_ftoi4(o, w);
#endif
    i[2] >>= 4;
    return (long long)i[0] | (long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

static inline float mm_wide(float y) { return 1.1666666f * y; }
static inline float mm_half(float y) { return 0.5f * y; }
/* out = the GS XYZ2 value of the mini-map point `v` (640 x 448 screen, y shown at half height). */
#define MM_POINT(out, v)                                \
    do {                                                \
        float s_[4];                                    \
                                                        \
        v4_copy(s_, v);                                 \
        s_[1] = mm_half(mm_wide(s_[1]));                \
        out = mm_point_xyz(s_);                         \
    } while (0)

#define F_BITS(f) (*(u32 *)&(f))               /* the bits of a float variable */
#define SCISSOR(x0, x1, y0, y1) \
    ((u64)(long long)(y0) << 32 | ((long long)(x0) | (long long)(x1) << 16) | (u64)(long long)(y1) << 48)

/* 0x0020FFC0, 0x2F4 bytes, matching. The land pieces' corners on the map in packet `frame` (+0x360 / +0x370,
 * 0x70 apart): from each record's rectangle (bytes 0-3; x past 0xB9 moved by 0x40) scaled by the
 * map's scale from its corner. */
static void func_0020FFC0(int p, int frame)
{
    MiniMap *m = &g_0073DA20[p];
    u8 *b = (u8 *)PS2_PTR(m->packet[frame]);
    float v[4];
    int i;

    v[2] = 7.0f;
    v[3] = 1.0f;
    for (i = 0; m->pieces > i; i++) {
        int k = m->pieces - i - 1;
        int x0 = PIECE(m, k)->x0, x1 = PIECE(m, k)->x1;

        if (x0 >= 0xBA) {
            x0 += 0x40;
            x1 += 0x40;
        }
        v[0] = m->x + (float)x0 * m->scale;
        v[1] = 1.0f + (m->z - m->scale * (float)(PIECE(m, k)->y1 + 1));
        MM_POINT(Q(b + i * 0x70, 0x360), v);
        v[0] = m->x + (float)(x1 + 1) * m->scale;
        v[1] = 2.0f + (m->z - m->scale * (float)PIECE(m, k)->y0);
        MM_POINT(Q(b + i * 0x70, 0x370), v);
    }
}

/* 0x002102C0, 0x2B4 bytes. The five range circles of player p in this frame's packet (+0x70 the
 * centre, +0x80 nine points each, 0x80 apart): radius r around pos (x, y, depth, q); r <= 0
 * clears them. */
static void func_002102C0(float r, int p, float *pos)
{
    MiniMap *m = &g_0073DA20[p];
    u8 *b = (u8 *)PS2_PTR(m->packet[SP_FRAME]);
    int i, j;

    for (i = 0; i < 5; i++) {
        u64 *c = (u64 *)(b + i * 0x80 + 0x50);

        if (0.0f >= r) {
            c[4] = 0;
            c[6] = 0;
            c[7] = 0;
            c[8] = 0;
            c[9] = 0;
            c[10] = 0;
            c[11] = 0;
            c[12] = 0;
            c[13] = 0;
            c[14] = 0;
        } else {
            float v[4];

            v4_copy(v, pos);
            MM_POINT(c[4], v);
            for (j = 0; j < 9; j++) {
                float sn, cs;

                f_sincos(3.1415927f - 6.2831855f * (float)(j + i * 8) / 40.0f, &sn, &cs);
                v4_copy(v, pos);
                v[0] = v[0] + sn * r;
                v[1] = v[1] + cs * r;
                MM_POINT(c[6 + j], v);
            }
        }
    }
}

/* 0x00210580, 0x8C4 bytes. Places player p's mini-map in packet `frame`: when shown in its corner
 * (`big` 0), the frame sprite around the map (+0x40 / +0x48), the scissor of the scaled view (flag 3
 * of +0x283: a 120-pixel window, the second player's 192 lower) or of the whole screen, the map
 * picture's ST (its size over 256) and corners, then the units and marks (func_002102C0,
 * func_0020FFC0); `big`: the large view frame at x 2188-2288. */
void func_00210580(int p, int big, int frame)
{
    MiniMap *m = &g_0073DA20[p];
    float v[4];
    float s0, t0, s1, t1;

    if (big != 0) {
        u8 *b = (u8 *)PS2_PTR(m->packet[frame]);

        v[0] = 396.0f;
        v[1] = 52.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        if (p == 1)
            v[1] += 192.0f;
        MM_POINT(Q(b, 0x40), v);
        v[0] = 496.0f;
        v[1] = 152.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        if (p == 1)
            v[1] += 192.0f;
        MM_POINT(Q(b, 0x48), v);
        v[0] = 396.0f;                       /* the scissor: x 396-495, y 52-152 */
        v[1] = 496.0f;
        v[2] = 52.0f;
        v[3] = 152.0f;
        if (p == 1) {
            v[2] += 192.0f;
            v[3] += 192.0f;
        }
        Q(b, 0x2E0) = SCISSOR((int)v[0], (int)v[1] - 1, (int)(1.1666666f * (1.0f + 0.5f * v[2])),
                              (int)(1.1666666f * (0.5f * v[3])));
        Q(b, 0x2E8) = 0x41;
    } else {
        u8 *b = (u8 *)PS2_PTR(m->packet[frame]);

        v[0] = m->x;
        v[1] = m->z - m->h * m->scale;
        v[2] = 8.0f;
        v[3] = 0.0f;
        MM_POINT(Q(b, 0x40), v);
        v[0] = m->x + m->w * m->scale;
        v[1] = m->z;
        v[2] = 8.0f;
        v[3] = 0.0f;
        MM_POINT(Q(b, 0x48), v);
        if (m->flags.f3) {
            float top = 52.0f + (p == 1 ? 192.0f : 0.0f);

            Q(b, 0x2E0) = (u64)(long long)(int)(496.0f - 120.0f * m->scale) | 0x1EF0000
                        | (u64)(long long)(int)(1.1666666f * (0.5f * top)) << 32
                        | (u64)(long long)(int)(1.1666666f * (0.5f * (top + 120.0f * m->scale) - 1.0f)) << 48;
            Q(b, 0x2E8) = 0x41;
            Q(b, 0x18E0) = (u64)(long long)(int)(496.0f - 120.0f * m->scale) | 0x1EF0000
                         | (u64)(long long)(int)(1.1666666f * (0.5f * top)) << 32
                         | (u64)(long long)(int)(1.1666666f * (0.5f * (top + 120.0f * m->scale) - 1.0f)) << 48;
            Q(b, 0x18E8) = 0x41;
        } else {
            Q(b, 0x2E0) = (u64)(long long)(func_00100FB0() - 1) << 16 | (u64)(long long)(func_00100FC0() - 1) << 48;
            Q(b, 0x2E8) = 0x41;
            Q(b, 0x18E0) = (u64)(long long)(func_00100FB0() - 1) << 16 | (u64)(long long)(func_00100FC0() - 1) << 48;
            Q(b, 0x18E8) = 0x41;
        }
        s0 = 0.0f;
        t0 = (256.0f - m->h) / 256.0f;
        Q(b, 0x1858) = (u64)F_BITS(s0) | (u64)F_BITS(t0) << 32;
        s1 = m->w / 256.0f;
        t1 = 1.0f;
        Q(b, 0x1868) = (u64)F_BITS(s1) | (u64)F_BITS(t1) << 32;
        v[0] = m->x;
        v[1] = m->z - m->h * m->scale;
        v[2] = 7.0f;
        v[3] = 0.0f;
        MM_POINT(Q(b, 0x1860), v);
        v[0] = m->x + m->w * m->scale;
        v[1] = m->z;
        v[2] = 7.0f;
        v[3] = 0.0f;
        MM_POINT(Q(b, 0x1870), v);
        func_002102C0(0.0f, p, 0);           /* no circles */
        func_0020FFC0(p, frame);
    }
}

/* 0x002116F0, 0x4FC bytes. The large view's map picture around the player (ST corners at +0x1858
 * / +0x1868: the place over 500 within 256, half width 100 / scale / 2; inside a province (flag 4
 * of +0x283) the place starts 32000 further), its screen corners (x 2188-2288, y 52-152, the
 * second player's 192 lower), the scissor, the range circles at (446, 102) and the map's origin. */
void func_002116F0(int p)
{
    MiniMap *m = &g_0073DA20[p];
    float h = 100.0f / m->scale * 0.5f;
    u8 *b = (u8 *)PS2_PTR(m->packet[SP_FRAME]);
    u8 *s = b + 0x1830;
    float u, t, v[4], v2[4];

    if (m->flags.f4) {
        float mid = (m->unit_x - 32000.0f) / 500.0f;
        u32 left, right;

        u = (mid - h) / 256.0f;
        left = F_BITS(u);
        u = (mid + h) / 256.0f;
        right = F_BITS(u);
        t = (256.0f - m->unit_z / 500.0f - h) / 256.0f;
        Q(s, 0x28) = (u64)left | (u64)F_BITS(t) << 32;
        t = (256.0f - m->unit_z / 500.0f + h) / 256.0f;
        Q(s, 0x38) = (u64)right | (u64)F_BITS(t) << 32;
    } else {
        u = (m->unit_x / 500.0f - h) / 256.0f;
        t = (256.0f - m->unit_z / 500.0f - h) / 256.0f;
        Q(s, 0x28) = (u64)F_BITS(u) | (u64)F_BITS(t) << 32;
        u = (m->unit_x / 500.0f + h) / 256.0f;
        t = (256.0f - m->unit_z / 500.0f + h) / 256.0f;
        Q(s, 0x38) = (u64)F_BITS(u) | (u64)F_BITS(t) << 32;
    }
    v[0] = 396.0f;
    v[1] = 52.0f;
    v[2] = 7.0f;
    v[3] = 0.0f;
    if (p == 1)
        v[1] += 192.0f;
    MM_POINT(Q(s, 0x30), v);
    v2[0] = 496.0f;
    v2[1] = 152.0f;
    v2[2] = 7.0f;
    v2[3] = 0.0f;
    if (p == 1)
        v2[1] += 192.0f;
    MM_POINT(Q(s, 0x40), v2);
    Q(b, 0x18E0) = SCISSOR((int)v[0], (int)v2[0] - 1, (int)(1.1666666f * (0.5f * v[1])),
                           (int)(1.1666666f * (0.5f * v2[1] - 1.0f)));
    Q(b, 0x18E8) = 0x41;
    v[0] = 446.0f;
    v[1] = 102.0f;
    v[2] = 8.0f;
    v[3] = 0.0f;
    if (p == 1)
        v[1] += 192.0f;
    func_002102C0(50.0f, p, v);
    m->x = 446.0f - m->unit_x * m->step;
    m->z = 102.0f + m->unit_z * m->step;
    if (p == 1)
        m->z += 192.0f;
    func_0020FFC0(p, SP_FRAME);
}

/* 0x00211FB0, 0x3D0 bytes. Alarm mark `mark` (a countdown from 200, three rings at +4..+0xC, the
 * place at +0x10 / +0x14 as ints) in its three sprites at s: every 20 frames above 50 a ring
 * restarts at 50; each ring grows (32 x its share of 50) and fades; hidden out of the large view's
 * range. */
void func_00211FB0(int p, int *mark, u8 *s)
{
    int left = 200 - mark[0];
    int far = 0, i;
    float k, mx, my;

    if (mark[0] > 0x32 && left % 0x14 == 0)
        mark[(left / 0x14) % 3 + 1] = 0x32;
    if (MM8(p, 0x283) & 1) {
        float r = 50.0f / MMF(p, 0x244);
        float dy = (float)mark[5] - MMF(p, 0x264);
        float dx = (float)mark[4] - MMF(p, 0x260);

        if (r * r <= dx * dx + dy * dy)
            far = 1;
    }
    k = MMF(p, 0x244);
    mx = (float)mark[4] * k + MMF(p, 0x250) + 0.0f;
    mark[0] = mark[0] - 1;
    my = (MMF(p, 0x254) + 0.0f) - (float)mark[5] * k;
    for (i = 0; i < 3; i++, s += 0x50) {
        if (mark[0] == 0) {
            mark[i + 1] = 0;
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        } else if (mark[i + 1] < 1) {
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        } else {
            if (far) {
                Q(s, 0x30) = 0;
                Q(s, 0x40) = 0;
            } else {
                float t = (float)mark[i + 1] / 50.0f, h = t * 32.0f, a;

                Q(s, 0x30) = MM_XYZ((mx - h) + 1792.0f, (my - h) * 1.1666666f * 0.5f + 1936.0f, 65531.0f);
                Q(s, 0x40) = MM_XYZ(mx + h + 1792.0f, (my + h) * 1.1666666f * 0.5f + 1936.0f, 65531.0f);
                a = (1.0f - t) * 108.0f;
                if (2.1474836e+09f <= a)
                    a = a - 2.1474836e+09f;
                Q(s, 0x20) = ((u64)(long long)(int)a & 0xFF) << 24 | 0x3F80000000808080ULL;
            }
            mark[i + 1] = mark[i + 1] - 1;
        }
    }
}

/* 0x00212C00, 0xAE4 bytes. Builds player p's two mini-map packets (one per frame, +8 / +0xC): the
 * register set-up with the scissor of the frame, the background (0x3F2F, 4 corners), the frame
 * (0x3F2E), 0x1AD unit dots, 6 base marks, 8 x 3 and 12 x 3 icons (0x3F2D), 8 gate marks (0x3F30),
 * 0x21 small marks (0x3F32), the closing registers with the full-screen scissor, and the two halves
 * of the title (0x3EED) at the top of its screen half. */
void func_00212C00(int p)
{
    u8 rgb0 = *(u8 *)PS2_PTR(0x00429B0C), rgb1 = *(u8 *)PS2_PTR(0x00429B0D), rgb2 = *(u8 *)PS2_PTR(0x00429B0E);
    u32 rgb = rgb0 | rgb1 << 8 | (u32)rgb2 << 16;
    u32 v = (u32)(((p == 1 ? 0xC0 : 0) + 0x38) * 0x280) / 0x1E0 * 0x1C0 >> 9;
    u32 y0 = (v * 8 + 0x7900) << 16, y1 = ((v + 0x1C) * 8 + 0x7900) << 16;
    int f, i, j;

    MM32(p, 0x268) = 0;
    MM32(p, 0x26C) = 0;
    MM32(p, 0x270) = 0;
    MM8(p, 0x27F) = 0;
    for (f = 0; f < 2; f++) {
        u8 *b = (u8 *)PS2_PTR(MM32(p, 8 + f * 4));
        u8 *s;

        func_001050D0(b + 0x18A0);
        b[0x18A1] = b[0x18A1] & 0x7F;
        Q(b, 0x18B0) = 0x44;
        Q(b, 0x18B8) = 0x43;
        Q(b, 0x18C0) = 0x60;
        Q(b, 0x18C8) = 0x15;
        Q(b, 0x18D0) = 0x5000D;
        Q(b, 0x18D8) = 0x48;
        Q(b, 0x18E0) = (u64)(long long)(int)MMF(p, 0x250) | 0x1E01EF0000ULL
                     | (u64)(long long)(int)((MMF(p, 0x254) * 0.5f - 1.0f) * 1.1666666f) << 48;
        Q(b, 0x18E8) = 0x41;
        s = b + 0xC0C0;
        func_00105A30(s, func_00106C90(TEX_TABLE, 0x3F2F), 1);
        s[1] = s[1] & 0x7F;
        Q(s, 0x20) = 0x3F80000080208020ULL;
        Q(s, 0x28) = 0x3F4100003F0C0000ULL;
        Q(s, 0x38) = 0x3F4100003F140000ULL;
        Q(s, 0x48) = 0x3F5000003F0C0000ULL;
        Q(s, 0x58) = 0x3F5000003F140000ULL;
        Q(s, 0x30) = 0;
        Q(s, 0x40) = 0;
        Q(s, 0x50) = 0;
        Q(s, 0x60) = 0;
        mm_sprite(b + 0xAB30, 0x3F2E, 1, ((u64)0x3F800000 << 32 | rgb) | 0x80000000ULL,
                  0x3F4100003F040000ULL, 0x3F5000003F0C0000ULL);
        for (i = 0; i < 0x1AD; i++)
            mm_sprite(b + 0x22F0 + i * 0x50, 0x3F2E, 1, 0x3F80000080808080ULL, 0x3F4100003F040000ULL,
                      0x3F5000003F0C0000ULL);
        for (i = 0; i < 6; i++)
            mm_sprite(b + 0xA900 + i * 0x50, 0x3F2E, 1, 0x3F80000080804040ULL, 0x3F4100003F040000ULL,
                      0x3F5000003F0C0000ULL);
        for (i = 0; i < 8; i++)
            for (j = 0; j < 3; j++)
                mm_sprite(b + 0xAB80 + i * 0xF0 + j * 0x50, 0x3F2D, 1, 0x3F80000000000000ULL,
                          0x3F4000003EE80000ULL, 0x3F6000003F040000ULL);
        for (i = 0; i < 8; i++)
            mm_sprite(b + 0xB300 + i * 0x50, 0x3F30, 1, 0x3F80000000000000ULL, 0x3F4000003F140000ULL,
                      0x3F5000003F1C0000ULL);
        for (i = 0; i < 0xC; i++)
            for (j = 0; j < 3; j++)
                mm_sprite(b + 0xB580 + i * 0xF0 + j * 0x50, 0x3F2D, 1, 0x3F80000080804040ULL,
                          0x3F4000003EE80000ULL, 0x3F6000003F040000ULL);
        mm_sprite(b + 0xAAE0, 0x3F32, 1, 0x3F80000080808080ULL, 0x3F4000003F248000ULL, 0x3F5000003F2C0000ULL);
        for (i = 0; i < 0x20; i++)
            mm_sprite(b + 0x18F0 + i * 0x50, 0x3F32, 1, 0x3F80000080808080ULL, 0x3F4000003F1C0000ULL,
                      0x3F5000003F240000ULL);
        func_001050D0(b + 0xC130);
        Q(b, 0xC140) = 0x8000000044ULL;
        Q(b, 0xC148) = 0x43;
        Q(b, 0xC150) = 0x5000D;
        Q(b, 0xC158) = 0x48;
        Q(b, 0xC160) = 0x60;
        Q(b, 0xC168) = 0x15;
        Q(b, 0xC170) = (u64)(long long)(func_00100FB0() - 1) << 16 | (u64)(long long)(func_00100FC0() - 1) << 48;
        Q(b, 0xC178) = 0x41;
        s = b + 0xC180;
        func_001057F0(s, func_00106C90(TEX_TABLE, 0x3EED), 0);
        s[1] = s[1] & 0x7F;
        Q(s, 0x20) = 0x3F80000000000000ULL;
        Q(s, 0x28) = 0x9880F08;
        Q(s, 0x38) = 0xB081088;
        Q(s, 0x30) = (u64)0xFFFE << 32 | y0 | 0x87C0;
        Q(s, 0x40) = (u64)0xFFFE << 32 | y1 | 0x8940;
        s = b + 0xC1D0;
        func_001057F0(s, func_00106C90(TEX_TABLE, 0x3EED), 0);
        Q(s, 0x20) = 0x3F80000000000000ULL;
        Q(s, 0x28) = 0x80C88;
        Q(s, 0x38) = 0x3080F08;
        Q(s, 0x30) = (u64)0xFFFE << 32 | y0 | 0x86C0;
        Q(s, 0x40) = (u64)0xFFFE << 32 | y1 | 0x8800;
    }
}

/* 0x002136F0, 0x448 bytes. The map's land pieces for the battlefield (+0x27E pieces, records of
 * 12 bytes at +0x274): from the stage of the settings (0x00669DD4; in mode 2 one of five by
 * 0x00669F98, looked up in 0x00446310 for its piece count 0x00446330 and table 0x00414180; mode 3
 * none; else by stage 0x00445AA0 / 0x004140B0). Each piece's texture register (+0x320: u, v from
 * bytes 4-7, flipped in v, and a size field) and its ST corners (+0x358 / +0x368, 1/256 units), in
 * both packets, last record first. */
void func_002136F0(int p)
{
    int mode = SETTING_MODE, stage, i, f, k, n;

    if (mode == 2)
        stage = *(int *)PS2_PTR(0x00669DD4 + (*(int *)PS2_PTR(0x00669F98) % 5) * 4);
    else
        stage = *(int *)PS2_PTR(0x00669DD4);
    MM8(p, 0x27E) = 0;
    MM32(p, 0x274) = 0;
    if (mode != 3) {
        if (mode == 2) {
            for (i = 0; i < 0x14; i++)
                if ((stage - 0x20) % 0x46 == *(u8 *)PS2_PTR(0x00446310 + i))
                    break;
            if (i < 0x14) {
                MM8(p, 0x27E) = *(u8 *)PS2_PTR(0x00446330 + i);
                MM32(p, 0x274) = *(int *)PS2_PTR(0x00414180 + i * 4);
            }
        } else {
            MM8(p, 0x27E) = stage < 0x27 ? *(u8 *)PS2_PTR(0x00445AA0 + stage) : 0;
            MM32(p, 0x274) = stage < 0x27 ? *(int *)PS2_PTR(0x004140B0 + stage * 4) : 0;
        }
    }
    if (MM8(p, 0x27E) == 0)
        return;
    for (f = 0; f < 2; f++) {
        u8 *b = (u8 *)PS2_PTR(MM32(p, 8 + f * 4));

        for (k = 0; k < MM8(p, 0x27E); k++) {
            u8 *r = (u8 *)PS2_PTR(MM32(p, 0x274) + (MM8(p, 0x27E) - k - 1) * 0xC);
            u8 *s = b + k * 0x70;
            float st[4];
            union { float f; u32 u; } c[4];

            st[0] = (float)r[4];
            st[1] = 256.0f - ((float)r[7] + 1.0f);
            st[2] = 0.9f + (float)r[6];
            st[3] = 0.9f + (256.0f - (float)r[5]);
            Q(s, 0x320) = func_001247B0((float)(int)st[3] - 1.0f) << 34
                        | (u64)(long long)(int)st[1] << 24 | (u64)(long long)(int)st[0] << 4 | 10
                        | (u64)(long long)(int)st[2] << 14;
            Q(s, 0x328) = 9;
            for (n = 0; n < 4; n++)
                c[n].f = st[n] * (1.0f / 256.0f);
            Q(s, 0x358) = (u64)c[0].u | (u64)c[1].u << 32;
            Q(s, 0x368) = (u64)c[2].u | (u64)c[3].u << 32;
        }
    }
}

/* 0x00213B40, 0x3F8 bytes, matching. Sets player p's mini-map up for stage `stage`: flags (+0x283: bit 3 for
 * stage kind 0x0F, the view mode 2 / 3 of the settings), scale (+0x240: 1, func_00210E50 with the
 * setting, 2.4 / 10 in the special modes), the frame position from the map size (+0x248 / +0x24C)
 * at the right (496) and top (52; the second player's 192 lower), two 0xC220-byte buffers (+8,
 * +0xC), then its parts (func_002129B0 ... func_00210580). */
void func_00213B40(int p, int stage)
{
    MiniMap *m = &g_0073DA20[p];
    MapFlags *f, *g;
    u8 *rec;
    int i;

    if (g_00669DB8[0] == 2)
        stage = 0x54;
    else if (g_00669DB8[0] == 3)
        stage = 0x55;
    rec = (u8 *)PS2_PTR(g_005BA690.stages) + stage * 100;
    f = &m->flags;
    m->flags.f3 = 0;
    if (*rec == 0x0F)
        f->f3 = 1;
    if (g_00669F60[0] & 2)
        m->scale = func_00210E50();
    else
        m->scale = 1.0f;
    g = &m->flags;
    m->flags.f4 = 0;
    m->flags.f1 = 0;
    if (m->flags.f1 == 0)
        f->f0 = 0;
    map_view(g, 0, 0);
    g->f5 = 0;
    if (g_00669DB8[0] == 2) {
        map_view(g, 1, 0);
        m->scale = 2.4f;
    } else if (g_00669DB8[0] == 3) {
        map_view(g, 0, 1);
        if (g->f1 == 0)
            f->f0 = 1;
        m->scale = 10.0f;
    }
    map_place(m, p);
    m->mid_x = m->w * 500.0f * 0.5f;
    m->mid_z = m->h * 500.0f * 0.5f;
    m->unit_x = 0.0f;
    m->unit_z = 0.0f;
    m->unknown_278 = 0;
    m->unknown_279 = 0;
    m->unknown_27A = 0;
    m->unknown_27B = 0;
    m->unknown_27C = 0;
    m->unknown_27D = 0;
    m->unknown_280 = 0;
    m->unknown_281 = 0;
    m->unknown_282 = 0;
    for (i = 0; i < 2; i++)
        m->packet[i] = PS2_ADDR(func_00102DB0(0x10, 0xC220));
    func_002129B0(p);
    func_00212C00(p);
    func_00212910(p);
    func_002136F0(p);
    func_00210ED0(p, f->f0 != 0);
    func_00210580(p, f->f0 != 0, SP_FRAME ^ 1);
    f->f5 = 0;
    if ((u32)(g_00669DB8[0] - 2) < 2)
        f->f1 = 1;
}

/* The player arrow's two half sides: (6, 0, 6) turned by -yaw about Y (VU0 0x70 on the identity,
 * then a vector-matrix product). */
static void mm_arrow(float yaw, float *a, float *b)
{
    float m[4][4] = { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 } };
    float v[4] = { 6.0f, 0.0f, 6.0f, 1.0f };
    int i;

    vu0_rot_y(m, -yaw);
    *a = 0.0f;
    *b = 0.0f;
    for (i = 0; i < 4; i++) {
        *a += v[i] * m[i][0];
        *b += v[i] * m[i][2];
    }
}

static u64 mm_arrow_xyz(float x, float y)
{
    return (u64)(long long)((int)x * 0x10 + 0x7000) | (u64)(long long)((int)(y * 1.1666666f) * 8 + 0x7900) << 16 |
           0xFFFC00000000ULL;
}

/* The player's arrow (4 corners at +0xC0F0..+0xC120 of this frame's packet) at map position
 * (x, z) of the field, turned by yaw; the position is kept at +0x260 / +0x264. */
static void mm_player_arrow(int p, float x, float z, float yaw)
{
    u8 *b = (u8 *)PS2_PTR(MM32(p, 8 + SP_FRAME * 4));
    float a, c, mx, my;

    if (((SETTING_FLAGS & 2) == 0 && p == 1) || (MM8(p, 0x283) & 0x20))
        return;
    MMF(p, 0x260) = x;
    MMF(p, 0x264) = z;
    mm_arrow(yaw, &a, &c);
    mx = x * MMF(p, 0x244) + MMF(p, 0x250) + 0.0f;
    my = (MMF(p, 0x254) + 0.0f) - z * MMF(p, 0x244);
    Q(b, 0xC0F0) = mm_arrow_xyz(mx - a, my - c);
    Q(b, 0xC100) = mm_arrow_xyz(mx + c, my - a);
    Q(b, 0xC110) = mm_arrow_xyz(mx - c, my + a);
    Q(b, 0xC120) = mm_arrow_xyz(mx + a, my + c);
}

/* 0x00214040, 0xDB4 bytes. Player p's mini-map for this frame: the map button (the pad button set
 * to function 7 in the settings, or the end of the +0x280 countdown) switches the large view
 * (flag 0 of +0x283; func_00210ED0); the player's arrow, the province under the player (+0x282,
 * from the field cell, 5000 units), the units' layer (func_002128B0, or func_00212790 inside a
 * province), the marks (func_00211110), clears the icon slots, runs the 12 alarm marks
 * (func_00211FB0) and the 8 other marks (func_00212380), then empties the icon count (+0x268) and
 * +0x27F. Without it the icon count grows every frame and the icons run past the packet. */
void func_00214040(int p)
{
    u8 *mm = MM(p);
    u8 *b = (u8 *)PS2_PTR(MM32(p, 8 + SP_FRAME * 4));
    u8 *unit = UNIT_AT(p);
    int pressed = 0, toggled = 0, big;
    float pos[2], x, z, yaw;
    u8 cell[2];
    int i;

    if ((mm[0x283] & 2) == 0) {
        u32 mask = 0, buttons;
        int port = p != 0;

        if (mm[0x283] & 0x20) {
            func_00210580(p, (mm[0x283] & 1) != 0, SP_FRAME);
            mm[0x283] = mm[0x283] & 0xDF;
        }
        for (i = 0; i < 0x10; i++) {
            if (*(u8 *)PS2_PTR(0x00669D8C + p * 0x12 + i) == 7) {
                mask = 1 << i;
                break;
            }
        }
        if ((PAD_AT(port)[0x64] & 1) != 0 && (PAD_AT(port)[0x65] & 1) == 1)
            buttons = *(u16 *)(PAD_AT(port) + 0x4C);
        else
            buttons = 0;
        if ((mask & buttons) == 0) {
            if (mm[0x280] != 0) {
                mm[0x280] = mm[0x280] - 1;
                if (mm[0x280] == 0 && (mm[0x283] & 1) == 0) {
                    pressed = 1;
                    toggled = 1;
                }
            }
        } else {
            mm[0x280] = 0;
            pressed = 1;
            toggled = 1;
        }
    }
    big = toggled;
    if (mm[0x283] & 1)
        big = !pressed;
    Q(b, 0xC0F0) = 0;
    Q(b, 0xC100) = 0;
    Q(b, 0xC110) = 0;
    Q(b, 0xC120) = 0;
    x = *(float *)(unit + 0x90);
    z = *(float *)(unit + 0x98);
    yaw = *(float *)(unit + 0x54);
    func_00191200(pos, unit + 0x90);
    cell[0] = (u8)((int)pos[0] / 5000);
    cell[1] = (u8)((int)pos[1] / 5000);
    mm[0x282] = func_00190D60(cell);
    if (!big)
        mm_player_arrow(p, x, z, yaw);
    else
        mm_player_arrow(p, pos[0], pos[1], yaw);
    if (toggled)
        func_00210ED0(p, big);
    pressed = 0;
    if ((*(u32 *)(func_0035DCD0(p) + 0x80) & 0x4000000) == 0) {
        mm[0x283] = mm[0x283] & 0xEF;
        mm[0x282] = 0;
    } else {
        pressed = 1;
        cell[0] = (u8)((int)pos[0] / 5000);
        cell[1] = (u8)((int)pos[1] / 5000);
        mm[0x282] = func_00190D60(cell);
        if (mm[0x282] == 0)
            mm[0x283] = mm[0x283] & 0xEF;
        else
            mm[0x283] = (mm[0x283] & 0xEF) | 0x10;
    }
    if (!big) {
        func_002128B0(p, SP_FRAME);
        if (mm[0x283] & 8) {
            func_00211BF0(p, 1);
            func_0020FFC0(p, SP_FRAME);
        }
    } else {
        if (pressed)
            func_00212790(p, mm[0x282], SP_FRAME);
        else
            func_002128B0(p, SP_FRAME);
        func_002116F0(p);
    }
    func_00211110(p, SP_FRAME);
    Q(b, 0xAB60) = 0;
    Q(b, 0xAB70) = 0;
    Q(b, 0xAB10) = 0;
    Q(b, 0xAB20) = 0;
    for (i = 0; i < 0x20; i++) {
        Q(b, i * 0x50 + 0x1920) = 0;
        Q(b, i * 0x50 + 0x1930) = 0;
    }
    for (i = 0; i < 8; i++) {
        Q(b, i * 0x50 + 0xB330) = 0;
        Q(b, i * 0x50 + 0xB340) = 0;
    }
    for (i = 0; i < 6; i++) {
        Q(b, i * 0x50 + 0xA930) = 0;
        Q(b, i * 0x50 + 0xA940) = 0;
    }
    for (i = 0; i < 0xC; i++) {
        int *mark = (int *)(mm + i * 0x1C + 0x10);

        if (*mark > 0)
            func_00211FB0(p, mark, b + i * 0xF0 + 0xB580);
    }
    for (i = 0; i < 8; i++) {
        int *mark = (int *)(mm + i * 0x1C + 0x160);

        if (*mark > 0)
            func_00212380(p, mark, b + i * 0xF0 + 0xAB80);
    }
    MM32(p, 0x268) = 0;
    MM8(p, 0x27F) = 0;
}
