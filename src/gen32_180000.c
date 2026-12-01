/*

 * gen32_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra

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

#include "sw2e_mem.h"

#include "sw2e_protos.h"

#ifdef SW2E_PC

void sw2e_dbg_log(const char *f, ...);

#endif

u8 * func_00244BE0(int param_1);



/* Ghidra's pseudo-operations, as C. */

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define CONCAT43(a, b) ((u32)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT13(a, b) ((u32)(u8)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT12(a, b) ((u32)(u8)(a) << 16 | (u16)(b))

#define CONCAT44(a, b) ((unsigned long long)(u32)(a) << 32 | (u32)(b))

#define CONCAT11(a, b) ((u16)((u8)(a) << 8 | (u8)(b)))

#define U24(p) (*(u8 *)(p) | *(u8 *)((u8 *)(p) + 1) << 8 | *(u8 *)((u8 *)(p) + 2) << 16)





#define true 1

#define false 0



extern u8 g_003FC870[0x4];

extern u8 g_003FCAF0[0x4];

extern u8 g_004066F0[0x4];

extern u8 g_0040DED0[0x4];

extern u8 g_004106C0[0x400];

extern u8 g_004106E0[0x1A4];

extern u8 g_00410AD0[0x60];

extern u8 g_004110E0[0x4];

extern u8 g_004112D0[0x4];

extern u8 g_004118A0[0x30];

extern u8 g_00411B60[0x4];

extern u8 g_00411FA0[0x4];

extern u8 g_004120A0[0x20];

extern u8 g_004120C0[0xC];

extern u8 g_004126E0[0x54];

extern u8 g_00412738[0x6];

extern u8 g_00412C60[0x4];

extern u8 g_0041C330[0x10];

extern u8 g_0041CCE0[0x64];

extern u8 g_0041CDA0[0x40];

extern u8 g_00424DD0[0x4];

extern u8 g_00424EC0[0x4];

extern u8 g_004251F0[0x1];

extern u8 g_00425E90[0x15];

extern u8 g_00425E92[0x4];

extern u8 g_00425E93[0x4];

extern u8 g_00425EA2[0x4];

extern u8 g_00425EA3[0x4];

extern u8 g_004260E0[0x74];

extern u8 g_0042610D[0x71];

extern u8 g_00428138[0x4];

extern u8 g_004281BD[0x4];

extern u8 g_004281BE[0x13C];

extern u8 g_004282AF[0x41];

extern u8 g_00428348[0x4];

extern u8 g_00429AE4[0x30];

extern u8 g_0042A290[0x4];

extern u8 g_0042DC10[0x400];

extern u8 g_0043C120[0x400];

extern u8 g_0043C124[0x4];

extern u8 g_0043C140[0x4];

extern u8 g_0043C144[0x4];

extern u8 g_0043C158[0x4];

extern u8 g_0043C15C[0x4];

extern u8 g_0043C17C[0x4];

extern u8 g_0043C180[0x4];

extern u8 g_0043C184[0x4];

extern u8 g_0043C1DC[0x4];

extern u8 g_0043C1F8[0x4];

extern u8 g_0043C1FC[0x4];

extern u8 g_0043C210[0x4];

extern u8 g_0043C214[0x4];

extern u8 g_0043C234[0x4];

extern u8 g_0043C238[0x4];

extern u8 g_0043C23C[0x4];

extern u8 g_0043C41C[0x4];

extern u8 g_0043C47C[0x4];

extern u8 g_0043C524[0x4];

extern u8 g_0043C534[0x4];

extern u8 g_0043C5A8[0x4];

extern u8 g_0043C6DC[0x4];

extern u8 g_0043C73C[0x4];

extern u8 g_0043CC90[0x4];

extern u8 g_0043CC94[0x4];

extern u8 g_0043CC98[0x4];

extern u8 g_0043CC9C[0x4];

extern u8 g_0043FE2F[0x3D];

extern u8 g_00440620[0x4];

extern u8 g_00440627[0x4];

extern u8 g_0044062E[0x4];

extern u8 g_00440820[0x4];

extern u8 g_00440827[0x4];

extern u8 g_0044082E[0x4];

extern u8 g_00440960[0x168];

extern u8 g_00440B70[0x28];

extern u8 g_004416B0[0x12];

extern u8 g_004416D0[0x6];

extern u8 g_00442030[0xC];

extern u8 g_004421A4[0x400];

extern u8 g_004421E0[0x4];

extern u8 g_004421F0[0x230];

extern u8 g_00442E8C[0x4];

extern u8 g_0045BC50[0x68];

extern u8 g_0045C478[0x4];

extern u8 g_0045CC7C[0x4];

extern u8 g_0045D2A0[0x2C];

extern u8 g_0045D5EC[0x4];

extern u8 g_0045D89C[0x8];

extern u8 g_0050074C[0xA2];

extern u8 g_00560810[0x4];

extern u8 g_0056CCA4[0x29];

extern u8 g_0056CCBC[0x4];

extern u8 g_0056CCC8[0x4];

extern u8 g_00574DE0[0x10];

extern u8 g_00574E20[0x159];

extern u8 g_00574F3A[0x4];

extern u8 g_00574F78[0x4];

extern u8 g_005ADD80[0x10];

extern u8 g_005B4D80[0x68];

extern u8 g_005B5084[0x4];

extern u8 g_005B5088[0x4];

extern u8 g_005B5094[0x4];

extern u8 g_005B5098[0x4];

extern u8 g_005BA694[0x4];

extern u8 g_005BA6A0[0x4];

extern u8 g_005BA7BC[0x4];

extern u8 g_005BA7E8[0x10];

extern u8 g_005BA7EB[0x4];

extern u8 g_005BA7F4[0x4];

extern u8 g_005BA7F5[0x4];

extern u8 g_005BBF0C[0x8];

extern u8 g_005BD740[0x1];

extern u8 g_005BD745[0x1];

extern u8 g_00669D81[0x1];

extern u8 g_00669DB0[0x1];

extern u8 g_00669DB8[0x20];

extern u8 g_00669DE8[0x4C];

extern u8 g_00669E04[0x4];

extern u8 g_00669E24[0x4];

extern u8 g_00669F60[0x30];

extern u8 g_00669F74[0x4];

extern u8 g_00669F98[0x1C];

extern u8 g_0068F0F0[0x8];

extern u8 g_0068F0F8[0x8];

extern u8 g_00693970[0x10];

extern u8 g_006939E9[0x4];

extern u8 g_006939F0[0x4];

extern u8 g_006A1D58[0x4];

extern u8 g_006A1DAC[0x4];

extern u8 g_006A3AB2[0x4];

extern u8 g_006A3AB4[0x4];

extern u8 g_006A3AB6[0x4];

extern u8 g_006A3AB8[0x4];

extern u8 g_006A3AC8[0x4];

extern u8 g_006A3ACC[0x4];

extern u8 g_006A3AD4[0x4];

extern u8 g_006A3AD9[0x4];

extern u8 g_006A3AE8[0x4];

extern u8 g_006A3AEC[0x4];

extern u8 g_006A95B0[0x10];

extern u8 g_006AA598[0x4];

extern u8 g_006AA5DC[0x4];

extern u8 g_00730DE0[0x4];

extern u8 g_00730E10[0x4];

extern u8 g_00730E14[0x4];

extern u8 g_00732220[0x10];

extern u8 g_007325F8[0x4];

extern u8 g_00732600[0x4];

extern u8 g_0073260C[0x4];

extern u8 g_0073260E[0x4];

extern u8 g_0073260F[0x4];

extern u8 g_0073DA20[0x10];

extern u8 g_0073DA28[0x8];

extern u8 g_0073DB80[0x4];

extern u8 g_0073DB84[0x4];

extern u8 g_0073DB88[0x4];

extern u8 g_0073DB8C[0x4];

extern u8 g_0073DB90[0x4];

extern u8 g_0073DB94[0x4];

extern u8 g_0073DB98[0x4];

extern u8 g_0073DC64[0x40];

extern u8 g_0073DCB8[0x8];

extern u8 g_0073DE10[0x4];

extern u8 g_0073DE14[0x4];

extern u8 g_0073DE18[0x4];

extern u8 g_0073DE1C[0x4];

extern u8 g_0073DE20[0x4];

extern u8 g_0073DE24[0x4];

extern u8 g_0073DE28[0x4];

extern u8 g_0073DEF4[0x40];

extern u8 g_00740530[0x10];

extern u8 g_0076EC60[0x20];

extern u8 g_0076F8C0[0x4];

extern u8 g_007729D0[0x30];

extern u8 g_00772D4C[0x4];

extern u8 g_00772D54[0x4];

extern u8 g_007802A0[0x10];

extern u8 g_00780490[0x4];

extern u8 g_007993C0[0x1C];

extern u8 g_007993C4[0xD];

extern u8 g_00799A44[0x4];

extern u8 g_00799A68[0x4];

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
















int func_001F3360();

int func_001F34F0();

void func_0020EFF0(float, u8 *);

int func_00219B20();

int func_00219BE0();

int func_0022CDA0();

int func_0022CE30();

int func_00245ED0();

float func_00246E70(int, u8 *);

int func_002470E0();

int func_00254470();

void func_00254610(float, int);

int func_00254A60();

int func_00254C60();

int func_00257CD0();

int func_00258310();

int func_002586E0();

int func_0025C3C0();

int func_0025C850();

int func_002649C0();

int func_00266370();

int func_0028CC20();

void func_0028EED0(float *out);

int func_00295070();

int func_0029C2D0();

int func_002A6A00();

int func_002A85F0();

int func_002ABB40();

int func_002B4BA0();

int func_002CFF50();

int func_002CFF90();

int func_002D3490();

int func_002D37C0();

int func_002F00F0();

int func_002F04D0();

int func_002F7D90();

int func_003BCAE0();

int func_003E3770();

int func_001206B0(int param_1, int p1);

int func_001207E0(int param_1, int [16]);

void func_00120928(unsigned long long *param_1, int [16]);

int func_00120A40(int [16]);

int func_00120B78(int param_1, int [16], int param_3);

int func_00120D38(char *param_1, char *param_2, u32 *param_3);











int func_001EF900(u8 *param_1, u8 *param_2);

void func_002281B0(int *param_1, int param_2);

void func_0022A010(u32 *param_1, int *param_2, int param_3);

void func_0022A780(int param_1, int param_2);

int func_0022C370(u8 *param_1, u8 *param_2, float *param_3, int param_4);

int func_00238710(u8 *param_1);

void func_0023E1D0(int param_1, u8 *param_2, int param_3, u16 *param_4);

u8 *func_00244BE0(int param_1);

void func_00244D20(u8 *param_1, u8 *param_2);

void func_0024F6B0(int param_1, int param_2, int param_3);

int func_00255620(u8 *param_1);

int func_00258AC0(u8 *param_1);

int func_00259740(u8 *param_1);

void func_00286230(int param_1, int param_2, int param_3, int param_4, int param_5);

void func_0028D0D0(void);

void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);

void func_00299B90(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13);

void func_0029A540(int p0, int p1, int p2, int p3);

void func_0029A8F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);

void func_0029D430(int p0, int p1, int p2, int p3, int p4, int p5);

void func_002AA8D0(int param_1, int param_2, int *param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);

void func_002AB0E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int *param_8, int param_9, int param_10);

void func_002B6340(int param_1, int param_2, int param_3, int param_4, int param_5, int p5);

void func_002B6A30(int param_1, int param_2, int param_3, int p3, int p4, int p5, int p6, int p7);

int func_002B6F80(int param_1, int param_2);

int func_002B7200(int param_1);

int func_002B7C30(int param_1);

int func_002BF230(int param_1);

int func_002BF3E0(u8 *param_1, int param_2);

void func_002C5C60(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);

void func_002CEF60(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);

void func_002CF670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);

void func_002CFFD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10, int param_11, int param_12);

void func_00320120(void);

void func_0036F9D0(int param_1, int param_2);

void func_0036FAE0(int param_1, int param_2);

int func_0038A010(u8 *param_1, u32 *param_2, int *param_3, u32 *param_4);

void func_0039DB70(void);

int func_003BF8F0(int param_1, int param_2);

void func_003D4500(int param_1, int param_2, int param_3, int param_4, int param_5, int p5, int p6, int p7);

void func_003D5080(int param_1, int param_2, int param_3, int param_4, int param_5);

void func_003D5F60(int param_1, int param_2, int param_3, int param_4, int param_5);

void func_003D6510(void);

void func_003E3520(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);

void func_003EE4E0(void);



/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */



/* MISSING ['0x574e20', '0x574e24', '0x574e28', '0x574e2c', '0x574e70', '0x574e74', '0x574e78', '0x574e7c', '0x574e80', '0x574e84', '0x574e88', '0x574e8c', '0x574e90', '0x574e94', '0x574e98', '0x574e9c'] */



/* 0x0017EAE0, 0x1BCC bytes. */

void func_0017EAE0(u8 *param_1, int *param_2, int param_3, int param_4)

{

    int bVar1;

    int bVar10;

    int bVar2;

    int bVar4;

    int bVar7;

    int bVar8;

    int bVar9;

    float fVar17;

    float fVar19;

    float fVar24;

    float fVar25;

    float fVar26;

    int iStack_50;

    int iVar14;

    int iVar15;

    int iVar16;

    int iVar18;

    u32 in_zero_hi;

    u32 in_zero_lo;

    long long lVar20;

    unsigned long long * puVar11;

    u32 * puVar21;

    u32 * puVar22;

    u32 uStack_10;

    u32 uStack_14;

    float uStack_20[2];

    u32 uStack_60;

    u32 uStack_70;

    u32 uStack_8;

    u32 uStack_8c;

    u32 uStack_90;

    u32 uStack_c;

    u32 uVar12;

    unsigned long long uVar13;

    u32 uVar23;

    u32 uVar3;

    u32 uVar5;

    u32 uVar6;



  

  if (param_3 == 0) {

    uStack_70 = 1;

  }

  else {

    uStack_70 = 2;

  }

  uVar23 = *(u32 *)(param_1 + 0x80);

  if ((uVar23 & 0x30) == 0) {

    if ((uVar23 & 0x180) == 0) {

      if ((uVar23 & 0x8000) == 0) {

        if ((uVar23 & 0x2104000) == 0) {

          bVar1 = *(u8 *)(param_1 + 0x79);

          if (((uVar23 & 4) == 0) && ((uVar23 & 0x200) != 0)) {

            if ((uVar23 & 0x20000) == 0) {

              *(unsigned long long *)uStack_20 = *(unsigned long long *)(param_1 + 0x28);

            }

            else {

              func_00191200((float *)(&uStack_20),(void *)PS2_PTR(*(int *)PS2_PTR((*(int *)(param_1 + 0x14) * 0xc0 + 0x6a3a44)) + 0x90));

            }

            lVar20 = 0;

            if (uStack_70 != 0) {

              iVar14 = PS2_ADDR(g_0073DA20);

              do {

                iVar15 = *(int *)PS2_PTR((iVar14 + g_70000150 * 4 + 8)) + *param_2 * 0x50;

#ifdef SW2E_PC

                {

                    /* (debugging) the mini-map packet holds 0xC220 bytes: an icon past it is

                     * not written (logged once) */

                    static int said;

                    int base = *(int *)PS2_PTR((iVar14 + g_70000150 * 4 + 8));



                    if (base == 0 || *param_2 < 0 || 0xA948 + *param_2 * 0x50 > 0xC220) {

                        if (!said++)

                            sw2e_dbg_log("[minimap] icon %d of unit %d past the packet at 0x%08X (view %d)",

                                         *param_2, (int)((param_1 - (u8 *)PS2_PTR(0x693970)) / 0x88), base,

                                         (int)lVar20);

                        lVar20 = (long long)((int)lVar20 + 1);

                        iVar14 = iVar14 + 0x290;

                        continue;

                    }

                }

#endif

                if (((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (lVar20 != 1)) &&

                   (((*(u8 *)PS2_PTR((iVar14 + 0x283)) & 1) == 0 ||

                    (fVar19 = uStack_20[1] - *(float *)PS2_PTR((iVar14 + 0x264)),

                    fVar17 = uStack_20[0] - *(float *)PS2_PTR((iVar14 + 0x260)),

                    fVar24 = 50.0f / *(float *)PS2_PTR((iVar14 + 0x244)),

                    fVar17 * fVar17 + fVar19 * fVar19 < fVar24 * fVar24)))) {

                  fVar19 = uStack_20[0] * *(float *)PS2_PTR((iVar14 + 0x244)) +

                           *(float *)PS2_PTR((iVar14 + 0x250)) + 0.0f;

                  fVar17 = (*(float *)PS2_PTR((iVar14 + 0x254)) + 0.0f) -

                           uStack_20[1] * *(float *)PS2_PTR((iVar14 + 0x244));

                  iVar16 = func_001020C0();

                  if ((u32)bVar1 == (iVar16 / 0x4b) % 3) {

                    iVar16 = func_001020C0();

                    fVar25 = (float)(iVar16 % 0x4b) / 75.0f;

                    fVar24 = (1.0f - fVar25 * fVar25 * fVar25) * 128.0f;

                    if (2.1474836e+09f <= fVar24) {

                      fVar24 = fVar24 - 2.1474836e+09f;

                    }

                    fVar25 = fVar25 * fVar25 * 12.0f;

                    *(unsigned long long *)PS2_PTR((iVar15 + 0xa920)) =

                         ((long long)(int)fVar24 & 0xffU) << 0x18 | 0x3f80000000808080;

                    *(unsigned long long *)PS2_PTR((iVar15 + 0xa930)) =

                         (long long)((int)(fVar19 - fVar25) * 0x10 + 0x7000) |

                         (long long)((int)((fVar17 - fVar25) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                         0xfffb00000000;

                    *(unsigned long long *)PS2_PTR((iVar15 + 0xa940)) =

                         (long long)((int)(fVar19 + fVar25) * 0x10 + 0x7000) |

                         (long long)((int)((fVar17 + fVar25) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                         0xfffb00000000;

                  }

                  else {

                    *(unsigned long long *)PS2_PTR((iVar15 + 0xa930)) = 0;

                    *(unsigned long long *)PS2_PTR((iVar15 + 0xa940)) = 0;

                  }

                }

                lVar20 = (long long)((int)lVar20 + 1);

                iVar14 = iVar14 + 0x290;

              } while (lVar20 < (long long)(unsigned long long)uStack_70);

            }

            *param_2 = *param_2 + 1;

          }

          bVar10 = (*(u8 *)(g_00429AE4 + 0x2F));

          bVar9 = (*(u8 *)(g_00429AE4 + 0x2E));

          bVar8 = (*(u8 *)(g_00429AE4 + 0x2D));

          bVar7 = (*(u8 *)(g_00429AE4 + 0x2C));

          uVar3 = *(u32 *)(param_1 + 0x80);

          if ((uVar23 & 4) == 0) {

            uStack_90 = uVar3 & 0x800;

            uStack_8c = 0;

          }

          else {

            uStack_90 = in_zero_lo;

            uStack_8c = in_zero_hi;

          }

          bVar4 = *(char *)(param_1 + 0x7a) == '\x02';

          if ((uVar3 & 0x20000) == 0) {

            puVar11 = (unsigned long long *)(param_1 + 0x28);

          }

          else {

            puVar11 = (unsigned long long *)(param_1 + 0x30);

          }

          *(unsigned long long *)uStack_20 = *puVar11;

          if ((uVar3 & 0x20000) != 0) {

            iVar14 = *(int *)(param_1 + 0x14) * 0xc0;

            iStack_50 = iVar14 + 0x6a3a30;

            uStack_60 = *(u32 *)PS2_PTR((iVar14 + 0x6a3ae8)) & 0x80;

          }

          lVar20 = 0;

          if (uStack_70 != 0) {

            iVar14 = (u32)bVar1 * 4;

            iVar15 = PS2_ADDR(g_0073DA20);

            puVar22 = (u32 *)((g_00429AE4 + 0xC) + iVar14);

            puVar21 = (u32 *)((g_00429AE4 + 0x0) + iVar14);

            do {

              bVar2 = *(u8 *)PS2_PTR((iVar15 + 0x283));

              if ((bVar2 & 1) == 0) {

                if ((((uVar3 & 0x4000000) == 0) &&

                    (((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0 || (lVar20 != 1)) &&

                     (-1 < (long long)((unsigned long long)*(u8 *)PS2_PTR((iVar15 + 0x283)) << 0x3a))))) &&

                   ((iVar14 = *(int *)PS2_PTR((iVar15 + g_70000150 * 4 + 8)) +

                              *(int *)PS2_PTR((iVar15 + 0x268)) * 0x50, (bVar2 & 1) == 0 ||

                    (fVar19 = uStack_20[1] - *(float *)PS2_PTR((iVar15 + 0x264)),

                    fVar17 = uStack_20[0] - *(float *)PS2_PTR((iVar15 + 0x260)),

                    fVar24 = 50.0f / *(float *)PS2_PTR((iVar15 + 0x244)),

                    fVar17 * fVar17 + fVar19 * fVar19 < fVar24 * fVar24)))) {

                  fVar19 = uStack_20[0] * *(float *)PS2_PTR((iVar15 + 0x244)) +

                           *(float *)PS2_PTR((iVar15 + 0x250)) + 0.0f;

                  fVar17 = (*(float *)PS2_PTR((iVar15 + 0x254)) + 0.0f) -

                           uStack_20[1] * *(float *)PS2_PTR((iVar15 + 0x244));

                  if (bVar1 == 0) {

                    iVar16 = 6;

                  }

                  else {

                    iVar16 = 5;

                  }

                  if (CONCAT44(uStack_8c,uStack_90) == 0) {

                    uVar13 = (long long)(0xfffe - iVar16) << 0x20;

                    uStack_14 = *puVar21;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2320)) =

                         uVar13 | (long long)((int)(fVar19 - 3.2f) * 0x10 + 0x7000) |

                                  (long long)((int)((fVar17 - 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2330)) =

                         uVar13 | (long long)((int)(fVar19 + 3.2f) * 0x10 + 0x7000) |

                                  (long long)((int)((fVar17 + 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                  }

                  else {

                    uStack_14 = *puVar22;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2320)) =

                         (long long)((int)(fVar19 - 5.0f) * 0x10 + 0x7000) |

                         (long long)((int)((fVar17 - 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                         0xfffa00000000;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2330)) =

                         (long long)((int)(fVar19 + 5.0f) * 0x10 + 0x7000) |

                         (long long)((int)((fVar17 + 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                         0xfffa00000000;

                  }

                  if (bVar4) {

                    iVar16 = func_001020C0();

                    uVar23 = uStack_14;

                    fVar17 = (float)(u32)((*(int *)PS2_PTR((iVar15 + 0x268)) + iVar16) % 0x96) / 150.0f;

                    if (0.5f < fVar17) {

                      fVar17 = 1.0f - fVar17;

                    }

                    uVar12 = uStack_14 & 0xff;

                    fVar19 = 0.5f - fVar17;

                    fVar17 = fVar17 + 0.5f;

                    uVar5 = uStack_14 >> 8;

                    uVar6 = uStack_14 >> 0x10;

                    uStack_14 = CONCAT13((char)(int)((float)(uVar23 >> 0x18) * fVar17 +

                                                    (float)bVar10 * fVar19),

                                         CONCAT12((char)(int)((float)(uVar6 & 0xff) * fVar17 +

                                                             (float)bVar9 * fVar19),

                                                  CONCAT11((char)(int)((float)(uVar5 & 0xff) *

                                                                       fVar17 + (float)bVar8 *

                                                                                fVar19),

                                                           (char)(int)((float)uVar12 * fVar17 +

                                                                      (float)bVar7 * fVar19))));

                  }

                  *(unsigned long long *)PS2_PTR((iVar14 + 0x2310)) = (unsigned long long)uStack_14 | 0x3f80000000000000;

                  *(int *)PS2_PTR((iVar15 + 0x268)) = *(int *)PS2_PTR((iVar15 + 0x268)) + 1;

                }

              }

              else if ((uVar3 & 0x20000) == 0) {

                if (((param_4 != 0) && ((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0 || (lVar20 != 1)))) &&

                   ((-1 < (long long)((unsigned long long)*(u8 *)PS2_PTR((iVar15 + 0x283)) << 0x3a) &&

                    ((iVar14 = *(int *)PS2_PTR((iVar15 + g_70000150 * 4 + 8)) +

                               *(int *)PS2_PTR((iVar15 + 0x268)) * 0x50, (bVar2 & 1) == 0 ||

                     (fVar19 = uStack_20[1] - *(float *)PS2_PTR((iVar15 + 0x264)),

                     fVar17 = uStack_20[0] - *(float *)PS2_PTR((iVar15 + 0x260)),

                     fVar24 = 50.0f / *(float *)PS2_PTR((iVar15 + 0x244)),

                     fVar17 * fVar17 + fVar19 * fVar19 < fVar24 * fVar24)))))) {

                  fVar19 = uStack_20[0] * *(float *)PS2_PTR((iVar15 + 0x244)) +

                           *(float *)PS2_PTR((iVar15 + 0x250)) + 0.0f;

                  fVar17 = (*(float *)PS2_PTR((iVar15 + 0x254)) + 0.0f) -

                           uStack_20[1] * *(float *)PS2_PTR((iVar15 + 0x244));

                  if (bVar1 == 0) {

                    iVar16 = 6;

                  }

                  else {

                    iVar16 = 5;

                  }

                  if (CONCAT44(uStack_8c,uStack_90) == 0) {

                    uVar13 = (long long)(0xfffe - iVar16) << 0x20;

                    uStack_10 = *puVar21;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2320)) =

                         uVar13 | (long long)((int)(fVar19 - 3.2f) * 0x10 + 0x7000) |

                                  (long long)((int)((fVar17 - 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2330)) =

                         uVar13 | (long long)((int)(fVar19 + 3.2f) * 0x10 + 0x7000) |

                                  (long long)((int)((fVar17 + 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                  }

                  else {

                    uStack_10 = *puVar22;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2320)) =

                         (long long)((int)(fVar19 - 5.0f) * 0x10 + 0x7000) |

                         (long long)((int)((fVar17 - 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                         0xfffa00000000;

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2330)) =

                         (long long)((int)(fVar19 + 5.0f) * 0x10 + 0x7000) |

                         (long long)((int)((fVar17 + 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                         0xfffa00000000;

                  }

                  if (bVar4) {

                    iVar16 = func_001020C0();

                    uVar23 = uStack_10;

                    fVar17 = (float)(u32)((*(int *)PS2_PTR((iVar15 + 0x268)) + iVar16) % 0x96) / 150.0f;

                    if (0.5f < fVar17) {

                      fVar17 = 1.0f - fVar17;

                    }

                    uVar12 = uStack_10 & 0xff;

                    fVar19 = 0.5f - fVar17;

                    fVar17 = fVar17 + 0.5f;

                    uVar5 = uStack_10 >> 8;

                    uVar6 = uStack_10 >> 0x10;

                    uStack_10 = CONCAT13((char)(int)((float)(uVar23 >> 0x18) * fVar17 +

                                                    (float)bVar10 * fVar19),

                                         CONCAT12((char)(int)((float)(uVar6 & 0xff) * fVar17 +

                                                             (float)bVar9 * fVar19),

                                                  CONCAT11((char)(int)((float)(uVar5 & 0xff) *

                                                                       fVar17 + (float)bVar8 *

                                                                                fVar19),

                                                           (char)(int)((float)uVar12 * fVar17 +

                                                                      (float)bVar7 * fVar19))));

                  }

                  *(unsigned long long *)PS2_PTR((iVar14 + 0x2310)) = (unsigned long long)uStack_10 | 0x3f80000000000000;

                  *(int *)PS2_PTR((iVar15 + 0x268)) = *(int *)PS2_PTR((iVar15 + 0x268)) + 1;

                }

              }

              else {

                iVar14 = iStack_50;

                if (uStack_60 != 0) {

                  func_00191200((float *)(&uStack_20),(void *)PS2_PTR(*(int *)PS2_PTR((iStack_50 + 0x14)) + 0x90));

                  if ((((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (lVar20 != 1)) &&

                      (-1 < (long long)((unsigned long long)*(u8 *)PS2_PTR((iVar15 + 0x283)) << 0x3a))) &&

                     ((iVar14 = *(int *)PS2_PTR((iVar15 + g_70000150 * 4 + 8)) +

                                *(int *)PS2_PTR((iVar15 + 0x268)) * 0x50,

                      (*(u8 *)PS2_PTR((iVar15 + 0x283)) & 1) == 0 ||

                      (fVar19 = uStack_20[1] - *(float *)PS2_PTR((iVar15 + 0x264)),

                      fVar17 = uStack_20[0] - *(float *)PS2_PTR((iVar15 + 0x260)),

                      fVar24 = 50.0f / *(float *)PS2_PTR((iVar15 + 0x244)),

                      fVar17 * fVar17 + fVar19 * fVar19 < fVar24 * fVar24)))) {

                    fVar19 = uStack_20[0] * *(float *)PS2_PTR((iVar15 + 0x244)) +

                             *(float *)PS2_PTR((iVar15 + 0x250)) + 0.0f;

                    fVar17 = (*(float *)PS2_PTR((iVar15 + 0x254)) + 0.0f) -

                             uStack_20[1] * *(float *)PS2_PTR((iVar15 + 0x244));

                    if (bVar1 == 0) {

                      iVar16 = 6;

                    }

                    else {

                      iVar16 = 5;

                    }

                    if (CONCAT44(uStack_8c,uStack_90) == 0) {

                      uVar13 = (long long)(0xfffe - iVar16) << 0x20;

                      uStack_8 = *puVar21;

                      *(unsigned long long *)PS2_PTR((iVar14 + 0x2320)) =

                           uVar13 | (long long)((int)(fVar19 - 3.2f) * 0x10 + 0x7000) |

                                    (long long)((int)((fVar17 - 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                      *(unsigned long long *)PS2_PTR((iVar14 + 0x2330)) =

                           uVar13 | (long long)((int)(fVar19 + 3.2f) * 0x10 + 0x7000) |

                                    (long long)((int)((fVar17 + 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                    }

                    else {

                      uStack_8 = *puVar22;

                      *(unsigned long long *)PS2_PTR((iVar14 + 0x2320)) =

                           (long long)((int)(fVar19 - 5.0f) * 0x10 + 0x7000) |

                           (long long)((int)((fVar17 - 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                           0xfffa00000000;

                      *(unsigned long long *)PS2_PTR((iVar14 + 0x2330)) =

                           (long long)((int)(fVar19 + 5.0f) * 0x10 + 0x7000) |

                           (long long)((int)((fVar17 + 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 |

                           0xfffa00000000;

                    }

                    *(unsigned long long *)PS2_PTR((iVar14 + 0x2310)) = (unsigned long long)uStack_8 | 0x3f80000000000000;

                    *(int *)PS2_PTR((iVar15 + 0x268)) = *(int *)PS2_PTR((iVar15 + 0x268)) + 1;

                  }

                  iVar14 = *(int *)PS2_PTR((iStack_50 + 4));

                }

                if (iVar14 != 0) {

                  for (; iVar14 != 0; iVar14 = *(int *)PS2_PTR((iVar14 + 4))) {

                    func_00191200(uStack_20, PS2_PTR(*(int *)PS2_PTR((iVar14 + 0x14)) + 0x90));

                    if (((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (lVar20 != 1)) &&

                       ((-1 < (long long)((unsigned long long)*(u8 *)PS2_PTR((iVar15 + 0x283)) << 0x3a) &&

                        ((iVar16 = *(int *)PS2_PTR((iVar15 + g_70000150 * 4 + 8)) +

                                   *(int *)PS2_PTR((iVar15 + 0x268)) * 0x50,

                         (*(u8 *)PS2_PTR((iVar15 + 0x283)) & 1) == 0 ||

                         (fVar19 = uStack_20[1] - *(float *)PS2_PTR((iVar15 + 0x264)),

                         fVar17 = uStack_20[0] - *(float *)PS2_PTR((iVar15 + 0x260)),

                         fVar24 = 50.0f / *(float *)PS2_PTR((iVar15 + 0x244)),

                         fVar17 * fVar17 + fVar19 * fVar19 < fVar24 * fVar24)))))) {

                      fVar19 = uStack_20[0] * *(float *)PS2_PTR((iVar15 + 0x244)) +

                               *(float *)PS2_PTR((iVar15 + 0x250)) + 0.0f;

                      fVar17 = (*(float *)PS2_PTR((iVar15 + 0x254)) + 0.0f) -

                               uStack_20[1] * *(float *)PS2_PTR((iVar15 + 0x244));

                      if (bVar1 == 0) {

                        iVar18 = 6;

                      }

                      else {

                        iVar18 = 5;

                      }

                      uVar13 = (long long)(0xfffe - iVar18) << 0x20;

                      uStack_c = *puVar21;

                      *(unsigned long long *)((u8 *)PS2_PTR(iVar16) + 0x2320) =

                           uVar13 | (long long)((int)(fVar19 - 3.2f) * 0x10 + 0x7000) |

                                    (long long)((int)((fVar17 - 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                      *(unsigned long long *)((u8 *)PS2_PTR(iVar16) + 0x2330) =

                           uVar13 | (long long)((int)(fVar19 + 3.2f) * 0x10 + 0x7000) |

                                    (long long)((int)((fVar17 + 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10;

                      *(unsigned long long *)((u8 *)PS2_PTR(iVar16) + 0x2310) = (unsigned long long)uStack_c | 0x3f80000000000000;

                      *(int *)PS2_PTR((iVar15 + 0x268)) = *(int *)PS2_PTR((iVar15 + 0x268)) + 1;

                    }

                  }

                }

              }

              lVar20 = (long long)((int)lVar20 + 1);

              iVar15 = iVar15 + 0x290;

            } while (lVar20 < (long long)(unsigned long long)uStack_70);

          }

        }

      }

      else {

        bVar1 = *(u8 *)(param_1 + 0x79);

        if (*(u32 *)(param_1 + 0x14) < 0x8f) {

          iVar14 = *(int *)PS2_PTR((*(u32 *)(param_1 + 0x14) * 0xc0 + 0x6a3a44));

          fVar17 = *(float *)PS2_PTR((iVar14 + 0x90));

          fVar19 = *(float *)PS2_PTR((iVar14 + 0x98));

          lVar20 = 0;

          if (uStack_70 != 0) {

            iVar14 = PS2_ADDR(g_0073DA20);

            do {

              if ((((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (lVar20 != 1)) &&

                  (-1 < (long long)((unsigned long long)*(u8 *)PS2_PTR((iVar14 + 0x283)) << 0x3a))) &&

                 ((iVar15 = *(int *)PS2_PTR((iVar14 + g_70000150 * 4 + 8)) +

                            *(int *)PS2_PTR((iVar14 + 0x268)) * 0x50, (*(u8 *)PS2_PTR((iVar14 + 0x283)) & 1) == 0 ||

                  (fVar24 = 50.0f / *(float *)PS2_PTR((iVar14 + 0x244)),

                  fVar25 = fVar19 - *(float *)PS2_PTR((iVar14 + 0x264)),

                  fVar26 = fVar17 - *(float *)PS2_PTR((iVar14 + 0x260)),

                  fVar26 * fVar26 + fVar25 * fVar25 < fVar24 * fVar24)))) {

                fVar25 = fVar17 * *(float *)PS2_PTR((iVar14 + 0x244)) + *(float *)PS2_PTR((iVar14 + 0x250)) + 0.0f;

                uVar23 = *(u32 *)((g_00429AE4 + 0xC) + (u32)bVar1 * 4);

                fVar24 = (*(float *)PS2_PTR((iVar14 + 0x254)) + 0.0f) - fVar19 * *(float *)PS2_PTR((iVar14 + 0x244));

                *(unsigned long long *)PS2_PTR((iVar15 + 0x2320)) =

                     (long long)((int)(fVar25 - 5.0f) * 0x10 + 0x7000) |

                     (long long)((int)((fVar24 - 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffa00000000

                ;

                *(unsigned long long *)PS2_PTR((iVar15 + 0x2330)) =

                     (long long)((int)(fVar25 + 5.0f) * 0x10 + 0x7000) |

                     (long long)((int)((fVar24 + 5.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffa00000000

                ;

                *(unsigned long long *)PS2_PTR((iVar15 + 0x2310)) = (unsigned long long)uVar23 | 0x3f80000000000000;

                *(int *)PS2_PTR((iVar14 + 0x268)) = *(int *)PS2_PTR((iVar14 + 0x268)) + 1;

              }

              lVar20 = (long long)((int)lVar20 + 1);

              iVar14 = iVar14 + 0x290;

            } while (lVar20 < (long long)(unsigned long long)uStack_70);

          }

        }

      }

    }

    else if ((uVar23 & 0x2000000) == 0) {

      uVar23 = (u32)((uVar23 & 0x80) == 0);

      iVar14 = (uVar23 + 2) * 0x630;

      fVar17 = *(float *)PS2_PTR((iVar14 + 0x574e70));

      fVar19 = *(float *)PS2_PTR((iVar14 + 0x574e78));

      iVar14 = uVar23 * 0x290;

      if ((*(u8 *)PS2_PTR((iVar14 + 0x73dca3)) & 1) == 0) {

        iVar15 = *(int *)PS2_PTR((g_70000150 * 4 + iVar14 + 0x73da20 + 8));

        if (((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (uVar23 != 1)) &&

           ((-1 < (long long)((unsigned long long)*(u8 *)PS2_PTR((iVar14 + 0x73dca3)) << 0x3a) &&

            (((*(u8 *)PS2_PTR((iVar14 + 0x73dca3)) & 1) == 0 ||

             (fVar25 = fVar19 - *(float *)PS2_PTR((iVar14 + 0x73dc84)),

             fVar24 = fVar17 - *(float *)PS2_PTR((iVar14 + 0x73dc80)),

             fVar26 = 50.0f / *(float *)PS2_PTR((iVar14 + 0x73dc64)),

             fVar24 * fVar24 + fVar25 * fVar25 < fVar26 * fVar26)))))) {

          fVar24 = fVar17 * *(float *)PS2_PTR((iVar14 + 0x73dc64)) + *(float *)PS2_PTR((iVar14 + 0x73dc70)) + 0.0f;

          fVar17 = (*(float *)PS2_PTR((iVar14 + 0x73dc74)) + 0.0f) - fVar19 * *(float *)PS2_PTR((iVar14 + 0x73dc64));

          *(unsigned long long *)PS2_PTR((iVar15 + 0xab60)) =

               (long long)((int)(fVar24 - 3.2f) * 0x10 + 0x7000) |

               (long long)((int)((fVar17 - 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

          *(unsigned long long *)PS2_PTR((iVar15 + 0xab70)) =

               (long long)((int)(fVar24 + 3.2f) * 0x10 + 0x7000) |

               (long long)((int)((fVar17 + 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

        }

      }

      else {

        func_00191200(uStack_20, PS2_PTR(*(int *)PS2_PTR((iStack_50 + 0x14)) + 0x90));

        iVar15 = *(int *)PS2_PTR((g_70000150 * 4 + iVar14 + 0x73da20 + 8));

        if ((((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (uVar23 != 1)) &&

            (bVar1 = *(u8 *)PS2_PTR((iVar14 + 0x73dca3)), -1 < (long long)((unsigned long long)bVar1 << 0x3a))) &&

           (((bVar1 & 1) == 0 ||

            (fVar19 = uStack_20[1] - *(float *)PS2_PTR((iVar14 + 0x73dc84)),

            fVar17 = uStack_20[0] - *(float *)PS2_PTR((iVar14 + 0x73dc80)),

            fVar24 = 50.0f / *(float *)PS2_PTR((iVar14 + 0x73dc64)),

            fVar17 * fVar17 + fVar19 * fVar19 < fVar24 * fVar24)))) {

          fVar19 = uStack_20[0] * *(float *)PS2_PTR((iVar14 + 0x73dc64)) +

                   *(float *)PS2_PTR((iVar14 + 0x73dc70)) + 0.0f;

          fVar17 = (*(float *)PS2_PTR((iVar14 + 0x73dc74)) + 0.0f) -

                   uStack_20[1] * *(float *)PS2_PTR((iVar14 + 0x73dc64));

          *(unsigned long long *)PS2_PTR((iVar15 + 0xab60)) =

               (long long)((int)(fVar19 - 3.2f) * 0x10 + 0x7000) |

               (long long)((int)((fVar17 - 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

          *(unsigned long long *)PS2_PTR((iVar15 + 0xab70)) =

               (long long)((int)(fVar19 + 3.2f) * 0x10 + 0x7000) |

               (long long)((int)((fVar17 + 3.2f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

        }

      }

    }

  }

  return;

}



/* 0x001823A0, 0x448 bytes. */

void func_001823A0(u8 *param_1)

{

    int zb_8[4];

    float fVar4;

    float fVar5;

    int iVar1;

    int * piVar3;

    u32 uVar2;



  

  uVar2 = *(u32 *)(param_1 + 0xb8);

  if (((uVar2 & 0x60000) == 0) || (*(int *)(param_1 + 0xc) != 0)) {

    if ((uVar2 & 0xc) != 0) {

      uVar2 = (u32)((uVar2 & 4) == 0);

      if ((*(u32 *)PS2_PTR((*(int *)(param_1 + 0x10) + 0x80)) & 0x4000000) == 0) {

        *(u32 *)PS2_PTR(((int)0x464BF0 + uVar2 * 4 + -0x7908)) = 0;

      }

      else {

        piVar3 = (int *)PS2_PTR(((int)0x464BF0 + uVar2 * 4 + -0x7908));

        if (((*piVar3 == 0) && (*piVar3 = 1, (*(u8 *)PS2_PTR((uVar2 * 0x290 + 0x73dca3)) & 1) == 0)) &&

           (((unsigned long long)(*(u8 *)(g_00669DB0 + 0x0)) & 0xf) >> 1 == 0)) {

          func_00210ED0(1, 1);

        }

      }

    }

  }

  else {

    func_00191200(((void *)((u8 *)zb_8 + 0)),(void *)PS2_PTR(*(int *)(param_1 + 0x14) + 0x40));

    if ((*(u32 *)(param_1 + 0xb8) & 0x20000) == 0) {

      if ((((*(u32 *)(param_1 + 0xb8) & 0x40000) != 0) &&

          (iVar1 = *(int *)PS2_PTR((g_70000150 * 4 + 0x73dcb8)), ((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0)) &&

         ((-1 < (long long)((unsigned long long)(*(u8 *)(g_0073DEF4 + 0x3F)) << 0x3a) &&

          ((((*(u8 *)(g_0073DEF4 + 0x3F)) & 1) == 0 ||

           (((*(float *)((u8 *)zb_8 + 0)) - (*(float *)(g_0073DEF4 + 0x1C))) * ((*(float *)((u8 *)zb_8 + 0)) - (*(float *)(g_0073DEF4 + 0x1C))) +

            ((*(float *)((u8 *)zb_8 + 4)) - (*(float *)(g_0073DEF4 + 0x20))) * ((*(float *)((u8 *)zb_8 + 4)) - (*(float *)(g_0073DEF4 + 0x20))) <

            (50.0f / (*(float *)(g_0073DEF4 + 0x0))) * (50.0f / (*(float *)(g_0073DEF4 + 0x0))))))))) {

        fVar5 = (*(float *)((u8 *)zb_8 + 0)) * (*(float *)(g_0073DEF4 + 0x0)) + (*(float *)(g_0073DEF4 + 0xC)) + 0.0f;

        fVar4 = ((*(float *)(g_0073DEF4 + 0x10)) + 0.0f) - (*(float *)((u8 *)zb_8 + 4)) * (*(float *)(g_0073DEF4 + 0x0));

        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0xab10) =

             (long long)((int)(fVar5 - 6.0f) * 0x10 + 0x7000) |

             (long long)((int)((fVar4 - 6.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0xab20) =

             (long long)((int)(fVar5 + 6.0f) * 0x10 + 0x7000) |

             (long long)((int)((fVar4 + 6.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

      }

    }

    else {

      iVar1 = *(int *)PS2_PTR((g_70000150 * 4 + 0x73da28));

      if ((-1 < (long long)((unsigned long long)(*(u8 *)(g_0073DC64 + 0x3F)) << 0x3a)) &&

         ((((*(u8 *)(g_0073DC64 + 0x3F)) & 1) == 0 ||

          (((*(float *)((u8 *)zb_8 + 0)) - (*(float *)(g_0073DC64 + 0x1C))) * ((*(float *)((u8 *)zb_8 + 0)) - (*(float *)(g_0073DC64 + 0x1C))) +

           ((*(float *)((u8 *)zb_8 + 4)) - (*(float *)(g_0073DC64 + 0x20))) * ((*(float *)((u8 *)zb_8 + 4)) - (*(float *)(g_0073DC64 + 0x20))) <

           (50.0f / (*(float *)(g_0073DC64 + 0x0))) * (50.0f / (*(float *)(g_0073DC64 + 0x0))))))) {

        fVar5 = (*(float *)((u8 *)zb_8 + 0)) * (*(float *)(g_0073DC64 + 0x0)) + (*(float *)(g_0073DC64 + 0xC)) + 0.0f;

        fVar4 = ((*(float *)(g_0073DC64 + 0x10)) + 0.0f) - (*(float *)((u8 *)zb_8 + 4)) * (*(float *)(g_0073DC64 + 0x0));

        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0xab10) =

             (long long)((int)(fVar5 - 6.0f) * 0x10 + 0x7000) |

             (long long)((int)((fVar4 - 6.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

        *(unsigned long long *)((u8 *)PS2_PTR(iVar1) + 0xab20) =

             (long long)((int)(fVar5 + 6.0f) * 0x10 + 0x7000) |

             (long long)((int)((fVar4 + 6.0f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000;

      }

    }

  }

  return;

}

/* MISSING ['0x73dc64', '0x73dc70', '0x73dc74', '0x73dc80', '0x73dc84', '0x73def4', '0x73df00', '0x73df04', '0x73df10', '0x73df14'] */



/* 0x002054C0, 0xBBC bytes. */

int func_002054C0(int param_1, u8 *param_2, u8 *param_3, int param_4, int param_5, int param_6, int param_7, int param_8)

{

    int bVar1;

    int bVar6;

    unsigned long long extraout_t3;

    float fVar15;

    float fVar16;

    u8 * iVar14;

    u8 * iVar4;

    int iVar8;

    int iVar9;

    long long lVar10;

    long long lVar13;

    int sVar2;

    int sVar3;

    unsigned long long uVar11;

    unsigned long long uVar12;

    u32 uVar5;

    int uVar7;



  

  if (((*(u32 *)(g_00669F60 + 0x0)) & 0x14280000) == 0) {

    iVar9 = PS2_ADDR(param_2);

    if ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0xbc) & 0x4000000) == 0) {

      if ((g_0045D2A8 == 0) || ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0xb8) & 0x80000) == 0)) {

        if (param_4 == 5) {

          lVar10 = func_00205480(param_2);

          if (lVar10 != 0) {

            return 0;

          }

          fVar15 = (float)*(u8 *)(param_3 + 4) * (*(float *)(g_00669F60 + 0x2C));

          fVar15 = (float)((int)fVar15 * (u32)(1.0f < fVar15) | (u32)(1.0f >= fVar15) * 0x3f800000);

        }

        else {

          if (param_1 == 0) {

            return 0;

          }

          iVar14 = (u8 *)PS2_PTR((int)param_1);

          if (((*(u32 *)(iVar14 + 0xb8) & 0xc) == 0) &&

             (lVar10 = func_00205480(param_2), param_8 = extraout_t3, lVar10 != 0)) {

            return 0;

          }

          lVar10 = func_00205360(param_5,param_6,param_7,(unsigned char *)PS2_PTR(param_1),param_2,(int *)PS2_PTR(param_8));

          if (lVar10 == 0) {

            if (param_4 == 4) {

              fVar15 = (((float)(int)*(short *)(iVar14 + 0x8c) * *(float *)(iVar14 + 0x9c) + 200.0f)

                       * 5.0f) / ((float)(int)*(short *)((u8 *)PS2_PTR(iVar9) + 0x8c) * *(float *)((u8 *)PS2_PTR(iVar9) + 0x9c));

            }

            else if (param_4 == 3) {

              if (*(int *)(iVar14 + 0xc) == 0) {

                fVar16 = (float)func_003AFE50((unsigned char *)PS2_PTR(param_1));

                fVar15 = (float)func_003AFF70(param_2);

                fVar15 = ((fVar16 + 5.0f) * 250.0f) / fVar15;

              }

              else {

                fVar15 = (float)func_003AFE50((unsigned char *)PS2_PTR(*(int *)((u8 *)((u8 *)PS2_PTR(param_1)) + 0xc)));

                fVar16 = (float)func_003AFF70(param_2);

                fVar15 = (((fVar15 + 5.0f) * 250.0f) / fVar16) *

                         (((float)*(u8 *)(iVar14 + 0xa6) * 0.5f + 1.0f) *

                          (float)(int)*(short *)(iVar14 + 0x8e) + 200.0f) * 0.0025f;

              }

            }

            else if (((param_4 == 1) || (param_4 == 2)) || (param_4 == 0)) {

              fVar16 = (float)func_003AFE50((unsigned char *)PS2_PTR(param_1));

              bVar1 = *(u8 *)(param_3 + 4);

              fVar15 = (float)func_003AFF70(param_2);

              fVar15 = ((float)bVar1 * fVar16) / fVar15;

              if (*(int *)(iVar14 + 0xc) != 0) {

                fVar15 = fVar15 * (float)(*(short *)(iVar14 + 0x8e) + 200) * 0.0025f;

              }

              if (*(int *)((u8 *)PS2_PTR(iVar9) + 0xc) != 0) {

                fVar15 = fVar15 / ((float)(*(short *)((u8 *)PS2_PTR(iVar9) + 0x8e) + 200) * 0.0025f);

              }

            }

            else {

              fVar15 = 0.0f;

            }

            if ((*(u32 *)(iVar14 + 0xb8) & 0xc) != 0) {

              iVar8 = *(int *)PS2_PTR(((u32)((*(u32 *)(iVar14 + 0xb8) & 4) == 0) * 0x48 + 0x669df0));

              if (0x13 < iVar8) {

                if (299 < iVar8) {

                  iVar8 = 300;

                }

                fVar15 = fVar15 * ((float)(int)(iVar8 * (u32)*(u8 *)(iVar14 + 0xaa)) *

                                   0.00055555557f + 1.0f);

              }

              if ((*(u8 *)(g_00669D81 + 0x0)) == 0) {

                fVar15 = fVar15 * 2.0f;

              }

              if ((*(u8 *)(g_00669D81 + 0x0)) == 1) {

                fVar15 = fVar15 * 1.25f;

              }

            }

            if ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0xb8) & 0xc) != 0) {

              sVar2 = *(short *)((u8 *)PS2_PTR(iVar9) + 0x80);

              iVar8 = (int)sVar2;

              if (sVar2 < 0) {

                iVar8 = iVar8 + 3;

              }

              lVar10 = (long long)(iVar8 >> 2);

              if (lVar10 < 0x32) {

                sVar3 = *(short *)((u8 *)PS2_PTR(iVar9) + 0x82);

              }

              else {

                lVar10 = 0x32;

                sVar3 = *(short *)((u8 *)PS2_PTR(iVar9) + 0x82);

              }

              lVar13 = (long long)sVar3;

              if (lVar13 < lVar10) {

                fVar15 = fVar15 * 0.5f;

              }

              else {

                iVar8 = (int)sVar2;

                if (sVar2 < 0) {

                  iVar8 = iVar8 + 1;

                }

                if ((long long)(iVar8 >> 1) < 100) {

                  bVar6 = lVar13 < iVar8 >> 1;

                }

                else {

                  bVar6 = lVar13 < 100;

                }

                if (bVar6) {

                  fVar15 = fVar15 * 0.75f;

                }

              }

              fVar15 = fVar15 * (*(float *)(g_006AA5DC + 0x0));

              if ((*(u8 *)(g_00669D81 + 0x0)) == 0) {

                fVar15 = fVar15 * 0.5f;

              }

              if ((*(u8 *)(g_00669D81 + 0x0)) == 1) {

                fVar15 = fVar15 * 0.8f;

              }

            }

            iVar8 = *(int *)((u8 *)PS2_PTR(iVar9) + 0x14);

            iVar4 = (u8 *)PS2_PTR(*(int *)(iVar14 + 0x14));

            if (param_5 == 1) {

              fVar15 = fVar15 * 1.5f;

            }

            if (param_5 == 2) {

              fVar15 = fVar15 * 1.5f;

            }

            if (*(short *)(iVar4 + 0x176) != 0) {

              fVar15 = fVar15 * 1.5f;

            }

            if (*(short *)((u8 *)PS2_PTR(iVar8) + 0x176) != 0) {

              fVar15 = fVar15 * 1.5f;

            }

            if ((long long)*(char *)(iVar4 + 0x19e) << 0x3f < 0) {

              fVar15 = fVar15 * 1.2f;

            }

            if ((long long)*(char *)((u8 *)PS2_PTR(iVar8) + 0x19e) << 0x3f < 0) {

              fVar15 = fVar15 * 1.2f;

            }

            if ((*(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar8) + 0x210) + 0x18)) & 0x20) != 0) {

              fVar15 = fVar15 * 0.5f;

            }

            if (((long long)*(char *)(iVar4 + 0x19c) << 0x3e < 0) && (*(char *)(iVar14 + 0xb0) != '\0'))

            {

              fVar15 = fVar15 * 1.2f;

            }

            if (0.0001f < *(float *)(iVar4 + 0x168)) {

              if (0.0001f < *(float *)(iVar4 + 0x168)) {

                bVar6 = *(char *)(iVar4 + 0x18b) != '\0';

              }

              else {

                bVar6 = false;

              }

              if (bVar6) {

                fVar15 = fVar15 * 1.1f;

              }

              lVar10 = func_00273A20(iVar4);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 1.2f;

              }

            }

            lVar10 = func_003E2DC0(PS2_ADDR(iVar4));

            if (lVar10 != 0) {

              fVar16 = (float)func_003E2F10(PS2_ADDR(iVar4));

              fVar15 = fVar15 * fVar16;

            }

            if (*(short *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar9) + 0x14) + 0x172)) != 0) {

              fVar15 = fVar15 + (float)(int)param_7 * 0.06666667f + 1.0f;

            }

            if (param_6 == 5) {

              if (0 < param_7) {

                fVar16 = (float)(int)*(short *)((u8 *)PS2_PTR(iVar9) + 0x82) / (float)((*(u8 *)(g_00669D81 + 0x0)) + 6);

                if (((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0xb8) & 0x80) != 0) &&

                   (*(u8 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar9) + 0x10) + 0x7c)) < 3)) {

                  fVar16 = fVar16 * 0.5f;

                }

                fVar15 = fVar15 + (float)((int)fVar16 * (u32)(1.0f < fVar16) |

                                         (u32)(1.0f >= fVar16) * 0x3f800000);

              }

            }

            else if (param_6 == 4) {

              fVar15 = (float)(int)param_7 * 2.0f + fVar15 + 0.0f;

            }

            uVar11 = func_003B0430((unsigned char *)PS2_PTR(param_1));

            uVar12 = func_003B0430(param_2);

            if (uVar11 < 2) {

              lVar10 = func_003F7780(uVar11,1);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 1.5f;

              }

              lVar10 = func_003F7780(uVar11,2);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 2.0f;

              }

              lVar10 = func_003F7780(uVar11,3);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 2.5f;

              }

              lVar10 = func_003F7780(uVar11,9);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 1.5f;

              }

            }

            if (uVar12 < 2) {

              lVar10 = func_003F7780(uVar12,4);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 0.75f;

              }

              lVar10 = func_003F7780(uVar12,5);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 0.6666667f;

              }

              lVar10 = func_003F7780(uVar12,6);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 0.5f;

              }

              lVar10 = func_003F7780(uVar12,9);

              if (lVar10 != 0) {

                fVar15 = fVar15 * 0.75f;

              }

            }

            fVar15 = (float)((int)fVar15 * (u32)(1.0f < fVar15) | (u32)(1.0f >= fVar15) * 0x3f800000

                            );

            uVar5 = *(u32 *)(iVar14 + 0xb8);

            if (((uVar5 & 0xc) == 0) && ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0xb8) & 0x6c) == 0)) {

              if ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0xb8) & 0x200) == 0) {

                if ((uVar5 & 0x200) == 0) {

                  fVar15 = fVar15 * 2.0f;

                }

                else if ((*(u32 *)PS2_PTR((*(int *)(iVar14 + 0x10) + 0x80)) & 0x200) == 0) {

                  if ((u32)((*(int *)(iVar14 + 0x68) - (*(u32 *)(g_005BA6A0 + 0x0))) / 0x2c) < 0x28) {

                    fVar15 = fVar15 * 4.0f;

                  }

                  else {

                    fVar15 = fVar15 * 3.0f;

                  }

                }

                else {

                  fVar15 = fVar15 * 4.0f;

                }

              }

              else {

                if ((uVar5 & 0x200) == 0) {

                  fVar15 = fVar15 * 0.5f;

                  fVar15 = (float)((int)fVar15 * (u32)(1.0f < fVar15) |

                                  (u32)(1.0f >= fVar15) * 0x3f800000);

                }

                if (((*(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar9) + 0x10) + 0x80)) & 0x200) != 0) &&

                   (*(char *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar9) + 0x10) + 0x79)) != '\0')) {

                  if ((long long)(*(short *)((u8 *)PS2_PTR(iVar9) + 0x82) * 3) < (long long)*(short *)((u8 *)PS2_PTR(iVar9) + 0x80)) {

                    fVar15 = 0.0f;

                  }

                  else {

                    iVar9 = *(short *)((u8 *)PS2_PTR(iVar9) + 0x82) + -1;

                    if ((int)fVar15 <= iVar9) {

                      iVar9 = (int)fVar15;

                    }

                    fVar15 = (float)iVar9;

                  }

                }

              }

            }

            fVar15 = (float)((int)fVar15 * (u32)(fVar15 < 32767.0f) |

                            (u32)(fVar15 >= 32767.0f) * 0x46fffe00);

          }

          else {

            fVar15 = (float)(int)*(short *)((u8 *)PS2_PTR(iVar9) + 0x80);

          }

        }

        uVar7 = (u16)(int)fVar15;

      }

      else {

        uVar7 = 0;

      }

    }

    else {

      uVar7 = 0;

    }

  }

  else {

    uVar7 = 0;

  }

  return uVar7;

}

/* MISSING ['0x669f8c', '0x6aa5dc'] */



/* 0x00228580, 0x26C bytes. */

int func_00228580(int param_1, int param_2)

{

    u32 extraout_a2_lo;

    float fVar10;

    float fVar11;

    u8 * iVar1;

    int iVar2;

    int iVar5;

    u8 * iVar8;

    long long lVar4;

    u32 * puVar9;

    u32 uVar3;

    u32 uVar6;

    u32 uVar7;



  

  lVar4 = func_00228460();

  if (lVar4 == 0) {

    uVar3 = 0;

  }

  else {

    iVar8 = (u8 *)PS2_PTR((int)lVar4);

    *(u32 *)(iVar8 + 0x18) = 0;

    *(u32 *)(iVar8 + 0x1c) = 0;

    *(u32 *)(iVar8 + 0x20) = 0x1ff;

    *(u32 *)(iVar8 + 0x24) = 0x1bf;

    puVar9 = (u32 *)PS2_PTR(param_2);

    *(u32 *)(iVar8 + 0x28) = puVar9[6];

    *(u32 *)(iVar8 + 0x2c) = puVar9[7];

    *(u32 *)(iVar8 + 8) = 0;

    *(float *)(iVar8 + 0xc) = 0.02f / (float)puVar9[0xb];

    fVar11 = (float)puVar9[10];

    fVar10 = (float)puVar9[0xb];

    *(float *)(iVar8 + 0x10) = fVar11 / fVar10;

    fVar10 = (float)(int)puVar9[3] * (*(float *)(iVar8 + 0xc) / (1.0f - fVar11 / fVar10));

    *(float *)(iVar8 + 0x14) = fVar10;

    *(float *)(iVar8 + 0x14) = (float)((int)fVar10 + 1);

    *(u32 *)(iVar8 + 0x34) = extraout_a2_lo;

    *(u32 *)(iVar8 + 0x38) = puVar9[0xc];

    *(ps2ptr *)(iVar8 + 0x30) = PS2_ADDR(puVar9);

    iVar1 = (u8 *)PS2_PTR(func_00106980(0x100));

    iVar2 = func_00106980(0x80);

    *(unsigned long long *)(iVar8 + 0x50) = (long long)iVar1 << 0x1a | 0x11320U | (long long)iVar2 << 0x1e;

    *(unsigned long long *)(iVar8 + 0x58) = 6;

    iVar1 = (u8 *)PS2_PTR(func_00106980(0x100));

    iVar2 = func_00106980(0x80);

    uVar7 = 0;

    iVar5 = 0;

    *(unsigned long long *)(iVar8 + 0xe0) = (long long)iVar1 << 0x1a | 0x11320U | (long long)iVar2 << 0x1e;

    *(unsigned long long *)(iVar8 + 0xe8) = 6;

    do {

      uVar6 = 0;

      iVar1 = iVar8 + iVar5;

      do {

        if (uVar7 == 0) {

          *(u32 *)(iVar1 + 0x90) = 0x7000;

          *(int *)(iVar1 + 0x94) = -0xe00 / g_70000154 + 0x8000;

          *(u32 *)(iVar1 + 0x70) = 0;

          *(u32 *)(iVar1 + 0x74) = 0;

        }

        else {

          *(u32 *)(iVar1 + 0x90) = 0x8ff0;

          *(int *)(iVar1 + 0x94) = 0xdf0 / g_70000154 + 0x8000;

          *(u32 *)(iVar1 + 0x70) = 0xff0;

          *(u32 *)(iVar1 + 0x74) = 0x7f0;

        }

        *(u32 *)(iVar1 + 0x78) = 0;

        *(u32 *)(iVar1 + 0x7c) = 0;

        uVar6 = uVar6 + 1;

        *(u32 *)(iVar1 + 0x80) = *puVar9;

        *(u32 *)(iVar1 + 0x84) = puVar9[1];

        *(u32 *)(iVar1 + 0x88) = puVar9[2];

        *(u32 *)(iVar1 + 0x8c) = puVar9[3];

        *(u32 *)(iVar1 + 0x98) = puVar9[5] << 4;

        *(u32 *)(iVar1 + 0x9c) = 0;

        iVar1 = iVar1 + 0x90;

      } while (uVar6 < 2);

      uVar7 = uVar7 + 1;

      iVar5 = iVar5 + 0x30;

    } while (uVar7 < 2);

    uVar3 = 1;

  }

  return uVar3;

}



/* 0x0022D2E0, 0x26C bytes. */

int func_0022D2E0(int param_1, int param_2)

{

    u8 auStack_10[12];

    u8 auStack_30[10];

    float fVar6;

    int iStack_1c;

    int iVar1;

    long long lVar3;

    float * pfVar5;

    unsigned long long * puVar4;

    int uStack_26;

    int uStack_4;

    u32 uVar2;



  

  puVar4 = (unsigned long long *)PS2_PTR(param_1);

  if (*(float *)(puVar4 + 5) == 0.0f) {

    uVar2 = 0;

  }

  else {

    fVar6 = (float)func_0018C3F0((float *)PS2_PTR(param_1), (float *)PS2_PTR(param_2));

    if (1e+06f < fVar6) {

      uVar2 = 0;

    }

    else if (fVar6 == 0.0f) {

      uVar2 = 1;

    }

    else {

      iVar1 = *(int *)(((u8 *)puVar4 + 0xc));

      pfVar5 = (float *)PS2_PTR(param_2);

      if (iVar1 == 0) {

        {

          u32 q[4];   /* the route query: from, to (PS2 addresses), 1, 500.0f */



          q[0] = PS2_ADDR(puVar4 + 5);

          q[1] = PS2_ADDR(pfVar5);

          q[2] = 1;

          q[3] = 0x43fa0000;

          lVar3 = func_0018D500((u8 *)PS2_PTR(g_0045D2F0),(void *)q);

        }

        if (lVar3 == 0) {

          uVar2 = 0;

        }

        else {

          uVar2 = 1;

          *puVar4 = *(unsigned long long *)pfVar5;

          *(char *)(puVar4 + 1) = (char)((int)*pfVar5 / 5000);

          *(char *)(((u8 *)puVar4 + 9)) = (char)((int)pfVar5[1] / 5000);

        }

      }

      else {

        uStack_4 = CONCAT11((char)((int)pfVar5[1] / 5000),(char)((int)*pfVar5 / 5000));

        if (uStack_4 == *(short *)(puVar4 + 1)) {

          if (*(int *)(puVar4 + 2) == 0) {

            uVar2 = 1;

            *puVar4 = *(unsigned long long *)pfVar5;

          }

          else if (*(short *)PS2_PTR((*(int *)(puVar4 + 2) + 8)) == uStack_4) {

            uStack_26 = 0;

            lVar3 = func_0022CD40(PS2_ADDR(auStack_30),PS2_ADDR(puVar4 + 5),param_2);

            if (lVar3 == 0) {

              uVar2 = 0;

            }

            else if (iStack_1c == iVar1) {

              uVar2 = 1;

              *puVar4 = *(unsigned long long *)pfVar5;

              *(u32 *)(puVar4 + 2) = 0;

            }

            else {

              lVar3 = func_0022CD70(auStack_30,auStack_10);

              if (lVar3 == 0) {

                uVar2 = 0;

              }

              else {

                func_00118AC0((unsigned int *)PS2_PTR(param_1),auStack_30,0x20);

                uVar2 = 1;

                *(u32 *)(((u8 *)puVar4 + 0x24)) = *(u32 *)(puVar4 + 4);

              }

            }

          }

          else {

            uVar2 = 1;

            *puVar4 = *(unsigned long long *)pfVar5;

          }

        }

        else {

          uVar2 = 0;

        }

      }

    }

  }

  return uVar2;

}



/* 0x00240E70, 0x3C8 bytes. */

int func_00240E70(u8 *param_1, int param_2, int param_3, int param_4)

{

    int bVar5;

    int bVar6;

    int iVar3;

    int iVar8;

    int iVar9;

    short * psVar2;

    int sVar1;

    u32 uVar4;

    u32 uVar7;



  

  psVar2 = ((short *)PS2_PTR(*(ps2ptr *)(param_1 + 0x210)));

  iVar3 = *(int *)PS2_PTR((*(int *)PS2_PTR((*(int *)(param_1 + 0x110) + 4)) + 0xc));

  if (iVar3 != 0) {

    iVar8 = 0;

    iVar9 = *(int *)PS2_PTR((*(int *)(param_1 + 0x110) + 0xc)) + (iVar3 + -1) * 0x30;

    if (0 < iVar3) {

      bVar6 = true;

      uVar7 = 1 << ((int)param_4 + 0xbU & 0x1f);

      do {

        if ((*(short *)((u8 *)PS2_PTR(iVar9) + 0x24) == param_3) && ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x28) & 0x800) == 0)) {

          if (*(int *)(psVar2 + 10) == 0) {

            sVar1 = *(short *)((u8 *)PS2_PTR(iVar9) + 0x26);

            if (sVar1 == 0) {

              uVar4 = *(u32 *)(psVar2 + 0xc);

              if ((((uVar4 & 4) != 0) && ((uVar4 & 0x10000000) == 0)) && ((uVar4 & 0x20) == 0)) {

                param_2 = (unsigned long long)*(u16 *)((u8 *)PS2_PTR(iVar9) + 2);

                break;

              }

            }

            else if (sVar1 == 5) {

              if (((param_3 == 1) && (*psVar2 == 5)) && (2 < *(int *)(param_1 + 0x220))) {

                param_2 = 0xae;

                break;

              }

            }

            else if (sVar1 == 0xb) {

              if (((*(u32 *)(psVar2 + 0xc) & 4) != 0) && ((*(u32 *)(psVar2 + 0xc) & 0x20) != 0)) {

                if ((long long)*(char *)(param_1 + 0x27c) << 0x3e < 0) {

                  bVar5 = bVar6;

                  if (0.0f < *(float *)(param_1 + 0x224)) {

                    bVar5 = false;

                  }

                }

                else {

                  bVar5 = false;

                }

                if ((!bVar5) ||

                   (50.0f < ABS(*(float *)(param_1 + 0x44) - *(float *)(param_1 + 0xe0)))) {

                  param_2 = (unsigned long long)*(u16 *)((u8 *)PS2_PTR(iVar9) + 2);

                  break;

                }

              }

            }

            else if (sVar1 == 0x48) {

              if ((((*(u32 *)(param_1 + 0x13c) & 0x40000) != 0) &&

                  ((*(u32 *)(psVar2 + 0xc) & 4) != 0)) &&

                 ((*(u32 *)(psVar2 + 0xc) & 0x10000000) != 0)) {

                bVar5 = bVar6;

                if ((((*(u32 *)(g_00669DB8 + 0x0)) != 4) && ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x2c) & 0x7f000) != 0)) &&

                   ((param_4 < 1 || ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x2c) & uVar7) == 0)))) {

                  bVar5 = false;

                }

                if (bVar5) {

                  param_2 = (unsigned long long)*(u16 *)((u8 *)PS2_PTR(iVar9) + 2);

                  break;

                }

              }

            }

            else {

              bVar5 = bVar6;

              if ((((*(u32 *)(g_00669DB8 + 0x0)) != 4) && ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x2c) & 0x7f000) != 0)) &&

                 ((param_4 < 1 || ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x2c) & uVar7) == 0)))) {

                bVar5 = false;

              }

              if ((bVar5) && (sVar1 == *psVar2)) {

                param_2 = (unsigned long long)*(u16 *)((u8 *)PS2_PTR(iVar9) + 2);

                break;

              }

            }

          }

          else {

            if ((param_3 == 1) && ((*(u32 *)(psVar2 + 0xe) & 0x40) != 0)) {

              param_2 = 0xae;

              break;

            }

            bVar5 = bVar6;

            if ((((*(u32 *)(g_00669DB8 + 0x0)) != 4) && ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x2c) & 0x7f000) != 0)) &&

               ((param_4 < 1 || ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x2c) & uVar7) == 0)))) {

              bVar5 = false;

            }

            if ((bVar5) && (*(short *)((u8 *)PS2_PTR(iVar9) + 0x26) == *psVar2)) {

              param_2 = (unsigned long long)*(u16 *)((u8 *)PS2_PTR(iVar9) + 2);

              break;

            }

            if (((((*(u16 *)PS2_PTR((*(int *)(psVar2 + 10) + 0x1c)) & 1) != 0) &&

                 (*(short *)((u8 *)PS2_PTR(iVar9) + 0x26) == 0)) &&

                (uVar4 = *(u32 *)(psVar2 + 0xc), (uVar4 & 4) != 0)) &&

               (((uVar4 & 0x10000000) == 0 && ((uVar4 & 0x20) == 0)))) {

              param_2 = (unsigned long long)*(u16 *)((u8 *)PS2_PTR(iVar9) + 2);

              break;

            }

          }

        }

        iVar8 = iVar8 + 1;

        iVar9 = iVar9 + -0x30;

      } while (iVar8 < iVar3);

    }

  }

  return param_2;

}



/* MISSING ['0x669de8', '0x669e30'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* 0x002641B0, 0x684 bytes. */

void func_002641B0(int param_1, int param_2)

{

    int iStack_20;

    int iStack_40;

    int iStack_50;

    int iStack_60;

    int iVar10;

    u8 * iVar12;

    int iVar13;

    int iVar2;

    int iVar3;

    int iVar4;

    u8 * iVar5;

    int iVar6;

    int iVar9;

    unsigned long long uStack_28;

    u32 uVar1;

    unsigned long long uVar11;

    unsigned long long uVar7;

    unsigned long long uVar8;



  

  iVar12 = g_00732220;

  iVar2 = param_1 * 0x2c;

  iVar3 = 0;

  if ((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) && (param_1 != 0)) {

    iVar3 = 0xc0;

  }

  iStack_20 = 0;

  *(u8 *)(g_0073260C + iVar2) = 0;

  uVar1 = *(u32 *)PS2_PTR((param_1 * 0x48 + 0x669dec));

  iVar13 = param_1 * 0x1380;

  *(u32 *)(g_007325F8 + iVar2) = uVar1;

  *(u32 *)(g_00732600 + iVar2) = uVar1;

  *(u8 *)(g_0073260F + iVar2) = param_2;

  iVar3 = (int)(((u32)((iVar3 + 0x9d) * 0x280) / 0x1e0) * 0x1c0) >> 9;

  do {

    iVar4 = *(int *)(iVar12 + 0x2e0) + iVar13;

    uVar7 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef2);

    func_001057F0((unsigned char *)PS2_PTR(iVar4 + 0x1af00),uVar7,0);

    *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af20) = 0x3f80000080808080;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af28) = 0x7480008;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af38) = 0xa480388;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af30) = CONCAT44(0xfffe,(iVar3 * 8 + 0x7900) * 0x10000) | 0x8e00;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af40) = CONCAT44(0xfffe,((iVar3 + 0x18) * 8 + 0x7900) * 0x10000) | 0x8f90;

    if (*(char *)(g_0073260F + iVar2) == '\x01') {

      uVar7 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f01);

      *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af18) = uVar7;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af28) = 0xb880808;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af38) = 0xe080a88;

    }

    else if (*(char *)(g_0073260F + iVar2) == '\x02') {

      uVar7 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3eff);

      *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af18) = uVar7;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af28) = 0xb880308;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x1af38) = 0xe080588;

    }

    iVar4 = 0x1a0;

    if (*(char *)(g_0073260F + iVar2) == '\x01') {

      uStack_28 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef0);

    }

    else if (*(char *)(g_0073260F + iVar2) == '\x02') {

      uStack_28 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef0);

    }

    else {

      uStack_28 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3eed);

    }

    iVar10 = 0;

    iStack_40 = 0;

    iVar9 = 0;

    iStack_50 = 0x8a00;

    iStack_60 = 0;

    do {

      iVar5 = (u8 *)PS2_PTR(*(int *)(iVar12 + 0x2e0) + iVar13 + iStack_40);

      func_00105A30(iVar5 + 0x1af50,uStack_28,0);

      *(unsigned long long *)(iVar5 + 0x1af70) = 0x3f80000080808080;

      *(unsigned long long *)(iVar5 + 0x1af78) = 0x80c88;

      *(unsigned long long *)(iVar5 + 0x1af88) = 0x80f08;

      *(unsigned long long *)(iVar5 + 0x1af98) = 0x3080c88;

      *(unsigned long long *)(iVar5 + 0x1afa8) = 0x3080f08;

      uVar8 = (unsigned long long)iStack_50;

      *(unsigned long long *)(iVar5 + 0x1af80) = uVar8 | 0xfffe7eb00000;

      uVar11 = (unsigned long long)((iVar4 + 0x12) * 0x10 + 0x7000);

      *(unsigned long long *)(iVar5 + 0x1af90) = uVar11 | 0xfffe7eb00000;

      *(unsigned long long *)(iVar5 + 0x1afa0) = uVar8 | 0xfffe7f700000;

      *(unsigned long long *)(iVar5 + 0x1afb0) = uVar11 | 0xfffe7f700000;

      if (iVar10 < 4) {

        *(unsigned long long *)(iVar5 + 0x1af80) = 0;

        *(unsigned long long *)(iVar5 + 0x1af90) = 0;

        *(unsigned long long *)(iVar5 + 0x1afa0) = 0;

        *(unsigned long long *)(iVar5 + 0x1afb0) = 0;

      }

      iVar5 = (u8 *)PS2_PTR(*(int *)(iVar12 + 0x2e0) + iVar13 + iVar9);

      func_00105A30(iVar5 + 0x1b180,uStack_28,0);

      *(unsigned long long *)(iVar5 + 0x1b1a0) = 0x3f80000080808080;

      *(unsigned long long *)(iVar5 + 0x1b1a8) = 0x80c88;

      *(unsigned long long *)(iVar5 + 0x1b1b8) = 0x80f08;

      *(unsigned long long *)(iVar5 + 0x1b1c8) = 0x3080c88;

      *(unsigned long long *)(iVar5 + 0x1b1d8) = 0x3080f08;

      *(unsigned long long *)(iVar5 + 0x1b1b0) = uVar8 | 0xfffe7eb00000;

      *(unsigned long long *)(iVar5 + 0x1b1c0) = uVar11 | 0xfffe7eb00000;

      *(unsigned long long *)(iVar5 + 0x1b1d0) = uVar8 | 0xfffe7f700000;

      *(unsigned long long *)(iVar5 + 0x1b1e0) = uVar11 | 0xfffe7f700000;

      *(unsigned long long *)(iVar5 + 0x1b1b0) = 0;

      *(unsigned long long *)(iVar5 + 0x1b1c0) = 0;

      *(unsigned long long *)(iVar5 + 0x1b1d0) = 0;

      *(unsigned long long *)(iVar5 + 0x1b1e0) = 0;

      iVar5 = (u8 *)PS2_PTR(*(int *)(iVar12 + 0x2e0) + iVar13 + iVar9);

      func_00105A30(iVar5 + 0x1b1f0,uStack_28,0);

      *(unsigned long long *)(iVar5 + 0x1b210) = 0x3f80000080808080;

      *(unsigned long long *)(iVar5 + 0x1b218) = 0x80c88;

      *(unsigned long long *)(iVar5 + 0x1b228) = 0x80f08;

      *(unsigned long long *)(iVar5 + 0x1b238) = 0x3080c88;

      *(unsigned long long *)(iVar5 + 0x1b248) = 0x3080f08;

      *(unsigned long long *)(iVar5 + 0x1b220) = uVar8 | 0xfffe7eb00000;

      *(unsigned long long *)(iVar5 + 0x1b230) = uVar11 | 0xfffe7eb00000;

      *(unsigned long long *)(iVar5 + 0x1b240) = uVar8 | 0xfffe7f700000;

      *(unsigned long long *)(iVar5 + 0x1b250) = uVar11 | 0xfffe7f700000;

      *(unsigned long long *)(iVar5 + 0x1b220) = 0;

      *(unsigned long long *)(iVar5 + 0x1b230) = 0;

      *(unsigned long long *)(iVar5 + 0x1b240) = 0;

      *(unsigned long long *)(iVar5 + 0x1b250) = 0;

      iVar5 = (u8 *)PS2_PTR(*(int *)(iVar12 + 0x2e0) + iVar13 + iStack_60);

      uVar7 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f3b);

      func_001057F0(iVar5 + 0x1b5e0,uVar7,0);

      iVar10 = iVar10 + 1;

      *(unsigned long long *)(iVar5 + 0x1b600) = 0x3f80000080808080;

      *(unsigned long long *)(iVar5 + 0x1b608) = 0x3881e88;

      iVar9 = iVar9 + 0xe0;

      *(unsigned long long *)(iVar5 + 0x1b618) = 0x5481ff8;

      iVar6 = iVar4 + 0x1e;

      *(unsigned long long *)(iVar5 + 0x1b610) = (long long)((iVar4 + -0x12) * 0x10 + 0x7000) | 0xfffe7e200000;

      iVar4 = iVar4 + 0xd;

      iStack_50 = iStack_50 + 0xd0;

      *(unsigned long long *)(iVar5 + 0x1b620) = (long long)(iVar6 * 0x10 + 0x7000) | 0xfffe80200000;

      *(unsigned long long *)(iVar5 + 0x1b610) = 0;

      iStack_40 = iStack_40 + 0x70;

      iStack_60 = iStack_60 + 0x50;

      *(unsigned long long *)(iVar5 + 0x1b620) = 0;

    } while (iVar10 < 5);

    iStack_20 = iStack_20 + 1;

    iVar12 = iVar12 + 4;

  } while (iStack_20 < 2);

  func_00263630(param_1);

  return;

}



/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */



/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */



/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */



/* MISSING ['0x4120c0', '0x4120c4', '0x4120c8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */



/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */



/* 0x002D37F0, 0x24A0 bytes. */

void func_002D37F0(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11)

{

    float fVar15;

    int iStack_10;

    int iStack_130;

    int iStack_180;

    int iStack_60;

    int iStack_a0;

    int iStack_f0;

    int iVar10;

    u8 * iVar11;

    int iVar14;

    int iVar3;

    int iVar7;

    int iVar9;

    int in_zero_lo;

    int puVar1;

    int puVar2;

    unsigned long long uVar12;

    unsigned long long uVar13;

    unsigned long long uVar4;

    unsigned long long uVar5;

    u32 uVar6;

    u32 uVar8;



  

  uVar4 = PS2_ADDR(func_001050F0());

  *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x8000000044;

  *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;

  func_00105230((unsigned char *)PS2_PTR(uVar4),param_7);

  iVar9 = (int)param_8;

  iVar7 = (int)param_6;

  if (param_8 < 9) {

    if (param_11 == 0) {

      iStack_10 = in_zero_lo;

    }

    else {

      iStack_10 = (int)((param_1 * (float)(0x48 - *(int *)PS2_PTR(0x442380 + iVar9 * 4))) / 2.0f);

    }

    uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    uVar4 = PS2_ADDR(func_00105860(uVar4,0));

    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    iVar11 = (u8 *)PS2_PTR((int)uVar4);

    *(unsigned long long *)(iVar11 + 0x18) = uVar5;

    iVar3 = iVar9 * 8;

    param_2 = param_2 + iStack_10;

    iVar10 = *(int *)((g_004421F0 + 0x4) + iVar3);

    iVar14 = *(int *)((g_004421F0 + 0x0) + iVar3);

    uVar6 = iVar7 << 0x18 | 0x808080;

    *(unsigned long long *)(iVar11 + 0x20) = CONCAT44(0x3f800000,uVar6);

    *(long long *)(iVar11 + 0x28) = (long long)(int)(iVar14 << 4 | 8) | (long long)(int)(iVar10 << 4 | 8) << 0x10;

    *(long long *)(iVar11 + 0x38) =

         (long long)(int)((iVar14 + 0x47) * 0x10 | 8) | (long long)(int)((iVar10 + 0xf) * 0x10 | 8) << 0x10;

    uVar12 = (long long)(0xfffe - param_4) << 0x20;

    iVar7 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)(iVar11 + 0x30) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 16.0f) + param_3) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    param_5 = param_5 & 0xff;

    uVar13 = (param_6 & 0xff) << 0x18 | param_5 << 0x10 | param_5 | param_5 << 8 |

             0x3f80000000000000;

    *(unsigned long long *)(iVar11 + 0x40) =

         uVar12 | (long long)(((int)(param_1 * 72.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)(iVar11 + 0x20) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

    if (param_10 == 0) {

      if ((int)((param_9 & 0xff) - 1 & 0xff) < (int)((u8)((g_004281BE + 0x0))[iVar3] - 1)) {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

      else {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

    }

    else {

      uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      uVar4 = PS2_ADDR(func_00105860(uVar4,0));

      uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

    }

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar6);

    iVar14 = *(int *)PS2_PTR(0x442380 + iVar9 * 4);

    iVar9 = ((param_9 & 0xff) - 1 & 0xff) * 8;

    iVar7 = *(int *)((g_004421F0 + 0xF4) + iVar9);

    iVar9 = *(int *)((g_004421F0 + 0xF0) + iVar9);

    *(long long *)PS2_PTR((iVar10 + 0x28)) = (long long)(int)(iVar9 << 4 | 8) | (long long)(int)(iVar7 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((iVar9 + 0xf) * 0x10 | 8) | (long long)(int)((iVar7 + 0xf) * 0x10 | 8) << 0x10;

    param_2 = param_2 + (int)(param_1 * (float)iVar14);

    iVar7 = (((param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 14.0f) + param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 16.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

  }

  else if (param_8 == 9) {

    if (param_11 == 0) {

      iStack_60 = in_zero_lo;

    }

    else {

      iStack_60 = (int)((param_1 * (float)(0x48 - (*(u32 *)(g_004421F0 + 0x1B4)))) / 2.0f);

    }

    uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    uVar4 = PS2_ADDR(func_00105860(uVar4,0));

    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    iVar9 = (int)uVar4;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x18) = uVar5;

    param_2 = param_2 + iStack_60;

    uVar6 = iVar7 << 0x18 | 0x808080;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = CONCAT44(0x3f800000,uVar6);

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x28) = 0x10c80908;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x38) = 0x11b80d78;

    uVar12 = (long long)(0xfffe - param_4) << 0x20;

    iVar7 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x30) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 16.0f) + param_3) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    param_5 = param_5 & 0xff;

    uVar13 = (param_6 & 0xff) << 0x18 | param_5 << 0x10 | param_5 | param_5 << 8 |

             0x3f80000000000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x40) =

         uVar12 | (long long)(((int)(param_1 * 72.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

    if (param_10 == 0) {

      if ((int)((param_9 & 0xff) - 1 & 0xff) < (int)((*(u32 *)(g_004281BE + 0x48)) - 1)) {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

      else {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

    }

    else {

      uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      uVar4 = PS2_ADDR(func_00105860(uVar4,0));

      uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

    }

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar6);

    iVar9 = ((param_9 & 0xff) - 1 & 0xff) * 8;

    iVar7 = *(int *)((g_004421F0 + 0xF4) + iVar9);

    iVar9 = *(int *)((g_004421F0 + 0xF0) + iVar9);

    fVar15 = (float)(*(u32 *)(g_004421F0 + 0x1B4));

    *(long long *)PS2_PTR((iVar10 + 0x28)) = (long long)(int)(iVar9 << 4 | 8) | (long long)(int)(iVar7 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((iVar9 + 0xf) * 0x10 | 8) | (long long)(int)((iVar7 + 0xf) * 0x10 | 8) << 0x10;

    param_2 = param_2 + (int)(param_1 * fVar15);

    iVar7 = (((param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 14.0f) + param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 16.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

  }

  else if (param_8 < 0x13) {

    if (param_11 == 0) {

      iStack_a0 = in_zero_lo;

    }

    else {

      iStack_a0 = (int)((param_1 * (float)(0x48 - *(int *)PS2_PTR(0x442380 + iVar9 * 4))) / 2.0f);

    }

    uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    uVar4 = PS2_ADDR(func_00105860(uVar4,0));

    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x18)) = uVar5;

    param_2 = param_2 + iStack_a0;

    puVar1 = *(int *)PS2_PTR(0x4421A4 + iVar9 * 8);

    puVar2 = *(int *)PS2_PTR(0x4421A0 + iVar9 * 8);

    uVar6 = iVar7 << 0x18 | 0x808080;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar6);

    *(long long *)PS2_PTR((iVar10 + 0x28)) =

         (long long)(int)((int)puVar2 << 4 | 8) | (long long)(int)((int)puVar1 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((int)(puVar2 + 0x47) * 0x10 | 8) |

         (long long)(int)((int)(puVar1 + 0xf) * 0x10 | 8) << 0x10;

    uVar12 = (long long)(0xfffe - param_4) << 0x20;

    iVar7 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 16.0f) + param_3) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    param_5 = param_5 & 0xff;

    uVar13 = (param_6 & 0xff) << 0x18 | param_5 << 0x10 | param_5 | param_5 << 8 |

             0x3f80000000000000;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 72.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

    if (param_10 == 0) {

      if ((int)((param_9 & 0xff) - 1 & 0xff) < (int)((u8)((g_004281BE + 0x0))[iVar9 * 8] - 1)) {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

      else {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

    }

    else {

      uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      uVar4 = PS2_ADDR(func_00105860(uVar4,0));

      uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

    }

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar6);

    iVar14 = *(int *)PS2_PTR(0x442380 + iVar9 * 4);

    iVar9 = ((param_9 & 0xff) - 1 & 0xff) * 8;

    iVar7 = *(int *)((g_004421F0 + 0xF4) + iVar9);

    iVar9 = *(int *)((g_004421F0 + 0xF0) + iVar9);

    *(long long *)PS2_PTR((iVar10 + 0x28)) = (long long)(int)(iVar9 << 4 | 8) | (long long)(int)(iVar7 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((iVar9 + 0xf) * 0x10 | 8) | (long long)(int)((iVar7 + 0xf) * 0x10 | 8) << 0x10;

    param_2 = param_2 + (int)(param_1 * (float)iVar14);

    iVar7 = (((param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 14.0f) + param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 16.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

  }

  else if (param_8 == 0x13) {

    if (param_11 == 0) {

      iStack_f0 = in_zero_lo;

    }

    else {

      iStack_f0 = (int)((param_1 * (float)(0x48 - (*(u32 *)(g_004421F0 + 0x1DC)))) / 2.0f);

    }

    uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    uVar4 = PS2_ADDR(func_00105860(uVar4,0));

    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    iVar9 = (int)uVar4;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x18) = uVar5;

    param_2 = param_2 + iStack_f0;

    uVar6 = iVar7 << 0x18 | 0x808080;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = CONCAT44(0x3f800000,uVar6);

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x28) = 0x11c80008;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x38) = 0x12b80478;

    uVar12 = (long long)(0xfffe - param_4) << 0x20;

    iVar7 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x30) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 16.0f) + param_3) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    param_5 = param_5 & 0xff;

    uVar13 = (param_6 & 0xff) << 0x18 | param_5 << 0x10 | param_5 | param_5 << 8 |

             0x3f80000000000000;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x40) =

         uVar12 | (long long)(((int)(param_1 * 72.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

    if (param_10 == 0) {

      if ((int)((param_9 & 0xff) - 1 & 0xff) < (int)((*(u32 *)(g_004281BE + 0x98)) - 1)) {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

      else {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

    }

    else {

      uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      uVar4 = PS2_ADDR(func_00105860(uVar4,0));

      uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

    }

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar6);

    iVar9 = ((param_9 & 0xff) - 1 & 0xff) * 8;

    iVar7 = *(int *)((g_004421F0 + 0xF4) + iVar9);

    iVar9 = *(int *)((g_004421F0 + 0xF0) + iVar9);

    fVar15 = (float)(*(u32 *)(g_004421F0 + 0x1DC));

    *(long long *)PS2_PTR((iVar10 + 0x28)) = (long long)(int)(iVar9 << 4 | 8) | (long long)(int)(iVar7 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((iVar9 + 0xf) * 0x10 | 8) | (long long)(int)((iVar7 + 0xf) * 0x10 | 8) << 0x10;

    param_2 = param_2 + (int)(param_1 * fVar15);

    iVar7 = (((param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 14.0f) + param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 16.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

  }

  else if (param_8 < 0x27) {

    if (param_11 == 0) {

      iStack_130 = in_zero_lo;

    }

    else {

      iStack_130 = (int)((param_1 * (float)(0x48 - *(int *)PS2_PTR(0x442380 + iVar9 * 4))) / 2.0f);

    }

    uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    uVar4 = PS2_ADDR(func_00105860(uVar4,0));

    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x18)) = uVar5;

    param_2 = param_2 + iStack_130;

    puVar1 = *(int *)PS2_PTR(0x4421A4 + iVar9 * 8);

    puVar2 = *(int *)PS2_PTR(0x4421A0 + iVar9 * 8);

    uVar6 = iVar7 << 0x18 | 0x808080;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar6);

    *(long long *)PS2_PTR((iVar10 + 0x28)) =

         (long long)(int)((int)puVar2 << 4 | 8) | (long long)(int)((int)puVar1 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((int)(puVar2 + 0x47) * 0x10 | 8) |

         (long long)(int)((int)(puVar1 + 0xf) * 0x10 | 8) << 0x10;

    uVar12 = (long long)(0xfffe - param_4) << 0x20;

    iVar7 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 16.0f) + param_3) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    param_5 = param_5 & 0xff;

    uVar13 = (param_6 & 0xff) << 0x18 | param_5 << 0x10 | param_5 | param_5 << 8 |

             0x3f80000000000000;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 72.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

    if (param_10 == 0) {

      if ((int)((param_9 & 0xff) - 1 & 0xff) < (int)((u8)((g_004281BE + 0x0))[iVar9 * 8] - 1)) {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

      else {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

    }

    else {

      uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      uVar4 = PS2_ADDR(func_00105860(uVar4,0));

      uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

    }

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar6);

    iVar14 = *(int *)PS2_PTR(0x442380 + iVar9 * 4);

    iVar9 = ((param_9 & 0xff) - 1 & 0xff) * 8;

    iVar7 = *(int *)((g_004421F0 + 0xF4) + iVar9);

    iVar9 = *(int *)((g_004421F0 + 0xF0) + iVar9);

    *(long long *)PS2_PTR((iVar10 + 0x28)) = (long long)(int)(iVar9 << 4 | 8) | (long long)(int)(iVar7 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((iVar9 + 0xf) * 0x10 | 8) | (long long)(int)((iVar7 + 0xf) * 0x10 | 8) << 0x10;

    param_2 = param_2 + (int)(param_1 * (float)iVar14);

    iVar7 = (((param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 14.0f) + param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 16.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

  }

  else if (param_8 == 0x27) {

    if (param_11 == 0) {

      iStack_180 = in_zero_lo;

    }

    else {

      iStack_180 = (int)((param_1 * (float)(0x48 - (*(u32 *)(g_004421F0 + 0x22C)))) / 2.0f);

    }

    uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    uVar4 = PS2_ADDR(func_00105860(uVar4,0));

    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x18)) = uVar5;

    iVar9 = (*(u32 *)(g_004421F0 + 0xEC));

    param_2 = param_2 + iStack_180;

    uVar6 = (*(u32 *)(g_004421F0 + 0xE8)) << 4;

    uVar8 = iVar7 << 0x18 | 0x808080;

    iVar7 = (*(u32 *)(g_004421F0 + 0xE8)) + 0x47;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar8);

    *(long long *)PS2_PTR((iVar10 + 0x28)) = (long long)(int)(uVar6 | 8) | (long long)(int)(iVar9 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)(iVar7 * 0x10 | 8) | (long long)(int)((iVar9 + 0xf) * 0x10 | 8) << 0x10;

    uVar12 = (long long)(0xfffe - param_4) << 0x20;

    iVar7 = ((param_3 * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 16.0f) + param_3) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    param_5 = param_5 & 0xff;

    uVar13 = (param_6 & 0xff) << 0x18 | param_5 << 0x10 | param_5 | param_5 << 8 |

             0x3f80000000000000;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 72.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

    if (param_10 == 0) {

      if ((int)((param_9 & 0xff) - 1 & 0xff) < (int)((*(u32 *)(g_004281BE + 0x138)) - 1)) {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f64);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

      else {

        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        uVar4 = PS2_ADDR(func_00105860(uVar4,0));

        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7b);

        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

      }

    }

    else {

      uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      uVar4 = PS2_ADDR(func_00105860(uVar4,0));

      uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f80);

      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = uVar5;

    }

    iVar10 = (int)uVar4;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = CONCAT44(0x3f800000,uVar8);

    iVar9 = ((param_9 & 0xff) - 1 & 0xff) * 8;

    iVar7 = *(int *)((g_004421F0 + 0xF4) + iVar9);

    iVar9 = *(int *)((g_004421F0 + 0xF0) + iVar9);

    fVar15 = (float)(*(u32 *)(g_004421F0 + 0x22C));

    *(long long *)PS2_PTR((iVar10 + 0x28)) = (long long)(int)(iVar9 << 4 | 8) | (long long)(int)(iVar7 << 4 | 8) << 0x10;

    *(long long *)PS2_PTR((iVar10 + 0x38)) =

         (long long)(int)((iVar9 + 0xf) * 0x10 | 8) | (long long)(int)((iVar7 + 0xf) * 0x10 | 8) << 0x10;

    param_2 = param_2 + (int)(param_1 * fVar15);

    iVar7 = (((param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x30)) =

         uVar12 | (long long)(param_2 * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    iVar7 = ((((int)(param_1 * 14.0f) + param_3 + 1) * 0x280) / 0x1e0) * 0x1c0;

    if (iVar7 < 0) {

      iVar7 = iVar7 + 0x1ff;

    }

    *(unsigned long long *)PS2_PTR((iVar10 + 0x40)) =

         uVar12 | (long long)(((int)(param_1 * 16.0f) + param_2) * 0x10 + 0x7000) |

                  (long long)(((iVar7 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

    *(unsigned long long *)PS2_PTR((iVar10 + 0x20)) = uVar13;

    func_00105900((unsigned char *)PS2_PTR(uVar4),param_7);

  }

  return;

}

/* MISSING ['0x428206', '0x428256', '0x4282f6', '0x4422d8', '0x4422dc', '0x4423a4', '0x4423cc', '0x44241c'] */



/* 0x002D7230, 0x198 bytes. */

void func_002D7230(float param_1, u8 *param_2, u8 *param_3)

{

    u8 * iVar1;



  

  param_1 = param_1 - *(float *)(param_3 + 0x54);

  if (3.1415927f < param_1) {

    param_1 = param_1 - 6.2831855f;

  }

  else if (param_1 < -3.1415927f) {

    param_1 = param_1 + 6.2831855f;

  }

  iVar1 = param_2;

  if (0.015707962f < ABS(param_1)) {

    if (0.0f <= param_1) {

      param_1 = 0.015707962f;

    }

    else {

      param_1 = -0.015707962f;

    }

    func_00204CD0(param_2,0x30000000);

    *(u32 *)(iVar1 + 0xbc) = *(u32 *)(iVar1 + 0xbc) | 0x100000;

  }

  else {

    *(u32 *)(iVar1 + 0xbc) = *(u32 *)(iVar1 + 0xbc) & 0xffefffff;

  }

  param_1 = *(float *)(param_3 + 0x54) + param_1;

  if (3.1415927f < param_1) {

    param_1 = param_1 - 6.2831855f;

  }

  else if (param_1 <= -3.1415927f) {

    param_1 = param_1 + 6.2831855f;

  }

  *(float *)(param_3 + 0x238) = param_1;

  *(u8 *)(param_3 + 0x27c) = *(u8 *)(param_3 + 0x27c) & 0xfe;

  *(float *)(param_3 + 0x54) = param_1;

  return;

}



/* MISSING ['0x45d5ec'] */



/* 0x002EA600, 0x34C bytes. */

void func_002EA600(u8 *param_1, int param_2, int param_3, int param_4)

{

    int zb_30[4];

    float afStack_10[4];

    int aiStack_20[4];

    int bVar2;

    int bVar3;

    float fStack_24;

    float fStack_28;

    float fVar12;

    float fVar13;

    float fVar14;

    int iVar1;

    int iVar5;

    int iVar9;

    float * pfVar8;

    int * piVar10;

    u32 uVar11;

    u32 uVar4;

    u8 * uVar6;

    unsigned long long uVar7;



  

  bVar3 = (*(u8 *)(g_0042610D + 0x70));

  uVar4 = (u32)(*(u8 *)(g_0042610D + 0x0));

  iVar1 = *(int *)((g_00442E8C + 0x0) + param_4 * 4);

  func_0011EB80(((void *)((u8 *)zb_30 + 0)),PS2_PTR((param_4 + -1) * 0x10 + 0x442e60),0x10);

  bVar2 = false;

  if (*(int *)(param_1 + 0x10) == 0) {

    bVar2 = true;

  }

  else if (*(int *)PS2_PTR((*(int *)(param_1 + 0x10) + 0x24)) != iVar1) {

    bVar2 = true;

    func_002EA950((unsigned int *)(param_1));

  }

  uVar11 = 0;

  piVar10 = aiStack_20;

  iVar9 = PS2_ADDR(param_1);

  do {

    if (uVar11 < 2) {

      uVar7 = param_2;

    }

    else {

      uVar7 = param_3;

    }

    if (*(int *)PS2_PTR(((int)uVar7 + 0x11c)) == 0) {

      func_002EA950((unsigned int *)(param_1));

    }

    else {

      iVar5 = PS2_ADDR(func_0016A170((void *)PS2_PTR(uVar7),*(u8 *)PS2_PTR(((int)0x464BF0 + (uVar11 - 0x7c1c)))));

      *piVar10 = iVar5;

      if (bVar2) {

        g_70000D60 = 0;

        uVar6 = func_001C8340(iVar1,(unsigned char *)PS2_PTR(*piVar10 + 0x30),0,1);

        *(u32 *)((u8 *)PS2_PTR(iVar9) + 0x10) = PS2_ADDR(uVar6);

      }

      else if (*(int *)((u8 *)PS2_PTR(iVar9) + 0x10) != 0) {

        *(int *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar9) + 0x10) + 0xf0)) = *piVar10 + 0x30;

      }

    }

    uVar11 = uVar11 + 1;

    piVar10 = piVar10 + 1;

    iVar9 = iVar9 + 4;

  } while (uVar11 < 4);

  uVar11 = 0;

  fVar12 = (float)uVar4;

  fVar14 = (float)bVar3;

  do {

    iVar1 = g_70000150;

    pfVar8 = (float *)(param_1 + 0x20);

    fVar13 = *(float *)(param_1 + 0x20) + 0.9f;

    *(float *)(param_1 + 0x20) = fVar13;

    if ((float)(bVar3 * uVar4) < fVar13) {

      *pfVar8 = 0.0f;

    }

    uVar11 = uVar11 + 1;

    param_1 = param_1 + 0x1b0;

    iVar5 = (int)*pfVar8 % (int)(u32)bVar3;

    iVar9 = (int)*pfVar8 / (int)(u32)bVar3;

    afStack_10[0] = (float)iVar5 / fVar14;

    afStack_10[1] = (float)iVar9 / fVar12;

    afStack_10[2] = (float)(iVar5 + 1) / fVar14;

    afStack_10[3] = (float)(iVar9 + 1) / fVar12;

    pfVar8[iVar1 * 0x34 + 8] = afStack_10[g_0045CFCC];

    pfVar8[iVar1 * 0x34 + 9] = afStack_10[g_0045CFD0];

    pfVar8[iVar1 * 0x34 + 0xc] = (*(float *)((u8 *)zb_30 + 0));

    pfVar8[iVar1 * 0x34 + 0xd] = (*(float *)((u8 *)zb_30 + 4));

    pfVar8[iVar1 * 0x34 + 0xe] = fStack_28;

    pfVar8[iVar1 * 0x34 + 0xf] = fStack_24;

    pfVar8[iVar1 * 0x34 + 0x14] = afStack_10[g_0045CFCD];

    pfVar8[iVar1 * 0x34 + 0x15] = afStack_10[g_0045CFD1];

    pfVar8[iVar1 * 0x34 + 0x18] = (*(float *)((u8 *)zb_30 + 0));

    pfVar8[iVar1 * 0x34 + 0x19] = (*(float *)((u8 *)zb_30 + 4));

    pfVar8[iVar1 * 0x34 + 0x1a] = fStack_28;

    pfVar8[iVar1 * 0x34 + 0x1b] = fStack_24;

    pfVar8[iVar1 * 0x34 + 0x20] = afStack_10[g_0045CFCE];

    pfVar8[iVar1 * 0x34 + 0x21] = afStack_10[g_0045CFD2];

    pfVar8[iVar1 * 0x34 + 0x24] = (*(float *)((u8 *)zb_30 + 0));

    pfVar8[iVar1 * 0x34 + 0x25] = (*(float *)((u8 *)zb_30 + 4));

    pfVar8[iVar1 * 0x34 + 0x26] = fStack_28;

    pfVar8[iVar1 * 0x34 + 0x27] = fStack_24;

    pfVar8[iVar1 * 0x34 + 0x2c] = afStack_10[g_0045CFCF];

    pfVar8[iVar1 * 0x34 + 0x2d] = afStack_10[g_0045CFD3];

    pfVar8[iVar1 * 0x34 + 0x30] = (*(float *)((u8 *)zb_30 + 0));

    pfVar8[iVar1 * 0x34 + 0x31] = (*(float *)((u8 *)zb_30 + 4));

    pfVar8[iVar1 * 0x34 + 0x32] = fStack_28;

    pfVar8[iVar1 * 0x34 + 0x33] = fStack_24;

  } while (uVar11 < 2);

  return;

}



/* 0x0033E470, 0x3A8 bytes. */

void func_0033E470(void)

{

    int zb_8[4];

    u8 auStack_4[4];

    int bVar11;

    unsigned long long extraout_a1;

    u8 * iStack_20;

    int iVar9;

    long long lVar18;

    long long lVar4;

    long long lVar7;

    long long lVar8;

    int * piVar10;

    int * piVar13;

    int * piVar15;

    u32 uVar1;

    u32 uVar12;

    u32 uVar14;

    int uVar16;

    u32 uVar17;

    int uVar2;

    u32 uVar3;

    unsigned long long uVar5;

    unsigned long long uVar6;



  

  uVar1 = (*(u32 *)(g_00669F74 + 0x0));

  uVar17 = 0;

  if ((*(u32 *)(g_00669F74 + 0x0)) != 0) {

    iStack_20 = g_00693970;

    do {

      iVar9 = *(int *)(iStack_20 + 0x16c34) + -1;

      *(int *)(iStack_20 + 0x16c34) = iVar9;

      if (iVar9 < 1) {

        piVar15 = (int *)0x0;

        lVar18 = 0;

        uVar14 = 0;

        do {

          iVar9 = func_0034A8D0(uVar14);

          piVar13 = (int *)PS2_PTR((iVar9 * 0x68 + 0x6a1d58));

          if ((*(u32 *)PS2_PTR((iVar9 * 0x68 + 0x6a1dbc)) & 1) != 0) {

            iVar9 = *piVar13;

            if (uVar17 == *(u8 *)((u8 *)PS2_PTR(iVar9) + 0x79)) {

              bVar11 = false;

              if (((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x80) & 1) != 0) &&

                 ((*(u32 *)((u8 *)PS2_PTR(iVar9) + 0x80) & 0x8c40002) == 0)) {

                bVar11 = true;

              }

              if (((bVar11) && (*(char *)((u8 *)PS2_PTR(iVar9) + 0x7a) != '\x03')) &&

                 (lVar4 = PS2_ADDR(func_0034ABD0(uVar14)), lVar4 != 0)) {

                uVar12 = 0;

                iVar9 = 0;

                piVar10 = piVar13;

                do {

                  if (*piVar10 != 0) {

                    iVar9 = iVar9 + 1;

                  }

                  uVar12 = uVar12 + 1;

                  piVar10 = piVar10 + 1;

                } while (uVar12 < 0xd);

                uVar5 = func_0033B030(uVar17);

                if ((extraout_a1 < uVar5) &&

                   ((piVar15 == (int *)0x0 ||

                    (g_7000015C = g_7000015C * 0x41c64e6d + 0x3039,

                    (g_7000015C >> 0x10) % 100 < 10)))) {

                  lVar18 = lVar4;

                  piVar15 = piVar13;

                }

              }

            }

          }

          uVar14 = uVar14 + 1;

        } while (uVar14 < 0x10);

        if (piVar15 != (int *)0x0) {

          uVar6 = PS2_ADDR(func_0033B730((unsigned char **)(piVar15)));

          lVar4 = 0;

          uVar16 = 0xfff;

          uVar14 = func_00215450();

          uVar12 = 0;

          if ((uVar14 & 0xff) != 0) {

            do {

              lVar7 = PS2_ADDR(func_00215460(uVar12 & 0xff));

              func_00215520((unsigned char *)PS2_PTR(lVar7),(short unsigned int *)(auStack_4));

              lVar8 = func_001F17B0(auStack_4,uVar17 & 0xff);

              if (lVar8 != 0) {

                (*(u8 *)((u8 *)zb_8 + 0)) = (u8)

                           ((int)((float)*(u8 *)PS2_PTR(((int)lVar7 + 2)) * 1000.0f + 500.0f) / 5000);

                (*(u32 *)((u8 *)zb_8 + 1)) = (u8)

                           ((int)((float)*(u8 *)PS2_PTR(((int)lVar7 + 3)) * 1000.0f + 500.0f) / 5000);

                lVar8 = func_001F17B0((unsigned char *)(((void *)((u8 *)zb_8 + 0))),uVar17 & 0xff);

                if (lVar8 != 0) {

                  uVar2 = func_0018F6F0((short unsigned int *)PS2_PTR(uVar6),(short unsigned int *)(auStack_4),0);

                  if (uVar2 < uVar16) {

                    lVar4 = lVar7;

                    uVar16 = uVar2;

                  }

                }

              }

              uVar12 = uVar12 + 1;

            } while (uVar12 < (uVar14 & 0xff));

          }

          if (lVar4 != 0) {

            func_00215520((unsigned char *)PS2_PTR(lVar4),(short unsigned int *)(auStack_4));

            func_0033E400((unsigned char **)(piVar15),lVar18,PS2_ADDR(auStack_4));

            uVar3 = func_0033E460();

            *(u32 *)(iStack_20 + 0x16c34) = uVar3;

          }

        }

      }

      uVar17 = uVar17 + 1;

      iStack_20 = iStack_20 + 4;

    } while (uVar17 < uVar1);

  }

  return;

}



/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */



/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */

