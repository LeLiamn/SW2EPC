/*
 * emp_battle_setup.c - the Empire battle's set-up data (0x007B95E0: the battle's kind, its two
 * sides' 8 officer slots of 0x1C bytes, tactics) and the battle voice queue (16 entries at
 * 0x007B9560). Original file name unknown (parts of 0x00369560-0x0036F5E0).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00327E90   /* the original callers here see it this way */
int func_00327E90(void);
#define SW2E_OWN_PROTO_func_002F57F0   /* func_0036D180 passes its int unmasked once */
int func_002F57F0(int w);
#define SW2E_OWN_PROTO_func_00383360   /* 0x00369FE0 passes a ninth argument (whether it is the first row) */
void func_00383360(int, int, int, int, int, int, int, int, int);
#define DRAW_ROW(a, b, c, d, e, f, g, h, i) func_00383360(a, b, c, d, e, f, g, h, i)
#else
#define DRAW_ROW(a, b, c, d, e, f, g, h, i) func_00383360(a, b, c, d, e, f, g, h)
#endif
#define SW2E_FILE_EMP_BATTLE_SETUP_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int g_0045D784, g_0045D788, g_0045D78C, g_0045D790, g_0045D794, g_0045D798;
extern int g_0045D7A0, g_0045D7A8, g_0045D7AC;   /* (small data) the voice queue */
extern u32 g_007B95E0[];
extern int g_007B95EC[];
extern int g_007B95F4[];
extern int g_007B95F0[];
extern u32 g_007B9600[];
extern u32 g_007B9620[];
extern int g_007B9624[];
extern u8 g_007B9628[2][8][0x1C];        /* the two sides' officer slots */
extern u8 g_007B962A[2][8][0x1C];        /* the same from +2 */
extern u8 g_007B9634[2][8][0x1C];        /* the same from +0xC (the code addresses it so) */
extern int g_007B97E8[8], g_007B9808[8], g_007B9830[];
extern u8 g_007B9838[];
extern int g_007B983C[][8];
extern u8 g_007B9880[];
extern u8 g_006AA5F6, g_006AA5F7, g_006AA5F8, g_006AA5F9;
extern u8 g_006AA5F4[];                  /* the same bytes from 0x006AA5F4 */
extern u8 g_00669D60[];
extern int g_00669F9C[];
extern int (*g_00448440[0x1F])(void);

#define SLOT(s, k) g_007B9628[s][k]

/* Whether `o` is an officer index (0-0x19E). */
static inline int officer_ok(int o)
{
    int ok = 0;

    if (o >= 0)
        if (o < 0x19F)
            ok = 1;
    return ok;
}

void func_00369990(int k);
void func_003698F0(void);
void func_0032D3C0(int a);
void func_00369FE0(void);
int func_0036DB00(int a, int b);
void func_0011EB80(u8 *to, const u8 *from, int n);
void func_0036E040(void);

/* 0x00369560, 0x10 bytes, matching. */
int func_00369560(void)
{
    return g_0045D784 == 0;
}

/* 0x00369570, 0x8 bytes, matching. */
int func_00369570(void)
{
    return g_0045D798;
}

/* 0x003697C0, 0x28 bytes, matching. */
void func_003697C0(void)
{
    func_00102990();
    g_0045D784 = 0;
    g_0045D788 = -1;
}

/* 0x003697F0, 0x20 bytes, matching. */
void func_003697F0(void)
{
    g_0045D784 = 0;
    g_0045D798 = 0;
    g_0045D788 = -1;
    g_0045D78C = -1;
    g_0045D794 = 0;
    g_0045D790 = 0;
}

/* 0x00369810, 0x8 bytes, matching. */
int func_00369810(void)
{
    return g_0045D7A8;
}

/* 0x00369880, 0x8 bytes, matching. */
void func_00369880(int v)
{
    g_0045D7A0 = v;
}

/* 0x00369A50, 0x58 bytes, matching. Stops all the queued voices. */
void func_00369A50(void)
{
    int k;

    for (k = 0; k < g_0045D7AC; k++)
        func_00369990(k);
    func_003697C0();
    func_003698F0();
}

/* 0x00369C30, 0x14 bytes, matching. */
static int func_00369C30(void)
{
    return 1 < (*g_007B95E0);
}

/* 0x00369C50, 0x34 bytes, matching. Whether the battle is an event one (kinds 6-0x12). */
static int func_00369C50(void)
{
    if ((int)(*g_007B95E0) >= 6 && (int)(*g_007B95E0) <= 0x12)
        return 1;
    return 0;
}

/* 0x00369D00, 0x24 bytes, matching. */
static int func_00369D00(void)
{
    return officer_ok(g_007B9600[0]);
}

/* 0x00369FB0, 0x24 bytes, matching. */
void func_00369FB0(void)
{
    func_0032D3C0(PS2_ADDR(func_0030D7D0()));
}

/* 0x0036A560, 0x50 bytes, matching. */
void func_0036A560(void)
{
    switch (g_007B95EC[0]) {
    case 1:
        func_00369FB0();
        break;
    case 0:
        func_00369FE0();
        break;
    }
}

/* 0x0036AA20, 0x34 bytes, matching. */
void func_0036AA20(void)
{
    func_003A92D0();
    func_003A80A0(0);
    func_003A9060(-1);
    func_003A7D90();
}

/* 0x0036B1E0, 0xC bytes, matching. */
int func_0036B1E0(void)
{
    return (*g_007B95F0);
}

/* 0x0036B1F0, 0xC bytes, matching. */
int func_0036B1F0(void)
{
    return (*g_007B95F4);
}

/* 0x0036B260, 0x14 bytes, matching. Whether the battle runs in the second mode. */
int func_0036B260(void)
{
    return ((*g_007B9620) & 1) != 0;
}

/* 0x0036B200, 0x5C bytes, matching. */
int func_0036B200(void)
{
    int s = func_00362570();

    if (func_0036B260() != 0 && (s == 0 || s == 4 || s == 2))
        return 0;
    return 1;
}

/* 0x0036B2F0, 0x14 bytes, matching. */
int func_0036B2F0(void)
{
    return ((*g_007B9620) & 8) != 0;
}

/* 0x0036B310, 0x14 bytes, matching. */
int func_0036B310(void)
{
    return ((*g_007B9620) & 0x10) != 0;
}

/* 0x0036B330, 0xC bytes, matching. */
int func_0036B330(void)
{
    return (*g_007B9624);
}

/* 0x0036B340, 0x54 bytes, matching. Slot `k` of side `s`: its officer. */
u32 func_0036B340(u32 s, u32 k)
{
    if (s >= 2 || !(k < 8))
        return 0;
    return *(u16 *)SLOT(s, k);
}

/* 0x0036B3A0, 0x54 bytes, matching. */
u32 func_0036B3A0(u32 s, u32 k)
{
    if (s >= 2 || !(k < 8))
        return 0;
    return *(u16 *)g_007B962A[s][k];
}

/* 0x0036B4A0, 0x30 bytes, matching. */
int func_0036B4A0(int s, int k)
{
    return *(int *)g_007B9634[s][k];
}

/* 0x0036B4D0, 0x34 bytes, matching. */
u32 func_0036B4D0(int s, int k, int j)
{
    return SLOT(s, k)[j + 0x10];
}

/* 0x0036B6C0, 0x30 bytes, matching. */
u32 func_0036B6C0(int s, int k)
{
    return SLOT(s, k)[0x19];
}

/* 0x0036B6F0, 0x28 bytes, matching. */
u32 func_0036B6F0(int p)
{
    return func_0036B6C0(0, func_00362320(p));
}

/* 0x0036B820, 0x60 bytes, matching. Whether slot `k` of side `s` has flags `m`. */
int func_0036B820(u32 s, u32 k, u8 m)
{
    u8 f;

    if (s >= 2 || !(k < 8))
        return 0;
    f = *((u8 *)g_007B9620 + s * 0xE0 + k * 0x1C + 14);
    return (f & m) != 0;
}

/* 0x0036B880, 0x38 bytes, matching. */
int func_0036B880(u32 s, u32 k)
{
    if (s >= 2 || !(k < 8))
        return 0;
    return func_0036B820(s, k, 1);
}

/* 0x0036B940, 0x38 bytes, matching. */
int func_0036B940(u32 s, u32 k)
{
    if (s >= 2 || !(k < 8))
        return 0;
    return func_0036B820(s, k, 8);
}

/* 0x0036B8C0, 0x74 bytes, matching. Side `s`'s first slot with flag 8 (8: none). */
int func_0036B8C0(u32 s)
{
    int k, r = 8;

    for (k = 0; k < 8; k++) {
        if (!func_0036B940(s, k))
            continue;
        r = k;
        break;
    }
    return r;
}

/* 0x0036B980, 0x30 bytes, matching. */
int func_0036B980(u32 s)
{
    if (s < 2)
        return g_007B9830[s];
    return 0;
}

/* 0x0036B9B0, 0x14 bytes, matching. */
u8 func_0036B9B0(int k)
{
    return g_007B9838[k];
}

/* 0x0036B9D0, 0x50 bytes, matching. */
u8 func_0036B9D0(void)
{
    int k;
    u8 n = 0;

    for (k = 0; k < 4; k++)
        n += func_0036B9B0(k);
    return n;
}

/* 0x0036BA20, 0x20 bytes, matching. */
int func_0036BA20(int a, int b)
{
    return g_007B983C[a][b];
}

/* 0x0036BA40, 0x18 bytes, matching. */
int func_0036BA40(int k)
{
    return g_007B97E8[k];
}

/* 0x0036BA60, 0x18 bytes, matching. */
int func_0036BA60(int k)
{
    return g_007B9808[k];
}

/* 0x0036CFC0, 0x3C bytes, matching. */
void func_0036CFC0(void)
{
    u8 *s = ((struct { u8 pad[0x10]; u8 b[8]; } *)(g_006AA5F4 - 0x10))->b;

    g_007B9838[0] = s[2];
    g_007B9838[1] = s[3];
    g_007B9838[2] = s[4];
    g_007B9838[3] = s[5];
}

/* 0x0036D130, 0x20 bytes, matching. */
void func_0036D130(int a, int b, int v)
{
    g_007B983C[a][b] = v;
}

/* 0x0036D150, 0x18 bytes, matching. */
void func_0036D150(int v)
{
    u32 f = 0;

    if (v != 0)
        f |= 8;
    (*g_007B9620) = f;
}

/* 0x0036D170, 0xC bytes, matching. */
void func_0036D170(void)
{
    (*g_007B9620) = 0;
}

/* 0x0036D2E0, 0x14 bytes, matching. Whether this is an Empire battle. */
int func_0036D2E0(void)
{
    return *(int *)(g_00669D60 + 0x58) == 0;
}

/* 0x0036D300, 0x10 bytes, matching. */
u32 func_0036D300(void)
{
    return *(u32 *)(g_00669D60 + 0x200) & 0x10;
}

/* 0x0036D310, 0x38 bytes, matching. Whether the battle is of kind 0x10-0x12. */
int func_0036D310(void)
{
    int r = (u32)func_00362570() < 0x10 ? 0 : 1;

    if (r)
        r = (u32)func_00362570() < 0x13;
    return r;
}

/* 0x0036D350, 0x24 bytes, matching. The force of slot `k` of side `s`. */
int func_0036D350(int s, int k)
{
    return func_002F4080(func_003620E0(s, k));
}

/* 0x0036D380, 0x24 bytes, matching. */
int func_0036D380(int s, int k)
{
    return func_002F9A90(func_0036D350(s, k));
}

/* 0x0036D3B0, 0x44 bytes, matching. */
int func_0036D3B0(int o)
{
    if (func_0036D2E0() != 0)
        return o == func_00327870();
    return 0;
}

/* 0x0036D500, 0x4C bytes, matching. Side `s`'s force. */
int func_0036D500(int s)
{
    if (func_0036D2E0() != 0)
        return func_002F4080(func_003620E0(s, 0));
    return 0x19;
}

/* 0x0036D550, 0x48 bytes, matching. Side `s`'s lord. */
int func_0036D550(int s)
{
    if (func_0036D2E0() != 0)
        return func_002F8F20(func_0036D500(s));
    return 0x19F;
}

/* 0x0036D6A0, 0x24 bytes, matching. */
int func_0036D6A0(int p)
{
    return func_002F4080(func_00363720(p));
}

/* 0x0036D6D0, 0x24 bytes, matching. */
int func_0036D6D0(void)
{
    return func_002FB3B0(func_0036D6A0(0));
}

/* 0x0036D700, 0x3C bytes, matching. */
int func_0036D700(void)
{
    if (func_0036D2E0() != 0)
        return func_00327E90() > 9;
    return 0;
}

/* 0x0036D740, 0x38 bytes, matching. */
int func_0036D740(void)
{
    if (func_0036D2E0() != 0)
        return func_00327E90() < -9;
    return 0;
}

/* 0x0036DBA0, 0x5C bytes, matching. */
int func_0036DBA0(int a, int b)
{
    int x = func_002F47A0(a, b), y = func_0036DB00(a, b);

    return y < x ? x : y;
}

/* 0x0036DC00, 0x30 bytes, matching. */
int func_0036DC00(int a)
{
    return func_0036DBA0(a, func_002F6A60(a));
}

/* 0x0036DC30, 0x44 bytes, matching. */
int func_0036DC30(int a, int b)
{
    int x = func_002F47A0(a, b);

    return x < func_0036DB00(a, b);
}

/* 0x0036DC80, 0x50 bytes, matching. */
int func_0036DC80(int a, int b)
{
    if (func_0036DBA0(a, b) == 0)
        return 0;
    return func_002F4900(a, b) != 0;
}

/* 0x0036E110, 0x1C bytes, matching. */
void func_0036E110(void)
{
    func_0036E040();
}

/* 0x0036E130, 0x40 bytes, matching. */
void func_0036E130(void)
{
    if (*(int *)(g_00669D60 + 0x20C) == 1)
        func_0036E110();
    else
        func_0036E080();
}

/* 0x0036E3C0, 0x40 bytes, matching. Every 50 frames. */
void func_0036E3C0(void)
{
    if ((*g_00669F9C) % 0x32 == 0) {
        func_0036E260();
        func_0036E310();
    }
}

/* 0x0036E400, 0x1C bytes, matching. */
void func_0036E400(int a, int b)
{
    func_0036DD90(a, b, 0x1E);
}

/* 0x0036EEB0, 0x1C bytes, matching. */
void func_0036EEB0(int a, int b)
{
    func_0036DD90(a, b, 0x78);
}

/* 0x0036EEE0, 0x3C bytes, matching. */
void func_0036EEE0(int s, int b)
{
    if (s == 0)
        g_00669D60[0x252] = 1;
    else
        g_00669D60[0x251] = 1;
    func_0036DD90(s, b, 0x78);
}

/* 0x0036EF20, 0x4C bytes, matching. */
void func_0036EF20(int s)
{
    if (func_0036F520(s, 0x1D) == 0) {
        if (s == 0)
            g_00669D60[0x252] = 0;
        else
            g_00669D60[0x251] = 0;
    }
}

/* 0x0036EF70, 0x1C bytes, matching. */
void func_0036EF70(int a, int b)
{
    func_0036DD90(a, b, 0x78);
}

/* 0x0036EFA0, 0x1C bytes, matching. */
int func_0036EFA0(u32 v)
{
    return 0x14 < v && v < 0x1F;
}

/* 0x0036F180, 0x54 bytes, matching. */
int func_0036F180(u32 v)
{
    /* the jump table at 0x00448440 */
    switch (v) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return 0;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        return 1;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        return 2;
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        return 3;
    }
    return 4;
}

/* 0x0036F5C0, 0x20 bytes, matching. */
int func_0036F5C0(int s)
{
    return func_0036F520(s, 0x1C) != 0;
}

/* The voice queue's player and more battle set-up checks (parts of 0x00369580-0x0036E730). */

extern u8 g_0045D780;
extern int g_0045D79C, g_0045D7A4;
extern int g_007B9560[0x10][2];          /* the voice queue (voice, delay) */
extern int g_007B95FC[8];                /* the battle's officers */
extern int g_007B9828[2];
#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#define g_0045D2F0_SET(v) (g_0045D2F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F0;
#define g_0045D2F0_a (*(ps2ptr *)&g_0045D2F0)
#define g_0045D2F0_SET(v) (g_0045D2F0 = (v))
#endif
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 0x10) & 0xFFFF)

int func_0036B880(u32 s, u32 k);
void func_0036D180(int o, u8 *p);
extern u8 g_006A1D58[][0x68];

/* 0x00369580, 0x94 bytes, matching. The voice player's frame (a 50-frame pause between voices). */
void func_00369580(void)
{
    if (g_0045D790 >= 1) {
        g_0045D790--;
    } else if (g_0045D798 != 0) {
        if (g_0045D794 != 0) {
            g_0045D780 = g_0045D780 == 0;
            if (g_0045D780 == 0) {
                if (func_00102960(0) != 0) {
                    g_0045D794 = 0;
                    if (func_0023A630() != 0)
                        g_0045D798 = 1;
                    else
                        g_0045D798 = 0;
                }
            }
        } else {
            g_0045D794 = 1;
        }
    }
}

/* 0x00369620, 0xB0 bytes, matching. Steps the voice loading (1 load, 2 wait, 4 loaded, 5 ready). */
void func_00369620(void)
{
    switch (g_0045D784) {
    case 0:
        break;
    case 1:
        if (func_00102960(0) != 0)
            g_0045D784 = 2;
        break;
    case 2:
        if (func_0023A630() == 0)
            g_0045D784 = 4;
        break;
    case 4:
        if (func_00102960(0) != 0)
            g_0045D784 = 5;
        break;
    case 5:
        break;
    }
    func_00369580();
}

void func_00369750(int v);

/* 0x003696D0, 0x80 bytes, matching. Plays voice `v` once it is ready; whether it started. */
int func_003696D0(int v)
{
    if (v == -1)
        return 1;
    if (g_0045D788 != v) {
        func_00369750(v);
        return 0;
    }
    if (g_0045D784 != 5)
        return 0;
    func_0023A6D0(v);
    g_0045D784 = 0;
    g_0045D798 = 1;
    g_0045D790 = 0x32;
    g_0045D794 = 0;
    g_0045D78C = g_0045D788;
    return 1;
}

/* 0x00369750, 0x68 bytes, matching. Starts loading voice `v`. */
void func_00369750(int v)
{
    if (v == -1)
        return;
    if (g_0045D788 == v) {
        if (g_0045D784 == 0)
            g_0045D784 = 5;
        return;
    }
    func_0023A660(v);
    g_0045D784 = 1;
    g_0045D788 = v;
}

/* 0x00369820, 0x58 bytes, matching. Moves to the next queued voice. */
void func_00369820(void)
{
    while (g_0045D7A8 < g_0045D7AC) {
        g_0045D7A8++;
        if (g_007B9560[g_0045D7A8][0] != -1)
            break;
    }
}

/* 0x00369890, 0x60 bytes, matching. Queues voice `v` after `d` frames; its slot. */
int func_00369890(int v, int d)
{
    if (v == -1)
        return 1;
    if (g_0045D7AC >= 0x10)
        return 0x10;
    g_007B9560[g_0045D7AC][0] = v;
    g_007B9560[g_0045D7AC][1] = d;
    return g_0045D7AC++;
}

/* 0x00369C90, 0x6C bytes, matching. Whether the battle's cost fits the player force's means. */
int func_00369C90(void)
{
    int v = (*g_007B95F0);

    if (func_002F9060(func_00327D50()) * 10 < v)
        return 0;
    return officer_ok(g_007B95FC[0]);
}

/* 0x0036A9B0, 0x6C bytes, matching. */
void func_0036A9B0(void)
{
    int k;

    for (k = 0; k < 8; k++) {
        int ok = 0;
        int o = *(int *)((u8 *)g_007B95E0 + 0x1C + k * 4);

        if (o >= 0)
            if (o < 0x19F)
                ok = 1;
        if (ok)
            func_002F4760(o, 10);
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0036B170, 0x64 bytes, matching. */
void func_0036B170(int *out)
{
    int k;

    for (k = 0; k < 8; k++)
        out[k] = g_007B95FC[k];
}
#pragma pop

/* 0x0036B280, 0x68 bytes, matching. */
int func_0036B280(int s)
{
    u32 m;

    if (s < 0 || !(s < 2))
        return 0;
    switch (s) {
    case 0:
        m = 2;
        break;
    case 1:
        m = 4;
        break;
    default:
        return 0;
    }
    return ((*g_007B9620) & m) != 0;
}

/* 0x0036B400, 0x9C bytes, matching. Slot `k`'s soldiers lost. */
int func_0036B400(u32 s, u32 k)
{
    if (s >= 2 || k >= 8)
        return 0;
    if ((int)(func_0036B3A0(s, k) - func_0036B340(s, k)) < 0)
        return 0;
    return func_0036B3A0(s, k) - func_0036B340(s, k);
}

/* 0x0036B510, 0x6C bytes, matching. */
u32 func_0036B510(u32 x)
{
    int k;
    u32 n = 0;

    for (k = 0; k < 8; k++)
        n = (n + func_0036B4D0(0, func_00362320(x), k)) & 0xFF;
    return n;
}

/* 0x0036C4B0, 0x80 bytes, matching. The slot of side `s`'s lord (8: none). */
int func_0036C4B0(u32 s)
{
    int k;
    int l = func_002F8F20(func_002F4080(func_003620E0(s, 0)));

    for (k = 0; k < 8; k++) {
        if (l == func_003620E0(s, k))
            return k;
    }
    return 8;
}

/* 0x0036CE50, 0x98 bytes, matching. Both sides' soldier totals. */
void func_0036CE50(void)
{
    u32 s;
    u32 k;

    for (s = 0; s < 2; s++) {
        int n = 0;

        for (k = 0; k < 8; k++) {
            if (func_0036B880(s, k) != 0)
                n += func_0036B340(s, k);
        }
        *(int *)((u8 *)g_007B9620 + 0x208 + s * 4) = n;
    }
}

/* 0x0036CEF0, 0xC4 bytes, matching. Both sides' losses. */
void func_0036CEF0(void)
{
    u32 s, k;

    for (s = 0; s < 2; s++) {
        int n = 0;

        for (k = 0; k < 8; k++) {
            u8 **g = func_0033EF80(k + s * 8);

            if (func_0036B880(s, k) != 0 && func_0033B1E0(g) != 0)
                n += func_0036B400(s, k);
        }
        *(int *)((u8 *)g_007B9620 + s * 4 + 0x210) = n;
    }
}

/* 0x0036D230, 0xB0 bytes, matching. Resets the unlock bookkeeping (`v`: from the save instead). */
void func_0036D230(int v)
{
    int k;

    if (v != 0) {
        func_003A5240();
    } else {
        for (k = 0; k < 0x79; k++)
            func_0036D180(k, func_00328B30(k));
        for (k = 0; k < 0x1C; k++) {
            func_00328A00(k, 0);
            func_00328AA0(k, 0);
        }
        func_0019FC30();
        for (k = 0; k < 2; k++)
            func_00329450(k, 4);
    }
}

/* 0x0036D400, 0x7C bytes, matching. Whether officer `o` is a player officer (Empire battles). */
int func_0036D400(int o)
{
    int k, r = 0;

    if (func_0036D2E0() == 0)
        return 0;
    for (k = 0; k < 4; k++) {
        if (o != func_00327AE0(k))
            continue;
        r = 1;
        break;
    }
    return r;
}

/* 0x0036D480, 0x80 bytes, matching. Side `s`'s lord's colour. */
int func_0036D480(int s)
{
    int o = func_003620E0(s, 0), f;

    if (func_0036D2E0() != 0) {
        f = func_002F4080(o);
        if (f >= 0 && f < 0x19)
            o = func_002F8F20(f);
    }
    if (!(o >= 0 && o < 0x19F))
        return 0;
    return func_002F6850(o);
}

/* 0x0036D5A0, 0x74 bytes, matching. Side `s`'s province count. */
int func_0036D5A0(u32 s)
{
    int f;

    if (s >= 2)
        return 0;
    f = func_0036D500(s);
    if (f < 0 || f >= 0x19)
        return s == 0 ? 10 : 4;
    return func_002FB3B0(f);
}

/* 0x0036D620, 0x78 bytes, matching. */
int func_0036D620(int s)
{
    int f;

    if (func_0036D2E0() == 0)
        return 0;
    if (s == func_0035F0C0())
        return 0;
    f = func_00362490();
    if (f < 0 || f >= 0x19)
        return 0;
    return func_0030B090(f);
}

/* 0x0036D780, 0x5C bytes, matching. */
int func_0036D780(void)
{
    if (func_0036D310() != 0)
        return 0;
    if (func_0036D2E0() != 0)
        return func_002FABC0(func_0036D6A0(0)) > 499;
    return 1;
}

/* 0x0036D7E0, 0x68 bytes, matching. */
int func_0036D7E0(void)
{
    if (func_0036D2E0() != 0) {
        switch (func_003623B0()) {
        case 0:
        case 1:
            return func_00327CC0() != 3;
        default:
            return 0;
        }
    }
    return 0;
}

/* 0x0036D970, 0x40 bytes, matching. Whether pairs (a, b) and (c, d) are the same pair. */
int func_0036D970(int a, int b, int c, int d)
{
    int r = a == c;

    if (r)
        r = b == d;
    if (!r) {
        r = a == d;
        if (r)
            r = b == c;
    }
    return r;
}

/* 0x0036DB00, 0x9C bytes, matching. */
int func_0036DB00(int o, int k)
{
    int f;

    if (func_0032E7B0() != 0)
        return 0;
    if (!(k >= 0 && k < 0x35))
        return 0;
    if (k < 0x28) {
        f = func_002F4080(o);
        if (f >= 0 && f < 0x19)
            return func_0036D9B0(f, k);
    }
    return 0;
}

/* 0x0036E680, 0xB4 bytes, matching. One of the enemy's officer groups at random. */
extern u8 g_00693970[];                  /* the game state */

u8 **func_0036E680(u32 s)
{
    u32 list[16], n = func_0033F430(func_0035D5A0(s), 1, list, 0x10);

    if (n == 0)
        return 0;
    return (u8 **)(g_00693970 + list[n != 0 ? RANDOM() % n : 0] * 0x68 + 0xE3E8);
}

/* The voice queue's set-up and frame, the battle set-up's officer choices and counts (parts of
 * 0x003698F0-0x0036BD04). */

extern u32 g_007B95E4[], g_007B95E8[], g_007B95F8[];   /* not small data in the original */

void func_003697F0(void);
int func_002F7D90(int a, int (*fn)(), int b, int c, int d, int e);
int func_0032D9C0(void);
static int func_00369C50(void);
int func_0036AA60(void);

#pragma push
#pragma opt_unroll_loops on
/* 0x003698F0, 0x98 bytes, matching. Clears the voice queue. */
void func_003698F0(void)
{
    int k;

    for (k = 0; k < 0x10; k++) {
        g_007B9560[k][0] = -1;
        g_007B9560[k][1] = 0;
    }
    g_0045D7A0 = 0;
    g_0045D7AC = 0;
    g_0045D7A8 = 0;
    g_0045D7A4 = 0;
    g_0045D79C = 0;
    func_00102960(1);
    func_003697F0();
}
#pragma pop

/* 0x00369990, 0xB8 bytes, matching. Drops queued voice `k`. */
void func_00369990(int k)
{
    int *q = g_007B9560[k];

    func_00102960(1);
    if (func_00369570() != 0 && g_0045D7A4 == k) {
        func_0023AA40();
        return;
    }
    if (func_00369560() == 0 && g_0045D7A8 == k) {
        func_003697C0();
        func_00369820();
    } else {
        q[0] = -1;
        if (g_0045D7A8 == k)
            func_00369820();
    }
}

/* 0x00369AB0, 0xFC bytes, matching. The queue's frame: the voice started (-1: none). */
int func_00369AB0(void)
{
    int *e, r;
    int n;

    func_00369620();
    if (!(g_0045D7A8 < g_0045D7AC))
        return -1;
    e = g_007B9560[g_0045D7A8];
    if (func_00369560() != 0) {
        func_00369750(e[0]);
        g_0045D79C = 0;
    }
    r = -1;
    if (func_00369570() == 0 && g_0045D7A0 != 0) {
        if (e[1] > 0) {
            e[1]--;
            return -1;
        }
        if (func_003696D0(e[0]) != 0) {
            r = g_0045D7A8;
            g_0045D7A4 = g_0045D7A8;
            func_00369820();
        } else {
            n = g_0045D79C;
            if (n >= 0x96) {
                func_003697C0();
                r = g_0045D7A8;
                func_00369820();
            } else {
                g_0045D79C = n + 1;
            }
        }
    }
    return r;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00369BB0, 0x80 bytes, matching. Starts a battle set-up of kind `a` for force `b`. */
void func_00369BB0(u32 a, u32 b)
{
    int k;

    (*g_007B95E0) = a;
    g_007B95E4[0] = b;
    g_007B95EC[0] = 0;
    g_007B95E8[0] = 0;
    (*g_007B95F0) = 0;
    (*g_007B95F4) = 0;
    g_007B95F8[0] = 0;
    for (k = 0; k < 8; k++)
        g_007B95FC[k] = -1;
}
#pragma pop

/* 0x0036A5B0, 0x108 bytes, matching. The force's officers able to join (kind `b`), not yet chosen. */
int func_0036A5B0(int a, int b, int *out)
{
    int f = func_00327D50();
    int i;
    int j;
    int v;
    int n = 0;
    int *sel = g_007B95FC;
    int *l = (int *)func_002F7B10();
    int c = func_00323CD0(a, f, g_007B95E4[0], l);

    for (i = 0; i < c; i++, l++) {
        v = *l;
        for (j = 0; j < 8; j++) {
            if (v == sel[j])
                break;
        }
        if (j == 8 && b == func_002F3E30(v))
            out[n++] = v;
    }
    return n;
}

/* 0x0036A6C0, 0xD8 bytes, matching. The force's officers not yet chosen. */
int func_0036A6C0(int a, int *out)
{
    int f = func_00327D50();
    int n = 0;
    int *sel = g_007B95FC;
    int i;
    int j;
    int *l = (int *)func_002F7B10();
    int c = func_002F7D90(0, func_002F82A0, f, -1, 1, 0);

    for (i = 0; i < c; i++, l++) {
        for (j = 0; j < 8; j++) {
            if (*l == sel[j])
                break;
        }
        if (j == 8)
            out[n++] = *l;
    }
    return n;
}

/* 0x0036A7A0, 0xD0 bytes, matching. The battle's cost (ten times the levels / 100). */
void func_0036A7A0(void)
{
    int k;

    (*g_007B95F0) = 0;
    if ((*g_007B95E0) != 0)
        return;
    for (k = 0; k < 8; k++) {
        int o = *(int *)((u8 *)g_007B95E0 + 0x1C + k * 4);

        if (officer_ok(o))
            (*g_007B95F0) += func_002F3770(o) / 100;
    }
    (*g_007B95F0) *= 10;
}

/* 0x0036A870, 0x138 bytes, matching. The officer list's answer (1 chosen, 0 cancelled). */
int func_0036A870(void)
{
    u32 v = func_0032D9C0();

    if (v == 1) {
        ((int *)((u8 *)g_007B95E0 + 0x1C))[g_007B95E8[0]] = func_0032E760();
        *(int *)((u8 *)g_007B95E0 + 0xC) = 0;
        if (func_00369C50() == 0)
            func_003A99B0(g_007B95E4[0], 1);
        func_0036A7A0();
    } else if (v == 0) {
        g_007B95EC[0] = 0;
        if (func_00369C50() == 0)
            func_003A99B0(g_007B95E4[0], 1);
    }
    if (v < 2) {
        if ((int)(*g_007B95E0) >= 0 && (int)(*g_007B95E0) <= 3) {
            func_00376100(func_003760C0(), func_003760E0(), 0x159);
        } else {
            if (func_00369C50() != 0)
                func_00376100(func_003760C0(), func_003760E0(), 0x159);
        }
    }
    return 2;
}

/* 0x0036B120, 0x50 bytes, matching. */
int func_0036B120(void)
{
    int r;                      /* undefined in the other states, as in the original */

    switch (g_007B95EC[0]) {
    case 1:
        r = func_0036A870();
        break;
    case 0:
        r = func_0036AA60();
        break;
    }
    return r;
}

/* A 0/1 value the original computes with branches (a plain `c ? 1 : 0` becomes sltiu). */
#ifdef SW2E_PC
#define FLAG01(c) ((c) ? 1 : 0)
#else
#define FLAG01(c) ((int)((c) ? (void *)1 : (void *)0))
#endif

/* 0x0036B580, 0x140 bytes, matching. Side `s`'s count over its slots (and the other side's leader). */
u32 func_0036B580(int s)
{
    u32 c = 0;
    int i, j, o;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 9; j++) {
            if (func_00362160(s, i) != 0x252 && func_0036B940(s, i) == 0)
                c = (c + func_0036B4D0(s, i, j)) & 0xFF;
        }
    }
    o = func_0036B8C0(FLAG01(s == 0));
    if (o < 8 && func_0036B940(FLAG01(s == 0), o) != 0) {
        for (j = 0; j < 9; j++)
            c = (c + func_0036B4D0(FLAG01(s == 0), o, j)) & 0xFF;
    }
    return c;
}

/* 0x0036B720, 0x100 bytes, matching. */
u32 func_0036B720(int s)
{
    u32 c = 0;
    int i, o;

    for (i = 0; i < 8; i++) {
        if (func_00362160(s, i) != 0x252 && func_0036B940(s, i) == 0)
            c = (c + func_0036B6C0(s, i)) & 0xFF;
    }
    o = func_0036B8C0(FLAG01(s == 0));
    if (o < 8) {
        int k = FLAG01(s == 0);
        u32 u = o;

        if (func_0036B940(k, u) != 0)
            c = (c + func_0036B6C0(FLAG01(s == 0), u)) & 0xFF;
    }
    return c;
}

/* 0x0036BA80, 0xF4 bytes, matching. The officers fighting for side `s` (its own and the other side's
 * turncoats); their count. */
int func_0036BA80(int *out, u32 s)
{
    u32 a, k;
    int n = 0;

    for (a = 0; a < 2; a++) {
        for (k = 0; k < 8; k++) {
            if (func_0036B880(a, k) == 0)
                continue;
            if (a == s) {
                if (func_0036B940(a, k) == 0)
                    out[n++] = func_003620E0(a, k);
            } else if (func_0036B940(a, k) != 0) {
                out[n++] = func_003620E0(a, k);
            }
        }
    }
    return n;
}

/* 0x0036BC40, 0xC4 bytes, matching. The battle's flags. */
void func_0036BC40(void)
{
    u32 v = (*g_007B9620);

    if (func_0036BB80(*(int *)(g_00669D60 + 0x210)) == 0)
        v |= 1;
    if (*(int *)(g_00669D60 + 0xA0) != 0 && *(u32 *)(((u8 *)func_0035DD10(0)) + 0x54) > 1000)
        v |= 2;
    if (*(int *)(g_00669D60 + 0xE8) != 0 && *(u32 *)(((u8 *)func_0035DD10(1)) + 0x54) > 1000)
        v |= 4;
    if (func_00362B60(0) != 0 && *(int *)(g_00669D60 + 0x58) == 1)
        v |= 0x10;
    (*g_007B9620) = v;
}

void func_0036C9A0(void);
void func_0036C530(void);

#pragma push
#pragma opt_unroll_loops on
/* 0x0036D000, 0x12C bytes, matching. Prepares the battle's set-up data. */
void func_0036D000(void)
{
    int k;

    if (func_0032E7B0() != 0)
        return;
    if (*(int *)(g_00669D60 + 0x210) == 7)
        return;
    func_0036BC40();
    func_0036BD10();
    func_0036C200();
    if (*(int *)(g_00669D60 + 0x58) == 0) {
        for (k = 0; k < 8; k++) {
            g_007B97E8[k] = 0;
            g_007B9808[k] = 0;
        }
        if ((u32)func_00362570() < 6 || (u32)func_00362570() > 0x12) {
            func_0036C9A0();
            func_0036C530();
        }
    }
    func_0036CE50();
    func_0036CEF0();
    func_0036CFC0();
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x0036D180, 0xA4 bytes, matching. An unlock record for officer `o` (0x7F: none yet). */
void func_0036D180(int o, u8 *p)
{
    int k;

    p[0] = o;
    p[1] = 0;
    for (k = 2; k < 10; k++) {
        p[k] = 10;
        p[k + 8] = 0;
    }
    p[0x12] = func_002F5840(func_002F57F0(o));
    p[0x13] = 0;
    if (func_002F57F0((u8)o) != 0)
        p[0] = 0x7F;
}
#pragma pop

/* 0x0036D850, 0x118 bytes, matching. Whether the pair (`a`, `b`) is one of the special duels. */
int func_0036D850(int a, int b)
{
    if (func_0036D970(a, b, 2, 10) != 0)
        return 1;
    if (func_0036D970(a, b, 0xD, 0x17) != 0)
        return 1;
    if (func_00328270() == 1 && func_0036D970(a, b, 5, 0x12) != 0)
        return 1;
    if (func_00328270() == 3 && func_0036D970(a, b, 5, 0x1B) != 0)
        return 1;
    if (func_003282C0() == 1 && func_0036D970(a, b, 0xF, 0x80) != 0)
        return 1;
    return 0;
}

/* The officer choice screen. */
typedef struct { int x, y; } CsPos;
extern const CsPos g_004483C0[8];           /* its officer rows (part of the table below) */
extern const CsPos g_004483A0[13];          /* its positions */
extern u8 g_0043C5A8[], g_0043C5F0[], g_0043C6DC[], g_0043C840[];
#define CS_AT(k) (*(int *)((u8 *)g_007B95E8 + (k)))
typedef struct { u8 pad[0x1C]; int officer[8]; } CsList;
#define CS_OFFICER(i) (((CsList *)g_007B95E0)->officer[i])

static inline int cs_officer_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

/* 0x00369FE0, 0x574 bytes, matching. Draws the officer choice screen (state 0x007B95E8: +0 cursor, +8,
 * +0xC, +0x10 timer, +0x14 the eight officers; positions 0x004483A0): the two tabs (the second
 * one lit when 0x00369C50), the officer rows (all eight unless 0x00369C30), the OK row, the
 * pages, the blinking mark, and the help line for the row under the cursor. */
void func_00369FE0(void)
{
    int i;
    int v;
    int flag;
    int k;
    int r;

    if (func_00369C30() == 0) {
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[0].x + 8, g_004483A0[0].y + 0x67, 0, 0x78, 0x18, 0, 0, 0x78,
                      0x18, 0x80, 1, 0);
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[1].x + 8, g_004483A0[1].y + 0x67, 0, 0x78, 0x18, 0, 0x18,
                      0x78, 0x18, 0x80, 1, 0);
    } else if (func_00369C50() != 0) {
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[0].x + 8, g_004483A0[0].y + 0x67, 0, 0x78, 0x18, 0, 0, 0x78,
                      0x18, 0x80, 1, 0);
    } else {
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[0].x + 8, g_004483A0[0].y + 0x67, 0, 0x78, 0x18, 0, 0x18,
                      0x78, 0x18, 0x80, 1, 0);
    }
    if (func_00369C30() == 0) {
        for (i = 0; i < 8; i++) {
            v = CS_OFFICER(i);
            if (i <= 2 || i == 6)
                flag = 0;
            else
                flag = 1;
            DRAW_ROW((int)PS2_ADDR(func_0030D7D0()), g_004483C0[i].x + 8,
                     g_004483C0[i].y + 0x67, 0, 1, flag, v, CS_AT(0) == i, i == 0);
        }
    } else {
        v = CS_OFFICER(0);
        DRAW_ROW((int)PS2_ADDR(func_0030D7D0()), g_004483A0[4].x + 8, g_004483A0[4].y + 0x67, 0, 1, 0, v,
                 CS_AT(0) == 0, 1);
    }
    if (CS_AT(0) == 8)
        func_002C6040(g_004483A0[12].x - 0x3C, g_004483A0[12].y + 99, 0x100, 0x20, 1, 0x80);
    func_00369D30(0, g_004483A0[4].x + 0xB4, g_004483A0[4].y + 100, 1);
    if (g_007B95F4[0] != 0)
        func_00369D30(1, g_004483A0[5].x + 0xB4, g_004483A0[5].y + 100, 1);
    func_003AEF30(CS_AT(8));
    if (func_00369D00() != 0 && g_007B95F4[0] == 0) {
        k = CS_AT(0x10) % 0x32;
        if (k > 0x19)
            k = 0x32 - k;
        func_001ABE40(func_0030D7D0(), 0x12D, 0xC0, 0x78, 0, 0x80, 0x18, (k << 7) / 0x19, 1, 0);
    }
    r = func_00369C90();
    func_003B4740(g_004483A0[12].x + 8, g_004483A0[12].y + 0x67, 0, 1, CS_AT(0) == 8, !r);
    if (func_00369C50() != 0) {
        if (CS_AT(0) != 8 && cs_officer_ok(((int *)((u8 *)g_007B95E0 + 0x1C))[CS_AT(0)]))
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C840), 0x80, 2);
        else
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C5F0), 0x80, 2);
    } else {
        if (CS_AT(0) != 8 && cs_officer_ok(((int *)((u8 *)g_007B95E0 + 0x1C))[CS_AT(0)]))
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C6DC), 0x80, 2);
        else
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C5A8), 0x80, 2);
    }
    CS_AT(0x10) = CS_AT(0x10) + 1;
}

/* 0x0036AA60, 0x6B8 bytes, matching. The line-up screen's input. Entries 0-7 are the officer slots
 * (0x007B95FC), entry 8 starts the battle. Cross on entry 8 starts it when 0x00369C90 allows
 * (returns 1); cross on a slot opens the officer list (0x0036A5B0 for a normal battle, 0x0036A6C0
 * for an event one; refused with message 0x79); square empties a slot; triangle leaves (not in an
 * event battle, returns 0); up / down move by the tables at 0x00448410 / 0x00448422 (the second
 * when 0x00369C30 says the battle has more than two forces), entry 0 / 8 wrapping only on a fresh
 * press; pad 2's start sets the second player (0x007B95F4) when 0x00369D00 allows. 2 while it
 * goes on. */
extern u8 g_00448410[], g_00448411[], g_00448422[], g_00448423[];
extern u8 g_00500764[], g_00500765[], g_005007EC[], g_005007ED[];
extern u16 g_0050074C[], g_0050074E[], g_005007D4[];
#define LINEUP_READY(a, b) (((a)[0] & 1) ? ((b)[0] & 1) == 1 : 0)
#define LINEUP_SOUND(k) func_0023AD10(k, 0, 0x2CDC, 0x2CDC, 0x1000)
#define LINEUP_MOVE(t) \
    { LINEUP_SOUND(0); g_007B95E8[0] = (t)[g_007B95E8[0] * 2]; }
int func_0036AA60(void)
{
    u8 *s = (u8 *)func_002FC2C0();
    int k = 2;
    int pressed = (u16)(LINEUP_READY(g_00500764, g_00500765) ? g_0050074C[0] : 0);
    int held = (u16)(LINEUP_READY(g_00500764, g_00500765) ? g_0050074E[0] : 0);
    int pressed2 = (u16)(LINEUP_READY(g_005007EC, g_005007ED) ? g_005007D4[0] : 0);
    int r;

    if (pressed & 0x40) {
        int e = g_007B95E8[0];

        if (e == 8) {
            if (func_00369C90() != 0) {
                LINEUP_SOUND(1);
                func_0036A9B0();
                func_0036AA20();
                return 1;
            }
            LINEUP_SOUND(4);
            return 2;
        }
        if ((e >= 3 && e <= 5) || e == 7)
            k = 1;
        if (func_00369C50() != 0)
            r = func_0036A6C0((*g_007B95E0), (int *)(s + 0xC));
        else
            r = func_0036A5B0((*g_007B95E0), k, (int *)(s + 0xC));
        if (r != 0) {
            if ((int)(*g_007B95E0) >= 0 && (int)(*g_007B95E0) <= 3) {
                func_00376100(func_003760C0(), func_003760E0(), 0x15A);
            } else {
                if (func_00369C50() != 0)
                    func_00376100(func_003760C0(), func_003760E0(), 0x15A);
            }
            func_0032D300(0xD, PS2_ADDR(s + 0xC), r);
            g_007B95EC[0] = 1;
            LINEUP_SOUND(1);
        } else {
            LINEUP_SOUND(4);
            func_0030E390(0xD, 0x79, -1, -1, 0, 0);
        }
        return 2;
    }
    if (pressed & 0x80) {
        if (g_007B95E8[0] != 8) {
            int *o = &g_007B95FC[g_007B95E8[0]];

            if (officer_ok(*o)) {
                *o = -1;
                func_0036A7A0();
                if ((*g_007B95F4) != 0)
                    (*g_007B95F4) = 0;
                LINEUP_SOUND(1);
            }
        }
    } else if (pressed & 0x10) {
        if (func_00369C50() == 0) {
            LINEUP_SOUND(2);
            func_0036AA20();
            return 0;
        }
    } else if (held & 0x1000) {
        if (func_00369C30() != 0) {
            if (g_007B95E8[0] == 0) {
                if (pressed & 0x1000)
                    LINEUP_MOVE(g_00448422)
            } else {
                LINEUP_MOVE(g_00448422)
            }
        } else {
            if (g_007B95E8[0] == 0) {
                if (pressed & 0x1000)
                    LINEUP_MOVE(g_00448410)
            } else {
                LINEUP_MOVE(g_00448410)
            }
        }
    } else if (held & 0x4000) {
        if (func_00369C30() != 0) {
            if (g_007B95E8[0] == 8) {
                if (pressed & 0x4000)
                    LINEUP_MOVE(g_00448423)
            } else {
                LINEUP_MOVE(g_00448423)
            }
        } else {
            if (g_007B95E8[0] == 8) {
                if (pressed & 0x4000)
                    LINEUP_MOVE(g_00448411)
            } else {
                LINEUP_MOVE(g_00448411)
            }
        }
    }
    if ((pressed2 & 0x800) != 0 && func_00369D00() != 0 && (*g_007B95F4) == 0) {
        LINEUP_SOUND(1);
        (*g_007B95F4) = 1;
    }
    return 2;
}
