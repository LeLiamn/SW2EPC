/*
 * gen50_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
void func_0017E060(int param_1);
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
void func_0023F730(u8 *param_1, u8 *param_2, int param_3);
u8 *func_00244BE0(int param_1);
void func_00244D20(u8 *param_1, u8 *param_2);
void func_002454E0(u8 *param_1);
void func_00245510(u8 *param_1);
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
int func_0029D200(int param_1, u8 *param_2);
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
void func_002CFF20(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CFF50(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CFF90(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CFFD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10, int param_11, int param_12);
void func_002D3490(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
void func_002D37C0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002D5C90(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002D5CB0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002D5CE0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
int func_002D6F80(void);
int func_002D6F90(void);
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
void func_002EF150(void);
void func_002EF180(void);
void func_002EF200(void);
void func_002EF300(int p0);
void func_002EF330(int p0);
void func_002EF360(int p0, int p1);
void func_002EFA70(u8 *param_1, u32 *param_2);
void func_002F0490(int param_1);
void func_00320120(void);
int func_0036AA60(void);
void func_0036EB40(int p0);
void func_0036F9D0(int param_1, int param_2);
void func_0036FAE0(int param_1, int param_2);
void func_0036FBE0(int param_1);
void func_003764B0(void);
void func_003765C0(void);
void func_0037DDD0(int param_1, int param_2, int param_3, int param_4);
void func_00380E80(int p0, int p1, int p2, int p3, int p4, int p5);
void func_00381CA0(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_00383A80(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
int func_0038A010(u8 *param_1, u32 *param_2, int *param_3, u32 *param_4);
void func_0038B5C0(void);
void func_0038DC80(int param_1);
void func_0039AD50(int param_1, int param_2);
void func_0039D9D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14);
void func_0039DB70(void);
void func_0039EFB0(int param_1);
void func_003A53A0(int p0, int p1, int p2);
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
void func_003D4D20(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);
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

/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

/* 0x001EB970, 0xE8 bytes. */
void func_001EB970(u8 *param_1)
{
    int uStack_4;

  
  if ((*(int *)(param_1 + 0x18) == 0) || ((*(u32 *)(param_1 + 0x84) & 0x80) != 0)) {
    if (*(float *)(param_1 + 0x38) == 0.0f) {
      if (*(int *)(param_1 + 0x1c) == 0) {
        *(u16 *)(param_1 + 0x44) = *(u16 *)(param_1 + 0x40);
        return;
      }
      uStack_4 = *(u16 *)PS2_PTR((*(int *)(param_1 + 0x1c) + 0x40));
    }
    else {
      uStack_4 = CONCAT11((char)((int)*(float *)(param_1 + 0x3c) / 5000),
                          (char)((int)*(float *)(param_1 + 0x38) / 5000));
    }
  }
  else {
    uStack_4 = *(u16 *)PS2_PTR((*(int *)(param_1 + 0x18) + 0x40));
  }
  *(u16 *)(param_1 + 0x44) = uStack_4;
  return;
}

/* MISSING ['0x45d2c0'] */

/* 0x002153C0, 0x40 bytes. */
int func_002153C0(u16 *param_1)
{
    int iVar1;
    long long lVar2;

  
  g_0045D43C = *param_1;
  g_0045D438 = 0;
  lVar2 = func_00215550(g_0045D2F0,(int)register0x000001c0 + -0x77b8);
  if (lVar2 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = (int)register0x000001c0 + -0x77b2;
  }
  return iVar1;
}

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* MISSING ['0x669de8', '0x669e30'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* 0x00261470, 0xCB8 bytes. */
void func_00261470(u8 *param_1, u8 *param_2)
{
    int bVar4;
    float fVar20;
    float fVar22;
    float fVar26;
    float fVar28;
    int iVar13;
    int iVar15;
    int iVar16;
    int iVar18;
    int iVar21;
    int iVar23;
    int iVar24;
    int iVar25;
    int iVar27;
    int iVar5;
    int iVar7;
    long long lVar12;
    long long lVar17;
    long long lVar6;
    short * psVar19;
    int sVar1;
    int sVar2;
    int sVar3;
    unsigned long long uVar10;
    unsigned long long uVar11;
    unsigned long long uVar14;
    unsigned long long uVar8;
    unsigned long long uVar9;
    long long unaff_s0;

  
  if ((*(u32 *)(param_2 + 0xb8) & 4) == 0) {
    if ((*(u32 *)(param_2 + 0xb8) & 8) != 0) {
      unaff_s0 = 1;
    }
  }
  else {
    unaff_s0 = 0;
  }
  if (unaff_s0 == 0) {
    iVar18 = 0;
  }
  else {
    iVar18 = 0xc0;
  }
  iVar24 = *(int *)(param_2 + 0xc);
  if (iVar24 == 0) {
    iVar21 = 0;
    iVar24 = 0;
  }
  else {
    fVar20 = (float)(int)*(short *)((u8 *)PS2_PTR(iVar24) + 0x80) / 460.0f;
    iVar21 = (int)(fVar20 * 250.0f);
    iVar24 = (int)(fVar20 * ((float)(int)*(short *)((u8 *)PS2_PTR(iVar24) + 0x82) /
                            (float)(int)*(short *)((u8 *)PS2_PTR(iVar24) + 0x80)) * 250.0f);
  }
  iVar5 = (int)unaff_s0 * 0x48;
  sVar1 = *(short *)(param_2 + 0x84);
  psVar19 = (short *)PS2_PTR((iVar5 + 0x669e24));
  fVar28 = (float)(int)*(short *)(param_2 + 0x80);
  sVar2 = *(short *)(param_2 + 0x82);
  iVar23 = (int)*(short *)(g_00669E24 + iVar5);
  iVar5 = (int)*(short *)(param_2 + 0x86) / iVar23;
  sVar3 = *(short *)(param_2 + 0x88);
  iVar25 = (int)(((float)iVar23 / 460.0f) * 250.0f);
  fVar20 = (float)(int)*(short *)(param_2 + 0x86);
  fVar22 = fVar20 / 460.0f;
  fVar26 = (fVar28 / 460.0f) * 250.0f;
  iVar27 = (int)fVar26;
  iVar23 = (int)(fVar22 * 250.0f);
  if (iVar21 < 1) {
    *(unsigned long long *)(param_1 + 0x5d0) = 0;
    *(unsigned long long *)(param_1 + 0x5e0) = 0;
    *(unsigned long long *)(param_1 + 0x620) = 0;
    *(unsigned long long *)(param_1 + 0x630) = 0;
    *(unsigned long long *)(param_1 + 0x670) = 0;
    *(unsigned long long *)(param_1 + 0x680) = 0;
    *(unsigned long long *)(param_1 + 0x300) = 0;
    *(unsigned long long *)(param_1 + 0x310) = 0;
    *(unsigned long long *)(param_1 + 0x440) = 0;
    *(unsigned long long *)(param_1 + 0x450) = 0;
  }
  else {
    iVar7 = (int)(((u32)((iVar18 + 0x86) * 0x280) / 0x1e0) * 0x1c0) >> 9;
    uVar11 = (long long)(iVar7 * 8 + 0x7900) << 0x10;
    uVar8 = (long long)((iVar7 + 0xe) * 8 + 0x7900) << 0x10;
    *(unsigned long long *)(param_1 + 0x5d0) = uVar11 | 0xfffd00006f80;
    *(unsigned long long *)(param_1 + 0x5e0) = uVar8 | 0xfffd00007100;
    *(unsigned long long *)(param_1 + 0x620) = uVar11 | 0xfffd00007100;
    uVar14 = (unsigned long long)((iVar21 + 0x10) * 0x10 + 0x7000);
    *(unsigned long long *)(param_1 + 0x630) = uVar14 | uVar8 | 0xfffd00000000;
    *(unsigned long long *)(param_1 + 0x670) = uVar14 | uVar11 | 0xfffd00000000;
    *(unsigned long long *)(param_1 + 0x680) = (long long)((iVar21 + 0x30) * 0x10 + 0x7000) | uVar8 | 0xfffd00000000;
    iVar7 = (int)(((u32)((iVar18 + 0x88) * 0x280) / 0x1e0) * 0x1c0) >> 9;
    uVar8 = (long long)(iVar7 * 8 + 0x7900) << 0x10 | 0xfffd00007100;
    *(unsigned long long *)(param_1 + 0x300) = uVar8;
    *(unsigned long long *)(param_1 + 0x310) =
         (long long)((iVar21 + 0x14) * 0x10 + 0x7000) | (long long)((iVar7 + 5) * 8 + 0x7900) << 0x10 |
         0xfffd00000000;
    *(unsigned long long *)(param_1 + 0x440) = uVar8;
    *(unsigned long long *)(param_1 + 0x450) =
         (long long)((iVar24 + 0x10) * 0x10 + 0x7000) | (long long)((iVar7 + 4) * 8 + 0x7900) << 0x10 |
         0xfffd00000000;
    *(unsigned long long *)(param_1 + 0x430) = 0x3f8000008008386b;
  }
  iVar15 = 0;
  iVar13 = 0;
  iVar7 = (int)(((u32)((iVar18 + 0x9f) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar24 = PS2_ADDR(param_1);
  do {
    if (iVar15 < iVar5) {
      iVar16 = iVar13 + iVar25;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar24) + 0x530) =
           (long long)((iVar16 + 0xc) * 0x10 + 0x7000) | (long long)(iVar7 * 8 + 0x7900) << 0x10 |
           0xfffd00000000;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar24) + 0x540) =
           (long long)((iVar16 + 0x14) * 0x10 + 0x7000) | (long long)((iVar7 + 0xb) * 8 + 0x7900) << 0x10 |
           0xfffd00000000;
    }
    else {
      *(unsigned long long *)((u8 *)PS2_PTR(iVar24) + 0x530) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar24) + 0x540) = 0;
    }
    iVar15 = iVar15 + 1;
    iVar24 = iVar24 + 0x50;
    iVar13 = iVar13 + iVar25;
  } while (iVar15 < 2);
  uVar8 = (unsigned long long)((iVar23 + 0x10) * 0x10 + 0x7000);
  *(unsigned long long *)(param_1 + 0x720) =
       uVar8 | (long long)(((int)(((u32)((iVar18 + 0xa8) * 0x280) / 0x1e0) * 0x1c0) >> 9) * 8 + 0x7900)
               << 0x10 | 0xfffd00000000;
  iVar24 = (int)(((u32)((iVar18 + 0x9d) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  uVar11 = (long long)(iVar24 * 8 + 0x7900) << 0x10;
  *(unsigned long long *)(param_1 + 0x760) = uVar8 | uVar11 | 0xfffd00000000;
  *(unsigned long long *)(param_1 + 0x770) =
       (long long)((iVar23 + 0x30) * 0x10 + 0x7000) | (long long)((iVar24 + 0xe) * 8 + 0x7900) << 0x10 |
       0xfffd00000000;
  *(unsigned long long *)(param_1 + 0x3b0) =
       (long long)((iVar23 + 0x14) * 0x10 + 0x7000) |
       (long long)(((int)(((u32)((iVar18 + 0xa7) * 0x280) / 0x1e0) * 0x1c0) >> 9) * 8 + 0x7900) << 0x10
       | 0xfffd00000000;
  *(unsigned long long *)(param_1 + 0x4f0) =
       (long long)(((int)(fVar22 * ((float)(int)sVar3 / fVar20) * 250.0f) + 0x10) * 0x10 + 0x7000) |
       (long long)(((int)(((u32)((iVar18 + 0xa6) * 0x280) / 0x1e0) * 0x1c0) >> 9) * 8 + 0x7900) << 0x10
       | 0xfffd00000000;
  func_0025C160(param_1 + 0x4b0,(int)*(short *)(param_2 + 0x88) / (int)*psVar19);
  uVar8 = (unsigned long long)((iVar27 + 0x10) * 0x10 + 0x7000);
  *(unsigned long long *)(param_1 + 0x810) = uVar8 | uVar11 | 0xfffd00000000;
  iVar24 = (int)(((u32)((iVar18 + 0x91) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  *(unsigned long long *)(param_1 + 0x850) = uVar8 | (long long)(iVar24 * 8 + 0x7900) << 0x10 | 0xfffd00000000;
  *(unsigned long long *)(param_1 + 0x860) =
       (long long)((iVar27 + 0x30) * 0x10 + 0x7000) | (long long)((iVar24 + 0xe) * 8 + 0x7900) << 0x10 |
       0xfffd00000000;
  *(unsigned long long *)(param_1 + 0x360) =
       (long long)((iVar27 + 0x14) * 0x10 + 0x7000) |
       (long long)(((int)(((u32)((iVar18 + 0x9b) * 0x280) / 0x1e0) * 0x1c0) >> 9) * 8 + 0x7900) << 0x10
       | 0xfffd00000000;
  uVar8 = (long long)(((int)(((u32)((iVar18 + 0x9a) * 0x280) / 0x1e0) * 0x1c0) >> 9) * 8 + 0x7900) <<
          0x10;
  *(unsigned long long *)(param_1 + 0x4a0) =
       (long long)(((int)((fVar28 / 460.0f) * ((float)(int)sVar2 / fVar28) * 250.0f) + 0x10) * 0x10 +
             0x7000) | uVar8 | 0xfffd00000000;
  uVar10 = 0;
  *(unsigned long long *)(param_1 + 0x400) =
       (long long)(((int)((fVar26 * (float)(int)sVar1) / fVar28) + 0x10) * 0x10 + 0x7000) | uVar8 |
       0xfffd00000000;
  uVar9 = 0;
  sVar1 = *(short *)(param_2 + 0x80);
  iVar24 = (int)sVar1;
  if (sVar1 < 0) {
    iVar24 = iVar24 + 3;
  }
  lVar6 = (long long)(iVar24 >> 2);
  if (lVar6 < 0x32) {
    sVar2 = *(short *)(param_2 + 0x82);
  }
  else {
    lVar6 = 0x32;
    sVar2 = *(short *)(param_2 + 0x82);
  }
  lVar12 = (long long)sVar2;
  if (lVar12 < lVar6) {
    uVar9 = 1;
    *(unsigned long long *)(param_1 + 0x3e0) = 0x3f80000078272560;
  }
  else {
    iVar24 = (int)sVar1;
    if (sVar1 < 0) {
      iVar24 = iVar24 + 1;
    }
    if ((long long)(iVar24 >> 1) < 100) {
      bVar4 = lVar12 < iVar24 >> 1;
    }
    else {
      bVar4 = lVar12 < 100;
    }
    if (bVar4) {
      uVar10 = 1;
      *(unsigned long long *)(param_1 + 0x3e0) = 0x3f800000781e5069;
    }
    else {
      *(unsigned long long *)(param_1 + 0x3e0) = 0x3f80000078404f26;
    }
  }
  func_0025BE80(param_1 + 0x460,uVar9,uVar10,*(short *)(param_2 + 0x82) == *(short *)(param_2 + 0x80)
              );
  if (iVar21 < 1) {
    func_0025B880(unaff_s0,param_1,0,iVar18);
    sVar1 = *(short *)(param_2 + 0x88);
  }
  else {
    func_0025B880(unaff_s0,param_1,0,iVar18 + -0xc);
    sVar1 = *(short *)(param_2 + 0x88);
  }
  lVar17 = (long long)(iVar18 + 0xa7);
  iVar21 = 0xc;
  iVar18 = (int)sVar1 / (int)*psVar19;
  lVar6 = func_0025C850(param_1,iVar5,unaff_s0,0xc,lVar17);
  lVar12 = func_0025C3C0(param_1,iVar18,unaff_s0,0xc,lVar17);
  iVar24 = 0;
  if (0 < iVar5) {
    iVar25 = 0x70c0;
    iVar23 = (((int)lVar17 * 0x280) / 0x1e0) * 0x1c0;
    if (iVar23 < 0) {
      iVar23 = iVar23 + 0x1ff;
    }
    iVar27 = (iVar23 >> 9) * 8 + 0x7900;
    iVar23 = ((iVar23 >> 9) + 0x12) * 8 + 0x7900;
    do {
      if ((lVar6 != 0) || (iVar5 + -1 != iVar24)) {
        if ((lVar12 == 0) && (iVar24 < iVar18)) {
          uVar9 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f40);
          *(unsigned long long *)(param_1 + 0x8d8) = uVar9;
          func_0025C750(param_1 + 0x8c0);
        }
        else {
          uVar9 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f41);
          *(unsigned long long *)(param_1 + 0x8d8) = uVar9;
          *(unsigned long long *)(param_1 + 0x8e0) = 0x3f80000080808080;
        }
        uVar8 = (unsigned long long)iVar25;
        iVar25 = iVar25 + 0xe0;
        iVar7 = iVar21 + 0x10;
        *(unsigned long long *)(param_1 + 0x8f0) =
             uVar8 | CONCAT44((int)(short)((u32)iVar27 >> 0x10),iVar27 * 0x10000) | 0xfffd00000000;
        iVar21 = iVar21 + 0xe;
        *(unsigned long long *)(param_1 + 0x900) =
             (long long)(iVar7 * 0x10 + 0x7000) |
             CONCAT44((int)(short)((u32)iVar23 >> 0x10),iVar23 * 0x10000) | 0xfffd00000000;
      }
      iVar24 = iVar24 + 1;
      param_1 = param_1 + 0x50;
    } while (iVar24 < iVar5);
  }
  return;
}

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */

/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */

/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* 0x002C33C0, 0x13C bytes. */
int func_002C33C0(u8 *param_1, int param_2)
{
    int bVar1;
    u8 * iVar5;
    long long lVar3;
    u32 uVar2;
    unsigned long long uVar4;

  
  iVar5 = param_1;
  if ((void *)((u8 *)PS2_PTR(((ps2ptr *)g_00412490)[*(u8 *)(iVar5 + 0x68)])) == func_002C3320) {
    func_0027E6A0(param_1);
  }
  uVar4 = param_2 & 0xff;
  if (uVar4 == 3) {
LAB_002c34c4:
    *(u8 *)(iVar5 + 0x69) = *(u8 *)(iVar5 + 0x69) & 0xfe;
    func_0027E730(param_1,1);
    func_002457D0(PS2_ADDR(param_1));
    return 1;
  }
  if (uVar4 == 1) {
    lVar3 = PS2_ADDR(func_0027E990(10,param_1,param_2));
    if (lVar3 != 0) {
      *(u8 *)(iVar5 + 0x68) = 3;
    }
    goto LAB_002c34c4;
  }
  if (uVar4 != 2) {
    if (uVar4 != 0) {
      return 0;
    }
    uVar2 = func_001FF100(*(u16 *)(iVar5 + 0x54),0xb);
    if ((*(u32 *)((g_00412C60 + 0x0) + (uVar2 & 0xff) * 4) & 0x200) != 0) {
      func_00247060(PS2_ADDR(param_1));
      bVar1 = *(u8 *)(iVar5 + 0x69);
      goto LAB_002c3488;
    }
    func_00247080(PS2_ADDR(param_1));
  }
  bVar1 = *(u8 *)(iVar5 + 0x69);
LAB_002c3488:
  *(u8 *)(iVar5 + 0x69) = bVar1 | 1;
  func_0027E730(param_1,0);
  return 1;
}

/* 0x002CD2C0, 0x1C0 bytes. */
void func_002CD2C0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9)
{
    u8 auStack_20[32];

  
  switch(param_1) {
  case 0:
    func_00120928((long long unsigned int *)(auStack_20),(int *)PS2_PTR(0x442140));
    break;
  case 1:
    func_00120928((long long unsigned int *)(auStack_20),(int *)PS2_PTR(0x442148));
    break;
  case 2:
    func_00120928((long long unsigned int *)(auStack_20),(int *)PS2_PTR(0x442150));
    break;
  case 3:
    func_00120928((long long unsigned int *)(auStack_20),(int *)PS2_PTR(0x442158));
    break;
  case 4:
    func_00120928((long long unsigned int *)(auStack_20),(int *)PS2_PTR(0x442160));
    break;
  case 5:
    func_00120928((long long unsigned int *)(auStack_20),(int *)PS2_PTR(0x442168));
  }
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  if ((long long)param_6 < 0) {
    (*(float *)(g_0056CCA4 + 0x1C)) = (float)(param_6 & 0xffffffff);
    (*(float *)(g_0056CCA4 + 0x20)) = (float)(param_6 & 0xffffffff);
  }
  else {
    (*(float *)(g_0056CCA4 + 0x1C)) = (float)(int)param_6;
    (*(float *)(g_0056CCA4 + 0x20)) = (float)(int)param_6;
  }
  func_00146270(auStack_20,param_3,param_4,param_9,0);
  (*(float *)(g_0056CCA4 + 0x1C)) = 16.0f;
  (*(float *)(g_0056CCA4 + 0x20)) = 16.0f;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  return;
}

/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */

/* 0x002D07E0, 0x5E0 bytes. */
void func_002D07E0(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6, int param_7, int param_8, u32 *param_9, int param_10)
{
    float afStack_10[4];
    u8 auStack_90[128];
    u32 auStack_a0[4];
    int bVar1;
    u8 * iStack_c0;
    int iVar10;
    int iVar11;
    u8 * iVar3;
    int iVar7;
    int iVar9;
    float * pfVar8;
    u32 * puVar5;
    int uStack_d0;
    u32 uStack_e0;
    u32 uStack_f0;
    u32 uVar2;
    u32 uVar4;
    u32 uVar6;
    u32 unaff_s7_lo;

  
  if (param_9 == (u32 *)0x0) {
    if (param_8 != 0) {
      param_7 = param_7 + 0x10;
    }
    iVar3 = func_003DD3C0(param_7);
    iStack_c0 = func_003DD440(param_7);
    uVar4 = param_7;
    if ((param_3 != 0) && (uVar4 = unaff_s7_lo, param_3 == 1)) {
      uVar4 = func_002CDF40(param_7);
    }
    uStack_d0 = func_003DD550(param_7);
    uStack_e0 = func_003DD4F0(param_7);
    uStack_f0 = func_003DD4A0(param_7);
    puVar5 = auStack_a0;
    afStack_10[0] = (float)(int)*(short *)(iVar3 + 0xc) / 100.0f;
    iVar7 = 0;
    afStack_10[1] = (float)(*(short *)(iVar3 + 0x10) + 1) / 6.0f;
    afStack_10[2] = (float)(*(short *)(iVar3 + 0x16) + -0x78) / 120.0f;
    do {
      uVar6 = func_003DD5B0(param_7,iVar7);
      *puVar5 = uVar6;
      iVar7 = iVar7 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar7 < 4);
  }
  else {
    iStack_c0 = (u8 *)PS2_PTR((int)PS2_ADDR(param_9) + 0x13);
    if (param_3 == 0) {
      uVar4 = (u32)*(u8 *)PS2_PTR(((int)param_9 + 5));
    }
    else {
      uVar4 = unaff_s7_lo;
      if (param_3 == 1) {
        uVar4 = func_002CDF40(*(u8 *)PS2_PTR(((int)param_9 + 5)));
      }
    }
    uStack_d0 = *(u8 *)PS2_PTR(((int)param_9 + 6));
    uStack_e0 = (u32)*(u8 *)(param_9 + 2);
    uStack_f0 = *param_9;
    afStack_10[0] = (float)*(u8 *)PS2_PTR(((int)param_9 + 10)) / 100.0f;
    bVar1 = *(u8 *)PS2_PTR(((int)param_9 + 0xd));
    afStack_10[1] = (float)*(u8 *)PS2_PTR(((int)param_9 + 0xb)) / 50.0f;
    uVar6 = 0;
    puVar5 = auStack_a0;
    afStack_10[2] = (float)(int)(*(u8 *)(param_9 + 3) - 0x78) / 120.0f;
    do {
      uVar2 = uVar6 & 0x1f;
      uVar6 = uVar6 + 1;
      *puVar5 = (u32)(((u32)bVar1 & 1 << uVar2) != 0);
      puVar5 = puVar5 + 1;
    } while ((int)uVar6 < 4);
  }
  uVar4 = func_002D07A0(uVar4);
  func_002C7310(param_4,PS2_ADDR(param_5),0,0xda,0xc2,0x80,param_6);
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;
  iVar7 = (int)param_4;
  iVar3 = param_5;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;
  func_00146B40(iStack_c0,iVar7 + 0x10,PS2_ADDR(iVar3 + 8),0xba,0x14,param_6,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  if (param_3 == 0) {
    if (param_9 == (u32 *)0x0) {
      func_002CE030(param_2,iVar7 + 0x10,PS2_ADDR(iVar3 + 0x20),0x68,0x50,param_6,uVar4 & 0xff);
    }
    else {
      func_002CE0C0(param_2,iVar7 + 0x10,PS2_ADDR(iVar3 + 0x20),0x68,0x50,param_6,uVar4 & 0xff);
    }
  }
  else if (param_3 == 1) {
    func_002CBEC0(param_2 + uVar4,iVar7 + 0x10,PS2_ADDR(iVar3 + 0x20),0,0x68,0x50,param_6,0x80);
  }
  func_002CE110(param_1,iVar7 + 0x7c,PS2_ADDR(iVar3 + 0x20),0xffffffffffffffff,0xffffffffffffffff,param_6,
               uStack_d0);
  func_003B5750(1,iVar7 + 0x7c,PS2_ADDR(iVar3 + 0x36),0,param_6);
  func_001204B0(auStack_90,PS2_PTR(0x442198),uStack_e0 + 1);
  func_002C5020(16.0f,(char *)(auStack_90),iVar7 + 0xc4,PS2_ADDR(iVar3 + 0x36),param_6,0,6);
  func_003B5750(2,iVar7 + 0x7c,PS2_ADDR(iVar3 + 0x48),0,param_6);
  func_001204B0(auStack_90,PS2_PTR(0x442198),uStack_f0);
  func_002C5020(16.0f,(char *)(auStack_90),iVar7 + 0xc4,PS2_ADDR(iVar3 + 0x5a),param_6,0,6);
  iVar10 = 0;
  iVar9 = 0x72;
  pfVar8 = afStack_10;
  iVar11 = 0x76;
  do {
    func_002D6930(iVar10 + 2,iVar7 + 0x10,PS2_ADDR(iVar3 + iVar9),0,0xffffffffffffffff,0xffffffffffffffff,
                 param_6,0x80);
    func_001A85D0(*pfVar8,0,1.0f,iVar7 + 0x50,PS2_ADDR(iVar3 + iVar11),0,10,10,0x60,param_6);
    iVar10 = iVar10 + 1;
    iVar9 = iVar9 + 0x12;
    pfVar8 = pfVar8 + 1;
    iVar11 = iVar11 + 0x12;
  } while (iVar10 < 3);
  iVar10 = 0;
  iVar9 = 0;
  puVar5 = auStack_a0;
  iVar11 = 0x10;
  do {
    if (*puVar5 != 0) {
      func_003B57B0(iVar9,iVar7 + iVar11,PS2_ADDR(iVar3 + 0xa9),0,param_6,0x80);
      iVar10 = iVar10 + 1;
      iVar11 = iVar11 + 0x50;
      if (1 < iVar10) break;
    }
    iVar9 = iVar9 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar9 < 4);
  if (param_10 != 0) {
    func_001ABE40((unsigned char *)PS2_PTR(param_1),0x2c,iVar7 + 0x90,PS2_ADDR(iVar3 + -0x10),0,0xffffffffffffffff,0xffffffffffffffff,
                 0x80, param_6, 0);
  }
  return;
}

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
