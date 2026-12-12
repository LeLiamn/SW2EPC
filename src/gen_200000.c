/*
 * gen_200000.c - small functions between 0x00200000 and 0x00280000, generated from Ghidra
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

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001BEA90   /* the original callers here see it this way */
int func_001BEA90(int);
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
extern u8 g_0074A0A0[];
extern u8 g_00424F10[];
extern u8 g_00740430[];
extern u8 g_00749BC0[];
extern u8 g_0040DB50[];
extern char g_0043F458[];
extern char g_0043FD98[];

extern u8 g_00751020[0x18];
extern u8 g_0043D4A0[];
extern char g_00429AC0[];
extern u8 g_0043D4C0[];
extern u8 g_0074A140[];
/* A flag byte: the original writes its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
/* The same, read as unsigned one-bit fields. */
typedef struct {
    u8 f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} UBits8;

#define true 1
#define false 0

extern u8 g_0040D250[];
extern u8 g_0040DAC0[0x34];
extern u8 g_0040DF60[];
extern int g_0040DAF0[];                 /* (g_0040DAC0 + 0x30: the second table) */
extern int g_0045D480[2];                /* (small data) */
extern u8 g_00412C60[];
extern u8 g_00424EF0[0x24];
extern u8 g_0043F428[0x1C];
extern u8 g_0043FA98[];
extern u8 g_0043FCE8[];
extern u8 g_00441D44[];
extern u8 g_0045D2C8[0x4];
extern u8 g_0045D460[0x4];
extern u8 g_0045D470[0x4];
extern u8 g_00574DE0[0x10];
extern u8 g_005BA6A0[];
extern u8 g_00669D60[0x10];
extern u8 g_00669F60[];
extern u8 g_00669F6C[];
extern u8 g_00669FA4[];
extern u8 g_0068F0F0[0x18];
extern u8 g_00732220[0x10];
extern u8 g_00732500[];
extern u8 g_0073C78C[0x20];
extern u8 g_0073C790[];
extern u8 g_0073DA18[];
extern u8 g_0073DF80[];
extern u8 g_0073E1F0[0x10];
extern u8 g_0073EDB0[0x10];
extern u8 g_0073F350[0x10];
extern u8 g_00740530[0x10];
extern u8 g_00749C80[0x10];
extern u8 g_00749D40[0x10];
extern u8 g_0074A000[0x15];
extern u8 g_0074A008[];
extern u8 g_00752940[0xC];
extern u8 g_00752944[];
extern u8 g_0075294C[];
extern u8 g_0076F3A0[0x10];
#ifndef SW2E_PC
extern struct { u32 w[4]; } g_0076F3A0_s[];   /* the same object, reached through one base */
extern struct { u32 w[5]; } g_0076F3D0_s[];   /* (g_0076F3D4 - 4, reached through one base) */
extern struct { u32 w[5]; } g_0074A000_s[];   /* (g_0074A000, reached through one base) */
#endif
extern u8 g_0076F3AC[];
extern u8 g_0076F3B8[0xB];
extern u8 g_0076F3D4[0x10];
extern u8 g_0073DA20_v[][0x290];         /* the players' draw lists (0x0073DA20) */
extern u8 g_0076F588[0x14];
extern int g_0045CDAC;   /* (small data) */
extern int g_0045CDB8;   /* (small data) */
extern int g_0045CDBC;   /* (small data) */
extern int g_0045CE00;   /* (small data) */
extern int g_0045CE04;   /* (small data) */
extern int g_0045CE08;   /* (small data) */
extern int g_0045CE0C;   /* (small data) */
extern int g_0045D1C8;   /* (small data) */
extern int g_0045D2F0;   /* (small data) */
extern int g_0045D374;   /* (small data) */
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D424;   /* (small data) */
extern int g_0045D428;   /* (small data) */
extern int g_0045D42C;   /* (small data) */
extern int g_0045D430;   /* (small data) */
extern int g_0045D434;   /* (small data) */
extern int g_0045D488;   /* (small data) */
extern int g_0045D48C;   /* (small data) */
extern int g_0045D490;   /* (small data) */
extern int g_0045D4A0;   /* (small data) */
extern int g_0045D4A4;   /* (small data) */
extern int g_0045D4A8;   /* (small data) */
extern int g_0045D4E4;   /* (small data) */
extern int g_0045D548;   /* (small data) */
extern int g_0045D54C;   /* (small data) */
extern int g_0045D564;   /* (small data) */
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
extern u32 g_70000150;   /* (scratchpad) */
#else
#define g_70000150 (*(u32 *)0x70000150)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_7000015C;   /* (scratchpad) */
#else
#define g_7000015C (*(u32 *)0x7000015C)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_700001D0;   /* (scratchpad) */
#else
#define g_700001D0 (*(u32 *)0x700001D0)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_700001D4;   /* (scratchpad) */
#else
#define g_700001D4 (*(u32 *)0x700001D4)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_70000708;   /* (scratchpad) */
#else
#define g_70000708 (*(u32 *)0x70000708)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern u32 g_70000D60;   /* (scratchpad) */
#else
#define g_70000D60 (*(u32 *)0x70000D60)   /* (scratchpad) */
#endif

int func_00120928();
int func_00141348();

/* 0x00203E40, 0x148 bytes. */
void func_00203E40(int param_1)
{
    int iVar1;
    int iVar7;
    int lVar6;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;
    u32 uVar5;

    iVar7 = (int)param_1;
    iVar1 = *(int *)PS2_PTR((iVar7 + 0x10));
    if (((*(u32 *)PS2_PTR((iVar7 + 0xB8)) & 0x180) == 0) || (lVar6 = func_00204F70((u8 *)PS2_PTR(param_1)), lVar6 != 0)) {
        if (*(char *)PS2_PTR((iVar1 + 0x7A)) == 2) {
            lVar6 = func_00203BA0((u8 *)PS2_PTR(param_1));
            if ((lVar6 == 0) && ((*(u32 *)PS2_PTR((iVar7 + 0xB8)) & 0x180) != 0)) {
                func_00204EA0((u8 *)PS2_PTR(param_1));
            }
        }
        else {
            if (*(int *)PS2_PTR((iVar7 + 8)) != 0) {
                *(u32 *)PS2_PTR((iVar7 + 0xBC)) = *(u32 *)PS2_PTR((iVar7 + 0xBC)) & 0xFFFFFFFD;
            }
            *(u32 *)PS2_PTR((iVar7 + 8)) = 0;
            if (((*(u32 *)PS2_PTR((iVar7 + 0xBC)) & 0x210000) != 0) &&
                  (uVar2 = *(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar7 + 0x68)) + 0x28)), (uVar2 & 0x20) == 0)) {
                if (((*(u32 *)PS2_PTR((iVar7 + 0xB8)) & 0x180) != 0) &&
                      (((uVar2 & 0x10) != 0 || ((uVar2 & 4) != 0)))) {
                    func_00204EA0((u8 *)PS2_PTR(param_1));
                    return;
                }
                *(u32 *)PS2_PTR((iVar7 + 0xBC)) = *(u32 *)PS2_PTR((iVar7 + 0xBC)) & 0xFFDEFFFF;
            }
            iVar1 = *(int *)PS2_PTR((iVar7 + 0x14));
            *(u32 *)PS2_PTR((iVar1 + 0x13C)) = 0;
            uVar5 = g_700000CC;
            uVar4 = g_700000C8;
            uVar3 = g_700000C4;
            *(u32 *)PS2_PTR((iVar1 + 0x1D0)) = g_700000C0;
            *(u32 *)PS2_PTR((iVar1 + 0x1D4)) = uVar3;
            *(u32 *)PS2_PTR((iVar1 + 0x1D8)) = uVar4;
            *(u32 *)PS2_PTR((iVar1 + 0x1DC)) = uVar5;
        }
    }
    else {
        func_00204EA0((u8 *)PS2_PTR(param_1));
    }
}

/* 0x00204000, 0xC0 bytes. */
void func_00204000(int param_1)
{
    int iVar5;
    int lVar4;
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    lVar4 = func_00206290((u8 *)PS2_PTR(param_1));
    iVar5 = (int)param_1;
    if (lVar4 == 0) {
        *(u32 *)PS2_PTR((iVar5 + 0xBC)) = *(u32 *)PS2_PTR((iVar5 + 0xBC)) & 0xFFF8003F;
        *(u8 *)PS2_PTR((iVar5 + 0x7D)) = 0;
        func_00204D20((u8 *)PS2_PTR(param_1));
    }
    else {
        lVar4 = func_00206C70((u8 *)PS2_PTR(param_1));
        if (lVar4 == 0) {
            if ((*(u32 *)PS2_PTR((iVar5 + 0xBC)) & 0x100000) == 0) {
                func_00207930((unsigned char *)PS2_PTR(param_1));
            }
            else {
                iVar5 = *(int *)PS2_PTR((iVar5 + 0x14));
                *(u32 *)PS2_PTR((iVar5 + 0x13C)) = 0;
                uVar3 = g_700000CC;
                uVar2 = g_700000C8;
                uVar1 = g_700000C4;
                *(u32 *)PS2_PTR((iVar5 + 0x1D0)) = g_700000C0;
                *(u32 *)PS2_PTR((iVar5 + 0x1D4)) = uVar1;
                *(u32 *)PS2_PTR((iVar5 + 0x1D8)) = uVar2;
                *(u32 *)PS2_PTR((iVar5 + 0x1DC)) = uVar3;
            }
            func_00204DB0((u8 *)PS2_PTR(param_1), 0);
        }
        else {
            func_002D7E30((unsigned char *)PS2_PTR(param_1));
        }
    }
}

/* 0x0020A550, 0x1B4 bytes, matching. */
int func_0020A550(int param_1, int param_2, int param_3)
{
    int bVar2;
    int cVar3;
    int iVar5;
    int iVar6;
    int uVar1;
    u32 uVar4;

    if (param_2 == 0) {
        uVar4 = 0;
    }
    else {
        iVar6 = (int)param_1;
        if ((*(u8 *)PS2_PTR((iVar6 + 0x65)) & 0x80) == 0) {
            uVar4 = 0;
        }
        else {
            uVar1 = *(u16 *)PS2_PTR((iVar6 + 0x54));
            bVar2 = (u8)func_001FF100(uVar1, 0xC);
            if (bVar2 == 1) {
                uVar4 = 0;
            }
            else {
                cVar3 = (u8)func_001FF100(uVar1, 0xB);
                if (cVar3 == 2) {
                    uVar4 = 0;
                }
                else {
                    iVar5 = (int)param_2;
                    if (*(int *)PS2_PTR((iVar5 + 0x118)) == 0x3C) {
                        if (1 < bVar2) {
                            if (*(int *)PS2_PTR((iVar5 + 0x28C)) == 0) {
                                return 0;
                            }
                            if (*(u8 *)PS2_PTR((*(int *)PS2_PTR((iVar5 + 0x28C)) + 0x14E)) >= 2) {
                                return 0;
                            }
                            if ((*(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar5 + 0x210)) + 0x1C)) & 0x8000000) == 0) {
                                return 0;
                            }
                        }
                        func_00247530((unsigned char *)PS2_PTR(param_1), param_3, param_2, 3);
                        uVar4 = 1;
                    }
                    else {
                        if (1 < bVar2) {
                            if ((*(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar5 + 0x210)) + 0x1C)) & 0x8000000) == 0) {
                                return 0;
                            }
                            if ((*(u8 *)PS2_PTR((iVar5 + 0x14E)) >= 2) &&
                                  (bVar2 = (u8)func_001FF100(*(u16 *)PS2_PTR((iVar6 + 0x54)), 0xD), 1 < bVar2)) {
                                return 0;
                            }
                        }
                        func_00247530((unsigned char *)PS2_PTR(param_1), param_3, param_2, 4);
                        uVar4 = 1;
                    }
                }
            }
        }
    }
    return uVar4;
}

/* 0x0020BAC0, 0x23C bytes, matching. */
int func_0020BAC0(int param_1, int param_2, int param_3, int param_4)
{
    u8 cVar2;
    int iVar4;
    int uVar1;
    int uVar5;

    uVar1 = *(u16 *)PS2_PTR(((int)param_3 + 0x54));
    uVar5 = func_001FF100(uVar1, 1);
    cVar2 = func_001FF260((u16 *)PS2_PTR(param_4), uVar5);
    if (cVar2 == 1) {
        uVar5 = func_001FF100(uVar1, 0);
        cVar2 = func_001FF290((u16 *)PS2_PTR(param_4), uVar5);
        if (cVar2 == 0) {
            param_2 = PS2_ADDR(func_0020BA50((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u16 *)PS2_PTR(param_4)));
        }
        else if (cVar2 == 2) {
            param_2 = PS2_ADDR(func_0020B8F0((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u16 *)PS2_PTR(param_4)));
        }
        else {
            param_2 = PS2_ADDR(func_0020B960((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u8 *)PS2_PTR(param_3), (u16 *)PS2_PTR(param_4)));
        }
    }
    else if (cVar2 == 2) {
        uVar5 = func_001FF100(uVar1, 0);
        cVar2 = func_001FF290((u16 *)PS2_PTR(param_4), uVar5);
        if (cVar2 == 2) {
            param_2 = PS2_ADDR(func_0020B8F0((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u16 *)PS2_PTR(param_4)));
        }
        else {
            param_2 = PS2_ADDR(func_0020B960((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u8 *)PS2_PTR(param_3), (u16 *)PS2_PTR(param_4)));
        }
    }
    else if (cVar2 == 4) {
        param_2 = PS2_ADDR(func_0020B530((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u8 *)PS2_PTR(param_3), (u16 *)PS2_PTR(param_4)));
    }
    else if (cVar2 == 5) {
        param_2 = PS2_ADDR(func_0020B600((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u16 *)PS2_PTR(param_4)));
    }
    else if (cVar2 == 6) {
        iVar4 = *(int *)PS2_PTR(((int)param_1 + 8));
        if (iVar4 == 0 || *(u8 *)PS2_PTR((iVar4 + 0x14E)) >= 2
            || func_001BEA90((u8)(*(int *)PS2_PTR((iVar4 + 0x110)) != 0
                             ? *(u8 *)PS2_PTR((*(int *)PS2_PTR((iVar4 + 0x110)) + 0x1C)) : 0x6A)) == 0)
            param_2 = PS2_ADDR(func_0020B530((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u8 *)PS2_PTR(param_3), (u16 *)PS2_PTR(param_4)));
        else
            param_2 = param_2 + func_00207D80(*(u16 *)PS2_PTR(param_4)) * 0x20;
    }
    else {
        param_2 = param_2 + func_00207D80(*(u16 *)PS2_PTR(param_4)) * 0x20;
    }
    return param_2;
}

/* 0x0020C3B0, 0x120 bytes, matching. */
void func_0020C3B0(int param_1, int param_2, int param_3)
{
    int iVar2;
    u16 * puVar6;
    u32 uVar1;
    u32 uVar3;
    u32 uVar5;
    u32 uVar4;

    iVar2 = PS2_ADDR(func_001FF140(*(u16 *)PS2_PTR((param_3 + 0x54))));
    uVar1 = *(u32 *)PS2_PTR((param_3 + 0x5C));
    puVar6 = (u16 *)PS2_PTR((iVar2 + 0x30));
    uVar5 = 0;
    if (*(u16 *)PS2_PTR((iVar2 + 4)) != 0) {
        do {
            if ((uVar1 & 1 << uVar5) != 0) {
                uVar3 = func_00207D80(*puVar6);
                if ((*(u8 *)PS2_PTR((param_3 + 0x5B)) == 4) || (*(u8 *)(puVar6 + 4) == 4)) {
                    param_2 = param_2 + uVar3 * 0x20;
                }
                else {
                    uVar4 = 0;
                    if (uVar3 != 0) {
                        do {
                            func_0020AD40((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(param_2));
                            uVar4 = uVar4 + 1;
                            param_2 = param_2 + 0x20;
                        } while (uVar4 < uVar3);
                    }
                }
            }
            uVar5 = uVar5 + 1;
            puVar6 = (u16 *)func_001FF230((u8 *)puVar6);
        } while (uVar5 < *(u16 *)PS2_PTR((iVar2 + 4)));
    }
}

/* 0x0020C7E0, 0x240 bytes. */
void func_0020C7E0(int param_1, int param_2, int param_3)
{
    int bVar11;
    int cVar3;
    int cVar5;
    int iVar10;
    int iVar6;
    int iVar9;
    u16 * puVar12;
    int uVar1;
    u32 uVar13;
    u32 uVar2;
    int uVar4;
    u32 uVar7;
    u32 uVar8;

    iVar10 = (int)param_3;
    uVar1 = *(u16 *)PS2_PTR((iVar10 + 0x54));
    iVar6 = PS2_ADDR(func_001FF140(uVar1));
    uVar2 = *(u32 *)PS2_PTR((iVar10 + 0x5C));
    cVar3 = func_001FF100(uVar1, 1);
    if (cVar3 != 0) {
        uVar4 = func_001FF100(uVar1, 0);
        puVar12 = (u16 *)PS2_PTR((iVar6 + 0x30));
        uVar13 = 0;
        if (*(short *)PS2_PTR((iVar6 + 4)) != 0) {
            do {
                if ((uVar2 & 1 << (uVar13 & 0x1F)) != 0) {
                    uVar7 = func_001FF260(puVar12, cVar3);
                    uVar7 = uVar7 & 0xFF;
                    uVar8 = func_00207D80(*puVar12);
                    if (uVar7 - 1 < 2) {
                        cVar5 = func_001FF290(puVar12, uVar4);
                        if (cVar5 == 2) {
                            param_2 = param_2 + uVar8 * 0x20;
                        }
                        else {
                            iVar9 = PS2_ADDR(func_00207DA0(*puVar12));
                            uVar7 = 0;
                            if (uVar8 != 0) {
                                do {
                                    if (*(u8 *)PS2_PTR((iVar9 + uVar7)) < 4) {
                                        bVar11 = *(char *)(puVar12 + 4) +
                                                          *(u8 *)PS2_PTR((iVar9 + uVar7)) + *(char *)PS2_PTR((iVar10 + 0x5B)) + 1 & 3;
                                        func_002E18C0((unsigned char *)PS2_PTR(param_1), (float *)PS2_PTR(param_2), bVar11);
                                        func_002E18C0((unsigned char *)PS2_PTR(param_1), (float *)PS2_PTR(param_2), bVar11 + 2 & 3);
                                    }
                                    else {
                                        func_0020B410((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(param_2));
                                    }
                                    uVar7 = uVar7 + 1;
                                    param_2 = param_2 + 0x20;
                                } while (uVar7 < uVar8);
                            }
                        }
                    }
                    else if ((uVar7 == 4) || (uVar7 == 6)) {
                        param_2 = PS2_ADDR(func_0020B530((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u8 *)PS2_PTR(param_3), puVar12));
                    }
                    else {
                        param_2 = param_2 + uVar8 * 0x20;
                    }
                }
                uVar13 = uVar13 + 1;
                puVar12 = (u16 *)func_001FF230((u8 *)puVar12);
            } while (uVar13 < *(u16 *)PS2_PTR((iVar6 + 4)));
        }
    }
}

/* 0x0020CA20, 0x238 bytes. */
void func_0020CA20(int param_1, int param_2, int param_3)
{
    int bVar11;
    int cVar3;
    int cVar5;
    int iVar10;
    int iVar6;
    int iVar8;
    int lVar9;
    u16 * puVar13;
    int uVar1;
    u32 uVar12;
    u32 uVar14;
    u32 uVar2;
    int uVar4;
    u32 uVar7;

    iVar10 = (int)param_3;
    uVar1 = *(u16 *)PS2_PTR((iVar10 + 0x54));
    iVar6 = PS2_ADDR(func_001FF140(uVar1));
    uVar2 = *(u32 *)PS2_PTR((iVar10 + 0x5C));
    cVar3 = func_001FF100(uVar1, 1);
    if (cVar3 != 0) {
        uVar4 = func_001FF100(uVar1, 0);
        puVar13 = (u16 *)PS2_PTR((iVar6 + 0x30));
        uVar14 = 0;
        if (*(short *)PS2_PTR((iVar6 + 4)) != 0) {
            do {
                if ((uVar2 & 1 << (uVar14 & 0x1F)) != 0) {
                    cVar5 = func_001FF260(puVar13, cVar3);
                    uVar7 = func_00207D80(*puVar13);
                    if ((cVar5 == 2) ||
                          ((cVar5 == 1 && (lVar9 = func_001FF290(puVar13, uVar4), lVar9 == 0)))) {
                        iVar8 = PS2_ADDR(func_00207DA0(*puVar13));
                        uVar12 = 0;
                        if (uVar7 != 0) {
                            do {
                                if (*(u8 *)PS2_PTR((iVar8 + uVar12)) < 4) {
                                    bVar11 = *(char *)(puVar13 + 4) +
                                                      *(u8 *)PS2_PTR((iVar8 + uVar12)) + *(char *)PS2_PTR((iVar10 + 0x5B)) + 1 & 3;
                                    func_002E18C0((unsigned char *)PS2_PTR(param_1), (float *)PS2_PTR(param_2), bVar11);
                                    func_002E18C0((unsigned char *)PS2_PTR(param_1), (float *)PS2_PTR(param_2), bVar11 + 2 & 3);
                                }
                                else {
                                    func_0020B410((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(param_2));
                                }
                                uVar12 = uVar12 + 1;
                                param_2 = param_2 + 0x20;
                            } while (uVar12 < uVar7);
                        }
                    }
                    else if ((cVar5 == 4) || (cVar5 == 6)) {
                        param_2 = PS2_ADDR(func_0020B530((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(param_2), (u8 *)PS2_PTR(param_3), puVar13));
                    }
                    else {
                        param_2 = param_2 + uVar7 * 0x20;
                    }
                }
                uVar14 = uVar14 + 1;
                puVar13 = (u16 *)func_001FF230((u8 *)puVar13);
            } while (uVar14 < *(u16 *)PS2_PTR((iVar6 + 4)));
        }
    }
}

/* 0x0020CDC0, 0xC8 bytes, matching. */
void func_0020CDC0(int param_1, int param_2, int param_3)
{
    int iVar2;
    int iVar4;
    u32 uVar1;
    u32 uVar3;

    iVar2 = PS2_ADDR(func_001FF140(*(u16 *)PS2_PTR(((int)param_3 + 0x54))));
    uVar1 = *(u32 *)PS2_PTR(((int)param_3 + 0x5C));
    iVar4 = iVar2 + 0x30;
    uVar3 = 0;
    if (*(u16 *)PS2_PTR((iVar2 + 4)) != 0) {
        do {
            if ((uVar1 & 1 << uVar3) != 0) {
                param_2 = func_0020CC60(param_1, param_2, (unsigned char *)PS2_PTR(param_3), (unsigned char *)PS2_PTR(iVar4));
            }
            uVar3 = uVar3 + 1;
            iVar4 = PS2_ADDR(func_001FF230((u8 *)PS2_PTR(iVar4)));
        } while (uVar3 < *(u16 *)PS2_PTR((iVar2 + 4)));
    }
}

/* 0x0020D490, 0x128 bytes, matching. */
void func_0020D490(u8 *r, int param_2)
{
    int param_1 = PS2_ADDR(r);   /* (an object test of table 0x0040D270: called with a PC pointer) */
    int bVar1;
    int iVar4;
    int iVar5;
    int lVar2;
    u32 uVar3;

    iVar4 = g_700001D0 + param_2 * 0x70;
    bVar1 = (*(u8 *)PS2_PTR((iVar4 + 0x65)) & 0x20) != 0;
    if (bVar1)
        bVar1 = !((*(u8 *)PS2_PTR((iVar4 + 0x69)) & 2) != 0);
    if (bVar1) {
        iVar5 = (int)param_1;
        uVar3 = *(u8 *)PS2_PTR((iVar4 + 0x66));
        if (uVar3 == 5) {
            func_0020BDE0((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(g_700001D4 + (u32)*(u16 *)PS2_PTR((iVar4 + 0x56)) * 0x20), (u8 *)PS2_PTR(iVar4));
            uVar3 = *(u32 *)PS2_PTR((iVar5 + 0x18));
        }
        else {
            if (uVar3 == 0) {
                return;
            }
            func_0020AD40((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(g_700001D4 + (u32)*(u16 *)PS2_PTR((iVar4 + 0x56)) * 0x20));
            uVar3 = *(u32 *)PS2_PTR((iVar5 + 0x18));
        }
        if ((uVar3 & 0xF0) != 0) {
            if ((((uVar3 & 0x200) == 0) && ((*(u8 *)&g_70000708 & 2) != 0)) &&
                  (lVar2 = func_0020A710((u8 *)PS2_PTR(iVar5 + 0x20), (u8 *)PS2_PTR(iVar4)), lVar2 != 0)) {
                *(u32 *)PS2_PTR((iVar5 + 0x18)) = *(u32 *)PS2_PTR((iVar5 + 0x18)) | 0x200;
            }
            *(u8 *)&g_70000708 &= 0xFD;
        }
    }
}

/* 0x0020DA70, 0x158 bytes. */
void func_0020DA70(u8 *r, int param_2)
{
    int param_1 = PS2_ADDR(r);   /* (an object test of table 0x0040D270: called with a PC pointer) */
    int bVar1;
    int iVar3;
    int iVar4;
    int iVar5;
    u32 uVar2;

    iVar4 = g_700001D0 + param_2 * 0x70;
    bVar1 = false;
    if ((*(u8 *)PS2_PTR((iVar4 + 0x65)) & 0x80) != 0) {
        bVar1 = (*(u8 *)PS2_PTR((iVar4 + 0x69)) & 2) == 0;
    }
    if (bVar1) {
        iVar3 = g_700001D4 + (u32)*(u16 *)PS2_PTR((iVar4 + 0x56)) * 0x20;
        iVar5 = (int)param_1;
        if ((g_70000708 & 1) == 0) {
            if (*(char *)PS2_PTR((iVar4 + 0x66)) == 0) {
                return;
            }
            if (*(char *)PS2_PTR((iVar4 + 0x66)) == 5) {
                func_0020C3B0(param_1, iVar3, iVar4);
                uVar2 = *(u32 *)PS2_PTR((iVar5 + 0x18));
            }
            else {
                func_0020AD40((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(iVar3));
                uVar2 = *(u32 *)PS2_PTR((iVar5 + 0x18));
            }
            if ((uVar2 & 0xF0) == 0) {
                func_0020C4D0((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(iVar4));
            }
            uVar2 = *(u32 *)PS2_PTR((iVar5 + 0x18));
        }
        else {
            func_0020C4D0((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(iVar4));
            uVar2 = *(u32 *)PS2_PTR((iVar5 + 0x18));
        }
        if ((((uVar2 & 0xF0) != 0) && (*(int *)PS2_PTR((iVar5 + 8)) != 0)) && ((uVar2 & 0x200) == 0)) {
            *(u32 *)PS2_PTR((iVar5 + 0x18)) = uVar2 | 0x200;
            iVar3 = *(int *)PS2_PTR((iVar5 + 8));
            if (*(int *)PS2_PTR((iVar3 + 0x288)) == 0) {
                func_00247530((unsigned char *)PS2_PTR(iVar4), iVar5 + 0x20, iVar3, 0);
            }
            else {
                func_00247530((unsigned char *)PS2_PTR(iVar4), iVar5 + 0x20, iVar3, 2);
            }
        }
    }
}

/* 0x0020DD40, 0xB0 bytes. */
void func_0020DD40(u8 *r, int param_2)
{
    int param_1 = PS2_ADDR(r);   /* (an object test of table 0x0040D270: called with a PC pointer) */
    int bVar1;
    int iVar2;

    iVar2 = g_700001D0 + param_2 * 0x70;
    bVar1 = (*(u8 *)PS2_PTR((iVar2 + 0x65)) & 8) != 0;
    if (bVar1)
        bVar1 = !((*(u8 *)PS2_PTR((iVar2 + 0x69)) & 2) != 0);
    if (bVar1) {
        if (*(u8 *)PS2_PTR((iVar2 + 0x66)) == 5) {
            func_0020CE90((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(g_700001D4 + (u32)*(u16 *)PS2_PTR((iVar2 + 0x56)) * 0x20), (u8 *)PS2_PTR(iVar2));
        }
        else if ((u32)(*(u8 *)PS2_PTR((iVar2 + 0x66)) - 3) < 2) {
            func_0020AEA0((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(g_700001D4 + (u32)*(u16 *)PS2_PTR((iVar2 + 0x56)) * 0x20));
        }
    }
}

/* 0x0020E0D0, 0x68 bytes, matching. */
int func_0020E0D0(int param_1, int param_2)
{
    int bVar1;

    if ((param_1 >= 0x28 && param_1 < 0x45) || (param_1 >= 0x45 && param_1 < 0x62)) {
        bVar1 = true;
    }
    else if (param_1 >= 0x62 && param_1 < 0xB6) {
        bVar1 = param_2 == 0;
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}
/* 0x0020E230, 0xE0 bytes, matching. */
int func_0020E230(int param_1)
{
    u16 off;
    int v;

    if (param_1 < 4)
        off = 0;
    else if (param_1 < 7)
        off = 1;
    else if (param_1 < 0xE)
        off = 2;
    else if (param_1 < 0x1A)
        off = 3;
    else if ((u32)(param_1 - 0x1A) < 2)
        off = 9;
    else {
        if (param_1 >= 0x20 && param_1 < 0x41)
            return *(u16 *)(g_0040D250 + param_1 * 2);
        if (param_1 == 0x41)
            return 0x24E;
        if (param_1 == 0x42)
            v = 0x24F;
        else
            v = 0x252;
        return v;
    }
    return (u16)(param_1 + off);
}
/* 0x0020E310, 0x128 bytes, matching. */
int func_0020E310(int param_1)
{
    u16 off;
    int v;

    if (param_1 < 5)
        off = 0;
    else if (param_1 < 9)
        off = 1;
    else if (param_1 < 0x11)
        off = 2;
    else if (param_1 < 0x23)
        off = 3;
    else if ((u32)(param_1 - 0x23) < 2)
        off = 9;
    else {
        if (param_1 >= 0x28 && param_1 < 0x239)
            return *(u8 *)PS2_PTR((*(u32 *)g_005BA6A0 + param_1 * 0x2C + 6)) + 4;
        if (param_1 >= 0x1A4 && param_1 < 0x1B4)
            return *(int *)PS2_PTR(PS2_ADDR(func_0019FBA0(param_1 - 0x1A4)) + 0x18) + 4;
        if (param_1 == 0x24E)
            return 0x41;
        if (param_1 == 0x24F)
            v = 0x42;
        else
            v = 0x43;
        return v;
    }
    return (u16)(param_1 - off);
}
/* Entry `i` of model file `f` (a PS2 address): the offset list after its first word. */
#ifdef SW2E_PC
#define FILE_ENTRY_0020E7B0(f, i) (*(int *)PS2_PTR((f) + (i) * 4 + 4))
#else
#define FILE_ENTRY_0020E7B0(f, i) (*(int *)((u8 *)((i) * 4) + (f) + 4))
#endif

/* 0x0020E7B0, 0xFC bytes, matching. */
#ifdef SW2E_PC
#define MODEL_FILE_0020E7B0(k) (*(u32 *)PS2_MEM(0x0073C484 + (k) * 4))
#else
extern u32 g_0073C484[];       /* the model files (PS2 addresses) */
#define MODEL_FILE_0020E7B0(k) g_0073C484[k]
#endif
int func_0020E7B0(void)
{
    int f = 0;

    if (func_0032E7B0() != 0)
        return *(u32 *)(g_0073C78C + 0x1C);
    if (g_0045D3E0 == 0) {
        if (*(int *)g_0073C78C < 0xB6)
            f = MODEL_FILE_0020E7B0(*(int *)g_0073C78C);
        if (f == 0)
            return 0;
        return f + FILE_ENTRY_0020E7B0(f, g_0073C78C[0xC]);
    }
    else if (g_0045D3E0 == 1) {
        if (*(int *)(g_0073C78C + 0x4) < 0xB6)
            f = MODEL_FILE_0020E7B0(*(int *)(g_0073C78C + 0x4));
        if (f == 0)
            return 0;
        return f + FILE_ENTRY_0020E7B0(f, g_0073C78C[0xD]);
    }
    return 0;
}

/* 0x0020EDA0, 0xA4 bytes, matching. */
int func_0020EDA0(int param_1, int param_2)
{
    int uVar1;
    u32 uVar2;

    uVar2 = g_0045D42C + 0x3F & 0xFFFFFFC0;
    g_0045D42C = uVar2;
    uVar1 = func_00102680(1, param_1);
    func_001026D0(1, param_1, (void *)PS2_PTR(uVar2), param_2, uVar1, 0, (char *)g_00429AC0, 0x355);
    g_0045D42C = g_0045D42C + ((int)uVar1 + 0x7ffU & 0xFFFFF800);
    return uVar2;
}

/* 0x0020EE50, 0x70 bytes, matching. */
void func_0020EE50(void)
{
    int iVar3;
    int iVar2;
    int lVar1;

    iVar2 = 0;
    iVar3 = g_0045D428 - g_0045D424;
    do {
        lVar1 = func_0020DFE0(iVar2);
        if (lVar1 != 0) {
            func_0020E9D0(iVar2);
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0xB6);
    func_00118850((u8 *)PS2_PTR(g_0045D424), iVar3);
    g_0045D42C = g_0045D424;
}

/* 0x0020FEF0, 0x6C bytes, matching. */
void func_0020FEF0(int param_1)
{
    u8 *v = g_0073DA20_v[param_1];
    u8 *buf = (u8 *)PS2_PTR(((u32 *)(v + 8))[g_70000150]);

    *(unsigned long long *)(buf + 0x1848) = func_00104E70((u8 *)PS2_PTR(*(u32 *)g_0073DA18), 0x1320, 0x3FFC, 1);
}

/* 0x002128B0, 0x58 bytes. */
void func_002128B0(int param_1, int param_2)
{
    int iVar1;

    *(u8 *)PS2_PTR((param_1 * 0x290 + 0x73DCA1)) = 0xFF;
    iVar1 = *(int *)PS2_PTR((param_2 * 4 + param_1 * 0x290 + 0x73DA28));
    *(unsigned long long *)PS2_PTR((iVar1 + 0xC1A0)) = 0x3F80000000000000;
    *(unsigned long long *)PS2_PTR((iVar1 + 0xC1F0)) = 0x3F80000000000000;
}

/* 0x002129B0, 0x248 bytes. */
void func_002129B0(int param_1)
{
    int iVar1;
    int iVar3;
    int iVar4;
    int iVar5;
    unsigned long long * puVar2;
    unsigned long long * puVar6;

    puVar2 = (unsigned long long *)PS2_PTR((param_1 * 0x290 + 0x73DA20));
    iVar5 = 0;
    *(u8 *)PS2_PTR((param_1 * 0x290 + 0x73DC9E)) = 0;
    puVar6 = puVar2;
    do {
        iVar1 = *(int *)(puVar6 + 1);
        func_001050B0((u8 *)PS2_PTR(iVar1));
        *(unsigned long long *)PS2_PTR((iVar1 + 0x10)) = 0x32001;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x18)) = 0x48;
        func_001053E0((u8 *)PS2_PTR(iVar1 + 0x20));
        iVar4 = 0;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x38)) = 0x3F80000000000000;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x40)) = 0;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x48)) = 0;
        iVar3 = iVar1;
        do {
            func_00105D10((u8 *)PS2_PTR(iVar3 + 0x50));
            iVar4 = iVar4 + 1;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x68)) = 0x3F80000000000000;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x78)) = 0x3F80000000000000;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x70)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x80)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x88)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x90)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x98)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0xA0)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0xA8)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0xB0)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0xB8)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0xC0)) = 0;
            iVar3 = iVar3 + 0x80;
        } while (iVar4 < 5);
        func_001050B0((u8 *)PS2_PTR(iVar1 + 0x2D0));
        *(unsigned long long *)PS2_PTR((iVar1 + 0x2E0)) = 0;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x2E8)) = 0x41;
        func_001050B0((u8 *)PS2_PTR(iVar1 + 0x2F0));
        iVar4 = 0;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x300)) = 0x7000D;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x308)) = 0x48;
        iVar3 = iVar1;
        do {
            func_001050B0((u8 *)PS2_PTR(iVar3 + 0x310));
            *(unsigned long long *)PS2_PTR((iVar3 + 800)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x328)) = 9;
            func_001057F0((u8 *)PS2_PTR(iVar3 + 0x330), *puVar2, 1);
            *(unsigned long long *)PS2_PTR((iVar3 + 0x350)) = 0x3F80000000000000;
            iVar4 = iVar4 + 1;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x358)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x360)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x370)) = 0;
            iVar3 = iVar3 + 0x70;
        } while (iVar4 < 0x30);
        func_001050B0((u8 *)PS2_PTR(iVar1 + 0x1810));
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1820)) = 0;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1828)) = 9;
        func_001057F0((u8 *)PS2_PTR(iVar1 + 0x1830), *puVar2, 1);
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1850)) = 0x3F80000080808080;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1858)) = 0;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1860)) = 0;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1870)) = 0;
        func_001050B0((u8 *)PS2_PTR(iVar1 + 0x1880));
        iVar5 = iVar5 + 1;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1890)) = 0x5000D;
        *(unsigned long long *)PS2_PTR((iVar1 + 0x1898)) = 0x48;
        puVar6 = (unsigned long long *)PS2_PTR(((int)PS2_ADDR(puVar6) + 4));
    } while (iVar5 < 2);
}

/* 0x00214E00, 0x48 bytes. */
void func_00214E00(int param_1)
{
    func_00214040(0);
    if ((*(u32 *)g_00669F60 & 2) != 0) {
        func_00214040(1);
    }
}

/* 0x00213F90, 0xAC bytes. Frees both players' draw list buffers (0x0073DA20 + p * 0x290: +0
 * the in-use doubleword, +8 / +0xC the two buffers), then 0x0020FEB0. */
void func_00213F90(void)
{
    int p, k;

    for (p = 0; p < 2; p++) {
        u8 *v = (u8 *)PS2_PTR(0x0073DA20 + p * 0x290);

        if (*(unsigned long long *)v == 0)
            continue;
        for (k = 0; k < 2; k++) {
            func_00102EC0((u8 *)PS2_PTR(*(u32 *)(v + 8 + k * 4)));
            *(u32 *)(v + 8 + k * 4) = 0;
        }
        *(unsigned long long *)v = 0;
    }
    func_0020FEB0();
}

/* 0x00214E50, 0xEC bytes. Closes player `p`'s draw list of this buffer (0x0073DA20 + p * 0x290:
 * +8 the buffers, +0x268 entries used, +0x26C last count per buffer): 0x0020FEF0, the entries
 * left from last time emptied (0x50 bytes, two words at +0x2320), the count kept, then sent
 * (0x00104F60) unless bit 2 of +0x283 holds it. */
void func_00214E50(int p)
{
    u8 *v = g_0073DA20_v[p];
    u8 *buf = (u8 *)PS2_PTR(((u32 *)(v + 8))[g_70000150]);
    int k;

    func_0020FEF0(p);
    for (k = *(int *)(v + 0x268); k < *(int *)(v + g_70000150 * 4 + 0x26C); k++) {
        *(unsigned long long *)(buf + k * 0x50 + 0x2320) = 0;
        *(unsigned long long *)(buf + k * 0x50 + 0x2330) = 0;
    }
    ((int *)(v + 0x26C))[g_70000150] = *(int *)(v + 0x268);
    if (((UBits8 *)(v + 0x283))->f2 == 0)
        func_00104F60(buf, 0xC220, 1);
}

/* 0x00215480, 0x98 bytes, matching. */
int func_00215480(int param_1)
{
    int bVar1;
    int bVar2;
    int iVar4;
    int * piVar3;
    int t = g_0045D2F0;

    if (param_1 == 0 || (bVar1 = *(u8 *)PS2_PTR(param_1)) < 0 || 0x1F < bVar1 ||
          (bVar2 = ((u8 *)PS2_PTR(param_1))[1]) < 0 || bVar2 >= 0x20) {
        piVar3 = (int *)0;
    }
    else {
        piVar3 = PS2_LOADP(int *, PS2_PTR((*(int *)PS2_PTR((t + 4)) + ((u32)bVar1 + (u32)bVar2 * 0x20) * 4)));
    }
    if (piVar3 == (int *)0) {
        iVar4 = 0;
    }
    else if (*(u8 *)PS2_PTR((*piVar3 + 8)) == 0xFF) {
        iVar4 = 0;
    }
    else {
        iVar4 = t + (u32)*(u8 *)PS2_PTR((*piVar3 + 8)) * 4 + 0x10;
    }
    return iVar4;
}

/* 0x00215550, 0x110 bytes. */
int func_00215550(int param_1, int param_2)
{
    int iVar2;
    u8 * pbVar5;
    int uVar1;
    u32 uVar3;
    int uVar4;

    pbVar5 = (u8 *)0;
    uVar4 = 0xFFF;
    uVar3 = 0;
    if (*(char *)PS2_PTR((param_1 + 0x55)) != 0) {
        iVar2 = param_1;
        do {
            *(u16 *)PS2_PTR(((int)param_2 + 6)) =
                      *(u16 *)PS2_PTR((*(int *)PS2_PTR((*(int *)PS2_PTR((param_1 + 0x50)) + (u32)*(u8 *)PS2_PTR((iVar2 + 0x10)) * 0x88)) + 4));
            uVar1 = func_0018F650((u8 *)PS2_PTR(param_1), (void *)PS2_PTR(param_2));
            if (uVar1 < uVar4) {
                pbVar5 = (u8 *)PS2_PTR((iVar2 + 0x10));
                uVar4 = uVar1;
            }
            uVar3 = uVar3 + 1;
            iVar2 = iVar2 + 4;
        } while (uVar3 < *(u8 *)PS2_PTR((param_1 + 0x55)));
    }
    if (pbVar5 != (u8 *)0) {
        *(u16 *)PS2_PTR(((int)param_2 + 6)) =
                  *(u16 *)PS2_PTR((*(int *)PS2_PTR((*(int *)PS2_PTR((param_1 + 0x50)) + (u32)*pbVar5 * 0x88)) + 4));
    }
    return pbVar5 != (u8 *)0;
}

/* 0x00215660, 0x124 bytes. */
int func_00215660(int param_1, int param_2, int param_3)
{
    int iVar2;
    u8 * pbVar4;
    int uVar1;
    u32 uVar3;
    int uVar5;

    uVar5 = 0xFFF;
    pbVar4 = (u8 *)0;
    uVar3 = 0;
    if (*(char *)PS2_PTR((param_1 + 0x55)) != 0) {
        iVar2 = param_1;
        do {
            if (param_3 == *(char *)PS2_PTR((iVar2 + 0x11))) {
                *(u16 *)PS2_PTR(((int)param_2 + 6)) =
                          *(u16 *)PS2_PTR((*(int *)PS2_PTR((*(int *)PS2_PTR((param_1 + 0x50)) + (u32)*(u8 *)PS2_PTR((iVar2 + 0x10)) * 0x88)) + 4));
                uVar1 = func_0018F650((u8 *)PS2_PTR(param_1), (void *)PS2_PTR(param_2));
                if (uVar1 < uVar5) {
                    pbVar4 = (u8 *)PS2_PTR((iVar2 + 0x10));
                    uVar5 = uVar1;
                }
            }
            uVar3 = uVar3 + 1;
            iVar2 = iVar2 + 4;
        } while (uVar3 < *(u8 *)PS2_PTR((param_1 + 0x55)));
    }
    if (pbVar4 != (u8 *)0) {
        *(u16 *)PS2_PTR(((int)param_2 + 6)) =
                  *(u16 *)PS2_PTR((*(int *)PS2_PTR((*(int *)PS2_PTR((param_1 + 0x50)) + (u32)*pbVar4 * 0x88)) + 4));
    }
    return pbVar4 != (u8 *)0;
}

/* 0x00216D60, 0x84 bytes, matching. */
void func_00216D60(void)
{
    u32 uVar2;
    u32 * puVar1;

    if (*(int *)g_0045D460 != 0) {
        func_00103000(1);
        if (*(u32 *)g_0073DF80 != 0) {
            uVar2 = 0;
            puVar1 = (u32 *)g_0073DF80;
            do {
                func_00102EC0((u8 *)PS2_PTR(*puVar1));
                uVar2 = uVar2 + 1;
                *puVar1 = 0;
                puVar1 = puVar1 + 1;
            } while (uVar2 < 6);
            *(int *)g_0045D460 = 0;
        }
        else {
            func_00102EC0((u8 *)PS2_PTR(*(int *)g_0045D460));
            *(int *)g_0045D460 = 0;
        }
    }
}

/* 0x00217E80, 0xB4 bytes. */
void func_00217E80(int param_1)
{
    int lVar1;
    u32 uVar3;
    u32 * puVar2;

    g_0045D488 = param_1;
    lVar1 = *(int *)PS2_PTR(param_1 * 0x70 + *(int *)g_0045D460 + 0xA0);
    *(u32 *)(g_00669FA4) = lVar1;
    g_0045D48C = lVar1;
    uVar3 = 0;
    puVar2 = (u32 *)g_00740430;
    do {
        *puVar2 = 1;
        uVar3 = uVar3 + 5;
        puVar2[1] = 1;
        puVar2[2] = 1;
        puVar2[3] = 1;
        puVar2[4] = 1;
        puVar2 = puVar2 + 5;
    } while (uVar3 < 10);
    func_00215790();
    if (g_0045D48C - 2U < 2) {
        func_002E6A60(1);
    }
    else {
        lVar1 = func_002E6A50();
        if (lVar1 != 0) {
            func_002E6A60(0);
        }
    }
}

/* 0x002184D0, 0xD4 bytes. */
int func_002184D0(int param_1, int param_2)
{
    int iVar1;

    if (((param_1 < 0) || (5 < param_1)) || (9 < param_2)) {
        iVar1 = (int)PS2_ADDR(g_0073EDB0);
    }
    else {
        if ((((*(u32 *)g_00669F60 & 0x100000) == 0) && (*(u32 *)g_0045D470 != 2)) &&
              (*(int *)PS2_PTR((*(u32 *)g_0045D470 * 4 + 0x45D480)) < 3)) {
            if (*(u32 *)g_0045D470 == 0) {
                param_2 = *(int *)(g_0040DAC0 + param_2 * 4);
            }
            else {
                param_2 = *(int *)((g_0040DAC0 + 0x30) + param_2 * 4);
            }
        }
        iVar1 = param_2 * 0x10 + (int)param_1 * 0x1E0 + 0x73E270;
    }
    return iVar1;
}
/* MISSING ['0x45d470'] */

/* 0x002185B0, 0xBC bytes. */
int func_002185B0(int param_1, int param_2)
{
    int iVar1;

    if ((param_1 == 7) && (param_2 < 10)) {
        if ((*(u32 *)g_00669F60 & 0x100000) == 0) {
            u32 m = *(u32 *)g_0045D470;

            if (m != 2) {
                if (g_0045D480[m] < 3) {
                    if (m == 0)
                        param_2 = *(int *)(g_0040DAC0 + param_2 * 4);
                    else
                        param_2 = g_0040DAF0[param_2];
                }
            }
        }
        iVar1 = (int)PS2_ADDR(g_0073E1F0 + param_2 * 4);
    }
    else {
        iVar1 = (int)PS2_ADDR(g_0073E1F0);
    }
    return iVar1;
}
/* MISSING ['0x45d470'] */

/* 0x00218670, 0x68 bytes. */
void func_00218670(int param_1, int param_2, int param_3, int param_4)
{
    int iVar1;
    int iVar2;

    if (param_2 < 2) {
        iVar1 = *(u32 *)g_0045D460 + (int)param_2 * 0x70 + 0xA0;
    }
    else {
        iVar1 = 0;
    }
    if (param_3 < 3) {
        iVar2 = *(u32 *)g_0045D460 + (int)param_3 * 0x40 + 0x180;
    }
    else {
        iVar2 = 0;
    }
    func_00215850(param_1, iVar1, iVar2, param_4);
}
/* MISSING ['0x45d460'] */

/* 0x002186E0, 0x2C bytes, matching. */
void func_002186E0(u32 *param_1, u32 *param_2, u32 *param_3, u32 *param_4)
{
    float *t = (float *)g_0073F350;

    *(float *)param_1 = t[0];
    *(float *)param_2 = t[1];
    *(float *)param_3 = t[2];
    *(float *)param_4 = t[3];
}
/* MISSING ['0x73f350', '0x73f354', '0x73f358', '0x73f35c'] */

/* 0x00218FB0, 0x70 bytes, matching. */
void func_00218FB0(int param_1)
{
    u32 * puVar1;

    if (param_1 != 0) {
        puVar1 = (u32 *)PS2_PTR(param_1);
        puVar1[4] = 7;
        if (puVar1[0x12] != 0) {
            func_00240640(*(u8 *)PS2_PTR((puVar1[0x12] + 0x14E)), (u8 *)PS2_PTR(param_1));
        }
        puVar1[3] = 0;
        if (g_0045D490 >= *puVar1) {
            g_0045D490 = *puVar1;
        }
        g_0045CDAC = g_0045CDAC + 1;
    }
}

/* 0x0021A3B0, 0x44 bytes, matching. */
int func_0021A3B0(int param_1, int param_2)
{
    int uVar1;

    uVar1 = 0;
    if (param_1 < 7) {
#ifdef SW2E_PC
        uVar1 = func_00219020(param_2 ? (u8 *)PS2_PTR(param_2) : 0, 0, 0, (u8 *)PS2_PTR(param_1 * 0x80 + 0x40DB50), param_1);
#else
        uVar1 = func_00219020((u8 *)param_2, 0, 0, g_0040DB50 + param_1 * 0x80, param_1);
#endif
    }
    return uVar1;
}

/* 0x0021A400, 0x3C bytes, matching. */
int func_0021A400(int param_1, int param_2, int param_3)
{
    int uVar1;

    uVar1 = 0;
    if (param_1 < 7) {
#ifdef SW2E_PC
        uVar1 = func_00219020(0, param_2 ? (u8 *)PS2_PTR(param_2) : 0, param_3, (u8 *)PS2_PTR(param_1 * 0x80 + 0x40DB50), param_1);
#else
        uVar1 = func_00219020(0, (u8 *)param_2, param_3, g_0040DB50 + param_1 * 0x80, param_1);
#endif
    }
    return uVar1;
}

/* 0x0021A440, 0x54 bytes, matching. */
void func_0021A440(void)
{
    u32 uVar2;
    int iVar1;

    uVar2 = 0;
    iVar1 = (int)PS2_ADDR(g_00740530);
    do {
        if (*(int *)PS2_PTR((iVar1 + 0xC)) != 0) {
            func_00219680((u8 *)PS2_PTR(iVar1));
        }
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 0x1D00;
    } while (uVar2 < 4);
}

/* 0x0021A640, 0xD4 bytes, matching. */
int func_0021A640(int param_1)
{
    int iVar1;
    int lVar3;
    int uVar2;
    int uVar4;

    iVar1 = PS2_ADDR(func_0021A630());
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
        return uVar4;
    case 6:
        if ((*(int *)PS2_PTR((iVar1 + 0x1654)) == 0) && (lVar3 = func_002F3E70(uVar2), lVar3 != 0)) {
            uVar4 = 0;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 7:
        uVar4 = 2;
        break;
    }
    return uVar4;
}

/* 0x00228E70, 0x1D8 bytes. */
void func_00228E70(void)
{
    int iVar2;
    unsigned long long * puVar1;
    u32 uVar3;

    uVar3 = 0;
    g_0045D4A0 = 0;
    g_0045CDB8 = 2;
    iVar2 = (int)PS2_ADDR(g_00749D40);
    do {
        func_00118850((u8 *)PS2_PTR(iVar2), 0x160);
        *(u32 *)PS2_PTR((iVar2 + 4)) = uVar3;
        *(u32 *)PS2_PTR((iVar2 + 0x3C)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x40)) = 0x1000000000008001;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x48)) = 0xE;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xD0)) = 0x1000000000008001;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xD8)) = 0xE;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x60)) = 0x30AB400000008002;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x68)) = 0x413;
        uVar3 = uVar3 + 1;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xF0)) = 0x30AB400000008002;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xF8)) = 0x413;
        iVar2 = iVar2 + 0x160;
    } while (uVar3 < 2);
    uVar3 = 0;
    puVar1 = (unsigned long long *)g_00749C80;
    do {
        *puVar1 = 0x50AF400000008001;
        uVar3 = uVar3 + 1;
        puVar1[1] = 0x43431;
        *(u32 *)(puVar1 + 2) = 0x80;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x14)) = 0x94;
        *(u32 *)(puVar1 + 3) = 0x80;
        *(u32 *)(puVar1 + 4) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x24)) = 0;
        *(u32 *)(puVar1 + 5) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x2C)) = 0;
        *(u32 *)(puVar1 + 8) = 0x1FF0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x44)) = 0xFF0;
        *(u32 *)(puVar1 + 9) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x4C)) = 0;
        *(u32 *)(puVar1 + 7) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x3C)) = 0;
        *(u32 *)(puVar1 + 0xB) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x5C)) = 0;
        puVar1 = puVar1 + 0xC;
    } while (uVar3 < 2);
    uVar3 = 0;
    puVar1 = (unsigned long long *)g_00749BC0;
    iVar2 = (int)PS2_ADDR(g_00749C80);
    do {
        *puVar1 = 0x50AF400000008001;
        uVar3 = uVar3 + 1;
        puVar1[1] = 0x43431;
        *(u32 *)(puVar1 + 2) = 0xC0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x14)) = 0xC0;
        *(u32 *)(puVar1 + 3) = 0xC0;
        *(u32 *)(puVar1 + 4) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x24)) = 0;
        *(u32 *)(puVar1 + 5) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x2C)) = 0;
        *(u32 *)(puVar1 + 9) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x4C)) = 0;
        *(u32 *)(puVar1 + 7) = 0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x3C)) = 0;
        *(u32 *)PS2_PTR((iVar2 + 0x40)) = 0x1FF0;
        *(u32 *)(puVar1 + 0xB) = 0;
        *(u32 *)PS2_PTR((iVar2 + 0x44)) = 0xFF0;
        *(u32 *)PS2_PTR(((int)PS2_ADDR(puVar1) + 0x5C)) = 0;
        iVar2 = iVar2 + 0x60;
        puVar1 = puVar1 + 0xC;
    } while (uVar3 < 2);
    g_0045D4A4 = 0;
    g_0045CDBC = 3;
    g_0045D4A8 = 0;
}

/* 0x00229050, 0x8C bytes, matching. */
int func_00229050(int param_1)
{
    int uVar1;
    u32 uVar3;
    int * piVar2;

    uVar1 = 0;
    if ((param_1 < 0x1F) && ((*(u32 *)g_00669F60 & 2) == 0)) {
        uVar3 = 0;
        piVar2 = (int *)g_00749D40;
        do {
            if ((*piVar2 != 0) && (param_1 == piVar2[0xD])) break;
            uVar3 = uVar3 + 1;
            piVar2 = piVar2 + 0x58;
        } while (uVar3 < 2);
        if (uVar3 >= 2) {
            uVar1 = func_00228580(param_1, PS2_ADDR(g_0040DF60 + param_1 * 0x40));
        }
    }
    return uVar1;
}

/* 0x002290E0, 0x54 bytes, matching. */
void func_002290E0(void)
{
    u32 uVar2;
    int * piVar1;

    uVar2 = 0;
    piVar1 = (int *)g_00749D40;
    do {
        if (*piVar1 != 0) {
            func_002287F0(PS2_ADDR(piVar1));
        }
        uVar2 = uVar2 + 1;
        piVar1 = piVar1 + 0x58;
    } while (uVar2 < 2);
}

/* 0x002292F0, 0x48 bytes, matching. */
int func_002292F0(int param_1)
{
    u32 uVar1;
    u32 uVar3;
    int * piVar2;

    uVar1 = 0;
    uVar3 = 0;
    piVar2 = (int *)g_00749D40;
    do {
        if ((*piVar2 != 0) && (param_1 == piVar2[0xD])) {
            uVar1 = 1;
        }
        uVar3 = uVar3 + 1;
        piVar2 = piVar2 + 0x58;
    } while (uVar3 < 2);
    return uVar1;
}

/* 0x00229FC0, 0x38 bytes, matching. */
void func_00229FC0(int param_1, int param_2, int param_3)
{
    u32 uVar1;

    *(int *)PS2_PTR((param_1 + 4)) = (int)param_2;
    *(float *)PS2_PTR((param_1 + 8)) = func_0022C950((float *)PS2_PTR(param_2), (float *)PS2_PTR(param_3));
    *(u32 *)PS2_PTR((param_1 + 0xC)) = 0;
}

/* 0x0022B820, 0x68 bytes. */
int func_0022B820(int param_1, int *param_2)
{
    int iVar3;
    u32 uVar1;
    u32 uVar2;

    iVar3 = 0;
    uVar2 = 0;
    do {
        uVar1 = (u32)*(u8 *)PS2_PTR((param_1 + uVar2));
        if (uVar1 != 0) {
            for (; (uVar1 & 1) == 0; uVar1 = uVar1 >> 1) {
                iVar3 = iVar3 + 1;
            }
            *param_2 = iVar3;
            return 1;
        }
        iVar3 = iVar3 + 8;
        uVar2 = uVar2 + 1;
    } while (uVar2 < 0x50);
    return 0;
}

/* 0x0022CC20, 0x44 bytes. */
int func_0022CC20(int param_1, char *param_2, char *param_3, int param_4)
{
    /* the direction tables are ints (dx at 0x00424EF0, dy at 0x00424F10) */
    *param_2 = *(u8 *)param_3 + ((int *)g_00424EF0)[param_4];
    param_2[1] = *(u8 *)(param_3 + 1) + ((int *)g_00424F10)[param_4];
    return 1;
}

/* 0x0022D550, 0x38 bytes, matching. */
void func_0022D550(int param_1)
{
    *(u32 *)(g_0074A000) = 0xFFFFFFFF;
    *(u32 *)(g_0074A000 + 0x4) = 0xFFFFFFFF;
    *(u32 *)(g_0074A000 + 0x8) = param_1;
    *(u32 *)(g_0074A000 + 0xC) = 0;
    *(u32 *)(g_0074A000 + 0x10) = 0;
    *(u8 *)(g_0074A000 + 0x14) = 0;
}

/* 0x0022D740, 0x30 bytes, matching. */
int func_0022D740(u8 *param_1, int param_2)
{
    func_0022D590(*(u32 *)(param_1 + 8));
    return param_2 == 0;
}

/* 0x0022DBB0, 0x28 bytes, matching. */
int func_0022DBB0(void)
{
    return *(u32 *)(g_0074A140 + *(u32 *)g_0074A008 * 0x14 + 0x10);
}

/* 0x0022DC40, 0x28 bytes, matching. */
int func_0022DC40(void)
{
    return *(u32 *)(g_0074A140 + *(u32 *)g_0074A008 * 0x14 + 0x8);
}

/* 0x0022DC70, 0x28 bytes, matching. */
int func_0022DC70(void)
{
    return *(u32 *)(g_0074A140 + *(u32 *)g_0074A008 * 0x14 + 0xC);
}

/* 0x0022DCA0, 0x28 bytes, matching. */
int func_0022DCA0(void)
{
    return *(u32 *)(g_0074A140 + *(u32 *)g_0074A008 * 0x14);
}

/* 0x0022DCD0, 0x7C bytes, matching. */
int func_0022DCD0(void)
{
#ifdef SW2E_PC
    u32 uVar1;

    if (*(u32 *)g_0074A000 == 1) {
        func_0022D910(PS2_ADDR(g_0074A000));
    }
    else if (*(u32 *)g_0074A000 == 0) {
        func_0022D9C0((unsigned int *)(g_0074A000));
    }
    uVar1 = 1;
    if ((*(u32 *)g_0074A000 != 2) && (*(u32 *)g_0074A000 != -1)) {
        uVar1 = 0;
    }
    return uVar1;
#else
    u32 *s = (u32 *)g_0074A000_s;
    u32 v;
    u32 r;

    switch (g_0074A000_s[0].w[0]) {
    case 0:
        func_0022D9C0(s);
        break;
    case 1:
        func_0022D910((int)s);
        break;
    }
    v = *s;
    r = 1;
    if (v != 2 && v != -1)
        r = 0;
    return r;
#endif
}

/* 0x0022DD80, 0x34 bytes, matching. */
void func_0022DD80(int param_1, int param_2)
{
    int iVar1;

    iVar1 = *(u32 *)g_0074A008;
    *(u32 *)(g_0074A0A0 + iVar1 * 0x98 + 0x14) = param_1;
    *(u32 *)(g_0074A0A0 + iVar1 * 0x98 + 0x10) = param_2;
}

/* 0x0022DDC0, 0x34 bytes, matching. */
void func_0022DDC0(int param_1, int param_2)
{
    int iVar1;

    iVar1 = *(u32 *)g_0074A008;
    *(u32 *)(g_0074A0A0 + iVar1 * 0x98 + 0x4) = param_1;
    *(u32 *)(g_0074A0A0 + iVar1 * 0x98 + 0xC) = param_2;
}

/* 0x0022DE00, 0x48 bytes, matching. */
void func_0022DE00(int param_1, const char *param_2)
{
    int iVar1;

    iVar1 = *(u32 *)g_0074A008;
    *(u32 *)(g_0074A0A0 + iVar1 * 0x98) = param_1;
    func_00120928(g_0074A0A0 + iVar1 * 0x98 + 0x18, param_2);
}

/* 0x0022DE80, 0x34 bytes, matching. */
void func_0022DE80(void)
{
    func_00141348();
    func_0022D5D0(0);
    func_0022D590(0);
    func_0022D550(0);
}

/* 0x00236D90, 0x38 bytes, matching. */
void func_00236D90(int param_1)
{
    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((param_1 + 0x7D)) = 2;
    func_00204D00((u8 *)PS2_PTR(param_1), 1);
}

/* 0x00236DD0, 0xFC bytes. */
void func_00236DD0(int param_1)
{
    int iVar6;
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;
    int uVar5;

    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((param_1 + 0x7D)) = 1;
    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFFFFFFE;
    iVar6 = *(int *)PS2_PTR((param_1 + 0x14));
    *(u32 *)PS2_PTR((iVar6 + 0x13C)) = 0;
    uVar4 = g_700000CC;
    uVar3 = g_700000C8;
    uVar2 = g_700000C4;
    *(u32 *)PS2_PTR((iVar6 + 0x1D0)) = g_700000C0;
    *(u32 *)PS2_PTR((iVar6 + 0x1D4)) = uVar2;
    *(u32 *)PS2_PTR((iVar6 + 0x1D8)) = uVar3;
    *(u32 *)PS2_PTR((iVar6 + 0x1DC)) = uVar4;
    func_00204C50((u8 *)PS2_PTR(param_1));
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    iVar6 = (g_7000015C >> 0x10 & 7) * 8 + 0x50;
    if (iVar6 == 0) {
        *(u16 *)PS2_PTR((param_1 + 0x78)) = 0;
    }
    else {
        uVar1 = (u32)(iVar6 * 0x32) / 0x3C;
        uVar5 = (u16)uVar1;
        if (uVar1 == 0) {
            uVar5 = 1;
        }
        *(u16 *)PS2_PTR((param_1 + 0x78)) = uVar5;
    }
}

/* 0x002374B0, 0x94 bytes. */
void func_002374B0(int param_1, u8 *param_2)
{
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    if (((g_7000015C >> 0x10) % 100 < (u32)*param_2) ||
          (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039,
          (g_7000015C >> 0x10) % 100 < (u32)param_2[1])) {
        func_0027AEF0((u8 *)PS2_PTR(param_1), 0x1C);
    }
    else {
        func_0027AEF0((u8 *)PS2_PTR(param_1), 0x1B);
    }
}

/* 0x002377C0, 0x38 bytes, matching. */
void func_002377C0(int param_1)
{
    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((param_1 + 0x7D)) = 2;
    func_002AFF50((u8 *)PS2_PTR(param_1), 8);
}

/* 0x00237B10, 0x34 bytes, matching. */
void func_00237B10(int param_1)
{
    int lVar1;

    lVar1 = func_00237800((u8 *)PS2_PTR(param_1));
    if (lVar1 == 0) {
        func_00204BB0((u8 *)PS2_PTR(param_1));
    }
}

/* 0x00237DE0, 0xAC bytes. */
void func_00237DE0(int param_1)
{
    int cVar1;
    int lVar2;

    lVar2 = func_00237D00((u8 *)PS2_PTR(param_1));
    if (lVar2 != 0) {
        cVar1 = *(u8 *)PS2_PTR(((int)param_1 + 0x7C));
        if (cVar1 == 3) {
            lVar2 = func_00239830((u8 *)PS2_PTR(param_1));
            if (lVar2 == 0) {
                func_00237B50(param_1);
            }
        }
        else if (cVar1 == 2) {
            func_00237B50(param_1);
        }
        else if (cVar1 == 1) {
            func_00237B10(param_1);
        }
        else if (cVar1 == 0) {
            func_00237910((u8 *)PS2_PTR(param_1));
        }
    }
}

/* 0x00237E90, 0x3C bytes, matching. */
void func_00237E90(int param_1)
{
    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((param_1 + 0x7D)) = 2;
    func_00204B60((u8 *)PS2_PTR(param_1), 0x1000001);
}

/* 0x00237ED0, 0x38 bytes, matching. */
void func_00237ED0(int param_1)
{
    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((param_1 + 0x7D)) = 2;
    func_00271A10(param_1, 0x1E);
}

/* 0x00237F10, 0x50 bytes, matching. */
void func_00237F10(int param_1)
{
    int iVar1;

    iVar1 = (int)param_1;
    *(u32 *)PS2_PTR((iVar1 + 0xBC)) = *(u32 *)PS2_PTR((iVar1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((iVar1 + 0x7D)) = 2;
    func_00204CD0((u8 *)PS2_PTR(param_1), 0x1000000);
    func_00271A10(param_1, 0x1F);
}

/* 0x00237F60, 0x38 bytes, matching. */
void func_00237F60(int param_1)
{
    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((param_1 + 0x7D)) = 2;
    func_00271A10(param_1, 0x20);
}

/* 0x00237FA0, 0xEC bytes. */
void func_00237FA0(int param_1)
{
    int lVar2;
    u8 * pbVar1;

    pbVar1 = (u8 *)func_001F14E0((u8 *)PS2_PTR(param_1));
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    if ((g_7000015C >> 0x10) % 100 < (u32)*pbVar1) {
        func_00237E90(param_1);
    }
    else {
        lVar2 = func_00238F50((u8 *)PS2_PTR(param_1));
        if (lVar2 == 0) {
            g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
            if ((g_7000015C >> 0x10) % 100 < (u32)pbVar1[3]) {
                func_00238AE0((unsigned char *)PS2_PTR(param_1), 0x3C);
            }
            else {
                func_00206080((unsigned char *)PS2_PTR(param_1));
            }
        }
    }
}

/* 0x00238C90, 0x148 bytes. */
int func_00238C90(int param_1, int param_2)
{
    int iVar1;
    int iVar3;
    int iVar4;
    int lVar2;

    iVar3 = (int)param_1;
    iVar1 = *(int *)PS2_PTR((iVar3 + 8));
    if ((*(u32 *)PS2_PTR((iVar3 + 0xB8)) & 0x10200) == 0) {
        if (*(int *)PS2_PTR((iVar1 + 8)) == 0) {
            iVar4 = 1;
        }
        else if (((param_2 == 0) || ((*(u32 *)PS2_PTR((iVar1 + 0xB8)) & 0xC) != 0)) ||
                        ((*(u32 *)PS2_PTR((iVar1 + 0xB8)) & 0x260) == 0)) {
            if ((*(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 8)) + 0xB8)) & 0x26C) == 0) {
                iVar4 = 1;
            }
            else {
                iVar4 = 0;
            }
        }
        else {
            iVar4 = 0;
        }
    }
    else {
        iVar4 = 1;
    }
    if (iVar4 == 0) {
        if (((param_2 != 0) && (*(int *)PS2_PTR((*(int *)PS2_PTR((iVar3 + 0x10)) + 0x18)) != 0)) &&
              (lVar2 = func_00206590((u8 *)PS2_PTR(param_1)), lVar2 == 0)) {
            if (*(int *)PS2_PTR((iVar3 + 8)) != iVar1) {
                *(u32 *)PS2_PTR((iVar3 + 0xBC)) = *(u32 *)PS2_PTR((iVar3 + 0xBC)) & 0xFFFFFFFD;
            }
            *(int *)PS2_PTR((iVar3 + 8)) = iVar1;
        }
    }
    else if (param_2 == 0) {
        func_00204BB0((u8 *)PS2_PTR(param_1));
        *(u32 *)PS2_PTR((iVar3 + 0xBC)) = *(u32 *)PS2_PTR((iVar3 + 0xBC)) & 0xFFF8003F;
        *(u8 *)PS2_PTR((iVar3 + 0x7D)) = 1;
    }
    else {
        func_00207930((unsigned char *)PS2_PTR(param_1));
    }
    return iVar4;
}

/* 0x002396B0, 0xCC bytes. */
void func_002396B0(int param_1, int param_2)
{
    int iVar1;
    int lVar2;

    iVar1 = PS2_ADDR(func_001F14E0((u8 *)PS2_PTR(param_1)));
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    if ((((g_7000015C >> 0x10) % 100 < (u32)*(u8 *)PS2_PTR((iVar1 + 6))) &&
            (iVar1 = (int)param_1, *(int *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 8)) + 0xC)) == 0)) &&
          (lVar2 = func_00240E20(*(u32 *)PS2_PTR((iVar1 + 0x14))), lVar2 != 0)) {
        func_00204B60((u8 *)PS2_PTR(param_1), 1);
        *(u32 *)PS2_PTR((iVar1 + 0xBC)) = *(u32 *)PS2_PTR((iVar1 + 0xBC)) & 0xFFF8003F;
        *(u8 *)PS2_PTR((iVar1 + 0x7D)) = 2;
    }
    else {
        func_00238E80((u8 *)PS2_PTR(param_1), param_2);
    }
}

/* 0x002399E0, 0xEC bytes. */
void func_002399E0(int param_1)
{
    int iVar6;
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;
    int uVar5;

    *(u32 *)PS2_PTR((param_1 + 0xBC)) = *(u32 *)PS2_PTR((param_1 + 0xBC)) & 0xFFF8003F;
    *(u8 *)PS2_PTR((param_1 + 0x7D)) = 1;
    iVar6 = *(int *)PS2_PTR((param_1 + 0x14));
    *(u32 *)PS2_PTR((iVar6 + 0x13C)) = 0;
    uVar4 = g_700000CC;
    uVar3 = g_700000C8;
    uVar2 = g_700000C4;
    *(u32 *)PS2_PTR((iVar6 + 0x1D0)) = g_700000C0;
    *(u32 *)PS2_PTR((iVar6 + 0x1D4)) = uVar2;
    *(u32 *)PS2_PTR((iVar6 + 0x1D8)) = uVar3;
    *(u32 *)PS2_PTR((iVar6 + 0x1DC)) = uVar4;
    func_00204C50((u8 *)PS2_PTR(param_1));
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    iVar6 = (g_7000015C >> 0x10 & 7) * 8 + 0x50;
    if (iVar6 == 0) {
        *(u16 *)PS2_PTR((param_1 + 0x78)) = 0;
    }
    else {
        uVar1 = (u32)(iVar6 * 0x32) / 0x3C;
        uVar5 = (u16)uVar1;
        if (uVar1 == 0) {
            uVar5 = 1;
        }
        *(u16 *)PS2_PTR((param_1 + 0x78)) = uVar5;
    }
}

/* 0x00240DB0, 0x68 bytes, matching. */
int func_00240DB0(int param_1)
{
    int o = *(int *)PS2_PTR((param_1 + 0x28C));
    int b = param_1 + 0x1E0;
    int m = *(int *)PS2_PTR((param_1 + 0x210));
    u32 f;

    if (o == 0 || *(int *)PS2_PTR((*(int *)PS2_PTR((o + 0x210)) + 0x14)) == 0) {
        f = *(u32 *)PS2_PTR((m + 0x18));
        if ((f & 4) != 0 && (f & 0x20) == 0 && (f & 8) != 0 && *(int *)PS2_PTR((b + 0x40)) > 0)
            return 1;
    }
    return 0;
}
/* 0x00240E20, 0x44 bytes. */
int func_00240E20(int param_1)
{
    int ok = *(int *)PS2_PTR((param_1 + 0x118)) < 0x3C;

    if (!ok)
        return 0;
    ok = *(u16 *)PS2_PTR(*(int *)PS2_PTR(param_1 + 0x210)) == 5;
    if (ok)
        ok = !(*(int *)PS2_PTR(param_1 + 0x1E0 + 0x40) < 3);
    return ok;
}

/* 0x002444B0, 0x84 bytes, matching. */
void func_002444B0(int param_1)
{
    u32 iVar1;

    iVar1 = *(u32 *)g_0045D2C8 + 1;
    if ((*(short *)PS2_PTR(((int)param_1 + 0x1CC)) != -1) && (iVar1 % 0xD == 0)) {
        func_00243F10((u8 *)PS2_PTR(param_1), *(short *)PS2_PTR(((int)param_1 + 0x1CC)));
    }
    if ((*(short *)PS2_PTR(((int)param_1 + 0x1CE)) != -1) && (iVar1 % 0xD == 0)) {
        func_00244260((u8 *)PS2_PTR(param_1), *(short *)PS2_PTR(((int)param_1 + 0x1CE)));
    }
}
/* MISSING ['0x45d2c8'] */

/* 0x00244570, 0x2C bytes, matching. */
void func_00244570(int param_1, int param_2)
{
    ((Bits8 *)PS2_PTR(param_1 + 0x19E))->f1 = 1;
    *(u16 *)PS2_PTR((param_1 + 0x15E)) = 500;
    *(u8 *)PS2_PTR((param_1 + 0x1BF)) = *(u8 *)PS2_PTR((param_2 + 0x19));
}

/* 0x00245360, 0x5C bytes, matching. */
void func_00245360(int param_1, int param_2)
{
    if ((*(u32 *)PS2_PTR((param_2 + 0x2C)) & 0x20) != 0) {
        *(u8 *)PS2_PTR((param_1 + 0x187)) = 0x32;
        *(u8 *)PS2_PTR((param_1 + 0x18A)) = 3;
    } else {
        if ((*(u32 *)PS2_PTR((param_2 + 0x2C)) & 0x10) != 0) {
            *(u8 *)PS2_PTR((param_1 + 0x187)) = 0x4B;
            *(u8 *)PS2_PTR((param_1 + 0x18A)) = 2;
        } else {
            *(u8 *)PS2_PTR((param_1 + 0x187)) = 100;
            *(u8 *)PS2_PTR((param_1 + 0x18A)) = 1;
        }
    }
}

/* 0x002453C0, 0x118 bytes. */
void func_002453C0(int param_1, int param_2)
{
    int bVar3;
    int bVar4;
    int iVar2;
    u32 uVar1;

    iVar2 = (int)param_1;
    bVar4 = true;
    uVar1 = *(u32 *)PS2_PTR(((u32)*(u8 *)PS2_PTR((iVar2 + 0x14E)) * 4 + 0x76E700));
    bVar3 = bVar4;
    if (((uVar1 & 0x100000) == 0) && ((uVar1 & 0x200000) == 0)) {
        bVar3 = false;
    }
    if ((!bVar3) && ((uVar1 & 0x400000) == 0)) {
        bVar4 = false;
    }
    if (bVar4) {
        func_00253F30((u8 *)PS2_PTR(param_1));
    }
    if ((*(u32 *)PS2_PTR((param_2 + 0x2C)) & 0x20) == 0) {
        if ((*(u32 *)PS2_PTR((param_2 + 0x2C)) & 0x10) == 0) {
            *(u8 *)PS2_PTR((iVar2 + 0x157)) = 5;
            *(u16 *)PS2_PTR((iVar2 + 0x194)) = 0xFA;
            func_00253300(0x14, (u8 *)PS2_PTR(param_1));
        }
        else {
            *(u8 *)PS2_PTR((iVar2 + 0x157)) = 10;
            *(u16 *)PS2_PTR((iVar2 + 0x194)) = 0x177;
            func_00253300(0x15, (u8 *)PS2_PTR(param_1));
        }
    }
    else {
        *(u8 *)PS2_PTR((iVar2 + 0x157)) = 0xF;
        *(u16 *)PS2_PTR((iVar2 + 0x194)) = 500;
        func_00253300(0x16, (u8 *)PS2_PTR(param_1));
    }
}

/* 0x00245520, 0x48 bytes. */
void func_00245520(int *param_1)
{
    int iVar2;
    int iVar3;
    int * piVar1;

    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    iVar2 = 199;
    param_1[7] = 0;
    *param_1 = (int)PS2_ADDR((param_1 + 8));
    piVar1 = param_1 + 8;
    do {
        iVar3 = (int)PS2_ADDR(piVar1);
        iVar2 = iVar2 + -1;
        *(int *)PS2_PTR((iVar3 + 8)) = iVar3 + 0x20;
        piVar1 = (int *)PS2_PTR((iVar3 + 0x20));
    } while (iVar2 != 0);
    *(u32 *)PS2_PTR((iVar3 + 0x28)) = 0;
}

/* 0x00245B00, 0x25C bytes. */
int func_00245B00(int param_1)
{
    u8 * pbVar5;
    u16 * puVar11;
    int sVar1;
    int sVar2;
    int uVar10;
    int uVar3;
    u32 uVar4;
    u32 uVar6;
    u32 uVar7;
    int uVar8;
    u32 uVar9;

    sVar1 = *(u16 *)PS2_PTR((param_1 + 0x54));
    uVar4 = func_001FF100(sVar1, 0xB);
    uVar4 = *(u32 *)(g_00412C60 + (uVar4 & 0xFF) * 4);
    if ((uVar4 & 0x100) == 0) {
        sVar2 = sVar1;
        if ((uVar4 & 0x8000) != 0) {
            sVar2 = func_001FF120(sVar1);
        }
        uVar7 = 0xFFFF;
        if (((sVar2 & 0xFFFF) != 0xFFFF) && (*(u32 *)(g_00752940 + 0x8) < 0x200)) {
            puVar11 = (u16 *)PS2_PTR((*(u32 *)g_00752940 + *(u32 *)(g_00752940 + 0x8) * 2));
            if (*(u32 *)g_00669F6C == 1) {
                if ((uVar4 & 0x4000) != 0) {
                    uVar4 = func_001FF100(sVar1, 0xD);
                    uVar7 = (u32)*puVar11;
                    uVar9 = (u32)(uVar7 << 1 <= (uVar4 & 0xFF));
                    if (uVar7 << 2 <= (uVar4 & 0xFF)) {
                        uVar9 = uVar9 + 1;
                    }
                    uVar4 = 0;
                    if (uVar9 != 0) {
                        do {
                            uVar8 = 0;
                            uVar7 = 0;
                            do {
                                uVar6 = uVar7 & 7;
                                if (((int)uVar7 < 0) && (uVar6 != 0)) {
                                    uVar6 = uVar6 - 8;
                                }
                                pbVar5 = (u8 *)PS2_PTR((*(u32 *)(g_00752940 + 0x4) + *(u32 *)(g_00752940 + 0x8) * 8 + ((int)uVar7 >> 3)));
                                uVar10 = (int)(u32)*pbVar5 >> (uVar6 & 0x1F) & 3;
                                if ((uVar10 < 2) &&
                                      (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039,
                                      (g_7000015C >> 0x10) % 100 < 0x19)) {
                                    *pbVar5 = *pbVar5 & ~(u8)(3 << (uVar6 & 0x1F));
                                    *pbVar5 = *pbVar5 | (u8)(uVar10 + 1 << (uVar6 & 0x1F));
                                }
                                uVar8 = uVar8 + 1;
                                uVar7 = uVar7 + 2;
                            } while (uVar8 < 0x20);
                            uVar4 = uVar4 + 1;
                        } while (uVar4 < uVar9);
                    }
                    if (uVar9 != 0) {
                        *(u8 *)PS2_PTR((param_1 + 0x68)) = 2;
                    }
                }
            }
            else {
                uVar3 = func_001FF100(sVar1, 0xD);
                *puVar11 = uVar3 & 0xFF;
            }
            uVar7 = *(u32 *)(g_00752940 + 0x8) & 0xFFFF;
            *(u32 *)(g_00752940 + 0x8) = *(u32 *)(g_00752940 + 0x8) + 1;
        }
    }
    else {
        uVar7 = 0xFFFF;
    }
    return uVar7;
}

/* 0x00245DB0, 0xA4 bytes. */
int func_00245DB0(int param_1, int param_2)
{
    u32 uVar1;
    u32 uVar2;

    uVar1 = func_001FF100(*(u16 *)PS2_PTR((param_1 + 0x54)), 0xB);
    if ((*(u32 *)(g_00412C60 + (uVar1 & 0xFF) * 4) & 0x4000) == 0) {
        uVar1 = 0;
    }
    else {
        uVar2 = param_2 << 1;
        uVar1 = uVar2 & 7;
        if (((int)uVar2 < 0) && (uVar1 != 0)) {
            uVar1 = uVar1 - 8;
        }
        uVar1 = (int)(u32)*(u8 *)PS2_PTR((*(u32 *)g_00752944 + (u32)*(u16 *)PS2_PTR((param_1 + 0x58)) * 8 +
                                                                ((int)uVar2 >> 3))) >> (uVar1 & 0x1F) & 3;
    }
    return uVar1;
}

/* 0x00245E60, 0x68 bytes. */
void func_00245E60(int param_1, int param_2, int param_3)
{
    u8 * pbVar2;
    u32 uVar1;
    u32 uVar3;

    uVar3 = param_2 << 1;
    uVar1 = uVar3 & 7;
    pbVar2 = (u8 *)PS2_PTR((*(u32 *)g_00752944 + (u32)*(u16 *)PS2_PTR((param_1 + 0x58)) * 8 + ((int)uVar3 >> 3)));
    if (((int)uVar3 < 0) && (uVar1 != 0)) {
        uVar1 = uVar1 - 8;
    }
    *pbVar2 = *pbVar2 & ~(u8)(3 << (uVar1 & 0x1F));
    *pbVar2 = *pbVar2 | (u8)(param_3 << (uVar1 & 0x1F));
}

/* 0x00245F90, 0x30 bytes, matching. */
int func_00245F90(int param_1)
{
    u16 * puVar1;

    if (*(u16 *)PS2_PTR((param_1 + 0x58)) == 0xFFFF) {
        puVar1 = (u16 *)0;
    }
    else {
        puVar1 = (u16 *)PS2_PTR((*(u32 *)g_00752940 + (u32)*(u16 *)PS2_PTR((param_1 + 0x58)) * 2));
    }
    return *puVar1;
}

/* 0x00246470, 0x100 bytes, matching. */
void func_00246470(int param_1, int param_2)
{
    int iVar2;
    int iVar4;
    int lVar3;
    u32 uVar1;

    uVar1 = func_001FF100(param_1, 7);
    if ((uVar1 & 0xFF) == 0) {
        iVar4 = 0x28;
    }
    else {
        iVar4 = (uVar1 & 0xFF) - 1;
    }
    iVar2 = PS2_ADDR(func_001FF140(param_1));
    if (*(u16 *)PS2_PTR((iVar2 + 2)) == 0) {
        g_70000D60 = (*(u32 *)g_00669F60 & 0x100000) != 0 ? 0xB : 0;
        if ((iVar4 < 0x28) && (lVar3 = func_002AF0F0(iVar4), lVar3 != 0x18B)) {
            func_001C7FC0(lVar3, param_2, 0, 0);
            switch (lVar3) {
            case 10:
                func_00229050(0x1C);
                break;
            case 11:
                func_00229050(0x1D);
                break;
            }
        }
    }
}

/* 0x00246570, 0x94 bytes, matching. */
void func_00246570(int param_1, int param_2)
{
    int iVar2;
    int uVar1;

    uVar1 = func_001FF100(param_1, 8);
    uVar1 = uVar1 & 0xFF;
    if (uVar1 <= 0) {
        iVar2 = 0xFF;
    }
    else if (uVar1 < 0x30) {
        iVar2 = uVar1 + 0x6FF;
    }
    else if (uVar1 < 0x78) {
        iVar2 = uVar1 + 0x1D0;
    }
    else if (uVar1 < 0x84) {
        iVar2 = uVar1 + 0x588;
    }
    else {
        iVar2 = 0xFF;
    }
    if (iVar2 != 0xFF) {
        func_002A6910(iVar2, 0, (u8 *)PS2_PTR(param_2));
    }
}

/* 0x00246710, 0x38 bytes, matching. */
void func_00246710(int param_1)
{
    func_002457D0(param_1);          /* (a0 passed on) */
    func_002456C0(param_1, PS2_ADDR(g_0043D4A0), 0);
}

/* 0x00247080, 0x30 bytes, matching. */
void func_00247080(int param_1)
{
    *(u8 *)PS2_PTR((param_1 + 0x69)) = *(u8 *)PS2_PTR((param_1 + 0x69)) | 7;
    func_002456C0(param_1, PS2_ADDR(g_0043D4C0), 0);
}

/* 0x002479C0, 0x54 bytes, matching. */
void func_002479C0(void)
{
    func_00118850(g_00751020, 0x1B30);
    *(u32 *)(g_00752940) = PS2_ADDR(func_00102D30(0x400));
    *(u32 *)(g_00752940 + 0x4) = PS2_ADDR(func_00102D30(0x1000));
    g_0045D4E4 = PS2_ADDR(g_00751020);
    func_00247A20();
}

/* 0x00247B20, 0x28 bytes, matching. */
void func_00247B20(void)
{
    func_00245570((u8 *)PS2_PTR(g_0045D4E4));
    g_0045D4E4 = PS2_ADDR(g_00751020);
}

/* 0x00247B50, 0x34 bytes, matching. */
int func_00247B50(int param_1)
{
    func_00118AC0((u32 *)PS2_PTR(param_1), (u8 *)PS2_PTR(*(u32 *)g_00752940), 0x400);
    return (int)param_1 + 0x400;
}

/* 0x0024A2A0, 0x160 bytes. */
void func_0024A2A0(int param_1, int param_2, int param_3)
{
    int iVar2;
    int iVar3;
    int lVar1;

    if ((param_3 & 0xFF) == 1) {
        iVar3 = (int)param_1 * 0x250;
        iVar2 = *(u32 *)g_00732500 + iVar3;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x18770)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x18780)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x187C0)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x187D0)) = 0;
        iVar3 = *(u32 *)(g_00732500 + 0x4) + iVar3;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x18770)) = 0;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x18780)) = 0;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x187C0)) = 0;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x187D0)) = 0;
    }
    else {
        lVar1 = func_00249D80(param_1, (u8 *)PS2_PTR((param_2 & 0xFF) * 0x630 + 0x574DE0), 100 - (param_3 & 0xFF), 1);
        if (lVar1 == 0) {
            iVar3 = (int)param_1 * 0x250;
            iVar2 = *(u32 *)g_00732500 + iVar3;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x18770)) = 0;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x18780)) = 0;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x187C0)) = 0;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x187D0)) = 0;
            iVar3 = *(u32 *)(g_00732500 + 0x4) + iVar3;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x18770)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x18780)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x187C0)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x187D0)) = 0;
        }
    }
}

/* 0x0024A430, 0x164 bytes. */
void func_0024A430(int param_1, int param_2, int param_3)
{
    int iVar2;
    int iVar3;
    int lVar1;

    if ((param_3 & 0xFF) == 1) {
        iVar3 = (int)param_1 * 0x250;
        iVar2 = *(u32 *)g_00732500 + iVar3;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x18810)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x18820)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x18860)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x18870)) = 0;
        iVar3 = *(u32 *)(g_00732500 + 0x4) + iVar3;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x18810)) = 0;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x18820)) = 0;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x18860)) = 0;
        *(unsigned long long *)PS2_PTR((iVar3 + 0x18870)) = 0;
    }
    else {
        lVar1 = func_00249D80(param_1, (u8 *)PS2_PTR((param_2 & 0xFF) * 0x630 + 0x574DE0), 100 - (param_3 & 0xFF), 0);
        if (lVar1 == 0) {
            iVar3 = (int)param_1 * 0x250;
            iVar2 = *(u32 *)g_00732500 + iVar3;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x18810)) = 0;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x18820)) = 0;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x18860)) = 0;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x18870)) = 0;
            iVar3 = *(u32 *)(g_00732500 + 0x4) + iVar3;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x18810)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x18820)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x18860)) = 0;
            *(unsigned long long *)PS2_PTR((iVar3 + 0x18870)) = 0;
        }
    }
}

/* 0x0024A5A0, 0x404 bytes. */
void func_0024A5A0(void)
{
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    unsigned long long uVar1;

    iVar6 = 0;
    iVar4 = 0;
    do {
        *(u8 *)PS2_PTR((iVar4 + 0x73255C)) = 0xFF;
        iVar3 = 0;
        *(u8 *)PS2_PTR((iVar4 + 0x73255E)) = 0;
        *(u8 *)PS2_PTR((iVar4 + 0x732560)) = 0xFF;
        *(u8 *)PS2_PTR((iVar4 + 0x732562)) = 0;
        *(u8 *)PS2_PTR((iVar4 + 0x732564)) = 0xFF;
        *(u8 *)PS2_PTR((iVar4 + 0x732566)) = 0;
        *(u8 *)PS2_PTR((iVar4 + 0x732568)) = 0xFF;
        *(u8 *)PS2_PTR((iVar4 + 0x73256A)) = 0;
        *(u8 *)PS2_PTR((iVar4 + 0x73256C)) = 0xFF;
        *(u8 *)PS2_PTR((iVar4 + 0x73256E)) = 0;
        iVar2 = (int)PS2_ADDR(g_00732220);
        do {
            iVar5 = *(int *)PS2_PTR((iVar2 + 0x2E0)) + iVar6;
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F0A);
            func_001057F0((u8 *)PS2_PTR(iVar5 + 0x18650), uVar1, 1);
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18678)) = 0x3F6100003E000000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18688)) = 0x3F7F00003E400000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18680)) = 0;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18690)) = 0;
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F0A);
            func_001057F0((u8 *)PS2_PTR(iVar5 + 100000), uVar1, 1);
            *(unsigned long long *)PS2_PTR((iVar5 + 0x186D0)) = 0;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x186E0)) = 0;
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F0A);
            func_001057F0((u8 *)PS2_PTR(iVar5 + 0x186F0), uVar1, 1);
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18718)) = 0x3F6100003E400000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18728)) = 0x3F7F00003E800000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18720)) = 0;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18730)) = 0;
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F0E);
            func_001057F0((u8 *)PS2_PTR(iVar5 + 0x187E0), uVar1, 1);
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18808)) = 0x3F6100003F580000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18818)) = 0x3F8000003F778000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18810)) = 0;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18820)) = 0;
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F0D);
            func_001057F0((u8 *)PS2_PTR(iVar5 + 0x18830), uVar1, 1);
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18858)) = 0x3F6100003F300000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18868)) = 0x3F8000003F578000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18860)) = 0;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18870)) = 0;
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F0E);
            func_001057F0((u8 *)PS2_PTR(iVar5 + 0x18740), uVar1, 1);
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18768)) = 0x3F6100003F580000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18778)) = 0x3F8000003F778000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18770)) = 0;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x18780)) = 0;
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F0D);
            func_001057F0((u8 *)PS2_PTR(iVar5 + 0x18790), uVar1, 1);
            iVar3 = iVar3 + 1;
            iVar2 = iVar2 + 4;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x187B8)) = 0x3F6100003EF80000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x187C8)) = 0x3F8000003F2F8000;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x187C0)) = 0;
            *(unsigned long long *)PS2_PTR((iVar5 + 0x187D0)) = 0;
        } while (iVar3 < 2);
        iVar4 = iVar4 + 1;
        iVar6 = iVar6 + 0x250;
    } while (iVar4 < 2);
}

/* 0x002540D0, 0x140 bytes. */
int func_002540D0(int param_1, int param_2)
{
    u8 * pbVar1;
    u32 uVar2;

    if ((0x19 < param_1) && (0x1B < param_1)) {
        uVar2 = 0;
        pbVar1 = g_0043F428;
        do {
            if (*pbVar1 == param_1) break;
            uVar2 = uVar2 + 1;
            pbVar1 = pbVar1 + 1;
        } while (uVar2 < 0xD);
        if (uVar2 == 0xD) {
            uVar2 = 0;
        }
        if ((param_2 < 0x3E) || (0x48 < param_2)) {
            if ((param_2 < 0x49) || (0x53 < param_2)) {
                if ((param_2 < 0x54) || (0x5C < param_2)) {
                    if ((0x5C < param_2) && (param_2 < 0x68)) {
                        param_2 = 0x21;
                    }
                }
                else {
                    param_2 = 0x20;
                }
            }
            else {
                param_2 = 0x2A;
            }
        }
        else {
            param_2 = 0x26;
        }
        param_1 = 0;
        pbVar1 = (g_0043F428 + 0x18);
        do {
            if (*pbVar1 == param_2) break;
            param_1 = param_1 + 1;
            pbVar1 = pbVar1 + 1;
        } while (param_1 < 0x16);
        if (param_1 == 0x16) {
            param_1 = 0;
        }
        param_1 = param_1 + uVar2 * 0x16 + 0x1C;
    }
    return param_1;
}

/* 0x00254550, 0x30 bytes, matching. */
int func_00254550(int param_1)
{
    int iVar1;
    u32 uVar2;

    iVar1 = 0;
    uVar2 = 0;
    do {
        if (*(int *)PS2_PTR((param_1 + 0x38)) != 0) {
            iVar1 = iVar1 + 1;
        }
        uVar2 = uVar2 + 1;
        param_1 = param_1 + 4;
    } while (uVar2 < 4);
    return iVar1;
}

/* 0x00254580, 0x40 bytes, matching. */
void func_00254580(int param_1, int param_2)
{
    int iVar1;

    if ((u32)param_2 < 3) {
        iVar1 = param_1 + param_2 * 4;
        do {
            if ((u32)param_2 < 3) {
                *(u32 *)PS2_PTR((iVar1 + 0x38)) = *(u32 *)PS2_PTR((iVar1 + 0x3C));
            }
            param_2 = param_2 + 1;
            iVar1 = iVar1 + 4;
        } while ((u32)param_2 < 3);
    }
    *(u32 *)PS2_PTR((param_1 + 0x44)) = 0;
}

/* 0x00255430, 0x7C bytes, matching. */
void func_00255430(int param_1)
{
    u32 uVar1;

    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    *(u32 *)PS2_PTR((param_1 + 4)) = g_7000015C >> 0x10 & 3;
    uVar1 = func_00255310((int *)PS2_PTR(param_1));
    *(u32 *)PS2_PTR((param_1 + 0x34)) = uVar1;
    *(u32 *)PS2_PTR((param_1 + 0x24)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0xC)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0x28)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0x10)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0x2C)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0x14)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0x30)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0x18)) = 0;
    *(u32 *)PS2_PTR((param_1 + 0x1C)) = 0;
    *(u8 *)PS2_PTR((param_1 + 0x6D)) = 0;
    func_002540B0();
}

/* 0x002555D0, 0x48 bytes, matching. */
void func_002555D0(int param_1)
{
    func_001D0E60(*(u32 *)PS2_PTR((param_1 + 0x38)));
    if (param_1 + 0x150 != 0) {
        *(u32 *)PS2_PTR((param_1 + 0x188)) = *(u32 *)PS2_PTR((param_1 + 0x188)) | 8;
    }
    g_0045D374 = 2;
}

/* 0x002576A0, 0x11C bytes. */
void func_002576A0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int iVar1;

    if (g_0045CE00 != 0) {
        func_0020F130();
        func_0020F1D0(0.0f, 0.0f, (float *)PS2_PTR(param_2), (float *)PS2_PTR(param_3), 0);
        func_0020F190();
    }
    if (g_0045CE04 != 0) {
        func_001C94D0(param_5);
    }
    if (g_0045CE08 != 0) {
        iVar1 = (int)param_1;
        ((Bits8 *)PS2_PTR(iVar1 + 0x198))->f3 = 0;
        func_0014FCB0((u8 *)PS2_PTR(param_4));
        func_0014FE00();
        func_001500E0(100);
        func_00147F70((void *)PS2_PTR(*(u32 *)PS2_PTR((iVar1 + 0x130))), *(u8 *)PS2_PTR((iVar1 + 0x14F)));
        func_001698D0((void *)PS2_PTR(param_1), 0);
    }
    if ((g_0045CE0C != 0) && (param_6 < 4)) {
        func_001C95C0(param_5, param_6);
    }
}

/* 0x00258130, 0x178 bytes. */
void func_00258130(void)
{
    int iVar10;
    int iVar11;
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int iVar8;
    int iVar9;
    int uVar1;
    u32 uVar7;

    iVar2 = PS2_ADDR(func_001026D0(1, 0x51E, 0, 1, 0, 0, (char *)g_0043F458, 0xAC2));
    iVar8 = 0;
    iVar10 = (int)PS2_ADDR(g_00669D60);
    iVar6 = (int)PS2_ADDR(g_00574DE0);
    iVar5 = 0;
    do {
        if (*(int *)PS2_PTR((iVar10 + 0xA0)) != 0) {
            if (*(int *)PS2_PTR((iVar6 + 0x110)) == 0) {
                uVar1 = 0x6A;
            }
            else {
                uVar1 = *(u8 *)PS2_PTR((*(int *)PS2_PTR((iVar6 + 0x110)) + 0x1C));
            }
            iVar3 = func_002540D0(*(u32 *)PS2_PTR((iVar6 + 0x118)), uVar1);
            uVar7 = 0;
            iVar4 = iVar5 * 0x20 + 0x76E940;
            iVar9 = iVar5;
            do {
                iVar11 = iVar2 + iVar3 * 0x18;
                func_00118AC0((u32 *)PS2_PTR(iVar9 * 0x20 + 0x76E940), (u8 *)PS2_PTR(iVar11), 0xC);
                func_00118AC0((u32 *)PS2_PTR(iVar9 * 0x20 + 0x76E950), (u8 *)PS2_PTR(iVar11 + 0xC), 0xC);
                *(u32 *)PS2_PTR((iVar4 + 0xC)) = 0;
                uVar7 = uVar7 + 1;
                *(u32 *)PS2_PTR((iVar4 + 0x1C)) = 0;
                iVar3 = iVar3 + 0x13A;
                iVar9 = iVar9 + 1;
                iVar4 = iVar4 + 0x20;
            } while (uVar7 < 2);
        }
        iVar8 = iVar8 + 1;
        iVar10 = iVar10 + 0x48;
        iVar6 = iVar6 + 0x630;
        iVar5 = iVar5 + 2;
    } while (iVar8 < 2);
    func_00102EC0((u8 *)PS2_PTR(iVar2));
}

/* 0x00258A40, 0x78 bytes, matching. */
void func_00258A40(int param_1)
{
    int iVar1;

    iVar1 = *(int *)PS2_PTR((param_1 + 0x38));
    func_001D0E60(iVar1);
    if (param_1 + 0x150 != 0) {
        *(u32 *)PS2_PTR((param_1 + 0x188)) = *(u32 *)PS2_PTR((param_1 + 0x188)) | 8;
    }
    if (param_1 + 0x5D0 != 0) {
        *(u32 *)PS2_PTR((param_1 + 0x608)) = *(u32 *)PS2_PTR((param_1 + 0x608)) | 8;
    }
    g_0045D374 = 2;
    if (iVar1 != 0) {
        func_003E2B30(*(u8 *)PS2_PTR((iVar1 + 0x14E)));
    }
}

/* 0x0025AC60, 0x108 bytes. */
void func_0025AC60(int param_1, int param_2)
{
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    unsigned long long uVar1;

    uVar1 = *(unsigned long long *)g_0068F0F0;
    *(u32 *)PS2_PTR((param_1 * 0x1C + 0x732570)) = 0;
    iVar6 = param_1 * 0x1C + 0x732570;
    uVar1 = func_00106C90(uVar1, 0x3F3C);
    func_001057F0((u8 *)PS2_PTR(param_2), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_2 + 0x30)) = 0;
    iVar5 = 0;
    *(unsigned long long *)PS2_PTR((param_2 + 0x40)) = 0;
    iVar3 = iVar6;
    do {
        iVar4 = 0;
        *(u8 *)PS2_PTR((iVar6 + iVar5 + 0x14)) = 0;
        *(u32 *)PS2_PTR((iVar3 + 4)) = 0;
        iVar2 = param_2;
        do {
            uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F33);
            func_001057F0((u8 *)PS2_PTR(iVar2 + 0x50), uVar1, 0);
            iVar4 = iVar4 + 1;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x80)) = 0;
            *(unsigned long long *)PS2_PTR((iVar2 + 0x90)) = 0;
            iVar2 = iVar2 + 0x50;
        } while (iVar4 < 2);
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + 4;
        param_2 = param_2 + 0xA0;
    } while (iVar5 < 4);
}

/* 0x0025E9A0, 0x490 bytes. */
void func_0025E9A0(int param_1, int param_2)
{
    int iVar2;
    int iVar3;
    unsigned long long uVar1;

    uVar1 = *(unsigned long long *)(g_0068F0F0 + 0x10);
    iVar2 = (int)param_2 * 0x1C;
    *(u8 *)PS2_PTR((iVar2 + 0x732588)) = 0;
    *(u8 *)PS2_PTR((iVar2 + 0x732589)) = 0;
    *(u8 *)PS2_PTR((iVar2 + 0x73258A)) = 0;
    uVar1 = func_00106C90(uVar1, 0x3F93);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x870), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x8A0)) = 0;
    iVar3 = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x8B0)) = 0;
    iVar2 = param_1;
    do {
        uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F2C);
        func_00105D50((u8 *)PS2_PTR(iVar2 + 0x9B0), uVar1);
        *(unsigned long long *)PS2_PTR((iVar2 + 0x9E0)) = 0;
        iVar3 = iVar3 + 1;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x9F0)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xA00)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xA10)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xA20)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0xA30)) = 0;
        iVar2 = iVar2 + 0x90;
    } while (iVar3 < 3);
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x5A0), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x5D0)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x5E0)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x5F0), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x620)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x630)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x640), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x670)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x680)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x780), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x7B0)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x7C0)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 2000), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x800)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x810)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x820), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x850)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x860)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x690), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x6C0)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x6D0)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x6E0), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x710)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x720)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF5);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x730), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x760)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x770)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F2A);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x2D0), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x300)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x310)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F29);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x410), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x440)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x450)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F2A);
    func_001057F0((u8 *)PS2_PTR(param_1 + 800), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x350)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x360)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F29);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x460), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x490)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x4A0)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F2A);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x3C0), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x3F0)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x400)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F2A);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x370), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x3A0)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x3B0)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F29);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0x4B0), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0x4E0)) = 0;
    iVar3 = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0x4F0)) = 0;
    iVar2 = param_1;
    do {
        uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF8);
        func_001057F0((u8 *)PS2_PTR(iVar2 + 0x500), uVar1, 0);
        iVar3 = iVar3 + 1;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x530)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x540)) = 0;
        iVar2 = iVar2 + 0x50;
    } while (iVar3 < 2);
    iVar3 = 0;
    iVar2 = param_1;
    do {
        uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F41);
        func_001057F0((u8 *)PS2_PTR(iVar2 + 0x8C0), uVar1, 0);
        iVar3 = iVar3 + 1;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x8F0)) = 0;
        *(unsigned long long *)PS2_PTR((iVar2 + 0x900)) = 0;
        iVar2 = iVar2 + 0x50;
    } while (iVar3 < 3);
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F40);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0xB60), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0xB90)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0xBA0)) = 0;
    uVar1 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F40);
    func_001057F0((u8 *)PS2_PTR(param_1 + 0xBD0), uVar1, 0);
    *(unsigned long long *)PS2_PTR((param_1 + 0xC00)) = 0;
    *(unsigned long long *)PS2_PTR((param_1 + 0xC10)) = 0;
    func_0025AC60(param_2, param_1);
}

/* 0x00277B90, 0xCC bytes. */
void func_00277B90(void)
{
    *(u16 *)(g_0076F3B8 + 0x4) = *(u16 *)(g_0043FA98 + 0x4);
    *(u16 *)(g_0076F3B8 + 0x2) = *(u16 *)(g_0043FA98 + 0x2);
    *(u16 *)(g_0076F3B8 + 0x6) = *(u16 *)(g_0043FA98 + 0x6);
    *(u16 *)(g_0076F3B8) = *(u16 *)(g_0043FA98);
    *(u8 *)(g_0076F3B8 + 0xA) = 0xC;
    *(u8 *)(g_0076F3B8 + 0x9) = 0x80;
    *(u16 *)(g_0076F588 + 0x6) = *(u16 *)(g_0043FCE8 + 0x6);
    *(u8 *)(g_0076F588 + 0x13) = 0;
    *(u16 *)(g_0076F588 + 0x4) = *(u16 *)(g_0043FCE8 + 0x4);
    *(u8 *)(g_0076F588 + 0x10) = 0x80;
    *(u16 *)(g_0076F588 + 0xA) = *(u16 *)(g_0043FCE8 + 0x2);
    *(u8 *)(g_0076F588 + 0x11) = 0x80;
    *(u16 *)(g_0076F588 + 0xC) = *(u16 *)(g_0043FCE8 + 0x4);
    *(u16 *)(g_0076F588 + 0x2) = *(u16 *)(g_0043FCE8 + 0x2);
    *(u16 *)(g_0076F588 + 0xE) = *(u16 *)(g_0043FCE8 + 0x6);
    *(u16 *)(g_0076F588) = *(u16 *)(g_0043FCE8);
    *(u8 *)(g_0076F588 + 0x12) = 0xC;
    *(u16 *)(g_0076F588 + 0x8) = *(u16 *)(g_0043FCE8);
}

/* 0x002782C0, 0xC bytes, matching. The title's step (+0 of 0x0076F3D4). */
u8 func_002782C0(void)
{
    return *(u8 *)g_0076F3D4;
}

/* 0x002782D0, 0x28 bytes, matching. */
int func_002782D0(int param_1)
{
    if (param_1 >= 0 && param_1 < 5) {
        return param_1;
    }
    return 0;
}
/* 0x002786B0, 0xA4 bytes, matching. */
void func_002786B0(void)
{
#ifdef SW2E_PC
    func_00278CF0();
    if (*(u8 *)g_0076F3D4 != 0) {
        func_00273D00();
    }
    func_00273D50();
    if (4 < *(u8 *)g_0076F3D4) {
        func_002743E0();
        func_002754A0();
        func_00274400();
    }
    if (((*(u8 *)(g_0076F3D4 + 0x3) < 2) && (*(u32 *)(g_0076F3D4 + 0xC) != 0)) && (0xC < *(u8 *)g_0076F3D4)) {
        func_00274550();
    }
#else
    u8 *s = (u8 *)g_0076F3D0_s;

    func_00278CF0();
    if (*(u8 *)g_0076F3D4 != 0) {
        func_00273D00();
    }
    func_00273D50();
    if (s[4] >= 5) {
        func_002743E0();
        func_002754A0();
        func_00274400();
    }
    if (s[7] < 2 && *(u32 *)(s + 0x10) != 0 && s[4] >= 0xD) {
        func_00274550();
    }
#endif
}

/* 0x00278760, 0x78 bytes, matching. */
void func_00278760(void)
{
#ifdef SW2E_PC
    func_0023AF50(3, 1);
    if (*(u32 *)(g_0076F3A0 + 0x8) == 0) {
        func_00101400(0);
        *(u32 *)(g_0076F3A0 + 0x8) = PS2_ADDR(func_001026D0(1, 4, 0, 1, 0, 0, (char *)g_0043FD98, 0x6D3));
        *(u32 *)(g_0076F3A0) = 0;
    }
#else
    u8 *s = (u8 *)g_0076F3A0_s;

    func_0023AF50(3, 1);
    if (g_0076F3A0_s[0].w[2] == 0) {
        func_00101400(0);
        *(u32 *)(s + 0x8) = PS2_ADDR(func_001026D0(1, 4, 0, 1, 0, 0, (char *)g_0043FD98, 0x6D3));
        *(u32 *)s = 0;
    }
#endif
}

/* 0x00278870, 0x78 bytes, matching. */
void func_00278870(void)
{
#ifdef SW2E_PC
    if (*(u32 *)(g_0076F3A0 + 0xC) == 0) {
        func_00103000(0);
        *(u32 *)(g_0076F3A0 + 0xC) = PS2_ADDR(func_001026D0(1, 5, 0, 0, 0, 0, (char *)g_0043FD98, 0x6F8));
        func_00103000(1);
        func_00102960(0);
        *(u32 *)(g_0076F3A0) = 0;
    }
#else
    u8 *s = (u8 *)g_0076F3A0_s;

    if (g_0076F3A0_s[0].w[3] == 0) {
        func_00103000(0);
        *(u32 *)(s + 0xC) = PS2_ADDR(func_001026D0(1, 5, 0, 0, 0, 0, (char *)g_0043FD98, 0x6F8));
        func_00103000(1);
        func_00102960(0);
        *(u32 *)s = 0;
    }
#endif
}

/* 0x0027F980, 0x2D8 bytes. */
void func_0027F980(void)
{
    int bVar1;
    int iVar3;
    int iVar4;
    u32 uVar2;
    u32 uVar5;

    func_00247B20();
    uVar5 = 1;
    if (1 < g_0045D564) {
        do {
            func_0027EF30(uVar5);
            uVar5 = uVar5 + 1;
        } while (uVar5 < g_0045D564);
    }
    uVar5 = func_00196A10();
    uVar2 = 0;
    if (uVar5 != 0) {
        if (8 < uVar5) {
            iVar3 = 0;
            do {
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2));
                *(u8 *)PS2_PTR((iVar4 + 0x69)) = *(u8 *)PS2_PTR((iVar4 + 0x69)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x69)) = *(u8 *)PS2_PTR((iVar4 + 0x69)) & ~(bVar1 ^ 0x4F);
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2 + 1));
                *(u8 *)PS2_PTR((iVar4 + 0xD9)) = *(u8 *)PS2_PTR((iVar4 + 0xD9)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0xD9)) = *(u8 *)PS2_PTR((iVar4 + 0xD9)) & ~(bVar1 ^ 0x4F);
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2 + 2));
                *(u8 *)PS2_PTR((iVar4 + 0x149)) = *(u8 *)PS2_PTR((iVar4 + 0x149)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x149)) = *(u8 *)PS2_PTR((iVar4 + 0x149)) & ~(bVar1 ^ 0x4F);
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2 + 3));
                *(u8 *)PS2_PTR((iVar4 + 0x1B9)) = *(u8 *)PS2_PTR((iVar4 + 0x1B9)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x1B9)) = *(u8 *)PS2_PTR((iVar4 + 0x1B9)) & ~(bVar1 ^ 0x4F);
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2 + 4));
                *(u8 *)PS2_PTR((iVar4 + 0x229)) = *(u8 *)PS2_PTR((iVar4 + 0x229)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x229)) = *(u8 *)PS2_PTR((iVar4 + 0x229)) & ~(bVar1 ^ 0x4F);
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2 + 5));
                *(u8 *)PS2_PTR((iVar4 + 0x299)) = *(u8 *)PS2_PTR((iVar4 + 0x299)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x299)) = *(u8 *)PS2_PTR((iVar4 + 0x299)) & ~(bVar1 ^ 0x4F);
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2 + 6));
                *(u8 *)PS2_PTR((iVar4 + 0x309)) = *(u8 *)PS2_PTR((iVar4 + 0x309)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x309)) = *(u8 *)PS2_PTR((iVar4 + 0x309)) & ~(bVar1 ^ 0x4F);
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2 + 7));
                uVar2 = uVar2 + 8;
                iVar3 = iVar3 + 0x380;
                *(u8 *)PS2_PTR((iVar4 + 0x379)) = *(u8 *)PS2_PTR((iVar4 + 0x379)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x379)) = *(u8 *)PS2_PTR((iVar4 + 0x379)) & ~(bVar1 ^ 0x4F);
            } while (uVar2 < uVar5 - 8);
        }
        if (uVar2 < uVar5) {
            iVar3 = uVar2 * 0x70;
            do {
                iVar4 = g_700001D0 + iVar3;
                bVar1 = *(u8 *)PS2_PTR((g_0045D54C + uVar2));
                uVar2 = uVar2 + 1;
                iVar3 = iVar3 + 0x70;
                *(u8 *)PS2_PTR((iVar4 + 0x69)) = *(u8 *)PS2_PTR((iVar4 + 0x69)) | bVar1;
                *(u8 *)PS2_PTR((iVar4 + 0x69)) = *(u8 *)PS2_PTR((iVar4 + 0x69)) & ~(bVar1 ^ 0x4F);
            } while (uVar2 < uVar5);
        }
    }
    g_0045D54C = 0;
    g_0045D548 = 0;
}

extern int g_0045D4E0;   /* (small data) */
extern u8 g_0045D4D8[5];   /* (small data) */

/* 0x00247A20, 0xC8 bytes, matching. Clears the battle's effect state: the 0x400-byte block (copied from
 * the saved battle when one is loaded), the 0x1000-byte block, then each effect list. */
void func_00247A20(void)
{
    if (*(u32 *)g_00669F6C == 1)
        func_00118AC0((u32 *)PS2_PTR(*(u32 *)g_00752940), (u8 *)PS2_PTR(func_002EFB00(7)), 0x400);
    else
        func_00118850((u8 *)PS2_PTR(*(u32 *)g_00752940), 0x400);
    func_00118850((u8 *)PS2_PTR(*(u32 *)(g_00752940 + 4)), 0x1000);
    *(u32 *)(g_00752940 + 8) = 0;
    func_00245520((int *)PS2_PTR(g_0045D4E4));
    func_00246750();
    func_002DBB70();
    func_002DCD40();
    func_002DD0F0();
    func_002DDCF0();
    func_002DC4D0();
    func_002DF6C0();
    g_0045D4E0 = 0;
    func_001185E0(g_0045D4D8, 5, 0xFF);
}
