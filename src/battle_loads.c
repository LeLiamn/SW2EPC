/*
 * battle_loads.c - the battle's own data files (0x0022DEC0-0x0022E274, parts): per player
 * slot, the file of LINKDATA entry 0x8F8 / 0x8F9 / base + stage. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_BATTLE_LOADS_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern u8 g_00669D60[];                  /* the settings */
extern u32 g_0045D4B0[2];                /* (small data) the loaded files (PS2 addresses) */
extern int g_0045CDD0[2];                /* (small data) the first entry of each slot's files */
extern int g_0045D464;                   /* (small data) */
extern char g_0042A398[];                /* the source file name (for the loader's messages) */

#define GAME_MODE (*(int *)(g_00669D60 + 0x58))
#define STAGE (*(int *)(g_00669D60 + 0x60))

/* 0x0022DEC0, 0x154 bytes, matching. Loads slot `k`'s file: slot 1 entry 0x8F9 in modes 5 / 6 of
 * g_0045D464 (else none); in game mode 3 entry 0x8F8; else its first entry + `stage`. */
void func_0022DEC0(u32 k, int stage)
{
    int m = g_0045D464;

    if (k == 1) {
        if (m == 5)
            g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, 0x8F9, 0, 0, 0, 0, g_0042A398, 0x12B));
        else if (g_0045D464 == 6)
            g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, 0x8F9, 0, 0, 0, 0, g_0042A398, 0x12F));
        else
            g_0045D4B0[k] = 0;
    } else if (GAME_MODE == 3) {
        g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, 0x8F8, 0, 0, 0, 0, g_0042A398, 0x13D));
    } else {
        g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, stage + g_0045CDD0[k], 0, 0, 0, 0, g_0042A398,
                                               0x143));
    }
}

/* 0x0022E150, 0x128 bytes, matching. Loads both slots' files for the stage (scenario record 0x54 in game
 * mode 2, 0x55 in mode 3, else the stage's; its +2 halfword), not in game mode 2. */
void func_0022E150(void)
{
    int s;
    int stage;
    u32 k;

    if (((int *)g_00669D60)[0x16] == 2)
        s = ((int *)(g_00669D60 + 0x60))[*(int *)(g_00669D60 + 0x238) % 5];
    else
        s = STAGE;
    if (GAME_MODE == 2)
        s = 0x54;
    else if (GAME_MODE == 3)
        s = 0x55;
    stage = *(u16 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA694)) + s * 100 + 2);
    if (GAME_MODE == 3)
        func_00103000(1);
    else
        func_00103000(0);
    if (GAME_MODE != 2) {
        for (k = 0; k < 2; k++) {
            g_0045D4B0[k] = 0;
            func_0022DEC0(k, stage);
        }
    }
    func_00103000(1);
}

extern u32 g_0045CDC0[2];                /* (small data) each slot file's texture base */
extern u32 g_0045CDC8[2];                /* (small data) each slot file's CLUT (in fours) */
extern u64 g_0074B250[2];                /* the slots' TEX0 values */
extern u64 g_0040C698[], g_0040C6A0[], g_0040C6A8[];
extern int g_0040E780[0x12], g_0040E860[0x12];        /* sprite set A: x, y per sprite */
extern int g_0040E7D0[2][0x12], g_0040E8B0[2][0x12];  /* sprite sets B: x, y per sprite */

#define SPAD_YDIV (*(int *)PS2_PTR(0x70000154))       /* (scratchpad) the frame's line step */
#define P32(b, o) (*(u32 *)((b) + (o)))

/* 0x0022E020, 0x68 bytes, matching. Uploads slot `k`'s texture file; its TEX0 into g_0074B250[k]. */
void func_0022E020(u32 k)
{
    g_0074B250[k] = func_00107440((u8 *)PS2_PTR(g_0045D4B0[k]), g_0045CDC0[k],
                                  g_0045CDC8[k] * 4 + 0x3CE0);
}

float fabsf(float x);
float func_00136E00(float y, float x);   /* atan2f */
extern float g_0045D468[1];              /* (small data) the fog ratio */
extern int g_0045D470;                   /* (small data) the background's fog switch (0 / 2) */
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;              /* (small data) the camera */
#define CAM ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#define CAM g_0045D2C0
#endif
#define CAMF(o) (*(float *)(CAM + (o)))
#define SPAD_PLAYER (*(int *)PS2_PTR(0x70000150))     /* (scratchpad) the player drawn */
#define SPAD_PACKET (*(u32 *)PS2_PTR(0x70000158))     /* (scratchpad) the packet pointer */

/* 0x0022E090, 0xB8 bytes, matching. The camera's view direction (target +0x1D0 minus eye +0x1C0) as a
 * yaw (`yaw`, VU0 0x30 of x, z) and a pitch (`pitch`, minus the angle of y over the ground
 * length). */
void func_0022E090(float *yaw, float *pitch)
{
    float d[4];

    v4_sub(d, CAM + 0x1D0, CAM + 0x1C0);
    *pitch = -1.0f * func_00136E00(d[1], v_sqrt(d[0] * d[0] + d[2] * d[2]));
    *yaw = f_angle(d[0], d[2]);
}

/* The absolute value (inline assembly in the original). */
#ifndef SW2E_PC
static inline float bits_abs(float a)
{
    float r;

    asm {
        .set noreorder
        mfc1 $10, a
        lui $9, 0x7FFF
        ori $9, $9, 0xFFFF
        and $10, $10, $9
        mtc1 $10, r
        .set reorder
    }
    return r;
}
#else
#define bits_abs(a) fabsf(a)
#endif

/* Angle `a` within a turn, then within half a turn. */
static inline float wrap_turns(float a)
{
    if (bits_abs(a) > 6.2831855f)
        a = a - 6.2831855f * (float)(int)(a / 6.2831855f);
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}

/* A DMA tag with its VIF codes, then a GS register's value and number, at the packet's end `p`; the
 * new end. (Matching needs inline functions and the cast
 * of the second one: they keep the packet pointer in one register.) */
static inline u32 *put_tag(u32 *p, u32 a, u32 b, u32 c, u32 d)
{
    *p++ = a;
    *p++ = b;
    *p++ = c;
    *p++ = d;
    return p;
}
static inline u64 *put_gs(u64 *p, u64 v, u64 r)
{
    *p++ = v;
    *p++ = r;
    return p;
}

/* A GIF tag or A+D pair, and the packets of the two sprite sets. */
typedef struct { u64 v, a; } GsPair;
typedef struct { float s, t, q; int pad; int rgba[4]; int xyz[4]; } SeasonSpr;
typedef struct { GsPair tag, tex, prim; SeasonSpr s[0x12]; } SeasonPk;
typedef struct { int rgba[4]; int xyz[4]; } SeasonBox;
typedef struct { GsPair tag; SeasonBox s[0x12]; } SeasonBoxPk;
typedef struct { SeasonBoxPk p[2]; } SeasonBoxes;
extern GsPair g_0074A1C0[], g_0074A1D0[], g_0074A1E0[];
extern SeasonPk g_0074AB30[2];

typedef struct { int s, t; } SkyST;

/* 0x0022E5D0, 0x6F4 bytes, matching. Draws the sky background of the player being drawn (not in game
 * mode 2): its fog switch (settings +0x200 bits 0x100000 / 2), the TEST / CLAMP header
 * (0x0074A1C0, z writes off), then the strip of 18 textured vertices (0x0074AB30 + player *
 * 0x390): their texture coordinates follow the camera (the strip x -64..64 by 16, y +-59.136,
 * turned by the camera's roll; u by the view angle +0x224 and the yaw * 4, v by where the
 * horizon 60000 ahead lands on screen), their fog by the fog ratio; texture by 0x002185B0(7),
 * then z writes back on. */
void func_0022E5D0(void)
{
    float yaw, pitch, turn[4][4], v[18][4], at[4], dir[4], *p;
    SeasonPk *sky = &g_0074AB30[SPAD_PLAYER];
    u32 *pk = (u32 *)PS2_PTR(SPAD_PACKET);
    float h = func_00100FD0(), u0, v0, a;
    SeasonSpr *spr;
    int fog;
    u32 i;
    u8 *rgb, *eye;

    if (GAME_MODE == 2)
        return;
    if (*(u32 *)(g_00669D60 + 0x200) & 0x100000)
        g_0045D470 = 2;
    else if (*(u32 *)(g_00669D60 + 0x200) & 2)
        g_0045D470 = 2;
    else
        g_0045D470 = 0;

    /* z writes off */
    pk = put_tag(pk, 0x30000003, PS2_ADDR(g_0074A1C0), 0x13000000, 0x51000003);
    pk = put_tag(pk, 0x10000002, 0, 0x11000000, 0x50000002);
    pk = (u32 *)put_gs((u64 *)pk, 0x1000000000008001ULL, 0xE);
    pk = (u32 *)put_gs((u64 *)pk, (u64)(u32)func_00100FE0() | 0x13A000000ULL, 0x4E);

    /* the strip's corners */
    func_0022E090(&yaw, &pitch);
    p = v[0];
    for (i = 0; i < 18; i++, p += 4)
        v4_copy(p, (float *)PS2_PTR(0x700000C0));
    v[0][0] = v[1][0] = -64.0f;
    p = v[2];
    for (i = 2; i < 18; i++, p += 4)
        p[0] = 16.0f + v[i - 2][0];
    a = wrap_turns(4.0f * yaw);
    a /= 3.1415927f;
    u0 = 0.5f * a + 0.5f;

    /* where the horizon ahead is on the screen */
    eye = CAM + 0x1C0;
    v4_copy(at, eye);
    v4_sub(dir, CAM + 0x1D0, eye);
    dir[1] = 0.0f;
    v4_normal(dir, dir);
    v4_scale(dir, dir, 30000.0f);
    v4_add(at, dir, dir);               /* (the original adds the vector to itself) */
    m4_apply(at, CAM + 0x100, at);
    v4_div(at, at, at[3]);
    v0 = 1.0f - (at[1] - (2048.0f - 0.5f * h)) / h;
    p = v[2];
    v[0][1] = -59.136f;
    v[1][1] = 59.136f;
    for (i = 2; i < 18; i++, p += 4)
        p[1] = v[i - 2][1];

    /* the texture coordinates */
    m4_turn_z(turn, (float *)PS2_PTR(0x70000000), -1.0f * CAMF(0x220));
    p = v[0];
    spr = sky->s;
    for (i = 0; i < 18; i++, p += 4, spr++) {
        m4_apply(p, turn, p);
        p[0] *= CAMF(0x224) / 0.2617994f;
        p[0] /= 256.0f;
        p[1] /= 128.0f;
        p[0] += u0;
        p[1] += v0;
        ((int *)spr)[0] = ((int *)p)[0];
        ((int *)spr)[1] = ((int *)p)[1];
    }

    /* the fog */
    a = g_0045D468[0];
    rgb = (u8 *)PS2_PTR(func_002185B0(7, 0));
    fog = (int)f_max(0.0f, f_min(255.0f, 255.0f * (1.0f - a)));
    sky->s[1].xyz[3] = sky->s[0].xyz[3] = fog << 4;
    for (i = 0; i < 18; i += 2) {
        sky->s[i].xyz[3] = sky->s[0].xyz[3];
        sky->s[i + 1].xyz[3] = sky->s[1].xyz[3];
    }

    pk = put_tag(pk, 0x10000002, 0, 0x11000000, 0x50000002);
    pk = (u32 *)put_gs((u64 *)pk, 0x1000000000008001ULL, 0xE);
    pk = (u32 *)put_gs((u64 *)pk, (u64)rgb[0] | (u64)rgb[1] << 8 | (u64)rgb[2] << 16, 0x3D);
    pk = put_tag(pk, 0x30000039, PS2_ADDR(sky), 0x13000000, 0x51000039);

    /* z writes on */
    pk = put_tag(pk, 0x10000002, 0, 0x11000000, 0x50000002);
    pk = (u32 *)put_gs((u64 *)pk, 0x1000000000008001ULL, 0xE);
    pk = (u32 *)put_gs((u64 *)pk, (u64)(u32)func_00100FE0() | 0x3A000000, 0x4E);
    SPAD_PACKET = PS2_ADDR(pk);
    func_001C9870(0);
}

/* 0x0022EF00, 0x8C bytes, matching. Frees the slot files still loaded (heap 1 in game mode 3, else 0),
 * then heap 1 in use again. */
void func_0022EF00(void)
{
    u32 k;

    if (GAME_MODE == 3)
        func_00103000(1);
    else
        func_00103000(0);
    for (k = 0; k < 2; k++) {
        if (g_0045D4B0[k] != 0) {
            func_00102EC0((u8 *)PS2_PTR(g_0045D4B0[k]));
            g_0045D4B0[k] = 0;
        }
    }
    func_00103000(1);
}

extern SeasonBoxes g_0074A1F0[2];

/* 0x0022E280, 0x348 bytes, matching. Uploads both slots' textures (a default TEX0 for a missing one; the
 * files are freed but in game mode 3), then builds the GS packets that draw them: a TEST /
 * CLAMP header (0x0074A1C0), two sets of 18 textured sprites (0x0074AB30, with the first
 * texture) and two times two sets of 18 untextured ones (0x0074A1F0), screen positions from
 * the tables (y scaled by the frame's line step). Not in game mode 2. */
void func_0022E280(void)
{
    u64 tex;
    u32 m, k, j, i;

    func_00103000(0);
    if (GAME_MODE != 2) {
        for (k = 0; k < 2; k++) {
            if (g_0045D4B0[k] != 0) {
                func_0022E020(k);
                if (GAME_MODE != 3) {
                    func_00102EC0((u8 *)PS2_PTR(g_0045D4B0[k]));
                    g_0045D4B0[k] = 0;
                }
            } else {
                g_0074B250[k] = 0x2000000621311320ULL;
            }
        }
        tex = g_0074B250[1];
        g_0040C698[0] = tex;
        g_0040C6A0[0] = tex;
        g_0040C6A8[0] = tex;
        {
            u64 *p = (u64 *)g_0074A1C0;

            *p++ = 0x1000000000008002ULL;
            *p = 0xE;
        }
        {
            u64 *p = (u64 *)g_0074A1D0;

            *p++ = 0x30003;
            *p = 0x47;
        }
        {
            u64 *p = (u64 *)g_0074A1E0;

            *p++ = 4;
            *p = 8;
        }
        for (m = 0; m < 2; m++) {
            SeasonPk *p = &g_0074AB30[m];

            p->tag.v = 0x1000000000000001ULL;
            p->tag.a = 0xE;
            p->tex.v = g_0074B250[0];
            p->tex.a = 6;
            p->prim.v = 0x301E400000008012ULL;
            p->prim.a = 0x412;
            for (i = 0; i < 0x12; i++) {
                p->s[i].rgba[0] = 0x80;
                p->s[i].rgba[1] = 0x80;
                p->s[i].rgba[2] = 0x80;
                p->s[i].rgba[3] = 0x80;
                p->s[i].s = 0.0f;
                p->s[i].t = 0.0f;
                p->s[i].q = 1.0f;
                p->s[i].pad = 0;
                p->s[i].xyz[0] = g_0040E780[i] * 0x10 + 0x7000;
                p->s[i].xyz[1] = (g_0040E860[i] * 0x10 - 0xE00) / SPAD_YDIV + 0x7FFF + 1;
                p->s[i].xyz[2] = 0;
                p->s[i].xyz[3] = 0xFF0;
            }
        }
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                SeasonBoxPk *p = &g_0074A1F0[j].p[k];

                p->tag.v = 0x2016400000008012ULL;
                p->tag.a = 0x41;
                for (i = 0; i < 0x12; i++) {
                    p->s[i].rgba[0] = 0x80;
                    p->s[i].rgba[1] = 0x80;
                    p->s[i].rgba[2] = 0x80;
                    p->s[i].rgba[3] = 0x80;
                    p->s[i].xyz[0] = g_0040E7D0[j][i] * 0x10 + 0x7000;
                    p->s[i].xyz[1] = (g_0040E8B0[j][i] * 0x10 - 0xE00) / SPAD_YDIV + 0x7FFF + 1;
                    p->s[i].xyz[2] = 0;
                    p->s[i].xyz[3] = 0;
                }
            }
        }
    }
    func_00103000(1);
}
