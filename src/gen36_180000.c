/*
 * gen36_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

extern u8 g_0076EC40[0x18];
extern u8 g_0076F3B0[0x18];
extern u8 g_00772670[0x18];
extern u8 g_00772688[0x18];
extern u8 g_007726A0[0x18];
extern u8 g_007726B4[0x18];
extern u8 g_007726C8[0x18];
extern u8 g_007726D0[0x18];
extern u8 g_007726DC[0x18];
extern u8 g_00772808[0x18];
extern u8 g_00772810[0x18];
extern u8 g_0077281C[0x18];
extern u8 g_00772A9C[0x18];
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
extern u8 g_007802B8[0x18];
extern u8 g_007802D0[0x18];
extern u8 g_00780338[0x18];
extern u8 g_007803D8[0x18];
extern u8 g_00794E30[0x18];
extern u8 g_00794FAC[0x18];
extern u8 g_0079502C[0x18];
extern u8 g_007A2034[0x18];
extern u8 g_007A2174[0x18];
extern u8 g_007A2188[0x18];
extern u8 g_007B9E74[0x18];
extern u8 g_007B9E84[0x18];
extern u8 g_007BA7F0[0x18];
extern u8 g_007BA7FC[0x18];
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


#define true 1
#define false 0

extern u8 g_00100001[0x6];
extern u8 g_00400870[0x4];
extern u8 g_0040C3F0[0x8];
extern u8 g_0040CDAE[0x4];
extern u8 g_0040CFF0[0x28];
extern u8 g_0040E720[0x24];
extern u8 g_0040E940[0x28];
extern u8 g_00410AC0[0x8];
extern u8 g_00411160[0x38];
extern u8 g_004111E0[0x38];
extern u8 g_00411220[0x3C];
extern u8 g_004112A0[0x24];
extern u8 g_00411444[0x4];
extern u8 g_00411820[0x40];
extern u8 g_00411880[0x4];
extern u8 g_00411890[0x10];
extern u8 g_00411980[0x28];
extern u8 g_004119B0[0x4];
extern u8 g_00411B50[0xC];
extern u8 g_00411EB0[0x10];
extern u8 g_00411EC0[0x10];
extern u8 g_00411ED0[0x18];
extern u8 g_00411EF0[0x18];
extern u8 g_00412020[0x400];
extern u8 g_00412190[0x4];
extern u8 g_004121F0[0x4];
extern u8 g_00412230[0x4];
extern u8 g_004123A5[0x20];
extern u8 g_00412490[0x400];
extern u8 g_00412560[0x38];
extern u8 g_004125E0[0x40];
extern u8 g_00412620[0x38];
extern u8 g_00412C60[0x4];
extern u8 g_00417468[0xC];
extern u8 g_00417480[0x4];
extern u8 g_0041C160[0x20];
extern u8 g_0041C400[0x10];
extern u8 g_0041CF00[0x4];
extern u8 g_0041D008[0xC];
extern u8 g_0041D060[0xF4];
extern u8 g_0041D1A0[0x150];
extern u8 g_004251F0[0x1];
extern u8 g_00428138[0x4];
extern u8 g_004281BD[0x4];
extern u8 g_00428B78[0x5];
extern u8 g_00428B7A[0x4];
extern u8 g_0042A290[0x4];
extern u8 g_0042A2E0[0x400];
extern u8 g_0042A2E4[0x4];
extern u8 g_0042D3E0[0x400];
extern u8 g_0042DC10[0x400];
extern u8 g_0042F6B0[0x400];
extern u8 g_0042F910[0x400];
extern u8 g_0043C120[0x400];
extern u8 g_0043C1C4[0x4];
extern u8 g_0043C27C[0x4];
extern u8 g_0043C3A4[0x4];
extern u8 g_0043C478[0x4];
extern u8 g_0043C480[0x4];
extern u8 g_0043C524[0x4];
extern u8 g_0043C534[0x4];
extern u8 g_0043C578[0x4];
extern u8 g_0043C5A8[0x4];
extern u8 g_0043C5F0[0x4];
extern u8 g_0043C6DC[0x4];
extern u8 g_0043C6E0[0x4];
extern u8 g_0043C78C[0x4];
extern u8 g_0043C790[0x4];
extern u8 g_0043C7C8[0x4];
extern u8 g_0043C7E8[0x4];
extern u8 g_0043C82C[0x4];
extern u8 g_0043C830[0x4];
extern u8 g_0043C834[0x4];
extern u8 g_0043C840[0x4];
extern u8 g_0043C844[0x4];
extern u8 g_0043C858[0x4];
extern u8 g_0043C85C[0x4];
extern u8 g_0043C860[0x4];
extern u8 g_0043C864[0x4];
extern u8 g_0043C870[0x4];
extern u8 g_0043C874[0x4];
extern u8 g_0043C878[0x4];
extern u8 g_0043CB24[0x4];
extern u8 g_0043CB28[0x4];
extern u8 g_0043CB2C[0x4];
extern u8 g_0043CB30[0x4];
extern u8 g_0043FDB0[0x10];
extern u8 g_0043FE60[0x4];
extern u8 g_00440638[0x6C];
extern u8 g_00440650[0x1C];
extern u8 g_00440670[0x34];
extern u8 g_00440750[0x8];
extern u8 g_00440810[0x4];
extern u8 g_00440950[0x10];
extern u8 g_004417C0[0x10];
extern u8 g_00441D44[0x6];
extern u8 g_00441F68[0x14];
extern u8 g_00441F80[0x1C];
extern u8 g_00441FA0[0x34];
extern u8 g_00442030[0xC];
extern u8 g_004420B0[0x400];
extern u8 g_00442370[0x4];
extern u8 g_00442BF0[0x4];
extern u8 g_004483A0[0x68];
extern u8 g_00448410[0x17];
extern u8 g_004562F8[0x4];
extern u8 g_0045B6B8[0x1C];
extern u8 g_0045C4A8[0xC];
extern u8 g_0045CDB8[0x4];
extern u8 g_0045CEC7[0x4];
extern u8 g_0045D1F0[0x4];
extern u8 g_0045D2C0[0x4];
extern u8 g_0045D4A0[0x4];
extern u8 g_0045D610[0x4];
extern u8 g_0045D7FC[0x4];
extern u8 g_0045D898[0x4];
extern u8 g_0050074C[0xA2];
extern u8 g_0056CCA0[0x10];
extern u8 g_0056CCA4[0x29];
extern u8 g_0056CCC8[0x4];
extern u8 g_00574E70[0x10];
extern u8 g_005754A0[0x10];
extern u8 g_005B4BC0[0x10];
extern u8 g_005B4D80[0x68];
extern u8 g_005B4FC0[0x68];
extern u8 g_005B5030[0x1];
extern u8 g_005BA6A0[0x4];
extern u8 g_005BA7C4[0x8];
extern u8 g_005BBF18[0x4];
extern u8 g_005BBF1C[0x4];
extern u8 g_005BC024[0x44];
extern u8 g_005BD724[0x4];
extern u8 g_00669D81[0x1];
extern u8 g_00669DB0[0x28];
extern u8 g_00669DB8[0x4];
extern u8 g_00669F60[0x40];
extern u8 g_00669F9C[0x8];
extern u8 g_00669FA4[0x4];
extern u8 g_0068F0F0[0x18];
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
extern u8 g_006939EA[0x4];
extern u8 g_006939F0[0x4];
extern u8 g_006939F4[0x4];
extern u8 g_00693A78[0x4];
extern u8 g_006A1D58[0x4];
extern u8 g_006A1DA4[0x4];
extern u8 g_006A3A30[0x10];
extern u8 g_006A3A38[0x4];
extern u8 g_006A3A40[0x4];
extern u8 g_006A3A44[0x4];
extern u8 g_006A3A98[0x4];
extern u8 g_006A3AAD[0x4];
extern u8 g_006A3AB0[0x4];
extern u8 g_006A3AB2[0x4];
extern u8 g_006A3AE8[0x4];
extern u8 g_006A3AEC[0x4];
extern u8 g_006A95B0[0x10];
extern u8 g_006AA57C[0x4];
extern u8 g_006AA5D0[0x4];
extern u8 g_006AA5E0[0x4];
extern u8 g_00730DE0[0x4];
extern u8 g_00730DF8[0x4];
extern u8 g_00730E14[0x4];
extern u8 g_00732220[0x10];
extern u8 g_00732508[0x4];
extern u8 g_0073255A[0x1];
extern u8 g_0073255C[0x4];
extern u8 g_0073255E[0x4];
extern u8 g_00732560[0x4];
extern u8 g_00732562[0x4];
extern u8 g_00732564[0x4];
extern u8 g_00732566[0x4];
extern u8 g_00732568[0x4];
extern u8 g_0073256A[0x4];
extern u8 g_0073256C[0x4];
extern u8 g_0073256E[0x4];
extern u8 g_00732588[0x4];
extern u8 g_00732589[0x4];
extern u8 g_0073258A[0x4];
extern u8 g_007325A8[0x10];
extern u8 g_007325B8[0x2C];
extern u8 g_0073DCA0[0x4];
extern u8 g_0073DF30[0x4];
extern u8 g_0075294C[0x4];
extern u8 g_0076EC60[0x40];
extern u8 g_0076F3A4[0x24];
extern u8 g_0076F790[0x2C];
extern u8 g_007726B0[0x2A];
extern u8 g_007726F8[0x4];
extern u8 g_007726FA[0x4];
extern u8 g_0077272C[0x4];
extern u8 g_0077272E[0x4];
extern u8 g_00772730[0x4];
extern u8 g_00772732[0x4];
extern u8 g_00772734[0x4];
extern u8 g_00772736[0x4];
extern u8 g_00772738[0x4];
extern u8 g_0077273A[0x4];
extern u8 g_0077273C[0x4];
extern u8 g_0077273D[0x4];
extern u8 g_0077273E[0x4];
extern u8 g_0077273F[0x4];
extern u8 g_00772770[0x4];
extern u8 g_00772772[0x4];
extern u8 g_00772774[0x4];
extern u8 g_00772776[0x4];
extern u8 g_007727AC[0x4];
extern u8 g_007727AE[0x4];
extern u8 g_007727B0[0x4];
extern u8 g_007727B2[0x4];
extern u8 g_007727E0[0x14];
extern u8 g_007727F4[0x26];
extern u8 g_00772910[0xE3];
extern u8 g_007729C8[0x2A];
extern u8 g_007729CC[0x4];
extern u8 g_007729D0[0x24];
extern u8 g_007729DC[0x4];
extern u8 g_00772A10[0x10];
extern u8 g_00772D48[0x10];
extern u8 g_00772D54[0x4];
extern u8 g_00773440[0x4];
extern u8 g_00773444[0x4];
extern u8 g_0077BE70[0x10];
extern u8 g_007802A0[0x10];
extern u8 g_007802FC[0x19C];
extern u8 g_00780490[0x8];
extern u8 g_00794590[0x10];
extern u8 g_00795790[0x8];
extern u8 g_00795FC1[0x3F];
extern u8 g_00795FC4[0xC];
extern u8 g_00796044[0x4];
extern u8 g_00796048[0x4];
extern u8 g_007991F0[0x4];
extern u8 g_007991F4[0x4];
extern u8 g_007991F8[0x4];
extern u8 g_007991FC[0x4];
extern u8 g_00799920[0x4];
extern u8 g_00799924[0x4];
extern u8 g_00799928[0x4];
extern u8 g_0079992A[0x4];
extern u8 g_0079992C[0x4];
extern u8 g_00799A68[0x4];
extern u8 g_00799A70[0x7C];
extern u8 g_007A1C10[0x18];
extern u8 g_007A1E30[0x8];
extern u8 g_007A219B[0x1];
extern u8 g_007A22B8[0x8];
extern u8 g_007A22BC[0x4];
extern u8 g_007B5E20[0x30];
extern u8 g_007B95E0[0x18];
extern u8 g_007B95E8[0x18];
extern u8 g_007B9620[0x10];
extern u8 g_007B9E70[0xC8];
extern u8 g_007BA7F8[0xC];
extern int g_0045CDBC;   /* (small data) */
extern int g_0045CE38;   /* (small data) */
extern int g_0045CE3C;   /* (small data) */
extern int g_0045CE40;   /* (small data) */
extern int g_0045CE41;   /* (small data) */
extern int g_0045CE42;   /* (small data) */
extern int g_0045CEC3;   /* (small data) */
extern int g_0045CF02;   /* (small data) */
extern int g_0045CF06;   /* (small data) */
extern int g_0045CF08;   /* (small data) */
extern int g_0045CF0C;   /* (small data) */
extern int g_0045CF10;   /* (small data) */
extern int g_0045CF14;   /* (small data) */
extern int g_0045CF1A;   /* (small data) */
extern int g_0045CF1E;   /* (small data) */
extern int g_0045CF20;   /* (small data) */
extern int g_0045CF24;   /* (small data) */
extern int g_0045CF30;   /* (small data) */
extern int g_0045CF32;   /* (small data) */
extern int g_0045CF34;   /* (small data) */
extern int g_0045CF36;   /* (small data) */
extern int g_0045CF50;   /* (small data) */
extern int g_0045D0FB;   /* (small data) */
extern int g_0045D0FF;   /* (small data) */
extern int g_0045D1C8;   /* (small data) */
extern int g_0045D2F0;   /* (small data) */
extern int g_0045D2FC;   /* (small data) */
extern int g_0045D374;   /* (small data) */
extern int g_0045D378;   /* (small data) */
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D470;   /* (small data) */
extern int g_0045D4A4;   /* (small data) */
extern int g_0045D4A8;   /* (small data) */
extern int g_0045D4E4;   /* (small data) */
extern int g_0045D540;   /* (small data) */
extern int g_0045D544;   /* (small data) */
extern int g_0045D564;   /* (small data) */
extern int g_0045D5C4;   /* (small data) */
extern int g_0045D5CC;   /* (small data) */
extern int g_0045D5D0;   /* (small data) */
extern int g_0045D5D4;   /* (small data) */
extern int g_0045D5E8;   /* (small data) */
extern int g_0045D5EC;   /* (small data) */
extern int g_0045D600;   /* (small data) */
extern int g_0045D60C;   /* (small data) */
extern int g_0045D6F8;   /* (small data) */
extern int g_0045D7C0;   /* (small data) */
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
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */
#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))   /* (scratchpad) */
#define g_70000D6C (*(int *)PS2_PTR(0x70000D6C))   /* (scratchpad) */

int func_0011B758();
int func_0011ED38();
int func_001204B0();
void *func_00120928();
int func_00124A20();
int func_001251A0();
int func_00125450();
int func_00125508();
int func_00136DE8();
void *func_0014F810();
int func_0017DC00();
int func_001811A0(int, float *, u8 *, u8 *, u8 *, u8 *, int);
int func_001882F0();
int func_0018D500();
void func_001ACA70(u8 *b, u8 *kind, float *pos, float *dir, u8 *unit);
int func_001C1900();
int func_001C2270();
void func_001C2540(float, int, int, int, float *, int);
int func_001C2D30();
int func_001C3AB0();
int func_001C6230();
int func_001C64E0();
int func_001EBFC0();
int func_001ED580();
int func_001EE570();
int func_001FCC90();
int func_002040C0();
int func_00204300();
int func_00204B60();
int func_00207930();
void *func_0021A630();
int func_0022A000();
int func_0022A010();
int func_0022A0E0();
int func_0022A1F0();
int func_0022C370(int, int, float *, int);
int func_00237740();
int func_00247060();
int func_00247B90(float, int, u8 *, int);
int func_002481C0();
int func_002486A0();
int func_002493B0();
int func_00249810();
int func_00249AF0();
void func_0024AF80(u8 *, int, int, float *, int);
int func_00254080();
int func_00254330();
int func_00254470();
int func_00254880();
int func_00271CF0();
int func_0027E220();
int func_00286230();
int func_002863C0();
void func_0028EED0(float *out);
int func_00291F10(int, float *);
int func_00293F90();
int func_00295070();
int func_002969B0();
int func_00296F20();
int func_00298A00();
int func_00299B90();
int func_0029D210();
int func_0029D430();
int func_0029D4B0();
int func_0029F3A0();
int func_002A85C0();
int func_002AA8D0();
int func_002AB0E0();
int func_002AFC20();
int func_002B6340();
int func_002BAE40();
int func_002BAF90();
int func_002BB490();
int func_002BD220();
int func_002BFD30();
int func_002C0010();
int func_002C0C80();
int func_002C1CC0();
int func_002C8AC0();
int func_002CA730();
int func_002CE1B0();
int func_002CEF60();
int func_002CF370();
int func_002CF670();
int func_002CFFD0();
int func_002D07E0();
int func_002E4C40();
int func_002E9FA0();
int func_002EB210();
int func_002ED170();
void *func_002EE5D0();
int func_002F7D90();
int func_00380E80();
int func_0038A010();
int func_003BCAE0();
int func_00412020();
int func_00412490();
void func_001806C0(u8 *param_1);
void func_001817E0(void);
void func_001887A0(u16 *param_1);
void func_001C3800(u32 *param_1, int param_2);
void func_001C3890(float *param_1, int param_2);
void func_001C4D10(int param_1, float *param_2);
void func_001C66C0(u8 *param_1);
void func_001D1B50(u8 *param_1);
void func_001DE980(u8 *param_1);
void func_001EC210(u8 *param_1);
void func_001EC3C0(u8 *param_1);
void func_001EC450(u8 *param_1);
void func_001EC530(u8 *param_1);
void func_001EC5C0(u8 *param_1);
int func_001ED100(int param_1, int param_2, int param_3);
void func_001EDE10(u8 *param_1, int param_2);
void func_001EDFB0(u8 *param_1, int param_2);
int func_001EE150(int param_1);
int func_001EF6B0(u8 *param_1, u8 *param_2, int param_3, int param_4);
void func_00204920(void);
void func_00206080(u8 *param_1);
int func_00206290(u8 *param_1);
int func_00207830(u8 *param_1);
int func_00208470(u32 *param_1);
int func_0020CC60(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_00218E80(void);
void func_002284E0(int param_1);
void func_00229140(void);
void func_00229340(int param_1, int param_2, int param_3);
int func_0022A480(u32 *param_1, u8 *param_2);
int func_0022AF70(int *param_1, u8 *param_2);
int func_0022C9E0(u8 *param_1, int param_2, u8 *param_3, int *param_4);
void func_0022CD40(int param_1, int param_2, int param_3);
void func_0022CD70(int param_1, int param_2);
int func_0022CDA0(u8 *param_1, unsigned long long *param_2, int p2);
void func_0022ECD0(int param_1);
void func_0022F450(int param_1, int param_2);
void func_0022F4B0(int param_1, int param_2);
void func_0022F730(int param_1);
int func_00237800(int param_1);
void func_00239E60(u8 *param_1);
void func_002456C0(int param_1, int param_2, int param_3);
int func_002456F0(u8 *param_1, int param_2, u32 *param_3, int param_4);
void func_002457D0(int param_1);
void func_00245960(int param_1, int param_2);
void func_00245ED0(int param_1, u8 *param_2);
void func_00247410(void);
void func_002474A0(void);
void func_00247850(int param_1, int param_2);
void func_002478E0(int param_1, int param_2);
void func_002554B0(u8 *param_1);
void func_00256310(u8 *param_1);
void func_00258050(u8 *param_1);
void func_002580C0(u8 *param_1);
void func_00258920(u8 *param_1);
void func_00259400(u8 *param_1);
void func_00262130(void);
int func_00271E70(u8 *param_1);
void func_0027A080(int param_1, u32 *param_2, int param_3, int param_4);
int func_0027FC60(u8 *param_1);
void func_002861D0(int param_1, int param_2, int param_3, int param_4, int p4);
void func_00286420(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8);
void func_002875F0(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_00287A10(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_00288660(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6);
void func_00288990(void);
void func_00288AA0(void);
int func_0028CC20(int param_1, int param_2, int param_3, int param_4);
void func_0028FB40(u8 *param_1);
void func_00296340(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_00296930(int param_1, u8 *param_2, u8 *param_3);
void func_00297530(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_00297C00(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_00298670(int param_1, u8 *param_2, int param_3, int param_4, int param_5);
void func_0029A610(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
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
void func_0029D520(int param_1, int param_2, int param_3);
void func_0029D6F0(u8 *param_1);
void func_002A5D70(int param_1, int param_2, int param_3, int p3, int p4, int p5);
void func_002A6430(void);
void func_002A85F0(int param_1, int param_2, int param_3, int param_4);
void func_002AA7B0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
void func_002ABB40(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002AC7F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002ACC30(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_002ACEC0(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_002AFA20(int param_1);
void func_002AFB80(u8 *param_1);
void func_002B4BA0(int param_1, int param_2, int p2, int p3, int p4, int p5);
void func_002B6120(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11);
int func_002B89E0(int param_1);
int func_002B8BC0(int param_1, u32 *param_2, int param_3);
int func_002B9190(int param_1, u32 *param_2, int param_3, int param_4, int param_5);
void func_002B9CC0(int param_1);
int func_002BCC00(u32 *param_1, int param_2);
int func_002BCFA0(u8 *param_1, u8 *param_2, int param_3);
void func_002BFF70(u8 *param_1);
int func_002C0EE0(int param_1);
int func_002C1080(u8 *param_1, int param_2);
void func_002C1DC0(void);
int func_002C1EF0(int *param_1);
void func_002C98E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
int func_002CAA90(int param_1, int param_2);
void func_002CB550(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CC130(unsigned long long *param_1, int param_2, int param_3, int p3);
void func_002CD5E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_002CD940(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CDB70(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CFA00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12);
void func_002CFB80(int param_1, u8 *param_2, int param_3, int param_4, int param_5, u8 *param_6, int param_7);
void func_002CFF50(void);
void func_002CFF90(void);
void func_002D3490(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
void func_002D37C0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002D5CE0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
int func_002DA090(void);
int func_002DC510(u8 *param_1, u32 *param_2);
void func_002DC5C0(u8 *param_1);
int func_002DCE20(float param_1, u8 *param_2);
int func_002DF700(int param_1, int param_2);
int func_002DF770(float param_1, u8 *param_2);
void func_002E05C0(int param_1, int param_2, int param_3);
void func_002E6070(int param_1, int param_2, int param_3, int param_4);
void func_002EF390(int param_1, int param_2, int param_3, int param_4);
void func_002EFA70(u8 *param_1, u32 *param_2);
void func_002F0490(int param_1);
int func_0036AA60(void);
void func_0036E740(int param_1);
void func_003764B0(void);
void func_003765C0(void);
void func_0037DDD0(int param_1, int param_2, int param_3, int param_4);
void func_00381CA0(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_00383A80(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
void func_0038B5C0(void);
void func_0038DC80(int param_1);
void func_0039D9D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14);
void func_0039EFB0(int param_1);
void func_003AEF30(int param_1);
void func_003B4180(int param_1, int param_2, int param_3, int param_4, int *param_5, u16 *param_6, u8 *param_7, int param_8);
void func_003B4F50(int param_1, int p1, int p2, int p3, int p4, int p5);
void func_003B69A0(void);
int func_003B9770(int param_1);
void func_003BC150(void);
void func_003D47A0(int param_1, int param_2, int param_3, int param_4);
void func_003D54C0(void);
void func_003DACA0(void);
void func_003DAF70(void);
void func_003DC300(void);
void func_003DDBD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
void func_003DE580(void);
void func_003DF5C0(int param_1, int param_2, int param_3, u32 *param_4, u32 *param_5);
void func_003E3770(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003E3ED0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003EBE60(void);
void func_003ED480(void);
void func_003EDD00(void);
void func_003EEAE0(void);
void func_003EF930(int param_1, int p1, int p2, int p3, int p4, int p5);
void func_003F0CE0(int param_1, int param_2, u8 *param_3, int param_4, int param_5, int param_6, int param_7);

/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

/* 0x001829E0, 0x15C bytes. */
int func_001829E0(int param_1)
{
    u8 auStack_10[16];
    u8 auStack_20[4];
    int bVar3;
    u8 * iVar2;
    u8 * iVar4;
    u32 uStack_1c;
    u32 uVar1;
    u32 uVar5;

  
  uVar5 = 0;
  iVar4 = g_006A3A30;
  do {
    if ((*(u32 *)(iVar4 + 0xb8) & 1) != 0) {
      func_00118AC0((unsigned int *)(auStack_10),(unsigned char *)PS2_PTR(param_1),0x10);
      func_00118AC0((unsigned int *)(auStack_20),(unsigned char *)PS2_PTR(param_1 + 0x10),0x10);
      func_00118AC0((unsigned int *)(iVar4 + 0x80),(unsigned char *)PS2_PTR(param_1 + 0x20),0x18);
      func_00118AC0((unsigned int *)(iVar4 + 0x98),(unsigned char *)PS2_PTR(param_1 + 0x38),0x20);
      func_00118AC0((unsigned int *)(iVar4 + 0xb8),(unsigned char *)PS2_PTR(param_1 + 0x58),4);
      func_00118AC0((unsigned int *)(iVar4 + 0xbc),(unsigned char *)PS2_PTR(param_1 + 0x5c),4);
      uVar1 = *(u32 *)PS2_PTR((*(int *)(iVar4 + 0x10) + 0x80));
      bVar3 = false;
      if (((uVar1 & 1) != 0) && ((uVar1 & 0x8c40002) == 0)) {
        bVar3 = true;
      }
      if (bVar3) {
        iVar2 = (u8 *)PS2_PTR(*(int *)(iVar4 + 0x14));
        func_001660C0(iVar2,(float *)(auStack_10));
        *(u32 *)(iVar2 + 0x238) = uStack_1c;
        *(u8 *)(iVar2 + 0x27c) = *(u8 *)(iVar2 + 0x27c) & 0xfe;
        *(u32 *)(iVar2 + 0x54) = uStack_1c;
      }
      *(u32 *)(iVar4 + 0xbc) = *(u32 *)(iVar4 + 0xbc) & 0xfffffffd;
    }
    param_1 = param_1 + 0x60;
    uVar5 = uVar5 + 1;
    iVar4 = iVar4 + 0xc0;
  } while (uVar5 < 4);
  return param_1;
}

/* 0x002039F0, 0x1B0 bytes. */
void func_002039F0(u8 *param_1, int param_2)
{
    int zb_10[4];
    int zb_4[4];
    int iVar2;
    long long lVar1;

  
  lVar1 = func_00206290(param_1);
  if (lVar1 != 0) {
    func_00206480(param_1,(unsigned char *)PS2_PTR(param_2),0);
    iVar2 = PS2_ADDR(param_1);
    if (*(char *)((u8 *)PS2_PTR(iVar2) + 0x7d) == '\x02') {
      func_00201E30(param_1);
    }
    else if (*(short *)((u8 *)PS2_PTR(iVar2) + 0x78) == 0) {
      func_00191200(((void *)((u8 *)zb_10 + 0)),(void *)PS2_PTR(*(int *)((u8 *)PS2_PTR(iVar2) + 0x14) + 0x40));
      (*(u8 *)((u8 *)zb_4 + 0)) = (u8)((int)(*(float *)((u8 *)zb_10 + 0)) / 5000);
      (*(u32 *)((u8 *)zb_4 + 1)) = (u8)((int)(*(float *)((u8 *)zb_10 + 4)) / 5000);
      lVar1 = func_00190590((unsigned char *)(((void *)((u8 *)zb_4 + 0))),2);
      if (lVar1 == 0) {
        if ((*(u32 *)PS2_PTR((*(int *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar2) + 0x14) + 0x210)) + 0x18)) & 0x20) == 0) {
          if ((*(u32 *)((u8 *)PS2_PTR(iVar2) + 0xb8) & 0x2000) == 0) {
            if ((*(int *)((u8 *)PS2_PTR(iVar2) + 8) == 0) ||
               ((iVar2 = *(int *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar2) + 8) + 0x14)),
                -1 < (long long)*(char *)((u8 *)PS2_PTR(iVar2) + 0x27c) << 0x3d &&
                ((*(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar2) + 0x210) + 0x1c)) & 0x20) == 0)))) {
              if (param_2 == 0) {
                func_002037D0(param_1);
              }
              else {
                func_00237DE0(PS2_ADDR(param_1));
              }
            }
            else {
              func_00204CD0(param_1,0x80000);
              func_00204C50(param_1);
            }
          }
          else {
            func_00203930(param_1);
          }
        }
      }
      else {
        func_00207930(param_1);
      }
    }
  }
  return;
}

/* 0x002072C0, 0x2D4 bytes. */
void func_002072C0(u8 *param_1, int p1)
{
    int zb_10[4];
    int zb_c[4];
    int zb_8[4];
    int zb_4[4];
    int zb_18[4];
    u8 auStack_30[24];
    u32 auStack_60[4];
    long long lVar2;
    u32 uStack_3c;
    u32 uStack_40;
    u32 uStack_44;
    u32 uStack_48;
    u32 uStack_4c;
    u32 uStack_50;
    int uVar1;
    u32 uVar3;
    u32 uVar4;
    u32 uVar5;

  
  auStack_60[0] = (*(u32 *)(g_0040CFF0 + 0x0));
  auStack_60[1] = (*(u32 *)(g_0040CFF0 + 0x4));
  auStack_60[2] = (*(u32 *)(g_0040CFF0 + 0x8));
  auStack_60[3] = (*(u32 *)(g_0040CFF0 + 0xC));
  uStack_50 = (*(u32 *)(g_0040CFF0 + 0x10));
  uStack_4c = (*(u32 *)(g_0040CFF0 + 0x14));
  uStack_48 = (*(u32 *)(g_0040CFF0 + 0x18));
  uStack_44 = (*(u32 *)(g_0040CFF0 + 0x1C));
  uStack_40 = (*(u32 *)(g_0040CFF0 + 0x20));
  uStack_3c = (*(u32 *)(g_0040CFF0 + 0x24));
  func_00191200(((void *)((u8 *)zb_18 + 0)), (void *)PS2_PTR(p1));
  uVar5 = 0;
  (*(char *)((u8 *)zb_4 + 0)) = (char)((int)(*(float *)((u8 *)zb_18 + 0)) / 5000);
  (*(char *)((u8 *)zb_4 + 1)) = (char)((int)(*(float *)((u8 *)zb_18 + 4)) / 5000);
  (*(u8 *)((u8 *)zb_c + 0)) = (char)((int)(*(float *)((u8 *)zb_18 + 0)) / 1000);
  (*(u32 *)((u8 *)zb_c + 1)) = (char)((int)(*(float *)((u8 *)zb_18 + 4)) / 1000);
  g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
  uVar3 = (g_7000015C >> 0x10) % 5;
  do {
    uVar4 = uVar3 + 1;
    (*(char *)((u8 *)zb_8 + 0)) = (*(char *)((u8 *)zb_4 + 0)) + (char)auStack_60[uVar3 * 2];
    (*(char *)((u8 *)zb_8 + 1)) = (*(char *)((u8 *)zb_4 + 1)) + (char)auStack_60[uVar3 * 2 + 1];
    uVar3 = uVar4;
    if (4 < uVar4) {
      uVar3 = 0;
    }
    lVar2 = func_00190590((unsigned char *)(((void *)((u8 *)zb_8 + 0))),8);
    if ((lVar2 == 0) && (uVar1 = func_0018F6F0((short unsigned int *)(((void *)((u8 *)zb_4 + 0))),(short unsigned int *)(((void *)((u8 *)zb_8 + 0))),0), uVar1 < 3)) {
      uVar4 = 0;
      do {
        func_001F1640((unsigned char *)(((void *)((u8 *)zb_8 + 0))),(short int *)(((void *)((u8 *)zb_10 + 0))));
        lVar2 = func_0018C420((unsigned char *)(((void *)((u8 *)zb_c + 0))),(unsigned char *)(((void *)((u8 *)zb_10 + 0))));
        if ((2 < lVar2) && (lVar2 < 7)) break;
        uVar4 = uVar4 + 1;
      } while (uVar4 < 5);
      if (uVar4 < 5) break;
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 5);
  if (4 < uVar5) {
    func_001F1640((unsigned char *)(((void *)((u8 *)zb_4 + 0))),(short int *)(((void *)((u8 *)zb_10 + 0))));
  }
  (*(float *)((u8 *)zb_18 + 0)) = (float)(*(u8 *)((u8 *)zb_10 + 0)) * 1000.0f + 500.0f;
  (*(float *)((u8 *)zb_18 + 4)) = (float)(*(u8 *)((u8 *)zb_10 + 1)) * 1000.0f + 500.0f;
  func_001911A0((float *)(auStack_30),((void *)((u8 *)zb_18 + 0)));
  func_001660C0((void *)PS2_PTR(*(u32 *)(param_1 + 0x14)),(float *)(auStack_30));
  return;
}
/* MISSING ['0x40cff0', '0x40cff4', '0x40cff8', '0x40cffc', '0x40d000', '0x40d004', '0x40d008', '0x40d00c', '0x40d010', '0x40d014'] */

/* MISSING ['0x45d2c0'] */

/* MISSING ['0x45d1f0'] */

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* 0x0022C690, 0x2B4 bytes. */
int func_0022C690(int param_1, int param_2, unsigned long long *param_3)
{
    int zb_c00[4];
    int zb_30[4];
    int zb_20[4];
    int zb_18[4];
    short asStack_4[2];
    short asStack_c[2];
    int iStack_8;
    long long lVar3;
    unsigned long long * puVar4;
    int sVar1;
    int sVar2;
    unsigned long long uStack_28;
    unsigned long long uStack_be8;

  
  puVar4 = (unsigned long long *)PS2_PTR(param_2);
  if (*(int *)(((u8 *)puVar4 + 0xc)) == 0) {
    if (*(int *)(((u8 *)puVar4 + 0x14)) == 0) {
      *param_3 = *puVar4;
      return 1;
    }
  }
  else {
    (*(u32 *)((u8 *)zb_18 + 0)) = (u32)*(u8 *)(((u8 *)puVar4 + 10));
    (*(short *)((u8 *)zb_18 + 4)) = *(short *)PS2_PTR((*(int *)(((u8 *)puVar4 + 0xc)) + 8));
    (*(short *)((u8 *)zb_18 + 6)) = *(short *)(puVar4 + 1);
    lVar3 = func_0018F1E0((unsigned char *)PS2_PTR(param_1),((void *)((u8 *)zb_18 + 0)),(short unsigned int *)(asStack_4),(unsigned int *)(&iStack_8));
    if (lVar3 == 0) {
      if (iStack_8 == 0) {
        return 0;
      }
    }
    else if (((*(short *)((u8 *)zb_18 + 4)) == *(short *)(puVar4 + 1)) || (asStack_4[0] == *(short *)(puVar4 + 1))) {
      uStack_28 = *((unsigned long long *)PS2_PTR(*(ps2ptr *)(((u8 *)puVar4 + 0xc))));
      if (((*(u8 *)(puVar4 + 3) & 1) != 0) && (*(int *)(puVar4 + 2) == 0)) {
LAB_0022c77c:
        *(u32 *)(((u8 *)puVar4 + 0xc)) = 0;
        *(u32 *)(((u8 *)puVar4 + 0x14)) = 0;
        *param_3 = *puVar4;
        return 1;
      }
      {
        u32 q[4];   /* the route query: from, to (PS2 addresses), 1, 500.0f */

        q[0] = PS2_ADDR(&uStack_28);
        q[1] = PS2_ADDR(puVar4);
        q[2] = 1;
        q[3] = 0x43fa0000;
        lVar3 = func_0018D500(param_1,(void *)q);
      }
      if (lVar3 != 0) goto LAB_0022c77c;
    }
    (*(u32 *)((u8 *)zb_20 + 0)) = (u32)*(u8 *)(((u8 *)puVar4 + 10));
    (*(u32 *)((u8 *)zb_20 + 6)) = *(u16 *)(puVar4 + 1);
    (*(short *)((u8 *)zb_20 + 4)) = asStack_4[0];
    sVar1 = func_0018F500((unsigned char *)PS2_PTR(param_1),((void *)((u8 *)zb_20 + 0)));
    if (*(int *)(puVar4 + 2) == 0) {
      (*(u32 *)((u8 *)zb_c00 + 0)) = (u32)param_1;
      (*(u32 *)((u8 *)zb_c00 + 4)) = 0;
      uStack_be8 = *puVar4;
      lVar3 = func_0022AF70((int *)(((void *)((u8 *)zb_c00 + 0))),(u8 *)PS2_PTR(param_2));
      if ((lVar3 == 0) || (lVar3 = func_0022B3C0((unsigned char *)(((void *)((u8 *)zb_c00 + 0))),(long long unsigned int *)PS2_PTR(param_2)), lVar3 == 0)) {
        return 0;
      }
      *(u32 *)(((u8 *)puVar4 + 0xc)) = *(u32 *)(((u8 *)puVar4 + 0x14));
    }
    else {
      (*(short *)((u8 *)zb_18 + 6)) = *(short *)PS2_PTR((*(int *)(puVar4 + 2) + 8));
      if ((*(short *)((u8 *)zb_18 + 4)) != (*(short *)((u8 *)zb_18 + 6))) {
        lVar3 = func_0018F1E0((unsigned char *)PS2_PTR(param_1),((void *)((u8 *)zb_18 + 0)),(short unsigned int *)(asStack_c),(unsigned int *)(&iStack_8));
        if ((lVar3 == 0) && (iStack_8 == 0)) {
          return 0;
        }
        (*(short *)((u8 *)zb_20 + 4)) = asStack_c[0];
        sVar2 = func_0018F500((unsigned char *)PS2_PTR(param_1),((void *)((u8 *)zb_20 + 0)));
        if (sVar1 != sVar2) {
          return 0;
        }
      }
    }
  }
  if (*(int *)(((u8 *)puVar4 + 0xc)) == 0) {
    *(u32 *)(((u8 *)puVar4 + 0xc)) = *(u32 *)(((u8 *)puVar4 + 0x14));
  }
  else {
    if (*(int *)(puVar4 + 2) == 0) {
      return 1;
    }
    lVar3 = func_0022C9E0((u8 *)PS2_PTR(param_1),*(int *)(((u8 *)puVar4 + 0xc)),(u8 *)PS2_PTR((int)PS2_ADDR(puVar4) + 0xb),(int *)(((void *)((u8 *)zb_30 + 0))));
    if (lVar3 == 0) {
      return 0;
    }
    sVar1 = *(short *)PS2_PTR((*(int *)(((u8 *)puVar4 + 0xc)) + 8));
    *(u32 *)(((u8 *)puVar4 + 0xc)) = (*(u32 *)((u8 *)zb_30 + 0));
    if ((sVar1 != (*(short *)((u8 *)zb_30 + 4))) || (*(int *)(((u8 *)puVar4 + 0xc)) == *(int *)(puVar4 + 2))) {
      *(u32 *)(puVar4 + 2) = 0;
    }
  }
  *param_3 = *((unsigned long long *)PS2_PTR(*(ps2ptr *)(((u8 *)puVar4 + 0xc))));
  return 1;
}

/* 0x0022F120, 0x324 bytes. */
void func_0022F120(u8 *param_1, u8 *param_2, u8 *param_3, int param_4, int param_5)
{
    int zb_8[4];
    u8 abStack_140[208];
    int aiStack_40[4];
    int aiStack_70[12];
    int iVar1;
    int iVar4;
    u8 * pbVar3;
    int * piVar2;
    u32 uStack_14;
    u32 uStack_18;
    u32 uStack_1c;
    u32 uStack_20;
    u32 uStack_2c;
    u32 uStack_30;

  
  uStack_20 = (*(u32 *)(g_0040E940 + 0x0));
  uStack_1c = (*(u32 *)(g_0040E940 + 0x4));
  uStack_18 = (*(u32 *)(g_0040E940 + 0x8));
  uStack_14 = (*(u32 *)(g_0040E940 + 0xC));
  aiStack_40[0] = (*(u32 *)(g_0040E940 + 0x10));
  aiStack_40[1] = (*(u32 *)(g_0040E940 + 0x14));
  aiStack_40[2] = (*(u32 *)(g_0040E940 + 0x18));
  aiStack_40[3] = (*(u32 *)(g_0040E940 + 0x1C));
  uStack_30 = (*(u32 *)(g_0040E940 + 0x20));
  uStack_2c = (*(u32 *)(g_0040E940 + 0x24));
  if (*param_3 == 0) {
    *param_2 = 0;
  }
  else {
    iVar1 = *param_3 - 0x30;
    iVar4 = (int)param_4;
    if ((3 < iVar1) && (iVar1 < 6)) {
      if ((param_4 < 0) || (1 < param_4)) {
        iVar1 = 0;
      }
      else {
        iVar1 = aiStack_40[iVar1 * 2 + iVar4];
      }
    }
    *(int *)(param_1 + 0x108) = iVar1;
    iVar1 = param_3[1] - 0x30;
    if ((3 < iVar1) && (iVar1 < 5)) {
      if ((param_4 < 0) || (1 < param_4)) {
        iVar1 = 0;
      }
      else {
        iVar1 = aiStack_70[iVar1 * 3 + iVar4];
      }
    }
    *(int *)(param_1 + 0x10c) = iVar1;
    *(u32 *)(param_1 + 0x110) = 0xffffffff;
    func_00120928(abStack_140,param_3 + 2);
    piVar2 = ((void *)((u8 *)zb_8 + 0));
    (*(int *)((u8 *)zb_8 + 0)) = iVar4;
    pbVar3 = abStack_140;
    (*(u32 *)((u8 *)zb_8 + 4)) = param_5;
    if (abStack_140[0] != 0) {
      do {
        if ((((abStack_140[0] < 0x80) || (0x9f < abStack_140[0])) &&
            ((abStack_140[0] < 0xe0 || (0xef < abStack_140[0])))) &&
           ((abStack_140[0] < 0xfa || (0xfc < abStack_140[0])))) {
          if (abStack_140[0] == 0x5c) {
            *param_2 = 10;
            param_2 = param_2 + 1;
            pbVar3 = pbVar3 + 2;
          }
          else {
            if (abStack_140[0] == 0x40) {
              *pbVar3 = 0;
              iVar1 = func_0011B758(pbVar3 + 1);
              *(int *)(param_1 + 0x110) = iVar1 + -1;
              break;
            }
            if (abStack_140[0] == 0x5b) {
              *param_2 = 0x5b;
              iVar1 = (pbVar3[1] - 0x30) * 10 + (pbVar3[2] - 0x30);
              if (iVar1 == 99) {
                if (*piVar2 == 0) {
                  iVar1 = 3;
                }
                else {
                  iVar1 = 1;
                }
              }
              piVar2 = piVar2 + 1;
              pbVar3[1] = (char)(iVar1 / 10) + 0x30;
              param_2[1] = pbVar3[1];
              pbVar3[2] = (char)(iVar1 % 10) + 0x30;
              param_2[2] = pbVar3[2];
              param_2 = param_2 + 3;
              pbVar3 = pbVar3 + 3;
            }
            else {
              *param_2 = abStack_140[0];
              pbVar3 = pbVar3 + 1;
              param_2 = param_2 + 1;
            }
          }
        }
        else {
          *param_2 = abStack_140[0];
          param_2[1] = pbVar3[1];
          param_2 = param_2 + 2;
          pbVar3 = pbVar3 + 2;
        }
        abStack_140[0] = *pbVar3;
      } while (abStack_140[0] != 0);
    }
    *param_2 = 0;
  }
  return;
}
/* MISSING ['0x40e940', '0x40e944', '0x40e948', '0x40e94c', '0x40e950', '0x40e954', '0x40e958', '0x40e95c', '0x40e960', '0x40e964'] */

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* 0x00237200, 0x9C bytes. */
void func_00237200(u8 *param_1)
{
    int cVar1;
    long long lVar2;

  
  cVar1 = *(char *)(param_1 + 0x7c);
  if (cVar1 == '\x03') {
    lVar2 = func_00239830(param_1);
    if (lVar2 == 0) {
      func_002371C0(PS2_ADDR(param_1));
    }
  }
  else if (cVar1 == '\x02') {
    func_002371C0(PS2_ADDR(param_1));
  }
  else if (cVar1 == '\x01') {
    func_00237040(param_1);
  }
  else if (cVar1 == '\0') {
    func_00236FC0(PS2_ADDR(param_1));
  }
  return;
}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* 0x00278A20, 0x2D0 bytes. */
void func_00278A20(void)
{
    int zb_10[4];
    int bStack_1;
    u8 * iVar1;
    u8 * iVar2;
    int iVar5;
    int iVar6;
    unsigned long long uVar3;
    unsigned long long uVar4;

  
  iVar1 = (u8 *)PS2_PTR(*(int *)PS2_PTR(((*(u32 *)(g_0076F3A4 + 0x0)) + 8)));
  if (((*(char *)(g_0076F3A4 + 0x22)) == '\0') && (uVar3 = func_001020C0(), (uVar3 & 1) == 0)) {
    (*(u8 *)(g_0076F3A4 + 0x23)) = (u8)((int)((*(u8 *)(g_0076F3A4 + 0x23)) + 1) % *(int *)(iVar1 + 0xc));
  }
  func_00143CC0((void *)PS2_PTR((*(u32 *)(g_0076F3A4 + 0x0))),(*(u8 *)(g_0076F3A4 + 0x23)));
  func_001AE550(1.0f,g_0076F3B0,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&bStack_1),1);
  uVar4 = func_00106CD0(0x1d00,0,0,0,*(u16 *)(iVar1 + 8),*(u16 *)(iVar1 + 10));
  uVar4 = PS2_ADDR(func_00105860(uVar4,0));
  iVar5 = (((*(short *)((u8 *)zb_10 + 2)) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0x1ff;
  }
  iVar2 = (u8 *)PS2_PTR((int)uVar4);
  *(unsigned long long *)(iVar2 + 0x30) =
       (long long)((*(short *)((u8 *)zb_10 + 0)) * 0x10 + 0x7000) |
       (long long)(((iVar5 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0x400000000;
  iVar5 = (((*(short *)((u8 *)zb_10 + 6)) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0x1ff;
  }
  iVar6 = (((*(short *)((u8 *)zb_10 + 2)) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0x1ff;
  }
  *(unsigned long long *)(iVar2 + 0x40) =
       (long long)(((int)(*(short *)((u8 *)zb_10 + 4)) + (int)(*(short *)((u8 *)zb_10 + 0))) * 0x10 + 0x7000) |
       (long long)((((iVar5 >> 9) + (iVar6 >> 9)) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |
       0x400000000;
  *(unsigned long long *)(iVar2 + 0x20) = (unsigned long long)bStack_1 << 0x18 | 0x3f80000000808080;
  *(unsigned long long *)(iVar2 + 0x28) = 0x80008;
  *(long long *)(iVar2 + 0x38) =
       (long long)(int)((u32)*(u16 *)(iVar1 + 8) << 4 | 8) |
       (long long)(int)((u32)*(u16 *)(iVar1 + 10) << 4 | 8) << 0x10;
  func_001059B0((unsigned char *)PS2_PTR(uVar4));
  return;
}

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* 0x00289640, 0xD84 bytes. */
int func_00289640(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int zb_10[4];
    int bVar1;
    int iVar2;
    int iVar6;
    u8 * pbVar5;
    int * piVar7;
    int uStack_1;
    u32 uVar3;
    unsigned long long uVar4;

  
  piVar7 = (int *)PS2_PTR((param_6 * 4 + 0x7729bc));
  iVar2 = *piVar7;
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else {
    iVar6 = (int)param_5;
    if (iVar2 == 1) {
      pbVar5 = (u8 *)PS2_PTR((param_6 + 0x7729ec));
      *pbVar5 = *pbVar5 + 1;
      bVar1 = *pbVar5;
      if (bVar1 < 10) {
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 * 0x14 + 0x7726f0),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_00288660(param_1,param_2,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),param_3,param_4,param_7);
      }
      else if (bVar1 < 0xb) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, param_7);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x77272c),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
      }
      else if (bVar1 == 0xb) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, (*(u32 *)((u8 *)zb_10 + 6)));
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x77272c),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        *(u16 *)(g_0077272C + param_6) = (*(u16 *)((u8 *)zb_10 + 0));
        *(short *)(g_0077272E + param_6) = (*(short *)((u8 *)zb_10 + 2));
        *(u16 *)(g_00772730 + param_6) = (*(u16 *)((u8 *)zb_10 + 4));
        *(u16 *)(g_00772732 + param_6) = (*(u32 *)((u8 *)zb_10 + 6));
        *(u16 *)(g_00772734 + param_6) = (*(u16 *)((u8 *)zb_10 + 0));
        *(short *)(g_00772736 + param_6) = (*(short *)((u8 *)zb_10 + 2));
        *(u16 *)(g_00772738 + param_6) = (*(u16 *)((u8 *)zb_10 + 4));
        *(u16 *)(g_0077273A + param_6) = (*(u32 *)((u8 *)zb_10 + 6));
        *(u8 *)(g_0077273E + param_6) = 0;
        *(u8 *)(g_0077273F + param_6) = 0;
        *(u8 *)(g_0077273C + param_6) = uStack_1;
        *(u8 *)(g_0077273D + param_6) = uStack_1;
        *(u16 *)(g_00772734 + param_6) = (*(u16 *)((u8 *)zb_10 + 0));
        *(short *)(g_00772736 + param_6) = (*(short *)((u8 *)zb_10 + 2)) + -2;
        *(u16 *)(g_00772738 + param_6) = (*(u16 *)((u8 *)zb_10 + 4));
        *(u16 *)(g_0077273A + param_6) = 0x1c;
        *(u8 *)(g_0077273D + param_6) = uStack_1;
        *(u8 *)(g_0077273E + param_6) = 3;
      }
      else if (bVar1 < 0xe) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, param_7);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x77272c),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x5c,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
      }
      else if (bVar1 == 0xe) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, (*(u32 *)((u8 *)zb_10 + 6)));
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x77272c),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        *(u16 *)(g_0077272C + param_6) = (*(u16 *)((u8 *)zb_10 + 0));
        *(short *)(g_0077272E + param_6) = (*(short *)((u8 *)zb_10 + 2));
        *(u16 *)(g_00772730 + param_6) = (*(u16 *)((u8 *)zb_10 + 4));
        *(u16 *)(g_00772732 + param_6) = (*(u32 *)((u8 *)zb_10 + 6));
        *(u16 *)(g_00772734 + param_6) = (*(u16 *)((u8 *)zb_10 + 0));
        *(short *)(g_00772736 + param_6) = (*(short *)((u8 *)zb_10 + 2));
        *(u16 *)(g_00772738 + param_6) = (*(u16 *)((u8 *)zb_10 + 4));
        *(u16 *)(g_0077273A + param_6) = (*(u32 *)((u8 *)zb_10 + 6));
        *(u8 *)(g_0077273E + param_6) = 0;
        *(u8 *)(g_0077273F + param_6) = 0;
        *(u8 *)(g_0077273C + param_6) = uStack_1;
        *(u8 *)(g_0077273D + param_6) = uStack_1;
        *(u16 *)(g_00772734 + param_6) = (*(u16 *)((u8 *)zb_10 + 0));
        *(short *)(g_00772736 + param_6) = (*(short *)((u8 *)zb_10 + 2));
        *(u16 *)(g_00772738 + param_6) = 0x200;
        *(u16 *)(g_0077273A + param_6) = 0x1c;
        *(u8 *)(g_0077273D + param_6) = 0;
        *(u8 *)(g_0077273E + param_6) = 5;
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x5c,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
      }
      else if (bVar1 < 0x13) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, (*(u32 *)((u8 *)zb_10 + 6)));
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x77272c),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x5c,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
      }
      else if (bVar1 == 0x13) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, (*(u32 *)((u8 *)zb_10 + 6)));
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x77272c),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x5c,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
      }
      else if (bVar1 < 0x18) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, (*(u32 *)((u8 *)zb_10 + 6)));
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x66,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),0x80, param_3, 0);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x5c,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x7727a4),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x1e,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
      }
      else if (bVar1 == 0x18) {
        func_0023AD10(7,0,0x2cdc,0x2cdc,0x1000);
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4,param_7);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x66,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),0x80, param_3, 0);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x772768),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),0x5c,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        func_001AE550(1.0f,(void *)PS2_PTR(param_6 + 0x7727a4),(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x1e,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_3, 0);
        *piVar7 = 2;
        if ((param_5 == 0) && ((*(u32 *)(g_007729CC + 0x0)) == 0)) {
          func_00288AA0();
        }
      }
      uVar4 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x8000000044;
      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
      uVar3 = 1;
    }
    else {
      if (iVar2 == 2) {
        param_6 = param_6 * 0x14;
        func_00288660(param_1,param_2,*(u16 *)(g_007726F8 + param_6),
                     *(u16 *)(g_007726FA + param_6),param_3,param_4, param_7);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x66,*(u16 *)(g_00772770 + param_6),
                     *(u16 *)(g_00772772 + param_6),0,*(u16 *)(g_00772774 + param_6),
                     *(u16 *)(g_00772776 + param_6),0x80, param_3, 0);
        func_001ABE40((unsigned char *)PS2_PTR(param_2),iVar6 + 0x1e,*(u16 *)(g_007727AC + param_6),
                     *(u16 *)(g_007727AE + param_6),0,*(u16 *)(g_007727B0 + param_6),
                     *(u16 *)(g_007727B2 + param_6),0x80, param_3, 0);
      }
      uVar4 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x8000000044;
      *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar4),param_3);
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* 0x0028C4A0, 0x774 bytes. */
int func_0028C4A0(int param_1)
{
    int zb_10[4];
    u8 * iVar1;
    int uStack_1;
    u32 uVar2;
    unsigned long long uVar3;

  
  iVar1 = func_0021A630();
  uVar2 = *(u32 *)(iVar1 + 0x20);
  if ((*(u32 *)(g_007729D0 + 0x0)) == 0) {
    uVar2 = 0;
  }
  else if ((*(u32 *)(g_007729D0 + 0x0)) == 1) {
    (*(u8 *)(g_007729D0 + 0x23)) = (*(u8 *)(g_007729D0 + 0x23)) + 1;
    if ((*(u8 *)(g_007729D0 + 0x23)) < 9) {
      func_001AE550(1.0f,g_007727F4,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      uVar3 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x48;
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
    }
    else if ((*(u8 *)(g_007729D0 + 0x23)) == 9) {
      func_001AE550(1.0f,g_007727F4,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      uVar3 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x48;
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      (*(u16 *)(g_007727F4 + 0x6)) = (*(u32 *)((u8 *)zb_10 + 6));
      (*(short *)(g_007727F4 + 0x2)) = (*(short *)((u8 *)zb_10 + 2));
      (*(u16 *)(g_007727F4 + 0x0)) = (*(u16 *)((u8 *)zb_10 + 0));
      (*(u16 *)(g_007727F4 + 0x4)) = (*(u16 *)((u8 *)zb_10 + 4));
      (*(short *)(g_007727F4 + 0xA)) = (*(short *)((u8 *)zb_10 + 2)) + -2;
      (*(u8 *)(g_007727F4 + 0x10)) = uStack_1;
      (*(u16 *)(g_007727F4 + 0xE)) = 0x1c;
      (*(u8 *)(g_007727F4 + 0x13)) = 0;
      (*(u8 *)(g_007727F4 + 0x12)) = 5;
      (*(u16 *)(g_007727F4 + 0x8)) = (*(u16 *)(g_007727F4 + 0x0));
      (*(u16 *)(g_007727F4 + 0xC)) = (*(u16 *)(g_007727F4 + 0x4));
      (*(u8 *)(g_007727F4 + 0x11)) = (*(u8 *)(g_007727F4 + 0x10));
    }
    else if ((*(u8 *)(g_007729D0 + 0x23)) < 0xe) {
      func_001AE550(1.0f,g_007727F4,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      uVar3 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x48;
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
    }
    else if ((*(u8 *)(g_007729D0 + 0x23)) == 0xe) {
      func_001AE550(1.0f,g_007727F4,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      uVar3 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x48;
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      (*(u16 *)(g_007727F4 + 0x6)) = (*(u32 *)((u8 *)zb_10 + 6));
      (*(short *)(g_007727F4 + 0x2)) = (*(short *)((u8 *)zb_10 + 2));
      (*(u16 *)(g_007727F4 + 0x0)) = (*(u16 *)((u8 *)zb_10 + 0));
      (*(u16 *)(g_007727F4 + 0x4)) = (*(u16 *)((u8 *)zb_10 + 4));
      (*(short *)(g_007727F4 + 0xA)) = (*(short *)((u8 *)zb_10 + 2)) + -2;
      (*(u8 *)(g_007727F4 + 0x13)) = 0;
      (*(u16 *)(g_007727F4 + 0xE)) = 0x1c;
      (*(u8 *)(g_007727F4 + 0x10)) = uStack_1;
      (*(u8 *)(g_007727F4 + 0x11)) = 0;
      (*(u8 *)(g_007727F4 + 0x12)) = 7;
      (*(u16 *)(g_007727F4 + 0x8)) = (*(u16 *)(g_007727F4 + 0x0));
      (*(u16 *)(g_007727F4 + 0xC)) = (*(u16 *)(g_007727F4 + 0x4));
    }
    else if ((*(u8 *)(g_007729D0 + 0x23)) < 0x10) {
      func_001AE550(1.0f,g_007727F4,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      uVar3 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x48;
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      func_001AE550(1.0f,g_00772808,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x1f,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
    }
    else if ((*(u8 *)(g_007729D0 + 0x23)) < 0x15) {
      func_001AE550(1.0f,g_007727F4,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      uVar3 = PS2_ADDR(func_001050F0());
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x48;
      *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
      func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x65,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      func_001AE550(1.0f,g_0077281C,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x1f,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      func_001AE550(1.0f,g_00772808,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x1f,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
    }
    else if ((*(u8 *)(g_007729D0 + 0x23)) < 0x1a) {
      func_001AE550(1.0f,g_0077281C,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x1f,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      func_001AE550(1.0f,g_00772808,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x1f,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
    }
    else if ((*(u8 *)(g_007729D0 + 0x23)) == 0x1a) {
      func_001AE550(1.0f,g_0077281C,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x1f,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      func_001AE550(1.0f,g_00772808,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(&uStack_1),0);
      func_001ABE40((unsigned char *)PS2_PTR(uVar2),0x1f,(*(u16 *)((u8 *)zb_10 + 0)),(*(short *)((u8 *)zb_10 + 2)),0,(*(u16 *)((u8 *)zb_10 + 4)),(*(u32 *)((u8 *)zb_10 + 6)),uStack_1, param_1, 0);
      (*(u32 *)(g_007729D0 + 0x0)) = 2;
      func_0023AD10(7,0,0x2cdc,0x2cdc,0x1000);
    }
    uVar3 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x8000000044;
    *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
    uVar2 = 1;
  }
  else {
    if (1 < (*(u32 *)(g_007729D0 + 0x0))) {
      func_002868B0(uVar2,0x1f,(short unsigned int *)(g_00772810),(*(u8 *)(g_007727F4 + 0x25)),0,param_1);
    }
    uVar3 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x10)) = 0x8000000044;
    *(unsigned long long *)PS2_PTR(((int)uVar3 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar3),param_1);
    uVar2 = 0;
  }
  return uVar2;
}

/* MISSING ['0x411820', '0x411824', '0x411828', '0x41182c', '0x411830', '0x411834', '0x411838', '0x41183c', '0x411840', '0x411844', '0x411848', '0x41184c', '0x411850', '0x411854', '0x411858', '0x41185c'] */

/* 0x002944D0, 0x290 bytes. */
void func_002944D0(void)
{
    int zb_18[4];
    int zb_10[4];
    int zb_8[4];
    u8 auStack_30[4];
    u8 auStack_40[4];
    float fStack_2c;
    float fStack_3c;
    float fVar13;
    int iVar1;
    long long lVar5;
    u8 * puVar11;
    u8 * puVar12;
    u32 uVar10;
    u32 uVar2;
    u32 uVar3;
    unsigned long long uVar4;
    unsigned long long uVar6;
    unsigned long long uVar7;
    unsigned long long uVar8;
    u32 uVar9;

  
  uVar10 = 0;
  do {
    uVar4 = func_0034EC80(uVar10);
    lVar5 = func_0034EE50((unsigned char *)PS2_PTR(uVar4));
    if (lVar5 != 0) {
      func_0034ED90((unsigned char *)PS2_PTR(uVar4),(unsigned char *)(((void *)((u8 *)zb_8 + 4))));
      (*(float *)((u8 *)zb_10 + 0)) = (float)(*(u8 *)((u8 *)zb_8 + 4)) * 5000.0f + 2500.0f;
      (*(float *)((u8 *)zb_10 + 4)) = (float)(*(u8 *)((u8 *)zb_8 + 5)) * 5000.0f + 2500.0f;
      func_001911A0((float *)(auStack_30),((void *)((u8 *)zb_10 + 0)));
      fVar13 = (float)func_00293750(uVar10);
      puVar12 = (g_00411880 + 0x0);
      fStack_2c = fStack_2c + fVar13;
      func_0034EDB0((unsigned char *)PS2_PTR(uVar4));
      uVar6 = func_0034EDB0((unsigned char *)PS2_PTR(uVar4));
      if ((uVar6 < 2) && (lVar5 = func_0034EE80((unsigned char *)PS2_PTR(uVar4)), lVar5 == 0)) {
        iVar1 = func_0034EDB0((unsigned char *)PS2_PTR(uVar4));
        puVar12 = (u8 *)PS2_PTR((iVar1 * 0x10 + 0x411860));
      }
      uVar2 = func_0034EEF0((unsigned char *)PS2_PTR(uVar4));
      uVar9 = 0;
      if (uVar2 != 0) {
        do {
          uVar7 = PS2_ADDR(func_0034EF60((unsigned char *)PS2_PTR(uVar4),uVar9));
          uVar3 = func_0034ED40((unsigned char *)PS2_PTR(uVar7));
          if (uVar10 < uVar3) {
            func_0034ED90((unsigned char *)PS2_PTR(uVar7),(unsigned char *)(((void *)((u8 *)zb_8 + 0))));
            (*(float *)((u8 *)zb_18 + 0)) = (float)(*(u8 *)((u8 *)zb_8 + 0)) * 5000.0f + 2500.0f;
            (*(float *)((u8 *)zb_18 + 4)) = (float)(*(u8 *)((u8 *)zb_8 + 1)) * 5000.0f + 2500.0f;
            func_001911A0((float *)(auStack_40),((void *)((u8 *)zb_18 + 0)));
            uVar8 = func_0034ED40((unsigned char *)PS2_PTR(uVar7));
            fVar13 = (float)func_00293750(uVar8);
            puVar11 = (g_00411880 + 0x0);
            fStack_3c = fStack_3c + fVar13;
            func_0034EDB0((unsigned char *)PS2_PTR(uVar7));
            uVar6 = func_0034EDB0((unsigned char *)PS2_PTR(uVar7));
            if ((uVar6 < 2) && (lVar5 = func_0034EE80((unsigned char *)PS2_PTR(uVar7)), lVar5 == 0)) {
              iVar1 = func_0034EDB0((unsigned char *)PS2_PTR(uVar7));
              puVar11 = (u8 *)PS2_PTR((iVar1 * 0x10 + 0x411860));
            }
            func_00293F90(auStack_30,puVar12,auStack_40,puVar11);
          }
          uVar9 = uVar9 + 1;
        } while (uVar9 < uVar2);
      }
    }
    uVar10 = uVar10 + 1;
  } while (uVar10 < 0x14);
  return;
}

/* MISSING ['0x411890', '0x411894', '0x411898', '0x41189c'] */

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* 0x002ABFD0, 0x360 bytes. */
void func_002ABFD0(int param_1, u8 *param_2, int param_3)
{
    int zb_30[4];
    int zb_10[4];
    int zb_8[4];
    int aiStack_20[4];
    float fVar3;
    int iVar5;
    u8 * iVar8;
    long long lVar6;
    float * pfVar1;
    float * pfVar4;
    float * pfVar7;
    int uVar2;
    u32 uVar9;

  
  aiStack_20[0] = (*(u32 *)(g_00411EB0 + 0x0));
  aiStack_20[1] = (*(u32 *)(g_00411EB0 + 0x4));
  aiStack_20[2] = (*(u32 *)(g_00411EB0 + 0x8));
  aiStack_20[3] = (*(u32 *)(g_00411EB0 + 0xC));
  lVar6 = func_001AE550(1.0f,g_007802FC,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(((void *)((u8 *)zb_8 + 7))),0);
  (*(u32 *)(g_00780490 + 0x0)) = lVar6 != 0 ^ 1;
  func_002A9610(param_1,0x34,0x3e,0x78,0x78,(*(u32 *)((u8 *)zb_8 + 7)),0);
  if ((*(u32 *)(g_00780490 + 0x4)) == 0) {
    func_002AA020(param_1,(g_0043C120)[aiStack_20[*param_2]],
                 0xa4,0xa4,0x134,0,0x80,0);
  }
  else {
    func_002AA020(param_1,PS2_ADDR(((u8 *)PS2_PTR(((ps2ptr *)g_0043C120)[param_3]))),0xa4,0xa4,0x134
                 ,0,0x80,0);
  }
  uVar9 = 0;
  iVar8 = g_007802A0;
  do {
    if (((*(u32 *)(g_00780490 + 0x4)) == 0) && (uVar9 == *param_2)) {
      fVar3 = 1.0f;
    }
    else {
      fVar3 = 0.675f;
    }
    fVar3 = fVar3 * 128.0f;
    if (2.1474836e+09f <= fVar3) {
      fVar3 = fVar3 - 2.1474836e+09f;
    }
    uVar2 = (u8)(int)fVar3;
    lVar6 = func_001AE550(1.0f,iVar8 + 0x174,(short int *)(((void *)((u8 *)zb_10 + 0))),(unsigned char *)(((void *)((u8 *)zb_8 + 7))),0);
    (*(u32 *)(g_00780490 + 0x0)) = (u32)(lVar6 == 0 || (*(u32 *)(g_00780490 + 0x0)) != 0);
    pfVar4 = (float *)0x10;
    (*(u32 *)((u8 *)zb_8 + 3)) = g_0045CEC3;
    pfVar7 = ((void *)((u8 *)zb_30 + 0));
    (*(u8 *)((u8 *)zb_8 + 0)) = uVar2;
    (*(u8 *)((u8 *)zb_8 + 1)) = uVar2;
    (*(u8 *)((u8 *)zb_8 + 2)) = uVar2;
    pfVar1 = pfVar7;
    while (pfVar1 != (float *)0x0) {
      *(u8 *)pfVar7 = 0;
      pfVar7 = (float *)(((u8 *)pfVar7 + 1));
      pfVar4 = (float *)(((u8 *)pfVar4 + -1));
      pfVar1 = pfVar4;
    }
    (*(float *)((u8 *)zb_30 + 0)) = (float)(int)(*(short *)((u8 *)zb_10 + 0));
    (*(float *)((u8 *)zb_30 + 4)) = (float)(int)(*(short *)((u8 *)zb_10 + 2));
    iVar5 = func_0029FD20();
    if (iVar5 <= (int)uVar9) {
      (*(u32 *)((u8 *)zb_8 + 3)) = 0x50;
    }
    func_001ABCE0(1.0f,1.0f,(unsigned char *)PS2_PTR(param_1),uVar9 + 9,((void *)((u8 *)zb_30 + 0)),(const unsigned int *)(((void *)((u8 *)zb_8 + 0))),1,0);
    uVar9 = uVar9 + 1;
    iVar8 = iVar8 + 0x14;
  } while ((int)uVar9 < 4);
  if (((*(u32 *)(g_00780490 + 0x0)) == 0) && ((*(u32 *)(g_00780490 + 0x4)) == 0)) {
    uVar2 = func_002C5AE0(g_007802A0);
    func_002C65C0(0xffffffffffffffc4,((u32)*param_2 * 0xc + (u32)*param_2) * 2 + 0xbe,0x100,0x1c,0,
                 uVar2);
  }
  return;
}
/* MISSING ['0x411eb0', '0x411eb4', '0x411eb8', '0x411ebc'] */

/* MISSING ['0x411ec0', '0x411ec4', '0x411ec8', '0x411ecc', '0x45cec7'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* MISSING ['0x795790'] */

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* 0x002DCD80, 0x74 bytes. */
int func_002DCD80(int param_1, u32 *param_2)
{
    long long lVar3;
    u32 * puVar4;
    int uVar1;
    u32 uVar2;

  
  puVar4 = (u32 *)PS2_PTR(g_0045D60C);
  if (g_0045D60C != 0) {
    uVar2 = *param_2;
    uVar1 = *(u16 *)PS2_PTR(param_2[1]);
    lVar3 = PS2_ADDR(func_00207DC0(uVar1));
    if (lVar3 == 0) {
      puVar4 = (u32 *)0x0;
    }
    else {
      g_0045D60C = PS2_ADDR((u32 *)PS2_PTR(*puVar4));
      *(u16 *)(puVar4 + 1) = uVar1;
      puVar4[3] = uVar2;
      puVar4[2] = 0;
    }
  }
  return PS2_ADDR(puVar4);
}

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

/* MISSING ['0x417468', '0x41746c', '0x417470'] */

/* MISSING ['0x7ba7f8'] */

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
