/*
 * object_part_tests.c - the box tests of a map object's parts (gates, walls, buildings): the
 * parts shown (bit mask of the object's record) are tested one after the other, by kind.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_OBJECT_PART_TESTS_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original callers here see the class as a byte. */
#define SW2E_OWN_PROTO_func_001FF260
#define SW2E_OWN_PROTO_func_001FF290
int func_001FF260(unsigned short *, unsigned char);
int func_001FF290(unsigned short *, unsigned char);
#endif
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* 0x0020C7E0, 0x240 bytes, matching. Tests `param_1` against the parts shown of the map object
 * record `param_3` (+0x54 the object, +0x5B its direction, +0x5C the parts shown); `param_2`: the
 * parts' boxes, 8 floats each. Parts of kind 1 or 2 test two opposite faces per box (the direction
 * from the part's list, or 4: the whole box), except the class 2 ones, passed over. */
void func_0020C7E0(int param_1, int param_2, int param_3)
{
    u8 *out = (u8 *)PS2_PTR(param_1);
    float *pos = (float *)PS2_PTR(param_2);
    u8 *rec = (u8 *)PS2_PTR(param_3);
    u16 id = *(u16 *)(rec + 0x54);
    u8 *set = func_001FF140(id);
    u32 seen = *(u32 *)(rec + 0x5C);
    u8 a = func_001FF100(id, 1);
    u8 b;
    u8 kind;
    u8 *part;
    u8 *dirs;
    u32 k;
    u32 n;
    u32 i;
    int dir;

    if (a == 0)
        return;
    b = func_001FF100(id, 0);
    part = set + 0x30;
    for (k = 0; k < *(u16 *)(set + 4); k++, part = func_001FF230(part)) {
        if ((seen & 1 << k) == 0)
            continue;
        kind = func_001FF260((u16 *)part, a);
        n = func_00207D80(*(u16 *)part);
        if (kind == 1 || kind == 2) {
            if ((u8)func_001FF290((u16 *)part, b) == 2) {
                pos += n * 8;
            } else {
                dirs = func_00207DA0(*(u16 *)part);
                for (i = 0; i < n; i++, pos += 8) {
                    int d = dirs[i];

                    if (d < 4) {
                        dir = (d + rec[0x5B] + part[8] + 1) % 4;
                        func_002E18C0(out, pos, dir);
                        func_002E18C0(out, pos, dir + 2 & 3);
                    } else {
                        func_0020B410(out, (u8 *)pos);
                    }
                }
            }
        } else if (kind == 4 || kind == 6) {
            pos = (float *)func_0020B530(out, (u8 *)pos, rec, (u16 *)part);
        } else {
            pos += n * 8;
        }
    }
}

/* 0x0020CA20, 0x238 bytes, matching. The same, for the parts of kind 2, and of kind 1 when their class
 * is 0. */
void func_0020CA20(int param_1, int param_2, int param_3)
{
    u8 *out = (u8 *)PS2_PTR(param_1);
    float *pos = (float *)PS2_PTR(param_2);
    u8 *rec = (u8 *)PS2_PTR(param_3);
    u16 id = *(u16 *)(rec + 0x54);
    u8 *set = func_001FF140(id);
    u32 seen = *(u32 *)(rec + 0x5C);
    u8 b;
    u8 a = func_001FF100(id, 1);
    u8 kind;
    u8 *part;
    u8 *dirs;
    u32 k;
    u32 n;
    u32 i;
    int dir;

    if (a == 0)
        return;
    b = func_001FF100(id, 0);
    part = set + 0x30;
    for (k = 0; k < *(u16 *)(set + 4); k++, part = func_001FF230(part)) {
        if ((seen & 1 << k) == 0)
            continue;
        kind = func_001FF260((u16 *)part, a);
        n = func_00207D80(*(u16 *)part);
        if (kind == 2 || (kind == 1 && func_001FF290((u16 *)part, b) == 0)) {
            dirs = func_00207DA0(*(u16 *)part);
            for (i = 0; i < n; i++, pos += 8) {
                int d = dirs[i];

                if (d < 4) {
                    dir = (d + rec[0x5B] + part[8] + 1) % 4;
                    func_002E18C0(out, pos, dir);
                    func_002E18C0(out, pos, dir + 2 & 3);
                } else {
                    func_0020B410(out, (u8 *)pos);
                }
            }
        } else if (kind == 4 || kind == 6) {
            pos = (float *)func_0020B530(out, (u8 *)pos, rec, (u16 *)part);
        } else {
            pos += n * 8;
        }
    }
}
