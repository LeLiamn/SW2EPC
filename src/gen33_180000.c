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
#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#else
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
#endif
#ifndef SW2E_PC
/* The original callers here pass a ninth argument (whether it is the first row). */
#define SW2E_OWN_PROTO_func_00383360
void func_00383360(int, int, int, int, int, int, int, int, int);
#define DRAW_ROW(a, b, c, d, e, f, g, h, i) func_00383360(a, b, c, d, e, f, g, h, i)
#else
#define DRAW_ROW(a, b, c, d, e, f, g, h, i) func_00383360(a, b, c, d, e, f, g, h)
#endif
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original callers set the floats up in the callee's real order (same registers). */
#define SW2E_OWN_PROTO_func_00146CA0
int func_00146CA0(const unsigned char *, float);
#define TEXT_W(scale, text) func_00146CA0(text, scale)
#else
#define TEXT_W(scale, text) func_00146CA0(scale, text)
#endif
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
extern u8 g_0043C5A8[];
extern u8 g_0043C5F0[];
extern u8 g_0043C6DC[];
extern u8 g_0043C6E0[0x4];
extern u8 g_0043C78C[0x4];
extern u8 g_0043C790[0x4];
extern u8 g_0043C7C8[0x4];
extern u8 g_0043C7E8[0x4];
extern u8 g_0043C82C[0x4];
extern u8 g_0043C830[0x4];
extern u8 g_0043C834[0x4];
extern u8 g_0043C840[];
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
typedef struct { int x, y; } CsPos;
extern CsPos g_004483A0[13];               /* the officer choice screen's positions */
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
extern char g_00440BE8[];                /* "%d/%d"-like format */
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
extern float g_0045D4A4;   /* (small data) the swirl's height (0-48) */
extern float g_0045D4A8;   /* (small data) the swirl's angle */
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
int func_002F7D90();
int func_00412020();
int func_00412490();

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
    bVar1 = *(u8 *)PS2_PTR(param_3 + uVar9 * 3 + 0x40c7e0);   /* (param_3: the column, 0-2) */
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

/* 0x0020EEC0, 0xE8 bytes, matching. Writes the 0x80-byte packet head at `p` (VIF / GIF set-up); returns
 * the end. */
static inline u32 *pk20_words(u32 *q, u32 a, u32 b, u32 c, u32 d)
{
    q[0] = a;
    q[1] = b;
    q[2] = c;
    q[3] = d;
    return q + 4;
}

typedef unsigned long long pk20_u64;
static inline u32 *pk20_qword(u32 *q, pk20_u64 lo, pk20_u64 hi)
{
    pk20_u64 *d = (pk20_u64 *)q;

    d[0] = lo;
    d[1] = hi;
    return (u32 *)(d + 2);
}

static inline u32 *pk20_gif_ad(u32 *q, pk20_u64 tag, pk20_u64 regs, pk20_u64 data, pk20_u64 reg)
{
    pk20_u64 *d = (pk20_u64 *)q;

    d[0] = tag;
    d[1] = regs;
    d[2] = data;
    d[3] = reg;
    return (u32 *)(d + 4);
}

static inline u32 *pk20_sprite(u32 *q, u32 rgba3, u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1)
{
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = rgba3;
    q[4] = x0;
    q[5] = y0;
    q[6] = z0;
    q[7] = 0;
    q[8] = x1;
    q[9] = y1;
    q[10] = z1;
    q[11] = 0;
    return q + 12;
}

u8 *func_0020EEC0(u8 *p)
{
    u32 *q = (u32 *)p;

    q = pk20_words(q, 0x10000002, 0, 0x13000000, 0x50000002);
    q = pk20_gif_ad(q, 0x1000000000008001ULL, 0xE, 0x32001, 0x47);
    q = pk20_words(q, 0x10000004, 0, 0x13000000, 0x50000004);
    q = pk20_qword(q, 0x3007400000008001ULL, 0x441);
    q = pk20_sprite(q, 0x80, 0x7000, 0x7900, 0xFFFF0, 0x9000, 0x8700, 0xFFFF0);
    return (u8 *)q;
}

/* One GS quadword (packet writes go through put_qword33, which the original inlines). */
typedef struct {
    unsigned long long lo, hi;
} Qword33;

static inline Qword33 *put_qword33(Qword33 *q, unsigned long long lo, unsigned long long hi)
{
    q->lo = lo;
    q->hi = hi;
    return q + 1;
}

/* 0x00228320, 0x80 bytes, matching. */
int func_00228320(u32 *param_1)
{
    Qword33 *q;

    param_1[0] = 0x10000003;
    param_1[1] = 0;
    param_1[2] = 0x11000000;
    param_1[3] = 0x50000003;
    q = (Qword33 *)(param_1 + 4);
    q = put_qword33(q, 0x1000000000008002ULL, 0xe);
    q = put_qword33(q, 0x40099, 0x4c);
    q = put_qword33(q, 0x7c0000007800ULL, 0x18);
    return PS2_ADDR(q);
}

/* 0x002283A0, 0xB4 bytes, matching. */
int func_002283A0(u32 *param_1)
{
    Qword33 *q;

    param_1[0] = 0x10000003;
    param_1[1] = 0;
    param_1[2] = 0x11000000;
    param_1[3] = 0x50000003;
    q = (Qword33 *)(param_1 + 4);
    q = put_qword33(q, 0x1000000000008002ULL, 0xe);
    q = put_qword33(q, 0x80040, 0x4c);
    if ((*(u32 *)(g_0045D1F0 + 0x0)) != 0)
        param_1 = (u32 *)put_qword33(q, 0x790800007000ULL, 0x18);
    else
        param_1 = (u32 *)put_qword33(q, 0x790000007000ULL, 0x18);
    return PS2_ADDR(param_1);
}
/* MISSING ['0x45d1f0'] */

/* MISSING ['0x45cdb8', '0x45d4a0'] */

static inline u32 *pk22_words(u32 *q, u32 a, u32 b, u32 c, u32 d)
{
    q[0] = a;
    q[1] = b;
    q[2] = c;
    q[3] = d;
    return q + 4;
}

static inline u32 *pk22_qword(u32 *q, pk20_u64 lo, pk20_u64 hi)
{
    pk20_u64 *d = (pk20_u64 *)q;

    d[0] = lo;
    d[1] = hi;
    return (u32 *)(d + 2);
}

static inline u32 *pk22_pair(u32 *q, u32 a, u32 b)
{
    q[0] = a;
    q[1] = b;
    return q + 2;
}

/* 0x00228A00, 0x134 bytes, matching. Writes eight upload packets (one 0x40-pixel column each, height
 * 0x00100FC0) to `q`, each followed by the reference to the swirl's current half (`base` +
 * scratchpad 0x70000150 x 0x90 + 0x40); returns the end. */
int func_00228A00(u32 *q, int base)
{
    u32 i;
    u32 x;
    pk20_u64 lo;

    for (i = 0, x = 0; i < 8; i++, x += 0x40) {
        q = pk22_words(q, 0x10000002, 0, 0x11000000, 0x50000002);
        q = pk22_qword(q, 0x1000000000008001ULL, 0xE);
        lo = (pk20_u64)x | (pk20_u64)((i + 1) * 0x40 - 1) << 16;
        lo |= (pk20_u64)(long long)(func_00100FC0() - 1) << 48;
        q = pk22_qword(q, lo, 0x40);
        q = pk22_pair(q, 0x30000009, base + g_70000150 * 0x90 + 0x40);
        q = pk22_pair(q, 0x11000000, 0x50000009);
    }
    return (int)PS2_ADDR(q);
}

/* 0x00228B40, 0x328 bytes. Steps the screen swirl (angle 0x0045D4A8 +1 degree, height 0x0045D4A4
 * toward 48 by at most 1) and writes its sprite into the current half (scratchpad 0x70000150)
 * of the sprite packets 0x00749C80 (0x0045CDBC == 1) or 0x00749BC0, then eight upload packets
 * referring to it to `q`; returns the end. */
extern u8 g_00749BC0[];
extern u8 g_00749C80[];
int func_00228B40(u32 *q)
{
    u8 *s;
    float a;
    float h;
    float d;
    u32 i;
    u32 x;
    pk20_u64 lo;

    a = g_0045D4A8 + 0.017453292f;
    if (3.1415927f < a)
        a = a - 6.2831855f;
    else if (!(-3.1415927f < a))
        a = 6.2831855f + a;
    g_0045D4A8 = a;
    if (g_0045CDBC == 1)
        s = g_00749C80 + g_70000150 * 0x60;
    else
        s = g_00749BC0 + g_70000150 * 0x60;
    d = 48.0f - g_0045D4A4;
    if (d < -1.0f)
        d = -1.0f;
    else if (!(d <= 1.0f))
        d = 1.0f;
    h = g_0045D4A4 + d;
    h = 48.0f <= h ? 48.0f : h;
    g_0045D4A4 = 0.0f <= h ? h : 0.0f;
    *(int *)(s + 0x1C) = (int)g_0045D4A4;
    *(int *)(s + 0x30) = (int)(g_0045D4A4 * -0.05f) * 0x10 + 0x7000;
    *(int *)(s + 0x34) = (int)(g_0045D4A4 * -0.05f) * 0x10 + 0x7900;
    *(int *)(s + 0x50) = (int)(g_0045D4A4 * 0.05f) * 0x10 + 0x9000;
    *(int *)(s + 0x54) = (int)(g_0045D4A4 * 0.05f) * 0x10 + 0x8700;
    for (i = 0, x = 0; i < 8; i++, x += 0x40) {
        q = pk22_words(q, 0x10000002, 0, 0x11000000, 0x50000002);
        q = pk22_qword(q, 0x1000000000008001ULL, 0xE);
        lo = (pk20_u64)x | (pk20_u64)((i + 1) * 0x40 - 1) << 16;
        lo |= (pk20_u64)(long long)(func_00100FC0() - 1) << 48;
        q = pk22_qword(q, lo, 0x40);
        q = pk22_pair(q, 0x30000006, (int)PS2_ADDR(s));
        q = pk22_pair(q, 0x11000000, 0x50000006);
    }
    return (int)PS2_ADDR(q);
}

static inline u32 *pk29_gif_ad2(u32 *q, pk20_u64 tag, pk20_u64 regs, pk20_u64 d0, pk20_u64 r0,
                                pk20_u64 d1, pk20_u64 r1)
{
    pk20_u64 *d = (pk20_u64 *)q;

    d[0] = tag;
    d[1] = regs;
    d[2] = d0;
    d[3] = r0;
    d[4] = d1;
    d[5] = r1;
    return (u32 *)(d + 6);
}

/* 0x00229800, 0x238 bytes, matching. Writes the swirl's eight column copies (upload of a 0x40-pixel
 * column, then a sprite drawing it back) to `q`, then the full-screen upload packet head; returns
 * the end. */
int func_00229800(u32 *q)
{
    u32 i;
    u32 x;
    pk20_u64 lo;

    for (i = 0, x = 0; i < 8; i++, x += 0x40) {
        q = pk22_words(q, 0x10000002, 0, 0x11000000, 0x50000002);
        q = pk22_qword(q, 0x1000000000008001ULL, 0xE);
        lo = (pk20_u64)x | (pk20_u64)((i + 1) * 0x40 - 1) << 16;
        lo |= (pk20_u64)(long long)(func_00100FC0() - 1) << 48;
        q = pk22_qword(q, lo, 0x40);
        q = pk22_words(q, 0x10000003, 0, 0x11000000, 0x50000003);
        q = pk29_gif_ad2(q, 0x1000000000008002ULL, 0xE, 0x31001, 0x47, 0x8000000040ULL, 0x42);
        q = pk22_words(q, 0x10000004, 0, 0x11000000, 0x50000004);
        q = pk22_qword(q, 0x3027400000008001ULL, 0x441);
        q = pk20_sprite(q, 0, 0x7000, 0x7900, 0, 0x8FF0, 0x86F8, 0);
    }
    q = pk22_words(q, 0x10000002, 0, 0x11000000, 0x50000002);
    q = pk22_qword(q, 0x1000000000008001ULL, 0xE);
    lo = (pk20_u64)(long long)(func_00100FB0() - 1) << 16;
    lo |= (pk20_u64)(long long)(func_00100FC0() - 1) << 48;
    q = pk22_qword(q, lo, 0x40);
    return (int)PS2_ADDR(q);
}

/* MISSING ['0x40e940', '0x40e944', '0x40e948', '0x40e94c', '0x40e950', '0x40e954', '0x40e958', '0x40e95c', '0x40e960', '0x40e964'] */

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* 0x00246B40, 0x30 bytes, matching. */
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
  lVar4 = func_002486A0(param_1,PS2_ADDR(param_2),(u8 *)PS2_PTR((u32)bVar1 * 0x630 + 0x574de0),(u8 *)PS2_PTR(param_3),(u8 *)PS2_PTR(param_4));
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

/* 0x00297890, 0x370 bytes, matching. Draws base entry `e` (+0x08 its record, +0x10 its base index) at
 * (x, y): the frame, the portrait of record +6, the name (0x0019B170 of the record's two
 * halfwords), the mark, the values +0x1A / +0x1C of 0x00338410 as text and gauge, then the
 * gauge of the base's strength (+0x4C, or 350 / 650 by the owner's +0x79 when settings bits
 * 0xC are set). */
void func_00297890(u8 *e, int x, int y, int layer)
{
    char buf[128];
    u16 *rec = (u16 *)PS2_PTR(*(ps2ptr *)(e + 8));
    u8 *b = g_00693970 + 0xE3E8 + *(int *)(e + 0x10) * 0x68;
    u8 *w;
    int k;
    u32 n, m;
    int v;
    u32 face;

    func_002C7310(x, y, 0, 0xDE, 0x62, 0x80, layer);
    face = *(u8 *)(rec + 3);
    w = func_001A93A0(x - 0x10, y - 0x1E, 0, 0x40, 0x48, 0x80, 0, 1);
    func_001A9B30(w, face, 1);
    func_001AA2C0(w, 0);
    *(u32 *)(g_0056CCA4 + 0x0) = 6;
    *(u32 *)(g_0056CCA4 + 0x4) = 6;
    *(u32 *)(g_0056CCA4 + 0x8) = 6;
    *(u32 *)(g_0056CCA4 + 0xC) = 6;
    *(float *)(g_0056CCA4 + 0x1C) = 20.0f;
    *(float *)(g_0056CCA4 + 0x20) = 20.0f;
    func_00146B40((const unsigned char *)func_0019B170(buf, rec[0], rec[1]), x + 0x34, y + 0x12,
                  0x98, 0x14, layer, 0);
    *(float *)(g_0056CCA4 + 0x1C) = 16.0f;
    *(float *)(g_0056CCA4 + 0x20) = 16.0f;
    *(u32 *)(g_0056CCA4 + 0x0) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    func_003B55A0(x + 0x10, y + 0x2A, 0, layer);
    k = (b - (g_00693970 + 0xE3E8)) / 0x68;
    m = *(u16 *)(func_00338410(k) + 0x1C);
    func_001204B0(buf, g_00440BE8, *(u16 *)(func_00338410(k) + 0x1A), m);
    TEXT_AT(12.0f, buf, x + 0x48, y + 0x2B, layer, 0, 6);
    m = *(u16 *)(func_00338410(k) + 0x1C);
    n = *(u16 *)(func_00338410(k) + 0x1A);
    func_001A85D0((float)n / (float)m, 0.0f, 1.0f, x + 0x48, y + 0x38, 0, 2, 0, 0x5C, layer);
    func_002D67E0(0xF, x + 0x10, y + 0x46, 0, layer, 0x80);
    if ((*(u32 *)g_00669F60 & 0xC) != 0) {
        v = PS2_LOADP(u8 *, b)[0x79] == 0 ? 0x15E : 0x28A;
    } else {
        v = *(int *)(b + 0x4C);
    }
    func_001A85D0((float)v / 1000.0f, 0.0f, 1.0f, x + 0x48, y + 0x4A, 0, 6, 0, 0x5C, layer);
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

/* 0x002E59C0, 0x7C bytes, matching. */
int func_002E59C0(u32 *param_1)
{
    Qword33 *q;

    param_1[0] = 0x10000003;
    param_1[1] = 0;
    param_1[2] = 0x13000000;
    param_1[3] = 0x50000003;
    q = (Qword33 *)(param_1 + 4);
    q = put_qword33(q, 0x1000000000008002ULL, 0xe);
    q = put_qword33(q, 0x20099, 0x4c);
    q = put_qword33(q, 0x7c0000007c00ULL, 0x18);
    return PS2_ADDR(q);
}

/* 0x002E5A40, 0xB4 bytes, matching. */
int func_002E5A40(u32 *param_1)
{
    Qword33 *q;

    param_1[0] = 0x10000003;
    param_1[1] = 0;
    param_1[2] = 0x13000000;
    param_1[3] = 0x50000003;
    q = (Qword33 *)(param_1 + 4);
    q = put_qword33(q, 0x1000000000008002ULL, 0xe);
    q = put_qword33(q, 0x80040, 0x4c);
    if ((*(int *)g_0045D1F0) != 0)
        param_1 = (u32 *)put_qword33(q, 0x790800007000ULL, 0x18);
    else
        param_1 = (u32 *)put_qword33(q, 0x790000007000ULL, 0x18);
    return PS2_ADDR(param_1);
}

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

/* 0x00369FE0, 0x574 bytes. Draws the officer choice screen (state 0x007B95E8: +0 cursor, +8,
 * +0xC, +0x10 timer, +0x14 the eight officers; positions 0x004483A0): the two tabs (the second
 * one lit when 0x00369C50), the officer rows (all eight unless 0x00369C30), the OK row, the
 * pages, the blinking mark, and the help line for the row under the cursor. */
#define CS_AT(k) (*(int *)(g_007B95E8 + (k)))
typedef struct { u8 pad[0x1C]; int officer[8]; } CsList;
#define CS_OFFICER(i) (((CsList *)g_007B95E0)->officer[i])

static inline int cs_officer_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

void func_00369FE0(void)
{
    int i;
    int flag;
    int v;
    int k;
    int r;

    if (func_00369C30() == 0) {
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[0].x + 8, g_004483A0[0].y + 0x67, 0, 0x78, 0x18, 0, 0, 0x78,
                      0x18, 0x80, 1, 0);
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[1].x + 8, g_004483A0[1].y + 0x67, 0, 0x78, 0x18, 0, 0x18,
                      0x78, 0x18, 0x80, 1, 0);
    } else if (func_00369C50() != 0) {
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[0].x + 8, g_004483A0[0].y + 0x67, 0, 0x78, 0x18, 0, 0, 0x78,
                      0x18, 0x80, 1, 0);
    } else {
        func_001ABEA0(func_0030D7D0(), 8, g_004483A0[0].x + 8, g_004483A0[0].y + 0x67, 0, 0x78, 0x18, 0, 0x18,
                      0x78, 0x18, 0x80, 1, 0);
    }
    if (func_00369C30() == 0) {
        for (i = 0; i < 8; i++) {
            v = CS_OFFICER(i);
            if (i < 3 || i == 6)
                flag = 0;
            else
                flag = 1;
            DRAW_ROW((int)PS2_ADDR(func_0030D7D0()), g_004483A0[4 + i].x + 8,
                     g_004483A0[4 + i].y + 0x67, 0, 1, flag, v, CS_AT(0) == i, i == 0);
        }
    } else {
        v = CS_OFFICER(0);
        DRAW_ROW((int)PS2_ADDR(func_0030D7D0()), g_004483A0[4].x + 8, g_004483A0[4].y + 0x67, 0, 1, 0, v,
                 CS_AT(0) == 0, 1);
    }
    if (CS_AT(0) == 8)
        func_002C6040(g_004483A0[12].x - 0x3C, g_004483A0[12].y + 99, 0x100, 0x20, 1, 0x80);
    func_00369D30(0, g_004483A0[4].x + 0xB4, g_004483A0[4].y + 100, 1);
    if (CS_AT(0xC) != 0)
        func_00369D30(1, g_004483A0[5].x + 0xB4, g_004483A0[5].y + 100, 1);
    func_003AEF30(CS_AT(8));
    if (func_00369D00() != 0 && CS_AT(0xC) == 0) {
        k = CS_AT(0x10) % 0x32;
        if (k > 0x19)
            k = 0x32 - k;
        func_001ABE40(func_0030D7D0(), 0x12D, 0xC0, 0x78, 0, 0x80, 0x18, (k << 7) / 0x19, 1, 0);
    }
    r = func_00369C90();
    func_003B4740(g_004483A0[12].x + 8, g_004483A0[12].y + 0x67, 0, 1, CS_AT(0) == 8, !r);
    if (func_00369C50() != 0) {
        if (CS_AT(0) != 8 && cs_officer_ok(((int *)(g_007B95E0 + 0x1C))[CS_AT(0)]))
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C840), 0x80, 2);
        else
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C5F0), 0x80, 2);
    } else {
        if (CS_AT(0) != 8 && cs_officer_ok(((int *)(g_007B95E0 + 0x1C))[CS_AT(0)]))
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C6DC), 0x80, 2);
        else
            func_001A7DC0((const char *)PS2_PTR(*(ps2ptr *)g_0043C5A8), 0x80, 2);
    }
    CS_AT(0x10) = CS_AT(0x10) + 1;
}

/* 0x0036C9A0, 0x4A8 bytes. */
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
        iVar6 = PS2_ADDR(func_00338410((int)(PS2_ADDR(piVar5) - 0x1a8756 * 4) / 0x68));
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
  lVar5 = TEXT_W(16.0f,(const unsigned char *)PS2_PTR(uVar3));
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
    TEXT_AT(16.0f,(char *)(auStack_10),iVar9 + 0x110,iVar8,1,0,6);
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

/* 0x003B34A0, 0x444 bytes. */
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
