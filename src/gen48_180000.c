/*
 * gen48_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
int func_002D07E0();
u8 * func_00244BE0(int param_1);
u8 * func_0029B100(int param_1);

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
int func_00174020();
int func_00177530();
int func_001811A0(int, float *, u8 *, u8 *, u8 *, u8 *, int);
int func_0018D500();
void func_001ACA70(u8 *b, u8 *kind, float *pos, float *dir, u8 *unit);
void func_001AD0F0(float, int);
int func_001C1900();
int func_001C2270();
int func_001C28E0();
int func_001C2D30();
int func_001C3250();
int func_001C3AB0();
int func_001C4050(float, float, int, int, float *, int, int);
int func_001C4200(float, float, int, int, int, int, int);
int func_001C43A0();
int func_001C45E0();
int func_001C5640();
int func_001C5A00();
int func_001C6230();
int func_001C64E0();
int func_001EB2E0();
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
void func_0024C240(float);
int func_00254330();
int func_00254470();
void func_00254610(float, int);
int func_00254A60();
int func_00254C60();
int func_00257CD0();
int func_00258310();
int func_002586E0();
int func_0025B880();
int func_0025C3C0();
int func_0025C850();
int func_002649C0();
int func_00266370();
void func_0028EED0(float *out);
int func_00295070();
int func_002969B0();
int func_00296F20();
int func_002A6A00();
int func_002AFC20();
int func_002BAE40();
int func_002BAF90();
int func_002BD220();
int func_002BFD30();
int func_002C0010();
int func_002C0C80();
int func_002C1CC0();
int func_002CE1B0();
int func_002E9FA0();
int func_002F00F0();
int func_002F7D90();
int func_00412020();
int func_00412490();
int func_001206B0(int param_1, int p1);
int func_001207E0(int param_1, int [16]);
void func_00120928(char *to, const char *from);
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
void func_001806C0(u8 *param_1);
void func_001809C0(u8 *param_1);
void func_001882F0(u16 *param_1);
void func_001887A0(u16 *param_1);
void func_0018AF30(void);
int func_0018D180(u8 *param_1, int param_2);
void func_0018D2E0(u8 *param_1, int param_2);
int func_00191570(int param_1, int param_2, int param_3);
int func_00191DE0(int param_1, int param_2, int param_3);
int func_001924E0(int param_1, int param_2, int param_3);
int func_001929D0(int param_1, int param_2, int param_3);
void func_001BB7F0(int param_1);
void func_001C2540(float param_1, u8 *param_2, u8 *param_3, int param_4, float *param_5, int param_6);
void func_001C3800(u32 *param_1, int param_2);
void func_001C3890(float *param_1, int param_2);
void func_001C46F0(u8 *param_1, float *param_2);
void func_001C4D10(int param_1, float *param_2);
void func_001C5E20(u8 *param_1, u8 *param_2);
void func_001C66C0(u8 *param_1);
void func_001D1B50(u8 *param_1);
int func_001D6B60(float param_1);
int func_001D77F0(void);
void func_001D78D0(int p0);
int func_001DBAD0(int param_1, int param_2);
void func_001DBBC0(int p0, int p1);
void func_001EB630(u8 *param_1);
void func_001EBFC0(u8 *param_1, int param_2);
void func_001EC210(u8 *param_1);
void func_001EC3C0(u8 *param_1);
void func_001EC450(u8 *param_1);
void func_001EC530(u8 *param_1);
void func_001EC5C0(u8 *param_1);
int func_001ED100(int param_1, int param_2, int param_3);
int func_001ED580(int param_1);
void func_001EDE10(u8 *param_1, int param_2);
void func_001EDFB0(u8 *param_1, int param_2);
int func_001EE150(int param_1);
void func_001EE570(int param_1);
void func_001EE9C0(u8 *param_1, int param_2);
int func_001EF6B0(u8 *param_1, u8 *param_2, int param_3, int param_4);
int func_001EF900(u8 *param_1, u8 *param_2);
void func_00204920(void);
void func_00206080(u8 *param_1);
int func_00206290(u8 *param_1);
int func_00207830(u8 *param_1);
void func_00207930(u8 *param_1);
int func_00208470(u32 *param_1);
int func_0020CC60(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_0020E740(int p0, int p1, int p2);
void func_00218E80(void);
int func_0021A630(void);
void func_002281B0(int *param_1, int param_2);
void func_002284E0(int param_1);
void func_00229140(void);
void func_00229340(int param_1, int param_2, int param_3);
int func_00229A40(u32 *param_1);
void func_0022A000(u32 *param_1, int param_2);
void func_0022A010(u32 *param_1, int *param_2, int param_3);
void func_0022A0E0(u32 *param_1, int param_2, int param_3);
void func_0022A1F0(u8 *param_1, int param_2, int param_3, int param_4);
int func_0022A480(u32 *param_1, u8 *param_2);
void func_0022A780(int param_1, int param_2);
int func_0022A9D0(int *param_1, u32 *param_2, short *param_3, int param_4);
int func_0022AF70(int *param_1, u8 *param_2);
int func_0022C370(u8 *param_1, u8 *param_2, float *param_3, int param_4);
int func_0022C9E0(u8 *param_1, int param_2, u8 *param_3, int *param_4);
void func_0022CD40(int param_1, int param_2, int param_3);
void func_0022CD70(int param_1, int param_2);
int func_0022CDA0(u8 *param_1, unsigned long long *param_2, int p2);
void func_0022ECD0(int param_1);
void func_0022F450(int param_1, int param_2);
void func_0022F4B0(int param_1, int param_2);
void func_0022F730(int param_1);
int func_00237800(int param_1);
int func_00238710(u8 *param_1);
void func_00239E60(u8 *param_1);
void func_0023E1D0(int param_1, u8 *param_2, int param_3, u16 *param_4);
u8 *func_00244BE0(int param_1);
void func_00244D20(u8 *param_1, u8 *param_2);
void func_002456C0(int param_1, int param_2, int param_3);
int func_002456F0(u8 *param_1, int param_2, u32 *param_3, int param_4);
void func_002457D0(int param_1);
void func_00245960(int param_1, int param_2);
void func_00245ED0(int param_1, u8 *param_2);
void func_00247410(void);
void func_002474A0(void);
void func_00247850(int param_1, int param_2);
void func_002478E0(int param_1, int param_2);
void func_002481C0(u8 *param_1, int param_2, int param_3);
void func_0024D3A0(int param_1, u8 *param_2);
void func_0024F6B0(int param_1, int param_2, int param_3);
void func_002554B0(u8 *param_1);
int func_00255620(u8 *param_1);
void func_00256310(u8 *param_1);
void func_00258050(u8 *param_1);
void func_002580C0(u8 *param_1);
int func_002582D0(u8 *param_1, int param_2);
void func_00258920(u8 *param_1);
int func_00258AC0(u8 *param_1);
void func_00259400(u8 *param_1);
int func_00259740(u8 *param_1);
void func_00262130(void);
int func_00271E70(u8 *param_1);
void func_0027A080(int param_1, u32 *param_2, int param_3, int param_4);
void func_0027E220(int param_1, int param_2);
int func_0027FC60(u8 *param_1);
void func_002861D0(int param_1, int param_2, int param_3, int param_4, int p4);
void func_00286230(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_002863C0(int param_1, int param_2);
void func_00286420(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8);
void func_002872B0(void);
void func_002875F0(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_00287A10(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_00288660(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6);
void func_00288990(void);
void func_00288AA0(void);
int func_0028CC20(int param_1, int param_2, int param_3, int param_4);
void func_0028D0D0(void);
void func_0028FB40(u8 *param_1);
int func_00291F10(u8 *param_1, float *param_2);
void func_00296340(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_00296930(int param_1, u8 *param_2, u8 *param_3);
void func_00297530(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_00297C00(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_00298670(int param_1, u8 *param_2, int param_3, int param_4, int param_5);
void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);
void func_00299B90(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13);
void func_0029A540(int p0, int p1, int p2, int p3);
void func_0029A610(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_0029A8F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
u8 *func_0029B100(int param_1);
void func_0029BBC0(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6);
void func_0029BEC0(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_0029C140(int param_1, int param_2, int p2);
void func_0029C2D0(int param_1, int param_2, int p2);
void func_0029C460(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_0029C690(int param_1, int param_2, int param_3);
void func_0029C800(int param_1, int param_2, u8 *param_3);
void func_0029C8B0(u8 *param_1);
void func_0029C930(u8 *param_1);
void func_0029D430(int p0, int p1, int p2, int p3, int p4, int p5);
void func_0029D4B0(int p0, int p1, int p2, int p3);
void func_0029D520(int param_1, int param_2, int param_3);
void func_0029D6F0(u8 *param_1);
void func_0029EC70(u8 *param_1);
void func_002A5D70(int param_1, int param_2, int param_3, int p3, int p4, int p5);
void func_002A63E0(int param_1, u32 *param_2);
void func_002A6430(void);
int func_002A85C0(void);
void func_002A85F0(int param_1, int param_2, int param_3, int param_4);
void func_002AA8D0(int param_1, int param_2, int *param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
void func_002AB0E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int *param_8, int param_9, int param_10);
void func_002ABB40(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002AC7F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002ACC30(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_002ACEC0(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_002AD0B0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_002AFA20(int param_1);
void func_002B4BA0(int param_1, int param_2, int p2, int p3, int p4, int p5);
void func_002B6120(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11);
void func_002B6340(int param_1, int param_2, int param_3, int param_4, int param_5, int p5);
void func_002B64D0(int param_1, int param_2, int param_3, int p3, int p4, int p5, int p6, int p7);
void func_002B6A30(int param_1, int param_2, int param_3, int p3, int p4, int p5, int p6, int p7);
int func_002B6F80(int param_1, int param_2);
int func_002B7200(int param_1);
int func_002B7C30(int param_1);
int func_002B89E0(int param_1);
int func_002B8BC0(int param_1, u32 *param_2, int param_3);
int func_002B9190(int param_1, u32 *param_2, int param_3, int param_4, int param_5);
void func_002B9CC0(int param_1);
int func_002BCC00(u32 *param_1, int param_2);
int func_002BCFA0(u8 *param_1, u8 *param_2, int param_3);
int func_002BF230(int param_1);
int func_002BF3E0(u8 *param_1, int param_2);
void func_002BFF70(u8 *param_1);
int func_002C0EE0(int param_1);
int func_002C1080(u8 *param_1, int param_2);
void func_002C1DC0(void);
int func_002C1EF0(int *param_1);
void func_002C5C60(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002C98E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
int func_002CA730(int param_1, int param_2);
int func_002CAA90(int param_1, int param_2);
void func_002CB550(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CC130(unsigned long long *param_1, int param_2, int param_3, int p3);
void func_002CD5E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_002CD940(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CDB70(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CEF60(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
void func_002CF370(int param_1, u8 *param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
void func_002CF670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
void func_002CFB80(int param_1, u8 *param_2, int param_3, int param_4, int param_5, u8 *param_6, int param_7);
void func_002CFF50(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CFF90(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CFFD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10, int param_11, int param_12);
void func_002D3490(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
void func_002D37C0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002D5C90(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002D5CB0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002D5CE0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
int func_002DC510(u8 *param_1, u32 *param_2);
void func_002DC5C0(u8 *param_1);
int func_002DCE20(float param_1, u8 *param_2);
int func_002DF700(int param_1, int param_2);
int func_002DF770(float param_1, u8 *param_2);
void func_002E05C0(int param_1, int param_2, int param_3);
void func_002E6070(int param_1, int param_2, int param_3, int param_4);
void func_002E74E0(void);
int func_002EE530(void);
int func_002EE540(void);
int func_002EE550(void);
int func_002EE560(void);
int func_002EE570(void);
int func_002EE580(void);
int func_002EE590(void);
int func_002EE5A0(void);
int func_002EE5B0(void);
int func_002EE5C0(void);
int func_002EE5D0(void);
int func_002EE5F0(void);
int func_002EE600(void);
void func_002EFA70(u8 *param_1, u32 *param_2);
void func_002F0490(int param_1);
void func_00320120(void);
int func_0036AA60(void);
void func_0036E740(int param_1);
void func_0036F9D0(int param_1, int param_2);
void func_0036FAE0(int param_1, int param_2);
void func_003764B0(void);
void func_003765C0(void);
void func_0037DDD0(int param_1, int param_2, int param_3, int param_4);
void func_00380E80(int p0, int p1, int p2, int p3, int p4, int p5);
void func_00381CA0(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_00383A80(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
int func_0038A010(u8 *param_1, u32 *param_2, int *param_3, u32 *param_4);
void func_0038B5C0(void);
void func_0038DC80(int param_1);
void func_0039D9D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14);
void func_0039DB70(void);
void func_0039EFB0(int param_1);
void func_003AEF30(int param_1);
void func_003B4180(int param_1, int param_2, int param_3, int param_4, int *param_5, u16 *param_6, u8 *param_7, int param_8);
void func_003B4F50(int param_1, int p1, int p2, int p3, int p4, int p5);
void func_003B69A0(void);
int func_003B9770(int param_1);
int func_003BB8E0(int param_1, int param_2);
void func_003BC150(void);
void func_003BCAE0(int param_1, int param_2);
void func_003BE110(void);
int func_003BF8F0(int param_1, int param_2);
void func_003D4500(int param_1, int param_2, int param_3, int param_4, int param_5, int p5, int p6, int p7);
void func_003D47A0(int param_1, int param_2, int param_3, int param_4);
void func_003D5080(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_003D54C0(void);
void func_003D5F60(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_003D6510(void);
void func_003D6F90(void);
void func_003DACA0(void);
void func_003DAF70(void);
void func_003DC300(void);
void func_003DDBD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
void func_003DE580(void);
void func_003DF5C0(int param_1, int param_2, int param_3, u32 *param_4, u32 *param_5);
void func_003E3520(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003E3770(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003E3ED0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003EBE60(void);
void func_003ED480(void);
void func_003EDD00(void);
void func_003EE4E0(void);
void func_003EEAE0(void);
void func_003EF930(int param_1, int p1, int p2, int p3, int p4, int p5);
void func_003F0CE0(int param_1, int param_2, u8 *param_3, int param_4, int param_5, int param_6, int param_7);

/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */

/* 0x0017E040, 0x1C bytes. */
void func_0017E040(int param_1)
{
  func_0017DF30(param_1,0);
  return;
}

/* 0x0017E080, 0x1C bytes. */
void func_0017E080(int param_1)
{
  func_0017DF30(param_1,1);
  return;
}

/* 0x0017E110, 0x1C bytes. */
void func_0017E110(int param_1)
{
  func_0017E0C0(param_1,0xf);
  return;
}

/* 0x001817E0, 0x738 bytes. */
void func_001817E0(void)
{
    int zb_dd0[4];
    int zb_28[4];
    int zb_20[4];
    int zb_10[4];
    int zb_c[4];
    int zb_8[4];
    float afStack_6f4[433];
    int aiStack_db4[432];
    u8 auStack_de0[16];
    u8 auStack_df0[16];
    int bVar1;
    int bVar2;
    int bVar4;
    float fStack_4;
    float fVar17;
    int iVar16;
    int iVar18;
    int iVar5;
    long long lVar7;
    float * pfVar11;
    float * pfVar12;
    int * piVar10;
    int * piVar13;
    unsigned long long * puVar6;
    float uStack_18[2];
    float uStack_30[2];
    u32 uStack_db8;
    u32 uStack_dbc;
    u32 uStack_dc0;
    u32 uStack_dc4;
    u32 uStack_dc8;
    u32 uVar14;
    u32 uVar15;
    u32 uVar3;
    unsigned long long uVar8;
    u32 uVar9;

  
  bVar1 = (*(u32 *)(g_006AA5E0 + 0x0)) != 0;
  if (bVar1) {
    (*(u32 *)(g_006AA5E0 + 0x0)) = 0;
  }
  (*(u32 *)((u8 *)zb_28 + 4)) = 0;
  (*(u32 *)((u8 *)zb_28 + 0)) = 0;
  (*(u32 *)((u8 *)zb_dd0 + 0)) = (*(u32 *)(g_00574E70 + 0x0));
  uStack_dc8 = (*(u32 *)(g_00574E70 + 0x8));
  uStack_dc4 = (*(u32 *)(g_00574E70 + 0xC));
  (*(u32 *)((u8 *)zb_dd0 + 4)) = 0;
  iVar5 = PS2_ADDR(func_0035DCD0(0));
  if ((*(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80) & 0x20000) == 0) {
    puVar6 = (unsigned long long *)PS2_PTR((iVar5 + 0x28));
  }
  else {
    puVar6 = (unsigned long long *)PS2_PTR((iVar5 + 0x30));
  }
  uVar8 = *puVar6;
  *(unsigned long long *)uStack_18 = uVar8;
  iVar16 = (int)uStack_18[0];
  iVar18 = (int)uStack_18[1];
  (*(u8 *)((u8 *)zb_8 + 0)) = (u8)(iVar16 / 5000);
  (*(u32 *)((u8 *)zb_8 + 1)) = (u8)(iVar18 / 5000);
  *(unsigned long long *)uStack_18 = uVar8;
  (*(int *)((u8 *)zb_20 + 0)) = func_00190D60((unsigned char *)(((void *)((u8 *)zb_8 + 0))));
  iVar5 = PS2_ADDR(func_0035DCD0(0));
  if ((*(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80) & 0x4000000) != 0) {
    (*(u8 *)((u8 *)zb_10 + 0)) = (u8)(iVar16 / 1000);
    (*(u32 *)((u8 *)zb_10 + 1)) = (u8)(iVar18 / 1000);
    (*(u32 *)((u8 *)zb_28 + 0)) = func_001F0600((unsigned char *)(((void *)((u8 *)zb_10 + 0))),auStack_df0);
  }
  if (((*(u32 *)(g_00669F60 + 0x0)) & 2) == 0) {
    if ((*(int *)((u8 *)zb_20 + 0)) < 1) {
      lVar7 = func_00190590((unsigned char *)(((void *)((u8 *)zb_8 + 0))),0x8000);
      if (lVar7 == 0) {
        fStack_4 = 7500.0f;
      }
      else {
        fStack_4 = 4500.0f;
      }
    }
    else {
      fStack_4 = 4000.0f;
    }
    (*(u32 *)((u8 *)zb_20 + 4)) = 0xffffffff;
  }
  else {
    uStack_dc0 = (*(u32 *)(g_005754A0 + 0x0));
    uStack_db8 = (*(u32 *)(g_005754A0 + 0x8));
    aiStack_db4[0] = (*(u32 *)(g_005754A0 + 0xC));
    uStack_dbc = 0;
    iVar5 = PS2_ADDR(func_0035DCD0(1));
    if ((*(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80) & 0x20000) == 0) {
      puVar6 = (unsigned long long *)PS2_PTR((iVar5 + 0x28));
    }
    else {
      puVar6 = (unsigned long long *)PS2_PTR((iVar5 + 0x30));
    }
    uVar8 = *puVar6;
    *(unsigned long long *)uStack_30 = uVar8;
    iVar5 = (int)uStack_30[0];
    iVar16 = (int)uStack_30[1];
    (*(u8 *)((u8 *)zb_c + 0)) = (u8)(iVar5 / 5000);
    (*(u32 *)((u8 *)zb_c + 1)) = (u8)(iVar16 / 5000);
    *(unsigned long long *)uStack_30 = uVar8;
    (*(u32 *)((u8 *)zb_20 + 4)) = func_00190D60((unsigned char *)(((void *)((u8 *)zb_c + 0))));
    if (((*(u32 *)(g_00693A78 + 0x0)) & 0x4000000) != 0) {
      (*(u8 *)((u8 *)zb_10 + 0)) = (u8)(iVar5 / 1000);
      (*(u32 *)((u8 *)zb_10 + 1)) = (u8)(iVar16 / 1000);
      (*(u32 *)((u8 *)zb_28 + 4)) = func_001F0600((unsigned char *)(((void *)((u8 *)zb_10 + 0))),auStack_de0);
    }
    lVar7 = func_00190590((unsigned char *)(((void *)((u8 *)zb_8 + 0))),0x8000);
    if ((lVar7 == 0) && (lVar7 = func_00190590((unsigned char *)(((void *)((u8 *)zb_c + 0))),0x8000), lVar7 == 0)) {
      fStack_4 = 4000.0f;
    }
    else {
      fStack_4 = 3000.0f;
    }
  }
  func_001BB6E0(fStack_4,1);
  uVar14 = 0;
  uVar9 = 0;
  iVar16 = PS2_ADDR(g_00693970);
  uVar15 = 0;
  iVar5 = (*(u32 *)(g_00669F60 + 0x3C)) % 10;
  piVar13 = aiStack_db4 + 1;
  pfVar12 = afStack_6f4 + 1;
  do {
    uVar3 = *(u32 *)PS2_PTR((iVar16 + 0x80));
    bVar4 = false;
    if (((uVar3 & 1) != 0) && ((uVar3 & 0x8c40002) == 0)) {
      bVar4 = true;
    }
    if (((((bVar4) && ((*(u32 *)PS2_PTR((iVar16 + 0x84)) & 0x20000) == 0)) && ((uVar3 & 0x30) == 0)) &&
        ((uVar3 & 0x180) == 0)) &&
       ((((uVar3 & 0x20000) != 0 || (bVar1)) ||
        (((int)uVar15 % 10 == iVar5 || ((uVar3 & 0x8000) != 0)))))) {
      if ((uVar3 & 0x20000) == 0) {
        lVar7 = func_001811A0(iVar16,&fStack_4,(u8 *)(((void *)((u8 *)zb_dd0 + 0))),(u8 *)(((void *)((u8 *)zb_28 + 0))),(u8 *)(((void *)((u8 *)zb_20 + 0))),auStack_df0,1);
        if (lVar7 != 0) goto LAB_00181c60;
      }
      else {
        lVar7 = func_001811A0(iVar16,&fStack_4,(u8 *)(((void *)((u8 *)zb_dd0 + 0))),(u8 *)(((void *)((u8 *)zb_28 + 0))),(u8 *)(((void *)((u8 *)zb_20 + 0))),auStack_df0,0);
        if ((lVar7 == 0) &&
           (lVar7 = func_001811A0(iVar16,&fStack_4,(u8 *)(((void *)((u8 *)zb_dd0 + 0))),(u8 *)(((void *)((u8 *)zb_28 + 0))),(u8 *)(((void *)((u8 *)zb_20 + 0))),auStack_df0,1),
           lVar7 == 0)) {
          func_001B9A40(PS2_PTR(iVar16));
        }
        else {
LAB_00181c60:
          if ((*(char *)PS2_PTR((iVar16 + 0x7a)) != '\x03') || (lVar7 = func_00181020(PS2_PTR(iVar16)), lVar7 != 0)) {
            fVar17 = (float)func_00180F00(fStack_4,PS2_PTR(iVar16));
            bVar2 = *(u8 *)PS2_PTR((iVar16 + 0x74));
            *pfVar12 = fVar17;
            *piVar13 = iVar16;
            fStack_4 = fVar17;
            pfVar12 = pfVar12 + 1;
            piVar13 = piVar13 + 1;
            uVar14 = uVar14 + 1;
            uVar9 = uVar9 + bVar2 + 1;
          }
        }
      }
    }
    uVar15 = uVar15 + 1;
    iVar16 = iVar16 + 0x88;
  } while (uVar15 < 0x1ad);
  if (g_70000160 < uVar9) {
    uVar9 = 1;
    if (1 < uVar14) {
      do {
        if (uVar9 != 0) {
          pfVar11 = afStack_6f4 + uVar9;
          pfVar12 = afStack_6f4 + uVar9 + 1;
          piVar10 = aiStack_db4 + uVar9 + 1;
          piVar13 = aiStack_db4 + uVar9;
          uVar15 = uVar9;
          do {
            fVar17 = *pfVar12;
            if (*pfVar11 <= fVar17) break;
            iVar5 = *piVar10;
            *pfVar12 = *pfVar11;
            iVar16 = *piVar13;
            *pfVar11 = fVar17;
            uVar15 = uVar15 - 1;
            pfVar11 = pfVar11 + -1;
            fStack_4 = fVar17;
            pfVar12 = pfVar12 + -1;
            *piVar10 = iVar16;
            *piVar13 = iVar5;
            piVar10 = piVar10 + -1;
            piVar13 = piVar13 + -1;
          } while (uVar15 != 0);
        }
        uVar9 = uVar9 + 1;
      } while (uVar9 < uVar14);
    }
    uVar15 = 0;
    uVar9 = 0;
    if (uVar14 != 0) {
      piVar13 = aiStack_db4;
      do {
        piVar13 = piVar13 + 1;
        uVar15 = uVar15 + *(u8 *)PS2_PTR((*piVar13 + 0x74)) + 1;
        if (g_70000160 < uVar15) break;
        uVar9 = uVar9 + 1;
      } while (uVar9 < uVar14);
    }
    if (uVar9 < uVar14) {
      piVar13 = aiStack_db4 + uVar9 + 1;
      uVar15 = uVar9;
      do {
        if ((*(u32 *)PS2_PTR((*piVar13 + 0x80)) & 0x20000) != 0) {
          func_001B9A40(PS2_PTR(*piVar13));
        }
        uVar15 = uVar15 + 1;
        piVar13 = piVar13 + 1;
      } while (uVar15 < uVar14);
    }
  }
  else {
    uVar9 = uVar14;
  }
  uVar14 = 0;
  if (uVar9 != 0) {
    piVar13 = aiStack_db4;
    pfVar12 = afStack_6f4;
    do {
      pfVar12 = pfVar12 + 1;
      piVar13 = piVar13 + 1;
      iVar5 = *piVar13;
      uVar15 = *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80);
      if ((uVar15 & 0x20000) == 0) {
        if ((uVar15 & 0x100000) == 0) {
          func_001BAF20((unsigned char *)PS2_PTR(iVar5));
        }
        else if (*pfVar12 <= 1e+06f) {
          *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80) = uVar15 & 0xffefffff;
          func_001BAF20((unsigned char *)PS2_PTR(iVar5));
          iVar5 = *(int *)((u8 *)PS2_PTR(iVar5) + 0x14);
          func_002A6D20(iVar5,0x231);
          g_70000D60 = 0;
          for (iVar5 = iVar5 * 0xc0 + 0x6a3a30; iVar5 != 0; iVar5 = *(int *)((u8 *)PS2_PTR(iVar5) + 4)) {
            func_001C7F30(0x38,(float *)PS2_PTR(*(int *)((u8 *)PS2_PTR(iVar5) + 0x14) + 0x40),0,8);
          }
        }
      }
      uVar14 = uVar14 + 1;
    } while (uVar14 < uVar9);
  }
  return;
}
/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

/* 0x001DE980, 0x2AC bytes. */
void func_001DE980(u8 *param_1)
{
    int bVar3;
    int iVar10;
    int iVar13;
    long long lVar6;
    int * piVar14;
    u8 * puVar1;
    u8 * puVar2;
    u32 * puVar5;
    u32 * puVar9;
    int uStack_2;
    u32 uVar11;
    u32 uVar12;
    u32 uVar4;
    unsigned long long uVar7;
    unsigned long long uVar8;

  
  lVar6 = PS2_ADDR(func_001DBC60());
  puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
  *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
  puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
  *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
  piVar14 = (int *)lVar6;
  uVar4 = func_001D6BD0((unsigned int *)(piVar14 + 3),(unsigned int *)PS2_PTR(*(u32 *)(param_1 + 0xc)),*puVar1,*puVar2);
  *(u32 *)(param_1 + 0xc) = uVar4;
  puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
  *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
  puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
  *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
  uVar4 = func_001D6BD0((unsigned int *)(&uStack_2),(unsigned int *)PS2_PTR(*(u32 *)(param_1 + 0xc)),*puVar1,*puVar2);
  *(u32 *)(param_1 + 0xc) = uVar4;
  iVar10 = g_0045D3E0 * 0x38;
  if ((int)(u32)uStack_2 < *(int *)(g_00730E14 + iVar10)) {
    bVar3 = *(int *)PS2_PTR((*(int *)(g_00730DE0 + iVar10) + (u32)uStack_2 * 4)) != 0;
  }
  else {
    bVar3 = false;
  }
  if (bVar3) {
    bVar3 = *(short *)PS2_PTR((*(int *)(g_00730DF8 + iVar10) + (u32)uStack_2 * 2)) == 0x3c;
  }
  else {
    bVar3 = false;
  }
  if ((bVar3) && (lVar6 != 0)) {
    if ((int)(u32)*(u16 *)(piVar14 + 3) < *(int *)(g_00730E14 + iVar10)) {
      bVar3 = *(int *)PS2_PTR((*(int *)(g_00730DE0 + iVar10) + (u32)*(u16 *)(piVar14 + 3) * 4)) != 0;
    }
    else {
      bVar3 = false;
    }
    if (bVar3) {
      iVar10 = PS2_ADDR(func_001DBA70(uStack_2));
      piVar14[2] = iVar10;
      *(u8 *)PS2_PTR(((int)piVar14 + 0xe)) = 1;
      *(u8 *)PS2_PTR(((int)piVar14 + 0xf)) = 0;
      func_001E01D0(0,(short)piVar14[3]);
      func_001E01D0(0,*(u16 *)PS2_PTR((piVar14[2] + 0x14)));
      uVar7 = PS2_ADDR(func_0014F810(*(u32 *)PS2_PTR((*(int *)PS2_PTR((g_0045D3E0 * 0x38 + 0x730de0)) +
                            (u32)*(u16 *)(piVar14 + 3) * 4)),0x15));
      uVar8 = PS2_ADDR(func_0014F810(*(u32 *)PS2_PTR((*(int *)PS2_PTR((g_0045D3E0 * 0x38 + 0x730de0)) +
                            (u32)*(u16 *)PS2_PTR((piVar14[2] + 0x14)) * 4)),0x11));
      func_002E9FA0(*piVar14,piVar14[1],uVar7,uVar8);
      iVar10 = *piVar14;
      iVar13 = 0;
      if (0 < *(int *)((u8 *)PS2_PTR(iVar10) + 0x1c)) {
        do {
          puVar9 = (u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar10) + 0x14) + iVar13 * 0x10));
          puVar5 = (u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar10) + 0x10) + iVar13 * 0x10));
          uVar4 = puVar5[1];
          uVar11 = puVar5[2];
          uVar12 = puVar5[3];
          *puVar9 = *puVar5;
          puVar9[1] = uVar4;
          puVar9[2] = uVar11;
          puVar9[3] = uVar12;
          iVar10 = *piVar14;
          iVar13 = iVar13 + 1;
        } while (iVar13 < *(int *)((u8 *)PS2_PTR(iVar10) + 0x1c));
      }
      iVar10 = piVar14[1];
      iVar13 = 0;
      if (0 < *(int *)((u8 *)PS2_PTR(iVar10) + 0x1c)) {
        do {
          puVar9 = (u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar10) + 0x14) + iVar13 * 0x10));
          puVar5 = (u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar10) + 0x10) + iVar13 * 0x10));
          uVar4 = puVar5[1];
          uVar11 = puVar5[2];
          uVar12 = puVar5[3];
          *puVar9 = *puVar5;
          puVar9[1] = uVar4;
          puVar9[2] = uVar11;
          puVar9[3] = uVar12;
          iVar10 = piVar14[1];
          iVar13 = iVar13 + 1;
        } while (iVar13 < *(int *)((u8 *)PS2_PTR(iVar10) + 0x1c));
      }
      func_001DC3C0();
    }
  }
  return;
}

/* 0x001EDB50, 0x2BC bytes. */
int func_001EDB50(u8 *param_1)
{
    int zb_8[4];
    int bVar3;
    int cVar1;
    float fVar13;
    float fVar6;
    int iVar10;
    u8 * iVar11;
    u8 * iVar9;
    long long lVar7;
    unsigned long long * puVar5;
    int sVar4;
    float uStack_10[2];
    float uStack_18[2];
    u32 uVar12;
    u32 uVar2;
    unsigned long long uVar8;

  
  iVar9 = param_1;
  cVar1 = *(char *)(iVar9 + 0x79);
  if ((*(u32 *)(iVar9 + 0x80) & 0x20000) == 0) {
    puVar5 = (unsigned long long *)(iVar9 + 0x28);
  }
  else {
    puVar5 = (unsigned long long *)(iVar9 + 0x30);
  }
  uVar8 = *puVar5;
  iVar11 = g_00693970;
  iVar10 = 0;
  uVar12 = 0;
  *(unsigned long long *)uStack_10 = uVar8;
  fVar6 = 1.5625e+10f;
  (*(u32 *)((u8 *)zb_8 + 4)) = CONCAT11((char)((int)uStack_10[1] / 5000),(char)((int)uStack_10[0] / 5000));
  sVar4 = (*(u32 *)((u8 *)zb_8 + 4));
  *(unsigned long long *)uStack_10 = uVar8;
  do {
    uVar2 = *(u32 *)(iVar11 + 0x80);
    bVar3 = false;
    if (((uVar2 & 1) != 0) && ((uVar2 & 0x8c40002) == 0)) {
      bVar3 = true;
    }
    if (((bVar3) && (cVar1 != *(char *)(iVar11 + 0x79))) && ((uVar2 & 0x100000) == 0)) {
      if (((*(u32 *)(iVar11 + 0x84) & 2) == 0) && (*(char *)(iVar11 + 0x7a) != '\x03')) {
        bVar3 = true;
      }
      else {
        bVar3 = false;
      }
      if ((bVar3) && (lVar7 = func_003498B0(param_1,iVar11), lVar7 != 0)) {
        uVar2 = *(u32 *)(iVar11 + 0x80);
        if ((uVar2 & 0x8000) != 0) {
          return PS2_ADDR(iVar11);
        }
        if ((uVar2 & 0x30) != 0) {
          return PS2_ADDR(iVar11);
        }
        if ((uVar2 & 0x20000) == 0) {
          puVar5 = (unsigned long long *)(iVar11 + 0x28);
        }
        else {
          puVar5 = (unsigned long long *)(iVar11 + 0x30);
        }
        uVar8 = *puVar5;
        *(unsigned long long *)uStack_18 = uVar8;
        (*(u32 *)((u8 *)zb_8 + 0)) = CONCAT11((char)((int)uStack_18[1] / 5000),(char)((int)uStack_18[0] / 5000)
                           );
        *(unsigned long long *)uStack_18 = uVar8;
        if ((((sVar4 == (*(u32 *)((u8 *)zb_8 + 0))) || (lVar7 = func_001F1790((unsigned char *)(((void *)((u8 *)zb_8 + 0))),param_1), lVar7 != 0)) &&
            ((*(u32 *)(iVar9 + 0x80) & 0x20000) == (*(u32 *)(iVar11 + 0x80) & 0x20000))) &&
           (fVar13 = (float)func_0018C3F0((float *)(&uStack_10),(float *)(&uStack_18)), fVar13 < fVar6)) {
          fVar6 = fVar13;
          iVar10 = PS2_ADDR(iVar11);
        }
      }
    }
    uVar12 = uVar12 + 1;
    iVar11 = iVar11 + 0x88;
    if (0x1ac < uVar12) {
      return iVar10;
    }
  } while( true );
}

/* 0x001FCC90, 0x1C bytes. */
void func_001FCC90(void)
{
  func_001FDB70();
  return;
}

/* MISSING ['0x45d2c0'] */

/* 0x00215400, 0x44 bytes. */
int func_00215400(u16 *param_1, int param_2)
{
    int iVar1;
    long long lVar2;

  
  g_0045D444 = *param_1;
  g_0045D440 = 0;
  lVar2 = func_00215660(g_0045D2F0,(int)register0x000001c0 + -0x77b0,param_2);
  if (lVar2 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = (int)register0x000001c0 + -0x77aa;
  }
  return iVar1;
}

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* 0x00229E30, 0x14 bytes. */
void func_00229E30(void)
{
  g_0045D4A4 = 0;
  g_0045D4A8 = 0;
  g_0045CDBC = 3;
  return;
}

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* 0x00244490, 0xC bytes. */
void func_00244490(u8 *param_1, u8 *param_2)
{
  *(u16 *)(param_1 + 0x1cc) = (u16)*(u8 *)(param_2 + 0x18);
  return;
}

/* 0x002444A0, 0xC bytes. */
void func_002444A0(u8 *param_1, u8 *param_2)
{
  *(u16 *)(param_1 + 0x1ce) = (u16)*(u8 *)(param_2 + 0x18);
  return;
}

/* 0x00244540, 0x24 bytes. */
void func_00244540(u8 *param_1)
{
  *(u8 *)(param_1 + 0x19e) = *(u8 *)(param_1 + 0x19e) & 0xfe | 1;
  *(u16 *)(param_1 + 0x15e) = 500;
  return;
}

/* 0x00246610, 0x64 bytes. */
int func_00246610(void)
{
    char * pcVar2;
    u32 uVar1;
    u32 uVar3;

  
  if (g_0045D4E0 == 5) {
    uVar1 = 0;
  }
  else {
    uVar3 = 0;
    g_0045D4E0 = g_0045D4E0 + 1;
    pcVar2 = (char *)((int)register0x000001c0 + -0x7718);
    do {
      if (*pcVar2 == -1) {
        *(u8 *)PS2_PTR(((int)register0x000001c0 + (uVar3 - 0x7718))) = 0;
        break;
      }
      uVar3 = uVar3 + 1;
      pcVar2 = pcVar2 + 1;
    } while (uVar3 < 5);
    uVar1 = 1;
  }
  return uVar1;
}

/* MISSING ['0x669de8', '0x669e30'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* 0x0025CD50, 0x24 bytes. */
void func_0025CD50(int param_1)
{
  *(u8 *)PS2_PTR((param_1 * 0x1c + 0x732588)) = 0x32;
  return;
}

/* 0x00267D10, 0xBD8 bytes. */
void func_00267D10(int param_1)
{
    float fVar27;
    int iVar10;
    int iVar11;
    int iVar12;
    int iVar13;
    int iVar18;
    int iVar19;
    int iVar2;
    int iVar20;
    int iVar21;
    int iVar23;
    int iVar24;
    int iVar26;
    int iVar3;
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar9;
    u32 uVar1;
    unsigned long long uVar14;
    unsigned long long uVar15;
    unsigned long long uVar16;
    unsigned long long uVar17;
    unsigned long long uVar22;
    unsigned long long uVar25;
    unsigned long long uVar4;
    unsigned long long uVar8;

  
  iVar11 = param_1 * 0x2c;
  iVar23 = *(int *)PS2_PTR((g_70000150 * 4 + 0x732500));
  if (*(u8 *)(g_0073260E + iVar11) < 4) {
    func_002649C0();
    uVar1 = *(u32 *)(g_00732600 + iVar11);
  }
  else {
    func_00263AD0(*(int *)(g_00732600 + iVar11 + 0x18));
    uVar1 = *(u32 *)(g_00732600 + iVar11);
  }
  iVar2 = func_001A2970(uVar1);
  iVar7 = *(int *)(g_00732600 + iVar11);
  iVar5 = *(int *)(g_007325F8 + iVar11) - iVar7;
  if (iVar5 < 100) {
    if (iVar5 < 10) {
      if (iVar5 < 1) {
        iVar5 = iVar7;
      }
      else {
        iVar5 = iVar7 + 1;
      }
    }
    else {
      iVar5 = iVar7 + 10;
    }
  }
  else {
    iVar5 = iVar7 + 100;
  }
  iVar21 = 0;
  if (0 < iVar2) {
    iVar20 = 0;
    iVar19 = 0;
    iVar23 = iVar23 + param_1 * 0x1380;
    do {
      iVar9 = iVar7 % 10;
      iVar6 = -iVar20;
      iVar18 = iVar6 + 0x1b0;
      iVar3 = (iVar9 % 5) * 0x28;
      iVar10 = iVar9 / 5;
      iVar12 = iVar5 % 10;
      if (((iVar12 == iVar9) || (*(u8 *)(g_0073260C + iVar11) == 0)) ||
         (*(u8 *)(g_0073260E + iVar11) < 4)) {
        if (*(u8 *)(g_0073260E + iVar11) < 4) {
          *(unsigned long long *)((u8 *)PS2_PTR(iVar23) + 0x1af20) = 0x3f80000020808080;
        }
        else {
          *(unsigned long long *)((u8 *)PS2_PTR(iVar23) + 0x1af20) = 0x3f80000080808080;
        }
        iVar12 = 4 - iVar21;
        iVar9 = iVar23 + iVar12 * 0x70;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1af70) = 0x3f80000080808080;
        uVar8 = (long long)(int)(iVar10 * 0x300 | 8) << 0x10;
        uVar15 = (long long)(int)((iVar10 * 0x30 + 0x30) * 0x10 | 8) << 0x10;
        uVar4 = (unsigned long long)(int)((iVar3 + 200) * 0x10 | 8);
        uVar17 = (unsigned long long)(int)((iVar3 + 0xf0) * 0x10 | 8);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1af78) = uVar4 | uVar8;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1af88) = uVar8 | uVar17;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1af98) = uVar4 | uVar15;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1afa8) = uVar17 | uVar15;
        uVar4 = (unsigned long long)(iVar18 * 0x10 + 0x7000);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1af80) = uVar4 | 0xfffe84a00000;
        uVar8 = (unsigned long long)((iVar6 + 0x1d4) * 0x10 + 0x7000);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1af90) = uVar8 | 0xfffe84a00000;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1afa0) = uVar4 | 0xfffe86280000;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1afb0) = uVar8 | 0xfffe86280000;
        if (*(u8 *)(g_0073260E + iVar11) < 4) {
          *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1af70) = 0x3f80000020808080;
        }
        iVar6 = iVar23 + iVar12 * 0x50;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b610) = 0;
        iVar9 = iVar23 + iVar12 * 0xe0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b620) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b1b0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b1c0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b1d0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b1e0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b220) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b230) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b240) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar9) + 0x1b250) = 0;
      }
      else {
        iVar9 = (0xb - (u32)*(u8 *)(g_0073260C + iVar11)) - iVar19;
        if ((iVar9 < 0) || (3 < iVar9)) {
          iVar24 = 4 - iVar21;
          iVar6 = iVar23 + iVar24 * 0x50;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b610) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b620) = 0;
        }
        else {
          iVar24 = 4 - iVar21;
          iVar13 = iVar23 + iVar24 * 0x50;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1b608) =
               (long long)(int)((iVar9 * 0x1c + 0x38) * 0x10 | 8) << 0x10 | 0x1e88;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1b618) =
               (long long)(int)((iVar9 * 0x1c + 0x54) * 0x10 | 8) << 0x10 | 0x1ff8;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1b610) = (long long)((iVar6 + 0x18c) * 0x10 + 0x7000) | 0xfffe83800000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1b620) = (long long)((iVar6 + 0x1ec) * 0x10 + 0x7000) | 0xfffe87900000;
        }
        if ((iVar9 < 3) || (9 < iVar9)) {
          iVar6 = iVar23 + iVar24 * 0xe0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1b0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1c0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1d0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1e0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b220) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b230) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b240) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b250) = 0;
        }
        else {
          uVar16 = (long long)(int)(iVar10 * 0x300 | 8) << 0x10;
          fVar27 = (float)(iVar9 + -3) / 7.0f;
          uVar15 = (unsigned long long)(int)((iVar3 + 200) * 0x10 | 8);
          uVar4 = (unsigned long long)(int)((iVar3 + 0xf0) * 0x10 | 8);
          uVar17 = uVar15 | uVar16;
          uVar8 = (long long)(int)((iVar10 * 0x30 + 0x30) * 0x10 | 8) << 0x10;
          uVar16 = uVar4 | uVar16;
          uVar4 = uVar4 | uVar8;
          uVar15 = uVar15 | uVar8;
          iVar6 = iVar23 + iVar24 * 0xe0;
          iVar3 = (int)(fVar27 * 24.0f * fVar27);
          uVar8 = (long long)(int)((1.0f - fVar27) * 128.0f) << 0x18 | 0x3f80000000808080;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1a0) = uVar8;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1a8) = uVar17;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1b8) = uVar16;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1c8) = uVar15;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1d8) = uVar4;
          iVar10 = (((0x140 - iVar3) * 0x280) / 0x1e0) * 0x1c0;
          if (iVar10 < 0) {
            iVar10 = iVar10 + 0x1ff;
          }
          iVar13 = ((iVar10 >> 9) + 0x31) * 8 + 0x7900;
          uVar14 = (long long)((iVar10 >> 9) * 8 + 0x7900) << 0x10;
          iVar26 = (int)(fVar27 * 16.0f * fVar27);
          iVar10 = (((iVar3 + 0x140) * 0x280) / 0x1e0) * 0x1c0;
          iVar3 = iVar18 + iVar26;
          uVar22 = (unsigned long long)(iVar3 * 0x10 + 0x7000);
          uVar25 = (unsigned long long)((iVar3 + 0x24) * 0x10 + 0x7000);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1b0) = uVar22 | uVar14 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1c0) = uVar25 | uVar14 | 0xfffe00000000;
          uVar14 = CONCAT44((int)(short)((u32)iVar13 >> 0x10),iVar13 * 0x10000);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1d0) = uVar22 | uVar14 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1e0) = uVar25 | uVar14 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1e0) = *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b1d0);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b210) = uVar8;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b218) = uVar17;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b228) = uVar16;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b238) = uVar15;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b248) = uVar4;
          if (iVar10 < 0) {
            iVar10 = iVar10 + 0x1ff;
          }
          iVar26 = iVar18 - iVar26;
          uVar8 = (long long)((iVar10 >> 9) * 8 + 0x7900) << 0x10;
          uVar4 = (unsigned long long)(iVar26 * 0x10 + 0x7000);
          uVar17 = (unsigned long long)((iVar26 + 0x24) * 0x10 + 0x7000);
          uVar15 = (long long)(((iVar10 >> 9) + 0x31) * 8 + 0x7900) << 0x10;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b220) = uVar4 | uVar8 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b230) = uVar17 | uVar8 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b240) = uVar4 | uVar15 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b250) = uVar17 | uVar15 | 0xfffe00000000;
          iVar10 = iVar23 + iVar24 * 0x70;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b220) = *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1b230);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af80) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af90) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1afa0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1afb0) = 0;
        }
        if ((7 < iVar9) && (iVar9 < 0xc)) {
          iVar6 = iVar23 + iVar24 * 0x70;
          fVar27 = (float)(iVar9 + -8) / 4.0f;
          iVar9 = (iVar12 % 5) * 0x28;
          uVar4 = (unsigned long long)(int)((iVar9 + 200) * 0x10 | 8);
          uVar15 = (unsigned long long)(int)((iVar9 + 0xf0) * 0x10 | 8);
          uVar17 = (long long)(int)((iVar12 / 5) * 0x300 | 8) << 0x10;
          uVar8 = (long long)(int)(((iVar12 / 5) * 0x30 + 0x30) * 0x10 | 8) << 0x10;
          iVar12 = (int)(fVar27 * 4.0f);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1af70) = (long long)(int)(fVar27 * 128.0f) << 0x18 | 0x3f80000000808080;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1af78) = uVar4 | uVar17;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1af88) = uVar15 | uVar17;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1af98) = uVar4 | uVar8;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1afa8) = uVar15 | uVar8;
          iVar9 = (((iVar12 + 0x140) * 0x280) / 0x1e0) * 0x1c0;
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x1ff;
          }
          iVar18 = iVar18 - iVar12;
          uVar8 = (long long)((iVar9 >> 9) * 8 + 0x7900) << 0x10;
          uVar4 = (unsigned long long)(iVar18 * 0x10 + 0x7000);
          uVar17 = (unsigned long long)((iVar18 + 0x24) * 0x10 + 0x7000);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1af80) = uVar4 | uVar8 | 0xfffe00000000;
          uVar15 = (long long)(((iVar9 >> 9) + 0x31) * 8 + 0x7900) << 0x10;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1af90) = uVar17 | uVar8 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1afa0) = uVar4 | uVar15 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1afb0) = uVar17 | uVar15 | 0xfffe00000000;
        }
      }
      iVar21 = iVar21 + 1;
      iVar20 = iVar20 + 0x1b;
      iVar19 = iVar19 + 2;
      iVar7 = iVar7 / 10;
      iVar5 = iVar5 / 10;
    } while (iVar21 < iVar2);
  }
  if ((*(char *)(g_0073260C + iVar11) != '\0') &&
     (*(char *)(g_0073260C + iVar11) = *(char *)(g_0073260C + iVar11) + -1,
     *(char *)(g_0073260C + iVar11) == '\0')) {
    iVar23 = *(int *)(g_00732600 + iVar11);
    iVar7 = *(int *)(g_007325F8 + iVar11) - iVar23;
    if (iVar7 < 100) {
      if (iVar7 < 10) {
        if (0 < iVar7) {
          *(int *)(g_00732600 + iVar11) = iVar23 + 1;
        }
      }
      else {
        *(int *)(g_00732600 + iVar11) = iVar23 + 10;
      }
    }
    else {
      *(int *)(g_00732600 + iVar11) = iVar23 + 100;
    }
    if (*(int *)(g_00732600 + iVar11) < *(int *)(g_007325F8 + iVar11)) {
      *(u8 *)(g_0073260C + iVar11) = 0xb;
    }
    if (iVar23 / 0x32 != *(int *)(g_00732600 + iVar11) / 0x32) {
      func_00270C90(param_1, *(int *)(g_00732600 + iVar11 + 0x18));
    }
  }
  return;
}

/* 0x002688F0, 0xCF4 bytes. */
void func_002688F0(int param_1)
{
    float fVar31;
    int iVar10;
    int iVar12;
    int iVar13;
    int iVar16;
    int iVar17;
    int iVar19;
    int iVar2;
    int iVar20;
    int iVar21;
    int iVar22;
    int iVar23;
    int iVar24;
    int iVar27;
    int iVar28;
    int iVar3;
    int iVar30;
    int iVar6;
    int iVar7;
    int iVar9;
    u32 uVar1;
    unsigned long long uVar11;
    unsigned long long uVar14;
    unsigned long long uVar15;
    unsigned long long uVar18;
    unsigned long long uVar25;
    unsigned long long uVar26;
    unsigned long long uVar29;
    u32 uVar4;
    u32 uVar5;
    unsigned long long uVar8;

  
  iVar6 = 0;
  iVar12 = param_1 * 0x2c;
  iVar20 = *(int *)PS2_PTR((g_70000150 * 4 + 0x732500));
  if ((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) && (param_1 != 0)) {
    iVar6 = 0xc0;
  }
  if (*(u8 *)(g_0073260E + iVar12) < 4) {
    func_00266370(param_1);
    uVar1 = *(u32 *)(g_00732600 + iVar12);
  }
  else {
    func_00263AD0(param_1);
    uVar1 = *(u32 *)(g_00732600 + iVar12);
  }
  iVar2 = func_001A2970(uVar1);
  iVar23 = *(int *)(g_00732600 + iVar12);
  iVar9 = *(int *)(g_007325F8 + iVar12) - iVar23;
  if (iVar9 < 100) {
    if (iVar9 < 10) {
      if (iVar9 < 1) {
        iVar9 = iVar23;
      }
      else {
        iVar9 = iVar23 + 1;
      }
    }
    else {
      iVar9 = iVar23 + 10;
    }
  }
  else {
    iVar9 = iVar23 + 100;
  }
  iVar24 = 0;
  if ((0 < iVar2) && (iVar27 = iVar6 + 0x9d, 0 < iVar2)) {
    iVar22 = 0;
    iVar21 = 0;
    iVar20 = iVar20 + param_1 * 0x1380;
    iVar3 = (int)(((u32)(iVar27 * 0x280) / 0x1e0) * 0x1c0) >> 9;
    uVar4 = (iVar3 * 8 + 0x7900) * 0x10000;
    uVar5 = ((iVar3 + 0x18) * 8 + 0x7900) * 0x10000;
    iVar6 = (int)(((u32)((iVar6 + 0x8d) * 0x280) / 0x1e0) * 0x1c0) >> 9;
    do {
      iVar3 = iVar23 % 10;
      iVar10 = -iVar22;
      iVar19 = iVar10 + 0x1d4;
      iVar7 = (iVar3 % 5) * 0x28;
      iVar13 = iVar3 / 5;
      iVar16 = iVar9 % 10;
      if (((iVar16 == iVar3) || (*(u8 *)(g_0073260C + iVar12) == 0)) ||
         (*(u8 *)(g_0073260E + iVar12) < 4)) {
        if (*(u8 *)(g_0073260E + iVar12) < 4) {
          *(unsigned long long *)((u8 *)PS2_PTR(iVar20) + 0x1af20) = 0x3f80000020808080;
        }
        else {
          *(unsigned long long *)((u8 *)PS2_PTR(iVar20) + 0x1af20) = 0x3f80000080808080;
        }
        iVar16 = 4 - iVar24;
        iVar3 = iVar20 + iVar16 * 0x70;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1af70) = 0x3f80000080808080;
        uVar11 = (long long)(int)(iVar13 * 0x300 | 8) << 0x10;
        uVar8 = (unsigned long long)(int)((iVar7 + 200) * 0x10 | 8);
        uVar18 = (unsigned long long)(int)((iVar7 + 0xf0) * 0x10 | 8);
        uVar14 = (long long)(int)((iVar13 * 0x30 + 0x30) * 0x10 | 8) << 0x10;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1af78) = uVar8 | uVar11;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1af88) = uVar11 | uVar18;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1af98) = uVar8 | uVar14;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1afa8) = uVar18 | uVar14;
        uVar8 = (unsigned long long)(iVar19 * 0x10 + 0x7000);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1af80) = uVar8 | uVar4 | 0xfffe00000000;
        uVar11 = (unsigned long long)((iVar10 + 0x1e6) * 0x10 + 0x7000);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1af90) = uVar11 | uVar4 | 0xfffe00000000;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1afa0) = uVar8 | uVar5 | 0xfffe00000000;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1afb0) = uVar11 | uVar5 | 0xfffe00000000;
        if (*(u8 *)(g_0073260E + iVar12) < 4) {
          *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1af70) = 0x3f80000020808080;
        }
        iVar10 = iVar20 + iVar16 * 0x50;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b610) = 0;
        iVar3 = iVar20 + iVar16 * 0xe0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b620) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b1b0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b1c0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b1d0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b1e0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b220) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b230) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b240) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1b250) = 0;
      }
      else {
        iVar3 = (0xb - (u32)*(u8 *)(g_0073260C + iVar12)) - iVar21;
        if ((iVar3 < 0) || (3 < iVar3)) {
          iVar28 = 4 - iVar24;
          iVar10 = iVar20 + iVar28 * 0x50;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b610) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b620) = 0;
        }
        else {
          iVar28 = 4 - iVar24;
          iVar17 = iVar20 + iVar28 * 0x50;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar17) + 0x1b608) =
               (long long)(int)((iVar3 * 0x1c + 0x38) * 0x10 | 8) << 0x10 | 0x1e88;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar17) + 0x1b618) =
               (long long)(int)((iVar3 * 0x1c + 0x54) * 0x10 | 8) << 0x10 | 0x1ff8;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar17) + 0x1b610) =
               (long long)((iVar10 + 0x1c2) * 0x10 + 0x7000) |
               (unsigned long long)(u32)((iVar6 * 8 + 0x7900) * 0x10000) | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar17) + 0x1b620) =
               (long long)((iVar10 + 0x1f2) * 0x10 + 0x7000) |
               (unsigned long long)(u32)(((iVar6 + 0x40) * 8 + 0x7900) * 0x10000) | 0xfffe00000000;
        }
        if ((iVar3 < 3) || (9 < iVar3)) {
          iVar10 = iVar20 + iVar28 * 0xe0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1b0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1c0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1d0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1e0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b220) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b230) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b240) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b250) = 0;
        }
        else {
          uVar18 = (long long)(int)(iVar13 * 0x300 | 8) << 0x10;
          fVar31 = (float)(iVar3 + -3) / 7.0f;
          uVar14 = (unsigned long long)(int)((iVar7 + 200) * 0x10 | 8);
          uVar25 = uVar14 | uVar18;
          uVar8 = (long long)(int)((iVar13 * 0x30 + 0x30) * 0x10 | 8) << 0x10;
          uVar11 = (unsigned long long)(int)((iVar7 + 0xf0) * 0x10 | 8);
          uVar14 = uVar14 | uVar8;
          uVar8 = uVar11 | uVar8;
          uVar11 = uVar11 | uVar18;
          iVar10 = iVar20 + iVar28 * 0xe0;
          iVar7 = (int)(fVar31 * 12.0f * fVar31);
          uVar18 = (long long)(int)((1.0f - fVar31) * 128.0f) << 0x18 | 0x3f80000000808080;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1a0) = uVar18;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1a8) = uVar25;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1b8) = uVar11;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1c8) = uVar14;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1d8) = uVar8;
          iVar13 = (((iVar27 - iVar7) * 0x280) / 0x1e0) * 0x1c0;
          if (iVar13 < 0) {
            iVar13 = iVar13 + 0x1ff;
          }
          iVar17 = ((iVar13 >> 9) + 0x18) * 8 + 0x7900;
          uVar15 = (long long)((iVar13 >> 9) * 8 + 0x7900) << 0x10;
          iVar30 = (int)(fVar31 * 8.0f * fVar31);
          iVar13 = (((iVar27 + iVar7) * 0x280) / 0x1e0) * 0x1c0;
          iVar7 = iVar19 + iVar30;
          uVar26 = (unsigned long long)(iVar7 * 0x10 + 0x7000);
          uVar29 = (unsigned long long)((iVar7 + 0x12) * 0x10 + 0x7000);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1b0) = uVar26 | uVar15 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1c0) = uVar29 | uVar15 | 0xfffe00000000;
          uVar15 = CONCAT44((int)(short)((u32)iVar17 >> 0x10),iVar17 * 0x10000);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1d0) = uVar26 | uVar15 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1e0) = uVar29 | uVar15 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1e0) = *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b1d0);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b210) = uVar18;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b218) = uVar25;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b228) = uVar11;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b238) = uVar14;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b248) = uVar8;
          if (iVar13 < 0) {
            iVar13 = iVar13 + 0x1ff;
          }
          iVar30 = iVar19 - iVar30;
          uVar18 = (long long)(((iVar13 >> 9) + 0x18) * 8 + 0x7900) << 0x10;
          uVar14 = (long long)((iVar13 >> 9) * 8 + 0x7900) << 0x10;
          uVar11 = (unsigned long long)(iVar30 * 0x10 + 0x7000);
          uVar8 = (unsigned long long)((iVar30 + 0x12) * 0x10 + 0x7000);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b220) = uVar11 | uVar14 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b230) = uVar8 | uVar14 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b240) = uVar11 | uVar18 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b250) = uVar8 | uVar18 | 0xfffe00000000;
          iVar13 = iVar20 + iVar28 * 0x70;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b220) = *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1b230);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1af80) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1af90) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1afa0) = 0;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x1afb0) = 0;
        }
        if ((7 < iVar3) && (iVar3 < 0xc)) {
          iVar10 = iVar20 + iVar28 * 0x70;
          fVar31 = (float)(iVar3 + -8) / 4.0f;
          iVar3 = (iVar16 % 5) * 0x28;
          uVar11 = (unsigned long long)(int)((iVar3 + 200) * 0x10 | 8);
          uVar8 = (unsigned long long)(int)((iVar3 + 0xf0) * 0x10 | 8);
          uVar18 = (long long)(int)((iVar16 / 5) * 0x300 | 8) << 0x10;
          uVar14 = (long long)(int)(((iVar16 / 5) * 0x30 + 0x30) * 0x10 | 8) << 0x10;
          iVar16 = (int)(fVar31 * 2.0f);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af70) = (long long)(int)(fVar31 * 128.0f) << 0x18 | 0x3f80000000808080;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af78) = uVar11 | uVar18;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af88) = uVar8 | uVar18;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af98) = uVar11 | uVar14;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1afa8) = uVar8 | uVar14;
          iVar3 = (((iVar27 + iVar16) * 0x280) / 0x1e0) * 0x1c0;
          if (iVar3 < 0) {
            iVar3 = iVar3 + 0x1ff;
          }
          iVar19 = iVar19 - iVar16;
          uVar11 = (long long)((iVar3 >> 9) * 8 + 0x7900) << 0x10;
          uVar8 = (unsigned long long)(iVar19 * 0x10 + 0x7000);
          uVar18 = (unsigned long long)((iVar19 + 0x12) * 0x10 + 0x7000);
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af80) = uVar8 | uVar11 | 0xfffe00000000;
          uVar14 = (long long)(((iVar3 >> 9) + 0x18) * 8 + 0x7900) << 0x10;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1af90) = uVar18 | uVar11 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1afa0) = uVar8 | uVar14 | 0xfffe00000000;
          *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x1afb0) = uVar18 | uVar14 | 0xfffe00000000;
        }
      }
      iVar24 = iVar24 + 1;
      iVar22 = iVar22 + 0xd;
      iVar21 = iVar21 + 2;
      iVar23 = iVar23 / 10;
      iVar9 = iVar9 / 10;
    } while (iVar24 < iVar2);
  }
  if ((*(char *)(g_0073260C + iVar12) != '\0') &&
     (*(char *)(g_0073260C + iVar12) = *(char *)(g_0073260C + iVar12) + -1,
     *(char *)(g_0073260C + iVar12) == '\0')) {
    iVar20 = *(int *)(g_00732600 + iVar12);
    iVar6 = *(int *)(g_007325F8 + iVar12) - iVar20;
    if (iVar6 < 100) {
      if (iVar6 < 10) {
        if (0 < iVar6) {
          *(int *)(g_00732600 + iVar12) = iVar20 + 1;
        }
      }
      else {
        *(int *)(g_00732600 + iVar12) = iVar20 + 10;
      }
    }
    else {
      *(int *)(g_00732600 + iVar12) = iVar20 + 100;
    }
    if (*(int *)(g_00732600 + iVar12) < *(int *)(g_007325F8 + iVar12)) {
      *(u8 *)(g_0073260C + iVar12) = 0xb;
    }
    if (iVar20 / 0x32 != *(int *)(g_00732600 + iVar12) / 0x32) {
      func_00270C90(param_1, *(int *)(g_00732600 + iVar12 + 0x18));
    }
  }
  return;
}

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* 0x0027F6F0, 0x108 bytes. */
void func_0027F6F0(void)
{
    int bVar1;
    int bVar4;
    u8 * iVar5;
    int iVar6;
    u32 uVar2;
    u32 uVar3;

  
  uVar2 = func_00196A10();
  uVar3 = 0;
  g_0045D54C = 0x76f8c0;
  if (uVar2 != 0) {
    iVar6 = 0;
    do {
      iVar5 = (u8 *)PS2_PTR(g_700001D0 + iVar6);
      bVar1 = *(u8 *)(iVar5 + 0x69);
      bVar4 = (bVar1 & 1) != 0;
      if ((bVar1 & 2) != 0) {
        bVar4 = bVar4 | 2;
      }
      if ((bVar1 & 4) != 0) {
        bVar4 = bVar4 | 4;
      }
      if ((bVar1 & 0x40) != 0) {
        bVar4 = bVar4 | 0x40;
      }
      if ((bVar1 & 8) != 0) {
        bVar4 = bVar4 | 8;
      }
      *(u8 *)(iVar5 + 0x69) = *(u8 *)(iVar5 + 0x69) & 0xb0;
      *(u8 *)(g_0076F8C0 + uVar3) = bVar4;
      uVar3 = uVar3 + 1;
      iVar6 = iVar6 + 0x70;
    } while (uVar3 < uVar2);
  }
  g_0045D548 = func_002EFB00(6);
  func_00118AC0(PS2_PTR((int)register0x000001c0 + -0x76ac),(unsigned char *)PS2_PTR(g_0045D548 + 0xfa),1);
  func_00247AF0();
  return;
}

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* 0x0028C310, 0x20 bytes. */
void func_0028C310(void)
{
  (*(u8 *)(g_007729D0 + 0x23)) = 0;
  (*(u32 *)(g_007729D0 + 0x0)) = 1;
  (*(u32 *)(g_007729D0 + 0x2C)) = 1;
  return;
}

/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */

/* 0x002966C0, 0x1C bytes. */
void func_002966C0(int p0, int p1, int p2, int p3, int p4, int p5, int p6)
{
  func_00296340(p0, p1, p2, p3, p4, p5, p6);
  return;
}

/* 0x002989E0, 0x1C bytes. */
void func_002989E0(int p0, int p1, int p2, int p3)
{
  func_00295C70(p0, p1, p2, p3);
  return;
}

/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* 0x0029D1F0, 0xC bytes. */
void func_0029D1F0(int param_1, u8 *param_2, int param_3)
{
  *(u8 *)(param_2 + param_1 + 0xd) = param_3;
  return;
}

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* 0x0029EDF0, 0x8 bytes. */
void func_0029EDF0(u8 *param_1)
{
  *(u32 *)(param_1 + 0x28) = 0;
  return;
}

/* 0x0029EE00, 0x20 bytes. */
void func_0029EE00(u8 *param_1, int param_2)
{
  *(u32 *)(param_1 + 0x2c) = param_2;
  g_0045D2A8 = 0;
  func_00254030();
  return;
}

/* 0x002A69D0, 0x24 bytes. */
void func_002A69D0(int param_1)
{
  *(u32 *)PS2_PTR((param_1 * 0x70 + 0x773454)) = 0xff;
  return;
}

/* 0x002AA7B0, 0x11C bytes. */
void func_002AA7B0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10)
{
    int aiStack_10[4];
    u8 * iVar1;
    int iVar4;
    int * piVar3;
    unsigned long long uVar2;

  
  uVar2 = (func_00104E70(param_1 + *(int *)(param_1 + 8) * *(int *)(param_1 + 0x180),0x1d00,0x3ffc,
                       param_10));
  iVar4 = 0;
  piVar3 = aiStack_10;
  do {
    iVar1 = func_00105B40(uVar2,0);
    *piVar3 = PS2_ADDR(iVar1);
    iVar4 = iVar4 + 1;
    *(unsigned long long *)(iVar1 + 0x18) = uVar2;
    piVar3 = piVar3 + 1;
  } while (iVar4 < 3);
  func_002AA1E0((unsigned char *)PS2_PTR(aiStack_10[0]),param_2,param_3,param_4,param_5,param_6,(int *)PS2_PTR(param_7),param_8, param_9);
  iVar4 = 0;
  piVar3 = aiStack_10;
  do {
    func_00105BE0((unsigned char *)PS2_PTR(*piVar3),param_10);
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar4 < 3);
  return;
}

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* 0x002AFB80, 0x9C bytes. */
void func_002AFB80(u8 *param_1)
{
    int cVar1;
    long long lVar2;

  
  cVar1 = *(char *)(param_1 + 0x7c);
  if (cVar1 == '\x03') {
    lVar2 = func_002B0910(param_1);
    if (lVar2 == 0) {
      func_002B08F0(param_1);
    }
  }
  else if (cVar1 == '\x02') {
    func_002B08F0(param_1);
  }
  else if (cVar1 == '\x01') {
    func_002396B0(PS2_ADDR(param_1), 0x1);
  }
  else if (cVar1 == '\0') {
    func_002AFA20(PS2_ADDR(param_1));
  }
  return;
}

/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* 0x002C8AC0, 0xFC bytes. */
void func_002C8AC0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    u32 auStack_10[4];
    int iVar4;
    u32 * puVar3;
    u8 * uVar1;
    unsigned long long uVar2;

  
  uVar2 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f5c);
  iVar4 = 0;
  puVar3 = auStack_10;
  do {
    uVar1 = func_00105860(uVar2,0);
    *puVar3 = PS2_ADDR(uVar1);
    iVar4 = iVar4 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar4 < 3);
  func_002C8720((unsigned char *)PS2_PTR(auStack_10[0]),param_1,param_2,param_3,param_4,param_5,
               PS2_PTR((int)register0x000001c0 + -0x7c9c),param_6);
  iVar4 = 0;
  puVar3 = auStack_10;
  do {
    func_00105900((unsigned char *)PS2_PTR(*puVar3),param_7);
    iVar4 = iVar4 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar4 < 3);
  return;
}

/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */

/* 0x002D8030, 0x20 bytes. */
void func_002D8030(void)
{
  func_00102EC0((unsigned char *)PS2_PTR((*(u32 *)(g_00799A78 + 0x0))));
  return;
}

/* 0x002DA090, 0x228 bytes. */
int func_002DA090(void)
{
    int bVar1;
    long long lVar2;
    long long lVar3;

  
  (*(u32 *)(g_00799A70 + 0x0)) = 1;
  lVar3 = 0;
  if ((*(u32 *)(g_00799A70 + 0x78)) == 5) {
    (*(u32 *)(g_00799A70 + 0x28)) = 0;
  }
  else {
    (*(u32 *)(g_00799A70 + 0x28)) = (u32)*(u8 *)PS2_PTR(((*(u32 *)(g_00799A70 + 0x78)) * 0x128 + 0x6934b4));
  }
  if ((*(u32 *)(g_00799A70 + 0x40)) == 0) {
    if ((*(u32 *)(g_00799A70 + 0x10)) == 0x14) {
      if ((*(u32 *)(g_00799A70 + 0x78)) == 1) {
        func_002D8950(g_00799A70);
      }
      else if ((*(u32 *)(g_00799A70 + 0x78)) == 0) {
        lVar3 = func_002D8C30(PS2_ADDR(g_00799A70),0);
      }
      else if ((*(u32 *)(g_00799A70 + 0x6C)) == 0) {
        func_002D83E0(g_00799A70, 0);
      }
      else {
        lVar2 = func_0022DCD0();
        if (lVar2 != 0) {
          func_002D8480(g_00799A70);
        }
      }
    }
    else if ((*(u32 *)(g_00799A70 + 0x10)) == 0x16) {
      if ((*(u32 *)(g_00799A70 + 0x30)) == 0) {
        lVar3 = 2;
      }
      else {
        lVar3 = 1;
      }
    }
    else {
      lVar2 = func_0022DD60();
      if ((lVar2 == -1) || (lVar2 == 2)) {
        func_002D9EE0(g_00799A70);
      }
      lVar2 = func_0022DCD0();
      if (lVar2 != 0) {
        func_002D9640(g_00799A70);
      }
    }
  }
  else {
    func_002D8EE0(PS2_ADDR(g_00799A70));
  }
  if ((*(u32 *)(g_00799A70 + 0x78)) == 5) {
    bVar1 = false;
  }
  else {
    bVar1 = false;
    if (lVar3 != 0) {
      bVar1 = *(char *)PS2_PTR(((*(u32 *)(g_00799A70 + 0x78)) * 0x128 + 0x6934b3)) != '\0';
    }
  }
  if (bVar1) {
    lVar3 = 0;
    (*(u32 *)(g_00799A70 + 0x10)) = 0x16;
  }
  return lVar3;
}

/* 0x002DBA90, 0x10 bytes. */
void func_002DBA90(void)
{
  (*(u32 *)(g_00799A70 + 0x0)) = 3;
  return;
}

/* 0x002DBAA0, 0x10 bytes. */
void func_002DBAA0(void)
{
  (*(u32 *)(g_00799A70 + 0x0)) = 2;
  return;
}

/* 0x002DBAB0, 0x10 bytes. */
void func_002DBAB0(void)
{
  (*(u32 *)(g_00799A70 + 0x0)) = 1;
  return;
}

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* 0x002E6260, 0x20 bytes. */
void func_002E6260(void)
{
  func_00102EC0((unsigned char *)PS2_PTR((*(u32 *)(g_007A05B8 + 0x0))));
  return;
}

/* 0x002E6790, 0x20 bytes. */
void func_002E6790(void)
{
  func_002E6390();
  g_0045D620 = 0;
  return;
}

/* 0x002ED170, 0x18 bytes. */
void func_002ED170(void)
{
  (*(u32 *)(g_007A22B8 + 0x0)) = (*(u32 *)(g_007A22B8 + 0x0)) + 1;
  return;
}

/* 0x002EF390, 0x460 bytes. */
void func_002EF390(int param_1, int param_2, int param_3, int param_4)
{
    int zb_40[4];
    int zb_10[4];
    u8 auStack_2d[29];
    u8 auStack_32[5];
    int bStack_33;
    int bVar1;
    int iVar5;
    int iVar6;
    int iVar8;
    int iVar9;
    long long lVar3;
    u32 * puVar7;
    int uStack_1;
    int uStack_34;
    int uStack_35;
    int uStack_36;
    int uStack_37;
    int uStack_38;
    u32 uVar10;
    u32 uVar11;
    int uVar2;
    unsigned long long uVar4;

  
  param_4 = param_4 & 0xff;
  if (param_4 < 0xe) {
    uVar11 = param_4;
  }
  else {
    uVar11 = param_4 + 1;
  }
  lVar3 = func_001AE550(1.0f,g_007A2188,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
  bVar1 = 0;
  if (lVar3 != 0) {
    lVar3 = func_002ED160();
    if (lVar3 < 8) {
      (*(u8 *)(g_007A219B + 0x0)) = (char)lVar3 + 10;
      func_002ED170();
      (*(u32 *)(g_007A22BC + 0x0)) = 0;
      goto LAB_002ef44c;
    }
    bVar1 = 1;
    (*(u8 *)(g_007A219B + 0x0)) = 0x12;
  }
  (*(u32 *)(g_007A22BC + 0x0)) = (u32)bVar1;
LAB_002ef44c:
  (*(u32 *)(g_007A22BC + 0x0)) = (*(u32 *)(g_007A22BC + 0x0)) ^ 1;
  uVar10 = 0;
  iVar8 = 0;
  iVar6 = 0x58;
  iVar5 = 0x5a;
  do {
    iVar9 = (int)(*(short *)((u8 *)zb_10 + 0)) - (int)((int)(*(short *)((u8 *)zb_10 + 4)) * (iVar8 - ((*(u8 *)(g_007A219B + 0x0)) - 10))) / 10;
    if (0x10 < iVar9) {
      iVar9 = 0x10;
    }
    func_002C80A0(iVar9,iVar6,0,0xb4,0x18,uStack_1,0);
    lVar3 = func_003A1FC0(uVar10);
    if (lVar3 == 4) {
      uVar4 = PS2_ADDR(func_003729F0());
    }
    else {
      uVar4 = PS2_ADDR(func_003A2050(uVar10));
    }
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;
    func_00146270((const unsigned char *)PS2_PTR(uVar4),iVar9 + 8,iVar5,1,0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    if (uVar10 == param_4) {
      func_002C8500(iVar9,iVar6,0,0xb4,0x18,uStack_1,0);
    }
    uVar10 = uVar10 + 1;
    iVar8 = iVar8 + 2;
    iVar6 = iVar6 + 0x18;
    iVar5 = iVar5 + 0x18;
  } while ((int)uVar10 < 4);
  lVar3 = func_003A1FC0(param_4);
  if (lVar3 == 4) {
    lVar3 = func_001AE550(1.0f,g_007A2174,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
    (*(u32 *)(g_007A22BC + 0x0)) = (u32)(lVar3 == 0 || (*(u32 *)(g_007A22BC + 0x0)) != 0);
    func_002EF080(param_2,(*(short *)((u8 *)zb_10 + 0)),(*(u16 *)((u8 *)zb_10 + 2)),(*(short *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),0x80,3);
  }
  else {
    lVar3 = func_001AE550(1.0f,g_007A2174,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
    (*(u32 *)(g_007A22BC + 0x0)) = (u32)(lVar3 == 0 || (*(u32 *)(g_007A22BC + 0x0)) != 0);
    (*(u32 *)((u8 *)zb_40 + 0)) = func_003A2290(param_4);
    (*(u8 *)((u8 *)zb_40 + 4)) = func_003A1FC0(param_4);
    (*(u8 *)((u8 *)zb_40 + 5)) = func_003A20D0(param_4);
    (*(u8 *)((u8 *)zb_40 + 6)) = func_003A2150(param_4);
    (*(u32 *)((u8 *)zb_40 + 7)) = func_003A21D0(param_4);
    uStack_38 = func_003A2320(param_4);
    uStack_37 = func_003A23A0(param_4);
    uStack_36 = func_003A2500(param_4);
    uStack_35 = func_003A2580(param_4);
    uStack_34 = func_003A2600(param_4);
    uVar4 = PS2_ADDR(func_003A2050(param_4));
    func_00120928((char *)(auStack_2d),(const char *)PS2_PTR(uVar4));
    bStack_33 = 0;
    uVar10 = 0;
    do {
      lVar3 = func_003A26E0(param_4,uVar10);
      if (lVar3 == 0) {
        bVar1 = 0;
      }
      else {
        bVar1 = (u8)(1 << (uVar10 & 0x1f));
      }
      uVar10 = uVar10 + 1;
      bStack_33 = bStack_33 | bVar1;
    } while ((int)uVar10 < 4);
    iVar5 = 0;
    puVar7 = ((void *)((u8 *)zb_40 + 0));
    do {
      uVar2 = func_003A2450(param_4,iVar5);
      *(u8 *)PS2_PTR(((int)puVar7 + 0xe)) = uVar2;
      iVar5 = iVar5 + 1;
      puVar7 = (u32 *)PS2_PTR(((int)puVar7 + 1));
    } while (iVar5 < 5);
    func_002D07E0(param_3,param_1,0,(*(short *)((u8 *)zb_10 + 0)),(u8 *)PS2_PTR((*(u16 *)((u8 *)zb_10 + 2))),3,uVar11,0, (void *)((u8 *)zb_40), 0);
  }
  return;
}

/* 0x002EFB40, 0x24 bytes. */
void func_002EFB40(void)
{
    u32 * puVar1;

  
  puVar1 = (u32 *)func_001A1950();
  *puVar1 = 0;
  func_001A1CD0();
  return;
}

/* 0x00370A00, 0x628 bytes. */
void func_00370A00(void)
{
    int aiStack_760[416];
    u32 auStack_70[28];
    u32 auStack_e0[28];
    int bVar3;
    int cVar13;
    int iVar15;
    int iVar16;
    int iVar17;
    int iVar21;
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    long long lVar11;
    long long lVar12;
    int * piVar19;
    int * piVar20;
    int * piVar4;
    u32 * puVar1;
    u32 * puVar14;
    u32 * puVar18;
    unsigned long long uVar10;
    u32 uVar2;
    unsigned long long uVar9;
    u32 unaff_s4_lo;

  
  piVar4 = (int *)func_002F7B10();
  iVar5 = func_003704C0((int *)(auStack_e0));
  if (iVar5 != 0) {
    iVar6 = iVar5;
    if (0xf < iVar5) {
      iVar6 = 0xf;
    }
    iVar6 = func_00370570((int *)(auStack_70),iVar6);
    if (iVar6 != 0) {
      func_002F7C40(auStack_70,iVar6);
      iVar17 = 0;
      if (0 < iVar6) {
        puVar14 = auStack_70;
        puVar18 = auStack_e0 + iVar5;
        do {
          iVar7 = func_003707A0((int *)(auStack_e0),iVar5);
          if (iVar5 <= iVar7) {
            return;
          }
          uVar2 = *puVar14;
          puVar1 = puVar18 + -1;
          unaff_s4_lo = auStack_e0[iVar7];
          iVar5 = iVar5 + -1;
          puVar18 = puVar18 + -1;
          auStack_e0[iVar7] = *puVar1;
          func_0030A870(0,uVar2,unaff_s4_lo,0,0,1);
          uVar9 = func_002F4080(*puVar14);
          uVar10 = func_002FB910();
          func_002F9900(uVar9,uVar10);
          iVar17 = iVar17 + 1;
          puVar14 = puVar14 + 1;
        } while (iVar17 < iVar6);
      }
      iVar5 = 0;
      if (0 < iVar6) {
        puVar14 = auStack_70;
        do {
          lVar11 = func_002F4080(*puVar14);
          bVar3 = false;
          if (-1 < lVar11) {
            lVar12 = func_0030AB90();
            bVar3 = lVar11 < lVar12;
          }
          if (bVar3) {
            if (iVar5 < 3) {
              cVar13 = '\x02';
            }
            else {
              cVar13 = iVar5 < 7;
            }
            if (cVar13 == '\x02') {
              func_002F9E10(lVar11,3);
              func_002F9F40(lVar11,0xff);
              func_002FA0D0(lVar11,7);
              func_002FA220(lVar11,0xff);
            }
            else if (cVar13 == '\x01') {
              func_002F9E10(lVar11, 0xff);
              uVar9 = func_0030AC50(unaff_s4_lo);
              func_002F9F40(lVar11,uVar9);
              func_002FA0D0(lVar11,2);
              uVar9 = func_0030AC50(unaff_s4_lo);
              func_002FA220(lVar11,uVar9);
            }
            else {
              func_002F9E10(lVar11,1);
              uVar9 = func_0030AC50(unaff_s4_lo);
              func_002F9F40(lVar11,uVar9);
              func_002FA0D0(lVar11,7);
              uVar9 = func_0030AC50(unaff_s4_lo);
              func_002FA220(lVar11,uVar9);
            }
          }
          iVar5 = iVar5 + 1;
          puVar14 = puVar14 + 1;
        } while (iVar5 < iVar6);
      }
      iVar5 = func_003704C0((int *)(auStack_e0));
      if ((iVar5 != 0) && (iVar17 = 0, 0 < iVar5)) {
        puVar14 = auStack_e0;
        do {
          func_002F7C40(auStack_70,iVar6);
          uVar9 = func_003708B0(*puVar14,(int *)(auStack_70),iVar6);
          func_0030AF20(*puVar14,uVar9);
          iVar17 = iVar17 + 1;
          puVar14 = puVar14 + 1;
        } while (iVar17 < iVar5);
      }
      iVar5 = func_002F7D90(0,0x2f85e0,0,0,0,0);
      if (iVar5 != 0) {
        func_002F7C40((unsigned int *)(piVar4),iVar5);
        iVar17 = 0;
        iVar7 = 0;
        if (0 < iVar5) {
          piVar19 = piVar4;
          do {
            iVar16 = *piVar19;
            if ((iVar16 < 0x1c) ||
               ((399 < iVar16 && iVar16 < 0x19f &&
                (lVar11 = func_0039E650(iVar16 + -400), lVar11 != 0)))) {
              iVar7 = iVar7 + 1;
            }
            iVar17 = iVar17 + 1;
            piVar19 = piVar19 + 1;
          } while (iVar17 < iVar5);
        }
        iVar17 = 0;
        iVar16 = 0;
        if (0 < iVar5) {
          piVar19 = aiStack_760;
          piVar20 = aiStack_760 + iVar7;
          do {
            iVar21 = *piVar4;
            if ((iVar21 < 0x1c) ||
               ((399 < iVar21 && iVar21 < 0x19f &&
                (lVar11 = func_0039E650(iVar21 + -400), lVar11 != 0)))) {
              *piVar19 = *piVar4;
              piVar19 = piVar19 + 1;
            }
            else {
              *piVar20 = *piVar4;
              piVar20 = piVar20 + 1;
            }
            iVar16 = iVar16 + 1;
            iVar17 = iVar17 + 1;
            piVar4 = piVar4 + 1;
          } while (iVar17 < iVar5);
        }
        iVar17 = 0;
        iVar21 = 0;
        iVar5 = 0;
        if (0 < iVar16) {
          piVar4 = aiStack_760;
          do {
            if (0x96 - iVar6 < iVar5) break;
            iVar15 = 0;
            lVar11 = func_0030AB90();
            if (0 < lVar11) {
              do {
                uVar9 = func_0030AFF0(iVar15);
                lVar11 = func_002F8CB0(uVar9);
                if ((lVar11 != 0) && (lVar11 = func_00370970((int *)(auStack_70),iVar6,uVar9), lVar11 != 0)) {
                  lVar11 = func_0030C6A0(iVar15);
                  if (lVar11 < 3) {
                    iVar8 = *piVar4;
                    if (((iVar8 < 0x1c) ||
                        ((399 < iVar8 && iVar8 < 0x19f &&
                         (lVar11 = func_0039E650(iVar8 + -400), lVar11 != 0)))) &&
                       (g_7000015C = g_7000015C * 0x41c64e6d + 0x3039,
                       (g_7000015C >> 0x10) % 100 < 0x32)) {
                      piVar19 = aiStack_760 + iVar17;
                      piVar4 = piVar4 + 1;
                      iVar17 = iVar17 + 1;
                      func_002F7300(*piVar19,uVar9,iVar15,2);
                    }
                    else {
                      iVar8 = iVar7 + iVar21;
                      iVar21 = iVar21 + 1;
                      func_002F7300(aiStack_760[iVar8],uVar9,iVar15,2);
                    }
                    break;
                  }
                  lVar11 = func_0030C660(iVar15);
                  if (lVar11 < 6) {
                    iVar8 = iVar7 + iVar21;
                    iVar21 = iVar21 + 1;
                    func_002F7300(aiStack_760[iVar8],uVar9,iVar15,1);
                    break;
                  }
                }
                iVar15 = iVar15 + 1;
                iVar8 = func_0030AB90();
              } while (iVar15 < iVar8);
            }
            iVar5 = iVar5 + 1;
          } while (iVar5 < iVar16);
        }
        if (iVar17 < iVar7) {
          piVar4 = aiStack_760 + iVar17;
          do {
            func_002F7410(*piVar4);
            iVar17 = iVar17 + 1;
            piVar4 = piVar4 + 1;
          } while (iVar17 < iVar7);
        }
        iVar7 = iVar7 + iVar21;
        if (iVar7 < iVar16) {
          piVar4 = aiStack_760 + iVar7;
          do {
            func_002F7410(*piVar4);
            iVar7 = iVar7 + 1;
            piVar4 = piVar4 + 1;
          } while (iVar7 < iVar16);
        }
      }
    }
  }
  return;
}

/* 0x0038F480, 0x1C bytes. */
void func_0038F480(void)
{
  func_003BE110();
  return;
}

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* 0x003B8E00, 0x830 bytes. */
void func_003B8E00(void)
{
    int aiStack_10[4];
    int cVar2;
    unsigned long long extraout_a2;
    unsigned long long extraout_a2_00;
    unsigned long long extraout_a2_01;
    unsigned long long extraout_a2_02;
    unsigned long long extraout_a2_03;
    unsigned long long extraout_a2_04;
    int iVar13;
    int iVar14;
    int iVar15;
    u8 * iVar4;
    int iVar7;
    long long lVar11;
    int * piVar12;
    short * psVar5;
    u32 uVar1;
    unsigned long long uVar10;
    int uVar3;
    u32 uVar6;
    u32 uVar8;
    unsigned long long uVar9;

  
  iVar4 = func_003B5E90();
  psVar5 = (short *)func_00329860();
  uVar1 = *(u32 *)(iVar4 + 0x724);
  func_00327870();
  aiStack_10[0] = (*(u32 *)(g_0041C330 + 0x0));
  aiStack_10[1] = (*(u32 *)(g_0041C330 + 0x4));
  aiStack_10[2] = (*(u32 *)(g_0041C330 + 0x8));
  aiStack_10[3] = (*(u32 *)(g_0041C330 + 0xC));
  uVar9 = func_002F27D0(uVar1);
  uVar6 = func_00327D50();
  cVar2 = func_003B7EB0();
  iVar14 = 0x9d;
  iVar15 = 0;
  piVar12 = aiStack_10;
  iVar13 = PS2_ADDR(iVar4);
  do {
    if (*(u32 *)((u8 *)PS2_PTR(iVar13) + 0x72c) < 0x19f) {
      iVar7 = func_002F27D0(*(u32 *)((u8 *)PS2_PTR(iVar13) + 0x72c));
      *piVar12 = iVar7;
    }
    iVar15 = iVar15 + 1;
    iVar13 = iVar13 + 4;
    piVar12 = piVar12 + 1;
  } while (iVar15 < 4);
  uVar8 = func_003B8850();
  if (uVar8 == 0x19f) {
    uVar8 = *(u32 *)(iVar4 + 0x72c);
  }
  *(u32 *)(iVar4 + 0x728) = uVar8;
  uVar3 = func_003B7AD0();
  uVar10 = func_003B8D70(0,uVar9,uVar3);
  uVar10 = func_003B8D70(uVar10,uVar9,10);
  uVar10 = func_003B8D70(uVar10,uVar9,0xb);
  uVar10 = func_003B8D70(uVar10,uVar9,0xc);
  uVar3 = func_003B7CF0();
  uVar10 = func_003B8D70(uVar10,uVar9,uVar3);
  uVar10 = func_003B8D70(uVar10,uVar9,cVar2);
  if (aiStack_10[0] != -1) {
    func_003B8D70(uVar10,uVar9,0x1d);
    uVar3 = func_003B8090();
    uVar10 = func_003B8D70(extraout_a2,aiStack_10[0],uVar3);
    uVar10 = func_003B8D70(uVar10,aiStack_10[0],0x23);
  }
  if (aiStack_10[1] != -1) {
    uVar3 = func_003B8120();
    uVar10 = func_003B8D70(extraout_a2_00,aiStack_10[1],uVar3);
    uVar3 = func_003B81B0(cVar2);
    uVar10 = func_003B8D70(uVar10,aiStack_10[1],uVar3);
  }
  if (aiStack_10[2] != -1) {
    uVar3 = func_003B8230();
    uVar10 = func_003B8D70(extraout_a2_01,aiStack_10[2],uVar3);
    uVar3 = func_003B82C0();
    uVar10 = func_003B8D70(uVar10,aiStack_10[2],uVar3);
  }
  if (aiStack_10[3] != -1) {
    uVar3 = func_003B8350();
    func_003B8D70(extraout_a2_02,aiStack_10[3],uVar3);
    uVar3 = func_003B83D0();
    uVar10 = func_003B8D70(extraout_a2_03,aiStack_10[3],uVar3);
  }
  if (aiStack_10[0] != -1) {
    uVar10 = func_003B8D70(uVar10,uVar9,0x53);
  }
  uVar10 = func_003B8D70(uVar10,uVar9,0x54);
  lVar11 = func_00327E90();
  if ((lVar11 < -4) && (lVar11 = func_002F39F0(uVar1), lVar11 < 200)) {
    lVar11 = func_002F33F0(uVar1);
    iVar13 = (int)lVar11;
    if (lVar11 < 0) {
      iVar13 = iVar13 + 3;
    }
    if (4 < iVar13 >> 2) {
      uVar10 = func_003B8D70(uVar10,uVar9,0x55);
      iVar14 = 100;
      goto LAB_003b9170;
    }
  }
  lVar11 = func_00327E90();
  if ((lVar11 < -9) && (lVar11 = func_003B8900(uVar6,0), 9 < lVar11)) {
    uVar10 = func_003B8D70(uVar10,uVar9,0x56);
    iVar14 = 0x70;
  }
LAB_003b9170:
  if ((iVar14 == 0x9d) && (lVar11 = func_003B89C0(uVar6), 0x1d < lVar11)) {
    uVar10 = func_003B8D70(uVar10,uVar9,0x57);
    lVar11 = func_00327A60();
    if ((lVar11 == 0) || (psVar5[0xc] < 0x32)) {
      if (cVar2 == '\x16') {
        uVar10 = func_003B8D70(uVar10,uVar9,0x58);
      }
      else {
        uVar10 = func_003B8D70(uVar10,uVar9,0x59);
      }
      iVar14 = 0x86;
    }
    else {
      uVar10 = func_003B8D70(uVar10,uVar9,0x62);
      iVar14 = 0x92;
    }
  }
  if (((iVar14 == 0x9d) && (9 < (int)psVar5[1] + (int)*psVar5)) &&
     (lVar11 = func_00327E90(), lVar11 < 0)) {
    uVar10 = func_003B8D70(uVar10,uVar9,0x5a);
    if (*psVar5 < 10) {
      if (cVar2 == '\x16') {
        uVar10 = func_003B8D70(uVar10,uVar9,0x5b);
      }
      else {
        uVar10 = func_003B8D70(uVar10,uVar9,0x5c);
      }
    }
    else {
      uVar10 = func_003B8D70(uVar10,uVar9,99);
      iVar14 = 0x92;
    }
  }
  if (iVar14 == 0x9d) {
    if (((cVar2 == '\x1b') || (cVar2 == '\x1a')) || (cVar2 == '\x19')) {
      uVar10 = func_003B8D70(uVar10,uVar9,0x5e);
    }
    else if ((cVar2 == '\x18') || (cVar2 == '\x17')) {
      uVar10 = func_003B8D70(uVar10,uVar9,0x5d);
    }
    else {
      uVar10 = func_003B8D70(uVar10,uVar9,0x5f);
    }
    if (cVar2 == '\x16') {
      uVar10 = func_003B8D70(uVar10,uVar9,0x60);
    }
    else {
      uVar10 = func_003B8D70(uVar10,uVar9,0x61);
    }
    iVar14 = 0x7a;
  }
  if (iVar14 == 0x92) {
    *(u32 *)(iVar4 + 0x744) = 1;
    func_003B8D70(uVar10,uVar9,0x93);
    uVar3 = func_003B87C0();
    uVar10 = func_003B8D70(extraout_a2_04,uVar9,uVar3);
    uVar10 = func_003B8D70(uVar10,uVar9,0x9a);
    func_003B8D70(uVar10,uVar9,0x9b);
  }
  else if (iVar14 == 0x86) {
    *(u32 *)(iVar4 + 0x744) = 2;
    uVar10 = func_003B8D70(uVar10,uVar9,0x87);
    uVar3 = func_003B86B0();
    uVar10 = func_003B8D70(uVar10,uVar9,uVar3);
    func_003B8D70(uVar10,uVar9,0x91);
  }
  else if (iVar14 == 0x7a) {
    *(u32 *)(iVar4 + 0x744) = 0;
    uVar10 = func_003B8D70(uVar10,uVar9,0x7b);
    uVar3 = func_003B85C0();
    uVar10 = func_003B8D70(uVar10,uVar9,uVar3);
    func_003B8D70(uVar10,uVar9,0x85);
  }
  else if (iVar14 == 0x70) {
    *(u32 *)(iVar4 + 0x744) = 2;
    if (uVar8 < 0x19f) {
      uVar9 = func_002F27D0(uVar8);
      uVar9 = func_003B8D70(uVar10,uVar9,0x71);
      uVar3 = func_003B8530();
      uVar10 = func_002F27D0(uVar8);
      uVar9 = func_003B8D70(uVar9,uVar10,uVar3);
      uVar10 = func_002F27D0(uVar8);
      uVar9 = func_003B8D70(uVar9,uVar10,0x78);
      uVar10 = func_002F27D0(uVar8);
      func_003B8D70(uVar9,uVar10,0x79);
    }
    else {
      func_003B8D70(uVar10,uVar9,0x9b);
    }
  }
  else if (iVar14 == 100) {
    *(u32 *)(iVar4 + 0x744) = 2;
    if (uVar8 < 0x19f) {
      uVar9 = func_002F27D0(uVar8);
      uVar9 = func_003B8D70(uVar10,uVar9,0x65);
      uVar3 = func_003B8440();
      uVar10 = func_002F27D0(uVar8);
      uVar9 = func_003B8D70(uVar9,uVar10,uVar3);
      uVar10 = func_002F27D0(uVar8);
      func_003B8D70(uVar9,uVar10,0x6f);
    }
    else {
      func_003B8D70(uVar10,uVar9,0x9b);
    }
  }
  return;
}
/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */

/* 0x003E4AD0, 0x5C bytes. */
void func_003E4AD0(void)
{
    int extraout_a1_lo;
    long long lVar1;

  
  lVar1 = PS2_ADDR(func_003E46F0());
  if (((lVar1 != 0) && (*(int *)PS2_PTR(((int)lVar1 + 4)) != 0)) && (lVar1 = func_003E46B0(), lVar1 != 0)) {
    func_003BD640(extraout_a1_lo + 0x3a,extraout_a1_lo + 0xce,0x4a,0);
  }
  return;
}
