/*

 * gen30_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra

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
typedef unsigned long long u64;



extern u8 g_0072CEB0[0x18];

extern u8 g_0072CFD0[0x18];

extern u8 g_007496F0[0x18];

extern u8 g_00772D30[0x18];

extern u8 g_00780338[0x18];

extern u8 g_007803D8[0x18];

extern u8 g_00794E58[0x18];

extern u8 g_00794F48[0x18];

extern u8 g_00794F70[0x18];

extern u8 g_00794F84[0x18];

extern u8 g_00794FAC[0x18];

extern u8 g_00794FC4[0x18];

#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C5020
void func_002C5020(char *s, int x, int y, int a, int b, int c, float size);
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(s, x, y, a, b, c, f)
#else
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(f, s, x, y, a, b, c)
#endif
#ifndef SW2E_PC
/* The original callers here pass the colour as a pointer. */
#define SW2E_OWN_PROTO_func_002C98E0
void func_002C98E0(int x, int y, int z, int w, int h, u8 *rgb, int a1, int a2, int layer);
#define RGB_ARG(g) (g)
#else
#define RGB_ARG(g) ((int)PS2_ADDR(g))
#endif
#ifndef SW2E_PC
/* The original callers here pass the kind unmasked. */
#define SW2E_OWN_PROTO_func_0027E8C0
void *func_0027E8C0(int, int);
#endif
#define MAKE_RECORD(id, kind) func_0027E8C0(id, kind)
#ifndef SW2E_PC
/* The original callers here pass the tables as pointers. */
#define SW2E_OWN_PROTO_func_003EA850
#define SW2E_OWN_PROTO_func_003EA880
void func_003EA850(int, int, int, int, u8 *, int);
void func_003EA880(int, int, int *, int, int, u8 *, int);
#define SW2E_OWN_PROTO_func_002F8E50   /* the original callers here use its result unmasked */
int func_002F8E50(int);
#define TBL_ARG(g) (g)
#else
#define TBL_ARG(g) ((int)PS2_ADDR(g))
#endif
#include "sw2e_mem.h"

#include "sw2e_protos.h"





/* Ghidra's pseudo-operations, as C. */

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define CONCAT43(a, b) ((u32)(a) << 24 | ((u32)(b) & 0xFFFFFF))

#define CONCAT11(a, b) ((u16)((u8)(a) << 8 | (u8)(b)))

#define U24(p) (*(u8 *)(p) | *(u8 *)((u8 *)(p) + 1) << 8 | *(u8 *)((u8 *)(p) + 2) << 16)





#define true 1

#define false 0



extern u8 g_003FC870[];

extern u8 g_003FCAF0[];

extern u8 g_004066F0[];

extern u8 g_0040DED0[];

extern u8 g_004106C0[0x400];

extern u8 g_004106E0[0x1A4];

extern u8 g_00410AD0[0x60];

extern u8 g_004110E0[];

extern u8 g_004112D0[];

extern u8 g_004118A0[0x30];

extern u8 g_00411B60[];

extern u8 g_00411FA0[];

extern u8 g_004120A0[0x20];

extern u8 g_004120C0[0xC];

extern u8 g_004126E0[0x54];

extern u8 g_00412738[];

extern u8 g_00412C60[];

extern u8 g_0041C330[0x10];

extern u8 g_0041CCE0[0x64];

extern u8 g_0041CDA0[0x40];

extern u8 g_00424DD0[];

extern u8 g_00424EC0[];

extern u8 g_004251F0[];

extern u8 g_00425E90[0x15];

extern u8 g_00425E92[];

extern u8 g_00425E93[];

extern u8 g_00425EA2[];

extern u8 g_00425EA3[];

extern u8 g_004260E0[0x74];

extern u8 g_0042610D[0x71];

extern u8 g_00428138[];

extern u8 g_004281BD[];

extern u8 g_004281BE[0x13C];

extern u8 g_004282AF[0x41];

extern u8 g_00428348[];

extern u8 g_00429AE4[0x30];

extern u8 g_0042A290[];

extern u8 g_0042DC10[0x400];

extern u8 g_0043C120[0x400];

extern u8 g_0043C124[];

extern u8 g_0043C140[];

extern u8 g_0043C144[];

extern u8 g_0043C158[];

extern u8 g_0043C15C[];

extern u8 g_0043C17C[];

extern u8 g_0043C180[];

extern u8 g_0043C184[];

extern u8 g_0043C1DC[];

extern u8 g_0043C1F8[];

extern u8 g_0043C1FC[];

extern u8 g_0043C210[];

extern u8 g_0043C214[];

extern u8 g_0043C234[];

extern u8 g_0043C238[];

extern u8 g_0043C23C[];

extern u8 g_0043C41C[];

extern u8 g_0043C47C[];

extern u8 g_0043C524[];

extern u8 g_0043C534[];

extern u8 g_0043C5A8[];

extern u8 g_0043C6DC[];

extern u8 g_0043C73C[];

extern u8 g_0043CC90[];

extern u8 g_0043CC94[];

extern u8 g_0043CC98[];

extern u8 g_0043CC9C[];

extern u8 g_0043FE2F[0x3D];

extern u8 g_00440620[];

extern u8 g_00440627[];

extern u8 g_0044062E[];

extern u8 g_00440820[];

extern u8 g_00440827[];

extern u8 g_0044082E[];

extern u8 g_00440960[0x168];

extern u8 g_00440B70[0x28];

extern u8 g_004416B0[0x12];

extern u8 g_004416D0[];

extern u8 g_00442030[0xC];

extern u8 g_004421A4[0x400];

extern u8 g_004421E0[];

extern u8 g_004421F0[0x230];

extern u8 g_00442E8C[];

extern u8 g_0045BC50[0x68];

extern u8 g_0045C478[];

extern u8 g_0045CC7C[0x4];

extern u8 g_0045D2A0[0x2C];

extern u8 g_0045D5EC[0x4];

extern u8 g_0045D89C[0x8];

extern u8 g_0050074C[0xA2];

extern u8 g_00560810[];

extern u8 g_0056CCA4[0x29];
extern u8 g_0045CEB0[4];                  /* (small data) a shop row shadow */
extern u8 g_0045CEB4[4];                  /* (small data) a shop row shadow */
extern char g_00441230[];                 /* the digits format */

extern u8 g_0056CCBC[];

extern u8 g_0056CCC8[];

extern u8 g_00574DE0[0x10];

extern u8 g_00574E20[0x159];

extern u8 g_00574F3A[];

extern u8 g_00574F78[];

extern u8 g_005ADD80[0x10];

extern u8 g_005B4D80[0x68];

extern u8 g_005B5084[];

extern u8 g_005B5088[];

extern u8 g_005B5094[];

extern u8 g_005B5098[];

extern u8 g_005BA694[];

extern u8 g_005BA6A0[];

extern u8 g_005BA7BC[];

extern u8 g_005BA7E8[0x10];

extern u8 g_005BA7EB[];

extern u8 g_005BA7F4[];

extern u8 g_005BA7F5[];

extern u8 g_005BBF0C[];

extern u8 g_005BD740[];

extern u8 g_005BD745[];

extern u8 g_00669D81[];

extern u8 g_00669DB0[];

extern u8 g_00669DB8[0x20];

extern u8 g_00669DE8[0x4C];

extern u8 g_00669E04[];

extern u8 g_00669E24[];

extern u8 g_00669F60[0x30];

extern u8 g_00669F74[];

extern u8 g_00669F98[0x1C];

extern u8 g_0068F0F0[];

extern u8 g_0068F0F8[];

extern u8 g_00693970[0x10];

extern u8 g_006939E9[];

extern u8 g_006939F0[];

extern u8 g_006A1D58[];

extern u8 g_006A1DAC[];

extern u8 g_006A3AB2[];

extern u8 g_006A3AB4[];

extern u8 g_006A3AB6[];

extern u8 g_006A3AB8[];

extern u8 g_006A3AC8[];

extern u8 g_006A3ACC[];

extern u8 g_006A3AD4[];

extern u8 g_006A3AD9[];

extern u8 g_006A3AE8[];

extern u8 g_006A3AEC[];

extern u8 g_006A95B0[0x10];

extern u8 g_006AA598[];

extern u8 g_006AA5DC[];

extern u8 g_00730DE0[];

extern u8 g_00730E10[];

extern u8 g_00730E14[];

extern u8 g_00732220[0x10];

extern u8 g_007325F8[];

extern u8 g_00732600[];

extern u8 g_0073260C[];

extern u8 g_0073260E[];

extern u8 g_0073260F[];

extern u8 g_0073DA20[0x10];

extern u8 g_0073DA28[];

extern u8 g_0073DB80[];

extern u8 g_0073DB84[];

extern u8 g_0073DB88[];

extern u8 g_0073DB8C[];

extern u8 g_0073DB90[];

extern u8 g_0073DB94[];

extern u8 g_0073DB98[];

extern u8 g_0073DC64[0x40];

extern u8 g_0073DCB8[];

extern u8 g_0073DE10[];

extern u8 g_0073DE14[];

extern u8 g_0073DE18[];

extern u8 g_0073DE1C[];

extern u8 g_0073DE20[];

extern u8 g_0073DE24[];

extern u8 g_0073DE28[];

extern u8 g_0073DEF4[0x40];

extern u8 g_00740530[0x10];

extern u8 g_0076EC60[0x20];

extern u8 g_0076F8C0[];

extern u8 g_007729D0[0x30];

extern u8 g_00772D4C[];

extern u8 g_00772D54[];

extern u8 g_007802A0[0x10];

extern u8 g_00780490[];

extern u8 g_007993C0[0x1C];

extern u8 g_007993C4[0xD];

extern u8 g_00799A44[];

extern u8 g_00799A68[];

extern u8 g_007B9620[0x10];

extern u8 g_007BC1E0[0x10];

extern u8 g_007BFDC0[0x14];

extern int g_0045CC80;   /* (small data) */

extern int g_0045CDAC;   /* (small data) */

extern int g_0045CEBF;   /* (small data) */

extern int g_0045CF50;   /* (small data) */

extern int g_0045CFCC;   /* (small data) */

extern int g_0045CFCD;   /* (small data) */

extern int g_0045CFCE;   /* (small data) */

extern int g_0045CFCF;   /* (small data) */

extern int g_0045CFD0;   /* (small data) */

extern int g_0045CFD1;   /* (small data) */

extern int g_0045CFD2;   /* (small data) */

extern int g_0045CFD3;   /* (small data) */

extern int g_0045D2A8;   /* (small data) */

extern int g_0045D2C0;   /* (small data) */

extern int g_0045D2DC;   /* (small data) */

extern int g_0045D2E0;   /* (small data) */

extern int g_0045D2F0;   /* (small data) */

extern int g_0045D378;   /* (small data) */

extern int g_0045D3E0;   /* (small data) */

extern int g_0045D50C;   /* (small data) */

extern int g_0045D540;   /* (small data) */

extern int g_0045D548;   /* (small data) */

extern int g_0045D54C;   /* (small data) */

extern int g_0045D564;   /* (small data) */

extern int g_0045D804;   /* (small data) */

#define g_700000C0 (*(int *)PS2_PTR(0x700000C0))   /* (scratchpad) */

#define g_700000C4 (*(int *)PS2_PTR(0x700000C4))   /* (scratchpad) */

#define g_700000C8 (*(int *)PS2_PTR(0x700000C8))   /* (scratchpad) */

#define g_700000CC (*(int *)PS2_PTR(0x700000CC))   /* (scratchpad) */

#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */

#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */

/* GS coordinates of a sprite corner (12.4 fixed point, y scaled by the field ratio) */
#define TAG_X(v) ((long long)((v) * 0x10 + 0x7000))
#define TAG_Y(v) ((long long)((v) / g_70000154 + 0x8000) << 0x10)

#define g_70000158 (*(int *)PS2_PTR(0x70000158))   /* (scratchpad) */

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */

#define g_70000174 (*(int *)PS2_PTR(0x70000174))   /* (scratchpad) */

#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */

#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */

#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))   /* (scratchpad) */

#define g_70000D6C (*(int *)PS2_PTR(0x70000D6C))   /* (scratchpad) */



int func_0011EAE8();

int func_0011EB80();

int func_001204B0();

float func_00136D70(float a);



















































int func_002F7D90();



int func_001206B0(int param_1, int p1);

int func_001207E0(int param_1, int [16]);

void func_00120928(unsigned long long *param_1, int [16]);

int func_00120A40(int [16]);

int func_00120B78(int param_1, int [16], int param_3);

int func_00120D38(char *param_1, char *param_2, u32 *param_3);






















int func_00258AC0(u8 *param_1);

int func_00259740(u8 *param_1);



void func_00298A00(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9, int param_10, int param_11, int param_12, int param_13, int param_14, int param_15);


























void func_003D5F60(int param_1, int param_2, int param_3, int param_4, int param_5);






/* MISSING ['0x45cc7c', '0x45d2a0', '0x45d2a4', '0x45d2a8', '0x45d2c8'] */



/* MISSING ['0x574e20', '0x574e24', '0x574e28', '0x574e2c', '0x574e70', '0x574e74', '0x574e78', '0x574e7c', '0x574e80', '0x574e84', '0x574e88', '0x574e8c', '0x574e90', '0x574e94', '0x574e98', '0x574e9c'] */



/* 0x0017DBC0, 0x3C bytes, matching. */
static int func_0017DBC0(int param_1)
{
    u8 * pbVar2;
    u32 uVar1;

    uVar1 = 0;
    pbVar2 = g_00424DD0;
    do {
        if (param_1 == *pbVar2) {
            return uVar1;
        }
        uVar1 = uVar1 + 1;
        pbVar2 = pbVar2 + 1;
    } while (uVar1 < 0x69);
    return 0xFFFFFFFF;
}

/* 0x0017DC00, 0x2C bytes, matching. */
int func_0017DC00(int p0)
{
    int iVar1;

    iVar1 = func_0017DBC0(p0);
    if (0x34 < iVar1) {
        iVar1 = iVar1 + -5;
    }
    return iVar1;
}

/* 0x0017DC50, 0x8C bytes, matching. */
int func_0017DC50(int param_1, int param_2)
{
    int i;
    int v;

  i = func_0017DBC0(param_1);
  if ((i < 0) || (0x69 < (u32)i)) {
    return param_1;   /* a0 is left unchanged by 0x17DBC0 */
  }
  v = (u8)(g_00424DD0 + 0x0)[(i + 0x69 + param_2) % 0x69];
  if ((v >= 0x1f) && (v < 0x24)) {
    if (param_2 < 0) {
      v = 0x1e;
    }
    if (0 < param_2) {
      v = 0x25;
    }
  }
  return v;
}



/* 0x00181020, 0x180 bytes, matching. Whether troop object `o` (flag 0x20000 of +0x80) has a member outside
 * its leader's map cell (position / 1000; officer records 0x693970 + 0x100C0, list by +4): 1;
 * when all are in the same cell, 0x001B9A40 and 0. 0 without the flag. */
int func_00181020(u8 *o)
{
    float pos[2];
    u8 other[4], cell[4];
    u8 *m;
    int same;

    if (*(u32 *)(o + 0x80) & 0x20000) {
        same = 1;
        cell[0] = (int)*(float *)(o + 0x38) / 1000;
        cell[1] = (int)*(float *)(o + 0x3C) / 1000;
        m = g_00693970 + *(int *)(o + 0x14) * 0xC0 + 0x100C0;
        if (m != 0) {
            u32 home = *(u16 *)cell;

            do {
                func_00191200(pos, PS2_LOADP(u8 *, m + 0x14) + 0x40);
                other[0] = (int)pos[0] / 1000;
                other[1] = (int)pos[1] / 1000;
                if (*(u16 *)other != home) {
                    same = 0;
                    break;
                }
                m = PS2_LOADP(u8 *, m + 4);
            } while (m != 0);
        }
        if (same) {
            func_001B9A40(o);
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}



/* MISSING ['0x73dc64', '0x73dc70', '0x73dc74', '0x73dc80', '0x73dc84', '0x73def4', '0x73df00', '0x73df04', '0x73df10', '0x73df14'] */





/* Whether a soldier has an order target (+0xC). */
static inline u8 soldier_has_target(u8 *p)
{
    return *(int *)(p + 0xC) != 0;
}

static inline void soldier_clear_orders(u8 *p)
{
    *(u32 *)(p + 0xBC) &= 0xFFF8003F;
    p[0x7D] = 0;
}

/* 0x00203C70, 0x1C8 bytes, matching. Order step of soldier `p` whose leader (+0x10) is fighting. */
void func_00203C70(u8 *p)
{
    u8 *lead = (u8 *)PS2_PTR(*(int *)(p + 0x10));
    u8 cell[4];

    if (*(u32 *)(lead + 0x84) & 0x200) {
        func_002F04D0(p);
        return;
    }
    if (lead[0x7A] != 2) {
        if (*(int *)(p + 8) != 0)
            *(u32 *)(p + 0xBC) &= ~2;
        *(int *)(p + 8) = 0;
        if (func_00206290(p) != 0) {
            if ((*(u32 *)(lead + 0x80) & 0x4000000) || (*(u32 *)(p + 0xB8) & 0x180)) {
                if (lead[0x79] == 0 && !(*(u32 *)(lead + 0x80) & 0x800) && lead[0x7A] != 3) {
                    cell[0] = (int)*(float *)(p + 0x30) / 5000;
                    cell[1] = (int)*(float *)(p + 0x34) / 5000;
                    if (*(u16 *)cell != *(u16 *)(lead + 0x40) && func_001F17B0(cell, 0) == 0) {
                        soldier_clear_orders(p);
                        return;
                    }
                }
            }
            if (!soldier_has_target(p) || func_00237D00(p) != 0)
                func_00207930(p);
        } else {
            soldier_clear_orders(p);
        }
    } else {
        func_00203BA0(p);
    }
}



/* MISSING ['0x669f8c', '0x6aa5dc'] */



/* 0x0022D600, 0x78 bytes. */

int func_0022D600(u8 *param_1, int param_2)

{


    int iVar1;

    u32 * puVar2;



  

  iVar1 = *(int *)(param_1 + 8);

  puVar2 = (u32 *)PS2_PTR((iVar1 * 0x14 + 0x74a140));

  if (param_2 == 0) {

    *puVar2 = *puVar2 & 0xfffff3ff;

  }

  else {

    func_0022D5D0(iVar1);

    func_0022D590(*(u32 *)(param_1 + 8));   /* a2 = param_1, kept across 0x22D5D0 */

    *puVar2 = *puVar2 | 0x800;

  }

  return param_2 == 0;

}



/* MISSING ['0x669de8', '0x669e30'] */



/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b10', '0x410b14', '0x410b18', '0x410b1c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x410b20', '0x410b24', '0x410b28', '0x410b2c', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */



/* MISSING ['0x440960', '0x440964', '0x440968', '0x44096c', '0x440970', '0x440974', '0x440978', '0x44097c', '0x440980', '0x440984', '0x440988', '0x44098c', '0x440990', '0x440994', '0x440998', '0x44099c', '0x4409a0', '0x4409a4', '0x4409a8', '0x4409ac', '0x4409b0', '0x4409b4', '0x4409b8', '0x4409bc', '0x4409c0', '0x4409c4', '0x4409c8', '0x4409cc', '0x4409d0', '0x4409d4', '0x4409d8', '0x4409dc', '0x4409e0', '0x4409e4', '0x4409e8', '0x4409ec', '0x4409f0', '0x4409f4', '0x4409f8', '0x4409fc', '0x440a00', '0x440a04', '0x440a08', '0x440a0c', '0x440a10', '0x440a14', '0x440a18', '0x440a1c', '0x440a20', '0x440a24', '0x440a28', '0x440a2c', '0x440a30', '0x440a34', '0x440a38', '0x440a3c', '0x440a40', '0x440a44', '0x440a48', '0x440a4c', '0x440a50', '0x440a54', '0x440a58', '0x440a5c', '0x440a60', '0x440a64', '0x440a68', '0x440a6c', '0x440a70', '0x440a74', '0x440a78', '0x440a7c', '0x440a80', '0x440a84', '0x440a88', '0x440a8c', '0x440a90', '0x440a94', '0x440a98', '0x440a9c', '0x440aa0', '0x440aa4', '0x440aa8', '0x440aac', '0x440ab0', '0x440ab4', '0x440ab8', '0x440abc', '0x440ac0', '0x440ac4'] */



/* MISSING ['0x4118a0', '0x4118a4', '0x4118a8', '0x4118ac', '0x4118b0', '0x4118b4', '0x4118b8', '0x4118bc', '0x4118c0', '0x4118c4', '0x4118c8', '0x4118cc', '0x440b90', '0x440b94'] */



#define BAR_RGBA(a) ((u64)rgb[0] | (u64)rgb[1] << 8 | (u64)rgb[2] << 0x10 | (u64)(a) << 0x18 | 0x3F80000000000000ULL)
#define BAR_XYZ(x, y) ((long long)(0xFFFE - z) << 0x20 | (TAG_X(x) | TAG_Y((y) * 0x10 - 0xE00)))
#define BAR_SCREEN(v) ((v) * 0x280 / 0x1E0 * 0x1C0 / 0x200)

/* One slice of the bar: corners (x, y)-(x1, y1), texture columns u0 to u1, rows v0 to v1. */
static inline void bar_quad(u8 *p, int x, int y, int x1, int y1, int z, u8 *rgb, int a0, int a1,
                            int u0, int u1, int v0, int v1)
{
    *(u64 *)(p + 0x0) = BAR_RGBA(a0);
    *(u64 *)(p + 0x18) = BAR_RGBA(a0);
    *(u64 *)(p + 0x30) = BAR_RGBA(a1);
    *(u64 *)(p + 0x48) = BAR_RGBA(a1);
    *(u64 *)(p + 0x8) = v0 | u0;
    *(u64 *)(p + 0x20) = v0 | u1;
    *(u64 *)(p + 0x38) = v1 | u0;
    *(u64 *)(p + 0x50) = v1 | u1;
    *(u64 *)(p + 0x10) = BAR_XYZ(x, y);
    *(u64 *)(p + 0x28) = BAR_XYZ(x1, y);
    *(u64 *)(p + 0x40) = BAR_XYZ(x, y1);
    *(u64 *)(p + 0x58) = BAR_XYZ(x1, y1);
}

/* 0x002AA1E0, 0x5CC bytes, matching. Fills packet `p` with a horizontal bar at (x, y), depth z, w x h: a
 * left end, a middle and a right end (16 pixels each end), colour `rgb`, alpha a0 at the top and
 * a1 at the bottom. */
void func_002AA1E0(u8 *p, int x, int y, int z, int w, int h, int *colour, int a0, int a1)
{
    u8 *rgb = (u8 *)colour;
    int mid;

    y = BAR_SCREEN(y);
    h = BAR_SCREEN(h);
    mid = w - 0x20;
    bar_quad(p + 0x20, x, y, x + 0x10, y + h, z, rgb, a0, a1, 8, 0x108, 0x80000, 0x2F80000);
    bar_quad(p + 0xA0, x + 0x10, y, x + 0x10 + mid, y + h, z, rgb, a0, a1, 0x108, 0x188, 0x80000, 0x2F80000);
    bar_quad(p + 0x120, x + 0x10 + mid, y, x + 0x20 + mid, y + h, z, rgb, a0, a1, 0x188, 0x288, 0x80000, 0x2F80000);
}



/* 0x002AB4E0, 0x334 bytes, matching. Draws shop row `it` (+0 price, +4 item, +8 new mark, +9 owned) in the
 * box (x, y, w, h) of texture bank `tex`: the selected frame when `sel` == 1, else the plain one
 * with the shadow 0x0045CEB4 when the price is beyond the gold 0x0029FB70 or not owned, and
 * 0x0045CEB0 for item kinds 5 and up; then the icon, name, price and the new mark. */
void func_002AB4E0(int tex, int x, int y, int w, int h, int *it, int sel, int layer)
{
    char buf[16];
    int n;
    int col;

    for (n = it[0] / 10; n > 0; n /= 10)
        ;
    if (sel == 1) {
        func_002C8500(x, y, 0, w, h, 0x80, layer);
    } else {
        func_002C80A0(x, y, 0, w, h, 0x80, layer);
        if (it[0] > func_0029FB70() || ((u8 *)it)[9] == 0)
            func_002C98E0(x, y, 0, w, h, RGB_ARG(g_0045CEB4), 0x4A, 0x4A, layer);
        if (!(func_002A85C0(it[1]) < 5)) {
            func_002C98E0(x, y, 0, w, h, RGB_ARG(g_0045CEB0), 0, 0x32, layer);
            *(u32 *)(g_0056CCA4 + 0x14) = 3;
            *(u32 *)(g_0056CCA4 + 0x10) = 0x16;
        }
    }
    if (func_002A85C0(it[1]) >= 5)
        col = 0x17;
    else
        col = 6;
    func_002AB450(x + 10, y + (h - 0x10) / 2, it[1], layer);
    *(u32 *)(g_0056CCA4 + 0x0) = col;
    *(u32 *)(g_0056CCA4 + 0x4) = col;
    *(u32 *)(g_0056CCA4 + 0x8) = col;
    *(u32 *)(g_0056CCA4 + 0xC) = col;
    *(float *)(g_0056CCA4 + 0x1C) = 16.0f;
    *(float *)(g_0056CCA4 + 0x20) = 16.0f;
    func_00146B40((const unsigned char *)func_002A85D0(it[1]), x + 0x1A, y + 3, 0x7A, 0x10, layer, 0);
    *(float *)(g_0056CCA4 + 0x1C) = 16.0f;
    *(float *)(g_0056CCA4 + 0x20) = 16.0f;
    *(u32 *)(g_0056CCA4 + 0x0) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    func_001204B0(buf, g_00441230, it[0]);
    CALL_002C5020(16.0f, buf, x + 0xDA, y + 3, layer, 0, col);
    func_002A85F0(0x18, x + 0xDA, y + 3, 0, layer, 0x80);
    if (((u8 *)it)[8] == 1)
        func_001ABE40((unsigned char *)PS2_PTR(tex), 0x11, x + 0xE1, y - 5, 0, 0x20, 0x20, 0x80, layer, 0);
    if (!(func_002A85C0(it[1]) < 5))
        *(u32 *)(g_0056CCA4 + 0x14) = 1;
}



/* MISSING ['0x4120a0', '0x4120a4', '0x4120a8', '0x4120ac', '0x4120b0', '0x4120b4', '0x4120b8', '0x4120bc'] */



/* MISSING ['0x4120c0', '0x4120c4', '0x4120c8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc', '0x7993d4', '0x7993d8'] */



/* MISSING ['0x7993c4', '0x7993c8', '0x7993cc'] */



/* 0x002C2340, 0x16C bytes, matching. Object `o` (when +0x69 & 7 is clear) joins or leaves the record of its
 * kind (0x001FF100 of +0x54): actions 0 / 2 add it (making the record with 0x0027E8C0 and the
 * value of 0x0027F120 when missing; count +0xB), 1 / 3 take it away, by its flag +0x67 and the
 * state word 0x0045CF38 of that flag. 0 when nothing could be done. */
extern int g_0045CF38[2];                   /* (small data) */
static inline int c2340_adds(u32 k)
{
    int v;

    switch (k) {
    case 0:
    case 2:
        v = 1;
        break;
    case 1:
    case 3:
        v = 0;
        break;
    default:
        v = 0;
        break;
    }
    return v;
}

int func_002C2340(u8 *o, int kind)
{
    u32 id;
    u8 *e;
    int busy;

    if (!(o[0x69] & 7) != 0) {
        id = (u8)func_001FF100(*(u16 *)(o + 0x54), 10);
        e = (u8 *)func_0027E5F0(id);
        busy = g_0045CF38[o[0x67]] != 0;
        if (c2340_adds((u8)kind)) {
            if (!busy) {
                if (e == 0) {
                    e = (u8 *)MAKE_RECORD(id, kind);
                    if (e != 0) {
                        e[10] = *func_0027F120(id);
                        e[11] = 0;
                    }
                }
                if (e == 0)
                    return 0;
                e[11]++;
                o[0x67] = 1;
                return 1;
            }
        } else if (busy) {
            if (e == 0)
                return 0;
            e[11]--;
            o[0x67] = 0;
            return 1;
        }
        return 1;
    }
    return 0;
}



/* One slice of the plain bar: a two-corner sprite. */
static inline void bar_sprite(u8 *p, int x, int y, int x1, int y1, int z, u8 *rgb, int a, int uv0, int uv1)
{
    *(u64 *)(p + 0x0) = BAR_RGBA(a);
    *(u64 *)(p + 0x8) = uv0;
    *(u64 *)(p + 0x18) = uv1;
    *(u64 *)(p + 0x10) = BAR_XYZ(x, y);
    *(u64 *)(p + 0x20) = BAR_XYZ(x1, y1);
}

/* 0x002C8720, 0x394 bytes, matching. Fills packet `p` with a bar like 0x002C92A0, one alpha, as sprites. */
void func_002C8720(u8 *p, int x, int y, int z, int w, int h, int *colour, int a)
{
    u8 *rgb = (u8 *)colour;
    int mid;
    u64 tex;

    tex = func_00106C90(*(u64 *)g_0068F0F8, 0x3F5C);
    y = BAR_SCREEN(y);
    h = BAR_SCREEN(h);
    if (w < 0x20)
        w = 0x20;
    if (h < 0x18)
        h = 0x18;
    mid = w - 0x20;
    *(u64 *)(p + 0x18) = tex;
    bar_sprite(p + 0x20, x, y, x + 0x10, h + y, z, rgb, a, 0x4880808, 0x5D80908);
    *(u64 *)(p + 0x68) = tex;
    bar_sprite(p + 0x70, x + 0x10, y, mid + (x + 0x10), h + y, z, rgb, a, 0x4880908, 0x5D80988);
    *(u64 *)(p + 0xB8) = tex;
    bar_sprite(p + 0xC0, mid + (x + 0x10), y, x + 0x20 + mid, h + y, z, rgb, a, 0x4880988, 0x5D80A88);
}



/* 0x002C92A0, 0x634 bytes, matching. Fills packet `p` like 0x002AA1E0 (another texture, at least 32 x 24). */
void func_002C92A0(u8 *p, int x, int y, int z, int w, int h, int *colour, int a0, int a1)
{
    u8 *rgb = (u8 *)colour;
    int mid;
    u64 tex;

    tex = func_00106C90(*(u64 *)g_0068F0F8, 0x3F5C);
    y = BAR_SCREEN(y);
    h = BAR_SCREEN(h);
    if (w < 0x20)
        w = 0x20;
    if (h < 0x18)
        h = 0x18;
    mid = w - 0x20;
    *(u64 *)(p + 0x18) = tex;
    bar_quad(p + 0x20, x, y, x + 0x10, h + y, z, rgb, a0, a1, 0x808, 0x908, 0x4880000, 0x5F80000);
    *(u64 *)(p + 0x98) = tex;
    bar_quad(p + 0xA0, x + 0x10, y, mid + (x + 0x10), h + y, z, rgb, a0, a1, 0x908, 0x988, 0x4880000, 0x5F80000);
    *(u64 *)(p + 0x118) = tex;
    bar_quad(p + 0x120, mid + (x + 0x10), y, x + 0x20 + mid, h + y, z, rgb, a0, a1, 0x988, 0xA88, 0x4880000, 0x5F80000);
}



/* MISSING ['0x4126e0', '0x4126e4', '0x4126e8', '0x4126ec', '0x4126f0', '0x4126f4', '0x4126f8', '0x4126fc', '0x412700', '0x412704', '0x412708', '0x41270c', '0x412710', '0x412714', '0x412718', '0x41271c', '0x412720', '0x412724', '0x412728', '0x41272c', '0x412730'] */




#define TAG_LINE(v) ((v) * 0x280 / 0x1E0 * 0x1C0 / 0x200 * 0x10 - 0xE00)
#define TAG_RGB(k) ((u64)g_004421E0[(k) * 4] | (u64)g_004421E0[(k) * 4 + 1] << 8 | \
                    (u64)g_004421E0[(k) * 4 + 2] << 0x10)

/* 0x002D0F10, 0x6A4 bytes, matching. A name plate at (x, y), depth z: two textured strips, then a coloured
 * band whose colour and ends depend on `kind`. */
void func_002D0F10(int x, int y, int z, int unused, int layer, int kind)
{
    u8 *spr[2];
    int i, y0, y1;
    u8 k;
    long long zz;
    u8 *band;
    u64 c0, c1;

    switch (kind) {
    case 0:
        k = 1;
        break;
    case 1:
        k = 0;
        break;
    case 2:
        k = 2;
        break;
    }
    for (i = 0; i < 2; i++) {
        spr[i] = func_00105860(func_00106C90(*(u64 *)g_0068F0F8, 0x3F61), 0);
        *(u64 *)(spr[i] + 0x18) = func_00106C90(*(u64 *)g_0068F0F8, 0x3F61);
    }
    *(u64 *)(spr[0] + 0x20) = 0x3F80000080808080ULL;
    *(u64 *)(spr[0] + 0x28) = 0x1D480008;
    *(u64 *)(spr[0] + 0x38) = 0x1D7805F8;
    y0 = TAG_LINE(y);
    zz = (long long)(0xFFFE - z) << 0x20;
    *(u64 *)(spr[0] + 0x30) = zz | (TAG_X(x) | TAG_Y(y0));
    y1 = TAG_LINE(y + 0x1C);
    *(u64 *)(spr[0] + 0x40) = zz | (TAG_X(x + 0x60) | TAG_Y(y1));
    band = spr[1];
    *(u64 *)(band + 0x20) = 0x3F80000080808080ULL;
    *(u64 *)(band + 0x28) = 0x1D480608;
    *(u64 *)(band + 0x38) = 0x1D780678;
    *(u64 *)(band + 0x30) = zz | (TAG_X(x + 0x60) | TAG_Y(y0));
    *(u64 *)(band + 0x40) = zz | (TAG_X(x + 0x120) | TAG_Y(y1));
    for (i = 0; i < 2; i++)
        func_00105900(spr[i], layer);
    band = func_00105620();
    func_001055E0(band);
    c0 = TAG_RGB(k) | 0x3F80000000000000ULL;
    c1 = TAG_RGB(k) | 0x3F80000033000000ULL;
    *(u64 *)(band + 0x18) = c0;
    *(u64 *)(band + 0x28) = c1;
    *(u64 *)(band + 0x38) = c0;
    *(u64 *)(band + 0x48) = c1;
    switch (k) {
    case 0:
        *(u64 *)(band + 0x20) = TAG_X(x + 0x66) | TAG_Y(y0) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x30) = TAG_X(x + 0x126) | TAG_Y(y0) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x40) = TAG_X(x + 0x66) | TAG_Y(y1) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x50) = TAG_X(x + 0x126) | TAG_Y(y1) | 0xFFFE00000000ULL;
        func_001056C0(band, layer);
        break;
    case 1:
        *(u64 *)(band + 0x20) = TAG_X(x + 0x60) | TAG_Y(y0) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x30) = TAG_X(x + 0x128) | TAG_Y(y0) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x40) = TAG_X(x + 0x60) | TAG_Y(y1) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x50) = TAG_X(x + 0x128) | TAG_Y(y1) | 0xFFFE00000000ULL;
        func_001056C0(band, layer);
        break;
    case 2:
        *(u64 *)(band + 0x20) = TAG_X(x + 0x76) | TAG_Y(y0) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x30) = TAG_X(x + 0x146) | TAG_Y(y0) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x40) = TAG_X(x + 0x76) | TAG_Y(y1) | 0xFFFE00000000ULL;
        *(u64 *)(band + 0x50) = TAG_X(x + 0x146) | TAG_Y(y1) | 0xFFFE00000000ULL;
        func_001056C0(band, layer);
        break;
    }
}



/* MISSING ['0x428206', '0x428256', '0x4282f6', '0x4422d8', '0x4422dc', '0x4423a4', '0x4423cc', '0x44241c'] */



/* MISSING ['0x45d5ec'] */



/* 0x002E73B0, 0x130 bytes, matching. Resets the 100 drops of both views (0x0045D630, 0x30 bytes each):
 * their phase (+0x28) runs 0-9, their state (+0x2C) is -2. */
extern ps2ptr g_0045D630[2];               /* (small data) per view: drops (PS2 addresses) */
#pragma push
#pragma opt_unroll_loops on
void func_002E73B0(void)
{
    int i;
    int k;
    u8 *e;

    for (i = 0; i < 2; i++) {
        if (g_0045D630[i] != 0) {
            e = (u8 *)PS2_PTR(g_0045D630[i]);
            for (k = 0; k < 100; k++) {
                *(int *)(e + 0x28) = k % 10;
                *(int *)(e + 0x2C) = -2;
                e += 0x30;
            }
        }
    }
}
#pragma pop



/* 0x002E7AA0, 0xF8 bytes. */

void func_002E7AA0(int param_1)

{

    int iVar1;

    int iVar2;

    int iVar3;

    int iVar7;

    u32 uVar4;

    u32 uVar5;

    u32 uVar6;



  

  iVar7 = 0;

  iVar2 = *(int *)PS2_PTR(((int)0x464BF0 + param_1 * 4 + -0x75c0));

  iVar1 = *(int *)PS2_PTR(((int)0x464BF0 + param_1 * 4 + -0x75b0));

  do {

    uVar6 = g_700000CC;

    uVar5 = g_700000C8;

    uVar4 = g_700000C4;

    if ((*(int *)((u8 *)PS2_PTR(iVar2) + 0x2c) < 0) || (*(int *)((u8 *)PS2_PTR(iVar2) + 0x2c) < *(int *)((u8 *)PS2_PTR(iVar2) + 0x28))) {

      iVar3 = iVar1 + g_70000150 * 0x660 + iVar7 * 0x10;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x20) = g_700000C0;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x24) = uVar4;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x28) = uVar5;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x2c) = uVar6;

      *(u32 *)((u8 *)PS2_PTR(iVar1) + g_70000150 * 0x660 + iVar7 * 0x10 + 0x24) = 0x49742400;

    }

    else {

      iVar3 = iVar1 + g_70000150 * 0x660 + iVar7 * 0x10;

      uVar4 = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x14);

      uVar5 = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x18);

      uVar6 = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x1c);

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x20) = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x10);

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x24) = uVar4;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x28) = uVar5;

      *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x2c) = uVar6;

    }

    iVar7 = iVar7 + 1;

    iVar2 = iVar2 + 0x30;

  } while (iVar7 < 100);

  return;

}



/* 0x0034E760, 0x1B0 bytes, matching. A group's next action: when its countdown (+9) runs out (or 3 times in

 * 100), for each of its two choices (func_0036F290 / func_0036DD30, choice kinds 21-30) the test

 * of that kind (a local copy of the table at 0x00415520) on the target from

 * func_0034DE70; the first one that passes is applied (func_0034E130) and the countdown restarts.

 * (Rewritten by hand: the generated draft called through garbage, Ghidra lost the table copy.) */

typedef int (*ChoiceTest)(u8 *t);
void func_0034E760(u8 *param_1)
{
    ChoiceTest tests[10] = {
        func_0034E1B0, func_0034E370, (ChoiceTest)func_0034E430, (ChoiceTest)func_0034E450,
        (ChoiceTest)func_0034E470, func_0034E490, func_0034E5A0, func_0034E5F0, func_0034E6C0,
        func_0034E720,
    };
    u8 *target;
    u32 k;
    u32 kind;
    int side;

    side = func_0034B160(PS2_ADDR(param_1));
    if (func_0036D300() == 0 && side == 0)
        return;
    if (param_1[9] != 0)
        param_1[9] = param_1[9] - 1;
    if (param_1[9] != 0) {
        g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
        if (((g_7000015C >> 0x10) & 0xFFFF) % 100 >= 3)
            return;
    }
    target = func_0034DE70(param_1);
    if (target == 0)
        return;
    for (k = 0; k < 2; k++) {
        if (func_0036F290(side, k) != 0) {
            kind = func_0036DD30(side, k);
            if (tests[kind - 21](target) != 0) {
                func_0034E130(kind, target);
                param_1[9] = func_0034B760();
            }
        }
    }
}



typedef struct { u8 b[0x68]; } Group68;
typedef struct { u8 pad[0x1E8]; int plan[8]; } JointPlan;
extern Group68 g_006A1D58_grp[];           /* the group records (0x68 bytes) */
extern JointPlan g_007B9620_s[];           /* +0x1E8: per side B slot, 1 stay / 2 go */
extern int g_007B9808_plan[];              /* (the same words) */

/* 0x0036C530, 0x470 bytes, matching. The computer's choice of which of its eight slots (8-15) take
 * part: the slots of the leader's clan all go when it decides to (`join`), then every slot of
 * 0x0033B320; in the turn of 0x0036B260 the others by chance (10 % / 20 %), and the slot(s) with the
 * lowest +0x1A when nobody goes. */
void func_0036C530(void)
{
    u8 all[16];                 /* lists (0x003653F0) */
    u8 low[16];
    int buf1[8];
    int buf2[8];
    u8 **g;
    int n;
    int join;                   /* also the last loop's counter */
    int i;
    int cnt;                    /* also the value compared in the last loop */
    int k;
    int me;                     /* also a loop counter */
    int late;

#ifdef SW2E_PC
    join = 0;                   /* the original leaves it unset on some paths */
#endif
    func_003653F0(all, buf1, 8);
    func_003653F0(low, buf2, 8);
    me = func_002F4080(func_003620E0(1, 0));
    for (i = 0; i < 8; i++) {
        g = func_0033EF80(i + 8);
        if ((((u32 *)g)[25] & 1) == 0 || func_0033B090(g) != 0)
            continue;
        k = func_002F4080(func_003620E0(1, i));
        if (k == me)
            func_00364E40(all, i);
    }
    n = func_00365050(all);
    if (func_0036B260() != 0 && func_0035D5B0(func_00362570()) == 0) {
        join = 0;
        late = func_003279B0();
        if (func_002FB3B0(me) == 1) {
            join = 1;
        } else if (func_0036C4B0(1) != 8 && late == 0) {
            join = 1;
        } else if (late == 1) {
            if (func_0030C440(func_0030D150(), me) == 0)
                join = 1;
        }
        if (join) {
            for (me = 0; me < n; me++) {
                int slot = func_00365030(all, me);

                g_007B9620_s[0].plan[slot] = 2;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        g = func_0033EF80(i + 8);
        if ((((u32 *)g)[25] & 1) != 0 && func_0033B090(g) == 0 && func_0033B320(g) != 0) {
            g_007B9620_s[0].plan[i] = 2;
            func_003651F0(all, i);
            n = func_00365050(all);
        }
    }
    if (func_0036B260() != 0) {
        cnt = 0;
        for (i = 0; i < n; i++) {
            u8 *o;

            k = func_00365030(all, i);
            o = func_00338410((int)((Group68 *)func_0033EF80(k + 8) - g_006A1D58_grp));
            if (o[0x25] != 0x47) {
                cnt++;
                g_007B9620_s[0].plan[k] = 2;
            } else if (func_0036B200() != 0) {
                u32 odds;

                if (k == func_0036C4B0(1))
                    odds = 1;
                else
                    odds = 2;
                g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
                if (((g_7000015C >> 0x10) & 0xFFFF) % 10 < odds) {
                    g_007B9620_s[0].plan[k] = 2;
                    cnt++;
                }
            } else if (join) {
                g_007B9620_s[0].plan[k] = 1;
            }
        }
        if (cnt == 0) {
            int best;

            func_00365230(low);
            best = 0x7FFFFFFF;
            for (join = 0; join < n; join++) {
                k = func_00365030(all, join);
                cnt = *(u16 *)(func_00338410((int)((Group68 *)func_0033EF80(k + 8) - g_006A1D58_grp)) + 0x1A);
                if (cnt < best) {
                    func_00365230(low);
                    func_00364E40(low, k);
                    best = cnt;
                } else if (cnt == best) {
                    func_00364E40(low, k);
                }
            }
            g_007B9808_plan[func_00365060(low)] = 2;
        }
    }
}



typedef struct {                        /* officer choice screen (0x0038DC40) */
    int f0[5];
    int page;                           /* +0x14 */
    int f18[10];
    int cursor;                         /* +0x40, -1 on an empty page */
    int f44[10];
    int count[11];                      /* +0x6C, officers per page */
    int list[15][0x19F];                /* +0x98 */
    int f61DC[5];
    int port;                           /* +0x61F0 */
} OfficerPick;

typedef struct {
    int f0[12];
    int slot[2];                        /* +0x30, the slot being filled, per side */
} OfficerSlots;

#define PICK_PAD_READY(o) ((g_0050074C[(o) + 0x18] & 1) != 0 ? (g_0050074C[(o) + 0x19] & 1) == 1 : 0)
#define PICK_PAD(o, k) (PICK_PAD_READY(o) ? *(u16 *)(g_0050074C + (o) + (k)) : 0)
#define PICK_SOUND(n) func_0023AD10(n, 0, 0x2CDC, 0x2CDC, 0x1000)

/* 0x0038E020, 0x6EC bytes, matching. Officer choice screen, one step: moves the cursor (up / down) and the
 * page (left / right), cancel closes it, cross puts the officer in the side's slot. */
void func_0038E020(void)
{
    int o;
    u8 *state = func_00390940();
    OfficerPick *w = (OfficerPick *)PS2_PTR(func_0038DC40());
    OfficerSlots *sel = (OfficerSlots *)PS2_PTR(func_0038DC60());
    int side, v, own, pressed, held, k, n, at;
    int *slot;
    u16 face;
    if (*(int *)(state + 0x8E64) == 6)
        side = 0;
    else if (*(int *)(state + 0x8E64) == 7)
        side = 1;
    else
        side = 0;
    own = func_00363620(side);
    if (func_003DC2D0(0x15) != 0 || func_003DC2D0(0x16) != 0) {
        return;
    }
    if (w->port == 0) {
        pressed = (u16)PICK_PAD(0, 0);
        held = (u16)PICK_PAD(0, 2);
    } else if (w->port == 1) {
        pressed = (u16)PICK_PAD(0x88, 0);
        held = (u16)PICK_PAD(0x88, 2);
    }
    o = pressed & 0x40;
    if (o && w->cursor >= 0) {
        if (w->port == 1)
            func_003622F0(1, 1);
        o = func_002F27D0(w->list[w->page][w->cursor]);
        slot = &((int *)((u8 *)sel + 0x30))[side];
        func_00362110(side, *slot, o);
        k = func_0038D180(func_0038D140(), own);
        own = own != 0;
        n = func_0038D070(func_003623B0(), own, *slot);
        n *= k;
        n /= 10;
        at = *slot;
        if (n > 10000)
            n = 10000;
        func_00362220(side, at, n);
        func_003621B0(side, *slot, 10000);
        if (side == 0) {
            for (own = 0; own < 8; own++) {
                if (o == func_00362160(1, own)) {
                    if (w->port == 0)
                        v = func_0038DC80(own);
                    else if (w->port == 1)
                        v = func_0038DC80(own);
                    func_00362110(1, own, v);
                    if (own == 0) {
                        if (v == 0x252) {
                            face = 0x2F9;
                        } else {
                            face = *(u16 *)(PS2_GETP(u8 *, 0x5BA6A0) + v * 0x2C);
                            if (face == 0x18 || face == 0x2D2)
                                face = 0x17;
                        }
                        func_00362990(1, face);
                    }
                    break;
                }
            }
        }
        if (*slot == 0) {
            if (func_00362160(side, 0) == 0x252) {
                face = 0x2F9;
            } else {
                func_003620E0(side, 0);
                face = *(u16 *)(PS2_GETP(u8 *, 0x5BA6A0) + func_00362160(side, 0) * 0x2C);
                if (face == 0x18 || face == 0x2D2)
                    face = 0x17;
            }
            func_00362990(side, face);
        }
        func_0038E820();
        PICK_SOUND(1);
    } else if (pressed & 0x10) {
        func_0038E820();
        PICK_SOUND(2);
    } else if (held & 0x2000) {
        if (w->page < 10) {
            PICK_SOUND(0);
            w->page++;
            if (w->count[w->page] > 0)
                w->cursor = 0;
            else
                w->cursor = -1;
            func_003D94D0(1);
        }
    } else if (held & 0x8000) {
        if (w->page > 0) {
            PICK_SOUND(0);
            w->page--;
            if (w->count[w->page] > 0)
                w->cursor = 0;
            else
                w->cursor = -1;
            func_003D94D0(1);
        }
    } else if (held & 0x1000) {
        if (w->cursor > 0) {
            PICK_SOUND(0);
            w->cursor--;
            func_003D94D0(0);
        } else if (w->count[w->page] > 1 && (pressed & 0x1000)) {
            PICK_SOUND(0);
            w->cursor = w->count[w->page] - 1;
            func_003D94D0(0);
        }
    } else if (held & 0x4000) {
        n = w->count[w->page];
        if (w->cursor < n - 1) {
            PICK_SOUND(0);
            w->cursor++;
            func_003D94D0(0);
        } else if (n > 1 && (pressed & 0x4000)) {
            PICK_SOUND(0);
            w->cursor = 0;
            func_003D94D0(0);
        }
    }
}



extern u8 g_00669D60[];
extern char g_0045D0B8[8];   /* (small data) */

#define AT_LEAST(x, lo) ((x) > (lo) ? (x) : (lo))
#define LIMITED(x, lo, hi) (AT_LEAST(x, lo) > (hi) ? (hi) : AT_LEAST(x, lo))
#define LEVEL_OF(n) (LIMITED(n, -3, 0xF) < 1 ? 1 : LIMITED(n, -3, 0xF))

/* 0x003ABC80, 0x598 bytes, matching. Works out the starting level (1 to 6) of each player's side from the
 * group strengths, and stores it twice in the set-up record. */
#pragma push
#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_003ABC80(void)
{
    u8 *setup;
    int power, b, sum, kinds, spare, c, a, k, total, n, i, t, d;

    setup = func_0021A630();
    g_7000015C = *(int *)(setup + 0x1670) | 1;
    for (i = 0; i < 2; i++) {
        *(int *)(setup + i * 4 + 0x167C) = 0;
        *(int *)(setup + i * 4 + 0x16E4) = 0;
        if (*(int *)(g_00669D60 + i * 0x48 + 0xA0) != 0) {
            a = LIMITED((u8)func_0036B6F0(i), 0, 0xFF);
            b = LIMITED((u8)func_0036B510(i), 0, 0x12);
            c = LIMITED((u8)func_0036B580(1), 0, 0x12);
            d = LIMITED((u8)func_0036B720(1), 0, 0x7F8);
            power = b + a - c - d;
            power = LIMITED(power, 0, 2);
            k = g_0045D0B8[func_0036B330()];
            a = func_003625B0();
            kinds = func_003AACB0();
            t = func_0036B9D0();
            t = LIMITED(t, 0, 0x3FC);
            spare = t / 10;
            spare = LIMITED(spare, 0, 2);
            sum = 0;
            n = 0;
            do {
                sum += func_0035F6B0(i, n);
                n++;
            } while (n < 5);
            sum = LIMITED(sum, 0, 0x27D8);
            sum = sum / 5;
            sum = LIMITED(sum, 0, 2);
            total = sum + (spare + (kinds + (a + (power + k))));
            *(int *)(setup + i * 4 + 0x16E4) = *(int *)(setup + i * 4 + 0x167C) =
                LEVEL_OF(total) < 6 ? LEVEL_OF(total) : 6;
        }
    }
}
#pragma pop



/* MISSING ['0x41c330', '0x41c334', '0x41c338', '0x41c33c'] */



/* MISSING ['0x41cda0', '0x41cda4', '0x41cda8', '0x41cdac', '0x41cdb0', '0x41cdb4', '0x41cdb8', '0x41cdbc', '0x41cdc0', '0x41cdc4', '0x41cdc8', '0x41cdcc', '0x41cdd0', '0x41cdd4', '0x41cdd8', '0x41cddc'] */



/* 0x003EDF50, 0x21C bytes, matching. Sets up the two sides' lines of the challenge screen (0x003EA000):
 * side 0 from 0x003EA160 (two lines of 1000 with 0x0045D120, three of 500), side 1 from the
 * list 0x003EAB60 of 0x003EA0E0 (seven lines, table 0x0041D900); then both sides' names and the
 * mode 0xF. */
extern u8 g_0045D120[4];                   /* (small data) */
extern u8 g_0041D900[];
void func_003EDF50(void)
{
    int list[28];
    int *c;
    int n;
    int a;
    int b;

    c = func_003EA000();
    a = func_003EA160();
    b = func_003EA0E0();
    n = func_003EAB60(b, list);
    func_0030CF90(0, 0, c[2]);
    func_003EA850(0, 1, a, 1000, TBL_ARG(g_0045D120), 2);
    func_003EA850(0, 2, a, 1000, TBL_ARG(g_0045D120), 2);
    func_003EA820(0, 3, a, 500);
    func_003EA820(0, 4, a, 500);
    func_003EA820(0, 5, a, 500);
    func_0030CF90(1, 0, 0x10);
    func_003EA880(1, 1, list, n, 1000, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 2, list, n, 1000, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 3, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 4, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 5, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 6, list, n, 1000, TBL_ARG(g_0041D900), 7);
    func_003EA880(1, 7, list, n, 500, TBL_ARG(g_0041D900), 7);
    func_00362990(0, func_002F8E50(a));
    func_00362990(1, func_002F8E50(b));
    func_003EAA50(0xF);
}

