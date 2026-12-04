/*
 * small_access.c - tiny functions written from the machine code by a script (scratchpad
 * gensmall.py): empty ones, getters and setters of one global (addresses as in the original).
 */

#define SW2E_FILE_SMALL_ACCESS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

extern int g_0045D2D0;   /* (small data) */
extern int g_0045CFB0;   /* (small data) */
extern int g_0045D7D4;   /* (small data) */
extern int g_0045D5F8;   /* (small data) */
extern int g_0045D5FC;   /* (small data) */
extern int g_0045D5F0;   /* (small data) */
extern int g_0045D5F4;   /* (small data) */
extern int g_0045CDBC;   /* (small data) */
extern int g_0045D4A4;   /* (small data) */
extern int g_0045D4A8;   /* (small data) */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* 0x00100230, empty. */
void func_00100230(void)
{
}

/* 0x0017E0B0, 0x8 bytes, matching. A getter. */
u32 func_0017E0B0(void)
{
    return *(u8 *)&g_0045D2D0;
}

/* 0x001EA220, 0x8 bytes, matching. Empty. */
void func_001EA220(int a)
{
    (void)a;
}

/* 0x001EE3A0, 0x8 bytes, matching. Empty. */
void func_001EE3A0(u8 *o)
{
    (void)o;
}

/* 0x00229E20, 0x10 bytes, matching. A setter. */
void func_00229E20(int v)
{
    g_0045CDBC = v;
    g_0045D4A4 = 0;
    g_0045D4A8 = 0;
}

/* 0x00256300, 0x8 bytes, matching. Empty. */
void func_00256300(int *d)
{
    (void)d;
}

/* 0x002D6FA0, 0x8 bytes, matching. Empty. */
void func_002D6FA0(u8 *who, u8 *pos, int a)
{
    (void)who;
    (void)pos;
    (void)a;
}

/* 0x002D6FB0, 0x8 bytes, matching. Empty. */
void func_002D6FB0(void)
{
}

/* 0x002DAE50, 0x8 bytes, matching. Empty. */
void func_002DAE50(void)
{
}

/* 0x002DB570, 0xC bytes, matching. A setter. */
void func_002DB570(int v)
{
    g_0045D5F8 = v;
    g_0045D5FC = 0;
}

/* 0x002DB990, 0xC bytes, matching. A setter. */
void func_002DB990(int v)
{
    g_0045D5F0 = v;
    g_0045D5F4 = 0;
}

/* 0x002E52E0, 0x8 bytes, matching. A setter. */
void func_002E52E0(int v)
{
    g_0045CFB0 = v;
}

/* 0x002ED160, 0xC bytes, matching. A getter. */
int func_002ED160(void)
{
    return *(u32 *)PS2_PTR(0x007A22B8);
}

/* 0x00389090, 0xC bytes, matching. A getter. */
u32 func_00389090(void)
{
    return *(u8 *)PS2_PTR(0x007B9E5A);
}

/* 0x003890A0, 0xC bytes, matching. A getter. */
u32 func_003890A0(void)
{
    return *(u8 *)PS2_PTR(0x007B9E59);
}

/* 0x0038C7C0, 0xC bytes, matching. A getter. */
int func_0038C7C0(void)
{
    return *(u32 *)PS2_PTR(0x007B9F40);
}

/* 0x0038D330, 0x8 bytes, matching. Empty. */
void func_0038D330(void)
{
}

/* 0x0038F4A0, 0x8 bytes, matching. A getter. */
int func_0038F4A0(void)
{
    return g_0045D7D4;
}

/* 0x003F11C0, 0xC bytes, matching. Getter of the word at 0x7BFDDC. */
int func_003F11C0(void)
{
    return *(u32 *)PS2_PTR(0x007BFDDC);
}
