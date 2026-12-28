/*
 * stage.c - the battlefield stage (original source file Stage.c: its name is passed to the file
 * loader at 0x00193B90 and 0x00194130). Written so far: the small functions from 0x00193450
 * (the layers, the frame step, the clean-up), which come just before the name's first use.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The stage keeps its state in the scratchpad: +0x870 the time, +0x874 / +0x878 the frame step
 * and its inverse, +0x87C the number of height layers, +0xB7C the layers' heights, +0x880 /
 * +0x884 two buffers, +0x890 / +0x910 / +0x990 two banks of three matrices, +0xA10 two banks
 * of ten vectors, +0xB90 the banks' rectangles.
 */

#define SW2E_FILE_STAGE_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original caller here passes the float last (same registers: a0-a2 then f12). */
#define SW2E_OWN_PROTO_func_001F6CA0
void func_001F6CA0(unsigned short, float *, unsigned int, float);
#define PLACE_001F6CA0(a, id, pos, g) func_001F6CA0(id, pos, g, a)
/* Here the third argument is a pointer (the definition takes its address as an int). */
#define SW2E_OWN_PROTO_func_00192F50
unsigned char func_00192F50(int, int, unsigned char *);
#else
#define PLACE_001F6CA0(a, id, pos, g) func_001F6CA0(a, id, pos, g)
#endif
/* These three take their floats last (the header still has the older order until it is made again). */
#ifndef SW2E_PC
#define func_00191260 old_00191260        /* the original caller here passes plain ints */
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_00191260
unsigned char *func_00191260(int, int, int, int, int);
#endif
extern float g_00429990[];                /* the fog scale of each layer */
extern float g_0045CDA4;                  /* (small data) the depth of the fog start */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC
/* v = v kept between lo (one value for its four numbers) and hi. */
static inline void v4_clamp(float lo, const void *hi, void *v)
{
    asm {
        .set noreorder
        mfc1 $9, lo
        lqc2 vf4, 0(v)
        lqc2 vf5, 0(hi)
        qmtc2 $9, vf6
        vmini.xyzw vf4, vf4, vf5
        vmaxx.xyzw vf4, vf4, vf6x
        sqc2 vf4, 0(v)
        .set reorder
    }
}

/* The eight corners of the box lo / hi: the bits of a corner's index choose hi for x (4), y (2)
 * and z (1). */
static inline void box_corners(const void *hi, const void *lo, void *out)
{
    asm {
        .set noreorder
        lqc2 vf3, 0(lo)
        lqc2 vf10, 0(hi)
        vmove.xyzw vf4, vf3
        vmove.xyzw vf5, vf3
        vmove.xyzw vf6, vf3
        vmove.xyzw vf7, vf10
        vmove.xyzw vf8, vf10
        vmove.xyzw vf9, vf10
        vmove.y vf5, vf10
        vmove.yz vf6, vf10
        vmove.yz vf7, vf3
        vmove.y vf8, vf3
        vmove.z vf4, vf10
        vmove.z vf9, vf3
        sqc2 vf3, 0(out)
        sqc2 vf4, 16(out)
        sqc2 vf5, 32(out)
        sqc2 vf6, 48(out)
        sqc2 vf7, 64(out)
        sqc2 vf8, 80(out)
        sqc2 vf9, 96(out)
        sqc2 vf10, 112(out)
        .set reorder
    }
}

/* lo / hi = the bounds of the eight points p moved by the matrix m. */
static inline void box_bounds(void *hi, const void *p, const void *m, void *lo)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(m)
        lqc2 vf5, 16(m)
        lqc2 vf6, 32(m)
        lqc2 vf7, 48(m)
        lqc2 vf8, 0(p)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        addi p, p, 16
        vmove.xyzw vf11, vf9
        vmove.xyzw vf12, vf9
        addi $7, $0, 7
    @loop:
        lqc2 vf8, 0(p)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        addi $7, $7, -1
        vmini.xyz vf11, vf11, vf9
        vmax.xyz vf12, vf12, vf9
        addi p, p, 16
        bne $0, $7, @loop
        vnop
        sqc2 vf11, 0(lo)
        sqc2 vf12, 0(hi)
        .set reorder
    }
}
#else
static inline void v4_clamp(float lo, const void *hi, void *v)
{
    const float *h = (const float *)hi;
    float *p = (float *)v;
    int k;

    for (k = 0; k < 4; k++)
        p[k] = f_max(f_min(p[k], h[k]), lo);
}

static inline void box_corners(const void *hi, const void *lo, void *out)
{
    const float *a = (const float *)lo, *b = (const float *)hi;
    float (*o)[4] = (float (*)[4])out;
    int k;

    for (k = 0; k < 8; k++) {
        o[k][0] = (k & 4) != 0 ? b[0] : a[0];
        o[k][1] = (k & 2) != 0 ? b[1] : a[1];
        o[k][2] = (k & 1) != 0 ? b[2] : a[2];
        o[k][3] = (k & 4) != 0 ? b[3] : a[3];
    }
}

static inline void box_bounds(void *hi, const void *p, const void *m, void *lo)
{
    float v[4], b[2][4];
    int i, k;

    for (i = 0; i < 8; i++) {
        m4_apply(v, m, (const float *)p + i * 4);
        if (i == 0) {
            v4_copy(b[0], v);
            v4_copy(b[1], v);
        }
        for (k = 0; k < 3; k++) {
            b[0][k] = f_min(b[0][k], v[k]);
            b[1][k] = f_max(b[1][k], v[k]);
        }
    }
    v4_copy(lo, b[0]);
    v4_copy(hi, b[1]);
}
#endif

extern u8 g_005BF440[];

#define SPAD(off) ((u8 *)PS2_PTR(0x70000000) + (off))
#define SP32(off) (*(u32 *)SPAD(off))
#define SPF(off)  (*(float *)SPAD(off))
#define SPP(off) PS2_LOADP(u8 *, SPAD(off))
#define SPP_SET(off, v) PS2_STOREP(u8 *, SPAD(off), v)
#define PTR4(o) PS2_LOADP(u8 *, ((u8 *)(o) + 4))
#define PTR4_SET(o, v) PS2_STOREP(u8 *, ((u8 *)(o) + 4), v)
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

extern u32 g_00669DB8[4];                /* (settings) +0: the game mode */
extern u32 g_00669F60[4];                /* (settings) +0: the battle flags */
extern int g_0045D2A8;                   /* (small data) slow motion */
extern float g_0045CC7C;                 /* (small data) the frame rate factor */

u8 *func_00194480(int k, int x, int z);
int func_00193620(float *p);
float func_00200110(u32 layer, float *v);
void func_001930D0(u32 layer, float *m);
void func_00196CB0(float r, u32 layer);
void func_00195920(u32 layer, float *m);
void func_00196B10(int bank);
void func_001970C0(void);
void func_001FC800(void);
void func_00247250(void);
u8 *func_00197130(u8 *p);
u8 *func_00197230(u8 *p);
void func_00193A70(void);
u32 func_001934D0(void);
void func_00193710(u32 bank, float *m);
void func_00193830(u32 bank);

/* The bank of layer `k` (layers 3 and 4 use the second one). */
#define BANK(k) (0x18 >> (k) & 1)

/* 0x001934D0, 0xC bytes, matching. The number of height layers. */
u32 func_001934D0(void)
{
    return SP32(0x87C);
}

/* 0x001934E0, 0x14 bytes, matching. The height of layer `i`. */
float func_001934E0(int i)
{
    return ((float *)SPAD(0xB7C))[i];
}

/* 0x00193500, 0x68 bytes, matching. The layer of height `h`: the first whose next layer's start plus 50
 * is below `h` (as the machine code compares), else the layer count. */
int func_00193500(float h)
{
    int i;

    for (i = 0; i < (int)SP32(0x87C); i++) {
        if (((float *)SPAD(0xB7C))[i + 1] + 50.0f < h)
            return i;
    }
    return i;
}

/* 0x00193570, 0xA4 bytes, matching. The layer under 3D point `p`: from its height down, the first with
 * ground at its 500-unit cell; 0 for none. */
int func_00193570(float *p)
{
    int cx = (int)(0.0019999999f * p[0]);   /* 1 / 500 as the game rounds it (0x3B03126E) */
    int cz = (int)(0.0019999999f * p[2]);
    int i = func_00193500(p[1]);

    func_0032E7B0();
    for (; i >= 1; i--) {
        if (func_00194480(i, cx, cz) != 0)
            return i;
    }
    return 0;
}

/* 0x00193620, 0xE4 bytes, matching. The same for ground that can be stood on (flag 1 of +7); layer 0
 * when the bottom one has flags 3, -1 for none. */
int func_00193620(float *p)
{
    int cx = (int)(0.0019999999f * p[0]);   /* 1 / 500 as the game rounds it */
    int cz = (int)(0.0019999999f * p[2]);
    int i = func_00193500(p[1]);
    u8 *g;

    func_0032E7B0();
    for (; i >= 1; i--) {
        g = func_00194480(i, cx, cz);
        if (g != 0) {
            u32 f = g[7] & 3;

            if (f & 1)
                return i;
        }
    }
    g = func_00194480(1, cx, cz);
    if (g != 0 && (g[7] & 3) != 0)
        return 0;
    return -1;
}

/* m (four rows) times each row of r, into out. */
static inline void mat_mul4(float *out, const float *m, const float *r)
{
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            out[i * 4 + k] = m[k] * r[i * 4] + m[4 + k] * r[i * 4 + 1] + m[8 + k] * r[i * 4 + 2]
                             + m[12 + k] * r[i * 4 + 3];
}

#define BANK_MATRIX(o) (SPAD(o) + bank * 0x40)   /* one of the two banks at scratchpad +o */

/* 0x00193710, 0x114 bytes, matching. Bank `bank`'s matrices from the camera's three (`m`: view, ?,
 * screen): the second with its depth row set (1.0202, -6060.6), then their products. */
void func_00193710(u32 bank, float *m)
{
    m4_copy(BANK_MATRIX(0x890), m + 16);
    *(float *)BANK_MATRIX(0x8B8) = 1.0202020f;
    *(float *)BANK_MATRIX(0x8C8) = -6060.606f;
    m4_mul(BANK_MATRIX(0x910), BANK_MATRIX(0x890), m);
    m4_mul(BANK_MATRIX(0x990), m + 32, BANK_MATRIX(0x910));
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_propagation off

/* 0x00193830, 0x7C bytes, matching. Bank `bank`'s ten vectors (func_002184D0). */
void func_00193830(u32 bank)
{
    int i;
    void *v;

    for (i = 0; i < 10; i++) {
        v = PS2_PTR(func_002184D0(0, i));
        v4_copy(SPAD(0xA10) + bank * 0xA0 + i * 0x10, v);
    }
}
#pragma pop

/* 0x00200110, 0x20 bytes, matching. Layer `layer`'s fog scale (0x00429990) times view `v`'s fog
 * (+0x238). */
float func_00200110(u32 layer, float *v)
{
    float f = g_00429990[layer];

    return f * *(float *)((u8 *)v + 0x238);
}

/* 0x001938B0, 0x90 bytes. Draws layer `layer` of the stage with the camera's matrices `m`. */
void func_001938B0(u32 layer, float *m)
{
    u32 b = BANK(layer);
    float t = func_00200110(layer, m);

    func_00193710(b, m);
    func_001930D0(layer, m);
    func_00196CB0(t, layer);
    func_00195920(layer, m);
    func_00193830(b);
    func_00196B10(b);
}

/* 0x00193940, 0x3C bytes, matching. The stage's other parts each frame. */
void func_00193940(void)
{
    func_00245D60();
    func_001F5020();
    func_001970C0();
    func_001FC800();
    func_003BF820();
}

/* 0x00193980, 0xD0 bytes, matching. The stage's frame step from `dt` (by the frame rate factor, a
 * quarter of it in slow motion, unless battle flag 0x100000): +0x874 = 50 dt, +0x878 its
 * inverse added to the time. */
void func_00193980(float dt)
{
    if (0.0001f <= dt) {
        if ((g_00669F60[0] & 0x100000) == 0) {
            if (g_0045D2A8 != 0)
                dt = dt / (g_0045CC7C * 0.25f);
            else
                dt = dt / g_0045CC7C;
        }
        SPF(0x874) = dt * 50.0f;
        SPF(0x878) = 1.0f / SPF(0x874);
        SPF(0x870) = SPF(0x870) + SPF(0x878);
        func_0027E470();
        func_00247250();
    }
}

/* 0x00193A50, 0x1C bytes, matching. Saves the stage models' states (func_00197130). */
u8 *func_00193A50(u8 *p)
{
    return func_00197130(p);
}

/* 0x00193A70, 0x24 bytes, matching. func_00197230 with func_002EFB00(5). */
void func_00193A70(void)
{
    func_00197230((u8 *)PS2_PTR(func_002EFB00(5)));
}

/* 0x00193AA0, 0xE4 bytes, matching. Frees the stage's buffers (the five maps' and four layers' in game
 * mode 2). */
void func_00193AA0(void)
{
    u32 k;
    u8 *q;

    if (g_00669DB8[0] == 2) {
        for (k = 0; k < 5; k++) {
            q = SPAD(0xB68) + k * 4;
            if (PS2_LOADP(u8 *, q) != 0) {
                func_00102EC0(PS2_LOADP(u8 *, q));
                PS2_STOREP(u8 *, q, 0);
            }
        }
        for (k = 1; k < 5; k++) {
            q = SPAD(0xB54) + k * 4;
            if (PS2_LOADP(u8 *, q) != 0) {
                func_00102EC0(PS2_LOADP(u8 *, q));
                PS2_STOREP(u8 *, q, 0);
            }
        }
    }
    if (SPP(0x884) != 0) {
        func_00102EC0(SPP(0x884));
        SPP_SET(0x884, 0);
    }
    if (SPP(0x880) != 0) {
        func_00102EC0(SPP(0x880));
        SPP_SET(0x880, 0);
    }
}

extern u32 g_00669F98[];
extern u8 g_00669D60[];
extern u32 g_00669DC0[];                   /* (settings) +0: the scenario */
#ifdef SW2E_PC
extern ps2ptr g_005BA694_a;                   /* the scenario table's entries (100 bytes each) */
#define g_005BA694 ((u8 *)PS2_PTR(g_005BA694_a))
#define g_005BA694_SET(v) (g_005BA694_a = PS2_ADDR(v))
#else
extern u8 *g_005BA694[];
#define g_005BA694 (g_005BA694[0])
#define g_005BA694_a (*(ps2ptr *)&g_005BA694)
#define g_005BA694_SET(v) (g_005BA694 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D2F4_a;                   /* (small data) the stage table file (+4: its data) */
#define g_0045D2F4 ((u8 *)PS2_PTR(g_0045D2F4_a))
#define g_0045D2F4_SET(v) (g_0045D2F4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F4;
#define g_0045D2F4_a (*(ps2ptr *)&g_0045D2F4)
#define g_0045D2F4_SET(v) (g_0045D2F4 = (v))
#endif
extern int g_00669F6C[4];                /* (settings) +0: the game mode (1: ?) */
extern const char g_004253D0[];          /* "Stage.c" */

void func_00195EF0(void);
void func_00197420(void);
void func_00195D20(void);
void func_00195DB0(void);
void func_00196530(void);
u32 func_00196540(u8 *h);
void func_001966C0(u8 *a, u8 *b, u32 c);
void func_00197470(u8 *a);
void func_00196980(void);
void func_00193AA0(void);

/* The scenario of the stage (fixed ones in game modes 2 and 3). */
static inline int stage_scenario(void)
{
    int s;

    if (*(int *)(g_00669D60 + 0x58) == 2)
        s = (int)g_00669DC0[(int)g_00669F98[0] % 5];
    else
        s = (int)g_00669DC0[0];
    if (g_00669DB8[0] == 2)
        s = 0x54;
    else if (g_00669DB8[0] == 3)
        s = 0x55;
    return s;
}

/* 0x00193B90, 0x1A8 bytes, matching. Loads the stage's two files: an event's (entries 0x917 / 0x9D1 +
 * n) or the scenario's map's (0x8FC / 0x9B6 + map). */
void func_00193B90(void)
{
    int ev = -1;

    if (func_0032E7B0() != 0)
        ev = func_0032F090(func_0032F780());
    if (ev != -1) {
        SPP_SET(0x880, func_001026D0(1, ev + 0x917, 0, 1, 0, 0, g_004253D0, 0x495));
        SPP_SET(0x884, func_001026D0(1, ev + 0x9D1, 0, 1, 0, 0, g_004253D0, 0x496));
    } else {
        u32 m = *(unsigned short *)(g_005BA694 + stage_scenario() * 100 + 2);

        SPP_SET(0x880, func_001026D0(1, m + 0x8FC, 0, 1, 0, 0, g_004253D0, 0x49A));
        SPP_SET(0x884, func_001026D0(1, m + 0x9B6, 0, 1, 0, 0, g_004253D0, 0x49B));
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00193D40, 0x15C bytes, matching. Sets the number of height layers (none in game mode 2) and their
 * heights: the stage's base height and every 1000 above (negative: Y points down). */
void func_00193D40(u32 n)
{
    SP32(0x87C) = n;
    if (g_00669DB8[0] == 2)
        SP32(0x87C) = 0;
    if (func_001934D0() != 0 || g_00669DB8[0] == 2) {
        int k;

        for (k = 0; k < 5; k++) {
            ((float *)SPAD(0xB7C))[k] = (float)(int)*(u16 *)SPP(0xB50);
            ((float *)SPAD(0xB7C))[k] += (float)k * 1000.0f;
            ((float *)SPAD(0xB7C))[k] *= -1.0f;
        }
    }
    func_00195EF0();
}
#pragma pop

static inline int stage_scenario2(void)
{
    int s;

    if (g_00669DB8[0] == 2)
        s = (int)g_00669DC0[(int)g_00669F98[0] % 5];
    else
        s = (int)g_00669DC0[0];
    if (g_00669DB8[0] == 2)
        s = 0x54;
    else if (g_00669DB8[0] == 3)
        s = 0x55;
    return s;
}

/* 0x00193EA0, 0x10C bytes. Clears the stage's state and grids; its record from the stage table
 * (by the scenario's map, or the fixed one of mode 2). */
void func_00193EA0(void)
{
    u8 *r;
    u8 *t = PTR4(g_0045D2F4) + 4;

    if (g_00669DB8[0] == 2)
        r = t + 0x2E0;
    else
        r = t + *(unsigned short *)(g_005BA694 + stage_scenario2() * 100 + 2) * 0x10;
    func_00118850(SPAD(0x870), 0x330);
    func_00118850((u8 *)g_005BF440, 0x131A0);
    SPP_SET(0xB50, r);
    SPF(0x874) = 50.0f;
    SPF(0x878) = 0.02f;
}

/* 0x00193FB0, 0x3C bytes, matching. Shuts the stage down. */
void func_00193FB0(void)
{
    func_00197420();
    func_00195D20();
    func_00195DB0();
    func_001F4940();
    func_00193AA0();
}

/* 0x00193FF0, 0x1C bytes, matching. func_00196530. */
void func_00193FF0(void)
{
    func_00196530();
}

/* 0x00194010, 0xE8 bytes, matching. Sets the stage up: its state, its files (the first one's offsets
 * made into addresses), its layers, its parts and its other data. */
void func_00194010(void)
{
    u32 *p;
    u32 k;
    u32 d;
    u32 a;
    u32 b;
    u32 c;

    func_00193EA0();
    func_00193B90();
    p = (u32 *)SPP(0x880);
    for (k = 0; k < p[0]; k++)
        p[1 + k] = p[1 + k] + (u32)PS2_ADDR(p);
    d = p[1];
    a = p[2];
    b = p[3];
    c = p[4];
    func_001F4DC0();
    func_00193D40(func_00196540((u8 *)PS2_PTR(d)));
    func_001966C0((u8 *)PS2_PTR(a), (u8 *)PS2_PTR(b), c);
    func_00197470(SPP(0x884));
    func_00196980();
    if (g_00669F6C[0] == 1)
        func_00193A70();
    func_0027F2C0();
}

/* 0x00194100, 0x2C bytes, matching. Frees the stage table file. */
void func_00194100(void)
{
    if (g_0045D2F4 != 0) {
        func_00102EC0(g_0045D2F4);
        g_0045D2F4_SET(0);
    }
}

/* The ground grid (scratchpad +0x7F0: cells of 0x14 bytes, +0x840 / +0x841 its width and
 * height in 500-unit cells) and the layers' grids (+0x7F4 + 4k: 50 x 50 cells of 12 bytes from
 * cell +0x842 + 2k). */
#define GRID_W (*(u8 *)SPAD(0x840))
#define GRID_H (*(u8 *)SPAD(0x841))



/* 0x00194130, 0x84 bytes, matching. Loads the stage table (LINKDATA entry 0x34), its offsets made into
 * addresses. */
void func_00194130(void)
{
    u32 k;

    g_0045D2F4_SET((u8 *)func_001026D0(1, 0x34, 0, 1, 0, 0, g_004253D0, 0x591));
    for (k = 0; k < ((u32 *)g_0045D2F4)[0]; k++)
        ((u32 *)g_0045D2F4)[1 + k] += (u32)PS2_ADDR(g_0045D2F4);
    func_0027F6D0((u32 *)PS2_PTR(((u32 *)g_0045D2F4)[2]));
}

/* 0x001941C0, 0xA0 bytes, matching. The terrain kind of ground type `t` (0x15-0x26; others are kept). */
int func_001941C0(int t)
{
    switch (t) {
    case 0x15:
    case 0x22:
        return 3;
    case 0x16:
    case 0x1F:
        return 4;
    case 0x17:
        return 2;
    case 0x18:
        return 0xF;
    case 0x19:
        return 0x14;
    case 0x1A:
    case 0x26:
        return 0xC;
    case 0x1B:
        return 0x12;
    case 0x1C:
        return 0x10;
    case 0x1D:
    case 0x1E:
        return 9;
    case 0x20:
        return 0x11;
    case 0x21:
        return 1;
    case 0x23:
    case 0x24:
        return 6;
    case 0x25:
        return 0;
    }
    return t;
}

/* 0x00194260, 0x30 bytes, matching. Whether ground type `t` is of terrain kind `k`. */
int func_00194260(int k, int t)
{
    return k == func_001941C0(t);
}

/* 0x00194290, 0xC bytes, matching. */
u32 func_00194290(void)
{
    return SP32(0x814);
}

/* 0x001942A0, 0xC bytes, matching. */
u32 func_001942A0(void)
{
    return SP32(0x818);
}

/* 0x001942B0, 0xC bytes, matching. */
u32 func_001942B0(void)
{
    return SP32(0x81C);
}

/* 0x001942C0, 0x20 bytes, matching. */
u32 func_001942C0(void)
{
    return func_001942A0() + 0x50;
}

/* 0x001942E0, 0x48 bytes, matching. Whether cell (x, z) is on the ground grid. */
int func_001942E0(int x, int z)
{
    return x >= 0 && z >= 0 && x < GRID_W && z < GRID_H;
}

/* 0x00194330, 0x80 bytes, matching. Cell (x, z) kept on the grid. */
void func_00194330(u8 *out, int x, int z)
{
    x = x > 0 ? x : 0;
    z = z > 0 ? z : 0;
    out[0] = (int)(GRID_W - 1) < x ? GRID_W - 1 : x;
    out[1] = (int)(GRID_H - 1) < z ? GRID_H - 1 : z;
}

/* 0x001943B0, 0x38 bytes, matching. A point kept inside the stage's bounds (+0x830) and above 0.0001. */
void func_001943B0(float *p)
{
    v4_clamp(0.0001f, SPAD(0x830), p);
}

/* 0x001943F0, 0x58 bytes, matching. The four corners of grid cell (x, z). */
void func_001943F0(u8 **out, int x, int z)
{
    u8 *c = SPP(0x7F0) + (x + (GRID_W + 1) * z) * 0x14;

    out[0] = c;
    c = c + 0x14;
    out[1] = c;
    c = c + GRID_W * 0x14;
    out[2] = c;
    out[3] = c + 0x14;
}

/* 0x00194450, 0x2C bytes, matching. Grid corner (x, z). */
u8 *func_00194450(int x, int z)
{
    return SPP(0x7F0) + (x + (GRID_W + 1) * z) * 0x14;
}

/* 0x00194480, 0xA4 bytes, matching. Layer `k`'s cell at grid cell (x, z) (0 off it or without ground). */
u8 *func_00194480(int k, int x, int z)
{
    u8 *c, *o = SPAD(0x842) + k * 2;

    x = x - o[0];
    z = z - o[1];
    if (x < 0 || z < 0 || x > 0x31 || z >= 0x32)
        return 0;
    c = PS2_LOADP(u8 *, SPAD(0) + k * 4 + 0x7F4) + (x + z * 0x32) * 0xC;
    if ((c[7] & 3) == 0)
        return 0;
    return c;
}

/* 0x00194530, 0x24 bytes, matching. The current bank's entry for the frame parity (+0x7E0). */
u32 func_00194530(void)
{
    return *(u32 *)(SPAD(0x7E0) + SP32(0x88C) * 8 + SP32(0x150) * 4);
}

/* 0x00194560, 0xC bytes, matching. */
u32 func_00194560(void)
{
    return SP32(0x808);
}

/* 0x00194570, 0xC bytes, matching. */
u32 func_00194570(void)
{
    return SP32(0x80C);
}

/* 0x00194580, 0xC bytes, matching. */
u32 func_00194580(void)
{
    return SP32(0x810);
}

/* 0x00194590, 0x20 bytes, matching. The value of grid corner (x, z). */
u32 func_00194590(int x, int z)
{
    return *(u32 *)func_00194450(x, z);
}

/* 0x001945B0, 0x30 bytes, matching. The value of layer `k`'s cell (0 for none). */
u32 func_001945B0(int k, int x, int z)
{
    u8 *c = func_00194480(k, x, z);

    if (c == 0)
        return 0;
    return *(u32 *)c;
}

/* 0x001945E0, 0xB4 bytes, matching. The value at cell (x, z) of layer `k` (the ground grid without
 * layers or for layer 0, except in game mode 2). */
u32 func_001945E0(int k, int x, int z)
{
    if ((func_001934D0() != 0 && k != 0) || g_00669DB8[0] == 2) {
        u8 *c = func_00194480(k, x, z);

        if (c == 0)
            return 0;
        return *(u32 *)c;
    }
    if (func_001942E0(x, z) != 0)
        return func_00194590(x, z);
    return 0;
}

/* 0x001946A0, 0x118 bytes, matching. The value under 3D point `p` if its cell has one of `flags` (the
 * ground grid's +0x13 or the layer's +0xB). */
u32 func_001946A0(float *p, u8 flags)
{
    int x = (int)(p[0] * 0.001999999862f), z = (int)(p[2] * 0.001999999862f), k;
    u8 *c;

    if (func_001942E0(x, z) == 0)
        return 0;
    if (func_001934D0() != 0 && (k = func_00193620(p)) > 0) {
        c = func_00194480(k, x, z);
        if (c == 0)
            return 0;
        if (c[0xB] & flags)
            return *(u32 *)c;
        return 0;
    }
    c = func_00194450(x, z);
    if ((c[0x13] & flags) == 0)
        return 0;
    return *(u32 *)c;
}

/* 0x001947C0, 0x78 bytes, matching. Marks grid corner (x, z) with `flags` (+0x13), flag 0x40 of +0xE
 * with `f`, its value `v` (when not 0); its kind (+0xC). */
u8 func_001947C0(int x, int z, u32 v, u8 flags, int f)
{
    u8 *c = func_00194450(x, z);

    c[0x13] |= flags;
    if (f != 0)
        ((struct { u8 a : 6; u8 b : 1; } *)(c + 0xE))->b = 1;
    if (v != 0)
        *(u32 *)c = v;
    return c[0xC] & 0x7F;
}

/* 0x00194840, 0x5C bytes, matching. The same for layer `k`'s cell (+0xB, kind +6); 9 for none. */
u8 func_00194840(int k, int x, int z, u32 v, u8 flags)
{
    u8 *c = func_00194480(k, x, z);

    if (c == 0)
        return 9;
    c[0xB] |= flags;
    if (v != 0)
        *(u32 *)c = v;
    return c[6] & 0x7F;
}

/* 0x001948A0, 0xA8 bytes, matching. Bits 2-4 of the cell's height byte (+0xD on the grid, +7 on a
 * layer). */
u32 func_001948A0(int k, int x, int z)
{
    if ((func_001934D0() != 0 && k != 0) || g_00669DB8[0] == 2) {
        u8 *c = func_00194480(k, x, z);

        if (c == 0)
            return 0;
        return ((struct { u8 a : 2; u8 h : 3; } *)(c + 7))->h;
    }
    return ((struct { u8 a : 2; u8 h : 3; } *)(func_00194450(x, z) + 0xD))->h;
}

/* 0x00194950, 0x3C bytes, matching. Grid corner (x, z)'s direction (+0xE, 8 without flag 0x20). */
u32 func_00194950(int x, int z)
{
    u8 *c = func_00194450(x, z);

    if (((struct { u8 a : 5; u8 b : 1; } *)(c + 0xE))->b)
        return ((struct { u8 d : 3; } *)(c + 0xE))->d;
    return 8;
}

/* 0x00194990, 0x24 bytes, matching. Grid corner (x, z)'s kind. */
u8 func_00194990(int x, int z)
{
    return func_00194450(x, z)[0xC] & 0x7F;
}

void func_002011B0(void);
void func_00200CE0(int a);
void func_002003D0(void);
void func_002013E0(void);
void func_00201030(void);
void func_00201470(void);
void func_00200EF0(void);
void func_00200AB0(void);
void func_001949C0(void);

/* The larger / smaller of two ints. */
#define IMAX(a, b) ((int)(a) < (int)(b) ? (int)(b) : (int)(a))
#define IMIN(a, b) ((int)(b) < (int)(a) ? (int)(b) : (int)(a))

/* 0x00194B30, 0x1D8 bytes. Marks in the row bits `rows` (one u32 per row of rectangle `r`) the
 * 2 x 2 cells around the camera's eye and the 2 x 2 cells about three cells ahead of it (along
 * its view +0x1E0), kept inside the rectangle. */
static void func_00194B30(u8 *cam, u8 *r, u32 *rows)
{
    int x0 = r[0], z0 = r[1];
    int ex = (int)(0.0019999999f * *(float *)(cam + 0x1C0) - 0.5f);
    int ez = (int)(0.0019999999f * *(float *)(cam + 0x1C8) - 0.5f);
    int ax, az;
    u32 m1, m2, *p1, *p2;

    ex = IMAX(x0, ex);
    ez = IMAX(z0, ez);
    ex = IMIN(ex, r[2] - 2);
    ez = IMIN(ez, r[3] - 2);
    ax = ex + (int)(*(float *)(cam + 0x1E0) * 2.9f);
    az = ez + (int)(*(float *)(cam + 0x1E8) * 2.9f);
    ax = IMAX(x0, ax);
    az = IMAX(z0, az);
    ax = IMIN(ax, r[2] - 2);
    az = IMIN(az, r[3] - 2);
    p1 = rows + (ez - z0);
    p2 = rows + (az - z0);
    m1 = 3 << (ex - x0);
    m2 = 3 << (ax - x0);
    p1[0] |= m1;
    p1[1] |= m1;
    p2[0] |= m1;
    p2[1] |= m1;
    p1[0] |= m2;
    p1[1] |= m2;
    p2[0] |= m2;
    p2[1] |= m2;
}

/* ---- Which ground cells a view draws (row bit masks, one u32 per row of the rectangle) ---- */

extern float g_0045D468[2];              /* (small data) per view: the fog ratio */
extern u8 g_00669D60[];                  /* the settings */

float fabsf(float x);

#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm volatile { abs.s r, a }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif

/* Is the turned point q within `tol` of the middle of view `v` (+0x200) across the screen? */
#define ON_SCREEN(v, q, tol) (f_abs(*(float *)((v) + 0x200) - (q)[0] / (q)[3]) < (tol))
#define VIEW_EYE(v) ((v) + 0x1C0)
#define VIEW_MATRIX(v) ((v) + 0x100)

/* Marks the 2 x 2 cells from (col, row) of rectangle `r` in `rows`. */
static inline void mark_cells(u32 *rows, u8 *r, int col, int row)
{
    u32 m = 3 << (col - r[0]);
    u32 *p = rows + (row - r[1]);

    p[0] |= m;
    p[1] |= m;
}

/* 0x00194D10, 0x380 bytes, matching. The cells of rectangle `r` view `v` sees on flat layers: each cell
 * corner within 5000 of the eye on screen at its ground height (or 2000 lower), farther ones
 * within the fog (`far2`) at its height; then the cells around the eye (0x00194B30). */
void func_00194D10(u8 *v, u8 *r, u32 *rows, float far2)
{
    float q[4], p[4];
    float tol = 0.5f * *(float *)(v + 0x1F8), y, d2;
    float step = 500.0f;
    int col, row;
    u8 *g;

    row = r[1];
    p[3] = 1.0f;
    p[2] = step * (float)row;
    for (; row < r[3] - 1; row++) {
        g = func_00194450(r[0] + 1, row + 1);
        col = r[0];
        p[0] = step * (float)col;
        p[2] += step;
        for (; col < r[2] - 1; col++, g += 0x14) {
            p[0] += step;
            d2 = v_distxz2(p, VIEW_EYE(v));
            if (!(2.5e+07f <= d2)) {
                y = (float)*(short *)(g + 4);
                p[1] = y;
                m4_apply(q, VIEW_MATRIX(v), p);
                if (ON_SCREEN(v, q, tol)) {
                    mark_cells(rows, r, col, row);
                } else {
                    p[1] = y - 2000.0f;
                    m4_apply(q, VIEW_MATRIX(v), p);
                    if (ON_SCREEN(v, q, tol))
                        mark_cells(rows, r, col, row);
                }
            } else if (!(far2 <= d2)) {
                p[1] = (float)*(short *)(g + 4);
                m4_apply(q, VIEW_MATRIX(v), p);
                if (ON_SCREEN(v, q, tol))
                    mark_cells(rows, r, col, row);
            }
        }
    }
    func_00194B30(v, r, rows);
}

/* 0x00195090, 0x2F4 bytes, matching. The same on a raised layer of height `h`: corners tested at h + 1000
 * (near ones also at h - 2000). */
void func_00195090(u8 *v, u8 *r, u32 *rows, float h, float far2)
{
    float q[4], p[4];
    float tol = 0.5f * *(float *)(v + 0x1F8), d2;
    float step = 500.0f;
    int col, row;

    row = r[1];
    p[3] = 1.0f;
    p[2] = step * (float)row;
    for (; row < r[3] - 1; row++) {
        col = r[0];
        p[0] = step * (float)col;
        p[2] += step;
        for (; col < r[2] - 1; col++) {
            p[0] += step;
            d2 = v_distxz2(p, VIEW_EYE(v));
            if (!(2.5e+07f <= d2)) {
                p[1] = 1000.0f + h;
                m4_apply(q, VIEW_MATRIX(v), p);
                if (ON_SCREEN(v, q, tol)) {
                    mark_cells(rows, r, col, row);
                } else {
                    p[1] = h - 2000.0f;
                    m4_apply(q, VIEW_MATRIX(v), p);
                    if (ON_SCREEN(v, q, tol))
                        mark_cells(rows, r, col, row);
                }
            } else if (!(far2 <= d2)) {
                p[1] = 1000.0f + h;
                m4_apply(q, VIEW_MATRIX(v), p);
                if (ON_SCREEN(v, q, tol))
                    mark_cells(rows, r, col, row);
            }
        }
    }
    func_00194B30(v, r, rows);
}

/* 0x00195390, 0x30C bytes, matching. The same for the overhead view (layer 1): all corners within 2000
 * of the eye, the others within 1.05 times the fog on screen at their ground height (h + 1000
 * on a raised layer), the margin widening with the distance. */
void func_00195390(u8 *v, u8 *r, u32 *rows, float h, float far2)
{
    float q[4], tol;
    int col, row;
    float d2;
    u8 *g;
    float p[4], step;

    tol = 0.5f * *(float *)(v + 0x1F8);
    far2 *= 1.1024998f;
    row = r[1];
    step = 500.0f;
    p[3] = 1.0f;
    p[2] = step * (float)row;
    for (; row < r[3] - 1; row++) {
        col = r[0];
        p[0] = step * (float)col;
        p[2] += step;
        for (; col < r[2] - 1; col++, g += 0x14) {
            p[0] += step;
            d2 = v_distxz2(p, VIEW_EYE(v));
            if (!(4.0e+06f <= d2)) {
                mark_cells(rows, r, col, row);
            } else if (!(far2 <= d2)) {
                if (h != 0.0f) {
                    p[1] = 1000.0f + h;
                } else {
                    g = func_00194450(col + 1, row + 1);
                    p[1] = (float)*(short *)(g + 4);
                }
                m4_apply(q, VIEW_MATRIX(v), p);
                if (ON_SCREEN(v, q, tol * (2.0f - d2 / far2)))
                    mark_cells(rows, r, col, row);
            }
        }
    }
}

/* 0x001956A0, 0x278 bytes, matching. The 5000-wide areas view `v` sees (five around the eye, shifted
 * along the view): their corners on screen and within 20000 of the eye. */
void func_001956A0(u8 *v, u32 *rows)
{
    float q[4], p[4];
    float tol = 0.5f * *(float *)(v + 0x1F8);
    int x1, z1, col, row;
    int x0 = (int)(0.5f + (2.5f * (*(float *)(v + 0x1E0) - 1.0f) + 0.00019999998f * *(float *)(v + 0x1C0)));
    int z0 = (int)(0.5f + (2.5f * (*(float *)(v + 0x1E8) - 1.0f) + 0.00019999998f * *(float *)(v + 0x1C8)));
    int w = (*SPAD(0x840) + 9) / 10, hgt = (*SPAD(0x841) + 9) / 10;

    x1 = x0 + 5 < w ? x0 + 5 : w;
    z1 = z0 + 5 < hgt ? z0 + 5 : hgt;
    x0 = x0 < 0 ? 0 : x0;
    z0 = z0 < 0 ? 0 : z0;
    p[1] = 0.0f;
    p[2] = 5000.0f * (float)z0;
    p[3] = 1.0f;
    for (row = z0; row < z1 - 1; row++) {
        p[0] = 5000.0f * (float)x0;
        p[2] += 5000.0f;
        for (col = x0; col < x1 - 1; col++) {
            p[0] += 5000.0f;
            m4_apply(q, VIEW_MATRIX(v), p);
            if (ON_SCREEN(v, q, tol) && !(4.0e+08f <= v_distxz2(p, VIEW_EYE(v)))) {
                rows[row] |= 3 << col;
                rows[row + 1] |= 3 << col;
            }
        }
    }
}

/* The layer bits of view `b` (SP 0xB98). */
#define SPB(b) (*((u8 *)PS2_PTR(0x70000000) + (b) + 0xB98))
/* The layers seen from layer `g`. */
#ifdef SW2E_PC
#define SEEN_LAYERS(b, g, cell) func_00192F50(b, g, PS2_ADDR(cell))
#else
#define SEEN_LAYERS(b, g, cell) func_00192F50(b, g, cell)
#endif

/* 1 if the view's fog is full (nothing dimmed). */
static inline int layers_clear(u32 b)
{
    return g_0045D468[b] >= 1.0f;
}

/* 0x001930D0, 0x374 bytes, matching. Which height layers view layer `layer` (bank 0 or 1) shows this
 * frame (SP 0xB98 + bank: a bit per layer, 0x80 while fogged): mode 2 maps the bottom one;
 * without layers 0x41; else the layer under the eye (0x00193620) with its cell grid cleared and
 * the four others filled, plus the layers its cell sees (0x00192F50); all of them when none
 * is under the eye. */
void func_001930D0(u32 layer, float *m)
{
    float *eye = m + 0x70;
    u32 b = BANK(layer);
    u8 cell[2];
    int g;
    int i;
    u8 *grid;

    if (*(int *)(g_00669D60 + 0x58) == 2) {
        SPB(b) = 1;
        if (layers_clear(b) == 0)
            SPB(b) |= 0x80;
        return;
    }
    if (func_001934D0() == 0) {
        SPB(b) = 0x41;
        if (layers_clear(b) == 0)
            SPB(b) |= 0x80;
        return;
    }
    cell[0] = (u8)(eye[0] * 0.0019999999f);
    cell[1] = (u8)(eye[2] * 0.0019999999f);
    g = func_00193620(eye);
    if (g == -1) {
        grid = (u8 *)g_005BF440 + b * 0x98D0;
        func_001185B0(grid, 0x1E9);
        grid += 0x1E90;
        for (i = 1; i < 5; i++, grid += 0x1E90)
            func_001185E0(grid, 0x1E90, 0xFF);
        SPB(b) = 1;
        SPB(b) |= SEEN_LAYERS(b, -1, cell);
    } else {
        i = 0;
        grid = (u8 *)g_005BF440 + b * 0x98D0;
        for (; i < 5; i++, grid += 0x1E90) {
            if (g == i)
                func_001185B0(grid, 0x1E9);
            else
                func_001185E0(grid, 0x1E90, 0xFF);
        }
        SPB(b) = 1 << g;
        SPB(b) |= SEEN_LAYERS(b, g, cell);
    }
    if (layers_clear(b) != 0)
        SPB(b) &= 0x7F;
}

/* 0x00195920, 0x2F4 bytes, matching. The ground cells view layer `layer` draws: the rectangle around the
 * eye shifted along the view (15 cells for the main views, 22 for the others; 0x00191260), the
 * cells seen (by layer and height: 0x00195390 overhead, 0x00194D10 flat, 0x00195090 raised;
 * SP 0xBA0 + bank * 0x60) and the large areas (0x001956A0, SP 0xC80 + bank * 0x70). */
void func_00195920(u32 layer, float *m)
{
    float at[4];
    u8 *v = (u8 *)m;
    u32 b = BANK(layer);
    int n = ((0xC >> layer) & 1) ? 0xF : 0x16;
    float fog = func_00200110(layer, (float *)v), h = 0.0f, half, x, z;
    int x0, z0, x1, z1;
    u8 *r;
    u32 *rows;

    if (func_001934D0() != 0) {
        int g = func_00193620((float *)(v + 0x1C0));

        if (g >= 0)
            h = func_001934E0(g);
    } else if (g_00669DB8[0] == 2) {
        h = func_001934E0(0);
    }
    at[0] = x = *(float *)(v + 0x1E0);
    at[1] = 0.0f;
    at[2] = z = *(float *)(v + 0x1E8);
    at[3] = 0.0f;
    v4_normal(at, at);
    half = 0.5f * (float)(n - 1);
    x0 = (int)(0.0f + half * (x - 1.0f) + 0.0019999999f * *(float *)(v + 0x1C0));
    z0 = (int)(0.0f + half * (z - 1.0f) + 0.0019999999f * *(float *)(v + 0x1C8));
    x1 = x0 + n < *SPAD(0x840) ? x0 + n : *SPAD(0x840);
    z1 = z0 + n < *SPAD(0x841) ? z0 + n : *SPAD(0x841);
    x0 = x0 < 0 ? 0 : x0;
    z0 = z0 < 0 ? 0 : z0;
    x1 = x1 < 0 ? 0 : x1;
    z1 = z1 < 0 ? 0 : z1;
    r = func_00191260(b, x0, z0, x1, z1);
    rows = (u32 *)(SPAD(0xBA0) + b * 0x60);
    fog = fog * fog;
    func_001185B0(rows, 6);
    if (layer == 1)
        func_00195390(v, r, rows, h, fog);
    else if (h != 0.0f)
        func_00195090(v, r, rows, h, fog);
    else
        func_00194D10(v, r, rows, fog);
    rows = (u32 *)(SPAD(0xC80) + b * 0x70);
    func_001185B0(rows, 7);
    func_001956A0(v, rows);
}

/* 0x00195C20, 0x3C bytes, matching. Draws layer 5 of the stage. */
void func_00195C20(void)
{
    func_00191240(5);
    func_002011B0();
    func_00200CE0(1);
    func_002003D0();
    func_002013E0();
}

/* 0x00195C60, 0x74 bytes, matching. Draws the stage's extra pass (flag 0x80 of the bank's layer bits),
 * not for layers 2, 3 and 4. */
void func_00195C60(void)
{
    if ((((u8 *)SPAD(0) + SP32(0x88C))[0xB98] & 0x80) && (0xC >> SP32(0x888) & 1) == 0
        && SP32(0x888) != 4) {
        func_00201030();
        func_00200CE0(0);
        func_002003D0();
        func_00201470();
    }
}

/* 0x00195CE0, 0x38 bytes, matching. Draws the stage's ground. */
void func_00195CE0(void)
{
    SP32(0x768) = 0;
    func_00200EF0();
    func_00200AB0();
    func_001949C0();
    func_002013E0();
}

/* 0x00195D20, 0x84 bytes, matching. Frees the stage's two pairs of buffers (+0x7E0). */
void func_00195D20(void)
{
    int k;

    for (k = 0; k < 2; k++) {
        u8 *a = SPAD(0x7E0) + k * 8, *b = SPAD(0x7E4) + k * 8;

        if (PS2_LOADP(u8 *, a) != 0) {
            func_00102EC0(PS2_LOADP(u8 *, a));
            PS2_STOREP(u8 *, a, 0);
        }
        if (PS2_LOADP(u8 *, b) != 0) {
            func_00102EC0(PS2_LOADP(u8 *, b));
            PS2_STOREP(u8 *, b, 0);
        }
    }
}

/* 0x00195DB0, 0x8 bytes, matching. Nothing. */
void func_00195DB0(void)
{
}

/* 0x00195DC0, 0x68 bytes, matching. Fills `n` 0x70-byte records with the template at +0x770. */
void func_00195DC0(u8 *p, u32 n)
{
    u32 k;

    for (k = 0; k < n; k++) {
        u8 *q = p;

        p += 0x70;
        func_00118AC0((unsigned int *)(q), SPAD(0x770), 0x70);
    }
}

/* 0x00195E30, 0xC0 bytes, matching. The draw slot of layer `k` (2-5: 1-4, with `alt` 5-8; 0 / 9 for the
 * others). */
int func_00195E30(int k, int alt)
{
    int r = 0;

    if (alt != 0) {
        switch (k) {
        case 2:
            r = 5;
            break;
        case 3:
            r = 6;
            break;
        case 4:
            r = 7;
            break;
        case 5:
            r = 8;
            break;
        default:
            r = 9;
            break;
        }
    } else {
        switch (k) {
        case 2:
            r = 1;
            break;
        case 3:
            r = 2;
            break;
        case 4:
            r = 3;
            break;
        case 5:
            r = 4;
            break;
        }
    }
    return r;
}

/* The stage's objects (0x005D25E0): +0 their count, +4 their ids (u16), +8 their points (16
 * bytes), +0xC words, +0x10 bytes; +0x18 / +0x1C / +0x20 / +0x24 / +0x28 counters, +0x2C a flag;
 * +0x30 two banks of 10 light matrices (0x280 bytes each) and +0x530 their colour matrices; +0xA30
 * four slots; +0xAD0 per bank the squared draw distances (3); +0xAE8 / +0xAEC the object followed. */
extern u32 g_005D25E0[];
#ifdef SW2E_PC
extern ps2ptr g_005D25E4_a;
#define g_005D25E4 ((u16 *)PS2_PTR(g_005D25E4_a))
#define g_005D25E4_SET(v) (g_005D25E4_a = PS2_ADDR(v))
#else
extern u16 *g_005D25E4[];
#define g_005D25E4 (g_005D25E4[0])
#define g_005D25E4_a (*(ps2ptr *)&g_005D25E4)
#define g_005D25E4_SET(v) (g_005D25E4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005D25E8_a;
#define g_005D25E8 ((u8 *)PS2_PTR(g_005D25E8_a))
#define g_005D25E8_SET(v) (g_005D25E8_a = PS2_ADDR(v))
#else
extern u8 *g_005D25E8[];
#define g_005D25E8 (g_005D25E8[0])
#define g_005D25E8_a (*(ps2ptr *)&g_005D25E8)
#define g_005D25E8_SET(v) (g_005D25E8 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005D25EC_a;
#define g_005D25EC ((u32 *)PS2_PTR(g_005D25EC_a))
#define g_005D25EC_SET(v) (g_005D25EC_a = PS2_ADDR(v))
#else
extern u32 *g_005D25EC[];
#define g_005D25EC (g_005D25EC[0])
#define g_005D25EC_a (*(ps2ptr *)&g_005D25EC)
#define g_005D25EC_SET(v) (g_005D25EC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005D25F0_a;
#define g_005D25F0 ((u8 *)PS2_PTR(g_005D25F0_a))
#define g_005D25F0_SET(v) (g_005D25F0_a = PS2_ADDR(v))
#else
extern u8 *g_005D25F0[];
#define g_005D25F0 (g_005D25F0[0])
#define g_005D25F0_a (*(ps2ptr *)&g_005D25F0)
#define g_005D25F0_SET(v) (g_005D25F0 = (v))
#endif
#ifdef SW2E_PC
extern u32 g_005D25F8;
#else
extern u32 g_005D25F8[];
#define g_005D25F8 (g_005D25F8[0])
#endif
extern u32 g_005D25FC[];
extern u32 g_005D260C[];
extern u32 g_005D2608[];
extern u32 g_005D2604[];
extern u32 g_005D2600[];
extern u32 g_005D3010[4];
extern float g_005D30B0[2][3];
extern u32 g_005D30C8[];
#ifdef SW2E_PC
extern ps2ptr g_005D30CC_a;
#define g_005D30CC ((u8 *)PS2_PTR(g_005D30CC_a))
#define g_005D30CC_SET(v) (g_005D30CC_a = PS2_ADDR(v))
#else
extern u8 *g_005D30CC[];
#define g_005D30CC (g_005D30CC[0])
#define g_005D30CC_a (*(ps2ptr *)&g_005D30CC)
#define g_005D30CC_SET(v) (g_005D30CC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D460_a;                   /* (small data) the light set */
#define g_0045D460 ((u8 *)PS2_PTR(g_0045D460_a))
#define g_0045D460_SET(v) (g_0045D460_a = PS2_ADDR(v))
#else
extern u8 *g_0045D460;
#define g_0045D460_a (*(ps2ptr *)&g_0045D460)
#define g_0045D460_SET(v) (g_0045D460 = (v))
#endif

void func_00195DC0(u8 *p, u32 n);
void func_00143268(void *m, void *a, void *b, void *c);
void func_00143328(void *m, void *a, void *b, void *c, void *d);

/* 0x00196530, 0x8 bytes, matching. Nothing. */
void func_00196530(void)
{
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00196540, 0x174 bytes, matching. Opens the stage file's header (`h`, copied to +0x770): the ground
 * grid (+0x80), the layers' grids (+0x84-+0x94, with layers), three more tables
 * (+0x98-+0xA0), the stage's bounds, and two pairs of 0x34F-record buffers. Returns the number
 * of layers. */
u32 func_00196540(u8 *h)
{
    int k;
    float w, d;
    u8 *p, *q;

    func_00118AC0((void *)SPAD(0x770), h, 0x100);
    SPP_SET(0x7F0, h + *(int *)(h + 0x80));
    if (SP32(0x84C) != 0) {
        for (k = 0; k < 5; k++)
            SPP_SET(0x7F4 + k * 4, h + *(int *)(h + 0x84 + k * 4));
    }
    SPP_SET(0x808, h + *(int *)(h + 0x98));
    SPP_SET(0x80C, h + *(int *)(h + 0x9C));
    SPP_SET(0x810, h + *(int *)(h + 0xA0));
    w = (float)(int)(GRID_W - 1) + 0.0001f;
    d = (float)(int)(GRID_H - 1) + 0.0001f;
    SPF(0x830) = w;
    SPF(0x834) = w;
    SPF(0x838) = d;
    SPF(0x83C) = d;
    k = 0;
    p = SPAD(0x7E0);
    q = SPAD(0x7E4);
    for (; k < 2; k++, p += 8, q += 8) {
        u8 *b = func_00102D30(0x17290);

        PS2_STOREP(u8 *, p, b);
        func_00195DC0(b, 0x34F);
        b = func_00102D30(0x17290);
        PS2_STOREP(u8 *, q, b);
        func_00195DC0(b, 0x34F);
    }
    return SP32(0x84C);
}
#pragma pop

/* Makes a list's offsets (count +0x38, table +0x3C of 16-byte entries) into addresses; entries
 * of kind 0x18000 (+8) get flag +0x10. */
static inline void open_list(u8 *l)
{
    u32 *e = (u32 *)(l + *(int *)(l + 0x3C) * 0x10), k;

    PS2_STOREP(u32 *, (l + 0x3C), e);
    for (k = 0; k < *(u32 *)(l + 0x38); k++, e += 4) {
        u8 *o = l + e[0] * 0x10;

        e[0] = (u32)PS2_ADDR(o);
        if ((u8)((*(u32 *)(o + 8) & 0x38000) >> 15) == 3)
            *(u32 *)(o + 0x10) = 1;
    }
}

/* 0x001966C0, 0x114 bytes, matching. Opens the stage's two object lists and keeps them (+0x814, +0x818)
 * with `c` (+0x81C). */
void func_001966C0(u8 *a, u8 *b, u32 c)
{
    open_list(a);
    open_list(b);
    SPP_SET(0x814, a);
    SPP_SET(0x818, b);
    SP32(0x81C) = c;
    func_00107440((unsigned char *)PS2_PTR(c), 0x1320, 0x3ED8);
}

/* 0x001967E0, 0x64 bytes, matching. The eight corners of the box from `b[0]` (min) to `b[1]` (max). */
void func_001967E0(float *out, float *b)
{
    box_corners(b + 4, b, out);
}

/* 0x00196850, 0xA8 bytes, matching. The box `b` turned by `m`: the min and max of its eight corners. */
void func_00196850(float *out, float *m, float *b)
{
    float c[8][4];

    func_001967E0(c[0], b);
    box_bounds(out + 4, c[0], m, out);
}

/* 0x00196900, 0x18 bytes, matching. Object `i`'s id. */
static u16 func_00196900(int i)
{
    return g_005D25E4[i];
}

/* 0x00196920, 0x14 bytes, matching. Object `i`'s point. */
u8 *func_00196920(int i)
{
    return g_005D25E8 + i * 0x10;
}

/* 0x00196940, 0x18 bytes, matching. Object `i`'s angle. */
static float func_00196940(int i)
{
    return *(float *)&g_005D25EC[i];
}

/* 0x00196960, 0x14 bytes, matching. Object `i`'s byte. */
static u8 func_00196960(int i)
{
    return g_005D25F0[i];
}

/* 0x00196980, 0x84 bytes, matching. Places every stage object (func_001F6CA0). */
void func_00196980(void)
{
    u32 k;

    for (k = 0; k < g_005D25E0[0]; k++) {
        u16 id = func_00196900(k);
        u8 *p = func_00196920(k);
        float a = func_00196940(k);

        PLACE_001F6CA0(a, id, (float *)p, func_00196960(k));
    }
}

/* 0x00196A10, 0xC bytes, matching. */
u32 func_00196A10(void)
{
    return (*g_005D2600);
}

/* 0x00196A20, 0x18 bytes, matching. */
u32 func_00196A20(void)
{
    return (*g_005D2600)++;
}

/* 0x00196A40, 0xC bytes, matching. */
u32 func_00196A40(void)
{
    return (*g_005D2604);
}

/* 0x00196A50, 0x44 bytes, matching. Counts one (+0x24, or +0x18 with the flag). */
u32 func_00196A50(void)
{
    if (!(*g_005D260C))
        return (*g_005D2604)++;
    return g_005D25F8++;
}

/* 0x00196AA0, 0xC bytes, matching. */
u32 func_00196AA0(void)
{
    return (*g_005D2608);
}

/* 0x00196AB0, 0x44 bytes, matching. Counts one (+0x28, or +0x1C with the flag); returns the count
 * before. */
u32 func_00196AB0(void)
{
    if (!(*g_005D260C))
        return (*g_005D2608)++;
    return (*g_005D25FC)++;
}

/* 0x00196B00, 0xC bytes, matching. The flag. */
u32 func_00196B00(void)
{
    return (*g_005D260C);
}

typedef struct {
    u8 _0[0x30];
    float light[2][10][4][4];               /* +0x030: the light matrices per bank */
    float colour[2][10][4][4];              /* +0x530: the colour matrices per bank */
} StageLights;

/* 0x00196B10, 0x134 bytes. Bank `bank`'s ten light matrices and colour matrices from the ten
 * lights (func_002184D0). */
void func_00196B10(int bank)
{
    float nl[4][4], cl[4][4];
    StageLights *s = (StageLights *)g_005D25E0;
    int k;
    u32 *l1;

    for (k = 0; k < 10; k++) {
        l1 = (u32 *)PS2_PTR(func_002184D0(1, k));
        func_00143268(nl, g_0045D460 + 0x10, PS2_PTR(0x700000C0), PS2_PTR(0x700000C0));
        func_00143328(cl, PS2_PTR(func_002184D0(2, k)), PS2_PTR(0x700000C0), PS2_PTR(0x700000C0), l1);
        m4_mul(s->light[bank][k], cl, nl);
        func_00143328(s->colour[bank][k], PS2_PTR(0x700000C0), PS2_PTR(0x700000C0), PS2_PTR(0x700000C0), l1);
    }
}

/* 0x00196C50, 0x28 bytes, matching. The current bank's colour matrices. */
u8 *func_00196C50(void)
{
    return (u8 *)g_005D25E0 + SP32(0x88C) * 0x280 + 0x530;
}

/* 0x00196C80, 0x28 bytes, matching. The current bank's light matrices. */
u8 *func_00196C80(void)
{
    return (u8 *)g_005D25E0 + SP32(0x88C) * 0x280 + 0x30;
}

/* 0x00196CB0, 0x90 bytes, matching. Layer `layer`'s squared draw distances from `r`: r², 1% of it and 4
 * times it (layers 2 and 3: 1e6 and 4e8). */
void func_00196CB0(float r, u32 layer)
{
    float *d = (float *)((u8 *)g_005D25E0 + (0x18 >> layer & 1) * 12 + 0xAD0);

    r = r * r;
    d[0] = r;
    if ((0xC >> layer & 1) != 0) {
        d[1] = 1000000.0f;
        d[2] = 400000000.0f;
    } else {
        d[1] = r * 0.01f;
        d[2] = r * 4.0f;
    }
}

/* 0x00196D40, 0x30 bytes, matching. Squared draw distance `i` of the current bank. */
float func_00196D40(int i)
{
    return g_005D30B0[SP32(0x88C)][i];
}

/* 0x00196D70, 0x50 bytes, matching. Puts `x` in the first free of the four slots. Whether there was one. */
int func_00196D70(u32 x)
{
    u32 k;

    for (k = 0; k < 4; k++) {
        if (*(u32 *)((u8 *)g_005D25E0 + k * 4 + 0xA30) == 0) {
            g_005D3010[k] = x;
            return 1;
        }
    }
    return 0;
}

/* 0x00196DC0, 0x50 bytes, matching. Frees the slot holding `x`. */
int func_00196DC0(u32 x)
{
    u32 k;

    for (k = 0; k < 4; k++) {
        if (x == *(u32 *)((u8 *)g_005D25E0 + k * 4 + 0xA30)) {
            g_005D3010[k] = 0;
            return 1;
        }
    }
    return 0;
}

/* 0x00196E10, 0x68 bytes, matching. Follows the first model (of the list at the scratchpad's +0x1D0) of
 * kind above 0xC with `x`. */
void func_00196E10(u32 x)
{
    u32 n = func_00196A10(), k;
    u8 *m = SPP(0x1D0);

    for (k = 0; k < n; k++, m += 0x70) {
        if (m[0x68] >= 0xD) {
            g_005D30C8[0] = x;
            PS2_STOREP(u8 *, (u8 *)g_005D25E0 + 0xAEC, m);
            break;
        }
    }
}

/* 0x00196E80, 0x14 bytes, matching. Stops following. */
void func_00196E80(void)
{
    g_005D30C8[0] = 0;
    PS2_STOREP(u8 *, (u8 *)g_005D25E0 + 0xAEC, 0);
}

extern u8 *g_005D3020[4];                /* four stage parts drawn */
extern u8 *g_005D3030[0x20];             /* 32 animated stage parts */
#ifdef SW2E_PC
extern u32 g_005D25F4;
#else
extern u32 g_005D25F4[];
#define g_005D25F4 (g_005D25F4[0])
#endif
extern void (*g_00412490[])(float k, u8 *m);   /* model updates by kind (+0x68) */
extern u8 g_00574DE0[][0x630];           /* the units */

void func_00247410(void);
void func_002474A0(void);
void func_001F6FF0(void);
void func_001FF0C0(void);
void func_00247970(void);
void func_001FFF00(void);
void func_001FFF10(u32 a, u32 b);
void func_001FF0D0(void);
void func_00197300(u32 *f);
void func_001972F0(void);

/* 0x00196EA0, 0x170 bytes, matching. Updates the four slotted models (those of a unit with flag 8 of
 * +0x198 in its own way, the others by their kind), or (battle flag 0x100000) the followed one. */
void func_00196EA0(void)
{
    u8 *m;
    u32 k;

    if (g_00669F60[0] & 0x100000) {
        if (g_005D30C8[0] != 0)
            func_001FF8F0(PS2_LOADP(u8 *, (u8 *)g_005D25E0 + 0xAEC), (u8 *)PS2_PTR(g_005D30C8[0]));
    } else {
        for (k = 0; k < 4; k++) {
            m = (u8 *)PS2_PTR(*(u32 *)((u8 *)g_005D25E0 + k * 4 + 0xA30));
            if (m == 0)
                continue;
            if ((u32)m[0x6B] < 0x8F
                && ((struct { signed char a : 3; signed char b : 1; } *)&g_00574DE0[m[0x6B]][0x198])->b) {
                func_001F4FB0((u32)((m - SPP(0x1D0)) / 0x70) / 0x70, SP32(0x88C));
                func_001FBE60(0.15f, PS2_ADDR(m));
            } else {
                g_00412490[m[0x68]](1.0f, m);
            }
        }
    }
}

/* 0x00197010, 0x40 bytes, matching. Puts `p` in the first free slot of the four drawn parts. */
void func_00197010(u8 *p)
{
#ifdef SW2E_PC
    int k;

    for (k = 0; k < 4; k++) {               /* (the slots are PS2 addresses on the PC) */
        if (g_005D3020[k] == 0) {
            g_005D3020[k] = p;
            break;
        }
    }
#else
    u8 **q = g_005D3020;
    int k;

    for (k = 0; k < 4; k++, q++) {
        if (*q == 0) {
            *q = p;
            break;
        }
    }
#endif
}

/* 0x00197050, 0x30 bytes, matching. Drawn part `k`'s +0x40 (0 for none). */
u8 *func_00197050(int k)
{
    u8 *p = g_005D3020[k];

    if (p == 0)
        return 0;
    return p + 0x40;
}

/* 0x00197080, 0x40 bytes, matching. Puts `p` in the first free slot of the 32 animated parts. */
void func_00197080(u8 *p)
{
#ifdef SW2E_PC
    int k;

    for (k = 0; k < 0x20; k++) {            /* (the slots are PS2 addresses on the PC) */
        if (g_005D3030[k] == 0) {
            g_005D3030[k] = p;
            break;
        }
    }
#else
    u8 **q = g_005D3030;
    int k;

    for (k = 0; k < 0x20; k++, q++) {
        if (*q == 0) {
            *q = p;
            break;
        }
    }
#endif
}

/* Whether part `p` is in state 0 (+0x69 low three bits). */
static inline int part_idle(u8 *p)
{
    return !(p[0x69] & 7);
}

/* 0x001970C0, 0x6C bytes, matching. Animates the animated parts (those of state 0 in +0x69) up to the
 * first empty slot. */
void func_001970C0(void)
{
#ifndef SW2E_PC
    u8 **q = g_005D3030;
#endif
    int k;

#ifdef SW2E_PC
    for (k = 0; k < 0x20; k++) {            /* (the slots are PS2 addresses on the PC) */
        u8 *p = g_005D3030[k];
#else
    for (k = 0; k < 0x20; k++, q++) {
        u8 *p = *q;
#endif

        if (p == 0)
            return;
        if (part_idle(p))
            func_0020FFB0(p + 0x40);
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00197130, 0x100 bytes, matching. Saves the stage models' states (+0x69, a byte each, 0x2800 in all);
 * returns the end. */
u8 *func_00197130(u8 *p)
{
    u32 n = func_00196A10(), k;
    u8 *m;

    func_00247410();
    m = SPP(0x1D0);
    for (k = 0; k < n; k++, m += 0x70)
        *p++ = m[0x69];
    for (; k < 0x2800; k++)
        *p++ = 0;
    func_002474A0();
    return p;
}
#pragma pop

/* 0x00197230, 0xB8 bytes, matching. Restores them (not for models func_001FF160 keeps); returns the
 * end. */
u8 *func_00197230(u8 *p)
{
    u32 n = func_00196A10(), k;
    u8 *m = SPP(0x1D0);

    for (k = 0; k < n; k++, m += 0x70) {
        if (func_001FF160(*(u16 *)(m + 0x54)) != 0)
            p++;
        else
            m[0x69] = *p++;
    }
    for (; k < 0x2800; k++)
        p++;
    return p;
}

/* 0x001972F0, 0x8 bytes, matching. Nothing. */
void func_001972F0(void)
{
}

/* 0x00197300, 0x114 bytes, matching. Opens the stage objects' file (its offsets made into addresses):
 * count, ids, points, words, bytes; places them (counting as the flag says) and sets up the
 * model pools (mode 2: fixed sizes). */
void func_00197300(u32 *f)
{
    u32 k;

    func_00118850((unsigned char *)(g_005D25E0), 0xAF0);
    for (k = 0; k < f[0]; k++)
        f[1 + k] = f[1 + k] + (u32)PS2_ADDR(f);
    g_005D25E0[0] = *(u32 *)PS2_PTR(f[1]);
    g_005D25E4_SET((u16 *)PS2_PTR(f[2]));
    g_005D25E8_SET((u8 *)PS2_PTR(f[3]));
    g_005D25EC_SET((u32 *)PS2_PTR(f[4]));
    g_005D25F0_SET((u8 *)PS2_PTR(f[5]));
    g_005D25F4 = g_005D25E0[0];
    if (g_00669DB8[0] == 2) {
        g_005D25F8 = 40000;
        (*g_005D25FC) = 5000;
        func_001F70A0(0x4B0, g_005D25F8, (*g_005D25FC));
    } else {
        (*g_005D260C) = 1;
        func_00196980();
        (*g_005D260C) = 0;
        func_001F70A0(g_005D25F4, g_005D25F8, (*g_005D25FC));
    }
}

/* 0x00197420, 0x4C bytes, matching. Shuts the stage's model parts down. */
void func_00197420(void)
{
    func_001F6FF0();
    func_001FF0C0();
    func_00247970();
    func_0027F430();
    func_001972F0();
    func_001FFF00();
    func_002080E0();
}

/* 0x00197470, 0x9C bytes, matching. Opens the second stage file (its offsets made into addresses): two
 * pairs of tables, the objects (not in mode 2), the rest. */
void func_00197470(u8 *file)
{
    u32 *f = (u32 *)file, k;

    for (k = 0; k < f[0]; k++)
        f[1 + k] = f[1 + k] + (u32)PS2_ADDR(f);
    func_001FFF10(f[1], f[3]);
    func_00208140((unsigned char *)PS2_PTR(f[2]), (unsigned int *)PS2_PTR(f[4]));
    if (g_00669DB8[0] != 2)
        func_00197300((u32 *)PS2_PTR(f[5]));
    func_0027F5D0();
    func_002479C0();
    func_001FF0D0();
}

/* The surface kind of a terrain vertex / cell byte (bits 2-4). */
#define KIND(p, o) (((p)[o] & 0x1F) >> 2)

/* 0x00195EF0, 0x640 bytes, matching. Gives the terrain its sound / footstep kinds: in mode 2 each cell of
 * layer 0 from its kind; else each cell of every layer (0..0x84C) by whether its centre is in water
 * (func_00190610), each vertex (+0xC) by whether its 1/10 cell is (func_00190590), then each
 * cell's corner pattern (+0xE: bit 5 mixed, low 3 bits which corners differ). */
typedef struct { u8 kind : 7; u8 top : 1; } SndBits;
typedef struct { u8 a : 2; u8 k : 3; } KindBits;
typedef struct { u8 d : 3; u8 a : 2; u8 mixed : 1; } CornerBits;
#define KB(p, o) (((KindBits *)((p) + (o)))->k)
#define SB(p, o) (((SndBits *)((p) + (o)))->kind)
#define CB(p) ((CornerBits *)((p) + 0xE))

void func_00195EF0(void)
{
    int x, z, l;
    float pos[4];

    if (*(int *)g_00669DB8 == 2) {
        for (z = 0; z < (int)GRID_H; z++)
            for (x = 0; x < (int)GRID_W; x++) {
                u8 *c = func_00194480(0, x, z);

                if (c != 0) {
                    pos[0] = ((float)x + 0.5f) * 500.0f;
                    pos[1] = func_001934E0(0);
                    pos[3] = 1.0f;
                    pos[2] = ((float)z + 0.5f) * 500.0f;
                    SB(c, 6) = func_00195E30(KB(c, 7), 0);
                }
            }
        return;
    }
    if (func_001934D0() != 0) {
        for (l = 0; l <= (int)SP32(0x84C); l++)
            for (z = 0; z < (int)GRID_H; z++)
                for (x = 0; x < (int)GRID_W; x++) {
                    u8 *c = func_00194480(l, x, z);

                    if (c != 0) {
                        pos[0] = ((float)x + 0.5f) * 500.0f;
                        pos[1] = func_001934E0(l);
                        pos[3] = 1.0f;
                        pos[2] = ((float)z + 0.5f) * 500.0f;
                        if (func_00190610(pos, 0x80) != 0)
                            SB(c, 6) = func_00195E30(KB(c, 7), 1);
                        else
                            SB(c, 6) = func_00195E30(KB(c, 7), 0);
                    }
                }
    }
    for (z = 0; z < (int)(GRID_H + 1); z++) {
        u8 *v = SPP(0x7F0) + (GRID_W + 1) * z * 0x14;

        for (x = 0; x < (int)(GRID_W + 1); x++, v += 0x14) {
            u8 cell[2];

            cell[0] = (u8)(x / 10);
            cell[1] = (u8)(z / 10);
            if (func_00190590(cell, 0x80) != 0)
                SB(v, 0xC) = func_00195E30(KB(v, 0xD), 1);
            else
                SB(v, 0xC) = func_00195E30(KB(v, 0xD), 0);
        }
    }
    for (z = 0; z < (int)GRID_H; z++)
        for (x = 0; x < (int)GRID_W; x++) {
            u8 *q[4];

            func_001943F0(q, x, z);
            if (KB(q[0], 0xD) != KB(q[1], 0xD)) {
                CB(q[0])->mixed = 1;
                if (KB(q[1], 0xD) == KB(q[2], 0xD))
                    CB(q[0])->d = 1;
                else if (KB(q[1], 0xD) == KB(q[3], 0xD))
                    CB(q[0])->d = 0;
                else
                    CB(q[0])->d = 7;
            } else if (KB(q[0], 0xD) != KB(q[2], 0xD)) {
                CB(q[0])->mixed = 1;
                if (KB(q[2], 0xD) == KB(q[3], 0xD))
                    CB(q[0])->d = 2;
                else
                    CB(q[0])->d = 3;
            } else if (KB(q[0], 0xD) != KB(q[3], 0xD)) {
                CB(q[0])->mixed = 1;
                CB(q[0])->d = 1;
            }
        }
}

/* ---- The stage's GS set-up packets (0x00201030-0x0020159C, parts) ---- */

#define PK_AT() ((u8 *)PS2_PTR(SP32(0x158)))  /* (scratchpad) the packet pointer */

/* Puts a DMA cnt tag of `qwc` quadwords and the VIF words `v1`, `v2`; returns the u64 data after. */
static inline unsigned long long *pk_cnt(u32 qwc, u32 v1, u32 v2)
{
#ifndef SW2E_PC
    u32 **c = (u32 **)0x70000158;
    u32 *w = *c;

    w[0] = 0x10000000 | qwc;
    w[1] = 0;
    *c = w + 2;
    *(*c)++ = v1;
    *(*c)++ = v2;
    return (unsigned long long *)*c;
#else
    u32 *w = (u32 *)PK_AT();

    w[0] = 0x10000000 | qwc;
    w[1] = 0;
    w[2] = v1;
    w[3] = v2;
    SP32(0x158) = PS2_ADDR(w + 4);
    return (unsigned long long *)(w + 4);
#endif
}

/* Puts a DMA tag (`a`, `b`) and two VIF words `v1`, `v2` into the packet. */
static inline void pk_tag(u32 a, u32 b, u32 v1, u32 v2)
{
#ifndef SW2E_PC
    u32 **c = (u32 **)0x70000158;
    u32 *w = *c;

    w[0] = a;
    w[1] = b;
    *c = w + 2;
    *(*c)++ = v1;
    *(*c)++ = v2;
#else
    u32 *w = (u32 *)PK_AT();

    w[0] = a;
    w[1] = b;
    w[2] = v1;
    w[3] = v2;
    SP32(0x158) = PS2_ADDR(w + 4);
#endif
}

/* Puts one quadword (`lo`, `hi`) into the packet. */
static inline void pk_q(unsigned long long lo, unsigned long long hi)
{
#ifndef SW2E_PC
    unsigned long long **c = (unsigned long long **)0x70000158;
    unsigned long long *q = *c;

    q[0] = lo;
    q[1] = hi;
    *c = q + 2;
#else
    unsigned long long *q = (unsigned long long *)PK_AT();

    q[0] = lo;
    q[1] = hi;
    SP32(0x158) = PS2_ADDR(q + 2);
#endif
}

/* 0x00201030, 0x174 bytes, matching. The extra pass's GS set-up: FLUSH, then A+D: PRMODECONT 0x60,
 * TEX0 from the scratchpad's TEX0 (0x70000760 points to it), TEX1 0, ALPHA 0x44, CLAMP 0x5000D
 * (TEST), TEXA? (0x3D) the colour of texture entry 7 (0x002185B0), z writes off. */
void func_00201030(void)
{
    unsigned long long tex0 = *(unsigned long long *)PS2_PTR(SP32(0x760));
    u8 *c = (u8 *)PS2_PTR(func_002185B0(7, 0));

    pk_cnt(8, 0x11000000, 0x50000008);
    pk_q(0x1000000000008007ULL, 0xE);
    pk_q(0x60, 0x14);
    pk_q(tex0, 6);
    pk_q(0, 8);
    pk_q(0x44, 0x42);
    pk_q(0x5000D, 0x47);
    pk_q((unsigned long long)c[0] | (unsigned long long)c[1] << 8 | (unsigned long long)c[2] << 16, 0x3D);
    pk_q((unsigned long long)(u32)func_00100FE0() | 0x3A000000, 0x4E);
}

/* 0x002011B0, 0x230 bytes, matching. Layer 5's GS set-up: the stage texture (file 0x001942B0, TEX0 at
 * 0x1320 / CLUT 0x3ED8 by 0x00107480), grey colour, z writes off, then the upload of its
 * 256 x 256 8-bit image (BITBLTBUF 0x1320 width 4, IMAGE of 0x1000 quadwords from the file's
 * image, +0xC its header size), left open (DIRECTHL 0x1000 after a ref tag). */
void func_002011B0(void)
{
    u8 *img = func_00106F10((u8 *)PS2_PTR(func_001942B0()));
    u8 *data = img + *(u16 *)(img + 0xC);
    unsigned long long tex0 = func_00107480((u8 *)PS2_PTR(func_001942B0()), 0x1320, 0x3ED8);
    u32 *w;

    pk_cnt(0xD, 0, 0x5100000D);
    pk_q(0x100000000000000BULL, 0xE);
    pk_q(0x60, 0x14);
    pk_q(tex0, 6);
    pk_q(0, 8);
    pk_q(0x44, 0x42);
    pk_q(0x5000D, 0x47);
    pk_q(0x808080, 0x3D);
    pk_q((unsigned long long)(u32)func_00100FE0() | 0x3A000000, 0x4E);
    pk_q(0x1304132000000000ULL, 0x50);
    pk_q(0, 0x51);
    pk_q(0x10000000100ULL, 0x52);
    pk_q(0, 0x53);
    pk_q(0x0800000000009000ULL, 0);
#ifndef SW2E_PC
    {
        u32 **c = (u32 **)0x70000158;

        w = *c;
        w[0] = 0x30001000;
        w[1] = (u32)data;
        *c = w + 2;
        *(*c)++ = 0;
        *(*c)++ = 0x51001000;
    }
#else
    w = (u32 *)PK_AT();
    w[0] = 0x30001000;
    w[1] = PS2_ADDR(data);
    w[2] = 0;
    w[3] = 0x51001000;
    SP32(0x158) = PS2_ADDR(w + 4);
#endif
}

/* 0x002013E0, 0x88 bytes, matching. Ends a stage pass: FLUSH, then PRMODECONT 0x60. */
void func_002013E0(void)
{
    pk_cnt(2, 0x11000000, 0x50000002);
    pk_q(0x1000000000008001ULL, 0xE);
    pk_q(0x60, 0x14);
}

/* 0x00201470, 0x130 bytes, matching. Ends the extra pass: TEST 0x32001, PRIM sprite (0x46), a colour
 * (RGBAQ q 1.0) and a sprite over the whole drawing area (x 0x7000-0x9000, y +-0xE00 by the
 * frame's line step). */
void func_00201470(void)
{
    pk_cnt(6, 0x11000000, 0x50000006);
    pk_q(0x1000000000008005ULL, 0xE);
    pk_q(0x32001, 0x47);
    pk_q(0x46, 0);
    pk_q(0x3F80000000000000ULL, 1);
    pk_q((unsigned long long)(long long)(-0xE00 / *(int *)SPAD(0x154) + 0x8000) << 16 | 0x7000, 5);
    pk_q((unsigned long long)(long long)(0xE00 / *(int *)SPAD(0x154) + 0x8000) << 16 | 0x9000, 5);
}

#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;                   /* (small data) the camera */
#define STG_CAM ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#define STG_CAM g_0045D2C0
#endif

/* (scratchpad) the packet pointer, as something to read and set */
#ifdef SW2E_PC
#define PK_SET(p) (SP32(0x158) = PS2_ADDR(p))
#else
#define PK_SET(p) (*(u8 **)0x70000158 = (u8 *)(p))
#endif

/* Copies one matrix / one vector from `src` into the packet. */
#define PK_MATRIX(src) do { m4_copy(PK_AT(), src); PK_SET(PK_AT() + 0x40); } while (0)
#define PK_VECTOR(src) do { v4_copy(PK_AT(), src); PK_SET(PK_AT() + 0x10); } while (0)

extern u8 g_003F9680[], g_003FDC00[];     /* DMA lists that load two VU1 programs */

/* Starts the packet of a VU1 program: calls the DMA list `addr` (the program), then unpacks `qwc`
 * quadwords (`unpack` = the VIF code). */
static inline void pk_vu1_head(u32 addr, u32 qwc, u32 unpack)
{
    pk_tag(0x50000000, addr, 0x11000000, 0);
    pk_tag(0x10000000 | qwc, 0, 0, unpack);
}

/* Ends it: starts the program at 0. */
static inline void pk_mscal(void)
{
    pk_tag(0x10000000, 0, 0, 0x14000000);
}

/* 0x00200EF0, 0x134 bytes, matching. The ground's GS set-up: TEX1 0, ALPHA 0x44, TEST 0x5000D, the
 * colour of texture entry 7 (0x002185B0) to register 0x3D, z writes off. */
void func_00200EF0(void)
{
    u8 *c = (u8 *)PS2_PTR(func_002185B0(7, 0));

    pk_cnt(6, 0x11000000, 0x50000006);
    pk_q(0x1000000000008005ULL, 0xE);
    pk_q(0, 8);
    pk_q(0x44, 0x42);
    pk_q(0x5000D, 0x47);
    pk_q((unsigned long long)c[0] | (unsigned long long)c[1] << 8 | (unsigned long long)c[2] << 16, 0x3D);
    pk_q((unsigned long long)(u32)func_00100FE0() | 0x3A000000, 0x4E);
}

/* 0x00200130, 0x15C bytes, matching. The ground's fog values: (texture entry 7's +3 over the depth
 * range, the screen depth of the fog start (camera +0x238 x 0x0045CDA4) and of its end
 * (camera +0x238 x the bank's value of 0x00429990), 255) through the camera's perspective
 * (+0x40); for bank 5 (0, 0, 1, 255). */
void func_00200130(float *out)
{
    float n[4], f[4];
    float *m;

    if (SP32(0x888) == 5) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 1.0f;
        out[3] = 255.0f;
        return;
    }
    n[0] = 0.0f;
    n[1] = 0.0f;
    n[2] = *(float *)(STG_CAM + 0x238) * g_0045CDA4;
    n[3] = 1.0f;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = *(float *)(STG_CAM + 0x238) * g_00429990[SP32(0x888)];
    f[3] = 1.0f;
    m = (float *)(STG_CAM + 0x40);
    m4_apply(n, m, n);
    m4_apply(f, m, f);
    out[0] = (float)((u8 *)PS2_PTR(func_002185B0(7, 0)))[3] / (f[2] - n[2]);
    out[1] = n[2];
    out[2] = f[2];
    out[3] = 255.0f;
}

/* The game's vector type: one value with three views (this is what makes the compiler copy the
 * constant as a quadword and then twice by its components). */
typedef union {
    float f[4];
    struct { float x, y, z, w; } v;
    struct { float r, g, b, a; } c;
} __attribute__((aligned(16))) Vec4;

/* 0x00200AB0, 0x230 bytes, matching. The ground's VU1 set-up: microcode chain 0x003F9680, then 13
 * quadwords: the camera's view x screen matrix (+0xC0) and screen matrix (+0x80), the ground
 * values of 0x00200130 (its y turned into y * x + w), those of 0x00200360, two GIF tags (reg
 * list 0x412) and the constant vector 0x0040CFE0; MSCAL 0. */
void func_00200AB0(void)
{
    u8 *m;
    Vec4 k = { 500.0f, 1.0f, 500.0f, 0.0039216876f };
    float b[4], a[4];

    func_00200130(a);
    a[1] = 0.0f + a[3] + a[1] * a[0];
    func_00200360(b);
    pk_vu1_head(PS2_ADDR(g_003F9680), 0xD, 0x6C0D0000);
    m = STG_CAM + 0xC0;
    PK_MATRIX(m);
    PK_MATRIX(STG_CAM + 0x80);
    PK_VECTOR(a);
    PK_VECTOR(b);
    pk_q(0x303EC00000000000ULL, 0x412);
    pk_q(0x303E400000008004ULL, 0x412);
    PK_VECTOR(&k);
    pk_mscal();
}

/* 0x00200CE0, 0x204 bytes, matching. A stage model pass's VU1 set-up (`lit`: 0 the bank's own matrix
 * (scratchpad 0x910 + bank * 0x40) and light (0x002184D0), else the camera's view x screen
 * matrix and the light set's +0x30): microcode chain 0x003FDC00, then 12 quadwords: that
 * matrix, the camera's screen matrix (+0x80), the light, the values of 0x00200290, two GIF
 * tags; MSCAL 0. */
void func_00200CE0(int lit)
{
    u8 *m, *l;
    u32 v[4];

    if (lit != 0) {
        m = STG_CAM + 0xC0;
        l = g_0045D460 + 0x30;
    } else {
        m = SPAD(0x910) + SP32(0x88C) * 0x40;
        l = (u8 *)PS2_PTR(func_002184D0(0, 0));
    }
    func_00200290(v, lit);
    pk_vu1_head(PS2_ADDR(g_003FDC00), 0xC, 0x6C0C0000);
    PK_MATRIX(m);
    PK_MATRIX(STG_CAM + 0x80);
    PK_VECTOR(l);
    PK_VECTOR(v);
    pk_q(0x303EC00000000000ULL, 0x412);
    pk_q(0x3000400000008000ULL, 0xF);
    pk_mscal();
}

/* 0x002003D0, 0xBC bytes, matching. Sends the stage's model packets: FLUSH, then a ref tag per entry of
 * the stage's list (0x00194290 +0x3C, +0x38 entries of 16 bytes: address, quadword count). */
void func_002003D0(void)
{
    u8 *s = (u8 *)PS2_PTR(func_00194290());
    u32 *e = (u32 *)PS2_PTR(*(u32 *)(s + 0x3C)), i;

    pk_tag(0x10000000, 0, 0x11000000, 0);
    i = 0;
    if (*(u32 *)(s + 0x38) != 0) {
        do {
            pk_tag((int)*(short *)(e + 1) | 0x30000000, e[0], 0, 0);
            i++;
            e += 4;
        } while (i < *(u32 *)(s + 0x38));
    }
}

/* Uploads ground texture `tex` when it is not the current one. */
static inline void ground_tex(u32 tex)
{
    if (SP32(0x768) != tex) {
        func_001F48A0((unsigned long long *)PS2_PTR(SP32(0x760) + tex * 0x10));
        SP32(0x768) = tex;
    }
}

typedef unsigned long long U64Any __attribute__((aligned(1)));    /* a u64 at any address */
typedef struct { u8 _0[0xBA0]; u32 rows[0x30]; } VisRows;
#define VIS_ROWS (((VisRows *)SPAD(0))->rows)      /* the visible cells' bits: 0x18 rows per bank */

/* 0x00200490, 0x30C bytes, matching. Builds the ground records (0x70 bytes each from `buf`, a ref tag
 * per record) of `layer` for the bank's visible cells: per cell with a quad (0x00194480 +4,
 * none 0xFFFF; quads of 12 bytes from 0x00194560: texture, header, 4 positions), the header
 * (0x00194570, 8 bytes at +4), its 4 corners (positions 0x00194580 times the cell's scale
 * +6) and their grid coordinates (x, layer height, z). Returns the record after the last. */
u32 func_00200490(int layer, u32 buf)
{
    u8 *hdr = (u8 *)PS2_PTR(func_00194570()), *pos = (u8 *)PS2_PTR(func_00194580());
    u8 *box = SPAD(0xB90) + SP32(0x88C) * 4;
    u8 *map = func_001912B0(layer), *quads = (u8 *)PS2_PTR(func_00194560());
    int bank = SP32(0x88C);
    u8 *scale = SPAD(0xA10) + bank * 0xA0;
    short h = (short)(int)(func_001934E0(layer) - 0.0001f);
    int x, z, k;
    u8 *e, *r;
    u16 *q;

    r = (u8 *)PS2_PTR(buf);
    for (z = box[1]; z < box[3]; z++)
        for (x = box[0]; x < box[2]; x++) {
            if (((1 << (x - box[0])) & VIS_ROWS[(z - box[1]) + bank * 0x18]) == 0)
                continue;
            if (func_001912E0(map, x, z) == 0)
                continue;
            e = func_00194480(layer, x, z);
            if (e == 0 || *(u16 *)(e + 4) == 0xFFFF)
                continue;
            q = (u16 *)(quads + *(u16 *)(e + 4) * 0xC);
            *(U64Any *)(r + 4) = *(unsigned long long *)(hdr + q[1] * 8);
            for (k = 0; k < 4; k++) {
                v4_mul(r + 0x10 + k * 0x10, pos + q[2 + k] * 0x10, scale + (e[6] & 0x7F) * 0x10);
                *(short *)(r + 0x54 + k * 6) = x + (~k & 1);
                *(short *)(r + 0x56 + k * 6) = h;
                *(short *)(r + 0x58 + k * 6) = z + ((~k & 2) >> 1);
            }
            ground_tex(q[0]);
            e = r;
            r += 0x70;
            pk_tag(0x30000007, PS2_ADDR(e), 0, 0);
        }
    return PS2_ADDR(r);
}

/* 0x002007A0, 0x30C bytes, matching. The same for the grid's own quads (`set` 0-2: corner 0's +6 +
 * set * 2 quad index): corners from the cell's 4 grid corners (0x001943F0; the corner order
 * flips with corner 0's +0xD bits 0-1), each with its own scale (+0xC) and height (+4). */
u32 func_002007A0(int set, u32 buf)
{
    u8 *quads = (u8 *)PS2_PTR(func_00194560()), *hdr = (u8 *)PS2_PTR(func_00194570());
    u8 *pos = (u8 *)PS2_PTR(func_00194580());
    u8 *box = SPAD(0xB90) + SP32(0x88C) * 4;
    u8 *map = func_001912B0(0);
    int bank = SP32(0x88C);
    u8 *scale = SPAD(0xA10) + bank * 0xA0;
    int x, z, k, dx, sel;
    u8 *cn[4], *e, *r, below, dz;
    u16 id, *q;

    r = (u8 *)PS2_PTR(buf);
    for (z = box[1]; z < box[3]; z++)
        for (x = box[0]; x < box[2]; x++) {
            if (((1 << (x - box[0])) & VIS_ROWS[(z - box[1]) + bank * 0x18]) == 0)
                continue;
            if (func_001912E0(map, x, z) == 0)
                continue;
            func_001943F0(cn, x, z);
            id = *(u16 *)(cn[0] + set * 2 + 6);
            if (id == 0xFFFF)
                continue;
            q = (u16 *)(quads + id * 0xC);
            *(U64Any *)(r + 4) = *(unsigned long long *)(hdr + q[1] * 8);
            for (k = 0; k < 4; k++) {
                dx = ~((cn[0][0xD] & 3) ^ k) & 1;
                below = ~k & 2;
                dz = (u32)below >> 1;
                sel = below | dx;
                v4_mul(r + 0x10 + k * 0x10, pos + q[2 + k] * 0x10, scale + (cn[below | dx][0xC] & 0x7F) * 0x10);
                *(short *)(r + 0x54 + k * 6) = x + dx;
                *(short *)(r + 0x56 + k * 6) = *(short *)(cn[sel] + 4);
                *(short *)(r + 0x58 + k * 6) = z + dz;
            }
            ground_tex(q[0]);
            e = r;
            r += 0x70;
            pk_tag(0x30000007, PS2_ADDR(e), 0, 0);
        }
    return PS2_ADDR(r);
}

/* 0x001949C0, 0x168 bytes, matching. Draws the ground: FLUSH, then in game mode 2 layer 0's records,
 * else the records of each layer (from the last down to 1) the bank shows and whose height is
 * not below the camera's eye, the grid's three quad sets when the bank shows layer 0, then
 * 0x001934D0. */
void func_001949C0(void)
{
    u32 buf = func_00194530(), *w;
    u8 *cam = STG_CAM;
    int l;

#ifndef SW2E_PC
    {
        u32 **c = (u32 **)0x70000158;

        w = *c;
        w[0] = 0x10000000;
        w[1] = 0;
        *c = w + 2;
        *(*c)++ = 0x11000000;
        *(*c)++ = 0;
    }
#else
    w = (u32 *)PK_AT();
    w[0] = 0x10000000;
    w[1] = 0;
    SP32(0x158) = PS2_ADDR(w + 2);
    w = (u32 *)PK_AT();
    SP32(0x158) = PS2_ADDR(w + 1);
    *w = 0x11000000;
    w = (u32 *)PK_AT();
    SP32(0x158) = PS2_ADDR(w + 1);
    *w = 0;
#endif
    if (*(int *)(g_00669D60 + 0x58) == 2) {
        func_00200490(0, buf);
        return;
    }
    for (l = SP32(0x84C); l > 0; l--)
        if ((1 << l & 0xFF & (SPAD(0) + SP32(0x88C))[0xB98]) != 0
            && !(func_001934E0(l) < *(float *)(cam + 0x1C4) - 0.0001f))
            buf = func_00200490(l, buf);
    if (((SPAD(0) + SP32(0x88C))[0xB98] & 1) != 0)
        for (l = 0; l < 3; l++)
            buf = func_002007A0(l, buf);
    func_001934D0();
}
