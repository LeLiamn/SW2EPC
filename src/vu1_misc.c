/*
 * vu1_misc.c - VU1 microprograms: unit shadows, a GS packet patch-up pass, the shadow-pass model
 * drawing, the sun flare and the weather lines.
 *
 * Translated by hand from the VU1 microcode in the executable's DMA list (see src/vu1_state.h for
 * the model). Not used by the build: the PS2 runs the real microcode and the PC port runs it
 * through its own VU1 emulation; this is the readable C form of what the programs do.
 *
 * Conventions: each instruction pair is listed with its micro address and the original upper ;
 * lower instructions, followed by the C of both halves (the lower half first when it reads a
 * register the upper half writes: both halves read the registers as they were before the pair).
 * A branch is followed by its delay pair, then the jump. Timing that the plain sequential C would
 * get wrong is handled where it matters and commented:
 *  - DIV / RSQRT results reach Q 7 / 13 cycles after the instruction; a DIV or RSQRT issued while
 *    the previous one is still running waits for it. A read of Q in that window sees the older
 *    value (kept in a local `qn` until it becomes visible).
 *  - CLIP updates the clip flags 4 cycles after the instruction; FCEQ / FCAND three pairs after a
 *    CLIP see the flags without it (kept in a local `clip_old`).
 * Everything else (VF results 4 cycles late) is interlocked by the hardware, so the sequential C is
 * exact for it.
 */

#define SW2E_FILE_VU1_MISC_C
#include "vu1_state.h"

#define VF(n) (vu->vf[n])
#define VI(n) (vu->vi[n])
#define VXYZW (VX | VY | VZ | VW)
#define ACC_D (-1)                      /* destination: the accumulator */

enum { OP_MUL, OP_MADD, OP_MSUB, OP_ADD, OP_SUB };

/* a VU quadword seen as floats or as 32-bit integers */
typedef union {
    float f[4];
    int i[4];
    unsigned int u[4];
} VuQuad;

static float vu_abs(float x)
{
    return x < 0.0f ? -x : x;
}

double sqrt(double);                   /* the C library's */

/* RSQRT takes the root of the absolute value */
static float vsqrt(float x)
{
    return (float)sqrt(vu_abs(x));
}

/* writes the components of `r` selected by `mask` to vf[d] (d = ACC_D: ACC); vf0 is read-only */
static void vwrite(Vu1 *vu, int d, const VuQuad *r, int mask)
{
    VuQuad *dst;

    if (d == 0)
        return;
    dst = (VuQuad *)(d < 0 ? vu->acc : vu->vf[d]);
    if (mask & VX)
        dst->u[0] = r->u[0];
    if (mask & VY)
        dst->u[1] = r->u[1];
    if (mask & VZ)
        dst->u[2] = r->u[2];
    if (mask & VW)
        dst->u[3] = r->u[3];
}

/* FMAC operation on vf[s] and the vector t: MUL s*t, MADD ACC+s*t, MSUB ACC-s*t, ADD s+t, SUB s-t */
static void vfop(Vu1 *vu, int op, int d, int s, const float *t, int mask)
{
    VuQuad r;
    int k;

    for (k = 0; k < 4; k++) {
        float a = vu->vf[s][k];

        switch (op) {
        case OP_MUL:
            r.f[k] = a * t[k];
            break;
        case OP_MADD:
            r.f[k] = vu->acc[k] + a * t[k];
            break;
        case OP_MSUB:
            r.f[k] = vu->acc[k] - a * t[k];
            break;
        case OP_ADD:
            r.f[k] = a + t[k];
            break;
        default:
            r.f[k] = a - t[k];
            break;
        }
    }
    vwrite(vu, d, &r, mask);
}

/* vector form: OP.dest vf[d], vf[s], vf[t] */
static void vfv(Vu1 *vu, int op, int d, int s, int t, int mask)
{
    float tv[4];
    int k;

    for (k = 0; k < 4; k++)
        tv[k] = vu->vf[t][k];
    vfop(vu, op, d, s, tv, mask);
}

/* broadcast form: OPbc.dest vf[d], vf[s], b (b = a field of a register, Q or I) */
static void vfb(Vu1 *vu, int op, int d, int s, float b, int mask)
{
    float tv[4];

    tv[0] = b;
    tv[1] = b;
    tv[2] = b;
    tv[3] = b;
    vfop(vu, op, d, s, tv, mask);
}

/* OPMULA.xyz ACC, vf[s], vf[t]: the first half of a cross product */
static void vopmula(Vu1 *vu, int s, int t)
{
    float *a = vu->vf[s], *b = vu->vf[t];
    float x = a[1] * b[2], y = a[2] * b[0], z = a[0] * b[1];

    vu->acc[0] = x;
    vu->acc[1] = y;
    vu->acc[2] = z;
}

/* OPMSUB.xyz vf[d], vf[s], vf[t]: d = ACC - the crossed products (with OPMULA: cross product) */
static void vopmsub(Vu1 *vu, int d, int s, int t)
{
    float *a = vu->vf[s], *b = vu->vf[t];
    VuQuad r;

    r.f[0] = vu->acc[0] - a[1] * b[2];
    r.f[1] = vu->acc[1] - a[2] * b[0];
    r.f[2] = vu->acc[2] - a[0] * b[1];
    r.f[3] = 0.0f;
    vwrite(vu, d, &r, VX | VY | VZ);
}

/* CLIPw.xyz vf[s], vf[t]w: shifts the 6 judgement bits of vf[s] against |vf[t]w| into the flags */
static void vclip(Vu1 *vu, int s, int t)
{
    float *v = vu->vf[s];
    float w = vu_abs(vu->vf[t][3]);
    unsigned int bits = 0;

    if (v[0] > w)
        bits |= 0x01;
    if (v[0] < -w)
        bits |= 0x02;
    if (v[1] > w)
        bits |= 0x04;
    if (v[1] < -w)
        bits |= 0x08;
    if (v[2] > w)
        bits |= 0x10;
    if (v[2] < -w)
        bits |= 0x20;
    vu->clip = ((vu->clip << 6) | bits) & 0xFFFFFF;
}

/* FTOI0 / FTOI4: float to fixed point with 0 / 4 fraction bits (truncated) */
static void vftoi(Vu1 *vu, int t, int s, int mask, float scale)
{
    VuQuad r;
    int k;

    for (k = 0; k < 4; k++)
        r.i[k] = (int)(vu->vf[s][k] * scale);
    vwrite(vu, t, &r, mask);
}

#define vftoi0(vu, t, s, mask) vftoi(vu, t, s, mask, 1.0f)
#define vftoi4(vu, t, s, mask) vftoi(vu, t, s, mask, 16.0f)

/* ITOF0: 32-bit integers to floats */
static void vitof0(Vu1 *vu, int t, int s, int mask)
{
    VuQuad r;
    int k;

    for (k = 0; k < 4; k++)
        r.f[k] = (float)((VuQuad *)vu->vf[s])->i[k];
    vwrite(vu, t, &r, mask);
}

/* LQ.dest vf[t], (qaddr) */
static void vlq(Vu1 *vu, int t, int qaddr, int mask)
{
    vwrite(vu, t, (VuQuad *)VU_MEM(vu, qaddr), mask);
}

/* SQ.dest vf[s], (qaddr) */
static void vsq(Vu1 *vu, int s, int qaddr, int mask)
{
    VuQuad *dst = (VuQuad *)VU_MEM(vu, qaddr);
    VuQuad *src = (VuQuad *)vu->vf[s];

    if (mask & VX)
        dst->u[0] = src->u[0];
    if (mask & VY)
        dst->u[1] = src->u[1];
    if (mask & VZ)
        dst->u[2] = src->u[2];
    if (mask & VW)
        dst->u[3] = src->u[3];
}

/* ILW / ILWR: the low 16 bits of field `c` of the quadword */
static short vilw(Vu1 *vu, int qaddr, int c)
{
    return (short)(VU_IMEM(vu, qaddr)[c] & 0xFFFF);
}

/* ISW / ISWR: field `c` of the quadword = the 16-bit value, zero-extended */
static void visw(Vu1 *vu, short v, int qaddr, int c)
{
    VU_IMEM(vu, qaddr)[c] = (unsigned short)v;
}

/* MTIR: the low 16 bits of field `c` of vf[s] */
static short vmtir(Vu1 *vu, int s, int c)
{
    return (short)(((VuQuad *)vu->vf[s])->u[c] & 0xFFFF);
}

/* MFIR.dest vf[t], vi: the sign-extended 16-bit value as a 32-bit integer */
static void vmfir(Vu1 *vu, int t, short v, int mask)
{
    VuQuad r;

    r.i[0] = r.i[1] = r.i[2] = r.i[3] = v;
    vwrite(vu, t, &r, mask);
}

/* vf0 = (0, 0, 0, 1) and vi0 = 0, whatever the caller left there */
static void vu_reset_zero(Vu1 *vu)
{
    vu->vf[0][0] = 0.0f;
    vu->vf[0][1] = 0.0f;
    vu->vf[0][2] = 0.0f;
    vu->vf[0][3] = 1.0f;
    vu->vi[0] = 0;
}

/* 0x003FC870, 0x280 bytes. VU1 block: the unit shadow (sent by func_001794D0 with the matrices
 * `a` and `b` at 12-15 and 16-19, then 15 quadwords of VIF codes from 0x4066F0 and MSCAL 0).
 * Input at TOP: rows 0-3 = the shadow's local matrix, row 4 = (?, ?, alpha scale, w word);
 * fixed data: 20 = the GIF tag, 21 / 22 = the centre and edge colours, 23 = a depth bias,
 * 24.. = the points (the centre first). The local matrix is combined with matrix `a`
 * (vf20-vf23); each point is transformed, clip-tested, divided by w, mapped by matrix `b`
 * (vf24-vf27, w taken as 1) and biased in z. Output at TOP+0x64: the GIF tag, the centre colour
 * (alpha scaled, FTOI0), then per point XYZ (FTOI4, the w word of row 4) and the edge colour,
 * for the points 24-33 (a fan). The packet is kicked only when no point was clipped: a point
 * outside the clip volume (seen in the last four judgements) ends the program with nothing
 * drawn. Only entry 0 (MSCAL 0) is used. */
void vu1_block_003FC870(Vu1 *vu, int entry)
{
    int br;
    unsigned int clip_old;

    (void)entry;
    vu_reset_zero(vu);
    /* 000 NOP ; XTOP vi08 */
    VI(8) = (short)vu->xtop(vu);
    /* 001 NOP ; LQ.xyzw vf01, 0(vi08) */
    vlq(vu, 1, VI(8), VXYZW);
    /* 002 NOP ; LQ.xyzw vf02, 1(vi08) */
    vlq(vu, 2, VI(8) + 1, VXYZW);
    /* 003 NOP ; LQ.xyzw vf03, 2(vi08) */
    vlq(vu, 3, VI(8) + 2, VXYZW);
    /* 004 NOP ; LQ.xyzw vf04, 3(vi08) */
    vlq(vu, 4, VI(8) + 3, VXYZW);
    /* 005 NOP ; LQ.xyzw vf05, 12(vi00) */
    vlq(vu, 5, 12, VXYZW);
    /* 006 NOP ; LQ.xyzw vf06, 13(vi00) */
    vlq(vu, 6, 13, VXYZW);
    /* 007 NOP ; LQ.xyzw vf07, 14(vi00) */
    vlq(vu, 7, 14, VXYZW);
    /* 008 NOP ; LQ.xyzw vf08, 15(vi00) */
    vlq(vu, 8, 15, VXYZW);
    /* 009 MULAx.xyzw ACC, vf05, vf01x ; LQ.xyzw vf24, 16(vi00) */
    vfb(vu, OP_MUL, ACC_D, 5, VF(1)[0], VXYZW);
    vlq(vu, 24, 16, VXYZW);
    /* 00A MADDAy.xyzw ACC, vf06, vf01y ; LQ.xyzw vf25, 17(vi00) */
    vfb(vu, OP_MADD, ACC_D, 6, VF(1)[1], VXYZW);
    vlq(vu, 25, 17, VXYZW);
    /* 00B MADDAz.xyzw ACC, vf07, vf01z ; LQ.xyzw vf26, 18(vi00) */
    vfb(vu, OP_MADD, ACC_D, 7, VF(1)[2], VXYZW);
    vlq(vu, 26, 18, VXYZW);
    /* 00C MADDw.xyzw vf20, vf08, vf01w ; LQ.xyzw vf27, 19(vi00) */
    vfb(vu, OP_MADD, 20, 8, VF(1)[3], VXYZW);
    vlq(vu, 27, 19, VXYZW);
    /* 00D MULAx.xyzw ACC, vf05, vf02x ; LQ.xyzw vf11, 4(vi08) */
    vfb(vu, OP_MUL, ACC_D, 5, VF(2)[0], VXYZW);
    vlq(vu, 11, VI(8) + 4, VXYZW);
    /* 00E MADDAy.xyzw ACC, vf06, vf02y ; LQ.xyzw vf31, 20(vi00) */
    vfb(vu, OP_MADD, ACC_D, 6, VF(2)[1], VXYZW);
    vlq(vu, 31, 20, VXYZW);
    /* 00F MADDAz.xyzw ACC, vf07, vf02z ; IADDIU vi02, vi00, 0xA */
    vfb(vu, OP_MADD, ACC_D, 7, VF(2)[2], VXYZW);
    VI(2) = 0xA;
    /* 010 MADDw.xyzw vf21, vf08, vf02w ; IADDIU vi05, vi00, 0x18 */
    vfb(vu, OP_MADD, 21, 8, VF(2)[3], VXYZW);
    VI(5) = 0x18;
    /* 011 MULAx.xyzw ACC, vf05, vf03x ; IADDIU vi10, vi08, 0x64 */
    vfb(vu, OP_MUL, ACC_D, 5, VF(3)[0], VXYZW);
    VI(10) = (short)(VI(8) + 0x64);
    /* 012 MADDAy.xyzw ACC, vf06, vf03y ; SQI.xyzw vf31, (vi10++) */
    vfb(vu, OP_MADD, ACC_D, 6, VF(3)[1], VXYZW);
    vsq(vu, 31, VI(10)++, VXYZW);
    /* 013 MADDAz.xyzw ACC, vf07, vf03z ; LQ.xyzw vf01, 21(vi00) */
    vfb(vu, OP_MADD, ACC_D, 7, VF(3)[2], VXYZW);
    vlq(vu, 1, 21, VXYZW);
    /* 014 MADDw.xyzw vf22, vf08, vf03w ; LQI.xyzw vf10, (vi05++) */
    vfb(vu, OP_MADD, 22, 8, VF(3)[3], VXYZW);
    vlq(vu, 10, VI(5)++, VXYZW);
    /* 015 MULAx.xyzw ACC, vf05, vf04x ; LQ.xyzw vf02, 22(vi00) */
    vfb(vu, OP_MUL, ACC_D, 5, VF(4)[0], VXYZW);
    vlq(vu, 2, 22, VXYZW);
    /* 016 MADDAy.xyzw ACC, vf06, vf04y ; LQ.xyzw vf28, 23(vi00) */
    vfb(vu, OP_MADD, ACC_D, 6, VF(4)[1], VXYZW);
    vlq(vu, 28, 23, VXYZW);
    /* 017 MADDAz.xyzw ACC, vf07, vf04z ; FCSET 0x000000 */
    vfb(vu, OP_MADD, ACC_D, 7, VF(4)[2], VXYZW);
    vu->clip = 0x0;
    /* 018 MADDw.xyzw vf23, vf08, vf04w ; LQI.xyzw vf03, (vi05++) */
    vfb(vu, OP_MADD, 23, 8, VF(4)[3], VXYZW);
    vlq(vu, 3, VI(5)++, VXYZW);
    /* 019 MULz.w vf01, vf01, vf11z ; MTIR vi12, vf11w */
    vfb(vu, OP_MUL, 1, 1, VF(11)[2], VW);
    VI(12) = vmtir(vu, 11, 3);
    /* 01A MULz.w vf02, vf02, vf11z ; NOP */
    vfb(vu, OP_MUL, 2, 2, VF(11)[2], VW);
    /* 01B MULAx.xyzw ACC, vf20, vf10x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 20, VF(10)[0], VXYZW);
    /* 01C MADDAy.xyzw ACC, vf21, vf10y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(10)[1], VXYZW);
    /* 01D MADDAz.xyzw ACC, vf22, vf10z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 22, VF(10)[2], VXYZW);
    /* 01E MADDw.xyzw vf04, vf23, vf10w ; NOP */
    vfb(vu, OP_MADD, 4, 23, VF(10)[3], VXYZW);
    /* 01F FTOI0.xyzw vf01, vf01 ; NOP */
    vftoi0(vu, 1, 1, VXYZW);
    /* 020 FTOI0.xyzw vf02, vf02 ; NOP */
    vftoi0(vu, 2, 2, VXYZW);
    /* 022 CLIPw.xyz vf04, vf04w ; DIV Q, vf00w, vf04w (the centre point) */
    clip_old = vu->clip;
    vclip(vu, 4, 4);
    vu->q = VF(0)[3] / VF(4)[3];
    /* 023 NOP ; SQI.xyzw vf01, (vi10++) */
    vsq(vu, 1, VI(10)++, VXYZW);
    /* 025 NOP ; FCEQ vi01, 0x000000: three pairs after the CLIP, the flags do not hold it yet
     * (they are still 0 from 017), so vi01 = 1 here; the centre point's judgement is tested with
     * the next ones at 036. */
    VI(1) = (clip_old == 0x0);
    /* per point: */
L_0x026:
    /* 026 NOP ; IBEQ vi01, vi00, 0x048 (a point clipped: stop, nothing kicked) */
    br = VI(1) == 0;
    if (br)
        goto L_0x048;
    /* 029 MULq.xyzw vf07, vf04, Q ; NOP (Q of the DIV 7 pairs before) */
    vfb(vu, OP_MUL, 7, 4, vu->q, VXYZW);
    /* 02A MULAx.xyzw ACC, vf20, vf03x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 20, VF(3)[0], VXYZW);
    /* 02B MADDAy.xyzw ACC, vf21, vf03y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(3)[1], VXYZW);
    /* 02C MADDAz.xyzw ACC, vf22, vf03z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 22, VF(3)[2], VXYZW);
    /* 02D MADDw.xyzw vf04, vf23, vf00w ; NOP */
    vfb(vu, OP_MADD, 4, 23, VF(0)[3], VXYZW);
    /* 02E MULAx.xyzw ACC, vf24, vf07x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 24, VF(7)[0], VXYZW);
    /* 02F MADDAy.xyzw ACC, vf25, vf07y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 25, VF(7)[1], VXYZW);
    /* 030 MADDAz.xyzw ACC, vf26, vf07z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 26, VF(7)[2], VXYZW);
    /* 031 MADDw.xyzw vf05, vf27, vf00w ; DIV Q, vf00w, vf04w */
    vfb(vu, OP_MADD, 5, 27, VF(0)[3], VXYZW);
    vu->q = VF(0)[3] / VF(4)[3];
    /* 032 CLIPw.xyz vf04, vf04w ; NOP */
    vclip(vu, 4, 4);
    /* 035 ADD.z vf05, vf05, vf28 ; NOP */
    vfv(vu, OP_ADD, 5, 5, 28, VZ);
    /* 036 NOP ; FCEQ vi01, 0x000000 */
    VI(1) = (vu->clip == 0x0);
    /* 039 FTOI4.xyzw vf05, vf05 ; NOP */
    vftoi4(vu, 5, 5, VXYZW);
    /* 03D NOP ; SQ.xyzw vf05, 0(vi10) */
    vsq(vu, 5, VI(10), VXYZW);
    /* 03E NOP ; IADDI vi02, vi02, -1 */
    VI(2) = (short)(VI(2) + -1);
    /* 03F NOP ; SQ.xyzw vf02, 1(vi10) */
    vsq(vu, 2, VI(10) + 1, VXYZW);
    /* 041 NOP ; ISW.w vi12, 0(vi10) */
    visw(vu, VI(12), VI(10), 3);
    /* 042 NOP ; IADDIU vi10, vi10, 0x2 */
    VI(10) = (short)(VI(10) + 0x2);
    /* 043 NOP ; IBNE vi02, vi00, 0x026 */
    br = VI(2) != 0;
    /* 044 NOP ; LQI.xyzw vf03, (vi05++) */
    vlq(vu, 3, VI(5)++, VXYZW);
    if (br)
        goto L_0x026;
    /* 045 NOP ; IADDIU vi11, vi08, 0x64 */
    VI(11) = (short)(VI(8) + 0x64);
    /* 046 NOP ; XGKICK vi11 */
    vu->xgkick(vu, (unsigned short)VI(11));
L_0x048:
    /* 048 [E] NOP ; NOP */
    return;

}

/* 0x003FCAF0, 0x3C0 bytes. VU1 block: textured triangle strips in 3D (sent by func_0021A4A0,
 * MSCAL 0 then one MSCNT per batch). Fixed data: 0-3 = the projection matrix (vf28-vf31), 4-7 =
 * the clip matrix (vf24-vf27), 8-11 = the local-to-world matrix (vf20-vf23), 12 = (normal
 * w word, ADC w word, ?, alpha scale), 24 = the GIF tag (NLOOP = vertex count), vertices from 25,
 * three quadwords each (ST, RGBA as integers, position). Output at TOP: the GIF tag, then per
 * vertex STQ (s/w, t/w, 1/w), RGBA (alpha scaled by 12.w) and XYZ (FTOI4 of the projected point)
 * with the w word of 12.x; a vertex outside the clip volume and the next two get the w word of
 * 12.y instead (the ADC bit: no triangle drawn with it). Then XGKICK. Entry 0x003 (or 0x070,
 * which branches there) runs one batch; entry 0 does nothing. */
void vu1_block_003FCAF0(Vu1 *vu, int entry)
{
    int br;

    vu_reset_zero(vu);
    switch (entry) {
    case 0x003:
        goto L_0x003;
    case 0x070:
        goto L_0x070;
    default:
        break;
    }
    /* program 0 (MSCAL 0): only loads the code */
    /* 001 [E] NOP ; NOP */
    return;
    /* program 1 (MSCNT), once per input batch */
L_0x003:
    /* 003 NOP ; XTOP vi02 */
    VI(2) = (short)vu->xtop(vu);
    /* 004 NOP ; LQ.xyzw vf01, 24(vi00) */
    vlq(vu, 1, 24, VXYZW);
    /* 005 NOP ; LQ.xyzw vf02, 12(vi00) */
    vlq(vu, 2, 12, VXYZW);
    /* 006 NOP ; IADDIU vi05, vi02, 0x1 */
    VI(5) = (short)(VI(2) + 0x1);
    /* 007 NOP ; IADDIU vi06, vi00, 0x19 */
    VI(6) = 0x19;
    /* 008 NOP ; IADDIU vi07, vi00, 0x0 */
    VI(7) = 0x0;
    /* 009 NOP ; IADDIU vi10, vi02, 0x0 */
    VI(10) = (short)(VI(2) + 0x0);
    /* 00A NOP ; IADDIU vi15, vi00, 0x3FFF */
    VI(15) = 0x3FFF;
    /* 00B NOP ; MTIR vi14, vf01x */
    VI(14) = vmtir(vu, 1, 0);
    /* 00C NOP ; IAND vi04, vi14, vi15 */
    VI(4) = (short)(VI(14) & VI(15));
    /* 00D NOP ; LQ.xyzw vf20, 8(vi00) */
    vlq(vu, 20, 8, VXYZW);
    /* 00E NOP ; LQ.xyzw vf21, 9(vi00) */
    vlq(vu, 21, 9, VXYZW);
    /* 00F NOP ; LQ.xyzw vf22, 10(vi00) */
    vlq(vu, 22, 10, VXYZW);
    /* 010 NOP ; LQ.xyzw vf23, 11(vi00) */
    vlq(vu, 23, 11, VXYZW);
    /* 011 NOP ; LQ.xyzw vf28, 0(vi00) */
    vlq(vu, 28, 0, VXYZW);
    /* 012 NOP ; LQ.xyzw vf29, 1(vi00) */
    vlq(vu, 29, 1, VXYZW);
    /* 013 NOP ; LQ.xyzw vf30, 2(vi00) */
    vlq(vu, 30, 2, VXYZW);
    /* 014 NOP ; LQ.xyzw vf31, 3(vi00) */
    vlq(vu, 31, 3, VXYZW);
    /* 015 NOP ; LQ.xyzw vf24, 4(vi00) */
    vlq(vu, 24, 4, VXYZW);
    /* 016 NOP ; LQ.xyzw vf25, 5(vi00) */
    vlq(vu, 25, 5, VXYZW);
    /* 017 NOP ; LQ.xyzw vf26, 6(vi00) */
    vlq(vu, 26, 6, VXYZW);
    /* 018 NOP ; LQ.xyzw vf27, 7(vi00) */
    vlq(vu, 27, 7, VXYZW);
    /* 019 NOP ; SQ.xyzw vf01, 0(vi02) */
    vsq(vu, 1, VI(2), VXYZW);
    /* 01A NOP ; MTIR vi14, vf02x */
    VI(14) = vmtir(vu, 2, 0);
    /* 01B NOP ; MTIR vi15, vf02y */
    VI(15) = vmtir(vu, 2, 1);
L_0x01C:
    /* 01C NOP ; LQ.xyzw vf16, 2(vi06) */
    vlq(vu, 16, VI(6) + 2, VXYZW);
    /* 01D NOP ; LQ.xyzw vf17, 0(vi06) */
    vlq(vu, 17, VI(6), VXYZW);
    /* 01E NOP ; LQ.xyzw vf18, 1(vi06) */
    vlq(vu, 18, VI(6) + 1, VXYZW);
    /* 020 MULAx.xyzw ACC, vf20, vf16x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 20, VF(16)[0], VXYZW);
    /* 021 MADDAy.xyzw ACC, vf21, vf16y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(16)[1], VXYZW);
    /* 022 MADDAz.xyzw ACC, vf22, vf16z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 22, VF(16)[2], VXYZW);
    /* 023 MADDw.xyzw vf16, vf23, vf16w ; NOP */
    vfb(vu, OP_MADD, 16, 23, VF(16)[3], VXYZW);
    /* 024 ITOF0.xyzw vf18, vf18 ; NOP */
    vitof0(vu, 18, 18, VXYZW);
    /* 027 MULAx.xyzw ACC, vf28, vf16x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 28, VF(16)[0], VXYZW);
    /* 028 MADDAy.xyzw ACC, vf29, vf16y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 29, VF(16)[1], VXYZW);
    /* 029 MADDAz.xyzw ACC, vf30, vf16z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 30, VF(16)[2], VXYZW);
    /* 02A MADDw.xyzw vf19, vf31, vf16w ; NOP */
    vfb(vu, OP_MADD, 19, 31, VF(16)[3], VXYZW);
    /* 02B MULw.w vf18, vf18, vf02w ; NOP */
    vfb(vu, OP_MUL, 18, 18, VF(2)[3], VW);
    /* 02E MULAx.xyzw ACC, vf24, vf16x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 24, VF(16)[0], VXYZW);
    /* 02F MADDAy.xyzw ACC, vf25, vf16y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 25, VF(16)[1], VXYZW);
    /* 030 MADDAz.xyzw ACC, vf26, vf16z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 26, VF(16)[2], VXYZW);
    /* 031 MADDw.xyzw vf15, vf27, vf16w ; NOP */
    vfb(vu, OP_MADD, 15, 27, VF(16)[3], VXYZW);
    /* 032 FTOI0.xyzw vf18, vf18 ; DIV Q, vf00w, vf19w */
    vftoi0(vu, 18, 18, VXYZW);
    vu->q = VF(0)[3] / VF(19)[3];
    /* 035 CLIPw.xyz vf15, vf15w ; NOP */
    vclip(vu, 15, 15);
    /* 039 ADDq.z vf17, vf00, Q ; FCAND vi01, 0x00003F */
    vfb(vu, OP_ADD, 17, 0, vu->q, VZ);
    VI(1) = (vu->clip & 0x3F) != 0;
    /* 03D MULz.xyzw vf19, vf19, vf17z ; NOP */
    vfb(vu, OP_MUL, 19, 19, VF(17)[2], VXYZW);
    /* 03E MULz.xy vf17, vf17, vf17z ; NOP */
    vfb(vu, OP_MUL, 17, 17, VF(17)[2], VX|VY);
    /* 041 FTOI4.xyzw vf19, vf19 ; ISW.w vi14, 2(vi05) */
    vftoi4(vu, 19, 19, VXYZW);
    visw(vu, VI(14), VI(5) + 2, 3);
    /* 043 NOP ; SQ.xyzw vf18, 1(vi05) */
    vsq(vu, 18, VI(5) + 1, VXYZW);
    /* 044 NOP ; SQ.xyzw vf17, 0(vi05) */
    vsq(vu, 17, VI(5), VXYZW);
    /* 045 NOP ; SQ.xyz vf19, 2(vi05) */
    vsq(vu, 19, VI(5) + 2, VX|VY|VZ);
    /* 048 NOP ; IADDI vi04, vi04, -1 */
    VI(4) = (short)(VI(4) + -1);
    /* 049 NOP ; IBNE vi01, vi00, 0x053 */
    br = VI(1) != 0;
    if (br)
        goto L_0x053;
    /* 04B NOP ; IBNE vi07, vi00, 0x05D */
    br = VI(7) != 0;
    if (br)
        goto L_0x05D;
    /* 04D NOP ; IADDIU vi06, vi06, 0x3 */
    VI(6) = (short)(VI(6) + 0x3);
    /* 04E NOP ; IADDIU vi05, vi05, 0x3 */
    VI(5) = (short)(VI(5) + 0x3);
    /* 04F NOP ; IBNE vi04, vi00, 0x01C */
    br = VI(4) != 0;
    if (br)
        goto L_0x01C;
    /* 051 NOP ; B 0x067 */
    goto L_0x067;
L_0x053:
    /* 053 NOP ; IADDIU vi07, vi00, 0x2 */
    VI(7) = 0x2;
    /* 054 NOP ; ISW.w vi15, 2(vi05) */
    visw(vu, VI(15), VI(5) + 2, 3);
    /* 057 NOP ; IADDIU vi06, vi06, 0x3 */
    VI(6) = (short)(VI(6) + 0x3);
    /* 058 NOP ; IADDIU vi05, vi05, 0x3 */
    VI(5) = (short)(VI(5) + 0x3);
    /* 059 NOP ; IBNE vi04, vi00, 0x01C */
    br = VI(4) != 0;
    if (br)
        goto L_0x01C;
    /* 05B NOP ; B 0x067 */
    goto L_0x067;
L_0x05D:
    /* 05D NOP ; IADDI vi07, vi07, -1 */
    VI(7) = (short)(VI(7) + -1);
    /* 05E NOP ; ISW.w vi15, 2(vi05) */
    visw(vu, VI(15), VI(5) + 2, 3);
    /* 061 NOP ; IADDIU vi06, vi06, 0x3 */
    VI(6) = (short)(VI(6) + 0x3);
    /* 062 NOP ; IADDIU vi05, vi05, 0x3 */
    VI(5) = (short)(VI(5) + 0x3);
    /* 063 NOP ; IBNE vi04, vi00, 0x01C */
    br = VI(4) != 0;
    if (br)
        goto L_0x01C;
    /* 065 NOP ; B 0x067 */
    goto L_0x067;
L_0x067:
    /* 067 NOP ; XGKICK vi10 */
    vu->xgkick(vu, (unsigned short)VI(10));
    /* 06E [E] NOP ; NOP */
    return;
L_0x070:
    /* 070 NOP ; B 0x003 (MSCNT entry: back to the start of program 1) */
    goto L_0x003;

}

/* 0x003FCEB0, 0x8C0 bytes. VU1 block: textured quads placed in 3D, optionally turned to the
 * camera (set up by func_001CC580: camera matrices at 6-9 (vf20-vf23) and 10-13 (clip matrix,
 * vf24-vf27), camera points at 14 / 15, three rows at 16-18; MSCAL 0, then one MSCNT per batch).
 * The switches at 23 (x, y, z) choose the placement matrix vf28-vf31: rows 19-22 by default,
 * 16 / 17 / 18 / 22 (x), 16 / 4 / 18 / 22 (y) or 0-3 (z); 24.x = the number of quads, 24.y the
 * alpha scale, 24.w the GIF w word. Each quad at TOP takes 0x12 quadwords: 0-2 = its axis rows,
 * 3 = its centre, 4 = mode switches (x: axes = rows 16 / 4 / 18 scaled by the quad rows, y: the
 * same with row 17, z: turn the quad round its second axis to face the camera, using the camera
 * points 14 / 15 and two normalised cross products, w: keep the quad's own rows), 5 = the GIF
 * packet, then four vertices of three quadwords (STQ, RGBA, XYZ). The program builds the quad's
 * matrix, multiplies it by the camera matrix, projects the four corners, writes STQ (s/w, t/w,
 * 1/w), the colour (alpha scaled, FTOI0) and XYZ (FTOI4) with the w word of 24.w, and kicks the
 * quad unless one of its four corners is outside the clip volume. Entry 0x003 (or 0x110, which
 * branches there) runs one batch; entry 0 does nothing. */
void vu1_block_003FCEB0(Vu1 *vu, int entry)
{
    int br;
    float qn;

    vu_reset_zero(vu);
    switch (entry) {
    case 0x003:
        goto L_0x003;
    case 0x110:
        goto L_0x110;
    default:
        break;
    }
    /* program 0 (MSCAL 0): only loads the code */
    /* 001 [E] NOP ; NOP */
    return;
    /* program 1 (MSCNT), once per input batch: pick the matrix set from the switches at 23 */
L_0x003:
    /* 003 NOP ; IADDIU vi11, vi00, 0x17 */
    VI(11) = 0x17;
    /* 004 NOP ; ILWR.x vi12, (vi11) */
    VI(12) = vilw(vu, VI(11), 0);
    /* 005 NOP ; ILWR.y vi13, (vi11) */
    VI(13) = vilw(vu, VI(11), 1);
    /* 006 NOP ; IBNE vi12, vi00, 0x011 */
    br = VI(12) != 0;
    /* 007 NOP ; ILWR.z vi14, (vi11) */
    VI(14) = vilw(vu, VI(11), 2);
    if (br)
        goto L_0x011;
    /* 008 NOP ; IBNE vi13, vi00, 0x018 */
    br = VI(13) != 0;
    /* 009 NOP ; LQ.xyzw vf24, 10(vi00) */
    vlq(vu, 24, 10, VXYZW);
    if (br)
        goto L_0x018;
    /* 00A NOP ; IBNE vi14, vi00, 0x01E */
    br = VI(14) != 0;
    /* 00B NOP ; LQ.xyzw vf25, 11(vi00) */
    vlq(vu, 25, 11, VXYZW);
    if (br)
        goto L_0x01E;
    /* 00C NOP ; LQ.xyzw vf28, 19(vi00) */
    vlq(vu, 28, 19, VXYZW);
    /* 00D NOP ; LQ.xyzw vf29, 20(vi00) */
    vlq(vu, 29, 20, VXYZW);
    /* 00E NOP ; LQ.xyzw vf30, 21(vi00) */
    vlq(vu, 30, 21, VXYZW);
    /* 00F NOP ; B 0x022 */
    /* 010 NOP ; LQ.xyzw vf31, 22(vi00) */
    vlq(vu, 31, 22, VXYZW);
    goto L_0x022;
L_0x011:
    /* 011 NOP ; LQ.xyzw vf24, 10(vi00) */
    vlq(vu, 24, 10, VXYZW);
    /* 012 NOP ; LQ.xyzw vf25, 11(vi00) */
    vlq(vu, 25, 11, VXYZW);
    /* 013 NOP ; LQ.xyzw vf28, 16(vi00) */
    vlq(vu, 28, 16, VXYZW);
    /* 014 NOP ; LQ.xyzw vf29, 17(vi00) */
    vlq(vu, 29, 17, VXYZW);
    /* 015 NOP ; LQ.xyzw vf30, 18(vi00) */
    vlq(vu, 30, 18, VXYZW);
    /* 016 NOP ; B 0x022 */
    /* 017 NOP ; LQ.xyzw vf31, 22(vi00) */
    vlq(vu, 31, 22, VXYZW);
    goto L_0x022;
L_0x018:
    /* 018 NOP ; LQ.xyzw vf25, 11(vi00) */
    vlq(vu, 25, 11, VXYZW);
    /* 019 NOP ; LQ.xyzw vf28, 16(vi00) */
    vlq(vu, 28, 16, VXYZW);
    /* 01A NOP ; LQ.xyzw vf29, 4(vi00) */
    vlq(vu, 29, 4, VXYZW);
    /* 01B NOP ; LQ.xyzw vf30, 18(vi00) */
    vlq(vu, 30, 18, VXYZW);
    /* 01C NOP ; B 0x022 */
    /* 01D NOP ; LQ.xyzw vf31, 22(vi00) */
    vlq(vu, 31, 22, VXYZW);
    goto L_0x022;
L_0x01E:
    /* 01E NOP ; LQ.xyzw vf28, 0(vi00) */
    vlq(vu, 28, 0, VXYZW);
    /* 01F NOP ; LQ.xyzw vf29, 1(vi00) */
    vlq(vu, 29, 1, VXYZW);
    /* 020 NOP ; LQ.xyzw vf30, 2(vi00) */
    vlq(vu, 30, 2, VXYZW);
    /* 021 NOP ; LQ.xyzw vf31, 3(vi00) */
    vlq(vu, 31, 3, VXYZW);
L_0x022:
    /* 022 NOP ; XTOP vi05 */
    VI(5) = (short)vu->xtop(vu);
    /* 023 NOP ; IADDIU vi02, vi00, 0x18 */
    VI(2) = 0x18;
    /* 024 NOP ; ILWR.x vi02, (vi02) */
    VI(2) = vilw(vu, VI(2), 0);
    /* 025 NOP ; LQ.xyzw vf26, 12(vi00) */
    vlq(vu, 26, 12, VXYZW);
    /* 026 NOP ; LQ.xyzw vf27, 13(vi00) */
    vlq(vu, 27, 13, VXYZW);
    /* 027 NOP ; LQ.xyzw vf20, 6(vi00) */
    vlq(vu, 20, 6, VXYZW);
    /* 028 NOP ; LQ.xyzw vf21, 7(vi00) */
    vlq(vu, 21, 7, VXYZW);
    /* 029 NOP ; LQ.xyzw vf19, 3(vi05) */
    vlq(vu, 19, VI(5) + 3, VXYZW);
    /* 02A NOP ; IADDIU vi03, vi05, 0x6 */
    VI(3) = (short)(VI(5) + 0x6);
    /* 02B NOP ; LQ.xyzw vf22, 8(vi00) */
    vlq(vu, 22, 8, VXYZW);
    /* 02C NOP ; LQ.xyzw vf23, 9(vi00) */
    vlq(vu, 23, 9, VXYZW);
    /* 02D MULAx.xyzw ACC, vf28, vf19x ; LQ.xyzw vf13, 0(vi05) */
    vfb(vu, OP_MUL, ACC_D, 28, VF(19)[0], VXYZW);
    vlq(vu, 13, VI(5), VXYZW);
    /* 02E MADDAy.xyzw ACC, vf29, vf19y ; LQ.xyzw vf14, 1(vi05) */
    vfb(vu, OP_MADD, ACC_D, 29, VF(19)[1], VXYZW);
    vlq(vu, 14, VI(5) + 1, VXYZW);
    /* 02F MADDAz.xyzw ACC, vf30, vf19z ; LQ.xyzw vf15, 2(vi05) */
    vfb(vu, OP_MADD, ACC_D, 30, VF(19)[2], VXYZW);
    vlq(vu, 15, VI(5) + 2, VXYZW);
    /* 030 MADDw.xyzw vf19, vf31, vf19w ; IADDIU vi11, vi05, 0x4 */
    vfb(vu, OP_MADD, 19, 31, VF(19)[3], VXYZW);
    VI(11) = (short)(VI(5) + 0x4);
    /* 031 MULAx.xyzw ACC, vf28, vf13x ; ILWR.x vi12, (vi11) */
    vfb(vu, OP_MUL, ACC_D, 28, VF(13)[0], VXYZW);
    VI(12) = vilw(vu, VI(11), 0);
    /* 032 MADDAy.xyzw ACC, vf29, vf13y ; ILWR.y vi13, (vi11) */
    vfb(vu, OP_MADD, ACC_D, 29, VF(13)[1], VXYZW);
    VI(13) = vilw(vu, VI(11), 1);
    /* 033 MADDAz.xyzw ACC, vf30, vf13z ; ILWR.z vi14, (vi11) */
    vfb(vu, OP_MADD, ACC_D, 30, VF(13)[2], VXYZW);
    VI(14) = vilw(vu, VI(11), 2);
    /* 034 MADDw.xyzw vf16, vf31, vf13w ; DIV Q, vf00w, vf19w */
    vfb(vu, OP_MADD, 16, 31, VF(13)[3], VXYZW);
    vu->q = VF(0)[3] / VF(19)[3];
    /* 035 NOP ; B 0x045 */
    /* 036 NOP ; IADDIU vi04, vi05, 0x5 */
    VI(4) = (short)(VI(5) + 0x5);
    goto L_0x045;
L_0x037:
    /* 037 NOP ; IADDIU vi05, vi05, 0x12 */
    VI(5) = (short)(VI(5) + 0x12);
    /* 038 NOP ; LQ.xyzw vf19, 3(vi05) */
    vlq(vu, 19, VI(5) + 3, VXYZW);
    /* 039 NOP ; ISUBIU vi02, vi02, 0x1 */
    VI(2) = (short)(VI(2) - 0x1);
    /* 03A NOP ; IADDIU vi03, vi05, 0x6 */
    VI(3) = (short)(VI(5) + 0x6);
    /* 03B NOP ; IADDIU vi04, vi05, 0x5 */
    VI(4) = (short)(VI(5) + 0x5);
    /* 03C MULAx.xyzw ACC, vf28, vf19x ; LQ.xyzw vf13, 0(vi05) */
    vfb(vu, OP_MUL, ACC_D, 28, VF(19)[0], VXYZW);
    vlq(vu, 13, VI(5), VXYZW);
    /* 03D MADDAy.xyzw ACC, vf29, vf19y ; LQ.xyzw vf14, 1(vi05) */
    vfb(vu, OP_MADD, ACC_D, 29, VF(19)[1], VXYZW);
    vlq(vu, 14, VI(5) + 1, VXYZW);
    /* 03E MADDAz.xyzw ACC, vf30, vf19z ; LQ.xyzw vf15, 2(vi05) */
    vfb(vu, OP_MADD, ACC_D, 30, VF(19)[2], VXYZW);
    vlq(vu, 15, VI(5) + 2, VXYZW);
    /* 03F MADDw.xyzw vf19, vf31, vf19w ; IADDIU vi11, vi05, 0x4 */
    vfb(vu, OP_MADD, 19, 31, VF(19)[3], VXYZW);
    VI(11) = (short)(VI(5) + 0x4);
    /* 040 MULAx.xyzw ACC, vf28, vf13x ; ILWR.x vi12, (vi11) */
    vfb(vu, OP_MUL, ACC_D, 28, VF(13)[0], VXYZW);
    VI(12) = vilw(vu, VI(11), 0);
L_0x041:
    /* 041 MADDAy.xyzw ACC, vf29, vf13y ; ILWR.y vi13, (vi11) */
    vfb(vu, OP_MADD, ACC_D, 29, VF(13)[1], VXYZW);
    VI(13) = vilw(vu, VI(11), 1);
    /* 042 MADDAz.xyzw ACC, vf30, vf13z ; ILWR.z vi14, (vi11) */
    vfb(vu, OP_MADD, ACC_D, 30, VF(13)[2], VXYZW);
    VI(14) = vilw(vu, VI(11), 2);
    /* 043 MADDw.xyzw vf16, vf31, vf13w ; IBEQ vi02, vi00, 0x10D */
    vfb(vu, OP_MADD, 16, 31, VF(13)[3], VXYZW);
    br = VI(2) == 0;
    /* 044 NOP ; DIV Q, vf00w, vf19w */
    vu->q = VF(0)[3] / VF(19)[3];
    if (br)
        goto L_0x10D;
L_0x045:
    /* 045 MULAx.xyzw ACC, vf24, vf19x ; ILWR.w vi15, (vi11) */
    vfb(vu, OP_MUL, ACC_D, 24, VF(19)[0], VXYZW);
    VI(15) = vilw(vu, VI(11), 3);
    /* 046 MADDAy.xyzw ACC, vf25, vf19y ; LQ.xyzw vf10, 16(vi00) */
    vfb(vu, OP_MADD, ACC_D, 25, VF(19)[1], VXYZW);
    vlq(vu, 10, 16, VXYZW);
    /* 047 MADDAz.xyzw ACC, vf26, vf19z ; LQ.xyzw vf12, 18(vi00) */
    vfb(vu, OP_MADD, ACC_D, 26, VF(19)[2], VXYZW);
    vlq(vu, 12, 18, VXYZW);
    /* 048 MADDw.xyzw vf02, vf27, vf19w ; LQ.xyzw vf09, 17(vi00) */
    vfb(vu, OP_MADD, 2, 27, VF(19)[3], VXYZW);
    vlq(vu, 9, 17, VXYZW);
    /* 049 MULAx.xyzw ACC, vf28, vf14x ; LQ.xyzw vf08, 4(vi00) */
    vfb(vu, OP_MUL, ACC_D, 28, VF(14)[0], VXYZW);
    vlq(vu, 8, 4, VXYZW);
    /* 04A MADDAy.xyzw ACC, vf29, vf14y ; LQ.xyzw vf07, 14(vi00) */
    vfb(vu, OP_MADD, ACC_D, 29, VF(14)[1], VXYZW);
    vlq(vu, 7, 14, VXYZW);
    /* 04B MADDAz.xyzw ACC, vf30, vf14z ; LQ.xyzw vf06, 15(vi00) */
    vfb(vu, OP_MADD, ACC_D, 30, VF(14)[2], VXYZW);
    vlq(vu, 6, 15, VXYZW);
    /* 04C CLIPw.xyz vf02, vf02w ; NOP */
    vclip(vu, 2, 2);
    /* 04D MADDw.xyzw vf17, vf31, vf14w ; IBNE vi12, vi00, 0x0A0 */
    vfb(vu, OP_MADD, 17, 31, VF(14)[3], VXYZW);
    br = VI(12) != 0;
    /* 04E MULq.xyzw vf19, vf19, Q ; NOP */
    vfb(vu, OP_MUL, 19, 19, vu->q, VXYZW);
    if (br)
        goto L_0x0A0;
    /* 04F MULAx.xyzw ACC, vf28, vf15x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 28, VF(15)[0], VXYZW);
    /* 050 MADDAy.xyzw ACC, vf29, vf15y ; FCAND vi01, 0x00003F */
    vfb(vu, OP_MADD, ACC_D, 29, VF(15)[1], VXYZW);
    VI(1) = (vu->clip & 0x3F) != 0;
    /* 051 MADDAz.xyzw ACC, vf30, vf15z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 30, VF(15)[2], VXYZW);
    /* 052 MADDw.xyzw vf18, vf31, vf15w ; IBNE vi01, vi00, 0x037 */
    vfb(vu, OP_MADD, 18, 31, VF(15)[3], VXYZW);
    br = VI(1) != 0;
    if (br)
        goto L_0x037;
    /* 054 NOP ; IBNE vi13, vi00, 0x060 */
    br = VI(13) != 0;
    if (br)
        goto L_0x060;
    /* 056 NOP ; IBNE vi14, vi00, 0x069 */
    br = VI(14) != 0;
    if (br)
        goto L_0x069;
    /* 058 NOP ; IBNE vi15, vi00, 0x05C */
    br = VI(15) != 0;
    if (br)
        goto L_0x05C;
    /* 05A NOP ; B 0x0A9 */
    goto L_0x0A9;
L_0x05C:
    /* 05C NOP ; LQ.xyzw vf16, 0(vi05) */
    vlq(vu, 16, VI(5), VXYZW);
    /* 05D NOP ; LQ.xyzw vf17, 1(vi05) */
    vlq(vu, 17, VI(5) + 1, VXYZW);
    /* 05E NOP ; B 0x0A9 */
    /* 05F NOP ; LQ.xyzw vf18, 2(vi05) */
    vlq(vu, 18, VI(5) + 2, VXYZW);
    goto L_0x0A9;
L_0x060:
    /* 060 MULAx.xyz ACC, vf10, vf13x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 10, VF(13)[0], VX|VY|VZ);
    /* 061 MADDAy.xyz ACC, vf08, vf13y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 8, VF(13)[1], VX|VY|VZ);
    /* 062 MADDz.xyz vf16, vf12, vf13z ; NOP */
    vfb(vu, OP_MADD, 16, 12, VF(13)[2], VX|VY|VZ);
    /* 063 MULAx.xyz ACC, vf10, vf14x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 10, VF(14)[0], VX|VY|VZ);
    /* 064 MADDAy.xyz ACC, vf08, vf14y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 8, VF(14)[1], VX|VY|VZ);
    /* 065 MADDz.xyz vf17, vf12, vf14z ; NOP */
    vfb(vu, OP_MADD, 17, 12, VF(14)[2], VX|VY|VZ);
    /* 066 MULAx.xyz ACC, vf10, vf15x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 10, VF(15)[0], VX|VY|VZ);
    /* 067 MADDAy.xyz ACC, vf08, vf15y ; B 0x0A9 */
    vfb(vu, OP_MADD, ACC_D, 8, VF(15)[1], VX|VY|VZ);
    /* 068 MADDz.xyz vf18, vf12, vf15z ; NOP */
    vfb(vu, OP_MADD, 18, 12, VF(15)[2], VX|VY|VZ);
    goto L_0x0A9;
L_0x069:
    /* 069 SUB.xyzw vf18, vf06, vf07 ; LQ.xyzw vf17, 1(vi05) */
    vfv(vu, OP_SUB, 18, 6, 7, VXYZW);
    vlq(vu, 17, VI(5) + 1, VXYZW);
    /* 06B NOP ; LQ.xyzw vf01, 1(vi03) */
    vlq(vu, 1, VI(3) + 1, VXYZW);
    /* 06C NOP ; LQ.xyzw vf02, 2(vi03) */
    vlq(vu, 2, VI(3) + 2, VXYZW);
    /* 06D OPMULA.xyz ACC, vf18, vf17 ; LQ.xyz vf03, 0(vi03) */
    vopmula(vu, 18, 17);
    vlq(vu, 3, VI(3), VX|VY|VZ);
    /* 06E OPMSUB.xyz vf16, vf17, vf18 ; IADDIU vi10, vi03, 0x3 */
    vopmsub(vu, 16, 17, 18);
    VI(10) = (short)(VI(3) + 0x3);
    /* 06F ITOF0.xyzw vf01, vf01 ; LQ.xyzw vf04, 2(vi10) */
    vitof0(vu, 1, 1, VXYZW);
    vlq(vu, 4, VI(10) + 2, VXYZW);
    /* 070 NOP ; LQ.xyz vf05, 0(vi10) */
    vlq(vu, 5, VI(10), VX|VY|VZ);
    /* 071 NOP ; IADDIU vi11, vi10, 0x3 */
    VI(11) = (short)(VI(10) + 0x3);
    /* 072 MUL.xyzw vf10, vf16, vf16 ; LQ.xyzw vf06, 2(vi11) */
    vfv(vu, OP_MUL, 10, 16, 16, VXYZW);
    vlq(vu, 6, VI(11) + 2, VXYZW);
    /* 073 OPMULA.xyz ACC, vf16, vf17 ; LQ.xyz vf07, 0(vi11) */
    vopmula(vu, 16, 17);
    vlq(vu, 7, VI(11), VX|VY|VZ);
    /* 074 OPMSUB.xyz vf18, vf17, vf16 ; IADDIU vi12, vi11, 0x3 */
    vopmsub(vu, 18, 17, 16);
    VI(12) = (short)(VI(11) + 0x3);
    /* 075 NOP ; LQ.xyzw vf08, 2(vi12) */
    vlq(vu, 8, VI(12) + 2, VXYZW);
    /* 076 ADDy.x vf10, vf10, vf10y ; LQ.xyz vf09, 0(vi12) */
    vfb(vu, OP_ADD, 10, 10, VF(10)[1], VX);
    vlq(vu, 9, VI(12), VX|VY|VZ);
    /* 077 NOP ; ILW.w vi15, 24(vi00) */
    VI(15) = vilw(vu, 24, 3);
    /* 078 MUL.xyzw vf11, vf18, vf18 ; NOP */
    vfv(vu, OP_MUL, 11, 18, 18, VXYZW);
    /* 07A ADDz.x vf10, vf10, vf10z ; NOP */
    vfb(vu, OP_ADD, 10, 10, VF(10)[2], VX);
    /* 07C ADDy.x vf11, vf11, vf11y ; NOP */
    vfb(vu, OP_ADD, 11, 11, VF(11)[1], VX);
    /* 07E NOP ; RSQRT Q, vf00w, vf10x */
    vu->q = VF(0)[3] / vsqrt(VF(10)[0]);
    /* 080 ADDz.x vf11, vf11, vf11z ; NOP */
    vfb(vu, OP_ADD, 11, 11, VF(11)[2], VX);
    /* 081 MULAx.xyzw ACC, vf20, vf17x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 20, VF(17)[0], VXYZW);
    /* 082 MADDAy.xyzw ACC, vf21, vf17y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(17)[1], VXYZW);
    /* 083 MADDAz.xyzw ACC, vf22, vf17z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 22, VF(17)[2], VXYZW);
    /* 084 MADDw.xyzw vf13, vf23, vf17w ; NOP */
    vfb(vu, OP_MADD, 13, 23, VF(17)[3], VXYZW);
    /* 085 MULAx.xyzw ACC, vf20, vf19x ; LQ.y vf10, 24(vi00) */
    vfb(vu, OP_MUL, ACC_D, 20, VF(19)[0], VXYZW);
    vlq(vu, 10, 24, VY);
    /* 086 MADDAy.xyzw ACC, vf21, vf19y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(19)[1], VXYZW);
    /* 087 MADDAz.xyzw ACC, vf22, vf19z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 22, VF(19)[2], VXYZW);
    /* 088 MADDw.xyzw vf15, vf23, vf19w ; NOP */
    vfb(vu, OP_MADD, 15, 23, VF(19)[3], VXYZW);
    /* 089 MULy.w vf01, vf01, vf10y ; NOP */
    vfb(vu, OP_MUL, 1, 1, VF(10)[1], VW);
    /* 08A NOP ; RSQRT Q, vf00w, vf11x: the RSQRT of 07E is one cycle from its end, so this one
     * waits for it; 08B then reads the result of 07E, this one arrives 13 cycles later */
    qn = VF(0)[3] / vsqrt(VF(11)[0]);
    /* 08B MULq.xyz vf16, vf16, Q ; NOP (normalises vf16 with the RSQRT of 07E) */
    vfb(vu, OP_MUL, 16, 16, vu->q, VX|VY|VZ);
    vu->q = qn;
    /* 08D FTOI0.xyzw vf01, vf01 ; NOP */
    vftoi0(vu, 1, 1, VXYZW);
    /* 08F MULAx.xyzw ACC, vf20, vf16x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 20, VF(16)[0], VXYZW);
    /* 090 MADDAy.xyzw ACC, vf21, vf16y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(16)[1], VXYZW);
    /* 091 MADDAz.xyzw ACC, vf22, vf16z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 22, VF(16)[2], VXYZW);
    /* 092 MADDw.xyzw vf12, vf23, vf16w ; NOP */
    vfb(vu, OP_MADD, 12, 23, VF(16)[3], VXYZW);
    /* 098 MULq.xyz vf18, vf18, Q ; NOP */
    vfb(vu, OP_MUL, 18, 18, vu->q, VX|VY|VZ);
    /* 09C MULAx.xyzw ACC, vf20, vf18x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 20, VF(18)[0], VXYZW);
    /* 09D MADDAy.xyzw ACC, vf21, vf18y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(18)[1], VXYZW);
    /* 09E MADDAz.xyzw ACC, vf22, vf18z ; B 0x0BC */
    vfb(vu, OP_MADD, ACC_D, 22, VF(18)[2], VXYZW);
    /* 09F MADDw.xyzw vf14, vf23, vf18w ; NOP */
    vfb(vu, OP_MADD, 14, 23, VF(18)[3], VXYZW);
    goto L_0x0BC;
L_0x0A0:
    /* 0A0 MULAx.xyz ACC, vf10, vf13x ; LQ.w vf18, 2(vi00) */
    vfb(vu, OP_MUL, ACC_D, 10, VF(13)[0], VX|VY|VZ);
    vlq(vu, 18, 2, VW);
    /* 0A1 MADDAy.xyz ACC, vf09, vf13y ; FCAND vi01, 0x00003F */
    vfb(vu, OP_MADD, ACC_D, 9, VF(13)[1], VX|VY|VZ);
    VI(1) = (vu->clip & 0x3F) != 0;
    /* 0A2 MADDz.xyz vf16, vf12, vf13z ; NOP */
    vfb(vu, OP_MADD, 16, 12, VF(13)[2], VX|VY|VZ);
    /* 0A3 MULAx.xyz ACC, vf10, vf14x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 10, VF(14)[0], VX|VY|VZ);
    /* 0A4 MADDAy.xyz ACC, vf09, vf14y ; IBNE vi01, vi00, 0x037 */
    vfb(vu, OP_MADD, ACC_D, 9, VF(14)[1], VX|VY|VZ);
    br = VI(1) != 0;
    /* 0A5 MADDz.xyz vf17, vf12, vf14z ; NOP */
    vfb(vu, OP_MADD, 17, 12, VF(14)[2], VX|VY|VZ);
    if (br)
        goto L_0x037;
    /* 0A6 MULAx.xyz ACC, vf10, vf15x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 10, VF(15)[0], VX|VY|VZ);
    /* 0A7 MADDAy.xyz ACC, vf09, vf15y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 9, VF(15)[1], VX|VY|VZ);
    /* 0A8 MADDz.xyz vf18, vf12, vf15z ; NOP */
    vfb(vu, OP_MADD, 18, 12, VF(15)[2], VX|VY|VZ);
L_0x0A9:
    /* 0A9 MULAx.xyzw ACC, vf20, vf16x ; LQ.y vf10, 24(vi00) */
    vfb(vu, OP_MUL, ACC_D, 20, VF(16)[0], VXYZW);
    vlq(vu, 10, 24, VY);
    /* 0AA MADDAy.xyzw ACC, vf21, vf16y ; LQ.xyzw vf01, 1(vi03) */
    vfb(vu, OP_MADD, ACC_D, 21, VF(16)[1], VXYZW);
    vlq(vu, 1, VI(3) + 1, VXYZW);
    /* 0AB MADDAz.xyzw ACC, vf22, vf16z ; LQ.xyzw vf02, 2(vi03) */
    vfb(vu, OP_MADD, ACC_D, 22, VF(16)[2], VXYZW);
    vlq(vu, 2, VI(3) + 2, VXYZW);
    /* 0AC MADDw.xyzw vf12, vf23, vf16w ; LQ.xyz vf03, 0(vi03) */
    vfb(vu, OP_MADD, 12, 23, VF(16)[3], VXYZW);
    vlq(vu, 3, VI(3), VX|VY|VZ);
    /* 0AD MULAx.xyzw ACC, vf20, vf17x ; IADDIU vi10, vi03, 0x3 */
    vfb(vu, OP_MUL, ACC_D, 20, VF(17)[0], VXYZW);
    VI(10) = (short)(VI(3) + 0x3);
    /* 0AE ITOF0.xyzw vf01, vf01 ; LQ.xyzw vf04, 2(vi10) */
    vitof0(vu, 1, 1, VXYZW);
    vlq(vu, 4, VI(10) + 2, VXYZW);
    /* 0AF MADDAy.xyzw ACC, vf21, vf17y ; LQ.xyz vf05, 0(vi10) */
    vfb(vu, OP_MADD, ACC_D, 21, VF(17)[1], VXYZW);
    vlq(vu, 5, VI(10), VX|VY|VZ);
    /* 0B0 MADDAz.xyzw ACC, vf22, vf17z ; IADDIU vi11, vi10, 0x3 */
    vfb(vu, OP_MADD, ACC_D, 22, VF(17)[2], VXYZW);
    VI(11) = (short)(VI(10) + 0x3);
    /* 0B1 MADDw.xyzw vf13, vf23, vf17w ; LQ.xyzw vf06, 2(vi11) */
    vfb(vu, OP_MADD, 13, 23, VF(17)[3], VXYZW);
    vlq(vu, 6, VI(11) + 2, VXYZW);
    /* 0B2 MULy.w vf01, vf01, vf10y ; LQ.xyz vf07, 0(vi11) */
    vfb(vu, OP_MUL, 1, 1, VF(10)[1], VW);
    vlq(vu, 7, VI(11), VX|VY|VZ);
    /* 0B3 MULAx.xyzw ACC, vf20, vf18x ; IADDIU vi12, vi11, 0x3 */
    vfb(vu, OP_MUL, ACC_D, 20, VF(18)[0], VXYZW);
    VI(12) = (short)(VI(11) + 0x3);
    /* 0B4 MADDAy.xyzw ACC, vf21, vf18y ; LQ.xyzw vf08, 2(vi12) */
    vfb(vu, OP_MADD, ACC_D, 21, VF(18)[1], VXYZW);
    vlq(vu, 8, VI(12) + 2, VXYZW);
    /* 0B5 MADDAz.xyzw ACC, vf22, vf18z ; LQ.xyz vf09, 0(vi12) */
    vfb(vu, OP_MADD, ACC_D, 22, VF(18)[2], VXYZW);
    vlq(vu, 9, VI(12), VX|VY|VZ);
    /* 0B6 FTOI0.xyzw vf01, vf01 ; ILW.w vi15, 24(vi00) */
    vftoi0(vu, 1, 1, VXYZW);
    VI(15) = vilw(vu, 24, 3);
    /* 0B7 MADDw.xyzw vf14, vf23, vf18w ; NOP */
    vfb(vu, OP_MADD, 14, 23, VF(18)[3], VXYZW);
    /* 0B8 MULAx.xyzw ACC, vf20, vf19x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 20, VF(19)[0], VXYZW);
    /* 0B9 MADDAy.xyzw ACC, vf21, vf19y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 21, VF(19)[1], VXYZW);
    /* 0BA MADDAz.xyzw ACC, vf22, vf19z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 22, VF(19)[2], VXYZW);
    /* 0BB MADDw.xyzw vf15, vf23, vf19w ; NOP */
    vfb(vu, OP_MADD, 15, 23, VF(19)[3], VXYZW);
L_0x0BC:
    /* 0BC MULAx.xyzw ACC, vf12, vf02x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 12, VF(2)[0], VXYZW);
    /* 0BD MADDAy.xyzw ACC, vf13, vf02y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 13, VF(2)[1], VXYZW);
    /* 0BE MADDAz.xyzw ACC, vf14, vf02z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 14, VF(2)[2], VXYZW);
    /* 0BF MADDw.xyzw vf10, vf15, vf02w ; NOP */
    vfb(vu, OP_MADD, 10, 15, VF(2)[3], VXYZW);
    /* 0C0 MULAx.xyzw ACC, vf12, vf04x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 12, VF(4)[0], VXYZW);
    /* 0C1 MADDAy.xyzw ACC, vf13, vf04y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 13, VF(4)[1], VXYZW);
    /* 0C2 MADDAz.xyzw ACC, vf14, vf04z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 14, VF(4)[2], VXYZW);
    /* 0C3 MADDw.xyzw vf11, vf15, vf04w ; DIV Q, vf00w, vf10w */
    vfb(vu, OP_MADD, 11, 15, VF(4)[3], VXYZW);
    vu->q = VF(0)[3] / VF(10)[3];
    /* 0C4 MULAx.xyzw ACC, vf24, vf16x ; ISW.w vi15, 2(vi03) */
    vfb(vu, OP_MUL, ACC_D, 24, VF(16)[0], VXYZW);
    visw(vu, VI(15), VI(3) + 2, 3);
    /* 0C5 MADDAy.xyzw ACC, vf25, vf16y ; ISW.w vi15, 2(vi10) */
    vfb(vu, OP_MADD, ACC_D, 25, VF(16)[1], VXYZW);
    visw(vu, VI(15), VI(10) + 2, 3);
    /* 0C6 MADDAz.xyzw ACC, vf26, vf16z ; ISW.w vi15, 2(vi11) */
    vfb(vu, OP_MADD, ACC_D, 26, VF(16)[2], VXYZW);
    visw(vu, VI(15), VI(11) + 2, 3);
    /* 0C7 MADDw.xyzw vf16, vf27, vf16w ; ISW.w vi15, 2(vi12) */
    vfb(vu, OP_MADD, 16, 27, VF(16)[3], VXYZW);
    visw(vu, VI(15), VI(12) + 2, 3);
    /* 0C8 MULAx.xyzw ACC, vf24, vf17x ; SQ.xyzw vf01, 1(vi03) */
    vfb(vu, OP_MUL, ACC_D, 24, VF(17)[0], VXYZW);
    vsq(vu, 1, VI(3) + 1, VXYZW);
    /* 0C9 MADDAy.xyzw ACC, vf25, vf17y ; DIV Q, vf00w, vf11w (waits one cycle for the DIV of
     * 0C3; its own result is not in Q before 0D0) */
    vfb(vu, OP_MADD, ACC_D, 25, VF(17)[1], VXYZW);
    qn = VF(0)[3] / VF(11)[3];
    /* 0CA ADDq.z vf03, vf00, Q ; SQ.xyzw vf01, 1(vi10) (Q = 1 / vf10w from 0C3) */
    vfb(vu, OP_ADD, 3, 0, vu->q, VZ);
    vsq(vu, 1, VI(10) + 1, VXYZW);
    vu->q = qn;
    /* 0CB MADDAz.xyzw ACC, vf26, vf17z ; SQ.xyzw vf01, 1(vi11) */
    vfb(vu, OP_MADD, ACC_D, 26, VF(17)[2], VXYZW);
    vsq(vu, 1, VI(11) + 1, VXYZW);
    /* 0CC MADDw.xyzw vf17, vf27, vf17w ; SQ.xyzw vf01, 1(vi12) */
    vfb(vu, OP_MADD, 17, 27, VF(17)[3], VXYZW);
    vsq(vu, 1, VI(12) + 1, VXYZW);
    /* 0CD MULAx.xyzw ACC, vf24, vf18x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 24, VF(18)[0], VXYZW);
    /* 0CE MULz.xyzw vf10, vf10, vf03z ; NOP */
    vfb(vu, OP_MUL, 10, 10, VF(3)[2], VXYZW);
    /* 0CF MULz.xy vf03, vf03, vf03z ; NOP */
    vfb(vu, OP_MUL, 3, 3, VF(3)[2], VX|VY);
    /* 0D0 ADDq.z vf05, vf00, Q ; NOP (Q = 1 / vf11w from 0C9) */
    vfb(vu, OP_ADD, 5, 0, vu->q, VZ);
    /* 0D1 MADDAy.xyzw ACC, vf25, vf18y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 25, VF(18)[1], VXYZW);
    /* 0D2 MADDAz.xyzw ACC, vf26, vf18z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 26, VF(18)[2], VXYZW);
    /* 0D3 FTOI4.xyzw vf10, vf10 ; NOP */
    vftoi4(vu, 10, 10, VXYZW);
    /* 0D4 MULz.xyzw vf11, vf11, vf05z ; NOP */
    vfb(vu, OP_MUL, 11, 11, VF(5)[2], VXYZW);
    /* 0D5 MULz.xy vf05, vf05, vf05z ; NOP */
    vfb(vu, OP_MUL, 5, 5, VF(5)[2], VX|VY);
    /* 0D6 MADDw.xyzw vf18, vf27, vf18w ; SQ.xyz vf03, 0(vi03) */
    vfb(vu, OP_MADD, 18, 27, VF(18)[3], VXYZW);
    vsq(vu, 3, VI(3), VX|VY|VZ);
    /* 0D7 MULAx.xyzw ACC, vf24, vf19x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 24, VF(19)[0], VXYZW);
    /* 0D8 FTOI4.xyzw vf11, vf11 ; NOP */
    vftoi4(vu, 11, 11, VXYZW);
    /* 0D9 MADDAy.xyzw ACC, vf25, vf19y ; SQ.xyz vf05, 0(vi10) */
    vfb(vu, OP_MADD, ACC_D, 25, VF(19)[1], VXYZW);
    vsq(vu, 5, VI(10), VX|VY|VZ);
    /* 0DA MADDAz.xyzw ACC, vf26, vf19z ; SQ.xyz vf10, 2(vi03) */
    vfb(vu, OP_MADD, ACC_D, 26, VF(19)[2], VXYZW);
    vsq(vu, 10, VI(3) + 2, VX|VY|VZ);
    /* 0DB MADDw.xyzw vf19, vf27, vf19w ; NOP */
    vfb(vu, OP_MADD, 19, 27, VF(19)[3], VXYZW);
    /* 0DC MULAx.xyzw ACC, vf12, vf06x ; SQ.xyz vf11, 2(vi10) */
    vfb(vu, OP_MUL, ACC_D, 12, VF(6)[0], VXYZW);
    vsq(vu, 11, VI(10) + 2, VX|VY|VZ);
    /* 0DD MADDAy.xyzw ACC, vf13, vf06y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 13, VF(6)[1], VXYZW);
    /* 0DE MADDAz.xyzw ACC, vf14, vf06z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 14, VF(6)[2], VXYZW);
    /* 0DF MADDw.xyzw vf24, vf15, vf06w ; NOP */
    vfb(vu, OP_MADD, 24, 15, VF(6)[3], VXYZW);
    /* 0E0 MULAx.xyzw ACC, vf12, vf08x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 12, VF(8)[0], VXYZW);
    /* 0E1 MADDAy.xyzw ACC, vf13, vf08y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 13, VF(8)[1], VXYZW);
    /* 0E2 MADDAz.xyzw ACC, vf14, vf08z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 14, VF(8)[2], VXYZW);
    /* 0E3 MADDw.xyzw vf25, vf15, vf08w ; DIV Q, vf00w, vf24w */
    vfb(vu, OP_MADD, 25, 15, VF(8)[3], VXYZW);
    vu->q = VF(0)[3] / VF(24)[3];
    /* 0E4 MULAx.xyzw ACC, vf16, vf02x ; IADD vi06, vi04, vi00 */
    vfb(vu, OP_MUL, ACC_D, 16, VF(2)[0], VXYZW);
    VI(6) = (short)(VI(4) + VI(0));
    /* 0E5 MADDAy.xyzw ACC, vf17, vf02y ; ISUBIU vi02, vi02, 0x1 */
    vfb(vu, OP_MADD, ACC_D, 17, VF(2)[1], VXYZW);
    VI(2) = (short)(VI(2) - 0x1);
    /* 0E6 MADDAz.xyzw ACC, vf18, vf02z ; IADDIU vi05, vi05, 0x12 */
    vfb(vu, OP_MADD, ACC_D, 18, VF(2)[2], VXYZW);
    VI(5) = (short)(VI(5) + 0x12);
    /* 0E7 MADDw.xyzw vf10, vf19, vf02w ; IADDIU vi04, vi05, 0x5 */
    vfb(vu, OP_MADD, 10, 19, VF(2)[3], VXYZW);
    VI(4) = (short)(VI(5) + 0x5);
    /* 0E8 MULAx.xyzw ACC, vf16, vf04x ; IADDIU vi03, vi05, 0x6 */
    vfb(vu, OP_MUL, ACC_D, 16, VF(4)[0], VXYZW);
    VI(3) = (short)(VI(5) + 0x6);
    /* 0E9 MADDAy.xyzw ACC, vf17, vf04y ; DIV Q, vf00w, vf25w (waits one cycle for the DIV of
     * 0E3; its own result is not in Q before 0F0) */
    vfb(vu, OP_MADD, ACC_D, 17, VF(4)[1], VXYZW);
    qn = VF(0)[3] / VF(25)[3];
    /* 0EA ADDq.z vf07, vf00, Q ; LQ.xyzw vf13, 0(vi05) (Q = 1 / vf24w from 0E3) */
    vfb(vu, OP_ADD, 7, 0, vu->q, VZ);
    vlq(vu, 13, VI(5), VXYZW);
    vu->q = qn;
    /* 0EB MADDAz.xyzw ACC, vf18, vf04z ; LQ.xyzw vf14, 1(vi05) */
    vfb(vu, OP_MADD, ACC_D, 18, VF(4)[2], VXYZW);
    vlq(vu, 14, VI(5) + 1, VXYZW);
    /* 0EC MADDw.xyzw vf11, vf19, vf04w ; LQ.xyzw vf15, 2(vi05) */
    vfb(vu, OP_MADD, 11, 19, VF(4)[3], VXYZW);
    vlq(vu, 15, VI(5) + 2, VXYZW);
    /* 0ED CLIPw.xyz vf10, vf10w ; NOP */
    vclip(vu, 10, 10);
    /* 0EE MULz.xyzw vf24, vf24, vf07z ; NOP */
    vfb(vu, OP_MUL, 24, 24, VF(7)[2], VXYZW);
    /* 0EF MULz.xy vf07, vf07, vf07z ; NOP */
    vfb(vu, OP_MUL, 7, 7, VF(7)[2], VX|VY);
    /* 0F0 ADDq.z vf09, vf00, Q ; NOP (Q = 1 / vf25w from 0E9) */
    vfb(vu, OP_ADD, 9, 0, vu->q, VZ);
    /* 0F1 MULAx.xyzw ACC, vf16, vf06x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 16, VF(6)[0], VXYZW);
    /* 0F2 MADDAy.xyzw ACC, vf17, vf06y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 17, VF(6)[1], VXYZW);
    /* 0F3 FTOI4.xyzw vf24, vf24 ; NOP */
    vftoi4(vu, 24, 24, VXYZW);
    /* 0F4 MULz.xyzw vf25, vf25, vf09z ; NOP */
    vfb(vu, OP_MUL, 25, 25, VF(9)[2], VXYZW);
    /* 0F5 MULz.xy vf09, vf09, vf09z ; NOP */
    vfb(vu, OP_MUL, 9, 9, VF(9)[2], VX|VY);
    /* 0F6 MADDAz.xyzw ACC, vf18, vf06z ; SQ.xyz vf07, 0(vi11) */
    vfb(vu, OP_MADD, ACC_D, 18, VF(6)[2], VXYZW);
    vsq(vu, 7, VI(11), VX|VY|VZ);
    /* 0F7 MADDw.xyzw vf26, vf19, vf06w ; NOP */
    vfb(vu, OP_MADD, 26, 19, VF(6)[3], VXYZW);
    /* 0F8 FTOI4.xyzw vf25, vf25 ; NOP */
    vftoi4(vu, 25, 25, VXYZW);
    /* 0F9 CLIPw.xyz vf11, vf11w ; SQ.xyz vf09, 0(vi12) */
    vclip(vu, 11, 11);
    vsq(vu, 9, VI(12), VX|VY|VZ);
    /* 0FA MULAx.xyzw ACC, vf16, vf08x ; SQ.xyz vf24, 2(vi11) */
    vfb(vu, OP_MUL, ACC_D, 16, VF(8)[0], VXYZW);
    vsq(vu, 24, VI(11) + 2, VX|VY|VZ);
    /* 0FB MADDAy.xyzw ACC, vf17, vf08y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 17, VF(8)[1], VXYZW);
    /* 0FC MADDAz.xyzw ACC, vf18, vf08z ; SQ.xyz vf25, 2(vi12) */
    vfb(vu, OP_MADD, ACC_D, 18, VF(8)[2], VXYZW);
    vsq(vu, 25, VI(12) + 2, VX|VY|VZ);
    /* 0FD MADDw.xyzw vf27, vf19, vf08w ; NOP */
    vfb(vu, OP_MADD, 27, 19, VF(8)[3], VXYZW);
    /* 0FE CLIPw.xyz vf26, vf26w ; IADDIU vi11, vi05, 0x4 */
    vclip(vu, 26, 26);
    VI(11) = (short)(VI(5) + 0x4);
    /* 0FF NOP ; ILWR.x vi12, (vi11) */
    VI(12) = vilw(vu, VI(11), 0);
    /* 100 NOP ; ILWR.y vi13, (vi11) */
    VI(13) = vilw(vu, VI(11), 1);
    /* 101 NOP ; LQ.xyzw vf19, 3(vi05) */
    vlq(vu, 19, VI(5) + 3, VXYZW);
    /* 102 CLIPw.xyz vf27, vf27w ; ILWR.z vi14, (vi11) */
    vclip(vu, 27, 27);
    VI(14) = vilw(vu, VI(11), 2);
    /* 103 NOP ; LQ.xyzw vf24, 10(vi00) */
    vlq(vu, 24, 10, VXYZW);
    /* 104 NOP ; LQ.xyzw vf25, 11(vi00) */
    vlq(vu, 25, 11, VXYZW);
    /* 105 MULAx.xyzw ACC, vf28, vf19x ; LQ.xyzw vf26, 12(vi00) */
    vfb(vu, OP_MUL, ACC_D, 28, VF(19)[0], VXYZW);
    vlq(vu, 26, 12, VXYZW);
    /* 106 MADDAy.xyzw ACC, vf29, vf19y ; FCAND vi01, 0xFFFFFF */
    vfb(vu, OP_MADD, ACC_D, 29, VF(19)[1], VXYZW);
    VI(1) = (vu->clip & 0xFFFFFF) != 0;
    /* 107 MADDAz.xyzw ACC, vf30, vf19z ; LQ.xyzw vf27, 13(vi00) */
    vfb(vu, OP_MADD, ACC_D, 30, VF(19)[2], VXYZW);
    vlq(vu, 27, 13, VXYZW);
    /* 108 MADDw.xyzw vf19, vf31, vf19w ; IBNE vi01, vi00, 0x041 */
    vfb(vu, OP_MADD, 19, 31, VF(19)[3], VXYZW);
    br = VI(1) != 0;
    /* 109 MULAx.xyzw ACC, vf28, vf13x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 28, VF(13)[0], VXYZW);
    if (br)
        goto L_0x041;
    /* 10A MADDAy.xyzw ACC, vf29, vf13y ; XGKICK vi06 */
    vfb(vu, OP_MADD, ACC_D, 29, VF(13)[1], VXYZW);
    vu->xgkick(vu, (unsigned short)VI(6));
    /* 10B MADDAz.xyzw ACC, vf30, vf13z ; IBNE vi02, vi00, 0x045 */
    vfb(vu, OP_MADD, ACC_D, 30, VF(13)[2], VXYZW);
    br = VI(2) != 0;
    /* 10C MADDw.xyzw vf16, vf31, vf13w ; DIV Q, vf00w, vf19w */
    vfb(vu, OP_MADD, 16, 31, VF(13)[3], VXYZW);
    vu->q = VF(0)[3] / VF(19)[3];
    if (br)
        goto L_0x045;
L_0x10D:
    /* 10E [E] NOP ; NOP */
    return;
L_0x110:
    /* 110 NOP ; B 0x003 (MSCNT entry: back to the start of program 1) */
    goto L_0x003;

}

/* 0x003FD770, 0x490 bytes. VU1 block: the sun flare (sent by func_0020F690 with 13 quadwords at
 * 0: the camera matrix at 0-3 (vf26-vf29) and the clip matrix at 4-7 (vf22-vf25), the sun point
 * at 8, the camera points at 9 and 10, 11.x = a distance, 11.yzw and 12 = the seven positions of
 * the flare elements along the line, then 0x32 quadwords of sprite packets at TOP, 7 quadwords
 * each, and MSCAL 0). The program copies the seven positions to the x of 13-19, takes the point
 * at distance 11.x from point 9 towards point 10, and the unit direction from it to the sun;
 * for each element, the point at its position along that line is clip-tested (x, y only) and,
 * when it is on screen, projected: its screen position is added to the two corner offsets of
 * the element's sprite (packet quadwords 2 and 5, xy, FTOI4) and the 7-quadword packet is kicked.
 * Entry 0x08B branches back to 0 (the whole program again). */
void vu1_block_003FD770(Vu1 *vu, int entry)
{
    int br;

    vu_reset_zero(vu);
    if (entry == 0x08B)
        goto L_0x08B;
L_0x000:
    /* 000 SUB.xyzw vf30, vf00, vf00 ; XTOP vi08 */
    vfv(vu, OP_SUB, 30, 0, 0, VXYZW);
    VI(8) = (short)vu->xtop(vu);
    /* 001 NOP ; LQ.xyzw vf31, 0(vi08) */
    vlq(vu, 31, VI(8), VXYZW);
    /* 002 NOP ; IADDI vi05, vi00, 7 */
    VI(5) = 7;
    /* 003 NOP ; IADD vi06, vi00, vi00 */
    VI(6) = (short)(VI(0) + VI(0));
    /* 004 NOP ; IADDIU vi07, vi00, 0xD */
    VI(7) = 0xD;
    /* 005 NOP ; IADDIU vi03, vi08, 0x1 */
    VI(3) = (short)(VI(8) + 0x1);
    /* 006 NOP ; IADDIU vi04, vi08, 0x0 */
    VI(4) = (short)(VI(8) + 0x0);
    /* 007 NOP ; LQ.xyzw vf04, 9(vi00) */
    vlq(vu, 4, 9, VXYZW);
    /* 008 NOP ; LQ.xyzw vf05, 10(vi00) */
    vlq(vu, 5, 10, VXYZW);
    /* 009 NOP ; LQ.x vf07, 11(vi00) */
    vlq(vu, 7, 11, VX);
    /* 00A NOP ; LQ.xyzw vf06, 8(vi00) */
    vlq(vu, 6, 8, VXYZW);
    /* 00B NOP ; LQ.yzw vf20, 11(vi00) */
    vlq(vu, 20, 11, VY|VZ|VW);
    /* 00C SUB.xyzw vf08, vf05, vf04 ; LQ.xyzw vf21, 12(vi00) */
    vfv(vu, OP_SUB, 8, 5, 4, VXYZW);
    vlq(vu, 21, 12, VXYZW);
    /* 00D NOP ; LQ.xyzw vf26, 0(vi00) */
    vlq(vu, 26, 0, VXYZW);
    /* 00E NOP ; LQ.xyzw vf27, 1(vi00) */
    vlq(vu, 27, 1, VXYZW);
    /* 00F NOP ; LQ.xyzw vf28, 2(vi00) */
    vlq(vu, 28, 2, VXYZW);
    /* 010 MUL.xyzw vf09, vf08, vf08 ; LQ.xyzw vf29, 3(vi00) */
    vfv(vu, OP_MUL, 9, 8, 8, VXYZW);
    vlq(vu, 29, 3, VXYZW);
    /* 011 ADDy.x vf16, vf30, vf20y ; LQ.xyzw vf22, 4(vi00) */
    vfb(vu, OP_ADD, 16, 30, VF(20)[1], VX);
    vlq(vu, 22, 4, VXYZW);
    /* 012 ADDz.x vf17, vf30, vf20z ; LQ.xyzw vf23, 5(vi00) */
    vfb(vu, OP_ADD, 17, 30, VF(20)[2], VX);
    vlq(vu, 23, 5, VXYZW);
    /* 013 ADDw.x vf18, vf30, vf20w ; LQ.xyzw vf24, 6(vi00) */
    vfb(vu, OP_ADD, 18, 30, VF(20)[3], VX);
    vlq(vu, 24, 6, VXYZW);
    /* 014 ADDy.x vf09, vf09, vf09y ; LQ.xyzw vf25, 7(vi00) */
    vfb(vu, OP_ADD, 9, 9, VF(9)[1], VX);
    vlq(vu, 25, 7, VXYZW);
    /* 015 NOP ; SQ.x vf16, 13(vi00) */
    vsq(vu, 16, 13, VX);
    /* 016 NOP ; SQ.x vf17, 14(vi00) */
    vsq(vu, 17, 14, VX);
    /* 017 NOP ; SQ.x vf18, 15(vi00) */
    vsq(vu, 18, 15, VX);
    /* 018 ADDz.x vf09, vf09, vf09z ; NOP */
    vfb(vu, OP_ADD, 9, 9, VF(9)[2], VX);
    /* 01B ADDx.x vf16, vf30, vf21x ; NOP */
    vfb(vu, OP_ADD, 16, 30, VF(21)[0], VX);
    /* 01C ADDy.x vf17, vf30, vf21y ; RSQRT Q, vf07x, vf09x */
    vfb(vu, OP_ADD, 17, 30, VF(21)[1], VX);
    vu->q = VF(7)[0] / vsqrt(VF(9)[0]);
    /* 01D ADDz.x vf18, vf30, vf21z ; NOP */
    vfb(vu, OP_ADD, 18, 30, VF(21)[2], VX);
    /* 01F NOP ; SQ.x vf16, 16(vi00) */
    vsq(vu, 16, 16, VX);
    /* 020 NOP ; SQ.x vf17, 17(vi00) */
    vsq(vu, 17, 17, VX);
    /* 021 NOP ; SQ.x vf18, 18(vi00) */
    vsq(vu, 18, 18, VX);
    /* 023 ADDw.x vf16, vf30, vf21w ; NOP */
    vfb(vu, OP_ADD, 16, 30, VF(21)[3], VX);
    /* 027 NOP ; SQ.x vf16, 19(vi00) */
    vsq(vu, 16, 19, VX);
    /* 02A MULq.xyz vf08, vf08, Q ; NOP */
    vfb(vu, OP_MUL, 8, 8, vu->q, VX|VY|VZ);
    /* 02E ADD.xyzw vf08, vf08, vf04 ; NOP */
    vfv(vu, OP_ADD, 8, 8, 4, VXYZW);
    /* 032 SUB.xyzw vf09, vf06, vf08 ; NOP */
    vfv(vu, OP_SUB, 9, 6, 8, VXYZW);
    /* 036 MUL.xyzw vf10, vf09, vf09 ; NOP */
    vfv(vu, OP_MUL, 10, 9, 9, VXYZW);
    /* 03A ADDy.x vf10, vf10, vf10y ; NOP */
    vfb(vu, OP_ADD, 10, 10, VF(10)[1], VX);
    /* 03E ADDz.x vf10, vf10, vf10z ; NOP */
    vfb(vu, OP_ADD, 10, 10, VF(10)[2], VX);
    /* 042 NOP ; RSQRT Q, vf00w, vf10x */
    vu->q = VF(0)[3] / vsqrt(VF(10)[0]);
    /* 050 MULq.xyz vf09, vf09, Q ; LQ.xyzw vf10, 13(vi06) */
    vfb(vu, OP_MUL, 9, 9, vu->q, VX|VY|VZ);
    vlq(vu, 10, VI(6) + 13, VXYZW);
L_0x054:
    /* 054 MULx.xyzw vf11, vf09, vf10x ; NOP */
    vfb(vu, OP_MUL, 11, 9, VF(10)[0], VXYZW);
    /* 058 ADD.xyzw vf11, vf11, vf08 ; NOP */
    vfv(vu, OP_ADD, 11, 11, 8, VXYZW);
    /* 05C MULAx.xyzw ACC, vf22, vf11x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 22, VF(11)[0], VXYZW);
    /* 05D MADDAy.xyzw ACC, vf23, vf11y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 23, VF(11)[1], VXYZW);
    /* 05E MADDAz.xyzw ACC, vf24, vf11z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 24, VF(11)[2], VXYZW);
    /* 05F MADDw.xyzw vf14, vf25, vf11w ; NOP */
    vfb(vu, OP_MADD, 14, 25, VF(11)[3], VXYZW);
    /* 060 MULAx.xyzw ACC, vf26, vf11x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 26, VF(11)[0], VXYZW);
    /* 061 MADDAy.xyzw ACC, vf27, vf11y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 27, VF(11)[1], VXYZW);
    /* 062 MADDAz.xyzw ACC, vf28, vf11z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 28, VF(11)[2], VXYZW);
    /* 063 CLIPw.xyz vf14, vf14w ; NOP */
    vclip(vu, 14, 14);
    /* 064 MADDw.xyzw vf12, vf29, vf11w ; NOP */
    vfb(vu, OP_MADD, 12, 29, VF(11)[3], VXYZW);
    /* 067 NOP ; FCAND vi01, 0x00000F */
    VI(1) = (vu->clip & 0xF) != 0;
    /* 068 NOP ; IBNE vi01, vi00, 0x082 */
    br = VI(1) != 0;
    if (br)
        goto L_0x082;
    /* 06A NOP ; DIV Q, vf00w, vf12w */
    vu->q = VF(0)[3] / VF(12)[3];
    /* 06B NOP ; LQ.xy vf13, 2(vi03) */
    vlq(vu, 13, VI(3) + 2, VX|VY);
    /* 06C NOP ; IADDIU vi11, vi03, 0x3 */
    VI(11) = (short)(VI(3) + 0x3);
    /* 06D NOP ; LQ.xy vf14, 2(vi11) */
    vlq(vu, 14, VI(11) + 2, VX|VY);
    /* 06E NOP ; IADDIU vi10, vi03, 0x0 */
    VI(10) = (short)(VI(3) + 0x0);
    /* 071 MULq.xyzw vf12, vf12, Q ; NOP */
    vfb(vu, OP_MUL, 12, 12, vu->q, VXYZW);
    /* 075 ADD.xy vf13, vf13, vf12 ; NOP */
    vfv(vu, OP_ADD, 13, 13, 12, VX|VY);
    /* 076 ADD.xy vf14, vf14, vf12 ; NOP */
    vfv(vu, OP_ADD, 14, 14, 12, VX|VY);
    /* 079 FTOI4.xy vf13, vf13 ; NOP */
    vftoi4(vu, 13, 13, VX|VY);
    /* 07A FTOI4.xy vf14, vf14 ; NOP */
    vftoi4(vu, 14, 14, VX|VY);
    /* 07D NOP ; SQ.xy vf13, 2(vi10) */
    vsq(vu, 13, VI(10) + 2, VX|VY);
    /* 07E NOP ; SQ.xy vf14, 2(vi11) */
    vsq(vu, 14, VI(11) + 2, VX|VY);
    /* 07F NOP ; IADDIU vi03, vi03, 0x6 */
    VI(3) = (short)(VI(3) + 0x6);
    /* 080 NOP ; XGKICK vi04 */
    vu->xgkick(vu, (unsigned short)VI(4));
L_0x082:
    /* 082 NOP ; IADDIU vi06, vi06, 0x1 */
    VI(6) = (short)(VI(6) + 0x1);
    /* 083 NOP ; LQ.xyzw vf10, 13(vi06) */
    vlq(vu, 10, VI(6) + 13, VXYZW);
    /* 084 NOP ; IADDI vi05, vi05, -1 */
    VI(5) = (short)(VI(5) + -1);
    /* 085 NOP ; IADDIU vi04, vi04, 0x7 */
    VI(4) = (short)(VI(4) + 0x7);
    /* 086 NOP ; IBNE vi05, vi00, 0x054 */
    br = VI(5) != 0;
    /* 087 NOP ; IADDIU vi03, vi04, 0x1 */
    VI(3) = (short)(VI(4) + 0x1);
    if (br)
        goto L_0x054;
    /* 089 [E] NOP ; NOP */
    return;
L_0x08B:
    /* 08B NOP ; B 0x000 (MSCNT entry: runs the whole program again) */
    goto L_0x000;

}

/* 0x003FF220, 0x330 bytes. VU1 block: the weather lines (rain streaks; func_002E7BA0 calls the
 * block, the data and MSCAL come from the caller's VIF list). Fixed data: 0-7 = a table of eight
 * offsets, 8 = the colour quadword, 9.x = the streak length, 16-19 = the projection matrix
 * (vf01-vf04), 20-23 = the clip matrix (vf05-vf08), 24 = the GIF tag, points from 25. For each of
 * the 100 points p the streak runs from p to p + offset * length, the offset picked from the
 * table by the low 3 bits of the point's address. Both ends are clip-tested and projected; each
 * streak writes the colour and the two XYZ (FTOI4) after the GIF tag copied to 125, and the ends
 * of a streak with a clipped end get the w word 0xFFFF8000 (ADC bit: not drawn). Two streaks per
 * loop pass, software-pipelined; the packet at 125 is kicked at the end. Only entry 0. */
void vu1_block_003FF220(Vu1 *vu, int entry)
{
    int br;
    float qn;
    unsigned int clip_old;

    (void)entry;
    vu_reset_zero(vu);
    /* 000 NOP ; LQ.xyzw vf11, 24(vi00) */
    vlq(vu, 11, 24, VXYZW);
    /* 001 NOP ; LQ.xyzw vf09, 8(vi00) */
    vlq(vu, 9, 8, VXYZW);
    /* 002 NOP ; LQ.xyzw vf10, 9(vi00) */
    vlq(vu, 10, 9, VXYZW);
    /* 003 NOP ; IADDIU vi03, vi00, 0x1 */
    VI(3) = 0x1;
    /* 004 NOP ; SQ.xyzw vf11, 125(vi00) */
    vsq(vu, 11, 125, VXYZW);
    /* 005 NOP ; IADDIU vi07, vi03, 0x18 */
    VI(7) = (short)(VI(3) + 0x18);
    /* 006 NOP ; IADDIU vi02, vi03, 0x7D */
    VI(2) = (short)(VI(3) + 0x7D);
    /* 007 NOP ; LQ.xyzw vf05, 20(vi00) */
    vlq(vu, 5, 20, VXYZW);
    /* 008 NOP ; LQ.xyzw vf06, 21(vi00) */
    vlq(vu, 6, 21, VXYZW);
    /* 009 NOP ; LQ.xyzw vf07, 22(vi00) */
    vlq(vu, 7, 22, VXYZW);
    /* 00A NOP ; LQ.xyzw vf08, 23(vi00) */
    vlq(vu, 8, 23, VXYZW);
    /* 00B NOP ; IADDIU vi03, vi00, 0x64 */
    VI(3) = 0x64;
    /* 00C NOP ; IADDIU vi04, vi00, 0x7 */
    VI(4) = 0x7;
    /* 00D NOP ; IADDIU vi05, vi00, 0x0 */
    VI(5) = 0x0;
    /* 00E NOP ; LQI.xyzw vf11, (vi07++) */
    vlq(vu, 11, VI(7)++, VXYZW);
    /* 00F NOP ; LQ.xyzw vf12, 0(vi05) */
    vlq(vu, 12, VI(5), VXYZW);
    /* 010 NOP ; IAND vi05, vi07, vi04 */
    VI(5) = (short)(VI(7) & VI(4));
    /* 011 NOP ; IADDIU vi06, vi00, 0x7FFF */
    VI(6) = 0x7FFF;
    /* 012 NOP ; LQI.xyzw vf21, (vi07++) */
    vlq(vu, 21, VI(7)++, VXYZW);
    /* 013 MULx.xyzw vf12, vf12, vf10x ; LQ.xyzw vf22, 0(vi05) */
    vfb(vu, OP_MUL, 12, 12, VF(10)[0], VXYZW);
    vlq(vu, 22, VI(5), VXYZW);
    /* 014 ADD.xyzw vf12, vf11, vf12 ; IAND vi05, vi07, vi04 */
    vfv(vu, OP_ADD, 12, 11, 12, VXYZW);
    VI(5) = (short)(VI(7) & VI(4));
    /* 015 MULAx.xyzw ACC, vf05, vf11x ; IADDIU vi06, vi06, 0x1 */
    vfb(vu, OP_MUL, ACC_D, 5, VF(11)[0], VXYZW);
    VI(6) = (short)(VI(6) + 0x1);
    /* 016 MADDAy.xyzw ACC, vf06, vf11y ; LQ.xyzw vf01, 16(vi00) */
    vfb(vu, OP_MADD, ACC_D, 6, VF(11)[1], VXYZW);
    vlq(vu, 1, 16, VXYZW);
    /* 017 MADDAz.xyzw ACC, vf07, vf11z ; LQ.xyzw vf02, 17(vi00) */
    vfb(vu, OP_MADD, ACC_D, 7, VF(11)[2], VXYZW);
    vlq(vu, 2, 17, VXYZW);
    /* 018 MADDw.xyzw vf13, vf08, vf00w ; LQ.xyzw vf03, 18(vi00) */
    vfb(vu, OP_MADD, 13, 8, VF(0)[3], VXYZW);
    vlq(vu, 3, 18, VXYZW);
    /* 019 MULAx.xyzw ACC, vf05, vf12x ; LQ.xyzw vf04, 19(vi00) */
    vfb(vu, OP_MUL, ACC_D, 5, VF(12)[0], VXYZW);
    vlq(vu, 4, 19, VXYZW);
    /* 01A MADDAy.xyzw ACC, vf06, vf12y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 6, VF(12)[1], VXYZW);
    /* 01B MADDAz.xyzw ACC, vf07, vf12z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 7, VF(12)[2], VXYZW);
    /* 01C MADDw.xyzw vf14, vf08, vf00w ; NOP */
    vfb(vu, OP_MADD, 14, 8, VF(0)[3], VXYZW);
    /* 01D MULAx.xyzw ACC, vf01, vf11x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 1, VF(11)[0], VXYZW);
    /* 01E MADDAy.xyzw ACC, vf02, vf11y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 2, VF(11)[1], VXYZW);
    /* 01F MADDAz.xyzw ACC, vf03, vf11z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 3, VF(11)[2], VXYZW);
    /* 020 MADDw.xyzw vf15, vf04, vf00w ; FCSET 0x000000 */
    vfb(vu, OP_MADD, 15, 4, VF(0)[3], VXYZW);
    vu->clip = 0x0;
    /* 021 CLIPw.xyz vf13, vf13w ; NOP */
    vclip(vu, 13, 13);
    /* 022 CLIPw.xyz vf14, vf14w ; NOP */
    clip_old = vu->clip;
    vclip(vu, 14, 14);
    /* 023 MULAx.xyzw ACC, vf01, vf12x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 1, VF(12)[0], VXYZW);
    /* 024 MADDAy.xyzw ACC, vf02, vf12y ; DIV Q, vf00w, vf15w */
    vfb(vu, OP_MADD, ACC_D, 2, VF(12)[1], VXYZW);
    vu->q = VF(0)[3] / VF(15)[3];
    /* 025 MADDAz.xyzw ACC, vf03, vf12z ; FCEQ vi01, 0x000000: the flags hold the CLIP of 021
     * but not yet the one of 022 (three pairs before), so only the first end of the first segment
     * is tested (the loop's own tests at 041 / 05B see both ends) */
    vfb(vu, OP_MADD, ACC_D, 3, VF(12)[2], VXYZW);
    VI(1) = (clip_old == 0x0);
    /* 026 MADDw.xyzw vf16, vf04, vf00w ; NOP */
    vfb(vu, OP_MADD, 16, 4, VF(0)[3], VXYZW);
L_0x027:
    /* 027 MULx.xyzw vf22, vf22, vf10x ; NOP */
    vfb(vu, OP_MUL, 22, 22, VF(10)[0], VXYZW);
    /* 028 ADD.xyzw vf22, vf21, vf22 ; LQI.xyzw vf11, (vi07++) */
    vfv(vu, OP_ADD, 22, 21, 22, VXYZW);
    vlq(vu, 11, VI(7)++, VXYZW);
    /* 029 MULAx.xyzw ACC, vf05, vf21x ; LQ.xyzw vf12, 0(vi05) */
    vfb(vu, OP_MUL, ACC_D, 5, VF(21)[0], VXYZW);
    vlq(vu, 12, VI(5), VXYZW);
    /* 02A MADDAy.xyzw ACC, vf06, vf21y ; IAND vi05, vi07, vi04 */
    vfb(vu, OP_MADD, ACC_D, 6, VF(21)[1], VXYZW);
    VI(5) = (short)(VI(7) & VI(4));
    /* 02B MADDAz.xyzw ACC, vf07, vf21z ; DIV Q, vf00w, vf16w (in Q from 032 on) */
    vfb(vu, OP_MADD, ACC_D, 7, VF(21)[2], VXYZW);
    qn = VF(0)[3] / VF(16)[3];
    /* 02C MULq.xyzw vf17, vf15, Q ; NOP (Q = 1 / vf15w, from the DIV 8 pairs before) */
    vfb(vu, OP_MUL, 17, 15, vu->q, VXYZW);
    vu->q = qn;
    /* 02D MADDw.xyzw vf23, vf08, vf00w ; NOP */
    vfb(vu, OP_MADD, 23, 8, VF(0)[3], VXYZW);
    /* 02E MULAx.xyzw ACC, vf05, vf22x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 5, VF(22)[0], VXYZW);
    /* 02F MADDAy.xyzw ACC, vf06, vf22y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 6, VF(22)[1], VXYZW);
    /* 030 FTOI4.xyzw vf19, vf17 ; NOP */
    vftoi4(vu, 19, 17, VXYZW);
    /* 031 MADDAz.xyzw ACC, vf07, vf22z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 7, VF(22)[2], VXYZW);
    /* 032 MULq.xyzw vf18, vf16, Q ; NOP */
    vfb(vu, OP_MUL, 18, 16, vu->q, VXYZW);
    /* 033 MADDw.xyzw vf24, vf08, vf00w ; NOP */
    vfb(vu, OP_MADD, 24, 8, VF(0)[3], VXYZW);
    /* 034 MULAx.xyzw ACC, vf01, vf21x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 1, VF(21)[0], VXYZW);
    /* 035 MADDAy.xyzw ACC, vf02, vf21y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 2, VF(21)[1], VXYZW);
    /* 036 FTOI4.xyzw vf20, vf18 ; SQI.xyzw vf09, (vi02++) */
    vftoi4(vu, 20, 18, VXYZW);
    vsq(vu, 9, VI(2)++, VXYZW);
    /* 037 MADDAz.xyzw ACC, vf03, vf21z ; IBNE vi01, vi00, 0x03B */
    vfb(vu, OP_MADD, ACC_D, 3, VF(21)[2], VXYZW);
    br = VI(1) != 0;
    /* 038 MADDw.xyzw vf25, vf04, vf00w ; FCSET 0x000000 */
    vfb(vu, OP_MADD, 25, 4, VF(0)[3], VXYZW);
    vu->clip = 0x0;
    if (br)
        goto L_0x03B;
    /* 039 NOP ; MFIR.w vf19, vi06 */
    vmfir(vu, 19, VI(6), VW);
    /* 03A NOP ; MFIR.w vf20, vi06 */
    vmfir(vu, 20, VI(6), VW);
L_0x03B:
    /* 03B CLIPw.xyz vf23, vf23w ; NOP */
    vclip(vu, 23, 23);
    /* 03C CLIPw.xyz vf24, vf24w ; LQI.xyzw vf21, (vi07++) */
    vclip(vu, 24, 24);
    vlq(vu, 21, VI(7)++, VXYZW);
    /* 03D MULAx.xyzw ACC, vf01, vf22x ; DIV Q, vf00w, vf25w */
    vfb(vu, OP_MUL, ACC_D, 1, VF(22)[0], VXYZW);
    vu->q = VF(0)[3] / VF(25)[3];
    /* 03E MADDAy.xyzw ACC, vf02, vf22y ; SQI.xyzw vf19, (vi02++) */
    vfb(vu, OP_MADD, ACC_D, 2, VF(22)[1], VXYZW);
    vsq(vu, 19, VI(2)++, VXYZW);
    /* 03F MADDAz.xyzw ACC, vf03, vf22z ; SQI.xyzw vf20, (vi02++) */
    vfb(vu, OP_MADD, ACC_D, 3, VF(22)[2], VXYZW);
    vsq(vu, 20, VI(2)++, VXYZW);
    /* 040 MADDw.xyzw vf26, vf04, vf00w ; IADDIU vi03, vi03, 0x7FFF: the 15-bit immediate is
     * 0x7FFF (an assembler's -1), so two adds per pass take 2 off the 16-bit counter; the test
     * at 042 never sees 0 for the even count 100, the one at 05A ends the loop after 50 passes */
    vfb(vu, OP_MADD, 26, 4, VF(0)[3], VXYZW);
    VI(3) = (short)(VI(3) + 0x7FFF);
    /* 041 MULx.xyzw vf12, vf12, vf10x ; FCEQ vi01, 0x000000 */
    vfb(vu, OP_MUL, 12, 12, VF(10)[0], VXYZW);
    VI(1) = (vu->clip == 0x0);
    /* 042 ADD.xyzw vf12, vf11, vf12 ; IBEQ vi03, vi00, 0x05C */
    vfv(vu, OP_ADD, 12, 11, 12, VXYZW);
    br = VI(3) == 0;
    /* 043 MULAx.xyzw ACC, vf05, vf11x ; LQ.xyzw vf22, 0(vi05) */
    vfb(vu, OP_MUL, ACC_D, 5, VF(11)[0], VXYZW);
    vlq(vu, 22, VI(5), VXYZW);
    if (br)
        goto L_0x05C;
    /* 044 MADDAy.xyzw ACC, vf06, vf11y ; DIV Q, vf00w, vf26w (in Q from 04B on) */
    vfb(vu, OP_MADD, ACC_D, 6, VF(11)[1], VXYZW);
    qn = VF(0)[3] / VF(26)[3];
    /* 045 MULq.xyzw vf27, vf25, Q ; IAND vi05, vi07, vi04 (Q = 1 / vf25w from 03D) */
    vfb(vu, OP_MUL, 27, 25, vu->q, VXYZW);
    vu->q = qn;
    VI(5) = (short)(VI(7) & VI(4));
    /* 046 MADDAz.xyzw ACC, vf07, vf11z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 7, VF(11)[2], VXYZW);
    /* 047 MADDw.xyzw vf13, vf08, vf00w ; NOP */
    vfb(vu, OP_MADD, 13, 8, VF(0)[3], VXYZW);
    /* 048 MULAx.xyzw ACC, vf05, vf12x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 5, VF(12)[0], VXYZW);
    /* 049 FTOI4.xyzw vf29, vf27 ; NOP */
    vftoi4(vu, 29, 27, VXYZW);
    /* 04A MADDAy.xyzw ACC, vf06, vf12y ; NOP */
    vfb(vu, OP_MADD, ACC_D, 6, VF(12)[1], VXYZW);
    /* 04B MULq.xyzw vf28, vf26, Q ; NOP */
    vfb(vu, OP_MUL, 28, 26, vu->q, VXYZW);
    /* 04C MADDAz.xyzw ACC, vf07, vf12z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 7, VF(12)[2], VXYZW);
    /* 04D MADDw.xyzw vf14, vf08, vf00w ; NOP */
    vfb(vu, OP_MADD, 14, 8, VF(0)[3], VXYZW);
    /* 04E MULAx.xyzw ACC, vf01, vf11x ; NOP */
    vfb(vu, OP_MUL, ACC_D, 1, VF(11)[0], VXYZW);
    /* 04F FTOI4.xyzw vf30, vf28 ; SQI.xyzw vf09, (vi02++) */
    vftoi4(vu, 30, 28, VXYZW);
    vsq(vu, 9, VI(2)++, VXYZW);
    /* 050 MADDAy.xyzw ACC, vf02, vf11y ; IBNE vi01, vi00, 0x054 */
    vfb(vu, OP_MADD, ACC_D, 2, VF(11)[1], VXYZW);
    br = VI(1) != 0;
    /* 051 MADDAz.xyzw ACC, vf03, vf11z ; NOP */
    vfb(vu, OP_MADD, ACC_D, 3, VF(11)[2], VXYZW);
    if (br)
        goto L_0x054;
    /* 052 NOP ; MFIR.w vf29, vi06 */
    vmfir(vu, 29, VI(6), VW);
    /* 053 NOP ; MFIR.w vf30, vi06 */
    vmfir(vu, 30, VI(6), VW);
L_0x054:
    /* 054 MADDw.xyzw vf15, vf04, vf00w ; FCSET 0x000000 */
    vfb(vu, OP_MADD, 15, 4, VF(0)[3], VXYZW);
    vu->clip = 0x0;
    /* 055 CLIPw.xyz vf13, vf13w ; NOP */
    vclip(vu, 13, 13);
    /* 056 CLIPw.xyz vf14, vf14w ; SQI.xyzw vf29, (vi02++) */
    vclip(vu, 14, 14);
    vsq(vu, 29, VI(2)++, VXYZW);
    /* 057 MULAx.xyzw ACC, vf01, vf12x ; SQI.xyzw vf30, (vi02++) */
    vfb(vu, OP_MUL, ACC_D, 1, VF(12)[0], VXYZW);
    vsq(vu, 30, VI(2)++, VXYZW);
    /* 058 MADDAy.xyzw ACC, vf02, vf12y ; IADDIU vi03, vi03, 0x7FFF */
    vfb(vu, OP_MADD, ACC_D, 2, VF(12)[1], VXYZW);
    VI(3) = (short)(VI(3) + 0x7FFF);
    /* 059 MADDAz.xyzw ACC, vf03, vf12z ; DIV Q, vf00w, vf15w */
    vfb(vu, OP_MADD, ACC_D, 3, VF(12)[2], VXYZW);
    vu->q = VF(0)[3] / VF(15)[3];
    /* 05A MADDw.xyzw vf16, vf04, vf00w ; IBNE vi03, vi00, 0x027 */
    vfb(vu, OP_MADD, 16, 4, VF(0)[3], VXYZW);
    br = VI(3) != 0;
    /* 05B NOP ; FCEQ vi01, 0x000000 */
    VI(1) = (vu->clip == 0x0);
    if (br)
        goto L_0x027;
L_0x05C:
    /* 05C NOP ; IADDIU vi10, vi00, 0x7D */
    VI(10) = 0x7D;
    /* 05D NOP ; XGKICK vi10 */
    vu->xgkick(vu, (unsigned short)VI(10));
    /* 05E [E] NOP ; NOP */
    return;

}
