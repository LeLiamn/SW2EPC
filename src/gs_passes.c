/*
 * gs_passes.c - full-screen GS passes of the battle frame (packets built in the scratchpad).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_GS_PASSES_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define SP_PKT PS2_GETP(u32 *, 0x70000158)      /* (scratchpad) the packet pointer */
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)

/* A VIF DIRECT header for `n` quadwords with the wait code `wait` (0x11 FLUSH, 0x13 FLUSHA):
 * DMA cnt tag, NOP, the wait, DIRECT n. */
static u32 *direct_wait(u32 *p, u32 n, u32 wait)
{
    p[0] = 0x10000000 | n;
    p[1] = 0;
    p[2] = wait;
    p[3] = 0x50000000 | n;
    return p + 4;
}

#define direct_tag(p, n) direct_wait(p, n, 0x11000000)

/* The TEX0 width / height fields of a `w` x `h` texture. */
static u64 tex_size(int w, int h)
{
    u64 tw = (u64)(long long)func_00106980(w);

    return tw << 26 | (u64)(long long)func_00106980(h) << 30;
}

/* An A+D register write: value `v` to GS register `r`. */
#define AD(p, v, r) (*(u64 *)(p) = (u64)(v), *(u64 *)((p) + 2) = (r))

/* 0x00229340, 0x4BC bytes. Appends to packet `p` the screen copy pass: the frame set-up
 * (func_00228320), a 512 x 224 texture read of the frame buffer, four 64-pixel strips drawn with
 * alpha, then (mode 0x6F) a plain alpha set-up, or a fog colour pass with the colour of table
 * 0x40C3F0[mode] over a full-screen sprite. Ends the packet with func_002283A0 and returns the next
 * free word. `unused` is not read. */
u32 *func_00229340(u32 *p, int unused, int mode)
{
    u32 *q = (u32 *)PS2_PTR(func_00228320(p));
    u32 k, x;
    u64 tex = tex_size(0x200, 0xE0);

    q = direct_tag(q, 7);
    *(u64 *)(q + 0) = 0x1000000000008006ULL;
    *(u64 *)(q + 2) = 0xE;
    AD(q + 4, 0x3000D, 0x47);
    AD(q + 8, 0x8000000000ULL, 0x42);
    AD(q + 12, tex | 0x20800, 6);
    AD(q + 16, 0x3F80000080808080ULL, 1);
    AD(q + 20, 0x116, 0);
    AD(q + 24, 0, 0x3F);
    q += 28;
    for (k = 0, x = 0; k < 4; ) {
        q = direct_tag(q, 2);
        k++;
        *(u64 *)(q + 0) = 0x1000000000008001ULL;
        *(u64 *)(q + 2) = 0xE;
        AD(q + 4, (u64)x | (u64)(k * 0x40 - 1) << 16 | 0x7F000000000000ULL, 0x40);
        x += 0x40;
        q = direct_tag(q + 8, 3);
        *(u64 *)(q + 0) = 0x4400000000008001ULL;
        *(u64 *)(q + 2) = 0x4343;
        *(u64 *)(q + 4) = 0;
        *(u64 *)(q + 6) = 0x7C007800;
        *(u64 *)(q + 8) = 0xDF01FF0;
        *(u64 *)(q + 10) = 0x84008800;
        q += 12;
    }
    q = direct_tag(q, 2);
    *(u64 *)(q + 0) = 0x1000000000008001ULL;
    *(u64 *)(q + 2) = 0xE;
    AD(q + 4, 0x7F000000FF0000ULL, 0x40);
    q = direct_tag(q + 8, 4);
    *(u64 *)(q + 0) = 0x1000000000008003ULL;
    *(u64 *)(q + 2) = 0xE;
    if (mode == 0x6F) {
        AD(q + 4, 0x5000D, 0x47);
        AD(q + 8, 0x8000000044ULL, 0x42);
        AD(q + 12, 0, 0x3F);
        q += 16;
    } else {
        AD(q + 4, 0x30003, 0x47);
        AD(q + 8, 0x8000000089ULL, 0x42);
        AD(q + 12, ((u64 *)PS2_PTR(0x0040C3F0))[mode], 6);
        q = direct_tag(q + 16, 5);
        *(u64 *)(q + 0) = 0x202B400000008002ULL;
        *(u64 *)(q + 2) = 0x42;
        q[4] = 0;
        q[5] = 0;
        q[6] = 0x3F800000;
        q[7] = 0;
        q[8] = 0x7800;
        q[9] = 0x7C00;
        q[10] = 0;
        q[11] = 0;
        q[12] = 0x3F800000;
        q[13] = 0x3F800000;
        q[14] = 0x3F800000;
        q[15] = 0;
        q[16] = 0x8800;
        q[17] = 0x8400;
        q[18] = 0;
        q[19] = 0;
        q = direct_tag(q + 20, 4);
        *(u64 *)(q + 0) = 0x1000000000008003ULL;
        *(u64 *)(q + 2) = 0xE;
        AD(q + 4, 0x5000D, 0x47);
        AD(q + 8, 0x8000000048ULL, 0x42);
        AD(q + 12, 0, 0x3F);
        q += 16;
    }
    return (u32 *)PS2_PTR(func_002283A0(q));
}

/* 0x002E5B00, 0x158 bytes. Draws a textured rectangle (x0, y0)-(x1, y1) (screen units) with the
 * texture area (u0, v0)-(u1, v1) as eight vertical strips (GS sprites with prim flags `prim` at bit
 * 47 and alpha `alpha`), each a VIF DIRECT of 6 quadwords at the scratchpad packet. */
void func_002E5B00(int prim, u32 alpha, int x0, int y0, int x1, int y1, int u0, int v0, int u1,
                   int v1)
{
    u32 *p = SP_PKT;
    u32 dx = (u32)(x1 - x0) >> 3, du = (u32)(u1 - u0) >> 3;
    int xa = x0 << 4, xb = (x0 + dx) * 0x10, sx = dx * 0x10;
    int ua = u0 << 4, ub = (u0 + du) * 0x10, su = du * 0x10;
    int k;

    for (k = 0; k < 8; k++) {
        p[0] = 0x10000006;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0x50000006;
        *(u64 *)(p + 4) = (u64)(long long)prim << 47 | 0x5000400000008001ULL;
        *(u64 *)(p + 6) = 0x43431;
        p[8] = 0x80;
        p[9] = 0x80;
        p[10] = 0x80;
        p[11] = alpha & 0xFF;
        p[12] = ua;
        p[13] = v0 << 4;
        ua += su;
        p[14] = 0;
        p[15] = 0;
        p[16] = xa;
        p[17] = y0 << 4;
        xa += sx;
        p[18] = 0;
        p[19] = 0;
        p[20] = ub;
        p[21] = v1 << 4;
        ub += su;
        p[22] = 0;
        p[23] = 0;
        p[24] = xb;
        p[25] = y1 << 4;
        xb += sx;
        p[26] = 0;
        p[27] = 0;
        p += 28;
    }
    SP_PKT_SET(p);
}

#ifndef SW2E_PC
extern u8 g_003FF220[];                   /* the microprogram */
#define MPG_003FF220 ((u32)g_003FF220)
#else
#define MPG_003FF220 0x003FF220
#endif

#ifndef SW2E_PC
/* A DMA tag (`tag`, `addr`) then the VIF codes 0x13000000 and `vif`, one word at a time through
 * the scratchpad cursor (inlined). */
static inline void gp_tag(u32 tag, u32 addr, u32 vif)
{
    u32 **c = (u32 **)0x70000158;
    u32 *d = *c;

    d[0] = tag;
    d[1] = addr;
    *c = d + 2;
    *(*c)++ = 0x13000000;
    *(*c)++ = vif;
}

/* Appends one word at the scratchpad cursor. */
#define SP_PUT(v) (*(*(u32 **)0x70000158)++ = (v))
#else
static inline void gp_tag(u32 tag, u32 addr, u32 vif)
{
    u32 *p = SP_PKT;

    p[0] = tag;
    p[1] = addr;
    p[2] = 0x13000000;
    p[3] = vif;
    SP_PKT_SET(p + 4);
}

#define SP_PUT(v)               \
    do {                        \
        u32 *p_ = SP_PKT;       \
                                \
        *p_ = (v);              \
        SP_PKT_SET(p_ + 1);     \
    } while (0)
#endif

extern float g_00413C50[][2];            /* the glow's strength and its factor, per frame row */
extern u8 g_007A05C0[][16];              /* the eight glow vectors */
extern int g_0045CFB8;             /* the frame's table row */

/* 0x002E7BA0, 0x48 bytes, matching. Appends a VIF MSCAL of the microprogram at 0x3FF220 (DMA call?) and a
 * FLUSHA. */
void func_002E7BA0(void)
{
#ifndef SW2E_PC
    gp_tag(0x50000000, MPG_003FF220, 0);
#else
    u32 *p = SP_PKT;

    p[0] = 0x50000000;
    p[1] = MPG_003FF220;
    SP_PKT_SET(p + 2);
    p = SP_PKT;
    SP_PKT_SET(p + 1);
    *p = 0x13000000;
    p = SP_PKT;
    SP_PKT_SET(p + 1);
    *p = 0;
#endif
}

/* 0x002E7BF0, 0x10C bytes, matching. Uploads the glow constants to VU1: the eight vectors at 0x7A05C0, then
 * 0xFF, 0xFF, the strength `alpha` (as a float) and the product of the table 0x413C50 pair picked
 * by 0x45CFB8, padded to a quadword. */
void func_002E7BF0(u32 alpha)
{
    u32 *p;
    int k;

    gp_tag(0x1000000A, 0, 0x6C0A0000);    /* UNPACK V4-32, 10 quadwords at 0 */
    p = SP_PKT;
    for (k = 0; k < 8; k++, p += 4)
        v4_copy(p, g_007A05C0[k]);
    SP_PKT_SET(p);
    SP_PUT(0xFF);
    SP_PUT(0xFF);
    SP_PUT(0xFF);
    SP_PUT(alpha & 0xFF);
    p = SP_PKT;
    ((float *)p)[0] = g_00413C50[g_0045CFB8][0] * g_00413C50[g_0045CFB8][1];
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    SP_PKT_SET(p + 4);
}

void func_002E4C40(void);

/* Opens a DIRECT of `n` quadwords at the scratchpad cursor (inlined): the DMA tag, FLUSHA, DIRECT.
 * Returns the cursor, where the GIF data goes. */
static inline u64 *pkt_open(int n)
{
#ifndef SW2E_PC
    gp_tag(0x10000000 | n, 0, 0x50000000 | n);
#else
    SP_PKT_SET(direct_wait(SP_PKT, n, 0x13000000));
#endif
    return (u64 *)SP_PKT;
}

/* A TEX0 value of a `w` x `h` texture: `base` (address, width, format), sizes, colours from the
 * texture. */
#define TEX0_WH(w, h, base) \
    ((u64)(int)func_00106980(w) << 26 | (base) | (u64)(int)func_00106980(h) << 30 | 0x400000000ULL)

extern int g_0045CFBC;             /* the blur / glow passes on */
extern u8 g_0045CFC8[8];           /* (small data) second glow strengths */
extern u8 g_00669F60[];
extern u8 g_0040C3F0[];

/* 0x002E5300, 0x508 bytes, matching. The battle screen blur passes, appended to the scratchpad packet: the
 * frame copied to a 512 x 224 work texture (func_002E5B00), the fog colour (0x40C3F0) blend over
 * it (func_002E4C40, func_002E59C0), the work texture drawn back at half size, the 128 x 128 blur
 * texture (func_002E5A40) drawn over the screen, and the frame buffer set back. */
void func_002E5300(void)
{
    u64 *q;

    q = pkt_open(4);
    q[0] = 0x1000000000008003ULL;
    q[1] = 0xE;
    q[2] = (u64)(u32)func_00100FE0() | 0x13A000000ULL;
    q[3] = 0x4E;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = 0x30003;
    q[7] = 0x47;
    SP_PKT_SET(q + 8);
    func_002E5B00(0x146, 0, 0x700, 0x790, 0x900, 0x870, 0, 0, 0, 0);
    q = pkt_open(4);
    q[0] = 0x1000000000008003ULL;
    q[1] = 0xE;
    q[2] = *(u64 *)g_0040C3F0;
    q[3] = 6;
    q[4] = 0x48;
    q[5] = 0x42;
    q[6] = 0x7000D;
    q[7] = 0x47;
    SP_PKT_SET(q + 8);
    func_002E4C40();
    SP_PKT_SET((u32 *)PS2_PTR(func_002E59C0(SP_PKT)));
    q = pkt_open(4);
    q[0] = 0x1000000000008003ULL;
    q[1] = 0xE;
    q[2] = TEX0_WH(0x200, 0xE0, 0x20800);
    q[3] = 6;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = 0x30003;
    q[7] = 0x47;
    SP_PKT_SET(q + 8);
    func_002E5B00(0x116, 0x80, 0x7C0, 0x7C0, 0x840, 0x840, 0, 0, 0x200, 0xE0);
    q = pkt_open(3);
    q[0] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = 0x44;
    q[3] = 0x42;
    q[4] = 0x3000D;
    q[5] = 0x47;
    SP_PKT_SET(q + 6);
    SP_PKT_SET((u32 *)PS2_PTR(func_002E5A40(SP_PKT)));
    q = pkt_open(2);
    q[0] = 0x1000000000008001ULL;
    q[1] = 0xE;
    q[2] = TEX0_WH(0x80, 0x80, 0x9320);
    q[3] = 6;
    SP_PKT_SET(q + 4);
    func_002E5B00(0x156, 0x80, 0x700, 0x790, 0x900, 0x870, 0, 0, 0x80, 0x80);
    q = pkt_open(4);
    q[0] = 0x1000000000008003ULL;
    q[1] = 0xE;
    q[2] = (u64)(u32)func_00100FE0() | 0x3A000000;
    q[3] = 0x4E;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = 0x5000B;
    q[7] = 0x47;
    SP_PKT_SET(q + 8);
}

void func_002E7DA0(int a);

/* 0x002E7FC0, 0x4EC bytes, matching. The blur / glow passes of the battle screen (only while 0x45CFBC is
 * set): the frame copied to the work texture, the blur texture drawn back, the glow parts
 * (func_002E7AA0 .. func_002E7DA0 with `a`; full strength 0x80, then the strength of table
 * 0x45CFC8 by 0x45CFB8), the blur texture over the screen unless settings flag 2 of 0x669F60, and
 * the frame buffer set back. */
void func_002E7FC0(int a)
{
    u64 *q;

    if (g_0045CFBC == 0)
        return;
    SP_PKT_SET((u32 *)PS2_PTR(func_002E59C0(SP_PKT)));
    q = pkt_open(5);
    q[0] = 0x1000000000008004ULL;
    q[1] = 0xE;
    q[2] = TEX0_WH(0x200, 0xE0, 0x20800);
    q[3] = 6;
    q[4] = (u64)(u32)func_00100FE0() | 0x13A000000ULL;
    q[5] = 0x4E;
    q[6] = 0x44;
    q[7] = 0x42;
    q[8] = 0x30003;
    q[9] = 0x47;
    SP_PKT_SET(q + 10);
    func_002E5B00(0x116, 0x80, 0x7C0, 0x7C0, 0x840, 0x840, 0, 0, 0x200, 0xE0);
    SP_PKT_SET((u32 *)PS2_PTR(func_002E5A40(SP_PKT)));
    q = pkt_open(3);
    q[0] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = 0x40;
    q[3] = 0x42;
    q[4] = 0x31001;
    q[5] = 0x47;
    SP_PKT_SET(q + 6);
    func_002E5B00(0x46, 0, 0x700, 0x790, 0x900, 0x870, 0, 0, 0, 0);
    func_002E7AA0(a);
    func_002E7BA0();
    func_002E7BF0(0x80);
    func_002E7DA0(a);
    if ((*(u32 *)g_00669F60 & 2) == 0) {
        q = pkt_open(4);
        q[0] = 0x1000000000008003ULL;
        q[1] = 0xE;
        q[2] = TEX0_WH(0x80, 0x80, 0x9320);
        q[3] = 6;
        q[4] = 0x44;
        q[5] = 0x42;
        q[6] = 0x3C003;
        q[7] = 0x47;
        SP_PKT_SET(q + 8);
    }
    func_002E5B00(0x156, 0x80, 0x700, 0x790, 0x900, 0x870, 0, 0, 0x80, 0x80);
    q = pkt_open(3);
    q[0] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = 0x44;
    q[3] = 0x42;
    q[4] = 0x30003;
    q[5] = 0x47;
    SP_PKT_SET(q + 6);
    func_002E7BF0(g_0045CFC8[g_0045CFB8]);
    func_002E7DA0(a);
    q = pkt_open(4);
    q[0] = 0x1000000000008003ULL;
    q[1] = 0xE;
    q[2] = (u64)(u32)func_00100FE0() | 0x3A000000;
    q[3] = 0x4E;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = 0x5000B;
    q[7] = 0x47;
    SP_PKT_SET(q + 8);
}

/* ---------------------------------------------------------------------------------------- */
/* The flare of the sky. */

extern u32 g_0045D2C0;                            /* the current camera (a PS2 address) */
extern int g_0045D378, g_0045D464;
extern int g_00669DB8[];

#define CAMERA ((u8 *)PS2_PTR(g_0045D2C0))

extern u8 g_0073D500[][0xE0];

/* Whether the clip point `v` is outside the frame. */
static inline int is_out(const float *v)
{
    float x, y, w;

    w = v[3];
    x = v[0];
    if (x < -w || x > w)
        return 1;
    y = v[1];
    if (y < -w || y > w)
        return 1;
    return 0;
}

/* Whether the view mode is `m`. */
static inline int view_mode_is(int mode, int m)
{
    return mode == m;
}

/* Words written to the packet list at `w`; each returns the place after them. */
static inline u32 *put2(u32 *w, u32 a, u32 b)
{
    w[0] = a;
    w[1] = b;
    return w + 2;
}

static inline u32 *put4(u32 *w, u32 a, u32 b, u32 c, u32 d)
{
    w[0] = a;
    w[1] = b;
    w[2] = c;
    w[3] = d;
    return w + 4;
}

/* The flare's size `a` and the seven values of camera entry `e` from +0xC4. */
static inline u32 *put_flare(u32 *w, float a, const float *e)
{
    float *f = (float *)w;

    f[0] = a;
    f[1] = e[0x31];
    f[2] = e[0x32];
    f[3] = e[0x33];
    f[4] = e[0x34];
    f[5] = e[0x35];
    f[6] = e[0x36];
    f[7] = e[0x37];
    return w + 8;
}

extern u8 g_0073D6C0[];                           /* the flare's texture set-up packet */
extern u8 g_0073D6F0[];                           /* the packet that puts the state back */
extern u8 g_003FD770[];                           /* the flare's VU1 program */

/* 0x0020F690, 0x390 bytes, matching. Adds the sky/sun? flare packet to the VIF list (0x70000158) for
 * the current camera (0x45D2C0): the point from func_002E4AD0 (1 for the second view mode) is
 * projected with the view rows (x scaled 4, y scaled 7); when it falls inside the frame, the
 * count at 0x45D464 is below 5 and func_00190610 accepts it, a DMA/VIF packet with the camera matrices
 * (+0x100, +0xC0), the point, +0x1C0/+0x1D0, +0x210 and the colour words of entry 0x73D500
 * (0xE0 each, index 0x70000150) is written. Not in modes 2 and 3 or with setting bit 0x669F60&2. */
void func_0020F690(void)
{
    float *ent;
    u32 *w;
    float v[4];
    float m[16];
    float pt[4];
    u32 *at;
    float *view;
    float *out;

    ent = (float *)g_0073D500[*(int *)PS2_PTR(0x70000150)];
    w = SP_PKT;
    if (view_mode_is(g_00669DB8[0], 2) || view_mode_is(g_00669DB8[0], 3))
        return;
    if ((*(u32 *)g_00669F60 & 2) != 0)
        return;
    if (g_0045D378 == 1)
        func_002E4AD0(1, pt);
    else
        func_002E4AD0(0, pt);
    m4_copy(m, CAMERA + 0x40);
    m[0] *= 4.0f;
    m[5] *= 7.0f;
    m4_mul(m, m, CAMERA);
    out = v;
    view = m;
    m4_apply(out, view, pt);
    if (!is_out(v) && g_0045D464 < 5 && func_00190610(CAMERA + 0x1C0, 0x2000) != 0) {
        w = put2(w, 0x30000003, PS2_ADDR(g_0073D6C0));      /* DMA ref: 3 quadwords */
        w = put2(w, 0x13000000, 0x51000003);
        w = put2(w, 0x50000000, PS2_ADDR(g_003FD770));
        w = put2(w, 0x13000000, 0);
        w = put2(w, 0x1000000D, 0);                         /* DMA cnt: 13 quadwords */
        w = put2(w, 0x13000000, 0x6C0D0000);
        at = w;
        w += 16;
        m4_copy(at, CAMERA + 0x100);
        at = w;
        w += 16;
        m4_copy(at, CAMERA + 0xC0);
        at = w;
        w += 4;
        v4_copy(at, pt);
        at = w;
        w += 4;
        v4_copy(at, CAMERA + 0x1C0);
        at = w;
        w += 4;
        v4_copy(at, CAMERA + 0x1D0);
        w = put_flare(w, *(float *)(CAMERA + 0x210), ent);
        w = put4(w, 0x30000032, PS2_ADDR(g_0073D6F0), 0, 0); /* DMA ref: 50 quadwords */
        w = put2(w, 0x10000000, 0);                         /* DMA cnt: none, then the VU1 program */
        w = put2(w, 0, 0x14000000);
    }
    SP_PKT_SET(w);
}
