/*
 * gen12_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

extern u8 g_007A2034[0x18];
#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#else
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_004124E0[0x80];
extern u8 g_0056CCA4[0x24];
extern u8 g_0056CCC8[0x4];
extern u8 g_005B4DF0[0x1];
extern u8 g_005B5030[0x1];
extern u8 g_00669F60[0x4];
extern u8 g_0068F0F8[0x8];
extern u8 g_00730DE0[0x4];
extern u8 g_00730E04[0x4];
extern u8 g_00730E14[0x4];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[0x4];
extern u8 g_00795054[0x4];
extern u8 g_007A22B8[];
extern u8 g_007BAE7C[];
extern u8 g_007BAE88[];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */
#define g_700001DC (*(int *)PS2_PTR(0x700001DC))   /* (scratchpad) */
#define g_7000088C (*(int *)PS2_PTR(0x7000088C))   /* (scratchpad) */
#define g_70000B98 (*(int *)PS2_PTR(0x70000B98))   /* (scratchpad) */

int func_001204B0();
void *func_00120928();

/* 0x001D1D10, 0x170 bytes. */
void func_001D1D10(u8 *param_1)
{
    int bVar1;
    int bVar3;
    u32 uVar2;

    uVar2 = *(u32 *)PS2_PTR((*(short *)(param_1 + 0x178) * 0xC0 + 0x6A3AE8));
    if ((((uVar2 & 0x200) == 0) && ((uVar2 & 2) != 0)) &&
          (-1 < (long long)*(char *)(param_1 + 0x19F) << 0x3F)) {
        if (((*(int *)(param_1 + 0x288) == 0) && (*(int *)(param_1 + 0x28C) == 0)) &&
              ((*(int *)(param_1 + 0x280) == 0 && (*(int *)(param_1 + 0x284) == 0)))) {
            bVar3 = false;
        }
        else {
            bVar3 = true;
        }
        if ((((!bVar3) && (-1 < (long long)*(char *)(param_1 + 0x19C) << 0x3A)) &&
                (((*(u32 *)g_00669F60 & 0x2800000) == 0 &&
                  ((-1 < (long long)(*(char *)g_005B4DF0) << 0x3F || (-1 < (long long)(*(char *)g_005B4DF0) << 0x3E)))))) &&
              ((-1 < (long long)(*(char *)g_005B5030) << 0x3F || (-1 < (long long)(*(char *)g_005B5030) << 0x3E)))) {
            bVar1 = *(u8 *)(param_1 + 0x19C);
            *(u8 *)(param_1 + 0x19C) = bVar1 & 0xF7;
            *(u8 *)(param_1 + 0x19C) = bVar1 & 0xF3;
            *(u16 *)(param_1 + 300) = 0;
            *(u16 *)(param_1 + 0x12E) = 0;
            func_001CEBC0(param_1);
        }
    }
}

/* 0x001DFA70, 0x1A8 bytes. */
void func_001DFA70(u32 *param_1)
{
    int bVar3;
    int iVar6;
    u8 * puVar1;
    u8 * puVar2;
    u32 * puVar7;
    int sStack_4 = 0;
    int uStack_2 = 0;
    u32 uVar4;
    u32 uVar5;

    puVar1 = (u8 *)PS2_PTR(param_1[4]);
    param_1[4] = (u32)PS2_ADDR((puVar1 + 1));
    puVar2 = (u8 *)PS2_PTR(param_1[5]);
    param_1[5] = (u32)PS2_ADDR((puVar2 + 1));
    uVar4 = func_001D6BD0((u32 *)(&uStack_2), (u32 *)PS2_PTR(param_1[3]), *puVar1, *puVar2);
    param_1[3] = uVar4;
    puVar1 = (u8 *)PS2_PTR(param_1[4]);
    param_1[4] = (u32)PS2_ADDR((puVar1 + 1));
    puVar2 = (u8 *)PS2_PTR(param_1[5]);
    param_1[5] = (u32)PS2_ADDR((puVar2 + 1));
    uVar4 = func_001D6BD0((u32 *)(&sStack_4), (u32 *)PS2_PTR(param_1[3]), *puVar1, *puVar2);
    param_1[3] = uVar4;
    if ((*param_1 & 0x10) == 0) {
        if (sStack_4 != 0) {
            *(u32 *)PS2_PTR((g_0045D3E0 * 0x174 + 0x730A88)) =
                      *(u32 *)PS2_PTR((g_0045D3E0 * 0x174 + 0x730A88)) | 1 << (uStack_2 & 0x1F);
        }
    }
    else {
        uVar4 = (u32)uStack_2;
        iVar6 = g_0045D3E0 * 0x38;
        if ((int)uVar4 < *(int *)(g_00730E14 + iVar6)) {
            bVar3 = *(int *)PS2_PTR((*(int *)(g_00730DE0 + iVar6) + uVar4 * 4)) != 0;
        }
        else {
            bVar3 = false;
        }
        if (bVar3) {
            uVar5 = *(u32 *)PS2_PTR((*(int *)(g_00730E04 + iVar6) + uVar4 * 4)) & 2;
        }
        else {
            uVar5 = 0;
        }
        if (uVar5 != 0) {
            if (sStack_4 == 0) {
                puVar7 = (u32 *)PS2_PTR((*(int *)(g_00730E04 + iVar6) + uVar4 * 4));
                *puVar7 = *puVar7 & 0xFFFFFFEF;
            }
            else {
                puVar7 = (u32 *)PS2_PTR((*(int *)(g_00730E04 + iVar6) + uVar4 * 4));
                *puVar7 = *puVar7 | 0x10;
            }
        }
    }
}

/* 0x001FE540, 0x110 bytes, matching. */
#pragma push
#pragma opt_strength_reduction off
void func_001FE540(int param_1)
{
    int i;
    int j;
    int k;
    u32 *rows;
    u32 *row;
    u32 *list;

    rows = (u32 *)((u8 *)PS2_PTR(0x70000C80) + g_7000088C * 0x70);
    for (k = 0; k < 5; k++) {
        if (((u8)(1 << k) & *((u8 *)PS2_PTR(0x70000000) + g_7000088C + 0xB98)) != 0) {
            list = (u32 *)PS2_PTR(g_700001DC);
            for (j = 0; j < 0x19; j++) {
                for (i = 0, row = &rows[j]; i < 0x19; i++) {
                    if ((1 << i & *row) != 0)
                        func_001FE3E0((u32 *)PS2_PTR(*list), k, param_1);
                    list++;
                }
            }
        }
    }
}
#pragma pop

/* 0x00299F60, 0x204 bytes. */
#pragma push
#pragma opt_propagation off
void func_00299F60(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    char buf[128];
    int yy;
    int off;
    int style;
    int i;
    int sel;

    i = 0;
    func_002C80A0(param_1, param_2, param_3, 0xc0, 0x18, 0x80, param_4);

#ifdef SW2E_PC
    style = 0;
#endif
    switch (i) {
    case 0:
        style = 3;
        break;
    case 1:
        style = 1;
        break;
    case 2:
        style = 4;
        break;
    }
    func_00120928(buf, func_00362A20(i));
    func_002C4C50(16.0f, buf, param_1 + 0x18, param_2 + 4, 0x90, param_4, 0, style);
    sel = param_5 & 0xFF;
    i = 0;
    off = 0;
    do {
        yy = param_2 + (off + 0x18);
        func_002C80A0(param_1 + 8, yy, param_3, 0xB0, 0x18, 0x80, param_4);
        if (i == sel)
            func_002C8500(param_1 + 8, yy, param_3, 0xB0, 0x18, 0x80, param_4);
        *(u32 *)(g_0056CCA4) = 6;
        *(u32 *)(g_0056CCA4 + 0x4) = 6;
        *(u32 *)(g_0056CCA4 + 0x8) = 6;
        *(u32 *)(g_0056CCA4 + 0xC) = 6;
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        func_00146B40((u8 *)func_003DD7B0(i), param_1 + 0x2E, yy + 3, 0x7A, 0x10, param_4, 0);
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x4) = 5;
        *(u32 *)(g_0056CCA4) = 5;
        *(u32 *)(g_0056CCA4 + 0xC) = 5;
        *(u32 *)(g_0056CCA4 + 0x8) = 5;
        i++;
        off += 0x18;
    } while (i < 5);
}
#pragma pop

/* 0x002B4E80, 0x758 bytes. */
void func_002B4E80(u8 *param_1, int *param_2, u16 *param_3, int param_4, int param_5, int param_6, int param_7)
{
    float fVar11;
    float fVar12;
    int iVar10;
    int iVar13;
    int iVar2;
    u8 * iVar3;
    u8 * iVar9;
    u32 uVar1;
    unsigned long long uVar4;
    unsigned long long uVar5;
    u32 uVar6;
    unsigned long long uVar7;
    unsigned long long uVar8;

    uVar6 = (*(u32 *)g_00795054 >> 1) + 1;
    uVar1 = param_4;
    if (uVar6 < param_4) {
        uVar1 = uVar6;
    }
    if (*(u32 *)g_00795054 < param_4 * 2 + 10) {
        *(u32 *)(g_00795054) = *(u32 *)(g_00795054) + 1;
    }
    if ((param_7 == 1) && ((int)(param_5 & 0xFF) < (int)param_4)) {
        func_002C6040(*(short *)param_3, param_2[(param_5 & 0xFF) * 3 + 1], ((short *)param_3)[2], 0x1C, param_6, 0x80);
    }
    uVar8 = 0;
    if (((uVar1 & 0xFF) != 0) && ((uVar1 & 0xFF) != 0)) {
        iVar10 = 0;
        do {
            if (uVar8 == (param_5 & 0xFF)) {
                fVar11 = 1.0f;
            }
            else {
                fVar11 = 0.675f;
            }
            fVar11 = fVar11 * 128.0f;
            if (2.1474836e+09f <= fVar11) {
                fVar11 = fVar11 - 2.1474836e+09f;
            }
            uVar7 = (long long)(int)fVar11 & 0xFF;
            if (param_2[2] == 0xF) {
                fVar12 = (float)*param_2;
                fVar11 = (((float)*param_2 - -258.0f) / 10.0f) * (float)(*(u32 *)g_00795054 - iVar10) + -258.0f;
                if (fVar11 < fVar12) {
                    iVar2 = *(int *)(param_1 + 8);
                }
                else {
                    iVar2 = *(int *)(param_1 + 8);
                    fVar11 = fVar12;
                }
                iVar13 = (int)fVar11;
                iVar9 = param_1 + iVar2 * *(int *)(param_1 + 0x68);
                iVar2 = PS2_ADDR(func_00106F10(iVar9));
                uVar4 = func_00104AC0(iVar9, 0x1D00, 2);
                uVar5 = func_00104D00(iVar9, 0x3FFC, 2);
                uVar4 = func_00106C50(uVar4, uVar5);
                uVar4 = PS2_ADDR(func_00105860(uVar4, 0));
                iVar9 = (u8 *)PS2_PTR((int)uVar4);
                *(unsigned long long *)(iVar9 + 0x20) = uVar7 << 0x10 | uVar7 | uVar7 << 8 | 0x3F80000080000000;
                *(unsigned long long *)(iVar9 + 0x28) = 0x80008;
                *(long long *)(iVar9 + 0x38) =
                          (long long)(int)((*(u16 *)((u8 *)PS2_PTR(iVar2) + 0x14) - 1) * 0x10 | 8) |
                          (long long)(int)((*(u16 *)((u8 *)PS2_PTR(iVar2) + 0x16) - 1) * 0x10 | 8) << 0x10;
                *(unsigned long long *)(iVar9 + 0x30) =
                          (long long)((iVar13 + 0x6C) * 0x10 + 0x7000) | (long long)(-0x40 / g_70000154 + 0x8000) << 0x10
                          | 0xFFFE00000000;
                *(unsigned long long *)(iVar9 + 0x40) =
                          (long long)(int)(((u32)*(u16 *)((u8 *)PS2_PTR(iVar2) + 0x14) + iVar13 + 0x6C) * 0x10 + 0x7000) |
                          (long long)((((int)((((*(u16 *)((u8 *)PS2_PTR(iVar2) + 0x16) + 0xBD) * 0x280) / 0x1E0) * 0x1C0) >> 9) *
                                          0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
                func_00105900((u8 *)PS2_PTR(uVar4), 2);
            }
            else {
                fVar12 = (float)*param_2;
                fVar11 = (((float)*param_2 - -168.0f) / 10.0f) * (float)(*(u32 *)g_00795054 - iVar10) + -168.0f;
                if (fVar12 <= fVar11) {
                    fVar11 = fVar12;
                }
                iVar13 = (int)fVar11;
            }
            iVar2 = PS2_ADDR(param_1 + *(int *)(param_1 + 8) * *(int *)(param_1 + 0x10 + param_2[2] * 8));
            iVar9 = func_00106F10((u8 *)PS2_PTR(iVar2));
            uVar4 = func_00104AC0((u8 *)PS2_PTR(iVar2), 0x1D00, param_6);
            uVar5 = func_00104D00((u8 *)PS2_PTR(iVar2), 0x3FFC, param_6);
            uVar4 = func_00106C50(uVar4, uVar5);
            uVar4 = PS2_ADDR(func_00105860(uVar4, 0));
            iVar3 = (u8 *)PS2_PTR((int)uVar4);
            *(unsigned long long *)(iVar3 + 0x20) = uVar7 << 0x10 | uVar7 | uVar7 << 8 | 0x3F80000080000000;
            *(unsigned long long *)(iVar3 + 0x28) = 0x80008;
            *(long long *)(iVar3 + 0x38) =
                      (long long)(int)((*(u16 *)(iVar9 + 0x14) - 1) * 0x10 | 8) |
                      (long long)(int)((*(u16 *)(iVar9 + 0x16) - 1) * 0x10 | 8) << 0x10;
            iVar2 = ((param_2[1] * 0x280) / 0x1E0) * 0x1C0;
            if (iVar2 < 0) {
                iVar2 = iVar2 + 0x1FF;
            }
            *(unsigned long long *)(iVar3 + 0x30) =
                      (long long)(iVar13 * 0x10 + 0x7000) |
                      (long long)(((iVar2 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
            iVar2 = ((int)(((u32)*(u16 *)(iVar9 + 0x16) + param_2[1]) * 0x280) / 0x1E0) * 0x1C0;
            if (iVar2 < 0) {
                iVar2 = iVar2 + 0x1FF;
            }
            *(unsigned long long *)(iVar3 + 0x40) =
                      (long long)(int)(((u32)*(u16 *)(iVar9 + 0x14) + iVar13) * 0x10 + 0x7000) |
                      (long long)(((iVar2 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
            func_00105900((u8 *)PS2_PTR(uVar4), param_6);
            uVar8 = (unsigned long long)((int)uVar8 + 1);
            param_2 = param_2 + 3;
            iVar10 = iVar10 + 2;
        } while ((long long)uVar8 < (long long)((unsigned long long)uVar1 & 0xFFFFFFFF000000FF));
    }
}

/* 0x002D2A80, 0x830 bytes. */
void func_002D2A80(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int aiStack_20[8];
    int iVar1;
    int iVar10;
    int iVar11;
    int iVar4;
    int iVar7;
    int iVar8;
    int iVar9;
    int * piVar12;
    int * piVar13;
    int * piVar2;
    unsigned long long uVar3;
    unsigned long long uVar5;
    unsigned long long uVar6;

    uVar3 = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F61);
    aiStack_20[0] = PS2_ADDR(func_00105860(uVar3, 0));
    uVar3 = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F61);
    iVar10 = 1;
    piVar12 = aiStack_20;
    *(unsigned long long *)PS2_PTR((aiStack_20[0] + 0x18)) = uVar3;
    do {
        piVar12 = piVar12 + 1;
        uVar3 = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F61);
        iVar1 = PS2_ADDR(func_00105860(uVar3, 0));
        *piVar12 = iVar1;
        uVar3 = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F61);
        iVar10 = iVar10 + 1;
        *(unsigned long long *)PS2_PTR((*piVar12 + 0x18)) = uVar3;
    } while (iVar10 < 8);
    iVar7 = (int)param_5 * 0x20;
    piVar12 = (int *)(g_004124E0 + iVar7);
    iVar10 = *piVar12;
    iVar1 = *(int *)((g_004124E0 + 0x4) + iVar7);
    *(unsigned long long *)PS2_PTR((aiStack_20[0] + 0x20)) = 0x3F80000080808080;
    *(unsigned long long *)PS2_PTR((aiStack_20[0] + 0x28)) = 0x81988;
    iVar8 = (int)param_1;
    *(unsigned long long *)PS2_PTR((aiStack_20[0] + 0x38)) = 0x5F819F8;
    uVar5 = (unsigned long long)((iVar8 + 0x200) * 0x10 + 0x7000);
    iVar4 = (((param_2 + iVar10) * 0x280) / 0x1E0) * 0x1C0;
    if (iVar4 < 0) {
        iVar4 = iVar4 + 0x1FF;
    }
    uVar6 = (unsigned long long)(iVar8 * 0x10 + 0x7000);
    *(unsigned long long *)PS2_PTR((aiStack_20[0] + 0x30)) =
              uVar5 | (long long)(((iVar4 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 |
              0xFFFE00000000;
    iVar10 = (((iVar1 + param_2 + iVar10) * 0x280) / 0x1E0) * 0x1C0;
    if (iVar10 < 0) {
        iVar10 = iVar10 + 0x1FF;
    }
    iVar1 = 1;
    piVar2 = (int *)((g_004124E0 + 0x8) + iVar7);
    piVar13 = aiStack_20;
    *(unsigned long long *)PS2_PTR((aiStack_20[0] + 0x40)) =
              uVar6 | (long long)(((iVar10 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 |
              0xFFFE00000000;
    do {
        piVar13 = piVar13 + 1;
        iVar10 = *piVar2;
        iVar4 = piVar2[1];
        iVar9 = *piVar13;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = 0x3F80000080808080;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x28) = 0x1D480608;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x38) = 0x1D780678;
        iVar11 = (((param_2 + iVar10) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar11 < 0) {
            iVar11 = iVar11 + 0x1FF;
        }
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x30) =
                  uVar5 | (long long)(((iVar11 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 |
                  0xFFFE00000000;
        iVar10 = (((iVar4 + param_2 + iVar10) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar10 < 0) {
            iVar10 = iVar10 + 0x1FF;
        }
        iVar1 = iVar1 + 1;
        piVar2 = piVar2 + 2;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x40) =
                  uVar6 | (long long)(((iVar10 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 |
                  0xFFFE00000000;
    } while (iVar1 < 4);
    iVar10 = 0;
    piVar2 = aiStack_20;
    uVar5 = (unsigned long long)((iVar8 + 0x1B0) * 0x10 + 0x7000);
    piVar13 = piVar12;
    do {
        iVar1 = piVar13[4];
        iVar4 = piVar2[4];
        *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x20) = 0x3F80000080808080;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x28) = 0x1D480008;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x38) = 0x1D7805F8;
        iVar9 = (((param_2 + iVar1 + 0x1C) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar9 < 0) {
            iVar9 = iVar9 + 0x1FF;
        }
        *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x30) =
                  (long long)((iVar8 + 0x210) * 0x10 + 0x7000) |
                  (long long)(((iVar9 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
        iVar1 = (((param_2 + iVar1 + 0x30) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar1 < 0) {
            iVar1 = iVar1 + 0x1FF;
        }
        iVar9 = piVar2[5];
        *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x40) =
                  uVar5 | (long long)(((iVar1 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 |
                  0xFFFE00000000;
        iVar1 = piVar13[4];
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = 0x3F80000080808080;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x28) = 0x1D480608;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x38) = 0x1D780678;
        iVar4 = (((param_2 + iVar1 + 0x1C) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar4 < 0) {
            iVar4 = iVar4 + 0x1FF;
        }
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x30) =
                  uVar5 | (long long)(((iVar4 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 |
                  0xFFFE00000000;
        iVar1 = (((param_2 + iVar1 + 0x30) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar1 < 0) {
            iVar1 = iVar1 + 0x1FF;
        }
        iVar10 = iVar10 + 1;
        piVar13 = piVar13 + 2;
        piVar2 = piVar2 + 2;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x40) =
                  uVar6 | (long long)(((iVar1 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10 |
                  0xFFFE00000000;
    } while (iVar10 < 2);
    iVar10 = 0;
    piVar13 = aiStack_20;
    do {
        func_00105900((u8 *)PS2_PTR(*piVar13), param_4);
        iVar10 = iVar10 + 1;
        piVar13 = piVar13 + 1;
    } while (iVar10 < 8);
    if (param_5 < 2) {
        func_002D2790(param_1, param_2 + *piVar12 + *(int *)((g_004124E0 + 0x4) + iVar7) + -0x28, 0, 0x200, 0x28,
                                  (int *)PS2_PTR(0x4421E0), 0, 0x33);
    }
    else if (param_5 == 2) {
        func_002D2790(param_1, param_2 + *(u32 *)(g_004124E0 + 0x48) + *(u32 *)(g_004124E0 + 0x4C) + -0x28, 0, 0x200, 0x28, (int *)PS2_PTR(0x4421E4), 0, 0x33)
        ;
    }
    else if (param_5 == 3) {
        func_002D2790(param_1, param_2 + *(u32 *)(g_004124E0 + 0x70) + *(u32 *)(g_004124E0 + 0x74) + -0x28, 0, 0x200, 0x28, (int *)PS2_PTR(0x4421E8), 0, 0x33)
        ;
        func_002D2790(param_1, param_2 + *(u32 *)(g_004124E0 + 0x78) + *(u32 *)(g_004124E0 + 0x7C) + -0x28, 0, 0x200, 0x28, (int *)PS2_PTR(0x4421E8), 0, 0x33)
        ;
    }
}
/* MISSING ['0x412528', '0x41252c', '0x412550', '0x412554', '0x412558', '0x41255c'] */

/* 0x002EE610, 0x548 bytes, matching. */
void func_002EE610(int param_1, int sel)
{
    u8 *list;
    u8 alpha;
    u8 n;
    int i;

    list = func_003BD290();
    *(u32 *)(g_007A22B8 + 4) = func_001AE550(1.0f, g_007A2034, 0, &alpha, 0);
    n = (*(u32 *)g_007A22B8 >> 1) + 1 < 10 ? (*(u32 *)g_007A22B8 >> 1) + 1 : 10;
    if (*(u32 *)g_007A22B8 < 0x1E) {
        *(u32 *)(g_007A22B8 + 4) = 1;
        *(u32 *)g_007A22B8 = *(u32 *)g_007A22B8 + 1;
    } else {
        *(u32 *)(g_007A22B8 + 4) = 0;
    }
    if (func_002ED150() == 0)
        func_002C6040(-0x3C, (u8)sel * 0x1C + 0x3E, 0x100, 0x1C, 3, 0x80);
    for (i = 0; i < n; i++) {
        u8 *pack = (u8 *)PS2_PTR(*(int *)(list + 0x30));
        u8 *img = pack + *(int *)(pack + 8) * *(int *)(pack + 0xD0);
        u8 *t = func_00106F10(img);
        u8 *s;
        unsigned long long tex0;
        u8 g;
        float f, x;
        int xi, yy;

        f = func_002ED150() == 0 && i == (u8)sel ? 1.0f : 0.675f;
        g = (u8)(f * 128.0f);
        x = ((float)*(u16 *)(t + 0x14) + 16.0f) / 10.0f * (float)(*(u32 *)g_007A22B8 - i * 2)
            + ((float)(int)-(u32)*(u16 *)(t + 0x14) + 0.0f);
        xi = (int)(16.0f > x ? x : 16.0f);
        if (((int *)list)[i] != 0)
            alpha = 0x80;
        else
            alpha = 0x50;
        tex0 = func_00104AC0(img, 0x1D00, 3);
        tex0 = func_00106C50(tex0, func_00104D00(img, 0x3FFC, 3));
        s = func_00105860(tex0, 0);
        *(unsigned long long *)(s + 0x20) = (unsigned long long)alpha << 24 | ((unsigned long long)g << 16 | ((unsigned long long)g | (unsigned long long)g << 8)) | 0x3F80000000000000ULL;
        *(unsigned long long *)(s + 0x28) = (unsigned long long)(long long)(i * 0x18 << 4 | 8) << 16 | 8;
        *(unsigned long long *)(s + 0x38) = (unsigned long long)(long long)((*(u16 *)(t + 0x14) - 1) * 0x10 | 8)
                                          | (unsigned long long)(long long)((i * 0x18 + 0x17) << 4 | 8) << 16;
        yy = (i * 0x1C + 0x40) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        *(unsigned long long *)(s + 0x30) = (unsigned long long)(long long)(xi * 0x10 + 0x7000)
            | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
            | 0xFFFE00000000ULL;
        yy = (i * 0x1C + 0x58) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        {
            int xx = (*(u16 *)(t + 0x14) + xi) * 0x10 + 0x7000;

            *(unsigned long long *)(s + 0x40) = (unsigned long long)(long long)xx
                | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
                | 0xFFFE00000000ULL;
        }
        func_00105900(s, 3);
    }
}

/* 0x002EEB60, 0x520 bytes, matching. */
void func_002EEB60(int param_1, int sel)
{
    u8 *list;
    u8 alpha;
    u8 n;
    int i;

    list = func_003BD290();
    *(u32 *)(g_007A22B8 + 4) = func_001AE550(1.0f, g_007A2034, 0, &alpha, 0);
    n = (*(u32 *)g_007A22B8 >> 1) + 1 < 3 ? (*(u32 *)g_007A22B8 >> 1) + 1 : 3;
    if (*(u32 *)g_007A22B8 < 0x10) {
        *(u32 *)(g_007A22B8 + 4) = 1;
        *(u32 *)g_007A22B8 = *(u32 *)g_007A22B8 + 1;
    } else {
        *(u32 *)(g_007A22B8 + 4) = 0;
    }
    if (func_002ED150() == 0)
        func_002C6040(-0x3C, (u8)sel * 0x1C + 0x3E, 0x100, 0x1C, 3, 0x80);
    for (i = 0; i < n; i++) {
        u8 *pack = (u8 *)PS2_PTR(*(int *)(list + 0x30));
        u8 *img = pack + *(int *)(pack + 8) * *(int *)(pack + 0xD8);
        u8 *t = func_00106F10(img);
        u8 *s;
        unsigned long long tex0;
        u8 g;
        float f, x;
        int xi, yy;

        f = func_002ED150() == 0 && i == (u8)sel ? 1.0f : 0.675f;
        g = (u8)(f * 128.0f);
        x = ((float)*(u16 *)(t + 0x14) + 16.0f) / 10.0f * (float)(*(u32 *)g_007A22B8 - i * 2)
            + ((float)(int)-(u32)*(u16 *)(t + 0x14) + 0.0f);
        xi = (int)(16.0f > x ? x : 16.0f);
        tex0 = func_00104AC0(img, 0x1D00, 3);
        tex0 = func_00106C50(tex0, func_00104D00(img, 0x3FFC, 3));
        s = func_00105860(tex0, 0);
        *(unsigned long long *)(s + 0x20) = (unsigned long long)alpha << 24 | ((unsigned long long)g << 16 | ((unsigned long long)g | (unsigned long long)g << 8)) | 0x3F80000000000000ULL;
        *(unsigned long long *)(s + 0x28) = (unsigned long long)(long long)(i * 0x18 << 4 | 8) << 16 | 8;
        *(unsigned long long *)(s + 0x38) = (unsigned long long)(long long)((*(u16 *)(t + 0x14) - 1) * 0x10 | 8)
                                          | (unsigned long long)(long long)((i * 0x18 + 0x17) << 4 | 8) << 16;
        yy = (i * 0x1C + 0x40) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        *(unsigned long long *)(s + 0x30) = (unsigned long long)(long long)(xi * 0x10 + 0x7000)
            | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
            | 0xFFFE00000000ULL;
        yy = (i * 0x1C + 0x58) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
        {
            int xx = (*(u16 *)(t + 0x14) + xi) * 0x10 + 0x7000;

            *(unsigned long long *)(s + 0x40) = (unsigned long long)(long long)xx
                | (unsigned long long)(long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16
                | 0xFFFE00000000ULL;
        }
        func_00105900(s, 3);
    }
}

/* 0x0037FB60, 0x1F0 bytes, matching. */
extern char g_00459558[];
void func_0037FB60(int param_1, int x, int y, int param_4, int param_5)
{
    char buf[32];

    func_002C7310(x, y, 0, 0xC0, 0xA0, 0x80, 1);
    func_002C4C50(20.0f, func_002F8DE0(param_4), x + 0x10, y + 0x10, 0xA0, 1, 0, 6);
    func_003B5970(x + 0x14, y + 0x78, 0, 0x98, 0x18, 0x80, 1);
    func_001ABEA0((u8 *)PS2_PTR(param_1), 300, x + 0x1E, y + 0x79, 0, 0x38, 0x14, 0, 0, 0x38, 0x14, 0x80, 1, 0);
    func_001204B0(buf, g_00459558, param_5);
    TEXT_AT(16.0f, buf, x + 0x60, y + 0x7C, 1, 0, 6);
    *(u32 *)(g_0056CCA4) = 6;
    *(u32 *)(g_0056CCA4 + 0x4) = 6;
    *(u32 *)(g_0056CCA4 + 0x8) = 6;
    *(u32 *)(g_0056CCA4 + 0xC) = 6;
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    func_00146270((u8 *)func_00372650(), x + 0x78, y + 0x7C, 1, 0);
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    *(u32 *)(g_0056CCA4) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    func_00382690(x + 0x40, y + 0x2A, 0, 0x40, 0x48, 1, func_002F8F20(param_4));
}

/* Whether k is a valid officer index (0x0 .. 0x19E); inlined in 0x003876C0. */
static inline int officer_ok_003876C0(int k)
{
    return k >= 0 && k < 0x19F;
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
/* 0x003876C0, 0x348 bytes. */
void func_003876C0(int param_1, u32 *param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
    int i;
    int k;
    int y;
    int f;
    int py;
    int by;
    int x;
    int bx;

    py = param_4;
    i = 0;
    do {
        k = *param_2;
        if (i == param_7)
            func_002C8500(param_3, py, param_5, 0xC4, 0x1A, 0x80, param_6);
        else
            func_002C80A0(param_3, py, param_5, 0xC4, 0x1A, 0x80, param_6);
        bx = param_3 + 0x12;
        by = py - 2;
        if (i == 0)
            func_001ABEA0((u8 *)PS2_PTR(param_1), 0x51, bx, by, param_5, 0x28, 0x18, 0, 0, 0x28, 0x18, 0x80, param_6, 0);
        else if (i < 4)
            func_001ABEA0((u8 *)PS2_PTR(param_1), 0x51, bx, by, param_5, 0x28, 0x18, 0, 0x30, 0x28, 0x18, 0x80, param_6, 0);
        else
            func_001ABEA0((u8 *)PS2_PTR(param_1), 0x51, bx, by, param_5, 0x28, 0x18, 0, 0x48, 0x28, 0x18, 0x80, param_6, 0);
        if (officer_ok_003876C0(k)) {
            x = param_3 + 0x3A;
            *(u32 *)(g_0056CCA4) = 6;
            *(u32 *)(g_0056CCA4 + 0x4) = 6;
            *(u32 *)(g_0056CCA4 + 0x8) = 6;
            *(u32 *)(g_0056CCA4 + 0xC) = 6;
            *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
            func_00146B40((u8 *)func_002F2890(k), x, py, 0x7A, 0x10, param_6, 0);
            *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x4) = 5;
            *(u32 *)(g_0056CCA4) = 5;
            *(u32 *)(g_0056CCA4 + 0xC) = 5;
            *(u32 *)(g_0056CCA4 + 0x8) = 5;
            y = py + 0xE;
            func_001A85D0((float)func_002F3770(k) / (float)func_002F38F0(k), 0, 1.0f, x, y, param_5, 2, 0,
                          0x60, 1);
        }
        param_2++;
        py += 0x1E;
    } while (++i < 7);
    if (param_7 == 7) {
        f = 1;
        func_002C6040(param_3 - 0x2E, 0x122, 0x100, 0x1C, f, 0x80);
    } else {
        f = 0;
    }
    func_003B4740(param_3 + 0xE, 0x124, 0, 1, f, (param_8 != 0) ^ 1);
}
#pragma pop
/* 0x003AECD0, 0xF0 bytes, matching. */
extern char g_0045B520[];
void func_003AECD0(void)
{
    char buf[8];
    int box[6];
    int v;
    int x;

    func_003DC180(9, 0, box);
    x = box[0];
    func_002C7310(x, 0xD6, 0, 0xA2, 0x20, 0x80, 1);
    func_001ABEA0((u8 *)func_0030D7D0(), 0x11E, x + 0x10, 0xDE, 0, 0x50, 0x10, 0, 0, 0x50, 0x10, 0x80, 1, 0);
    v = *(int *)g_007BAE88;
    v = v < 6 ? v : 6;
    func_001204B0(buf, g_0045B520, v);
    func_002C5020(14.0f, buf, x + 0x8A, 0xE0, 1, 0, 6);
}

/* 0x003AEDC0, 0x168 bytes, matching. */
extern u8 g_007BAE70[];
void func_003AEDC0(void)
{
    char buf[8];
    int box[6];
    int x;
    int k;
    u32 *p;

    func_003DC180(9, 1, box);
    x = box[0];
    func_002C7310(x, 0xF8, 0, 0xA2, 0x38, 0x80, 1);
    func_001ABEA0((u8 *)func_0030D7D0(), 0x11E, x + 0x10, 0x100, 0, 0x50, 0x10, 0, 0x10, 0x50, 0x10, 0x80, 1, 0);
    func_001204B0(buf, g_0045B520, *(int *)(g_007BAE7C + 4) - (*(int *)g_007BAE7C + 1));
    func_002C5020(14.0f, buf, x + 0x8A, 0x101, 1, 0, 6);
    k = *(int *)g_007BAE7C + 1;
    if (k < *(int *)(g_007BAE7C + 4)) {
        x += 0x10;
        p = (u32 *)(g_007BAE70 + k * 4);
        do {
            func_00382690(x, 0x112, 0, 0x14, 0x16, 1, p[9]);
            k++;
            x += 0x16;
            p++;
        } while (k < *(int *)(g_007BAE7C + 4));
    }
}

/* Officer ids of the table (0x19F of them) and the special ones from 0x190. */
static inline int id_ok(int i)
{
    return i >= 0 && i < 0x19F;
}

static inline int id_special(int i)
{
    return i >= 0x190 && i < 0x19F;
}

/* 0x003F0020, 0x60C bytes, matching. */
extern char g_0045C990[];
void func_003F0020(int param_1, int id, int mode, int row, int alt)
{
    u8 buf[16];
    int y;
    int v;
    int ok;
    int t;
    int w;
    int ok2;

    if (param_1 == 0 || !id_ok(id))
        return;
    y = row * 0x20 + 0x62;
    if (alt != 0)
        func_002C7A30(0, y, 0, 0x200, 0x1C, 0x80, 1);
    else
        func_002C7310(0, y, 0, 0x200, 0x1C, 0x80, 1);
    if (id_special(id) || (!id_special(id) && func_003A0040(id) != 0))
        func_003B5930(0x10, y + 6, 0, 1);
    t = y + 6;
    *(u32 *)(g_0056CCA4) = 6;
    *(u32 *)(g_0056CCA4 + 0x4) = 6;
    *(u32 *)(g_0056CCA4 + 0x8) = 6;
    *(u32 *)(g_0056CCA4 + 0xC) = 6;
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    func_00146B40((u8 *)func_002F2890(id), 0x20, y + 6, 0x7A, 0x10, 1, 0);
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    *(u32 *)(g_0056CCA4) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    if (mode == 0) {
        v = func_002F5CC0(id);
        ok = 0;
        if (v < 0)
            ;
        else if (v < func_0030AB90())
            ok = 1;
        if (ok)
            func_002C4C50(16.0f, func_0030ABF0(v), 0xA0, t, 0x48, 1, 0, 6);
        w = func_002F4080(id);
        t = y + 6;
        ok2 = 0;
        if (w < 0)
            ;
        else if (w < func_0030AB90())
            ok2 = 1;
        if (ok2)
            func_002C4C50(16.0f, func_002F8DB0(w), 0xF0, t, 0x48, 1, 0, 6);
        t = y + 4;
        func_003B5070(func_002F4660(id), 0x140, t, 0, 1);
        t = y + 3;
        func_003EF980(param_1, func_002F3770(id), func_002F38F0(id), 0x168, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F3770(id) / (float)func_002F38F0(id), 0, 1.0f, 0x168, t, 0, 2, 0, 0x58, 1);
        func_001204B0(buf, g_0045C990, func_002F41E0(id) + 1);
        func_002C5020(16.0f, (char *)buf, 0x1E8, y + 6, 1, 0, 6);
    } else {
        int i, x;

        t = y + 3;
        func_003EFB90(param_1, func_002F39F0(id), 0xB8, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F39F0(id) / 350.0f, 0, 1.0f, 0xA0, t, 0, 6, 0, 0x30, 1);
        t = y + 3;
        func_003EFB90(param_1, func_002F4C40(id), 0xF6, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F4C40(id) / 350.0f, 0, 1.0f, 0xDE, t, 0, 7, 0, 0x30, 1);
        t = y + 3;
        func_003EFB90(param_1, func_002F4DD0(id), 0x134, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F4DD0(id) / 250.0f, 0, 1.0f, 0x11C, t, 0, 8, 0, 0x30, 1);
        t = y + 3;
        func_003EFB90(param_1, func_002F4F60(id), 0x172, t, 0, 1);
        t = y + 0xF;
        func_001A85D0((float)func_002F4F60(id) / 250.0f, 0, 1.0f, 0x15A, t, 0, 9, 0, 0x30, 1);
        if (id == func_00327870()) {
            t = y + 4;
            for (i = 0, x = 0x198; i < 4; i++, x += 0x16)
                func_003B5300(i, x, t, 0, 1);
        } else {
            t = y + 4;
            func_003B5300(func_002F5AA0(id), 0x198, t, 0, 1);
        }
    }
}

/* 0x002ED150, 0xC bytes, matching. The word at 0x007A22BC (1 once func_002ED190 has set the screen up). */
int func_002ED150(void)
{
    return *(int *)PS2_PTR(0x007A22BC);
}
