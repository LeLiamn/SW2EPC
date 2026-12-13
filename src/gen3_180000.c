/*
 * gen3_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 10 % of the original. Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00732218[0x18];
extern u8 g_0073221C[0x18];
extern u8 g_00799340[0x18];
extern u8 g_007B9A30[0x18];
extern u8 g_007BBC80[0x18];
extern u8 g_007BBE80[0x18];
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002F8E50   /* the original callers here do not mask the result */
int func_002F8E50(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002F57F0   /* the original callers here do not mask the argument */
int func_002F57F0(int);
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#define true 1
#define false 0

extern u8 g_00412620[0x38];
extern u8 g_00415E30[0x24];
extern u8 g_0041C160[0x20];
extern u8 g_00426620[];
extern u8 g_00428B79[0x4];
extern u8 g_00441F80[0x1C];
extern u8 g_00448410[0x17];
extern u8 g_0050074C[0xA2];
extern u8 g_00574DE0[0x10];
extern u8 g_00669D60[0x10];
extern u8 g_00669DB8[0x20];
extern u8 g_00669F60[0x4];
extern u8 g_00669F98[0x4];
extern u8 g_0068F0F8[];
extern u8 g_00732214[0xC];
extern u8 g_007325A8[0x10];
extern u8 g_00752940[];
extern u8 g_0076E9C0[0x10];
extern u8 g_007991C0[0x10];
extern u8 g_0079934C[];
extern u8 g_00799A68[0x4];
extern u8 g_007B95E0[0x18];
extern u8 g_007B99F0[0x40];
extern u8 g_007BA8B0[0xC];
extern u8 g_007BAA64[];
extern int g_0045D460;   /* (small data) */
extern int g_0045D5BC;   /* (small data) */
extern int g_0045D5D8;   /* (small data) */
extern int g_0045D820;   /* (small data) */

int func_0011B758();
int func_0011ED38();
int func_001204B0();
int func_00120928();
int func_00120A40();

/* 0x001EDAD0, 0x74 bytes, matching. */
int func_001EDAD0(u8 *param_1, u16 *param_2, int param_3)
{
    u8 * lVar1;

    if ((param_3 & 0xFF) < 3) {
        lVar1 = (u8 *)PS2_PTR(func_00215400((short unsigned int *)(param_1), param_3));
    }
    else {
        lVar1 = (u8 *)PS2_PTR(func_002153C0( (u16 *)param_1));
    }
    if (lVar1 != 0) {
        *param_2 = *(u16 *)lVar1;
        return 1;
    }
    *param_2 = *(u16 *)param_1;
    return 0;
}

/* 0x001F49A0, 0x16C bytes. */
void func_001F49A0(unsigned long long *param_1, u8 *param_2, int param_3)
{
    u8 auStack_4[4];
    int lVar3;
    u32 uVar1;
    u32 uVar2;
    unsigned long long uVar4;
    u32 uVar5;

    lVar3 = func_00106E00(param_2);
    uVar2 = *(u32 *)(g_00732214 + 0x8);
    uVar5 = *(u32 *)(g_00732214 + 0x4);
    uVar1 = *(u32 *)g_00732214;
    if (lVar3 != 0) {
        if (*(int *)(param_2 + 0x14) == 0) {
            func_001073E0(param_2, *(u32 *)g_00732214, *(u32 *)(g_00732214 + 0x4), (int *)(g_00732214), (int *)(auStack_4));
        }
        else if (*(char *)(param_2 + 0x23) == 5) {
            func_001073E0(param_2, *(u32 *)g_00732214, *(u32 *)(g_00732214 + 0x8), (int *)(g_00732214), (int *)(g_0073221C));
            uVar5 = uVar2;
        }
        else {
            func_001073E0(param_2, *(u32 *)g_00732214, *(u32 *)(g_00732214 + 0x4), (int *)(g_00732214), (int *)(g_00732218));
            if ((*(u32 *)(g_00732214 + 0x4) & 3) == 0) {
                *(u32 *)(g_00732214 + 0x4) = *(u32 *)(g_00732214 + 0x4) - 8;
            }
        }
        if (param_3 == 0) {
            uVar4 = func_00107480(param_2, uVar1, uVar5);
            *param_1 = uVar4;
            param_1[1] = 0x60;
        }
        else {
            param_1[1] = (param_3 & 0xFFFFFFFF) << 2 | 0x1E8B00080360;
        }
    }
}

/* 0x0020FD50, 0x108 bytes. */
int func_0020FD50(int param_1)
{
    int iVar1;
    int lVar3;
    u32 uVar2;

    lVar3 = PS2_ADDR(func_0034ECA0((u8 *)PS2_PTR(param_1)));
    if (lVar3 == 0) {
        lVar3 = func_00353460((u8 *)PS2_PTR(param_1));
        if (lVar3 < 1) {
            if (lVar3 < 0) {
                iVar1 = (int)((unsigned long long)((int)((int)lVar3 * 0x7F) * -0x51EB851F) >> 0x20);
                uVar2 = ((iVar1 >> 5) - (iVar1 >> 0x1F)) + 0x80U | 0x70808000;
            }
            else {
                uVar2 = 0x70808080;
            }
        }
        else {
            uVar2 = (((int)lVar3 * 0x7F) / 100 + 0x80) * 0x10000 | 0x70008080;
        }
    }
    else {
        lVar3 = func_0034EDB0((u8 *)PS2_PTR(lVar3));
        if (lVar3 == 1) {
            uVar2 = 0x70303080;
        }
        else if (lVar3 == 0) {
            uVar2 = 0x70803030;
        }
        else {
            uVar2 = 0x70404040;
        }
    }
    return uVar2;
}

/* 0x00217BC0, 0x78 bytes, matching. */
void func_00217BC0(void)
{
    int uVar1;

    uVar1 = 2;
    if (*(int *)PS2_PTR((g_0045D460 + 0xA0)) == 2) {
        uVar1 = 0;
    }
    else if (*(int *)PS2_PTR((g_0045D460 + 0xA0)) == 3) {
        uVar1 = 0;
    }
    else if (*(int *)PS2_PTR((g_0045D460 + 0x110)) == 2) {
        uVar1 = 1;
    }
    else if (*(int *)PS2_PTR((g_0045D460 + 0x110)) == 3) {
        uVar1 = 1;
    }
    if (uVar1 < 2) {
        func_00217C40(uVar1);
    }
}

/* 0x00245FC0, 0x5C bytes, matching. */
int func_00245FC0(u8 *param_1, int param_2)
{
    u16 *q;

    if (*(u16 *)(param_1 + 0x58) == 0xFFFF)
        q = (u16 *)0;
    else
        q = (u16 *)PS2_PTR((*(u32 *)g_00752940 + (u32)*(u16 *)(param_1 + 0x58) * 2));
    if ((u32)param_2 < *q) {
        *q = *q - (u16)param_2;
        return 0;
    }
    *q = 0;
    return 1;
}

/* 0x00254210, 0x100 bytes. */
void func_00254210(void)
{
    u8 * iVar4;
    u8 * iVar5;
    u8 * iVar6;
    int iVar7;
    int uVar1;
    int uVar2;
    u32 uVar3;

    uVar2 = PS2_ADDR(func_001026D0(1, 0x51D, 0, 1, 0, 0, (char *)PS2_PTR(0x43F458), 0x206));
    iVar7 = 0;
    iVar6 = g_00669D60;
    iVar5 = g_00574DE0;
    iVar4 = g_0076E9C0;
    do {
        if (*(int *)(iVar6 + 0xA0) != 0) {
            if (*(int *)(iVar5 + 0x110) == 0) {
                uVar1 = 0x6A;
            }
            else {
                uVar1 = *(u8 *)PS2_PTR((*(int *)(iVar5 + 0x110) + 0x1C));
            }
            uVar3 = func_002540D0(*(u32 *)(iVar5 + 0x118), uVar1);
            if (0x139 < uVar3) {
                uVar3 = 0;
            }
            func_00118AC0((u32 *)(iVar4), (u8 *)PS2_PTR((int)uVar2 + (int)uVar3 * 0x140), 0x140);
        }
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + 0x48;
        iVar5 = iVar5 + 0x630;
        iVar4 = iVar4 + 0x140;
    } while (iVar7 < 2);
    func_00102EC0((u8 *)PS2_PTR(uVar2));
}

/* 0x00254310, 0x1C bytes, matching. */
void func_00254310(void)
{
    func_00254210();
}

/* 0x00263280, 0x2C bytes, matching. */
void func_00263280(int param_1)
{
    u16 *p = (u16 *)g_007325A8;

    if (p[1] == param_1) {
        p[2] = 0;
        p[0] = 0x96;
        p[3] = 0;
    }
}

/* 0x00290470, 0xEC bytes. */
int func_00290470(void)
{
    int lVar1;
    int lVar4;
    u32 uVar2;
    int uVar3;

    lVar1 = func_0036D2E0();
    if ((((lVar1 != 0) && (lVar1 = func_00362570(), lVar1 != 1)) &&
            (lVar1 = func_00362570(), lVar1 != 3)) &&
          ((lVar1 = func_00362570(), lVar1 != 5 &&
            ((uVar2 = func_00362570(), uVar2 < 6 || (uVar2 = func_00362570(), 0xF < uVar2)))))) {
        uVar3 = func_00327D50();
        lVar1 = func_002FA5A0(uVar3);
        lVar4 = func_0030AB90();
        if (lVar1 < lVar4) {
            uVar3 = func_00327D50();
            uVar3 = func_002FA5A0(uVar3);
            lVar1 = func_002F8CB0(uVar3);
            if (lVar1 != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0029CFB0, 0x48 bytes, matching. */
int func_0029CFB0(u8 *param_1, int param_2)
{
    u32 uVar1;

    if (param_1 == 0)
        return 0;
    for (uVar1 = 0; uVar1 < 2; uVar1++) {
        u32 b = *(u8 *)(param_1 + uVar1 + 4);

        if (b == param_2)
            return 1;
    }
    return 0;
}

/* 0x0029DE30, 0xBC bytes, matching. */
void func_0029DE30(float param_1, float param_2, float param_3, float *param_4)
{
    float fVar1;

    fVar1 = *param_4;
    if (param_1 < fVar1) {
        *param_4 = fVar1 - param_1;
    }
    else if (-param_1 > fVar1) {
        *param_4 = fVar1 + param_1;
    }
    else {
        *param_4 = 0.0f;
    }
    fVar1 = param_4[1];
    if (param_2 < fVar1) {
        param_4[1] = fVar1 - param_2;
    }
    else if (-param_2 > fVar1) {
        param_4[1] = fVar1 + param_2;
    }
    else {
        param_4[1] = 0.0f;
    }
    fVar1 = param_4[2];
    if (param_3 < fVar1) {
        param_4[2] = fVar1 - param_3;
    }
    else if (-param_3 > fVar1) {
        param_4[2] = fVar1 + param_3;
    }
    else {
        param_4[2] = 0.0f;
    }
}

/* 0x002BFB90, 0x118 bytes. */
void func_002BFB90(u16 *param_1, int param_2)
{
    u32 n;
    u8 *dst;
    u32 key;

    *(u32 *)(g_0079934C) = 0;
    g_0045D5D8 = 0;
    n = (u32)param_2 / 0x60;
    dst = g_007991C0;
    while (n != 0) {
        if (*(u32 *)(g_00669D60 + 0x58) != 2)
            key = *(u32 *)(g_00669D60 + 0x74);
        else
            key = *(u32 *)(g_00669D60 + 0x74 + *(int *)(g_00669D60 + 0x238) % 5 * 4);
        if (*param_1 == key) {
            if (param_1[1] == 0) {
                if (3 < (u32)g_0045D5D8)
                    return;
                func_00118AC0((u32 *)(dst), (u8 *)(param_1), 0x60);
                dst = dst + 0x60;
                g_0045D5D8 = g_0045D5D8 + 1;
            } else {
                func_00118AC0((u32 *)(g_00799340), (u8 *)(param_1), 0x60);
            }
        }
        n--;
        param_1 = param_1 + 0x30;
    }
}

/* 0x002C2EE0, 0xE0 bytes. */
int func_002C2EE0(int param_1, int param_2, int param_3)
{
    int bVar1;
    u8 * iVar2;
    int lVar3;
    u32 uVar4;

    lVar3 = PS2_ADDR(func_0027E5F0(param_1));
    uVar4 = param_3 & 0xFF;
    if ((uVar4 == 3) || (uVar4 == 1)) {
        bVar1 = false;
    }
    else if ((uVar4 == 2) || (uVar4 == 0)) {
        bVar1 = true;
    }
    else {
        bVar1 = false;
    }
    if (bVar1) {
        if (lVar3 == 0) {
            if (g_0045D5BC == 0) {
                return false;
            }
            lVar3 = PS2_ADDR(func_0027E8C0(param_1, param_3));
            return lVar3 != 0;
        }
        func_002C2E50((u8 *)PS2_PTR(lVar3));       /* the original reuses v0, which still holds lVar3 */
        *(u32 *)((u8 *)PS2_PTR(lVar3) + 4) = 0;
    }
    else if (lVar3 != 0) {
        func_002C2E50((u8 *)PS2_PTR(lVar3));
        func_0027E610(param_1);
    }
    return true;
}

/* 0x002C80A0, 0x128 bytes, matching. */
void func_002C80A0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    u32 auStack_10[4];
    unsigned long long uVar2;
    int k1;
    u32 *p2;
    u32 *p1;
    int k2;
    u32 uVar1;
    u8 * uVar3;

    uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F8, 0x3F5C);
    uVar3 = func_001050F0();
    *(unsigned long long *)(uVar3 + 0x10) = 0x8000000044;
    *(unsigned long long *)(uVar3 + 0x18) = 0x43;
    func_00105230(uVar3, param_7);
    k1 = 0;
    p1 = auStack_10;
    do {
        uVar1 = PS2_ADDR(func_00105860(uVar2, 0));
        *p1 = uVar1;
        k1 = k1 + 1;
        p1 = p1 + 1;
    } while (k1 < 3);
#ifdef SW2E_PC
    func_002C7C00((u8 *)PS2_PTR(auStack_10[0]), param_1, param_2, param_3, param_4, param_5, (const u8 *)PS2_PTR(0x45CF54), param_6);
#else
    {
        extern u8 g_0045CF54_s[4];   /* (small data) */

        func_002C7C00((u8 *)PS2_PTR(auStack_10[0]), param_1, param_2, param_3, param_4, param_5, g_0045CF54_s, param_6);
    }
#endif
    k2 = 0;
    p2 = auStack_10;
    do {
        func_00105900((u8 *)PS2_PTR(*p2), param_7);
        k2 = k2 + 1;
        p2 = p2 + 1;
    } while (k2 < 3);
}

/* 0x002CD480, 0x154 bytes, matching. */
void func_002CD480(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int d;
    int n;
    int k;

    d = (int)param_5;
    n = 1;
    while (d = d / 10, (float)d >= 1.0f) {
        n = n + 1;
    }
    for (k = 0; k < param_6 - n; k++) {
        /* (layer: the caller's 4th argument, kept in s7) */
        func_002CCE60(0, param_3, param_1 + param_7 * k, param_2, 0, param_7, param_7, 0x80, param_4);
    }
    func_002CD5E0(param_5, param_3, param_1 + (int)param_7 * k, param_2, 0, param_7, param_7, 0x80, param_4);
}

/* 0x002D83E0, 0xA0 bytes, matching. */
void func_002D83E0(u8 *param_1, int param_2)
{
    int lVar1;
    u32 uVar2;

    lVar1 = func_002D8370();
    if ((lVar1 == 0) && (lVar1 = func_0022DCA0(), lVar1 == 0)) {
        *(u32 *)(param_1 + 0x6C) = 3;
    }
    if (param_2 == 2) {
        uVar2 = func_0022DC40();
        if ((0x2A5 < uVar2) || (*(int *)(param_1 + 0x20) == 2)) {
            *(u32 *)(param_1 + 0x6C) = 1;
        }
    }
    else if (*(int *)(param_1 + 0x20) == 2) {
        *(u32 *)(param_1 + 0x6C) = 1;
    }
}

extern u8 g_00442910[];

/* 0x002E0590, 0x2C bytes, matching. */
void func_002E0590(int param_1, int param_2, int param_3)
{
    int zb_8[2];

    (*(u32 *)((u8 *)zb_8 + 0)) = param_2;
    (*(u32 *)((u8 *)zb_8 + 4)) = param_3;
    func_002456C0(param_1, (int)PS2_ADDR(g_00442910), PS2_ADDR(((void *)((u8 *)zb_8 + 0))));
}

/* 0x00328D00, 0xD8 bytes, matching. */
void func_00328D00(int param_1, int param_2)
{
    int ok;
    u8 *b;

    ok = param_1 >= 0;
    if (ok)
        ok = param_1 < func_0030AB90();
    if (ok) {
        b = g_00669D60 + param_1 / 8 + 0x252D5;
        if (param_2 != 0)
            *b = *b | (u8)(1 << param_1 % 8);
        else
            *b = *b & (u8)~(1 << param_1 % 8);
    }
}

/* 0x00328EC0, 0xD8 bytes, matching. */
void func_00328EC0(int param_1, int param_2)
{
    int ok;
    u8 *b;

    ok = param_1 >= 0;
    if (ok)
        ok = param_1 < func_0030AB90();
    if (ok) {
        b = g_00669D60 + param_1 / 8 + 0x252D9;
        if (param_2 != 0)
            *b = *b | (u8)(1 << param_1 % 8);
        else
            *b = *b & (u8)~(1 << param_1 % 8);
    }
}

/* 0x0032FAA0, 0x1E0 bytes, matching. */
void func_0032FAA0(void)
{
    u32 list[12];
    int set;
    int k;
    u32 *q;
    u32 free;
    u32 *p;
    int n;
    int i;
    int id;
    int r;
    int ok;
    u32 j;

    set = func_0032F780();
    func_003630C0();
    k = 0;
    q = list;
    do {
        if (k < 8) {
            id = func_0032F170(set, k);
            id = func_0032F420(id);
        } else
            id = func_0032F1A0(set, k - 8);
        if (id != -1) {
            *q = id;
            q++;
        }
        k++;
    } while (k < 0xF);
    switch (func_0032F780()) {
    case 0x10:
    case 0x11:
    case 0x12:
        func_003622F0(0, 2);
        break;
    default:
        func_003622F0(0, 0);
        break;
    }
    func_003622F0(1, 8);
    func_00362390(func_0032F060(set));
    func_00362320(0);
    free = func_00362320(1);
    n = 0;
    i = 0;
    p = list;
    do {
        r = func_00337A10(*p);
        ok = r >= 0;
        if (ok)
            ok = r < 0x19F;
        if (ok) {
            func_003620B0(0, n, func_00337A10(*p));
            n++;
        }
        i++;
        p++;
    } while (i < 9);
    if (free < 8)
        func_003620B0(0, free, 0);
    func_00362550(0);
    func_00362590(1);
    j = 0;
    do {
        func_00362630(j, 10);
        j++;
    } while (j < 2);
    func_003627C0(0);
}

/* 0x0032FDD0, 0xE0 bytes. */
void func_0032FDD0(int param_1, u8 *param_2, u32 *param_3)
{
    int c;

    if (0x85 < (u32)func_00120A40((char *)PS2_PTR(param_1))) {
        *param_2 = 0;
        *param_3 = 0;
    } else {
        func_0032F6C0((char *)(param_2), (char *)PS2_PTR(param_1));
        while (*param_2 != 0) {
            c = *param_2;
            if ((0x7F < c && c < 0xA0) || (0xDF < c && c < 0xFD)) {
                param_2 += 2;
            } else {
                if (c == 0x40) {
                    *param_2 = 0;
                    *param_3 = func_0011B758(param_2 + 1);
                    return;
                }
                param_2++;
            }
        }
    }
}

/* 0x00364980, 0x26C bytes. */
void func_00364980(void)
{
    u8 auStack_30[48];
    u32 auStack_50[8];
    u32 auStack_80[4];
    int iVar2;
    int iVar3;
    int iVar4;
    u32 * puVar8;
    u32 uStack_60;
    u32 uStack_64;
    u32 uStack_68;
    u32 uStack_6c;
    u32 uStack_70;
    u32 uVar1;
    u32 uVar10;
    int uVar5;
    u32 uVar6;
    int uVar7;
    u32 uVar9;

    auStack_50[0] = 10;
    auStack_50[1] = 10;
    auStack_50[2] = 10;
    auStack_50[3] = 10;
    auStack_50[4] = 10;
    auStack_50[5] = 10;
    uVar5 = func_0036D500(1);
    uVar5 = func_00364220(uVar5, (u32 *)(auStack_30));
    uVar1 = func_00364410();
    if (5 < uVar1) {
        uVar1 = 5;
    }
    iVar2 = func_00363EA0(1);
    iVar2 = iVar2 * 4;
    uVar10 = 0;
    if ((1 < uVar1) && (uVar6 = func_003646A0((unsigned int *)(auStack_30), uVar5), uVar6 < 10)) {
        auStack_50[0] = (u32)uVar6;
        uVar10 = 1;
        iVar3 = func_003F7110(uVar6);
        iVar2 = iVar2 - iVar3;
    }
    auStack_80[0] = *(u32 *)g_00415E30;
    auStack_80[1] = *(u32 *)(g_00415E30 + 0x4);
    auStack_80[2] = *(u32 *)(g_00415E30 + 0x8);
    auStack_80[3] = *(u32 *)(g_00415E30 + 0xC);
    uStack_70 = *(u32 *)(g_00415E30 + 0x10);
    uStack_6c = *(u32 *)(g_00415E30 + 0x14);
    uStack_68 = *(u32 *)(g_00415E30 + 0x18);
    uStack_64 = *(u32 *)(g_00415E30 + 0x1C);
    uStack_60 = *(u32 *)(g_00415E30 + 0x20);
    uVar7 = func_003620E0(1, 0);
    iVar3 = func_002F67B0(uVar7);
    if (uVar10 < uVar1) {
        puVar8 = auStack_50 + uVar10;
        do {
            uVar6 = 10;
            uVar9 = uVar10;
            if (uVar10 < uVar10 + 3) {
                do {
                    uVar6 = func_003648C0((u32 *)(auStack_30), uVar5, auStack_80[iVar3 * 3 + (int)uVar9 % 3], iVar2);
                    if (uVar6 < 10) break;
                    uVar9 = uVar9 + 1;
                } while (uVar9 < uVar10 + 3);
            }
            if (9 < uVar6) break;
            *puVar8 = (int)uVar6;
            uVar10 = uVar10 + 1;
            puVar8 = puVar8 + 1;
            iVar4 = func_003F7110(uVar6);
            iVar2 = iVar2 - iVar4;
        } while (uVar10 < uVar1);
    }
    if (5 < uVar10) {
        uVar10 = 5;
    }
    uVar1 = 0;
    puVar8 = auStack_50;
    auStack_50[uVar10] = 0;
    do {
        func_00362BD0(1, uVar1, *puVar8);
        uVar1 = uVar1 + 1;
        puVar8 = puVar8 + 1;
    } while (uVar1 < 6);
    func_00364020(1);
    func_00364080();
}
/* MISSING ['0x415e30', '0x415e34', '0x415e38', '0x415e3c', '0x415e40', '0x415e44', '0x415e48', '0x415e4c', '0x415e50'] */

/* 0x00374EE0, 0x144 bytes. */
void func_00374EE0(int param_1)
{
    u8 auStack_410[1036];
    int iStack_4;
    int iVar1;
    u32 uVar2;

    if (*(u32 *)g_007B99F0 != 1) {
        *(u32 *)(g_007B99F0) = 1;
        *(u32 *)(g_007B99F0 + 0x4) = 1;
        *(u32 *)(g_007B99F0 + 0x14) = 1;
        *(u32 *)(g_007B99F0 + 0xC) = 5;
        *(u32 *)(g_007B99F0 + 0x10) = 5;
        *(u32 *)(g_007B99F0 + 0x8) = 0;
        *(u16 *)(g_007B99F0 + 0x3E) = 0;
        func_00147160((u8 *)PS2_PTR(param_1), auStack_410, 0x1A0, 0, &iStack_4);
        *(u32 *)(g_007B99F0 + 0x18) = 0x18;
        *(u32 *)(g_007B99F0 + 0x1C) = 0x120;
        *(u32 *)(g_007B99F0 + 0x20) = 0x1D0;
        *(u32 *)(g_007B99F0 + 0x24) = 0x52;
        if (iStack_4 < 0x28) {
            *(u32 *)(g_007B99F0 + 0x24) = 0x3E;
        }
        *(u32 *)(g_007B99F0 + 0x30) = 0;
        *(u32 *)(g_007B99F0 + 0x34) = 0x20;
        *(u32 *)(g_007B99F0 + 0x38) = 0x20;
        *(u32 *)(g_007B99F0 + 0x28) = 0xF0;
        iVar1 = *(u32 *)(g_007B99F0 + 0x24) + -0x20;
        if (iVar1 < 0) {
            iVar1 = *(u32 *)(g_007B99F0 + 0x24) + -0x1F;
        }
        *(u32 *)(g_007B99F0 + 0x2C) = (iVar1 >> 1) + 0x120;
        uVar2 = func_00120A40(PS2_PTR(param_1));
        if (uVar2 < 0x403) {
            func_00120928(g_007B9A30, auStack_410);
        }
    }
}

/* 0x00375030, 0x110 bytes. */
void func_00375030(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int iVar1;
    u32 uVar2;

    if (*(u32 *)g_007B99F0 != 1) {
        *(u32 *)(g_007B99F0) = 1;
        *(u32 *)(g_007B99F0 + 0x4) = 1;
        *(u32 *)(g_007B99F0 + 0x8) = 1;
        *(u32 *)(g_007B99F0 + 0xC) = 5;
        *(u32 *)(g_007B99F0 + 0x10) = 5;
        iVar1 = param_3 + -0x20;
        *(u32 *)(g_007B99F0 + 0x14) = (u32)(param_5 != 0);
        *(u16 *)(g_007B99F0 + 0x3E) = 0;
        *(u32 *)(g_007B99F0 + 0x30) = 0;
        *(u32 *)(g_007B99F0 + 0x34) = 0x20;
        *(u32 *)(g_007B99F0 + 0x38) = 0x20;
        if (iVar1 < 0) {
            iVar1 = param_3 + -0x1F;
        }
        *(u32 *)(g_007B99F0 + 0x28) = param_1 + (iVar1 >> 1);
        iVar1 = param_4 + -0x20;
        if (iVar1 < 0) {
            iVar1 = param_4 + -0x1F;
        }
        *(u32 *)(g_007B99F0 + 0x2C) = param_2 + (iVar1 >> 1);
        *(u32 *)(g_007B99F0 + 0x18) = param_1;
        *(u32 *)(g_007B99F0 + 0x1C) = param_2;
        *(u32 *)(g_007B99F0 + 0x20) = param_3;
        *(u32 *)(g_007B99F0 + 0x24) = param_4;
        uVar2 = func_00120A40(PS2_PTR(param_6));
        if (uVar2 < 0x403) {
            func_00147160((u8 *)PS2_PTR(param_6), g_007B9A30, param_3 + -0x30, 0, 0);
        }
    }
}

/* 0x00375140, 0x18C bytes. */
void func_00375140(int param_1, int param_2, int param_3, int param_4)
{
    u8 auStack_410[1032];
    int iStack_4;
    int iStack_8;
    int iVar1;
    int iVar3;
    u32 uVar2;

    if (*(u32 *)g_007B99F0 != 1) {
        *(u32 *)(g_007B99F0) = 1;
        *(u32 *)(g_007B99F0 + 0x4) = 1;
        *(u32 *)(g_007B99F0 + 0x8) = 1;
        *(u32 *)(g_007B99F0 + 0xC) = 5;
        *(u32 *)(g_007B99F0 + 0x10) = 5;
        *(u32 *)(g_007B99F0 + 0x14) = (u32)(param_3 != 0);
        *(u16 *)(g_007B99F0 + 0x3E) = 1;
        func_00147160((u8 *)PS2_PTR(param_4), auStack_410, 0x1A0, &iStack_4, &iStack_8);
        *(u32 *)(g_007B99F0 + 0x20) = iStack_4 + 0x20;
        iVar1 = iStack_8 + 0x20;
        iVar3 = *(u32 *)(g_007B99F0 + 0x20);
        if (*(int *)(g_007B99F0 + 0x20) < 0) {
            iVar3 = iStack_4 + 0x21;
        }
        *(u32 *)(g_007B99F0 + 0x18) = param_1 - (iVar3 >> 1);
        iVar3 = iVar1;
        if (iVar1 < 0) {
            iVar3 = iStack_8 + 0x21;
        }
        *(u32 *)(g_007B99F0 + 0x1C) = (param_2 - (iVar3 >> 1)) + -0x24;
        *(u32 *)(g_007B99F0 + 0x24) = iStack_8 + 0x44;
        *(u32 *)(g_007B99F0 + 0x30) = 0;
        *(u32 *)(g_007B99F0 + 0x34) = 0x20;
        *(u32 *)(g_007B99F0 + 0x38) = 0x20;
        if (iStack_4 < 0) {
            iStack_4 = iStack_4 + 1;
        }
        *(u32 *)(g_007B99F0 + 0x28) = *(u32 *)(g_007B99F0 + 0x18) + (iStack_4 >> 1);
        iVar3 = iStack_8 + 0x24;
        if (iVar3 < 0) {
            iVar3 = iStack_8 + 0x25;
        }
        *(u32 *)(g_007B99F0 + 0x2C) = *(u32 *)(g_007B99F0 + 0x1C) + (iVar3 >> 1);
        iStack_8 = iVar1;
        iStack_4 = *(u32 *)(g_007B99F0 + 0x20);
        uVar2 = func_00120A40(PS2_PTR(param_4));
        if (uVar2 < 0x403) {
            func_00120928(g_007B9A30, auStack_410);
        }
    }
}

/* 0x003832B0, 0x28 bytes, matching. */
void func_003832B0(int param_1, int param_2, int param_3)
{
    func_003832E0(param_1, 0x10, 0x10, param_2, param_3);
}

/* 0x00389050, 0x34 bytes, matching. */
int func_00389050(void)
{
    int lVar1;
    int uVar2;

    lVar1 = func_003886D0();
    if (!lVar1) {
        uVar2 = func_00388DA0();
    }
    else {
        uVar2 = 2;
    }
    return uVar2;
}

/* 0x0038F5E0, 0x108 bytes, matching. */
void func_0038F5E0(void)
{
    u8 * iVar1;

    iVar1 = func_00390940();
    *(u16 *)(iVar1 + 0x8E70) = 0x10;
    *(u16 *)(iVar1 + 0x8E72) = 0x10;
    *(u16 *)(iVar1 + 0x8E74) = 200;
    *(u16 *)(iVar1 + 0x8E76) = 0x28;
    *(u16 *)(iVar1 + 0x8E78) = 0x10;
    *(u16 *)(iVar1 + 0x8E7A) = 0x10;
    *(u16 *)(iVar1 + 0x8E7C) = 200;
    *(u16 *)(iVar1 + 0x8E7E) = 0x28;
    *(u8 *)(iVar1 + 0x8E82) = 0;
    *(u8 *)(iVar1 + 0x8E83) = 0;
    *(u8 *)(iVar1 + 0x8E80) = 0x80;
    *(u8 *)(iVar1 + 0x8E81) = 0x80;
    *(u16 *)(iVar1 + 0x8E78) = 0x10;
    *(u16 *)(iVar1 + 0x8E7A) = 0x10;
    *(u16 *)(iVar1 + 0x8E7C) = 200;
    *(u16 *)(iVar1 + 0x8E7E) = 0x28;
    *(u8 *)(iVar1 + 0x8E81) = 0x80;
    *(u8 *)(iVar1 + 0x8E82) = 0x19;
}

/* 0x0039ADA0, 0x188 bytes, matching. */
int func_0039ADA0(void)
{
    u32 s;
    int x;

    s = func_00374250();
    if (s == 1) {
        if (*(u32 *)(g_007BA8B0 + 0x8) == 0) {
            x = *(int *)(g_007BA8B0 + 0x4);
            if (x == func_00374E00()) {
                func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                return 2;
            }
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(u32 *)(g_007BA8B0) = func_00374E00();
            func_00373F60();
        } else if (*(u32 *)(g_007BA8B0 + 0x8) == 7) {
            x = *(int *)(g_007BA8B0);
            if (x == func_00374E00()) {
                func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                return 2;
            }
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(u32 *)(g_007BA8B0 + 0x4) = func_00374E00();
            func_00373F60();
        }
        func_00397F40();
        func_00397B10(4);
        func_003A9480(1);
    } else if (s == 0) {
        func_00397B10(4);
        func_003A9480(1);
    }
    if (s < 2 && *(u32 *)g_007BAA64 == 1)
        func_00376100(4, 9, 0xFFFFFFFFFFFFFFFF);
    return 2;
}

/* 0x0039BDC0, 0x11C bytes. */
int func_0039BDC0(void)
{
    int g;
    int a;
    int o;
    int b;
    u32 r;
    int ok;

    func_002FC2C0();
    g = func_00327D50();
    a = func_002FA5A0(g);
    o = func_002F9260(g);
    b = func_002FA6B0(g);
    r = 0;
    ok = a >= 0;
    if (ok)
        ok = a < func_0030AB90();
    if (ok) {
        r = 1;
    } else {
        ok = o >= 0;
        if (ok)
            ok = o < 0x19F;
        if (ok) {
            r = 1;
        } else {
            ok = b >= 0;
            if (ok)
                ok = b < func_0030AB90();
            if (ok)
                r = 1;
            else if (func_002FA790(g) != 0)
                r = 1;
            else if (func_002FA870(g) != 0)
                r = 1;
        }
    }
    return r;
}

/* 0x003A2D20, 0x1B0 bytes, matching. */
#pragma push
#pragma opt_loop_invariants off
void func_003A2D20(void)
{
    int k;
    u32 id;
    int j;
    u8 *q;

    for (k = 0; k < 0x75; k++) {
        id = func_0039FBF0(k);
        if (func_002F57F0(id) == 0)
            func_003A0D90(k, id);
        else
            func_003A0D90(k, 0x7F);
        if (func_002F57F0(id) == 3)
            func_003A0E90(id, (g_00426620 + func_002F57A0(id & 0xFF) * 0x13)[0x2559]);
        else
            func_003A0E90(id, 0);
        func_003A0F30(id, func_002F5840(func_002F57F0(id)));
        for (j = 0; j < 8; j++) {
            if (func_002F57F0(id) == 3) {
                q = g_00426620 + func_002F57A0(id & 0xFF) * 0x13 + j + 0x2558;
                func_003A1040(id, j, q[3]);
                func_003A1150(id, j, q[11]);
            } else {
                func_003A1040(id, j, 10);
                func_003A1150(id, j, 0);
            }
        }
        func_003A1230(id, 0);
    }
}
#pragma pop

/* MISSING ['0x41c160', '0x41c164', '0x41c168', '0x41c16c', '0x41c170', '0x41c174', '0x41c178', '0x41c17c'] */

/* 0x003CE530, 0xBC bytes, matching. */
int func_003CE530(void)
{
    int lVar2;

    if (func_00329540(0x15D) != 0)
        return 0;
    if ((u32)func_00327C70() < 0xB)
        return 0;
    lVar2 = func_00337A10(0x176);
    if (lVar2 != func_00327820())
        return 0;
    if (func_0032EB40(func_00327820(), 8, 0) == 0 && (func_0032EE10(8) == 0 || func_003C1120(8) == 0))
        return 0;
    return 1;
}

/* 0x003CEB30, 0xB4 bytes, matching. */
int func_003CEB30(void)
{
    int bVar1;
    int lVar2;
    u32 uVar3;
    int uVar4;

    lVar2 = func_00329540(0x168);
    if (lVar2 != 0) {
        bVar1 = false;
    } else {
        uVar3 = func_00327C70();
        if (uVar3 < 0xB) {
            bVar1 = false;
        }
        else {
            uVar4 = func_00327820();
            lVar2 = func_0032EB40(uVar4, 0x1B, 0);
            if (lVar2 == 0) {
                bVar1 = false;
            }
            else {
                uVar4 = func_00327820();
                lVar2 = func_0032EB40(uVar4, 0x14, 0);
                if (lVar2 == 0) {
                    bVar1 = false;
                }
                else {
                    uVar4 = func_00327820();
                    lVar2 = func_0032EB40(uVar4, 0xB, 0);
                    bVar1 = lVar2 != 0;
                }
            }
        }
    }
    return bVar1;
}

/* 0x003CEDD0, 0x154 bytes, matching. */
int func_003CEDD0(void)
{
    int uVar2;
    int lVar3;

    uVar2 = func_00327820();
    if (func_00329540(0x16B) != 0)
        return 0;
    if (func_00327C70() < 6 && func_00329540(0x16A) == 0)
        return 0;
    if (func_0032EB40(uVar2, 0x1B, 1) == 0)
        return 0;
    if (func_0032EB40(uVar2, 5, 0) == 0)
        return 0;
    lVar3 = func_002F5CC0(0x1B);
    if (lVar3 != func_002F5CC0(5))
        return 0;
    if (func_002F3BB0(0x12) == 0)
        return 0;
    if (func_0032EB40(uVar2, 0x12, 0) != 0)
        return 0;
    if (func_003C1120(0x12) != 0)
        return 0;
    if (func_00328270() != 0 && func_00328270() != 2)
        return 0;
    return 1;
}

/* 0x003CEF30, 0x100 bytes, matching. */
int func_003CEF30(void)
{
    int bVar1;
    int lVar2;
    int lVar4;
    u32 uVar3;
    int uVar5;
    int uVar6;

    lVar2 = func_00329540(0x16C);
    if (lVar2 != 0) {
        bVar1 = false;
    } else {
        uVar3 = func_00327C70();
        if (uVar3 < 6) {
            bVar1 = false;
        }
        else {
            lVar2 = func_00337A10(0x169);
            lVar4 = func_00327820();
            if (!(lVar2 == lVar4)) {
                bVar1 = false;
            } else {
                uVar5 = func_00327820();
                uVar6 = func_00337A10(0x13B);
                lVar2 = func_0032EB40(uVar5, uVar6, 0);
                if (lVar2 == 0) {
                    bVar1 = false;
                }
                else {
                    uVar5 = func_00327820();
                    uVar6 = func_00337A10(0x56);
                    lVar2 = func_0032EB40(uVar5, uVar6, 0);
                    if (lVar2 == 0) {
                        bVar1 = false;
                    }
                    else {
                        uVar5 = func_00327820();
                        uVar6 = func_00337A10(0x178);
                        lVar2 = func_0032EB40(uVar5, uVar6, 0);
                        bVar1 = lVar2 != 0;
                    }
                }
            }
        }
    }
    return bVar1;
}

/* 0x003CF500, 0xE0 bytes, matching. */
int func_003CF500(void)
{
    int uVar2;
    int uVar3;
    int ok;

    uVar2 = func_00327820();
    uVar3 = func_003620E0(0, 0);
    ok = uVar3 >= 0 && uVar3 < 0x19F;
    if (ok == 0)
        return 0;
    if (func_00329540(0x186) != 0)
        return 0;
    if (func_003C26C0(uVar2) == 0)
        return 0;
    if (func_003C27A0(0, 0x12, 5, 0x19F, 0x19F) != 2)
        return 0;
    if (uVar3 != 0x12)
        return 0;
    return func_00328270() == 1;
}

/* 0x003D18D0, 0x788 bytes. */
int func_003D18D0(void)
{
    int bVar1;
    int lVar10;
    int lVar11;
    int lVar3;
    int lVar4;
    int lVar5;
    int lVar6;
    int lVar7;
    int lVar8;
    int lVar9;
    u32 uVar12;
    int uVar13;
    int uVar2;

    uVar2 = func_00337A10(0xCE);
    lVar3 = func_00329680(0xB);
    if (lVar3 == 0) {
        lVar3 = func_002F4080(2);
        lVar4 = func_002F4080(3);
        lVar5 = func_002F4080(0xD);
        lVar6 = func_002F4080(0x1B);
        bVar1 = false;
        if (-1 < lVar3) {
            lVar7 = func_0030AB90();
            bVar1 = lVar3 < lVar7;
        }
        if (bVar1) {
            bVar1 = false;
            if (-1 < lVar4) {
                lVar7 = func_0030AB90();
                bVar1 = lVar4 < lVar7;
            }
            if (bVar1) {
                bVar1 = false;
                if (-1 < lVar5) {
                    lVar7 = func_0030AB90();
                    bVar1 = lVar5 < lVar7;
                }
                if (bVar1) {
                    bVar1 = false;
                    if (-1 < lVar6) {
                        lVar7 = func_0030AB90();
                        bVar1 = lVar6 < lVar7;
                    }
                    if (bVar1) {
                        lVar7 = func_002F5CC0(2);
                        lVar8 = func_002F5CC0(3);
                        lVar9 = func_002F5CC0(0xD);
                        lVar10 = func_002F5CC0(0x1B);
                        bVar1 = false;
                        if (-1 < lVar7) {
                            lVar11 = func_0030AB90();
                            bVar1 = lVar7 < lVar11;
                        }
                        if (bVar1) {
                            bVar1 = false;
                            if (-1 < lVar8) {
                                lVar11 = func_0030AB90();
                                bVar1 = lVar8 < lVar11;
                            }
                            if (bVar1) {
                                bVar1 = false;
                                if (-1 < lVar9) {
                                    lVar11 = func_0030AB90();
                                    bVar1 = lVar9 < lVar11;
                                }
                                if (bVar1) {
                                    bVar1 = false;
                                    if (-1 < lVar10) {
                                        lVar11 = func_0030AB90();
                                        bVar1 = lVar10 < lVar11;
                                    }
                                    if (bVar1) {
                                        lVar11 = func_0032EB40(2, 3, 0);
                                        if (lVar11 == 0) {
                                            lVar11 = func_0032EE10(3);
                                            if (lVar11 == 0) {
                                                return false;
                                            }
                                            g_0045D820 = 0;
                                        }
                                        else {
                                            g_0045D820 = 1;
                                        }
                                        lVar11 = func_003C3040();
                                        if (lVar11 == 0) {
                                            bVar1 = false;
                                        }
                                        else {
                                            lVar11 = func_003C1850();
                                            if (lVar11 == 0) {
                                                lVar11 = func_00327C00();
                                                if (lVar11 == 10) {
                                                    bVar1 = false;
                                                }
                                                else {
                                                    uVar12 = func_00327C80();
                                                    if (uVar12 < 0x62E) {
                                                        bVar1 = false;
                                                    }
                                                    else {
                                                        uVar12 = func_00327C80();
                                                        if (uVar12 < 0x633) {
                                                            uVar12 = func_00327C70();
                                                            if (uVar12 < 2) {
                                                                bVar1 = false;
                                                            }
                                                            else {
                                                                lVar11 = func_00327820();
                                                                if (lVar11 == 2) {
                                                                    lVar11 = func_002F3770(2);
                                                                    if (lVar11 < 1000) {
                                                                        bVar1 = false;
                                                                    }
                                                                    else {
                                                                        lVar11 = func_002F3770(10);
                                                                        if (lVar11 < 1000) {
                                                                            bVar1 = false;
                                                                        }
                                                                        else {
                                                                            lVar11 = func_002F3770(0xC);
                                                                            if (lVar11 < 1000) {
                                                                                bVar1 = false;
                                                                            }
                                                                            else {
                                                                                lVar11 = func_003C0720();
                                                                                if (lVar11 == 0) {
                                                                                    lVar7 = func_00327C00();
                                                                                    if (lVar7 == 8) {
                                                                                        lVar7 = func_003C1460(2, lVar3, 1000);
                                                                                        if (lVar7 < 4) {
                                                                                            bVar1 = false;
                                                                                        }
                                                                                        else {
                                                                                            lVar7 = func_002F3770(3);
                                                                                            if (lVar7 < 1000) {
                                                                                                bVar1 = false;
                                                                                            }
                                                                                            else {
                                                                                                lVar7 = func_003C1460(2, lVar4, 1000);
                                                                                                if (lVar7 < 3) {
                                                                                                    bVar1 = false;
                                                                                                }
                                                                                                else {
                                                                                                    lVar7 = func_003C1460(1, lVar4, 500);
                                                                                                    if (lVar7 < 3) {
                                                                                                        bVar1 = false;
                                                                                                    }
                                                                                                    else {
                                                                                                        uVar2 = func_00327D50();
                                                                                                        lVar7 = func_002FB3B0(uVar2);
                                                                                                        if (lVar7 < 2) {
                                                                                                            bVar1 = false;
                                                                                                        }
                                                                                                        else {
                                                                                                            lVar7 = func_0030AFF0(0xE);
                                                                                                            if (lVar4 == lVar7) {
                                                                                                                lVar7 = func_0032EE10(0xD);
                                                                                                                if (lVar7 == 0) {
                                                                                                                    bVar1 = false;
                                                                                                                }
                                                                                                                else {
                                                                                                                    lVar7 = func_0030AFF0(0x11);
                                                                                                                    if (lVar5 == lVar7) {
                                                                                                                        lVar5 = func_0032EE10(0x1B);
                                                                                                                        if (lVar5 == 0) {
                                                                                                                            bVar1 = false;
                                                                                                                        }
                                                                                                                        else {
                                                                                                                            lVar5 = func_0030AFF0(7);
                                                                                                                            if (lVar6 == lVar5) {
                                                                                                                                lVar3 = func_003C0C60(lVar3, lVar4);
                                                                                                                                if (lVar3 == 0) {
                                                                                                                                    bVar1 = false;
                                                                                                                                }
                                                                                                                                else {
                                                                                                                                    lVar3 = func_0032EB40(2, 10, 0);
                                                                                                                                    if (lVar3 == 0) {
                                                                                                                                        bVar1 = false;
                                                                                                                                    }
                                                                                                                                    else {
                                                                                                                                        lVar3 = func_0032EB40(2, 0xC, 0);
                                                                                                                                        bVar1 = lVar3 != 0;
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                            else {
                                                                                                                                bVar1 = false;
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                    else {
                                                                                                                        bVar1 = false;
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                            else {
                                                                                                                bVar1 = false;
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                    else {
                                                                                        bVar1 = false;
                                                                                    }
                                                                                }
                                                                                else {
                                                                                    lVar4 = func_00327C00();
                                                                                    if (lVar4 == 8) {
                                                                                        bVar1 = false;
                                                                                    }
                                                                                    else {
                                                                                        lVar4 = func_003C1580(2, lVar3, 1000, 2, 10, 0xC, 3);
                                                                                        if (lVar4 < 3) {
                                                                                            bVar1 = false;
                                                                                        }
                                                                                        else {
                                                                                            lVar4 = func_002F3770(3);
                                                                                            if (lVar4 < 1000) {
                                                                                                bVar1 = false;
                                                                                            }
                                                                                            else {
                                                                                                lVar4 = func_003C1200(lVar8, 1000);
                                                                                                if (lVar4 < 3) {
                                                                                                    bVar1 = false;
                                                                                                }
                                                                                                else {
                                                                                                    lVar4 = func_003C1330(lVar8, 500);
                                                                                                    if (lVar4 < 3) {
                                                                                                        bVar1 = false;
                                                                                                    }
                                                                                                    else {
                                                                                                        lVar4 = func_0030AFF0(0xE);
                                                                                                        if (lVar3 == lVar4) {
                                                                                                            uVar13 = func_00327D50();
                                                                                                            lVar3 = func_002FB3B0(uVar13);
                                                                                                            if (lVar3 < 5) {
                                                                                                                bVar1 = false;
                                                                                                            }
                                                                                                            else {
                                                                                                                lVar3 = func_0032EB40(2, 3, 0);
                                                                                                                if (lVar3 == 0) {
                                                                                                                    bVar1 = false;
                                                                                                                }
                                                                                                                else if (lVar8 == lVar7) {
                                                                                                                    bVar1 = false;
                                                                                                                }
                                                                                                                else if (lVar8 == lVar9) {
                                                                                                                    bVar1 = false;
                                                                                                                }
                                                                                                                else if (lVar8 == lVar10) {
                                                                                                                    bVar1 = false;
                                                                                                                }
                                                                                                                else {
                                                                                                                    lVar3 = func_0032EB40(2, 0xD, 0);
                                                                                                                    if (lVar3 == 0) {
                                                                                                                        bVar1 = false;
                                                                                                                    }
                                                                                                                    else if (lVar9 == lVar7) {
                                                                                                                        bVar1 = false;
                                                                                                                    }
                                                                                                                    else if (lVar9 == lVar10) {
                                                                                                                        bVar1 = false;
                                                                                                                    }
                                                                                                                    else {
                                                                                                                        lVar3 = func_0032EB40(2, 0x1B, 0);
                                                                                                                        if (lVar3 == 0) {
                                                                                                                            bVar1 = false;
                                                                                                                        }
                                                                                                                        else if (lVar10 == lVar7) {
                                                                                                                            bVar1 = false;
                                                                                                                        }
                                                                                                                        else {
                                                                                                                            lVar3 = func_0032EB40(2, 10, 0);
                                                                                                                            if (lVar3 == 0) {
                                                                                                                                bVar1 = false;
                                                                                                                            }
                                                                                                                            else {
                                                                                                                                lVar3 = func_002F5CC0(10);
                                                                                                                                if (lVar8 == lVar3) {
                                                                                                                                    bVar1 = false;
                                                                                                                                }
                                                                                                                                else {
                                                                                                                                    lVar3 = func_0032EB40(2, 0xC, 0);
                                                                                                                                    if (lVar3 == 0) {
                                                                                                                                        bVar1 = false;
                                                                                                                                    }
                                                                                                                                    else {
                                                                                                                                        lVar3 = func_002F5CC0(0xC);
                                                                                                                                        if (lVar8 == lVar3) {
                                                                                                                                            bVar1 = false;
                                                                                                                                        }
                                                                                                                                        else {
                                                                                                                                            lVar3 = func_0032EB40(2, uVar2, 0
                                                                                                                                                                                    );
                                                                                                                                            if ((lVar3 == 0) ||
                                                                                                                                                  (lVar3 = func_002F5CC0(uVar2
                                                                                                    ), lVar8 != lVar3)) {
                                                                                                        func_003EC130(3);
                                                                                                        bVar1 = true;
                                                                                                    }
                                                                                                    else {
                                                                                                        bVar1 = false;
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    }
                                                                                                    else {
                                                                                                        bVar1 = false;
                                                                                                    }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                                else {
                                                                    bVar1 = false;
                                                                }
                                                            }
                                                        }
                                                        else {
                                                            bVar1 = false;
                                                        }
                                                    }
                                                }
                                            }
                                            else {
                                                bVar1 = false;
                                            }
                                        }
                                    }
                                    else {
                                        bVar1 = false;
                                    }
                                }
                                else {
                                    bVar1 = false;
                                }
                            }
                            else {
                                bVar1 = false;
                            }
                        }
                        else {
                            bVar1 = false;
                        }
                    }
                    else {
                        bVar1 = false;
                    }
                }
                else {
                    bVar1 = false;
                }
            }
            else {
                bVar1 = false;
            }
        }
        else {
            bVar1 = false;
        }
    }
    else {
        bVar1 = false;
    }
    return bVar1;
}

/* 0x003E9460, 0x168 bytes. */
void func_003E9460(float param_1)
{
    u8 buf[16];
    u8 *o;
    u8 *b;
    u8 *p;
    u32 n;
    int pressed;

    o = func_00391250();
    b = o + 0x154;
    p = buf;
    n = 0x10;
    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
    if (func_003E96E0() == 0 && func_003E9730() != 0 && func_00102960(0) != 0 && b[0x28] == 0) {
        func_003E8560();
        func_003E9700(1);
    }
    if (func_003E96E0() != 0) {
        if (*(int *)(o + 4) == 2) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
                pressed = (u16)*(u16 *)g_0050074C;
            else
                pressed = 0;
            pressed = (u16)pressed;
            if ((pressed & 0x80) != 0) {
                if (func_003E9780() != 0)
                    func_003E97A0(0);
                else
                    func_003E97A0(1);
            }
        }
        if (func_003E9780() == 0)
            func_003E8980(param_1);
    }
}

/* 0x003ED990, 0x238 bytes. */
extern u8 g_0041D8C0[];
extern u8 g_0041D8E0[];

void func_003ED990(void)
{
    u8 auStack_70[112];
    u8 * iVar1;
    int uVar4;
    int uVar2;
    int uVar3;

    iVar1 = (u8 *)(func_003EA000());
    uVar2 = func_003EA160();
    uVar3 = func_003EA0E0();
    uVar4 = func_003EAB60(uVar3, (int *)(auStack_70));
    func_0030CF90(0, 0, *(u32 *)(iVar1 + 8));
    func_003EA880(0, 1, (int *)(auStack_70), uVar4, 1000, (int)PS2_ADDR(g_0041D8C0), 8);
    func_003EA880(0, 2, (int *)(auStack_70), uVar4, 1000, (int)PS2_ADDR(g_0041D8C0), 8);
    func_003EA880(0, 3, (int *)(auStack_70), uVar4, 500, (int)PS2_ADDR(g_0041D8C0), 8);
    func_003EA880(0, 4, (int *)(auStack_70), uVar4, 500, (int)PS2_ADDR(g_0041D8C0), 8);
    func_003EA880(0, 5, (int *)(auStack_70), uVar4, 500, (int)PS2_ADDR(g_0041D8C0), 8);
    func_003EA880(0, 6, (int *)(auStack_70), uVar4, 1000, (int)PS2_ADDR(g_0041D8C0), 8);
    func_003EA880(0, 7, (int *)(auStack_70), uVar4, 500, (int)PS2_ADDR(g_0041D8C0), 8);
    func_0030CF90(1, 0, 0x9F);
    func_0030CF90(1, 1, 0);
    func_003EA850(1, 2, uVar2, 1000, (int)PS2_ADDR(g_0041D8E0), 7);
    func_003EA850(1, 3, uVar2, 500, (int)PS2_ADDR(g_0041D8E0), 7);
    func_003EA850(1, 4, uVar2, 500, (int)PS2_ADDR(g_0041D8E0), 7);
    func_003EA850(1, 5, uVar2, 500, (int)PS2_ADDR(g_0041D8E0), 7);
    uVar3 = func_002F8E50(uVar3);
    func_00362990(0, uVar3);
    uVar2 = func_002F8E50(uVar2);
    func_00362990(1, uVar2);
    func_003EAA50(0xE);
}

/* 0x003F1D40, 0x1CC bytes, matching. */
int func_003F1D40(u8 *param_1)
{
    int list[28];
    int *p;
    int k1;
    int f2;
    int k3;
    int f1;
    int k2;
    int n;
    int *q;

    func_00320F00();
    *(int *)param_1 = 0;
    f1 = 0;
    for (k1 = 0; k1 < func_0030AB90(); k1++) {
        if (func_0030B240(k1, 1) == 1) {
            f1 = 1;
            break;
        }
    }
    if (f1 == 0)
        return 0;
    f2 = 0;
    for (k2 = 0; k2 < func_0030AB90(); k2++) {
        if (func_0030B240(k2, 1) == 2) {
            f2 = 1;
            break;
        }
    }
    if (f2 != 0)
        return 0;
    n = 0;
    k3 = 0;
    if (0 < func_0030AB90()) {
        p = list;
        do {
            k3++;
            *p = 0x19;
            p++;
        } while (k3 < func_0030AB90());
    }
    k3 = 0;
    if (0 < func_0030AB90()) {
        q = list;
        do {
            if (func_0030B240(k3, 1) == 1) {
                func_0030B1B0(k3, 1, 2);
                *q = k3;
                n++;
                q++;
            }
            k3++;
        } while (k3 < func_0030AB90());
    }
    func_003F1810();
    func_0030E390(0xC, 1, 0, 0xFFFFFFFFFFFFFFFF, list, n);
    if (*(int *)param_1 != 1)
        func_003F1900((u32 *)(param_1));
    return 1;
}
