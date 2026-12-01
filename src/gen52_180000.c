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
void func_00297C00(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_00245ED0(int param_1, u8 *param_2);
void func_002A6430(void);
void func_003DAF70(void);
void func_0029D6F0(u8 *param_1);
void func_002456C0(int param_1, int param_2, int param_3);
void func_0038DC80(int param_1);
void func_002BFF70(u8 *param_1);
void func_002CF370(int param_1, u8 *param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
int func_002B89E0(int param_1);
void func_003DACA0(void);
void func_003DC300(void);
void func_00287A10(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_0017AA80(u8 *param_1, int param_2);
void func_00383A80(int param_1, int param_2, int p2, int p3, int p4, int p5, int p6);
void func_002281B0(int *param_1, int param_2);
void func_002C1DC0(void);
void func_0027A080(int param_1, u32 *param_2, int param_3, int param_4);
void func_002F0490(int param_1);
void func_0039EFB0(int param_1);
void func_002E05C0(int param_1, int param_2, int param_3);
void func_003BC150(void);
void func_002CDB70(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CD940(float param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int func_001EF900(u8 *param_1, u8 *param_2);
int func_0022CDA0(u8 *param_1, unsigned long long *param_2, int p2);
u8 * func_0029B100(int param_1);
void func_001BB7F0(int param_1);
int func_0022A480(u32 *param_1, u8 *param_2);
int func_0028CC20(int param_1, int param_2, int param_3, int param_4);
void func_00259400(u8 *param_1);
void func_002DC5C0(u8 *param_1);
int func_00206290(u8 *param_1);
void func_00298670(int param_1, u8 *param_2, int param_3, int param_4, int param_5);
void func_002A85F0(int param_1, int param_2, int param_3, int param_4);
void func_002D5CB0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
int func_00207830(u8 *param_1);
int func_002DC510(u8 *param_1, u32 *param_2);
void func_002E6070(int param_1, int param_2, int param_3, int param_4);
int func_002C1EF0(int *param_1);
void func_00288660(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6);
int func_0017E1A0(int *param_1, int param_2, float *param_3);
void func_002457D0(int param_1);
void func_0029D520(int param_1, int param_2, int param_3);
int func_0022C370(u8 *param_1, u8 *param_2, float *param_3, int param_4);
void func_001D1B50(u8 *param_1);
void func_002E74E0(void);
void func_0029BBC0(int param_1, int param_2, int param_3, int param_4, u8 *param_5, int param_6);
void func_002A5D70(int param_1, int param_2, int param_3, int p3, int p4, int p5);
void func_00247850(int param_1, int param_2);
void func_00286420(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8);
int func_0020CC60(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_00296930(int param_1, u8 *param_2, u8 *param_3);
int func_001EF6B0(u8 *param_1, u8 *param_2, int param_3, int param_4);
void func_0029C140(int param_1, int param_2, int p2);
void func_0029A610(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_002CD5E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int func_002863C0(int param_1, int param_2);
void func_00204920(void);
void func_00297530(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int func_002B8BC0(int param_1, u32 *param_2, int param_3);
void func_003EBE60(void);
void func_002861D0(int param_1, int param_2, int param_3, int param_4, int p4);
void func_00206080(u8 *param_1);
void func_0029BEC0(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_0029C690(int param_1, int param_2, int param_3);
void func_002B6120(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11);
int func_0022C9E0(u8 *param_1, int param_2, u8 *param_3, int *param_4);
void func_003E3ED0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_003EDD00(void);
void func_00288990(void);
void func_002CFF90(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_00256310(u8 *param_1);
void func_002474A0(void);
void func_002D3490(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
void func_003DDBD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10);
void func_002CFF50(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002CB550(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002875F0(int param_1, int param_2, u8 *param_3, u8 *param_4);
void func_003DF5C0(int param_1, int param_2, int param_3, u32 *param_4, u32 *param_5);
void func_0029C8B0(u8 *param_1);
void func_003765C0(void);
void func_00229140(void);
void func_001EC530(u8 *param_1);
void func_00247410(void);
void func_003764B0(void);
void func_003F0CE0(int param_1, int param_2, u8 *param_3, int param_4, int param_5, int param_6, int param_7);
void func_002AA8D0(int param_1, int param_2, int *param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);
void func_002ABB40(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_00381CA0(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_002ACEC0(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
int func_0022AF70(int *param_1, u8 *param_2);
int func_002B9190(int param_1, u32 *param_2, int param_3, int param_4, int param_5);
void func_002CFFD0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, u8 *param_8, int param_9, int param_10, int param_11, int param_12);
int func_001ED580(int param_1);
void func_002CFB80(int param_1, u8 *param_2, int param_3, int param_4, int param_5, u8 *param_6, int param_7);
int func_001ED100(int param_1, int param_2, int param_3);
void func_001C3800(u32 *param_1, int param_2);
void func_00258920(u8 *param_1);
void func_002B9CC0(int param_1);
void func_003D6F90(void);
void func_003B4180(int param_1, int param_2, int param_3, int param_4, int *param_5, u16 *param_6, u8 *param_7, int param_8);
void func_0039D9D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14);
void func_002478E0(int param_1, int param_2);
int func_001D77F0(void);
void func_0029C460(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_002D37C0(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002AC7F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
void func_003E3770(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_002D5C90(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
int func_002DF770(float param_1, u8 *param_2);
void func_00288AA0(void);
void func_003D47A0(int param_1, int param_2, int param_3, int param_4);
void func_002AB0E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int *param_8, int param_9, int param_10);
void func_003ED480(void);
void func_0028FB40(u8 *param_1);
void func_0027E220(int param_1, int param_2);
void func_001EC210(u8 *param_1);
int func_0027FC60(u8 *param_1);
void func_002D5CE0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10);
int func_00271E70(u8 *param_1);
void func_00296340(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_0022ECD0(int param_1);
void func_00245960(int param_1, int param_2);
void func_001EBFC0(u8 *param_1, int param_2);
void func_002AD0B0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void func_003D54C0(void);
void func_0029C930(u8 *param_1);
void func_003B69A0(void);
void func_003DE580(void);
void func_001C3890(float *param_1, int param_2);
int func_002C0EE0(int param_1);
int func_002456F0(u8 *param_1, int param_2, u32 *param_3, int param_4);
void func_002EFA70(u8 *param_1, u32 *param_2);
int func_002BCFA0(u8 *param_1, u8 *param_2, int param_3);
void func_0038B5C0(void);
void func_0029C2D0(int param_1, int param_2, int p2);
void func_0037DDD0(int param_1, int param_2, int param_3, int param_4);
void func_0029C800(int param_1, int param_2, u8 *param_3);
int func_002DF700(int param_1, int param_2);
void func_002B4BA0(int param_1, int param_2, int p2, int p3, int p4, int p5);
void func_002ACC30(int param_1, int param_2, int param_3, int param_4, u8 *param_5);
void func_002554B0(u8 *param_1);
void func_001887A0(u16 *param_1);
void func_002C98E0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9);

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
void func_001D78D0(int p0);
int func_001EE150(int param_1);
int func_00208470(u32 *param_1);
void func_00229340(int param_1, int param_2, int param_3);
int func_00229A40(u32 *param_1);
void func_0023F730(u8 *param_1, u8 *param_2, int param_3);
int func_00255620(u8 *param_1);
int func_00258AC0(u8 *param_1);
int func_00259740(u8 *param_1);
int func_002BCC00(u32 *param_1, int param_2);
void func_002CFF20(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
void func_002EF150(void);
void func_002EF180(void);
void func_002EF200(void);
void func_002EF300(int p0);
void func_002EF330(int p0);
void func_002EF360(int p0, int p1);
void func_0036EB40(int p0);
void func_0036FBE0(int param_1);
void func_0039AD50(int param_1, int param_2);
void func_003A53A0(int p0, int p1, int p2);
int func_003B9770(int param_1);
void func_003D4D20(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);

/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */

/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

/* 0x001882F0, 0x43C bytes. */
void func_001882F0(u16 *param_1)
{
    int zb_18[4];
    int zb_10[4];
    int zb_8[4];
    int bVar1;
    u8 * iVar4;
    int iVar6;
    int sVar3;
    u32 uVar2;
    u32 uVar5;

  
  uVar5 = 0;
  iVar4 = g_00693970;
  sVar3 = CONCAT11((char)param_1[1],(char)*param_1);
  (*(u8 *)((u8 *)zb_8 + 0)) = (u8)param_1[2];
  (*(u32 *)((u8 *)zb_8 + 1)) = (u8)param_1[3];
  (*(short *)((u8 *)zb_8 + 4)) = sVar3;
  do {
    uVar2 = *(u32 *)(iVar4 + 0x80);
    bVar1 = false;
    if (((uVar2 & 1) != 0) && ((uVar2 & 0x8c40002) == 0)) {
      bVar1 = true;
    }
    if ((bVar1) && ((uVar2 & 0x30) == 0)) {
      if ((uVar2 & 0x20000) == 0) {
        if (sVar3 == *(short *)(iVar4 + 0x40)) goto LAB_00188578;
        (*(u32 *)((u8 *)zb_10 + 4)) = CONCAT11(*(u8 *)(iVar4 + 0x49) / 5,*(u8 *)(iVar4 + 0x48) / 5);
        bVar1 = sVar3 == (*(u32 *)((u8 *)zb_10 + 4));
        (*(u32 *)((u8 *)zb_10 + 4)) = CONCAT11((char)((int)*(float *)(iVar4 + 0x34) / 5000),
                            (char)((int)*(float *)(iVar4 + 0x30) / 5000));
        if (sVar3 == (*(u32 *)((u8 *)zb_10 + 4)) || (bVar1 || sVar3 == *(short *)(iVar4 + 0x42))) {
          *(unsigned long long *)(iVar4 + 0x30) = *(unsigned long long *)(iVar4 + 0x28);
          *(u32 *)(iVar4 + 0x84) = *(u32 *)(iVar4 + 0x84) | 0x10;
        }
      }
      else {
        bVar1 = false;
        for (iVar6 = *(int *)(iVar4 + 0x14) * 0xc0 + 0x6a3a30; iVar6 != 0;
            iVar6 = *(int *)((u8 *)PS2_PTR(iVar6) + 4)) {
          func_00191200(((void *)((u8 *)zb_18 + 0)),(void *)PS2_PTR(*(int *)((u8 *)PS2_PTR(iVar6) + 0x14) + 0x90));
          (*(u32 *)((u8 *)zb_10 + 4)) = CONCAT11((char)((int)(*(float *)((u8 *)zb_18 + 4)) / 5000),(char)((int)(*(float *)((u8 *)zb_18 + 0)) / 5000));
          if (sVar3 == (*(u32 *)((u8 *)zb_10 + 4))) {
            bVar1 = true;
            break;
          }
        }
        if (bVar1) {
LAB_00188578:
          func_001F1640((unsigned char *)(((void *)((u8 *)zb_8 + 0))),(short int *)(((void *)((u8 *)zb_10 + 0))));
          (*(float *)((u8 *)zb_18 + 0)) = (float)(*(u8 *)((u8 *)zb_10 + 0)) * 1000.0f + 500.0f;
          (*(float *)((u8 *)zb_18 + 4)) = (float)(*(u8 *)((u8 *)zb_10 + 1)) * 1000.0f + 500.0f;
          func_001864B0(*(u32 *)(iVar4 + 0x20),iVar4,((void *)((u8 *)zb_18 + 0)),1);
        }
      }
    }
    uVar5 = uVar5 + 1;
    iVar4 = iVar4 + 0x88;
    if (0x1ac < uVar5) {
      uVar5 = 0;
      iVar4 = g_006A95B0;
      do {
        if (((*(u32 *)(iVar4 + 0xb8) & 1) != 0) && (*(int *)(iVar4 + 0xc) == 0)) {
          func_00191200(((void *)((u8 *)zb_18 + 0)),(void *)PS2_PTR(*(int *)(iVar4 + 0x14) + 0x90));
          (*(u32 *)((u8 *)zb_10 + 4)) = CONCAT11((char)((int)(*(float *)((u8 *)zb_18 + 4)) / 5000),(char)((int)(*(float *)((u8 *)zb_18 + 0)) / 5000));
          if (sVar3 == (*(u32 *)((u8 *)zb_10 + 4))) {
            if ((*(u32 *)(iVar4 + 0xb8) & 0x60000) == 0) {
              func_00182960(iVar4);
            }
            else {
              func_001660C0((void *)PS2_PTR(*(u32 *)(iVar4 + 0x14)),
                           (float *)PS2_PTR((u32)((*(u32 *)(iVar4 + 0xb8) & 0x20000) == 0) * 0x630 + 0x574e20));
            }
          }
        }
        uVar5 = uVar5 + 1;
        iVar4 = iVar4 + 0xc0;
      } while (uVar5 < 0xf);
      return;
    }
  } while( true );
}

/* 0x0018AF30, 0x8CC bytes. */
void func_0018AF30(void)
{
    int bVar1;
    int bVar2;
    int bVar3;
    float fStack_4;
    float fStack_8;
    float fVar17;
    float fVar18;
    float fVar19;
    int iVar11;
    u8 * iVar12;
    int iVar13;
    u8 * iVar14;
    u8 * iVar15;
    int iVar5;
    int iVar6;
    float * pfVar9;
    u32 * puVar10;
    u32 uVar16;
    u32 uVar20;
    unsigned long long uVar4;
    u32 uVar7;
    u32 uVar8;

  
  iVar15 = g_005BA7E8;
  if ((*(u32 *)(g_005BBF0C + 0x0)) < 0x10) {
    iVar5 = (*(u32 *)(g_005BBF0C + 0x0)) * 0x170;
    if ((*(char *)(g_005BA7EB + iVar5) != '\0') ||
       ((*(u32 *)(g_005BBF0C + 0x4)) = (*(u32 *)(g_005BBF0C + 0x4)) + 1, 99 < (*(u32 *)(g_005BBF0C + 0x4)))) {
      uVar4 = func_0018ABB0((unsigned char *)PS2_PTR(0x5ba7e8));
      if (0xf < uVar4) {
        func_0018A870((unsigned char *)PS2_PTR(0x5ba7e8));
        (*(u32 *)(g_005BBF0C + 0x0)) = 0x10;
        return;
      }
      func_0018AB50((unsigned char *)PS2_PTR(0x5ba7e8), uVar4);
      iVar5 = uVar4;               /* (the original reads v0 left by the call: the index) */
      iVar5 = iVar5 * 0x170;
    }
    iVar14 = (u8 *)PS2_PTR(iVar5 + 0x5ba7e8);
    bVar1 = *(u8 *)(g_005BA7F4 + iVar5);
    pfVar9 = (float *)PS2_PTR((iVar5 + 0x5ba7f8));
    uVar16 = 0;
    if (bVar1 != 0) {
      do {
        func_001F0960(pfVar9,&fStack_4,&fStack_8);
        iVar11 = 0;
        iVar12 = g_0073DA20;
        do {
          bVar2 = *(u8 *)(iVar12 + 0x283);
          if ((bVar2 & 1) == 0) {
            iVar13 = *(int *)(iVar12 + g_70000150 * 4 + 8) + 0xb300;
            if ((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (iVar11 != 1)) {
              iVar6 = 0;
              do {
                if (*(long long *)((u8 *)PS2_PTR(iVar13) + 0x30) == 0) break;
                iVar6 = iVar6 + 1;
                iVar13 = iVar13 + 0x50;
              } while (iVar6 < 8);
              if (((bVar2 & 1) == 0) ||
                 (fVar18 = fStack_8 - *(float *)(iVar12 + 0x264),
                 fVar17 = fStack_4 - *(float *)(iVar12 + 0x260),
                 fVar19 = 50.0f / *(float *)(iVar12 + 0x244),
                 fVar17 * fVar17 + fVar18 * fVar18 < fVar19 * fVar19)) {
                fVar18 = fStack_4 * *(float *)(iVar12 + 0x244) + *(float *)(iVar12 + 0x250) + 0.0f;
                fVar19 = (*(float *)(iVar12 + 0x254) + 0.0f) - fStack_8 * *(float *)(iVar12 + 0x244);
                iVar6 = func_001020C0();
                fVar17 = ABS(((float)(iVar6 % 0x4b) * 2.0f) / 75.0f - 1.0f) * 84.0f;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x30) =
                     (long long)((int)(fVar18 - 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 - 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x40) =
                     (long long)((int)(fVar18 + 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 + 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                if (2.1474836e+09f <= fVar17) {
                  fVar17 = fVar17 - 2.1474836e+09f;
                }
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x20) = ((long long)(int)fVar17 & 0xffU) << 0x18 | 0x3f80000000dddddd
                ;
              }
            }
          }
          else {
            iVar13 = *(int *)(iVar12 + g_70000150 * 4 + 8) + 0xb300;
            if ((((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) || (iVar11 != 1)) {
              iVar6 = 0;
              do {
                if (*(long long *)((u8 *)PS2_PTR(iVar13) + 0x30) == 0) break;
                iVar6 = iVar6 + 1;
                iVar13 = iVar13 + 0x50;
              } while (iVar6 < 8);
              if (((bVar2 & 1) == 0) ||
                 (fVar18 = pfVar9[1] - *(float *)(iVar12 + 0x264),
                 fVar17 = *pfVar9 - *(float *)(iVar12 + 0x260),
                 fVar19 = 50.0f / *(float *)(iVar12 + 0x244),
                 fVar17 * fVar17 + fVar18 * fVar18 < fVar19 * fVar19)) {
                fVar18 = *pfVar9 * *(float *)(iVar12 + 0x244) + *(float *)(iVar12 + 0x250) + 0.0f;
                fVar19 = (*(float *)(iVar12 + 0x254) + 0.0f) - pfVar9[1] * *(float *)(iVar12 + 0x244)
                ;
                iVar6 = func_001020C0();
                fVar17 = ABS(((float)(iVar6 % 0x4b) * 2.0f) / 75.0f - 1.0f) * 84.0f;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x30) =
                     (long long)((int)(fVar18 - 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 - 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x40) =
                     (long long)((int)(fVar18 + 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 + 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                if (2.1474836e+09f <= fVar17) {
                  fVar17 = fVar17 - 2.1474836e+09f;
                }
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x20) = ((long long)(int)fVar17 & 0xffU) << 0x18 | 0x3f80000000dddddd
                ;
              }
            }
          }
          iVar11 = iVar11 + 1;
          iVar12 = iVar12 + 0x290;
        } while (iVar11 < 2);
        uVar16 = uVar16 + 1;
        pfVar9 = pfVar9 + 2;
      } while (uVar16 < bVar1);
    }
    bVar1 = *(u8 *)(g_005BA7F5 + iVar5);
    uVar16 = 0;
    if (bVar1 != 0) {
      do {
        iVar5 = *(int *)(iVar15 + 0x1704);
        iVar11 = *(int *)(iVar14 + 0x50) * 0x88;
        uVar7 = *(u32 *)(g_006939F0 + iVar11);
        bVar3 = false;
        if (((uVar7 & 1) != 0) && ((uVar7 & 0x8c40002) == 0)) {
          bVar3 = true;
        }
        if ((bVar3) && ((uVar7 & 4) == 0)) {
          bVar2 = *(u8 *)(g_006939E9 + iVar11);
          if ((uVar7 & 0x20000) == 0) {
            puVar10 = (u32 *)PS2_PTR((iVar11 + 0x693998));
          }
          else {
            puVar10 = (u32 *)PS2_PTR((iVar11 + 0x6939a0));
          }
          func_001F0960((float *)(puVar10),&fStack_4,&fStack_8);
          iVar11 = 0;
          iVar12 = g_0073DA20;
          uVar8 = (*(u32 *)(g_00669F60 + 0x0)) & 2;
          uVar7 = (*(u32 *)(g_00669F60 + 0x0)) & 2;
          do {
            if ((*(u8 *)(iVar12 + 0x283) & 1) == 0) {
              if (((uVar7 != 0) || (iVar11 != 1)) &&
                 (iVar13 = PS2_ADDR(iVar12 + iVar5 * 0x1c), 0 < *(int *)((u8 *)PS2_PTR(iVar13) + 0x160))) {
                *(float *)((u8 *)PS2_PTR(iVar13) + 0x170) = fStack_4;
                *(float *)((u8 *)PS2_PTR(iVar13) + 0x174) = fStack_8;
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x178) = (u32)bVar2;
              }
            }
            else {
              uVar20 = puVar10[1];
              if (((uVar8 != 0) || (iVar11 != 1)) &&
                 (iVar13 = PS2_ADDR(iVar12 + iVar5 * 0x1c), 0 < *(int *)((u8 *)PS2_PTR(iVar13) + 0x160))) {
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x170) = *puVar10;
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x174) = uVar20;
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x178) = (u32)bVar2;
              }
            }
            iVar11 = iVar11 + 1;
            iVar12 = iVar12 + 0x290;
          } while (iVar11 < 2);
        }
        else if (iVar5 != -1) {
          iVar11 = iVar5 * 0x1c;
          *(u32 *)(g_0073DB80 + iVar11) = 0;
          *(u32 *)(g_0073DB84 + iVar11) = 0;
          *(u32 *)(g_0073DB88 + iVar11) = 0;
          *(u32 *)(g_0073DB8C + iVar11) = 0;
          iVar5 = iVar5 * 0xf0;
          *(u32 *)(g_0073DB90 + iVar11) = 0xbf800000;
          *(u32 *)(g_0073DB94 + iVar11) = 0xbf800000;
          *(u32 *)(g_0073DB98 + iVar11) = 0;
          iVar12 = (u8 *)PS2_PTR((*(u32 *)(g_0073DA28 + 0x0)) + iVar5);
          *(unsigned long long *)(iVar12 + 0xabb0) = 0;
          *(unsigned long long *)(iVar12 + 0xabc0) = 0;
          *(unsigned long long *)(iVar12 + 0xac00) = 0;
          *(unsigned long long *)(iVar12 + 0xac10) = 0;
          *(unsigned long long *)(iVar12 + 0xac50) = 0;
          *(unsigned long long *)(iVar12 + 0xac60) = 0;
          iVar12 = (u8 *)PS2_PTR((*(u32 *)(g_0073DA28 + 0x4)) + iVar5);
          *(unsigned long long *)(iVar12 + 0xabb0) = 0;
          *(unsigned long long *)(iVar12 + 0xabc0) = 0;
          *(unsigned long long *)(iVar12 + 0xac00) = 0;
          *(unsigned long long *)(iVar12 + 0xac10) = 0;
          *(unsigned long long *)(iVar12 + 0xac50) = 0;
          *(unsigned long long *)(iVar12 + 0xac60) = 0;
          if (((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) {
            *(u32 *)(g_0073DE10 + iVar11) = 0;
            *(u32 *)(g_0073DE14 + iVar11) = 0;
            *(u32 *)(g_0073DE18 + iVar11) = 0;
            *(u32 *)(g_0073DE1C + iVar11) = 0;
            *(u32 *)(g_0073DE20 + iVar11) = 0xbf800000;
            *(u32 *)(g_0073DE24 + iVar11) = 0xbf800000;
            *(u32 *)(g_0073DE28 + iVar11) = 0;
            iVar11 = (*(u32 *)(g_0073DCB8 + 0x0)) + iVar5;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xabb0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xabc0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac00) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac10) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac50) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac60) = 0;
            iVar5 = (*(u32 *)(g_0073DCB8 + 0x4)) + iVar5;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xabb0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xabc0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac00) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac10) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac50) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac60) = 0;
          }
          *(u32 *)(iVar15 + 0x1704) = 0xffffffff;
        }
        uVar16 = uVar16 + 1;
        iVar15 = iVar15 + 4;
        iVar14 = iVar14 + 4;
      } while (uVar16 < bVar1);
    }
  }
  return;
}

/* 0x001EC3C0, 0x8C bytes. */
void func_001EC3C0(u8 *param_1)
{
    u8 * iVar3;
    long long lVar2;
    u32 uVar1;

  
  lVar2 = func_001F03E0(param_1);
  if (lVar2 == 0) {
    iVar3 = param_1;
    if ((*(u32 *)(iVar3 + 0x80) & 0x1800) == 0) {
      lVar2 = func_001EDE10(param_1,0);
      if (lVar2 == 0) {
        func_001ED580(PS2_ADDR(param_1));
      }
      else {
        *(int *)(iVar3 + 0x1c) = (int)lVar2;
        *(u32 *)(iVar3 + 0x84) = *(u32 *)(iVar3 + 0x84) | 0x10;
      }
    }
    else {
      uVar1 = func_001EDE10(param_1,*(u32 *)(iVar3 + 0x80) & 0x800);
      *(u32 *)(iVar3 + 0x1c) = uVar1;
      *(u32 *)(iVar3 + 0x84) = *(u32 *)(iVar3 + 0x84) | 0x10;
    }
  }
  return;
}

/* 0x001EC450, 0x8C bytes. */
void func_001EC450(u8 *param_1)
{
    u8 * iVar3;
    long long lVar2;
    u32 uVar1;

  
  lVar2 = func_001F03E0(param_1);
  if (lVar2 == 0) {
    iVar3 = param_1;
    if ((*(u32 *)(iVar3 + 0x80) & 0x1800) == 0) {
      lVar2 = func_001EDFB0(param_1,0);
      if (lVar2 == 0) {
        func_001ED580(PS2_ADDR(param_1));
      }
      else {
        *(int *)(iVar3 + 0x1c) = (int)lVar2;
        *(u32 *)(iVar3 + 0x84) = *(u32 *)(iVar3 + 0x84) | 0x10;
      }
    }
    else {
      uVar1 = func_001EDFB0(param_1,*(u32 *)(iVar3 + 0x80) & 0x800);
      *(u32 *)(iVar3 + 0x1c) = uVar1;
      *(u32 *)(iVar3 + 0x84) = *(u32 *)(iVar3 + 0x84) | 0x10;
    }
  }
  return;
}

/* 0x001EDE10, 0x194 bytes. */
int func_001EDE10(u8 *param_1, int param_2)
{
    int bVar3;
    int cVar1;
    int iVar5;
    int iVar7;
    long long lVar4;
    int * piVar6;
    int * piVar9;
    u32 uVar2;
    u32 uVar8;

  
  piVar9 = (int *)0x0;
  uVar8 = 0;
  iVar7 = 1;
  piVar6 = (int *)0x6a1d58;
  cVar1 = *(char *)(param_1 + 0x79);
  do {
    if ((piVar6[0x19] & 1U) != 0) {
      iVar5 = *piVar6;
      uVar2 = *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80);
      bVar3 = false;
      if (((uVar2 & 1) != 0) && ((uVar2 & 0x8c40002) == 0)) {
        bVar3 = true;
      }
      if (bVar3) {
        if (cVar1 != *(char *)((u8 *)PS2_PTR(iVar5) + 0x79)) {
          if (((*(u32 *)((u8 *)PS2_PTR(iVar5) + 0x84) & 2) == 0) && (*(char *)((u8 *)PS2_PTR(iVar5) + 0x7a) != '\x03')) {
            bVar3 = true;
          }
          else {
            bVar3 = false;
          }
          if (bVar3) {
            if ((uVar2 & 0x30) == 0) {
              if (((*(u32 *)(g_00669F60 + 0x0)) & 0xc) == 0) {
                iVar5 = piVar6[0x13];
              }
              else if (*(char *)((u8 *)PS2_PTR(iVar5) + 0x79) == '\0') {
                iVar5 = 0x15e;
              }
              else {
                iVar5 = 0x28a;
              }
              if (iVar7 < iVar5) {
                lVar4 = func_003498B0(param_1, (unsigned char *)PS2_PTR(*(int *)PS2_PTR(0x6A1D58)));
                if (lVar4 != 0) {
                  iVar7 = iVar5;
                  piVar9 = piVar6;
                }
              }
            }
          }
        }
      }
    }
    uVar8 = uVar8 + 1;
    piVar6 = piVar6 + 0x1a;
  } while (uVar8 < 0x47);
  return func_001ED100(PS2_ADDR(param_1),PS2_ADDR(piVar9),param_2);
}

/* 0x001EDFB0, 0x194 bytes. */
int func_001EDFB0(u8 *param_1, int param_2)
{
    int bVar3;
    int cVar1;
    int iVar5;
    int iVar7;
    long long lVar4;
    int * piVar6;
    int * piVar9;
    u32 uVar2;
    u32 uVar8;

  
  piVar9 = (int *)0x0;
  uVar8 = 0;
  iVar7 = 1000;
  piVar6 = (int *)0x6a1d58;
  cVar1 = *(char *)(param_1 + 0x79);
  do {
    if ((piVar6[0x19] & 1U) != 0) {
      iVar5 = *piVar6;
      uVar2 = *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x80);
      bVar3 = false;
      if (((uVar2 & 1) != 0) && ((uVar2 & 0x8c40002) == 0)) {
        bVar3 = true;
      }
      if (bVar3) {
        if (cVar1 != *(char *)((u8 *)PS2_PTR(iVar5) + 0x79)) {
          if (((*(u32 *)((u8 *)PS2_PTR(iVar5) + 0x84) & 2) == 0) && (*(char *)((u8 *)PS2_PTR(iVar5) + 0x7a) != '\x03')) {
            bVar3 = true;
          }
          else {
            bVar3 = false;
          }
          if (bVar3) {
            if ((uVar2 & 0x30) == 0) {
              if (((*(u32 *)(g_00669F60 + 0x0)) & 0xc) == 0) {
                iVar5 = piVar6[0x13];
              }
              else if (*(char *)((u8 *)PS2_PTR(iVar5) + 0x79) == '\0') {
                iVar5 = 0x15e;
              }
              else {
                iVar5 = 0x28a;
              }
              if (iVar5 < iVar7) {
                lVar4 = func_003498B0(param_1, (unsigned char *)PS2_PTR(*(int *)PS2_PTR(0x6A1D58)));
                if (lVar4 != 0) {
                  iVar7 = iVar5;
                  piVar9 = piVar6;
                }
              }
            }
          }
        }
      }
    }
    uVar8 = uVar8 + 1;
    piVar6 = piVar6 + 0x1a;
  } while (uVar8 < 0x47);
  return func_001ED100(PS2_ADDR(param_1),PS2_ADDR(piVar9),param_2);
}

/* MISSING ['0x45d2c0'] */

/* 0x00218E80, 0xA8 bytes. */
void func_00218E80(void)
{
    u32 * puVar1;

  u32 *puVar2;
  
  puVar1 = (u32 *)PS2_PTR(g_70000158);
  puVar2 = (u32 *)PS2_PTR(func_002185B0(7,0));
  *puVar1 = 0x10000002;
  puVar1[1] = 0;
  puVar1[2] = 0x11000000;
  puVar1[3] = 0x50000002;
  *(unsigned long long *)(puVar1 + 4) = 0x1000000000008001;
  *(unsigned long long *)(puVar1 + 6) = 0xe;
  *(unsigned long long *)(puVar1 + 8) = (unsigned long long)(*puVar2 & 0xFFFFFF);
  *(unsigned long long *)(puVar1 + 10) = 0x3d;
  g_70000158 = PS2_ADDR(puVar1 + 0xc);
  return;
}

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* 0x0022CD40, 0x2C bytes. */
int func_0022CD40(int param_1, int param_2, int param_3)
{
  return func_0022C370((u8 *)PS2_PTR(g_0045D2F0),(u8 *)PS2_PTR(param_1),(float *)PS2_PTR(param_2),param_3);
}

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* 0x002481C0, 0x4D4 bytes. */
void func_002481C0(u8 *param_1, int param_2, int param_3)
{
    int bVar1;
    int bVar2;
    int bVar3;
    float fStack_8;
    int iVar10;
    int iVar4;
    int iVar6;
    int iVar9;
    u8 * pbVar7;
    u8 * pbVar8;
    unsigned long long uVar5;

  
  iVar9 = 0;
  bVar1 = *(u8 *)(param_1 + param_2 + 0x34);
  bVar2 = *(u8 *)(param_1 + param_2 + 0x3e);
  pbVar8 = (g_004106E0 + 0xD0) + ((u32)bVar1 * 8 - (u32)bVar1);
  param_3 = param_3 + PS2_ADDR(param_1) * 0x390;
  pbVar7 = pbVar8;
  iVar10 = param_3;
  do {
    bVar3 = *pbVar7;
    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),(u8)((g_004106E0 + 0xB0))[bVar1] + 0x3ee3);
    *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x162c8) = uVar5;
    if (bVar3 < 0x1c) {
      iVar6 = (u32)bVar3 * 6;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x162d8) =
           CONCAT44((float)*(u16 *)((g_004106E0 + 0x2) + iVar6) / 256.0f,
                    (float)*(u16 *)((g_004106E0 + 0x0) + iVar6) / 512.0f);
      if (bVar3 < 0xd) {
        iVar4 = *(u16 *)((g_004106E0 + 0x2) + iVar6) + 0x10;
      }
      else {
        iVar4 = *(u16 *)((g_004106E0 + 0x2) + iVar6) + 0x14;
      }
      fStack_8 = (float)iVar4 / 256.0f;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x162e8) =
           CONCAT44(fStack_8,(float)((u32)*(u16 *)((g_004106E0 + 0x0) + iVar6) +
                                    (u32)*(u16 *)((g_004106E0 + 0x4) + iVar6)) / 512.0f);
    }
    else {
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x162e0) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x162f0) = 0;
    }
    iVar9 = iVar9 + 1;
    pbVar7 = pbVar7 + 1;
    iVar10 = iVar10 + 0x50;
  } while (iVar9 < 2);
  iVar9 = 0;
  iVar10 = param_3;
  do {
    bVar3 = pbVar8[2];
    uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),(u8)((g_004106E0 + 0xB0))[bVar1] + 0x3ee3);
    *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x16368) = uVar5;
    if (bVar3 < 0x1c) {
      iVar6 = (u32)bVar3 * 6;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 91000) =
           CONCAT44((float)*(u16 *)((g_004106E0 + 0x2) + iVar6) / 256.0f,
                    (float)*(u16 *)((g_004106E0 + 0x0) + iVar6) / 512.0f);
      if (bVar3 < 0xd) {
        iVar4 = *(u16 *)((g_004106E0 + 0x2) + iVar6) + 0x10;
      }
      else {
        iVar4 = *(u16 *)((g_004106E0 + 0x2) + iVar6) + 0x14;
      }
      fStack_8 = (float)iVar4 / 256.0f;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x16388) =
           CONCAT44(fStack_8,(float)((u32)*(u16 *)((g_004106E0 + 0x0) + iVar6) +
                                    (u32)*(u16 *)((g_004106E0 + 0x4) + iVar6)) / 512.0f);
    }
    else {
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x16380) = 0;
      *(unsigned long long *)((u8 *)PS2_PTR(iVar10) + 0x16390) = 0;
    }
    iVar9 = iVar9 + 1;
    pbVar8 = pbVar8 + 1;
    iVar10 = iVar10 + 0x50;
  } while (iVar9 < 5);
  if (bVar2 < 6) {
    iVar10 = 0;
    pbVar7 = (g_004106E0 + 0x1A0) + (u32)bVar2 * 4;
    do {
      bVar1 = *pbVar7;
      uVar5 = func_00106C90((*(unsigned long long *)(g_0068F0F0 + 0x0)),0x3ee5);
      *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x164f8) = uVar5;
      iVar9 = (u32)bVar1 * 6;
      *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16508) =
           CONCAT44((float)*(u16 *)((g_004106E0 + 0x2) + iVar9) / 256.0f,
                    (float)*(u16 *)((g_004106E0 + 0x0) + iVar9) / 512.0f);
      if (bVar1 < 0xd) {
        iVar6 = *(u16 *)((g_004106E0 + 0x2) + iVar9) + 0x10;
      }
      else {
        iVar6 = *(u16 *)((g_004106E0 + 0x2) + iVar9) + 0x14;
      }
      fStack_8 = (float)iVar6 / 256.0f;
      iVar10 = iVar10 + 1;
      pbVar7 = pbVar7 + 1;
      *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16518) =
           CONCAT44(fStack_8,(float)((u32)*(u16 *)((g_004106E0 + 0x0) + iVar9) +
                                    (u32)*(u16 *)((g_004106E0 + 0x4) + iVar9)) / 512.0f);
      param_3 = param_3 + 0x50;
    } while (iVar10 < 4);
  }
  else {
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16510) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16520) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16560) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16570) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x165b0) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x165c0) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16600) = 0;
    *(unsigned long long *)((u8 *)PS2_PTR(param_3) + 0x16610) = 0;
  }
  return;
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

/* 0x002CC130, 0x60 bytes. */
unsigned char * func_002CC130(unsigned long long *param_1, int param_2, int param_3, int p3)
{
    unsigned long long uVar1;

  
  param_2 = param_2 + *(int *)((u8 *)PS2_PTR(param_2) + 8) * *(int *)PS2_PTR(((param_3 & 0xff) * 8 + param_2 + 0x10));
  uVar1 = func_00104E70((unsigned char *)PS2_PTR(param_2),0x1320,0x3ffc, p3);
  *param_1 = uVar1;
  return func_00106F10((unsigned char *)PS2_PTR(param_2));
}

/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* 0x003BE110, 0x598 bytes. */
void func_003BE110(void)
{
    int aiStack_20[8];
    int bVar7;
    u8 * iVar1;
    int iVar11;
    int iVar13;
    u8 * iVar2;
    long long lVar4;
    int * piVar10;
    int * piVar9;
    unsigned long long uVar12;
    unsigned long long uVar3;
    unsigned long long uVar5;
    unsigned long long uVar6;
    u32 uVar8;

  
  iVar1 = func_00390940();
  iVar2 = func_003BD870();
  if (*(int *)(iVar1 + 0x8e6c) == 6) {
    iVar11 = 0;
  }
  else if (*(int *)(iVar1 + 0x8e6c) == 7) {
    iVar11 = 1;
  }
  else {
    iVar11 = 0;
  }
  piVar9 = (int *)(iVar2 + iVar11 * 4 + 0x30);
  func_003DC180(0x13,0,aiStack_20);
  uVar3 = func_0038F4A0();
  func_001ABEA0((unsigned char *)PS2_PTR(uVar3),8,aiStack_20[0] + (*(u32 *)(g_0045BC50 + 0x0)),(*(u32 *)(g_0045BC50 + 0x4)) + 0x67,0,0x78,0x18,0, 0, 0x78, 0x18, 0x80, 1, 0);
  func_003DC180(0x13,7,aiStack_20);
  uVar3 = func_0038F4A0();
  func_001ABEA0((unsigned char *)PS2_PTR(uVar3),8,aiStack_20[0] + (*(u32 *)(g_0045BC50 + 0x8)),(*(u32 *)(g_0045BC50 + 0xC)) + 0x67,0,0x78,0x18,0, 0x18, 0x78, 0x18, 0x80, 1, 0);
  iVar13 = 0;
  piVar10 = (int *)((g_0045BC50 + 0x20));
  do {
    uVar3 = func_003620E0(iVar11,iVar13);
    if ((iVar13 < 3) || (iVar13 == 6)) {
      uVar12 = 0;
    }
    else {
      uVar12 = 1;
    }
    if (iVar13 < 6) {
      func_003DC180(0x13,iVar13 + 1,aiStack_20);
    }
    else {
      func_003DC180(0x13,iVar13 + 2,aiStack_20);
    }
    lVar4 = func_003BD900();
    bVar7 = false;
    if (lVar4 == 0) {
      bVar7 = *piVar9 == iVar13;
    }
    uVar5 = func_0038F4A0();
    func_00383360(uVar5,aiStack_20[0] + *piVar10,piVar10[1] + 0x67,0,1,uVar12,uVar3,bVar7);
    iVar13 = iVar13 + 1;
    piVar10 = piVar10 + 2;
  } while (iVar13 < 8);
  lVar4 = func_003BD900();
  if ((lVar4 == 0) && (iVar11 == 0)) {
    func_003BDE90(0,(*(u32 *)(g_0045BC50 + 0x20)) + 0xb4,(*(u32 *)(g_0045BC50 + 0x24)) + 100,1);
    uVar6 = func_00362320(1);
    if (uVar6 < 8) {
      func_003BDE90(1,(*(u32 *)(g_0045BC50 + 0x28)) + 0xb4,(*(u32 *)(g_0045BC50 + 0x2C)) + 100,1);
    }
    lVar4 = func_00362320(1);
    if (lVar4 == 8) {
      *(char *)(iVar2 + 0x28) = (char)((*(u8 *)(iVar2 + 0x28) + 1) % 0x32);
      uVar8 = (u32)*(u8 *)(iVar2 + 0x28);
      if (0x19 < uVar8) {
        uVar8 = 0x32 - uVar8;
      }
      uVar3 = func_0038F4A0();
      func_001ABE40((unsigned char *)PS2_PTR(uVar3),0x12d,0xc0,0x78,0,0x80,0x18,(int)(uVar8 << 7) / 0x19, 1, 0);
    }
  }
  func_003DC180(0x13,10,aiStack_20);
  lVar4 = func_003BD900();
  if ((lVar4 == 0) && (*piVar9 == 8)) {
    func_002C6040(aiStack_20[0] + (*(u32 *)(g_0045BC50 + 0x60)) + -0x44,(*(u32 *)(g_0045BC50 + 0x64)) + 99,0x100,0x20,1,0x80);
  }
  lVar4 = func_003BD900();
  bVar7 = false;
  if (lVar4 == 0) {
    bVar7 = *piVar9 == 8;
  }
  uVar3 = func_00362320(0);
  lVar4 = func_00362160(iVar11,uVar3);
  func_003B4740(aiStack_20[0] + (*(u32 *)(g_0045BC50 + 0x60)),(*(u32 *)(g_0045BC50 + 0x64)) + 0x67,0,1,bVar7,lVar4 == 0x252);
  func_003DC180(0x14,0,aiStack_20);
  func_003BD940(aiStack_20[0],0x34,0,3,0x80);
  if (*(int *)(iVar1 + 0x8e6c) - 6U < 2) {
    if (*piVar9 != 8) {
      uVar3 = func_003BD890(*piVar9);
      lVar4 = func_00362160(iVar11,uVar3);
      if ((lVar4 != 0x252) && ((iVar11 != 1 || (*piVar9 != 0)))) {
        func_001A7DC0((const char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C6DC))),0x80,2);
        goto LAB_003be5fc;
      }
    }
    func_001A7DC0((const char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C5A8))),0x80,2);
  }
LAB_003be5fc:
  if (iVar11 == 0) {
    lVar4 = func_003635F0();
    if (lVar4 == 0) {
      func_003838B0(PS2_ADDR(((u8 *)PS2_PTR(*(ps2ptr *)g_0043CC90))),3);
    }
    else {
      func_003838B0(PS2_ADDR(((u8 *)PS2_PTR(*(ps2ptr *)g_0043CC98))),3);
    }
  }
  else {
    lVar4 = func_003635F0();
    if (lVar4 == 0) {
      func_003838B0(PS2_ADDR(((u8 *)PS2_PTR(*(ps2ptr *)g_0043CC94))),3);
    }
    else {
      func_003838B0(PS2_ADDR(((u8 *)PS2_PTR(*(ps2ptr *)g_0043CC9C))),3);
    }
  }
  return;
}

/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
