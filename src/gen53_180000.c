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

#define SW2E_OWN_PROTO_func_002F26D0   /* the original callers here do not mask its result */
#define SW2E_OWN_PROTO_func_002C4F40   /* its callers here set the size (f12) last */
#define SW2E_OWN_PROTO_func_002C5020   /* the same */
#define SW2E_OWN_PROTO_func_002C5160   /* the same, and without its unused last argument */
#define SW2E_OWN_PROTO_func_002C98E0   /* a pointer to the colour bytes */
#define SW2E_OWN_PROTO_func_002874C0   /* its callers here pass two more arguments, which it ignores */
#include "sw2e_protos.h"
#ifndef SW2E_PC
int func_002F26D0(int);
void func_002874C0(int, int, int *, int *, int, int);
#define VALUES_2874C0(x, y, a, b, c, d) func_002874C0(x, y, a, b, c, d)
void func_002C4F40(char *, int, int, int, int, int, float);
#define TEXT_2C4F40(size, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, size)
void func_002C5020(char *, int, int, int, int, int, float);
#define TEXT_2C5020(size, s, x, y, a, b, c) func_002C5020(s, x, y, a, b, c, size)
void func_002C98E0(int, int, int, int, int, u8 *, int, int, int);
#define RGB_ARG(g) (g)
void func_002C5160(char *, int, int, int, int, int, float);
#define TEXT_2C5160(size, s, x, y, w, h, a) func_002C5160(s, x, y, w, h, a, size)
#else
unsigned short func_002F26D0(int);
void func_002874C0(int, int, int *, int *);
#define VALUES_2874C0(x, y, a, b, c, d) func_002874C0(x, y, a, b)
void func_002C4F40(float, char *, int, int, int, int, int);
#define TEXT_2C4F40(size, s, x, y, a, b, c) func_002C4F40(size, s, x, y, a, b, c)
void func_002C5020(float, char *, int, int, int, int, int);
#define TEXT_2C5020(size, s, x, y, a, b, c) func_002C5020(size, s, x, y, a, b, c)
void func_002C98E0(int, int, int, int, int, int, int, int, int);
#define RGB_ARG(g) ((int)PS2_ADDR(g))
void func_002C5160(float, char *, int, int, int, int, int, int);
#define TEXT_2C5160(size, s, x, y, w, h, a) func_002C5160(size, s, x, y, w, h, a, 0)
#endif













































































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

extern u8 g_005BA6A0[];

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



/* MISSING ['0x45d2c0'] */



/* MISSING ['0x45cdb8', '0x45d4a0'] */



/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */



/* 0x002456C0, 0x28 bytes, matching. */

int func_002456C0(int param_1, int param_2, int param_3)

{

  return func_002456F0((u8 *)PS2_PTR(param_1),0,(u32 *)PS2_PTR(param_2),param_3);

}



/* MISSING ['0x669de8', '0x669e30'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */



/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */



/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */



#define U32_(p, off) (*(u32 *)((p) + (off)))
#define S32_(p, off) (*(int *)((p) + (off)))

typedef struct { u8 pad[0x1BA8]; int own[2]; int side[2][8]; } PageMarks;

extern char g_004407F8[], g_00440800[];   /* formats: a level, "a/b" */

/* 0x00287A10, 0xB8C bytes, matching. The officer page of the after-battle and shop screens: officer `slot` of
 * side `side` with face, name, marks, level, experience, the eight values and the skill marks
 * (`own`: the page of the player's own officer). */
/* An enum flag: the compiler does not propagate its constant values. */
typedef enum { FLAG_OFF, FLAG_ON } Flag;

void func_00287A10(int bank, int side, int slot, int unused1, int unused2, int own)
{
    char text[32];
    int values[12];
    u8 *w;
    u8 *a;
    u8 *b;
    u8 *me;
    u8 *mem;
    u32 o;
    u16 *r;
    u32 face;
    u8 *h;
    int lv;
    int dp;
    int ex;
    int de;
    int df;
    int k;
    int p;
    Flag n;
    int i;
    int x;
    Flag layer;

    layer = 0;
    w = func_0021A630();
    a = w + 0x111C;
    b = w + 0x13E4;
    me = w + S32_(w, 0x1C) * 0xA0 + 0x4C8;
    mem = w + side * 0x500 + slot * 0xA0 + 0x608;
    o = func_003620E0(side, slot);
    r = (u16 *)PS2_PTR(*(u32 *)g_005BA6A0 + func_002F27D0(o) * 0x2C);
    func_002C7310(2, 0x4C, 0, 0xD8, 0x56, 0x80, 0);
    face = *((u8 *)r + 6);
    h = func_001A93A0(0x12, 0x55, 0, 0x3C, 0x44, 0x80, 0, 0);
    func_001A9B30(h, face, 0);
    func_001AA2C0(h, 0);
    U32_(g_0056CCA4, 0x0) = 6;
    U32_(g_0056CCA4, 0x4) = 6;
    U32_(g_0056CCA4, 0x8) = 6;
    U32_(g_0056CCA4, 0xC) = 6;
    U32_(g_0056CCA4, 0x1C) = 0x41A00000;
    U32_(g_0056CCA4, 0x20) = 0x41A00000;
    func_00146B40((const unsigned char *)func_0019B170(text, r[0], r[1]), 0x52, 0x63, 0x7A, 0x14, 0, 0);
    U32_(g_0056CCA4, 0x1C) = 0x41800000;
    U32_(g_0056CCA4, 0x20) = 0x41800000;
    U32_(g_0056CCA4, 0x0) = 5;
    U32_(g_0056CCA4, 0x4) = 5;
    U32_(g_0056CCA4, 0x8) = 5;
    U32_(g_0056CCA4, 0xC) = 5;
    func_003B4FE0(func_0030AAD0(func_002F5890(o)), 0x52, 0x7B, 0, 0);
    func_003B5070(func_002F4660(o), 0x6A, 0x7B, 0, 0);
    if (S32_(w, 0x1654) == 0) {
        if (o == func_00327870()) {
            func_003B51E0(0x82, 0x7B, 0, 0);
        } else {
            k = 0;
            do {
                if (o == func_00327AE0(k)) {
                    func_003B5240(0x82, 0x7B, 0, 0);
                    break;
                }
            } while (++k < 4);
        }
    }
    if (func_002F59A0(o) != 0)
        func_003B52A0(0x9A, 0x7B, 0, 0);
    if (own != 0 && ((int *)(w + 0x1BA8))[S32_(w, 0x1C)] != 0)
        func_001ABE40((unsigned char *)PS2_PTR(U32_(w, 0x24)), 1, 0x94, 0x8A, 0, 0x48, 0x28, 0x80, 0, 0);
    func_002C7310(0xD6, 0x4C, 0, 0x12A, 0x10E, 0x80, 0);
    func_002D67E0(9, 0xE6, 0x54, 0, 0, 0x80);
    if (own != 0) {
        if (S32_(a, 0x30) == 0xB)
            lv = func_002F41E0(o) + 1;
        else
            lv = func_003DCB00(S32_(w, 0x1C)) + 1;
    } else if ((u32)(S32_(b, 0x204) - 5) < 2) {
        lv = func_002F41E0(o) + 1;
    } else {
        lv = S32_(mem, 0x24);
    }
    func_001204B0(text, g_004407F8, lv);
    TEXT_2C4F40(12.0f, text, 0x122, 0x56, layer, 0, 6);
    if (((int (*)[8])(w + 0x1BB0))[side][slot] != 0
        && ((own != 0 && S32_(a, 0x30) == 0xB) || (own == 0 && (u32)(S32_(b, 0x204) - 5) < 2)))
        func_0028C4A0(0);
    func_002D67E0(8, 0xE6, 0x68, 0, 0, 0x80);
    func_002856D0(bank, 0x15E, 0x6A, 0xC, 0, 1);
    if (own != 0 && S32_(a, 0x30) == 0xB) {
        dp = func_002F34E0(o);
        dp -= func_003DCBB0(S32_(w, 0x1C));
        if (dp < 0)
            func_002F3440(o, func_003DCBB0(S32_(w, 0x1C)));
        func_00287360(dp, 0, 0x15E, 0x6A, 0, 0xC, 0xC, 0x80, 0);
    } else if (own == 0 && (u32)(S32_(b, 0x204) - 5) < 2) {
        func_00287360(func_002F34E0(o) - S32_(mem, 0x28), 0, 0x15E, 0x6A, 0, 0xC, 0xC, 0x80, 0);
    }
    func_003B55A0(0xE6, 0x86, 0, layer);
    if (S32_(w, 0x1654) == 1)
        ex = 10000;
    else if ((own != 0 && S32_(a, 0x30) == 0xB) || (own == 0 && (u32)(S32_(b, 0x204) - 5) < 2))
        ex = func_002F38F0(o);
    else if (own != 0)
        ex = func_002F26D0(func_003DCB00(S32_(w, 0x1C)));
    else
        ex = func_002F26D0(S32_(mem, 0x24) - 1);
    func_001204B0(text, g_00440800, func_0036B340(side, slot), ex);
    TEXT_2C4F40(12.0f, text, 0x122, 0x88, layer, 0, 6);
    func_001A85D0((float)(int)func_0036B340(side, slot) / (float)ex, 0.0f, 1.0f, 0x122, 0x98, 0, 3, 0,
                  0x60, 0);
    if (S32_(w, 0x1654) == 0) {
        if (own != 0 && S32_(a, 0x30) == 0xB) {
            de = func_002F26D0(func_002F41E0(o));
            de -= func_002F26D0(func_003DCB00(S32_(w, 0x1C)));
            if (de < 0)
                func_002F40F0(o, func_003DCB00(S32_(w, 0x1C)));
            func_00287360(de, 0, 0x1A6, 0x88, 0, 0xC, 0xC, 0x80, 0);
        } else if (own == 0 && (u32)(S32_(b, 0x204) - 5) < 2) {
            df = func_002F26D0(func_002F41E0(o));
            func_00287360(df - func_002F26D0(S32_(mem, 0x24) - 1), 0, 0x1A6, 0x88, 0, 0xC, 0xC, 0x80, 0);
        }
    }
    func_002D67E0(0, 0xE6, 0xA4, 0, 0, 0x80);
    func_002D67E0(1, 0xE6, 0xB6, 0, 0, 0x80);
    func_002D67E0(2, 0xE6, 0xC8, 0, 0, 0x80);
    func_002D67E0(3, 0xE6, 0xDA, 0, 0, 0x80);
    func_002D67E0(4, 0xE6, 0xEC, 0, 0, 0x80);
    func_002D67E0(5, 0xE6, 0xFE, 0, 0, 0x80);
    func_002D67E0(6, 0xE6, 0x110, 0, 0, 0x80);
    func_002D67E0(7, 0xE6, 0x122, 0, 0, 0x80);
    func_003B5620(0xE6, 0x134, 0, 0);
    if ((int)o < 0x1C) {
        if ((own != 0 && S32_(a, 0x30) < 0xB) || (own == 0 && (u32)(S32_(b, 0x204) - 3) < 2)) {
            for (p = 0; p <= func_00328A60(o); p++) {
                x = p == 0 ? 0x122 : 0x13E;
                func_003B56E0(p, p == func_00328B00(o), x, 0x134, 0, 0);
            }
        } else {
            if ((func_002F41E0(o) >= 10) < func_00328A60(o))
                n = func_00328A60(o);
            else
                n = (func_002F41E0(o) >= 10);
            for (i = 0; i <= n; i++) {
                x = i == 0 ? 0x122 : 0x13E;
                func_003B56E0(i, i == func_00328B00(o), x, 0x134, 0, 0);
            }
            if ((func_002F41E0(o) >= 10) > func_00328A60(o))
                func_001ABE40((unsigned char *)PS2_PTR(U32_(w, 0x24)), 1, 0x146, 0x138, 0, 0x48, 0x28,
                              0x80, 0, 0);
        }
    } else {
        func_003B56E0(0, 1, 0x122, 0x134, 0, 0);
    }
    if ((own != 0 && S32_(a, 0x30) < 0xB) || (own == 0 && (u32)(S32_(b, 0x204) - 3) < 2)) {
        if (own != 0) {
            VALUES_2874C0(0xD6, 0x4C, (int *)(me + 0x24), (int *)(me + 0x24), 1, (u8)o);
            func_002875F0(0xD6, 0x4C, me + 0x24, me + 0x24);
        } else {
            VALUES_2874C0(0xD6, 0x4C, (int *)(mem + 0x24), (int *)(mem + 0x24), 1, (u8)o);
            func_002875F0(0xD6, 0x4C, mem + 0x24, mem + 0x24);
        }
    } else {
        func_002CA590(o, values);
        if (own != 0) {
            VALUES_2874C0(0xD6, 0x4C, (int *)(me + 0x24), values, 1, (u8)o);
            func_002875F0(0xD6, 0x4C, me + 0x24, (u8 *)values);
        } else {
            VALUES_2874C0(0xD6, 0x4C, (int *)(mem + 0x24), values, 1, (u8)o);
            func_002875F0(0xD6, 0x4C, mem + 0x24, (u8 *)values);
        }
    }
}



/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */



/* 0x00297C00, 0x864 bytes. */

void func_00297C00(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6)

{

    u8 auStack_80[128];

    int iVar10;

    int iVar11;

    int iVar12;

    u8 * iVar5;

    int iVar8;

    long long lVar7;

    int * piVar9;

    u16 * puVar4;

    int uVar1;

    int uVar2;

    int uVar3;

    unsigned long long uVar6;



  

  puVar4 = ((u16 *)PS2_PTR(*(ps2ptr *)(param_1 + 8)));

  iVar8 = *(int *)(param_1 + 0x10) * 0x68;

  piVar9 = (int *)PS2_PTR((iVar8 + 0x6a1d58));

  func_002C7310(param_2,param_3,0,0xfc,0x8c,0x80,param_4);

  uVar1 = *(u8 *)(puVar4 + 3);

  iVar12 = (int)param_2;

  iVar11 = (int)param_3;

  uVar6 = PS2_ADDR(func_001A93A0(iVar12 + 0x10,iVar11 + -0x1e,0,0x40,0x48,0x80,0,1));

  func_001A9B30((unsigned char *)PS2_PTR(uVar6),uVar1,1);

  func_001AA2C0((unsigned char *)PS2_PTR(uVar6),(int)param_4 + 1);

  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;

  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;

  uVar6 = PS2_ADDR(func_0019B170((char *)(auStack_80),*puVar4,puVar4[1]));

  func_00146B40((const unsigned char *)PS2_PTR(uVar6),iVar12 + 0x54,iVar11 + 0x16,0x7a,0x14,param_4,0);

  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

  if ((*(char *)PS2_PTR((*piVar9 + 0x79)) == '\0') && (lVar7 = func_0033BA60((unsigned char **)(piVar9)), lVar7 != 0)) {

    puVar4 = (u16 *)func_00338410(iVar8 / 0x68);

    uVar6 = func_002F4660(*puVar4);

    func_003B5070(uVar6,iVar12 + 0xd0,iVar11 + 0x16,0,param_4);

  }

  func_003B55A0(iVar12 + 0x10,iVar11 + 0x2a,0,param_4);

  iVar10 = iVar8 / 0x68;

  iVar5 = func_00338410(iVar10);

  uVar2 = *(u16 *)(iVar5 + 0x1c);

  iVar5 = func_00338410(iVar10);

  func_001204B0(auStack_80,PS2_PTR(0x440be8),*(u16 *)(iVar5 + 0x1a),uVar2);

  TEXT_2C4F40(14.0f,(char *)(auStack_80),iVar12 + 0x54,iVar11 + 0x2b,param_4,0,6);

  iVar5 = func_00338410(iVar10);

  uVar3 = *(u16 *)(iVar5 + 0x1c);

  iVar5 = func_00338410(iVar10);

  func_001A85D0((float)*(u16 *)(iVar5 + 0x1a) / (float)uVar3,0,1.0f,iVar12 + 0x54,

               iVar11 + 0x39,0,2,0,0x5c,param_4);

  func_002D67E0(0xf,iVar12 + 0x10,iVar11 + 0x46,0,param_4,0x80);

  if (((*(u32 *)(g_00669F60 + 0x0)) & 0xc) == 0) {

    iVar8 = *(int *)(g_006A1DA4 + iVar8);

  }

  else if (*(char *)PS2_PTR((*piVar9 + 0x79)) == '\0') {

    iVar8 = 0x15e;

  }

  else {

    iVar8 = 0x28a;

  }

  func_001A85D0((float)iVar8 / 1000.0f,0,1.0f,iVar12 + 0x54,iVar11 + 0x49,0,6,0,0x5c,param_4);

  if (param_5 == 0) {

    lVar7 = func_0033BD60((unsigned char **)(piVar9));

    if (lVar7 == 0) {

      func_001204B0(auStack_80,PS2_PTR(0x440950));

    }

    else {

      iVar8 = PS2_ADDR(func_00338410(iVar10));

      if (*(char *)((u8 *)PS2_PTR(iVar8) + 8) == '\x04') {

        iVar8 = PS2_ADDR(func_00338410(iVar10));

        uVar6 = PS2_ADDR(func_003DD790(*(u8 *)((u8 *)PS2_PTR(iVar8) + 2)));

        func_00120928((long long unsigned int *)(auStack_80),(int *)PS2_PTR(uVar6));

      }

      else {

        iVar8 = PS2_ADDR(func_00338410(iVar10));

        uVar6 = PS2_ADDR(func_003DD7B0(*(u8 *)((u8 *)PS2_PTR(iVar8) + 8)));

        func_00120928((long long unsigned int *)(auStack_80),(int *)PS2_PTR(uVar6));

      }

    }

    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    func_00146B40(auStack_80,iVar12 + 0x54,iVar11 + 0x58,0x8c,0x10,param_4,0);

    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;

    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;

    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;

    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;

    if (((*(char *)PS2_PTR((*piVar9 + 0x79)) == '\0') || (lVar7 = func_0036F390(0,10), lVar7 != 0)) &&

       (iVar8 = PS2_ADDR(func_00338410(iVar10)), *(char *)((u8 *)PS2_PTR(iVar8) + 8) == '\x04')) {

      uVar6 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f6d);

      uVar6 = PS2_ADDR(func_00105860(uVar6,0));

      iVar10 = (int)uVar6;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x20) = 0x3f80000080808080;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x28) = 0x5081588;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x38) = 0x6081988;

      iVar8 = (((iVar11 + 0x58) * 0x280) / 0x1e0) * 0x1c0;

      if (iVar8 < 0) {

        iVar8 = iVar8 + 0x1ff;

      }

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x30) =

           (long long)((iVar12 + 0x10) * 0x10 + 0x7000) |

           (long long)(((iVar8 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x40) =

           (long long)((iVar12 + 0x50) * 0x10 + 0x7000) |

           (long long)((((iVar8 >> 9) + 0x12) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |

           0xfffe00000000;

      func_00105900((unsigned char *)PS2_PTR(uVar6),param_4);

    }

    else {

      uVar6 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f6d);

      uVar6 = PS2_ADDR(func_00105860(uVar6,0));

      iVar10 = (int)uVar6;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x20) = 0x3f80000080808080;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x28) = 0x3081a08;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x38) = 0x4081d08;

      iVar8 = (((iVar11 + 0x58) * 0x280) / 0x1e0) * 0x1c0;

      if (iVar8 < 0) {

        iVar8 = iVar8 + 0x1ff;

      }

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x30) =

           (long long)((iVar12 + 0x10) * 0x10 + 0x7000) |

           (long long)(((iVar8 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;

      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x40) =

           (long long)((iVar12 + 0x40) * 0x10 + 0x7000) |

           (long long)((((iVar8 >> 9) + 0x12) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |

           0xfffe00000000;

      func_00105900((unsigned char *)PS2_PTR(uVar6),param_4);

    }

    func_003B55E0(iVar12 + 0x10,iVar11 + 0x6a,0,param_4);

    iVar10 = 0;

    iVar8 = iVar12 + 0x54;

    do {

      lVar7 = func_0033B920((unsigned char **)(piVar9),iVar10);

      if (lVar7 != 0) {

        func_003B5300(iVar10,iVar8,iVar11 + 0x6a,0,param_4);

        iVar8 = iVar8 + 0x18;

      }

      iVar10 = iVar10 + 1;

    } while (iVar10 < 4);

    if (param_6 != 0) {

      func_00297620(PS2_ADDR(piVar9),iVar12 + -4,iVar11 + 0x66,0xf0,param_4,0);

    }

  }

  return;

}



/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */



/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */



/* 0x0029D6F0, 0x2F8 bytes, matching. */
extern u32 g_0056CCA4_t[];
extern u32 g_0056CCA8_t[];
extern u32 g_0056CCAC_t[];
extern u32 g_0056CCB0_t[];
extern float g_0056CCC0_t[];
extern float g_0056CCC4_t[];
typedef struct {
    int y[3];
} RowHeights;
extern RowHeights g_00411B50_t[];
extern u8 g_00772D30_t[];
extern int g_00772D54_t[];
extern u8 g_00772D98_t[];
extern u8 g_00772DAC_t[];
extern char g_00440BF8_t[];
extern char g_00440C00_t[];
extern ps2ptr g_0042F6B0_t[];
#define FONT_COLOUR_T(c) (g_0056CCA4_t[0] = (c), g_0056CCA8_t[0] = (c), g_0056CCAC_t[0] = (c), g_0056CCB0_t[0] = (c))
#define FONT_SIZE_T(s) (g_0056CCC0_t[0] = (s), g_0056CCC4_t[0] = (s))

void func_0029D6F0(u8 *sel)
{
    u8 alpha;
    RowHeights rows;
    short pos[4];
    char text[128];
    int row;
    int side;
    int map;
    int moving;

    rows = g_00411B50_t[0];
    row = sel[0];
    side = sel[1];
    map = sel[2];
    moving = !func_001AE550(1.0f, g_00772D98_t, pos, &alpha, 0);
    g_00772D54_t[0] = moving;
    func_002C7310(pos[0], pos[1], 0, pos[2], pos[3], 0x80, 0);
    if (!moving) {
        alpha = func_002C5AE0(g_00772D30_t);
        func_002C65C0(-0x3C, rows.y[row], 0x100, 0x20, 0, alpha);
    }
    func_001AE550(1.0f, g_00772DAC_t, pos, &alpha, 0);
    func_003B4DE0(pos[0], pos[1], 0, 0x80, 0, !moving && row == 2, 0);
    if (!moving) {
        func_003E3A50(0x18, 0x9A, 0, 0, 0, row == 0);
        func_003E3CE0(0xD8, 0x9A, 0, 0, 0, side == 0);
        func_003E3CE0(0x160, 0x9A, 0, 0, 1, side == 1);
        func_002CA490(0, 0xBA, 0, 0x200, 8, 0x80, 0);
        func_003E3A50(0x18, 0xBA, 0, 0, 1, row == 1);
        func_001204B0(text, g_00440BF8_t, func_0017DC00(map) + 1);
        TEXT_2C5020(16.0f, text, 0x108, 0xC3, 0, 0, 6);
        func_001204B0(text, g_00440C00_t, PS2_PTR(g_0042F6B0_t[(u8)map]));
        FONT_COLOUR_T(6);
        FONT_SIZE_T(16.0f);
        func_00146270((u8 *)text, 0x108, 0xC3, 0, 0);
        FONT_SIZE_T(16.0f);
        FONT_COLOUR_T(5);
        func_002CA490(0, 0xDA, 0, 0x200, 8, 0x80, 0);
    }
}

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */



/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */



/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */



/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */



extern u8 g_00500700[];
typedef struct { int port[2]; } Two_002B89E0;
#define g_0045CF10_two (*(Two_002B89E0 *)&g_0045CF10)
#define PAD_002B89E0(p) (g_00500700 + (p) * 0x88)
/* 0x002B89E0, 0x1E0 bytes, matching. Draws, for each of the two pads that is ready, its button
 * picture and cursor row with pack `pack_a`; 1 when the last one's second box is not shown. */
int func_002B89E0(int pack_a)
{
    u8 *pack = (u8 *)PS2_PTR(pack_a);
    short box[4];
    u8 alpha;
    Two_002B89E0 pads;
    int k;
    int off;

    off = 0;
    pads = g_0045CF10_two;
    for (k = 0; k < 2; k++) {
        if (((PAD_002B89E0(pads.port[k])[0x64] & 1) ? (PAD_002B89E0(pads.port[k])[0x65] & 1) == 1 : 0)) {
            func_001AE550(1.0f, g_00794590 + 0xA4C + k * 0x14, box, &alpha, 0);
            func_001ABE40(pack, 0x36, box[0], box[1], 0, box[2], box[3], alpha, 2, 0);
            off = ((func_001AE550(1.0f, g_00794590 + 0xA74 + k * 0x14, box, &alpha, 0) ? 1 : 0) ^ 1);
            func_001ABEA0(pack, 2, box[0], 0x6E, 0, 0x28, 0x1C, 0, k * 0x1C, 0x28, 0x1C, alpha, 2, 0);
            func_001A5890(box[0] + 0x28, 0x73, 0, 0x80, 2, 0x14, 0x14);
            func_001ABE40(pack, 0x2D, box[0] + 0x3C, 0x71, 0, 0x50, 0x1C, 0x80, 2, 0);
        }
    }
    return off;
}



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */



extern u8 g_00796040[][0xC60];           /* the side records */
extern u8 g_007991C0[];                 /* the areas (0x60 bytes each) */

/* 0x002BFF70, 0x9C bytes. The area box of object `param_1`'s zone (5000 around it). */
int func_002BFF70(u8 *param_1)
{
    float lo[2];
    float hi[2];
    u8 *s = g_00796040[param_1[10]];
    u8 *e = ((u8 (*)[0x60])g_007991C0)[s[5]];

    lo[0] = *(float *)(e + 0x30) - 5000.0f;
    lo[1] = *(float *)(e + 0x34) - 5000.0f;
    hi[0] = *(float *)(e + 0x38) + 5000.0f;
    hi[1] = *(float *)(e + 0x3C) + 5000.0f;
    return func_002BBF60(lo, hi);
}

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */



/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */



/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */



/* 0x002CF370, 0x2F4 bytes, matching. */
extern u32 g_0056CCA4_t[];
extern u32 g_0056CCA8_t[];
extern u32 g_0056CCAC_t[];
extern u32 g_0056CCB0_t[];
extern float g_0056CCC0_t[];
extern float g_0056CCC4_t[];
extern u8 g_0045CF60[8];

static inline u8 group_rank(u8 kind)
{
    int r;

    if (kind == 0x78)
        r = 3;
    else
        r = kind % 4;
    return r;
}

void func_002CF370(int c, u8 *banks, int x, int y, int w, int h, int alpha, u8 *rec, int mark, int lit)
{
    u32 kind;

    func_002C80A0(x, y, 0, w, h, 0x80, alpha);
    if (lit == 1)
        func_002C8500(x, y, 0, w, h, 0x80, alpha);
    else if (group_rank(rec[0]) >= 3)
        func_002C98E0(x, y, 0, w, h, RGB_ARG(g_0045CF60), 0, 0x32, alpha);
    if (mark == 1)
        func_002CE160(c, x + 8, y - 1, 0x18, 0x18, 0x80, 0);
    kind = rec[0];
    if (group_rank(kind) >= 3) {
        TEXT_2C5160(16.0f, (char *)PS2_PTR(((ps2ptr *)g_0042DC10)[rec[0]]), x + 0x44, y + 3, 0x7C, 0, 0);
    } else {
        g_0056CCA4_t[0] = 6;
        g_0056CCA8_t[0] = 6;
        g_0056CCAC_t[0] = 6;
        g_0056CCB0_t[0] = 6;
        g_0056CCC0_t[0] = 16.0f;
        g_0056CCC4_t[0] = 16.0f;
        func_00146B40((const unsigned char *)PS2_PTR(((ps2ptr *)g_0042DC10)[rec[0]]), x + 0x44, y + 3, 0x7C, 0x10, 0, 0);
        g_0056CCC0_t[0] = 16.0f;
        g_0056CCC4_t[0] = 16.0f;
        g_0056CCA4_t[0] = 5;
        g_0056CCA8_t[0] = 5;
        g_0056CCAC_t[0] = 5;
        g_0056CCB0_t[0] = 5;
    }
    func_002CBEC0(*(u32 *)(banks + group_rank(rec[0]) * 4), x + 0x20, y, 0, 0x20, 0x16, alpha, 0x80);
    func_002CDD90(c, x + 0xC4, y + 1, 0x14, 0x14, 0, rec[1]);
}



/* MISSING ['0x45d610'] */



/* MISSING ['0x45d610'] */



/* 0x0038DC80, 0x1D4 bytes, matching. */

unsigned int func_0038DC80(int param_1)
{
    int found;
    u32 i;
    u32 j;
    int id;

    id = 0;
    g_7000015C = g_7000015C | 1;
    switch (param_1) {
    case 0:
    case 1:
    case 2:
    case 6:
        do {
            found = 0;
            i = 0;
            g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
            id = (g_7000015C >> 0x10 & 0xFFFF) % 0x1C;
            do {
                j = 0;
                do {
                    if (id == func_003620E0(i, j)) {
                        found = 1;
                        break;
                    }
                    j = j + 1;
                } while (j < 8);
            } while (!found && (i = i + 1, i < 2));
        } while (found);
        break;
    case 3:
    case 4:
    case 5:
    case 7:
        do {
            do {
                do {
                    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
                    id = (g_7000015C >> 0x10 & 0xFFFF) % 0x19F;
                    found = 0;
                } while (id < 0x1C);
            } while ((id >= 0x190 && id < 0x19F) || func_002F3BB0(id) == 4);
            i = 0;
            do {
                j = 0;
                do {
                    if (id == func_003620E0(i, j)) {
                        found = 1;
                        break;
                    }
                    j = j + 1;
                } while (j < 8);
            } while (!found && (i = i + 1, i < 2));
        } while (found);
    }
    return func_002F27D0(id);
}



/* MISSING ['0x45d7fc'] */



/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */



/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */



/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */



/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */



/* 0x003DACA0, 0x2CC bytes, matching. */
extern char g_0045C4A0[];
void func_003DACA0(void)
{
    char buf[32];
    u8 *st;
    u8 *b;

    st = func_0021A630();
    b = st + 0x1100;
    func_001A3C20(0x6A, 0x85, 0, 300, 0x78, 0x80, 0);
    func_001ABE40((u8 *)PS2_PTR(*(u32 *)(st + 0x24)), func_003DAC30(0) + 4, 0x7A, 0x8D, 0, 0x68, 0x10, 0x80, 0, 0);
    func_001ABE40((u8 *)PS2_PTR(*(u32 *)(st + 0x24)), func_003DAC30(1) + 4, 0x7A, 0xA3, 0, 0x68, 0x10, 0x80, 0, 0);
    func_001ABE40((u8 *)PS2_PTR(*(u32 *)(st + 0x24)), func_003DAC30(2) + 4, 0x7A, 0xB9, 0, 0x68, 0x10, 0x80, 0, 0);
    func_001ABE40((u8 *)PS2_PTR(*(u32 *)(st + 0x24)), func_003DAC30(3) + 4, 0x7A, 0xCF, 0, 0x68, 0x10, 0x80, 0, 0);
    if (*(int *)(st + 0x1654) == 0)
        func_001ABE40((u8 *)PS2_PTR(*(u32 *)(st + 0x24)), func_003DAC30(4) + 4, 0x7A, 0xE5, 0, 0x68, 0x10, 0x80, 0, 0);
    func_002CA490(0x6A, 0x9F, 0, 300, 2, 0x80, 0);
    func_002CA490(0x6A, 0xB5, 0, 300, 2, 0x80, 0);
    func_002CA490(0x6A, 0xCB, 0, 300, 2, 0x80, 0);
    func_002856D0(*(u32 *)(st + 0x1AF0), 0x130, 0x8F, 0xE, 0, 1);
    func_002856D0(*(u32 *)(st + 0x1AF4), 0x130, 0xA5, 0xE, 0, 1);
    func_002856D0(*(u32 *)(b + 0x0), 0x186, 0x8F, 0xE, 0, 1);
    func_001204B0(buf, g_0045C4A0, *(int *)(st + 0x1AE4) != 0 ? g_0045C4A8 + 0x0 : g_0045C4A8 + 0x8, *(u32 *)(b + 0x4));
    TEXT_2C5020(14.0f, buf, 0x186, 0xA5, 0, 0, 6);
    func_002856D0(*(u32 *)(b + 0x8), 0x186, 0xBB, 0xE, 0, 1);
    func_002856D0(*(u32 *)(b + 0xC), 0x186, 0xD1, 0xE, 0, 1);
    if (*(int *)(st + 0x1654) == 0)
        func_002856D0(*(u32 *)(b + 0x10), 0x186, 0xE7, 0xE, 0, 1);
}

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */



/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */

