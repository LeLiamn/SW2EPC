/*
 * vu1_state.h - the VU1 state used by the C translation of the game's VU1 microprograms
 * (src/vu1_*.c, blocks of the DMA list at 0x003F9680-0x00400B40).
 *
 * The translations describe what each microprogram does, instruction pair by instruction pair,
 * on this model: 32 float vector registers (vf0 = (0, 0, 0, 1) and read-only), 16 integer
 * registers (vi0 = 0), ACC, the Q / P / I registers, the MAC / status / clip flags and the 16 KB
 * of VU1 data memory (addresses in quadwords, as the microcode uses them). XGKICK and XTOP go
 * through callbacks so the model does not depend on a GS or VIF implementation. Floats are IEEE
 * C floats: the VU's non-IEEE rules (no inf/NaN, clamping) are not modelled.
 */
#ifndef VU1_STATE_H
#define VU1_STATE_H

typedef struct Vu1 Vu1;

struct Vu1 {
    float vf[32][4];                    /* x, y, z, w */
    short vi[16];
    float acc[4];
    float q, p, i;
    unsigned int mac, status, clip;     /* MAC flags, status flags, clip flags (24 bits) */
    unsigned char *mem;                 /* 16 KB data memory */
    unsigned int (*xtop)(Vu1 *vu);      /* the VIF1 TOP register (XTOP) */
    void (*xgkick)(Vu1 *vu, unsigned int qaddr);    /* sends the GIF packet at qaddr (quadwords) */
};

/* dest masks */
#define VX 8
#define VY 4
#define VZ 2
#define VW 1

/* the quadword at qaddr (address wraps at 16 KB) */
#define VU_MEM(vu, qaddr) ((float *)((vu)->mem + (((unsigned int)(qaddr) & 0x3FF) << 4)))
#define VU_IMEM(vu, qaddr) ((int *)((vu)->mem + (((unsigned int)(qaddr) & 0x3FF) << 4)))

#endif /* VU1_STATE_H */
