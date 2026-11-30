/*
 * gen33_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
u8 * func_0029B100(int param_1);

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
int func_001829E0(int param_1);
void func_00187F20(u16 *param_1);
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
int func_001EFD50(u8 *param_1, u8 *param_2);
void func_002039F0(u8 *param_1, int param_2);
void func_00204920(void);
void func_00206080(u8 *param_1);
int func_00206290(u8 *param_1);
void func_002072C0(u8 *param_1, int p1);
int func_00207830(u8 *param_1);
int func_00208470(u32 *param_1);
int func_0020CC60(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_00218E80(void);
void func_002284E0(int param_1);
void func_00229140(void);
void func_00229340(int param_1, int param_2, int param_3);
int func_0022A480(u32 *param_1, u8 *param_2);
int func_0022AF70(int *param_1, u8 *param_2);
int func_0022C690(int param_1, int param_2, unsigned long long *param_3);
int func_0022C9E0(u8 *param_1, int param_2, u8 *param_3, int *param_4);
void func_0022CD40(int param_1, int param_2, int param_3);
void func_0022CD70(int param_1, int param_2);
int func_0022CDA0(u8 *param_1, unsigned long long *param_2, int p2);
void func_0022ECD0(int param_1);
void func_0022F120(u8 *param_1, u8 *param_2, u8 *param_3, int param_4, int param_5);
void func_0022F450(int param_1, int param_2);
void func_0022F4B0(int param_1, int param_2);
void func_0022F730(int param_1);
void func_00237200(u8 *param_1);
int func_00237800(int param_1);
int func_00237D00(u8 *param_1);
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
void func_0024A9B0(void);
void func_0024B330(int param_1, int param_2);
void func_002554B0(u8 *param_1);
void func_00256310(u8 *param_1);
void func_00258050(u8 *param_1);
void func_002580C0(u8 *param_1);
void func_00258920(u8 *param_1);
void func_00259400(u8 *param_1);
void func_00262130(void);
int func_00271E70(u8 *param_1);
void func_00278A20(void);
void func_0027A080(int param_1, u32 *param_2, int param_3, int param_4);
int func_0027FC60(u8 *param_1);
void func_002861D0(int param_1, int param_2, int param_3, int param_4, int p4);
void func_00286420(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8);
void func_002875F0(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_00287A10(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_00288660(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6);
void func_00288990(void);
void func_00288AA0(void);
int func_00289640(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int func_0028C4A0(int param_1);
int func_0028CC20(int param_1, int param_2, int param_3, int param_4);
void func_0028FB40(u8 *param_1);
void func_00290CE0(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_002937E0(int param_1, u32 *param_2);
void func_002944D0(void);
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
void func_002ABFD0(int param_1, u8 *param_2, int param_3);
void func_002AC330(int param_1, int param_2, int param_3, int *param_4, u8 *param_5, int param_6, int param_7);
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
void func_002C2B40(int param_1, int *param_2);
void func_002C98E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
int func_002CAA90(int param_1, int param_2);
void func_002CB550(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CB5B0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, u32 *param_12, int param_13);
void func_002CC130(unsigned long long *param_1, int param_2, int param_3, int p3);
void func_002CC560(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);
void func_002CD5E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_002CD940(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CDB70(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CE8B0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12);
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
int func_002DCD80(int param_1, u32 *param_2);
int func_002DCE20(float param_1, u8 *param_2);
void func_002DCF00(u8 *param_1);
int func_002DF700(int param_1, int param_2);
int func_002DF770(float param_1, u8 *param_2);
void func_002E05C0(int param_1, int param_2, int param_3);
void func_002E6070(int param_1, int param_2, int param_3, int param_4);
int func_002ECA70(void);
void func_002EF390(int param_1, int param_2, int param_3, int param_4);
void func_002EFA70(u8 *param_1, u32 *param_2);
void func_002F0490(int param_1);
void func_00320790(void);
void func_0032D3C0(int param_1);
int func_0036AA60(void);
void func_0036E740(int param_1);
void func_003764B0(void);
void func_003765C0(void);
void func_0037DDD0(int param_1, int param_2, int param_3, int param_4);
void func_00381CA0(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_00383360(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_00383A80(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
int func_0038A5D0(u8 *param_1);
void func_0038B5C0(void);
void func_0038DC80(int param_1);
void func_00392FF0(int param_1);
void func_0039D9D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14);
void func_0039EFB0(int param_1);
void func_003AEF30(int param_1);
void func_003B4180(int param_1, int param_2, int param_3, int param_4, int *param_5, u16 *param_6, u8 *param_7, int param_8);
void func_003B4F50(int param_1, int p1, int p2, int p3, int p4, int p5);
void func_003B69A0(void);
int func_003B9770(int param_1);
void func_003BC150(void);
void func_003BCDD0(void);
void func_003D4080(int param_1, int param_2, int param_3, int param_4, int param_5, int p5, int p6);
void func_003D47A0(int param_1, int param_2, int param_3, int param_4);
void func_003D54C0(void);
void func_003DA1B0(void);
void func_003DACA0(void);
void func_003DAF70(void);
void func_003DC300(void);
void func_003DDBD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
void func_003DE580(void);
void func_003DF5C0(int param_1, int param_2, int param_3, u32 *param_4, u32 *param_5);
void func_003DFD80(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int *param_7, u8 *param_8);
void func_003E3770(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003E3ED0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003EBE60(void);
void func_003ED480(void);
void func_003EDD00(void);
void func_003EEAE0(void);
void func_003EF930(int param_1, int p1, int p2, int p3, int p4, int p5);
void func_003F0CE0(int param_1, int param_2, u8 *param_3, int param_4, int param_5, int param_6, int param_7);

/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

/* 0x001CF430, 0x1538 bytes. */
void func_001CF430(float param_1, u8 *param_2, int param_3)
{
    int bVar1;
    int bVar3;
    float fVar12;
    u8 * iVar11;
    int iVar6;
    long long lVar4;
    int sVar2;
    unsigned long long uVar10;
    unsigned long long uVar5;
    unsigned long long uVar7;
    unsigned long long uVar8;
    u32 uVar9;

  
  iVar11 = param_2;
  bVar1 = *(u8 *)PS2_PTR((*(int *)(iVar11 + 0x110) + 0x1c));
  uVar9 = (u32)bVar1;
  if ((long long)*(char *)(iVar11 + 0x19c) << 0x38 < 0) {
    return;
  }
  lVar4 = func_0016C040(param_2);
  if (lVar4 == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = 0x200;
  }
  if ((long long)*(char *)(iVar11 + 0x19d) << 0x3c < 0) {
    uVar8 = 0x18b;
  }
  else {
    uVar8 = 0x18b;
    if (((*(u32 *)(g_00669DB8 + 0x0)) == 4) || ((*(u32 *)(g_00669DB8 + 0x0)) == 2)) {
      uVar8 = 0xdb;
    }
    else {
      if (((*(u32 *)(g_00669FA4 + 0x0)) - 2U < 2) && (lVar4 = func_00190610(iVar11 + 0x40,0x100), lVar4 == 0)) {
        uVar8 = 0xdd;
      }
      if (uVar8 == 0x18b) {
        switch(*(u8 *)(iVar11 + 0xd4)) {
        case 0:
        case 10:
        case 0xe:
          uVar8 = 0xdb;
          break;
        case 1:
          uVar8 = 0xdc;
          break;
        case 2:
          uVar8 = 0xdf;
          break;
        case 4:
          uVar8 = 0xde;
          break;
        case 5:
          uVar8 = 0xe3;
          break;
        case 9:
        case 0xd:
          uVar8 = 0xe0;
          break;
        case 0xb:
          uVar8 = 0xe3;
        }
      }
    }
  }
  if ((0xda < uVar8) && (uVar8 < 0xe1)) {
    uVar7 = uVar7 | 0x1000000;
  }
  if (*(int *)(iVar11 + 0x118) != 0x3c) {
    if (0x3d < bVar1) {
      uVar9 = 0;
    }
    bVar1 = *(u8 *)((u8 *)PS2_PTR(param_3) + uVar9 * 3 + 0x40c7e0);
    if (bVar1 != 0xff) {
      if ((3.0f < *(float *)(iVar11 + 0x21c)) || (*(float *)(iVar11 + 0x21c) + param_1 <= 3.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) {
        func_001CF3E0(param_2,0);
        if (param_3 != 0) {
          return;
        }
        if (uVar8 == 0x18b) {
          return;
        }
        uVar5 = PS2_ADDR(func_0016A170(param_2,6));
        g_70000D60 = 0;
        func_001C7DB0(uVar8,(float *)PS2_PTR(uVar5),uVar7);
        return;
      }
    }
    fVar12 = (float)bVar1;
    if ((fVar12 < *(float *)(iVar11 + 0x21c)) || (*(float *)(iVar11 + 0x21c) + param_1 <= fVar12)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (!bVar3) {
      return;
    }
    func_001CF3E0(param_2,1);
    if (param_3 != 0) {
      return;
    }
    if (uVar8 == 0x18b) {
      return;
    }
    uVar5 = PS2_ADDR(func_0016A170(param_2,7));
    g_70000D60 = 0;
    func_001C7DB0(uVar8,(float *)PS2_PTR(uVar5),uVar7);
    return;
  }
  if ((long long)*(char *)(iVar11 + 0x19c) << 0x38 < 0) {
    return;
  }
  if (*(char *)(iVar11 + 0xd4) == '\x05' || *(char *)(iVar11 + 0xd4) == '\v') {
    iVar6 = 4;
  }
  else {
    iVar6 = 0;
  }
  sVar2 = *((short *)PS2_PTR(*(ps2ptr *)(iVar11 + 0x210)));
  uVar10 = 0x16;
  if ((((sVar2 == 0xd) || (sVar2 == 0xc)) || (sVar2 == 0xb)) || (sVar2 == 10)) {
    fVar12 = *(float *)(iVar11 + 0x21c);
    if ((2.0f < fVar12) || (fVar12 + param_1 <= 2.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
      func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11c);
    }
    else {
      if ((21.0f < fVar12) || (fVar12 + param_1 <= 21.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) {
        func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11e);
      }
    }
    goto LAB_001d07b4;
  }
  if ((((sVar2 == 0x1c) || (sVar2 == 0x9a)) || (sVar2 == 0x99)) || ((sVar2 == 0x13 || (sVar2 == 7)))
     ) {
    fVar12 = *(float *)(iVar11 + 0x21c);
    if ((2.0f < fVar12) || (fVar12 + param_1 <= 2.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
      func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11c);
      fVar12 = *(float *)(iVar11 + 0x21c);
    }
    else {
      if ((8.0f < fVar12) || (fVar12 + param_1 <= 8.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) {
        func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11d);
      }
      else {
        if ((23.0f < fVar12) || (fVar12 + param_1 <= 23.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) {
          func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11e);
        }
        else {
          if ((25.0f < fVar12) || (fVar12 + param_1 <= 25.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) {
            func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11f);
          }
        }
      }
      fVar12 = *(float *)(iVar11 + 0x21c);
    }
    if ((10.0f < fVar12) || (fVar12 + param_1 <= 10.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
      uVar10 = 8;
    }
    else {
      if ((4.0f < fVar12) || (fVar12 + param_1 <= 4.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) {
        uVar10 = 10;
      }
      else {
        if ((1.0f < fVar12) || (fVar12 + param_1 <= 1.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) {
          uVar10 = 0xb;
        }
        else {
          if ((26.0f < fVar12) || (fVar12 + param_1 <= 26.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) {
            uVar10 = 9;
          }
        }
      }
    }
    goto LAB_001d07b4;
  }
  if (sVar2 != 6) {
    if (sVar2 != 5) {
      if (sVar2 != 4) {
        if (sVar2 != 3) goto LAB_001d07b4;
        fVar12 = *(float *)(iVar11 + 0x21c);
        if ((15.0f < fVar12) || (fVar12 + param_1 <= 15.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) {
          func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11c);
          fVar12 = *(float *)(iVar11 + 0x21c);
        }
        else {
          if ((25.0f < fVar12) || (fVar12 + param_1 <= 25.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) {
            func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11d);
          }
          else {
            if ((33.0f < fVar12) || (fVar12 + param_1 <= 33.0f)) {
              bVar3 = false;
            }
            else {
              bVar3 = true;
            }
            if (bVar3) {
              func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11e);
            }
            else {
              if ((45.0f < fVar12) || (fVar12 + param_1 <= 45.0f)) {
                bVar3 = false;
              }
              else {
                bVar3 = true;
              }
              if (bVar3) {
                func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11f);
              }
            }
          }
          fVar12 = *(float *)(iVar11 + 0x21c);
        }
        if ((10.0f < fVar12) || (fVar12 + param_1 <= 10.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (!bVar3) {
          if ((28.0f < fVar12) || (fVar12 + param_1 <= 28.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (!bVar3) {
            if ((21.0f < fVar12) || (fVar12 + param_1 <= 21.0f)) {
              bVar3 = false;
            }
            else {
              bVar3 = true;
            }
            if (bVar3) {
              uVar10 = 10;
            }
            else {
              if ((11.0f < fVar12) || (fVar12 + param_1 <= 11.0f)) {
                bVar3 = false;
              }
              else {
                bVar3 = true;
              }
              if (bVar3) {
                uVar10 = 0xb;
              }
              else {
                if ((19.0f < fVar12) || (fVar12 + param_1 <= 19.0f)) {
                  bVar3 = false;
                }
                else {
                  bVar3 = true;
                }
                if (!bVar3) {
                  if ((41.0f < fVar12) || (fVar12 + param_1 <= 41.0f)) {
                    bVar3 = false;
                  }
                  else {
                    bVar3 = true;
                  }
                  if (!bVar3) goto LAB_001d07b4;
                }
                uVar10 = 9;
              }
            }
            goto LAB_001d07b4;
          }
        }
        uVar10 = 8;
        goto LAB_001d07b4;
      }
      fVar12 = *(float *)(iVar11 + 0x21c);
      if ((15.0f < fVar12) || (fVar12 + param_1 <= 15.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) {
LAB_001cf9dc:
        func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11c);
        fVar12 = *(float *)(iVar11 + 0x21c);
      }
      else {
        if ((45.0f < fVar12) || (fVar12 + param_1 <= 45.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) goto LAB_001cf9dc;
        if ((23.0f < fVar12) || (fVar12 + param_1 <= 23.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) {
LAB_001cfa68:
          func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11d);
        }
        else {
          if ((50.0f < fVar12) || (fVar12 + param_1 <= 50.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) goto LAB_001cfa68;
          if ((25.0f < fVar12) || (fVar12 + param_1 <= 25.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) {
            func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11e);
          }
          else {
            if ((40.0f < fVar12) || (fVar12 + param_1 <= 40.0f)) {
              bVar3 = false;
            }
            else {
              bVar3 = true;
            }
            if (bVar3) {
              func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11f);
            }
          }
        }
        fVar12 = *(float *)(iVar11 + 0x21c);
      }
      if ((10.0f < fVar12) || (fVar12 + param_1 <= 10.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (!bVar3) {
        if ((43.0f < fVar12) || (fVar12 + param_1 <= 43.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (!bVar3) {
          if ((17.0f < fVar12) || (fVar12 + param_1 <= 17.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (!bVar3) {
            if ((39.0f < fVar12) || (fVar12 + param_1 <= 39.0f)) {
              bVar3 = false;
            }
            else {
              bVar3 = true;
            }
            if (!bVar3) {
              if ((20.0f < fVar12) || (fVar12 + param_1 <= 20.0f)) {
                bVar3 = false;
              }
              else {
                bVar3 = true;
              }
              if (!bVar3) {
                if ((40.0f < fVar12) || (fVar12 + param_1 <= 40.0f)) {
                  bVar3 = false;
                }
                else {
                  bVar3 = true;
                }
                if (!bVar3) {
                  if ((32.0f < fVar12) || (fVar12 + param_1 <= 32.0f)) {
                    bVar3 = false;
                  }
                  else {
                    bVar3 = true;
                  }
                  if (!bVar3) {
                    if ((56.0f < fVar12) || (fVar12 + param_1 <= 56.0f)) {
                      bVar3 = false;
                    }
                    else {
                      bVar3 = true;
                    }
                    if (!bVar3) goto LAB_001d07b4;
                  }
                  uVar10 = 9;
                  goto LAB_001d07b4;
                }
              }
              uVar10 = 0xb;
              goto LAB_001d07b4;
            }
          }
          uVar10 = 10;
          goto LAB_001d07b4;
        }
      }
      uVar10 = 8;
      goto LAB_001d07b4;
    }
    fVar12 = *(float *)(iVar11 + 0x21c);
    if ((10.0f < fVar12) || (fVar12 + param_1 <= 10.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
LAB_001cfd94:
      func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11c);
      fVar12 = *(float *)(iVar11 + 0x21c);
    }
    else {
      if ((36.0f < fVar12) || (fVar12 + param_1 <= 36.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) goto LAB_001cfd94;
      if ((19.0f < fVar12) || (fVar12 + param_1 <= 19.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) {
LAB_001cfe20:
        func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11d);
      }
      else {
        if ((49.0f < fVar12) || (fVar12 + param_1 <= 49.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) goto LAB_001cfe20;
        if ((24.0f < fVar12) || (fVar12 + param_1 <= 24.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) {
LAB_001cfeac:
          func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11e);
        }
        else {
          if ((56.0f < fVar12) || (fVar12 + param_1 <= 56.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) goto LAB_001cfeac;
          if ((31.0f < fVar12) || (fVar12 + param_1 <= 31.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) {
            func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11f);
          }
        }
      }
      fVar12 = *(float *)(iVar11 + 0x21c);
    }
    if ((14.0f < fVar12) || (fVar12 + param_1 <= 14.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (!bVar3) {
      if ((32.0f < fVar12) || (fVar12 + param_1 <= 32.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (!bVar3) {
        if ((5.0f < fVar12) || (fVar12 + param_1 <= 5.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (!bVar3) {
          if ((27.0f < fVar12) || (fVar12 + param_1 <= 27.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (!bVar3) {
            if ((7.0f < fVar12) || (fVar12 + param_1 <= 7.0f)) {
              bVar3 = false;
            }
            else {
              bVar3 = true;
            }
            if (!bVar3) {
              if ((28.0f < fVar12) || (fVar12 + param_1 <= 28.0f)) {
                bVar3 = false;
              }
              else {
                bVar3 = true;
              }
              if (!bVar3) {
                if ((19.0f < fVar12) || (fVar12 + param_1 <= 19.0f)) {
                  bVar3 = false;
                }
                else {
                  bVar3 = true;
                }
                if (!bVar3) {
                  if ((45.0f < fVar12) || (fVar12 + param_1 <= 45.0f)) {
                    bVar3 = false;
                  }
                  else {
                    bVar3 = true;
                  }
                  if (!bVar3) goto LAB_001d07b4;
                }
                uVar10 = 9;
                goto LAB_001d07b4;
              }
            }
            uVar10 = 0xb;
            goto LAB_001d07b4;
          }
        }
        uVar10 = 10;
        goto LAB_001d07b4;
      }
    }
    uVar10 = 8;
    goto LAB_001d07b4;
  }
  fVar12 = *(float *)(iVar11 + 0x21c);
  if ((8.0f < fVar12) || (fVar12 + param_1 <= 8.0f)) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if (bVar3) {
LAB_001d0188:
    func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11c);
    fVar12 = *(float *)(iVar11 + 0x21c);
  }
  else {
    if ((34.0f < fVar12) || (fVar12 + param_1 <= 34.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) goto LAB_001d0188;
    if ((14.0f < fVar12) || (fVar12 + param_1 <= 14.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
LAB_001d0214:
      func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11d);
    }
    else {
      if ((37.0f < fVar12) || (fVar12 + param_1 <= 37.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) goto LAB_001d0214;
      if ((21.0f < fVar12) || (fVar12 + param_1 <= 21.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (bVar3) {
LAB_001d02a0:
        func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11e);
      }
      else {
        if ((49.0f < fVar12) || (fVar12 + param_1 <= 49.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) goto LAB_001d02a0;
        if ((26.0f < fVar12) || (fVar12 + param_1 <= 26.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (bVar3) {
          func_002A6D20(*(u8 *)(iVar11 + 0x14e),iVar6 + 0x11f);
        }
      }
    }
    fVar12 = *(float *)(iVar11 + 0x21c);
  }
  if ((10.0f < fVar12) || (fVar12 + param_1 <= 10.0f)) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if (!bVar3) {
    if ((32.0f < fVar12) || (fVar12 + param_1 <= 32.0f)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (!bVar3) {
      if ((4.0f < fVar12) || (fVar12 + param_1 <= 4.0f)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (!bVar3) {
        if ((27.0f < fVar12) || (fVar12 + param_1 <= 27.0f)) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
        if (!bVar3) {
          if ((21.0f < fVar12) || (fVar12 + param_1 <= 21.0f)) {
            bVar3 = false;
          }
          else {
            bVar3 = true;
          }
          if (bVar3) {
            uVar10 = 0xb;
          }
          else {
            if ((16.0f < fVar12) || (fVar12 + param_1 <= 16.0f)) {
              bVar3 = false;
            }
            else {
              bVar3 = true;
            }
            if (!bVar3) {
              if ((45.0f < fVar12) || (fVar12 + param_1 <= 45.0f)) {
                bVar3 = false;
              }
              else {
                bVar3 = true;
              }
              if (!bVar3) goto LAB_001d07b4;
            }
            uVar10 = 9;
          }
          goto LAB_001d07b4;
        }
      }
      uVar10 = 10;
      goto LAB_001d07b4;
    }
  }
  uVar10 = 8;
LAB_001d07b4:
  if ((uVar10 < 0x16) && (uVar8 != 0x18b)) {
    uVar5 = PS2_ADDR(func_0016A170(param_2,uVar10));
    g_70000D60 = 0;
    func_001C7DB0(uVar8,(float *)PS2_PTR(uVar5),uVar7);
  }
  return;
}

/* MISSING ['0x40cff0', '0x40cff4', '0x40cff8', '0x40cffc', '0x40d000', '0x40d004', '0x40d008', '0x40d00c', '0x40d010', '0x40d014'] */

/* 0x00208270, 0x168 bytes. */
u8 * func_00208270(u8 *param_1, u8 *param_2)
{
    int bVar1;
    int bVar2;
    int iVar4;
    int iVar6;
    u32 * puVar5;
    u32 uVar3;

  
  if (2 < *(u8 *)(param_2 + 9)) {
    bVar1 = *(u8 *)PS2_PTR(((u32)*(u8 *)(param_2 + 0x1c) * 0x630 + 0x574f2d));
    puVar5 = (u32 *)param_1;
    *puVar5 = 0x10000001;
    puVar5[1] = 0;
    puVar5[2] = 0x11000000;
    puVar5[3] = 0x6c010008;
    puVar5[4] = 0xff0;
    puVar5[5] = 0x8ff0;
    puVar5[6] = 0;
    puVar5[7] = (float)bVar1 / 128.0f;
    bVar1 = *(u8 *)(param_2 + 0xb);
    bVar2 = *(u8 *)(param_2 + 9);
    uVar3 = *(u32 *)(param_2 + 0x14);
    puVar5[8] = 0x30000004;
    puVar5[9] = uVar3;
    iVar4 = (u32)bVar2 * 3;
    puVar5[10] = 0x13000000;
    puVar5[0xb] = 0x51000004;
    iVar6 = PS2_ADDR(param_2 + ((u32)bVar1 * 0x30 - (u32)bVar1) * 0x40);
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x50) = (unsigned long long)*(u8 *)(param_2 + 9) | 0x302e400000008000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x58) = 0x412;
    *(u32 *)((u8 *)PS2_PTR(iVar6) + 0x4c) = (iVar4 + 1) * 0x10000 | 0x6c00000c;
    puVar5[0xc] = iVar4 + 2U | 0x30000000;
    puVar5[0xd] = iVar6 + 0x40;
    puVar5[0xe] = 0;
    puVar5[0xf] = 0;
    param_1 = (u8 *)(func_00208530(puVar5 + 0x10));
  }
  return param_1;
}

/* MISSING ['0x45d2c0'] */

/* 0x0020EEC0, 0xE8 bytes. Writes the 0x80-byte packet head at `p` (VIF / GIF set-up); returns
 * the end. */
u8 *func_0020EEC0(u8 *p)
{
  u32 *param_1 = (u32 *)p;

  *param_1 = 0x10000002;
  param_1[1] = 0;
  param_1[2] = 0x13000000;
  param_1[3] = 0x50000002;
  *(unsigned long long *)(param_1 + 4) = 0x1000000000008001;
  *(unsigned long long *)(param_1 + 6) = 0xe;
  *(unsigned long long *)(param_1 + 8) = 0x32001;
  *(unsigned long long *)(param_1 + 10) = 0x47;
  param_1[0xc] = 0x10000004;
  param_1[0xd] = 0;
  param_1[0xe] = 0x13000000;
  param_1[0xf] = 0x50000004;
  *(unsigned long long *)(param_1 + 0x10) = 0x3007400000008001;
  *(unsigned long long *)(param_1 + 0x12) = 0x441;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0x80;
  param_1[0x18] = 0x7000;
  param_1[0x19] = 0x7900;
  param_1[0x1a] = 0xffff0;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0x9000;
  param_1[0x1d] = 0x8700;
  param_1[0x1e] = 0xffff0;
  param_1[0x1f] = 0;
  return (u8 *)(param_1 + 0x20);
}

/* 0x00228320, 0x80 bytes. */
int func_00228320(u32 *param_1)
{
  *param_1 = 0x10000003;
  param_1[1] = 0;
  param_1[2] = 0x11000000;
  param_1[3] = 0x50000003;
  *(unsigned long long *)(param_1 + 4) = 0x1000000000008002;
  *(unsigned long long *)(param_1 + 6) = 0xe;
  *(unsigned long long *)(param_1 + 8) = 0x40099;
  *(unsigned long long *)(param_1 + 10) = 0x4c;
  *(unsigned long long *)(param_1 + 0xc) = 0x7c0000007800;
  *(unsigned long long *)(param_1 + 0xe) = 0x18;
  return PS2_ADDR(param_1 + 0x10);
}

/* 0x002283A0, 0xB4 bytes. */
int func_002283A0(u32 *param_1)
{
  *param_1 = 0x10000003;
  param_1[1] = 0;
  param_1[2] = 0x11000000;
  param_1[3] = 0x50000003;
  *(unsigned long long *)(param_1 + 4) = 0x1000000000008002;
  *(unsigned long long *)(param_1 + 6) = 0xe;
  *(unsigned long long *)(param_1 + 8) = 0x80040;
  *(unsigned long long *)(param_1 + 10) = 0x4c;
  if ((*(u32 *)(g_0045D1F0 + 0x0)) == 0) {
    *(unsigned long long *)(param_1 + 0xc) = 0x790000007000;
    *(unsigned long long *)(param_1 + 0xe) = 0x18;
  }
  else {
    *(unsigned long long *)(param_1 + 0xc) = 0x790800007000;
    *(unsigned long long *)(param_1 + 0xe) = 0x18;
  }
  return PS2_ADDR(param_1 + 0x10);
}
/* MISSING ['0x45d1f0'] */

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* 0x00228A00, 0x134 bytes. */
int func_00228A00(u32 *param_1, int param_2)
{
    int iVar1;
    u32 * puVar2;
    u32 uVar3;
    u32 uVar4;

  
  uVar4 = 0;
  uVar3 = 0;
  do {
    *param_1 = 0x10000002;
    param_1[1] = 0;
    param_1[2] = 0x11000000;
    param_1[3] = 0x50000002;
    *(unsigned long long *)(param_1 + 4) = 0x1000000000008001;
    *(unsigned long long *)(param_1 + 6) = 0xe;
    iVar1 = func_00100FC0();
    puVar2 = param_1 + 0x10;
    *(unsigned long long *)(param_1 + 8) =
         (unsigned long long)uVar3 | (unsigned long long)((uVar4 + 1) * 0x40 - 1) << 0x10 | (long long)(iVar1 + -1) << 0x30;
    *(unsigned long long *)(param_1 + 10) = 0x40;
    iVar1 = g_70000150;
    uVar4 = uVar4 + 1;
    uVar3 = uVar3 + 0x40;
    param_1[0xc] = 0x30000009;
    param_1[0xd] = param_2 + iVar1 * 0x90 + 0x40;
    param_1[0xe] = 0x11000000;
    param_1[0xf] = 0x50000009;
    param_1 = puVar2;
  } while (uVar4 < 8);
  return PS2_ADDR(puVar2);
}

/* 0x00228B40, 0x328 bytes. */
int func_00228B40(u32 *param_1)
{
    float fVar7;
    int iVar1;
    int iVar2;
    int iVar4;
    u32 * puVar3;
    u32 uVar5;
    u32 uVar6;

  
  g_0045D4A8 = g_0045D4A8 + 0.017453292f;
  if (3.1415927f < g_0045D4A8) {
    g_0045D4A8 = g_0045D4A8 - 6.2831855f;
  }
  else if (g_0045D4A8 <= -3.1415927f) {
    g_0045D4A8 = g_0045D4A8 + 6.2831855f;
  }
  if (g_0045CDBC == 1) {
    iVar4 = g_70000150 * 0x60 + 0x749c80;
  }
  else {
    iVar4 = g_70000150 * 0x60 + 0x749bc0;
  }
  fVar7 = 48.0f - g_0045D4A4;
  if (fVar7 < -1.0f) {
    fVar7 = -1.0f;
  }
  else if (1.0f < fVar7) {
    fVar7 = 1.0f;
  }
  g_0045D4A4 = g_0045D4A4 + fVar7;
  if (48.0f <= g_0045D4A4) {
    g_0045D4A4 = 48.0f;
  }
  if (g_0045D4A4 < 0.0f) {
    g_0045D4A4 = 0.0f;
  }
  uVar6 = 0;
  uVar5 = 0;
  *(int *)((u8 *)PS2_PTR(iVar4) + 0x1c) = (int)g_0045D4A4;
  *(int *)((u8 *)PS2_PTR(iVar4) + 0x30) = (int)(g_0045D4A4 * -0.05f) * 0x10 + 0x7000;
  *(int *)((u8 *)PS2_PTR(iVar4) + 0x34) = (int)(g_0045D4A4 * -0.05f) * 0x10 + 0x7900;
  *(int *)((u8 *)PS2_PTR(iVar4) + 0x50) = (int)(g_0045D4A4 * 0.05f) * 0x10 + 0x9000;
  *(int *)((u8 *)PS2_PTR(iVar4) + 0x54) = (int)(g_0045D4A4 * 0.05f) * 0x10 + 0x8700;
  do {
    *param_1 = 0x10000002;
    param_1[1] = 0;
    param_1[2] = 0x11000000;
    param_1[3] = 0x50000002;
    *(unsigned long long *)(param_1 + 4) = 0x1000000000008001;
    iVar1 = uVar6 + 1;
    *(unsigned long long *)(param_1 + 6) = 0xe;
    iVar2 = func_00100FC0();
    uVar6 = uVar6 + 1;
    puVar3 = param_1 + 0x10;
    *(unsigned long long *)(param_1 + 8) =
         (unsigned long long)uVar5 | (unsigned long long)(iVar1 * 0x40 - 1) << 0x10 | (long long)(iVar2 + -1) << 0x30;
    *(unsigned long long *)(param_1 + 10) = 0x40;
    param_1[0xc] = 0x30000006;
    param_1[0xd] = iVar4;
    param_1[0xe] = 0x11000000;
    param_1[0xf] = 0x50000006;
    uVar5 = uVar5 + 0x40;
    param_1 = puVar3;
  } while (uVar6 < 8);
  return PS2_ADDR(puVar3);
}

/* 0x00229800, 0x238 bytes. */
int func_00229800(u32 *param_1)
{
    int iVar1;
    int iVar2;
    u32 * puVar3;
    u32 uVar4;
    u32 uVar5;

  
  uVar5 = 0;
  uVar4 = 0;
  do {
    puVar3 = param_1;
    *puVar3 = 0x10000002;
    puVar3[1] = 0;
    puVar3[2] = 0x11000000;
    puVar3[3] = 0x50000002;
    *(unsigned long long *)(puVar3 + 4) = 0x1000000000008001;
    *(unsigned long long *)(puVar3 + 6) = 0xe;
    iVar1 = func_00100FC0();
    *(unsigned long long *)(puVar3 + 8) =
         (unsigned long long)uVar4 | (unsigned long long)((uVar5 + 1) * 0x40 - 1) << 0x10 | (long long)(iVar1 + -1) << 0x30;
    *(unsigned long long *)(puVar3 + 10) = 0x40;
    puVar3[0xc] = 0x10000003;
    puVar3[0xd] = 0;
    puVar3[0xe] = 0x11000000;
    puVar3[0xf] = 0x50000003;
    *(unsigned long long *)(puVar3 + 0x10) = 0x1000000000008002;
    *(unsigned long long *)(puVar3 + 0x12) = 0xe;
    *(unsigned long long *)(puVar3 + 0x14) = 0x31001;
    *(unsigned long long *)(puVar3 + 0x16) = 0x47;
    uVar5 = uVar5 + 1;
    *(unsigned long long *)(puVar3 + 0x18) = 0x8000000040;
    *(unsigned long long *)(puVar3 + 0x1a) = 0x42;
    puVar3[0x1c] = 0x10000004;
    puVar3[0x1d] = 0;
    puVar3[0x1e] = 0x11000000;
    puVar3[0x1f] = 0x50000004;
    *(unsigned long long *)(puVar3 + 0x20) = 0x3027400000008001;
    uVar4 = uVar4 + 0x40;
    *(unsigned long long *)(puVar3 + 0x22) = 0x441;
    puVar3[0x24] = 0;
    puVar3[0x25] = 0;
    puVar3[0x26] = 0;
    puVar3[0x27] = 0;
    puVar3[0x28] = 0x7000;
    puVar3[0x29] = 0x7900;
    puVar3[0x2a] = 0;
    puVar3[0x2b] = 0;
    puVar3[0x2c] = 0x8ff0;
    puVar3[0x2d] = 0x86f8;
    puVar3[0x2e] = 0;
    puVar3[0x2f] = 0;
    param_1 = puVar3 + 0x30;
  } while (uVar5 < 8);
  puVar3[0x30] = 0x10000002;
  puVar3[0x31] = 0;
  puVar3[0x32] = 0x11000000;
  puVar3[0x33] = 0x50000002;
  *(unsigned long long *)(puVar3 + 0x34) = 0x1000000000008001;
  *(unsigned long long *)(puVar3 + 0x36) = 0xe;
  iVar1 = func_00100FB0();
  iVar2 = func_00100FC0();
  *(long long *)(puVar3 + 0x38) = (long long)(iVar1 + -1) << 0x10 | (long long)(iVar2 + -1) << 0x30;
  *(unsigned long long *)(puVar3 + 0x3a) = 0x40;
  return PS2_ADDR(puVar3 + 0x3c);
}

/* MISSING ['0x40e940', '0x40e944', '0x40e948', '0x40e94c', '0x40e950', '0x40e954', '0x40e958', '0x40e95c', '0x40e960', '0x40e964'] */

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* 0x00246B40, 0x30 bytes. */
void func_00246B40(u8 *param_1)
{
  func_001FF450(1.0f - *(float *)PS2_PTR((*(int *)(param_1 + 0x10) + 4)),(unsigned char *)PS2_PTR(*(u32 *)(param_1 + 0x14)));
  return;
}

/* 0x00248D10, 0x1A0 bytes. */
void func_00248D10(int param_1, u8 *param_2, int param_3, int param_4)
{
    int bVar1;
    int iVar2;
    int iVar7;
    int iVar8;
    long long lVar4;
    int * piVar5;
    u8 * puVar6;
    unsigned long long uVar3;

  
  iVar7 = (int)param_3;
  iVar8 = PS2_ADDR(param_2);
  puVar6 = (u8 *)PS2_PTR((iVar8 + iVar7 + 0x48));
  bVar1 = *(u8 *)PS2_PTR((iVar8 + iVar7 + 0x48));
  iVar2 = iVar8 * 4 + iVar7;
  piVar5 = (int *)PS2_PTR((iVar2 + 0xc));
  if (*(int *)((u8 *)PS2_PTR(iVar2) + 0xc) < 2) {
    iVar2 = (int)param_4 + iVar8 * 0x390;
    if (param_1 == 0) {
      uVar3 = 0x6f000001ff0000;
    }
    else if (param_1 == 1) {
      uVar3 = 0xdf007001ff0000;
    }
    else {
      uVar3 = 0xdf000001ff0000;
    }
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x162a0) = uVar3;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x162a8) = 0x41;
    func_002481C0(param_2,param_3,param_4);
  }
  lVar4 = func_002486A0(param_1,param_2,(u32)bVar1 * 0x630 + 0x574de0,param_3,param_4);
  if (lVar4 == 0) {
    *puVar6 = 0xff;
    *(u8 *)PS2_PTR((iVar8 + iVar7 + 0x34)) = 0x1d;
    *(u8 *)PS2_PTR((iVar8 + iVar7 + 0x3e)) = 6;
  }
  else {
    iVar2 = *piVar5 + 1;
    *piVar5 = iVar2;
    if (99 < iVar2) {
      *puVar6 = 0xff;
      *(u8 *)PS2_PTR((iVar8 + iVar7 + 0x34)) = 0x1d;
      *(u8 *)PS2_PTR((iVar8 + iVar7 + 0x3e)) = 6;
    }
  }
  return;
}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* MISSING ['0x411820', '0x411824', '0x411828', '0x41182c', '0x411830', '0x411834', '0x411838', '0x41183c', '0x411840', '0x411844', '0x411848', '0x41184c', '0x411850', '0x411854', '0x411858', '0x41185c'] */

/* MISSING ['0x411890', '0x411894', '0x411898', '0x41189c'] */

/* 0x00297890, 0x370 bytes. */
void func_00297890(u8 *param_1, int param_2, int param_3, int param_4)
{
    u8 auStack_80[128];
    int iVar10;
    u8 * iVar5;
    int iVar6;
    int iVar8;
    int iVar9;
    u16 * puVar4;
    int uVar1;
    int uVar2;
    int uVar3;
    unsigned long long uVar7;

  
  puVar4 = ((u16 *)PS2_PTR(*(ps2ptr *)(param_1 + 8)));
  iVar8 = *(int *)(param_1 + 0x10) * 0x68;
  func_002C7310(param_2,param_3,0,0xde,0x62,0x80,param_4);
  uVar1 = *(u8 *)(puVar4 + 3);
  iVar10 = (int)param_2;
  iVar9 = (int)param_3;
  uVar7 = PS2_ADDR(func_001A93A0(iVar10 + -0x10,iVar9 + -0x1e,0,0x40,0x48,0x80,0,1));
  func_001A9B30((unsigned char *)PS2_PTR(uVar7),uVar1,1);
  func_001AA2C0((unsigned char *)PS2_PTR(uVar7),0);
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;
  uVar7 = PS2_ADDR(func_0019B170((char *)(auStack_80),*puVar4,puVar4[1]));
  func_00146B40((const unsigned char *)PS2_PTR(uVar7),iVar10 + 0x34,iVar9 + 0x12,0x98,0x14,param_4,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  func_003B55A0(iVar10 + 0x10,iVar9 + 0x2a,0,param_4);
  iVar6 = iVar8 / 0x68;
  iVar5 = func_00338410(iVar6);
  uVar2 = *(u16 *)(iVar5 + 0x1c);
  iVar5 = func_00338410(iVar6);
  func_001204B0(auStack_80,PS2_PTR(0x440be8),*(u16 *)(iVar5 + 0x1a),uVar2);
  func_002C4F40(12.0f,(char *)(auStack_80),iVar10 + 0x48,iVar9 + 0x2b,param_4,0,6);
  iVar5 = func_00338410(iVar6);
  uVar3 = *(u16 *)(iVar5 + 0x1c);
  iVar6 = PS2_ADDR(func_00338410(iVar6));
  func_001A85D0((float)*(u16 *)((u8 *)PS2_PTR(iVar6) + 0x1a) / (float)uVar3,0,1.0f,iVar10 + 0x48,
               iVar9 + 0x38,0,2,0,0x5c,param_4);
  func_002D67E0(0xf,iVar10 + 0x10,iVar9 + 0x46,0,param_4,0x80);
  if (((*(u32 *)(g_00669F60 + 0x0)) & 0xc) == 0) {
    iVar6 = *(int *)(g_006A1DA4 + iVar8);
  }
  else if (*(char *)PS2_PTR((*(int *)(g_006A1D58 + iVar8) + 0x79)) == '\0') {
    iVar6 = 0x15e;
  }
  else {
    iVar6 = 0x28a;
  }
  func_001A85D0((float)iVar6 / 1000.0f,0,1.0f,iVar10 + 0x48,iVar9 + 0x4a,0,6,0,0x5c,param_4);
  return;
}

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* MISSING ['0x411eb0', '0x411eb4', '0x411eb8', '0x411ebc'] */

/* MISSING ['0x411ec0', '0x411ec4', '0x411ec8', '0x411ecc', '0x45cec7'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* MISSING ['0x795790'] */

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* 0x002E5810, 0x1A8 bytes. */
void func_002E5810(void)
{
    u32 * puVar1;
    unsigned long long * puVar2;
    unsigned long long uVar3;

  
  *(ps2ptr *)PS2_PTR(g_70000158) = 0x10000005;
  *(u32 *)PS2_PTR(((int)g_70000158 + 4)) = 0;
  puVar1 = (u32 *)PS2_PTR(((int)g_70000158 + 8));
  g_70000158 = PS2_ADDR((unsigned long long *)PS2_PTR(((int)g_70000158 + 0xc)));
  *puVar1 = 0x13000000;
  puVar2 = (unsigned long long *)PS2_PTR(((int)g_70000158 + 4));
  *(u32 *)PS2_PTR(g_70000158) = 0x50000005;
  g_70000158 = PS2_ADDR(puVar2);
  puVar2 = (long long unsigned int *)PS2_PTR(g_70000158);
  (*(int *)PS2_PTR(g_70000158)) = 0x1000000000008004;
  puVar2[1] = 0xe;
  puVar2[2] = (*(unsigned long long *)(g_0040C3F0 + 0x0));
  puVar2[3] = 6;
  puVar2[4] = 0x48;
  puVar2[5] = 0x42;
  uVar3 = func_00100FE0();
  puVar2[6] = uVar3 & 0xffffffff | 0x13a000000;
  puVar2[7] = 0x4e;
  puVar2[8] = 0x7000d;
  puVar2[9] = 0x47;
  g_70000158 = PS2_ADDR(puVar2 + 10);
  func_002E4C40();
  *(ps2ptr *)PS2_PTR(g_70000158) = 0x10000004;
  *(u32 *)PS2_PTR(((int)g_70000158 + 4)) = 0;
  puVar2 = (long long unsigned int *)PS2_PTR(g_70000158 + 1);
  g_70000158 = PS2_ADDR((unsigned long long *)PS2_PTR(((int)g_70000158 + 0xc)));
  *(u32 *)puVar2 = 0x13000000;
  puVar2 = (unsigned long long *)PS2_PTR(((int)g_70000158 + 4));
  *(u32 *)PS2_PTR(g_70000158) = 0x50000004;
  g_70000158 = PS2_ADDR(puVar2);
  puVar2 = (long long unsigned int *)PS2_PTR(g_70000158);
  (*(int *)PS2_PTR(g_70000158)) = 0x1000000000008003;
  puVar2[1] = 0xe;
  uVar3 = func_00100FE0();
  puVar2[2] = uVar3 & 0xffffffff | 0x3a000000;
  puVar2[3] = 0x4e;
  puVar2[4] = 0x44;
  puVar2[5] = 0x42;
  puVar2[6] = 0x5000b;
  puVar2[7] = 0x47;
  g_70000158 = PS2_ADDR(puVar2 + 8);
  return;
}

/* 0x002E59C0, 0x7C bytes. */
int func_002E59C0(u32 *param_1)
{
  *param_1 = 0x10000003;
  param_1[1] = 0;
  param_1[2] = 0x13000000;
  param_1[3] = 0x50000003;
  *(unsigned long long *)(param_1 + 4) = 0x1000000000008002;
  *(unsigned long long *)(param_1 + 6) = 0xe;
  *(unsigned long long *)(param_1 + 8) = 0x20099;
  *(unsigned long long *)(param_1 + 10) = 0x4c;
  *(unsigned long long *)(param_1 + 0xc) = 0x7c0000007c00;
  *(unsigned long long *)(param_1 + 0xe) = 0x18;
  return PS2_ADDR(param_1 + 0x10);
}

/* 0x002E5A40, 0xB4 bytes. */
int func_002E5A40(u32 *param_1)
{
  *param_1 = 0x10000003;
  param_1[1] = 0;
  param_1[2] = 0x13000000;
  param_1[3] = 0x50000003;
  *(unsigned long long *)(param_1 + 4) = 0x1000000000008002;
  *(unsigned long long *)(param_1 + 6) = 0xe;
  *(unsigned long long *)(param_1 + 8) = 0x80040;
  *(unsigned long long *)(param_1 + 10) = 0x4c;
  if ((*(int *)g_0045D1F0) == 0) {
    *(unsigned long long *)(param_1 + 0xc) = 0x790000007000;
    *(unsigned long long *)(param_1 + 0xe) = 0x18;
  }
  else {
    *(unsigned long long *)(param_1 + 0xc) = 0x790800007000;
    *(unsigned long long *)(param_1 + 0xe) = 0x18;
  }
  return PS2_ADDR(param_1 + 0x10);
}

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

/* 0x00369FE0, 0x574 bytes. */
void func_00369FE0(void)
{
    int iVar6;
    int iVar7;
    long long lVar2;
    int * piVar5;
    u32 uVar1;
    unsigned long long uVar3;
    unsigned long long uVar4;

  
  lVar2 = func_00369C30();
  if (lVar2 == 0) {
    uVar3 = PS2_ADDR(func_0030D7D0());
    func_001ABEA0((unsigned char *)PS2_PTR(uVar3),8,(*(u32 *)(g_004483A0 + 0x0)) + 8,(*(u32 *)(g_004483A0 + 0x4)) + 0x67,0,0x78,0x18,0, 0, 0x78, 0x18, 0x80, 1, 0);
    uVar3 = PS2_ADDR(func_0030D7D0());
    func_001ABEA0((unsigned char *)PS2_PTR(uVar3),8,(*(u32 *)(g_004483A0 + 0x8)) + 8,(*(u32 *)(g_004483A0 + 0xC)) + 0x67,0,0x78,0x18,0, 0x18, 0x78, 0x18, 0x80, 1, 0);
  }
  else {
    lVar2 = func_00369C50();
    if (lVar2 == 0) {
      uVar3 = PS2_ADDR(func_0030D7D0());
      func_001ABEA0((unsigned char *)PS2_PTR(uVar3),8,(*(u32 *)(g_004483A0 + 0x0)) + 8,(*(u32 *)(g_004483A0 + 0x4)) + 0x67,0,0x78,0x18,0, 0, 0x78, 0x18, 0x80, 1, 0);
    }
    else {
      uVar3 = PS2_ADDR(func_0030D7D0());
      func_001ABEA0((unsigned char *)PS2_PTR(uVar3),8,(*(u32 *)(g_004483A0 + 0x0)) + 8,(*(u32 *)(g_004483A0 + 0x4)) + 0x67,0,0x78,0x18,0, 0x18, 0x78, 0x18, 0x80, 1, 0);
    }
  }
  lVar2 = func_00369C30();
  uVar1 = (*(u32 *)(g_007B95E8 + 0x14));
  if (lVar2 == 0) {
    iVar7 = 0;
    iVar6 = PS2_ADDR(g_007B95E0);
    piVar5 = (int *)((g_004483A0 + 0x20));
    do {
      uVar1 = *(u32 *)PS2_PTR((iVar6 + 0x1c));
      if ((iVar7 < 3) || (iVar7 == 6)) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
      uVar4 = PS2_ADDR(func_0030D7D0());
      func_00383360(uVar4,*piVar5 + 8,piVar5[1] + 0x67,0,1,uVar3,uVar1,(*(u32 *)(g_007B95E8 + 0x0)) == iVar7);
      iVar7 = iVar7 + 1;
      iVar6 = iVar6 + 4;
      piVar5 = piVar5 + 2;
    } while (iVar7 < 8);
  }
  else {
    uVar3 = PS2_ADDR(func_0030D7D0());
    func_00383360(uVar3,(*(u32 *)(g_004483A0 + 0x20)) + 8,(*(u32 *)(g_004483A0 + 0x24)) + 0x67,0,1,0,uVar1,(*(u32 *)(g_007B95E8 + 0x0)) == 0);
  }
  if ((*(u32 *)(g_007B95E8 + 0x0)) == 8) {
    func_002C6040((*(u32 *)(g_004483A0 + 0x60)) + -0x3c,(*(u32 *)(g_004483A0 + 0x64)) + 99,0x100,0x20,1,0x80);
  }
  func_00369D30(0,(*(u32 *)(g_004483A0 + 0x20)) + 0xb4,(*(u32 *)(g_004483A0 + 0x24)) + 100,1);
  if ((*(u32 *)(g_007B95E8 + 0xC)) != 0) {
    func_00369D30(1,(*(u32 *)(g_004483A0 + 0x28)) + 0xb4,(*(u32 *)(g_004483A0 + 0x2C)) + 100,1);
  }
  func_003AEF30((*(u32 *)(g_007B95E8 + 0x8)));
  lVar2 = func_00369D00();
  if ((lVar2 != 0) && ((*(u32 *)(g_007B95E8 + 0xC)) == 0)) {
    iVar6 = (*(u32 *)(g_007B95E8 + 0x10)) % 0x32;
    if (0x19 < iVar6) {
      iVar6 = 0x32 - iVar6;
    }
    uVar3 = PS2_ADDR(func_0030D7D0());
    func_001ABE40((unsigned char *)PS2_PTR(uVar3),0x12d,0xc0,0x78,0,0x80,0x18,(iVar6 << 7) / 0x19, 1, 0);
  }
  lVar2 = func_00369C90();
  func_003B4740((*(u32 *)(g_004483A0 + 0x60)) + 8,(*(u32 *)(g_004483A0 + 0x64)) + 0x67,0,1,(*(u32 *)(g_007B95E8 + 0x0)) == 8,lVar2 == 0);
  lVar2 = func_00369C50();
  if (lVar2 == 0) {
    if (((*(u32 *)(g_007B95E8 + 0x0)) == 8) || (0x19e < *(u32 *)PS2_PTR(((*(u32 *)(g_007B95E8 + 0x0)) * 4 + 0x7b95fc)))) {
      func_001A7DC0((const char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C5A8))),0x80,2);
    }
    else {
      func_001A7DC0((const char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C6DC))),0x80,2);
    }
  }
  else if (((*(u32 *)(g_007B95E8 + 0x0)) == 8) || (0x19e < *(u32 *)PS2_PTR(((*(u32 *)(g_007B95E8 + 0x0)) * 4 + 0x7b95fc)))) {
    func_001A7DC0((const char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C5F0))),0x80,2);
  }
  else {
    func_001A7DC0((const char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C840))),0x80,2);
  }
  (*(u32 *)(g_007B95E8 + 0x10)) = (*(u32 *)(g_007B95E8 + 0x10)) + 1;
  return;
}

/* 0x0036C9A0, 0x4A4 bytes. */
void func_0036C9A0(void)
{
    u8 auStack_10[16];
    u8 auStack_20[16];
    u8 auStack_40[32];
    u8 auStack_60[32];
    int bVar1;
    int bVar2;
    int bVar3;
    int iVar12;
    int iVar13;
    int iVar4;
    int iVar6;
    long long lVar10;
    long long lVar8;
    long long lVar9;
    int * piVar5;
    u32 uVar11;
    unsigned long long uVar14;
    unsigned long long uVar15;
    unsigned long long uVar7;

  
  func_003653F0(auStack_10,(int *)(auStack_40),8);
  func_003653F0(auStack_20,(int *)(auStack_60),8);
  uVar7 = func_00362160(0,0);
  uVar7 = func_00337A10(uVar7);
  lVar8 = func_002F4080(uVar7);
  iVar12 = 0;
  do {
    uVar7 = PS2_ADDR(func_0033EF80(iVar12));
    if (((*(u32 *)PS2_PTR(((int)uVar7 + 100)) & 1) != 0) && (lVar9 = func_0033B090((unsigned char **)PS2_PTR(uVar7)), lVar9 == 0)) {
      uVar7 = func_003620E0(0,iVar12);
      lVar9 = func_002F4080(uVar7);
      if (lVar9 == lVar8) {
        func_00364E40(auStack_10,iVar12);
      }
    }
    iVar12 = iVar12 + 1;
  } while (iVar12 < 8);
  iVar12 = func_00365050(auStack_10);
  lVar9 = func_0036B260();
  if (lVar9 == 0) {
    uVar7 = func_00362570();
    lVar9 = func_0035D5B0(uVar7);
    if (lVar9 == 1) {
      lVar9 = func_003279B0();
      lVar10 = func_002FB3B0(lVar8);
      bVar1 = true;
      if (lVar10 != 1) {
        lVar10 = func_0036C4B0(0);
        if ((lVar10 == 8) || (lVar9 != 0)) {
          bVar1 = false;
          if (lVar9 == 1) {
            uVar7 = func_0030D150();
            lVar8 = func_0030C440(uVar7,lVar8);
            if (lVar8 == 0) {
              bVar1 = true;
            }
          }
        }
        else {
          bVar1 = true;
        }
      }
      if (bVar1) {
        iVar13 = 0;
        if (iVar12 < 1) {
          return;
        }
        do {
          iVar4 = PS2_ADDR((u8 *)PS2_PTR(func_00365030(auStack_10,iVar13)));
          iVar13 = iVar13 + 1;
          *(u32 *)PS2_PTR((iVar4 * 4 + 0x7b97e8)) = 2;
        } while (iVar13 < iVar12);
        return;
      }
    }
  }
  iVar13 = 0;
  iVar4 = PS2_ADDR(g_007B9620);
  do {
    uVar7 = PS2_ADDR(func_0033EF80(iVar13));
    if ((((*(u32 *)PS2_PTR(((int)uVar7 + 100)) & 1) != 0) && (lVar8 = func_0033B090((unsigned char **)PS2_PTR(uVar7)), lVar8 == 0)) &&
       ((*(u32 *)PS2_PTR(((int)uVar7 + 100)) & 0x10) != 0)) {
      *(u32 *)PS2_PTR((iVar4 + 0x1c8)) = 2;
      func_003651F0(auStack_10,iVar13);
      iVar12 = func_00365050(auStack_10);
    }
    iVar13 = iVar13 + 1;
    iVar4 = iVar4 + 4;
  } while (iVar13 < 8);
  lVar8 = func_0036B260();
  if (lVar8 == 0) {
    iVar4 = 0;
    iVar13 = 0;
    if (0 < iVar12) {
      do {
        lVar8 = func_00365030(auStack_10,iVar13);
        piVar5 = (int *)func_0033EF80(lVar8);
        iVar6 = PS2_ADDR(func_00338410((int)PS2_ADDR((piVar5 + -0x1a8756)) / 0x68));
        if (*(char *)((u8 *)PS2_PTR(iVar6) + 0x25) == 'G') {
          uVar11 = *(u32 *)PS2_PTR((*piVar5 + 0x80));
          if ((uVar11 & 0x30) != 0) {
            bVar1 = (uVar11 & 1) != 0;
            bVar2 = (uVar11 & 0x8c40002) == 0;
            bVar3 = bVar1 && bVar2;
            if (bVar1 && bVar2) {
              bVar3 = (uVar11 & 4) == 0;
            }
            if (!bVar3) goto LAB_0036cca0;
          }
          lVar9 = func_0036C4B0(0);
          if (lVar8 == lVar9) {
            uVar11 = 1;
          }
          else {
            uVar11 = 2;
          }
          g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
          if ((g_7000015C >> 0x10) % 10 < uVar11) {
            iVar4 = iVar4 + 1;
            *(u32 *)PS2_PTR(((int)lVar8 * 4 + 0x7b97e8)) = 2;
          }
        }
        else {
LAB_0036cca0:
          iVar4 = iVar4 + 1;
          *(u32 *)PS2_PTR(((int)lVar8 * 4 + 0x7b97e8)) = 2;
        }
        iVar13 = iVar13 + 1;
      } while (iVar13 < iVar12);
    }
    if (iVar4 == 0) {
      func_00365230(auStack_20);
      iVar13 = 0;
      uVar14 = 0x7fffffff;
      if (0 < iVar12) {
        do {
          uVar7 = func_00365030(auStack_10,iVar13);
          iVar4 = PS2_ADDR(func_0033EF80(uVar7));
          iVar4 = PS2_ADDR(func_00338410((iVar4 + -0x6a1d58) / 0x68));
          uVar15 = (unsigned long long)*(u16 *)PS2_PTR((iVar4 + 0x1a));
          if (uVar15 < uVar14) {
            func_00365230(auStack_20);
            func_00364E40(auStack_20,uVar7);
            uVar14 = uVar15;
          }
          else if (uVar15 == uVar14) {
            func_00364E40(auStack_20,uVar7);
          }
          iVar13 = iVar13 + 1;
        } while (iVar13 < iVar12);
      }
      iVar12 = func_00365060(auStack_20);
      *(u32 *)PS2_PTR((iVar12 * 4 + 0x7b97e8)) = 2;
    }
  }
  return;
}

/* 0x0037ED80, 0x890 bytes. */
void func_0037ED80(int param_1, int param_2, int param_3, int param_4, int *param_5, int *param_6, int param_7)
{
    u8 auStack_10[16];
    float fVar12;
    float fVar13;
    float fVar14;
    int iStack_30;
    int iStack_40;
    int iStack_50;
    int iVar1;
    int iVar10;
    int iVar11;
    int iVar6;
    int iVar8;
    int iVar9;
    long long lVar5;
    int * piVar7;
    int uVar2;
    unsigned long long uVar3;
    unsigned long long uVar4;

  
  iStack_50 = (int)param_3;
  func_002C7310(param_2,param_3,0,0x180,0xce,0x80,1);
  uVar3 = func_002F8F20(param_4);
  iVar9 = (int)param_2;
  func_00382690(iVar9 + 0x10,iStack_50 + 8,0,0x28,0x2d,1,uVar3);
  uVar4 = func_002F6850(uVar3);
  func_00383880(param_1,uVar4,iVar9 + 0x40,iStack_50,0,0xffffffffffffffff,0xffffffffffffffff,1, 0x80);
  uVar4 = PS2_ADDR(func_002F2890(uVar3));
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;
  func_00146B40((const unsigned char *)PS2_PTR(uVar4),iVar9 + 0x70,iStack_50 + 10,0x98,0x14,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x120,iVar9 + 0x40,iStack_50 + 0x20,0,0x38,0x18,0, 0, 0x38, 0x18, 0x80, 1, 0);
  uVar2 = func_002F9550(param_4);
  uVar4 = PS2_ADDR(func_003725F0(uVar2));
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  func_00146B40((const unsigned char *)PS2_PTR(uVar4),iVar9 + 0x70,iStack_50 + 0x25,0xf0,0x10,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  func_002CA490(iVar9 + 8,iStack_50 + 0x38,0,0x170,3,0x80,1);
  func_002CA060(iVar9 + 0xb4,iStack_50 + 0x3c,0,1,0x78,0x80,1);
  iVar8 = 0;
  iVar6 = iStack_50 + 0x3c;
  iVar10 = iStack_50 + 0x52;
  do {
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x120,iVar9 + 0x10,iVar6,0,0x38,0x18,0, 0x18, 0x38, 0x18, 0x80, 1, 0);
    func_002CA490(iVar9 + 0x10,iVar10,0,0xa0,3,0x80,1);
    iVar8 = iVar8 + 1;
    iVar6 = iVar6 + 0x18;
    iVar10 = iVar10 + 0x18;
  } while (iVar8 < 5);
  uVar3 = func_002F5CC0(uVar3);
  uVar3 = PS2_ADDR(func_0030ABF0(uVar3));
  lVar5 = func_00146CA0(16.0f,(const unsigned char *)PS2_PTR(uVar3));
  iVar6 = (int)lVar5;
  if (lVar5 < 0) {
    iVar6 = iVar6 + 1;
  }
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  func_00146270((const unsigned char *)PS2_PTR(uVar3),(iVar9 + 0x6e) - (iVar6 >> 1),iStack_50 + 0x40,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  if ((param_7 == 0) && (lVar5 = func_00327D50(), param_4 == lVar5)) {
    uVar3 = func_002FB430(param_4);
    uVar4 = func_00327E50();
    func_001204B0(auStack_10,PS2_PTR(0x459548),uVar3,uVar4);
  }
  else {
    uVar3 = func_002FB430(param_4);
    func_001204B0(auStack_10,PS2_PTR(0x459550),uVar3);
  }
  func_002C5020(16.0f,(char *)(auStack_10),iVar9 + 0xa4,iStack_50 + 0x58,1,0,6);
  uVar3 = func_002FB470(param_4);
  func_001204B0(auStack_10,PS2_PTR(0x459550),uVar3);
  func_002C5020(16.0f,(char *)(auStack_10),iVar9 + 0xa4,iStack_50 + 0x70,1,0,6);
  uVar3 = func_002FB3B0(param_4);
  func_001204B0(auStack_10,PS2_PTR(0x459550),uVar3);
  func_002C5020(16.0f,(char *)(auStack_10),iVar9 + 0xa4,iStack_50 + 0x88,1,0,6);
  uVar3 = func_002FABC0(param_4);
  func_001204B0(auStack_10,PS2_PTR(0x459550),uVar3);
  func_002C5020(16.0f,(char *)(auStack_10),iVar9 + 0xa4,iStack_50 + 0xa0,1,0,6);
  iVar6 = 0;
  iVar8 = iStack_50 + 0x40;
  iVar10 = iStack_50 + 0x3c;
  iVar11 = iStack_50 + 0x4e;
  iStack_30 = iStack_50 + 0x56;
  iStack_40 = iStack_50 + 0x68;
  iStack_50 = iStack_50 + 0x3a;
  piVar7 = param_6;
  do {
    func_003B4FE0(iVar6,iVar9 + 0xc0,iVar8,0,1);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x120,iVar9 + 0xd4,iVar10,0,0x38,0x18,0, 0x90, 0x38, 0x18, 0x80, 1, 0);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x120,iVar9 + 0xd4,iVar11,0,0x38,0x18,0, 0xd8, 0x38, 0x18, 0x80, 1, 0);
    iVar1 = *param_5;
    if (param_6 != (int *)0x0) {
      iVar1 = *piVar7;
    }
    func_001204B0(auStack_10,PS2_PTR(0x459550),iVar1 / 100 + 1);
    func_002C4F40(16.0f,(char *)(auStack_10),iVar9 + 0x110,iVar8,1,0,6);
    if (param_6 == (int *)0x0) {
      fVar12 = -1.0f;
    }
    else {
      fVar12 = (float)(*piVar7 % 100) / 100.0f;
    }
    fVar14 = (float)(*param_5 % 100) / 100.0f;
    if ((0.0f <= fVar12) && (fVar12 < fVar14)) {
      fVar14 = 0.0f;
    }
    fVar13 = 0.0f;
    if (0.0f <= fVar12) {
      fVar13 = fVar12;
    }
    func_001A85D0(fVar14,fVar13,1.0f,iVar9 + 0x110,iStack_30,0,10,0x11,0x5c,1);
    if (iVar6 < 2) {
      func_002CA490(iVar9 + 0xc0,iStack_40,0,0xb4,3,0x80,1);
    }
    if (param_5[3] != 0) {
      func_001ABE40((unsigned char *)PS2_PTR(param_1),0x121,iVar9 + 0x120,iStack_50,0,0x52,0x1c,0x80, 1, 0);
    }
    iVar6 = iVar6 + 1;
    iVar8 = iVar8 + 0x30;
    iVar10 = iVar10 + 0x30;
    iStack_30 = iStack_30 + 0x30;
    iVar11 = iVar11 + 0x30;
    param_5 = param_5 + 1;
    iStack_40 = iStack_40 + 0x30;
    iStack_50 = iStack_50 + 0x30;
    piVar7 = piVar7 + 1;
  } while (iVar6 < 3);
  return;
}

/* MISSING ['0x417468', '0x41746c', '0x417470'] */

/* MISSING ['0x7ba7f8'] */

/* 0x003B34A0, 0x43C bytes. */
void func_003B34A0(int param_1)
{
    u8 auStack_4[4];
    float fVar17;
    int iVar10;
    int iVar12;
    int iVar13;
    int iVar15;
    int iVar16;
    int iVar2;
    int * piVar14;
    int * piVar7;
    u8 * puVar11;
    int uVar1;
    u32 uVar18;
    u32 uVar3;
    u32 uVar4;
    int uVar5;
    int uVar6;
    int uVar8;
    int uVar9;

  
  piVar7 = (int *)func_003B2340();
  uVar5 = (*(u8 *)(g_0056CCA4 + 0x28));
  uVar4 = (*(u32 *)(g_0056CCA4 + 0x20));
  uVar18 = (*(u32 *)(g_0056CCA4 + 0x1C));
  uVar3 = (*(u32 *)(g_0056CCA4 + 0x0));
  iVar16 = 0;
  iVar2 = piVar7[piVar7[*piVar7 + 7] + 0xae3];
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u8 *)(g_0056CCA4 + 0x28)) = 0x14;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  if (0 < iVar2) {
    iVar15 = 0;
    piVar14 = piVar7 + piVar7[*piVar7 + 7] * 0x5a;
    do {
      uVar8 = 0x80;
      iVar10 = piVar7[0x56] + iVar15;
      uVar9 = 0x80;
      if ((iVar10 < 0x70) && (0x28 < iVar10 + 0x10)) {
        if (iVar10 < 0x28) {
          uVar8 = 0;
          fVar17 = (float)((iVar10 + -0x18) * 0x80) / 16.0f;
          if (2.1474836e+09f <= fVar17) {
            fVar17 = fVar17 - 2.1474836e+09f;
          }
          uVar9 = (u8)(int)fVar17;
        }
        else if (iVar10 + 0x10 < 0x71) {
          if ((iVar10 < 0x28) || (0x37 < iVar10)) {
            iVar12 = iVar10 + 0x10;
            if ((iVar12 < 0x71) && (0x60 < iVar12)) {
              uVar8 = 0x80;
              fVar17 = (float)((0x70 - iVar12) * 0x80) / 16.0f;
              if (2.1474836e+09f <= fVar17) {
                fVar17 = fVar17 - 2.1474836e+09f;
              }
              uVar9 = (u8)(int)fVar17;
            }
          }
          else {
            fVar17 = (float)((iVar10 + -0x28) * 0x80) / 16.0f;
            if (2.1474836e+09f <= fVar17) {
              fVar17 = fVar17 - 2.1474836e+09f;
            }
            uVar8 = (u8)(int)fVar17;
            uVar9 = 0x80;
          }
        }
        else {
          fVar17 = (float)((0x70 - iVar10) * 0x80) / 16.0f;
          if (2.1474836e+09f <= fVar17) {
            fVar17 = fVar17 - 2.1474836e+09f;
          }
          uVar8 = (u8)(int)fVar17;
          uVar9 = 0;
        }
        iVar13 = 0;
        iVar12 = PS2_ADDR(g_0056CCA0);
        puVar11 = auStack_4;
        do {
          uVar1 = *(u8 *)PS2_PTR((iVar12 + 0x28));
          uVar6 = uVar8;
          if ((iVar13 != 0) && (iVar13 != 1)) {
            uVar6 = uVar9;
          }
          *(u8 *)PS2_PTR((iVar12 + 0x28)) = uVar6;
          iVar13 = iVar13 + 1;
          *puVar11 = uVar1;
          iVar12 = iVar12 + 1;
          puVar11 = puVar11 + 1;
        } while (iVar13 < 4);
        func_001B8890((const char *)(piVar14 + 0x57),0x124,iVar10,param_1, 0x56cca1);
        (*(u8 *)(g_0056CCA4 + 0x26)) = auStack_4[2];
        (*(u8 *)(g_0056CCA4 + 0x24)) = auStack_4[0];
        (*(u8 *)(g_0056CCA4 + 0x25)) = auStack_4[1];
        (*(u8 *)(g_0056CCA4 + 0x27)) = auStack_4[3];
      }
      iVar16 = iVar16 + 1;
      iVar15 = iVar15 + 0x14;
      piVar14 = piVar14 + 9;
    } while (iVar16 < iVar2);
  }
  (*(u8 *)(g_0056CCA4 + 0x28)) = uVar5;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = uVar18;
  (*(u32 *)(g_0056CCA4 + 0x20)) = uVar4;
  (*(u32 *)(g_0056CCA4 + 0x0)) = uVar3;
  (*(u32 *)(g_0056CCA4 + 0x4)) = uVar3;
  (*(u32 *)(g_0056CCA4 + 0x8)) = uVar3;
  (*(u32 *)(g_0056CCA4 + 0xC)) = uVar3;
  return;
}

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
