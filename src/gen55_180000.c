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

#include "sw2e_mem.h"

#include "sw2e_protos.h"

int func_00207830();

int func_002B6120();

void func_002ABB40(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);

void func_00298670(int param_1, u8 *param_2, int param_3, int param_4, int param_5);

void func_003DF5C0(int param_1, int param_2, int param_3, u32 *param_4, u32 *param_5);

void func_0029D520(int param_1, int param_2, int param_3);

void func_003DAF70(void);

void func_00245ED0(int param_1, u8 *param_2);

void func_002A6430(void);

void func_002CFB80(int param_1, u8 *param_2, int param_3, int param_4, int param_5, u8 *param_6, int param_7);

void func_0029C690(int param_1, int param_2, int param_3);

void func_003B4180(int param_1, int param_2, int param_3, int param_4, int *param_5, u16 *param_6, u8 *param_7, int param_8);

void func_00383A80(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);

void func_002F0490(int param_1);

void func_0039EFB0(int param_1);


void func_0027A080(int param_1, u32 *param_2, int param_3, int param_4);

void func_002281B0(int *param_1, int param_2);


void func_0022A010(u32 *param_1, int *param_2, int param_3);

void func_0022A0E0(u32 *param_1, int param_2, int param_3);

void func_0022A780(int param_1, int param_2, int param_3);

void func_00286230(int param_1, int param_2, int param_3, int param_4, int param_5);

void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);

void func_00299B90(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13);

void func_0029D430(int p0, int p1, int p2, int p3, int p4, int p5);

void func_0029D4B0(int p0, int p1, int p2, int p3, int p4);

void func_002CEF60(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);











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



extern u8 g_00100001[0x6];

extern u8 g_003FC870[0x4];

extern u8 g_00400870[0x4];

extern u8 g_004066F0[0x4];

extern u8 g_0040C3F0[0x4];

extern u8 g_0040E720[0x24];

extern u8 g_004106E0[0x1A4];

extern u8 g_00410AC0[0x8];

extern u8 g_00410AD0[0x60];

extern u8 g_004110E0[0x4];

extern u8 g_004112A0[0x24];

extern u8 g_00411444[0x4];

extern u8 g_004118A0[0x30];

extern u8 g_00411980[0x28];

extern u8 g_00411B50[0xC];

extern u8 g_00411B60[0x4];

extern u8 g_00411ED0[0x18];

extern u8 g_00411EF0[0x18];

extern u8 g_00412020[0x400];

extern u8 g_004120A0[0x20];

extern u8 g_004121F0[0x4];

extern u8 g_00412490[0x400];

extern u8 g_004126E0[0x54];

extern u8 g_00412738[0x6];

extern u8 g_00412C60[0x4];

extern u8 g_00417480[0x4];

extern u8 g_0041C160[0x20];

extern u8 g_0041C330[0x10];

extern u8 g_0041C400[0x10];

extern u8 g_0041CCE0[0x64];

extern u8 g_0041CDA0[0x40];

extern u8 g_0041CF00[0x4];

extern u8 g_0041D008[0xC];

extern u8 g_0041D060[0xF4];

extern u8 g_0041D1A0[0x150];

extern u8 g_00424EC0[0x4];

extern u8 g_004251F0[0x1];

extern u8 g_00428138[0x4];

extern u8 g_004281BD[0x4];

extern u8 g_004282AF[0x41];

extern u8 g_00428348[0x4];

extern u8 g_00428B78[0x5];

extern u8 g_00428B7A[0x4];

extern u8 g_0042A290[0x4];

extern u8 g_0042A2E0[0x400];

extern u8 g_0042A2E4[0x4];

extern u8 g_0042DC10[0x400];

extern u8 g_0042F6B0[0x400];

extern u8 g_0042F910[0x400];

extern u8 g_0043C120[0x400];

extern u8 g_0043C41C[0x4];

extern u8 g_0043C47C[0x4];

extern u8 g_0043C480[0x4];

extern u8 g_0043C524[0x4];

extern u8 g_0043C534[0x4];

extern u8 g_0043C5A8[0x4];

extern u8 g_0043C6DC[0x4];

extern u8 g_0043C73C[0x4];

extern u8 g_0043CB24[0x4];

extern u8 g_0043CB28[0x4];

extern u8 g_0043CB2C[0x4];

extern u8 g_0043CB30[0x4];

extern u8 g_0043CC90[0x4];

extern u8 g_0043CC94[0x4];

extern u8 g_0043CC98[0x4];

extern u8 g_0043CC9C[0x4];

extern u8 g_0043FDB0[0x10];

extern u8 g_0043FE2F[0x3D];

extern u8 g_0043FE60[0x4];

extern u8 g_00440620[0x4];

extern u8 g_00440627[0x4];

extern u8 g_0044062E[0x4];

extern u8 g_00440638[0x6C];

extern u8 g_00440750[0x8];

extern u8 g_00440810[0x4];

extern u8 g_00440950[0x10];

extern u8 g_00440960[0x168];

extern u8 g_00440B70[0x28];

extern u8 g_004416D0[0x6];

extern u8 g_00441D44[0x6];

extern u8 g_00442030[0xC];

extern u8 g_00442080[0x400];

extern u8 g_004420B0[0x400];

extern u8 g_00442370[0x4];

extern u8 g_00442BF0[0x4];

extern u8 g_00448410[0x17];

extern u8 g_004562F8[0x4];

extern u8 g_0045B6B8[0x1C];

extern u8 g_0045BC50[0x68];

extern u8 g_0045C478[0x4];

extern u8 g_0045C4A8[0xC];

extern u8 g_0045CC7C[0x4];

extern u8 g_0045CDB8[0x4];

extern u8 g_0045D2A0[0x2C];

extern u8 g_0045D2C0[0x4];

extern u8 g_0045D4A0[0x4];

extern u8 g_0045D610[0x4];

extern u8 g_0045D7FC[0x4];

extern u8 g_0050074C[0xA2];

extern u8 g_00560810[0x4];

extern u8 g_0056CCA4[0x29];

extern u8 g_0056CCBC[0x4];

extern u8 g_0056CCC8[0x4];

extern u8 g_00574DE0[0x10];

extern u8 g_00574E70[0x10];

extern u8 g_00574F3A[0x4];

extern u8 g_00574F78[0x4];

extern u8 g_005754A0[0x10];

extern u8 g_005ADD80[0x10];

extern u8 g_005B4D80[0x68];

extern u8 g_005B4FC0[0x68];

extern u8 g_005B5030[0x1];

extern u8 g_005BA694[0x4];

extern u8 g_005BA6A0[0x4];

extern u8 g_005BA7BC[0x4];

extern u8 g_005BA7C4[0x8];

extern u8 g_005BA7E8[0x10];

extern u8 g_005BA7EB[0x4];

extern u8 g_005BA7F4[0x4];

extern u8 g_005BA7F5[0x4];

extern u8 g_005BBF0C[0x8];

extern u8 g_005BBF18[0x4];

extern u8 g_005BBF1C[0x4];

extern u8 g_005BC024[0x44];

extern u8 g_005BD724[0x4];

extern u8 g_005BD740[0x1];

extern u8 g_005BD745[0x1];

extern u8 g_00669D81[0x1];

extern u8 g_00669DB0[0x28];

extern u8 g_00669DB8[0x20];

extern u8 g_00669DE8[0x4C];

extern u8 g_00669E04[0x4];

extern u8 g_00669E24[0x4];

extern u8 g_00669F60[0x40];

extern u8 g_00669F98[0x1C];

extern u8 g_00669F9C[0x8];

extern u8 g_0068F0F0[0x8];

extern u8 g_0068F0F8[0x8];

extern u8 g_00692DA0[0x11];

extern u8 g_00693380[0x14];

extern u8 g_0069395E[0x1];

extern u8 g_00693968[0x1];

extern u8 g_00693970[0x10];

extern u8 g_00693988[0x4];

extern u8 g_0069398C[0x4];

extern u8 g_006939A8[0x4];

extern u8 g_006939AC[0x4];

extern u8 g_006939E9[0x4];

extern u8 g_006939EA[0x4];

extern u8 g_006939F0[0x4];

extern u8 g_006939F4[0x4];

extern u8 g_00693A78[0x4];

extern u8 g_006A1DA4[0x4];

extern u8 g_006A3A44[0x4];

extern u8 g_006A3AAD[0x4];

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

extern u8 g_006AA57C[0x4];

extern u8 g_006AA598[0x4];

extern u8 g_006AA5D0[0x4];

extern u8 g_006AA5E0[0x4];

extern u8 g_00730DE0[0x4];

extern u8 g_00730DF8[0x4];

extern u8 g_00730E14[0x4];

extern u8 g_00732220[0x10];

extern u8 g_007325A8[0x10];

extern u8 g_007325F8[0x4];

extern u8 g_00732600[0x4];

extern u8 g_0073260C[0x4];

extern u8 g_0073260E[0x4];

extern u8 g_0073C790[0xA];

extern u8 g_0073DA20[0x10];

extern u8 g_0073DA28[0x8];

extern u8 g_0073DB80[0x4];

extern u8 g_0073DB84[0x4];

extern u8 g_0073DB88[0x4];

extern u8 g_0073DB8C[0x4];

extern u8 g_0073DB90[0x4];

extern u8 g_0073DB94[0x4];

extern u8 g_0073DB98[0x4];

extern u8 g_0073DCA0[0x4];

extern u8 g_0073DCB8[0x8];

extern u8 g_0073DE10[0x4];

extern u8 g_0073DE14[0x4];

extern u8 g_0073DE18[0x4];

extern u8 g_0073DE1C[0x4];

extern u8 g_0073DE20[0x4];

extern u8 g_0073DE24[0x4];

extern u8 g_0073DE28[0x4];

extern u8 g_0073DF30[0x4];

extern u8 g_0075294C[0x4];

extern u8 g_0076EC60[0x40];

extern u8 g_0076F790[0x2C];

extern u8 g_0076F8C0[0x4];

extern u8 g_00772674[0x8];

extern u8 g_007727E0[0x14];

extern u8 g_00772910[0xE3];

extern u8 g_007729C8[0x4];

extern u8 g_007729D0[0x30];

extern u8 g_007729DC[0x4];

extern u8 g_00772A10[0x10];

extern u8 g_00772D48[0x10];

extern u8 g_00772D4C[0x4];

extern u8 g_00772D54[0x4];

extern u8 g_00773440[0x4];

extern u8 g_00773444[0x4];

extern u8 g_0077BE70[0x10];

extern u8 g_0077BE74[0x4];

extern u8 g_0077BE78[0x4];

extern u8 g_0077BE7C[0x4];

extern u8 g_007802A0[0x10];

extern u8 g_00780490[0x4];

extern u8 g_00794590[0x10];

extern u8 g_00795FC1[0x3F];

extern u8 g_00795FC4[0xC];

extern u8 g_00796044[0x4];

extern u8 g_00796048[0x4];

extern u8 g_007991F0[0x4];

extern u8 g_007991F4[0x4];

extern u8 g_007991F8[0x4];

extern u8 g_007991FC[0x4];

extern u8 g_007993C0[0x1C];

extern u8 g_007993C4[0xD];

extern u8 g_00799920[0x4];

extern u8 g_00799924[0x4];

extern u8 g_00799928[0x4];

extern u8 g_0079992A[0x4];

extern u8 g_0079992C[0x4];

extern u8 g_00799A44[0x4];

extern u8 g_00799A68[0x4];

extern u8 g_00799A70[0x7C];

extern u8 g_00799A78[0x4];

extern u8 g_007A05B8[0x4];

extern u8 g_007A0640[0x10];

extern u8 g_007A219B[0x1];

extern u8 g_007A22B8[0x8];

extern u8 g_007A22BC[0x4];

extern u8 g_007B95E0[0x18];

extern u8 g_007B9E70[0xC8];

extern u8 g_007BA8C4[0x4];

extern u8 g_007BC1E0[0x10];

extern u8 g_007BFDC0[0x14];

extern int g_0045CC80;   /* (small data) */

extern int g_0045CDBC;   /* (small data) */

extern int g_0045CE40;   /* (small data) */

extern int g_0045CE41;   /* (small data) */

extern int g_0045CE42;   /* (small data) */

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




















int func_001F3360();

int func_001F34F0();

int func_001FF760();

int func_002040C0();

int func_00204300();

int func_00204B60();

void func_0020EFF0(float, u8 *);

int func_0022CE30();

int func_00237740();

int func_00246C60();

int func_00254330();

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

void func_0028EED0(float *out, void *in);

int func_00295070();

int func_002969B0();

int func_00296F20();

int func_002A6A00();

int func_002AFC20();

int func_002BAE40();

int func_002BAF90();

int func_002BD220();

int func_002C0010();

int func_002C0C80();

int func_002C1CC0();

int func_002E9FA0();

int func_002F00F0();

int func_002F7D90();

int func_00412020();

int func_00412490();

int func_001206B0(int param_1, int p1);

int func_001207E0(int param_1, int [16]);

void func_00120928(unsigned long long *param_1, int [16]);

int func_00120A40(int [16]);

int func_00120B78(int param_1, int [16], int param_3);

int func_00120D38(char *param_1, char *param_2, u32 *param_3);


void func_0023F730(u8 *param_1, u8 *param_2, int param_3);

int func_00255620(u8 *param_1);

int func_00258AC0(u8 *param_1);

int func_00259740(u8 *param_1);

void func_002CFF20(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);

void func_002EF150(void);

void func_002EF180(void);

void func_002EF200(void);

void func_002EF300(int p0);

void func_002EF330(int p0);

void func_002EF360(int p0, int p1);

void func_0036FBE0(int param_1);

void func_0039AD50(int param_1, int param_2);

void func_003A53A0(int p0, int p1, int p2);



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



/* 0x001EC210, 0x84 bytes. */

void func_001EC210(u8 *param_1)

{

    int cVar1;



  

  cVar1 = *(char *)(param_1 + 0x7a);

  if (cVar1 == '\x03') {

    func_001EBC20(PS2_ADDR(param_1));

  }

  else if (cVar1 == '\x02') {

    func_001EBD10(PS2_ADDR(param_1));

  }

  else if (cVar1 == '\x01') {

    func_001EBEE0(PS2_ADDR(param_1), 1);

  }

  else if (cVar1 == '\0') {

    func_001EBFC0(param_1, 1);

  }

  return;

}



/* 0x001ED100, 0x54 bytes. */

int func_001ED100(int param_1, int param_2, int param_3)

{

    u32 uVar1;



  

  if (param_3 == 0) {

    if (param_2 == 0) {

      uVar1 = 0;

    }

    else {

      uVar1 = func_001ED010((unsigned char *)PS2_PTR(param_1), (int *)PS2_PTR(param_2));

    }

  }

  else if (param_2 == 0) {

    uVar1 = func_001EE210(param_1);

  }

  else {

    uVar1 = *(u32 *)PS2_PTR(param_2);

  }

  return uVar1;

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

        uVar7 = (u32)*(u8 *)((u8 *)PS2_PTR(iVar4) + 0xd) + (g_7000015C >> 0x10) % 0x28;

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



/* 0x0020CC60, 0x160 bytes. */

int func_0020CC60(int param_1, int param_2, u8 *param_3, u8 *param_4)

{

    int cVar2;

    int iVar3;

    int uVar1;

    unsigned long long uVar4;

    unsigned long long uVar5;



  

  uVar1 = *(u16 *)(param_3 + 0x54);

  iVar3 = func_00207D80(*(u16 *)param_4);

  uVar4 = func_001FF100(uVar1,0);

  cVar2 = func_001FF290((short unsigned int *)(param_4),uVar4);

  if (cVar2 == '\x02') {

    iVar3 = PS2_ADDR(func_0020B890((unsigned char *)PS2_PTR(param_1),(unsigned char *)PS2_PTR(param_2),(short unsigned int *)(param_4)));

  }

  else if (cVar2 == '\x01') {

    iVar3 = PS2_ADDR(func_0020B7A0((unsigned char *)PS2_PTR(param_1),(unsigned char *)PS2_PTR(param_2),param_3,(short unsigned int *)(param_4)));

  }

  else {

    uVar4 = func_001FF100(uVar1, PS2_ADDR((unsigned char *)PS2_PTR(param_2)));

    cVar2 = func_001FF260((short unsigned int *)(param_4),uVar4);

    if (cVar2 == '\x02') {

      iVar3 = PS2_ADDR(func_0020B7A0((unsigned char *)PS2_PTR(param_1),(unsigned char *)PS2_PTR(param_2),param_3,(short unsigned int *)(param_4)));

    }

    else {

      cVar2 = func_001FF100(uVar1,10);

      if ((cVar2 != '\0') && (uVar5 = func_0027F140((u8)cVar2), uVar5 < 2)) {

        iVar3 = PS2_ADDR(func_0020B7A0((unsigned char *)PS2_PTR(param_1),(unsigned char *)PS2_PTR(param_2),param_3,(short unsigned int *)(param_4)));

        return iVar3;

      }

      iVar3 = (int)param_2 + iVar3 * 0x20;

    }

  }

  return iVar3;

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

    unsigned long long uVar2;



  

  iVar1 = *(int *)(param_1 + 0x38);

  func_00255430(PS2_ADDR(param_1));

  *(u32 *)(param_1 + 0x20) = 0x42be0000;

  uVar2 = func_00254080(0);

  func_0017A920((unsigned char *)PS2_PTR(uVar2));

  (*(u32 *)(g_0076EC60 + 0x0)) = (*(u32 *)(g_005B4D80 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x4)) = (*(u32 *)(g_005B4D80 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x8)) = (*(u32 *)(g_005B4D80 + 0x8));

  (*(u32 *)(g_0076EC60 + 0xC)) = (*(u32 *)(g_005B4D80 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x10)) = (*(u32 *)(g_005B4D80 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x14)) = (*(u32 *)(g_005B4D80 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x18)) = (*(u32 *)(g_005B4D80 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x1C)) = (*(u32 *)(g_005B4D80 + 0x60));

  func_00254330(g_0076EC40,0x5b4bc0,iVar1,iVar1 + 0x40);

  func_0020EFB0(*(float *)((g_00410AC0 + 0x0) + *(int *)(param_1 + 4) * 4),(float *)(param_1 + 0x90),

               (float *)PS2_PTR(*(int *)(param_1 + 4) * 0x10 + 0x410a80));

  g_0045D374 = 1;

  return;

}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* 0x00256310, 0x26C bytes. */

void func_00256310(u8 *param_1)

{

    int iVar2;

    u8 * iVar3;

    int iVar4;

    unsigned long long uVar1;



  

  func_00255430(PS2_ADDR(param_1));

  func_002EB210();

  iVar4 = 0;

  (*(u32 *)(g_0076EC60 + 0x0)) = (*(u32 *)(g_005B4D80 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x4)) = (*(u32 *)(g_005B4D80 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x8)) = (*(u32 *)(g_005B4D80 + 0x8));

  (*(u32 *)(g_0076EC60 + 0xC)) = (*(u32 *)(g_005B4D80 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x10)) = (*(u32 *)(g_005B4D80 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x14)) = (*(u32 *)(g_005B4D80 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x18)) = (*(u32 *)(g_005B4D80 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x1C)) = (*(u32 *)(g_005B4D80 + 0x60));

  *(u32 *)(param_1 + 0x20) = 0x43fa0000;

  *(u32 *)(param_1 + 0x28) = 8;

  *(u32 *)(param_1 + 0x2c) = 8;

  *(u32 *)(param_1 + 0x30) = 8;

  do {

    uVar1 = func_00254080(iVar4);

    func_0017A920((unsigned char *)PS2_PTR(uVar1));

    iVar4 = iVar4 + 1;

  } while (iVar4 < 2);

  (*(u32 *)(g_0076EC60 + 0x0)) = (*(u32 *)(g_005B4D80 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x4)) = (*(u32 *)(g_005B4D80 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x8)) = (*(u32 *)(g_005B4D80 + 0x8));

  (*(u32 *)(g_0076EC60 + 0xC)) = (*(u32 *)(g_005B4D80 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x10)) = (*(u32 *)(g_005B4D80 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x14)) = (*(u32 *)(g_005B4D80 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x18)) = (*(u32 *)(g_005B4D80 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x1C)) = (*(u32 *)(g_005B4D80 + 0x60));

  iVar2 = 0;

  (*(u32 *)(g_0076EC60 + 0x24)) = (*(u32 *)(g_005B4FC0 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x28)) = (*(u32 *)(g_005B4FC0 + 0x8));

  (*(u32 *)(g_0076EC60 + 0x20)) = (*(u32 *)(g_005B4FC0 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x30)) = (*(u32 *)(g_005B4FC0 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x34)) = (*(u32 *)(g_005B4FC0 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x2C)) = (*(u32 *)(g_005B4FC0 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x38)) = (*(u32 *)(g_005B4FC0 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x3C)) = (*(u32 *)(g_005B4FC0 + 0x60));

  iVar4 = PS2_ADDR(param_1);

  iVar3 = param_1;

  do {

    if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x38) != 0) {

      *(u32 *)(iVar3 + 0x4c) = *(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar4) + 0x38) + 0x54));

    }

    iVar2 = iVar2 + 1;

    *(u32 *)(iVar3 + 0x5c) = 0;

    iVar4 = iVar4 + 4;

    iVar3 = iVar3 + 4;

  } while (iVar2 < 4);

  *(u32 *)(param_1 + 4) = 0;

  func_0020EFB0((*(float *)(g_00410AC0 + 0x0)),(float *)(param_1 + 0x90),(float *)PS2_PTR(0x410a80));

  *(u32 *)(param_1 + 4) = 1;

  func_0020EFB0((*(float *)(g_00410AC0 + 0x4)),(float *)(param_1 + 0xc0),(float *)PS2_PTR(0x410a90));

  g_0045D374 = 1;

  return;

}

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */



/* 0x00258920, 0x120 bytes. */

void func_00258920(u8 *param_1)

{

    int iVar1;

    unsigned long long uVar2;



  

  iVar1 = *(int *)(param_1 + 0x38);

  func_00255430(PS2_ADDR(param_1));

  *(u32 *)(param_1 + 0x20) = 0x43fa0000;

  func_002EB210();

  uVar2 = func_00254080(0);

  func_0017A920((unsigned char *)PS2_PTR(uVar2));

  (*(u32 *)(g_0076EC60 + 0x0)) = (*(u32 *)(g_005B4D80 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x4)) = (*(u32 *)(g_005B4D80 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x8)) = (*(u32 *)(g_005B4D80 + 0x8));

  (*(u32 *)(g_0076EC60 + 0xC)) = (*(u32 *)(g_005B4D80 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x10)) = (*(u32 *)(g_005B4D80 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x14)) = (*(u32 *)(g_005B4D80 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x18)) = (*(u32 *)(g_005B4D80 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x1C)) = (*(u32 *)(g_005B4D80 + 0x60));

  func_00254330(g_0076EC40,0x5b4bc0,iVar1,iVar1 + 0x40);

  func_0020EFB0(*(float *)((g_00410AC0 + 0x0) + *(int *)(param_1 + 4) * 4),(float *)(param_1 + 0x90),

               (float *)PS2_PTR(*(int *)(param_1 + 4) * 0x10 + 0x410a80));

  g_0045D374 = 1;

  return;

}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* 0x00259400, 0x26C bytes. */

void func_00259400(u8 *param_1)

{

    int iVar2;

    u8 * iVar3;

    int iVar4;

    unsigned long long uVar1;



  

  func_00255430(PS2_ADDR(param_1));

  func_002EB210();

  iVar4 = 0;

  (*(u32 *)(g_0076EC60 + 0x0)) = (*(u32 *)(g_005B4D80 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x4)) = (*(u32 *)(g_005B4D80 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x8)) = (*(u32 *)(g_005B4D80 + 0x8));

  (*(u32 *)(g_0076EC60 + 0xC)) = (*(u32 *)(g_005B4D80 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x10)) = (*(u32 *)(g_005B4D80 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x14)) = (*(u32 *)(g_005B4D80 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x18)) = (*(u32 *)(g_005B4D80 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x1C)) = (*(u32 *)(g_005B4D80 + 0x60));

  *(u32 *)(param_1 + 0x20) = 0x43fa0000;

  *(u32 *)(param_1 + 0x28) = 8;

  *(u32 *)(param_1 + 0x2c) = 8;

  *(u32 *)(param_1 + 0x30) = 8;

  do {

    uVar1 = func_00254080(iVar4);

    func_0017A920((unsigned char *)PS2_PTR(uVar1));

    iVar4 = iVar4 + 1;

  } while (iVar4 < 2);

  (*(u32 *)(g_0076EC60 + 0x0)) = (*(u32 *)(g_005B4D80 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x4)) = (*(u32 *)(g_005B4D80 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x8)) = (*(u32 *)(g_005B4D80 + 0x8));

  (*(u32 *)(g_0076EC60 + 0xC)) = (*(u32 *)(g_005B4D80 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x10)) = (*(u32 *)(g_005B4D80 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x14)) = (*(u32 *)(g_005B4D80 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x18)) = (*(u32 *)(g_005B4D80 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x1C)) = (*(u32 *)(g_005B4D80 + 0x60));

  iVar2 = 0;

  (*(u32 *)(g_0076EC60 + 0x24)) = (*(u32 *)(g_005B4FC0 + 0x4));

  (*(u32 *)(g_0076EC60 + 0x28)) = (*(u32 *)(g_005B4FC0 + 0x8));

  (*(u32 *)(g_0076EC60 + 0x20)) = (*(u32 *)(g_005B4FC0 + 0x0));

  (*(u32 *)(g_0076EC60 + 0x30)) = (*(u32 *)(g_005B4FC0 + 0x14));

  (*(u32 *)(g_0076EC60 + 0x34)) = (*(u32 *)(g_005B4FC0 + 0x18));

  (*(u32 *)(g_0076EC60 + 0x2C)) = (*(u32 *)(g_005B4FC0 + 0x10));

  (*(u32 *)(g_0076EC60 + 0x38)) = (*(u32 *)(g_005B4FC0 + 0x64));

  (*(u32 *)(g_0076EC60 + 0x3C)) = (*(u32 *)(g_005B4FC0 + 0x60));

  iVar4 = PS2_ADDR(param_1);

  iVar3 = param_1;

  do {

    if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x38) != 0) {

      *(u32 *)(iVar3 + 0x4c) = *(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar4) + 0x38) + 0x54));

    }

    iVar2 = iVar2 + 1;

    *(u32 *)(iVar3 + 0x5c) = 0;

    iVar4 = iVar4 + 4;

    iVar3 = iVar3 + 4;

  } while (iVar2 < 4);

  *(u32 *)(param_1 + 4) = 0;

  func_0020EFB0((*(float *)(g_00410AC0 + 0x0)),(float *)(param_1 + 0x90),(float *)PS2_PTR(0x410a80));

  *(u32 *)(param_1 + 4) = 1;

  func_0020EFB0((*(float *)(g_00410AC0 + 0x4)),(float *)(param_1 + 0xc0),(float *)PS2_PTR(0x410a90));

  g_0045D374 = 1;

  return;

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



/* 0x0027E220, 0x234 bytes. */

void func_0027E220(int param_1, int param_2)

{

    int bVar1;

    int iVar5;

    long long lVar2;

    long long lVar3;

    u8 * pbVar4;

    u32 uVar6;



  

  if ((param_1 < 0) || (0 < param_1)) {

    if ((0 < param_1) && (param_1 < 2)) {

      bVar1 = ((g_0043FE2F + 0x0))[param_1];

      iVar5 = (u32)bVar1 * 0x30;

      if ((*(int *)((g_0043FE2F + 0x39) + iVar5) != 0) && (uVar6 = 1, 1 < g_0045D564)) {

        do {

          pbVar4 = (u8 *)PS2_PTR(g_0045D540 + uVar6 * 3);

          if (*pbVar4 == bVar1) {

            ((void (*)(int, u8 *, int))PS2_FUNC(*(u32 *)((g_0043FE2F + 0x39) + iVar5)))(uVar6,pbVar4 + 2,param_2 & 0xff);

          }

          uVar6 = uVar6 + 1;

        } while (uVar6 < g_0045D564);

      }

    }

  }

  else {

    *(char *)PS2_PTR(0x0045D544 + param_1) = (char)param_2;

  }

  if (param_1 == 1) {

    if ((long long)param_2 < 3) {

      if ((*(u32 *)(g_00669DB8 + 0x0)) == 2) {

        iVar5 = 0x54;

      }

      else {

        iVar5 = (*(u32 *)(g_00669DB8 + 0x8));

        if ((*(u32 *)(g_00669DB8 + 0x0)) == 3) {

          iVar5 = 0x55;

        }

      }

      lVar2 = func_002C3540(*(u8 *)((u8 *)PS2_PTR(param_2) + (*(u32 *)(g_005BA694 + 0x0)) + iVar5 * 100 + 8));

      if (lVar2 != 0) {

        func_0027F160(lVar2,2);

      }

    }

    else {

      lVar2 = 0;

    }

    iVar5 = 0;

    do {

      lVar3 = func_002C3540(iVar5);

      if ((lVar3 != 0) && (lVar3 != lVar2)) {

        func_0027F160(lVar3,3);

      }

      iVar5 = iVar5 + 1;

    } while (iVar5 < 0x30);

  }

  return;

}



/* 0x0027FC60, 0xB4 bytes. */

int func_0027FC60(u8 *param_1)

{

    int iVar2;

    u8 * iVar4;

    int uVar1;

    u32 uVar3;



  

  func_00118850(param_1,0x100);

  uVar3 = 1;

  iVar4 = param_1;

  if (1 < g_0045D564) {

    iVar2 = 3;

    do {

      u32 fn = *(u32 *)((g_0043FE60 + 0x0) + (u32)*(u8 *)PS2_PTR(g_0045D540 + iVar2) * 0x30);



      if (fn != 0) {

        uVar1 = ((int (*)(int, u8 *))PS2_FUNC(fn))(uVar3,(u8 *)PS2_PTR(g_0045D540 + iVar2) + 2);

        *(u8 *)(iVar4 + uVar3) = uVar1;

      }

      uVar3 = uVar3 + 1;

      iVar2 = iVar2 + 3;

    } while (uVar3 < g_0045D564);

  }

  *(u8 *)(iVar4 + 0xfa) = (u8)g_0045D544;

  return PS2_ADDR(iVar4 + 0x100);

}



/* 0x002863C0, 0x20 bytes. */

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

void func_00288990(void)

{

  (*(u32 *)(g_00772910 + 0xBC)) = 0;

  (*(u8 *)(g_00772910 + 0xE2)) = 0;

  (*(u32 *)(g_00772910 + 0x20)) = 0xbfc90fdb;

  (*(u8 *)(g_00772910 + 0x28)) = 0x80;

  (*(u32 *)(g_00772910 + 0x0)) = 0x3fc00000;

  (*(u32 *)(g_00772910 + 0x4)) = 0x3fc00000;

  (*(u32 *)(g_00772910 + 0x8)) = 0x3fc00000;

  (*(u32 *)(g_00772910 + 0x24)) = 0;

  (*(u32 *)(g_00772910 + 0x10)) = 0x3f800000;

  (*(u8 *)(g_00772910 + 0x29)) = 0x80;

  (*(u32 *)(g_00772910 + 0x18)) = 0x3f800000;

  (*(u32 *)(g_00772910 + 0x14)) = 0x3f800000;

  (*(u8 *)(g_00772910 + 0x2B)) = 0;

  (*(u8 *)(g_00772910 + 0x2A)) = 0xf;

  (*(u16 *)(g_007727E0 + 0x0)) = 0x71;

  (*(u8 *)(g_007727E0 + 0x10)) = 0x40;

  (*(u16 *)(g_007727E0 + 0x2)) = 0x104;

  (*(u16 *)(g_007727E0 + 0xA)) = 0x104;

  (*(u16 *)(g_007727E0 + 0x4)) = 0x130;

  (*(u16 *)(g_007727E0 + 0xE)) = 0x60;

  (*(u16 *)(g_007727E0 + 0x6)) = 0x60;

  (*(u8 *)(g_007727E0 + 0x13)) = 0;

  (*(u16 *)(g_007727E0 + 0x8)) = 0x71;

  (*(u16 *)(g_007727E0 + 0xC)) = 0x130;

  (*(u8 *)(g_007727E0 + 0x11)) = 0x80;

  (*(u8 *)(g_007727E0 + 0x12)) = 5;

  return;

}



/* 0x00288AA0, 0x108 bytes. */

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

  (*(u16 *)(g_007727E0 + 0x6)) = 0x60;

  (*(u16 *)(g_007727E0 + 0x2)) = 0x104;

  (*(u16 *)(g_007727E0 + 0x4)) = 0x130;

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



/* 0x0028FB40, 0x84 bytes. */

void func_0028FB40(u8 *param_1)

{

    int iVar2;

    int iVar3;

    int * piVar1;



  

  func_00102EC0((unsigned char *)PS2_PTR(*(u32 *)(param_1 + 0x20)));

  param_1 = param_1 + 0x10;

  iVar3 = 1;

  do {

    iVar2 = 3;

    piVar1 = (int *)(param_1 + 0xc);

    do {

      if (*piVar1 != 0) {

        func_00102EC0((unsigned char *)PS2_PTR(*piVar1));

      }

      iVar2 = iVar2 + -1;

      piVar1 = piVar1 + -1;

    } while (-1 < iVar2);

    iVar3 = iVar3 + -1;

    param_1 = param_1 + -0x10;

  } while (-1 < iVar3);

  return;

}



/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */



/* 0x00296340, 0x37C bytes. */

void func_00296340(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)

{

    u8 abStack_20[32];

    int bVar1;

    int iVar7;

    int iVar9;

    u8 * pbVar4;

    u8 * pbVar8;

    u32 uVar10;

    u32 uVar2;

    int uVar3;

    u32 uVar5;

    unsigned long long uVar6;



  

  uVar2 = *(u32 *)PS2_PTR((param_6 * 0x48 + 0x669de8));

  func_002C7310(param_3,param_4,0,0xf0,0x42,0x80,param_5);

  uVar3 = func_002F5730(uVar2);

  pbVar4 = (u8 *)func_0035DEC0(uVar2,uVar3);

  pbVar8 = abStack_20;

  iVar7 = 10;

  do {

    iVar7 = iVar7 + -1;

    bVar1 = pbVar4[1];

    *pbVar8 = *pbVar4;

    pbVar8[1] = bVar1;

    pbVar4 = pbVar4 + 2;

    pbVar8 = pbVar8 + 2;

  } while (0 < iVar7);

  iVar9 = (int)param_3;

  iVar7 = (int)param_4;

  func_002D67E0(0xb,iVar9 + 0x10,iVar7 + 0xb,0,param_5,0x80);

  uVar10 = (u32)abStack_20[0];

  if (uVar10 == 0x78) {

    uVar5 = 3;

  }

  else {

    uVar5 = uVar10 & 3;

  }

  if (uVar5 < 3) {

    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    func_00146B40(((u8 *)PS2_PTR(((ps2ptr *)g_0042DC10)[uVar10])),iVar9 + 0x54,iVar7 + 10,0x60,0x10,param_5,0);

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

  }

  else {

    func_002C5160(16.0f,(char *)(((u8 *)PS2_PTR(((ps2ptr *)g_0042DC10)[uVar10]))),iVar9 + 0x54,iVar7 + 10,0x60,

                 param_5,0, 0);

  }

  if (param_1 != 0) {

    if (uVar10 == 0x78) {

      uVar10 = 3;

    }

    else {

      uVar10 = uVar10 & 3;

    }

    func_002CBEC0(*(u32 *)((u8 *)PS2_PTR(param_1) + uVar10 * 4),iVar9 + 0xb8,iVar7 + 8,0,0x20,0x16,

                 param_5,0x80);

  }

  func_002CA490(param_3,iVar7 + 0x22,0,0xf0,2,0x80,param_5);

  func_002D67E0(0xd,iVar9 + 0x10,iVar7 + 0x29,0,param_5,0x80);

  if ((-1 < (long long)param_7) && ((long long)param_7 < 0x14)) {

    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    uVar6 = PS2_ADDR(func_003DD440(param_7));

    func_00146B40((const unsigned char *)PS2_PTR(uVar6),iVar9 + 0x54,iVar7 + 0x29,0x60,0x10,param_5,0);

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

    if (param_2 != 0) {

      func_002CE030(param_2,iVar9 + 0xb8,iVar7 + 0x26,0x20,0x16,param_5,param_7 & 0xff);

    }

  }

  return;

}



/* 0x00296930, 0x7C bytes. */

void func_00296930(int param_1, u8 *param_2, u8 *param_3)

{

    u8 auStack_4[4];

    int bVar1;

    unsigned long long uVar2;



  

  auStack_4[0] = g_0045CE40;

  auStack_4[1] = g_0045CE41;

  bVar1 = *(u8 *)(param_2 + 0x79);

  auStack_4[2] = g_0045CE42;

  *param_3 = auStack_4[bVar1];

  if ((*(u32 *)(param_2 + 0x80) & 0x8000000) == 0) {

    func_003DD710(PS2_ADDR((long long unsigned int *)PS2_PTR(param_1)), param_2);

  }

  else {

    uVar2 = PS2_ADDR(func_00372C40(bVar1));

    func_00120928((long long unsigned int *)PS2_PTR(param_1),(int *)PS2_PTR(uVar2));

  }

  return;

}



/* 0x00297530, 0xEC bytes. */

void func_00297530(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)

{

    int zb_10[4];

    int zb_4[4];

    u8 auStack_20[16];



  

  func_0034ED90((unsigned char *)PS2_PTR(param_1),(unsigned char *)(((void *)((u8 *)zb_4 + 0))));

  (*(float *)((u8 *)zb_10 + 0)) = (float)(*(u8 *)((u8 *)zb_4 + 0)) * 5000.0f + 2500.0f;

  (*(float *)((u8 *)zb_10 + 4)) = (float)(*(u8 *)((u8 *)zb_4 + 1)) * 5000.0f + 2500.0f;

  func_0028EED0((float *)(auStack_20),((void *)((u8 *)zb_10 + 0)));

  func_00295070(param_2,param_3,param_4,auStack_20,param_5,param_6,param_7,1);

  return;

}



/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */



/* 0x0029A610, 0x278 bytes. */

void func_0029A610(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)

{

    int bVar2;

    int bVar3;

    int bVar4;

    int cVar1;

    int iVar10;

    int iVar12;

    int iVar14;

    int iVar9;

    long long lVar6;

    char * pcVar7;

    u32 uVar11;

    u32 uVar13;

    u32 uVar5;

    unsigned long long uVar8;



  

  pcVar7 = (char *)PS2_PTR(param_5);

  cVar1 = *pcVar7;

  uVar5 = func_0029A5C0(param_5);

  bVar2 = pcVar7[3];

  bVar3 = pcVar7[2];

  uVar13 = uVar5;

  if (9 < uVar5) {

    uVar13 = 9;

  }

  func_002C7310(param_1,param_2,param_3,0xa6,uVar13 * 0x18 + 0x10,0x80,param_4);

  uVar11 = 0;

  iVar12 = (int)param_1;

  if (uVar13 != 0) {

    do {

      iVar10 = ((u32)bVar3 - (u32)bVar2) + uVar11;

      bVar4 = pcVar7[iVar10 + 6];

      if (bVar4 < 0x1f) {

        iVar9 = param_2 + 8 + uVar11 * 0x18;

        func_002C80A0(iVar12 + 8,iVar9,param_3,0x96,0x18,0x80,param_4);

        if ((*pcVar7 != '\0') && (uVar11 == bVar2)) {

          func_002C8500(iVar12 + 8,iVar9,param_3,0x96,0x18,0x80,param_4);

        }

        iVar14 = bVar4 + 0x3b;

        func_003B5820(iVar14,iVar12 + 0x12,iVar9,0,0x80,param_4);

        lVar6 = func_0029D000(param_5,iVar10,cVar1 != '\x02');

        if (lVar6 == 0) {

          uVar8 = 0x40;

        }

        else {

          uVar8 = 0x80;

        }

        func_003E3990((unsigned char *)PS2_PTR(iVar14),iVar12 + 0x34,iVar9,param_4,uVar8);

        if ((cVar1 != '\x02') && (lVar6 = func_0029CFB0((unsigned char *)PS2_PTR(param_5),iVar10), lVar6 != 0)) {

          func_002CE160(param_6,param_1,iVar9,0x18,0x18,0x80,param_4);

        }

      }

      uVar11 = uVar11 + 1;

    } while (uVar11 < uVar13);

  }

  if (uVar13 < uVar5) {

    func_001A3460(iVar12 + 0x9e,param_2,param_3,0x10,0xe8,0x80,uVar5,uVar13, (u32)bVar3 - (u32)bVar2, param_4);

  }

  return;

}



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



/* 0x002D5CE0, 0x2FC bytes. */

void func_002D5CE0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10)

{

    int iVar4;

    u8 * iVar5;

    unsigned long long uVar1;

    unsigned long long uVar2;

    unsigned long long uVar3;



  

  uVar1 = PS2_ADDR(func_001050F0());

  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x8000000044;

  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;

  func_00105230((unsigned char *)PS2_PTR(uVar1),param_8);

  uVar1 = PS2_ADDR(func_001050F0());

  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x34cc05bd00a;

  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 9;

  func_00105230((unsigned char *)PS2_PTR(uVar1),param_8);

  uVar1 = PS2_ADDR(func_00105860(0x14,0));

  uVar2 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f67);

  uVar3 = param_6 & 0xff;

  iVar5 = (u8 *)PS2_PTR((int)uVar1);

  *(unsigned long long *)(iVar5 + 0x18) = uVar2;

  *(unsigned long long *)(iVar5 + 0x20) =

       (param_7 & 0xff) << 0x18 | uVar3 << 0x10 | uVar3 | uVar3 << 8 | 0x3f80000000000000;

  *(unsigned long long *)(iVar5 + 0x28) = 0xc081008;

  *(unsigned long long *)(iVar5 + 0x38) = 0xd481708;

  uVar3 = (long long)(0xfffe - (int)param_3) << 0x20;

  iVar4 = ((param_2 * 0x280) / 0x1e0) * 0x1c0;

  if (iVar4 < 0) {

    iVar4 = iVar4 + 0x1ff;

  }

  *(unsigned long long *)(iVar5 + 0x30) =

       uVar3 | (long long)(param_1 * 0x10 + 0x7000) |

               (long long)(((iVar4 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

  iVar4 = (((param_2 + param_5) * 0x280) / 0x1e0) * 0x1c0;

  if (iVar4 < 0) {

    iVar4 = iVar4 + 0x1ff;

  }

  *(unsigned long long *)(iVar5 + 0x40) =

       uVar3 | (long long)((param_1 + param_4) * 0x10 + 0x7000) |

               (long long)(((iVar4 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10;

  func_00105900((unsigned char *)PS2_PTR(uVar1),param_8);

  func_002D5FE0((float)param_4 / 112.0f,param_1 + 0x14,param_2 + 1,param_3,param_6,param_7,

               (int)param_8 + 1,param_9);

  uVar1 = PS2_ADDR(func_001050F0());

  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0;

  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 9;

  func_00105230((unsigned char *)PS2_PTR(uVar1),param_8);

  return;

}



/* 0x002DC510, 0xAC bytes. */

int func_002DC510(u8 *param_1, u32 *param_2)

{

  u32 head = *(u32 *)PS2_PTR(0x0045D610);

  u8 *o = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));

  u32 v = *param_2;

  int lv = (u8)func_00245DB0(PS2_ADDR(o), v), nx = lv;



  if (lv < 2)

    nx = lv + 1;

  if (head == 0) {

    func_00245E60(PS2_ADDR(o), v, nx);

  } else {

    u32 *n = (u32 *)PS2_PTR(head);



    *(u32 *)PS2_PTR(0x0045D610) = n[0];

    n[2] = v;

    ((u8 *)n)[0xC] = (u8)lv;

    ((u8 *)n)[0xD] = (u8)nx;

    func_00245E60(PS2_ADDR(o), v, 3);

  }

  o[0x68] = 2;

  return head;

}

/* MISSING ['0x45d610'] */



/* 0x002DC5C0, 0x3C bytes. */

void func_002DC5C0(u8 *param_1)

{

  u32 a = *(u32 *)(param_1 + 0x10);

  u32 *n = (u32 *)PS2_PTR(a);



  func_00245E60(*(u32 *)(param_1 + 0x14), n[2], ((u8 *)n)[0xD]);

  n[0] = *(u32 *)PS2_PTR(0x0045D610);

  *(u32 *)PS2_PTR(0x0045D610) = a;

}

/* MISSING ['0x45d610'] */



/* 0x002DF700, 0x44 bytes. */

int func_002DF700(int param_1, int param_2)

{

  u32 h = (u32)g_0045D600;



  if (h != 0) {

    u32 *n = (u32 *)PS2_PTR(h);



    n[1] = 0;

    g_0045D600 = n[0];

    func_00118AC0(n + 2, (unsigned char *)PS2_PTR(param_2), 8);

  }

  return h;

}



/* 0x002DF770, 0x4C bytes. */

int func_002DF770(float param_1, u8 *param_2)

{

    int bVar2;

    u8 * iVar1;



  

  iVar1 = (u8 *)PS2_PTR(*(int *)(param_2 + 0x10));

  param_1 = *(float *)(iVar1 + 4) + param_1;

  *(float *)(iVar1 + 4) = param_1;

  bVar2 = *(float *)(iVar1 + 8) <= param_1;

  if (bVar2) {

    ((void (*)(u32))PS2_FUNC(*(u32 *)(iVar1 + 0xc)))(*(u32 *)(param_2 + 0x14));

  }

  return bVar2;

}



/* 0x002E6070, 0x194 bytes. */

void func_002E6070(int param_1, int param_2, int param_3, int param_4)

{

    u8 * iVar4;

    int iVar5;

    int iVar6;

    int iVar7;

    int iVar8;

    unsigned long long uVar2;

    unsigned long long uVar3;



  u32 *puVar1;

  

  uVar2 = PS2_ADDR(func_001050F0());

  uVar3 = PS2_ADDR(func_00105410());

  puVar1 = (u32 *)PS2_PTR(func_002185B0(7,0));

  iVar5 = (int)param_2;

  iVar7 = iVar5 + (int)param_4;

  iVar6 = (int)param_1;

  iVar8 = iVar6 + (int)param_3;

  iVar4 = (u8 *)PS2_PTR((int)uVar3);

  *(unsigned long long *)(iVar4 + 0x18) = (unsigned long long)*puVar1 | 0x3f80000080000000;

  *(unsigned long long *)(iVar4 + 0x20) =

       (long long)(iVar6 * 0x10 + 0x7000) | (long long)(iVar5 * 0x10 + 0x7900) << 0x10 | 0xffff00000000;

  *(unsigned long long *)(iVar4 + 0x28) =

       (long long)(iVar8 * 0x10 + 0x7000) | (long long)(iVar7 * 0x10 + 0x7900) << 0x10 | 0xffff00000000;

  func_00105560((unsigned char *)PS2_PTR(uVar3));

  func_002E5F80(param_1,param_2,param_3,param_4,0);

  *(long long *)PS2_PTR(((int)uVar2 + 0x10)) =

       (long long)iVar5 << 0x20 | (long long)iVar6 | (long long)iVar8 << 0x10 | (long long)iVar7 << 0x30;

  *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x40;

  func_00105390((unsigned char *)PS2_PTR(uVar2));

  return;

}



/* 0x002E74E0, 0x90 bytes. */

void func_002E74E0(void)

{

    int iVar4;

    int * piVar2;

    int * piVar3;

    u32 * puVar1;



  

  iVar4 = 0;

  piVar3 = (int *)((int)register0x000001c0 + -0x75c0);

  piVar2 = (int *)((int)register0x000001c0 + -0x75b0);

  puVar1 = (u32 *)((int)register0x000001c0 + -0x75c8);

  do {

    if (*piVar3 != 0) {

      func_00102EC0((unsigned char *)PS2_PTR(*piVar3));

      *piVar3 = 0;

    }

    if (*piVar2 != 0) {

      func_00102EC0((unsigned char *)PS2_PTR(*piVar2));

      *piVar2 = 0;

    }

    iVar4 = iVar4 + 1;

    *puVar1 = 0;

    piVar3 = piVar3 + 1;

    piVar2 = piVar2 + 1;

    puVar1 = puVar1 + 1;

  } while (iVar4 < 2);

  return;

}



/* 0x0037DDD0, 0x1B4 bytes. */

void func_0037DDD0(int param_1, int param_2, int param_3, int param_4)

{

    int aiStack_8[2];

    u8 auStack_20[24];

    int iVar1;

    int iVar2;

    int iVar3;

    int * piVar4;



  

  if (600000 < param_3) {

    param_3 = 600000;

  }

  aiStack_8[1] = param_4 * 10;

  aiStack_8[0] = (int)param_3;

  if (600000 < aiStack_8[1]) {

    aiStack_8[1] = 600000;

  }

  func_002C7310(0x88,0x8c,0,0xf0,0x42,param_2,1);

  iVar2 = 0;

  iVar1 = 0x94;

  piVar4 = aiStack_8;

  iVar3 = 0x99;

  do {

    func_001ABEA0((unsigned char *)PS2_PTR(param_1),7,0xa8,iVar1,0,0x80,0x16,0, ((int *)PS2_PTR(0x45D0A8))[iVar2] * 0x18, 0x80, 0x16, param_2, 1, 0);

    func_001204B0(auStack_20,PS2_PTR(0x459500),*piVar4);

    (*(u8 *)(g_0056CCC8 + 0x0)) = (u8)param_2;

    (*(u8 *)(g_0056CCC8 + 0x1)) = (*(u8 *)(g_0056CCC8 + 0x0));

    (*(u8 *)(g_0056CCC8 + 0x2)) = (*(u8 *)(g_0056CCC8 + 0x0));

    (*(u8 *)(g_0056CCC8 + 0x3)) = (*(u8 *)(g_0056CCC8 + 0x0));

    func_002C4F40(16.0f,(char *)(auStack_20),0x108,iVar3,1,0,6);

    (*(u8 *)(g_0056CCC8 + 0x0)) = 0x80;

    iVar2 = iVar2 + 1;

    iVar1 = iVar1 + 0x18;

    (*(u8 *)(g_0056CCC8 + 0x1)) = 0x80;

    piVar4 = piVar4 + 1;

    (*(u8 *)(g_0056CCC8 + 0x2)) = 0x80;

    (*(u8 *)(g_0056CCC8 + 0x3)) = 0x80;

    iVar3 = iVar3 + 0x18;

  } while (iVar2 < 2);

  return;

}



/* 0x0038B5C0, 0x1BC bytes. */

void func_0038B5C0(void)

{

    int iVar1;

    long long lVar3;

    int * piVar4;

    unsigned long long uVar2;



  

  iVar1 = PS2_ADDR(func_0038C6E0());

  iVar1 = iVar1 + *(int *)((u8 *)PS2_PTR(iVar1) + 0x68c) * 0x184;

  piVar4 = (int *)PS2_PTR((iVar1 + 0x80));

  (*(u32 *)(g_007B9E70 + 0x0)) = func_002F34E0(*(u32 *)((u8 *)PS2_PTR(iVar1) + 0x80));

  (*(u32 *)(g_007B9E70 + 0x24)) = func_002F41E0(*piVar4);

  (*(u32 *)(g_007B9E70 + 0x28)) = *(int *)((u8 *)PS2_PTR(iVar1) + 0x88);

  (*(u32 *)(g_007B9E70 + 0x2C)) = 0;

  (*(u32 *)(g_007B9E70 + 0xC4)) = (u32)((*(u32 *)(g_007B9E70 + 0x24)) != (*(u32 *)(g_007B9E70 + 0x28)));

  func_0038B560(*piVar4,(unsigned int *)(g_007B9E74));

  iVar1 = 0;

  if (0 < (*(u32 *)(g_007B9E70 + 0x28)) - (*(u32 *)(g_007B9E70 + 0x24))) {

    do {

      func_0019C170(*piVar4,(*(u32 *)(g_007B9E70 + 0x24)) + iVar1 + 1 & 0xff,1);

      iVar1 = iVar1 + 1;

    } while (iVar1 < (*(u32 *)(g_007B9E70 + 0x28)) - (*(u32 *)(g_007B9E70 + 0x24)));

  }

  if ((*piVar4 < 0x1c) && (9 < (*(u32 *)(g_007B9E70 + 0x28)))) {

    uVar2 = func_002F4080(*piVar4);

    lVar3 = func_002FB2A0(uVar2);

    if (lVar3 != 0) {

      func_00328A00(*piVar4,1);

    }

  }

  func_0038B560(*piVar4,(unsigned int *)(g_007B9E84));

  (*(u32 *)(g_007B9E70 + 0x14)) = (*(u32 *)(g_007B9E70 + 0x14)) - (*(u32 *)(g_007B9E70 + 0x4));

  (*(u32 *)(g_007B9E70 + 0x18)) = (*(u32 *)(g_007B9E70 + 0x18)) - (*(u32 *)(g_007B9E70 + 0x8));

  (*(u32 *)(g_007B9E70 + 0x1C)) = (*(u32 *)(g_007B9E70 + 0x1C)) - (*(u32 *)(g_007B9E70 + 0xC));

  (*(u32 *)(g_007B9E70 + 0x20)) = (*(u32 *)(g_007B9E70 + 0x20)) - (*(u32 *)(g_007B9E70 + 0x10));

  return;

}



/* 0x0039D9D0, 0x1A0 bytes. */

void func_0039D9D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14)

{

  if (param_13 == 0) {

    func_002C80A0(param_1, param_2, param_3, param_4, param_5, (u8)param_10, param_11);

  }

  else if (param_14 == 0) {

    func_002C8500(param_1, param_2, param_3, param_4, param_5, (u8)param_10, param_11);

  }

  else {

    func_002C90E0(param_1, param_2, param_3, param_4, param_5, (u8)param_10, param_11);

  }

  if ((long long)param_8 < 0) {

    (*(float *)(g_0056CCA4 + 0x1C)) = (float)(param_8 & 0xffffffff);

    (*(float *)(g_0056CCA4 + 0x20)) = (float)(param_8 & 0xffffffff);

  }

  else {

    (*(float *)(g_0056CCA4 + 0x1C)) = (float)(int)param_8;

    (*(float *)(g_0056CCA4 + 0x20)) = (float)(int)param_8;

  }

  (*(u32 *)(g_0056CCA4 + 0x0)) = param_9;

  (*(u32 *)(g_0056CCA4 + 0x4)) = param_9;

  (*(u32 *)(g_0056CCA4 + 0x8)) = param_9;

  (*(u32 *)(g_0056CCA4 + 0xC)) = param_9;

  func_00146B40((const unsigned char *)PS2_PTR(param_12),param_1 + param_6,param_2 + param_7,param_4 + param_6 * -2,param_8,param_11,

               0);

  (*(float *)(g_0056CCA4 + 0x1C)) = 16.0f;

  (*(float *)(g_0056CCA4 + 0x20)) = 16.0f;

  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

  return;

}



/* MISSING ['0x45d7fc'] */



/* 0x003B69A0, 0x320 bytes. */

void func_003B69A0(void)

{

    u32 auStack_20[8];

    u8 * iVar3;

    int iVar8;

    long long lVar10;

    long long lVar5;

    long long lVar6;

    long long lVar7;

    u32 * puVar9;

    u32 uVar1;

    u32 uVar11;

    u32 uVar2;

    u32 uVar4;



  

  iVar3 = func_003B5E90();

  uVar1 = *(u32 *)(iVar3 + 0x724);

  auStack_20[4] = (*(u32 *)(g_0041C160 + 0x0));

  auStack_20[5] = (*(u32 *)(g_0041C160 + 0x4));

  auStack_20[6] = (*(u32 *)(g_0041C160 + 0x8));

  auStack_20[7] = (*(u32 *)(g_0041C160 + 0xC));

  auStack_20[0] = (*(u32 *)(g_0041C160 + 0x10));

  auStack_20[1] = (*(u32 *)(g_0041C160 + 0x14));

  auStack_20[2] = (*(u32 *)(g_0041C160 + 0x18));

  auStack_20[3] = (*(u32 *)(g_0041C160 + 0x1C));

  uVar4 = func_00327870();

  lVar5 = func_00327D50();

  uVar11 = 0;

  lVar10 = -1;

  do {

    if ((((uVar11 < 0x19f) && (lVar6 = func_002F4080(uVar11), lVar5 == lVar6)) && (uVar1 != uVar11))

       && (lVar6 = func_003C0830(uVar11), lVar6 != 0)) {

      iVar8 = 0;

      puVar9 = auStack_20;

      do {

        if (*puVar9 == 0x19f) {

          auStack_20[iVar8] = uVar11;

          break;

        }

        lVar6 = func_002F34E0(*puVar9);

        lVar7 = func_002F34E0(uVar11);

        uVar2 = auStack_20[2];

        if (lVar6 < lVar7) {

          if (iVar8 == 0) {

            auStack_20[3] = auStack_20[2];

            auStack_20[2] = auStack_20[1];

            auStack_20[1] = auStack_20[0];

          }

          else if (iVar8 == 1) {

            auStack_20[3] = auStack_20[2];

            auStack_20[2] = auStack_20[1];

          }

          else {

            auStack_20[3] = auStack_20[2];

          }

          auStack_20[3] = uVar2;

          auStack_20[iVar8] = uVar11;

          break;

        }

        iVar8 = iVar8 + 1;

        puVar9 = puVar9 + 1;

      } while (iVar8 < 4);

    }

    uVar11 = uVar11 + 1;

  } while ((int)uVar11 < 0x19f);

  iVar8 = 1;

  puVar9 = auStack_20;

  auStack_20[4] = auStack_20[0];

  do {

    puVar9 = puVar9 + 1;

    uVar1 = *puVar9;

    if (uVar4 == uVar1) {

      auStack_20[5] = uVar1;

      break;

    }

    lVar5 = func_002F42F0(uVar1);

    if (lVar10 < lVar5) {

      auStack_20[5] = uVar1;

      lVar10 = lVar5;

    }

    iVar8 = iVar8 + 1;

  } while (iVar8 < 4);

  iVar8 = 1;

  puVar9 = auStack_20;

  do {

    puVar9 = puVar9 + 1;

    uVar1 = *puVar9;

    if (auStack_20[5] != uVar1) {

      if (auStack_20[6] == 0x19f) {

        auStack_20[6] = uVar1;

      }

      else {

        auStack_20[7] = uVar1;

      }

    }

    iVar8 = iVar8 + 1;

  } while (iVar8 < 4);

  if ((auStack_20[6] != 0x19f) && (auStack_20[7] != 0x19f)) {

    lVar10 = func_002F4DD0(auStack_20[6]);

    lVar5 = func_002F4DD0(auStack_20[7]);

    uVar1 = auStack_20[6];

    if (lVar10 < lVar5) {

      auStack_20[6] = auStack_20[7];

      auStack_20[7] = uVar1;

    }

  }

  iVar8 = 0;

  puVar9 = auStack_20 + 4;

  do {

    uVar1 = *puVar9;

    *(u32 *)(iVar3 + 0x72c) = 0x19f;

    if (uVar1 < 0x19f) {

      *(u32 *)(iVar3 + 0x72c) = uVar1;

    }

    iVar8 = iVar8 + 1;

    iVar3 = iVar3 + 4;

    puVar9 = puVar9 + 1;

  } while (iVar8 < 4);

  return;

}

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */



/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */



/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */



/* 0x003D47A0, 0x4C8 bytes. */

void func_003D47A0(int param_1, int param_2, int param_3, int param_4)

{

    int iVar10;

    int iVar11;

    int iVar5;

    int iVar7;

    int iVar8;

    int iVar9;

    int uVar1;

    u32 uVar12;

    int uVar2;

    int uVar3;

    int uVar4;

    unsigned long long uVar6;



  

  iVar5 = PS2_ADDR(func_003766C0());

  iVar7 = iVar5 + param_1 * 0x38;

  if (*(char *)((u8 *)PS2_PTR(iVar7) + 0xbc) != '\0') {

    iVar5 = iVar5 + param_1 * 0x48;

    uVar3 = *(u16 *)((u8 *)PS2_PTR(iVar5) + 0x4b4);

    uVar4 = *(u16 *)((u8 *)PS2_PTR(iVar5) + 0x4b2);

    uVar1 = *(u8 *)((u8 *)PS2_PTR(iVar5) + 0x4b6);

    uVar2 = *(u8 *)((u8 *)PS2_PTR(iVar5) + 0x4b7);

    func_002C7310(param_2,param_3,0,0xec,0xd1,param_4,1);

    iVar11 = (int)param_2;

    iVar8 = (int)param_3;

    func_003D3CD0((char *)PS2_PTR(iVar7 + 0xbd),(char *)PS2_PTR(iVar7 + 0xc6),iVar11 + 0x11,iVar8 + 0x1d,1,0x14,6);

    func_003D3B50(iVar11 + 0xa4,iVar8 + 4,1,0x40,0x40,*(u8 *)((u8 *)PS2_PTR(iVar7) + 0xea));

    iVar5 = iVar11 + 0x11;

    iVar10 = iVar8 + 0x35;

    iVar9 = 0;

    do {

      uVar6 = PS2_ADDR(func_00376810());

      func_001ABEA0((unsigned char *)PS2_PTR(uVar6),0x32,iVar5,iVar10,0,0x48,0x10,0, 0, 0x48, 0x10, param_4 & 0xff, 1, 0);

      iVar9 = iVar9 + 1;

      iVar10 = iVar10 + 0x12;

    } while (iVar9 < 3);

    iVar10 = iVar8 + 0x71;

    iVar9 = 0;

    do {

      uVar6 = PS2_ADDR(func_00376810());

      func_001ABEA0((unsigned char *)PS2_PTR(uVar6),0x2f,iVar5,iVar10,0,0x38,0x10,0, 0, 0x38, 0x10, param_4 & 0xff, 1, 0);

      iVar9 = iVar9 + 1;

      iVar10 = iVar10 + 0x12;

    } while (iVar9 < 4);

    func_003B55E0(iVar5,iVar10,0,1);

    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

    iVar5 = iVar11 + 0x65;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    uVar6 = PS2_ADDR(func_00372DD0(*(u32 *)((u8 *)PS2_PTR(iVar7) + 0xe0)));

    func_00146270((const unsigned char *)PS2_PTR(uVar6),iVar5,iVar8 + 0x35,1,0);

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

    uVar6 = PS2_ADDR(func_00376810());

    func_001ABEA0((unsigned char *)PS2_PTR(uVar6),0x33,iVar5,iVar8 + 0x45,0,0x70,0x14,0, 0, 0x70, 0x14, param_4 & 0xff, 1, 0);

    uVar6 = PS2_ADDR(func_00376810());

    func_001ABEA0((unsigned char *)PS2_PTR(uVar6),0x34,iVar11 + 0x79,iVar8 + 0x46,0,0x48,0x10,0, *(u8 *)((u8 *)PS2_PTR(iVar7) + 0xe6) * 16, 0x48, 0x10, param_4 & 0xff, 1, 0);

    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    uVar6 = PS2_ADDR(func_00372DF0(*(u8 *)((u8 *)PS2_PTR(iVar7) + 0xe9)));

    func_00146270((const unsigned char *)PS2_PTR(uVar6),iVar5,iVar8 + 0x59,1,0);

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

    uVar12 = func_003D3E40(uVar4,0);

    func_001A85D0(uVar12,0,1.0f,iVar5,iVar8 + 0x75,0,0xd,0,0x60,1);

    uVar12 = func_003D3E40(uVar3,1);

    func_001A85D0(uVar12,0,1.0f,iVar5,iVar8 + 0x87,0,0xe,0,0x60,1);

    uVar12 = func_003D3E40(uVar1,2);

    func_001A85D0(uVar12,0,1.0f,iVar5,iVar8 + 0x99,0,0xf,0,0x60,1);

    uVar12 = func_003D3E40(uVar2,3);

    func_001A85D0(uVar12,0,1.0f,iVar5,iVar8 + 0xab,0,0x10,0,0x60,1);

    func_003B5300(*(u8 *)((u8 *)PS2_PTR(iVar7) + 0xe8),iVar11 + 100,iVar8 + 0xb7,0,1);

  }

  return;

}



/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */



/* 0x003D6F90, 0x468 bytes. */

void func_003D6F90(void)

{

    int zb_10[4];

    int bVar2;

    int iStack_14;

    int iStack_18;

    int iStack_30;

    int iStack_4c;

    int iStack_50;

    int iVar1;

    int iVar10;

    int iVar4;

    int iVar7;

    int iVar8;

    long long lVar11;

    long long lVar5;

    int sVar3;

    int uStack_1;

    int uStack_2;

    unsigned long long uVar6;

    u32 uVar9;



  

  iVar4 = PS2_ADDR(func_003766C0());

  bVar2 = false;

  uStack_1 = 0x80;

  if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x84) != 1) {

    if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x84) != 0) goto LAB_003d7210;

    bVar2 = true;

    uStack_1 = 0x40;

  }

  iVar1 = *(int *)((u8 *)PS2_PTR(iVar4) + 0x94);

  iStack_50 = iVar1 * 0xd;

  lVar11 = (long long)iStack_50;

  iStack_50 = iStack_50 + 0x34;

  iStack_4c = iStack_50 >> 0x1f;

  if (iStack_50 < 0x8e) {

    lVar5 = (long long)iStack_50;

  }

  else {

    iStack_50 = 0x8e;

    iStack_4c = 0;

    lVar5 = 0x8e;

  }

  if (lVar11 < lVar5) {

    do {

      iVar10 = (int)lVar11;

      iVar7 = iVar10 + iVar1 * -0xd;

      iVar8 = iVar7 % 0xd;

      if (iVar8 == 0) {

        func_001AE550(1.0f,(void *)PS2_PTR(iVar4 + (iVar7 / 0xd) * 0x14 + 0xa4c),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_2),0);

      }

      sVar3 = (*(short *)((u8 *)zb_10 + 2));

      iVar8 = (int)(*(short *)((u8 *)zb_10 + 0)) + iVar8 * 0x22;

      if ((((!bVar2) && (*(char *)((u8 *)PS2_PTR(iVar4) + 0x99) == '\0')) &&

          (*(int *)((u8 *)PS2_PTR(iVar4) + 0x8c) == iVar10 % 0xd)) && (*(int *)((u8 *)PS2_PTR(iVar4) + 0x90) == iVar10 / 0xd)) {

        iStack_18 = (int)(*(short *)((u8 *)zb_10 + 2));

        iStack_14 = iVar8;

      }

      uVar6 = PS2_ADDR(func_00376810());

      func_001ABEA0((unsigned char *)PS2_PTR(uVar6),0x22,iVar8,sVar3,0,0x20,0x20,0, 0, 0x20, 0x20, uStack_1, 1, 0);

      func_003D3F80(iVar8,sVar3,uStack_1,1,lVar11,0);

      lVar11 = (long long)(iVar10 + 1);

    } while (lVar11 < CONCAT44(iStack_4c,iStack_50));

  }

  if ((!bVar2) && (*(char *)((u8 *)PS2_PTR(iVar4) + 0x99) == '\0')) {

    func_003D4600(iStack_14 + -7,iStack_18 + -7,0x2e,0x2e,1,iVar4 + 0x98c);

  }

  if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x9a4) == 3) {

    func_001A3460(0x1d8,0xd5,0,0x10,0x86,uStack_1,0xb,4, iVar1, 1);

  }

LAB_003d7210:

  func_001AE550(1.0f,(void *)PS2_PTR(iVar4 + 0x9c0),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);

  uVar9 = 0xffffffff;

  if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x84) == 0) {

    if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x88) == 1) {

      uVar9 = (u32)*(u8 *)((u8 *)PS2_PTR(iVar4) + 0x434);

    }

    else if (*(int *)((u8 *)PS2_PTR(iVar4) + 0x88) == 0) {

      uVar9 = (u32)*(u8 *)((u8 *)PS2_PTR(iVar4) + 0x433);

    }

  }

  else {

    uVar9 = *(int *)((u8 *)PS2_PTR(iVar4) + 0x8c) + *(int *)((u8 *)PS2_PTR(iVar4) + 0x90) * 0xd;

  }

  if ((-1 < (int)uVar9) && ((int)uVar9 < 0x8e)) {

    func_002C7310((*(short *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,0xd8,0x48,uStack_1,1);

    func_003D3F80((*(short *)((u8 *)zb_10 + 0)) + 0x88,(*(short *)((u8 *)zb_10 + 2)) + 4,uStack_1,1,uVar9,1);

    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    uVar6 = PS2_ADDR(func_00372DB0(uVar9));

    func_00146B40((const unsigned char *)PS2_PTR(uVar6),(*(short *)((u8 *)zb_10 + 0)) + 0x10,(*(short *)((u8 *)zb_10 + 2)) + 0x1c,0x70,0x10,1,0);

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

  }

  iVar4 = *(int *)((u8 *)PS2_PTR(iVar4) + 0x84);

  if (iVar4 == 0) {

    iStack_30 = 399;

  }

  else if (iVar4 == 1) {

    iStack_30 = 0x18e;

  }

  func_001A7DC0((const char *)(((u8 *)PS2_PTR(((ps2ptr *)g_0043C120)[iStack_30]))),0x80,1);

  return;

}



/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */



/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */



/* 0x003EBE60, 0x18C bytes. */

void func_003EBE60(void)

{

    u32 auStack_70[28];

    int bVar2;

    int iVar1;

    int iVar3;

    int iVar8;

    long long lVar6;

    long long lVar7;

    int * piVar4;

    u32 * puVar9;

    unsigned long long uVar5;



  

  uVar5 = func_003EA0C0();

  lVar6 = func_003EA140();

  iVar3 = func_002F7D90(0,0x2f8160,uVar5,0,0,0);

  piVar4 = (int *)func_002F7B10();

  iVar8 = 0;

  if (0 < iVar3) {

    do {

      iVar1 = *piVar4;

      if (iVar1 == 2) {

        func_002F7610(iVar1);

      }

      else if (iVar1 == 10) {

        func_002F7610(iVar1);

      }

      else if (iVar1 == 0xc) {

        func_002F7610(iVar1);

      }

      else {

        func_002F7410(iVar1);

      }

      iVar8 = iVar8 + 1;

      piVar4 = piVar4 + 1;

    } while (iVar8 < iVar3);

  }

  func_002FAFC0(uVar5);

  func_002FB7C0(uVar5);

  iVar3 = func_002FB320(uVar5,(int *)(auStack_70));

  iVar8 = 0;

  if (0 < iVar3) {

    puVar9 = auStack_70;

    do {

      bVar2 = false;

      if (-1 < lVar6) {

        lVar7 = func_0030AB90();

        bVar2 = lVar6 < lVar7;

      }

      if ((bVar2) && (lVar7 = func_002F8CB0(lVar6), lVar7 != 0)) {

        func_0030AF20(*puVar9,lVar6);

      }

      func_00323840(*puVar9);

      iVar8 = iVar8 + 1;

      puVar9 = puVar9 + 1;

    } while (iVar8 < iVar3);

  }

  func_002F8D20(uVar5);

  func_002F8E80(uVar5,0x19f);

  return;

}



/* 0x003ED480, 0x1F0 bytes. */

void func_003ED480(void)

{

    u32 auStack_150[28];

    u32 auStack_70[28];

    u32 auStack_e0[28];

    int bVar1;

    int iVar10;

    int iVar11;

    int iVar12;

    int iVar2;

    int iVar4;

    long long lVar5;

    long long lVar6;

    long long lVar7;

    int * piVar3;

    u32 * puVar13;

    u32 * puVar8;

    u32 * puVar9;



  

  lVar5 = func_003EA1A0();

  iVar2 = func_002F7D90(0,0x2f8160,lVar5,0,0,0);

  piVar3 = (int *)func_002F7B10();

  iVar10 = 0;

  if (0 < iVar2) {

    do {

      if (*piVar3 == 0x11) {

        func_002F7610(*piVar3);

      }

      else if (*piVar3 == 0x13) {

        func_002F7610(*piVar3);

      }

      else {

        func_002F7410(*piVar3);

      }

      iVar10 = iVar10 + 1;

      piVar3 = piVar3 + 1;

    } while (iVar10 < iVar2);

  }

  func_002FAFC0(lVar5);

  func_002FB7C0(lVar5);

  iVar2 = func_002FB320(lVar5,(int *)(auStack_70));

  iVar10 = 0;

  if (0 < iVar2) {

    puVar13 = auStack_70;

    do {

      iVar4 = func_0030C4E0(*puVar13,(int *)(auStack_e0));

      iVar11 = 0;

      iVar12 = 0;

      if (0 < iVar4) {

        puVar9 = auStack_e0;

        puVar8 = auStack_150;

        do {

          lVar6 = func_0030AFF0(*puVar9);

          bVar1 = false;

          if (-1 < lVar6) {

            lVar7 = func_0030AB90();

            bVar1 = lVar6 < lVar7;

          }

          if (((bVar1) && (lVar7 = func_002F8CB0(lVar6), lVar7 != 0)) && (lVar6 != lVar5)) {

            *puVar8 = (int)lVar6;

            iVar11 = iVar11 + 1;

            puVar8 = puVar8 + 1;

          }

          iVar12 = iVar12 + 1;

          puVar9 = puVar9 + 1;

        } while (iVar12 < iVar4);

      }

      iVar4 = func_0030CB00(iVar11);

      func_0030AF20(*puVar13,auStack_150[iVar4]);

      func_00323840(*puVar13);

      iVar10 = iVar10 + 1;

      puVar13 = puVar13 + 1;

    } while (iVar10 < iVar2);

  }

  func_002F8D20(lVar5);

  func_002F8E80(lVar5,0x19f);

  return;

}



/* 0x003EDD00, 0x134 bytes. */

void func_003EDD00(void)

{

    u32 auStack_70[28];

    int iVar1;

    int iVar5;

    int * piVar2;

    u32 * puVar6;

    unsigned long long uVar3;

    unsigned long long uVar4;



  

  uVar3 = func_003EA160();

  uVar4 = func_003EA0E0();

  iVar1 = func_002F7D90(0,0x2f8160,uVar3,0,0,0);

  piVar2 = (int *)func_002F7B10();

  iVar5 = 0;

  if (0 < iVar1) {

    do {

      if (*piVar2 == 0x9f) {

        func_002F7610(*piVar2);

      }

      else if (*piVar2 == 0) {

        func_002F7610(*piVar2);

      }

      else {

        func_002F7410(*piVar2);

      }

      iVar5 = iVar5 + 1;

      piVar2 = piVar2 + 1;

    } while (iVar5 < iVar1);

  }

  func_002FAFC0(uVar3);

  func_002FB7C0(uVar3);

  iVar1 = func_002FB320(uVar3,(int *)(auStack_70));

  iVar5 = 0;

  if (0 < iVar1) {

    puVar6 = auStack_70;

    do {

      func_0030AF20(*puVar6,uVar4);

      func_00323840(*puVar6);

      iVar5 = iVar5 + 1;

      puVar6 = puVar6 + 1;

    } while (iVar5 < iVar1);

  }

  func_002F8D20(uVar3);

  func_002F8E80(uVar3,0x19f);

  return;

}



/* 0x003F0CE0, 0x1D4 bytes. */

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

  if (*(int *)(param_7 * 4 + param_3 + 0x120) != 0) {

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

