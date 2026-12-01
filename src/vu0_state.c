/*
 * vu0_state.c - the VU0 register state used by decompiled VU0 macro code (sw2e_vu0.h), and the
 * micro subroutines the game starts with vcallms, written from what they compute (their VU0
 * microcode is not decompiled: same stand-ins as the port's pc_hw.c).
 */
#include "sw2e_vu0.h"

float sinf(float x), cosf(float x), atan2f(float y, float x);

vec4 sw2e_vu0_vf[32] = {
    { 0.0f, 0.0f, 0.0f, 1.0f }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1.0f, 1.0f, 1.0f, 1.0f },
};
vec4 sw2e_vu0_acc;
float sw2e_vu0_q, sw2e_vu0_i;
int sw2e_vu0_vi[16];

typedef union { float f; unsigned int u; } FloatBits;

void sw2e_vu0_qmtc2_f(int n, float v)
{
    if (n == 0)
        return;
    VF(n).x = v;
    VF(n).y = VF(n).z = VF(n).w = 0.0f;
}

void sw2e_vu0_qmtc2_u(int n, unsigned int bits)
{
    FloatBits b;

    b.u = bits;
    sw2e_vu0_qmtc2_f(n, b.f);
}

unsigned int sw2e_vu0_bits(float v)
{
    FloatBits b;

    b.f = v;
    return b.u;
}

float sw2e_vu0_float(unsigned int bits)
{
    FloatBits b;

    b.u = bits;
    return b.f;
}

/* 0x00 sine of vf1.x, 0x10 cosine, 0x20 both (vf1.x sine, vf2.x cosine), 0x30 the angle of
 * (vf1.x, vf2.x). Others are not known yet: they leave the registers as they are. */
void sw2e_vcallms(int imm)
{
    float a = VF(1).x;

    switch (imm) {
    case 0x00: VF(1).x = sinf(a); break;
    case 0x10: VF(1).x = cosf(a); break;
    case 0x20: VF(1).x = sinf(a); VF(2).x = cosf(a); break;
    case 0x30: VF(1).x = atan2f(a, VF(2).x); break;
    default: break;
    }
}
