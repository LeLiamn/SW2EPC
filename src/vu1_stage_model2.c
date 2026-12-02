/*
 * vu1_stage_model.c - VU1 microprograms: the stage models (lit, fogged, textured triangles with
 * clipping against five planes of the view volume).
 *
 * Translated by hand from the VU1 microcode in the executable's DMA list (see src/vu1_state.h for
 * the model). Not used by the build: the PS2 runs the real microcode and the PC port runs it
 * through its own VU1 emulation; this is the readable C form of what the programs do.
 *
 * The block is sent by func_001FD5F0 (stage_tex.c), which then unpacks 11 quadwords to VU memory
 * 0-10 and starts program 0 (MSCAL 0):
 *   0      light / fade values (vf09): x fade scale, z the Q written with each vertex, w fade
 *          distance (unlit models: (1, 0, 1, 1000000), i.e. no fading)
 *   1-4    clip matrix (vf01-vf04: the camera's view x screen matrix, camera +0xC0)
 *   5-8    screen matrix (vf05-vf08: camera +0x80), applied to the clip-space positions
 *   9      fog values (vf10): x scale, y start, z end, w maximum (also the colour clamp)
 *   10     GIF tag template (vf11; its NLOOP / EOP word is rewritten for every packet)
 * Each model batch adds (outside this block's sender) 11 vf31 (xy UV offset, w colour scale),
 * 12-15 the model matrix (vf27-vf30) and 16-19 the light matrix (vf23-vf25: light directions /
 * colours, vf26: ambient colour, also the light minimum), then a batch at the VIF1 TOP buffer
 * (vi08) and MSCNT:
 *   TOP+2  header: x = vertex count (low 14 bits); w bit 0 = triangle list (else strip), bit 2 =
 *          draw without clipping
 *   TOP+3  4 arrays of `count` quadwords: UV (s, t, -, -), colour (4 ints), position (xyz),
 *          normal (xyz)
 * GIF packets are built at TOP+0xD7 (two halves, TOP+0xD7 and TOP+0x143, when clipping) as
 * STQ / RGBAQ / XYZF2 triples and sent with XGKICK.
 *
 * Program 1 (MSCNT, micro 0x00D) per batch:
 *   - 0x00D-0x04B: every vertex is transformed in place: position by the model matrix then the
 *     clip matrix (stored back as a clip-space position), normal by the light matrix (clamped
 *     below by the ambient colour), colour x light, clamped to fog w, alpha x fade x vf31.w; UV +
 *     vf31.xy. The clip flags count the vertices outside the view volume.
 *   - none outside -> 0x2A9: perspective divide, fog, and one packet for the whole batch.
 *   - all outside -> an empty packet (EOP, NLOOP 0).
 *   - header bit 2 -> 0x2D0: transform and draw directly, a vertex whose last three vertices are
 *     not all inside gets the ADC bit (no drawing kick).
 *   - else -> 0x05D: every triangle (list: 3 vertices each; strip: one more vertex each) is
 *     copied to a polygon buffer (TOP+0x1AF, first vertex repeated at the end) and clipped
 *     (Sutherland-Hodgman) against z >= -w, y >= -w, x <= w, y <= w and x >= -w, ping-ponging
 *     between TOP+0x1AF and TOP+0x1CD; the result (in TOP+0x1CD) is drawn as a fan / strip of
 *     its vertices, packets alternating between the two halves of the output buffer (0x29F).
 *
 * Timing: the model executes pair after pair. That matches the hardware here: the VU stalls on
 * FMAC / integer register hazards, every Q read comes 7 or more pairs after its DIV, and every
 * clip flag read (FCGET / FCAND / FCOR) comes 4 or more pairs after the CLIP it tests. No pair
 * has an upper instruction writing what its lower one reads or the other way round.
 */

#define SW2E_FILE_VU1_STAGE_MODEL2_C
#include "vu1_state.h"

#define VF(n) (vu->vf[n])
#define VI(n) (vu->vi[n])

#define VXY (VX | VY)
#define VXYZ (VX | VY | VZ)
#define VYZW (VY | VZ | VW)
#define VXYZW (VX | VY | VZ | VW)

/* component k (0 = x .. 3 = w) is in the dest mask m */
#define VM(m, k) ((m) & (8 >> (k)))

typedef union {
    float f;
    int i;
} VuWord;

/* vf0 always reads as (0, 0, 0, 1) */
static const float k_vf0[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

/* fd = fs + ft (per component); the same for sub, mul, max, mini */
static void v_add(float *d, const float *s, const float *t, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] + t[k];
}

static void v_sub(float *d, const float *s, const float *t, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] - t[k];
}

static void v_mul(float *d, const float *s, const float *t, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] * t[k];
}

static void v_max(float *d, const float *s, const float *t, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] > t[k] ? s[k] : t[k];
}

static void v_mini(float *d, const float *s, const float *t, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] < t[k] ? s[k] : t[k];
}

/* fd = fs op f: broadcast (ft.x/y/z/w), Q and I forms; f is read before any component is
 * written */
static void v_addf(float *d, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] + f;
}

static void v_subf(float *d, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] - f;
}

static void v_mulf(float *d, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] * f;
}

static void v_maxf(float *d, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] > f ? s[k] : f;
}

static void v_minif(float *d, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] < f ? s[k] : f;
}

static void v_abs(float *d, const float *s, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k] < 0.0f ? -s[k] : s[k];
}

static void v_move(float *d, const float *s, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = s[k];
}

/* MULAbc: ACC = fs * f */
static void v_mula(Vu1 *vu, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            vu->acc[k] = s[k] * f;
}

/* MADDAbc: ACC += fs * f */
static void v_madda(Vu1 *vu, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            vu->acc[k] += s[k] * f;
}

/* MADDbc: fd = ACC + fs * f (ACC unchanged) */
static void v_madd(Vu1 *vu, float *d, const float *s, float f, int m)
{
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = vu->acc[k] + s[k] * f;
}

/* float -> int with the VU's saturation */
static int v_toint(float f)
{
    if (f >= 2147483647.0f)
        return 0x7FFFFFFF;
    if (f <= -2147483648.0f)
        return -0x7FFFFFFF - 1;
    return (int)f;
}

/* FTOI0 / FTOI4: integer (fraction bits 0 / 4) into the register's bits */
static void v_ftoi0(float *d, const float *s, int m)
{
    VuWord w;
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k)) {
            w.i = v_toint(s[k]);
            d[k] = w.f;
        }
}

static void v_ftoi4(float *d, const float *s, int m)
{
    VuWord w;
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k)) {
            w.i = v_toint(s[k] * 16.0f);
            d[k] = w.f;
        }
}

/* ITOF0: the register's bits as an integer -> float */
static void v_itof0(float *d, const float *s, int m)
{
    VuWord w;
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k)) {
            w.f = s[k];
            d[k] = (float)w.i;
        }
}

/* CLIPw.xyz fs, ftw: the clip flags move up 6 bits, the new judgement goes in bits 0-5:
 * +x, -x, +y, -y, +z, -z (outside when beyond +|w| / -|w|) */
static void v_clip(Vu1 *vu, const float *s, float w)
{
    unsigned int b = 0;

    if (w < 0.0f)
        w = -w;
    if (s[0] > w)
        b |= 0x01;
    if (s[0] < -w)
        b |= 0x02;
    if (s[1] > w)
        b |= 0x04;
    if (s[1] < -w)
        b |= 0x08;
    if (s[2] > w)
        b |= 0x10;
    if (s[2] < -w)
        b |= 0x20;
    vu->clip = ((vu->clip << 6) | b) & 0xFFFFFF;
}

/* MTIR: the low 16 bits of a float register field */
static short v_mtir(float f)
{
    VuWord w;

    w.f = f;
    return (short)w.i;
}

/* MFIR: the sign-extended integer register into the masked fields */
static void v_mfir(float *d, short v, int m)
{
    VuWord w;
    int k;

    w.i = v;
    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = w.f;
}

/* LQ / SQ: the masked fields of the quadword at qaddr */
static void v_lq(Vu1 *vu, float *d, int qaddr, int m)
{
    const float *q = VU_MEM(vu, qaddr);
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            d[k] = q[k];
}

static void v_sq(Vu1 *vu, const float *s, int qaddr, int m)
{
    float *q = VU_MEM(vu, qaddr);
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            q[k] = s[k];
}

/* ISW: the integer register (zero-extended) into the masked words of the quadword at qaddr */
static void v_isw(Vu1 *vu, short v, int qaddr, int m)
{
    int *q = VU_IMEM(vu, qaddr);
    int k;

    for (k = 0; k < 4; k++)
        if (VM(m, k))
            q[k] = (unsigned short)v;
}

/* 0x003FAF90, 0x18E0 bytes. VU1 block: the stage model programs (788 pairs, micro 0x000-0x313).
 * Program 0 (micro 0x000, MSCAL 0) loads the per-frame constants; program 1 (micro 0x00D,
 * MSCNT) transforms, lights, fogs, clips and draws one batch of triangles (see the top of the
 * file). Entry `entry` is the micro address the VIF starts at (0 for MSCAL 0, or the pair after
 * an E bit for MSCNT). */
void vu1_block_003FAF90(Vu1 *vu, int entry)
{
    int t;

    switch (entry) {
    case 0x00D:
        goto L_0x00D;
    default:
        break;
    }

    /* ---- program 0: constants ---- */
    v_lq(vu, VF(1), 1, VXYZW);                               /* 000 LQ.xyzw vf01, 1(vi00) */
    v_lq(vu, VF(2), 2, VXYZW);                               /* 001 LQ.xyzw vf02, 2(vi00) */
    v_lq(vu, VF(3), 3, VXYZW);                               /* 002 LQ.xyzw vf03, 3(vi00) */
    v_lq(vu, VF(4), 4, VXYZW);                               /* 003 LQ.xyzw vf04, 4(vi00) */
    v_lq(vu, VF(5), 5, VXYZW);                               /* 004 LQ.xyzw vf05, 5(vi00) */
    v_lq(vu, VF(6), 6, VXYZW);                               /* 005 LQ.xyzw vf06, 6(vi00) */
    v_lq(vu, VF(7), 7, VXYZW);                               /* 006 LQ.xyzw vf07, 7(vi00) */
    v_lq(vu, VF(8), 8, VXYZW);                               /* 007 LQ.xyzw vf08, 8(vi00) */
    v_lq(vu, VF(9), 0, VXYZW);                               /* 008 LQ.xyzw vf09, 0(vi00) */
    v_lq(vu, VF(10), 9, VXYZW);                              /* 009 LQ.xyzw vf10, 9(vi00) */
    v_lq(vu, VF(11), 10, VXYZW);                             /* 00A LQ.xyzw vf11, 10(vi00) */

    /* ---- program 0 ends here; the branches to 0x00B end program 1 (E bit at 0x00B, delay pair
     * 0x00C) ---- */
L_0x00B:
    /* 00B [E] NOP ; NOP: end of the program after the next pair */
    return;

    /* ---- program 1: batch header, model / light matrices, set-up of the transform loop ---- */
L_0x00D:
    VI(8) = (short)vu->xtop(vu);                             /* 00D XTOP vi08 */
    v_lq(vu, VF(14), VI(8) + 2, VXYZW);                      /* 00E LQ.xyzw vf14, 2(vi08) */
    VI(9) = (short)(VI(8) + 0xD7);                           /* 00F IADDIU vi09, vi08, 0xD7 */
    VI(6) = 0x3FFF;                                          /* 010 IADDIU vi06, vi00, 0x3FFF */
    v_lq(vu, VF(31), 11, VXYZW);                             /* 011 LQ.xyzw vf31, 11(vi00) */
    VI(13) = v_mtir(VF(14)[3]);                              /* 012 MTIR vi13, vf14w */
    VI(3) = v_mtir(VF(14)[0]);                               /* 013 MTIR vi03, vf14x */
    v_addf(VF(14), VF(14), k_vf0[0], VW);                    /* 014 ADDx.w vf14, vf14, vf00x */
    v_lq(vu, VF(27), 12, VXYZW);                             /* 014 LQ.xyzw vf27, 12(vi00) */
    v_lq(vu, VF(28), 13, VXYZW);                             /* 015 LQ.xyzw vf28, 13(vi00) */
    v_lq(vu, VF(29), 14, VXYZW);                             /* 016 LQ.xyzw vf29, 14(vi00) */
    v_lq(vu, VF(30), 15, VXYZW);                             /* 017 LQ.xyzw vf30, 15(vi00) */
    v_sq(vu, VF(14), VI(9), VXYZW);                          /* 018 SQI.xyzw vf14, (vi09++) */
    VI(9)++;
    VI(5) = (short)(VI(3) & VI(6));                          /* 019 IAND vi05, vi03, vi06 */
    VI(2) = (short)(VI(8) + 0x3);                            /* 01A IADDIU vi02, vi08, 0x3 */
    VI(7) = 0x4;                                             /* 01B IADDIU vi07, vi00, 0x4 */
    VI(7) = (short)(VI(13) & VI(7));                         /* 01C IAND vi07, vi13, vi07 */
    VI(4) = (short)(VI(2) + VI(5));                          /* 01D IADD vi04, vi02, vi05 */
    v_lq(vu, VF(17), VI(4), VXYZW);                          /* 01E LQ.xyzw vf17, 0(vi04) */
    VI(4) = (short)(VI(4) + VI(5));                          /* 01F IADD vi04, vi04, vi05 */
    v_lq(vu, VF(18), VI(4), VXYZ);                           /* 020 LQ.xyz vf18, 0(vi04) */
    VI(4) = (short)(VI(4) + VI(5));                          /* 021 IADD vi04, vi04, vi05 */
    v_itof0(VF(17), VF(17), VXYZW);                          /* 022 ITOF0.xyzw vf17, vf17 */
    v_lq(vu, VF(19), VI(4), VXYZ);                           /* 022 LQ.xyz vf19, 0(vi04) */
    v_lq(vu, VF(23), 16, VXYZW);                             /* 023 LQ.xyzw vf23, 16(vi00) */
    v_mula(vu, VF(27), VF(18)[0], VXYZW);                    /* 024 MULAx.xyzw ACC, vf27, vf18x */
    v_lq(vu, VF(24), 17, VXYZW);                             /* 024 LQ.xyzw vf24, 17(vi00) */
    v_madda(vu, VF(28), VF(18)[1], VXYZW);                   /* 025 MADDAy.xyzw ACC, vf28, vf18y */
    v_lq(vu, VF(25), 18, VXYZW);                             /* 025 LQ.xyzw vf25, 18(vi00) */
    v_madda(vu, VF(29), VF(18)[2], VXYZW);                   /* 026 MADDAz.xyzw ACC, vf29, vf18z */
    v_lq(vu, VF(26), 19, VXYZW);                             /* 026 LQ.xyzw vf26, 19(vi00) */
    v_madd(vu, VF(18), VF(30), k_vf0[3], VXYZW);             /* 027 MADDw.xyzw vf18, vf30, vf00w */
    VI(6) = VI(5);                                           /* 027 IADD vi06, vi00, vi05 */
    v_mula(vu, VF(23), VF(19)[0], VXYZW);                    /* 028 MULAx.xyzw ACC, vf23, vf19x */
    VI(3) = VI(5);                                           /* 028 IADD vi03, vi00, vi05 */
    v_madda(vu, VF(24), VF(19)[1], VXYZW);                   /* 029 MADDAy.xyzw ACC, vf24, vf19y */
    if (VI(7) != 0) {                                     /* 029 IBNE vi07, vi00, 0x2D0 */
        v_madda(vu, VF(25), VF(19)[2], VXYZW);                   /* 02A MADDAz.xyzw ACC, vf25, vf19z */
        VI(14) = 0x0;                                            /* 02A IADDIU vi14, vi00, 0x0 */
        goto L_0x2D0;
    }
    v_madda(vu, VF(25), VF(19)[2], VXYZW);                   /* 02A MADDAz.xyzw ACC, vf25, vf19z */
    VI(14) = 0x0;                                            /* 02A IADDIU vi14, vi00, 0x0 */
    v_madd(vu, VF(19), VF(26), k_vf0[3], VXYZW);             /* 02B MADDw.xyzw vf19, vf26, vf00w */
    VI(4) = (short)(VI(4) - VI(5));                          /* 02B ISUB vi04, vi04, vi05 */
    v_mula(vu, VF(1), VF(18)[0], VXYZW);                     /* 02C MULAx.xyzw ACC, vf01, vf18x */
    VI(4) = (short)(VI(4) - VI(5));                          /* 02C ISUB vi04, vi04, vi05 */
    v_madda(vu, VF(2), VF(18)[1], VXYZW);                    /* 02D MADDAy.xyzw ACC, vf02, vf18y */
    v_lq(vu, VF(16), VI(2), VXYZW);                          /* 02D LQ.xyzw vf16, 0(vi02) */
    v_madda(vu, VF(3), VF(18)[2], VXYZW);                    /* 02E MADDAz.xyzw ACC, vf03, vf18z */
    vu->clip = 0x000000;                                     /* 02E FCSET 0x000000 */
    v_madd(vu, VF(14), VF(4), VF(18)[3], VXYZW);             /* 02F MADDw.xyzw vf14, vf04, vf18w */
    VI(11) = 0x7FFF;                                         /* 02F IADDIU vi11, vi00, 0x7FFF */
    v_max(VF(19), VF(19), VF(26), VXYZW);                    /* 030 MAX.xyzw vf19, vf19, vf26 */
    VI(11) = (short)(VI(11) + 0x1);                          /* 030 IADDIU vi11, vi11, 0x1 */
    VI(2) = (short)(VI(2) + 0x1);                            /* 031 IADDIU vi02, vi02, 0x1 */

    /* ---- transform loop (one vertex per pass, software pipelined): UV + offset, clip-space
     * position, lit colour with alpha fade written back in place; vi03 counts the vertices
     * outside ---- */
L_0x032:
    v_add(VF(16), VF(16), VF(31), VXY);                      /* 032 ADD.xy vf16, vf16, vf31 */
    VI(10) = (short)(VI(4) - VI(5));                         /* 032 ISUB vi10, vi04, vi05 */
    v_subf(VF(20), VF(9), VF(14)[2], VW);                    /* 033 SUBz.w vf20, vf09, vf14z */
    VI(4) = (short)(VI(2) + VI(5));                          /* 033 IADD vi04, vi02, vi05 */
    v_mul(VF(17), VF(17), VF(19), VXYZ);                     /* 034 MUL.xyz vf17, vf17, vf19 */
    VI(4) = (short)(VI(4) + VI(5));                          /* 034 IADD vi04, vi04, vi05 */
    v_lq(vu, VF(18), VI(4), VXYZ);                           /* 035 LQ.xyz vf18, 0(vi04) */
    v_clip(vu, VF(14), VF(14)[3]);                           /* 036 CLIPw.xyz vf14, vf14w */
    VI(4) = (short)(VI(4) + VI(5));                          /* 036 IADD vi04, vi04, vi05 */
    v_mulf(VF(20), VF(20), VF(9)[0], VW);                    /* 037 MULx.w vf20, vf20, vf09x */
    v_lq(vu, VF(19), VI(4), VXYZ);                           /* 037 LQ.xyz vf19, 0(vi04) */
    v_minif(VF(15), VF(17), VF(10)[3], VXYZW);               /* 038 MINIw.xyzw vf15, vf17, vf10w */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 038 SQ.xyzw vf16, 0(vi10) */
    v_mula(vu, VF(27), VF(18)[0], VXYZW);                    /* 039 MULAx.xyzw ACC, vf27, vf18x */
    VI(4) = (short)(VI(4) - VI(5));                          /* 039 ISUB vi04, vi04, vi05 */
    v_madda(vu, VF(28), VF(18)[1], VXYZW);                   /* 03A MADDAy.xyzw ACC, vf28, vf18y */
    VI(4) = (short)(VI(4) - VI(5));                          /* 03A ISUB vi04, vi04, vi05 */
    v_minif(VF(20), VF(20), k_vf0[3], VW);                   /* 03B MINIw.w vf20, vf20, vf00w */
    VI(10) = (short)(VI(10) + VI(5));                        /* 03B IADD vi10, vi10, vi05 */
    v_madda(vu, VF(29), VF(18)[2], VXYZW);                   /* 03C MADDAz.xyzw ACC, vf29, vf18z */
    VI(10) = (short)(VI(10) + VI(5));                        /* 03C IADD vi10, vi10, vi05 */
    v_madd(vu, VF(18), VF(30), k_vf0[3], VXYZW);             /* 03D MADDw.xyzw vf18, vf30, vf00w */
    VI(1) = (short)(vu->clip & 0xFFF);                       /* 03D FCGET vi01 */
    v_mula(vu, VF(23), VF(19)[0], VXYZW);                    /* 03E MULAx.xyzw ACC, vf23, vf19x */
    VI(14) = (short)(VI(14) | VI(1));                        /* 03E IOR vi14, vi14, vi01 */
    v_mulf(VF(15), VF(15), VF(20)[3], VW);                   /* 03F MULw.w vf15, vf15, vf20w */
    v_sq(vu, VF(14), VI(10), VXYZW);                         /* 03F SQ.xyzw vf14, 0(vi10) */
    v_madda(vu, VF(24), VF(19)[1], VXYZW);                   /* 040 MADDAy.xyzw ACC, vf24, vf19y */
    v_lq(vu, VF(17), VI(4), VXYZW);                          /* 040 LQ.xyzw vf17, 0(vi04) */
    v_madda(vu, VF(25), VF(19)[2], VXYZW);                   /* 041 MADDAz.xyzw ACC, vf25, vf19z */
    v_lq(vu, VF(16), VI(2), VXYZW);                          /* 041 LQ.xyzw vf16, 0(vi02) */
    v_madd(vu, VF(19), VF(26), k_vf0[3], VXYZW);             /* 042 MADDw.xyzw vf19, vf26, vf00w */
    VI(2) = (short)(VI(2) + 0x1);                            /* 042 IADDIU vi02, vi02, 0x1 */
    v_maxf(VF(15), VF(15), k_vf0[0], VXYZW);                 /* 043 MAXx.xyzw vf15, vf15, vf00x */
    VI(6) = (short)(VI(6) - 1);                              /* 043 IADDI vi06, vi06, -1 */
    v_mula(vu, VF(1), VF(18)[0], VXYZW);                     /* 044 MULAx.xyzw ACC, vf01, vf18x */
    VI(10) = (short)(VI(10) - VI(5));                        /* 044 ISUB vi10, vi10, vi05 */
    v_madda(vu, VF(2), VF(18)[1], VXYZW);                    /* 045 MADDAy.xyzw ACC, vf02, vf18y */
    v_madda(vu, VF(3), VF(18)[2], VXYZW);                    /* 046 MADDAz.xyzw ACC, vf03, vf18z */
    VI(1) = (vu->clip & 0x00003F) != 0;                      /* 046 FCAND vi01, 0x00003F */
    v_mulf(VF(15), VF(15), VF(31)[3], VW);                   /* 047 MULw.w vf15, vf15, vf31w */
    if (VI(1) > 0) {                                      /* 047 IBGTZ vi01, 0x04A */
        v_max(VF(19), VF(19), VF(26), VXYZW);                    /* 048 MAX.xyzw vf19, vf19, vf26 */
        goto L_0x04A;
    }
    v_max(VF(19), VF(19), VF(26), VXYZW);                    /* 048 MAX.xyzw vf19, vf19, vf26 */
    VI(3) = (short)(VI(3) - 1);                              /* 049 IADDI vi03, vi03, -1 */
L_0x04A:
    v_itof0(VF(17), VF(17), VXYZW);                          /* 04A ITOF0.xyzw vf17, vf17 */
    if (VI(6) > 0) {                                      /* 04A IBGTZ vi06, 0x032 */
        v_madd(vu, VF(14), VF(4), VF(18)[3], VXYZW);             /* 04B MADDw.xyzw vf14, vf04, vf18w */
        v_sq(vu, VF(15), VI(10), VXYZW);                         /* 04B SQ.xyzw vf15, 0(vi10) */
        goto L_0x032;
    }
    v_madd(vu, VF(14), VF(4), VF(18)[3], VXYZW);             /* 04B MADDw.xyzw vf14, vf04, vf18w */
    v_sq(vu, VF(15), VI(10), VXYZW);                         /* 04B SQ.xyzw vf15, 0(vi10) */
    VI(6) = VI(5);                                           /* 04C IADD vi06, vi00, vi05 */
    if (VI(3) <= 0) {                                     /* 04D IBLEZ vi03, 0x2A9 */
        VI(2) = (short)(VI(8) + 0x3);                            /* 04E IADDIU vi02, vi08, 0x3 */
        goto L_0x2A9;
    }
    VI(2) = (short)(VI(8) + 0x3);                            /* 04E IADDIU vi02, vi08, 0x3 */
    if (VI(3) != VI(5)) {                                 /* 04F IBNE vi03, vi05, 0x056 */
        v_sq(vu, VF(11), VI(9) - 1, VYZW);                       /* 050 SQ.yzw vf11, -1(vi09) */
        goto L_0x056;
    }
    v_sq(vu, VF(11), VI(9) - 1, VYZW);                       /* 050 SQ.yzw vf11, -1(vi09) */
    v_isw(vu, VI(11), VI(9) - 1, VX);                        /* 051 ISW.x vi11, -1(vi09) */
    VI(11) = (short)(VI(8) + 0xD7);                          /* 053 IADDIU vi11, vi08, 0xD7 */
    /* 054 B 0x00B */
    vu->xgkick(vu, (unsigned short)VI(11));                  /* 055 XGKICK vi11 */
    goto L_0x00B;

    /* ---- some vertices outside: clip every triangle (vi13 = 1: list, 3 vertices per triangle; else
     * strip) ---- */
L_0x056:
    VI(4) = 0x1;                                             /* 056 IADDIU vi04, vi00, 0x1 */
    VI(13) = (short)(VI(13) & VI(4));                        /* 057 IAND vi13, vi13, vi04 */
    vu->clip = 0x000000;                                     /* 058 FCSET 0x000000 */
    if (VI(13) > 0) {                                     /* 059 IBGTZ vi13, 0x05D */
        VI(7) = 0x2;                                             /* 05A IADDIU vi07, vi00, 0x2 */
        goto L_0x05D;
    }
    VI(7) = 0x2;                                             /* 05A IADDIU vi07, vi00, 0x2 */
    VI(7) = (short)(VI(7) - 3);                              /* 05B IADDI vi07, vi07, -3 */
    VI(6) = (short)(VI(6) - 2);                              /* 05C IADDI vi06, vi06, -2 */

    /* ---- next triangle: copy its 3 vertices (UV, colour, position) to the polygon buffer TOP+0x1AF,
     * first vertex repeated at the end ---- */
L_0x05D:
    VI(3) = (short)(VI(8) + 0x1AF);                          /* 05D IADDIU vi03, vi08, 0x1AF */
    v_lq(vu, VF(16), VI(2), VXYZW);                          /* 05E LQ.xyzw vf16, 0(vi02) */
    v_lq(vu, VF(17), VI(2) + 1, VXYZW);                      /* 05F LQ.xyzw vf17, 1(vi02) */
    v_lq(vu, VF(18), VI(2) + 2, VXYZW);                      /* 060 LQ.xyzw vf18, 2(vi02) */
    VI(4) = (short)(VI(2) + VI(5));                          /* 061 IADD vi04, vi02, vi05 */
    v_sq(vu, VF(16), VI(3) + 9, VXYZW);                      /* 062 SQ.xyzw vf16, 9(vi03) */
    v_sq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 063 SQ.xyzw vf17, 3(vi03) */
    v_sq(vu, VF(18), VI(3) + 6, VXYZW);                      /* 064 SQ.xyzw vf18, 6(vi03) */
    v_sq(vu, VF(16), VI(3), VXYZW);                          /* 065 SQI.xyzw vf16, (vi03++) */
    VI(3)++;
    v_lq(vu, VF(16), VI(4), VXYZW);                          /* 066 LQ.xyzw vf16, 0(vi04) */
    v_lq(vu, VF(17), VI(4) + 1, VXYZW);                      /* 067 LQ.xyzw vf17, 1(vi04) */
    v_lq(vu, VF(18), VI(4) + 2, VXYZW);                      /* 068 LQ.xyzw vf18, 2(vi04) */
    VI(4) = (short)(VI(4) + VI(5));                          /* 069 IADD vi04, vi04, vi05 */
    v_sq(vu, VF(16), VI(3) + 9, VXYZW);                      /* 06A SQ.xyzw vf16, 9(vi03) */
    v_sq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 06B SQ.xyzw vf17, 3(vi03) */
    v_sq(vu, VF(18), VI(3) + 6, VXYZW);                      /* 06C SQ.xyzw vf18, 6(vi03) */
    v_sq(vu, VF(16), VI(3), VXYZW);                          /* 06D SQI.xyzw vf16, (vi03++) */
    VI(3)++;
    v_lq(vu, VF(16), VI(4), VXYZW);                          /* 06E LQ.xyzw vf16, 0(vi04) */
    v_lq(vu, VF(17), VI(4) + 1, VXYZW);                      /* 06F LQ.xyzw vf17, 1(vi04) */
    v_lq(vu, VF(18), VI(4) + 2, VXYZW);                      /* 070 LQ.xyzw vf18, 2(vi04) */
    VI(4) = (short)(VI(4) + VI(5));                          /* 071 IADD vi04, vi04, vi05 */
    v_sq(vu, VF(16), VI(3) + 9, VXYZW);                      /* 072 SQ.xyzw vf16, 9(vi03) */
    v_sq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 073 SQ.xyzw vf17, 3(vi03) */
    v_sq(vu, VF(18), VI(3) + 6, VXYZW);                      /* 074 SQ.xyzw vf18, 6(vi03) */
    v_sq(vu, VF(16), VI(3), VXYZW);                          /* 075 SQ.xyzw vf16, 0(vi03) */
    if (VI(7) < 0) {                                      /* 076 IBLTZ vi07, 0x079 */
        VI(2) = (short)(VI(2) + 0x1);                            /* 077 IADDIU vi02, vi02, 0x1 */
        goto L_0x079;
    }
    VI(2) = (short)(VI(2) + 0x1);                            /* 077 IADDIU vi02, vi02, 0x1 */
    VI(2) = (short)(VI(2) + 0x2);                            /* 078 IADDIU vi02, vi02, 0x2 */
L_0x079:
    VI(3) = (short)(VI(8) + 0x1AF);                          /* 079 IADDIU vi03, vi08, 0x1AF */
    VI(12) = 0x3;                                            /* 07A IADDIU vi12, vi00, 0x3 */
    VI(13) = 0x0;                                            /* 07B IADDIU vi13, vi00, 0x0 */
    VI(10) = (short)(VI(8) + 0x1CD);                         /* 07C IADDIU vi10, vi08, 0x1CD */

    /* ---- plane z >= -w (z + w): edges of TOP+0x1AF -> TOP+0x1CD; vi12 = edges left, vi13 = vertices
     * out ---- */
L_0x07D:
    v_lq(vu, VF(20), VI(3) + 2, VXYZW);                      /* 07D LQ.xyzw vf20, 2(vi03) */
    v_lq(vu, VF(21), VI(3) + 5, VXYZW);                      /* 07E LQ.xyzw vf21, 5(vi03) */
    v_lq(vu, VF(18), VI(3) + 1, VXYZW);                      /* 07F LQ.xyzw vf18, 1(vi03) */
    v_lq(vu, VF(19), VI(3) + 4, VXYZW);                      /* 080 LQ.xyzw vf19, 4(vi03) */
    v_clip(vu, VF(20), VF(20)[3]);                           /* 081 CLIPw.xyz vf20, vf20w */
    v_lq(vu, VF(16), VI(3), VXYZW);                          /* 081 LQ.xyzw vf16, 0(vi03) */
    v_clip(vu, VF(21), VF(21)[3]);                           /* 082 CLIPw.xyz vf21, vf21w */
    v_lq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 082 LQ.xyzw vf17, 3(vi03) */
    v_addf(VF(22), VF(21), VF(21)[3], VZ);                   /* 083 ADDw.z vf22, vf21, vf21w */
    VI(12) = (short)(VI(12) - 1);                            /* 083 IADDI vi12, vi12, -1 */
    v_addf(VF(23), VF(20), VF(20)[3], VZ);                   /* 084 ADDw.z vf23, vf20, vf20w */
    VI(3) = (short)(VI(3) + 0x3);                            /* 084 IADDIU vi03, vi03, 0x3 */
    v_addf(VF(24), VF(21), VF(21)[3], VZ);                   /* 085 ADDw.z vf24, vf21, vf21w */
    v_addf(VF(25), VF(20), VF(20)[3], VZ);                   /* 086 ADDw.z vf25, vf20, vf20w */
    VI(1) = ((vu->clip | 0xFFF7DF) & 0xFFFFFF) == 0xFFFFFF;  /* 086 FCOR vi01, 0xFFF7DF */
    if (VI(1) <= 0) {                                     /* 087 IBLEZ vi01, 0x08D */
        v_subf(VF(22), VF(22), VF(23)[2], VZ);                   /* 088 SUBz.z vf22, vf22, vf23z */
        goto L_0x08D;
    }
    v_subf(VF(22), VF(22), VF(23)[2], VZ);                   /* 088 SUBz.z vf22, vf22, vf23z */
    if (VI(12) != 0) {                                    /* 089 IBNE vi12, vi00, 0x07D */
        vu->clip = 0x000000;                                     /* 08A FCSET 0x000000 */
        goto L_0x07D;
    }
    vu->clip = 0x000000;                                     /* 08A FCSET 0x000000 */
    /* 08B B 0x0D2 */
    goto L_0x0D2;
L_0x08D:
    VI(1) = ((vu->clip | 0xFFFFDF) & 0xFFFFFF) == 0xFFFFFF;  /* 08D FCOR vi01, 0xFFFFDF */
    v_subf(VF(25), VF(25), VF(24)[2], VZ);                   /* 08E SUBz.z vf25, vf25, vf24z */
    if (VI(1) > 0) {                                      /* 08E IBGTZ vi01, 0x09A */
        VI(1) = ((vu->clip | 0xFFF7FF) & 0xFFFFFF) == 0xFFFFFF;  /* 08F FCOR vi01, 0xFFF7FF */
        goto L_0x09A;
    }
    VI(1) = ((vu->clip | 0xFFF7FF) & 0xFFFFFF) == 0xFFFFFF;  /* 08F FCOR vi01, 0xFFF7FF */
    if (VI(1) > 0) {                                      /* 090 IBGTZ vi01, 0x0B7 */
        goto L_0x0B7;
    }
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 092 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 093 SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(20), VI(10), VXYZW);                         /* 094 SQI.xyzw vf20, (vi10++) */
    VI(10)++;
    vu->clip = 0x000000;                                     /* 095 FCSET 0x000000 */
    if (VI(12) != 0) {                                    /* 096 IBNE vi12, vi00, 0x07D */
        VI(13) = (short)(VI(13) + 0x1);                          /* 097 IADDIU vi13, vi13, 0x1 */
        goto L_0x07D;
    }
    VI(13) = (short)(VI(13) + 0x1);                          /* 097 IADDIU vi13, vi13, 0x1 */
    /* 098 B 0x0D2 */
    goto L_0x0D2;
L_0x09A:
    vu->q = 1.0f / VF(22)[2];                                /* 09A DIV Q, vf00w, vf22z */
    VI(13) = (short)(VI(13) + 0x2);                          /* 09B IADDIU vi13, vi13, 0x2 */
    v_mulf(VF(22), VF(23), vu->q, VZ);                       /* 0A1 MULq.z vf22, vf23, Q */
    v_sub(VF(25), VF(17), VF(16), VXYZW);                    /* 0A2 SUB.xyzw vf25, vf17, vf16 */
    v_sub(VF(24), VF(19), VF(18), VXYZW);                    /* 0A3 SUB.xyzw vf24, vf19, vf18 */
    v_sub(VF(23), VF(21), VF(20), VXYZW);                    /* 0A4 SUB.xyzw vf23, vf21, vf20 */
    v_abs(VF(22), VF(22), VZ);                               /* 0A5 ABS.z vf22, vf22 */
    v_mulf(VF(23), VF(23), VF(22)[2], VXYZW);                /* 0A9 MULz.xyzw vf23, vf23, vf22z */
    v_mulf(VF(24), VF(24), VF(22)[2], VXYZW);                /* 0AA MULz.xyzw vf24, vf24, vf22z */
    v_mulf(VF(25), VF(25), VF(22)[2], VXYZW);                /* 0AB MULz.xyzw vf25, vf25, vf22z */
    vu->clip = 0x000000;                                     /* 0AC FCSET 0x000000 */
    v_add(VF(21), VF(20), VF(23), VXYZW);                    /* 0AD ADD.xyzw vf21, vf20, vf23 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 0AD SQ.xyzw vf16, 0(vi10) */
    v_add(VF(19), VF(18), VF(24), VXYZW);                    /* 0AE ADD.xyzw vf19, vf18, vf24 */
    v_sq(vu, VF(18), VI(10) + 1, VXYZW);                     /* 0AE SQ.xyzw vf18, 1(vi10) */
    v_add(VF(17), VF(16), VF(25), VXYZW);                    /* 0AF ADD.xyzw vf17, vf16, vf25 */
    v_sq(vu, VF(20), VI(10) + 2, VXYZW);                     /* 0AF SQ.xyzw vf20, 2(vi10) */
    VI(10) = (short)(VI(10) + 0x6);                          /* 0B0 IADDIU vi10, vi10, 0x6 */
    v_sq(vu, VF(21), VI(10) - 1, VXYZW);                     /* 0B1 SQ.xyzw vf21, -1(vi10) */
    v_sq(vu, VF(19), VI(10) - 2, VXYZW);                     /* 0B2 SQ.xyzw vf19, -2(vi10) */
    if (VI(12) != 0) {                                    /* 0B3 IBNE vi12, vi00, 0x07D */
        v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 0B4 SQ.xyzw vf17, -3(vi10) */
        goto L_0x07D;
    }
    v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 0B4 SQ.xyzw vf17, -3(vi10) */
    /* 0B5 B 0x0D2 */
    goto L_0x0D2;
L_0x0B7:
    vu->q = 1.0f / VF(25)[2];                                /* 0B7 DIV Q, vf00w, vf25z */
    VI(13) = (short)(VI(13) + 0x1);                          /* 0B8 IADDIU vi13, vi13, 0x1 */
    v_mulf(VF(25), VF(24), vu->q, VZ);                       /* 0BE MULq.z vf25, vf24, Q */
    v_sub(VF(23), VF(16), VF(17), VXYZW);                    /* 0BF SUB.xyzw vf23, vf16, vf17 */
    v_sub(VF(22), VF(18), VF(19), VXYZW);                    /* 0C0 SUB.xyzw vf22, vf18, vf19 */
    v_sub(VF(24), VF(20), VF(21), VXYZW);                    /* 0C1 SUB.xyzw vf24, vf20, vf21 */
    v_abs(VF(25), VF(25), VZ);                               /* 0C2 ABS.z vf25, vf25 */
    v_mulf(VF(24), VF(24), VF(25)[2], VXYZW);                /* 0C6 MULz.xyzw vf24, vf24, vf25z */
    v_mulf(VF(22), VF(22), VF(25)[2], VXYZW);                /* 0C7 MULz.xyzw vf22, vf22, vf25z */
    v_mulf(VF(23), VF(23), VF(25)[2], VXYZW);                /* 0C8 MULz.xyzw vf23, vf23, vf25z */
    v_add(VF(20), VF(21), VF(24), VXYZW);                    /* 0CA ADD.xyzw vf20, vf21, vf24 */
    v_add(VF(18), VF(19), VF(22), VXYZW);                    /* 0CB ADD.xyzw vf18, vf19, vf22 */
    v_add(VF(16), VF(17), VF(23), VXYZW);                    /* 0CC ADD.xyzw vf16, vf17, vf23 */
    vu->clip = 0x000000;                                     /* 0CC FCSET 0x000000 */
    VI(10) = (short)(VI(10) + 0x3);                          /* 0CD IADDIU vi10, vi10, 0x3 */
    v_sq(vu, VF(20), VI(10) - 1, VXYZW);                     /* 0CE SQ.xyzw vf20, -1(vi10) */
    v_sq(vu, VF(18), VI(10) - 2, VXYZW);                     /* 0CF SQ.xyzw vf18, -2(vi10) */
    if (VI(12) != 0) {                                    /* 0D0 IBNE vi12, vi00, 0x07D */
        v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 0D1 SQ.xyzw vf16, -3(vi10) */
        goto L_0x07D;
    }
    v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 0D1 SQ.xyzw vf16, -3(vi10) */

    /* ---- no vertex left: draw nothing (0x252); else close the polygon (first vertex again at the
     * end) for the next plane ---- */
L_0x0D2:
    if (VI(13) == 0) {                                    /* 0D2 IBEQ vi13, vi00, 0x252 */
        v_lq(vu, VF(18), VI(8) + 463, VXYZW);                    /* 0D3 LQ.xyzw vf18, 463(vi08) */
        goto L_0x252;
    }
    v_lq(vu, VF(18), VI(8) + 463, VXYZW);                    /* 0D3 LQ.xyzw vf18, 463(vi08) */
    VI(12) = VI(13);                                         /* 0D4 IADD vi12, vi00, vi13 */
    v_lq(vu, VF(16), VI(8) + 461, VXYZW);                    /* 0D5 LQ.xyzw vf16, 461(vi08) */
    v_lq(vu, VF(17), VI(8) + 462, VXYZW);                    /* 0D6 LQ.xyzw vf17, 462(vi08) */
    VI(3) = (short)(VI(8) + 0x1CD);                          /* 0D7 IADDIU vi03, vi08, 0x1CD */
    VI(13) = 0x0;                                            /* 0D8 IADDIU vi13, vi00, 0x0 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 0D9 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(17), VI(10), VXYZW);                         /* 0DA SQI.xyzw vf17, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 0DB SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    VI(10) = (short)(VI(8) + 0x1AF);                         /* 0DC IADDIU vi10, vi08, 0x1AF */

    /* ---- plane y >= -w (y + w): TOP+0x1CD -> TOP+0x1AF ---- */
L_0x0DD:
    v_lq(vu, VF(20), VI(3) + 2, VXYZW);                      /* 0DD LQ.xyzw vf20, 2(vi03) */
    v_lq(vu, VF(21), VI(3) + 5, VXYZW);                      /* 0DE LQ.xyzw vf21, 5(vi03) */
    v_lq(vu, VF(18), VI(3) + 1, VXYZW);                      /* 0DF LQ.xyzw vf18, 1(vi03) */
    v_lq(vu, VF(19), VI(3) + 4, VXYZW);                      /* 0E0 LQ.xyzw vf19, 4(vi03) */
    v_clip(vu, VF(20), VF(20)[3]);                           /* 0E1 CLIPw.xyz vf20, vf20w */
    v_lq(vu, VF(16), VI(3), VXYZW);                          /* 0E1 LQ.xyzw vf16, 0(vi03) */
    v_clip(vu, VF(21), VF(21)[3]);                           /* 0E2 CLIPw.xyz vf21, vf21w */
    v_lq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 0E2 LQ.xyzw vf17, 3(vi03) */
    v_addf(VF(22), VF(21), VF(21)[3], VY);                   /* 0E3 ADDw.y vf22, vf21, vf21w */
    VI(12) = (short)(VI(12) - 1);                            /* 0E3 IADDI vi12, vi12, -1 */
    v_addf(VF(23), VF(20), VF(20)[3], VY);                   /* 0E4 ADDw.y vf23, vf20, vf20w */
    VI(3) = (short)(VI(3) + 0x3);                            /* 0E4 IADDIU vi03, vi03, 0x3 */
    v_addf(VF(24), VF(21), VF(21)[3], VY);                   /* 0E5 ADDw.y vf24, vf21, vf21w */
    v_addf(VF(25), VF(20), VF(20)[3], VY);                   /* 0E6 ADDw.y vf25, vf20, vf20w */
    VI(1) = ((vu->clip | 0xFFFDF7) & 0xFFFFFF) == 0xFFFFFF;  /* 0E6 FCOR vi01, 0xFFFDF7 */
    if (VI(1) <= 0) {                                     /* 0E7 IBLEZ vi01, 0x0ED */
        v_subf(VF(22), VF(22), VF(23)[1], VY);                   /* 0E8 SUBy.y vf22, vf22, vf23y */
        goto L_0x0ED;
    }
    v_subf(VF(22), VF(22), VF(23)[1], VY);                   /* 0E8 SUBy.y vf22, vf22, vf23y */
    if (VI(12) != 0) {                                    /* 0E9 IBNE vi12, vi00, 0x0DD */
        vu->clip = 0x000000;                                     /* 0EA FCSET 0x000000 */
        goto L_0x0DD;
    }
    vu->clip = 0x000000;                                     /* 0EA FCSET 0x000000 */
    /* 0EB B 0x132 */
    goto L_0x132;
L_0x0ED:
    VI(1) = ((vu->clip | 0xFFFFF7) & 0xFFFFFF) == 0xFFFFFF;  /* 0ED FCOR vi01, 0xFFFFF7 */
    v_subf(VF(25), VF(25), VF(24)[1], VY);                   /* 0EE SUBy.y vf25, vf25, vf24y */
    if (VI(1) > 0) {                                      /* 0EE IBGTZ vi01, 0x0FA */
        VI(1) = ((vu->clip | 0xFFFDFF) & 0xFFFFFF) == 0xFFFFFF;  /* 0EF FCOR vi01, 0xFFFDFF */
        goto L_0x0FA;
    }
    VI(1) = ((vu->clip | 0xFFFDFF) & 0xFFFFFF) == 0xFFFFFF;  /* 0EF FCOR vi01, 0xFFFDFF */
    if (VI(1) > 0) {                                      /* 0F0 IBGTZ vi01, 0x117 */
        goto L_0x117;
    }
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 0F2 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 0F3 SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(20), VI(10), VXYZW);                         /* 0F4 SQI.xyzw vf20, (vi10++) */
    VI(10)++;
    vu->clip = 0x000000;                                     /* 0F5 FCSET 0x000000 */
    if (VI(12) != 0) {                                    /* 0F6 IBNE vi12, vi00, 0x0DD */
        VI(13) = (short)(VI(13) + 0x1);                          /* 0F7 IADDIU vi13, vi13, 0x1 */
        goto L_0x0DD;
    }
    VI(13) = (short)(VI(13) + 0x1);                          /* 0F7 IADDIU vi13, vi13, 0x1 */
    /* 0F8 B 0x132 */
    goto L_0x132;
L_0x0FA:
    vu->q = 1.0f / VF(22)[1];                                /* 0FA DIV Q, vf00w, vf22y */
    VI(13) = (short)(VI(13) + 0x2);                          /* 0FB IADDIU vi13, vi13, 0x2 */
    v_mulf(VF(22), VF(23), vu->q, VY);                       /* 101 MULq.y vf22, vf23, Q */
    v_sub(VF(25), VF(17), VF(16), VXYZW);                    /* 102 SUB.xyzw vf25, vf17, vf16 */
    v_sub(VF(24), VF(19), VF(18), VXYZW);                    /* 103 SUB.xyzw vf24, vf19, vf18 */
    v_sub(VF(23), VF(21), VF(20), VXYZW);                    /* 104 SUB.xyzw vf23, vf21, vf20 */
    v_abs(VF(22), VF(22), VY);                               /* 105 ABS.y vf22, vf22 */
    v_mulf(VF(23), VF(23), VF(22)[1], VXYZW);                /* 109 MULy.xyzw vf23, vf23, vf22y */
    v_mulf(VF(24), VF(24), VF(22)[1], VXYZW);                /* 10A MULy.xyzw vf24, vf24, vf22y */
    v_mulf(VF(25), VF(25), VF(22)[1], VXYZW);                /* 10B MULy.xyzw vf25, vf25, vf22y */
    vu->clip = 0x000000;                                     /* 10C FCSET 0x000000 */
    v_add(VF(21), VF(20), VF(23), VXYZW);                    /* 10D ADD.xyzw vf21, vf20, vf23 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 10D SQ.xyzw vf16, 0(vi10) */
    v_add(VF(19), VF(18), VF(24), VXYZW);                    /* 10E ADD.xyzw vf19, vf18, vf24 */
    v_sq(vu, VF(18), VI(10) + 1, VXYZW);                     /* 10E SQ.xyzw vf18, 1(vi10) */
    v_add(VF(17), VF(16), VF(25), VXYZW);                    /* 10F ADD.xyzw vf17, vf16, vf25 */
    v_sq(vu, VF(20), VI(10) + 2, VXYZW);                     /* 10F SQ.xyzw vf20, 2(vi10) */
    VI(10) = (short)(VI(10) + 0x6);                          /* 110 IADDIU vi10, vi10, 0x6 */
    v_sq(vu, VF(21), VI(10) - 1, VXYZW);                     /* 111 SQ.xyzw vf21, -1(vi10) */
    v_sq(vu, VF(19), VI(10) - 2, VXYZW);                     /* 112 SQ.xyzw vf19, -2(vi10) */
    if (VI(12) != 0) {                                    /* 113 IBNE vi12, vi00, 0x0DD */
        v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 114 SQ.xyzw vf17, -3(vi10) */
        goto L_0x0DD;
    }
    v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 114 SQ.xyzw vf17, -3(vi10) */
    /* 115 B 0x132 */
    goto L_0x132;
L_0x117:
    vu->q = 1.0f / VF(25)[1];                                /* 117 DIV Q, vf00w, vf25y */
    VI(13) = (short)(VI(13) + 0x1);                          /* 118 IADDIU vi13, vi13, 0x1 */
    v_mulf(VF(25), VF(24), vu->q, VY);                       /* 11E MULq.y vf25, vf24, Q */
    v_sub(VF(23), VF(16), VF(17), VXYZW);                    /* 11F SUB.xyzw vf23, vf16, vf17 */
    v_sub(VF(22), VF(18), VF(19), VXYZW);                    /* 120 SUB.xyzw vf22, vf18, vf19 */
    v_sub(VF(24), VF(20), VF(21), VXYZW);                    /* 121 SUB.xyzw vf24, vf20, vf21 */
    v_abs(VF(25), VF(25), VY);                               /* 122 ABS.y vf25, vf25 */
    v_mulf(VF(24), VF(24), VF(25)[1], VXYZW);                /* 126 MULy.xyzw vf24, vf24, vf25y */
    v_mulf(VF(22), VF(22), VF(25)[1], VXYZW);                /* 127 MULy.xyzw vf22, vf22, vf25y */
    v_mulf(VF(23), VF(23), VF(25)[1], VXYZW);                /* 128 MULy.xyzw vf23, vf23, vf25y */
    v_add(VF(20), VF(21), VF(24), VXYZW);                    /* 12A ADD.xyzw vf20, vf21, vf24 */
    v_add(VF(18), VF(19), VF(22), VXYZW);                    /* 12B ADD.xyzw vf18, vf19, vf22 */
    v_add(VF(16), VF(17), VF(23), VXYZW);                    /* 12C ADD.xyzw vf16, vf17, vf23 */
    vu->clip = 0x000000;                                     /* 12C FCSET 0x000000 */
    VI(10) = (short)(VI(10) + 0x3);                          /* 12D IADDIU vi10, vi10, 0x3 */
    v_sq(vu, VF(20), VI(10) - 1, VXYZW);                     /* 12E SQ.xyzw vf20, -1(vi10) */
    v_sq(vu, VF(18), VI(10) - 2, VXYZW);                     /* 12F SQ.xyzw vf18, -2(vi10) */
    if (VI(12) != 0) {                                    /* 130 IBNE vi12, vi00, 0x0DD */
        v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 131 SQ.xyzw vf16, -3(vi10) */
        goto L_0x0DD;
    }
    v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 131 SQ.xyzw vf16, -3(vi10) */
L_0x132:
    if (VI(13) == 0) {                                    /* 132 IBEQ vi13, vi00, 0x252 */
        v_lq(vu, VF(18), VI(8) + 433, VXYZW);                    /* 133 LQ.xyzw vf18, 433(vi08) */
        goto L_0x252;
    }
    v_lq(vu, VF(18), VI(8) + 433, VXYZW);                    /* 133 LQ.xyzw vf18, 433(vi08) */
    VI(12) = VI(13);                                         /* 134 IADD vi12, vi00, vi13 */
    v_lq(vu, VF(16), VI(8) + 431, VXYZW);                    /* 135 LQ.xyzw vf16, 431(vi08) */
    v_lq(vu, VF(17), VI(8) + 432, VXYZW);                    /* 136 LQ.xyzw vf17, 432(vi08) */
    VI(3) = (short)(VI(8) + 0x1AF);                          /* 137 IADDIU vi03, vi08, 0x1AF */
    VI(13) = 0x0;                                            /* 138 IADDIU vi13, vi00, 0x0 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 139 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(17), VI(10), VXYZW);                         /* 13A SQI.xyzw vf17, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 13B SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    VI(10) = (short)(VI(8) + 0x1CD);                         /* 13C IADDIU vi10, vi08, 0x1CD */

    /* ---- plane x <= w (x - w): TOP+0x1AF -> TOP+0x1CD ---- */
L_0x13D:
    v_lq(vu, VF(20), VI(3) + 2, VXYZW);                      /* 13D LQ.xyzw vf20, 2(vi03) */
    v_lq(vu, VF(21), VI(3) + 5, VXYZW);                      /* 13E LQ.xyzw vf21, 5(vi03) */
    v_lq(vu, VF(18), VI(3) + 1, VXYZW);                      /* 13F LQ.xyzw vf18, 1(vi03) */
    v_lq(vu, VF(19), VI(3) + 4, VXYZW);                      /* 140 LQ.xyzw vf19, 4(vi03) */
    v_clip(vu, VF(20), VF(20)[3]);                           /* 141 CLIPw.xyz vf20, vf20w */
    v_lq(vu, VF(16), VI(3), VXYZW);                          /* 141 LQ.xyzw vf16, 0(vi03) */
    v_clip(vu, VF(21), VF(21)[3]);                           /* 142 CLIPw.xyz vf21, vf21w */
    v_lq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 142 LQ.xyzw vf17, 3(vi03) */
    v_subf(VF(22), VF(21), VF(21)[3], VX);                   /* 143 SUBw.x vf22, vf21, vf21w */
    VI(12) = (short)(VI(12) - 1);                            /* 143 IADDI vi12, vi12, -1 */
    v_subf(VF(23), VF(20), VF(20)[3], VX);                   /* 144 SUBw.x vf23, vf20, vf20w */
    VI(3) = (short)(VI(3) + 0x3);                            /* 144 IADDIU vi03, vi03, 0x3 */
    v_subf(VF(24), VF(21), VF(21)[3], VX);                   /* 145 SUBw.x vf24, vf21, vf21w */
    v_subf(VF(25), VF(20), VF(20)[3], VX);                   /* 146 SUBw.x vf25, vf20, vf20w */
    VI(1) = ((vu->clip | 0xFFFFBE) & 0xFFFFFF) == 0xFFFFFF;  /* 146 FCOR vi01, 0xFFFFBE */
    if (VI(1) <= 0) {                                     /* 147 IBLEZ vi01, 0x14D */
        v_subf(VF(22), VF(22), VF(23)[0], VX);                   /* 148 SUBx.x vf22, vf22, vf23x */
        goto L_0x14D;
    }
    v_subf(VF(22), VF(22), VF(23)[0], VX);                   /* 148 SUBx.x vf22, vf22, vf23x */
    if (VI(12) != 0) {                                    /* 149 IBNE vi12, vi00, 0x13D */
        vu->clip = 0x000000;                                     /* 14A FCSET 0x000000 */
        goto L_0x13D;
    }
    vu->clip = 0x000000;                                     /* 14A FCSET 0x000000 */
    /* 14B B 0x192 */
    goto L_0x192;
L_0x14D:
    VI(1) = ((vu->clip | 0xFFFFFE) & 0xFFFFFF) == 0xFFFFFF;  /* 14D FCOR vi01, 0xFFFFFE */
    v_subf(VF(25), VF(25), VF(24)[0], VX);                   /* 14E SUBx.x vf25, vf25, vf24x */
    if (VI(1) > 0) {                                      /* 14E IBGTZ vi01, 0x15A */
        VI(1) = ((vu->clip | 0xFFFFBF) & 0xFFFFFF) == 0xFFFFFF;  /* 14F FCOR vi01, 0xFFFFBF */
        goto L_0x15A;
    }
    VI(1) = ((vu->clip | 0xFFFFBF) & 0xFFFFFF) == 0xFFFFFF;  /* 14F FCOR vi01, 0xFFFFBF */
    if (VI(1) > 0) {                                      /* 150 IBGTZ vi01, 0x177 */
        goto L_0x177;
    }
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 152 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 153 SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(20), VI(10), VXYZW);                         /* 154 SQI.xyzw vf20, (vi10++) */
    VI(10)++;
    vu->clip = 0x000000;                                     /* 155 FCSET 0x000000 */
    if (VI(12) != 0) {                                    /* 156 IBNE vi12, vi00, 0x13D */
        VI(13) = (short)(VI(13) + 0x1);                          /* 157 IADDIU vi13, vi13, 0x1 */
        goto L_0x13D;
    }
    VI(13) = (short)(VI(13) + 0x1);                          /* 157 IADDIU vi13, vi13, 0x1 */
    /* 158 B 0x192 */
    goto L_0x192;
L_0x15A:
    vu->q = 1.0f / VF(22)[0];                                /* 15A DIV Q, vf00w, vf22x */
    VI(13) = (short)(VI(13) + 0x2);                          /* 15B IADDIU vi13, vi13, 0x2 */
    v_mulf(VF(22), VF(23), vu->q, VX);                       /* 161 MULq.x vf22, vf23, Q */
    v_sub(VF(25), VF(17), VF(16), VXYZW);                    /* 162 SUB.xyzw vf25, vf17, vf16 */
    v_sub(VF(24), VF(19), VF(18), VXYZW);                    /* 163 SUB.xyzw vf24, vf19, vf18 */
    v_sub(VF(23), VF(21), VF(20), VXYZW);                    /* 164 SUB.xyzw vf23, vf21, vf20 */
    v_abs(VF(22), VF(22), VX);                               /* 165 ABS.x vf22, vf22 */
    v_mulf(VF(23), VF(23), VF(22)[0], VXYZW);                /* 169 MULx.xyzw vf23, vf23, vf22x */
    v_mulf(VF(24), VF(24), VF(22)[0], VXYZW);                /* 16A MULx.xyzw vf24, vf24, vf22x */
    v_mulf(VF(25), VF(25), VF(22)[0], VXYZW);                /* 16B MULx.xyzw vf25, vf25, vf22x */
    vu->clip = 0x000000;                                     /* 16C FCSET 0x000000 */
    v_add(VF(21), VF(20), VF(23), VXYZW);                    /* 16D ADD.xyzw vf21, vf20, vf23 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 16D SQ.xyzw vf16, 0(vi10) */
    v_add(VF(19), VF(18), VF(24), VXYZW);                    /* 16E ADD.xyzw vf19, vf18, vf24 */
    v_sq(vu, VF(18), VI(10) + 1, VXYZW);                     /* 16E SQ.xyzw vf18, 1(vi10) */
    v_add(VF(17), VF(16), VF(25), VXYZW);                    /* 16F ADD.xyzw vf17, vf16, vf25 */
    v_sq(vu, VF(20), VI(10) + 2, VXYZW);                     /* 16F SQ.xyzw vf20, 2(vi10) */
    VI(10) = (short)(VI(10) + 0x6);                          /* 170 IADDIU vi10, vi10, 0x6 */
    v_sq(vu, VF(21), VI(10) - 1, VXYZW);                     /* 171 SQ.xyzw vf21, -1(vi10) */
    v_sq(vu, VF(19), VI(10) - 2, VXYZW);                     /* 172 SQ.xyzw vf19, -2(vi10) */
    if (VI(12) != 0) {                                    /* 173 IBNE vi12, vi00, 0x13D */
        v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 174 SQ.xyzw vf17, -3(vi10) */
        goto L_0x13D;
    }
    v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 174 SQ.xyzw vf17, -3(vi10) */
    /* 175 B 0x192 */
    goto L_0x192;
L_0x177:
    vu->q = 1.0f / VF(25)[0];                                /* 177 DIV Q, vf00w, vf25x */
    VI(13) = (short)(VI(13) + 0x1);                          /* 178 IADDIU vi13, vi13, 0x1 */
    v_mulf(VF(25), VF(24), vu->q, VX);                       /* 17E MULq.x vf25, vf24, Q */
    v_sub(VF(23), VF(16), VF(17), VXYZW);                    /* 17F SUB.xyzw vf23, vf16, vf17 */
    v_sub(VF(22), VF(18), VF(19), VXYZW);                    /* 180 SUB.xyzw vf22, vf18, vf19 */
    v_sub(VF(24), VF(20), VF(21), VXYZW);                    /* 181 SUB.xyzw vf24, vf20, vf21 */
    v_abs(VF(25), VF(25), VX);                               /* 182 ABS.x vf25, vf25 */
    v_mulf(VF(24), VF(24), VF(25)[0], VXYZW);                /* 186 MULx.xyzw vf24, vf24, vf25x */
    v_mulf(VF(22), VF(22), VF(25)[0], VXYZW);                /* 187 MULx.xyzw vf22, vf22, vf25x */
    v_mulf(VF(23), VF(23), VF(25)[0], VXYZW);                /* 188 MULx.xyzw vf23, vf23, vf25x */
    v_add(VF(20), VF(21), VF(24), VXYZW);                    /* 18A ADD.xyzw vf20, vf21, vf24 */
    v_add(VF(18), VF(19), VF(22), VXYZW);                    /* 18B ADD.xyzw vf18, vf19, vf22 */
    v_add(VF(16), VF(17), VF(23), VXYZW);                    /* 18C ADD.xyzw vf16, vf17, vf23 */
    vu->clip = 0x000000;                                     /* 18C FCSET 0x000000 */
    VI(10) = (short)(VI(10) + 0x3);                          /* 18D IADDIU vi10, vi10, 0x3 */
    v_sq(vu, VF(20), VI(10) - 1, VXYZW);                     /* 18E SQ.xyzw vf20, -1(vi10) */
    v_sq(vu, VF(18), VI(10) - 2, VXYZW);                     /* 18F SQ.xyzw vf18, -2(vi10) */
    if (VI(12) != 0) {                                    /* 190 IBNE vi12, vi00, 0x13D */
        v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 191 SQ.xyzw vf16, -3(vi10) */
        goto L_0x13D;
    }
    v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 191 SQ.xyzw vf16, -3(vi10) */
L_0x192:
    if (VI(13) == 0) {                                    /* 192 IBEQ vi13, vi00, 0x252 */
        v_lq(vu, VF(18), VI(8) + 463, VXYZW);                    /* 193 LQ.xyzw vf18, 463(vi08) */
        goto L_0x252;
    }
    v_lq(vu, VF(18), VI(8) + 463, VXYZW);                    /* 193 LQ.xyzw vf18, 463(vi08) */
    VI(12) = VI(13);                                         /* 194 IADD vi12, vi00, vi13 */
    v_lq(vu, VF(16), VI(8) + 461, VXYZW);                    /* 195 LQ.xyzw vf16, 461(vi08) */
    v_lq(vu, VF(17), VI(8) + 462, VXYZW);                    /* 196 LQ.xyzw vf17, 462(vi08) */
    VI(3) = (short)(VI(8) + 0x1CD);                          /* 197 IADDIU vi03, vi08, 0x1CD */
    VI(13) = 0x0;                                            /* 198 IADDIU vi13, vi00, 0x0 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 199 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(17), VI(10), VXYZW);                         /* 19A SQI.xyzw vf17, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 19B SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    VI(10) = (short)(VI(8) + 0x1AF);                         /* 19C IADDIU vi10, vi08, 0x1AF */

    /* ---- plane y <= w (y - w): TOP+0x1CD -> TOP+0x1AF ---- */
L_0x19D:
    v_lq(vu, VF(20), VI(3) + 2, VXYZW);                      /* 19D LQ.xyzw vf20, 2(vi03) */
    v_lq(vu, VF(21), VI(3) + 5, VXYZW);                      /* 19E LQ.xyzw vf21, 5(vi03) */
    v_lq(vu, VF(18), VI(3) + 1, VXYZW);                      /* 19F LQ.xyzw vf18, 1(vi03) */
    v_lq(vu, VF(19), VI(3) + 4, VXYZW);                      /* 1A0 LQ.xyzw vf19, 4(vi03) */
    v_clip(vu, VF(20), VF(20)[3]);                           /* 1A1 CLIPw.xyz vf20, vf20w */
    v_lq(vu, VF(16), VI(3), VXYZW);                          /* 1A1 LQ.xyzw vf16, 0(vi03) */
    v_clip(vu, VF(21), VF(21)[3]);                           /* 1A2 CLIPw.xyz vf21, vf21w */
    v_lq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 1A2 LQ.xyzw vf17, 3(vi03) */
    v_subf(VF(22), VF(21), VF(21)[3], VY);                   /* 1A3 SUBw.y vf22, vf21, vf21w */
    VI(12) = (short)(VI(12) - 1);                            /* 1A3 IADDI vi12, vi12, -1 */
    v_subf(VF(23), VF(20), VF(20)[3], VY);                   /* 1A4 SUBw.y vf23, vf20, vf20w */
    VI(3) = (short)(VI(3) + 0x3);                            /* 1A4 IADDIU vi03, vi03, 0x3 */
    v_subf(VF(24), VF(21), VF(21)[3], VY);                   /* 1A5 SUBw.y vf24, vf21, vf21w */
    v_subf(VF(25), VF(20), VF(20)[3], VY);                   /* 1A6 SUBw.y vf25, vf20, vf20w */
    VI(1) = ((vu->clip | 0xFFFEFB) & 0xFFFFFF) == 0xFFFFFF;  /* 1A6 FCOR vi01, 0xFFFEFB */
    if (VI(1) <= 0) {                                     /* 1A7 IBLEZ vi01, 0x1AD */
        v_subf(VF(22), VF(22), VF(23)[1], VY);                   /* 1A8 SUBy.y vf22, vf22, vf23y */
        goto L_0x1AD;
    }
    v_subf(VF(22), VF(22), VF(23)[1], VY);                   /* 1A8 SUBy.y vf22, vf22, vf23y */
    if (VI(12) != 0) {                                    /* 1A9 IBNE vi12, vi00, 0x19D */
        vu->clip = 0x000000;                                     /* 1AA FCSET 0x000000 */
        goto L_0x19D;
    }
    vu->clip = 0x000000;                                     /* 1AA FCSET 0x000000 */
    /* 1AB B 0x1F2 */
    goto L_0x1F2;
L_0x1AD:
    VI(1) = ((vu->clip | 0xFFFFFB) & 0xFFFFFF) == 0xFFFFFF;  /* 1AD FCOR vi01, 0xFFFFFB */
    v_subf(VF(25), VF(25), VF(24)[1], VY);                   /* 1AE SUBy.y vf25, vf25, vf24y */
    if (VI(1) > 0) {                                      /* 1AE IBGTZ vi01, 0x1BA */
        VI(1) = ((vu->clip | 0xFFFEFF) & 0xFFFFFF) == 0xFFFFFF;  /* 1AF FCOR vi01, 0xFFFEFF */
        goto L_0x1BA;
    }
    VI(1) = ((vu->clip | 0xFFFEFF) & 0xFFFFFF) == 0xFFFFFF;  /* 1AF FCOR vi01, 0xFFFEFF */
    if (VI(1) > 0) {                                      /* 1B0 IBGTZ vi01, 0x1D7 */
        goto L_0x1D7;
    }
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 1B2 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 1B3 SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(20), VI(10), VXYZW);                         /* 1B4 SQI.xyzw vf20, (vi10++) */
    VI(10)++;
    vu->clip = 0x000000;                                     /* 1B5 FCSET 0x000000 */
    if (VI(12) != 0) {                                    /* 1B6 IBNE vi12, vi00, 0x19D */
        VI(13) = (short)(VI(13) + 0x1);                          /* 1B7 IADDIU vi13, vi13, 0x1 */
        goto L_0x19D;
    }
    VI(13) = (short)(VI(13) + 0x1);                          /* 1B7 IADDIU vi13, vi13, 0x1 */
    /* 1B8 B 0x1F2 */
    goto L_0x1F2;
L_0x1BA:
    vu->q = 1.0f / VF(22)[1];                                /* 1BA DIV Q, vf00w, vf22y */
    VI(13) = (short)(VI(13) + 0x2);                          /* 1BB IADDIU vi13, vi13, 0x2 */
    v_mulf(VF(22), VF(23), vu->q, VY);                       /* 1C1 MULq.y vf22, vf23, Q */
    v_sub(VF(25), VF(17), VF(16), VXYZW);                    /* 1C2 SUB.xyzw vf25, vf17, vf16 */
    v_sub(VF(24), VF(19), VF(18), VXYZW);                    /* 1C3 SUB.xyzw vf24, vf19, vf18 */
    v_sub(VF(23), VF(21), VF(20), VXYZW);                    /* 1C4 SUB.xyzw vf23, vf21, vf20 */
    v_abs(VF(22), VF(22), VY);                               /* 1C5 ABS.y vf22, vf22 */
    v_mulf(VF(23), VF(23), VF(22)[1], VXYZW);                /* 1C9 MULy.xyzw vf23, vf23, vf22y */
    v_mulf(VF(24), VF(24), VF(22)[1], VXYZW);                /* 1CA MULy.xyzw vf24, vf24, vf22y */
    v_mulf(VF(25), VF(25), VF(22)[1], VXYZW);                /* 1CB MULy.xyzw vf25, vf25, vf22y */
    vu->clip = 0x000000;                                     /* 1CC FCSET 0x000000 */
    v_add(VF(21), VF(20), VF(23), VXYZW);                    /* 1CD ADD.xyzw vf21, vf20, vf23 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 1CD SQ.xyzw vf16, 0(vi10) */
    v_add(VF(19), VF(18), VF(24), VXYZW);                    /* 1CE ADD.xyzw vf19, vf18, vf24 */
    v_sq(vu, VF(18), VI(10) + 1, VXYZW);                     /* 1CE SQ.xyzw vf18, 1(vi10) */
    v_add(VF(17), VF(16), VF(25), VXYZW);                    /* 1CF ADD.xyzw vf17, vf16, vf25 */
    v_sq(vu, VF(20), VI(10) + 2, VXYZW);                     /* 1CF SQ.xyzw vf20, 2(vi10) */
    VI(10) = (short)(VI(10) + 0x6);                          /* 1D0 IADDIU vi10, vi10, 0x6 */
    v_sq(vu, VF(21), VI(10) - 1, VXYZW);                     /* 1D1 SQ.xyzw vf21, -1(vi10) */
    v_sq(vu, VF(19), VI(10) - 2, VXYZW);                     /* 1D2 SQ.xyzw vf19, -2(vi10) */
    if (VI(12) != 0) {                                    /* 1D3 IBNE vi12, vi00, 0x19D */
        v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 1D4 SQ.xyzw vf17, -3(vi10) */
        goto L_0x19D;
    }
    v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 1D4 SQ.xyzw vf17, -3(vi10) */
    /* 1D5 B 0x1F2 */
    goto L_0x1F2;
L_0x1D7:
    vu->q = 1.0f / VF(25)[1];                                /* 1D7 DIV Q, vf00w, vf25y */
    VI(13) = (short)(VI(13) + 0x1);                          /* 1D8 IADDIU vi13, vi13, 0x1 */
    v_mulf(VF(25), VF(24), vu->q, VY);                       /* 1DE MULq.y vf25, vf24, Q */
    v_sub(VF(23), VF(16), VF(17), VXYZW);                    /* 1DF SUB.xyzw vf23, vf16, vf17 */
    v_sub(VF(22), VF(18), VF(19), VXYZW);                    /* 1E0 SUB.xyzw vf22, vf18, vf19 */
    v_sub(VF(24), VF(20), VF(21), VXYZW);                    /* 1E1 SUB.xyzw vf24, vf20, vf21 */
    v_abs(VF(25), VF(25), VY);                               /* 1E2 ABS.y vf25, vf25 */
    v_mulf(VF(24), VF(24), VF(25)[1], VXYZW);                /* 1E6 MULy.xyzw vf24, vf24, vf25y */
    v_mulf(VF(22), VF(22), VF(25)[1], VXYZW);                /* 1E7 MULy.xyzw vf22, vf22, vf25y */
    v_mulf(VF(23), VF(23), VF(25)[1], VXYZW);                /* 1E8 MULy.xyzw vf23, vf23, vf25y */
    v_add(VF(20), VF(21), VF(24), VXYZW);                    /* 1EA ADD.xyzw vf20, vf21, vf24 */
    v_add(VF(18), VF(19), VF(22), VXYZW);                    /* 1EB ADD.xyzw vf18, vf19, vf22 */
    v_add(VF(16), VF(17), VF(23), VXYZW);                    /* 1EC ADD.xyzw vf16, vf17, vf23 */
    vu->clip = 0x000000;                                     /* 1EC FCSET 0x000000 */
    VI(10) = (short)(VI(10) + 0x3);                          /* 1ED IADDIU vi10, vi10, 0x3 */
    v_sq(vu, VF(20), VI(10) - 1, VXYZW);                     /* 1EE SQ.xyzw vf20, -1(vi10) */
    v_sq(vu, VF(18), VI(10) - 2, VXYZW);                     /* 1EF SQ.xyzw vf18, -2(vi10) */
    if (VI(12) != 0) {                                    /* 1F0 IBNE vi12, vi00, 0x19D */
        v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 1F1 SQ.xyzw vf16, -3(vi10) */
        goto L_0x19D;
    }
    v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 1F1 SQ.xyzw vf16, -3(vi10) */
L_0x1F2:
    if (VI(13) == 0) {                                    /* 1F2 IBEQ vi13, vi00, 0x252 */
        v_lq(vu, VF(18), VI(8) + 433, VXYZW);                    /* 1F3 LQ.xyzw vf18, 433(vi08) */
        goto L_0x252;
    }
    v_lq(vu, VF(18), VI(8) + 433, VXYZW);                    /* 1F3 LQ.xyzw vf18, 433(vi08) */
    VI(12) = VI(13);                                         /* 1F4 IADD vi12, vi00, vi13 */
    v_lq(vu, VF(16), VI(8) + 431, VXYZW);                    /* 1F5 LQ.xyzw vf16, 431(vi08) */
    v_lq(vu, VF(17), VI(8) + 432, VXYZW);                    /* 1F6 LQ.xyzw vf17, 432(vi08) */
    VI(3) = (short)(VI(8) + 0x1AF);                          /* 1F7 IADDIU vi03, vi08, 0x1AF */
    VI(13) = 0x0;                                            /* 1F8 IADDIU vi13, vi00, 0x0 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 1F9 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(17), VI(10), VXYZW);                         /* 1FA SQI.xyzw vf17, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 1FB SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    VI(10) = (short)(VI(8) + 0x1CD);                         /* 1FC IADDIU vi10, vi08, 0x1CD */

    /* ---- plane x >= -w (x + w): TOP+0x1AF -> TOP+0x1CD ---- */
L_0x1FD:
    v_lq(vu, VF(20), VI(3) + 2, VXYZW);                      /* 1FD LQ.xyzw vf20, 2(vi03) */
    v_lq(vu, VF(21), VI(3) + 5, VXYZW);                      /* 1FE LQ.xyzw vf21, 5(vi03) */
    v_lq(vu, VF(18), VI(3) + 1, VXYZW);                      /* 1FF LQ.xyzw vf18, 1(vi03) */
    v_lq(vu, VF(19), VI(3) + 4, VXYZW);                      /* 200 LQ.xyzw vf19, 4(vi03) */
    v_clip(vu, VF(20), VF(20)[3]);                           /* 201 CLIPw.xyz vf20, vf20w */
    v_lq(vu, VF(16), VI(3), VXYZW);                          /* 201 LQ.xyzw vf16, 0(vi03) */
    v_clip(vu, VF(21), VF(21)[3]);                           /* 202 CLIPw.xyz vf21, vf21w */
    v_lq(vu, VF(17), VI(3) + 3, VXYZW);                      /* 202 LQ.xyzw vf17, 3(vi03) */
    v_addf(VF(22), VF(21), VF(21)[3], VX);                   /* 203 ADDw.x vf22, vf21, vf21w */
    VI(12) = (short)(VI(12) - 1);                            /* 203 IADDI vi12, vi12, -1 */
    v_addf(VF(23), VF(20), VF(20)[3], VX);                   /* 204 ADDw.x vf23, vf20, vf20w */
    VI(3) = (short)(VI(3) + 0x3);                            /* 204 IADDIU vi03, vi03, 0x3 */
    v_addf(VF(24), VF(21), VF(21)[3], VX);                   /* 205 ADDw.x vf24, vf21, vf21w */
    v_addf(VF(25), VF(20), VF(20)[3], VX);                   /* 206 ADDw.x vf25, vf20, vf20w */
    VI(1) = ((vu->clip | 0xFFFF7D) & 0xFFFFFF) == 0xFFFFFF;  /* 206 FCOR vi01, 0xFFFF7D */
    if (VI(1) <= 0) {                                     /* 207 IBLEZ vi01, 0x20D */
        v_subf(VF(22), VF(22), VF(23)[0], VX);                   /* 208 SUBx.x vf22, vf22, vf23x */
        goto L_0x20D;
    }
    v_subf(VF(22), VF(22), VF(23)[0], VX);                   /* 208 SUBx.x vf22, vf22, vf23x */
    if (VI(12) != 0) {                                    /* 209 IBNE vi12, vi00, 0x1FD */
        vu->clip = 0x000000;                                     /* 20A FCSET 0x000000 */
        goto L_0x1FD;
    }
    vu->clip = 0x000000;                                     /* 20A FCSET 0x000000 */
    /* 20B B 0x252 */
    goto L_0x252;
L_0x20D:
    VI(1) = ((vu->clip | 0xFFFFFD) & 0xFFFFFF) == 0xFFFFFF;  /* 20D FCOR vi01, 0xFFFFFD */
    v_subf(VF(25), VF(25), VF(24)[0], VX);                   /* 20E SUBx.x vf25, vf25, vf24x */
    if (VI(1) > 0) {                                      /* 20E IBGTZ vi01, 0x21A */
        VI(1) = ((vu->clip | 0xFFFF7F) & 0xFFFFFF) == 0xFFFFFF;  /* 20F FCOR vi01, 0xFFFF7F */
        goto L_0x21A;
    }
    VI(1) = ((vu->clip | 0xFFFF7F) & 0xFFFFFF) == 0xFFFFFF;  /* 20F FCOR vi01, 0xFFFF7F */
    if (VI(1) > 0) {                                      /* 210 IBGTZ vi01, 0x237 */
        goto L_0x237;
    }
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 212 SQI.xyzw vf16, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(18), VI(10), VXYZW);                         /* 213 SQI.xyzw vf18, (vi10++) */
    VI(10)++;
    v_sq(vu, VF(20), VI(10), VXYZW);                         /* 214 SQI.xyzw vf20, (vi10++) */
    VI(10)++;
    vu->clip = 0x000000;                                     /* 215 FCSET 0x000000 */
    if (VI(12) != 0) {                                    /* 216 IBNE vi12, vi00, 0x1FD */
        VI(13) = (short)(VI(13) + 0x1);                          /* 217 IADDIU vi13, vi13, 0x1 */
        goto L_0x1FD;
    }
    VI(13) = (short)(VI(13) + 0x1);                          /* 217 IADDIU vi13, vi13, 0x1 */
    /* 218 B 0x252 */
    goto L_0x252;
L_0x21A:
    vu->q = 1.0f / VF(22)[0];                                /* 21A DIV Q, vf00w, vf22x */
    VI(13) = (short)(VI(13) + 0x2);                          /* 21B IADDIU vi13, vi13, 0x2 */
    v_mulf(VF(22), VF(23), vu->q, VX);                       /* 221 MULq.x vf22, vf23, Q */
    v_sub(VF(25), VF(17), VF(16), VXYZW);                    /* 222 SUB.xyzw vf25, vf17, vf16 */
    v_sub(VF(24), VF(19), VF(18), VXYZW);                    /* 223 SUB.xyzw vf24, vf19, vf18 */
    v_sub(VF(23), VF(21), VF(20), VXYZW);                    /* 224 SUB.xyzw vf23, vf21, vf20 */
    v_abs(VF(22), VF(22), VX);                               /* 225 ABS.x vf22, vf22 */
    v_mulf(VF(23), VF(23), VF(22)[0], VXYZW);                /* 229 MULx.xyzw vf23, vf23, vf22x */
    v_mulf(VF(24), VF(24), VF(22)[0], VXYZW);                /* 22A MULx.xyzw vf24, vf24, vf22x */
    v_mulf(VF(25), VF(25), VF(22)[0], VXYZW);                /* 22B MULx.xyzw vf25, vf25, vf22x */
    vu->clip = 0x000000;                                     /* 22C FCSET 0x000000 */
    v_add(VF(21), VF(20), VF(23), VXYZW);                    /* 22D ADD.xyzw vf21, vf20, vf23 */
    v_sq(vu, VF(16), VI(10), VXYZW);                         /* 22D SQ.xyzw vf16, 0(vi10) */
    v_add(VF(19), VF(18), VF(24), VXYZW);                    /* 22E ADD.xyzw vf19, vf18, vf24 */
    v_sq(vu, VF(18), VI(10) + 1, VXYZW);                     /* 22E SQ.xyzw vf18, 1(vi10) */
    v_add(VF(17), VF(16), VF(25), VXYZW);                    /* 22F ADD.xyzw vf17, vf16, vf25 */
    v_sq(vu, VF(20), VI(10) + 2, VXYZW);                     /* 22F SQ.xyzw vf20, 2(vi10) */
    VI(10) = (short)(VI(10) + 0x6);                          /* 230 IADDIU vi10, vi10, 0x6 */
    v_sq(vu, VF(21), VI(10) - 1, VXYZW);                     /* 231 SQ.xyzw vf21, -1(vi10) */
    v_sq(vu, VF(19), VI(10) - 2, VXYZW);                     /* 232 SQ.xyzw vf19, -2(vi10) */
    if (VI(12) != 0) {                                    /* 233 IBNE vi12, vi00, 0x1FD */
        v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 234 SQ.xyzw vf17, -3(vi10) */
        goto L_0x1FD;
    }
    v_sq(vu, VF(17), VI(10) - 3, VXYZW);                     /* 234 SQ.xyzw vf17, -3(vi10) */
    /* 235 B 0x252 */
    goto L_0x252;
L_0x237:
    vu->q = 1.0f / VF(25)[0];                                /* 237 DIV Q, vf00w, vf25x */
    VI(13) = (short)(VI(13) + 0x1);                          /* 238 IADDIU vi13, vi13, 0x1 */
    v_mulf(VF(25), VF(24), vu->q, VX);                       /* 23E MULq.x vf25, vf24, Q */
    v_sub(VF(23), VF(16), VF(17), VXYZW);                    /* 23F SUB.xyzw vf23, vf16, vf17 */
    v_sub(VF(22), VF(18), VF(19), VXYZW);                    /* 240 SUB.xyzw vf22, vf18, vf19 */
    v_sub(VF(24), VF(20), VF(21), VXYZW);                    /* 241 SUB.xyzw vf24, vf20, vf21 */
    v_abs(VF(25), VF(25), VX);                               /* 242 ABS.x vf25, vf25 */
    v_mulf(VF(24), VF(24), VF(25)[0], VXYZW);                /* 246 MULx.xyzw vf24, vf24, vf25x */
    v_mulf(VF(22), VF(22), VF(25)[0], VXYZW);                /* 247 MULx.xyzw vf22, vf22, vf25x */
    v_mulf(VF(23), VF(23), VF(25)[0], VXYZW);                /* 248 MULx.xyzw vf23, vf23, vf25x */
    v_add(VF(20), VF(21), VF(24), VXYZW);                    /* 24A ADD.xyzw vf20, vf21, vf24 */
    v_add(VF(18), VF(19), VF(22), VXYZW);                    /* 24B ADD.xyzw vf18, vf19, vf22 */
    v_add(VF(16), VF(17), VF(23), VXYZW);                    /* 24C ADD.xyzw vf16, vf17, vf23 */
    vu->clip = 0x000000;                                     /* 24C FCSET 0x000000 */
    VI(10) = (short)(VI(10) + 0x3);                          /* 24D IADDIU vi10, vi10, 0x3 */
    v_sq(vu, VF(20), VI(10) - 1, VXYZW);                     /* 24E SQ.xyzw vf20, -1(vi10) */
    v_sq(vu, VF(18), VI(10) - 2, VXYZW);                     /* 24F SQ.xyzw vf18, -2(vi10) */
    if (VI(12) != 0) {                                    /* 250 IBNE vi12, vi00, 0x1FD */
        v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 251 SQ.xyzw vf16, -3(vi10) */
        goto L_0x1FD;
    }
    v_sq(vu, VF(16), VI(10) - 3, VXYZW);                     /* 251 SQ.xyzw vf16, -3(vi10) */

    /* ---- draw the clipped polygon (TOP+0x1CD, vi13 vertices): GIF tag (EOP when the output half is
     * full or on the last triangle), then STQ / RGBAQ / XYZF2 per vertex ---- */
L_0x252:
    VI(4) = (short)(VI(8) + 0x143);                          /* 252 IADDIU vi04, vi08, 0x143 */
    VI(10) = (short)(VI(9) - VI(4));                         /* 253 ISUB vi10, vi09, vi04 */
    if (VI(10) > 0) {                                     /* 255 IBGTZ vi10, 0x259 */
        VI(4) = (short)(VI(8) + 0x122);                          /* 256 IADDIU vi04, vi08, 0x122 */
        goto L_0x259;
    }
    VI(4) = (short)(VI(8) + 0x122);                          /* 256 IADDIU vi04, vi08, 0x122 */
    /* 257 B 0x25B */
    VI(10) = (short)(VI(9) - VI(4));                         /* 258 ISUB vi10, vi09, vi04 */
    goto L_0x25B;
L_0x259:
    VI(4) = (short)(VI(8) + 0x18E);                          /* 259 IADDIU vi04, vi08, 0x18E */
    VI(10) = (short)(VI(9) - VI(4));                         /* 25A ISUB vi10, vi09, vi04 */
L_0x25B:
    VI(3) = 0x1;                                             /* 25B IADDIU vi03, vi00, 0x1 */
    if (VI(10) >= 0) {                                    /* 25C IBGEZ vi10, 0x264 */
        VI(4) = VI(13);                                          /* 25D IADD vi04, vi00, vi13 */
        goto L_0x264;
    }
    VI(4) = VI(13);                                          /* 25D IADD vi04, vi00, vi13 */
    if (VI(7) < 0) {                                      /* 25E IBLTZ vi07, 0x262 */
        goto L_0x262;
    }
    VI(3) = (short)(VI(3) + 0x2);                            /* 260 IADDIU vi03, vi03, 0x2 */
L_0x262:
    if (VI(3) != VI(6)) {                                 /* 262 IBNE vi03, vi06, 0x267 */
        goto L_0x267;
    }
L_0x264:
    VI(3) = 0x7FFF;                                          /* 264 IADDIU vi03, vi00, 0x7FFF */
    VI(3) = (short)(VI(3) + 0x1);                            /* 265 IADDIU vi03, vi03, 0x1 */
    VI(4) = (short)(VI(4) | VI(3));                          /* 266 IOR vi04, vi04, vi03 */
L_0x267:
    v_mfir(VF(11), VI(4), VX);                               /* 267 MFIR.x vf11, vi04 */
    if (VI(13) == 0) {                                    /* 26A IBEQ vi13, vi00, 0x28E */
        v_sq(vu, VF(11), VI(9) - 1, VXYZW);                      /* 26B SQ.xyzw vf11, -1(vi09) */
        goto L_0x28E;
    }
    v_sq(vu, VF(11), VI(9) - 1, VXYZW);                      /* 26B SQ.xyzw vf11, -1(vi09) */
    VI(3) = (short)(VI(8) + 0x1CD);                          /* 26C IADDIU vi03, vi08, 0x1CD */
    v_lq(vu, VF(18), VI(3) + 2, VXYZW);                      /* 26D LQ.xyzw vf18, 2(vi03) */
    v_lq(vu, VF(16), VI(3), VXY);                            /* 26E LQ.xy vf16, 0(vi03) */
    v_lq(vu, VF(17), VI(3) + 1, VXYZW);                      /* 26F LQ.xyzw vf17, 1(vi03) */
    v_mini(VF(20), VF(18), VF(10), VZ);                      /* 271 MINI.z vf20, vf18, vf10 */
    v_mula(vu, VF(5), VF(18)[0], VXYZW);                     /* 272 MULAx.xyzw ACC, vf05, vf18x */
    v_madda(vu, VF(6), VF(18)[1], VXYZW);                    /* 273 MADDAy.xyzw ACC, vf06, vf18y */
    v_madda(vu, VF(7), VF(18)[2], VXYZW);                    /* 274 MADDAz.xyzw ACC, vf07, vf18z */
    v_subf(VF(20), VF(20), VF(10)[1], VZ);                   /* 275 SUBy.z vf20, vf20, vf10y */
    v_madd(vu, VF(14), VF(8), VF(18)[3], VXYZW);             /* 276 MADDw.xyzw vf14, vf08, vf18w */
    v_mulf(VF(20), VF(20), VF(10)[0], VZ);                   /* 279 MULx.z vf20, vf20, vf10x */
L_0x27A:
    vu->q = 1.0f / VF(14)[3];                                /* 27A DIV Q, vf00w, vf14w */
    v_lq(vu, VF(18), VI(3) + 5, VXYZW);                      /* 27B LQ.xyzw vf18, 5(vi03) */
    VI(3) = (short)(VI(3) + 0x3);                            /* 27C IADDIU vi03, vi03, 0x3 */
    v_subf(VF(21), VF(10), VF(20)[2], VW);                   /* 27D SUBz.w vf21, vf10, vf20z */
    v_ftoi0(VF(17), VF(17), VXYZW);                          /* 27E FTOI0.xyzw vf17, vf17 */
    v_move(VF(16), VF(9), VZ);                               /* 27E MOVE.z vf16, vf09 */
    v_mini(VF(20), VF(18), VF(10), VZ);                      /* 27F MINI.z vf20, vf18, vf10 */
    v_mula(vu, VF(5), VF(18)[0], VXYZW);                     /* 280 MULAx.xyzw ACC, vf05, vf18x */
    vu->i = 255.0f;                                          /* 280 LOI 255 */
    v_minif(VF(21), VF(21), vu->i, VW);                      /* 281 MINIi.w vf21, vf21, I */
    v_mulf(VF(16), VF(16), vu->q, VXYZ);                     /* 282 MULq.xyz vf16, vf16, Q */
    v_mulf(VF(15), VF(14), vu->q, VXYZ);                     /* 283 MULq.xyz vf15, vf14, Q */
    v_madda(vu, VF(6), VF(18)[1], VXYZW);                    /* 284 MADDAy.xyzw ACC, vf06, vf18y */
    vu->i = 0.0f;                                            /* 284 LOI 0 */
    v_maxf(VF(15), VF(21), vu->i, VW);                       /* 285 MAXi.w vf15, vf21, I */
    v_subf(VF(20), VF(20), VF(10)[1], VZ);                   /* 286 SUBy.z vf20, vf20, vf10y */
    v_sq(vu, VF(16), VI(9), VXYZ);                           /* 286 SQI.xyz vf16, (vi09++) */
    VI(9)++;
    v_madda(vu, VF(7), VF(18)[2], VXYZW);                    /* 287 MADDAz.xyzw ACC, vf07, vf18z */
    v_sq(vu, VF(17), VI(9), VXYZW);                          /* 287 SQI.xyzw vf17, (vi09++) */
    VI(9)++;
    v_madd(vu, VF(14), VF(8), VF(18)[3], VXYZW);             /* 288 MADDw.xyzw vf14, vf08, vf18w */
    v_ftoi4(VF(15), VF(15), VXYZW);                          /* 289 FTOI4.xyzw vf15, vf15 */
    VI(13) = (short)(VI(13) - 1);                            /* 289 IADDI vi13, vi13, -1 */
    v_mulf(VF(20), VF(20), VF(10)[0], VZ);                   /* 28A MULx.z vf20, vf20, vf10x */
    v_lq(vu, VF(16), VI(3), VXY);                            /* 28A LQ.xy vf16, 0(vi03) */
    v_lq(vu, VF(17), VI(3) + 1, VXYZW);                      /* 28B LQ.xyzw vf17, 1(vi03) */
    if (VI(13) > 0) {                                     /* 28C IBGTZ vi13, 0x27A */
        v_sq(vu, VF(15), VI(9), VXYZW);                          /* 28D SQI.xyzw vf15, (vi09++) */
        VI(9)++;
        goto L_0x27A;
    }
    v_sq(vu, VF(15), VI(9), VXYZW);                          /* 28D SQI.xyzw vf15, (vi09++) */
    VI(9)++;

    /* ---- next triangle, or send the packet (0x29F swaps the two output halves) ---- */
L_0x28E:
    if (VI(7) < 0) {                                      /* 28E IBLTZ vi07, 0x291 */
        VI(6) = (short)(VI(6) - 1);                              /* 28F IADDI vi06, vi06, -1 */
        goto L_0x291;
    }
    VI(6) = (short)(VI(6) - 1);                              /* 28F IADDI vi06, vi06, -1 */
    VI(6) = (short)(VI(6) - 2);                              /* 290 IADDI vi06, vi06, -2 */
L_0x291:
    if (VI(10) >= 0) {                                    /* 291 IBGEZ vi10, 0x299 */
        VI(9) = (short)(VI(9) + 0x1);                            /* 292 IADDIU vi09, vi09, 0x1 */
        goto L_0x299;
    }
    VI(9) = (short)(VI(9) + 0x1);                            /* 292 IADDIU vi09, vi09, 0x1 */
    if (VI(6) != 0) {                                     /* 293 IBNE vi06, vi00, 0x05D */
        goto L_0x05D;
    }
    VI(15) = 0x297;                               /* 295 BAL vi15, 0x29F: link = the pair after the delay pair */
    VI(4) = (short)(VI(8) + 0x143);                          /* 296 IADDIU vi04, vi08, 0x143 */
    goto L_0x29F;
L_0x297:
    /* 297 B 0x00B */
    vu->xgkick(vu, (unsigned short)VI(11));                  /* 298 XGKICK vi11 */
    goto L_0x00B;
L_0x299:
    VI(15) = 0x29B;                               /* 299 BAL vi15, 0x29F: link = the pair after the delay pair */
    VI(4) = (short)(VI(8) + 0x143);                          /* 29A IADDIU vi04, vi08, 0x143 */
    goto L_0x29F;
L_0x29B:
    if (VI(6) == 0) {                                     /* 29B IBEQ vi06, vi00, 0x00B */
        vu->xgkick(vu, (unsigned short)VI(11));                  /* 29C XGKICK vi11 */
        goto L_0x00B;
    }
    vu->xgkick(vu, (unsigned short)VI(11));                  /* 29C XGKICK vi11 */
    /* 29D B 0x05D */
    goto L_0x05D;

    /* ---- subroutine (BAL vi15): vi11 = the half to send, vi09 = start of the other half ---- */
L_0x29F:
    VI(10) = (short)(VI(9) - VI(4));                         /* 29F ISUB vi10, vi09, vi04 */
    if (VI(10) > 0) {                                     /* 2A1 IBGTZ vi10, 0x2A6 */
        goto L_0x2A6;
    }
    VI(11) = (short)(VI(8) + 0xD7);                          /* 2A3 IADDIU vi11, vi08, 0xD7 */
    t = VI(15);                                         /* 2A4 JR vi15 */
    VI(9) = (short)(VI(8) + 0x144);                          /* 2A5 IADDIU vi09, vi08, 0x144 */
    if (t == 0x297) goto L_0x297;  /* back after the BAL at 0x295 */
    if (t == 0x29B) goto L_0x29B;  /* back after the BAL at 0x299 */
    return;     /* (no other link value is ever set) */
L_0x2A6:
    VI(11) = (short)(VI(8) + 0x143);                         /* 2A6 IADDIU vi11, vi08, 0x143 */
    t = VI(15);                                         /* 2A7 JR vi15 */
    VI(9) = (short)(VI(8) + 0xD8);                           /* 2A8 IADDIU vi09, vi08, 0xD8 */
    if (t == 0x297) goto L_0x297;  /* back after the BAL at 0x295 */
    if (t == 0x29B) goto L_0x29B;  /* back after the BAL at 0x299 */
    return;

    /* ---- no vertex outside: perspective divide, fog and one packet for the whole batch ---- */
L_0x2A9:
    VI(4) = (short)(VI(2) + VI(5));                          /* 2A9 IADD vi04, vi02, vi05 */
    VI(4) = (short)(VI(4) + VI(5));                          /* 2AA IADD vi04, vi04, vi05 */
    v_lq(vu, VF(18), VI(4), VXYZW);                          /* 2AB LQ.xyzw vf18, 0(vi04) */
    VI(4) = (short)(VI(4) - VI(5));                          /* 2AC ISUB vi04, vi04, vi05 */
    v_lq(vu, VF(17), VI(4), VXYZW);                          /* 2AD LQ.xyzw vf17, 0(vi04) */
    v_lq(vu, VF(16), VI(2), VXY);                            /* 2AE LQ.xy vf16, 0(vi02) */
    v_mini(VF(20), VF(18), VF(10), VZ);                      /* 2AF MINI.z vf20, vf18, vf10 */
    v_mula(vu, VF(5), VF(18)[0], VXYZW);                     /* 2B0 MULAx.xyzw ACC, vf05, vf18x */
    v_madda(vu, VF(6), VF(18)[1], VXYZW);                    /* 2B1 MADDAy.xyzw ACC, vf06, vf18y */
    v_madda(vu, VF(7), VF(18)[2], VXYZW);                    /* 2B2 MADDAz.xyzw ACC, vf07, vf18z */
    v_subf(VF(20), VF(20), VF(10)[1], VZ);                   /* 2B3 SUBy.z vf20, vf20, vf10y */
    v_madd(vu, VF(21), VF(8), VF(18)[3], VXYZW);             /* 2B4 MADDw.xyzw vf21, vf08, vf18w */
    VI(2) = (short)(VI(2) + 0x1);                            /* 2B4 IADDIU vi02, vi02, 0x1 */
    VI(4) = (short)(VI(2) + VI(5));                          /* 2B5 IADD vi04, vi02, vi05 */
    VI(4) = (short)(VI(4) + VI(5));                          /* 2B6 IADD vi04, vi04, vi05 */
    v_mulf(VF(20), VF(20), VF(10)[0], VZ);                   /* 2B7 MULx.z vf20, vf20, vf10x */
L_0x2B8:
    vu->q = 1.0f / VF(21)[3];                                /* 2B8 DIV Q, vf00w, vf21w */
    v_lq(vu, VF(18), VI(4), VXYZW);                          /* 2B9 LQ.xyzw vf18, 0(vi04) */
    VI(4) = (short)(VI(4) - VI(5));                          /* 2BA ISUB vi04, vi04, vi05 */
    v_subf(VF(25), VF(10), VF(20)[2], VW);                   /* 2BB SUBz.w vf25, vf10, vf20z */
    v_mini(VF(20), VF(18), VF(10), VZ);                      /* 2BD MINI.z vf20, vf18, vf10 */
    v_move(VF(16), VF(9), VZ);                               /* 2BD MOVE.z vf16, vf09 */
    v_ftoi0(VF(24), VF(17), VXYZW);                          /* 2BE FTOI0.xyzw vf24, vf17 */
    v_minif(VF(25), VF(25), VF(10)[3], VW);                  /* 2BF MINIw.w vf25, vf25, vf10w */
    v_mulf(VF(22), VF(21), vu->q, VXYZ);                     /* 2C0 MULq.xyz vf22, vf21, Q */
    VI(6) = (short)(VI(6) - 1);                              /* 2C0 IADDI vi06, vi06, -1 */
    v_mulf(VF(23), VF(16), vu->q, VXYZ);                     /* 2C1 MULq.xyz vf23, vf16, Q */
    v_lq(vu, VF(17), VI(4), VXYZW);                          /* 2C1 LQ.xyzw vf17, 0(vi04) */
    v_mula(vu, VF(5), VF(18)[0], VXYZW);                     /* 2C2 MULAx.xyzw ACC, vf05, vf18x */
    v_maxf(VF(22), VF(25), k_vf0[0], VW);                    /* 2C3 MAXx.w vf22, vf25, vf00x */
    v_lq(vu, VF(16), VI(2), VXY);                            /* 2C3 LQ.xy vf16, 0(vi02) */
    v_madda(vu, VF(6), VF(18)[1], VXYZW);                    /* 2C4 MADDAy.xyzw ACC, vf06, vf18y */
    VI(2) = (short)(VI(2) + 0x1);                            /* 2C4 IADDIU vi02, vi02, 0x1 */
    v_madda(vu, VF(7), VF(18)[2], VXYZW);                    /* 2C5 MADDAz.xyzw ACC, vf07, vf18z */
    VI(4) = (short)(VI(2) + VI(5));                          /* 2C5 IADD vi04, vi02, vi05 */
    v_subf(VF(20), VF(20), VF(10)[1], VZ);                   /* 2C6 SUBy.z vf20, vf20, vf10y */
    VI(4) = (short)(VI(4) + VI(5));                          /* 2C6 IADD vi04, vi04, vi05 */
    v_ftoi4(VF(22), VF(22), VXYZW);                          /* 2C7 FTOI4.xyzw vf22, vf22 */
    VI(11) = (short)(VI(8) + 0xD7);                          /* 2C7 IADDIU vi11, vi08, 0xD7 */
    v_madd(vu, VF(21), VF(8), VF(18)[3], VXYZW);             /* 2C8 MADDw.xyzw vf21, vf08, vf18w */
    v_sq(vu, VF(23), VI(9), VXYZ);                           /* 2C8 SQI.xyz vf23, (vi09++) */
    VI(9)++;
    v_sq(vu, VF(24), VI(9), VXYZW);                          /* 2C9 SQI.xyzw vf24, (vi09++) */
    VI(9)++;
    v_mulf(VF(20), VF(20), VF(10)[0], VZ);                   /* 2CA MULx.z vf20, vf20, vf10x */
    if (VI(6) > 0) {                                      /* 2CA IBGTZ vi06, 0x2B8 */
        v_sq(vu, VF(22), VI(9), VXYZW);                          /* 2CB SQI.xyzw vf22, (vi09++) */
        VI(9)++;
        goto L_0x2B8;
    }
    v_sq(vu, VF(22), VI(9), VXYZW);                          /* 2CB SQI.xyzw vf22, (vi09++) */
    VI(9)++;
    /* 2CE B 0x00B */
    vu->xgkick(vu, (unsigned short)VI(11));                  /* 2CF XGKICK vi11 */
    goto L_0x00B;

    /* ---- header bit 2: no clipping, transform and draw directly (ADC bit when the last three
     * vertices are not all inside) ---- */
L_0x2D0:
    v_madd(vu, VF(19), VF(26), k_vf0[3], VXYZW);             /* 2D0 MADDw.xyzw vf19, vf26, vf00w */
    v_mula(vu, VF(1), VF(18)[0], VXYZW);                     /* 2D1 MULAx.xyzw ACC, vf01, vf18x */
    v_madda(vu, VF(2), VF(18)[1], VXYZW);                    /* 2D2 MADDAy.xyzw ACC, vf02, vf18y */
    v_madda(vu, VF(3), VF(18)[2], VXYZW);                    /* 2D3 MADDAz.xyzw ACC, vf03, vf18z */
    v_lq(vu, VF(16), VI(2), VXYZW);                          /* 2D3 LQ.xyzw vf16, 0(vi02) */
    v_max(VF(19), VF(19), VF(26), VXYZW);                    /* 2D4 MAX.xyzw vf19, vf19, vf26 */
    v_madd(vu, VF(14), VF(4), VF(18)[3], VXYZW);             /* 2D5 MADDw.xyzw vf14, vf04, vf18w */
    v_add(VF(16), VF(16), VF(31), VXY);                      /* 2D7 ADD.xy vf16, vf16, vf31 */
    vu->clip = 0x000000;                                     /* 2D7 FCSET 0x000000 */
    v_mul(VF(17), VF(17), VF(19), VXYZ);                     /* 2D8 MUL.xyz vf17, vf17, vf19 */
    VI(11) = 0x7FFF;                                         /* 2D8 IADDIU vi11, vi00, 0x7FFF */
    v_subf(VF(20), VF(9), VF(14)[2], VW);                    /* 2D9 SUBz.w vf20, vf09, vf14z */
    VI(11) = (short)(VI(11) + 0x1);                          /* 2D9 IADDIU vi11, vi11, 0x1 */
L_0x2DC:
    v_minif(VF(17), VF(17), VF(10)[3], VXYZ);                /* 2DC MINIw.xyz vf17, vf17, vf10w */
    VI(2) = (short)(VI(2) + 0x1);                            /* 2DC IADDIU vi02, vi02, 0x1 */
    v_mulf(VF(20), VF(20), VF(9)[0], VW);                    /* 2DD MULx.w vf20, vf20, vf09x */
    VI(4) = (short)(VI(2) + VI(5));                          /* 2DD IADD vi04, vi02, vi05 */
    v_clip(vu, VF(14), VF(14)[3]);                           /* 2DE CLIPw.xyz vf14, vf14w */
    VI(4) = (short)(VI(4) + VI(5));                          /* 2DE IADD vi04, vi04, vi05 */
    v_mini(VF(20), VF(14), VF(10), VZ);                      /* 2DF MINI.z vf20, vf14, vf10 */
    v_lq(vu, VF(18), VI(4), VXYZ);                           /* 2DF LQ.xyz vf18, 0(vi04) */
    v_mula(vu, VF(5), VF(14)[0], VXYZW);                     /* 2E0 MULAx.xyzw ACC, vf05, vf14x */
    VI(4) = (short)(VI(4) + VI(5));                          /* 2E0 IADD vi04, vi04, vi05 */
    v_minif(VF(20), VF(20), k_vf0[3], VW);                   /* 2E1 MINIw.w vf20, vf20, vf00w */
    v_lq(vu, VF(19), VI(4), VXYZ);                           /* 2E1 LQ.xyz vf19, 0(vi04) */
    v_madda(vu, VF(6), VF(14)[1], VXYZW);                    /* 2E2 MADDAy.xyzw ACC, vf06, vf14y */
    VI(4) = (short)(VI(4) - VI(5));                          /* 2E2 ISUB vi04, vi04, vi05 */
    v_madda(vu, VF(7), VF(14)[2], VXYZW);                    /* 2E3 MADDAz.xyzw ACC, vf07, vf14z */
    VI(4) = (short)(VI(4) - VI(5));                          /* 2E3 ISUB vi04, vi04, vi05 */
    v_madd(vu, VF(15), VF(8), VF(14)[3], VXYZW);             /* 2E4 MADDw.xyzw vf15, vf08, vf14w */
    VI(6) = (short)(VI(6) - 1);                              /* 2E4 IADDI vi06, vi06, -1 */
    v_mulf(VF(17), VF(17), VF(20)[3], VW);                   /* 2E5 MULw.w vf17, vf17, vf20w */
    v_mula(vu, VF(23), VF(19)[0], VXYZW);                    /* 2E6 MULAx.xyzw ACC, vf23, vf19x */
    v_madda(vu, VF(24), VF(19)[1], VXYZW);                   /* 2E7 MADDAy.xyzw ACC, vf24, vf19y */
    v_madda(vu, VF(25), VF(19)[2], VXYZW);                   /* 2E8 MADDAz.xyzw ACC, vf25, vf19z */
    v_maxf(VF(21), VF(17), k_vf0[0], VXYZW);                 /* 2E9 MAXx.xyzw vf21, vf17, vf00x */
    v_madd(vu, VF(19), VF(26), k_vf0[3], VXYZW);             /* 2EA MADDw.xyzw vf19, vf26, vf00w */
    v_subf(VF(20), VF(20), VF(10)[1], VZ);                   /* 2EB SUBy.z vf20, vf20, vf10y */
    v_mula(vu, VF(27), VF(18)[0], VXYZW);                    /* 2EC MULAx.xyzw ACC, vf27, vf18x */
    v_mulf(VF(21), VF(21), VF(31)[3], VW);                   /* 2ED MULw.w vf21, vf21, vf31w */
    v_lq(vu, VF(17), VI(4), VXYZW);                          /* 2ED LQ.xyzw vf17, 0(vi04) */
    v_max(VF(19), VF(19), VF(26), VXYZW);                    /* 2EE MAX.xyzw vf19, vf19, vf26 */
    v_mulf(VF(20), VF(20), VF(10)[0], VZ);                   /* 2EF MULx.z vf20, vf20, vf10x */
    v_madda(vu, VF(28), VF(18)[1], VXYZW);                   /* 2F0 MADDAy.xyzw ACC, vf28, vf18y */
    vu->q = 1.0f / VF(15)[3];                                /* 2F0 DIV Q, vf00w, vf15w */
    v_madda(vu, VF(29), VF(18)[2], VXYZW);                   /* 2F1 MADDAz.xyzw ACC, vf29, vf18z */
    v_madd(vu, VF(18), VF(30), k_vf0[3], VXYZW);             /* 2F2 MADDw.xyzw vf18, vf30, vf00w */
    v_subf(VF(20), VF(10), VF(20)[2], VW);                   /* 2F3 SUBz.w vf20, vf10, vf20z */
    v_ftoi0(VF(21), VF(21), VXYZW);                          /* 2F4 FTOI0.xyzw vf21, vf21 */
    v_move(VF(16), VF(9), VZ);                               /* 2F4 MOVE.z vf16, vf09 */
    v_itof0(VF(17), VF(17), VXYZW);                          /* 2F5 ITOF0.xyzw vf17, vf17 */
    v_mula(vu, VF(1), VF(18)[0], VXYZW);                     /* 2F6 MULAx.xyzw ACC, vf01, vf18x */
    v_minif(VF(20), VF(20), VF(10)[3], VW);                  /* 2F7 MINIw.w vf20, vf20, vf10w */
    v_mulf(VF(22), VF(16), vu->q, VXYZ);                     /* 2F8 MULq.xyz vf22, vf16, Q */
    VI(9) = (short)(VI(9) + 0x3);                            /* 2F8 IADDIU vi09, vi09, 0x3 */
    v_mulf(VF(15), VF(15), vu->q, VXYZ);                     /* 2F9 MULq.xyz vf15, vf15, Q */
    v_sq(vu, VF(21), VI(9) - 2, VXYZW);                      /* 2F9 SQ.xyzw vf21, -2(vi09) */
    v_madda(vu, VF(2), VF(18)[1], VXYZW);                    /* 2FA MADDAy.xyzw ACC, vf02, vf18y */
    v_maxf(VF(15), VF(20), k_vf0[0], VW);                    /* 2FB MAXx.w vf15, vf20, vf00x */
    v_lq(vu, VF(16), VI(2), VXYZW);                          /* 2FB LQ.xyzw vf16, 0(vi02) */
    v_madda(vu, VF(3), VF(18)[2], VXYZW);                    /* 2FC MADDAz.xyzw ACC, vf03, vf18z */
    v_sq(vu, VF(22), VI(9) - 3, VXYZW);                      /* 2FC SQ.xyzw vf22, -3(vi09) */
    v_madd(vu, VF(14), VF(4), VF(18)[3], VXYZW);             /* 2FD MADDw.xyzw vf14, vf04, vf18w */
    v_mul(VF(17), VF(17), VF(19), VXYZ);                     /* 2FE MUL.xyz vf17, vf17, vf19 */
    VI(1) = (vu->clip & 0x03FFFF) != 0;                      /* 2FE FCAND vi01, 0x03FFFF */
    v_ftoi4(VF(15), VF(15), VXYZW);                          /* 2FF FTOI4.xyzw vf15, vf15 */
    if (VI(1) == 0) {                                     /* 300 IBEQ vi01, vi00, 0x30E */
        v_subf(VF(20), VF(9), VF(14)[2], VW);                    /* 301 SUBz.w vf20, vf09, vf14z */
        goto L_0x30E;
    }
    v_subf(VF(20), VF(9), VF(14)[2], VW);                    /* 301 SUBz.w vf20, vf09, vf14z */
    v_add(VF(16), VF(16), VF(31), VXY);                      /* 303 ADD.xy vf16, vf16, vf31 */
    VI(10) = v_mtir(VF(15)[3]);                              /* 303 MTIR vi10, vf15w */
    v_sq(vu, VF(15), VI(9) - 1, VXYZ);                       /* 304 SQ.xyz vf15, -1(vi09) */
    VI(10) = (short)(VI(10) + VI(11));                       /* 307 IADD vi10, vi10, vi11 */
    if (VI(6) > 0) {                                      /* 308 IBGTZ vi06, 0x2DC */
        v_isw(vu, VI(10), VI(9) - 1, VW);                        /* 309 ISW.w vi10, -1(vi09) */
        goto L_0x2DC;
    }
    v_isw(vu, VI(10), VI(9) - 1, VW);                        /* 309 ISW.w vi10, -1(vi09) */
    VI(11) = (short)(VI(8) + 0xD7);                          /* 30A IADDIU vi11, vi08, 0xD7 */
    /* 30C B 0x00B */
    vu->xgkick(vu, (unsigned short)VI(11));                  /* 30D XGKICK vi11 */
    goto L_0x00B;
L_0x30E:
    if (VI(6) > 0) {                                      /* 30E IBGTZ vi06, 0x2DC */
        v_add(VF(16), VF(16), VF(31), VXY);                      /* 30F ADD.xy vf16, vf16, vf31 */
        v_sq(vu, VF(15), VI(9) - 1, VXYZW);                      /* 30F SQ.xyzw vf15, -1(vi09) */
        goto L_0x2DC;
    }
    v_add(VF(16), VF(16), VF(31), VXY);                      /* 30F ADD.xy vf16, vf16, vf31 */
    v_sq(vu, VF(15), VI(9) - 1, VXYZW);                      /* 30F SQ.xyzw vf15, -1(vi09) */
    VI(11) = (short)(VI(8) + 0xD7);                          /* 310 IADDIU vi11, vi08, 0xD7 */
    /* 312 B 0x00B */
    vu->xgkick(vu, (unsigned short)VI(11));                  /* 313 XGKICK vi11 */
    goto L_0x00B;
}
