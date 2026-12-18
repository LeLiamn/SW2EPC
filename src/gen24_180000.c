/*
 * gen24_180000.c - functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
extern u8 g_00442A00[], g_00442BA0[], g_00442BA8[], g_00429350[];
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
#define SW2E_OWN_PROTO_func_002C4D60   /* the original callers here see it this way */
void func_002C4D60(char *, int, int, int, int, int, float);
#define CALL_002C4D60(f, s, x, y, a, b, c) func_002C4D60(s, x, y, a, b, c, f)
#else
#define CALL_002C4D60(f, s, x, y, a, b, c) func_002C4D60(f, s, x, y, a, b, c)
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
#ifndef SW2E_PC
/* The original callers set the floats up in the callee's real order (same registers). */
#define SW2E_OWN_PROTO_func_00146CA0
int func_00146CA0(const unsigned char *, float);
#define TEXT_W(scale, text) func_00146CA0(text, scale)
#else
#define TEXT_W(scale, text) func_00146CA0(scale, text)
#endif
#include "sw2e_protos.h"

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
extern u8 g_00426070[0x4];
extern u8 g_00426230[0x4];
extern u8 g_00428138[0x4];
extern u8 g_004281BD[0x4];
extern u8 g_00428B78[0x5];
extern u8 g_00428B7A[0x4];
extern u8 g_0042A290[0x58];
extern u8 g_0042A2E0[0x400];
extern u8 g_0042A2E4[0x4];
extern u8 g_0042A340[];
extern u8 g_0042D3E0[0x400];
extern u8 g_0042DC10[0x400];
extern u8 g_0042F6B0[0x400];
extern u32 g_0042F880[];   /* PS2 addresses of names */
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
extern u8 g_004595F0[];
extern short g_004595F2[];
#define g_004595F0_s ((short *)g_004595F0)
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
extern u8 g_0045D4A0[0x4];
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
extern u8 g_005BA694[0x4];
extern u8 g_005BA6A0[];
extern u8 g_005BA6A4[];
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
extern u8 g_00669D81[0x1];
extern u8 g_00669DB0[0x28];
extern u8 g_00669DB2[0x2];
extern u8 g_00669DB8[0xC];
extern u8 g_00669F60[0x40];
extern u8 g_00669F6C[0x4];
extern u8 g_00669F70[0x2C];
extern u8 g_00669F84[0x4];
extern u8 g_00669F9C[0x8];
extern u8 g_00669FA4[0x4];
extern u8 g_0068F0F0[0x18];
extern u8 g_0068F0F8[0x8];
extern u8 g_00692DA0[0x11];
extern u8 g_00693380[0x14];
extern u8 g_00693388[0x4];
extern u8 g_006934B9[];
extern u8 g_00693703[0x4];
extern u8 g_0069382B[0x1];
extern u8 g_0069395E[0x1];
extern u8 g_00693968[0x1];
extern u8 g_00693970[0x10];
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
extern u8 g_006A1CD0[];
extern u8 g_006A1D58[0x4];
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
extern u8 g_006AA578[];
extern u8 g_006AA57C[];
extern u8 g_006AA598[];
extern u8 g_006AA5D0[];
extern u8 g_006AA5E0[0x4];
extern u8 g_006AA570[];
extern u8 g_006AA574[];
extern u8 g_006AA5A4[];
extern u8 g_006AA5B0[];
extern u8 g_006AA5BC[];
extern u8 g_006AA5C8[];
extern u8 g_006AA5F0[];
extern u8 g_006AA624[];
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
extern u8 g_00732670[0x8];
extern u8 g_00732674[0x4];
extern u8 g_00732CB8[0x4];
extern u8 g_00732DC0[0x8];
extern u8 g_00733408[0x4];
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
extern u8 g_0073DC98[0x4];
extern u8 g_0073DC99[0x4];
extern u8 g_0073DC9A[0x4];
extern u8 g_0073DC9B[0x4];
extern u8 g_0073DC9C[0x4];
extern u8 g_0073DC9D[0x4];
extern u8 g_0073DCA0[0x4];
extern u8 g_0073DCA1[0x4];
extern u8 g_0073DCA2[0x4];
extern u8 g_0073DCA3[0x4];
extern u8 g_0073DCB0[0x10];
extern u8 g_0073DEF8[0x8];
extern u8 g_0073DF04[0x4];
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
extern u8 g_00752940[];
extern u8 g_0075294C[0x4];
extern u8 g_0076EC60[0x40];
extern u8 g_0076F3A0[0x28];
extern u8 g_0076F3A4[0x24];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F3D4[0x4];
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
extern u8 g_00799A6C[];
extern u8 g_00799A70[0x7C];
extern u8 g_00799A80[0x70];
extern u8 g_0079FE10[0x10];
extern u8 g_007A1C10[0x18];
extern u8 g_007A1E30[0x8];
extern u8 g_007A219B[0x1];
extern u8 g_007A22B8[0x8];
extern u8 g_007A22BC[0x4];
extern u8 g_007B5E20[0x30];
extern u8 g_007B95E0[0x18];
extern u8 g_007B95E8[0x18];
extern u8 g_007B9620[0x10];
extern u8 g_007B98B0[0xD2];
extern u8 g_007B9E58[0x10];
extern u8 g_007B9E70[0xC8];
extern u8 g_007B9F30[0x10];
extern u8 g_007BA7F8[0xC];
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
extern int g_0045D32C;   /* (small data) */
extern int g_0045D374;   /* (small data) */
extern int g_0045D378;   /* (small data) */
extern int g_0045D38C;   /* (small data) */
extern int g_0072CEA0[4];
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
extern int g_0045D4E4;   /* (small data) */
extern int g_0045D540;   /* (small data) */
extern int g_0045D544;   /* (small data) */
extern int g_0045D548;   /* (small data) */
extern int g_0045D54C;   /* (small data) */
extern int g_0045D558;   /* (small data) */
extern int g_0045D55C;   /* (small data) */
extern int g_0045D564;   /* (small data) */
extern int g_0045D5C4;   /* (small data) */
extern int g_0045D5CC;   /* (small data) */
extern int g_0045D5D0;   /* (small data) */
extern int g_0045D5D4;   /* (small data) */
extern int g_0045D5E4;   /* (small data) */
extern int g_0045D5E8;   /* (small data) */
extern int g_0045D5EC;   /* (small data) */
extern int g_0045D600;   /* (small data) */
extern int g_0045D60C;   /* (small data) */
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
#define g_70000D6C (*(int *)PS2_PTR(0x70000D6C))   /* (scratchpad) */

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

/* 0x00180D10, 0x174 bytes. */
void func_00180D10(u8 *param_1)
{
    int iVar3;
    int iVar4;
    int sVar1;
    int sVar2;
    int sVar5;

  
  iVar3 = *(int *)(param_1 + 0x14) * 0xc0;
  iVar4 = iVar3 + 0x6a3a30;
  if ((*(u32 *)(g_006A3AE8 + iVar3) & 0x100) == 0) {
    sVar5 = *(short *)(g_006A3AB2 + iVar3);
    sVar1 = *(short *)(param_1 + 0x4c);
    sVar2 = sVar5;
    if (sVar1 < sVar5) {
      sVar2 = sVar1;
    }
    if (sVar2 < 1) {
      sVar5 = 0;
    }
    else if (sVar1 < sVar5) {
      sVar5 = sVar1;
    }
    *(short *)(param_1 + 0x4e) = sVar5;
  }
  else {
    sVar5 = *(short *)(param_1 + 0x4c);
    sVar1 = sVar5;
    if (-1 < sVar5) {
      sVar1 = 0;
    }
    if (sVar1 < 1) {
      sVar5 = 0;
    }
    else if (-1 < sVar5) {
      sVar5 = 0;
    }
    *(short *)(param_1 + 0x4e) = sVar5;
  }
  sVar5 = 0;
  for (; iVar4 != 0; iVar4 = *(int *)((u8 *)PS2_PTR(iVar4) + 4)) {
    sVar5 = sVar5 + *(short *)((u8 *)PS2_PTR(iVar4) + 0x82);
  }
  sVar1 = *(short *)(param_1 + 0x50);
  sVar2 = sVar5;
  if (sVar1 < sVar5) {
    sVar2 = sVar1;
  }
  if (sVar2 < 1) {
    sVar5 = 0;
  }
  else if (sVar1 < sVar5) {
    sVar5 = sVar1;
  }
  *(short *)(param_1 + 0x52) = sVar5;
  return;
}

/* MISSING ['0x574e70', '0x574e78', '0x574e7c', '0x5754a0', '0x5754a8', '0x5754ac'] */

/* MISSING ['0x406940', '0x406944', '0x406948', '0x40694c', '0x406950', '0x406954', '0x406958', '0x40695c', '0x406960', '0x406964', '0x406968'] */

extern u8 g_005BC3A0_w[];      /* message window flags (two words) */
extern u8 g_005BC3A4_w[];
extern u8 g_005BD728_s[];
extern u8 g_005BD730_s[];
extern u8 g_005BD734_s[];
extern u8 g_005BD738_s[];
extern u8 g_005BD73C_s[];
extern u8 g_005BD740_s[];
typedef struct { u8 b0:1, b1:1, b2:1, b3:5; } Flags184FA0;
extern Flags184FA0 g_0073DCA3_f[];     /* mini-map 0 flags (+0x283) */
extern Flags184FA0 g_0073DF33_f[];     /* mini-map 1 flags */

/* 0x00184FA0, 0x1C0 bytes, matching. Writes the battle script state into the save buffer; returns the end address. */
int func_00184FA0(int p0)
{
    u8 *q;
    u32 i;
    u8 *s;
    u8 *f;

    q = func_0018C010(func_0018BEA0(func_0018BD00(func_0018B850(func_0019A720(func_00186380(
            func_0019AE10((unsigned char *)PS2_PTR(p0))))))));
    i = 0;
    s = g_005BA690;
    for (; i < 0x40; i++) {
        func_00118AC0((unsigned int *)q, s + 0x1C10, 4);
        q += 4;
        s += 4;
    }
    f = (void *)g_005BC3A0_w;
    *f &= 0xC7;
    func_00118AC0((unsigned int *)q, f, 4);
    f = (void *)g_005BC3A4_w;
    *f &= 0xF7;
    func_00118AC0((unsigned int *)(q + 4), f, 4);
    q = func_002C4BB0(func_00357850(func_003560D0(func_0023ECA0(q + 8))));
    func_00118AC0((unsigned int *)q, g_005BD728_s, 8);
    func_00118AC0((unsigned int *)(q + 8), g_005BD730_s, 4);
    func_00118AC0((unsigned int *)(q + 0xC), g_005BD734_s, 4);
    func_00118AC0((unsigned int *)(q + 0x10), g_005BD738_s, 4);
    func_00118AC0((unsigned int *)(q + 0x14), g_005BD73C_s, 4);
    q[0x18] = g_005BD740_s[0];
    q[0x19] = g_005BD740_s[1];
    q[0x1A] = g_005BD740_s[2];
    q[0x1B] = g_005BD740_s[3];
    q[0x1C] = g_0073DCA3_f[0].b2 != 0;
    q[0x1D] = g_0073DF33_f[0].b2 != 0;
    return PS2_ADDR(q + 0x1E);
}
/* 0x00185210, 0xEC bytes, matching. Frees the scenario's five loaded files (+0x14 of 0x005BA690) in
 * the modes that drop them, else only the first. */
void func_00185210(void)
{
    u32 k;
    u8 *p;

    if (*(u32 *)g_00669DB8 == 2) {
        if (*(u32 *)g_00669F70 == 7 || *(u32 *)g_00669F70 == 4 || *(u32 *)g_00669F70 == 1
            || *(u32 *)g_00669F70 == 3 || *(int *)(g_00669F70 + 0x28) % 5 == 4) {
            for (k = 0, p = g_005BA690; k < 5; k++, p += 4) {
                if (*(u32 *)(p + 0x14) != 0) {
                    func_00102EC0((unsigned char *)PS2_PTR(*(u32 *)(p + 0x14)));
                    *(u32 *)(p + 0x14) = 0;
                }
            }
        }
    } else if (*(u32 *)g_005BA6A4 != 0) {
        func_00102EC0((unsigned char *)PS2_PTR(*(u32 *)g_005BA6A4));
        *(u32 *)g_005BA6A4 = 0;
    }
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
/* 0x001BBEA0, 0x3DC bytes, matching. Writes the battle state block (0x006AA570..) into the save buffer; returns the end address. */
int func_001BBEA0(int p0)
{
    int v;
    u32 w;
    u8 *q;
    u32 i;
    u8 *u;
    u32 f;

    q = func_00182B40((unsigned char *)PS2_PTR(func_001820F0((int *)func_001D5C60((void *)PS2_PTR(p0)))));
    func_00118AC0((unsigned int *)q, g_006AA570, 4);
    func_00118AC0((unsigned int *)(q + 4), g_006AA574, 4);
    func_00118AC0((unsigned int *)(q + 8), g_006AA578, 4);
    func_00118AC0((unsigned int *)(q + 0xC), g_006AA57C, 4);
    q += 0x10;
    i = 0;
    if (*(u32 *)(g_006AA598 + 0x0) != 0) {
        u8 *s = g_00693970;

        do {
            v = (*(int *)(s + 0x16C10) - (int)PS2_ADDR(g_00693970)) / 0x88;
            func_00118AC0((unsigned int *)q, (unsigned char *)&v, 4);
            i++;
            q += 4;
            s += 4;
        } while (i < *(u32 *)(g_006AA598 + 0x0));
    }
    for (; i < 6; i++)
        q += 4;
    func_00118AC0((unsigned int *)q, g_006AA598, 4);
    q += 4;
    for (i = 0; i < 2; i++) {
        u = (u8 *)PS2_PTR(*(int *)(g_00693970 + i * 4 + 0x16C2C));
        if ((u ? 1 : 0) != 0) {
            v = (*(int *)(u + 0x68) - *(int *)(g_005BA6A0 + 0x0)) / 0x2C;
            func_00118AC0((unsigned int *)q, (unsigned char *)&v, 4);
            w = *(int *)(u + 0xC) != 0;
            func_00118AC0((unsigned int *)(q + 4), (unsigned char *)&w, 4);
            w = *(u32 *)(u + 0xBC) & 0x1000000;
            func_00118AC0((unsigned int *)(q + 8), (unsigned char *)&w, 4);
            func_00118AC0((unsigned int *)(q + 0xC), (unsigned char *)PS2_PTR(*(int *)(u + 0x14) + 0x90), 0x10);
            func_00118AC0((unsigned int *)(q + 0x1C), (unsigned char *)PS2_PTR(*(int *)(u + 0x14) + 0x50), 0x10);
            q += 0x2C;
        } else {
            v = -1;
            func_00118AC0((unsigned int *)q, (unsigned char *)&v, 4);
            q += 0x2C;
        }
    }
    func_00118AC0((unsigned int *)q, g_006AA5A4, 0xC);
    func_00118AC0((unsigned int *)(q + 0xC), g_006AA5B0, 0xC);
    func_00118AC0((unsigned int *)(q + 0x18), g_006AA5BC, 0xC);
    func_00118AC0((unsigned int *)(q + 0x24), g_006AA5C8, 8);
    func_00118AC0((unsigned int *)(q + 0x2C), g_006AA5D0, 8);
    u = g_006A3D30;
    for (i = 0; i < 0x8F; i++) {
        f = *(u32 *)(u + 0xB8);
        if ((f & 1) != 0 && (f & 2) == 0 && (f & 0x8000) != 0)
            break;
        u += 0xC0;
    }
    if (i < 0x8F) {
        v = (*(int *)(u + 0x10) - (int)PS2_ADDR(g_00693970)) / 0x88;
        func_00118AC0((unsigned int *)(q + 0x34), (unsigned char *)&v, 4);
        func_00118AC0((unsigned int *)(q + 0x38), (unsigned char *)PS2_PTR(*(int *)(u + 0x14) + 0x40), 0x10);
        func_00118AC0((unsigned int *)(q + 0x48), (unsigned char *)PS2_PTR(*(int *)(u + 0x14) + 0x50), 0x10);
        q += 0x58;
    } else {
        v = -1;
        func_00118AC0((unsigned int *)(q + 0x34), (unsigned char *)&v, 4);
        q += 0x58;
    }
    func_00118AC0((unsigned int *)q, g_006AA5F0, 4);
    q = func_0034B7D0(q + 4);
    func_00118AC0((unsigned int *)q, g_006AA624, 4);
    return PS2_ADDR(q) + 4;
}
#pragma pop
/* 0x001C4A00, 0xC0 bytes, matching. */
void func_001C4A00(u8 *param_1, int param_2)
{
    u8 * iVar1;
    u8 * iVar2;

  
  func_001C51A0(PS2_ADDR(param_1),param_2 + 0x30);
  if (*(int *)((u8 *)PS2_PTR(param_2) + 0x2d4) != 0x30) {
    func_002A8030(*(int *)((u8 *)((u8 *)PS2_PTR(param_2)) + 0x2d4));
  }
  iVar2 = param_1;
  if (*(int *)(iVar2 + 8) == param_2) {
    *(u32 *)(iVar2 + 8) = *(u32 *)((u8 *)PS2_PTR(param_2) + 0x18);
    if (*(int *)((u8 *)PS2_PTR(param_2) + 0x18) != 0) {
      *(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(param_2) + 0x18) + 0x14)) = 0;
    }
    if (*(int *)(iVar2 + 0xc) == param_2) {
      *(u32 *)(iVar2 + 0xc) = 0;
    }
  }
  else if (*(int *)(iVar2 + 0xc) == param_2) {
    iVar1 = (u8 *)PS2_PTR(*(int *)((u8 *)PS2_PTR(param_2) + 0x14));
    *(int *)(iVar2 + 0xc) = PS2_ADDR(iVar1);
    *(u32 *)(iVar1 + 0x18) = 0;
  }
  else {
    *(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(param_2) + 0x14) + 0x18)) = *(u32 *)((u8 *)PS2_PTR(param_2) + 0x18);
    *(u32 *)PS2_PTR((*(int *)((u8 *)PS2_PTR(param_2) + 0x18) + 0x14)) = *(u32 *)((u8 *)PS2_PTR(param_2) + 0x14);
  }
  func_001CB720((unsigned char *)PS2_PTR(param_2));
  return;
}

/* 0x001C7730, 0x9C bytes, matching. Frees the three sets of loaded files. */
void func_001C7730(void)
{
    u32 k;

    func_00103000(0);
    if (g_0045D38C != 0) {
        func_00102EC0((unsigned char *)PS2_PTR(g_0045D38C));
        g_0045D38C = 0;
    }
    for (k = 0; k < 4; k++) {
        if (g_0072CEA0[k] != 0) {
            func_00102EC0((unsigned char *)PS2_PTR(g_0072CEA0[k]));
            g_0072CEA0[k] = 0;
        }
    }
    func_00103000(1);
    if (g_0045D398 != 0) {
        func_00102EC0((unsigned char *)PS2_PTR(g_0045D398));
        g_0045D398 = 0;
    }
}


extern u32 g_0072C870[];      /* the loaded model files (0x18B words) */

#pragma push
#pragma opt_strength_reduction off
/* 0x001C7CE0, 0xC8 bytes, matching. */
void func_001C7CE0(void)
{
    u32 uVar2;
    u32 * piVar1;


  func_00103000(0);
  uVar2 = 0;
  piVar1 = (u32 *)g_0072CEA0;
  do {
    if (*piVar1 != 0) {
      func_00102EC0((unsigned char *)PS2_PTR(*piVar1));
      *piVar1 = 0;
    }
    uVar2 = uVar2 + 1;
    piVar1 = piVar1 + 1;
  } while (uVar2 < 4);
  func_00103000(1);
  if (g_0045D398 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_0045D398));
    g_0045D398 = 0;
  }
  g_0045D394 = 0;
  uVar2 = 0;
  g_0045D390 = 0;
  do {
    if ((int)uVar2 < 0x18b) {
      g_0072C870[uVar2] = 0;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x18b);
  g_0045D32C = 0;
  return;
}
#pragma pop

/* MISSING ['0x730560', '0x730564', '0x730568'] */

/* MISSING ['0x730560', '0x730564', '0x730568', '0x73056c'] */

/* MISSING ['0x45d3e0'] */

/* 0x001E98E0, 0x78 bytes, matching. */
void func_001E98E0(int param_1)
{
  g_0045D40C = PS2_ADDR((int *)func_001026D0(1,param_1 + 0xd3c,0,1,0,0,(const char *)g_00429350,0xc6));
  (*(u32 *)(g_007315D0 + 0x0)) = (*(int *)PS2_PTR(g_0045D40C));
  (*(u32 *)(g_007315D0 + 0x4)) = 1;
  (*(u32 *)(g_007315D0 + 0x8)) = 4;
  (*(u32 *)(g_007315D0 + 0xC)) = (*(u32 *)(g_007315D0 + 0x0)) * 8 + 4;
  func_001E9980();
  return;
}

/* 0x001EAC90, 0x644 bytes. */
int func_001EAC90(u8 *param_1, u8 *param_2)
{
    int bVar1;
    int bVar2;
    int bVar4;
    float fVar12;
    float fVar13;
    float fVar15;
    int iStack_4;
    u8 * iVar10;
    u8 * iVar11;
    int iVar14;
    int iVar5;
    int iVar6;
    int iVar8;
    long long lVar7;
    u32 uVar3;
    u32 uVar9;

  
  if (((*(u32 *)(g_00669F60 + 0x0)) & 0x14000008) == 0) {
    iVar11 = param_1;
    iVar14 = *(int *)(iVar11 + 100);
    iVar5 = func_001F10D0(*(u8 *)(iVar11 + 0x7d));
    if (iVar14 < iVar5) {
      bVar4 = false;
    }
    else {
      *(u32 *)(iVar11 + 100) = 0;
      iVar10 = param_2;
      uVar9 = (u32)*(u8 *)(iVar10 + 0x79);
      if (((*(u32 *)(iVar10 + 0x80) & 0x200) == 0) || (uVar9 == 0)) {
        if ((*(u32 *)(iVar10 + 0x84) & 0x800) == 0) {
          iStack_4 = *(u8 *)(iVar11 + 0x74) + 1;
          fVar12 = (float)iStack_4 * 0.2f;
          fVar12 = (float)((int)fVar12 * (u32)(0.25f < fVar12) | (u32)(0.25f >= fVar12) * 0x3e800000
                          );
          iVar6 = func_00349B30(param_1);
          fVar12 = fVar12 * 8.0f * (float)iVar6;
          iVar6 = func_00349BE0(param_2);
          uVar3 = (*(u32 *)(g_00669F60 + 0x14));
          if (*(u32 *)(iVar11 + 0x10) < 0x47) {
            iVar8 = *(u32 *)(iVar11 + 0x10) * 0x68;
            if (((*(u32 *)(g_00669F60 + 0x0)) & 0xc) == 0) {
              iVar8 = *(int *)(g_006A1DA4 + iVar8);
            }
            else if (*(char *)PS2_PTR((*(int *)(g_006A1D58 + iVar8) + 0x79)) == '\0') {
              iVar8 = 0x15e;
            }
            else {
              iVar8 = 0x28a;
            }
            fVar15 = (float)iVar8;
          }
          else {
            fVar15 = 1.0f;
          }
          if (*(u32 *)(iVar10 + 0x10) < 0x47) {
            iVar8 = *(u32 *)(iVar10 + 0x10) * 0x68;
            if (((*(u32 *)(g_00669F60 + 0x0)) & 0xc) == 0) {
              iVar8 = *(int *)(g_006A1DA4 + iVar8);
            }
            else if (*(char *)PS2_PTR((*(int *)(g_006A1D58 + iVar8) + 0x79)) == '\0') {
              iVar8 = 0x15e;
            }
            else {
              iVar8 = 0x28a;
            }
            fVar13 = (float)iVar8;
          }
          else {
            fVar13 = 1.0f;
          }
          fVar12 = (fVar12 / (float)iVar6) * ((float)iVar14 / (float)iVar5) *
                   ((fVar15 * 10.0f) / (fVar15 + fVar13));
          switch(*(u8 *)(iVar11 + 0x7c)) {
          case 0:
          case 1:
          case 2:
            fVar12 = fVar12 * 2.0f;
            break;
          case 3:
            fVar12 = fVar12 * 1.5f;
            break;
          case 5:
            fVar12 = fVar12 * 0.75f;
            break;
          case 6:
            fVar12 = fVar12 * 0.5f;
          }
          switch(*(u8 *)(iVar10 + 0x7c)) {
          case 0:
            if ((long long)((int)*(short *)(iVar10 + 0x52) << 1) < (long long)*(short *)(iVar10 + 0x50)) {
              if ((long long)((int)*(short *)(iVar10 + 0x52) << 2) < (long long)*(short *)(iVar10 + 0x50)) {
                fVar12 = fVar12 * 0.05f;
              }
              else {
                fVar12 = fVar12 * 0.075f;
              }
            }
            else {
              fVar12 = fVar12 * 0.1f;
            }
            if (uVar9 < (*(u32 *)(g_00669F60 + 0x14))) {
              iVar14 = *(int *)PS2_PTR((uVar9 * 4 + 0x669f78));
            }
            else {
              iVar14 = 0;
            }
            iVar5 = func_001839D0();
            fVar15 = (float)(int)(iVar14 * uVar3) / (float)iVar5;
            if (1.4f <= fVar15) {
              fVar12 = fVar12 * 0.4f;
            }
            else if (1.0f <= fVar15) {
              fVar12 = fVar12 * 0.6f;
            }
            else if (0.6f <= fVar15) {
              fVar12 = fVar12 * 0.8f;
            }
            break;
          case 1:
          case 2:
            fVar12 = fVar12 * 0.1f;
            break;
          case 3:
          case 4:
          case 5:
            fVar12 = fVar12 * 0.2f;
            break;
          case 6:
            fVar12 = fVar12 * 0.4f;
          }
          bVar1 = *(u8 *)(iVar11 + 0x79);
          bVar2 = *(u8 *)(iVar10 + 0x79);
          if (bVar1 < 2) {
            lVar7 = func_003F7780(bVar1,1);
            if (lVar7 != 0) {
              fVar12 = fVar12 * 2.0f;
            }
            lVar7 = func_003F7780(bVar1,2);
            if (lVar7 != 0) {
              fVar12 = fVar12 * 4.0f;
            }
            lVar7 = func_003F7780(bVar1,3);
            if (lVar7 != 0) {
              fVar12 = fVar12 * 6.0f;
            }
          }
          if (bVar2 < 2) {
            lVar7 = func_003F7780(bVar2,4);
            if (lVar7 != 0) {
              fVar12 = fVar12 * 0.5f;
            }
            lVar7 = func_003F7780(bVar2,5);
            if (lVar7 != 0) {
              fVar12 = fVar12 * 0.25f;
            }
            lVar7 = func_003F7780(bVar2,6);
            if (lVar7 != 0) {
              fVar12 = fVar12 * 0.16666667f;
            }
          }
          fVar12 = fVar12 * *(float *)(iVar11 + 0x58) * *(float *)(iVar10 + 0x5c) * 10.0f;
          if (1.0f < fVar12) {
            iVar14 = (int)fVar12;
          }
          else {
            iVar14 = 1;
          }
          func_001EA860(param_2,iVar14,1);
          lVar7 = func_001EA680(param_2,(unsigned int *)(&iStack_4));
          if (0 < iStack_4) {
            func_0017E600((int *)(param_1),param_2,iStack_4,lVar7,1);
          }
          bVar4 = lVar7 == 0;
          func_001ED160(PS2_ADDR(param_1),PS2_ADDR(param_2),bVar4);
          if (lVar7 != 0) {
            func_001D4C00(param_2);
            func_001EE3B0(param_2);
          }
        }
        else {
          bVar4 = true;
        }
      }
      else {
        bVar4 = true;
      }
    }
  }
  else {
    bVar4 = false;
  }
  return bVar4;
}

/* 0x001EB8C0, 0xA4 bytes, matching. */
void func_001EB8C0(u8 *param_1)
{
    u16 asStack_4[2];
    u16 asStack_8[2];
    u16 asStack_c[2];
    u8 * iVar2;
    int lVar1;

  
  iVar2 = param_1;
  asStack_4[0] = *(u16 *)(iVar2 + 0x40);
  asStack_8[0] = *(u16 *)(iVar2 + 0x42);
  asStack_c[0] = *(u16 *)(iVar2 + 0x44);
  func_0018F680((short unsigned int *)(asStack_8),(short unsigned int *)(asStack_4),(short unsigned int *)(asStack_c),*(u32 *)(iVar2 + 0x70));
  if ((((asStack_c[0] != asStack_8[0]) && ((*(u32 *)(iVar2 + 0x84) & 1) == 0)) &&
      (lVar1 = func_001F1790((unsigned char *)(asStack_8),param_1), lVar1 == 0)) &&
     (lVar1 = func_00190590((unsigned char *)(asStack_4),2), lVar1 == 0)) {
    asStack_8[0] = asStack_4[0];
  }
  *(u16 *)(iVar2 + 0x42) = asStack_8[0];
  return;
}

/* 0x001EE970, 0x44 bytes, matching. */
void func_001EE970(int param_1, int p1)
{
  u32 k = (u8)param_1;
  int a = PS2_ADDR(g_006A1CD0);

  if ((*(u32 *)PS2_PTR(a + 0x80) & 1) != 0 && k == *(u8 *)PS2_PTR(a + 0x79))
    func_001EE750(a, p1);
  return;
}

/* 0x001F6FF0, 0xAC bytes, matching. */
void func_001F6FF0(void)
{
  if (g_0045D410 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_0045D410));
    g_0045D410 = 0;
  }
  if (g_700001DC != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_700001DC));
    g_700001DC = 0;
  }
  if (g_700001D8 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_700001D8));
    g_700001D8 = 0;
  }
  if (g_700001D4 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_700001D4));
    g_700001D4 = 0;
  }
  if (g_700001D0 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_700001D0));
    g_700001D0 = 0;
  }
  return;
}

/* MISSING ['0x40cff0', '0x40cff4', '0x40cff8', '0x40cffc', '0x40d000', '0x40d004', '0x40d008', '0x40d00c', '0x40d010', '0x40d014'] */

/* MISSING ['0x45d2c0'] */

/* 0x0020ECE0, 0x50 bytes, matching. */
void func_0020ECE0(void)
{
  u32 a = g_0045D430, b = g_0045D434;

  g_0045D434 = a < b ? b : a;
  if (g_0045D434 != 0) {
    func_0020ECA0(g_0045D434);
  }
  g_0045D430 = 0;
  g_0045D434 = 0;
  return;
}

/* 0x0020ED30, 0x68 bytes, matching. */
void func_0020ED30(void)
{
    int iVar2;
    int lVar1;

  
  iVar2 = 0;
  do {
    lVar1 = func_0020DFE0(iVar2);
    if (lVar1 != 0) {
      func_0020E9D0(iVar2);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xb6);
  if (g_0045D424 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_0045D424));
    g_0045D424 = 0;
    g_0045D42C = 0;
    g_0045D428 = 0;
  }
  return;
}

/* MISSING ['0x73dc68', '0x73dc6c', '0x73def8', '0x73defc'] */

/* MISSING ['0x73df04'] */

/* MISSING ['0x45d488'] */

/* MISSING ['0x45cda8', '0x73f350', '0x73f354', '0x73f358', '0x73f35c'] */

/* MISSING ['0x45d2c0'] */

/* MISSING ['0x45d1f0'] */

/* MISSING ['0x45cdb8', '0x45d4a0'] */

/* 0x00229E50, 0x104 bytes. */
int func_00229E50(int param_1, u8 *param_2)
{
    long long lVar4;
    u32 ** ppuVar5;
    u32 * puStack_4;
    u32 * puStack_8;
    u32 * puVar1;
    u32 * puVar2;
    u32 * puVar6;
    u32 uVar3;

  
  if (param_1 == 0) {
    puStack_4 = (u32 *)0x0;
  }
  else {
    puStack_4 = (u32 *)0x0;
    puStack_8 = (u32 *)0x0;
    puVar6 = (u32 *)PS2_PTR(param_1);
    puVar2 = (u32 *)PS2_PTR(*puVar6);
    while (puVar2 != (u32 *)0x0) {
      puVar1 = (u32 *)PS2_PTR(*puVar2);
      lVar4 = ((int (*)(u32 *, u32 *))PS2_FUNC(PS2_ADDR(param_2)))(puVar2, puVar6);   /* compare(node, pivot): a code address */
      if (lVar4 < 0) {
        ppuVar5 = &puStack_4;
      }
      else {
        ppuVar5 = &puStack_8;
      }
      *puVar2 = PS2_ADDR(*ppuVar5);
      *ppuVar5 = puVar2;
      puVar2 = puVar1;
    }
    puStack_4 = (u32 *)PS2_PTR(func_00229E50(PS2_ADDR(puStack_4),param_2));
    uVar3 = func_00229E50(PS2_ADDR(puStack_8),param_2);
    if (puStack_4 == (u32 *)0x0) {
      puStack_4 = puVar6;
    }
    else {
      puVar2 = puStack_4;
      for (puVar1 = (u32 *)PS2_PTR(*puStack_4); puVar1 != (u32 *)0x0;
          puVar1 = (u32 *)PS2_PTR(*puVar1)) {
        puVar2 = puVar1;
      }
      *puVar2 = PS2_ADDR(puVar6);
    }
    *puVar6 = uVar3;
  }
  return PS2_ADDR(puStack_4);
}

typedef struct { u8 lo:4, hi:4; } Nib22A;

/* 0x0022A200, 0x274 bytes. Links the visible cells of two node lists into the object's draw records (+0x3D0, 0x10 each: link, owner, depth float, indexes). */
void func_0022A200(int *param_1, u8 *param_2)
{
    u8 *a;
    u8 *b;
    u8 *o;
    u8 *cells;
    u8 *m;
    u8 *n;
    u8 *prev;
    u8 *prev2;
    u8 *base;
    u8 *cell;
    u8 *rec;
    int row;
    u32 i, j;
    u32 c;
    u8 v;
    float nf;
    int idx;
    int k;

    func_0022A120((int *)PS2_PTR(*(u32 *)(param_2 + 4)), PS2_ADDR(param_1 + 4));
    func_0022A120((int *)PS2_PTR(*(u32 *)(param_2 + 8)), PS2_ADDR(param_1 + 6));
    a = (u8 *)PS2_PTR(*(u32 *)(param_2 + 4));
    i = 0;
    b = (u8 *)PS2_PTR(*(u32 *)(param_2 + 8));
    o = (u8 *)PS2_PTR(*param_1);
    cells = (u8 *)PS2_PTR(*(u32 *)a);
    n = (u8 *)PS2_PTR(*(u32 *)(b + 4));
    row = *(int *)(param_2 + 0xC);
    base = (u8 *)PS2_PTR(*(u32 *)b);
    prev = b + 4;
    if (n == 0)
        return;
    do {
        if (i >= 9)
            return;
        if ((*(u32 *)(n + 0xC) & 1) != 0 && (*(u32 *)(n + 0xC) & 2) == 0) {
            n = (u8 *)PS2_PTR(*(u32 *)n);
            *(u32 *)prev = PS2_ADDR(n);
        } else {
            c = ((*(int *)(n + 4) - *(int *)(base + 4)) / 16) & 0xFF;
            v = (cells + row * 8)[c + 0x20];
            nf = *(float *)(n + 8);
            prev2 = (u8 *)PS2_PTR(*(u32 *)(param_2 + 4)) + 4;
            m = (u8 *)PS2_PTR(*(u32 *)prev2);
            if (m != 0) {
                idx = (n - (b + 0x10)) / 16;
                j = 0;
                do {
                    if (j >= 9)
                        return;
                    if ((*(u32 *)(m + 0xC) & 1) != 0 && (*(u32 *)(m + 0xC) & 2) == 0) {
                        m = (u8 *)PS2_PTR(*(u32 *)m);
                        *(u32 *)prev2 = PS2_ADDR(m);
                    } else {
                        cell = (u8 *)PS2_PTR(*(int *)(o + 0xF4)) + (*(int *)(m + 4) - *(int *)(o + 0x5C)) / 16 * 0x80 +
                               row * 8 + c;
                        if (*cell & 1) {
                            k = param_1[1];
                            param_1[1] = k + 1;
                            rec = (u8 *)param_1 + k * 0x10 + 0x3D0;
                            *(u32 *)(rec + 4) = PS2_ADDR(param_2);
                            rec[0xE] = row;
                            rec[0xC] = (m - (a + 0x10)) / 16;
                            rec[0xD] = idx;
                            *(float *)(rec + 8) =
                                nf + (0.0f + *(float *)(m + 8) + 2000.0f * (float)(u32)(v + ((Nib22A *)cell)->hi));
                            *(u32 *)rec = param_1[3];
                            param_1[3] = PS2_ADDR(rec);
                        }
                        prev2 = m;
                        m = (u8 *)PS2_PTR(*(u32 *)m);
                    }
                    j++;
                } while (m != 0);
            }
            prev = n;
            n = (u8 *)PS2_PTR(*(u32 *)n);
        }
        i++;
    } while (n != 0);
}
/* 0x0022A5E0, 0xC8 bytes, matching. The entry of the list (count at +0x1D of the record, entries of 0x10
 * bytes) nearest to point `param_2` by func_0018C3F0. */
int func_0022A5E0(int *param_1, int param_2)
{
    u8 *best = 0;
    u32 k = 0;
    int *q;
    unsigned long long e;
    u32 n = *(u8 *)PS2_PTR((*param_1 + 0x1d));
    float d;
    u8 *p;
    int off;
    float bd = 0.0f;

    if (n != 0) {
        q = param_1 + 1;
        off = 0;
        do {
            p = (u8 *)PS2_PTR(q[0]) + off;

            e = *(unsigned long long *)p;
            d = (float)func_0018C3F0((float *)PS2_PTR(param_2), (float *)(&e));
            if (best == 0 || !(bd <= d)) {
                bd = d;
                best = p;
            }
            k++;
            off += 0x10;
        } while (k < n);
    }
    return PS2_ADDR(best);
}

/* 0x0022D910, 0xA8 bytes, matching. */
void func_0022D910(int param_1)
{
    u8 auStack_4[4];
    int iVar1;
    int lVar2;
    u32 * puVar3;
    u32 uStack_8;

  
  lVar2 = func_00141D98(1,auStack_4,&uStack_8);
  if (lVar2 == 1) {
    puVar3 = (u32 *)PS2_PTR(param_1);
    lVar2 = ((int (*)(u8 *, u32))PS2_FUNC(((u32 *)g_0042A340)[puVar3[1]]))((u8 *)puVar3, uStack_8);   /* the record, as the table's functions take it */
    if (lVar2 != 0) {
      *puVar3 = 0xffffffff;
    } else {
      if ((puVar3[1] == 0) && (iVar1 = puVar3[4], puVar3[4] = iVar1 + 1, iVar1 + 1 < 3)) {
        *puVar3 = 0;
        return;
      }
      *puVar3 = 2;
    }
    puVar3[4] = 0;
  }
  return;
}

extern u8 g_0074A140_r[];   /* memory card requests: 0x14 bytes per port */
extern u8 g_0074A0A0_r[];   /* file requests: 0x98 bytes per port */
extern u8 g_0074A180_r[];   /* directory tables: 0x40 bytes per port */

/* 0x0022D9C0, 0x1EC bytes, matching. Runs memory card request `param_1` (command +4, port +8) and counts its retries. */
void func_0022D9C0(u32 *param_1)
{
    int r;
    int k;
    int cmd;
    u8 *p;
    u8 *q;

    r = -1;
    k = param_1[2];
    cmd = param_1[1];
    p = g_0074A140_r + k * 0x14;
    switch (cmd) {
    case 0:
        r = func_00141EB8(k, 0, p + 4, p + 8, 0);
        break;
    case 7:
        r = func_00141880(k, 0, (char *)(param_1 + 5));
        break;
    case 8:
        r = func_001420A8(k, 0, (char *)(param_1 + 5), 0, 1, g_0074A180_r + k * 0x40);
        break;
    case 9:
        r = func_001423C8(k, 0);
        break;
    default:
        q = g_0074A0A0_r + k * 0x98;
        switch (cmd) {
        case 1:
            r = func_00141758(k, 0, (char *)(q + 0x18), *(u32 *)q);
            break;
        case 2:
            r = func_001418B8(*(u32 *)(q + 8));
            break;
        case 3:
            r = func_00141978(*(u32 *)(q + 8), *(u32 *)(q + 0xC), *(u32 *)(q + 4));
            break;
        case 4:
            r = func_00141B08(*(u32 *)(q + 8), PS2_PTR(*(u32 *)(q + 0x14)), *(u32 *)(q + 0x10));
            break;
        case 5:
            r = func_00141C20(*(u32 *)(q + 8), PS2_PTR(*(u32 *)(q + 0x14)), *(u32 *)(q + 0x10));
            break;
        case 6:
            r = func_001425B8(*(u32 *)(q + 8));
            break;
        }
        break;
    }
    if (r == 0) {
        param_1[3] = 0;
        *param_1 = 1;
    } else {
        param_1[3] = param_1[3] + 1;
        if ((int)param_1[3] >= 3) {
            param_1[3] = 0;
            *param_1 = 2;
        }
    }
}
/* MISSING ['0x40e940', '0x40e944', '0x40e948', '0x40e94c', '0x40e950', '0x40e954', '0x40e958', '0x40e95c', '0x40e960', '0x40e964'] */

extern u8 g_005BBF18_win[];     /* message window object (index +0x148, mode +0x124) */
extern u8 g_005BC3A0_flags[];   /* window flags (bit 5: wait for the reader, bit 3: wait for the box) */
extern u8 g_005BC3A4_flags[];
extern u8 g_0068F3E0_boxes[];   /* message boxes, 0x128 bytes each, state at +0x40D3 */
extern u16 g_00693388_bits[];
extern u8 g_00669DB2_set[];
extern u8 g_0069382B_state[];

/* 0x0022F510, 0x218 bytes. Message window wait step (flags 0x005BC3A0): waits for the file reader, then for the box. */
void func_0022F510(void)
{
    u8 *f;
    int k;
    u8 st;
    int ok;
    u8 v;

    f = (void *)g_005BC3A0_flags;
    v = *f;
    if (v & 0x20) {
        if (func_00102960(0) != 0) {
            *f &= 0xDF;
            func_0022F730(1);
            *f |= 8;
        }
    } else if (v & 8) {
        k = *(int *)(g_005BBF18_win + 0x148);
        if (k == 2) {
            st = (g_0068F3E0_boxes + k * 0x128)[0x40D3];
            if (st == 3) {
                func_001AFE20(k);
                *f &= 0xF7;
            } else if (st == 0) {
                *f = v & 0xF7;
            }
        } else if (*(int *)(g_005BBF18_win + 0x124) == 0) {
            if ((g_0068F3E0_boxes + k * 0x128)[0x40D3] == 0) {
                *f = v & 0xF7;
                g_00693388_bits[1] |= 0x8000;
                g_00693388_bits[0] |= 0x8000;
                func_0017E110(g_00669DB2_set[0]);
                func_0023B530(g_00669DB2_set[1]);
            }
        } else {
            st = (g_0068F3E0_boxes + k * 0x128)[0x40D3];
            ok = 1;
            if (st == 0 || st == 1 || st == 8 || st == 3)
                ok = 0;
            if (!ok)
                *f &= 0xF7;
        }
    }
    f = (void *)g_005BC3A4_flags;
    if ((*f & 8) && g_0069382B_state[0] == 3) {
        func_001AFE20(3);
        *f &= 0xF7;
    }
}
/* MISSING ['0x5bc03c', '0x693703'] */

/* MISSING ['0x5bc050', '0x5bc054', '0x692da0', '0x692da4'] */

/* 0x00247970, 0x48 bytes, matching. */
void func_00247970(void)
{
  if ((*(u32 *)(g_00752940 + 0x0)) != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(*(int *)g_00752940));
    (*(u32 *)(g_00752940 + 0x0)) = 0;
    func_00102EC0((unsigned char *)PS2_PTR((*(u32 *)(g_00752940 + 0x4))));
    (*(u32 *)(g_00752940 + 0x4)) = 0;
  }
  return;
}

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* MISSING ['0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c'] */

/* MISSING ['0x410ac0', '0x410ac4', '0x5b4d80', '0x5b4d84', '0x5b4d88', '0x5b4d90', '0x5b4d94', '0x5b4d98', '0x5b4de0', '0x5b4de4', '0x5b4fc0', '0x5b4fc4', '0x5b4fc8', '0x5b4fd0', '0x5b4fd4', '0x5b4fd8', '0x5b5020', '0x5b5024', '0x76ec60', '0x76ec64', '0x76ec68', '0x76ec6c', '0x76ec70', '0x76ec74', '0x76ec78', '0x76ec7c', '0x76ec80', '0x76ec84', '0x76ec88', '0x76ec8c', '0x76ec90', '0x76ec94', '0x76ec98', '0x76ec9c'] */

/* The records 0x00271A10 picks (0x0043F5E8-0x0043F990), as the symbols its cases load. */
extern u8 g_0043F5E8_rec[];
extern u8 g_0043F600_rec[];
extern u8 g_0043F610_rec[];
extern u8 g_0043F630_rec[];
extern u8 g_0043F650_rec[];
extern u8 g_0043F670_rec[];
extern u8 g_0043F690_rec[];
extern u8 g_0043F6B8_rec[];
extern u8 g_0043F6D0_rec[];
extern u8 g_0043F6E0_rec[];
extern u8 g_0043F700_rec[];
extern u8 g_0043F720_rec[];
extern u8 g_0043F740_rec[];
extern u8 g_0043F760_rec[];
extern u8 g_0043F770_rec[];
extern u8 g_0043F780_rec[];
extern u8 g_0043F7A0_rec[];
extern u8 g_0043F7C0_rec[];
extern u8 g_0043F7D0_rec[];
extern u8 g_0043F7F0_rec[];
extern u8 g_0043F810_rec[];
extern u8 g_0043F830_rec[];
extern u8 g_0043F840_rec[];
extern u8 g_0043F850_rec[];
extern u8 g_0043F860_rec[];
extern u8 g_0043F870_rec[];
extern u8 g_0043F880_rec[];
extern u8 g_0043F890_rec[];
extern u8 g_0043F8A0_rec[];
extern u8 g_0043F8C0_rec[];
extern u8 g_0043F8E0_rec[];
extern u8 g_0043F900_rec[];
extern u8 g_0043F920_rec[];
extern u8 g_0043F940_rec[];
extern u8 g_0043F950_rec[];
extern u8 g_0043F960_rec[];
extern u8 g_0043F970_rec[];
extern u8 g_0043F980_rec[];
extern u8 g_0043F990_rec[];

/* 0x00271A10, 0x22C bytes, matching. Sets object p's record (one of 39 at 0x0043F5E8..) and kind, then starts it (func_00271E70). */
void func_00271A10(int param_1, int param_2)
{
    u8 *p = (u8 *)PS2_PTR(param_1);
    u8 *r;

    switch (param_2) {
    case 0:
        r = g_0043F5E8_rec;
        break;
    case 1:
        r = g_0043F600_rec;
        break;
    case 2:
        r = g_0043F610_rec;
        break;
    case 3:
        r = g_0043F630_rec;
        break;
    case 4:
        r = g_0043F650_rec;
        break;
    case 5:
        r = g_0043F670_rec;
        break;
    case 6:
        r = g_0043F690_rec;
        break;
    case 7:
        r = g_0043F6B8_rec;
        break;
    case 8:
        r = g_0043F6D0_rec;
        break;
    case 9:
        r = g_0043F6E0_rec;
        break;
    case 10:
        r = g_0043F700_rec;
        break;
    case 11:
        r = g_0043F720_rec;
        break;
    case 12:
        r = g_0043F740_rec;
        break;
    case 13:
        r = g_0043F760_rec;
        break;
    case 14:
        r = g_0043F770_rec;
        break;
    case 15:
        r = g_0043F780_rec;
        break;
    case 16:
        r = g_0043F7A0_rec;
        break;
    case 17:
        r = g_0043F7C0_rec;
        break;
    case 18:
        r = g_0043F7D0_rec;
        break;
    case 19:
        r = g_0043F7F0_rec;
        break;
    case 20:
        r = g_0043F810_rec;
        break;
    case 21:
        r = g_0043F830_rec;
        break;
    case 22:
        r = g_0043F840_rec;
        break;
    case 23:
        r = g_0043F850_rec;
        break;
    case 24:
        r = g_0043F860_rec;
        break;
    case 25:
        r = g_0043F870_rec;
        break;
    case 26:
        r = g_0043F880_rec;
        break;
    case 27:
        r = g_0043F890_rec;
        break;
    case 28:
        r = g_0043F8A0_rec;
        break;
    case 29:
        r = g_0043F8C0_rec;
        break;
    case 30:
        r = g_0043F8E0_rec;
        break;
    case 31:
        r = g_0043F900_rec;
        break;
    case 32:
        r = g_0043F920_rec;
        break;
    case 33:
        r = g_0043F940_rec;
        break;
    case 34:
        r = g_0043F950_rec;
        break;
    case 35:
        r = g_0043F960_rec;
        break;
    case 36:
        r = g_0043F970_rec;
        break;
    case 37:
        r = g_0043F980_rec;
        break;
    case 38:
        r = g_0043F990_rec;
        break;
    default:
        return;
    }
    *(u32 *)(p + 0x6C) = PS2_ADDR(r);
    *(int *)(p + 0x70) = param_2;
    *(u32 *)(p + 0xBC) = *(u32 *)(p + 0xBC) | 0x4000;
    func_00271E70(p);
}
/* 0x00273B10, 0x1E4 bytes. */
void func_00273B10(void)
{
    int iVar2;
    int uVar1;

  
  if ((*(u8 *)(g_0076F62F + 0x0)) == 0) {
    (*(u8 *)(g_0076F62F + 0x0)) = 0;
    iVar2 = 0;
    do {
      uVar1 = 0;
      switch(iVar2) {
      case 0:
        break;
      case 1:
        uVar1 = 1;
        break;
      case 2:
        uVar1 = 2;
        break;
      case 3:
        uVar1 = 3;
        break;
      case 4:
        uVar1 = 4;
        break;
      case 5:
        uVar1 = 5;
        break;
      case 6:
        uVar1 = 7;
        break;
      case 7:
        uVar1 = 8;
        break;
      case 8:
        uVar1 = 9;
        break;
      case 9:
        uVar1 = 10;
        break;
      case 10:
        uVar1 = 0xb;
        break;
      case 0xb:
        uVar1 = 0xd;
        break;
      case 0xc:
        uVar1 = 0xe;
        break;
      case 0xd:
        uVar1 = 0xf;
        break;
      case 0xe:
        uVar1 = 0x10;
        break;
      case 0xf:
        uVar1 = 0x11;
        break;
      case 0x10:
        uVar1 = 0x12;
        break;
      case 0x11:
        uVar1 = 0x13;
        break;
      case 0x12:
        uVar1 = 0x14;
        break;
      case 0x13:
        uVar1 = 0x15;
        break;
      case 0x14:
        uVar1 = 0x16;
        break;
      case 0x15:
        uVar1 = 0x17;
        break;
      case 0x16:
        uVar1 = 0x18;
        break;
      case 0x17:
        uVar1 = 0x19;
      }
      iVar2 = iVar2 + 1;
      *(u8 *)PS2_PTR(((*(u8 *)(g_0076F62F + 0x0)) + 0x76f617)) = uVar1;
      (*(u8 *)(g_0076F62F + 0x0)) = (*(u8 *)(g_0076F62F + 0x0)) + 1;
    } while (iVar2 < 0x18);
    func_00273AB0();
  }
  else {
    func_00273AB0();
  }
  return;
}

extern u8 g_0076F3D0[];                    /* the menu state object (g_0076F3D4 at +4) */

/* 0x00278150, 0x16C bytes. Sets the menu mode (+4 of 0x0076F3D0) and runs its set-up; +5 a
 * timer, +6 a sub-step, +7 the selected entry. */
void func_00278150(int param_1)
{
    u8 *s = g_0076F3D0;
    u32 prev = g_0076F3D0[4];

    g_0076F3D0[4] = param_1;
    switch (g_0076F3D0[4]) {
    case 0:
        func_00273B10();
        func_00276DD0();
        return;
    case 1:
        s[5] = 0xc;
        func_002771E0();
        break;
    case 2:
        s[5] = 0xc;
        break;
    case 3:
        s[5] = 0xc;
        func_00277420();
        func_00277C60();
        break;
    case 4:
        func_00277670();
        s[5] = 0;
        s[6] = 3;
        s[4] = s[7] + 6;
        break;
    case 5:
        s[6] = 3;
        s[5] = 0xc;
        func_00277960();
        func_00277C60();
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        #ifdef SW2E_PC
        func_00277B90();
#else
        {
            extern void func_00277B90(int);

            func_00277B90(prev);   /* the original passes the old mode (unused) */
        }
#endif
        break;
    case 11:
        s[5] = 0xc;
        s[6] = 4;
        break;
    case 12:
        s[5] = 0xc;
        break;
    case 13:
        s[5] = 0x32;
        func_00277E30();
        break;
    case 14:
        s[5] = 0x19;
        break;
    case 15:
        s[5] = 0xc;
        func_001B8F60(0, 6, 8);
        func_00277FB0();
        break;
    case 16:
        break;
    }
}

/* 0x002787E0, 0x88 bytes, matching. */
void func_002787E0(void)
{
    int i = 0x305;
    u8 *m = (void *)g_0076F3A0;

    do {
        func_0023ACC0(i, 1);
        i++;
    } while (0x31E >= i);
    func_0023ACC0(0x302, 2);
    func_0023ACC0(0x300, 0);
    func_0023ADA0();
    if (*(u32 *)(m + 8) != 0) {
        func_00102EC0((unsigned char *)PS2_PTR(*(u32 *)(m + 8)));
        *(u32 *)(m + 8) = 0;
        *(u32 *)m = 0;
    }
}

/* 0x00278FC0, 0x48 bytes, matching. */
void func_00278FC0(int param_1, u16 *param_2, int param_3, int p3, int p4)
{
  func_001ABE40((unsigned char *)PS2_PTR((*(u32 *)(g_0076F3AC + 0x0))),param_1,((short *)param_2)[0],((short *)param_2)[1],0,((short *)param_2)[2],((short *)param_2)[3],param_3, p4, p3);
  return;
}

/* 0x00279010, 0x60 bytes, matching. Draws picture `i` of the menu's pack at pos (x, y), scaled (sx, sy). */
void func_00279010(float sx, float sy, int i, short *pos, int alpha, int centred, int layer)
{
    float p[4];

    p[0] = (float)(int)pos[0];
    p[1] = (float)(int)pos[1];
    p[2] = 0;
    p[3] = 0;
    func_001ABB90(sx, sy, (unsigned char *)PS2_PTR((*(u32 *)(g_0076F3AC + 0x0))), i, p, alpha, layer, centred);
}

/* 0x00279070, 0x64 bytes, matching. The same with a second picture index `j` (func_001ABF20). */
void func_00279070(float sx, float sy, int i, int j, short *pos, int alpha, int centred, int layer)
{
    float p[4];

    p[0] = (float)(int)pos[0];
    p[1] = (float)(int)pos[1];
    p[2] = 0;
    p[3] = 0;
    func_001ABF20(sx, sy, (unsigned char *)PS2_PTR((*(u32 *)(g_0076F3AC + 0x0))), i, j, p, alpha, layer, centred);
}

/* 0x002790E0, 0x5C bytes, matching. The TEX0 of picture `i` of the menu's pack (buffer 0x1320 in field
 * mode, else 0x1D00). */
unsigned long long func_002790E0(int i, int layer)
{
    u8 *pack = (u8 *)PS2_PTR(*(u32 *)(g_0076F3AC + 0x0));
    int *t = (int *)(pack + 0x10);

    return func_00104E70(pack + *(int *)(pack + 8) * t[i * 2],
                         g_0045D1C8 == 1 ? 0x1320 : 0x1D00, 0x3FFC, layer);
}

/* MISSING ['0x76f790', '0x76f794', '0x76f798', '0x76f79c', '0x76f7a0', '0x76f7a4', '0x76f7a8', '0x76f7ac', '0x76f7b8'] */

/* MISSING ['0x43fe50'] */

/* 0x002863E0, 0x3C bytes, matching. */
void func_002863E0(unsigned long long param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6)
{
  func_002CC190((unsigned char *)PS2_PTR(param_2),param_1,param_3,param_4,0,param_5,param_6,0x80, p6, 0);
  return;
}

/* MISSING ['0x4112a0', '0x4112a4', '0x4112a8', '0x4112ac', '0x4112b0', '0x4112b4', '0x4112b8', '0x4112bc', '0x4112c0'] */

/* 0x00290390, 0xD4 bytes, matching. */
void func_00290390(int param_1, int param_2, int param_3, int param_4)
{
    u8 l[4];
    u32 k;
    int n;
    u8 *p;

    n = 0;
    p = l;
    for (k = 0; k < 2; k++, p++) {
        u32 v = func_00362600(0, k);

        *p = v;
        if (v < 0x1F)
            n++;
    }
    if (n != 0)
        func_0029A1C0(param_1, param_2, param_3, param_4, l, 2, 2, 0, 3, 0, 0);
}

/* MISSING ['0x4114d8', '0x4114dc', '0x4114e0'] */

/* MISSING ['0x411820', '0x411824', '0x411828', '0x41182c', '0x411830', '0x411834', '0x411838', '0x41183c', '0x411840', '0x411844', '0x411848', '0x41184c', '0x411850', '0x411854', '0x411858', '0x41185c'] */

/* MISSING ['0x411890', '0x411894', '0x411898', '0x41189c'] */

/* MISSING ['0x411980', '0x411984', '0x411988', '0x41198c', '0x411990', '0x411994', '0x411998', '0x41199c', '0x4119a0', '0x4119a4'] */

/* 0x0029D230, 0xD4 bytes, matching. */
void func_0029D230(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    u32 uVar5;
    u32 auStack_20[6];
    u8 auStack_8[8];
    u8 * puVar4;
    u32 * puVar3;
    int uVar1;
    u32 uVar2;

  
  uVar5 = 0;
  puVar4 = auStack_8;
  puVar3 = auStack_20;
  do {
    uVar1 = func_00362C10(0,uVar5);
    *puVar4 = uVar1;
    uVar2 = func_00362D10(0,uVar5);
    *puVar3 = uVar2;
    uVar5 = uVar5 + 1;
    puVar4 = puVar4 + 1;
    puVar3 = puVar3 + 1;
  } while (uVar5 < 6);
  func_0029ABA0(param_1,param_2,param_3,param_4,auStack_8,6,param_5,(int *)(auStack_20), 1);
  return;
}

/* MISSING ['0x411b50', '0x411b54', '0x411b58'] */

extern u8 g_0077CEA0[0xD0];

/* 0x002A7CE0, 0xA4 bytes, matching. */
void func_002A7CE0(void)
{
    int * piVar2;
    int iVar1;

  
  iVar1 = 0;
  piVar2 = (int *)g_0077CEA0;
  do {
    if ((piVar2[2] != 0x11) && (piVar2[3] == 0)) {
      if (*piVar2 != 0) {
        func_00103000(0);
        func_00102EC0((unsigned char *)PS2_PTR(*piVar2));
        func_00103000(1);
        *piVar2 = 0;
      }
      if (piVar2[1] != 0) {
        func_00102EC0((unsigned char *)PS2_PTR(piVar2[1]));
        piVar2[1] = 0;
      }
      piVar2[2] = 0x11;
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 0x10;
  } while (iVar1 < 4);
  return;
}

/* 0x002A9610, 0x44 bytes, matching. */
void func_002A9610(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6)
{
  func_001ABE40((unsigned char *)PS2_PTR(param_1),1,param_2,param_3,0,param_4,param_5,(u8)param_6, p6, 0);
  return;
}

/* MISSING ['0x411eb0', '0x411eb4', '0x411eb8', '0x411ebc'] */

/* MISSING ['0x411ec0', '0x411ec4', '0x411ec8', '0x411ecc', '0x45cec7'] */

/* MISSING ['0x411ed0', '0x411ed4', '0x411ed8', '0x411edc', '0x411ee0', '0x411ee4'] */

/* MISSING ['0x411ef0', '0x411ef4', '0x411ef8', '0x411efc', '0x411f00', '0x411f04'] */

/* MISSING ['0x795ff0', '0x795ff4', '0x795ff8', '0x795ffc'] */

/* MISSING ['0x795fc4', '0x795fc8', '0x795fcc'] */

/* MISSING ['0x795790'] */

/* 0x002CE160, 0x44 bytes, matching. */
void func_002CE160(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6)
{
  func_001ABE40((unsigned char *)PS2_PTR(param_1),0x28,param_2,param_3,0,param_4,param_5,(u8)param_6, p6, 0);
  return;
}

/* 0x002D68F0, 0x34 bytes, matching. */
void func_002D68F0(void)
{
  if ((*(u32 *)(g_00799A6C + 0x0)) != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(*(int *)g_00799A6C));
  }
  (*(u32 *)(g_00799A6C + 0x0)) = 0;
  return;
}

/* 0x002D6990, 0xA4 bytes, matching. */
void func_002D6990(float sx, float sy, int i, int x, int y, int z, int layer, int alpha, int on)
{
    float pos[4];
    u8 rgba[4];

    pos[0] = (float)x;
    pos[1] = (float)y;
    pos[2] = (float)z;
    pos[3] = 1.0f;
    rgba[0] = on != 0 ? 0x80 : 0x40;
    rgba[1] = on != 0 ? 0x80 : 0x40;
    rgba[2] = on != 0 ? 0x80 : 0x40;
    rgba[3] = (u8)alpha;
    DRAW_IMAGE_RGBA(sx, sy, (u8 *)PS2_PTR(*(u32 *)g_00799A6C), i, pos, (const u32 *)rgba, layer, 0);
}

/* 0x002D8280, 0x38 bytes, matching. */
void func_002D8280(u8 *param_1)
{
  if (*(int *)(param_1 + 0x78) != 5) {
    func_001AFE20(*(int *)((u8 *)(param_1) + 0x78));
  }
  (*(u8 *)(g_006934B9 + 0x0)) = 0;
  func_001B8BF0();
  return;
}

/* 0x002D8730, 0x1D4 bytes, matching. Writes into `out` the text of line `kind` (0-4) for object `o`'s
 * mode (+0x70: 1, 2 or other). */
extern char g_004426C0[], g_004426E0[], g_00442700[], g_00442718[], g_00442720[], g_00442740[];
extern char g_00442760[], g_00442778[], g_00442780[], g_00442790[];
void func_002D8730(u8 *param_1, int param_2, int param_3)
{
    char buf[1024];

    if (*(int *)(param_1 + 0x70) == 1)
        func_001204B0(buf, g_004426C0, func_0022DBB0());
    else if (*(int *)(param_1 + 0x70) == 2)
        func_001204B0(buf, g_004426E0, func_0022DBB0());
    else
        func_001204B0(buf, g_00442700, func_0022DBB0());
    switch (param_2) {
    case 0:
        if (*(int *)(param_1 + 0x70) == 1) {
            func_001204B0(PS2_PTR(param_3), g_00442718, g_00442720);
            return;
        }
        if (*(int *)(param_1 + 0x70) == 2)
            func_001204B0(PS2_PTR(param_3), g_00442718, g_00442740);
        else
            func_001204B0(PS2_PTR(param_3), g_00442718, g_00442760);
        break;
    case 1:
        func_001204B0(PS2_PTR(param_3), g_00442718, buf);
        break;
    case 2:
        func_001204B0(PS2_PTR(param_3), g_00442778, buf, buf);
        break;
    case 3:
        func_001204B0(PS2_PTR(param_3), g_00442778, buf, g_00442780);
        break;
    case 4:
        func_001204B0(PS2_PTR(param_3), g_00442778, buf, g_00442790);
        break;
    case 5:
        break;
    }
}

/* MISSING ['0x45d610'] */

/* MISSING ['0x45d610'] */

/* 0x002E0000, 0x3C bytes, matching. */
void func_002E0000(int param_1, int p1, int p2, int p3, int p4)
{
  func_002DFF70(param_1, p1, p2, p3, p4);
  func_002456C0(param_1, PS2_ADDR(g_00442A00), PS2_ADDR(g_00442BA0));
  return;
}

/* 0x002E0040, 0x3C bytes, matching. */
void func_002E0040(int param_1, int p1, int p2, int p3, int p4)
{
  func_002DFF40(param_1, p1, p2, p3, p4);
  func_002456C0(param_1, PS2_ADDR(g_00442A00), PS2_ADDR(g_00442BA8));
  return;
}

/* 0x002E18C0, 0x154 bytes. */
void func_002E18C0(u8 *param_1, float *param_2, int param_3)
{
    float afStack_20[3];
    float fStack_10;
    float fStack_8;
    float fVar1;
    u32 uStack_14;
    u32 uStack_4;
    u32 uStack_c;

  
  g_70000718 = PS2_ADDR(afStack_20);
  fVar1 = *(float *)(param_1 + 0xc) + 0.1f;
  uStack_c = 0;
  afStack_20[1] = 0.0f;
  uStack_4 = 0x3f800000;
  uStack_14 = 0x3f800000;
  if ((param_3 & 1) == 0) {
    afStack_20[2] = param_2[2] - fVar1;
    fStack_8 = param_2[6] + fVar1;
    g_70000710 = 0.0f;
    g_70000714 = fVar1 * 2.0f + (param_2[6] - param_2[2]) + 0.0f;
  }
  else {
    afStack_20[0] = *param_2 - fVar1;
    fStack_10 = param_2[4] + fVar1;
    g_70000710 = fVar1 * 2.0f + (param_2[4] - *param_2) + 0.0f;
    g_70000714 = 0.0f;
  }
  if (param_3 == 0) {
    afStack_20[0] = param_2[4] + fVar1;
    fStack_10 = afStack_20[0];
  }
  else if (param_3 == 1) {
    afStack_20[2] = param_2[6] + fVar1;
    fStack_8 = afStack_20[2];
  }
  else if (param_3 == 2) {
    afStack_20[0] = *param_2 - fVar1;
    fStack_10 = afStack_20[0];
  }
  else {
    afStack_20[2] = param_2[2] - fVar1;
    fStack_8 = afStack_20[2];
  }
  g_7000071C = g_70000718;
  ((int (*)(u8 *))PS2_FUNC(((ps2ptr *)g_00442D20)[(int)param_3 * 2]))(param_1);   /* (a0 passed on) */
  return;
}

/* 0x002E67B0, 0x44 bytes, matching. */
void func_002E67B0(int p0, int p1)
{
  if (((*(int *)(g_00669F60 + 0x3C)) < 0x5dc) && (((*(u32 *)(g_00669F60 + 0x0)) & 2) != 0)) {
    func_0019EBA0(p0, p1);
  }
  return;
}

/* MISSING ['0x7a1c10', '0x7a1c14', '0x7a1c18', '0x7a1c1c', '0x7a1e30', '0x7a1e34'] */

/* 0x002EF080, 0xCC bytes, matching. */
void func_002EF080(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int p6)
{
    func_002C7310(param_2, param_3, 0, param_4, param_5, 0x80, p6);
    func_001ABE40((unsigned char *)PS2_PTR(param_1), 0x3c, param_2 + param_4 / 2, param_3 + param_5 / 2, 0,
                  -1, -1, (u8)param_6, p6, 1);
}

/* MISSING ['0x45cff0', '0x45cff4', '0x45cff8', '0x45cffc', '0x45d6ec'] */

/* MISSING ['0x45d73c'] */

/* MISSING ['0x45d730'] */

/* MISSING ['0x417468', '0x41746c', '0x417470'] */

extern char g_00459540[];    /* "%4d" */
extern char g_00459550[];    /* "%d" */
extern char g_00459580[];    /* "%3d:%02d:%02d" */

/* 0x00382770, 0x608 bytes, matching. */
void func_00382770(int param_1, int param_2, int *param_3)
{
    char buf[16];
    int y;
    int w;
    u32 t, r, s;
    u8 *q;

    y = param_1 * 0x5c + 0x3d;
    if (param_2 != 0)
        func_002C7A30(0, y, 0, 0x200, 0x5c, 0x80, 1);
    else
        func_002C7310(0, y, 0, 0x200, 0x5c, 0x80, 1);
    q = func_001050F0();
    *(unsigned long long *)(q + 0x10) = 0x8000000044;
    *(unsigned long long *)(q + 0x18) = 0x43;
    func_00105230(q, 1);
    if (*param_3 == 0) {
        w = TEXT_W(16.0f, (const unsigned char *)func_00372E50());
        (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        func_00146270((const unsigned char *)func_00372E50(), (0x200 - w) / 2, y + 0x26, 1, 0);
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
    } else {
        func_003B5970(8, y + 0xb, 0, 0x1f0, 0x18, 0x80, 1);
        (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        func_00146B40((const unsigned char *)(param_3 + 10), 0x14, y + 0xe, 0x7a, 0x10, 1, 0);
        (*(u32 *)(g_0056CCA4 + 0x0)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 6;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 6;
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        func_00146B40((const unsigned char *)func_003724D0(param_3[1]), 0x9e, y + 0xe, 0xd4, 0x10, 1, 0);
        (*(u32 *)(g_0056CCA4 + 0x1C)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x20)) = 0x41800000;
        (*(u32 *)(g_0056CCA4 + 0x0)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x4)) = 5;
        (*(u32 *)(g_0056CCA4 + 0x8)) = 5;
        (*(u32 *)(g_0056CCA4 + 0xC)) = 5;
        func_001204B0(buf, g_00459540, param_3[2]);
        func_002C4F40(16.0f, buf, 0x178, y + 0xe, 1, 0, 6);
        func_003B53C0(0x1ac, y + 6, 0, 0x80, 1, param_3[3]);
        func_002C4C50(16.0f, func_00372A10(param_3[4]), 0x18c, y + 0x3c, 0x5c, 1, 0, 6);
        func_001204B0(buf, g_00459550, param_3[5]);
        func_002C5020(16.0f, buf, 0x1d8, y + 0x26, 1, 0, 6);
        func_003B5410(0x1d8, y + 0x22, 0, 0x80, 1, 6);
        func_003B5410(0xf8, y + 0x22, 0, 0x80, 1, 4);
        func_001204B0(buf, g_00459550, param_3[6]);
        func_002C5020(16.0f, buf, 0x168, y + 0x26, 1, 0, 6);
        func_003B5410(0x18, y + 0x22, 0, 0x80, 1, 1);
        CALL_002C4D60(16.0f, (char *)PS2_PTR(g_0042F880[param_3[7]]), 0xd4, y + 0x26, 1, 0, 6);
        func_003B5410(0x18, y + 0x37, 0, 0x80, 1, 0);
        t = param_3[8];
        if (t > 0xcdfe5c4)
            t = 0xcdfe5c4;
        r = t % 180000;
        s = r / 3000;
        r = r % 3000;
        func_001204B0(buf, g_00459580, t / 180000, s, r / 50);
        func_002C5020(16.0f, buf, 0xd4, y + 0x3c, 1, 0, 6);
        func_003B5410(0xf8, y + 0x37, 0, 0x80, 1, 2);
        func_001204B0(buf, g_00459550, param_3[9]);
        func_002C5020(16.0f, buf, 0x168, y + 0x3c, 1, 0, 6);
        func_002CA490(0x10, y + 0x37, 0, 0xd0, 3, 0x80, 1);
        func_002CA490(0x10, y + 0x4c, 0, 0xd0, 3, 0x80, 1);
        func_002CA490(0x184, y + 0x37, 0, 0x6c, 3, 0x80, 1);
        func_002CA490(0xf0, y + 0x37, 0, 0x84, 3, 0x80, 1);
        func_002CA490(0xf0, y + 0x4c, 0, 0x84, 3, 0x80, 1);
        func_002CA490(0x184, y + 0x4c, 0, 0x6c, 3, 0x80, 1);
    }
}
/* 0x00383270, 0x40 bytes, matching. */
void func_00383270(int param_1, int param_2, int param_3, int p3)
{
  func_001ABE40((unsigned char *)PS2_PTR(param_1),0xd1,param_2,param_3,0,0x160,0x38,0x80, p3, 0);
  return;
}

/* 0x003832E0, 0x44 bytes, matching. */
void func_003832E0(int param_1, int param_2, int param_3, int param_4, int p4)
{
  func_001ABE40((unsigned char *)PS2_PTR(param_1),param_4 + 0x5f,param_2,param_3,0,200,0x28,0x80, p4, 0);
  return;
}

/* 0x00383330, 0x30 bytes, matching. */
void func_00383330(int param_1, int param_2, int p2, int p3, int p4, int p5)
{
  func_001ABE40((unsigned char *)PS2_PTR(param_1),param_2 + 0xa4, p2, p3, p4, 0xe8, 0x20, 0x80, p5, 0);
  return;
}

/* 0x00383610, 0x40 bytes, matching. */
void func_00383610(int param_1, int param_2, int param_3, int param_4, int p4)
{
  func_001ABE40((unsigned char *)PS2_PTR(param_1),0x14d,param_2,param_3,0,0xe0,0x98,param_4, p4, 0);
  return;
}

/* 0x00383650, 0x22C bytes, matching. Draws a team window: 8 officer names (ids), those also in `param_7` greyed. */
void func_00383650(int param_1, int param_2, int param_3, int param_4, int param_5, int *param_6, int *param_7)
{
    int i, k;
    int id, v;
    int found, ok;
    int c;
    int dx, dy;
    int tx, ty;

    func_002C7310(param_2, param_3, 0, 0x200, 0xF8, param_5, param_4);
    if (param_5 == 0x80) {
        func_00383610(param_1, param_2 + 0x90, param_3 + 0x30, param_5, param_4);
        for (i = 0; i < 8; i++) {
            dx = i / 4 * 0x15E + 0x10;
            dy = i % 4 * 0x30 + 0x24;
            tx = dx + 4;
            ty = dy + 6;
            id = *param_6;
            found = 0;
            for (k = 0; k < 7; k++) {
                v = param_7[k];
                ok = 0;
                if (!(v < 0) && v < 0x19F)
                    ok = 1;
                if (ok && v == id) {
                    found = 1;
                    break;
                }
            }
            if (found)
                c = 0x40;
            else
                c = 0x80;
            func_001ABE40((unsigned char *)PS2_PTR(param_1), 0x14E, param_2 + dx, param_3 + dy, 0, 0x88, 0x1C, c,
                          param_4, 0);
            if (found)
                found = 0;
            else
                found = 6;
            func_002C4C50(16.0f, func_002F2890(id), param_2 + tx, param_3 + ty, 0x7A, param_4, 0, found);
            param_6++;
        }
    }
    func_001ABE40((unsigned char *)PS2_PTR(param_1), 0x14F, param_2 + 0xC4, param_3 + 0x58, 0, 0x78, 0x40, param_5,
                  param_4, 0);
}
/* 0x00383AB0, 0x40 bytes, matching. */
void func_00383AB0(int param_1, int param_2, int param_3, int param_4, int param_5, int p5)
{
  func_001ABE40((unsigned char *)PS2_PTR(param_1),0xda,param_2,param_3,0,param_4,param_5,0x80, p5, 0);
  return;
}

#pragma push
#pragma opt_propagation off
/* 0x00383C10, 0x30 bytes, matching. */
void func_00383C10(u16 *param_1, int param_2)
{
    int y;
    int x;

  x = g_004595F0_s[param_2 * 2];
  y = g_004595F2[param_2 * 2];
  param_1[0] = x;
  param_1[1] = y;
  return;
}
#pragma pop

/* 0x00383C40, 0x124 bytes, matching. */
void func_00383C40(int param_1, int param_2, u8 *param_3, int param_4)
{
    u32 *w;
    float *f;

    func_00118850((unsigned char *)PS2_PTR(param_1), 0x34);
    w = (u32 *)PS2_PTR(param_1);
    f = (float *)w;
    w[0xc] = PS2_ADDR(param_3 + *(int *)(param_3 + 8) * ((int *)(param_3 + 0x10))[param_4 * 2]);
    f[7] = 1.0f;
    f[8] = 1.0f;
    switch (param_2) {
    case 0:
        w[0] = 0x65;
        f[3] = -100.0f;
        f[5] = 132.0f;
        f[4] = f[3];
        f[6] = f[5];
        f[1] = 64.0f;
        f[2] = 382.0f;
        f[10] = 0.0f;
        f[11] = 75.0f;
        break;
    case 1:
        w[0] = 99;
        f[3] = -104.0f;
        f[5] = 86.0f;
        f[4] = 394.0f;
        f[6] = f[5];
        f[7] = 0.5f;
        f[8] = 0.5f;
        f[1] = 0.0f;
        f[2] = 255.0f;
        f[10] = 300.0f;
        f[11] = 360.0f;
        break;
    }
}

/* 0x0038F560, 0x54 bytes, matching. */
void func_0038F560(void)
{
  func_003A9AF0(1);
  func_003A5E20();
  if (g_0045D7D8 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_0045D7D8));
    g_0045D7D8 = 0;
  }
  if (g_0045D7D4 != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(g_0045D7D4));
    g_0045D7D4 = 0;
  }
  return;
}

/* MISSING ['0x7ba7f8'] */

/* 0x003A5E20, 0x174 bytes. */
void func_003A5E20(void)
{
    u8 * iVar1;
    int iVar2;

  
  (*(u32 *)(g_007BACC4 + 0x6C)) = 0;
  (*(u32 *)(g_007BACC4 + 0x70)) = 0;
  iVar2 = 0;
  (*(u32 *)(g_007BACC4 + 0x74)) = 0;
  (*(u32 *)(g_007BACC4 + 0x78)) = 0;
  (*(u32 *)(g_007BACC4 + 0x7C)) = 0;
  (*(u32 *)(g_007BACC4 + 0x80)) = 0;
  (*(u32 *)(g_007BACC4 + 0x108)) = 0;
  (*(u32 *)(g_007BACC4 + 0x120)) = 0;
  (*(u32 *)(g_007BACC4 + 0x10C)) = 0;
  (*(u32 *)(g_007BACC4 + 0x110)) = 0;
  (*(u32 *)(g_007BACC4 + 0x114)) = 0;
  (*(u32 *)(g_007BACC4 + 0x118)) = 0;
  (*(u32 *)(g_007BACC4 + 0x11C)) = 0;
  (*(u32 *)(g_007BACC4 + 0x124)) = 0;
  (*(u32 *)(g_007BACC4 + 0x128)) = 0xffffffff;
  (*(u32 *)(g_007BACC4 + 0x84)) = 0xb;
  (*(u32 *)(g_007BACC4 + 0x88)) = 0xffffffff;
  (*(u32 *)(g_007BACC4 + 0x8C)) = 1;
  (*(u32 *)(g_007BACC4 + 0x104)) = 0;
  (*(u32 *)(g_007BACC4 + 0x90)) = 1;
  iVar1 = g_007BAC40;
  do {
    *(u8 *)(iVar1 + 0x1b0) = 0xff;
    iVar2 = iVar2 + 5;
    *(u8 *)(iVar1 + 0x1c9) = 0;
    *(u8 *)(iVar1 + 0x1fb) = 0;
    *(u8 *)(iVar1 + 0x214) = 0;
    *(u8 *)(iVar1 + 0x1e2) = 0x1e;
    *(u8 *)(iVar1 + 0x1b1) = 0xff;
    *(u8 *)(iVar1 + 0x1ca) = 0;
    *(u8 *)(iVar1 + 0x1fc) = 0;
    *(u8 *)(iVar1 + 0x215) = 0;
    *(u8 *)(iVar1 + 0x1e3) = 0x1e;
    *(u8 *)(iVar1 + 0x1b2) = 0xff;
    *(u8 *)(iVar1 + 0x1cb) = 0;
    *(u8 *)(iVar1 + 0x1fd) = 0;
    *(u8 *)(iVar1 + 0x216) = 0;
    *(u8 *)(iVar1 + 0x1e4) = 0x1e;
    *(u8 *)(iVar1 + 0x1b3) = 0xff;
    *(u8 *)(iVar1 + 0x1cc) = 0;
    *(u8 *)(iVar1 + 0x1fe) = 0;
    *(u8 *)(iVar1 + 0x217) = 0;
    *(u8 *)(iVar1 + 0x1e5) = 0x1e;
    *(u8 *)(iVar1 + 0x1b4) = 0xff;
    *(u8 *)(iVar1 + 0x1cd) = 0;
    *(u8 *)(iVar1 + 0x1ff) = 0;
    *(u8 *)(iVar1 + 0x218) = 0;
    *(u8 *)(iVar1 + 0x1e6) = 0x1e;
    iVar1 = iVar1 + 5;
  } while (iVar2 < 0x19);
  func_003A9170();
  func_003A5C10();
  if ((*(u32 *)(g_007BACC4 + 0x0)) != 0) {
    func_00102EC0((unsigned char *)PS2_PTR(*(u32 *)g_007BACC4));
    (*(u32 *)(g_007BACC4 + 0x0)) = 0;
  }
  return;
}

/* 0x003A6450, 0x48 bytes, matching. */
void func_003A6450(int *param_1, int *param_2, int p2)
{
  func_003A6060(param_1, param_2, p2);
  *param_1 = *param_1 + 0xc;
  *param_2 = *param_2 + 0xc;
  return;
}

/* MISSING ['0x45d7fc'] */

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* MISSING ['0x41c400', '0x41c404', '0x41c408', '0x41c40c'] */

/* MISSING ['0x41d008', '0x41d00c', '0x41d010'] */

/* MISSING ['0x41d2e0', '0x41d2e4', '0x41d2e8', '0x41d2ec'] */
