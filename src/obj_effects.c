/*
 * obj_effects.c - stage object effects between 0x002AE090 and 0x002AF46C: up to 255 effect
 * requests (0x40 bytes each from 0x0078E010: kind, sound, position, state) shown through 64
 * drawn slots (0x60 bytes each from 0x00792070: a matrix block, kind, owner request, state 2
 * shown, 1 hidden this frame, 0 to free) and one model per kind (0x00791FD0). Original file name
 * unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_OBJ_EFFECTS_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 g_00424D00[];
typedef unsigned long long u64;

extern u8 g_0078E010[0xFF][0x40];        /* the requests */
extern u8 g_00792070[0x40][0x60];        /* the drawn slots */
extern u8 *g_00791FD0[0x28];             /* a model per kind */
extern u32 g_0045D57C;       /* (small data) the first free request, slot */
extern u32 g_0045D580;
extern int g_0045CEC8;       /* free counts */
extern int g_0045CECC;
extern int g_0045D584;
extern int g_0045D588;
extern int g_0045D58C;
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;                   /* the camera */
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif
extern u8 g_004004B0[];
extern u8 g_00441570[0x28];
extern const int g_00441430[0x28], g_004414D0[0x28], g_00441390[0x28], g_004412F0[0x28];

#define SP_PKT PS2_GETP(u32 *, 0x70000158)
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)
#define REQ(k) g_0078E010[k]
#define SLOT(k) g_00792070[k]

/* Slot `k` (none past the 0x40 slots). */
static inline u8 *slot_at(u32 k)
{
    u8 *b = 0;

    if (k < 0x40)
        b = SLOT(k);
    return b;
}
#define FL38(o) (*(u32 *)((o) + 0x38))

u32 *func_002AE2A0(float f, u32 *p, u8 *slot, float *cam);

/* Two words at p; the word after them. */
static inline u32 *put2(u32 *p, u32 a, u32 b)
{
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* 0x002AE090, 0xC0 bytes, matching. The effects' microcode and camera block. */
u32 *func_002AE090(u32 *p)
{
    u32 *q, *r;

    p = put2(p, 0x50000000, PS2_ADDR(g_004004B0));
    p = put2(p, 0x11000000, 0);
    p = put2(p, 0x10000008, 0);
    p = put2(p, 0x11000000, 0x6C080000);
    q = p + 0x10;
    m4_copy(p, g_0045D2C0 + 0x100);
    r = q + 0x10;
    m4_copy(q, g_0045D2C0 + 0xC0);
    r[0] = 0x10000000;
    r[1] = 0;
    r[2] = 0;
    r[3] = 0x14000000;
    return r + 4;
}

/* 0x002AE150, 0x20 bytes, matching. */
static u32 *func_002AE150(u32 *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* 0x002AE170, 0x80 bytes, matching. Takes a drawn slot (0x40: none). */
static u32 func_002AE170(void)
{
    int r = 0x40;
    u8 *b;

    if (g_0045D580 < 0x40) {
        b = SLOT(g_0045D580);
        b[0x5A] = 1;
        b[0x5B] = 2;
        g_0045CECC--;
        r = b[0x59];
        if (g_0045D580 < 0x40) {
            do {
                if (b[0x5A] == 0)
                    break;
                b += 0x60;
            } while (++g_0045D580 < 0x40);
        }
    }
    return r;
}

/* 0x002AE1F0, 0xB0 bytes, matching. Frees slot `k`. */
static void func_002AE1F0(u32 k)
{
    u8 *b = slot_at(k & 0xFF);

    if (b == 0)
        return;
    b[0x5A] = 0;
    b[0x58] = 0x28;
    if (*(int *)(b + 0x54) != 0) {
        g_0045D584--;
        *(int *)(b + 0x54) = 0;
    }
    if (*(int *)(b + 0x50) != 0) {
        g_0045D588--;
        *(int *)(b + 0x50) = 0;
    }
    *(short *)(b + 0x5C) = 0xFF;
    b[0x5B] = 3;
    if (!(g_0045D580 < b[0x59]))
        g_0045D580 = b[0x59];
    g_0045CECC++;
}

extern u8 g_00669D60[];                 /* the settings */
extern u8 g_005BA694[0x10];
/* One corner of a scenery strip: texture place, colour, position (floats kept as they go to the VU). */
typedef struct {
    float s, t, q, z;
    int r, g, b, a;
    float x, y, zz, w;
} StripVert;
/* One strip packet: DMA / VIF words, GIF tag, eight corners. */
typedef struct {
    u32 dma[2];
    u32 flush, unpack;
    u64 tag, regs;
    StripVert v[8];
} Strip8;
extern u8 g_00793D70[0x10];
#define STRIP_SEED (*(u32 *)PS2_PTR(0x7000015C))
#define STRIP_RANDOM() (STRIP_SEED = STRIP_SEED * 0x41C64E6D + 0x3039, (STRIP_SEED >> 16) & 0xFFFF)
#define SEED STRIP_SEED
#define NEXT_RANDOM() STRIP_RANDOM()

/* 0x002ADA00, 0x3D4 bytes, matching. Sets the five distant-scenery strips up (0x1A0 bytes from 0x00793D70):
 * a VIF / GIF header, a random grey (0.75-1.0) per strip, then eight corners: colour, alpha by height
 * row (scenery kind 0x13 at +2 of the stage record: 0, 0x60, 0xC; else 0x46, 0x46, 9), x +-300,
 * height by row with a random reach, ST by row and side. */
static void func_002ADA00(void)
{
    int stage;
    float c;
    Strip8 *s;
    u32 k;
    u32 i;
    float reach;
    u16 kind;

    if (((int *)g_00669D60)[0x16] == 2)
        stage = ((int *)(g_00669D60 + 0x60))[*(int *)(g_00669D60 + 0x238) % 5];
    else
        stage = *(int *)(g_00669D60 + 0x60);
    if (*(int *)(g_00669D60 + 0x58) == 2)
        stage = 0x54;
    else if (*(int *)(g_00669D60 + 0x58) == 3)
        stage = 0x55;
    kind = *(u16 *)((u8 *)PS2_PTR(*(u32 *)g_005BA694) + stage * 100 + 2);
    for (i = 0; i < 5; i++) {
        s = (Strip8 *)g_00793D70 + i;
        s->dma[0] = 0;
        s->dma[1] = 0;
        s->flush = 0x11000000;
        s->unpack = 0x6C190018;
        s->tag = 0x303E400000008008ULL;
        s->regs = 0x412;
        c = 0.125f - (float)(int)(STRIP_RANDOM() % 25) / 100.0f;
        s->v[0].r = (int)(128.0f * (0.75f + c));
        c = 0.125f - (float)(int)(STRIP_RANDOM() % 25) / 100.0f;
        s->v[0].g = (int)(128.0f * (0.75f + c));
        c = 0.125f - (float)(int)(STRIP_RANDOM() % 25) / 100.0f;
        s->v[0].b = (int)(128.0f * (0.75f + c));
        s->v[0].a = 0x80;
        reach = (-3250.0f + (250.0f - (float)(int)(STRIP_RANDOM() % 500))) / 3.0f;
        for (k = 0; k < 8; k++) {
            s->v[k].r = s->v[0].r;
            s->v[k].g = s->v[0].g;
            s->v[k].b = s->v[0].b;
            switch (k) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (kind == 0x13)
                    s->v[k].a = 0;
                else
                    s->v[k].a = 0x46;
                break;
            case 4:
            case 5:
                if (kind == 0x13)
                    s->v[k].a = 0x60;
                else
                    s->v[k].a = 0x46;
                break;
            case 6:
            case 7:
                if (kind == 0x13)
                    s->v[k].a = 0xC;
                else
                    s->v[k].a = 9;
                break;
            }
            s->v[k].y = reach * (float)(int)(k / 2);
            s->v[k].s = (float)(int)(k / 2) * (1.0f / 3.0f);
            if (k % 2 == 0) {
                s->v[k].x = -300.0f;
                s->v[k].t = 0.0f;
            } else {
                s->v[k].x = 300.0f;
                s->v[k].t = 1.0f;
            }
            s->v[k].q = 1.0f;
            s->v[k].z = 0.0f;
            s->v[k].zz = 0.0f;
            s->v[k].w = 1.0f;
        }
    }
}

/* A corner as the packet holds it: floats kept as their bits. */
typedef struct {
    u32 s, t, q, z;
    int r, g, b, a;
    u32 x, y, zz, w;
} StripBits;
/* One mist strip packet: DMA / VIF words, GIF tag, six corners. */
typedef struct {
    u32 dma[2];
    u32 flush, unpack;
    u64 tag, regs;
    StripBits v[6];
} Strip6;
extern u8 g_00793870[0x500];
#define STRIP_ST(k, ss, tt) s->v[k].s = ss; s->v[k].t = tt
#define STRIP_AT(k, xx, yy, z_) s->v[k].x = xx; s->v[k].y = yy; s->v[k].zz = z_
typedef union {
    float f;
    u32 i;
} FloatBits;

/* 0x002ADDE0, 0x2A8 bytes, matching. Sets four mist strips up (0x140 bytes from 0x00793870, 250 apart in
 * x from -460): header, six vertices of blue-grey (0x40, 0x4C, 0x60) with a faint random alpha
 * (stronger on 1 and 3), ST and corner positions. */
static void func_002ADDE0(void)
{
    u32 k, i;
    Strip6 *s;
    float c;
    FloatBits a, b, y, z;

    a.f = -460.0f;
    b.f = -270.0f;
    y.f = -310.0f;
    z.f = -450.0f;
    for (i = 0; i < 4; i++) {
        s = (Strip6 *)g_00793870 + i;
        s->dma[0] = 0;
        s->dma[1] = 0;
        s->flush = 0x11000000;
        s->unpack = 0x6C130018;
        s->tag = 0x303E400000008006ULL;
        s->regs = 0x412;
        for (k = 0; k < 6; k++) {
            s->v[k].r = 0x40;
            s->v[k].g = 0x4C;
            s->v[k].b = 0x60;
            switch (k) {
            case 0:
            case 2:
            case 4:
            case 5:
                c = 0.025f - (float)(int)(STRIP_RANDOM() % 5) / 100.0f;
                s->v[k].a = (int)(128.0f * (0.05f + c));
                break;
            default:
                c = 0.025f - (float)(int)(STRIP_RANDOM() % 5) / 100.0f;
                s->v[k].a = (int)(128.0f * (0.1f + c));
                break;
            }
            s->v[k].q = 0x3F800000;
            s->v[k].z = 0;
            s->v[k].w = 0x3F800000;
        }
        STRIP_ST(0, 0, 0);
        STRIP_ST(1, 0, 0x3F800000);
        STRIP_ST(2, 0x3F800000, 0x3F800000);
        STRIP_ST(3, 0, 0);
        STRIP_ST(4, 0x3F800000, 0);
        STRIP_ST(5, 0, 0x3F800000);
        STRIP_AT(0, a.i, 0, 0);
        STRIP_AT(1, a.i, y.i, 0);
        STRIP_AT(2, a.i, 0, z.i);
        STRIP_AT(3, b.i, y.i, 0);
        STRIP_AT(4, b.i, 0, z.i);
        STRIP_AT(5, b.i, 0, 0);
        a.f += 250.0f;
        b.f += 250.0f;
    }
}

#pragma push
#pragma opt_unroll_loops on
#pragma push
#pragma opt_unroll_loops on
/* 0x002AEBB0, 0x150 bytes, matching. Clears every request and slot. */
void func_002AEBB0(void)
{
    u32 k;

    g_0045D57C = 0;
    g_0045CEC8 = 0xFF;
    for (k = 0; k < 0xFF; k++) {
        func_00118850(REQ(k), 0x40);
        *(u32 *)REQ(k) = k;
    }
    g_0045D580 = 0;
    g_0045CECC = 0x40;
    for (k = 0; k < 0x40; k++) {
        u8 *b = SLOT(k);

        func_00118850(b, 0x60);
        b[0x59] = k;
        b[0x58] = 0x28;
        *(u32 *)(b + 0) = 0;
        *(u32 *)(b + 4) = 0;
        *(u32 *)(b + 8) = 0x11000000;
        *(u32 *)(b + 0xC) = 0x6C040013;
        m4_copy(b + 0x10, PS2_PTR(0x70000000));
    }
    for (k = 0; k < 0x28; k++)
        g_00791FD0[k] = 0;
    func_002ADA00();
    func_002ADDE0();
    g_0045D584 = 0;
    g_0045D588 = 0;
    g_0045D58C = 0;
}
#pragma pop
#pragma pop

static inline float neg1(float x)
{
    return -1.0f * x;
}
/* 0x002AED00, 0x100 bytes, matching. A new effect request of kind `kind` at `pos`; its index (0xFF:
 * none). */
u32 func_002AED00(float f, int kind, u32 *pos, int b)
{
    u32 r = 0xFF;

    if (g_0045D57C < 0xFF) {
        u8 *a = REQ(g_0045D57C);

        a[0xC] = 1;
        *(int *)(a + 0x18) = kind;
        *(int *)(a + 4) = b;
        if (g_00441570[kind] != 0)
            f = neg1(f);
        *(float *)(a + 8) = f;
        *(int *)(a + 0x1C) = g_00441430[kind];
        *(int *)(a + 0x10) = 0x107;
        a[0xD] = 0x40;
        g_0045CEC8--;
        *(int *)(a + 0x20) = 0;
        g_0045D58C++;
        *(int *)(a + 0x24) = 0;
        v4_copy(a + 0x30, pos);
        *(int *)(a + 0x14) = 0;
        r = *(u32 *)a;
        for (; g_0045D57C < 0xFF; g_0045D57C++) {
            if (REQ(g_0045D57C)[0xC] == 0)
                break;
        }
    }
    return r;
}

/* 0x002AEE00, 0x8C bytes, matching. Sets request `k`'s state from `s`. */
void func_002AEE00(u32 k, char s)
{
    u8 *a;

    if (k >= 0xFF)
        return;
    a = REQ(k);
    switch ((u8)s) {
    case 0:
        *(int *)(a + 0x1C) = 3;
        break;
    case 1:
        *(int *)(a + 0x1C) = 0;
        break;
    case 2:
        *(int *)(a + 0x1C) = g_004414D0[*(int *)(a + 0x18)];
        break;
    case 3:
        *(int *)(a + 0x1C) = 0;
        break;
    }
}

/* 0x002AF070, 0x78 bytes, matching. Drops request `k`'s model (and its sound). */
void func_002AF070(u32 k)
{
    u8 *a;

    if (k >= 0xFF)
        return;
    a = REQ(k);
    if (*(int *)(a + 0x14) != 0)
        *(int *)(a + 0x14) = 0;
    if (*(int *)(a + 0x10) != 0x107) {
        func_002A6770(*(int *)(a + 0x10), g_00441390[*(int *)(a + 0x18)]);
        *(int *)(a + 0x10) = -1;
    }
}

/* 0x002AF0F0, 0x30 bytes, matching. Effect kind `k`'s model. */
int func_002AF0F0(int k)
{
    if (k < 0x28)
        return g_004412F0[k];
    return 0xEC;
}

/* 0x002AF120, 0x88 bytes, matching. Hides request `k`. */
void func_002AF120(u32 k)
{
    u8 *a;
    u8 s;

    if (k >= 0xFF)
        return;
    a = REQ(k);
    s = a[0xD];
    if (s < 0x40) {
        slot_at(s)[0x5B] = 1;
        a[0xD] = 0x40;
    } else {
        u8 *o = PS2_LOADP(u8 *, (a + 0x14));

        if (o != 0)
            FL38(o) |= 8;
    }
    *(int *)(a + 0x1C) = 0;
}

/* 0x002AF1B0, 0x190 bytes, matching. The frame's clean-up of slots and requests not refreshed. */
void func_002AF1B0(void)
{
    u8 *a;
    u8 *b = SLOT(0);
    u32 k, n = g_0045D58C;

    for (k = 0; k < 0x40; k++, b += 0x60) {
        if (b[0x5A] != 0) {
            if (b[0x5B] == 0)
                func_002AE1F0(b[0x59]);
            else if (b[0x5B] == 1)
                b[0x5B] = 0;
        }
    }
    a = REQ(0);
    for (k = 0; k < n; k++, a += 0x40) {
        u8 *o;

        if (a[0xC] == 0)
            continue;
        o = PS2_LOADP(u8 *, (a + 0x14));
        if (o != 0) {
            if (*(int *)(a + 0x20) == 0 && *(int *)(a + 0x24) == 0)
                FL38(o) |= 8;
            *(int *)(a + 0x20) = 0;
            *(int *)(a + 0x24) = 0;
        } else {
            u8 s = a[0xD];

            if (s >= 0x40)
                continue;
            if (*(int *)(a + 0x20) == 0 && *(int *)(a + 0x24) == 0) {
                slot_at(s)[0x5B] = 0;
                a[0xD] = 0x40;
                if (*(int *)(a + 0x10) != 0x107) {
                    func_002A6770(*(int *)(a + 0x10), g_00441390[*(int *)(a + 0x18)]);
                    *(int *)(a + 0x10) = -1;
                }
            }
            *(int *)(a + 0x20) = 0;
            *(int *)(a + 0x24) = 0;
        }
    }
}

/* 0x002AF340, 0x130 bytes, matching. Draws the shown slots for camera `cam`, dropping unused models. */
void func_002AF340(int cam, float *c)
{
    u32 *pk = SP_PKT;
    u64 used = 0;
    u32 k;
    u8 *b = SLOT(0);

    for (k = 0; k < 0x40; k++, b += sizeof(g_00792070[0])) {

        if (b[0x5A] != 0 && b[0x5B] == 2 && b[0x58] < 0x28) {
            pk = func_002AE2A0(*(float *)((u8 *)g_0078E010 + cam * 4 + *(u16 *)(b + 0x5C) * 0x40 + 0x28), pk, b, c);
            used |= 1ULL << b[0x58];
        }
    }
    for (k = 0; k < 0x28; k++) {
        if ((used & 1ULL << k) == 0 && g_00791FD0[k] != 0) {
            FL38(g_00791FD0[k]) |= 8;
            g_00791FD0[k] = 0;
        }
    }
    SP_PKT_SET(pk);
}

int func_001CC6C0(u32 f, const float *pos);
extern u64 g_0040C600[];

/* Whether clip point `c` is outside the view (any of x, y, z beyond +-w). */
static inline int off_view(const float *c)
{
    if (c[0] < -c[3] || c[0] > c[3])
        return 1;
    if (c[1] < -c[3] || c[1] > c[3])
        return 1;
    if (c[2] < -c[3] || c[2] > c[3])
        return 1;
    return 0;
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

/* The quadword `v` at the packet's end. */
#define OE_VEC(p, v) { u32 *q_ = (p); (p) += 4; v4_copy(q_, v); }

/* 0x002AF470, 0x5B0 bytes, matching. Draws the shown effect slots for view `v` (when any is shown,
 * g_0045D588 / g_0045D584): the microcode and camera block (0x002AE090), GS set-up (the effects'
 * texture, fixed alpha 0x80, no depth writes), then each slot with a model (+0x50 four parts of
 * 0x140, or +0x54 five of 0x1A0) whose point (+0x40) is inside the camera's clip box (+0x180):
 * its fog (0x001CC6C0) and strength (its request's view fade +0x28 times the depth fade
 * `fd[0]` x (`fd[3]` - z), within 0..1), its matrix block (+0, 5 quadwords), then its parts
 * (+0x54: with the vectors `b`, up 0x00424D00, `a`, each part turned by 72 degrees about the
 * point, 3000 below and 500 behind it). */
void func_002AF470(int v, u8 *a, u8 *b, u8 *d)
{
    float fade, c[4], o[4], turn[4][4];
    u32 *p = SP_PKT;
    const float *fd = (const float *)d;
    u32 i, k, fog;
    u8 *s, *box;

    if (g_0045D588 != 0 || g_0045D584 != 0) {
        p = func_002AE090(p);
        p = put_tag(p, 0x10000005, 0, 0x13000000, 0x51000005);
        p = (u32 *)put_gs((u64 *)p, 0x1000000000008004ULL, 0xE);
        p = (u32 *)put_gs((u64 *)p, g_0040C600[0], 6);
        p = (u32 *)put_gs((u64 *)p, 0x8000000048ULL, 0x42);
        p = (u32 *)put_gs((u64 *)p, (u64)(u32)func_00100FE0() | 0x13A000000ULL, 0x4E);
        p = (u32 *)put_gs((u64 *)p, 0x5000D, 0x47);
        s = SLOT(0);
        for (i = 0; i < 0x40; i++, s += 0x60) {
            fade = ((float *)(REQ(*(u16 *)(s + 0x5C)) + 0x28))[v];
            if (*(u32 *)(s + 0x50) == 0 && *(u32 *)(s + 0x54) == 0)
                continue;
            box = g_0045D2C0 + 0x180;
            m4_apply(c, box, s + 0x40);
            if (off_view(c))
                continue;
            fade *= f_max(0.0f, f_min(1.0f, fd[0] * (fd[3] - c[2])));
            fog = func_001CC6C0(0, (float *)(s + 0x40));
            p = put_tag(p, 0x10000001, 0, 0x11000000, 0x6C010008);
            *p++ = fog;
            *p++ = fog | 0x8000;
            *p++ = 0;
            *p++ = *(u32 *)&fade;
            p = put_tag(p, 0x30000005, PS2_ADDR(s), 0, 0);
            if (*(u32 *)(s + 0x50) != 0) {
                for (k = 0; k < 4; k++) {
                    p = put_tag(p, 0x30000014, *(u32 *)(s + 0x50) + k * 0x140, 0, 0);
                    p = func_002AE150(p);
                }
            } else if (*(u32 *)(s + 0x54) != 0) {
                p = put_tag(p, 0x10000003, 0, 0x11000000, 0x6C030013);
                OE_VEC(p, b);
                OE_VEC(p, g_00424D00);
                OE_VEC(p, a);
                for (k = 0; k < 5; k++) {
                    o[0] = 0.0f;
                    o[1] = -3000.0f;
                    o[2] = -500.0f;
                    o[3] = 0.0f;
                    m4_turn_y(turn, (float *)PS2_PTR(0x70000000), 3.1415927f * (72.0f * (float)(int)k) / 180.0f);
                    m4_apply(o, turn, o);
                    p = put_tag(p, 0x10000001, 0, 0x11000000, 0x6C010016);
                    { u32 *q_ = p; p += 4; v4_add(q_, o, s + 0x40); }
                    p = put_tag(p, 0x3000001A, *(u32 *)(s + 0x54) + k * 0x1A0, 0, 0);
                    p = func_002AE150(p);
                }
            }
        }
    }
    SP_PKT_SET(p);
}

/* ---- Requests made visible (0x002AE5B0-0x002AEBAC). Request: +0x00 index, +0x04 rotation vector
 * address, +0x08 yaw offset, +0x0D drawn slot, +0x10 sound, +0x14 model, +0x18 kind, +0x1C state,
 * +0x30 position. ---- */

#ifndef SW2E_PC
#pragma always_inline on
#endif
extern u8 g_00793870[], g_00793D70[];    /* the packets of kinds 0x1B and 0x15 */
extern float g_005B4C80[16], g_005B4EC0[16];    /* the clip matrices of the two views */
extern u8 g_005755A8[16];
/* The second player's view is on. */
#define PLAYER2_ON (((struct { signed char b0 : 1, b1 : 1; } *)&g_005755A8)->b1)
#define F32(p, o) (*(float *)((p) + (o)))

/* Gives request `req` a drawn slot when it has none: the slot, or 0. */
#define FX_TAKE_SLOT(b, req)                                            \
    if ((req)[0xD] < 0x40)                                              \
        return;                                                         \
    (req)[0xD] = func_002AE170();                                       \
    if ((req)[0xD] >= 0x40)                                             \
        return;                                                         \
    (b) = slot_at((req)[0xD])

/* The matrix of slot `b` from request `req`'s rotation (yaw plus +0x08), kept in `rot`, and
 * its position. */
static inline void fx_place_slot(u8 *b, u8 *req, float *rot)
{
    *(short *)(b + 0x5C) = *(int *)req;
    v4_copy(rot, PS2_LOADP(float *, (req + 4)));
    rot[1] = rot[1] + F32(req, 8);
    m4_rot_pos(b + 0x10, rot, req + 0x30);
}

/* 0x002AE5B0, 0xCC bytes, matching. Shows request `req` (kind 0x1B) in a drawn slot with the packet at
 * 0x00793870. */
void func_002AE5B0(u8 *req)
{
    float rot[4];
    u8 *b;

    FX_TAKE_SLOT(b, req);
    *(u32 *)(b + 0x50) = PS2_ADDR(g_00793870);
    fx_place_slot(b, req, rot);
    g_0045D588++;
}

/* 0x002AE680, 0xCC bytes, matching. Shows request `req` (kind 0x15) in a drawn slot with the packet at
 * 0x00793D70. */
void func_002AE680(u8 *req)
{
    float rot[4];
    u8 *b;

    FX_TAKE_SLOT(b, req);
    *(u32 *)(b + 0x54) = PS2_ADDR(g_00793D70);
    fx_place_slot(b, req, rot);
    g_0045D584++;
}

/* 0x002AE750, 0x174 bytes, matching. Shows request `req` in a drawn slot of its kind's shared model (the
 * model is made on first use with flags `f` | 1, and started when `start` is set); also starts
 * the kind's sound. */
void func_002AE750(u8 *req, u32 f, int start)
{
    int kind = *(int *)(req + 0x18);
    float rot[4];
    u8 *b, *m;

    FX_TAKE_SLOT(b, req);
    fx_place_slot(b, req, rot);
    b[0x58] = kind;
    if (g_00441390[kind] != 0xFF)
        *(u32 *)(req + 0x10) = func_002A6910(g_00441390[kind], 0, req + 0x30);
    if (g_00791FD0[kind] == 0) {
#ifdef SW2E_PC
        m = func_001C7F30(g_004412F0[kind], (float *)(req + 0x30), rot, f | 1);
        g_00791FD0[kind] = PS2_ADDR(m);
#else
        m = g_00791FD0[kind] = func_001C7F30(g_004412F0[kind], (float *)(req + 0x30), rot, f | 1);
#endif
        if (m != 0 && start != 0)
            func_001C8E80(m);
    }
}

/* Whether clip point `c` is outside the view (any of x, y, z beyond +-w). */
static inline int outside(const float *c)
{
    float w = c[3], x = c[0], y, z;

    if (x < -w || !(x <= w))
        return 1;
    y = c[1];
    if (y < -w || !(y <= w))
        return 1;
    z = c[2];
    if (z < -w || !(z <= w))
        return 1;
    return 0;
}

/* 0x002AE8D0, 0x2E0 bytes, matching. Places request `req`'s own model (flags `f` | 3, started when
 * `start` is set) unless it is kind 3 and off screen in every view; strength `s` goes to the
 * model's +0x2C unless the request's state is 2 (then the request keeps the model). */
void func_002AE8D0(float s, u8 *req, u32 f, int start)
{
    int kind = *(int *)(req + 0x18);
    u8 *m;
    float *pos = (float *)(req + 0x30);
    float c[4], *e, *from;
    int out;

    if (kind == 3) {
        from = g_005B4C80;
        m4_apply(c, from, pos);
        out = outside(c);
        if (PLAYER2_ON) {
            from = g_005B4EC0;
            m4_apply(c, from, pos);
            out = out && outside(c);
        }
    } else {
        out = 0;
    }
    if (!out) {
        from = PS2_LOADP(float *, (req + 4));
        e = c;
        v4_copy(e, from);      /* the rotation */
        c[1] = c[1] + F32(req, 8);
        m = func_001C7F30(g_004412F0[kind], pos, e, f | 3);
        if (m != 0) {
            if (kind == 0x11)
                *(u32 *)(m + 0x38) |= 0x20;
            if (start != 0)
                func_001C8E80(m);
            if (g_00441390[kind] != 0xFF)
                *(u32 *)(req + 0x10) = func_002A6910(g_00441390[kind], 0, (u8 *)pos);
            if (*(int *)(req + 0x1C) != 2) {
                F32(m, 0x2C) = s;
                *(u32 *)(m + 0x34) &= ~1;
                *(u32 *)(m + 0x34) &= ~2;
            } else {
                *(u32 *)(m + 0x100) = *(u32 *)req;
                *(u32 *)(req + 0x14) = PS2_ADDR(m);
            }
        }
    }
}
