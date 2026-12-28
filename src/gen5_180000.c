/*
 * gen5_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 10 % of the original. Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_mem.h"
#include "sw2e_protos.h"
extern u8 g_0074B868[];

#define true 1
#define false 0

extern u8 g_0040C558[];
extern u8 g_0045D898[0x4];
extern u8 g_0050074C[0x1A];
extern u8 g_00732220[0x10];
extern u8 g_00732508[0x10];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[];
extern u8 g_007A0640[0x10];
extern u8 g_007A1B40[0x30];
extern u8 g_007A1B50[], g_007A1B60[];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045D6A4;   /* (small data) */
extern int g_0045D6A8;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#ifdef SW2E_PC
extern u32 g_700000C0;   /* (scratchpad) */
#else
#define g_700000C0 (*(u32 *)0x700000C0)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_700000C4;   /* (scratchpad) */
#else
#define g_700000C4 (*(u32 *)0x700000C4)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_700000C8;   /* (scratchpad) */
#else
#define g_700000C8 (*(u32 *)0x700000C8)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_700000CC;   /* (scratchpad) */
#else
#define g_700000CC (*(u32 *)0x700000CC)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_7000015C;   /* (scratchpad) */
#else
#define g_7000015C (*(u32 *)0x7000015C)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_70000888;   /* (scratchpad) */
#else
#define g_70000888 (*(u32 *)0x70000888)   /* (scratchpad) */
#endif

int func_0011ED38();
int func_001204B0();
int func_002F7D90();

/* 0x001FDC50, 0x138 bytes, matching. */
int func_001FDC50(u8 *param_1)
{
    u8 bVar1;
    u8 cVar3;
    u32 iVar2;

    iVar2 = g_70000888;
    cVar3 = func_001FF100(*(u16 *)(param_1 + 0x54), 4);
    bVar1 = 0;
    if (*(u32 *)PS2_PTR(0x0045D898) == 7 && (func_0020E140() != 0 || func_0020E170() != 0))
        bVar1 = 1;
    if (iVar2 == 1 || bVar1) {
        if (cVar3 == 1)
            return 0;
        if (cVar3 == 2)
            return 1;
    } else if (iVar2 == 4) {
        if (cVar3 != 3 || (*(u8 *)(param_1 + 0x69) & 1) != 0)
            return 0;
        return 2;
    } else if (cVar3 == 2) {
        return 0;
    }
    if ((*(u8 *)(param_1 + 0x69) & 1) != 0)
        return 0;
    return 1;
}

/* 0x00203BA0, 0xD0 bytes, matching. */
int func_00203BA0(u8 *param_1)
{
    if (func_00206B80(param_1) != 0) {
        if ((*(u32 *)PS2_PTR((*(int *)(param_1 + 8) + 0xB8)) & 0xC) == 0)
            func_00206950(param_1);
    }
    else if (func_00206590(param_1) == 0 && func_00206950(param_1) == 0) {
        if ((*(u32 *)(param_1 + 0xB8) & 0x180) != 0)
            *(u8 *)PS2_PTR((*(int *)(param_1 + 0x10) + 0x7A)) = 1;
        *(u32 *)(param_1 + 0xBC) = *(u32 *)(param_1 + 0xBC) & 0xFFF8003F;
        *(u8 *)(param_1 + 0x7D) = 0;
        return 0;
    }
    if ((*(int *)(param_1 + 8) ? 1 : 0) != 0)
        func_002039F0(param_1, *(int *)(param_1 + 0xC) != 0);
    return 1;
}
/* 0x00240B30, 0xC4 bytes, matching. */
void func_00240B30(u8 *param_1)
{
    u8 * iVar1;
    u8 * iVar3;
    int lVar2;
    int lVar5;
    u32 uVar4;

    iVar3 = param_1;
    iVar1 = (u8 *)PS2_PTR(*(int *)(iVar3 + 0x110));
    lVar5 = 0;
    if (*(int *)(iVar3 + 0x11C) != 0) {
        if (0 < *(int *)(g_0074B868 + (u32)*(u8 *)(iVar3 + 0x14E) * 0x70)) {
            lVar2 = func_0016C040(param_1);
            if (lVar2 != 0) {
                uVar4 = 0x200;
            }
            else {
                uVar4 = 0;
            }
            if (*(u8 *)(iVar1 + 0x1C) == 2) {
                lVar5 = func_001C8780(0x1D, PS2_ADDR(param_1), 0x14, uVar4 | 0x10001);
            }
            if (lVar5 != 0) {
                func_001C8E80((u8 *)PS2_PTR(lVar5));
            }
        }
    }
}

typedef struct {
    u32 used;
    u32 count[2];
} GlowPacks;
typedef struct {
    u8 unknown_000[0x2E0];
    ps2ptr packs[2];
} GlowPool;

/* 0x0024B940, 0xCC bytes, matching. Resets both players' 0x3D effect slots (func_0024B790, 0x5D0 bytes
 * each, from the block at 0x00732220 + 0x2E0) and the packet after them. */
void func_0024B940(void)
{
    GlowPool *pool = (GlowPool *)g_00732220;
    GlowPacks *st = (GlowPacks *)g_00732508;
    int i;

    st->used = 0;
    for (i = 0; i < 2; i++) {
        u8 *buf;
        u8 *pk;
        int k;

        st->count[i] = 0;
        buf = (u8 *)PS2_PTR(pool->packs[i]);
        for (k = 0; k < 0x3D; k++)
            func_0024B790(buf + k * 0x5D0);
        pk = buf + 0x18AD0;
        func_001050B0(pk);
        ((unsigned long long *)pk)[2] = 0xDF000001FF0000;
        ((unsigned long long *)pk)[3] = 0x41;
    }
}

typedef union { unsigned long long d; struct { u32 lo : 15, hi : 17, w1; } s; } QwHalf;

/* 0x002EA9A0, 0x1A4 bytes, matching. */
void func_002EA9A0(void)
{
    u32 uVar8;
    u32 uVar7;
    u32 * puVar4;
    u32 uVar3;
    u8 * iVar6;
    u8 * iVar5;
    u32 uVar2;
    u8 * iVar1;

    {
        unsigned long long *q;
        QwHalf vif;                      /* (a constant two-word pair from .data) */

        q = (unsigned long long *)g_007A1B40;
        q[0] = 0x1000000000008002;
        q[1] = 0xE;
        q = (unsigned long long *)g_007A1B50;
        vif = *(QwHalf *)g_0040C558;
        q[1] = 6;
        q[0] = vif.d;
        q = (unsigned long long *)g_007A1B60;
        q[0] = 0x8000000048;
        q[1] = 0x42;
    }
    uVar8 = 0;
    iVar6 = g_007A0640;
    do {
        uVar7 = 0;
        iVar5 = iVar6;
        do {
            func_00118850(iVar5, 0x380);
            uVar3 = 0;
            iVar1 = iVar5;
            do {
                puVar4 = (u32 *)(iVar1 + 0x20);
                if (uVar3 == 1) {
                    *puVar4 = 0x40000000;
                }
                uVar2 = 0;
                do {
                    *(unsigned long long *)(puVar4 + 4) = 0x302E400000008004;
                    *(unsigned long long *)(puVar4 + 6) = 0x412;
                    uVar2 = uVar2 + 1;
                    puVar4[0x11] = 0xC1A00000;
                    puVar4[0x1D] = 0x41A00000;
                    puVar4[0x29] = 0xC1A00000;
                    puVar4[0x35] = 0x41A00000;
                    puVar4[0xC] = 0x80;
                    puVar4[0xD] = 0x40;
                    puVar4[0xE] = 0x40;
                    puVar4[0xF] = 0x80;
                    puVar4[0x18] = 0x80;
                    puVar4[0x19] = 0x40;
                    puVar4[0x1A] = 0x40;
                    puVar4[0x1B] = 0x80;
                    puVar4[0x24] = 0x80;
                    puVar4[0x25] = 0x40;
                    puVar4[0x26] = 0x40;
                    puVar4[0x27] = 0x80;
                    puVar4[0x30] = 0x80;
                    puVar4[0x31] = 0x40;
                    puVar4[0x32] = 0x40;
                    puVar4[0x33] = 0x80;
                    puVar4 = puVar4 + 0x34;
                } while (uVar2 < 2);
                uVar3 = uVar3 + 1;
                iVar1 = iVar1 + 0x1B0;
            } while (uVar3 < 2);
            uVar7 = uVar7 + 1;
            iVar5 = iVar5 + 0x380;
        } while (uVar7 < 3);
        uVar8 = uVar8 + 1;
        iVar6 = iVar6 + 0xA80;
    } while (uVar8 < 2);
}

/* 0x003223E0, 0x200 bytes, matching. */
int func_003223E0(void)
{
    int k;
    int r;
    int t;
    u8 *o;

    r = 5;
    func_002F7B10();
    o = func_00320F00();
    if (*(int *)(o + 8) == 0) {
        if (func_003225E0((int *)(o + 0x10), (int *)(o + 0x14), (int *)(o + 0x18)) == 0) {
            *(u32 *)(o + 8) = 0;
            *(u32 *)(o + 0xC) = 0;
            return 0;
        }
        func_00322780((int *)PS2_PTR(g_0045D6A4));
        if (func_00327CC0() == 3)
            func_00322850((int *)PS2_PTR(g_0045D6A8));
        *(int *)(o + 8) = *(int *)(o + 8) + 1;
    } else if (*(int *)(o + 8) == 1) {
        k = *(int *)(o + 0xC);
        if (func_002F8CB0(k) == 0) {
            func_003223A0((int *)o);
            return r;
        }
        if (func_002FB2A0(k) != 0) {
            func_003223A0((int *)o);
            return r;
        }
#ifdef SW2E_PC
        t = func_002F7D90(0, PS2_FUNC(0x2F8160), k, 0, 0, 0);
#else
        t = func_002F7D90(0, func_002F8160, k, 0, 0, 0);
#endif
        func_003228F0(k, *(u32 *)(o + 0x10), *(u32 *)(o + 0x14), *(u32 *)(o + 0x18), t, func_002F7B10());
        func_00322B00(t, (int *)func_002F7B10());
        func_00322C70(k, 0x19F, (u32 *)PS2_PTR(g_0045D6A4));
        func_00323040(k);
        func_003223A0((int *)o);
        return 5;
    } else if (*(int *)(o + 8) == 2) {
        k = *(int *)(o + 0xC);
        if (func_002F8CB0(k) == 0) {
            func_003223A0((int *)o);
            return 5;
        }
        if (func_002FB2A0(k) != 0) {
            func_003223A0((int *)o);
            return 5;
        }
        func_00322E80(k, 0x19F, (u32 *)PS2_PTR(g_0045D6A8));
        func_003223A0((int *)o);
        return 5;
    } else if (*(int *)(o + 8) == 3) {
        *(u32 *)(o + 8) = 0;
        r = 0;
        *(u32 *)(o + 0xC) = 0;
    }
    return r;
}
/* Whether `v` is a valid index below func_0030AB90(). */
static inline int idx_ok_003239F0(int v)
{
    int ok = !(v < 0);

    if (ok)
        ok = v < func_0030AB90();
    return ok;
}

/* 0x003239F0, 0x1D4 bytes, matching. */
void func_003239F0(u8 *param_1, int param_2)
{
    u32 uStack_4;
    int iStack_8;
    int iVar4;
    int lVar2;

    func_00327D50();
    func_0011ED38(param_1, 0, 100);
    iVar4 = 0;
    do {
        if (func_00329160(iVar4, (int *)(&uStack_4), &iStack_8) != 0) {
            switch (param_2) {
            case 1:
                lVar2 = func_0030AFF0(iStack_8);
                if (idx_ok_003239F0(lVar2) && func_002FB2A0(lVar2) != 0)
                    *(u32 *)(param_1 + iStack_8 * 4) = 1;
                break;
            case 2:
                lVar2 = func_0030AFF0(uStack_4);
                if (idx_ok_003239F0(lVar2) && func_00328DE0(lVar2) != 0 && func_003238D0(iStack_8) == 0)
                    *(u32 *)(param_1 + iStack_8 * 4) = 1;
                break;
            case 3:
                lVar2 = func_0030AFF0(iStack_8);
                if (idx_ok_003239F0(lVar2) && func_00328FA0(lVar2) != 0 && func_003238D0(iStack_8) == 0)
                    *(u32 *)(param_1 + iStack_8 * 4) = 1;
                break;
            }
        }
        iVar4 = iVar4 + 1;
    } while (iVar4 < 0xC);
}

/* 0x00500700: the controllers' state, 0x88 bytes per controller (see scene_config.c). */
typedef struct {
    u8 unknown_00[0x4C];
    unsigned short pressed;
    unsigned short held;
    u8 unknown_50[0x14];
    u8 ready;
    u8 connected;
    u8 unknown_66[0x22];
} PadState_g5;
extern PadState_g5 g_00500700_pads[2];
#define PAD1_READY_G5() ((g_00500700_pads[0].ready & 1) ? (g_00500700_pads[0].connected & 1) == 1 : 0)

/* 0x0039CA60, 0x3E8 bytes, matching. Pad handler of a two-mode list (+4 mode, +8 entry, +0x1C cursor, +0x1E top). */
void func_0039CA60(void)
{
    u8 *m;
    int pressed, held;
    int n;

    m = (u8 *)PS2_PTR(func_002FC2C0()[0x1AB]);
    if (func_003DC2D0(0xC) != 0)
        return;
    pressed = (unsigned short)(PAD1_READY_G5() ? g_00500700_pads[0].pressed : 0);
    held = (unsigned short)(PAD1_READY_G5() ? g_00500700_pads[0].held : 0);
    switch (*(int *)(m + 4)) {
    case 0:
        if (pressed & 0x40) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(m + 8) = 0;
            *(int *)(m + 4) = 1;
        } else if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(m + 8) = -1;
            *(short *)(m + 0x1E) = -1;
            *(short *)(m + 0x1C) = -1;
            func_0039C740();
        } else if (held & 0x1000) {
            if (*(short *)(m + 0x1C) == 0) {
                if (pressed & 0x1000) {
                    *(short *)(m + 0x1E) = 0x14;
                    *(short *)(m + 0x1C) = 0x1D;
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                if (*(short *)(m + 0x1C) == *(short *)(m + 0x1E)) {
                    *(short *)(m + 0x1E) = *(short *)(m + 0x1E) - 1;
                    if (*(short *)(m + 0x1E) < 0)
                        *(short *)(m + 0x1E) = 0;
                }
                *(short *)(m + 0x1C) = *(short *)(m + 0x1C) - 1;
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (held & 0x4000) {
            if (*(short *)(m + 0x1C) == 0x1D) {
                if (pressed & 0x4000) {
                    *(short *)(m + 0x1E) = 0;
                    *(short *)(m + 0x1C) = 0;
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                if (*(short *)(m + 0x1C) == *(short *)(m + 0x1E) + 9) {
                    *(short *)(m + 0x1E) = *(short *)(m + 0x1E) + 1;
                    if (*(short *)(m + 0x1E) > 0x14)
                        *(short *)(m + 0x1E) = 0x14;
                }
                *(short *)(m + 0x1C) = *(short *)(m + 0x1C) + 1;
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
        break;
    case 1:
        n = func_0039C9E0();
        if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(m + 8) = -1;
            *(int *)(m + 4) = 0;
        } else if (held & 0x1000) {
            if (n != 1) {
                if (*(int *)(m + 8) == 0) {
                    if (pressed & 0x1000) {
                        *(int *)(m + 8) = n - 1;
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    }
                } else {
                    *(int *)(m + 8) = *(int *)(m + 8) - 1;
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            }
        } else if (held & 0x4000) {
            if (n != 1) {
                if (*(int *)(m + 8) == n - 1) {
                    if (pressed & 0x4000) {
                        *(int *)(m + 8) = 0;
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    }
                } else {
                    *(int *)(m + 8) = *(int *)(m + 8) + 1;
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            }
        }
        break;
    }
}
