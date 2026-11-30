/*
 * gen31_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
#define CONCAT13(a, b) ((u32)(u8)(a) << 24 | ((u32)(b) & 0xFFFFFF))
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
int func_00291F10(u8 *param_1, float *param_2);
void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);
void func_00299B90(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13);
void func_0029A540(int p0, int p1, int p2, int p3);
void func_0029A8F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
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
int func_002B7C30(int param_1);
int func_002BF230(int param_1);
int func_002BF3E0(u8 *param_1, int param_2);
void func_002C5C60(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002C8AC0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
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

/* MISSING ['0x73dc64', '0x73dc70', '0x73dc74', '0x73dc80', '0x73dc84', '0x73def4', '0x73df00', '0x73df04', '0x73df10', '0x73df14'] */

/* MISSING ['0x669f8c', '0x6aa5dc'] */

/* 0x0021A4A0, 0x164 bytes. */
void func_0021A4A0(void)
{
    long long extraout_a1;
    int iVar1;
    u8 * iVar6;
    long long lVar3;
    long long lVar4;
    u32 * puVar2;
    u32 uVar5;

  
  puVar2 = (u32 *)PS2_PTR(g_70000158);
  lVar3 = (long long)(int)g_70000158;
  if (g_0045CDAC < 4) {
    (*(int *)PS2_PTR(g_70000158)) = 0x30000003;
    puVar2[1] = PS2_ADDR((g_0040DED0 + 0x0));
    puVar2[2] = 0x11000000;
    puVar2[3] = 0x50000003;
    puVar2[4] = 0x50000000;
    iVar6 = g_00740530;
    uVar5 = 0;
    puVar2[5] = PS2_ADDR((g_003FCAF0 + 0x0));
    puVar2[6] = 0x11000000;
    puVar2[7] = 0;
    puVar2[8] = 0x10000000;
    puVar2[9] = 0;
    puVar2[10] = 0;
    puVar2[0xb] = 0x14000000;
    lVar3 = (long long)(int)PS2_ADDR((puVar2 + 0xc));
    do {
      if (*(int *)(iVar6 + 0xc) != 0) {
        iVar1 = *(int *)(iVar6 + 0x48);
        if (iVar1 == 0) {
          lVar4 = func_00219B20(iVar6 + 0x90);
          lVar3 = extraout_a1;
        }
        else if ((g_0045D378 == 0) && ((long long)*(char *)((u8 *)PS2_PTR(iVar1) + 0x198) << 0x39 < 0)) {
          lVar4 = 1;
        }
        else {
          lVar4 = 1;
          if ((g_0045D378 != 1) || (-1 < (long long)*(char *)((u8 *)PS2_PTR(iVar1) + 0x198) << 0x38)) {
            lVar4 = 0;
          }
        }
        if (lVar4 == 0) {
          lVar3 = func_00219BE0(lVar3,iVar6);
        }
      }
      uVar5 = uVar5 + 1;
      iVar6 = iVar6 + 0x1d00;
    } while (uVar5 < 4);
  }
  g_70000158 = (int)lVar3;
  return;
}

/* MISSING ['0x669de8', '0x669e30'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* 0x00290F90, 0x22C bytes. */
void func_00290F90(int *param_1)
{
    u8 * iVar2;
    unsigned long long uVar1;

  
  uVar1 = PS2_ADDR(func_00105620());
  func_001055E0((unsigned char *)PS2_PTR(uVar1));
  iVar2 = (u8 *)PS2_PTR((int)uVar1);
  *(unsigned long long *)(iVar2 + 0x20) =
       (long long)(*param_1 * 0x10 + 0x7000) | (long long)(-0xe00 / g_70000154 + 0x8000) << 0x10 |
       0xfffe00000000;
  *(unsigned long long *)(iVar2 + 0x30) =
       (long long)(-0xe00 / g_70000154 + 0x8000) << 0x10 |
       (long long)((*param_1 + param_1[1]) * 0x10 + 0x7000) | 0xfffe00000000;
  *(unsigned long long *)(iVar2 + 0x40) =
       (long long)(*param_1 * 0x10 + 0x7000) | (long long)(0xe00 / g_70000154 + 0x8000) << 0x10 |
       0xfffe00000000;
  *(unsigned long long *)(iVar2 + 0x50) =
       (long long)(0xe00 / g_70000154 + 0x8000) << 0x10 |
       (long long)((*param_1 + param_1[1]) * 0x10 + 0x7000) | 0xfffe00000000;
  *(unsigned long long *)(iVar2 + 0x18) = (unsigned long long)(u32)param_1[2] | 0x3f80000000000000;
  *(unsigned long long *)(iVar2 + 0x28) = (unsigned long long)CONCAT13((char)param_1[3],(int)param_1[2]) | 0x3f80000000000000
  ;
  *(unsigned long long *)(iVar2 + 0x38) = (unsigned long long)(u32)param_1[2] | 0x3f80000000000000;
  *(unsigned long long *)(iVar2 + 0x48) = (unsigned long long)CONCAT13((char)param_1[3],(int)param_1[2]) | 0x3f80000000000000
  ;
  func_00105770((unsigned char *)PS2_PTR(uVar1));
  return;
}

/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */

/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */

/* 0x0029CC70, 0x234 bytes. */
void func_0029CC70(int param_1)
{
    int bVar1;
    int cVar2;
    int iVar4;
    u32 * puVar5;
    u32 uVar3;
    unsigned long long unaff_s2;

  
  uVar3 = func_002F41E0(param_1);
  if ((uVar3 & 0xff) >> 1 < 7) {
    uVar3 = func_002F41E0(param_1);
    uVar3 = (uVar3 & 0xff) >> 1;
  }
  else {
    uVar3 = 6;
  }
  cVar2 = func_0035DE00(param_1);
  (*(u32 *)(g_00772D54 + 0x0)) = 0;
  if (cVar2 == '\x02') {
    func_002D2A80(0,0,*(u8 *)(g_0044082E + uVar3),0,3,0x80);
    func_002D2160(0,0,0,0x80,uVar3);
    unaff_s2 = 3;
  }
  else if (cVar2 == '\0') {
    func_002D2A80(0,0,*(u8 *)(g_00440827 + uVar3),0,2,0x80);
    func_002D1C70(0,0,0,0x80,uVar3);
    unaff_s2 = 2;
  }
  else if (cVar2 == '\x01') {
    bVar1 = *(u8 *)(g_00440820 + uVar3);
    if (9 < bVar1) {
      func_002D2A80(0,0,bVar1,0,1,0x80);
    }
    else {
      func_002D2A80(0,0,bVar1,0,0,0x80);
    }
    unaff_s2 = (unsigned long long)(9 < bVar1);
    func_002D1800(0,0,0,0x80,uVar3);
  }
  iVar4 = 0;
  puVar5 = (u32 *)((g_004112D0 + 0x0) + (int)unaff_s2 * 0x20);
  do {
    func_002D67E0(iVar4 + 0x1a,*puVar5,puVar5[1],0,0,0x80);
    iVar4 = iVar4 + 1;
    puVar5 = puVar5 + 2;
  } while (iVar4 < 4);
  func_002D32B0(0,0,0x80,0,param_1,unaff_s2);
  func_002D15C0(0xe0,0x38,0,0x80,0,cVar2);
  return;
}

/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */

/* 0x002B7320, 0x878 bytes. */
int func_002B7320(int param_1, int param_2, int param_3, int param_4)
{
    int aiStack_18[4];
    int bVar1;
    u8 * iVar4;
    int iVar9;
    int * piVar10;
    u32 * puVar8;
    u32 uStack_30;
    u32 uStack_8;
    u32 uVar2;
    u32 uVar3;
    unsigned long long uVar5;
    unsigned long long uVar6;
    unsigned long long uVar7;
    unsigned long long unaff_s3;
    u32 unaff_s6_lo;

  
  aiStack_18[2] = (*(u32 *)(g_004120C0 + 0x0));
  aiStack_18[3] = (*(u32 *)(g_004120C0 + 0x4));
  uStack_8 = (*(u32 *)(g_004120C0 + 0x8));
  uVar3 = func_0035DE00(param_3);
  uVar3 = uVar3 & 0xff;
  (*(u32 *)(g_00799A68 + 0x0)) = 0;
  uVar2 = (u32)param_2;
  if (uVar3 == 2) {
    func_002D2A80(0,0x10,((g_004416B0 + 0xE))[uVar2 & 0xff],1,3,0x80);
    func_002D2160(0,0x10,1,0x80,param_2);
    unaff_s3 = 3;
    unaff_s6_lo = 2;
  }
  else if (uVar3 == 0) {
    func_002D2A80(0,0x10,((g_004416B0 + 0x7))[uVar2 & 0xff],1,2,0x80);
    func_002D1C70(0,0x10,1,0x80,param_2);
    unaff_s3 = 2;
    unaff_s6_lo = 1;
  }
  else if (uVar3 == 1) {
    bVar1 = ((g_004416B0 + 0x0))[uVar2 & 0xff];
    if (9 < bVar1) {
      func_002D2A80(0,0x10,bVar1,1,1,0x80);
    }
    else {
      func_002D2A80(0,0x10,bVar1,1,0,0x80);
    }
    unaff_s3 = (unsigned long long)(9 < bVar1);
    unaff_s6_lo = 0;
    func_002D1800(0,0x10,1,0x80,param_2);
  }
  iVar9 = 0;
  puVar8 = (u32 *)((g_00411FA0 + 0x0) + (int)unaff_s3 * 0x20);
  do {
    func_002D67E0(iVar9 + 0x1a,*puVar8,puVar8[1] + 0x10,0,2,0x80);
    iVar9 = iVar9 + 1;
    puVar8 = puVar8 + 2;
  } while (iVar9 < 4);
  uStack_30 = 0x18;
  uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f61);
  iVar9 = 0;
  piVar10 = aiStack_18;
  do {
    iVar4 = func_00105860(uVar5,0);
    *piVar10 = PS2_ADDR(iVar4);
    iVar9 = iVar9 + 1;
    *(unsigned long long *)(iVar4 + 0x18) = uVar5;
    piVar10 = piVar10 + 1;
  } while (iVar9 < 2);
  if (param_4 == 0) {
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x20)) = 0x3f80000080808080;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x28)) = 0x1d480008;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x38)) = 0x1d7805f8;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x30)) =
         (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007e00;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x40)) =
         (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00008400;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x20)) = 0x3f80000080808080;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x28)) = 0x1d480608;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x38)) = 0x1d780678;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x30)) =
         (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00008400;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x40)) =
         (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00009000;
  }
  else {
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x20)) = 0x3f80000080808080;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x28)) = 0x1d480008;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x38)) = 0x1d7805f8;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x30)) =
         (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00008100;
    *(unsigned long long *)PS2_PTR((aiStack_18[0] + 0x40)) =
         (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007b00;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x20)) = 0x3f80000080808080;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x28)) = 0x1d480608;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x38)) = 0x1d780678;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x30)) =
         (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007b00;
    *(unsigned long long *)PS2_PTR((aiStack_18[1] + 0x40)) =
         (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007000;
  }
  iVar9 = 0;
  piVar10 = aiStack_18;
  do {
    func_00105900((unsigned char *)PS2_PTR(*piVar10),2);
    iVar9 = iVar9 + 1;
    piVar10 = piVar10 + 1;
  } while (iVar9 < 2);
  uVar5 = PS2_ADDR(func_00105620());
  func_001055E0((unsigned char *)PS2_PTR(uVar5));
  iVar9 = (int)uVar5;
  if (param_4 == 0) {
    uVar7 = (unsigned long long)U24((g_004421E0 + 0x0) + (unaff_s6_lo & 0xff) * 4) | 0x3f80000033000000;
    uVar6 = (unsigned long long)U24((g_004421E0 + 0x0) + (unaff_s6_lo & 0xff) * 4) | 0x3f80000000000000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x18) = uVar7;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x28) = uVar6;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x38) = uVar7;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x48) = uVar6;
    uStack_30 = 0x158;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00009000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x30) = (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00008380;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x40) = (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00009000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x50) = (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00008380;
  }
  else {
    uVar7 = (unsigned long long)U24((g_004421E0 + 0x0) + (unaff_s6_lo & 0xff) * 4) | 0x3f80000033000000;
    uVar6 = (unsigned long long)U24((g_004421E0 + 0x0) + (unaff_s6_lo & 0xff) * 4) | 0x3f80000000000000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x18) = uVar7;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x28) = uVar6;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x38) = uVar7;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x48) = uVar6;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x20) = (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x30) = (long long)(-0xa30 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007c80;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x40) = (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x50) = (long long)(-0x6d0 / g_70000154 + 0x8000) << 0x10 | 0xfffe00007c80;
  }
  func_001056C0((unsigned char *)PS2_PTR(uVar5),2);
  if (param_4 == 0) {
    func_002C4E40(16.0f,(char *)PS2_PTR(param_1),0x1e8,0x39,0x7a,2,0,6);
  }
  else {
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    func_00146B40((const unsigned char *)PS2_PTR(param_1),0x18,0x39,0x7a,0x10,2,0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  }
  func_002D67E0(aiStack_18[uVar3 + 2],uStack_30,0x4b,0,2,0x80);
  func_002D32B0(0,0x10,0x80,2,param_3,unaff_s3);
  return 0;
}
/* MISSING ['0x4120c0', '0x4120c4', '0x4120c8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */

/* 0x002CAE90, 0x61C bytes. */
void func_002CAE90(u8 *param_1, int *param_2)
{
    int iVar1;

  
  iVar1 = ((param_2[1] * 0x280) / 0x1e0) * 0x1c0;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1ff;
  }
  *(unsigned long long *)(param_1 + 0x20) =
       (long long)(*param_2 * 0x10 + 0x7000) |
       (long long)(((iVar1 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  iVar1 = ((param_2[1] * 0x280) / 0x1e0) * 0x1c0;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1ff;
  }
  *(unsigned long long *)(param_1 + 0x30) =
       (long long)((*param_2 + param_2[2]) * 0x10 + 0x7000) |
       (long long)(((iVar1 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  iVar1 = (((param_2[1] + param_2[3]) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1ff;
  }
  *(unsigned long long *)(param_1 + 0x40) =
       (long long)(*param_2 * 0x10 + 0x7000) |
       (long long)(((iVar1 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  iVar1 = (((param_2[1] + param_2[3]) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1ff;
  }
  *(unsigned long long *)(param_1 + 0x50) =
       (long long)((*param_2 + param_2[2]) * 0x10 + 0x7000) |
       (long long)(((iVar1 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  iVar1 = param_2[4];
  if (iVar1 == 3) {
    *(unsigned long long *)(param_1 + 0x18) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x28) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x38) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x48) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
  }
  else if (iVar1 == 2) {
    *(unsigned long long *)(param_1 + 0x18) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x28) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x38) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x48) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
  }
  else if (iVar1 == 1) {
    *(unsigned long long *)(param_1 + 0x18) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x28) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x38) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x48) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
  }
  else if (iVar1 == 0) {
    *(unsigned long long *)(param_1 + 0x18) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x28) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x38) = (unsigned long long)(u32)param_2[5] | 0x3f80000000000000;
    *(unsigned long long *)(param_1 + 0x48) =
         (unsigned long long)CONCAT13((char)param_2[6],(int)param_2[5]) | 0x3f80000000000000;
  }
  return;
}

/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */

/* MISSING ['0x428206', '0x428256', '0x4282f6', '0x4422d8', '0x4422dc', '0x4423a4', '0x4423cc', '0x44241c'] */

/* MISSING ['0x45d5ec'] */

/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */

/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */
