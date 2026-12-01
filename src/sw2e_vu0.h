/*
 * sw2e_vu0.h - the VU0 coprocessor state for decompiled code that uses VU0 macro instructions.
 *
 * The game drives VU0 in macro mode (COP2 instructions inside EE code). Functions whose VU0 parts
 * were decompiled instruction by instruction keep them as C on this state: the 32 float
 * registers (vf0 = 0,0,0,1; vf31 = 1,1,1,1 as set up by 0x00117FA0), the accumulator, Q, I and
 * the integer registers. Registers keep their values between functions, as on the PS2 (some
 * functions read registers that earlier ones loaded). Each statement mirrors one VU0
 * instruction; component writes follow the instruction's destination mask.
 */
#ifndef SW2E_VU0_H
#define SW2E_VU0_H

typedef struct { float x, y, z, w; } vec4;

extern vec4 sw2e_vu0_vf[32];
extern vec4 sw2e_vu0_acc;
extern float sw2e_vu0_q, sw2e_vu0_i;
extern int sw2e_vu0_vi[16];

#define VF(n) (sw2e_vu0_vf[n])
#define VACC sw2e_vu0_acc
#define VQ sw2e_vu0_q
#define VI sw2e_vu0_i
#define VIR(n) (sw2e_vu0_vi[n])

/* lqc2 / sqc2: 16 bytes between memory and a register (PS2 layout in memory). */
#define VU_LQ(n, p) (VF(n) = *(const vec4 *)(p))
#define VU_SQ(p, n) (*(vec4 *)(p) = VF(n))

/* qmtc2 from a float value or from raw 32-bit bits (low word; the upper words are cleared). */
void sw2e_vu0_qmtc2_f(int n, float v);
void sw2e_vu0_qmtc2_u(int n, unsigned int bits);
/* The raw bits of a component (qmfc2 / cfc2 moves). */
unsigned int sw2e_vu0_bits(float v);
float sw2e_vu0_float(unsigned int bits);

/* A micro subroutine started with vcallms (sin, cos, sincos, angle: on vf1 / vf2). */
void sw2e_vcallms(int imm);

#endif
