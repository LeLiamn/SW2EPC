/*
 * gen43_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
#ifndef SW2E_PC
/* func_00392FF0 passes the window box speed last (a0-a3 then f12), as the lines window code. */
#define SW2E_OWN_PROTO_func_001AE550
int func_001AE550(void *w, short *pos, unsigned char *alpha, int z, float speed);
#define LW3_ANIM(f, w, p, a, z) func_001AE550(w, p, a, z, f)
#else
#define LW3_ANIM(f, w, p, a, z) func_001AE550(f, w, p, a, z)
#endif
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
extern u8 g_0043C6E0[];
extern u8 g_0043C78C[];
extern u8 g_0043C790[];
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
extern u8 g_005BA6A0[];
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
int func_002486A0();
int func_002F7D90();
int func_00412020();
int func_00412490();

/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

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

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* MISSING ['0x411820', '0x411824', '0x411828', '0x41182c', '0x411830', '0x411834', '0x411838', '0x41183c', '0x411840', '0x411844', '0x411848', '0x41184c', '0x411850', '0x411854', '0x411858', '0x41185c'] */

/* MISSING ['0x411890', '0x411894', '0x411898', '0x41189c'] */

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* MISSING ['0x411eb0', '0x411eb4', '0x411eb8', '0x411ebc'] */

/* MISSING ['0x411ec0', '0x411ec4', '0x411ec8', '0x411ecc', '0x45cec7'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* MISSING ['0x795790'] */

/* 0x002CB5B0, 0x49C bytes, matching. As func_001AB4E0 for image `k` of the image pack `pack` with its own
 * palette (func_00104ED0): texels (u, v) `uw` x `vh` (-1: all) at (x, y) `w` x `h` (-1: its
 * size), centred on (x, y) with `centred`, colour `rgba` (4 bytes), through func_001059B0. */
static inline int pk_scale_y(int y)
{
    return y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
}
#define PK_UV(u, v) ((unsigned long long)(long long)((u) << 4 | 8) | (unsigned long long)(long long)((v) << 4 | 8) << 16)
void func_002CB5B0(int param_1, int param_2, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, u32 *rgba, int centred)
{
    u8 *img = (u8 *)PS2_PTR(param_1) + *(int *)((u8 *)PS2_PTR(param_1) + 8) * ((int *)((u8 *)PS2_PTR(param_1) + 0x10))[param_2 * 2];
    u8 *info = func_00106F10(img);
    unsigned long long t;
    u8 *p;

    if (g_0045D1C8 == 1)
        t = func_00104ED0(img, 0x1320, 0x3FFC);
    else
        t = func_00104ED0(img, 0x1D00, 0x3FFC);
    p = func_00105860(t, 0);
    *(unsigned long long *)(p + 0x20) = ((unsigned long long)((const u8 *)rgba)[0] | (unsigned long long)((const u8 *)rgba)[1] << 8 |
                                         (unsigned long long)((const u8 *)rgba)[2] << 16 | (unsigned long long)((const u8 *)rgba)[3] << 24) |
                                        0x3F80000000000000ULL;
    if (uw == -1)
        uw = *(u16 *)(info + 0x14) - 1;
    if (vh == -1)
        vh = *(u16 *)(info + 0x16) - 1;
    *(unsigned long long *)(p + 0x28) = PK_UV(u, v);
    *(unsigned long long *)(p + 0x38) = PK_UV(uw + u, vh + v);
    if (w == -1)
        w = *(u16 *)(info + 0x14);
    if (h == -1)
        h = *(u16 *)(info + 0x16);
    if (centred != 0) {
        y = y - h / 2;
        x = x - w / 2;
        *(unsigned long long *)(p + 0x30) = (unsigned long long)(long long)(0xFFFE - z) << 32
            | ((unsigned long long)(long long)(x * 0x10 + 0x7000)
               | (unsigned long long)(long long)((pk_scale_y(y) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
        *(unsigned long long *)(p + 0x40) = (unsigned long long)(long long)(0xFFFE - z) << 32
            | ((unsigned long long)(long long)((w + x) * 0x10 + 0x7000)
               | (unsigned long long)(long long)((pk_scale_y(h + y) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
    } else {
        *(unsigned long long *)(p + 0x30) = (unsigned long long)(long long)(0xFFFE - z) << 32
            | ((unsigned long long)(long long)(x * 0x10 + 0x7000)
               | (unsigned long long)(long long)((pk_scale_y(y) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
        *(unsigned long long *)(p + 0x40) = (unsigned long long)(long long)(0xFFFE - z) << 32
            | ((unsigned long long)(long long)((w + x) * 0x10 + 0x7000)
               | (unsigned long long)(long long)((pk_scale_y(h + y) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 16);
    }
    func_001059B0(p);
}
#undef PK_UV

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

/* MISSING ['0x417468', '0x41746c', '0x417470'] */

/* 0x00392FF0, 0x570 bytes, matching. The lines window's contents (record of func_00391250): its frame
 * (box 0x007BA7F0), then on page 3 the two choices (or with `chosen`, the chosen line's text),
 * the line's text, the officer's text and three tabs; with +0x30 set, the picture at 0x168. */
#define LW3_WIN_SET(v) PS2_STOREP(u8 *, (g_007BA7F0 + 0x10), v)
#define LW3_WIN() PS2_LOADP(u8 *, (g_007BA7F0 + 0x10))
#define LW3_COLOUR(c) (g_0056CCA4_c[0] = g_0056CCA4_c[1] = g_0056CCA4_c[2] = g_0056CCA4_c[3] = (c))
#define LW3_SIZE(s) (g_0056CCC0_f[0] = (s), g_0056CCC4_f[0] = (s))
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } SBits8_392;
extern int g_0056CCA4_c[4];
extern float g_0056CCC0_f[];
extern float g_0056CCC4_f[];
extern u8 g_007BA7FD[];
static inline int lw3_tab_frame(int chosen, int i)
{
    if (chosen != 0 && i == 0)
        return 2;
    if (i == 2)
        return 3;
    return i;
}
void func_00392FF0(int chosen)
{
    u8 *p;
    int r, i, k, n, more;
    const unsigned char *text;

    p = func_00391250();
    LW3_WIN_SET(func_002EE5D0());
    r = LW3_ANIM(*(float *)g_007BA7F8, LW3_WIN(), (short *)g_007BA7F0, g_007BA7FC, 0);
    ((SBits8_392 *)g_007BA7FD)->f0 = r;
    func_00392790(chosen);
    if (*(int *)(p + 4) == 3) {
        more = *(int *)(p + 0x28);
        func_002C7310(0x10, 0x100, 0, 0x124, 0x50, 0x80, 0);
        if (chosen != 0) {
            text = (const unsigned char *)func_003727F0(*(short *)(p + 0x9A));
            LW3_COLOUR(6);
            LW3_SIZE(20.0f);
            func_00146B40(text, 0x92, 0x106, 0x80, 0x14, 1, 0);
            LW3_SIZE(16.0f);
            LW3_COLOUR(5);
            func_003BD640(0x7E, 0x118, 0x108, 0);
        } else {
            for (i = 0; i < 2; i++) {
                k = 3;
                if (i == *(short *)(p + 0x98))
                    k = 4;
                func_001ABEA0((unsigned char *)PS2_PTR(*(u32 *)(p + 0x2C)), k, 0x78 + i * 0x1C, 0x104, 0,
                              0x18, 0x14, 0, i * 0x14, 0x18, 0x14, 0x80, 1, 0);
            }
        }
        if (*(int *)(p + 0x94) < 0x22) {
            n = ((int *)(p + 0x14))[*(int *)(p + 0x24)];
            if (n != 0x7F) {
                text = (u8 *)PS2_PTR(((ps2ptr *)g_0042DC10)[n]);
                LW3_COLOUR(6);
                LW3_SIZE(20.0f);
                func_00146B40(text, 0x92, 0x11E, 0x80, 0x14, 1, 0);
                LW3_SIZE(16.0f);
                LW3_COLOUR(5);
            }
        } else {
            more = 1;
            text = (const unsigned char *)func_003727D0(*(int *)(p + 0x94));
            LW3_COLOUR(6);
            LW3_SIZE(20.0f);
            func_00146B40(text, 0x92, 0x11E, 0x80, 0x14, 1, 0);
            LW3_SIZE(16.0f);
            LW3_COLOUR(5);
        }
        if (1 < more)
            func_003BD640(0x7E, 0x118, 0x120, 0);
        text = (const unsigned char *)PS2_PTR(func_00372830(((u32 *)(p + 0x184))[*(int *)(p + 0x180)],
                                                            ((SBits8_392 *)(p + 0x1C8))->f2));
        LW3_COLOUR(6);
        LW3_SIZE(20.0f);
        func_00146B40(text, 0x92, 0x136, 0x80, 0x14, 0, 0);
        LW3_SIZE(16.0f);
        LW3_COLOUR(5);
        func_003BD640(0x7E, 0x118, 0x138, 0);
        for (i = 0; i < 3; i++) {
            k = 1;
            if (i == *(int *)(p + 0x10))
                k = 2;
            func_001ABEA0((unsigned char *)PS2_PTR(*(u32 *)(p + 0x2C)), k, 0x18, 0x104 + i * 0x18, 0, 0x68,
                          0x17, 0, lw3_tab_frame(chosen, i) * 0x18, 0x68, 0x17, 0x80, 2, 0);
        }
    }
    if (*(int *)(p + 0x30) != 0) {
        func_002C7310(0x168, 0xC8, 0, 0x88, 0x88, 0x80, 0);
        func_001ABE40((unsigned char *)PS2_PTR(*(u32 *)(p + 0x2C)), 0, 0x178, 0xD0, 0, 0x68, 0x78, 0x80, 1, 0);
    }
}
#undef LW3_WIN_SET
#undef LW3_WIN
#undef LW3_COLOUR
#undef LW3_SIZE
/* MISSING ['0x7ba7f8'] */

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* 0x003DA1B0, 0x598 bytes. The officer list window (record of func_003D9450, owner
 * func_00390940): left / right arrows (pressed look while held), five page tabs, up to ten
 * officer lines (the chosen one lit unless func_003D9E90), a scroll bar past ten, the help line
 * on screen 8, then the chosen officer's panel. */
typedef struct {
    u8 unknown_00[0x48];
    unsigned short down;     /* +0x48 */
    u8 unknown_4a[0x1A];
    u8 ready;                /* +0x64 bit 0 */
    u8 connected;            /* +0x65 bit 0 */
    u8 unknown_66[0x22];
} PadState_3DA;
extern PadState_3DA g_00500700_p[];
#define OL_PAD_BYTE(p, o) (((u8 *)g_00500700_p)[(p) * 0x88 + (o)])
#define OL_PAD_READY(p) ((OL_PAD_BYTE(p, 0x64) & 1) ? (OL_PAD_BYTE(p, 0x65) & 1) == 1 : 0)
#define OL_COLOUR(c) (g_0056CCA4_c[0] = (c), g_0056CCA4_c[1] = (c), g_0056CCA4_c[2] = (c), g_0056CCA4_c[3] = (c))
#define OL_SIZE(s) (g_0056CCC0_f[0] = (s), g_0056CCC4_f[0] = (s))
static inline int ol_officer_ok(int i)
{
    int ok = 0;

    if (i < 0)
        ;
    else if (i < 0x19F)
        ok = 1;
    return ok;
}
void func_003DA1B0(void)
{
    int box[8];
    char buf[32];
    u8 *w;
    int bx;
    int *rec;
    int k;
    int v;
    int n;
    int *q;
    int x;
    int y;
    int held;
    int f;
    int ty;
    int port;
    u16 *nm;

    w = (u8 *)func_00390940();
    rec = (int *)func_003D9450();
#ifdef SW2E_PC
    port = *(int *)((u8 *)rec + 0x61F0) != 0 ? 1 : 0;
#else
    port = (int)(*(int *)((u8 *)rec + 0x61F0) == 0 ? (void *)0 : (void *)1);
#endif
    held = (unsigned short)(OL_PAD_READY(port) ? g_00500700_p[port].down : 0);
    n = rec[rec[5] + 0x1B];
    func_003DC180(0x15, 0, box);
    x = box[0];
    if (rec[5] < 10) {
        f = (held & 0x2000) ? 0x28 : 0;
        func_001ABEA0((unsigned char *)PS2_PTR(func_0038F4A0()), 0x55, x + 0xB0, 0x32, 0, 0x20, 0x28, 0, f,
                      0x20, 0x28, 0x80, 3, 0);
    }
    if (rec[5] > 0) {
        f = (held & 0x8000) ? 0x28 : 0;
        func_001ABEA0((unsigned char *)PS2_PTR(func_0038F4A0()), 0x56, x, 0x32, 0, 0x20, 0x28, 0, f, 0x20,
                      0x28, 0x80, 3, 0);
    }
    x += 0x18;
    for (k = 0, q = rec; k < 5; k++, q++, x += 0x20) {
        if (rec[5] == q[0] && func_003D9E90() == 0)
            f = 0x54;
        else
            f = 0x53;
        func_001ABEA0((unsigned char *)PS2_PTR(func_0038F4A0()), f, x, 0x36, 0, 0x20, 0x20, 0, q[0] << 5, 0x20,
                      0x20, 0x80, 3, 0);
    }
    func_001A3C20(box[0] + 0x14, 0x5C, 0, 0xA8, 0xF8, 0x80, 2);
    for (k = 0, q = rec, y = 0x60, ty = 0x62; k < (n < 10 ? n : 10); q++, y += 0x18, ty += 0x18, k++) {
        v = q[0x11];
        if (ol_officer_ok(v)) {
            bx = box[0] + 0x1C;
            if (func_003D9E90() == 0 && q[6] == rec[0x10])
                func_002C8EF0(bx, y, 0, 0x98, 0x14, 0x80, 2);
            else
                func_002C8AC0(bx, y, 0, 0x98, 0x14, 0x80, 2);
            nm = (u16 *)PS2_PTR(*(u32 *)g_005BA6A0 + func_002F27D0(v) * 0x2C);
            v = box[0] + 0x2C;
            OL_COLOUR(6);
            OL_SIZE(16.0f);
            func_00146B40((const unsigned char *)func_0019B200(buf, nm[0], nm[1]), v, ty, 0x7A, 0x10, 4, 0);
            OL_SIZE(16.0f);
            OL_COLOUR(5);
        }
    }
    if (func_003D9E90() == 0 && n > 10)
        func_001A3460(200, 0x5C, 0, 0x10, 0xF2, 0x80, n, 10, rec[6] < 0 ? 0 : rec[6], 3);
    if (*(int *)(w + 0x8E6C) == 8) {
        if (n == 0)
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C790), 0x80, 2);
        else if (n == 1)
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C78C), 0x80, 2);
        else
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C6E0), 0x80, 2);
    }
    if (n > 0) {
        func_003DC180(0x16, 0, box);
        func_003819E0(func_0038F4A0(), ((int (*)[0x19F])(rec + 0x26))[rec[5]][rec[0x10]], box[0], 0x5C);
        func_003D9ED0(box[0], 0x5C);
        func_003DA010(box[0], 0x5C);
    }
}
#undef OL_PAD_BYTE
#undef OL_PAD_READY
#undef OL_COLOUR
#undef OL_SIZE

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
