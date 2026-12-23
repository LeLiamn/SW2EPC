/*
 * gen15_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

extern u8 g_0076F3E4[0x18];
extern u8 g_0076F420[0x18];
extern u8 g_0076F434[0x18];
extern u8 g_0076F498[0x18];
extern u8 g_0076F59C[0x18];
extern u8 g_0076F5B0[0x18];
extern u8 g_0076F5C4[0x18];
#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a3 then f12). */
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *s, int x, int y, int a, int b, int c, float size);
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(s, x, y, a, b, c, f)
#else
#define TEXT_AT(f, s, x, y, a, b, c) func_002C4F40(f, s, x, y, a, b, c)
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
/* The original callers here see it this way (float last). */
#define SW2E_OWN_PROTO_func_002C5020
void func_002C5020(char *, int, int, int, int, int, float);
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(s, x, y, a, b, c, f)
#else
#define CALL_002C5020(f, s, x, y, a, b, c) func_002C5020(f, s, x, y, a, b, c)
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00279140   /* the original caller here passes the box as ints (lh) */
void func_00279140(int, int, int, int, int, int);
#endif
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_00400001[0x4];
extern u8 g_00411470[0x40];
extern u8 g_00411E70[];
extern u8 g_0041C410[0x40];
extern u8 g_0043FAB8[0x8];
extern u8 g_0056CCA4[0x24];
extern u8 g_00669F60[0x4];
extern u8 g_0068F0F8[0x8];
extern u8 g_0074A140[];
extern char g_00459568[];                 /* "%d/%d"-like format (soldiers / maximum) */
extern char g_00459570[];                 /* "%d"-like format used by func_003819E0 */
extern u8 g_0074A144[0x4];
extern u8 g_0074A150[0x4];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F3D4[0x1];
extern u8 g_0076F634[0x4];
extern u8 g_0077BEF4[];
extern u8 g_007732B0[];   /* the object holding 0x0077BEF4 (+0x8C44) */
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern u8 g_0045CEBB;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */
#define g_70000154 (*(int *)PS2_PTR(0x70000154))   /* (scratchpad) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */

int func_001204B0();

/* 0x002287F0, 0x204 bytes, matching. Steps swirl `a` (PS2 address): its two corner speeds (+0x28, +0x2C)
 * grow by its definition's (+0x30: +0x20, +0x24), its corners (+0x18..+0x24) move apart, the
 * current half (scratchpad 0x70000150) of its two packets gets the new GS coordinates; its time
 * +8 runs by +0xC: past 1 it ends (0x002284E0), past +0x10 both alphas fade by +0x14 from the
 * other half. */
void func_002287F0(int a)
{
    u8 *p = (u8 *)PS2_PTR(a);
    float t;
    u32 k;
    int off;
    int v;

    if (a != 0) {
        u8 *d = PS2_LOADP(u8 *, p + 0x30);

        *(int *)(p + 0x28) += *(int *)(d + 0x20);
        *(int *)(p + 0x2C) += *(int *)(d + 0x24);
        *(int *)(p + 0x18) -= *(int *)(p + 0x28) / 2;
        *(int *)(p + 0x1C) -= *(int *)(p + 0x2C) / 4;
        *(int *)(p + 0x20) += *(int *)(p + 0x28) / 2;
        *(int *)(p + 0x24) += *(int *)(p + 0x2C) / 4;
        ((int *)(p + 0x90))[g_70000150 * 0x24] = *(int *)(p + 0x18) * 0x10 + 0x7000;
        ((int *)(p + 0x94))[g_70000150 * 0x24] = *(int *)(p + 0x1C) * 8 + 0x7900;
        ((int *)(p + 0xC0))[g_70000150 * 0x24] = *(int *)(p + 0x20) * 0x10 + 0x7000;
        ((int *)(p + 0xC4))[g_70000150 * 0x24] = *(int *)(p + 0x24) * 8 + 0x7900;
        t = (*(float *)(p + 8) += *(float *)(p + 0xC));
        if (t > 1.0f) {
            func_002284E0(p);
        } else if (t > *(float *)(p + 0x10)) {
            for (k = 0, off = 0; k < 2; k++, off += 0x30) {
                v = *(int *)(p + (g_70000150 ^ 1) * 0x90 + off + 0x8C) - (int)*(float *)(p + 0x14);
                *(int *)(p + g_70000150 * 0x90 + off + 0x8C) = v < 0 ? 0 : v;
            }
        }
    }
}

/* 0x0022D7C0, 0x14C bytes, matching. */
int func_0022D7C0(u8 *param_1, int param_2)
{
    u32 *r = (u32 *)(g_0074A140 + *(int *)(param_1 + 8) * 0x14);

    if (param_2 == 0) {
        r[0] |= 2;
    } else {
        func_0022D590(*(int *)(param_1 + 8));
        r[0] = 0;
        r[4] = 0;
        if (r[1] == 1) {
            r[0] = 0x400001;
            return 0;
        }
        if (r[1] == 3) {
            r[0] = 0x800001;
            return 0;
        }
        if (param_2 != -1) {
            if (param_2 == -2)
                r[0] = 0x401;
            else if ((param_2 < -0x13 || param_2 > -0xB) && (param_2 < -0x31 || param_2 > -0x28) &&
                     (param_2 < -0x3B || param_2 > -0x32) && (param_2 < -0x4F || param_2 > -0x46))
                r[0] = 0x40000001;
            return 0;
        }
        r[0] = 1;
    }
    return 1;
}

/* 0x002696B0, 0x88 bytes. */
void func_002696B0(int param_1)
{
    int iVar1;

    iVar1 = param_1 * 0x2C + 0x7325E8;
    if ((*(u32 *)g_00669F60 & 8) == 0) {
        func_00263AD0(param_1);
        *(u8 *)((u8 *)PS2_PTR(iVar1) + 0x26) = 0;
        *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x1C) = 0;
        *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x20) = *(u32 *)PS2_PTR((param_1 * 0x48 + 0x669DEC));
        *(u32 *)((u8 *)PS2_PTR(iVar1) + 0x14) = 0;
        *(u8 *)((u8 *)PS2_PTR(iVar1) + 0x25) = 0x10;
    }
}

/* 0x00273D00, 0x4C bytes, matching. */
void func_00273D00(void)
{
    u8 auStack_10[15];
    u8 uStack_1;

    func_001AE550(1.0f, g_0076F498, (short int *)(auStack_10), (u8 *)(&uStack_1), 0);
    func_00278FC0(0x29, (short unsigned int *)(auStack_10), uStack_1, 0, 1);
}

/* 0x00273D50, 0xF0 bytes, matching. Draws three menu windows (records at 0x0076F3D0 + 0x64, + 0x14,
 * + 0x50) and the box at 0x0043FAB8 while the byte at 0x0076F3D4 is clear. */
#ifndef SW2E_PC
extern u8 g_0076F3D0_w[];            /* the menu window records (0x14 bytes each) */
typedef struct { short x, y, w, h; } Box273;
extern Box273 g_0043FAB8_b[];        /* a box */
extern u8 g_0076F3D4_v[];            /* (= window records + 4) */
#endif
void func_00273D50(void)
{
#ifdef SW2E_PC
    u8 auStack_10[15];
    u8 auStack_18[8];
    u8 auStack_20[8];
    u8 uStack_1;                       /* (sp+0x3F) count byte written by func_001AE550 */

    if (*(char *)g_0076F3D4 == 0) {
        func_001AE550(1.0f, g_0076F434, (short int *)(auStack_10), (u8 *)(&uStack_1), 1);
        func_00278FC0(4, (short unsigned int *)(auStack_10), uStack_1, 0, 1);
        func_001AE550(1.0f, g_0076F3E4, (short int *)(auStack_18), (u8 *)(&uStack_1), 1);
        func_00278FC0(0, (short unsigned int *)(auStack_18), uStack_1, 0, 1);
        func_00279140(*(u16 *)g_0043FAB8, *(u16 *)(g_0043FAB8 + 0x2), 0, *(u16 *)(g_0043FAB8 + 0x4), *(u16 *)(g_0043FAB8 + 0x6), 1);
        func_001AE550(1.0f, g_0076F420, (short int *)(auStack_20), (u8 *)(&uStack_1), 0);
        func_00278FC0(3, (short unsigned int *)(auStack_20), uStack_1, 0, 1);
    }
#else
    u8 a[15];
    u8 b[8];
    u8 c[8];
    u8 alpha;                          /* (sp+0x3F) count byte written by func_001AE550 */
    u8 *w = g_0076F3D0_w;

    if (g_0076F3D4_v[0] == 0) {
        func_001AE550(1.0f, w + 0x64, (short *)a, &alpha, 1);
        func_00278FC0(4, (unsigned short *)a, alpha, 0, 1);
        func_001AE550(1.0f, w + 0x14, (short *)b, &alpha, 1);
        func_00278FC0(0, (unsigned short *)b, alpha, 0, 1);
        {
            short *bx = (short *)g_0043FAB8_b;

            func_00279140(bx[0], bx[1], 0, bx[2], bx[3], 1);
        }
        func_001AE550(1.0f, w + 0x50, (short *)c, &alpha, 0);
        func_00278FC0(3, (unsigned short *)c, alpha, 0, 1);
    }
#endif
}

/* 0x00274400, 0xBC bytes, matching. */
void func_00274400(void)
{
    u8 uStack_1;
    u8 auStack_10[15];

    func_001AE550(1.0f, g_0076F5C4, (short int *)(auStack_10), (u8 *)(&uStack_1), 0);
    func_00278FC0(0x27, (short unsigned int *)(auStack_10), uStack_1, 0, 1);
    func_001AE550(1.0f, g_0076F59C, (short int *)(auStack_10), (u8 *)(&uStack_1), 0);
    func_00278FC0(0x28, (short unsigned int *)(auStack_10), uStack_1, 0, 1);
    func_001AE550(1.0f, g_0076F5B0, (short int *)(auStack_10), (u8 *)(&uStack_1), 0);
    func_00278FC0(0x28, (short unsigned int *)(auStack_10), uStack_1, 0, 1);
}

/* 0x0028FE20, 0x568 bytes. */
void func_0028FE20(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int aiStack_50[16];
    u8 auStack_10[16];
    int iVar10;
    int iVar11;
    int iVar5;
    u8 * iVar6;
    long long lVar1;
    int * piVar12;
    int * piVar13;
    int * piVar7;
    int * piVar8;
    unsigned long long uVar2;
    unsigned long long uVar3;
    unsigned long long uVar4;
    u32 uVar9;

    aiStack_50[0xC] = *(u32 *)g_00411470;
    aiStack_50[0xD] = *(u32 *)(g_00411470 + 0x4);
    aiStack_50[0xE] = *(u32 *)(g_00411470 + 0x8);
    aiStack_50[0xF] = *(u32 *)(g_00411470 + 0xC);
    aiStack_50[8] = *(u32 *)(g_00411470 + 0x10);
    aiStack_50[9] = *(u32 *)(g_00411470 + 0x14);
    aiStack_50[10] = *(u32 *)(g_00411470 + 0x18);
    aiStack_50[0xB] = *(u32 *)(g_00411470 + 0x1C);
    aiStack_50[4] = *(u32 *)(g_00411470 + 0x20);
    aiStack_50[5] = *(u32 *)(g_00411470 + 0x24);
    aiStack_50[6] = *(u32 *)(g_00411470 + 0x28);
    aiStack_50[7] = *(u32 *)(g_00411470 + 0x2C);
    aiStack_50[0] = *(u32 *)(g_00411470 + 0x30);
    aiStack_50[1] = *(u32 *)(g_00411470 + 0x34);
    aiStack_50[2] = *(u32 *)(g_00411470 + 0x38);
    aiStack_50[3] = *(u32 *)(g_00411470 + 0x3C);
    lVar1 = func_0036D310();
    if (lVar1 == 0) {
        func_002C7310(param_1, param_2, param_3, 0x108, 0x38, 0x80, param_4);
        uVar2 = PS2_ADDR(func_00105860(4, 0));
        uVar3 = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F57);
        iVar6 = (u8 *)PS2_PTR((int)uVar2);
        *(unsigned long long *)(iVar6 + 0x18) = uVar3;
        *(unsigned long long *)(iVar6 + 0x20) = (long long)(int)(param_5 & 0xFF) << 0x18 | 0x3F80000000808080;
        *(unsigned long long *)(iVar6 + 0x28) = 0x7880908;
        iVar10 = (int)param_2;
        *(unsigned long long *)(iVar6 + 0x38) = 0x8F80A78;
        uVar4 = (long long)(0xFFFE - (int)param_3) << 0x20;
        iVar5 = (((iVar10 + 8) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar5 < 0) {
            iVar5 = iVar5 + 0x1FF;
        }
        iVar11 = (int)param_1;
        *(unsigned long long *)(iVar6 + 0x30) =
                  uVar4 | (long long)((iVar11 + 0x7A) * 0x10 + 0x7000) |
                                  (long long)(((iVar5 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10;
        iVar5 = (((iVar10 + 0x20) * 0x280) / 0x1E0) * 0x1C0;
        if (iVar5 < 0) {
            iVar5 = iVar5 + 0x1FF;
        }
        *(unsigned long long *)(iVar6 + 0x40) =
                  uVar4 | (long long)((iVar11 + 0x92) * 0x10 + 0x7000) |
                                  (long long)(((iVar5 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10;
        func_00105900((u8 *)PS2_PTR(uVar2), param_4);
        uVar9 = 0;
        piVar8 = aiStack_50 + 0xC;
        piVar7 = aiStack_50 + 8;
        piVar12 = aiStack_50 + 4;
        piVar13 = aiStack_50;
        do {
            iVar5 = *piVar8;
            if (uVar9 == 0) {
                uVar2 = PS2_ADDR(func_00362A20(0));
                func_002C4E40(16.0f, (char *)PS2_PTR(uVar2), iVar11 + iVar5, iVar10 + piVar8[1], 0x68, param_4, 0, 3);
            }
            else {
                if (uVar9 == 0) {
                    *(u32 *)(g_0056CCA4) = 3;
                    *(u32 *)(g_0056CCA4 + 0x4) = 3;
                    *(u32 *)(g_0056CCA4 + 0x8) = 3;
                    *(u32 *)(g_0056CCA4 + 0xC) = 3;
                }
                else {
                    *(u32 *)(g_0056CCA4) = 1;
                    *(u32 *)(g_0056CCA4 + 0x4) = 1;
                    *(u32 *)(g_0056CCA4 + 0x8) = 1;
                    *(u32 *)(g_0056CCA4 + 0xC) = 1;
                }
                *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
                uVar2 = PS2_ADDR(func_00362A20(uVar9));
                func_00146B40((u8 *)PS2_PTR(uVar2), iVar11 + iVar5, iVar10 + piVar8[1], 0x68, 0x10, param_4, 0);
                *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
                *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
                *(u32 *)(g_0056CCA4) = 5;
                *(u32 *)(g_0056CCA4 + 0x4) = 5;
                *(u32 *)(g_0056CCA4 + 0x8) = 5;
                *(u32 *)(g_0056CCA4 + 0xC) = 5;
            }
            uVar2 = func_0035F2D0(uVar9);
            func_001204B0(auStack_10, PS2_PTR(0x440948), uVar2);
            if (uVar9 == 0) {
                CALL_002C5020(16.0f, (char *)(auStack_10), iVar11 + *piVar7, iVar10 + piVar7[1], param_4, 0, 6);
            }
            else {
                TEXT_AT(16.0f, (char *)(auStack_10), iVar11 + *piVar7, iVar10 + piVar7[1], param_4, 0, 6);
            }
            func_003E3520(iVar11 + *piVar12, iVar10 + piVar12[1], 0, 0x3C, 4, param_4, uVar9, uVar2);
            uVar2 = func_0035F340(uVar9);
            func_003B4F50(uVar9, uVar2, iVar11 + *piVar13, iVar10 + piVar13[1], 0, param_4);
            uVar9 = uVar9 + 1;
            piVar8 = piVar8 + 2;
            piVar7 = piVar7 + 2;
            piVar12 = piVar12 + 2;
            piVar13 = piVar13 + 2;
        } while (uVar9 < 2);
    }
}
/* MISSING ['0x411470', '0x411474', '0x411478', '0x41147c', '0x411480', '0x411484', '0x411488', '0x41148c', '0x411490', '0x411494', '0x411498', '0x41149c', '0x4114a0', '0x4114a4', '0x4114a8', '0x4114ac'] */

/* 0x0029B4D0, 0xC8 bytes, matching. */
void func_0029B4D0(int param_1, int param_2, int param_3, int param_4)
{
    int uVar1;

    func_003E3770(param_1, param_2, param_3, 0x98, 0xD8, param_4, 0x13, 0x80);
    func_003E3ED0(param_1 + 0xC, param_2 + 0xC, param_3, 0x80, 0x40, param_4, 0, 0x80);
    func_003B58A0(param_1 + 0x10, param_2 + 0x55, 0, 0x80, param_4);
    uVar1 = PS2_ADDR(func_00372D70(0));
    func_002C4C50(16.0f, (char *)PS2_PTR(uVar1), param_1 + 0xB, param_2 + 0x54, 0x54, param_4, 0, 6);
}

/* 0x0029CA20, 0x90 bytes, matching. */
void func_0029CA20(int param_1, int param_2_addr, u8 *param_3)
{
    int bVar1;
    u8 *param_2 = (u8 *)PS2_PTR(param_2_addr);   /* the table 0x411B40 passes a PS2 address */

    func_0029C800(param_1, param_2, param_3);
    bVar1 = *param_3;
    if ((int)(u32)param_3[1] < *(int *)(param_2 + (u32)bVar1 * 4)) {
        func_0029C9E0(param_1, ((u32 (*)[30])(param_2 + 0x180))[bVar1][param_3[1]], param_3[4] == 1, param_3[0x59]);
    }
}

/* 0x002A5080, 0xB0 bytes, matching. */
void func_002A5080(u8 *param_1, u8 *param_2, int param_3)
{
    if (*(int *)(param_2 + 0x30) == *(int *)(param_1 + 100)) {
        *(u32 *)(param_1 + 100) = 0xFF;
    }
    func_0023ACC0(*(u32 *)(param_2 + 0x30), param_3);
    if (*(u32 *)(param_2 + 0x2C) >= 0xF3) {
        func_002A5B10(*(u32 *)(param_2 + 0x2C));
    }
    *(u32 *)(param_2 + 0x2C) = 0x107;
    if (0 < *(int *)(param_1 + 0x54)) {
        *(int *)(param_1 + 0x54) = *(int *)(param_1 + 0x54) + -1;
    }
    {
        u8 *b = (void *)g_007732B0;

        if (*(int *)g_0077BEF4 > 0)
            (*(int *)(b + 0x8C44))--;
    }
}

/* 0x002AA0C0, 0x88 bytes, matching. */
void func_002AA0C0(int param_1, int param_2, int param_3)
{
    int iVar2;
    u8 * puVar1;

    func_002CB550(param_1, 0, 0, 0, 0, 0x200, 0x180, 0, 0, -1, -1, 0x80, 0);
    iVar2 = 0;
    puVar1 = g_00411E70;
    do {
        func_002CB500(PS2_ADDR(puVar1));
        iVar2 = iVar2 + 1;
        puVar1 = puVar1 + 0x1C;
    } while (iVar2 < 2);
}

/* Clears `n` bytes at `d` (when given). */
static inline void zero_bytes(void *d, u32 n)
{
    u8 *p = d;

    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

extern char g_00441230[];         /* "%d"? (the digits format) */

/* 0x002AAE10, 0x2C8 bytes. */
void func_002AAE10(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
    u8 text[44];
    float pos[4];                      /* (sp+0xB0..0xBC, zeroed) */
    u8 col[4];                         /* (sp+0xEC..0xEF) the colour */
    int n;
    int name;
    int v;
    u8 *zp;
    u32 zn;

    name = param_6 + 0x10;
    v = func_0029FC40(param_6);
    for (n = v / 10; n > 0; n = n / 10)
        ;
    if (param_7 != 0)
        func_002C8500(param_2, param_3, 0, param_4, param_5, 0x80, param_8);
    else
        func_002C80A0(param_2, param_3, 0, param_4, param_5, 0x80, param_8);
    zp = (u8 *)pos;
    col[0] = 0x80;
    col[1] = 0x80;
    col[3] = g_0045CEBB;
    col[2] = 0x80;
    if (zp != 0) {
        zn = 0x10;
        do {
            *zp = 0;
            zn--;
            zp++;
        } while (zn != 0);
    }
    pos[0] = (float)(param_2 + 0x10);
    pos[1] = (float)param_3;
    DRAW_IMAGE_RGBA(0.3076923191547394f, 0.2750000059604645f, (u8 *)PS2_PTR(param_1),
                    func_002D07A0(func_0019FBC0(param_6)[5]), pos, (u32 *)col, param_8, 0);
    *(u32 *)(g_0056CCA4) = 6;
    *(u32 *)(g_0056CCA4 + 0x4) = 6;
    *(u32 *)(g_0056CCA4 + 0x8) = 6;
    *(u32 *)(g_0056CCA4 + 0xC) = 6;
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    func_00146B40(func_003DD440(name), param_2 + 0x34, param_3 + 3, 0x70, 0x10, param_8, 0);
    *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
    *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
    *(u32 *)(g_0056CCA4) = 5;
    *(u32 *)(g_0056CCA4 + 0x4) = 5;
    *(u32 *)(g_0056CCA4 + 0x8) = 5;
    *(u32 *)(g_0056CCA4 + 0xC) = 5;
    func_001204B0(text, g_00441230, v);
    CALL_002C5020(16.0f, (char *)text, param_2 + 0xD8, param_3 + 3, param_8, 0, 6);
    func_002A85F0(0x18, param_2 + 0xD8, param_3 + 3, 0, param_8, 0x80);
    *(u32 *)(g_0056CCA4 + 0x14) = 1;
}

/* 0x00380EB0, 0x4E0 bytes, matching. Draws officer `o`'s card (0x00380A40) while a command changes its
 * soldiers, at step `t` (0-1): the soldiers 0x002F3770 + delta x t (from the old count up to the
 * maximum 0x002F38F0) as text and gauge, its four values, the special mark (officers 400-0x19E
 * or 0x003A0040), then the four marks of the player's officer or the officer's own one. */
static inline int special_officer15(int o)
{
    return o >= 400 && o < 0x19F;
}

#define MAX_OF(o) func_002F38F0(o)

void func_00380EB0(float t, int c, int o, int x, int y, int delta)
{
    char buf[16];
    int old;
    int v;
    int sp;
    int i;

    func_00380A40(c, o, x, y, 1, 0, 1);
    old = func_002F3770(o);
    v = old + (int)((float)delta * t);
    if (v < old)
        v = old;
    if (v < 0)
        v = 0;
    v = v < MAX_OF(o) ? v : MAX_OF(o);
    sp = old + delta;                  /* (a clamp of old + delta whose result is not used) */
    if (MAX_OF(o) <= sp)
        MAX_OF(o);
    func_001204B0(buf, g_00459568, v, MAX_OF(o));
    TEXT_AT(14.0f, buf, x + 0x54, y + 0x61, 1, 0, 6);
    func_001A85D0((float)old / (float)MAX_OF(o), (float)v / (float)MAX_OF(o), 1.0f, x + 0x54,
                  y + 0x70, 0, 4, 0xB, 0x5C, 1);
    func_001A85D0((float)func_002F39F0(o) / 350.0f, 0.0f, 1.0f, x + 0x54, y + 0x84, 0, 6, 0, 0x5C, 1);
    func_001204B0(buf, g_00459570, func_002F39F0(o));
    TEXT_AT(14.0f, buf, x + 0xB8, y + 0x81, 1, 0, 6);
    func_001A85D0((float)func_002F4C40(o) / 350.0f, 0.0f, 1.0f, x + 0x54, y + 0x96, 0, 7, 0, 0x5C, 1);
    func_001204B0(buf, g_00459570, func_002F4C40(o));
    TEXT_AT(14.0f, buf, x + 0xB8, y + 0x93, 1, 0, 6);
    func_001A85D0((float)func_002F4DD0(o) / 250.0f, 0.0f, 1.0f, x + 0x54, y + 0xA8, 0, 8, 0, 0x5C, 1);
    func_001204B0(buf, g_00459570, func_002F4DD0(o));
    TEXT_AT(14.0f, buf, x + 0xB8, y + 0xA5, 1, 0, 6);
    func_001A85D0((float)func_002F4F60(o) / 250.0f, 0.0f, 1.0f, x + 0x54, y + 0xBA, 0, 9, 0, 0x5C, 1);
    func_001204B0(buf, g_00459570, func_002F4F60(o));
    TEXT_AT(14.0f, buf, x + 0xB8, y + 0xB7, 1, 0, 6);
    sp = 0;
    if (!(o < 400) && o < 0x19F)
        sp = 1;
    if (sp || (!special_officer15(o) && func_003A0040(o) != 0))
        func_003B5930(x + 0x3C, y + 0x3C, 0, 1);
    if (o == func_00327870()) {
        for (i = 0; i < 4; i++)
            func_003B5300(i, x + 0x54 + i * 0x16, y + 200, 0, 1);
    } else {
        func_003B5300(func_002F5AA0(o), x + 0x54, y + 200, 0, 1);
    }
}

/* 0x003819E0, 0x2B8 bytes, matching. */
void func_003819E0(int param_1, int param_2, int param_3, int param_4)
{
    u8 auStack_20[32];
    int iVar1;
    int uVar2;

    func_00380A40(param_1, param_2, param_3, param_4, 1, 0, 0);
    uVar2 = func_002F39F0(param_2);
    func_001204B0(auStack_20, g_00459570, uVar2);
    TEXT_AT(14.0f, (char *)(auStack_20), param_3 + 0xB8, param_4 + 0x81, 1, 0, 6);
    iVar1 = func_002F39F0(param_2);
    func_001A85D0((float)iVar1 / 350.0f, 0, 1.0f, param_3 + 0x54, param_4 + 0x84, 0, 6, 0, 0x5C, 1);
    uVar2 = func_002F4C40(param_2);
    func_001204B0(auStack_20, g_00459570, uVar2);
    TEXT_AT(14.0f, (char *)(auStack_20), param_3 + 0xB8, param_4 + 0x93, 1, 0, 6);
    iVar1 = func_002F4C40(param_2);
    func_001A85D0((float)iVar1 / 350.0f, 0, 1.0f, param_3 + 0x54, param_4 + 0x96, 0, 7, 0, 0x5C, 1);
    uVar2 = func_002F4DD0(param_2);
    func_001204B0(auStack_20, g_00459570, uVar2);
    TEXT_AT(14.0f, (char *)(auStack_20), param_3 + 0xB8, param_4 + 0xA5, 1, 0, 6);
    iVar1 = func_002F4DD0(param_2);
    func_001A85D0((float)iVar1 / 250.0f, 0, 1.0f, param_3 + 0x54, param_4 + 0xA8, 0, 8, 0, 0x5C, 1);
    uVar2 = func_002F4F60(param_2);
    func_001204B0(auStack_20, g_00459570, uVar2);
    TEXT_AT(14.0f, (char *)(auStack_20), param_3 + 0xB8, param_4 + 0xB7, 1, 0, 6);
    iVar1 = func_002F4F60(param_2);
    func_001A85D0((float)iVar1 / 250.0f, 0, 1.0f, param_3 + 0x54, param_4 + 0xBA, 0, 9, 0, 0x5C, 1);
    uVar2 = func_002F5AA0(param_2);
    func_003B5300(uVar2, param_3 + 0x54, param_4 + 200, 0, 1);
}

/* 0x003BD940, 0x550 bytes. */
void func_003BD940(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int aiStack_50[16];
    u8 auStack_10[16];
    int iVar4;
    u8 * iVar5;
    int * piVar10;
    int * piVar6;
    int * piVar7;
    int * piVar9;
    unsigned long long uVar1;
    unsigned long long uVar2;
    unsigned long long uVar3;
    u32 uVar8;

    aiStack_50[0xC] = *(u32 *)g_0041C410;
    aiStack_50[0xD] = *(u32 *)(g_0041C410 + 0x4);
    aiStack_50[0xE] = *(u32 *)(g_0041C410 + 0x8);
    aiStack_50[0xF] = *(u32 *)(g_0041C410 + 0xC);
    aiStack_50[8] = *(u32 *)(g_0041C410 + 0x10);
    aiStack_50[9] = *(u32 *)(g_0041C410 + 0x14);
    aiStack_50[10] = *(u32 *)(g_0041C410 + 0x18);
    aiStack_50[0xB] = *(u32 *)(g_0041C410 + 0x1C);
    aiStack_50[4] = *(u32 *)(g_0041C410 + 0x20);
    aiStack_50[5] = *(u32 *)(g_0041C410 + 0x24);
    aiStack_50[6] = *(u32 *)(g_0041C410 + 0x28);
    aiStack_50[7] = *(u32 *)(g_0041C410 + 0x2C);
    aiStack_50[0] = *(u32 *)(g_0041C410 + 0x30);
    aiStack_50[1] = *(u32 *)(g_0041C410 + 0x34);
    aiStack_50[2] = *(u32 *)(g_0041C410 + 0x38);
    aiStack_50[3] = *(u32 *)(g_0041C410 + 0x3C);
    func_002C7310(param_1, param_2, param_3, 0x108, 0x38, 0x80, param_4);
    uVar1 = PS2_ADDR(func_00105860(4, 0));
    uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F57);
    iVar5 = (u8 *)PS2_PTR((int)uVar1);
    *(unsigned long long *)(iVar5 + 0x18) = uVar2;
    *(unsigned long long *)(iVar5 + 0x20) = (long long)(int)(param_5 & 0xFF) << 0x18 | 0x3F80000000808080;
    *(unsigned long long *)(iVar5 + 0x28) = 0x7880908;
    *(unsigned long long *)(iVar5 + 0x38) = 0x8F80A78;
    uVar3 = (long long)(0xFFFE - param_3) << 0x20;
    iVar4 = (((param_2 + 8) * 0x280) / 0x1E0) * 0x1C0;
    if (iVar4 < 0) {
        iVar4 = iVar4 + 0x1FF;
    }
    *(unsigned long long *)(iVar5 + 0x30) =
              uVar3 | (long long)((param_1 + 0x7A) * 0x10 + 0x7000) |
                              (long long)(((iVar4 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10;
    iVar4 = (((param_2 + 0x20) * 0x280) / 0x1E0) * 0x1C0;
    if (iVar4 < 0) {
        iVar4 = iVar4 + 0x1FF;
    }
    *(unsigned long long *)(iVar5 + 0x40) =
              uVar3 | (long long)((param_1 + 0x92) * 0x10 + 0x7000) |
                              (long long)(((iVar4 >> 9) * 0x10 + -0xE00) / g_70000154 + 0x8000) << 0x10;
    func_00105900((u8 *)PS2_PTR(uVar1), param_4);
    uVar8 = 0;
    piVar7 = aiStack_50 + 0xC;
    piVar6 = aiStack_50 + 8;
    piVar9 = aiStack_50 + 4;
    piVar10 = aiStack_50;
    do {
        iVar4 = *piVar7;
        if (uVar8 == 0) {
            uVar1 = PS2_ADDR(func_00362A20(0));
            func_002C4E40(16.0f, (char *)PS2_PTR(uVar1), param_1 + iVar4, param_2 + piVar7[1], 0x68, param_4, 0, 3);
        }
        else {
            if (uVar8 == 0) {
                *(u32 *)(g_0056CCA4) = 3;
                *(u32 *)(g_0056CCA4 + 0x4) = 3;
                *(u32 *)(g_0056CCA4 + 0x8) = 3;
                *(u32 *)(g_0056CCA4 + 0xC) = 3;
            }
            else {
                *(u32 *)(g_0056CCA4) = 1;
                *(u32 *)(g_0056CCA4 + 0x4) = 1;
                *(u32 *)(g_0056CCA4 + 0x8) = 1;
                *(u32 *)(g_0056CCA4 + 0xC) = 1;
            }
            *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
            uVar1 = PS2_ADDR(func_00362A20(uVar8));
            func_00146B40((u8 *)PS2_PTR(uVar1), param_1 + iVar4, param_2 + piVar7[1], 0x68, 0x10, param_4, 0);
            *(u32 *)(g_0056CCA4 + 0x1C) = 0x41800000;
            *(u32 *)(g_0056CCA4 + 0x20) = 0x41800000;
            *(u32 *)(g_0056CCA4) = 5;
            *(u32 *)(g_0056CCA4 + 0x4) = 5;
            *(u32 *)(g_0056CCA4 + 0x8) = 5;
            *(u32 *)(g_0056CCA4 + 0xC) = 5;
        }
        uVar1 = func_00362290(uVar8);
        func_001204B0(auStack_10, PS2_PTR(0x45BC40), uVar1);
        if (uVar8 == 0) {
            CALL_002C5020(16.0f, (char *)(auStack_10), param_1 + *piVar6, param_2 + piVar6[1], param_4, 0, 6);
        }
        else {
            TEXT_AT(16.0f, (char *)(auStack_10), param_1 + *piVar6, param_2 + piVar6[1], param_4, 0, 6);
        }
        func_003E3520(param_1 + *piVar9, param_2 + piVar9[1], 0, 0x3C, 4, param_4, uVar8, uVar1);
        uVar1 = func_00362660(uVar8);
        func_003B4F50(uVar8, uVar1, param_1 + *piVar10, param_2 + piVar10[1], 0, param_4);
        uVar8 = uVar8 + 1;
        piVar7 = piVar7 + 2;
        piVar6 = piVar6 + 2;
        piVar9 = piVar9 + 2;
        piVar10 = piVar10 + 2;
    } while (uVar8 < 2);
}
/* MISSING ['0x41c410', '0x41c414', '0x41c418', '0x41c41c', '0x41c420', '0x41c424', '0x41c428', '0x41c42c', '0x41c430', '0x41c434', '0x41c438', '0x41c43c', '0x41c440', '0x41c444', '0x41c448', '0x41c44c'] */

/* 0x003EF980, 0x208 bytes. */
void func_003EF980(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int bVar1;
    int iVar3;
    int iVar4;
    int uVar2;

    uVar2 = 10000;
    iVar4 = 0;
    bVar1 = false;
    iVar3 = param_4;
    do {
        if (((int)uVar2 <= param_2) || (bVar1)) {
            func_003EF930(param_1, param_2 / (int)uVar2, iVar3, param_5, param_6, param_7);
            bVar1 = true;
        }
        param_2 = param_2 % (int)uVar2;
        uVar2 = (int)uVar2 / 10 + ((int)uVar2 >> 0x1F);
        if (uVar2 < 2) {
            uVar2 = 1;
        }
        if ((iVar4 == 3) && (param_2 == 0)) {
            bVar1 = true;
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + 8;
    } while (iVar4 < 5);
    func_003EF930(param_1, 10, param_4 + 0x28, param_5, param_6, param_7);
    uVar2 = 10000;
    bVar1 = false;
    iVar3 = 0;
    param_4 = param_4 + 0x30;
    do {
        if (((int)uVar2 <= param_3) || (bVar1)) {
            func_003EF930(param_1, param_3 / (int)uVar2, param_4, param_5, param_6, param_7);
            bVar1 = true;
        }
        param_3 = param_3 % (int)uVar2;
        uVar2 = (int)uVar2 / 10 + ((int)uVar2 >> 0x1F);
        if (uVar2 < 2) {
            uVar2 = 1;
        }
        if ((iVar3 == 3) && (param_2 == 0)) {
            bVar1 = true;
        }
        iVar3 = iVar3 + 1;
        param_4 = param_4 + 8;
    } while (iVar3 < 5);
}

/* 0x003EFB90, 0x11C bytes, matching. */
void func_003EFB90(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int shown;
    int d;
    int k;
    int x;

    x = param_3;
    d = 100;
    shown = 0;
    k = 0;
    do {
        if (d <= param_2 || shown) {
            func_003EF930(param_1, param_2 / d, x, param_4, param_5, param_6);
            shown = 1;
        }
        param_2 = param_2 % d;
        d = d / 10;
        d = 1 < d ? d : 1;
        if (k == 1 && param_2 == 0)
            shown = 1;
        k = k + 1;
        x = x + 8;
    } while (k < 3);
}
