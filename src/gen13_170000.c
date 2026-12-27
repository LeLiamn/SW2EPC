/*
 * gen13_170000.c - small functions between 0x00173000 and 0x00180000, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 25 % of the original (calls and return values checked against the machine code). Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00115430   /* the original callers here see it this way */
int func_00115430(void);
#define SW2E_OWN_PROTO_func_00115450   /* the original callers here see it this way */
void func_00115450(int, int);
#define SW2E_OWN_PROTO_func_001153F0   /* the original callers here see it this way */
void func_001153F0(int);
#define func_00114DB0 func_00114DB0_hdr   /* the original caller here (0x0017D8E0) takes a plain int */
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_00114DB0
int func_00114DB0(void);
#endif

#define true 1
#define false 0

extern u8 g_00424D20[];
extern u8 g_00424D90[];
extern u8 g_00424DD0[];
extern u8 g_0050074C[0x1A];
extern u8 g_005B4A1C[0x4];
extern int g_0045D2CC;   /* (small data) */
extern int g_0045D2D0;   /* (small data) */
extern int g_0045D2D4;   /* (small data) */
extern int g_0045D2D8;   /* (small data) */


/* 0x00178AC0, 0x1F4 bytes. */
void func_00178AC0(u8 *param_1)
{
#ifdef SW2E_PC
    static int zb_10[4];        /* its address stays in the unit (+0xD0), see func_00178CC0 */
#else
    int zb_10[4];
#endif
    int bVar2;
    float fVar4;
    float fVar5;
    int iVar3;
    u32 uVar1;

    fVar5 = *(float *)(param_1 + 0xE0);
    (*(u32 *)((u8 *)zb_10 + 0)) = *(u32 *)(param_1 + 0x90);
    (*(u32 *)((u8 *)zb_10 + 0x8)) = *(u32 *)(param_1 + 0x98);
    (*(u32 *)((u8 *)zb_10 + 0xc)) = *(u32 *)(param_1 + 0x9C);
    (*(float *)((u8 *)zb_10 + 4)) = *(float *)(param_1 + 0x44) - *(float *)PS2_PTR((*(int *)(param_1 + 0x114) + 0x80));
    *(ps2ptr *)(param_1 + 0xD0) = PS2_ADDR(((void *)((u8 *)zb_10 + 0)));
    func_001F2BF0(param_1 + 0xD0);
    fVar4 = *(float *)(param_1 + 0xE0);
    if ((*(u8 *)(param_1 + 0x14E) < 2) && (400.0f < fVar4 - fVar5)) {
        iVar3 = (u32)*(u8 *)(param_1 + 0x14E) * 0xF0;
        *(u8 *)(g_005B4A1C + iVar3) = *(u8 *)(g_005B4A1C + iVar3) & 0xFD | 2;
    }
    if (-1 < (long long)*(char *)(param_1 + 0x19E) << 0x39) {
        if ((long long)*(char *)(param_1 + 0x27C) << 0x3E < 0) {
            if (fVar4 < *(float *)(param_1 + 0x44)) {
                *(float *)(param_1 + 0x44) = fVar4;
            }
        }
        else {
            *(u16 *)(param_1 + 0x278) = 0xFFFF;
            uVar1 = *(u32 *)PS2_PTR((*(int *)(param_1 + 0x210) + 0x18));
            if ((uVar1 & 0x40000020) == 0) {
                if (*(int *)(param_1 + 0x288) == 0) {
                    if (*(float *)(param_1 + 0xE0) - *(float *)(param_1 + 0x44) < 50.0f) {
                        bVar2 = false;
                    }
                    else if ((uVar1 & 0x440) == 0) {
                        if ((*(int *)(param_1 + 0x11C) == 0) ||
                              (1 < *(u32 *)PS2_PTR((*(int *)(param_1 + 0x11C) + 0x204)))) {
                            if (*(int *)(param_1 + 0x118) == 0x3C) {
                                *(u16 *)(param_1 + 0x278) = 0x11;
                            }
                            else {
                                *(u16 *)(param_1 + 0x278) = 0xD;
                            }
                            bVar2 = true;
                        }
                        else {
                            bVar2 = false;
                        }
                    }
                    else {
                        if ((uVar1 & 0x1000000) == 0) {
                            *(u16 *)(param_1 + 0x278) = 0x32;
                        }
                        else {
                            *(u16 *)(param_1 + 0x278) = 0x33;
                        }
                        bVar2 = true;
                    }
                }
                else {
                    bVar2 = true;
                }
            }
            else {
                bVar2 = false;
            }
            if (!bVar2) {
                *(float *)(param_1 + 0x44) = fVar4;
            }
        }
    }
}

/* 0x0017D7B0, 0xA4 bytes, matching. */
int func_0017D7B0(void)
{
    int uVar1;

    if (g_0045D2CC != 0) {
        uVar1 = (unsigned short)(((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
            ? *(u16 *)g_0050074C : 0);
        if ((uVar1 & 0x800) != 0) {
            func_0023AD10(5, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00114E30();
            return 1;
        }
    }
    return 0;
}

/* 0x0017D860, 0x3C bytes, matching. */
int func_0017D860(int param_1)
{
    u8 * pbVar2;
    u32 uVar1;

    uVar1 = 0;
    pbVar2 = g_00424D90;
    do {
        if (*pbVar2 == param_1) {
            return uVar1;
        }
        uVar1 = uVar1 + 1;
        pbVar2 = pbVar2 + 1;
    } while (uVar1 < 0x15);
    return 0x4F;
}

/* ---- playing a movie from the game (0x0017D590-0x0017DDC0) ---- */

extern int g_0045D2CC;                   /* (small data) the movie can be skipped (at once for 0x49, 0x4A, 0x4D; after a second) */
extern volatile int g_0045D1AC;          /* (small data) 1: flip at vblank (system.c) */
extern int g_0045D1C8;                   /* (small data) the display mode */
extern int g_0045D2E0;                   /* (small data) the game's frame buffer index, kept */
extern ps2ptr g_0045D2DC;                /* (small data) u32 *: the movie's packet cursor */
extern u32 g_0056CCB8[4];                /* the text state's style */
extern ps2ptr g_0056CCA0[4];             /* the text state's glyph drawer (a code address) */
extern u32 g_0050046C[4];                /* the movies' container: its first sector */
extern u32 g_00500484[4], g_00500488[4]; /* its header and its index (offset, size per entry) */
#define SP_FRAME (*(int *)PS2_PTR(0x70000150))
#define SP_CURSOR (*(u32 *)PS2_PTR(0x70000158))          /* u32 *: the packet cursor */
int func_00116E20(u8 *data, int entry, int *entries, int timed, int (*stop)(void),
                  void (*on_frame)(int frame), int no_audio);
int func_001265F0(int a, int b);

/* One GS quadword (packet writes go through put_qword, which the original inlines). */
typedef struct {
    u64 lo, hi;
} Qword;

static inline Qword *put_qword(Qword *q, u64 lo, u64 hi)
{
    q->lo = lo;
    q->hi = hi;
    return q + 1;
}

/* 0x0017D590, 0xCC bytes, matching. The movie's packet header: a DMA "cnt" tag of 7 quadwords, then six A+D
 * writes (TEXFLUSH, TEXA, TEX1, CLAMP?, ALPHA 0x44, TEST 0x4000D). The cursor after it. */
u32 *func_0017D590(u32 *p)
{
    Qword *q;

    p[0] = 0x10000007;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000007;
    q = (Qword *)p + 1;
    q = put_qword(q, 0x1000000000008006ULL, 0xE);
    q = put_qword(q, 0, 0x3F);
    q = put_qword(q, 0x8000008001ULL, 0x3B);
    q = put_qword(q, 0x60, 0x14);
    q = put_qword(q, 0, 8);
    q = put_qword(q, 0x8000000044ULL, 0x42);
    q = put_qword(q, 0x4000D, 0x47);
    return (u32 *)q;
}

/* 0x0017D660, 0x5C bytes, matching. A DMA "cnt" tag of 2 quadwords: one A+D write (0x80 to TEXFLUSH?
 * register 0x3B). The cursor after it. */

u32 *func_0017D660(u32 *p)
{
    Qword *q;

    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000002;
    q = (Qword *)p + 1;
    q = put_qword(q, 0x1000000000008001ULL, 0xE);
    q = put_qword(q, 0x80, 0x3B);
    return (u32 *)q;
}

extern ps2ptr g_0045D1E4;                /* (small data) the VIF1 DMA channel */
extern u32 g_00560810[];                 /* the packet buffer's use (gs_packet.c) */
void func_0011B380(u8 *chan, void *data);  /* sceDmaSend */
void func_00128060(int a);               /* FlushCache */

/* The DMA channel control word (bit 6 = TTE), written as a bitfield by the original. */
typedef struct {
    u64 f0 : 6, f6 : 1, f7 : 57;
} DmaChcrBits;

/* 0x0017D6C0, 0xF0 bytes, matching. The movie's frame callback (frames from 1): the movie can be skipped
 * after one second; the subtitles for the frame (at 30 per second) are drawn into the packet, which
 * is closed with an "end" tag and sent on VIF1; the next packet is opened in the other buffer. */
void func_0017D6C0(int frame)
{
    u32 *p;

    if ((u32)frame > 0x19)
        g_0045D2CC = 1;
    func_001E9850((int)((u32)(frame * 6) / 5));
    p = func_0017D660((u32 *)PS2_PTR(g_0045D2DC));
    p[0] = 0x70000000;
    p[1] = 0;
    g_0045D2DC = PS2_ADDR(p + 2);
    *(u32 *)PS2_PTR(g_0045D2DC) = 0;
    g_0045D2DC = PS2_ADDR((u32 *)PS2_PTR(g_0045D2DC) + 1);
    *(u32 *)PS2_PTR(g_0045D2DC) = 0;
    g_0045D2DC = PS2_ADDR((u32 *)PS2_PTR(g_0045D2DC) + 1);
    func_00128060(0);
    func_001265F0(0, 0);
    ((DmaChcrBits *)PS2_PTR(g_0045D1E4))->f6 = 1;
    func_0011B380((u8 *)PS2_PTR(g_0045D1E4), func_001014E0(g_0045D2E0));
    g_00560810[0] = 0;
    g_0045D2E0 ^= 1;
    p = func_001014E0(g_0045D2E0);
    g_0045D2DC = PS2_ADDR(p);
    g_0045D2DC = PS2_ADDR(func_0017D590(p));
}

/* 0x0017D8A0, 0x3C bytes, matching. Whether movie `k` has an entry (0-0x4E). */
int func_0017D8A0(int k)
{
    k = func_0017D860(k);

    if (k >= 0 && k < 0x4F)
        return 1;
    return 0;
}

/* 0x0017DF10, 0x1C bytes, matching. */
void func_0017DF10(void)
{
    func_0017DEA0(0xF);
}

/* 0x0017DD60, 0x20 bytes, matching. Whether the music stream is still busy. */
int func_0017DD60(void)
{
    return func_00115430() != 0;
}

/* 0x0017DD80, 0x20 bytes, matching. Whether the sound streams are still busy. */
int func_0017DD80(void)
{
    return func_001154C0(0) != 0;
}

/* 0x0017DDA0, 0x34 bytes, matching. Whether a sound stream is still busy. */
int func_0017DDA0(void)
{
    return func_0017DD80() != 0 || func_0017DD60() != 0;
}

/* 0x0017D8E0, 0x2D4 bytes, matching. Plays movie `k` (0x47-0x4E) of LINKDATA.CNS: the game's display and
 * streams are stopped, the movie is played with its own text drawer (subtitles) and per-frame
 * callback, then the game's display comes back. 0x48 cannot be skipped (no stop test); the
 * others but 0x4A test the pads. Non-zero when it was played to the end (or may be counted so). */
int func_0017D8E0(int k)
{
    int entry[2];
    void (*frame)(int);
    int (*stop)(void);
    int timed;
    int done = 0;
    int style;

    if (func_0017D8A0(k) == 0)
        return 0;
    func_0017DF10();
    if (k == 0x49 || k == 0x4A || k == 0x4A /* (tested twice in the original) */ || k == 0x4D)
        g_0045D2CC = 1;
    else
        g_0045D2CC = 0;
    func_003A5290(k);
    func_001014D0(0);
    g_0045D1AC = 0;
    func_00101470(0);
    func_001020E0();
    func_001020E0();
    func_001061C0();
    g_0045D2E0 = SP_FRAME;
    g_0045D2DC = PS2_ADDR(func_001014E0(g_0045D2E0));
    g_0045D2DC = PS2_ADDR(func_0017D590((u32 *)PS2_PTR(g_0045D2DC)));
    g_0056CCA0[0] = PS2_CODE(func_0017CCE0);
    style = g_0056CCB8[0];
    g_0056CCB8[0] = 5;
    func_001E96F0(k);
    func_00143FB0();
    while (func_0017DDA0() != 0)
        func_00106880();
    func_00116FB0();
    frame = func_0017D6C0;
    if (k == 0x48)
        stop = 0;
    else
        stop = func_0017D7B0;
    switch (k) {
    case 0x48:
    case 0x4A:
        timed = 0;
        done = 1;
        break;
    case 0x47:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
        done = 1;
        /* fall through */
    default:
        timed = func_00114DB0() == 3;
        break;
    }
    k = func_0017D860(k);                /* (from here on: its entry) */
    entry[0] = g_00500484[0] != 0 ? ((int *)PS2_PTR(g_00500488[0]))[k * 2] : 0;
    entry[1] = func_00102680(2, k);
    done = func_00116E20((u8 *)PS2_PTR(g_0050046C[0]), 0, entry, timed, stop, frame, done);
    func_001265F0(0, 0);
    g_0056CCB8[0] = style;
    SP_FRAME = g_0045D2E0;
    SP_CURSOR = PS2_ADDR(func_001014E0(SP_FRAME));
    SP_CURSOR = PS2_ADDR(func_0017D590((u32 *)PS2_PTR(SP_CURSOR)));
    func_001061C0();
    func_00101470(g_0045D1C8);
    func_001020E0();
    func_001020E0();
    func_001E97D0();
    func_00143F50();
    func_001020E0();
    func_001038D0();
    g_0045D1AC = 1;
    func_001014D0(1);
    return done;
}

extern u32 g_00500464[], g_00500474[], g_00500478[];   /* the music container: first sector, header, index */

/* 0x0017DD50, 0x8 bytes, matching. The playing music's mode (1: once). */
static u8 func_0017DD50(void)
{
    return *(u8 *)&g_0045D2D4;
}

/* 0x0017DE60, 0xC bytes, matching. Asks for music `k` in mode `m` once the current one is over. */
static void func_0017DE60(int k, int m)
{
    *(u8 *)&g_0045D2D0 = (u8)k;
    *(u8 *)&g_0045D2D4 = (u8)m;
}

/* 0x0017DF30, 0xD4 bytes, matching. Plays music `k` of LINKDATA.ANS (mode `m`, 1: once, else looped), or
 * asks for it when a stream is still busy (unless it is the same music in the same mode). */
void func_0017DF30(int k, int m)
{
    if (func_0017DDA0() != 0) {
        if (k != func_0017E0A0())
            func_0017DE60(k, m);
        else if (func_0017DD50() != (u8)m)
            func_0017DE60(k, m);
    } else {
        u32 h = g_00500464[0];
        int loop = -((m & 0xFF) == 1);
        u32 offset = g_00500474[0] != 0 ? ((u32 *)PS2_PTR(g_00500478[0]))[k * 2] : 0;

        func_00115320(h, offset, loop);
        *(u8 *)&g_0045D2D8 = (u8)k;
        *(u8 *)&g_0045D2D4 = (u8)m;
    }
}

/* 0x0017DCF0, 0x54 bytes, matching. */
int func_0017DCF0(int param_1)
{
    int lVar2;
    int uVar1;

    if ((param_1 < 0) || (lVar2 = func_0017DCE0(), lVar2 <= param_1)) {
        uVar1 = 0;
    }
    else {
        uVar1 = g_00424DD0[(int)param_1];
    }
    return uVar1;
}

/* 0x0017DDE0, 0x68 bytes, matching. */
void func_0017DDE0(void)
{
    if (*(u8 *)&g_0045D2D0 != 'i') {
        if (func_0017DDA0() == 0) {
            func_0017DF30(*(u8 *)&g_0045D2D0, *(u8 *)&g_0045D2D4);
            *(u8 *)&g_0045D2D4 = 0;
            *(u8 *)&g_0045D2D0 = 'i';
        }
        else if (func_0017DD60() == 0) {
            func_0017DF10();
        }
    }
}

/* 0x0017DE70, 0x28 bytes, matching. */
void func_0017DE70(int param_1)
{
    func_0017DE60(param_1, *(u8 *)(g_00424D20 + param_1));
}

/* 0x0017DEA0, 0x70 bytes, matching. */
int func_0017DEA0(int param_1)
{
    int cVar2 = *(u8 *)&g_0045D2D8;

    if (func_0017DD80() == 0 || func_0017DD60() != 0) {
        if (cVar2 != 'i')
            cVar2 = 'i';
    }
    else {
        func_001153F0(param_1);
    }
    *(u8 *)&g_0045D2D8 = 0x69;
    return cVar2;
}

/* 0x0017E010, 0x28 bytes, matching. */
void func_0017E010(int param_1)
{
    func_0017DF30(param_1, *(u8 *)(g_00424D20 + param_1));
}

/* 0x0017E0A0, 0x8 bytes, matching. The music playing (its cue, 0x0045D2D8). */
u32 func_0017E0A0(void)
{
    return *(u8 *)&g_0045D2D8;
}

/* 0x0017E0C0, 0x48 bytes, matching. Sets the music volume from a settings value 0-15 (0x1F72 at 15), over
 * `frames` frames. */
void func_0017E0C0(u8 volume, int frames)
{
    func_00115450(volume * 0x1F72 / 15, frames);
}

/* 0x0017E130, 0x10 bytes, matching. No music is asked for any more (both bytes 'i'). */
void func_0017E130(void)
{
    *(u8 *)&g_0045D2D8 = 0x69;
    *(u8 *)&g_0045D2D0 = 0x69;
}

/* 0x0017E140, 0x58 bytes, matching. */
void func_0017E140(u32 *param_1)
{
    u32 * puVar2;
    int iVar1;

    param_1[1] = 0;
    iVar1 = 0;
    *param_1 = 0;
    puVar2 = param_1 + 4;
    do {
        puVar2[6] = 0;
        iVar1 = iVar1 + 1;
        puVar2[8] = 0;
        puVar2[9] = 0;
        puVar2[10] = 0;
        puVar2[0xB] = 0;
        puVar2 = puVar2 + 0xC;
    } while (iVar1 < 0xA0);
    param_1[0x784] = 0;
    param_1[0x785] = 0;
    param_1[0x786] = 0;
    param_1[0x787] = 0;
    param_1[0x788] = 0;
    param_1[0x789] = 0;
    param_1[0x78A] = 0;
    param_1[0x78B] = 0;
}

/* 0x0017DE50, 0x10 bytes, matching. Resets the two bytes (0x69, 0). */
void func_0017DE50(void)
{
    *(u8 *)&g_0045D2D4 = 0;
    *(u8 *)&g_0045D2D0 = 0x69;
}
