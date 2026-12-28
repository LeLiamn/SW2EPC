/*
 * gen14_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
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
#define SW2E_OWN_PROTO_func_0027F160   /* the original callers here see it this way */
void func_0027F160(int, unsigned char);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0017DEA0   /* the original caller here passes a halfword */
int func_0017DEA0(unsigned short);
#endif
#include "sw2e_mem.h"
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002431F0
int func_002431F0(unsigned char *, unsigned short, int);
#endif
#define func_002434F0 func_002434F0_int   /* (defined below with its u16 result) */
#include "sw2e_protos.h"
#undef func_002434F0
#include "sw2e_asm.h"

#define true 1
#define false 0

extern u16 g_0043D490[];
extern u8 g_0076E700[];
extern u8 g_0045D890[0x14];
extern u8 g_00574DE0[0x10];
extern u8 g_005BA688[0x4];
extern u8 g_005BA6A0[];
extern u8 g_00669DB8[0x4];
extern u8 g_00669F60[];
extern u8 g_006A3A40[0x4];
extern u8 g_006A3A44[0x4];
extern u8 g_006A3A98[0x4];
extern u8 g_006A3AB0[0x4];
extern u8 g_006A3AB2[0x4];
extern u8 g_006A3AB4[0x4];
extern u8 g_006A3AB8[0x4];
extern u8 g_006A3AE8[0x4];
extern u8 g_00730DE0[];
extern u8 g_00730DF8[0x4];
extern u8 g_00730DFC[0x4];
extern u8 g_00730E00[0x4];
extern u8 g_00730E04[0x4];
extern u8 g_00730E14[0x4];
extern u8 g_007325A8[0x10];
extern u8 g_0073C78C[0xD];
extern u8 g_0073C79D[];
extern u8 g_0073C7A0[];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[0x4];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern float g_0045CDA4;   /* (small data) the far value */
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) */

void *func_0014F810();

extern u8 g_00730570[2][0x240];          /* the players' cameras */

/* 0x001D7040, 0xA4 bytes, matching. */
void func_001D7040(u8 *param_1)
{
    u8 *st = g_00730570[g_0045D3E0];
    u8 *a;
    u8 *b;

    a = PS2_LOADP(u8 *, param_1 + 0x10);
    PS2_STOREP(u8 *, param_1 + 0x10, a + 1);
    b = PS2_LOADP(u8 *, param_1 + 0x14);
    PS2_STOREP(u8 *, param_1 + 0x14, b + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(st + 0x210), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *a, *b);
    a = PS2_LOADP(u8 *, param_1 + 0x10);
    PS2_STOREP(u8 *, param_1 + 0x10, a + 1);
    b = PS2_LOADP(u8 *, param_1 + 0x14);
    PS2_STOREP(u8 *, param_1 + 0x14, b + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(st + 0x214), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *a, *b);
}

/* 0x001D70F0, 0x8C bytes, matching. */
void func_001D70F0(u8 *param_1)
{
    u8 auStack_2[2] __attribute__((aligned(2)));
    u8 auStack_4[2] __attribute__((aligned(2)));

    u8 * puVar1;
    u8 * puVar2;
    u32 uVar3;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar3 = func_001D6BD0((u32 *)(auStack_2), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar3;
    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar3 = func_001D6BD0((u32 *)(auStack_4), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar3;
    func_0027F160(auStack_2[0], auStack_4[0]);
}

/* 0x001D7340, 0x58 bytes, matching. */
void func_001D7340(u8 *param_1)
{
    u8 * puVar1;
    u8 * puVar2;
    float uStack_4;
    u32 uVar3;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar3 = func_001D6BD0((u32 *)&uStack_4, (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar3;
    g_0045CDA4 = uStack_4;
}

/* Whether event actor `i` of the current player exists. */
static inline int ev_valid(int i)
{
    u8 *e = g_00730DE0 + g_0045D3E0 * 0x38;

    if (i < *(int *)(e + 0x34))
        return *(int *)PS2_PTR(*(int *)e + i * 4) != 0;
    return 0;
}

/* 0x001DDD80, 0xC4 bytes, matching. */
void func_001DDD80(u8 *param_1)
{
    u8 * puVar1;
    u16 uStack_2;
    u8 * puVar2;
    u32 uVar4;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar4 = func_001D6BD0((u32 *)(&uStack_2), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar4;
    if (ev_valid(uStack_2))
        ((u32 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x24)))[uStack_2] &= ~2;
}

/* Event actor `i`'s part list (by its kind): a count, then the parts (0x10 bytes each). */
static inline u32 *ev_parts(u16 i)
{
    u8 *e = g_00730DE0 + g_0045D3E0 * 0x38;
    u32 k = ((u8 *)PS2_PTR(*(int *)(e + 0x1C)))[i];

    return (u32 *)PS2_PTR(((int *)(e + 0x28))[k] + i * 8);
}

/* Whether part `j` of event actor `i` exists. */
static inline int ev_part_valid(u16 i, u16 j)
{
    u32 *q;

    if (ev_valid(i)) {
        q = ev_parts(i);
        if (j < q[0])
            return *(int *)PS2_PTR(q[1] + j * 0x10) != 0;
    }
    return 0;
}

/* Sets or clears flag 2 of part `j` of event actor `i`. */
static inline void ev_part_flag(u16 i, u16 j, u8 *on)
{
    if (*on != 0)
        ((u8 *)PS2_PTR(ev_parts(i)[1]) + j * 0x10)[0xF] |= 2;
    else
        ((u8 *)PS2_PTR(ev_parts(i)[1]) + j * 0x10)[0xF] &= ~2;
}

/* 0x001DDE50, 0x22C bytes, matching. */
void func_001DDE50(u8 *param_1)
{
    u8 * puVar1;
    u8 * puVar2;
    u16 i;
    u16 j;
    u16 c;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(&i), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(&j), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(&c), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    if (!ev_valid(i) || !ev_part_valid(i, j))
        return;
    ev_part_flag(i, j, (u8 *)&c);
}

/* 0x001DE080, 0x1CC bytes, matching. */
void func_001DE080(u8 *param_1)
{
    u8 * puVar1;
    u8 * puVar2;
    u16 i;
    u16 a;
    u16 b;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(&i), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(&a), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(&b), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    if (ev_valid(i)) {
        if ((a != 0) ^ 1)
            ((u32 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x24)))[i] |= 4;
        else
            ((u32 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x24)))[i] &= ~4;
        if (b)
            ((u32 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x24)))[i] |= 8;
        else
            ((u32 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x24)))[i] &= ~8;
    }
}

/* 0x001DE250, 0x10C bytes, matching. */
void func_001DE250(u8 *param_1)
{
    int bVar3;
    u8 * puVar1;
    u8 * puVar2;
    u16 uStack_2;
    u16 uStack_4;
    u32 uVar4;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar4 = func_001D6BD0((u32 *)(&uStack_2), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar4;
    if (ev_valid(uStack_2)) {
        bVar3 = ((u16 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x18)))[uStack_2] == 0x3C;
    }
    else {
        bVar3 = false;
    }
    if (bVar3) {
        puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
        *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
        puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
        *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
        uVar4 = func_001D6BD0((u32 *)(&uStack_4), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
        *(u32 *)(param_1 + 0xC) = uVar4;
        func_001DBBC0((int)uStack_2, uStack_4);
    }
}

/* 0x001DE360, 0x108 bytes, matching. */
void func_001DE360(u8 *param_1)
{
    int bVar3;
    u8 * e;
    u8 * puVar1;
    u8 * puVar2;
    u16 uStack_2;
    u16 uStack_4;
    u32 uVar4;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar4 = func_001D6BD0((u32 *)(&uStack_2), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar4;
    if (ev_valid(uStack_2)) {
        puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
        *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
        puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
        *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
        uVar4 = func_001D6BD0((u32 *)(&uStack_4), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
        *(u32 *)(param_1 + 0xC) = uVar4;
        ((u16 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x20)))[uStack_2] = uStack_4;
    }
}

/* 0x001DE8B0, 0xD0 bytes, matching. */
void func_001DE8B0(u8 *param_1)
{
    u8 * puVar1;
    u8 * puVar2;
    u16 uStack_2;
    u32 uVar4;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar4 = func_001D6BD0((u32 *)(&uStack_2), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar4;
    if (ev_valid(uStack_2))
        ((u16 *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38 + 0x20)))[uStack_2] = g_0073C7A0[g_0073C79D[0]];
}

/* 0x001DEC30, 0x68 bytes, matching. */
void func_001DEC30(u8 *param_1)
{
    u8 * e;
    u8 * puVar1;
    u8 * puVar2;
    u16 uStack_2;
    u32 uVar3;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar3 = func_001D6BD0((u32 *)(&uStack_2), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar3;
    e = func_001DBCA0(uStack_2);
    if (e != 0) {
        e[0xE] = 0;
        e[0xF] = 0;
    }
}

/* 0x001DF9C0, 0xB0 bytes, matching. */
void func_001DF9C0(u8 *param_1)
{
    u16 uStack_2;
    u16 auStack_4;
    u8 * puVar1;
    u8 * puVar2;
    u32 uVar3;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar3 = func_001D6BD0((u32 *)(&uStack_2), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar3;
    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar3 = func_001D6BD0((u32 *)(&auStack_4), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar3;
    *(u8 *)PS2_PTR(*(int *)(g_00730DE0 + 0x1C + g_0045D3E0 * 0x38) + uStack_2) = auStack_4;
}

/* 0x001DFC20, 0x108 bytes, matching. */
void func_001DFC20(u8 *param_1)
{
    char f[2];
    u16 i;
    u8 * puVar1;
    u8 * puVar2;
    u32 uVar5;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar5 = func_001D6BD0((u32 *)(&i), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar5;
    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    uVar5 = func_001D6BD0((u32 *)(f), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
    *(u32 *)(param_1 + 0xC) = uVar5;
    if (ev_valid(i)) {
        u8 *o = (u8 *)PS2_PTR(((int *)PS2_PTR(*(int *)(g_00730DE0 + g_0045D3E0 * 0x38)))[i]);

        ((struct { signed char a : 2; signed char b : 1; } *)(o + 0x20C))->b = f[0];
    }
}

extern u8 g_0073C484[];                  /* the model files (0xB6 slots) */
typedef struct {
    int head[4];             /* +0x00 */
    int force_draw;          /* +0x10 */
    int previous;            /* +0x14 */
    int current;             /* +0x18 */
    int unknown_1c;          /* +0x1C */
    int requested;           /* +0x20 */
    int rest[9];             /* +0x24 */
} SceneMgrView;             /* the scene manager (main.c) */
extern SceneMgrView g_0045D880;

/* 0x0020E5C0, 0x180 bytes, matching. */
void func_0020E5C0(int param_1, int param_2, int param_3)
{
    u32 *l = (u32 *)PS2_PTR(*(ps2ptr *)(g_0073C484 + param_2 * 4));

    if (l == 0 || param_3 < *l) {
        *(u32 *)(g_0073C78C) = param_2;
        *(u8 *)(g_0073C78C + 0xC) = (u8)param_3;
        if (param_1 != 0) {
            if (func_0020E0D0(param_2, param_3) != 0) {
                *(u32 *)(g_00669F60) = (int)(*(u32 *)(g_00669F60) | 0x10000000) | 0x100000;
                if (func_0020E140() != 0 || func_0020E170() != 0)
                    g_0045D880.force_draw = 1;
                if (g_0045D880.unknown_1c >= 0x18 && g_0045D880.requested >= 0x18)
                    g_0045D880.unknown_1c = 7;
                if (g_0045D880.requested < 0x18 && g_0045D880.current != g_0045D880.requested) {
                    g_0045D880.previous = g_0045D880.current;
                    g_0045D880.current = g_0045D880.requested;
                    g_0045D880.unknown_1c = 0x18;
                } else {
                    g_0045D880.previous = g_0045D880.current;
                    g_0045D880.current = g_0045D880.unknown_1c;
                    g_0045D880.unknown_1c = g_0045D880.requested;
                }
            } else {
                *(u32 *)(g_00669F60) = (int)(*(u32 *)(g_00669F60) | 0x10000000) | 0x80000;
                func_001D68E0();
            }
        }
    }
}

/* The motion state of a unit (+0x1E0): the motion's record, the guard gauge, flags. */
typedef struct {
    u8 pad_00[0x20];
    u8 place[0x10];          /* +0x20 (unit +0x200) */
    ps2ptr motion;           /* +0x30 MotionRecord * */
    u8 pad_34[0xC];
    int guard;               /* +0x40 */
    int timer;               /* +0x44 */
    float limit;             /* +0x48 */
    u8 pad_4c[0x50];
    signed char f9c_0 : 1, f9c_1 : 1, f9c_2 : 6;     /* +0x9C */
} MotionPart;
/* A motion's record. */
typedef struct {
    u16 id;
    u8 pad_02[0x12];
    int attack;              /* +0x14 */
    u32 flags;               /* +0x18 */
} MotionRecord;
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 5; } SBits8_2434F0;
#define SFLAG(u, o) ((SBits8_2434F0 *)((u) + (o)))
#define MOTION(u) ((MotionRecord *)PS2_PTR(*(ps2ptr *)((u) + 0x210)))
#define INPUT(u) (*(u32 *)((u) + 0x13C))
#define RANDOM_3() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 16 & 0xFFFF) % 3)

/* Whether motion `m` is one of the walking ones (0x15, 0xA-0xD). */
static inline int motion_walks(u16 m)
{
    if (m == 0x15 || (u32)(m - 0xA) < 4)
        return 1;
    return 0;
}

/* 0x002434F0, 0x760 bytes, matching. The next motion of unit `u` from its motion's record, its input
 * flags (+0x13C: bits 26-29 = the four directions) and its target (+0x28C). */
u16 func_002434F0(u8 *u)
{
    u8 *target;
    MotionPart *part;
    MotionRecord *rec;
    u16 next;
    u32 k;
    int differs;

    part = (MotionPart *)(u + 0x1E0);
    rec = MOTION(u);
    next = rec->id;
    target = (u8 *)PS2_PTR(*(ps2ptr *)(u + 0x28C));
    if (target != 0) {
        if ((MOTION(target)->flags & 0x800) || MOTION(target)->id == 0x60)
            return next;
    }
    if (target != 0 && target[0x14E] < 2
        && !(*(u32 *)(g_0076E700 + u[0x14E] * 4) & 0x80000)) {
        if (func_00240DB0(PS2_ADDR(u)) != 0)
            func_00253300(0x13, u);
    }
    if (target != 0) {
        if (SFLAG(target, 0x19C)->f1 && (INPUT(u) & 0x20000)) {
            return (rec->flags & 0x40020) ? next : (u16)0x1C;
        }
        if (MOTION(target)->id == 0x6E) {
            u32 f = rec->flags;

            if (!(f & 0x20)) {
                if (f & 0x80)
                    return 8;
                if (f & 0x100)
                    return 0;
            }
            return next;
        }
    }
    if (!motion_walks(next) && (rec->flags & 2) && (INPUT(u) & 0x80000)) {
        if (next == 7 || next == 0x13 || next == 0x1C)
            next = 8;
        else
            next = 0x15;
    }
    if ((INPUT(u) & 2) && (target == 0 || MOTION(target)->attack == 0)
        && (rec->flags & 4) && !(rec->flags & 0x20)) {
        if (rec->flags & 8) {
            if (part->guard > 0) {
                v4_copy(part->place, u + 0x70);
                next = 0xF;
                part->f9c_1 = 1;
                part->timer = 0;
                part->limit = 20.0f;
            } else {
                next = 0x14;
            }
        } else {
            next = 0x14;
        }
    }
    if (target != 0) {
        if ((u32)(MOTION(target)->id - 0x55) < 2) {
            differs = 0;
            for (k = 0; k < 3; k++) {
                if (next != g_0043D490[k])
                    differs = 1;
            }
            if (!differs)
                next = g_0043D490[RANDOM_3()];
        }
        if (target[0x14E] >= 2 && (INPUT(u) & 0x1000000) && !SFLAG(u, 0x19E)->f2) {
            if (INPUT(u) & 0x8000)
                next = func_002431F0(u, next, -0x41);
            if (INPUT(u) & 1)
                next = func_002431F0(u, next, 0x41);
        }
    }
    if (next != ((MotionRecord *)PS2_PTR(part->motion))->id)
        return next;
    switch (((MotionRecord *)PS2_PTR(part->motion))->id) {
    case 0:
    case 1:
    case 2:
        if (INPUT(u) & 0x4000000)
            next = 3;
        else if (INPUT(u) & 0x8000000)
            next = 4;
        else if (INPUT(u) & 0x10000000)
            next = 5;
        else if (INPUT(u) & 0x20000000)
            next = 6;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if (!(INPUT(u) & 0x4000000) && !(INPUT(u) & 0x8000000) && !(INPUT(u) & 0x10000000)
            && !(INPUT(u) & 0x20000000))
            next = g_0043D490[RANDOM_3()];
        break;
    case 7:
    case 0x13:
    case 0x1C:
        if (!(INPUT(u) & 0x4000000) && !(INPUT(u) & 0x8000000) && !(INPUT(u) & 0x10000000)
            && !(INPUT(u) & 0x20000000))
            next = 8;
        else if (((MotionRecord *)PS2_PTR(part->motion))->id == 0x1C && target != 0
                 && !SFLAG(target, 0x19C)->f1)
            next = 0x13;
        break;
    case 0xF:
        if (!(INPUT(u) & 0x10000))
            next = 0x10;
        break;
    case 0x12:
        if (!(INPUT(u) & 0x4000000) && !(INPUT(u) & 0x8000000) && !(INPUT(u) & 0x10000000)
            && !(INPUT(u) & 0x20000000))
            next = 9;
        break;
    case 0x15:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
        if (INPUT(u) & 0x4000000)
            next = 0xA;
        else if (INPUT(u) & 0x8000000)
            next = 0xB;
        else if (INPUT(u) & 0x10000000)
            next = 0xC;
        else if (INPUT(u) & 0x20000000)
            next = 0xD;
        else
            next = 0x15;
        if (!(INPUT(u) & 0x80000))
            next = g_0043D490[RANDOM_3()];
        break;
    }
    return next;
}

extern u8 g_00693970[];                  /* the game state */

/* The record 0x007325A8 filled below. */
typedef struct {
    u16 w[7];
    u8 b14;
    u8 b15;
} Rec263180;

/* 0x00263180, 0xF4 bytes, matching. */
void func_00263180(int param_1)
{
    Rec263180 *r = (Rec263180 *)g_007325A8;
    u8 *b = g_00693970 + param_1 * 0xC0 + 0x100C0;
    u16 *s;

    if ((*(u32 *)(b + 0xB8) & 2) == 0 && (*(u32 *)(b + 0xB8) & 0x80) != 0
        && (*(u32 *)(PS2_LOADP(u8 *, b + 0x10) + 0x80) & 0x800) != 0) {
        r->w[0] = 0x96;
        s = PS2_LOADP(u16 *, b + 0x68);
        r->w[1] = (u16)((*(int *)(b + 0x68) - *(int *)g_005BA6A0) / 0x2C);
        r->w[2] = *(short *)(b + 0x82);
        r->w[3] = *(short *)(b + 0x84);
        r->w[4] = *(short *)(b + 0x80);
        r->w[6] = s[1];
        r->w[5] = s[0];
        r->b14 = *(PS2_LOADP(u8 *, b + 0x10) + 0x79);
        r->b15 = (u8)*(u32 *)(PS2_LOADP(u8 *, b + 0x14) + 0x118);
        if (r->w[1] >= 0x239 && r->w[1] < 0x23C)
            r->b15 = 0x23;
    }
}

extern struct { u32 common; u32 more[3]; } g_005BA688_s;
extern u8 g_005B50C8_t[];
extern u8 g_005B5078_t[];
extern u32 g_00669DB8_w[];

/* The action table row a unit's current motion points at. */
static inline u8 *motion_row(u8 *unit, u32 id)
{
    u8 *set = (u8 *)PS2_PTR(*(ps2ptr *)(unit + 0x110));
    u8 *entry = (u8 *)PS2_PTR(*(ps2ptr *)(set + 8)) + id * 0x20;

    if (*(u32 *)(entry + 0x1C) & 0x40000000)
        return (u8 *)PS2_PTR(g_005BA688_s.common) + *(u16 *)(entry + 2) * 0x20;
    if (*(u32 *)(entry + 0x1C) & 0x80000000)
        return (u8 *)PS2_PTR(*(ps2ptr *)(g_005B50C8_t + set[0x1C] * 0xD0)) + *(u16 *)(entry + 2) * 0x20;
    return (u8 *)PS2_PTR(*(ps2ptr *)(g_005B5078_t + set[0x1C] * 0xD0)) + *(u16 *)(entry + 2) * 0x20;
}

/* 0x00271610, 0x254 bytes, matching. */
int func_00271610(float param_1, u8 *param_2)
{
    u16 *act = (u16 *)PS2_PTR(*(ps2ptr *)(param_2 + 0x210));
    u8 *rec = (u8 *)PS2_PTR(*(ps2ptr *)(act + 10));
    u8 *officer = g_00693970 + *(short *)(param_2 + 0x178) * 0xC0 + 0x100C0;
    float t = *(float *)(param_2 + 0x21C);

    if (((*(u32 *)(act + 12) & 0x400000) || (u32)(*act - 0xD4) < 2) && *(short *)(officer + 0x88) <= 0) {
        if ((u32)(*act - 0xD4) < 2) {
#ifdef SW2E_PC
            /* PC guard: no target record (0); the PS2 reads low RAM at 0x22 here. */
            if (rec != 0)
#endif
            if ((float)*(short *)(rec + 0x22) >= t && !(t + param_1 <= (float)*(short *)(rec + 0x22)))
                return 1;
        } else if (rec != 0) {
            int n;

            if (rec != 0 && (*(u32 *)(rec + 0x28) & 0x800000))
                n = rec[6];
            else
                n = *(int *)((u8 *)PS2_PTR(*(ps2ptr *)motion_row(param_2, *act)) + 8) - 1;
            if ((float)n - 1.0f <= t)
                return 1;
        } else {
            return g_00669DB8_w[0] != 4;
        }
    }
    if (*act == 0xD5
#ifdef SW2E_PC
        && rec != 0
#endif
        && (float)*(short *)(rec + 0x22) >= t && !(t + param_1 <= (float)*(short *)(rec + 0x22))
        && (*(short *)(officer + 0x88) <= 0 || (*(u32 *)(param_2 + 0x13C) & 0x20000) == 0))
        return 1;
    return 0;
}

/* Unit flag bytes as the original tests them (signed one-bit fields, LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} SBits8_271870;
#define UBIT_271870(u, o) (*(SBits8_271870 *)((u) + (o)))

/* 0x00271870, 0x19C bytes, matching. Per frame, for each live unit (+0x198 bit 1): during actions
 * 0x13-0x19 a unit of level 2 or more (+0x14E) gets func_001523C0; otherwise an officer that is
 * not stunned (+0x82) with less than 60 frames (+0x118) either gets func_001523C0 (action
 * without flags 0x8000060, unit flag 4 of +0x19C set) or, for an action with flag 0x20 and
 * not 0x800, func_001CCFA0 with flag 2 of +0x19C set, 3 cleared and timers 0x20 (a level 0/1
 * unit also sets settings flag 0x20000000). */
void func_00271870(void)
{
    u8 *u;
    int i;

    for (i = 0, u = g_00574DE0; i < 0x8F; i++, u += 0x630) {
        if (UBIT_271870(u, 0x198).f1) {
            u8 *o = g_00693970 + *(short *)(u + 0x178) * 0xC0 + 0x100C0;
            u16 *a = (u16 *)PS2_PTR(*(ps2ptr *)(u + 0x210));

            if ((u32)(a[0] - 0x13) < 7) {
                if (u[0x14E] >= 2)
                    func_001523C0(u);
            } else if (*(short *)(o + 0x82) == 0 && *(int *)(u + 0x118) < 0x3C) {
                u32 f = *(u32 *)(a + 0xC);

                if ((f & 0x8000060) == 0 && UBIT_271870(u, 0x19C).f5) {
                    func_001523C0(u);
                } else if ((f & 0x20) != 0 && (f & 0x800) == 0) {
                    func_001CCFA0(u);
                    UBIT_271870(u, 0x19C).f2 = 1;
                    UBIT_271870(u, 0x19C).f3 = 0;
                    *(u16 *)(u + 0x12C) = 0x20;
                    *(u16 *)(u + 0x12E) = 0x20;
                    if (u[0x14E] < 2)
                        *(u32 *)g_00669F60 |= 0x20000000;
                }
            }
        }
    }
}

/* 0x00272A70, 0xF0 bytes, matching. */
void func_00272A70(u8 *param_1)
{
    u8 * puVar1;
    u8 * puVar2;
    u16 t;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x10)));
    *(ps2ptr *)(param_1 + 0x10) = PS2_ADDR(puVar1 + 1);
    puVar2 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0x14)));
    *(ps2ptr *)(param_1 + 0x14) = PS2_ADDR(puVar2 + 1);
    *(u32 *)(param_1 + 0xC) = func_001D6BD0((u32 *)(&t), (u32 *)PS2_PTR(*(u32 *)(param_1 + 0xC)), *puVar1, *puVar2);
#ifdef SW2E_PC
    func_0017DEA0((u16)(u32)(50.0f * t / 60.0f));
#else
    func_0017DEA0(50.0f * t / 60.0f);
#endif
}

/* 0x002D7FF0, 0x38 bytes, matching. */
void func_002D7FF0(u8 *param_1)
{
    u32 uVar2;
    u8 * puVar1;

    puVar1 = ((u8 *)PS2_PTR(*(ps2ptr *)(param_1 + 0xC)));
    uVar2 = 0;
    do {
        uVar2 = uVar2 + 1;
        *puVar1 = 0;
        puVar1 = puVar1 + 1;
    } while (uVar2 < 0x97000);
    *(u32 *)PS2_PTR((*(int *)(param_1 + 0xC) + 0xC)) = 0;
}
