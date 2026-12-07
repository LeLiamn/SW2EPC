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
extern int g_00441430[0x28], g_004414D0[0x28], g_00441390[0x28], g_004412F0[0x28];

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

void func_002ADA00(void);
void func_002ADDE0(void);
u32 *func_002AE2A0(float f, u32 *p, u8 *slot, float *cam);

/* 0x002AE090, 0xC0 bytes. The effects' microcode and camera block. */
u32 *func_002AE090(u32 *p)
{
    int k;

    p[0] = 0x50000000;
    p[1] = (u32)PS2_ADDR(g_004004B0);
    p[2] = 0x11000000;
    p[3] = 0;
    p[4] = 0x10000008;
    p[5] = 0;
    p[6] = 0x11000000;
    p[7] = 0x6C080000;
    for (k = 0; k < 16; k++)
        p[8 + k] = *(u32 *)(g_0045D2C0 + 0x100 + k * 4);
    for (k = 0; k < 16; k++)
        p[0x18 + k] = *(u32 *)(g_0045D2C0 + 0xC0 + k * 4);
    p[0x28] = 0x10000000;
    p[0x29] = 0;
    p[0x2A] = 0;
    p[0x2B] = 0x14000000;
    return p + 0x2C;
}

/* 0x002AE150, 0x20 bytes, matching. */
u32 *func_002AE150(u32 *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* 0x002AE170, 0x80 bytes, matching. Takes a drawn slot (0x40: none). */
u32 func_002AE170(void)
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
void func_002AE1F0(u32 k)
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

/* 0x002AEBB0, 0x150 bytes. Clears every request and slot. */
void func_002AEBB0(void)
{
    u32 k;
    int j;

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
        for (j = 0; j < 16; j++)
            *(u32 *)(b + 0x10 + j * 4) = ((u32 *)PS2_PTR(0x70000000))[j];
    }
    for (k = 0; k < 0x28; k++)
        g_00791FD0[k] = 0;
    func_002ADA00();
    func_002ADDE0();
    g_0045D584 = 0;
    g_0045D588 = 0;
    g_0045D58C = 0;
}

/* 0x002AED00, 0x100 bytes. A new effect request of kind `kind` at `pos`; its index (0xFF:
 * none). */
u32 func_002AED00(float f, int kind, u32 *pos, int b)
{
    u8 *a;
    u32 r;

    if (g_0045D57C >= 0xFF)
        return 0xFF;
    a = REQ(g_0045D57C);
    a[0xC] = 1;
    *(int *)(a + 0x18) = kind;
    *(int *)(a + 4) = b;
    if (g_00441570[kind] != 0)
        f = f * -1.0f;
    *(float *)(a + 8) = f;
    g_0045CEC8--;
    *(int *)(a + 0x1C) = g_00441430[kind];
    *(int *)(a + 0x10) = 0x107;
    g_0045D58C++;
    a[0xD] = 0x40;
    *(int *)(a + 0x20) = 0;
    *(int *)(a + 0x24) = 0;
    *(u32 *)(a + 0x30) = pos[0];
    *(u32 *)(a + 0x34) = pos[1];
    *(u32 *)(a + 0x38) = pos[2];
    *(u32 *)(a + 0x3C) = pos[3];
    *(int *)(a + 0x14) = 0;
    r = *(u32 *)a;
    for (; g_0045D57C < 0xFF; g_0045D57C++) {
        if (REQ(g_0045D57C)[0xC] == 0)
            return r;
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

/* 0x002AF1B0, 0x190 bytes. The frame's clean-up of slots and requests not refreshed. */
void func_002AF1B0(void)
{
    u32 n = g_0045D58C, k;

    for (k = 0; k < 0x40; k++) {
        u8 *b = SLOT(k);

        if (b[0x5A] != 0) {
            if (b[0x5B] == 0)
                func_002AE1F0(b[0x59]);
            else if (b[0x5B] == 1)
                b[0x5B] = 0;
        }
    }
    for (k = 0; k < n; k++) {
        u8 *a = REQ(k), *o;

        if (a[0xC] == 0)
            continue;
        o = PS2_LOADP(u8 *, (a + 0x14));
        if (o == 0) {
            u8 s = a[0xD];

            if (s < 0x40 && *(int *)(a + 0x20) == 0 && *(int *)(a + 0x24) == 0) {
                SLOT(s)[0x5B] = 0;
                a[0xD] = 0x40;
                if (*(int *)(a + 0x10) != 0x107) {
                    func_002A6770(*(int *)(a + 0x10), g_00441390[*(int *)(a + 0x18)]);
                    *(int *)(a + 0x10) = -1;
                }
            }
        } else if (*(int *)(a + 0x20) == 0 && *(int *)(a + 0x24) == 0) {
            FL38(o) |= 8;
        }
        *(int *)(a + 0x20) = 0;
        *(int *)(a + 0x24) = 0;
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

void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */
int func_001CC6C0(u32 f, const float *pos);
extern u64 g_0040C600;                   /* the effects' TEX0 */

/* Puts the quadword (a, b, c, d) at `p`; returns the address after. */
static u32 *oe_q(u32 *p, u32 a, u32 b, u32 c, u32 d)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

/* Copies quadword `s` to `p`; returns the address after. */
static u32 *oe_qw(u32 *p, const u32 *s)
{
    p[0] = s[0];
    p[1] = s[1];
    p[2] = s[2];
    p[3] = s[3];
    return p + 4;
}

/* 0x002AF470, 0x5B0 bytes. Draws the shown effect slots for view `v` (when any is shown,
 * g_0045D588 / g_0045D584): the microcode and camera block (0x002AE090), GS set-up (the effects'
 * texture, fixed alpha 0x80, no depth writes), then each slot with a model (+0x50 four parts of
 * 0x140, or +0x54 five of 0x1A0) whose point (+0x40) is inside the camera's clip box (+0x180):
 * its fog (0x001CC6C0) and strength (its request's view fade +0x28 times the depth fade
 * `fd[0]` x (`fd[3]` - z), within 0..1), its matrix block (+0, 5 quadwords), then its parts
 * (+0x54: with the vectors `b`, up 0x00424D00, `a`, each part turned by 72 degrees about the
 * point, 3000 below and 500 behind it). */
void func_002AF470(int v, u8 *a, u8 *b, u8 *d)
{
    u32 *p = SP_PKT;
    float *fd = (float *)d;
    u32 i, k;

    if (g_0045D588 == 0 && g_0045D584 == 0) {
        SP_PKT_SET(p);
        return;
    }
    p = func_002AE090(p);
    p = oe_q(p, 0x10000005, 0, 0x13000000, 0x51000005);
    ((u64 *)p)[0] = 0x1000000000008004ULL;
    ((u64 *)p)[1] = 0xE;
    ((u64 *)p)[2] = g_0040C600;
    ((u64 *)p)[3] = 6;
    ((u64 *)p)[4] = 0x8000000048ULL;
    ((u64 *)p)[5] = 0x42;
    ((u64 *)p)[6] = (u32)func_00100FE0() | 0x13A000000ULL;
    ((u64 *)p)[7] = 0x4E;
    ((u64 *)p)[8] = 0x5000D;
    ((u64 *)p)[9] = 0x47;
    p += 20;
    for (i = 0; i < 0x40; i++) {
        u8 *s = SLOT(i);
        float *m = (float *)(g_0045D2C0 + 0x180), *pos = (float *)(s + 0x40), c[4], f, fade;
        int out;
        u32 fog;

        fade = *(float *)(REQ(*(u16 *)(s + 0x5C)) + 0x28 + v * 4);
        if (*(u32 *)(s + 0x50) == 0 && *(u32 *)(s + 0x54) == 0)
            continue;
        for (k = 0; k < 4; k++)
            c[k] = m[k] * pos[0] + m[4 + k] * pos[1] + m[8 + k] * pos[2] + m[12 + k] * pos[3];
        out = c[0] < -c[3] || !(c[0] <= c[3]) || c[1] < -c[3] || !(c[1] <= c[3])
              || c[2] < -c[3] || !(c[2] <= c[3]);
        if (out)
            continue;
        f = fd[0] * (fd[3] - c[2]);
        f = f < 1.0f ? f : 1.0f;
        f = f > 0.0f ? f : 0.0f;
        fade = fade * f;
        fog = func_001CC6C0(0, pos);
        p = oe_q(p, 0x10000001, 0, 0x11000000, 0x6C010008);
        p[0] = fog;
        p[1] = fog | 0x8000;
        p[2] = 0;
        *(float *)(p + 3) = fade;
        p += 4;
        p = oe_q(p, 0x30000005, PS2_ADDR(s), 0, 0);
        if (*(u32 *)(s + 0x50) != 0) {
            for (k = 0; k < 4; k++) {
                p = oe_q(p, 0x30000014, *(u32 *)(s + 0x50) + k * 0x140, 0, 0);
                p = func_002AE150(p);
            }
        } else {
            p = oe_q(p, 0x10000003, 0, 0x11000000, 0x6C030013);
            p = oe_qw(p, (u32 *)b);
            p = oe_qw(p, (u32 *)g_00424D00);
            p = oe_qw(p, (u32 *)a);
            for (k = 0; k < 5; k++) {
                float r[4][4], o[4] = { 0.0f, -3000.0f, -500.0f, 0.0f }, w[4];
                int j;

                vu0_rotate(r, (float (*)[4])PS2_PTR(0x70000000), (float)(int)k * 72.0f * 3.1415927f / 180.0f);
                for (j = 0; j < 4; j++)
                    w[j] = r[0][j] * o[0] + r[1][j] * o[1] + r[2][j] * o[2] + r[3][j] * o[3] + pos[j];
                p = oe_q(p, 0x10000001, 0, 0x11000000, 0x6C010016);
                p = oe_qw(p, (u32 *)w);
                p = oe_q(p, 0x3000001A, *(u32 *)(s + 0x54) + k * 0x1A0, 0, 0);
                p = func_002AE150(p);
            }
        }
    }
    SP_PKT_SET(p);
}
