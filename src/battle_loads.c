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

/* 0x0022DEC0, 0x154 bytes. Loads slot `k`'s file: slot 1 entry 0x8F9 in modes 5 / 6 of
 * g_0045D464 (else none); in game mode 3 entry 0x8F8; else its first entry + `stage`. */
void func_0022DEC0(u32 k, int stage)
{
    if (k == 1) {
        if (g_0045D464 == 5)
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

/* 0x0022E150, 0x128 bytes. Loads both slots' files for the stage (scenario record 0x54 in game
 * mode 2, 0x55 in mode 3, else the stage's; its +2 halfword), not in game mode 2. */
void func_0022E150(void)
{
    int s;
    u16 stage;
    u32 k;

    if (GAME_MODE == 2)
        s = *(int *)(g_00669D60 + 0x60 + *(int *)(g_00669D60 + 0x238) % 5 * 4);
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
extern u64 g_0040C698, g_0040C6A0, g_0040C6A8;
extern u8 g_0074A1C0[], g_0074A1F0[], g_0074AB30[];   /* GS packets */
extern int g_0040E780[0x12], g_0040E860[0x12];        /* sprite set A: x, y per sprite */
extern int g_0040E7D0[2][0x12], g_0040E8B0[2][0x12];  /* sprite sets B: x, y per sprite */

#define SPAD_YDIV (*(int *)PS2_PTR(0x70000154))       /* (scratchpad) the frame's line step */
#define P64(b, o) (*(u64 *)((b) + (o)))
#define P32(b, o) (*(u32 *)((b) + (o)))

/* 0x0022E020, 0x68 bytes. Uploads slot `k`'s texture file; its TEX0 into g_0074B250[k]. */
void func_0022E020(u32 k)
{
    g_0074B250[k] = func_00107440((u8 *)PS2_PTR(g_0045D4B0[k]), g_0045CDC0[k],
                                  g_0045CDC8[k] * 4 + 0x3CE0);
}

/* 0x0022EF00, 0x8C bytes. Frees the slot files still loaded (heap 1 in game mode 3, else 0),
 * then heap 1 in use again. */
void func_0022EF00(void)
{
    u32 k;

    func_00103000(GAME_MODE == 3 ? 1 : 0);
    for (k = 0; k < 2; k++) {
        if (g_0045D4B0[k] != 0) {
            func_00102EC0((u8 *)PS2_PTR(g_0045D4B0[k]));
            g_0045D4B0[k] = 0;
        }
    }
    func_00103000(1);
}

/* 0x0022E280, 0x348 bytes. Uploads both slots' textures (a default TEX0 for a missing one; the
 * files are freed but in game mode 3), then builds the GS packets that draw them: a TEST /
 * CLAMP header (0x0074A1C0), two sets of 18 textured sprites (0x0074AB30, with the first
 * texture) and two times two sets of 18 untextured ones (0x0074A1F0), screen positions from
 * the tables (y scaled by the frame's line step). Not in game mode 2. */
void func_0022E280(void)
{
    u64 tex;
    u32 k, j, i;

    func_00103000(0);
    if (GAME_MODE != 2) {
        for (k = 0; k < 2; k++) {
            if (g_0045D4B0[k] == 0) {
                g_0074B250[k] = 0x2000000621311320ULL;
            } else {
                func_0022E020(k);
                if (GAME_MODE != 3) {
                    func_00102EC0((u8 *)PS2_PTR(g_0045D4B0[k]));
                    g_0045D4B0[k] = 0;
                }
            }
        }
        g_0040C6A0 = g_0074B250[1];
        g_0040C6A8 = g_0074B250[1];
        g_0040C698 = g_0074B250[1];
        P64(g_0074A1C0, 0) = 0x1000000000008002ULL;
        P64(g_0074A1C0, 0x10) = 0x30003;
        P64(g_0074A1C0, 0x18) = 0x47;
        P64(g_0074A1C0, 8) = 0xE;
        P64(g_0074A1C0, 0x20) = 4;
        P64(g_0074A1C0, 0x28) = 8;
        tex = g_0074B250[0];
        for (k = 0; k < 2; k++) {
            u8 *p = g_0074AB30 + k * 0x390;

            P64(p, 0) = 0x1000000000000001ULL;
            P64(p, 8) = 0xE;
            P64(p, 0x10) = tex;
            P64(p, 0x18) = 6;
            P64(p, 0x20) = 0x301E400000008012ULL;
            P64(p, 0x28) = 0x412;
            for (i = 0; i < 0x12; i++) {
                u8 *s = p + i * 0x30;

                P32(s, 0x40) = 0x80;
                P32(s, 0x44) = 0x80;
                P32(s, 0x48) = 0x80;
                P32(s, 0x4C) = 0x80;
                P32(s, 0x30) = 0;
                P32(s, 0x34) = 0;
                *(float *)(s + 0x38) = 1.0f;
                P32(s, 0x3C) = 0;
                P32(s, 0x50) = g_0040E780[i] * 0x10 + 0x7000;
                P32(s, 0x54) = (g_0040E860[i] * 0x10 - 0xE00) / SPAD_YDIV + 0x8000;
                P32(s, 0x58) = 0;
                P32(s, 0x5C) = 0xFF0;
            }
        }
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 2; j++) {
                u8 *p = g_0074A1F0 + k * 0x4A0 + j * 0x250;

                P64(p, 0) = 0x2016400000008012ULL;
                P64(p, 8) = 0x41;
                for (i = 0; i < 0x12; i++) {
                    u8 *s = p + i * 0x20;

                    P32(s, 0x10) = 0x80;
                    P32(s, 0x14) = 0x80;
                    P32(s, 0x18) = 0x80;
                    P32(s, 0x1C) = 0x80;
                    P32(s, 0x20) = g_0040E7D0[k][i] * 0x10 + 0x7000;
                    P32(s, 0x24) = (g_0040E8B0[k][i] * 0x10 - 0xE00) / SPAD_YDIV + 0x8000;
                    P32(s, 0x28) = 0;
                    P32(s, 0x2C) = 0;
                }
            }
        }
    }
    func_00103000(1);
}
