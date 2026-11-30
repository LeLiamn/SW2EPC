/*
 * gen_380000.c - small functions between 0x00380000 and 0x00400000, generated from Ghidra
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
typedef unsigned long long u64;

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00389B40   /* the original callers here see it this way */
#endif
#ifdef SW2E_PC
#define SW2E_OWN_PROTO_func_00389490   /* (PC: called through table 0x00417670 with a pointer) */
#define SW2E_OWN_PROTO_func_00389CD0
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#ifndef SW2E_PC
int func_00389B40();
#endif
int func_003DA1B0();
int func_003A3420();

#include "sw2e_draw.h"

extern u8 g_00799A20[0x18];
extern u8 g_007B4E60[0x18];
extern u8 g_007B9EA0[0x18];
extern u8 g_007B9F44[0x18];
extern u8 g_007BACB8[0x18];
extern u8 g_007BC0C0[0x18];
extern u8 g_007BC0F0[0x18];
#define true 1
#define false 0

extern u8 g_00417650[0x4];
extern u8 g_00418EF0[0x21];
extern u8 g_0041C080[0x4];
extern u8 g_0041C0C0[0x4];
extern u8 g_0041C0E0[0x44];
extern u8 g_00428138[0x4];
extern u8 g_00459720[0xE];
extern u8 g_00459B60[0x8];
extern u8 g_00459C10[0x10];
extern u8 g_00459EF0[0x4];
extern u8 g_0045A830[0x10B];
extern u8 g_0045A894[0x20];
extern u8 g_0045A8B0[0x8C];
extern u8 g_0045AD90[0x4];
extern u8 g_0045C5C0[0x3C];
extern u8 g_0045D7DC[0x8];
extern u8 g_0050074C[0x1A];
extern u8 g_005BA6A0[0x4];
extern u8 g_00669D60[0x10];
extern u8 g_00669DB8[0x4];
extern u8 g_00669DEC[0x4C];
extern u8 g_00669F9C[0x8];
extern u8 g_0068F0F8[0x8];
extern u8 g_00799A24[0x24];
extern u8 g_007B9E58[0x10];
extern u8 g_007B9F40[0x4];
extern u8 g_007BA5CC[0x14];
extern u8 g_007BA8B0[0x10];
extern u8 g_007BA8B8[0x10];
extern u8 g_007BA8BC[0x18];
extern u8 g_007BA8C4[0x4];
extern u8 g_007BAC20[0x1C];
extern u8 g_007BAC24[0x18];
extern u8 g_007BAC34[0x8];
extern u8 g_007BAC38[0x4];
extern u8 g_007BAC40[0x10];
extern u8 g_007BACB4[0x13C];
extern u8 g_007BACC4[0x12C];
extern u8 g_007BADC4[0x4];
extern u8 g_007BADC8[0x28];
extern u8 g_007BAE70[0x24];
extern u8 g_007BAE74[0x4];
extern u8 g_007BAE78[0x8];
extern u8 g_007BAE7C[0x14];
extern u8 g_007BAE88[0x4];
extern u8 g_007BC120[0x10];
extern u8 g_007BEAD0[0xC];
extern u8 g_007BFDD8[0xC];
extern int g_0045D1C8;   /* (small data) */
extern int g_0045D7D4;   /* (small data) */
extern int g_0045D7D8;   /* (small data) */
extern int g_0045D824;   /* (small data) */
extern u32 g_7000015C;   /* (scratchpad) */

int func_0011EB80();
int func_001204B0();
int func_00120928();
int func_0021A630();
int func_002F7D90();
int func_00374250();
int func_0037FD50();
int func_00380E80();
int func_0039A630();
int func_0039AD50();
int func_0039D930();
int func_0039EFB0();
int func_003A9B00();
int func_003AB200();
int func_003D4500();

/* 0x003821E0, 0x12C bytes. */
void func_003821E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int iVar1;
    int iVar2;
    int iVar3;

    func_002C7310(param_3, param_4, 0, 0xE4, param_6 * 0x18 + 0x20, 0x80, 1);
    iVar3 = (int)param_3;
    iVar1 = (int)param_4;
    func_003B5E10(0, iVar3 + 0x3A, iVar1 + 7, 0, 0x80, 1);
    func_003B5E10(1, iVar3 + 0x84, iVar1 + 7, 0, 0x80, 1);
    func_003B5E10(2, iVar3 + 0xA8, iVar1 + 7, 0, 0x80, 1);
    iVar3 = 0;
    if (0 < param_6) {
        iVar2 = 0;
        do {
            func_003820C0(param_1, param_3, iVar2 + 0x18 + iVar1, *(u8 *)PS2_PTR((param_5 + iVar3)),
                                      param_2 == iVar3);
            iVar3 = iVar3 + 1;
            iVar2 = iVar2 + 0x18;
        } while (iVar3 < param_6);
    }
}

/* 0x003835D0, 0x3C bytes, matching. */
void func_003835D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    func_001ABE40((u8 *)PS2_PTR(param_1), param_6, param_2, param_3, 0, 0xD8, 0x90, param_5, param_4, 0);
}

/* 0x00384870, 0x178 bytes. */
void func_00384870(int param_1, int param_2)
{
    int lVar3;
    u32 * puVar4;
    unsigned long long uVar1;
    unsigned long long uVar2;

    puVar4 = (u32 *)PS2_PTR(param_1);
    if ((*puVar4 & 0x40) != 0) {
        uVar1 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
        func_00105230((u8 *)PS2_PTR(uVar1), 1);
    }
    if (g_0045D1C8 == 1) {
        uVar1 = func_00104AC0((u8 *)PS2_PTR(puVar4[0xC]), 0x1320, param_2);
    }
    else {
        uVar1 = func_00104AC0((u8 *)PS2_PTR(puVar4[0xC]), 0x1D00, param_2);
    }
    uVar2 = func_00104D00((u8 *)PS2_PTR(puVar4[0xC]), 0x3FFC, param_2);
    uVar1 = func_00106C50(uVar1, uVar2);
    uVar2 = PS2_ADDR(func_00105B40(uVar1, 1));
    lVar3 = func_00384060(uVar2, param_1, 0);
    if (lVar3 != 0) {
        func_00105BE0((u8 *)PS2_PTR(uVar2), 1);
    }
    if ((*puVar4 & 4) != 0) {
        uVar1 = PS2_ADDR(func_00105B40(uVar1, 1));
        lVar3 = func_00384060(uVar1, param_1, 1);
        if (lVar3 != 0) {
            func_00105BE0((u8 *)PS2_PTR(uVar1), 1);
        }
    }
    if ((*puVar4 & 0x40) != 0) {
        uVar1 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x8000000044;
        *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
        func_00105230((u8 *)PS2_PTR(uVar1), 1);
    }
}

/* 0x003849F0, 0x3C bytes, matching. */
void func_003849F0(void)
{
    int iVar1;
    int uVar2;

    iVar1 = PS2_ADDR(func_00365450());
    uVar2 = PS2_ADDR(func_00365470());
    func_00383C40(iVar1 + 0x13C, 0, (unsigned char *)PS2_PTR(uVar2), 0x1C);
}

/* 0x00387AC0, 0xB0 bytes, matching. */
void func_00387AC0(void)
{
    u16 * puVar1;

    puVar1 = (u16 *)func_00365460();
    func_002C5AC0(1.0f, g_00799A20, 0, 0x40, 0, 1);
    *(u8 *)(puVar1 + 10) = 0;
    *puVar1 = 0x100;
    puVar1[1] = 0xD0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0x100;
    puVar1[5] = 0xD0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    *(u8 *)(puVar1 + 9) = 0;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x13)) = 0;
    *(u8 *)(puVar1 + 8) = 0;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x11)) = 0;
    puVar1[4] = 0;
    puVar1[5] = 0x60;
    puVar1[6] = 0x200;
    puVar1[7] = 0xE0;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x11)) = 0x80;
    *(u8 *)(puVar1 + 9) = 10;
}

/* 0x00387B70, 0x48 bytes, matching. */
void func_00387B70(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_00365460());
    *(u8 *)PS2_PTR((iVar1 + 0x14)) = 2;
    *(u16 *)PS2_PTR((iVar1 + 8)) = 0x100;
    *(u16 *)PS2_PTR((iVar1 + 10)) = 0xD0;
    *(u16 *)PS2_PTR((iVar1 + 0xC)) = 0;
    *(u16 *)PS2_PTR((iVar1 + 0xE)) = 0;
    *(u8 *)PS2_PTR((iVar1 + 0x11)) = 0;
    *(u8 *)PS2_PTR((iVar1 + 0x12)) = 10;
}

/* 0x003889B0, 0x200 bytes. */
void func_003889B0(int *param_1, int param_2, int param_3)
{
    int iVar3;
    int iVar4;
    int iVar6;
    int iVar7;
    int uVar1;
    int uVar2;
    u32 uVar5;
    u32 uVar8;

    iVar7 = 0;
    uVar8 = 0;
    iVar4 = (u32)(*(u8 *)g_007B9E58) * 0x18;
    iVar3 = *(int *)((g_00459720 + 0x4) + iVar4);
    uVar1 = *(u16 *)((g_00459720 + 0x8) + iVar4);
    uVar2 = *(u16 *)((g_00459720 + 0xA) + iVar4);
    if (0 < iVar3) {
        iVar4 = 0x58;
        do {
            if ((int)uVar8 < param_2) {
                iVar7 = iVar7 - *param_1;
            }
            uVar5 = *(u32 *)(g_00459720 + (u32)(*(u8 *)g_007B9E58) * 0x18);
            iVar6 = iVar4;
            if ((*(u8 *)g_007B9E58 == 0) && (4 < (int)uVar8)) {
                iVar6 = iVar4 + 8;
            }
            if (((*(u8 *)g_007B9E58 == 0) || (*(u8 *)g_007B9E58 == 3)) && (uVar8 == iVar3 - 1U)) {
                iVar6 = 0x130;
            }
            if ((*(u8 *)g_007B9E58 == 3) && (3 < (int)uVar8)) {
                uVar5 = 0;
            }
            if ((*(u8 *)g_007B9E58 == 0) && (uVar8 == 3)) {
                uVar5 = 2;
            }
            if ((param_3 != 0) && (*(u8 *)(g_007B9E58 + 0x1) == uVar8)) {
                func_002C6040(iVar7 + -0x3C, iVar6 + -4, 0x100, 0x20, 1, 0x80);
            }
            func_00388340(iVar7 + 0x10, iVar6, 0, uVar1, uVar2, uVar8, uVar5,
                                      param_3 != 0 && *(u8 *)(g_007B9E58 + 0x1) == uVar8);
            uVar8 = uVar8 + 1;
            param_1 = param_1 + 1;
            iVar4 = iVar4 + 0x1A;
        } while ((int)uVar8 < iVar3);
    }
}

/* 0x00389490, 0x11C bytes. */
#ifdef SW2E_PC
int func_00389490(u8 *param_1_pc)              /* (called through table 0x00417670 with a PC pointer) */
{
    int param_1 = PS2_ADDR(param_1_pc);
#else
int func_00389490(int param_1)
{
#endif
    int iVar1;
    int iVar3;
    int lVar2;
    u32 * puVar4;

    iVar3 = param_1 + *(int *)PS2_PTR((param_1 + 0x68C)) * 0x184;
    puVar4 = (u32 *)PS2_PTR((iVar3 + 0x80));
    if (*(int *)PS2_PTR((param_1 + 0x690)) == 1) {
        lVar2 = func_0030E1F0();
        if (lVar2 == 2) {
            func_0030E100();
        }
    }
    else if (*(int *)PS2_PTR((param_1 + 0x690)) == 0) {
        iVar1 = *(int *)PS2_PTR((param_1 + 8));
        if (iVar1 == 0x39) {
            func_0030E140(0x2B, *puVar4, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF);
        }
        else if (iVar1 == 0x35) {
            if (*(int *)PS2_PTR((iVar3 + 0x8C)) == 0) {
                func_0030E140(0x2C, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF);
            }
            else {
                func_0030E140(0x3D, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF);
            }
        }
        else if (iVar1 == 0x34) {
            func_0030E140(0x1E, *puVar4, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF);
        }
    }
    return 0;
}

/* 0x00389A50, 0x70 bytes. */
int func_00389A50(int param_1, int param_2)
{
    int iVar1;

    if (param_1 == 0x24) {
        iVar1 = param_2 * 0xC + 0x4597B0;
    }
    else if (param_1 == 0x25) {
        iVar1 = param_2 * 0xC + 0x4597F0;
    }
    else {
        iVar1 = param_2 * 0xC + 0x459830;
    }
    return iVar1;
}

/* 0x00389CD0, 0x48 bytes, matching. */
#ifdef SW2E_PC
int func_00389CD0(u8 *param_1_pc)              /* (called through table 0x00417670 with a PC pointer) */
{
    int param_1 = PS2_ADDR(param_1_pc);
#else
int func_00389CD0(int param_1)
{
#endif
#ifdef SW2E_PC
    func_00389B40(*(u32 *)PS2_PTR((param_1 + 8)), *(u32 *)PS2_PTR((param_1 + 0x690)),
                              (u8 *)PS2_PTR(param_1 + *(int *)PS2_PTR((param_1 + 0x68C)) * 0x184 + 0x80));
#else
    func_00389B40(*(u32 *)PS2_PTR((param_1 + 8)), *(u32 *)PS2_PTR((param_1 + 0x690)),
                              param_1 + *(int *)PS2_PTR((param_1 + 0x68C)) * 0x184 + 0x80);
#endif
    return 0;
}

/* 0x00389D20, 0x34 bytes, matching. */
int func_00389D20(int param_1)
{
    u32 uVar1;

    if (param_1 == 0x28) {
        uVar1 = 99;
    }
    else if (param_1 == 0x29) {
        uVar1 = 0x6B;
    }
    else {
        uVar1 = 0x5E;
    }
    return uVar1;
}

/* 0x00389D90, 0x4C bytes, matching. */
int func_00389D90(int param_1)
{
    int iVar1;

    iVar1 = *(int *)PS2_PTR((param_1 + *(int *)PS2_PTR((param_1 + 0x68C)) * 0x184 + 0xB8));
    if (iVar1 < 4) {
        iVar1 = iVar1 * 2 + 6;
    }
    else {
        iVar1 = (iVar1 + -4) * 2 + 0xF;
    }
    return iVar1;
}

/* 0x00389DE0, 0x54 bytes, matching. */
int func_00389DE0(int param_1, int param_2)
{
    int iVar1;
    int iVar2;

    iVar1 = 0;
    iVar2 = param_1 + *(int *)PS2_PTR((param_1 + 0x68C)) * 0x184 + 0x80;
    do {
        if (param_2 == *(int *)PS2_PTR((iVar2 + 0x18))) {
            return iVar1;
        }
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 4;
    } while (iVar1 < 8);
    return -1;
}

/* 0x00389F90, 0x78 bytes, matching. */
int func_00389F90(int param_1, int param_2, int *param_3)
{
    int iVar1;

    if (param_1 == 0x28) {
        iVar1 = 0x33;
    }
    else if (param_1 == 0x29) {
        iVar1 = 0x36;
    }
    else {
        iVar1 = 0x39;
    }
    if (param_2 < 4) {
        *param_3 = (int)param_2;
    }
    else if (param_2 < 6) {
        iVar1 = iVar1 + 1;
        *param_3 = (int)param_2 + -4;
    }
    else {
        iVar1 = iVar1 + 2;
        *param_3 = -1;
    }
    *param_3 = *param_3 + 1;
    return iVar1;
}

/* 0x0038B560, 0x58 bytes. */
void func_0038B560(int param_1, u32 *param_2)
{
    u32 uVar1;

    uVar1 = func_002F39F0(param_1);
    *param_2 = uVar1;
    uVar1 = func_002F4C40(param_1);
    param_2[1] = uVar1;
    uVar1 = func_002F4DD0(param_1);
    param_2[2] = uVar1;
    uVar1 = func_002F4F60(param_1);
    param_2[3] = uVar1;
}

/* 0x0038BE90, 0x28 bytes, matching. */
void func_0038BE90(int param_1)
{
    func_00118AC0((u32 *)(g_007B9EA0), (u8 *)PS2_PTR(param_1), 0x24);
}

/* 0x0038BEC0, 0x10C bytes. */
void func_0038BEC0(int param_1)
{
    int iVar1;
    int iVar4;
    u32 * puVar2;
    int uVar3;
    int uVar5;

    iVar1 = *(int *)PS2_PTR((param_1 + 0x68C));
    puVar2 = (u32 *)func_003DB900(0xB);
    iVar4 = *(int *)PS2_PTR((param_1 + 8));
    if (iVar4 == 0x27) {
        iVar4 = *(int *)PS2_PTR((param_1 + iVar1 * 0x184 + 0x98));
    }
    if (iVar4 == 0x24) {
        uVar5 = 0x152;
    }
    else if (iVar4 == 0x25) {
        uVar5 = 0x153;
    }
    else {
        uVar5 = 0x154;
    }
    if (*(int *)PS2_PTR((param_1 + 0x690)) == 2) {
        uVar3 = PS2_ADDR(func_0030D7D0());
        func_003835D0(uVar3, *puVar2, puVar2[1], 1, puVar2[4], uVar5);
    }
    else if (*(int *)PS2_PTR((param_1 + 0x690)) == 1) {
        uVar3 = PS2_ADDR(func_0030D7D0());
        func_003835D0(uVar3, *puVar2, puVar2[1], 1, puVar2[4], uVar5);
    }
}

/* 0x0038C6F0, 0x58 bytes. */
void func_0038C6F0(void)
{
    int uVar1;

    *(u32 *)(g_007B9F40) = 0;
    *(u32 *)(g_007BA5CC) = 0;
    *(u32 *)(g_007BA5CC + 0x4) = 0;
    *(u32 *)(g_007BA5CC + 0x8) = 0;
    *(u32 *)(g_007BA5CC + 0xC) = 0;
    *(u32 *)(g_007BA5CC + 0x10) = 0;
    uVar1 = func_00327D50();
    func_00315510(g_007B9F44, uVar1);
}

/* 0x0038C750, 0x64 bytes. */
void func_0038C750(u32 *param_1)
{
    int iVar2;
    u32 * puVar3;
    u32 uVar1;

    iVar2 = 0xD1;
    puVar3 = (u32 *)PS2_PTR(0x7B9F44);
    do {
        iVar2 = iVar2 + -1;
        uVar1 = param_1[1];
        *puVar3 = *param_1;
        param_1 = param_1 + 2;
        puVar3[1] = uVar1;
        puVar3 = puVar3 + 2;
    } while (0 < iVar2);
    *(u32 *)(g_007BA5CC) = 0;
    *(u32 *)(g_007BA5CC + 0x4) = 0;
    *(u32 *)(g_007B9F40) = 1;
    *(u32 *)(g_007BA5CC + 0xC) = 0;
    *(u32 *)(g_007BA5CC + 0x10) = 0;
    *(u32 *)(g_007BA5CC + 0x8) = 0;
}

/* 0x0038C7D0, 0x28 bytes. */
void func_0038C7D0(int param_1)
{
    *(u32 *)(g_007B9F40) = (u32)param_1;
    if (param_1 == 0) {
        func_003A9610();
    }
}

/* 0x0038D040, 0x28 bytes. */
int func_0038D040(int param_1, int param_2, int param_3)
{
    return *(u16 *)PS2_PTR((param_3 * 2 + param_2 * 0x10 + param_1 * 0x20 + 0x417730));
}

/* 0x0038D070, 0x28 bytes. */
int func_0038D070(int param_1, int param_2, int param_3)
{
    return *(u32 *)PS2_PTR((param_3 * 4 + param_2 * 0x20 + param_1 * 0x40 + 0x417AF0));
}

/* 0x0038D0A0, 0x20 bytes. Entry `k` of row `r` of table 0x00418270 (2 per row). */
int func_0038D0A0(int r, int k)
{
    return *(int *)PS2_PTR(k * 4 + r * 8 + 0x418270);
}

/* 0x0038D0C0, 0x28 bytes. */
int func_0038D0C0(int param_1, int param_2, int param_3)
{
    return *(u32 *)PS2_PTR((param_3 * 4 + param_2 * 0x20 + param_1 * 0x40 + 0x418360));
}

/* 0x0038D0F0, 0x2C bytes. */
void func_0038D0F0(void)
{
    int iVar2;
    u16 * puVar1;
    int uVar3;
    int uVar4;

    uVar4 = 0x1E;
    puVar1 = (u16 *)PS2_PTR(func_0038D030());
    *puVar1 = uVar4;
    uVar3 = 3;
    iVar2 = func_0038D030();
    *(u8 *)PS2_PTR((iVar2 + 2)) = uVar3;
}

/* 0x0038D120, 0x20 bytes. */
void func_0038D120(int v)
{
    *(u8 *)PS2_PTR(func_0038D030() + 2) = v;
}

/* 0x0038D140, 0x20 bytes. */
u32 func_0038D140(void)
{
    return *(u8 *)PS2_PTR(func_0038D030() + 2);
}

/* 0x0038D160, 0x20 bytes. */
int func_0038D160(void)
{
    return PS2_ADDR(func_00390940()) + 0x2C04;
}

/* 0x0038D260, 0x4C bytes. */
void func_0038D260(int param_1)
{
    int iVar1;

    iVar1 = func_0038D160();
    *(u32 *)PS2_PTR((iVar1 + 4)) = 1;
    *(u32 *)PS2_PTR((iVar1 + 8)) = (u32)(*(int *)PS2_PTR((iVar1 + 0x24)) == 0);
    if (param_1 != 0) {
        *(u8 *)PS2_PTR((iVar1 + 0x20)) = 3;
    }
}

/* 0x0038D2B0, 0x24 bytes. */
void func_0038D2B0(void)
{
    *(int *)PS2_PTR(func_0038D160()) = 2;
}

/* 0x0038D2E0, 0x4C bytes, matching. */
void func_0038D2E0(void)
{
    int iVar1;
    int lVar2;

    iVar1 = func_0038D160();
    lVar2 = func_003A28B0(0);
    *(u32 *)PS2_PTR((iVar1 + 0x24)) = (u32)(lVar2 != 0);
    *(u32 *)PS2_PTR((iVar1 + 0x28)) = 1;
    *(u32 *)PS2_PTR((iVar1 + 0x2C)) = 1;
    func_0038D2B0();
    func_0038D260(1);
}

/* 0x0038D340, 0x8E0 bytes. */
void func_0038D340(void)
{
    int iVar2;
    int iVar5;
    int lVar8;
    int * piVar3;
    int sVar1;
    int uVar10;
    u32 uVar11;
    u32 uVar12;
    u32 uVar4;
    int uVar6;
    int uVar7;
    int uVar9;

    iVar2 = PS2_ADDR(func_00390940());
    piVar3 = (int *)PS2_PTR(func_0038D160());
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar9 = 0;
    }
    else {
        uVar9 = *(u16 *)g_0050074C;
    }
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar10 = 0;
    }
    else {
        uVar10 = *(u16 *)(g_0050074C + 0x2);
    }
    if (((char)piVar3[8] != 0) && ((char)piVar3[8] != 2)) {
        if ((uVar9 & 0x40) == 0) {
            if ((uVar9 & 0x10) == 0) {
                if ((uVar9 & 0x800) == 0) {
                    if ((uVar9 & 0x4000) == 0) {
                        if ((uVar10 & 0x4000) == 0) {
                            if ((uVar9 & 0x1000) == 0) {
                                if ((uVar10 & 0x1000) == 0) {
                                    if ((uVar9 & 0x8000) == 0) {
                                        if ((uVar10 & 0x8000) == 0) {
                                            if ((uVar9 & 0x2000) == 0) {
                                                if ((uVar10 & 0x2000) != 0) {
                                                    if (*piVar3 == 1) {
                                                        if (piVar3[1] < 2) {
                                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                            piVar3[1] = piVar3[1] + 1;
                                                        }
                                                    }
                                                    else if ((*piVar3 == 0) && (piVar3[2] < 1)) {
                                                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                        piVar3[2] = piVar3[2] + 1;
                                                    }
                                                }
                                            }
                                            else if (*piVar3 == 1) {
                                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                if (piVar3[1] < 2) {
                                                    piVar3[1] = piVar3[1] + 1;
                                                }
                                                else {
                                                    piVar3[1] = 0;
                                                }
                                            }
                                            else if (*piVar3 == 0) {
                                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                if (piVar3[2] < 1) {
                                                    piVar3[2] = piVar3[2] + 1;
                                                }
                                                else {
                                                    piVar3[2] = 0;
                                                }
                                            }
                                        }
                                        else if (*piVar3 == 1) {
                                            if (0 < piVar3[1]) {
                                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                piVar3[1] = piVar3[1] + -1;
                                            }
                                        }
                                        else if ((*piVar3 == 0) && (0 < piVar3[2])) {
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                            piVar3[2] = piVar3[2] + -1;
                                        }
                                    }
                                    else if (*piVar3 == 1) {
                                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        if (piVar3[1] < 1) {
                                            piVar3[1] = 2;
                                        }
                                        else {
                                            piVar3[1] = piVar3[1] + -1;
                                        }
                                    }
                                    else if (*piVar3 == 0) {
                                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        if (piVar3[2] < 1) {
                                            piVar3[2] = 1;
                                        }
                                        else {
                                            piVar3[2] = piVar3[2] + -1;
                                        }
                                    }
                                }
                                else {
                                    iVar2 = *piVar3;
                                    if (0 < iVar2) {
                                        *piVar3 = iVar2 + -1;
                                        if (piVar3[iVar2 + 8] == 0) {
                                            *piVar3 = iVar2;
                                        }
                                        else {
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        }
                                    }
                                }
                            }
                            else {
                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                iVar2 = *piVar3;
                                if (iVar2 < 1) {
                                    *piVar3 = 2;
                                }
                                else {
                                    *piVar3 = iVar2 + -1;
                                    if (piVar3[iVar2 + 8] == 0) {
                                        *piVar3 = 2;
                                    }
                                }
                            }
                        }
                        else if (*piVar3 < 2) {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            *piVar3 = *piVar3 + 1;
                        }
                    }
                    else {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        if (*piVar3 < 2) {
                            *piVar3 = (*piVar3 + 1) % 3;
                        }
                        else if (piVar3[9] == 0) {
                            *piVar3 = 1;
                        }
                        else {
                            *piVar3 = 0;
                        }
                    }
                }
                else {
                    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    func_0038D260(0);
                }
            }
            else {
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(u32 *)PS2_PTR((iVar2 + 0x8E6C)) = 4;
                func_00376100(1, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF);
            }
        }
        else if (*piVar3 == 2) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00376100(10, *(int *)PS2_PTR((iVar2 + 0x14)) + 0xC, 0xFFFFFFFFFFFFFFFF);
            func_003622F0(1, 8);
            func_003635F0();
            uVar12 = 0;
            do {
                uVar11 = 0;
                do {
                    uVar6 = func_003623B0();
                    sVar1 = func_0038D040(uVar6, uVar12, uVar11);
                    uVar6 = func_003623B0();
                    uVar6 = func_0038D070(uVar6, uVar12, uVar11);
                    uVar4 = func_003635F0();
                    func_003620B0(uVar12 != uVar4, uVar11, sVar1);
                    if (sVar1 == 0x19F) {
                        uVar6 = 0;
                    }
                    uVar4 = func_003635F0();
                    func_00362220(uVar12 != uVar4, uVar11, uVar6);
                    uVar4 = func_003635F0();
                    uVar6 = func_003623B0();
                    uVar6 = func_0038D0C0(uVar6, uVar12, uVar11);
                    func_00362840(uVar12 != uVar4, uVar11, uVar6);
                    func_003621B0(uVar12, uVar11, 10000);
                    uVar11 = uVar11 + 1;
                } while (uVar11 < 8);
                uVar12 = uVar12 + 1;
            } while (uVar12 < 2);
            func_0038D120(piVar3[1]);
            func_00362B00(1);
            func_00362B00(2);
            func_00362B00(3);
            iVar2 = piVar3[1];
            uVar6 = 2;
            if (iVar2 == 2) {
                uVar6 = 3;
            }
            else if ((iVar2 != 1) && (iVar2 == 0)) {
                uVar6 = 1;
            }
            func_00362AD0(uVar6);
            uVar12 = 0;
            do {
                uVar6 = func_0038D140();
                uVar7 = func_00363620(uVar12);
                iVar2 = func_0038D180(uVar6, uVar7);
                uVar11 = 0;
                do {
                    uVar6 = func_003623B0();
                    uVar7 = func_00363620(uVar12);
                    iVar5 = func_0038D070(uVar6, uVar7, uVar11);
                    iVar5 = (iVar5 * iVar2) / 10;
                    if (10000 < iVar5) {
                        iVar5 = 10000;
                    }
                    lVar8 = func_003620E0(uVar12, uVar11);
                    if (lVar8 == 0x19F) {
                        iVar5 = 0;
                    }
                    func_00362220(uVar12, uVar11, iVar5);
                    uVar11 = uVar11 + 1;
                } while (uVar11 < 8);
                uVar12 = uVar12 + 1;
            } while (uVar12 < 2);
            if (piVar3[2] == 0) {
                func_00362AD0(0);
                iVar2 = 0;
                do {
                    uVar6 = func_003A12F0(iVar2);
                    func_00328A00(iVar2, uVar6);
                    iVar2 = iVar2 + 1;
                } while (iVar2 < 0x1C);
            }
            else {
                func_00362B00(0);
                iVar2 = 0;
                do {
                    func_00328A00(iVar2, 0);
                    iVar2 = iVar2 + 1;
                } while (iVar2 < 0x1C);
            }
            func_0030CD60();
            iVar2 = PS2_ADDR(func_00390940());
            func_0030CF50((u8 *)PS2_PTR(*(u32 *)PS2_PTR((iVar2 + 0x8EC0))));
            uVar6 = func_00362B60(0);
            func_0036D230(uVar6);
            uVar12 = 0;
            do {
                uVar11 = func_00362160(uVar12, 0);
                sVar1 = *(short *)PS2_PTR((*(u32 *)g_005BA6A0 + (uVar11 & 0xFFFF) * 0x2C));
                if ((sVar1 == 0x18) || (sVar1 == 0x2D2)) {
                    sVar1 = 0x17;
                }
                func_00362990(uVar12, sVar1);
                uVar12 = uVar12 + 1;
            } while (uVar12 < 2);
            func_0038E7C0(1);
        }
    }
}

/* 0x0038DF90, 0x64 bytes, matching. */
void func_0038DF90(void)
{
    u32 * puVar1;

    puVar1 = (u32 *)PS2_PTR(func_0038DC40());
    *puVar1 = 0;
    puVar1[6] = 0;
    puVar1[1] = 1;
    puVar1[7] = 1;
    puVar1[2] = 2;
    puVar1[8] = 2;
    puVar1[3] = 3;
    puVar1[9] = 3;
    puVar1[4] = 4;
    puVar1[10] = 4;
    puVar1[5] = 0;
    puVar1[0x10] = 0;
    puVar1[0x187C] = 0;
    func_0038DE60();
}

/* 0x0038DC40, 0x20 bytes. */
int func_0038DC40(void)
{
    return PS2_ADDR(func_00390940()) + 0x2C70;
}

/* 0x0038DC60, 0x20 bytes. */
int func_0038DC60(void)
{
    return PS2_ADDR(func_00390940()) + 0x2C34;
}

/* 0x0038E000, 0x1C bytes. */
int func_0038E000(void)
{
    return func_0038DC40();
}

/* 0x0038E710, 0x1C bytes. */
void func_0038E710(void)
{
    func_003DA1B0();
}

/* 0x0038E730, 0x20 bytes. */
int func_0038E730(void)
{
    return PS2_ADDR(func_00390940()) + 0x2C34;
}

/* 0x0038E750, 0x20 bytes. */
int func_0038E750(void)
{
    return PS2_ADDR(func_00390940()) + 0x2C70;
}

/* 0x0038E770, 0x1C bytes. */
int func_0038E770(void)
{
    return PS2_ADDR(func_00390940());
}

/* 0x0038E790, 0x30 bytes. */
void func_0038E790(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_00390940());
    *(u32 *)PS2_PTR((iVar1 + 0x8E6C)) = 8;
    func_003DA750();
}

/* 0x0038E7C0, 0x58 bytes. */
void func_0038E7C0(int param_1)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_00390940());
    if (param_1 == 0) {
        *(u32 *)PS2_PTR((iVar1 + 0x8E6C)) = 7;
    }
    else {
        *(u32 *)PS2_PTR((iVar1 + 0x8E6C)) = 6;
    }
    func_003BE6B0();
}

/* 0x0038E820, 0x60 bytes. */
void func_0038E820(void)
{
    int iVar1;
    int iVar2;

    iVar2 = PS2_ADDR(func_00390940());
    iVar1 = *(int *)PS2_PTR((iVar2 + 0x8E64));
    *(int *)PS2_PTR((iVar2 + 0x8E6C)) = iVar1;
    if (iVar1 == 6) {
        func_0038E7C0(1);
    }
    else if (iVar1 == 7) {
        func_0038E7C0(0);
    }
}

/* 0x0038E940, 0x3A4 bytes. */
int func_0038E940(int param_1, int param_2)
{
    int bVar1;
    int iVar10;
    int iVar11;
    int iVar12;
    int iVar2;
    int iVar3;
    int iVar5;
    int lVar8;
    int lVar9;
    int * piVar13;
    u32 uVar4;
    int uVar6;
    int uVar7;

    iVar2 = func_0038E730();
    iVar3 = func_0038E750();
    *(u32 *)PS2_PTR((iVar3 + 0x5B6C)) = 0;
    *(u32 *)PS2_PTR((iVar3 + 0x61EC)) = 0;
    if (param_2 == 0) {
        iVar12 = *(int *)PS2_PTR((iVar3 + 0x4E68));
        iVar11 = 400;
        piVar13 = (int *)PS2_PTR((iVar2 + param_1 * 4 + 0x30));
        do {
            lVar8 = func_0039E650(iVar11 + -400);
            if (lVar8 != 0) {
                iVar2 = 0;
                while( true ) {
                    if (param_1 == 1) {
                        bVar1 = iVar2 < 2;
                    }
                    else {
                        bVar1 = iVar2 < 1;
                    }
                    if (!bVar1) break;
                    iVar10 = 0;
                    do {
                        iVar5 = func_003620E0(iVar2, iVar10);
                        if ((iVar11 == iVar5) && ((param_1 != iVar2 || (*piVar13 != iVar10)))) {
                            iVar5 = *(int *)PS2_PTR((iVar3 + 0x5B6C));
                            iVar12 = iVar12 + -1;
                            *(int *)PS2_PTR((iVar3 + 0x5B6C)) = iVar5 + 1;
                            *(int *)PS2_PTR((iVar3 + iVar5 * 4 + 0x54F0)) = iVar11;
                        }
                        iVar10 = iVar10 + 1;
                    } while (iVar10 < 8);
                    iVar2 = iVar2 + 1;
                }
            }
            iVar11 = iVar11 + 1;
        } while (iVar11 < 0x19F);
        iVar2 = 0;
        while( true ) {
            if (param_1 == 1) {
                bVar1 = iVar2 < 2;
            }
            else {
                bVar1 = iVar2 < 1;
            }
            if (!bVar1) break;
            iVar11 = 0;
            do {
                uVar6 = func_003623B0();
                uVar7 = func_00363620(iVar2);
                uVar4 = func_0038D040(uVar6, uVar7, iVar11);
                uVar4 = uVar4 & 0xFFFF;
                if ((uVar4 != 0x19F) && (lVar8 = func_003A0040(uVar4), lVar8 == 0)) {
                    iVar10 = *(int *)PS2_PTR((iVar3 + 0x61EC));
                    iVar12 = iVar12 + 1;
                    *(int *)PS2_PTR((iVar3 + 0x61EC)) = iVar10 + 1;
                    *(u32 *)PS2_PTR((iVar3 + iVar10 * 4 + 0x5B70)) = uVar4;
                }
                lVar8 = func_003620E0(iVar2, iVar11);
                if ((lVar8 != 0x19F) &&
                      (((lVar8 < 400 || (0x19E < lVar8)) &&
                        (lVar9 = func_003620E0(param_1, *piVar13), lVar8 != lVar9)))) {
                    iVar10 = *(int *)PS2_PTR((iVar3 + 0x5B6C));
                    iVar12 = iVar12 + -1;
                    *(int *)PS2_PTR((iVar3 + 0x5B6C)) = iVar10 + 1;
                    *(int *)PS2_PTR((iVar3 + iVar10 * 4 + 0x54F0)) = (int)lVar8;
                }
                iVar11 = iVar11 + 1;
            } while (iVar11 < 8);
            iVar2 = iVar2 + 1;
        }
    }
    else {
        iVar12 = *(int *)PS2_PTR((iVar3 + 0x54EC));
        iVar11 = 0;
        while( true ) {
            if (param_1 == 1) {
                bVar1 = iVar11 < 2;
            }
            else {
                bVar1 = iVar11 < 1;
            }
            if (!bVar1) break;
            iVar10 = 0;
            do {
                uVar6 = func_003623B0();
                uVar7 = func_00363620(iVar11);
                uVar4 = func_0038D040(uVar6, uVar7, iVar10);
                uVar4 = uVar4 & 0xFFFF;
                if (((uVar4 != 0x19F) && (0x1B < uVar4)) && (lVar8 = func_003A0040(uVar4), lVar8 == 0)) {
                    iVar5 = *(int *)PS2_PTR((iVar3 + 0x61EC));
                    iVar12 = iVar12 + 1;
                    *(int *)PS2_PTR((iVar3 + 0x61EC)) = iVar5 + 1;
                    *(u32 *)PS2_PTR((iVar3 + iVar5 * 4 + 0x5B70)) = uVar4;
                }
                lVar8 = func_003620E0(iVar11, iVar10);
                if (((lVar8 != 0x19F) && ((lVar8 < 400 || (0x19E < lVar8)))) &&
                      (lVar9 = func_003620E0(param_1, *(u32 *)PS2_PTR((iVar2 + param_1 * 4 + 0x30))),
                      lVar8 != lVar9)) {
                    if (0x1B < lVar8) {
                        iVar12 = iVar12 + -1;
                    }
                    iVar5 = *(int *)PS2_PTR((iVar3 + 0x5B6C));
                    *(int *)PS2_PTR((iVar3 + 0x5B6C)) = iVar5 + 1;
                    *(int *)PS2_PTR((iVar3 + iVar5 * 4 + 0x54F0)) = (int)lVar8;
                }
                iVar10 = iVar10 + 1;
            } while (iVar10 < 8);
            iVar11 = iVar11 + 1;
        }
    }
    return 0 < iVar12;
}

/* 0x0038ECF0, 0x80 bytes, matching. */
void func_0038ECF0(void)
{
    int iVar1;

    iVar1 = func_0038E730();
    *(u32 *)PS2_PTR((iVar1 + 0x30)) = 0;
    *(u32 *)PS2_PTR((iVar1 + 0x34)) = 0;
    *(u16 *)PS2_PTR((iVar1 + 0x14)) = 0x172;
    *(u16 *)PS2_PTR((iVar1 + 0x16)) = 0x1C;
    *(u16 *)PS2_PTR((iVar1 + 0x18)) = 0x80;
    *(u16 *)PS2_PTR((iVar1 + 0x1A)) = 0x18;
    *(u16 *)PS2_PTR((iVar1 + 0x1C)) = 0x172;
    *(u16 *)PS2_PTR((iVar1 + 0x1E)) = 0x1C;
    *(u16 *)PS2_PTR((iVar1 + 0x20)) = 0x80;
    *(u16 *)PS2_PTR((iVar1 + 0x22)) = 0x18;
    *(u8 *)PS2_PTR((iVar1 + 0x26)) = 0;
    *(u8 *)PS2_PTR((iVar1 + 0x27)) = 0;
    *(u8 *)PS2_PTR((iVar1 + 0x24)) = 0x80;
    *(u8 *)PS2_PTR((iVar1 + 0x25)) = 0x80;
    *(u16 *)PS2_PTR((iVar1 + 0x1C)) = 0x172;
    *(u16 *)PS2_PTR((iVar1 + 0x1E)) = 0x1C;
    *(u16 *)PS2_PTR((iVar1 + 0x20)) = 0x80;
    *(u16 *)PS2_PTR((iVar1 + 0x22)) = 0x18;
    *(u8 *)PS2_PTR((iVar1 + 0x25)) = 0x80;
    *(u8 *)PS2_PTR((iVar1 + 0x26)) = 0;
    *(u8 *)PS2_PTR((iVar1 + 0x28)) = 0;
}

/* 0x0038F6F0, 0x48 bytes. */
void func_0038F6F0(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_00390940());
    func_0038F5E0();
    func_00383C40(iVar1 + 0x8E84, 0, (unsigned char *)PS2_PTR(*(u32 *)PS2_PTR((iVar1 + 0x8EBC))), 0x47);
}

/* 0x0038FA80, 0x38 bytes. */
void func_0038FA80(int param_1, int param_2)
{
    if (param_2 == 0) {
        *(u8 *)PS2_PTR((param_1 + 0x7BA5E0)) = 0;
    }
    else {
        *(u8 *)PS2_PTR((param_1 + 0x7BA5E0)) = 1;
    }
}

/* 0x0038FAC0, 0x50 bytes. */
int func_0038FAC0(int param_1)
{
    int iVar1;

    iVar1 = func_0038FB10();
    if (param_1 < 0) {
        param_1 = *(int *)PS2_PTR((iVar1 + 0x94)) + param_1;
    }
    else if (*(int *)PS2_PTR((iVar1 + 0x94)) <= param_1) {
        param_1 = param_1 - *(int *)PS2_PTR((iVar1 + 0x94));
    }
    return param_1;
}

/* 0x0038FB30, 0x94 bytes. */
void func_0038FB30(void)
{
    int iVar1;
    int iVar3;
    int * piVar2;

    piVar2 = (int *)PS2_PTR(func_0038FB10());
    iVar1 = piVar2[piVar2[*piVar2 + 7] + 0xAE3];
    iVar3 = func_001020C0();
    if (iVar3 % 5 == 0) {
        piVar2[0x56] = piVar2[0x56] + -1;
    }
    if (piVar2[0x56] + iVar1 * 0x14 < 0x1E) {
        piVar2[0x56] = 0x7A;
    }
}

/* 0x003907B0, 0x184 bytes. */
void func_003907B0(void)
{
    int iVar1;
    int iVar2;
    int iVar3;

    *(u32 *)(g_0045D7DC + 0x4) = PS2_ADDR(func_001026D0(1, 0x80, 0, 1, 0, 0, (char *)PS2_PTR(0x459A30), 0x42));
    func_00102960(1);
    iVar2 = 0;
    iVar1 = 0;
    *(u32 *)(g_0045D7DC) = *(u32 *)(g_0045D7DC + 0x4);
    do {
        iVar2 = iVar2 + 8;
        *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 4)) = *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 4)) + (*(u32 *)(g_0045D7DC));
        *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 8)) = *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 8)) + (*(u32 *)(g_0045D7DC));
        *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0xC)) = *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0xC)) + (*(u32 *)(g_0045D7DC));
        *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x10)) = *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x10)) + (*(u32 *)(g_0045D7DC));
        *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x14)) = *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x14)) + (*(u32 *)(g_0045D7DC));
        *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x18)) = *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x18)) + (*(u32 *)(g_0045D7DC));
        *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x1C)) = *(int *)PS2_PTR(((*(u32 *)(g_0045D7DC)) + iVar1 + 0x1C)) + (*(u32 *)(g_0045D7DC));
        iVar3 = *(u32 *)g_0045D7DC + iVar1;
        iVar1 = iVar1 + 0x20;
        *(int *)PS2_PTR((iVar3 + 0x20)) = *(int *)PS2_PTR((iVar3 + 0x20)) + (*(u32 *)(g_0045D7DC));
    } while (iVar2 < 0x156);
    iVar2 = iVar2 * 4;
    *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 4)) = *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 4)) + (*(u32 *)(g_0045D7DC));
    *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 8)) = *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 8)) + (*(u32 *)(g_0045D7DC));
    *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0xC)) = *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0xC)) + (*(u32 *)(g_0045D7DC));
    *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0x10)) = *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0x10)) + (*(u32 *)(g_0045D7DC));
    *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0x14)) = *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0x14)) + (*(u32 *)(g_0045D7DC));
    *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0x18)) = *(int *)PS2_PTR((iVar2 + (*(u32 *)(g_0045D7DC)) + 0x18)) + (*(u32 *)(g_0045D7DC));
}
/* MISSING ['0x45d7dc', '0x45d7e0'] */

/* 0x00391390, 0x128 bytes. */
void func_00391390(int param_1)
{
    int iVar3;
    int iVar4;
    u32 * puVar1;
    u32 * puVar2;

    puVar1 = (u32 *)func_00391250();
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xC] = 0;
    puVar1[0xD] = param_1;
    *(u16 *)(puVar1 + 0x51) = 0;
    puVar1[0x25] = 0x40;
    *(u16 *)(puVar1 + 0x26) = 0;
    *(u16 *)(puVar1 + 0x26) = 0;
    *(u16 *)(puVar1 + 0x52) = 0;
    *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x14A)) = 0;
    *(u16 *)(puVar1 + 0x53) = 0;
    *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x14E)) = 0;
    puVar1[0x54] = 5;
    puVar1[0x60] = 0;
    *(u16 *)(puVar1 + 0x71) = 0;
    puVar1[5] = 0x7F;
    puVar1[6] = 0x7F;
    puVar1[7] = 0x7F;
    puVar1[8] = 0x7F;
    puVar2 = puVar1;
    iVar3 = 0;
    do {
        iVar4 = iVar3;
        puVar2[0xE] = 0x40;
        puVar2[0xF] = 0x40;
        puVar2[0x10] = 0x40;
        puVar2[0x11] = 0x40;
        puVar2[0x12] = 0x40;
        puVar2[0x13] = 0x40;
        puVar2[0x14] = 0x40;
        puVar2 = puVar2 + 7;
        iVar3 = iVar4 + 7;
    } while (iVar4 + 7 < 0x10);
    iVar3 = 0;
    puVar1[iVar4 + 0x15] = 0x40;
    puVar1[iVar4 + 0x16] = 0x40;
    do {
        *(u16 *)(puVar1 + 0x27) = 0xFFFF;
        iVar3 = iVar3 + 7;
        *(u16 *)(puVar1 + 0x3C) = 0xFFFF;
        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x9E)) = 0xFFFF;
        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0xF2)) = 0xFFFF;
        *(u16 *)(puVar1 + 0x28) = 0xFFFF;
        *(u16 *)(puVar1 + 0x3D) = 0xFFFF;
        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0xA2)) = 0xFFFF;
        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0xF6)) = 0xFFFF;
        *(u16 *)(puVar1 + 0x29) = 0xFFFF;
        *(u16 *)(puVar1 + 0x3E) = 0xFFFF;
        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0xA6)) = 0xFFFF;
        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0xFA)) = 0xFFFF;
        *(u16 *)(puVar1 + 0x2A) = 0xFFFF;
        *(u16 *)(puVar1 + 0x3F) = 0xFFFF;
        puVar1 = (u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0xE));
    } while (iVar3 < 0x2A);
}

/* 0x00394740, 0x21C bytes. */
int func_00394740(void)
{
    int iVar2;
    int lVar3;
    int uVar1;

    iVar2 = PS2_ADDR(func_00391250());
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar1 = 0;
    }
    else {
        uVar1 = *(u16 *)g_0050074C;
    }
    if ((uVar1 & 0x100) == 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar1 = 0;
        }
        else {
            uVar1 = *(u16 *)g_0050074C;
        }
        if ((uVar1 & 0x800) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar1 = 0;
            }
            else {
                uVar1 = *(u16 *)g_0050074C;
            }
            if ((uVar1 & 0x10) != 0) {
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                lVar3 = func_00391C60(*(u32 *)PS2_PTR((iVar2 + 0x94)));
                if (lVar3 == 0) {
                    lVar3 = func_003E9630();
                    if (lVar3 == 0) {
                        func_003E9750(0);
                    }
                    else {
                        func_003E97D0(3);
                    }
                    func_003E9700(0);
                    *(u32 *)PS2_PTR((iVar2 + 4)) = 0;
                    func_00391CC0();
                }
                else {
                    *(u32 *)PS2_PTR((iVar2 + 4)) = 1;
                    func_00391EB0();
                    func_00391CC0();
                }
            }
        }
        else if (*(int *)PS2_PTR((iVar2 + 0x30)) == 0) {
            *(u32 *)PS2_PTR((iVar2 + 0x30)) = 1;
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        else {
            *(u32 *)PS2_PTR((iVar2 + 0x30)) = 0;
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    }
    else {
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(u32 *)PS2_PTR((iVar2 + 4)) = 3;
        *(u32 *)PS2_PTR((iVar2 + 0x30)) = 0;
        func_00391CC0();
    }
    return 0;
}

/* 0x00394960, 0x9C4 bytes. */
int func_00394960(void)
{
    int iVar2;
    int iVar3;
    int sVar1;
    u32 uVar4;
    int uVar5;
    u32 uVar6;

    iVar2 = PS2_ADDR(func_00391250());
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar5 = 0;
    }
    else {
        uVar5 = *(u16 *)g_0050074C;
    }
    if ((uVar5 & 0x1000) == 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar5 = 0;
        }
        else {
            uVar5 = *(u16 *)g_0050074C;
        }
        if ((uVar5 & 0x4000) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar5 = 0;
            }
            else {
                uVar5 = *(u16 *)g_0050074C;
            }
            if ((uVar5 & 0x8000) == 0) {
                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                    uVar5 = 0;
                }
                else {
                    uVar5 = *(u16 *)g_0050074C;
                }
                if ((uVar5 & 0x2000) == 0) {
                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                        uVar5 = 0;
                    }
                    else {
                        uVar5 = *(u16 *)(g_0050074C + 0x2);
                    }
                    if ((uVar5 & 0x1000) == 0) {
                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                            uVar5 = 0;
                        }
                        else {
                            uVar5 = *(u16 *)(g_0050074C + 0x2);
                        }
                        if ((uVar5 & 0x4000) == 0) {
                            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                uVar5 = 0;
                            }
                            else {
                                uVar5 = *(u16 *)(g_0050074C + 0x2);
                            }
                            if ((uVar5 & 0x8000) == 0) {
                                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                    uVar5 = 0;
                                }
                                else {
                                    uVar5 = *(u16 *)(g_0050074C + 0x2);
                                }
                                if ((uVar5 & 0x2000) == 0) {
                                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                        uVar5 = 0;
                                    }
                                    else {
                                        uVar5 = *(u16 *)g_0050074C;
                                    }
                                    if ((uVar5 & 0x100) == 0) {
                                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                            uVar5 = 0;
                                        }
                                        else {
                                            uVar5 = *(u16 *)g_0050074C;
                                        }
                                        if ((uVar5 & 0x10) != 0) {
                                            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                                            *(u32 *)PS2_PTR((iVar2 + 4)) = 2;
                                            func_00391CC0();
                                        }
                                    }
                                    else {
                                        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        *(u32 *)PS2_PTR((iVar2 + 4)) = 2;
                                        func_00391CC0();
                                    }
                                }
                                else {
                                    iVar3 = *(int *)PS2_PTR((iVar2 + 0x10));
                                    if (iVar3 == 2) {
                                        if (*(int *)PS2_PTR((iVar2 + 0x180)) < (int)(*(u8 *)PS2_PTR((iVar2 + 0x1C6)) - 1)) {
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                            func_003E8520();
                                            *(int *)PS2_PTR((iVar2 + 0x180)) = *(int *)PS2_PTR((iVar2 + 0x180)) + 1;
                                        }
                                    }
                                    else if (iVar3 == 1) {
                                        if (1 < *(int *)PS2_PTR((iVar2 + 0x28))) {
                                            iVar3 = *(int *)PS2_PTR((iVar2 + 0x24)) + 1;
                                            *(int *)PS2_PTR((iVar2 + 0x24)) = iVar3;
                                            if (*(int *)PS2_PTR((iVar2 + 0x28)) <= iVar3) {
                                                *(u32 *)PS2_PTR((iVar2 + 0x24)) = 0;
                                            }
                                            func_003E84B0(*(u32 *)PS2_PTR((iVar2 + 0x24)));
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        }
                                    }
                                    else if (iVar3 == 0) {
                                        if (*(int *)PS2_PTR((iVar2 + 0x94)) < 0x1C) {
                                            if (*(short *)PS2_PTR((iVar2 + 0x98)) < 1) {
                                                sVar1 = *(short *)PS2_PTR((iVar2 + 0x98)) + 1;
                                                *(short *)PS2_PTR((iVar2 + 0x98)) = sVar1;
                                                func_003E8430(sVar1);
                                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                            }
                                        }
                                        else {
                                            *(short *)PS2_PTR((iVar2 + 0x9A)) = (short)((*(short *)PS2_PTR((iVar2 + 0x9A)) + 9) % 10);
                                            func_003E8470(*(u8 *)PS2_PTR((iVar2 + 0x9A)));
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        }
                                    }
                                }
                            }
                            else {
                                iVar3 = *(int *)PS2_PTR((iVar2 + 0x10));
                                if (iVar3 == 2) {
                                    if (0 < *(int *)PS2_PTR((iVar2 + 0x180))) {
                                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        func_003E8520();
                                        *(int *)PS2_PTR((iVar2 + 0x180)) = *(int *)PS2_PTR((iVar2 + 0x180)) + -1;
                                    }
                                }
                                else if (iVar3 == 1) {
                                    if (1 < *(int *)PS2_PTR((iVar2 + 0x28))) {
                                        iVar3 = *(int *)PS2_PTR((iVar2 + 0x24)) + -1;
                                        *(int *)PS2_PTR((iVar2 + 0x24)) = iVar3;
                                        if (iVar3 < 0) {
                                            *(int *)PS2_PTR((iVar2 + 0x24)) = *(int *)PS2_PTR((iVar2 + 0x28)) + -1;
                                        }
                                        func_003E84B0(*(u32 *)PS2_PTR((iVar2 + 0x24)));
                                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                    }
                                }
                                else if (iVar3 == 0) {
                                    if (*(int *)PS2_PTR((iVar2 + 0x94)) < 0x1C) {
                                        if (0 < *(short *)PS2_PTR((iVar2 + 0x98))) {
                                            sVar1 = *(short *)PS2_PTR((iVar2 + 0x98)) + -1;
                                            *(short *)PS2_PTR((iVar2 + 0x98)) = sVar1;
                                            func_003E8430(sVar1);
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        }
                                    }
                                    else {
                                        *(short *)PS2_PTR((iVar2 + 0x9A)) = (short)((*(short *)PS2_PTR((iVar2 + 0x9A)) + 1) % 10);
                                        func_003E8470(*(u8 *)PS2_PTR((iVar2 + 0x9A)));
                                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                    }
                                }
                            }
                        }
                        else if (*(int *)PS2_PTR((iVar2 + 0x10)) < 2) {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            *(int *)PS2_PTR((iVar2 + 0x10)) = *(int *)PS2_PTR((iVar2 + 0x10)) + 1;
                        }
                    }
                    else if (0 < *(int *)PS2_PTR((iVar2 + 0x10))) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        *(int *)PS2_PTR((iVar2 + 0x10)) = *(int *)PS2_PTR((iVar2 + 0x10)) + -1;
                    }
                }
                else {
                    iVar3 = *(int *)PS2_PTR((iVar2 + 0x10));
                    if (iVar3 == 2) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        iVar3 = *(int *)PS2_PTR((iVar2 + 0x180)) + 1;
                        *(int *)PS2_PTR((iVar2 + 0x180)) = iVar3;
                        if ((int)(u32)*(u8 *)PS2_PTR((iVar2 + 0x1C6)) <= iVar3) {
                            *(u32 *)PS2_PTR((iVar2 + 0x180)) = 0;
                        }
                        func_003E8520();
                    }
                    else if (iVar3 == 1) {
                        if (1 < *(int *)PS2_PTR((iVar2 + 0x28))) {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            iVar3 = *(int *)PS2_PTR((iVar2 + 0x24)) + 1;
                            *(int *)PS2_PTR((iVar2 + 0x24)) = iVar3;
                            if (*(int *)PS2_PTR((iVar2 + 0x28)) <= iVar3) {
                                *(u32 *)PS2_PTR((iVar2 + 0x24)) = 0;
                            }
                            func_003E84B0(*(u32 *)PS2_PTR((iVar2 + 0x24)));
                        }
                    }
                    else if (iVar3 == 0) {
                        if (*(int *)PS2_PTR((iVar2 + 0x94)) < 0x1C) {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            uVar6 = (int)*(short *)PS2_PTR((iVar2 + 0x98)) + 1;
                            uVar4 = uVar6 & 1;
                            sVar1 = (short)uVar4;
                            if (((int)uVar6 < 0) && (uVar4 != 0)) {
                                sVar1 = sVar1 + -2;
                            }
                            *(short *)PS2_PTR((iVar2 + 0x98)) = sVar1;
                            func_003E8430(sVar1);
                        }
                        else {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            *(short *)PS2_PTR((iVar2 + 0x9A)) = (short)((*(short *)PS2_PTR((iVar2 + 0x9A)) + 9) % 10);
                            func_003E8470(*(u8 *)PS2_PTR((iVar2 + 0x9A)));
                        }
                    }
                }
            }
            else {
                iVar3 = *(int *)PS2_PTR((iVar2 + 0x10));
                if (iVar3 == 2) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    iVar3 = *(int *)PS2_PTR((iVar2 + 0x180)) + -1;
                    *(int *)PS2_PTR((iVar2 + 0x180)) = iVar3;
                    if (iVar3 < 0) {
                        *(u32 *)PS2_PTR((iVar2 + 0x180)) = *(u8 *)PS2_PTR((iVar2 + 0x1C6)) - 1;
                    }
                    func_003E8520();
                }
                else if (iVar3 == 1) {
                    if (1 < *(int *)PS2_PTR((iVar2 + 0x28))) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        iVar3 = *(int *)PS2_PTR((iVar2 + 0x24)) + -1;
                        *(int *)PS2_PTR((iVar2 + 0x24)) = iVar3;
                        if (iVar3 < 0) {
                            *(int *)PS2_PTR((iVar2 + 0x24)) = *(int *)PS2_PTR((iVar2 + 0x28)) + -1;
                        }
                        func_003E84B0(*(u32 *)PS2_PTR((iVar2 + 0x24)));
                    }
                }
                else if (iVar3 == 0) {
                    if (*(int *)PS2_PTR((iVar2 + 0x94)) < 0x1C) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        uVar6 = (int)*(short *)PS2_PTR((iVar2 + 0x98)) + 1;
                        uVar4 = uVar6 & 1;
                        sVar1 = (short)uVar4;
                        if (((int)uVar6 < 0) && (uVar4 != 0)) {
                            sVar1 = sVar1 + -2;
                        }
                        *(short *)PS2_PTR((iVar2 + 0x98)) = sVar1;
                        func_003E8430(sVar1);
                    }
                    else {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        *(short *)PS2_PTR((iVar2 + 0x9A)) = (short)((*(short *)PS2_PTR((iVar2 + 0x9A)) + 1) % 10);
                        func_003E8470(*(u8 *)PS2_PTR((iVar2 + 0x9A)));
                    }
                }
            }
        }
        else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            iVar3 = *(int *)PS2_PTR((iVar2 + 0x10)) + 1;
            *(int *)PS2_PTR((iVar2 + 0x10)) = iVar3;
            if (2 < iVar3) {
                *(u32 *)PS2_PTR((iVar2 + 0x10)) = 0;
            }
        }
    }
    else {
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        iVar3 = *(int *)PS2_PTR((iVar2 + 0x10)) + -1;
        *(int *)PS2_PTR((iVar2 + 0x10)) = iVar3;
        if (iVar3 < 0) {
            *(u32 *)PS2_PTR((iVar2 + 0x10)) = 2;
        }
    }
    return 0;
}

/* 0x00398AA0, 0x124 bytes. */
void func_00398AA0(int param_1, int param_2, int param_3, int param_4)
{
    int bVar1;
    int lVar2;
    int uVar3;
    int uVar4;
    int uVar5;
    int uVar6;

    uVar6 = 0x5B;
    uVar5 = 0x80;
    if (*(int *)PS2_PTR((param_3 * 4 + 0x7BA8D4)) == 0) {
        uVar5 = 0x40;
    }
    bVar1 = false;
    if ((-1 < param_4) && (param_4 < 0x19F)) {
        bVar1 = true;
    }
    if ((bVar1) && (lVar2 = func_002F3F20(param_4), lVar2 != 0)) {
        uVar6 = 0x5A;
    }
    if ((*(u32 *)g_007BA8C4 != -1) && (*(u32 *)g_007BA8C4 == param_3)) {
        uVar6 = 0x5C;
    }
    uVar3 = PS2_ADDR(func_0030D7D0());
    uVar4 = func_00397B00(param_2 + ((g_00459B60 + 0x4))[param_3 * 2]);
    func_001ABE40((u8 *)PS2_PTR(uVar3), uVar6, param_1 + g_00459B60[param_3 * 2], uVar4, 0, 0x98, 0x14, uVar5, 1, 0);
}

/* 0x0039A880, 0x224 bytes. */
void func_0039A880(int param_1)
{
    int bVar2;
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    int lVar3;
    int lVar4;
    int sVar1;

    iVar5 = 0;
    lVar3 = func_0030AB90();
    if (0 < lVar3) {
        iVar7 = (int)PS2_ADDR(g_007BA8B0);
        do {
            iVar8 = 0;
            iVar6 = iVar7;
            do {
                sVar1 = *(short *)PS2_PTR((iVar6 + 0x78));
                bVar2 = false;
                if ((-1 < sVar1) && (sVar1 < 0x19F)) {
                    bVar2 = true;
                }
                if (bVar2) {
                    func_002F5BE0(sVar1, iVar5);
                    lVar3 = func_002F3E70(sVar1);
                    if (lVar3 == 0) {
                        func_002F3CF0(sVar1, 2);
                    }
                    else {
                        func_002F3CF0(sVar1, 3);
                    }
                }
                iVar8 = iVar8 + 1;
                iVar6 = iVar6 + 2;
            } while (iVar8 < 3);
            iVar8 = 0;
            iVar6 = iVar7;
            do {
                sVar1 = *(short *)PS2_PTR((iVar6 + 0x10E));
                bVar2 = false;
                if ((-1 < sVar1) && (sVar1 < 0x19F)) {
                    bVar2 = true;
                }
                if (bVar2) {
                    func_002F5BE0(sVar1, iVar5);
                    func_002F3CF0(sVar1, 1);
                }
                iVar8 = iVar8 + 1;
                iVar6 = iVar6 + 2;
            } while (iVar8 < 3);
            iVar7 = iVar7 + 6;
            iVar5 = iVar5 + 1;
            iVar6 = func_0030AB90();
        } while (iVar5 < iVar6);
    }
    iVar5 = 0;
    iVar7 = (int)PS2_ADDR(g_007BA8B0);
    do {
        sVar1 = *(short *)PS2_PTR((iVar7 + 0x1A4));
        bVar2 = false;
        if ((-1 < sVar1) && (sVar1 < 0x19F)) {
            bVar2 = true;
        }
        if (bVar2) {
            if (param_1 == 0) {
                lVar3 = func_002F3E70(sVar1);
                if (lVar3 == 0) {
                    func_002F3CF0(sVar1, 4);
                }
                else {
                    func_002F3CF0(sVar1, 5);
                }
                func_002F5BE0(sVar1, 0x19);
            }
            else {
                func_002F7410(sVar1);
            }
        }
        iVar5 = iVar5 + 1;
        iVar7 = iVar7 + 2;
    } while (iVar5 < 6);
    lVar3 = func_00327D60();
    bVar2 = false;
    if (-1 < lVar3) {
        lVar4 = func_0030AB90();
        bVar2 = lVar3 < lVar4;
    }
    if (bVar2) {
        func_003A9060(lVar3);
    }
}

/* 0x0039AAB0, 0x16C bytes. */
int func_0039AAB0(int param_1)
{
    int iVar1;

    iVar1 = (int)param_1;
    if ((param_1 < 1) || (3 < param_1)) {
        if ((param_1 < 4) || (6 < param_1)) {
            if ((param_1 < 8) || (10 < param_1)) {
                if ((param_1 < 0xB) || (0xD < param_1)) {
                    if ((param_1 < 0xE) || (0x13 < param_1)) {
                        iVar1 = 0;
                    }
                    else {
                        iVar1 = (iVar1 + -0xE) * 2 + 0x7BAA54;
                    }
                }
                else {
                    iVar1 = (iVar1 + -0xB) * 2 + *(u32 *)(g_007BA8B0 + 0x4) * 6 + 0x7BA9BE;
                }
            }
            else {
                iVar1 = (iVar1 + -8) * 2 + *(u32 *)(g_007BA8B0 + 0x4) * 6 + 0x7BA928;
            }
        }
        else {
            iVar1 = (iVar1 + -4) * 2 + *(u32 *)g_007BA8B0 * 6 + 0x7BA9BE;
        }
    }
    else {
        iVar1 = (iVar1 + -1) * 2 + *(u32 *)g_007BA8B0 * 6 + 0x7BA928;
    }
    return iVar1;
}

/* 0x0039AFA0, 0x710 bytes. */
int func_0039AFA0(void)
{
    int lVar2;
    int uVar1;
    int uVar3;
    int uVar4;

    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar1 = 0;
    }
    else {
        uVar1 = *(u16 *)g_0050074C;
    }
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar4 = 0;
    }
    else {
        uVar4 = *(u16 *)(g_0050074C + 0x2);
    }
    if ((uVar1 & 0x40) == 0) {
        if ((uVar1 & 0x10) == 0) {
            if ((uVar1 & 0x80) == 0) {
                if ((uVar1 & 0x20) == 0) {
                    if ((uVar1 & 0x800) == 0) {
                        if ((uVar4 & 0x1000) == 0) {
                            if ((uVar4 & 0x4000) == 0) {
                                if ((uVar4 & 0x8000) == 0) {
                                    if ((uVar4 & 0x2000) != 0) {
                                        if (((*(u32 *)g_007BA8B8 < 0xE) || (0x13 < *(u32 *)g_007BA8B8)) && (*(u32 *)g_007BA8B8 != 7)) {
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                            *(u32 *)(g_007BA8B8) = *(int *)((g_00459C10 + 0xC) + *(u32 *)(g_007BA8B8) * 0x10);
                                        }
                                        else if ((uVar1 & 0x2000) != 0) {
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                            *(u32 *)(g_007BA8B8) = *(int *)((g_00459C10 + 0xC) + *(u32 *)(g_007BA8B8) * 0x10);
                                        }
                                    }
                                }
                                else if ((*(u32 *)g_007BA8B8 < 0) || (6 < *(u32 *)g_007BA8B8)) {
                                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                    *(u32 *)(g_007BA8B8) = *(int *)((g_00459C10 + 0x8) + *(u32 *)(g_007BA8B8) * 0x10);
                                }
                                else if ((uVar1 & 0x8000) != 0) {
                                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                    *(u32 *)(g_007BA8B8) = *(int *)((g_00459C10 + 0x8) + *(u32 *)(g_007BA8B8) * 0x10);
                                }
                            }
                            else if (*(u32 *)g_007BA8B8 - 0x13U < 2) {
                                if ((uVar1 & 0x4000) != 0) {
                                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                    *(u32 *)(g_007BA8B8) = *(int *)((g_00459C10 + 0x4) + *(u32 *)(g_007BA8B8) * 0x10);
                                }
                            }
                            else {
                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                *(u32 *)(g_007BA8B8) = *(int *)((g_00459C10 + 0x4) + *(u32 *)(g_007BA8B8) * 0x10);
                            }
                        }
                        else if (((*(u32 *)g_007BA8B8 == 0) || (*(u32 *)g_007BA8B8 == 7)) || (*(u32 *)g_007BA8B8 == 0xE)) {
                            if ((uVar1 & 0x1000) != 0) {
                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                *(u32 *)(g_007BA8B8) = *(int *)(g_00459C10 + *(u32 *)(g_007BA8B8) * 0x10);
                            }
                        }
                        else {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            *(u32 *)(g_007BA8B8) = *(int *)(g_00459C10 + *(u32 *)(g_007BA8B8) * 0x10);
                        }
                    }
                    else {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        *(u32 *)(g_007BA8B8) = 0x14;
                    }
                }
                else {
                    lVar2 = func_0039A630();
                    if (lVar2 != -1) {
                        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                        func_00397B10(6);
                    }
                }
            }
            else if ((*(u32 *)(g_007BA8B8 + 0xC) == -1) &&
                            ((((0 < *(u32 *)g_007BA8B8 && (*(u32 *)g_007BA8B8 < 7)) ||
                                ((7 < *(u32 *)g_007BA8B8 && (*(u32 *)g_007BA8B8 < 0xE)))) &&
                              (lVar2 = func_0039A630(), lVar2 != -1)))) {
                lVar2 = func_0039AF30();
                if (lVar2 == -1) {
                    func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
                else {
                    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(u32 *)(g_007BA8B8 + 0xC) = *(u32 *)(g_007BA8B8);
                    *(u32 *)(g_007BA8B8 + 0x8) = func_0039A630();
                    func_0039AD50(lVar2);
                    *(u32 *)(g_007BA8B8 + 0xC) = -1;
                    *(u32 *)(g_007BA8B8 + 0x8) = 0xFFFFFFFF;
                    func_00397F40();
                }
            }
        }
        else if (*(u32 *)(g_007BA8B8 + 0xC) == -1) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(u32 *)(g_007BA8B8) = 0x14;
        }
        else {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(u32 *)(g_007BA8B8 + 0xC) = -1;
            *(u32 *)(g_007BA8B8 + 0x8) = 0xFFFFFFFF;
            func_00397F40();
        }
    }
    else {
        lVar2 = func_00398630();
        if (lVar2 == 0) {
            func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        else {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (*(u32 *)g_007BA8B8 == 0x14) {
                lVar2 = func_00397F00();
                if (lVar2 == 0) {
                    func_0039AF70();
                    func_003A9480(0);
                    func_003A9010(1);
                }
                else {
                    uVar3 = PS2_ADDR(func_00390760(0x76));
                    func_00375140(0x100, 200, 1, uVar3);
                    func_00397B10(9);
                }
            }
            else if (*(u32 *)g_007BA8B8 == 0) {
                func_0039AC20();
                func_00397B10(2);
                func_003A9010(2);
                func_003A9610();
            }
            else if (*(u32 *)g_007BA8B8 == 7) {
                func_0039AC20();
                func_00397B10(2);
                func_003A9010(2);
                func_003A9610();
            }
            else if (*(u32 *)(g_007BA8B8 + 0xC) == -1) {
                *(u32 *)(g_007BA8B8 + 0xC) = *(u32 *)(g_007BA8B8);
                *(u32 *)(g_007BA8B8 + 0x8) = func_0039A630();
                func_00397F40();
            }
            else {
                func_0039AD50();
                *(u32 *)(g_007BA8B8 + 0xC) = -1;
                *(u32 *)(g_007BA8B8 + 0x8) = 0xFFFFFFFF;
                func_00397F40();
            }
        }
    }
    return 2;
}

/* 0x0039B780, 0x94 bytes. */
int func_0039B780(void)
{
    *(u32 *)(g_007BA8BC + 0x10) = *(u32 *)(g_007BA8BC + 0x10) + 1;
    if (5 < *(u32 *)(g_007BA8BC + 0x10)) {
        *(u32 *)(g_007BA8BC + 0x10) = 0;
        if (*(u32 *)g_007BA8BC == 4) {
            func_00397B10(3);
            return 2;
        }
        if (*(u32 *)g_007BA8BC == 2) {
            func_00397B10(1);
        }
        else if (*(u32 *)g_007BA8BC == 5) {
            *(u32 *)(g_007BA8BC + 0x10) = 0;
            return *(u32 *)(g_007BA8BC + 0x14);
        }
    }
    return 2;
}

/* 0x0039B920, 0x5C bytes. */
void func_0039B920(void)
{
    int lVar1;

    lVar1 = func_00375B90();
    if (lVar1 == 2) {
        func_0039AF70();
        func_003A9480(0);
        func_003A9010(1);
    }
    else if (lVar1 == 3) {
        func_00397B10(3);
    }
}

/* 0x0039BB80, 0x84 bytes. */
int func_0039BB80(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *PS2_LOADP(int *, PS2_PTR((iVar1 + 0x6A4)));
    func_003F1070(3);
    if (iVar1 == 2) {
        func_0039BB00();
    }
    else if (iVar1 == 1) {
        func_0039BAC0();
    }
    else if (iVar1 == 0) {
        func_0039BA70();
    }
    return 5;
}

/* 0x0039BC20, 0x54 bytes. */
void func_0039BC20(u32 *param_1)
{
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0xFFFFFFFF;
    param_1[4] = 0x19;
    param_1[5] = 0x19F;
    param_1[6] = 0x19;
    *(u16 *)(param_1 + 7) = 0xFFFF;
    *(u16 *)PS2_PTR(((int)PS2_ADDR(param_1) + 0x1E)) = 0xFFFF;
    *(u8 *)(param_1 + 8) = 0xFF;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(param_1) + 0x21)) = 0xFF;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(param_1) + 0x22)) = 0xFF;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(param_1) + 0x23)) = 0xFF;
    *(u8 *)(param_1 + 9) = 0xFF;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(param_1) + 0x25)) = 0xFF;
    *(u8 *)PS2_PTR(((int)PS2_ADDR(param_1) + 0x26)) = 0;
    param_1[3] = 0;
}

/* 0x0039C410, 0x74 bytes. */
void func_0039C410(void)
{
    int iVar1;
    int iVar2;
    int iVar3;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((iVar1 + 0x6AC));
    iVar3 = iVar1 + 0x28;
    func_003F0A00((u8 *)PS2_PTR(iVar3));
    iVar2 = 0;
    if (0 < *(int *)PS2_PTR((iVar1 + 0x168))) {
        do {
            if (*(int *)PS2_PTR((iVar3 + 0x120)) != 0) {
                *(int *)PS2_PTR((iVar1 + 0x168)) = iVar2;
                break;
            }
            iVar2 = iVar2 + 1;
            iVar3 = iVar3 + 4;
        } while (iVar2 < *(int *)PS2_PTR((iVar1 + 0x168)));
    }
    *(u32 *)PS2_PTR((iVar1 + 0x16C)) = 0;
}

/* 0x0039C8C0, 0x9C bytes. */
void func_0039C8C0(void)
{
    int iVar1;
    int lVar2;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((iVar1 + 0x6AC));
    if (*(int *)PS2_PTR((iVar1 + 4)) == 1) {
        lVar2 = func_0039C690();
        if (lVar2 == 0) {
            *(u32 *)PS2_PTR((iVar1 + 4)) = 0;
            func_0039BCE0();
        }
    }
    else if (*(int *)PS2_PTR((iVar1 + 4)) == 0) {
        lVar2 = func_0032D9C0();
        if (lVar2 == 1) {
            func_0032D2F0(1);
        }
        else if (lVar2 == 0) {
            *(u32 *)PS2_PTR((iVar1 + 8)) = 0xFFFFFFFF;
            func_0039C740();
        }
    }
}

/* 0x0039CE50, 0x204 bytes. */
void func_0039CE50(void)
{
    int bVar1;
    int iVar3;
    int lVar2;
    int uVar4;
    int uVar5;

    iVar3 = PS2_ADDR(func_002FC2C0());
    iVar3 = *(int *)PS2_PTR((iVar3 + 0x6AC));
    bVar1 = *(u8 *)PS2_PTR((iVar3 + 0x26));
    lVar2 = func_003DC2D0(0x10);
    if ((lVar2 == 0) && (lVar2 = func_003DC2D0(0x11), lVar2 == 0)) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar4 = 0;
        }
        else {
            uVar4 = *(u16 *)g_0050074C;
        }
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar5 = 0;
        }
        else {
            uVar5 = *(u16 *)(g_0050074C + 0x2);
        }
        if ((uVar4 & 0x10) == 0) {
            if (1 < bVar1) {
                if ((uVar5 & 0x4000) == 0) {
                    if ((uVar5 & 0x1000) != 0) {
                        if (*(int *)PS2_PTR((iVar3 + 0xC)) < 1) {
                            if ((uVar4 & 0x1000) != 0) {
                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                *(u32 *)PS2_PTR((iVar3 + 0xC)) = bVar1 - 1 & 0xFF;
                            }
                        }
                        else {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            *(int *)PS2_PTR((iVar3 + 0xC)) = *(int *)PS2_PTR((iVar3 + 0xC)) + -1;
                        }
                    }
                }
                else if (*(int *)PS2_PTR((iVar3 + 0xC)) < (int)(bVar1 - 1)) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(int *)PS2_PTR((iVar3 + 0xC)) = *(int *)PS2_PTR((iVar3 + 0xC)) + 1;
                }
                else if ((uVar4 & 0x4000) != 0) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(u32 *)PS2_PTR((iVar3 + 0xC)) = 0;
                }
            }
        }
        else {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0039C740();
        }
    }
}

/* 0x0039D080, 0xA4 bytes. */
void func_0039D080(void)
{
    int lVar1;
    int uVar2;

    func_002FC2C0();
    lVar1 = func_003DC2D0(0xF);
    if (lVar1 == 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar2 = 0;
        }
        else {
            uVar2 = *(u16 *)g_0050074C;
        }
        if ((uVar2 & 0x10) != 0) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0039C740();
        }
    }
}

/* 0x0039D130, 0x128 bytes. */
void func_0039D130(void)
{
    int iVar1;
    int iVar2;
    int lVar3;
    int uVar4;
    int uVar5;

    iVar2 = PS2_ADDR(func_002FC2C0());
    iVar2 = *(int *)PS2_PTR((iVar2 + 0x6AC));
    iVar1 = *(int *)PS2_PTR((iVar2 + 4));
    if (iVar1 == 2) {
        uVar4 = func_00327C00();
        uVar5 = func_00374E00();
        func_003737E0(9, 0xFFFFFFFF80000000, uVar4, uVar5);
        *(u32 *)PS2_PTR((iVar2 + 8)) = 0xFFFFFFFF;
        *(u32 *)PS2_PTR((iVar2 + 4)) = 0;
    }
    else if (iVar1 == 1) {
        lVar3 = func_003E12A0();
        if (lVar3 == 0) {
            *(u32 *)PS2_PTR((iVar2 + 8)) = 0xFFFFFFFF;
            *(u32 *)PS2_PTR((iVar2 + 4)) = 2;
        }
    }
    else if (iVar1 == 0) {
        lVar3 = func_00374250();
        if (lVar3 == 1) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            uVar4 = func_00374E00();
            uVar4 = func_0030AFF0(uVar4);
            *(int *)PS2_PTR((iVar2 + 8)) = (int)uVar4;
            func_003E0C90(1, uVar4);
            *(int *)PS2_PTR((iVar2 + 4)) = *(int *)PS2_PTR((iVar2 + 4)) + 1;
        }
        else if (lVar3 == 0) {
            *(u32 *)PS2_PTR((iVar2 + 8)) = 0xFFFFFFFF;
            func_0039C740();
            func_00373F60();
        }
    }
}

/* 0x0039D260, 0x240 bytes. */
void func_0039D260(void)
{
    int iVar1;
    int lVar2;
    int uVar3;
    int uVar4;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((iVar1 + 0x6AC));
    lVar2 = func_003DC2D0(0xD);
    if (lVar2 == 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar3 = 0;
        }
        else {
            uVar3 = *(u16 *)(g_0050074C + 0x2);
        }
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar4 = 0;
        }
        else {
            uVar4 = *(u16 *)g_0050074C;
        }
        if ((uVar4 & 0x10) == 0) {
            if ((uVar3 & 0x1000) == 0) {
                if ((uVar3 & 0x4000) != 0) {
                    if (*(int *)PS2_PTR((iVar1 + 0x16C)) == *(int *)PS2_PTR((iVar1 + 0x168)) + -1) {
                        if ((1 < *(int *)PS2_PTR((iVar1 + 0x168))) && ((uVar4 & 0x4000) != 0)) {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            *(int *)PS2_PTR((iVar1 + 0x16C)) = (*(int *)PS2_PTR((iVar1 + 0x16C)) + 1) % *(int *)PS2_PTR((iVar1 + 0x168));
                        }
                    }
                    else {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        *(int *)PS2_PTR((iVar1 + 0x16C)) = (*(int *)PS2_PTR((iVar1 + 0x16C)) + 1) % *(int *)PS2_PTR((iVar1 + 0x168));
                    }
                }
            }
            else if (*(int *)PS2_PTR((iVar1 + 0x16C)) == 0) {
                if ((1 < *(int *)PS2_PTR((iVar1 + 0x168))) && ((uVar4 & 0x1000) != 0)) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(int *)PS2_PTR((iVar1 + 0x16C)) =
                              (*(int *)PS2_PTR((iVar1 + 0x16C)) + *(int *)PS2_PTR((iVar1 + 0x168)) + -1) % *(int *)PS2_PTR((iVar1 + 0x168));
                }
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)PS2_PTR((iVar1 + 0x16C)) =
                          (*(int *)PS2_PTR((iVar1 + 0x16C)) + *(int *)PS2_PTR((iVar1 + 0x168)) + -1) % *(int *)PS2_PTR((iVar1 + 0x168));
            }
        }
        else {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(u32 *)PS2_PTR((iVar1 + 8)) = 0xFFFFFFFF;
            func_0039C740();
        }
    }
}

/* 0x0039D7E0, 0x40 bytes, matching. */
void func_0039D7E0(void)
{
    int iVar1;
    int uVar2;

    iVar1 = PS2_ADDR(func_002FC2C0());
    uVar2 = PS2_ADDR(func_0030D7D0());
    func_0037FD50(uVar2, 0x40, 0x50, *(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x6AC)) + 8)));
}

/* 0x0039D890, 0x40 bytes, matching. */
void func_0039D890(void)
{
    int iVar1;
    int uVar2;

    iVar1 = PS2_ADDR(func_002FC2C0());
    uVar2 = PS2_ADDR(func_0030D7D0());
    func_00380E80(uVar2, *(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x6AC)) + 8)), 0x90, 0x60);
}

/* 0x0039D8D0, 0x58 bytes. */
void func_0039D8D0(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x6AC)) + 4));
    if (iVar1 == 1) {
        func_0039D890();
    }
    else if (iVar1 == 0) {
        func_0039D5E0();
    }
}

/* 0x0039E490, 0x68 bytes, matching. */
void func_0039E490(void)
{
    int iVar2;
    int lVar3;
    u32 * puVar1;

    puVar1 = (u32 *)func_002FC2C0();
    func_003A9170();
    lVar3 = func_00389050();
    if (lVar3 == 1) {
        iVar2 = func_00389090();
        func_0039C540(iVar2 + 1);
    }
    else if (lVar3 == 0) {
        func_002FC660();
        *puVar1 = 0;
    }
}

/* 0x0039E8C0, 0x238 bytes. */
void func_0039E8C0(int param_1)
{
    int iVar3;
    short * psVar5;
    int sVar1;
    int uVar2;
    int uVar4;

    psVar5 = (short *)PS2_PTR((*(u32 *)g_005BA6A0 + ((int)param_1 + 0x1A4) * 0x2C));
    uVar4 = func_0039E720(param_1);
    iVar3 = func_0039E7C0(param_1);
    sVar1 = (short)param_1 * 2;
    iVar3 = iVar3 * 0x1E;
    *psVar5 = sVar1 + 0x2D3;
    psVar5[1] = sVar1 + 0x2D4;
    *(u8 *)(psVar5 + 2) = ((g_00418EF0 + 0x10))[iVar3];
    uVar2 = func_0039E740(param_1);
    *(u8 *)PS2_PTR(((int)PS2_ADDR(psVar5) + 5)) = uVar2;
    uVar2 = func_0039E6E0(param_1);
    *(u8 *)(psVar5 + 3) = uVar2;
    *(char *)PS2_PTR(((int)PS2_ADDR(psVar5) + 7)) = (char)uVar4;
    *(u8 *)(psVar5 + 4) = ((g_00418EF0 + 0x11))[iVar3];
    uVar2 = func_001707A0(uVar4, 0);
    *(u8 *)PS2_PTR(((int)PS2_ADDR(psVar5) + 9)) = uVar2;
    *(u8 *)(psVar5 + 5) = 0;
    psVar5[6] = *(short *)(g_00418EF0 + iVar3);
    psVar5[7] = *(short *)((g_00418EF0 + 0x2) + iVar3);
    psVar5[8] = *(short *)((g_00418EF0 + 0x4) + iVar3);
    psVar5[9] = *(short *)((g_00418EF0 + 0x6) + iVar3);
    psVar5[10] = *(short *)((g_00418EF0 + 0x8) + iVar3);
    psVar5[0xB] = *(short *)((g_00418EF0 + 0xA) + iVar3);
    psVar5[0xC] = *(short *)((g_00418EF0 + 0xC) + iVar3);
    psVar5[0xD] = *(short *)((g_00418EF0 + 0xE) + iVar3);
    *(u8 *)(psVar5 + 0xE) = ((g_00418EF0 + 0x12))[iVar3];
    *(u8 *)PS2_PTR(((int)PS2_ADDR(psVar5) + 0x1D)) = ((g_00418EF0 + 0x13))[iVar3];
    *(u8 *)(psVar5 + 0xF) = ((g_00418EF0 + 0x14))[iVar3];
    *(u8 *)PS2_PTR(((int)PS2_ADDR(psVar5) + 0x1F)) = ((g_00418EF0 + 0x15))[iVar3];
    psVar5[0x10] = (u16)(u8)((g_00418EF0 + 0x16))[iVar3];
    *(u8 *)(psVar5 + 0x11) = ((g_00418EF0 + 0x18))[iVar3];
    *(u8 *)PS2_PTR(((int)PS2_ADDR(psVar5) + 0x25)) = ((g_00418EF0 + 0x1B))[iVar3];
    *(u8 *)PS2_PTR(((int)PS2_ADDR(psVar5) + 0x23)) = ((g_00418EF0 + 0x19))[iVar3];
    *(u8 *)(psVar5 + 0x13) = ((g_00418EF0 + 0x1C))[iVar3];
    *(u8 *)(psVar5 + 0x12) = ((g_00418EF0 + 0x1A))[iVar3];
    *(u8 *)PS2_PTR(((int)PS2_ADDR(psVar5) + 0x27)) = ((g_00418EF0 + 0x1D))[iVar3];
    psVar5[0x14] = 2;
    psVar5[0x15] = 0;
}

/* 0x0039EF80, 0x2C bytes, matching. */
void func_0039EF80(int param_1)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    *(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x694)) + 0x220)) = param_1;
}

/* 0x0039F0F0, 0x238 bytes. */
void func_0039F0F0(void)
{
    int iVar1;
    int iVar2;
    int uVar3;
    int uVar4;

    iVar2 = PS2_ADDR(func_002FC2C0());
    iVar2 = *(int *)PS2_PTR((iVar2 + 0x694));
    iVar1 = *(int *)PS2_PTR((*(int *)PS2_PTR((iVar2 + 0x210)) * 4 + iVar2 + 0x1E0));
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar3 = 0;
    }
    else {
        uVar3 = *(u16 *)g_0050074C;
    }
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar4 = 0;
    }
    else {
        uVar4 = *(u16 *)(g_0050074C + 0x2);
    }
    if ((uVar3 & 0x10) == 0) {
        if ((uVar3 & 0x4000) == 0) {
            if ((uVar3 & 0x1000) == 0) {
                if ((uVar4 & 0x4000) == 0) {
                    if (((uVar4 & 0x1000) != 0) && (0 < *(int *)PS2_PTR((iVar2 + 0x214)))) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        *(int *)PS2_PTR((iVar2 + 0x214)) = *(int *)PS2_PTR((iVar2 + 0x214)) + -1;
                    }
                }
                else if (*(int *)PS2_PTR((iVar2 + 0x214)) < iVar1 + -1) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(int *)PS2_PTR((iVar2 + 0x214)) = *(int *)PS2_PTR((iVar2 + 0x214)) + 1;
                }
            }
            else if (1 < iVar1) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                if (*(int *)PS2_PTR((iVar2 + 0x214)) == 0) {
                    *(int *)PS2_PTR((iVar2 + 0x214)) = iVar1 + -1;
                }
                else {
                    *(int *)PS2_PTR((iVar2 + 0x214)) = *(int *)PS2_PTR((iVar2 + 0x214)) + -1;
                }
            }
        }
        else if (1 < iVar1) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (*(int *)PS2_PTR((iVar2 + 0x214)) == iVar1 + -1) {
                *(u32 *)PS2_PTR((iVar2 + 0x214)) = 0;
            }
            else {
                *(int *)PS2_PTR((iVar2 + 0x214)) = *(int *)PS2_PTR((iVar2 + 0x214)) + 1;
            }
        }
    }
    else {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0039EFB0(*(u32 *)PS2_PTR((iVar2 + 0x218)));
        *(u32 *)PS2_PTR((iVar2 + 0x214)) = *(u32 *)PS2_PTR((iVar2 + 0x210));
        *(u32 *)PS2_PTR((iVar2 + 0x218)) = 0xFFFFFFFF;
        func_0039EF80(0);
    }
}

/* 0x0039F7E0, 0x60 bytes. */
int func_0039F7E0(void)
{
    int iVar1;
    int uVar2;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x694)) + 0x220));
    uVar2 = 0;
    if (iVar1 == 1) {
        func_0039F0F0();
    }
    else {
        if (iVar1 != 0) {
            return 0;
        }
        uVar2 = func_0039F040();
    }
    return uVar2;
}

/* 0x0039F840, 0x40 bytes. */
void func_0039F840(void)
{
    *(u32 *)(g_007BAC20) = 0;
    *(u32 *)(g_007BAC20 + 0x14) = 1;
    *(u32 *)(g_007BAC20 + 0x4) = 0;
    *(u32 *)(g_007BAC20 + 0x8) = 0;
    *(u32 *)(g_007BAC20 + 0xC) = 0;
    *(u32 *)(g_007BAC20 + 0x10) = 0;
    *(u32 *)(g_007BAC20 + 0x18) = 0;
}

/* 0x0039F880, 0x94 bytes. */
void func_0039F880(void)
{
    int uVar1;

    uVar1 = PS2_ADDR(func_0030D7D0());
    if (*(u32 *)(g_007BAC24 + 0x10) != 0) {
        func_00382310(uVar1, *(u32 *)g_007BAC24, *(u32 *)(g_007BAC24 + 0x4));
    }
    if (*(u32 *)(g_007BAC24 + 0x14) != 0) {
        func_00382410((u8 *)PS2_PTR(uVar1), *(u32 *)(g_007BAC24 + 0x8));
    }
    if (*(u32 *)(g_007BAC24 + 0x10) != 0) {
        func_00382590((u8 *)PS2_PTR(uVar1), *(u32 *)(g_007BAC24 + 0xC) * 10);
    }
}

/* 0x0039F960, 0x7C bytes, matching. */
void func_0039F960(void)
{
    int uVar1;
    int uVar2;
    int uVar3;

    uVar1 = func_00327C70();
    uVar2 = func_00327D50();
    uVar3 = func_00327C00();
    uVar3 = func_00327140(uVar3, uVar1);
    uVar1 = func_00327170(uVar1);
    func_0039F920(uVar3, uVar1);
    uVar1 = func_003280E0();
    func_0039F940(uVar1);
    uVar1 = func_002F9060(uVar2);
    func_0039F950(uVar1);
}

/* 0x0039F9F0, 0x48 bytes. */
void func_0039F9F0(int param_1)
{
    if ((param_1 != 0) && (*(u32 *)g_007BAC38 == 0)) {
        func_003823B0();
    }
    *(u32 *)(g_007BAC38) = (int)param_1;
}

/* 0x0039FA40, 0x64 bytes. */
void func_0039FA40(u32 *param_1, u32 *param_2)
{
    u32 uVar1;
    u32 uVar2;

    uVar2 = *(u32 *)(g_007BAC34 + 0x4);
    uVar1 = *(u32 *)g_007BAC34;
    func_0039F9E0(*param_2);
    func_0039F9F0(param_2[1]);
    *param_1 = uVar1;
    param_1[1] = uVar2;
}

/* 0x003A2BA0, 0x180 bytes. */
void func_003A2BA0(void)
{
    int iVar2;
    int iVar3;
    int uVar1;

    func_0030CE90(10);
    iVar3 = 0;
    do {
        uVar1 = func_002F34E0(iVar3);
        func_003A0560(iVar3, uVar1);
        uVar1 = func_002F5E10(iVar3);
        func_003A05F0(iVar3, uVar1);
        uVar1 = func_002F5F60(iVar3);
        func_003A0670(iVar3, uVar1);
        uVar1 = func_002F60B0(iVar3);
        func_003A06F0(iVar3, uVar1);
        uVar1 = func_002F6200(iVar3);
        func_003A0770(iVar3, uVar1);
        uVar1 = func_002F6350(iVar3);
        func_003A07F0(iVar3, uVar1);
        uVar1 = func_002F64A0(iVar3);
        func_003A0870(iVar3, uVar1);
        uVar1 = func_002F65F0(iVar3);
        func_003A08F0(iVar3, uVar1);
        uVar1 = func_002F6740(iVar3);
        func_003A0970(iVar3, uVar1);
        uVar1 = func_002F59A0(iVar3);
        func_003A09F0(iVar3, uVar1);
        uVar1 = func_002F5730(iVar3);
        func_003A0A70(iVar3, uVar1);
        iVar2 = 0;
        do {
            uVar1 = func_002F47A0(iVar3, iVar2);
            func_003A0B20(iVar3, iVar2, uVar1);
            uVar1 = func_002F4900(iVar3, iVar2);
            func_003A0C50(iVar3, iVar2, uVar1);
            iVar2 = iVar2 + 1;
        } while (iVar2 < 0x35);
        uVar1 = func_002F4660(iVar3);
        func_003A0D10(iVar3, uVar1);
        iVar3 = iVar3 + 1;
    } while (iVar3 < 0x19F);
}

/* 0x003A2F10, 0x10C bytes. */
void func_003A2F10(void)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    do {
        func_003A1F80(iVar2, 4);
        func_003A2000(iVar2, (u8 *)PS2_PTR(0x459EB8));
        func_003A2090(iVar2, 0);
        func_003A2110(iVar2, 0);
        func_003A2190(iVar2, 0);
        func_003A2230(iVar2, 0);
        func_003A22E0(iVar2, 0);
        func_003A2360(iVar2, 0);
        iVar1 = 0;
        do {
            func_003A23E0(iVar2, iVar1, 0);
            iVar1 = iVar1 + 1;
        } while (iVar1 < 5);
        func_003A24C0(iVar2, 0);
        func_003A2540(iVar2, 0);
        func_003A25C0(iVar2, 0);
        iVar1 = 0;
        do {
            func_003A2640(iVar2, iVar1, 0);
            iVar1 = iVar1 + 1;
        } while (iVar1 < 4);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 4);
}

/* 0x003A3020, 0x23C bytes. */
void func_003A3020(void)
{
    int iVar2;
    int uVar1;

    iVar2 = 0;
    do {
        func_0039FCA0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0xB);
    func_0039FCA0(0, 1);
    func_0039FCA0(1, 1);
    func_0039FCA0(2, 1);
    func_0039FCA0(3, 1);
    func_0039FCA0(4, 1);
    func_0039FCA0(5, 1);
    func_0039FCA0(6, 1);
    iVar2 = 0;
    do {
        func_0039FE00(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x1E);
    iVar2 = 0;
    do {
        func_0039FE00(iVar2, 1);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x19);
    iVar2 = 0;
    do {
        func_0039FF60(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 400);
    iVar2 = 0;
    do {
        func_003A00C0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 100);
    iVar2 = 0;
    do {
        uVar1 = func_0039FBF0(iVar2);
        func_003A02C0(uVar1, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x75);
    iVar2 = 0;
    do {
        func_003A1290(iVar2, 0);
        func_003A1350(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x1C);
    iVar2 = 0;
    do {
        func_003A1410(iVar2, 0);
        func_003A15A0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    iVar2 = 0;
    do {
        func_003A16A0(iVar2, 0);
        func_003A1830(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 200);
    iVar2 = 0;
    do {
        func_003A1B60(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0xE6);
    iVar2 = 0;
    do {
        func_003A1CF0(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x18);
    iVar2 = 0;
    do {
        func_003A1E80(iVar2, 0);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x3E);
    iVar2 = 0;
    do {
        func_003A2750(iVar2, 4);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 2);
}

/* 0x003A32C0, 0x160 bytes. */
void func_003A32C0(void)
{
    int iVar2;
    int iVar3;
    int uVar1;

    func_0030CE90(10);
    iVar3 = 0;
    do {
        func_003A0560(iVar3, 0);
        uVar1 = func_002F5E10(iVar3);
        func_003A05F0(iVar3, uVar1);
        uVar1 = func_002F5F60(iVar3);
        func_003A0670(iVar3, uVar1);
        uVar1 = func_002F60B0(iVar3);
        func_003A06F0(iVar3, uVar1);
        uVar1 = func_002F6200(iVar3);
        func_003A0770(iVar3, uVar1);
        uVar1 = func_002F6350(iVar3);
        func_003A07F0(iVar3, uVar1);
        uVar1 = func_002F64A0(iVar3);
        func_003A0870(iVar3, uVar1);
        uVar1 = func_002F65F0(iVar3);
        func_003A08F0(iVar3, uVar1);
        uVar1 = func_002F6740(iVar3);
        func_003A0970(iVar3, uVar1);
        func_003A09F0(iVar3, 0);
        func_003A0A70(iVar3, 0);
        iVar2 = 0;
        do {
            uVar1 = func_002F47A0(iVar3, iVar2);
            func_003A0B20(iVar3, iVar2, uVar1);
            uVar1 = func_002F4900(iVar3, iVar2);
            func_003A0C50(iVar3, iVar2, uVar1);
            iVar2 = iVar2 + 1;
        } while (iVar2 < 0x35);
        func_003A0D10(iVar3, 0);
        iVar3 = iVar3 + 1;
    } while (iVar3 < 0x19F);
}

/* 0x003A3860, 0xB8 bytes. */
void func_003A3860(int param_1, int param_2)
{
    int iVar1;
    int iVar3;
    int iVar4;
    int lVar2;
    u32 uVar5;

    iVar1 = func_003A0440(param_1, param_2);
    uVar5 = 0;
    iVar4 = 0;
    iVar3 = (int)PS2_ADDR(g_00669D60);
    do {
        lVar2 = func_003636F0(iVar4);
        if ((lVar2 != 0) && (uVar5 < *(u32 *)PS2_PTR((iVar3 + 0x8C)))) {
            uVar5 = *(u32 *)PS2_PTR((iVar3 + 0x8C));
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + 0x48;
    } while (iVar4 < 2);
    if (iVar1 < (int)uVar5) {
        func_003A03E0(param_1, param_2, uVar5);
    }
}

/* 0x003A3980, 0x288 bytes. */
void func_003A3980(int param_1)
{
    int iVar4;
    int lVar1;
    int lVar2;
    int uVar3;

    lVar1 = func_002F34E0(param_1);
    lVar2 = func_003A05B0(param_1);
    if (lVar2 < lVar1) {
        func_003A0560(param_1, lVar1);
    }
    lVar1 = func_002F39F0(param_1);
    lVar2 = func_003A0630(param_1);
    if (lVar2 < lVar1) {
        func_003A05F0(param_1, lVar1);
    }
    lVar1 = func_002F4C40(param_1);
    lVar2 = func_003A06B0(param_1);
    if (lVar2 < lVar1) {
        func_003A0670(param_1, lVar1);
    }
    lVar1 = func_002F4DD0(param_1);
    lVar2 = func_003A0730(param_1);
    if (lVar2 < lVar1) {
        func_003A06F0(param_1, lVar1);
    }
    lVar1 = func_002F4F60(param_1);
    lVar2 = func_003A07B0(param_1);
    if (lVar2 < lVar1) {
        func_003A0770(param_1, lVar1);
    }
    lVar1 = func_002F50F0(param_1);
    lVar2 = func_003A0830(param_1);
    if (lVar2 < lVar1) {
        func_003A07F0(param_1, lVar1);
    }
    lVar1 = func_002F5280(param_1);
    lVar2 = func_003A08B0(param_1);
    if (lVar2 < lVar1) {
        func_003A0870(param_1, lVar1);
    }
    lVar1 = func_002F5410(param_1);
    lVar2 = func_003A0930(param_1);
    if (lVar2 < lVar1) {
        func_003A08F0(param_1, lVar1);
    }
    lVar1 = func_002F55A0(param_1);
    lVar2 = func_003A09B0(param_1);
    if (lVar2 < lVar1) {
        func_003A0970(param_1, lVar1);
    }
    lVar1 = func_003A0A30(param_1);
    if (lVar1 == 0) {
        uVar3 = func_002F59A0(param_1);
        func_003A09F0(param_1, uVar3);
    }
    uVar3 = func_002F5730(param_1);
    func_003A0A70(param_1, uVar3);
    iVar4 = 0;
    do {
        lVar1 = func_002F47A0(param_1, iVar4);
        lVar2 = func_003A0BA0(param_1, iVar4);
        if (lVar2 < lVar1) {
            func_003A0B20(param_1, iVar4, lVar1);
        }
        uVar3 = func_002F4900(param_1, iVar4);
        func_003A0C50(param_1, iVar4, uVar3);
        iVar4 = iVar4 + 1;
    } while (iVar4 < 0x35);
    lVar1 = func_002F4660(param_1);
    lVar2 = func_003A0D50(param_1);
    if (lVar2 < lVar1) {
        func_003A0D10(param_1, lVar1);
    }
}

/* 0x003A3CE0, 0xC8 bytes. */
void func_003A3CE0(int param_1)
{
    int iVar5;
    u8 * puVar2;
    int uVar1;
    int uVar3;
    int uVar4;

    uVar3 = func_0039FBF0(param_1);
    puVar2 = (u8 *)func_00328B30(uVar3);
    uVar4 = func_002F57F0(uVar3);
    uVar1 = func_002F5840(uVar4);
    puVar2[0x12] = uVar1;
    func_003A0D90(param_1, *puVar2);
    func_003A0E90(uVar3, puVar2[1]);
    iVar5 = 0;
    do {
        func_003A1040(uVar3, iVar5, puVar2[iVar5 + 2]);
        func_003A1150(uVar3, iVar5, puVar2[iVar5 + 10]);
        iVar5 = iVar5 + 1;
    } while (iVar5 < 8);
    func_003A0F30(uVar3, puVar2[0x12]);
    func_003A11B0(uVar3, puVar2[0x13]);
}

/* 0x003A3DB0, 0x7C bytes. */
void func_003A3DB0(void)
{
    int iVar4;
    int lVar1;
    int uVar2;
    int uVar3;

    iVar4 = 0;
    do {
        lVar1 = func_003636F0(iVar4);
        if (lVar1 != 0) {
            uVar2 = func_00363720(iVar4);
            uVar3 = func_002F5730(uVar2);
            uVar2 = func_0035DB20(uVar2, uVar3);
            uVar2 = func_0039FC30(uVar2);
            func_003A3CE0(uVar2);
        }
        iVar4 = iVar4 + 1;
    } while (iVar4 < 2);
}

/* 0x003A4990, 0x16C bytes. */
void func_003A4990(int param_1)
{
    int iVar2;
    int iVar3;
    u32 * puVar1;
    u32 uVar4;

    puVar1 = (u32 *)func_0019FBC0(param_1);
    func_003A2230(param_1, *puVar1);
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A1F80(param_1, *(u8 *)PS2_PTR((iVar2 + 4)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A2090(param_1, *(u8 *)PS2_PTR((iVar2 + 5)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A2110(param_1, *(u8 *)PS2_PTR((iVar2 + 6)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A2190(param_1, *(u8 *)PS2_PTR((iVar2 + 7)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A22E0(param_1, *(u8 *)PS2_PTR((iVar2 + 8)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A2360(param_1, *(u8 *)PS2_PTR((iVar2 + 9)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A24C0(param_1, *(u8 *)PS2_PTR((iVar2 + 10)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A2540(param_1, *(u8 *)PS2_PTR((iVar2 + 0xB)));
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A25C0(param_1, *(u8 *)PS2_PTR((iVar2 + 0xC)));
    uVar4 = 0;
    do {
        iVar2 = PS2_ADDR(func_0019FBC0(param_1));
        func_003A2640(param_1, uVar4, (1 << (uVar4 & 0x1F) & (u32)*(u8 *)PS2_PTR((iVar2 + 0xD))) != 0);
        uVar4 = uVar4 + 1;
    } while ((int)uVar4 < 4);
    iVar2 = 0;
    do {
        iVar3 = PS2_ADDR(func_0019FBC0(param_1));
        func_003A23E0(param_1, iVar2, *(u8 *)PS2_PTR((iVar2 + iVar3 + 0xE)));
        iVar2 = iVar2 + 1;
    } while (iVar2 < 5);
    iVar2 = PS2_ADDR(func_0019FBC0(param_1));
    func_003A2000(param_1, (u8 *)PS2_PTR(iVar2 + 0x13));
}

/* 0x003A4BC0, 0x88 bytes, matching. */
void func_003A4BC0(void)
{
    func_003A34C0();
    func_003A3690();
    func_003A3710();
    func_003A3760();
    func_003A3E30();
    func_003A48E0();
    func_003A3EB0();
    func_003A4800();
    func_003A4830();
    func_003A4860();
    func_003A4890();
    func_003A4970();
    func_003A4980();
    func_003A2810(0, 1);
}

/* 0x003A4C50, 0xC0 bytes, matching. */
void func_003A4C50(int param_1)
{
    func_003A3420();
    func_003A34C0();
    func_003A3690();
    func_003A3710();
    func_003A3760();
    func_003A3C10();
    func_003A3E30();
    func_003A48E0();
    func_003A3EB0();
    func_003A3F20();
    func_003A47E0(param_1);
    func_003A4800();
    func_003A4830();
    func_003A4860();
    func_003A4890();
    func_003A4970();
    func_003A4980();
    func_003A4B00();
    func_003A4B40();
    func_003A2810(0, 1);
}

/* 0x003A4F40, 0xD0 bytes. */
void func_003A4F40(void)
{
    int iVar4;
    int iVar5;
    u8 * puVar2;
    int uVar1;
    int uVar3;

    iVar4 = 0;
    do {
        uVar3 = func_0039FBF0(iVar4);
        puVar2 = (u8 *)func_00328B30(uVar3);
        uVar1 = func_003A0DD0(iVar4);
        *puVar2 = uVar1;
        uVar1 = func_003A0EC0(uVar3);
        puVar2[1] = uVar1;
        iVar5 = 0;
        do {
            uVar1 = func_003A1070(uVar3, iVar5);
            puVar2[iVar5 + 2] = uVar1;
            uVar1 = func_003A1180(uVar3, iVar5);
            puVar2[iVar5 + 10] = uVar1;
            iVar5 = iVar5 + 1;
        } while (iVar5 < 8);
        uVar1 = func_003A0F60(uVar3);
        puVar2[0x12] = uVar1;
        uVar1 = func_003A1260(uVar3);
        iVar4 = iVar4 + 1;
        puVar2[0x13] = uVar1;
    } while (iVar4 < 0x75);
}

/* 0x003A5010, 0x228 bytes. */
void func_003A5010(void)
{
    int iVar4;
    int iVar5;
    int iVar9;
    int lVar6;
    u32 * puVar3;
    int uVar1;
    u32 uVar2;
    int uVar7;
    u32 uVar8;

    iVar9 = 0;
    do {
        uVar2 = func_003A2290(iVar9);
        puVar3 = (u32 *)func_0019FBC0(iVar9);
        *puVar3 = uVar2;
        uVar1 = func_003A1FC0(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 4)) = uVar1;
        uVar1 = func_003A20D0(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 5)) = uVar1;
        uVar1 = func_003A2150(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 6)) = uVar1;
        uVar1 = func_003A21D0(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 7)) = uVar1;
        uVar1 = func_003A2320(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 8)) = uVar1;
        uVar1 = func_003A23A0(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 9)) = uVar1;
        uVar1 = func_003A2500(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 10)) = uVar1;
        uVar1 = func_003A2580(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 0xB)) = uVar1;
        uVar1 = func_003A2600(iVar9);
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        *(u8 *)PS2_PTR((iVar4 + 0xC)) = uVar1;
        uVar8 = 0;
        do {
            lVar6 = func_003A26E0(iVar9, uVar8);
            if (lVar6 == 0) {
                iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
                *(u8 *)PS2_PTR((iVar4 + 0xD)) = *(u8 *)PS2_PTR((iVar4 + 0xD)) & ~(u8)(1 << (uVar8 & 0x1F));
            }
            else {
                iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
                *(u8 *)PS2_PTR((iVar4 + 0xD)) = *(u8 *)PS2_PTR((iVar4 + 0xD)) | (u8)(1 << (uVar8 & 0x1F));
            }
            uVar8 = uVar8 + 1;
        } while ((int)uVar8 < 4);
        iVar4 = 0;
        do {
            uVar1 = func_003A2450(iVar9, iVar4);
            iVar5 = PS2_ADDR(func_0019FBC0(iVar9));
            *(u8 *)PS2_PTR((iVar4 + iVar5 + 0xE)) = uVar1;
            iVar4 = iVar4 + 1;
        } while (iVar4 < 5);
        uVar7 = PS2_ADDR(func_003A2050(iVar9));
        iVar4 = PS2_ADDR(func_0019FBC0(iVar9));
        func_00120928(PS2_PTR(iVar4 + 0x13), PS2_PTR(uVar7));
        iVar9 = iVar9 + 1;
    } while (iVar9 < 4);
    iVar9 = 0;
    do {
        uVar7 = func_003A27B0(iVar9);
        func_00329450(iVar9, uVar7);
        iVar9 = iVar9 + 1;
    } while (iVar9 < 2);
}

/* 0x003A54A0, 0x1A4 bytes. */
void func_003A54A0(int param_1)
{
    int iVar2;
    int uVar1;

    uVar1 = func_003A05B0(param_1);
    func_002F3440(param_1, uVar1);
    uVar1 = func_003A0630(param_1);
    func_002F3960(param_1, uVar1);
    uVar1 = func_003A06B0(param_1);
    func_002F4BB0(param_1, uVar1);
    uVar1 = func_003A0730(param_1);
    func_002F4D40(param_1, uVar1);
    uVar1 = func_003A07B0(param_1);
    func_002F4ED0(param_1, uVar1);
    uVar1 = func_003A0830(param_1);
    func_002F5060(param_1, uVar1);
    uVar1 = func_003A08B0(param_1);
    func_002F51F0(param_1, uVar1);
    uVar1 = func_003A0930(param_1);
    func_002F5380(param_1, uVar1);
    uVar1 = func_003A09B0(param_1);
    func_002F5510(param_1, uVar1);
    uVar1 = func_003A0A30(param_1);
    func_002F5930(param_1, uVar1);
    uVar1 = func_003A0AB0(param_1);
    func_002F56A0(param_1, uVar1);
    iVar2 = 0;
    do {
        uVar1 = func_003A0BA0(param_1, iVar2);
        func_002F4820(param_1, iVar2, uVar1);
        uVar1 = func_003A0CB0(param_1, iVar2);
        func_002F4980(param_1, iVar2, uVar1);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x35);
    uVar1 = func_003A0D50(param_1);
    func_002F46D0(param_1, uVar1);
    func_003A4E50(param_1);
    if ((-1 < param_1) && (param_1 < 0x1C)) {
        uVar1 = func_003A12F0(param_1);
        func_00328A00(param_1, uVar1);
        uVar1 = func_003A13B0(param_1);
        func_00328AA0(param_1, uVar1);
    }
}

/* 0x003A5650, 0x424 bytes. */
void func_003A5650(int param_1)
{
    int lVar1;
    int lVar2;
    int uVar3;

    if (((399 < param_1 && param_1 < 0x19F) && (lVar1 = func_0039E650((int)param_1 + -400), lVar1 != 0)
            ) && (lVar1 = func_002F59A0(param_1), lVar1 == 0)) {
        lVar1 = func_002F39F0(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F39F0(param_1);
        }
        lVar2 = func_002F5D30(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F5D30(param_1);
        }
        else {
            lVar1 = func_002F39F0(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F39F0(param_1);
            }
        }
        func_002F3960(param_1, uVar3);
        lVar1 = func_002F4C40(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F4C40(param_1);
        }
        lVar2 = func_002F5E80(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F5E80(param_1);
        }
        else {
            lVar1 = func_002F4C40(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F4C40(param_1);
            }
        }
        func_002F4BB0(param_1, uVar3);
        lVar1 = func_002F4DD0(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F4DD0(param_1);
        }
        lVar2 = func_002F5FD0(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F5FD0(param_1);
        }
        else {
            lVar1 = func_002F4DD0(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F4DD0(param_1);
            }
        }
        func_002F4D40(param_1, uVar3);
        lVar1 = func_002F4F60(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F4F60(param_1);
        }
        lVar2 = func_002F6120(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F6120(param_1);
        }
        else {
            lVar1 = func_002F4F60(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F4F60(param_1);
            }
        }
        func_002F4ED0(param_1, uVar3);
        lVar1 = func_002F50F0(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F50F0(param_1);
        }
        lVar2 = func_002F6270(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F6270(param_1);
        }
        else {
            lVar1 = func_002F50F0(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F50F0(param_1);
            }
        }
        func_002F5060(param_1, uVar3);
        lVar1 = func_002F5280(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F5280(param_1);
        }
        lVar2 = func_002F63C0(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F63C0(param_1);
        }
        else {
            lVar1 = func_002F5280(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F5280(param_1);
            }
        }
        func_002F51F0(param_1, uVar3);
        lVar1 = func_002F5410(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F5410(param_1);
        }
        lVar2 = func_002F6510(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F6510(param_1);
        }
        else {
            lVar1 = func_002F5410(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F5410(param_1);
            }
        }
        func_002F5380(param_1, uVar3);
        lVar1 = func_002F55A0(param_1);
        if (lVar1 < 1) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_002F55A0(param_1);
        }
        lVar2 = func_002F6660(param_1);
        if (lVar2 < lVar1) {
            uVar3 = func_002F6660(param_1);
        }
        else {
            lVar1 = func_002F55A0(param_1);
            if (lVar1 < 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = func_002F55A0(param_1);
            }
        }
        func_002F5510(param_1, uVar3);
    }
}

/* 0x003A5C40, 0x1D8 bytes. */
void func_003A5C40(int param_1)
{
    int iVar1;
    int iVar2;
    int iVar3;

    *(u32 *)(g_007BACC4 + 0x6C) = 0;
    *(u32 *)(g_007BACC4 + 0x70) = 0;
    *(u32 *)(g_007BACC4 + 0x74) = 0;
    *(u32 *)(g_007BACC4 + 0x78) = 0;
    *(u32 *)(g_007BACC4 + 0x7C) = 0;
    *(u32 *)(g_007BACC4 + 0x80) = 0;
    *(u32 *)(g_007BACC4 + 0x104) = 0;
    *(u32 *)(g_007BACC4 + 0x108) = 0;
    *(u32 *)(g_007BACC4 + 0x120) = 0;
    *(u32 *)(g_007BACC4 + 0x10C) = 0;
    *(u32 *)(g_007BACC4 + 0x114) = 0;
    *(u32 *)(g_007BACC4 + 0x118) = 0;
    *(u32 *)(g_007BACC4 + 0x11C) = 0;
    *(u32 *)(g_007BACC4 + 0x124) = 0;
    *(u32 *)(g_007BACC4 + 0x128) = 0xFFFFFFFF;
    *(u32 *)(g_007BACC4 + 0x88) = 0xFFFFFFFF;
    *(u32 *)(g_007BACC4 + 0x94) = 0;
    *(u32 *)(g_007BACC4 + 0x8C) = 1;
    *(u32 *)(g_007BACC4 + 0xFC) = 0;
    *(u32 *)(g_007BACC4 + 0x100) = 0;
    *(u32 *)(g_007BACC4 + 0x90) = 1;
    *(u32 *)(g_007BACC4 + 0x84) = param_1;
    func_003A5C10();
    func_003A5BA0();
    iVar3 = 0;
    iVar2 = (int)PS2_ADDR(g_007BAC40);
    iVar1 = iVar2;
    do {
        *(u32 *)PS2_PTR((iVar2 + 0x11C)) = 0;
        iVar3 = iVar3 + 5;
        *(u8 *)PS2_PTR((iVar1 + 0x1B0)) = 0xFF;
        *(u8 *)PS2_PTR((iVar1 + 0x1C9)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1FB)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x214)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1E2)) = 0x1E;
        *(u32 *)PS2_PTR((iVar2 + 0x120)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1B1)) = 0xFF;
        *(u8 *)PS2_PTR((iVar1 + 0x1CA)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1FC)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x215)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1E3)) = 0x1E;
        *(u32 *)PS2_PTR((iVar2 + 0x124)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1B2)) = 0xFF;
        *(u8 *)PS2_PTR((iVar1 + 0x1CB)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1FD)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x216)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1E4)) = 0x1E;
        *(u32 *)PS2_PTR((iVar2 + 0x128)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1B3)) = 0xFF;
        *(u8 *)PS2_PTR((iVar1 + 0x1CC)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1FE)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x217)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1E5)) = 0x1E;
        *(u32 *)PS2_PTR((iVar2 + 300)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1B4)) = 0xFF;
        iVar2 = iVar2 + 0x14;
        *(u8 *)PS2_PTR((iVar1 + 0x1CD)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1FF)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x218)) = 0;
        *(u8 *)PS2_PTR((iVar1 + 0x1E6)) = 0x1E;
        iVar1 = iVar1 + 5;
    } while (iVar3 < 0x19);
    func_003A9170();
    *(u32 *)(g_007BACC4) = PS2_ADDR(func_001026D0(1, *(u32 *)(g_00459EF0 + param_1 * 4), 0, 1, 0, 0, (char *)PS2_PTR(0x45B3E0), 0x451));
    func_00102960(1);
}

/* 0x003A6110, 0xD8 bytes. */
void func_003A6110(int param_1, int param_2)
{
    int bVar1;
    int iVar3;
    int iVar4;
    u8 * pbVar6;
    u32 * puVar7;
    int uVar2;
    u32 uVar5;
    u32 uVar8;

    iVar4 = PS2_ADDR(func_00106F10((u8 *)PS2_PTR(*(u32 *)g_007BACC4 +
                                              *(int *)PS2_PTR(((*(u32 *)(g_007BACC4)) + 8)) * *(int *)PS2_PTR((param_1 * 8 + (*(u32 *)(g_007BACC4)) + 0x78)))));
    uVar2 = *(u16 *)PS2_PTR((iVar4 + 0xC));
    iVar3 = *(int *)PS2_PTR((iVar4 + 8));
    if (0x1D < param_2) {
        param_2 = 0x18;
    }
    uVar8 = 0;
    pbVar6 = g_0045AD90;
    puVar7 = (u32 *)PS2_PTR(((int)param_2 * 0x28 + 0x45A980));
    do {
        uVar5 = func_003A60F0(uVar8 & 0xFF);
        bVar1 = *pbVar6;
        uVar8 = uVar8 + 1;
        pbVar6 = pbVar6 + 1;
        *(u32 *)PS2_PTR((iVar4 + (u32)uVar2 + iVar3 + (uVar5 & 0xFF) * 4)) = (u32)bVar1 << 0x18 | *puVar7;
        puVar7 = puVar7 + 1;
    } while ((int)uVar8 < 10);
}

/* 0x003A6FE0, 0xE8 bytes. */
void func_003A6FE0(void)
{
    int bVar3;
    int iVar1;
    int iVar2;
    int iVar4;
    int iVar6;
    int iVar7;
    u32 uVar5;

    iVar7 = 0;
    iVar6 = (int)PS2_ADDR(g_007BAC40);
    uVar5 = *(u32 *)g_007BADC4 / 5;
    do {
        iVar1 = *(int *)PS2_PTR((iVar6 + 0x88));
        iVar2 = *(int *)PS2_PTR((iVar6 + 0x8C));
        bVar3 = false;
        if (-1 < iVar1) {
            iVar4 = func_0030AB90();
            bVar3 = iVar1 < iVar4;
        }
        if (bVar3) {
            bVar3 = false;
            if (-1 < iVar2) {
                iVar4 = func_0030AB90();
                bVar3 = iVar2 < iVar4;
            }
            if (bVar3) {
                func_003A64A0(iVar1, iVar2, uVar5 % 10, 0x80);
            }
        }
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + 8;
    } while (iVar7 < 0xD);
}

/* 0x003A77C0, 0x110 bytes. */
void func_003A77C0(int param_1, int param_2)
{
    int iVar2;
    int iVar7;
    u8 * pbVar5;
    u32 * puVar6;
    int uVar1;
    u32 uVar3;
    u32 uVar4;

    iVar2 = PS2_ADDR(func_00106F10((u8 *)PS2_PTR(*(u32 *)g_007BACC4 + *(int *)PS2_PTR((*(u32 *)g_007BACC4 + 8)) * *(int *)PS2_PTR((*(u32 *)g_007BACC4 + 0x28)))));
    uVar1 = *(u16 *)PS2_PTR((iVar2 + 0xC));
    iVar7 = *(int *)PS2_PTR((iVar2 + 8));
    uVar3 = func_003A60F0((param_1 & 0x1F) << 3);
    puVar6 = (u32 *)PS2_PTR((iVar2 + (u32)uVar1 + iVar7 + (uVar3 & 0xFF) * 4));
    if (0x1F < param_2) {
        param_2 = 0x18;
    }
    pbVar5 = (g_0045A830 + 0x100);
    uVar3 = *(u32 *)(g_0045A830 + (int)param_2 * 4);
    iVar7 = 0;
    do {
        if (param_2 == 0x1E) {
            uVar4 = 0;
        }
        else if ((param_2 == 0x1A) || (param_2 == 0x1F)) {
            uVar4 = (u32)(u8)((g_0045A830 + 0x107))[-iVar7] << 0x18;
        }
        else {
            uVar4 = (u32)*pbVar5 << 0x18;
        }
        *puVar6 = uVar3 & 0xFFFFFF | uVar4;
        iVar7 = iVar7 + 1;
        pbVar5 = pbVar5 + 1;
        puVar6 = puVar6 + 1;
    } while (iVar7 < 8);
}

/* 0x003A78E0, 0x128 bytes. */
void func_003A78E0(int param_1, int param_2, int param_3)
{
    int iVar2;
    int iVar7;
    u8 * pbVar5;
    u32 * puVar6;
    int uVar1;
    u32 uVar3;
    u32 uVar4;

    iVar2 = PS2_ADDR(func_00106F10((u8 *)PS2_PTR(*(u32 *)g_007BACC4 + *(int *)PS2_PTR((*(u32 *)g_007BACC4 + 8)) * *(int *)PS2_PTR((*(u32 *)g_007BACC4 + 0x20)))));
    uVar1 = *(u16 *)PS2_PTR((iVar2 + 0xC));
    iVar7 = *(int *)PS2_PTR((iVar2 + 8));
    uVar3 = func_003A60F0(((u32)param_1 & 0x1F) << 3);
    puVar6 = (u32 *)PS2_PTR((iVar2 + (u32)uVar1 + iVar7 + (uVar3 & 0xFF) * 4));
    if (0x1F < param_2) {
        param_2 = 0x18;
    }
    iVar7 = 0;
    *(char *)PS2_PTR(((u32)param_1 + 0x7BAE22)) = (char)param_2;
    pbVar5 = (g_0045A8B0 + 0x88);
    uVar3 = *(u32 *)(g_0045A8B0 + (int)param_2 * 4);
    do {
        if (param_2 == 0x1E) {
            uVar4 = 0;
        }
        else {
            uVar4 = (u32)*pbVar5 << 0x18;
        }
        *puVar6 = uVar3 & 0xFFFFFF | uVar4;
        iVar7 = iVar7 + 1;
        pbVar5 = pbVar5 + 1;
        puVar6 = puVar6 + 1;
    } while (iVar7 < 8);
    if (param_3 == 0) {
        param_2 = 0x19;
    }
    if (param_2 == 0x1E) {
        param_2 = 0x19;
    }
    func_003A77C0(param_1, param_2);
}

/* 0x003A7C70, 0x120 bytes. */
void func_003A7C70(void)
{
    int bVar1;
    int iVar3;
    int iVar7;
    int iVar8;
    int lVar4;
    int lVar5;
    int uVar2;
    int uVar6;

    iVar7 = 0;
    iVar8 = (int)PS2_ADDR(g_007BAC40);
    do {
        bVar1 = false;
        *(u8 *)PS2_PTR((iVar8 + 0x1B0)) = 0xFF;
        if ((-1 < iVar7) && (iVar3 = func_0030AB90(), iVar7 < iVar3)) {
            bVar1 = true;
        }
        if (bVar1) {
            lVar4 = func_0030AFF0(iVar7);
            bVar1 = false;
            if (-1 < lVar4) {
                lVar5 = func_0030AB90();
                bVar1 = lVar4 < lVar5;
            }
            if (bVar1) {
                uVar6 = func_002F8F20(lVar4);
                uVar2 = func_002F6850(uVar6);
                *(u8 *)PS2_PTR((iVar8 + 0x1B0)) = uVar2;
            }
        }
        iVar7 = iVar7 + 1;
        iVar8 = iVar8 + 1;
    } while (iVar7 < 0x19);
    func_003A7A10();
    func_003A7AC0();
    func_003A7B60();
    lVar4 = func_00327D60();
    bVar1 = false;
    if (-1 < lVar4) {
        lVar5 = func_0030AB90();
        bVar1 = lVar4 < lVar5;
    }
    lVar5 = -1;
    if (bVar1) {
        lVar5 = lVar4;
    }
    func_003A9060(lVar5);
}

/* 0x003A7ED0, 0x120 bytes. */
void func_003A7ED0(void)
{
    int bVar1;
    int iVar3;
    int iVar7;
    int iVar8;
    int lVar4;
    int lVar5;
    int uVar2;
    int uVar6;

    iVar7 = 0;
    iVar8 = (int)PS2_ADDR(g_007BAC40);
    do {
        bVar1 = false;
        *(u8 *)PS2_PTR((iVar8 + 0x1B0)) = 0xFF;
        if ((-1 < iVar7) && (iVar3 = func_0030AB90(), iVar7 < iVar3)) {
            bVar1 = true;
        }
        if (bVar1) {
            lVar4 = func_0030AFF0(iVar7);
            bVar1 = false;
            if (-1 < lVar4) {
                lVar5 = func_0030AB90();
                bVar1 = lVar4 < lVar5;
            }
            if (bVar1) {
                uVar6 = func_002F8F20(lVar4);
                uVar2 = func_002F6850(uVar6);
                *(u8 *)PS2_PTR((iVar8 + 0x1B0)) = uVar2;
            }
        }
        iVar7 = iVar7 + 1;
        iVar8 = iVar8 + 1;
    } while (iVar7 < 0x19);
    func_003A7A10();
    func_003A7AC0();
    func_003A7B60();
    lVar4 = func_00327D60();
    bVar1 = false;
    if (-1 < lVar4) {
        lVar5 = func_0030AB90();
        bVar1 = lVar4 < lVar5;
    }
    lVar5 = -1;
    if (bVar1) {
        lVar5 = lVar4;
    }
    func_003A9060(lVar5);
}

/* 0x003A83A0, 0xC0 bytes. */
int func_003A83A0(int param_1, int param_2)
{
    int iVar2;
    u32 uVar1;
    u32 uVar3;
    u32 uVar4;

    uVar1 = *(u32 *)((g_0045A894 + 0x1C) + param_2 * 4);
    iVar2 = *(int *)PS2_PTR((param_1 * 4 + 0x7BAD5C));
    uVar4 = *(u32 *)g_0045A894 >> 8 & 0xFF;
    uVar3 = *(u32 *)g_0045A894 >> 0x10 & 0xFF;
    return (*(u32 *)g_0045A894 & 0xFF) - (iVar2 * ((*(u32 *)g_0045A894 & 0xFF) - (uVar1 & 0xFF))) / 100 |
                  (uVar3 - (iVar2 * (uVar3 - (uVar1 >> 0x10 & 0xFF))) / 100) * 0x10000 |
                  (uVar4 - (iVar2 * (uVar4 - (uVar1 >> 8 & 0xFF))) / 100) * 0x100;
}

/* 0x003A8B00, 0x90 bytes. */
void func_003A8B00(void)
{
    if (*(u32 *)(g_007BADC8 + 0x20) == 2) {
        *(u32 *)(g_007BADC8 + 0x20) = 0;
        *(u32 *)(g_007BADC8 + 0x24) = 0xFFFFFFFF;
    }
    else if (*(u32 *)(g_007BADC8 + 0x20) == 1) {
        func_003A7C70();
        *(u32 *)(g_007BADC8 + 0x20) = *(u32 *)(g_007BADC8 + 0x20) + 1;
    }
    else if (*(u32 *)(g_007BADC8 + 0x20) == 0) {
        *(u32 *)(g_007BADC8 + 0x20) = 1;
        *(u32 *)(g_007BADC8) = 0;
    }
}

/* 0x003A8D10, 0xAC bytes. */
void func_003A8D10(void)
{
    if (*(u32 *)(g_007BADC8 + 0x20) == 2) {
        *(u32 *)(g_007BADC8 + 0x20) = 0;
        *(u32 *)(g_007BADC8 + 0x24) = 0xFFFFFFFF;
    }
    else if (*(u32 *)(g_007BADC8 + 0x20) == 1) {
        func_003A7C70();
        func_003A9010(0);
        func_003A97C0((int *)(g_007BACB8), 1, 1);
        *(u32 *)(g_007BADC8 + 0x20) = *(u32 *)(g_007BADC8 + 0x20) + 1;
    }
    else if (*(u32 *)(g_007BADC8 + 0x20) == 0) {
        *(u32 *)(g_007BADC8 + 0x20) = 1;
        *(u32 *)(g_007BADC8) = 0;
    }
}

/* 0x003A8DC0, 0x244 bytes. */
int func_003A8DC0(void)
{
    int bVar1;
    int bVar2;
    int iVar4;
    int iVar5;
    u32 uVar3;

    bVar1 = false;
    bVar2 = false;
    if (*(u32 *)(g_007BACB4 + 0x138) == 2) {
        func_003A8D10();
        uVar3 = 0;
    }
    else if (*(u32 *)(g_007BACB4 + 0x138) == 1) {
        func_003A8B90();
        uVar3 = 0;
    }
    else if (*(u32 *)(g_007BACB4 + 0x138) == 0) {
        func_003A8B00();
        uVar3 = 0;
    }
    else {
        iVar5 = 0;
        iVar4 = (int)PS2_ADDR(g_007BAC40);
        do {
            if (*(char *)PS2_PTR((iVar4 + 0x1FB)) == 0) {
                if (*(char *)PS2_PTR((iVar4 + 0x214)) != 0) {
                    func_003A89F0(iVar5);
                    bVar2 = true;
                }
            }
            else {
                func_003A8240(iVar5);
                bVar1 = true;
            }
            func_003A86F0(iVar5);
            iVar5 = iVar5 + 1;
            iVar4 = iVar4 + 1;
        } while (iVar5 < 0x19);
        if (bVar1) {
            *(u32 *)(g_007BACB4 + 0xA4) = *(u32 *)(g_007BACB4 + 0xA4) + 1;
            if (0x3F < *(u32 *)(g_007BACB4 + 0xA4)) {
                *(u32 *)(g_007BACB4 + 0xA4) = 0;
            }
        }
        else {
            *(u32 *)(g_007BACB4 + 0xA4) = 0;
        }
        if (bVar2) {
            *(u32 *)(g_007BACB4 + 0x10C) = *(u32 *)(g_007BACB4 + 0x10C) + 1;
            if (0x22 < *(u32 *)(g_007BACB4 + 0x10C)) {
                *(u32 *)(g_007BACB4 + 0x10C) = 0;
            }
        }
        else {
            *(u32 *)(g_007BACB4 + 0x10C) = 0;
        }
        *(u32 *)(g_007BACB4 + 0x110) = *(u32 *)(g_007BACB4 + 0x110) + 1;
        if (0x31 < *(u32 *)(g_007BACB4 + 0x110)) {
            *(u32 *)(g_007BACB4 + 0x110) = 0;
        }
        if ((*(u32 *)g_007BACB4 != -1) && (*(u32 *)g_007BACB4 = *(u32 *)g_007BACB4 + 1, 99 < *(u32 *)g_007BACB4)) {
            func_003A5C10();
        }
        iVar4 = func_003A8AD0(*(u32 *)(g_007BACB4 + 0xA0));
        if (*(u32 *)(g_007BACB4 + 0x7C) != iVar4) {
            bVar1 = false;
            if (*(u32 *)(g_007BACB4 + 0x7C) < iVar4) {
                *(u32 *)(g_007BACB4 + 0x7C) = *(u32 *)(g_007BACB4 + 0x7C) + 0xC;
                if (iVar4 <= *(u32 *)(g_007BACB4 + 0x7C)) {
                    bVar1 = true;
                }
            }
            else {
                *(u32 *)(g_007BACB4 + 0x7C) = *(u32 *)(g_007BACB4 + 0x7C) + -0xC;
                if (*(u32 *)(g_007BACB4 + 0x7C) < iVar4) {
                    bVar1 = true;
                }
            }
            if (bVar1) {
                *(u32 *)(g_007BACB4 + 0x9C) = *(u32 *)(g_007BACB4 + 0xA0);
                *(u32 *)(g_007BACB4 + 0x7C) = iVar4;
            }
        }
        uVar3 = 1;
    }
    return uVar3;
}

/* 0x003A91F0, 0xD8 bytes. */
void func_003A91F0(void)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    iVar1 = (int)PS2_ADDR(g_007BAC40);
    do {
        iVar2 = iVar2 + 6;
        *(u32 *)PS2_PTR((iVar1 + 4)) = *(u32 *)PS2_PTR((iVar1 + 0x88));
        *(u32 *)PS2_PTR((iVar1 + 8)) = *(u32 *)PS2_PTR((iVar1 + 0x8C));
        *(u32 *)PS2_PTR((iVar1 + 0xC)) = *(u32 *)PS2_PTR((iVar1 + 0x90));
        *(u32 *)PS2_PTR((iVar1 + 0x10)) = *(u32 *)PS2_PTR((iVar1 + 0x94));
        *(u32 *)PS2_PTR((iVar1 + 0x14)) = *(u32 *)PS2_PTR((iVar1 + 0x98));
        *(u32 *)PS2_PTR((iVar1 + 0x18)) = *(u32 *)PS2_PTR((iVar1 + 0x9C));
        *(u32 *)PS2_PTR((iVar1 + 0x1C)) = *(u32 *)PS2_PTR((iVar1 + 0xA0));
        *(u32 *)PS2_PTR((iVar1 + 0x20)) = *(u32 *)PS2_PTR((iVar1 + 0xA4));
        *(u32 *)PS2_PTR((iVar1 + 0x24)) = *(u32 *)PS2_PTR((iVar1 + 0xA8));
        *(u32 *)PS2_PTR((iVar1 + 0x28)) = *(u32 *)PS2_PTR((iVar1 + 0xAC));
        *(u32 *)PS2_PTR((iVar1 + 0x2C)) = *(u32 *)PS2_PTR((iVar1 + 0xB0));
        *(u32 *)PS2_PTR((iVar1 + 0x30)) = *(u32 *)PS2_PTR((iVar1 + 0xB4));
        iVar1 = iVar1 + 0x30;
    } while (iVar2 < 7);
    iVar2 = iVar2 * 8;
    *(u32 *)PS2_PTR((iVar2 + 0x7BAC44)) = *(u32 *)PS2_PTR((iVar2 + 0x7BACC8));
    *(u32 *)PS2_PTR((iVar2 + 0x7BAC48)) = *(u32 *)PS2_PTR((iVar2 + 0x7BACCC));
    func_003A9170();
}

/* 0x003A9510, 0xF8 bytes. */
void func_003A9510(int *param_1, int param_2, int param_3)
{
    int bVar4;
    int iVar5;
    int iVar6;
    int lVar1;
    int * piVar3;
    int uVar2;

    func_003A7C10();
    iVar6 = 0;
    lVar1 = func_0030AB90();
    if (0 < lVar1) {
        do {
            bVar4 = false;
            iVar5 = 0;
            if (0 < param_2) {
                piVar3 = param_1;
                do {
                    if (iVar6 == *piVar3) {
                        bVar4 = true;
                    }
                    iVar5 = iVar5 + 1;
                    piVar3 = piVar3 + 1;
                } while (iVar5 < param_2);
            }
            if (bVar4) {
                uVar2 = func_0030AFF0(iVar6);
                uVar2 = func_002F9990(uVar2);
                func_003A78E0(iVar6, uVar2, 1);
                func_003A80F0(iVar6, 1);
            }
            else if (param_3 != 0) {
                func_003A8000(iVar6);
            }
            iVar6 = iVar6 + 1;
            iVar5 = func_0030AB90();
        } while (iVar6 < iVar5);
    }
    func_003A80A0(1);
}

/* 0x003AA920, 0x390 bytes. */
void func_003AA920(void)
{
    int iVar1;
    int iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    u32 uVar2;

    iVar1 = func_0021A630();
    if (*(int *)PS2_PTR((iVar1 + 0x1664)) == 0) {
        *(u32 *)PS2_PTR((iVar1 + 0x1AE0)) = 0;
    }
    else {
        uVar2 = func_003A9B00();
        *(u32 *)PS2_PTR((iVar1 + 0x1AE0)) = uVar2;
    }
    if (*(int *)PS2_PTR((iVar1 + 0x1664)) == 0) {
        *(u32 *)PS2_PTR((iVar1 + 0x1AE4)) = 0;
    }
    else {
        uVar2 = func_003A9BA0();
        *(u32 *)PS2_PTR((iVar1 + 0x1AE4)) = uVar2;
    }
    if (*(int *)PS2_PTR((iVar1 + 0x1664)) == 0) {
        iVar3 = 0;
        *(u32 *)PS2_PTR((iVar1 + 0x1AE8)) = 0;
    }
    else {
        iVar3 = func_003A9C20();
        *(int *)PS2_PTR((iVar1 + 0x1AE8)) = iVar3;
    }
    iVar3 = iVar3 + *(int *)PS2_PTR((iVar1 + 0x1AE0)) + *(int *)PS2_PTR((iVar1 + 0x1AE4));
    *(int *)PS2_PTR((iVar1 + 0x1AEC)) = iVar3;
    if (iVar3 < 1) {
        iVar4 = 0;
    }
    else {
        iVar4 = iVar3;
    }
    if (iVar4 < 10000) {
        if (iVar3 < 1) {
            iVar3 = 0;
        }
    }
    else {
        iVar3 = 9999;
    }
    *(int *)PS2_PTR((iVar1 + 0x1AEC)) = iVar3;
    if (*(int *)PS2_PTR((iVar1 + 0x1664)) == 0) {
        *(u32 *)PS2_PTR((iVar1 + 0x1AEC)) = 0;
    }
    uVar2 = func_00362290(1);
    *(u32 *)PS2_PTR((iVar1 + 0x1AF0)) = uVar2;
    uVar2 = func_0036B980(0);
    *(u32 *)PS2_PTR((iVar1 + 0x1AF4)) = uVar2;
    if ((*(u32 *)g_00669DB8 == 0) && (*(int *)PS2_PTR((iVar1 + 0x1664)) != 0)) {
        if (*(int *)PS2_PTR((iVar1 + 0x1664)) == 0) {
            iVar3 = (*(int *)PS2_PTR((iVar1 + 0x1AE0)) / 100) * 100;
            if (iVar3 < 1) {
                iVar4 = 0;
            }
            else {
                iVar4 = iVar3;
            }
            if (iVar4 < 0x12D) {
                if (iVar3 < 1) {
                    iVar3 = 0;
                }
            }
            else {
                iVar3 = 300;
            }
            *(int *)PS2_PTR((iVar1 + 0x1AF8)) = iVar3;
        }
        else {
            iVar3 = *(int *)PS2_PTR((iVar1 + 0x1AE0)) / 10;
            if (iVar3 < 0x65) {
                iVar4 = 100;
            }
            else {
                iVar4 = iVar3;
            }
            if (iVar4 < 0x12D) {
                if (iVar3 < 0x65) {
                    iVar3 = 100;
                }
            }
            else {
                iVar3 = 300;
            }
            *(int *)PS2_PTR((iVar1 + 0x1AF8)) = iVar3;
        }
        iVar4 = *(int *)PS2_PTR((iVar1 + 0x1AE4));
        if (iVar4 < 1) {
            iVar6 = 0;
        }
        else {
            iVar6 = iVar4;
        }
        if (iVar6 < 0x385) {
            if (iVar4 < 1) {
                iVar4 = 0;
            }
        }
        else {
            iVar4 = 900;
        }
        *(int *)PS2_PTR((iVar1 + 0x1AFC)) = iVar4;
        if (*(int *)PS2_PTR((iVar1 + 0x1664)) == 0) {
            iVar6 = (*(int *)PS2_PTR((iVar1 + 0x1AE8)) / 100) * 100;
            if (iVar6 < 1) {
                iVar5 = 0;
            }
            else {
                iVar5 = iVar6;
            }
            if (iVar5 < 0x385) {
                if (iVar6 < 1) {
                    iVar6 = 0;
                }
            }
            else {
                iVar6 = 900;
            }
        }
        else {
            iVar6 = *(int *)PS2_PTR((iVar1 + 0x1AE8));
            if (iVar6 < 0) {
                iVar6 = iVar6 + 1;
            }
            iVar6 = iVar6 >> 1;
            if (iVar6 < 1) {
                iVar5 = 0;
            }
            else {
                iVar5 = iVar6;
            }
            if (iVar5 < 0x385) {
                if (iVar6 < 1) {
                    iVar6 = 0;
                }
            }
            else {
                iVar6 = 900;
            }
        }
        *(int *)PS2_PTR((iVar1 + 0x1B00)) = iVar6;
        iVar6 = iVar6 + (iVar3 - iVar4);
        *(int *)PS2_PTR((iVar1 + 0x1B04)) = iVar6;
        if (0 < iVar6) {
            *(int *)PS2_PTR((iVar1 + 0x1B04)) = ((iVar6 + 10) / 10) * 10;
        }
        iVar3 = *(int *)PS2_PTR((iVar1 + 0x1B04));
        if (iVar3 < 0) {
            iVar3 = 0;
        }
        *(int *)PS2_PTR((iVar1 + 0x1B04)) = iVar3;
    }
    else {
        *(u32 *)PS2_PTR((iVar1 + 0x1AF8)) = 0;
        *(u32 *)PS2_PTR((iVar1 + 0x1AFC)) = 0;
        *(u32 *)PS2_PTR((iVar1 + 0x1B00)) = 0;
        *(u32 *)PS2_PTR((iVar1 + 0x1B04)) = 0;
    }
}

/* 0x003AB4F0, 0x310 bytes. */
int func_003AB4F0(int param_1)
{
    int iVar2;
    u32 uVar1;
    int uVar3;

    iVar2 = func_0021A630();
    if ((*(int *)PS2_PTR((iVar2 + 0x1654)) == 0) && (param_1 == 5)) {
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        uVar1 = (g_7000015C >> 0x10) % 100;
        if (uVar1 < 7) {
            uVar3 = 0;
        }
        else if (uVar1 < 0xE) {
            uVar3 = 1;
        }
        else if (uVar1 < 0x15) {
            uVar3 = 2;
        }
        else if (uVar1 < 0x1C) {
            uVar3 = 3;
        }
        else if (uVar1 < 0x23) {
            uVar3 = 4;
        }
        else if (uVar1 < 0x2A) {
            uVar3 = 5;
        }
        else if (uVar1 < 0x31) {
            uVar3 = 6;
        }
        else if (uVar1 < 0x38) {
            uVar3 = 7;
        }
        else if (uVar1 < 0x3F) {
            uVar3 = 8;
        }
        else if (uVar1 < 0x46) {
            uVar3 = 9;
        }
        else if (uVar1 < 0x4B) {
            uVar3 = 10;
        }
        else if (uVar1 < 0x50) {
            uVar3 = 0xB;
        }
        else if (uVar1 < 0x55) {
            uVar3 = 0xC;
        }
        else if (uVar1 < 0x5A) {
            uVar3 = 0xD;
        }
        else if (uVar1 < 0x5C) {
            uVar3 = 0xE;
        }
        else if (uVar1 < 100) {
            uVar3 = 0xF;
        }
        else {
            uVar3 = 0x10;
        }
    }
    else {
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        uVar1 = (g_7000015C >> 0x10) % 100;
        if (uVar1 < 9) {
            uVar3 = 0;
        }
        else if (uVar1 < 0x12) {
            uVar3 = 1;
        }
        else if (uVar1 < 0x17) {
            uVar3 = 2;
        }
        else if (uVar1 < 0x1C) {
            uVar3 = 3;
        }
        else if (uVar1 < 0x26) {
            uVar3 = 4;
        }
        else if (uVar1 < 0x30) {
            uVar3 = 5;
        }
        else if (uVar1 < 0x3A) {
            uVar3 = 6;
        }
        else if (uVar1 < 0x44) {
            uVar3 = 7;
        }
        else if (uVar1 < 0x4E) {
            uVar3 = 8;
        }
        else if (uVar1 < 0x58) {
            uVar3 = 9;
        }
        else if (uVar1 < 0x5B) {
            uVar3 = 10;
        }
        else if (uVar1 < 0x5E) {
            uVar3 = 0xB;
        }
        else if (uVar1 < 0x61) {
            uVar3 = 0xC;
        }
        else if (uVar1 < 100) {
            uVar3 = 0xD;
        }
        else {
            uVar3 = 0x10;
        }
    }
    return uVar3;
}

/* 0x003AB800, 0x2AC bytes. */
void func_003AB800(void)
{
    int iVar11;
    int iVar12;
    int iVar13;
    int iVar14;
    int iVar2;
    int iVar3;
    int iVar6;
    int iVar7;
    int iVar8;
    u8 * pbVar10;
    u32 * puVar9;
    int uVar1;
    int uVar15;
    u32 uVar4;
    int uVar5;

    iVar2 = func_0021A630();
    iVar13 = 0;
    g_7000015C = *(u32 *)PS2_PTR((iVar2 + 0x1670)) | 1;
    do {
        iVar11 = iVar2 + iVar13 * 0x30;
        *(u32 *)PS2_PTR((iVar11 + 0x16EC)) = 0x10;
        *(u8 *)PS2_PTR((iVar11 + 0x16F0)) = 0;
        *(u32 *)PS2_PTR((iVar11 + 0x16F4)) = 0x10;
        *(u8 *)PS2_PTR((iVar11 + 0x16F8)) = 0;
        *(u32 *)PS2_PTR((iVar11 + 0x16FC)) = 0x10;
        *(u8 *)PS2_PTR((iVar11 + 0x1700)) = 0;
        *(u32 *)PS2_PTR((iVar11 + 0x1704)) = 0x10;
        *(u8 *)PS2_PTR((iVar11 + 0x1708)) = 0;
        *(u32 *)PS2_PTR((iVar11 + 0x170C)) = 0x10;
        *(u8 *)PS2_PTR((iVar11 + 0x1710)) = 0;
        *(u32 *)PS2_PTR((iVar11 + 0x1714)) = 0x10;
        *(u8 *)PS2_PTR((iVar11 + 0x1718)) = 0;
        if (*(int *)PS2_PTR((iVar13 * 0x48 + 0x669E00)) != 0) {
            iVar14 = 0;
            iVar3 = iVar2 + iVar13 * 0x52;
            iVar12 = iVar11;
            do {
                pbVar10 = (u8 *)PS2_PTR((iVar3 + 0x1008 + (u32)*(u8 *)PS2_PTR((iVar3 + 0x1059)) * 0x14));
                uVar5 = func_002F57A0(*pbVar10);
                uVar15 = 0;
                if (*(int *)PS2_PTR((iVar2 + 0x1654)) == 0) {
                    uVar15 = func_00327D50();
                    uVar5 = func_0030AAD0(uVar5);
                    uVar15 = func_002F9480(uVar15, uVar5);
                }
                puVar9 = (u32 *)PS2_PTR((iVar12 + 0x16EC));
                if (iVar14 < *(int *)PS2_PTR((iVar2 + iVar13 * 4 + 0x16E4))) {
                    do {
                        uVar4 = func_003AB4F0(uVar15);
                        iVar7 = 0;
                        *puVar9 = uVar4 & 0xFF;
                        iVar8 = 0;
                        if (0 < iVar14) {
                            uVar4 = *puVar9;
                            iVar6 = iVar11;
                            do {
                                if (*(u32 *)PS2_PTR((iVar6 + 0x16EC)) == uVar4) {
                                    if (((int)uVar4 < 0) || (9 < (int)uVar4)) break;
                                    iVar7 = iVar7 + 1;
                                }
                                iVar8 = iVar8 + 1;
                                iVar6 = iVar6 + 8;
                            } while (iVar8 < iVar14);
                        }
                    } while ((iVar8 != iVar14) || (2 < iVar7));
                    uVar4 = *puVar9;
                    if (uVar4 == 0xF) {
                        uVar1 = func_003AB200(iVar13, 0xF);
                        *(u8 *)PS2_PTR((iVar12 + 0x16F0)) = uVar1;
                        if (*(u8 *)PS2_PTR((iVar12 + 0x16F0)) <= (u8)(g_00428138[*pbVar10] + pbVar10[0x13])) {
                            *puVar9 = 0x10;
                            *(u8 *)PS2_PTR((iVar12 + 0x16F0)) = 0;
                        }
                    }
                    else if ((-1 < (int)uVar4) && ((int)uVar4 < 10)) {
                        uVar1 = func_003AB200(iVar13, uVar4 & 0xFF);
                        *(u8 *)PS2_PTR((iVar12 + 0x16F0)) = uVar1;
                    }
                }
                else {
                    *puVar9 = 0x10;
                    *(u8 *)PS2_PTR((iVar12 + 0x16F0)) = 0;
                }
                iVar14 = iVar14 + 1;
                iVar12 = iVar12 + 8;
            } while (iVar14 < 6);
        }
        iVar13 = iVar13 + 1;
        if (1 < iVar13) {
            return;
        }
    } while( true );
}

/* 0x003ABAB0, 0x1CC bytes. */
int func_003ABAB0(int param_1)
{
    int bVar1;
    int iVar10;
    int iVar3;
    int iVar6;
    int iVar7;
    int lVar5;
    u32 uVar2;
    u32 uVar4;
    u32 uVar8;
    u32 uVar9;

    iVar6 = 0;
    iVar3 = func_0021A630();
    uVar2 = *(u32 *)PS2_PTR(((int)param_1 * 4 + iVar3 + 0x1674));
    iVar3 = iVar3 + (int)param_1 * 0x52;
    bVar1 = *(u8 *)PS2_PTR((iVar3 + 0x1059));
    lVar5 = func_0036DC80(uVar2, 0x24);
    if ((lVar5 != 0) && (lVar5 = func_0036DBA0(uVar2, 0x24), lVar5 != 0)) {
        iVar6 = ((int)lVar5 + 1) * 10;
        if (iVar6 < 0xB) {
            iVar10 = 10;
        }
        else {
            iVar10 = iVar6;
        }
        if (iVar10 < 0x1F) {
            if (iVar6 < 0xB) {
                iVar6 = 10;
            }
        }
        else {
            iVar6 = 0x1E;
        }
    }
    iVar10 = 0;
    do {
        iVar7 = iVar3 + 0x1008 + (u32)bVar1 * 0x14 + iVar10;
        if (*(char *)PS2_PTR((iVar7 + 2)) == '\a') {
            uVar8 = *(u8 *)PS2_PTR((iVar7 + 10)) + 1;
            uVar4 = 1;
            if (1 < uVar8) {
                uVar4 = uVar8;
            }
            uVar9 = 0x14;
            if ((uVar4 < 0x15) && (uVar9 = 1, 1 < uVar8)) {
                uVar9 = uVar8;
            }
            iVar6 = iVar6 + uVar9;
        }
        iVar10 = iVar10 + 1;
    } while (iVar10 < 8);
    lVar5 = func_003294A0(param_1);
    if ((lVar5 < 4) && (iVar3 = PS2_ADDR(func_0019FBC0(lVar5)), (*(u8 *)PS2_PTR((iVar3 + 0xD)) & 1) != 0)) {
        iVar6 = iVar6 + 0x14;
    }
    if (0x6D < iVar6) {
        iVar6 = 0x6E;
    }
    return iVar6;
}

/* 0x003AC380, 0xAC bytes, matching. */
int func_003AC380(int param_1, int param_2)
{
    int iVar1;
    int lVar3;
    int uVar2;

    uVar2 = func_00362320(param_2);
    uVar2 = func_003620E0(0, uVar2);
    lVar3 = func_0036DC80(uVar2, 0x25);
    if (lVar3 != 0) {
        uVar2 = func_00362320(param_2);
        uVar2 = func_003620E0(0, uVar2);
        iVar1 = func_0036DBA0(uVar2, 0x25);
        param_1 = (param_1 * (iVar1 * 5 + 10)) / 10;
    }
    return param_1;
}

/* 0x003AC430, 0xD4 bytes. */
int func_003AC430(int param_1)
{
    int iVar1;
    int lVar3;
    int uVar2;
    int uVar4;

    iVar1 = func_0021A630();
    uVar4 = 1;
    uVar2 = func_003620E0(1, param_1);
    switch(param_1) {
    case 0:
        if (*(int *)PS2_PTR((iVar1 + 0x1654)) == 1) {
            uVar4 = 0;
        }
        else {
            lVar3 = func_002F3E70(uVar2);
            if (lVar3 != 0) {
                uVar4 = 0;
            }
        }
        break;
    case 1:
    case 2:
        return 1;
    case 3:
    case 4:
    case 5:
    case 7:
        uVar4 = 2;
        break;
    case 6:
        if ((*(int *)PS2_PTR((iVar1 + 0x1654)) == 0) && (lVar3 = func_002F3E70(uVar2), lVar3 != 0)) {
            uVar4 = 0;
        }
    }
    return uVar4;
}

/* 0x003AC510, 0x140 bytes. */
int func_003AC510(int param_1, int param_2)
{
    int iVar2;
    int iVar4;
    int lVar3;
    u32 uVar1;

    iVar2 = 0;
    lVar3 = func_003637D0(0, param_2);
    if (lVar3 == 0) {
        iVar4 = 0;
        do {
            uVar1 = func_0036B4D0(param_1, param_2, iVar4);
            iVar4 = iVar4 + 1;
            iVar2 = iVar2 + (uVar1 & 0xFF);
        } while (iVar4 < 9);
    }
    else {
        lVar3 = func_00362320(0);
        if (param_2 == lVar3) {
            iVar2 = *(u32 *)g_00669DEC;
        }
        else {
            lVar3 = func_00362320(1);
            if (param_2 == lVar3) {
                iVar2 = *(u32 *)(g_00669DEC + 0x48);
            }
            else {
                iVar2 = *(u32 *)g_00669DEC;
            }
        }
    }
    if (iVar2 < 1) {
        iVar4 = 0;
    }
    else {
        iVar4 = iVar2;
    }
    if (iVar4 < 10000) {
        if (iVar2 < 1) {
            iVar2 = 0;
        }
    }
    else {
        iVar2 = 9999;
    }
    iVar2 = iVar2 << 1;
    if (iVar2 < 1) {
        iVar4 = 0;
    }
    else {
        iVar4 = iVar2;
    }
    if (iVar4 < 10000) {
        if (iVar2 < 1) {
            iVar2 = 0;
        }
    }
    else {
        iVar2 = 9999;
    }
    return iVar2;
}

/* 0x003AC650, 0x190 bytes. */
int func_003AC650(int param_1, int param_2)
{
    int iVar1;
    int iVar5;
    int iVar6;
    int lVar3;
    int lVar4;
    u32 uVar2;

    lVar3 = func_0036B8C0(0);
    iVar1 = func_003625B0();
    iVar5 = 0;
    iVar6 = 0;
    do {
        lVar4 = func_00362160(1, iVar5);
        if (lVar4 != 0x252) {
            uVar2 = func_0036B4D0(param_1, param_2, iVar5);
            lVar4 = func_003AC430(iVar5);
            if (lVar4 < 3) {
                iVar6 = iVar6 + (uVar2 & 0xFF) * *(int *)(g_0041C080 + (int)lVar4 * 0x14 + iVar1 * 4);
            }
        }
        iVar5 = iVar5 + 1;
    } while (iVar5 < 8);
    if (lVar3 < 8) {
        uVar2 = func_0036B4D0(param_1, param_2, 8);
        lVar3 = func_003AC430(lVar3);
        if (lVar3 < 3) {
            iVar6 = iVar6 + (uVar2 & 0xFF) * *(int *)(g_0041C080 + (iVar1 + (int)lVar3 * 5) * 4);
        }
    }
    if (iVar6 < 1) {
        iVar1 = 0;
    }
    else {
        iVar1 = iVar6;
    }
    if (iVar1 < 0x15AF) {
        if (iVar6 < 1) {
            iVar6 = 0;
        }
    }
    else {
        iVar6 = 0x15AE;
    }
    return iVar6;
}

/* 0x003AC970, 0x94 bytes. */
int func_003AC970(int param_1, int param_2)
{
    int iVar1;
    int iVar3;
    u32 uVar2;

    iVar1 = func_003625B0();
    iVar1 = *(int *)(g_0041C0C0 + iVar1 * 4);
    uVar2 = func_0036B6C0(param_1, param_2);
    iVar1 = iVar1 * (uVar2 & 0xFF);
    if (iVar1 < 1) {
        iVar3 = 0;
    }
    else {
        iVar3 = iVar1;
    }
    if (iVar3 < 10000) {
        if (iVar1 < 1) {
            iVar1 = 0;
        }
    }
    else {
        iVar1 = 9999;
    }
    return iVar1;
}

/* 0x003ACA10, 0x27C bytes. */
int func_003ACA10(int param_1, int param_2)
{
    int iVar1;
    int iVar5;
    int iVar6;
    int iVar7;
    int lVar2;
    int lVar3;
    int uVar4;

    iVar1 = func_0021A630();
    iVar6 = 0;
    iVar5 = 10;
    if (0 < *(int *)PS2_PTR((iVar1 + 0x1668))) {
        do {
            if ((param_1 == 0) && (lVar2 = func_00362320(iVar6), param_2 == lVar2)) break;
            iVar6 = iVar6 + 1;
        } while (iVar6 < *(int *)PS2_PTR((iVar1 + 0x1668)));
    }
    if (iVar6 < *(int *)PS2_PTR((iVar1 + 0x1668))) {
        lVar2 = func_0036D310();
        if (lVar2 != 0) {
            if (*(int *)PS2_PTR((iVar1 + 0x1664)) == 0) {
                iVar5 = 0x1E;
            }
            else {
                iVar5 = 0x3C;
            }
        }
        iVar6 = 0;
        do {
            lVar2 = func_00362600(0, iVar6);
            if (lVar2 == 9) {
                iVar5 = (iVar5 * 0x14) / 10;
            }
            iVar6 = iVar6 + 1;
        } while (iVar6 < 2);
        iVar6 = *(int *)PS2_PTR((iVar1 + 0x1668));
        iVar7 = 0;
        if (0 < iVar6) {
            do {
                lVar2 = func_00362320(iVar7);
                if ((((param_2 == lVar2) && (lVar2 = func_003294A0(iVar7), lVar2 < 4)) &&
                        (lVar3 = func_0036D310(), lVar3 == 0)) &&
                      (iVar6 = PS2_ADDR(func_0019FBC0(lVar2)), (*(u8 *)PS2_PTR((iVar6 + 0xD)) & 2) != 0)) {
                    iVar5 = (iVar5 * 0xF) / 10;
                }
                iVar6 = *(int *)PS2_PTR((iVar1 + 0x1668));
                iVar7 = iVar7 + 1;
            } while (iVar7 < iVar6);
        }
        iVar7 = 0;
        if (0 < iVar6) {
            do {
                lVar2 = func_00362320(iVar7);
                if (param_2 == lVar2) {
                    uVar4 = func_00362320(iVar7);
                    uVar4 = func_003620E0(0, uVar4);
                    lVar2 = func_0036DC80(uVar4, 0x13);
                    if (lVar2 != 0) {
                        uVar4 = func_00362320(iVar7);
                        uVar4 = func_003620E0(0, uVar4);
                        iVar6 = func_0036DBA0(uVar4, 0x13);
                        iVar5 = (iVar5 * (iVar6 + 10)) / 10;
                    }
                }
                iVar7 = iVar7 + 1;
            } while (iVar7 < *(int *)PS2_PTR((iVar1 + 0x1668)));
        }
    }
    else {
        iVar5 = 10;
    }
    return iVar5;
}

/* 0x003ACC90, 0xAF8 bytes. */
void func_003ACC90(void)
{
    int iVar11;
    int iVar12;
    int iVar13;
    int iVar14;
    int iVar15;
    int iVar16;
    int iVar2;
    int iVar6;
    int lVar7;
    int lVar8;
    int lVar9;
    int uVar1;
    int uVar10;
    u32 uVar3;
    u32 uVar4;
    u32 uVar5;

    iVar2 = func_0021A630();
    lVar7 = func_0036B8C0(1);
    lVar8 = func_0036B8C0(0);
    uVar3 = func_003AC7E0();
    *(u32 *)PS2_PTR((iVar2 + 0x1794)) = uVar3;
    iVar14 = *(u32 *)(g_00669F9C + 0x4);
    if (*(u32 *)g_00669F9C < 1) {
        iVar16 = 0;
    }
    else {
        iVar16 = *(u32 *)g_00669F9C;
    }
    if (*(u32 *)(g_00669F9C + 0x4) < iVar16) {
        *(int *)PS2_PTR((iVar2 + 0x1828)) = (*(u32 *)(g_00669F9C + 0x4));
    }
    else {
        if (*(u32 *)g_00669F9C < 1) {
            iVar14 = 0;
        }
        else {
            iVar14 = *(u32 *)g_00669F9C;
        }
        *(int *)PS2_PTR((iVar2 + 0x1828)) = iVar14;
    }
    if (iVar14 < 1) {
        iVar16 = 0;
    }
    else {
        iVar16 = iVar14;
    }
    if (iVar16 < 0x41EB1) {
        if (iVar14 < 1) {
            iVar14 = 0;
        }
    }
    else {
        iVar14 = 270000;
    }
    *(int *)PS2_PTR((iVar2 + 0x1828)) = iVar14;
    iVar15 = 0;
    iVar14 = iVar2;
    iVar16 = iVar2;
    do {
        lVar9 = func_00362160(0, iVar15);
        if ((lVar9 == 0x252) || (lVar9 = func_0036B940(0, iVar15), lVar9 != 0)) {
            *(u32 *)PS2_PTR((iVar14 + 0x174C)) = 0;
            *(u32 *)PS2_PTR((iVar14 + 6000)) = 0;
            iVar13 = 0;
            *(u32 *)PS2_PTR((iVar14 + 0x1798)) = 0;
            *(u32 *)PS2_PTR((iVar14 + 0x17BC)) = 0;
            *(u32 *)PS2_PTR((iVar14 + 0x17E0)) = 0;
            *(u32 *)PS2_PTR((iVar14 + 0x1804)) = 0;
            *(u32 *)PS2_PTR((iVar14 + 0x182C)) = 0;
            iVar12 = iVar16;
            do {
                *(u32 *)PS2_PTR((iVar12 + 0x1858)) = 0x252;
                *(u8 *)PS2_PTR((iVar12 + 0x185C)) = 0;
                iVar13 = iVar13 + 3;
                *(u32 *)PS2_PTR((iVar12 + 0x1860)) = 0x252;
                *(u8 *)PS2_PTR((iVar12 + 0x1864)) = 0;
                *(u32 *)PS2_PTR((iVar12 + 0x1868)) = 0x252;
                *(u8 *)PS2_PTR((iVar12 + 0x186C)) = 0;
                iVar12 = iVar12 + 0x18;
            } while (iVar13 < 9);
        }
        else {
            uVar3 = func_003AC510(0, iVar15);
            *(u32 *)PS2_PTR((iVar14 + 0x174C)) = uVar3;
            uVar3 = func_003AC650(0, iVar15);
            *(u32 *)PS2_PTR((iVar14 + 6000)) = uVar3;
            uVar3 = func_003AC970(0, iVar15);
            *(u32 *)PS2_PTR((iVar14 + 0x1798)) = uVar3;
            iVar12 = func_003ACA10(0, iVar15);
            *(int *)PS2_PTR((iVar14 + 0x17BC)) = iVar12;
            iVar12 = (iVar12 * (*(int *)PS2_PTR((iVar14 + 0x1798)) +
                                                  *(int *)PS2_PTR((iVar2 + 0x1794)) +
                                                  *(int *)PS2_PTR((iVar14 + 0x174C)) + *(int *)PS2_PTR((iVar14 + 6000)))) / 10;
            *(int *)PS2_PTR((iVar14 + 0x17E0)) = iVar12;
            if (iVar12 < 1) {
                iVar13 = 0;
            }
            else {
                iVar13 = iVar12;
            }
            if (iVar13 < 10000) {
                if (iVar12 < 1) {
                    iVar12 = 0;
                }
            }
            else {
                iVar12 = 9999;
            }
            *(int *)PS2_PTR((iVar14 + 0x17E0)) = iVar12;
            lVar9 = func_003637D0(0, iVar15);
            if (lVar9 == 0) {
                uVar3 = func_0036B4A0(0, iVar15);
                *(u32 *)PS2_PTR((iVar14 + 0x1804)) = uVar3;
                iVar12 = 0;
                *(u32 *)PS2_PTR((iVar14 + 0x1804)) = 0;
                do {
                    uVar4 = func_0036B4D0(0, iVar15, iVar12);
                    iVar12 = iVar12 + 1;
                    *(u32 *)PS2_PTR((iVar14 + 0x1804)) = *(int *)PS2_PTR((iVar14 + 0x1804)) + (uVar4 & 0xFF);
                } while (iVar12 < 9);
            }
            else {
                iVar12 = func_00362320(0);
                if (iVar15 == iVar12) {
                    *(u32 *)PS2_PTR((iVar14 + 0x1804)) = (*(u32 *)(g_00669DEC));
                }
                else {
                    iVar12 = func_00362320(1);
                    if (iVar15 == iVar12) {
                        *(u32 *)PS2_PTR((iVar14 + 0x1804)) = (*(u32 *)(g_00669DEC + 0x48));
                    }
                    else {
                        *(u32 *)PS2_PTR((iVar14 + 0x1804)) = (*(u32 *)(g_00669DEC));
                    }
                }
            }
            iVar12 = *(int *)PS2_PTR((iVar14 + 0x1804));
            if (iVar12 < 1) {
                iVar13 = 0;
            }
            else {
                iVar13 = iVar12;
            }
            if (iVar13 < 0x13881) {
                if (iVar12 < 1) {
                    iVar12 = 0;
                }
            }
            else {
                iVar12 = 80000;
            }
            *(int *)PS2_PTR((iVar14 + 0x1804)) = iVar12;
            uVar5 = func_0036B6C0(0, iVar15);
            uVar5 = uVar5 & 0xFF;
            *(u32 *)PS2_PTR((iVar14 + 0x182C)) = uVar5;
            uVar4 = uVar5;
            if (uVar5 == 0) {
                uVar4 = 0;
            }
            if (uVar4 < 0x100) {
                if (uVar5 == 0) {
                    uVar5 = 0;
                }
            }
            else {
                uVar5 = 0xFF;
            }
            *(u32 *)PS2_PTR((iVar14 + 0x182C)) = uVar5;
            iVar13 = 0;
            iVar12 = iVar16;
            do {
                lVar9 = func_00362160(1, iVar13);
                if (lVar9 == 0x252) {
                    *(u32 *)PS2_PTR((iVar12 + 0x1858)) = 0x252;
                    *(u8 *)PS2_PTR((iVar12 + 0x185C)) = 0;
                }
                else {
                    uVar3 = func_00362160(1, iVar13);
                    *(u32 *)PS2_PTR((iVar12 + 0x1858)) = uVar3;
                    uVar1 = func_0036B4D0(0, iVar15, iVar13);
                    *(u8 *)PS2_PTR((iVar12 + 0x185C)) = uVar1;
                }
                iVar13 = iVar13 + 1;
                iVar12 = iVar12 + 8;
            } while (iVar13 < 9);
            if ((lVar8 < 8) && (lVar9 = func_0036B940(0, lVar8), lVar9 != 0)) {
                lVar9 = func_00362160(0, lVar8);
                if (lVar9 == 0x252) {
                    *(u32 *)PS2_PTR((iVar16 + 0x1898)) = 0x252;
                    *(u8 *)PS2_PTR((iVar16 + 0x189C)) = 0;
                }
                else {
                    uVar3 = func_00362160(0, lVar8);
                    *(u32 *)PS2_PTR((iVar16 + 0x1898)) = uVar3;
                    uVar1 = func_0036B4D0(0, iVar15, 8);
                    *(u8 *)PS2_PTR((iVar16 + 0x189C)) = uVar1;
                }
            }
        }
        iVar15 = iVar15 + 1;
        iVar14 = iVar14 + 4;
        iVar16 = iVar16 + 0x48;
    } while (iVar15 < 8);
    *(u32 *)PS2_PTR((iVar2 + 0x176C)) = 0;
    iVar14 = 0;
    *(u32 *)PS2_PTR((iVar2 + 0x1790)) = 0;
    iVar16 = iVar2 + 0x240;
    *(u32 *)PS2_PTR((iVar2 + 0x17B8)) = 0;
    *(u32 *)PS2_PTR((iVar2 + 0x17DC)) = 0;
    *(u32 *)PS2_PTR((iVar2 + 0x1800)) = 0;
    *(u32 *)PS2_PTR((iVar2 + 0x1824)) = 0;
    *(u32 *)PS2_PTR((iVar2 + 0x184C)) = 0;
    do {
        *(u32 *)PS2_PTR((iVar16 + 0x1858)) = 0x252;
        iVar14 = iVar14 + 3;
        *(u8 *)PS2_PTR((iVar16 + 0x185C)) = 0;
        *(u32 *)PS2_PTR((iVar16 + 0x1860)) = 0x252;
        *(u8 *)PS2_PTR((iVar16 + 0x1864)) = 0;
        *(u32 *)PS2_PTR((iVar16 + 0x1868)) = 0x252;
        *(u8 *)PS2_PTR((iVar16 + 0x186C)) = 0;
        iVar16 = iVar16 + 0x18;
    } while (iVar14 < 9);
    if ((lVar7 < 8) && (lVar9 = func_0036B940(1, lVar7), lVar9 != 0)) {
        uVar3 = func_003AC510(1, lVar7);
        *(u32 *)PS2_PTR((iVar2 + 0x176C)) = uVar3;
        uVar3 = func_003AC650(1, lVar7);
        *(u32 *)PS2_PTR((iVar2 + 0x1790)) = uVar3;
        uVar3 = func_003AC970(1, lVar7);
        *(u32 *)PS2_PTR((iVar2 + 0x17B8)) = uVar3;
        iVar14 = func_003ACA10(1, lVar7);
        *(int *)PS2_PTR((iVar2 + 0x17DC)) = iVar14;
        iVar14 = (iVar14 * (*(int *)PS2_PTR((iVar2 + 0x17B8)) +
                                              *(int *)PS2_PTR((iVar2 + 0x1794)) +
                                              *(int *)PS2_PTR((iVar2 + 0x176C)) + *(int *)PS2_PTR((iVar2 + 0x1790)))) / 10;
        *(int *)PS2_PTR((iVar2 + 0x1800)) = iVar14;
        if (iVar14 < 1) {
            iVar16 = 0;
        }
        else {
            iVar16 = iVar14;
        }
        if (iVar16 < 0x10000) {
            if (iVar14 < 1) {
                iVar14 = 0;
            }
        }
        else {
            iVar14 = 0xFFFF;
        }
        *(int *)PS2_PTR((iVar2 + 0x1800)) = iVar14;
        uVar3 = func_0036B4A0(1, lVar7);
        *(u32 *)PS2_PTR((iVar2 + 0x1824)) = uVar3;
        iVar14 = 0;
        *(u32 *)PS2_PTR((iVar2 + 0x1824)) = 0;
        do {
            uVar4 = func_0036B4D0(1, lVar7, iVar14);
            iVar14 = iVar14 + 1;
            *(u32 *)PS2_PTR((iVar2 + 0x1824)) = *(int *)PS2_PTR((iVar2 + 0x1824)) + (uVar4 & 0xFF);
        } while (iVar14 < 9);
        iVar14 = *(int *)PS2_PTR((iVar2 + 0x1824));
        if (iVar14 < 1) {
            iVar16 = 0;
        }
        else {
            iVar16 = iVar14;
        }
        if (iVar16 < 0x13881) {
            if (iVar14 < 1) {
                iVar14 = 0;
            }
        }
        else {
            iVar14 = 80000;
        }
        *(int *)PS2_PTR((iVar2 + 0x1824)) = iVar14;
        uVar5 = func_0036B6C0(1, lVar7);
        uVar5 = uVar5 & 0xFF;
        *(u32 *)PS2_PTR((iVar2 + 0x184C)) = uVar5;
        uVar4 = uVar5;
        if (uVar5 == 0) {
            uVar4 = 0;
        }
        if (uVar4 < 0x100) {
            if (uVar5 == 0) {
                uVar5 = 0;
            }
        }
        else {
            uVar5 = 0xFF;
        }
        *(u32 *)PS2_PTR((iVar2 + 0x184C)) = uVar5;
        iVar14 = 0;
        iVar16 = iVar2 + 0x240;
        do {
            lVar9 = func_00362160(1, iVar14);
            if (lVar9 == 0x252) {
                *(u32 *)PS2_PTR((iVar16 + 0x1858)) = 0x252;
                *(u8 *)PS2_PTR((iVar16 + 0x185C)) = 0;
            }
            else {
                uVar3 = func_00362160(1, iVar14);
                *(u32 *)PS2_PTR((iVar16 + 0x1858)) = uVar3;
                uVar1 = func_0036B4D0(1, lVar7, iVar14);
                *(u8 *)PS2_PTR((iVar16 + 0x185C)) = uVar1;
            }
            iVar14 = iVar14 + 1;
            iVar16 = iVar16 + 8;
        } while (iVar14 < 9);
        if ((lVar8 < 8) && (lVar9 = func_0036B940(0, lVar8), lVar9 != 0)) {
            lVar9 = func_00362160(0, lVar8);
            if (lVar9 == 0x252) {
                *(u32 *)PS2_PTR((iVar2 + 0x1AD8)) = 0x252;
                *(u8 *)PS2_PTR((iVar2 + 0x1ADC)) = 0;
            }
            else {
                uVar3 = func_00362160(0, lVar8);
                *(u32 *)PS2_PTR((iVar2 + 0x1AD8)) = uVar3;
                uVar1 = func_0036B4D0(1, lVar7, 8);
                *(u8 *)PS2_PTR((iVar2 + 0x1ADC)) = uVar1;
            }
        }
    }
    iVar14 = 0;
    if (0 < *(int *)PS2_PTR((iVar2 + 0x1668))) {
        do {
            uVar10 = func_0035F780(iVar14);
            iVar16 = func_003AC380(uVar10, iVar14);
            if (0 < iVar16) {
                iVar16 = ((iVar16 + 9) / 10) * 10;
                iVar15 = iVar16;
                if (iVar16 < 1) {
                    iVar15 = 0;
                }
                if (iVar15 < 0x1F5) {
                    if (iVar16 < 1) {
                        iVar16 = 0;
                    }
                }
                else {
                    iVar16 = 500;
                }
            }
            iVar15 = func_00362320(iVar14);
            iVar15 = func_003AC380(*(int *)PS2_PTR((iVar2 + iVar15 * 4 + 0x174C)) / 10, iVar14);
            if (0 < iVar15) {
                iVar15 = ((iVar15 + 9) / 10) * 10;
                iVar12 = iVar15;
                if (iVar15 < 1) {
                    iVar12 = 0;
                }
                if (iVar12 < 0x1F5) {
                    if (iVar15 < 1) {
                        iVar15 = 0;
                    }
                }
                else {
                    iVar15 = 500;
                }
            }
            iVar12 = func_00362320(iVar14);
            iVar12 = func_003AC380(*(int *)PS2_PTR((iVar2 + iVar12 * 4 + 6000)) / 10, iVar14);
            if (0 < iVar12) {
                iVar12 = ((iVar12 + 9) / 10) * 10;
                iVar13 = iVar12;
                if (iVar12 < 1) {
                    iVar13 = 0;
                }
                if (iVar13 < 0x1F5) {
                    if (iVar12 < 1) {
                        iVar12 = 0;
                    }
                }
                else {
                    iVar12 = 500;
                }
            }
            iVar13 = *(int *)PS2_PTR((iVar2 + 0x1794));
            if (iVar13 < 0) {
                iVar13 = iVar13 + 1;
            }
            iVar13 = func_003AC380(iVar13 >> 1, iVar14);
            if (0 < iVar13) {
                iVar13 = ((iVar13 + 9) / 10) * 10;
                iVar6 = iVar13;
                if (iVar13 < 1) {
                    iVar6 = 0;
                }
                if (iVar6 < 0x2EF) {
                    if (iVar13 < 1) {
                        iVar13 = 0;
                    }
                }
                else {
                    iVar13 = 0x2EE;
                }
            }
            iVar6 = func_00362320(iVar14);
            iVar6 = *(int *)PS2_PTR((iVar2 + iVar6 * 4 + 0x1798));
            if (iVar6 < 0) {
                iVar6 = iVar6 + 1;
            }
            iVar6 = func_003AC380(iVar6 >> 1, iVar14);
            if (0 < iVar6) {
                iVar6 = ((iVar6 + 9) / 10) * 10;
                iVar11 = iVar6;
                if (iVar6 < 1) {
                    iVar11 = 0;
                }
                if (iVar11 < 0x1F5) {
                    if (iVar6 < 1) {
                        iVar6 = 0;
                    }
                }
                else {
                    iVar6 = 500;
                }
            }
            *(int *)PS2_PTR((iVar2 + iVar14 * 4 + 0x1850)) = iVar6 + iVar13 + iVar12 + iVar16 + iVar15;
            iVar14 = iVar14 + 1;
        } while (iVar14 < *(int *)PS2_PTR((iVar2 + 0x1668)));
    }
}

/* 0x003AE2D0, 0x14C bytes. */
void func_003AE2D0(void)
{
    int iVar1;
    int iVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    int * piVar2;
    u32 uVar3;
    int uVar4;
    int uVar5;

    iVar1 = func_0021A630();
    iVar9 = 0;
    if (0 < *(int *)PS2_PTR((iVar1 + 0x1668))) {
        do {
            iVar7 = iVar1 + iVar9 * 4;
            *(u32 *)PS2_PTR((iVar7 + 0x1BA0)) = 0;
            uVar4 = func_00362320(iVar9);
            uVar4 = func_003620E0(0, uVar4);
            uVar5 = func_003294A0(iVar9);
            if (*(int *)PS2_PTR((iVar7 + 0x1BF0)) != 0) {
                piVar2 = (int *)func_0019FBC0(uVar5);
                iVar6 = *piVar2 + *(int *)PS2_PTR((iVar7 + 0x1B08));
                iVar8 = iVar6;
                if (iVar6 < 1) {
                    iVar8 = 0;
                }
                if (iVar8 < 100000) {
                    if (iVar6 < 1) {
                        iVar6 = 0;
                    }
                }
                else {
                    iVar6 = 99999;
                }
                iVar8 = iVar1 + iVar9 * 0x24;
                uVar3 = func_001A11F0(uVar4, uVar5, iVar6, *piVar2, (u8 *)PS2_PTR(iVar8 + 0x1B10));
                *(u32 *)PS2_PTR((iVar7 + 0x1BA0)) = uVar3;
                uVar4 = PS2_ADDR(func_0019FBC0(uVar5));
                func_0011EB80(PS2_PTR(iVar8 + 7000), PS2_PTR(uVar4), 0x24);
            }
            iVar9 = iVar9 + 1;
        } while (iVar9 < *(int *)PS2_PTR((iVar1 + 0x1668)));
    }
}

/* 0x003AE420, 0x360 bytes. */
void func_003AE420(void)
{
    int iVar1;
    int iVar3;
    int iVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    int lVar4;
    u32 uVar2;
    int uVar5;

    iVar1 = func_0021A630();
    iVar7 = 0;
    do {
        if (*(int *)PS2_PTR((iVar7 * 0x48 + 0x669E00)) == 0) {
            *(u32 *)PS2_PTR((iVar1 + iVar7 * 4 + 0x1B08)) = 0;
        }
        else {
            iVar6 = *(int *)PS2_PTR((iVar7 * 0x48 + 0x669DEC)) << 1;
            if (iVar6 < 1) {
                iVar8 = 0;
            }
            else {
                iVar8 = iVar6;
            }
            if (iVar8 < 10000) {
                if (iVar6 < 1) {
                    iVar6 = 0;
                }
            }
            else {
                iVar6 = 9999;
            }
            iVar8 = 0;
            iVar9 = 0;
            do {
                lVar4 = func_00362160(1, iVar8);
                if (lVar4 != 0x252) {
                    uVar5 = func_00362320(iVar7);
                    uVar2 = func_0036B4D0(0, uVar5, iVar8);
                    lVar4 = func_0021A640(iVar8);
                    if (lVar4 < 3) {
                        iVar3 = func_003625B0();
                        iVar9 = iVar9 + (uVar2 & 0xFF) * *(int *)(g_0041C0E0 + ((int)lVar4 * 5 + iVar3) * 4);
                    }
                }
                iVar8 = iVar8 + 1;
            } while (iVar8 < 8);
            lVar4 = func_0036B8C0(0);
            if (lVar4 < 8) {
                uVar5 = func_00362320(iVar7);
                uVar2 = func_0036B4D0(0, uVar5, 8);
                uVar5 = func_0036B8C0(0);
                lVar4 = func_0021A640(uVar5);
                if (lVar4 < 3) {
                    iVar8 = func_003625B0();
                    iVar9 = iVar9 + (uVar2 & 0xFF) * *(int *)(g_0041C0E0 + ((int)lVar4 * 5 + iVar8) * 4);
                }
            }
            uVar5 = func_00362320(iVar7);
            uVar2 = func_0036B6C0(0, uVar5);
            iVar8 = func_003625B0();
            if ((int)((uVar2 & 0xFF) * *(int *)((g_0041C0E0 + 0x40) + iVar8 * 4)) < 1) {
                iVar8 = 0;
            }
            else {
                uVar5 = func_00362320(iVar7);
                uVar2 = func_0036B6C0(0, uVar5);
                iVar8 = func_003625B0();
                iVar8 = (uVar2 & 0xFF) * *(int *)((g_0041C0E0 + 0x40) + iVar8 * 4);
            }
            if (iVar8 < 10000) {
                uVar5 = func_00362320(iVar7);
                uVar2 = func_0036B6C0(0, uVar5);
                iVar8 = func_003625B0();
                if ((int)((uVar2 & 0xFF) * *(int *)((g_0041C0E0 + 0x40) + iVar8 * 4)) < 1) {
                    iVar8 = 0;
                }
                else {
                    uVar5 = func_00362320(iVar7);
                    uVar2 = func_0036B6C0(0, uVar5);
                    iVar8 = func_003625B0();
                    iVar8 = (uVar2 & 0xFF) * *(int *)((g_0041C0E0 + 0x40) + iVar8 * 4);
                }
            }
            else {
                iVar8 = 9999;
            }
            iVar6 = (iVar8 + iVar6 + iVar9) * 2;
            if (iVar6 < 1) {
                iVar8 = 0;
            }
            else {
                iVar8 = iVar6;
            }
            if (iVar8 < 10000) {
                if (iVar6 < 1) {
                    iVar6 = 0;
                }
            }
            else {
                iVar6 = 9999;
            }
            *(int *)PS2_PTR((iVar1 + iVar7 * 4 + 0x1B08)) = iVar6;
        }
        iVar7 = iVar7 + 1;
    } while (iVar7 < 2);
}

/* 0x003AE790, 0x90 bytes. */
int func_003AE790(void)
{
    int bVar2;
    int iVar3;
    int lVar5;
    u32 uVar1;
    int uVar4;

    uVar4 = func_00327D50();
    uVar1 = *(u32 *)PS2_PTR((*(u32 *)g_007BAE7C * 4 + 0x7BAE94));
    iVar3 = func_002F9190(uVar4);
    if (iVar3 < *(u32 *)(g_007BAE7C + 0x10)) {
        bVar2 = false;
    }
    else {
        uVar4 = func_002F4080(uVar1);
        lVar5 = func_002FB3B0(uVar4);
        if (lVar5 < 1) {
            bVar2 = true;
        }
        else {
            lVar5 = func_002F3DC0(uVar1);
            bVar2 = lVar5 != 3;
        }
    }
    return bVar2;
}

/* 0x003AE840, 0x94 bytes. */
int func_003AE840(int param_1)
{
    int bVar1;
    int iVar3;
    int lVar2;

    iVar3 = 0;
    while( true ) {
        lVar2 = func_003620E0(1, iVar3);
        bVar1 = false;
        if ((-1 < lVar2) && (lVar2 < 0x19F)) {
            bVar1 = true;
        }
        if (((bVar1) && (lVar2 == param_1)) && (lVar2 = func_0036B940(1, iVar3), lVar2 != 0)) break;
        iVar3 = iVar3 + 1;
        if (7 < iVar3) {
            return 0;
        }
    }
    return 1;
}

/* 0x003AE9F0, 0xF0 bytes. */
void func_003AE9F0(int param_1, u32 *param_2, int param_3)
{
    int iVar2;
    int iVar3;
    int uVar1;

    iVar3 = 0;
    *(u32 *)(g_007BAE70 + 0x4) = 0;
    *(u32 *)(g_007BAE70 + 0xC) = 0;
    *(u32 *)(g_007BAE70 + 0x8) = 4;
    iVar2 = (int)PS2_ADDR(g_007BAE70);
    *(u32 *)(g_007BAE70) = param_1;
    *(u32 *)(g_007BAE70 + 0x10) = param_3;
    do {
        *(u32 *)PS2_PTR((iVar2 + 0x24)) = 0xFFFFFFFF;
        if (iVar3 < param_3) {
            *(u32 *)PS2_PTR((iVar2 + 0x24)) = *param_2;
            param_2 = param_2 + 1;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 4;
    } while (iVar3 < 6);
    *(u32 *)(g_007BAE70 + 0x1C) = 0;
    *(u32 *)(g_007BAE70 + 0x14) = 0;
    uVar1 = func_00327D50();
    iVar2 = func_002FB430(uVar1);
    *(u32 *)(g_007BAE70 + 0x18) = func_00327E50();
    *(u32 *)(g_007BAE70 + 0x18) = *(u32 *)(g_007BAE70 + 0x18) - iVar2;
    iVar3 = (int)PS2_ADDR(g_007BAE70);
    iVar2 = 0;
    do {
        *(u32 *)PS2_PTR((iVar3 + 0x3C)) = 0xFFFFFFFF;
        iVar2 = iVar2 + 3;
        *(u32 *)PS2_PTR((iVar3 + 0x40)) = 0xFFFFFFFF;
        *(u32 *)PS2_PTR((iVar3 + 0x44)) = 0xFFFFFFFF;
        iVar3 = iVar3 + 0xC;
    } while (iVar2 < 9);
    *(u32 *)(g_007BAE70 + 0x20) = 0;
    func_00376100(4, 0x28, -1);
}

/* 0x003AF2A0, 0xF4 bytes. */
int func_003AF2A0(int param_1)
{
    int iVar1;
    int iVar3;
    int iVar6;
    int lVar5;
    int * piVar2;
    int uVar4;

    piVar2 = (int *)func_002F7B10();
    uVar4 = func_002F4080(param_1);
    iVar3 = func_002F7D90(0, PS2_FUNC(0x2F8160), uVar4, 0xFFFFFFFFFFFFFFFF, 0, 0);
    iVar6 = 0;
    if (0 < iVar3) {
        do {
            iVar1 = *piVar2;
            if (param_1 != iVar1) {
                lVar5 = func_002F77A0(param_1, iVar1);
                if (lVar5 != 0) {
                    return 0;
                }
                lVar5 = func_002F78C0(param_1, iVar1);
                if (lVar5 != 0) {
                    return 0;
                }
                lVar5 = func_002F7900(param_1, iVar1);
                if (lVar5 != 0) {
                    return 0;
                }
            }
            iVar6 = iVar6 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar6 < iVar3);
    }
    return 1;
}

/* 0x003AF3A0, 0x160 bytes. */
void func_003AF3A0(int param_1, int param_2)
{
    int lVar1;
    int uVar2;
    int uVar3;

    if (param_1 == 2) {
        uVar2 = PS2_ADDR(func_00390760(0xBF));
        uVar3 = PS2_ADDR(func_002F2890(param_2));
        func_001204B0(g_007B4E60, PS2_PTR(uVar2), uVar3);
        func_00375140(0x100, 200, 1, PS2_ADDR(g_007B4E60));
        func_003AE8E0(3);
    }
    else if (param_1 == 1) {
        func_003AE8E0(4);
    }
    else if (param_1 == 0) {
        lVar1 = func_003AF2A0(param_2);
        if (lVar1 == 0) {
            uVar2 = PS2_ADDR(func_00390760(0xBD));
            uVar3 = PS2_ADDR(func_002F2890(param_2));
            func_001204B0(g_007B4E60, PS2_PTR(uVar2), uVar3);
            func_00374EE0(PS2_ADDR(g_007B4E60));
            func_003AE8E0(3);
        }
        else if (*(u32 *)g_007BAE88 < 1) {
            uVar2 = PS2_ADDR(func_00390760(0xBE));
            uVar3 = PS2_ADDR(func_002F2890(param_2));
            func_001204B0(g_007B4E60, PS2_PTR(uVar2), uVar3);
            func_00375140(0x100, 200, 1, PS2_ADDR(g_007B4E60));
            func_003AE8E0(3);
        }
        else {
            func_003AE8E0(4);
        }
    }
}

/* 0x003AF500, 0xB0 bytes. */
void func_003AF500(void)
{
    int lVar2;
    int lVar3;
    u32 uVar1;

    func_00327D50();
    uVar1 = *(u32 *)PS2_PTR((*(u32 *)(g_007BAE78 + 0x4) * 4 + 0x7BAE94));
    func_00329860();
    lVar2 = func_003DC2D0(9);
    if (lVar2 == 0) {
        func_003890B0(1);
        lVar2 = func_00389050();
        func_003890B0(0);
        lVar3 = func_00389090();
        if (lVar2 == 1) {
            *(u32 *)(g_007BAE78) = (u32)lVar3;
            if (lVar3 == 3) {
                func_003AE8E0(7);
            }
            else {
                func_003AF3A0(lVar3, uVar1);
            }
        }
    }
}

/* 0x003AF9F0, 0xEC bytes. */
int func_003AF9F0(void)
{
    int uVar1;

    uVar1 = 2;
    switch(*(u32 *)g_007BAE74) {
    case 0:
        uVar1 = func_003AEAE0();
        break;
    case 1:
        uVar1 = func_003AEB80();
        break;
    case 2:
        func_003AF500();
        return 2;
    case 3:
        uVar1 = func_003AF5B0();
        break;
    case 4:
        func_003AF670();
        break;
    case 5:
        func_003AF8D0();
        break;
    case 6:
        func_003F1070(3);
        func_003AF920();
        break;
    case 7:
        func_003AF960();
        break;
    case 8:
        func_003762C0();
        func_003A9010(1);
        uVar1 = 1;
    }
    return uVar1;
}

/* 0x003BB060, 0x4B8 bytes. */
int func_003BB060(int param_1)
{
    int iVar4;
    u32 * puVar5;
    int uVar1;
    u32 uVar2;
    u32 uVar3;
    int uVar6;
    int uVar7;
    int uVar8;
    int uVar9;

    iVar4 = PS2_ADDR(func_00329850());
    puVar5 = (u32 *)PS2_PTR((iVar4 + (int)param_1 * 0x20));
    uVar1 = *(u8 *)PS2_PTR(((int)PS2_ADDR(puVar5) + 7));
    uVar6 = puVar5[4];
    uVar2 = puVar5[5];
    uVar3 = *puVar5;
    if (param_1 < 0x2D) {
        switch(param_1) {
        case 0:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            uVar7 = PS2_ADDR(func_0030ABF0(uVar2));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9, uVar7);
            break;
        case 1:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar2, uVar1));
            uVar7 = PS2_ADDR(func_0030ABF0(uVar6));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9, uVar7);
            break;
        case 3:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9);
            break;
        case 8:
            uVar8 = PS2_ADDR(func_002F2BB0(uVar6));
            func_001204B0(g_007BC0F0, PS2_PTR(uVar8));
            uVar8 = PS2_ADDR(func_002F2890(uVar6));
            func_001204B0(g_007BC0C0, PS2_PTR(uVar8));
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, g_007BC0F0, g_007BC0C0);
            break;
        case 9:
        case 10:
        case 0xB:
        case 0xC:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9);
            break;
        case 0xD:
        case 0xE:
            uVar8 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            func_001204B0(g_007BC0F0, PS2_PTR(uVar8));
            uVar8 = PS2_ADDR(func_003BAF40(uVar2, uVar1));
            func_001204B0(g_007BC0C0, PS2_PTR(uVar8));
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, g_007BC0F0, g_007BC0C0);
            break;
        case 0xF:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            uVar7 = PS2_ADDR(func_00372680(uVar2));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9, uVar7);
            break;
        case 0x10:
        case 0x11:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3);
            break;
        case 0x12:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9);
            break;
        case 0x13:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3);
            break;
        case 0x14:
        case 0x15:
        case 0x16:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9);
            break;
        case 0x17:
        case 0x18:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3);
            break;
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_00372710(uVar2));
            uVar7 = PS2_ADDR(func_003726B0(uVar6));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9, uVar7);
            break;
        case 0x1E:
        case 0x1F:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_0030ABF0(uVar6));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9);
            break;
        case 0x20:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3);
            break;
        case 0x21:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9);
            break;
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2B:
            uVar8 = PS2_ADDR(func_003726E0(param_1));
            uVar9 = PS2_ADDR(func_003BAF40(uVar6, uVar1));
            func_001204B0(g_007BC120, PS2_PTR(uVar8), uVar3, uVar9);
        }
        uVar6 = (int)PS2_ADDR(g_007BC120);
    }
    else {
        uVar6 = 0;
    }
    return uVar6;
}

/* 0x003BFC30, 0xB4 bytes. */
void func_003BFC30(u32 *param_1, int param_2, int param_3)
{
    int iVar1;
    u32 * puVar2;
    u32 * puVar3;

    *(u32 *)(g_007BEAD0 + 0x8) = (u32)(param_3 != 0);
    *(u32 *)(g_007BEAD0) = 0;
    puVar3 = (u32 *)PS2_PTR(0x7BEADC);
    iVar1 = 0x11;
    puVar2 = param_1;
    *(u32 *)(g_007BEAD0 + 0x4) = param_2;
    do {
        iVar1 = iVar1 + -1;
        *puVar3 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar3 = puVar3 + 1;
    } while (0 < iVar1);
    puVar3 = param_1 + 0x11;
    puVar2 = (u32 *)PS2_PTR(0x7BEB20);
    iVar1 = 0x11;
    do {
        iVar1 = iVar1 + -1;
        *puVar2 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar2 = puVar2 + 1;
    } while (0 < iVar1);
    param_1 = param_1 + 0x22;
    puVar2 = (u32 *)PS2_PTR(0x7BEB64);
    iVar1 = 0x11;
    do {
        iVar1 = iVar1 + -1;
        *puVar2 = *param_1;
        param_1 = param_1 + 1;
        puVar2 = puVar2 + 1;
    } while (0 < iVar1);
}

/* 0x003BFCF0, 0x8C bytes. */
void func_003BFCF0(u32 *param_1)
{
    int iVar1;
    u32 * puVar2;
    u32 * puVar3;

    iVar1 = 0x11;
    puVar2 = (u32 *)PS2_PTR(0x7BEADC);
    puVar3 = param_1;
    do {
        iVar1 = iVar1 + -1;
        *puVar2 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar2 = puVar2 + 1;
    } while (0 < iVar1);
    puVar2 = param_1 + 0x11;
    puVar3 = (u32 *)PS2_PTR(0x7BEB20);
    iVar1 = 0x11;
    do {
        iVar1 = iVar1 + -1;
        *puVar3 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar3 = puVar3 + 1;
    } while (0 < iVar1);
    param_1 = param_1 + 0x22;
    puVar3 = (u32 *)PS2_PTR(0x7BEB64);
    iVar1 = 0x11;
    do {
        iVar1 = iVar1 + -1;
        *puVar3 = *param_1;
        param_1 = param_1 + 1;
        puVar3 = puVar3 + 1;
    } while (0 < iVar1);
}

/* 0x003C5760, 0x14C bytes. */
int func_003C5760(void)
{
    int lVar2;
    u32 uVar1;
    int uVar3;

    lVar2 = func_00329540(0x92);
    if (lVar2 == 0) {
        uVar3 = func_00327820();
        lVar2 = func_0032EC50(uVar3, 1, 0x16, 1);
        if (lVar2 == 0) {
            uVar3 = func_00327820();
            lVar2 = func_0032EB40(uVar3, 1, 1);
            if (lVar2 == 0) {
                uVar3 = func_00327820();
                lVar2 = func_0032EB40(uVar3, 0x16, 1);
                if (lVar2 == 0) {
                    return 0;
                }
            }
            lVar2 = func_0032E950();
            if ((lVar2 == 1) || (lVar2 = func_0032E950(), lVar2 == 0x16)) {
                lVar2 = func_0032E950();
                if (lVar2 == 1) {
                    uVar3 = func_00327820();
                    lVar2 = func_0032EB40(uVar3, 0x16, 1);
                    if (lVar2 == 0) {
                        return 0;
                    }
                }
                lVar2 = func_0032E950();
                if (lVar2 == 0x16) {
                    uVar3 = func_00327820();
                    lVar2 = func_0032EB40(uVar3, 1, 1);
                    if (lVar2 == 0) {
                        return 0;
                    }
                }
                uVar1 = 1;
            }
            else {
                uVar1 = 0;
            }
        }
        else {
            uVar1 = 0;
        }
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

/* 0x003C7550, 0x164 bytes. */
int func_003C7550(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0xBE);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(4);
            lVar3 = func_002F4080(0x1B);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(4, 0x1B);
                if (lVar2 == 0) {
                    bVar1 = false;
                }
                else {
                    lVar2 = func_003C1850();
                    if ((lVar2 == 0) && (lVar2 = func_0030D150(), lVar2 != 6)) {
                        bVar1 = false;
                    }
                    else {
                        lVar2 = func_00327C00();
                        if ((lVar2 == 2) && (lVar2 = func_0030D150(), lVar2 != 1)) {
                            bVar1 = false;
                        }
                        else {
                            lVar2 = func_00327C00();
                            if (lVar2 == 0) {
                                bVar1 = false;
                            }
                            else {
                                lVar2 = func_00327C00();
                                if (lVar2 == 1) {
                                    bVar1 = false;
                                }
                                else {
                                    lVar2 = func_00327C00();
                                    if (lVar2 == 3) {
                                        bVar1 = false;
                                    }
                                    else {
                                        lVar2 = func_00327C00();
                                        if (lVar2 == 4) {
                                            bVar1 = false;
                                        }
                                        else {
                                            lVar2 = func_00327C00();
                                            bVar1 = lVar2 != 5;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE430, 0xF8 bytes. */
int func_003CE430(void)
{
    int bVar1;
    int lVar2;
    int lVar3;
    int uVar4;
    int uVar5;

    lVar2 = func_00329540(0x15C);
    if (lVar2 == 0) {
        lVar2 = func_00337A10(0x176);
        lVar3 = func_00327820();
        if (lVar2 == lVar3) {
            uVar4 = func_00327820();
            uVar5 = func_00337A10(0x173);
            lVar2 = func_0032EB40(uVar4, uVar5, 0);
            if (lVar2 == 0) {
                bVar1 = false;
            }
            else {
                uVar4 = func_00327820();
                uVar5 = func_00337A10(0x174);
                lVar2 = func_0032EB40(uVar4, uVar5, 0);
                if (lVar2 == 0) {
                    bVar1 = false;
                }
                else {
                    lVar2 = func_0032EE10(0x10);
                    if (lVar2 == 0) {
                        bVar1 = false;
                    }
                    else {
                        uVar4 = func_00327D50();
                        uVar5 = func_002F4080(0x10);
                        lVar2 = func_002FAFA0(uVar4, uVar5);
                        bVar1 = lVar2 != 0;
                    }
                }
            }
        }
        else {
            bVar1 = false;
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE5F0, 0x80 bytes. */
int func_003CE5F0(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x15E);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(2);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 2);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE670, 0x80 bytes. */
int func_003CE670(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x15F);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(3);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 3);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE6F0, 0x80 bytes. */
int func_003CE6F0(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x160);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(4);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 4);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE770, 0x80 bytes. */
int func_003CE770(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x161);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(7);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 7);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE7F0, 0x80 bytes. */
int func_003CE7F0(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x162);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(0xC);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 0xC);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE870, 0x80 bytes. */
int func_003CE870(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x163);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(0xE);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 0xE);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE8F0, 0x80 bytes. */
int func_003CE8F0(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x164);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(0x15);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 0x15);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE970, 0x80 bytes. */
int func_003CE970(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x165);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x19);
            lVar3 = func_002F4080(0x1A);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x19, 0x1A);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CE9F0, 0xB4 bytes. */
int func_003CE9F0(void)
{
    int bVar1;
    int lVar2;
    int uVar3;
    int uVar4;

    lVar2 = func_00329540(0x166);
    if (lVar2 == 0) {
        uVar3 = func_00337A10(0xAB);
        lVar2 = func_0032EE10(uVar3);
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            uVar3 = func_00327820();
            uVar4 = func_00337A10(0xAB);
            lVar2 = func_0032EC50(uVar3, uVar4, 0x19, 1);
            if (lVar2 == 0) {
                bVar1 = false;
            }
            else {
                uVar3 = func_00337A10(0xAB);
                lVar2 = func_003C27A0(0, uVar3, 0x19, 0x19F, 0x19F);
                bVar1 = lVar2 == 2;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CEAB0, 0x80 bytes. */
int func_003CEAB0(void)
{
    int bVar1;
    int lVar2;
    int lVar3;

    lVar2 = func_00329540(0x167);
    if (lVar2 == 0) {
        lVar2 = func_003C23A0();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            lVar2 = func_002F4080(0x1A);
            lVar3 = func_002F4080(4);
            if (lVar2 == lVar3) {
                bVar1 = false;
            }
            else {
                lVar2 = func_003C2AE0(0x1A, 4);
                bVar1 = lVar2 != 0;
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CEBF0, 0xA8 bytes. */
int func_003CEBF0(void)
{
    int bVar1;
    int lVar2;
    int uVar3;

    lVar2 = func_00329540(0x169);
    if (lVar2 == 0) {
        uVar3 = func_00327820();
        lVar2 = func_0032EB40(uVar3, 0x1B, 1);
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else {
            uVar3 = func_00327820();
            lVar2 = func_0032EB40(uVar3, 3, 0);
            if (lVar2 == 0) {
                bVar1 = false;
            }
            else {
                lVar2 = func_002F33F0(0x1B);
                if (lVar2 < 10) {
                    bVar1 = false;
                }
                else {
                    lVar2 = func_002F33F0(3);
                    bVar1 = 9 < lVar2;
                }
            }
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CECA0, 0x128 bytes. */
int func_003CECA0(void)
{
    int lVar2;
    u32 uVar1;
    int uVar3;

    lVar2 = func_00329540(0x16A);
    if (lVar2 == 0) {
        uVar3 = func_00327820();
        lVar2 = func_0032EB40(uVar3, 0x1B, 1);
        if (lVar2 == 0) {
            uVar1 = 0;
        }
        else {
            uVar3 = func_00327820();
            lVar2 = func_0032EB40(uVar3, 0xD, 0);
            if (lVar2 == 0) {
                uVar1 = 0;
            }
            else {
                uVar3 = func_00327820();
                lVar2 = func_0032EB40(uVar3, 5, 0);
                if (lVar2 == 0) {
                    uVar1 = 0;
                }
                else {
                    uVar3 = func_00327820();
                    lVar2 = func_0032EB40(uVar3, 0x12, 1);
                    if (lVar2 == 0) {
                        lVar2 = func_003C1120(0x12);
                        if ((lVar2 == 0) || (lVar2 = func_002F3BB0(0x12), lVar2 != 2)) {
                            lVar2 = func_00328270();
                            if ((lVar2 == 0) || (lVar2 = func_00328270(), lVar2 == 2)) {
                                uVar1 = 1;
                            }
                            else {
                                uVar1 = 0;
                            }
                        }
                        else {
                            uVar1 = 0;
                        }
                    }
                    else {
                        uVar1 = 0;
                    }
                }
            }
        }
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

/* 0x003CF030, 0x70 bytes. */
int func_003CF030(void)
{
    int bVar1;
    int lVar2;
    int uVar3;

    lVar2 = func_00329540(0x16D);
    if (lVar2 == 0) {
        lVar2 = func_003C1850();
        if (lVar2 == 0) {
            bVar1 = false;
        }
        else if (g_0045D824 == 0) {
            bVar1 = false;
        }
        else {
            uVar3 = func_00327D50();
            lVar2 = func_002FB3B0(uVar3);
            bVar1 = 2 < lVar2;
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CF140, 0x2F0 bytes. */
int func_003CF140(void)
{
    int lVar3;
    int lVar4;
    u32 uVar1;
    int uVar2;

    uVar2 = func_00327820();
    lVar3 = func_002F3BB0(1);
    lVar4 = func_00329540(0x178);
    if (lVar4 == 0) {
        lVar4 = func_00329540(0x1A0);
        if (lVar4 == 0) {
            if (lVar3 == 0) {
                uVar1 = 0;
            }
            else if (lVar3 == 1) {
                uVar1 = 0;
            }
            else {
                lVar3 = func_003C2320();
                if (lVar3 == 0) {
                    uVar1 = 0;
                }
                else {
                    lVar3 = func_0032EB40(uVar2, 0, 0);
                    if (lVar3 == 0) {
                        uVar1 = 0;
                    }
                    else {
                        lVar3 = func_0032EB40(uVar2, 0x11, 0);
                        if (lVar3 == 0) {
                            uVar1 = 0;
                        }
                        else {
                            lVar3 = func_0032EB40(uVar2, 0x16, 0);
                            if (lVar3 == 0) {
                                uVar1 = 0;
                            }
                            else {
                                lVar3 = func_003C27A0(0, 0, 0x11, 0x16, 0x19F);
                                if (lVar3 == 3) {
                                    lVar3 = func_003620E0(0, 0);
                                    if (lVar3 == 0) {
                                        lVar3 = func_003C1850();
                                        if ((lVar3 == 0) && (lVar3 = func_0030D150(), lVar3 == 8)) {
                                            uVar1 = 0;
                                        }
                                        else {
                                            lVar3 = func_003C1850();
                                            if ((lVar3 == 0) && (lVar3 = func_0030D150(), lVar3 == 0xC)) {
                                                uVar1 = 0;
                                            }
                                            else {
                                                lVar3 = func_003C1850();
                                                if ((lVar3 == 0) && (lVar3 = func_0030D150(), lVar3 == 0xD)) {
                                                    uVar1 = 0;
                                                }
                                                else {
                                                    lVar3 = func_00327C00();
                                                    if ((lVar3 == 1) && (lVar3 = func_0030D150(), lVar3 == 3)) {
                                                        uVar1 = 0;
                                                    }
                                                    else {
                                                        lVar3 = func_00327C00();
                                                        if ((lVar3 == 2) && (lVar3 = func_0030D150(), lVar3 == 3)) {
                                                            uVar1 = 0;
                                                        }
                                                        else {
                                                            lVar3 = func_00327C00();
                                                            if ((lVar3 == 2) && (lVar3 = func_0030D150(), lVar3 == 7)) {
                                                                uVar1 = 0;
                                                            }
                                                            else {
                                                                lVar3 = func_00327C00();
                                                                if ((lVar3 == 3) && (lVar3 = func_0030D150(), lVar3 == 0)) {
                                                                    uVar1 = 0;
                                                                }
                                                                else {
                                                                    lVar3 = func_00327C00();
                                                                    if ((lVar3 == 3) && (lVar3 = func_0030D150(), lVar3 == 1)) {
                                                                        uVar1 = 0;
                                                                    }
                                                                    else {
                                                                        lVar3 = func_00327C00();
                                                                        if ((lVar3 == 3) && (lVar3 = func_0030D150(), lVar3 == 4)) {
                                                                            uVar1 = 0;
                                                                        }
                                                                        else {
                                                                            uVar1 = 1;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    else {
                                        uVar1 = 0;
                                    }
                                }
                                else {
                                    uVar1 = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
        else {
            uVar1 = 0;
        }
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

/* 0x003CF6D0, 0xC8 bytes. */
int func_003CF6D0(void)
{
    int bVar1;
    int lVar2;

    lVar2 = func_003C1850();
    if (lVar2 == 0) {
        lVar2 = func_00329540(0x196);
        if (lVar2 == 0) {
            lVar2 = func_0032EE10(2);
            if (lVar2 == 0) {
                lVar2 = func_003C2320();
                if (lVar2 == 0) {
                    bVar1 = false;
                }
                else {
                    lVar2 = func_00327820();
                    if (lVar2 == 0xD) {
                        lVar2 = func_003C3060(0x10);
                        if (lVar2 == 0) {
                            bVar1 = false;
                        }
                        else {
                            lVar2 = func_003C27A0(0, 0xD, 0x11, 0x19F, 0x19F);
                            bVar1 = lVar2 == 2;
                        }
                    }
                    else {
                        bVar1 = false;
                    }
                }
            }
            else {
                bVar1 = false;
            }
        }
        else {
            bVar1 = false;
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003CF7F0, 0x120 bytes. */
int func_003CF7F0(void)
{
    int lVar2;
    u32 uVar1;
    int uVar3;

    lVar2 = func_00329540(0x19C);
    if (lVar2 == 0) {
        lVar2 = func_003C2570();
        if (lVar2 == 0) {
            uVar1 = 0;
        }
        else {
            uVar3 = func_00327820();
            lVar2 = func_0032EC50(uVar3, 0x10, 0xE, 1);
            if (lVar2 == 0) {
                uVar1 = 0;
            }
            else {
                lVar2 = func_003C27A0(0, 0x10, 0xE, 0x19F, 0x19F);
                if (lVar2 == 2) {
                    lVar2 = func_00327820();
                    if (lVar2 == 0x10) {
                        lVar2 = func_0036B260();
                        if (lVar2 == 0) {
                            lVar2 = func_003C2C60(0x10, 0xE, 1);
                            if (((lVar2 == 0) && (lVar2 = func_003C2C60(0x10, 0xE, 0), lVar2 == 0)) &&
                                  (lVar2 = func_003C2DD0(0x10, 0xE), lVar2 == 0)) {
                                uVar1 = 0;
                            }
                            else {
                                uVar1 = 1;
                            }
                        }
                        else {
                            uVar1 = 0;
                        }
                    }
                    else {
                        uVar1 = 0;
                    }
                }
                else {
                    uVar1 = 0;
                }
            }
        }
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

/* 0x003CF940, 0x39C bytes. */
int func_003CF940(void)
{
    int bVar1;
    int lVar5;
    int lVar6;
    u32 uVar2;
    int uVar3;
    int uVar4;

    uVar3 = func_00327D50();
    uVar4 = func_00327820();
    lVar5 = func_002F4080(9);
    bVar1 = false;
    if (-1 < lVar5) {
        lVar6 = func_0030AB90();
        bVar1 = lVar5 < lVar6;
    }
    if (bVar1) {
        lVar6 = func_00329540(0x1A0);
        if (lVar6 == 0) {
            lVar6 = func_00329540(0x178);
            if (lVar6 == 0) {
                lVar6 = func_0032EB40(uVar4, 9, 0);
                if ((lVar6 == 0) &&
                      ((lVar6 = func_0032EE10(9), lVar6 == 0 || (lVar5 = func_002F9C90(uVar3, lVar5), lVar5 != 3))
                      )) {
                    uVar2 = 0;
                }
                else {
                    lVar5 = func_003C27A0(0, 9, 0x19F, 0x19F, 0x19F);
                    if (lVar5 == 1) {
                        uVar2 = 0;
                    }
                    else {
                        lVar5 = func_003620E0(0, 6);
                        if (lVar5 == 9) {
                            uVar2 = 0;
                        }
                        else {
                            lVar5 = func_003C2320();
                            if (lVar5 == 0) {
                                uVar2 = 0;
                            }
                            else {
                                lVar5 = func_0032EB40(uVar4, 0, 0);
                                if (lVar5 == 0) {
                                    uVar2 = 0;
                                }
                                else {
                                    lVar5 = func_0032EB40(uVar4, 0x11, 0);
                                    if (lVar5 == 0) {
                                        uVar2 = 0;
                                    }
                                    else {
                                        lVar5 = func_0032EB40(uVar4, 0x16, 0);
                                        if (lVar5 == 0) {
                                            uVar2 = 0;
                                        }
                                        else {
                                            lVar5 = func_003C27A0(0, 0, 0x11, 0x16, 0x19F);
                                            if (lVar5 == 3) {
                                                lVar5 = func_003620E0(0, 0);
                                                if (lVar5 == 0) {
                                                    uVar2 = 0;
                                                }
                                                else {
                                                    lVar5 = func_003C1850();
                                                    if ((lVar5 == 0) && (lVar5 = func_0030D150(), lVar5 == 8)) {
                                                        uVar2 = 0;
                                                    }
                                                    else {
                                                        lVar5 = func_003C1850();
                                                        if ((lVar5 == 0) && (lVar5 = func_0030D150(), lVar5 == 0xC)) {
                                                            uVar2 = 0;
                                                        }
                                                        else {
                                                            lVar5 = func_003C1850();
                                                            if ((lVar5 == 0) && (lVar5 = func_0030D150(), lVar5 == 0xD)) {
                                                                uVar2 = 0;
                                                            }
                                                            else {
                                                                lVar5 = func_00327C00();
                                                                if ((lVar5 == 1) && (lVar5 = func_0030D150(), lVar5 == 3)) {
                                                                    uVar2 = 0;
                                                                }
                                                                else {
                                                                    lVar5 = func_00327C00();
                                                                    if ((lVar5 == 2) && (lVar5 = func_0030D150(), lVar5 == 3)) {
                                                                        uVar2 = 0;
                                                                    }
                                                                    else {
                                                                        lVar5 = func_00327C00();
                                                                        if ((lVar5 == 2) && (lVar5 = func_0030D150(), lVar5 == 7)) {
                                                                            uVar2 = 0;
                                                                        }
                                                                        else {
                                                                            lVar5 = func_00327C00();
                                                                            if ((lVar5 == 3) && (lVar5 = func_0030D150(), lVar5 == 0)) {
                                                                                uVar2 = 0;
                                                                            }
                                                                            else {
                                                                                lVar5 = func_00327C00();
                                                                                if ((lVar5 == 3) && (lVar5 = func_0030D150(), lVar5 == 1)) {
                                                                                    uVar2 = 0;
                                                                                }
                                                                                else {
                                                                                    lVar5 = func_00327C00();
                                                                                    if ((lVar5 == 3) && (lVar5 = func_0030D150(), lVar5 == 4))
                                                                                    {
                                                                                        uVar2 = 0;
                                                                                    }
                                                                                    else {
                                                                                        uVar2 = 1;
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            else {
                                                uVar2 = 0;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else {
                uVar2 = 0;
            }
        }
        else {
            uVar2 = 0;
        }
    }
    else {
        uVar2 = 0;
    }
    return uVar2;
}

/* 0x003CFDA0, 0x14C bytes. */
int func_003CFDA0(void)
{
    int lVar3;
    u32 uVar1;
    int uVar2;
    int uVar4;

    uVar2 = func_00337A10(0x157);
    lVar3 = func_003C1850();
    if (lVar3 == 0) {
        lVar3 = func_00329540(0x1AD);
        if (lVar3 == 0) {
            lVar3 = func_00329680(0xD);
            if ((lVar3 == 0) && (lVar3 = func_00329680(0xC), lVar3 == 0)) {
                uVar1 = 0;
            }
            else {
                uVar4 = func_00327820();
                lVar3 = func_0032EB40(uVar4, 0x14, 1);
                if (lVar3 == 0) {
                    uVar1 = 0;
                }
                else {
                    uVar4 = func_00327820();
                    lVar3 = func_0032EB40(uVar4, uVar2, 0);
                    if (lVar3 == 0) {
                        uVar1 = 0;
                    }
                    else {
                        lVar3 = func_003C23A0();
                        if (lVar3 == 0) {
                            uVar1 = 0;
                        }
                        else {
                            lVar3 = func_003C27A0(0, 0x14, uVar2, 0x19F, 0x19F);
                            if (lVar3 == 2) {
                                lVar3 = func_0030D150();
                                if (lVar3 != 0xC) {
                                    uVar2 = func_0030D150();
                                    lVar3 = func_0030C280(uVar2, 0xC);
                                    if (lVar3 == 0) {
                                        return 0;
                                    }
                                }
                                uVar1 = 1;
                            }
                            else {
                                uVar1 = 0;
                            }
                        }
                    }
                }
            }
        }
        else {
            uVar1 = 0;
        }
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

/* 0x003CFF70, 0x104 bytes. */
int func_003CFF70(void)
{
    int bVar1;
    int lVar2;
    int lVar4;
    int uVar3;

    lVar2 = func_00327820();
    uVar3 = func_002F5CC0(lVar2);
    lVar4 = func_00329540(0x1B6);
    if (lVar4 == 0) {
        lVar4 = func_003C1850();
        if (lVar4 == 0) {
            if (lVar2 == 0xD) {
                lVar2 = func_0032EB40(0xD, 0x17, 0);
                if (lVar2 == 0) {
                    bVar1 = false;
                }
                else {
                    lVar2 = func_002F5CC0(0xD);
                    if ((lVar2 == 9) || (lVar2 = func_002F5CC0(0xD), lVar2 == 3)) {
                        lVar2 = func_003C1ED0(uVar3, 4);
                        if (lVar2 == 0) {
                            bVar1 = false;
                        }
                        else {
                            lVar2 = func_002F5CC0(0xD);
                            lVar4 = func_002F5CC0(0x17);
                            bVar1 = lVar2 != lVar4;
                        }
                    }
                    else {
                        bVar1 = false;
                    }
                }
            }
            else {
                bVar1 = false;
            }
        }
        else {
            bVar1 = false;
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003D4600, 0x168 bytes. */
void func_003D4600(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar7;
    int iVar8;
    int iVar9;
    int uVar5;
    int uVar6;

    func_002C5AE0((u8 *)PS2_PTR(param_6));
    iVar9 = 0;
    do {
        if (iVar9 % 3 == 0) {
            iVar3 = 0xC;
            uVar5 = 0;
            iVar1 = param_1;
            iVar7 = iVar3;
        }
        else if (iVar9 % 3 == 1) {
            iVar3 = param_3 + -0x18;
            uVar5 = 0xC;
            iVar1 = param_1 + 0xC;
            iVar7 = 8;
        }
        else {
            iVar3 = 0xC;
            uVar5 = 0x14;
            iVar1 = param_1 + param_3 + -0xC;
            iVar7 = iVar3;
        }
        iVar8 = iVar9 >> 0x1F;
        iVar2 = iVar9 / 3 + iVar8;
        if (iVar2 == iVar8) {
            iVar4 = 0xC;
            uVar6 = 0;
            iVar2 = param_2;
            iVar8 = iVar4;
        }
        else if (iVar2 - iVar8 == 1) {
            iVar4 = param_4 + -0x18;
            uVar6 = 0xC;
            iVar2 = param_2 + 0xC;
            iVar8 = 8;
        }
        else {
            iVar4 = 0xC;
            uVar6 = 0x14;
            iVar2 = param_2 + param_4 + -0xC;
            iVar8 = iVar4;
        }
        func_003D4500(iVar1, iVar2, iVar3, iVar4, uVar5, uVar6, iVar7, iVar8);
        iVar9 = iVar9 + 1;
    } while (iVar9 < 9);
}

/* 0x003D94D0, 0x1C8 bytes. */
void func_003D94D0(int param_1)
{
    int iVar1;
    int iVar2;
    int iVar4;
    int iVar6;
    int iVar7;
    int * piVar3;
    int * piVar5;

    piVar3 = (int *)func_003D9450();
    iVar1 = piVar3[5];
    if (iVar1 == *piVar3 + -1) {
        *piVar3 = iVar1;
        piVar3[1] = piVar3[5] + 1;
        piVar3[2] = piVar3[5] + 2;
        piVar3[3] = piVar3[5] + 3;
        piVar3[4] = piVar3[5] + 4;
    }
    else if (iVar1 == piVar3[4] + 1) {
        *piVar3 = iVar1 + -4;
        piVar3[1] = piVar3[5] + -3;
        piVar3[2] = piVar3[5] + -2;
        piVar3[3] = piVar3[5] + -1;
        piVar3[4] = piVar3[5];
    }
    iVar1 = piVar3[6];
    iVar2 = piVar3[0x10];
    if (piVar3[piVar3[5] + 0x1B] + -1 < 9) {
        iVar4 = (piVar3[piVar3[5] + 0x1B] + -1) * 4;
    }
    else {
        iVar4 = 0x24;
    }
    iVar4 = *(int *)PS2_PTR(((int)PS2_ADDR(piVar3) + iVar4 + 0x18));
    iVar7 = 0;
    piVar5 = piVar3;
    while( true ) {
        iVar6 = piVar3[piVar3[5] + 0x1B];
        if (9 < iVar6) {
            iVar6 = 10;
        }
        if (iVar6 <= iVar7) break;
        if (param_1 == 0) {
            if (iVar1 + -1 < iVar2) {
                if (iVar2 < iVar4 + 1) {
                    return;
                }
                iVar6 = piVar3[0x10] + -9 + iVar7;
            }
            else {
                iVar6 = piVar3[0x10] + iVar7;
            }
        }
        else {
            iVar6 = iVar7;
        }
        iVar7 = iVar7 + 1;
        piVar5[0x11] = piVar3[piVar3[5] * 0x19F + iVar6 + 0x26];
        piVar5[6] = iVar6;
        piVar5 = piVar5 + 1;
    }
}

/* 0x003D9ED0, 0x134 bytes. */
void func_003D9ED0(int param_1, int param_2)
{
    int bVar2;
    int iVar3;
    int iVar4;
    int lVar6;
    int uVar1;
    int uVar5;

    iVar3 = PS2_ADDR(func_003D9450());
    iVar3 = *(int *)PS2_PTR((*(int *)PS2_PTR((iVar3 + 0x40)) * 4 + *(int *)PS2_PTR((iVar3 + 0x14)) * 0x67C + iVar3 + 0x98));
    iVar4 = func_002F27D0(iVar3);
    uVar1 = *(u8 *)PS2_PTR((*(u32 *)g_005BA6A0 + iVar4 * 0x2C + 6));
    uVar5 = PS2_ADDR(func_001A93A0(param_1 + 0x10, param_2 + 8, 0, 0x3C, 0x44, 0x80, 0, 0));
    func_001A9B30((u8 *)PS2_PTR(uVar5), uVar1, 0);
    func_001AA2C0((u8 *)PS2_PTR(uVar5), 3);
    if (((iVar3 < 0) || (399 < iVar3)) || (lVar6 = func_003A0040(iVar3), lVar6 == 0)) {
        bVar2 = false;
        if ((399 < iVar3) && (iVar3 < 0x19F)) {
            bVar2 = true;
        }
        if (!bVar2) {
            return;
        }
    }
    func_003B5930(param_1 + 0x3C, param_2 + 0x3C, 0, 3);
}

/* 0x003E4BE0, 0xF0 bytes. */
void func_003E4BE0(void)
{
    int iVar5;
    int lVar4;
    short * psVar3;
    int sVar1;
    u32 uVar2;

    psVar3 = (short *)func_003E46F0();
    if (*psVar3 == 0) {
        iVar5 = (int)psVar3[7] + (int)psVar3[6];
        if (0xD < iVar5) {
            return;
        }
        lVar4 = func_003E4780(iVar5);
        if (lVar4 == 0) {
            func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        uVar2 = *(u32 *)(g_0045C5C0 + iVar5 * 4);
    }
    else {
        sVar1 = psVar3[6];
        if (2 < sVar1) {
            return;
        }
        lVar4 = func_003E4780(sVar1 + 0xE);
        if (lVar4 == 0) {
            func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        uVar2 = *(u32 *)((g_0045C5C0 + 0x38) + sVar1 * 4);
    }
    func_0017D8E0(uVar2);
    func_00101470(1);
}

/* 0x003E7E60, 0x60 bytes. */
int func_003E7E60(void)
{
    int iVar1;
    int uVar2;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x694)) + 0x220));
    uVar2 = 0;
    if (iVar1 == 1) {
        func_003E7770();
    }
    else {
        if (iVar1 != 0) {
            return 0;
        }
        uVar2 = func_003E76C0();
    }
    return uVar2;
}

/* 0x003E7EC0, 0xD8 bytes. */
int func_003E7EC0(int param_1, int param_2, int param_3)
{
    if (param_1 == 0x1A) {
        param_3 = param_3 + 0x85;
    }
    else if (param_1 == 0x1B) {
        param_3 = param_3 + 0x89;
    }
    else if (param_2 == 0x26) {
        param_3 = 0x7F;
    }
    else if (param_2 == 0x24) {
        param_3 = 0x7D;
    }
    else if (param_2 == 0x25) {
        param_3 = 0x7E;
    }
    else if (param_2 == 0x1E) {
        param_3 = 0x74;
    }
    else if (param_2 == 0x20) {
        param_3 = 0x79;
    }
    else if (param_2 == 0x21) {
        param_3 = 0x7A;
    }
    else if (param_2 == 0x22) {
        param_3 = 0x7B;
    }
    else if (param_2 == 0x23) {
        param_3 = 0x7C;
    }
    else {
        param_3 = param_3 + (int)param_2 * 4;
    }
    return param_3;
}

/* 0x003E7FA0, 0x1B4 bytes. */
int func_003E7FA0(int param_1)
{
    int lVar1;

    if (param_1 < 0x1C) {
        if (param_1 == 0x1A) {
            lVar1 = 0x1D;
        }
        else {
            lVar1 = 0x1B;
            if (param_1 != 0x1B) {
                lVar1 = param_1;
            }
        }
    }
    else if ((((param_1 == 0x1D) || (param_1 == 0x21)) || (param_1 == 0x22)) || (param_1 == 0x2D)) {
        lVar1 = 0x1A;
    }
    else if (((param_1 == 0x1C) || (param_1 == 0x1E)) ||
                    ((param_1 == 0x23 || ((param_1 == 0x24 || ((int)param_1 - 0x2bU < 2)))))) {
        lVar1 = 0x1B;
    }
    else if (((param_1 == 0x1F) || (param_1 == 0x20)) || (param_1 == 0x26)) {
        lVar1 = 0x1C;
    }
    else {
        lVar1 = 0x26;
        if (param_1 != 0x25) {
            if (param_1 == 0x27) {
                lVar1 = 0x24;
            }
            else if (param_1 == 0x28) {
                lVar1 = 0x25;
            }
            else if (((param_1 == 0x29) || (param_1 == 0x2A)) || (param_1 == 0x32)) {
                lVar1 = 0x1E;
            }
            else if (param_1 == 0x2E) {
                lVar1 = 0x20;
            }
            else if (param_1 == 0x2F) {
                lVar1 = 0x21;
            }
            else if (param_1 == 0x30) {
                lVar1 = 0x22;
            }
            else if (param_1 == 0x31) {
                lVar1 = 0x23;
            }
            else {
                lVar1 = 0x1A;
            }
        }
    }
    return lVar1;
}

/* 0x003ED680, 0x16C bytes. */
void func_003ED680(void)
{
    int bVar2;
    int iVar1;
    int iVar10;
    int iVar4;
    int lVar5;
    int lVar6;
    int * piVar3;
    int * piVar9;
    int uVar7;
    int uVar8;

    lVar5 = func_002F4080(0);
    lVar6 = func_00327D50();
    if (lVar5 != lVar6) {
        uVar7 = func_003EA160();
        uVar8 = func_002FB2D0(uVar7);
        lVar6 = func_0030C6A0(uVar8);
        if (lVar6 == 3) {
            lVar6 = func_002F7D90(0, PS2_FUNC(0x2F80C0), uVar8, 0, 0, 0);
            piVar3 = (int *)func_002F7B10();
            if (lVar6 == 3) {
                iVar10 = 0;
                piVar9 = piVar3;
                do {
                    iVar1 = *piVar9;
                    iVar4 = func_002F8F20(uVar7);
                    if (iVar1 != iVar4) {
                        func_002F7410(piVar3[iVar10]);
                        break;
                    }
                    iVar10 = iVar10 + 1;
                    piVar9 = piVar9 + 1;
                } while (iVar10 < 3);
            }
        }
        bVar2 = false;
        if (-1 < lVar5) {
            lVar6 = func_0030AB90();
            bVar2 = lVar5 < lVar6;
        }
        if ((bVar2) && (lVar5 = func_002F8CB0(lVar5), lVar5 != 0)) {
            func_002F7410(0);
        }
        func_002F7300(0, uVar7, uVar8, 2);
    }
}

/* 0x003F1020, 0x48 bytes. How many pages help topic `k` has (the first without a text, at
 * most 3). */
int func_003F1020(int k)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (func_003F0FC0(k, i & 0xFF) == -1)
            return i;
    }
    return 3;
}

/* 0x003F1070, 0xEC bytes. */
int func_003F1070(int param_1)
{
    int lVar2;
    u32 uVar1;

    lVar2 = func_003A1DF0(param_1);
    if (lVar2 == 0) {
        func_003A1CF0(param_1, 1);
        *(u32 *)(g_007BFDD8) = *(u32 *)(g_007BFDD8) + 1;
        if (0x17 < param_1) {
            param_1 = 0x17;
        }
        *(u32 *)(g_007BFDD8 + 0x4) = (u32)param_1;
        *(u8 *)(g_007BFDD8 + 0x8) = 0;
        *(u8 *)(g_007BFDD8 + 0x9) = func_003F1020(param_1);
        *(u8 *)(g_007BFDD8 + 0xA) = *(u32 *)(g_00799A24 + 0x8) == 0;
        *(u8 *)(g_007BFDD8 + 0xB) = *(u32 *)(g_00799A24 + 0x20) == 0;
        *(u8 *)(g_00799A24) = *(u8 *)(g_00799A24 + 0x2);
        uVar1 = 1;
        *(u32 *)(g_00799A24 + 0x4) = 0;
        *(u32 *)(g_00799A24 + 0x1C) = 0;
        *(u32 *)(g_00799A24 + 0x8) = 1;
        *(u32 *)(g_00799A24 + 0x20) = 1;
        *(u8 *)(g_00799A24 + 0x18) = *(u8 *)(g_00799A24 + 0x1A);
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

/* 0x003F1160, 0x54 bytes. */
int func_003F1160(int param_1)
{
    int lVar1;
    u32 uVar2;

    uVar2 = 0;
    if (*(u32 *)g_007BFDD8 < 1) {
        if ((param_1 != 0) && (lVar1 = func_003F4CB0(), lVar1 != 0)) {
            uVar2 = 1;
        }
    }
    else {
        uVar2 = 1;
    }
    return uVar2;
}

/* 0x003F1400, 0x180 bytes. */
int func_003F1400(int param_1)
{
    int bVar1;
    u32 uVar2;
    int uVar3;

    uVar2 = 0;
    if (0 < *(u32 *)g_007BFDD8) {
        *(u32 *)(g_007BFDD8) = *(u32 *)(g_007BFDD8) + 1;
        uVar2 = 1;
        if (0x18 < *(u32 *)g_007BFDD8) {
            param_1 = param_1 * 0x88;
            if ((*(u8 *)PS2_PTR((param_1 + 0x500764)) & 1) == 0) {
                bVar1 = false;
            }
            else {
                bVar1 = (*(u8 *)PS2_PTR((param_1 + 0x500765)) & 1) == 1;
            }
            if (bVar1) {
                uVar3 = *(u16 *)PS2_PTR((param_1 + 0x50074C));
            }
            else {
                uVar3 = 0;
            }
            if ((uVar3 & 0x40) != 0) {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                if ((int)(u32)(*(u8 *)(g_007BFDD8 + 0x8)) < (int)(*(u8 *)(g_007BFDD8 + 0x9) - 1)) {
                    *(u8 *)(g_007BFDD8 + 0x8) = *(u8 *)(g_007BFDD8 + 0x8) + 1;
                    uVar2 = 1;
                    *(u32 *)(g_007BFDD8) = 1;
                }
                else {
                    *(u8 *)(g_007BFDD8 + 0x8) = 0;
                    *(u32 *)(g_007BFDD8) = 0;
                    if (*(char *)(g_007BFDD8 + 0xA) == 1) {
                        *(u8 *)(g_00799A24) = *(u8 *)(g_00799A24 + 0x2);
                        *(u32 *)(g_00799A24 + 0x4) = 1;
                        *(u32 *)(g_00799A24 + 0x8) = 0;
                        *(char *)(g_007BFDD8 + 0xA) = 0;
                    }
                    if (*(char *)(g_007BFDD8 + 0xB) == 1) {
                        *(char *)(g_007BFDD8 + 0xB) = 0;
                        *(u32 *)(g_00799A24 + 0x1C) = 1;
                        *(u32 *)(g_00799A24 + 0x20) = 0;
                        *(u8 *)(g_00799A24 + 0x18) = *(u8 *)(g_00799A24 + 0x1A);
                    }
                    uVar2 = 2;
                }
            }
        }
    }
    return uVar2;
}

/* 0x003F1580, 0x34 bytes, matching. */
void func_003F1580(void)
{
    *(u32 *)(g_007BFDD8) = 0;
    *(u32 *)(g_007BFDD8 + 0x4) = 0;
    *(u8 *)(g_007BFDD8 + 0x8) = 0;
    *(u8 *)(g_007BFDD8 + 0x9) = 0;
    *(u8 *)(g_007BFDD8 + 0xA) = 0;
    *(u8 *)(g_007BFDD8 + 0xB) = 0;
}

/* 0x003F15C0, 0xFC bytes. */
int func_003F15C0(u32 *param_1)
{
    int iVar1;
    int iVar5;
    int lVar3;
    u32 uVar2;
    int uVar4;

    *param_1 = 0;
    lVar3 = func_00327CC0();
    if (lVar3 == 3) {
        iVar5 = 0;
        lVar3 = func_0030AB90();
        if (0 < lVar3) {
            do {
                func_0030B1B0(iVar5, 0, 0);
                iVar5 = iVar5 + 1;
                iVar1 = func_0030AB90();
            } while (iVar5 < iVar1);
        }
        lVar3 = func_0030CB50(0x19);
        if (lVar3 != 0) {
            iVar5 = func_0030CB00(3);
            iVar1 = 0;
            if (0 < iVar5 + 2) {
                do {
                    uVar4 = func_0030AB90();
                    uVar4 = func_0030CB00(uVar4);
                    lVar3 = func_0030B240(uVar4, 0);
                    if (lVar3 == 1) {
                        iVar1 = iVar1 + -1;
                    }
                    else {
                        func_0030B1B0(uVar4, 0, 1);
                    }
                    iVar1 = iVar1 + 1;
                } while (iVar1 < iVar5 + 2);
            }
        }
        uVar2 = 1;
    }
    else {
        uVar2 = 0;
    }
    return uVar2;
}

/* 0x003F1810, 0xEC bytes. */
void func_003F1810(void)
{
    int iVar1;
    int iVar3;
    int iVar5;
    int iVar6;
    int lVar4;
    u32 * puVar2;

    iVar6 = 0;
    lVar4 = func_0030AB90();
    if (0 < lVar4) {
        do {
            lVar4 = func_0030B240(iVar6, 1);
            if (lVar4 == 2) {
                iVar1 = func_002F7D90(0, PS2_FUNC(0x2F7EC0), iVar6, 0, 0, 0);
                puVar2 = (u32 *)func_002F7B10();
                iVar5 = 0;
                if (0 < iVar1) {
                    do {
                        iVar3 = func_002F3770(*puVar2);
                        func_002F3660(*puVar2, (iVar3 << 3) / 10);
                        iVar5 = iVar5 + 1;
                        puVar2 = puVar2 + 1;
                    } while (iVar5 < iVar1);
                }
            }
            iVar6 = iVar6 + 1;
            iVar1 = func_0030AB90();
        } while (iVar6 < iVar1);
    }
}

/* 0x003F1A30, 0x120 bytes. */
int func_003F1A30(u32 *param_1)
{
    int bVar1;
    int iVar2;
    int iVar5;
    int lVar4;
    u32 uVar3;

    *param_1 = 0;
    iVar5 = 0;
    lVar4 = func_0030AB90();
    if (0 < lVar4) {
        do {
            lVar4 = func_0030B240(iVar5, 1);
            if (lVar4 == 1) {
                return 0;
            }
            iVar5 = iVar5 + 1;
            iVar2 = func_0030AB90();
        } while (iVar5 < iVar2);
    }
    bVar1 = false;
    iVar5 = 0;
    lVar4 = func_0030AB90();
    if (0 < lVar4) {
        do {
            iVar2 = func_0030B240(iVar5, 1);
            if (iVar2 - 2U < 2) {
                bVar1 = true;
                break;
            }
            iVar5 = iVar5 + 1;
            iVar2 = func_0030AB90();
        } while (iVar5 < iVar2);
    }
    if (bVar1) {
        func_0030E390(0xD, 99, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0, 0);
        iVar5 = 0;
        lVar4 = func_0030AB90();
        if (0 < lVar4) {
            do {
                func_0030B1B0(iVar5, 1, 0);
                iVar5 = iVar5 + 1;
                iVar2 = func_0030AB90();
            } while (iVar5 < iVar2);
        }
        uVar3 = 1;
    }
    else {
        uVar3 = 0;
    }
    return uVar3;
}

/* 0x003F1B50, 0x1E8 bytes. A province state change at the turn's end (0x0030B240 kind 1: 1
 * pending, 2 starting): when one starts while others are pending, the starting ones get value
 * 3 and the pending ones 2 (0x0030B1B0), their list goes to notice 0xC, then 0x003F1810 and
 * 0x003F1900 unless *out is 1. Returns 1 when it happened. */
int func_003F1B50(u32 *out)
{
    int list[28], n = 0, p, found = 0;

    func_00320F00();
    *out = 0;
    for (p = 0; p < func_0030AB90(); p++) {
        if (func_0030B240(p, 1) == 1) {
            found = 1;
            break;
        }
    }
    if (!found)
        return 0;
    found = 0;
    for (p = 0; p < func_0030AB90(); p++) {
        if (func_0030B240(p, 1) == 2) {
            found = 1;
            break;
        }
    }
    if (!found)
        return 0;
    for (p = 0; p < func_0030AB90(); p++)
        list[p] = 0x19;
    for (p = 0; p < func_0030AB90(); p++) {
        int v = func_0030B240(p, 1);

        if (v == 2) {
            func_0030B1B0(p, 1, 3);
        } else if (v == 1) {
            func_0030B1B0(p, 1, 2);
            list[n++] = p;
        }
    }
    func_003F1810();
    func_0030E390(0xC, 1, 1, -1, list, n);
    if (*out != 1)
        func_003F1900(out);
    return 1;
}

/* 0x003F1F10, 0x11C bytes. */
int func_003F1F10(u32 *param_1)
{
    int bVar1;
    int iVar2;
    int iVar6;
    int lVar4;
    u32 uVar3;
    int uVar5;

    iVar2 = 0;
    *param_1 = 0;
    bVar1 = false;
    lVar4 = func_0030AB90();
    if (0 < lVar4) {
        do {
            lVar4 = func_0030B240(iVar2, 1);
            if (lVar4 != 0) {
                bVar1 = true;
                break;
            }
            iVar2 = iVar2 + 1;
            iVar6 = func_0030AB90();
        } while (iVar2 < iVar6);
    }
    if (bVar1) {
        uVar3 = 0;
    }
    else {
        iVar2 = func_00327CC0();
        lVar4 = func_0030CB50(*(u32 *)PS2_PTR((iVar2 * 4 + 0x45C9B0)));
        if (lVar4 != 0) {
            iVar2 = func_0030CB00(3);
            iVar6 = 0;
            if (0 < iVar2 + 1) {
                do {
                    uVar5 = func_0030AB90();
                    uVar5 = func_0030CB00(uVar5);
                    lVar4 = func_0030B240(uVar5, 1);
                    if (lVar4 == 1) {
                        iVar6 = iVar6 + -1;
                    }
                    else {
                        func_0030B1B0(uVar5, 1, 1);
                    }
                    iVar6 = iVar6 + 1;
                } while (iVar6 < iVar2 + 1);
            }
        }
        uVar3 = 1;
    }
    return uVar3;
}

/* 0x003F2780, 0x90 bytes. */
int func_003F2780(u32 *param_1)
{
    int iVar1;
    int iVar4;
    int lVar2;
    u32 uVar3;

    iVar4 = 0;
    *param_1 = 0;
    uVar3 = 0;
    lVar2 = func_0030AB90();
    if (0 < lVar2) {
        do {
            iVar1 = func_0030B240(iVar4, 4);
            if (iVar1 - 2U < 2) {
                func_0030B1B0(iVar4, 4, 0);
                uVar3 = 1;
            }
            iVar4 = iVar4 + 1;
            iVar1 = func_0030AB90();
        } while (iVar4 < iVar1);
    }
    return uVar3;
}

/* 0x003F2950, 0xAC bytes. */
int func_003F2950(u32 *param_1)
{
    int iVar1;
    int iVar4;
    int lVar2;
    int uVar3;

    *param_1 = 0;
    lVar2 = func_0030CB50(3);
    if (lVar2 != 0) {
        iVar1 = func_0030CB00(4);
        iVar4 = 0;
        if (0 < iVar1 + 1) {
            do {
                uVar3 = func_0030AB90();
                uVar3 = func_0030CB00(uVar3);
                lVar2 = func_0030B240(uVar3, 4);
                if (lVar2 == 1) {
                    iVar4 = iVar4 + -1;
                }
                else {
                    func_0030B1B0(uVar3, 4, 1);
                }
                iVar4 = iVar4 + 1;
            } while (iVar4 < iVar1 + 1);
        }
    }
    return 1;
}

/* 0x00384E30, 0x24 bytes. Sets the start-up state's word +0x180 to 0x70. */
void func_00384E30(void)
{
    *(int *)((u8 *)func_00365450() + 0x180) = 0x70;
}

/* 0x00384E60, 0x440 bytes. Draws the start-up state's scrolling text lines (line texts from the
 * table at 0x0043C120, from func_00383B30's first one, func_00383B10 lines for the current page),
 * 0x14 apart from y = +0x180, in a window y 0x28-0x70 whose edges fade the lines (top / bottom
 * alphas), 16-point glyphs, palette colour 6, at depth `layer`. */
#define TS_SCALE_X (*(float *)PS2_PTR(0x0056CCC0))
#define TS_SCALE_Y (*(float *)PS2_PTR(0x0056CCC4))
#define TS_COLOUR(i) (((int *)PS2_PTR(0x0056CCA4))[i])
#define TS_ALPHA ((u8 *)PS2_PTR(0x0056CCC8))
#define TS_LINE_H (*(u8 *)PS2_PTR(0x0056CCCC))

void func_00384E60(int layer)
{
    int *st = func_00365450();
    int page = st[st[0] + 6];
    int n = func_00383B10(page), i, y, c, k;
    float sx = TS_SCALE_X, sy = TS_SCALE_Y;
    int colour = TS_COLOUR(0);
    u8 line_h = TS_LINE_H, top, bottom, saved[4];

    TS_SCALE_Y = 16.0f;
    TS_SCALE_X = 16.0f;
    TS_COLOUR(2) = 6;
    TS_COLOUR(0) = 6;
    TS_COLOUR(1) = 6;
    TS_COLOUR(3) = 6;
    TS_LINE_H = 0x14;
    for (i = 0; i < n; i++) {
        k = func_00383B30(page) + i;
        y = *(int *)((u8 *)st + 0x180) + i * 0x14;
        top = 0x80;
        bottom = 0x80;
        if (y >= 0x70 || y + 0x10 <= 0x28)
            continue;
        if (y < 0x28) {
            top = 0;
            bottom = (u8)(int)((float)((y - 0x18) * 0x80) / 16.0f);
        } else if (y + 0x10 < 0x71) {
            if (y > 0x37) {
                if (y + 0x10 > 0x60) {
                    top = 0x80;
                    bottom = (u8)(int)((float)((0x70 - (y + 0x10)) * 0x80) / 16.0f);
                }
            } else {
                top = (u8)(int)((float)((y - 0x28) * 0x80) / 16.0f);
                bottom = 0x80;
            }
        } else {
            top = (u8)(int)((float)((0x70 - y) * 0x80) / 16.0f);
            bottom = 0;
        }
        for (c = 0; c < 4; c++) {
            saved[c] = TS_ALPHA[c];
            TS_ALPHA[c] = c < 2 ? top : bottom;
        }
        /* the original passes a stale stack address as the 5th argument (unused by the drawer) */
        func_001B8890((const char *)PS2_PTR(((u32 *)PS2_PTR(0x0043C120))[k]), 0x124, y, layer, 0);
        TS_ALPHA[2] = saved[2];
        TS_ALPHA[0] = saved[0];
        TS_ALPHA[1] = saved[1];
        TS_ALPHA[3] = saved[3];
    }
    TS_LINE_H = line_h;
    TS_SCALE_X = sx;
    TS_SCALE_Y = sy;
    TS_COLOUR(0) = colour;
    TS_COLOUR(1) = colour;
    TS_COLOUR(2) = colour;
    TS_COLOUR(3) = colour;
}

/* 0x0038D030, 0x8 bytes. The address of the small-data block at 0x0045D7D0 (gp - 0x7420). */
int func_0038D030(void)
{
    return 0x0045D7D0;
}

/* 0x00384A30, 0x24 bytes, matching. func_00383D80 on the start-up state's block at +0x13C. */
void func_00384A30(void)
{
    func_00383D80((u8 *)func_00365450() + 0x13C);
}

/* 0x00384A60, 0x3C0 bytes. Draws the start-up screen's four entries (state +4: picture per entry,
 * -1 none), each from its sliding positions (+0xEC, +0x4C, +0x9C per entry, 0x14 apart): a frame
 * picture, a 0xE0 x 0x28 cut of the entries' strip, and a 0x50 x 0x20 cut of the marks strip
 * placed by func_00383AF0. While the state is 4 only the second entry shows. When entry 1's slide
 * is under way the cursor bars (func_003B5480) slide in over 8 frames (+0x17B); at the 8th, unless
 * func_003F4CB0, the entry's list starts. */
void func_00384A60(void)
{
    int *top = (int *)func_00365440();
    u8 *st = (u8 *)func_00365450();
    int moving = 0, i, x, n;
    short pos[4];
    u8 alpha;
    float f;
    u32 k;

    if (*top != 0)
        return;
    for (i = 0; i < 4; i++) {
        int id = *(int *)(st + 4 + i * 4);
        u8 *s = st + i * 0x14;

        if (id == -1)
            continue;
        func_001AE550(1.0f, s + 0xEC, pos, &alpha, 0);
        if (*(int *)(st + 0x48) == 4 && i != 1)
            alpha = 0;
        func_001ABE40((u8 *)func_00365470(), id + 6, pos[0], pos[1], 0, pos[2], pos[3], alpha, 1, 0);
        if (i == 1)
            moving = func_001AE550(1.0f, s + 0x4C, pos, &alpha, 0);
        else
            func_001AE550(1.0f, s + 0x4C, pos, &alpha, 0);
        if (*(int *)(st + 0x48) == 4 && i != 1)
            alpha = 0;
        func_001ABEA0((u8 *)func_00365470(), 0, pos[0], pos[1], 0, pos[2], pos[3], 0, id * 0x28, 0xE0, 0x28,
                      alpha, 1, 0);
        f = (float)(int)pos[2] / 224.0f;
        n = func_00383AF0(id);
        x = pos[0] + (int)(f * (float)n);
        func_001AE550(1.0f, s + 0x9C, pos, &alpha, 0);
        if (*(int *)(st + 0x48) == 4 && i != 1)
            alpha = 0;
        {
            u8 *pack = (u8 *)func_00365470();

            func_001ABEA0(pack, 1, x, pos[1], 0, pos[2], pos[3], 0, func_00383BB0(id) << 5, 0x50, 0x20,
                          alpha, 1, 0);
        }
    }
    alpha = *(int *)(st + 0x48) == 4 ? 0 : 0x80;
    if (moving == 0) {
        st[0x17B] = 0;
    } else {
        k = st[0x17B] + 1;
        if (k > 8)
            k = 8;
        st[0x17B] = (u8)k;
        if (st[0x17B] == 8 && func_003F4CB0() == 0) {
            func_00384A30();
            func_00384870((int)PS2_ADDR(st + 0x13C), 1);
        }
        func_003B5480((st[0x17B] * 0x110 >> 3) - 0x130, 0x52, 0, 0x110, alpha, 1);
        func_003B5480((st[0x17B] * 0x18A >> 3) - 0x1AA, 0x86, 0, 0x18A, alpha, 1);
    }
}

/* 0x0038FB10, 0x1C bytes, matching. The officer-list state (func_00390940), as a PS2 address. */
int func_0038FB10(void)
{
    return (int)PS2_ADDR(func_00390940());
}

/* 0x0038FA60, 0x1C bytes. Whether entry k's flag at 0x007BA5E0 is 1. */
int func_0038FA60(int k)
{
    return *(char *)PS2_PTR(k + 0x7BA5E0) == 1;
}

char *func_00120D38(char *s, const char *delim, char **save);   /* strtok_r (libc) */

/* 0x0038FBD0, 0x1DC bytes. Sets the list state up: the 30 slots of the list (+0x1C) hold the
 * entries 0-0x18 and, after them, those of 0x19-0x1D whose flag is set (count at +0x94); the four
 * shown (+4) start one before the current one (+0); then each entry's description (texts
 * 0x39B.. of the table at 0x0043C120) is cut into up to ten words (0x24 bytes each, from +0x15C,
 * 0x168 per entry; counts at +0x2B8C). */
void func_0038FBD0(void)
{
    u8 *s = (u8 *)PS2_PTR(func_0038FB10());
    int *list = (int *)(s + 0x1C);
    char lines[0x1E][0x100];
    char *save, *w, *from;
    int i, n, k;

    *(int *)(s + 0x0) = 0;
    *(int *)(s + 0x14) = 0;
    *(int *)(s + 0x18) = 2;
    func_0038F9D0();
    for (i = 0; i < 0x1E; i++)
        list[i] = -1;
    n = 0;
    for (i = 0; i < 0x1E; i++)
        if (i < 0x19 || func_0038FA60(i))
            list[n++] = i;
    *(int *)(s + 0x94) = n;
    for (k = 0; k < 4; k++)
        ((int *)(s + 4))[k] = list[func_0038FAC0(*(int *)s + k - 1)];
    *(int *)(s + 0x98) = 3;
    func_003B27E0();
    for (i = 0; i < 0x1E; i++) {
        func_00120928(lines[i], (const char *)PS2_PTR(((u32 *)PS2_PTR(0x0043C120))[0x39B + i]));
        *(int *)(s + 0x2B8C + i * 4) = 0;
        from = lines[i];
        for (k = 0; (w = func_00120D38(from, (const char *)PS2_PTR(0x00459A28), &save)) != 0 && k < 10; k++) {
            int c = (*(int *)(s + 0x2B8C + i * 4))++;

            func_00120928((char *)(s + i * 0x168 + c * 0x24 + 0x15C), w);
            from = 0;
        }
    }
    func_003B3470();
}

float vu0_cos(float angle);              /* VU0 micro subroutine 0x10 */
float vu0_sin(float angle);              /* VU0 micro subroutine 0x00 */
float sqrtf(float x);                    /* (VU0 vsqrt) */

/* 0x00383E00, 0x3C bytes. The power of two (from 2) at least w. */
u32 func_00383E00(u32 w)
{
    u32 p = 1;

    do {
        p = p << 1;
        if ((w & 0xFFFF) <= p)
            return p;
    } while (p < 0x1FFFE);
    return p;
}

/* 0x00383E40, 0x21C bytes. Rotates the point (*x, *y) by angle a (folded into (-pi, pi]) around
 * (cx, cy). */
void func_00383E40(float cx, float cy, float a, float *x, float *y)
{
    float px = *x, py = *y, w;

    w = a > 3.1415927f ? a - 6.2831855f : (a <= -3.1415927f ? a + 6.2831855f : a);
    *x = (px - cx) * vu0_cos(w) + (py - cy) * vu0_sin(w);
    *y = (py - cy) * vu0_cos(w) - (px - cx) * vu0_sin(w);
    *x = *x + cx;
    *y = *y + cy;
}

/* One corner of func_00384060's sprite, rotated, as GS XYZ (y scaled to the 448-line screen). */
static u64 slide_xyz(float cx, float cy, float a, float x, float y)
{
    int ix, iy, v;

    func_00383E40(cx, cy, a, &x, &y);
    ix = (int)(x * 16.0f);
    iy = (int)(y * 16.0f);
    v = iy * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    return (u64)(long long)(ix + 0x7000) | (u64)(long long)((v - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x8000) << 16
         | 0xFFFE00000000ULL;
}

/* 0x00384060, 0x810 bytes. Fills sprite `s` for an animated picture `p` at its time p[9] between
 * p[10] and p[11] (0 before it starts): position p[3]->p[4] / p[5]->p[6], scale p[7]->p[8] (around
 * its centre unless flags 4 / 8 give a fixed width of 256 / 512), alpha p[1]->p[2] (back down after
 * half way with flag 0x20), eased by a square root with flag 0x80, turning with flag 2 (-0.06 rad
 * per time unit); `mirror` draws the right half (texture flipped, one width to the right). The
 * texture's TIM2 info is p[0xC]. 1 when it is to be drawn. */
int func_00384060(int s_addr, int p_addr, int mirror)
{
    u32 *p = (u32 *)PS2_PTR(p_addr);
    u8 *s = (u8 *)PS2_PTR(s_addr), *info = func_00106F10((u8 *)PS2_PTR(p[0xC]));
    float *fp = (float *)p;
    u32 tw = *(u16 *)(info + 0x14), th = *(u16 *)(info + 0x16);
    float s0 = 1.0f / (float)tw, t0 = 1.0f / (float)th;
    float s1 = (float)(int)(tw - 1) / (float)func_00383E00(tw);
    float t1 = (float)(int)(th - 1) / (float)func_00383E00(th);
    float t, scale, x, y, w, h, a = 0.0f;
    int alpha;
    u32 f;
    u64 c, uv0, uv1, uv2, uv3;

    t = (fp[9] - fp[10]) / (fp[11] - fp[10]);
    if (1.0f <= t)
        t = 1.0f;
    if (t < 0.0f)
        return 0;
    f = p[0];
    if (f & 0x80) {
        float r = sqrtf((fp[9] - fp[10]) / (fp[11] - fp[10]));

        t = 1.0f;
        if (r < 1.0f)
            t = r;
    }
    scale = t * (fp[8] - fp[7]) + fp[7] + 0.0f;
    alpha = (int)(t * (fp[2] - fp[1]) + fp[1] + 0.0f);
    if ((f & 0x20) && 0.5f < t)
        alpha = (int)((1.0f - t) * (fp[2] - fp[1]) + fp[1] + 0.0f);
    x = t * (fp[4] - fp[3]) + fp[3] + 0.0f;
    w = (float)tw * scale;
    h = (float)th * scale;
    y = t * (fp[6] - fp[5]) + fp[5] + 0.0f;
    if (f & 8) {
        w = 512.0f;
    } else if (f & 4) {
        w = 256.0f;
    } else {
        x = x + 0.0f - 0.5f * (w - (float)tw);
        y = y + 0.0f - 0.5f * (h - (float)th);
    }
    if (mirror)
        x = x + w;
    if (f & 2) {
        a = -0.06f * fp[9];
        while (a < -3.1415927f)
            a = a + 6.2831855f;
    }
    *(u64 *)(s + 0x30) = slide_xyz(w * 0.5f + x, h * 0.5f + y, a, x, y);
    *(u64 *)(s + 0x48) = slide_xyz(w * 0.5f + x, h * 0.5f + y, a, x + w, y);
    *(u64 *)(s + 0x60) = slide_xyz(w * 0.5f + x, h * 0.5f + y, a, x, y + h);
    *(u64 *)(s + 0x78) = slide_xyz(w * 0.5f + x, h * 0.5f + y, a, x + w, y + h);
    {
        union { float f; u32 u; } bs0, bt0, bs1, bt1;   /* ST as float bits */

        bs0.f = s0;
        bt0.f = t0;
        bs1.f = s1;
        bt1.f = t1;
        uv0 = (u64)bs0.u | (u64)bt0.u << 32;
        uv1 = (u64)bs1.u | (u64)bt0.u << 32;
        uv2 = (u64)bs0.u | (u64)bt1.u << 32;
        uv3 = (u64)bs1.u | (u64)bt1.u << 32;
    }
    *(u64 *)(s + 0x28) = uv0;
    *(u64 *)(s + 0x40) = uv1;
    *(u64 *)(s + 0x58) = uv2;
    *(u64 *)(s + 0x70) = uv3;
    if (mirror) {
        *(u64 *)(s + 0x40) = uv0;
        *(u64 *)(s + 0x28) = uv1;
        *(u64 *)(s + 0x70) = uv2;
        *(u64 *)(s + 0x58) = uv3;
    }
    c = (u64)(long long)alpha << 24 | 0x3F80000000808080ULL;
    *(u64 *)(s + 0x20) = c;
    *(u64 *)(s + 0x38) = c;
    *(u64 *)(s + 0x50) = c;
    *(u64 *)(s + 0x68) = c;
    return 1;
}

/* 0x003F13E0, 0x1C bytes, matching. func_003F1400 for pad 1 (the help pages' step: 1 while shown). */
int func_003F13E0(void)
{
    return func_003F1400(0);
}

/* 0x003852A0, 0xFC bytes, matching. Draws the start-up state's chosen entry: its frame picture (state +8)
 * at the slide +0x100 and its 0xE0 x 0x28 cut of the entries' strip at the slide +0x60 (layer 1). */
void func_003852A0(void)
{
    u8 *st = (u8 *)func_00365450();
    short pos[4];
    u8 alpha;
    int id;

    func_001AE550(1.0f, st + 0x100, pos, &alpha, 0);
    func_001ABE40((u8 *)func_00365470(), *(int *)(st + 8) + 6, pos[0], pos[1], 0, pos[2], pos[3], alpha, 1, 0);
    func_001AE550(1.0f, st + 0x60, pos, &alpha, 0);
    id = *(int *)(st + 8);
    func_001ABEA0((u8 *)func_00365470(), 0, pos[0], pos[1], 0, pos[2], pos[3], 0, id * 0x28, 0xE0, 0x28, alpha, 1, 0);
}

/* 0x00387D90, 0x3AC bytes. Draws the game settings window: while it opens or closes (+0x14 0, 2,
 * 3) only the box; then the box, the cursor bar on the selected line (+0x16: 6 lines from y 100,
 * 0x20 apart, then OK at 0x140), each line (func_003B4E50, greyed when +0x1D.. is 0 but for line 4),
 * OK, the values (func_00387BC0) and the selected line's explanation (texts at 0x0042FDD0, by line
 * and value +0x17..), plus the help line at the bottom unless func_003F1160. */
void func_00387D90(void)
{
    u8 *st = (u8 *)func_00365460();
    short pos[4];
    u8 alpha;
    int r, y = 0, k = 0;
    u32 i, sel;

    r = func_001AE550(1.0f, st, pos, &alpha, 1);
    if ((st[0x14] == 0 || st[0x14] == 2) && r == 1)
        st[0x14]++;
    if (st[0x14] == 0 || (u32)(st[0x14] - 2) < 2) {
        func_002C7310(pos[0], pos[1], 0, pos[2], pos[3], alpha, 1);
    } else {
        func_002C7310(pos[0], pos[1], 0, pos[2], pos[3], 0x80, 1);
        sel = st[0x16];
        if (sel < 6)
            y = sel * 0x20 + 100;
        else if (sel == 6)
            y = 0x140;
        func_002C6040(-0x3C, y, 0x100, 0x20, 1, 0x80);
        for (i = 0; i < 6; i++) {
            func_003B4E50(0x18, 100 + i * 0x20, 0, 1, i, st[0x16] == i, st[0x1D + i] == 0 && i != 4);
            func_002CA490(0, 100 + i * 0x20 + 0x20, 0, 0x200, 8, 0x80, 1);
        }
        func_003B4DE0(0x18, 0x144, 0, 0x80, 1, st[0x16] == 6, 0);
        func_00387BC0();
        sel = st[0x16];
        if (sel < 6) {
            switch (sel) {
            case 0: k = st[sel + 0x17]; break;
            case 1: k = st[sel + 0x17] + 2; break;
            case 2: k = st[sel + 0x17] + 4; break;
            case 3: k = st[sel + 0x17] + 6; break;
            case 4: k = st[sel + 0x17] + 9; break;
            case 5: k = st[sel + 0x17] + 0xE; break;
            }
            TS_COLOUR(0) = 6;
            TS_COLOUR(1) = 6;
            TS_COLOUR(2) = 6;
            TS_COLOUR(3) = 6;
            TS_SCALE_X = 16.0f;
            TS_SCALE_Y = 16.0f;
            func_00146B40((const unsigned char *)PS2_PTR(((u32 *)PS2_PTR(0x0042FDD0))[k]), 0x10, 0x12A, 0x1E0,
                          0x10, 1, 0);
            TS_SCALE_X = 16.0f;
            TS_SCALE_Y = 16.0f;
            TS_COLOUR(0) = 5;
            TS_COLOUR(1) = 5;
            TS_COLOUR(2) = 5;
            TS_COLOUR(3) = 5;
        }
    }
    if (func_003F1160(0) == 0) {
        if (st[0x16] < 6)
            func_001A7DC0((const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043C780)), 0x80, 1);
        else
            func_001A7DC0((const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043C784)), 0x80, 1);
    }
}

/* 0x003748C0, 0x53C bytes. The clan choice's input. State 0x007B98B4: 1 = the clan's officers
 * shown (cross: their list, func_0032D300; triangle back), 2 = the list open (until
 * func_0032D9C0 ends it); 0 = choosing on the map: circle (0x40) takes the clan if it may be
 * played (table 0x007B98B8; with `locked`: 5), triangle (0x10) leaves (0), L1/R1 (0xC) swaps the
 * map view (0x007B98B0), cross shows the officers, start (0x80) 3 with `can_start`, select (0x100)
 * 4 with `can_select`; the D-pad (held) moves the selection (0x007B9980) by direction. 2 while it
 * goes on. */
#define PAD1_READY ((*(u8 *)PS2_PTR(0x00500764) & 1) != 0 && (*(u8 *)PS2_PTR(0x00500765) & 1) == 1)
#define CLAN_STATE (*(int *)PS2_PTR(0x007B98B4))
#define CLAN_SEL (*(short *)PS2_PTR(0x007B9980))

int func_003748C0(int locked, int can_start, int can_select)
{
    u16 pressed = PAD1_READY ? *(u16 *)PS2_PTR(0x0050074C) : 0;
    u16 held = PAD1_READY ? *(u16 *)PS2_PTR(0x0050074E) : 0;
    short s;
    int r, dir;

    if (CLAN_STATE == 1) {
        if (pressed & 0x20) {
            r = func_002F7D90(0, (int (*)())func_002F8160, func_0030AFF0((int)func_00374E00()), 0, 1, 0);
            if (r == 0) {
                func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                CLAN_STATE = 2;
                func_0032D300(2, (int)PS2_ADDR(func_002F7B10()), r);
            }
        } else if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_STATE = 0;
            func_003A9480(0);
        }
        return 2;
    }
    if (CLAN_STATE == 2) {
        if (func_0032D9C0() == 0)
            CLAN_STATE = 1;
        return 2;
    }
    if ((pressed & 0x40) == 0) {
        if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00373F60();
            return 0;
        }
        if ((pressed & 0xC) == 0 || locked != 0) {
            if ((pressed & 0x20) == 0 || locked != 0) {
                if ((pressed & 0x80) != 0 && locked == 0 && can_start != 0) {
                    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    return 3;
                }
                if ((pressed & 0x100) != 0 && locked == 0 && can_select != 0) {
                    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    return 4;
                }
            } else {
                func_003A9480(1);
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                CLAN_STATE = 1;
            }
        } else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)PS2_PTR(0x007B98B0) ^= 1;
        }
    } else {
        if (locked != 0) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 5;
        }
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (*(int *)PS2_PTR(0x007B98B8 + CLAN_SEL * 4) == 1) {
            func_00373F60();
            return 1;
        }
    }
    if (held & 0x1000)
        dir = 0;
    else if (held & 0x4000)
        dir = 1;
    else if (held & 0x8000)
        dir = 2;
    else if (held & 0x2000)
        dir = 3;
    else
        return 2;
    s = (short)func_00373DF0(CLAN_SEL, dir);
    if (CLAN_SEL != s) {
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (dir == 2 && func_00373720() != 0)
            func_003A9010(2);
        else if (dir == 3 && func_003736B0() != 0)
            func_003A9010(3);
        CLAN_SEL = s;
        func_00373540();
    }
    return 2;
}

/* 0x00374250, 0x668 bytes. The force choice's input (like 0x003748C0): state 1 = the force's
 * officers shown (cross: their list, by 0x002F8020 when 0x00373A10 says so, else the
 * province's 0x002F8160; triangle back), 2 = the list open; 0 = choosing on the map: in modes
 * 7 / 8 triangle leaves (0x00373F60), L1/R1 swap the map view, cross shows the officers; else
 * circle takes the selection if it may be played (table 0x007B98B8: 1, or 2 when 0x003740F0
 * refuses in mode 0), triangle leaves, L1/R1 swap, cross shows the officers. The D-pad (held)
 * moves the selection (0x00373DF0, with the map scrolled by 0x003736B0 / 0x00373720). 2 while
 * it goes on. */
int func_00374250(void)
{
    u16 pressed = PAD1_READY ? *(u16 *)PS2_PTR(0x0050074C) : 0;
    u16 held = PAD1_READY ? *(u16 *)PS2_PTR(0x0050074E) : 0;
    int mode = *(int *)PS2_PTR(0x007B98A4), r;
    short s;

    if (CLAN_STATE == 1) {
        if (pressed & 0x20) {
            if (func_00373A10() == 0)
                r = func_002F7D90(0, (int (*)())func_002F8020, (int)func_00374E00(), 0, 1, 0);
            else
                r = func_002F7D90(0, (int (*)())func_002F8160, func_0030AFF0((int)func_00374E00()), 0, 1, 0);
            if (r == 0) {
                func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                func_003A9480(1);
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                CLAN_STATE = 2;
                func_0032D300(2, PS2_ADDR(func_002F7B10()), r);
            }
        } else if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_STATE = 0;
            func_003A9480(0);
        }
        return 2;
    }
    if (CLAN_STATE == 2) {
        if (func_0032D9C0() == 0)
            CLAN_STATE = 1;
        return 2;
    }
    if ((u32)(mode - 7) < 2) {
        if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00373F60();
            return 0;
        }
        if (mode == 7 && (pressed & 0xC) != 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)PS2_PTR(0x007B98B0) ^= 1;
        } else if (pressed & 0x20) {
            func_003A9480(1);
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_STATE = 1;
        }
    } else if ((pressed & 0x40) == 0) {
        if (pressed & 0x10) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00373F60();
            return 0;
        }
        if ((pressed & 0xC) != 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)PS2_PTR(0x007B98B0) ^= 1;
        } else if (pressed & 0x20) {
            func_003A9480(1);
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_STATE = 1;
        }
    } else {
        if (*(int *)PS2_PTR(CLAN_SEL * 4 + 0x7B98B8) == 1) {
            if (mode == 0 && func_003740F0(CLAN_SEL) == 0)
                return 2;
            return 1;
        }
        func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    if (held & 0x1000) {
        s = func_00373DF0(CLAN_SEL, 0);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_SEL = s;
            func_00373540();
        }
    } else if (held & 0x4000) {
        s = func_00373DF0(CLAN_SEL, 1);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            CLAN_SEL = s;
            func_00373540();
        }
    } else if (held & 0x8000) {
        s = func_00373DF0(CLAN_SEL, 2);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (func_00373720() != 0)
                func_003A9010(2);
            CLAN_SEL = s;
            func_00373540();
        }
    } else if (held & 0x2000) {
        s = func_00373DF0(CLAN_SEL, 3);
        if (CLAN_SEL != s) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (func_003736B0() != 0)
                func_003A9010(3);
            CLAN_SEL = s;
            func_00373540();
        }
    }
    return 2;
}

/* 0x00386520, 0x3DC bytes. The chosen clan's card on the forces screen: a box, the lord's face
 * and mark, his name, then the lines "provinces" (count with the format at 0x00459630), "officers"
 * (func_003B53C0), the clan colour (func_003B3D50) and, when `gold` is positive, the gold. */
void func_00386520(int gold)
{
    char text[8];
    u32 lord;
    int face;

    func_002C7310(0x70, 100, 0, 0x120, 0xA8, 0x80, 1);
    lord = (u32)func_002F8F20((int)func_00327D50());
    face = func_00382620(lord);
    func_001ABE40((u8 *)func_00365480(), face, 0x88, 0x6C, 0, 0x28, 0x2D, 0x80, 1, 0);
    func_00383880((int)PS2_ADDR(func_00365490()), func_002F6850(lord), 0xB8, 0x74, 0, 0x20, 0x20, 1, 0x80);
    func_001ABEA0((u8 *)func_00365490(), 0x51, 0x88, 0x9C, 0, 0x28, 0x18, 0, 0, 0x28, 0x18, 0x80, 1, 0);
    TS_COLOUR(0) = 6;
    TS_COLOUR(1) = 6;
    TS_COLOUR(2) = 6;
    TS_COLOUR(3) = 6;
    TS_SCALE_X = 20.0f;
    TS_SCALE_Y = 20.0f;
    func_00146B40((const unsigned char *)func_002F2890(lord), 0xE0, 0x9F, 0x98, 0x14, 1, 0);
    TS_SCALE_X = 16.0f;
    TS_SCALE_Y = 16.0f;
    TS_COLOUR(0) = 5;
    TS_COLOUR(1) = 5;
    TS_COLOUR(2) = 5;
    TS_COLOUR(3) = 5;
    func_002CA490(0x78, 0xB3, 0, 0x110, 3, 0x80, 1);
    func_001ABEA0((u8 *)func_00365470(), 2, 0x88, 0xB8, 0, 0x58, 0x18, 0, 0x18, 0x58, 0x18, 0x80, 1, 0);
    func_001204B0(text, (const char *)PS2_PTR(0x00459630), func_00327C80());
    func_002C4F40(16.0f, text, 0xE0, 0xBD, 1, 0, 6);
    func_003B53C0(0x116, 0xB5, 0, 0x80, 1, func_00327CC0());
    func_002CA490(0x78, 0xCF, 0, 0x110, 3, 0x80, 1);
    func_001ABEA0((u8 *)func_00365470(), 2, 0x88, 0xD4, 0, 0x58, 0x18, 0, 0x30, 0x58, 0x18, 0x80, 1, 0);
    func_003B3D50((int)func_00327C40(), 0xE0, 0xCF, 0, 1, 1);
    func_002CA490(0x78, 0xEB, 0, 0x110, 3, 0x80, 1);
    if (gold > 0) {
        func_001ABEA0((u8 *)func_00365470(), 2, 0x88, 0xF0, 0, 0x58, 0x18, 0, 0x48, 0x58, 0x18, 0x80, 1, 0);
        func_001204B0(text, (const char *)PS2_PTR(0x00459630), gold);
        func_002C4F40(16.0f, text, 0xE0, 0xF5, 1, 0, 6);
    }
}

/* 0x003A34C0, 0x1D0 bytes, matching. Unlocks gallery entries from the events seen (func_00329540): 0x1A for
 * events 0x7D-0x84, 0x1D for 0x173-0x176, 0x19 for 0x79-0x7C, 0x1C for 0x170, 0x171, 0x172 or
 * func_003A1510(9), 0x1B for 0x85, 0x86, 0x16E, 0x16F. */
void func_003A34C0(void)
{
    if (func_00329540(0x7D) || func_00329540(0x7E) || func_00329540(0x7F) || func_00329540(0x80) ||
        func_00329540(0x81) || func_00329540(0x82) || func_00329540(0x83) || func_00329540(0x84))
        func_0039FE00(0x1A, 1);
    if (func_00329540(0x173) || func_00329540(0x174) || func_00329540(0x175) || func_00329540(0x176))
        func_0039FE00(0x1D, 1);
    if (func_00329540(0x79) || func_00329540(0x7A) || func_00329540(0x7B) || func_00329540(0x7C))
        func_0039FE00(0x19, 1);
    if (func_00329540(0x170) || func_00329540(0x171) || func_003A1510(9) || func_00329540(0x172))
        func_0039FE00(0x1C, 1);
    if (func_00329540(0x85) || func_00329540(0x86) || func_00329540(0x16E) || func_00329540(0x16F))
        func_0039FE00(0x1B, 1);
}
