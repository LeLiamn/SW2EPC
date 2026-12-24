/*
 * gen21_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

extern u8 g_00730564[0x18];
extern u8 g_00730568[0x18];
extern u8 g_0073056C[0x18];
extern u8 g_0074B7F8[0x18];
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
extern u8 g_00799A20[0x18];
extern u8 g_007A2034[0x18];
extern u8 g_007A2174[0x18];
extern u8 g_007A2188[0x18];
extern u8 g_007B4E60[0x18];
extern u8 g_007B9E74[0x18];
extern u8 g_007B9E84[0x18];
extern u8 g_007B9ED0[0x18];
extern u8 g_007BA7F0[0x18];
extern u8 g_007BA7FC[0x18];
extern u8 g_007BBC80[0x18];
extern u8 g_007BBE80[0x18];
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002D8730   /* the original callers here see it this way */
void func_002D8730(unsigned char *, int, char *);
#endif
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original callers set the floats up in the callee's real order (same registers). */
#define SW2E_OWN_PROTO_func_001ABCE0
void func_001ABCE0(unsigned char *, int, float *, const unsigned int *, float, float, int, int);
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(p, id, pos, rgba, f1, f2, a, b)
#else
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(f1, f2, p, id, pos, rgba, a, b)
#endif
#include "sw2e_protos.h"
#ifdef SW2E_PC
#define SV_BUF(b) PS2_ADDR(b)
#else
#define SV_BUF(b) (b)
#endif

#define true 1
#define false 0

extern u8 g_00100001[0x6];
extern u8 g_00400870[0x4];
extern u8 g_00406940[0x2C];
extern u8 g_0040C3F0[0x8];
extern u8 g_0040C920[0x400];
extern u8 g_0040CBC0[0x400];
extern u8 g_0040CC00[0x400];
extern u8 g_0040CDAE[0x4];
extern u8 g_0040CFF0[0x28];
extern u8 g_0040D270[0x400];
extern u8 g_0040D2E0[0x4];
extern u8 g_0040D510[0xAC];
extern u8 g_0040D6F0[0x4];
extern u8 g_0040D874[0x4];
extern u8 g_0040D88C[0x4];
extern u8 g_0040D960[0x4];
extern u8 g_0040E720[0x24];
extern u8 g_0040E940[0x28];
extern u8 g_00410AC0[0x8];
extern u8 g_00410D10[0xC];
extern u8 g_00411160[0x38];
extern u8 g_004111E0[0x38];
extern u8 g_00411220[0x3C];
extern u8 g_004112A0[0x24];
extern u8 g_00411444[0x4];
extern u8 g_004114B0[0x4];
extern u8 g_004114B4[0x4];
extern u8 g_004114B8[0x4];
extern u8 g_004114C0[0x4];
extern u8 g_004114C4[0x4];
extern u8 g_004114C8[0x4];
extern u8 g_004114CC[0x4];
extern u8 g_004114D0[0x4];
extern u8 g_004114D4[0x4];
extern u8 g_004114D8[0xC];
extern u8 g_00411820[0x40];
extern u8 g_00411880[0x4];
extern u8 g_00411890[0x10];
extern u8 g_00411980[0x28];
extern u8 g_004119B0[0x4];
extern u8 g_00411B40[0x4];
extern u8 g_00411B44[0x4];
extern u8 g_00411B48[0x4];
extern u8 g_00411B4C[0x4];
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
extern u8 g_00412470[0x4];
extern u8 g_00412490[0x400];
extern u8 g_00412560[0x38];
extern u8 g_004125E0[0x40];
extern u8 g_00412620[0x38];
extern u8 g_004126A0[0x14];
extern u8 g_004126C0[0x14];
extern u8 g_00412C60[0x4];
extern u8 g_00414DF0[0x4];
extern u8 g_00414E70[0x400];
extern u8 g_00416370[0x400];
extern u8 g_00417330[0xF4];
extern u8 g_00417468[0xC];
extern u8 g_00417480[0x4];
extern u8 g_00417650[0x4];
extern u8 g_00417670[0x400];
extern u8 g_00418AE0[0x84];
extern u8 g_0041C140[0x4];
extern u8 g_0041C144[0x4];
extern u8 g_0041C148[0x4];
extern u8 g_0041C14C[0x4];
extern u8 g_0041C150[0x4];
extern u8 g_0041C160[0x20];
extern u8 g_0041C400[0x10];
extern u8 g_0041CF00[0x4];
extern u8 g_0041D008[0xC];
extern u8 g_0041D060[0xF4];
extern u8 g_0041D1A0[0x150];
extern u8 g_00424EF0[0x24];
extern u8 g_004251E0[0x14];
extern u8 g_004251F0[0x1];
extern u8 g_00425EB0[];
extern u8 g_00426070[0x4];
extern u8 g_00426230[0x4];
extern u8 g_00428138[0x4];
extern u8 g_004281BD[0x4];
extern u8 g_00428B78[0x5];
extern u8 g_00428B7A[0x4];
extern u8 g_004299B0[0x1C];
extern u8 g_0042A290[0x58];
extern u8 g_0042A2E0[0x400];
extern u8 g_0042A2E4[0x4];
extern u8 g_0042A340[0x4];
extern u8 g_0042D3E0[0x400];
extern u8 g_0042DC10[0x400];
extern u8 g_0042F6B0[0x400];
extern u8 g_0042F880[0x4];
extern u8 g_0042F910[0x400];
extern u8 g_0043C120[0x400];
extern u8 g_0043C128[0x4];
extern u8 g_0043C12C[0x4];
extern u8 g_0043C138[0x4];
extern u8 g_0043C148[0x4];
extern u8 g_0043C150[0x4];
extern u8 g_0043C16C[0x4];
extern u8 g_0043C170[0x4];
extern u8 g_0043C174[0x4];
extern u8 g_0043C178[0x4];
extern u8 g_0043C18C[0x4];
extern u8 g_0043C194[0x4];
extern u8 g_0043C19C[0x4];
extern u8 g_0043C1A0[0x4];
extern u8 g_0043C1C4[0x4];
extern u8 g_0043C1E0[0x4];
extern u8 g_0043C1E4[0x4];
extern u8 g_0043C1F0[0x4];
extern u8 g_0043C200[0x4];
extern u8 g_0043C224[0x4];
extern u8 g_0043C228[0x4];
extern u8 g_0043C244[0x4];
extern u8 g_0043C24C[0x4];
extern u8 g_0043C254[0x4];
extern u8 g_0043C258[0x4];
extern u8 g_0043C27C[0x4];
extern u8 g_0043C3A4[0x4];
extern u8 g_0043C478[0x4];
extern u8 g_0043C480[0x4];
extern u8 g_0043C524[0x4];
extern u8 g_0043C534[0x4];
extern u8 g_0043C578[0x4];
extern u8 g_0043C5A8[0x4];
extern u8 g_0043C5EC[0x4];
extern u8 g_0043C5F0[0x4];
extern u8 g_0043C6DC[0x4];
extern u8 g_0043C6E0[0x4];
extern u8 g_0043C780[0x4];
extern u8 g_0043C784[0x4];
extern u8 g_0043C78C[0x4];
extern u8 g_0043C790[0x4];
extern u8 g_0043C7BC[0x4];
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
extern u8 g_0043F9A0[0x400];
extern u8 g_0043FDB0[0x10];
extern u8 g_0043FE40[0x4];
extern u8 g_0043FE50[0x4];
extern u8 g_0043FE5C[0x400];
extern u8 g_0043FE60[0x4];
extern u8 g_00440638[0x6C];
extern u8 g_00440650[0x1C];
extern u8 g_00440670[0x34];
extern const struct { int x, y; } g_004406D0[];
extern const struct { int x, y; } g_00440710[];
extern u8 g_00440750[0x8];
extern u8 g_00440810[0x4];
extern u8 g_00440950[0x10];
extern u8 g_004417C0[0x10];
extern u8 g_00441D44[0x6];
extern u8 g_00441F60[0x4];
extern u8 g_00441F68[0x14];
extern u8 g_00441F80[0x1C];
extern u8 g_00441FA0[0x34];
extern u8 g_00442030[0xC];
extern u8 g_004420B0[0x400];
extern u8 g_00442370[0x4];
extern u8 g_00442BF0[0x4];
extern u8 g_00442D20[0x400];
extern u8 g_00442D40[0x4];
extern u8 g_00442D60[0x4];
extern u8 g_00447A30[0x10];
extern u8 g_00447B30[0x400];
extern u8 g_004483A0[0x68];
extern u8 g_00448410[0x17];
extern u8 g_004484C0[0x4];
extern u8 g_004562F8[0x4];
extern u8 g_00457B10[0x4];
extern u8 g_00459450[0x4];
extern u8 g_004595F0[0x6];
extern u8 g_00459600[0x400];
extern u8 g_00459720[0xE];
extern u8 g_004599F0[0x400];
extern u8 g_00459B40[0xC8];
extern u8 g_00459B60[0x8];
extern u8 g_00459F20[0x8];
extern u8 g_0045A660[0x4];
extern u8 g_0045A930[0x8];
extern u8 g_0045B6B8[0x1C];
extern u8 g_0045C4A8[0xC];
extern u8 g_0045CDA8[0x4];
extern u8 g_0045CDB8[0x4];
extern u8 g_0045CEC7[0x4];
extern u8 g_0045CFF0[0x10];
extern u8 g_0045D1F0[0x4];
extern u8 g_0045D2C0[0x4];
extern u8 g_0045D3E0[0x4];
extern u8 g_0045D488[0x4];
extern int g_0045D494, g_0045D498, g_0045D49C;   /* (small data, see scene_pre_battle.c) */
extern u8 g_0045D4A0[0x4];
extern int g_0045D5EC;                   /* the data kind shown by the save manager's texts */
extern u8 g_0045D610[0x4];
extern u8 g_0045D6EC[0x4];
extern u8 g_0045D730[0x4];
extern u8 g_0045D73C[0x4];
extern u8 g_0045D7FC[0x4];
extern u8 g_0045D898[0x4];
extern u8 g_0050074C[0xA2];
extern u8 g_0056CCA0[0x10];
extern u8 g_0056CCA4[0x29];
extern u8 g_0056CCB4[0x18];
extern u8 g_0056CCC8[0x4];
extern u8 g_00574DE0[0x10];
extern u8 g_00574E70[0x10];
extern u8 g_005754A0[0x10];
extern u8 g_005755A8[0x1];
extern u8 g_005B4BC0[0x10];
extern u8 g_005B4D80[0x68];
extern u8 g_005B4FC0[0x68];
extern u8 g_005B5030[0x1];
extern u8 g_005BA690[0x10];
extern u8 g_005BA694[];
extern u8 g_005BA6A0[];
extern u8 g_005BA6A4[0x4];
extern u8 g_005BA7C4[0x8];
extern u8 g_005BBF18[0x4];
extern u8 g_005BBF1C[0x4];
extern u8 g_005BC024[0x44];
extern u8 g_005BC03C[0x28];
extern u8 g_005BC3A0[0x5];
extern u8 g_005BD724[0x4];
extern u8 g_005BD734[0x8];
extern u8 g_005BD740[0x4];
extern u8 g_00669D60[0x10];
extern u8 g_00669D81[];
extern u8 g_00669DB0[0x28];
extern u8 g_00669DB2[0x2];
extern u8 g_00669DB8[0x20];
extern u8 g_00669F60[0x40];
extern u8 g_00669F6C[0x4];
extern u8 g_00669F70[0x2C];
extern u8 g_00669F84[0x4];
extern u8 g_00669F98[0x4];
extern int g_00669F9C[];
extern int g_00669FA0[];
extern u8 g_00669FA4[0x4];
extern u8 g_00669FB3[];
extern u8 g_0068F0F0[0x18];
extern u8 g_0068F0F8[0x8];
extern u8 g_00692DA0[0x11];
extern u8 g_00693380[0x14];
extern u8 g_00693388[0x4];
extern u8 g_006934B9[0x1];
extern u8 g_00693703[0x4];
extern u8 g_0069382B[0x1];
extern u8 g_0069395E[0x1];
extern u8 g_00693968[0x1];
extern u8 g_00693970[];
extern u8 g_00693988[0x4];
extern u8 g_0069398C[0x4];
extern u8 g_006939A8[0x4];
extern u8 g_006939AC[0x4];
extern u8 g_006939EA[0x4];
extern u8 g_006939EC[0x4];
extern u8 g_006939EE[0x4];
extern u8 g_006939F0[0x4];
extern u8 g_006939F4[0x4];
extern u8 g_00693A78[0x4];
extern u8 g_006A1D49[0xB];
extern u8 g_006A1D58[];
extern u8 g_006A1DA4[0x4];
extern u8 g_006A1DBC[0x4];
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
extern u8 g_006A3D30[0x10];
extern u8 g_006A95B0[0x10];
extern u8 g_006AA578[0x8];
extern u8 g_006AA57C[0x4];
extern u8 g_006AA598[0x4];
extern u8 g_006AA5D0[0x4];
extern u8 g_006AA5E0[0x4];
extern u8 g_0072D470[0x4];
extern u8 g_00730560[0x10];
extern u8 g_00730730[0x4];
extern u8 g_00730734[0x4];
extern u8 g_00730738[0x4];
extern u8 g_0073073C[0x4];
extern u8 g_00730740[0x4];
extern u8 g_00730744[0x4];
extern u8 g_00730748[0x4];
extern u8 g_0073074C[0x4];
extern u8 g_00730790[0x4];
extern u8 g_00730794[0x4];
extern u8 g_00730A84[0x4];
extern u8 g_00730DE0[0x4];
extern u8 g_00730DE4[0x4];
extern u8 g_00730DE8[0x4];
extern u8 g_00730DF0[0x4];
extern u8 g_00730DF4[0x4];
extern u8 g_00730DF8[0x4];
extern u8 g_00730DFC[0x4];
extern u8 g_00730E14[0x4];
extern u8 g_00731370[0x4];
extern u8 g_00731390[0x4];
extern u8 g_007315A0[0x40];
extern u8 g_007315C0[0x4];
extern u8 g_007315D0[0x10];
extern u8 g_00732220[0x10];
extern u8 g_00732370[0x4];
extern u8 g_00732380[0x4];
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
extern u8 g_007325EC[0x4];
extern u8 g_007325F0[0x4];
extern u8 g_007325F4[0x4];
extern u8 g_007325F8[0x4];
extern u8 g_007325FC[0x4];
extern u8 g_00732600[0x4];
extern u8 g_00732604[0x4];
extern u8 g_00732608[0x4];
extern u8 g_0073260C[0x4];
extern u8 g_0073260D[0x4];
extern u8 g_0073260E[0x4];
extern u8 g_0073260F[0x4];
extern u8 g_00732610[0x4];
extern u8 g_00732611[0x4];
extern u8 g_00732612[0x4];
extern u8 g_00732670[];
extern u8 g_00732674[0x4];
extern u8 g_00732CB8[0x4];
extern u8 g_00732DC0[0x8];
extern u8 g_00733408[0x4];
extern u8 g_0073C480[0x4];
extern u8 g_0073C790[0x4];
extern u8 g_0073D6C0[0x40];
extern u8 g_0073D6F0[0x10];
extern u8 g_0073DA10[0x18];
extern u8 g_0073DA20[0x10];
extern u8 g_0073DC60[0x4];
extern u8 g_0073DC64[0x4];
extern u8 g_0073DC68[0x50];
extern u8 g_0073DC6C[0x4];
extern u8 g_0073DC70[0x4];
extern u8 g_0073DC74[0x4];
extern u8 g_0073DC78[0x4];
extern u8 g_0073DC7C[0x4];
extern u8 g_0073DC80[0x4];
extern u8 g_0073DC84[0x4];
extern u8 g_0073DC88[0x4];
extern u8 g_0073DC98[];
extern u8 g_0073DC99[0x4];
extern u8 g_0073DC9A[0x4];
extern u8 g_0073DC9B[0x4];
extern u8 g_0073DC9C[0x4];
extern u8 g_0073DC9D[0x4];
extern u8 g_0073DC9E[0x4];
extern u8 g_0073DCA0[0x4];
extern u8 g_0073DCA1[0x4];
extern u8 g_0073DCA2[0x4];
extern u8 g_0073DCA3[0x4];
extern u8 g_0073DCB0[0x10];
extern u8 g_0073DEF8[0x8];
extern u8 g_0073DF04[0x4];
extern u8 g_0073DF28[];
extern u8 g_0073DF30[0x4];
extern u8 g_0073DF33[0x1];
extern u8 g_0073E020[0x4];
extern u8 g_0073E030[0x10];
extern u8 g_0073E0C0[0x4];
extern u8 g_0073E0C4[0x4];
extern u8 g_0073E0C8[0x4];
extern u8 g_0073E0CC[0x4];
extern u8 g_0073E1F0[0x4];
extern u8 g_0073F350[0x10];
extern u8 g_0074A0A0[0x4];
extern u8 g_0074A0A4[0x4];
extern u8 g_0074A0A8[0x4];
extern u8 g_0074A0AC[0x4];
extern u8 g_0074A0B0[0x4];
extern u8 g_0074A0B4[0x4];
extern u8 g_0074A140[0x4];
extern u8 g_0074A148[0x4];
extern u8 g_0074A14C[0x4];
extern u8 g_0074A150[0x4];
extern u8 g_0074B824[0x10];
extern u8 g_0074B828[0x4];
extern u8 g_00752940[0x8];
extern u8 g_0075294C[0x4];
extern u8 g_0076EC60[0x40];
extern u8 g_0076F3A0[0x28];
extern u8 g_0076F3A4[0x24];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F3D4[0x4];
extern u8 g_0076F3D5[0x2];
extern u8 g_0076F62F[0x1];
extern u8 g_0076F634[0x4];
extern u8 g_0076F650[0x4];
extern u8 g_0076F651[0x4];
extern u8 g_0076F652[0x4];
extern u8 g_0076F653[0x4];
extern u8 g_0076F654[0x4];
extern u8 g_0076F655[0x4];
extern u8 g_0076F656[0x4];
extern u8 g_0076F657[0x4];
extern u8 g_0076F690[0x4];
extern u8 g_0076F691[0x4];
extern u8 g_0076F692[0x4];
extern u8 g_0076F693[0x4];
extern u8 g_0076F694[0x4];
extern u8 g_0076F695[0x4];
extern u8 g_0076F696[0x4];
extern u8 g_0076F697[0x4];
extern u8 g_0076F698[0x4];
extern u8 g_0076F699[0x4];
extern u8 g_0076F6FA[0x4];
extern u8 g_0076F6FB[0x4];
extern u8 g_0076F6FC[0x4];
extern u8 g_0076F6FD[0x4];
extern u8 g_0076F6FE[0x4];
extern u8 g_0076F6FF[0x4];
extern u8 g_0076F700[0x4];
extern u8 g_0076F701[0x4];
extern u8 g_0076F702[0x4];
extern u8 g_0076F703[0x4];
extern u8 g_0076F704[0x4];
extern u8 g_0076F705[0x4];
extern u8 g_0076F706[0x4];
extern u8 g_0076F787[0x4];
extern u8 g_0076F790[0x2C];
extern u8 g_0076F8C0[0x4];
extern u8 g_00772674[];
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
extern u8 g_007732B0[0x10];
extern u8 g_00773340[0x4];
extern u8 g_00773418[0x4];
extern u8 g_00773440[0x4];
extern u8 g_00773444[0x4];
extern u8 g_00773448[0x4];
extern u8 g_0077344C[0x4];
extern u8 g_00773450[0x4];
extern u8 g_00773454[0x4];
extern u8 g_00777140[0x10];
extern u8 g_0077A700[0x10];
extern u8 g_0077BE70[0x10];
extern u8 g_0077BE80[0x6C];
extern u8 g_0077BEF0[0x4];
extern u8 g_0077BEF4[0x4];
extern u8 g_0077C040[0x10];
extern u8 g_0077CEA0[0xD0];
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
extern u8 g_00799A6C[0x4];
extern u8 g_00799A70[0x7C];
extern u8 g_00799A7C[0x74];
extern u8 g_00799A80[0x70];
extern u8 g_0079FE10[0x10];
extern u8 g_007A05A0[0x10];
extern u8 g_007A1C10[0x18];
extern u8 g_007A1E30[0x8];
extern u8 g_007A219B[0x1];
extern u32 g_007A22B8[], g_007A22BC[];  /* a frame count and whether it still counts */
extern u8 g_007B5E20[0x30];
extern u8 g_007B95E0[0x18];
extern u8 g_007B95E8[0x18];
extern u8 g_007B9620[0x10];
extern u8 g_007B98A4[];
extern u8 g_007B98B0[0xD2];
extern u8 g_007B9E58[0x10];
extern u8 g_007B9E5D[0x4];
extern u8 g_007B9E70[0xC8];
extern u8 g_007B9F30[0x10];
extern u8 g_007BA7F8[0xC];
extern u8 g_007BA850[0xD];
extern u8 g_007BA8B0[0x78];
extern u8 g_007BA8BC[0x4];
extern u8 g_007BAA64[0x4];
extern u8 g_007BAC08[0x6];
extern u8 g_007BAC40[0x10];
extern u8 g_007BACB4[0x14];
extern u8 g_007BACB8[0x8];
extern u8 g_007BACC4[0x12C];
extern u8 g_007BADC8[0x28];
extern u8 g_007BAE22[0x4];
extern u8 g_007BAE74[0x1C];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045CDA4;   /* (small data) */
extern int g_0045CDAC;   /* (small data) */
extern int g_0045CDBC;   /* (small data) */
extern int g_0045CE20;   /* (small data) */
extern int g_0045CE24;   /* (small data) */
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
extern short g_0045CF2C;   /* (small data) */
extern short g_0045CF2E;   /* (small data) */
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
extern int g_0045D32C;   /* (small data) */
extern int g_0045D374;   /* (small data) */
extern int g_0045D378;   /* (small data) */
extern int g_0045D38C;   /* (small data) */
extern int g_0045D390;   /* (small data) */
extern int g_0045D394;   /* (small data) */
extern int g_0045D398;   /* (small data) */
extern int g_0045D3D0;   /* (small data) */
extern int g_0045D400;   /* (small data) */
extern int g_0045D404;   /* (small data) */
extern int g_0045D40C;   /* (small data) */
extern int g_0045D410;   /* (small data) */
extern int g_0045D424;   /* (small data) */
extern int g_0045D428;   /* (small data) */
extern int g_0045D42C;   /* (small data) */
extern int g_0045D430;   /* (small data) */
extern int g_0045D434;   /* (small data) */
extern int g_0045D460;   /* (small data) */
extern int g_0045D464;   /* (small data) */
extern int g_0045D470;   /* (small data) */
extern int g_0045D48C;   /* (small data) */
extern int g_0045D490;   /* (small data) */
extern int g_0045D4A4;   /* (small data) */
extern int g_0045D4A8;   /* (small data) */
extern float g_0045D4D0;   /* (small data) */
extern int g_0045D4E4;   /* (small data) */
extern int g_0045D540;   /* (small data) */
extern int g_0045D544;   /* (small data) */
extern int g_0045D548;   /* (small data) */
extern int g_0045D54C;   /* (small data) */
extern int g_0045D558;   /* (small data) */
extern int g_0045D55C;   /* (small data) */
extern int g_0045D564;   /* (small data) */
extern int g_0045D570;   /* (small data) */
extern int g_0045D5C4;   /* (small data) */
extern int g_0045D5CC;   /* (small data) */
extern int g_0045D5D0;   /* (small data) */
extern int g_0045D5D4;   /* (small data) */
extern int g_0045D5E4;   /* (small data) */
extern int g_0045D5E8;   /* (small data) */
extern int g_0045D5FC;   /* (small data) */
extern int g_0045D600;   /* (small data) */
extern int g_0045D60C;   /* (small data) */
extern int g_0045D620;   /* (small data) */
extern int g_0045D6F8;   /* (small data) */
extern int g_0045D718;   /* (small data) */
extern int g_0045D7C0;   /* (small data) */
extern int g_0045D7D4;   /* (small data) */
extern int g_0045D7D8;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
extern int g_0045D838;   /* (small data) */
#define g_700000C0 (*(int *)PS2_PTR(0x700000C0))   /* (scratchpad) */
#define g_700000C4 (*(int *)PS2_PTR(0x700000C4))   /* (scratchpad) */
#define g_700000C8 (*(int *)PS2_PTR(0x700000C8))   /* (scratchpad) */
#define g_700000CC (*(int *)PS2_PTR(0x700000CC))   /* (scratchpad) */
#define g_70000130 (*(int *)PS2_PTR(0x70000130))   /* (scratchpad) */
#define g_70000134 (*(int *)PS2_PTR(0x70000134))   /* (scratchpad) */
#define g_70000138 (*(int *)PS2_PTR(0x70000138))   /* (scratchpad) */
#define g_7000013C (*(int *)PS2_PTR(0x7000013C))   /* (scratchpad) */
#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
#define g_70000158 (*(int *)PS2_PTR(0x70000158))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */
#define g_70000160 (*(int *)PS2_PTR(0x70000160))   /* (scratchpad) */
#define g_70000164 (*(int *)PS2_PTR(0x70000164))   /* (scratchpad) */
#define g_700001D0 (*(int *)PS2_PTR(0x700001D0))   /* (scratchpad) */
#define g_700001D4 (*(int *)PS2_PTR(0x700001D4))   /* (scratchpad) */
#define g_700001D8 (*(int *)PS2_PTR(0x700001D8))   /* (scratchpad) */
#define g_700001DC (*(int *)PS2_PTR(0x700001DC))   /* (scratchpad) */
#define g_700001E0 (*(int *)PS2_PTR(0x700001E0))   /* (scratchpad) */
#define g_70000708 (*(int *)PS2_PTR(0x70000708))   /* (scratchpad) */
#define g_70000709 (*(u8 *)PS2_PTR(0x70000709))   /* (scratchpad) */
#define g_70000710 (*(int *)PS2_PTR(0x70000710))   /* (scratchpad) */
#define g_70000714 (*(int *)PS2_PTR(0x70000714))   /* (scratchpad) */
#define g_70000718 (*(int *)PS2_PTR(0x70000718))   /* (scratchpad) */
#define g_7000071C (*(int *)PS2_PTR(0x7000071C))   /* (scratchpad) */
#define g_700007F0 (*(int *)PS2_PTR(0x700007F0))   /* (scratchpad) */
#define g_70000840 (*(int *)PS2_PTR(0x70000840))   /* (scratchpad) */
#define g_70000841 (*(u8 *)PS2_PTR(0x70000841))   /* (scratchpad) */
#define g_7000084C (*(int *)PS2_PTR(0x7000084C))   /* (scratchpad) */
#define g_70000878 (*(int *)PS2_PTR(0x70000878))   /* (scratchpad) */
#define g_70000888 (*(int *)PS2_PTR(0x70000888))   /* (scratchpad) */
#define g_7000088C (*(int *)PS2_PTR(0x7000088C))   /* (scratchpad) */
#define g_70000B98 (*(int *)PS2_PTR(0x70000B98))   /* (scratchpad) */
#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))   /* (scratchpad) */
#define g_70000D64 (*(int *)PS2_PTR(0x70000D64))   /* (scratchpad) */
#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))   /* (scratchpad) */
#define g_70000D6C (*(float *)PS2_PTR(0x70000D6C)) /* (scratchpad) the effects' time scale */

int func_00114890();
int func_0011B758();
int func_0011ED38();
int func_001204B0();
void *func_00120928();
int func_00120A40();
int func_00124A20();
int func_001251A0();
int func_00125450();
int func_00125508();
int func_00136DE8();
int func_00141758();
int func_00141880();
int func_001418B8();
int func_00141978();
int func_00141B08();
int func_00141C20();
int func_00141D98();
int func_00141EB8();
int func_001420A8();
int func_001423C8();
int func_001425B8();
void *func_0014F810();
int func_002486A0();
int func_002F7D90();
int func_0040C920();
int func_0040CBC0();
int func_0040CC00();
int func_0040D270();
int func_004114B0();
int func_004114B4();
int func_004114B8();
int func_004114C0();
int func_004114C4();
int func_004114C8();
int func_004114CC();
int func_004114D0();
int func_004114D4();
int func_00411B40();
int func_00411B44();
int func_00411B48();
int func_00411B4C();
int func_00412020();
int func_00412490();
int func_00414E70();
int func_00417670();
int func_0041C140();
int func_0041C144();
int func_0041C148();
int func_0041C14C();
int func_0041C150();
int func_0042A340();
int func_0043FE40();
int func_0043FE5C();
int func_00442D20();
int func_00442D40();
void func_0037EB60(int param_1, int param_2, int param_3, int param_4);

/* 0x00180F00, 0x118 bytes, matching. */
float func_00180F00(float param_1, u8 *param_2)
{
    u32 f = *(u32 *)(param_2 + 0x80);

    if ((f & 0x400) != 0)
        param_1 = param_1 * 0.85f;
    if (param_2[0x79] != 0)
        param_1 = param_1 * 0.9f;
    if ((f & 0x20000) != 0) {
        u8 *o = g_00693970 + 0x100C0 + *(int *)(param_2 + 0x14) * 0xC0;

        if ((int)(*(int *)(param_2 + 8) - *(int *)g_005BA6A0) / 0x2c == 0x11) {
            param_1 = param_1 * 0.5f;
        } else {
            param_1 = param_1 * 0.95f;
            if (*(int *)PS2_PTR(*(u32 *)(o + 0x14) + 0x11c) != 0)
                param_1 = param_1 * 0.8f;
        }
        if (param_2[0x7a] == 3)
            param_1 = param_1 * 0.5f;
    }
    return param_1;
}

/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

/* MISSING ['0x406940', '0x406944', '0x406948', '0x40694c', '0x406950', '0x406954', '0x406958', '0x40695c', '0x406960', '0x406964', '0x406968'] */

/* 0x00187CE0, 0xC0 bytes, matching. */
void func_00187CE0(u16 *param_1)
{
    int zb_8[2];
    u8 auStack_20[24];

  
  (*(float *)((u8 *)zb_8 + 0)) = (float)*param_1 * 100.0f;
  (*(float *)((u8 *)zb_8 + 4)) = (float)param_1[1] * 100.0f;
  func_001911A0((float *)(auStack_20),((void *)((u8 *)zb_8 + 0)));
  func_0024D070(param_1[2],(unsigned int *)(auStack_20));
  return;
}

/* 0x001C2740, 0x78 bytes, matching. */
void func_001C2740(u8 *param_1, u8 *param_2)
{
  if (g_70000D68 != 0)
    *(float *)(param_1 + 0x298) = 0.0f + *(float *)(param_1 + 0x298) + *(float *)(param_2 + 0x24) * g_70000D6C;
  else
    *(float *)(param_1 + 0x298) = *(float *)(param_1 + 0x298) + *(float *)(param_2 + 0x24);
  if (!(*(float *)(param_1 + 0x298) <= (float)(*(int *)(param_2 + 8) * *(int *)(param_2 + 4) - 1)))
    *(u32 *)(param_1 + 0x298) = 0;
  return;
}

/* 0x001C27C0, 0x11C bytes, matching. */
#define F1(o) (*(float *)(param_1 + (o)))
#define F2(o) (*(float *)(param_2 + (o)))
void func_001C27C0(u8 *param_1, u8 *param_2)
{
    if (g_70000D68 != 0) {
        F1(0x288) = F2(0x30) * g_70000D6C + F1(0x288);
        F1(0x28C) = F2(0x34) * g_70000D6C + F1(0x28C);
        { float m = F1(0x280) * F1(0x288); F1(0x290) = m * g_70000D6C + F1(0x290); }
        { float m = F1(0x284) * F1(0x28C); F1(0x294) = m * g_70000D6C + F1(0x294); }
    } else {
        F1(0x288) = F1(0x288) + F2(0x30);
        F1(0x28C) = F1(0x28C) + F2(0x34);
        F1(0x290) = F1(0x280) * F1(0x288) + F1(0x290);
        F1(0x294) = F1(0x284) * F1(0x28C) + F1(0x294);
    }
    if (F1(0x290) < 0.0f)
        F1(0x290) = 0.0f;
    if (F1(0x294) < 0.0f)
        F1(0x294) = 0.0f;
}
#undef F1
#undef F2

/* 0x001C5C70, 0xCC bytes, matching. */
void func_001C5C70(float param_1, u8 *param_2, u8 *param_3, int param_4)
{
  param_1 = param_1 * *(float *)(param_3 + 0x2fc);
  if (g_70000D60 == 3) {
    *(u32 *)(param_2 + 0x20) = 0;
    *(u32 *)(param_2 + 0x24) = 0;
    *(u32 *)(param_2 + 0x28) = 0;
    *(u32 *)(param_2 + 0x2c) = 0xff;
  }
  else if ((param_4 & 0x10a) != 0) {
    *(int *)(param_2 + 0x20) = (int)(*(float *)(param_3 + 0x2f0) * 128.0f);
    *(int *)(param_2 + 0x24) = (int)(*(float *)(param_3 + 0x2f4) * 128.0f);
    *(int *)(param_2 + 0x28) = (int)(*(float *)(param_3 + 0x2f8) * 128.0f);
    *(int *)(param_2 + 0x2c) = (int)(param_1 * 128.0f);
  } else {
    *(int *)(param_2 + 0x2c) = (int)(param_1 * 128.0f);
  }
  return;
}

/* 0x001C5D40, 0xD4 bytes. */
#define T(k) ((float (*)[4])g_00425EB0)[k]
void func_001C5D40(float param_1, u8 *param_2, int param_3)
{
    u32 k;

    for (k = 0; k < 4; k++) {
        if ((param_3 & 2) != 0) {
            float *v;

            *(float *)(param_2 + 0x30) = (0, T(k)[0]) * *(float *)(param_2 + 0x30);
            v = (float *)(param_2 + 0x30);
            if (g_70000D60 == 6 || g_70000D60 == 0xE) {
                union { u32 i; float f; } u;

                u.i = 0xFFFE0;
                v[1] = v[1] * (T(k)[1] * 0.54f);
                v[2] = u.f;
            } else {
                v[1] *= T(k)[1];
            }
            if ((param_3 & 0x100) != 0)
                v[1] = v[1] - param_1;
        }
        param_2 += 0x30;
    }
}
#undef T

/* 0x001C72F0, 0xB0 bytes, matching. */
extern u8 g_0072D130[];   /* the draw lists (0x350 bytes each) */
int func_001C72F0(int param_1, int param_2, int param_3, int param_4)
{
  u8 *l = g_0072D130 + g_70000D60 * 0x350;
  u8 *p;
  int r = 1;

  for (p = (u8 *)PS2_PTR(*(int *)(l + 0xF4)); p != 0; p = (u8 *)PS2_PTR(*(int *)(p + 0xF4))) {
    if (*(int *)(p + 0x24) == param_1 && *(int *)(p + 0x104) == param_4) {
      if (*(float *)(p + 0x28) < 0.2f)
        r = 0;
      else
        *(u32 *)(p + 0x34) |= 0x800;
    }
    if (param_2 != 0 && *(int *)(p + 0x24) == param_3) {
      *(u32 *)(p + 0x34) |= 0x800;
      return r;
    }
  }
  return r;
}

/* 0x001D6DE0, 0x25C bytes. */
void func_001D6DE0(u8 *param_1, u32 *param_2)
{
    int bVar7;
    int iStack_4;
    int iVar5;
    int iVar6;
    u8 * puVar1;
    u8 * puVar2;
    u32 uVar3;
    u32 uVar4;
    u32 uVar8;
    u32 uVar9;

  
  iVar5 = PS2_ADDR(param_1);
  bVar7 = 0;
  if (*(char *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar5) + 8) + 6)) != '\0') {
    do {
      puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)((u8 *)PS2_PTR(iVar5) + 0x10)));
      *(ps2ptr *)((u8 *)PS2_PTR(iVar5) + 0x10) = PS2_ADDR(puVar1 + 1);
      puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)((u8 *)PS2_PTR(iVar5) + 0x14)));
      *(ps2ptr *)((u8 *)PS2_PTR(iVar5) + 0x14) = PS2_ADDR(puVar2 + 1);
      uVar3 = func_001D6BD0((unsigned int *)(&iStack_4),(unsigned int *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(iVar5) + 0xc)),*puVar1,*puVar2);
      *(u32 *)((u8 *)PS2_PTR(iVar5) + 0xc) = uVar3;
      param_2 = (u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar5) + 4) + iStack_4));
      if (*(char *)((u8 *)PS2_PTR(iVar5) + 0x50) == '\0') {
        uVar4 = *param_2 & *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x18);
      }
      else if (*(char *)((u8 *)PS2_PTR(iVar5) + 0x50) == '\x01') {
        uVar4 = (u32)(*param_2 == *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x18));
      }
      else {
        uVar4 = 0;
      }
    } while ((uVar4 == 0) && (bVar7 = bVar7 + 1, bVar7 < *(u8 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar5) + 8) + 6))));
  }
  if (bVar7 != *(u8 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar5) + 8) + 6))) {
    if (param_2[1] == 0x51) {
      *(ps2ptr *)((u8 *)PS2_PTR(iVar5) + 0x1c) = PS2_ADDR(param_2);
      *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x44) = 0;
    }
    if ((*(float *)((u8 *)PS2_PTR(iVar5) + 0x40) < 1.0f) || ((*(u32 *)(g_0073C790 + 0x0)) == 0xb6)) {
      func_001D7470(0.0f, (u32 *)PS2_PTR(PS2_ADDR(param_1)));
      iVar6 = (*(u32 *)(g_0073C480 + 0x0));
      if ((*(u32 *)(g_0073C790 + 0x0)) == 0xb6) {
        if (*(float *)((u8 *)PS2_PTR(iVar5) + 0x40) < 1.0f) {
          iVar5 = (*(int *)g_0045D3E0) * 0x240;
          uVar3 = *(u32 *)(g_00730734 + iVar5);
          uVar8 = *(u32 *)(g_00730738 + iVar5);
          uVar9 = *(u32 *)(g_0073073C + iVar5);
          *(u32 *)PS2_PTR(((*(u32 *)(g_0073C480 + 0x0)) + 0x400)) = *(u32 *)(g_00730730 + iVar5);
          *(u32 *)((u8 *)PS2_PTR(iVar6) + 0x404) = uVar3;
          *(u32 *)((u8 *)PS2_PTR(iVar6) + 0x408) = uVar8;
          *(u32 *)((u8 *)PS2_PTR(iVar6) + 0x40c) = uVar9;
          iVar5 = (*(u32 *)(g_0073C480 + 0x0));
          iVar6 = (*(int *)g_0045D3E0) * 0x240;
          uVar3 = *(u32 *)(g_00730744 + iVar6);
          uVar8 = *(u32 *)(g_00730748 + iVar6);
          uVar9 = *(u32 *)(g_0073074C + iVar6);
          *(u32 *)PS2_PTR(((*(u32 *)(g_0073C480 + 0x0)) + 0x410)) = *(u32 *)(g_00730740 + iVar6);
          *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x414) = uVar3;
          *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x418) = uVar8;
          *(u32 *)((u8 *)PS2_PTR(iVar5) + 0x41c) = uVar9;
        }
        func_002E5ED0();
        func_00218790(0,1);
        func_00218C40(0,1);
      }
      else if ((*(int *)g_0045D3E0) == 0) {
        func_00218790(0,1);
        func_00218C40(0,1);
      }
      else if ((*(int *)g_0045D3E0) == 1) {
        func_002E5ED0();
        func_00218790(1,1);
        func_00218C40(1,1);
      }
    }
  }
  return;
}

/* MISSING ['0x730560', '0x730564', '0x730568'] */

/* MISSING ['0x730560', '0x730564', '0x730568', '0x73056c'] */

/* MISSING ['0x45d3e0'] */

/* 0x001FBFB0, 0x70 bytes, matching. */
int func_001FBFB0(float param_1, int param_2)
{
    u8 *r = g_00732670 + g_7000088C * 0x750;
    u32 n = *(u32 *)(r + 0x648);

    if (n < 0x20) {
        ((int *)(r + 0x64C))[n] = param_2;
        n = *(u32 *)(r + 0x648);
        *(u32 *)(r + 0x648) = n + 1;
        ((float *)(r + 0x6CC))[n] = param_1 * 128.0f;
        return 1;
    }
    return 0;
}

/* 0x00200360, 0x64 bytes, matching. */
#pragma push
#pragma optimization_level 3
void func_00200360(float *param_1)
{
    float fVar1;

  
#ifdef SW2E_PC
  fVar1 = *(float *)((g_004299B0 + 0x18) + g_70000888 * 4) * *(float *)PS2_PTR(((*(u32 *)(g_0045D2C0 + 0x0)) + 0x238));
  *param_1 = 1.0f / ((fVar1 + 0.0f) -
                   *(float *)PS2_PTR(((*(u32 *)(g_0045D2C0 + 0x0)) + 0x238)) * *(float *)((g_004299B0 + 0x0) + g_70000888 * 4));
#else
  extern float g_004299C8[];               /* 0x004299B0 + 0x18 */
  float w;
  float a;
  int k = g_70000888;

  w = *(float *)PS2_PTR(*(u32 *)g_0045D2C0 + 0x238);
  a = g_004299C8[k];
  fVar1 = a * w;
  *param_1 = 1.0f / ((fVar1 + 0.0f) - w * ((float *)g_004299B0)[k]);
#endif
  param_1[1] = 0.0f;
  param_1[2] = 1.0f;
  param_1[3] = fVar1;
  return;
}
#pragma pop
/* MISSING ['0x45d2c0'] */

/* MISSING ['0x40cff0', '0x40cff4', '0x40cff8', '0x40cffc', '0x40d000', '0x40d004', '0x40d008', '0x40d00c', '0x40d010', '0x40d014'] */

/* MISSING ['0x45d2c0'] */

/* 0x002095D0, 0x304 bytes. */
void func_002095D0(int param_1, u8 *param_2)
{
    int bVar1;
    int bVar15;
    int bVar16;
    int bVar5;
    int bVar6;
    float fVar22;
    u8 * iVar11;
    u8 * iVar13;
    int iVar7;
    int iVar8;
    long long lVar14;
    float * pfVar19;
    float * pfVar4;
    int * piVar20;
    u16 * puVar17;
    int uVar10;
    u32 uVar12;
    u32 uVar18;
    int uVar2;
    u32 uVar21;
    u32 uVar3;
    int uVar9;

  
  uVar2 = *(u16 *)(param_2 + 0x54);
  iVar11 = func_001FF140(uVar2);
  uVar3 = *(u32 *)(param_2 + 0x5c);
  pfVar19 = (float *)PS2_PTR((g_700001D4 + (u32)*(u16 *)(param_2 + 0x56) * 0x20));
  bVar1 = *(u8 *)(param_2 + 100);
  uVar9 = func_001FF100(uVar2,0);
  puVar17 = (u16 *)(iVar11 + 0x30);
  uVar21 = 0;
  if (*(short *)(iVar11 + 4) != 0) {
    do {
      if ((uVar3 & 1 << (uVar21 & 0x1f)) != 0) {
        uVar12 = func_00207D80(*puVar17);
        bVar15 = bVar1 & 2;
        if (((bVar1 & 1) != 0) && (lVar14 = func_001FF290(puVar17,uVar9), lVar14 == 1)) {
          bVar15 = bVar15 | 1;
        }
        if (bVar15 == 0) {
          pfVar19 = pfVar19 + uVar12 * 8;
        }
        else {
          uVar18 = 0;
          if (uVar12 != 0) {
            do {
              piVar20 = (int *)PS2_PTR(param_1);
              pfVar4 = (float *)PS2_PTR(*piVar20);
              bVar16 = false;
              bVar6 = false;
              bVar5 = false;
              if ((*pfVar4 < pfVar19[4] + 0.1f) && (pfVar4[2] < pfVar19[6] + 0.1f)) {
                bVar5 = true;
              }
              if ((bVar5) && (*pfVar19 - 0.1f < *pfVar4)) {
                bVar6 = true;
              }
              if ((bVar6) && (pfVar19[2] - 0.1f < pfVar4[2])) {
                bVar16 = true;
              }
              if (bVar16) {
                iVar13 = func_00207DA0(*puVar17);
                if (*(char *)(iVar13 + uVar18) == '\x04') {
                  fVar22 = pfVar19[1];
                  if (fVar22 < (float)piVar20[4]) {
                    if ((bVar15 & 1) != 0) {
                      piVar20[4] = (int)fVar22;
                      *(u8 *)(piVar20 + 6) = *(u8 *)(piVar20 + 6) & 0xfe | 1;
                      iVar8 = g_7000013C;
                      iVar7 = g_70000138;
                      iVar13 = (u8 *)PS2_PTR(g_70000134);
                      piVar20[0xc] = g_70000130;
                      piVar20[0xd] = PS2_ADDR(iVar13);
                      piVar20[0xe] = iVar7;
                      piVar20[0xf] = iVar8;
                    }
                    if ((bVar15 & 2) != 0) {
                      piVar20[5] = (int)fVar22;
                      lVar14 = 1;
                      goto LAB_00209858;
                    }
                  }
                  lVar14 = 0;
                }
                else {
                  lVar14 = func_002093E0((u8 *)PS2_PTR(param_1),pfVar19,
                                        *(char *)(puVar17 + 4) +
                                        *(char *)(iVar13 + uVar18) + *(char *)(param_2 + 0x5b) & 3,
                                        bVar15);
                }
LAB_00209858:
                if (lVar14 != 0) {
                  uVar10 = func_001FF100(*(u16 *)(param_2 + 0x54),6);
                  *(u8 *)(piVar20 + 1) = uVar10;
                }
              }
              uVar18 = uVar18 + 1;
              pfVar19 = pfVar19 + 8;
            } while (uVar18 < uVar12);
          }
        }
      }
      uVar21 = uVar21 + 1;
      puVar17 = (u16 *)func_001FF230((u8 *)puVar17);
    } while (uVar21 < *(u16 *)(iVar11 + 4));
  }
  return;
}

typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16G;   /* a quadword (lq/sq copies) */

/* 0x0020EFB0, 0x34 bytes. */
void func_0020EFB0(float param_1, float *param_2, float *param_3)
{
  *(Q16G *)param_2 = *(Q16G *)param_3;
  param_2[4] = *param_3 / param_1;
  param_2[5] = param_3[1] / param_1;
  param_2[6] = 0.0f;
  param_2[7] = 0.0f;
  param_2[8] = param_1;
  return;
}

/* 0x0020F040, 0xE8 bytes, matching. */
void func_0020F040(float *param_1, u8 *param_2, int param_3, int param_4)
{
    float fVar2;
    u8 * iVar1;

  
  iVar1 = param_2;
  if (param_4 != 0) {
    *(float *)(iVar1 + 0x200) = *param_1 + 2048.0f;
    if (param_3 == 0) {
      fVar2 = (float)func_00100FD0();
      fVar2 = 2048.0f - fVar2 * 0.25f;
      *(float *)(iVar1 + 0x204) = param_1[1] + fVar2;
    }
    else {
      fVar2 = (float)func_00100FD0();
      fVar2 = fVar2 * 0.25f + 2048.0f;
      *(float *)(iVar1 + 0x204) = param_1[1] + fVar2;
    }
  }
  else {
    *(float *)(iVar1 + 0x200) = *param_1 + 2048.0f;
    *(float *)(iVar1 + 0x204) = param_1[1] + 2048.0f;
  }
  func_0017AC50(param_2);
  return;
}

/* MISSING ['0x73dc68', '0x73dc6c', '0x73def8', '0x73defc'] */

/* The state of one side's mini-map (0x73DA20 + side * 0x290). */
typedef struct {
    u8 on : 1;                           /* large */
    u8 locked : 1;
    u8 b2 : 1;
    u8 own_place : 1;                    /* placed by func_00211BF0 */
    u8 b4 : 1;
    u8 changed : 1;
    u8 small : 1;
    u8 full : 1;
} MapFlags;
typedef struct {
    u8 pad_0[0x240];
    float scale;                         /* +0x240 */
    float step;                          /* +0x244, scale / 500 */
    float w, h;                          /* +0x248 */
    float x, y;                          /* +0x250 */
    u8 pad_258[0x2B];
    MapFlags flags;                      /* +0x283 */
    u8 pad_284[0xC];
} MapSide;
/* Switches the map size unless it is locked; whether it did. */
static inline int map_set_on(MapFlags *f, int on)
{
    if (f->locked)
        return 0;
    f->on = !!on;
    return 1;
}

/* 0x00210ED0, 0x234 bytes, matching. Switches side `side`'s mini-map to its large (`on`) or normal
 * size unless it is locked: its scale, its place on screen, then both frames' packets. */
void func_00210ED0(int side, int on)
{
    MapSide *m = &((MapSide *)g_0073DA20)[side];
    MapFlags *f = &m->flags;

    if (map_set_on(f, on) == 0)
        return;
    if (on != 0) {
        if (f->full)
            m->scale = 10.0f;
        else
            m->scale = 3.8f;
    } else if (f->small) {
        m->scale = 2.4f;
    } else if (f->full) {
        m->scale = 10.0f;
    } else if (*(u32 *)g_00669F60 & 2) {
        m->scale = func_00210E50();
    } else {
        m->scale = 1.0f;
    }
    m->step = m->scale / 500.0f;
    if (f->own_place) {
        func_00211BF0(side, 0);
    } else {
        m->x = 496.0f - 0.5f * (m->w * m->scale) - 0.5f * (m->w * m->scale);
        m->y = 52.0f + 0.5f * (m->h * m->scale) + 0.5f * (m->h * m->scale);
        if (side == 1)
            m->y += 192.0f;
    }
    func_00210580(side, on, g_70000150);
    func_00210580(side, on, g_70000150 ^ 1);
    f->changed = 1;
}
/* MISSING ['0x73df04'] */

/* One side of the mini-map (0x290 bytes): the icon lists, which icon kinds are shown. */
typedef struct {
    u8 pad_0[8];
    ps2ptr list[2];                      /* +0x008, per frame */
    u8 pad_10[0x268];
    u8 show[4];                    /* +0x278, one bit per kind */
    u8 pad_27C[2];
    u8 kinds;                            /* +0x27E */
    u8 pad_27F[2];
    u8 zoom;                             /* +0x281 */
    u8 pad_282[0xE];
} MiniSide;
#define SIDE(p) (((MiniSide *)g_0073DA20)[p])
#define MM_SHOW0 g_0073DC98
#define MM_SHOW1 g_0073DF28
#define SHOW(p, k) (MM_SHOW##p[(k) >> 3] |= 1 << ((k) % 8))
#define HIDE(p, k) (MM_SHOW##p[(k) >> 3] &= ~(1 << ((k) % 8)))
extern u8 g_00669DD4[];
#define MM_MAP() (*(int *)(g_00669DB8 + 0) != 2 ? ((int *)g_00669DD4)[0] \
    : ((int *)g_00669DD4)[*(int *)(g_00669DB8 + 0x1E0) % 5])
#define MM_MAP2() (*(int *)(g_00669DB8 + 0) != 2 ? ((int *)g_00669DD4)[0] \
    : ((int *)g_00669D60)[*(int *)(g_00669DB8 + 0x1E0) % 5 + 0x1D])

/* 0x00211110, 0x5DC bytes, matching. The mini-map's icon kinds of player `side`: on the map of
 * stage kind 3 (func_00194260) kinds 23 / 24 follow the zoom (+0x281), some battle kinds
 * (func_003623B0) hide others, then every kind's icon (list `frame`, 0x70 bytes each, the last
 * kind first) gets its colour: transparent when hidden, 0x02000000 for kinds 23 / 24 there. */
void func_00211110(int side, int frame)
{
    MiniSide *m = &SIDE(side);
    u8 *l;
    u8 *r;
    int k;

    if (func_00194260(3, MM_MAP()) != 0) {
        if (m->zoom == 1) {
            SHOW(0, 23);
            SHOW(1, 23);
        } else {
            HIDE(0, 23);
            HIDE(1, 23);
        }
        if (m->zoom == 2) {
            SHOW(0, 24);
            SHOW(1, 24);
        } else {
            HIDE(0, 24);
            HIDE(1, 24);
        }
    }
    switch (func_003623B0()) {
    case 3:
    case 6:
        HIDE(0, 5);
        HIDE(1, 5);
        HIDE(0, 6);
        HIDE(1, 6);
        break;
    case 0xF:
    case 0x13:
        HIDE(0, 0);
        HIDE(1, 0);
        HIDE(0, 1);
        HIDE(1, 1);
        HIDE(0, 2);
        HIDE(1, 2);
        HIDE(0, 3);
        HIDE(1, 3);
        HIDE(0, 4);
        HIDE(1, 4);
        HIDE(0, 5);
        HIDE(1, 5);
        HIDE(0, 6);
        HIDE(1, 6);
        HIDE(0, 7);
        HIDE(1, 7);
        HIDE(0, 8);
        HIDE(1, 8);
        HIDE(0, 9);
        HIDE(1, 9);
        break;
    case 0xC:
        HIDE(0, 0);
        HIDE(1, 0);
        HIDE(0, 1);
        HIDE(1, 1);
        HIDE(0, 2);
        HIDE(1, 2);
        break;
    case 7:
    case 0x17:
        HIDE(0, 5);
        HIDE(1, 5);
        break;
    case 0x18:
        HIDE(0, 22);
        HIDE(1, 22);
        break;
    }
    l = (u8 *)PS2_PTR(m->list[frame]);
    /* (the original reads the count again on every pass) */
    for (k = 0; k < *(volatile u8 *)&m->kinds; k++) {
        r = l + (m->kinds - k - 1) * 0x70 + 0x330;
        if ((SIDE(0).show[k >> 3] & (u8)(1 << (k % 8))) != 0) {
            if (func_00194260(3, MM_MAP2()) != 0 && (u32)(k - 0x17) < 2)
                *(unsigned long long *)(r + 0x20) = 0x3F80000002000000ULL;
            else
                *(unsigned long long *)(r + 0x20) = 0x3F80000080808080ULL;
        } else {
            *(unsigned long long *)(r + 0x20) = 0x3F80000000000000ULL;
        }
    }
}

/* MISSING ['0x73df04'] */

/* MISSING ['0x45d488'] */

/* MISSING ['0x45cda8', '0x73f350', '0x73f354', '0x73f358', '0x73f35c'] */

/* MISSING ['0x45d2c0'] */

/* 0x00228180, 0x28 bytes, matching. */
void func_00228180(void)
{
  func_001037F0(0);
  g_0045D494 = 0;
  g_0045D498 = 0;
  g_0045D49C = 0;
  return;
}
/* MISSING ['0x45d494', '0x45d498', '0x45d49c'] */

/* MISSING ['0x45d1f0'] */

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* 0x0022D6E0, 0x2C bytes, matching. */
int func_0022D6E0(u8 *param_1, int param_2)
{
  if (param_2 < 0) {
    func_0022D590(*(u32 *)(param_1 + 8));
    return 0;
  }
  return 1;
}

/* 0x0022D710, 0x2C bytes, matching. */
int func_0022D710(u8 *param_1, int param_2)
{
  if (param_2 != 0) {
    func_0022D590(*(u32 *)(param_1 + 8));
    return 0;
  }
  return 1;
}

/* MISSING ['0x40e940', '0x40e944', '0x40e948', '0x40e94c', '0x40e950', '0x40e954', '0x40e958', '0x40e95c', '0x40e960', '0x40e964'] */

/* MISSING ['0x5bc03c', '0x693703'] */

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* A chance of `pct` in 100 from the game's random seed (inlined by the original). */
static inline int chance100(u32 pct)
{
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    return ((g_7000015C >> 16) & 0xFFFF) % 100 < pct;
}

/* 0x002372A0, 0x168 bytes, matching. */
void func_002372A0(int param_1)
{
    float f;
    u8 *t;

    if (func_00238930((u8 *)PS2_PTR(param_1), &f) != 0) {
        t = func_001F14E0((u8 *)PS2_PTR(param_1));
        if (chance100((u32)(int)((float)(int)t[0] * f))) {
            func_0027C210((u8 *)PS2_PTR(param_1), 0);
        } else if (chance100((u32)(int)((float)(int)t[1] * f))) {
            func_0027C1D0((u8 *)PS2_PTR(param_1));
        } else if (func_00238F50((u8 *)PS2_PTR(param_1)) == 0) {
            if (chance100(t[3]))
                func_0027C030((u8 *)PS2_PTR(param_1));
            else
                func_00206080((u8 *)PS2_PTR(param_1));
        }
    }
}

/* 0x00239F50, 0x16C bytes, matching. */
void func_00239F50(int param_1)
{
    float f;
    u8 *t;

    if (func_00238930((u8 *)PS2_PTR(param_1), &f) != 0) {
        t = func_001F14E0((u8 *)PS2_PTR(param_1));
        if (chance100((u32)(int)((float)(int)t[0] * f))) {
            func_0027CA60((u8 *)PS2_PTR(param_1), 0);
        } else if (chance100((u32)(int)((float)(int)t[1] * f))) {
            func_0027CA60((u8 *)PS2_PTR(param_1), 1);
        } else if (func_00238F50((u8 *)PS2_PTR(param_1)) == 0) {
            if (chance100(t[3]))
                func_0027C9C0((u8 *)PS2_PTR(param_1));
            else
                func_00206080((u8 *)PS2_PTR(param_1));
        }
    }
}

/* 0x002409B0, 0xB0 bytes, matching. */
void func_002409B0(u8 *param_1)
{
  if (*(int *)(param_1 + 0x11c) != 0) {
    if (g_0045D4D0 >= 1.0f) {
      g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
      if (((g_7000015C >> 0x10) & 0xFFFF) % 100 < 0x28) {
        g_70000D60 = 0;
        func_001C8780(0x20,PS2_ADDR(param_1),0x14,0x10200);
      }
      g_0045D4D0 = 0.0f;
    }
    g_0045D4D0 = g_0045D4D0 + 0.099999994f;
  }
  return;
}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* 0x0025BE80, 0x2D8 bytes, matching. */
void func_0025BE80(u8 *param_1, int param_2, int param_3, int param_4)
{
    float f;

    if (param_2 != 0) {
        f = (float)((u32)func_001020C0() % 25) / 25.0f;
        f *= 2.0f;
        if (1.0f <= f)
            f = 2.0f - f;
        *(unsigned long long *)(param_1 + 0x20) =
            (long long)(int)(f * 22.0f + 39.0f) << 16 |
            ((long long)(int)(f * 32.0f + 96.0f) | (long long)(int)(f * 34.0f + 37.0f) << 8) |
            0x3f80000080000000ULL;
    } else if (param_3 != 0) {
        *(unsigned long long *)(param_1 + 0x20) = 0x3f800000801e5069ULL;
    } else if (param_4 != 0) {
        f = (float)((u32)func_001020C0() % 50) / 50.0f;
        f *= 2.0f;
        if (1.0f <= f)
            f = 2.0f - f;
        *(unsigned long long *)(param_1 + 0x20) =
            (long long)(int)(f * 39.0f + 64.0f) << 16 |
            ((long long)(int)(f * 2.0f + 38.0f) | (long long)(int)(f * 35.0f + 79.0f) << 8) |
            0x3f80000080000000ULL;
    } else {
        *(unsigned long long *)(param_1 + 0x20) = 0x3f80000080404f26ULL;
    }
}

/* 0x0025C750, 0xF8 bytes, matching. */
void func_0025C750(u8 *param_1)
{
    float fVar3;
    int iVar1;
    unsigned long long uVar2;

  
  iVar1 = func_001020C0();
  fVar3 = (float)((u32)iVar1 % 100) / 50.0f;
  if (1.0f <= fVar3) {
    fVar3 = 2.0f - fVar3;
  }
  uVar2 = (unsigned long long)(int)(fVar3 * 128.0f + 64.0f);
  *(unsigned long long *)(param_1 + 0x20) = uVar2 | uVar2 << 8 | uVar2 << 0x10 | 0x3f80000080000000;
  return;
}

/* 0x002695F0, 0xC0 bytes, matching. */
void func_002695F0(int param_1)
{
    int v = *(int *)(g_00669D60 + param_1 * 0x48 + 0x8C);
    u8 *r = g_00732220 + param_1 * 0x2C + 0x3C8;

    if (r[0x26] == 1) {
        if (r[0x25] > 0) {
            *(int *)(r + 0x14) = v - *(int *)(r + 0x20);
        } else {
            *(int *)(r + 0x1C) = *(int *)(r + 0x14);
            *(int *)(r + 0x14) = v - *(int *)(r + 0x20);
            r[0x25] = 0x10;
        }
        return;
    } else if (r[0x24] > 0) {
        *(int *)(r + 0x10) = v;
    } else {
        *(int *)(r + 0x18) = *(int *)(r + 0x10);
        *(int *)(r + 0x10) = v;
        r[0x24] = 0xB;
    }
}

/* Four cleared quadwords at +0x30..+0x60 (the low doubleword of each). */
typedef struct { u8 pad[0x30]; unsigned long long q0, x0, q1, x1, q2, x2, q3; } Clear4_2697C0;

/* 0x002697C0, 0xE0 bytes, matching. Clears the two lists' quadword slots of entry `param_1`
 * (the 0x1380-byte records reached through +0x2E0 / +0x2E4) and resets its 0x2C-byte state. */
void func_002697C0(int param_1)
{
    u8 *r = g_00732220 + param_1 * 0x2C;
    u8 *b = g_00732220;
    int j;
    int k;
    Clear4_2697C0 *c;

    *(u32 *)(r + 0x3CC) = 0;
    r[0x3F2] = 5;
    *(u32 *)(r + 0x3D0) = 1;
    for (j = 0; j < 2; j++) {
        c = (Clear4_2697C0 *)((u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380) + 0x1BB20);
        c->q0 = 0;
        c->q1 = 0;
        for (k = 0; k < 5; k++) {
            c = (Clear4_2697C0 *)((u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380 + k * 0x70) + 0x1BB70);
            c->q0 = 0;
            c->q1 = 0;
            c->q2 = 0;
            c->q3 = 0;
            c = (Clear4_2697C0 *)((u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380 + k * 0x70) + 0x1BDC0);
            c->q0 = 0;
            c->q1 = 0;
            c->q2 = 0;
            c->q3 = 0;
        }
        b += 4;
    }
}

/* 0x002698A0, 0x248 bytes. */
void func_002698A0(int param_1)
{
    u8 *r = g_00732220 + param_1 * 0x2C;
    int off = param_1 * 0x1380;
    int o;
    u8 *c;
    int j;
    int k;
    u8 *b = g_00732220;

    *(u32 *)(r + 0x3CC) = 0;
    *(u32 *)(r + 0x3D4) = 1;
    *(u32 *)(r + 0x3D0) = 1;
    r[0x3F2] = 5;
    for (j = 0; j < 2; j++) {
        c = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + off) + 0x1BB20;
        func_001057F0(c, func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EFE), 0);
        *(unsigned long long *)(c + 0x20) = 0x3F80000080808080;
        *(unsigned long long *)(c + 0x28) = 0xB880008;
        *(unsigned long long *)(c + 0x38) = 0xE080308;
        *(unsigned long long *)(c + 0x30) = 0xFFFE80288D10;
        *(unsigned long long *)(c + 0x40) = 0xFFFE81608FA0;
        *(unsigned long long *)(c + 0x30) = 0;
        *(unsigned long long *)(c + 0x40) = 0;
        for (k = 0, o = 0; k < 5; k++, o += 0x70) {
            c = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + off) + o + 0x1BB70;
            func_00105A30(c, func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF1), 0);
            *(unsigned long long *)(c + 0x30) = 0;
            *(unsigned long long *)(c + 0x40) = 0;
            *(unsigned long long *)(c + 0x50) = 0;
            *(unsigned long long *)(c + 0x60) = 0;
            c = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + off) + o + 0x1BDC0;
            func_00105A30(c, func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EF1), 0);
            *(unsigned long long *)(c + 0x30) = 0;
            *(unsigned long long *)(c + 0x40) = 0;
            *(unsigned long long *)(c + 0x50) = 0;
            *(unsigned long long *)(c + 0x60) = 0;
        }
        c = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + off) + 0x1BFF0;
        func_001050B0(c);
        *(unsigned long long *)(c + 0x10) = 0x8000000044;
        *(unsigned long long *)(c + 0x18) = 0x43;
        c = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + off) + 0x1BDA0;
        func_001050B0(c);
        *(unsigned long long *)(c + 0x10) = 0x48;
        *(unsigned long long *)(c + 0x18) = 0x43;
        b += 4;
    }
}

/* 0x0026FBE0, 0xA8 bytes, matching. */
void func_0026FBE0(float param_1, float param_2, float param_3, float param_4, int param_5, int param_6)
{
  if (param_5 != 0) {
    *(float *)PS2_PTR(param_5) = (512.0f - param_1 * param_3) * 0.5f;
  }
  if (param_6 != 0) {
    if (((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0) {
      *(float *)PS2_PTR(param_6) = (192.0f - param_2 * param_4) * 0.5f;
    } else {
      *(float *)PS2_PTR(param_6) = (384.0f - param_2 * param_4) * 0.5f;
    }
  }
  return;
}

/* 0x0026FC90, 0x26C bytes. */
void func_0026FC90(int param_1)
{
    u8 *c;
    u8 *d;
    int j;
    int o;
    u8 *b = g_00732220;
    int k;
    unsigned long long v;

    {
        u8 *r = b + param_1 * 0x2C;

        r[0x3F0] = 0;
        r[0x3F1] = 0;
    }
    for (j = 0; j < 2; j++, b += 4) {
        c = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380) + 0x1C010;
        func_001050B0(c);
        if ((*(u32 *)g_00669F60 & 2) != 0) {
            if (param_1 == 0)
                v = 0x6F000001FF0000;
            else if (param_1 == 1)
                v = 0xDF007001FF0000;
            else
                v = 0xDF000001FF0000;
            *(unsigned long long *)(c + 0x10) = v;
            *(unsigned long long *)(c + 0x18) = 0x41;
        } else {
            *(unsigned long long *)(c + 0x10) = 0xDF000001FF0000;
            *(unsigned long long *)(c + 0x18) = 0x41;
        }
        d = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380) + 0x1C260;
        func_001050B0(d);
        *(unsigned long long *)(d + 0x10) = 0xDF000001FF0000;
        *(unsigned long long *)(d + 0x18) = 0x41;
        for (k = 0, o = 0; k < 5; k++, o += 0x70) {
            d = (u8 *)PS2_PTR(*(int *)(b + 0x2E0) + param_1 * 0x1380) + o + 0x1C030;
            func_00105A30(d, func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EED), 0);
            *(unsigned long long *)(d + 0x20) = 0x3F80000080808080;
            *(unsigned long long *)(d + 0x28) = 0x80C88;
            *(unsigned long long *)(d + 0x38) = 0x80F08;
            *(unsigned long long *)(d + 0x48) = 0x3080C88;
            *(unsigned long long *)(d + 0x58) = 0x3080F08;
            *(unsigned long long *)(d + 0x30) = 0xFFFE79007000;
            *(unsigned long long *)(d + 0x40) = 0xFFFE79007280;
            *(unsigned long long *)(d + 0x50) = 0xFFFE7AC07000;
            *(unsigned long long *)(d + 0x60) = 0xFFFE7AC07280;
            *(unsigned long long *)(d + 0x30) = 0;
            *(unsigned long long *)(d + 0x40) = 0;
            *(unsigned long long *)(d + 0x50) = 0;
            *(unsigned long long *)(d + 0x60) = 0;
        }
    }
}

/* 0x00274A20, 0x26C bytes. */
void func_00274A20(float *param_1, int param_2)
{
    float fVar4;
    float fVar5;
    float fVar6;
    int iVar1;
    int iVar2;
    int iVar3;

  
  iVar2 = -1;
  fVar4 = 1.0f - (float)(*(u8 *)(g_0076F3D5 + 0x0)) / 12.0f;
  if ((*(char *)(g_0076F3D5 + 0x1)) == '\x01') {
    iVar3 = (param_2 + 4) % 5;
  }
  else {
    iVar3 = param_2;
    if ((*(char *)(g_0076F3D5 + 0x1)) == '\x02') {
      iVar3 = (param_2 + 1) % 5;
    }
  }
  param_2 = param_2 * 0xc;
  iVar1 = iVar3 * 0xc;
  fVar6 = *(float *)((g_00410D10 + 0x0) + iVar1);
  fVar5 = *(float *)((g_00410D10 + 0x0) + param_2) - fVar6;
  if (g_0045CE24 < fVar5) {
    *param_1 = fVar4 * (fVar5 - g_0045CE20) + fVar6 + 0.0f;
  }
  else if (fVar5 < -g_0045CE24) {
    *param_1 = fVar4 * (g_0045CE20 + fVar5) + fVar6 + 0.0f;
  }
  else {
    *param_1 = fVar4 * fVar5 + fVar6 + 0.0f;
  }
  fVar5 = *param_1;
  if (fVar5 < 0.0f) {
    *param_1 = fVar5 + g_0045CE20;
  }
  else if (g_0045CE20 <= fVar5) {
    *param_1 = fVar5 - g_0045CE20;
  }
  param_1[2] = fVar4 * (*(float *)((g_00410D10 + 0x8) + param_2) - *(float *)((g_00410D10 + 0x8) + iVar1)) +
               *(float *)((g_00410D10 + 0x8) + iVar1) + 0.0f;
  if ((*(char *)(g_0076F3D5 + 0x1)) == '\x01') {
    iVar2 = 4;
  }
  else if ((*(char *)(g_0076F3D5 + 0x1)) == '\x02') {
    iVar2 = 0;
  }
  if (iVar2 == iVar3) {
    fVar4 = fVar4 * -g_0045CE20 + 2.0f;
    if (fVar4 < 0.0f) {
      fVar4 = fVar4 * -1.0f;
    }
    param_1[1] = (float)((int)(fVar4 - 1.0f) * (u32)(0.0f <= fVar4 - 1.0f)) *
                 *(float *)((g_00410D10 + 0x4) + param_2);
  }
  else {
    param_1[1] = fVar4 * (*(float *)((g_00410D10 + 0x4) + param_2) - *(float *)((g_00410D10 + 0x4) + iVar1)) +
                 *(float *)((g_00410D10 + 0x4) + iVar1) + 0.0f;
  }
  return;
}

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* MISSING ['0x43fe50'] */

/* 0x002856D0, 0x110 bytes, matching. */
extern char g_004407C8[];   /* a number format */
void func_002856D0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
  char buf[32];

  func_001204B0(buf, g_004407C8, param_1);
  if (param_6 != 0)
    func_002C5020((float)(u32)param_4, buf, param_2, param_3, param_5, 0, 6);
  else
    func_002C4F40((float)(u32)param_4, buf, param_2, param_3, param_5, 0, 6);
}

/* 0x00287280, 0x28 bytes, matching. */
void func_00287280(void)
{
  (*(u8 *)(g_00772674 + 0x0)) = 0x40;
  (*(u8 *)(g_00772674 + 0x1)) = 0x40;
  (*(u8 *)(g_00772674 + 0x2)) = 0;
  (*(u32 *)(g_00772674 + 0x4)) = 0;
  return;
}

/* 0x002874C0, 0x128 bytes, matching. Draws the eight status numbers of `param_4` (+2..) at (param_1, param_2)
 * plus the table 0x004406D0 (x, y), then, when the two records differ in level, the gains over
 * `param_3` (table 0x00440710). */
void func_002874C0(int param_1, int param_2, int *param_3, int *param_4)
{
    int k;
    u32 v;
    u32 w;
    const int *t;

    t = (const int *)g_004406D0;
    for (k = 2; k < 10; k++) {
        func_002856D0(param_4[k], param_1 + t[0], param_2 + t[1], 0xE, 0, 1);
        t += 2;
    }
    if (*param_4 - *param_3 != 0) {
        for (k = 0; k < 8; k++) {
            v = param_4[2];
            w = param_3[2];
            if (v < w)
                v = w;
            func_00287360(v - w, 0, param_1 + g_00440710[k].x, param_2 + g_00440710[k].y, 0, 0xE, 0xE, 0x80, 0);
            param_4++;
            param_3++;
        }
    }
}

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* 0x0028F860, 0x100 bytes, matching. */
void func_0028F860(u8 *param_1)
{
    u8 *b;
    int k;
    u32 u;
    int c;

    if (*(int *)(g_00669D60 + 0x58) == 2)
        k = ((int *)(g_00669D60 + 0x60))[*(int *)(g_00669D60 + 0x238) % 5];
    else
        k = *(int *)(g_00669D60 + 0x60);
    if (*(int *)(g_00669DB8 + 0x0) == 2)
        k = 0x54;
    else if (*(int *)(g_00669DB8 + 0x0) == 3)
        k = 0x55;
    b = (u8 *)PS2_PTR(*(u32 *)(g_005BA694 + 0x0)) + k * 100;
    u = 0;
    param_1[8] = 0;
    do {
        c = b[u + 0x3A];
        if (c < 0x38) {
            if (c != 4 || *(u8 *)(g_00669FB3 + 0x0) == 0) {
                param_1[param_1[8]] = c;
                param_1[8] = param_1[8] + 1;
            }
        }
        u++;
    } while (u < 8);
}

/* MISSING ['0x4114d8', '0x4114dc', '0x4114e0'] */

/* MISSING ['0x411820', '0x411824', '0x411828', '0x41182c', '0x411830', '0x411834', '0x411838', '0x41183c', '0x411840', '0x411844', '0x411848', '0x41184c', '0x411850', '0x411854', '0x411858', '0x41185c'] */

/* MISSING ['0x411890', '0x411894', '0x411898', '0x41189c'] */

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

/* 0x002A7A50, 0x9C bytes, matching. */
void func_002A7A50(void)
{
  int k;
  u8 *o;
  u32 *q;

  k = 0;
  o = g_0077C040;
  do {
    func_0014F950(o);
    k = k + 1;
    o = o + 0x170;
  } while (k < 10);
  g_0045D570 = 0;
  q = (u32 *)g_0077CEA0;
  q[0] = 0;
  q[2] = 0x11;
  q[1] = 0;
  q[3] = 0;
  q[0x12] = 0x11;
  q[0x10] = 0;
  q[0x11] = 0;
  q[0x13] = 0;
  q[0x22] = 0x11;
  q[0x32] = 0x11;
  q[0x20] = 0;
  q[0x21] = 0;
  q[0x23] = 0;
  q[0x30] = 0;
  q[0x31] = 0;
  q[0x33] = 0;
}

/* MISSING ['0x411eb0', '0x411eb4', '0x411eb8', '0x411ebc'] */

/* MISSING ['0x411ec0', '0x411ec4', '0x411ec8', '0x411ecc', '0x45cec7'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* 0x002B6000, 0x11C bytes, matching. */
void func_002B6000(u8 *param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9, int param_10)
{
    int aiStack_10[4];
    u8 * iVar1;
    unsigned long long uVar2;
    int iVar4;
    int * piVar3;

    uVar2 = func_00104E70(param_1 + *(int *)(param_1 + 8) * ((int *)(param_1 + 0x10))[(param_2 + (u8)param_10) * 2], 0x1D00, 0x3FFC, param_9);
    iVar4 = 0;
    piVar3 = aiStack_10;
    do {
        iVar1 = func_00105860(uVar2, 0);
        *piVar3 = PS2_ADDR(iVar1);
        iVar4 = iVar4 + 1;
        *(unsigned long long *)(iVar1 + 0x18) = uVar2;
        piVar3 = piVar3 + 1;
    } while (iVar4 < 3);
    func_002B5D70((unsigned char *)PS2_PTR(aiStack_10[0]), param_3, param_4, param_5, param_6, param_7, param_8);
    {
        int *q;
        int j;

        j = 0;
        q = aiStack_10;
        do {
            func_00105900((unsigned char *)PS2_PTR(*q), param_9);
            j = j + 1;
            q = q + 1;
        } while (j < 3);
    }
}

/* 0x002B9040, 0x144 bytes. */
void func_002B9040(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9)
{
    int k, y;
    struct { short x, y, w, h; } r;     /* (filled, never read) */
    u8 *p = (u8 *)&r;
    u32 n = 8;
    short w = g_0045CF2C, h = g_0045CF2E;

    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
    r.w = w;
    r.h = h + 4;
    r.y = param_3 + 6;
    r.x = param_2;
    func_001A3C20(param_2, param_3, param_4, param_5, param_6, param_7, param_8);
    func_002C99F0(param_2 + 6, param_3 + 6 + (u8)param_9 * 0x18, param_4, 0x98, 0x18, param_7, param_8);
    y = param_3 + 6;
    k = 0;
    do {
        func_001ABE40((unsigned char *)PS2_PTR(param_1), k + 3, param_2 + 0xe, y, 0, -1, -1, param_7, param_8, 0);
        k++;
        y += 0x18;
    } while (k < 8);
}

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* MISSING ['0x795790'] */

/* Five words copied as one block. */
typedef struct { int v[5]; } Words5;

/* 0x002CDD90, 0xB4 bytes, matching. */
void func_002CDD90(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    Words5 t;

    t = *(Words5 *)g_004126A0;
    if (0 < param_7) {
        func_001ABEA0((unsigned char *)PS2_PTR(param_1), (int)*(short *)PS2_PTR((g_0045CF50 + 2)) + t.v[param_7 - 1], param_2, param_3,
                      0, param_4, param_5, 0, 0, 0x18, 0x14, 0x80, param_6, 0);
    }
  return;
}
/* MISSING ['0x4126a0', '0x4126a4', '0x4126a8', '0x4126ac', '0x4126b0'] */

/* 0x002CDE50, 0xE8 bytes, matching. */
void func_002CDE50(float sx, float sy, int f, int x, int y, int z, int layer, int alpha, int on, int code)
{
    typedef struct { u32 f[5]; } Pic5;
    float pos[4];
    u8 rgba[4];
    Pic5 t;

    t = *(Pic5 *)g_004126C0;   /* picture of each code 1-5 */
    if (0 < code) {
        pos[0] = (float)x;
        pos[1] = (float)y;
        pos[2] = (float)z;
        pos[3] = 1.0f;
        rgba[0] = on != 0 ? 0x80 : 0x40;
        rgba[1] = on != 0 ? 0x80 : 0x40;
        rgba[2] = on != 0 ? 0x80 : 0x40;
        rgba[3] = (u8)alpha;
        DRAW_IMAGE_RGBA(sx, sy, (u8 *)PS2_PTR(f), t.f[code - 1] + 0x3E, pos, (const u32 *)rgba, layer, 0);
    }
}
/* MISSING ['0x4126c0', '0x4126c4', '0x4126c8', '0x4126cc', '0x4126d0'] */

/* 0x002CE030, 0x90 bytes, matching. */
void func_002CE030(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int uVar1;

  
  uVar1 = func_002CDF40((u8)param_7);
  func_001ABE40((unsigned char *)PS2_PTR(param_1),uVar1,param_2,param_3,0,param_4,param_5,0x80, param_6, 0);
  return;
}

/* 0x002D8050, 0xC bytes, matching. Sets the word at 0x00799A9C (+0x20 of the block at 0x00799A7C). */
void func_002D8050(int v)
{
    *(int *)(g_00799A7C + 0x20) = v;
}

/* 0x002D8060, 0xF4 bytes, matching. The save manager start-up. */
void func_002D8060(int param_1)
{
    u8 *s = g_00799A70;
    u8 *buf;

    func_0022D550(0);
    func_0022D590(0);
    func_002D8050(param_1);
    if (*(u32 *)(g_00799A7C + 0x20) == 0) {
#ifdef SW2E_PC
        *(u32 *)(s + 0xC) = 0x5d30d0;                /* the save image */
#else
        extern u8 g_005D30D0[];                  /* the save image */
        *(u32 *)(s + 0xC) = (u32)g_005D30D0;
#endif
    } else {
        buf = func_00102DB0(0x40, 0x97000);
        *(u32 *)(s + 0xC) = PS2_ADDR(buf);
        func_0011ED38(buf, 0, 0x97000);
        func_002D7FF0(s);
    }
    *(u32 *)(s + 0x24) = PS2_ADDR(func_00102D30(0x400));
    *(u32 *)(s + 0x10) = 0;
    *(u32 *)(s + 0x50) = 1;
    *(u32 *)(s + 0x30) = 0;
    *(u32 *)(s + 0x34) = 0;
    *(u32 *)(s + 0x38) = 0;
    *(u32 *)(s + 0x40) = 0;
    *(u32 *)(s + 0x44) = 0;
    *(u32 *)(s + 0x70) = 0;
    *(u32 *)(s + 0x7C) = 0;
    *(u32 *)(s + 0x48) = 0;
    *(u32 *)(s + 0x4C) = 0;
    *(u32 *)(s + 0x74) = 0;
    *(u32 *)(s + 0x58) = 0;
    func_00104030();
    g_0045D5EC = 0;
    *(u32 *)(s + 0x54) = func_001037F0(0);
    func_002C5A60();
}
/* MISSING ['0x45d5ec'] */

/* The save manager (0x00799A70): +0x10 its step (0x14 busy, 0x16 a question answered), +0x14 /
 * +0x18 the message and its number, +0x24 the text buffer, +0x28 the slot's kind, +0x40 a request
 * is waiting, +0x44 the answer, +0x6C, +0x70 the phase of the start-up check (0-4), +0x78 the mode
 * (0 load, 1 save, 5 none), +0x7C the function run when the message closes. */
/* 0x002DA2C0, 0x8 bytes, matching. Nothing (the save manager's draw step). */
void func_002DA2C0(void)
{
}

/* The message texts: two tables of string addresses (0x0043C130 and 0x0043C1E8, the second for
 * the other game data kind, g_0045D5EC), the same entry order in both. */
#define SV_TEXT(k) ((const char *)PS2_PTR(g_0045D5EC != 0 \
    ? ((u32 *)PS2_PTR(0x43C1E8))[k] : ((u32 *)PS2_PTR(0x43C130))[k]))
enum {
    T_LOADED = 0, T_SAVED_DATA = 1, T_UNABLE_LOAD = 7, T_NO_SAVE = 9, T_SAVED_DATA2 = 15,
    T_NO_CARD = 16, T_NO_CARD2 = 17, T_INSERT = 23, T_NO_CARD3 = 27, T_BEGIN = 40
};
#ifdef SW2E_PC
#define SV_FMT1 ((const char *)PS2_PTR(0x4426B0))   /* "%s" */
#else
extern char g_004426B0[];                        /* "%s" */
#define SV_FMT1 ((const char *)g_004426B0)
#endif
#ifdef SW2E_PC
#define SV_FMT3 ((const char *)PS2_PTR(0x4426B8))   /* two texts */
#else
extern char g_004426B8[];
#define SV_FMT3 ((const char *)g_004426B8)
#endif
#ifdef SW2E_PC
#define SV_UNIT ((const char *)PS2_PTR(0x4427B8))   /* the size unit text */
#else
extern char g_004427B8[];
#define SV_UNIT ((const char *)g_004427B8)
#endif
#ifdef SW2E_PC
#define SV_FMT2 ((const char *)PS2_PTR(0x4427C8))   /* "%s\n%s" */
#else
extern char g_004427C8[];                        /* "%s\n%s" */
#define SV_FMT2 ((const char *)g_004427C8)
#endif
extern u8 g_0076F615[];

#define SI(o) (*(int *)(s + (o)))

/* A message with a "Begin game" answer (shown with a choice), the save manager then waits. */
static void sv_ask_begin(u8 *s, int text)
{
    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, SV_TEXT(text), SV_TEXT(T_BEGIN));
    func_002D82C0(PS2_ADDR(s), 1);
    SI(0x14) = 0x16;
    SI(0x18) = 0x3B9;
    SI(0x48) = 1;
    SI(0x4C) = 1;
}

/* A plain message. */
static void sv_say(u8 *s, int text)
{
    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_TEXT(text));
    func_002D82C0(PS2_ADDR(s), 0);
}

/* A message of two texts. */
static void sv_say2(u8 *s, int a, int b)
{
    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, SV_TEXT(a), SV_TEXT(b));
    func_002D82C0(PS2_ADDR(s), 0);
}

enum { T_UNABLE_SAVE = 24, T_FREE_SPACE = 25 };    /* "You are currently unable to save. Continue?",
                                                 * "%s\nAt least %dKB of free space is required..." */
#define SV_NEED_KB 0x2A6                         /* 678 KB for a save */
char *func_001206B0(char *to, const char *from);   /* strcat */

/* Asks to go on (a message with a choice); the save manager waits for the answer. */
static inline void sv_wait_answer(u8 *s)
{
    func_002D82C0(PS2_ADDR(s), 1);
    SI(0x14) = 0x16;
    SI(0x18) = 0x3B9;
    SI(0x48) = 1;
    SI(0x4C) = 1;
    SI(0x70) = 4;
}

/* 0x002D94F0, 0x98 bytes, matching. The card's data is of another kind: begin the game anyway? */
void func_002D94F0(u8 *s)
{
    const char *a = SV_TEXT(T_SAVED_DATA2);
    const char *b = SV_TEXT(T_BEGIN);

    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
    sv_wait_answer(s);
}

/* 0x002D9590, 0xB0 bytes, matching. Not enough free space: begin the game anyway? */
void func_002D9590(u8 *s)
{
    const char *a = SV_TEXT(T_FREE_SPACE);
    const char *b = SV_TEXT(T_NO_CARD3);
    const char *c = SV_TEXT(T_BEGIN);

    func_001204B0((char *)PS2_PTR(SI(0x24)), a, b, SV_NEED_KB, c);
    sv_wait_answer(s);
}

/* Message `k` of the save manager's table (0x0043C120: "Checking the memory card...", ...); the
 * first 0x2E have a second wording for the other data kind (g_0045D5EC). */
#define SV_MSG(k) ((const char *)PS2_PTR((k) < 0x2E && g_0045D5EC != 0 \
    ? ((u32 *)g_0043C120)[(k) + 0x2E] : ((u32 *)g_0043C120)[k]))
#define M_CARD_CHANGED 1                         /* "The memory card ... was changed" (?) */
#define M_BEGIN 0x2C                             /* "Begin game?" */

/* The same for a message number known only at run time (the original tests it this way). */
#ifdef SW2E_PC
#define SV_MSG_T ((u32 *)PS2_PTR(0x43C120))
#else
#define SV_MSG_T ((u32 *)g_0043C120)
#endif
static inline const char *sv_msgv(int k)
{
    u32 r;
    int lo = k < 0x2E;

    if (lo == 0)
        r = SV_MSG_T[k];
    else if (g_0045D5EC != 0) {
        k += 0x2E;
        r = SV_MSG_T[k];
    }
    else
        r = SV_MSG_T[k];
    return (const char *)PS2_PTR(r);
}
#define SV_MSGV(k) sv_msgv(k)

/* 0x002D8950, 0x2D4 bytes, matching. The save manager while a message is up (+0x28 4 or 5 for an
 * answered message): checks that the card was not changed, then goes on to the step after the
 * message (+0x14), runs the message's function (+0x7C), or shows the next message (+0x18). */
void func_002D8950(u8 *s)
{
    int m;

    if (SI(0x28) != 4 && SI(0x28) != 5) {
        if (SI(0x4C) == 0 && func_002D8370() == 0 && func_0022DCA0() == 0) {
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(M_CARD_CHANGED));
            func_002D82C0(PS2_ADDR(s), 0);
        }
        return;
    }
    if (func_0022DCD0() == 0)
        return;
    if (SI(0x4C) != 0 || func_0022DD60() == -1 || func_0022DCA0() != 0) {
        if (SI(0x28) == 4) {
            SI(0x10) = SI(0x14);
            if (SI(0x7C) != 0)
                ((void (*)(u8 *))PS2_FUNC(SI(0x7C)))(s);
            SI(0x48) = 0;
            SI(0x4C) = 0;
        } else {
            m = SI(0x18);
            if (m < 0x3B9) {
                if (m == M_BEGIN) {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSGV(m));
                    func_002D82C0(PS2_ADDR(s), 1);
                    SI(0x14) = 0x16;
                    SI(0x18) = 0x3B9;
                    SI(0x48) = 1;
                    SI(0x70) = 4;
                    SI(0x4C) = 1;
                } else {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSGV(m));
                    func_002D82C0(PS2_ADDR(s), 0);
                    SI(0x4C) = 0;
                }
            } else {
                SI(0x10) = SI(0x14);
                if (SI(0x48) != 0) {
                    SI(0x10) = 0;
                    SI(0x70) = 0;
                    SI(0x48) = 0;
                    SI(0x34) = 0;
                }
                SI(0x4C) = 0;
            }
        }
        SI(0x7C) = 0;
    } else {
        func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(M_CARD_CHANGED));
        func_002D82C0(PS2_ADDR(s), 0);
    }
}

/* 0x002D7F80, 0xC bytes, matching. Lets the player go on without a card (+0x58). */
void func_002D7F80(u8 *s)
{
    SI(0x58) = 1;
}

/* 0x002D81D0, 0x70 bytes, matching. Cuts the message (+0x24) at its last line break. */
void func_002D81D0(u8 *s)
{
    u8 *b = (u8 *)PS2_PTR(SI(0x24));
    u8 *q = b;
    u8 *p = 0;
    int k;

    /* (the end stays null when no terminator is found in 0x400 bytes, as in the original) */
    for (k = 0; k < 0x400; k++, q++) {
        if (*q == 0) {
            p = q;
            break;
        }
    }
#ifdef SW2E_PC
    if (p == 0)
        return;
#endif
    for (; p != b; p--) {
        if (*p == '\n') {
            *p = 0;
            return;
        }
    }
}

/* 0x002D8F60, 0xB0 bytes, matching. Not enough free space: begin the game anyway? (a message with a
 * choice; the save manager then waits). */
void func_002D8F60(u8 *s)
{
    const char *a = SV_MSG(0x1D);
    const char *b = SV_MSG(0x1E);
    const char *c = SV_MSG(0x2C);

    func_001204B0((char *)PS2_PTR(SI(0x24)), a, b, SV_NEED_KB, c);
    func_002D82C0(PS2_ADDR(s), 1);
    SI(0x14) = 0x16;
    SI(0x18) = 0x3B9;
    SI(0x48) = 1;
    SI(0x70) = 4;
    SI(0x4C) = 1;
}

/* 0x002D9010, 0x2FC bytes, matching. The card's files looked at: by the check kind (+0x2C: 2 the game's
 * own start-up, 0 a save, 1 a load) a found save is read (0x002D8910, +0x44), else the matching
 * message ("not enough free space", "create new game data?", "no saved data"); returns the
 * next state (0x14 a message is up, 3 / 0x16 go on). */
int func_002D9010(u8 *s)
{
    int next;

#ifdef SW2E_PC
    next = 0x16;                         /* (left unset by the original for kinds other than 0-2) */
#endif
    if (SI(0x2C) == 2) {
        next = 0x16;
        if (func_0022DC70() >= 1) {
            func_002D8910(PS2_ADDR(s));
            SI(0x44) = 1;
            SI(0x40) = 0;
        } else if ((u32)func_0022DC40() < SV_NEED_KB) {
            if (SI(0x70) == 0) {
                func_002D8F60(s);
                next = 0x14;
                SI(0x70) = 1;
                SI(0x14) = 0;
                SI(0x7C) = PS2_CODE(func_002D7F80);
            } else if (SI(0x70) == 3) {
                func_002D8F60(s);
                next = 0x14;
            }
        } else if (SI(0x70) == 3) {
            if (SI(0x38) != 0) {
                SI(0x34) = 1;
                next = 3;
            } else {
                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0x2D));
                func_002D82C0(PS2_ADDR(s), 1);
                SI(0x14) = 3;
                SI(0x18) = 0x2C;
                SI(0x34) = 1;
                next = 0x14;
            }
        }
    } else if (SI(0x2C) == 0) {
        if (SI(0x38) != 0) {
            next = 3;
            SI(0x34) = 1;
        } else {
            if (func_0022DC70() >= 1) {
                func_002D8910(PS2_ADDR(s));
                SI(0x44) = 1;
            } else if ((u32)func_0022DC40() >= SV_NEED_KB) {
                const char *a = SV_MSG(0xD);
                const char *b = SV_MSG(0x17);

                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT3, a, b);
                func_002D82C0(PS2_ADDR(s), 1);
                SI(0x14) = 3;
                SI(0x18) = 8;
                SI(0x34) = 1;
            } else {
                const char *a = SV_MSG(0x1D);
                const char *b = SV_MSG(0x1E);

                func_001204B0((char *)PS2_PTR(SI(0x24)), a, b, SV_NEED_KB,
                              SV_UNIT);
                func_002D81D0(s);
                func_002D82C0(PS2_ADDR(s), 0);
            }
            next = 0x14;
        }
    } else if (SI(0x2C) == 1) {
        if (func_0022DC70() >= 1) {
            func_002D8910(PS2_ADDR(s));
            next = 0x14;
            SI(0x44) = 1;
        } else {
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0xD));
            func_002D82C0(PS2_ADDR(s), 0);
            next = 0x14;
        }
    }
    return next;
}

/* 0x002DA2D0, 0x5F0 bytes, matching. The save manager after a card request (0x0022DD60 -1 when it went
 * well): moves to the next state of the save (+0x10: 0 the card checked, 1 its files, then the
 * write steps up to 0x13, which marks the slot saved (0x001A1BA0 / 0x001A1B20 / 0x001A1AE0 by the
 * mode +0) and shows "data saved"), or shows why it failed (no card, other data, full, unable to
 * format / save). */
void func_002DA2D0(u8 *s)
{
    int next;
    int done;
    u32 st;

    if (func_0022DD60() == -1) {
        done = 0;
        next = 0x16;
        switch (SI(0x10)) {
        case 0:
            st = func_0022DCA0();
            func_00104030();
            g_0045D5EC = 0;
            if (st & 0x800000) {
                if (SI(0x2C) == 2) {
                    func_002D9310(s);
                } else {
                    const char *a = SV_MSG(0x1D);
                    const char *b = SV_MSG(0x15);
                    const char *c = SV_MSG(0x1B);

                    func_001204B0((char *)PS2_PTR(SI(0x24)), a, b, SV_NEED_KB, c);
                    func_002D82C0(PS2_ADDR(s), 0);
                    next = 0x14;
                }
            } else if (st & 0x400) {
                const char *a = SV_MSG(0xC);
                const char *b = SV_MSG(0x16);

                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT3, a, b);
                func_002D82C0(PS2_ADDR(s), 1);
                SI(0x18) = 7;
                SI(0x14) = 2;
                next = 0x14;
                if (SI(0x2C) == 2)
                    SI(0x18) = 0x2C;
            } else {
                next = 1;
                SI(0x3C) = func_0022DC40();
            }
            break;
        case 1:
            next = func_002D9010(s);
            break;
        case 2:
            next = 0;
            SI(0x38) = 1;
            break;
        case 3:
            next = 4;
            break;
        case 4:
            next = 5;
            break;
        case 5:
            next = 6;
            break;
        case 6:
            next = 8;
            break;
        case 8:
            next = 9;
            break;
        case 9:
            next = 10;
            break;
        case 10:
            next = 11;
            break;
        case 11:
            next = 12;
            break;
        case 12:
            next = 13;
            break;
        case 13:
            next = 14;
            break;
        case 14:
            next = 15;
            break;
        case 15:
            next = 16;
            break;
        case 16:
            next = 17;
            break;
        case 17:
            next = 18;
            break;
        case 18:
            next = 19;
            break;
        case 19:
            done = 1;
            if (SI(0) == 6 || SI(0) == 7)
                func_001A1BA0((u8 *)PS2_PTR(SI(0xC)));
            else if (SI(0) == 8 || SI(0) == 9)
                func_001A1B20((u8 *)PS2_PTR(SI(0xC)));
            else
                func_001A1AE0((u8 *)PS2_PTR(SI(0xC)));
            break;
        }
        if (done) {
            func_0023AD10(0xC, 0, 0x2CDC, 0x2CDC, 0x1000);
            next = 0x14;
            SI(0x30) = 1;
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(3));
            func_002D82C0(PS2_ADDR(s), 0);
            goto end;
        }
    } else {
        switch (SI(0x10)) {
        case 0:
            func_00104030();
            g_0045D5EC = 0;
            st = func_0022DCA0();
            if (st & 0x400000) {
                if (SI(0x2C) == 2) {
                    func_002D9400(s);
                    next = 0x14;
                    break;
                }
                {
                    const char *a = SV_MSG(0x1D);
                    const char *b = SV_MSG(0x14);
                    const char *c = SV_MSG(0x1B);

                    func_001204B0((char *)PS2_PTR(SI(0x24)), a, b, SV_NEED_KB, c);
                    func_002D82C0(PS2_ADDR(s), 0);
                }
            } else if (st & 0x40000000) {
                if (SI(0x2C) == 2) {
                    func_002D94F0(s);
                } else {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0x13));
                    func_002D82C0(PS2_ADDR(s), 0);
                }
            } else if (st & 1) {
                if (SI(0x2C) == 2) {
                    func_002D9590(s);
                } else {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0x1F));
                    func_002D82C0(PS2_ADDR(s), 0);
                }
            } else {
                if (SI(0x2C) == 2) {
                    func_002D9590(s);
                } else {
                    const char *a = SV_MSG(0x1D);
                    const char *b = SV_MSG(0x1F);
                    const char *c = SV_MSG(0x1B);

                    func_001204B0((char *)PS2_PTR(SI(0x24)), a, b, SV_NEED_KB, c);
                    func_002D82C0(PS2_ADDR(s), 0);
                }
            }
            break;
        case 2:
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(2));
            func_002D82C0(PS2_ADDR(s), 0);
            break;
        case 4:
        case 10:
        case 15:
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(6));
            func_002D82C0(PS2_ADDR(s), 0);
            break;
        default:
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0xA));
            func_002D82C0(PS2_ADDR(s), 0);
            break;
        }
        next = 0x14;
    }
end:
    SI(0x10) = next;
}

#ifdef SW2E_PC
#define SV_SIZES ((int *)PS2_PTR(0x0045CF68))
#define SV_SLOTS ((u8 *)PS2_PTR(0x00412780))
#else
extern int g_0045CF68[2];                        /* (small data) the save sizes */
extern u8 g_00412780[];                          /* the save slots (0x3C4 bytes each) */
#define SV_SIZES g_0045CF68
#define SV_SLOTS g_00412780
#endif

/* 0x002DA8C0, 0x370 bytes, matching. The save side of the save manager, one step: by its state (+0x10)
 * shows the matching message (checking / formatting / saving, "do not remove the card") and
 * starts the card request (0x0022DE00 / 0x0022DD80 / 0x0022DDC0), then passes the next request
 * kind to the card code (0x0022DD70: 0 check, 1 write, 2 / 6 done, 3 format, 5 read, 7 / 8 / 9
 * the steps, 10 none) and restarts its status. */
void func_002DA8C0(u8 *s)
{
    char buf[128];
    int code = 10;
    const char *a, *b;

    switch (SI(0x10)) {
    case 0:
        if (SI(0x2C) != 2) {
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0));
            func_002D82C0(PS2_ADDR(s), 0);
            *(u8 *)PS2_PTR(0x006934B9) = 1;
        }
        code = 0;
        break;
    case 1:
        func_002D8730(s, 0, SV_BUF(buf));
        func_0022DE50(buf);
        code = 8;
        break;
    case 2:
        a = SV_MSG(0x10);
        b = SV_MSG(0x1A);
        func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT3, a, b);
        func_002D82C0(PS2_ADDR(s), 0);
        *(u8 *)PS2_PTR(0x006934B9) = 1;
        code = 9;
        break;
    case 3:
        func_002D8730(s, 1, SV_BUF(buf));
        func_0022DE50(buf);
        a = SV_MSG(0x11);
        b = SV_MSG(0x1A);
        func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT3, a, b);
        func_002D82C0(PS2_ADDR(s), 0);
        *(u8 *)PS2_PTR(0x006934B9) = 1;
        code = 7;
        break;
    case 4:
        if (SI(0x34) == 0) {
            a = SV_MSG(0x11);
            b = SV_MSG(0x1A);
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT3, a, b);
            func_002D82C0(PS2_ADDR(s), 0);
        }
        func_002D8730(s, 2, SV_BUF(buf));
        func_0022DE00(SI(0x34) != 0 ? 0x202 : 2, buf);
        code = 1;
        *(u8 *)PS2_PTR(0x006934B9) = 1;
        break;
    case 6:
        func_002D8240((u32 *)s);
        func_0022DD80(SI(0xC), 0x97000);
        code = 5;
        break;
    case 10:
        func_002D8730(s, 3, SV_BUF(buf));
        func_0022DE00(SI(0x34) != 0 ? 0x202 : 2, buf);
        code = 1;
        break;
    case 0xC:
        func_0022DD80(SI(8), SV_SIZES[SI(0x68)]);
        code = 5;
        break;
    case 0xF:
        func_002D8730(s, 4, SV_BUF(buf));
        func_0022DE00(SI(0x34) != 0 ? 0x202 : 2, buf);
        code = 1;
        break;
    case 0x11:
        {
            u8 *r = SV_SLOTS + SI(0x68) * 0x3C4;

            r[0xEE] = 0;
            r[0xEF] = 0;
            func_0022DD80(PS2_ADDR(r), 0x3C4);
        }
        code = 5;
        break;
    case 5:
    case 0xB:
    case 0x10:
        func_0022DDC0(0, 0);
        code = 3;
        break;
    case 9:
    case 0xE:
    case 0x13:
        code = 2;
        break;
    case 8:
    case 0xD:
    case 0x12:
        code = 6;
        break;
    }
    func_0022DD70(code);
    func_0022DD50();
}

/* The message boxes' object (0x68F3E0): box n's state at +0x40D3 + n * 0x128, its answer behind. */
extern u8 g_0068F3E0[];
#define SV_BOX(n) (((u8 (*)[0x128])g_0068F3E0)[n])
static inline int sv_box_shown(int st)
{
    if (st == 1 || st == 8)
        return 1;
    return 0;
}
static inline int sv_box_up(int k)
{
    int st = SV_BOX(k)[0x40D3];

    return st != 0 || sv_box_shown(st);
}
/* Whether the step is over but the box of mode `k` is still up. */
static inline int sv_must_wait(int k, int done)
{
    return k != 5 ? done != 0 && sv_box_up(k) : 0;
}
static inline int sv_box_answer(int k)
{
    if (k == 5)
        return 0;
    return SV_BOX(k)[0x40D4];
}
/* The card holds data: a message with a choice (func_002D7EE0 when answered). */
static inline void sv_found_message(u8 *s)
{
    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0x20));
    func_002D82C0(PS2_ADDR(s), 1);
    SI(0x14) = 0;
    SI(0x10) = 0x14;
    SI(0x44) = 0;
    SI(0x18) = 0x3B9;
    SI(0x7C) = PS2_CODE(func_002D7EE0);
}

/* 0x002DAEE0, 0x4D4 bytes, matching. One step of the save manager; non-zero when it is done (and the
 * caller may go on). Runs the start-up check of the memory card in phases (+0x70): 0, 1, 2 look
 * for the game's data, 3 the other kind, 4 done. */
int func_002DAEE0(void)
{
    u8 *s = g_00799A70;
    int done = 0;
    int r;

    SI(0x28) = sv_box_answer(SI(0x78));
    if (SI(0x70) == 4) {
        if (SI(0x10) == 0x14) {
            if (SI(0x78) == 1) {
                func_002D8950(s);
            } else if (SI(0x78) == 0) {
                done = func_002D8C30(PS2_ADDR(s), 0);
            } else {
                done = 1;
            }
        } else {
            done = 1;
        }
        if (sv_must_wait(SI(0x78), done)) {
            done = 0;
            SI(0x10) = 0x16;
        }
        return done;
    }
    if (SI(0x40) != 0) {
        func_002D8EE0(PS2_ADDR(s));
    } else if (SI(0x10) == 0x14) {
        if (SI(0x78) == 1) {
            func_002D8950(s);
        } else if (SI(0x78) == 0) {
            done = func_002D8C30(PS2_ADDR(s), 0);
        } else if (SI(0x6C) == 0) {
            if (SI(0x70) == 0)
                func_002D83E0(s, 1);
            else if (SI(0x70) == 3)
                func_002D83E0(s, 2);
        } else if (func_0022DCD0() != 0) {
            func_002D8480(s);
        }
    } else if (SI(0x10) == 0x16) {
        if (SI(0x70) == 0) {
            if (SI(0x44) == 0) {
                SI(0x10) = 0;
                SI(0x70) = 1;
            } else {
                SI(0x10) = 0x14;
                SI(0x40) = 1;
            }
            SI(0x44) = 0;
        } else if (SI(0x70) == 1) {
            if (SI(0x44) == 0)
                SI(0x10) = 0;
            else
                sv_found_message(s);
            func_002DBAA0();
            SI(0x44) = 0;
            SI(0x70) = 2;
        } else if (SI(0x70) == 2) {
            if (SI(0x44) == 0)
                SI(0x10) = 0;
            else
                sv_found_message(s);
            func_002DBAA0();
            SI(0x44) = 0;
            SI(0x70) = 3;
        }
    } else {
        r = func_0022DD60();
        if (r == -1 || r == 2) {
            if (SI(0x70) == 3)
                func_002DA8C0(s);
            else
                func_002D9EE0(s);
        }
        if (func_0022DCD0() != 0) {
            if (SI(0x70) == 3)
                func_002DA2D0(s);
            else
                func_002D9640(s);
        }
    }
    if (sv_must_wait(SI(0x78), done)) {
        done = 0;
        SI(0x70) = 4;
    }
    return done;
}

/* 0x002D9640, 0x898 bytes, matching. The load side of the start-up check, one step: reads the memory
 * card's state (func_0022DCA0) and the save's, and shows the matching message. Steps (+0x10):
 * 0 look at the card, 1 its files, 4 / 5 / 7 the load, 9 the data checked; 0x14 a message is up,
 * 0x16 done. +0x2C is the kind of check (2: the game's own), +0x58 set when the player may go on
 * without a card. */
void func_002D9640(u8 *s)
{
    int next = 0x16;
    u32 st;

    if (func_0022DD60() == -1) {
        switch (SI(0x10)) {
        case 0:
            func_00104030();
            g_0045D5EC = 0;
            st = func_0022DCA0();
            if (st & 0x800000) {
                if (SI(0x58) == 0) {
                    if (SI(0x2C) != 2) {
                        const char *a = SV_MSG(0x15);
                        const char *b = SV_MSG(0x1B);

                        func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
                        func_002D82C0(PS2_ADDR(s), 0);
                    } else {
                        func_002D9310(s);
                    }
                }
                if (SI(0x58) != 0) {
                    SI(0x70) = 4;
                    next = 0x16;
                } else {
                    next = 0x14;
                }
            } else if (st & 0x400) {
                if (SI(0x2C) != 2) {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0xD));
                    func_002D82C0(PS2_ADDR(s), 0);
                    next = 0x14;
                }
            } else {
                next = 1;
            }
            break;
        case 1:
            next = func_002D9010(s);
            break;
        case 4:
            next = 5;
            break;
        case 5:
            next = 7;
            break;
        case 7:
            next = 9;
            break;
        case 9:
            if (((u16 *)PS2_PTR(SI(0xC)))[2] != 0x67) {
                if (SI(0) == 0) {
                    const char *a = SV_MSG(5);
                    const char *b = SV_MSG(0x2C);

                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
                    func_002D82C0(PS2_ADDR(s), 1);
                    SI(0x14) = 0x16;
                    SI(0x18) = 0x3B9;
                    SI(0x48) = 1;
                    SI(0x4C) = 1;
                    next = 0x14;
                } else {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(5));
                    func_002D82C0(PS2_ADDR(s), 0);
                    next = 0x14;
                }
            } else if (func_002DAE60((u8 *)PS2_PTR(SI(0xC)), 0) != 0) {
                func_001A1AE0((u8 *)PS2_PTR(SI(0xC)));
                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(4));
                func_002D82C0(PS2_ADDR(s), 0);
                func_0019F550();
                SI(0x30) = 1;
                next = 0x14;
                g_0076F615[0] = !func_002EFBB0() != 0;
                func_00160010(1);
            } else {
                if (SI(0) == 0) {
                    const char *a = SV_MSG(5);
                    const char *b = SV_MSG(0x2C);

                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
                    func_002D82C0(PS2_ADDR(s), 1);
                    SI(0x14) = 0x16;
                    SI(0x18) = 0x3B9;
                    SI(0x48) = 1;
                    SI(0x4C) = 1;
                    next = 0x14;
                } else {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(5));
                    func_002D82C0(PS2_ADDR(s), 0);
                    next = 0x14;
                }
            }
            SI(0x70) = 4;
            break;
        }
    } else if (SI(0x2C) == 2) {
        if (SI(0x58) == 0) {
            switch (SI(0x10)) {
            case 0:
                st = func_0022DCA0();
                func_00104030();
                g_0045D5EC = 0;
                if (st & 0x400000) {
                    func_002D9400(s);
                } else if (st & 0x40000000) {
                    func_002D94F0(s);
                } else {
                    func_002D9590(s);
                }
                break;
            case 4:
                if (SI(0) == 0) {
                    const char *a = SV_MSG(5);
                    const char *b = SV_MSG(0x2C);

                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
                    func_002D82C0(PS2_ADDR(s), 1);
                    SI(0x14) = 0x16;
                    SI(0x18) = 0x3B9;
                    SI(0x48) = 1;
                    SI(0x4C) = 1;
                    SI(0x70) = 4;
                } else {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(5));
                    func_002D82C0(PS2_ADDR(s), 0);
                    SI(0x70) = 4;
                }
                break;
            default:
                if (SI(0) == 0) {
                    const char *a = SV_MSG(0xB);
                    const char *b = SV_MSG(0x2C);

                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
                    func_002D82C0(PS2_ADDR(s), 1);
                    SI(0x14) = 0x16;
                    SI(0x18) = 0x3B9;
                    SI(0x48) = 1;
                    SI(0x4C) = 1;
                    SI(0x70) = 4;
                } else {
                    func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0xB));
                    func_002D82C0(PS2_ADDR(s), 0);
                    SI(0x70) = 4;
                }
                break;
            }
            next = 0x14;
        }
    } else {
        switch (SI(0x10)) {
        case 0:
            func_00104030();
            g_0045D5EC = 0;
            st = func_0022DCA0();
            if (st & 0x400000) {
                const char *a = SV_MSG(0x14);
                const char *b = SV_MSG(0x1B);

                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
                func_002D82C0(PS2_ADDR(s), 0);
            } else if (st & 0x40000000) {
                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0x13));
                func_002D82C0(PS2_ADDR(s), 0);
            } else if (st & 1) {
                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0x1F));
                func_002D82C0(PS2_ADDR(s), 0);
            } else {
                const char *a = SV_MSG(0x1F);
                const char *b = SV_MSG(0x1B);

                func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT2, a, b);
                func_002D82C0(PS2_ADDR(s), 0);
            }
            break;
        case 4:
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(5));
            func_002D82C0(PS2_ADDR(s), 0);
            break;
        default:
            func_001204B0((char *)PS2_PTR(SI(0x24)), SV_FMT1, SV_MSG(0xB));
            func_002D82C0(PS2_ADDR(s), 0);
            break;
        }
        next = 0x14;
    }
    SI(0x10) = next;
}

/* 0x002DB700, 0x4C bytes, matching. */
void func_002DB700(void)
{
  switch (g_0045D5FC) {
  case 1:
  case 2:
  case 3:
    func_003BFD80();
    break;
  }
}

/* 0x002DBAF0, 0x80 bytes, matching. */
float func_002DBAF0(float param_1, float param_2)
{
  g_7000015C = g_7000015C * 0x41c64e6d + 0x3039;
  {
    float r = (float)(g_7000015C >> 0x10 & 0xFFFF);
    float d = param_2 - param_1;

    return param_1 + (d * r) / 65535.0f;
  }
}

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* 0x002E6510, 0x54 bytes, matching. */
int func_002E6510(float param_1)
{
    float *s = (float *)g_007A05A0;
    int r;

    if (*(u32 *)(g_007A05A0 + 0xC) == 0) {
        r = 0;
    } else {
        s[0] = s[0] + param_1;
        s[1] = s[1] + param_1;
        r = s[0] < 200.0f ? 1 : 0;
    }
    return r;
}
/* MISSING ['0x7a05a0', '0x7a05a4'] */

/* 0x002E65D0, 0x1B8 bytes, matching. */
void func_002E65D0(void)
{
  float *s = (float *)g_007A05A0;
  int x, y, w, h;

  if (*(u32 *)(g_007A05A0 + 0xC) != 0) {
    func_002E6570();
    x = 0x158;
    y = 0x6C;
    if (s[0] < 12.0f) {
      w = (int)(s[0] * 153.6f / 12.0f);
      h = (int)(s[0] * 44.8f / 12.0f);
      x += (0x99 - w) >> 1;
      y += (0x2C - h) >> 1;
    } else if (188.0f < s[0]) {
      w = (int)((200.0f - s[0]) * 153.6f / 12.0f);
      h = (int)((200.0f - s[0]) * 44.8f / 12.0f);
      x += (0x99 - w) >> 1;
      y += (0x2C - h) >> 1;
    } else {
      w = 0x99;
      h = 0x2C;
    }
    g_0045D470 = 2;
    func_002E6070(x, y, w, h);
    func_00191240(4);
    func_00195CE0();
    func_001F5150();
    func_0017A530();
    func_002E5F80(x, y, w, h, 0xFFF5);
    *(int *)g_0045D2C0 = g_0045D620;
  }
}
/* MISSING ['0x7a05a0'] */

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

/* 0x002EF280, 0x78 bytes, matching. */
void func_002EF280(void)
{
    u8 b;

    func_003B2250();
    g_007A22B8[1] = func_001AE550(1.0f, g_007A2034, 0, &b, 0);   /* = g_007A22BC */
    if (g_007A22B8[0] < 0x1E) {
        g_007A22BC[0] = 1;
        g_007A22B8[0]++;
    } else {
        g_007A22BC[0] = 0;
    }
}

/* 0x002EF7F0, 0x78 bytes, matching. */
void func_002EF7F0(void)
{
    u8 b;

    func_00395460();
    g_007A22B8[1] = func_001AE550(1.0f, g_007A2034, 0, &b, 0);   /* = g_007A22BC */
    if (g_007A22B8[0] < 0x1E) {
        g_007A22BC[0] = 1;
        g_007A22B8[0]++;
    } else {
        g_007A22BC[0] = 0;
    }
}

/* 0x002EF870, 0x78 bytes, matching. */
void func_002EF870(void)
{
    u8 b;

    func_00397A10();
    g_007A22B8[1] = func_001AE550(1.0f, g_007A2034, 0, &b, 0);   /* = g_007A22BC */
    if (g_007A22B8[0] < 0x1E) {
        g_007A22BC[0] = 1;
        g_007A22B8[0]++;
    } else {
        g_007A22BC[0] = 0;
    }
}

/* 0x002EF8F0, 0x7C bytes, matching. */
void func_002EF8F0(void)
{
    u8 b;

    g_007A22B8[1] = func_001AE550(1.0f, g_007A2034, 0, &b, 0);   /* = g_007A22BC */
    if (g_007A22B8[0] < 0x18) {
        g_007A22BC[0] = 1;
        g_007A22B8[0]++;
    } else {
        g_007A22BC[0] = 0;
    }
    func_0039F590();
}

/* 0x002EF970, 0x7C bytes, matching. */
void func_002EF970(void)
{
    u8 b;

    g_007A22B8[1] = func_001AE550(1.0f, g_007A2034, 0, &b, 0);   /* = g_007A22BC */
    if (g_007A22B8[0] < 0x12) {
        g_007A22BC[0] = 1;
        g_007A22B8[0]++;
    } else {
        g_007A22BC[0] = 0;
    }
    func_003E7C10();
}

/* 0x002EF9F0, 0x7C bytes, matching. */
void func_002EF9F0(void)
{
    u8 b;

    g_007A22B8[1] = func_001AE550(1.0f, g_007A2034, 0, &b, 0);   /* = g_007A22BC */
    if (g_007A22B8[0] < 0x12) {
        g_007A22BC[0] = 1;
        g_007A22B8[0]++;
    } else {
        g_007A22BC[0] = 0;
    }
    func_003F93B0();
}

/* MISSING ['0x45cff0', '0x45cff4', '0x45cff8', '0x45cffc', '0x45d6ec'] */

/* MISSING ['0x45d73c'] */

/* MISSING ['0x45d730'] */

/* 0x00373A70, 0xF0 bytes, matching. */
void func_00373A70(void)
{
  int v = -1;

  switch (*(u32 *)g_007B98A4) {
  case 10:
  case 11:
    v = 0x1B;
    break;
  case 0x13:
    v = 0x29;
    break;
  case 0x14:
    v = 0x2A;
    break;
  case 0x15:
    v = 0x2B;
    break;
  case 0x16:
    v = 0x2C;
    break;
  case 0x17:
    v = 0x2D;
    break;
  case 0x18:
    v = 0x14;
    break;
  case 0x19:
    v = 0x15;
    break;
  case 0:
    v = 0x21;
    break;
  case 1:
    v = 0x22;
    break;
  case 2:
    v = 0x23;
    break;
  case 3:
    v = 0x24;
    break;
  case 0xC:
    v = 0x25;
    break;
  case 0xD:
    v = 0x26;
    break;
  case 0xE:
    v = 0x27;
    break;
  case 0xF:
    v = 0x28;
    break;
  case 0x11:
    v = 0x1F;
    break;
  case 0x12:
    v = 0x20;
    break;
  }
  if (-1 < v)
    func_003838B0(PS2_ADDR(func_003725A0(v)), 1);
}

/* MISSING ['0x417468', '0x41746c', '0x417470'] */

/* 0x003823B0, 0x54 bytes, matching. */
void func_003823B0(void)
{
    int r[5];                             /* x, y, w, h, alpha? */

  r[0] = 0x168;
  r[1] = 0x142;
  r[2] = 0xb8;
  r[4] = 0x80;
  r[3] = 0;
  func_003DC090(1, (void *)r);
  func_003DC0E0(1,2,1);
  return;
}

/* 0x00382D80, 0x2C4 bytes, matching. A 3 x 3 frame of 8-pixel corner / edge pieces (w x h inside). */
void func_00382D80(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int w = param_6 - 0x10;
    int h = param_7 - 0x10;
    int x2;
    int y2;

    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, param_2, param_3, param_4, 8, 8, 0, 0, 8, 8, 0x80, param_5, 0);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, param_2 + 8, param_3, param_4, w, 8, 8, 0, 8, 8, 0x80, param_5, 0);
    x2 = param_2 + 8 + w;
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, x2, param_3, param_4, 8, 8, 0x10, 0, 8, 8, 0x80, param_5, 0);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, param_2, param_3 + 8, param_4, 8, h, 0, 8, 8, 8, 0x80, param_5, 0);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, param_2 + 8, param_3 + 8, param_4, w, h, 8, 8, 8, 8, 0x80, param_5, 0);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, x2, param_3 + 8, param_4, 8, h, 0x10, 8, 8, 8, 0x80, param_5, 0);
    y2 = param_3 + 8 + h;
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, param_2, y2, param_4, 8, 8, 0, 0x10, 8, 8, 0x80, param_5, 0);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, param_2 + 8, y2, param_4, w, 8, 8, 0x10, 8, 8, 0x80, param_5, 0);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1), 0x5e, x2, y2, param_4, 8, 8, 0x10, 0x10, 8, 8, 0x80, param_5, 0);
}

/* 0x0038F740, 0x284 bytes, matching. */
void func_0038F740(void)
{
    struct { short s[4]; u8 pad[7]; u8 a; } zb_10;
    int zb_20[4];
    u8 *iVar1;
    int iVar4;
    int *piVar2;
    int uVar3;

    iVar1 = func_00390940();
    piVar2 = (int *)func_0038F5C0();
    iVar4 = piVar2[*piVar2 + 7];
    switch (iVar4) {
    case 0x19:
        iVar4 = 8;
        break;
    case 0x1a:
        iVar4 = 0xd;
        break;
    case 0x1b:
        iVar4 = 0xe;
        break;
    case 0x1c:
        iVar4 = 0xc;
        break;
    case 0x1d:
        iVar4 = 0xf;
        break;
    }
    func_003A9030(0);
    func_003A7C10();
    func_003A78E0(iVar4, 0x1f, 1);
    func_003A7360();
    func_00375F90();
    if (2 < *(int *)(iVar1 + 0x8e6c) && *(int *)(iVar1 + 0x8e6c) < 6) {
        func_001AE550(1.0f, piVar2 + 0x2c, zb_10.s, &zb_10.a, 0);
        *(u32 *)((u8 *)zb_20 + 0x8) = 0;
        *(u32 *)((u8 *)zb_20 + 0xc) = 0;
        *(float *)((u8 *)zb_20 + 0) = (float)(int)zb_10.s[0];
        *(float *)((u8 *)zb_20 + 4) = (float)(int)zb_10.s[1];
        func_001ABB90(1.0f, 1.0f, (unsigned char *)PS2_PTR(*(u32 *)(iVar1 + 0x8ebc)), piVar2[2] + 0xe, (float *)zb_20,
                      zb_10.a, 3, 0);
        func_001AE550(1.0f, piVar2 + 0x40, zb_10.s, &zb_10.a, 0);
        uVar3 = func_003B23C0(piVar2[2]);
        func_001ABE40((unsigned char *)PS2_PTR(*(u32 *)(iVar1 + 0x8ebc)), uVar3, zb_10.s[0], zb_10.s[1], 0,
                      zb_10.s[2], zb_10.s[3], zb_10.a, 0, 0);
    }
    if (3 < *(int *)(iVar1 + 0x8e6c) && *(int *)(iVar1 + 0x8e6c) < 6) {
        func_001AE550(1.0f, piVar2 + 0x4f, zb_10.s, &zb_10.a, 0);
        *(u32 *)((u8 *)zb_20 + 0x8) = 0;
        *(u32 *)((u8 *)zb_20 + 0xc) = 0;
        *(float *)((u8 *)zb_20 + 0) = (float)(int)zb_10.s[0];
        *(float *)((u8 *)zb_20 + 4) = (float)(int)zb_10.s[1];
        uVar3 = piVar2[5];
        func_001ABB90(1.0f, 1.0f, (unsigned char *)PS2_PTR(*(u32 *)(iVar1 + 0x8ebc)), piVar2[0x54] + uVar3,
                      (float *)zb_20, zb_10.a, 3, 0);
    }
}

/* MISSING ['0x7ba7f8'] */

extern char g_00459B10[];   /* format of the number below */

/* 0x00395AC0, 0x1C8 bytes, matching. Draws the chosen entry's header box at the window place 0x007BA850
 * (+0 x, +2 y, +0xC alpha): its two sprites, the frame, the name (func_00372890) and its number
 * (+0x24, shown from 1). */
void func_00395AC0(void)
{
    u8 *r = func_00397160();

    if (r != 0) {
        char text[16];
        int i;
        int x;
        int y;
        int sx;

        x = *(short *)(g_007BA850 + 0) - 0x10;
        y = *(short *)(g_007BA850 + 2) - 0x62;
        for (i = 0, sx = x + 0x18; i < 2; i++, sx += 0xA6)
            func_001ABE40((u8 *)PS2_PTR(*(u32 *)(r + 0x14)), i + 2, sx, y + 0x40, 0, 0x10, 0x18,
                          g_007BA850[0xC], 2, 0);
        func_002C7310(x + 0x18, y + 0x40, 0, 0xB6, 0x18, g_007BA850[0xC], 0);
        g_0056CCA4[0x24] = g_007BA850[0xC];
        g_0056CCA4[0x25] = g_007BA850[0xC];
        g_0056CCA4[0x26] = g_007BA850[0xC];
        g_0056CCA4[0x27] = g_007BA850[0xC];
        *(u32 *)(g_0056CCA4 + 0x0) = 6;
        *(u32 *)(g_0056CCA4 + 0x4) = 6;
        *(u32 *)(g_0056CCA4 + 0x8) = 6;
        *(u32 *)(g_0056CCA4 + 0xC) = 6;
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41A00000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41A00000;
        func_00146270((const u8 *)func_00372890(), x + 0x46, y + 0x42, 1, 0);
        *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
        *(u32 *)(g_0056CCA4 + 0x0) = 5;
        *(u32 *)(g_0056CCA4 + 0x4) = 5;
        *(u32 *)(g_0056CCA4 + 0x8) = 5;
        *(u32 *)(g_0056CCA4 + 0xC) = 5;
        func_001204B0(text, g_00459B10, *(int *)(r + 0x24) + 1, 4);
        func_002C4F40(20.0f, text, x + 0x7C, y + 0x42, 1, 0, 6);
    }
}

/* 0x00398D60, 0x164 bytes. */
void func_00398D60(int param_1, int param_2, int param_3)
{
    u8 a;
    int y;
    int x;
    u8 *p;

    func_00106C90(*(unsigned long long *)PS2_PTR(0x0068F0F8), 0x3F5B);
    a = func_002C5AE0(g_00799A20);
    y = param_2 + ((int *)PS2_PTR(0x00459B64))[param_3 * 2] - 4;
    x = param_1 + ((int *)PS2_PTR(0x00459B60))[param_3 * 2] - 4;
    func_001ABE40(func_0030D7D0(), 0x59, x, func_00397B00(y), 0, 0xA0, 0x1C, 0x80, 1, 0);
    p = func_001050F0();
    *(unsigned long long *)(p + 0x10) = 0x48;
    *(unsigned long long *)(p + 0x18) = 0x43;
    func_00105230(p, 1);
    func_001ABE40(func_0030D7D0(), 0x59, x, func_00397B00(y), 0, 0xA0, 0x1C, a, 1, 0);
    p = func_001050F0();
    *(unsigned long long *)(p + 0x10) = (unsigned long long)0x80 << 32 | 0x44;
    *(unsigned long long *)(p + 0x18) = 0x43;
    func_00105230(p, 1);
}

/* 0x0039BD40, 0x74 bytes, matching. */
void func_0039BD40(void)
{
    u32 r[5];
    u8 *e;

    e = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6ac));
    *(u32 *)(e + 8) = 0xffffffff;
    *(u16 *)(e + 0x1e) = 0;
    *(u16 *)(e + 0x1c) = 0;
    r[0] = 8;
    r[1] = 0x54;
    r[2] = 0x8e;
    r[3] = 0x16;
    r[4] = 0x80;
    func_003DC090(0xc, (void *)r);
  func_003DC0E0(0xc,1,10);
  return;
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
/* 0x003A3F20, 0x8C0 bytes, matching. Marks the gallery entries met so far (func_003A3EC0): the
 * player's clan (0.., 0x1C..), the officers of three lists, the events, the bonds (func_003A2910)
 * and the groups that need several entries. 1 when an entry was added. */
int func_003A3F20(void)
{
    u16 first[28] = {               /* the officers of entries 0x38.., 0x54.. and 0x70.. */
        0x87, 0x92, 0x9F, 0xAE, 0xCB, 0xC2, 0xC4, 0xD3, 0xCB, 0xD3, 0x9F, 0xDF, 0xE2, 0xAE,
        0x105, 0x110, 0x105, 0x121, 0xC2, 0x12C, 0x13E, 0x13E, 0x121, 0x110, 0xDF, 0x165, 0x165,
        0x16A,
    };
    u16 second[28] = {
        0x91, 0x100, 0xBB, 0xB1, 0xBB, 0xDA, 0xC7, 0xC8, 0xD0, 0x149, 0xDA, 0x168, 0xC8, 0xF9,
        0x100, 0x10B, 0x91, 0x133, 0xC7, 0x133, 0x168, 0xD0, 0x149, 0x155, 0xF9, 0x166, 0x155,
        0x168,
    };
    u16 third[28] = {
        0x14E, 0x9B, 0xA6, 0xA6, 0xBC, 0xC3, 0xC6, 0xBC, 0xD1, 0x148, 0xD7, 0x156, 0xC3, 0xC6,
        0x10F, 0x10F, 0x11D, 0x11D, 0x14E, 0xD7, 0xD1, 0x9B, 0x14E, 0x156, 0x159, 0x163, 0xE1,
        0x16B,
    };
    int events[29] = {              /* the events of entries 0x8C.. */
        0x3, 0x7, 0xB, 0xF, 0x13, 0x17, 0x1B, 0x1F, 0x23, 0x27, 0x2B, 0x2F, 0x33, 0x37, 0x3B,
        0x3F, 0x43, 0x47, 0x4B, 0x4F, 0x53, 0x57, 0x5B, 0x5F, 0x63, 0x67, 0x6B, 0x6F, 0x73,
    };
    int before[200];
    int i;
    int changed;
    int *p;

    changed = 0;

    i = 0;
    p = before;
    do {
        *p = func_003A1930(i);
        i++;
        p++;
    } while (i < 200);
    for (i = 0; i < 28; i++) {
        int who;

        if (func_00327D50() == func_002F4080(i)) {
            func_003A3EC0(i, 1);
            func_003A3EC0(i + 0x1C, 1);
        }
        who = first[i];
        if (func_00329540(who) != 0 || func_003A1C60(who - 0x87) != 0)
            func_003A3EC0(i + 0x38, 1);
        who = second[i];
        if (func_00329540(who) != 0 || func_003A1C60(who - 0x87) != 0)
            func_003A3EC0(i + 0x54, 1);
        who = third[i];
        if (func_00329540(who) != 0 || func_003A1C60(who - 0x87) != 0)
            func_003A3EC0(i + 0x70, 1);
    }
    {
        int *p;
        int k;

        k = 0;
        p = events;
        do {
            if (func_0036D2E0() != 0 && func_00328C00(*p) != 0)
                func_003A3EC0(k + 0x8C, 1);
            k++;
            p++;
        } while (k < 29);
    }
    {
        int k;

        k = 0;
        do {
            if (func_003A2910(0x1A, k) != 0 || func_003A2910(0x15, k) != 0)
                func_003A3EC0(0xA9, 1);
            if (func_003A2910(0x8, k) != 0)
                func_003A3EC0(0xAA, 1);
            if (func_003A2910(0x1, k) != 0)
                func_003A3EC0(0xAB, 1);
            if (func_003A2910(0x11, k) != 0 || func_003A2910(0x1D, k) != 0)
                func_003A3EC0(0xAC, 1);
            if (func_003A2910(0xD, k) != 0)
                func_003A3EC0(0xAD, 1);
            if (func_003A2910(0xC, k) != 0)
                func_003A3EC0(0xAE, 1);
            if (func_003A2910(0x4, k) != 0)
                func_003A3EC0(0xAF, 1);
            if (func_003A2910(0x7, k) != 0 || func_003A2910(0x17, k) != 0)
                func_003A3EC0(0xB0, 1);
            if (func_003A2910(0x16, k) != 0 || func_003A2910(0x19, k) != 0 ||
                func_003A2910(0x5, k) != 0)
                func_003A3EC0(0xB1, 1);
            if (func_003A2910(0x18, k) != 0)
                func_003A3EC0(0xB2, 1);
            if (func_003A2910(0xB, k) != 0)
                func_003A3EC0(0xB3, 1);
            if (func_003A2910(0x14, k) != 0)
                func_003A3EC0(0xB4, 1);
            if (func_003A2910(0x12, k) != 0 || func_003A2910(0x1C, k) != 0)
                func_003A3EC0(0xB5, 1);
            if (func_003A2910(0x3, k) != 0)
                func_003A3EC0(0xB6, 1);
            if (func_003A2910(0x6, k) != 0)
                func_003A3EC0(0xB7, 1);
            if (func_003A2910(0xA, k) != 0)
                func_003A3EC0(0xB8, 1);
            if (func_003A2910(0x2, k) != 0)
                func_003A3EC0(0xB9, 1);
            if (func_003A2910(0xF, k) != 0 || func_003A2910(0x13, k) != 0)
                func_003A3EC0(0xBA, 1);
            if (func_003A2910(0x10, k) != 0)
                func_003A3EC0(0xBB, 1);
            if (func_003A2910(0x1B, k) != 0)
                func_003A3EC0(0xBC, 1);
            if (func_003A2910(0x0, k) != 0)
                func_003A3EC0(0xBD, 1);
            if (func_003A2910(0x9, k) != 0)
                func_003A3EC0(0xBE, 1);
            if (func_003A2910(0xE, k) != 0)
                func_003A3EC0(0xBF, 1);
            k++;
        } while (k < 2);
    }
    {
        int all = 1;
        int k;

        k = 0xAA;
        do {
            if (func_003A17A0(k) == 0)
                all = 0;
            k++;
        } while (k <= 0xBF);
        if (all)
            func_003A3EC0(0xC0, 1);
    }
    if (func_003A17A0(0x8C) != 0 && func_003A17A0(0x90) != 0 &&
            func_003A17A0(0x94) != 0 && func_003A17A0(0xA1) != 0)
        func_003A3EC0(0xC1, 1);
    if (func_003A17A0(0x95) != 0 && func_003A17A0(0x97) != 0 &&
            func_003A17A0(0x9A) != 0 && func_003A17A0(0x9B) != 0)
        func_003A3EC0(0xC2, 1);
    if (func_003A17A0(0x8E) != 0 && func_003A17A0(0x8F) != 0 &&
            func_003A17A0(0x91) != 0 && func_003A17A0(0x96) != 0)
        func_003A3EC0(0xC3, 1);
    if (func_003A17A0(0x8C) != 0 && func_003A17A0(0xA1) != 0 && func_003A17A0(0xA4) != 0)
        func_003A3EC0(0xC4, 1);
    if (func_003A17A0(0x90) != 0 && func_003A17A0(0x95) != 0 &&
            func_003A17A0(0xA1) != 0 && func_003A17A0(0xA4) != 0)
        func_003A3EC0(0xC5, 1);
    if (func_003A17A0(0x8E) != 0 && func_003A17A0(0x91) != 0 &&
            func_003A17A0(0x99) != 0 && func_003A17A0(0x9C) != 0 &&
            func_003A17A0(0x9D) != 0 && func_003A17A0(0x9E) != 0)
        func_003A3EC0(0xC6, 1);
    {
        int k;
        int all;

        all = 1;
        k = 0;
        do {
            if (func_003A17A0(k) == 0)
                all = 0;
            k++;
        } while (k <= 198);
        if (all)
            func_003A3EC0(199, 1);
    }
    {
        int *p;
        int k;

        k = 0;
        p = before;
        do {
            if ((*p == 0 && func_003A1930(k) != 0) || (*p != 0 && func_003A1930(k) == 0)) {
                changed = 1;
                break;
            }
            k++;
            p++;
        } while (k < 200);
    }
    return changed;
}
#pragma pop

/* 0x003AC7E0, 0x18C bytes. A time score from the battle clock (0x00669FA0, frames) and its limit
 * (0x00669F9C): 100 per 15000 frames, minus 50 per 3000 frames of the limit past that; 0 when
 * the record from func_0021A630 has no +0x1664; at most 9999. */
int func_003AC7E0(void)
{
    u8 *o = func_0021A630();
    int clock = g_00669FA0[0];
    int t = clock / 60 / 50 / 5;
    int score = t * 100;
    int u;

    if (clock < (g_00669F9C[0] > 0 ? g_00669F9C[0] : 0))
        u = clock;
    else
        u = g_00669F9C[0] > 0 ? g_00669F9C[0] : 0;
    u = u / 60 / 50;
    if (t < u)
        score -= (u - t) * 50;
    if (*(int *)(o + 0x1664) == 0)
        score = 0;
    if ((score > 0 ? score : 0) > 9999)
        score = 9999;
    else
        score = score > 0 ? score : 0;
    return score;
}

/* 0x003AFE50, 0x120 bytes, matching. */
float func_003AFE50(u8 *o)
{
    u8 *u = PS2_LOADP(u8 *, (o + 0x10)), *g;
    float v = (float)*(short *)(o + 0x8A) * *(float *)(o + 0x98);

    if (u != 0) {
        u32 side = u[0x79];

        if ((*(u32 *)(o + 0xB8) & 0xC) != 0 && func_0036F520(side, 0x15) != 0)
            v = v * 0.5f;
        g = func_0034A740(u);
        if (g != 0 && func_0033B050((u8 **)g) != 0) {
            if (func_00338410((g - g_006A1D58) / 0x68)[0x27] == 0)
                v = v * 2.0f;
        }
    }
    if (g_00669D81[0] >= 2 && (*(u32 *)(o + 0xB8) & 0xC) != 0)
        v = v * func_003E6DF0(o);
    return v;
}

/* 0x003AFF70, 0x124 bytes, matching. */
float func_003AFF70(u8 *o)
{
    u8 *u = PS2_LOADP(u8 *, (o + 0x10)), *g;
    float v = (float)*(short *)(o + 0x8C) * *(float *)(o + 0x9C);

    if (u != 0) {
        u32 side = u[0x79];

        if ((*(u32 *)(o + 0xB8) & 0xC) != 0 && func_0036F520(side, 0x15) != 0)
            v = v * 0.5f;
        g = func_0034A740(u);
        if (g != 0 && func_0033B050((u8 **)g) != 0) {
            if (func_00338410((g - g_006A1D58) / 0x68)[0x27] == 1)
                v = v * 2.0f;
        }
    }
    if (g_00669D81[0] >= 2 && (*(u32 *)(o + 0xB8) & 0xC) != 0)
        v = v * func_003E6DF0(o);
    return v;
}

/* 0x003B3A60, 0x2E4 bytes, matching. Draws a frame of the parts of image 1 (lit) or 2 at (x, y), ow x oh:
 * corners, sides and middle. */
#pragma push
#pragma opt_propagation off
void func_003B3A60(int x, int y, int z, int layer, int ow, int oh, int on)
{
    int w;
    int h;
    int img;
    int x2;
    int y2;

    h = oh - 0x20;
    w = ow - 0x20;
    img = 2;
    if (on != 0)
        img = 1;
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x, y, z, 0x10, 0x10, 0, 0, 0x10, 0x10, 0x80, layer, 0);
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x + 0x10, y, z, w, 0x10, 0x10, 0, 8, 0x10, 0x80, layer, 0);
    x2 = x + 0x10 + w;
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x2, y, z, 0x10, 0x10, 0x18, 0, 0x10, 0x10, 0x80, layer, 0);
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x, y + 0x10, z, 0x10, h, 0, 0x10, 0x10, 8, 0x80, layer, 0);
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x + 0x10, y + 0x10, z, w, h, 0x10, 0x10, 8, 8, 0x80, layer, 0);
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x2, y + 0x10, z, 0x10, h, 0x18, 0x10, 0x10, 8, 0x80, layer, 0);
    y2 = y + 0x10 + h;
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x, y2, z, 0x10, 0x10, 0, 0x18, 0x10, 0x10, 0x80, layer, 0);
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x + 0x10, y2, z, w, 0x10, 0x10, 0x18, 8, 0x10, 0x80, layer, 0);
    func_001ABEA0((u8 *)PS2_PTR(*(int *)g_0045D7FC), img, x2, y2, z, 0x10, 0x10, 0x18, 0x18, 0x10, 0x10, 0x80, layer, 0);
}
#pragma pop

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* 0x003BA520, 0x1E0 bytes, matching. Counts event `kind` in the matching slot of the 12 short counters
 * at func_00329860() (capped at 0xFFFF); kind 99 calls func_003BA4A0(0, 1) instead. */
void func_003BA520(int param_1)
{
    u8 *t = func_00329860();
    int k = -1;
    short *p;
    int v;

    switch (param_1) {
    case 7:
        k = 0;
        break;
    case 9:
        k = 1;
        break;
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        k = 2;
        break;
    case 0x1C:
        k = 3;
        break;
    case 6:
        k = 4;
        break;
    case 3:
    case 4:
    case 5:
        k = 5;
        break;
    case 0xE:
    case 0xF:
    case 0x10:
        k = 6;
        break;
    case 0:
    case 1:
        k = 7;
        break;
    case 0x32:
        k = 8;
        break;
    case 0x33:
        k = 9;
        break;
    case 0x25:
        k = 10;
        break;
    case 0x24:
        k = 11;
        break;
    case 99:
        func_003BA4A0(0, 1);
        return;
    }
    if (k != -1) {
        p = (short *)(t + k * 2);
        v = *p;
        if (v < 0xFFFF)
            *p = v + 1;
    }
}

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* 0x003BE750, 0x1F0 bytes, matching. */
void func_003BE750(float *param_1)
{
    float fVar4;
    int iVar3;
    int iVar2;
    float * pfVar1;

  
  iVar2 = 0;
  do {
    iVar3 = 0;
    pfVar1 = param_1;
    do {
      if ((iVar2 == 0) && (iVar3 == 0)) {
        fVar4 = 1.0f;
      }
      else if ((iVar2 == 6) && (iVar3 == 0)) {
        fVar4 = 1.0f;
      }
      else if ((iVar2 == 0) && (iVar3 == 3)) {
        fVar4 = 1.0f;
      }
      else if ((iVar2 == 6) && (iVar3 == 3)) {
        fVar4 = 1.0f;
      }
      else if ((((iVar2 == 0) || (iVar2 == 6)) && (iVar3 != 0)) && (iVar3 != 3)) {
        fVar4 = 3.0f;
      }
      else if (iVar2 != 0 && iVar2 != 6 && (iVar3 == 0 || iVar3 == 3)) {
        fVar4 = 8.0f;
      }
      else {
        fVar4 = 6.0f;
      }
      pfVar1[0x10] = (fVar4 * 2.2222223f) / 3.0f;
      pfVar1[0x11] = 1.0f / pfVar1[0x10];
      *pfVar1 = (float)iVar3 * 50.399998f + -75.6f;
      pfVar1[1] = ((float)iVar2 * 75.0f + -450.0f) - 225.0f;
      pfVar1[2] = -20.0f;
      pfVar1[3] = 1.0f;
      pfVar1[4] = 0.0f;
      pfVar1[5] = 0.0f;
      pfVar1[6] = 0.0f;
      pfVar1[7] = 0.0f;
      pfVar1[8] = 0.0f;
      pfVar1[9] = 0.0f;
      pfVar1[10] = 0.0f;
      pfVar1[0xb] = 0.0f;
      pfVar1[0xc] = 0.0f;
      pfVar1[0xd] = 0.0f;
      pfVar1[0xe] = 0.0f;
      pfVar1[0xf] = 0.0f;
      if (iVar2 == 0) {
        *(int *)(pfVar1 + 0x12) = 1;
      }
      else {
        *(int *)(pfVar1 + 0x12) = 0;
      }
      iVar3 = iVar3 + 1;
      pfVar1 = pfVar1 + 0x14;
    } while (iVar3 <= 3);
    iVar2 = iVar2 + 1;
    param_1 = param_1 + 0x50;
  } while (iVar2 <= 6);
  return;
}

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */

/* 0x003EFCB0, 0x368 bytes, matching. */
void func_003EFCB0(int param_1, int param_2)
{
  if (param_1 != 0) {
    func_003B58E0(0,0x4c,0,0x200,0x14,1);
    func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x38,0x48,0,0x48,0x18,0, 0, 0x48, 0x18, 0x80, 1, 0);
    if (param_2 == 0) {
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0xa0,0x48,0,0x48,0x18,0, 0x18, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0xf0,0x48,0,0x48,0x18,0, 0x30, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x12a,0x48,0,0x48,0x18,0, 0x48, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x170,0x48,0,0x48,0x18,0, 0x60, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x1b8,0x48,0,0x48,0x18,0, 0x78, 0x48, 0x18, 0x80, 1, 0);
    }
    else {
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x94,0x48,0,0x48,0x18,0, 0x90, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0xd2,0x48,0,0x48,0x18,0, 0xa8, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x110,0x48,0,0x48,0x18,0, 0xc0, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x14f,0x48,0,0x48,0x18,0, 0xd8, 0x48, 0x18, 0x80, 1, 0);
      func_001ABEA0((unsigned char *)PS2_PTR(param_1),0x14b,0x19c,0x48,0,0x48,0x18,0, 0xf0, 0x48, 0x18, 0x80, 1, 0);
    }
  }
  return;
}
