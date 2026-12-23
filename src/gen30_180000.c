/*

 * gen30_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra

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

extern u8 g_00772D30[0x18];

extern u8 g_00780338[0x18];

extern u8 g_007803D8[0x18];

extern u8 g_00794E58[0x18];

extern u8 g_00794F48[0x18];

extern u8 g_00794F70[0x18];

extern u8 g_00794F84[0x18];

extern u8 g_00794FAC[0x18];

extern u8 g_00794FC4[0x18];

#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C5020
void func_002C5020(char *s, int x, int y, int a, int b, int c, float size);
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(s, x, y, a, b, c, f)
#else
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(f, s, x, y, a, b, c)
#endif
#ifndef SW2E_PC
/* The original callers here pass the colour as a pointer. */
#define SW2E_OWN_PROTO_func_002C98E0
void func_002C98E0(int x, int y, int z, int w, int h, u8 *rgb, int a1, int a2, int layer);
#define RGB_ARG(g) (g)
#else
#define RGB_ARG(g) ((int)PS2_ADDR(g))
#endif
#ifndef SW2E_PC
/* The original callers here pass the kind unmasked. */
#define SW2E_OWN_PROTO_func_0027E8C0
void *func_0027E8C0(int, int);
#endif
#define MAKE_RECORD(id, kind) func_0027E8C0(id, kind)
#ifndef SW2E_PC
/* The original callers here pass the tables as pointers. */
#define SW2E_OWN_PROTO_func_003EA850
#define SW2E_OWN_PROTO_func_003EA880
void func_003EA850(int, int, int, int, u8 *, int);
void func_003EA880(int, int, int *, int, int, u8 *, int);
#define SW2E_OWN_PROTO_func_002F8E50   /* the original callers here use its result unmasked */
int func_002F8E50(int);
#define TBL_ARG(g) (g)
#else
#define TBL_ARG(g) ((int)PS2_ADDR(g))
#endif
#include "sw2e_mem.h"

#include "sw2e_protos.h"





/* Ghidra's pseudo-operations, as C. */

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define CONCAT43(a, b) ((u32)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT11(a, b) ((u16)((u8)(a) << 8 | (u8)(b)))

#define U24(p) (*(u8 *)(p) | *(u8 *)((u8 *)(p) + 1) << 8 | *(u8 *)((u8 *)(p) + 2) << 16)





#define true 1

#define false 0



extern u8 g_003FC870[];

extern u8 g_003FCAF0[];

extern u8 g_004066F0[];

extern u8 g_0040DED0[];

extern u8 g_004106C0[0x400];

extern u8 g_004106E0[0x1A4];

extern u8 g_00410AD0[0x60];

extern u8 g_004110E0[];

extern u8 g_004112D0[];

extern u8 g_004118A0[0x30];

extern u8 g_00411B60[];

extern u8 g_00411FA0[];

extern u8 g_004120A0[0x20];

extern u8 g_004120C0[0xC];

extern u8 g_004126E0[0x54];

extern u8 g_00412738[];

extern u8 g_00412C60[];

extern u8 g_0041C330[0x10];

extern u8 g_0041CCE0[0x64];

extern u8 g_0041CDA0[0x40];

extern u8 g_00424DD0[];

extern u8 g_00424EC0[];

extern u8 g_004251F0[];

extern u8 g_00425E90[0x15];

extern u8 g_00425E92[];

extern u8 g_00425E93[];

extern u8 g_00425EA2[];

extern u8 g_00425EA3[];

extern u8 g_004260E0[0x74];

extern u8 g_0042610D[0x71];

extern u8 g_00428138[];

extern u8 g_004281BD[];

extern u8 g_004281BE[0x13C];

extern u8 g_004282AF[0x41];

extern u8 g_00428348[];

extern u8 g_00429AE4[0x30];

extern u8 g_0042A290[];

extern u8 g_0042DC10[0x400];

extern u8 g_0043C120[0x400];

extern u8 g_0043C124[];

extern u8 g_0043C140[];

extern u8 g_0043C144[];

extern u8 g_0043C158[];

extern u8 g_0043C15C[];

extern u8 g_0043C17C[];

extern u8 g_0043C180[];

extern u8 g_0043C184[];

extern u8 g_0043C1DC[];

extern u8 g_0043C1F8[];

extern u8 g_0043C1FC[];

extern u8 g_0043C210[];

extern u8 g_0043C214[];

extern u8 g_0043C234[];

extern u8 g_0043C238[];

extern u8 g_0043C23C[];

extern u8 g_0043C41C[];

extern u8 g_0043C47C[];

extern u8 g_0043C524[];

extern u8 g_0043C534[];

extern u8 g_0043C5A8[];

extern u8 g_0043C6DC[];

extern u8 g_0043C73C[];

extern u8 g_0043CC90[];

extern u8 g_0043CC94[];

extern u8 g_0043CC98[];

extern u8 g_0043CC9C[];

extern u8 g_0043FE2F[0x3D];

extern u8 g_00440620[];

extern u8 g_00440627[];

extern u8 g_0044062E[];

extern u8 g_00440820[];

extern u8 g_00440827[];

extern u8 g_0044082E[];

extern u8 g_00440960[0x168];

extern u8 g_00440B70[0x28];

extern u8 g_004416B0[0x12];

extern u8 g_004416D0[];

extern u8 g_00442030[0xC];

extern u8 g_004421A4[0x400];

extern u8 g_004421E0[];

extern u8 g_004421F0[0x230];

extern u8 g_00442E8C[];

extern u8 g_0045BC50[0x68];

extern u8 g_0045C478[];

extern u8 g_0045CC7C[0x4];

extern u8 g_0045D2A0[0x2C];

extern u8 g_0045D5EC[0x4];

extern u8 g_0045D89C[0x8];

extern u8 g_0050074C[0xA2];

extern u8 g_00560810[];

extern u8 g_0056CCA4[0x29];
extern u8 g_0045CEB0[4];                  /* (small data) a shop row shadow */
extern u8 g_0045CEB4[4];                  /* (small data) a shop row shadow */
extern char g_00441230[];                 /* the digits format */

extern u8 g_0056CCBC[];

extern u8 g_0056CCC8[];

extern u8 g_00574DE0[0x10];

extern u8 g_00574E20[0x159];

extern u8 g_00574F3A[];

extern u8 g_00574F78[];

extern u8 g_005ADD80[0x10];

extern u8 g_005B4D80[0x68];

extern u8 g_005B5084[];

extern u8 g_005B5088[];

extern u8 g_005B5094[];

extern u8 g_005B5098[];

extern u8 g_005BA694[];

extern u8 g_005BA6A0[];

extern u8 g_005BA7BC[];

extern u8 g_005BA7E8[0x10];

extern u8 g_005BA7EB[];

extern u8 g_005BA7F4[];

extern u8 g_005BA7F5[];

extern u8 g_005BBF0C[];

extern u8 g_005BD740[];

extern u8 g_005BD745[];

extern u8 g_00669D81[];

extern u8 g_00669DB0[];

extern u8 g_00669DB8[0x20];

extern u8 g_00669DE8[0x4C];

extern u8 g_00669E04[];

extern u8 g_00669E24[];

extern u8 g_00669F60[0x30];

extern u8 g_00669F74[];

extern u8 g_00669F98[0x1C];

extern u8 g_0068F0F0[];

extern u8 g_0068F0F8[];

extern u8 g_00693970[0x10];

extern u8 g_006939E9[];

extern u8 g_006939F0[];

extern u8 g_006A1D58[];

extern u8 g_006A1DAC[];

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

extern u8 g_006AA598[];

extern u8 g_006AA5DC[];

extern u8 g_00730DE0[];

extern u8 g_00730E10[];

extern u8 g_00730E14[];

extern u8 g_00732220[0x10];

extern u8 g_007325F8[];

extern u8 g_00732600[];

extern u8 g_0073260C[];

extern u8 g_0073260E[];

extern u8 g_0073260F[];

extern u8 g_0073DA20[0x10];

extern u8 g_0073DA28[];

extern u8 g_0073DB80[];

extern u8 g_0073DB84[];

extern u8 g_0073DB88[];

extern u8 g_0073DB8C[];

extern u8 g_0073DB90[];

extern u8 g_0073DB94[];

extern u8 g_0073DB98[];

extern u8 g_0073DC64[0x40];

extern u8 g_0073DCB8[];

extern u8 g_0073DE10[];

extern u8 g_0073DE14[];

extern u8 g_0073DE18[];

extern u8 g_0073DE1C[];

extern u8 g_0073DE20[];

extern u8 g_0073DE24[];

extern u8 g_0073DE28[];

extern u8 g_0073DEF4[0x40];

extern u8 g_00740530[0x10];

extern u8 g_0076EC60[0x20];

extern u8 g_0076F8C0[];

extern u8 g_007729D0[0x30];

extern u8 g_00772D4C[];

extern u8 g_00772D54[];

extern u8 g_007802A0[0x10];

extern u8 g_00780490[];

extern u8 g_007993C0[0x1C];

extern u8 g_007993C4[0xD];

extern u8 g_00799A44[];

extern u8 g_00799A68[];

extern u8 g_007B9620[0x10];

extern u8 g_007BC1E0[0x10];

extern u8 g_007BFDC0[0x14];

extern int g_0045CC80;   /* (small data) */

extern int g_0045CDAC;   /* (small data) */

extern int g_0045CEBF;   /* (small data) */

extern int g_0045CF50;   /* (small data) */

extern int g_0045CFCC;   /* (small data) */

extern int g_0045CFCD;   /* (small data) */

extern int g_0045CFCE;   /* (small data) */

extern int g_0045CFCF;   /* (small data) */

extern int g_0045CFD0;   /* (small data) */

extern int g_0045CFD1;   /* (small data) */

extern int g_0045CFD2;   /* (small data) */

extern int g_0045CFD3;   /* (small data) */

extern int g_0045D2A8;   /* (small data) */

extern int g_0045D2C0;   /* (small data) */

extern int g_0045D2DC;   /* (small data) */

extern int g_0045D2E0;   /* (small data) */

extern int g_0045D2F0;   /* (small data) */

extern int g_0045D378;   /* (small data) */

extern int g_0045D3E0;   /* (small data) */

extern int g_0045D50C;   /* (small data) */

extern int g_0045D540;   /* (small data) */

extern int g_0045D548;   /* (small data) */

extern int g_0045D54C;   /* (small data) */

extern int g_0045D564;   /* (small data) */

extern int g_0045D804;   /* (small data) */

#define g_700000C0 (*(int *)PS2_PTR(0x700000C0))   /* (scratchpad) */

#define g_700000C4 (*(int *)PS2_PTR(0x700000C4))   /* (scratchpad) */

#define g_700000C8 (*(int *)PS2_PTR(0x700000C8))   /* (scratchpad) */

#define g_700000CC (*(int *)PS2_PTR(0x700000CC))   /* (scratchpad) */

#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */

#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */

#define g_70000158 (*(int *)PS2_PTR(0x70000158))   /* (scratchpad) */

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */

#define g_70000174 (*(int *)PS2_PTR(0x70000174))   /* (scratchpad) */

#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */

#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */

#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))   /* (scratchpad) */

#define g_70000D6C (*(int *)PS2_PTR(0x70000D6C))   /* (scratchpad) */



int func_0011EAE8();

int func_0011EB80();

int func_001204B0();

float func_00136D70(float a);



















































int func_002F7D90();



int func_001206B0(int param_1, int p1);

int func_001207E0(int param_1, int [16]);

void func_00120928(unsigned long long *param_1, int [16]);

int func_00120A40(int [16]);

int func_00120B78(int param_1, int [16], int param_3);

int func_00120D38(char *param_1, char *param_2, u32 *param_3);






















int func_00258AC0(u8 *param_1);

int func_00259740(u8 *param_1);



void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);


























void func_003D5F60(int param_1, int param_2, int param_3, int param_4, int param_5);






/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */



/* MISSING ['0x574e20', '0x574e24', '0x574e28', '0x574e2c', '0x574e70', '0x574e74', '0x574e78', '0x574e7c', '0x574e80', '0x574e84', '0x574e88', '0x574e8c', '0x574e90', '0x574e94', '0x574e98', '0x574e9c'] */



/* 0x0017DBC0, 0x3C bytes, matching. */
static int func_0017DBC0(int param_1)
{
    u8 * pbVar2;
    u32 uVar1;

    uVar1 = 0;
    pbVar2 = g_00424DD0;
    do {
        if (param_1 == *pbVar2) {
            return uVar1;
        }
        uVar1 = uVar1 + 1;
        pbVar2 = pbVar2 + 1;
    } while (uVar1 < 0x69);
    return 0xFFFFFFFF;
}

/* 0x0017DC00, 0x2C bytes, matching. */
int func_0017DC00(int p0)
{
    int iVar1;

    iVar1 = func_0017DBC0(p0);
    if (0x34 < iVar1) {
        iVar1 = iVar1 + -5;
    }
    return iVar1;
}

/* 0x0017DC50, 0x8C bytes, matching. */
int func_0017DC50(int param_1, int param_2)
{
    int i;
    int v;

  i = func_0017DBC0(param_1);
  if ((i < 0) || (0x69 < (u32)i)) {
    return param_1;   /* a0 is left unchanged by 0x17DBC0 */
  }
  v = (u8)(g_00424DD0 + 0x0)[(i + 0x69 + param_2) % 0x69];
  if ((v >= 0x1f) && (v < 0x24)) {
    if (param_2 < 0) {
      v = 0x1e;
    }
    if (0 < param_2) {
      v = 0x25;
    }
  }
  return v;
}



/* 0x00181020, 0x180 bytes. Whether troop object `o` (flag 0x20000 of +0x80) has a member outside
 * its leader's map cell (position / 1000; officer records 0x693970 + 0x100C0, list by +4): 1;
 * when all are in the same cell, 0x001B9A40 and 0. 0 without the flag. */
int func_00181020(u8 *o)
{
    union {
        float f[4];
        struct { float x, z; u8 c0[4]; u8 c1[4]; } s;
    } b;
    u8 *m;
    int same;
    u32 ref;
    int r;

    if ((*(u32 *)(o + 0x80) & 0x20000) != 0) {
        int cx = (int)*(float *)(o + 0x38) / 1000;
        int cz = (int)*(float *)(o + 0x3C) / 1000;

        same = 1;
        m = g_00693970 + *(int *)(o + 0x14) * 0xC0 + 0x100C0;
        b.s.c0[1] = cz;
        b.s.c0[0] = cx;
        ref = *(u16 *)b.s.c0;
        for (; m != 0; m = PS2_LOADP(u8 *, m + 4)) {
            func_00191200(b.f, PS2_LOADP(u8 *, m + 0x14) + 0x40);
            b.s.c1[0] = (int)b.f[0] / 1000;
            b.s.c1[1] = (int)b.f[1] / 1000;
            if (*(u16 *)b.s.c1 != ref) {
                same = 0;
                break;
            }
        }
        if (same) {
            func_001B9A40(o);
            r = 0;
        } else {
            r = 1;
        }
    } else {
        r = 0;
    }
    return r;
}



/* MISSING ['0x73dc64', '0x73dc70', '0x73dc74', '0x73dc80', '0x73dc84', '0x73def4', '0x73df00', '0x73df04', '0x73df10', '0x73df14'] */



/* 0x001DF5E0, 0x2AC bytes. */

void func_001DF5E0(u8 *param_1)

{

    int bVar4;


    int iVar6;

    int iVar7;

    int iVar8;

    int iVar9;

    u8 * puVar2;

    u8 * puVar3;

    int sStack_4;

    int uStack_2;

    int uStack_6;

    int uStack_8;

    int uStack_a;

    int uVar1;

    u32 uVar5;



  

  puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));

  iVar9 = 0;

  *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar2 + 1);

  puVar3 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));

  *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar3 + 1);

  uVar5 = func_001D6BD0((unsigned int *)(&uStack_2),(unsigned int *)PS2_PTR(*(u32 *)(param_1 + 0xc)),*puVar2,*puVar3);

  *(u32 *)(param_1 + 0xc) = uVar5;

  puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));

  *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar2 + 1);

  puVar3 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));

  *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar3 + 1);

  uVar5 = func_001D6BD0((unsigned int *)(&uStack_6),(unsigned int *)PS2_PTR(*(u32 *)(param_1 + 0xc)),*puVar2,*puVar3);

  *(u32 *)(param_1 + 0xc) = uVar5;

  puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));

  *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar2 + 1);

  puVar3 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));

  *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar3 + 1);

  uVar5 = func_001D6BD0((unsigned int *)(&sStack_4),(unsigned int *)PS2_PTR(*(u32 *)(param_1 + 0xc)),*puVar2,*puVar3);

  *(u32 *)(param_1 + 0xc) = uVar5;

  puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));

  *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar2 + 1);

  puVar3 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));

  *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar3 + 1);

  uVar5 = func_001D6BD0((unsigned int *)(&uStack_8),(unsigned int *)PS2_PTR(*(u32 *)(param_1 + 0xc)),*puVar2,*puVar3);

  *(u32 *)(param_1 + 0xc) = uVar5;

  puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));

  *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar2 + 1);

  puVar3 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));

  *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar3 + 1);

  uVar5 = func_001D6BD0((unsigned int *)(&uStack_a),(unsigned int *)PS2_PTR(*(u32 *)(param_1 + 0xc)),*puVar2,*puVar3);

  *(u32 *)(param_1 + 0xc) = uVar5;

  if (sStack_4 == 0) {

    iVar7 = ((u32)uStack_8 * 0xc + (u32)uStack_8) * 0x10;

    if ((u32)uStack_a < *(u32 *)(g_005B5084 + iVar7)) {

      iVar9 = *(int *)(g_005B5088 + iVar7) + (u32)uStack_a * 0x20;

    }

  }

  else {

    iVar7 = ((u32)uStack_8 * 0xc + (u32)uStack_8) * 0x10;

    if ((u32)uStack_a < *(u32 *)(g_005B5094 + iVar7)) {

      iVar9 = *(int *)(g_005B5098 + iVar7) + (u32)uStack_a * 0x20;

    }

  }

  func_001DF470(uStack_2,iVar9,uStack_6);

  if ((1 << (uStack_2 & 0x1f) & *(u32 *)PS2_PTR((g_0045D3E0 * 0x174 + 0x730a88))) != 0) {

    iVar8 = 0;

    iVar7 = 0;

    do {

      iVar6 = g_0045D3E0 * 0x38;

      uVar1 = *(u16 *)PS2_PTR((*(int *)(g_00730E10 + iVar6) + (u32)uStack_2 * 8 + iVar7));

      if ((int)(u32)uVar1 < *(int *)(g_00730E14 + iVar6)) {

        bVar4 = *(int *)PS2_PTR((*(int *)(g_00730DE0 + iVar6) + (u32)uVar1 * 4)) != 0;

      }

      else {

        bVar4 = false;

      }

      if (bVar4) {

        func_001DF470((u32)uVar1,iVar9,uStack_6);


      }

      iVar8 = iVar8 + 1;

      iVar7 = iVar7 + 2;

    } while (iVar8 < 4);

  }

  return;

}



/* 0x00203C70, 0x1C8 bytes. */

void func_00203C70(u8 *param_1)

{

    u8 * iVar1;

    u8 * iVar3;

    long long lVar2;

    int uStack_4;



  

  iVar3 = param_1;

  iVar1 = (u8 *)PS2_PTR(*(int *)(iVar3 + 0x10));

  if ((*(u32 *)(iVar1 + 0x84) & 0x200) == 0) {

    if (*(char *)(iVar1 + 0x7a) == '\x02') {

      func_00203BA0((unsigned char *)PS2_PTR(*(int *)((u8 *)(param_1) + 0xbc)));

    }

    else {

      if (*(int *)(iVar3 + 8) != 0) {

        *(u32 *)(iVar3 + 0xbc) = *(u32 *)(iVar3 + 0xbc) & 0xfffffffd;

      }

      *(u32 *)(iVar3 + 8) = 0;

      lVar2 = func_00206290(param_1);

      if (lVar2 == 0) {

        *(u32 *)(iVar3 + 0xbc) = *(u32 *)(iVar3 + 0xbc) & 0xfff8003f;

        *(u8 *)(iVar3 + 0x7d) = 0;

      }

      else if ((((((*(u32 *)(iVar1 + 0x80) & 0x4000000) == 0) &&

                 ((*(u32 *)(iVar3 + 0xb8) & 0x180) == 0)) || (*(char *)(iVar1 + 0x79) != '\0')) ||

               (((*(u32 *)(iVar1 + 0x80) & 0x800) != 0 || (*(char *)(iVar1 + 0x7a) == '\x03')))) ||

              ((uStack_4 = CONCAT11((char)((int)*(float *)(iVar3 + 0x34) / 5000),

                                    (char)((int)*(float *)(iVar3 + 0x30) / 5000)),

               uStack_4 == *(short *)(iVar1 + 0x40) ||

               (lVar2 = func_001F17B0((unsigned char *)(&uStack_4),0), lVar2 != 0)))) {

        if ((*(int *)(iVar3 + 0xc) == 0) || (lVar2 = func_00237D00(param_1), lVar2 != 0)) {

          func_00207930(param_1);

        }

      }

      else {

        *(u32 *)(iVar3 + 0xbc) = *(u32 *)(iVar3 + 0xbc) & 0xfff8003f;

        *(u8 *)(iVar3 + 0x7d) = 0;

      }

    }

  }

  else {

    func_002F04D0(param_1);

  }

  return;

}



/* MISSING ['0x669f8c', '0x6aa5dc'] */



/* 0x0022D600, 0x78 bytes. */

int func_0022D600(u8 *param_1, int param_2)

{


    int iVar1;

    u32 * puVar2;



  

  iVar1 = *(int *)(param_1 + 8);

  puVar2 = (u32 *)PS2_PTR((iVar1 * 0x14 + 0x74a140));

  if (param_2 == 0) {

    *puVar2 = *puVar2 & 0xfffff3ff;

  }

  else {

    func_0022D5D0(iVar1);

    func_0022D590(*(u32 *)(param_1 + 8));   /* a2 = param_1, kept across 0x22D5D0 */

    *puVar2 = *puVar2 | 0x800;

  }

  return param_2 == 0;

}



/* MISSING ['0x669de8', '0x669e30'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */



/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */



/* 0x002AA1E0, 0x5CC bytes. */

void func_002AA1E0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int *param_7, int param_8, int param_9)

{

    int iVar2;

    int iVar3;

    int iVar8;

    unsigned long long uVar1;

    unsigned long long uVar4;

    unsigned long long uVar5;

    unsigned long long uVar6;

    unsigned long long uVar7;



  

  iVar2 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar2 < 0) {

    iVar2 = iVar2 + 0x1ff;

  }

  iVar3 = ((param_6 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar3 < 0) {

    iVar3 = iVar3 + 0x1ff;

  }

  iVar8 = (iVar2 >> 9) * 0x10 + -0xe00;

  iVar2 = ((iVar2 >> 9) + (iVar3 >> 9)) * 0x10 + -0xe00;

  *(unsigned long long *)(param_1 + 0x20) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  uVar6 = (long long)(0xfffe - param_4) << 0x20;

  *(unsigned long long *)(param_1 + 0x38) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  uVar7 = (unsigned long long)(param_2 * 0x10 + 0x7000);

  uVar5 = (unsigned long long)((param_2 + 0x10) * 0x10 + 0x7000);

  uVar4 = (unsigned long long)((param_2 + 0x10 + param_5 + -0x20) * 0x10 + 0x7000);

  *(unsigned long long *)(param_1 + 0x50) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  uVar1 = (unsigned long long)((param_2 + 0x20 + param_5 + -0x20) * 0x10 + 0x7000);

  *(unsigned long long *)(param_1 + 0x68) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x28) = 0x80008;

  *(unsigned long long *)(param_1 + 0x40) = 0x80108;

  *(unsigned long long *)(param_1 + 0x58) = 0x2f80008;

  *(unsigned long long *)(param_1 + 0x70) = 0x2f80108;

  *(unsigned long long *)(param_1 + 0x30) = uVar6 | uVar7 | (long long)(iVar8 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x48) = uVar6 | uVar5 | (long long)(iVar8 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x60) = uVar6 | uVar7 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x78) = uVar6 | uVar5 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0xa0) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xb8) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xd0) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xe8) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xa8) = 0x80108;

  *(unsigned long long *)(param_1 + 0xc0) = 0x80188;

  *(unsigned long long *)(param_1 + 0xd8) = 0x2f80108;

  *(unsigned long long *)(param_1 + 0xf0) = 0x2f80188;

  *(unsigned long long *)(param_1 + 0xb0) = uVar6 | uVar5 | (long long)(iVar8 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 200) = uVar6 | uVar4 | (long long)(iVar8 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0xe0) = uVar6 | uVar5 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0xf8) = uVar6 | uVar4 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x120) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x138) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x150) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x168) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x128) = 0x80188;

  *(unsigned long long *)(param_1 + 0x140) = 0x80288;

  *(unsigned long long *)(param_1 + 0x158) = 0x2f80188;

  *(unsigned long long *)(param_1 + 0x170) = 0x2f80288;

  *(unsigned long long *)(param_1 + 0x130) = uVar6 | uVar4 | (long long)(iVar8 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x148) = uVar6 | uVar1 | (long long)(iVar8 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x160) = uVar6 | uVar4 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x178) = uVar6 | uVar1 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10;

  return;

}



/* 0x002AB4E0, 0x334 bytes, matching. Draws shop row `it` (+0 price, +4 item, +8 new mark, +9 owned) in the
 * box (x, y, w, h) of texture bank `tex`: the selected frame when `sel` == 1, else the plain one
 * with the shadow 0x0045CEB4 when the price is beyond the gold 0x0029FB70 or not owned, and
 * 0x0045CEB0 for item kinds 5 and up; then the icon, name, price and the new mark. */
void func_002AB4E0(int tex, int x, int y, int w, int h, int *it, int sel, int layer)
{
    char buf[16];
    int n;
    int col;

    for (n = it[0] / 10; n > 0; n /= 10)
        ;
    if (sel == 1) {
        func_002C8500(x, y, 0, w, h, 0x80, layer);
    } else {
        func_002C80A0(x, y, 0, w, h, 0x80, layer);
        if (it[0] > func_0029FB70() || ((u8 *)it)[9] == 0)
            func_002C98E0(x, y, 0, w, h, RGB_ARG(g_0045CEB4), 0x4A, 0x4A, layer);
        if (!(func_002A85C0(it[1]) < 5)) {
            func_002C98E0(x, y, 0, w, h, RGB_ARG(g_0045CEB0), 0, 0x32, layer);
            *(u32 *)(g_0056CCA4 + 0x14) = 3;
            *(u32 *)(g_0056CCA4 + 0x10) = 0x16;
        }
    }
    if (func_002A85C0(it[1]) >= 5)
        col = 0x17;
    else
        col = 6;
    func_002AB450(x + 10, y + (h - 0x10) / 2, it[1], layer);
    *(u32 *)(g_0056CCA4 + 0x0) = col;
    *(u32 *)(g_0056CCA4 + 0x4) = col;
    *(u32 *)(g_0056CCA4 + 0x8) = col;
    *(u32 *)(g_0056CCA4 + 0xC) = col;
    *(float *)(g_0056CCA4 + 0x1C) = 16.0f;
    *(float *)(g_0056CCA4 + 0x20) = 16.0f;
    func_00146B40((const unsigned char *)func_002A85D0(it[1]), x + 0x1A, y + 3, 0x7A, 0x10, layer, 0);
    *(float *)(g_0056CCA4 + 0x1C) = 16.0f;
    *(float *)(g_0056CCA4 + 0x20) = 16.0f;
    *(u32 *)(g_0056CCA4 + 0x0) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    func_001204B0(buf, g_00441230, it[0]);
    CALL_002C5020(16.0f, buf, x + 0xDA, y + 3, layer, 0, col);
    func_002A85F0(0x18, x + 0xDA, y + 3, 0, layer, 0x80);
    if (((u8 *)it)[8] == 1)
        func_001ABE40((unsigned char *)PS2_PTR(tex), 0x11, x + 0xE1, y - 5, 0, 0x20, 0x20, 0x80, layer, 0);
    if (!(func_002A85C0(it[1]) < 5))
        *(u32 *)(g_0056CCA4 + 0x14) = 1;
}



/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */



/* MISSING ['0x4120c0', '0x4120c4', '0x4120c8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */



/* 0x002C2340, 0x16C bytes, matching. Object `o` (when +0x69 & 7 is clear) joins or leaves the record of its
 * kind (0x001FF100 of +0x54): actions 0 / 2 add it (making the record with 0x0027E8C0 and the
 * value of 0x0027F120 when missing; count +0xB), 1 / 3 take it away, by its flag +0x67 and the
 * state word 0x0045CF38 of that flag. 0 when nothing could be done. */
extern int g_0045CF38[2];                   /* (small data) */
static inline int c2340_adds(u32 k)
{
    int v;

    switch (k) {
    case 0:
    case 2:
        v = 1;
        break;
    case 1:
    case 3:
        v = 0;
        break;
    default:
        v = 0;
        break;
    }
    return v;
}

int func_002C2340(u8 *o, int kind)
{
    u32 id;
    u8 *e;
    int busy;

    if (!(o[0x69] & 7) != 0) {
        id = (u8)func_001FF100(*(u16 *)(o + 0x54), 10);
        e = (u8 *)func_0027E5F0(id);
        busy = g_0045CF38[o[0x67]] != 0;
        if (c2340_adds((u8)kind)) {
            if (!busy) {
                if (e == 0) {
                    e = (u8 *)MAKE_RECORD(id, kind);
                    if (e != 0) {
                        e[10] = *func_0027F120(id);
                        e[11] = 0;
                    }
                }
                if (e == 0)
                    return 0;
                e[11]++;
                o[0x67] = 1;
                return 1;
            }
        } else if (busy) {
            if (e == 0)
                return 0;
            e[11]--;
            o[0x67] = 0;
            return 1;
        }
        return 1;
    }
    return 0;
}



/* 0x002C8720, 0x394 bytes. */

void func_002C8720(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int *param_7, int param_8)

{

    int iVar2;

    int iVar3;

    int iVar7;

    unsigned long long uVar1;

    unsigned long long uVar4;

    unsigned long long uVar5;

    unsigned long long uVar6;



  

  uVar1 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f5c);

  iVar2 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar2 < 0) {

    iVar2 = iVar2 + 0x1ff;

  }

  iVar3 = ((param_6 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar3 < 0) {

    iVar3 = iVar3 + 0x1ff;

  }

  iVar3 = iVar3 >> 9;

  if (param_5 < 0x20) {

    param_5 = 0x20;

  }

  if (iVar3 < 0x18) {

    iVar3 = 0x18;

  }

  *(unsigned long long *)(param_1 + 0x18) = uVar1;

  iVar7 = (iVar2 >> 9) * 0x10 + -0xe00;

  iVar3 = (iVar3 + (iVar2 >> 9)) * 0x10 + -0xe00;

  iVar2 = (int)param_5 + -0x20;

  *(unsigned long long *)(param_1 + 0x20) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x28) = 0x4880808;

  uVar6 = (long long)(0xfffe - param_4) << 0x20;

  *(unsigned long long *)(param_1 + 0x38) = 0x5d80908;

  uVar5 = (unsigned long long)((param_2 + 0x10) * 0x10 + 0x7000);

  uVar4 = (unsigned long long)((iVar2 + param_2 + 0x10) * 0x10 + 0x7000);

  *(unsigned long long *)(param_1 + 0x30) =

       uVar6 | (long long)(param_2 * 0x10 + 0x7000) | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x40) = uVar6 | uVar5 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x68) = uVar1;

  *(unsigned long long *)(param_1 + 0x70) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x78) = 0x4880908;

  *(unsigned long long *)(param_1 + 0x88) = 0x5d80988;

  *(unsigned long long *)(param_1 + 0x80) = uVar6 | uVar5 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x90) = uVar6 | uVar4 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0xb8) = uVar1;

  *(unsigned long long *)(param_1 + 0xc0) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 200) = 0x4880988;

  *(unsigned long long *)(param_1 + 0xd8) = 0x5d80a88;

  *(unsigned long long *)(param_1 + 0xd0) = uVar6 | uVar4 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0xe0) =

       uVar6 | (long long)((param_2 + 0x20 + iVar2) * 0x10 + 0x7000) |

               (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  return;

}



/* 0x002C92A0, 0x634 bytes. */

void func_002C92A0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int *param_7, int param_8, int param_9)

{

    int iVar2;

    int iVar3;

    int iVar9;

    unsigned long long uVar1;

    unsigned long long uVar4;

    unsigned long long uVar5;

    unsigned long long uVar6;

    unsigned long long uVar7;

    unsigned long long uVar8;



  

  uVar1 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f5c);

  iVar2 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar2 < 0) {

    iVar2 = iVar2 + 0x1ff;

  }

  iVar3 = ((param_6 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar3 < 0) {

    iVar3 = iVar3 + 0x1ff;

  }

  iVar3 = iVar3 >> 9;

  if (param_5 < 0x20) {

    param_5 = 0x20;

  }

  if (iVar3 < 0x18) {

    iVar3 = 0x18;

  }

  *(unsigned long long *)(param_1 + 0x18) = uVar1;

  iVar9 = (iVar2 >> 9) * 0x10 + -0xe00;

  iVar3 = (iVar3 + (iVar2 >> 9)) * 0x10 + -0xe00;

  iVar2 = (int)param_5 + -0x20;

  *(unsigned long long *)(param_1 + 0x20) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  uVar8 = (unsigned long long)(param_2 * 0x10 + 0x7000);

  uVar7 = (long long)(0xfffe - param_4) << 0x20;

  *(unsigned long long *)(param_1 + 0x38) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  uVar6 = (unsigned long long)((param_2 + 0x10) * 0x10 + 0x7000);

  uVar5 = (unsigned long long)((iVar2 + param_2 + 0x10) * 0x10 + 0x7000);

  uVar4 = (unsigned long long)((param_2 + 0x20 + iVar2) * 0x10 + 0x7000);

  *(unsigned long long *)(param_1 + 0x50) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x68) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x28) = 0x4880808;

  *(unsigned long long *)(param_1 + 0x40) = 0x4880908;

  *(unsigned long long *)(param_1 + 0x58) = 0x5f80808;

  *(unsigned long long *)(param_1 + 0x70) = 0x5f80908;

  *(unsigned long long *)(param_1 + 0x30) = uVar7 | uVar8 | (long long)(iVar9 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x48) = uVar7 | uVar6 | (long long)(iVar9 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x60) = uVar7 | uVar8 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x78) = uVar7 | uVar6 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x98) = uVar1;

  *(unsigned long long *)(param_1 + 0xa0) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xb8) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xd0) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xe8) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0xa8) = 0x4880908;

  *(unsigned long long *)(param_1 + 0xc0) = 0x4880988;

  *(unsigned long long *)(param_1 + 0xd8) = 0x5f80908;

  *(unsigned long long *)(param_1 + 0xf0) = 0x5f80988;

  *(unsigned long long *)(param_1 + 0xb0) = uVar7 | uVar6 | (long long)(iVar9 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 200) = uVar7 | uVar5 | (long long)(iVar9 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0xe0) = uVar7 | uVar6 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0xf8) = uVar7 | uVar5 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x118) = uVar1;

  *(unsigned long long *)(param_1 + 0x120) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x138) = (long long)CONCAT43(param_8,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x150) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x168) = (long long)CONCAT43(param_9,*param_7) | 0x3f80000000000000;

  *(unsigned long long *)(param_1 + 0x128) = 0x4880988;

  *(unsigned long long *)(param_1 + 0x140) = 0x4880a88;

  *(unsigned long long *)(param_1 + 0x158) = 0x5f80988;

  *(unsigned long long *)(param_1 + 0x170) = 0x5f80a88;

  *(unsigned long long *)(param_1 + 0x130) = uVar7 | uVar5 | (long long)(iVar9 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x148) = uVar7 | uVar4 | (long long)(iVar9 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x160) = uVar7 | uVar5 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)(param_1 + 0x178) = uVar7 | uVar4 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10;

  return;

}



/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */



/* 0x002D0F10, 0x6A4 bytes. */

void func_002D0F10(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)

{

    int aiStack_8[2];

    int iVar1;

    int iVar7;

    int iVar8;

    int * piVar6;

    unsigned long long uVar2;

    u32 uVar3;

    unsigned long long uVar4;

    unsigned long long uVar5;

    unsigned long long uVar9;

    u32 unaff_s7_lo;



  

  uVar3 = 2;

  if (param_6 != 2) {

    uVar3 = 1;

    if (param_6 == 1) {

      uVar3 = 0;

    }

    else if (param_6 != 0) {

      uVar3 = unaff_s7_lo;

    }

  }

  iVar7 = 0;

  piVar6 = aiStack_8;

  do {

    uVar2 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f61);

    iVar1 = PS2_ADDR(func_00105860(uVar2,0));

    *piVar6 = iVar1;

    uVar2 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f61);

    iVar7 = iVar7 + 1;

    *(unsigned long long *)PS2_PTR((*piVar6 + 0x18)) = uVar2;

    piVar6 = piVar6 + 1;

  } while (iVar7 < 2);

  *(unsigned long long *)PS2_PTR((aiStack_8[0] + 0x20)) = 0x3f80000080808080;

  *(unsigned long long *)PS2_PTR((aiStack_8[0] + 0x28)) = 0x1d480008;

  *(unsigned long long *)PS2_PTR((aiStack_8[0] + 0x38)) = 0x1d7805f8;

  iVar7 = ((param_2 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar7 < 0) {

    iVar7 = iVar7 + 0x1ff;

  }

  iVar1 = (iVar7 >> 9) * 0x10 + -0xe00;

  uVar4 = (long long)(0xfffe - param_3) << 0x20;

  *(unsigned long long *)PS2_PTR((aiStack_8[0] + 0x30)) =

       uVar4 | (long long)(param_1 * 0x10 + 0x7000) | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10;

  iVar7 = (((param_2 + 0x1c) * 0x280) / 0x1e0) * 0x1c0;

  if (iVar7 < 0) {

    iVar7 = iVar7 + 0x1ff;

  }

  iVar7 = (iVar7 >> 9) * 0x10 + -0xe00;

  uVar9 = (unsigned long long)((param_1 + 0x60) * 0x10 + 0x7000);

  iVar8 = 0;

  piVar6 = aiStack_8;

  *(unsigned long long *)PS2_PTR((aiStack_8[0] + 0x40)) = uVar4 | uVar9 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)PS2_PTR((aiStack_8[1] + 0x20)) = 0x3f80000080808080;

  *(unsigned long long *)PS2_PTR((aiStack_8[1] + 0x28)) = 0x1d480608;

  *(unsigned long long *)PS2_PTR((aiStack_8[1] + 0x38)) = 0x1d780678;

  *(unsigned long long *)PS2_PTR((aiStack_8[1] + 0x30)) = uVar4 | uVar9 | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10;

  *(unsigned long long *)PS2_PTR((aiStack_8[1] + 0x40)) =

       uVar4 | (long long)((param_1 + 0x120) * 0x10 + 0x7000) |

               (long long)(iVar7 / g_70000154 + 0x8000) << 0x10;

  do {

    func_00105900((unsigned char *)PS2_PTR(*piVar6),param_5);

    iVar8 = iVar8 + 1;

    piVar6 = piVar6 + 1;

  } while (iVar8 < 2);

  uVar2 = PS2_ADDR(func_00105620());

  func_001055E0((unsigned char *)PS2_PTR(uVar2));

  uVar3 = uVar3 & 0xff;

  uVar5 = (unsigned long long)U24((g_004421E0 + 0x0) + uVar3 * 4) | 0x3f80000000000000;

  uVar4 = (unsigned long long)U24((g_004421E0 + 0x0) + uVar3 * 4) | 0x3f80000033000000;

  iVar8 = (int)uVar2;

  *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x18) = uVar5;

  *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x28) = uVar4;

  *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x38) = uVar5;

  *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x48) = uVar4;

  if (uVar3 == 2) {

    uVar9 = (unsigned long long)((param_1 + 0x76) * 0x10 + 0x7000);

    uVar4 = (unsigned long long)((param_1 + 0x146) * 0x10 + 0x7000);

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x20) =

         uVar9 | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x30) =

         uVar4 | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x40) =

         uVar9 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x50) =

         uVar4 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    func_001056C0((unsigned char *)PS2_PTR(uVar2),param_5);

  }

  else if (uVar3 == 1) {

    uVar4 = (unsigned long long)((param_1 + 0x128) * 0x10 + 0x7000);

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x20) =

         uVar9 | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x30) =

         uVar4 | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x40) =

         uVar9 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x50) =

         uVar4 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    func_001056C0((unsigned char *)PS2_PTR(uVar2),param_5);

  }

  else if (uVar3 == 0) {

    uVar9 = (unsigned long long)((param_1 + 0x66) * 0x10 + 0x7000);

    uVar4 = (unsigned long long)((param_1 + 0x126) * 0x10 + 0x7000);

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x20) =

         uVar9 | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x30) =

         uVar4 | (long long)(iVar1 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x40) =

         uVar9 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar8) + 0x50) =

         uVar4 | (long long)(iVar7 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

    func_001056C0((unsigned char *)PS2_PTR(uVar2),param_5);

  }

  return;

}



/* MISSING ['0x428206', '0x428256', '0x4282f6', '0x4422d8', '0x4422dc', '0x4423a4', '0x4423cc', '0x44241c'] */



/* MISSING ['0x45d5ec'] */



/* 0x002E73B0, 0x130 bytes, matching. Resets the 100 drops of both views (0x0045D630, 0x30 bytes each):
 * their phase (+0x28) runs 0-9, their state (+0x2C) is -2. */
extern ps2ptr g_0045D630[2];               /* (small data) per view: drops (PS2 addresses) */
#pragma push
#pragma opt_unroll_loops on
void func_002E73B0(void)
{
    int i;
    int k;
    u8 *e;

    for (i = 0; i < 2; i++) {
        if (g_0045D630[i] != 0) {
            e = (u8 *)PS2_PTR(g_0045D630[i]);
            for (k = 0; k < 100; k++) {
                *(int *)(e + 0x28) = k % 10;
                *(int *)(e + 0x2C) = -2;
                e += 0x30;
            }
        }
    }
}
#pragma pop



/* 0x002E7AA0, 0xF8 bytes. */

void func_002E7AA0(int param_1)

{

    int iVar1;

    int iVar2;

    int iVar3;

    int iVar7;

    u32 uVar4;

    u32 uVar5;

    u32 uVar6;



  

  iVar7 = 0;

  iVar2 = *(int *)PS2_PTR(((int)0x464BF0 + param_1 * 4 + -0x75c0));

  iVar1 = *(int *)PS2_PTR(((int)0x464BF0 + param_1 * 4 + -0x75b0));

  do {

    uVar6 = g_700000CC;

    uVar5 = g_700000C8;

    uVar4 = g_700000C4;

    if ((*(int *)((u8 *)PS2_PTR(iVar2) + 0x2c) < 0) || (*(int *)((u8 *)PS2_PTR(iVar2) + 0x2c) < *(int *)((u8 *)PS2_PTR(iVar2) + 0x28))) {

      iVar3 = iVar1 + g_70000150 * 0x660 + iVar7 * 0x10;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x20) = g_700000C0;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x24) = uVar4;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x28) = uVar5;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x2c) = uVar6;

      *(u32 *)((u8 *)PS2_PTR(iVar1) + g_70000150 * 0x660 + iVar7 * 0x10 + 0x24) = 0x49742400;

    }

    else {

      iVar3 = iVar1 + g_70000150 * 0x660 + iVar7 * 0x10;

      uVar4 = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x14);

      uVar5 = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x18);

      uVar6 = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x1c);

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x20) = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x10);

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x24) = uVar4;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x28) = uVar5;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x2c) = uVar6;

    }

    iVar7 = iVar7 + 1;

    iVar2 = iVar2 + 0x30;

  } while (iVar7 < 100);

  return;

}



/* 0x0034E760, 0x1B0 bytes, matching. A group's next action: when its countdown (+9) runs out (or 3 times in

 * 100), for each of its two choices (func_0036F290 / func_0036DD30, choice kinds 21-30) the test

 * of that kind (a local copy of the table at 0x00415520) on the target from

 * func_0034DE70; the first one that passes is applied (func_0034E130) and the countdown restarts.

 * (Rewritten by hand: the generated draft called through garbage, Ghidra lost the table copy.) */

typedef int (*ChoiceTest)(u8 *t);
void func_0034E760(u8 *param_1)
{
    ChoiceTest tests[10] = {
        func_0034E1B0, func_0034E370, (ChoiceTest)func_0034E430, (ChoiceTest)func_0034E450,
        (ChoiceTest)func_0034E470, func_0034E490, func_0034E5A0, func_0034E5F0, func_0034E6C0,
        func_0034E720,
    };
    u8 *target;
    u32 k;
    u32 kind;
    int side;

    side = func_0034B160(PS2_ADDR(param_1));
    if (func_0036D300() == 0 && side == 0)
        return;
    if (param_1[9] != 0)
        param_1[9] = param_1[9] - 1;
    if (param_1[9] != 0) {
        g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
        if (((g_7000015C >> 0x10) & 0xFFFF) % 100 >= 3)
            return;
    }
    target = func_0034DE70(param_1);
    if (target == 0)
        return;
    for (k = 0; k < 2; k++) {
        if (func_0036F290(side, k) != 0) {
            kind = func_0036DD30(side, k);
            if (tests[kind - 21](target) != 0) {
                func_0034E130(kind, target);
                param_1[9] = func_0034B760();
            }
        }
    }
}



/* 0x0036C530, 0x470 bytes. */

void func_0036C530(void)

{

    u8 auStack_10[16];

    u8 auStack_20[16];

    u8 auStack_40[32];

    u8 auStack_60[32];

    int iVar1;

    int iVar10;

    int iVar2;

    int iVar8;

    int iVar9;

    long long lVar4;

    long long lVar5;

    long long lVar6;

    unsigned long long uVar11;

    unsigned long long uVar12;

    unsigned long long uVar3;

    u32 uVar7;

    long long unaff_s0;



  

  func_003653F0(auStack_10,(int *)(auStack_40),8);

  func_003653F0(auStack_20,(int *)(auStack_60),8);

  uVar3 = func_003620E0(1,0);

  lVar4 = func_002F4080(uVar3);

  iVar8 = 0;

  do {

    uVar3 = PS2_ADDR(func_0033EF80(iVar8 + 8));

    if (((*(u32 *)PS2_PTR(((int)uVar3 + 100)) & 1) != 0) && (lVar5 = func_0033B090((unsigned char **)PS2_PTR(uVar3)), lVar5 == 0)) {

      uVar3 = func_003620E0(1,iVar8);

      lVar5 = func_002F4080(uVar3);

      if (lVar5 == lVar4) {

        func_00364E40(auStack_10,iVar8);

      }

    }

    iVar8 = iVar8 + 1;

  } while (iVar8 < 8);

  iVar8 = func_00365050(auStack_10);

  lVar5 = func_0036B260();

  if (lVar5 != 0) {

    uVar3 = func_00362570();

    lVar5 = func_0035D5B0(uVar3);

    if (lVar5 == 0) {

      unaff_s0 = 0;

      lVar5 = func_003279B0();

      lVar6 = func_002FB3B0(lVar4);

      if (lVar6 == 1) {

        unaff_s0 = 1;

      }

      else {

        lVar6 = func_0036C4B0(1);

        if ((lVar6 == 8) || (lVar5 != 0)) {

          if (lVar5 == 1) {

            uVar3 = func_0030D150();

            lVar4 = func_0030C440(uVar3,lVar4);

            if (lVar4 == 0) {

              unaff_s0 = 1;

            }

          }

        }

        else {

          unaff_s0 = 1;

        }

      }

      if ((unaff_s0 != 0) && (iVar9 = 0, 0 < iVar8)) {

        do {

          iVar1 = PS2_ADDR((u8 *)PS2_PTR(func_00365030(auStack_10,iVar9)));

          iVar9 = iVar9 + 1;

          *(u32 *)PS2_PTR((iVar1 * 4 + 0x7b9808)) = 2;

        } while (iVar9 < iVar8);

      }

    }

  }

  iVar9 = 0;

  iVar1 = PS2_ADDR(g_007B9620);

  do {

    uVar3 = PS2_ADDR(func_0033EF80(iVar9 + 8));

    if ((((*(u32 *)PS2_PTR(((int)uVar3 + 100)) & 1) != 0) && (lVar4 = func_0033B090((unsigned char **)PS2_PTR(uVar3)), lVar4 == 0)) &&

       (lVar4 = func_0033B320((unsigned char **)PS2_PTR(uVar3)), lVar4 != 0)) {

      *(u32 *)PS2_PTR((iVar1 + 0x1e8)) = 2;

      func_003651F0(auStack_10,iVar9);

      iVar8 = func_00365050(auStack_10);

    }

    iVar9 = iVar9 + 1;

    iVar1 = iVar1 + 4;

  } while (iVar9 < 8);

  lVar4 = func_0036B260();

  if (lVar4 != 0) {

    iVar1 = 0;

    iVar9 = 0;

    if (0 < iVar8) {

      do {

        lVar4 = func_00365030(auStack_10,iVar9);

        iVar10 = (int)lVar4;

        iVar2 = PS2_ADDR(func_0033EF80(iVar10 + 8));

        iVar2 = PS2_ADDR(func_00338410((iVar2 + -0x6a1d58) / 0x68));

        if (*(char *)((u8 *)PS2_PTR(iVar2) + 0x25) == 'G') {

          lVar5 = func_0036B200();

          if (lVar5 == 0) {

            if (unaff_s0 != 0) {

              *(u32 *)PS2_PTR((iVar10 * 4 + 0x7b9808)) = 1;

            }

          }

          else {

            lVar5 = func_0036C4B0(1);

            if (lVar4 == lVar5) {

              uVar7 = 1;

            }

            else {

              uVar7 = 2;

            }

            g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;

            if (((g_7000015C >> 0x10) & 0xFFFF) % 10 < uVar7) {

              iVar1 = iVar1 + 1;

              *(u32 *)PS2_PTR((iVar10 * 4 + 0x7b9808)) = 2;

            }

          }

        }

        else {

          iVar1 = iVar1 + 1;

          *(u32 *)PS2_PTR((iVar10 * 4 + 0x7b9808)) = 2;

        }

        iVar9 = iVar9 + 1;

      } while (iVar9 < iVar8);

    }

    if (iVar1 == 0) {

      func_00365230(auStack_20);

      iVar9 = 0;

      uVar11 = 0x7fffffff;

      if (0 < iVar8) {

        do {

          uVar3 = func_00365030(auStack_10,iVar9);

          iVar1 = PS2_ADDR(func_0033EF80((int)uVar3 + 8));

          iVar1 = PS2_ADDR(func_00338410((iVar1 + -0x6a1d58) / 0x68));

          uVar12 = (unsigned long long)*(u16 *)PS2_PTR((iVar1 + 0x1a));

          if (uVar12 < uVar11) {

            func_00365230(auStack_20);

            func_00364E40(auStack_20,uVar3);

            uVar11 = uVar12;

          }

          else if (uVar12 == uVar11) {

            func_00364E40(auStack_20,uVar3);

          }

          iVar9 = iVar9 + 1;

        } while (iVar9 < iVar8);

      }

      iVar8 = func_00365060(auStack_20);

      *(u32 *)PS2_PTR((iVar8 * 4 + 0x7b9808)) = 2;

    }

  }

  return;

}



/* 0x0038E020, 0x6EC bytes. */

void func_0038E020(void)

{

    int iVar1;

    int iVar2;

    int iVar3;

    int iVar4;

    long long lVar5;

    long long lVar6;

    int * piVar9;

    int sVar8;

    unsigned long long uVar7;

    int unaff_s0_lo;

    int unaff_s2_lo;

    long long unaff_s4;



  

  iVar1 = PS2_ADDR(func_00390940());

  iVar2 = func_0038DC40();

  iVar3 = func_0038DC60();

  if (*(int *)((u8 *)PS2_PTR(iVar1) + 0x8e64) == 6) {

    iVar1 = 0;

  }

  else if (*(int *)((u8 *)PS2_PTR(iVar1) + 0x8e64) == 7) {

    iVar1 = 1;

  }

  else {

    iVar1 = 0;

  }

  lVar5 = func_00363620(iVar1);

  lVar6 = func_003DC2D0(0x15);

  if ((lVar6 == 0) && (lVar6 = func_003DC2D0(0x16), lVar6 == 0)) {

    iVar4 = *(int *)PS2_PTR((iVar2 + 0x61f0));

    if (iVar4 == 0) {

      if (((*(u8 *)(g_0050074C + 0x18)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0x19)) & 1) != 1) {

        unaff_s2_lo = 0;

      }

      else {

        unaff_s2_lo = (*(u16 *)(g_0050074C + 0x0));

      }

      unaff_s0_lo = (*(u16 *)(g_0050074C + 0x2));

      if (((*(u8 *)(g_0050074C + 0x18)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0x19)) & 1) != 1) {

        unaff_s0_lo = 0;

      }

    }

    else if (iVar4 == 1) {

      if (((*(u8 *)(g_0050074C + 0xA0)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0xA1)) & 1) != 1) {

        unaff_s2_lo = 0;

      }

      else {

        unaff_s2_lo = (*(u16 *)(g_0050074C + 0x88));

      }

      unaff_s0_lo = (*(u16 *)(g_0050074C + 0x8A));

      if (((*(u8 *)(g_0050074C + 0xA0)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0xA1)) & 1) != 1) {

        unaff_s0_lo = 0;

      }

    }

    if (((unaff_s2_lo & 0x40) == 0) || (*(int *)PS2_PTR((iVar2 + 0x40)) < 0)) {

      if ((unaff_s2_lo & 0x10) == 0) {

        if ((unaff_s0_lo & 0x2000) == 0) {

          if ((unaff_s0_lo & 0x8000) == 0) {

            if ((unaff_s0_lo & 0x1000) == 0) {

              if ((unaff_s0_lo & 0x4000) != 0) {

                iVar1 = *(int *)PS2_PTR((*(int *)PS2_PTR((iVar2 + 0x14)) * 4 + iVar2 + 0x6c));

                if (*(int *)PS2_PTR((iVar2 + 0x40)) < iVar1 + -1) {

                  func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);

                  *(int *)PS2_PTR((iVar2 + 0x40)) = *(int *)PS2_PTR((iVar2 + 0x40)) + 1;

                  func_003D94D0(0);

                }

                else if ((1 < iVar1) && ((unaff_s2_lo & 0x4000) != 0)) {

                  func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);

                  *(u32 *)PS2_PTR((iVar2 + 0x40)) = 0;

                  func_003D94D0(0);

                }

              }

            }

            else if (*(int *)PS2_PTR((iVar2 + 0x40)) < 1) {

              if ((1 < *(int *)PS2_PTR((*(int *)PS2_PTR((iVar2 + 0x14)) * 4 + iVar2 + 0x6c))) &&

                 ((unaff_s2_lo & 0x1000) != 0)) {

                func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);

                *(int *)PS2_PTR((iVar2 + 0x40)) = *(int *)PS2_PTR((*(int *)PS2_PTR((iVar2 + 0x14)) * 4 + iVar2 + 0x6c)) + -1;

                func_003D94D0(0);

              }

            }

            else {

              func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);

              *(int *)PS2_PTR((iVar2 + 0x40)) = *(int *)PS2_PTR((iVar2 + 0x40)) + -1;

              func_003D94D0(0);

            }

          }

          else if (0 < *(int *)PS2_PTR((iVar2 + 0x14))) {

            func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);

            iVar1 = *(int *)PS2_PTR((iVar2 + 0x14)) + -1;

            *(int *)PS2_PTR((iVar2 + 0x14)) = iVar1;

            if (*(int *)PS2_PTR((iVar1 * 4 + iVar2 + 0x6c)) < 1) {

              *(u32 *)PS2_PTR((iVar2 + 0x40)) = 0xffffffff;

            }

            else {

              *(u32 *)PS2_PTR((iVar2 + 0x40)) = 0;

            }

            func_003D94D0(1);

          }

        }

        else if (*(int *)PS2_PTR((iVar2 + 0x14)) < 10) {

          func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);

          iVar1 = *(int *)PS2_PTR((iVar2 + 0x14)) + 1;

          *(int *)PS2_PTR((iVar2 + 0x14)) = iVar1;

          if (*(int *)PS2_PTR((iVar1 * 4 + iVar2 + 0x6c)) < 1) {

            *(u32 *)PS2_PTR((iVar2 + 0x40)) = 0xffffffff;

          }

          else {

            *(u32 *)PS2_PTR((iVar2 + 0x40)) = 0;

          }

          func_003D94D0(1);

        }

      }

      else {

        func_0038E820();

        func_0023AD10(2,0,0x2cdc,0x2cdc,0x1000);

      }

    }

    else {

      if (iVar4 == 1) {

        func_003622F0(1,1);

      }

      lVar6 = func_002F27D0(*(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar2 + 0x40)) * 4 + *(int *)PS2_PTR((iVar2 + 0x14)) * 0x67c + iVar2 +

                            0x98)));

      iVar3 = iVar1 * 4 + iVar3;

      piVar9 = (int *)PS2_PTR((iVar3 + 0x30));

      func_00362110(iVar1,*(u32 *)((u8 *)PS2_PTR(iVar3) + 0x30),lVar6);

      uVar7 = func_0038D140();

      iVar3 = func_0038D180(uVar7,lVar5);

      uVar7 = func_003623B0();

      iVar4 = func_0038D070(uVar7,lVar5 != 0,*piVar9);

      iVar3 = (iVar4 * iVar3) / 10;

      if (10000 < iVar3) {

        iVar3 = 10000;

      }

      func_00362220(iVar1,*piVar9,iVar3);

      func_003621B0(iVar1,*piVar9,10000);

      if (iVar1 == 0) {

        iVar3 = 0;

        do {

          lVar5 = func_00362160(1,iVar3);

          if (lVar6 == lVar5) {

            if (*(int *)PS2_PTR((iVar2 + 0x61f0)) == 0) {

              unaff_s4 = func_0038DC80(iVar3);

            }

            else if (*(int *)PS2_PTR((iVar2 + 0x61f0)) == 1) {

              unaff_s4 = func_0038DC80(iVar3);

            }

            func_00362110(1,iVar3,unaff_s4);

            if (iVar3 == 0) {

              if (unaff_s4 == 0x252) {

                sVar8 = 0x2f9;

              }

              else {

                sVar8 = *(short *)PS2_PTR(((*(u32 *)(g_005BA6A0 + 0x0)) + (int)unaff_s4 * 0x2c));

                if ((sVar8 == 0x18) || (sVar8 == 0x2d2)) {

                  sVar8 = 0x17;

                }

              }

              func_00362990(1,sVar8);

            }

            break;

          }

          iVar3 = iVar3 + 1;

        } while (iVar3 < 8);

      }

      if (*piVar9 == 0) {

        lVar5 = func_00362160(iVar1,0);

        if (lVar5 == 0x252) {

          sVar8 = 0x2f9;

        }

        else {

          func_003620E0(iVar1,0);

          iVar2 = PS2_ADDR((u8 *)PS2_PTR(func_00362160(iVar1,0)));

          sVar8 = *(short *)PS2_PTR(((*(u32 *)(g_005BA6A0 + 0x0)) + iVar2 * 0x2c));

          if ((sVar8 == 0x18) || (sVar8 == 0x2d2)) {

            sVar8 = 0x17;

          }

        }

        func_00362990(iVar1,sVar8);

      }

      func_0038E820();

      func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);

    }

  }

  return;

}



/* 0x003ABC80, 0x598 bytes. */

void func_003ABC80(void)

{

    int bVar2;

    int cVar1;

    int iVar10;

    int iVar11;

    int iVar13;

    int iVar14;

    int iVar15;

    int iVar16;

    u8 * iVar3;

    int iVar8;

    int iVar9;

    unsigned long long uVar12;

    u32 uVar4;

    u32 uVar5;

    u32 uVar6;

    u32 uVar7;



  

  iVar3 = func_0021A630();

  iVar14 = 0;

  g_7000015C = *(u32 *)(iVar3 + 0x1670) | 1;

  do {

    iVar13 = PS2_ADDR(iVar3 + iVar14 * 4);

    *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x167c) = 0;

    *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x16e4) = 0;

    if (*(int *)PS2_PTR((iVar14 * 0x48 + 0x669e00)) != 0) {

      cVar1 = func_0036B6F0(iVar14);

      if (cVar1 == '\0') {

        uVar12 = 0;

      }

      else {

        uVar12 = func_0036B6F0(iVar14);

        uVar12 = uVar12 & 0xff;

      }

      if (uVar12 < 0x100) {

        cVar1 = func_0036B6F0(iVar14);

        if (cVar1 == '\0') {

          uVar4 = 0;

        }

        else {

          uVar4 = func_0036B6F0(iVar14);

          uVar4 = uVar4 & 0xff;

        }

      }

      else {

        uVar4 = 0xff;

      }

      cVar1 = func_0036B510(iVar14);

      if (cVar1 == '\0') {

        bVar2 = 0;

      }

      else {

        bVar2 = func_0036B510(iVar14);

      }

      if (bVar2 < 0x13) {

        cVar1 = func_0036B510(iVar14);

        if (cVar1 == '\0') {

          uVar5 = 0;

        }

        else {

          uVar5 = func_0036B510(iVar14);

          uVar5 = uVar5 & 0xff;

        }

      }

      else {

        uVar5 = 0x12;

      }

      cVar1 = func_0036B580(1);

      if (cVar1 == '\0') {

        bVar2 = 0;

      }

      else {

        bVar2 = func_0036B580(1);

      }

      if (bVar2 < 0x13) {

        cVar1 = func_0036B580(1);

        if (cVar1 == '\0') {

          uVar6 = 0;

        }

        else {

          uVar6 = func_0036B580(1);

          uVar6 = uVar6 & 0xff;

        }

      }

      else {

        uVar6 = 0x12;

      }

      cVar1 = func_0036B720(1);

      if (cVar1 == '\0') {

        uVar12 = 0;

      }

      else {

        uVar12 = func_0036B720(1);

        uVar12 = uVar12 & 0xff;

      }

      if (uVar12 < 0x7f9) {

        cVar1 = func_0036B720(1);

        if (cVar1 == '\0') {

          uVar7 = 0;

        }

        else {

          uVar7 = func_0036B720(1);

          uVar7 = uVar7 & 0xff;

        }

      }

      else {

        uVar7 = 0x7f8;

      }

      iVar16 = ((uVar5 + uVar4) - uVar6) - uVar7;

      if (iVar16 < 1) {

        iVar8 = 0;

      }

      else {

        iVar8 = iVar16;

      }

      if (iVar8 < 3) {

        if (iVar16 < 1) {

          iVar16 = 0;

        }

      }

      else {

        iVar16 = 2;

      }

      iVar8 = func_0036B330();

      cVar1 = *(char *)PS2_PTR(((int)0x464BF0 + iVar8 + -0x7b38));

      iVar9 = func_003625B0();

      iVar10 = func_003AACB0();

      func_0036B9D0();

      iVar8 = 0;

      iVar15 = 0;

      do {

        iVar11 = func_0035F6B0(iVar14,iVar15);

        iVar15 = iVar15 + 1;

        iVar8 = iVar8 + iVar11;

      } while (iVar15 < 5);

      if (iVar8 < 1) {

        iVar15 = 0;

      }

      else {

        iVar15 = iVar8;

      }

      if (iVar15 < 0x27d9) {

        if (iVar8 < 1) {

          iVar8 = 0;

        }

      }

      else {

        iVar8 = 0x27d8;

      }

      iVar8 = iVar8 / 5;

      if (iVar8 < 1) {

        iVar15 = 0;

      }

      else {

        iVar15 = iVar8;

      }

      if (iVar15 < 3) {

        if (iVar8 < 1) {

          iVar8 = 0;

        }

      }

      else {

        iVar8 = 2;

      }

      iVar8 = iVar8 + iVar10 + iVar9 + iVar16 + cVar1;

      if (iVar8 < -2) {

        iVar16 = -3;

      }

      else {

        iVar16 = iVar8;

      }

      if (iVar16 < 0x10) {

        if (iVar8 < -2) {

          iVar16 = -3;

        }

        else {

          iVar16 = iVar8;

        }

      }

      else {

        iVar16 = 0xf;

      }

      if (iVar16 < 1) {

        iVar16 = 1;

      }

      else {

        if (iVar8 < -2) {

          iVar16 = -3;

        }

        else {

          iVar16 = iVar8;

        }

        if (iVar16 < 0x10) {

          if (iVar8 < -2) {

            iVar16 = -3;

          }

          else {

            iVar16 = iVar8;

          }

        }

        else {

          iVar16 = 0xf;

        }

      }

      if (iVar16 < 6) {

        if (iVar8 < -2) {

          iVar16 = -3;

        }

        else {

          iVar16 = iVar8;

        }

        if (iVar16 < 0x10) {

          if (iVar8 < -2) {

            iVar16 = -3;

          }

          else {

            iVar16 = iVar8;

          }

        }

        else {

          iVar16 = 0xf;

        }

        if (iVar16 < 1) {

          iVar8 = 1;

        }

        else {

          if (iVar8 < -2) {

            iVar16 = -3;

          }

          else {

            iVar16 = iVar8;

          }

          if (iVar16 < 0x10) {

            if (iVar8 < -2) {

              iVar8 = -3;

            }

          }

          else {

            iVar8 = 0xf;

          }

        }

      }

      else {

        iVar8 = 6;

      }

      *(int *)((u8 *)PS2_PTR(iVar13) + 0x167c) = iVar8;

      *(int *)((u8 *)PS2_PTR(iVar13) + 0x16e4) = iVar8;

    }

    iVar14 = iVar14 + 1;

  } while (iVar14 < 2);

  return;

}



/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */



/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */



/* 0x003EDF50, 0x21C bytes, matching. Sets up the two sides' lines of the challenge screen (0x003EA000):
 * side 0 from 0x003EA160 (two lines of 1000 with 0x0045D120, three of 500), side 1 from the
 * list 0x003EAB60 of 0x003EA0E0 (seven lines, table 0x0041D900); then both sides' names and the
 * mode 0xF. */
extern u8 g_0045D120[4];                   /* (small data) */
extern u8 g_0041D900[];
void func_003EDF50(void)
{
    int list[28];
    int *c;
    int n;
    int a;
    int b;

    c = func_003EA000();
    a = func_003EA160();
    b = func_003EA0E0();
    n = func_003EAB60(b, list);
    func_0030CF90(0, 0, c[2]);
    func_003EA850(0, 1, a, 1000, TBL_ARG(g_0045D120), 2);
    func_003EA850(0, 2, a, 1000, TBL_ARG(g_0045D120), 2);
    func_003EA820(0, 3, a, 500);
    func_003EA820(0, 4, a, 500);
    func_003EA820(0, 5, a, 500);
    func_0030CF90(1, 0, 0x10);
    func_003EA880(1, 1, list, n, 1000, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 2, list, n, 1000, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 3, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 4, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 5, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 6, list, n, 1000, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 7, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_00362990(0, func_002F8E50(a));
    func_00362990(1, func_002F8E50(b));
    func_003EAA50(0xF);
}

