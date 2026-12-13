/*
 * gen4_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

extern u8 g_0076EC40[0x18];
extern u8 g_007B4E60[0x18];
extern u8 g_007B9A30[0x18];
#include "sw2e_mem.h"
#ifndef SW2E_PC
#define func_00393680 func_00393680_void   /* the original caller here passes its float on */
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_00393680
void func_00393680(float);
#endif

#define true 1
#define false 0

extern u8 g_0041D028[0xC];
extern u8 g_0045D730[0x4];
extern u8 g_0050074C[0x1A];
extern u8 g_0056CCA4[0x24];
extern u8 g_0056CCC0[0xC];
extern u8 g_005B4D80[0x68];
extern u8 g_00669DB8[0x20];
extern u8 g_00669F60[];
extern u8 g_00669F98[0x1C];
extern u8 g_00693970[0x10];
extern u8 g_0076EC60[0x20];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[0x4];
extern u8 g_007732B0[0x10];
extern u8 g_007B99F0[0x40];
extern u8 g_007B9F30[0x10];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045D374;   /* (small data) */
extern int g_0045D460;   /* (small data) */
extern int g_0045D478;   /* (small data) */
extern int g_0045D47C;   /* (small data) */
extern int g_0045D480;   /* (small data) */
extern int g_0045D484;   /* (small data) */
extern int g_0045D488;   /* (small data) */
extern int g_0045D48C;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
#define g_70000D60 (*(u32 *)PS2_PTR(0x70000D60))   /* (scratchpad) */

int func_00114240();
int func_00114410();
int func_001204B0();

/* 0x001E95F0, 0xDC bytes. */
void func_001E95F0(int *param_1, int param_2, int param_3, int param_4, int param_5)
{
    u8 auStack_100[256];

    *(u8 *)(g_0056CCC0 + 0x8) = param_4;
    *(u8 *)(g_0056CCC0 + 0x9) = param_4;
    *(u8 *)(g_0056CCC0 + 0xA) = param_4;
    *(u8 *)(g_0056CCC0 + 0xB) = param_4;
    param_1[2] = param_5;
    if (*param_1 != 0) {
        func_00147160((u8 *)PS2_PTR(*param_1), auStack_100, 0x1B8, 0, 0);
        *(u32 *)(g_0056CCC0) = 0x41A00000;
        *(u32 *)(g_0056CCC0 + 0x4) = 0x41A00000;
        func_00146270(auStack_100, param_2, param_3, 2, PS2_ADDR(param_1 + 2));
    }
    *(u32 *)(g_0056CCC0) = 0x41800000;
    *(u32 *)(g_0056CCC0 + 0x4) = 0x41800000;
    *(u8 *)(g_0056CCC0 + 0x8) = 0x80;
    *(u8 *)(g_0056CCC0 + 0x9) = 0x80;
    *(u8 *)(g_0056CCC0 + 0xA) = 0x80;
    *(u8 *)(g_0056CCC0 + 0xB) = 0x80;
}

/* 0x001EE4A0, 0xC8 bytes, matching. */
void func_001EE4A0(int param_1)
{
    u32 k;
    u8 *o;
    u32 f;
    int ok;

    for (k = 0, o = g_00693970; k < 0x1AD; k++, o += 0x88) {
        f = *(u32 *)(o + 0x80);
        ok = 0;
        if ((f & 1) != 0 && (!((f & 0x8C40002) != 0 ? 1 : 0)) != 0)
            ok = 1;
        if (ok && (f & 0x30) == 0) {
            if (param_1 != 0) {
                if (*(u8 *)(o + 0x79) != 0)
                    continue;
            } else if (*(u8 *)(o + 0x79) == 0)
                continue;
            func_001EE570(PS2_ADDR(o));
        }
    }
}

/* 0x001F0960, 0x2E4 bytes. */
void func_001F0960(float *param_1, float *param_2, float *param_3)
{
    int zb_4[4];
    float fVar3;
    int iVar2;
    int lVar1;

    if ((0.0f < *param_1) && (0.0f < param_1[1])) {
        (*(u8 *)((u8 *)zb_4 + 0)) = (u8)((int)*param_1 / 5000);
        (*(u32 *)((u8 *)zb_4 + 1)) = (u8)((int)param_1[1] / 5000);
        lVar1 = func_00190590((u8 *)(((void *)((u8 *)zb_4 + 0))), 0x80);
        if (lVar1 != 0) {
            if (*(u32 *)g_00669DB8 == 2) {
                iVar2 = *(int *)PS2_PTR(((*(u32 *)g_00669F98 % 5) * 4 + 0x669DD4));
            }
            else {
                iVar2 = *(u32 *)(g_00669DB8 + 0x1C);
            }
            if (iVar2 == 6) {
                *param_2 = 27500.0f;
                *param_3 = 32500.0f;
                return;
            }
            if (iVar2 == 5) {
                *param_2 = 77500.0f;
                *param_3 = 37500.0f;
                return;
            }
            if (iVar2 == 3) {
                *param_2 = 42500.0f;
                *param_3 = 52500.0f;
                return;
            }
            if (iVar2 == 2) {
                *param_2 = 35000.0f;
                *param_3 = 40000.0f;
                lVar1 = func_00190D60((u8 *)(((void *)((u8 *)zb_4 + 0))));
                if (lVar1 != 0) {
                    if (10000.0f < param_1[1]) {
                        return;
                    }
                    *param_3 = *param_3 - 12500.0f;
                    return;
                }
                if (30000.0f < param_1[1]) {
                    return;
                }
                *param_3 = *param_3 - 12500.0f;
                return;
            }
            if (iVar2 == 1) {
                *param_2 = 45000.0f;
                *param_3 = 62500.0f;
                if (*(char *)(g_00669F98 + 0x1B) == 0) {
                    lVar1 = func_00190D60((u8 *)(((void *)((u8 *)zb_4 + 0))));
                    if (lVar1 != 0) {
                        return;
                    }
                    if (50000.0f < param_1[1]) {
                        return;
                    }
                }
                *param_3 = *param_3 - 15000.0f;
                return;
            }
            fVar3 = *param_1;
            goto LAB_001f0c20;
        }
    }
    fVar3 = *param_1;
LAB_001f0c20:
    *param_2 = fVar3;
    *param_3 = param_1[1];
}

/* 0x00216990, 0x1AC bytes. */
void func_00216990(void)
{
    int iVar1;
    u32 * puVar2;
    u32 * puVar3;
    u32 * puVar4;
    u32 * puVar5;
    u32 * puVar6;
    u32 uVar7;

    uVar7 = 0;
    puVar6 = (u32 *)PS2_PTR(0x73F8F0);
    puVar5 = (u32 *)PS2_PTR(0x73E160);
    puVar4 = (u32 *)PS2_PTR(0x73E0E0);
    puVar3 = (u32 *)PS2_PTR(0x7404B0);
    puVar2 = (u32 *)PS2_PTR(0x740430);
    do {
        *puVar6 = 0;
        uVar7 = uVar7 + 1;
        puVar6[1] = 0;
        puVar6[2] = 0;
        puVar6[3] = 0;
        puVar6[0x78] = 0;
        puVar6[0x79] = 0;
        puVar6[0x7A] = 0;
        puVar6[0x7B] = 0;
        puVar6[0xF0] = 0;
        puVar6[0xF1] = 0;
        puVar6[0xF2] = 0;
        puVar6[0xF3] = 0;
        puVar6[0x168] = 0;
        puVar6[0x169] = 0;
        puVar6[0x16A] = 0;
        puVar6[0x16B] = 0;
        puVar6[0x1E0] = 0;
        puVar6[0x1E1] = 0;
        puVar6[0x1E2] = 0;
        puVar6[0x1E3] = 0;
        puVar6[600] = 0;
        puVar6[0x259] = 0;
        puVar6[0x25A] = 0;
        puVar6[0x25B] = 0;
        *puVar5 = 0x3F800000;
        puVar6 = puVar6 + 4;
        *puVar4 = 0;
        puVar5 = puVar5 + 1;
        *puVar3 = 0;
        puVar4 = puVar4 + 1;
        *puVar2 = 1;
        puVar3 = puVar3 + 1;
        puVar2 = puVar2 + 1;
    } while (uVar7 < 0x1E);
    g_0045D480 = 3;
    g_0045D484 = 3;
    g_0045D478 = 0;
    g_0045D47C = 0;
    if (*(u32 *)g_00669DB8 - 2U < 2) {
        g_0045D488 = 0;
        iVar1 = 0;
    }
    else {
        if (*(u32 *)g_00669DB8 == 2) {
            iVar1 = *(int *)PS2_PTR(((*(u32 *)g_00669F98 % 5) * 4 + 0x669DC0));
        }
        else {
            iVar1 = *(u32 *)(g_00669DB8 + 0x8);
        }
        if ((iVar1 == 5) || (iVar1 == 4)) {
            iVar1 = 1;
            g_0045D488 = 1;
        }
        else {
            g_0045D488 = 0;
            iVar1 = 0;
        }
    }
    *(u32 *)(g_00669F98 + 0xC) = *(u32 *)PS2_PTR((iVar1 * 0x70 + g_0045D460 + 0xA0));
    g_0045D48C = *(u32 *)(g_00669F98 + 0xC);
    func_00215790();
}

/* 0x00255D00, 0xF8 bytes. */
void func_00255D00(u8 *param_1)
{
    int iVar1;

    iVar1 = *(int *)(param_1 + 0x38);
    func_00255430(PS2_ADDR(param_1));
    *(u32 *)(param_1 + 0x20) = 0x428C0000;
    func_001477C0(param_1 + 0x70);
    func_001479C0((u32 *)PS2_PTR(*(int *)(param_1 + 0x48) + *(int *)PS2_PTR((*(int *)(param_1 + 0x48) + 0xC))), param_1 + 0x70);
    *(u32 *)(g_0076EC60) = *(u32 *)(g_005B4D80);
    *(u32 *)(g_0076EC60 + 0x4) = *(u32 *)(g_005B4D80 + 0x4);
    *(u32 *)(g_0076EC60 + 0x8) = *(u32 *)(g_005B4D80 + 0x8);
    *(u32 *)(g_0076EC60 + 0xC) = *(u32 *)(g_005B4D80 + 0x10);
    *(u32 *)(g_0076EC60 + 0x10) = *(u32 *)(g_005B4D80 + 0x14);
    *(u32 *)(g_0076EC60 + 0x14) = *(u32 *)(g_005B4D80 + 0x18);
    *(u32 *)(g_0076EC60 + 0x18) = *(u32 *)(g_005B4D80 + 0x64);
    *(u32 *)(g_0076EC60 + 0x1C) = *(u32 *)(g_005B4D80 + 0x60);
    func_00254330(g_0076EC40, 0x5B4BC0, iVar1, iVar1 + 0x40);
    g_0045D374 = 3;
}
/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* 0x00255E00, 0x9C bytes. */
void func_00255E00(int param_1)
{
    g_0045D374 = 0;
    *(float *)(g_005B4D80) = *(float *)(g_0076EC60);
    *(float *)(g_005B4D80 + 0x4) = *(float *)(g_0076EC60 + 0x4);
    *(u32 *)(g_005B4D80 + 0xC) = 0x3F800000;
    *(float *)(g_005B4D80 + 0x8) = *(float *)(g_0076EC60 + 0x8);
    *(float *)(g_005B4D80 + 0x10) = *(float *)(g_0076EC60 + 0xC);
    *(float *)(g_005B4D80 + 0x14) = *(float *)(g_0076EC60 + 0x10);
    *(u32 *)(g_005B4D80 + 0x1C) = 0x3F800000;
    *(float *)(g_005B4D80 + 0x18) = *(float *)(g_0076EC60 + 0x14);
    *(float *)(g_005B4D80 + 0x64) = *(float *)(g_0076EC60 + 0x18);
    *(float *)(g_005B4D80 + 0x60) = *(float *)(g_0076EC60 + 0x1C);
}
/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* 0x0029FB30, 0x34 bytes, matching. Returns a float (1.0 or 0.0). */
float func_0029FB30(u8 *param_1)
{
    if ((int)((u32)*(u16 *)(param_1 + 0x174) - (u32)*(u16 *)(param_1 + 0x172)) < 10)
        return 1.0f;
    return 0.0f;
}

/* 0x002A6040, 0x7C bytes, matching. */
void func_002A6040(void)
{
    u32 uVar2;
    u8 * iVar1;

    uVar2 = 0;
    iVar1 = g_007732B0;
    do {
        u8 *q = iVar1 + 0x140;

        *(u32 *)(iVar1 + 400) = 0;
        *(u32 *)(iVar1 + 0x194) = 0;
        func_00114410(q);
        *(u32 *)(q + 0x30) = 0x3F800000;
        *(u32 *)(q + 0x20) = 0x44160000;
        *(u32 *)(q + 0x24) = 0x453B8000;
        *(u32 *)(q + 0x28) = 0x3F800000;
        iVar1 = iVar1 + 0x70;
        uVar2 = uVar2 + 1;
    } while (uVar2 < 0x107);
}

/* 0x002A62D0, 0x70 bytes, matching. */
void func_002A62D0(void)
{
    int iVar2;
    u8 * iVar1;

    iVar2 = 0;
    iVar1 = g_007732B0;
    do {
        *(u32 *)(iVar1 + 0x90) = 0;
        func_00114240(iVar1);
        *(u32 *)(iVar1 + 0x50) = 0;
        *(u32 *)(iVar1 + 0x54) = 0;
        *(u32 *)(iVar1 + 0x58) = 0x3F800000;
        *(u32 *)(iVar1 + 0x60) = 0;
        *(u32 *)(iVar1 + 100) = 0xBF800000;
        *(u32 *)(iVar1 + 0x68) = 0;
        *(u32 *)(iVar1 + 0x84) = 0x3F800000;
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 0xA0;
    } while (iVar2 < 2);
}

/* 0x002A6FF0, 0x1A8 bytes, matching. */
void func_002A6FF0(u8 *param_1, int param_2)
{
    int prev;
    int keep;
    u32 vol;
    int v;

    if (*(int *)(param_1 + 0x5C) != param_2) {
        prev = *(int *)(param_1 + 0x60);
        keep = 0xFF;
        vol = 0;
        if (prev != 0xFF) {
            if (prev != param_2) {
                func_0023ACC0(prev, 0);
            } else {
                vol = *(u32 *)(param_1 + 0x68);
                keep = prev;
            }
        }
        *(u32 *)(param_1 + 0x60) = *(u32 *)(param_1 + 0x5C);
        *(u32 *)(param_1 + 0x68) = *(u32 *)(param_1 + 0x64);
        if (keep != 0xFF)
            *(int *)(param_1 + 0x5C) = keep;
        else
            *(int *)(param_1 + 0x5C) = param_2;
        *(u32 *)(param_1 + 0x64) = vol;
        if ((*(u32 *)g_00669F60 & 2) == 0) {
            if (*(int *)(param_1 + 0x5C) == *(int *)(param_1 + 0x30) * 0x100 + 3)
                func_00114C90(2);
            else
                func_00114C90(0);
        }
    }
    v = *(int *)(param_1 + 0x5C);
    if (v != 0xFF && *(int *)(param_1 + 0x64) < 0x2CDC) {
        if (*(int *)(param_1 + 0x64) == 0)
            func_0023AD10(v, 0, 0x2CDC, 0x2CDC, 0x1000);
        v = *(int *)(param_1 + 0x64) + 0x2D;
        v = v < 0x2CDC ? v : 0x2CDC;
        *(int *)(param_1 + 0x64) = v;
        func_0023AC70(*(u32 *)(param_1 + 0x5C), 0, v, v, 0x1000);
    }
    if (0 < *(int *)(param_1 + 0x68)) {
        v = *(int *)(param_1 + 0x68) - 0x2D;
        if (v < 0)
            v = 0;
        *(int *)(param_1 + 0x68) = v;
        func_0023AC70(*(u32 *)(param_1 + 0x60), 0, v, v, 0x1000);
        if (*(int *)(param_1 + 0x68) == 0) {
            func_0023ACC0(*(u32 *)(param_1 + 0x60), 0);
            *(u32 *)(param_1 + 0x60) = 0xFF;
        }
    }
}

/* 0x002A73F0, 0x164 bytes, matching. */
void func_002A73F0(u8 *param_1, int param_2)
{
    int prev;
    int keep;
    u32 vol;
    int v;

    if (*(int *)(param_1 + 0x4C) != param_2) {
        prev = *(int *)(param_1 + 0x50);
        keep = 0xFF;
        vol = 0;
        if (prev != 0xFF) {
            if (prev != param_2) {
                func_0023ACC0(prev, 0);
            } else {
                vol = *(u32 *)(param_1 + 0x58);
                keep = prev;
            }
        }
        *(u32 *)(param_1 + 0x50) = *(u32 *)(param_1 + 0x4C);
        *(u32 *)(param_1 + 0x58) = *(u32 *)(param_1 + 0x54);
        if (keep != 0xFF)
            *(int *)(param_1 + 0x4C) = keep;
        else
            *(int *)(param_1 + 0x4C) = param_2;
        *(u32 *)(param_1 + 0x54) = vol;
    }
    v = *(int *)(param_1 + 0x4C);
    if (v != 0xFF && *(int *)(param_1 + 0x54) < 0x2CDC) {
        if (*(int *)(param_1 + 0x54) == 0)
            func_0023AD10(v, 0, 0x2CDC, 0x2CDC, 0x1000);
        v = *(int *)(param_1 + 0x54) + 0x2D;
        v = v < 0x2CDC ? v : 0x2CDC;
        *(int *)(param_1 + 0x54) = v;
        func_0023AC70(*(u32 *)(param_1 + 0x4C), 0, v, v, 0x1000);
    }
    if (0 < *(int *)(param_1 + 0x58)) {
        v = *(int *)(param_1 + 0x58) - 0x2D;
        if (v < 0)
            v = 0;
        *(int *)(param_1 + 0x58) = v;
        func_0023AC70(*(u32 *)(param_1 + 0x50), 0, v, v, 0x1000);
        if (*(int *)(param_1 + 0x58) == 0) {
            func_0023ACC0(*(u32 *)(param_1 + 0x50), 0);
            *(u32 *)(param_1 + 0x50) = 0xFF;
        }
    }
}

/* 0x002A9EC0, 0x158 bytes, matching. */
void func_002A9EC0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    u32 uStack_4;
    int iStack_8;

    func_00146D80((u8 *)PS2_PTR(param_2), (int *)(&uStack_4), &iStack_8);
    iStack_8 = (iStack_8 / 16 - 1) * 20 + 12;
    param_4 = param_4 - (iStack_8 + 0x10);
    func_002A9D10((unsigned char *)PS2_PTR(param_1), param_3, param_4, param_5, uStack_4, iStack_8, param_6, param_7, 0);
    *(u32 *)(g_0056CCA4) = 6;
    *(u32 *)(g_0056CCA4 + 0x4) = 6;
    *(u32 *)(g_0056CCA4 + 0x8) = 6;
    *(u32 *)(g_0056CCA4 + 0xC) = 6;
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    func_00146270((u8 *)PS2_PTR(param_2), (int)param_3 + 0x10, param_4 + 6, param_7, 0);
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    *(u32 *)(g_0056CCA4) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
}

/* 0x002D8CA0, 0xF8 bytes, matching. */
void func_002D8CA0(u8 *param_1)
{
    int v;

    if (func_0022DD60() == -1) {
        v = 0x16;
        switch (*(int *)(param_1 + 100)) {
        case 4:
            v = 5;
            break;
        case 5:
            v = 7;
            break;
        case 7:
            v = 9;
            break;
        case 9:
            ((u32 *)(param_1 + 0x20))[*(int *)(param_1 + 0x60)] = 2;
            ((u32 *)(param_1 + 0x1C))[*(int *)(param_1 + 0x60)] =
                      *(u32 *)PS2_PTR((*(int *)(param_1 + 0xC) + 0xC));
            *(int *)(param_1 + 0x5C) = *(int *)(param_1 + 0x5C) - 1;
            v = 4;
            break;
        }
        *(int *)(param_1 + 100) = v;
    } else {
        *(int *)(param_1 + 0x5C) = *(int *)(param_1 + 0x5C) - 1;
        *(u32 *)(param_1 + 100) = 4;
    }
    if (*(int *)(param_1 + 0x5C) < 1) {
        *(u32 *)(param_1 + 0x40) = 0;
        *(u32 *)(param_1 + 0x6C) = 1;
    }
}

/* 0x002E63B0, 0x58 bytes, matching. */
void func_002E63B0(u8 *param_1)
{
    *(u32 *)(param_1 + 0x200) = 0x450A4CCD;
    *(u32 *)(param_1 + 0x204) = 0x45012666;
    *(u32 *)(param_1 + 0x1F8) = 0x4319999A;
    *(u32 *)(param_1 + 0x1FC) = 0x42333333;
    *(u32 *)(param_1 + 0x218) = 0x44E9989A;
    *(u32 *)(param_1 + 0x21C) = 0x44F4CBCD;
    *(u32 *)(param_1 + 0x22C) = 0x41B33333;
}

extern u8 g_007A0640[];
extern u8 g_00574DE0[];

/* 0x002EB0F0, 0x118 bytes, matching. */
#pragma push
#pragma opt_strength_reduction off
void func_002EB0F0(void)
{
    u8 *base;
    int r;
    int u;
    u32 i;
    u32 k;
    int lv;
    u32 *p;

    base = g_007A0640;
    g_70000D60 = 0;
    for (i = 0; i < 2; i++, base += 0xA80) {
        u = (int)PS2_ADDR(g_00574DE0 + i * 0x630);
        lv = func_003E2000(i);
        for (k = 0, p = (u32 *)base; k < 3; k++, p += 0xE0) {
            r = func_003E1F60(i, k);
            if (r != 0) {
                func_002EA600((unsigned char *)p, u, r, lv);
                p[2] = r;
                p[0] = 1;
                p[1] = 0x3F800000;
            } else if (p[2] != 0) {
                func_002EA950(p);
            }
        }
    }
}
#pragma pop

/* 0x00323CD0, 0x190 bytes. */
int func_00323CD0(int param_1, int param_2, int param_3, int *param_4)
{
    int iVar4;
    int iVar5;
    int lVar1;
    int lVar2;
    int * piVar3;

    iVar5 = 0;
    iVar4 = 0;
    piVar3 = param_4;
    do {
        lVar1 = func_002F2840(iVar4);
        if (((lVar1 != 0) && (lVar1 = func_002F4080(iVar4), param_2 == lVar1)) &&
              ((lVar1 = func_002F5CC0(iVar4), param_1 != 1 ||
                (((lVar2 = func_002FB2A0(param_2), lVar2 != 0 || (lVar1 == param_3)) ||
                  (lVar2 = func_002F3E70(iVar4), lVar2 == 0)))))) {
            if (((lVar1 != param_3) && (lVar2 = func_002FA790(param_2), lVar2 == 0)) && (param_1 < 2)) {
                lVar2 = func_002FB2A0(param_2);
                if ((lVar2 == 0) || (param_1 != 0)) {
                    lVar1 = func_0030C320(lVar1, param_3);
                }
                else {
                    lVar1 = func_0030C3C0(lVar1, param_3);
                }
                if (lVar1 == 0) goto LAB_00323e08;
            }
            if (param_4 != (int *)0) {
                *piVar3 = iVar4;
            }
            piVar3 = piVar3 + 1;
            iVar5 = iVar5 + 1;
        }
LAB_00323e08:
        iVar4 = iVar4 + 1;
        if (0x19E < iVar4) {
            if (param_4 != (int *)0) {
                func_002F7B20(0, (u32 *)(param_4), iVar5);
            }
            return iVar5;
        }
    } while( true );
}

/* 0x003251B0, 0x1A8 bytes, matching. */
int func_003251B0(int param_1, int param_2, int param_3, int *param_4, u8 *param_5)
{
    int result;
    int ok;
    int mode;
    int k;
    int id;
    int in;

    result = 0;
    ok = 0;
    mode = 2;
    switch (func_003635F0()) {
    case 0:
        if (func_0036B260() != 0) {
            mode = 0;
            ok = 1;
        }
        break;
    case 1:
        if (func_0036B260() == 0) {
            mode = 1;
            ok = mode;
        }
        break;
    }
    *param_4 = 0;
    if (ok != 0) {
        func_0030AF20(param_3, param_1);
        func_00323840(param_3);
        *(int *)(param_5 + *param_4 * 4) = param_3;
        *param_4 = *param_4 + 1;
        if (param_3 == func_002FB2D0(param_2))
            result = func_00323F10(param_1, param_2, param_4, param_5);
        k = 0;
        do {
            id = func_00337A10(func_00362160(mode, k));
            in = id >= 0;
            if (in)
                in = id < 0x19F;
            if (in && func_002FB2A0(func_002F4080(id)) != 0)
                func_002F5BE0(id, param_3);
            k++;
        } while (k < 6);
    }
    func_003A7ED0();
    return result;
}

/* 0x00328470, 0xF8 bytes, matching. */
void func_00328470(void)
{
    int k;
    int j;
    int a;
    int b;
    int ok;

    for (k = 0; k < 5; k++) {
        a = func_00328330(k);
        ok = a >= 0x3B;
        if (ok)
            ok = a < 0x5A;
        if (ok || a == 100) {
            for (j = k + 1; j < 5; j++) {
                b = func_00328330(j);
                ok = b >= 0x3B;
                if (ok)
                    ok = b < 0x5A;
                if ((ok || b == 100) && b < a) {
                    func_003282F0(b, k);
                    func_003282F0(a, j);
                    k--;
                    break;
                }
            }
        }
    }
}

/* MISSING ['0x45d730'] */

/* 0x0036BB80, 0xC0 bytes, matching. */
int func_0036BB80(int param_1)
{
    int iVar3;
    int lVar2;
    int uVar1;

    iVar3 = 2;
    if (param_1 == 0)
        goto LAB_0036bbc4;
    if (param_1 == 4) {
        uVar1 = func_00362570();
        lVar2 = func_0035D5B0(uVar1);
        if (lVar2 == 1) {
LAB_0036bbc4:
            iVar3 = 0;
            goto LAB_0036bc18;
        }
    }
    if (((param_1 != 1) && (param_1 != 2)) && (param_1 != 3)) {
        if (param_1 != 4) goto LAB_0036bc18;
        uVar1 = func_00362570();
        lVar2 = func_0035D5B0(uVar1);
        if (lVar2 != 0) goto LAB_0036bc18;
    }
    iVar3 = 1;
LAB_0036bc18:
    if (iVar3 == 2) {
        iVar3 = 0;
    }
    return iVar3;
}

/* 0x003752D0, 0x308 bytes. */
void func_003752D0(void)
{
    int iVar1;
    int iVar2;

    if (((*(u32 *)g_007B99F0 == 1) && (0 < *(u32 *)(g_007B99F0 + 0x4))) && (*(int *)(g_007B99F0 + 0x4) < 4)) {
        if (*(short *)(g_007B99F0 + 0x3E) == 0) {
            func_003B3A60(*(u32 *)(g_007B99F0 + 0x28), *(u32 *)(g_007B99F0 + 0x2C), *(u32 *)(g_007B99F0 + 0x30), 5, *(u32 *)(g_007B99F0 + 0x34), *(u32 *)(g_007B99F0 + 0x38), 0);
            if (*(u32 *)(g_007B99F0 + 0x4) == 2) {
                *(u32 *)(g_0056CCA4) = 6;
                *(u32 *)(g_0056CCA4 + 0x4) = 6;
                *(u32 *)(g_0056CCA4 + 0x8) = 6;
                *(u32 *)(g_0056CCA4 + 0xC) = 6;
                *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
                func_00146270(g_007B9A30, *(u32 *)(g_007B99F0 + 0x28) + 0x18, *(u32 *)(g_007B99F0 + 0x2C) + 0xD, 5, 0);
                *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x4) = 5;
                *(u32 *)(g_0056CCA4) = 5;
                *(u32 *)(g_0056CCA4 + 0xC) = 5;
                *(u32 *)(g_0056CCA4 + 0x8) = 5;
                if (*(u32 *)(g_007B99F0 + 0x8) == 1) {
                    iVar1 = *(u32 *)(g_007B99F0 + 0x20);
                    if (*(int *)(g_007B99F0 + 0x20) < 0) {
                        iVar1 = *(u32 *)(g_007B99F0 + 0x20) + 1;
                    }
                    iVar1 = *(u32 *)(g_007B99F0 + 0x18) + (iVar1 >> 1);
                    iVar2 = *(u32 *)(g_007B99F0 + 0x1C) + *(u32 *)(g_007B99F0 + 0x24) + -0x24;
                    func_003B5660(iVar1 + -0x50, iVar2, 0, 0x80, 5, 1, *(u32 *)(g_007B99F0 + 0x14) == 0);
                    func_003B5660(iVar1, iVar2, 0, 0x80, 5, 0, *(u32 *)(g_007B99F0 + 0x14) != 0);
                }
            }
        }
        else {
            func_003B3A60(*(u32 *)(g_007B99F0 + 0x28), *(u32 *)(g_007B99F0 + 0x2C), *(u32 *)(g_007B99F0 + 0x30), 5, *(u32 *)(g_007B99F0 + 0x34), *(u32 *)(g_007B99F0 + 0x38), 0);
            if (*(u32 *)(g_007B99F0 + 0x4) == 2) {
                *(u32 *)(g_0056CCA4) = 6;
                *(u32 *)(g_0056CCA4 + 0x4) = 6;
                *(u32 *)(g_0056CCA4 + 0x8) = 6;
                *(u32 *)(g_0056CCA4 + 0xC) = 6;
                *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
                func_00146270(g_007B9A30, *(u32 *)(g_007B99F0 + 0x28) + 0x10, *(u32 *)(g_007B99F0 + 0x2C) + 0x10, 5, 0);
                *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x4) = 5;
                *(u32 *)(g_0056CCA4) = 5;
                *(u32 *)(g_0056CCA4 + 0xC) = 5;
                *(u32 *)(g_0056CCA4 + 0x8) = 5;
                if (*(u32 *)(g_007B99F0 + 0x8) == 1) {
                    iVar1 = *(u32 *)(g_007B99F0 + 0x20);
                    if (*(int *)(g_007B99F0 + 0x20) < 0) {
                        iVar1 = *(u32 *)(g_007B99F0 + 0x20) + 1;
                    }
                    iVar1 = *(u32 *)(g_007B99F0 + 0x18) + (iVar1 >> 1);
                    iVar2 = *(u32 *)(g_007B99F0 + 0x1C) + *(u32 *)(g_007B99F0 + 0x24) + -0x2C;
                    func_003B5660(iVar1 + -0x50, iVar2, 0, 0x80, 5, 1, *(u32 *)(g_007B99F0 + 0x14) == 0);
                    func_003B5660(iVar1, iVar2, 0, 0x80, 5, 0, *(u32 *)(g_007B99F0 + 0x14) != 0);
                }
            }
        }
    }
}

/* 0x0038A550, 0x80 bytes. */
int func_0038A550(u8 *param_1)
{
    int k = 0x24;
    u32 v;
    u8 *q = param_1 + *(int *)(param_1 + 0x68C) * 0x184 + 0x80;

    switch (*(int *)(param_1 + 8)) {
    default:
        v = *(u32 *)(q + 0x38);
        goto call;
    case 0x28:
        break;
    case 0x29:
        k = 0x25;
        break;
    case 0x2A:
        k = 0x26;
        break;
    }
    v = *(u32 *)(q + 0x38);
call:
    return func_00389D60(k, v) + 1;
}

/* 0x0038B830, 0x178 bytes. */
#pragma push
#pragma opt_propagation off
void func_0038B830(u8 *param_1)
{
    u32 *q;
    u32 *t;
    int k;
    int v;
    int w;

    q = (u32 *)(param_1 + *(int *)(param_1 + 0x68C) * 0x184 + 0x80);
    t = (u32 *)func_003DB900(6);
    k = 0x1E;
    *(u32 *)(g_007B9F30 + 0xC) = k;
    switch (*(int *)(param_1 + 0x690)) {
    case 0:
        *(u32 *)(g_007B9F30 + 0x8) = 0;
        *(u32 *)(g_007B9F30) = 0;
        w = PS2_ADDR(func_0030D7D0());
        func_00380E80(w, q[0], t[0], t[1]);
        break;
    case 1:
        *(u32 *)(g_007B9F30) = 1;
        v = *(int *)(g_007B9F30 + 0x8) + 1;
        *(int *)(g_007B9F30 + 0x8) = v;
        k = k < v ? k : v;
        w = PS2_ADDR(func_0030D7D0());
        func_00380EB0((float)k / 30.0f, w, q[0], t[0], t[1], q[1]);
        break;
    case 2:
        *(u32 *)(g_007B9F30) = 0;
        *(u32 *)(g_007B9F30 + 0x8) = k;
        w = PS2_ADDR(func_0030D7D0());
        func_00380EB0(1.0f, w, q[0], t[0], t[1], q[1]);
        break;
    }
}
#pragma pop

/* 0x003955A0, 0x110 bytes, matching. */
int func_003955A0(float param_1)
{
    u8 *o = func_00391250();
    u8 *b = o + 0x154;

    switch (*(int *)(o + 4)) {
    case 0:
#ifdef SW2E_PC
        func_00393680();
#else
        func_00393680(param_1);
#endif
        break;
    case 1:
        func_00393D30();
        func_003E9460(param_1);
        break;
    case 2:
        func_00394740();
        func_003E9460(param_1);
        break;
    case 3:
        func_00394960();
        func_003E9460(param_1);
        break;
    case 4:
        func_00394100();
        func_003E9460(param_1);
        break;
    }
    if (b[0x28] > 0) {
        b[0x28]--;
        if (b[0x28] == 0) {
            func_003E9690();
            func_003E9750(0);
        }
    }
    return 1;
}

/* 0x003E2C60, 0xD0 bytes, matching. */
typedef struct {
    u32 f[3];
} Tab3_3E2C60;

void func_003E2C60(int param_1)
{
    Tab3_3E2C60 chance;
    u32 k;

    chance = *(Tab3_3E2C60 *)g_0041D028;
    if (func_0035F440() == 0) {
        k = func_003E2EF0(param_1);
        if (k < 3 && (u32)func_0036F1E0(0, 0) < 2) {
            g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
            if ((g_7000015C >> 0x10 & 0xFFFF) % 100 < chance.f[k])
                func_0035D210();
        }
    }
}
/* MISSING ['0x41d028', '0x41d02c', '0x41d030'] */

/* 0x003F2030, 0x54 bytes, matching. */
int func_003F2030(void)
{
    int lVar1;
    u32 uStack_4;

    uStack_4 = 0;
    lVar1 = func_003F1A30(&uStack_4);
    if (((lVar1 == 0) && (lVar1 = func_003F1B50(&uStack_4), lVar1 == 0)) &&
          (lVar1 = func_003F1D40((u8 *)(&uStack_4)), lVar1 == 0)) {
        func_003F1F10(&uStack_4);
    }
    return uStack_4;
}
