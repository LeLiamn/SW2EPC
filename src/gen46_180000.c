/*
 * gen46_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
extern u8 g_007309F4[0x18];
extern u8 g_007309F8[0x18];
extern u8 g_00730A00[0x18];
extern u8 g_00730A04[0x18];
extern u8 g_00730A08[0x18];
extern u8 g_00730A10[0x18];
extern u8 g_00730A14[0x18];
extern u8 g_00730A18[0x18];
extern u8 g_0076F5D8[0x18];
extern u8 g_0076F5EC[0x18];
extern u8 g_007A05A0[0x18];
extern u8 g_007A1BC0[0x18];
extern u8 g_007A1C30[0x18];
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
float sqrtf(float x);


#define true 1
#define false 0

extern u8 g_003FD770[0x4];
extern u8 g_003FFCD0[0x4];
extern u8 g_00406600[0x8];
extern u8 g_004084F0[0x4];
extern u8 g_00408530[0x34];
extern u8 g_00408570[0x4];
extern u8 g_0040C3F0[0x4];
extern u8 g_0040C618[0x8];
extern u8 g_0040C940[0xB4];
extern u8 g_0040CB90[0x30];
extern u8 g_0040CD80[0x14];
extern u8 g_0040CDA0[0x12];
extern u8 g_0040CDC0[0x4];
extern u8 g_0040D040[0x214];
extern u8 g_0040DA40[0x4];
extern u8 g_0040DB30[0x10];
extern u8 g_0040DF00[0x10];
extern u8 g_004107B0[0xD4];
extern u8 g_004108D0[0x74];
extern u8 g_00410960[0x4];
extern u8 g_004109F0[0x10];
extern u8 g_00410AD0[0x4];
extern u8 g_00410D50[0x84];
extern u8 g_00411770[0x40];
extern u8 g_00411B60[0x4];
extern u8 g_00412B50[0x5C];
extern u8 g_00412C00[0x64];
extern u8 g_00412C60[0x4];
extern u8 g_00412D80[0x4];
extern u8 g_00413C50[0x4];
extern u8 g_00413C60[0x18];
extern u8 g_00413E80[0x40];
extern u8 g_00413F10[0x4];
extern u8 g_00413F30[0x150];
extern u8 g_00414150[0x30];
extern u8 g_00424D00[0x10];
extern u8 g_00424EE0[0x4];
extern u8 g_00424EE4[0xC];
extern u8 g_00424EE8[0x4];
extern u8 g_00425CD0[0xC];
extern u8 g_00425F30[0x74];
extern u8 g_00426000[0x74];
extern u8 g_004260E0[0x74];
extern u8 g_00428348[0x50];
extern u8 g_00429A80[0x5];
extern u8 g_0043D488[0x4];
extern u8 g_0043D590[0x8];
extern u8 g_0043D9B0[0x8];
extern u8 g_0043DDD0[0x4];
extern u8 g_0043DFE0[0x4];
extern u8 g_0043E1F0[0x2D4];
extern u8 g_0043F530[0x28];
extern u8 g_0043F540[0x18];
extern u8 g_00440B70[0x28];
extern u8 g_00440BA0[0xC];
extern u8 g_00440C10[0x4];
extern u8 g_004412F0[0xA4];
extern u8 g_004415A0[0x4];
extern u8 g_00441D40[0x4];
extern u8 g_00441D41[0x4];
extern u8 g_00441D42[0x5];
extern u8 g_00441D45[0x4];
extern u8 g_00441ED0[0x4];
extern u8 g_00441F00[0x4];
extern u8 g_00441F10[0x4];
extern u8 g_00442650[0x8];
extern u8 g_00442870[0x4];
extern u8 g_00442900[0x34];
extern u8 g_00442930[0x4];
extern u8 g_00442938[0x4];
extern u8 g_0044293C[0x4];
extern u8 g_004429D0[0x2C];
extern u8 g_004429F0[0x8];
extern u8 g_004429FC[0x4];
extern u8 g_00442BC4[0x4];
extern u8 g_00442C40[0x4];
extern u8 g_00442C98[0x4];
extern u8 g_00442CA0[0x10];
extern u8 g_00442CE0[0x10];
extern u8 g_00442CF0[0x10];
extern u8 g_00442D20[0x400];
extern u8 g_00442E40[0x14];
extern u8 g_00442EA4[0x4];
extern u8 g_00442FF4[0x4];
extern u8 g_00443530[0x8];
extern u8 g_0045CF98[0x8];
extern u8 g_0045CFA0[0x8];
extern u8 g_0045CFE0[0x4];
extern u8 g_0045D2C0[0x4];
extern u8 g_0045D2FC[0x4];
extern u8 g_0045D3E0[0x4];
extern u8 g_0045D460[0x30];
extern u8 g_0045D528[0x4];
extern u8 g_0045D590[0x14];
extern u8 g_0045D898[0x4];
extern u8 g_00500708[0x5E];
extern u8 g_00500709[0x4];
extern u8 g_00500748[0x1E];
extern u8 g_00500764[0x4];
extern u8 g_00500765[0x4];
extern u8 g_0056CCA4[0x24];
extern u8 g_00574D90[0x10];
extern u8 g_00574DE0[0x10];
extern u8 g_00574E20[0x18];
extern u8 g_00574E24[0x4];
extern u8 g_00574E28[0x4];
extern u8 g_00574E2C[0x4];
extern u8 g_00574E34[0x4];
extern u8 g_00574E70[0x4];
extern u8 g_00574E78[0x4];
extern u8 g_00574EF8[0x4];
extern u8 g_00574EFC[0x4];
extern u8 g_00574F1C[0x4];
extern u8 g_00574F3A[0x4];
extern u8 g_00574F78[0x4];
extern u8 g_00574F79[0x4];
extern u8 g_00574F7C[0x4];
extern u8 g_00574F9E[0x4];
extern u8 g_00574FB0[0x4];
extern u8 g_00574FB4[0x4];
extern u8 g_00574FB8[0x4];
extern u8 g_00574FBC[0x4];
extern u8 g_00574FF0[0x4];
extern u8 g_00575410[0x10];
extern u8 g_00575450[0x10];
extern u8 g_005755A8[0x1];
extern u8 g_005ABC80[0x10];
extern u8 g_005AC2B0[0x10];
extern u8 g_005AD490[0x10];
extern u8 g_005ADD80[0x10];
extern u8 g_005B4A1C[0x4];
extern u8 g_005B4C80[0x34];
extern u8 g_005B4CC0[0x34];
extern u8 g_005B4D80[0x68];
extern u8 g_005B4D88[0x4];
extern u8 g_005B4D8C[0x4];
extern u8 g_005B4EC0[0x34];
extern u8 g_005B4F00[0x34];
extern u8 g_005B5030[0x1];
extern u8 g_005BA694[0x4];
extern u8 g_005BA6A0[0x4];
extern u8 g_005BD744[0x1];
extern u8 g_00669D81[0x1];
extern u8 g_00669DB8[0x20];
extern u8 g_00669DF0[0x4];
extern u8 g_00669E2C[0x4];
extern u8 g_00669F60[0x53];
extern u8 g_00669F88[0x4];
extern u8 g_00669F98[0x1C];
extern u8 g_00669FA4[0x4];
extern u8 g_0068F0F0[0x8];
extern u8 g_0068F0F8[0x8];
extern u8 g_006A3A30[0x10];
extern u8 g_006A3A34[0x4];
extern u8 g_006A3A38[0x4];
extern u8 g_006A3A3C[0x4];
extern u8 g_006A3A40[0xC8];
extern u8 g_006A3A44[0xC4];
extern u8 g_006A3A98[0x4];
extern u8 g_006A3AB0[0x4];
extern u8 g_006A3AB2[0x4];
extern u8 g_006A3AB4[0x4];
extern u8 g_006A3AE1[0x4];
extern u8 g_006A3AE8[0x4];
extern u8 g_006A3AEC[0x4];
extern u8 g_006A3AF0[0x10];
extern u8 g_006A3D30[0x10];
extern u8 g_006AA59C[0x8];
extern u8 g_006AA5D8[0x4];
extern u8 g_006D3550[0x68];
extern u8 g_0072D110[0x4];
extern u8 g_007309F0[0x30];
extern u8 g_00732220[0x10];
extern u8 g_00732500[0x8];
extern u8 g_00732508[0x4];
extern u8 g_00732588[0x4];
extern u8 g_00732589[0x4];
extern u8 g_0073258A[0x4];
extern u8 g_007325B8[0x2C];
extern u8 g_007325BC[0x4];
extern u8 g_007325CE[0x4];
extern u8 g_007325EC[0x4];
extern u8 g_007325F0[0x4];
extern u8 g_007325F4[0x4];
extern u8 g_007325FC[0x4];
extern u8 g_00732604[0x4];
extern u8 g_0073260D[0x4];
extern u8 g_0073260E[0x4];
extern u8 g_00732610[0x4];
extern u8 g_00732611[0x4];
extern u8 g_00732612[0x4];
extern u8 g_0073C480[0x4];
extern u8 g_0073D5C4[0x4];
extern u8 g_0073D5C8[0x4];
extern u8 g_0073D5CC[0x4];
extern u8 g_0073D5D0[0x4];
extern u8 g_0073D5D4[0x4];
extern u8 g_0073D5D8[0x4];
extern u8 g_0073D5DC[0x4];
extern u8 g_0073DC60[0x4];
extern u8 g_0073DC64[0x4];
extern u8 g_0073DC68[0x4];
extern u8 g_0073DC6C[0x4];
extern u8 g_0073DC70[0x4];
extern u8 g_0073DC74[0x4];
extern u8 g_0073DC78[0x4];
extern u8 g_0073DC7C[0x4];
extern u8 g_0073DC80[0x4];
extern u8 g_0073DC84[0x4];
extern u8 g_0073DC88[0x4];
extern u8 g_0073DC9F[0x4];
extern u8 g_0073DCA0[0x4];
extern u8 g_0073DCA2[0x4];
extern u8 g_0073DCA3[0x4];
extern u8 g_0073DF04[0x4];
extern u8 g_0073DF33[0x1];
extern u8 g_0073E0E0[0x4];
extern u8 g_0073E160[0x4];
extern u8 g_007404B0[0x4];
extern u8 g_0074B820[0x4];
extern u8 g_00753190[0x10];
extern u8 g_007532E0[0x4];
extern u8 g_007532E4[0x4];
extern u8 g_007532E8[0x4];
extern u8 g_007532EC[0x4];
extern u8 g_00753300[0x4];
extern u8 g_00753304[0x4];
extern u8 g_00753308[0x4];
extern u8 g_0075330C[0x4];
extern u8 g_00753310[0x4];
extern u8 g_00753314[0x4];
extern u8 g_00753318[0x4];
extern u8 g_0075331C[0x4];
extern u8 g_00753320[0x4];
extern u8 g_00753328[0x4];
extern u8 g_0075332D[0x4];
extern u8 g_0075332F[0x4];
extern u8 g_00754FE0[0x4];
extern u8 g_0076EC40[0x20];
extern u8 g_0076EC60[0x20];
extern u8 g_0076F3AC[0x30];
extern u8 g_0076F790[0x2C];
extern u8 g_00772D4C[0x4];
extern u8 g_00773454[0x4];
extern u8 g_0077CFA8[0x4];
extern u8 g_0077CFA9[0x4];
extern u8 g_0077CFAA[0x4];
extern u8 g_0078E01C[0x4];
extern u8 g_00791FD0[0x4];
extern u8 g_00795460[0x40];
extern u8 g_00795610[0x4];
extern u8 g_00795614[0x4];
extern u8 g_00795618[0x4];
extern u8 g_0079561C[0x4];
extern u8 g_00795624[0x4];
extern u8 g_00795694[0x4];
extern u8 g_00795698[0x4];
extern u8 g_0079569C[0x4];
extern u8 g_007956A0[0x4];
extern u8 g_007956A4[0x4];
extern u8 g_007956A8[0x4];
extern u8 g_007956AC[0x4];
extern u8 g_00795FA0[0x10];
extern u8 g_00795FB0[0x4];
extern u8 g_00795FB4[0x8];
extern u8 g_00795FC0[0x24];
extern u8 g_00796044[0x4];
extern u8 g_00796045[0x4];
extern u8 g_00796048[0x4];
extern u8 g_0079604C[0x4];
extern u8 g_00796050[0x4];
extern u8 g_00796054[0x4];
extern u8 g_00796058[0x4];
extern u8 g_00796060[0x4];
extern u8 g_00796064[0x4];
extern u8 g_00796068[0x4];
extern u8 g_0079606C[0x4];
extern u8 g_00796070[0x4];
extern u8 g_00796074[0x4];
extern u8 g_00796078[0x4];
extern u8 g_0079607C[0x4];
extern u8 g_00796080[0x4];
extern u8 g_00796084[0x4];
extern u8 g_00796088[0x4];
extern u8 g_0079608C[0x4];
extern u8 g_00796090[0x4];
extern u8 g_00796094[0x4];
extern u8 g_00796098[0x4];
extern u8 g_0079609C[0x4];
extern u8 g_007991C0[0x10];
extern u8 g_007991CC[0x4];
extern u8 g_007991CE[0x4];
extern u8 g_007991D0[0x4];
extern u8 g_007991D4[0x4];
extern u8 g_007991D8[0x4];
extern u8 g_007991DC[0x4];
extern u8 g_007991E0[0x4];
extern u8 g_007991E4[0x4];
extern u8 g_007991E8[0x4];
extern u8 g_007991EC[0x4];
extern u8 g_007991F0[0x4];
extern u8 g_007991F4[0x4];
extern u8 g_007991F8[0x4];
extern u8 g_007991FC[0x4];
extern u8 g_00799218[0x4];
extern u8 g_0079921C[0x4];
extern u8 g_0079934C[0x4];
extern u8 g_00799350[0x4];
extern u8 g_00799354[0x4];
extern u8 g_00799358[0x4];
extern u8 g_0079935C[0x4];
extern u8 g_007993A0[0x3C];
extern u8 g_00799414[0x4];
extern u8 g_00799418[0x4];
extern u8 g_0079941C[0x4];
extern u8 g_007994E4[0x4];
extern u8 g_007A0310[0x50];
extern u8 g_007A05A8[0x14];
extern u8 g_007A05C8[0x4];
extern u8 g_007A05CC[0x4];
extern u8 g_007A1B70[0xBC];
extern u8 g_007A1DF0[0x20];
extern int g_0045CC7C;   /* (small data) */
extern int g_0045CC80;   /* (small data) */
extern int g_0045CC84;   /* (small data) */
extern int g_0045CDAC;   /* (small data) */
extern int g_0045CDF4;   /* (small data) */
extern int g_0045CDF8;   /* (small data) */
extern int g_0045CDFC;   /* (small data) */
extern int g_0045CE10;   /* (small data) */
extern int g_0045CE14;   /* (small data) */
extern int g_0045CE18;   /* (small data) */
extern int g_0045CE1C;   /* (small data) */
extern int g_0045CF70;   /* (small data) */
extern int g_0045CF74;   /* (small data) */
extern int g_0045CF78;   /* (small data) */
extern int g_0045CF7C;   /* (small data) */
extern int g_0045CF80;   /* (small data) */
extern int g_0045CF84;   /* (small data) */
extern int g_0045CF88;   /* (small data) */
extern int g_0045CF90;   /* (small data) */
extern int g_0045CF94;   /* (small data) */
extern int g_0045CFA8;   /* (small data) */
extern int g_0045CFAC;   /* (small data) */
extern int g_0045CFB8;   /* (small data) */
extern int g_0045D2A0;   /* (small data) */
extern int g_0045D2A8;   /* (small data) */
extern int g_0045D2AC;   /* (small data) */
extern int g_0045D2B0;   /* (small data) */
extern int g_0045D2B4;   /* (small data) */
extern int g_0045D2C4;   /* (small data) */
extern int g_0045D2C8;   /* (small data) */
extern int g_0045D340;   /* (small data) */
extern int g_0045D378;   /* (small data) */
extern int g_0045D464;   /* (small data) */
extern int g_0045D500;   /* (small data) */
extern int g_0045D50C;   /* (small data) */
extern int g_0045D524;   /* (small data) */
extern int g_0045D584;   /* (small data) */
extern int g_0045D588;   /* (small data) */
extern int g_0045D5BC;   /* (small data) */
extern int g_0045D5C0;   /* (small data) */
extern int g_0045D5C4;   /* (small data) */
extern int g_0045D5D0;   /* (small data) */
extern int g_0045D5D8;   /* (small data) */
extern int g_0045D604;   /* (small data) */
extern int g_0045D608;   /* (small data) */
extern int g_0045D614;   /* (small data) */
extern int g_0045D620;   /* (small data) */
#define g_70000000 (*(int *)PS2_PTR(0x70000000))   /* (scratchpad) */
#define g_70000004 (*(int *)PS2_PTR(0x70000004))   /* (scratchpad) */
#define g_70000008 (*(int *)PS2_PTR(0x70000008))   /* (scratchpad) */
#define g_7000000C (*(int *)PS2_PTR(0x7000000C))   /* (scratchpad) */
#define g_70000010 (*(int *)PS2_PTR(0x70000010))   /* (scratchpad) */
#define g_70000014 (*(int *)PS2_PTR(0x70000014))   /* (scratchpad) */
#define g_70000018 (*(int *)PS2_PTR(0x70000018))   /* (scratchpad) */
#define g_7000001C (*(int *)PS2_PTR(0x7000001C))   /* (scratchpad) */
#define g_70000020 (*(int *)PS2_PTR(0x70000020))   /* (scratchpad) */
#define g_70000024 (*(int *)PS2_PTR(0x70000024))   /* (scratchpad) */
#define g_70000028 (*(int *)PS2_PTR(0x70000028))   /* (scratchpad) */
#define g_7000002C (*(int *)PS2_PTR(0x7000002C))   /* (scratchpad) */
#define g_70000030 (*(int *)PS2_PTR(0x70000030))   /* (scratchpad) */
#define g_70000034 (*(int *)PS2_PTR(0x70000034))   /* (scratchpad) */
#define g_70000038 (*(int *)PS2_PTR(0x70000038))   /* (scratchpad) */
#define g_7000003C (*(int *)PS2_PTR(0x7000003C))   /* (scratchpad) */
#define g_700000C0 (*(int *)PS2_PTR(0x700000C0))   /* (scratchpad) */
#define g_700000C4 (*(int *)PS2_PTR(0x700000C4))   /* (scratchpad) */
#define g_700000C8 (*(int *)PS2_PTR(0x700000C8))   /* (scratchpad) */
#define g_700000CC (*(int *)PS2_PTR(0x700000CC))   /* (scratchpad) */
#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
#define g_70000158 (*(int *)PS2_PTR(0x70000158))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */
#define g_70000168 (*(int *)PS2_PTR(0x70000168))   /* (scratchpad) */
#define g_70000170 (*(int *)PS2_PTR(0x70000170))   /* (scratchpad) */
#define g_70000174 (*(int *)PS2_PTR(0x70000174))   /* (scratchpad) */
#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */
#define g_700001D4 (*(int *)PS2_PTR(0x700001D4))   /* (scratchpad) */
#define g_700006E0 (*(int *)PS2_PTR(0x700006E0))   /* (scratchpad) */
#define g_700006E8 (*(int *)PS2_PTR(0x700006E8))   /* (scratchpad) */
#define g_700006F0 (*(int *)PS2_PTR(0x700006F0))   /* (scratchpad) */
#define g_70000700 (*(int *)PS2_PTR(0x70000700))   /* (scratchpad) */
#define g_70000708 (*(int *)PS2_PTR(0x70000708))   /* (scratchpad) */
#define g_70000709 (*(int *)PS2_PTR(0x70000709))   /* (scratchpad) */
#define g_7000070C (*(int *)PS2_PTR(0x7000070C))   /* (scratchpad) */
#define g_70000710 (*(int *)PS2_PTR(0x70000710))   /* (scratchpad) */
#define g_70000714 (*(int *)PS2_PTR(0x70000714))   /* (scratchpad) */
#define g_70000718 (*(int *)PS2_PTR(0x70000718))   /* (scratchpad) */
#define g_7000071C (*(int *)PS2_PTR(0x7000071C))   /* (scratchpad) */
#define g_70000720 (*(int *)PS2_PTR(0x70000720))   /* (scratchpad) */
#define g_70000724 (*(int *)PS2_PTR(0x70000724))   /* (scratchpad) */
#define g_70000728 (*(int *)PS2_PTR(0x70000728))   /* (scratchpad) */
#define g_7000072C (*(int *)PS2_PTR(0x7000072C))   /* (scratchpad) */
#define g_70000730 (*(int *)PS2_PTR(0x70000730))   /* (scratchpad) */
#define g_70000734 (*(int *)PS2_PTR(0x70000734))   /* (scratchpad) */
#define g_70000738 (*(int *)PS2_PTR(0x70000738))   /* (scratchpad) */
#define g_70000740 (*(int *)PS2_PTR(0x70000740))   /* (scratchpad) */
#define g_70000760 (*(int *)PS2_PTR(0x70000760))   /* (scratchpad) */
#define g_70000768 (*(int *)PS2_PTR(0x70000768))   /* (scratchpad) */
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */
#define g_70000D64 (*(int *)PS2_PTR(0x70000D64))   /* (scratchpad) */
#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))   /* (scratchpad) */
#define g_70000D6C (*(int *)PS2_PTR(0x70000D6C))   /* (scratchpad) */

int func_0011B740();
int func_00124A20();
float func_00136AB0(int);
float func_00136C88(int);
int func_00143268();
int func_00143328();
int func_001438F0();
void *func_0014F810();
int func_0016D780(float a, float b, float *part, float *point, float *out);
int func_0017AA80();
int func_0018D180();
int func_0018D2E0();
int func_001904E0();
int func_001C3800();
int func_001D0FD0();
void *func_001D78D0();
int func_001FF310();
int func_00206080();
int func_00206290();
int func_00207930();
void *func_0021A630();
int func_0022CD40();
int func_0022CD70();
int func_00237800();
int func_002456C0();
int func_002457D0();
int func_00245960();
int func_002478E0();
int func_00254080();
int func_002582D0();
int func_0027D960();
int func_00291F10(int, float *);
int func_00296930();
void func_0029DF20(float angle, float m[4][4], float *axis);
int func_0029EDF0();
int func_002A63E0();
int func_002A6430();
int func_002BFF70();
int func_002F0490();
int func_00441F00();
int func_00441F10();
int func_00442870();
int func_00442C98();
int func_00442D20();
int func_0016F9B0(u32 *param_1, int [16], int [16], int param_4, int param_5, int param_6, int param_7);
float func_0016FD00(float *param_1, int [16], int [16], int param_4, int param_5, int param_6, int param_7);
void func_00173430(u8 *param_1);
void func_00174020(void);
int func_00174A40(float param_1, float *param_2, float *param_3, int param_4, int param_5);
int func_00174CE0(int param_1, u8 *param_2);
void func_00175A60(int param_1);
void func_00177530(int param_1);
void func_0017AFA0(u8 *param_1);
int func_0017BB10(int param_1);
void func_0017BE10(int [16]);
int func_001811A0(u8 *param_1, float *param_2, int [16], int *param_4, int *param_5, u8 *param_6, int param_7);
int func_0018D500(u8 *param_1, int param_2);
void func_001ACA70(int [16], u8 *param_2, int param_3, int [16], int param_5);
void func_001AD0F0(float param_1, int param_2);
void func_001AE230(u8 *param_1, u8 *param_2, int [16], int param_4);
void func_001AE3D0(int param_1, u8 *param_2);
void func_001C1900(u8 *param_1, int param_2, int param_3, int param_4, int param_5);
void func_001C2130(int param_1, int param_2, int param_3);
int func_001C2270(u8 *param_1, int param_2, int param_3, int param_4);
void func_001C28E0(u8 *param_1, u8 *param_2, int param_3);
void func_001C2AF0(u8 *param_1, u8 *param_2, int param_3);
int func_001C2D30(u8 *param_1, int param_2, int param_3, int param_4);
void func_001C3250(u8 *param_1, u8 *param_2, int param_3);
void func_001C3490(int param_1, int param_2, int param_3, int param_4);
void func_001C3AB0(u8 *param_1, int param_2, int param_3, int param_4, int param_5);
int func_001C4050(float param_1, float param_2, int param_3, int param_4, float *param_5, int param_6, int param_7);
int func_001C4200(float param_1, float param_2, int param_3, int param_4, u8 *param_5, int param_6, int param_7);
void func_001C43A0(u8 *param_1, int param_2);
void func_001C45E0(u8 *param_1, int param_2);
void func_001C5640(int param_1, int param_2, int [16]);
void func_001C5A00(int param_1, u8 *param_2, int param_3, int param_4, int [16]);
void func_001C6010(u8 *param_1);
void func_001C6230(int param_1, int [16], u8 *param_3);
void func_001C64E0(u32 *param_1, int param_2, int param_3, int param_4);
int func_001C73A0(float param_1, float param_2, u32 *param_3, int param_4);
int func_001C7FC0(int param_1, int param_2, int param_3, int param_4);
void func_001C95C0(int param_1, int param_2);
int func_001D0FF0(u8 *param_1, u8 *param_2, u8 *param_3, int [16]);
int func_001D1170(u8 *param_1, u8 *param_2, u8 *param_3, int [16]);
void func_001D1610(u8 *param_1, int param_2);
int func_001D7D90(u8 *param_1);
void func_001D8590(u8 *param_1);
void func_001DBD50(u8 *param_1, u8 *param_2);
void func_001DC040(int param_1);
void func_001EB2E0(u8 *param_1, int param_2);
void func_001F0CD0(u8 *param_1, int param_2);
void func_001F3150(int param_1, int param_2, int param_3);
int func_001F3360(int param_1, int param_2);
int func_001F34F0(int param_1, int param_2, int param_3);
int func_001F3CF0(int [16], int [16]);
void func_001F4280(int [16], int [16]);
int func_001F45E0(int [16], int [16]);
void func_001F7980(void);
void func_001FC840(int param_1, u8 *param_2, int [16]);
void func_001FF760(int param_1, u8 *param_2);
void func_001FF8F0(u8 *param_1, u8 *param_2);
void func_001FFAC0(int param_1, int param_2);
void func_00201990(u8 *param_1);
void func_00202000(u8 *param_1);
void func_00202410(u8 *param_1);
int func_00202610(u8 *param_1);
int func_002027F0(u8 *param_1);
int func_00202C50(u8 *param_1);
void func_002040C0(u8 *param_1);
void func_00204300(u8 *param_1);
void func_00204B60(u8 *param_1, int param_2);
void func_00204BF0(u8 *param_1);
int func_00204F70(u8 *param_1);
int func_00206590(u8 *param_1);
int func_00206950(u8 *param_1);
void func_00208980(int param_1, int param_2, int param_3);
void func_00209190(u32 *param_1, int [16], int param_3, int param_4);
int func_002093E0(int *param_1, float *param_2, int param_3, int param_4);
void func_0020A970(u8 *param_1, int [16]);
void func_0020AB00(int param_1, int param_2);
int func_0020B600(u8 *param_1, int param_2, u16 *param_3);
void func_0020C4D0(int *param_1, u8 *param_2);
void func_0020EFF0(float param_1, int [16]);
void func_0020F1D0(int param_1, int param_2, float *param_3, float *param_4, int param_5);
void func_0020F690(void);
void func_002116F0(int param_1);
void func_00211BF0(int param_1, int param_2);
void func_00211FB0(int param_1, int *param_2, u8 *param_3);
void func_00214040(int param_1);
void func_00217C40(int param_1);
void func_002181A0(int param_1, int param_2);
void func_00218350(int param_1);
int func_00219020(int param_1, int param_2, int param_3, int param_4, int param_5);
void func_00219680(int param_1);
int func_00219B20(int [16]);
int func_00219BE0(u32 *param_1, u8 *param_2);
int func_0022C950(unsigned long long *param_1, u32 *param_2);
int func_0022CE30(int param_1, unsigned long long *param_2);
void func_00237740(u8 *param_1);
void func_00237910(u8 *param_1);
void func_00237B70(u8 *param_1);
int func_00238200(u8 *param_1);
void func_002392D0(u8 *param_1, int param_2);
void func_0023FA40(int param_1, u8 *param_2, int param_3);
void func_0023FD60(int param_1, u8 *param_2, int param_3);
int func_00241250(u8 *param_1, u32 *param_2, int param_3);
void func_00243F10(int param_1, int param_2);
void func_00244260(int param_1, int param_2);
void func_002468A0(u8 *param_1);
void func_00246C60(int param_1, int param_2, int param_3);
float func_00246E70(int param_1, int [16]);
void func_002470E0(int param_1, int param_2, int param_3);
int func_00247B90(float param_1, int param_2, int [16], u8 *param_4);
int func_00247E10(int [16], int [16]);
int func_002486A0(int param_1, u8 *param_2, u8 *param_3, int param_4, int param_5);
void func_002493B0(int param_1, int param_2, int param_3);
void func_00249810(int param_1, int param_2, int param_3);
void func_00249AF0(int param_1, int param_2, int param_3);
int func_00249D80(int param_1, u8 *param_2, int param_3, int param_4);
void func_0024AF80(int *param_1, int param_2, int param_3, float *param_4, int param_5);
void func_0024C240(float param_1);
void func_0024C5C0(int param_1);
int func_0024CE50(int param_1, int param_2, int param_3, int param_4);
int func_0024E790(int param_1, int *param_2);
void func_0024EB90(int param_1, int *param_2, u32 *param_3, int *param_4, int [16], int [16], int param_7);
void func_002510F0(u8 *param_1, u8 *param_2);
void func_00254330(u32 *param_1, u8 *param_2, int [16], int [16]);
void func_00254470(u8 *param_1, int [12], int [16], int [16]);
void func_00254610(float param_1, u8 *param_2);
int func_00254880(int param_1, int [16]);
int func_00254A60(u8 *param_1, u8 *param_2);
void func_00254C60(u8 *param_1, u8 *param_2);
int func_00255EA0(u8 *param_1);
int func_00256620(u8 *param_1);
void func_002577C0(int *param_1);
void func_00257B20(u8 *param_1);
void func_00257CD0(int param_1);
void func_00258310(int param_1, u8 *param_2);
void func_002586E0(u8 *param_1);
void func_0025A550(int *param_1);
void func_0025AD70(int param_1, u8 *param_2, int param_3, int param_4, int param_5);
void func_0025B880(int param_1, int param_2, int param_3, int param_4);
int func_0025C3C0(u8 *param_1, int param_2, int param_3, int param_4, int param_5);
int func_0025C850(u8 *param_1, int param_2, int param_3, int param_4, int param_5);
void func_0025EE30(u8 *param_1, u8 *param_2);
void func_002649C0(int param_1);
void func_00266370(int param_1);
void func_00269DF0(int param_1);
void func_0026CCD0(int param_1);
void func_0026FF00(int param_1);
void func_002705B0(int param_1);
int func_00271C40(float param_1, u8 *param_2, int param_3);
void func_00274550(void);
void func_0027A210(u8 *param_1);
int func_0027B350(float param_1, u8 *param_2, u8 *param_3);
int func_0027BB70(float param_1, u8 *param_2, u8 *param_3);
void func_0027C030(u8 *param_1);
void func_0027C210(u8 *param_1, int param_2);
int func_0027C690(float param_1, u8 *param_2, u8 *param_3);
int func_0027CD70(float param_1, u8 *param_2, u8 *param_3);
int func_0027D340(float param_1, u8 *param_2, u8 *param_3);
void func_0027DF90(int param_1, u8 *param_2, u8 *param_3, int param_4, int [16]);
int func_0027E030(int [16], int [16]);
int func_0028EED0(int [16], int p1);
void func_00292A90(u8 *param_1);
void func_00295070(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
void func_002969B0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9);
void func_00296F20(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, u8 *param_7, int param_8, int param_9);
void func_0029E070(u8 *param_1, float *param_2);
void func_0029E3C0(u8 *param_1, int param_2);
void func_0029EE20(int *param_1, int param_2, int param_3);
void func_002A6A00(int param_1, int param_2);
u8 *func_002A81C0(float param_1, u8 *param_2, int param_3, int param_4);
int func_002AE2A0(float param_1, int param_2, u8 *param_3, float *param_4);
void func_002AE5B0(u8 *param_1);
void func_002AE680(u8 *param_1);
void func_002AE750(u32 *param_1, int param_2, int param_3);
void func_002AE8D0(int param_1, u32 *param_2, int param_3, int param_4);
void func_002AFC20(u8 *param_1);
void func_002AFDD0(u8 *param_1);
void func_002AFF50(u8 *param_1, int param_2);
int func_002B13F0(u8 *param_1, u8 *param_2);
float func_002B19A0(u8 *param_1);
void func_002B1D00(u8 *param_1, u8 *param_2);
void func_002B20A0(u8 *param_1);
int func_002B2510(int param_1);
void func_002B27F0(u8 *param_1);
void func_002B29B0(u8 *param_1);
int func_002B2E40(u8 *param_1, u8 *param_2);
void func_002B31A0(u8 *param_1);
void func_002B3360(u8 *param_1, u8 *param_2);
void func_002B9F40(int [16], int [16], int [16]);
void func_002B9FF0(int [16], float *param_2);
void func_002BA140(int [16], int [16], float *param_3);
void func_002BA300(int [16], int [16]);
void func_002BA3E0(u32 *param_1, float *param_2);
void func_002BA5A0(int param_1, int [16], int [16]);
float func_002BA5E0(int param_1, int [16], int [16]);
int func_002BA790(int [16]);
int func_002BA8B0(int [16]);
void func_002BA9E0(float param_1, u8 *param_2, int param_3, int param_4);
void func_002BAE40(int param_1, u8 *param_2);
int func_002BAF90(int param_1, u8 *param_2, int param_3);
void func_002BB1C0(u8 *param_1, int param_2);
void func_002BB270(u8 *param_1, int [16], int [16]);
void func_002BB490(int [16], u32 *param_2);
float func_002BB500(int param_1);
float func_002BB590(u8 *param_1);
void func_002BB5E0(int param_1, int [16]);
float func_002BB6A0(int [16], int [16], int [16]);
int func_002BB7E0(int [16], float *param_2);
float func_002BB8B0(int param_1);
float func_002BB900(u8 *param_1);
void func_002BB960(int param_1, int [16]);
void func_002BBA20(int [16], int [16], int [16]);
void func_002BBDB0(int [16], int [16]);
void func_002BC3B0(int param_1, char *param_2, u8 *param_3);
int func_002BD220(u8 *param_1);
void func_002BD770(float param_1, u8 *param_2, u32 *param_3, int [16]);
void func_002BD860(int param_1, int param_2);
int func_002BE4F0(u8 *param_1);
int func_002BE620(u8 *param_1, int param_2);
void func_002BE980(int param_1, u8 *param_2);
void func_002BF050(int param_1, int param_2);
float func_002BF520(int param_1);
void func_002BFD30(int *param_1);
int func_002C0010(int param_1);
int func_002C0400(u8 *param_1);
void func_002C0750(u8 *param_1);
void func_002C0980(int param_1, int [16], int [16]);
void func_002C0C80(int *param_1);
void func_002C1A60(int param_1, int *param_2);
void func_002C1CC0(int [16]);
int func_002C25B0(int *param_1);
int func_002C27B0(int param_1, int param_2);
int func_002C2FC0(u8 *param_1);
int func_002C46B0(u8 *param_1);
void func_002D73D0(u8 *param_1);
int func_002D7630(u8 *param_1);
int func_002DBBB0(int param_1, int *param_2);
int func_002DBCE0(float param_1, u8 *param_2);
void func_002DC3D0(u8 *param_1);
void func_002DC650(u16 *param_1, int param_2, int [16]);
void func_002DC770(u8 *param_1, int [16]);
void func_002DCAF0(int param_1, int param_2);
void func_002DCCA0(u8 *param_1);
void func_002DCFA0(u8 *param_1);
u8 *func_002DD130(int param_1, u32 *param_2);
int func_002DD8D0(float param_1, u8 *param_2);
u8 *func_002DDD30(int param_1, int *param_2);
int func_002DE5D0(float param_1, u8 *param_2);
int func_002DEA00(float param_1, u8 *param_2);
void func_002DEB50(u8 *param_1);
void func_002DED90(int param_1, int param_2);
int func_002DF010(float param_1);
int func_002DF090(float param_1);
int func_002DF100(int param_1);
int func_002DF230(float param_1, int param_2);
void func_002DF7C0(u8 *param_1, int param_2, int [16], int param_4);
void func_002E0080(int param_1);
void func_002E0720(int param_1);
void func_002E0AB0(u8 *param_1, int param_2);
void func_002E0ED0(int [16]);
void func_002E11D0(int [16]);
void func_002E1700(u8 *param_1);
void func_002E4AD0(int param_1, int [16]);
void func_002E6280(u8 *param_1);
void func_002E6410(int param_1, u32 *param_2, int param_3);
void func_002E6A70(float param_1, float *param_2, int param_3, int param_4);
void func_002E6E40(int param_1);
void func_002E7570(float param_1);
void func_002E9840(int param_1);
void func_002E9FA0(u8 *param_1, u8 *param_2, int param_3, int [16]);
void func_002EAB50(void);
int func_002EB270(int [16], int [16]);
int func_002EB5F0(u8 *param_1, int [16]);
int func_002EC150(void);
void func_002ECB80(int param_1);
void func_002EFC80(u8 *param_1);
void func_002F00F0(int param_1, int param_2);
void func_002F04D0(u8 *param_1);
int func_003E1930(float param_1, int param_2, int *param_3);

#include "sw2e_vu0.h"
#define VU_MAX(a, b) ((a) > (b) ? (a) : (b))
#define VU_MIN(a, b) ((a) < (b) ? (a) : (b))

/* 0x00202F60, 0x38C bytes. */
void func_00202F60(u8 *param_1)
{
    vec4 auVar13;
    vec4 auVar14;
    int bVar1;
    int bVar10;
    float fVar12;
    int iVar2;
    u8 * iVar3;
    u8 * iVar4;
    int iVar5;
    u32 uStack_10;
    u32 uStack_8;
    u32 uVar11;
    u32 uVar6;
    u32 uVar7;
    u32 uVar8;
    u32 uVar9;

  
  iVar2 = *(int *)(param_1 + 8);
  iVar3 = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));
  if (((iVar2 == 0) || ((*(u32 *)((u8 *)PS2_PTR(iVar2) + 0xb8) & 1) == 0)) ||
     (*(char *)PS2_PTR((*(int *)(param_1 + 0x10) + 0x79)) == *(char *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar2) + 0x10) + 0x79)))) {
    *(u32 *)(iVar3 + 0x13c) = 0;
    uVar8 = g_700000CC;
    uVar7 = g_700000C8;
    uVar6 = g_700000C4;
    *(u32 *)(iVar3 + 0x1d0) = g_700000C0;
    *(u32 *)(iVar3 + 0x1d4) = uVar6;
    *(u32 *)(iVar3 + 0x1d8) = uVar7;
    *(u32 *)(iVar3 + 0x1dc) = uVar8;
    *(u32 *)(param_1 + 0xbc) = *(u32 *)(param_1 + 0xbc) & 0xfff8003f;
    *(u8 *)(param_1 + 0x7d) = 0;
    return;
  }
  uVar11 = *(u32 *)(param_1 + 0xb8) & 0x60;
  iVar4 = (u8 *)PS2_PTR(*(int *)((u8 *)PS2_PTR(iVar2) + 0x14));
  if (uVar11 == 0) {
    bVar1 = *(u8 *)PS2_PTR((*(int *)(param_1 + 0x68) + 0x1c));
    bVar10 = false;
    if ((7 < bVar1) && (bVar1 < 0xc)) {
      bVar10 = true;
    }
    if (bVar10) goto LAB_0020300c;
  }
  else {
LAB_0020300c:
    if ((*(u32 *)PS2_PTR((*(int *)(iVar3 + 0x210) + 0x18)) & 4) != 0) {
      iVar5 = *(int *)PS2_PTR((*(int *)(iVar4 + 0x210) + 0x14));
      if (iVar5 == 0) {
        uVar9 = 0;
      }
      else {
        uVar9 = *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x2c) & 0x8000000;
      }
      if (uVar9 != 0) {
        if (uVar11 == 0) {
          uVar11 = (u32)(*(u8 *)(g_00669D81 + 0x0)) * 2 + 4;
        }
        else {
          uVar11 = 6;
        }
        g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
        if ((g_7000015C >> 0x10) % 100 < uVar11) {
          *(u32 *)(iVar3 + 0x13c) = 0;
          uVar8 = g_700000CC;
          uVar7 = g_700000C8;
          uVar6 = g_700000C4;
          *(u32 *)(iVar3 + 0x1d0) = g_700000C0;
          *(u32 *)(iVar3 + 0x1d4) = uVar6;
          *(u32 *)(iVar3 + 0x1d8) = uVar7;
          *(u32 *)(iVar3 + 0x1dc) = uVar8;
          func_00201F80(param_1);
          return;
        }
      }
    }
  }
  VU_LQ(1, &(*(u8 *)(iVar4 + 0x40))); auVar13 = VF(1);
  VU_LQ(2, &(*(u8 *)(iVar3 + 0x40))); auVar14 = VF(2);
  VF(3).x = VF(1).x - VF(2).x; VF(3).y = VF(1).y - VF(2).y; VF(3).z = VF(1).z - VF(2).z; VF(3).w = VF(1).w - VF(2).w;
  auVar13 = VF(3);
  uStack_8 = auVar13.z;
  uStack_10 = auVar13.x;
  sw2e_vu0_qmtc2_f(1, (float)(uStack_10)); auVar13 = VF(1);
  sw2e_vu0_qmtc2_f(2, (float)(uStack_8));
  sw2e_vcallms(0x30);
  auVar13 = VF(1);
  if ((long long)*(char *)(iVar4 + 0x19c) << 0x3e < 0) {
LAB_002032d8:
    func_00204CD0(param_1,0x80000);
  }
  else {
    if ((*(u32 *)((u8 *)PS2_PTR(iVar2) + 0xb8) & 2) == 0) {
      iVar2 = *(int *)PS2_PTR((*(int *)(iVar4 + 0x210) + 0x14));
      if (iVar2 == 0) {
        uVar11 = 0;
      }
      else {
        uVar11 = *(u32 *)((u8 *)PS2_PTR(iVar2) + 0x28) & 0x4000000;
      }
      if ((uVar11 == 0) && (iVar2 = *(int *)PS2_PTR((*(int *)(iVar4 + 0x210) + 0x14)), iVar2 != 0)) {
        if ((iVar2 == 0) ||
           ((*(float *)(iVar4 + 0x21c) < (float)*(u8 *)((u8 *)PS2_PTR(iVar2) + 5) ||
            ((float)*(u8 *)((u8 *)PS2_PTR(iVar2) + 6) < *(float *)(iVar4 + 0x21c))))) {
          bVar10 = false;
        }
        else {
          bVar10 = true;
        }
        if (!bVar10) {
          iVar2 = *(int *)PS2_PTR((*(int *)(iVar4 + 0x210) + 0x14));
          if ((iVar2 == 0) || ((float)(int)*(short *)((u8 *)PS2_PTR(iVar2) + 0x22) < *(float *)(iVar4 + 0x21c))) {
            bVar10 = false;
          }
          else {
            bVar10 = true;
          }
          if (!bVar10) goto LAB_002032a4;
        }
        fVar12 = auVar13.x - *(float *)(iVar3 + 0x54);
        if (3.1415927f < fVar12) {
          fVar12 = fVar12 - 6.2831855f;
        }
        else if (fVar12 <= -3.1415927f) {
          fVar12 = fVar12 + 6.2831855f;
        }
        if (ABS(fVar12) <= 1.4835298f) goto LAB_002032d8;
      }
    }
LAB_002032a4:
    *(u32 *)(iVar3 + 0x13c) = 0;
    uVar8 = g_700000CC;
    uVar7 = g_700000C8;
    uVar6 = g_700000C4;
    *(u32 *)(iVar3 + 0x1d0) = g_700000C0;
    *(u32 *)(iVar3 + 0x1d4) = uVar6;
    *(u32 *)(iVar3 + 0x1d8) = uVar7;
    *(u32 *)(iVar3 + 0x1dc) = uVar8;
    *(u32 *)(param_1 + 0xbc) = *(u32 *)(param_1 + 0xbc) & 0xfff8003f;
    *(u8 *)(param_1 + 0x7d) = 0;
  }
  return;
}

/* 0x00212380, 0x404 bytes. */
void func_00212380(int param_1, int *param_2, u8 *param_3)
{
    vec4 auVar2;
    vec4 auVar9;
    int bVar1;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;
    int iStack_38;
    int iStack_3c;
    int iStack_40;
    int iStack_58;
    int iStack_5c;
    int iStack_60;
    int iVar4;
    unsigned long long uVar3;

  
  param_1 = param_1 * 0x290;
  if (*param_2 % 0x14 == 0) {
    param_2[(*param_2 / 0x14) % 3 + 1] = 0x19;
  }
  bVar1 = false;
  if (((*(u8 *)(g_0073DCA3 + param_1) & 1) != 0) &&
     (fVar5 = 50.0f / *(float *)(g_0073DC64 + param_1),
     fVar7 = (float)param_2[5] - *(float *)(g_0073DC84 + param_1),
     fVar6 = (float)param_2[4] - *(float *)(g_0073DC80 + param_1),
     fVar5 * fVar5 <= fVar6 * fVar6 + fVar7 * fVar7)) {
    bVar1 = true;
  }
  iVar4 = 0;
  fVar7 = *(float *)(g_0073DC64 + param_1);
  fVar5 = *(float *)(g_0073DC74 + param_1);
  fVar6 = (float)param_2[4] * fVar7 + *(float *)(g_0073DC70 + param_1) + 0.0f;
  *param_2 = *param_2 + 1;
  fVar5 = (fVar5 + 0.0f) - (float)param_2[5] * fVar7;
  do {
    if (param_2[iVar4 + 1] < 1) {
      *(unsigned long long *)(param_3 + 0x30) = 0;
      *(unsigned long long *)(param_3 + 0x40) = 0;
    }
    else {
      if (bVar1) {
        *(unsigned long long *)(param_3 + 0x30) = 0;
        *(unsigned long long *)(param_3 + 0x40) = 0;
      }
      else {
        fVar7 = (float)param_2[iVar4 + 1] / 25.0f;
        fVar8 = fVar7 * 12.5f;
        auVar2.y = (fVar5 - fVar8) * 1.1666666f * 0.5f + 1936.0f;
        auVar2.x = (fVar6 - fVar8) + 1792.0f;
        auVar2.z = sw2e_vu0_float(0x477ffb00);
        auVar2.w = sw2e_vu0_float(0);
        VU_LQ(1, &(auVar2)); auVar9 = VF(1);
        VF(2).x = sw2e_vu0_float((unsigned int)(int)(VF(1).x * 16)); VF(2).y = sw2e_vu0_float((unsigned int)(int)(VF(1).y * 16)); VF(2).z = sw2e_vu0_float((unsigned int)(int)(VF(1).z * 16)); VF(2).w = sw2e_vu0_float((unsigned int)(int)(VF(1).w * 16));
        auVar9 = VF(2);
        iStack_38 = auVar9.z;
        iStack_3c = auVar9.y;
        iStack_40 = auVar9.x;
        *(long long *)(param_3 + 0x30) =
             (long long)(iStack_38 >> 4) << 0x20 | (long long)iStack_40 | (long long)iStack_3c << 0x10;
        auVar9.y = (fVar5 + fVar8) * 1.1666666f * 0.5f + 1936.0f;
        auVar9.x = fVar6 + fVar8 + 1792.0f;
        auVar9.z = sw2e_vu0_float(0x477ffb00);
        auVar9.w = sw2e_vu0_float(0);
        VU_LQ(1, &(auVar9)); auVar9 = VF(1);
        VF(2).x = sw2e_vu0_float((unsigned int)(int)(VF(1).x * 16)); VF(2).y = sw2e_vu0_float((unsigned int)(int)(VF(1).y * 16)); VF(2).z = sw2e_vu0_float((unsigned int)(int)(VF(1).z * 16)); VF(2).w = sw2e_vu0_float((unsigned int)(int)(VF(1).w * 16));
        auVar9 = VF(2);
        iStack_58 = auVar9.z;
        iStack_5c = auVar9.y;
        iStack_60 = auVar9.x;
        fVar7 = (1.0f - fVar7) * 168.0f;
        *(long long *)(param_3 + 0x40) =
             (long long)(iStack_58 >> 4) << 0x20 | (long long)iStack_60 | (long long)iStack_5c << 0x10;
        if (2.1474836e+09f <= fVar7) {
          fVar7 = fVar7 - 2.1474836e+09f;
        }
        uVar3 = (long long)(int)fVar7 & 0xff;
        if (param_2[6] == 0) {
          *(unsigned long long *)(param_3 + 0x20) = uVar3 << 0x18 | 0x3f80000000c0c020;
        }
        else if (param_2[6] == 1) {
          *(unsigned long long *)(param_3 + 0x20) = uVar3 << 0x18 | 0x3f800000002040dd;
        }
        else {
          *(unsigned long long *)(param_3 + 0x20) = uVar3 << 0x18 | 0x3f8000000020dda0;
        }
      }
      param_2[iVar4 + 1] = param_2[iVar4 + 1] + -1;
    }
    iVar4 = iVar4 + 1;
    param_3 = param_3 + 0x50;
  } while (iVar4 < 3);
  return;
}

/* 0x00238AE0, 0x1A8 bytes. */
void func_00238AE0(u8 *param_1, int param_2)
{
    vec4 auVar5;
    vec4 auVar6;
    float fVar4;
    u8 * iVar3;
    u32 uStack_10;
    u32 uStack_8;
    u32 uVar1;
    int uVar2;

  
  iVar3 = param_1;
  VU_LQ(1, &(*(u8 *)PS2_PTR((*(int *)PS2_PTR((*(int *)(iVar3 + 8) + 0x14)) + 0x40)))); auVar5 = VF(1);
  VU_LQ(2, &(*(u8 *)PS2_PTR((*(int *)(iVar3 + 0x14) + 0x40)))); auVar6 = VF(2);
  VF(3).x = VF(1).x - VF(2).x; VF(3).y = VF(1).y - VF(2).y; VF(3).z = VF(1).z - VF(2).z; VF(3).w = VF(1).w - VF(2).w;
  auVar5 = VF(3);
  uStack_8 = auVar5.z;
  uStack_10 = auVar5.x;
  sw2e_vu0_qmtc2_f(1, (float)(uStack_10)); auVar5 = VF(1);
  sw2e_vu0_qmtc2_f(2, (float)(uStack_8));
  sw2e_vcallms(0x30);
  auVar5 = VF(1);
  fVar4 = auVar5.x - *(float *)PS2_PTR((*(int *)(iVar3 + 0x14) + 0x54));
  if (3.1415927f < fVar4) {
    fVar4 = fVar4 - 6.2831855f;
  }
  else if (fVar4 < -3.1415927f) {
    fVar4 = fVar4 + 6.2831855f;
  }
  if (0.08726647f < ABS(fVar4)) {
    func_00206080(param_1);
  }
  else {
    *(u32 *)(iVar3 + 0xbc) = *(u32 *)(iVar3 + 0xbc) & 0xfff8003f;
    *(u8 *)(iVar3 + 0x7d) = 2;
    func_00204CD0(param_1,0x80000);
    if ((param_2 & 0xffff) == 0) {
      *(u16 *)(iVar3 + 0x78) = 0;
    }
    else {
      uVar1 = ((param_2 & 0xffff) * 0x32) / 0x3c;
      uVar2 = (u16)uVar1;
      if ((uVar1 & 0xffff) == 0) {
        uVar2 = 1;
      }
      *(u16 *)(iVar3 + 0x78) = uVar2;
    }
    *(u32 *)(iVar3 + 0xbc) = *(u32 *)(iVar3 + 0xbc) | 0x200;
  }
  return;
}

/* 0x00271CF0, 0x170 bytes. */
int func_00271CF0(u8 *param_1, int param_2)
{
    vec4 auVar3;
    vec4 auVar4;
    u8 * extraout_a0_lo;
    u8 * iVar1;
    long long lVar2;

  
  param_2 = param_2 & 0xffffffffff7fffff;
  iVar1 = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));
  if (param_2 == 0x80005) {
    lVar2 = func_00271C40(150.0f,param_1,0);
    if (lVar2 == 0) {
      VU_LQ(1, &(*(u8 *)PS2_PTR((*(int *)PS2_PTR((*(int *)(extraout_a0_lo + 8) + 0x14)) + 0x90)))); auVar3 = VF(1);
      VU_LQ(2, &(*(u8 *)PS2_PTR((*(int *)(extraout_a0_lo + 0x14) + 0x90)))); auVar4 = VF(2);
      VF(3).x = VF(1).x - VF(2).x; VF(3).y = VF(1).y - VF(2).y; VF(3).z = VF(1).z - VF(2).z; VF(3).w = VF(1).w - VF(2).w;
      auVar3 = VF(3);
      VU_LQ(1, &(*(u8 *)PS2_PTR((*(int *)(extraout_a0_lo + 0x14) + 0x70)))); auVar4 = VF(1);
      VU_LQ(2, &(auVar3)); auVar3 = VF(2);
      VF(2).x = VF(1).x * VF(2).x; VF(2).y = VF(1).y * VF(2).y; VF(2).z = VF(1).z * VF(2).z;
      VF(2).x = VF(2).x + VF(2).y;
      VF(2).x = VF(2).x + VF(2).z;
      auVar3 = VF(2);
      lVar2 = 1;
      if (0.0f <= auVar3.x) {
        lVar2 = 0;
      }
    }
  }
  else if (param_2 == 0x80004) {
    lVar2 = func_00271C40(150.0f,param_1,1);
  }
  else if (param_2 == 0x80003) {
    lVar2 = func_00271C40(200.0f,param_1,1);
  }
  else if (param_2 == 0x80002) {
    lVar2 = func_00271C40(500.0f,param_1,1);
  }
  else if (param_2 == 0x80001) {
    if ((-1 < (long long)*(char *)(iVar1 + 0x27c) << 0x3e) ||
       (lVar2 = 1, 0.0f < *(float *)(iVar1 + 0x224))) {
      lVar2 = 0;
    }
  }
  else {
    lVar2 = 1;
  }
  return lVar2;
}

/* 0x002B3940, 0x1BC bytes. */
void func_002B3940(u8 *param_1)
{
    vec4 auVar5;
    vec4 auVar6;
    float fVar2;
    float fVar3;
    float fVar4;
    u8 * iVar1;
    u32 uStack_10;
    u32 uStack_8;

  
  if (*(int *)(param_1 + 8) != 0) {
    iVar1 = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));
    VU_LQ(1, &(*(u8 *)PS2_PTR((*(int *)PS2_PTR((*(int *)(param_1 + 8) + 0x14)) + 0x40)))); auVar5 = VF(1);
    VU_LQ(2, &(*(u8 *)PS2_PTR((iVar1 + 0x40)))); auVar6 = VF(2);
    VF(3).x = VF(1).x - VF(2).x; VF(3).y = VF(1).y - VF(2).y; VF(3).z = VF(1).z - VF(2).z; VF(3).w = VF(1).w - VF(2).w;
    auVar5 = VF(3);
    uStack_8 = auVar5.z;
    uStack_10 = auVar5.x;
    sw2e_vu0_qmtc2_f(1, (float)(uStack_10)); auVar5 = VF(1);
    sw2e_vu0_qmtc2_f(2, (float)(uStack_8));
    sw2e_vcallms(0x30);
    auVar5 = VF(1);
    fVar2 = auVar5.x;
    fVar3 = fVar2 - *(float *)(iVar1 + 0x54);
    if (3.1415927f < fVar3) {
      fVar3 = fVar3 - 6.2831855f;
    }
    else if (fVar3 <= -3.1415927f) {
      fVar3 = fVar3 + 6.2831855f;
    }
    if (ABS(fVar3) <= 0.7853982f) {
      fVar4 = *(float *)PS2_PTR((*(int *)(param_1 + 0x14) + 0x24c)) * 0.004363323f;
      if (fVar4 < ABS(fVar3)) {
        if (0.0f <= fVar3) {
          fVar2 = *(float *)(iVar1 + 0x54);
        }
        else {
          fVar4 = -fVar4;
          fVar2 = *(float *)(iVar1 + 0x54);
        }
        fVar2 = fVar2 + fVar4;
        if (3.1415927f < fVar2) {
          fVar2 = fVar2 - 6.2831855f;
        }
        else if (fVar2 <= -3.1415927f) {
          fVar2 = fVar2 + 6.2831855f;
        }
      }
      iVar1 = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));
      *(float *)(iVar1 + 0x238) = fVar2;
      *(u8 *)(iVar1 + 0x27c) = *(u8 *)(iVar1 + 0x27c) & 0xfe;
      *(float *)(iVar1 + 0x54) = fVar2;
    }
  }
  return;
}

/* 0x002D7AD0, 0x190 bytes. */
void func_002D7AD0(u8 *param_1)
{
    vec4 auVar5;
    vec4 auVar6;
    u8 auStack_10[16];
    float fStack_18;
    float fStack_20;
    int iVar1;
    int iVar2;
    u8 * iVar4;
    long long lVar3;

  
  iVar4 = param_1;
  iVar1 = *(int *)(iVar4 + 0x14);
  lVar3 = func_00206C70(param_1);
  if (lVar3 == 0) {
    func_001911D0((float *)(auStack_10),(float *)(iVar4 + 0x30));
    VU_LQ(1, &(auStack_10)); auVar5 = VF(1);
    VU_LQ(2, &(*(u8 *)PS2_PTR((iVar1 + 0x40)))); auVar6 = VF(2);
    VF(3).x = VF(1).x - VF(2).x; VF(3).y = VF(1).y - VF(2).y; VF(3).z = VF(1).z - VF(2).z; VF(3).w = VF(1).w - VF(2).w;
    auVar5 = VF(3);
    fStack_20 = auVar5.x;
    fStack_18 = auVar5.z;
    if ((fStack_20 == 0.0f) && (fStack_18 == 0.0f)) {
      *(u32 *)(iVar4 + 0xbc) = *(u32 *)(iVar4 + 0xbc) & 0xffefffff;
    }
    else {
      sw2e_vu0_qmtc2_f(1, (float)(fStack_20)); auVar5 = VF(1);
      sw2e_vu0_qmtc2_f(2, (float)(fStack_18));
      sw2e_vcallms(0x30);
      auVar5 = VF(1);
      func_002D7230(auVar5.x,param_1,(unsigned char *)PS2_PTR(iVar1));
    }
  }
  else {
    iVar2 = (*(int *)(iVar4 + 0x68) - (*(u32 *)(g_005BA6A0 + 0x0))) / 0x2c;
    lVar3 = 1;
    if (iVar2 == 0x23b) {
      func_002D7230((*(u32 *)(g_00424EE4 + 0x0)),param_1,(unsigned char *)PS2_PTR(iVar1));
    }
    else if (iVar2 == 0x23a) {
      func_002D7230((*(u32 *)(g_00424EE4 + 0x8)),param_1,(unsigned char *)PS2_PTR(iVar1));
    }
    else if (iVar2 == 0x239) {
      lVar3 = func_002D7630(param_1);
    }
    if (lVar3 != 0) {
      *(u32 *)(iVar4 + 0xbc) = *(u32 *)(iVar4 + 0xbc) | 0x400000;
    }
  }
  return;
}

/* 0x003A9B00, 0x98 bytes. */
int func_003A9B00(void)
{
    vec4 auVar4;
    int iVar1;
    int iVar2;
    float uVar3;

  
  iVar1 = func_00362290(1);
  sw2e_vu0_qmtc2_f(1, (float)((float)iVar1)); auVar4 = VF(1);
  VQ = sqrtf(VF(1).x);
  uVar3 = VQ;
  iVar1 = (int)((float)uVar3 * 10.0f);
  if (iVar1 < 1) {
    iVar2 = 0;
  }
  else {
    iVar2 = iVar1;
  }
  if (iVar2 < 0xfa1) {
    if (iVar1 < 1) {
      iVar1 = 0;
    }
  }
  else {
    iVar1 = 4000;
  }
  return iVar1;
}

/* 0x003AD790, 0xB10 bytes. */
void func_003AD790(void)
{
    vec4 auVar17;
    u8 * iStack_20;
    u8 * iStack_30;
    u8 * iStack_40;
    u8 * iVar1;
    int iVar14;
    int iVar15;
    int iVar16;
    int iVar2;
    int iVar3;
    int iVar5;
    long long lVar7;
    long long lVar9;
    unsigned long long uVar10;
    u32 uVar11;
    u32 uVar12;
    u32 uVar13;
    u32 uVar4;
    u32 uVar6;
    float uVar8;

  
  iVar1 = func_0021A630();
  *(u32 *)(iVar1 + 0x1634) = 0;
  iVar16 = PS2_ADDR(iVar1 + 0x13e4);
  iVar15 = 0;
  iStack_20 = iVar1;
  do {
    iVar2 = func_0036B8C0(iVar15);
    iVar14 = 0;
    iStack_30 = iStack_20;
    iStack_40 = iVar1;
    do {
      *(u32 *)(iStack_30 + 0x1bb0) = 0;
      lVar7 = func_003620E0(iVar15,iVar14);
      if (lVar7 == 0x19f) {
        func_0036D130(iVar15,iVar14,0);
      }
      else {
        if (*(int *)(iVar1 + 0x1654) == 0) {
          uVar8 = func_0036B340(iVar15,iVar14);
          func_002F3660(lVar7,uVar8);
        }
        if (iVar15 == 0) {
          iVar3 = func_00362320(0);
          if (iVar14 == iVar3) {
            uVar4 = func_003DCBB0(0);
          }
          else {
            iVar3 = func_00362320(1);
            if (iVar14 == iVar3) {
              uVar4 = func_003DCBB0(1);
            }
            else {
              uVar4 = func_002F34E0(lVar7);
            }
          }
        }
        else {
          uVar4 = func_002F34E0(lVar7);
        }
        if (iVar15 == 0) {
          if (iVar14 == iVar2) {
            lVar9 = func_0036B940(0,iVar2);
            if (lVar9 == 0) {
              iVar3 = *(int *)(iVar1 + iVar2 * 4 + 0x17e0) + *(int *)(iVar1 + 0x1aec);
              if (iVar3 < 1) {
                iVar5 = 0;
              }
              else {
                iVar5 = iVar3;
              }
              if (iVar5 < 0x10000) {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
              }
              else {
                iVar5 = 0xffff;
              }
              if ((int)(uVar4 + iVar5) < 1) {
                iVar5 = 0;
              }
              else {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
                if (iVar5 < 0x10000) {
                  if (iVar3 < 1) {
                    iVar5 = 0;
                  }
                  else {
                    iVar5 = iVar3;
                  }
                }
                else {
                  iVar5 = 0xffff;
                }
                iVar5 = uVar4 + iVar5;
              }
              if (iVar5 < 100000) {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
                if (iVar5 < 0x10000) {
                  if (iVar3 < 1) {
                    iVar5 = 0;
                  }
                  else {
                    iVar5 = iVar3;
                  }
                }
                else {
                  iVar5 = 0xffff;
                }
                if ((int)(uVar4 + iVar5) < 1) {
                  uVar13 = 0;
                }
                else {
                  if (iVar3 < 1) {
                    iVar5 = 0;
                  }
                  else {
                    iVar5 = iVar3;
                  }
                  if (iVar5 < 0x10000) {
                    if (iVar3 < 1) {
                      iVar3 = 0;
                    }
                  }
                  else {
                    iVar3 = 0xffff;
                  }
                  uVar13 = uVar4 + iVar3;
                }
              }
              else {
                uVar13 = 99999;
              }
            }
            else if (*(int *)(iVar1 + 0x1664) == 0) {
              sw2e_vu0_qmtc2_f(1, (float)((float)*(int *)(iVar1 + 0x1af0))); auVar17 = VF(1);
              VQ = sqrtf(VF(1).x);
              uVar8 = VQ;
              uVar13 = uVar4 + (int)((float)uVar8 * 10.0f);
            }
            else {
              sw2e_vu0_qmtc2_f(1, (float)((float)*(int *)(iVar1 + 0x1af0))); auVar17 = VF(1);
              VQ = sqrtf(VF(1).x);
              uVar8 = VQ;
              uVar13 = uVar4 + (int)((float)uVar8 * 5.0f);
            }
          }
          else {
            iVar3 = *(int *)(iStack_40 + 0x17e0) + *(int *)(iVar1 + 0x1aec);
            if (iVar3 < 1) {
              iVar5 = 0;
            }
            else {
              iVar5 = iVar3;
            }
            if (iVar5 < 0x10000) {
              if (iVar3 < 1) {
                iVar5 = 0;
              }
              else {
                iVar5 = iVar3;
              }
            }
            else {
              iVar5 = 0xffff;
            }
            if ((int)(uVar4 + iVar5) < 1) {
              iVar5 = 0;
            }
            else {
              if (iVar3 < 1) {
                iVar5 = 0;
              }
              else {
                iVar5 = iVar3;
              }
              if (iVar5 < 0x10000) {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
              }
              else {
                iVar5 = 0xffff;
              }
              iVar5 = uVar4 + iVar5;
            }
            if (iVar5 < 100000) {
              if (iVar3 < 1) {
                iVar5 = 0;
              }
              else {
                iVar5 = iVar3;
              }
              if (iVar5 < 0x10000) {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
              }
              else {
                iVar5 = 0xffff;
              }
              if ((int)(uVar4 + iVar5) < 1) {
                uVar13 = 0;
              }
              else {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
                if (iVar5 < 0x10000) {
                  if (iVar3 < 1) {
                    iVar3 = 0;
                  }
                }
                else {
                  iVar3 = 0xffff;
                }
                uVar13 = uVar4 + iVar3;
              }
            }
            else {
              uVar13 = 99999;
            }
          }
        }
        else if (iVar14 == iVar2) {
          lVar9 = func_0036B940(1,iVar2);
          if (lVar9 == 0) {
            if (*(int *)(iVar1 + 0x1664) == 0) {
              sw2e_vu0_qmtc2_f(1, (float)((float)*(int *)(iVar1 + 0x1af0))); auVar17 = VF(1);
              VQ = sqrtf(VF(1).x);
              uVar8 = VQ;
              uVar13 = uVar4 + (int)((float)uVar8 * 10.0f);
            }
            else {
              sw2e_vu0_qmtc2_f(1, (float)((float)*(int *)(iVar1 + 0x1af0))); auVar17 = VF(1);
              VQ = sqrtf(VF(1).x);
              uVar8 = VQ;
              uVar13 = uVar4 + (int)((float)uVar8 * 5.0f);
            }
          }
          else {
            iVar3 = *(int *)(iVar1 + 0x1800) + *(int *)(iVar1 + 0x1aec);
            if (iVar3 < 1) {
              iVar5 = 0;
            }
            else {
              iVar5 = iVar3;
            }
            if (iVar5 < 0x10000) {
              if (iVar3 < 1) {
                iVar5 = 0;
              }
              else {
                iVar5 = iVar3;
              }
            }
            else {
              iVar5 = 0xffff;
            }
            if ((int)(uVar4 + iVar5) < 1) {
              iVar5 = 0;
            }
            else {
              if (iVar3 < 1) {
                iVar5 = 0;
              }
              else {
                iVar5 = iVar3;
              }
              if (iVar5 < 0x10000) {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
              }
              else {
                iVar5 = 0xffff;
              }
              iVar5 = uVar4 + iVar5;
            }
            if (iVar5 < 100000) {
              if (iVar3 < 1) {
                iVar5 = 0;
              }
              else {
                iVar5 = iVar3;
              }
              if (iVar5 < 0x10000) {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
              }
              else {
                iVar5 = 0xffff;
              }
              if ((int)(uVar4 + iVar5) < 1) {
                uVar13 = 0;
              }
              else {
                if (iVar3 < 1) {
                  iVar5 = 0;
                }
                else {
                  iVar5 = iVar3;
                }
                if (iVar5 < 0x10000) {
                  if (iVar3 < 1) {
                    iVar3 = 0;
                  }
                }
                else {
                  iVar3 = 0xffff;
                }
                uVar13 = uVar4 + iVar3;
              }
            }
            else {
              uVar13 = 99999;
            }
          }
        }
        else if (*(int *)(iVar1 + 0x1664) == 0) {
          sw2e_vu0_qmtc2_f(1, (float)((float)*(int *)(iVar1 + 0x1af0))); auVar17 = VF(1);
          VQ = sqrtf(VF(1).x);
          uVar8 = VQ;
          uVar13 = uVar4 + (int)((float)uVar8 * 10.0f);
        }
        else {
          sw2e_vu0_qmtc2_f(1, (float)((float)*(int *)(iVar1 + 0x1af0))); auVar17 = VF(1);
          VQ = sqrtf(VF(1).x);
          uVar8 = VQ;
          uVar13 = uVar4 + (int)((float)uVar8 * 5.0f);
        }
        uVar6 = uVar13;
        if ((int)uVar13 < 1) {
          uVar6 = 0;
        }
        if ((int)uVar6 < 100000) {
          if ((int)uVar13 < 1) {
            uVar13 = 0;
          }
        }
        else {
          uVar13 = 99999;
        }
        uVar6 = 0;
        uVar11 = 0;
        do {
          if ((*(u32 *)((g_00428348 + 0x0) + (uVar11 & 0xff) * 4) <= uVar13) &&
             (uVar13 < *(u32 *)((g_00428348 + 0x0) + (uVar11 + 1 & 0xff) * 4))) {
            uVar6 = uVar11 & 0xff;
            break;
          }
          uVar11 = uVar11 + 1;
        } while ((int)uVar11 < 0x13);
        if (0x12 < (int)uVar11) {
          uVar6 = 0x13;
        }
        uVar11 = 0;
        uVar12 = 0;
        do {
          if ((*(u32 *)((g_00428348 + 0x0) + (uVar12 & 0xff) * 4) <= uVar4) &&
             (uVar4 < *(u32 *)((g_00428348 + 0x0) + (uVar12 + 1 & 0xff) * 4))) {
            uVar11 = uVar12 & 0xff;
            break;
          }
          uVar12 = uVar12 + 1;
        } while ((int)uVar12 < 0x13);
        if (0x12 < (int)uVar12) {
          uVar11 = 0x13;
        }
        if (uVar6 != uVar11) {
          lVar9 = func_003637D0(iVar15,iVar14);
          if (lVar9 == 0) {
            if (iVar15 == 0) {
              if (iVar14 == iVar2) {
                lVar9 = func_0036B940(0,iVar2);
                if (lVar9 == 0) {
                  iVar3 = iVar16 + *(int *)(iVar1 + 0x1634) * 8;
                  *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x208) = 0;
                  *(int *)((u8 *)PS2_PTR(iVar3) + 0x20c) = iVar14;
                  *(int *)(iVar1 + 0x1634) = *(int *)(iVar1 + 0x1634) + 1;
                }
              }
              else {
                iVar3 = iVar16 + *(int *)(iVar1 + 0x1634) * 8;
                *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x208) = 0;
                *(int *)((u8 *)PS2_PTR(iVar3) + 0x20c) = iVar14;
                *(int *)(iVar1 + 0x1634) = *(int *)(iVar1 + 0x1634) + 1;
              }
            }
            else if (((iVar15 == 1) && (iVar14 == iVar2)) &&
                    (lVar9 = func_0036B940(1,iVar2), lVar9 != 0)) {
              iVar3 = iVar16 + *(int *)(iVar1 + 0x1634) * 8;
              *(u32 *)((u8 *)PS2_PTR(iVar3) + 0x208) = 1;
              *(int *)((u8 *)PS2_PTR(iVar3) + 0x20c) = iVar14;
              *(int *)(iVar1 + 0x1634) = *(int *)(iVar1 + 0x1634) + 1;
            }
          }
          *(u32 *)(iStack_30 + 0x1bb0) = 1;
          lVar9 = func_003637D0(iVar15,iVar14);
          if (lVar9 != 0) {
            uVar8 = func_00363690(iVar15,iVar14);
            uVar10 = func_003DCBE0(uVar8);
            func_002F3960(lVar7,uVar10);
            uVar10 = func_003DCC10(uVar8);
            func_002F4BB0(lVar7,uVar10);
            uVar10 = func_003DCC40(uVar8);
            func_002F4D40(lVar7,uVar10);
            uVar10 = func_003DCC70(uVar8);
            func_002F4ED0(lVar7,uVar10);
            uVar10 = func_003DCCA0(uVar8);
            func_002F5060(lVar7,uVar10);
            uVar10 = func_003DCCD0(uVar8);
            func_002F51F0(lVar7,uVar10);
            uVar10 = func_003DCD00(uVar8);
            func_002F5380(lVar7,uVar10);
            uVar8 = func_003DCD30(uVar8);
            func_002F5510(lVar7,uVar8);
          }
          iVar3 = 0;
          if (0 < (int)(uVar6 - uVar11)) {
            do {
              func_0019C170(lVar7,uVar11 + iVar3 + 1 & 0xff,1);
              iVar3 = iVar3 + 1;
            } while (iVar3 < (int)(uVar6 - uVar11));
          }
        }
        func_002F3440(lVar7,uVar13);
        func_0036D130(iVar15,iVar14,uVar13 - uVar4);
      }
      iVar14 = iVar14 + 1;
      iStack_30 = iStack_30 + 4;
      iStack_40 = iStack_40 + 4;
    } while (iVar14 < 8);
    iVar15 = iVar15 + 1;
    iStack_20 = iStack_20 + 0x20;
    if (1 < iVar15) {
      return;
    }
  } while( true );
}
