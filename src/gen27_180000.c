/*
 * gen27_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
int func_00181020();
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
int func_00203C70();
int func_002040C0();
int func_00204300();
int func_00204B60();
int func_00207930();
void *func_0021A630();
int func_00228580();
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
int func_002AA1E0();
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
int func_002C92A0();
int func_002CA730();
int func_002CE1B0();
int func_002CEF60();
int func_002CF370();
int func_002CF670();
int func_002CFFD0();
int func_002D07E0();
void func_002D37F0(float, int, int, int, int, int, int, int, int, int, int);
int func_002D8480();
int func_002E4C40();
int func_002E9FA0();
int func_002EB210();
int func_002ED170();
void *func_002EE5D0();
int func_002F7D90();
int func_00380E80();
int func_0038A010();
int func_003BCAE0();
int func_003D96A0();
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
void func_001CF430(float param_1, u8 *param_2, int param_3);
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
u8 *func_00208270(u8 *param_1, u8 *param_2);
int func_00208470(u32 *param_1);
int func_0020CC60(int param_1, int param_2, u8 *param_3, u8 *param_4);
int func_0020EEC0(u32 *param_1);
void func_00218E80(void);
int func_00228320(u32 *param_1);
int func_002283A0(u32 *param_1);
void func_002284E0(int param_1);
int func_00228A00(u32 *param_1, int param_2);
int func_00228B40(u32 *param_1);
void func_00229140(void);
void func_00229340(int param_1, int param_2, int param_3);
int func_00229800(u32 *param_1);
int func_00229A40(u32 *param_1);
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
void func_00246B40(u8 *param_1);
void func_00247410(void);
void func_002474A0(void);
void func_00247850(int param_1, int param_2);
void func_002478E0(int param_1, int param_2);
void func_00248D10(int param_1, u8 *param_2, int param_3, int param_4);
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
void func_00297890(u8 *param_1, int param_2, int param_3, int param_4);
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
void func_002E5810(void);
int func_002E59C0(u32 *param_1);
int func_002E5A40(u32 *param_1);
void func_002E6070(int param_1, int param_2, int param_3, int param_4);
int func_002ECA70(void);
void func_002EF390(int param_1, int param_2, int param_3, int param_4);
void func_002EFA70(u8 *param_1, u32 *param_2);
void func_002F0490(int param_1);
void func_00320790(void);
void func_0032D3C0(int param_1);
void func_00369FE0(void);
int func_0036AA60(void);
void func_0036C9A0(void);
void func_0036E740(int param_1);
void func_003764B0(void);
void func_003765C0(void);
void func_0037DDD0(int param_1, int param_2, int param_3, int param_4);
void func_0037ED80(int param_1, int param_2, int param_3, int param_4, int *param_5, int *param_6, int param_7);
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
float func_003B00A0(u8 *param_1);
void func_003B34A0(int param_1);
void func_003B4180(int param_1, int param_2, int param_3, int param_4, int *param_5, u16 *param_6, u8 *param_7, int param_8);
void func_003B4F50(int param_1, int p1, int p2, int p3, int p4, int p5);
void func_003B69A0(void);
int func_003B9770(int param_1);
void func_003BC150(void);
void func_003BCDD0(void);
void func_003D4080(int param_1, int param_2, int param_3, int param_4, int param_5, int p5, int p6);
void func_003D47A0(int param_1, int param_2, int param_3, int param_4);
void func_003D4D20(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);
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

/* 0x0018A290, 0x5DC bytes. */
void func_0018A290(short *param_1, int param_2, int param_3)
{
    int sVar1;

  
  sVar1 = *param_1;
  if (sVar1 != 0xff) {
    if (sVar1 == 0x33) {
      func_00186D50((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x32) {
      func_00186E20((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x31) {
      func_00186EC0(param_1 + 1);
    }
    else if (sVar1 == 0x30) {
      func_00187020();
    }
    else if (sVar1 == 0x2f) {
      func_00187030((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x2e) {
      func_00187160((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x2d) {
      func_001871D0(param_1 + 1,param_3);
    }
    else if (sVar1 == 0x2c) {
      func_00187410((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x2b) {
      func_001874E0((short unsigned int *)(param_1 + 1), param_2);
    }
    else if (sVar1 == 0x2a) {
      func_001875F0((unsigned char *)(param_1 + 1));
    }
    else if (sVar1 == 0x29) {
      func_001877E0((unsigned char *)(param_1 + 1));
    }
    else if (sVar1 == 0x28) {
      func_00187920((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x27) {
      func_00187A70(param_1 + 1, param_2);
    }
    else if (sVar1 == 0x26) {
      func_0018A220((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x25) {
      func_0018A1A0((short unsigned int *)(param_1 + 1), param_2);
    }
    else if (sVar1 == 0x24) {
      func_0018A130((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x23) {
      func_0018A030((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x22) {
      func_00189F10((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x21) {
      func_00187C90((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x20) {
      func_00187CE0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x1f) {
      func_00187DA0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x1e) {
      func_00187F20((u16 *)(param_1 + 1));
    }
    else if (sVar1 == 0x1d) {
      func_001882F0(param_1 + 1);
    }
    else if (sVar1 == 0x1c) {
      func_00188740((unsigned char *)(param_1 + 1));
    }
    else if (sVar1 == 0x1b) {
      func_001887A0((u16 *)(param_1 + 1));
    }
    else if (sVar1 == 0x1a) {
      func_00188C00((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x19) {
      func_00188C80((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x18) {
      func_00188D10((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x17) {
      func_00188D50((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x16) {
      func_00188DD0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x15) {
      func_00188E90((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x14) {
      func_00189080(param_1 + 1);
    }
    else if (sVar1 == 0x13) {
      func_00189150(param_1 + 1);
    }
    else if (sVar1 == 0x12) {
      func_00189210((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x11) {
      func_00189320((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0x10) {
      func_001893E0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0xf) {
      func_001894A0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0xe) {
      func_001894E0(param_1 + 1);
    }
    else if (sVar1 == 0xd) {
      func_001895F0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0xc) {
      func_00189620((short unsigned int *)(param_1 + 1), param_2);
    }
    else if (sVar1 == 0xb) {
      func_001896E0((unsigned char *)(param_1 + 1));
    }
    else if (sVar1 == 10) {
      func_00189760((short unsigned int *)(param_1 + 1), param_2);
    }
    else if (sVar1 == 9) {
      func_001898C0(param_1 + 1,1);
    }
    else if (sVar1 == 8) {
      func_001898C0(param_1 + 1,0);
    }
    else if (sVar1 == 7) {
      func_00189A60(param_1 + 1, param_2);
    }
    else if (sVar1 == 6) {
      func_00189BD0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 5) {
      func_00189C70((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 4) {
      func_00189D00((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 3) {
      func_00189D30((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 2) {
      func_00189DE0((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 1) {
      func_00189E40((short unsigned int *)(param_1 + 1));
    }
    else if (sVar1 == 0) {
      func_00189EB0((short unsigned int *)(param_1 + 1));
    }
  }
  return;
}

/* 0x001D0C20, 0x23C bytes. */
void func_001D0C20(u8 *param_1, int param_2)
{
    int bVar2;
    u8 * iVar5;
    long long lVar3;
    int uVar1;
    unsigned long long uVar4;

  
  iVar5 = param_1;
  if (param_2 == 0) {
    if ((*(u32 *)PS2_PTR(((u32)*(u8 *)(iVar5 + 0x14e) * 4 + 0x76e700)) & 1) != 0) {
      func_00253690(0,param_1);
    }
  }
  else {
    func_0016C180(0.125f, (void *)PS2_PTR(param_2));
    lVar3 = func_002711F0(param_1);
    if ((lVar3 == 0) || ((*(u32 *)PS2_PTR(((u32)*(u8 *)(iVar5 + 0x14e) * 4 + 0x76e700)) & 1) != 0)) {
      bVar2 = *(u8 *)(iVar5 + 0x14e);
      if ((*(u32 *)PS2_PTR(((u32)bVar2 * 4 + 0x76e700)) & 1) == 0) {
        if (*(int *)(iVar5 + 0x11c) != 0) {
          func_00253300(0,param_1);
        }
      }
      else if (((bVar2 < 2) && (0x1e < (int)*(float *)(iVar5 + 0x23c))) &&
              ((int)*(float *)(iVar5 + 0x23c) % 0xe == 0)) {
        func_0016CB60(param_1,*(u8 *)PS2_PTR((((u32)bVar2 * 8 + (u32)bVar2) * 8 + 0x669e2a)),1,0x40, 0x28)
        ;
      }
    }
    else {
      func_00253690(0,param_1);
      lVar3 = func_0016C040(param_1);
      if (lVar3 == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = 0x200;
      }
      if (*(int *)(iVar5 + 0x11c) != 0) {
        g_70000D60 = 0;
        if (*(u8 *)(iVar5 + 0x14e) < 2) {
          func_001C7F30(0x11,(float *)(iVar5 + 0x40),0,uVar4 | 8);
          func_00229050(1);
          uVar1 = *(u8 *)PS2_PTR(((u32)*(u8 *)(iVar5 + 0x14e) * 0x48 + 0x669e2a));
          func_0016CB60(param_1,uVar1,1,0xff,0x28);
          func_0016CB60(param_1,uVar1,0,1,0x3c);
        }
        else {
          func_001C7F30(0x11,(float *)(iVar5 + 0x40),0,uVar4 | 8);
        }
        func_00253300(1,param_1);
      }
    }
  }
  return;
}

/* 0x001F9AC0, 0xB50 bytes. */
void func_001F9AC0(int param_1, int param_2, int param_3, int param_4)
{
    int iVar1_c3484;
    u8 * iVar1;
    int iVar10;
    u8 *pV10;
    int iVar11;
    int iVar12;
    u8 * iVar13;
    int iVar15;
    int iVar2;
    int iVar4;
    int iVar6;
    int iVar7;
    int iVar9;
    int sVar3;
    unsigned long long uVar14;
    unsigned long long uVar16;
    u32 uVar5;
    unsigned long long uVar8;

  
  iVar13 = g_00732220;
  func_0023AD10(7,0,0x2cdc,0x2cdc,0x1000);
  (*(u8 *)(g_007325B8 + 0x29)) = param_4 != 0;
  (*(u8 *)(g_007325B8 + 0x28)) = param_2 + 1;
  (*(u8 *)(g_007325B8 + 0x2A)) = param_3 != 0;
  iVar2 = 0;
  (*(u32 *)(g_007325B8 + 0x0)) = 200;
  iVar1 = g_007325B8;
  (*(u8 *)(g_007325B8 + 0x2B)) = param_1;
  do {
    g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
    sVar3 = (short)((g_7000015C >> 0x10) % 200) + -100;
    *(short *)(iVar1 + 4) = sVar3;
    if (sVar3 < 0) {
      *(short *)(iVar1 + 4) = 0x1c0 - sVar3;
    }
    g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
    sVar3 = (short)((g_7000015C >> 0x10) % 200) + -100;
    *(short *)(iVar1 + 0x16) = sVar3;
    if (sVar3 < 0) {
      *(short *)(iVar1 + 0x16) = 0x180 - sVar3;
    }
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 2;
  } while (iVar2 < 7);
  iVar1_c3484 = 0;
  (*(short *)(g_007325B8 + 0x24)) = -0x5c;
  (*(short *)(g_007325B8 + 0x26)) = -0x5c;
  (*(short *)(g_007325B8 + 0x12)) = (*(u16 *)(g_0040CDAE + 0x0));
  (*(short *)(g_007325B8 + 0x14)) = (*(u16 *)(g_0040CDAE + 0x2));
  do {
    iVar2 = *(int *)(iVar13 + 0x2e0);
    iVar4 = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e1e0) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e1f0) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e200) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e210) = 0;
    pV10 = g_007325B8;
    iVar9 = iVar2;
    iVar11 = iVar2;
    do {
      *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0x1dee0) = 0x3f80000000808080;
      iVar6 = ((*(short *)(pV10 + 0x16) * 0x280) / 0x1e0) * 0x1c0;
      if (iVar6 < 0) {
        iVar6 = iVar6 + 0x1ff;
      }
      *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0x1def0) =
           (long long)(*(short *)(pV10 + 4) * 0x10 + 0x7000) |
           (long long)((iVar6 >> 9) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
      iVar6 = ((*(short *)(pV10 + 0x16) * 0x280) / 0x1e0) * 0x1c0;
      if (iVar6 < 0) {
        iVar6 = iVar6 + 0x1ff;
      }
      iVar12 = 0;
      iVar7 = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0x1df00) =
           (long long)((*(short *)(pV10 + 4) + 0x22) * 0x10 + 0x7000) |
           (long long)(((iVar6 >> 9) + 0x34) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
      iVar6 = iVar9;
      do {
        uVar16 = (unsigned long long)(0x80 - iVar7);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1d940) = uVar16 << 0x10 | uVar16 | uVar16 << 8 | 0x3f80000000000000;
        iVar15 = ((*(short *)(pV10 + 0x16) * 0x280) / 0x1e0) * 0x1c0;
        if (iVar15 < 0) {
          iVar15 = iVar15 + 0x1ff;
        }
        *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1d950) =
             (long long)(*(short *)(pV10 + 4) * 0x10 + 0x7000) |
             (long long)((iVar15 >> 9) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
        iVar15 = ((*(short *)(pV10 + 0x16) * 0x280) / 0x1e0) * 0x1c0;
        if (iVar15 < 0) {
          iVar15 = iVar15 + 0x1ff;
        }
        iVar12 = iVar12 + 1;
        iVar7 = iVar7 + 0x30;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x1d960) =
             (long long)((*(short *)(pV10 + 4) + 0x22) * 0x10 + 0x7000) |
             (long long)(((iVar15 >> 9) + 0x34) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
        iVar6 = iVar6 + 0x50;
      } while (iVar12 < 2);
      iVar4 = iVar4 + 1;
      iVar11 = iVar11 + 0x50;
      pV10 = pV10 + 2;
      iVar9 = iVar9 + 0xa0;
    } while (iVar4 < 7);
    if ((*(u8 *)(g_007325B8 + 0x28)) < 10) {
      uVar5 = (u32)(*(u8 *)(g_007325B8 + 0x28)) % 10;
    }
    else {
      uVar5 = (*(u8 *)(g_007325B8 + 0x28)) / 10;
    }
    iVar9 = (uVar5 % 5) * 0x28;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e110) = 0x3f80000000808080;
    iVar10 = (((*(short *)(g_007325B8 + 0x24)) * 0x280) / 0x1e0) * 0x1c0;
    if (iVar10 < 0) {
      iVar10 = iVar10 + 0x1ff;
    }
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e120) =
         (long long)((*(short *)(g_007325B8 + 0x12)) * 0x10 + 0x7000) | (long long)((iVar10 >> 9) * 8 + 0x7900) << 0x10 |
         0xfffe00000000;
    iVar10 = (((*(short *)(g_007325B8 + 0x24)) * 0x280) / 0x1e0) * 0x1c0;
    if (iVar10 < 0) {
      iVar10 = iVar10 + 0x1ff;
    }
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e130) =
         (long long)(((*(short *)(g_007325B8 + 0x12)) + 0x118) * 0x10 + 0x7000) |
         (long long)(((iVar10 >> 9) + 0x186) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
    iVar11 = 0;
    uVar8 = (long long)(int)((iVar9 + 200) * 0x10 | 8) | (long long)(int)((uVar5 / 5) * 0x300 | 8) << 0x10;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e118) = uVar8;
    uVar16 = (long long)(int)((iVar9 + 0xf0) * 0x10 | 8) |
             (long long)(int)(((uVar5 / 5) * 0x30 + 0x30) * 0x10 | 8) << 0x10;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e128) = uVar16;
    iVar9 = 0;
    pV10 = (u8 *)PS2_PTR(iVar2);
    do {
      uVar14 = (unsigned long long)(0x80 - iVar9);
      *(unsigned long long *)(pV10 + 0x1dda0) = uVar14 << 0x10 | uVar14 | uVar14 << 8 | 0x3f80000000000000;
      iVar4 = (((*(short *)(g_007325B8 + 0x24)) * 0x280) / 0x1e0) * 0x1c0;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x1ff;
      }
      *(unsigned long long *)(pV10 + 0x1ddb0) =
           (long long)((*(short *)(g_007325B8 + 0x12)) * 0x10 + 0x7000) | (long long)((iVar4 >> 9) * 8 + 0x7900) << 0x10 |
           0xfffe00000000;
      iVar4 = (((*(short *)(g_007325B8 + 0x24)) * 0x280) / 0x1e0) * 0x1c0;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x1ff;
      }
      iVar11 = iVar11 + 1;
      iVar9 = iVar9 + 0x30;
      *(unsigned long long *)(pV10 + 0x1ddc0) =
           (long long)(((*(short *)(g_007325B8 + 0x12)) + 0x118) * 0x10 + 0x7000) |
           (long long)(((iVar4 >> 9) + 0x186) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
      *(unsigned long long *)(pV10 + 0x1dda8) = uVar8;
      *(unsigned long long *)(pV10 + 0x1ddb8) = uVar16;
      pV10 = pV10 + 0x50;
    } while (iVar11 < 2);
    if ((*(u8 *)(g_007325B8 + 0x28)) < 10) {
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e170) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e180) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1de50) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1de60) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1dea0) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1deb0) = 0;
    }
    else {
      uVar5 = (u32)(*(u8 *)(g_007325B8 + 0x28));
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e160) = 0x3f80000000808080;
      iVar9 = ((uVar5 % 10) % 5) * 0x28;
      uVar5 = (uVar5 % 10) / 5;
      iVar10 = (((*(short *)(g_007325B8 + 0x26)) * 0x280) / 0x1e0) * 0x1c0;
      if (iVar10 < 0) {
        iVar10 = iVar10 + 0x1ff;
      }
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e170) =
           (long long)((*(short *)(g_007325B8 + 0x14)) * 0x10 + 0x7000) | (long long)((iVar10 >> 9) * 8 + 0x7900) << 0x10 |
           0xfffe00000000;
      iVar10 = (((*(short *)(g_007325B8 + 0x26)) * 0x280) / 0x1e0) * 0x1c0;
      if (iVar10 < 0) {
        iVar10 = iVar10 + 0x1ff;
      }
      iVar11 = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e180) =
           (long long)(((*(short *)(g_007325B8 + 0x14)) + 0x118) * 0x10 + 0x7000) |
           (long long)(((iVar10 >> 9) + 0x186) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
      iVar10 = 0;
      uVar8 = (long long)(int)((iVar9 + 200) * 0x10 | 8) | (long long)(int)(uVar5 * 0x300 | 8) << 0x10;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e168) = uVar8;
      uVar16 = (long long)(int)((iVar9 + 0xf0) * 0x10 | 8) |
               (long long)(int)((uVar5 * 0x30 + 0x30) * 0x10 | 8) << 0x10;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1e178) = uVar16;
      do {
        uVar14 = (unsigned long long)(0x80 - iVar11);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1de40) = uVar14 << 0x10 | uVar14 | uVar14 << 8 | 0x3f80000000000000;
        iVar9 = (((*(short *)(g_007325B8 + 0x26)) * 0x280) / 0x1e0) * 0x1c0;
        if (iVar9 < 0) {
          iVar9 = iVar9 + 0x1ff;
        }
        *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1de50) =
             (long long)((*(short *)(g_007325B8 + 0x14)) * 0x10 + 0x7000) | (long long)((iVar9 >> 9) * 8 + 0x7900) << 0x10 |
             0xfffe00000000;
        iVar9 = (((*(short *)(g_007325B8 + 0x26)) * 0x280) / 0x1e0) * 0x1c0;
        if (iVar9 < 0) {
          iVar9 = iVar9 + 0x1ff;
        }
        iVar10 = iVar10 + 1;
        iVar11 = iVar11 + 0x30;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1de60) =
             (long long)(((*(short *)(g_007325B8 + 0x14)) + 0x118) * 0x10 + 0x7000) |
             (long long)(((iVar9 >> 9) + 0x186) * 8 + 0x7900) << 0x10 | 0xfffe00000000;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1de48) = uVar8;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x1de58) = uVar16;
        iVar2 = iVar2 + 0x50;
      } while (iVar10 < 2);
    }
    iVar1_c3484 = iVar1_c3484 + 1;
    iVar13 = iVar13 + 4;
  } while (iVar1_c3484 < 2);
  return;
}

/* MISSING ['0x40cff0', '0x40cff4', '0x40cff8', '0x40cffc', '0x40d000', '0x40d004', '0x40d008', '0x40d00c', '0x40d010', '0x40d014'] */

/* MISSING ['0x45d2c0'] */

/* MISSING ['0x45d1f0'] */

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* MISSING ['0x40e940', '0x40e944', '0x40e948', '0x40e94c', '0x40e950', '0x40e954', '0x40e958', '0x40e95c', '0x40e960', '0x40e964'] */

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* 0x0025FF80, 0x14EC bytes. */
void func_0025FF80(u8 *param_1, int param_2)
{
    int iVar1;
    int iVar2;
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    unsigned long long uVar10;
    unsigned long long uVar3;
    unsigned long long uVar4;

  
  iVar1 = (int)param_2 * 0x1c;
  *(u8 *)(g_00732588 + iVar1) = 0;
  *(u8 *)(g_00732589 + iVar1) = 0;
  *(u8 *)(g_0073258A + iVar1) = 0;
  if (param_2 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = 0xc0;
  }
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x10)),0x3f93);
  func_001057F0(param_1 + 0x870,uVar3,0);
  *(unsigned long long *)(param_1 + 0x8a0) = 0;
  iVar6 = 0;
  *(unsigned long long *)(param_1 + 0x8b0) = 0;
  iVar2 = PS2_ADDR(param_1);
  do {
    uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f2c);
    func_00105D50((unsigned char *)PS2_PTR(iVar2 + 0x9b0),uVar3);
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x9e0) = 0;
    iVar6 = iVar6 + 1;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x9f0) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0xa00) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0xa10) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0xa20) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0xa30) = 0;
    iVar2 = iVar2 + 0x90;
  } while (iVar6 < 3);
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x5a0,uVar3,0);
  *(unsigned long long *)(param_1 + 0x5c0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x5c8) = 0x8c80388;
  *(unsigned long long *)(param_1 + 0x5d8) = 0x9880508;
  iVar2 = (int)(((u32)((iVar1 + 0x86) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar6 = iVar2 * 0x10 + -0xe00;
  iVar2 = (iVar2 + 0xe) * 0x10 + -0xe00;
  *(unsigned long long *)(param_1 + 0x5d0) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00006f80;
  *(unsigned long long *)(param_1 + 0x5e0) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x5d0) = 0;
  *(unsigned long long *)(param_1 + 0x5e0) = 0;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x5f0,uVar3,0);
  *(unsigned long long *)(param_1 + 0x610) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x618) = 0x8c80508;
  *(unsigned long long *)(param_1 + 0x628) = 0x9880578;
  *(unsigned long long *)(param_1 + 0x620) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x630) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x620) = 0;
  *(unsigned long long *)(param_1 + 0x630) = 0;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x640,uVar3,0);
  *(unsigned long long *)(param_1 + 0x660) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x668) = 0x8c80588;
  *(unsigned long long *)(param_1 + 0x678) = 0x9880788;
  *(unsigned long long *)(param_1 + 0x670) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x680) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007380;
  *(unsigned long long *)(param_1 + 0x670) = 0;
  *(unsigned long long *)(param_1 + 0x680) = 0;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x780,uVar3,0);
  *(unsigned long long *)(param_1 + 0x7a0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x7a8) = 0x9880388;
  *(unsigned long long *)(param_1 + 0x7b8) = 0xa3804f8;
  iVar2 = (int)(((u32)((iVar1 + 0x91) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar6 = iVar2 * 0x10 + -0xe00;
  iVar2 = (iVar2 + 0xe) * 0x10 + -0xe00;
  *(unsigned long long *)(param_1 + 0x7b0) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00006f80;
  *(unsigned long long *)(param_1 + 0x7c0) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 2000,uVar3,0);
  *(unsigned long long *)(param_1 + 0x7f0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x7f8) = 0x9880508;
  *(unsigned long long *)(param_1 + 0x808) = 0xa380578;
  *(unsigned long long *)(param_1 + 0x800) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x810) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x820,uVar3,0);
  *(unsigned long long *)(param_1 + 0x840) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x848) = 0x9880588;
  *(unsigned long long *)(param_1 + 0x858) = 0xa380778;
  *(unsigned long long *)(param_1 + 0x850) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x860) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007380;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x690,uVar3,0);
  *(unsigned long long *)(param_1 + 0x6b0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x6b8) = 0xb080c08;
  *(unsigned long long *)(param_1 + 0x6c8) = 0xbf80d78;
  iVar2 = (int)(((u32)((iVar1 + 0x9d) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar6 = iVar2 * 0x10 + -0xe00;
  iVar2 = (iVar2 + 0xe) * 0x10 + -0xe00;
  *(unsigned long long *)(param_1 + 0x6c0) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00006f80;
  *(unsigned long long *)(param_1 + 0x6d0) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x6e0,uVar3,0);
  *(unsigned long long *)(param_1 + 0x700) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x708) = 0xb080d88;
  *(unsigned long long *)(param_1 + 0x718) = 0xbf80df8;
  *(unsigned long long *)(param_1 + 0x710) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x720) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef5);
  func_001057F0(param_1 + 0x730,uVar3,0);
  *(unsigned long long *)(param_1 + 0x750) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x758) = 0xb080e08;
  *(unsigned long long *)(param_1 + 0x768) = 0xbf80ff8;
  *(unsigned long long *)(param_1 + 0x760) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x770) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007380;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f2a);
  func_001057F0(param_1 + 0x2d0,uVar3,0);
  *(unsigned long long *)(param_1 + 0x2f0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x2f8) = 0xb080888;
  *(unsigned long long *)(param_1 + 0x308) = 0xb7808f8;
  iVar6 = (int)(((u32)((iVar1 + 0x88) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar2 = iVar6 * 0x10 + -0xe00;
  *(unsigned long long *)(param_1 + 0x300) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x310) =
       (long long)(((iVar6 + 5) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x300) = 0;
  *(unsigned long long *)(param_1 + 0x310) = 0;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f29);
  func_001057F0(param_1 + 0x410,uVar3,0);
  *(unsigned long long *)(param_1 + 0x430) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x438) = 0xb080808;
  *(unsigned long long *)(param_1 + 0x448) = 0xb780878;
  *(unsigned long long *)(param_1 + 0x440) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x450) =
       (long long)(((iVar6 + 4) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x430) = 0x3f8000008008386b;
  *(unsigned long long *)(param_1 + 0x440) = 0;
  *(unsigned long long *)(param_1 + 0x450) = 0;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f2a);
  func_001057F0(param_1 + 800,uVar3,0);
  *(unsigned long long *)(param_1 + 0x340) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x348) = 0xb080888;
  *(unsigned long long *)(param_1 + 0x358) = 0xb7808f8;
  iVar2 = (int)(((u32)((iVar1 + 0x93) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar6 = iVar2 * 0x10 + -0xe00;
  *(unsigned long long *)(param_1 + 0x350) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x360) =
       (long long)(((iVar2 + 8) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f29);
  func_001057F0(param_1 + 0x460,uVar3,0);
  iVar2 = (iVar2 + 7) * 0x10 + -0xe00;
  *(unsigned long long *)(param_1 + 0x480) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x488) = 0xb080808;
  *(unsigned long long *)(param_1 + 0x498) = 0xb780878;
  *(unsigned long long *)(param_1 + 0x490) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x4a0) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x480) = 0x3f80000080404f26;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f2a);
  func_001057F0(param_1 + 0x3c0,uVar3,0);
  *(unsigned long long *)(param_1 + 0x3e0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 1000) = 0xb080888;
  *(unsigned long long *)(param_1 + 0x3f8) = 0xb7808f8;
  *(unsigned long long *)(param_1 + 0x3f0) = (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x400) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x3e0) = 0x3f80000078404f26;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f2a);
  func_001057F0(param_1 + 0x370,uVar3,0);
  *(unsigned long long *)(param_1 + 0x390) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x398) = 0xb080888;
  *(unsigned long long *)(param_1 + 0x3a8) = 0xb7808f8;
  iVar6 = (int)(((u32)((iVar1 + 0x9f) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar2 = iVar6 * 0x10 + -0xe00;
  *(unsigned long long *)(param_1 + 0x3a0) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x3b0) =
       (long long)(((iVar6 + 8) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f29);
  func_001057F0(param_1 + 0x4b0,uVar3,0);
  *(unsigned long long *)(param_1 + 0x4d0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0x4d8) = 0xb080808;
  *(unsigned long long *)(param_1 + 0x4e8) = 0xb780878;
  iVar8 = 0;
  *(unsigned long long *)(param_1 + 0x4e0) = (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
  *(unsigned long long *)(param_1 + 0x4f0) =
       (long long)(((iVar6 + 7) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
  *(unsigned long long *)(param_1 + 0x4d0) = 0x3f800000803e265c;
  iVar2 = PS2_ADDR(param_1);
  do {
    uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef8);
    func_001057F0((unsigned char *)PS2_PTR(iVar2 + 0x500),uVar3,0);
    iVar8 = iVar8 + 1;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x520) = 0x3f80000080808080;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x528) = 0x9c80788;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x538) = 0xa3807f8;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x530) =
         (long long)((iVar6 * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00007100;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x540) =
         (long long)(((iVar6 + 8) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00007180;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x530) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar2) + 0x540) = 0;
    iVar2 = iVar2 + 0x50;
  } while (iVar8 < 2);
  iVar5 = 0;
  iVar7 = 0x70c0;
  iVar8 = (int)(((u32)((iVar1 + 0xa7) * 0x280) / 0x1e0) * 0x1c0) >> 9;
  iVar2 = 0xc;
  iVar6 = PS2_ADDR(param_1);
  do {
    iVar9 = iVar2;
    uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f41);
    func_001057F0((unsigned char *)PS2_PTR(iVar6 + 0x8c0),uVar3,0);
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x8e0) = 0x3f80000080808080;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x8e8) = 0xc081588;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x8f8) = 0xd081688;
    uVar4 = (unsigned long long)iVar7;
    iVar5 = iVar5 + 1;
    iVar7 = iVar7 + 0xe0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x8f0) =
         uVar4 | (long long)((iVar8 * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00000000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x900) =
         (long long)((iVar9 + 0x10) * 0x10 + 0x7000) |
         (long long)(((iVar8 + 0x12) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffd00000000;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x8e0) = 0x3f80000080808080;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x8f0) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(iVar6) + 0x900) = 0;
    iVar2 = iVar9 + 0xe;
    iVar6 = iVar6 + 0x50;
  } while (iVar5 < 3);
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f40);
  func_001057F0(param_1 + 0xb60,uVar3,0);
  *(unsigned long long *)(param_1 + 0xb80) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0xb88) = 0xc081588;
  *(unsigned long long *)(param_1 + 0xb98) = 0xd081678;
  uVar10 = (unsigned long long)((iVar9 + 0xe) * 0x10 + 0x7000);
  iVar2 = iVar8 * 0x10 + -0xe00;
  iVar6 = (iVar8 + 0x12) * 0x10 + -0xe00;
  uVar4 = (unsigned long long)((iVar9 + 0x1e) * 0x10 + 0x7000);
  *(unsigned long long *)(param_1 + 0xb90) =
       uVar10 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00000000;
  *(unsigned long long *)(param_1 + 0xba0) =
       uVar4 | (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00000000;
  *(unsigned long long *)(param_1 + 0xb80) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0xb90) = 0;
  *(unsigned long long *)(param_1 + 0xba0) = 0;
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f40);
  func_001057F0(param_1 + 0xbd0,uVar3,0);
  *(unsigned long long *)(param_1 + 0xbf0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0xbf8) = 0xc081588;
  *(unsigned long long *)(param_1 + 0xc08) = 0xd081678;
  *(unsigned long long *)(param_1 + 0xc00) =
       uVar10 | (long long)(iVar2 / g_70000154 + 0x8000) << 0x10 | 0xfffd00000000;
  *(unsigned long long *)(param_1 + 0xc10) =
       uVar4 | (long long)(iVar6 / g_70000154 + 0x8000) << 0x10 | 0xfffd00000000;
  *(unsigned long long *)(param_1 + 0xbf0) = 0x3f80000080808080;
  *(unsigned long long *)(param_1 + 0xc00) = 0;
  *(unsigned long long *)(param_1 + 0xc10) = 0;
  func_001050B0(param_1 + 0xc20);
  *(unsigned long long *)(param_1 + 0xc30) = 0x8000000044;
  *(unsigned long long *)(param_1 + 0xc38) = 0x43;
  func_001050B0(param_1 + 0xbb0);
  *(unsigned long long *)(param_1 + 0xbc0) = 0x48;
  *(unsigned long long *)(param_1 + 0xbc8) = 0x43;
  func_0025B4C0(param_1,(int)param_2,0,iVar1);
  return;
}

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* 0x00286CA0, 0x5D4 bytes. */
void func_00286CA0(int param_1, int param_2, int param_3)
{
    u8 auStack_10[15];
    int bVar1;
    int iVar3;
    int uStack_1;
    unsigned long long uVar2;

  
  bVar1 = (*(u8 *)(g_007729C8 + 0x29)) >> 2;
  if ((*(u32 *)(g_007729C8 + 0x0)) != 0) {
    if ((*(u32 *)(g_007729C8 + 0x0)) == 1) {
      (*(u8 *)(g_007729C8 + 0x29)) = (*(u8 *)(g_007729C8 + 0x29)) + 1;
      if ((*(u8 *)(g_007729C8 + 0x29)) < 8) {
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001ABE40((unsigned char *)PS2_PTR(param_1),bVar1 + 0x5e,0xbb,0xbc,0,0x110,0xa0,0x80, param_2, 0);
      }
      else if ((*(u8 *)(g_007729C8 + 0x29)) < 0xc) {
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001ABE40((unsigned char *)PS2_PTR(param_1),bVar1 + 0x5e,0xbb,0xbc,0,0x110,0xa0,0x80, param_2, 0);
        func_001AE550(1.0f,g_007726C8,(short int *)(auStack_10),(unsigned char *)(&uStack_1),0);
        func_002868B0(param_1,(param_3 & 0xff) + 2,(short unsigned int *)(auStack_10),uStack_1,0,param_2);
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_002868B0(param_1,0x5a,(short unsigned int *)(g_007726A0),(*(u8 *)(g_007726B0 + 0x0)),0,param_2);
      }
      else if ((*(u8 *)(g_007729C8 + 0x29)) < 0x18) {
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001ABE40((unsigned char *)PS2_PTR(param_1),bVar1 + 0x5e,0xbb,0xbc,0,0x110,0xa0,0x80, param_2, 0);
        iVar3 = (param_3 & 0xff) + 2;
        func_002868B0(param_1,iVar3,(short unsigned int *)(g_007726C8),(*(u8 *)(g_007726B0 + 0x29)),0,param_2);
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001AE550(1.0f,g_007726DC,(short int *)(auStack_10),(unsigned char *)(&uStack_1),0);
        func_002868B0(param_1,iVar3,(short unsigned int *)(auStack_10),uStack_1,0,param_2);
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001AE550(1.0f,g_007726A0,(short int *)(auStack_10),(unsigned char *)(&uStack_1),0);
        func_002868B0(param_1,0x5a,(short unsigned int *)(auStack_10),uStack_1,0,param_2);
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001AE550(1.0f,g_007726B4,(short int *)(auStack_10),(unsigned char *)(&uStack_1),0);
        func_002868B0(param_1,0x5a,(short unsigned int *)(auStack_10),uStack_1,0,param_2);
      }
      else if ((*(u8 *)(g_007729C8 + 0x29)) < 0x2c) {
        iVar3 = (param_3 & 0xff) + 2;
        func_002868B0(param_1,iVar3,(short unsigned int *)(g_007726C8),(*(u8 *)(g_007726B0 + 0x28)),0,param_2);
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001AE550(1.0f,g_007726DC,(short int *)(auStack_10),(unsigned char *)(&uStack_1),0);
        func_002868B0(param_1,iVar3,(short unsigned int *)(auStack_10),uStack_1,0,param_2);
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001AE550(1.0f,g_007726A0,(short int *)(auStack_10),(unsigned char *)(&uStack_1),0);
        func_002868B0(param_1,0x5a,(short unsigned int *)(auStack_10),uStack_1,0,param_2);
        uVar2 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
        func_001AE550(1.0f,g_007726B4,(short int *)(auStack_10),(unsigned char *)(&uStack_1),0);
        func_002868B0(param_1,0x5a,(short unsigned int *)(auStack_10),uStack_1,0,param_2);
      }
      if ((*(u8 *)(g_007729C8 + 0x29)) == 0x2c) {
        (*(u32 *)(g_007729C8 + 0x0)) = 2;
        func_002868B0(param_1,(param_3 & 0xff) + 2,(short unsigned int *)(g_007726D0),(*(u8 *)(g_007726B0 + 0x29)),0,param_2);
      }
    }
    else if (1 < (*(u32 *)(g_007729C8 + 0x0))) {
      func_002868B0(param_1,(param_3 & 0xff) + 2,(short unsigned int *)(g_007726D0),(*(u8 *)(g_007726B0 + 0x29)),0,param_2);
    }
    if ((*(u8 *)(g_007729C8 + 0x29)) < 2) {
      func_0023AD10(0x237,0,0x2cdc,0x2cdc,0x1000);
    }
    if ((*(u8 *)(g_007729C8 + 0x29)) == 7) {
      func_0023AD10(0x220,0,0x2cdc,0x2cdc,0x1000);
    }
    uVar2 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x10)) = 0x8000000044;
    *(unsigned long long *)PS2_PTR(((int)uVar2 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar2),param_2);
  }
  return;
}

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* 0x0028A580, 0x778 bytes. */
void func_0028A580(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int iVar3;
    u8 * iVar4;
    int iVar5;
    int iVar6;
    int iVar8;
    unsigned long long uVar1;
    unsigned long long uVar10;
    unsigned long long uVar2;
    unsigned long long uVar7;
    unsigned long long uVar9;

  
  uVar1 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7d);
  uVar1 = PS2_ADDR(func_00105860(uVar1,0));
  uVar2 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7d);
  iVar4 = (u8 *)PS2_PTR((int)uVar1);
  *(unsigned long long *)(iVar4 + 0x18) = uVar2;
  *(unsigned long long *)(iVar4 + 0x20) = 0x3f80000080808080;
  *(unsigned long long *)(iVar4 + 0x28) = 0x3080c88;
  iVar6 = (int)param_4;
  *(unsigned long long *)(iVar4 + 0x38) = 0x4780df8;
  iVar3 = (((iVar6 + -4) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x1ff;
  }
  iVar8 = (int)param_3;
  *(unsigned long long *)(iVar4 + 0x30) =
       (long long)((iVar8 + -2) * 0x10 + 0x7000) |
       (long long)(((iVar3 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  iVar3 = (((iVar6 + 0x14) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x1ff;
  }
  *(unsigned long long *)(iVar4 + 0x40) =
       (long long)((iVar8 + 0x16) * 0x10 + 0x7000) |
       (long long)(((iVar3 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  *(unsigned long long *)(iVar4 + 0x20) = 0x3f80000080808080;
  func_00105900((unsigned char *)PS2_PTR(uVar1),param_5);
  if (param_2 == 3) {
    func_002C5930(param_1,3,param_3,param_4,0,0x80,param_5, 0x14, 0x14);
    uVar1 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x48;
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar1),param_5);
    func_002C5930(param_1,3,param_3,param_4,0,param_6,param_5, 0x14, 0x14);
    uVar1 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x8000000044;
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar1),param_5);
  }
  else if (param_2 == 7) {
    func_002C5930(param_1,0,param_3,param_4,0,0x80,param_5, 0x14, 0x14);
    uVar1 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x48;
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar1),param_5);
    func_002C5930(param_1,0,param_3,param_4,0,param_6,param_5, 0x14, 0x14);
    uVar1 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x8000000044;
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar1),param_5);
  }
  else if (param_2 == 4) {
    func_002C5930(param_1,1,param_3,param_4,0,0x80,param_5, 0x14, 0x14);
    uVar1 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x48;
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar1),param_5);
    func_002C5930(param_1,1,param_3,param_4,0,param_6,param_5, 0x14, 0x14);
    uVar1 = PS2_ADDR(func_001050F0());
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x8000000044;
    *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
    func_00105230((unsigned char *)PS2_PTR(uVar1),param_5);
  }
  uVar1 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7c);
  uVar1 = PS2_ADDR(func_00105860(uVar1,0));
  uVar2 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7c);
  iVar4 = (u8 *)PS2_PTR((int)uVar1);
  *(unsigned long long *)(iVar4 + 0x18) = uVar2;
  uVar10 = (long long)(int)(u32)param_6 << 0x18 | 0x3f80000000808080;
  *(unsigned long long *)(iVar4 + 0x20) = uVar10;
  *(unsigned long long *)(iVar4 + 0x28) = 0x3080e08;
  *(unsigned long long *)(iVar4 + 0x38) = 0x3f80ff8;
  iVar3 = (((iVar6 + 0xb) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x1ff;
  }
  iVar5 = (iVar3 >> 9) * 0x10 + -0xe00;
  uVar9 = (unsigned long long)((iVar8 + -8) * 0x10 + 0x7000);
  *(unsigned long long *)(iVar4 + 0x30) = uVar9 | (long long)(iVar5 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  iVar3 = (((iVar6 + 0x1b) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x1ff;
  }
  iVar6 = (int)param_5;
  iVar3 = (iVar3 >> 9) * 0x10 + -0xe00;
  uVar7 = (unsigned long long)((iVar8 + 0x18) * 0x10 + 0x7000);
  *(unsigned long long *)(iVar4 + 0x40) = uVar7 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  *(unsigned long long *)(iVar4 + 0x20) = 0x3f80000080808080;
  func_00105900((unsigned char *)PS2_PTR(uVar1),iVar6 + 1);
  uVar1 = PS2_ADDR(func_001050F0());
  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x48;
  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
  func_00105230((unsigned char *)PS2_PTR(uVar1),iVar6 + 1);
  uVar1 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7c);
  uVar1 = PS2_ADDR(func_00105860(uVar1,0));
  uVar2 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7c);
  iVar4 = (u8 *)PS2_PTR((int)uVar1);
  *(unsigned long long *)(iVar4 + 0x18) = uVar2;
  *(unsigned long long *)(iVar4 + 0x20) = uVar10;
  *(unsigned long long *)(iVar4 + 0x28) = 0x3080e08;
  *(unsigned long long *)(iVar4 + 0x38) = 0x3f80ff8;
  *(unsigned long long *)(iVar4 + 0x30) = uVar9 | (long long)(iVar5 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  *(unsigned long long *)(iVar4 + 0x40) = uVar7 | (long long)(iVar3 / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  *(unsigned long long *)(iVar4 + 0x20) = (unsigned long long)param_6 << 0x18 | 0x3f80000000808080;
  func_00105900((unsigned char *)PS2_PTR(uVar1),iVar6 + 1);
  uVar1 = PS2_ADDR(func_001050F0());
  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x10)) = 0x8000000044;
  *(unsigned long long *)PS2_PTR(((int)uVar1 + 0x18)) = 0x43;
  func_00105230((unsigned char *)PS2_PTR(uVar1),iVar6 + 1);
  return;
}

/* 0x0028AD00, 0x4C0 bytes. */
void func_0028AD00(int param_1, int param_2, int param_3, int param_4)
{
    int iStack_30;
    int iStack_40;
    int iVar4;
    int iVar6;
    int iVar7;
    u8 * pbVar5;
    u32 uVar1;
    int uVar2;
    unsigned long long uVar3;

  
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f06);
  func_00105860(uVar3,0);
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3f05);
  func_00105860(uVar3,0);
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ef9);
  func_00105860(uVar3,0);
  if (param_2 < 4) {
    iVar4 = 0;
    iStack_40 = 8;
    iVar6 = 0x10;
    iStack_30 = 6;
  }
  else {
    iVar4 = 4;
    iVar6 = 8;
    iStack_40 = 3;
    iStack_30 = 4;
  }
  iVar4 = iVar4 * 0x10;
  iVar7 = 0;
  pbVar5 = (g_00440638 + 0x0);
  do {
    if (*pbVar5 <= param_2) {
      func_002918B0(iVar6 + *(int *)((g_00411160 + 0x0) + iVar4) + iVar7 * *(int *)((g_00411160 + 0x8) + iVar4)
                   ,*(int *)((g_00411160 + 0x4) + iVar4) + 2,0x18,0x10,param_1,0x80);
    }
    iVar7 = iVar7 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar7 < 0xb);
  iVar6 = 0;
  pbVar5 = (g_00440638 + 0x10);
  do {
    if (*pbVar5 <= param_2) {
      func_00291CF0(iStack_40 +
                   *(int *)((g_00411160 + 0x0) + iVar4) + iVar6 * *(int *)((g_00411160 + 0x8) + iVar4),
                   iStack_30 + *(int *)((g_00411160 + 0x4) + iVar4),0x20,0x20,param_1,0x80);
    }
    iVar6 = iVar6 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar6 < 7);
  uVar2 = func_002C5AE0(g_00772688);
  iVar6 = *(int *)((g_00411160 + 0x0) + iVar4);
  uVar1 = *(u32 *)((g_00411160 + 0x4) + iVar4);
  func_002C5930(param_4,0,iVar6,uVar1,0,0x80,param_1, 0x14, 0x14);
  iVar7 = 0;
  pbVar5 = (g_00440638 + 0x0);
  do {
    if (param_3 < *pbVar5) {
      if (param_2 < *pbVar5) break;
      iVar6 = iVar6 + *(int *)((g_00411160 + 0x8) + iVar4);
      func_0028A580(param_4,7,iVar6,uVar1,param_1,uVar2);
    }
    else {
      iVar6 = iVar6 + *(int *)((g_00411160 + 0x8) + iVar4);
      func_002C5930(param_4,0,iVar6,uVar1,0,0x80,param_1, 0x14, 0x14);
    }
    iVar7 = iVar7 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar7 < 0xb);
  iVar6 = *(int *)((g_00411160 + 0x10) + iVar4);
  uVar1 = *(u32 *)((g_00411160 + 0x14) + iVar4);
  func_002C5930(param_4,1,iVar6,uVar1,0,0x80,param_1, 0x14, 0x14);
  iVar7 = 0;
  pbVar5 = (g_00440638 + 0x10);
  do {
    if (param_3 < *pbVar5) {
      if (param_2 < *pbVar5) break;
      iVar6 = iVar6 + *(int *)((g_00411160 + 0x18) + iVar4);
      func_0028A580(param_4,4,iVar6,uVar1,param_1,uVar2);
    }
    else {
      iVar6 = iVar6 + *(int *)((g_00411160 + 0x18) + iVar4);
      func_002C5930(param_4,1,iVar6,uVar1,0,0x80,param_1, 0x14, 0x14);
    }
    iVar7 = iVar7 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar7 < 7);
  iVar6 = *(int *)((g_00411160 + 0x10) + iVar4);
  func_002C5930(param_4,3,iVar6,*(u32 *)((g_00411160 + 0x24) + iVar4),0,0x80,param_1, 0x14, 0x14);
  func_002C5930(param_4,0,iVar6 + 0x16,*(u32 *)((g_00411160 + 0x24) + iVar4),0,0x80,param_1, 0x14, 0x14);
  func_002C5930(param_4,3,iVar6,*(u32 *)((g_00411160 + 0x34) + iVar4),0,0x80,param_1, 0x14, 0x14);
  func_002C5930(param_4,1,iVar6 + 0x16,*(u32 *)((g_00411160 + 0x34) + iVar4),0,0x80,param_1, 0x14, 0x14);
  return;
}

/* 0x0028B1D0, 0x554 bytes. */
void func_0028B1D0(int param_1, int param_2, int param_3, int param_4)
{
    int iVar1;
    int iVar4;
    int iVar7;
    int iVar8;
    u8 * pbVar5;
    int * piVar3;
    int * piVar6;
    int uVar2;

  
  uVar2 = func_002C5AE0(g_00772688);
  param_2 = param_2 & 0xff;
  iVar4 = 0;
  piVar3 = (int *)((g_00440670 + 0x0));
  do {
    if (*piVar3 <= (int)param_2) {
      func_002918B0((*(u32 *)(g_004111E0 + 0x0)) + iVar4 * (*(u32 *)(g_004111E0 + 0x8)) + 0x10,(*(u32 *)(g_004111E0 + 0x4)) + 2,0x18,0x10,param_1,
                   0x80);
    }
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar4 < 7);
  iVar4 = 0;
  pbVar5 = (g_00440670 + 0x20);
  do {
    if (*pbVar5 <= param_2) {
      func_00291CF0((*(u32 *)(g_004111E0 + 0x0)) + iVar4 * (*(u32 *)(g_004111E0 + 0x8)) + 8,(*(u32 *)(g_004111E0 + 0x4)) + 6,0x20,0x20,param_1,0x80);
    }
    iVar4 = iVar4 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar4 < 3);
  iVar4 = 0;
  piVar3 = (int *)((g_00440670 + 0x30));
  do {
    iVar7 = 0;
    piVar6 = piVar3;
    do {
      if (*piVar6 <= (int)param_2) {
        func_00291AD0((*(u32 *)(g_004111E0 + 0x10)) + iVar4 * (*(u32 *)(g_004111E0 + 0x18)) + 2,(*(u32 *)(g_004111E0 + 0x14)) + iVar7 * (*(u32 *)(g_004111E0 + 0x1C)) + 8
                     ,0x10,0x18,param_1,0x80);
      }
      iVar1 = (*(u32 *)(g_004111E0 + 0x4));
      iVar8 = (*(u32 *)(g_004111E0 + 0x0));
      iVar7 = iVar7 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar7 < 2);
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 2;
  } while (iVar4 < 4);
  func_002C5930(param_4,0,(*(u32 *)(g_004111E0 + 0x0)),(*(u32 *)(g_004111E0 + 0x4)),0,0x80,param_1, 0x14, 0x14);
  param_3 = param_3 & 0xff;
  iVar4 = 0;
  piVar3 = (int *)((g_00440670 + 0x0));
  do {
    iVar7 = (*(u32 *)(g_004111E0 + 0x8));
    if ((int)param_3 < *piVar3) {
      if ((int)param_2 < *piVar3) break;
      func_0028A580(param_4,7,iVar8 + (*(u32 *)(g_004111E0 + 0x8)),iVar1,param_1,uVar2);
    }
    else {
      func_002C5930(param_4,0,iVar8 + (*(u32 *)(g_004111E0 + 0x8)),iVar1,0,0x80,param_1, 0x14, 0x14);
    }
    iVar8 = iVar8 + iVar7;
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar4 < 7);
  iVar7 = (*(u32 *)(g_004111E0 + 0x14));
  iVar4 = (*(u32 *)(g_004111E0 + 0x10));
  func_002C5930(param_4,1,(*(u32 *)(g_004111E0 + 0x10)),(*(u32 *)(g_004111E0 + 0x14)),0,0x80,param_1, 0x14, 0x14);
  iVar8 = 0;
  pbVar5 = (g_00440670 + 0x20);
  do {
    iVar1 = (*(u32 *)(g_004111E0 + 0x18));
    if (param_3 < *pbVar5) {
      if (param_2 < *pbVar5) break;
      func_0028A580(param_4,4,iVar4 + (*(u32 *)(g_004111E0 + 0x18)),iVar7,param_1,uVar2);
    }
    else {
      func_002C5930(param_4,1,iVar4 + (*(u32 *)(g_004111E0 + 0x18)),iVar7,0,0x80,param_1, 0x14, 0x14);
    }
    iVar4 = iVar4 + iVar1;
    iVar8 = iVar8 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar8 < 3);
  iVar7 = 0;
  piVar3 = (int *)((g_00440670 + 0x30));
  iVar4 = (*(u32 *)(g_004111E0 + 0x14)) + (*(u32 *)(g_004111E0 + 0x1C));
  do {
    iVar8 = 0;
    piVar6 = piVar3;
    do {
      if ((int)param_3 < *piVar6) {
        if ((int)param_2 < *piVar6) break;
        func_0028A580(param_4,4,(*(u32 *)(g_004111E0 + 0x10)) + iVar7 * (*(u32 *)(g_004111E0 + 0x18)),iVar4 + iVar8 * (*(u32 *)(g_004111E0 + 0x1C)),
                     param_1,uVar2);
      }
      else {
        func_002C5930(param_4,1,(*(u32 *)(g_004111E0 + 0x10)) + iVar7 * (*(u32 *)(g_004111E0 + 0x18)),iVar4 + iVar8 * (*(u32 *)(g_004111E0 + 0x1C)),0,
                     0x80,param_1, 0x14, 0x14);
      }
      iVar8 = iVar8 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar8 < 2);
    iVar8 = (*(u32 *)(g_004111E0 + 0x20));
    iVar7 = iVar7 + 1;
    piVar3 = piVar3 + 2;
    if (3 < iVar7) {
      func_002C5930(param_4,3,(*(u32 *)(g_004111E0 + 0x20)),(*(u32 *)(g_004111E0 + 0x24)),0,0x80,param_1, 0x14, 0x14);
      func_002C5930(param_4,0,iVar8 + 0x16,(*(u32 *)(g_004111E0 + 0x24)),0,0x80,param_1, 0x14, 0x14);
      func_002C5930(param_4,3,iVar8,(*(u32 *)(g_004111E0 + 0x34)),0,0x80,param_1, 0x14, 0x14);
      func_002C5930(param_4,1,iVar8 + 0x16,(*(u32 *)(g_004111E0 + 0x34)),0,0x80,param_1, 0x14, 0x14);
      return;
    }
  } while( true );
}

/* 0x0028B730, 0xBD8 bytes. */
void func_0028B730(int param_1, int param_2, int param_3, int param_4)
{
    int iVar1;
    int iVar10;
    int iVar11;
    int iVar3;
    int iVar6;
    u8 * iVar8;
    int iVar9;
    u8 * pbVar7;
    int uVar2;
    unsigned long long uVar4;
    unsigned long long uVar5;

  
  iVar9 = 0;
  pbVar7 = (g_00440650 + 0x0);
  do {
    if (*pbVar7 <= param_2) {
      func_002918B0((*(u32 *)(g_00411220 + 0x0)) + iVar9 * (*(u32 *)(g_00411220 + 0x8)) + 0x10,(*(u32 *)(g_00411220 + 0x4)) + 2,0x18,0x10,param_1,
                   0x80);
    }
    iVar9 = iVar9 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar9 < 7);
  iVar9 = 0;
  pbVar7 = (g_00440650 + 0x8);
  do {
    if (*pbVar7 <= param_2) {
      func_00291CF0((*(u32 *)(g_00411220 + 0x0)) + iVar9 * (*(u32 *)(g_00411220 + 0x8)) + 8,(*(u32 *)(g_00411220 + 0x4)) + 6,0x20,0x20,param_1,0x80);
    }
    iVar9 = iVar9 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar9 < 3);
  iVar9 = 0;
  pbVar7 = (g_00440650 + 0x10);
  do {
    if (*pbVar7 <= param_2) {
      func_00291AD0((*(u32 *)(g_00411220 + 0x10)) + iVar9 * (*(u32 *)(g_00411220 + 0x18)) + 2,(*(u32 *)(g_00411220 + 0x14)) + 8,0x10,0x18,param_1,0x80);
    }
    iVar9 = iVar9 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar9 < 4);
  iVar9 = 0;
  pbVar7 = (g_00440650 + 0x18);
  do {
    if (*pbVar7 <= param_2) {
      func_002918B0((*(u32 *)(g_00411220 + 0x20)) + 0x26 + iVar9 * (*(u32 *)(g_00411220 + 0x28)),(*(u32 *)(g_00411220 + 0x24)) + 2,0x18,0x10,param_1,
                   0x80);
      func_002918B0((*(u32 *)(g_00411220 + 0x30)) + 0x26 + iVar9 * (*(u32 *)(g_00411220 + 0x38)),(*(u32 *)(g_00411220 + 0x34)) + 2,0x18,0x10,param_1,
                   0x80);
    }
    iVar9 = iVar9 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar9 < 2);
  uVar2 = func_002C5AE0(g_00772688);
  iVar11 = (*(u32 *)(g_00411220 + 0x4));
  iVar9 = (*(u32 *)(g_00411220 + 0x0));
  func_002C5930(param_4,0,(*(u32 *)(g_00411220 + 0x0)),(*(u32 *)(g_00411220 + 0x4)),0,0x80,param_1, 0x14, 0x14);
  iVar10 = 0;
  pbVar7 = (g_00440650 + 0x0);
  do {
    iVar1 = (*(u32 *)(g_00411220 + 0x8));
    if (param_3 < *pbVar7) {
      if (param_2 < *pbVar7) break;
      func_0028A580(param_4,7,iVar9 + (*(u32 *)(g_00411220 + 0x8)),iVar11,param_1,uVar2);
    }
    else {
      func_002C5930(param_4,0,iVar9 + (*(u32 *)(g_00411220 + 0x8)),iVar11,0,0x80,param_1, 0x14, 0x14);
    }
    iVar9 = iVar9 + iVar1;
    iVar10 = iVar10 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar10 < 7);
  iVar11 = (*(u32 *)(g_00411220 + 0x14));
  iVar9 = (*(u32 *)(g_00411220 + 0x10));
  func_002C5930(param_4,1,(*(u32 *)(g_00411220 + 0x10)),(*(u32 *)(g_00411220 + 0x14)),0,0x80,param_1, 0x14, 0x14);
  iVar10 = 0;
  pbVar7 = (g_00440650 + 0x8);
  do {
    iVar1 = (*(u32 *)(g_00411220 + 0x18));
    if (param_3 < *pbVar7) {
      if (param_2 < *pbVar7) break;
      func_0028A580(param_4,4,iVar9 + (*(u32 *)(g_00411220 + 0x18)),iVar11,param_1,uVar2);
    }
    else {
      func_002C5930(param_4,1,iVar9 + (*(u32 *)(g_00411220 + 0x18)),iVar11,0,0x80,param_1, 0x14, 0x14);
    }
    iVar9 = iVar9 + iVar1;
    iVar10 = iVar10 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar10 < 3);
  iVar9 = 0;
  pbVar7 = (g_00440650 + 0x10);
  iVar11 = (*(u32 *)(g_00411220 + 0x14)) + (*(u32 *)(g_00411220 + 0x1C));
  do {
    if (param_3 < *pbVar7) {
      if (param_2 < *pbVar7) break;
      func_0028A580(param_4,4,(*(u32 *)(g_00411220 + 0x10)) + iVar9 * (*(u32 *)(g_00411220 + 0x18)),iVar11,param_1,uVar2);
    }
    else {
      func_002C5930(param_4,1,(*(u32 *)(g_00411220 + 0x10)) + iVar9 * (*(u32 *)(g_00411220 + 0x18)),iVar11,0,0x80,param_1, 0x14, 0x14);
    }
    iVar9 = iVar9 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar9 < 4);
  iVar9 = (*(u32 *)(g_00411220 + 0x10));
  func_002C5930(param_4,3,(*(u32 *)(g_00411220 + 0x10)),(*(u32 *)(g_00411220 + 0x24)),0,0x80,param_1, 0x14, 0x14);
  func_002C5930(param_4,0,iVar9 + 0x16,(*(u32 *)(g_00411220 + 0x24)),0,0x80,param_1, 0x14, 0x14);
  func_002C5930(param_4,3,iVar9,(*(u32 *)(g_00411220 + 0x34)),0,0x80,param_1, 0x14, 0x14);
  func_002C5930(param_4,1,iVar9 + 0x16,(*(u32 *)(g_00411220 + 0x34)),0,0x80,param_1, 0x14, 0x14);
  iVar11 = 0;
  pbVar7 = (g_00440650 + 0x18);
  do {
    if (param_3 < *pbVar7) {
      if (*pbVar7 <= param_2) {
        iVar9 = iVar9 + (*(u32 *)(g_00411220 + 0x28));
        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7d);
        uVar4 = PS2_ADDR(func_00105860(uVar4,0));
        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7d);
        iVar8 = (u8 *)PS2_PTR((int)uVar4);
        *(unsigned long long *)(iVar8 + 0x18) = uVar5;
        iVar1 = (*(u32 *)(g_00411220 + 0x24));
        iVar10 = (*(u32 *)(g_00411220 + 0x24)) + -2;
        *(unsigned long long *)(iVar8 + 0x20) = 0x3f80000080808080;
        *(unsigned long long *)(iVar8 + 0x28) = 0x3080c88;
        *(unsigned long long *)(iVar8 + 0x38) = 0x4780df8;
        iVar6 = (iVar9 + -2) * 0x10 + 0x7000;
        iVar10 = ((iVar10 * 0x280) / 0x1e0) * 0x1c0;
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0x1ff;
        }
        iVar3 = (iVar9 + 0x16) * 0x10 + 0x7000;
        *(unsigned long long *)(iVar8 + 0x30) =
             (long long)iVar6 | (long long)(((iVar10 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |
             0xfffe00000000;
        iVar10 = (((iVar1 + 0x16) * 0x280) / 0x1e0) * 0x1c0;
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0x1ff;
        }
        *(unsigned long long *)(iVar8 + 0x40) =
             (long long)iVar3 | (long long)(((iVar10 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |
             0xfffe00000000;
        *(unsigned long long *)(iVar8 + 0x20) = 0x3f80000080808080;
        func_00105900((unsigned char *)PS2_PTR(uVar4),param_1);
        func_002C5930(param_4,3,iVar9,(*(u32 *)(g_00411220 + 0x24)),0,0x80,param_1, 0x14, 0x14);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_1);
        func_002C5930(param_4,3,iVar9,(*(u32 *)(g_00411220 + 0x24)),0,uVar2,param_1, 0x14, 0x14);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x8000000044;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_1);
        func_0028A580(param_4,7,iVar9 + 0x16,(*(u32 *)(g_00411220 + 0x24)),param_1,uVar2);
        uVar4 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7d);
        uVar4 = PS2_ADDR(func_00105860(uVar4,0));
        uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f7d);
        iVar8 = (u8 *)PS2_PTR((int)uVar4);
        *(unsigned long long *)(iVar8 + 0x18) = uVar5;
        iVar1 = (*(u32 *)(g_00411220 + 0x34));
        iVar10 = (*(u32 *)(g_00411220 + 0x34)) + -1;
        *(unsigned long long *)(iVar8 + 0x20) = 0x3f80000080808080;
        *(unsigned long long *)(iVar8 + 0x28) = 0x3080c88;
        *(unsigned long long *)(iVar8 + 0x38) = 0x4780df8;
        iVar10 = ((iVar10 * 0x280) / 0x1e0) * 0x1c0;
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0x1ff;
        }
        *(unsigned long long *)(iVar8 + 0x30) =
             (long long)iVar6 | (long long)(((iVar10 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |
             0xfffe00000000;
        iVar10 = (((iVar1 + 0x17) * 0x280) / 0x1e0) * 0x1c0;
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0x1ff;
        }
        *(unsigned long long *)(iVar8 + 0x40) =
             (long long)iVar3 | (long long)(((iVar10 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |
             0xfffe00000000;
        *(unsigned long long *)(iVar8 + 0x20) = 0x3f80000080808080;
        func_00105900((unsigned char *)PS2_PTR(uVar4),param_1);
        func_002C5930(param_4,3,iVar9,(*(u32 *)(g_00411220 + 0x34)),0,0x80,param_1, 0x14, 0x14);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x48;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_1);
        func_002C5930(param_4,3,iVar9,(*(u32 *)(g_00411220 + 0x34)),0,uVar2,param_1, 0x14, 0x14);
        uVar4 = PS2_ADDR(func_001050F0());
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x10)) = 0x8000000044;
        *(unsigned long long *)PS2_PTR(((int)uVar4 + 0x18)) = 0x43;
        func_00105230((unsigned char *)PS2_PTR(uVar4),param_1);
        func_0028A580(param_4,4,iVar9 + 0x16,(*(u32 *)(g_00411220 + 0x34)),param_1,uVar2);
      }
    }
    else {
      iVar9 = iVar9 + (*(u32 *)(g_00411220 + 0x28));
      func_002C5930(param_4,3,iVar9,(*(u32 *)(g_00411220 + 0x24)),0,0x80,param_1, 0x14, 0x14);
      func_002C5930(param_4,0,iVar9 + 0x16,(*(u32 *)(g_00411220 + 0x24)),0,0x80,param_1, 0x14, 0x14);
      func_002C5930(param_4,3,iVar9,(*(u32 *)(g_00411220 + 0x34)),0,0x80,param_1, 0x14, 0x14);
      func_002C5930(param_4,1,iVar9 + 0x16,(*(u32 *)(g_00411220 + 0x34)),0,0x80,param_1, 0x14, 0x14);
    }
    iVar11 = iVar11 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar11 < 2);
  return;
}

/* MISSING ['0x411820', '0x411824', '0x411828', '0x41182c', '0x411830', '0x411834', '0x411838', '0x41183c', '0x411840', '0x411844', '0x411848', '0x41184c', '0x411850', '0x411854', '0x411858', '0x41185c'] */

/* 0x00295C70, 0x6CC bytes. */
void func_00295C70(int param_1, int param_2, int param_3, int param_4)
{
    u8 auStack_20[32];
    int iVar11;
    int iVar12;
    int iVar5;
    int iVar7;
    int iVar8;
    long long lVar10;
    int * piVar6;
    u16 * puVar4;
    int uVar1;
    u32 uVar13;
    int uVar2;
    int uVar3;
    unsigned long long uVar9;

  
  piVar6 = (int *)func_0035DD10(param_1);
  puVar4 = ((u16 *)PS2_PTR(*(ps2ptr *)PS2_PTR((*piVar6 + 8))));
  iVar5 = *(int *)PS2_PTR((param_1 * 0x48 + 0x669de8));
  func_002C7310(param_2,param_3,0,0xf0,0xe2,0x80,param_4);
  uVar1 = *(u8 *)(puVar4 + 3);
  iVar11 = (int)param_2;
  iVar12 = (int)param_3;
  uVar9 = PS2_ADDR(func_001A93A0(iVar11 + 0x10,iVar12 + 8,0,0x3c,0x44,0x80,0,1));
  func_001A9B30((unsigned char *)PS2_PTR(uVar9),uVar1,1);
  func_001AA2C0((unsigned char *)PS2_PTR(uVar9),0);
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;
  uVar9 = PS2_ADDR(func_0019B170((char *)(auStack_20),*puVar4,puVar4[1]));
  func_00146B40((const unsigned char *)PS2_PTR(uVar9),iVar11 + 0x50,iVar12 + 0x16,0x98,0x14,param_4,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  uVar9 = func_002F5890(iVar5);
  uVar9 = func_0030AAD0(uVar9);
  func_003B4FE0(uVar9,iVar11 + 0x50,iVar12 + 0x2c,0,param_4);
  uVar9 = func_002F4660(iVar5);
  func_003B5070(uVar9,iVar11 + 0x68,iVar12 + 0x2c,0,param_4);
  lVar10 = func_0036D3B0(iVar5);
  if (lVar10 == 0) {
    lVar10 = func_0036D400(iVar5);
    if (lVar10 != 0) {
      func_003B5240(iVar11 + 0x80,iVar12 + 0x2c,0,param_4);
    }
  }
  else {
    func_003B51E0(iVar11 + 0x80,iVar12 + 0x2c,0,param_4);
  }
  lVar10 = func_002F59A0(iVar5);
  if (lVar10 != 0) {
    func_003B52A0(iVar11 + 0x98,iVar12 + 0x2c,0,param_4);
  }
  func_002D67E0(9,iVar11 + 0x10,iVar12 + 0x4e,0,param_4,0x80);
  iVar7 = func_002F41E0(iVar5);
  func_001204B0(auStack_20,PS2_PTR(0x440be0),iVar7 + 1);
  func_002C4F40(14.0f,(char *)(auStack_20),iVar11 + 0x50,iVar12 + 0x4f,param_4,0,6);
  func_003B55A0(iVar11 + 0x10,iVar12 + 0x60,0,param_4);
  iVar7 = (int)PS2_ADDR((piVar6 + -0x1a8756)) / 0x68;
  iVar8 = PS2_ADDR(func_00338410(iVar7));
  uVar2 = *(u16 *)((u8 *)PS2_PTR(iVar8) + 0x1c);
  iVar8 = PS2_ADDR(func_00338410(iVar7));
  func_001204B0(auStack_20,PS2_PTR(0x440be8),*(u16 *)((u8 *)PS2_PTR(iVar8) + 0x1a),uVar2);
  func_002C4F40(14.0f,(char *)(auStack_20),iVar11 + 0x50,iVar12 + 0x61,param_4,0,6);
  iVar8 = PS2_ADDR(func_00338410(iVar7));
  uVar3 = *(u16 *)((u8 *)PS2_PTR(iVar8) + 0x1c);
  iVar7 = PS2_ADDR(func_00338410(iVar7));
  func_001A85D0((float)*(u16 *)((u8 *)PS2_PTR(iVar7) + 0x1a) / (float)uVar3,0,1.0f,iVar11 + 0x50,
               iVar12 + 0x71,0,2,0,0x5c,param_4);
  func_002D67E0(0,iVar11 + 0x10,iVar12 + 0x82,0,param_4,0x80);
  uVar13 = func_002CA730(iVar5,0);
  func_001A85D0(uVar13,0,1.0f,iVar11 + 0x50,iVar12 + 0x84,0,6,0,0x5c,param_4);
  uVar9 = func_001A2070(iVar5);
  func_001204B0(auStack_20,PS2_PTR(0x440bf0),uVar9);
  func_002C4F40(14.0f,(char *)(auStack_20),iVar11 + 0xb4,iVar12 + 0x81,param_4,0,6);
  func_002D67E0(1,iVar11 + 0x10,iVar12 + 0x94,0,param_4,0x80);
  uVar13 = func_002CA730(iVar5,1);
  func_001A85D0(uVar13,0,1.0f,iVar11 + 0x50,iVar12 + 0x96,0,7,0,0x5c,param_4);
  uVar9 = func_001A2120(iVar5);
  func_001204B0(auStack_20,PS2_PTR(0x440bf0),uVar9);
  func_002C4F40(14.0f,(char *)(auStack_20),iVar11 + 0xb4,iVar12 + 0x93,param_4,0,6);
  func_002D67E0(2,iVar11 + 0x10,iVar12 + 0xa6,0,param_4,0x80);
  uVar13 = func_002CA730(iVar5,2);
  func_001A85D0(uVar13,0,1.0f,iVar11 + 0x50,iVar12 + 0xa8,0,8,0,0x5c,param_4);
  uVar9 = func_001A21D0(iVar5);
  func_001204B0(auStack_20,PS2_PTR(0x440bf0),uVar9);
  func_002C4F40(14.0f,(char *)(auStack_20),iVar11 + 0xb4,iVar12 + 0xa5,param_4,0,6);
  func_002D67E0(3,iVar11 + 0x10,iVar12 + 0xb8,0,param_4,0x80);
  uVar13 = func_002CA730(iVar5,3);
  func_001A85D0(uVar13,0,1.0f,iVar11 + 0x50,iVar12 + 0xba,0,9,0,0x5c,param_4);
  uVar9 = func_001A2270(iVar5);
  func_001204B0(auStack_20,PS2_PTR(0x440bf0),uVar9);
  func_002C4F40(14.0f,(char *)(auStack_20),iVar11 + 0xb4,iVar12 + 0xb7,param_4,0,6);
  func_003B5620(iVar11 + 0x10,iVar12 + 0xca,0,param_4);
  if (iVar5 < 0x1c) {
    iVar7 = 0;
    lVar10 = func_00328A60(iVar5);
    if (-1 < lVar10) {
      iVar11 = iVar11 + 0x50;
      do {
        iVar8 = func_00328B00(iVar5);
        func_003B56E0(iVar7,iVar7 == iVar8,iVar11,iVar12 + 200,0,param_4);
        iVar11 = iVar11 + 0x18;
        iVar7 = iVar7 + 1;
        iVar8 = func_00328A60(iVar5);
      } while (iVar7 <= iVar8);
    }
  }
  return;
}

/* 0x002966E0, 0x244 bytes. */
void func_002966E0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9)
{
    u8 auStack_120[256];
    u32 auStack_20[6];
    u32 auStack_8[2];
    int iVar3;
    u32 * puVar1;
    u32 * puVar2;

  
  auStack_20[0] = (*(u32 *)(g_00411890 + 0x0));
  auStack_8[0] = g_0045CE38;
  auStack_20[1] = (*(u32 *)(g_00411890 + 0x4));
  auStack_20[2] = (*(u32 *)(g_00411890 + 0x8));
  auStack_8[1] = g_0045CE3C;
  auStack_20[3] = (*(u32 *)(g_00411890 + 0xC));
  func_002C7310(param_2,param_3,param_4,param_5,param_6,param_8, param_7);
  if (param_9 == 0) {
    iVar3 = 0;
    puVar2 = auStack_20;
    puVar1 = auStack_8;
    do {
      func_002D67E0(*puVar1,*puVar2,puVar2[1],0,param_7,0x80);
      iVar3 = iVar3 + 1;
      puVar2 = puVar2 + 2;
      puVar1 = puVar1 + 1;
    } while (iVar3 < 2);
    func_00147160((const unsigned char *)PS2_PTR(*(u32 *)(param_1 + 0x1b0)),auStack_120,0x140,0,0);
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    func_00146270(auStack_120,(int)param_2 + 0x70,(int)param_3 + 8,param_7,0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    func_00147160((const unsigned char *)PS2_PTR(*(u32 *)(param_1 + 0x1b4)),auStack_120,0x140,0,0);
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    func_00146270(auStack_120,(int)param_2 + 0x70,(int)param_3 + 0x34,param_7,0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  }
  return;
}
/* MISSING ['0x411890', '0x411894', '0x411898', '0x41189c'] */

/* 0x0029A1C0, 0x380 bytes. */
void func_0029A1C0(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11)
{
    int bVar1;
    int iVar2;
    int iVar4;
    int iVar6;
    int iVar7;
    unsigned long long uVar3;
    unsigned long long uVar5;

  
  if (param_10 == 0) {
    param_6 = func_0029A170(param_5,param_6);
  }
  if (param_11 == 0) {
    uVar3 = 0xb8;
  }
  else {
    uVar3 = 0xa2;
  }
  func_002C7310(param_1,param_2,param_3,uVar3,(int)param_6 * 0x18 + 0x22,0x80,param_4);
  uVar3 = func_00106C90((*(unsigned long long *)(g_0068F0F8 + 0x0)),0x3f6d);
  uVar3 = PS2_ADDR(func_00105860(uVar3,0));
  iVar4 = (int)uVar3;
  *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x20) = 0x3f80000080808080;
  *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x28) = 0x1d880008;
  iVar6 = (int)param_2;
  *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x38) = 0x1f080608;
  iVar2 = (((iVar6 + 2) * 0x280) / 0x1e0) * 0x1c0;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1ff;
  }
  iVar7 = (int)param_1;
  *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x30) =
       (long long)((iVar7 + 0x10) * 0x10 + 0x7000) |
       (long long)(((iVar2 >> 9) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 | 0xfffe00000000;
  *(unsigned long long *)((u8 *)PS2_PTR(iVar4) + 0x40) =
       (long long)((iVar7 + 0x70) * 0x10 + 0x7000) |
       (long long)((((iVar2 >> 9) + 0x1c) * 0x10 + -0xe00) / g_70000154 + 0x8000) << 0x10 |
       0xfffe00000000;
  func_00105900((unsigned char *)PS2_PTR(uVar3),param_4);
  iVar2 = 0;
  uVar5 = 0;
  if (param_6 != 0) {
    do {
      bVar1 = *(u8 *)(param_5 + (int)uVar5);
      if ((param_10 != 0) || (bVar1 < 0x1f)) {
        if (uVar5 == ((unsigned long long)param_7 & 0xffffffff000000ff)) {
          if (param_9 == 0) {
            func_002C8500(iVar7 + 8,iVar6 + 0x1a + iVar2 * 0x18,param_3,0x92,0x18,0x80,param_4);
          }
          else {
            func_002C90E0(iVar7 + 8,iVar6 + 0x1a + iVar2 * 0x18,param_3,0x92,0x18,0x80,param_4);
          }
        }
        else {
          if (param_11 == 0) {
            uVar3 = 0xa8;
          }
          else {
            uVar3 = 0x92;
          }
          func_002C80A0(iVar7 + 8,iVar6 + 0x1a + iVar2 * 0x18,param_3,uVar3,0x18,0x80,param_4);
        }
      }
      if (bVar1 < 0x1f) {
        iVar4 = iVar6 + 0x1a + iVar2 * 0x18;
        func_003B5820(bVar1 + 0x3b,iVar7 + 0x12,iVar4,0,0x80,param_4);
        func_003E3990((unsigned char *)PS2_PTR(bVar1 + 0x3b),iVar7 + 0x34,iVar4,param_4,0x80);
      }
      uVar5 = (unsigned long long)((int)uVar5 + 1);
      iVar2 = iVar2 + 1;
    } while (uVar5 < param_6);
  }
  return;
}

/* 0x0029ABA0, 0x2E8 bytes. */
void func_0029ABA0(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6, int param_7, int *param_8, int param_9)
{
    int bVar1;
    int bVar2;
    int iVar3;
    int iVar5;
    int iVar6;
    int iVar7;
    int * piVar9;
    int uStack_1;
    int uStack_2;
    int uStack_3;
    int uStack_4;
    unsigned long long uVar4;
    unsigned long long uVar8;

  
  iVar3 = func_0029AB10(param_5,param_6);
  func_002C7310(param_1,param_2,param_3,0xb8,iVar3 * 0x18 + 0x22,0x80,param_4);
  iVar7 = (int)param_1;
  iVar6 = (int)param_2;
  func_003B5E10(0,iVar7 + 0x16,iVar6 + 7,param_3,0x80,param_4);
  func_003B5E10(1,iVar7 + 0x60,iVar6 + 7,param_3,0x80,param_4);
  func_003B5E10(2,iVar7 + 0x84,iVar6 + 7,param_3,0x80,param_4);
  iVar3 = 0;
  uVar8 = 0;
  if ((int)param_6 != 0) {
    piVar9 = param_8;
    do {
      bVar1 = *(u8 *)(param_5 + (int)uVar8);
      if (bVar1 < 10) {
        if (uVar8 == ((unsigned long long)param_7 & 0xffffffff000000ff)) {
          func_002C8500(iVar7 + 8,iVar6 + 0x1a + iVar3 * 0x18,param_3,0xa8,0x18,0x80,param_4);
        }
        else {
          uStack_4 = 0x80;
          if ((param_8 != (int *)0x0) && (uStack_4 = 0x80, *piVar9 == 0)) {
            uStack_4 = 0x40;
          }
          if ((param_9 == 0) && (iVar3 == 0)) {
            uStack_4 = 0x40;
          }
          uStack_1 = 0x80;
          uStack_3 = uStack_4;
          uStack_2 = uStack_4;
          func_002C7FA0(iVar7 + 8,iVar6 + 0x1a + iVar3 * 0x18,param_3,0xa8,0x18,0x80,PS2_ADDR(&uStack_4),
                       param_4);
        }
        iVar5 = iVar3 * 0x18;
        bVar2 = false;
        if (param_8 != (int *)0x0) {
          bVar2 = *piVar9 == 0;
        }
        if (bVar1 != 0) {
          func_003B5D50(bVar1 - 1,iVar7 + 0x60,iVar6 + 0x1b + iVar5,param_3,0x80,param_4,bVar2);
        }
        uVar4 = func_0029AB60(bVar1);
        func_003E3990((unsigned char *)PS2_PTR(uVar4),iVar7 + 6,iVar6 + 0x19 + iVar5,param_4,0x80);
        if ((param_9 != 0) || (iVar3 != 0)) {
          uVar4 = func_003F7110(bVar1);
          func_003B5B30(uVar4,iVar7 + 0x84,iVar6 + 0x1f + iVar5,param_3,0x80,param_4,bVar2);
        }
        iVar3 = iVar3 + 1;
      }
      uVar8 = (unsigned long long)((int)uVar8 + 1);
      piVar9 = piVar9 + 1;
    } while (uVar8 < (unsigned long long)(long long)(int)param_6);
  }
  return;
}

/* 0x0029AE90, 0x268 bytes. */
void func_0029AE90(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6, int param_7, int *param_8, int param_9)
{
    int bVar1;
    int iVar4;
    int * piVar5;
    int uStack_1;
    int uStack_2;
    int uStack_3;
    int uStack_4;
    unsigned long long uVar2;
    unsigned long long uVar3;

  
  func_002C7310(param_1, param_2, param_3, 0xa4, 0x9a, 0x80, param_4);
  func_003B5E10(0,param_1 + 0x1e,param_2 + 7,param_3,0x80,param_4);
  func_003B5E10(1,param_1 + 0x68,param_2 + 7,param_3,0x80,param_4);
  iVar4 = 0;
  uVar3 = 0;
  if (param_6 != 0) {
    piVar5 = param_8;
    do {
      bVar1 = *(u8 *)(param_5 + (int)uVar3);
      if (uVar3 == ((unsigned long long)param_7 & 0xffffffff000000ff)) {
        if (param_9 == 0) {
          func_002C90E0(param_1 + 8,param_2 + 0x1a + iVar4 * 0x18,param_3,0x94,0x18,0x80,param_4);
        }
        else {
          func_002C8500(param_1 + 8,param_2 + 0x1a + iVar4 * 0x18,param_3,0x94,0x18,0x80,param_4);
        }
      }
      else {
        uStack_4 = 0x80;
        if ((param_8 != (int *)0x0) && (uStack_4 = 0x80, *piVar5 == 0)) {
          uStack_4 = 0x40;
        }
        uStack_1 = 0x80;
        uStack_3 = uStack_4;
        uStack_2 = uStack_4;
        func_002C7FA0(param_1 + 8,param_2 + 0x1a + iVar4 * 0x18,param_3,0x94,0x18,0x80,PS2_ADDR(&uStack_4),
                     param_4);
      }
      if (bVar1 < 10) {
        if (bVar1 != 0) {
          func_003B5DF0(bVar1 - 1,param_1 + 0x68,param_2 + 0x1b + iVar4 * 0x18,param_3,0x80,param_4);
        }
        uVar2 = func_0029AB60(bVar1);
        func_003E3990((unsigned char *)PS2_PTR(uVar2),param_1 + 0xe,param_2 + 0x19 + iVar4 * 0x18,param_4,0x80);
      }
      uVar3 = (unsigned long long)((int)uVar3 + 1);
      iVar4 = iVar4 + 1;
      piVar5 = piVar5 + 1;
    } while (uVar3 < (unsigned long long)(long long)param_6);
  }
  return;
}

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* 0x002A86A0, 0xF64 bytes. */
void func_002A86A0(int param_1)
{
    int iVar3_c10784;
    int iVar3_c10818;
    int iVar3_c10862;
    int iVar3_c10907;
    int iVar3_c10950;
    int cVar4;
    int cVar5;
    int iVar2;
    u8 *pV2;
    u8 * iVar3;
    u8 * iVar8;
    int sVar1;
    int sVar6;
    u32 uVar7;

  
  (*(u32 *)(g_007802FC + 0x198)) = 0;
  switch(param_1) {
  case 0:
    cVar4 = '\n';
    uVar7 = 0;
    iVar3 = g_007802A0;
    sVar6 = 0xc0;
    iVar2 = 0;
    do {
      uVar7 = uVar7 + 1;
      sVar1 = -0x80 - (short)(iVar2 / 10);
      *(short *)(iVar3 + 0x174) = sVar1;
      *(short *)(iVar3 + 0x176) = sVar6;
      *(u16 *)(iVar3 + 0x178) = 0x80;
      *(u16 *)(iVar3 + 0x17a) = 0x18;
      *(short *)(iVar3 + 0x17c) = sVar1;
      *(short *)(iVar3 + 0x17e) = sVar6;
      *(u16 *)(iVar3 + 0x180) = 0x80;
      *(u16 *)(iVar3 + 0x182) = 0x18;
      *(u8 *)(iVar3 + 0x186) = 0;
      *(u8 *)(iVar3 + 0x187) = 0;
      *(u8 *)(iVar3 + 0x184) = 0x80;
      *(u8 *)(iVar3 + 0x185) = 0x80;
      *(u16 *)(iVar3 + 0x17c) = 0x10;
      *(short *)(iVar3 + 0x17e) = sVar6;
      *(u16 *)(iVar3 + 0x180) = 0x80;
      sVar6 = sVar6 + 0x1a;
      *(u16 *)(iVar3 + 0x182) = 0x18;
      *(u8 *)(iVar3 + 0x185) = 0x80;
      *(char *)(iVar3 + 0x186) = cVar4;
      iVar3 = iVar3 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x120;
    } while (uVar7 < 4);
    (*(u16 *)(g_007802FC + 0x0)) = 0x34;
    (*(u8 *)(g_007802FC + 0x10)) = 0;
    (*(u16 *)(g_007802FC + 0x4)) = 0;
    (*(u8 *)(g_007802FC + 0x3B)) = 0;
    (*(u8 *)(g_007802FC + 0x13)) = 0;
    (*(u16 *)(g_007802FC + 0x8)) = 0x34;
    (*(u16 *)(g_007802FC + 0x2)) = 0x3e;
    (*(u16 *)(g_007802FC + 0xA)) = 0x3e;
    (*(u16 *)(g_007802FC + 0x6)) = 0;
    (*(u16 *)(g_007802FC + 0xE)) = 0;
    (*(u16 *)(g_007802FC + 0xC)) = 0;
    (*(u8 *)(g_007802FC + 0x12)) = 10;
    (*(u8 *)(g_007802FC + 0x11)) = 0x80;
    (*(u16 *)(g_007802FC + 0x28)) = 0xfe08;
    (*(u16 *)(g_007802FC + 0x2A)) = 0x13f;
    (*(u16 *)(g_007802FC + 0x2C)) = 0x1f8;
    (*(u16 *)(g_007802FC + 0x2E)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x38)) = 0x80;
    (*(u16 *)(g_007802FC + 0x30)) = 4;
    (*(u16 *)(g_007802FC + 0x32)) = 0x13f;
    (*(u16 *)(g_007802FC + 0x34)) = 0x1f8;
    (*(u16 *)(g_007802FC + 0x36)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x39)) = 0x80;
    (*(u8 *)(g_007802FC + 0x3A)) = 10;
    (*(u16 *)(g_007802FC + 0x14)) = 0x200;
    (*(u16 *)(g_007802FC + 0x16)) = 0x26;
    (*(u16 *)(g_007802FC + 0x18)) = 0xe8;
    (*(u16 *)(g_007802FC + 0x1A)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x27)) = 0;
    (*(u8 *)(g_007802FC + 0x24)) = 0x80;
    (*(u16 *)(g_007802FC + 0x1C)) = 0x110;
    (*(u16 *)(g_007802FC + 0x1E)) = 0x26;
    (*(u16 *)(g_007802FC + 0x20)) = 0xe8;
    (*(u16 *)(g_007802FC + 0x22)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x25)) = 0x80;
    (*(u8 *)(g_007802FC + 0x26)) = 10;
    func_002C5AC0(1.0f,g_007802A0,0x40,0x40,0,1);
    return;
  case 1:
    uVar7 = 0;
    pV2 = g_007802A0;
    sVar6 = 0xc0;
    do {
      *(u16 *)(pV2 + 0x174) = 0x10;
      uVar7 = uVar7 + 1;
      *(short *)(pV2 + 0x176) = sVar6;
      *(u16 *)(pV2 + 0x178) = 0x80;
      *(u16 *)(pV2 + 0x17a) = 0x18;
      *(u16 *)(pV2 + 0x17c) = 0x10;
      *(short *)(pV2 + 0x17e) = sVar6;
      *(u16 *)(pV2 + 0x180) = 0x80;
      *(u16 *)(pV2 + 0x182) = 0x18;
      *(u8 *)(pV2 + 0x186) = 0;
      *(u8 *)(pV2 + 0x187) = 0;
      *(u8 *)(pV2 + 0x184) = 0x80;
      *(u8 *)(pV2 + 0x185) = 0x80;
      *(u16 *)(pV2 + 0x17c) = 0xff80;
      *(short *)(pV2 + 0x17e) = sVar6;
      *(u16 *)(pV2 + 0x180) = 0x80;
      sVar6 = sVar6 + 0x1a;
      *(u16 *)(pV2 + 0x182) = 0x18;
      *(u8 *)(pV2 + 0x185) = 0x80;
      *(u8 *)(pV2 + 0x186) = 10;
      pV2 = pV2 + 0x14;
    } while (uVar7 < 4);
    (*(u16 *)(g_007802FC + 0x14)) = 0x110;
    (*(u16 *)(g_007802FC + 0x16)) = 0x26;
    (*(u8 *)(g_007802FC + 0x27)) = 0;
    (*(u16 *)(g_007802FC + 0x18)) = 0xe8;
    (*(u16 *)(g_007802FC + 0x1A)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x24)) = 0x80;
    (*(u16 *)(g_007802FC + 0x1C)) = 0x200;
    (*(u16 *)(g_007802FC + 0x1E)) = 0x26;
    (*(u16 *)(g_007802FC + 0x20)) = 0xe8;
    (*(u16 *)(g_007802FC + 0x22)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x25)) = 0x80;
    (*(u8 *)(g_007802FC + 0x26)) = 10;
    (*(u16 *)(g_007802FC + 0x28)) = 4;
    (*(u16 *)(g_007802FC + 0x2A)) = 0x13f;
    (*(u16 *)(g_007802FC + 0x2C)) = 0x1f8;
    (*(u16 *)(g_007802FC + 0x2E)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x3B)) = 0;
    (*(u8 *)(g_007802FC + 0x38)) = 0x80;
    (*(u16 *)(g_007802FC + 0x30)) = 0xfe08;
    (*(u16 *)(g_007802FC + 0x32)) = 0x13f;
    (*(u16 *)(g_007802FC + 0x34)) = 0x1f8;
    (*(u16 *)(g_007802FC + 0x36)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x39)) = 0x80;
    (*(u8 *)(g_007802FC + 0x3A)) = 10;
    (*(u32 *)(g_007802FC + 0x198)) = 1;
    break;
  case 2:
    cVar4 = '\n';
    uVar7 = 0;
    iVar3 = g_007802A0;
    sVar6 = 0xc0;
    iVar2 = 0;
    do {
      uVar7 = uVar7 + 1;
      sVar1 = -0x80 - (short)(iVar2 / 10);
      *(short *)(iVar3 + 0x174) = sVar1;
      *(short *)(iVar3 + 0x176) = sVar6;
      *(u16 *)(iVar3 + 0x178) = 0x80;
      *(u16 *)(iVar3 + 0x17a) = 0x18;
      *(short *)(iVar3 + 0x17c) = sVar1;
      *(short *)(iVar3 + 0x17e) = sVar6;
      *(u16 *)(iVar3 + 0x180) = 0x80;
      *(u16 *)(iVar3 + 0x182) = 0x18;
      *(u8 *)(iVar3 + 0x186) = 0;
      *(u8 *)(iVar3 + 0x187) = 0;
      *(u8 *)(iVar3 + 0x184) = 0x80;
      *(u8 *)(iVar3 + 0x185) = 0x80;
      *(u16 *)(iVar3 + 0x17c) = 0x10;
      *(short *)(iVar3 + 0x17e) = sVar6;
      *(u16 *)(iVar3 + 0x180) = 0x80;
      sVar6 = sVar6 + 0x1a;
      *(u16 *)(iVar3 + 0x182) = 0x18;
      *(u8 *)(iVar3 + 0x185) = 0x80;
      *(char *)(iVar3 + 0x186) = cVar4;
      iVar3 = iVar3 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x120;
    } while (uVar7 < 4);
    (*(u16 *)(g_007802FC + 0x0)) = 0x34;
    (*(u8 *)(g_007802FC + 0x10)) = 0;
    (*(u16 *)(g_007802FC + 0x4)) = 0;
    (*(u8 *)(g_007802FC + 0x13)) = 0;
    (*(u16 *)(g_007802FC + 0x2)) = 0x3e;
    (*(u16 *)(g_007802FC + 0x8)) = 0x34;
    (*(u16 *)(g_007802FC + 0x6)) = 0;
    (*(u16 *)(g_007802FC + 0xA)) = 0x3e;
    (*(u16 *)(g_007802FC + 0xC)) = 0;
    (*(u16 *)(g_007802FC + 0xE)) = 0;
    (*(u8 *)(g_007802FC + 0x11)) = 0x80;
    (*(u8 *)(g_007802FC + 0x12)) = 10;
    (*(u16 *)(g_007802FC + 0x28)) = 0xfe08;
    (*(u16 *)(g_007802FC + 0x2A)) = 0x13f;
    (*(u8 *)(g_007802FC + 0x3B)) = 0;
    (*(u16 *)(g_007802FC + 0x2C)) = 0x1f8;
    (*(u16 *)(g_007802FC + 0x2E)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x38)) = 0x80;
    (*(u16 *)(g_007802FC + 0x30)) = 4;
    (*(u16 *)(g_007802FC + 0x32)) = 0x13f;
    (*(u16 *)(g_007802FC + 0x34)) = 0x1f8;
    (*(u16 *)(g_007802FC + 0x36)) = 0x1c;
    (*(u8 *)(g_007802FC + 0x39)) = 0x80;
    (*(u8 *)(g_007802FC + 0x3A)) = 10;
    func_002C5AC0(1.0f,g_007802A0,0x40,0x40,0,1);
    break;
  case 3:
    cVar5 = '\n';
    uVar7 = 0;
    iVar3 = g_007802A0;
    sVar6 = 0xc0;
    cVar4 = '\n';
    iVar2 = 0;
    do {
      uVar7 = uVar7 + 1;
      sVar1 = -0x80 - (short)(iVar2 / 10);
      *(short *)(iVar3 + 0x174) = sVar1;
      *(short *)(iVar3 + 0x176) = sVar6;
      *(u16 *)(iVar3 + 0x178) = 0x80;
      *(u16 *)(iVar3 + 0x17a) = 0x18;
      *(short *)(iVar3 + 0x17c) = sVar1;
      *(short *)(iVar3 + 0x17e) = sVar6;
      *(u16 *)(iVar3 + 0x180) = 0x80;
      *(u16 *)(iVar3 + 0x182) = 0x18;
      *(u8 *)(iVar3 + 0x186) = 0;
      *(u8 *)(iVar3 + 0x187) = 0;
      *(u8 *)(iVar3 + 0x184) = 0x80;
      *(u8 *)(iVar3 + 0x185) = 0x80;
      *(u16 *)(iVar3 + 0x17c) = 0x10;
      *(short *)(iVar3 + 0x17e) = sVar6;
      *(u16 *)(iVar3 + 0x180) = 0x80;
      sVar6 = sVar6 + 0x1a;
      *(u16 *)(iVar3 + 0x182) = 0x18;
      *(u8 *)(iVar3 + 0x185) = 0x80;
      *(char *)(iVar3 + 0x186) = cVar5;
      iVar3 = iVar3 + 0x14;
      cVar5 = cVar5 + '\x02';
      iVar2 = iVar2 + 0x120;
    } while (uVar7 < 4);
    iVar3_c10784 = 0;
    iVar8 = g_007802A0;
    sVar6 = 0x6c;
    iVar2 = 0;
    do {
      iVar3_c10784 = iVar3_c10784 + 1;
      sVar1 = (short)(iVar2 / 10) + 0x200;
      *(short *)(iVar8 + 0x98) = sVar1;
      *(short *)(iVar8 + 0x9a) = sVar6;
      *(u16 *)(iVar8 + 0x9c) = 0x160;
      *(u16 *)(iVar8 + 0x9e) = 0x2e;
      *(short *)(iVar8 + 0xa0) = sVar1;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0x160;
      *(u16 *)(iVar8 + 0xa6) = 0x2e;
      *(u8 *)(iVar8 + 0xaa) = 0;
      *(u8 *)(iVar8 + 0xab) = 0;
      *(u8 *)(iVar8 + 0xa8) = 0x80;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(u16 *)(iVar8 + 0xa0) = 0x98;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0x160;
      sVar6 = sVar6 + 0x30;
      *(u16 *)(iVar8 + 0xa6) = 0x2e;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(char *)(iVar8 + 0xaa) = cVar4;
      iVar8 = iVar8 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x2f0;
    } while (iVar3_c10784 < 5);
    func_002C5AC0(1.0f,g_007802A0,0x40,0x40,0,1);
    break;
  case 4:
  case 0xb:
    cVar4 = '\n';
    iVar3_c10818 = 0;
    iVar8 = g_007802A0;
    sVar6 = 0x9c;
    iVar2 = 0;
    do {
      iVar3_c10818 = iVar3_c10818 + 1;
      sVar1 = -0xfa - (short)(iVar2 / 10);
      *(short *)(iVar8 + 0x98) = sVar1;
      *(short *)(iVar8 + 0x9a) = sVar6;
      *(u16 *)(iVar8 + 0x9c) = 0xfa;
      *(u16 *)(iVar8 + 0x9e) = 0x18;
      *(short *)(iVar8 + 0xa0) = sVar1;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xfa;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xaa) = 0;
      *(u8 *)(iVar8 + 0xab) = 0;
      *(u8 *)(iVar8 + 0xa8) = 0x80;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(u16 *)(iVar8 + 0xa0) = 8;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xfa;
      sVar6 = sVar6 + 0x18;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(char *)(iVar8 + 0xaa) = cVar4;
      iVar8 = iVar8 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x204;
    } while (iVar3_c10818 < 8);
    (*(u16 *)(g_007802FC + 0xDC)) = 0x200;
    (*(u16 *)(g_007802FC + 0xDE)) = 0x4e;
    (*(u8 *)(g_007802FC + 0xEF)) = 0;
    (*(u16 *)(g_007802FC + 0xE0)) = 0xe2;
    (*(u16 *)(g_007802FC + 0xE2)) = 0x10c;
    (*(u8 *)(g_007802FC + 0xEC)) = 0x80;
    (*(u16 *)(g_007802FC + 0xE4)) = 0x116;
    (*(u16 *)(g_007802FC + 0xE6)) = 0x4e;
    (*(u16 *)(g_007802FC + 0xE8)) = 0xe2;
    (*(u16 *)(g_007802FC + 0xEA)) = 0x10c;
    (*(u8 *)(g_007802FC + 0xED)) = 0x80;
    (*(u8 *)(g_007802FC + 0xEE)) = 10;
    break;
  case 5:
    cVar4 = '\n';
    iVar3_c10862 = 0;
    iVar8 = g_007802A0;
    sVar6 = 0x9c;
    iVar2 = 0;
    do {
      iVar3_c10862 = iVar3_c10862 + 1;
      sVar1 = -0xf8 - (short)(iVar2 / 10);
      *(short *)(iVar8 + 0x98) = sVar1;
      *(short *)(iVar8 + 0x9a) = sVar6;
      *(u16 *)(iVar8 + 0x9c) = 0xf8;
      *(u16 *)(iVar8 + 0x9e) = 0x18;
      *(short *)(iVar8 + 0xa0) = sVar1;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xf8;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xaa) = 0;
      *(u8 *)(iVar8 + 0xab) = 0;
      *(u8 *)(iVar8 + 0xa8) = 0x80;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(u16 *)(iVar8 + 0xa0) = 8;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xf8;
      sVar6 = sVar6 + 0x18;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(char *)(iVar8 + 0xaa) = cVar4;
      iVar8 = iVar8 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x200;
    } while (iVar3_c10862 < 8);
    (*(u16 *)(g_007802FC + 0xDC)) = 0x200;
    (*(u16 *)(g_007802FC + 0xDE)) = 0x7c;
    (*(u8 *)(g_007802FC + 0xEF)) = 0;
    (*(u16 *)(g_007802FC + 0xE0)) = 0xdc;
    (*(u16 *)(g_007802FC + 0xE2)) = 0xd6;
    (*(u8 *)(g_007802FC + 0xEC)) = 0x80;
    (*(u16 *)(g_007802FC + 0xE4)) = 0x11c;
    (*(u16 *)(g_007802FC + 0xE6)) = 0x7c;
    (*(u16 *)(g_007802FC + 0xE8)) = 0xdc;
    (*(u16 *)(g_007802FC + 0xEA)) = 0xd6;
    (*(u8 *)(g_007802FC + 0xED)) = 0x80;
    (*(u8 *)(g_007802FC + 0xEE)) = 10;
    break;
  case 6:
  case 0xc:
    cVar4 = '\n';
    iVar3_c10907 = 0;
    iVar8 = g_007802A0;
    sVar6 = 0x9c;
    iVar2 = 0;
    do {
      iVar3_c10907 = iVar3_c10907 + 1;
      sVar1 = -0xf8 - (short)(iVar2 / 10);
      *(short *)(iVar8 + 0x98) = sVar1;
      *(short *)(iVar8 + 0x9a) = sVar6;
      *(u16 *)(iVar8 + 0x9c) = 0xf8;
      *(u16 *)(iVar8 + 0x9e) = 0x18;
      *(short *)(iVar8 + 0xa0) = sVar1;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xf8;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xaa) = 0;
      *(u8 *)(iVar8 + 0xab) = 0;
      *(u8 *)(iVar8 + 0xa8) = 0x80;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(u16 *)(iVar8 + 0xa0) = 8;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xf8;
      sVar6 = sVar6 + 0x18;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(char *)(iVar8 + 0xaa) = cVar4;
      iVar8 = iVar8 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x200;
    } while (iVar3_c10907 < 8);
    (*(u16 *)(g_007802FC + 0xDC)) = 0x200;
    (*(u16 *)(g_007802FC + 0xDE)) = 0x86;
    (*(u8 *)(g_007802FC + 0xEF)) = 0;
    (*(u16 *)(g_007802FC + 0xE0)) = 0xc4;
    (*(u16 *)(g_007802FC + 0xE2)) = 0xbc;
    (*(u8 *)(g_007802FC + 0xEC)) = 0x80;
    (*(u16 *)(g_007802FC + 0xE4)) = 0x116;
    (*(u16 *)(g_007802FC + 0xE6)) = 0x86;
    (*(u16 *)(g_007802FC + 0xE8)) = 0xc4;
    (*(u16 *)(g_007802FC + 0xEA)) = 0xbc;
    (*(u8 *)(g_007802FC + 0xED)) = 0x80;
    (*(u8 *)(g_007802FC + 0xEE)) = 10;
    break;
  case 0xd:
    cVar4 = '\n';
    iVar3_c10950 = 0;
    iVar8 = g_007802A0;
    sVar6 = 0x50;
    iVar2 = 0;
    do {
      iVar3_c10950 = iVar3_c10950 + 1;
      sVar1 = -0xd8 - (short)(iVar2 / 10);
      *(short *)(iVar8 + 0x98) = sVar1;
      *(short *)(iVar8 + 0x9a) = sVar6;
      *(u16 *)(iVar8 + 0x9c) = 0xd8;
      *(u16 *)(iVar8 + 0x9e) = 0x18;
      *(short *)(iVar8 + 0xa0) = sVar1;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xd8;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xaa) = 0;
      *(u8 *)(iVar8 + 0xab) = 0;
      *(u8 *)(iVar8 + 0xa8) = 0x80;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(u16 *)(iVar8 + 0xa0) = 8;
      *(short *)(iVar8 + 0xa2) = sVar6;
      *(u16 *)(iVar8 + 0xa4) = 0xd8;
      sVar6 = sVar6 + 0x18;
      *(u16 *)(iVar8 + 0xa6) = 0x18;
      *(u8 *)(iVar8 + 0xa9) = 0x80;
      *(char *)(iVar8 + 0xaa) = cVar4;
      iVar8 = iVar8 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x1c0;
    } while (iVar3_c10950 < 8);
    (*(u16 *)(g_007802FC + 0xDC)) = 0x200;
    (*(u16 *)(g_007802FC + 0xDE)) = 0x4e;
    (*(u8 *)(g_007802FC + 0xEF)) = 0;
    (*(u16 *)(g_007802FC + 0xE0)) = 0xe2;
    (*(u16 *)(g_007802FC + 0xE2)) = 0x10c;
    (*(u8 *)(g_007802FC + 0xEC)) = 0x80;
    (*(u16 *)(g_007802FC + 0xE4)) = 0x116;
    (*(u16 *)(g_007802FC + 0xE6)) = 0x4e;
    (*(u16 *)(g_007802FC + 0xE8)) = 0xe2;
    (*(u16 *)(g_007802FC + 0xEA)) = 0x10c;
    (*(u8 *)(g_007802FC + 0xED)) = 0x80;
    (*(u8 *)(g_007802FC + 0xEE)) = 10;
    break;
  case 0xe:
    cVar4 = '\n';
    uVar7 = 0;
    iVar3 = g_007802A0;
    sVar6 = 0x50;
    iVar2 = 0;
    do {
      uVar7 = uVar7 + 1;
      sVar1 = -0x118 - (short)(iVar2 / 10);
      *(short *)(iVar3 + 0x98) = sVar1;
      *(short *)(iVar3 + 0x9a) = sVar6;
      *(u16 *)(iVar3 + 0x9c) = 0x118;
      *(u16 *)(iVar3 + 0x9e) = 0x18;
      *(short *)(iVar3 + 0xa0) = sVar1;
      *(short *)(iVar3 + 0xa2) = sVar6;
      *(u16 *)(iVar3 + 0xa4) = 0x118;
      *(u16 *)(iVar3 + 0xa6) = 0x18;
      *(u8 *)(iVar3 + 0xaa) = 0;
      *(u8 *)(iVar3 + 0xab) = 0;
      *(u8 *)(iVar3 + 0xa8) = 0x80;
      *(u8 *)(iVar3 + 0xa9) = 0x80;
      *(u16 *)(iVar3 + 0xa0) = 8;
      *(short *)(iVar3 + 0xa2) = sVar6;
      *(u16 *)(iVar3 + 0xa4) = 0x118;
      sVar6 = sVar6 + 0x18;
      *(u16 *)(iVar3 + 0xa6) = 0x18;
      *(u8 *)(iVar3 + 0xa9) = 0x80;
      *(char *)(iVar3 + 0xaa) = cVar4;
      iVar3 = iVar3 + 0x14;
      cVar4 = cVar4 + '\x02';
      iVar2 = iVar2 + 0x240;
    } while (uVar7 < 8);
    (*(u16 *)(g_007802FC + 0xDC)) = 0x200;
    (*(u16 *)(g_007802FC + 0xDE)) = 0x4e;
    (*(u8 *)(g_007802FC + 0xEF)) = 0;
    (*(u16 *)(g_007802FC + 0xE0)) = 0xc4;
    (*(u16 *)(g_007802FC + 0xE2)) = 0xbc;
    (*(u8 *)(g_007802FC + 0xEC)) = 0x80;
    (*(u16 *)(g_007802FC + 0xE4)) = 0x120;
    (*(u16 *)(g_007802FC + 0xE6)) = 0x4e;
    (*(u16 *)(g_007802FC + 0xE8)) = 0xc4;
    (*(u16 *)(g_007802FC + 0xEA)) = 0xbc;
    (*(u8 *)(g_007802FC + 0xED)) = 0x80;
    (*(u8 *)(g_007802FC + 0xEE)) = 10;
    break;
  case 0xf:
    func_0028D5D0(0xc);
    func_0028D5D0(0xe);
    break;
  case 0x10:
    iVar2 = 0;
    iVar3 = g_007802A0;
    sVar6 = 0x6c;
    do {
      *(u16 *)(iVar3 + 0x98) = 0x98;
      iVar2 = iVar2 + 1;
      *(short *)(iVar3 + 0x9a) = sVar6;
      *(u16 *)(iVar3 + 0x9c) = 0x160;
      *(u16 *)(iVar3 + 0x9e) = 0x2e;
      *(u16 *)(iVar3 + 0xa0) = 0x98;
      *(short *)(iVar3 + 0xa2) = sVar6;
      *(u16 *)(iVar3 + 0xa4) = 0x160;
      *(u16 *)(iVar3 + 0xa6) = 0x2e;
      *(u8 *)(iVar3 + 0xaa) = 0;
      *(u8 *)(iVar3 + 0xab) = 0;
      *(u8 *)(iVar3 + 0xa8) = 0x80;
      *(u8 *)(iVar3 + 0xa9) = 0x80;
      *(u16 *)(iVar3 + 0xa0) = 0x98;
      *(short *)(iVar3 + 0xa2) = sVar6;
      *(u16 *)(iVar3 + 0xa4) = 0x160;
      sVar6 = sVar6 + 0x30;
      *(u16 *)(iVar3 + 0xa6) = 0x2e;
      *(u8 *)(iVar3 + 0xa9) = 0x80;
      *(u8 *)(iVar3 + 0xaa) = 0;
      iVar3 = iVar3 + 0x14;
    } while (iVar2 < 5);
    break;
  case 0x11:
    func_0028D5D0(0xe);
    break;
  case 0x14:
    (*(u16 *)(g_007802FC + 0xF0)) = 0xffe0;
    (*(u16 *)(g_007802FC + 0xF2)) = 0x27;
    (*(u16 *)(g_007802FC + 0xF4)) = 0x20;
    (*(u16 *)(g_007802FC + 0xF6)) = 0x18;
    (*(u8 *)(g_007802FC + 0x103)) = 0;
    (*(u16 *)(g_007802FC + 0xFA)) = 0x27;
    (*(u8 *)(g_007802FC + 0x100)) = 0x80;
    (*(u16 *)(g_007802FC + 0xF8)) = 0xe;
    (*(u16 *)(g_007802FC + 0xFE)) = 0x18;
    (*(u16 *)(g_007802FC + 0xFC)) = 0x20;
    (*(u8 *)(g_007802FC + 0x101)) = 0x80;
    (*(u8 *)(g_007802FC + 0x102)) = 10;
    break;
  case 0x15:
    (*(u16 *)(g_007802FC + 0x104)) = 0x80;
    (*(u16 *)(g_007802FC + 0x106)) = 0xffdc;
    (*(u16 *)(g_007802FC + 0x108)) = 0xb8;
    (*(u16 *)(g_007802FC + 0x10A)) = 0x24;
    (*(u8 *)(g_007802FC + 0x117)) = 0;
    (*(u8 *)(g_007802FC + 0x114)) = 0x80;
    (*(u16 *)(g_007802FC + 0x10C)) = 0x80;
    (*(u16 *)(g_007802FC + 0x10E)) = 0xc;
    (*(u16 *)(g_007802FC + 0x110)) = 0xb8;
    (*(u16 *)(g_007802FC + 0x112)) = 0x24;
    (*(u8 *)(g_007802FC + 0x115)) = 0x80;
    (*(u8 *)(g_007802FC + 0x116)) = 10;
    break;
  case 0x16:
    (*(u16 *)(g_007802FC + 0x17C)) = 0xffb8;
    (*(u16 *)(g_007802FC + 0x17E)) = 0xffec;
    (*(u16 *)(g_007802FC + 0x180)) = 0xd8;
    (*(u8 *)(g_007802FC + 0x18F)) = 0;
    (*(u16 *)(g_007802FC + 0x182)) = 0x3c;
    (*(u8 *)(g_007802FC + 0x18C)) = 0x80;
    (*(u16 *)(g_007802FC + 0x184)) = 0;
    (*(u16 *)(g_007802FC + 0x186)) = 0;
    (*(u16 *)(g_007802FC + 0x188)) = 0x48;
    (*(u16 *)(g_007802FC + 0x18A)) = 0x14;
    (*(u8 *)(g_007802FC + 0x18D)) = 0x80;
    (*(u8 *)(g_007802FC + 0x18E)) = 10;
    func_002C5AC0(1.0f,g_007802B8,0x26,0x26,0,0);
    func_002C5AC0(1.0f,g_007802D0,0x14,0x14,0,0);
  }
  return;
}

/* MISSING ['0x411eb0', '0x411eb4', '0x411eb8', '0x411ebc'] */

/* MISSING ['0x411ec0', '0x411ec4', '0x411ec8', '0x411ecc', '0x45cec7'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* 0x002BF9E0, 0xD0 bytes. */
void func_002BF9E0(int param_1, int param_2)
{
    int cVar1;
    long long lVar2;

  
  if (((*(u32 *)(g_00669F60 + 0x0)) & 0x100000) == 0) {
    lVar2 = PS2_ADDR(func_0027E660((unsigned char *)PS2_PTR(param_1)));
    if (lVar2 != 0) {
      cVar1 = *(char *)PS2_PTR(((u32)*(u8 *)PS2_PTR(((int)lVar2 + 10)) * 0xc60 + 0x796044));
      if (cVar1 == '\x03') {
        func_002BFAB0(param_1,(unsigned char *)PS2_PTR(param_2));
      }
      else {
        if (cVar1 != '\x02') {
          if (cVar1 != '\x01') {
            return;
          }
          func_001FBFB0(param_1,param_2);
        }
        func_001FF450(param_1,(unsigned char *)PS2_PTR(param_2));
      }
    }
  }
  return;
}

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* MISSING ['0x795790'] */

/* 0x002D1800, 0x468 bytes. */
void func_002D1800(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int iStack_20;
    int iStack_30;
    int iStack_40;
    int iStack_80;
    int iStack_90;
    int iVar1;
    int iVar3;
    int iVar5;
    u8 * pbVar4;
    u32 uVar2;

  
  uVar2 = (*(u32 *)(g_00799A68 + 0x0));
  if (param_5 < 4) {
    iVar5 = 0;
    iStack_20 = 0x10;
    iStack_40 = 8;
    iStack_30 = 6;
  }
  else {
    iVar5 = 4;
    iStack_20 = 8;
    iStack_30 = 4;
    iStack_40 = 3;
  }
  iVar5 = iVar5 * 0x10;
  iVar3 = 0;
  pbVar4 = (g_00441F68 + 0x0);
  do {
    if (*pbVar4 <= param_5) {
      func_002918B0(iStack_20 +
                   param_1 + *(int *)((g_00412560 + 0x0) + iVar5) +
                   iVar3 * *(int *)((g_00412560 + 0x8) + iVar5),
                   param_2 + *(int *)((g_00412560 + 0x4) + iVar5) + 2,0x18,0x10,param_3,param_4);
    }
    iVar3 = iVar3 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar3 < 0xb);
  iVar3 = 0;
  pbVar4 = (g_00441F68 + 0x10);
  do {
    if (*pbVar4 <= param_5) {
      func_00291CF0(iStack_40 +
                   param_1 + *(int *)((g_00412560 + 0x0) + iVar5) +
                   iVar3 * *(int *)((g_00412560 + 0x8) + iVar5),
                   iStack_30 + param_2 + *(int *)((g_00412560 + 0x4) + iVar5),0x20,0x20,param_3,param_4);
    }
    iVar3 = iVar3 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar3 < 7);
  param_4 = param_4 & 0xff;
  iVar3 = *(int *)((g_00412560 + 0x0) + iVar5);
  iVar1 = *(int *)((g_00412560 + 0x4) + iVar5);
  func_002C5930(uVar2,0,param_1 + iVar3,param_2 + iVar1,0,param_4,param_3, 0x14, 0x14);
  iStack_90 = 0;
  pbVar4 = (g_00441F68 + 0x0);
  do {
    if (param_5 < *pbVar4) break;
    iVar3 = iVar3 + *(int *)((g_00412560 + 0x8) + iVar5);
    func_002C5930(uVar2,0,param_1 + iVar3,param_2 + iVar1,0,param_4,param_3, 0x14, 0x14);
    iStack_90 = iStack_90 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iStack_90 < 0xb);
  iVar3 = *(int *)((g_00412560 + 0x10) + iVar5);
  iVar1 = *(int *)((g_00412560 + 0x14) + iVar5);
  func_002C5930(uVar2,1,param_1 + iVar3,param_2 + iVar1,0,param_4,param_3, 0x14, 0x14);
  iStack_80 = 0;
  pbVar4 = (g_00441F68 + 0x10);
  do {
    if (param_5 < *pbVar4) break;
    iVar3 = iVar3 + *(int *)((g_00412560 + 0x18) + iVar5);
    func_002C5930(uVar2,1,param_1 + iVar3,param_2 + iVar1,0,param_4,param_3, 0x14, 0x14);
    iStack_80 = iStack_80 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iStack_80 < 7);
  param_1 = param_1 + *(int *)((g_00412560 + 0x10) + iVar5);
  func_002C5930(uVar2,3,param_1,param_2 + *(int *)((g_00412560 + 0x24) + iVar5),0,param_4,param_3, 0x14, 0x14);
  func_002C5930(uVar2,0,param_1 + 0x16,param_2 + *(int *)((g_00412560 + 0x24) + iVar5),0,param_4,param_3, 0x14, 0x14);
  func_002C5930(uVar2,3,param_1,param_2 + *(int *)((g_00412560 + 0x34) + iVar5),0,param_4,param_3, 0x14, 0x14);
  func_002C5930(uVar2,1,param_1 + 0x16,param_2 + *(int *)((g_00412560 + 0x34) + iVar5),0,param_4,param_3, 0x14, 0x14);
  return;
}

/* 0x002D1C70, 0x4F0 bytes. */
void func_002D1C70(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int iVar2;
    int iVar3;
    int iVar7;
    u8 * pbVar5;
    int * piVar4;
    int * piVar6;
    u32 uVar1;

  
  uVar1 = (*(u32 *)(g_00799A68 + 0x0));
  param_5 = param_5 & 0xff;
  iVar2 = 0;
  piVar4 = (int *)((g_00441FA0 + 0x0));
  do {
    if (*piVar4 <= (int)param_5) {
      func_002918B0(param_1 + (*(u32 *)(g_004125E0 + 0x0)) + iVar2 * (*(u32 *)(g_004125E0 + 0x8)) + 0x10,param_2 + (*(u32 *)(g_004125E0 + 0x4)) + 2,
                   0x18,0x10,param_3,param_4);
    }
    iVar2 = iVar2 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar2 < 7);
  iVar2 = 0;
  pbVar5 = (g_00441FA0 + 0x20);
  do {
    if (*pbVar5 <= param_5) {
      func_00291CF0(param_1 + (*(u32 *)(g_004125E0 + 0x0)) + iVar2 * (*(u32 *)(g_004125E0 + 0x8)) + 8,param_2 + (*(u32 *)(g_004125E0 + 0x4)) + 6,0x20
                   ,0x20,param_3,param_4);
    }
    iVar2 = iVar2 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar2 < 3);
  iVar2 = 0;
  piVar4 = (int *)((g_00441FA0 + 0x30));
  do {
    iVar7 = 0;
    piVar6 = piVar4;
    do {
      if (*piVar6 <= (int)param_5) {
        func_00291AD0(param_1 + (*(u32 *)(g_004125E0 + 0x10)) + iVar2 * (*(u32 *)(g_004125E0 + 0x18)) + 2,
                     param_2 + (*(u32 *)(g_004125E0 + 0x14)) + iVar7 * (*(u32 *)(g_004125E0 + 0x1C)) + 8,0x10,0x18,param_3,param_4);
      }
      iVar3 = (*(u32 *)(g_004125E0 + 0x0));
      iVar7 = iVar7 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar7 < 2);
    iVar2 = iVar2 + 1;
    piVar4 = piVar4 + 2;
  } while (iVar2 < 4);
  param_4 = param_4 & 0xff;
  iVar7 = param_2 + (*(u32 *)(g_004125E0 + 0x4));
  func_002C5930(uVar1,0,param_1 + (*(u32 *)(g_004125E0 + 0x0)),iVar7,0,param_4,param_3, 0x14, 0x14);
  iVar2 = 0;
  piVar4 = (int *)((g_00441FA0 + 0x0));
  do {
    if ((int)param_5 < *piVar4) break;
    iVar3 = iVar3 + (*(u32 *)(g_004125E0 + 0x8));
    func_002C5930(uVar1,0,param_1 + iVar3,iVar7,0,param_4,param_3, 0x14, 0x14);
    iVar2 = iVar2 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar2 < 7);
  iVar2 = (*(u32 *)(g_004125E0 + 0x10));
  iVar3 = param_2 + (*(u32 *)(g_004125E0 + 0x14));
  func_002C5930(uVar1,1,param_1 + (*(u32 *)(g_004125E0 + 0x10)),iVar3,0,param_4,param_3, 0x14, 0x14);
  iVar7 = 0;
  pbVar5 = (g_00441FA0 + 0x20);
  do {
    if (param_5 < *pbVar5) break;
    iVar2 = iVar2 + (*(u32 *)(g_004125E0 + 0x18));
    func_002C5930(uVar1,1,param_1 + iVar2,iVar3,0,param_4,param_3, 0x14, 0x14);
    iVar7 = iVar7 + 1;
    pbVar5 = pbVar5 + 1;
  } while (iVar7 < 3);
  iVar7 = 0;
  piVar4 = (int *)((g_00441FA0 + 0x30));
  iVar2 = (*(u32 *)(g_004125E0 + 0x14)) + (*(u32 *)(g_004125E0 + 0x1C));
  do {
    iVar3 = 0;
    piVar6 = piVar4;
    do {
      if ((int)param_5 < *piVar6) break;
      func_002C5930(uVar1,1,param_1 + (*(u32 *)(g_004125E0 + 0x10)) + iVar7 * (*(u32 *)(g_004125E0 + 0x18)),
                   param_2 + iVar2 + iVar3 * (*(u32 *)(g_004125E0 + 0x1C)),0,param_4,param_3, 0x14, 0x14);
      iVar3 = iVar3 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar3 < 2);
    iVar7 = iVar7 + 1;
    piVar4 = piVar4 + 2;
    if (3 < iVar7) {
      param_1 = param_1 + (*(u32 *)(g_004125E0 + 0x10));
      func_002C5930(uVar1,3,param_1,param_2 + (*(u32 *)(g_004125E0 + 0x24)),0,param_4,param_3, 0x14, 0x14);
      func_002C5930(uVar1,0,param_1 + 0x16,param_2 + (*(u32 *)(g_004125E0 + 0x24)),0,param_4,param_3, 0x14, 0x14);
      func_002C5930(uVar1,3,param_1,param_2 + (*(u32 *)(g_004125E0 + 0x34)) + (*(u32 *)(g_004125E0 + 0x3C)),0,param_4,param_3, 0x14, 0x14);
      func_002C5930(uVar1,1,param_1 + 0x16,param_2 + (*(u32 *)(g_004125E0 + 0x34)) + (*(u32 *)(g_004125E0 + 0x3C)),0,param_4,param_3, 0x14, 0x14);
      return;
    }
  } while( true );
}

/* 0x002D2160, 0x630 bytes. */
void func_002D2160(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int iStack_40;
    int iVar2;
    int iVar3;
    int iVar5;
    u8 * pbVar4;
    u32 uVar1;

  
  uVar1 = (*(u32 *)(g_00799A68 + 0x0));
  iVar2 = 0;
  pbVar4 = (g_00441F80 + 0x0);
  do {
    if (*pbVar4 <= param_5) {
      func_002918B0(param_1 + (*(u32 *)(g_00412620 + 0x0)) + iVar2 * (*(u32 *)(g_00412620 + 0x8)) + 0x10,param_2 + (*(u32 *)(g_00412620 + 0x4)) + 2,
                   0x18,0x10,param_3,param_4);
    }
    iVar2 = iVar2 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar2 < 7);
  iVar2 = 0;
  pbVar4 = (g_00441F80 + 0x8);
  do {
    if (*pbVar4 <= param_5) {
      func_00291CF0(param_1 + (*(u32 *)(g_00412620 + 0x0)) + iVar2 * (*(u32 *)(g_00412620 + 0x8)) + 8,param_2 + (*(u32 *)(g_00412620 + 0x4)) + 6,0x20
                   ,0x20,param_3,param_4);
    }
    iVar2 = iVar2 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar2 < 3);
  iVar2 = 0;
  pbVar4 = (g_00441F80 + 0x10);
  do {
    if (*pbVar4 <= param_5) {
      func_00291AD0(param_1 + (*(u32 *)(g_00412620 + 0x10)) + iVar2 * (*(u32 *)(g_00412620 + 0x18)) + 2,param_2 + (*(u32 *)(g_00412620 + 0x14)) + 8,0x10
                   ,0x18,param_3,param_4);
    }
    iVar2 = iVar2 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar2 < 4);
  iVar2 = 0;
  pbVar4 = (g_00441F80 + 0x18);
  do {
    if (*pbVar4 <= param_5) {
      func_002918B0(param_1 + (*(u32 *)(g_00412620 + 0x20)) + 0x26 + iVar2 * (*(u32 *)(g_00412620 + 0x28)),param_2 + (*(u32 *)(g_00412620 + 0x24)) + 2,
                   0x18,0x10,param_3,param_4);
      func_002918B0(param_1 + (*(u32 *)(g_00412620 + 0x30)) + 0x26 + iVar2 * (*(u32 *)(g_00412620 + 0x28)),param_2 + (*(u32 *)(g_00412620 + 0x34)) + 2,
                   0x18,0x10,param_3,param_4);
    }
    iVar3 = (*(u32 *)(g_00412620 + 0x0));
    iVar2 = iVar2 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar2 < 2);
  param_4 = param_4 & 0xff;
  iVar2 = param_2 + (*(u32 *)(g_00412620 + 0x4));
  func_002C5930(uVar1,0,param_1 + (*(u32 *)(g_00412620 + 0x0)),iVar2,0,param_4,param_3, 0x14, 0x14);
  iVar5 = 0;
  pbVar4 = (g_00441F80 + 0x0);
  do {
    if (param_5 < *pbVar4) break;
    iVar3 = iVar3 + (*(u32 *)(g_00412620 + 0x8));
    func_002C5930(uVar1,0,param_1 + iVar3,iVar2,0,param_4,param_3, 0x14, 0x14);
    iVar5 = iVar5 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar5 < 7);
  iVar2 = (*(u32 *)(g_00412620 + 0x10));
  iVar3 = param_2 + (*(u32 *)(g_00412620 + 0x14));
  func_002C5930(uVar1,1,param_1 + (*(u32 *)(g_00412620 + 0x10)),iVar3,0,param_4,param_3, 0x14, 0x14);
  iVar5 = 0;
  pbVar4 = (g_00441F80 + 0x8);
  do {
    if (param_5 < *pbVar4) break;
    iVar2 = iVar2 + (*(u32 *)(g_00412620 + 0x18));
    func_002C5930(uVar1,1,param_1 + iVar2,iVar3,0,param_4,param_3, 0x14, 0x14);
    iVar5 = iVar5 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar5 < 3);
  iVar3 = 0;
  pbVar4 = (g_00441F80 + 0x10);
  iVar2 = (*(u32 *)(g_00412620 + 0x14)) + (*(u32 *)(g_00412620 + 0x1C));
  do {
    if (param_5 < *pbVar4) break;
    func_002C5930(uVar1,1,param_1 + (*(u32 *)(g_00412620 + 0x10)) + iVar3 * (*(u32 *)(g_00412620 + 0x18)),param_2 + iVar2,0,param_4,
                 param_3, 0x14, 0x14);
    iVar3 = iVar3 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iVar3 < 4);
  iVar2 = (*(u32 *)(g_00412620 + 0x10));
  iVar3 = param_1 + (*(u32 *)(g_00412620 + 0x10));
  func_002C5930(uVar1,3,iVar3,param_2 + (*(u32 *)(g_00412620 + 0x24)),0,param_4,param_3, 0x14, 0x14);
  func_002C5930(uVar1,0,iVar3 + 0x16,param_2 + (*(u32 *)(g_00412620 + 0x24)),0,param_4,param_3, 0x14, 0x14);
  func_002C5930(uVar1,3,iVar3,param_2 + (*(u32 *)(g_00412620 + 0x34)),0,param_4,param_3, 0x14, 0x14);
  func_002C5930(uVar1,1,iVar3 + 0x16,param_2 + (*(u32 *)(g_00412620 + 0x34)),0,param_4,param_3, 0x14, 0x14);
  iStack_40 = 0;
  pbVar4 = (g_00441F80 + 0x18);
  do {
    if (*pbVar4 <= param_5) {
      iVar2 = iVar2 + (*(u32 *)(g_00412620 + 0x28));
      iVar3 = param_1 + iVar2;
      func_002C5930(uVar1,3,iVar3,param_2 + (*(u32 *)(g_00412620 + 0x24)),0,param_4,param_3, 0x14, 0x14);
      func_002C5930(uVar1,0,iVar3 + 0x16,param_2 + (*(u32 *)(g_00412620 + 0x24)),0,param_4,param_3, 0x14, 0x14);
      func_002C5930(uVar1,3,iVar3,param_2 + (*(u32 *)(g_00412620 + 0x34)),0,param_4,param_3, 0x14, 0x14);
      func_002C5930(uVar1,1,iVar3 + 0x16,param_2 + (*(u32 *)(g_00412620 + 0x34)),0,param_4,param_3, 0x14, 0x14);
    }
    iStack_40 = iStack_40 + 1;
    pbVar4 = pbVar4 + 1;
  } while (iStack_40 < 2);
  return;
}

/* 0x002D8DA0, 0x140 bytes. */
void func_002D8DA0(u8 *param_1)
{
    u8 auStack_100[19];
    u8 auStack_80[128];
    int bStack_ed;
    int iVar1;
    u8 * puVar2;
    unsigned long long uVar3;

  
  iVar1 = *(int *)(param_1 + 100);
  uVar3 = 10;
  if (iVar1 == 9) {
    uVar3 = 2;
  }
  else if (iVar1 == 7) {
    func_0022DD80(*(u32 *)(param_1 + 0xc),0x50);
    uVar3 = 4;
  }
  else if (iVar1 == 5) {
    func_0022DDC0(0,0);
    uVar3 = 3;
  }
  else {
    if (iVar1 != 1) {
      if (iVar1 != 4) goto LAB_002d8ebc;
      uVar3 = func_0022DBE0(*(int *)(param_1 + 0x5c) + -1);
      func_00120928(auStack_100,PS2_PTR(uVar3));
      func_001204B0(auStack_80,PS2_PTR(0x442778),auStack_100,auStack_100);
      *(u32 *)(param_1 + 0x60) = bStack_ed - 0x30;
      *(u32 *)((bStack_ed - 0x30) * 4 + param_1 + 0x20) = 1;
      func_0022DE00(1,(const char *)(auStack_80));
      uVar3 = 1;
    }
    if (g_0045D5EC == 0) {
      puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C1C4));
    }
    else {
      puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)g_0043C27C));
    }
    func_001204B0(PS2_PTR(*(u32 *)(param_1 + 0x24)),PS2_PTR(0x4426b0),puVar2);
  }
LAB_002d8ebc:
  func_0022DD70(uVar3);
  func_0022DD50();
  return;
}

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* 0x002E6800, 0x248 bytes. */
void func_002E6800(int param_1, int param_2, int param_3, int param_4)
{
    float fStack_4;
    float fStack_8;
    int iVar2;
    int iVar4;
    u32 uVar1;
    unsigned long long uVar3;

  
  func_00191200(&fStack_8,(void *)PS2_PTR(param_4));
  uVar1 = (int)fStack_8 / 1000;
  iVar4 = (int)param_1;
  if ((param_2 < 0) || (4 < param_2)) {
    if ((4 < param_2) && (param_2 < 6)) {
      if (param_1 == 0) {
        iVar2 = (uVar1 & 0xff) - 0x33;
      }
      else {
        iVar2 = (uVar1 & 0xff) - 0x42;
      }
      *(u8 *)PS2_PTR(((((int)(((int)fStack_4 / 1000 & 0xffU) + 1) >> 1) + -0x1a) * 3 + iVar2 + iVar4 * 0x30 +
       0x5bd6c4)) = 1;
      uVar1 = *(u32 *)PS2_PTR((iVar4 * 0xc0 + 0x6a3aec));
      *(int *)PS2_PTR((iVar4 * 4 + 0x5bd6bc)) = *(int *)PS2_PTR((iVar4 * 4 + 0x5bd6bc)) + 3;
      *(u32 *)PS2_PTR((iVar4 * 0xc0 + 0x6a3aec)) = uVar1 & 0xffdfffff;
    }
  }
  else {
    if (param_2 == 4) {
      uVar3 = 10;
    }
    else if (param_2 == 3) {
      uVar3 = 0x14;
    }
    else if (param_2 == 2) {
      uVar3 = 0x1e;
    }
    else if (param_2 == 1) {
      uVar3 = 0xf;
    }
    else if (param_2 == 0) {
      uVar3 = 10;
    }
    else {
      uVar3 = 0;
    }
    func_002E67B0(param_1,uVar3);
    if (param_3 == 0) {
      if (param_1 == 0) {
        iVar2 = (uVar1 & 0xff) - 0x33;
      }
      else {
        iVar2 = (uVar1 & 0xff) - 0x47;
      }
      *(u8 *)PS2_PTR(((((int)fStack_4 / 1000 & 0xffU) - 0x1f) * 3 + iVar2 + iVar4 * 0x30 + 0x5bd6c4))
           = 1;
    }
  }
  return;
}

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

/* 0x0037F610, 0x544 bytes. */
void func_0037F610(int param_1, int param_2, int param_3, int param_4, int *param_5)
{
    u8 auStack_10[16];
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    long long lVar3;
    u32 uVar1;
    unsigned long long uVar2;
    unsigned long long uVar4;

  
  func_002C7310(param_2,param_3,0,0xc4,0x114,0x80,1);
  uVar2 = func_002F8F20(param_4);
  uVar1 = (u32)uVar2;
  iVar5 = (int)param_2;
  iVar8 = (int)param_3;
  func_00382690(iVar5 + 0x10,iVar8 + 6,0,0x28,0x2d,1,uVar2);
  uVar2 = func_002F6850(uVar1);
  func_00383880(param_1,uVar2,iVar5 + 0x42,iVar8 + 0xc,0,-1,-1,1, 0x80);
  func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x51,iVar5 + 0x10,iVar8 + 0x2e,0,0x28,0x18,0, 0, 0x28, 0x18, 0x80, 1, 0);
  uVar2 = PS2_ADDR(func_002F2890(uVar1));
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  func_00146B40((const unsigned char *)PS2_PTR(uVar2),iVar5 + 0x38,iVar8 + 0x32,0x7a,0x10,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  func_002CA490(iVar5 + 8,iVar8 + 0x46,0,0xb4,3,0x80,1);
  iVar9 = 0;
  iVar7 = iVar8 + 0x4a;
  iVar6 = iVar8 + 0x60;
  do {
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x120,iVar5 + 0x14,iVar7,0,0x38,0x18,0, 0x18, 0x38, 0x18, 0x80, 1, 0);
    func_002CA490(iVar5 + 0x14,iVar6,0,0x9c,3,0x80,1);
    iVar9 = iVar9 + 1;
    iVar7 = iVar7 + 0x18;
    iVar6 = iVar6 + 0x18;
  } while (iVar9 < 5);
  uVar2 = func_002F5CC0(uVar1);
  uVar2 = PS2_ADDR(func_0030ABF0(uVar2));
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  func_00146B40((const unsigned char *)PS2_PTR(uVar2),iVar5 + 0x4c,iVar8 + 0x4e,0x58,0x10,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  lVar3 = func_00327D50();
  if (param_4 == lVar3) {
    uVar2 = func_002FB430(param_4);
    uVar4 = func_00327E50();
    func_001204B0(auStack_10,PS2_PTR(0x459548),uVar2,uVar4);
  }
  else {
    uVar2 = func_002FB430(param_4);
    func_001204B0(auStack_10,PS2_PTR(0x459550),uVar2);
  }
  func_002C5020(16.0f,(char *)(auStack_10),iVar5 + 0xa8,iVar8 + 0x67,1,0,6);
  uVar2 = func_002FB470(param_4);
  func_001204B0(auStack_10,PS2_PTR(0x459550),uVar2);
  func_002C5020(16.0f,(char *)(auStack_10),iVar5 + 0xa8,iVar8 + 0x7f,1,0,6);
  uVar2 = func_002FB3B0(param_4);
  func_001204B0(auStack_10,PS2_PTR(0x459550),uVar2);
  func_002C5020(16.0f,(char *)(auStack_10),iVar5 + 0xa8,iVar8 + 0x97,1,0,6);
  uVar2 = func_002FABC0(param_4);
  func_001204B0(auStack_10,PS2_PTR(0x459550),uVar2);
  func_002C5020(16.0f,(char *)(auStack_10),iVar5 + 0xa8,iVar8 + 0xaf,1,0,6);
  iVar6 = 0;
  iVar7 = iVar8 + 200;
  iVar8 = iVar8 + 0xc4;
  do {
    func_003B4FE0(iVar6,iVar5 + 0x30,iVar7,0,1);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x120,iVar5 + 0x44,iVar8,0,0x38,0x18,0, 0x90, 0x38, 0x18, 0x80, 1, 0);
    func_001204B0(auStack_10,PS2_PTR(0x459550),*param_5 / 100 + 1);
    func_002C4F40(16.0f,(char *)(auStack_10),iVar5 + 0x80,iVar7,1,0,6);
    iVar6 = iVar6 + 1;
    iVar7 = iVar7 + 0x16;
    iVar8 = iVar8 + 0x16;
    param_5 = param_5 + 1;
  } while (iVar6 < 3);
  return;
}

/* 0x0037FD50, 0xAC0 bytes. */
void func_0037FD50(int param_1, int param_2, int param_3, int param_4)
{
    u32 auStack_10[4];
    u32 auStack_20[4];
    u8 auStack_40[16];
    int bVar1;
    int iStack_60;
    int iVar10;
    int iVar11;
    int iVar12;
    int iVar14;
    int iVar15;
    int iVar16;
    int iVar2;
    long long lVar4;
    long long lVar7;
    u32 * puVar13;
    u32 * puVar3;
    u32 * puVar9;
    u32 uStack_28;
    u32 uStack_2c;
    u32 uStack_30;
    unsigned long long uVar5;
    unsigned long long uVar6;
    u32 uVar8;

  
  iVar15 = 0;
  uVar8 = (u32)param_4;
  iStack_60 = 0;
  iVar2 = func_0030C660(param_4);
  puVar3 = (u32 *)func_002F7B10();
  iVar10 = 0;
  if (0 < iVar2) {
    puVar9 = auStack_20;
    puVar13 = auStack_10;
    do {
      lVar4 = func_002F3DC0(*puVar3);
      if (lVar4 == 1) {
        *puVar9 = *puVar3;
        iStack_60 = iStack_60 + 1;
        puVar9 = puVar9 + 1;
      }
      else {
        iVar15 = iVar15 + 1;
        *puVar13 = *puVar3;
        puVar13 = puVar13 + 1;
      }
      iVar10 = iVar10 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar10 < iVar2);
  }
  func_002C7310(param_2,param_3,0,0x180,0xd0,0x80,1);
  iVar12 = (int)param_2;
  iVar11 = (int)param_3;
  func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x51,iVar12 + 0x10,iVar11 + 0xc,0,0x28,0x18,0, 0x18, 0x28, 0x18, 0x80, 1, 0);
  uVar5 = PS2_ADDR(func_0030ABF0(uVar8));
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;
  func_00146270((const unsigned char *)PS2_PTR(uVar5),iVar12 + 0x38,iVar11 + 0xe,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  func_002CA490(iVar12 + 8,iVar11 + 0x24,0,0x170,3,0x80,1);
  func_002CA060(iVar12 + 0xc0,iVar11 + 0x26,0,1,0x9c,0x80,1);
  iVar2 = 0;
  iVar10 = iVar11 + 0x26;
  puVar3 = auStack_10;
  iVar14 = iVar11 + 0x28;
  iVar16 = iVar11 + 0x38;
  do {
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x51,iVar12 + 0x10,iVar10,0,0x28,0x18,0, 0x30, 0x28, 0x18, 0x80, 1, 0);
    if (iVar2 < iVar15) {
      uVar5 = PS2_ADDR(func_002F2890(*puVar3));
      (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
      (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
      (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
      (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
      (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
      (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
      func_00146B40((const unsigned char *)PS2_PTR(uVar5),iVar12 + 0x38,iVar14,0x7a,0x10,1,0);
      (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
      (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
      (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
      (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
      (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
      (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
      func_00380990(param_1,*puVar3,iVar12 + 0x38,iVar16);
    }
    iVar2 = iVar2 + 1;
    iVar10 = iVar10 + 0x1a;
    puVar3 = puVar3 + 1;
    iVar14 = iVar14 + 0x1a;
    iVar16 = iVar16 + 0x1a;
  } while (iVar2 < 3);
  func_002CA490(iVar12 + 0x10,iVar11 + 0x79,0,0xb0,3,0x80,1);
  iVar2 = 0;
  iVar10 = iVar11 + 0x7c;
  puVar3 = auStack_20;
  iVar15 = iVar11 + 0x7e;
  iVar14 = iVar11 + 0x8e;
  do {
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x51,iVar12 + 0x10,iVar10,0,0x28,0x18,0, 0x48, 0x28, 0x18, 0x80, 1, 0);
    if (iVar2 < iStack_60) {
      uVar5 = PS2_ADDR(func_002F2890(*puVar3));
      (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
      (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
      (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
      (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
      (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
      (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
      func_00146B40((const unsigned char *)PS2_PTR(uVar5),iVar12 + 0x38,iVar15,0x7a,0x10,1,0);
      (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
      (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
      (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
      (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
      (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
      (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
      func_00380990(param_1,*puVar3,iVar12 + 0x38,iVar14);
    }
    iVar2 = iVar2 + 1;
    iVar10 = iVar10 + 0x1a;
    puVar3 = puVar3 + 1;
    iVar15 = iVar15 + 0x1a;
    iVar14 = iVar14 + 0x1a;
  } while (iVar2 < 3);
  func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x51,iVar12 + 200,iVar11 + 0xc,0,0x28,0x18,0, 0, 0x28, 0x18, 0x80, 1, 0);
  uVar5 = func_0030AFF0(uVar8);
  uVar5 = func_002F8F20(uVar5);
  uVar5 = PS2_ADDR(func_002F2890(uVar5));
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41a00000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41a00000;
  func_00146B40((const unsigned char *)PS2_PTR(uVar5),iVar12 + 0xf0,iVar11 + 0xe,0x7a,0x14,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  iVar15 = 0;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  iVar10 = iVar11 + 0x28;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  iVar2 = iVar11 + 0x3e;
  do {
    uStack_30 = (*(u32 *)(g_00417468 + 0x0));
    uStack_2c = (*(u32 *)(g_00417468 + 0x4));
    uStack_28 = (*(u32 *)(g_00417468 + 0x8));
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x122,iVar12 + 200,iVar10,0,0x38,0x18,0, *(int *)(g_00417468 + iVar15 * 4) * 0x18, 0x38, 0x18, 0x80, 1, 0);
    func_002CA490(iVar12 + 200,iVar2,0,0xa8,3,0x80,1);
    iVar15 = iVar15 + 1;
    iVar10 = iVar10 + 0x18;
    iVar2 = iVar2 + 0x18;
  } while (iVar15 < 3);
  uVar5 = func_0030AD80(uVar8);
  uVar6 = func_0030AE80(uVar8);
  func_001204B0(auStack_40,PS2_PTR(0x459548),uVar5,uVar6);
  func_002C5020(16.0f,(char *)(auStack_40),iVar12 + 0x164,iVar11 + 0x2c,1,0,6);
  uVar5 = func_0030B090(uVar8);
  uVar6 = func_0030ACE0(uVar8);
  func_001204B0(auStack_40,PS2_PTR(0x459548),uVar5,uVar6);
  func_002C5020(16.0f,(char *)(auStack_40),iVar12 + 0x164,iVar11 + 0x44,1,0,6);
  lVar4 = func_0032EB10();
  if (lVar4 == 0) {
    lVar4 = func_00327D50();
    bVar1 = false;
    if (-1 < lVar4) {
      lVar7 = func_0030AB90();
      bVar1 = lVar4 < lVar7;
    }
    if (!bVar1) {
      func_001204B0(auStack_40, PS2_PTR(0x459560));
      goto LAB_003804a8;
    }
  }
  uVar5 = func_002F7D90(6,0x2f8500,uVar8,0,0,0);
  func_001204B0(auStack_40,PS2_PTR(0x459550),uVar5);
LAB_003804a8:
  func_002C5020(16.0f,(char *)(auStack_40),iVar12 + 0x164,iVar11 + 0x5c,1,0,6);
  func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x122,iVar12 + 200,iVar11 + 0x70,0,0x38,0x18,0, 0x60, 0x38, 0x18, 0x80, 1, 0);
  iVar2 = func_0030AC90(uVar8,0);
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  func_00146B40(((u8 *)PS2_PTR(((ps2ptr *)g_0042D3E0)[iVar2])),iVar12 + 0x104,iVar11 + 0x76,0x80,0x10,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  uVar5 = func_0030AC90(uVar8,1);
  uVar5 = PS2_ADDR(func_00372E10(uVar5));
  (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  func_00146B40((const unsigned char *)PS2_PTR(uVar5),iVar12 + 0x104,iVar11 + 0x8a,0x80,0x10,1,0);
  (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
  (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
  (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
  (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
  func_002CA490(iVar12 + 200,iVar11 + 0x9c,0,0xa8,3,0x80,1);
  func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x122,iVar12 + 200,iVar11 + 0x9c,0,0x38,0x18,0, 0x78, 0x38, 0x18, 0x80, 1, 0);
  iVar2 = 0;
  iVar10 = iVar12 + 0x104;
  do {
    lVar4 = func_0030B240(uVar8,iVar2 + 1);
    if (lVar4 == 2) {
      func_001ABE40((unsigned char *)PS2_PTR(param_1),iVar2 + 0x124,iVar10,iVar11 + 0x9d,0,0x18,0x14,0x80, 1, 0);
      iVar10 = iVar10 + 0x1a;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  func_002CA490(iVar12 + 200,iVar11 + 0xb2,0,0xa8,3,0x80,1);
  func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x122,iVar12 + 200,iVar11 + 0xb4,0,0x38,0x18,0, 0x90, 0x38, 0x18, 0x80, 1, 0);
  lVar4 = func_0030B240(uVar8,0);
  if (lVar4 == 2) {
    func_001ABE40((unsigned char *)PS2_PTR(param_1),0x123,iVar12 + 0x104,iVar11 + 0xb5,0,0x18,0x14,0x80, 1, 0);
  }
  return;
}
/* MISSING ['0x417468', '0x41746c', '0x417470'] */

/* 0x0038ED90, 0x6E8 bytes. */
void func_0038ED90(void)
{
    u8 auStack_100[256];
    int iVar12;
    u8 * iVar3;
    int iVar4;
    u8 * iVar5;
    long long lVar6;
    int * piVar11;
    int uVar1;
    int uVar10;
    int uVar2;
    unsigned long long uVar7;
    unsigned long long uVar8;
    unsigned long long uVar9;

  
  iVar3 = func_00390940();
  iVar4 = func_0038E730();
  iVar5 = (u8 *)PS2_PTR(func_0038E750());
  func_0038E770();
  if (*(int *)(iVar3 + 0x8e6c) == 6) {
    iVar12 = 0;
  }
  else if (*(int *)(iVar3 + 0x8e6c) == 7) {
    iVar12 = 1;
  }
  else {
    iVar12 = 0;
  }
  if (((*(u8 *)(g_0050074C + 0x18)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0x19)) & 1) != 1) {
    uVar1 = 0;
  }
  else {
    uVar1 = (*(u16 *)(g_0050074C + 0x0));
  }
  if (((*(u8 *)(g_0050074C + 0x18)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0x19)) & 1) != 1) {
    uVar2 = 0;
  }
  else {
    uVar2 = (*(u16 *)(g_0050074C + 0x2));
  }
  piVar11 = (int *)PS2_PTR((iVar4 + iVar12 * 4 + 0x30));
  func_002F7B10();
  lVar6 = func_00102960(0);
  if (((lVar6 != 0) && (lVar6 = func_003DC2D0(0x13), lVar6 == 0)) &&
     (lVar6 = func_003DC2D0(0x14), lVar6 == 0)) {
    if (((*(u8 *)(g_0050074C + 0xA0)) & 1) == 0 || ((*(u8 *)(g_0050074C + 0xA1)) & 1) != 1) {
      uVar10 = 0;
    }
    else {
      uVar10 = (*(u16 *)(g_0050074C + 0x88));
    }
    if (((uVar10 & 0x800) == 0) || (iVar12 != 0)) {
      if ((uVar1 & 0x40) == 0) {
        if ((uVar1 & 0x10) == 0) {
          if (((uVar1 & 0x80) == 0) || (*piVar11 == 8)) {
            if ((uVar2 & 0x4000) == 0) {
              if ((uVar2 & 0x1000) != 0) {
                if (*piVar11 < 1) {
                  if ((uVar1 & 0x1000) != 0) {
                    func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
                    *piVar11 = 8;
                  }
                }
                else {
                  func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
                  *piVar11 = *piVar11 + -1;
                }
              }
            }
            else if (*piVar11 < 8) {
              func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
              *piVar11 = *piVar11 + 1;
            }
            else if ((uVar1 & 0x4000) != 0) {
              func_0023AD10(0,0,0x2cdc,0x2cdc,0x1000);
              *piVar11 = 0;
            }
          }
          else {
            uVar7 = func_0038E880(*piVar11);
            lVar6 = func_00362160(iVar12,uVar7);
            if ((lVar6 != 0x252) && ((iVar12 != 1 || (*piVar11 != 0)))) {
              func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);
              uVar7 = func_0038E880(*piVar11);
              func_00362110(iVar12,uVar7,0x252);
              uVar7 = func_0038E880(*piVar11);
              func_00362220(iVar12,uVar7,0);
              uVar7 = func_0038E880(*piVar11);
              func_003621B0(iVar12,uVar7,0);
              if (*piVar11 == 0) {
                func_00362990(iVar12,0x2f9);
              }
              else if (((*piVar11 == 1) && (iVar12 == 0)) && (uVar8 = func_00362320(0), uVar8 < 8)) {
                func_003622F0(1,8);
              }
            }
          }
        }
        else {
          func_0023AD10(2,0,0x2cdc,0x2cdc,0x1000);
          if (*(int *)(iVar3 + 0x8e6c) == 6) {
            func_00390950();
          }
          else if (*(int *)(iVar3 + 0x8e6c) == 7) {
            func_0038E7C0(1);
          }
        }
      }
      else if (*piVar11 == 8) {
        uVar7 = func_00362320(0);
        lVar6 = func_00362160(iVar12,uVar7);
        if (lVar6 == 0x252) {
          func_0023AD10(4,0,0x2cdc,0x2cdc,0x1000);
        }
        else {
          func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);
          if (*(int *)(iVar3 + 0x8e6c) == 6) {
            func_0038E7C0(0);
          }
          else if (*(int *)(iVar3 + 0x8e6c) == 7) {
            uVar8 = func_00362320(1);
            if (uVar8 < 8) {
              (*(u32 *)(g_00669F60 + 0x0)) = (*(u32 *)(g_00669F60 + 0x0)) & 0xfffffffe | 2;
            }
            func_0017DF10();
            func_001B8F60(0,6,8);
            *(u32 *)(iVar3 + 0x8e6c) = 9;
            *(u32 *)(iVar3 + 0x8eb8) = 0;
          }
        }
      }
      else if (((iVar12 == 0) && (*(int *)((u8 *)PS2_PTR(iVar4) + 0x30) == 1)) &&
              (uVar8 = func_00362320(1), uVar8 < 8)) {
        func_0023AD10(4,0,0x2cdc,0x2cdc,0x1000);
      }
      else {
        iVar4 = iVar12 * 4 + iVar4;
        uVar7 = func_0038E8F0(*(u32 *)((u8 *)PS2_PTR(iVar4) + 0x30));
        lVar6 = func_0038E940(iVar12,uVar7);
        if (lVar6 == 0) {
          func_0023AD10(4,0,0x2cdc,0x2cdc,0x1000);
          uVar7 = PS2_ADDR(func_00372530());
          func_001204B0(auStack_100,PS2_PTR(uVar7));
          func_001B8BF0();
          func_001AE9F0(0,(const char *)(auStack_100),1);
          func_001AFC50(0);
        }
        else {
          func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);
          *(u32 *)(iVar3 + 0x8e64) = *(u32 *)(iVar3 + 0x8e6c);
          *(u32 *)(iVar5 + 0x61f0) = 0;
          uVar7 = func_0038E8F0(*(u32 *)((u8 *)PS2_PTR(iVar4) + 0x30));
          uVar9 = func_0038E880(*piVar11);
          uVar9 = func_003620E0(iVar12,uVar9);
          func_003D96A0(uVar7,uVar9);
          func_0038E790();
        }
      }
    }
    else {
      func_003622F0(1,8);
      *(u32 *)((u8 *)PS2_PTR(iVar4) + 0x30) = 1;
      func_0038E940(0,0);
      func_0023AD10(1,0,0x2cdc,0x2cdc,0x1000);
      *(u32 *)(iVar5 + 0x61f0) = 1;
      uVar7 = func_003620E0(0, 1);
      func_003D96A0(0,uVar7);
      *(u32 *)(iVar3 + 0x8e64) = 6;
      func_0038E790();
    }
  }
  return;
}

/* MISSING ['0x7ba7f8'] */

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
