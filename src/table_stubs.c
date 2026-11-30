/*
 * table_stubs.c - 8-byte functions only reached through code-address tables (story event
 * conditions, AI command targets, scene and screen handlers): empty ones and ones that return
 * 0, 1 or whether their argument is non-zero. Written from the machine code by a script.
 */

#define SW2E_FILE_TABLE_STUBS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

/* 0x003178B0, 0x8 bytes, matching. Returns 0. */
int func_003178B0(void)
{
    return 0;
}

/* 0x0033EBE0, 0x8 bytes, matching. Returns 0. */
int func_0033EBE0(void)
{
    return 0;
}

/* 0x003421D0, 0x8 bytes, matching. Whether `a` is non-zero. */
int func_003421D0(unsigned int a)
{
    return a != 0;
}

/* 0x00343F90, 0x8 bytes, matching. Whether `a` is non-zero. */
int func_00343F90(unsigned int a)
{
    return a != 0;
}

/* 0x00344320, 0x8 bytes, matching. Whether `a` is non-zero. */
int func_00344320(unsigned int a)
{
    return a != 0;
}

/* 0x003456E0, 0x8 bytes, matching. Whether `a` is non-zero. */
int func_003456E0(unsigned int a)
{
    return a != 0;
}

/* 0x00345B10, 0x8 bytes, matching. Empty. */
void func_00345B10(void)
{
}

/* 0x00345F90, 0x8 bytes, matching. Empty. */
void func_00345F90(void)
{
}

/* 0x003493B0, 0x8 bytes, matching. Returns 1. */
int func_003493B0(void)
{
    return 1;
}

/* 0x003495F0, 0x8 bytes, matching. Returns 1. */
int func_003495F0(void)
{
    return 1;
}

/* 0x003496D0, 0x8 bytes, matching. Returns 1. */
int func_003496D0(void)
{
    return 1;
}

/* 0x0036E420, 0x8 bytes, matching. Empty. */
void func_0036E420(void)
{
}

/* 0x0036E540, 0x8 bytes, matching. Empty. */
void func_0036E540(void)
{
}

/* 0x0036E670, 0x8 bytes, matching. Empty. */
void func_0036E670(void)
{
}

/* 0x0036E8C0, 0x8 bytes, matching. Empty. */
void func_0036E8C0(void)
{
}

/* 0x0036EB30, 0x8 bytes, matching. Empty. */
void func_0036EB30(void)
{
}

/* 0x0036ED60, 0x8 bytes, matching. Empty. */
void func_0036ED60(void)
{
}

/* 0x0036EEA0, 0x8 bytes, matching. Empty. */
void func_0036EEA0(void)
{
}

/* 0x0036EED0, 0x8 bytes, matching. Empty. */
void func_0036EED0(void)
{
}

/* 0x0036EF90, 0x8 bytes, matching. Empty. */
void func_0036EF90(void)
{
}

/* 0x003C4050, 0x8 bytes, matching. Returns 0. */
int func_003C4050(void)
{
    return 0;
}

/* 0x003C4060, 0x8 bytes, matching. Returns 0. */
int func_003C4060(void)
{
    return 0;
}

/* 0x003C4070, 0x8 bytes, matching. Returns 0. */
int func_003C4070(void)
{
    return 0;
}

/* 0x003C4080, 0x8 bytes, matching. Returns 0. */
int func_003C4080(void)
{
    return 0;
}

/* 0x003C4090, 0x8 bytes, matching. Returns 0. */
int func_003C4090(void)
{
    return 0;
}

/* 0x003C40A0, 0x8 bytes, matching. Returns 0. */
int func_003C40A0(void)
{
    return 0;
}

/* 0x003C40B0, 0x8 bytes, matching. Returns 0. */
int func_003C40B0(void)
{
    return 0;
}

/* 0x003C40C0, 0x8 bytes, matching. Returns 0. */
int func_003C40C0(void)
{
    return 0;
}

/* 0x003C40D0, 0x8 bytes, matching. Returns 0. */
int func_003C40D0(void)
{
    return 0;
}

/* 0x003C45B0, 0x8 bytes, matching. Returns 0. */
int func_003C45B0(void)
{
    return 0;
}

/* 0x003C45C0, 0x8 bytes, matching. Returns 0. */
int func_003C45C0(void)
{
    return 0;
}

/* 0x003C4620, 0x8 bytes, matching. Returns 0. */
int func_003C4620(void)
{
    return 0;
}

/* 0x003C4630, 0x8 bytes, matching. Returns 0. */
int func_003C4630(void)
{
    return 0;
}

/* 0x003C4640, 0x8 bytes, matching. Returns 0. */
int func_003C4640(void)
{
    return 0;
}

/* 0x003C4650, 0x8 bytes, matching. Returns 0. */
int func_003C4650(void)
{
    return 0;
}

/* 0x003C4660, 0x8 bytes, matching. Returns 0. */
int func_003C4660(void)
{
    return 0;
}

/* 0x003C4670, 0x8 bytes, matching. Returns 0. */
int func_003C4670(void)
{
    return 0;
}

/* 0x003C4680, 0x8 bytes, matching. Returns 0. */
int func_003C4680(void)
{
    return 0;
}

/* 0x003C4690, 0x8 bytes, matching. Returns 0. */
int func_003C4690(void)
{
    return 0;
}

/* 0x003C46A0, 0x8 bytes, matching. Returns 0. */
int func_003C46A0(void)
{
    return 0;
}

/* 0x003C46B0, 0x8 bytes, matching. Returns 0. */
int func_003C46B0(void)
{
    return 0;
}

/* 0x003C46C0, 0x8 bytes, matching. Returns 0. */
int func_003C46C0(void)
{
    return 0;
}

/* 0x003C4870, 0x8 bytes, matching. Returns 0. */
int func_003C4870(void)
{
    return 0;
}

/* 0x003C4880, 0x8 bytes, matching. Returns 0. */
int func_003C4880(void)
{
    return 0;
}

/* 0x003C4890, 0x8 bytes, matching. Returns 0. */
int func_003C4890(void)
{
    return 0;
}

/* 0x003C4A90, 0x8 bytes, matching. Returns 0. */
int func_003C4A90(void)
{
    return 0;
}

/* 0x003C4AA0, 0x8 bytes, matching. Returns 0. */
int func_003C4AA0(void)
{
    return 0;
}

/* 0x003C4AB0, 0x8 bytes, matching. Returns 0. */
int func_003C4AB0(void)
{
    return 0;
}

/* 0x003C4AC0, 0x8 bytes, matching. Returns 0. */
int func_003C4AC0(void)
{
    return 0;
}

/* 0x003C4AD0, 0x8 bytes, matching. Returns 0. */
int func_003C4AD0(void)
{
    return 0;
}

/* 0x003C4AE0, 0x8 bytes, matching. Returns 0. */
int func_003C4AE0(void)
{
    return 0;
}

/* 0x003C4AF0, 0x8 bytes, matching. Returns 0. */
int func_003C4AF0(void)
{
    return 0;
}

/* 0x003C4B00, 0x8 bytes, matching. Returns 0. */
int func_003C4B00(void)
{
    return 0;
}

/* 0x003C4B10, 0x8 bytes, matching. Returns 0. */
int func_003C4B10(void)
{
    return 0;
}

/* 0x003C4B20, 0x8 bytes, matching. Returns 0. */
int func_003C4B20(void)
{
    return 0;
}

/* 0x003C4B30, 0x8 bytes, matching. Returns 0. */
int func_003C4B30(void)
{
    return 0;
}

/* 0x003C4B40, 0x8 bytes, matching. Returns 0. */
int func_003C4B40(void)
{
    return 0;
}

/* 0x003C4B50, 0x8 bytes, matching. Returns 0. */
int func_003C4B50(void)
{
    return 0;
}

/* 0x003C4B60, 0x8 bytes, matching. Returns 0. */
int func_003C4B60(void)
{
    return 0;
}

/* 0x003C4B70, 0x8 bytes, matching. Returns 0. */
int func_003C4B70(void)
{
    return 0;
}

/* 0x003C4B80, 0x8 bytes, matching. Returns 0. */
int func_003C4B80(void)
{
    return 0;
}

/* 0x003C4B90, 0x8 bytes, matching. Returns 0. */
int func_003C4B90(void)
{
    return 0;
}

/* 0x003C4BA0, 0x8 bytes, matching. Returns 0. */
int func_003C4BA0(void)
{
    return 0;
}

/* 0x003C4BB0, 0x8 bytes, matching. Returns 0. */
int func_003C4BB0(void)
{
    return 0;
}

/* 0x003C4BC0, 0x8 bytes, matching. Returns 0. */
int func_003C4BC0(void)
{
    return 0;
}

/* 0x003C4BD0, 0x8 bytes, matching. Returns 0. */
int func_003C4BD0(void)
{
    return 0;
}

/* 0x003C4BE0, 0x8 bytes, matching. Returns 0. */
int func_003C4BE0(void)
{
    return 0;
}

/* 0x003C4BF0, 0x8 bytes, matching. Returns 0. */
int func_003C4BF0(void)
{
    return 0;
}

/* 0x003C4C00, 0x8 bytes, matching. Returns 0. */
int func_003C4C00(void)
{
    return 0;
}

/* 0x003C4C10, 0x8 bytes, matching. Returns 0. */
int func_003C4C10(void)
{
    return 0;
}

/* 0x003C4C20, 0x8 bytes, matching. Returns 0. */
int func_003C4C20(void)
{
    return 0;
}

/* 0x003C4C30, 0x8 bytes, matching. Returns 0. */
int func_003C4C30(void)
{
    return 0;
}

/* 0x003C4C40, 0x8 bytes, matching. Returns 0. */
int func_003C4C40(void)
{
    return 0;
}

/* 0x003C4C50, 0x8 bytes, matching. Returns 0. */
int func_003C4C50(void)
{
    return 0;
}

/* 0x003C4C60, 0x8 bytes, matching. Returns 0. */
int func_003C4C60(void)
{
    return 0;
}

/* 0x003C4C70, 0x8 bytes, matching. Returns 0. */
int func_003C4C70(void)
{
    return 0;
}

/* 0x003C4C80, 0x8 bytes, matching. Returns 0. */
int func_003C4C80(void)
{
    return 0;
}

/* 0x003C4C90, 0x8 bytes, matching. Returns 0. */
int func_003C4C90(void)
{
    return 0;
}

/* 0x003C4CA0, 0x8 bytes, matching. Returns 0. */
int func_003C4CA0(void)
{
    return 0;
}

/* 0x003C4CB0, 0x8 bytes, matching. Returns 0. */
int func_003C4CB0(void)
{
    return 0;
}

/* 0x003C4CC0, 0x8 bytes, matching. Returns 0. */
int func_003C4CC0(void)
{
    return 0;
}

/* 0x003C4CD0, 0x8 bytes, matching. Returns 0. */
int func_003C4CD0(void)
{
    return 0;
}

/* 0x003C4CE0, 0x8 bytes, matching. Returns 0. */
int func_003C4CE0(void)
{
    return 0;
}

/* 0x003C4CF0, 0x8 bytes, matching. Returns 0. */
int func_003C4CF0(void)
{
    return 0;
}

/* 0x003C4D00, 0x8 bytes, matching. Returns 0. */
int func_003C4D00(void)
{
    return 0;
}

/* 0x003C4D10, 0x8 bytes, matching. Returns 0. */
int func_003C4D10(void)
{
    return 0;
}

/* 0x003C4D20, 0x8 bytes, matching. Returns 0. */
int func_003C4D20(void)
{
    return 0;
}

/* 0x003C4D30, 0x8 bytes, matching. Returns 0. */
int func_003C4D30(void)
{
    return 0;
}

/* 0x003C4D40, 0x8 bytes, matching. Returns 0. */
int func_003C4D40(void)
{
    return 0;
}

/* 0x003C4D50, 0x8 bytes, matching. Returns 0. */
int func_003C4D50(void)
{
    return 0;
}

/* 0x003C4D60, 0x8 bytes, matching. Returns 0. */
int func_003C4D60(void)
{
    return 0;
}

/* 0x003C4D70, 0x8 bytes, matching. Returns 0. */
int func_003C4D70(void)
{
    return 0;
}

/* 0x003C4D80, 0x8 bytes, matching. Returns 0. */
int func_003C4D80(void)
{
    return 0;
}

/* 0x003C4D90, 0x8 bytes, matching. Returns 0. */
int func_003C4D90(void)
{
    return 0;
}

/* 0x003C4DA0, 0x8 bytes, matching. Returns 0. */
int func_003C4DA0(void)
{
    return 0;
}

/* 0x003C4DB0, 0x8 bytes, matching. Returns 0. */
int func_003C4DB0(void)
{
    return 0;
}

/* 0x003C4DC0, 0x8 bytes, matching. Returns 0. */
int func_003C4DC0(void)
{
    return 0;
}

/* 0x003C4DD0, 0x8 bytes, matching. Returns 0. */
int func_003C4DD0(void)
{
    return 0;
}

/* 0x003C4DE0, 0x8 bytes, matching. Returns 0. */
int func_003C4DE0(void)
{
    return 0;
}

/* 0x003C4DF0, 0x8 bytes, matching. Returns 0. */
int func_003C4DF0(void)
{
    return 0;
}

/* 0x003C4E00, 0x8 bytes, matching. Returns 0. */
int func_003C4E00(void)
{
    return 0;
}

/* 0x003C4E10, 0x8 bytes, matching. Returns 0. */
int func_003C4E10(void)
{
    return 0;
}

/* 0x003C4E20, 0x8 bytes, matching. Returns 0. */
int func_003C4E20(void)
{
    return 0;
}

/* 0x003C4F10, 0x8 bytes, matching. Returns 0. */
int func_003C4F10(void)
{
    return 0;
}

/* 0x003C4F20, 0x8 bytes, matching. Returns 0. */
int func_003C4F20(void)
{
    return 0;
}

/* 0x003C4F30, 0x8 bytes, matching. Returns 0. */
int func_003C4F30(void)
{
    return 0;
}

/* 0x003C4F40, 0x8 bytes, matching. Returns 0. */
int func_003C4F40(void)
{
    return 0;
}

/* 0x003C4F50, 0x8 bytes, matching. Returns 0. */
int func_003C4F50(void)
{
    return 0;
}

/* 0x003C4F60, 0x8 bytes, matching. Returns 0. */
int func_003C4F60(void)
{
    return 0;
}

/* 0x003C4F70, 0x8 bytes, matching. Returns 0. */
int func_003C4F70(void)
{
    return 0;
}

/* 0x003C4F80, 0x8 bytes, matching. Returns 0. */
int func_003C4F80(void)
{
    return 0;
}

/* 0x003C4F90, 0x8 bytes, matching. Returns 0. */
int func_003C4F90(void)
{
    return 0;
}

/* 0x003C4FA0, 0x8 bytes, matching. Returns 0. */
int func_003C4FA0(void)
{
    return 0;
}

/* 0x003C4FB0, 0x8 bytes, matching. Returns 0. */
int func_003C4FB0(void)
{
    return 0;
}

/* 0x003C4FC0, 0x8 bytes, matching. Returns 0. */
int func_003C4FC0(void)
{
    return 0;
}

/* 0x003C4FD0, 0x8 bytes, matching. Returns 0. */
int func_003C4FD0(void)
{
    return 0;
}

/* 0x003C4FE0, 0x8 bytes, matching. Returns 0. */
int func_003C4FE0(void)
{
    return 0;
}

/* 0x003CF0A0, 0x8 bytes, matching. Returns 0. */
int func_003CF0A0(void)
{
    return 0;
}

/* 0x003CF0B0, 0x8 bytes, matching. Returns 0. */
int func_003CF0B0(void)
{
    return 0;
}

/* 0x003CF0C0, 0x8 bytes, matching. Returns 0. */
int func_003CF0C0(void)
{
    return 0;
}

/* 0x003CF0D0, 0x8 bytes, matching. Returns 0. */
int func_003CF0D0(void)
{
    return 0;
}

/* 0x003CF0E0, 0x8 bytes, matching. Returns 0. */
int func_003CF0E0(void)
{
    return 0;
}

/* 0x003CF0F0, 0x8 bytes, matching. Returns 0. */
int func_003CF0F0(void)
{
    return 0;
}

/* 0x003CF100, 0x8 bytes, matching. Returns 0. */
int func_003CF100(void)
{
    return 0;
}

/* 0x003CF110, 0x8 bytes, matching. Returns 0. */
int func_003CF110(void)
{
    return 0;
}

/* 0x003CF120, 0x8 bytes, matching. Returns 0. */
int func_003CF120(void)
{
    return 0;
}

/* 0x003CF130, 0x8 bytes, matching. Returns 0. */
int func_003CF130(void)
{
    return 0;
}

/* 0x003CF430, 0x8 bytes, matching. Returns 0. */
int func_003CF430(void)
{
    return 0;
}

/* 0x003CF440, 0x8 bytes, matching. Returns 0. */
int func_003CF440(void)
{
    return 0;
}

/* 0x003CF450, 0x8 bytes, matching. Returns 0. */
int func_003CF450(void)
{
    return 0;
}

/* 0x003CF460, 0x8 bytes, matching. Returns 0. */
int func_003CF460(void)
{
    return 0;
}

/* 0x003CF470, 0x8 bytes, matching. Returns 0. */
int func_003CF470(void)
{
    return 0;
}

/* 0x003CF480, 0x8 bytes, matching. Returns 0. */
int func_003CF480(void)
{
    return 0;
}

/* 0x003CF490, 0x8 bytes, matching. Returns 0. */
int func_003CF490(void)
{
    return 0;
}

/* 0x003CF4A0, 0x8 bytes, matching. Returns 0. */
int func_003CF4A0(void)
{
    return 0;
}

/* 0x003CF4B0, 0x8 bytes, matching. Returns 0. */
int func_003CF4B0(void)
{
    return 0;
}

/* 0x003CF4C0, 0x8 bytes, matching. Returns 0. */
int func_003CF4C0(void)
{
    return 0;
}

/* 0x003CF4D0, 0x8 bytes, matching. Returns 0. */
int func_003CF4D0(void)
{
    return 0;
}

/* 0x003CF4E0, 0x8 bytes, matching. Returns 0. */
int func_003CF4E0(void)
{
    return 0;
}

/* 0x003CF4F0, 0x8 bytes, matching. Returns 0. */
int func_003CF4F0(void)
{
    return 0;
}

/* 0x003CF5E0, 0x8 bytes, matching. Returns 0. */
int func_003CF5E0(void)
{
    return 0;
}

/* 0x003CF5F0, 0x8 bytes, matching. Returns 0. */
int func_003CF5F0(void)
{
    return 0;
}

/* 0x003CF600, 0x8 bytes, matching. Returns 0. */
int func_003CF600(void)
{
    return 0;
}

/* 0x003CF610, 0x8 bytes, matching. Returns 0. */
int func_003CF610(void)
{
    return 0;
}

/* 0x003CF620, 0x8 bytes, matching. Returns 0. */
int func_003CF620(void)
{
    return 0;
}

/* 0x003CF630, 0x8 bytes, matching. Returns 0. */
int func_003CF630(void)
{
    return 0;
}

/* 0x003CF640, 0x8 bytes, matching. Returns 0. */
int func_003CF640(void)
{
    return 0;
}

/* 0x003CF650, 0x8 bytes, matching. Returns 0. */
int func_003CF650(void)
{
    return 0;
}

/* 0x003CF660, 0x8 bytes, matching. Returns 0. */
int func_003CF660(void)
{
    return 0;
}

/* 0x003CF670, 0x8 bytes, matching. Returns 0. */
int func_003CF670(void)
{
    return 0;
}

/* 0x003CF680, 0x8 bytes, matching. Returns 0. */
int func_003CF680(void)
{
    return 0;
}

/* 0x003CF690, 0x8 bytes, matching. Returns 0. */
int func_003CF690(void)
{
    return 0;
}

/* 0x003CF6A0, 0x8 bytes, matching. Returns 0. */
int func_003CF6A0(void)
{
    return 0;
}

/* 0x003CF6B0, 0x8 bytes, matching. Returns 0. */
int func_003CF6B0(void)
{
    return 0;
}

/* 0x003CF6C0, 0x8 bytes, matching. Returns 0. */
int func_003CF6C0(void)
{
    return 0;
}

/* 0x003CF7A0, 0x8 bytes, matching. Returns 0. */
int func_003CF7A0(void)
{
    return 0;
}

/* 0x003CF7B0, 0x8 bytes, matching. Returns 0. */
int func_003CF7B0(void)
{
    return 0;
}

/* 0x003CF7C0, 0x8 bytes, matching. Returns 0. */
int func_003CF7C0(void)
{
    return 0;
}

/* 0x003CF7D0, 0x8 bytes, matching. Returns 0. */
int func_003CF7D0(void)
{
    return 0;
}

/* 0x003CF7E0, 0x8 bytes, matching. Returns 0. */
int func_003CF7E0(void)
{
    return 0;
}

/* 0x003CF910, 0x8 bytes, matching. Returns 0. */
int func_003CF910(void)
{
    return 0;
}

/* 0x003CF920, 0x8 bytes, matching. Returns 0. */
int func_003CF920(void)
{
    return 0;
}

/* 0x003CF930, 0x8 bytes, matching. Returns 0. */
int func_003CF930(void)
{
    return 0;
}

/* 0x003CFCE0, 0x8 bytes, matching. Returns 0. */
int func_003CFCE0(void)
{
    return 0;
}

/* 0x003CFCF0, 0x8 bytes, matching. Returns 0. */
int func_003CFCF0(void)
{
    return 0;
}

/* 0x003CFD00, 0x8 bytes, matching. Returns 0. */
int func_003CFD00(void)
{
    return 0;
}

/* 0x003CFD10, 0x8 bytes, matching. Returns 0. */
int func_003CFD10(void)
{
    return 0;
}

/* 0x003CFD20, 0x8 bytes, matching. Returns 0. */
int func_003CFD20(void)
{
    return 0;
}

/* 0x003CFD30, 0x8 bytes, matching. Returns 0. */
int func_003CFD30(void)
{
    return 0;
}

/* 0x003CFD40, 0x8 bytes, matching. Returns 0. */
int func_003CFD40(void)
{
    return 0;
}

/* 0x003CFD50, 0x8 bytes, matching. Returns 0. */
int func_003CFD50(void)
{
    return 0;
}

/* 0x003CFD60, 0x8 bytes, matching. Returns 0. */
int func_003CFD60(void)
{
    return 0;
}

/* 0x003CFD70, 0x8 bytes, matching. Returns 0. */
int func_003CFD70(void)
{
    return 0;
}

/* 0x003CFD80, 0x8 bytes, matching. Returns 0. */
int func_003CFD80(void)
{
    return 0;
}

/* 0x003CFD90, 0x8 bytes, matching. Returns 0. */
int func_003CFD90(void)
{
    return 0;
}

/* 0x003CFEF0, 0x8 bytes, matching. Returns 0. */
int func_003CFEF0(void)
{
    return 0;
}

/* 0x003CFF00, 0x8 bytes, matching. Returns 0. */
int func_003CFF00(void)
{
    return 0;
}

/* 0x003CFF10, 0x8 bytes, matching. Returns 0. */
int func_003CFF10(void)
{
    return 0;
}

/* 0x003CFF20, 0x8 bytes, matching. Returns 0. */
int func_003CFF20(void)
{
    return 0;
}

/* 0x003CFF30, 0x8 bytes, matching. Returns 0. */
int func_003CFF30(void)
{
    return 0;
}

/* 0x003CFF40, 0x8 bytes, matching. Returns 0. */
int func_003CFF40(void)
{
    return 0;
}

/* 0x003CFF50, 0x8 bytes, matching. Returns 0. */
int func_003CFF50(void)
{
    return 0;
}

/* 0x003CFF60, 0x8 bytes, matching. Returns 0. */
int func_003CFF60(void)
{
    return 0;
}

/* 0x003D0080, 0x8 bytes, matching. Returns 0. */
int func_003D0080(void)
{
    return 0;
}

/* 0x003D0090, 0x8 bytes, matching. Returns 0. */
int func_003D0090(void)
{
    return 0;
}

/* 0x003D00A0, 0x8 bytes, matching. Returns 0. */
int func_003D00A0(void)
{
    return 0;
}

/* 0x003D00B0, 0x8 bytes, matching. Returns 0. */
int func_003D00B0(void)
{
    return 0;
}

/* 0x003D00C0, 0x8 bytes, matching. Returns 0. */
int func_003D00C0(void)
{
    return 0;
}

/* 0x003D2F70, 0x8 bytes, matching. Returns 0. */
int func_003D2F70(void)
{
    return 0;
}
