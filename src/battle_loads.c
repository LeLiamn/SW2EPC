/*
 * battle_loads.c - the battle's own data files (0x0022DEC0-0x0022E274, parts): per player
 * slot, the file of LINKDATA entry 0x8F8 / 0x8F9 / base + stage. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_BATTLE_LOADS_C
#include "sw2e_mem.h"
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

float sqrtf(float x), cosf(float x), sinf(float x), fabsf(float x);
float func_00136E00(float y, float x);   /* atan2f */
float vu0_angle(float x, float z);       /* VU0 micro subroutine 0x30 */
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

/* 0x0022E090, 0xB8 bytes. The camera's view direction (target +0x1D0 minus eye +0x1C0) as a
 * yaw (`yaw`, VU0 0x30 of x, z) and a pitch (`pitch`, minus the angle of y over the ground
 * length). */
void func_0022E090(float *yaw, float *pitch)
{
    float d[3];
    int c;

    for (c = 0; c < 3; c++)
        d[c] = CAMF(0x1D0 + c * 4) - CAMF(0x1C0 + c * 4);
    *pitch = func_00136E00(d[1], sqrtf(d[2] * d[2] + d[0] * d[0])) * -1.0f;
    *yaw = vu0_angle(d[0], d[2]);
}

/* A turn of matrix `m`'s rows about the Z axis (VU0 micro subroutine 0x80, assumed). */
static void rot_z(float *m, float a)
{
    float c = cosf(a), s = sinf(a);
    int i;

    for (i = 0; i < 4; i++) {
        float x = m[i * 4], y = m[i * 4 + 1];

        m[i * 4] = x * c - y * s;
        m[i * 4 + 1] = x * s + y * c;
    }
}

/* 0x0022E5D0, 0x6F4 bytes. Draws the sky background of the player being drawn (not in game
 * mode 2): its fog switch (settings +0x200 bits 0x100000 / 2), the TEST / CLAMP header
 * (0x0074A1C0, z writes off), then the strip of 18 textured vertices (0x0074AB30 + player *
 * 0x390): their texture coordinates follow the camera (the strip x -64..64 by 16, y +-59.136,
 * turned by the camera's roll; u by the view angle +0x224 and the yaw * 4, v by where the
 * horizon 60000 ahead lands on screen), their fog by the fog ratio; texture by 0x002185B0(7),
 * then z writes back on. */
void func_0022E5D0(void)
{
    u32 *pk = (u32 *)PS2_PTR(SPAD_PACKET);
    u8 *s0 = (u8 *)PS2_PTR(0x0074AB30 + SPAD_PLAYER * 0x390);
    float h = func_00100FD0(), yaw, pitch, u0, v0, a, v[0x12][4], m[16], d[4], p[4];
    u32 i;
    int c, fog;
    u8 *tex;

    if (GAME_MODE == 2)
        return;
    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0)
        g_0045D470 = 2;
    else if ((*(u32 *)(g_00669D60 + 0x200) & 2) != 0)
        g_0045D470 = 2;
    else
        g_0045D470 = 0;
    pk[0] = 0x30000003;
    pk[1] = 0x0074A1C0;
    pk[2] = 0x13000000;
    pk[3] = 0x51000003;
    pk[4] = 0x10000002;
    pk[5] = 0;
    pk[6] = 0x11000000;
    pk[7] = 0x50000002;
    *(u64 *)(pk + 8) = 0x1000000000008001ULL;
    *(u64 *)(pk + 10) = 0xE;
    *(u64 *)(pk + 12) = (u64)(u32)func_00100FE0() | 0x13A000000ULL;
    *(u64 *)(pk + 14) = 0x4E;
    func_0022E090(&yaw, &pitch);
    for (i = 0; i < 0x12; i++)
        for (c = 0; c < 4; c++)
            v[i][c] = ((float *)PS2_PTR(0x700000C0))[c];
    v[1][0] = -64.0f;
    v[0][0] = -64.0f;
    for (i = 2; i < 0x12; i++)
        v[i][0] = v[i - 2][0] + 16.0f;
    a = yaw * 4.0f;
    if (fabsf(a) > 6.2831855f)
        a = (0.0f + a) - 6.2831855f * (float)(int)(a / 6.2831855f);
    if (3.1415927f < a)
        a = a - 6.2831855f;
    else if (!(-3.1415927f < a))
        a = 6.2831855f + a;
    u0 = 0.5f + 0.5f * (a / 3.1415927f);
    for (c = 0; c < 3; c++)
        d[c] = CAMF(0x1D0 + c * 4) - CAMF(0x1C0 + c * 4);
    d[1] = 0.0f;
    {
        float q = 1.0f / SW2E_NZ(sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));

        for (c = 0; c < 3; c++)
            d[c] = d[c] * q;
        d[3] = 0.0f;
    }
    for (c = 0; c < 4; c++)
        d[c] = d[c] * 30000.0f;
    for (c = 0; c < 4; c++)                 /* (the original adds the vector to itself) */
        p[c] = d[c] + d[c];
    {
        float *mv = (float *)(CAM + 0x100), t[4];

        for (c = 0; c < 4; c++)
            t[c] = mv[c] * p[0] + mv[4 + c] * p[1] + mv[8 + c] * p[2] + mv[12 + c] * p[3];
        for (c = 0; c < 4; c++)
            p[c] = t[c] * (1.0f / t[3]);
    }
    v[0][1] = -59.136f;
    v[1][1] = 59.136f;
    v0 = 1.0f - (p[1] - (2048.0f - 0.5f * h)) / h;
    for (i = 2; i < 0x12; i++)
        v[i][1] = v[i - 2][1];
    for (c = 0; c < 16; c++)
        m[c] = ((float *)PS2_PTR(0x70000000))[c];
    rot_z(m, -1.0f * CAMF(0x220));
    for (i = 0; i < 0x12; i++) {
        float t[4];
        u8 *st = s0 + 0x30 + i * 0x30;

        for (c = 0; c < 4; c++)
            t[c] = m[c] * v[i][0] + m[4 + c] * v[i][1] + m[8 + c] * v[i][2] + m[12 + c] * v[i][3];
        t[0] = t[0] * (CAMF(0x224) / 0.2617994f);
        t[0] = t[0] / 256.0f;
        t[1] = t[1] / 128.0f;
        t[0] = t[0] + u0;
        t[1] = t[1] + v0;
        *(float *)st = t[0];
        *(float *)(st + 4) = t[1];
    }
    a = g_0045D468[0];
    tex = (u8 *)PS2_PTR(func_002185B0(7, 0));
    a = (1.0f - a) * 255.0f;
    a = a < 255.0f ? a : 255.0f;
    a = a > 0.0f ? a : 0.0f;
    fog = (int)a << 4;
    P32(s0, 0x5C) = fog;
    P32(s0, 0x8C) = fog;
    for (i = 0; i < 0x12; i += 2) {
        u8 *q = s0 + i * 0x30;

        P32(q, 0x5C) = P32(s0, 0x5C);
        P32(q, 0x8C) = P32(s0, 0x8C);
    }
    pk[0x10] = 0x10000002;
    pk[0x11] = 0;
    pk[0x12] = 0x11000000;
    pk[0x13] = 0x50000002;
    *(u64 *)(pk + 0x14) = 0x1000000000008001ULL;
    *(u64 *)(pk + 0x16) = 0xE;
    *(u64 *)(pk + 0x18) = (u64)tex[0] | (u64)tex[1] << 8 | (u64)tex[2] << 16;
    *(u64 *)(pk + 0x1A) = 0x3D;
    pk[0x1C] = 0x30000039;
    pk[0x1D] = PS2_ADDR(s0);
    pk[0x1E] = 0x13000000;
    pk[0x1F] = 0x51000039;
    pk[0x20] = 0x10000002;
    pk[0x21] = 0;
    pk[0x22] = 0x11000000;
    pk[0x23] = 0x50000002;
    *(u64 *)(pk + 0x24) = 0x1000000000008001ULL;
    *(u64 *)(pk + 0x26) = 0xE;
    *(u64 *)(pk + 0x28) = (u64)(u32)func_00100FE0() | 0x3A000000;
    *(u64 *)(pk + 0x2A) = 0x4E;
    SPAD_PACKET = PS2_ADDR(pk + 0x2C);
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

/* A GIF tag or A+D pair, and the packets of the two sprite sets. */
typedef struct { u64 v, a; } GsPair;
typedef struct { float s, t, q; int pad; int rgba[4]; int xyz[4]; } SeasonSpr;
typedef struct { GsPair tag, tex, prim; SeasonSpr s[0x12]; } SeasonPk;
typedef struct { int rgba[4]; int xyz[4]; } SeasonBox;
typedef struct { GsPair tag; SeasonBox s[0x12]; } SeasonBoxPk;
typedef struct { SeasonBoxPk p[2]; } SeasonBoxes;
extern GsPair g_0074A1C0[], g_0074A1D0[], g_0074A1E0[];
extern SeasonPk g_0074AB30[2];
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
