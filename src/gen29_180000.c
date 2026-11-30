/*
 * gen29_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
int func_00174020();
int func_00175A60();
int func_00177530();
int func_0017AFA0();
int func_0017BB10();
int func_001829E0();
int func_0018D500();
void func_001AD0F0(float, int);
int func_001C2270();
int func_001C28E0();
int func_001C2D30();
int func_001C3250();
int func_001C4050(float, float, int, int, float *, int, int);
int func_001C4200(float, float, int, int, int, int, int);
int func_001C43A0();
int func_001C45E0();
int func_001C5640();
int func_001C5A00();
int func_001EB2E0();
int func_001EF6B0();
int func_001F3360();
int func_001F34F0();
int func_00206080();
int func_00206290();
void func_0020EFF0(float, u8 *);
int func_00219B20();
int func_00219BE0();
void *func_0021A630();
int func_00229FA0();
int func_0022A000();
int func_0022A1F0();
int func_0022B800();
int func_0022CD40();
int func_0022CD70();
int func_0022CDA0();
int func_0022CE30();
int func_0022F120();
int func_00237D00();
int func_00238AE0();
int func_00245ED0();
float func_00246E70(int, u8 *);
int func_002470E0();
void func_0024C240(float);
int func_00254080();
int func_002540A0();
int func_00254470();
void func_00254610(float, int);
int func_00254A60();
int func_00254C60();
int func_00257CD0();
int func_00258050();
int func_002580C0();
int func_00258310();
int func_002586E0();
int func_0025B880();
int func_0025C3C0();
int func_0025C850();
int func_002649C0();
int func_00266370();
int func_0028C4A0();
int func_0028CC20();
void func_0028EED0(float *out);
int func_00295070();
int func_0029C2D0();
int func_002A6A00();
int func_002A85C0();
int func_002A85F0();
int func_002AA7B0();
int func_002ABB40();
int func_002B4BA0();
int func_002C98E0();
int func_002CFA00();
int func_002CFF50();
int func_002CFF90();
int func_002D3490();
int func_002D37C0();
int func_002F00F0();
int func_002F04D0();
int func_002F7D90();
int func_00383360();
int func_0038DC80();
int func_0039D9D0();
int func_003BCAE0();
int func_003D4080();
int func_003E3770();
int func_001206B0(int param_1, int p1);
int func_001207E0();
void func_00120928(unsigned long long *param_1, int [16]);
int func_00120A40(int [16]);
int func_00120B78(int param_1, int [16], int param_3);
int func_0016D780(float param_1, float param_2, float *param_3, float *param_4);
void func_00173A70(void);
void func_001784E0(float param_1);
void func_001794D0(u32 *param_1, u32 *param_2);
void func_0017AA80(u8 *param_1, int param_2);
void func_0017CCE0(int *param_1);
int func_0017DC50(int param_1, int param_2);
int func_0017E1A0(int *param_1, int param_2, float *param_3);
void func_0017EAE0(u8 *param_1, int *param_2, int param_3, int param_4);
void func_001809C0(u8 *param_1);
int func_00181020(u8 *param_1);
void func_001823A0(u8 *param_1);
void func_001882F0(u16 *param_1);
void func_0018AF30(void);
int func_0018D180(u8 *param_1, int param_2);
void func_0018D2E0(u8 *param_1, int param_2);
int func_00191570(int param_1, int param_2, int param_3);
int func_00191DE0(int param_1, int param_2, int param_3);
int func_001924E0(int param_1, int param_2, int param_3);
int func_001929D0(int param_1, int param_2, int param_3);
void func_001BB7F0(int param_1);
void func_001C2540(float param_1, u8 *param_2, u8 *param_3, int param_4, float *param_5, int param_6);
void func_001C46F0(u8 *param_1, float *param_2);
void func_001C5E20(u8 *param_1, u8 *param_2);
int func_001D77F0(void);
void func_001DF5E0(u8 *param_1);
void func_001EB630(u8 *param_1);
void func_001EB970(u8 *param_1);
void func_001EBFC0(u8 *param_1, int param_2);
int func_001ED580(int param_1);
int func_001EDB50(u8 *param_1);
void func_001EE570(int param_1);
void func_001EE9C0(u8 *param_1, int param_2);
int func_001EF900(u8 *param_1, u8 *param_2);
void func_00203C70(u8 *param_1);
int func_002054C0(int param_1, u8 *param_2, u8 *param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_00207930(u8 *param_1);
void func_0021A4A0(void);
void func_002281B0(int *param_1, int param_2);
int func_00228580(int param_1, int param_2);
void func_0022A010(u32 *param_1, int *param_2, int param_3);
void func_0022A780(int param_1, int param_2);
int func_0022A9D0(int *param_1, u32 *param_2, short *param_3, int param_4);
int func_0022C370(u8 *param_1, u8 *param_2, float *param_3, int param_4);
int func_0022D2E0(int param_1, int param_2);
int func_0022D600(u8 *param_1, int param_2);
int func_00238710(u8 *param_1);
void func_0023E1D0(int param_1, u8 *param_2, int param_3, u16 *param_4);
int func_00240E70(u8 *param_1, int param_2, int param_3, int param_4);
u8 *func_00244BE0(int param_1);
void func_00244D20(u8 *param_1, u8 *param_2);
void func_002481C0(u8 *param_1, int param_2, int param_3);
void func_0024D3A0(int param_1, u8 *param_2);
void func_0024F6B0(int param_1, int param_2, int param_3);
int func_00255620(u8 *param_1);
int func_00258AC0(u8 *param_1);
int func_00259740(u8 *param_1);
void func_00261470(u8 *param_1, u8 *param_2);
void func_002641B0(int param_1, int param_2);
void func_00267D10(int param_1);
void func_002688F0(int param_1);
void func_0027E220(int param_1, int param_2);
void func_0027F6F0(void);
void func_00286230(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_0028D0D0(void);
void func_00290F90(int *param_1);
int func_00291F10(u8 *param_1, float *param_2);
void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);
void func_00299B90(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13);
void func_0029A540(int p0, int p1, int p2, int p3);
void func_0029A8F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_0029CC70(int param_1);
void func_0029D430(int p0, int p1, int p2, int p3, int p4, int p5);
void func_0029EC70(u8 *param_1);
void func_002AA1E0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int *param_7, int param_8, int param_9);
void func_002AA8D0(int param_1, int param_2, int *param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
void func_002AB0E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int *param_8, int param_9, int param_10);
void func_002AB4E0(int param_1, int param_2, int param_3, int param_4, int param_5, int *param_6, int param_7, int param_8);
void func_002AD0B0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_002B6340(int param_1, int param_2, int param_3, int param_4, int param_5, int p5);
void func_002B64D0(int param_1, int param_2, int param_3, int p3, int p4, int p5, int p6, int p7);
void func_002B6A30(int param_1, int param_2, int param_3, int p3, int p4, int p5, int p6, int p7);
int func_002B6F80(int param_1, int param_2);
int func_002B7200(int param_1);
int func_002B7320(int param_1, int param_2, int param_3, int param_4);
int func_002B7C30(int param_1);
int func_002BF230(int param_1);
int func_002BF3E0(u8 *param_1, int param_2);
int func_002C2340(u8 *param_1, int param_2);
void func_002C5C60(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002C8720(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int *param_7, int param_8);
void func_002C8AC0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_002C92A0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int *param_7, int param_8, int param_9);
void func_002CAE90(u8 *param_1, int *param_2);
void func_002CEF60(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
void func_002CF370(int param_1, u8 *param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
void func_002CF670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
void func_002CFFD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10, int param_11, int param_12);
void func_002D07E0(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6, int param_7, int param_8, u32 *param_9, int param_10);
void func_002D0F10(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002D37F0(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11);
void func_002D7230(float param_1, u8 *param_2, u8 *param_3);
void func_002E73B0(void);
void func_002E74E0(void);
void func_002E7AA0(int param_1);
void func_002EA600(u8 *param_1, int param_2, int param_3, int param_4);
void func_00320120(void);
void func_0033E470(void);
void func_0036C530(void);
void func_0036F9D0(int param_1, int param_2);
void func_0036FAE0(int param_1, int param_2);
void func_00370A00(void);
int func_0038A010(u8 *param_1, u32 *param_2, int *param_3, u32 *param_4);
void func_0038E020(void);
void func_0039DB70(void);
void func_003ABC80(void);
void func_003B8E00(void);
int func_003BB8E0(int param_1, int param_2);
void func_003BE110(void);
int func_003BF8F0(int param_1, int param_2);
void func_003D4500(int param_1, int param_2, int param_3, int param_4, int param_5, int p5, int p6, int p7);
void func_003D5080(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_003D5F60(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_003D6510(void);
void func_003D6F90(void);
void func_003E3520(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003EDF50(void);
void func_003EE4E0(void);

/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */

/* 0x00179320, 0x1AC bytes. */
void func_00179320(void)
{
    u8 * iVar1;
    u8 * iVar2;
    unsigned long long uVar3;

  
  iVar1 = func_00391250();
  iVar2 = func_003766C0();
  if (((*(u32 *)(g_00669DB8 + 0x0)) == 4) || ((*(u32 *)(g_00669DB8 + 0x0)) == 2)) {
    if ((*(u32 *)(g_00669DB8 + 0x0)) == 4) {
      if (*(int *)(iVar1 + 4) == 2) {
        g_0045D2C0 = 0x5b4bc0;
        func_0017AFA0();
      }
    }
    else if ((((*(u32 *)(g_00669DB8 + 0x0)) == 2) && (*(int *)(iVar2 + 0xb98) != 0)) &&
            (g_0045D2C0 = 0x5b4bc0, *(int *)(iVar2 + 0xb4) != 0)) {
      func_0017BB10();
    }
    func_0017AC50((unsigned char *)PS2_PTR(0x5b4bc0));
    if (g_0045CC80 == 0) {
      uVar3 = 2;
    }
    else {
      uVar3 = 0x8f;
    }
    func_00175A60(uVar3);
    if (g_0045CC80 != 0) {
      g_0045CC80 = g_0045CC80 + -1;
    }
    if ((*(u32 *)(g_00574E20 + 0xD8)) - 0x3dU < 3) {
      func_00167AB0((void *)PS2_PTR(0x574de0));
    }
    else {
      func_00166A00((void *)PS2_PTR(0x574de0));
    }
    func_001724C0();
    func_001688D0((void *)PS2_PTR(0x574de0));
    if ((long long)(*(char *)(g_00574E20 + 0x158)) << 0x3b < 0) {
      (*(u32 *)(g_00574E20 + 0x70)) = (*(u32 *)(g_00574E20 + 0x50));
      (*(u32 *)(g_00574E20 + 0x74)) = (*(u32 *)(g_00574E20 + 0x54));
      (*(u32 *)(g_00574E20 + 0x78)) = (*(u32 *)(g_00574E20 + 0x58));
      (*(u32 *)(g_00574E20 + 0x7C)) = (*(u32 *)(g_00574E20 + 0x5C));
      (*(u32 *)(g_00574E20 + 0x60)) = (*(u32 *)(g_00574E20 + 0x0));
      (*(u32 *)(g_00574E20 + 0x64)) = (*(u32 *)(g_00574E20 + 0x4));
      (*(u32 *)(g_00574E20 + 0x68)) = (*(u32 *)(g_00574E20 + 0x8));
      (*(u32 *)(g_00574E20 + 0x6C)) = (*(u32 *)(g_00574E20 + 0xC));
    }
  }
  return;
}
/* MISSING ['0x574e20', '0x574e24', '0x574e28', '0x574e2c', '0x574e70', '0x574e74', '0x574e78', '0x574e7c', '0x574e80', '0x574e84', '0x574e88', '0x574e8c', '0x574e90', '0x574e94', '0x574e98', '0x574e9c'] */

/* 0x0017E240, 0x114 bytes. */
int func_0017E240(int param_1, u32 *param_2, int param_3, int param_4, int param_5)
{
    int iStack_4;
    int iVar5;
    u32 * puVar4;
    u32 * puVar8;
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar6;
    u32 uVar7;

  
  uVar1 = *param_2;
  if (uVar1 < 0xa0) {
    if (param_5 == 0) {
      *param_2 = uVar1 + 1;
      puVar8 = param_2 + uVar1 * 0xc + 4;
      puVar4 = (u32 *)PS2_PTR(param_3);
      if (param_2[1] == 0) {
        param_2[1] = (u32)PS2_ADDR(puVar8);
        param_2[uVar1 * 0xc + 10] = 0;
        param_2[uVar1 * 0xc + 9] = param_4;
        param_2[uVar1 * 0xc + 8] = param_1;
        uVar2 = puVar4[1];
        uVar6 = puVar4[2];
        uVar7 = puVar4[3];
        *puVar8 = *puVar4;
        param_2[uVar1 * 0xc + 5] = uVar2;
        param_2[uVar1 * 0xc + 6] = uVar6;
        param_2[uVar1 * 0xc + 7] = uVar7;
        uVar3 = 1;
      }
      else {
        uVar2 = func_0017E1A0(&iStack_4,param_2[1],(float *)PS2_PTR(param_3));
        param_2[uVar1 * 0xc + 10] = uVar2;
        *(ps2ptr *)PS2_PTR((iStack_4 * 4 + uVar2 + 0x20)) = PS2_ADDR(puVar8);
        param_2[uVar1 * 0xc + 9] = param_4;
        param_2[uVar1 * 0xc + 8] = param_1;
        uVar2 = puVar4[1];
        uVar6 = puVar4[2];
        uVar7 = puVar4[3];
        *puVar8 = *puVar4;
        param_2[uVar1 * 0xc + 5] = uVar2;
        param_2[uVar1 * 0xc + 6] = uVar6;
        param_2[uVar1 * 0xc + 7] = uVar7;
        uVar3 = 1;
      }
    }
    else {
      iVar5 = 0;
      puVar4 = param_2;
      do {
        if (puVar4[0x784] == 0) {
          param_2[iVar5 + 0x784] = param_4;
          return 1;
        }
        iVar5 = iVar5 + 1;
        puVar4 = puVar4 + 1;
      } while (iVar5 < 8);
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

/* 0x0017E600, 0x4D4 bytes. */
void func_0017E600(int *param_1, u8 *param_2, int param_3, int param_4, int param_5)
{
    int bVar1;
    int bVar2;
    int bVar3;
    int bVar4;
    int iVar5;
    int iVar8;
    int iVar9;
    int uStack_4;
    int uStack_6;
    int uStack_8;
    int uVar10;
    u32 uVar11;
    unsigned long long uVar6;
    u32 uVar7;
    int unaff_s1_lo;

  
  bVar2 = *(u8 *)(((u8 *)param_1 + 0x79));
  iVar8 = PS2_ADDR(param_2);
  bVar3 = *(u8 *)((u8 *)PS2_PTR(iVar8) + 0x79);
  bVar4 = *(u8 *)((u8 *)PS2_PTR(iVar8) + 0x7c);
  uVar11 = param_1[0x20] & 0x30;
  if ((uVar11 != 0) &&
     (bVar1 = (param_1[0x20] & 0x10U) == 0, unaff_s1_lo = (u16)bVar1,
     *(u32 *)PS2_PTR(((u32)bVar1 * 0x48 + 0x669dec)) < 9999)) {
    func_0019EBA0(unaff_s1_lo,param_3);
    uVar6 = func_001ECB20(PS2_ADDR(param_2),param_4);
    func_0019CD70(unaff_s1_lo,uVar6,0);
  }
  uVar7 = param_1[0x18] + param_3;
  if (9999 < uVar7) {
    uVar7 = 9999;
  }
  param_1[0x18] = uVar7;
  if (*(u32 *)((u8 *)PS2_PTR(iVar8) + 0x10) < 0x47) {
    if (param_4 == 0) {
      iVar9 = param_3 * -2;
    }
    else {
      iVar9 = (param_3 + -1) * -2 + -4;
    }
    func_0033BDC0((unsigned char **)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(iVar8) + 0x10) * 0x68 + 0x6a1d58),iVar9);
  }
  if (param_4 != 0) {
    if ((param_1[0x20] & 8U) == 0) {
      if (*param_1 == 0) {
        uVar10 = (u16)((int)PS2_ADDR((param_1 + -0x1a4e5c)) / 0x88);
      }
      else {
        uVar10 = (u16)((*param_1 + -0x693970) / 0x88);
      }
    }
    else {
      uVar10 = (u16)((int)PS2_ADDR((param_1 + -0x1a4e5c)) / 0x88);
    }
    *(u16 *)((u8 *)PS2_PTR(iVar8) + 0x4a) = uVar10;
    if ((*(u32 *)((u8 *)PS2_PTR(iVar8) + 0x80) & 0x30) == 0) {
      if (bVar4 < 4) {
        func_0033D920(param_2,1,1);
      }
      else if (bVar4 < 5) {
        uStack_6 = (u16)bVar2;
        uStack_8 = 3;
        uStack_4 = (u16)((iVar8 + -0x693970) / 0x88);
        func_0023EB40((short int *)(&uStack_8),3,0);
      }
    }
    else {
      (*(u32 *)(g_00669F60 + 0x0)) = (*(u32 *)(g_00669F60 + 0x0)) | 0x4000000;
      if ((*(u32 *)((u8 *)PS2_PTR(iVar8) + 0x80) & 0x10) == 0) {
        (*(u32 *)(g_00669F60 + 0x10)) = 2;
      }
      else {
        (*(u32 *)(g_00669F60 + 0x10)) = 1;
      }
      func_0017DE70(0x20);
    }
    if (bVar4 < 5) {
      uStack_4 = 0;
      uStack_6 = (u16)bVar3;
      uStack_8 = 5;
      func_0023EB40((short int *)(&uStack_8),1,0);
    }
  }
  if ((param_5 != 0) && ((u32)param_1[4] < 0x47)) {
    iVar8 = param_1[4] * 0x68;
    if (((*(u32 *)PS2_PTR((*(int *)(g_006A1D58 + iVar8) + 0x80)) & 0x30) == 0) ||
       ((param_1[0x20] & 0x30U) != 0)) {
      iVar9 = *(int *)(g_006A1DAC + iVar8);
      if (9999 < (u32)(iVar9 + param_3)) {
        param_3 = 9999 - iVar9;
      }
      uVar7 = iVar9 + param_3;
      if (9999 < uVar7) {
        uVar7 = 9999;
      }
      *(u32 *)(g_006A1DAC + iVar8) = uVar7;
      iVar5 = *(int *)(g_006A1D58 + iVar8);
      if (0x31 < (u32)(iVar9 % 0x32 + param_3)) {
        if ((iVar5 != 0) && ((*(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80) & 0x400) != 0)) {
          uStack_8 = 9;
          uVar10 = (u16)*(u32 *)(g_006A1DAC + iVar8);
          uStack_6 = (u16)((iVar5 + -0x693970) / 0x88);
          uStack_4 = uVar10;
          func_0023EB40((short int *)(&uStack_8),1,0);
          if ((uVar11 != 0) && (99 < (u32)(iVar9 % 100 + param_3))) {
            uStack_8 = 10;
            uStack_6 = unaff_s1_lo;
            uStack_4 = uVar10;
            func_0023EB40((short int *)(&uStack_8),2,0);
            uStack_8 = 0xb;
            func_0023EB40((short int *)(&uStack_8),2,1);
          }
        }
        if ((u32)(iVar9 % 1000 + param_3) < 1000) {
          iVar8 = 10;
        }
        else {
          iVar8 = 0x14;
        }
        iVar9 = func_001F0FC0((unsigned char *)PS2_PTR(iVar5));
        func_0033BE80(bVar2,0,iVar8 * iVar9);
      }
    }
  }
  return;
}

/* MISSING ['0x73dc64', '0x73dc70', '0x73dc74', '0x73dc80', '0x73dc84', '0x73def4', '0x73df00', '0x73df04', '0x73df10', '0x73df14'] */

/* 0x001C53F0, 0x250 bytes. */
void func_001C53F0(u8 *param_1, u8 *param_2, int param_3)
{
    float afStack_10[4];
    int bVar3;
    int bVar4;
    int bVar5;
    int bVar6;
    float fVar7;
    int iVar1;
    int iVar2;
    int in_v1_lo;

  
  bVar3 = ((g_004260E0 + 0x70))[*(int *)(param_1 + 0x27c)];
  iVar2 = (int)*(float *)(param_1 + 0x298) % (int)(u32)bVar3;
  iVar1 = (int)*(float *)(param_1 + 0x298) / (int)(u32)bVar3;
  if ((param_3 & 0x4000000) == 0) {
    afStack_10[0] = (float)iVar2 / (float)bVar3;
    fVar7 = (float)(u8)((g_004260E0 + 0x0))[*(int *)(param_1 + 0x27c)];
    afStack_10[1] = (float)iVar1 / fVar7;
    afStack_10[2] = (float)(iVar2 + 1) / (float)bVar3;
    afStack_10[3] = (float)(iVar1 + 1) / fVar7;
  }
  else {
    afStack_10[0] = (float)(iVar2 + 1) / (float)bVar3;
    fVar7 = (float)(u8)((g_004260E0 + 0x0))[*(int *)(param_1 + 0x27c)];
    afStack_10[1] = (float)iVar1 / fVar7;
    afStack_10[2] = (float)iVar2 / (float)bVar3;
    afStack_10[3] = (float)(iVar1 + 1) / fVar7;
  }
  if ((param_3 & 0x70000000) == 0) {
    in_v1_lo = 0;
  }
  else if ((param_3 & 0x10000000) == 0) {
    if ((param_3 & 0x20000000) == 0) {
      if ((param_3 & 0x40000000) != 0) {
        in_v1_lo = 0xc;
      }
    }
    else {
      in_v1_lo = 8;
    }
  }
  else {
    in_v1_lo = 4;
  }
  bVar3 = ((g_00425E90 + 0x1))[in_v1_lo];
  bVar4 = ((g_00425E90 + 0x11))[in_v1_lo];
  fVar7 = afStack_10[(u8)((g_00425E90 + 0x10))[in_v1_lo]];
  *(float *)(param_2 + 0x10) = afStack_10[(u8)((g_00425E90 + 0x0))[in_v1_lo]];
  *(float *)(param_2 + 0x14) = fVar7;
  bVar5 = *(u8 *)(g_00425EA2 + in_v1_lo);
  fVar7 = afStack_10[bVar4];
  bVar4 = *(u8 *)(g_00425E92 + in_v1_lo);
  *(float *)(param_2 + 0x40) = afStack_10[bVar3];
  bVar3 = *(u8 *)(g_00425E93 + in_v1_lo);
  *(float *)(param_2 + 0x44) = fVar7;
  bVar6 = *(u8 *)(g_00425EA3 + in_v1_lo);
  fVar7 = afStack_10[bVar5];
  *(float *)(param_2 + 0x70) = afStack_10[bVar4];
  *(float *)(param_2 + 0x74) = fVar7;
  fVar7 = afStack_10[bVar6];
  *(float *)(param_2 + 0xa0) = afStack_10[bVar3];
  *(float *)(param_2 + 0xa4) = fVar7;
  return;
}

/* 0x001ED310, 0x26C bytes. */
int func_001ED310(int param_1, int param_2)
{
    int bVar2;
    int iVar7;
    int in_t1_lo;
    int * piVar4;
    int * piVar5;
    u32 uVar1;
    u32 uVar3;
    u32 uVar6;

  
  piVar5 = (int *)PS2_PTR((param_2 * 0x68 + 0x6a1d58));
  if (*(char *)((u8 *)PS2_PTR(param_1) + 0x7a) == '\x02') {
    uVar6 = 0;
    piVar4 = piVar5;
    do {
      iVar7 = *piVar4;
      if (iVar7 != 0) {
        uVar3 = *(u32 *)((u8 *)PS2_PTR(iVar7) + 0x80);
        bVar2 = false;
        if (((uVar3 & 1) != 0) && ((uVar3 & 0x8c40002) == 0)) {
          bVar2 = true;
        }
        if (bVar2) {
          if (*(int *)((u8 *)PS2_PTR(param_1) + 0x18) == iVar7) {
            return 1;
          }
          if (((*(u32 *)((u8 *)PS2_PTR(param_1) + 0x80) & 0x20000) != 0) && ((uVar3 & 0x30) != 0)) {
            in_t1_lo = *(int *)((u8 *)PS2_PTR(iVar7) + 0x14) * 0xc0 + 0x6a3a30;
            for (iVar7 = *(int *)((u8 *)PS2_PTR(param_1) + 0x14) * 0xc0 + 0x6a3a30; iVar7 != 0;
                iVar7 = *(int *)((u8 *)PS2_PTR(iVar7) + 4)) {
              if (*(int *)((u8 *)PS2_PTR(iVar7) + 8) == in_t1_lo) {
                return 1;
              }
            }
          }
        }
      }
      uVar6 = uVar6 + 1;
      piVar4 = piVar4 + 1;
    } while (uVar6 < 0xd);
  }
  uVar6 = *(u32 *)((u8 *)PS2_PTR(param_1) + 0x80) & 0x30;
  if (uVar6 != 0) {
    in_t1_lo = *(int *)((u8 *)PS2_PTR(param_1) + 0x14) * 0xc0 + 0x6a3a30;
  }
  uVar3 = 0;
  do {
    iVar7 = *piVar5;
    if (iVar7 != 0) {
      uVar1 = *(u32 *)((u8 *)PS2_PTR(iVar7) + 0x80);
      bVar2 = false;
      if (((uVar1 & 1) != 0) && ((uVar1 & 0x8c40002) == 0)) {
        bVar2 = true;
      }
      if ((bVar2) && (*(char *)((u8 *)PS2_PTR(iVar7) + 0x7a) == '\x02')) {
        if (*(int *)((u8 *)PS2_PTR(iVar7) + 0x18) == param_1) {
          return 1;
        }
        if ((uVar6 != 0) && ((uVar1 & 0x20000) != 0)) {
          for (iVar7 = *(int *)((u8 *)PS2_PTR(iVar7) + 0x14) * 0xc0 + 0x6a3a30; iVar7 != 0;
              iVar7 = *(int *)((u8 *)PS2_PTR(iVar7) + 4)) {
            if (*(int *)((u8 *)PS2_PTR(iVar7) + 8) == in_t1_lo) {
              return 1;
            }
          }
        }
      }
    }
    uVar3 = uVar3 + 1;
    piVar5 = piVar5 + 1;
  } while (uVar3 < 0xd);
  return 0;
}

/* MISSING ['0x669f8c', '0x6aa5dc'] */

/* 0x002450D0, 0x290 bytes. */
int func_002450D0(u8 *param_1)
{
    int bVar1;
    int bVar7;
    int iVar10;
    int iVar6;
    u8 * iVar8;
    int iVar9;
    u32 in_f21;
    u16 * puVar5;
    int uVar2;
    int uVar3;
    int uVar4;
    u32 unaff_f20;
    int unaff_s2_lo;
    unsigned long long unaff_s3;

  
  iVar8 = param_1;
  uVar2 = *(u8 *)(iVar8 + 0x156);
  uVar3 = *(u8 *)(iVar8 + 0x154);
  bVar7 = *(u8 *)(iVar8 + 0x14e);
  iVar9 = *(int *)PS2_PTR((*(short *)(iVar8 + 0x178) * 0xc0 + 0x6a3a98));
  if ((0x88 < bVar7) && (bVar7 < 0x8f)) {
    bVar7 = *(u8 *)(iVar8 + 0x15b);
  }
  if (*(u8 *)((u8 *)PS2_PTR(iVar9) + 6) < 0x1c) {
    uVar4 = 0;
  }
  else {
    iVar6 = PS2_ADDR(func_0035DD10(bVar7));
    puVar5 = (u16 *)func_00338410((iVar6 + -0x6a1d58) / 0x68);
    uVar4 = func_002F6980(*puVar5);
  }
  bVar1 = -1 < (long long)*(char *)(iVar8 + 0x19c) << 0x38;
  if (bVar1) {
    func_002A6D20(*(u8 *)(iVar8 + 0x14e),0x231);
  }
  else {
    unaff_s3 = (unsigned long long)*(u8 *)(iVar8 + 0x15a);
    in_f21 = *(u32 *)(iVar8 + 0x160);
    unaff_s2_lo = *(u8 *)(iVar8 + 0x15b);
    unaff_f20 = *(u32 *)(iVar8 + 0x164);
  }
  func_00166160(param_1);
  func_001656E0(param_1,*(u8 *)((u8 *)PS2_PTR(iVar9) + 6),*(u8 *)((u8 *)PS2_PTR(iVar9) + 7),
               *(u8 *)((u8 *)PS2_PTR(iVar9) + 9),uVar2,uVar3,uVar4,0);
  func_00164DA0(param_1,1);
  if (!bVar1) {
    *(u8 *)(iVar8 + 0x19c) = *(u8 *)(iVar8 + 0x19c) & 0x7f | 0x80;
    *(u32 *)(iVar8 + 0x160) = in_f21;
    *(u32 *)(iVar8 + 0x164) = unaff_f20;
    *(char *)(iVar8 + 0x15a) = (char)unaff_s3;
    *(u8 *)(iVar8 + 0x15b) = unaff_s2_lo;
    func_00253CB0(param_1,unaff_s3);
  }
  *(u8 *)(iVar8 + 0x19e) = *(u8 *)(iVar8 + 0x19e) & 0xfb;
  func_00253C70(param_1);
  if (-1 < (long long)*(char *)(iVar8 + 0x19c) << 0x38) {
    iVar9 = 0;
    do {
      iVar6 = (iVar9 + (u32)*(u8 *)(iVar8 + 0x14e) * 3 + 0x89) * 0x630;
      iVar10 = iVar6 + 0x574de0;
      if ((iVar10 != 0) && ((long long)*(char *)(g_00574F78 + iVar6) << 0x3e < 0)) {
        func_002450D0((u8 *)PS2_PTR(iVar10));
        func_0015FB50((void *)PS2_PTR(iVar10),0xf);
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < 3);
  }
  return 0xf;
}

/* 0x00247530, 0x274 bytes. */
void func_00247530(u8 *param_1, int param_2, int param_3, int param_4)
{
    int bVar1;
    int bVar3;
    int bVar4;
    int bVar5;
    unsigned long long extraout_a1;
    unsigned long long extraout_t0;
    long long extraout_t1;
    u8 * iVar13;
    long long lVar12;
    long long lVar9;
    int sVar7;
    unsigned long long uVar10;
    u32 uVar11;
    int uVar2;
    int uVar6;
    u32 uVar8;

  
  uVar2 = *(u16 *)(param_1 + 0x54);
  bVar5 = func_001FF100(uVar2,0xc);
  uVar8 = func_001FF100(uVar2,0xb);
  lVar12 = 0;
  uVar8 = *(u32 *)((g_00412C60 + 0x0) + (uVar8 & 0xff) * 4);
  bVar3 = false;
  if (((*(u8 *)(param_1 + 0x69) & 1) == 0) &&
     ((((uVar8 & 1) == 0 || ((uVar8 & 0x10) != 0)) || (sVar7 = func_00245F90(PS2_ADDR(param_1)), sVar7 != 0))))
  {
    iVar13 = (u8 *)PS2_PTR((int)param_3);
    if (param_3 == 0) {
      lVar12 = 1;
    }
    else {
      if (*(int *)(iVar13 + 0x118) == 0x3c) {
        if (*(int *)(iVar13 + 0x28c) == 0) {
          return;
        }
        bVar1 = *(u8 *)PS2_PTR((*(int *)(iVar13 + 0x28c) + 0x14e));
        bVar4 = true;
      }
      else {
        bVar1 = *(u8 *)(iVar13 + 0x14e);
        bVar4 = false;
      }
      uVar11 = (u32)bVar1;
      if (uVar11 < 2) {
        if (bVar4) {
          uVar11 = bVar1 + 2;
        }
        func_00245F20(uVar11,param_1);
        lVar9 = func_00245ED0(extraout_t0,param_1);
        if (lVar9 != 0) {
          return;
        }
        if (extraout_t1 != 0) {
          if (bVar5 < 2) {
            uVar10 = func_00245F90(PS2_ADDR(param_1));
            uVar10 = uVar10 & 0xffff;
          }
          else {
            uVar10 = ((int (*)())((u8 *)PS2_PTR(((ps2ptr *)g_004106C0)[param_4])))(bVar5,param_3);
          }
          lVar12 = func_00245FC0(param_1,uVar10);
          if (lVar12 == 0) {
            uVar6 = func_001FF100(uVar2,0xd);
            uVar11 = func_00245F90(PS2_ADDR(param_1));
            bVar3 = (unsigned long long)(long long)(int)((uVar11 & 0xffff) << 1) <= (extraout_a1 & 0xffff);
          }
        }
      }
      else {
        lVar12 = 1;
      }
    }
    if ((uVar8 & 2) != 0) {
      func_00246470(uVar2,param_2);
    }
    if ((uVar8 & 4) != 0) {
      func_00246570(uVar2,param_2);
    }
    if (lVar12 == 0) {
      if (((uVar8 & 0x4000) != 0) && (bVar3)) {
        func_00246E70(PS2_ADDR(param_1),(u8 *)PS2_PTR(param_2));
      }
      if ((uVar8 & 8) != 0) {
        func_00246710(PS2_ADDR(param_1));
      }
    }
    else {
      func_002470E0(param_1,param_3,param_2);
    }
  }
  return;
}

/* MISSING ['0x669de8', '0x669e30'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */

/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */

/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */

/* MISSING ['0x4120c0', '0x4120c4', '0x4120c8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */

/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */

/* 0x002D15C0, 0x11C bytes. */
void func_002D15C0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int cVar1;
    int unaff_s0_lo;

  
  func_002D0F10(param_1, param_2, param_3, param_4, param_5, param_6);
  cVar1 = '\x02';
  if (param_6 != 2) {
    if (param_6 == 1) {
      cVar1 = '\0';
    }
    else {
      cVar1 = '\x01';
      if (param_6 != 0) goto LAB_002d1630;
    }
  }
  unaff_s0_lo = cVar1;
LAB_002d1630:
  if (unaff_s0_lo == '\x02') {
    func_002D67E0(0x20,param_1 + 0x78,param_2 + 5,0,param_5,0x80);
  }
  else if (unaff_s0_lo == '\x01') {
    func_002D67E0(0x1f,param_1 + 0x78,param_2 + 5,0,param_5,0x80);
  }
  else if (unaff_s0_lo == '\0') {
    func_002D67E0(0x1e,param_1 + 0x7c,param_2 + 5,0,param_5,0x80);
  }
  return;
}

/* 0x002D16E0, 0x11C bytes. */
void func_002D16E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int cVar1;
    int unaff_s0_lo;

  
  func_002D0F10(param_1, param_2, param_3, param_4, param_5, param_6);
  cVar1 = '\x02';
  if (param_6 != 2) {
    if (param_6 == 1) {
      cVar1 = '\0';
    }
    else {
      cVar1 = '\x01';
      if (param_6 != 0) goto LAB_002d1750;
    }
  }
  unaff_s0_lo = cVar1;
LAB_002d1750:
  if (unaff_s0_lo == '\x02') {
    func_002D67E0(0x20,param_1 + 0x76,param_2 + 6,0,param_5,0x80);
  }
  else if (unaff_s0_lo == '\x01') {
    func_002D67E0(0x1f,param_1 + 0x76,param_2 + 6,0,param_5,0x80);
  }
  else if (unaff_s0_lo == '\0') {
    func_002D67E0(0x1e,param_1 + 0x7a,param_2 + 6,0,param_5,0x80);
  }
  return;
}

/* MISSING ['0x428206', '0x428256', '0x4282f6', '0x4422d8', '0x4422dc', '0x4423a4', '0x4423cc', '0x44241c'] */

/* 0x002D8480, 0x2A4 bytes. */
void func_002D8480(u8 *param_1)
{
    int iVar3;
    u8 * iVar4;
    u8 * puVar1;
    u8 * puVar2;

  
  iVar4 = param_1;
  if (*(int *)(iVar4 + 0x6c) == 3) {
    if ((*(u32 *)(g_0045D5EC + 0x0)) == 0) {
      puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C124));
    }
    else {
      puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C1DC));
    }
    func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)),PS2_PTR(0x4426b0),puVar1);
    func_002D82C0(PS2_ADDR(param_1),0);
  }
  else if (*(int *)(iVar4 + 0x6c) == 2) {
    if (*(int *)(iVar4 + 0x2c) == 2) {
      *(u32 *)(iVar4 + 0x70) = 4;
    }
    else {
      if (*(int *)(iVar4 + 0x2c) == 1) {
        if ((*(u32 *)(g_0045D5EC + 0x0)) == 0) {
          puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C144));
        }
        else {
          puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C1FC));
        }
        func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)),PS2_PTR(0x4426b0),puVar1);
      }
      else {
        if ((*(u32 *)(g_0045D5EC + 0x0)) == 0) {
          puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C140));
        }
        else {
          puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C1F8));
        }
        func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)),PS2_PTR(0x4426b0),puVar1);
      }
      func_002D82C0(PS2_ADDR(param_1),0);
    }
  }
  else if (*(int *)(iVar4 + 0x2c) == 2) {
    *(u32 *)(iVar4 + 0x10) = 4;
  }
  else if (*(int *)(iVar4 + 0x2c) == 1) {
    if ((*(u32 *)(g_0045D5EC + 0x0)) == 0) {
      puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C184));
      puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C15C));
    }
    else {
      puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C23C));
      puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C214));
    }
    func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)),PS2_PTR(0x4426b8),puVar2,puVar1);
    func_002D82C0(PS2_ADDR(param_1),1);
    *(u32 *)(iVar4 + 0x14) = 4;
    *(u32 *)(iVar4 + 0x18) = 9;
  }
  else {
    iVar3 = func_0022DBB0();
    if (*(int *)(iVar3 * 4 + iVar4 + 0x20) == 0) {
      if ((*(u32 *)(g_0045D5EC + 0x0)) == 0) {
        puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C17C));
        puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C158));
      }
      else {
        puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C234));
        puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C210));
      }
      func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)),PS2_PTR(0x4426b8),puVar2,puVar1);
      func_002D82C0(PS2_ADDR(param_1),1);
      *(u32 *)(iVar4 + 0x14) = 3;
      *(u32 *)(iVar4 + 0x18) = 8;
      *(u32 *)(iVar4 + 0x34) = 1;
    }
    else {
      if ((*(u32 *)(g_0045D5EC + 0x0)) == 0) {
        puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C180));
        puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C15C));
      }
      else {
        puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C238));
        puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C214));
      }
      func_001204B0(PS2_PTR(*(u32 *)(iVar4 + 0x24)),PS2_PTR(0x4426b8),puVar2,puVar1);
      func_002D82C0(PS2_ADDR(param_1),1);
      *(u32 *)(iVar4 + 0x14) = 4;
      *(u32 *)(iVar4 + 0x18) = 8;
    }
  }
  return;
}
/* MISSING ['0x45d5ec'] */

/* 0x003646A0, 0x21C bytes. */
int func_003646A0(u32 *param_1, int param_2)
{
    unsigned long long extraout_a0;
    unsigned long long extraout_a0_00;
    long long extraout_a1;
    unsigned long long extraout_a1_00;
    unsigned long long extraout_a2;
    unsigned long long extraout_a2_00;
    unsigned long long extraout_a2_01;
    int extraout_t1_lo;
    int extraout_t2_lo;
    int extraout_t2_lo_00;
    int extraout_t3_lo;
    int iVar1;
    long long lVar4;
    u32 * puVar7;
    unsigned long long uVar2;
    unsigned long long uVar3;
    unsigned long long uVar5;
    unsigned long long uVar6;

  
  if ((param_1 == (u32 *)0x0) || (param_2 == 0)) {
    uVar2 = 10;
  }
  else {
    uVar3 = func_003645B0(0);
    func_00364510(uVar3);
    uVar2 = 10;
    if (param_2 != 0) {
      puVar7 = param_1;
      do {
        lVar4 = func_00364510(*puVar7);
        uVar2 = extraout_a2;
        if ((lVar4 == extraout_a1) &&
           ((9 < extraout_a2 ||
            (g_7000015C = g_7000015C * 0x41c64e6d + 0x3039, (g_7000015C >> 0x10) % 100 < 0x32)
            ))) {
          uVar2 = extraout_a0;
        }
        puVar7 = (u32 *)PS2_PTR((extraout_t1_lo + 4));
      } while (extraout_t2_lo + 1U < param_2);
    }
    if ((9 < uVar2) ||
       (g_7000015C = g_7000015C * 0x41c64e6d + 0x3039, 0x3b < (g_7000015C >> 0x10) % 100)) {
      uVar5 = func_00364510(0);
      uVar2 = extraout_a2_00;
      if (param_2 != 0) {
        puVar7 = param_1;
        do {
          uVar6 = func_00364510(*puVar7);
          uVar2 = extraout_a2_01;
          if ((extraout_a1_00 < uVar6) && (uVar6 <= uVar5)) {
            if (uVar6 == uVar5) {
              g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
              if (0x31 < (g_7000015C >> 0x10) % 100) goto LAB_00364838;
            }
            uVar2 = extraout_a0_00;
            uVar5 = uVar6;
          }
LAB_00364838:
          puVar7 = (u32 *)PS2_PTR((extraout_t3_lo + 4));
        } while (extraout_t2_lo_00 + 1U < param_2);
      }
      if (9 < uVar2) {
        if (param_2 == 0) {
          iVar1 = 0;
        }
        else {
          g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
          iVar1 = (int)(g_7000015C >> 0x10) % (int)param_2 << 2;
        }
        uVar2 = (unsigned long long)*(int *)(((u8 *)param_1 + iVar1));
      }
    }
  }
  return uVar2;
}

/* 0x0038FDD0, 0x918 bytes. */
void func_0038FDD0(void)
{
    u8 * iVar1;
    int iVar3;
    long long lVar9;
    int * piVar2;
    int uVar10;
    int uVar11;
    unsigned long long uVar4;
    unsigned long long uVar5;
    unsigned long long uVar6;
    unsigned long long uVar7;
    unsigned long long uVar8;
    unsigned long long unaff_s4;

  
  iVar1 = func_00390940();
  piVar2 = (int *)PS2_PTR(func_0038FB10());
  if (((*(u8 *)(g_0050074C + 0x18)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0x19)) & 1) != 1) {
    uVar10 = 0;
  }
  else {
    uVar10 = (*(u16 *)(g_0050074C + 0x0));
  }
  if (((*(u8 *)(g_0050074C + 0x18)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0x19)) & 1) != 1) {
    uVar11 = 0;
  }
  else {
    uVar11 = (*(u16 *)(g_0050074C + 0x2));
  }
  iVar3 = *(int *)(iVar1 + 0x8e6c);
  if (iVar3 == 4) {
    if ((uVar10 & 0x40) != 0) {
      func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);
      func_00362590(piVar2[6]);
      func_0038D2B0();
      func_00390950();
      return;
    }
    if ((uVar10 & 0x10) != 0) {
      func_0023AD10(2,0,0x2cdc,0x2cdc,0x1000);
      *(u32 *)(iVar1 + 0x8e6c) = 3;
      func_00376100(2,0xffffffffffffffff,0xffffffffffffffff);
      return;
    }
    if ((uVar11 & 0x8000) != 0) {
      if (piVar2[6] != 0) {
        func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
        piVar2[6] = piVar2[6] + -1;
        return;
      }
      if ((uVar10 & 0x8000) == 0) {
        return;
      }
      func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
      piVar2[6] = 4;
      return;
    }
    if ((uVar11 & 0x2000) == 0) {
      return;
    }
    if ((u32)piVar2[6] < 4) {
      func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
      piVar2[6] = piVar2[6] + 1;
      return;
    }
    if ((uVar10 & 0x2000) == 0) {
      return;
    }
    func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
    piVar2[6] = 0;
    return;
  }
  if (iVar3 != 3) {
    if (iVar3 != 2) {
      return;
    }
    func_0038FB30();
    if ((uVar10 & 0x40) != 0) {
      func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);
      piVar2[0x26] = 4;
      func_003B27E0();
      iVar3 = piVar2[*piVar2 + 7];
      func_00362390(iVar3);
      uVar4 = func_0038D0A0(iVar3,0);
      uVar5 = func_0038D0A0(iVar3,0);
      uVar6 = func_0038D0A0(iVar3,1);
      uVar7 = func_0038D0A0(iVar3,1);
      func_00362690(uVar4,uVar5,uVar6,uVar7);
      *(u32 *)(iVar1 + 0x8e6c) = 3;
      piVar2[5] = 0;
      func_003623B0();
      uVar8 = func_003623B0();
      if (uVar8 < 0x19) {
        unaff_s4 = 0;
      }
      else {
        lVar9 = func_003623B0();
        if (lVar9 == 0x19) {
          unaff_s4 = 2;
        }
        else {
          lVar9 = func_003623B0();
          if (lVar9 == 0x1a) {
            unaff_s4 = 4;
          }
          else {
            lVar9 = func_003623B0();
            if (lVar9 == 0x1b) {
              unaff_s4 = 6;
            }
            else {
              lVar9 = func_003623B0();
              if (lVar9 == 0x1c) {
                unaff_s4 = 8;
              }
              else {
                lVar9 = func_003623B0();
                if (lVar9 == 0x1d) {
                  unaff_s4 = 10;
                }
              }
            }
          }
        }
      }
      piVar2[0x54] = (int)unaff_s4;
      func_00383D70(iVar1 + 0x8e84);
      func_00376100(2,0xffffffffffffffff,0xffffffffffffffff);
      return;
    }
    if ((uVar10 & 0x10) != 0) {
      *(u32 *)(iVar1 + 0x8e6c) = 1;
      func_0023AD10(2,0,0x2cdc,0x2cdc,0x1000);
      func_0017DF10();
      if ((0x17 < (*(u32 *)(g_0045D89C + 0x0))) && (0x17 < (*(u32 *)(g_0045D89C + 0x4)))) {
        (*(u32 *)(g_0045D89C + 0x0)) = 1;
      }
      func_001B8F60(0,6,8);
      return;
    }
    if ((uVar11 & 0x4000) != 0) {
      func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
      iVar3 = func_0038FAC0(*piVar2 + 1);
      *piVar2 = iVar3;
      piVar2[0x26] = 1;
      iVar3 = func_0038FAC0(*piVar2 + -1);
      piVar2[1] = piVar2[iVar3 + 7];
      iVar3 = func_0038FAC0(*piVar2);
      piVar2[2] = piVar2[iVar3 + 7];
      iVar3 = func_0038FAC0(*piVar2 + 1);
      piVar2[3] = piVar2[iVar3 + 7];
      iVar3 = func_0038FAC0(*piVar2 + 2);
      piVar2[4] = piVar2[iVar3 + 7];
      func_003B27E0();
      func_003A80F0(piVar2[*piVar2 + 7],1);
      func_00383D70(iVar1 + 0x8e84);
      func_003B3470();
      return;
    }
    if ((uVar11 & 0x1000) == 0) {
      return;
    }
    func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
    iVar3 = func_0038FAC0(*piVar2 + -1);
    *piVar2 = iVar3;
    piVar2[0x26] = 2;
    iVar3 = func_0038FAC0(*piVar2 + -1);
    piVar2[1] = piVar2[iVar3 + 7];
    iVar3 = func_0038FAC0(*piVar2);
    piVar2[2] = piVar2[iVar3 + 7];
    iVar3 = func_0038FAC0(*piVar2 + 1);
    piVar2[3] = piVar2[iVar3 + 7];
    iVar3 = func_0038FAC0(*piVar2 + 2);
    piVar2[4] = piVar2[iVar3 + 7];
    func_003B27E0();
    func_003A80F0(piVar2[*piVar2 + 7],1);
    func_00383D70(iVar1 + 0x8e84);
    func_003B3470();
    return;
  }
  if ((uVar10 & 0x40) != 0) {
    func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);
    if (piVar2[5] == 0) {
      lVar9 = func_003623B0();
      if (lVar9 == 0x1d) {
        unaff_s4 = 0xe;
      }
      else if (lVar9 == 0x1c) {
        unaff_s4 = 0xc;
      }
      else if (lVar9 == 0x1b) {
        unaff_s4 = 10;
      }
      else if (lVar9 == 0x1a) {
        unaff_s4 = 8;
      }
      else if (lVar9 == 0x19) {
        unaff_s4 = 6;
      }
      else {
        unaff_s4 = 2;
      }
    }
    else if (piVar2[5] == 1) {
      lVar9 = func_003623B0();
      if (lVar9 == 0x1d) {
        unaff_s4 = 0xf;
      }
      else if (lVar9 == 0x1c) {
        unaff_s4 = 0xd;
      }
      else if (lVar9 == 0x1b) {
        unaff_s4 = 0xb;
      }
      else if (lVar9 == 0x1a) {
        unaff_s4 = 9;
      }
      else if (lVar9 == 0x19) {
        unaff_s4 = 7;
      }
      else {
        unaff_s4 = 4;
      }
    }
    func_00362550(unaff_s4);
    func_003BD160();
    *(u32 *)(iVar1 + 0x8e6c) = 4;
    func_00376100(1,0xffffffffffffffff,0xffffffffffffffff);
    return;
  }
  if ((uVar10 & 0x10) != 0) {
    func_0023AD10(2,0,0x2cdc,0x2cdc,0x1000);
    *(u32 *)(iVar1 + 0x8e6c) = 2;
    piVar2[0x26] = 3;
    func_003B27E0();
    func_00376100(9,0xffffffffffffffff,0xffffffffffffffff);
    func_003B3470();
    return;
  }
  if ((uVar10 & 0x4000) != 0) {
    func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
    if (piVar2[5] == 0) {
      piVar2[5] = 1;
      return;
    }
    piVar2[5] = 0;
    return;
  }
  if ((uVar11 & 0x4000) != 0) {
    if (piVar2[5] == 0) {
      func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
      piVar2[5] = piVar2[5] + 1;
      return;
    }
    return;
  }
  if ((uVar10 & 0x1000) != 0) {
    func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
    if (piVar2[5] == 0) {
      piVar2[5] = 1;
      return;
    }
    piVar2[5] = piVar2[5] + -1;
    return;
  }
  if ((uVar11 & 0x1000) == 0) {
    return;
  }
  if (piVar2[5] == 0) {
    return;
  }
  func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
  piVar2[5] = piVar2[5] + -1;
  return;
}

/* 0x00391FA0, 0x38C bytes. */
void func_00391FA0(void)
{
    int bVar1;
    int bVar2;
    int bVar3;
    int bVar4;
    int iVar7;
    long long lVar6;
    u32 * puVar5;
    int unaff_s4_lo;

  
  bVar2 = true;
  bVar4 = false;
  puVar5 = (u32 *)func_00391250();
  lVar6 = func_0035DE00(puVar5[0x25]);
  if ((lVar6 == 2) || (lVar6 == 0)) {
    unaff_s4_lo = 4;
  }
  else {
    if (lVar6 != 1) {
      *(u8 *)(((u8 *)puVar5 + 0x1c6)) = 0;
      goto LAB_00392010;
    }
    unaff_s4_lo = 8;
  }
  *(u8 *)(((u8 *)puVar5 + 0x1c6)) = 0;
LAB_00392010:
  iVar7 = puVar5[0x25];
  if (((iVar7 == 0x31) || (iVar7 == 0x30)) || (iVar7 == 0x2e)) {
    *(u8 *)(puVar5 + 0x72) = *(u8 *)(puVar5 + 0x72) & 0xfb | 4;
    bVar3 = false;
  }
  else if (iVar7 - 0x27U < 2) {
    bVar4 = true;
    *(u8 *)(puVar5 + 0x72) = *(u8 *)(puVar5 + 0x72) & 0xfb | 4;
    bVar3 = false;
  }
  else if (iVar7 == 0x2f) {
    bVar2 = false;
    *(u8 *)(puVar5 + 0x72) = *(u8 *)(puVar5 + 0x72) & 0xfb | 4;
    bVar3 = false;
  }
  else {
    bVar3 = bVar2;
    if (((((iVar7 == 0x2c) || (iVar7 == 0x2d)) ||
         ((iVar7 == 0x22 || ((iVar7 == 0x23 || (iVar7 == 0x24)))))) || (iVar7 == 0x25)) ||
       ((iVar7 == 0x26 || (iVar7 == 0x2b)))) {
      *(u8 *)(puVar5 + 0x72) = *(u8 *)(puVar5 + 0x72) & 0xfb | 4;
    }
    else {
      *(u8 *)(puVar5 + 0x72) = *(u8 *)(puVar5 + 0x72) & 0xfb;
    }
  }
  iVar7 = 0;
  do {
    bVar1 = true;
    if ((iVar7 < 1) || (3 < iVar7)) {
      if (((int)puVar5[0x25] < 0) || (0x21 < (int)puVar5[0x25])) {
        if ((long long)*(char *)(puVar5 + 0x72) << 0x3d < 0) {
          if (bVar3) {
            if ((iVar7 < 5) || (0xb < iVar7)) {
              if (0xd < iVar7) {
                bVar1 = false;
              }
            }
            else {
              bVar1 = false;
            }
          }
          else if (bVar4) {
            if (3 < iVar7) {
              bVar1 = false;
            }
          }
          else if (4 < iVar7) {
            bVar1 = false;
          }
        }
        else if ((iVar7 < 4) || (0xb < iVar7)) {
          if (0xd < iVar7) {
            bVar1 = false;
          }
        }
        else {
          bVar1 = iVar7 + -4 < unaff_s4_lo;
        }
      }
      else if ((3 < iVar7) && (iVar7 < 0xc)) {
        bVar1 = iVar7 + -4 < unaff_s4_lo;
      }
    }
    else if ((bVar4) && (iVar7 == 1)) {
      bVar1 = false;
    }
    else if ((bVar2) || (iVar7 != 1)) {
      if ((!bVar4) && (iVar7 - 2U < 2)) {
        bVar1 = false;
      }
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      puVar5[*(u8 *)(((u8 *)puVar5 + 0x1c6)) + 0x61] = iVar7;
      *(char *)(((u8 *)puVar5 + 0x1c6)) = *(char *)(((u8 *)puVar5 + 0x1c6)) + '\x01';
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0x10);
  puVar5[4] = 0;
  *(u16 *)(((u8 *)puVar5 + 0x9a)) = 0;
  *(u16 *)(puVar5 + 0x26) = 0;
  puVar5[9] = 0;
  puVar5[0x60] = 0;
  puVar5[3] = 0;
  *(u16 *)(puVar5 + 0x53) = 0;
  *(u16 *)(((u8 *)puVar5 + 0x14e)) = 0;
  *puVar5 = 0;
  return;
}

/* 0x0039C490, 0xA4 bytes. */
void func_0039C490(int param_1)
{
    unsigned long long uVar1;
    unsigned long long unaff_s0;

  
  switch(param_1) {
  case 0:
    unaff_s0 = 0xffffffffffffffff;
    break;
  case 1:
    unaff_s0 = 0x15d;
    break;
  case 2:
    unaff_s0 = 0x15e;
    break;
  case 3:
    unaff_s0 = 0x15f;
    break;
  case 4:
    unaff_s0 = 0x160;
    break;
  case 5:
    unaff_s0 = 0x16c;
    break;
  case 6:
    unaff_s0 = 0x161;
    break;
  case 7:
    unaff_s0 = 0x162;
    break;
  case 8:
    unaff_s0 = 0x16e;
    break;
  case 9:
    unaff_s0 = 0x163;
  }
  uVar1 = func_003760C0();
  func_00376100(uVar1,10,unaff_s0);
  return;
}

/* 0x003A53D0, 0xCC bytes. Clears the 0x48-byte record `p` and fills it from entry `k`
 * (0x0039EE80-0x0039EF60), then marks its 0x35 flags (0x003A0C10). */
void func_003A53D0(u8 *p, u8 k)
{
    int i;

    func_00118850(p, 0x48);
    *(u32 *)p = 0;
    *(u16 *)(p + 6) = func_0039EE80(k);
    *(u16 *)(p + 8) = func_0039EEA0(k);
    p[0xA] = func_0039EEC0(k);
    p[0xB] = func_0039EEE0(k);
    p[0xC] = func_0039EF00(k);
    p[0xD] = func_0039EF20(k);
    p[0xE] = func_0039EF40(k);
    p[0xF] = func_0039EF60(k);
    p[0x10] = 0;
    p[0x11] = 0;
    for (i = 0; i < 0x35; i++)
        func_003A0C10(p, i, 1);
}

/* 0x003AB200, 0x2EC bytes. */
int func_003AB200(int param_1, int param_2)
{
    int extraout_a0_lo;
    long long extraout_a1;
    long long extraout_a1_00;
    int extraout_t0_lo;
    int extraout_t0_lo_00;
    long long extraout_t1;
    int extraout_t1_lo;
    int iVar1;
    long long lVar4;
    long long lVar6;
    long long lVar7;
    long long lVar8;
    u32 uVar2;
    u32 uVar3;
    unsigned long long uVar5;

  
  func_0036B330();
  lVar4 = func_003ABAB0(param_1);
  iVar1 = PS2_ADDR(func_0021A630());
  uVar5 = func_003625B0();
  iVar1 = func_003AAF80(*(u32 *)((u8 *)PS2_PTR(iVar1) + 0x1654),uVar5,param_1);
  lVar6 = 0;
  lVar7 = 0;
  g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
  lVar8 = (long long)(int)((g_7000015C >> 0x10) % 100);
  while ((lVar8 < lVar7 ||
         (uVar2 = func_003AB1E0(iVar1), (int)(extraout_t0_lo + (uVar2 & 0xff)) <= extraout_a1))) {
    uVar2 = func_003AB1E0(iVar1);
    lVar7 = (long long)(int)(extraout_t0_lo_00 + (uVar2 & 0xff));
    iVar1 = extraout_a0_lo + 7;
    lVar8 = extraout_a1_00;
    if (4 < extraout_t1_lo + 1) {
LAB_003ab2e0:
      if (lVar4 == 1) {
        lVar4 = 2;
      }
      iVar1 = (int)lVar4;
      g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
      if (lVar4 < 0) {
        iVar1 = iVar1 + 1;
      }
      if ((g_7000015C >> 0x10) % 100 < (u32)(iVar1 >> 1)) {
        lVar8 = (long long)((int)lVar6 + 1);
      }
      else {
        lVar8 = lVar6;
      }
      if (lVar8 < 4) {
        g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
        if ((g_7000015C >> 0x10) % 100 < (u32)(iVar1 >> 1)) {
          lVar6 = (long long)((int)lVar6 + 1);
        }
        iVar1 = (int)lVar6;
      }
      else {
        iVar1 = 4;
      }
      if (param_2 == 0xf) {
        g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
        uVar2 = iVar1 * 6 + (g_7000015C >> 0x10) % 6 + 0x15;
        if ((int)uVar2 < 0x16) {
          uVar3 = 0x15;
        }
        else {
          uVar3 = uVar2;
        }
        if ((int)uVar3 < 0x33) {
          if ((int)uVar2 < 0x16) {
            uVar2 = 0x15;
          }
        }
        else {
          uVar2 = 0x32;
        }
        uVar2 = uVar2 & 0xff;
      }
      else if (param_2 < 10) {
        g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
        uVar2 = iVar1 * 4 + (g_7000015C >> 0x10 & 3) + 1;
        if ((int)uVar2 < 2) {
          uVar3 = 1;
        }
        else {
          uVar3 = uVar2;
        }
        if ((int)uVar3 < 0x15) {
          if ((int)uVar2 < 2) {
            uVar2 = 1;
          }
        }
        else {
          uVar2 = 0x14;
        }
        uVar2 = uVar2 & 0xff;
      }
      else {
        uVar2 = 0;
      }
      return uVar2;
    }
  }
  lVar6 = extraout_t1;
  goto LAB_003ab2e0;
}

/* 0x003B8D70, 0x84 bytes. */
int func_003B8D70(int param_1, int param_2, int param_3)
{
    int cVar1;
    char * extraout_a3_lo;
    u8 * extraout_t0_lo;
    int extraout_t1_lo;
    int iVar2;

  
  iVar2 = PS2_ADDR(func_003B5E90());
  iVar2 = (int)param_1 * 8 + iVar2;
  *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x2c) = param_2;
  *(char *)((u8 *)PS2_PTR(iVar2) + 0x30) = (char)param_3;
  cVar1 = func_003B79D0(param_3);
  *extraout_a3_lo = cVar1;
  if ((0 < param_1) && (*extraout_a3_lo == -1)) {
    *extraout_a3_lo = *(char *)(extraout_t0_lo + extraout_t1_lo + 0x29);
  }
  return (int)param_1 + 1;
}

/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */

/* 0x003BD160, 0xAC bytes. */
void func_003BD160(void)
{
    int extraout_a3_lo;
    u8 * extraout_t0_lo;
    u8 * extraout_t0_lo_00;
    u8 * iVar2;
    int uVar1;

  
  iVar2 = func_003BCA80();
  uVar1 = func_003BCAE0(*(u32 *)(iVar2 + 0x150));
  *(u16 *)(extraout_t0_lo + 0x13c) = 0x10;
  *(u16 *)(extraout_t0_lo + 0x13e) = extraout_a3_lo;
  *(u16 *)(extraout_t0_lo + 0x140) = uVar1;
  *(u16 *)(extraout_t0_lo + 0x142) = 0x18;
  *(u16 *)(extraout_t0_lo + 0x144) = 0x10;
  *(u16 *)(extraout_t0_lo + 0x146) = extraout_a3_lo;
  *(u16 *)(extraout_t0_lo + 0x148) = uVar1;
  *(u16 *)(extraout_t0_lo + 0x14a) = 0x18;
  *(u8 *)(extraout_t0_lo + 0x14e) = 0;
  *(u8 *)(extraout_t0_lo + 0x14f) = 0;
  *(u8 *)(extraout_t0_lo + 0x14c) = 0x80;
  *(u8 *)(extraout_t0_lo + 0x14d) = 0x80;
  uVar1 = func_003BCAE0(*(u32 *)(extraout_t0_lo + 0x150));
  *(u16 *)(extraout_t0_lo_00 + 0x144) = 0x10;
  *(u16 *)(extraout_t0_lo_00 + 0x146) = 0x60;
  *(u16 *)(extraout_t0_lo_00 + 0x148) = uVar1;
  *(u16 *)(extraout_t0_lo_00 + 0x14a) = 0x18;
  *(u8 *)(extraout_t0_lo_00 + 0x14d) = 0x80;
  *(u8 *)(extraout_t0_lo_00 + 0x14e) = 0xf;
  return;
}

/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */

/* 0x003D96A0, 0x7F0 bytes. */
void func_003D96A0(int param_1, int param_2)
{
    int extraout_a1_lo;
    int extraout_a1_lo_00;
    int iVar10;
    int iVar4;
    int iVar7;
    int iVar8;
    int iVar9;
    long long lVar3;
    int * piVar1;
    int * piVar11;
    int * piVar5;
    int * piVar6;
    unsigned long long uVar2;

  
  piVar1 = (int *)func_003D9450();
  iVar4 = 0;
  piVar6 = piVar1;
  do {
    piVar6[0x1b] = 0;
    iVar4 = iVar4 + 5;
    piVar6[0x1c] = 0;
    piVar6[0x1d] = 0;
    piVar6[0x1e] = 0;
    piVar6[0x1f] = 0;
    piVar6 = piVar6 + 5;
  } while (iVar4 < 6);
  (piVar1 + iVar4)[0x1b] = 0;
  if (param_1 == 0) {
    iVar4 = 0;
    if (0 < piVar1[0x139a]) {
      piVar6 = piVar1;
      do {
        iVar9 = piVar1[0x16db];
        iVar10 = piVar6[0x11fb];
        iVar7 = 0;
        if (0 < iVar9) {
          piVar5 = piVar1;
          do {
            if (iVar10 == piVar5[0x153c]) break;
            iVar7 = iVar7 + 1;
            piVar5 = piVar5 + 1;
          } while (iVar7 < iVar9);
        }
        if (iVar9 <= iVar7) {
          if (iVar10 < 400) {
            uVar2 = func_002F27D0(iVar10);
            uVar2 = func_0037DAB0(uVar2);
            lVar3 = func_003D9490(iVar10);
            iVar9 = extraout_a1_lo;
            if (lVar3 != 0) {
              iVar9 = 6;
            }
          }
          else {
            iVar9 = 10;
          }
          iVar7 = (piVar1 + iVar9)[0x1b];
          (piVar1 + iVar9)[0x1b] = iVar7 + 1;
          (piVar1 + iVar9 * 0x19f)[iVar7 + 0x26] = iVar10;
        }
        iVar4 = iVar4 + 1;
        piVar6 = piVar6 + 1;
      } while (iVar4 < piVar1[0x139a]);
    }
  }
  else {
    iVar4 = 0;
    if (0 < piVar1[0x153b]) {
      piVar6 = piVar1;
      do {
        iVar9 = piVar1[0x16db];
        iVar10 = piVar6[0x139c];
        iVar7 = 0;
        if (0 < iVar9) {
          piVar5 = piVar1;
          do {
            if (iVar10 == piVar5[0x153c]) break;
            iVar7 = iVar7 + 1;
            piVar5 = piVar5 + 1;
          } while (iVar7 < iVar9);
        }
        if (iVar9 <= iVar7) {
          if (iVar10 < 400) {
            uVar2 = func_002F27D0(iVar10);
            iVar9 = func_0037DAB0(uVar2);
          }
          else {
            iVar9 = 10;
          }
          iVar7 = (piVar1 + iVar9)[0x1b];
          (piVar1 + iVar9)[0x1b] = iVar7 + 1;
          (piVar1 + iVar9 * 0x19f)[iVar7 + 0x26] = iVar10;
        }
        iVar4 = iVar4 + 1;
        piVar6 = piVar6 + 1;
      } while (iVar4 < piVar1[0x153b]);
    }
  }
  iVar4 = 0;
  if (0 < piVar1[0x187b]) {
    piVar6 = piVar1;
    do {
      iVar9 = piVar6[0x16dc];
      if (iVar9 < 400) {
        uVar2 = func_002F27D0(iVar9);
        iVar10 = func_0037DAB0(uVar2);
        lVar3 = func_003D9490(iVar9);
        if (lVar3 != 0) {
          iVar10 = 6;
        }
      }
      else {
        iVar10 = 10;
      }
      piVar5 = piVar1 + iVar10;
      iVar8 = 0;
      iVar7 = piVar5[0x1b];
      if (0 < iVar7) {
        piVar11 = piVar1 + iVar10 * 0x19f;
        do {
          if (iVar9 == piVar11[0x26]) break;
          iVar8 = iVar8 + 1;
          piVar11 = piVar11 + 1;
        } while (iVar8 < iVar7);
      }
      if (iVar7 <= iVar8) {
        iVar7 = piVar1[0x16db];
        iVar8 = 0;
        if (0 < iVar7) {
          piVar11 = piVar1;
          do {
            if (iVar9 == piVar11[0x153c]) break;
            iVar8 = iVar8 + 1;
            piVar11 = piVar11 + 1;
          } while (iVar8 < iVar7);
        }
        if (iVar7 <= iVar8) {
          iVar7 = piVar5[0x1b];
          piVar5[0x1b] = iVar7 + 1;
          (piVar1 + iVar10 * 0x19f)[iVar7 + 0x26] = iVar9;
        }
      }
      iVar4 = iVar4 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar4 < piVar1[0x187b]);
  }
  iVar4 = 0;
  do {
    func_003EF550(piVar1 + iVar4 * 0x19f + 0x26,(piVar1 + iVar4)[0x1b]);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 10);
  if (param_2 < 0x19f) {
    if (param_2 < 400) {
      uVar2 = func_002F27D0(param_2);
      uVar2 = func_0037DAB0(uVar2);
      lVar3 = func_003D9490(param_2);
      iVar4 = extraout_a1_lo_00;
      if (lVar3 != 0) {
        iVar4 = 6;
      }
    }
    else {
      iVar4 = 10;
    }
    piVar1[5] = iVar4;
    iVar9 = 0;
    if (0 < (piVar1 + iVar4)[0x1b]) {
      piVar6 = piVar1 + iVar4 * 0x19f;
      do {
        if (piVar6[0x26] == param_2) {
          piVar1[0x10] = iVar9;
          goto LAB_003d9ad4;
        }
        iVar9 = iVar9 + 1;
        piVar6 = piVar6 + 1;
      } while (iVar9 < (piVar1 + iVar4)[0x1b]);
      iVar4 = piVar1[5];
      goto LAB_003d9ad8;
    }
  }
  else {
    piVar1[5] = 0;
    if (piVar1[0x1b] < 1) {
      piVar1[0x10] = -1;
    }
    else {
      piVar1[0x10] = 0;
    }
  }
LAB_003d9ad4:
  iVar4 = piVar1[5];
LAB_003d9ad8:
  if (iVar4 + 4 < 0xb) {
    *piVar1 = iVar4;
    piVar1[1] = piVar1[5] + 1;
    piVar1[2] = piVar1[5] + 2;
    piVar1[3] = piVar1[5] + 3;
    piVar1[4] = piVar1[5] + 4;
  }
  else {
    iVar9 = iVar4 + -6;
    *piVar1 = iVar4 - iVar9;
    piVar1[1] = (piVar1[5] - iVar9) + 1;
    piVar1[2] = (piVar1[5] - iVar9) + 2;
    piVar1[3] = (piVar1[5] - iVar9) + 3;
    piVar1[4] = (piVar1[5] - iVar9) + 4;
  }
  iVar4 = piVar1[0x10];
  if (-1 < iVar4) {
    iVar9 = (piVar1 + piVar1[5])[0x1b];
    if (iVar4 + 9 < iVar9) {
      iVar4 = 0;
      piVar6 = piVar1;
      do {
        piVar6[6] = piVar1[0x10] + iVar4;
        piVar6[0x11] = (piVar1 + piVar1[5] * 0x19f)[piVar1[0x10] + iVar4 + 0x26];
        piVar6[7] = piVar1[0x10] + iVar4 + 1;
        piVar6[0x12] = (piVar1 + piVar1[5] * 0x19f)[piVar1[0x10] + iVar4 + 0x27];
        piVar6[8] = piVar1[0x10] + iVar4 + 2;
        piVar6[0x13] = (piVar1 + piVar1[5] * 0x19f)[piVar1[0x10] + iVar4 + 0x28];
        piVar6[9] = piVar1[0x10] + iVar4 + 3;
        piVar6[0x14] = (piVar1 + piVar1[5] * 0x19f)[piVar1[0x10] + iVar4 + 0x29];
        piVar6[10] = piVar1[0x10] + iVar4 + 4;
        iVar9 = piVar1[0x10] + iVar4;
        iVar4 = iVar4 + 5;
        piVar6[0x15] = (piVar1 + piVar1[5] * 0x19f)[iVar9 + 0x2a];
        piVar6 = piVar6 + 5;
      } while (iVar4 < 10);
    }
    else if (iVar9 < 10) {
      iVar4 = 0;
      if (0 < iVar9) {
        iVar9 = 0;
        piVar6 = piVar1;
        do {
          piVar6[6] = iVar4;
          iVar4 = iVar4 + 1;
          iVar10 = iVar9 + 0x98;
          iVar9 = iVar9 + 4;
          piVar6[0x11] = *(int *)(((u8 *)piVar1 + iVar10 + piVar1[5] * 0x67c));
          piVar6 = piVar6 + 1;
        } while (iVar4 < (piVar1 + piVar1[5])[0x1b]);
      }
    }
    else {
      iVar9 = (iVar4 + 10) - iVar9;
      iVar4 = 0;
      piVar6 = piVar1;
      do {
        piVar6[6] = iVar4 + (piVar1[0x10] - iVar9);
        piVar6[0x11] = (piVar1 + piVar1[5] * 0x19f)[iVar4 + (piVar1[0x10] - iVar9) + 0x26];
        piVar6[7] = iVar4 + 1 + (piVar1[0x10] - iVar9);
        piVar6[0x12] = (piVar1 + piVar1[5] * 0x19f)[iVar4 + (piVar1[0x10] - iVar9) + 0x27];
        piVar6[8] = iVar4 + 2 + (piVar1[0x10] - iVar9);
        piVar6[0x13] = (piVar1 + piVar1[5] * 0x19f)[iVar4 + (piVar1[0x10] - iVar9) + 0x28];
        piVar6[9] = iVar4 + 3 + (piVar1[0x10] - iVar9);
        piVar6[0x14] = (piVar1 + piVar1[5] * 0x19f)[iVar4 + (piVar1[0x10] - iVar9) + 0x29];
        piVar6[10] = iVar4 + 4 + (piVar1[0x10] - iVar9);
        iVar10 = iVar4 + (piVar1[0x10] - iVar9);
        iVar4 = iVar4 + 5;
        piVar6[0x15] = (piVar1 + piVar1[5] * 0x19f)[iVar10 + 0x2a];
        piVar6 = piVar6 + 5;
      } while (iVar4 < 10);
    }
  }
  return;
}

/* 0x003F0800, 0x200 bytes. */
void func_003F0800(u8 *param_1)
{
    int cVar1;
    int cVar2;
    u8 * iVar4;
    u8 * iVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    long long lVar3;
    int unaff_s3_lo;

  
  iVar8 = *(int *)(param_1 + 0x140) + -1;
  if (-1 < iVar8) {
    iVar9 = PS2_ADDR(param_1 + iVar8 * 4);
    iVar6 = PS2_ADDR(param_1 + iVar8 * 0x24);
    do {
      cVar1 = *(char *)((u8 *)PS2_PTR(iVar6) + 4);
      if ((cVar1 != '\x04') && (*(int *)((u8 *)PS2_PTR(iVar9) + 0x120) != 0)) {
        *(u8 *)((u8 *)PS2_PTR(iVar6) + 4) = 0;
        iVar7 = 0;
        if (0 < *(int *)(param_1 + 0x140)) {
          iVar5 = param_1;
          iVar4 = param_1;
          do {
            if (*(int *)(iVar5 + 0x120) != 0) break;
            cVar2 = *(char *)(iVar4 + 4);
            if (cVar2 != '\x04') {
              *(u8 *)(iVar4 + 4) = 0;
              unaff_s3_lo = cVar2;
            }
            lVar3 = func_0011EAE8(PS2_PTR(iVar6),PS2_PTR(iVar4),0x13);
            if ((lVar3 == 0) && (lVar3 = func_001207E0(PS2_PTR(iVar6 + 0x13),PS2_PTR(iVar4 + 0x13)), lVar3 == 0)) {
              *(u8 *)(iVar4 + 4) = 4;
            }
            if (*(char *)(iVar4 + 4) != '\x04') {
              *(char *)(iVar4 + 4) = unaff_s3_lo;
            }
            iVar7 = iVar7 + 1;
            iVar5 = iVar5 + 4;
            iVar4 = iVar4 + 0x24;
          } while (iVar7 < *(int *)(param_1 + 0x140));
        }
        *(char *)((u8 *)PS2_PTR(iVar6) + 4) = cVar1;
      }
      iVar8 = iVar8 + -1;
      iVar6 = iVar6 + -0x24;
      iVar9 = iVar9 + -4;
    } while (-1 < iVar8);
  }
  iVar8 = 0;
  do {
    iVar6 = PS2_ADDR(param_1 + iVar8 * 0x24);
    if (*(char *)((u8 *)PS2_PTR(iVar6) + 4) == '\x04') {
      func_00118AC0((unsigned int *)PS2_PTR(iVar6),param_1 + (iVar8 + 1) * 0x24,(7 - iVar8) * 0x24);
      func_00118AC0((unsigned int *)(param_1 + iVar8 * 4 + 0x120),param_1 + (iVar8 + 1) * 4 + 0x120,(7 - iVar8) * 4);
      iVar8 = iVar8 + -1;
      iVar6 = *(int *)(param_1 + 0x140) + -1;
      *(int *)(param_1 + 0x140) = iVar6;
      *(u32 *)(param_1 + iVar6 * 4 + 0x120) = 0;
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 8);
  return;
}
