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
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00187020   /* 0x0018A290 passes every command handler its arguments */
void func_00187020(short *);
#define CALL_00187020(a) func_00187020(a)
#else
#define CALL_00187020(a) func_00187020()
#endif
#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#define SW2E_OWN_PROTO_func_001AE550
int func_001AE550(void *w, short *pos, unsigned char *alpha, int z, float speed);
#define WIN_ANIM(f, w, p, a, z) func_001AE550(w, p, a, z, f)
#define SW2E_OWN_PROTO_func_002C5020
void func_002C5020(char *, int, int, int, int, int, float);
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(s, x, y, a, b, c, f)
#else
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(f, s, x, y, a, b, c)
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#define WIN_ANIM(f, w, p, a, z) func_001AE550(f, w, p, a, z)
#endif
#ifndef SW2E_PC
/* 0x002BF9E0 calls these with the object first and the float last (a0 then f12). */
#define SW2E_OWN_PROTO_func_001FBFB0
int func_001FBFB0(int o, float f);
#define SW2E_OWN_PROTO_func_001FF450
void func_001FF450(unsigned char *o, float f);
#define SW2E_OWN_PROTO_func_002BFAB0
void func_002BFAB0(unsigned char *o, float f);
#define CALL_FO(fn, f, o) fn(o, f)
#else
#define CALL_FO(fn, f, o) fn(f, o)
#endif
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
extern u8 g_0043C1C4[];
extern u8 g_0043C27C[];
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
extern u8 g_0068F0F8[];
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
extern u8 g_006A1D58[];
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
extern u8 g_00799A68[];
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

/* 0x0018A290, 0x5DC bytes, matching. Hands a command record (u16 id, then its arguments) to its handler. */
void func_0018A290(short *param_1, int param_2, int param_3)
{
    switch (*(u16 *)param_1) {
    case 0x0:
        func_00189EB0((short unsigned int *)(param_1 + 1));
        break;
    case 0x1:
        func_00189E40((short unsigned int *)(param_1 + 1));
        break;
    case 0x2:
        func_00189DE0((short unsigned int *)(param_1 + 1));
        break;
    case 0x3:
        func_00189D30((short unsigned int *)(param_1 + 1));
        break;
    case 0x4:
        func_00189D00((short unsigned int *)(param_1 + 1));
        break;
    case 0x5:
        func_00189C70((short unsigned int *)(param_1 + 1));
        break;
    case 0x6:
        func_00189BD0((short unsigned int *)(param_1 + 1));
        break;
    case 0x7:
        func_00189A60(param_1 + 1, param_2);
        break;
    case 0x8:
        func_001898C0(param_1 + 1,0);
        break;
    case 0x9:
        func_001898C0(param_1 + 1,1);
        break;
    case 0xA:
        func_00189760((short unsigned int *)(param_1 + 1), param_2);
        break;
    case 0xB:
        func_001896E0((unsigned char *)(param_1 + 1));
        break;
    case 0xC:
        func_00189620((short unsigned int *)(param_1 + 1), param_2);
        break;
    case 0xD:
        func_001895F0((short unsigned int *)(param_1 + 1));
        break;
    case 0xE:
        func_001894E0((short unsigned int *)(param_1 + 1));
        break;
    case 0xF:
        func_001894A0((short unsigned int *)(param_1 + 1));
        break;
    case 0x10:
        func_001893E0((short unsigned int *)(param_1 + 1));
        break;
    case 0x11:
        func_00189320((short unsigned int *)(param_1 + 1));
        break;
    case 0x12:
        func_00189210((short unsigned int *)(param_1 + 1));
        break;
    case 0x13:
        func_00189150(param_1 + 1);
        break;
    case 0x14:
        func_00189080(param_1 + 1);
        break;
    case 0x15:
        func_00188E90((short unsigned int *)(param_1 + 1));
        break;
    case 0x16:
        func_00188DD0((short unsigned int *)(param_1 + 1));
        break;
    case 0x17:
        func_00188D50((short unsigned int *)(param_1 + 1));
        break;
    case 0x18:
        func_00188D10((short unsigned int *)(param_1 + 1));
        break;
    case 0x19:
        func_00188C80((short unsigned int *)(param_1 + 1));
        break;
    case 0x1A:
        func_00188C00((short unsigned int *)(param_1 + 1));
        break;
    case 0x1B:
        func_001887A0((u16 *)(param_1 + 1));
        break;
    case 0x1C:
        func_00188740((unsigned char *)(param_1 + 1));
        break;
    case 0x1D:
        func_001882F0((unsigned short *)(param_1 + 1));
        break;
    case 0x1E:
        func_00187F20((u16 *)(param_1 + 1));
        break;
    case 0x1F:
        func_00187DA0((short unsigned int *)(param_1 + 1));
        break;
    case 0x20:
        func_00187CE0((short unsigned int *)(param_1 + 1));
        break;
    case 0x21:
        func_00187C90((short unsigned int *)(param_1 + 1));
        break;
    case 0x22:
        func_00189F10((short unsigned int *)(param_1 + 1));
        break;
    case 0x23:
        func_0018A030((short unsigned int *)(param_1 + 1));
        break;
    case 0x24:
        func_0018A130((short unsigned int *)(param_1 + 1));
        break;
    case 0x25:
        func_0018A1A0((short unsigned int *)(param_1 + 1), param_2);
        break;
    case 0x26:
        func_0018A220((short unsigned int *)(param_1 + 1));
        break;
    case 0x27:
        func_00187A70(param_1 + 1, param_2);
        break;
    case 0x28:
        func_00187920((short unsigned int *)(param_1 + 1));
        break;
    case 0x29:
        func_001877E0((unsigned char *)(param_1 + 1));
        break;
    case 0x2A:
        func_001875F0((unsigned char *)(param_1 + 1));
        break;
    case 0x2B:
        func_001874E0((short unsigned int *)(param_1 + 1), param_2);
        break;
    case 0x2C:
        func_00187410((short unsigned int *)(param_1 + 1));
        break;
    case 0x2D:
        func_001871D0(param_1 + 1,param_3);
        break;
    case 0x2E:
        func_00187160((short unsigned int *)(param_1 + 1));
        break;
    case 0x2F:
        func_00187030((short unsigned int *)(param_1 + 1));
        break;
    case 0x30:
        CALL_00187020(param_1 + 1);
        break;
    case 0x31:
        func_00186EC0(param_1 + 1);
        break;
    case 0x32:
        func_00186E20((short unsigned int *)(param_1 + 1));
        break;
    case 0x33:
        func_00186D50((short unsigned int *)(param_1 + 1));
        break;
    case 0xFF:
        break;
    }
}

extern u32 g_0076E700[];   /* the players' musou flags */
extern u8 g_00669D60[];

/* 0x001D0C20, 0x23C bytes, matching. Musou step of player unit `u` (`on` set: the gauge fills by 0.125;
 * when it is full (func_002711F0) and the player's musou flag (0x0076E700) is clear, the musou
 * starts: effect 0x11 (+0x200 on a horse), sounds and pad shakes for players 0-1; flag set:
 * pad pulse every 14 frames after 30); `on` clear: the musou stops if it was running. */
void func_001D0C20(u8 *u, int on)
{
    u8 *q;
    int fl;
    int k;

    if (on != 0) {
        q = u + 0x1E0;
        func_0016C180(0.125f, u);
        if (func_002711F0(u) != 0 && (g_0076E700[u[0x14E]] & 1) == 0) {
            func_00253690(0, u);
            if (func_0016C040(u) != 0)
                fl = 0x200;
            else
                fl = 0;
            if (*(int *)(u + 0x11C) != 0) {
                g_70000D60 = 0;
                if (u[0x14E] < 2) {
                    func_001C7F30(0x11, (float *)(u + 0x40), 0, fl | 8);
                    func_00229050(1);
                    k = ((u8 *)(g_00669D60 + u[0x14E] * 0x48))[0xCA];
                    func_0016CB60(u, k, 1, 0xFF, 0x28);
                    func_0016CB60(u, k, 0, 1, 0x3C);
                } else {
                    func_001C7F30(0x11, (float *)(u + 0x40), 0, fl | 8);
                }
                func_00253300(1, u);
            }
        } else {
            int p = u[0x14E];

            if ((g_0076E700[p] & 1) == 0) {
                if (*(int *)(u + 0x11C) != 0)
                    func_00253300(0, u);
            } else if (p < 2 && (int)*(float *)(q + 0x5C) > 0x1E && (int)*(float *)(q + 0x5C) % 0xE == 0) {
                func_0016CB60(u, ((u8 *)(g_00669D60 + p * 0x48))[0xCA], 1, 0x40, 0xE);
            }
        }
    } else {
        if (g_0076E700[u[0x14E]] & 1)
            func_00253690(0, u);
    }
}

/* 0x001F9AC0, 0xB54 bytes. */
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

/* 0x00286CA0, 0x5D4 bytes, matching. Draws the opening animation of window `w` (state block 0x007729C8:
 * +0 step, +0x29 frame): the frame runs to 0x2C while the parts slide in (window anims
 * 0x007726A0..0x007726DC), then step 2 draws it in place; sounds at frames 0-1 and 7. */
void func_00286CA0(int w, int a, int k)
{
    short pos[4];
    u8 alpha;
    u8 *pk;
    int part;
    u32 f = (u32)(*(u8 *)(g_007729C8 + 0x29)) >> 2;

    if ((*(int *)(g_007729C8 + 0x0)) == 0)
        return;
    if ((*(int *)(g_007729C8 + 0x0)) == 1) {
        (*(u8 *)(g_007729C8 + 0x29)) = (*(u8 *)(g_007729C8 + 0x29)) + 1;
        if ((*(u8 *)(g_007729C8 + 0x29)) < 8) {
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            func_001ABE40((unsigned char *)PS2_PTR(w), f + 0x5E, 0xBB, 0xBC, 0, 0x110, 0xA0, 0x80, a, 0);
        } else if ((*(u8 *)(g_007729C8 + 0x29)) < 0xC) {
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            func_001ABE40((unsigned char *)PS2_PTR(w), f + 0x5E, 0xBB, 0xBC, 0, 0x110, 0xA0, 0x80, a, 0);
            WIN_ANIM(1.0f, g_007726C8, pos, &alpha, 0);
            func_002868B0(w, (k & 0xFF) + 2, (unsigned short *)pos, alpha, 0, a);
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            func_002868B0(w, 0x5A, (unsigned short *)g_007726A0, (*(u8 *)(g_007726B0 + 0x0)), 0, a);
        } else if ((*(u8 *)(g_007729C8 + 0x29)) < 0x18) {
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            func_001ABE40((unsigned char *)PS2_PTR(w), f + 0x5E, 0xBB, 0xBC, 0, 0x110, 0xA0, 0x80, a, 0);
            part = (k & 0xFF) + 2;
            func_002868B0(w, part, (unsigned short *)g_007726C8, (*(u8 *)(g_007726B0 + 0x29)), 0, a);
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            WIN_ANIM(1.0f, g_007726DC, pos, &alpha, 0);
            func_002868B0(w, part, (unsigned short *)pos, alpha, 0, a);
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            WIN_ANIM(1.0f, g_007726A0, pos, &alpha, 0);
            func_002868B0(w, 0x5A, (unsigned short *)pos, alpha, 0, a);
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            WIN_ANIM(1.0f, g_007726B4, pos, &alpha, 0);
            func_002868B0(w, 0x5A, (unsigned short *)pos, alpha, 0, a);
        } else if ((*(u8 *)(g_007729C8 + 0x29)) < 0x2C) {
            part = (k & 0xFF) + 2;
            func_002868B0(w, part, (unsigned short *)g_007726C8, (*(u8 *)(g_007726B0 + 0x28)), 0, a);
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            WIN_ANIM(1.0f, g_007726DC, pos, &alpha, 0);
            func_002868B0(w, part, (unsigned short *)pos, alpha, 0, a);
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            WIN_ANIM(1.0f, g_007726A0, pos, &alpha, 0);
            func_002868B0(w, 0x5A, (unsigned short *)pos, alpha, 0, a);
            pk = func_001050F0();
            *(unsigned long long *)(pk + 0x10) = 0x48;
            *(unsigned long long *)(pk + 0x18) = 0x43;
            func_00105230(pk, a);
            WIN_ANIM(1.0f, g_007726B4, pos, &alpha, 0);
            func_002868B0(w, 0x5A, (unsigned short *)pos, alpha, 0, a);
        }
        if ((*(u8 *)(g_007729C8 + 0x29)) == 0x2C) {
            (*(int *)(g_007729C8 + 0x0)) = 2;
            func_002868B0(w, (k & 0xFF) + 2, (unsigned short *)g_007726D0, (*(u8 *)(g_007726B0 + 0x29)), 0, a);
        }
    } else if ((*(int *)(g_007729C8 + 0x0)) >= 2) {
        func_002868B0(w, (k & 0xFF) + 2, (unsigned short *)g_007726D0, (*(u8 *)(g_007726B0 + 0x29)), 0, a);
    }
    if ((*(u8 *)(g_007729C8 + 0x29)) < 2)
        func_0023AD10(0x237, 0, 0x2CDC, 0x2CDC, 0x1000);
    if ((*(u8 *)(g_007729C8 + 0x29)) == 7)
        func_0023AD10(0x220, 0, 0x2CDC, 0x2CDC, 0x1000);
    pk = func_001050F0();
    *(unsigned long long *)(pk + 0x10) = 0x8000000044;
    *(unsigned long long *)(pk + 0x18) = 0x43;
    func_00105230(pk, a);
}

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

#define U64_AT(p, off) (*(unsigned long long *)((p) + (off)))
#define TEX_68F0F8 (*(unsigned long long *)g_0068F0F8)

/* A glow sprite of the skill trees: rectangle (`x`, `y`, `w`, `h`) of the screen, texture corners
 * `uv0` / `uv1`, first alpha `a0`, then the alpha drawn `a`. */
static inline void tree_glow(int tex, int uv0, int uv1, int x, int y, int w, int h, int z, int a0,
                             unsigned long long colour)
{
    u8 *s;
    int yy;
    int xx;

    s = func_00105860(func_00106C90(TEX_68F0F8, tex), 0);
    U64_AT(s, 0x18) = func_00106C90(TEX_68F0F8, tex);
    U64_AT(s, 0x20) = (long long)(int)(a0 & 0xFF) << 0x18 | 0x3F80000000808080;
    U64_AT(s, 0x28) = uv0;
    U64_AT(s, 0x38) = uv1;
    yy = y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    xx = x * 0x10 + 0x7000;
    U64_AT(s, 0x30) = (long long)xx | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
    yy = (h + y) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    xx = (w + x) * 0x10 + 0x7000;
    U64_AT(s, 0x40) = (long long)xx
        | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
    U64_AT(s, 0x20) = colour;
    func_00105900(s, z);
}

/* Sets the blend mode (GS ALPHA_1 register 0x43) of layer `z`. */
#define TREE_BLEND(mode, z) \
    p = func_001050F0(); \
    U64_AT(p, 0x10) = (mode); \
    U64_AT(p, 0x18) = 0x43; \
    func_00105230(p, z)

/* 0x0028A580, 0x778 bytes, matching. Draws one skill icon being chosen (kind 7: head, 4: small, 3: line) at
 * (`x`, `y`): a glow behind it, the icon twice (the second time additive, with alpha `pulse`),
 * then a glow above it, normal and additive. */
void func_0028A580(int bank, int kind, int x, int y, int z, u8 pulse)
{
    u8 *p;

    tree_glow(0x3F7D, 0x3080C88, 0x4780DF8, x - 2, y - 4, 0x18, 0x18, z, 0x80, 0x3F80000080808080);
    switch (kind) {
    case 4:
        func_002C5930(bank, 1, x, y, 0, 0x80, z, 0x14, 0x14);
        TREE_BLEND(0x48, z);
        func_002C5930(bank, 1, x, y, 0, pulse, z, 0x14, 0x14);
        TREE_BLEND(0x8000000044, z);
        break;
    case 7:
        func_002C5930(bank, 0, x, y, 0, 0x80, z, 0x14, 0x14);
        TREE_BLEND(0x48, z);
        func_002C5930(bank, 0, x, y, 0, pulse, z, 0x14, 0x14);
        TREE_BLEND(0x8000000044, z);
        break;
    case 3:
        func_002C5930(bank, 3, x, y, 0, 0x80, z, 0x14, 0x14);
        TREE_BLEND(0x48, z);
        func_002C5930(bank, 3, x, y, 0, pulse, z, 0x14, 0x14);
        TREE_BLEND(0x8000000044, z);
        break;
    }
    tree_glow(0x3F7C, 0x3080E08, 0x3F80FF8, x - 8, y + 0xB, 0x20, 0x10, z + 1, pulse,
              0x3F80000080808080);
    TREE_BLEND(0x48, z + 1);
    tree_glow(0x3F7C, 0x3080E08, 0x3F80FF8, x - 8, y + 0xB, 0x20, 0x10, z + 1, pulse,
              (unsigned long long)pulse << 0x18 | 0x3F80000000808080);
    TREE_BLEND(0x8000000044, z + 1);
}

/* the skill trees' layouts by row: position and step of each line of icons */
extern struct { int x, y, dx, dy; } s_00411160[8];
/* the first tree's levels needed: heads and small icons */
extern struct { u8 v[0x10]; } s_00440638;
extern struct { u8 v[9]; } s_00440648;

/* 0x0028AD00, 0x4C4 bytes, matching. Draws the first skill tree's icons, like func_0028B1D0 (the layout
 * changes from level 4 on). */
void func_0028AD00(int z, u8 level, u8 next, int bank)
{
    u8 pulse;
    int oy;
    int ox;
    int row;
    int ly, lx;
    int i;
    int x, y;

    func_00105860(func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F06), 0);
    func_00105860(func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F05), 0);
    func_00105860(func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF9), 0);
    if (level < 4) {
        row = 0;
        lx = 0x10;
        ly = 2;
        ox = 8;
        oy = 6;
    } else {
        row = 4;
        lx = 8;
        ly = 2;
        ox = 3;
        oy = 4;
    }
    for (i = 0; i < 11; i++) {
        if (level >= s_00440638.v[i])
            func_002918B0(lx + (s_00411160[row].x + i * s_00411160[row].dx),
                          ly + s_00411160[row].y, 0x18, 0x10, z, 0x80);
    }
    for (i = 0; i < 7; i++) {
        if (level >= s_00440648.v[i])
            func_00291CF0(ox + (s_00411160[row].x + i * s_00411160[row].dx),
                          oy + s_00411160[row].y, 0x20, 0x20, z, 0x80);
    }
    pulse = func_002C5AE0(g_00772688);
    x = s_00411160[row].x;
    y = s_00411160[row].y;
    func_002C5930(bank, 0, x, y, 0, 0x80, z, 0x14, 0x14);
    for (i = 0; i < 11; i++) {
        if (next >= s_00440638.v[i]) {
            x += s_00411160[row].dx;
            func_002C5930(bank, 0, x, y, 0, 0x80, z, 0x14, 0x14);
        } else if (level >= s_00440638.v[i]) {
            x += s_00411160[row].dx;
            func_0028A580(bank, 7, x, y, z, pulse);
        } else {
            break;
        }
    }
    x = s_00411160[row + 1].x;
    y = s_00411160[row + 1].y;
    func_002C5930(bank, 1, x, y, 0, 0x80, z, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (next >= s_00440648.v[i]) {
            x += s_00411160[row + 1].dx;
            func_002C5930(bank, 1, x, y, 0, 0x80, z, 0x14, 0x14);
        } else if (level >= s_00440648.v[i]) {
            x += s_00411160[row + 1].dx;
            func_0028A580(bank, 4, x, y, z, pulse);
        } else {
            break;
        }
    }
    x = s_00411160[row + 1].x;
    func_002C5930(bank, 3, x, s_00411160[row + 2].y, 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 0, x + 0x16, s_00411160[row + 2].y, 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 3, x, s_00411160[row + 3].y, 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 1, x + 0x16, s_00411160[row + 3].y, 0, 0x80, z, 0x14, 0x14);
}

/* 0x0028B1D0, 0x560 bytes, matching. Draws the second skill tree's icons for the learnt level `level`: the
 * lines of the reached steps, then each icon (dimmed by the pulse of 0x00772688 between `level`
 * and `next`). */
/* levels each icon needs: heads, middle row, two bottom rows */
extern struct { int v[7]; } s_00440670;
extern struct { u8 v[13]; } s_00440690;
extern struct { int v[4][2]; } s_004406A0;
#define TREE2(off) (*(int *)(g_004111E0 + (off)))
#define NEED2(i) s_00440670.v[i]
#define NEED2_B(i) s_00440690.v[i]
#define NEED2_C(i, j) s_004406A0.v[i][j]
void func_0028B1D0(int z, u8 level, u8 next, int bank)
{
    int i, j;
    int x, y;
    u8 pulse;

    pulse = func_002C5AE0(g_00772688);
    for (i = 0; i < 7; i++) {
        if (level >= NEED2(i))
            func_002918B0(TREE2(0) + i * TREE2(8) + 0x10, TREE2(4) + 2, 0x18, 0x10, z, 0x80);
    }
    for (i = 0; i < 3; i++) {
        if (level >= NEED2_B(i))
            func_00291CF0(TREE2(0) + i * TREE2(8) + 8, TREE2(4) + 6, 0x20, 0x20, z, 0x80);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (level >= NEED2_C(i, j))
                func_00291AD0(TREE2(0x10) + i * TREE2(0x18) + 2,
                              TREE2(0x14) + j * TREE2(0x1C) + 8, 0x10, 0x18, z, 0x80);
        }
    }
    x = TREE2(0);
    y = TREE2(4);
    func_002C5930(bank, 0, x, y, 0, 0x80, z, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (next >= NEED2(i)) {
            x += TREE2(8);
            func_002C5930(bank, 0, x, y, 0, 0x80, z, 0x14, 0x14);
        } else if (level >= NEED2(i)) {
            x += TREE2(8);
            func_0028A580(bank, 7, x, y, z, pulse);
        } else {
            break;
        }
    }
    x = TREE2(0x10);
    y = TREE2(0x14);
    func_002C5930(bank, 1, x, y, 0, 0x80, z, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (next >= NEED2_B(i)) {
            x += TREE2(0x18);
            func_002C5930(bank, 1, x, y, 0, 0x80, z, 0x14, 0x14);
        } else if (level >= NEED2_B(i)) {
            x += TREE2(0x18);
            func_0028A580(bank, 4, x, y, z, pulse);
        } else {
            break;
        }
    }
    y = TREE2(0x14) + TREE2(0x1C);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (next >= NEED2_C(i, j))
                func_002C5930(bank, 1, TREE2(0x10) + i * TREE2(0x18), y + j * TREE2(0x1C), 0, 0x80,
                              z, 0x14, 0x14);
            else if (level >= NEED2_C(i, j))
                func_0028A580(bank, 4, TREE2(0x10) + i * TREE2(0x18), y + j * TREE2(0x1C), z,
                              pulse);
            else
                break;
        }
    }
    x = TREE2(0x20);
    func_002C5930(bank, 3, x, TREE2(0x24), 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 0, x + 0x16, TREE2(0x24), 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 3, x, TREE2(0x34), 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 1, x + 0x16, TREE2(0x34), 0, 0x80, z, 0x14, 0x14);
}

/* the third skill tree's layout (x, y, x step, y step of its four rows) and the level each icon
 * needs: heads, middle row, bottom row, the two branches */
#define TREE3(off) (*(int *)(g_00411220 + (off)))
extern struct { u8 v[0x20]; } s_00440650;
extern struct { u8 v[0x18]; } s_00440658;
extern struct { u8 v[0x10]; } s_00440660;
extern struct { u8 v[9]; } s_00440668;

/* tree_glow with the height read after the texture registers are set */
#define TREE_GLOW(tex, uv0, uv1, x, y, w, h, z, a0, colour) \
    { \
        u8 *s; \
        int y0; \
        int yy; \
        int xx; \
\
        s = func_00105860(func_00106C90(TEX_68F0F8, tex), 0); \
        U64_AT(s, 0x18) = func_00106C90(TEX_68F0F8, tex); \
        y0 = (y); \
        U64_AT(s, 0x20) = (long long)(int)((a0) & 0xFF) << 0x18 | 0x3F80000000808080; \
        U64_AT(s, 0x28) = (uv0); \
        U64_AT(s, 0x38) = (uv1); \
        yy = y0 * 0x280 / 0x1E0 * 0x1C0 / 0x200; \
        xx = (x) * 0x10 + 0x7000; \
        U64_AT(s, 0x30) = (long long)xx \
            | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000; \
        yy = ((h) + y0) * 0x280 / 0x1E0 * 0x1C0 / 0x200; \
        xx = ((w) + (x)) * 0x10 + 0x7000; \
        U64_AT(s, 0x40) = (long long)xx \
            | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000; \
        U64_AT(s, 0x20) = (colour); \
        func_00105900(s, z); \
    }

/* 0x0028B730, 0xBE0 bytes. Draws the third skill tree's icons, like func_0028B1D0, with its two
 * branches of a line and an icon at the end (highlighted between `level0` and `next0`). */
void func_0028B730(int z, u8 level, u8 next, int bank)
{
    int i;
    int x, y;
    u8 pulse;
    u8 *p;

    for (i = 0; i < 7; i++) {
        if (level >= s_00440650.v[i])
            func_002918B0(TREE3(0) + i * TREE3(8) + 0x10, TREE3(4) + 2, 0x18, 0x10, z, 0x80);
    }
    for (i = 0; i < 3; i++) {
        if (level >= s_00440658.v[i])
            func_00291CF0(TREE3(0) + i * TREE3(8) + 8, TREE3(4) + 6, 0x20, 0x20, z, 0x80);
    }
    for (i = 0; i < 4; i++) {
        if (level >= s_00440660.v[i])
            func_00291AD0(TREE3(0x10) + i * TREE3(0x18) + 2, TREE3(0x14) + 8, 0x10, 0x18, z, 0x80);
    }
    for (i = 0; i < 2; i++) {
        if (level >= s_00440668.v[i]) {
            func_002918B0(TREE3(0x20) + 0x26 + i * TREE3(0x28), TREE3(0x24) + 2, 0x18, 0x10, z,
                          0x80);
            func_002918B0(TREE3(0x30) + 0x26 + i * TREE3(0x38), TREE3(0x34) + 2, 0x18, 0x10, z,
                          0x80);
        }
    }
    pulse = func_002C5AE0(g_00772688);
    x = TREE3(0);
    y = TREE3(4);
    func_002C5930(bank, 0, x, y, 0, 0x80, z, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (next >= s_00440650.v[i]) {
            x += TREE3(8);
            func_002C5930(bank, 0, x, y, 0, 0x80, z, 0x14, 0x14);
        } else if (level >= s_00440650.v[i]) {
            x += TREE3(8);
            func_0028A580(bank, 7, x, y, z, pulse);
        } else {
            break;
        }
    }
    x = TREE3(0x10);
    y = TREE3(0x14);
    func_002C5930(bank, 1, x, y, 0, 0x80, z, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (next >= s_00440658.v[i]) {
            x += TREE3(0x18);
            func_002C5930(bank, 1, x, y, 0, 0x80, z, 0x14, 0x14);
        } else if (level >= s_00440658.v[i]) {
            x += TREE3(0x18);
            func_0028A580(bank, 4, x, y, z, pulse);
        } else {
            break;
        }
    }
    y = TREE3(0x14) + TREE3(0x1C);
    for (i = 0; i < 4; i++) {
        if (next >= s_00440660.v[i])
            func_002C5930(bank, 1, TREE3(0x10) + i * TREE3(0x18), y, 0, 0x80, z, 0x14, 0x14);
        else if (level >= s_00440660.v[i])
            func_0028A580(bank, 4, TREE3(0x10) + i * TREE3(0x18), y, z, pulse);
        else
            break;
    }
    x = TREE3(0x10);
    func_002C5930(bank, 3, x, TREE3(0x24), 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 0, x + 0x16, TREE3(0x24), 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 3, x, TREE3(0x34), 0, 0x80, z, 0x14, 0x14);
    func_002C5930(bank, 1, x + 0x16, TREE3(0x34), 0, 0x80, z, 0x14, 0x14);
    for (i = 0; i < 2; i++) {
        if (next >= s_00440668.v[i]) {
            x += TREE3(0x28);
            func_002C5930(bank, 3, x, TREE3(0x24), 0, 0x80, z, 0x14, 0x14);
            func_002C5930(bank, 0, x + 0x16, TREE3(0x24), 0, 0x80, z, 0x14, 0x14);
            func_002C5930(bank, 3, x, TREE3(0x34), 0, 0x80, z, 0x14, 0x14);
            func_002C5930(bank, 1, x + 0x16, TREE3(0x34), 0, 0x80, z, 0x14, 0x14);
        } else if (level >= s_00440668.v[i]) {
            x += TREE3(0x28);
            TREE_GLOW(0x3F7D, 0x3080C88, 0x4780DF8, x - 2, TREE3(0x24) - 2, 0x18, 0x18, z, 0x80,
                      0x3F80000080808080);
            func_002C5930(bank, 3, x, TREE3(0x24), 0, 0x80, z, 0x14, 0x14);
            TREE_BLEND(0x48, z);
            func_002C5930(bank, 3, x, TREE3(0x24), 0, pulse, z, 0x14, 0x14);
            TREE_BLEND(0x8000000044, z);
            func_0028A580(bank, 7, x + 0x16, TREE3(0x24), z, pulse);
            TREE_GLOW(0x3F7D, 0x3080C88, 0x4780DF8, x - 2, TREE3(0x34) - 1, 0x18, 0x18, z, 0x80,
                      0x3F80000080808080);
            func_002C5930(bank, 3, x, TREE3(0x34), 0, 0x80, z, 0x14, 0x14);
            TREE_BLEND(0x48, z);
            func_002C5930(bank, 3, x, TREE3(0x34), 0, pulse, z, 0x14, 0x14);
            TREE_BLEND(0x8000000044, z);
            func_0028A580(bank, 4, x + 0x16, TREE3(0x34), z, pulse);
        }
    }
}

/* MISSING ['0x411820', '0x411824', '0x411828', '0x41182c', '0x411830', '0x411834', '0x411838', '0x41183c', '0x411840', '0x411844', '0x411848', '0x41184c', '0x411850', '0x411854', '0x411858', '0x41185c'] */

extern u8 g_00669D60[];
extern char g_00440BE0[];   /* "%d"-like formats */
extern char g_00440BE8[];
extern char g_00440BF0[];

/* 0x00295C70, 0x6CC bytes, matching. Draws the window of player `p`'s group at (`x`, `y`): face, name,
 * forces, marks, troop counts with gauge, the four stats with their gauges, and the formation
 * marks (alpha `a`). */
void func_00295C70(int p, int x, int y, int a)
{
    char text[32];
    u8 **g = func_0035DD10(p);
    u16 *rec = PS2_LOADP(u16 *, PS2_LOADP(u8 *, g) + 8);
    int o = *(int *)(g_00669D60 + p * 0x48 + 0x88);
    u32 face;
    u8 *box;
    u32 k;
    u32 cur;
    u32 max;
    int i;
    int px;

    func_002C7310(x, y, 0, 0xF0, 0xE2, 0x80, a);
    face = *(u8 *)(rec + 3);
    box = func_001A93A0(x + 0x10, y + 8, 0, 0x3C, 0x44, 0x80, 0, 1);
    func_001A9B30(box, face, 1);
    func_001AA2C0(box, 0);
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41A00000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41A00000;
    func_00146B40((const unsigned char *)func_0019B170(text, rec[0], rec[1]), x + 0x50, y + 0x16,
                  0x98, 0x14, a, 0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    func_003B4FE0(func_0030AAD0(func_002F5890(o)), x + 0x50, y + 0x2C, 0, a);
    func_003B5070(func_002F4660(o), x + 0x68, y + 0x2C, 0, a);
    if (func_0036D3B0(o) != 0)
        func_003B51E0(x + 0x80, y + 0x2C, 0, a);
    else if (func_0036D400(o) != 0)
        func_003B5240(x + 0x80, y + 0x2C, 0, a);
    if (func_002F59A0(o) != 0)
        func_003B52A0(x + 0x98, y + 0x2C, 0, a);
    func_002D67E0(9, x + 0x10, y + 0x4E, 0, a, 0x80);
    func_001204B0(text, g_00440BE0, func_002F41E0(o) + 1);
    TEXT_AT(14.0f, text, x + 0x50, y + 0x4F, a, 0, 6);
    func_003B55A0(x + 0x10, y + 0x60, 0, a);
    k = ((u8 *)g - g_006A1D58) / 0x68;
    max = *(u16 *)(func_00338410(k) + 0x1C);
    func_001204B0(text, g_00440BE8, *(u16 *)(func_00338410(k) + 0x1A), max);
    TEXT_AT(14.0f, text, x + 0x50, y + 0x61, a, 0, 6);
    max = *(u16 *)(func_00338410(k) + 0x1C);
    cur = *(u16 *)(func_00338410(k) + 0x1A);
    func_001A85D0((float)cur / (float)max, 0.0f, 1.0f, x + 0x50, y + 0x71, 0, 2, 0, 0x5C, a);
    func_002D67E0(0, x + 0x10, y + 0x82, 0, a, 0x80);
    func_001A85D0(func_002CA730(o, 0), 0.0f, 1.0f, x + 0x50, y + 0x84, 0, 6, 0, 0x5C, a);
    func_001204B0(text, g_00440BF0, func_001A2070(o));
    TEXT_AT(14.0f, text, x + 0xB4, y + 0x81, a, 0, 6);
    func_002D67E0(1, x + 0x10, y + 0x94, 0, a, 0x80);
    func_001A85D0(func_002CA730(o, 1), 0.0f, 1.0f, x + 0x50, y + 0x96, 0, 7, 0, 0x5C, a);
    func_001204B0(text, g_00440BF0, func_001A2120(o));
    TEXT_AT(14.0f, text, x + 0xB4, y + 0x93, a, 0, 6);
    func_002D67E0(2, x + 0x10, y + 0xA6, 0, a, 0x80);
    func_001A85D0(func_002CA730(o, 2), 0.0f, 1.0f, x + 0x50, y + 0xA8, 0, 8, 0, 0x5C, a);
    func_001204B0(text, g_00440BF0, func_001A21D0(o));
    TEXT_AT(14.0f, text, x + 0xB4, y + 0xA5, a, 0, 6);
    func_002D67E0(3, x + 0x10, y + 0xB8, 0, a, 0x80);
    func_001A85D0(func_002CA730(o, 3), 0.0f, 1.0f, x + 0x50, y + 0xBA, 0, 9, 0, 0x5C, a);
    func_001204B0(text, g_00440BF0, func_001A2270(o));
    TEXT_AT(14.0f, text, x + 0xB4, y + 0xB7, a, 0, 6);
    func_003B5620(x + 0x10, y + 0xCA, 0, a);
    if (o < 0x1C) {
        i = 0;
        if (func_00328A60(o) >= 0) {
            px = x + 0x50;
            do {
                func_003B56E0(i, i == func_00328B00(o), px, y + 200, 0, a);
                px += 0x18;
                i++;
            } while (i <= func_00328A60(o));
        }
    }
}

/* 0x002966E0, 0x244 bytes, matching. */
void func_002966E0(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9)
{
    u32 ids[2] = { 0x12, 0x11 };               /* (template at 0x0045CE38) */
    u32 pos[4] = { 0x30, 0x100, 0x30, 0x12C }; /* (template at 0x00411890) */
    u8 text[256];
    int i;
    u32 *p, *q;

    func_002C7310(param_2, param_3, param_4, param_5, param_6, (u8)param_8, param_7);
    if (param_9 != 0)
        return;
    for (i = 0, p = pos, q = ids; i < 2; i++, p += 2, q++)
        func_002D67E0(*q, p[0], p[1], 0, param_7, 0x80);
    func_00147160((const unsigned char *)PS2_PTR(*(u32 *)(param_1 + 0x1b0)), text, 0x140, 0, 0);
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    func_00146270(text, param_2 + 0x70, param_3 + 8, param_7, 0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    func_00147160((const unsigned char *)PS2_PTR(*(u32 *)(param_1 + 0x1b4)), text, 0x140, 0, 0);
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    func_00146270(text, param_2 + 0x70, param_3 + 0x34, param_7, 0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
}
/* MISSING ['0x411890', '0x411894', '0x411898', '0x41189c'] */

/* 0x0029A1C0, 0x380 bytes, matching. A window of item names at (`x`, `y`): `n` entries of `list` (only the
 * weapons, ids below 0x1F, unless `all`), the bar of entry `sel` highlighted (another style when
 * `mode` is set), narrow with `narrow`. */
#pragma push
#pragma opt_strength_reduction off
void func_0029A1C0(int x, int y, int a, int z, u8 *list, int n, int sel, int unused, int mode,
                   int all, int narrow)
{
    u8 *s;
    int xx, yy;
    int row;
    u32 i;
    u32 id;
    int by;
    int icon;

    if (all == 0)
        n = func_0029A170(list, n);
    func_002C7310(x, y, a, narrow != 0 ? 0xA2 : 0xB8, n * 0x18 + 0x22, 0x80, z);
    s = func_00105860(func_00106C90(TEX_68F0F8, 0x3F6D), 0);
    U64_AT(s, 0x20) = 0x3F80000080808080;
    U64_AT(s, 0x28) = 0x1D880008;
    U64_AT(s, 0x38) = 0x1F080608;
    yy = (y + 2) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
    U64_AT(s, 0x30) = (long long)((x + 0x10) * 0x10 + 0x7000)
        | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
    xx = (x + 0x70) * 0x10 + 0x7000;
    U64_AT(s, 0x40) = (long long)xx
        | (long long)(((yy + 0x1C) * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | 0xFFFE00000000;
    func_00105900(s, z);
    row = 0;
    for (i = 0; i < n; i++, row++) {
        id = list[i];
        if (all != 0 || id < 0x1F) {
            if (i == (u8)sel) {
                if (mode == 0)
                    func_002C8500(x + 8, y + 0x1A + row * 0x18, a, 0x92, 0x18, 0x80, z);
                else
                    func_002C90E0(x + 8, y + 0x1A + row * 0x18, a, 0x92, 0x18, 0x80, z);
            } else {
                func_002C80A0(x + 8, y + 0x1A + row * 0x18, a, narrow != 0 ? 0x92 : 0xA8, 0x18,
                              0x80, z);
            }
        }
        if (id < 0x1F) {
            icon = id + 0x3B;
            by = y + 0x1A + row * 0x18;
            func_003B5820(icon, x + 0x12, by, 0, 0x80, z);
            func_003E3990((unsigned char *)PS2_PTR(icon), x + 0x34, by, z, 0x80);
        }
    }
}
#pragma pop

/* 0x0029AB10, 0x48 bytes, matching. */
static int func_0029AB10(u8 *param_1, int param_2)
{
    int iVar1;
    u32 uVar2;

    iVar1 = 0;
    uVar2 = 0;
    if (param_2 != 0) {
        do {
            if ((int)*(u8 *)(param_1 + uVar2) >= 0 && *(u8 *)(param_1 + uVar2) < 10) {
                iVar1 = iVar1 + 1;
            }
            uVar2 = uVar2 + 1;
        } while (uVar2 < param_2);
    }
    return iVar1;
}

/* 0x0029ABA0, 0x2E8 bytes, matching. Draws a list window at (x, y): its frame (0x002C7310, rows by
 * 0x0029AB10), three headers (0x003B5E10), then per entry of `list` below 10 a row (the
 * selected one `sel` highlighted; others dimmed when their `flags` entry is 0 or for the first
 * row without `all`), its value (0x003B5D50), its picture (0x0029AB60) and its text
 * (0x003F7110, not on the first row without `all`). */
#pragma push
#pragma opt_strength_reduction off
void func_0029ABA0(int x, int y, int a, int b, u8 *list, int n, int sel, int *flags, int all)
{
    u8 col[4];
    u32 j, v;
    int i, dim, *f;
    u8 c;

    func_002C7310(x, y, a, 0xB8, func_0029AB10(list, n) * 0x18 + 0x22, 0x80, b);
    func_003B5E10(0, x + 0x16, y + 7, a, 0x80, b);
    func_003B5E10(1, x + 0x60, y + 7, a, 0x80, b);
    func_003B5E10(2, x + 0x84, y + 7, a, 0x80, b);
    i = 0;
    j = 0;
    if (n != 0) {
        f = flags;
        do {
            v = list[j];
            if (v < 10) {
                if (j == (u8)sel) {
                    func_002C8500(x + 8, y + 0x1A + i * 0x18, a, 0xA8, 0x18, 0x80, b);
                } else {
                    c = 0x80;
                    if (flags != 0)
                        c = *f != 0 ? 0x80 : 0x40;
                    if (all == 0 && i == 0)
                        c = 0x40;
                    col[0] = c;
                    col[1] = c;
                    col[2] = c;
                    col[3] = 0x80;
                    func_002C7FA0(x + 8, y + 0x1A + i * 0x18, a, 0xA8, 0x18, 0x80, PS2_ADDR(col), b);
                }
                dim = 0;
                if (flags != 0)
                    dim = (*f != 0) ^ 1;
                if (v != 0)
                    func_003B5D50(v - 1, x + 0x60, y + 0x1B + i * 0x18, a, 0x80, b, dim);
                func_003E3990((u8 *)PS2_PTR(func_0029AB60(v)), x + 6, y + 0x19 + i * 0x18, b, 0x80);
                if (all != 0 || i != 0)
                    func_003B5B30(func_003F7110(v), x + 0x84, y + 0x1F + i * 0x18, a, 0x80, b, dim);
                i++;
            }
            j++;
            f++;
        } while (j < (u32)n);
    }
}
#pragma pop

/* 0x0029AE90, 0x268 bytes, matching. A two-column list window at (x, y) (frame 0x002C7310, headers
 * 0x003B5E10): per entry of `list` a row (the selected one `sel` highlighted by 0x002C8500, or
 * 0x002C90E0 without `all`; others dimmed when their `flags` entry is 0), then for values below
 * 10 the value (0x003B5DF0) and its picture (0x0029AB60). */
#pragma push
#pragma opt_strength_reduction off
void func_0029AE90(int x, int y, int a, int b, u8 *list, int n, int sel, int *flags, int all)
{
    u8 col[4];
    int i, *f;
    u32 j, v;
    u8 c;

    func_002C7310(x, y, a, 0xA4, 0x9A, 0x80, b);
    func_003B5E10(0, x + 0x1E, y + 7, a, 0x80, b);
    func_003B5E10(1, x + 0x68, y + 7, a, 0x80, b);
    i = 0;
    j = 0;
    if (n != 0) {
        f = flags;
        do {
            v = list[j];
            if (j == (u8)sel) {
                if (all != 0)
                    func_002C8500(x + 8, y + 0x1A + i * 0x18, a, 0x94, 0x18, 0x80, b);
                else
                    func_002C90E0(x + 8, y + 0x1A + i * 0x18, a, 0x94, 0x18, 0x80, b);
            } else {
                c = 0x80;
                if (flags != 0)
                    c = *f != 0 ? 0x80 : 0x40;
                col[0] = c;
                col[1] = c;
                col[2] = c;
                col[3] = 0x80;
                func_002C7FA0(x + 8, y + 0x1A + i * 0x18, a, 0x94, 0x18, 0x80, PS2_ADDR(col), b);
            }
            if (v < 10) {
                if (v != 0)
                    func_003B5DF0(v - 1, x + 0x68, y + 0x1B + i * 0x18, a, 0x80, b);
                func_003E3990((u8 *)PS2_PTR(func_0029AB60(v)), x + 0xE, y + 0x19 + i * 0x18, b, 0x80);
            }
            j++;
            i++;
            f++;
        } while (j < (u32)n);
    }
}
#pragma pop

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* A sliding box: from (x0, y0) `w0` x `h0` to (x1, y1) `w1` x `h1` in `frames` frames. */
typedef struct {
    short x0, y0, w0, h0;
    short x1, y1, w1, h1;
    u8 alpha0, alpha1;
    u8 frames, timer;
} SlideBox;

/* the moving parts of the screen: three spinners, then the boxes */
extern struct {
    u8 spin[3][0x18];
    u8 pad[0x14];
    SlideBox b5C, b70, b84;
    SlideBox b98[8];
    SlideBox b138, b14C, b160;
    SlideBox b174[5];
    SlideBox b1D8;
    int pad1EC[2];
    int f1F4;
} s_007802A0;

/* Puts box `b` at rest at (x, y), `w` x `h`. */
static inline void box_at(SlideBox *b, int x, int y, int w, int h, int alpha)
{
    b->x0 = x;
    b->y0 = y;
    b->w0 = w;
    b->h0 = h;
    b->x1 = x;
    b->y1 = y;
    b->w1 = w;
    b->h1 = h;
    b->frames = 0;
    b->timer = 0;
    b->alpha0 = alpha;
    b->alpha1 = alpha;
}

/* Makes it slide to (x, y), `w` x `h`, in `frames` frames. */
static inline void box_to(SlideBox *b, int x, int y, int w, int h, int alpha, int frames)
{
    b->x1 = x;
    b->y1 = y;
    b->w1 = w;
    b->h1 = h;
    b->alpha1 = alpha;
    b->frames = frames;
}

/* 0x002A86A0, 0xF64 bytes, matching. Sets the sliding boxes and spinners up for step `step` of the
 * screen. */
void func_002A86A0(int step)
{
    int i;

    s_007802A0.f1F4 = 0;
    switch (step) {
    case 0x14:
        box_at(&s_007802A0.b14C, -0x20, 0x27, 0x20, 0x18, 0x80);
        box_to(&s_007802A0.b14C, 0xE, 0x27, 0x20, 0x18, 0x80, 10);
        break;
    case 0x15:
        box_at(&s_007802A0.b160, 0x80, -0x24, 0xB8, 0x24, 0x80);
        box_to(&s_007802A0.b160, 0x80, 0xC, 0xB8, 0x24, 0x80, 10);
        break;
    case 0:
        for (i = 0; i < 4u; i++) {
            box_at(&s_007802A0.b174[i], -0x80 - (i * 0x120) / 10, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80);
            box_to(&s_007802A0.b174[i], 0x10, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80, 10 + i * 2);
        }
        box_at(&s_007802A0.b5C, 0x34, 0x3E, 0, 0, 0);
        box_to(&s_007802A0.b5C, 0x34, 0x3E, 0, 0, 0x80, 10);
        box_at(&s_007802A0.b84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80);
        box_to(&s_007802A0.b84, 4, 0x13F, 0x1F8, 0x1C, 0x80, 10);
        box_at(&s_007802A0.b70, 0x200, 0x26, 0xE8, 0x1C, 0x80);
        box_to(&s_007802A0.b70, 0x110, 0x26, 0xE8, 0x1C, 0x80, 10);
        func_002C5AC0(1.0f, s_007802A0.spin[0], 0x40, 0x40, 0, 1);
        return;
    case 1:
        for (i = 0; i < 4u; i++) {
            box_at(&s_007802A0.b174[i], 0x10, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80);
            box_to(&s_007802A0.b174[i], -0x80, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80, 10);
        }
        box_at(&s_007802A0.b70, 0x110, 0x26, 0xE8, 0x1C, 0x80);
        box_to(&s_007802A0.b70, 0x200, 0x26, 0xE8, 0x1C, 0x80, 10);
        box_at(&s_007802A0.b84, 4, 0x13F, 0x1F8, 0x1C, 0x80);
        box_to(&s_007802A0.b84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80, 10);
        s_007802A0.f1F4 = 1;
        break;
    case 2:
        for (i = 0; i < 4u; i++) {
            box_at(&s_007802A0.b174[i], -0x80 - (i * 0x120) / 10, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80);
            box_to(&s_007802A0.b174[i], 0x10, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80, 10 + i * 2);
        }
        box_at(&s_007802A0.b5C, 0x34, 0x3E, 0, 0, 0);
        box_to(&s_007802A0.b5C, 0x34, 0x3E, 0, 0, 0x80, 10);
        box_at(&s_007802A0.b84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80);
        box_to(&s_007802A0.b84, 4, 0x13F, 0x1F8, 0x1C, 0x80, 10);
        func_002C5AC0(1.0f, s_007802A0.spin[0], 0x40, 0x40, 0, 1);
        break;
    case 3:
        for (i = 0; i < 4u; i++) {
            box_at(&s_007802A0.b174[i], -0x80 - (i * 0x120) / 10, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80);
            box_to(&s_007802A0.b174[i], 0x10, 0xC0 + i * 0x1A, 0x80, 0x18, 0x80, 10 + i * 2);
        }
        for (i = 0; i < 5; i++) {
            box_at(&s_007802A0.b98[i], 0x200 + i * 0x2F0 / 10, 0x6C + i * 0x30, 0x160, 0x2E, 0x80);
            box_to(&s_007802A0.b98[i], 0x98, 0x6C + i * 0x30, 0x160, 0x2E, 0x80, 10 + i * 2);
        }
        func_002C5AC0(1.0f, s_007802A0.spin[0], 0x40, 0x40, 0, 1);
        break;
    case 4:
    case 0xB:
        for (i = 0; i < 8; i++) {
            box_at(&s_007802A0.b98[i], -0xFA - i * 0x204 / 10, 0x9C + i * 0x18, 0xFA, 0x18, 0x80);
            box_to(&s_007802A0.b98[i], 8, 0x9C + i * 0x18, 0xFA, 0x18, 0x80, 10 + i * 2);
        }
        box_at(&s_007802A0.b138, 0x200, 0x4E, 0xE2, 0x10C, 0x80);
        box_to(&s_007802A0.b138, 0x116, 0x4E, 0xE2, 0x10C, 0x80, 10);
        break;
    case 5:
        for (i = 0; i < 8; i++) {
            box_at(&s_007802A0.b98[i], -0xF8 - i * 0x200 / 10, 0x9C + i * 0x18, 0xF8, 0x18, 0x80);
            box_to(&s_007802A0.b98[i], 8, 0x9C + i * 0x18, 0xF8, 0x18, 0x80, 10 + i * 2);
        }
        box_at(&s_007802A0.b138, 0x200, 0x7C, 0xDC, 0xD6, 0x80);
        box_to(&s_007802A0.b138, 0x11C, 0x7C, 0xDC, 0xD6, 0x80, 10);
        break;
    case 6:
    case 0xC:
        for (i = 0; i < 8; i++) {
            box_at(&s_007802A0.b98[i], -0xF8 - i * 0x200 / 10, 0x9C + i * 0x18, 0xF8, 0x18, 0x80);
            box_to(&s_007802A0.b98[i], 8, 0x9C + i * 0x18, 0xF8, 0x18, 0x80, 10 + i * 2);
        }
        box_at(&s_007802A0.b138, 0x200, 0x86, 0xC4, 0xBC, 0x80);
        box_to(&s_007802A0.b138, 0x116, 0x86, 0xC4, 0xBC, 0x80, 10);
        break;
    case 0xD:
        for (i = 0; i < 8; i++) {
            box_at(&s_007802A0.b98[i], -0xD8 - i * 0x1C0 / 10, 0x50 + i * 0x18, 0xD8, 0x18, 0x80);
            box_to(&s_007802A0.b98[i], 8, 0x50 + i * 0x18, 0xD8, 0x18, 0x80, 10 + i * 2);
        }
        box_at(&s_007802A0.b138, 0x200, 0x4E, 0xE2, 0x10C, 0x80);
        box_to(&s_007802A0.b138, 0x116, 0x4E, 0xE2, 0x10C, 0x80, 10);
        break;
    case 0xE:
        for (i = 0; i < 8u; i++) {
            box_at(&s_007802A0.b98[i], -0x118 - i * 0x240 / 10, 0x50 + i * 0x18, 0x118, 0x18, 0x80);
            box_to(&s_007802A0.b98[i], 8, 0x50 + i * 0x18, 0x118, 0x18, 0x80, 10 + i * 2);
        }
        box_at(&s_007802A0.b138, 0x200, 0x4E, 0xC4, 0xBC, 0x80);
        box_to(&s_007802A0.b138, 0x120, 0x4E, 0xC4, 0xBC, 0x80, 10);
        break;
    case 0xF:
        func_0028D5D0(0xC);
        func_0028D5D0(0xE);
        break;
    case 0x10:
        for (i = 0; i < 5; i++) {
            box_at(&s_007802A0.b98[i], 0x98, 0x6C + i * 0x30, 0x160, 0x2E, 0x80);
            box_to(&s_007802A0.b98[i], 0x98, 0x6C + i * 0x30, 0x160, 0x2E, 0x80, 0);
        }
        break;
    case 0x11:
        func_0028D5D0(0xE);
        break;
    case 0x16:
        box_at(&s_007802A0.b1D8, -0x48, -0x14, 0xD8, 0x3C, 0x80);
        box_to(&s_007802A0.b1D8, 0, 0, 0x48, 0x14, 0x80, 10);
        func_002C5AC0(1.0f, s_007802A0.spin[1], 0x26, 0x26, 0, 0);
        func_002C5AC0(1.0f, s_007802A0.spin[2], 0x14, 0x14, 0, 0);
        break;
    }
}

/* MISSING ['0x411eb0', '0x411eb4', '0x411eb8', '0x411ebc'] */

/* MISSING ['0x411ec0', '0x411ec4', '0x411ec8', '0x411ecc', '0x45cec7'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* The province records (0xC60 bytes each). */
typedef struct {
    u8 unknown_0[4];
    u8 kind;
    u8 unknown_5[0xC5B];
} Province_2BF9E0;
extern Province_2BF9E0 g_00796040[];

/* 0x002BF9E0, 0xD0 bytes, matching. Map object handler (`f` in f12, object `o`): unless the battle flag
 * 0x100000 is set, by the kind of the province of `o`'s record (func_0027E660, byte +10): 3 runs
 * func_002BFAB0, 2 func_001FF450, 1 func_001FBFB0 then func_001FF450. */
void func_002BF9E0(float f, u8 *o)
{
    u8 *r;

    if (((*(u32 *)(g_00669F60 + 0x0)) & 0x100000) == 0) {
        r = (u8 *)func_0027E660(o);
        if (r != 0) {
            Province_2BF9E0 *p = &g_00796040[r[10]];

            switch (p->kind) {
            case 1:
                CALL_FO(func_001FBFB0, f, PS2_ADDR(o));
            case 2:
                CALL_FO(func_001FF450, f, o);
                break;
            case 3:
                CALL_FO(func_002BFAB0, f, o);
                break;
            }
        }
    }
}

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* MISSING ['0x795790'] */

/* the first skill tree's layout (by row) and needed levels on the officer pages */
extern struct { int x, y, dx, dy; } s_00412560[8];
extern struct { u8 v[0x10]; } s_00441F68;
extern struct { u8 v[9]; } s_00441F78;

/* 0x002D1800, 0x468 bytes, matching. Draws the first skill tree at (`x0`, `y0`), like func_002D1C70 (the
 * layout changes from level 4 on). */
void func_002D1800(int x0, int y0, int z, int alpha, u8 level)
{
    int ly, lx;
    int oy, ox;
    int row;
    int i;
    int x, y;
    u32 bank;

    bank = *(u32 *)g_00799A68;
    if (level < 4) {
        row = 0;
        lx = 0x10;
        ly = 2;
        ox = 8;
        oy = 6;
    } else {
        row = 4;
        lx = 8;
        ly = 2;
        ox = 3;
        oy = 4;
    }
    for (i = 0; i < 11; i++) {
        if (level >= s_00441F68.v[i])
            func_002918B0(lx + (x0 + s_00412560[row].x + i * s_00412560[row].dx),
                          ly + (y0 + s_00412560[row].y), 0x18, 0x10, z, alpha);
    }
    for (i = 0; i < 7; i++) {
        if (level >= s_00441F78.v[i])
            func_00291CF0(ox + (x0 + s_00412560[row].x + i * s_00412560[row].dx),
                          oy + (y0 + s_00412560[row].y), 0x20, 0x20, z, alpha);
    }
    x = s_00412560[row].x;
    y = s_00412560[row].y;
    func_002C5930(bank, 0, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    for (i = 0; i < 11; i++) {
        if (level < s_00441F68.v[i])
            break;
        x += s_00412560[row].dx;
        func_002C5930(bank, 0, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    }
    x = s_00412560[row + 1].x;
    y = s_00412560[row + 1].y;
    func_002C5930(bank, 1, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (level < s_00441F78.v[i])
            break;
        x += s_00412560[row + 1].dx;
        func_002C5930(bank, 1, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    }
    x = s_00412560[row + 1].x;
    func_002C5930(bank, 3, x0 + x, y0 + s_00412560[row + 2].y, 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 0, x0 + x + 0x16, y0 + s_00412560[row + 2].y, 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 3, x0 + x, y0 + s_00412560[row + 3].y, 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 1, x0 + x + 0x16, y0 + s_00412560[row + 3].y, 0, (u8)alpha, z, 0x14, 0x14);
}

/* the second skill tree's layout and needed levels on the officer pages (same tables as
 * func_0028B1D0's) */
#define TREE5(off) (*(int *)(g_004125E0 + (off)))
extern struct { int v[7]; } s_00441FA0;
extern struct { u8 v[0x10]; } s_00441FC0;
extern struct { int v[4][2]; } s_00441FD0;

/* 0x002D1C70, 0x4F0 bytes, matching. Draws the second skill tree at (`x0`, `y0`): the lines and the icons
 * reached at `level`, with alpha `alpha`. */
void func_002D1C70(int x0, int y0, int z, int alpha, u8 level)
{
    int i, j;
    int x, y;
    u32 bank;

    bank = *(u32 *)g_00799A68;
    for (i = 0; i < 7; i++) {
        if (level >= s_00441FA0.v[i])
            func_002918B0(x0 + TREE5(0) + i * TREE5(8) + 0x10, y0 + TREE5(4) + 2, 0x18, 0x10, z,
                          alpha);
    }
    for (i = 0; i < 3; i++) {
        if (level >= s_00441FC0.v[i])
            func_00291CF0(x0 + TREE5(0) + i * TREE5(8) + 8, y0 + TREE5(4) + 6, 0x20, 0x20, z,
                          alpha);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (level >= s_00441FD0.v[i][j])
                func_00291AD0(x0 + TREE5(0x10) + i * TREE5(0x18) + 2,
                              y0 + TREE5(0x14) + j * TREE5(0x1C) + 8, 0x10, 0x18, z, alpha);
        }
    }
    x = TREE5(0);
    y = TREE5(4);
    func_002C5930(bank, 0, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (level < s_00441FA0.v[i])
            break;
        x += TREE5(8);
        func_002C5930(bank, 0, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    }
    x = TREE5(0x10);
    y = TREE5(0x14);
    func_002C5930(bank, 1, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (level < s_00441FC0.v[i])
            break;
        x += TREE5(0x18);
        func_002C5930(bank, 1, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    }
    y = (TREE5(0x14) + TREE5(0x1C));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (level < s_00441FD0.v[i][j])
                break;
            func_002C5930(bank, 1, x0 + TREE5(0x10) + i * TREE5(0x18), y0 + y + j * TREE5(0x1C), 0,
                          (u8)alpha, z, 0x14, 0x14);
        }
    }
    x = TREE5(0x10);
    func_002C5930(bank, 3, x0 + x, y0 + TREE5(0x24), 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 0, x0 + x + 0x16, y0 + TREE5(0x24), 0, (u8)alpha, z, 0x14, 0x14);
    /* (adding the row step as a subtraction gives the original operand order) */
    func_002C5930(bank, 3, x0 + x, y0 + TREE5(0x34) - -TREE5(0x3C), 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 1, x0 + x + 0x16, y0 + TREE5(0x34) - -TREE5(0x3C), 0, (u8)alpha, z, 0x14, 0x14);
}

/* the third skill tree's layout and needed levels on the officer pages */
#define TREE6(off) (*(int *)(g_00412620 + (off)))
extern struct { u8 v[0x20]; } s_00441F80;
extern struct { u8 v[0x18]; } s_00441F88;
extern struct { u8 v[0x10]; } s_00441F90;
extern struct { u8 v[9]; } s_00441F98;

/* 0x002D2160, 0x630 bytes, matching. Draws the third skill tree at (`x0`, `y0`), like func_002D1C70. */
void func_002D2160(int x0, int y0, int z, int alpha, u8 level)
{
    int i;
    int x, y;
    u32 bank;

    bank = *(u32 *)g_00799A68;
    for (i = 0; i < 7; i++) {
        if (level >= s_00441F80.v[i])
            func_002918B0(x0 + TREE6(0) + i * TREE6(8) + 0x10, y0 + TREE6(4) + 2, 0x18, 0x10, z,
                          alpha);
    }
    for (i = 0; i < 3; i++) {
        if (level >= s_00441F88.v[i])
            func_00291CF0(x0 + TREE6(0) + i * TREE6(8) + 8, y0 + TREE6(4) + 6, 0x20, 0x20, z,
                          alpha);
    }
    for (i = 0; i < 4; i++) {
        if (level >= s_00441F90.v[i])
            func_00291AD0(x0 + TREE6(0x10) + i * TREE6(0x18) + 2, y0 + TREE6(0x14) + 8, 0x10, 0x18,
                          z, alpha);
    }
    for (i = 0; i < 2; i++) {
        if (level >= s_00441F98.v[i]) {
            func_002918B0(x0 + TREE6(0x20) + 0x26 + i * TREE6(0x28), y0 + TREE6(0x24) + 2, 0x18,
                          0x10, z, alpha);
            func_002918B0(x0 + TREE6(0x30) + 0x26 + i * TREE6(0x28), y0 + TREE6(0x34) + 2, 0x18,
                          0x10, z, alpha);
        }
    }
    x = TREE6(0);
    y = TREE6(4);
    func_002C5930(bank, 0, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    for (i = 0; i < 7; i++) {
        if (level < s_00441F80.v[i])
            break;
        x += TREE6(8);
        func_002C5930(bank, 0, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    }
    x = TREE6(0x10);
    y = TREE6(0x14);
    func_002C5930(bank, 1, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    for (i = 0; i < 3; i++) {
        if (level < s_00441F88.v[i])
            break;
        x += TREE6(0x18);
        func_002C5930(bank, 1, x0 + x, y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    }
    y = (TREE6(0x14) + TREE6(0x1C));
    for (i = 0; i < 4; i++) {
        if (level < s_00441F90.v[i])
            break;
        func_002C5930(bank, 1, x0 + TREE6(0x10) + i * TREE6(0x18), y0 + y, 0, (u8)alpha, z, 0x14, 0x14);
    }
    x = TREE6(0x10);
    func_002C5930(bank, 3, x0 + x, y0 + TREE6(0x24), 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 0, x0 + x + 0x16, y0 + TREE6(0x24), 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 3, x0 + x, y0 + TREE6(0x34), 0, (u8)alpha, z, 0x14, 0x14);
    func_002C5930(bank, 1, x0 + x + 0x16, y0 + TREE6(0x34), 0, (u8)alpha, z, 0x14, 0x14);
    for (i = 0; i < 2; i++) {
        if (level >= s_00441F98.v[i]) {
            x += TREE6(0x28);
            func_002C5930(bank, 3, x0 + x, y0 + TREE6(0x24), 0, (u8)alpha, z, 0x14, 0x14);
            func_002C5930(bank, 0, x0 + x + 0x16, y0 + TREE6(0x24), 0, (u8)alpha, z, 0x14, 0x14);
            func_002C5930(bank, 3, x0 + x, y0 + TREE6(0x34), 0, (u8)alpha, z, 0x14, 0x14);
            func_002C5930(bank, 1, x0 + x + 0x16, y0 + TREE6(0x34), 0, (u8)alpha, z, 0x14, 0x14);
        }
    }
}

extern char g_00442778[];   /* formats */
extern char g_004426B0[];

/* 0x002D8DA0, 0x140 bytes, matching. Answers the memory card manager's result `s`+0x64 (9, 7, 5, 4, 1)
 * with the next request: for 4 the save folder's name (sp+0x30) gives the slot (its 20th
 * character), then (also for 1) the title text is written to +0x24. */
void func_002D8DA0(u8 *s)
{
    char text[128];
    u8 name[128];                 /* the save folder's name (sp+0x30) */
    int r = 10;
    int k;

    switch (*(int *)(s + 0x64)) {
    case 4:
        func_00120928(name, PS2_PTR(func_0022DBE0(*(int *)(s + 0x5C) - 1)));
        func_001204B0(text, g_00442778, name, name);
        k = name[19] - 0x30;
        *(int *)(s + 0x60) = k;
        ((int *)(s + 0x20))[k] = 1;
        func_0022DE00(1, text);
        r = 1;
    case 1:
        func_001204B0(PS2_PTR(*(u32 *)(s + 0x24)), g_004426B0,
                      g_0045D5EC != 0 ? PS2_PTR(*(ps2ptr *)g_0043C27C) : PS2_PTR(*(ps2ptr *)g_0043C1C4));
        break;
    case 5:
        func_0022DDC0(0, 0);
        r = 3;
        break;
    case 7:
        func_0022DD80(*(u32 *)(s + 0xC), 0x50);
        r = 4;
        break;
    case 9:
        r = 2;
        break;
    }
    func_0022DD70(r);
    func_0022DD50();
}

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

extern u8 g_005BD6B8[];

/* 0x002E6800, 0x248 bytes, matching. Kinds 0-4: calls 0x002E67B0 with a value per kind, then
 * (unless `param_3`) marks the cell of position `param_4` in side `param_1`'s grid
 * (0x005BD6B8 + side * 0x30 + 0xC). Kind 5: marks the cell on the half-height grid, adds 3 to
 * the side's counter (0x005BD6BC) and clears the side's officer flag 0x200000. */
void func_002E6800(int param_1, int param_2, int param_3, int param_4)
{
    u8 *b = g_005BD6B8;
    float pos[2];
    u8 cx, cy;
    int v, idx, d;

    func_00191200(pos, (void *)PS2_PTR(param_4));
    cx = (int)pos[0] / 1000;
    cy = (int)pos[1] / 1000;
    if (param_2 >= 0 && param_2 < 5) {
        switch (param_2) {
        case 0:
            v = 10;
            break;
        case 1:
            v = 0xF;
            break;
        case 2:
            v = 0x1E;
            break;
        case 3:
            v = 0x14;
            break;
        case 4:
            v = 10;
            break;
        default:
            v = 0;
            break;
        }
        func_002E67B0(param_1, v);
        if (param_3 == 0) {
            idx = (cy - 0x1F) * 3;
            if (param_1 == 0)
                d = cx - 0x33;
            else
                d = cx - 0x47;
            idx += d;
            (b + param_1 * 0x30 + 0xC)[idx] = 1;
        }
    } else if (param_2 >= 5 && param_2 < 6) {
        idx = ((cy + 1) / 2 - 0x1A) * 3;
        if (param_1 == 0)
            d = cx - 0x33;
        else
            d = cx - 0x42;
        idx += d;
        (b + param_1 * 0x30 + 0xC)[idx] = 1;
        ((int *)(b + 4))[param_1] += 3;
        *(u32 *)(g_00693970 + param_1 * 0xC0 + 0x1017C) &= ~0x200000;
    }
}

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

extern char g_00459548[];   /* formats */
extern char g_00459550[];

/* 0x0037F610, 0x544 bytes, matching. Draws officer `who`'s card at (`x`, `y`) with the sprites of bank
 * `w`: portrait, name, title, five stat rows, the four counters and the three weapon rows
 * (levels `lv`, in hundredths). */
/* Officer `o`'s name sprite at (`x`, `y`). */
static inline void card_name(int w, u32 o, int x, int y)
{
    func_00383880(w, func_002F6850(o), x, y, 0, -1, -1, 1, 0x80);
}

#pragma push
#pragma opt_loop_invariants off
void func_0037F610(int w, int x, int y, int who, int *lv)
{
    char text[16];
    u32 o;
    int i;
    int xx, yy;
    char *s;

    func_002C7310(x, y, 0, 0xC4, 0x114, 0x80, 1);
    o = func_002F8F20(who);
    func_00382690(x + 0x10, y + 6, 0, 0x28, 0x2D, 1, o);
    xx = x + 0x42;
    yy = y + 0xC;
    func_00383880(w, func_002F6850(o), xx, yy, 0, -1, -1, 1, 0x80);
    func_001ABEA0((unsigned char *)PS2_PTR(w), 0x51, x + 0x10, y + 0x2E, 0, 0x28, 0x18, 0, 0, 0x28,
                  0x18, 0x80, 1, 0);
    s = func_002F2890(o);
    xx = x + 0x38;
    yy = y + 0x32;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    func_00146B40((const unsigned char *)s, xx, yy, 0x7A, 0x10, 1, 0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    func_002CA490(x + 8, y + 0x46, 0, 0xB4, 3, 0x80, 1);
    for (i = 0; i < 5; i++) {
        xx = x + 0x14;
        yy = y + 0x4A + i * 0x18;
        func_001ABEA0((unsigned char *)PS2_PTR(w), 0x120, xx, yy, 0, 0x38,
                      0x18, 0, i * 0x18 + 0x18, 0x38, 0x18, 0x80, 1, 0);
        func_002CA490(x + 0x14, y + 0x60 + i * 0x18, 0, 0x9C, 3, 0x80, 1);
    }
    s = func_0030ABF0(func_002F5CC0(o));
    xx = x + 0x4C;
    yy = y + 0x4E;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    func_00146B40((const unsigned char *)s, xx, yy, 0x58,
                  0x10, 1, 0);
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    if (who == func_00327D50())
        func_001204B0(text, g_00459548, func_002FB430(who), func_00327E50());
    else
        func_001204B0(text, g_00459550, func_002FB430(who));
    CALL_002C5020(16.0f, text, x + 0xA8, y + 0x67, 1, 0, 6);
    func_001204B0(text, g_00459550, func_002FB470(who));
    CALL_002C5020(16.0f, text, x + 0xA8, y + 0x7F, 1, 0, 6);
    func_001204B0(text, g_00459550, func_002FB3B0(who));
    CALL_002C5020(16.0f, text, x + 0xA8, y + 0x97, 1, 0, 6);
    func_001204B0(text, g_00459550, func_002FABC0(who));
    CALL_002C5020(16.0f, text, x + 0xA8, y + 0xAF, 1, 0, 6);
    for (i = 0; i < 3; i++) {
        func_003B4FE0(i, x + 0x30, y + 0xC8 + i * 0x16, 0, 1);
        xx = x + 0x44;
        yy = y + 0xC4 + i * 0x16;
        func_001ABEA0((unsigned char *)PS2_PTR(w), 0x120, xx, yy, 0, 0x38,
                      0x18, 0, (i + 6) * 0x18, 0x38, 0x18, 0x80, 1, 0);
        func_001204B0(text, g_00459550, lv[i] / 100 + 1);
        TEXT_AT(16.0f, text, x + 0x80, y + 0xC8 + i * 0x16, 1, 0, 6);
    }
}

#pragma pop

extern char g_00459560[];
typedef struct { int v[3]; } Words3;

/* A line of text in colour 6 at size `sz` (the font state is put back to 5 / 16 after it). */
#define CARD_FONT(c, sz) \
    (*(u32 *)(g_0056CCA4 + 0x0)) = (c); \
    (*(u32 *)(g_0056CCA4 + 0x4)) = (c); \
    (*(u32 *)(g_0056CCA4 + 0x8)) = (c); \
    (*(u32 *)(g_0056CCA4 + 0xC)) = (c); \
    (*(u32 *)(g_0056CCA4 + 0x1C)) = (sz); \
    (*(u32 *)(g_0056CCA4 + 0x20)) = (sz)
#define CARD_FONT_BACK() \
    (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000; \
    (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000; \
    (*(u32 *)(g_0056CCA4 + 0x0)) = 5; \
    (*(u32 *)(g_0056CCA4 + 0x4)) = 5; \
    (*(u32 *)(g_0056CCA4 + 0x8)) = 5; \
    (*(u32 *)(g_0056CCA4 + 0xC)) = 5

/* Whether `k` is one of the forces (0 to func_0030AB90() - 1). */
static inline int is_force(int k)
{
    return k >= 0 && k < func_0030AB90();
}

/* 0x0037FD50, 0xAC0 bytes, matching. Draws fief `fief`'s card at (`x`, `y`) with the sprites of bank `w`:
 * its name, up to three officers of each of two kinds, its ruler, three pairs of counters, its two
 * features and the marks of its five states. */
#pragma push
#pragma opt_loop_invariants off
void func_0037FD50(int w, int x, int y, int fief)
{
#ifdef SW2E_PC
    u32 others[16], first[16];   /* (the PS2 stack slots hold 4 entries each) */
#else
    u32 others[3];
    u32 first[3];
#endif
    char text[16];
    int n, i;
    int nother, nfirst;
    int xx, yy, mx;
    u32 *list;
    const char *s;
    int a;

    nother = nfirst = 0;
    n = func_0030C660(fief);
    list = (u32 *)func_002F7B10();
    for (i = 0; i < n; i++, list++) {
        if (func_002F3DC0(*list) == 1)
            first[nfirst++] = *list;
        else
            others[nother++] = *list;
    }
    func_002C7310(x, y, 0, 0x180, 0xD0, 0x80, 1);
    func_001ABEA0((unsigned char *)PS2_PTR(w), 0x51, x + 0x10, y + 0xC, 0, 0x28, 0x18, 0, 0x18, 0x28,
                  0x18, 0x80, 1, 0);
    s = (const char *)func_0030ABF0(fief);
    xx = x + 0x38;
    yy = y + 0xE;
    CARD_FONT(6, 0x41A00000);
    func_00146270((const unsigned char *)s, xx, yy, 1, 0);
    CARD_FONT_BACK();
    func_002CA490(x + 8, y + 0x24, 0, 0x170, 3, 0x80, 1);
    func_002CA060(x + 0xC0, y + 0x26, 0, 1, 0x9C, 0x80, 1);
    for (i = 0; i < 3; i++) {
        xx = x + 0x10;
        yy = y + 0x26 + i * 0x1A;
        func_001ABEA0((unsigned char *)PS2_PTR(w), 0x51, xx, yy, 0, 0x28, 0x18, 0, 0x30, 0x28,
                      0x18, 0x80, 1, 0);
        if (i < nother) {
            s = (const char *)func_002F2890(others[i]);
            xx = x + 0x38;
            yy = y + 0x28 + i * 0x1A;
            CARD_FONT(6, 0x41800000);
            func_00146B40((const unsigned char *)s, xx, yy, 0x7A, 0x10, 1, 0);
            CARD_FONT_BACK();
            func_00380990(w, others[i], x + 0x38, y + 0x38 + i * 0x1A);
        }
    }
    func_002CA490(x + 0x10, y + 0x79, 0, 0xB0, 3, 0x80, 1);
    for (i = 0; i < 3; i++) {
        xx = x + 0x10;
        yy = y + 0x7C + i * 0x1A;
        func_001ABEA0((unsigned char *)PS2_PTR(w), 0x51, xx, yy, 0, 0x28, 0x18, 0, 0x48, 0x28,
                      0x18, 0x80, 1, 0);
        if (i < nfirst) {
            s = (const char *)func_002F2890(first[i]);
            xx = x + 0x38;
            yy = y + 0x7E + i * 0x1A;
            CARD_FONT(6, 0x41800000);
            func_00146B40((const unsigned char *)s, xx, yy, 0x7A, 0x10, 1, 0);
            CARD_FONT_BACK();
            func_00380990(w, first[i], x + 0x38, y + 0x8E + i * 0x1A);
        }
    }
    func_001ABEA0((unsigned char *)PS2_PTR(w), 0x51, x + 0xC8, y + 0xC, 0, 0x28, 0x18, 0, 0, 0x28,
                  0x18, 0x80, 1, 0);
    s = (const char *)func_002F2890(func_002F8F20(func_0030AFF0(fief)));
    xx = x + 0xF0;
    yy = y + 0xE;
    CARD_FONT(6, 0x41A00000);
    func_00146B40((const unsigned char *)s, xx, yy, 0x7A, 0x14, 1, 0);
    CARD_FONT_BACK();
    for (i = 0; i < 3; i++) {
        int rows[3] = { 0x0, 0x2, 0x3 };

        xx = x + 0xC8;
        yy = y + 0x28 + i * 0x18;
        func_001ABEA0((unsigned char *)PS2_PTR(w), 0x122, xx, yy, 0, 0x38,
                      0x18, 0, rows[i] * 0x18, 0x38, 0x18, 0x80, 1, 0);
        func_002CA490(x + 0xC8, y + 0x3E + i * 0x18, 0, 0xA8, 3, 0x80, 1);
    }
    a = func_0030AD80(fief);
    func_001204B0(text, g_00459548, a, func_0030AE80(fief));
    CALL_002C5020(16.0f, text, x + 0x164, y + 0x2C, 1, 0, 6);
    a = func_0030B090(fief);
    func_001204B0(text, g_00459548, a, func_0030ACE0(fief));
    CALL_002C5020(16.0f, text, x + 0x164, y + 0x44, 1, 0, 6);
    if (func_0032EB10() != 0 || is_force(func_00327D50()))
        func_001204B0(text, g_00459550, func_002F7D90(6, func_002F8500, fief, 0, 0, 0));
    else
        func_001204B0(text, g_00459560);
    CALL_002C5020(16.0f, text, x + 0x164, y + 0x5C, 1, 0, 6);
    func_001ABEA0((unsigned char *)PS2_PTR(w), 0x122, x + 0xC8, y + 0x70, 0, 0x38, 0x18, 0, 0x60, 0x38,
                  0x18, 0x80, 1, 0);
    s = (const char *)PS2_PTR(((ps2ptr *)g_0042D3E0)[func_0030AC90(fief, 0)]);
    xx = x + 0x104;
    yy = y + 0x76;
    CARD_FONT(6, 0x41800000);
    func_00146B40((const unsigned char *)s, xx, yy, 0x80, 0x10, 1, 0);
    CARD_FONT_BACK();
    s = (const char *)func_00372E10(func_0030AC90(fief, 1));
    xx = x + 0x104;
    yy = y + 0x8A;
    CARD_FONT(6, 0x41800000);
    func_00146B40((const unsigned char *)s, xx, yy, 0x80, 0x10, 1, 0);
    CARD_FONT_BACK();
    func_002CA490(x + 0xC8, y + 0x9C, 0, 0xA8, 3, 0x80, 1);
    func_001ABEA0((unsigned char *)PS2_PTR(w), 0x122, x + 0xC8, y + 0x9C, 0, 0x38, 0x18, 0, 0x78, 0x38,
                  0x18, 0x80, 1, 0);
    for (i = 0, mx = x + 0x104; i < 4; i++) {
        if (func_0030B240(fief, i + 1) == 2) {
            yy = y + 0x9D;
            func_001ABE40((unsigned char *)PS2_PTR(w), i + 0x124, mx, yy, 0, 0x18, 0x14, 0x80,
                          1, 0);
            mx += 0x1A;
        }
    }
    func_002CA490(x + 0xC8, y + 0xB2, 0, 0xA8, 3, 0x80, 1);
    func_001ABEA0((unsigned char *)PS2_PTR(w), 0x122, x + 0xC8, y + 0xB4, 0, 0x38, 0x18, 0, 0x90, 0x38,
                  0x18, 0x80, 1, 0);
    if (func_0030B240(fief, 0) == 2)
        func_001ABE40((unsigned char *)PS2_PTR(w), 0x123, x + 0x104, y + 0xB5, 0, 0x18, 0x14, 0x80, 1,
                      0);
}
#pragma pop
/* MISSING ['0x417468', '0x41746c', '0x417470'] */

#define PAD1(T, off) (*(T *)(g_0050074C + (off)))
/* The controller fields at `off`, 0 while the controller is not ready. */
#define PAD1_VALUE(off, ok) \
    ((u16)((PAD1(u8, (ok)) & 1 ? (PAD1(u8, (ok) + 1) & 1) == 1 : 0) ? PAD1(u16, off) : 0))
#define MENU_SOUND(k) func_0023AD10(k, 0, 0x2CDC, 0x2CDC, 0x1000)

/* the officer line-up's choice of each side (8: the end entry) */
typedef struct { u8 pad[0x30]; int sel[2]; } LineupSel;

/* 0x0038ED90, 0x6E8 bytes, matching. The line-up screen's controls: choose a slot (cross), empty it
 * (square), leave (triangle), move the cursor (up / down). */
void func_0038ED90(void)
{
    char text[256];
    u8 *st;
    LineupSel *m;
    u8 *w;
    int side;
    int pressed, held;
    int *sel;
    int a;

    st = func_00390940();
    m = (LineupSel *)PS2_PTR(func_0038E730());
    w = (u8 *)PS2_PTR(func_0038E750());
    func_0038E770();
    if (*(int *)(st + 0x8E6C) == 6)
        side = 0;
    else if (*(int *)(st + 0x8E6C) == 7)
        side = 1;
    else
        side = 0;
    pressed = PAD1_VALUE(0, 0x18);
    held = PAD1_VALUE(2, 0x18);
    sel = (int *)((u8 *)m + side * 4 + 0x30);
    func_002F7B10();
    if (func_00102960(0) == 0 || func_003DC2D0(0x13) != 0 || func_003DC2D0(0x14) != 0)
        return;
    if ((PAD1_VALUE(0x88, 0xA0) & 0x800) != 0 && side == 0) {
        func_003622F0(1, 8);
        m->sel[side] = 1;
        func_0038E940(0, 0);
        MENU_SOUND(1);
        *(int *)(w + 0x61F0) = 1;
        func_003D96A0(0, func_003620E0(0, 1));
        *(int *)(st + 0x8E64) = 6;
        func_0038E790();
    } else if (pressed & 0x40) {
        if (*sel == 8) {
            if (func_00362160(side, func_00362320(0)) == 0x252) {
                MENU_SOUND(4);
            } else {
                MENU_SOUND(1);
                if (*(int *)(st + 0x8E6C) == 6) {
                    func_0038E7C0(0);
                } else if (*(int *)(st + 0x8E6C) == 7) {
                    if ((u32)func_00362320(1) < 8)
                        *(u32 *)g_00669F60 = (*(u32 *)g_00669F60 | 2) & ~1;
                    func_0017DF10();
                    func_001B8F60(0, 6, 8);
                    *(int *)(st + 0x8E6C) = 9;
                    *(int *)(st + 0x8EB8) = 0;
                }
            }
        } else if (side == 0 && m->sel[side] == 1 && (u32)func_00362320(1) < 8) {
            MENU_SOUND(4);
        } else if (func_0038E940(side, func_0038E8F0(m->sel[side])) != 0) {
            MENU_SOUND(1);
            *(int *)(st + 0x8E64) = *(int *)(st + 0x8E6C);
            *(int *)(w + 0x61F0) = 0;
            a = func_0038E8F0(m->sel[side]);
            func_003D96A0(a, func_003620E0(side, func_0038E880(*sel)));
            func_0038E790();
        } else {
            MENU_SOUND(4);
            func_001204B0(text, func_00372530());
            func_001B8BF0();
            func_001AE9F0(0, text, 1);
            func_001AFC50(0);
        }
    } else if (pressed & 0x10) {
        MENU_SOUND(2);
        if (*(int *)(st + 0x8E6C) == 6)
            func_00390950();
        else if (*(int *)(st + 0x8E6C) == 7)
            func_0038E7C0(1);
    } else if ((pressed & 0x80) && *sel != 8) {
        if (func_00362160(side, func_0038E880(*sel)) != 0x252 && (side != 1 || *sel != 0)) {
            MENU_SOUND(1);
            func_00362110(side, func_0038E880(*sel), 0x252);
            func_00362220(side, func_0038E880(*sel), 0);
            func_003621B0(side, func_0038E880(*sel), 0);
            if (*sel == 0)
                func_00362990(side, 0x2F9);
            else if (*sel == 1 && side == 0 && (u32)func_00362320(1) < 8)
                func_003622F0(1, 8);
        }
    } else if (held & 0x4000) {
        if (*sel < 8) {
            MENU_SOUND(0);
            *sel = *sel + 1;
        } else if (pressed & 0x4000) {
            MENU_SOUND(0);
            *sel = 0;
        }
    } else if (held & 0x1000) {
        if (*sel > 0) {
            MENU_SOUND(0);
            *sel = *sel - 1;
        } else if (pressed & 0x1000) {
            MENU_SOUND(0);
            *sel = 8;
        }
    }
}

/* MISSING ['0x7ba7f8'] */

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
