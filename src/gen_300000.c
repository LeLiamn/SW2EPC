/*
 * gen_300000.c - small functions between 0x00300000 and 0x00380000, generated from Ghidra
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

#include "sw2e_mem.h"
#ifndef SW2E_PC
#define func_002F31F0 func_002F31F0_u8   /* the original callers here do not mask its byte result */
#define func_0032E790 func_0032E790_short   /* the original callers here do not sign-extend its result */
#define func_002F57F0 func_002F57F0_u8   /* func_00327190 passes its int unmasked once */
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_002F31F0
unsigned int func_002F31F0(unsigned int);
#undef func_0032E790
int func_0032E790(void);
#undef func_002F57F0
int func_002F57F0(int);
#endif

#ifndef SW2E_PC
extern u8 g_007B9990[];   /* default record of func_00375C20 */
#endif
extern u8 g_007B4E60[0x18];
extern u8 g_007B9A30[0x18];
#define true 1
#define false 0

extern u8 g_00428348[0x4];
extern const u8 g_00426620[];
extern u8 g_00428B79[0x15];
extern u8 g_0045D898[0x4];
extern u8 g_0050074C[0x1A];
extern u8 g_00669DB2[];
extern u8 g_006935DC[];
extern u8 g_007B5A40[0x8];
extern u8 g_007B5900[];
/* Seven int [N][4] tables (func_00373DF0). */
extern u8 g_00458F80[];
extern u8 g_00458FE0[];
extern u8 g_00459040[];
extern u8 g_004590C0[];
extern u8 g_00459120[];
extern u8 g_004591A0[];
extern u8 g_00459200[];
extern char g_00447A20[];   /* "emp_ev_still.c" (the allocation's source name) */
extern u8 g_007B5E20[0x30];
extern u8 g_007B9890[0xF3];
extern u8 g_007B98A8[];
extern u8 g_007B98B0[0xD2];
extern u8 g_007B99F0[0x40];
extern u8 g_007B99F4[0x3A];
extern int g_0045CFEC;   /* (small data) */
extern int g_0045D6D0;   /* (small data) */
extern int g_0045D6DC;   /* (small data) */
extern int g_0045D6E0;   /* (small data) */
extern int g_0045D6E8;   /* (small data) */
extern int g_0045D6F0;   /* (small data) */
extern int g_0045D6F8;   /* (small data) */
extern int g_0045D7C0;   /* (small data) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

int func_0011ED38();
int func_001204B0();
int func_002F7D90();

/* 0x0031F480, 0x29C bytes, matching. */
void func_0031F480(void)
{
    u8 *m;
    int n;
    int pressed;
    int held;
    int r;

    m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    n = ((int *)(m + 0x1E0))[*(int *)(m + 0x210)];
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        held = (u16)*(u16 *)(g_0050074C + 0x2);
    else
        held = 0;
    held = (u16)held;
    if ((pressed & 0x40) != 0) {
        n = func_0031D690(m);
        r = func_00327D50();
        if (func_00314030(n, r) != 0) {
            *(u32 *)(m + 0x21C) = *(u32 *)(m + 0x214);
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)((u8 *)PS2_PTR(*(int *)(m + 0x230)) + 4) = n;
            *(u32 *)(m + 0x22C) = 1;
            *(u32 *)(m + 0x224) = func_00313D10(*(u32 *)((u8 *)PS2_PTR(*(int *)(m + 0x230)) + 4));
            func_0031DF40(2);
        }
        else {
            func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    }
    else if ((pressed & 0x10) != 0) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(u32 *)(m + 0x218) = 0xFFFFFFFF;
        *(u32 *)(m + 0x214) = 0;
        func_0031DAB0();
        func_0031DF40(0);
        func_003890C0(0);
    }
    else if ((held & 0x4000) != 0) {
        if (*(int *)(m + 0x214) == n - 1) {
            if ((pressed & 0x4000) != 0 && *(int *)(m + 0x214) != 0) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(u32 *)(m + 0x214) = 0;
            }
        }
        else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(m + 0x214) = *(int *)(m + 0x214) + 1;
        }
    }
    else if ((held & 0x1000) != 0) {
        if (*(int *)(m + 0x214) == 0) {
            if ((pressed & 0x1000) != 0 && *(int *)(m + 0x214) != n - 1) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(m + 0x214) = n - 1;
            }
        }
        else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(m + 0x214) = *(int *)(m + 0x214) - 1;
        }
    }
}

/* 0x0031F720, 0x18C bytes, matching. */
void func_0031F720(void)
{
    u8 *m;
    u8 *s;
    int r;
    u32 v;

    m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    s = (u8 *)PS2_PTR(*(int *)(m + 0x230));
    if (func_0032E790() == 0) {
        if (func_0031EBC0() != 0) {
            *(u32 *)(s + 8) = 0x19F;
            func_0031DF40(7);
        } else if (*(int *)(m + 0x228) == -1) {
            *(u32 *)(m + 0x228) = 0x19F;
            func_0031DF40(2);
        } else {
            *(u32 *)(s + 8) = 0x19F;
            func_0031DF40(7);
        }
    }
    r = func_0032D9C0();
    if (r == 1) {
        v = func_0032E760();
        if (func_0031EBC0() != 0) {
            *(u32 *)(s + 8) = v;
            func_0031DF40(7);
        } else if (*(int *)(m + 0x228) == -1) {
            *(u32 *)(m + 0x228) = v;
            func_0031DF40(2);
        } else {
            *(u32 *)(s + 8) = v;
            func_0031DF40(7);
        }
    } else if (r == 0) {
        if (func_0031EBC0() != 0) {
            *(u32 *)(m + 0x214) = 0;
            *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(1);
        } else if (*(int *)(m + 0x228) == -1) {
            *(u32 *)(m + 0x214) = 0;
            *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(1);
        } else {
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(2);
        }
    }
}

/* 0x0031F8B0, 0x150 bytes, matching. */
void func_0031F8B0(void)
{
    u8 *m;
    u8 *s;
    int r;
    u32 v;
    int id;

    m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    s = (u8 *)PS2_PTR(*(int *)(m + 0x230));
    r = func_00374250();
    if (r == 1) {
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00373F60();
        id = func_00374E00();
        if (func_0031EBC0() != 0) {
            *(u32 *)(s + 8) = func_0030AFF0(id);
            func_0031DF40(7);
        } else if (*(int *)(m + 0x228) == -1) {
            *(u32 *)(m + 0x228) = func_0030AFF0(id);
            func_0031DF40(2);
        } else {
            *(u32 *)(s + 8) = func_0030AFF0(id);
            func_0031DF40(7);
        }
    } else if (r == 0) {
        if (func_0031EBC0() != 0) {
            *(u32 *)(m + 0x214) = 0;
            *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(1);
        } else if (*(int *)(m + 0x228) == -1) {
            *(u32 *)(m + 0x214) = 0;
            *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(1);
        } else {
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(2);
        }
    }
}

/* 0x0031FA00, 0x138 bytes, matching. */
void func_0031FA00(void)
{
    u8 *m;
    u8 *s;
    int r;
    u32 v;

    m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    s = (u8 *)PS2_PTR(*(int *)(m + 0x230));
    r = func_00374250();
    if (r == 1) {
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00373F60();
        v = func_00374E00();
        if (func_0031EBC0() != 0) {
            *(u32 *)(s + 8) = v;
            func_0031DF40(7);
        } else if (*(int *)(m + 0x228) == -1) {
            *(u32 *)(m + 0x228) = v;
            func_0031DF40(2);
        } else {
            *(u32 *)(s + 8) = v;
            func_0031DF40(7);
        }
    } else if (r == 0) {
        if (func_0031EBC0() != 0) {
            *(u32 *)(m + 0x214) = 0;
            *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(1);
        } else if (*(int *)(m + 0x228) == -1) {
            *(u32 *)(m + 0x214) = 0;
            *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(1);
        } else {
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(2);
        }
    }
}

/* 0x0031FB40, 0x290 bytes, matching. The list window at 0x7B5900: +0x140 count, +0x144 cursor. */
void func_0031FB40(void)
{
    u8 *m;
    u8 *s;
    u8 *w;
    int pressed;
    int held;

    m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    s = (u8 *)PS2_PTR(*(int *)(m + 0x230));
    w = g_007B5900;
    if (func_003DC2D0(0xD) == 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
            held = (u16)*(u16 *)(g_0050074C + 0x2);
        else
            held = 0;
        held = (u16)held;
        if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
            pressed = (u16)*(u16 *)g_0050074C;
        else
            pressed = 0;
        pressed = (u16)pressed;
        if ((pressed & 0x40) != 0) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(s + 8) = *(int *)(w + 0x144);
            func_0031DF40(7);
        }
        else if ((pressed & 0x10) != 0) {
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(u32 *)(m + 0x214) = 0;
            *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
            *(u32 *)(m + 0x228) = 0xFFFFFFFF;
            func_0031DF40(1);
        }
        else if ((held & 0x1000) != 0) {
            if (*(int *)(w + 0x144) == 0) {
                if (*(int *)(w + 0x140) > 0 && (pressed & 0x1000) != 0) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(int *)(w + 0x144) = (*(int *)(w + 0x144) + (*(int *)(w + 0x140) - 1)) % *(int *)(w + 0x140);
                }
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(w + 0x144) = (*(int *)(w + 0x144) + (*(int *)(w + 0x140) - 1)) % *(int *)(w + 0x140);
            }
        }
        else if ((held & 0x4000) != 0) {
            if (*(int *)(w + 0x144) == *(int *)(w + 0x140) - 1) {
                if (*(int *)(w + 0x140) > 0 && (pressed & 0x4000) != 0) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(int *)(w + 0x144) = (*(int *)(w + 0x144) + 1) % *(int *)(w + 0x140);
                }
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(w + 0x144) = (*(int *)(w + 0x144) + 1) % *(int *)(w + 0x140);
            }
        }
    }
}

/* 0x0031FDD0, 0x144 bytes, matching. */
void func_0031FDD0(int param_1)
{
    int bVar2;
    int iVar1;
    int iVar3;
    int iVar4;
    int lVar5;

    iVar3 = PS2_ADDR(func_002FC2C0());
    iVar1 = *(int *)PS2_PTR((iVar3 + 0x694));
    *(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x230)) + 0xC)) = *(u32 *)PS2_PTR((iVar1 + 0x228));
    func_0031BD90((void *)PS2_PTR(*(u32 *)PS2_PTR((iVar1 + 0x230))), 0);
    iVar4 = func_003280E0();
    func_003280C0(iVar4 + -1);
    func_0039F960();
    *(u32 *)PS2_PTR((iVar1 + 0x218)) = 0xFFFFFFFF;
    bVar2 = false;
    *(u32 *)PS2_PTR((iVar1 + 0x210)) = 0;
    *(u32 *)PS2_PTR((iVar1 + 0x214)) = 0;
    *(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x230)) + 4)) = 100;
    *(u32 *)PS2_PTR((iVar1 + 0x22C)) = 0;
    if (param_1 == 1) {
        lVar5 = func_00328570();
        if (lVar5 == 4) {
            bVar2 = true;
            func_00328360(0x59);
        }
    }
    else if ((param_1 == 2) && (lVar5 = func_00328970(), lVar5 == 4)) {
        bVar2 = true;
        func_00328670(0x5A);
    }
    *(u32 *)PS2_PTR((iVar3 + 0x6C4)) = 1;
    func_002FC560();
    if (bVar2) {
        if (param_1 == 1) {
            func_003283D0(0x59);
        }
        else if (param_1 == 2) {
            func_003286E0(0x5A);
        }
    }
    func_0031DF40(8);
}

/* 0x0031FF20, 0x54 bytes, matching. */
void func_0031FF20(void)
{
    u32 * puVar1;

    puVar1 = (u32 *)func_002FC2C0();
    if (puVar1[0x1B1] == 1) {
        func_00376100(4, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF);
        puVar1[0x1B1] = 0;
    }
    func_0031DF40(0);
    *puVar1 = 0;
}

/* 0x0031FF80, 0xD8 bytes, matching. */
int func_0031FF80(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    switch(*(u32 *)PS2_PTR((*(int *)PS2_PTR((iVar1 + 0x694)) + 0x220))) {
    case 0:
        func_0031EB20();
        break;
    case 1:
        func_0031F480();
        break;
    case 2:
        func_0031ECE0();
        break;
    case 3:
        func_0031F720();
        break;
    case 4:
        func_0031F8B0();
        break;
    case 5:
        func_0031FA00();
        break;
    case 6:
        func_0031FB40();
        break;
    case 7:
        func_0031FDD0(0);
        break;
    case 8:
        func_0031FF20();
    }
    return 5;
}

/* 0x00320450, 0x2A0 bytes, matching. */
void func_00320450(void)
{
    u8 *m;
    int n;
    int pressed;
    int held;

    m = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x694));
    n = ((int *)(m + 0x1E0))[*(int *)(m + 0x210)];
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        held = (u16)*(u16 *)(g_0050074C + 0x2);
    else
        held = 0;
    held = (u16)held;
    if ((pressed & 0x40) != 0) {
        n = func_0031D690(m);
        if (func_003200B0(n) != 0) {
            *(u32 *)(m + 0x21C) = *(u32 *)(m + 0x214);
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)((u8 *)PS2_PTR(*(int *)(m + 0x230)) + 4) = n;
            *(u32 *)(m + 0x22C) = 1;
            *(u32 *)(m + 0x224) = func_00313D10(*(u32 *)((u8 *)PS2_PTR(*(int *)(m + 0x230)) + 4));
            func_0031DF40(7);
        }
        else {
            func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    }
    else if ((pressed & 0x10) != 0) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(u32 *)(m + 0x218) = 0xFFFFFFFF;
        *(u32 *)(m + 0x214) = 0;
        *(int *)(m + 0x210) = *(int *)(m + 0x210) - 7;
        func_0031DB50();
        func_0031DF40(0);
        func_003890C0(0);
    }
    else if ((held & 0x4000) != 0) {
        if (*(int *)(m + 0x214) == n - 1) {
            if ((pressed & 0x4000) != 0 && *(int *)(m + 0x214) != 0) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(u32 *)(m + 0x214) = 0;
            }
        }
        else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(m + 0x214) = *(int *)(m + 0x214) + 1;
        }
    }
    else if ((held & 0x1000) != 0) {
        if (*(int *)(m + 0x214) == 0) {
            if ((pressed & 0x1000) != 0 && *(int *)(m + 0x214) != n - 1) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(m + 0x214) = n - 1;
            }
        }
        else {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(m + 0x214) = *(int *)(m + 0x214) - 1;
        }
    }
}

/* 0x00320B50, 0x2E4 bytes, matching. */
void func_00320B50(void)
{
    u32 *g;
    u8 *m;
    int n;
    int pressed;
    int held;
    int r;

    g = (u32 *)func_002FC2C0();
    m = (u8 *)PS2_PTR(g[0x1A5]);
    n = ((int *)(m + 0x1E0))[*(int *)(m + 0x210)];
    if (func_003DC2D0(0x10) == 0 && func_003DC2D0(0x11) == 0)
        ;
    else
        return;
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        held = (u16)*(u16 *)(g_0050074C + 0x2);
    else
        held = 0;
    held = (u16)held;
    if ((pressed & 0x40) != 0) {
        n = func_0031D690(m);
        r = func_00327D50();
        if (func_00314030(n, r) != 0) {
            *(u32 *)(m + 0x21C) = *(u32 *)(m + 0x214);
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)((u8 *)PS2_PTR(*(int *)(m + 0x230)) + 4) = n;
            *(u32 *)(m + 0x22C) = 1;
            *(u32 *)(m + 0x224) = func_00313D10(*(u32 *)((u8 *)PS2_PTR(*(int *)(m + 0x230)) + 4));
            func_0031DF40(7);
        }
        else {
            func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if ((pressed & 0x10) != 0) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(u32 *)(m + 0x21C) = 0xFFFFFFFF;
        *(u32 *)(m + 0x218) = 0xFFFFFFFF;
        *(u32 *)(m + 0x214) = 0;
        *(int *)(m + 0x210) = *(int *)(m + 0x210) - 7;
        func_0031D830(m);
        func_0031DF40(0);
        func_002FC560();
        *g = 0;
        *(u32 *)(m + 0x210) = 0;
    }
    else if (n >= 2) {
        if ((held & 0x4000) != 0) {
            if (*(int *)(m + 0x214) == n - 1) {
                if ((pressed & 0x4000) != 0) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(u32 *)(m + 0x214) = 0;
                }
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(m + 0x214) = *(int *)(m + 0x214) + 1;
            }
        }
        else if ((held & 0x1000) != 0) {
            if (*(int *)(m + 0x214) == 0) {
                if ((pressed & 0x1000) != 0) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    *(int *)(m + 0x214) = n - 1;
                }
            }
            else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(m + 0x214) = *(int *)(m + 0x214) - 1;
            }
        }
    }
}

/* 0x003215F0, 0x1D4 bytes, matching. */
int func_003215F0(void)
{
    int n;
    int id;
    int k;
    int ok;
    int j;
    int cnt;
    u32 *list;
    int pick;

    list = (u32 *)func_002F7B10();
    n = func_002F7D90(0, func_002F85E0, 0, 0, 0, 0);
    k = 0;
    if (0 < n) {
        do {
            id = *list;
            ok = id >= 0;
            if (ok)
                ok = id < 0x19F;
            if (ok && (int)(func_00327C70() - func_002F3380(id)) >= 3 && func_0030CB50(0x32) == 0
                && func_002F2840(id) != 0) {
                cnt = 0;
                j = 0;
                do {
                    if (func_0030AD20(func_002F5CC0(id), j) < func_0030AB90())
                        cnt++;
                    j++;
                } while (j < 6);
                if (cnt != 0) {
                    if (cnt != 0) {
                        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
                        pick = (g_7000015C >> 0x10 & 0xFFFF) % cnt;
                    } else {
                        pick = 0;
                    }
                    pick = func_0030AD20(func_002F5CC0(id), pick);
                    if (pick != 0x19) {
                        func_002F5BE0(id, pick);
                        func_002F32F0(id, func_00327C70());
                    }
                }
            }
            k++;
            list++;
        } while (k < n);
    }
    return 0;
}

/* 0x00321A20, 0xF0 bytes, matching. */
void func_00321A20(int param_1, int param_2, int param_3)
{
    int ok;

    func_002F3B30(param_1, 1);
    func_002F3CF0(param_1, 0);
    func_002F32F0(param_1, func_00327C70());
    if (param_3 != 0) {
        func_002F5BE0(param_1, func_002F5CC0(param_2));
    } else {
        param_3 = func_002F3070(param_1);
        ok = param_3 >= 0;
        if (ok)
            ok = param_3 < func_0030AB90();
        if (!ok) {
            g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
            param_3 = (g_7000015C >> 0x10 & 0xFFFF) % 0x19;
        }
        func_002F5BE0(param_1, param_3);
    }
}

typedef struct { u8 pad[0x1D28]; u32 t[21]; } Lv426620;
/* 0x003228F0, 0x208 bytes, matching. Level tables: 0x426620 + 0x1D28 (20 thresholds). */
void func_003228F0(int param_1, int param_2, int param_3, int param_4, int param_5, u32 *param_6)
{
    int k;
    u8 r;
    u32 e;
    int v;
    int lv;
    int i;
    int d;
    u32 o;
    u32 *hi;
    int base;
    int n;

    d = func_002FA490(param_1) + 2;
    i = 0;
    if (0 < param_5) {
        base = d * 10 + param_2 * param_3;
        do {
            o = *param_6;
            lv = func_002F41E0(o);
            v = base;
            if (param_4 >= lv + 1)
                v = base + 10;
            else if (param_4 == lv)
                v = base + 5;
            else if (param_4 != lv - 1)
                v = 0;
            if (v != 0 && func_0030CB50(v) != 0) {
                n = param_4 + 1;
                n = 0x13 < n ? 0x13 : n;
                v = func_002F34E0(o);
                v = ((*(int *)(g_00426620 + (u8)n * 4 + 0x1D28) - v) * 10) / d;
                v = 3000 < v ? 3000 : v;
                v = v < 0 ? 0 : v;
                func_002F3550(o, v);
                e = func_002F34E0(o);
                r = 0;
                k = 0;
                do {
                    hi = (u32 *)(g_00426620 + (u8)(k + 1) * 4 + 0x1D28);
                    if (e >= *(u32 *)(g_00426620 + (u8)k * 4 + 0x1D28) && e < *hi) {
                        r = (u8)k;
                        break;
                    }
                    k++;
                } while (k < 0x13);
                if (k >= 0x13) {
                    r = 0x13;
                }
                func_002F70A0(o, (u8)r, lv);
            }
            i++;
            param_6++;
        } while (i < param_5);
    }
}

/* 0x003238D0, 0x114 bytes, matching. */
int func_003238D0(int param_1)
{
    int n, k, ok;
    int g = func_0030AFF0(param_1);
    u32 *l = (u32 *)func_002F7B10();

    ok = g >= 0;
    if (ok)
        ok = g < func_0030AB90();
    if (!ok)
        return 1;
#ifdef SW2E_PC
    if (func_002F7D90(0, PS2_FUNC(0x2F7EC0), param_1, 0, 1, 0) != 0)
#else
    if (func_002F7D90(0, func_002F7EC0, param_1, 0, 1, 0) != 0)
#endif
        return 0;
    n = func_00323CD0(1, g, param_1, (int *)(l));
    if (n != 0) {
        if (func_002FB2A0(g) == 0)
            return 0;
        for (k = 0; k < n; k++, l++) {
            if (((func_002F3EC0(*l) ? 1 : 0) ^ 1) == 0)
                return 0;
        }
    }
    return 1;
}

/* 0x00323E60, 0x94 bytes, matching. */
void func_00323E60(u32 *param_1)
{
    *param_1 = 0;
    param_1[1] = 0xFFFFFFFF;
    param_1[2] = 0xFFFFFFFF;
    param_1[3] = 0xFFFFFFFF;
    param_1[4] = 0x19F;
    param_1[5] = 0xFFFFFFFF;
    param_1[6] = 0xFFFFFFFF;
    param_1[0x14] = 0xFFFFFFFF;
    param_1[0x1B] = 0xFFFFFFFF;
    param_1[7] = 0xFFFFFFFF;
    param_1[0x15] = 0xFFFFFFFF;
    param_1[0x1C] = 0xFFFFFFFF;
    param_1[8] = 0xFFFFFFFF;
    param_1[0x16] = 0xFFFFFFFF;
    param_1[0x1D] = 0xFFFFFFFF;
    param_1[9] = 0xFFFFFFFF;
    param_1[0x17] = 0xFFFFFFFF;
    param_1[0x1E] = 0xFFFFFFFF;
    param_1[10] = 0xFFFFFFFF;
    param_1[0x18] = 0xFFFFFFFF;
    param_1[0x1F] = 0xFFFFFFFF;
    param_1[0xB] = 0xFFFFFFFF;
    param_1[0x19] = 0xFFFFFFFF;
    param_1[0x20] = 0xFFFFFFFF;
    param_1[0xC] = 0;
    param_1[0x1A] = 0;
    param_1[0x21] = 0;
    param_1[0xD] = 0xFFFFFFFF;
    param_1[0xE] = 0xFFFFFFFF;
    param_1[0xF] = 0xFFFFFFFF;
    param_1[0x10] = 0xFFFFFFFF;
    param_1[0x11] = 0xFFFFFFFF;
    param_1[0x12] = 0xFFFFFFFF;
    param_1[0x13] = 0;
}

/* 0x003241C0, 0x17C bytes, matching. */
int func_003241C0(int param_1, int param_2, int param_3, int param_4, u32 *param_5, u32 *param_6, int param_7, u32 *param_8, int *param_9)
{
    int iVar4;
    int iVar6;
    int lVar2;
    int lVar3;
    u32 * puVar5;
    u32 uVar1;

    lVar2 = func_002FB3B0(param_2) != 0;
    func_003240D0((u32 *)PS2_PTR(param_4), *param_5);
    *param_9 = 0;
    iVar6 = 0;
    if (0 < param_7) {
        do {
            lVar3 = func_003097D0(*param_6);
            if (lVar3 == 0) {
                if (lVar2 != 0) {
                    iVar4 = *param_9;
                    uVar1 = *param_6;
                    *param_9 = iVar4 + 1;
                    param_8[iVar4] = uVar1;
                }
                else {
                    func_002F7410(*param_6);
                }
            }
            iVar6 = iVar6 + 1;
            param_6 = param_6 + 1;
        } while (iVar6 < param_7);
    }
    iVar6 = *param_9;
    if (iVar6 != 0) {
        while (6 < iVar6) {
            iVar4 = 0;
            if (0 < iVar6) {
                puVar5 = param_8;
                do {
                    lVar2 = func_002F3E70(*puVar5);
                    if (lVar2 == 0) break;
                    iVar4 = iVar4 + 1;
                    puVar5 = puVar5 + 1;
                } while (iVar4 < *param_9);
            }
            if (iVar4 < *param_9) {
                func_002F7410(param_8[iVar4]);
                param_8[iVar4] = param_8[*param_9 + -1];
                *param_9 = *param_9 + -1;
            }
            iVar6 = *param_9;
        }
    }
    return 0;
}

/* 0x003263F0, 0x9C bytes, matching. */
void func_003263F0(u32 *param_1)
{
    *param_1 = 0;
    param_1[1] = 0xFFFFFFFF;
    param_1[3] = 0xFFFFFFFF;
    param_1[2] = 0xFFFFFFFF;
    param_1[4] = 0x19F;
    param_1[5] = 0xFFFFFFFF;
    param_1[7] = 0;
    param_1[0xE] = 0xFFFFFFFF;
    param_1[0xF] = 0xFFFFFFFF;
    param_1[0x10] = 0xFFFFFFFF;
    param_1[0x11] = 0xFFFFFFFF;
    param_1[0x12] = 0xFFFFFFFF;
    param_1[0x13] = 0xFFFFFFFF;
    param_1[0x14] = 0xFFFFFFFF;
    param_1[0x15] = 0xFFFFFFFF;
    param_1[6] = 0;
    param_1[0x1C] = 0;
    param_1[0x23] = 0;
    param_1[8] = 0xFFFFFFFF;
    param_1[0x16] = 0xFFFFFFFF;
    param_1[0x1D] = 0xFFFFFFFF;
    param_1[9] = 0xFFFFFFFF;
    param_1[0x17] = 0xFFFFFFFF;
    param_1[0x1E] = 0xFFFFFFFF;
    param_1[10] = 0xFFFFFFFF;
    param_1[0x18] = 0xFFFFFFFF;
    param_1[0x1F] = 0xFFFFFFFF;
    param_1[0xB] = 0xFFFFFFFF;
    param_1[0x19] = 0xFFFFFFFF;
    param_1[0x20] = 0xFFFFFFFF;
    param_1[0xC] = 0xFFFFFFFF;
    param_1[0x1A] = 0xFFFFFFFF;
    param_1[0x21] = 0xFFFFFFFF;
    param_1[0xD] = 0xFFFFFFFF;
    param_1[0x1B] = 0xFFFFFFFF;
    param_1[0x22] = 0xFFFFFFFF;
}

/* 0x003266A0, 0x30 bytes, matching. */
void func_003266A0(void)
{
    int lVar1;

    lVar1 = func_00375B90();
    if (lVar1 == 1) {
        func_003264A0(1);
    }
}

/* 0x00326BD0, 0x15C bytes. */
void func_00326BD0(void)
{
    u8 *c = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6B8));
    int pressed;
    int x;
    int ok;

    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if (func_003A9460() == 0 || (pressed & 0x40) != 0) {
        func_0023AA40();
        func_003A9440();
        func_003A7ED0();
        if (*(int *)(c + 0x1C) != 0) {
            func_003264A0(2);
        } else {
            x = *(int *)(c + 0xC);
            ok = x >= 0;
            if (ok)
                ok = x < func_0030AB90();
            if (ok && (func_002FB3B0(*(u32 *)(c + 0xC)) == 0 || func_002FB430(*(u32 *)(c + 0xC)) == 0))
                func_003264A0(3);
            else if (*(int *)(c + 0x18) != 0) {
                func_0030E390(0xD, 199, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0, 0);
                func_003264A0(5);
            } else
                func_003264A0(1);
        }
    }
}

/* 0x00326D30, 0x100 bytes. */
void func_00326D30(void)
{
    u8 *c = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6B8));
    int pressed;
    int x;
    int ok;

    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if (func_003A9460() == 0 || (pressed & 0x40) != 0) {
        func_0023AA40();
        func_003A9440();
        x = *(int *)(c + 0xC);
        ok = x >= 0;
        if (ok)
            ok = x < func_0030AB90();
        if (ok && (func_002FB3B0(*(u32 *)(c + 0xC)) == 0 || func_002FB430(*(u32 *)(c + 0xC)) == 0))
            func_003264A0(3);
        else
            func_003264A0(1);
    }
}

/* 0x00327190, 0x23C bytes, matching. */
typedef struct { u8 id; u8 x; u8 a[8]; u8 b[8]; u8 c; u8 d; } Rec327190;
typedef struct { u8 x; u8 y; u8 z; u8 a[8]; u8 b[8]; } Tbl327190;
typedef struct { u8 pad[0x2558]; Tbl327190 t[30]; } Obj426620;
#pragma push
#pragma opt_unroll_loops on
void func_00327190(int param_1, u8 *param_2)
{
    Rec327190 *s = (Rec327190 *)param_2;
    int i;
    int k;
    const Tbl327190 *r;

    s->id = param_1;
    s->x = 0;
    for (i = 0; i < 8; i++) {
        s->a[i] = 10;
        s->b[i] = 0;
    }
    s->c = func_002F5840(func_002F57F0(param_1));
    s->d = 0;
    if (func_002F57F0((u8)param_1) != 0)
        s->id = 0x7F;
    if (func_002F57F0((u8)param_1) == 3 && (k = func_002F57A0((u8)param_1)) < 0x1E) {
        r = &((const Obj426620 *)g_00426620)->t[k];
        s->x = r->y;
        for (i = 0; i < 8; i++) {
            s->a[i] = r->a[i];
            s->b[i] = r->b[i];
        }
    }
}
#pragma pop

/* 0x0032A040, 0x124 bytes, matching. */
int func_0032A040(int param_1, int param_2)
{
    int lVar2;
    int lVar3;
    int lVar4;
    int uVar1;
    int r;

    uVar1 = func_00337A10(param_1);
    lVar2 = func_002F3DC0(uVar1);
    uVar1 = func_00337A10(param_2);
    lVar3 = func_002F3DC0(uVar1);
    uVar1 = func_00337A10(param_1);
    lVar4 = func_002F31F0(uVar1);
    if (!(param_1 < 0x28) && param_1 < 0x1A4) {
        switch (lVar4) {
        case 0:
            break;
        case 1:
            return 0;
        case 2:
            return 1;
        }
    }
    if (lVar2 < 3) {
        if (lVar3 >= 3)
            return 1;
    }
    else if (lVar2 == lVar3) {
        uVar1 = func_00337A10(param_1);
        lVar2 = func_002F7550(uVar1);
        uVar1 = func_00337A10(param_2);
        lVar3 = func_002F7550(uVar1);
        if (lVar2 < lVar3)
            return 1;
    }
    return 0;
}

/* 0x0032B7B0, 0x19C bytes, matching. */
#pragma push
#pragma opt_unroll_loops on
void func_0032B7B0(void)
{
    int b;
    int *l;
    int i;
    int n;
    int k;

    g_0045CFEC = 0xFFFFFFFF;
    g_0045D6DC = 0;
    g_0045D6D0 = PS2_ADDR(func_001026D0(1, 0xAC, 0, 1, 0, 0, g_00447A20, 0x768));
    func_00102960(1);
    for (i = 0; i < 0x15C; i++) {
        b = g_0045D6D0 + *(int *)PS2_PTR(g_0045D6D0 + i * 8 + 4);
        *(int *)PS2_PTR(b + 4) += b;
        *(int *)PS2_PTR(b + 0xC) += b;
        *(int *)PS2_PTR(b + 0x14) += b;
        l = (int *)PS2_PTR(*(int *)PS2_PTR(b + 4));
        n = *l;
        for (k = 0; k < n; k++)
            l[k + 1] += (int)PS2_ADDR(l);
    }
}
#pragma pop

/* 0x0032B990, 0x158 bytes, matching. */
#pragma push
#pragma opt_unroll_loops on
void func_0032B990(void)
{
    int b;
    int *l;
    int i;
    int n;
    int k;

    g_0045D6DC = 0;
    g_0045CFEC = 0xFFFFFFFF;
    for (i = 0; i < 0x15C; i++) {
        b = g_0045D6D0 + *(int *)PS2_PTR(g_0045D6D0 + i * 8 + 4);
        *(int *)PS2_PTR(b + 4) += b;
        *(int *)PS2_PTR(b + 0xC) += b;
        *(int *)PS2_PTR(b + 0x14) += b;
        l = (int *)PS2_PTR(*(int *)PS2_PTR(b + 4));
        n = *l;
        for (k = 0; k < n; k++)
            l[k + 1] += (int)PS2_ADDR(l);
    }
}
#pragma pop

/* 0x0032BC30, 0x3B8 bytes, matching. */
int func_0032BC30(void)
{
    int ret;
    u8 *b;
    u8 *p;
    u16 pressed;

    ret = 5;
    b = func_0032C050();
    if (g_0045D6E8 == 0) {
        func_0032BBD0();
        g_0045D6E8 = 1;
        func_003A90D0(1);
        func_0017E0C0((*(u8 *)g_00669DB2 * 0x41) / 100 & 0xFF, 0xF);
    }
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if ((func_0032CEE0() == 1 || func_0032CEE0() == 3) &&
        (func_0032C920(1) == 1 || func_0032C920(1) == 3) &&
        (func_0032C920(0) == 1 || func_0032C920(0) == 3)) {
        if (g_0045D6DC == 2) {
            g_0045D6E0 = g_0045D6E0 - 1;
            if (g_0045D6E0 < 1) {
                g_0045D6DC = 1;
            }
        }
        else if (g_0045D6DC != 0) {
            p = (u8 *)func_0030E0F0();
            if (g_0045D6DC == 1) {
                func_001AFC50(1);
                g_0045D6DC = 3;
            }
            if (*(u8 *)g_006935DC == 4) {
                *(u32 *)(p + 0x10) = 1;
                g_0045D6DC = 0;
            }
            else if (*(u8 *)g_006935DC == 5) {
                *(u32 *)(p + 0x10) = 0;
                g_0045D6DC = 0;
            }
            if (g_0045D6DC == 0) {
                func_001AFFB0(1);
                *(u32 *)(b + 0x4ECC) = 2;
                func_003A7C10();
                func_00329D80(1);
            }
        }
        else if (g_0045CFEC != -1) {
            func_00375B00();
            func_003752D0();
            if (func_00375B90() == 1) {
                g_0045CFEC = -1;
                func_00329D80(1);
            }
        }
        else if (*(int *)((u8 *)func_00329D60() + 0x34) == 2) {
            if ((pressed & 0x40) != 0) {
                func_00329D80(1);
            }
            if (func_00329D90() != 0) {
                func_0023AA10(0);
                func_00369880(0);
                func_0032C940(*(u32 *)(func_0032C050() + 0x4ED8), 0x37F, 0, 0, 0);
                func_0032C940(*(u32 *)(func_0032C050() + 0x4EDC), 0x37F, 1, 0, 0);
                p = func_0032C9D0();
                func_0032CF30(*(u32 *)(p + 0xC41C), 0x37F, *(u32 *)((u8 *)func_00329D60() + 0x2C), 0);
                func_003A90D0(0);
                func_0017E0C0(*(u8 *)g_00669DB2, 0xF);
            }
        }
        else if ((pressed & 0x40) != 0) {
            func_0032BBD0();
        }
    }
    if (func_0032CEE0() == 3 && func_0032C920(1) == 3 && func_0032C920(0) == 3 &&
        g_0045D6DC == 0 && g_0045CFEC == -1) {
        g_0045D6E8 = 0;
        ret = 0;
    }
    return ret;
}

/* 0x0032CF30, 0x8C bytes, matching. */
void func_0032CF30(int param_1, int param_2, int param_3, int param_4)
{
    u8 *b = (u8 *)PS2_PTR(g_0045D6F0);

    if (param_4 != 0) {
        if (*(int *)(b + 0xC2C8) == param_2)
            return;
        *(u32 *)(b + 0xC2C4) = 0;
        *(int *)(b + 0xC2C8) = param_2;
    } else if (*(int *)(b + 0xC2C4) != 3) {
        *(u32 *)(b + 0xC2C4) = 2;
    }
    *(u32 *)(b + 0xC2C0) = 0;
    *(u32 *)(b + 0xC418) = param_3;
    *(u32 *)(b + 0xC41C) = param_1;
}

/* 0x0032D300, 0xBC bytes. */
void func_0032D300(int param_1, int param_2, int param_3)
{
    *(u32 *)(g_007B5E20) = param_1;
    *(u32 *)(g_007B5E20 + 0x4) = 0;
    *(u8 *)(g_007B5E20 + 0x2A) = 0;
    *(u32 *)(g_007B5E20 + 0x8) = 0;
    *(u32 *)(g_007B5E20 + 0x1C) = 0;
    *(u32 *)(g_007B5E20 + 0xC) = 0;
    *(u16 *)(g_007B5E20 + 0x24) = 0;
    *(u32 *)(g_007B5E20 + 0x10) = 0;
    *(u32 *)(g_007B5E20 + 0x14) = 0;
    *(u32 *)(g_007B5E20 + 0x18) = 1;
    *(u8 *)(g_007B5E20 + 0x2B) = 0;
    *(u16 *)(g_007B5E20 + 0x22) = 0;
    *(u16 *)(g_007B5E20 + 0x26) = param_3;
    *(u16 *)(g_007B5E20 + 0x28) = param_3 < 7 ? param_3 : 7;
    *(u32 *)(g_007B5E20 + 0x2C) = param_2;
    if (0 < param_3) {
        *(u32 *)(g_007B5E20 + 0x1C) = func_003A9480(1);
    }
    g_0045D6F8 = 0;
}

/* 0x00338030, 0xB8 bytes, matching. */
int func_00338030(void)
{
    int iVar1;
    u32 uVar2;

    uVar2 = 5;
    iVar1 = PS2_ADDR(func_002FC2C0());
    switch (*PS2_LOADP(int *, PS2_PTR((iVar1 + 0x6A0)))) {
    case 0:
        func_00337FF0();
        break;
    case 1:
        func_003378E0();
        break;
    case 2:
        func_003379A0();
        break;
    case 3:
        func_00337AB0();
        uVar2 = 0;
        break;
    case 4:
        func_00337A70();
        break;
    }
    return uVar2;
}

/* 0x003380F0, 0x5C bytes, matching. */
void func_003380F0(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    switch (*PS2_LOADP(int *, PS2_PTR((iVar1 + 0x6A0)))) {
    case 1:
        func_00373B60();
        break;
    case 2:
        func_0036A560();
        break;
    }
}

/* 0x00338190, 0xB8 bytes, matching. */
int func_00338190(void)
{
    int iVar1;
    u32 uVar2;

    uVar2 = 5;
    iVar1 = PS2_ADDR(func_002FC2C0());
    switch (*PS2_LOADP(int *, PS2_PTR((iVar1 + 0x6A0)))) {
    case 0:
        func_00338150();
        break;
    case 1:
        func_003378E0();
        break;
    case 2:
        func_003379A0();
        break;
    case 3:
        func_00337AB0();
        uVar2 = 0;
        break;
    case 4:
        func_00337A70();
        break;
    }
    return uVar2;
}

/* 0x00338250, 0x5C bytes, matching. */
void func_00338250(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    switch (*PS2_LOADP(int *, PS2_PTR((iVar1 + 0x6A0)))) {
    case 1:
        func_00373B60();
        break;
    case 2:
        func_0036A560();
        break;
    }
}

/* 0x003382F0, 0xB8 bytes, matching. */
int func_003382F0(void)
{
    int iVar1;
    u32 uVar2;

    uVar2 = 5;
    iVar1 = PS2_ADDR(func_002FC2C0());
    switch (*PS2_LOADP(int *, PS2_PTR((iVar1 + 0x6A0)))) {
    case 0:
        func_003382B0();
        break;
    case 1:
        func_003378E0();
        break;
    case 2:
        func_003379A0();
        break;
    case 3:
        func_00337AB0();
        uVar2 = 0;
        break;
    case 4:
        func_00337A70();
        break;
    }
    return uVar2;
}

/* 0x003383B0, 0x5C bytes, matching. */
void func_003383B0(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    switch (*PS2_LOADP(int *, PS2_PTR((iVar1 + 0x6A0)))) {
    case 1:
        func_00373B60();
        break;
    case 2:
        func_0036A560();
        break;
    }
}

/* An officer number of the second kind range (400..0x19E), as the original inlines it. */
static inline int kind2_370570(int v)
{
    return v >= 400 && v < 0x19F;
}

/* 0x00370570, 0x230 bytes, matching. */
int func_00370570(int *param_1, int param_2)
{
    int n;
    int lim;
    int cnt;
    int *list;
    int i;
    int *src;
    int *dst;
    int *dst3;
    int i3;
    int v;
    int *src2;
    int *dst2;
    int i2;

    list = (int *)func_002F7B10();
    if ((n = func_002F7D90(0, (int (*)())func_002F85E0, 0, 0, 0, 0)) == 0)
        return 0;
    if (param_2 / 2 + func_0030CB00(3) < param_2)
        lim = param_2 / 2 + func_0030CB00(3);
    else
        lim = param_2;
    func_002F7C40((u32 *)list, n);
    cnt = 0;
    i = 0;
    if (0 < n) {
        src = list;
        dst = param_1;
        do {
            if (cnt >= lim)
                break;
            if (*src < 0x1C) {
                *dst = *src;
                cnt++;
                dst++;
            }
            i++;
            src++;
        } while (i < n);
    }
    if (param_2 - cnt > 0) {
        i2 = 0;
        if (0 < n) {
            src2 = list;
            dst2 = param_1 + cnt;
            do {
                if (cnt >= param_2)
                    break;
                if (kind2_370570(*src2) && func_0030CB50(0x1E) != 0 && func_0039E650(*src2 - 400) != 0) {
                    cnt++;
                    *dst2++ = *src2;
                }
                i2++;
                src2++;
            } while (i2 < n);
        }
    }
    if (param_2 - cnt > 0) {
        i3 = 0;
        if (0 < n) {
            dst3 = param_1 + cnt;
            do {
                if (cnt >= param_2)
                    break;
                v = *list;
                if (v >= 0x1C && !kind2_370570(v)) {
                    *dst3 = v;
                    cnt++;
                    dst3++;
                }
                i3++;
                list++;
            } while (i3 < n);
        }
    }
    return cnt;
}

/* 0x003710F0, 0x134 bytes, matching. */
void func_003710F0(int param_1)
{
    int bVar1;
    int iVar2;
    int iVar5;
    int lVar3;
    int lVar4;

    iVar5 = (int)param_1 + -400;
    func_0039E7C0(iVar5);
    lVar3 = func_002F4080(param_1);
    bVar1 = lVar3 >= 0 && lVar3 < func_0030AB90();
    if (!bVar1) {
        lVar3 = func_00327950();
        if (lVar3 == 0) {
            func_002F3B30(param_1, 3);
            return;
        }
        func_002F3B30(param_1, 2);
        func_002F3CF0(param_1, 0);
        iVar5 = func_0039E760(iVar5);
        iVar2 = func_0030AB90();
        func_002F5BE0(param_1, iVar5 % iVar2);
    }
    func_002F32F0(param_1, 1);
    func_002F3440(param_1, 0);
    func_002F40F0(param_1, 0);
    func_002F3660(param_1, 2000);
    func_002F4250(param_1, 0);
    func_002F43C0(param_1, 0);
    func_002F4510(param_1, 0);
    func_002F56A0(param_1, 0);
    func_002F5930(param_1, 0);
}

/* 0x00371310, 0x204 bytes, matching. */
void func_00371310(void)
{
    int iVar4;
    int lVar1;
    int lVar3;
    int uVar2;

    lVar1 = func_00327820();
    func_00371230(lVar1, 0x50);
    uVar2 = func_002F2E20(lVar1);
    func_00371230(uVar2, 0x50);
    iVar4 = 0;
    do {
        lVar3 = func_002F2E20(iVar4);
        if (lVar1 == lVar3) {
            func_00371230(iVar4, 0x50);
        }
        lVar3 = func_002F77F0(iVar4, lVar1);
        if (lVar3 != 0) {
            func_00371230(iVar4, 0x50);
        }
        iVar4 = iVar4 + 1;
    } while (iVar4 < 0x19F);
    func_003712C0(lVar1, 2, 10, 0x50);
    func_003712C0(lVar1, 0xD, 0x17, 0x50);
    lVar3 = func_00328270();
    if (lVar3 == 1) {
        func_003712C0(lVar1, 5, 0x12, 0x50);
    }
    lVar3 = func_00328270();
    if (lVar3 == 3) {
        func_003712C0(lVar1, 5, 0x1B, 0x50);
    }
    lVar3 = func_003282C0();
    if (lVar3 == 1) {
        func_003712C0(lVar1, 0xF, 0x80, 0x50);
    }
    func_003712C0(lVar1, 0x87, 9, 0x50);
    func_003712C0(lVar1, 0x155, 0x11D, 0x50);
    func_003712C0(lVar1, 0x62, 0x114, 0x50);
    func_003712C0(lVar1, 0x107, 0x128, 0x50);
    func_003712C0(lVar1, 2, 0x13D, 0x50);
    func_003712C0(lVar1, 0x67, 0x148, 0x50);
    func_003712C0(lVar1, 0x67, 0x14B, 0x50);
    func_003712C0(lVar1, 0x15A, 0x168, 0x50);
    func_003712C0(lVar1, 0x15D, 0xB9, 0x50);
    func_003712C0(lVar1, 0x15D, 0xB3, 0x50);
}

/* 0x00371520, 0x278 bytes, matching. */
void func_00371520(void)
{
    int iVar4;
    int lVar2;
    int lVar3;
    int uVar1;

    uVar1 = func_00327820();
    iVar4 = 0;
    do {
        lVar2 = func_002F2DA0(iVar4);
        lVar3 = func_002F2DA0(uVar1);
        if (lVar2 == lVar3) {
            func_00371230(iVar4, 0x32);
        }
        iVar4 = iVar4 + 1;
    } while (iVar4 < 0x19F);
    func_003712C0(uVar1, 2, 0x1B, 0x32);
    func_003712C0(uVar1, 2, 0xD, 0x32);
    func_003712C0(uVar1, 2, 3, 0x32);
    func_003712C0(uVar1, 2, 0xC, 0x32);
    func_003712C0(uVar1, 2, 1, 0x32);
    func_003712C0(uVar1, 0xD, 0x11, 0x32);
    func_003712C0(uVar1, 0xD, 0x91, 0x32);
    func_003712C0(uVar1, 0xD, 0xA6, 0x32);
    func_003712C0(uVar1, 0x10, 0xB, 0x32);
    func_003712C0(uVar1, 0x10, 0xE, 0x32);
    func_003712C0(uVar1, 0x10, 0xF, 0x32);
    func_003712C0(uVar1, 8, 0, 0x32);
    func_003712C0(uVar1, 0x6E, 0, 0x32);
    func_003712C0(uVar1, 4, 0x16, 0x32);
    func_003712C0(uVar1, 0xFB, 0x16, 0x32);
    func_003712C0(uVar1, 0xFB, 1, 0x32);
    func_003712C0(uVar1, 0x15A, 0x18, 0x32);
    func_003712C0(uVar1, 0x168, 0x18, 0x32);
    func_003712C0(uVar1, 0x11, 0x13, 0x32);
    func_003712C0(uVar1, 9, 0x118, 0x32);
    func_003712C0(uVar1, 0x13B, 0x68, 0x32);
    func_003712C0(uVar1, 0x13B, 0x15, 0x32);
    func_003712C0(uVar1, 0x15E, 0xA1, 0x32);
    func_003712C0(uVar1, 0x157, 0x13, 0x32);
    func_003712C0(uVar1, 0x166, 0x18B, 0x32);
    func_003712C0(uVar1, 0x15B, 0xFF, 0x32);
}

/* 0x00371F00, 0x2FC bytes. */
int func_00371F00(void)
{
    int iVar1;
    int iVar12;
    int iVar13;
    int iVar16;
    int iVar17;
    int iVar18;
    int iVar19;
    int iVar3;
    int iVar4;
    int iVar5;
    int lVar10;
    int lVar8;
    int lVar9;
    int * piVar14;
    int * piVar15;
    int * piVar2;
    int uVar11;
    u32 uVar6;
    int uVar7;

    uVar7 = func_00327D50();
    iVar1 = func_00327E50();
    piVar2 = (int *)func_002F7B10();
    iVar3 = func_002F7D90(0, PS2_FUNC(0x2F8160), uVar7, 0, 1, 0);
    if (iVar1 < iVar3) {
        lVar8 = func_002FB2D0(uVar7);
        iVar17 = 0;
        if (0 < iVar3) {
            piVar15 = piVar2;
            do {
                iVar19 = *piVar15;
                lVar9 = func_002F3DC0(iVar19);
                if (lVar9 == 3) {
                    iVar18 = 100000;
                }
                else {
                    iVar18 = 0;
                }
                if (iVar19 < 0x1C) {
                    iVar12 = 10000;
                }
                else {
                    iVar12 = 0;
                }
                iVar4 = func_002F41E0(iVar19);
                lVar10 = func_002F5CC0(iVar19);
                iVar16 = iVar17 + 1;
                iVar18 = iVar18 + iVar12 + (int)lVar9 * 1000 + iVar4 * 10 + (u32)(lVar8 == lVar10);
                if (iVar16 < iVar3) {
                    piVar14 = piVar2 + iVar16;
                    do {
                        iVar12 = *piVar14;
                        lVar9 = func_002F3DC0(iVar12);
                        if (lVar9 == 3) {
                            iVar4 = 100000;
                        }
                        else {
                            iVar4 = 0;
                        }
                        if (iVar12 < 0x1C) {
                            iVar13 = 10000;
                        }
                        else {
                            iVar13 = 0;
                        }
                        iVar5 = func_002F41E0(iVar12);
                        lVar10 = func_002F5CC0(iVar12);
                        iVar4 = iVar4 + iVar13 + (int)lVar9 * 1000 + iVar5 * 10 + (u32)(lVar8 == lVar10);
                        if ((iVar18 < iVar4) || ((iVar18 == iVar4 && (lVar9 = func_0030CB50(0x32), lVar9 != 0))))
                        {
                            *piVar15 = iVar12;
                            *piVar14 = iVar19;
                            iVar18 = iVar4;
                            iVar19 = iVar12;
                        }
                        iVar16 = iVar16 + 1;
                        piVar14 = piVar14 + 1;
                    } while (iVar16 < iVar3);
                }
                iVar17 = iVar17 + 1;
                piVar15 = piVar15 + 1;
            } while (iVar17 < iVar3);
        }
        if (iVar1 < iVar3) {
            piVar2 = piVar2 + iVar1;
            iVar17 = iVar1;
            do {
                func_002F7410(*piVar2);
                iVar17 = iVar17 + 1;
                piVar2 = piVar2 + 1;
            } while (iVar17 < iVar3);
        }
        uVar7 = PS2_ADDR(func_00390760(0x94));
        uVar11 = PS2_ADDR(func_0030CB80(iVar3 - iVar1));
        func_001204B0(g_007B4E60, PS2_PTR(uVar7), uVar11);
        func_00374EE0(PS2_ADDR(g_007B4E60));
        uVar6 = 5;
    }
    else {
        uVar6 = 0;
    }
    return uVar6;
}

/* 0x003737E0, 0x18C bytes, matching. */
typedef struct {
    u32 head[10];
    int fief[25];
    int ofs[25];
    u16 f0;
    u8 f2;
} FiefSel3737;
#define FS3737 (*(FiefSel3737 *)g_007B9890)

#pragma push
#pragma opt_unroll_loops on
void func_003737E0(int param_1, int param_2, int param_3, int param_4)
{
    int k;
    int v;

    if (param_1 == 6)
        FS3737.f2 = 1;
    else
        FS3737.f2 = 0;
    FS3737.head[0] = 0;
    FS3737.head[1] = 0x2D;
    FS3737.head[2] = 0;
    FS3737.head[3] = 0x98;
    FS3737.head[4] = 1;
    FS3737.head[5] = param_1;
    FS3737.head[7] = param_2;
    FS3737.f0 = param_4;
    FS3737.head[6] = param_3;
#ifdef SW2E_PC
    FS3737.head[8] = func_003737A0() != 0 ? 1 : 0;
#else
    FS3737.head[8] = (int)(func_003737A0() != 0 ? (void *)1 : (void *)0);
#endif
    FS3737.head[9] = 0;
    for (k = 0; k < 0x19; k++) {
        FS3737.fief[k] = 0;
        FS3737.ofs[k] = 0x1E;
    }
    func_00373050();
    {
        FiefSel3737 *s = (void *)g_007B9890;

        for (k = 0; k < 0x19; k++) {
            if (s->fief[k] == 0)
                s->ofs[k] = 0x19;
        }
    }
    func_003A7C10();
    func_00373540();
    func_003A80A0(1);
    if (param_1 != 6) {
        func_003A9010(2);
        if (func_00373640() != 0)
            func_003A9010(3);
    }
    func_003A90D0(0);
}
#pragma pop

/* 0x00373DF0, 0x168 bytes, matching. The value of table [param_1][param_2] picked by the mode at
 * 0x7B98A8 (seven 4-int tables from 0x458F80); param_1 when it is not a valid index. */
#define T373(t) (*(int *)((t) + param_1 * 0x10 + param_2 * 4))
int func_00373DF0(int param_1, int param_2)
{
    int v;
    void *ok;   /* a 0/1 flag: pointer-typed so MWCC keeps its branches */

    switch (*(u32 *)g_007B98A8) {
    case 0:
        v = T373(g_00458F80);
        break;
    case 1:
        v = T373(g_00458FE0);
        break;
    case 2:
        v = T373(g_00459040);
        break;
    case 3:
        v = T373(g_004590C0);
        break;
    case 4:
        v = T373(g_00459120);
        break;
    case 5:
        v = T373(g_004591A0);
        break;
    default:
        v = T373(g_00459200);
    }
    ok = (void *)0;
    if (v >= 0 && v < func_0030AB90())
        ok = (void *)1;
    if (!ok)
        v = param_1;
    return v;
}

/* 0x00373FB0, 0x84 bytes, matching. */
int func_00373FB0(int param_1)
{
    int bVar1;
    int lVar2;
    int lVar3;
    int lVar4;
    u32 uVar5;

    lVar2 = func_00327D50();
    uVar5 = 1;
    lVar3 = func_00323BD0(param_1);
    bVar1 = lVar3 >= 0 && lVar3 < func_0030AB90();
    if ((bVar1) && (lVar3 = func_0030AFF0(lVar3), lVar2 == lVar3)) {
        uVar5 = 0;
    }
    return uVar5;
}

/* 0x003740F0, 0x154 bytes, matching. */
int func_003740F0(int param_1)
{
    int bVar1;
    int bVar2;
    int lVar3;
    int lVar4;
    int uVar5;
    int uVar6;

    bVar2 = true;
    lVar3 = func_0030AFF0(param_1);
    bVar1 = lVar3 >= 0 && lVar3 < func_0030AB90();
    if (bVar1) {
        uVar5 = func_00327D50();
        uVar6 = func_0030AFF0(param_1);
        lVar3 = func_002FAFA0(uVar5, uVar6);
        if (lVar3 != 0) {
            func_0030E390(0xD, 0x9B, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0, 0);
            bVar2 = false;
        }
        else {
            lVar3 = func_00373FB0(param_1);
            if (lVar3 == 0) {
                func_0030E390(0xD, 0x9C, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0, 0);
                bVar2 = false;
            }
            else {
                lVar3 = func_0030B240(param_1, 3);
                if (lVar3 == 2) {
                    func_0030E390(0xD, 0x9E, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0, 0);
                    bVar2 = false;
                }
            }
        }
    }
    if ((bVar2) && (lVar3 = func_00374040(param_1), lVar3 == 0)) {
        func_0030E390(0xD, 0x9F, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0, 0);
        bVar2 = false;
    }
    return bVar2 != 0;
}

/* 0x00374E20, 0xB8 bytes, matching. */
void func_00374E20(void)
{
    *(u32 *)(g_007B99F0 + 0x4) = 0;
    *(u32 *)(g_007B99F0 + 0x8) = 0;
    *(u32 *)(g_007B99F0) = 0;
    *(u32 *)(g_007B99F0 + 0x10) = 5;
    *(u32 *)(g_007B99F0 + 0xC) = 5;
    *(u32 *)(g_007B99F0 + 0x14) = 1;
    *(u32 *)(g_007B99F0 + 0x18) = 0;
    *(u32 *)(g_007B99F0 + 0x1C) = 0;
    *(u32 *)(g_007B99F0 + 0x20) = 0;
    *(u32 *)(g_007B99F0 + 0x24) = 0;
    *(u32 *)(g_007B99F0 + 0x28) = 0;
    *(u32 *)(g_007B99F0 + 0x2C) = 0;
    *(u32 *)(g_007B99F0 + 0x30) = 0;
    *(u32 *)(g_007B99F0 + 0x34) = 0;
    *(u32 *)(g_007B99F0 + 0x38) = 0;
    *(u16 *)(g_007B99F0 + 0x3C) = 0;
    *(u16 *)(g_007B99F0 + 0x3E) = 0;
    func_0011ED38(g_007B9A30, 0, 0x404);
}

/* 0x003755E0, 0x178 bytes, matching. */
void func_003755E0(void)
{
    u8 *m = (void *)g_007B99F0;
    int iVar1;

    *(int *)(m + 0x34) = ((*(int *)(g_007B99F0 + 0x20) + -0x20) * *(short *)(g_007B99F0 + 0x3C)) / 5 + 0x20 < *(int *)(g_007B99F0 + 0x20)
        ? ((*(int *)(m + 0x20) + -0x20) * *(short *)(m + 0x3C)) / 5 + 0x20 : *(int *)(m + 0x20);
    iVar1 = *(int *)(m + 0x24) + -0x20;
    iVar1 = (iVar1 * *(short *)(m + 0x3C)) / 5 + 0x20;
    *(int *)(m + 0x38) = iVar1 < *(int *)(m + 0x24) ? iVar1 : *(int *)(m + 0x24);
    *(int *)(m + 0x28) = *(int *)(m + 0x18) + (*(int *)(m + 0x20) - *(int *)(m + 0x34)) / 2;
    iVar1 = (*(int *)(m + 0x24) - *(int *)(m + 0x38)) / 2;
    *(int *)(m + 0x2C) = *(int *)(m + 0x1C) + iVar1;
    *(short *)(m + 0x3C) += 1;
    if (*(short *)(m + 0x3C) > 5) {
        *(int *)(m + 0x2C) = *(int *)(m + 0x1C);
        *(int *)(m + 0xC) = 5;
        *(int *)(m + 0x10) = 5;
        *(int *)(m + 0x4) = 2;
        *(short *)(m + 0x3C) = 0;
        *(int *)(m + 0x28) = *(int *)(m + 0x18);
        *(int *)(m + 0x34) = *(int *)(m + 0x20);
        *(int *)(m + 0x38) = *(int *)(m + 0x24);
    }
}

/* 0x00375760, 0x188 bytes, matching. */
void func_00375760(void)
{
    u8 *m = (void *)g_007B99F0;
    int iVar1;

    *(int *)(m + 0x34) = ((*(int *)(g_007B99F0 + 0x20) + -0x20) * (5 - *(short *)(g_007B99F0 + 0x3C))) / 5 + 0x20 < *(int *)(g_007B99F0 + 0x20)
        ? ((*(int *)(m + 0x20) + -0x20) * (5 - *(short *)(m + 0x3C))) / 5 + 0x20 : *(int *)(m + 0x20);
    iVar1 = ((*(int *)(m + 0x24) + -0x20) * (5 - *(short *)(m + 0x3C))) / 5 + 0x20;
    *(int *)(m + 0x38) = iVar1 < *(int *)(m + 0x24) ? iVar1 : *(int *)(m + 0x24);
    *(int *)(m + 0x28) = *(int *)(m + 0x18) + (*(int *)(m + 0x20) - *(int *)(m + 0x34)) / 2;
    iVar1 = (*(int *)(m + 0x24) - *(int *)(m + 0x38)) / 2;
    *(int *)(m + 0x2C) = *(int *)(m + 0x1C) + iVar1;
    *(short *)(m + 0x3C) = *(short *)(m + 0x3C) + 1;
    if (5 < *(short *)(m + 0x3C)) {
        *(short *)(m + 0x3C) = 0;
        *(int *)(m + 0x28) = 0;
        *(int *)(m + 0x2C) = 0;
        *(int *)(m + 0x34) = 0;
        *(int *)(m + 0x38) = 0;
        *(int *)(m + 0x4) = 0;
        *(int *)(m + 0xC) = *(int *)(m + 0x10);
        *(int *)(m + 0x10) = 5;
    }
}

/* A 0/1 value the original computes with branches (a plain `c ? 1 : 0` becomes sltiu). */
#ifdef SW2E_PC
#define FLAG01(c) ((c) ? 1 : 0)
#else
#define FLAG01(c) ((int)((c) ? (void *)1 : (void *)0))
#endif

/* 0x003758F0, 0x20C bytes, matching. */
void func_003758F0(void)
{
    u8 *m = (void *)g_007B99F0;
    int uVar1;
    int uVar2;

    *(u16 *)(g_007B99F0 + 0x3C) = 0;
    *(u32 *)(g_007B99F0 + 0x28) = *(u32 *)(g_007B99F0 + 0x18);
    *(u32 *)(g_007B99F0 + 0x2C) = *(u32 *)(g_007B99F0 + 0x1C);
    *(u32 *)(g_007B99F0 + 0x38) = *(u32 *)(g_007B99F0 + 0x24);
    *(u32 *)(g_007B99F0 + 0x34) = *(u32 *)(g_007B99F0 + 0x20);
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        uVar1 = (u16)*(u16 *)g_0050074C;
    else
        uVar1 = 0;
    uVar1 = (u16)uVar1;
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        uVar2 = (u16)*(u16 *)(g_0050074C + 0x2);
    else
        uVar2 = 0;
    uVar2 = (u16)uVar2;
    if ((uVar1 & 0x40) != 0) {
        if (*(u32 *)(m + 0x8) == 0) {
            *(u32 *)(m + 0x10) = 1;
            *(u32 *)(m + 0xC) = 4;
        }
        else if (*(u32 *)(m + 0x8) == 1) {
            *(u32 *)(m + 0x10) = *(u32 *)(m + 0x14) == 0 ? 2 : 3;
            *(u32 *)(m + 0xC) = 4;
        }
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        *(u32 *)(m + 0x4) = 3;
    }
    if (*(u32 *)(m + 0x8) == 1) {
        if ((uVar2 & 0x8000) != 0) {
            *(u32 *)(m + 0x14) = FLAG01(*(u32 *)(m + 0x14) == 0);
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        else if ((uVar2 & 0x2000) != 0) {
            *(u32 *)(m + 0x14) = FLAG01(*(u32 *)(m + 0x14) == 0);
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    }
}

/* 0x00375B00, 0x8C bytes, matching. */
int func_00375B00(void)
{
    u8 *m = (void *)g_007B99F0;

    if (*(int *)g_007B99F0 != 1)
        return 0;
    switch (*(int *)(m + 4)) {
    case 1:
        func_003755E0();
        break;
    case 3:
        func_00375760();
        break;
    case 2:
        func_003758F0();
        break;
    }
    return 1;
}

/* 0x00375C20, 0xD0 bytes, matching. */
void func_00375C20(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    g_0045D7C0 = (int)param_1;
    if (param_1 == 0) {
#ifdef SW2E_PC
        param_1 = 0x7B9990;
#else
        param_1 = (int)g_007B9990;
#endif
        g_0045D7C0 = param_1;
    }
    *(u32 *)PS2_PTR((long)param_1) = param_2;   /* the original sign-extends it */
    *(u32 *)PS2_PTR((g_0045D7C0 + 4)) = 0;
    *(u32 *)PS2_PTR((g_0045D7C0 + 8)) = param_3;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0xC)) = param_4;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x10)) = param_5;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x14)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x18)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x1C)) = 0xFFFFFEA0;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x20)) = 0;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x24)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x28)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x2C)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x30)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x34)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x38)) = 0xFFFFFFFF;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x3C)) = 0xFFFFFEA0;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x40)) = 0;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x44)) = 1;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x4C)) = 0xFFFFFEA0;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x50)) = 0;
    *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 1;
}

/* 0x00375D90, 0x6C bytes. The entry of the record's list whose second word is the selection
 * (+0x24), 0 if none. */
typedef struct { int a, b; } Pair375;
int func_00375D90(void)
{
    u8 *m = (u8 *)PS2_PTR(g_0045D7C0);
    int sel = *(int *)(m + 0x24);
    Pair375 *l;
    int k;

    if (sel < 0)
        return 0;
    l = (Pair375 *)PS2_PTR(*(int *)(m + 0xC));
    for (k = 0; k < *(int *)(m + 0x10); k++) {
        if (sel == l[k].b)
            return l[k].a;
    }
    return 0;
}

/* 0x00376100, 0x1B4 bytes, matching. */
void func_00376100(int param_1, int param_2, int param_3)
{
    if (g_0045D7C0 == 0) {
        func_00375CF0();
    }
    if (*(int *)PS2_PTR((g_0045D7C0 + 0x54)) == 1) {
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 2;
        *(int *)PS2_PTR((g_0045D7C0 + 0x38)) = param_3;
    }
    else if (*(int *)PS2_PTR((g_0045D7C0 + 0x54)) == 0) {
        if (*(int *)PS2_PTR((g_0045D7C0 + 0x2C)) != param_3) {
            *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 4;
            *(int *)PS2_PTR((g_0045D7C0 + 0x38)) = param_3;
        }
    }
    else {
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x4C)) = 0xFFFFFEA0;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 2;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x2C)) = 0xFFFFFFFF;
        *(int *)PS2_PTR((g_0045D7C0 + 0x38)) = param_3;
    }
    if (*(int *)PS2_PTR((g_0045D7C0 + 0x44)) == 1) {
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x44)) = 2;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 2;
    }
    else if (*(int *)PS2_PTR((g_0045D7C0 + 0x44)) == 0) {
        if (((*(int *)PS2_PTR((g_0045D7C0 + 0x24)) == param_1) && (*(int *)PS2_PTR((g_0045D7C0 + 0x28)) == param_2)) &&
              (*(int *)PS2_PTR((g_0045D7C0 + 0x2C)) == param_3)) {
            return;
        }
        if (((*(int *)PS2_PTR((g_0045D7C0 + 0x24)) == param_1) && (*(int *)PS2_PTR((g_0045D7C0 + 0x28)) == param_2)) &&
              (*(int *)PS2_PTR((g_0045D7C0 + 0x2C)) != param_3)) {
            *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 4;
        }
        else {
            *(u32 *)PS2_PTR((g_0045D7C0 + 0x44)) = 4;
            *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 4;
        }
    }
    else {
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x3C)) = 0xFFFFFEA0;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x44)) = 2;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x4C)) = 0xFFFFFEA0;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x54)) = 2;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x24)) = 0xFFFFFFFF;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x14)) = 0xFFFFFFFF;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x28)) = 0xFFFFFFFF;
        *(u32 *)PS2_PTR((g_0045D7C0 + 0x2C)) = 0xFFFFFFFF;
    }
    *(int *)PS2_PTR((g_0045D7C0 + 0x30)) = param_1;
    *(int *)PS2_PTR((g_0045D7C0 + 0x34)) = param_2;
    *(int *)PS2_PTR((g_0045D7C0 + 0x38)) = param_3;
}

/* 0x0037E9F0, 0xA4 bytes, matching. */
void func_0037E9F0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int lVar2;
    int uVar1;

    lVar2 = param_2;
    if (param_2 == 99) {
        lVar2 = 0x7E;
    }
    if (param_2 == 0x65) {
        lVar2 = 0x7F;
    }
    uVar1 = PS2_ADDR(func_00372580(lVar2));
    func_0037E920(param_1, param_2, param_3, param_4, param_5, (char *)PS2_PTR(uVar1), param_6);
}
