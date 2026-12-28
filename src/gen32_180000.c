/*

 * gen32_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra

 * output (access widths from the disassembly) and kept only when they call the same functions as the original and their compiled size is within

 * 40 % of the original (missing arguments read from the original call sites; calls and return values checked against the machine code). Machine-like: to be cleaned up by hand later.

 *

 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the

 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments

 * with a question mark are hypotheses.

 */



typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;



extern u8 g_0072CEB0[0x18];

extern u8 g_0072CFD0[0x18];

extern u8 g_007496F0[0x18];

extern u8 g_00772D30[0x18];

extern u8 g_00780338[0x18];

extern u8 g_007803D8[0x18];

extern u8 g_00794E58[0x18];

extern u8 g_00794F48[0x18];

extern u8 g_00794F70[0x18];

extern u8 g_00794F84[0x18];

extern u8 g_00794FAC[0x18];

extern u8 g_00794FC4[0x18];

#include "sw2e_mem.h"
#include "sw2e_asm.h"

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002D37F0   /* defined with the scale (f12) last */
#endif
#ifndef SW2E_PC
/* (the original's callers here mask the side to a byte, and pass it to 0x0033E460, which ignores it) */
#define SW2E_OWN_PROTO_func_001F17B0
#define func_001F17B0 func_001F17B0_wide
#define func_0033E460 func_0033E460_plain
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_001F17B0
#undef func_0033E460
int func_001F17B0(unsigned char *, unsigned char);
int func_0033E460(int);
#define GROUP_PAUSE(side) func_0033E460(side)
#else
#define GROUP_PAUSE(side) func_0033E460()
#endif

#ifdef SW2E_PC

void sw2e_dbg_log(const char *f, ...);

#endif




/* Ghidra's pseudo-operations, as C. */

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define CONCAT43(a, b) ((u32)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT13(a, b) ((u32)(u8)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT12(a, b) ((u32)(u8)(a) << 16 | (u16)(b))

#define CONCAT44(a, b) ((unsigned long long)(u32)(a) << 32 | (u32)(b))

#define CONCAT11(a, b) ((u16)((u8)(a) << 8 | (u8)(b)))

#define U24(p) (*(u8 *)(p) | *(u8 *)((u8 *)(p) + 1) << 8 | *(u8 *)((u8 *)(p) + 2) << 16)





#define true 1

#define false 0



extern u8 g_003FC870[0x4];

extern u8 g_003FCAF0[0x4];

extern u8 g_004066F0[0x4];

extern u8 g_0040DED0[0x4];

extern u8 g_004106C0[0x400];

extern u8 g_004106E0[0x1A4];

extern u8 g_00410AD0[0x60];

extern u8 g_004110E0[0x4];

extern u8 g_004112D0[0x4];

extern u8 g_004118A0[0x30];

extern u8 g_00411B60[0x4];

extern u8 g_00411FA0[0x4];

extern u8 g_004120A0[0x20];

extern u8 g_004120C0[0xC];

extern u8 g_004126E0[0x54];

extern u8 g_00412738[0x6];

extern u8 g_00412C60[0x4];

extern u8 g_0041C330[0x10];

extern u8 g_0041CCE0[0x64];

extern u8 g_0041CDA0[0x40];

extern u8 g_00424DD0[0x4];

extern u8 g_00424EC0[0x4];

extern u8 g_004251F0[0x1];

extern u8 g_00425E90[0x15];

extern u8 g_00425E92[0x4];

extern u8 g_00425E93[0x4];

extern u8 g_00425EA2[0x4];

extern u8 g_00425EA3[0x4];

extern u8 g_004260E0[0x74];

extern u8 g_0042610D[0x71];

extern u8 g_00428138[0x4];

extern u8 g_004281BD[0x4];

extern u8 g_004281BE[0x13C];

extern u8 g_004282AF[0x41];

extern u8 g_00428348[0x4];

extern u8 g_00429AE4[0x30];

extern u8 g_0042A290[0x4];

extern u8 g_0042DC10[0x400];

extern u8 g_0043C120[0x400];

extern u8 g_0043C124[0x4];

extern u8 g_0043C140[0x4];

extern u8 g_0043C144[0x4];

extern u8 g_0043C158[0x4];

extern u8 g_0043C15C[0x4];

extern u8 g_0043C17C[0x4];

extern u8 g_0043C180[0x4];

extern u8 g_0043C184[0x4];

extern u8 g_0043C1DC[0x4];

extern u8 g_0043C1F8[0x4];

extern u8 g_0043C1FC[0x4];

extern u8 g_0043C210[0x4];

extern u8 g_0043C214[0x4];

extern u8 g_0043C234[0x4];

extern u8 g_0043C238[0x4];

extern u8 g_0043C23C[0x4];

extern u8 g_0043C41C[0x4];

extern u8 g_0043C47C[0x4];

extern u8 g_0043C524[0x4];

extern u8 g_0043C534[0x4];

extern u8 g_0043C5A8[0x4];

extern u8 g_0043C6DC[0x4];

extern u8 g_0043C73C[0x4];

extern u8 g_0043CC90[0x4];

extern u8 g_0043CC94[0x4];

extern u8 g_0043CC98[0x4];

extern u8 g_0043CC9C[0x4];

extern u8 g_0043FE2F[0x3D];

extern u8 g_00440620[0x4];

extern u8 g_00440627[0x4];

extern u8 g_0044062E[0x4];

extern u8 g_00440820[0x4];

extern u8 g_00440827[0x4];

extern u8 g_0044082E[0x4];

extern u8 g_00440960[0x168];

extern u8 g_00440B70[0x28];

extern u8 g_004416B0[0x12];

extern u8 g_004416D0[0x6];

extern u8 g_00442030[0xC];

extern u8 g_004421A4[0x400];

extern u8 g_004421E0[0x4];

extern u8 g_004421F0[0x230];

extern u8 g_00442E8C[];

extern u8 g_0045BC50[0x68];

extern u8 g_0045C478[0x4];

extern u8 g_0045CC7C[0x4];

extern u8 g_0045D2A0[0x2C];

extern u8 g_0045D5EC[0x4];

extern u8 g_0045D89C[0x8];

extern u8 g_0050074C[0xA2];

extern u8 g_00560810[0x4];

extern u8 g_0056CCA4[0x29];

extern u8 g_0056CCBC[0x4];

extern u8 g_0056CCC8[0x4];

extern u8 g_00574DE0[0x10];

extern u8 g_00574E20[0x159];

extern u8 g_00574F3A[0x4];

extern u8 g_00574F78[0x4];

extern u8 g_005ADD80[0x10];

extern u8 g_005B4D80[0x68];

extern u8 g_005B5084[0x4];

extern u8 g_005B5088[0x4];

extern u8 g_005B5094[0x4];

extern u8 g_005B5098[0x4];

extern u8 g_005BA694[0x4];

extern u8 g_005BA6A0[0x4];

extern u8 g_005BA7BC[0x4];

extern u8 g_005BA7E8[0x10];

extern u8 g_005BA7EB[0x4];

extern u8 g_005BA7F4[0x4];

extern u8 g_005BA7F5[0x4];

extern u8 g_005BBF0C[0x8];

extern u8 g_005BD740[0x1];

extern u8 g_005BD745[0x1];

extern u8 g_00669D81[0x1];

extern u8 g_00669DB0[0x1];

extern u8 g_00669DB8[0x20];

extern u8 g_00669DE8[0x4C];

extern u8 g_00669E04[0x4];

extern u8 g_00669E24[0x4];

extern u8 g_00669F60[0x30];

extern u8 g_00669F74[0x4];

extern u8 g_00669F98[0x1C];

extern u8 g_0068F0F0[];

extern u8 g_0068F0F8[0x8];

extern u8 g_00693970[0x10];

extern u8 g_006939E9[0x4];

extern u8 g_006939F0[0x4];

extern u8 g_006A1D58[0x4];

extern u8 g_006A1DAC[0x4];

extern u8 g_006A3AB2[0x4];

extern u8 g_006A3AB4[0x4];

extern u8 g_006A3AB6[0x4];

extern u8 g_006A3AB8[0x4];

extern u8 g_006A3AC8[0x4];

extern u8 g_006A3ACC[0x4];

extern u8 g_006A3AD4[0x4];

extern u8 g_006A3AD9[0x4];

extern u8 g_006A3AE8[0x4];

extern u8 g_006A3AEC[0x4];

extern u8 g_006A95B0[0x10];

extern u8 g_006AA598[0x4];

extern u8 g_006AA5DC[0x4];

extern u8 g_00730DE0[0x4];

extern u8 g_00730E10[0x4];

extern u8 g_00730E14[0x4];

extern u8 g_00732220[0x10];

extern u8 g_007325F8[0x4];

extern u8 g_00732600[0x4];

extern u8 g_0073260C[0x4];

extern u8 g_0073260E[0x4];

extern u8 g_0073260F[0x4];

extern u8 g_0073DA20[0x10];

extern u32 g_0073DA28[];   /* mini-map 0's packet addresses (+8 of 0x0073DA20) */

extern u8 g_0073DB80[0x4];

extern u8 g_0073DB84[0x4];

extern u8 g_0073DB88[0x4];

extern u8 g_0073DB8C[0x4];

extern u8 g_0073DB90[0x4];

extern u8 g_0073DB94[0x4];

extern u8 g_0073DB98[0x4];

extern u8 g_0073DC64[0x40];

extern u8 g_0073DCB8[0x8];

extern u8 g_0073DE10[0x4];

extern u8 g_0073DE14[0x4];

extern u8 g_0073DE18[0x4];

extern u8 g_0073DE1C[0x4];

extern u8 g_0073DE20[0x4];

extern u8 g_0073DE24[0x4];

extern u8 g_0073DE28[0x4];

extern u8 g_0073DEF4[0x40];

extern u8 g_00740530[0x10];

extern u8 g_0076EC60[0x20];

extern u8 g_0076F8C0[0x4];

extern u8 g_007729D0[0x30];

extern u8 g_00772D4C[0x4];

extern u8 g_00772D54[0x4];

extern u8 g_007802A0[0x10];

extern u8 g_00780490[0x4];

extern u8 g_007993C0[0x1C];

extern u8 g_007993C4[0xD];

extern u8 g_00799A44[0x4];

extern u8 g_00799A68[0x4];

extern u8 g_007B9620[0x10];

extern u8 g_007BC1E0[0x10];

extern u8 g_007BFDC0[0x14];

extern int g_0045CC80;   /* (small data) */

extern int g_0045CDAC;   /* (small data) */

extern int g_0045CEBF;   /* (small data) */

extern int g_0045CF50;   /* (small data) */

extern u8 g_0045CFCC[4];   /* (small data) */

extern u8 g_0045CFD0[4];   /* (small data) */

extern int g_0045D2A8;   /* (small data) */

extern int g_0045D2C0;   /* (small data) */

extern int g_0045D2DC;   /* (small data) */

extern int g_0045D2E0;   /* (small data) */

extern int g_0045D2F0;   /* (small data) */

extern int g_0045D378;   /* (small data) */

extern int g_0045D3E0;   /* (small data) */

extern int g_0045D50C;   /* (small data) */

extern int g_0045D540;   /* (small data) */

extern int g_0045D548;   /* (small data) */

extern int g_0045D54C;   /* (small data) */

extern int g_0045D564;   /* (small data) */

extern int g_0045D804;   /* (small data) */

#define g_700000C0 (*(int *)PS2_PTR(0x700000C0))   /* (scratchpad) */

#define g_700000C4 (*(int *)PS2_PTR(0x700000C4))   /* (scratchpad) */

#define g_700000C8 (*(int *)PS2_PTR(0x700000C8))   /* (scratchpad) */

#define g_700000CC (*(int *)PS2_PTR(0x700000CC))   /* (scratchpad) */

#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */

#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */

#define g_70000158 (*(int *)PS2_PTR(0x70000158))   /* (scratchpad) */

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */

#define g_70000174 (*(int *)PS2_PTR(0x70000174))   /* (scratchpad) */

#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */

#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */

#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))   /* (scratchpad) */

#define g_70000D6C (*(int *)PS2_PTR(0x70000D6C))   /* (scratchpad) */



int func_0011EAE8();

int func_0011EB80();

int func_001204B0();

float func_00136D70(float a);



















































int func_002F7D90();



int func_001206B0(int param_1, int p1);

int func_001207E0(int param_1, int [16]);

void func_00120928(unsigned long long *param_1, int [16]);

int func_00120A40(int [16]);

int func_00120B78(int param_1, int [16], int param_3);

int func_00120D38(char *param_1, char *param_2, u32 *param_3);






















int func_00258AC0(u8 *param_1);

int func_00259740(u8 *param_1);



void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);


























void func_003D5F60(int param_1, int param_2, int param_3, int param_4, int param_5);






/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */



/* MISSING ['0x574e20', '0x574e24', '0x574e28', '0x574e2c', '0x574e70', '0x574e74', '0x574e78', '0x574e7c', '0x574e80', '0x574e84', '0x574e88', '0x574e8c', '0x574e90', '0x574e94', '0x574e98', '0x574e9c'] */



typedef struct {
    u8 pad0[8];
    u32 packet[2];              /* +0x008 PS2 addresses of the mini-map packets, per frame index */
    u8 pad10[0x244 - 0x10];
    float scale;                /* +0x244 */
    u8 pad248[8];
    float x0;                   /* +0x250 */
    float z0;                   /* +0x254 */
    u8 pad258[8];
    float cx;                   /* +0x260 centre of the round view */
    float cz;                   /* +0x264 */
    int icons;                  /* +0x268 icons drawn this frame */
    u8 pad26C[0x283 - 0x26C];
    u8 round:1;                 /* +0x283 bit 0: round view (marks outside the circle hidden) */
    u8 b1:1, b2:1, b3:1, b4:1;
    u8 hidden:1;                /* bit 5 */
    u8 b6:1, b7:1;
    u8 pad284[0x290 - 0x284];
} MiniMapView;

typedef struct {
    u8 round:1;
    u8 b1:1, b2:1, b3:1, b4:1;
    u8 hidden:1;
    u8 b6:1, b7:1;
} MiniMapFlags;

typedef struct {
    u8 b0:1;
    u8 kind:3;                  /* bits 1-3 */
    u8 b4:4;
} SettingBits;

extern MiniMapView g_0073DA20_mm[];     /* 0x0073DA20 */
extern SettingBits g_00669DB0_bits[];   /* 0x00669DB0 */
extern MiniMapFlags g_0073DF33[];       /* mini-map 1's flags (+0x283 of 0x0073DCB0) */
extern int g_0045D2E8[2];               /* (small data) one flag per side */

typedef struct { u8 r, g, b, a; } IconColour;

typedef struct {
    u8 unknown_00[0x4];
    IconColour small[3];        /* +0x04, by side */
    IconColour big[3];          /* +0x10 */
    u8 unknown_1C[0x14];
    IconColour blink;           /* +0x30 */
} IconColours;

typedef struct {                /* one icon's part of the packet (0x50 bytes) */
    unsigned long long tag[4];
    unsigned long long colour, unknown_28;      /* +0x20: RGBAQ */
    unsigned long long from, unknown_38;        /* +0x30: XYZ2 of its corners */
    unsigned long long to, unknown_48;          /* +0x40 */
} IconSprite;

typedef struct {
    u8 unknown_00[4];
    ps2ptr next;                /* +0x04: the next of its group */
    u8 unknown_08[0xC];
    ps2ptr unit;                /* +0x14 */
    u8 unknown_18[0xA0];
    u32 flags;                  /* +0xB8 */
    u8 unknown_BC[4];
} IconOfficer;

extern const IconColours g_00429AE0_i[];
extern u8 g_00574DE0_i[][0x630];        /* the battle units */
extern u8 g_00693970_i[];
#define ICON_OFFICER(i) ((IconOfficer *)(g_00693970_i + (i) * 0xC0 + 0x100C0))
enum { VIEW_1, VIEW_2 };
#define ICON_FRAME (*(int *)PS2_PTR(0x70000150))

static inline IconOfficer *icon_officer(int i)
{
    return ICON_OFFICER(i);
}

/* A corner of an icon: map picture point (`x`, `y`) at depth `z`. */
#define ICON_XY(x, y) ((long long)((int)(x) * 0x10 + 0x7000) | \
                       (long long)((int)(float)(k * (float)(y)) * 8 + 0x7900) << 16)
#define ICON_RGBAQ(c) ((long long)(c).r | (long long)(c).g << 8 | (long long)(c).b << 16 \
                       | (long long)(c).a << 24 | 0x3F80000000000000LL)

/* Whether map point (`x`, `z`) is outside the round view of `m`. */
static inline int out_of_view(MiniMapView *m, float x, float z)
{
    float dx = x - m->cx;
    float dz = z - m->cz;
    float q = 50.0f / m->scale;

    return q * q <= dx * dx + dz * dz;
}

/* The leader's mark of view `p` at map point (`x`, `z`). */
static inline void leader_mark(int p, float *px, float *pz)
{
    MiniMapView *m = &g_0073DA20_mm[p];
    float fx, fy, x, z;
    float k = 1.1666666f;
    u8 *pk = (u8 *)PS2_PTR(m->packet[ICON_FRAME]);
    IconSprite *s;

    z = *pz;
    x = *px;
    if ((*(u32 *)(g_00669F60 + 0) & 2) == 0 && p == 1)
        return;
    if (g_0073DA20_mm[p].hidden)
        return;
    s = (IconSprite *)(pk + 0xAB30);
    if (g_0073DA20_mm[p].round && out_of_view(m, x, z))
        return;
    fx = m->x0 + 0.0f + x * m->scale;
    fy = m->z0 + 0.0f - z * m->scale;
    s->from = ICON_XY(fx - 3.2f, fy - 3.2f) | 0xFFFB00000000LL;
    s->to = ICON_XY(fx + 3.2f, fy + 3.2f) | 0xFFFB00000000LL;
}

/* The spreading ring of an officer unit of side `side` (the sides in turn, 75 frames each). */
static inline float fade(float t)
{
    return 1.0f - t * t * t;
}

static inline unsigned long long icon_rgbaq(u8 r, u8 g, u8 b, u8 a)
{
    return (long long)r | (long long)g << 8 | (long long)b << 16 | (long long)a << 24 | 0x3F80000000000000LL;
}

static inline void icon_ring(int p, float *at, int side, int n)
{
    MiniMapView *m = &g_0073DA20_mm[p];
    float fy, fx, t, r;
    float k = 1.1666666f;
    float x, z;
    IconSprite *s;

    z = at[1];
    x = at[0];
    s = (IconSprite *)((u8 *)PS2_PTR(m->packet[ICON_FRAME]) + n * 0x50 + 0xA900);
#ifdef SW2E_PC
    /* (the mini-map packet holds 0xC220 bytes: a ring past it is not written, logged once) */
    if (m->packet[ICON_FRAME] == 0 || n < 0 || 0xA948 + n * 0x50 > 0xC220) {
        static int said;

        if (!said++)
            sw2e_dbg_log("[minimap] ring %d past the packet at 0x%08X (view %d)", n, m->packet[ICON_FRAME], p);
        return;
    }
#endif

    if ((*(u32 *)(g_00669F60 + 0) & 2) == 0 && p == 1)
        return;
    if (g_0073DA20_mm[p].round && out_of_view(m, x, z))
        return;
    fx = m->x0 + 0.0f + x * m->scale;
    fy = m->z0 + 0.0f - z * m->scale;
    if (func_001020C0() / 75 % 3 != side) {
        s->from = 0;
        s->to = 0;
    } else {
        u8 a;

        t = (float)(func_001020C0() % 75) / 75.0f;
        a = 128.0f * (1.0f - t * t * t);
        s->colour = (long long)a << 24 | 0x3F80000000808080ULL;
        t *= t;
        r = 12.0f * t;
        s->from = ICON_XY(fx - r, fy - r) | 0xFFFB00000000LL;
        s->to = ICON_XY(fx + r, fy + r) | 0xFFFB00000000LL;
    }
}

/* An icon of side `side` at map point (`x`, `z`): a big one for an officer in charge. */
static inline void icon_put(int p, float *px, float *pz, int side, int big)
{
    MiniMapView *m = &g_0073DA20_mm[p];
    float fx, fy, z, x;
    float k = 1.1666666f;
    int d;
    u8 *pk = (u8 *)PS2_PTR(m->packet[ICON_FRAME]);
    IconSprite *s;
    IconColour c;

    z = *pz;
    x = *px;
    if ((*(u32 *)(g_00669F60 + 0) & 2) == 0 && p == 1)
        return;
    if (g_0073DA20_mm[p].hidden)
        return;
    s = (IconSprite *)(pk + m->icons * 0x50 + 0x22F0);
    if (g_0073DA20_mm[p].round && out_of_view(m, x, z))
        return;
    fx = m->x0 + 0.0f + x * m->scale;
    fy = m->z0 + 0.0f - z * m->scale;
    d = side == 0 ? 6 : 5;
    if (big) {
        s->from = ICON_XY(fx - 5.0f, fy - 5.0f) | 0xFFFA00000000LL;
        c = g_00429AE0_i[0].big[side];
        s->to = ICON_XY(fx + 5.0f, fy + 5.0f) | 0xFFFA00000000LL;
    } else {
        long long zz = (long long)(0xFFFE - d) << 32;

        s->from = zz | ICON_XY(fx - 3.2f, fy - 3.2f);
        c = g_00429AE0_i[0].small[side];
        s->to = zz | ICON_XY(fx + 3.2f, fy + 3.2f);
    }
    s->colour = ICON_RGBAQ(c);
    m->icons++;
}

/* The same, blinking toward the blink colour when `blink`. */
static inline void icon_put_blink(int p, float *px, float *pz, int side, int big, int blink)
{
    MiniMapView *m = &g_0073DA20_mm[p];
    float fx, fy, z, x;
    float k = 1.1666666f;
    int d;
    u8 *pk = (u8 *)PS2_PTR(m->packet[ICON_FRAME]);
    IconSprite *s;
    IconColour c;

    z = *pz;
    x = *px;
    if ((*(u32 *)(g_00669F60 + 0) & 2) == 0 && p == 1)
        return;
    if (g_0073DA20_mm[p].hidden)
        return;
    s = (IconSprite *)(pk + m->icons * 0x50 + 0x22F0);
    if (g_0073DA20_mm[p].round && out_of_view(m, x, z))
        return;
    fx = m->x0 + 0.0f + x * m->scale;
    fy = m->z0 + 0.0f - z * m->scale;
    d = side == 0 ? 6 : 5;
    if (big) {
        s->from = ICON_XY(fx - 5.0f, fy - 5.0f) | 0xFFFA00000000LL;
        c = g_00429AE0_i[0].big[side];
        s->to = ICON_XY(fx + 5.0f, fy + 5.0f) | 0xFFFA00000000LL;
    } else {
        long long zz = (long long)(0xFFFE - d) << 32;

        s->from = zz | ICON_XY(fx - 3.2f, fy - 3.2f);
        c = g_00429AE0_i[0].small[side];
        s->to = zz | ICON_XY(fx + 3.2f, fy + 3.2f);
    }
    if (blink) {
        float t, b, a;

        t = (float)((u32)(m->icons + func_001020C0()) % 150) / 150.0f;
        if (0.5f < t)
            t = 1.0f - t;
        b = 0.5f - t;
        a = 0.5f + t;
        c.r = (int)((float)(u32)c.r * a + (float)(u32)g_00429AE0_i[0].blink.r * b);
        c.g = (int)((float)(u32)c.g * a + (float)(u32)g_00429AE0_i[0].blink.g * b);
        c.b = (int)((float)(u32)c.b * a + (float)(u32)g_00429AE0_i[0].blink.b * b);
        c.a = (int)((float)(u32)c.a * a + (float)(u32)g_00429AE0_i[0].blink.a * b);
    }
    s->colour = ICON_RGBAQ(c);
    m->icons++;
}

/* The other officers' mark: a big icon of side `side` at map point (`x`, `z`). */
static inline void icon_big(int p, float *px, float *pz, int side)
{
    MiniMapView *m = &g_0073DA20_mm[p];
    float fx, fy, x, z;
    float k = 1.1666666f;
    u8 *pk;
    IconSprite *s;
    IconColour c;

    z = *pz;
    x = *px;
    pk = (u8 *)PS2_PTR(m->packet[ICON_FRAME]);
    if ((*(u32 *)(g_00669F60 + 0) & 2) == 0 && p == 1)
        return;
    if (g_0073DA20_mm[p].hidden)
        return;
    s = (IconSprite *)(pk + m->icons * 0x50 + 0x22F0);
    if (g_0073DA20_mm[p].round && out_of_view(m, x, z))
        return;
    c = g_00429AE0_i[0].big[side];
    fx = m->x0 + 0.0f + x * m->scale;
    fy = m->z0 + 0.0f - z * m->scale;
    s->from = ICON_XY(fx - 5.0f, fy - 5.0f) | 0xFFFA00000000LL;
    s->to = ICON_XY(fx + 5.0f, fy + 5.0f) | 0xFFFA00000000LL;
    s->colour = ICON_RGBAQ(c);
    m->icons++;
}

/* 0x0017EAE0, 0x1BE0 bytes, matching. The mini-map icons of a battle unit (0x88-byte record `unit`): the
 * players' own marks, a camp's officer, or a side's small / big icon with the ring of a new one
 * (`rings` counts them). `two`: two views; `any`: also on a round view. */

void func_0017EAE0(u8 *unit, int *rings, int two, int any)
{
    int views = two != 0 ? 2 : 1;
    u32 f = *(u32 *)(unit + 0x80);
    float pos[4] __attribute__((aligned(16)));
    union {
        float v[2];
        unsigned long long both;
    } at;
    int i;

    if (f & 0x30)
        return;
    if (f & 0x180) {
        int p;
        MiniMapView *m;

        if (f & 0x2000000)
            return;
        p = (f & 0x80) ? VIEW_1 : VIEW_2;
        v4_copy(pos, g_00574DE0_i[p + 2] + 0x90);
        m = &g_0073DA20_mm[p];
        if (m->round) {
            func_00191200(at.v, pos);
            leader_mark(p, &at.v[0], &at.v[1]);
        } else {
            leader_mark(p, &pos[0], &pos[2]);
        }
    } else if (f & 0x8000) {
        u8 side = unit[0x79];
        IconOfficer *q;

        if (*(u32 *)(unit + 0x14) >= 0x8F)
            return;
        q = icon_officer(*(int *)(unit + 0x14));
        v4_copy(pos, (u8 *)PS2_PTR(q->unit) + 0x90);
        for (i = 0; i < views; i++)
            icon_big(i, &pos[0], &pos[2], side);
    } else if ((f & 0x2104000) == 0) {
        u8 side = unit[0x79];
        int down = f & 4;
        int led, big, blink, gone;
        IconOfficer *o;
        int there;

        if (!down && (f & 0x200)) {
            if (f & 0x20000)
                func_00191200(at.v, (u8 *)PS2_PTR(ICON_OFFICER(*(int *)(unit + 0x14))->unit) + 0x90);
            else
                at.both = *(unsigned long long *)((f & 0x20000) ? unit + 0x30 : unit + 0x28);
            for (i = 0; i < views; i++)
                icon_ring(i, at.v, side, *rings);
            ++*rings;
        }
        f = *(u32 *)(unit + 0x80);
        led = f & 0x20000;
        big = down ? 0 : f & 0x800;
        blink = unit[0x7A] == 2;
        gone = f & 0x4000000;
        at.both = *(unsigned long long *)(led ? unit + 0x30 : unit + 0x28);
        if (led) {
            o = icon_officer(*(int *)(unit + 0x14));
            there = o->flags & 0x80;
        }
        for (i = 0; i < views; i++) {
            MiniMapView *m = &g_0073DA20_mm[i];

            if (m->round) {
                if (led) {
                    IconOfficer *q = o;

                    if (there) {
                        func_00191200(at.v, (u8 *)PS2_PTR(q->unit) + 0x90);
                        icon_put(i, &at.v[0], &at.v[1], side, big);
                        q = (IconOfficer *)PS2_PTR(o->next);
                    }
                    while (q != 0) {
                        func_00191200(at.v, (u8 *)PS2_PTR(q->unit) + 0x90);
                        icon_put(i, &at.v[0], &at.v[1], side, 0);
                        q = (IconOfficer *)PS2_PTR(q->next);
                    }
                } else if (any) {
                    icon_put_blink(i, &at.v[0], &at.v[1], side, big, blink);
                }
            } else if (!gone) {
                icon_put_blink(i, &at.v[0], &at.v[1], side, big, blink);
            }
        }
    }
}



/* Mini-map state of one player (0x290 bytes from 0x0073DA20), the fields 0x001823A0 uses. */
/* A mark on mini-map `p` (1: only with two players) at the position v = (x, z): its sprite in the
 * map's packet (+0xAB10 / +0xAB20 of the frame's packet), unless the map hides it or the round
 * view leaves it out (inlined by the original). */
static inline void minimap_mark(int p, float *v)
{
    MiniMapView *mm = &g_0073DA20_mm[p];
    float fx, fz;
    float k = 1.1666666f;
    float x, z;
    u8 *pk;
    u32 a;

    z = v[1];
    x = v[0];
    a = mm->packet[g_70000150];
    if (p == 1 && (*(u32 *)(g_00669F60 + 0x0) & 2) == 0)
        return;
    if (g_0073DA20_mm[p].hidden)
        return;
    pk = (u8 *)PS2_PTR(a) + 0xAAE0;
    if (g_0073DA20_mm[p].round) {
        float dx = x - (p == 0 ? &g_0073DA20_mm[0] : mm)->cx;
        float dz = z - (p == 0 ? &g_0073DA20_mm[0] : mm)->cz;
        float q = 50.0f / (p == 0 ? &g_0073DA20_mm[0] : mm)->scale;

        if (q * q <= dx * dx + dz * dz)
            return;
    }
    /* the (float) casts give the original's operand order */
    fx = mm->x0 + 0.0f;
    fx += x * mm->scale;
    fz = mm->z0 + 0.0f;
    fz -= z * mm->scale;
    *(unsigned long long *)(pk + 0x30) =
        (long long)((int)(fx - 6.0f) * 0x10 + 0x7000) |
        (long long)((int)(float)(k * (float)(fz - 6.0f)) * 8 + 0x7900) << 0x10 | 0xfffb00000000;
    *(unsigned long long *)(pk + 0x40) =
        (long long)((int)(fx + 6.0f) * 0x10 + 0x7000) |
        (long long)((int)(float)(k * (float)(fz + 6.0f)) * 8 + 0x7900) << 0x10 | 0xfffb00000000;
}

/* 0x001823A0, 0x448 bytes, matching. An officer object on the mini-maps: its mark (flags +0xB8), or the
 * one-time switch of a side's map (0x00210ED0). */
void func_001823A0(u8 *param_1)
{
    float v[2];
    u32 p;

    if ((*(u32 *)(param_1 + 0xb8) & 0x60000) != 0 && (*(int *)(param_1 + 0xc) ? 1 : 0) == 0) {
        func_00191200(v, (void *)PS2_PTR(*(int *)(param_1 + 0x14) + 0x40));
        if ((*(u32 *)(param_1 + 0xb8) & 0x20000) != 0)
            minimap_mark(0, v);
        else if ((*(u32 *)(param_1 + 0xb8) & 0x40000) != 0)
            minimap_mark(1, v);
        return;
    }
    if ((*(u32 *)(param_1 + 0xb8) & 0xc) != 0) {
#ifdef SW2E_PC
        p = (*(u32 *)(param_1 + 0xb8) & 4) ? 0 : 1;
#else
        p = (u32)((*(u32 *)(param_1 + 0xb8) & 4) ? (void *)0 : (void *)1);   /* keeps the branches */
#endif
        if ((*(u32 *)PS2_PTR(*(int *)(param_1 + 0x10) + 0x80) & 0x4000000) != 0) {
            if (g_0045D2E8[p] != 0)
                return;
            g_0045D2E8[p] = 1;
            if (g_0073DA20_mm[p].round)
                return;
            if (g_00669DB0_bits[0].kind != 0)
                return;
            func_00210ED0(p, 1);
        } else {
            g_0045D2E8[p] = 0;
        }
    }
}
/* MISSING ['0x73dc64', '0x73dc70', '0x73dc74', '0x73dc80', '0x73dc84', '0x73def4', '0x73df00', '0x73df04', '0x73df10', '0x73df14'] */



/* MISSING ['0x669f8c', '0x6aa5dc'] */



/* A screen overlay's definition. */
typedef struct {
    int colour[4];           /* RGBA */
    int unknown_10;
    int depth;               /* +0x14 */
    int unknown_18[2];
    int unknown_20[2];
    float start;             /* +0x28 */
    float time;              /* +0x2C */
    int unknown_30;
} OverlayDef;

/* A corner of one of its sprites, as the packet holds it. */
typedef struct {
    int uv[4];
    int colour[4];
    int pos[4];
} OverlayCorner;

/* The overlay being shown: its state, then two sprites (one per frame). */
typedef struct {
    int unknown_00[2];
    int unknown_08;
    float step;              /* +0x0C */
    float ratio;             /* +0x10 */
    float alpha;             /* +0x14 */
    int area[4];             /* +0x18 */
    int unknown_28[2];
    ps2ptr def;              /* +0x30 */
    int kind;                /* +0x34 */
    int unknown_38;
    int unknown_3c[5];
    struct {
        unsigned long long tex0[2];
        int unknown_10[4];
        OverlayCorner corner[2]; /* +0x20 */
        unsigned long long unknown_80[2];
    } sprite[2];             /* +0x50, 0x90 bytes each */
} Overlay;
extern u8 g_0045CDB8[0x4];
extern u8 g_0045D4A0[0x4];
extern u8 g_00749D40[][0x160];   /* two records of 0x160 bytes */

/* 0x00228460, 0x80 bytes, matching. The overlay record to use next (0 = none free). */
static int func_00228460(void)
{
    int bVar1;
    int * piVar2;
    int * piVar3;

    piVar2 = (int *)0;
    if (*(u32 *)g_0045D4A0 < 2) {
        bVar1 = *(u32 *)g_0045D4A0 < 2;
        piVar2 = (int *)g_00749D40[*(u32 *)g_0045D4A0];
        *piVar2 = 1;
        if (bVar1) {
            piVar3 = piVar2;
            do {
                if (*piVar3 == 0) {
                    *(u32 *)(g_0045CDB8) = *(u32 *)(g_0045CDB8) + -1;
                    return PS2_ADDR(piVar2);
                }
                *(u32 *)(g_0045D4A0) = *(u32 *)(g_0045D4A0) + 1;
                piVar3 = piVar3 + 0x58;
            } while (*(u32 *)g_0045D4A0 < 2);
        }
    }
    return PS2_ADDR(piVar2);
}

/* 0x00228580, 0x26C bytes, matching. */
int func_00228580(int param_1, int param_2)
{
    int ok = 1;
    Overlay *o = (Overlay *)PS2_PTR(func_00228460());
    OverlayDef *d = (OverlayDef *)PS2_PTR(param_2);
    u32 i, j;

    if (o != 0) {
        o->area[0] = 0;
        o->area[1] = 0;
        o->area[2] = 0x1FF;
        o->area[3] = 0x1BF;
        o->unknown_28[0] = d->unknown_18[0];
        o->unknown_28[1] = d->unknown_18[1];
        o->unknown_08 = 0;
        o->step = 0.02f / d->time;
        o->ratio = d->start / d->time;
        o->alpha = (float)d->colour[3] * (o->step / (1.0f - o->ratio));
        o->alpha = (float)((int)o->alpha + 1);
        o->kind = param_1;
        o->unknown_38 = d->unknown_30;
        o->def = PS2_ADDR(d);
        o->sprite[0].tex0[0] = (long long)func_00106980(0x100) << 26 | 0x11320 | (long long)func_00106980(0x80) << 30;
        o->sprite[0].tex0[1] = 6;
        o->sprite[1].tex0[0] = (long long)func_00106980(0x100) << 26 | 0x11320 | (long long)func_00106980(0x80) << 30;
        o->sprite[1].tex0[1] = 6;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (i == 0) {
                    o->sprite[j].corner[i].pos[0] = 0x7000;
                    o->sprite[j].corner[i].pos[1] = -0xE00 / g_70000154 + 0x8000;
                    o->sprite[j].corner[i].uv[0] = 0;
                    o->sprite[j].corner[i].uv[1] = 0;
                } else {
                    o->sprite[j].corner[i].pos[0] = 0x8FF0;
                    o->sprite[j].corner[i].pos[1] = 0xDF0 / g_70000154 + 0x8000;
                    o->sprite[j].corner[i].uv[0] = 0xFF0;
                    o->sprite[j].corner[i].uv[1] = 0x7F0;
                }
                o->sprite[j].corner[i].uv[2] = 0;
                o->sprite[j].corner[i].uv[3] = 0;
                o->sprite[j].corner[i].colour[0] = d->colour[0];
                o->sprite[j].corner[i].colour[1] = d->colour[1];
                o->sprite[j].corner[i].colour[2] = d->colour[2];
                o->sprite[j].corner[i].colour[3] = d->colour[3];
                o->sprite[j].corner[i].pos[2] = d->depth << 4;
                o->sprite[j].corner[i].pos[3] = 0;
            }
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* 0x0022D2E0, 0x26C bytes, matching. Moves route follower `param_1` (+0x28 its position, +0xC / +0x10
 * its route records, +8 its 5000-unit cell) toward `param_2`: whether the step is allowed (a
 * route is planned when it has none; inside the same cell the next route record is taken). */
int func_0022D2E0(int param_1, int param_2)
{
    union { u8 b[2]; u16 h; } key;
    u8 buf[12];
    u32 rec[8];                  /* one 0x20-byte route record: +10 cleared, +0x14 read */
    u8 *r;
    float *to;
    int cur;
    int n;
    float d;

    r = (u8 *)PS2_PTR(param_1);
    to = (float *)PS2_PTR(param_2);
    if (*(float *)(r + 0x28) == 0.0f)
        return 0;
    d = func_0018C3F0((float *)r, to);
    if (d > 1e+06f)
        return 0;
    if (d == 0.0f)
        return 1;
    cur = *(int *)(r + 0xC);
    if (cur == 0) {
        u32 q[4];                /* the route query: from, to (PS2 addresses), 1, 500.0f */

        q[0] = PS2_ADDR(r + 0x28);
        q[1] = PS2_ADDR(to);
        q[2] = 1;
        q[3] = 0x43FA0000;
        if (func_0018D500((u8 *)PS2_PTR(g_0045D2F0), q) != 0) {
            *(unsigned long long *)r = *(unsigned long long *)to;
            r[8] = (int)to[0] / 5000;
            r[9] = (int)to[1] / 5000;
            return 1;
        }
        return 0;
    }
    key.b[0] = (int)to[0] / 5000;
    key.b[1] = (int)to[1] / 5000;
    if (key.h == *(u16 *)(r + 8)) {
        n = *(int *)(r + 0x10);
        if (n == 0) {
            *(unsigned long long *)r = *(unsigned long long *)to;
            return 1;
        }
        if (*(u16 *)((u8 *)PS2_PTR(n) + 8) == key.h) {
            ((u8 *)rec)[10] = 0;
            if (func_0022CD40(PS2_ADDR(rec), PS2_ADDR(r + 0x28), PS2_ADDR(to)) != 0) {
                if ((int)rec[5] == cur) {
                    *(unsigned long long *)r = *(unsigned long long *)to;
                    *(int *)(r + 0x10) = 0;
                    return 1;
                }
                if (func_0022CD70((u8 *)rec, buf) != 0) {
                    func_00118AC0((u32 *)r, (u8 *)rec, 0x20);
                    *(float *)(r + 0x24) = *(float *)(r + 0x20);
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        *(unsigned long long *)r = *(unsigned long long *)to;
        return 1;
    }
    return 0;
}
/* MISSING ['0x669de8', '0x669e30'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* 0x002641B0, 0x68C bytes, matching. */
typedef unsigned long long u64;
extern u8 g_00669D60[];
/* sprites of the challenge gauge: 0x20 bytes of tags, colour, corners (texture, position) */
typedef struct { u8 tag[0x18]; u64 tex, rgba, uv0, xyz0, uv1, xyz1, pad; } GaugeSprite;
typedef struct { u8 tag[0x18]; u64 tex, rgba, uv0, xyz0, uv1, xyz1, uv2, xyz2, uv3, xyz3, pad; } GaugeQuad;
typedef struct {
    GaugeSprite frame;
    GaugeQuad back[5];          /* 0x050 */
    GaugeQuad digit[5][2];      /* 0x280 */
    GaugeSprite mark[5];        /* 0x6E0 */
    u8 pad_870[0xB10];
} GaugeSet;
typedef struct { u8 head[0x1AF00]; GaugeSet set[2]; } GaugePacket;
typedef enum { GAUGE_ZERO, GAUGE_RIGHT = 0x1E0 } GaugeX;
typedef struct { u8 head[0x2E0]; ps2ptr packet[2]; } GaugeOwner;
typedef struct {
    u8 pad_00[0x10];
    u32 shown;
    int pad_14;
    u32 value;                  /* 0x18 */
    u8 pad_1c[8];
    u8 step;                    /* 0x24 */
    u8 pad_25[2];
    u8 kind;                    /* 0x27 */
} GaugeRec;

#define GAUGE_Y(d) ((top * 0x280 / 0x1E0 * 0x1C0 / 0x200 + (d)) * 8 + 0x7900)
#define GAUGE_TEX(n) func_00106C90(*(u64 *)g_0068F0F0, n)
#define GAUGE_SET(own, p) ((GaugePacket *)PS2_PTR((own)->packet[0]))->set[p]
#define GAUGE_X(x) ((long long)((x) * 0x10 + 0x7000))
#define GAUGE_Z 0xFFFE00000000ULL

#define gauge_quad(q) { \
    q->rgba = 0x3F80000080808080ULL; \
    q->uv0 = 0x80C88; \
    q->uv1 = 0x80F08; \
    q->uv2 = 0x3080C88; \
    q->uv3 = 0x3080F08; \
    q->xyz0 = GAUGE_X(x) | (0x7EB00000 | GAUGE_Z); \
    q->xyz1 = GAUGE_X(x + 0x12) | (0x7EB00000 | GAUGE_Z); \
    q->xyz2 = GAUGE_X(x) | (0x7F700000 | GAUGE_Z); \
    q->xyz3 = GAUGE_X(x + 0x12) | (0x7F700000 | GAUGE_Z); }

#define gauge_quad_hide(q) { \
    q->xyz0 = 0; \
    q->xyz1 = 0; \
    q->xyz2 = 0; \
    q->xyz3 = 0; }

void func_002641B0(int player, int kind)
{
    GaugeOwner *own;
    GaugeRec *rec;
    GaugeSprite *f;
    GaugeQuad *q;
    GaugeSprite *m;
    int y;
    GaugeX x2;
    int k;
    int side;
    u64 tex;
    u32 v;
    int x;
    int top;

    own = (GaugeOwner *)g_00732220;
    rec = (GaugeRec *)(g_00732220 + player * 0x2C + 0x3C8);
    y = 0;
    if (*(int *)g_00669F60 & 2) {
        y = player == 0 ? 0 : 0xC0;
    }
    rec->step = 0;
    v = *(u32 *)(g_00669D60 + player * 0x48 + 0x8C);
    rec->shown = v;
    rec->value = v;
    rec->kind = kind;
    for (side = 0; side < 2; side++, own = (GaugeOwner *)((u8 *)own + 4)) {
        x2 = 0x1E0;
        f = &GAUGE_SET(own, player).frame;
        func_001057F0((u8 *)f, GAUGE_TEX(0x3EF2), 0);
        top = y + 0x9D;
        f->rgba = 0x3F80000080808080ULL;
        f->uv0 = 0x7480008;
        f->uv1 = 0xA480388;
        f->xyz0 = (long long)GAUGE_Y(0) << 0x10 | (0x8E00 | GAUGE_Z);
        f->xyz1 = (long long)GAUGE_Y(0x18) << 0x10 | (0x8F90 | GAUGE_Z);
        if (rec->kind == 1) {
            f->tex = GAUGE_TEX(0x3F01);
            f->uv0 = 0xB880808;
            f->uv1 = 0xE080A88;
        }
        else if (rec->kind == 2) {
            f->tex = GAUGE_TEX(0x3EFF);
            f->uv0 = 0xB880308;
            f->uv1 = 0xE080588;
        }
        x2 -= 0x40;
        x = x2;
        if (rec->kind == 1) {
            tex = GAUGE_TEX(0x3EF0);
        }
        else if (rec->kind == 2) {
            tex = GAUGE_TEX(0x3EF0);
        }
        else {
            tex = GAUGE_TEX(0x3EED);
        }
        for (k = 0; k < 5; k++) {
            q = &GAUGE_SET(own, player).back[k];
            func_00105A30((u8 *)q, tex, 0);
            gauge_quad(q);
            if (k < 4) {
                gauge_quad_hide(q);
            }
            q = &GAUGE_SET(own, player).digit[k][0];
            func_00105A30((u8 *)q, tex, 0);
            gauge_quad(q);
            gauge_quad_hide(q);
            q = &GAUGE_SET(own, player).digit[k][1];
            func_00105A30((u8 *)q, tex, 0);
            gauge_quad(q);
            gauge_quad_hide(q);
            m = &GAUGE_SET(own, player).mark[k];
            func_001057F0((u8 *)m, GAUGE_TEX(0x3F3B), 0);
            m->rgba = 0x3F80000080808080ULL;
            m->uv0 = 0x3881E88;
            m->uv1 = 0x5481FF8;
            m->xyz0 = GAUGE_X(x - 0x12) | ((long long)0x7E20 << 0x10 | GAUGE_Z);
            m->xyz1 = GAUGE_X(x + 0x1E) | ((long long)0x8020 << 0x10 | GAUGE_Z);
            m->xyz0 = 0;
            m->xyz1 = 0;
            x += 0xD;
        }
    }
    func_00263630(player);
}



/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */



/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */



/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */



/* MISSING ['0x4120c0', '0x4120c4', '0x4120c8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */



/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */



extern u8 g_004421F4[], g_004421A0[], g_004422E0[], g_004422E4[];   /* (u, v) pairs of the names and digits */
extern const int g_00442380[40];                 /* width of each skill's name */
extern u8 g_00426620[];                          /* the game tables */
typedef struct { u8 pad[0x1B98]; struct { u8 a[6], levels, b; } row[40]; } SkillRows;

#define PL_TEX0 (*(unsigned long long *)PS2_PTR(0x0068F0F8))
#define PL_LINE(v) ((v) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define PL_SX(x) (long long)((x) * 0x10 + 0x7000)
#define PL_SY(y) (long long)((PL_LINE(y) * 0x10 - 0xE00) / g_70000154 + 0x7FFF + 1)
#define PL_UV(u, v) ((long long)((u) << 4 | 8) | (long long)((v) << 4 | 8) << 16)
#define PL_CELL(t, k) (*(int *)((t) + (k) * 8))
#define PL_SPRITE(p, tex) { \
        (p) = func_00105860(func_00106C90(PL_TEX0, (tex)), 0); \
        *(unsigned long long *)((p) + 0x18) = func_00106C90(PL_TEX0, (tex)); \
    }
#define PL_COL() ((long long)(int)(alpha & 0xFF) << 24 | 0x3F80000000808080ULL)
#define PL_GREY() ((unsigned long long)(u8)alpha << 24 \
        | ((unsigned long long)(u8)grey << 16 | ((unsigned long long)(u8)grey | (unsigned long long)(u8)grey << 8)) | 0x3F80000000000000ULL)
#define PL_PLATE(U, V) { \
        u8 *p, *q; \
        int off, u, v, xx; \
        unsigned long long zz; \
        if (center != 0) \
            off = (int)(scale * (float)(0x48 - g_00442380[kind]) / 2.0f); \
        else \
            off = 0; \
        PL_SPRITE(p, 0x3F64) \
        v = V; u = U; \
        *(unsigned long long *)(p + 0x20) = PL_COL(); \
        *(unsigned long long *)(p + 0x28) = PL_UV(u, v); \
        *(unsigned long long *)(p + 0x38) = PL_UV(u + 0x47, v + 0xF); \
        zz = (long long)(0xFFFE - z) << 32; \
        *(unsigned long long *)(p + 0x30) = zz | (PL_SX(x + off) | PL_SY(y) << 16); \
        *(unsigned long long *)(p + 0x40) = zz | (PL_SX((int)(72.0f * scale) + (x + off)) \
                | PL_SY((int)(16.0f * scale) + y) << 16); \
        *(unsigned long long *)(p + 0x20) = PL_GREY(); \
        func_00105900(p, layer); \
        if (extra != 0) { \
            PL_SPRITE(q, 0x3F80) \
        } else if ((u8)((level & 0xFF) - 1) >= ((SkillRows *)g_00426620)->row[kind].levels - 1) { \
            PL_SPRITE(q, 0x3F7B) \
        } else { \
            PL_SPRITE(q, 0x3F64) \
        } \
        *(unsigned long long *)(q + 0x20) = PL_COL(); \
        xx = x + off + (int)(scale * (float)g_00442380[kind]); \
        v = PL_CELL(g_004422E4, (u8)((level & 0xFF) - 1)); u = PL_CELL(g_004422E0, (u8)((level & 0xFF) - 1)); \
        *(unsigned long long *)(q + 0x28) = PL_UV(u, v); \
        *(unsigned long long *)(q + 0x38) = PL_UV(u + 0xF, v + 0xF); \
        *(unsigned long long *)(q + 0x30) = zz | (PL_SX(xx) \
                | PL_SY(y + 1) << 16); \
        *(unsigned long long *)(q + 0x40) = zz | (PL_SX((int)(16.0f * scale) + (xx)) \
                | PL_SY((int)(14.0f * scale) + (y + 1)) << 16); \
        *(unsigned long long *)(q + 0x20) = PL_GREY(); \
        func_00105900(q, layer); \
    }
#define PL_TAB(tu, tv) PL_PLATE(PL_CELL(tu, kind), PL_CELL(tv, kind))

/* 0x002D37F0, 0x24A0 bytes, matching. Draws a skill's plate at (x, y) in `layer`: the name (texture
 * 0x3F64, centred on 72 dots when `center`), then its level's digit after it, in another colour table
 * for the last level (0x3F7B) or when `extra` is set (0x3F80). */
#ifndef SW2E_PC
void func_002D37F0(int x, int y, int z, int grey, int alpha, int layer, int kind,
                   int level, int extra, int center, float scale)
{
#else                       /* second: tools/make_protos.py keeps the last definition's header */
void func_002D37F0(float scale, int x, int y, int z, int grey, int alpha, int layer, int kind,
                   int level, int extra, int center)
{
#endif
    u8 *h = func_001050F0();

    *(unsigned long long *)(h + 0x10) = 0x8000000044ULL;
    *(unsigned long long *)(h + 0x18) = 0x43;
    func_00105230(h, layer);
    if (kind < 9) {
        PL_TAB(g_004421F0, g_004421F4)
    } else if (kind == 9) {
        PL_PLATE(0x90, 0x10C)
    } else if (kind < 0x13) {
        PL_TAB(g_004421A0, g_004421A4)
    } else if (kind == 0x13) {
        PL_PLATE(0, 0x11C)
    } else if (kind < 0x27) {
        PL_TAB(g_004421A0, g_004421A4)
    } else if (kind == 0x27) {
        PL_TAB(g_004421A0, g_004421A4)
    }
}

/* MISSING ['0x428206', '0x428256', '0x4282f6', '0x4422d8', '0x4422dc', '0x4423a4', '0x4423cc', '0x44241c'] */



/* 0x002D7230, 0x198 bytes. */

void func_002D7230(float param_1, u8 *param_2, u8 *param_3)

{

    u8 * iVar1;



  

  param_1 = param_1 - *(float *)(param_3 + 0x54);

  if (3.1415927f < param_1) {

    param_1 = param_1 - 6.2831855f;

  }

  else if (param_1 < -3.1415927f) {

    param_1 = param_1 + 6.2831855f;

  }

  iVar1 = param_2;

  if (0.015707962f < ABS(param_1)) {

    if (0.0f <= param_1) {

      param_1 = 0.015707962f;

    }

    else {

      param_1 = -0.015707962f;

    }

    func_00204CD0(param_2,0x30000000);

    *(u32 *)(iVar1 + 0xbc) = *(u32 *)(iVar1 + 0xbc) | 0x100000;

  }

  else {

    *(u32 *)(iVar1 + 0xbc) = *(u32 *)(iVar1 + 0xbc) & 0xffefffff;

  }

  param_1 = *(float *)(param_3 + 0x54) + param_1;

  if (3.1415927f < param_1) {

    param_1 = param_1 - 6.2831855f;

  }

  else if (param_1 <= -3.1415927f) {

    param_1 = param_1 + 6.2831855f;

  }

  *(float *)(param_3 + 0x238) = param_1;

  *(u8 *)(param_3 + 0x27c) = *(u8 *)(param_3 + 0x27c) & 0xfe;

  *(float *)(param_3 + 0x54) = param_1;

  return;

}



/* MISSING ['0x45d5ec'] */



/* A two-frame streak packet: 4 vertices (texture, colour, place) after its header. */
typedef struct {
    int w[4];
} __attribute__((aligned(16))) StreakColour;
typedef struct {
    int st[4];                  /* (floats, copied as words) */
    StreakColour colour;
    float at[4];
} StreakVertex;
typedef struct {
    float head[4];
    StreakVertex v[4];
} StreakPacket;
typedef struct {
    float frame;                /* the texture cell shown */
    float unknown_04[3];
    StreakPacket packet[2];                    /* one per display buffer */
} Streak;

#ifdef SW2E_PC
#define g_00442E8C_AT ((int *)PS2_PTR(0x00442E8C))
#define g_00442E60_AT ((StreakColour *)PS2_PTR(0x00442E60))
#define STREAK_NODE_OF(i) (*(u8 *)PS2_PTR(0x0045CFD4 + (i)))
#else
extern u8 g_00442E60[];
extern u8 g_0042617D[];
extern u8 g_0045CFD4[4];
#define g_00442E8C_AT ((int *)g_00442E8C)
#define g_00442E60_AT ((StreakColour *)g_00442E60)
#define STREAK_NODE_OF(i) (*(u8 *)((int)g_0045CFD4 + (int)(i)))   /* the unit node end i follows */
#endif

/* 0x002EA600, 0x350 bytes. Steps the weapon streak `o` of the units `a` and `b` (two each: hands and
 * weapon nodes): opens its 4 effects of table 0x00442E8C (kind 1-3), or makes the open ones follow the
 * nodes, then moves the two streak packets one texture cell on (0.9 per frame) and writes the cell's
 * corners and the kind's colour into their 4 vertices. */
void func_002EA600(u8 *o, int a, int b, int kind)
{
    float uv[4];
    u8 *node[4];
    StreakColour colour;
    int rows;
    int columns;
    int effect;
    int fresh;
    u32 i;

    rows = g_0042610D[0];
    columns = g_0042610D[0x70];
    effect = g_00442E8C_AT[kind];
    func_0011EB80(&colour, &g_00442E60_AT[kind - 1], 0x10);
    fresh = 0;
    if (*(u32 *)(o + 0x10) != 0) {
        if (*(int *)((u8 *)PS2_PTR(*(u32 *)(o + 0x10)) + 0x24) != effect) {
            fresh = 1;
            func_002EA950((unsigned int *)o);
        }
    } else {
        fresh = 1;
    }
    for (i = 0; i < 4; i++) {
        u8 *unit = (u8 *)PS2_PTR(i < 2 ? a : b);

        if (*(int *)(unit + 0x11C) != 0) {
            node[i] = (u8 *)func_0016A170(unit, STREAK_NODE_OF(i));
            if (fresh) {
                g_70000D60 = 0;
                *(u32 *)(o + 0x10 + i * 4) = PS2_ADDR(func_001C8340(effect, node[i] + 0x30, 0, 1));
            } else if (*(u32 *)(o + 0x10 + i * 4) != 0) {
                *(u32 *)((u8 *)PS2_PTR(*(u32 *)(o + 0x10 + i * 4)) + 0xF0) = PS2_ADDR(node[i] + 0x30);
            }
        } else {
            func_002EA950((unsigned int *)o);
        }
    }
    for (i = 0; i < 2; i++) {
        Streak *s = (Streak *)(o + 0x20 + i * 0x1B0);
        StreakPacket *p = &s->packet[g_70000150];
        int cell, column, row;

        s->frame += 0.9f;
        if (s->frame > (float)(columns * rows))
            s->frame = 0.0f;
        cell = (int)s->frame;
        column = cell % columns;
        row = cell / columns;
        uv[0] = (float)column / (float)columns;
        uv[1] = (float)row / (float)rows;
        uv[2] = (float)(column + 1) / (float)columns;
        uv[3] = (float)(row + 1) / (float)rows;
        p->v[0].st[0] = ((int *)uv)[g_0045CFCC[0]];
        p->v[0].st[1] = ((int *)uv)[g_0045CFD0[0]];
        p->v[0].colour = colour;
        p->v[1].st[0] = ((int *)uv)[g_0045CFCC[1]];
        p->v[1].st[1] = ((int *)uv)[g_0045CFD0[1]];
        p->v[1].colour = colour;
        p->v[2].st[0] = ((int *)uv)[g_0045CFCC[2]];
        p->v[2].st[1] = ((int *)uv)[g_0045CFD0[2]];
        p->v[2].colour = colour;
        p->v[3].st[0] = ((int *)uv)[g_0045CFCC[3]];
        p->v[3].st[1] = ((int *)uv)[g_0045CFD0[3]];
        p->v[3].colour = colour;
    }
}



extern u8 g_00693970_g[];
extern u32 g_00669F74_g[];

typedef struct {
    ps2ptr unit[25];                     /* +0: the officers' records, the leader's first */
    u32 flags;                           /* +0x64 */
} BattleGroup;

#define GROUP_AT(i) ((BattleGroup *)(g_00693970_g + (i) * 0x68 + 0xE3E8))

/* The body of 0x0033B030 (tagged in emp_fld_group.c: the original has them in one file, static, which the
 * registers kept across the call show): the officers a group of side `v` may have. */
static int group_room(int v)
{
    return v == 0 ? 3 : 4;
}

/* Whether officer record `o` takes part (bit 0 set, none of 0x8C40002). */
static inline int officer_active(u8 *o)
{
    u32 f = *(u32 *)(o + 0x80);
    int on = 0;

    if ((f & 1) != 0 && (!((f & 0x8C40002) ? 1 : 0)) != 0)
        on = 1;
    return on;
}

/* The cell of map point (`x`, `z`), 5000 units a side. */
static inline void cell_at(u8 *out, float x, float z)
{
    out[0] = (int)x / 5000;
    out[1] = (int)z / 5000;
}

/* The officers of group `g`. */
static inline u32 group_count(BattleGroup *g)
{
    u32 k, n;

    for (k = n = 0; k < 13; k++)
        if (g->unit[k] != 0)
            n++;
    return n;
}

/* Side `s`'s wait goes down by one: whether it is over. */
static inline u8 wait_over(u32 s)
{
    *(int *)(g_00693970_g + s * 4 + 0x16C34) -= 1;
    return *(int *)(g_00693970_g + s * 4 + 0x16C34) <= 0;
}

#define GROUP_RANDOM() (*(u32 *)PS2_PTR(0x7000015C) = *(u32 *)PS2_PTR(0x7000015C) * 0x41C64E6D + 0x3039, \
                        *(u32 *)PS2_PTR(0x7000015C) >> 16 & 0xFFFF)

/* 0x0033E470, 0x3A8 bytes, matching. Each side's wait (+0x16C34) runs down; when it is over one of its officer groups with
 * room (13 places, 0x0033B030; one at random) gets the unit waiting to join it (0x0034ABD0), at the
 * side's own base nearest to the group, and the wait starts again. */

void func_0033E470(void)
{
    u32 sides, side;
    u8 *who;
    u32 i;
    BattleGroup *g;
    u8 *w, *from;
    u32 near;
    int j;
    BattleGroup *best;
    u8 *o, *place;
    u32 count;
    u8 *p;

    sides = g_00669F74_g[0];
    for (side = 0; side < sides; side++) {
        if (!wait_over(side))
            continue;
        best = 0;
        who = 0;
        for (i = 0; i < 16; i++) {
            g = GROUP_AT(func_0034A8D0(i));
            if ((g->flags & 1) == 0)
                continue;
            o = (u8 *)PS2_PTR(g->unit[0]);
            if (side != o[0x79] || !officer_active(o) || o[0x7A] == 3)
                continue;
            w = func_0034ABD0(i);
            if (w == 0)
                continue;
            if (group_count(g) < (u32)group_room(side)
                && (best == 0 || GROUP_RANDOM() % 100 < 10)) {
                best = g;
                who = w;
            }
        }
        if (best != 0) {
            u8 at[2] __attribute__((aligned(4)));
            u8 cell[2] __attribute__((aligned(4)));

            from = func_0033B730((u8 **)best);
            place = 0;
            near = 0xFFF;
            count = func_00215450();

            for (j = 0; j < count; j++) {
                p = func_00215460((u8)j);
                func_00215520(p, (u16 *)at);
                if (func_001F17B0(at, (u8)side) == 0)
                    continue;
                cell_at(cell, (float)(int)p[2] * 1000.0f + 500.0f, (float)(int)p[3] * 1000.0f + 500.0f);
                if (func_001F17B0(cell, (u8)side) != 0) {
                    u16 d = func_0018F6F0((u16 *)from, (u16 *)at, 0);

                    if (d < near) {
                        place = p;
                        near = d;
                    }
                }
            }
            if (place != 0) {
                func_00215520(place, (u16 *)at);
                func_0033E400((u8 **)best, PS2_ADDR(who), PS2_ADDR(at));
                *(int *)(g_00693970_g + side * 4 + 0x16C34) = GROUP_PAUSE(side);
            }
        }
    }
}



/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */



/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */

