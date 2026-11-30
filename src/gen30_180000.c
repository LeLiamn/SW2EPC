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
#include "sw2e_mem.h"
#include "sw2e_protos.h"

/* Ghidra's pseudo-operations, as C. */
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define CONCAT43(a, b) ((u32)(a) << 24 | ((u32)(b) & 0xFFFFFF))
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
int func_001207E0(int param_1, int [16]);
void func_00120928(unsigned long long *param_1, int [16]);
int func_00120A40(int [16]);
int func_00120B78(int param_1, int [16], int param_3);
int func_00120D38(char *param_1, char *param_2, u32 *param_3);
int func_0016D780(float param_1, float param_2, float *param_3, float *param_4);
void func_00173A70(void);
void func_001784E0(float param_1);
void func_001794D0(u32 *param_1, u32 *param_2);
void func_0017AA80(u8 *param_1, int param_2);
void func_0017CCE0(int *param_1);
int func_0017E1A0(int *param_1, int param_2, float *param_3);
void func_0017EAE0(u8 *param_1, int *param_2, int param_3, int param_4);
void func_001809C0(u8 *param_1);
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
void func_001EB630(u8 *param_1);
void func_001EB970(u8 *param_1);
void func_001EBFC0(u8 *param_1, int param_2);
int func_001ED580(int param_1);
int func_001EDB50(u8 *param_1);
void func_001EE570(int param_1);
void func_001EE9C0(u8 *param_1, int param_2);
int func_001EF900(u8 *param_1, u8 *param_2);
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
void func_002AA8D0(int param_1, int param_2, int *param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
void func_002AB0E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int *param_8, int param_9, int param_10);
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
void func_002C5C60(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002C8AC0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_002CAE90(u8 *param_1, int *param_2);
void func_002CEF60(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
void func_002CF370(int param_1, u8 *param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
void func_002CF670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
void func_002CFFD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10, int param_11, int param_12);
void func_002D07E0(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6, int param_7, int param_8, u32 *param_9, int param_10);
void func_002D37F0(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11);
void func_002D7230(float param_1, u8 *param_2, u8 *param_3);
void func_002E74E0(void);
void func_002EA600(u8 *param_1, int param_2, int param_3, int param_4);
void func_00320120(void);
void func_0033E470(void);
void func_0036F9D0(int param_1, int param_2);
void func_0036FAE0(int param_1, int param_2);
void func_00370A00(void);
int func_0038A010(u8 *param_1, u32 *param_2, int *param_3, u32 *param_4);
void func_0039DB70(void);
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
void func_003EE4E0(void);

/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */

/* MISSING ['0x574e20', '0x574e24', '0x574e28', '0x574e2c', '0x574e70', '0x574e74', '0x574e78', '0x574e7c', '0x574e80', '0x574e84', '0x574e88', '0x574e8c', '0x574e90', '0x574e94', '0x574e98', '0x574e9c'] */

/* 0x0017DC50, 0x8C bytes. */
int func_0017DC50(int param_1, int param_2)
{
    unsigned long long extraout_a0;
    long long extraout_a2;
    unsigned long long uVar1;

  
  uVar1 = func_0017DBC0(param_1);
  if (((long long)uVar1 < 0) || (0x69 < uVar1)) {
    uVar1 = extraout_a0;
  }
  else {
    uVar1 = (unsigned long long)(u8)((g_00424DD0 + 0x0))[((int)uVar1 + 0x69 + (int)extraout_a2) % 0x69];
    if ((0x1e < uVar1) && (uVar1 < 0x24)) {
      if (extraout_a2 < 0) {
        uVar1 = 0x1e;
      }
      if (0 < extraout_a2) {
        uVar1 = 0x25;
      }
    }
  }
  return uVar1;
}

/* 0x00181020, 0x180 bytes. */
int func_00181020(u8 *param_1)
{
    int bVar1;
    float fStack_10;
    float fStack_c;
    int iVar4;
    int sVar2;
    int uStack_4;
    int uStack_8;
    u32 uVar3;

  
  iVar4 = PS2_ADDR(param_1);
  if ((*(u32 *)((u8 *)PS2_PTR(iVar4) + 0x80) & 0x20000) == 0) {
    uVar3 = 0;
  }
  else {
    bVar1 = true;
    uStack_8 = CONCAT11((char)((int)*(float *)((u8 *)PS2_PTR(iVar4) + 0x3c) / 1000),
                        (char)((int)*(float *)((u8 *)PS2_PTR(iVar4) + 0x38) / 1000));
    sVar2 = uStack_8;
    for (iVar4 = *(int *)((u8 *)PS2_PTR(iVar4) + 0x14) * 0xc0 + 0x6a3a30; iVar4 != 0; iVar4 = *(int *)((u8 *)PS2_PTR(iVar4) + 4))
    {
      func_00191200(&fStack_10,(void *)PS2_PTR(*(int *)((u8 *)PS2_PTR(iVar4) + 0x14) + 0x40));
      uStack_4 = CONCAT11((char)((int)fStack_c / 1000),(char)((int)fStack_10 / 1000));
      if (uStack_4 != sVar2) {
        bVar1 = false;
        break;
      }
    }
    if (bVar1) {
      func_001B9A40(param_1);
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* MISSING ['0x73dc64', '0x73dc70', '0x73dc74', '0x73dc80', '0x73dc84', '0x73def4', '0x73df00', '0x73df04', '0x73df10', '0x73df14'] */

/* 0x001DF5E0, 0x2AC bytes. */
void func_001DF5E0(u8 *param_1)
{
    int bVar4;
    u8 * extraout_t3_lo;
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
        iVar7 = PS2_ADDR(extraout_t3_lo);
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
    func_002F04D0();
  }
  return;
}

/* MISSING ['0x669f8c', '0x6aa5dc'] */

/* 0x0022D600, 0x78 bytes. */
int func_0022D600(u8 *param_1, int param_2)
{
    u8 * extraout_a2_lo;
    int iVar1;
    u32 * puVar2;

  
  iVar1 = *(int *)(param_1 + 8);
  puVar2 = (u32 *)PS2_PTR((iVar1 * 0x14 + 0x74a140));
  if (param_2 == 0) {
    *puVar2 = *puVar2 & 0xfffff3ff;
  }
  else {
    func_0022D5D0(iVar1);
    func_0022D590(*(u32 *)(extraout_a2_lo + 8));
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

/* 0x002AB4E0, 0x334 bytes. */
void func_002AB4E0(int param_1, int param_2, int param_3, int param_4, int param_5, int *param_6, int param_7, int param_8)
{
    u8 auStack_10[16];
    int iVar1;
    int iVar4;
    int iVar5;
    long long lVar2;
    unsigned long long uVar3;
    u32 uVar6;

  
  iVar4 = *param_6;
  do {
    iVar4 = iVar4 / 10;
  } while (0 < iVar4);
  if (param_7 == 1) {
    func_002C8500(param_2,param_3,0,param_4,param_5,0x80,param_8);
    iVar4 = param_6[1];
  }
  else {
    func_002C80A0(param_2,param_3,0,param_4,param_5,0x80,param_8);
    iVar4 = *param_6;
    iVar1 = func_0029FB70();
    if ((iVar1 < iVar4) || (*(char *)PS2_PTR(((int)param_6 + 9)) == '\0')) {
      func_002C98E0(param_2,param_3,0,param_4,param_5,(int)0x464BF0 + -0x7d3c,0x4a,0x4a);
    }
    lVar2 = func_002A85C0(param_6[1]);
    if (4 < lVar2) {
      func_002C98E0(param_2,param_3,0,param_4,param_5,(int)0x464BF0 + -0x7d40,0,0x32);
      (*(u32 *)(g_0056CCA4 + 0x14)) = 3;
      (*(u32 *)(g_0056CCA4 + 0x10)) = 0x16;
    }
    iVar4 = param_6[1];
  }
  lVar2 = func_002A85C0(iVar4);
  if (lVar2 < 5) {
    uVar6 = 6;
  }
  else {
    uVar6 = 0x17;
  }
  iVar4 = (int)param_5 + -0x10;
  iVar1 = (int)param_2;
  if (iVar4 < 0) {
    iVar4 = (int)param_5 + -0xf;
  }
  iVar5 = (int)param_3;
  func_002AB450(iVar1 + 10,iVar5 + (iVar4 >> 1),param_6[1],param_8);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = uVar6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = uVar6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = uVar6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = uVar6;
  uVar3 = PS2_ADDR(func_002A85D0(param_6[1]));
  func_00146B40((const unsigned char *)PS2_PTR(uVar3),iVar1 + 0x1a,iVar5 + 3,0x7a,0x10,param_8,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  func_001204B0(auStack_10,PS2_PTR(0x441230),*param_6);
  func_002C5020(16.0f,(char *)(auStack_10),iVar1 + 0xda,iVar5 + 3,param_8,0,uVar6);
  func_002A85F0(0x18,iVar1 + 0xda,iVar5 + 3,0,param_8,0x80);
  if ((char)param_6[2] == '\x01') {
    func_001ABE40((unsigned char *)PS2_PTR(param_1),0x11,iVar1 + 0xe1,iVar5 + -5,0,0x20,0x20,0x80, param_8, 0);
  }
  lVar2 = func_002A85C0(param_6[1]);
  if (4 < lVar2) {
    (*(u32 *)(g_0056CCA4 + 0x14)) = 1;
  }
  return;
}

/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */

/* MISSING ['0x4120c0', '0x4120c4', '0x4120c8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */

/* 0x002C2340, 0x16C bytes. */
int func_002C2340(u8 *param_1, int param_2)
{
    int bVar1;
    int bVar2;
    long long lVar6;
    u8 * puVar4;
    int uVar3;
    u32 uVar5;
    unsigned long long uVar7;

  
  if ((*(u8 *)(param_1 + 0x69) & 7) == 0) {
    uVar3 = func_001FF100(*(u16 *)(param_1 + 0x54),10);
    lVar6 = PS2_ADDR(func_0027E5F0(uVar3));
    uVar7 = param_2 & 0xff;
    bVar1 = *(int *)PS2_PTR(((int)0x464BF0 + (u32)*(u8 *)(param_1 + 0x67) * 4 + -0x7cb8)) == 0;
    if ((uVar7 == 3) || (uVar7 == 1)) {
      bVar2 = false;
    }
    else if ((uVar7 == 2) || (uVar7 == 0)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (bVar2) {
      if (bVar1) {
        if ((lVar6 == 0) && (lVar6 = PS2_ADDR(func_0027E8C0(uVar3,param_2)), lVar6 != 0)) {
          puVar4 = (u8 *)func_0027F120(uVar3);
          *(u8 *)PS2_PTR(((int)lVar6 + 10)) = *puVar4;
          *(u8 *)PS2_PTR(((int)lVar6 + 0xb)) = 0;
        }
        if (lVar6 == 0) {
          return 0;
        }
        *(char *)PS2_PTR(((int)lVar6 + 0xb)) = *(char *)PS2_PTR(((int)lVar6 + 0xb)) + '\x01';
        *(u8 *)(param_1 + 0x67) = 1;
        return 1;
      }
    }
    else if (!bVar1) {
      if (lVar6 == 0) {
        return 0;
      }
      *(char *)PS2_PTR(((int)lVar6 + 0xb)) = *(char *)PS2_PTR(((int)lVar6 + 0xb)) + -1;
      *(u8 *)(param_1 + 0x67) = 0;
      return 1;
    }
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  return uVar5;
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

/* 0x002E73B0, 0x130 bytes. */
void func_002E73B0(void)
{
    u8 * iVar1;
    u8 * iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int * piVar2;

  
  iVar6 = 0;
  piVar2 = (int *)((int)0x464BF0 + -0x75c0);
  do {
    if (*piVar2 != 0) {
      iVar1 = (u8 *)PS2_PTR(*piVar2);
      iVar5 = 0;
      do {
        iVar4 = iVar5;
        iVar3 = iVar1;
        iVar5 = iVar4 + 8;
        *(int *)(iVar3 + 0x28) = iVar4 % 10;
        *(u32 *)(iVar3 + 0x2c) = 0xfffffffe;
        *(int *)(iVar3 + 0x58) = (iVar4 + 1) % 10;
        *(u32 *)(iVar3 + 0x5c) = 0xfffffffe;
        *(int *)(iVar3 + 0x88) = (iVar4 + 2) % 10;
        *(u32 *)(iVar3 + 0x8c) = 0xfffffffe;
        *(int *)(iVar3 + 0xb8) = (iVar4 + 3) % 10;
        *(u32 *)(iVar3 + 0xbc) = 0xfffffffe;
        *(int *)(iVar3 + 0xe8) = (iVar4 + 4) % 10;
        *(u32 *)(iVar3 + 0xec) = 0xfffffffe;
        *(int *)(iVar3 + 0x118) = (iVar4 + 5) % 10;
        *(u32 *)(iVar3 + 0x11c) = 0xfffffffe;
        *(int *)(iVar3 + 0x148) = (iVar4 + 6) % 10;
        *(u32 *)(iVar3 + 0x14c) = 0xfffffffe;
        *(int *)(iVar3 + 0x178) = (iVar4 + 7) % 10;
        *(u32 *)(iVar3 + 0x17c) = 0xfffffffe;
        iVar1 = iVar3 + 0x180;
      } while (iVar5 < 0x5c);
      *(int *)(iVar3 + 0x1a8) = iVar5 % 10;
      *(u32 *)(iVar3 + 0x1ac) = 0xfffffffe;
      *(int *)(iVar3 + 0x1d8) = (iVar4 + 9) % 10;
      *(u32 *)(iVar3 + 0x1dc) = 0xfffffffe;
      *(int *)(iVar3 + 0x208) = (iVar4 + 10) % 10;
      *(u32 *)(iVar3 + 0x20c) = 0xfffffffe;
      *(int *)(iVar3 + 0x238) = (iVar4 + 0xb) % 10;
      *(u32 *)(iVar3 + 0x23c) = 0xfffffffe;
    }
    iVar6 = iVar6 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar6 < 2);
  return;
}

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

/* 0x0034E760, 0x1B0 bytes. */
void func_0034E760(u8 *param_1)
{
    u32 auStack_84[5];
    u8 * iVar7;
    long long lVar2;
    long long lVar3;
    long long lVar4;
    u32 uStack_4c;
    u32 uStack_50;
    u32 uStack_5c;
    u32 uStack_60;
    u32 uStack_6c;
    u32 uStack_70;
    int uVar1;
    unsigned long long uVar5;
    u32 uVar6;
    unsigned long long unaff_s1;
    unsigned long long unaff_s2;
    unsigned long long unaff_s3;
    unsigned long long unaff_s4;

  
  uStack_50 = (u32)unaff_s4;
  uStack_4c = (u32)((unsigned long long)unaff_s4 >> 0x20);
  uStack_60 = (u32)unaff_s3;
  uStack_5c = (u32)((unsigned long long)unaff_s3 >> 0x20);
  uStack_70 = (u32)unaff_s2;
  uStack_6c = (u32)((unsigned long long)unaff_s2 >> 0x20);
  auStack_84[1] = (u32)unaff_s1;
  auStack_84[2] = (u32)((unsigned long long)unaff_s1 >> 0x20);
  lVar2 = func_0034B160(PS2_ADDR(param_1));
  lVar3 = func_0036D300();
  if ((lVar3 != 0) || (lVar2 != 0)) {
    iVar7 = param_1;
    if (*(char *)(iVar7 + 9) != '\0') {
      *(char *)(iVar7 + 9) = *(char *)(iVar7 + 9) + -1;
    }
    if (((*(char *)(iVar7 + 9) == '\0') ||
        (g_7000015C = g_7000015C * 0x41c64e6d + 0x3039, (g_7000015C >> 0x10) % 100 < 3)) &&
       (lVar3 = PS2_ADDR(func_0034DE70(param_1)), lVar3 != 0)) {
      uVar6 = 0;
      do {
        lVar4 = func_0036F290(lVar2,uVar6);
        if (lVar4 != 0) {
          uVar5 = func_0036DD30(lVar2,uVar6);
          lVar4 = ((int (*)())auStack_84[(int)uVar5])(lVar3);
          if (lVar4 != 0) {
            func_0034E130(uVar5,(unsigned char *)PS2_PTR(lVar3));
            uVar1 = func_0034B760();
            *(u8 *)(iVar7 + 9) = uVar1;
          }
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < 2);
    }
  }
  return;
}

/* 0x0036C530, 0x468 bytes. */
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
            if ((g_7000015C >> 0x10) % 10 < uVar7) {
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

/* 0x003ABC80, 0x588 bytes. */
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

/* 0x003EDF50, 0x21C bytes. */
void func_003EDF50(void)
{
    u8 auStack_70[112];
    u8 * iVar1;
    unsigned long long uVar2;
    unsigned long long uVar3;
    unsigned long long uVar4;

  
  iVar1 = (u8 *)(func_003EA000());
  uVar2 = func_003EA160();
  uVar3 = func_003EA0E0();
  uVar4 = func_003EAB60(uVar3,(int *)(auStack_70));
  func_0030CF90(0,0,*(u32 *)(iVar1 + 8));
  func_003EA850(0,1,uVar2,1000,(int)0x464BF0 + -0x7ad0,2);
  func_003EA850(0,2,uVar2,1000,(int)0x464BF0 + -0x7ad0,2);
  func_003EA820(0,3,uVar2,500);
  func_003EA820(0,4,uVar2,500);
  func_003EA820(0,5,uVar2,500);
  func_0030CF90(1,0,0x10);
  func_003EA880(1,1,(int *)(auStack_70),uVar4,1000,0x41d900,7);
  func_003EA880(1,2,(int *)(auStack_70),uVar4,1000,0x41d900,7);
  func_003EA880(1,3,(int *)(auStack_70),uVar4,500,0x41d900,7);
  func_003EA880(1,4,(int *)(auStack_70),uVar4,500,0x41d900,7);
  func_003EA880(1,5,(int *)(auStack_70),uVar4,500,0x41d900,7);
  func_003EA880(1,6,(int *)(auStack_70),uVar4,1000,0x41d900,7);
  func_003EA880(1,7,(int *)(auStack_70),uVar4,500,0x41d900,7);
  uVar2 = func_002F8E50(uVar2);
  func_00362990(0,uVar2);
  uVar2 = func_002F8E50(uVar3);
  func_00362990(1,uVar2);
  func_003EAA50(0xf);
  return;
}
