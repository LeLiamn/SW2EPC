/*

 * w52.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra

 * output (access widths from the disassembly) and kept only when they call the same functions as the original and their compiled size is within

 * 40 % of the original (missing arguments read from the original call sites; calls and return values checked against the machine code). Machine-like: to be cleaned up by hand later.

 *

 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the

 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments

 * with a question mark are hypotheses.

 */



typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;



extern u8 g_0072CEB0[0x18];

extern u8 g_0072CFD0[0x18];

extern u8 g_007496F0[0x18];

extern u8 g_0076EC40[0x18];

extern u8 g_0076ECA0[0x18];

extern u8 g_00772670[0x18];

extern u8 g_00772AEC[0x18];

extern u8 g_00772B00[0x18];

extern u8 g_00772B14[0x18];

extern u8 g_00772BF0[0x18];

extern u8 g_00772C18[0x18];

extern u8 g_00772C54[0x18];

extern u8 g_00772C68[0x18];

extern u8 g_00772C7C[0x18];

extern u8 g_00772CA4[0x18];

extern u8 g_00772CB8[0x18];

extern u8 g_00772CCC[0x18];

extern u8 g_00772D30[0x18];

extern u8 g_00772D98[0x18];

extern u8 g_00772DAC[0x18];

extern u8 g_00772DC0[0x18];

extern u8 g_00780338[0x18];

extern u8 g_007803D8[0x18];

extern u8 g_00794E30[0x18];

extern u8 g_00794E58[0x18];

extern u8 g_00794F48[0x18];

extern u8 g_00794F70[0x18];

extern u8 g_00794F84[0x18];

extern u8 g_00794FAC[0x18];

extern u8 g_00794FC4[0x18];

extern u8 g_0079502C[0x18];

extern u8 g_007A2034[0x18];

extern u8 g_007A2174[0x18];

extern u8 g_007A2188[0x18];

extern u8 g_007B9E74[0x18];

extern u8 g_007B9E84[0x18];

extern u8 g_007BBC80[0x18];

extern u8 g_007BBE80[0x18];

extern u8 g_00669D60[];
extern u8 g_005B4BC0[];
extern u8 g_00410A80[];

#ifndef SW2E_PC
/* The original caller sees func_002C5160 with the float last and leaves its unused last argument
 * alone. */
#define SW2E_OWN_PROTO_func_002C5160
void func_002C5160(char *, int, int, int, int, int, float);
#define CALL7_002C5160(s, t, x, y, w, h, a) func_002C5160(t, x, y, w, h, a, s)
#else
#define CALL7_002C5160(s, t, x, y, w, h, a) func_002C5160(s, t, x, y, w, h, a, 0)
#endif

#include "sw2e_mem.h"

#include "sw2e_protos.h"
























void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);















/* Ghidra's pseudo-operations, as C. */

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define CONCAT44(a, b) ((unsigned long long)(u32)(a) << 32 | (u32)(b))

#define CONCAT43(a, b) ((u32)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT13(a, b) ((u32)(u8)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT12(a, b) ((u32)(u8)(a) << 16 | (u16)(b))

#define CONCAT11(a, b) ((u16)((u8)(a) << 8 | (u8)(b)))

#define U24(p) (*(u8 *)(p) | *(u8 *)((u8 *)(p) + 1) << 8 | *(u8 *)((u8 *)(p) + 2) << 16)

#define register0x000001c0 0x464BF0   /* gp */





#define true 1

#define false 0



extern u8 g_00100001[];

extern u8 g_003FC870[];

extern u8 g_00400870[];

extern u8 g_004066F0[];

extern u8 g_0040C3F0[];

extern u8 g_0040E720[0x24];

extern u8 g_004106E0[0x1A4];

extern u8 g_00410AC0[];

extern u8 g_00410AD0[0x60];

extern u8 g_004110E0[];

extern u8 g_004112A0[0x24];

extern u8 g_00411444[];

extern u8 g_004118A0[0x30];

extern u8 g_00411980[0x28];

extern u8 g_00411B50[0xC];

extern u8 g_00411B60[];

extern u8 g_00411ED0[0x18];

extern u8 g_00411EF0[0x18];

extern u8 g_00412020[0x400];

extern u8 g_004120A0[0x20];

extern u8 g_004121F0[];

extern u8 g_00412490[0x400];

extern u8 g_004126E0[0x54];

extern u8 g_00412738[];

extern u8 g_00412C60[];

extern u8 g_00417480[];

extern u8 g_0041C160[0x20];

extern u8 g_0041C330[0x10];

extern u8 g_0041C400[0x10];

extern u8 g_0041CCE0[0x64];

extern u8 g_0041CDA0[0x40];

extern u8 g_0041CF00[];

extern u8 g_0041D008[0xC];

extern u8 g_0041D060[0xF4];

extern u8 g_0041D1A0[0x150];

extern u8 g_00424EC0[];

extern u8 g_004251F0[];

extern u8 g_00428138[];

extern u8 g_004281BD[];

extern u8 g_004282AF[0x41];

extern u8 g_00428348[];

extern u8 g_00428B78[];

extern u8 g_00428B7A[];

extern u8 g_0042A290[];

extern u8 g_0042A2E0[0x400];

extern u8 g_0042A2E4[];

extern u8 g_0042DC10[0x400];

extern u8 g_0042F6B0[0x400];

extern u8 g_0042F910[0x400];

extern u8 g_0043C120[0x400];

extern u8 g_0043C41C[];

extern u8 g_0043C47C[];

extern u8 g_0043C480[];

extern u8 g_0043C524[];

extern u8 g_0043C534[];

extern u8 g_0043C5A8[];

extern u8 g_0043C6DC[];

extern u8 g_0043C73C[];

extern u8 g_0043CB24[];

extern u8 g_0043CB28[];

extern u8 g_0043CB2C[];

extern u8 g_0043CB30[];

extern u8 g_0043CC90[];

extern u8 g_0043CC94[];

extern u8 g_0043CC98[];

extern u8 g_0043CC9C[];

extern u8 g_0043FDB0[0x10];

extern u8 g_0043FE2F[0x3D];

extern u8 g_0043FE60[];
extern u8 g_0043FE40[];

extern u8 g_00440620[];

extern u8 g_00440627[];

extern u8 g_0044062E[];

extern u8 g_00440638[0x6C];

extern u8 g_00440750[];

extern u8 g_00440810[];

extern u8 g_00440950[0x10];

extern u8 g_00440960[0x168];

extern u8 g_00440B70[0x28];

extern u8 g_004416D0[];

extern u8 g_00441D44[];

extern u8 g_00442030[0xC];

extern u8 g_00442080[0x400];

extern u8 g_004420B0[0x400];

extern u8 g_00442370[];

extern u8 g_00442BF0[];

extern u8 g_00448410[0x17];

extern u8 g_004562F8[];

extern u8 g_0045B6B8[0x1C];

extern u8 g_0045BC50[0x68];

extern u8 g_0045C478[];

extern u8 g_0045C4A8[0xC];

extern u8 g_0045CC7C[0x4];

extern u8 g_0045CDB8[0x4];

extern u8 g_0045D2A0[0x2C];

extern u8 g_0045D2C0[0x4];

extern u8 g_0045D4A0[0x4];

extern u8 g_0045D610[0x4];

extern u8 g_0045D7FC[0x4];

extern u8 g_0050074C[0xA2];

extern u8 g_00560810[];

extern u8 g_0056CCA4[0x29];

extern u8 g_0056CCBC[];

extern u8 g_0056CCC8[];

extern u8 g_00574DE0[0x10];

extern u8 g_00574E70[0x10];

extern u8 g_00574F3A[];

extern u8 g_00574F78[];

extern u8 g_005754A0[0x10];

extern u8 g_005ADD80[0x10];

extern u8 g_005B4D80[0x68];

extern u8 g_005B4FC0[0x68];

extern u8 g_005B5030[];

extern u8 g_005BA694[];

extern u8 g_005BA6A0[];

extern u8 g_005BA7BC[];

extern u8 g_005BA7C4[];

extern u8 g_005BA7E8[0x10];

extern u8 g_005BA7EB[];

extern u8 g_005BA7F4[];

extern u8 g_005BA7F5[];

extern u8 g_005BBF0C[];

extern u8 g_005BBF18[];

extern u8 g_005BBF1C[];

extern u8 g_005BC024[0x44];

extern u8 g_005BD724[];

extern u8 g_005BD740[];

extern u8 g_005BD745[];

extern u8 g_00669D81[];

extern u8 g_00669DB0[0x28];

extern u8 g_00669DB8[0x20];

extern u8 g_00669DE8[0x4C];

extern u8 g_00669E04[];

extern u8 g_00669E24[];

extern u8 g_00669F60[0x40];

extern u8 g_00669F98[0x1C];

extern u8 g_00669F9C[];

extern u8 g_0068F0F0[];

extern u8 g_0068F0F8[];

extern u8 g_00692DA0[0x11];

extern u8 g_00693380[0x14];

extern u8 g_0069395E[];

extern u8 g_00693968[];

extern u8 g_00693970[0x10];

extern u8 g_00693988[];

extern u8 g_0069398C[];

extern u8 g_006939A8[];

extern u8 g_006939AC[];

extern u8 g_006939E9[];

extern u8 g_006939EA[];

extern u8 g_006939F0[];

extern u8 g_006939F4[];

extern u8 g_00693A78[];

extern u8 g_006A1DA4[];

extern u8 g_006A3A44[];

extern u8 g_006A3AAD[];

extern u8 g_006A3AB2[];

extern u8 g_006A3AB4[];

extern u8 g_006A3AB6[];

extern u8 g_006A3AB8[];

extern u8 g_006A3AC8[];

extern u8 g_006A3ACC[];

extern u8 g_006A3AD4[];

extern u8 g_006A3AD9[];

extern u8 g_006A3AE8[];

extern u8 g_006A3AEC[];

extern u8 g_006A95B0[0x10];

extern u8 g_006AA57C[];

extern u8 g_006AA598[];

extern u8 g_006AA5D0[];

extern u8 g_006AA5E0[];

extern u8 g_00730DE0[];

extern u8 g_00730DF8[];

extern u8 g_00730E14[];

extern u8 g_00732220[0x10];

extern u8 g_007325A8[0x10];

extern u8 g_007325F8[];

extern u8 g_00732600[];

extern u8 g_0073260C[];

extern u8 g_0073260E[];

extern u8 g_0073C790[0xA];

extern u8 g_0073DA20[0x10];

extern u8 g_0073DA28[];

extern u8 g_0073DB80[];

extern u8 g_0073DB84[];

extern u8 g_0073DB88[];

extern u8 g_0073DB8C[];

extern u8 g_0073DB90[];

extern u8 g_0073DB94[];

extern u8 g_0073DB98[];

extern u8 g_0073DCA0[];

extern u8 g_0073DCB8[];

extern u8 g_0073DE10[];

extern u8 g_0073DE14[];

extern u8 g_0073DE18[];

extern u8 g_0073DE1C[];

extern u8 g_0073DE20[];

extern u8 g_0073DE24[];

extern u8 g_0073DE28[];

extern u8 g_0073DF30[];

extern u8 g_0075294C[];

extern u8 g_0076EC60[0x40];

extern u8 g_0076F790[0x2C];

extern u8 g_0076F8C0[];

extern u8 g_00772674[];

extern u8 g_007727E0[0x14];

extern u8 g_00772910[0xE3];

extern u8 g_007729C8[];

extern u8 g_007729D0[0x30];

extern u8 g_007729DC[];

extern u8 g_00772A10[0x10];

extern u8 g_00772D48[0x10];

extern u8 g_00772D4C[];

extern u8 g_00772D54[];

extern u8 g_00773440[];

extern u8 g_00773444[];

extern u8 g_0077BE70[0x10];

extern u8 g_0077BE74[];

extern u8 g_0077BE78[];

extern u8 g_0077BE7C[];

extern u8 g_007802A0[0x10];

extern u8 g_00780490[];

extern u8 g_00794590[0x10];

extern u8 g_00795FC1[0x3F];

extern u8 g_00795FC4[0xC];

extern u8 g_00796044[];

extern u8 g_00796048[];

extern u8 g_007991F0[];

extern u8 g_007991F4[];

extern u8 g_007991F8[];

extern u8 g_007991FC[];

extern u8 g_007993C0[0x1C];

extern u8 g_007993C4[0xD];

extern u8 g_00799920[];

extern u8 g_00799924[];

extern u8 g_00799928[];

extern u8 g_0079992A[];

extern u8 g_0079992C[];

extern u8 g_00799A44[];

extern u8 g_00799A68[];

extern u8 g_00799A70[0x7C];

extern u8 g_00799A78[];

extern u8 g_007A05B8[];

extern u8 g_007A0640[0x10];

extern u8 g_007A219B[];

extern u8 g_007A22B8[];

extern u8 g_007A22BC[];

extern u8 g_007B95E0[0x18];

extern u8 g_007B9E70[0xC8];

extern u8 g_007BA8C4[];

extern u8 g_007BC1E0[0x10];

extern u8 g_007BFDC0[0x14];

extern int g_0045CC80;   /* (small data) */

extern int g_0045CDBC;   /* (small data) */

extern u8 g_0045CE40[4];   /* (small data) */



extern int g_0045CEBF;   /* (small data) */

extern int g_0045CF10;   /* (small data) */

extern int g_0045CF14;   /* (small data) */

extern int g_0045CF1A;   /* (small data) */

extern int g_0045CF1E;   /* (small data) */

extern int g_0045CF20;   /* (small data) */

extern int g_0045CF24;   /* (small data) */

extern int g_0045CF50;   /* (small data) */

extern int g_0045CFB0;   /* (small data) */

extern int g_0045D0FB;   /* (small data) */

extern int g_0045D0FF;   /* (small data) */

extern int g_0045D2A8;   /* (small data) */

extern int g_0045D2DC;   /* (small data) */

extern int g_0045D2E0;   /* (small data) */

extern int g_0045D2F0;   /* (small data) */

extern int g_0045D2FC;   /* (small data) */

extern int g_0045D374;   /* (small data) */

extern int g_0045D378;   /* (small data) */

extern int g_0045D3B4;   /* (small data) */

extern int g_0045D3BC;   /* (small data) */

extern int g_0045D3C0;   /* (small data) */

extern int g_0045D3E0;   /* (small data) */

extern int g_0045D438;   /* (small data) */

extern int g_0045D43C;   /* (small data) */

extern int g_0045D440;   /* (small data) */

extern int g_0045D444;   /* (small data) */

extern int g_0045D470;   /* (small data) */

extern int g_0045D4A4;   /* (small data) */

extern int g_0045D4A8;   /* (small data) */

extern int g_0045D4E0;   /* (small data) */

extern int g_0045D4E4;   /* (small data) */

extern int g_0045D50C;   /* (small data) */

extern int g_0045D540;   /* (small data) */

extern int g_0045D544;   /* (small data) */

extern int g_0045D548;   /* (small data) */

extern int g_0045D54C;   /* (small data) */

extern int g_0045D564;   /* (small data) */

extern int g_0045D5C4;   /* (small data) */

extern int g_0045D5CC;   /* (small data) */

extern int g_0045D5D0;   /* (small data) */

extern int g_0045D5D4;   /* (small data) */

extern int g_0045D5E8;   /* (small data) */

extern int g_0045D600;   /* (small data) */

extern int g_0045D620;   /* (small data) */

extern int g_0045D7C0;   /* (small data) */

extern int g_0045D804;   /* (small data) */

extern int g_0045D838;   /* (small data) */

#define g_700000C0 (*(int *)PS2_PTR(0x700000C0))   /* (scratchpad) */

#define g_700000C4 (*(int *)PS2_PTR(0x700000C4))   /* (scratchpad) */

#define g_700000C8 (*(int *)PS2_PTR(0x700000C8))   /* (scratchpad) */

#define g_700000CC (*(int *)PS2_PTR(0x700000CC))   /* (scratchpad) */

#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */

#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */

#define g_70000158 (*(int *)PS2_PTR(0x70000158))   /* (scratchpad) */

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */

#define g_70000160 (*(int *)PS2_PTR(0x70000160))   /* (scratchpad) */

#define g_70000164 (*(int *)PS2_PTR(0x70000164))   /* (scratchpad) */

#define g_70000174 (*(int *)PS2_PTR(0x70000174))   /* (scratchpad) */

#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */

#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */

#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))   /* (scratchpad) */

#define g_70000D6C (*(int *)PS2_PTR(0x70000D6C))   /* (scratchpad) */



int func_0011ED38();

int func_001204B0();

int func_00124A20();

int func_001251A0();

int func_00125450();

int func_00125508();

float func_00136D70(float a);

int func_00136DE8();

void *func_0014F810();
























































int func_002F7D90();

int func_00412020();

int func_00412490();

int func_001206B0(int param_1, int p1);

int func_001207E0(int param_1, int [16]);

void func_00120928(unsigned long long *param_1, int [16]);

int func_00120A40(int [16]);

int func_00120B78(int param_1, int [16], int param_3);

int func_00120D38(char *param_1, char *param_2, u32 *param_3);




int func_00258AC0(u8 *param_1);

int func_00259740(u8 *param_1);













/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */



/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */



/* 0x001D1B50, 0x1B8 bytes. */

void func_001D1B50(u8 *param_1)

{

    int bVar1;

    int iVar6;

    u8 * iVar9;

    long long lVar4;

    int * piVar7;

    u32 uVar2;

    u8 * uVar3;

    unsigned long long uVar5;

    unsigned long long uVar8;



  

  if (((*(u32 *)(g_00669F60 + 0x0)) & 0x14000008) == 0) {

    iVar9 = param_1;

    uVar2 = *(u32 *)PS2_PTR((*(short *)(iVar9 + 0x178) * 0xc0 + 0x6a3ae8));

    if ((uVar2 & 0xc) != 0) {

      bVar1 = (uVar2 & 4) == 0;

      piVar7 = (int *)PS2_PTR(((u32)bVar1 * 4 + 0x6aa5d0));

      if (*piVar7 == 0x1ad) {

        lVar4 = func_001B97E0(bVar1, (unsigned char *)PS2_PTR(*(short *)(iVar9 + 0x178) * 0xc0 + 0x6a3a30));

        if (lVar4 == 0) {

          return;

        }

      }

      else {

        *(u32 *)PS2_PTR(((u32)bVar1 * 4 + 0x6aa5c8)) = 0x5dc;

      }

      iVar6 = *piVar7 * 0x88;

      *(u8 *)(g_006939EA + iVar6) = 0;

      *(u32 *)(g_006939F4 + iVar6) = *(u32 *)(g_006939F4 + iVar6) | 0x101;

      if (*(int *)(g_00693988 + iVar6) != 0) {

        func_001ED160(iVar6 + 0x693970,*(int *)(g_00693988 + iVar6),0);

        *(u32 *)(g_00693988 + iVar6) = 0;

        *(u32 *)(g_006939F4 + iVar6) = *(u32 *)(g_006939F4 + iVar6) | 0x10;

      }

      *(u32 *)(g_006939A8 + iVar6) = 0;

      *(u32 *)(g_006939AC + iVar6) = 0;

      *(u32 *)(g_006939F4 + iVar6) = *(u32 *)(g_006939F4 + iVar6) | 0x10;

      uVar3 = func_0035DCD0(bVar1);

      *(u32 *)(g_0069398C + iVar6) = PS2_ADDR(uVar3);

      *(u32 *)(g_006939F4 + iVar6) = *(u32 *)(g_006939F4 + iVar6) | 0x10;

      if (*(int *)(iVar9 + 0x11c) != 0) {

        if (*(u8 *)(iVar9 + 0x14e) < 2) {

          uVar8 = 0x200;

        }

        else {

          uVar8 = 0;

        }

        g_70000D60 = 0;

        uVar5 = PS2_ADDR(func_0016A170(param_1,0));

        func_001C7DB0(200,(float *)PS2_PTR(uVar5),uVar8);

      }

    }

  }

  return;

}



/* 0x001EC210, 0x84 bytes, matching. */

void func_001EC210(u8 *param_1)
{
    switch (*(u8 *)(param_1 + 0x7a)) {
    case 0:
        func_001EBFC0(param_1, 1);
        break;
    case 1:
        func_001EBEE0(PS2_ADDR(param_1), 1);
        break;
    case 2:
        func_001EBD10(PS2_ADDR(param_1));
        break;
    case 3:
        func_001EBC20(PS2_ADDR(param_1));
        break;
    }
}



/* 0x001ED100, 0x54 bytes, matching. */
int func_001ED100(int param_1, int param_2, int param_3)
{
    return param_3 != 0 ? (param_2 == 0 ? func_001EE210(param_1) : *(u32 *)PS2_PTR(param_2))
                        : (param_2 == 0 ? 0 : func_001ED010((unsigned char *)PS2_PTR(param_1), (int *)PS2_PTR(param_2)));
}



/* 0x001EF6B0, 0x198 bytes. */

int func_001EF6B0(u8 *param_1, u8 *param_2, int param_3, int param_4)

{

    long long lVar3;

    long long lVar4;

    int uVar1;

    u32 uVar2;

    int uVar5;



  

  if (((*(u32 *)(param_1 + 0x80) & 0x20000) == 0) || ((*(u32 *)(param_2 + 0x80) & 0x20000) == 0))

  {

    uVar2 = 0;

  }

  else {

    lVar3 = func_00190D60((unsigned char *)PS2_PTR(param_3));

    lVar4 = func_00190D60((unsigned char *)PS2_PTR(param_4));

    if ((lVar3 == 0) && (lVar4 == 0)) {

      uVar2 = 0;

    }

    else {

      if ((*(char *)(param_1 + 0x7b) == '\x04') || (uVar5 = 3, *(char *)(param_1 + 0x7b) == '\x03'))

      {

        uVar5 = 1;

      }

      uVar1 = func_0018F6F0((short unsigned int *)PS2_PTR(param_3),(short unsigned int *)PS2_PTR(param_4),0);

      if (uVar5 < uVar1) {

        uVar2 = 0;

      }

      else {

        if ((lVar3 != lVar4) && (lVar3 = func_001F4580((float *)PS2_PTR(*(int *)PS2_PTR(*(int *)(param_1 + 0x14) * 0xc0 + 0x6a3a44) + 0x90), (float *)PS2_PTR(*(int *)PS2_PTR(*(int *)(param_2 + 0x14) * 0xc0 + 0x6a3a44) + 0x90)), lVar3 == 0)) {

          return 0;

        }

        uVar2 = 1;

      }

    }

  }

  return uVar2;

}



/* 0x00206080, 0x210 bytes. */

void func_00206080(u8 *param_1)

{

    int iVar4;

    u8 * iVar6;

    u32 uVar1;

    u32 uVar2;

    u32 uVar3;

    int uVar5;

    u32 uVar7;



  

  iVar6 = param_1;

  *(u32 *)(iVar6 + 0xbc) = *(u32 *)(iVar6 + 0xbc) & 0xfff8003f;

  *(u8 *)(iVar6 + 0x7d) = 0;

  if ((*(u32 *)(iVar6 + 0xb8) & 0x2000) == 0) {

    iVar4 = PS2_ADDR(func_001F14E0(iVar6));

    if ((*(u32 *)(iVar6 + 0xb8) & 0x10) == 0) {

      if ((*(int *)(iVar6 + 0x10) == 0) || ((*(u32 *)PS2_PTR((*(int *)(iVar6 + 0x10) + 0x84)) & 0x200) == 0)

         ) {

        g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;

        uVar7 = (u32)*(u8 *)((u8 *)PS2_PTR(iVar4) + 0xd) + ((g_7000015C >> 0x10) & 0xFFFF) % 0x28;

      }

      else {

        uVar7 = (0x14 - (u32)*(u8 *)(iVar6 + 0x7b)) * 4;

      }

      uVar7 = uVar7 & 0xff;

      if ((*(u32 *)(iVar6 + 0xb8) & 0x1000) == 0) {

        iVar4 = *(int *)(iVar6 + 0x14);

        *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x13c) = 0;

        uVar3 = g_700000CC;

        uVar2 = g_700000C8;

        uVar1 = g_700000C4;

        *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1d0) = g_700000C0;

        *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1d4) = uVar1;

        *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1d8) = uVar2;

        *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1dc) = uVar3;

        if (*(char *)PS2_PTR((*(int *)(iVar6 + 0x68) + 0x1c)) == '\x02') {

          func_00204CD0(param_1,0x80000);

        }

      }

      else {

        func_00236ED0(param_1);

      }

    }

    else {

      uVar7 = (u32)*(u8 *)((u8 *)PS2_PTR(iVar4) + 0xd);

      iVar4 = *(int *)(iVar6 + 0x14);

      *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x13c) = 0;

      uVar3 = g_700000CC;

      uVar2 = g_700000C8;

      uVar1 = g_700000C4;

      *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1d0) = g_700000C0;

      *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1d4) = uVar1;

      *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1d8) = uVar2;

      *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x1dc) = uVar3;

      func_00204D00(param_1,0x10);

    }

  }

  else {

    iVar4 = (u32)*(u8 *)(iVar6 + 0x7b) * 7;

    uVar7 = *(u32 *)PS2_PTR((*(int *)(iVar6 + 0x68) + 0x28));

    if ((uVar7 & 0x40) == 0) {

      if ((uVar7 & 0x80) == 0) {

        uVar7 = 0;

      }

      else {

        uVar7 = (u32)(u8)((g_00441D44 + 0x2))[iVar4];

      }

    }

    else {

      uVar7 = (u32)(u8)((g_00441D44 + 0x0))[iVar4];

    }

  }

  if (uVar7 == 0) {

    *(u16 *)(iVar6 + 0x78) = 0;

  }

  else {

    uVar7 = (uVar7 * 0x32) / 0x3c;

    uVar5 = (u16)uVar7;

    if (uVar7 == 0) {

      uVar5 = 1;

    }

    *(u16 *)(iVar6 + 0x78) = uVar5;

  }

  return;

}



/* MISSING ['0x45d2c0'] */



/* 0x0020CC60, 0x160 bytes, matching. */
int func_0020CC60(int param_1, int param_2, u8 *param_3, u8 *param_4)
{
    u8 cVar2;
    int iVar3;
    int uVar1;
    u32 uVar4;

    uVar1 = *(u16 *)(param_3 + 0x54);
    iVar3 = func_00207D80(*(u16 *)param_4);
    uVar4 = func_001FF100(uVar1, 0);
    cVar2 = func_001FF290((short unsigned int *)(param_4), uVar4);
    if (cVar2 == 2) {
        param_2 = PS2_ADDR(func_0020B890((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(param_2), (short unsigned int *)(param_4)));
    }
    else if (cVar2 == 1) {
        param_2 = PS2_ADDR(func_0020B7A0((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(param_2), param_3, (short unsigned int *)(param_4)));
    }
    else {
        uVar4 = func_001FF100(uVar1, 1);
        cVar2 = func_001FF260((short unsigned int *)(param_4), uVar4);
        if (cVar2 == 2) {
            param_2 = PS2_ADDR(func_0020B7A0((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(param_2), param_3, (short unsigned int *)(param_4)));
        }
        else {
            cVar2 = func_001FF100(uVar1, 10);
            if (cVar2 != 0 && func_0027F140(cVar2) < 2)
                return PS2_ADDR(func_0020B7A0((unsigned char *)PS2_PTR(param_1), (unsigned char *)PS2_PTR(param_2), param_3, (short unsigned int *)(param_4)));
            param_2 = param_2 + iVar3 * 0x20;
        }
    }
    return param_2;
}



/* MISSING ['0x45cdb8', '0x45d4a0'] */



/* 0x00229140, 0x1AC bytes. */

void func_00229140(void)

{

    int bVar1;

    int iVar3;

    u8 * iVar4;

    int * piVar5;

    u32 * puVar2;

    u32 uVar6;



  

  puVar2 = (u32 *)PS2_PTR(g_70000158);

  iVar3 = 0x6f;

  bVar1 = true;

  if ((0 < g_0045CDBC) && (g_0045CDBC < 3)) {

    (*(int *)PS2_PTR(g_70000158)) = 0x30000004;

    puVar2[1] = PS2_ADDR((g_0040E720 + 0x20));

    puVar2[2] = 0x11000000;

    puVar2[3] = 0x50000004;

    puVar2 = (u32 *)PS2_PTR(func_00228B40(puVar2 + 4));

  }

  *puVar2 = 0x30000002;

  puVar2[1] = PS2_ADDR((g_0040E720 + 0x0));

  puVar2[2] = 0x11000000;

  piVar5 = (int *)PS2_PTR(0x749d40);

  puVar2[3] = 0x50000002;

  uVar6 = 0;

  puVar2 = puVar2 + 4;

  do {

    if (*piVar5 != 0) {

      iVar4 = (u8 *)PS2_PTR(piVar5[0xc]);

      if ((*(int *)(iVar4 + 0x3c) != iVar3) || (bVar1)) {

        iVar3 = *(int *)(iVar4 + 0x3c);

        puVar2 = func_00229340(puVar2,*(u32 *)(iVar4 + 0x10),iVar3);

        bVar1 = false;

      }

      puVar2 = (u32 *)PS2_PTR(func_00228A00(puVar2,PS2_ADDR(piVar5)));

    }

    uVar6 = uVar6 + 1;

    piVar5 = piVar5 + 0x58;

  } while (uVar6 < 2);

  *puVar2 = 0x10000002;

  puVar2[1] = 0;

  puVar2[2] = 0x11000000;

  puVar2[3] = 0x50000002;

  *(unsigned long long *)(puVar2 + 4) = 0x1000000000008001;

  *(unsigned long long *)(puVar2 + 6) = 0xe;

  iVar3 = func_00100FB0();

  *(long long *)(puVar2 + 8) = (long long)(iVar3 + -1) << 0x10 | (long long)(func_00100FC0() + -1) << 0x30;

  *(unsigned long long *)(puVar2 + 10) = 0x40;

  g_70000158 = PS2_ADDR(puVar2 + 0xc);

  return;

}



/* 0x0022ECD0, 0x230 bytes. */

void func_0022ECD0(int param_1)

{

    int iVar4;

    u32 * puVar1;

    unsigned long long uVar3;



  u32 *puVar2;

  

  puVar1 = (u32 *)PS2_PTR(g_70000158);

  iVar4 = g_70000150 * 0x250;

  if (((*(u32 *)(g_00669F60 + 0x0)) & 0x100000) == 0) {

    g_0045D470 = param_1;

  }

  else {

    g_0045D470 = 2;

  }

  (*(int *)PS2_PTR(g_70000158)) = 0x30000003;

  puVar1[1] = 0x74a1c0;

  puVar1[2] = 0x13000000;

  puVar1[3] = 0x51000003;

  puVar1[4] = 0x10000002;

  puVar1[5] = 0;

  puVar1[6] = 0x11000000;

  puVar1[7] = 0x50000002;

  *(unsigned long long *)(puVar1 + 8) = 0x1000000000008001;

  *(unsigned long long *)(puVar1 + 10) = 0xe;

  uVar3 = func_00100FE0();

  *(unsigned long long *)(puVar1 + 0xc) = uVar3 & 0xffffffff | 0x13a000000;

  *(unsigned long long *)(puVar1 + 0xe) = 0x4e;

  puVar2 = (u32 *)PS2_PTR(func_002185B0(7,0));

  puVar1[0x10] = 0x10000002;

  puVar1[0x11] = 0;

  puVar1[0x12] = 0x11000000;

  puVar1[0x13] = 0x50000002;

  *(unsigned long long *)(puVar1 + 0x14) = 0x1000000000008001;

  *(unsigned long long *)(puVar1 + 0x16) = 0xe;

  *(unsigned long long *)(puVar1 + 0x18) = (unsigned long long)(*puVar2 & 0xFFFFFF);

  *(unsigned long long *)(puVar1 + 0x1a) = 0x3d;

  puVar1[0x1c] = 0x30000025;

  puVar1[0x1d] = iVar4 + param_1 * 0x4a0 + 0x74a1f0;

  puVar1[0x1e] = 0x13000000;

  puVar1[0x1f] = 0x51000025;

  puVar1[0x20] = 0x10000002;

  puVar1[0x21] = 0;

  puVar1[0x22] = 0x11000000;

  puVar1[0x23] = 0x50000002;

  *(unsigned long long *)(puVar1 + 0x24) = 0x1000000000008001;

  *(unsigned long long *)(puVar1 + 0x26) = 0xe;

  uVar3 = func_00100FE0();

  *(unsigned long long *)(puVar1 + 0x28) = uVar3 & 0xffffffff | 0x3a000000;

  *(unsigned long long *)(puVar1 + 0x2a) = 0x4e;

  g_70000158 = PS2_ADDR(puVar1 + 0x2c);

  return;

}



/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */



/* MISSING ['0x669de8', '0x669e30'] */



/* 0x002554B0, 0x11C bytes. */

void func_002554B0(u8 *param_1)

{

    int iVar1;




  

  iVar1 = *(int *)(param_1 + 0x38);

  func_00255430(PS2_ADDR(param_1));

  *(u32 *)(param_1 + 0x20) = 0x42be0000;

  func_0017A920((unsigned char *)PS2_PTR(func_00254080(0)));

  (*(float *)(g_0076EC60 + 0x0)) = (*(float *)(g_005B4D80 + 0x0));

  (*(float *)(g_0076EC60 + 0x4)) = (*(float *)(g_005B4D80 + 0x4));

  (*(float *)(g_0076EC60 + 0x8)) = (*(float *)(g_005B4D80 + 0x8));

  (*(float *)(g_0076EC60 + 0xC)) = (*(float *)(g_005B4D80 + 0x10));

  (*(float *)(g_0076EC60 + 0x10)) = (*(float *)(g_005B4D80 + 0x14));

  (*(float *)(g_0076EC60 + 0x14)) = (*(float *)(g_005B4D80 + 0x18));

  (*(float *)(g_0076EC60 + 0x18)) = (*(float *)(g_005B4D80 + 0x64));

  (*(float *)(g_0076EC60 + 0x1C)) = (*(float *)(g_005B4D80 + 0x60));

  func_00254330(g_0076EC40, PS2_ADDR(g_005B4BC0), iVar1, iVar1 + 0x40);

  func_0020EFB0(((float *)g_00410AC0)[*(int *)(param_1 + 4)], (float *)(param_1 + 0x90),
               (float *)(g_00410A80 + *(int *)(param_1 + 4) * 0x10));

  g_0045D374 = 1;

  return;

}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* 0x00256310, 0x26C bytes, matching. Starts a duel frame: the two screen corners are copied to the duel's
 * record (0x0076EC60), the four gauges read their officers' life, the two bars are set. */
/* Copies a screen corner (position, target, two angles) to the duel's own record. */
#define CORNER_COPY(d, s) \
    do { \
        *(float *)((d) + 0x00) = *(float *)((s) + 0x00); \
        *(float *)((d) + 0x04) = *(float *)((s) + 0x04); \
        *(float *)((d) + 0x08) = *(float *)((s) + 0x08); \
        *(float *)((d) + 0x0C) = *(float *)((s) + 0x10); \
        *(float *)((d) + 0x10) = *(float *)((s) + 0x14); \
        *(float *)((d) + 0x14) = *(float *)((s) + 0x18); \
        *(float *)((d) + 0x18) = *(float *)((s) + 0x64); \
        *(float *)((d) + 0x1C) = *(float *)((s) + 0x60); \
    } while (0)
#ifdef SW2E_PC
#define GAUGE_SET(d, i) \
    func_0020EFB0(((float *)g_00410AC0)[i], (float *)(d), (float *)PS2_PTR(0x410A80 + (i) * 0x10))
#else
#define GAUGE_SET(d, i) \
    func_0020EFB0((float *)(d), ((float (*)[4])g_00410A80)[i], ((float *)g_00410AC0)[i])
#endif
typedef struct { u8 b[0x400]; } Corners;
extern Corners g_005B4E00;
void func_00256310(u8 *param_1)
{
    int i;
    u8 *d;
    u8 *s;
#ifndef SW2E_PC
    void func_0020EFB0(float *, float *, float);
#endif

    func_00255430(PS2_ADDR(param_1));
    func_002EB210();
    CORNER_COPY(g_0076EC60, g_005B4D80);
    *(float *)(param_1 + 0x20) = 500.0f;
    *(int *)(param_1 + 0x28) = 8;
    *(int *)(param_1 + 0x2C) = 8;
    *(int *)(param_1 + 0x30) = 8;
    for (i = 0; i < 2; i++)
        func_0017A920((unsigned char *)PS2_PTR(func_00254080(i)));
    CORNER_COPY(g_0076EC60, g_005B4D80);
    s = (u8 *)&g_005B4E00;
    d = g_0076EC60 + 0x20;
    CORNER_COPY(d, s + 0x1C0);
    for (i = 0; i < 4; i++) {
        int o = ((int *)param_1)[i + 14];
        if (o != 0)
            *(float *)(param_1 + i * 4 + 0x4C) = *(float *)((u8 *)PS2_PTR(o) + 0x54);
        *(int *)(param_1 + i * 4 + 0x5C) = 0;
    }
    *(u32 *)(param_1 + 4) = 0;
    GAUGE_SET(param_1 + 0x90, *(u32 *)(param_1 + 4));
    *(u32 *)(param_1 + 4) = 1;
    GAUGE_SET(param_1 + 0xC0, *(u32 *)(param_1 + 4));
    g_0045D374 = 1;
}

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */



/* 0x00258920, 0x120 bytes. */

void func_00258920(u8 *param_1)

{

    int iVar1;




  

  iVar1 = *(int *)(param_1 + 0x38);

  func_00255430(PS2_ADDR(param_1));

  *(u32 *)(param_1 + 0x20) = 0x43fa0000;

  func_002EB210();

  func_0017A920((unsigned char *)PS2_PTR(func_00254080(0)));

  (*(float *)(g_0076EC60 + 0x0)) = (*(float *)(g_005B4D80 + 0x0));

  (*(float *)(g_0076EC60 + 0x4)) = (*(float *)(g_005B4D80 + 0x4));

  (*(float *)(g_0076EC60 + 0x8)) = (*(float *)(g_005B4D80 + 0x8));

  (*(float *)(g_0076EC60 + 0xC)) = (*(float *)(g_005B4D80 + 0x10));

  (*(float *)(g_0076EC60 + 0x10)) = (*(float *)(g_005B4D80 + 0x14));

  (*(float *)(g_0076EC60 + 0x14)) = (*(float *)(g_005B4D80 + 0x18));

  (*(float *)(g_0076EC60 + 0x18)) = (*(float *)(g_005B4D80 + 0x64));

  (*(float *)(g_0076EC60 + 0x1C)) = (*(float *)(g_005B4D80 + 0x60));

  func_00254330(g_0076EC40, PS2_ADDR(g_005B4BC0), iVar1, iVar1 + 0x40);

  func_0020EFB0(((float *)g_00410AC0)[*(int *)(param_1 + 4)], (float *)(param_1 + 0x90),
               (float *)(g_00410A80 + *(int *)(param_1 + 4) * 0x10));

  g_0045D374 = 1;

  return;

}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* 0x00259400, 0x26C bytes, matching. The same for the other duel mode. */
void func_00259400(u8 *param_1)
{
    int i;
    u8 *d;
    u8 *s;
#ifndef SW2E_PC
    void func_0020EFB0(float *, float *, float);
#endif

    func_00255430(PS2_ADDR(param_1));
    func_002EB210();
    CORNER_COPY(g_0076EC60, g_005B4D80);
    *(float *)(param_1 + 0x20) = 500.0f;
    *(int *)(param_1 + 0x28) = 8;
    *(int *)(param_1 + 0x2C) = 8;
    *(int *)(param_1 + 0x30) = 8;
    for (i = 0; i < 2; i++)
        func_0017A920((unsigned char *)PS2_PTR(func_00254080(i)));
    CORNER_COPY(g_0076EC60, g_005B4D80);
    s = (u8 *)&g_005B4E00;
    d = g_0076EC60 + 0x20;
    CORNER_COPY(d, s + 0x1C0);
    for (i = 0; i < 4; i++) {
        int o = ((int *)param_1)[i + 14];
        if (o != 0)
            *(float *)(param_1 + i * 4 + 0x4C) = *(float *)((u8 *)PS2_PTR(o) + 0x54);
        *(int *)(param_1 + i * 4 + 0x5C) = 0;
    }
    *(u32 *)(param_1 + 4) = 0;
    GAUGE_SET(param_1 + 0x90, *(u32 *)(param_1 + 4));
    *(u32 *)(param_1 + 4) = 1;
    GAUGE_SET(param_1 + 0xC0, *(u32 *)(param_1 + 4));
    g_0045D374 = 1;
}

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */



/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* 0x00271E70, 0x294 bytes. */

int func_00271E70(u8 *param_1)

{

    int iVar10;

    u8 * iVar2;

    u8 * iVar9;

    long long lVar6;

    u8 * puVar8;

    u32 uVar1;

    u32 uVar3;

    u32 uVar4;

    u32 uVar5;

    unsigned long long uVar7;



  

  iVar9 = param_1;

  uVar1 = *((u32 *)PS2_PTR(*(ps2ptr *)(iVar9 + 0x6c)));

  if ((uVar1 & 0x80000000) != 0) {

    return 0;

  }

  if ((uVar1 & 0x80000) != 0) {

    lVar6 = func_00271CF0(param_1,uVar1);

    if (lVar6 != 0) {

      *(int *)(iVar9 + 0x6c) = *(int *)(iVar9 + 0x6c) + 4;

      uVar7 = func_00271E70(param_1);

      return uVar7;

    }

    if ((uVar1 & 0x80007) == 0) {

      if ((uVar1 & 0x80005) != 0) {

        func_00204BB0(param_1);

      }

    }

    else if ((*(int *)(iVar9 + 0x70) == 0x1f) || (*(int *)(iVar9 + 0x70) == 0x1e)) {

      return 0;

    }

    return 1;

  }

  iVar2 = (u8 *)PS2_PTR(*(int *)(iVar9 + 0x14));

  if (((uVar1 & 0x800000) == 0) && (*(u32 *)(iVar9 + 0x74) == (u32)*((u16 *)PS2_PTR(*(ps2ptr *)(iVar2 + 0x210)))))

  {

    return 1;

  }

  if ((uVar1 & 0x100000) == 0) {

    if ((uVar1 & 0x40000) != 0) {

      *(u32 *)(iVar2 + 0x13c) = 0;

      uVar5 = g_700000CC;

      uVar4 = g_700000C8;

      uVar3 = g_700000C4;

      *(u32 *)(iVar2 + 0x1d0) = g_700000C0;

      *(u32 *)(iVar2 + 0x1d4) = uVar3;

      *(u32 *)(iVar2 + 0x1d8) = uVar4;

      *(u32 *)(iVar2 + 0x1dc) = uVar5;

    }

    if ((uVar1 & 0x200000) == 0) {

      *(u32 *)(iVar9 + 0xbc) = *(u32 *)(iVar9 + 0xbc) & 0xffefffff;

    }

    else {

      *(u32 *)(iVar9 + 0xbc) = *(u32 *)(iVar9 + 0xbc) | 0x100000;

    }

    if ((uVar1 & 0x10000) != 0) {

      func_00204BB0(param_1);

    }

    if (((uVar1 & 0x20000) != 0) && ((uVar1 & 0x7fff) != 0)) {

      func_00204D00(param_1, uVar1 & 0x7fff);

    }

    if ((uVar1 & 0x400000) != 0) {

      func_00204CD0(param_1,0x1000000);

    }

  }

  else {

    puVar8 = (u8 *)PS2_PTR(uVar1 & 0xff7fffff);

    if (PS2_ADDR(puVar8) == 0x100004) {

      func_00204B60(param_1,0x10);

    }

    else if (puVar8 == (g_00100001 + 0x2)) {

      func_00204B60(param_1,0x40000);

    }

    else if (puVar8 == (g_00100001 + 0x1)) {

      func_00204C50(param_1);

    }

    else {

      if (puVar8 != (g_00100001 + 0x0)) {

        iVar10 = *(int *)(iVar9 + 0x6c);

        goto LAB_002720cc;

      }

      func_00204B60(param_1,0x100020);

    }

  }

  iVar10 = *(int *)(iVar9 + 0x6c);

LAB_002720cc:

  *(int *)(iVar9 + 0x6c) = iVar10 + 4;

  *(u32 *)(iVar9 + 0x74) = (u32)*((u16 *)PS2_PTR(*(ps2ptr *)(iVar2 + 0x210)));

  *(u16 *)(iVar9 + 0x78) = 100;

  return 1;

}



/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */



/* Map object kinds (0x30 bytes each) and the objects' 3-byte records. */
typedef enum { KIND_0, KIND_COUNT = 0x30 } KindIndex;
#ifndef SW2E_PC
int func_002C3540_int(int k);              /* the caller does not mask the byte */
#define func_002C3540 func_002C3540_int
#endif
typedef struct { u8 head[0x28]; ps2ptr set; u8 rest[4]; } MapKind;
typedef struct { u8 kind, b, data[1]; } KindRecord;
extern MapKind g_0043FE40_kinds[];


/* 0x0027E220, 0x234 bytes, matching. Sets option `param_1` to `param_2`: 0 only keeps it, 1 is also passed to
 * the objects of its kind (their `set` handler), then selects one node of the scenario's group (class
 * 2) and hides the others (class 3). */
void func_0027E220(int param_1, int param_2)
{
    u8 kind;
    MapKind *cls;
    KindRecord *r;
    int index, v;
    u32 node;
    KindIndex i, k;
    u32 other;

    if (param_1 >= 0 && param_1 <= 0) {
        ((u8 *)&g_0045D544)[param_1] = param_2;
    } else if (param_1 > 0 && param_1 < 2) {
        kind = (g_0043FE2F + param_1)[0];
        cls = &g_0043FE40_kinds[kind];
        if (cls->set != 0) {
            for (i = 1; i < (u32)g_0045D564; i++) {
                r = &((KindRecord *)PS2_PTR(g_0045D540))[i];
                if (r->kind == kind)
                    ((void (*)(int, u8 *, int))PS2_FUNC(cls->set))(i, r->data, param_2 & 0xFF);
            }
        }
    }
    if (param_1 == 1) {
        if (param_2 < 3) {
            if (*(int *)(g_00669DB8 + 0) == 2)
                index = ((int *)(g_00669DB8 + 8))[*(int *)(g_00669DB8 + 0x1E0) % 5];
            else
                index = *(int *)(g_00669DB8 + 8);
            v = *(int *)PS2_PTR(0x00669DB8);
            if (v == 2)
                index = 0x54;
            else if (v == 3)
                index = 0x55;
            node = func_002C3540(((u8 *)PS2_PTR(param_2 + (*(int *)g_005BA694 + index * 100)))[8]);
            if (node != 0)
                func_0027F160(node, 2);
        } else {
            node = 0;
        }
        for (k = 0; k < 0x30; k++) {
            other = func_002C3540(k);
            if (other != 0 && other != node)
                func_0027F160(other, 3);
        }
    }
}



/* 0x0027FC60, 0xB4 bytes, matching. */

int func_0027FC60(u8 *param_1)

{

    u32 uVar3;

    int iVar2;

    u8 * iVar4;

    int uVar1;



  

  func_00118850(param_1,0x100);

  uVar3 = 1;

  iVar4 = param_1;

  if (1 < (u32)g_0045D564) {

    iVar2 = 3;

    do {

      u32 fn = *(u32 *)(g_0043FE40 + (u32)*(u8 *)PS2_PTR(g_0045D540 + iVar2) * 0x30 + 0x20);



      if (fn != 0) {

        uVar1 = ((int (*)(int, u8 *))PS2_FUNC(fn))(uVar3,(u8 *)PS2_PTR(g_0045D540 + iVar2) + 2);

        *(u8 *)(iVar4 + uVar3) = uVar1;

      }

      uVar3 = uVar3 + 1;

      iVar2 = iVar2 + 3;

    } while (uVar3 < g_0045D564);

  }

  *(u8 *)(iVar4 + 0xfa) = *(u8 *)&g_0045D544;

  return PS2_ADDR(iVar4 + 0x100);

}



/* 0x002863C0, 0x20 bytes, matching. */

int func_002863C0(int param_1, int param_2)

{

  return PS2_ADDR(func_002CC130((long long unsigned int *)PS2_PTR(param_1),param_2,7,0));

}



/* 0x002875F0, 0x414 bytes. */

void func_002875F0(int param_1, int param_2, u8 *param_3, u8 *param_4)

{

    float afStack_50[8];

    float afStack_70[8];

    float afStack_90[8];

    u32 auStack_30[4];

    float fVar9;

    int iVar3;

    int iVar6;

    int iVar7;

    float * pfVar1;

    float * pfVar2;

    float * pfVar4;

    u32 * puVar5;

    u32 * puVar8;

    u32 uStack_10;

    u32 uStack_14;

    u32 uStack_18;

    u32 uStack_1c;

    u32 uStack_20;



  

  puVar5 = auStack_30;

  iVar7 = 0;

  pfVar4 = afStack_50;

  auStack_30[0] = (*(u32 *)(g_004112A0 + 0x0));

  auStack_30[1] = (*(u32 *)(g_004112A0 + 0x4));

  auStack_30[2] = (*(u32 *)(g_004112A0 + 0x8));

  auStack_30[3] = (*(u32 *)(g_004112A0 + 0xC));

  pfVar2 = afStack_70;

  uStack_20 = (*(u32 *)(g_004112A0 + 0x10));

  uStack_1c = (*(u32 *)(g_004112A0 + 0x14));

  uStack_18 = (*(u32 *)(g_004112A0 + 0x18));

  uStack_14 = (*(u32 *)(g_004112A0 + 0x1C));

  uStack_10 = (*(u32 *)(g_004112A0 + 0x20));

  pfVar1 = afStack_90;

  iVar3 = PS2_ADDR(param_4);

  do {

    fVar9 = (float)*(u32 *)(param_3 + 8) / (float)*puVar5;

    *pfVar4 = fVar9;

    if ((fVar9 < 0.0f) || (1.0f < fVar9)) {

      *pfVar4 = 0.0f;

    }

    fVar9 = (float)*(u32 *)((u8 *)PS2_PTR(iVar3) + 8) / (float)*puVar5;

    *pfVar2 = fVar9;

    if ((fVar9 < 0.0f) || (1.0f < fVar9)) {

      *pfVar2 = 0.0f;

    }

    fVar9 = (float)(u32)(*(int *)((u8 *)PS2_PTR(iVar3) + 8) - *(int *)(param_3 + 8)) / (float)*puVar5;

    *pfVar1 = fVar9;

    if ((fVar9 < 0.0f) || (1.0f < fVar9)) {

      *pfVar1 = 0.0f;

    }

    iVar7 = iVar7 + 1;

    puVar5 = puVar5 + 1;

    param_3 = param_3 + 4;

    pfVar4 = pfVar4 + 1;

    iVar3 = iVar3 + 4;

    pfVar2 = pfVar2 + 1;

    pfVar1 = pfVar1 + 1;

  } while (iVar7 < 8);

  func_001A85D0((float)*(u32 *)(param_4 + 4) / 99999.0f,0,1.0f,param_1 + (*(u32 *)(g_00440750 + 0x0)),

               param_2 + (*(u32 *)(g_00440750 + 0x4)),0,5,5,0x60,0);

  func_002C5AE0(g_00772670);

  iVar3 = 0;

  pfVar4 = afStack_70;

  pfVar2 = afStack_90;

  pfVar1 = afStack_50;

  puVar8 = (u32 *)((g_00440750 + 0x0));

  do {

    iVar7 = iVar3 + 6;

    if (10 < iVar7) {

      iVar7 = 10;

    }

    iVar6 = iVar3 + 0xd;

    if (0x11 < iVar6) {

      iVar6 = 0x11;

    }

    func_001A8EB0(*pfVar1,*pfVar2,*pfVar4,1.0f,param_1 + puVar8[6],param_2 + puVar8[7],0,iVar7,

                 iVar6,iVar6,0x60,0, 0x80, g_00772670[4]);

    iVar3 = iVar3 + 1;

    pfVar4 = pfVar4 + 1;

    pfVar2 = pfVar2 + 1;

    pfVar1 = pfVar1 + 1;

    puVar8 = puVar8 + 3;

  } while (iVar3 < 8);

  return;

}

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */



/* 0x00288990, 0x104 bytes. */
extern u16 g_007727E2[];
extern u16 g_007727E4[];
extern u16 g_007727E6[];
extern u16 g_007727E8[];
extern u16 g_007727EA[];
extern u16 g_007727EC[];
extern u16 g_007727EE[];
extern u8 g_007727F0[];
extern u8 g_007727F1[];
extern u8 g_007727F2[];
extern u8 g_007727F3[];
extern u32 g_00772914[];
extern u32 g_00772918[];
extern u32 g_00772920[];
extern u32 g_00772924[];
extern u32 g_00772928[];
extern u32 g_00772930[];
extern u32 g_00772934[];
extern u8 g_00772938[];
extern u8 g_00772939[];
extern u8 g_0077293A[];
extern u8 g_0077293B[];
extern u32 g_007729CC[];
extern u8 g_007729F2[];

void func_00288990(void)

{

  g_007729CC[0] = 0;

  g_007729F2[0] = 0;

  g_00772930[0] = 0xbfc90fdb;

  g_00772938[0] = 0x80;

  *(u32 *)g_00772910 = 0x3fc00000;

  g_00772914[0] = 0x3fc00000;

  g_00772918[0] = 0x3fc00000;

  g_00772934[0] = 0;

  g_00772920[0] = 0x3f800000;

  g_00772939[0] = 0x80;

  g_00772928[0] = 0x3f800000;

  g_00772924[0] = 0x3f800000;

  g_0077293B[0] = 0;

  g_0077293A[0] = 0xf;

  *(u16 *)g_007727E0 = 0x71;

  g_007727F0[0] = 0x40;

  g_007727E2[0] = 0x104;

  g_007727EA[0] = 0x104;

  g_007727E4[0] = 0x130;

  g_007727EE[0] = 0x60;

  g_007727E6[0] = 0x60;

  g_007727F3[0] = 0;

  g_007727E8[0] = 0x71;

  g_007727EC[0] = 0x130;

  g_007727F1[0] = 0x80;

  g_007727F2[0] = 5;

  return;

}



/* 0x00288AA0, 0x108 bytes, matching. */
void func_00288AA0(void)
{
  (*(u32 *)(g_00772910 + 0xBC)) = 1;
  (*(u8 *)(g_00772910 + 0xE2)) = 0;
  (*(u32 *)(g_00772910 + 0x20)) = 0xbfc90fdb;
  (*(u8 *)(g_00772910 + 0x28)) = 0x80;
  (*(u32 *)(g_00772910 + 0x4)) = 0x3fc00000;
  (*(u32 *)(g_00772910 + 0x0)) = 0x3fc00000;
  (*(u32 *)(g_00772910 + 0x24)) = 0;
  (*(u32 *)(g_00772910 + 0x8)) = 0x3fc00000;
  (*(u8 *)(g_00772910 + 0x29)) = 0x80;
  (*(u32 *)(g_00772910 + 0x10)) = 0x3f800000;
  (*(u32 *)(g_00772910 + 0x14)) = 0x3f800000;
  (*(u32 *)(g_00772910 + 0x18)) = 0x3f800000;
  (*(u8 *)(g_00772910 + 0x2B)) = 0;
  (*(u8 *)(g_00772910 + 0x2A)) = 0xf;
  (*(u16 *)(g_007727E0 + 0x0)) = 0x71;
  (*(u16 *)(g_007727E0 + 0x2)) = 0x104;
  (*(u16 *)(g_007727E0 + 0x4)) = 0x130;
  (*(u16 *)(g_007727E0 + 0x6)) = 0x60;
  (*(u8 *)(g_007727E0 + 0x13)) = 0;
  (*(u8 *)(g_007727E0 + 0x10)) = 0x40;
  (*(u16 *)(g_007727E0 + 0x8)) = 0x71;
  (*(u16 *)(g_007727E0 + 0xA)) = 0x104;
  (*(u16 *)(g_007727E0 + 0xC)) = 0x130;
  (*(u16 *)(g_007727E0 + 0xE)) = 0x60;
  (*(u8 *)(g_007727E0 + 0x11)) = 0x80;
  (*(u8 *)(g_007727E0 + 0x12)) = 5;
  return;
}



/* 0x0028FB40, 0x84 bytes, matching. Frees the file at +0x20, then the eight at +0x1C down to +0x00 (when set). */
void func_0028FB40(u8 *param_1)
{
    int j;
    int i;
    u8 *q;
    int *e;

    func_00102EC0((unsigned char *)PS2_PTR(*(u32 *)(param_1 + 0x20)));
    q = param_1 + 0x10;
    j = 1;
    do {
        i = 3;
        e = (int *)(q + 0xC);
        do {
            if (*e != 0)
                func_00102EC0((unsigned char *)PS2_PTR(*e));
            i--;
            e--;
        } while (i >= 0);
        j--;
        q -= 0x10;
    } while (j >= 0);
}



/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */



/* A 20-byte record of func_0035DEC0 (copied as a whole). */
typedef struct {
    u8 kind;
    char rest[19];
} Rec296340;

/* The record kind's column: 0x78 gives 3, others their kind modulo 4. */
#define KIND_COLUMN(k) ((k) == 0x78 ? 3 : (k) % 4)

/* 0x00296340, 0x37C bytes, matching. Draws a two-line panel for the record of player
 * `param_6`'s id (its kind's name, param_1's picture by column, param_7's line when < 0x14). */
void func_00296340(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    u32 id = *(u32 *)(g_00669D60 + param_6 * 0x48 + 0x88);
    Rec296340 rec;
    int kind;

    func_002C7310(param_3, param_4, 0, 0xF0, 0x42, 0x80, param_5);
    rec = *(Rec296340 *)func_0035DEC0(id, (u8)func_002F5730(id));
    func_002D67E0(0xB, param_3 + 0x10, param_4 + 0xB, 0, param_5, 0x80);
    kind = rec.kind;
    if ((u8)KIND_COLUMN(kind) >= 3) {
        CALL7_002C5160(16.0f, (char *)PS2_PTR(((ps2ptr *)g_0042DC10)[kind]), param_3 + 0x54, param_4 + 10, 0x60,
                       param_5, 0);
    } else {
        (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        func_00146B40((u8 *)PS2_PTR(((ps2ptr *)g_0042DC10)[kind]), param_3 + 0x54, param_4 + 10, 0x60, 0x10, param_5, 0);
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    }
    if (param_1 != 0)
        func_002CBEC0(*(u32 *)((u8 *)PS2_PTR(param_1) + (u8)KIND_COLUMN(kind) * 4), param_3 + 0xB8, param_4 + 8, 0,
                      0x20, 0x16, param_5, 0x80);
    func_002CA490(param_3, param_4 + 0x22, 0, 0xF0, 2, 0x80, param_5);
    func_002D67E0(0xD, param_3 + 0x10, param_4 + 0x29, 0, param_5, 0x80);
    if (param_7 >= 0 && param_7 < 0x14) {
        (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        func_00146B40(func_003DD440(param_7), param_3 + 0x54, param_4 + 0x29, 0x60, 0x10, param_5, 0);
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
        if (param_2 != 0)
            func_002CE030(param_2, param_3 + 0xB8, param_4 + 0x26, 0x20, 0x16, param_5, param_7 & 0xFF);
    }
}



/* A 3-byte table copied as one object. */
typedef struct { u8 b[3]; } Byte3;

/* 0x00296930, 0x7C bytes, matching. */
void func_00296930(int param_1, u8 *param_2, u8 *param_3)
{
    Byte3 t;
    int bVar1;
    u32 uVar2;

    t = *(Byte3 *)g_0045CE40;
    bVar1 = *(u8 *)(param_2 + 0x79);
    *param_3 = t.b[bVar1];
    if ((*(u32 *)(param_2 + 0x80) & 0x8000000) != 0) {
        uVar2 = PS2_ADDR(func_00372C40(bVar1));
        func_00120928((long long unsigned int *)PS2_PTR(param_1), (int *)PS2_PTR(uVar2));
    }
    else {
        func_003DD710(PS2_ADDR((long long unsigned int *)PS2_PTR(param_1)), param_2);
    }
}



/* 0x00297530, 0xEC bytes, matching. Draws (func_00295070) at the map position of the centre of object
 * `obj`'s cell (func_0034ED90: cell x, z; cells of 5000 units). */
void func_00297530(int obj, int b, int c, int d, int e, int f, int g)
{
    u8 cell[4];
    float pos[2];
    float out[4];

    func_0034ED90((unsigned char *)PS2_PTR(obj), cell);
    pos[0] = (float)(int)cell[0] * 5000.0f + 2500.0f;
    pos[1] = (float)(int)cell[1] * 5000.0f + 2500.0f;
    func_0028EED0(out, pos);
    func_00295070(b, c, d, out, e, f, g, 1);
}



/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */



/* 0x0029A610, 0x278 bytes, matching. Draws a skill list window (`list`: [0] kind, [2] cursor, [3] cursor
 * row, ids from [6]) at (x, y): up to 9 rows, the cursor row marked, faint when the entry
 * cannot be taken (func_0029D000), with a mark on the new ones (func_0029CFB0); a scroll bar
 * when there are more. */
#pragma push
#pragma opt_strength_reduction off
void func_0029A610(int x, int y, int z, int layer, int list_, int tex)
{
    int first;
    u32 count;
    int i;
    int at;
    int name;
    int yy;
    u8 *list = (u8 *)PS2_PTR(list_);
    u32 n;
    int id;
    int plain;
    u8 row;

    plain = list[0] == 2;
    count = func_0029A5C0(list_);
    row = list[3];
    first = list[2] - row;
    n = count > 9 ? 9 : count;
    func_002C7310(x, y, z, 0xA6, n * 0x18 + 0x10, 0x80, layer);
    for (i = 0; (u32)i < n; i++) {
        at = first + i;
        id = list[at + 6];
        if ((u32)id < 0x1F) {
            yy = y + 8 + i * 0x18;
            func_002C80A0(x + 8, yy, z, 0x96, 0x18, 0x80, layer);
            if (list[0] != 0 && i == row)
                func_002C8500(x + 8, yy, z, 0x96, 0x18, 0x80, layer);
            name = id + 0x3B;
            func_003B5820(name, x + 0x12, yy, 0, 0x80, layer);
            func_003E3990((u8 *)PS2_PTR(name), x + 0x34, yy, layer,
                          func_0029D000(list_, at, !plain) != 0 ? 0x80 : 0x40);
            if (plain == 0 && func_0029CFB0(list, at) != 0)
                func_002CE160(tex, x, yy, 0x18, 0x18, 0x80, layer);
        }
    }
    if (n < count)
        func_001A3460(x + 0x9E, y, z, 0x10, 0xE8, 0x80, count, n, first, layer);
}
#pragma pop



/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */



/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */



/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */



/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */



/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */



/* 0x002BCFA0, 0x278 bytes. */

int func_002BCFA0(u8 *param_1, u8 *param_2, int param_3)

{

    int bVar2;

    u8 * iVar10;

    int iVar3;

    long long lVar6;

    u8 * pbVar9;

    int uVar1;

    u32 uVar4;

    u32 uVar5;

    int uVar7;

    unsigned long long uVar8;



  

  iVar3 = PS2_ADDR(param_1 + (u32)*(u8 *)(param_1 + 5) * 0x30);

  pbVar9 = (u8 *)PS2_PTR(iVar3) + 0x10;

  iVar10 = param_2;

  if (*(u8 *)((u8 *)PS2_PTR(iVar3) + 0x21) == *(u8 *)(param_1 + 5)) {

    uVar1 = *(u16 *)(iVar10 + 0x54);

  }

  else {

    pbVar9 = (u8 *)0x0;

    uVar1 = *(u16 *)(iVar10 + 0x54);

  }

  uVar4 = func_001FF100(uVar1,7);

  if ((uVar4 & 0xff) == 0) {

    uVar4 = 0x28;

  }

  else {

    uVar4 = (uVar4 & 0xff) - 1;

  }

  if ((pbVar9 == (u8 *)0x0) || (uVar4 != pbVar9[0x14])) {

    uVar5 = 0;

  }

  else {

    uVar8 = param_3 & 0xff;

    if ((uVar8 == 3) || (uVar8 == 1)) {

      bVar2 = false;

    }

    else if ((uVar8 == 2) || (uVar8 == 0)) {

      bVar2 = true;

    }

    else {

      bVar2 = false;

    }

    if (bVar2) {

      if (g_0045D5E8 == 0) {

        uVar5 = 0;

      }

      else {

        lVar6 = PS2_ADDR(func_0027E990(*(u8 *)(param_1 + 4),param_2,param_3));

        if (lVar6 == 0) {

          uVar5 = 0;

        }

        else {

          *(float *)(pbVar9 + 8) = *(float *)(pbVar9 + 8) * (float)*pbVar9;

          *(float *)(pbVar9 + 0xc) = *(float *)(pbVar9 + 0xc) * (float)*pbVar9;

          *pbVar9 = *pbVar9 + 1;

          *(float *)(pbVar9 + 8) = *(float *)(pbVar9 + 8) + *(float *)(iVar10 + 0x30);

          *(float *)(pbVar9 + 0xc) = *(float *)(pbVar9 + 0xc) + *(float *)(iVar10 + 0x38);

          *(float *)(pbVar9 + 8) = *(float *)(pbVar9 + 8) * (1.0f / (float)*pbVar9);

          *(float *)(pbVar9 + 0xc) = *(float *)(pbVar9 + 0xc) * (1.0f / (float)*pbVar9);

          {

            int d = (int)g_0045D5E8 - 0x799920;

            uVar7 = (u8)((d < 0 ? d + 15 : d) >> 4);

          }

          *(u8 *)((u8 *)PS2_PTR(lVar6) + 10) = uVar7;

          uVar5 = 1;

          *(u8 *)PS2_PTR(g_0045D5E8 + 4) = *(u8 *)(param_1 + 5);

          g_0045D5E8 = *(int *)PS2_PTR(g_0045D5E8);

        }

      }

    }

    else {

      uVar5 = 1;

    }

  }

  return uVar5;

}



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */



/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */



/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */



/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */



/* 0x002D5CE0, 0x2FC bytes, matching. A troop level bar at (x, y), depth z, w x h: its frame (brightness
 * `light`, alpha `alpha`) drawn by the depth of the picture, then the level's own picture
 * (func_002D5FE0). */
static inline void lvbar_blend(unsigned long long alpha, unsigned long long reg, int layer)
{
    u8 *g = func_001050F0();

    *(unsigned long long *)(g + 0x10) = alpha;
    *(unsigned long long *)(g + 0x18) = reg;
    func_00105230(g, layer);
}

void func_002D5CE0(int x, int y, int z, int w, int h, int light, int alpha, int layer, u8 level, u8 got)
{
    u8 *s;
    unsigned long long g;
    int yy;
    int xx;
#ifdef SW2E_PC
#define LVBAR_LEVEL(f, x, y, z, l, a, n, lv, g) func_002D5FE0(f, x, y, z, l, a, n, lv)
#else
#define LVBAR_LEVEL func_002D5FE0
    void func_002D5FE0(float, int, int, int, int, int, int, u8, u8);
#endif

    lvbar_blend(0x8000000044, 0x43, layer);
    lvbar_blend(0x34CC05BD00A, 9, layer);
    s = func_00105860(0x14, 0);
    *(unsigned long long *)(s + 0x18) = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F67);
    g = (u8)light;
    *(unsigned long long *)(s + 0x20) = (unsigned long long)(u8)alpha << 24 | (g << 16 | (g | g << 8)) | 0x3F80000000000000ULL;
    *(unsigned long long *)(s + 0x28) = 0xC081008;
    *(unsigned long long *)(s + 0x38) = 0xD481708;
    yy = y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    *(unsigned long long *)(s + 0x30) = (long long)(0xFFFE - z) << 0x20 | ((long long)(x * 0x10 + 0x7000)
        | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
    yy = (y + h) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    xx = (x + w) * 0x10 + 0x7000;
    *(unsigned long long *)(s + 0x40) = (long long)(0xFFFE - z) << 0x20 | ((long long)xx
        | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
    func_00105900(s, layer);
    LVBAR_LEVEL((float)w / 112.0f, x + 0x14, y + 1, z, light, alpha, layer + 1, level, got);
    lvbar_blend(0, 9, layer);
}



/* 0x002DC510, 0xAC bytes, matching. */
int func_002DC510(u8 *param_1, u32 *param_2)
{
  u8 lv;
  u8 nx;
  int o;
  u32 head;
  u32 v;

  o = *(int *)(param_1 + 0x14);
  v = *param_2;
  head = *(u32 *)g_0045D610;
  lv = func_00245DB0(o, v);
  nx = lv;
  if (nx < 2)
    nx++;
  if (head == 0) {
    func_00245E60(o, v, nx);
  } else {
    u32 *n = (u32 *)PS2_PTR(head);

    *(u32 *)g_0045D610 = n[0];
    n[2] = v;
    ((u8 *)n)[0xC] = lv;
    ((u8 *)n)[0xD] = nx;
    func_00245E60(o, v, 3);
  }
  ((u8 *)PS2_PTR(o))[0x68] = 2;
  return head;
}
/* MISSING ['0x45d610'] */



/* 0x002DC5C0, 0x3C bytes, matching. */

void func_002DC5C0(u8 *param_1)

{

  u32 a = *(u32 *)(param_1 + 0x10);
  u8 *n = (u8 *)PS2_PTR(a);

  func_00245E60(*(int *)(param_1 + 0x14), *(int *)(n + 8), n[0xD]);
  *(u32 *)n = *(u32 *)g_0045D610;
  *(u32 *)g_0045D610 = a;

}

/* MISSING ['0x45d610'] */



/* 0x002DF700, 0x44 bytes, matching. */

int func_002DF700(int param_1, int param_2)

{

  u32 h = (u32)g_0045D600;



  if (h != 0) {

    u32 *n = (u32 *)PS2_PTR(h);



    g_0045D600 = n[0];

    n[1] = 0;

    func_00118AC0(n + 2, (unsigned char *)PS2_PTR(param_2), 8);

  }

  return h;

}



/* 0x002DF770, 0x4C bytes, matching. */

int func_002DF770(float param_1, u8 *param_2)
{
    u8 *o;

    o = (u8 *)PS2_PTR(*(int *)(param_2 + 0x10));
    *(float *)(o + 4) += param_1;
    param_1 = *(float *)(o + 4);
    if (!(param_1 < *(float *)(o + 8))) {
        ((void (*)(u32))PS2_FUNC(*(u32 *)(o + 0xc)))(*(u32 *)(param_2 + 0x14));
        return 1;
    }
    return 0;
}



/* 0x002E6070, 0x194 bytes. Draws a rectangle of colour func_002185B0(7, 0) at (x, y), w x h,
 * and adds it to the scissor list. */
void func_002E6070(int x, int y, int w, int h)
{
    u8 *p = func_001050F0();
    u8 *q = func_00105410();
    u8 *c = (u8 *)PS2_PTR(func_002185B0(7, 0));
    int y1 = y + h;
    int x1 = x + w;

    *(unsigned long long *)(q + 0x18) = (unsigned long long)c[0] | (unsigned long long)c[1] << 8 | (unsigned long long)c[2] << 16 | (unsigned long long)0x80 << 24 | (unsigned long long)0x3F800000 << 32;
    *(unsigned long long *)(q + 0x20) = (unsigned long long)(long long)(x * 16 + 0x7000) |
                         ((unsigned long long)(long long)(y * 16 + 0x7900) << 16 | (unsigned long long)0xFFFF << 32);
    *(unsigned long long *)(q + 0x28) = ((unsigned long long)(long long)(y1 * 16 + 0x7900) << 16 |
                          (unsigned long long)(long long)(x1 * 16 + 0x7000)) | (unsigned long long)0xFFFF << 32;
    func_00105560(q);
    func_002E5F80(x, y, w, h, 0);
    *(unsigned long long *)(p + 0x10) = (unsigned long long)(long long)x | (unsigned long long)(long long)x1 << 16 | (unsigned long long)(long long)y << 32 |
                         (unsigned long long)(long long)y1 << 48;
    *(unsigned long long *)(p + 0x18) = 0x40;
    func_00105390(p);
}



extern u32 g_0045D630[2];   /* (small data) per view: drops (PS2 addresses) */
extern u32 g_0045D640[2];   /* (small data) per view: drop packets (PS2 addresses) */
extern int g_0045D628[2];   /* (small data) per view: sheltered */

/* 0x002E74E0, 0x90 bytes, matching. */

void func_002E74E0(void)
{
    int k;
    u32 *a;
    u32 *b;
    int *s;

    k = 0;
    a = g_0045D630;
    b = g_0045D640;
    s = g_0045D628;
    do {
        if (*a != 0) {
            func_00102EC0((unsigned char *)PS2_PTR(*a));
            *a = 0;
        }
        if (*b != 0) {
            func_00102EC0((unsigned char *)PS2_PTR(*b));
            *b = 0;
        }
        k++;
        *s = 0;
        a++;
        b++;
        s++;
    } while (k < 2);
}

extern int g_0045D0A8[2];   /* (small data) the two rows' sprite indexes */
extern char g_00459500[];   /* the number format */

/* 0x0037DDD0, 0x1B4 bytes, matching. Two rows (values `a` and `b` * 10, at most 600000) with their sprites
 * from bank `w`, at alpha `alpha`. */
void func_0037DDD0(int w, int alpha, int a, int b)
{
    int v[2];
    char text[24];
    int t;
    int i;
    int y;

    if (a > 600000)
        a = 600000;
    t = b * 10;
    v[0] = a;
    if (t > 600000)
        t = 600000;
    v[1] = t;
    func_002C7310(0x88, 0x8c, 0, 0xf0, 0x42, alpha, 1);
    for (i = 0, y = 0x94; i < 2; i++) {
        func_001ABEA0((unsigned char *)PS2_PTR(w), 7, 0xa8, y, 0, 0x80, 0x16, 0,
                      g_0045D0A8[i] * 0x18, 0x80, 0x16, alpha, 1, 0);
        func_001204B0(text, g_00459500, v[i]);
        g_0056CCC8[0] = alpha;
        g_0056CCC8[1] = alpha;
        g_0056CCC8[2] = alpha;
        g_0056CCC8[3] = alpha;
        func_002C4F40(16.0f, text, 0x108, 0x99 + i * 0x18, 1, 0, 6);
        g_0056CCC8[0] = 0x80;
        g_0056CCC8[1] = 0x80;
        g_0056CCC8[2] = 0x80;
        g_0056CCC8[3] = 0x80;
        y += 0x18;
    }
}




/* 0x0038B5C0, 0x1BC bytes, matching. */
void func_0038B5C0(void)
{
    u8 *e;
    int k;
    int *p;

    e = func_0038C6E0();
    e = e + *(int *)(e + 0x68C) * 0x184;
    p = (int *)(e + 0x80);
    *(u32 *)(g_007B9E70 + 0x0) = func_002F34E0(*(u32 *)(e + 0x80));
    *(int *)(g_007B9E70 + 0x24) = func_002F41E0(*p);
    *(int *)(g_007B9E70 + 0x28) = p[2];
    *(int *)(g_007B9E70 + 0x2C) = 0;
    *(int *)(g_007B9E70 + 0xC4) = 0;
    if (*(int *)(g_007B9E70 + 0x24) != *(int *)(g_007B9E70 + 0x28))
        *(int *)(g_007B9E70 + 0xC4) = 1;
    func_0038B560(*p, (unsigned int *)(g_007B9E74));
    for (k = 0; k < *(int *)(g_007B9E70 + 0x28) - *(int *)(g_007B9E70 + 0x24); k++)
        func_0019C170(*p, *(int *)(g_007B9E70 + 0x24) + (k + 1) & 0xff, 1);
    if (*p < 0x1C && *(int *)(g_007B9E70 + 0x28) >= 10) {
        if (func_002FB2A0(func_002F4080(*p)) != 0)
            func_00328A00(*p, 1);
    }
    func_0038B560(*p, (unsigned int *)(g_007B9E84));
    *(u32 *)(g_007B9E70 + 0x14) = *(u32 *)(g_007B9E70 + 0x14) - *(u32 *)(g_007B9E70 + 0x4);
    *(u32 *)(g_007B9E70 + 0x18) = *(u32 *)(g_007B9E70 + 0x18) - *(u32 *)(g_007B9E70 + 0x8);
    *(u32 *)(g_007B9E70 + 0x1C) = *(u32 *)(g_007B9E70 + 0x1C) - *(u32 *)(g_007B9E70 + 0xC);
    *(u32 *)(g_007B9E70 + 0x20) = *(u32 *)(g_007B9E70 + 0x20) - *(u32 *)(g_007B9E70 + 0x10);
}



/* 0x0039D9D0, 0x1A0 bytes. A list row: its box (0x002C80A0, or 0x002C8500 / 0x002C90E0 when
 * `on`, the last when `sel`), then text `text` inside it at (`px`, `py`), size `size`, colour
 * `col`. */
void func_0039D9D0(int x, int y, int z, int w, int h, int px, int py, int size, int col,
                   int alpha, int layer, int text, int on, int sel)
{
    int c = *(volatile int *)&col;     /* (the original reads these two at the start) */
    int l = *(volatile int *)&layer;

    if (on != 0) {
        if (sel != 0)
            func_002C90E0(x, y, z, w, h, (u8)alpha, l);
        else
            func_002C8500(x, y, z, w, h, (u8)alpha, l);
    } else
        func_002C80A0(x, y, z, w, h, (u8)alpha, l);
    (*(u32 *)(g_0056CCA4 + 0x0)) = c;
    (*(u32 *)(g_0056CCA4 + 0x4)) = c;
    (*(u32 *)(g_0056CCA4 + 0x8)) = c;
    (*(u32 *)(g_0056CCA4 + 0xC)) = c;
    (*(float *)(g_0056CCA4 + 0x1C)) = (float)(u32)size;
    (*(float *)(g_0056CCA4 + 0x20)) = (float)(u32)size;
    func_00146B40((const unsigned char *)PS2_PTR(text), x + px, y + py, w - px * 2, size, l, 0);
    (*(float *)(g_0056CCA4 + 0x1C)) = 16.0f;
    (*(float *)(g_0056CCA4 + 0x20)) = 16.0f;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
}

/* MISSING ['0x45d7fc'] */



#pragma push
#pragma opt_propagation off
/* 0x003B69A0, 0x324 bytes, matching. The default officers of the page (+0x72C of func_003B5E90): the 4
 * strongest free officers of the player's clan but the shown one (+0x724; func_002F34E0); the
 * first keeps the first place, the player's own officer (func_00327870) or the best by
 * func_002F42F0 takes the second, the other two follow by func_002F4DD0. */
static inline int page_officer_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

void func_003B69A0(void)
{
    u8 *page = func_003B5E90();
    int shown = *(int *)(page + 0x724);
    int pick[4] = { 0x19F, 0x19F, 0x19F, 0x19F };
    int *p2;
    int best[4] = { 0x19F, 0x19F, 0x19F, 0x19F };
    int v;
    int clan;
    int id;
    int t;
    int k2;
    int *p3;
    int *p4;
    int o3;
    int k;
    int o4;
    int k4;
    int max;
    int own;
    int k3;
    int swap;
    int *p;

    own = func_00327870();
    clan = func_00327D50();
    max = -1;
    for (id = 0; id < 0x19F; id++) {
        if (page_officer_ok(id) && clan == func_002F4080(id) && shown != id && func_003C0830(id) != 0) {
            k = 0;
            p = best;
            do {
                if (*p == 0x19F) {
                    best[k] = id;
                    break;
                }
                if ((int)func_002F34E0(*p) < (int)func_002F34E0(id)) {
                    if (k == 0) {
                        best[3] = best[2];
                        best[2] = best[1];
                        best[1] = best[0];
                    } else if (k == 1) {
                        best[3] = best[2];
                        best[2] = best[1];
                    } else {
                        best[3] = best[2];
                    }
                    best[k] = id;
                    break;
                }
                p++;
            } while (++k < 4);
        }
    }
    pick[0] = best[0];
    k2 = 1;
    p2 = best + 1;
    do {
        t = *p2;
        if (own == t) {
            pick[1] = t;
            break;
        }
        v = func_002F42F0(t);
        if (max < v) {
            pick[1] = t;
            max = v;
        }
        p2++;
    } while (++k2 < 4);
    k3 = 1;
    p3 = best + 1;
    do {
        o3 = *p3;
        if (pick[1] != o3) {
            if (pick[2] == 0x19F)
                pick[2] = o3;
            else
                pick[3] = o3;
        }
        p3++;
    } while (++k3 < 4);
    if (pick[2] != 0x19F && pick[3] != 0x19F) {
        if (func_002F4DD0(pick[2]) < func_002F4DD0(*(volatile int *)&pick[3])) {
            swap = pick[2];
            pick[2] = pick[3];
            pick[3] = swap;
        }
    }
    k4 = 0;
    p4 = pick;
    do {
        *(int *)(page + 0x72C) = 0x19F;
        o4 = *p4;
        if (page_officer_ok(o4))
            *(int *)(page + 0x72C) = o4;
        page += 4;
        p4++;
    } while (++k4 < 4);
}
#pragma pop

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */



/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */



/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */



/* 0x003D47A0, 0x4C8 bytes, matching. The sheet of custom officer `idx` (record +0xBC + idx * 0x38 of
 * func_003766C0, statistics +0x4B0 + idx * 0x48) at (x, y): names, portrait, the labels, style,
 * weapon and the 4 bars; nothing when the slot is empty. */
#define CO_COLOUR(c) \
    (*(u32 *)(g_0056CCA4 + 0x0) = (c), *(u32 *)(g_0056CCA4 + 0x4) = (c), \
     *(u32 *)(g_0056CCA4 + 0x8) = (c), *(u32 *)(g_0056CCA4 + 0xC) = (c))
#define CO_SIZE(s) (*(float *)(g_0056CCA4 + 0x1C) = (s), *(float *)(g_0056CCA4 + 0x20) = (s))
#ifdef SW2E_PC
#define CO_BAR(x, y, k, v) func_001A85D0(v, 0, 1.0f, x, y, 0, k, 0, 0x60, 1)
#else
#define CO_BAR(x, y, k, v) func_001A85D0(x, y, 0, k, 0, 0x60, 1, v, 0, 1.0f)
#endif
void func_003D47A0(int idx, int x, int y, int alpha)
{
    u8 *base;
    u8 *c;
    u8 *r;
    int px;
    int py;
    int k;
    int v0;
    int v1;
    int v2;
    int v3;
#ifndef SW2E_PC
    void func_001A85D0(int, int, int, int, int, int, int, float, float, float);
#endif

    base = (u8 *)func_003766C0();
    c = base + idx * 0x38 + 0xBC;
    if ((int)c[0] <= 0)
        return;
    r = base + idx * 0x48;
    v1 = *(u16 *)(r + 0x4B4);
    v0 = *(u16 *)(r + 0x4B2);
    v2 = r[0x4B6];
    v3 = r[0x4B7];
    func_002C7310(x, y, 0, 0xEC, 0xD1, (u8)alpha, 1);
    func_003D3CD0((char *)c + 1, (char *)c + 0xA, x + 0x11, y + 0x1D, 1, 0x14, 6);
    func_003D3B50(x + 0xA4, y + 4, 1, 0x40, 0x40, c[0x2E]);
    px = x + 0x11;
    py = y + 0x35;
    for (k = 0; k < 3; k++) {
        func_001ABEA0((u8 *)func_00376810(), 0x32, px, py, 0, 0x48, 0x10, 0, k * 0x10, 0x48, 0x10, (u8)alpha, 1, 0);
        py += 0x12;
    }
    py = y + 0x71;
    for (k = 0; k < 4; k++) {
        func_001ABEA0((u8 *)func_00376810(), 0x2F, px, py, 0, 0x38, 0x10, 0, k * 0x10, 0x38, 0x10, (u8)alpha, 1, 0);
        py += 0x12;
    }
    func_003B55E0(px, py, 0, 1);
    CO_COLOUR(6);
    CO_SIZE(16.0f);
    px = x + 0x65;
    py = y + 0x35;
    func_00146270((const u8 *)func_00372DD0(*(u32 *)(c + 0x24)), px, py, 1, 0);
    CO_SIZE(16.0f);
    CO_COLOUR(5);
    func_001ABEA0((u8 *)func_00376810(), 0x33, px, py + 0x10, 0, 0x70, 0x14, 0, 0, 0x70, 0x14, (u8)alpha, 1, 0);
    func_001ABEA0((u8 *)func_00376810(), 0x34, px + 0x14, py + 0x11, 0, 0x48, 0x10, 0, c[0x2A] * 0x10, 0x48, 0x10, (u8)alpha, 1, 0);
    CO_COLOUR(6);
    CO_SIZE(16.0f);
    func_00146270((const u8 *)func_00372DF0(c[0x2D]), px, py + 0x24, 1, 0);
    CO_SIZE(16.0f);
    CO_COLOUR(5);
    py = y + 0x75;
    CO_BAR(px, py, 0xD, func_003D3E40(v0, 0));
    CO_BAR(px, py + 0x12, 0xE, func_003D3E40(v1, 1));
    CO_BAR(px, py + 0x24, 0xF, func_003D3E40(v2, 2));
    CO_BAR(px, py + 0x36, 0x10, func_003D3E40(v3, 3));
    func_003B5300(c[0x2C], x + 0x64, y + 0xB7, 0, 1);
}



/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */



/* 0x003D6F90, 0x468 bytes, matching. The portrait page of the officer editor (state +0x84 of
 * func_003766C0): the grid of portraits (13 a row, 4 rows from row st->top, faint while the page is
 * only shown), the cursor, the scroll bar, then the box of the chosen portrait and the help line. */
#define PP_COLOUR(c) \
    (*(u32 *)(g_0056CCA4 + 0x0) = (c), *(u32 *)(g_0056CCA4 + 0x4) = (c), \
     *(u32 *)(g_0056CCA4 + 0x8) = (c), *(u32 *)(g_0056CCA4 + 0xC) = (c))
#define PP_SIZE(s) (*(float *)(g_0056CCA4 + 0x1C) = (s), *(float *)(g_0056CCA4 + 0x20) = (s))
#ifdef SW2E_PC
#define PP_STEP(rec, pos, a) func_001AE550(1.0f, rec, pos, a, 0)
#define PP_CURSOR(x, y, p) func_003D4600(x, y, 0x2E, 0x2E, 1, PS2_ADDR(p))
#else
/* (the original callers pass the float last and a pointer last) */
#define PP_STEP(rec, pos, a) func_001AE550(rec, pos, a, 0, 1.0f)
#define PP_CURSOR(x, y, p) func_003D4600(x, y, 0x2E, 0x2E, 1, p)
#endif
typedef struct {
    int mode, which, col, row, top;
    u8 pad, busy;
} PicPage;
void func_003D6F90(void)
{
    int r2;
    int px;
    int cx;
    u8 *rec;
    int py;
    int row;
    int i;
    int first;
    int cy;
    int text;
    int c2;
    int x0;
    int id;
    int end;
    short pos[4];
    PicPage *st;
    int hidden;
    u8 alpha;
    int y0;
    u8 *p;
    int col;
    u8 a2;

#ifndef SW2E_PC
    int func_001AE550(void *, short *, u8 *, int, float);
#endif
#ifndef SW2E_PC
    void func_003D4600(int, int, int, int, int, u8 *);
#endif
    p = (u8 *)func_003766C0();
    st = (PicPage *)(p + 0x84);
    rec = p + 0x404;
    hidden = 0;
    alpha = 0x80;
    switch (st->mode) {
    case 0:
        hidden = 1;
        alpha >>= 1;
    case 1:
        first = st->top * 13;
        end = first + 0x34 < 0x8E ? first + 0x34 : 0x8E;
        for (i = first; i < end; i++) {
            col = (i - first) % 13;
            row = (i - first) / 13;
            c2 = i % 13;
            r2 = i / 13;
            if (col == 0)
                PP_STEP(p + row * 0x14 + 0xA4C, pos, &a2);
            px = pos[0] + col * 0x22;
            py = pos[1];
            if (hidden == 0 && st->busy == 0 && st->col == c2 && st->row == r2) {
                cx = px;
                cy = py;
            }
            func_001ABEA0((u8 *)func_00376810(), 0x22, px, py, 0, 0x20, 0x20, 0, 0, 0x20, 0x20, alpha, 1, 0);
            func_003D3F80(px, py, alpha, 1, i, 0);
        }
        if (hidden == 0 && st->busy == 0)
            PP_CURSOR(cx - 7, cy - 7, p + 0x98C);
        if (*(int *)(p + 0x9A4) == 3)
            func_001A3460(0x1D8, 0xD5, 0, 0x10, 0x86, alpha, 0xB, 4, st->top, 1);
        break;
    }
    PP_STEP(p + 0x9C0, pos, &alpha);
    id = -1;
    if (st->mode == 0) {
        switch (st->which) {
        case 0:
            id = rec[0x2F];
            break;
        case 1:
            id = rec[0x30];
            break;
        }
    } else {
        id = st->col + st->row * 13;
    }
    if (id >= 0 && id <= 0x8D) {
        x0 = pos[0];
        y0 = pos[1];
        func_002C7310(x0, y0, 0, 0xD8, 0x48, alpha, 1);
        func_003D3F80(x0 + 0x88, y0 + 4, alpha, 1, id, 1);
        PP_COLOUR(6);
        PP_SIZE(16.0f);
        func_00146B40((const u8 *)func_00372DB0(id), x0 + 0x10, y0 + 0x1C, 0x70, 0x10, 1, 0);
        PP_SIZE(16.0f);
        PP_COLOUR(5);
    }
    if (st->mode == 0)
        text = 0x18F;
    else if (st->mode == 1)
        text = 0x18E;
    func_001A7DC0((const char *)PS2_PTR(((ps2ptr *)g_0043C120)[text]), 0x80, 1);
}



/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */



/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */



/* 0x003EBE60, 0x194 bytes. */
void func_003EBE60(void)
{
  int f;
  int g;
  int *q;
  int j;
  int k;
  u32 *r;
  u32 *p;
  int n;
  int list[28];
  int ok;

  f = func_003EA0C0();
  g = func_003EA140();
#ifdef SW2E_PC
  n = func_002F7D90(0, 0x2f8160, f, 0, 0, 0);
#else
  n = func_002F7D90(0, func_002F8160, f, 0, 0, 0);
#endif
  r = func_002F7B10();
  k = 0;
  if (0 < n) {
    p = r;
    do {
      if (*p == 2)
        func_002F7610(*p);
      else if (*p == 10)
        func_002F7610(*p);
      else if (*p == 0xC)
        func_002F7610(*p);
      else
        func_002F7410(*p);
      k++;
      p++;
    } while (k < n);
  }
  func_002FAFC0(f);
  func_002FB7C0(f);
  n = func_002FB320(f, list);
  j = 0;
  if (0 < n) {
    q = list;
    do {
      ok = g >= 0;
      if (ok)
        ok = g < func_0030AB90();
      if (ok && func_002F8CB0(g) != 0)
        func_0030AF20(*q, g);
      func_00323840(*q);
      j++;
      q++;
    } while (j < n);
  }
  func_002F8D20(f);
  func_002F8E80(f, 0x19f);
}



/* 0x003ED480, 0x1F4 bytes, matching. */
void func_003ED480(void)
{
  int list[28];
  int members[28];
  int picks[28];
  int k;
  int f;
  int n;
  int m;
  int i;
  int c;
  int o;
  int ok;
  u32 *p;
  u32 *r;
  int *q;
  int *mp;
  int *pp;

  f = func_003EA1A0();
#ifdef SW2E_PC
  n = func_002F7D90(0, 0x2f8160, f, 0, 0, 0);
#else
  n = func_002F7D90(0, func_002F8160, f, 0, 0, 0);
#endif
  r = func_002F7B10();
  k = 0;
  if (0 < n) {
    p = r;
    do {
      if (*p == 0x11)
        func_002F7610(*p);
      else if (*p == 0x13)
        func_002F7610(*p);
      else
        func_002F7410(*p);
      k++;
      p++;
    } while (k < n);
  }
  func_002FAFC0(f);
  func_002FB7C0(f);
  n = func_002FB320(f, list);
  k = 0;
  if (0 < n) {
    q = list;
    do {
      m = func_0030C4E0(*q, members);
      c = 0;
      i = 0;
      if (0 < m) {
        mp = members;
        pp = picks;
        do {
          o = func_0030AFF0(*mp);
          ok = o >= 0;
          if (ok)
            ok = o < func_0030AB90();
          if (ok && func_002F8CB0(o) != 0 && o != f) {
            *pp = o;
            c++;
            pp++;
          }
          i++;
          mp++;
        } while (i < m);
      }
      func_0030AF20(*q, picks[func_0030CB00(c)]);
      func_00323840(*q);
      k++;
      q++;
    } while (k < n);
  }
  func_002F8D20(f);
  func_002F8E80(f, 0x19f);
}



/* 0x003EDD00, 0x134 bytes, matching. */
void func_003EDD00(void)
{
  int list[28];
  int k;
  int f;
  int g;
  int n;
  u32 *p;
  u32 *r;
  int *q;

  f = func_003EA160();
  g = func_003EA0E0();
#ifdef SW2E_PC
  n = func_002F7D90(0, 0x2f8160, f, 0, 0, 0);
#else
  n = func_002F7D90(0, func_002F8160, f, 0, 0, 0);
#endif
  r = func_002F7B10();
  k = 0;
  if (0 < n) {
    p = r;
    do {
      if (*p == 0x9F)
        func_002F7610(*p);
      else if (*p == 0)
        func_002F7610(*p);
      else
        func_002F7410(*p);
      k++;
      p++;
    } while (k < n);
  }
  func_002FAFC0(f);
  func_002FB7C0(f);
  n = func_002FB320(f, list);
  k = 0;
  if (0 < n) {
    q = list;
    do {
      func_0030AF20(*q, g);
      func_00323840(*q);
      k++;
      q++;
    } while (k < n);
  }
  func_002F8D20(f);

  func_002F8E80(f,0x19f);

  return;

}



/* 0x003F0CE0, 0x1D4 bytes, matching. */

void func_003F0CE0(int param_1, int param_2, u8 *param_3, int param_4, int param_5, int param_6, int param_7)

{

    int iVar1;

    int iVar2;



  

  if (*(int *)(param_3 + 0x144) == param_7) {

    func_002C8500(param_4,param_5,0,0x118,0x18,0x80,param_6);

  }

  else {

    func_002C80A0(param_4,param_5,0,0x118,0x18,0x80,param_6);

  }

  iVar2 = (int)param_4;

  iVar1 = (int)param_5;

  if (((int *)(param_3 + 0x120))[param_7] != 0) {

    func_002CE160(param_1,iVar2 + 8,iVar1 + 1,0x18,0x18,0x80,param_6);

  }

  param_7 = param_7 * 0x24;

  func_002CE0C0(param_2,iVar2 + 0x20,iVar1 + 1,0x20,0x16,param_6,

               param_3[param_7 + 5]);

  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

  func_00146B40(param_3 + param_7 + 0x13,iVar2 + 0x44,iVar1 + 3,0x70,0x10,param_6,0);

  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

  func_002CE110(param_1,iVar2 + 0xb8,iVar1 + 1,0xffffffffffffffff,0xffffffffffffffff,param_6,

               param_3[param_7 + 6]);

  return;

}

