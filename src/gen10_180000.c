/*
 * gen10_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

#include "sw2e_mem.h"
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_00406970[0x28];
extern u8 g_0077BE70[0x80];
extern u8 g_0040CCE0[0x54];
extern u8 g_004160E0[0x10];
extern u8 g_00418E10[0x22];
extern u8 g_00418FD0[0x4];
extern u8 g_00419D10[0x4];
extern u8 g_0041BE30[0x4];
extern u8 g_0041C020[0x34];
extern u8 g_00425CD0[0x24];
extern u8 g_0043C120[0x400];
extern u8 g_0043C168[0x4];
extern u8 g_0043C170[0x4];
extern u8 g_0043C174[0x4];
extern u8 g_0043C188[0x4];
extern u8 g_0043C18C[0x4];
extern u8 g_0043C190[0x4];
extern u8 g_0043C194[0x4];
extern u8 g_0043C1D8[0x4];
extern u8 g_0043C220[0x4];
extern u8 g_0043C228[0x4];
extern u8 g_0043C22C[0x4];
extern u8 g_0043C240[0x4];
extern u8 g_0043C244[0x4];
extern u8 g_0043C248[0x4];
extern u8 g_0043C24C[0x4];
extern u8 g_0043C55C[];
extern u8 g_004420E0[0x10];
extern u8 g_00459B60[0x8];
extern u8 g_0045B4F0[0xC];
extern u8 g_0050074C[0x1A];
extern u8 g_0056CCA4[0x24];
extern u8 g_0056CCC0[0x8];
extern u8 g_00574F58[0x2];
extern u8 g_00575588[0x2];
extern u8 g_005BA690[0x10];
extern u8 g_005BA694[0x10];
extern u8 g_005BA6A0[0x4];
extern u8 g_005BC028[0x4];
extern u8 g_005BC03C[0x28];
extern u8 g_005BC3A0[];
extern u8 g_00669DB0[0x1];
extern u8 g_00669DB2[];
extern u8 g_00669DB8[0x7C];
extern u8 g_00669F60[0x4];
extern u8 g_00669F84[0x14];
extern u8 g_00669F9C[];
extern u8 g_0068F0F0[0x8];
extern u8 g_0068F100[0x8];
extern u8 g_00693388[0x4];
extern u8 g_006934B9[0x1];
extern u8 g_00693703[0x4];
extern u8 g_0069382B[0x1];
extern u8 g_006A1D58[0x4];
extern u8 g_006A1DA4[0x4];
extern u8 g_006A3A34[0x4];
extern u8 g_006A3A44[0x4];
extern u8 g_006A3AB0[0x4];
extern u8 g_006A3AB2[0x4];
extern u8 g_006A3AB4[0x4];
extern u8 g_006C3598[0x4];
extern u8 g_007315A0[0x38];
extern u8 g_00732220[0x10];
extern u8 g_00732508[0x10];
extern u8 g_00732514[0x4];
extern u8 g_00732528[0x4];
extern u8 g_0073253C[0x4];
extern u8 g_00732541[0x4];
extern u8 g_00732546[0x4];
extern u8 g_0073254B[0x4];
extern u8 g_00732550[0x4];
extern u8 g_00732555[0x4];
extern u8 g_0073255B[0x1];
extern u8 g_007325E4[0x4];
extern u8 g_007325EC[0x4];
extern u8 g_007325F0[0x4];
extern u8 g_007325F4[0x4];
extern u8 g_007325FC[0x4];
extern u8 g_00732604[0x4];
extern u8 g_00732608[0x4];
extern u8 g_0073260D[0x4];
extern u8 g_0073260E[0x4];
extern u8 g_00732612[0x4];
extern u8 g_00732644[0x4];
extern u8 g_00732648[0x4];
extern u8 g_0073264C[0x4];
extern u8 g_0073264D[0x4];
extern u8 g_0073264E[0x4];
extern u8 g_0073264F[0x4];
extern u8 g_00732650[0x4];
extern u8 g_0073C79A[0x4];
extern u8 g_0074B808[0x4];
extern u8 g_0074B818[0x1C];
extern u8 g_0075294C[0x4];
extern u8 g_00753190[0x10];
extern u8 g_0076F3A0[0x28];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F3D4[0xC];
extern u8 g_0076F634[0x4];
extern u8 g_0076F7B0[0x8];
extern u8 g_00773418[0x4];
extern u8 g_00773440[0x4];
extern u8 g_00773444[0x4];
extern u8 g_00773448[0x4];
extern u8 g_0077344C[0x4];
extern u8 g_00773450[0x4];
extern u8 g_00773454[0x4];
extern u8 g_0077BEF0[0x4];
extern u8 g_0077CFA4[0x4];
extern u8 g_0077CFA8[0x4];
extern u8 g_0077CFA9[0x4];
extern u8 g_0077CFAA[0x4];
extern u8 g_00799A6C[];
extern u8 g_007B98A4[0xC];
extern u8 g_007BA7DD[0x1];
extern u8 g_007BA81D[0x1];
extern u8 g_007BA8B8[0x10];
extern u8 g_007BAA60[0x4];
extern u8 g_007BACB4[0x14];
extern u8 g_007BAD30[0x1C];
extern u8 g_007BAD58[0x4];
extern u8 g_007BAE7C[0x8];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern u8 g_007BEAD4[0x8];
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D400;   /* (small data) */
extern int g_0045D430;   /* (small data) */
extern int g_0045D434;   /* (small data) */
extern int g_0045D460;   /* (small data) */
extern int g_0045D488;   /* (small data) */
extern int g_0045D48C;   /* (small data) */
extern int g_0045D500;   /* (small data) */
extern int g_0045D574;   /* (small data) */
extern int g_0045D578;   /* (small data) */
extern int g_0045D5EC;   /* (small data) */
extern int g_0045D5F0;   /* (small data) */
extern int g_0045D5F4;   /* (small data) */
extern int g_0045D6EC;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_700000C0 (*(int *)PS2_PTR(0x700000C0))   /* (scratchpad) */
#define g_700000C4 (*(int *)PS2_PTR(0x700000C4))   /* (scratchpad) */
#define g_700000C8 (*(int *)PS2_PTR(0x700000C8))   /* (scratchpad) */
#define g_700000CC (*(int *)PS2_PTR(0x700000CC))   /* (scratchpad) */
#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */
#define g_7000088C (*(int *)PS2_PTR(0x7000088C))   /* (scratchpad) */
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */

int func_001204B0();
void *func_001206B0();
void *func_00120928();
int func_001904E0();
int func_002F6C20();
int func_002F6C90();
int func_002F6D10();
int func_002F6D80();
int func_002F6E70();
int func_002F6F60();

/* 0x00183840, 0x164 bytes. */
float func_00183840(void)
{
    int bVar1;
    float fVar2;

    if ((*(u32 *)g_00669DB8 == 3) && ((*(u32 *)g_00669F60 & 2) != 0)) {
        bVar1 = func_002F41E0(*(u32 *)(g_00669DB8 + 0x78));
        fVar2 = (float)bVar1;
    }
    else {
        bVar1 = func_002F41E0(*(u32 *)(g_00669DB8 + 0x30));
        fVar2 = (float)bVar1;
        if ((*(u32 *)g_00669F60 & 2) != 0) {
            bVar1 = func_002F41E0(*(u32 *)(g_00669DB8 + 0x78));
            fVar2 = (fVar2 + (float)bVar1) * 0.5f;
        }
    }
    return (fVar2 * 2.0f) / 165.0f + 0.9f;
}

/* 0x00184100, 0x168 bytes. */
void func_00184100(void)
{
    int aiStack_30[10];                  /* the 10 ids listed at 0x00406970 (Ghidra split it) */
    int iVar1;
    u8 * iVar3;
    int iVar6;
    int * piVar2;
    u16 * puVar4;
    u32 uVar5;

    iVar6 = 0;
    iVar3 = g_005BA690;
    for (uVar5 = 0; uVar5 < 10; uVar5++)
        aiStack_30[uVar5] = *(u32 *)(g_00406970 + uVar5 * 4);
    do {
        uVar5 = 0;
        piVar2 = (int *)PS2_PTR((*(int *)(iVar3 + 0x14) + *(int *)PS2_PTR((*(int *)(iVar3 + 0x14) + 4))));
        iVar1 = *piVar2;
        puVar4 = (u16 *)(piVar2 + 4);
        if (iVar1 != 4) {
            do {
                func_00183E70((u8 *)PS2_PTR(*(u32 *)g_005BA6A0 + ((u32)*puVar4 * 10 + (u32)*puVar4) * 4));
                uVar5 = uVar5 + 1;
                puVar4 = puVar4 + 0x10;
            } while (uVar5 < iVar1 - 4U);
        }
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + 4;
    } while (iVar6 < 5);
    uVar5 = 0;
    piVar2 = aiStack_30;
    do {
        func_00183E70((u8 *)PS2_PTR(*(u32 *)g_005BA6A0 + *piVar2 * 0x2C));
        uVar5 = uVar5 + 1;
        piVar2 = piVar2 + 1;
    } while (uVar5 < 10);
}
/* MISSING ['0x406970', '0x406974', '0x406978', '0x40697c', '0x406980', '0x406984', '0x406988', '0x40698c', '0x406990', '0x406994'] */

/* 0x00184AE0, 0x2EC bytes. */
int func_00184AE0(u8 *param_1, int param_2, int param_3)
{
    int uVar1;

    if (param_2 == 2) {
        if ((((param_3 == 0x7A) || (param_3 == 0x79)) || (param_3 == 0x78)) ||
              ((param_3 == 0x77 || (param_3 == 0x76)))) {
            uVar1 = 0xB;
        }
        else if (((param_3 == 0x7F) || (param_3 == 0x6A)) ||
                        ((param_3 == 0x69 || ((param_3 == 0x68 || (param_3 == 0x67)))))) {
            uVar1 = 0x14;
        }
        else if (((((param_3 == 0x83) || (param_3 == 0x82)) || (param_3 == 0x81)) ||
                          ((param_3 == 0x80 || (param_3 == 0x31)))) ||
                        (((param_3 == 0x30 || ((param_3 == 0x2F || (param_3 == 0x2E)))) || (param_3 == 0x2D))))
        {
            uVar1 = 0x11;
        }
        else if ((((param_3 == 0x93) || (param_3 == 0x92)) || (param_3 == 0x74)) ||
                        (((param_3 == 0x73 || (param_3 == 0x2A)) || ((param_3 == 0x29 || (param_3 == 0x28))))))
        {
            uVar1 = 0x13;
        }
        else if (((param_3 == 0x84) || (param_3 == 0x6B)) || ((param_3 == 0x4C || (param_3 == 0x1F)))) {
            uVar1 = 0x15;
        }
        else if ((((param_3 == 0xEC) || (param_3 == 0xE5)) || (param_3 == 0xE4)) ||
                        ((((param_3 == 0xE3 || (param_3 == 0xE2)) ||
                            ((param_3 == 0xE1 || ((param_3 == 0x91 || (param_3 == 0x90)))))) ||
                          (((param_3 == 0x8F ||
                              (((((param_3 == 0x8E || (param_3 == 0x8D)) || (param_3 == 0x7E)) ||
                                  ((param_3 == 0x48 || (param_3 == 0x47)))) || (param_3 == 0x46)))) ||
                            (((param_3 == 0x45 || (param_3 == 0x44)) || ((param_3 == 0x1D || (param_3 == 0x1C)))))
                            ))))) {
            uVar1 = 0x12;
        }
        else if (((((param_3 == 0x87) || (param_3 == 0x75)) || (param_3 == 0x57)) ||
                          ((param_3 == 0x4D || (param_3 == 0x20)))) || (param_3 == 10)) {
            uVar1 = 0x17;
        }
        else {
            uVar1 = *(u8 *)(param_1 + 1);
        }
    }
    else {
        uVar1 = *(u8 *)(param_1 + 1);
    }
    return uVar1;
}

/* 0x001D9C80, 0x578 bytes. */
int func_001D9C80(u8 *param_1, int param_2, int param_3, int param_4)
{
    int bVar5;
    int iVar2;
    long long lVar4;
    u32 uVar1;
    unsigned long long uVar3;

    bVar5 = false;
    if (*(u32 *)g_00669DB8 == 2) {
        uVar1 = 0x54;
    }
    else {
        uVar1 = (u32)(*(u8 *)g_0073C79A);
        if (*(u32 *)g_00669DB8 == 3) {
            uVar1 = 0x55;
        }
    }
    param_2 = param_2 & 0xFFFF;
    if (param_2 == 0x3E9) {
        if (param_3 == *(u8 *)PS2_PTR((*(u8 *)(g_0073C79A + 0x3) + 0x73C79B))) {
            bVar5 = true;
        }
    }
    else if (param_2 == 1000) {
        uVar1 = func_0032F420(0);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if ((((param_2 == 0x3BA) || (param_2 == 0x3B9)) || (param_2 == 0x3B8)) ||
                    ((param_2 == 0x3B7 || (param_2 == 0x3B6)))) {
        uVar3 = func_0032F420(param_2 - 0x3B5);
        uVar1 = func_0032F2E0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (param_2 == 900) {
        uVar1 = func_0032F420(0);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (((param_2 == 0x22) || (param_2 == 0x21)) ||
                    ((param_2 == 0x20 || ((param_2 == 0x1F || (param_2 == 0x1E)))))) {
        uVar3 = func_0032F420(param_2 - 0x1D);
        uVar1 = func_0032F2A0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (param_2 == 0x1D) {
        uVar3 = func_0032F420(0);
        uVar1 = func_0032F2A0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (param_2 == 0x1C) {
        uVar1 = func_0020E230(0x41);
        bVar5 = param_3 == *(u8 *)PS2_PTR((*(u32 *)(g_005BA694 + 0xC) + (uVar1 & 0xFFFF) * 0x2C + 6));
        if (((*(u32 *)g_00669F60 & 2) != 0) &&
              (uVar1 = func_0020E230(0x42), param_3 == *(u8 *)PS2_PTR((*(u32 *)(g_005BA694 + 0xC) + (uVar1 & 0xFFFF) * 0x2C + 6))
              )) {
            bVar5 = true;
        }
    }
    else if ((((param_2 == 0x1B) || (param_2 == 0x1A)) || (param_2 == 0x19)) ||
                    ((param_2 == 0x18 || (param_2 == 0x17)))) {
        iVar2 = func_0032F420(param_2 - 0x16);
        if (param_3 == *(u8 *)PS2_PTR((*(u32 *)(g_005BA694 + 0xC) + iVar2 * 0x2C + 6))) {
            bVar5 = true;
        }
    }
    else if (param_2 == 0x16) {
        iVar2 = func_0032F420(0);
        if (param_3 == *(u8 *)PS2_PTR((*(u32 *)(g_005BA694 + 0xC) + iVar2 * 0x2C + 6))) {
            bVar5 = true;
        }
    }
    else if (param_2 == 0x15) {
        lVar4 = func_00334A50();
        if (lVar4 != 0) {
            bVar5 = true;
        }
    }
    else if (((param_2 == 0x14) || (param_2 == 0x13)) ||
                    ((param_2 == 0x12 || ((param_2 == 0x11 || (param_2 == 0x10)))))) {
        uVar3 = func_0032F420(param_2 - 0xF);
        uVar1 = func_0032F7D0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (param_2 == 0xF) {
        uVar3 = func_0032F420(0);
        uVar1 = func_0032F7D0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if ((((param_2 == 0xE) || (param_2 == 0xD)) || (param_2 == 0xC)) ||
                    ((param_2 == 0xB || (param_2 == 10)))) {
        uVar3 = func_0032F420(param_2 - 9);
        uVar1 = func_0032F2E0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (param_2 == 9) {
        uVar3 = func_0032F420(0);
        uVar1 = func_0032F2E0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (((param_2 == 8) || (param_2 == 7)) ||
                    ((param_2 == 6 || ((param_2 == 5 || (param_2 == 4)))))) {
        uVar3 = func_0032F420(param_2 - 3);
        uVar1 = func_001D9BC0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (param_2 == 3) {
        uVar3 = func_0032F420(0);
        uVar1 = func_001D9BC0(uVar3);
        if (param_3 == uVar1) {
            bVar5 = true;
        }
    }
    else if (param_2 == 2) {
        if (param_3 == *(u32 *)(param_1 + 0x18)) {
            bVar5 = true;
        }
    }
    else if (param_2 == 1) {
        if (param_3 == *(u8 *)PS2_PTR((*(u32 *)g_005BA694 + uVar1 * 100))) {
            bVar5 = true;
        }
    }
    else if ((param_2 == 0) && (param_3 == *(u8 *)g_0073C79A)) {
        bVar5 = true;
    }
    if (param_4 == 0) {
        bVar5 = bVar5 != true;
    }
    return bVar5;
}

/* 0x001DD0F0, 0x258 bytes. */
void func_001DD0F0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int iVar2;
    int iVar4;
    int iVar5;
    long long lVar1;
    int * piVar3;
    u32 * puVar7;
    u32 uVar6;

    if ((param_3 & 0xFFFF) != 0x252) {
        func_001DCF10(param_2, param_3, param_5);
        puVar7 = (u32 *)PS2_PTR(param_2);
        uVar6 = 0;
        if (*puVar7 != 0) {
            iVar4 = 0;
            do {
                piVar3 = (int *)PS2_PTR((puVar7[1] + iVar4));
                if (*(u8 *)PS2_PTR(((int)PS2_ADDR(piVar3) + 0xE)) != 0xFF) {
                    iVar2 = (u32)*(u8 *)PS2_PTR(((int)PS2_ADDR(piVar3) + 0xE)) * 0x30;
                    iVar5 = iVar2 + 0x6C3590;
                    if (*(int *)(g_006C3598 + iVar2) == 0) {
                        return;
                    }
                    if ((char)piVar3[3] == 0) {
                        lVar1 = func_0020E140();
                        if ((lVar1 == 0) && (lVar1 = func_0020E170(), lVar1 == 0)) {
                            lVar1 = PS2_ADDR(func_001BE5E0());
                        }
                        else {
                            lVar1 = PS2_ADDR(func_001BE680());
                        }
                        if (lVar1 == 0) {
                            return;
                        }
                        func_0014FCA0((u8 *)PS2_PTR(lVar1), (void *)PS2_PTR(iVar5));
                        iVar2 = (int)lVar1;
                        *piVar3 = iVar2;
                        *(u8 *)((u8 *)PS2_PTR(iVar2) + 0x168) = *(u8 *)((u8 *)PS2_PTR(iVar2) + 0x168) & 0xFE | 1;
                        *(u8 *)((u8 *)PS2_PTR(iVar2) + 0x165) = *(u8 *)PS2_PTR(((int)PS2_ADDR(piVar3) + 0xD));
                    }
                    else {
                        lVar1 = func_0020E140();
                        if ((lVar1 == 0) && (lVar1 = func_0020E170(), lVar1 == 0)) {
                            lVar1 = PS2_ADDR(func_001BE630());
                        }
                        else {
                            lVar1 = PS2_ADDR(func_001BE6D0());
                        }
                        if (lVar1 == 0) {
                            return;
                        }
                        func_00149620((void *)PS2_PTR(lVar1), (void *)PS2_PTR(iVar5), 0);
                        iVar2 = (int)lVar1;
                        *piVar3 = iVar2;
                        *(u8 *)((u8 *)PS2_PTR(iVar2) + 0x20C) = *(u8 *)((u8 *)PS2_PTR(iVar2) + 0x20C) & 0xFE | 1;
                        *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x1FC) = param_4;
                        *(u8 *)((u8 *)PS2_PTR(iVar2) + 0x201) = *(u8 *)PS2_PTR(((int)PS2_ADDR(piVar3) + 0xD));
                    }
                    iVar2 = *(int *)PS2_PTR((param_1 & 0xFFFF) * 8 +
                                                      *(int *)PS2_PTR(g_0045D3E0 * 0x38 +
                                                                        (u32)*(u8 *)PS2_PTR((param_1 & 0xFFFF) +
                                                                                                      *(int *)PS2_PTR(g_0045D3E0 * 0x38 + 0x730DFC)) * 4 +
                                                                      0x730E08) + 4) + (uVar6 & 0xFFFF) * 0x10;
                    *(u8 *)((u8 *)PS2_PTR(iVar2) + 0xF) = *(u8 *)((u8 *)PS2_PTR(iVar2) + 0xF) | 2;
                }
                uVar6 = uVar6 + 1;
                iVar4 = iVar4 + 0x10;
            } while (uVar6 < *puVar7);
        }
    }
}

/* 0x001E1680, 0x158 bytes. */
void func_001E1680(int param_1, int param_2)
{
    int cVar3;
    float fVar8;
    int iVar5;
    int iVar6;
    int iVar7;
    u32 * puVar4;
    int uVar1;
    u32 uVar2;

    iVar7 = 0;
    cVar3 = '0';
    iVar6 = 0;
    fVar8 = 0.0f;
    do {
        cVar3 = cVar3 + -6;
        fVar8 = fVar8 - 0.3f;
        uVar1 = *(u16 *)PS2_PTR(((param_1 & 0xFFFF) * 8 + *(int *)PS2_PTR((g_0045D3E0 * 0x38 + 0x730E10)) + iVar6));
        iVar5 = (u32)uVar1 * 4;
        puVar4 = (u32 *)PS2_PTR((*(int *)PS2_PTR((g_0045D3E0 * 0x38 + 0x730E04)) + iVar5));
        *puVar4 = *puVar4 | 2;
        uVar2 = *(u32 *)PS2_PTR((*(int *)PS2_PTR((g_0045D3E0 * 0x38 + 0x730DE0)) + iVar5));
        func_001E01D0(fVar8, uVar1);
        func_001E1480(uVar1, uVar2, param_2, cVar3);
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + 2;
        puVar4 = (u32 *)PS2_PTR((*(int *)PS2_PTR((g_0045D3E0 * 0x38 + 0x730E04)) + iVar5));
        *puVar4 = *puVar4 & 0xFFFFFFFD;
    } while (iVar7 < 4);
}

/* 0x001E96D0, 0x8 bytes, matching. Returns its argument (an empty step). */
static int func_001E96D0(int a)
{
    return a;
}

/* 0x001E96E0, 0x8 bytes, matching. The same. */
static int func_001E96E0(int a)
{
    return a;
}

#ifdef SW2E_PC
#define BITS6(p) (((struct { u8 lo : 6; u8 hi : 2; } *)(p))->hi)
#else
extern u8 g_00669DB0_s[];
#define BITS6(p) (((struct { u8 lo : 6; u8 hi : 2; } *)g_00669DB0_s)->hi)
#endif

/* 0x001E96F0, 0xDC bytes, matching. */
void func_001E96F0(int param_1)
{
    int m;
    long long r;

    func_001E96D0(param_1);
    func_001E96E0(param_1);
    if (param_1 > 0x46) {
        g_0045D400 = 0;
        m = 0;
    } else if (BITS6(g_00669DB0) == 0) {
        g_0045D400 = 0;
        m = 0;
    } else {
        m = 1;
        g_0045D400 = 1;
    }
    r = m;
    if (r != 0) {
        switch (r) {
        case 3:
            func_001E98E0(param_1);
            func_001EA220(param_1);
            break;
        case 1:
            func_001E98E0(param_1);
            break;
        case 2:
            func_001EA220(param_1);
            break;
        }
    }
}

/* 0x001E9D30, 0x354 bytes. */
void func_001E9D30(int param_1)
{
    u8 auStack_8[4];
    float fVar9;
    int iStack_4;
    int iVar6;
    int iVar7;
    int iVar8;
    int * piVar2;
    int * piVar3;
    int * piVar4;
    int * piVar5;
    u32 uVar1;

    if (*(u32 *)g_007315A0 <= param_1) {
        if (*(u32 *)(g_007315A0 + 0x4) < param_1) {
            if ((*(u32 *)(g_007315A0 + 0x4) < param_1) && (*(u32 *)(g_007315A0 + 0x34) <= *(u32 *)(g_007315A0 + 0x30))) {
                func_001E9980();
            }
        }
        else {
            if ((float)(*(u32 *)(g_007315A0 + 0x4) - param_1) <= 5.0f) {
                fVar9 = ((float)(*(u32 *)(g_007315A0 + 0x4) - param_1) / 5.0f) * 128.0f;
                if (2.1474836e+09f <= fVar9) {
                    fVar9 = fVar9 - 2.1474836e+09f;
                }
                uVar1 = (int)fVar9 & 0xFF;
            }
            else if ((float)(param_1 - *(u32 *)g_007315A0) <= 5.0f) {
                fVar9 = ((float)(param_1 - *(u32 *)g_007315A0) / 5.0f) * 128.0f;
                if (2.1474836e+09f <= fVar9) {
                    fVar9 = fVar9 - 2.1474836e+09f;
                }
                uVar1 = (int)fVar9 & 0xFF;
            }
            else {
                uVar1 = 0x80;
            }
            iVar7 = 0;
            piVar5 = (int *)PS2_PTR(0x731390);
            piVar4 = piVar5;
            piVar3 = piVar5;
            do {
                if (*piVar5 == 0) {
                    return;
                }
                iVar8 = piVar4[0x88];
                iVar6 = 0;
                if ((char)piVar3[0x8C] != 0) {
                    piVar2 = piVar5;
                    do {
                        func_001E95F0(piVar2, iVar8, piVar4[0x8A], uVar1, 0);
                        *(u32 *)(g_0056CCC0) = 0x41A00000;
                        *(u32 *)(g_0056CCC0 + 0x4) = 0x41A00000;
                        func_00146D80((u8 *)PS2_PTR(*piVar2), &iStack_4, (int *)(auStack_8));
                        *(u32 *)(g_0056CCC0) = 0x41800000;
                        iVar6 = iVar6 + 1;
                        piVar2 = piVar2 + 3;
                        *(u32 *)(g_0056CCC0 + 0x4) = 0x41800000;
                        iVar8 = iVar8 + iStack_4;
                    } while (iVar6 < (int)(u32)*(u8 *)(piVar3 + 0x8C));
                }
                iVar7 = iVar7 + 1;
                piVar5 = piVar5 + 0x42;
                piVar4 = piVar4 + 1;
                piVar3 = (int *)PS2_PTR(((int)PS2_ADDR(piVar3) + 1));
            } while (iVar7 < 2);
        }
    }
}

/* 0x001EA860, 0x37C bytes. */
void func_001EA860(u8 *param_1, int param_2, int param_3)
{
    int bVar1;
    int iVar6;
    long long lVar10;
    long long lVar8;
    long long lVar9;
    int sVar2;
    int sVar3;
    int sVar5;
    int sVar7;
    u32 uVar4;

    if (param_3 == 0) {
        if ((*(u32 *)(param_1 + 0x80) & 0x400) == 0) {
            lVar10 = 1;
        }
        else {
            lVar10 = (long long)*(short *)(param_1 + 0x4E);
        }
        lVar8 = (long long)(int)((int)lVar10 + (u32)*(u8 *)(param_1 + 0x74));
    }
    else {
        lVar8 = 0;
        lVar10 = 0;
    }
    if (param_2 < 2) {
        param_2 = 1;
        uVar4 = *(u32 *)(param_1 + 0x80);
    }
    else {
        uVar4 = *(u32 *)(param_1 + 0x80);
    }
    if ((uVar4 & 0x8000) == 0) {
        lVar9 = (long long)((int)*(short *)(param_1 + 0x52) - (int)param_2);
        if (lVar8 < lVar9) {
            sVar3 = *(short *)(param_1 + 0x50);
            lVar8 = lVar9;
        }
        else {
            sVar3 = *(short *)(param_1 + 0x50);
        }
        sVar5 = (short)lVar8;
        sVar2 = sVar5;
        if (sVar3 < sVar5) {
            sVar2 = sVar3;
        }
        if (sVar2 < 1) {
            sVar3 = 0;
        }
        else if (sVar5 <= sVar3) {
            sVar3 = sVar5;
        }
        *(short *)(param_1 + 0x52) = sVar3;
        if (*(char *)(param_1 + 0x74) == 0) {
            lVar9 = (long long)((int)*(short *)(param_1 + 0x4E) - (int)param_2);
            if (lVar10 < lVar9) {
                sVar3 = *(short *)(param_1 + 0x4C);
                lVar10 = lVar9;
            }
            else {
                sVar3 = *(short *)(param_1 + 0x4C);
            }
            sVar7 = (short)lVar10;
            sVar2 = sVar7;
            if (sVar3 < sVar7) {
                sVar2 = sVar3;
            }
            if (sVar2 < 1) {
                sVar3 = 0;
            }
            else if (sVar7 <= sVar3) {
                sVar3 = sVar7;
            }
            *(short *)(param_1 + 0x4E) = sVar3;
        }
        if (lVar8 < *(short *)(param_1 + 0x4E)) {
            sVar3 = *(short *)(param_1 + 0x4C);
            if (sVar3 < sVar5) {
                sVar2 = sVar3;
            }
            else {
                sVar2 = sVar5;
            }
            if (sVar2 < 1) {
                sVar3 = 0;
            }
            else if (sVar5 <= sVar3) {
                sVar3 = sVar5;
            }
            *(short *)(param_1 + 0x4E) = sVar3;
        }
    }
    else {
        iVar6 = *(int *)(param_1 + 0x14) * 0xC0;
        if (param_2 < *(short *)(g_006A3AB2 + iVar6)) {
            sVar5 = *(short *)(g_006A3AB2 + iVar6) - (short)param_2;
            sVar3 = *(short *)(g_006A3AB0 + iVar6);
            sVar2 = sVar5;
            if (sVar3 < sVar5) {
                sVar2 = sVar3;
            }
            if (sVar2 < 1) {
                sVar3 = 0;
            }
            else if (sVar5 <= sVar3) {
                sVar3 = sVar5;
            }
            *(short *)(g_006A3AB2 + iVar6) = sVar3;
            if (*(short *)(g_006A3AB4 + iVar6) < sVar3) {
                *(short *)(g_006A3AB4 + iVar6) = sVar3;
            }
        }
        else {
            sVar3 = *(short *)(g_006A3AB0 + iVar6);
            sVar2 = sVar3;
            if (-1 < sVar3) {
                sVar2 = 0;
            }
            if (sVar2 < 1) {
                sVar3 = 0;
            }
            else if (-1 < sVar3) {
                sVar3 = 0;
            }
            *(short *)(g_006A3AB2 + iVar6) = sVar3;
            if (*(short *)(g_006A3AB4 + iVar6) < sVar3) {
                *(short *)(g_006A3AB4 + iVar6) = sVar3;
            }
            iVar6 = *(int *)(g_006A3A44 + iVar6);
            func_001CCFA0((u8 *)PS2_PTR(iVar6));
            bVar1 = *(u8 *)((u8 *)PS2_PTR(iVar6) + 0x19C);
            *(u8 *)((u8 *)PS2_PTR(iVar6) + 0x19C) = bVar1 & 0xFB | 4;
            *(u8 *)((u8 *)PS2_PTR(iVar6) + 0x19C) = bVar1 & 0xF3 | 4;
            *(u16 *)((u8 *)PS2_PTR(iVar6) + 300) = 1;
            *(u16 *)((u8 *)PS2_PTR(iVar6) + 0x12E) = 1;
        }
    }
}

/* 0x001EC380, 0x3C bytes, matching. */
void func_001EC380(u8 *param_1)
{
    if ((*(float *)(param_1 + 0x38) != 0.0f) == 0) {
        func_001EE9C0(param_1, 0);
    }
}

/* 0x001ECC10, 0x288 bytes. */
float func_001ECC10(u8 *param_1, int param_2)
{
    float afStack_50[20];
    float afStack_a0[20];
    int cVar1;
    float fVar6;
    float fVar7;
    int iVar3;
    long long lVar2;
    float * pfVar4;
    float * pfVar5;

    if ((*(u32 *)(param_1 + 0x80) & 0x800) == 0) {
        fVar7 = 0.9f;
        fVar6 = *(float *)(g_00669F84 + 0x8);
    }
    else {
        if ((param_2 == 3) || (param_2 == 2)) {
            fVar7 = *(float *)(g_00669F84 + 0x10);
        }
        else if ((param_2 == 1) || (param_2 == 0)) {
            fVar7 = *(float *)(g_00669F84 + 0xC);
        }
        else {
            fVar7 = 0.9f;
        }
        fVar6 = (float)(*(u32 *)g_00669F84) * 0.1f + *(float *)(g_00669F84 + 0x8) + 0.0f;
    }
    if (((param_2 == 3) || (param_2 == 2)) || (param_2 == 1)) {
        fVar7 = fVar7 * fVar6;
    }
    else if (param_2 == 0) {
        fVar7 = fVar7 + fVar6;
    }
    lVar2 = func_0036D2E0();
    if (lVar2 != 0) {
        if ((param_2 != 2) && (param_2 != 1)) {
            cVar1 = *(u8 *)(param_1 + 0x79);
            goto LAB_001ecd88;
        }
        iVar3 = func_0036D6D0();
        fVar7 = fVar7 * (((float)(iVar3 + -1) / 23.0f) / 3.0f + 1.0f);
    }
    cVar1 = *(u8 *)(param_1 + 0x79);
LAB_001ecd88:
    if (((cVar1 == 1) &&
            (((*(u32 *)(param_1 + 0x80) & 0x400) != 0 || ((*(u32 *)(param_1 + 0x80) & 0x10000000) != 0))
            )) && (param_2 != 3)) {
        if (param_2 == 2) {
            pfVar4 = afStack_a0;
            pfVar5 = (float *)(g_0040CCE0 + 0x50);
            iVar3 = 10;
            do {
                iVar3 = iVar3 + -1;
                fVar6 = pfVar5[1];
                *pfVar4 = *pfVar5;
                pfVar4[1] = fVar6;
                pfVar5 = pfVar5 + 2;
                pfVar4 = pfVar4 + 2;
            } while (0 < iVar3);
            fVar7 = fVar7 * afStack_a0[*(u32 *)(g_00669F84 + 0x4)];
        }
        else if (param_2 == 1) {
            pfVar4 = afStack_50;
            pfVar5 = (float *)(g_0040CCE0);
            iVar3 = 10;
            do {
                iVar3 = iVar3 + -1;
                fVar6 = pfVar5[1];
                *pfVar4 = *pfVar5;
                pfVar4[1] = fVar6;
                pfVar5 = pfVar5 + 2;
                pfVar4 = pfVar4 + 2;
            } while (0 < iVar3);
            fVar7 = fVar7 * afStack_50[*(u32 *)(g_00669F84 + 0x4)];
        }
        else if (param_2 != 0) {
            return fVar7;
        }
    }
    return fVar7;
}
/* MISSING ['0x669f84', '0x669f8c', '0x669f90', '0x669f94'] */

/* 0x001ED240, 0xC4 bytes, matching. */
int func_001ED240(u8 *param_1, int param_2)
{
#ifdef SW2E_PC
    int iVar1;

    if (*(char *)(param_1 + 0x7A) == 2) {
        if (*(int *)(param_1 + 0x18) == param_2) {
            return 1;
        }
        if (((*(u32 *)(param_1 + 0x80) & 0x20000) != 0) && ((*(u32 *)((u8 *)PS2_PTR(param_2) + 0x80) & 0x30) != 0)) {
            for (iVar1 = *(int *)(param_1 + 0x14) * 0xC0 + 0x6A3A30; iVar1 != 0;
                    iVar1 = *(int *)((u8 *)PS2_PTR(iVar1) + 4)) {
                if (*(int *)((u8 *)PS2_PTR(iVar1) + 8) == *(int *)((u8 *)PS2_PTR(param_2) + 0x14) * 0xC0 + 0x6A3A30) {
                    return 1;
                }
            }
        }
    }
    return 0;
#else
    extern u8 g_00693970_s[];
    u8 *o, *t;

    if (param_1[0x7A] == 2) {
        if (*(int *)(param_1 + 0x18) == param_2)
            return 1;
        if ((*(u32 *)(param_1 + 0x80) & 0x20000) != 0 && (*(u32 *)((u8 *)param_2 + 0x80) & 0x30) != 0) {
            o = g_00693970_s + *(int *)(param_1 + 0x14) * 0xC0 + 0x100C0;
            t = g_00693970_s + *(int *)((u8 *)param_2 + 0x14) * 0xC0 + 0x100C0;
            for (; o != 0; o = *(u8 **)(o + 4)) {
                if (*(u8 **)(o + 8) == t)
                    return 1;
            }
        }
    }
    return 0;
#endif
}

/* 0x001EF190, 0x518 bytes. */
void func_001EF190(u8 *param_1, int param_2, int param_3, int param_4)
{
    int iVar5;
    long long lVar2;
    long long lVar3;
    long long lVar8;
    int sVar1;
    int sVar4;
    int sVar6;
    int sVar7;

    if ((param_4 == 0) || ((*(u32 *)(param_1 + 0x80) & 0x20000) == 0)) {
        if ((*(u32 *)(param_1 + 0x80) & 0x20000) == 0) {
            sVar7 = *(short *)(param_1 + 0x4C);
            lVar8 = (long long)sVar7;
            sVar1 = *(short *)(param_1 + 0x4E);
            lVar3 = (long long)((int)sVar1 + (sVar7 * param_2) / 100);
            if (lVar8 < lVar3) {
                lVar2 = lVar8;
            }
            else {
                lVar2 = lVar3;
            }
            if (lVar2 < 2) {
                sVar4 = 1;
            }
            else {
                if (lVar8 < lVar3) {
                    lVar3 = lVar8;
                }
                sVar4 = (short)lVar3;
            }
            sVar6 = sVar4;
            if (lVar8 < sVar4) {
                sVar6 = sVar7;
            }
            if (sVar6 < 1) {
                sVar6 = 0;
            }
            else {
                sVar6 = sVar4;
                if (lVar8 < sVar4) {
                    sVar6 = sVar7;
                }
            }
            *(short *)(param_1 + 0x4E) = sVar6;
            if (param_3 == 0) {
                sVar6 = *(short *)(param_1 + 0x50);
                sVar7 = ((short)(sVar6 - sVar7) / 9) * (u16)*(u8 *)(param_1 + 0x74);
                lVar3 = (long long)sVar7;
                lVar8 = (long long)(((int)*(short *)(param_1 + 0x52) - (int)sVar1) + (sVar7 * param_2) / 100);
                if (lVar3 < lVar8) {
                    lVar2 = lVar3;
                }
                else {
                    lVar2 = lVar8;
                }
                if (lVar2 < 2) {
                    sVar7 = 1;
                }
                else {
                    if (lVar8 <= lVar3) {
                        lVar3 = lVar8;
                    }
                    sVar7 = (short)lVar3;
                }
                sVar4 = sVar4 + sVar7;
                sVar7 = sVar4;
                if (sVar6 < sVar4) {
                    sVar7 = sVar6;
                }
                if (sVar7 < 1) {
                    sVar6 = 0;
                }
                else if (sVar4 <= sVar6) {
                    sVar6 = sVar4;
                }
                *(short *)(param_1 + 0x52) = sVar6;
            }
            else {
                sVar7 = *(short *)(param_1 + 0x50);
                lVar8 = (long long)sVar7;
                lVar3 = (long long)((int)*(short *)(param_1 + 0x52) + ((int)sVar4 - (int)sVar1));
                if (lVar8 < lVar3) {
                    lVar2 = lVar8;
                }
                else {
                    lVar2 = lVar3;
                }
                if (lVar2 < 2) {
                    sVar1 = 1;
                }
                else {
                    if (lVar8 < lVar3) {
                        lVar3 = lVar8;
                    }
                    sVar1 = (short)lVar3;
                }
                sVar4 = sVar1;
                if (lVar8 < sVar1) {
                    sVar4 = sVar7;
                }
                if (sVar4 < 1) {
                    sVar1 = 0;
                }
                else if (lVar8 < sVar1) {
                    sVar1 = sVar7;
                }
                *(short *)(param_1 + 0x52) = sVar1;
            }
        }
        else {
            iVar5 = *(int *)(param_1 + 0x14) * 0xC0;
            sVar7 = *(short *)(g_006A3AB0 + iVar5);
            lVar8 = (long long)sVar7;
            lVar3 = (long long)((int)*(short *)(g_006A3AB2 + iVar5) + (sVar7 * param_2) / 100);
            if (lVar8 < lVar3) {
                lVar2 = lVar8;
            }
            else {
                lVar2 = lVar3;
            }
            if (lVar2 < 2) {
                sVar1 = 1;
            }
            else {
                if (lVar8 < lVar3) {
                    lVar3 = lVar8;
                }
                sVar1 = (short)lVar3;
            }
            sVar4 = sVar1;
            if (lVar8 < sVar1) {
                sVar4 = sVar7;
            }
            if (sVar4 < 1) {
                sVar1 = 0;
            }
            else if (lVar8 < sVar1) {
                sVar1 = sVar7;
            }
            *(short *)(g_006A3AB2 + iVar5) = sVar1;
            if (*(short *)(g_006A3AB4 + iVar5) < sVar1) {
                *(short *)(g_006A3AB4 + iVar5) = sVar1;
            }
            if ((param_3 == 0) && (iVar5 = *(int *)(g_006A3A34 + iVar5), iVar5 != 0)) {
                do {
                    sVar7 = *(short *)((u8 *)PS2_PTR(iVar5) + 0x80);
                    lVar8 = (long long)sVar7;
                    lVar3 = (long long)((int)*(short *)((u8 *)PS2_PTR(iVar5) + 0x82) + (sVar7 * param_2) / 100);
                    if (lVar8 < lVar3) {
                        lVar2 = lVar8;
                    }
                    else {
                        lVar2 = lVar3;
                    }
                    sVar1 = 1;
                    if (1 < lVar2) {
                        if (lVar8 < lVar3) {
                            lVar3 = lVar8;
                        }
                        sVar1 = (short)lVar3;
                    }
                    sVar4 = sVar1;
                    if (lVar8 < sVar1) {
                        sVar4 = sVar7;
                    }
                    if (sVar4 < 1) {
                        sVar1 = 0;
                    }
                    else if (lVar8 < sVar1) {
                        sVar1 = sVar7;
                    }
                    *(short *)((u8 *)PS2_PTR(iVar5) + 0x82) = sVar1;
                    if (*(short *)((u8 *)PS2_PTR(iVar5) + 0x84) < sVar1) {
                        *(short *)((u8 *)PS2_PTR(iVar5) + 0x84) = sVar1;
                    }
                    iVar5 = *(int *)((u8 *)PS2_PTR(iVar5) + 4);
                } while (iVar5 != 0);
            }
        }
    }
}

/* 0x001F78E0, 0xA0 bytes. */
void func_001F78E0(void)
{
    u8 * iVar1;
    u8 * iVar2;
    u8 * iVar3;
    int iVar4;
    int iVar5;

    iVar5 = 0;
    iVar3 = g_00732220;
    do {
        iVar2 = (u8 *)PS2_PTR(*(int *)(iVar3 + 0x2E0));
        iVar4 = 0;
        *(unsigned long long *)(iVar2 + 0x1E1E0) = 0;
        *(unsigned long long *)(iVar2 + 0x1E1F0) = 0;
        *(unsigned long long *)(iVar2 + 0x1E200) = 0;
        *(unsigned long long *)(iVar2 + 0x1E210) = 0;
        iVar1 = iVar2;
        do {
            iVar4 = iVar4 + 1;
            *(unsigned long long *)(iVar2 + 0x1DEF0) = 0;
            *(unsigned long long *)(iVar2 + 0x1DF00) = 0;
            iVar2 = iVar2 + 0x50;
            *(unsigned long long *)(iVar1 + 0x1D950) = 0;
            *(unsigned long long *)(iVar1 + 0x1D960) = 0;
            *(unsigned long long *)(iVar1 + 0x1D9A0) = 0;
            *(unsigned long long *)(iVar1 + 0x1D9B0) = 0;
            iVar1 = iVar1 + 0xA0;
        } while (iVar4 < 9);
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + 4;
    } while (iVar5 < 2);
}

/* 0x001FA620, 0xF0 bytes. */
void func_001FA620(void)
{
    u8 * iVar1;
    u8 * iVar3;
    int iVar4;
    unsigned long long uVar2;

    iVar4 = 0;
    iVar3 = g_00732220;
    *(u32 *)(g_007325E4) = 0;
    do {
        iVar1 = (u8 *)PS2_PTR(*(int *)(iVar3 + 0x2E0));
        uVar2 = func_00106C90(*(unsigned long long *)g_0068F100, 0x3F97);
        func_001057F0(iVar1 + 0x1AE60, uVar2, 0);
        *(unsigned long long *)(iVar1 + 0x1AE80) = 0x3F80000060808080;
        *(unsigned long long *)(iVar1 + 0x1AE90) = 0;
        *(unsigned long long *)(iVar1 + 0x1AEA0) = 0;
        iVar1 = (u8 *)PS2_PTR(*(int *)(iVar3 + 0x2E0));
        uVar2 = func_00106C90(*(unsigned long long *)g_0068F100, 0x3F97);
        func_001057F0(iVar1 + 0x1AEB0, uVar2, 0);
        iVar4 = iVar4 + 1;
        *(unsigned long long *)(iVar1 + 0x1AED0) = 0x3F80000060808080;
        iVar3 = iVar3 + 4;
        *(unsigned long long *)(iVar1 + 0x1AEE0) = 0;
        *(unsigned long long *)(iVar1 + 0x1AEF0) = 0;
    } while (iVar4 < 2);
}

/* 0x001FAF00, 0x540 bytes. */
void func_001FAF00(int param_1)
{
    int bVar1;
    int bVar2;
    float fVar16;
    int iVar10;
    int iVar14;
    int iVar15;
    int iVar3;
    int iVar9;
    int * piVar13;
    u32 * puVar12;
    u32 uVar11;
    u32 uVar4;
    u32 uVar5;
    unsigned long long uVar6;
    u32 uVar7;
    unsigned long long uVar8;

    iVar9 = (int)param_1 * 0x14;
    piVar13 = (int *)PS2_PTR((iVar9 + 0x732640));
    iVar10 = *(int *)PS2_PTR((g_70000150 * 4 + 0x732500));
    if (*(char *)(g_0073264C + iVar9) == 0) {
        *piVar13 = 0;
    }
    else {
        if ((*(u32 *)g_00669F60 & 2) == 0) {
            iVar14 = 200;
        }
        else {
            if (param_1 == 0) {
                iVar14 = 0;
            }
            else {
                iVar14 = 0xC0;
            }
            iVar14 = iVar14 + 100;
        }
        *piVar13 = *piVar13 + 1;
        iVar15 = *(int *)(g_00732644 + iVar9) - *(int *)(g_00732648 + iVar9);
        fVar16 = (float)*piVar13 / 12.0f;
        fVar16 = (float)((u32)(1.0f < fVar16) * 0x3F800000 | (int)fVar16 * (u32)(1.0f >= fVar16));
        iVar3 = func_001020C0();
        uVar11 = iVar3 / 3 & 1;
        if ((iVar3 / 3 < 0) && (uVar11 != 0)) {
            uVar11 = uVar11 - 2;
        }
        iVar3 = iVar15 + 0xC;
        if (0x17 < iVar3) {
            iVar3 = 0x18;
        }
        if (iVar3 < 0) {
            uVar4 = 0;
        }
        else {
            uVar4 = iVar15 + 0xC;
            if (0x17 < (int)uVar4) {
                uVar4 = 0x18;
            }
        }
        uVar7 = 0xC - iVar15;
        if ((int)uVar7 < 0x18) {
            uVar5 = uVar7;
        }
        else {
            uVar5 = 0x18;
        }
        if ((int)uVar5 < 0) {
            uVar7 = 0;
        }
        else if (0x17 < (int)uVar7) {
            uVar7 = 0x18;
        }
        bVar1 = *(u8 *)(g_0073264D + iVar9);
        bVar2 = *(u8 *)(g_0073264E + iVar9);
        *(char *)(g_0073264D + iVar9) = (char)uVar4;
        *(char *)(g_0073264E + iVar9) = (char)uVar7;
        iVar10 = iVar10 + (int)param_1 * 400;
        iVar15 = (int)(fVar16 * (float)((u32)*(u8 *)(g_0073264D + iVar9) << 3));
        iVar3 = (int)(((u32)(iVar14 * 0x280) / 0x1E0) * 0x1C0) >> 9;
        uVar8 = (long long)(iVar3 * 8 + 0x7900) << 0x10;
        uVar6 = (long long)((iVar3 + 0x12) * 8 + 0x7900) << 0x10;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D630) = uVar8 | 0xFFFE000078E0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D640) = uVar6 | 0xFFFE000079C0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D680) = uVar8 | 0xFFFE000079C0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D690) = uVar6 | 0xFFFE00008640;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D6D0) = uVar8 | 0xFFFE00008640;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D6E0) = uVar6 | 0xFFFE00008720;
        if ((1.0f <= fVar16 && (uVar7 & 0xFF) <= (u32)bVar2) || (uVar11 != 1)) {
            puVar12 = (u32 *)(g_00425CD0 + (u32)*(u8 *)(g_00732650 + iVar9) * 4);
        }
        else {
            puVar12 = (u32 *)(g_00425CD0 + 0x20);
        }
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D710) = (unsigned long long)*puVar12 | 0x3F80000000000000;
        iVar14 = (int)(((u32)((iVar14 + 3) * 0x280) / 0x1E0) * 0x1C0) >> 9;
        uVar8 = (long long)(iVar14 * 8 + 0x7900) << 0x10;
        uVar6 = (long long)((iVar14 + 8) * 8 + 0x7900) << 0x10;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D720) = uVar8 | 0xFFFE000079C0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D730) =
                  (long long)(((int)((float)(200 - iVar15) * fVar16) + 0x9C) * 0x10 + 0x7000) | uVar6 |
                  0xFFFE00000000;
        if ((1.0f <= fVar16 && (uVar4 & 0xFF) <= (u32)bVar1) || (uVar11 != 1)) {
            puVar12 = (u32 *)(g_00425CD0 + (u32)*(u8 *)(g_0073264F + iVar9) * 4);
        }
        else {
            puVar12 = (u32 *)(g_00425CD0 + 0x20);
        }
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D760) = (unsigned long long)*puVar12 | 0x3F80000000000000;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D770) = (long long)((0x164 - iVar15) * 0x10 + 0x7000) | uVar8 | 0xFFFE00000000
        ;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1D780) = uVar6 | 0xFFFE00008640;
    }
}

/* 0x001FB6C0, 0x218 bytes. */
void func_001FB6C0(void)
{
    int bVar1;
    int iVar2;

    bVar1 = (*(u32 *)g_00669F60 & 2) != 0;
    func_002492C0();
    func_0024BAB0();
    func_0024A9B0();
    if ((*(u32 *)PS2_PTR((*(short *)g_00574F58 * 0xC0 + 0x6A3AE8)) & 1) != 0) {
        if (bVar1) {
            func_00261470((unsigned char *)PS2_PTR(*(int *)PS2_PTR((g_70000150 * 4 + 0x732500)) + 0x195E0), (unsigned char *)PS2_PTR(*(short *)g_00574F58 * 0xC0 + 0x6A3A30));
        }
        else {
            func_0025EE30((unsigned char *)PS2_PTR(*(int *)PS2_PTR((g_70000150 * 4 + 0x732500)) + 0x195E0), (unsigned char *)PS2_PTR(*(short *)g_00574F58 * 0xC0 + 0x6A3A30));
        }
    }
    if ((bVar1) && ((*(u32 *)PS2_PTR((*(short *)g_00575588 * 0xC0 + 0x6A3AE8)) & 1) != 0)) {
        func_00261470((unsigned char *)PS2_PTR(*(int *)PS2_PTR((g_70000150 * 4 + 0x732500)) + 0x1A220), (unsigned char *)PS2_PTR(*(short *)g_00575588 * 0xC0 + 0x6A3A30));
    }
    if ((!bVar1) && ((*(u32 *)g_00669F60 & 0xC) == 0)) {
        func_00262AD0();
    }
    func_001FA790();
    if (bVar1) {
        iVar2 = 0;
        do {
            func_001FAF00(iVar2);
            func_002688F0(iVar2);
            func_0026CCD0(iVar2);
            func_002705B0(iVar2);
            iVar2 = iVar2 + 1;
        } while (iVar2 < 2);
    }
    else {
        func_001FAF00(0);
        func_00267D10(0);
        func_00269DF0(0);
        func_0026FF00(0);
    }
    func_001F7980();
    func_003DF490();
}

/* 0x00200290, 0xC4 bytes. */
void func_00200290(u32 *param_1, int param_2)
{
    int bVar1;
    float fVar3;
    u8 * iVar2;

    if (param_2 == 0) {
        iVar2 = (u8 *)PS2_PTR(func_002185B0(7, 0));
        fVar3 = *(float *)PS2_PTR((g_7000088C * 4 + 0x45D468));
        bVar1 = *(u8 *)(iVar2 + 3);
        *param_1 = 0x437F0000;
        param_1[1] = 0;
        param_1[2] = 0x3F800000;
        param_1[3] = (1.0f - fVar3) * (255.0f - (float)bVar1);
    }
    else {
        *param_1 = 0x437F0000;
        param_1[1] = 0;
        param_1[2] = 0x3F800000;
        param_1[3] = 0x437F0000;
    }
}

/* 0x0020EAA0, 0x64 bytes, matching. */
void func_0020EAA0(int param_1, int param_2)
{
    int iVar1;

    if (param_2 != 0) {
        g_0045D434 = (u32)g_0045D434 > (u32)g_0045D430 ? g_0045D434 : g_0045D430;
        g_0045D430 = 0;
    }
    iVar1 = func_00102680(1, param_1 + 0xC08);
    g_0045D430 = g_0045D430 + (iVar1 + 0x7ffU & 0xFFFFF800);
}

#pragma push
#pragma opt_propagation off
#pragma push
#pragma opt_strength_reduction off
/* 0x00215790, 0xB4 bytes, matching. */
void func_00215790(void)
{
#ifdef SW2E_PC
    int bVar1;
    int iVar2;
    int iVar3;

    bVar1 = g_0045D48C != *(int *)PS2_PTR((g_0045D460 + 0xA0));
    g_0045D488 = (u32)bVar1;
    iVar3 = 0;
    iVar2 = g_0045D460 + (u32)bVar1 * 0x70;
    do {
        if (*(int *)PS2_PTR((iVar3 * 4 + 0x740430)) != 0) {
            func_00215850(iVar3, iVar2 + 0xA0, 0, 0);
        }
        iVar3 = iVar3 + 1;
    } while (iVar3 < 0x1E);
#else
    extern int g_00740430_s[];
    int v;
    long long r;
    int k;
    int p;

    if (g_0045D48C == *(int *)(g_0045D460 + 0xA0)) {
        g_0045D488 = 0;
        v = 0;
    } else {
        v = 1;
        g_0045D488 = 1;
    }
    r = v;
    p = g_0045D460 + (int)r * 0x70 + 0xA0;
    for (k = 0; k < 0x1E; k++) {
        if (g_00740430_s[k] != 0)
            func_00215850(k, p, 0, 0);
    }
#endif
}
#pragma pop
#pragma pop

/* 0x0022B890, 0xB4 bytes, matching. The next set bit after `*param_2` in the 0x280-bit map `param_1` (into
 * `*param_2`); 0 for none. */
int func_0022B890(u8 *param_1, u32 *param_2)
{
    u32 i = *param_2 + 1;
    u32 k;
    int n;
    u8 b;

    if (i >= 0x280)
        return 0;
    k = i >> 3;
    n = 8 - (i & 7);
    b = (u32)param_1[k] >> (i & 7);
    for (;;) {
        if (b == 0) {
            i += n;
        } else {
            while (n != 0) {
                if ((b & 1) != 0) {
                    *param_2 = i;
                    return 1;
                }
                b >>= 1;
                i++;
            }
        }
        k++;
        if (k >= 0x50)
            break;
        b = param_1[k];
        n = 8;
    }
    return 0;
}

/* 0x0022EF90, 0x190 bytes. */
void func_0022EF90(u8 *param_1, int param_2, int param_3)
{
    long long lVar1;
    u32 uVar2;

    if (param_3 == 3) {
        lVar1 = 0;
    }
    else if (param_3 == 2) {
        lVar1 = func_0023A5C0(param_2);
        *(u32 *)(g_005BC028) = (int)param_2;
    }
    else if (param_3 == 0) {
        uVar2 = 2;
        if (param_2 != 3) {
            if (param_2 == 2) {
                uVar2 = 1;
            }
            else {
                uVar2 = 3;
                if (param_2 == 1) {
                    uVar2 = 0;
                }
            }
        }
        lVar1 = func_0023A5C0(uVar2);
        *(u32 *)(g_005BC028) = uVar2;
    }
    else if (param_3 == 1) {
        if (param_2 < 0) {
            lVar1 = 0;
        }
        else {
            lVar1 = func_0023A4F0(param_2);
            *(u32 *)(g_005BC028) = (int)param_2;
            func_0017E110((int)((u32)(*(u8 *)g_00669DB2) * 3) >> 2);
            func_0023B530(((u32)(*(u8 *)(g_00669DB2 + 0x1)) << 2) / 5);
        }
    }
    else {
        lVar1 = 0;
    }
    if (lVar1 == 0) {
        func_0022F730(0);
        *param_1 = *param_1 | 8;
    }
    else {
        *param_1 = *param_1 | 0x20;
    }
}

/* MISSING ['0x5bc03c', '0x693703'] */

/* A 16-byte entry copied as one quadword. */
#ifdef SW2E_PC
typedef struct { u32 w[4]; } Q16F;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16F;
#endif

/* 0x00236ED0, 0x5C bytes. */
void func_00236ED0(u8 *param_1)
{
    u8 * iVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;

    *(u32 *)(param_1 + 0xBC) = *(u32 *)(param_1 + 0xBC) & 0xFFF8003F;
    *(u8 *)(param_1 + 0x7D) = 0;
    *(u32 *)(param_1 + 0xBC) = *(u32 *)(param_1 + 0xBC) | 1;
    iVar1 = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));
    *(u32 *)(iVar1 + 0x13C) = 0;
    *(Q16F *)(iVar1 + 0x1D0) = *(Q16F *)PS2_PTR(0x700000C0);
    func_00204CD0(param_1, 0x40000);
}

/* 0x00236F30, 0x84 bytes. */
int func_00236F30(u8 *param_1)
{
    u8 * iVar1;
    u8 * iVar6;
    long long lVar5;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;

    iVar6 = param_1;
    iVar1 = (u8 *)PS2_PTR(*(int *)(iVar6 + 0x14));
    lVar5 = func_001F45E0((float *)(iVar1 + 0x40), (float *)PS2_PTR(*(int *)PS2_PTR((*(int *)(iVar6 + 8) + 0x14)) + 0x40));
    if (lVar5 == 0) {
        *(u32 *)(iVar1 + 0x13C) = 0;
        uVar4 = g_700000CC;
        uVar3 = g_700000C8;
        uVar2 = g_700000C4;
        *(u32 *)(iVar1 + 0x1D0) = g_700000C0;
        *(u32 *)(iVar1 + 0x1D4) = uVar2;
        *(u32 *)(iVar1 + 0x1D8) = uVar3;
        *(u32 *)(iVar1 + 0x1DC) = uVar4;
        *(u32 *)(iVar6 + 0xBC) = *(u32 *)(iVar6 + 0xBC) & 0xFFFFFFFE;
        func_00207930(param_1);
    }
    return lVar5 != 0;
}

/* 0x00238930, 0x1AC bytes. */
int func_00238930(u8 *param_1, float *param_2)
{
    float fVar7;
    int iVar5;
    int iVar6;
    long long lVar4;
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    lVar4 = func_00238710(param_1);
    if (lVar4 == 0) {
        uVar3 = 0;
    }
    else {
        if ((*(u32 *)g_00669F60 & 8) == 0) {
            uVar1 = *(u32 *)PS2_PTR((*(int *)(param_1 + 0x10) + 0x10));
            uVar2 = *(u32 *)PS2_PTR((*(int *)PS2_PTR((*(int *)(param_1 + 8) + 0x10)) + 0x10));
            if (uVar1 < 0x47) {
                iVar5 = uVar1 * 0x68;
                if ((*(u32 *)g_00669F60 & 0xC) == 0) {
                    iVar5 = *(int *)(g_006A1DA4 + iVar5);
                }
                else if (*(char *)PS2_PTR((*(int *)(g_006A1D58 + iVar5) + 0x79)) == 0) {
                    iVar5 = 0x15E;
                }
                else {
                    iVar5 = 0x28A;
                }
            }
            else {
                iVar5 = 1;
            }
            if (uVar2 < 0x47) {
                iVar6 = uVar2 * 0x68;
                if ((*(u32 *)g_00669F60 & 0xC) == 0) {
                    iVar6 = *(int *)(g_006A1DA4 + iVar6);
                }
                else if (*(char *)PS2_PTR((*(int *)(g_006A1D58 + iVar6) + 0x79)) == 0) {
                    iVar6 = 0x15E;
                }
                else {
                    iVar6 = 0x28A;
                }
            }
            else {
                iVar6 = 1;
            }
            fVar7 = ((float)iVar5 * 0.5f) / ((float)iVar5 + (float)iVar6) + 0.75f;
            if ((*(u32 *)PS2_PTR((*(int *)(param_1 + 8) + 0xB8)) & 0xC) == 0) {
                fVar7 = fVar7 * 2.0f;
            }
            *param_2 = fVar7;
        }
        else {
            *param_2 = 1.0f;
        }
        uVar3 = 1;
    }
    return uVar3;
}

/* 0x00238F50, 0x1F0 bytes. */
int func_00238F50(u8 *param_1)
{
    int bVar3;
    u8 * iVar1;
    u8 * iVar7;
    u8 * iVar9;
    int sVar4;
    int sVar5;
    u32 uVar2;
    int uVar6;
    u32 uVar8;

    if ((*(u32 *)g_00669F60 & 0x10) == 0) {
        iVar9 = param_1;
        iVar1 = (u8 *)PS2_PTR(*(int *)(iVar9 + 0x14));
        uVar2 = *(u32 *)PS2_PTR((*(int *)(iVar1 + 0x210) + 0x18));
        bVar3 = false;
        if (((uVar2 & 8) != 0) && ((uVar2 & 0x20) == 0)) {
            bVar3 = true;
        }
        if (bVar3) {
            iVar7 = func_001F14E0(param_1);
            g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
            if ((g_7000015C >> 0x10) % 100 < (u32)*(u8 *)(iVar7 + 2)) {
                if (*(short *)(iVar9 + 0x88) < *(short *)(iVar9 + 0x86)) {
                    uVar8 = 0;
                }
                else {
                    *(u32 *)(iVar9 + 0xBC) = *(u32 *)(iVar9 + 0xBC) & 0xFFF8003F;
                    *(u8 *)(iVar9 + 0x7D) = 2;
                    sVar5 = *(short *)(iVar9 + 0x86);
                    sVar4 = sVar5;
                    if (-1 < sVar5) {
                        sVar4 = 0;
                    }
                    if (sVar4 < 1) {
                        sVar5 = 0;
                    }
                    else if (-1 < sVar5) {
                        sVar5 = 0;
                    }
                    *(short *)(iVar9 + 0x88) = sVar5;
                    func_00204CD0(param_1, 0x20000);
                    iVar7 = func_001F14E0(param_1);
                    if (*(u8 *)(iVar7 + 0xE) == 0) {
                        *(u16 *)(iVar9 + 0x78) = 0;
                    }
                    else {
                        uVar2 = ((u32)*(u8 *)(iVar7 + 0xE) * 0x32) / 0x3C;
                        uVar6 = (u16)uVar2;
                        if (uVar2 == 0) {
                            uVar6 = 1;
                        }
                        *(u16 *)(iVar9 + 0x78) = uVar6;
                    }
                    *(u32 *)(iVar9 + 0xBC) = *(u32 *)(iVar9 + 0xBC) | 0x40;
                    g_70000D60 = 0;
                    func_00253300(0xB, iVar1);
                    uVar8 = 1;
                }
            }
            else {
                uVar8 = 0;
            }
        }
        else {
            uVar8 = 0;
        }
    }
    else {
        uVar8 = 0;
    }
    return uVar8;
}

/* 0x00243C50, 0x19C bytes. */
int func_00243C50(u8 *param_1)
{
    u8 * iVar4;
    u16 sVar1;
    u16 sVar3;
    u32 uVar2;

    iVar4 = param_1;
    sVar3 = *PS2_LOADP(u16 *, (iVar4 + 0x210));
    if ((1 < *(u8 *)(iVar4 + 0x14E)) && (-1 < (long long)*(char *)(iVar4 + 0x19E) << 0x3D)) {
        if ((*(u32 *)(iVar4 + 0x13C) & 0x8000) != 0) {
            sVar3 = func_002431F0(param_1, sVar3, 0xFFFFFFFFFFFFFFFF);
        }
        if ((*(u32 *)(iVar4 + 0x13C) & 1) != 0) {
            sVar3 = func_002431F0(param_1, sVar3, 1);
        }
        if ((*(u32 *)(iVar4 + 0x13C) & 0x10000) != 0) {
            sVar3 = func_002431F0(param_1, sVar3, 0xFFFFFFFFFFFFFFFE);
        }
        if ((*(u32 *)(iVar4 + 0x13C) & 2) != 0) {
            sVar3 = func_002431F0(param_1, sVar3, 2);
        }
    }
    sVar1 = *PS2_LOADP(u16 *, (iVar4 + 0x210));
    if ((sVar3 == sVar1) &&
          ((((sVar1 == 4 || (sVar1 == 3)) || (sVar1 == 2)) || ((sVar1 == 1 || (sVar1 == 0)))))) {
        uVar2 = *(u32 *)(iVar4 + 0x13C);
        if ((uVar2 & 0x10000000) == 0) {
            if ((uVar2 & 0x20000000) == 0) {
                if ((uVar2 & 0x4000000) == 0) {
                    if ((uVar2 & 0x8000000) == 0) {
                        sVar3 = 0;
                    }
                    else {
                        sVar3 = 2;
                    }
                }
                else {
                    sVar3 = 1;
                }
            }
            else {
                sVar3 = 3;
            }
        }
        else {
            sVar3 = 4;
        }
    }
    return sVar3;
}

/* 0x00243DF0, 0x120 bytes. */
void func_00243DF0(u8 *param_1, u8 *param_2)
{
    int bVar1;

    *(u8 *)(param_1 + 0x183) = *(u8 *)(param_2 + 0x18);
    if ((*(u32 *)(param_2 + 0x2C) & 1) == 0) {
        bVar1 = *(u8 *)(param_1 + 0x19D);
        *(u8 *)(param_1 + 0x19D) = bVar1 & 0xBF;
        *(u8 *)(param_1 + 0x19D) = bVar1 & 0x3F | 0x80;
    }
    else {
        bVar1 = *(u8 *)(param_1 + 0x19D);
        *(u8 *)(param_1 + 0x19D) = bVar1 & 0xBF | 0x40;
        *(u8 *)(param_1 + 0x19D) = bVar1 & 0x3F | 0x40;
    }
    if ((*(u16 *)(param_2 + 0x1C) & 2) == 0) {
        if ((*(u32 *)(param_2 + 0x2C) & 0x20) == 0) {
            if ((*(u32 *)(param_2 + 0x2C) & 0x10) == 0) {
                *(u16 *)(param_1 + 0x15E) = 0xC3;
            }
            else {
                *(u16 *)(param_1 + 0x15E) = 0x104;
            }
        }
        else {
            *(u16 *)(param_1 + 0x15E) = 0x145;
        }
    }
    else if ((*(u32 *)(param_2 + 0x2C) & 0x20) == 0) {
        if ((*(u32 *)(param_2 + 0x2C) & 0x10) == 0) {
            *(u16 *)(param_1 + 0x15E) = 0x9C;
        }
        else {
            *(u16 *)(param_1 + 0x15E) = 0xEA;
        }
    }
    else {
        *(u16 *)(param_1 + 0x15E) = 0x138;
    }
}

/* 0x00245D60, 0x44 bytes, matching. */
void func_00245D60(void)
{
#ifdef SW2E_PC
    *(u32 *)(g_0075294C) = *(u32 *)(g_0075294C) ^ 1;
    func_001185B0((void *)PS2_PTR(*(u32 *)g_0075294C * 0x100 + 0x752950), 0x10);
#else
    extern u8 g_00751020_s[];
    extern u32 g_0075294C_s[];

    g_0075294C_s[0] ^= 1;
    func_001185B0(g_00751020_s + g_0075294C_s[0] * 0x100 + 0x1930, 0x10);
#endif
}

/* 0x00245F20, 0x68 bytes. */
int func_00245F20(int param_1, u8 *param_2)
{
#ifdef SW2E_PC
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    uVar1 = 1;
    uVar2 = (u32)(*(u16 *)(param_2 + 0x58) >> 3);
    uVar3 = 1 << (*(u16 *)(param_2 + 0x58) & 7) & 0xFF;
    if (((*(u8 *)PS2_PTR(uVar2 + param_1 * 0x40 + 0x752950) & uVar3) == 0) &&
          ((*(u8 *)PS2_PTR(uVar2 + param_1 * 0x40 + 0x752A50) & uVar3) == 0)) {
        uVar1 = 0;
    }
    return uVar1;
#else
    extern u8 g_00752950_s[], g_00752A50_s[];
    int r = 1;
    u32 v = *(u16 *)(param_2 + 0x58);
    u8 m = 1 << (v & 7);
    u32 k = v >> 3;

    if (((g_00752950_s + param_1 * 0x40)[k] & m) == 0 && ((g_00752A50_s + param_1 * 0x40)[k] & m) == 0)
        r = 0;
    return r;
#endif
}

/* 0x00247FA0, 0x178 bytes. */
void func_00247FA0(int param_1, int param_2, int param_3)
{
    u8 * iVar2;
    int iVar3;
    u8 * iVar4;
    int iVar5;
    int iVar6;
    int iVar7;
    u32 uVar1;

    iVar2 = g_00732508;
    iVar3 = 10;
    if ((*(u32 *)g_00669F60 & 2) != 0) {
        iVar3 = 5;
    }
    if (*(char *)g_0073255B != 1) {
        iVar7 = 0;
        if (iVar3 != 0) {
            do {
                if (*(char *)(g_00732550 + iVar7) == -1) break;
                iVar7 = iVar7 + 1;
            } while (iVar7 < iVar3);
        }
        if (iVar3 <= iVar7) {
            iVar5 = 0;
            iVar7 = 0;
            iVar6 = 0;
            if (iVar3 != 0) {
                iVar4 = iVar2;
                do {
                    if (iVar5 < *(int *)(iVar4 + 0xC)) {
                        iVar7 = iVar6;
                        iVar5 = *(int *)(iVar4 + 0xC);
                    }
                    iVar6 = iVar6 + 1;
                    iVar4 = iVar4 + 4;
                } while (iVar6 < iVar3);
            }
        }
        if (iVar7 < iVar3) {
            iVar3 = iVar7 * 4;
            *(u8 *)(g_00732550 + iVar7) = param_1;
            *(char *)(g_0073253C + iVar7) = (char)param_2;
            uVar1 = *(u32 *)g_00669F60;
            *(u32 *)(g_00732514 + iVar3) = 0;
            *(u8 *)(g_00732546 + iVar7) = param_3;
            if ((uVar1 & 2) != 0) {
                *(u32 *)(g_00732528 + iVar3) = *(u32 *)(g_00732514 + iVar3);
                *(u8 *)(g_00732541 + iVar7) = *(u8 *)(g_0073253C + iVar7);
                *(u8 *)(g_0073254B + iVar7) = *(u8 *)(g_00732546 + iVar7);
                *(u8 *)(g_00732555 + iVar7) = *(u8 *)(g_00732550 + iVar7);
            }
            if (param_2 == 0x1C) {
                iVar3 = 0;
                *(char *)(g_0073255B) = 1;
                do {
                    if ((*(char *)(g_0073253C + iVar3) != 28) && (*(int *)(iVar2 + 0xC) == 0)) {
                        *(u8 *)(g_00732550 + iVar3) = 0xFF;
                        *(u8 *)(g_0073253C + iVar3) = 0x1D;
                        *(u8 *)(g_00732546 + iVar3) = 6;
                    }
                    iVar3 = iVar3 + 1;
                    iVar2 = iVar2 + 4;
                } while (iVar3 < 10);
            }
        }
    }
}

/* 0x0024BF60, 0x108 bytes. */
void func_0024BF60(void)
{
    u8 * iVar1;
    int iVar2;

    iVar1 = g_00753190;
    iVar2 = 0;
    do {
        iVar2 = iVar2 + 8;
        *(u8 *)(iVar1 + 0x19F) = *(u8 *)(iVar1 + 0x19F) & 0xFE;
        *(u32 *)(iVar1 + 0x198) = 0;
        *(u8 *)(iVar1 + 0x19D) = 0x17;
        *(u8 *)(iVar1 + 0x33F) = *(u8 *)(iVar1 + 0x33F) & 0xFE;
        *(u32 *)(iVar1 + 0x338) = 0;
        *(u8 *)(iVar1 + 0x33D) = 0x17;
        *(u8 *)(iVar1 + 0x4DF) = *(u8 *)(iVar1 + 0x4DF) & 0xFE;
        *(u32 *)(iVar1 + 0x4D8) = 0;
        *(u8 *)(iVar1 + 0x4DD) = 0x17;
        *(u8 *)(iVar1 + 0x67F) = *(u8 *)(iVar1 + 0x67F) & 0xFE;
        *(u32 *)(iVar1 + 0x678) = 0;
        *(u8 *)(iVar1 + 0x67D) = 0x17;
        *(u8 *)(iVar1 + 0x81F) = *(u8 *)(iVar1 + 0x81F) & 0xFE;
        *(u32 *)(iVar1 + 0x818) = 0;
        *(u8 *)(iVar1 + 0x81D) = 0x17;
        *(u8 *)(iVar1 + 0x9BF) = *(u8 *)(iVar1 + 0x9BF) & 0xFE;
        *(u32 *)(iVar1 + 0x9B8) = 0;
        *(u8 *)(iVar1 + 0x9BD) = 0x17;
        *(u8 *)(iVar1 + 0xB5F) = *(u8 *)(iVar1 + 0xB5F) & 0xFE;
        *(u32 *)(iVar1 + 0xB58) = 0;
        *(u8 *)(iVar1 + 0xB5D) = 0x17;
        *(u8 *)(iVar1 + 0xCFF) = *(u8 *)(iVar1 + 0xCFF) & 0xFE;
        *(u32 *)(iVar1 + 0xCF8) = 0;
        *(u8 *)(iVar1 + 0xCFD) = 0x17;
        iVar1 = iVar1 + 0xD00;
    } while (iVar2 < 0x10);
    func_0024E440();
    g_0045D500 = 0;
}

/* 0x0025C160, 0x258 bytes. */
void func_0025C160(u8 *param_1, int param_2)
{
    float fVar2;
    int iVar1;

    iVar1 = func_001020C0();
    fVar2 = (float)(u32)(iVar1 % 0x19) / 25.0f;
    if ((*(u32 *)g_00669F60 & 0x1000000) == 0) {
        if (param_2 < 3) {
            if ((int)param_2 - 1U < 2) {
                *(unsigned long long *)(param_1 + 0x20) =
                          (long long)(int)(fVar2 * 32.0f + 62.0f) << 0x10 |
                          (long long)(int)(fVar2 * 36.0f + 92.0f) | (long long)(int)(fVar2 * 47.0f + 38.0f) << 8 |
                          0x3F80000080000000;
            }
            else {
                *(unsigned long long *)(param_1 + 0x20) = 0x3F800000803E265C;
            }
        }
        else {
            *(unsigned long long *)(param_1 + 0x20) =
                      (long long)(int)(fVar2 * 18.0f + 62.0f) << 0x10 |
                      (long long)(int)(fVar2 * 26.0f + 92.0f) | (long long)(int)(fVar2 * 73.0f + 38.0f) << 8 |
                      0x3F80000080000000;
        }
    }
    else {
        *(unsigned long long *)(param_1 + 0x20) = 0x3F800000803E265C;
    }
}

/* 0x00269740, 0x78 bytes. */
void func_00269740(int param_1)
{
    int iVar1;
    int iVar2;

    iVar2 = param_1 * 0x2C;
    if ((*(u32 *)g_00669F60 & 8) == 0) {
        *(u8 *)(g_0073260E + iVar2) = 2;
        iVar1 = *(int *)PS2_PTR((param_1 * 0x48 + 0x669DEC)) - *(int *)(g_00732608 + iVar2);
        *(int *)(g_007325FC + iVar2) = iVar1;
        *(int *)(g_00732604 + iVar2) = iVar1;
        *(u8 *)(g_0073260D + iVar2) = 0x19;
    }
}

/* 0x00269AF0, 0x300 bytes. */
void func_00269AF0(int param_1)
{
    int iVar1;
    int iVar3;
    int iVar4;
    int iVar5;
    u8 * iVar6;
    int iVar7;
    int iVar8;
    unsigned long long uVar2;

    iVar3 = (int)param_1 * 0x2C;
    iVar1 = 0;
    iVar6 = g_00732220;
    if (((*(u32 *)g_00669F60 & 2) != 0) && (param_1 != 0)) {
        iVar1 = 0xC0;
    }
    *(u32 *)(g_007325EC + iVar3) = 0;
    *(u32 *)(g_007325F4 + iVar3) = 1;
    *(u32 *)(g_007325F0 + iVar3) = 1;
    *(u8 *)(g_00732612 + iVar3) = 5;
    iVar5 = 0;
    iVar7 = (int)param_1 * 0x1380;
    iVar3 = (int)(((u32)((iVar1 + 0x9D) * 0x280) / 0x1E0) * 0x1C0) >> 9;
    do {
        iVar1 = *(int *)(iVar6 + 0x2E0) + iVar7;
        uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EFE);
        func_001057F0((u8 *)PS2_PTR(iVar1 + 0x1BB20), uVar2, 0);
        iVar4 = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BB40) = 0x3F80000080808080;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BB48) = 0xB880008;
        iVar8 = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BB58) = 0xE080308;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BB50) = (long long)(iVar3 * 8 + 0x7900) << 0x10 | 0xFFFE00008980;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BB60) = (long long)((iVar3 + 0x13) * 8 + 0x7900) << 0x10 | 0xFFFE00008AC0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BB50) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BB60) = 0;
        do {
            iVar1 = *(int *)(iVar6 + 0x2E0) + iVar7 + iVar8;
            uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF1);
            func_00105A30((u8 *)PS2_PTR(iVar1 + 0x1BB70), uVar2, 0);
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BBA0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BBB0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BBC0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BBD0) = 0;
            iVar1 = *(int *)(iVar6 + 0x2E0) + iVar7 + iVar8;
            uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF1);
            func_00105A30((u8 *)PS2_PTR(iVar1 + 0x1BDC0), uVar2, 0);
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BDF0) = 0;
            iVar4 = iVar4 + 1;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BE00) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BE10) = 0;
            iVar8 = iVar8 + 0x70;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BE20) = 0;
        } while (iVar4 < 5);
        iVar1 = *(int *)(iVar6 + 0x2E0) + iVar7;
        func_001050B0((u8 *)PS2_PTR(iVar1 + 0x1BFF0));
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1C000) = 0x8000000044;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1C008) = 0x43;
        iVar1 = *(int *)(iVar6 + 0x2E0) + iVar7;
        func_001050B0((u8 *)PS2_PTR(iVar1 + 0x1BDA0));
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BDB0) = 0x48;
        iVar5 = iVar5 + 1;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0x1BDB8) = 0x43;
        iVar6 = iVar6 + 4;
    } while (iVar5 < 2);
}

/* 0x00273770, 0x1D0 bytes. */
int func_00273770(u8 *param_1, int param_2, float *param_3)
{
    int bVar3;
    int iVar4;
    int iVar7;
    long long lVar6;
    long long lVar8;
    int sVar1;
    int sVar2;
    u32 uVar5;

    if (*(u8 *)(param_1 + 0x14E) < 2) {
        if (*(u8 *)PS2_PTR((*(short *)(param_1 + 0x178) * 0xC0 + 0x6A3AE2)) < 0x35) {
            lVar6 = func_002F6A60(*(u32 *)PS2_PTR(((u32)*(u8 *)(param_1 + 0x14E) * 0x48 + 0x669DE8)));
            if (lVar6 == 0x32) {
                iVar7 = *(short *)(param_1 + 0x178) * 0xC0;
                sVar1 = *(short *)(g_006A3AB0 + iVar7);
                iVar4 = (int)sVar1;
                if (sVar1 < 0) {
                    iVar4 = iVar4 + 3;
                }
                lVar6 = (long long)(iVar4 >> 2);
                if (lVar6 < 0x32) {
                    sVar2 = *(short *)(g_006A3AB2 + iVar7);
                }
                else {
                    lVar6 = 0x32;
                    sVar2 = *(short *)(g_006A3AB2 + iVar7);
                }
                lVar8 = (long long)sVar2;
                if (lVar8 < lVar6) {
                    *param_3 = (float)param_2 / 1.6f;
                }
                else {
                    iVar4 = (int)sVar1;
                    if (sVar1 < 0) {
                        iVar4 = iVar4 + 1;
                    }
                    if ((long long)(iVar4 >> 1) < 100) {
                        bVar3 = lVar8 < iVar4 >> 1;
                    }
                    else {
                        bVar3 = lVar8 < 100;
                    }
                    if (bVar3) {
                        *param_3 = (float)param_2 / 3.2f;
                    }
                    else {
                        *param_3 = (float)param_2 / 4.8f;
                    }
                }
                uVar5 = 1;
            }
            else {
                uVar5 = 0;
            }
        }
        else {
            uVar5 = 0;
        }
    }
    else {
        uVar5 = 0;
    }
    return uVar5;
}

/* 0x00278500, 0x1AC bytes. */
void func_00278500(void)
{
    if ((*(char *)(g_0076F3D4 + 0x1) != 0) && (*(char *)(g_0076F3D4 + 0x1) = *(char *)(g_0076F3D4 + 0x1) + -1, *(char *)(g_0076F3D4 + 0x1) == 0)) {
        if (*(u8 *)g_0076F3D4 == 1) {
            func_00278150(2);
        }
        else if (*(u8 *)g_0076F3D4 == 2) {
            func_00278150(3);
        }
        else if (*(u8 *)g_0076F3D4 == 3) {
            func_00278150(5);
        }
        else if (*(u8 *)g_0076F3D4 == 5) {
            *(u8 *)(g_0076F3D4 + 0x2) = 3;
            *(char *)(g_0076F3D4 + 0x1) = 0;
            *(u8 *)(g_0076F3D4) = *(char *)(g_0076F3D4 + 0x3) + 6;
            func_00278150(6);
        }
        else if ((*(u8 *)g_0076F3D4 < 6) || (10 < *(u8 *)g_0076F3D4)) {
            if (*(u8 *)g_0076F3D4 == 0xB) {
                func_00278150(0xC);
            }
            else if (*(u8 *)g_0076F3D4 == 0xC) {
                if (*(u32 *)(g_0076F3D4 + 0x8) == 0) {
                    func_00278150(0xD);
                }
                else {
                    func_00278150(0xF);
                }
            }
            else if (*(u8 *)g_0076F3D4 == 0xE) {
                func_00278150(0xF);
            }
            else if (*(u8 *)g_0076F3D4 == 0xF) {
                func_00278150(0x10);
            }
        }
    }
    if (*(float *)g_0076F634 <= 0.0f) {
        *(float *)(g_0076F634) = 407.6f;
    }
    else {
        *(float *)(g_0076F634) = *(float *)(g_0076F634) - 0.4f;
    }
}

/* 0x002788F0, 0xD0 bytes, matching. The title's background picture, once: the packed data (+0xC) is
 * unpacked, a picture (IPU, 0x24 bytes) set up for GS buffer 0x1D00 from the header (+8), and the
 * title's state cleared. */
void func_002788F0(void)
{
    u8 *s = g_0076F3A0;
    u8 *old, *pic;

    if (*(u32 *)s != 0)
        return;
    func_00102960(1);
    old = (u8 *)PS2_PTR(*(u32 *)(s + 0xC));
    *(u32 *)(s + 0xC) = PS2_ADDR(func_00279FB0((int *)old));
    func_00103000(0);
    func_00102EC0(old);
    func_00103000(1);
    pic = func_00102DB0(0x40, 0x24);
    *(u32 *)(s + 4) = PS2_ADDR(pic);
    func_00143DA0(pic, (u8 *)PS2_PTR(*(u32 *)(s + 8)), 0x1D00);
    *(u16 *)(s + 0x10) = 0;
    *(u32 *)s = 1;
    *(u16 *)(s + 0x12) = 0;
    *(u16 *)(s + 0x14) = 0;
    *(u16 *)(s + 0x16) = 0;
    *(u16 *)(s + 0x18) = 0;
    *(u16 *)(s + 0x1A) = 0;
    *(u16 *)(s + 0x1C) = 0;
    *(u16 *)(s + 0x1E) = 0;
    s[0x22] = 0;
    s[0x23] = 0;
    s[0x20] = 0;
    s[0x21] = 0;
    s[0x24] = 0;
    s[0x25] = 0;
    s[0x26] = 0;
    s[0x27] = 0;
}

/* 0x00278CF0, 0x2D0 bytes. Draws the title's background picture: every other frame (unless
 * stopped, +0x26) the next picture of its sequence (+0x27, the header's count at +0xC), placed by
 * the layout at +0x10 (func_001AE550: position, size, alpha) as a 640 x 480 sprite scaled to the
 * display, from GS buffer 0x1D00. */
void func_00278CF0(void)
{
    u8 *s = g_0076F3A0;
    u8 *pic = (u8 *)PS2_PTR(*(u32 *)(s + 4));
    u8 *hdr = (u8 *)PS2_PTR(*(u32 *)(pic + 8));
    short r[4];
    u8 alpha;
    u8 *p;
    int y0, y1, h;

    if (s[0x26] == 0 && (func_001020C0() & 1) == 0)
        s[0x27] = (u8)((s[0x27] + 1) % *(int *)(hdr + 0xC));
    func_00143CC0(pic, s[0x27]);
    func_001AE550(1.0f, s + 0x10, r, &alpha, 1);
    p = func_00105860(func_00106CD0(0x1D00, 0, 0, 0, *(u16 *)(hdr + 8), *(u16 *)(hdr + 10)), 0);
    y0 = r[1] * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    h = r[3] * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    y1 = h + y0;
    *(u64 *)(p + 0x30) = (u64)(long long)(r[0] * 0x10 + 0x7000)
                       | (u64)(long long)((y0 * 0x10 - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x8000) << 16
                       | 0xFFFE00000000ULL;
    *(u64 *)(p + 0x40) = (u64)(long long)((r[2] + r[0]) * 0x10 + 0x7000)
                       | (u64)(long long)((y1 * 0x10 - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x8000) << 16
                       | 0xFFFE00000000ULL;
    *(u64 *)(p + 0x20) = (u64)alpha << 24 | 0x3F80000000808080ULL;
    *(u64 *)(p + 0x28) = 0x80008;
    *(u64 *)(p + 0x38) = (u64)(long long)(int)(*(u16 *)(hdr + 8) << 4 | 8)
                       | (u64)(long long)(int)(*(u16 *)(hdr + 10) << 4 | 8) << 16;
    func_001059B0(p);
}

float vu0_sin(float a);                  /* stand-in for VU0 micro 0x00 */

/* 0x00279140, 0xFC bytes. "Press start": the glow (picture 2) pulsing once a second (50 frames)
 * around alpha 0x60, then the text (picture 1) at 0x80, at (x, y) w x h. */
void func_00279140(u16 x, u16 y, int unused, u16 w, u16 h, int p4)
{
    u16 r[4];
    float s;

    (void)unused;
    r[0] = x;
    r[1] = y;
    r[2] = w;
    r[3] = h;
    s = vu0_sin((float)(u32)(func_001020C0() % 0x32) * 6.2831855f / 50.0f - 3.1415927f);
    func_00278FC0(2, r, (int)(s * 32.0f) + 0x60, 0, p4);
    func_00278FC0(1, r, 0x80, 0, p4);
}

/* 0x002789C0, 0x54 bytes, matching. */
void func_002789C0(void)
{
#ifdef SW2E_PC
    if (*(u32 *)g_0076F3A0 != 0) {
        func_00143D60((void *)PS2_PTR(*(u32 *)(g_0076F3A0 + 0x4)));
        func_00102EC0((u8 *)PS2_PTR(*(u32 *)(g_0076F3A0 + 0x4)));
        *(u32 *)(g_0076F3A0 + 0x4) = 0;
        func_00102EC0((u8 *)PS2_PTR(*(u32 *)(g_0076F3A0 + 0xC)));
        *(u32 *)(g_0076F3A0 + 0xC) = 0;
        *(u32 *)(g_0076F3A0) = 0;
    }
#else
    extern struct { u32 w[10]; } g_0076F3A0_s[];
    u8 *s = (u8 *)g_0076F3A0_s;

    if (g_0076F3A0_s[0].w[0] != 0) {
        func_00143D60(*(void **)(s + 0x4));
        func_00102EC0(*(u8 **)(s + 0x4));
        *(u32 *)(s + 0x4) = 0;
        func_00102EC0(*(u8 **)(s + 0xC));
        *(u32 *)(s + 0xC) = 0;
        *(u32 *)s = 0;
    }
#endif
}

/* 0x0027A040, 0x34 bytes, matching. */
void func_0027A040(void)
{
#ifdef SW2E_PC
    if (*(u32 *)(g_0076F7B0 + 0x4) < 1) {
        *(u32 *)(g_0076F7B0 + 0x4) = 0;
        *(u32 *)(g_0076F7B0) = 0;
    }
    else {
        *(u32 *)(g_0076F7B0 + 0x4) = *(u32 *)(g_0076F7B0 + 0x4) + -1;
    }
#else
    extern struct { int w[0xB]; } g_0076F790_s[];
    u8 *m = (u8 *)g_0076F790_s;

    if (g_0076F790_s[0].w[9] > 0) {
        *(int *)(m + 0x24) = *(int *)(m + 0x24) - 1;
    } else {
        *(int *)(m + 0x24) = 0;
        *(int *)(m + 0x20) = 0;
    }
#endif
}

/* 0x0029CB20, 0x6C bytes, matching. */
void func_0029CB20(int param_1, int param_2, u8 *param_3)
{
    u8 *q = param_3 + 0xC;

    func_0029C8B0(param_3);
    if (q[0x28] > 0)
        func_0029C9E0(param_1, ((u32 *)(q + 4))[q[1]], 0, param_3[0x59]);
}

/* 0x002A5C40, 0xC0 bytes. */
int func_002A5C40(int param_1)
{
    int iVar2;
    u32 uVar1;
    u32 uVar3;

    if ((int)(*(u32 *)g_0077BEF0) < 0x107) {
        uVar3 = 0xF3;
        uVar1 = *(u32 *)g_0077BEF0;
        do {
            iVar2 = uVar1 * 0x70;
            if (*(int *)(g_00773440 + iVar2) == 0) {
                *(u32 *)(g_00773440 + iVar2) = param_1;
                *(u32 *)(g_00773444 + iVar2) = 0;
                break;
            }
            uVar1 = uVar1 + 1;
            if (0x106 < uVar1) {
                uVar1 = 0xF3;
            }
            uVar3 = uVar3 + 1;
        } while (uVar3 < 0x107);
        if (uVar3 < 0x107) {
            *(u32 *)(g_0077BEF0) = *(u32 *)(g_0077BEF0) + 1;
        }
        else {
            uVar1 = 0x107;
        }
    }
    else {
        uVar1 = 0x107;
    }
    return uVar1;
}

#pragma push
#pragma opt_propagation off
/* 0x002A6470, 0x44 bytes, matching. Resets the four 0x20-byte records at 0x0077BE80 (0x107, 0xFF, 0). */
void func_002A6470(void)
{
    u8 *p = g_0077BE70;

    *(u32 *)(p + 0x18) = 0;
    *(u32 *)(p + 0x10) = 0x107;
    *(u32 *)(p + 0x14) = 0xFF;
    *(u32 *)(p + 0x30) = 0x107;
    *(u32 *)(p + 0x34) = 0xFF;
    *(u32 *)(p + 0x38) = 0;
    *(u32 *)(p + 0x50) = 0x107;
    *(u32 *)(p + 0x70) = 0x107;
    *(u32 *)(p + 0x54) = 0xFF;
    *(u32 *)(p + 0x74) = 0xFF;
    *(u32 *)(p + 0x58) = 0;
    *(u32 *)(p + 0x78) = 0;
}
#pragma pop

/* 0x002A6550, 0x218 bytes. */
int func_002A6550(int param_1, int param_2, int param_3)
{
    int bVar6;
    int iVar1;
    int iVar4;
    int iVar5;
    unsigned long long * puVar7;
    unsigned long long uVar2;
    unsigned long long uVar3;
    unsigned long long uVar8;

    iVar4 = (int)param_2 >> 8;
    if (((iVar4 == 8) || (iVar4 == 3)) || (iVar4 == 5)) {
        bVar6 = true;
    }
    else if ((param_2 == 0x23C) || (param_2 == 0xB)) {
        bVar6 = true;
    }
    else {
        bVar6 = false;
    }
    if (bVar6) {
        uVar2 = func_002A64C0(param_2);
        func_0023AD10(uVar2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    uVar3 = param_2 & 0xFF;
    if ((param_1 == 0) || (param_1 == 0)) {
        bVar6 = true;
    }
    else {
        bVar6 = false;
    }
    iVar1 = (int)uVar3;
    if (iVar4 == 2) {
        uVar8 = 1L << (param_2 & 0x3F);
        iVar5 = (iVar1 >> 6) * 8;
        puVar7 = (unsigned long long *)PS2_PTR((iVar5 + 0x74B7F8));
        uVar3 = *puVar7;
        if (((uVar8 & uVar3) != 0) || ((*(unsigned long long *)(g_0074B808 + iVar5) & uVar8) != 0)) {
            bVar6 = false;
            goto LAB_002a66a4;
        }
        *puVar7 = uVar3 | uVar8;
    }
    else {
        if (iVar4 != 1) {
            bVar6 = true;
            goto LAB_002a66a4;
        }
        if ((!bVar6) && ((*(unsigned long long *)g_0074B818 & 1L << uVar3) != 0)) {
            bVar6 = false;
            goto LAB_002a66a4;
        }
        *(unsigned long long *)(g_0074B818) = *(unsigned long long *)(g_0074B818) | 1L << uVar3;
    }
    bVar6 = true;
LAB_002a66a4:
    if (bVar6) {
        if (param_3 != 0) {
            if (iVar4 == 7) {
                param_2 = (unsigned long long)(*(u32 *)(g_0074B818 + 0x18) * 0x100 + iVar1);
            }
            else if (iVar4 == 6) {
                param_2 = (unsigned long long)(*(u32 *)(g_0074B818 + 0x14) * 0x100 + iVar1);
            }
            else if (iVar4 == 5) {
                param_2 = (unsigned long long)(*(u32 *)(g_0074B818 + 0x10) * 0x100 + iVar1);
            }
            else if (iVar4 == 4) {
                param_2 = (unsigned long long)(*(u32 *)(g_0074B818 + 0xC) * 0x100 + iVar1);
            }
            else {
                param_2 = (unsigned long long)(iVar4 * 0x100 + iVar1);
            }
        }
        if ((int)param_2 >> 8 < 0xCB) {
            uVar2 = func_002A59F0(param_1, (int)param_2);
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

/* 0x002A7F20, 0x110 bytes. */
int func_002A7F20(int param_1, u8 *param_2)
{
    int iVar1;
    u32 * puVar2;
    u32 uVar3;
    u32 uVar4;
    u32 uVar5;
    u32 uVar6;

    uVar3 = 0x30;
    if (g_0045D578 < 0x30) {
        iVar1 = g_0045D578 * 0x110;
        puVar2 = (u32 *)PS2_PTR((iVar1 + 0x77CFA0));
        *(u32 *)(g_0077CFA4 + iVar1) = 1;
        if (param_1 < 0x10) {
            if (param_1 == 0) {
                param_1 = 1;
            }
            *(u8 *)(g_0077CFA9 + iVar1) = param_1;
        }
        else {
            *(u8 *)(g_0077CFA9 + iVar1) = 0x10;
        }
        uVar6 = 0;
        *(u8 *)(g_0077CFA8 + iVar1) = 0;
        *(u8 *)(g_0077CFAA + iVar1) = 0;
        g_0045D574 = g_0045D574 + -1;
        if (*(char *)(g_0077CFA9 + iVar1) != 0) {
            do {
                uVar3 = *(u32 *)(param_2 + 0x34);
                uVar4 = *(u32 *)(param_2 + 0x38);
                uVar5 = *(u32 *)(param_2 + 0x3C);
                puVar2[uVar6 * 4 + 4] = *(u32 *)(param_2 + 0x30);
                puVar2[uVar6 * 4 + 5] = uVar3;
                puVar2[uVar6 * 4 + 6] = uVar4;
                puVar2[uVar6 * 4 + 7] = uVar5;
                uVar6 = uVar6 + 1;
            } while (uVar6 < *(u8 *)(g_0077CFA9 + iVar1));
        }
        uVar3 = *puVar2;
        if (g_0045D578 < 0x30) {
            iVar1 = g_0045D578 * 0x110 + 0x77CFA0;
            do {
                if (*(int *)((u8 *)PS2_PTR(iVar1) + 4) == 0) {
                    return uVar3;
                }
                g_0045D578 = g_0045D578 + 1;
                iVar1 = iVar1 + 0x110;
            } while (g_0045D578 < 0x30);
        }
    }
    return uVar3;
}

/* 0x002CCDB0, 0xA8 bytes. */
void func_002CCDB0(int param_1, u8 *param_2)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    param_1 = param_1 * 0x10;
    iVar1 = *(int *)((g_004420E0 + 0x4) + param_1);
    iVar2 = *(int *)(g_004420E0 + param_1);
    iVar3 = *(int *)((g_004420E0 + 0x8) + param_1);
    iVar4 = *(int *)((g_004420E0 + 0xC) + param_1);
    *(long long *)(param_2 + 0x28) = (long long)(int)(iVar2 << 4 | 8) | (long long)(int)(iVar1 << 4 | 8) << 0x10;
    *(long long *)(param_2 + 0x38) =
              (long long)(int)((iVar3 + iVar2) * 0x10 | 8) | (long long)(int)((iVar4 + iVar1) * 0x10 | 8) << 0x10;
}

/* 0x002CDD40, 0x44 bytes, matching. */
void func_002CDD40(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    func_001ABE40((u8 *)PS2_PTR(param_1), (u8)param_7, param_2, param_3, 0, param_4, param_5, 0x80, param_6, 0);
}

/* 0x002CE0C0, 0x44 bytes, matching. */
void func_002CE0C0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    func_001ABE40((u8 *)PS2_PTR(param_1), param_7, param_2, param_3, 0, param_4, param_5, 0x80, param_6, 0);
}

/* 0x002CE110, 0x48 bytes, matching. */
void func_002CE110(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    func_001ABE40((u8 *)PS2_PTR(param_1), (param_7 & 0xFF) + 0x2D, param_2, param_3, 0, param_4, param_5, 0x80, param_6, 0);
}

/* 0x002D6930, 0x54 bytes, matching. */
void func_002D6930(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
    func_001ABE40((u8 *)PS2_PTR(*(u32 *)g_00799A6C), param_1, param_2, param_3, param_4, param_5, param_6, (u8)param_8, param_7, 0);
}

/* 0x002D6BF0, 0x34 bytes, matching. */
void func_002D6BF0(void)
{
    func_0017E110(*(u8 *)g_00669DB2);
    *(u8 *)(g_005BC3A0) = *(u8 *)(g_005BC3A0) & 0xEF;
}

/* 0x002D6FE0, 0x9C bytes, matching. */
int func_002D6FE0(int param_1)
{
#ifdef SW2E_PC
    int k = func_0032F2A0(func_002F27D0(*(u32 *)PS2_PTR((param_1 * 0x48 + 0x669DE8))));
#else
    extern u8 g_00669D60_s[];
    int k = func_0032F2A0(func_002F27D0(*(u32 *)(g_00669D60_s + param_1 * 0x48 + 0x88)));
#endif
    int v;

    if (k < 0x1A)
        return k;
    switch (k) {
    default:
        v = 0x1A;
        break;
    case 0x26:
        v = 0x1A;
        break;
    case 0x2A:
        v = 0x1B;
        break;
    case 0x20:
    case 0x21:
        v = 0x1C;
        break;
    }
    return v;
}

/* 0x002D75C0, 0x70 bytes. */
void func_002D75C0(u8 *param_1)
{
    u8 * iVar1;
    u8 * iVar5;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;

    iVar5 = param_1;
    if (((*(u32 *)(iVar5 + 0xBC) & 0x100000) == 0) && *(u16 *)(iVar5 + 0x78) <= 0) {
        iVar1 = (u8 *)PS2_PTR(*(int *)(iVar5 + 0x14));
        *(u32 *)(iVar1 + 0x13C) = 0;
        *(Q16F *)(iVar1 + 0x1D0) = *(Q16F *)PS2_PTR(0x700000C0);
        func_00204D00(param_1, 1);
        *(u16 *)(iVar5 + 0x78) = 0x96;
        func_00204D20(param_1);
    }
}

/* 0x002D9310, 0xE8 bytes, matching. */
void func_002D9310(u8 *param_1)
{
    const char *a = (const char *)PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[75] : ((u32 *)g_0043C120)[29]);
    const char *b = (const char *)PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[67] : ((u32 *)g_0043C120)[21]);
    const char *c = (const char *)PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[73] : ((u32 *)g_0043C120)[27]);

    func_001204B0(PS2_PTR(*(u32 *)(param_1 + 0x24)), a, b, 0x2A6, c);
#ifdef SW2E_PC
    func_001206B0(PS2_PTR(*(u32 *)(param_1 + 0x24)), PS2_PTR(0x4427C0));
#else
    {
        extern char g_004427C0[];
        func_001206B0(PS2_PTR(*(u32 *)(param_1 + 0x24)), g_004427C0);
    }
#endif
    func_001206B0(PS2_PTR(*(u32 *)(param_1 + 0x24)),
                  PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[74] : ((u32 *)g_0043C120)[28]));
    func_002D82C0(PS2_ADDR(param_1), 1);
    *(u32 *)(param_1 + 0x14) = 0x16;
    *(u32 *)(param_1 + 0x18) = 0x3B9;
    *(u32 *)(param_1 + 0x48) = 1;
    *(u32 *)(param_1 + 0x70) = 4;
    *(u32 *)(param_1 + 0x4C) = 1;
}

/* 0x002D9400, 0xE8 bytes, matching. */
void func_002D9400(u8 *param_1)
{
    const char *a = (const char *)PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[75] : ((u32 *)g_0043C120)[29]);
    const char *b = (const char *)PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[66] : ((u32 *)g_0043C120)[20]);
    const char *c = (const char *)PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[73] : ((u32 *)g_0043C120)[27]);

    func_001204B0(PS2_PTR(*(u32 *)(param_1 + 0x24)), a, b, 0x2A6, c);
#ifdef SW2E_PC
    func_001206B0(PS2_PTR(*(u32 *)(param_1 + 0x24)), PS2_PTR(0x4427C0));
#else
    {
        extern char g_004427C0[];
        func_001206B0(PS2_PTR(*(u32 *)(param_1 + 0x24)), g_004427C0);
    }
#endif
    func_001206B0(PS2_PTR(*(u32 *)(param_1 + 0x24)),
                  PS2_PTR(g_0045D5EC != 0 ? ((u32 *)g_0043C120)[74] : ((u32 *)g_0043C120)[28]));
    func_002D82C0(PS2_ADDR(param_1), 1);
    *(u32 *)(param_1 + 0x14) = 0x16;
    *(u32 *)(param_1 + 0x18) = 0x3B9;
    *(u32 *)(param_1 + 0x48) = 1;
    *(u32 *)(param_1 + 0x70) = 4;
    *(u32 *)(param_1 + 0x4C) = 1;
}

/* 0x002D9EE0, 0x1B0 bytes. */
void func_002D9EE0(u8 *param_1)
{
    u8 auStack_80[128];
    int iVar1;
    u8 * iVar4;
    u8 * puVar2;
    u8 * puVar3;
    unsigned long long uVar5;

    uVar5 = 10;
    iVar4 = param_1;
    iVar1 = *(int *)(iVar4 + 0x10);
    if (iVar1 == 9) {
        uVar5 = 2;
    }
    else if (iVar1 == 7) {
        func_0022DD80(*(u32 *)(iVar4 + 0xC), 0x97000);
        uVar5 = 4;
    }
    else if (iVar1 == 5) {
        func_0022DDC0(0, 0);
        uVar5 = 3;
    }
    else if (iVar1 == 4) {
        func_002D8730(param_1, 2, PS2_ADDR(auStack_80));
        func_0022DE00(1, (const char *)auStack_80);
        if (g_0045D5EC == 0) {
            puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C188));
            puVar3 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C168));
        }
        else {
            puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C240));
            puVar3 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C220));
        }
        func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)), PS2_PTR(0x4426B8), puVar3, puVar2);
        func_002D82C0(PS2_ADDR(param_1), 0);
        uVar5 = 1;
        *(u8 *)(g_006934B9) = 1;
    }
    else if (iVar1 == 1) {
        func_002D8730(param_1, 0, PS2_ADDR(auStack_80));
        func_0022DE50(auStack_80);
        uVar5 = 8;
    }
    else if (iVar1 == 0) {
        if (*(int *)(iVar4 + 0x2C) != 2) {
            if (g_0045D5EC == 0) {
                puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C120));
            }
            else {
                puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C1D8));
            }
            func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)), PS2_PTR(0x4426B0), puVar2);
            func_002D82C0(PS2_ADDR(param_1), 0);
            *(u8 *)(g_006934B9) = 1;
        }
        uVar5 = 0;
    }
    func_0022DD70(uVar5);
    func_0022DD50();
}

/* 0x002DB9A0, 0x50 bytes, matching. */
void func_002DB9A0(void)
{
    if (g_0045D5F0 == 7) {
        switch (g_0045D5F4) {
        case 1:
        case 2:
            func_003BFD80();
            break;
        }
    }
}

/* 0x0032C940, 0x90 bytes. */
void func_0032C940(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int iVar1;

    if (param_4 == 0) {
        if (param_5 == 0) {
            iVar1 = param_3 * 4 + g_0045D6EC;
            if (*(int *)((u8 *)PS2_PTR(iVar1) + 0x4EC8) != 3) {
                *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x4EC8) = 2;
            }
        }
        else {
            *(u32 *)PS2_PTR((param_3 * 4 + g_0045D6EC + 0x4EC8)) = 3;
        }
    }
    else {
        iVar1 = param_3 * 4 + g_0045D6EC;
        if (*(int *)((u8 *)PS2_PTR(iVar1) + 0x4ED0) == param_2) {
            return;
        }
        if (param_5 == 0) {
            *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x4EC8) = 0;
        }
        else {
            *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x4EC8) = 1;
        }
        *(int *)((u8 *)PS2_PTR(iVar1) + 0x4ED0) = param_2;
    }
    iVar1 = param_3 * 4 + g_0045D6EC;
    *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x4EC0) = 0;
    *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x4ED8) = param_1;
}

/* 0x003701E0, 0x1C0 bytes. */
void func_003701E0(int param_1, int param_2, int param_3, int param_4)
{
    u32 auStack_10[4];
    u8 * iVar2;
    int iVar3;
    int iVar4;
    int uVar1;

    auStack_10[0] = *(u32 *)g_004160E0;
    auStack_10[1] = *(u32 *)(g_004160E0 + 0x4);
    iVar4 = param_1 * 0x68;
    auStack_10[2] = *(u32 *)(g_004160E0 + 0x8);
    auStack_10[3] = *(u32 *)(g_004160E0 + 0xC);
    if (param_3 != 0) {
        iVar3 = iVar4 / 0x68;
        iVar2 = func_00338410(iVar3);
        *(char *)(iVar2 + 0x27) = (char)param_2;
        iVar2 = func_00338410(iVar3);
        *(char *)(iVar2 + 0x29) = (char)param_4;
        uVar1 = *(u8 *)(auStack_10 + (u32)param_2);
        iVar3 = PS2_ADDR(func_00338410(iVar3));
        *(u8 *)((u8 *)PS2_PTR(iVar3) + 0x28) = uVar1;
        if (param_2 == 3) {
            iVar3 = PS2_ADDR(func_00338410((param_4 * 0x68) / 0x68));
            *(char *)((u8 *)PS2_PTR(iVar3) + 0x2A) = (char)param_1;
        }
    }
    func_0036FD30(*(u8 *)PS2_PTR((*(int *)(g_006A1D58 + iVar4) + 0x79)), 0);
    iVar3 = PS2_ADDR(func_00338410(iVar4 / 0x68));
    *(u8 *)((u8 *)PS2_PTR(iVar3) + 0x2B) = *(u8 *)((u8 *)PS2_PTR(iVar3) + 0x2B) | (u8)(1 << ((u32)param_2 & 0x1F));
    iVar4 = PS2_ADDR(func_00338410(iVar4 / 0x68));
    *(u8 *)((u8 *)PS2_PTR(iVar4) + 0x2B) = *(u8 *)((u8 *)PS2_PTR(iVar4) + 0x2B) & 0x7F;
}
/* MISSING ['0x4160e0', '0x4160e4', '0x4160e8', '0x4160ec'] */

/* 0x00373050, 0x4EC bytes. */
void func_00373050(void)
{
    int aiStack_70[28];
    int aiStack_e0[28];
    int bVar1;
    int bVar2;
    int iVar10;
    int iVar11;
    int iVar4;
    long long lVar5;
    long long lVar7;
    long long lVar8;
    int * piVar9;
    u32 uVar3;
    unsigned long long uVar6;

    uVar3 = *(u32 *)(g_007B98A4 + 0x8);
    iVar10 = 0;
    lVar5 = func_00327D50();
    if ((uVar3 & 1) != 0) {
        uVar6 = func_002FB2D0(lVar5);
        func_0030B640(uVar6);
    }
    if ((uVar3 & 2) != 0) {
        if (*(u32 *)g_007B98A4 == 1) {
            lVar7 = 1;
        }
        else if (*(u32 *)g_007B98A4 == 2) {
            lVar7 = 2;
        }
        else {
            lVar7 = -1;
            if (*(u32 *)g_007B98A4 == 3) {
                lVar7 = 3;
            }
        }
        if (-1 < lVar7) {
            func_003239F0((u8 *)(aiStack_70), (int)lVar7);   /* the mode: 1 defend, 2 help, 3 joint */
        }
    }
    iVar11 = 0;
    lVar7 = func_0030AB90();
    if (0 < lVar7) {
        piVar9 = aiStack_e0;
        do {
            bVar2 = false;
            lVar7 = func_0030AFF0(iVar11);
            if (*(u32 *)g_007B98A4 == 0x18) {
                bVar2 = true;
            }
            else if (*(u32 *)g_007B98A4 == 0x19) {
                uVar6 = func_00327D50();
                lVar7 = func_002FC0C0(uVar6, lVar7);
                if (lVar7 != 0x19) {
                    bVar2 = true;
                }
            }
            else if (*(u32 *)g_007B98A4 == 9) {
                lVar7 = func_002FB100(lVar7);
                if (lVar7 != 0) {
                    bVar2 = true;
                }
            }
            else if (*(u32 *)g_007B98A4 == 0x11) {
                lVar7 = func_0030AFF0(iVar11);
                lVar8 = func_00327D50();
                if (lVar7 == lVar8) {
                    lVar7 = func_0030AD80(iVar11);
                    lVar8 = func_0030AE80(iVar11);
                    if (lVar7 < lVar8) {
                        bVar2 = true;
                    }
                }
            }
            else if (*(u32 *)g_007B98A4 == 0xF) {
                uVar6 = func_00327D50();
                lVar7 = func_0030C890(iVar11, uVar6);
                if (lVar7 != 0) {
                    bVar2 = true;
                }
            }
            else if (*(u32 *)g_007B98A4 == 0x15) {
                bVar1 = false;
                if (-1 < lVar7) {
                    lVar8 = func_0030AB90();
                    bVar1 = lVar7 < lVar8;
                }
                if ((bVar1) && (lVar7 != lVar5)) {
                    lVar8 = func_002FB1A0(lVar7);
                    lVar7 = func_002FB220(lVar7);
                    if ((lVar7 == 0) && ((lVar8 == 0x19 || (lVar8 == lVar5)))) {
                        bVar2 = true;
                    }
                }
            }
            else if ((((*(u32 *)g_007B98A4 == 0xD) || (*(u32 *)g_007B98A4 == 0x17)) || (*(u32 *)g_007B98A4 == 0x16)) ||
                            (*(u32 *)g_007B98A4 == 0x14)) {
                bVar1 = false;
                if (-1 < lVar7) {
                    lVar8 = func_0030AB90();
                    bVar1 = lVar7 < lVar8;
                }
                if ((bVar1) && (lVar7 != lVar5)) {
                    if ((uVar3 & 4) == 0) {
                        if ((uVar3 & 8) == 0) {
                            bVar2 = true;
                        }
                        else {
                            lVar7 = func_0030B2F0(iVar11);
                            if (lVar7 != 0) {
                                bVar2 = true;
                            }
                        }
                    }
                    else {
                        lVar7 = func_002FAFA0(lVar5, lVar7);
                        if (lVar7 != 0) {
                            bVar2 = true;
                        }
                    }
                }
            }
            else if (*(u32 *)g_007B98A4 == 0x13) {
                bVar1 = false;
                if (-1 < lVar7) {
                    lVar8 = func_0030AB90();
                    bVar1 = lVar7 < lVar8;
                }
                if (((bVar1) && (lVar7 != lVar5)) && (lVar7 = func_002FB120(lVar7), lVar7 == 0)) {
                    bVar2 = true;
                }
            }
            else if (*(u32 *)g_007B98A4 == 10) {
                if (lVar7 == lVar5) {
                    bVar2 = true;
                }
            }
            else if (((*(u32 *)g_007B98A4 == 3) || (*(u32 *)g_007B98A4 == 2)) || (*(u32 *)g_007B98A4 == 1)) {
                if (aiStack_70[iVar11] != 0) {
                    bVar2 = true;
                }
            }
            else if (*(u32 *)g_007B98A4 == 0) {
                lVar8 = func_0030B2F0(iVar11);
                if (((lVar8 != 0) || ((lVar8 = func_002FA790(lVar5), lVar8 != 0 && (lVar7 != lVar5)))) &&
                      (lVar7 = func_002FAFA0(lVar5, lVar7), lVar7 == 0)) {
                    bVar2 = true;
                }
            }
            else if (((uVar3 & 0x80000000) != 0) || (lVar7 = func_0030B2F0(iVar11), lVar7 != 0)) {
                bVar2 = true;
            }
            iVar4 = func_0030AB90();
            if (iVar4 <= iVar11) {
                bVar2 = false;
            }
            if (bVar2) {
                *piVar9 = iVar11;
                piVar9 = piVar9 + 1;
                *(u32 *)PS2_PTR((iVar11 * 4 + 0x7B98B8)) = 1;
                iVar10 = iVar10 + 1;
            }
            iVar11 = iVar11 + 1;
            iVar4 = func_0030AB90();
        } while (iVar11 < iVar4);
    }
    if (*(u32 *)g_007B98A4 != 6) {
        func_003A97C0(aiStack_e0, iVar10, uVar3 & 2);
    }
    func_0030B330();
}

/* 0x003890D0, 0x78 bytes, matching. */
int func_003890D0(u8 *param_1)
{
    u32 zb_20[5];

    switch (*(int *)(param_1 + 0x690)) {
    case 0:
        zb_20[4] = 0x80;
        func_003DB220(0, zb_20);
        func_003DB460(0, 5);
        break;
    case 1:
        break;
    case 2:
        func_003DB480(0, 5);
        break;
    }
    return 0;
}

/* 0x00389770, 0x74 bytes, matching. */
int func_00389770(u8 *param_1)
{
    int zb_20[5];

    switch (*(int *)(param_1 + 0x690)) {
    case 0:
        zb_20[0] = 0x80;
        zb_20[1] = 0x40;
        func_003DB220(5, zb_20);
        func_003DB460(5, 2);
        break;
    case 1:
        func_003DB480(5, 2);
        break;
    }
    return 0;
}

/* 0x003898F0, 0x6C bytes, matching. */
int func_003898F0(u8 *param_1)
{
    u32 zb_20[5];

    switch (*(int *)(param_1 + 0x690)) {
    case 0:
        zb_20[4] = 0x80;
        func_003DB220(8, zb_20);
        func_003DB460(8, 5);
        break;
    case 1:
        func_003DB480(8, 5);
        break;
    }
    return 0;
}

/* 0x00393D30, 0x3D0 bytes. */
int func_00393D30(void)
{
    long long lVar3;
    u32 * puVar1;
    u32 uVar2;
    int uVar4;

    puVar1 = (u32 *)func_00391250();
    if ((long long)(*(char *)g_007BA81D) << 0x3F < 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar4 = 0;
        }
        else {
            uVar4 = *(u16 *)g_0050074C;
        }
        if ((uVar4 & 0x1000) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar4 = 0;
            }
            else {
                uVar4 = *(u16 *)g_0050074C;
            }
            if ((uVar4 & 0x4000) == 0) {
                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                    uVar4 = 0;
                }
                else {
                    uVar4 = *(u16 *)(g_0050074C + 0x2);
                }
                if ((uVar4 & 0x1000) == 0) {
                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                        uVar4 = 0;
                    }
                    else {
                        uVar4 = *(u16 *)(g_0050074C + 0x2);
                    }
                    if ((uVar4 & 0x4000) == 0) {
                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                            uVar4 = 0;
                        }
                        else {
                            uVar4 = *(u16 *)g_0050074C;
                        }
                        if ((uVar4 & 0x40) == 0) {
                            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                uVar4 = 0;
                            }
                            else {
                                uVar4 = *(u16 *)g_0050074C;
                            }
                            if ((uVar4 & 0x10) != 0) {
                                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                                lVar3 = func_003E9630();
                                if (lVar3 == 0) {
                                    func_003E9750(0);
                                }
                                else {
                                    func_003E97D0(3);
                                }
                                func_003E9700(0);
                                if (puVar1[0xD] == 0) {
                                    func_003914C0();
                                    puVar1[1] = 0;
                                }
                                else {
                                    func_00397660();
                                    puVar1[1] = 0;
                                }
                                func_00391E60();
                                func_00391CC0();
                            }
                        }
                        else {
                            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                            puVar1[1] = 0;
                            if (*puVar1 == 0) {
                                puVar1[1] = 2;
                            }
                            else {
                                puVar1[1] = 4;
                                func_00391C30();
                                func_00391F50();
                            }
                            func_00391CC0();
                        }
                    }
                    else if (*puVar1 == 0) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        *puVar1 = 1;
                    }
                }
                else if (*puVar1 == 1) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *puVar1 = 0;
                }
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                uVar2 = *puVar1 + 1 & 1;
                if (((int)(*puVar1 + 1) < 0) && (uVar2 != 0)) {
                    uVar2 = uVar2 - 2;
                }
                *puVar1 = uVar2;
            }
        }
        else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            uVar2 = *puVar1 + 1 & 1;
            if (((int)(*puVar1 + 1) < 0) && (uVar2 != 0)) {
                uVar2 = uVar2 - 2;
            }
            *puVar1 = uVar2;
        }
    }
    return 0;
}

/* 0x00394100, 0x63C bytes. */
int func_00394100(void)
{
    u8 * iVar1;
    int iVar2;
    long long lVar7;
    int sVar4;
    int sVar5;
    int sVar6;
    int uVar3;

    iVar1 = func_00391250();
    sVar5 = *(short *)(iVar1 + 0x144);
    if ((long long)(*(char *)g_007BA7DD) << 0x3F < 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar3 = 0;
        }
        else {
            uVar3 = *(u16 *)g_0050074C;
        }
        if ((uVar3 & 0x1000) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = *(u16 *)g_0050074C;
            }
            if ((uVar3 & 0x4000) == 0) {
                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                    uVar3 = 0;
                }
                else {
                    uVar3 = *(u16 *)(g_0050074C + 0x2);
                }
                if ((uVar3 & 0x1000) == 0) {
                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                        uVar3 = 0;
                    }
                    else {
                        uVar3 = *(u16 *)(g_0050074C + 0x2);
                    }
                    if ((uVar3 & 0x4000) == 0) {
                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                            uVar3 = 0;
                        }
                        else {
                            uVar3 = *(u16 *)(g_0050074C + 0x2);
                        }
                        if ((uVar3 & 0x8000) == 0) {
                            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                uVar3 = 0;
                            }
                            else {
                                uVar3 = *(u16 *)(g_0050074C + 0x2);
                            }
                            if ((uVar3 & 0x2000) == 0) {
                                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                    uVar3 = 0;
                                }
                                else {
                                    uVar3 = *(u16 *)g_0050074C;
                                }
                                if ((uVar3 & 0x40) == 0) {
                                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                        uVar3 = 0;
                                    }
                                    else {
                                        uVar3 = *(u16 *)g_0050074C;
                                    }
                                    if ((uVar3 & 0x10) != 0) {
                                        func_0023AA40();
                                        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        *(u32 *)(iVar1 + 4) = 1;
                                        func_00391EB0();
                                        func_00391CC0();
                                    }
                                }
                                else {
                                    func_003E74B0();
                                }
                            }
                            else {
                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                iVar2 = *(int *)(iVar1 + 0xC) + 1;
                                *(int *)(iVar1 + 0xC) = iVar2;
                                if (5 < iVar2) {
                                    *(u32 *)(iVar1 + 0xC) = 0;
                                }
                                *(u16 *)(iVar1 + 0x14C) = 0;
                                *(u16 *)(iVar1 + 0x14E) = 0;
                                func_00391A10();
                            }
                        }
                        else {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            iVar2 = *(int *)(iVar1 + 0xC) + -1;
                            *(int *)(iVar1 + 0xC) = iVar2;
                            if (iVar2 < 0) {
                                *(u32 *)(iVar1 + 0xC) = 5;
                            }
                            *(u16 *)(iVar1 + 0x14C) = 0;
                            *(u16 *)(iVar1 + 0x14E) = 0;
                            func_00391A10();
                        }
                    }
                    else if ((int)*(short *)(iVar1 + 0x14E) + (int)*(short *)(iVar1 + 0x14C) < sVar5 + -1) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        sVar6 = *(short *)(iVar1 + 0x14C) + 1;
                        *(short *)(iVar1 + 0x14C) = sVar6;
                        if ((8 < (long long)sVar6) || ((long long)sVar5 <= (long long)sVar6)) {
                            if ((long long)((int)*(short *)(iVar1 + 0x14E) + (int)sVar6) < (long long)sVar5) {
                                *(short *)(iVar1 + 0x14C) = *(short *)(iVar1 + 0x14C) + -1;
                                *(short *)(iVar1 + 0x14E) = *(short *)(iVar1 + 0x14E) + 1;
                            }
                            else {
                                *(u16 *)(iVar1 + 0x14C) = 0;
                                *(u16 *)(iVar1 + 0x14E) = 0;
                            }
                        }
                    }
                }
                else if (0 < (int)*(short *)(iVar1 + 0x14C) + (int)*(short *)(iVar1 + 0x14E)) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    sVar6 = *(short *)(iVar1 + 0x14C);
                    sVar4 = sVar6 + -1;
                    *(short *)(iVar1 + 0x14C) = sVar4;
                    if (sVar4 < 0) {
                        if (*(short *)(iVar1 + 0x14E) < 1) {
                            if ((int)sVar5 / 9 < 1) {
                                *(short *)(iVar1 + 0x14C) = sVar5 % 9 + -1;
                                *(u16 *)(iVar1 + 0x14E) = 0;
                            }
                            else {
                                *(u16 *)(iVar1 + 0x14C) = 8;
                                *(short *)(iVar1 + 0x14E) = sVar5 + -9;
                            }
                        }
                        else {
                            *(short *)(iVar1 + 0x14C) = sVar6;
                            *(short *)(iVar1 + 0x14E) = *(short *)(iVar1 + 0x14E) + -1;
                        }
                    }
                }
            }
            else {
                lVar7 = (long long)sVar5;
                if (1 < lVar7) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
                sVar5 = *(short *)(iVar1 + 0x14C) + 1;
                *(short *)(iVar1 + 0x14C) = sVar5;
                if ((8 < (long long)sVar5) || (lVar7 <= sVar5)) {
                    if ((int)*(short *)(iVar1 + 0x14E) + (int)sVar5 < lVar7) {
                        *(short *)(iVar1 + 0x14C) = *(short *)(iVar1 + 0x14C) + -1;
                        *(short *)(iVar1 + 0x14E) = *(short *)(iVar1 + 0x14E) + 1;
                    }
                    else {
                        *(u16 *)(iVar1 + 0x14C) = 0;
                        *(u16 *)(iVar1 + 0x14E) = 0;
                    }
                }
            }
        }
        else {
            if (1 < sVar5) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            sVar6 = *(short *)(iVar1 + 0x14C);
            sVar4 = sVar6 + -1;
            *(short *)(iVar1 + 0x14C) = sVar4;
            if (sVar4 < 0) {
                if (*(short *)(iVar1 + 0x14E) < 1) {
                    if ((int)sVar5 / 9 < 1) {
                        *(short *)(iVar1 + 0x14C) = sVar5 % 9 + -1;
                        *(u16 *)(iVar1 + 0x14E) = 0;
                    }
                    else {
                        *(u16 *)(iVar1 + 0x14C) = 8;
                        *(short *)(iVar1 + 0x14E) = sVar5 + -9;
                    }
                }
                else {
                    *(short *)(iVar1 + 0x14C) = sVar6;
                    *(short *)(iVar1 + 0x14E) = *(short *)(iVar1 + 0x14E) + -1;
                }
            }
        }
    }
    return 0;
}

/* 0x003967D0, 0x98C bytes. */
void func_003967D0(int param_1)
{
    int bVar1;
    u8 * iVar2;
    long long lVar3;
    u32 * puVar6;
    int uVar4;
    u32 uVar5;

    iVar2 = func_002EE540();
    if (*(char *)(iVar2 + 0x12) == 0) {
        bVar1 = false;
    }
    else if (*(char *)(iVar2 + 0x13) == *(char *)(iVar2 + 0x12)) {
        bVar1 = false;
    }
    else {
        bVar1 = true;
    }
    if (bVar1) {
        return;
    }
    puVar6 = (u32 *)PS2_PTR(param_1);
    if (puVar6[7] == 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar4 = 0;
        }
        else {
            uVar4 = *(u16 *)g_0050074C;
        }
        if ((uVar4 & 0x8000) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar4 = 0;
            }
            else {
                uVar4 = *(u16 *)g_0050074C;
            }
            if ((uVar4 & 0x2000) == 0) {
                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                    uVar4 = 0;
                }
                else {
                    uVar4 = *(u16 *)g_0050074C;
                }
                if ((uVar4 & 0x1000) == 0) {
                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                        uVar4 = 0;
                    }
                    else {
                        uVar4 = *(u16 *)g_0050074C;
                    }
                    if ((uVar4 & 0x4000) == 0) {
                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                            uVar4 = 0;
                        }
                        else {
                            uVar4 = *(u16 *)(g_0050074C + 0x2);
                        }
                        if ((uVar4 & 0x8000) == 0) {
                            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                uVar4 = 0;
                            }
                            else {
                                uVar4 = *(u16 *)(g_0050074C + 0x2);
                            }
                            if ((uVar4 & 0x2000) == 0) {
                                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                    uVar4 = 0;
                                }
                                else {
                                    uVar4 = *(u16 *)(g_0050074C + 0x2);
                                }
                                if ((uVar4 & 0x1000) == 0) {
                                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                        uVar4 = 0;
                                    }
                                    else {
                                        uVar4 = *(u16 *)(g_0050074C + 0x2);
                                    }
                                    if ((uVar4 & 0x4000) == 0) {
                                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                            uVar4 = 0;
                                        }
                                        else {
                                            uVar4 = *(u16 *)(g_0050074C + 0x2);
                                        }
                                        if ((uVar4 & 4) == 0) {
                                            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                                uVar4 = 0;
                                            }
                                            else {
                                                uVar4 = *(u16 *)(g_0050074C + 0x2);
                                            }
                                            if ((uVar4 & 8) == 0) {
                                                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                                    uVar4 = 0;
                                                }
                                                else {
                                                    uVar4 = *(u16 *)g_0050074C;
                                                }
                                                if ((uVar4 & 0x40) == 0) {
                                                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                                        uVar4 = 0;
                                                    }
                                                    else {
                                                        uVar4 = *(u16 *)g_0050074C;
                                                    }
                                                    if ((uVar4 & 0x10) != 0) {
                                                        puVar6[0xD] = 4;
                                                        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                    }
                                                }
                                                else if ((*puVar6 & 0x10) == 0) {
                                                    func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                }
                                                else {
                                                    lVar3 = func_003A17A0(puVar6[10] + puVar6[0xB] * 5 + puVar6[9] * 0x32);
                                                    if (lVar3 == 0) {
                                                        func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                    }
                                                    else {
                                                        puVar6[7] = 1;
                                                        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                                                    }
                                                }
                                            }
                                            else {
                                                uVar5 = puVar6[9];
                                                puVar6[9] = uVar5 + 1;
                                                if (3 < (int)(uVar5 + 1)) {
                                                    puVar6[9] = 0;
                                                }
                                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                            }
                                        }
                                        else {
                                            uVar5 = puVar6[9];
                                            puVar6[9] = uVar5 - 1;
                                            if ((int)(uVar5 - 1) < 0) {
                                                puVar6[9] = 3;
                                            }
                                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        }
                                    }
                                    else if ((int)puVar6[0xB] < 9) {
                                        puVar6[0xB] = puVar6[0xB] + 1;
                                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                    }
                                }
                                else if (0 < (int)puVar6[0xB]) {
                                    puVar6[0xB] = puVar6[0xB] - 1;
                                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                }
                            }
                            else if ((int)puVar6[10] < 4) {
                                puVar6[10] = puVar6[10] + 1;
                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            }
                        }
                        else if (0 < (int)puVar6[10]) {
                            puVar6[10] = puVar6[10] - 1;
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        }
                    }
                    else {
                        uVar5 = puVar6[0xB];
                        puVar6[0xB] = uVar5 + 1;
                        if (9 < (int)(uVar5 + 1)) {
                            puVar6[0xB] = 0;
                        }
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    }
                }
                else {
                    uVar5 = puVar6[0xB];
                    puVar6[0xB] = uVar5 - 1;
                    if ((int)(uVar5 - 1) < 0) {
                        puVar6[0xB] = 9;
                    }
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            }
            else {
                uVar5 = puVar6[10];
                puVar6[10] = uVar5 + 1;
                if (4 < (int)(uVar5 + 1)) {
                    puVar6[10] = 0;
                }
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
        else {
            uVar5 = puVar6[10];
            puVar6[10] = uVar5 - 1;
            if ((int)(uVar5 - 1) < 0) {
                puVar6[10] = 4;
            }
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    }
    else {
        func_003A1830(puVar6[10] + puVar6[0xB] * 5 + puVar6[9] * 0x32, 0);
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar4 = 0;
        }
        else {
            uVar4 = *(u16 *)(g_0050074C + 0x2);
        }
        if ((uVar4 & 0x8000) != 0) {
            func_00396680((u8 *)PS2_PTR(param_1));
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            uVar5 = puVar6[0xB];
            goto LAB_003970d4;
        }
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar4 = 0;
        }
        else {
            uVar4 = *(u16 *)(g_0050074C + 0x2);
        }
        if ((uVar4 & 0x2000) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar4 = 0;
            }
            else {
                uVar4 = *(u16 *)g_0050074C;
            }
            if ((uVar4 & 0x40) == 0) {
                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                    uVar4 = 0;
                }
                else {
                    uVar4 = *(u16 *)g_0050074C;
                }
                if ((uVar4 & 0x10) != 0) {
                    puVar6[7] = 0;
                    func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            }
            else {
                puVar6[7] = 0;
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
        else {
            func_00396530((u8 *)PS2_PTR(param_1));
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    }
    uVar5 = puVar6[0xB];
LAB_003970d4:
    puVar6[0xC] = puVar6[10] + uVar5 * 5 + puVar6[9] * 0x32;
    if ((puVar6[7] != 0) && ((int)puVar6[8] < 100)) {
        puVar6[8] = puVar6[8] + 5;
    }
    if ((puVar6[7] == 0) && (0x32 < (int)puVar6[8])) {
        puVar6[8] = puVar6[8] - 5;
    }
}

/* 0x00399EE0, 0x19C bytes. */
void func_00399EE0(void)
{
    int iVar1;
    long long lVar2;

    if (*(u32 *)(g_007BA8B8 + 0x4) - 6U < 3) {
        iVar1 = 0x10F;
    }
    else if (*(u32 *)g_007BAA60 == 0) {
        if (*(u32 *)(g_007BA8B8 + 0xC) == -1) {
            lVar2 = func_0039A5B0();
            if ((lVar2 == 0) || (lVar2 = func_0039A630(), lVar2 < 0)) {
                lVar2 = func_0039A570();
                if ((lVar2 == 0) || (lVar2 = func_0039A630(), lVar2 < 0)) {
                    if (*(u32 *)g_007BA8B8 == 0x14) {
                        iVar1 = 0x134;
                    }
                    else {
                        iVar1 = 0x1BB;
                    }
                }
                else {
                    iVar1 = 0x1BC;
                }
            }
            else {
                iVar1 = 0x1BD;
            }
        }
        else {
            lVar2 = func_0039A630();
            if (lVar2 < 0) {
                iVar1 = 0x146;
            }
            else {
                iVar1 = 0x19D;
            }
        }
    }
    else if (*(u32 *)(g_007BA8B8 + 0xC) == -1) {
        lVar2 = func_0039A5B0();
        if ((lVar2 == 0) || (lVar2 = func_0039A630(), lVar2 < 0)) {
            lVar2 = func_0039A570();
            if ((lVar2 == 0) || (lVar2 = func_0039A630(), lVar2 < 0)) {
                if (*(u32 *)g_007BA8B8 == 0x14) {
                    iVar1 = 0x116;
                }
                else {
                    iVar1 = 0x146;
                }
            }
            else {
                iVar1 = 0x19D;
            }
        }
        else {
            iVar1 = 0x19E;
        }
    }
    else {
        iVar1 = 0x146;
    }
    func_001A7DC0((char *)(((u8 *)PS2_PTR(((ps2ptr *)g_0043C120)[iVar1]))), 0x80, 1);
}

/* 0x0039D770, 0x6C bytes, matching. */
void func_0039D770(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar1) + 0x6AC) + 4));
    switch (iVar1) {
    case 0:
        func_0039D5C0();
        break;
    case 1:
        func_0039D740();
        func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C55C))), 0x80, 1);
        break;
    }
}

/* 0x0039D820, 0x6C bytes, matching. */
void func_0039D820(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar1) + 0x6AC) + 4));
    switch (iVar1) {
    case 0:
        func_0039D5C0();
        break;
    case 1:
        func_0039D7E0();
        func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C55C))), 0x80, 1);
        break;
    }
}

/* 0x0039EB40, 0x33C bytes. */
void func_0039EB40(int param_1)
{
    int iVar1;
    int iVar4;
    int iVar5;
    u32 * puVar6;
    unsigned long long uVar2;
    unsigned long long uVar3;

    iVar5 = (int)param_1 + 400;
    iVar1 = func_0039E7C0(param_1);
    func_002F3440(iVar5, 0);
    func_002F3CF0(iVar5, 0);
    func_002F5930(iVar5, 0);
    func_002F56A0(iVar5, 0);
    uVar2 = func_0039E7A0(param_1);
    func_002F5A10(iVar5, uVar2);
    uVar2 = func_0039E700(param_1);
    func_002F69F0(iVar5, uVar2);
    iVar1 = iVar1 * 0x20;
    func_002F3960(iVar5, *(short *)(g_00418E10 + iVar1));
    func_002F4BB0(iVar5, *(short *)((g_00418E10 + 0x2) + iVar1));
    func_002F4D40(iVar5, *(short *)((g_00418E10 + 0x4) + iVar1));
    func_002F4ED0(iVar5, *(short *)((g_00418E10 + 0x6) + iVar1));
    func_002F5060(iVar5, *(short *)((g_00418E10 + 0x8) + iVar1));
    func_002F51F0(iVar5, *(short *)((g_00418E10 + 0xA) + iVar1));
    func_002F5380(iVar5, *(short *)((g_00418E10 + 0xC) + iVar1));
    func_002F5510(iVar5, *(short *)((g_00418E10 + 0xE) + iVar1));
    func_002F5DA0(iVar5, *(short *)((g_00418E10 + 0x10) + iVar1));
    func_002F5EF0(iVar5, *(short *)((g_00418E10 + 0x12) + iVar1));
    func_002F6040(iVar5, *(short *)((g_00418E10 + 0x14) + iVar1));
    func_002F6190(iVar5, *(short *)((g_00418E10 + 0x16) + iVar1));
    func_002F62E0(iVar5, *(short *)((g_00418E10 + 0x18) + iVar1));
    func_002F6430(iVar5, *(short *)((g_00418E10 + 0x1A) + iVar1));
    func_002F6580(iVar5, *(short *)((g_00418E10 + 0x1C) + iVar1));
    func_002F66D0(iVar5, *(short *)((g_00418E10 + 0x1E) + iVar1));
    iVar1 = func_0039E720(param_1);
    iVar4 = 0;
    puVar6 = (u32 *)(g_00418FD0 + iVar1 * 0x20);
    do {
        func_002F6C90(iVar5, iVar4, *puVar6);
        func_002F6D80(iVar5, iVar4, puVar6[1]);
        iVar4 = iVar4 + 1;
        puVar6 = puVar6 + 2;
    } while (iVar4 < 4);
    iVar4 = 0;
    puVar6 = (u32 *)(g_00419D10 + iVar1 * 0x50);
    do {
        func_002F6E70(iVar5, iVar4, *puVar6);
        func_002F6F60(iVar5, iVar4, puVar6[1]);
        iVar4 = iVar4 + 1;
        puVar6 = puVar6 + 2;
    } while (iVar4 < 10);
    iVar1 = func_0039E780(param_1);
    func_002F6AD0(iVar5, iVar1 + 0x28);
    iVar1 = func_0039E780(param_1);
    func_002F6BB0(iVar5, *(u32 *)(g_0041BE30 + iVar1 * 4));
    iVar1 = 0;
    do {
        uVar2 = func_002F6C20(iVar5, iVar1);
        uVar3 = func_002F6D10(iVar5, iVar1);
        func_002F4820(iVar5, uVar2, uVar3);
        iVar1 = iVar1 + 1;
    } while (iVar1 < 4);
}

/* 0x003A37D0, 0x90 bytes, matching. */
void func_003A37D0(int param_1, int param_2)
{
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    uVar1 = func_003A0380(param_1, param_2);
    uVar2 = (int)*(u32 *)g_00669F9C > 0 ? *(u32 *)g_00669F9C : 0;
    uVar3 = uVar2 > *(u32 *)(g_00669F9C + 0x4) ? *(u32 *)(g_00669F9C + 0x4) : uVar2;
    if (uVar1 == 0xFFFFFFFF || uVar3 < uVar1)
        func_003A0320(param_1, param_2, uVar3);
}

/* 0x003A6060, 0x8C bytes. */
void func_003A6060(int *param_1, int *param_2, int param_3)
{
#ifdef SW2E_PC
    int iVar1;
    int iVar2;

    if ((*(int *)(g_007BAD30 + 0x18) < 0) || (5 < *(int *)(g_007BAD30 + 0x18))) {
        iVar2 = 6;
        iVar1 = 0x18;
    }
    else {
        iVar1 = *(u32 *)(g_007BAD30 + 0x18) << 2;
        iVar2 = *(u32 *)(g_007BAD30 + 0x18);
    }
    iVar1 = (iVar1 + iVar2) * 0x28;
    iVar2 = *(int *)PS2_PTR((param_3 * 8 + iVar1 + 0x45A0E4));
    *param_1 = (*(u32 *)(g_007BAD30)) + *(int *)PS2_PTR((param_3 * 8 + iVar1 + 0x45A0E0));
    *param_2 = (*(u32 *)(g_007BAD30 + 0x4)) + iVar2;
#else
    extern int g_007BAD30_s[];
    extern u8 g_0045A0E0_s[], g_0045A0E4_s[];
    int k = g_007BAD30_s[6];
    int a, b;

    k = k < 0 || k >= 6 ? 6 : k;
    a = *(int *)(g_0045A0E0_s + k * 25 * 8 + param_3 * 8);
    b = *(int *)(g_0045A0E4_s + k * 25 * 8 + param_3 * 8);
    *param_1 = g_007BAD30_s[0] + a;
    *param_2 = g_007BAD30_s[1] + b;
#endif
}

/* 0x003A62E0, 0x9C bytes. */
int func_003A62E0(int param_1, int *param_2, int *param_3)
{
#ifdef SW2E_PC
    int iVar1;
    int iVar3;
    u32 uVar2;

    uVar2 = 1;
    if ((*(int *)(g_007BAD30 + 0x18) < 0) || (iVar3 = *(u32 *)(g_007BAD30 + 0x18), 5 < *(int *)(g_007BAD30 + 0x18))) {
        iVar3 = 6;
    }
    iVar1 = *(int *)PS2_PTR((param_1 * 8 + iVar3 * 0x38 + 0x45A6A0));
    iVar3 = *(int *)PS2_PTR((param_1 * 8 + iVar3 * 0x38 + 0x45A6A4));
    *param_2 = (*(u32 *)(g_007BAD30)) + iVar1;
    *param_3 = (*(u32 *)(g_007BAD30 + 0x4)) + iVar3;
    if ((iVar1 == -1) && (iVar3 == -1)) {
        uVar2 = 0;
    }
    return uVar2;
#else
    extern int g_007BAD30_s[];
    extern u8 g_0045A6A0_s[], g_0045A6A4_s[];
    int r = 1;
    int k = g_007BAD30_s[6];
    int a, b;

    k = k < 0 || k >= 6 ? 6 : k;
    a = *(int *)(g_0045A6A0_s + k * 0x38 + param_1 * 8);
    b = *(int *)(g_0045A6A4_s + k * 0x38 + param_1 * 8);
    *param_2 = g_007BAD30_s[0] + a;
    *param_3 = g_007BAD30_s[1] + b;
    if (a == -1 && b == -1)
        r = 0;
    return r;
#endif
}

/* 0x003A8130, 0x110 bytes. */
void func_003A8130(int *param_1, int *param_2, int *param_3)
{
    int iVar1;
    int iVar2;

    iVar2 = *(u32 *)(g_0045B4F0 + 0x8);
    iVar1 = *(u32 *)(g_0045B4F0 + 0x4);
    if (*(u32 *)g_007BAD58 < 0x20) {
        *param_1 = *param_1 + ((*(u32 *)(g_007BAD58)) * ((*(u32 *)(g_0045B4F0)) - *param_1) >> 5);
        *param_2 = *param_2 + ((*(u32 *)(g_007BAD58)) * (iVar1 - *param_2) >> 5);
        *param_3 = *param_3 + ((*(u32 *)(g_007BAD58)) * (iVar2 - *param_3) >> 5);
    }
    else {
        *param_1 = *param_1 + ((0x40 - (*(u32 *)(g_007BAD58))) * ((*(u32 *)(g_0045B4F0)) - *param_1) >> 5);
        *param_2 = *param_2 + ((0x40 - (*(u32 *)(g_007BAD58))) * (iVar1 - *param_2) >> 5);
        *param_3 = *param_3 + ((0x40 - (*(u32 *)(g_007BAD58))) * (iVar2 - *param_3) >> 5);
    }
}

/* 0x003AAF80, 0x25C bytes. */
int func_003AAF80(int param_1, int param_2, int param_3)
{
    u8 * iVar1;
    int iVar4;
    int iVar5;
    int iVar7;
    int iVar8;
    int iVar9;
    long long lVar3;
    u8 * pbVar6;
    unsigned long long uVar2;

    iVar1 = func_0021A630();
    iVar8 = 7;
    iVar9 = (int)param_2;
    iVar7 = iVar9 * 7;
    if (param_1 == 0) {
        uVar2 = func_002F4080(*(u32 *)(param_3 * 4 + iVar1 + 0x1674));
        lVar3 = func_002FB3B0(uVar2);
        iVar5 = iVar7 + 7;
        if (iVar7 < iVar5) {
            pbVar6 = g_0041C020 + iVar7;
            do {
                if (((unsigned long long)*pbVar6 != 0) && (lVar3 <= (long long)(unsigned long long)*pbVar6)) {
                    iVar8 = iVar7 + iVar9 * -7;
                    break;
                }
                iVar7 = iVar7 + 1;
                pbVar6 = pbVar6 + 1;
            } while (iVar7 < iVar5);
        }
    }
    else if (param_1 == 1) {
        iVar5 = func_002F41E0(*(u32 *)(param_3 * 4 + iVar1 + 0x1674));
        iVar4 = iVar7 + 7;
        if (iVar7 < iVar4) {
            pbVar6 = (g_0041C020 + 0x30) + iVar7;
            do {
                if ((*pbVar6 != 0) && (iVar5 + 1 <= (int)(u32)*pbVar6)) {
                    iVar8 = iVar7 + iVar9 * -7;
                    break;
                }
                iVar7 = iVar7 + 1;
                pbVar6 = pbVar6 + 1;
            } while (iVar7 < iVar4);
        }
    }
    if (*(int *)(iVar1 + 0x1664) == 0) {
        if (iVar8 + -1 < 7) {
            iVar8 = iVar8 + -1;
            if (iVar8 < 1) {
                iVar8 = 0;
            }
        }
        else {
            iVar8 = 6;
        }
    }
    if (((param_1 == 1) && (lVar3 = func_00362B60(3), lVar3 != 0)) && (*(int *)(iVar1 + 0x1664) != 0))
    {
        if (param_2 == 4) {
            if (iVar8 + 1 < 7) {
                iVar8 = iVar8 + 1;
                if (iVar8 < 1) {
                    iVar8 = 0;
                }
            }
            else {
                iVar8 = 6;
            }
            return iVar8;
        }
        if (iVar8 + 1 < 6) {
            iVar8 = iVar8 + 1;
            if (iVar8 < 1) {
                iVar8 = 0;
            }
        }
        else {
            iVar8 = 5;
        }
    }
    return iVar8;
}

/* 0x003AEB80, 0xE0 bytes, matching. */
int func_003AEB80(void)
{
    int box[5];
    int r;
#ifdef SW2E_PC
#define AEB80_N (*(int *)(g_007BAE7C))
#define AEB80_MAX (*(int *)(g_007BAE7C + 0x4))
#else
    extern int g_007BAE7C_s[];
#define AEB80_N (g_007BAE7C_s[0])
#define AEB80_MAX (g_007BAE7C_s[1])
#endif

    r = func_00375B90();
    if (r == 4) {
        func_003DB480(0xD, 2);
    } else if (r == 1) {
        AEB80_N = AEB80_N + 1;
        if (AEB80_N < AEB80_MAX) {
            func_003AE8E0(0);
        } else {
            AEB80_N = 0;
            func_00388200(5, 0);
            func_003AE8E0(2);
            box[0] = 0x10;
            box[1] = 0xD6;
            box[2] = 0xA2;
            box[3] = 0x20;
            box[4] = 0x80;
            func_003DC090(9, box);
            func_003DC0E0(9, 1, 2);
        }
    }
    return 2;
#undef AEB80_N
#undef AEB80_MAX
}

/* 0x003AF960, 0x8C bytes, matching. */
void func_003AF960(void)
{
    int uVar1 = (u16)(((g_0050074C[0x18] & 1) ? (g_0050074C[0x19] & 1) == 1 : 0) ? *(u16 *)g_0050074C : 0);

    if ((uVar1 & 0x10) != 0) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_003AE8E0(2);
    }
}

/* 0x003BFDF0, 0x26C bytes. */
int func_003BFDF0(void)
{
    int uVar1;
    int uVar2;

    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar1 = 0;
    }
    else {
        uVar1 = *(u16 *)g_0050074C;
    }
    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
        uVar2 = 0;
    }
    else {
        uVar2 = *(u16 *)(g_0050074C + 0x2);
    }
    if ((uVar1 & 0x40) == 0) {
        if ((uVar1 & 0x10) != 0) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 0;
        }
    }
    else {
        if (*(u32 *)(g_007BEAD4 + 0x4) == 0) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 1;
        }
        if (*(int *)PS2_PTR((*(u32 *)g_007BEAD4 * 0x44 + 0x7BEADC)) != 0) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 1;
        }
        func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    if ((uVar2 & 0x4000) == 0) {
        if ((uVar2 & 0x1000) != 0) {
            if (*(u32 *)g_007BEAD4 < 1) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(u32 *)(g_007BEAD4) = 2;
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(u32 *)(g_007BEAD4) = *(u32 *)(g_007BEAD4) + -1;
            }
        }
    }
    else if (*(u32 *)g_007BEAD4 < 2) {
        *(u32 *)(g_007BEAD4) = *(u32 *)(g_007BEAD4) + 1;
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    else {
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(u32 *)(g_007BEAD4) = 0;
    }
    return 2;
}

/* 0x003E4F40, 0x628 bytes. */
int func_003E4F40(void)
{
    long long lVar5;
    u32 * puVar3;
    int sVar1;
    int sVar6;
    int uVar2;
    u32 uVar4;

    puVar3 = (u32 *)func_003E46F0();
    sVar1 = *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + *puVar3 * 2 + 8));
    lVar5 = func_003E46B0();
    if (lVar5 != 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar2 = 0;
        }
        else {
            uVar2 = *(u16 *)(g_0050074C + 0x2);
        }
        if ((uVar2 & 0x8000) != 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            uVar4 = *puVar3 + 1 & 1;
            if (((int)(*puVar3 + 1) < 0) && (uVar4 != 0)) {
                uVar4 = uVar4 - 2;
            }
            *puVar3 = uVar4;
            *(u16 *)(puVar3 + 3) = 0;
            *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = 0;
        }
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar2 = 0;
        }
        else {
            uVar2 = *(u16 *)(g_0050074C + 0x2);
        }
        if ((uVar2 & 0x2000) != 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            uVar4 = *puVar3 + 1 & 1;
            if (((int)(*puVar3 + 1) < 0) && (uVar4 != 0)) {
                uVar4 = uVar4 - 2;
            }
            *puVar3 = uVar4;
            *(u16 *)(puVar3 + 3) = 0;
            *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = 0;
        }
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar2 = 0;
        }
        else {
            uVar2 = *(u16 *)g_0050074C;
        }
        if ((uVar2 & 0x1000) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar2 = 0;
            }
            else {
                uVar2 = *(u16 *)g_0050074C;
            }
            if ((uVar2 & 0x4000) == 0) {
                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                    uVar2 = 0;
                }
                else {
                    uVar2 = *(u16 *)(g_0050074C + 0x2);
                }
                if ((uVar2 & 0x1000) == 0) {
                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                        uVar2 = 0;
                    }
                    else {
                        uVar2 = *(u16 *)(g_0050074C + 0x2);
                    }
                    if ((uVar2 & 0x4000) == 0) {
                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                            uVar2 = 0;
                        }
                        else {
                            uVar2 = *(u16 *)g_0050074C;
                        }
                        if ((uVar2 & 0x40) == 0) {
                            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                uVar2 = 0;
                            }
                            else {
                                uVar2 = *(u16 *)g_0050074C;
                            }
                            if ((uVar2 & 0x10) != 0) {
                                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                                puVar3[4] = 4;
                            }
                        }
                        else {
                            func_003E4BE0();
                            func_0017E010(0x1C);
                        }
                    }
                    else if ((int)*(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) + (int)(short)puVar3[3] < sVar1 + -1) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        sVar6 = (short)puVar3[3] + 1;
                        *(short *)(puVar3 + 3) = sVar6;
                        if ((5 < (long long)sVar6) || ((long long)sVar1 <= (long long)sVar6)) {
                            if ((long long)((int)*(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) + (int)sVar6) < (long long)sVar1) {
                                *(short *)(puVar3 + 3) = (short)puVar3[3] + -1;
                                *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) + 1;
                            }
                            else {
                                *(u16 *)(puVar3 + 3) = 0;
                                *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = 0;
                            }
                        }
                    }
                }
                else if (0 < (int)(short)puVar3[3] + (int)*(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE))) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    uVar4 = puVar3[3];
                    sVar6 = (short)uVar4 + -1;
                    *(short *)(puVar3 + 3) = sVar6;
                    if (sVar6 < 0) {
                        if (*(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) < 1) {
                            if ((int)sVar1 / 6 < 1) {
                                *(short *)(puVar3 + 3) = sVar1 % 6 + -1;
                                *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = 0;
                            }
                            else {
                                *(u16 *)(puVar3 + 3) = 5;
                                *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = sVar1 + -6;
                            }
                        }
                        else {
                            *(short *)(puVar3 + 3) = (short)uVar4;
                            *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) + -1;
                        }
                    }
                }
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                sVar6 = (short)puVar3[3] + 1;
                *(short *)(puVar3 + 3) = sVar6;
                if ((5 < sVar6) || (sVar1 <= sVar6)) {
                    if ((long long)((int)*(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) + (int)sVar6) < (long long)sVar1) {
                        *(short *)(puVar3 + 3) = (short)puVar3[3] + -1;
                        *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) + 1;
                    }
                    else {
                        *(u16 *)(puVar3 + 3) = 0;
                        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = 0;
                    }
                }
            }
        }
        else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            uVar4 = puVar3[3];
            sVar6 = (short)uVar4 + -1;
            *(short *)(puVar3 + 3) = sVar6;
            if (sVar6 < 0) {
                if (*(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) < 1) {
                    if ((int)sVar1 / 6 < 1) {
                        *(short *)(puVar3 + 3) = sVar1 % 6 + -1;
                        *(u16 *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = 0;
                    }
                    else {
                        *(u16 *)(puVar3 + 3) = 5;
                        *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = sVar1 + -6;
                    }
                }
                else {
                    *(short *)(puVar3 + 3) = (short)uVar4;
                    *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) = *(short *)PS2_PTR(((int)PS2_ADDR(puVar3) + 0xE)) + -1;
                }
            }
        }
    }
    return 0;
}

/* 0x003F0A00, 0x2DC bytes. */
int func_003F0A00(u8 *param_1)
{
    int zb_50[4];
    int zb_30[12];                       /* the 0x24-byte record at sp+0xA0 (name at +0x13) */
    int bVar1;
    int iVar10;
    u8 * iVar11;
    int iVar6;
    u8 * iVar8;
    int iVar9;
    long long lVar4;
    u32 * puVar7;
    u32 uStack_40;
    int uVar2;
    unsigned long long uVar3;
    u32 uVar5;

    iVar10 = 0;
    *(u32 *)(param_1 + 0x140) = 0;
    iVar8 = param_1;
    iVar11 = param_1;
    do {
        *(u32 *)(iVar8 + 0x120) = 0;
        func_00118850(iVar11, 0x24);
        if (iVar10 < 4) {
            uVar3 = PS2_ADDR(func_0019FBC0(iVar10));
            func_00118AC0(((void *)((u8 *)zb_30 + 0)), (u8 *)PS2_PTR(uVar3), 0x24);
            if ((*(char *)((u8 *)zb_30 + 4)) != 4) {
                iVar9 = *(int *)(param_1 + 0x140);
                *(int *)(param_1 + 0x140) = iVar9 + 1;
                func_00118AC0((u32 *)(param_1 + iVar9 * 0x24), (u8 *)(((void *)((u8 *)zb_30 + 0))), 0x24);
            }
        }
        else {
            iVar9 = iVar10 + -4;
            lVar4 = func_003A1FC0(iVar9);
            if (lVar4 != 4) {
                (*(u32 *)((u8 *)zb_30 + 0)) = func_003A2290(iVar9);
                (*(char *)((u8 *)zb_30 + 4)) = func_003A1FC0(iVar9);
                (*(u8 *)((u8 *)zb_30 + 5)) = func_003A20D0(iVar9);
                (*(u8 *)((u8 *)zb_30 + 6)) = func_003A2150(iVar9);
                (*(u32 *)((u8 *)zb_30 + 7)) = func_003A21D0(iVar9);
                (*(u8 *)((u8 *)zb_30 + 0x8)) = func_003A2320(iVar9);
                (*(u8 *)((u8 *)zb_30 + 0x9)) = func_003A23A0(iVar9);
                (*(u8 *)((u8 *)zb_30 + 0xa)) = func_003A2500(iVar9);
                (*(u8 *)((u8 *)zb_30 + 0xb)) = func_003A2580(iVar9);
                (*(u8 *)((u8 *)zb_30 + 0xc)) = func_003A2600(iVar9);
                uVar3 = PS2_ADDR(func_003A2050(iVar9));
                func_00120928((u8 *)zb_30 + 0x13, PS2_PTR(uVar3));
                (*(u8 *)((u8 *)zb_30 + 0xd)) = 0;
                uVar5 = 0;
                do {
                    lVar4 = func_003A26E0(iVar9, uVar5);
                    if (lVar4 == 0) {
                        bVar1 = 0;
                    }
                    else {
                        bVar1 = (u8)(1 << (uVar5 & 0x1F));
                    }
                    uVar5 = uVar5 + 1;
                    (*(u8 *)((u8 *)zb_30 + 0xd)) = (*(u8 *)((u8 *)zb_30 + 0xd)) | bVar1;
                } while ((int)uVar5 < 4);
                iVar6 = 0;
                puVar7 = ((void *)((u8 *)zb_30 + 0));
                do {
                    uVar2 = func_003A2450(iVar9, iVar6);
                    *(u8 *)PS2_PTR(((int)PS2_ADDR(puVar7) + 0xE)) = uVar2;
                    iVar6 = iVar6 + 1;
                    puVar7 = (u32 *)PS2_PTR(((int)PS2_ADDR(puVar7) + 1));
                } while (iVar6 < 5);
                *(u32 *)(param_1 + *(int *)(param_1 + 0x140) * 4 + 0x120) = 1;
                iVar9 = *(int *)(param_1 + 0x140);
                *(int *)(param_1 + 0x140) = iVar9 + 1;
                func_00118AC0((u32 *)(param_1 + iVar9 * 0x24), (u8 *)(((void *)((u8 *)zb_30 + 0))), 0x24);
            }
        }
        iVar10 = iVar10 + 1;
        iVar8 = iVar8 + 4;
        iVar11 = iVar11 + 0x24;
    } while (iVar10 < 8);
    if (0 < *(int *)(param_1 + 0x140)) {
        (*(u32 *)((u8 *)zb_50 + 0)) = 8;
        (*(u32 *)((u8 *)zb_50 + 4)) = 0x50;
        (*(u32 *)((u8 *)zb_50 + 0x8)) = 0x118;
        (*(u32 *)((u8 *)zb_50 + 0xc)) = 0x18;
        uStack_40 = 0x80;
        func_003DC090(0xD, ((void *)((u8 *)zb_50 + 0)));
        func_003DC0E0(0xD, 1, *(u32 *)(param_1 + 0x140));
        (*(u32 *)((u8 *)zb_50 + 0)) = 0x124;
        (*(u32 *)((u8 *)zb_50 + 4)) = 0x4E;
        (*(u32 *)((u8 *)zb_50 + 0x8)) = 0xD8;
        (*(u32 *)((u8 *)zb_50 + 0xc)) = 0xD0;
        uStack_40 = 0x80;
        func_003DC090(0xE, ((void *)((u8 *)zb_50 + 0)));
        func_003DC0E0(0xE, 2, 1);
    }
    return *(u32 *)(param_1 + 0x140);
}

/* 0x003F0EC0, 0x100 bytes, matching. */
void func_003F0EC0(int param_1, int param_2, u8 *param_3)
{
    int iVar4;
    u32 auStack_20[8];
    int iVar3;
    int iVar1;
    u8 * iVar2;

    iVar2 = param_3;
    iVar1 = *(int *)(iVar2 + 0x140);
    iVar4 = 0;
    if (0 < iVar1) {
        iVar3 = 0x50;
        do {
            func_003DC180(0xD, iVar4, auStack_20);
            func_003F0CE0(param_1, param_2, param_3, auStack_20[0], iVar3, 1, iVar4);
            iVar1 = *(int *)(iVar2 + 0x140);
            iVar4 = iVar4 + 1;
            iVar3 = iVar3 + 0x18;
        } while (iVar4 < iVar1);
    }
    if (*(int *)(iVar2 + 0x144) < iVar1) {
        func_003DC180(0xE, iVar4, auStack_20);
        func_002D07E0(param_1, param_2, 0, auStack_20[0], 0x4E, 1, 0, 0, (unsigned int *)(iVar2 + *(int *)(iVar2 + 0x144) * 0x24), 0);
    }
}

/* ---- the scrolling band behind the main menu (0x00273E40) and its sprite helpers ---- */

#define SP_YSCALE (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) the vertical scale */
#define FTOI4(v) ((int)((v) * 16.0f))             /* VU0 vftoi4: 12.4 fixed point (MWCC substitutes a parameter named f inside 16.0f) */

/* 0x002CBD80, 0xD8 bytes. A 4-vertex sprite's texture coordinates: (u0, v0) - (u1, v1), in
 * pixels. */
void func_002CBD80(float u0, float v0, float u1, float v1, u8 *s)
{
    *(u64 *)(s + 0x28) = (u64)(long long)FTOI4(u0) | (u64)(long long)FTOI4(v0) << 16;
    *(u64 *)(s + 0x40) = (u64)(long long)FTOI4(u1) | (u64)(long long)FTOI4(v0) << 16;
    *(u64 *)(s + 0x58) = (u64)(long long)FTOI4(u0) | (u64)(long long)FTOI4(v1) << 16;
    *(u64 *)(s + 0x70) = (u64)(long long)FTOI4(u1) | (u64)(long long)FTOI4(v1) << 16;
}

/* One vertex of func_002CBA50: x, y on the 640 x 480 layout, y scaled to the 448-line screen. */
#define BAND_XYZ(x, y, z) \
    ((u64)(long long)(0xFFFE - (z)) << 32 | (u64)(long long)(FTOI4(x) + 0x7000) | \
     (u64)(long long)((FTOI4(y) * 0x280 / 0x1E0 * 0x1C0 / 0x200 - 0xE00) / SP_YSCALE + 0x8000) << 16)

/* 0x002CBA50, 0x328 bytes. A 4-vertex sprite's corners (x0, y0) - (x1, y1) at depth z. */
void func_002CBA50(float x0, float y0, float x1, float y1, u8 *s, int z)
{
    *(u64 *)(s + 0x30) = BAND_XYZ(x0, y0, z);
    *(u64 *)(s + 0x48) = BAND_XYZ(x1, y0, z);
    *(u64 *)(s + 0x60) = BAND_XYZ(x0, y1, z);
    *(u64 *)(s + 0x78) = BAND_XYZ(x1, y1, z);
}

/* 0x00273E40, 0x594 bytes. Draws the band of the main menu: a 0x198-pixel-wide texture strip
 * (picture 0x43 + the menu's style) scrolled by the float at 0x0076F634, shown in two screen
 * parts (x 173-280 and 280-512, y 151-295), each cut in two where the strip wraps; the first
 * part fades in at the wrap. Up to four sprites. */
void func_00273E40(void)
{
    int pos = (int)*(float *)g_0076F634, x, w, n, i;
    u32 m = g_0076F3AC[0x2B];
    u64 tex0, c;
    u8 *spr[4];

    if (m >= 4)
        m++;
    tex0 = func_00104F20((u8 *)PS2_PTR(*(u32 *)(g_0076F3AC + 0x0)), m + 0x43, 0x1D00, 0x3FFC, 1);
    for (i = 0; i < 4; i++)
        spr[i] = func_00105B40(tex0, 0);
    if (pos + 0xB0 < 0x199 || pos + 0x45 > 0x198) {
        x = pos + 0x45;
        if (x > 0x198)
            x = pos - 0x153;
        *(u64 *)(spr[0] + 0x20) = 0x3F80000000808080ULL;
        *(u64 *)(spr[0] + 0x38) = 0x3F80000080808080ULL;
        *(u64 *)(spr[0] + 0x50) = 0x3F80000000808080ULL;
        *(u64 *)(spr[0] + 0x68) = 0x3F80000080808080ULL;
        func_002CBD80((float)x + 0.5f, 0.0f, (float)(x + 0x6B) + 0.5f, 144.0f, spr[0]);
        func_002CBA50(173.0f, 151.0f, 280.0f, 295.0f, spr[0], 0);
        n = 1;
        x += 0x6B;
    } else {
        w = 0x198 - (pos + 0x45);
        c = ((u64)((int)((float)w / 107.0f * 128.0f) & 0xFF) << 24) | 0x3F80000000808080ULL;
        *(u64 *)(spr[0] + 0x20) = 0x3F80000000808080ULL;
        *(u64 *)(spr[0] + 0x38) = c;
        *(u64 *)(spr[0] + 0x50) = 0x3F80000000808080ULL;
        *(u64 *)(spr[0] + 0x68) = c;
        func_002CBD80((float)(pos + 0x45) + 0.5f, 0.0f, (float)(pos + 0x45 + w) + 0.5f, 144.0f, spr[0]);
        func_002CBA50(173.0f, 151.0f, (float)(0x245 - (pos + 0x45)), 295.0f, spr[0], 0);
        *(u64 *)(spr[1] + 0x20) = c;
        *(u64 *)(spr[1] + 0x38) = 0x3F80000080808080ULL;
        *(u64 *)(spr[1] + 0x50) = c;
        *(u64 *)(spr[1] + 0x68) = 0x3F80000080808080ULL;
        x = 0x6B - w;
        func_002CBD80(0.5f, 0.0f, (float)x + 0.5f, 144.0f, spr[1]);
        func_002CBA50((float)(0x245 - (pos + 0x45)), 151.0f, 280.0f, 295.0f, spr[1], 0);
        n = 2;
    }
    if (x + 0xE8 < 0x199) {
        func_002CBE60(spr[n], 0x80, 0x80, 0x80, 0x80, 0x80);
        func_002CBD80((float)x + 0.5f, 0.0f, (float)(x + 0xE8) + 0.5f, 144.0f, spr[n]);
        func_002CBA50(280.0f, 151.0f, 512.0f, 295.0f, spr[n], 0);
        n++;
    } else {
        func_002CBE60(spr[n], 0x80, 0x80, 0x80, 0x80, 0x80);
        func_002CBD80((float)x + 0.5f, 0.0f, (float)0x198 + 0.5f, 144.0f, spr[n]);
        func_002CBA50(280.0f, 151.0f, (float)(0x2B0 - x), 295.0f, spr[n], 0);
        func_002CBE60(spr[n + 1], 0x80, 0x80, 0x80, 0x80, 0x80);
        func_002CBD80(0.5f, 0.0f, (float)(0xE8 - (0x198 - x)) + 0.5f, 144.0f, spr[n + 1]);
        func_002CBA50((float)(0x2B0 - x), 151.0f, 512.0f, 295.0f, spr[n + 1], 0);
        n += 2;
    }
    for (i = 0; i < n; i++)
        func_00105BE0(spr[i], 1);
}

/* 0x002A7840, 0x24 bytes, matching. The two steps above in turn (0x002A5790, then 0x002A6470). */
void func_002A7840(void)
{
    func_002A5790();
    func_002A6470();
}

/* ---- the main menu's turning entries (0x00275450, 0x00274C90, 0x002754A0) ---- */

#ifndef SW2E_FILE_HAS_DISPLAY_MODE
extern int g_0045D1C8;                   /* (small data) the display mode (1: field) */
#endif
float vu0_cos(float angle);              /* VU0 micro subroutine 0x10 */

/* 0x00275450, 0x4C bytes. Eases from a to b as t goes 0 to 1 (1 - cos(t pi / 2)). */
float func_00275450(float a, float b, float t)
{
    return (b - a) * (1.0f - vu0_cos(t * 1.5707964f)) + a + 0.0f;
}

/* One corner of the cursor glow: screen x, y (640 x 480 layout) to GS coordinates, depth 65534. */
#define GLOW_XYZ(x, y) \
    ((u64)(long long)(FTOI4(65534.0f) >> 4) << 32 | (u64)(long long)FTOI4((x) + 1792.0f) | \
     (u64)(long long)FTOI4(g_0045D1C8 == 1 ? (y) * 1.1666666f * 0.5f + 1936.0f \
                                           : (y) * 1.1666666f + 1824.0f) << 16)

/* 0x00274C90, 0x7B8 bytes. The glow around the selected entry, centred on (x, y): picture 0x1F of
 * the menu's pack at twice its size, scaled by 2k (at least 1) and fading in then out as k goes
 * from 0 to 1; drawn on layer 2 between two writes of register 0x43 (0x48, then 0x8000000044). */
void func_00274C90(float k, int x, int y)
{
    u8 *p = func_001050F0(), *s;
    unsigned int w, h;
    int iw, ih;
    u64 tex0, c, u, v;
    float a, fx, fy;

    *(u64 *)(p + 0x10) = 0x48;
    *(u64 *)(p + 0x18) = 0x43;
    func_00105230(p, 2);
    tex0 = func_002790E0(0x1F, 2);
    func_001AC0A0((u8 *)PS2_PTR(*(u32 *)(g_0076F3AC + 0x0)), 0x1F, &w, &h);
    iw = (int)w - 1;
    ih = (int)h - 1;
    s = func_00105B40(tex0, 0);
    k = k * 2.0f;
    a = k;
    if (1.0f < k)
        a = 2.0f - k;
    *(u64 *)(s + 0x28) = 0x80008;
    u = (u64)(long long)(iw << 4 | 8);
    *(u64 *)(s + 0x40) = u | 0x80000;
    c = (u64)(long long)(int)(a * 128.0f) << 24 | 0x3F80000000808080ULL;
    v = (u64)(long long)(ih << 4 | 8) << 16;
    *(u64 *)(s + 0x58) = v | 8;
    *(u64 *)(s + 0x70) = u | v;
    *(u64 *)(s + 0x20) = c;
    *(u64 *)(s + 0x38) = c;
    *(u64 *)(s + 0x50) = c;
    *(u64 *)(s + 0x68) = c;
    if (k < 1.0f)
        k = 1.0f;
    iw = (int)((float)iw * 2.0f);
    ih = (int)((float)ih * 2.0f);
    fx = ((float)x + 0.0f) - (float)iw * k * 0.5f;
    fy = ((float)y + 0.0f) - (float)ih * k * 0.5f;
    *(u64 *)(s + 0x30) = GLOW_XYZ(fx, fy);
    fx = (float)iw * k + fx + 0.0f;
    *(u64 *)(s + 0x48) = GLOW_XYZ(fx, fy);
    fx = (fx + 0.0f) - (float)iw * k;
    fy = (float)ih * k + fy + 0.0f;
    *(u64 *)(s + 0x60) = GLOW_XYZ(fx, fy);
    fx = (float)iw * k + fx + 0.0f;
    *(u64 *)(s + 0x78) = GLOW_XYZ(fx, fy);
    func_00105BE0(s, 2);
    p = func_001050F0();
    *(u64 *)(p + 0x10) = 0x8000000044ULL;
    *(u64 *)(p + 0x18) = 0x43;
    func_00105230(p, 2);
}

/* The menu's path: a closed curve of 4 cubic Bezier segments through 13 control points (s16 x, y
 * at 0x0043FA40, each segment sharing its last point with the next), t in [0, 4). On the PS2 the
 * sum is done with VU0 multiply-adds. */
#define MENU_PT(i, c) ((float)(int)((short *)PS2_PTR(0x0043FA40))[(i) * 2 + (c)])

static void menu_path(float t, float *x, float *y)
{
    int seg = 0;
    float u, w0, w1, w2, w3;

    if (t < 0.0f)
        t = t + 4.0f;
    if (4.0f <= t)
        t = t - 4.0f;
    if (t <= 1.0f) {
        seg = 0;
    } else if (t <= 2.0f) {
        seg = 1;
        t = t - 1.0f;
    } else if (t <= 3.0f) {
        seg = 2;
        t = t - 2.0f;
    } else {
        seg = 3;
        t = t - 3.0f;
    }
    u = 1.0f - t;
    w0 = u * u * u;
    w1 = u * 3.0f * t * u;
    w2 = u * 3.0f * t * t;
    w3 = t * t * t;
    *x = MENU_PT(seg * 3, 0) * w0 + MENU_PT(seg * 3 + 1, 0) * w1 + MENU_PT(seg * 3 + 2, 0) * w2
       + MENU_PT(seg * 3 + 3, 0) * w3;
    *y = MENU_PT(seg * 3, 1) * w0 + MENU_PT(seg * 3 + 1, 1) * w1 + MENU_PT(seg * 3 + 2, 1) * w2
       + MENU_PT(seg * 3 + 3, 1) * w3;
}

/* 0x002754A0, 0x167C bytes. Draws the main menu's five entries (pictures 0x20-0x25, 0x24 left
 * out): each entry's name (picture 0x26 beside it) at its place on the path (func_00274A20: path
 * position, alpha, scale), the selected one also big along the path, then the cursor glow and the
 * entry's caption, cross-faded with the previous one while the menu turns (state 1 or 2). The
 * menu state at 0x0076F3D4: step, timer (12 frames), state (1, 2 turning; 3, 4 chosen), the
 * selected entry. */
void func_002754A0(void)
{
    u8 *st = g_0076F3D4;
    float e[3], x, y, k;
    short pos[4];
    u8 ids[5], alpha;
    int i, item;
    u32 n;

    pos[2] = -1;
    pos[3] = -1;
    pos[0] = 0;
    pos[1] = 0;
    n = (st[3] + 4) % 5;
    for (i = 0; i < 5; i++) {
        item = (int)n < 4 ? (int)n : (int)n + 1;
        func_00274A20(e, i);
        menu_path(e[0], &x, &y);
        pos[0] = 0x94;
        pos[1] = (short)(int)y;
        func_00279070(e[2], e[2], item + 0x20, 0x26, pos, (int)e[1], 1, 1);
        if (n == st[3]) {
            if (st[2] == 3)
                menu_path(e[0], &x, &y);
            else
                menu_path(*(float *)PS2_PTR(0x00410D10 + i * 0xC), &x, &y);
            pos[0] = (short)(int)x;
            pos[1] = (short)(int)y;
            func_00279010(1.0f - e[2], 1.0f - e[2], item + 0x20, pos, (int)(128.0f - e[1]), 1, 2);
        }
        n = (n + 1) % 5;
    }
    if (st[2] == 3) {
        k = 1.0f - (float)st[1] / 12.0f;
        k = k * k;
    } else if (st[2] == 4) {
        k = 1.0f - (float)st[1] / 12.0f;
    } else {
        k = func_00275450(1.0f, 0.0f, (float)st[1] / 12.0f);
    }
    if (0xB < st[0])
        k = 1.0f;
    menu_path(*(float *)PS2_PTR(0x00410D1C), &x, &y);
    pos[0] = (short)(int)x;
    pos[1] = (short)(int)y;
    func_00274C90(k, (u16)pos[0], (u16)pos[1]);
    alpha = 0x80;
    for (i = 0; i < 5; i++)
        ids[i] = ((u8 *)PS2_PTR(0x0045CE28))[i];
    func_001AE550(1.0f, PS2_PTR(0x0076F484), pos, &alpha, 0);
    func_00278FC0(0x30, (u16 *)pos, 0x80, 1, 1);
    if (st[2] == 1)
        func_00278FC0(ids[(st[3] + 1) % 5], (u16 *)pos, 0x80 - alpha, 1, 1);
    else if (st[2] == 2)
        func_00278FC0(ids[(st[3] + 4) % 5], (u16 *)pos, 0x80 - alpha, 1, 1);
    func_00278FC0(ids[st[3]], (u16 *)pos, alpha, 1, 1);
}

/* 0x00276B20, 0xC bytes, matching. The selected main menu entry. */
u8 func_00276B20(void)
{
    return g_0076F3D4[3];
}

/* 0x002784F0, 0xC bytes, matching. Clears the word at 0x0076F3D0. */
void func_002784F0(void)
{
    *(u32 *)(g_0076F3AC + 0x24) = 0;
}

/* 0x002B4BE0, 0x2A0 bytes. Draws the options screen's menu box, and on pages 9 and 10 the
 * button picture of entry `index` (tables at 0x00442030: u, v, picture; 30 x 22 texels) at the
 * sliding position of 0x00794E6C. The other arguments are not used here. */
#define OPT_XY(x, y) \
    ((u64)(long long)((x) * 0x10 + 0x7000) | 0xFFFE00000000ULL | \
     (u64)(long long)(((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200 * 0x10 - 0xE00) / SP_YSCALE + 0x8000) << 16)

void func_002B4BE0(u32 handle, int page, int a, int b, int c, int d, int e, int f, int index)
{
    u8 alpha = (u8)f, *s;
    short pos[4];                       /* (func_001AE550 writes a whole rectangle) */
    int k = index * 0xC, img, u, v;

    func_00375F90();
    if ((u32)(page - 9) < 2) {
        func_001AE550(1.0f, PS2_PTR(0x00794E6C), pos, &alpha, 0);
        img = *(int *)PS2_PTR(0x00442038 + k);
        s = func_00105860(func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), img + 0x3F53), 0);
        *(u64 *)(s + 0x18) = func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), img + 0x3F53);
        v = *(int *)PS2_PTR(0x00442034 + k);
        u = *(int *)PS2_PTR(0x00442030 + k);
        *(u64 *)(s + 0x20) = 0x3F80000080808080ULL;
        *(u64 *)(s + 0x28) = (u64)(long long)(u << 4 | 8) | (u64)(long long)(v << 4 | 8) << 16;
        *(u64 *)(s + 0x38) = (u64)(long long)((u + 0x1E) * 0x10 | 8) | (u64)(long long)((v + 0x16) * 0x10 | 8) << 16;
        *(u64 *)(s + 0x30) = OPT_XY(pos[0], pos[1]);
        *(u64 *)(s + 0x40) = OPT_XY(pos[0] + 0x20, pos[1] + 0x18);
        func_00105900(s, 3);
    }
    (void)handle; (void)a; (void)b; (void)c; (void)d; (void)e;
}

/* 0x002C6BA0, 0x764 bytes. Fills nine consecutive sprites (0x50 bytes each, from s) as a box at
 * (x, y) of w x h on the 640 x 480 layout (at least 0x20 x 0x10 once scaled to the screen): 16 x 8
 * corners and stretched edges and middle, from the window texture (0x3F5D) at u 0xA8-0xD0,
 * v 0x88-0xC0; colour rgb (3 bytes) with alpha, the top right corner grey. */
void func_002C6BA0(u8 *s, int x, int y, int z, int w, int h, u8 *rgb, int alpha)
{
    static const u32 uv[9][2] = {
        { 0x4880A88, 0x5080B88 }, { 0x4880B88, 0x5080C08 }, { 0x4880C08, 0x5080D08 },
        { 0x5080A88, 0x5880B88 }, { 0x5080B88, 0x5880C08 }, { 0x5080C08, 0x5880D08 },
        { 0x5880A88, 0x6080B88 }, { 0x5880B88, 0x6080C08 }, { 0x5880C08, 0x6080D08 },
    };
    u64 tex0 = func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), 0x3F5D);
    int sy = y * 0x280 / 0x1E0 * 0x1C0 / 0x200, sh = h * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    int xs[4], ys[4], i;
    u64 c = (u64)(long long)alpha << 24 | (u64)(rgb[0] | rgb[1] << 8 | rgb[2] << 16) | 0x3F80000000000000ULL;

    if (w < 0x20)
        w = 0x20;
    if (sh < 0x10)
        sh = 0x10;
    xs[0] = x;
    xs[1] = x + 0x10;
    xs[2] = x + w - 0x10;
    xs[3] = x + w;
    ys[0] = sy;
    ys[1] = sy + 8;
    ys[2] = sy + sh - 8;
    ys[3] = sy + sh;
    for (i = 0; i < 9; i++) {
        u8 *p = s + i * 0x50;
        int cx = i % 3, cy = i / 3;

        *(u64 *)(p + 0x18) = tex0;
        *(u64 *)(p + 0x20) = i == 2 ? ((u64)(long long)alpha << 24 | 0x3F80000000808080ULL) : c;
        *(u64 *)(p + 0x28) = uv[i][0];
        *(u64 *)(p + 0x38) = uv[i][1];
        *(u64 *)(p + 0x30) = (u64)(long long)(0xFFFE - z) << 32 | (u64)(long long)(xs[cx] * 0x10 + 0x7000)
                           | (u64)(long long)((ys[cy] * 0x10 - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x8000) << 16;
        *(u64 *)(p + 0x40) = (u64)(long long)(0xFFFE - z) << 32 | (u64)(long long)(xs[cx + 1] * 0x10 + 0x7000)
                           | (u64)(long long)((ys[cy + 1] * 0x10 - 0xE00) / *(int *)PS2_PTR(0x70000154) + 0x8000) << 16;
    }
}

/* 0x002C7310, 0xFC bytes, matching. Draws a box (func_002C6BA0, the window colour at 0x0045CF54) on `layer`. */
void func_002C7310(int x, int y, int z, int w, int h, int alpha, int layer)
{
    u64 tex0 = func_00106C90(*(u64 *)PS2_PTR(0x0068F0F8), 0x3F5D);
    u8 *s[9];
    int i;

    for (i = 0; i < 9; i++)
        s[i] = func_00105860(tex0, 0);
#ifdef SW2E_PC
    func_002C6BA0(s[0], x, y, z, w, h, (u8 *)PS2_PTR(0x0045CF54), alpha);
#else
    {
        extern u8 g_0045CF54_s[4];   /* (small data) */

        func_002C6BA0(s[0], x, y, z, w, h, g_0045CF54_s, alpha);
    }
#endif
    for (i = 0; i < 9; i++)
        func_00105900(s[i], layer);
}

/* 0x002ADA00, 0x3D4 bytes. Sets the five distant-scenery strips up (0x1A0 bytes from 0x00793D70):
 * a VIF / GIF header, a random grey (0.625-0.875) per strip, then eight vertices (0x30 apart):
 * colour, alpha by height row (stage kind 0x13 at +2 of the stage record: 0, 0x60, 0xC; else 0x46,
 * 0x46, 9), x +-300, depth from a random offset by row, ST by row and side. */
#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define NEXT_RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, SEED >> 16)

void func_002ADA00(void)
{
    int stage = *(int *)PS2_PTR(0x00669DB8) == 2 ? 0x54
              : (*(int *)PS2_PTR(0x00669DB8) == 3 ? 0x55 : *(int *)PS2_PTR(0x00669DC0));
    short kind = *(short *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA694) + stage * 100 + 2);
    u32 i, k, r;

    for (i = 0; i < 5; i++) {
        u32 *s = (u32 *)PS2_PTR(0x00793D70 + i * 0x1A0);

        s[0] = 0;
        s[1] = 0;
        s[2] = 0x11000000;
        s[3] = 0x6C190018;
        *(u64 *)(s + 4) = 0x303E400000008008ULL;
        *(u64 *)(s + 6) = 0x412;
        s[0xC] = (u32)(int)(((0.125f - (float)(NEXT_RANDOM() % 0x19) / 100.0f) + 0.75f) * 128.0f);
        s[0xD] = (u32)(int)(((0.125f - (float)(NEXT_RANDOM() % 0x19) / 100.0f) + 0.75f) * 128.0f);
        s[0xE] = (u32)(int)(((0.125f - (float)(NEXT_RANDOM() % 0x19) / 100.0f) + 0.75f) * 128.0f);
        s[0xF] = 0x80;
        r = NEXT_RANDOM();
        for (k = 0; k < 8; k++) {
            u32 *v = s + k * 0xC;

            v[0xC] = s[0xC];
            v[0xD] = s[0xD];
            v[0xE] = s[0xE];
            if (k < 4)
                v[0xF] = kind == 0x13 ? 0 : 0x46;
            else if (k < 6)
                v[0xF] = kind == 0x13 ? 0x60 : 0x46;
            else
                v[0xF] = kind == 0x13 ? 0xC : 9;
            *(float *)(v + 0x11) = (((250.0f - (float)(r % 500)) + -3250.0f) / 3.0f) * (float)(k >> 1);
            *(float *)(v + 8) = (float)(k >> 1) * 0.33333334f;
            if ((k & 1) == 0) {
                v[0x10] = 0xC3960000;
                v[9] = 0;
            } else {
                v[0x10] = 0x43960000;
                v[9] = 0x3F800000;
            }
            v[10] = 0x3F800000;
            v[0xB] = 0;
            v[0x12] = 0;
            v[0x13] = 0x3F800000;
        }
    }
}

/* 0x002ADDE0, 0x2A8 bytes. Sets four mist strips up (0x140 bytes from 0x00793870, 250 apart in
 * x from -460): header, six vertices of blue-grey (0x40, 0x4C, 0x60) with a faint random alpha
 * (stronger on 1 and 3), ST and corner positions. */
void func_002ADDE0(void)
{
    float a = -460.0f, b = -270.0f;
    u32 i, k;

    for (i = 0; i < 4; i++) {
        u32 *s = (u32 *)PS2_PTR(0x00793870 + i * 0x140);

        s[0] = 0;
        s[1] = 0;
        s[2] = 0x11000000;
        s[3] = 0x6C130018;
        *(u64 *)(s + 4) = 0x303E400000008006ULL;
        *(u64 *)(s + 6) = 0x412;
        for (k = 0; k < 6; k++) {
            u32 *v = s + k * 0xC;

            v[0xC] = 0x40;
            v[0xD] = 0x4C;
            v[0xE] = 0x60;
            if (k == 5 || k == 4 || k == 2 || k == 0)
                v[0xF] = (u32)(int)(((0.025f - (float)(NEXT_RANDOM() % 5) / 100.0f) + 0.05f) * 128.0f);
            else
                v[0xF] = (u32)(int)(((0.025f - (float)(NEXT_RANDOM() % 5) / 100.0f) + 0.1f) * 128.0f);
            v[10] = 0x3F800000;
            v[0xB] = 0;
            v[0x13] = 0x3F800000;
        }
        s[8] = 0;
        s[9] = 0;
        s[0x14] = 0;
        s[0x15] = 0x3F800000;
        s[0x20] = 0x3F800000;
        s[0x21] = 0x3F800000;
        s[0x2C] = 0;
        s[0x2D] = 0;
        s[0x38] = 0x3F800000;
        s[0x39] = 0;
        s[0x44] = 0;
        s[0x45] = 0x3F800000;
        *(float *)(s + 0x10) = a;
        s[0x11] = 0;
        s[0x12] = 0;
        *(float *)(s + 0x1C) = a;
        s[0x1D] = 0xC39B0000;
        s[0x1E] = 0;
        *(float *)(s + 0x28) = a;
        s[0x29] = 0;
        s[0x2A] = 0xC3E10000;
        *(float *)(s + 0x34) = b;
        s[0x35] = 0xC39B0000;
        s[0x36] = 0;
        *(float *)(s + 0x40) = b;
        s[0x41] = 0;
        s[0x42] = 0xC3E10000;
        *(float *)(s + 0x4C) = b;
        s[0x4D] = 0;
        s[0x4E] = 0;
        b = b + 250.0f;
        a = a + 250.0f;
    }
}

float sqrtf(float x);

/* 0x00216B40, 0x218 bytes. The battle's ambient set: kind (0x0045D464, by stage from 0x0040D8A0,
 * else 7) and its file (0xBE5 + the stage's ambient number; 0xC06 / 0xC00 in modes 2 / 3, the
 * latter six files 0xC00-0xC05 at 0x0073DF80), loaded once (0x0045D460); the light direction at
 * 0x0040DB20 normalised (VU0), then func_00216990. */
void func_00216B40(void)
{
    u32 mode = *(u32 *)PS2_PTR(0x00669DB8), k;
    int file;
    float *l = (float *)PS2_PTR(0x0040DB20), len;

    if (mode < 2) {
        u32 n = *(u16 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA694) + *(int *)PS2_PTR(0x00669DC0) * 100 + 2);

        file = (int)n + 0xBE5;
        *(u32 *)PS2_PTR(0x0045D464) = *(u32 *)PS2_PTR(0x0040D8A0 + n * 4);
    } else if (mode == 2) {
        file = 0xC06;
        *(u32 *)PS2_PTR(0x0045D464) = 7;
    } else if (mode == 3) {
        file = 0xC00;
        *(u32 *)PS2_PTR(0x0045D464) = 7;
    } else {
        file = 0xBE5;
        *(u32 *)PS2_PTR(0x0045D464) = 7;
    }
    if (*(int *)PS2_PTR(0x0045D460) == 0) {
        func_00103000(1);
        if (file == 0xC00) {
            for (k = 0; k < 6; k++)
                *(u32 *)PS2_PTR(0x0073DF80 + k * 4) =
                    PS2_ADDR(func_001026D0(1, (int)(k + 0xC00), 0, 1, 0, 0, (const char *)PS2_PTR(0x00429B98), 0x380));
            *(u32 *)PS2_PTR(0x0045D460) = *(u32 *)PS2_PTR(0x0073DF80);
        } else {
            *(u32 *)PS2_PTR(0x0045D460) =
                PS2_ADDR(func_001026D0(1, file, 0, 1, 0, 0, (const char *)PS2_PTR(0x00429B98), 0x386));
        }
    }
    len = sqrtf(l[0] * l[0] + l[1] * l[1] + l[2] * l[2]);
    l[0] = l[0] * (1.0f / len);
    l[1] = l[1] * (1.0f / len);
    l[2] = l[2] * (1.0f / len);
    func_00216990();
}

/* One light slot's six rows (16 bytes each, 0x1E0 apart from 0x0073EDB0). */
#define LIGHT_ROW(i, j) ((float *)PS2_PTR(0x0073EDB0 + (j) * 0x1E0 + (i) * 0x10))

static void light_copy(int i, u32 src)
{
    int j;

    for (j = 0; j < 6; j++) {
        u32 *d = (u32 *)LIGHT_ROW(i, j), *s = (u32 *)PS2_PTR(src + 0x10 + j * 0x10);

        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
}

/* Rows 0-3 plus the ambient file's tint (+0x20), rows 4-5 plus 128 times it. */
static void light_add(int i, u32 src)
{
    float *t = (float *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D460) + 0x20);
    int j, c;

    for (j = 0; j < 6; j++) {
        float *d = LIGHT_ROW(i, j), *s = (float *)PS2_PTR(src + 0x10 + j * 0x10);

        for (c = 0; c < 4; c++)
            d[c] = s[c] + (j < 4 ? t[c] : t[c] * 128.0f);
    }
}

/* 0x00215850, 0x71C bytes. Sets light slot i (0x30 of them?): from block `src` (cases 0-4,
 * 10-14, 20-24) or from the ambient file (+0x30; cases 5-9, 15-19, 25-29); slots 1-8 may add the
 * file's tint (`tint`, flag at 0x0073E020); slots 10+ take rows 0-3 from `over` when given; then
 * the copy at 0x0073E270 and the colour bytes (row 3 x 128) at 0x0073E1F0. */
void func_00215850(int i, u32 src, u32 over, int tint)
{
    u32 file = *(u32 *)PS2_PTR(0x0045D460) + 0x30;
    int j;

    *(u32 *)PS2_PTR(0x0073E160 + i * 4) = 0x3F800000;
    *(u32 *)PS2_PTR(0x0073E0E0 + i * 4) = 0;
    switch (i) {
    case 0:
        light_copy(i, src);
        *(u8 *)PS2_PTR(0x0073E020 + i) = 0;
        break;
    case 1: case 2: case 3: case 4:
        if (tint == 0)
            light_copy(i, src);
        else
            light_add(i, src);
        *(u8 *)PS2_PTR(0x0073E020 + i) = tint != 0;
        break;
    case 5: case 6: case 7: case 8:
        if (tint == 0)
            light_copy(i, file);
        else
            light_add(i, file);
        *(u8 *)PS2_PTR(0x0073E020 + i) = tint != 0;
        break;
    case 9:
        light_copy(i, file);
        *(u8 *)PS2_PTR(0x0073E020 + i) = 0;
        break;
    case 10: case 11: case 12: case 13: case 14:
    case 20: case 21: case 22: case 23: case 24:
    case 15: case 16: case 17: case 18: case 19:
    case 25: case 26: case 27: case 28: case 29: {
        u32 s = (i >= 10 && i <= 14) || (i >= 20 && i <= 24) ? src : file;

        light_copy(i, s);
        if (over != 0) {
            for (j = 0; j < 4; j++) {
                u32 *d = (u32 *)LIGHT_ROW(i, j), *o = (u32 *)PS2_PTR(over + j * 0x10);
                int c;

                for (c = 0; c < 4; c++)
                    d[c] = o[c];
            }
        }
        break;
    }
    }
    for (j = 0; j < 6; j++) {
        u32 *d = (u32 *)PS2_PTR(0x0073E270 + j * 0x1E0 + i * 0x10), *s = (u32 *)LIGHT_ROW(i, j);

        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
    *(u32 *)PS2_PTR(0x00740430 + i * 4) = 0;
    for (j = 0; j < 4; j++)
        *(u8 *)PS2_PTR(0x0073E1F0 + i * 4 + j) = (u8)(int)(LIGHT_ROW(i, 3)[j] * 128.0f);
}
