/*
 * wrappers.c - small functions that only call another one (tail wrappers): same parameters,
 * same result. Written from the machine code (each is addiu / sd ra / jal / nop / ld ra / jr ra).
 */

#define SW2E_FILE_WRAPPERS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

/* 0x001EABE0, 0x1C bytes, matching. */
void func_001EABE0(unsigned char * p0, int p1, int p2)
{
    func_001EA860(p0, p1, p2);
}

/* 0x0021A610, 0x1C bytes, matching. */
void func_0021A610(unsigned char *p0)
{
    func_00218FB0(PS2_ADDR(p0));
}

/* 0x002582B0, 0x1C bytes, matching. */
void func_002582B0(void)
{
    func_00258130();
}

/* 0x002A85D0, 0x1C bytes, matching. */
char * func_002A85D0(unsigned int p0)
{
    return func_002F2890(p0);
}

/* 0x002D6FC0, 0x1C bytes, matching. */
void func_002D6FC0(void)
{
    func_0020E540();
}

/* 0x002DB880, 0x1C bytes, matching. */
void func_002DB880(void)
{
    func_002D8160();
}

/* 0x0038DC20, 0x1C bytes, matching. */
void func_0038DC20(void)
{
    func_003BD7A0();
}

/* 0x0038F5C0, 0x1C bytes, matching. */
void * func_0038F5C0(void)
{
    return func_00390940();
}

/* 0x0038FDB0, 0x1C bytes, matching. */
int func_0038FDB0(void)
{
    return func_0038FB10();
}
