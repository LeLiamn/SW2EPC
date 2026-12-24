/*
 * gen17_180000.c - a function between 0x00180000 and 0x003F9680, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 25 % of the original (calls and return values checked against the machine code). Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002C5020   /* its float comes last for the original callers here */
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_004174B8[0xC];
extern u8 g_0042D3E0[0x400];
extern u8 g_0056CCA4[0x24];

int func_001204B0();
int func_002F7D90();

/* 0x00386900, 0xDC0 bytes, matching. */
extern int g_0056CCA4_i[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[];
extern float g_0056CCC0[], g_0056CCC4[];
extern u8 g_00459638[], g_00459640[], g_00459648[];   /* the number formats */
typedef struct { float f[3]; } F3_386900;
#ifndef SW2E_PC
void func_002C5020(char *, int, int, int, int, int, float);
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(s, x, y, a, b, c, f)
#else
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(f, s, x, y, a, b, c)
#endif
#define PV_COLOUR(c) (g_0056CCA4_i[0] = (c), g_0056CCA8[0] = (c), \
                      g_0056CCAC[0] = (c), g_0056CCB0[0] = (c))
#define PV_SIZE(v) (g_0056CCC0[0] = (v), g_0056CCC4[0] = (v))
/* The panel's picture pack. */
#define PV_PACK(alt) ((alt) ? (u8 *)func_00365490() : (u8 *)func_0030D7D0())
/* A text in the panel's colour, 16 points. */
#define PV_TEXT(t, x, y, w, layer) \
    do { \
        const u8 *str = (const u8 *)(t); \
        tx = (x); \
        ty = (y); \
        PV_COLOUR(6); \
        PV_SIZE(16.0f); \
        func_00146B40(str, tx, ty, w, 0x10, layer, 0); \
        PV_SIZE(16.0f); \
        PV_COLOUR(5); \
    } while (0)
/* A text in the panel's colour, 16 points. */
#define PV_TEXT2(t, x, y, w, layer) \
    do { \
        const u8 *str = (const u8 *)(t); \
        tx = (x); \
        PV_COLOUR(6); \
        PV_SIZE(16.0f); \
        func_00146B40(str, tx, y, w, 0x10, layer, 0); \
        PV_SIZE(16.0f); \
        PV_COLOUR(5); \
    } while (0)
/* A line title: a cut of picture `id` (from height `v`); an icon; the force's flag; its mark; a
 * troop's life bar. (tx, ty: the caller's locals.) */
#define pv_title(alt, id, x, y, z, w, v, layer) \
    (tx = (x), ty = (y), func_001ABEA0(PV_PACK(alt), id, tx, ty, z, w, 0x18, 0, v, w, 0x18, 0x80, layer, 0))
#define pv_icon(alt, id, x, y, z, layer) \
    (ty = (y), func_001ABE40(PV_PACK(alt), id, x, ty, z, 0x18, 0x14, 0x80, layer, 0))
#define pv_flag(alt, id, x, y) \
    (pic = (id), tx = (x), ty = (y), \
     func_001ABE40((alt) ? (u8 *)func_00365480() : (u8 *)func_0030D7E0(), pic, tx, ty, 0, 0x2A, 0x2E, 0x80, 1, 0))
#define pv_mark(alt, f, x, y) \
    (tx = (x), ty = (y), pack = PV_PACK(alt), \
     func_00383880((int)PS2_ADDR(pack), func_002F6850(f), tx, ty, 0, 0x20, 0x20, 1, 0x80))
#define pv_life(alt, o, x, y) (tx = (x), func_00380990((int)PS2_ADDR(PV_PACK(alt)), o, tx, y))
static inline int pv_prov2(int p) { return p >= 0 && p < func_0030AB90(); }
extern const F3_386900 g_004174B8_f[];
#pragma push
#pragma opt_loop_invariants off
void func_00386900(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int b[4];
    int a[4];
    int rows[4];
    char buf[16];
    int nb, na, n, i, f, cx;
    u32 *list;
    int ok, tx, ty, pic;
    u8 *pack;

    ok = 0;
    if (param_2 < 0)
        ;
    else if (param_2 < func_0030AB90())
        ok = 1;
    if (!ok)
        return;
    if (!pv_prov2(func_0030AFF0(param_2)))
        return;
    nb = na = 0;
    n = func_0030C660(param_2);
    list = func_002F7B10();
    for (i = 0; i < n; i++, list++) {
        if (func_002F3DC0(*list) == 1) {
            a[na] = *list;
            na++;
        } else {
            b[nb] = *list;
            nb++;
        }
    }
    func_002C7310(param_3, param_4, param_5, 0xC4, 0x114, 0x80, param_6);
    f = func_002F8F20(func_0030AFF0(param_2));
    pv_flag(param_7, func_00382620(f), param_3 + 0x10, param_4 + 6);
    pv_mark(param_7, f, param_3 + 0x42, param_4 + 0xC);
    pv_title(param_7, 0x51, param_3 + 0x10, param_4 + 0x34, param_5, 0x28, 0, param_6);
    PV_TEXT(func_002F2890(func_002F8F20(func_0030AFF0(param_2))), param_3 + 0x38, param_4 + 0x39, 0x7A, param_6);
    func_002CA490(param_3 + 8, param_4 + 0x4D, param_5, 0xB4, 3, 0x80, param_6);
    pv_title(param_7, 0x51, param_3 + 0x10, param_4 + 0x50, param_5, 0x28, 0x18, param_6);
    {
        const u8 *str = (const u8 *)func_0030ABF0(param_2);

        tx = param_3 + 0x38;
        ty = param_4 + 0x55;
        PV_COLOUR(6);
        PV_SIZE(16.0f);
        func_00146270(str, tx, ty, param_6, 0);
        PV_SIZE(16.0f);
        PV_COLOUR(5);
    }
    func_002CA490(param_3 + 8, param_4 + 0x69, param_5, 0xB4, 3, 0x80, param_6);
    if (param_1 == 0) {
        for (i = 0; i < 3; i++) {
            pv_title(param_7, 0x51, param_3 + 0x10, param_4 + 0x6A + i * 0x1A, param_5, 0x28, 0x30, param_6);
            if (i < nb) {
                PV_TEXT2(func_002F2890(b[i]), param_3 + 0x38, param_4 + 0x6C + i * 0x1A, 0x7A, param_6);
                pv_life(param_7, b[i], param_3 + 0x38, param_4 + 0x7C + i * 0x1A);
            }
        }
        func_002CA490(param_3 + 0x10, param_4 + 0xBD, param_5, 0xA4, 3, 0x80, param_6);
        for (i = 0; i < 3; i++) {
            pv_title(param_7, 0x51, param_3 + 0x10, param_4 + 0xC0 + i * 0x1A, param_5, 0x28, 0x48, param_6);
            if (i < na) {
                PV_TEXT2(func_002F2890(a[i]), param_3 + 0x38, param_4 + 0xC2 + i * 0x1A, 0x7A, param_6);
                pv_life(param_7, a[i], param_3 + 0x38, param_4 + 0xD2 + i * 0x1A);
            }
        }
        return;
    }
    for (i = 0; i < 3; i++) {
        *(F3_386900 *)rows = *(F3_386900 *)g_004174B8;
        n = i;
        pv_title(param_7, 0x122, param_3 + 0x10, param_4 + 0x68 + i * 0x18, param_5, 0x38, (unsigned)rows[i] * 0x18, param_6);
        func_002CA490(param_3 + 0x10, param_4 + 0x7E + i * 0x18, param_5, 0xA4, 3, 0x80, param_6);
    }
    n = func_0030AD80(param_2);
    func_001204B0(buf, g_00459638, n, func_0030AE80(param_2));
    CALL_002C5020(16.0f, buf, param_3 + 0xA8, param_4 + 0x6C, param_6, 0, 6);
    n = func_0030B090(param_2);
    func_001204B0(buf, g_00459638, n, func_0030ACE0(param_2));
    CALL_002C5020(16.0f, buf, param_3 + 0xA8, param_4 + 0x84, param_6, 0, 6);
    if (func_0032EB10() != 0 || pv_prov2(func_00327D50()))
        func_001204B0(buf, g_00459640, func_002F7D90(6, (int (*)())func_002F8500, param_2, 0, 0, 0));
    else
        func_001204B0(buf, g_00459648);
    CALL_002C5020(16.0f, buf, param_3 + 0xA8, param_4 + 0x9C, param_6, 0, 6);
    pv_title(param_7, 0x122, param_3 + 0x10, param_4 + 0xB0, param_5, 0x38, 0x60, param_6);
    PV_TEXT(PS2_PTR(((ps2ptr *)g_0042D3E0)[func_0030AC90(param_2, 0)]), param_3 + 0x48, param_4 + 0xB6, 0x78, param_6);
    PV_TEXT(func_00372E10(func_0030AC90(param_2, 1)), param_3 + 0x48, param_4 + 0xCA, 0x6C, param_6);
    func_002CA490(param_3 + 0x10, param_4 + 0xDC, param_5, 0xA4, 3, 0x80, param_6);
    pv_title(param_7, 0x122, param_3 + 0x10, param_4 + 0xDC, param_5, 0x38, 0x78, param_6);
    for (i = 0, cx = param_3 + 0x48; i < 4; i++) {
        if (func_0030B240(param_2, i + 1) == 2) {
            pv_icon(param_7, i + 0x124, cx, param_4 + 0xDD, param_5, param_6);
            cx += 0x1A;
        }
    }
    func_002CA490(param_3 + 0x10, param_4 + 0xF2, param_5, 0xA4, 3, 0x80, param_6);
    pv_title(param_7, 0x122, param_3 + 0x10, param_4 + 0xF4, param_5, 0x38, 0x90, param_6);
    if (func_0030B240(param_2, 0) == 2)
        tx = param_3 + 0x48,
        pv_icon(param_7, 0x123, tx, param_4 + 0xF5, param_5, param_6);
}
#pragma pop
/* MISSING ['0x4174b8', '0x4174bc', '0x4174c0'] */
