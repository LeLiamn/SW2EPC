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
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027E8C0   /* (the caller here, 0x002C2EE0, passes the kind as an int) */
void *func_0027E8C0(int, int);
/* The original caller here (0x003ED990) passes the tables as pointers. */
#define SW2E_OWN_PROTO_func_003EA850
#define SW2E_OWN_PROTO_func_003EA880
void func_003EA850(int, int, int, int, unsigned char *, int);
void func_003EA880(int, int, int *, int, int, unsigned char *, int);
#define TBL_ARG(g) (g)
#else
#define TBL_ARG(g) ((int)PS2_ADDR(g))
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
extern char g_0043F458[];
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

/* 0x001F49A0, 0x16C bytes, matching. Sets texture `tim` (TIM2 picture at +0x10) up at the stage texture
 * cursor (0x00732214: x, then the next y of the plain pictures, then the one of kind 5) and writes
 * its TEX0 word (or, with `z`, a fixed one) into the pair `out`. */
void func_001F49A0(unsigned long long *out, u8 *tim, int z)
{
    u8 *h;
    u32 x;
    u32 y;
    int tmp;

    h = tim + 0x10;
    if (func_00106E00(tim) != 0) {
        x = *(u32 *)g_00732214;
        if (*(int *)(h + 4) != 0) {
            if (h[0x13] == 5) {
                y = *(u32 *)g_0073221C;
                func_001073E0(tim, x, y, (int *)g_00732214, (int *)g_0073221C);
            } else {
                y = *(u32 *)g_00732218;
                func_001073E0(tim, x, y, (int *)g_00732214, (int *)g_00732218);
                if ((*(u32 *)g_00732218 & 3) == 0)
                    *(u32 *)g_00732218 -= 8;
            }
        } else {
            y = *(u32 *)g_00732218;
            func_001073E0(tim, x, y, (int *)g_00732214, &tmp);
        }
        if (z != 0) {
            out[1] = (unsigned long long)(u32)z << 2 | 0x1E8B00080360ULL;
        } else {
            out[0] = func_00107480(tim, x, y);
            out[1] = 0x60;
        }
    }
}

/* 0x0020FD50, 0x108 bytes, matching. The colour (RGBA word) of map object `obj`'s mark: by its owner
 * (func_0034EDB0: 0 red, 1 blue, else grey) when it has one, else by its balance (func_00353460:
 * redder below 0, bluer above). */
int func_0020FD50(int obj)
{
    u8 *o;
    int v;
    u32 c;

    o = func_0034ECA0((u8 *)PS2_PTR(obj));
    if (o != 0) {
        switch (func_0034EDB0(o)) {
        case 0:
            c = 0x70803030;
            break;
        case 1:
            c = 0x70303080;
            break;
        default:
            c = 0x70404040;
            break;
        }
        return c;
    }
    v = func_00353460((u8 *)PS2_PTR(obj));
    if (v > 0)
        c = ((v * 0x7F) / 100 + 0x80) << 16 | 0x70008080;
    else if (v < 0)
        c = ((v * 0x7F) / -100 + 0x80) | 0x70808000;
    else
        c = 0x70808080;
    return c;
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

/* 0x00254210, 0x100 bytes, matching. Copies the two players' 0x140-byte records out of file 0x51D (by
 * func_002540D0 of their unit's kind and model byte; 0x6A without a model) to 0x0076E9C0. */
void func_00254210(void)
{
    u8 *pack;
    int i;
    u8 *s;
    u8 *u;
    u8 *d;

    pack = func_001026D0(1, 0x51D, 0, 1, 0, 0, g_0043F458, 0x206);
    i = 0;
    s = g_00669D60;
    u = g_00574DE0;
    d = g_0076E9C0;
    do {
        if (*(int *)(s + 0xA0) != 0) {
            u32 k;
            int b;

            if (*(int *)(u + 0x110) != 0)
                b = *(u8 *)PS2_PTR((*(int *)(u + 0x110) + 0x1C));
            else
                b = 0x6A;
            k = func_002540D0(*(u32 *)(u + 0x118), (u8)b);
            if (k >= 0x13A)
                k = 0;
            func_00118AC0((u32 *)d, pack + k * 0x140, 0x140);
        }
        i++;
        s += 0x48;
        u += 0x630;
        d += 0x140;
    } while (i < 2);
    func_00102EC0(pack);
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

/* 0x00290470, 0xEC bytes, matching. */
int func_00290470(void)
{
    if (func_0036D2E0() == 0)
        return 0;
    if (func_00362570() == 1 || func_00362570() == 3 || func_00362570() == 5
        || (!(func_00362570() < 6) && func_00362570() < 0x10))
        return 0;
    if (func_002FA5A0(func_00327D50()) < func_0030AB90()) {
        if (func_002F8CB0(func_002FA5A0(func_00327D50())) != 0)
            return 1;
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

/* 0x002BFB90, 0x118 bytes, matching. */
void func_002BFB90(u16 *rec, int param_2)
{
    u32 n;
    u16 *param_1 = rec;
    u8 *dst;
    u32 key;

    dst = g_007991C0;
    *(u32 *)(g_0079934C) = 0;
    g_0045D5D8 = 0;
    n = (u32)param_2 / 0x60;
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

extern u8 g_00795690[][0x40], g_00795610[][0x20];

/* 0x002C2E50, 0x90 bytes, matching. Drops the models of the objects at the height of `u`. */
static void func_002C2E50(u8 *u)
{
    u32 k;
    u32 n;
    u8 *a;
    u8 *b;
    float lo;
    float y;
    float top;

    n = g_0045D5BC;
    for (k = 0; k < n; k++) {
        a = g_00795690[k];
        b = g_00795610[k];
        lo = *(float *)(a + 0x10);
        top = lo + *(float *)(a + 0x14);
        y = *(float *)(u + 4);
        if (lo < y && y <= top) {
            u8 *o = PS2_LOADP(u8 *, (b + 8));

            if (o != 0)
                *(u32 *)(o + 0x38) |= 8;
            o = PS2_LOADP(u8 *, (b + 0xC));
            if (o != 0)
                *(u32 *)(o + 0x38) |= 8;
        }
    }
}

/* 0x002C2EE0, 0xE0 bytes, matching. Map object `id`'s lift (?) for kind `kind` (0 and 2 raise, 1 and 3
 * lower): drops the models at its height; whether it was done. */
int func_002C2EE0(int id, int param_2, int kind)
{
    u8 *p;
    int ok;

    p = func_0027E5F0(id);
    switch ((u8)kind) {
    case 0:
    case 2:
        ok = 1;
        break;
    case 1:
    case 3:
        ok = 0;
        break;
    default:
        ok = 0;
        break;
    }
    if (ok) {
        if (p == 0) {
            int r;

            if (g_0045D5BC != 0)
                r = func_0027E8C0(id, kind) != 0;
            else
                r = 0;
            return r;
        }
        func_002C2E50(p);
        *(u32 *)(p + 4) = 0;
        return 1;
    } else if (p != 0) {
        func_002C2E50(p);
        func_0027E610(id);
    }
    return 1;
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

/* 0x0032FDD0, 0xE0 bytes, matching. (The byte is read again for the test: volatile.) */
void func_0032FDD0(int param_1, u8 *param_2, u32 *param_3)
{
    int c;

    if (0x85 < (u32)func_00120A40((char *)PS2_PTR(param_1))) {
        *param_2 = 0;
        *param_3 = 0;
    } else {
        func_0032F6C0((char *)(param_2), (char *)PS2_PTR(param_1));
        while (*param_2 != 0) {
            c = *(volatile u8 *)param_2;
            if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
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

typedef struct {
    int state, f4, f8, fC, f10, flag, x, y, w, h, cx, cy, f30, f34, f38;
    short f3C, f3E;
} WIN_T;

/* 0x00374EE0, 0x144 bytes, matching. Opens the message window (0x007B99F0) for `text` at the bottom of the
 * screen (0x18, 0x120, 0x1D0 x 0x52; 20 lower for short texts), its text copied in (under 0x403
 * bytes). */
void func_00374EE0(int text)
{
    u8 buf[1036];
    int n;
    WIN_T *b;

    b = (WIN_T *)g_007B99F0;
    if (*(u32 *)g_007B99F0 != 1) {
        b->state = 1;
        b->f4 = 1;
        b->flag = 1;
        b->f8 = 0;
        b->fC = 5;
        b->f10 = 5;
        b->f3E = 0;
        func_00147160((u8 *)PS2_PTR(text), buf, 0x1A0, 0, &n);
        b->x = 0x18;
        b->y = 0x120;
        b->w = 0x1D0;
        b->h = 0x52;
        if (n < 0x28)
            b->h -= 20.0f;
        b->f30 = 0;
        b->f34 = 0x20;
        b->f38 = 0x20;
        b->cx = b->x + (b->w - b->f34) / 2;
        b->cy = b->y + (b->h - b->f38) / 2;
        if ((u32)func_00120A40(PS2_PTR(text)) < 0x403)
            func_00120928((u8 *)b + 0x40, buf);
    }
}

/* 0x00375030, 0x110 bytes, matching. Opens the message window (0x007B99F0) at (x, y), w x h, with its
 * corner mark centred (?), and lays out `text` for it when it fits (under 0x403 bytes). */
void func_00375030(int x, int y, int w, int h, int flag, int text)
{
    WIN_T *b;

    b = (WIN_T *)g_007B99F0;
    if (*(u32 *)g_007B99F0 != 1) {
        b->state = 1;
        b->f4 = 1;
        b->f8 = 1;
        b->fC = 5;
        b->f10 = 5;
#ifdef SW2E_PC
        b->flag = flag != 0;
#else
        b->flag = (int)(flag != 0 ? (void *)1 : (void *)0);
#endif
        b->y = y;
        b->x = x;
        b->h = h;
        b->f3E = 0;
        b->w = w;
        b->f30 = 0;
        b->f34 = 0x20;
        b->f38 = 0x20;
        b->cx = b->x + (w - b->f34) / 2;
        b->cy = b->y + (b->h - b->f38) / 2;
        if ((u32)func_00120A40(PS2_PTR(text)) < 0x403)
            func_00147160((u8 *)PS2_PTR(text), (u8 *)b + 0x40, w - 0x30, 0, 0);
    }
}

/* 0x00375140, 0x18C bytes, matching. Opens the message window (0x007B99F0) centred on (x, y) around
 * `text` (its size from func_00147160 plus margins), its text copied in (under 0x403 bytes). */
void func_00375140(int x, int y, int flag, int text)
{
    u8 buf[1032];
    int W;
    int H;
    WIN_T *b;

    b = (WIN_T *)g_007B99F0;
    if (*(u32 *)g_007B99F0 != 1) {
        b->state = 1;
        b->f4 = 1;
        b->f8 = 1;
        b->fC = 5;
        b->f10 = 5;
#ifdef SW2E_PC
        b->flag = flag != 0;
#else
        b->flag = (int)(flag != 0 ? (void *)1 : (void *)0);
#endif
        b->f3E = 1;
        func_00147160((u8 *)PS2_PTR(text), buf, 0x1A0, &W, &H);
        W += 0x20;
        H += 0x20;
        b->x = x - W / 2;
        b->y = y - H / 2 - 0x24;
        b->w = W;
        b->f30 = 0;
        b->f34 = 0x20;
        b->h = H + 0x24;
        b->f38 = 0x20;
        b->cx = b->x + (b->w - b->f34) / 2;
        b->cy = b->y + (b->h - b->f38) / 2;
        if ((u32)func_00120A40(PS2_PTR(text)) < 0x403)
            func_00120928((u8 *)b + 0x40, buf);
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

#pragma push
#pragma opt_common_subs off
/* 0x0039BDC0, 0x11C bytes, matching. */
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

/* Whether `f` is a force number (inlined). */
static inline int force_ok_3d(int f)
{
    return f >= 0 && f < func_0030AB90();
}

/* 0x003D18D0, 0x788 bytes, matching. A story event condition (forces of officers 2, 3, 0xD, 0x1B). */
int func_003D18D0(void)
{
    int ev;
    int a, b, c, d;
    int e, f, g, h;

    ev = func_00337A10(0xCE);
    if (func_00329680(0xB) != 0)
        return 0;
    a = func_002F4080(2);
    b = func_002F4080(3);
    c = func_002F4080(0xD);
    d = func_002F4080(0x1B);
    if (!force_ok_3d(a))
        return 0;
    if (!force_ok_3d(b))
        return 0;
    if (!force_ok_3d(c))
        return 0;
    if (!force_ok_3d(d))
        return 0;
    e = func_002F5CC0(2);
    f = func_002F5CC0(3);
    g = func_002F5CC0(0xD);
    h = func_002F5CC0(0x1B);
    if (!force_ok_3d(e))
        return 0;
    if (!force_ok_3d(f))
        return 0;
    if (!force_ok_3d(g))
        return 0;
    if (!force_ok_3d(h))
        return 0;
    if (func_0032EB40(2, 3, 0) == 0) {
        if (func_0032EE10(3) != 0)
            g_0045D820 = 0;
        else
            return 0;
    } else {
        g_0045D820 = 1;
    }
    if (func_003C3040() == 0)
        return 0;
    if (func_003C1850() != 0)
        return 0;
    if (func_00327C00() == 10)
        return 0;
    if ((u32)func_00327C80() < 0x62E)
        return 0;
    if (0x632 < (u32)func_00327C80())
        return 0;
    if (func_00327C70() < 2)
        return 0;
    if (func_00327820() != 2)
        return 0;
    if (func_002F3770(2) < 1000)
        return 0;
    if (func_002F3770(10) < 1000)
        return 0;
    if (func_002F3770(0xC) < 1000)
        return 0;
    if (func_003C0720() == 0) {
        if (func_00327C00() != 8)
            return 0;
        if (func_003C1460(2, a, 1000) < 4)
            return 0;
        if (func_002F3770(3) < 1000)
            return 0;
        if (func_003C1460(2, b, 1000) < 3)
            return 0;
        if (func_003C1460(1, b, 500) < 3)
            return 0;
        if (func_002FB3B0(func_00327D50()) < 2)
            return 0;
        if (b != func_0030AFF0(0xE))
            return 0;
        if (func_0032EE10(0xD) == 0)
            return 0;
        if (c != func_0030AFF0(0x11))
            return 0;
        if (func_0032EE10(0x1B) == 0)
            return 0;
        if (d != func_0030AFF0(7))
            return 0;
        if (func_003C0C60(a, b) == 0)
            return 0;
        if (func_0032EB40(2, 10, 0) == 0)
            return 0;
        return func_0032EB40(2, 0xC, 0) != 0 ? 1 : 0;
    }
    if (func_00327C00() == 8)
        return 0;
    if (func_003C1580(2, a, 1000, 2, 10, 0xC, 3) < 3)
        return 0;
    if (func_002F3770(3) < 1000)
        return 0;
    if (func_003C1200(f, 1000) < 3)
        return 0;
    if (func_003C1330(f, 500) < 3)
        return 0;
    if (a != func_0030AFF0(0xE))
        return 0;
    if (func_002FB3B0(func_00327D50()) < 5)
        return 0;
    if (func_0032EB40(2, 3, 0) == 0)
        return 0;
    if (f == e)
        return 0;
    if (f == g)
        return 0;
    if (f == h)
        return 0;
    if (func_0032EB40(2, 0xD, 0) == 0)
        return 0;
    if (g == e)
        return 0;
    if (g == h)
        return 0;
    if (func_0032EB40(2, 0x1B, 0) == 0)
        return 0;
    if (h == e)
        return 0;
    if (func_0032EB40(2, 10, 0) == 0)
        return 0;
    if (f == func_002F5CC0(10))
        return 0;
    if (func_0032EB40(2, 0xC, 0) == 0)
        return 0;
    if (f == func_002F5CC0(0xC))
        return 0;
    if (func_0032EB40(2, ev, 0) != 0 && f == func_002F5CC0(ev))
        return 0;
    func_003EC130(3);
    return 1;
}

/* 0x003E9460, 0x168 bytes, matching. */
#pragma push
#pragma optimize_for_size on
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
#pragma pop

/* 0x003ED990, 0x238 bytes, matching. */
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
    func_003EA880(0, 1, (int *)(auStack_70), uVar4, 1000, TBL_ARG(g_0041D8C0), 8);
    func_003EA880(0, 2, (int *)(auStack_70), uVar4, 1000, TBL_ARG(g_0041D8C0), 8);
    func_003EA880(0, 3, (int *)(auStack_70), uVar4, 500, TBL_ARG(g_0041D8C0), 8);
    func_003EA880(0, 4, (int *)(auStack_70), uVar4, 500, TBL_ARG(g_0041D8C0), 8);
    func_003EA880(0, 5, (int *)(auStack_70), uVar4, 500, TBL_ARG(g_0041D8C0), 8);
    func_003EA880(0, 6, (int *)(auStack_70), uVar4, 1000, TBL_ARG(g_0041D8C0), 8);
    func_003EA880(0, 7, (int *)(auStack_70), uVar4, 500, TBL_ARG(g_0041D8C0), 8);
    func_0030CF90(1, 0, 0x9F);
    func_0030CF90(1, 1, 0);
    func_003EA850(1, 2, uVar2, 1000, TBL_ARG(g_0041D8E0), 7);
    func_003EA850(1, 3, uVar2, 500, TBL_ARG(g_0041D8E0), 7);
    func_003EA850(1, 4, uVar2, 500, TBL_ARG(g_0041D8E0), 7);
    func_003EA850(1, 5, uVar2, 500, TBL_ARG(g_0041D8E0), 7);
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
