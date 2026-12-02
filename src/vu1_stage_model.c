/*
 * vu1_stage_model.c - VU1 microprograms: the stage model pass (func_00200CE0): lit vertex
 * batches transformed to clip space, culled, clipped against five frustum planes and sent to
 * the GS as textured, Gouraud-shaded, fogged triangles.
 *
 * Translated by hand from the VU1 microcode in the executable's DMA list (see src/vu1_state.h for
 * the model). Not used by the build: the PS2 runs the real microcode and the PC port runs it
 * through its own VU1 emulation; this is the readable C form of what the programs do.
 *
 * VU memory (quadwords). Constants sent by func_00200CE0 at 0 (the VIF writes them before MSCAL 0):
 *   0-3   the pass matrix (bank matrix, or camera view x screen)  -> vf01-vf04 (to clip space)
 *   4-7   the camera's screen matrix (camera +0x80)                -> vf05-vf08 (clip to screen)
 *   8     the light colour scale                                   -> vf09
 *   9     (255, 0, 1, fog) from func_00200290                      -> vf10
 *   10    GIF tag of a clipped polygon (PRIM 0x7D: triangle fan, Gouraud, textured, fog,
 *         blend; REGS ST, RGBAQ, XYZF2; NLOOP set per polygon)     -> vf11
 *   11    empty GIF tag with EOP (NLOOP 0)                          -> vf12
 * Batch at vi08 = XTOP (VIF double buffer, BASE 18 / OFFSET 512):
 *   +2    the batch's GIF tag (x: NLOOP in bits 0-13; w bit 0: 1 = triangle list, 0 = strip)
 *   +3    n texture coordinates (S, T, -, -), then n colours (integers), then n positions
 *   +0xD9 output GIF packet (two halves +0xD9 / +0x146 when the clipper has to kick early)
 *   +0x1B2, +0x1D0  the clipper's two polygon buffers (vertices of 3 quadwords: ST, RGBA, XYZW)
 */

#define SW2E_FILE_VU1_STAGE_MODEL_C
#include "vu1_state.h"

typedef union {
    float f;
    int i;
} VuWord;

/* the raw bits of a field (MTIR, FTOI/ITOF) */
static int f2i(float f)
{
    VuWord w;

    w.f = f;
    return w.i;
}

static float i2f(int i)
{
    VuWord w;

    w.i = i;
    return w.f;
}

/* writes r into vf[fd] under the dest mask (vf00 is read-only) */
static void vset(Vu1 *vu, int fd, const float *r, int mask)
{
    int c;

    if (fd == 0)
        return;
    for (c = 0; c < 4; c++) {
        if (mask & (8 >> c))
            vu->vf[fd][c] = r[c];
    }
}

static void vadd(Vu1 *vu, int fd, int fs, int ft, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] + vu->vf[ft][c];
    vset(vu, fd, r, mask);
}

static void vsub(Vu1 *vu, int fd, int fs, int ft, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] - vu->vf[ft][c];
    vset(vu, fd, r, mask);
}

static void vmul(Vu1 *vu, int fd, int fs, int ft, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] * vu->vf[ft][c];
    vset(vu, fd, r, mask);
}

/* broadcast forms: t is the broadcast field (or Q) */
static void vadd_bc(Vu1 *vu, int fd, int fs, float t, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] + t;
    vset(vu, fd, r, mask);
}

static void vsub_bc(Vu1 *vu, int fd, int fs, float t, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] - t;
    vset(vu, fd, r, mask);
}

static void vmul_bc(Vu1 *vu, int fd, int fs, float t, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] * t;
    vset(vu, fd, r, mask);
}

static void vmini_bc(Vu1 *vu, int fd, int fs, float t, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] < t ? vu->vf[fs][c] : t;
    vset(vu, fd, r, mask);
}

/* MULAbc: ACC = fs * t */
static void vmula_bc(Vu1 *vu, int fs, float t, int mask)
{
    int c;

    for (c = 0; c < 4; c++) {
        if (mask & (8 >> c))
            vu->acc[c] = vu->vf[fs][c] * t;
    }
}

/* MADDAbc: ACC += fs * t */
static void vmadda_bc(Vu1 *vu, int fs, float t, int mask)
{
    int c;

    for (c = 0; c < 4; c++) {
        if (mask & (8 >> c))
            vu->acc[c] = vu->acc[c] + vu->vf[fs][c] * t;
    }
}

/* MADDbc: fd = ACC + fs * t */
static void vmadd_bc(Vu1 *vu, int fd, int fs, float t, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->acc[c] + vu->vf[fs][c] * t;
    vset(vu, fd, r, mask);
}

static void vabs(Vu1 *vu, int fd, int fs, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c] < 0.0f ? -vu->vf[fs][c] : vu->vf[fs][c];
    vset(vu, fd, r, mask);
}

/* ITOF0: integer bits to float */
static void vitof0(Vu1 *vu, int fd, int fs, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = (float)f2i(vu->vf[fs][c]);
    vset(vu, fd, r, mask);
}

/* float to integer, truncated and saturated (FTOI0; FTOI4 scales by 16 first) */
static int ftoi(float f)
{
    if (f >= 2147483647.0f)
        return 0x7FFFFFFF;
    if (f <= -2147483648.0f)
        return (int)0x80000000;
    return (int)f;
}

static void vftoi0(Vu1 *vu, int fd, int fs, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = i2f(ftoi(vu->vf[fs][c]));
    vset(vu, fd, r, mask);
}

static void vftoi4(Vu1 *vu, int fd, int fs, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = i2f(ftoi(vu->vf[fs][c] * 16.0f));
    vset(vu, fd, r, mask);
}

/* CLIPw.xyz fs, w: shifts 6 judgement bits into the clip flags
 * (bit 0 +x, 1 -x, 2 +y, 3 -y, 4 +z, 5 -z: outside |w|) */
static void vclip(Vu1 *vu, int fs, float w)
{
    float aw = w < 0.0f ? -w : w;
    float *s = vu->vf[fs];
    unsigned int f = 0;

    if (s[0] > aw)
        f |= 0x01;
    if (s[0] < -aw)
        f |= 0x02;
    if (s[1] > aw)
        f |= 0x04;
    if (s[1] < -aw)
        f |= 0x08;
    if (s[2] > aw)
        f |= 0x10;
    if (s[2] < -aw)
        f |= 0x20;
    vu->clip = ((vu->clip << 6) | f) & 0xFFFFFF;
}

static void vmove(Vu1 *vu, int ft, int fs, int mask)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = vu->vf[fs][c];
    vset(vu, ft, r, mask);
}

static void vlq(Vu1 *vu, int ft, int qaddr, int mask)
{
    vset(vu, ft, VU_MEM(vu, qaddr), mask);
}

static void vsq(Vu1 *vu, int fs, int qaddr, int mask)
{
    float *m = VU_MEM(vu, qaddr);
    int c;

    for (c = 0; c < 4; c++) {
        if (mask & (8 >> c))
            m[c] = vu->vf[fs][c];
    }
}

#define VXYZW (VX | VY | VZ | VW)

/* 0x003FDC00, 0x1620 bytes. VU1 block: the stage model pass (func_00200CE0).
 * Program 0 (MSCAL 0, micro 0x000): loads the constants (matrices, light, values, GIF tags).
 * Program 1 (MSCNT, micro 0x00E), per vertex batch:
 *   0x00E  every position to clip space (written back in place), every colour times the light
 *          and clamped to 255 (in place, as floats); counts the vertices with a clip bit;
 *   0x030  none: fast path 0x296 (screen transform, perspective divide, STQ, RGBA, XYZF2 for
 *          every vertex, then XGKICK); all: the batch is dropped (empty EOP tag kicked);
 *   0x038  else per triangle (list or strip): copies its 3 vertices to a polygon buffer and
 *          clips it against -z (0x05E), -y (0x0BE), +x (0x11E), +y (0x17E), -x (0x1DE) (no far
 *          plane), each pass Sutherland-Hodgman with t = |d1 / (d2 - d1)| on ST, colour and
 *          position; 0x233 writes the remaining polygon as one triangle fan (tag vf11, EOP on the
 *          last triangle or when the output half is full), kicking and switching halves
 *          (+0xD9 / +0x146) when needed.
 * Entry `entry` is the micro address the VIF starts at (0 for MSCAL 0, 0x00E for MSCNT). */
void vu1_block_003FDC00(Vu1 *vu, int entry)
{
    int br;

    vu->vf[0][0] = 0.0f;
    vu->vf[0][1] = 0.0f;
    vu->vf[0][2] = 0.0f;
    vu->vf[0][3] = 1.0f;
    vu->vi[0] = 0;
    br = 0;
    switch (entry) {
    case 0x000:
        goto L_0x000;
    case 0x00E:
        goto L_0x00E;
    default:
        return;
    }


    /* Program 0: the constants. */
L_0x000:
    vlq(vu, 1, 0, VXYZW);                                    /* 000  LQ.xyzw vf01, 0(vi00) */
    vlq(vu, 2, 1, VXYZW);                                    /* 001  LQ.xyzw vf02, 1(vi00) */
    vlq(vu, 3, 2, VXYZW);                                    /* 002  LQ.xyzw vf03, 2(vi00) */
    vlq(vu, 4, 3, VXYZW);                                    /* 003  LQ.xyzw vf04, 3(vi00) */
    vlq(vu, 5, 4, VXYZW);                                    /* 004  LQ.xyzw vf05, 4(vi00) */
    vlq(vu, 6, 5, VXYZW);                                    /* 005  LQ.xyzw vf06, 5(vi00) */
    vlq(vu, 7, 6, VXYZW);                                    /* 006  LQ.xyzw vf07, 6(vi00) */
    vlq(vu, 8, 7, VXYZW);                                    /* 007  LQ.xyzw vf08, 7(vi00) */
    vlq(vu, 9, 8, VXYZW);                                    /* 008  LQ.xyzw vf09, 8(vi00) */
    vlq(vu, 10, 9, VXYZW);                                   /* 009  LQ.xyzw vf10, 9(vi00) */
    vlq(vu, 11, 10, VXYZW);                                  /* 00A  LQ.xyzw vf11, 10(vi00) */
    vlq(vu, 12, 11, VXYZW);                                  /* 00B  LQ.xyzw vf12, 11(vi00) */
L_0x00C:
    /* 00C  [E] NOP */
    /* 00D  NOP */
    return;

    /* Program 1: one vertex batch. vi05 = vertex count, vi13 = tag w (bit 0: list), vi09 = output. */
L_0x00E:
    vu->vi[8] = (short)vu->xtop(vu);                         /* 00E  XTOP vi08 */
    vlq(vu, 14, vu->vi[8] + 2, VXYZW);                       /* 00F  LQ.xyzw vf14, 2(vi08) */
    vu->vi[9] = (short)(vu->vi[8] + 0xD9);                   /* 010  IADDIU vi09, vi08, 0xD9 */
    /* 011  NOP */
    vu->vi[2] = (short)(vu->vi[8] + 0x3);                    /* 012  IADDIU vi02, vi08, 0x3 */
    vu->vi[3] = (short)f2i(vu->vf[14][0]);                   /* 013  MTIR vi03, vf14x */
    vu->vi[13] = (short)f2i(vu->vf[14][3]);                  /* 014  MTIR vi13, vf14w */
    vu->vi[6] = (short)0x3FFF;                               /* 015  IADDIU vi06, vi00, 0x3FFF */
    /* 016  NOP */
    vu->vi[5] = (short)(vu->vi[3] & vu->vi[6]);              /* 017  IAND vi05, vi03, vi06 */
    vadd_bc(vu, 14, 14, vu->vf[0][0], VW); vu->vi[4] = (short)(vu->vi[2] + vu->vi[5]); /* 018  ADDx.w vf14, vf14, vf00x ; IADD vi04, vi02, vi05 */
    vu->vi[7] = (short)(vu->vi[4] + vu->vi[5]);              /* 019  IADD vi07, vi04, vi05 */
    vlq(vu, 17, vu->vi[4], VXYZW); vu->vi[4]++;              /* 01A  LQI.xyzw vf17, (vi04++) */
    vlq(vu, 25, vu->vi[7], VX|VY|VZ); vu->vi[7]++;           /* 01B  LQI.xyz vf25, (vi07++) */
    vsq(vu, 14, vu->vi[9], VXYZW); vu->vi[9]++;              /* 01C  SQI.xyzw vf14, (vi09++) */
    vu->vi[6] = (short)vu->vi[5];                            /* 01D  IADD vi06, vi00, vi05 */
    vitof0(vu, 18, 17, VXYZW); vu->vi[3] = (short)0;         /* 01E  ITOF0.xyzw vf18, vf17 ; IADD vi03, vi00, vi00 */

    /* Per vertex: position * matrix vf01-04 -> clip space (in place, clip flags judged), colour
     * (integers) * light vf09, at most vf10.x = 255 (in place, as floats); vi03 = vertices with a
     * clip bit. Software pipelined: loads run one vertex ahead. */
    vmula_bc(vu, 1, vu->vf[25][0], VXYZW); vu->clip = 0x000000; /* 01F  MULAx.xyzw ACC, vf01, vf25x ; FCSET 0x000000 */
    vmadda_bc(vu, 2, vu->vf[25][1], VXYZW);                  /* 020  MADDAy.xyzw ACC, vf02, vf25y */
    vmadda_bc(vu, 3, vu->vf[25][2], VXYZW);                  /* 021  MADDAz.xyzw ACC, vf03, vf25z */
    vmul(vu, 19, 18, 9, VXYZW);                              /* 022  MUL.xyzw vf19, vf18, vf09 */
    vmadd_bc(vu, 26, 4, vu->vf[0][3], VXYZW);                /* 023  MADDw.xyzw vf26, vf04, vf00w */
    vlq(vu, 25, vu->vi[7], VX|VY|VZ); vu->vi[7]++;           /* 024  LQI.xyz vf25, (vi07++) */
    /* 025  NOP */
L_0x026:
    vmini_bc(vu, 20, 19, vu->vf[10][0], VXYZW); vlq(vu, 17, vu->vi[4], VXYZW); vu->vi[4]++; /* 026  MINIx.xyzw vf20, vf19, vf10x ; LQI.xyzw vf17, (vi04++) */
    vclip(vu, 26, vu->vf[26][3]);                            /* 027  CLIPw.xyz vf26, vf26w */
    vmula_bc(vu, 1, vu->vf[25][0], VXYZW); vsq(vu, 26, vu->vi[7] - 2, VXYZW); /* 028  MULAx.xyzw ACC, vf01, vf25x ; SQ.xyzw vf26, -2(vi07) */
    vmadda_bc(vu, 2, vu->vf[25][1], VXYZW); vu->vi[6] = (short)(vu->vi[6] - 1); /* 029  MADDAy.xyzw ACC, vf02, vf25y ; IADDI vi06, vi06, -1 */
    vmul(vu, 19, 18, 9, VXYZW); vsq(vu, 20, vu->vi[4] - 2, VXYZW); /* 02A  MUL.xyzw vf19, vf18, vf09 ; SQ.xyzw vf20, -2(vi04) */
    vmadda_bc(vu, 3, vu->vf[25][2], VXYZW); vu->vi[1] = (vu->clip & 0x00003F) != 0; /* 02B  MADDAz.xyzw ACC, vf03, vf25z ; FCAND vi01, 0x00003F */
    vmadd_bc(vu, 26, 4, vu->vf[0][3], VXYZW); vlq(vu, 25, vu->vi[7], VX|VY|VZ); vu->vi[7]++; /* 02C  MADDw.xyzw vf26, vf04, vf00w ; LQI.xyz vf25, (vi07++) */
    br = vu->vi[6] > 0;                                      /* 02D  IBGTZ vi06, 0x026 */
    vitof0(vu, 18, 17, VXYZW); vu->vi[3] = (short)(vu->vi[3] + vu->vi[1]); /* 02E  ITOF0.xyzw vf18, vf17 ; IADD vi03, vi03, vi01 */
    if (br)
        goto L_0x026;

    /* No vertex clipped: fast path. All clipped: drop the batch (kick the header + empty EOP tag). */
    vu->vi[6] = (short)vu->vi[5];                            /* 02F  IADD vi06, vi00, vi05 */
    br = vu->vi[3] == 0;                                     /* 030  IBEQ vi03, vi00, 0x296 */
    vu->vi[11] = (short)(vu->vi[8] + 0xD9);                  /* 031  IADDIU vi11, vi08, 0xD9 */
    if (br)
        goto L_0x296;
    br = vu->vi[3] != vu->vi[5];                             /* 032  IBNE vi03, vi05, 0x038 */
    vsq(vu, 12, vu->vi[9] - 1, VXYZW);                       /* 033  SQ.xyzw vf12, -1(vi09) */
    if (br)
        goto L_0x038;
    /* 034  NOP */
    /* 035  NOP */
    /* 036  B 0x00C */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);              /* 037  XGKICK vi11 */
    goto L_0x00C;

    /* Clip path. Triangle list (w bit 0): vi07 = 2, vi06 = count; strip: vi07 = -1, vi06 = count - 2. */
L_0x038:
    vu->vi[4] = (short)0x1;                                  /* 038  IADDIU vi04, vi00, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] & vu->vi[4]);            /* 039  IAND vi13, vi13, vi04 */
    vu->clip = 0x000000;                                     /* 03A  FCSET 0x000000 */
    br = vu->vi[13] > 0;                                     /* 03B  IBGTZ vi13, 0x03F */
    vu->vi[7] = (short)0x2;                                  /* 03C  IADDIU vi07, vi00, 0x2 */
    if (br)
        goto L_0x03F;
    vu->vi[7] = (short)(vu->vi[7] - 3);                      /* 03D  IADDI vi07, vi07, -3 */
    vu->vi[6] = (short)(vu->vi[6] - 2);                      /* 03E  IADDI vi06, vi06, -2 */

    /* Per triangle: its 3 vertices (ST, colour, position) to buffer A (vi08 + 0x1B2), vertex 0
     * repeated after them to close the polygon; vi12 = 3 edges, vi13 = vertices written by a pass. */
L_0x03F:
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);                  /* 03F  IADDIU vi03, vi08, 0x1B2 */
    vu->vi[4] = (short)(vu->vi[2] + vu->vi[5]);              /* 040  IADD vi04, vi02, vi05 */
    vlq(vu, 16, vu->vi[2], VXYZW); vu->vi[2]++;              /* 041  LQI.xyzw vf16, (vi02++) */
    vlq(vu, 17, vu->vi[2], VXYZW);                           /* 042  LQ.xyzw vf17, 0(vi02) */
    vlq(vu, 18, vu->vi[2] + 1, VXYZW);                       /* 043  LQ.xyzw vf18, 1(vi02) */
    vu->vi[12] = (short)0x3;                                 /* 044  IADDIU vi12, vi00, 0x3 */
    vsq(vu, 16, vu->vi[3] + 9, VXYZW);                       /* 045  SQ.xyzw vf16, 9(vi03) */
    vsq(vu, 17, vu->vi[3] + 3, VXYZW);                       /* 046  SQ.xyzw vf17, 3(vi03) */
    vsq(vu, 18, vu->vi[3] + 6, VXYZW);                       /* 047  SQ.xyzw vf18, 6(vi03) */
    vsq(vu, 16, vu->vi[3], VXYZW); vu->vi[3]++;              /* 048  SQI.xyzw vf16, (vi03++) */
    vlq(vu, 16, vu->vi[4], VXYZW);                           /* 049  LQ.xyzw vf16, 0(vi04) */
    vlq(vu, 17, vu->vi[4] + 1, VXYZW);                       /* 04A  LQ.xyzw vf17, 1(vi04) */
    vlq(vu, 18, vu->vi[4] + 2, VXYZW);                       /* 04B  LQ.xyzw vf18, 2(vi04) */
    vu->vi[4] = (short)(vu->vi[4] + vu->vi[5]);              /* 04C  IADD vi04, vi04, vi05 */
    vsq(vu, 16, vu->vi[3] + 9, VXYZW);                       /* 04D  SQ.xyzw vf16, 9(vi03) */
    vsq(vu, 17, vu->vi[3] + 3, VXYZW);                       /* 04E  SQ.xyzw vf17, 3(vi03) */
    vsq(vu, 18, vu->vi[3] + 6, VXYZW);                       /* 04F  SQ.xyzw vf18, 6(vi03) */
    vsq(vu, 16, vu->vi[3], VXYZW); vu->vi[3]++;              /* 050  SQI.xyzw vf16, (vi03++) */
    vlq(vu, 16, vu->vi[4], VXYZW);                           /* 051  LQ.xyzw vf16, 0(vi04) */
    vlq(vu, 17, vu->vi[4] + 1, VXYZW);                       /* 052  LQ.xyzw vf17, 1(vi04) */
    vlq(vu, 18, vu->vi[4] + 2, VXYZW);                       /* 053  LQ.xyzw vf18, 2(vi04) */
    vu->vi[13] = (short)0x0;                                 /* 054  IADDIU vi13, vi00, 0x0 */
    vsq(vu, 16, vu->vi[3] + 9, VXYZW);                       /* 055  SQ.xyzw vf16, 9(vi03) */
    vsq(vu, 17, vu->vi[3] + 3, VXYZW);                       /* 056  SQ.xyzw vf17, 3(vi03) */
    vsq(vu, 18, vu->vi[3] + 6, VXYZW);                       /* 057  SQ.xyzw vf18, 6(vi03) */
    vsq(vu, 16, vu->vi[3], VXYZW);                           /* 058  SQ.xyzw vf16, 0(vi03) */
    br = vu->vi[7] < 0;                                      /* 059  IBLTZ vi07, 0x05C */
    vu->vi[4] = (short)(vu->vi[4] + vu->vi[5]);              /* 05A  IADD vi04, vi04, vi05 */
    if (br)
        goto L_0x05C;
    vu->vi[2] = (short)(vu->vi[2] + 0x2);                    /* 05B  IADDIU vi02, vi02, 0x2 */

    /* Pass 1: plane -z (d = z + w), buffer A -> buffer B (vi08 + 0x1D0). */
L_0x05C:
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);                  /* 05C  IADDIU vi03, vi08, 0x1B2 */
    vu->vi[10] = (short)(vu->vi[8] + 0x1D0);                 /* 05D  IADDIU vi10, vi08, 0x1D0 */
L_0x05E:
    vlq(vu, 20, vu->vi[3] + 2, VXYZW);                       /* 05E  LQ.xyzw vf20, 2(vi03) */
    vlq(vu, 21, vu->vi[3] + 5, VXYZW);                       /* 05F  LQ.xyzw vf21, 5(vi03) */
    vlq(vu, 18, vu->vi[3] + 1, VXYZW);                       /* 060  LQ.xyzw vf18, 1(vi03) */
    vlq(vu, 19, vu->vi[3] + 4, VXYZW);                       /* 061  LQ.xyzw vf19, 4(vi03) */
    vclip(vu, 20, vu->vf[20][3]); vlq(vu, 16, vu->vi[3], VXYZW); /* 062  CLIPw.xyz vf20, vf20w ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, 21, vu->vf[21][3]); vlq(vu, 17, vu->vi[3] + 3, VXYZW); /* 063  CLIPw.xyz vf21, vf21w ; LQ.xyzw vf17, 3(vi03) */
    vadd_bc(vu, 22, 21, vu->vf[21][3], VZ); vu->vi[12] = (short)(vu->vi[12] - 1); /* 064  ADDw.z vf22, vf21, vf21w ; IADDI vi12, vi12, -1 */
    vadd_bc(vu, 23, 20, vu->vf[20][3], VZ); vu->vi[3] = (short)(vu->vi[3] + 0x3); /* 065  ADDw.z vf23, vf20, vf20w ; IADDIU vi03, vi03, 0x3 */
    vadd_bc(vu, 24, 21, vu->vf[21][3], VZ);                  /* 066  ADDw.z vf24, vf21, vf21w */
    vadd_bc(vu, 25, 20, vu->vf[20][3], VZ); vu->vi[1] = ((vu->clip | 0xFFF7DF) & 0xFFFFFF) == 0xFFFFFF; /* 067  ADDw.z vf25, vf20, vf20w ; FCOR vi01, 0xFFF7DF */
    br = vu->vi[1] <= 0;                                     /* 068  IBLEZ vi01, 0x06E */
    vsub_bc(vu, 22, 22, vu->vf[23][2], VZ);                  /* 069  SUBz.z vf22, vf22, vf23z */
    if (br)
        goto L_0x06E;
    br = vu->vi[12] != 0;                                    /* 06A  IBNE vi12, vi00, 0x05E */
    vu->clip = 0x000000;                                     /* 06B  FCSET 0x000000 */
    if (br)
        goto L_0x05E;
    /* 06C  B 0x0B3 */
    /* 06D  NOP */
    goto L_0x0B3;
L_0x06E:
    vu->vi[1] = ((vu->clip | 0xFFFFDF) & 0xFFFFFF) == 0xFFFFFF; /* 06E  FCOR vi01, 0xFFFFDF */
    br = vu->vi[1] > 0; vsub_bc(vu, 25, 25, vu->vf[24][2], VZ); /* 06F  SUBz.z vf25, vf25, vf24z ; IBGTZ vi01, 0x07B */
    vu->vi[1] = ((vu->clip | 0xFFF7FF) & 0xFFFFFF) == 0xFFFFFF; /* 070  FCOR vi01, 0xFFF7FF */
    if (br)
        goto L_0x07B;
    br = vu->vi[1] > 0;                                      /* 071  IBGTZ vi01, 0x098 */
    /* 072  NOP */
    if (br)
        goto L_0x098;
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 073  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 074  SQI.xyzw vf18, (vi10++) */
    vsq(vu, 20, vu->vi[10], VXYZW); vu->vi[10]++;            /* 075  SQI.xyzw vf20, (vi10++) */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 076  IADDIU vi13, vi13, 0x1 */
    br = vu->vi[12] != 0;                                    /* 077  IBNE vi12, vi00, 0x05E */
    vu->clip = 0x000000;                                     /* 078  FCSET 0x000000 */
    if (br)
        goto L_0x05E;
    /* 079  B 0x0B3 */
    /* 07A  NOP */
    goto L_0x0B3;
L_0x07B:
    vu->q = 1.0f / vu->vf[22][2];                            /* 07B  DIV Q, vf00w, vf22z */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);                  /* 07C  IADDIU vi13, vi13, 0x2 */
    /* 07D  NOP */
    /* 07E  NOP */
    /* 07F  NOP */
    /* 080  NOP */
    /* 081  NOP */
    vmul_bc(vu, 22, 23, vu->q, VZ);                          /* 082  MULq.z vf22, vf23, Q */
    vsub(vu, 25, 17, 16, VXYZW);                             /* 083  SUB.xyzw vf25, vf17, vf16 */
    vsub(vu, 24, 19, 18, VXYZW);                             /* 084  SUB.xyzw vf24, vf19, vf18 */
    vsub(vu, 23, 21, 20, VXYZW);                             /* 085  SUB.xyzw vf23, vf21, vf20 */
    vabs(vu, 22, 22, VZ);                                    /* 086  ABS.z vf22, vf22 */
    /* 087  NOP */
    /* 088  NOP */
    /* 089  NOP */
    vmul_bc(vu, 23, 23, vu->vf[22][2], VXYZW);               /* 08A  MULz.xyzw vf23, vf23, vf22z */
    vmul_bc(vu, 24, 24, vu->vf[22][2], VXYZW);               /* 08B  MULz.xyzw vf24, vf24, vf22z */
    vmul_bc(vu, 25, 25, vu->vf[22][2], VXYZW);               /* 08C  MULz.xyzw vf25, vf25, vf22z */
    vu->clip = 0x000000;                                     /* 08D  FCSET 0x000000 */
    vadd(vu, 21, 20, 23, VXYZW); vsq(vu, 16, vu->vi[10], VXYZW); /* 08E  ADD.xyzw vf21, vf20, vf23 ; SQ.xyzw vf16, 0(vi10) */
    vadd(vu, 19, 18, 24, VXYZW); vsq(vu, 18, vu->vi[10] + 1, VXYZW); /* 08F  ADD.xyzw vf19, vf18, vf24 ; SQ.xyzw vf18, 1(vi10) */
    vadd(vu, 17, 16, 25, VXYZW); vsq(vu, 20, vu->vi[10] + 2, VXYZW); /* 090  ADD.xyzw vf17, vf16, vf25 ; SQ.xyzw vf20, 2(vi10) */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);                  /* 091  IADDIU vi10, vi10, 0x6 */
    vsq(vu, 21, vu->vi[10] - 1, VXYZW);                      /* 092  SQ.xyzw vf21, -1(vi10) */
    vsq(vu, 19, vu->vi[10] - 2, VXYZW);                      /* 093  SQ.xyzw vf19, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 094  IBNE vi12, vi00, 0x05E */
    vsq(vu, 17, vu->vi[10] - 3, VXYZW);                      /* 095  SQ.xyzw vf17, -3(vi10) */
    if (br)
        goto L_0x05E;
    /* 096  B 0x0B3 */
    /* 097  NOP */
    goto L_0x0B3;
L_0x098:
    vu->q = 1.0f / vu->vf[25][2];                            /* 098  DIV Q, vf00w, vf25z */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 099  IADDIU vi13, vi13, 0x1 */
    /* 09A  NOP */
    /* 09B  NOP */
    /* 09C  NOP */
    /* 09D  NOP */
    /* 09E  NOP */
    vmul_bc(vu, 25, 24, vu->q, VZ);                          /* 09F  MULq.z vf25, vf24, Q */
    vsub(vu, 23, 16, 17, VXYZW);                             /* 0A0  SUB.xyzw vf23, vf16, vf17 */
    vsub(vu, 22, 18, 19, VXYZW);                             /* 0A1  SUB.xyzw vf22, vf18, vf19 */
    vsub(vu, 24, 20, 21, VXYZW);                             /* 0A2  SUB.xyzw vf24, vf20, vf21 */
    vabs(vu, 25, 25, VZ);                                    /* 0A3  ABS.z vf25, vf25 */
    /* 0A4  NOP */
    /* 0A5  NOP */
    /* 0A6  NOP */
    vmul_bc(vu, 24, 24, vu->vf[25][2], VXYZW);               /* 0A7  MULz.xyzw vf24, vf24, vf25z */
    vmul_bc(vu, 22, 22, vu->vf[25][2], VXYZW);               /* 0A8  MULz.xyzw vf22, vf22, vf25z */
    vmul_bc(vu, 23, 23, vu->vf[25][2], VXYZW);               /* 0A9  MULz.xyzw vf23, vf23, vf25z */
    /* 0AA  NOP */
    vadd(vu, 20, 21, 24, VXYZW);                             /* 0AB  ADD.xyzw vf20, vf21, vf24 */
    vadd(vu, 18, 19, 22, VXYZW);                             /* 0AC  ADD.xyzw vf18, vf19, vf22 */
    vadd(vu, 16, 17, 23, VXYZW); vu->clip = 0x000000;        /* 0AD  ADD.xyzw vf16, vf17, vf23 ; FCSET 0x000000 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);                  /* 0AE  IADDIU vi10, vi10, 0x3 */
    vsq(vu, 20, vu->vi[10] - 1, VXYZW);                      /* 0AF  SQ.xyzw vf20, -1(vi10) */
    vsq(vu, 18, vu->vi[10] - 2, VXYZW);                      /* 0B0  SQ.xyzw vf18, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 0B1  IBNE vi12, vi00, 0x05E */
    vsq(vu, 16, vu->vi[10] - 3, VXYZW);                      /* 0B2  SQ.xyzw vf16, -3(vi10) */
    if (br)
        goto L_0x05E;

    /* Close the polygon in buffer B (repeat its first vertex). Pass 2: plane -y (d = y + w), B -> A. */
L_0x0B3:
    br = vu->vi[13] == 0;                                    /* 0B3  IBEQ vi13, vi00, 0x233 */
    vlq(vu, 18, vu->vi[8] + 466, VXYZW);                     /* 0B4  LQ.xyzw vf18, 466(vi08) */
    if (br)
        goto L_0x233;
    vu->vi[12] = (short)vu->vi[13];                          /* 0B5  IADD vi12, vi00, vi13 */
    vlq(vu, 16, vu->vi[8] + 464, VXYZW);                     /* 0B6  LQ.xyzw vf16, 464(vi08) */
    vlq(vu, 17, vu->vi[8] + 465, VXYZW);                     /* 0B7  LQ.xyzw vf17, 465(vi08) */
    vu->vi[3] = (short)(vu->vi[8] + 0x1D0);                  /* 0B8  IADDIU vi03, vi08, 0x1D0 */
    vu->vi[13] = (short)0x0;                                 /* 0B9  IADDIU vi13, vi00, 0x0 */
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 0BA  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 17, vu->vi[10], VXYZW); vu->vi[10]++;            /* 0BB  SQI.xyzw vf17, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 0BC  SQI.xyzw vf18, (vi10++) */
    vu->vi[10] = (short)(vu->vi[8] + 0x1B2);                 /* 0BD  IADDIU vi10, vi08, 0x1B2 */
L_0x0BE:
    vlq(vu, 20, vu->vi[3] + 2, VXYZW);                       /* 0BE  LQ.xyzw vf20, 2(vi03) */
    vlq(vu, 21, vu->vi[3] + 5, VXYZW);                       /* 0BF  LQ.xyzw vf21, 5(vi03) */
    vlq(vu, 18, vu->vi[3] + 1, VXYZW);                       /* 0C0  LQ.xyzw vf18, 1(vi03) */
    vlq(vu, 19, vu->vi[3] + 4, VXYZW);                       /* 0C1  LQ.xyzw vf19, 4(vi03) */
    vclip(vu, 20, vu->vf[20][3]); vlq(vu, 16, vu->vi[3], VXYZW); /* 0C2  CLIPw.xyz vf20, vf20w ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, 21, vu->vf[21][3]); vlq(vu, 17, vu->vi[3] + 3, VXYZW); /* 0C3  CLIPw.xyz vf21, vf21w ; LQ.xyzw vf17, 3(vi03) */
    vadd_bc(vu, 22, 21, vu->vf[21][3], VY); vu->vi[12] = (short)(vu->vi[12] - 1); /* 0C4  ADDw.y vf22, vf21, vf21w ; IADDI vi12, vi12, -1 */
    vadd_bc(vu, 23, 20, vu->vf[20][3], VY); vu->vi[3] = (short)(vu->vi[3] + 0x3); /* 0C5  ADDw.y vf23, vf20, vf20w ; IADDIU vi03, vi03, 0x3 */
    vadd_bc(vu, 24, 21, vu->vf[21][3], VY);                  /* 0C6  ADDw.y vf24, vf21, vf21w */
    vadd_bc(vu, 25, 20, vu->vf[20][3], VY); vu->vi[1] = ((vu->clip | 0xFFFDF7) & 0xFFFFFF) == 0xFFFFFF; /* 0C7  ADDw.y vf25, vf20, vf20w ; FCOR vi01, 0xFFFDF7 */
    br = vu->vi[1] <= 0;                                     /* 0C8  IBLEZ vi01, 0x0CE */
    vsub_bc(vu, 22, 22, vu->vf[23][1], VY);                  /* 0C9  SUBy.y vf22, vf22, vf23y */
    if (br)
        goto L_0x0CE;
    br = vu->vi[12] != 0;                                    /* 0CA  IBNE vi12, vi00, 0x0BE */
    vu->clip = 0x000000;                                     /* 0CB  FCSET 0x000000 */
    if (br)
        goto L_0x0BE;
    /* 0CC  B 0x113 */
    /* 0CD  NOP */
    goto L_0x113;
L_0x0CE:
    vu->vi[1] = ((vu->clip | 0xFFFFF7) & 0xFFFFFF) == 0xFFFFFF; /* 0CE  FCOR vi01, 0xFFFFF7 */
    br = vu->vi[1] > 0; vsub_bc(vu, 25, 25, vu->vf[24][1], VY); /* 0CF  SUBy.y vf25, vf25, vf24y ; IBGTZ vi01, 0x0DB */
    vu->vi[1] = ((vu->clip | 0xFFFDFF) & 0xFFFFFF) == 0xFFFFFF; /* 0D0  FCOR vi01, 0xFFFDFF */
    if (br)
        goto L_0x0DB;
    br = vu->vi[1] > 0;                                      /* 0D1  IBGTZ vi01, 0x0F8 */
    /* 0D2  NOP */
    if (br)
        goto L_0x0F8;
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 0D3  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 0D4  SQI.xyzw vf18, (vi10++) */
    vsq(vu, 20, vu->vi[10], VXYZW); vu->vi[10]++;            /* 0D5  SQI.xyzw vf20, (vi10++) */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 0D6  IADDIU vi13, vi13, 0x1 */
    br = vu->vi[12] != 0;                                    /* 0D7  IBNE vi12, vi00, 0x0BE */
    vu->clip = 0x000000;                                     /* 0D8  FCSET 0x000000 */
    if (br)
        goto L_0x0BE;
    /* 0D9  B 0x113 */
    /* 0DA  NOP */
    goto L_0x113;
L_0x0DB:
    vu->q = 1.0f / vu->vf[22][1];                            /* 0DB  DIV Q, vf00w, vf22y */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);                  /* 0DC  IADDIU vi13, vi13, 0x2 */
    /* 0DD  NOP */
    /* 0DE  NOP */
    /* 0DF  NOP */
    /* 0E0  NOP */
    /* 0E1  NOP */
    vmul_bc(vu, 22, 23, vu->q, VY);                          /* 0E2  MULq.y vf22, vf23, Q */
    vsub(vu, 25, 17, 16, VXYZW);                             /* 0E3  SUB.xyzw vf25, vf17, vf16 */
    vsub(vu, 24, 19, 18, VXYZW);                             /* 0E4  SUB.xyzw vf24, vf19, vf18 */
    vsub(vu, 23, 21, 20, VXYZW);                             /* 0E5  SUB.xyzw vf23, vf21, vf20 */
    vabs(vu, 22, 22, VY);                                    /* 0E6  ABS.y vf22, vf22 */
    /* 0E7  NOP */
    /* 0E8  NOP */
    /* 0E9  NOP */
    vmul_bc(vu, 23, 23, vu->vf[22][1], VXYZW);               /* 0EA  MULy.xyzw vf23, vf23, vf22y */
    vmul_bc(vu, 24, 24, vu->vf[22][1], VXYZW);               /* 0EB  MULy.xyzw vf24, vf24, vf22y */
    vmul_bc(vu, 25, 25, vu->vf[22][1], VXYZW);               /* 0EC  MULy.xyzw vf25, vf25, vf22y */
    vu->clip = 0x000000;                                     /* 0ED  FCSET 0x000000 */
    vadd(vu, 21, 20, 23, VXYZW); vsq(vu, 16, vu->vi[10], VXYZW); /* 0EE  ADD.xyzw vf21, vf20, vf23 ; SQ.xyzw vf16, 0(vi10) */
    vadd(vu, 19, 18, 24, VXYZW); vsq(vu, 18, vu->vi[10] + 1, VXYZW); /* 0EF  ADD.xyzw vf19, vf18, vf24 ; SQ.xyzw vf18, 1(vi10) */
    vadd(vu, 17, 16, 25, VXYZW); vsq(vu, 20, vu->vi[10] + 2, VXYZW); /* 0F0  ADD.xyzw vf17, vf16, vf25 ; SQ.xyzw vf20, 2(vi10) */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);                  /* 0F1  IADDIU vi10, vi10, 0x6 */
    vsq(vu, 21, vu->vi[10] - 1, VXYZW);                      /* 0F2  SQ.xyzw vf21, -1(vi10) */
    vsq(vu, 19, vu->vi[10] - 2, VXYZW);                      /* 0F3  SQ.xyzw vf19, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 0F4  IBNE vi12, vi00, 0x0BE */
    vsq(vu, 17, vu->vi[10] - 3, VXYZW);                      /* 0F5  SQ.xyzw vf17, -3(vi10) */
    if (br)
        goto L_0x0BE;
    /* 0F6  B 0x113 */
    /* 0F7  NOP */
    goto L_0x113;
L_0x0F8:
    vu->q = 1.0f / vu->vf[25][1];                            /* 0F8  DIV Q, vf00w, vf25y */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 0F9  IADDIU vi13, vi13, 0x1 */
    /* 0FA  NOP */
    /* 0FB  NOP */
    /* 0FC  NOP */
    /* 0FD  NOP */
    /* 0FE  NOP */
    vmul_bc(vu, 25, 24, vu->q, VY);                          /* 0FF  MULq.y vf25, vf24, Q */
    vsub(vu, 23, 16, 17, VXYZW);                             /* 100  SUB.xyzw vf23, vf16, vf17 */
    vsub(vu, 22, 18, 19, VXYZW);                             /* 101  SUB.xyzw vf22, vf18, vf19 */
    vsub(vu, 24, 20, 21, VXYZW);                             /* 102  SUB.xyzw vf24, vf20, vf21 */
    vabs(vu, 25, 25, VY);                                    /* 103  ABS.y vf25, vf25 */
    /* 104  NOP */
    /* 105  NOP */
    /* 106  NOP */
    vmul_bc(vu, 24, 24, vu->vf[25][1], VXYZW);               /* 107  MULy.xyzw vf24, vf24, vf25y */
    vmul_bc(vu, 22, 22, vu->vf[25][1], VXYZW);               /* 108  MULy.xyzw vf22, vf22, vf25y */
    vmul_bc(vu, 23, 23, vu->vf[25][1], VXYZW);               /* 109  MULy.xyzw vf23, vf23, vf25y */
    /* 10A  NOP */
    vadd(vu, 20, 21, 24, VXYZW);                             /* 10B  ADD.xyzw vf20, vf21, vf24 */
    vadd(vu, 18, 19, 22, VXYZW);                             /* 10C  ADD.xyzw vf18, vf19, vf22 */
    vadd(vu, 16, 17, 23, VXYZW); vu->clip = 0x000000;        /* 10D  ADD.xyzw vf16, vf17, vf23 ; FCSET 0x000000 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);                  /* 10E  IADDIU vi10, vi10, 0x3 */
    vsq(vu, 20, vu->vi[10] - 1, VXYZW);                      /* 10F  SQ.xyzw vf20, -1(vi10) */
    vsq(vu, 18, vu->vi[10] - 2, VXYZW);                      /* 110  SQ.xyzw vf18, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 111  IBNE vi12, vi00, 0x0BE */
    vsq(vu, 16, vu->vi[10] - 3, VXYZW);                      /* 112  SQ.xyzw vf16, -3(vi10) */
    if (br)
        goto L_0x0BE;

    /* Close the polygon in A. Pass 3: plane +x (d = x - w), A -> B. */
L_0x113:
    br = vu->vi[13] == 0;                                    /* 113  IBEQ vi13, vi00, 0x233 */
    vlq(vu, 18, vu->vi[8] + 436, VXYZW);                     /* 114  LQ.xyzw vf18, 436(vi08) */
    if (br)
        goto L_0x233;
    vu->vi[12] = (short)vu->vi[13];                          /* 115  IADD vi12, vi00, vi13 */
    vlq(vu, 16, vu->vi[8] + 434, VXYZW);                     /* 116  LQ.xyzw vf16, 434(vi08) */
    vlq(vu, 17, vu->vi[8] + 435, VXYZW);                     /* 117  LQ.xyzw vf17, 435(vi08) */
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);                  /* 118  IADDIU vi03, vi08, 0x1B2 */
    vu->vi[13] = (short)0x0;                                 /* 119  IADDIU vi13, vi00, 0x0 */
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 11A  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 17, vu->vi[10], VXYZW); vu->vi[10]++;            /* 11B  SQI.xyzw vf17, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 11C  SQI.xyzw vf18, (vi10++) */
    vu->vi[10] = (short)(vu->vi[8] + 0x1D0);                 /* 11D  IADDIU vi10, vi08, 0x1D0 */
L_0x11E:
    vlq(vu, 20, vu->vi[3] + 2, VXYZW);                       /* 11E  LQ.xyzw vf20, 2(vi03) */
    vlq(vu, 21, vu->vi[3] + 5, VXYZW);                       /* 11F  LQ.xyzw vf21, 5(vi03) */
    vlq(vu, 18, vu->vi[3] + 1, VXYZW);                       /* 120  LQ.xyzw vf18, 1(vi03) */
    vlq(vu, 19, vu->vi[3] + 4, VXYZW);                       /* 121  LQ.xyzw vf19, 4(vi03) */
    vclip(vu, 20, vu->vf[20][3]); vlq(vu, 16, vu->vi[3], VXYZW); /* 122  CLIPw.xyz vf20, vf20w ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, 21, vu->vf[21][3]); vlq(vu, 17, vu->vi[3] + 3, VXYZW); /* 123  CLIPw.xyz vf21, vf21w ; LQ.xyzw vf17, 3(vi03) */
    vsub_bc(vu, 22, 21, vu->vf[21][3], VX); vu->vi[12] = (short)(vu->vi[12] - 1); /* 124  SUBw.x vf22, vf21, vf21w ; IADDI vi12, vi12, -1 */
    vsub_bc(vu, 23, 20, vu->vf[20][3], VX); vu->vi[3] = (short)(vu->vi[3] + 0x3); /* 125  SUBw.x vf23, vf20, vf20w ; IADDIU vi03, vi03, 0x3 */
    vsub_bc(vu, 24, 21, vu->vf[21][3], VX);                  /* 126  SUBw.x vf24, vf21, vf21w */
    vsub_bc(vu, 25, 20, vu->vf[20][3], VX); vu->vi[1] = ((vu->clip | 0xFFFFBE) & 0xFFFFFF) == 0xFFFFFF; /* 127  SUBw.x vf25, vf20, vf20w ; FCOR vi01, 0xFFFFBE */
    br = vu->vi[1] <= 0;                                     /* 128  IBLEZ vi01, 0x12E */
    vsub_bc(vu, 22, 22, vu->vf[23][0], VX);                  /* 129  SUBx.x vf22, vf22, vf23x */
    if (br)
        goto L_0x12E;
    br = vu->vi[12] != 0;                                    /* 12A  IBNE vi12, vi00, 0x11E */
    vu->clip = 0x000000;                                     /* 12B  FCSET 0x000000 */
    if (br)
        goto L_0x11E;
    /* 12C  B 0x173 */
    /* 12D  NOP */
    goto L_0x173;
L_0x12E:
    vu->vi[1] = ((vu->clip | 0xFFFFFE) & 0xFFFFFF) == 0xFFFFFF; /* 12E  FCOR vi01, 0xFFFFFE */
    br = vu->vi[1] > 0; vsub_bc(vu, 25, 25, vu->vf[24][0], VX); /* 12F  SUBx.x vf25, vf25, vf24x ; IBGTZ vi01, 0x13B */
    vu->vi[1] = ((vu->clip | 0xFFFFBF) & 0xFFFFFF) == 0xFFFFFF; /* 130  FCOR vi01, 0xFFFFBF */
    if (br)
        goto L_0x13B;
    br = vu->vi[1] > 0;                                      /* 131  IBGTZ vi01, 0x158 */
    /* 132  NOP */
    if (br)
        goto L_0x158;
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 133  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 134  SQI.xyzw vf18, (vi10++) */
    vsq(vu, 20, vu->vi[10], VXYZW); vu->vi[10]++;            /* 135  SQI.xyzw vf20, (vi10++) */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 136  IADDIU vi13, vi13, 0x1 */
    br = vu->vi[12] != 0;                                    /* 137  IBNE vi12, vi00, 0x11E */
    vu->clip = 0x000000;                                     /* 138  FCSET 0x000000 */
    if (br)
        goto L_0x11E;
    /* 139  B 0x173 */
    /* 13A  NOP */
    goto L_0x173;
L_0x13B:
    vu->q = 1.0f / vu->vf[22][0];                            /* 13B  DIV Q, vf00w, vf22x */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);                  /* 13C  IADDIU vi13, vi13, 0x2 */
    /* 13D  NOP */
    /* 13E  NOP */
    /* 13F  NOP */
    /* 140  NOP */
    /* 141  NOP */
    vmul_bc(vu, 22, 23, vu->q, VX);                          /* 142  MULq.x vf22, vf23, Q */
    vsub(vu, 24, 19, 18, VXYZW);                             /* 143  SUB.xyzw vf24, vf19, vf18 */
    vsub(vu, 25, 17, 16, VXYZW);                             /* 144  SUB.xyzw vf25, vf17, vf16 */
    vsub(vu, 23, 21, 20, VXYZW);                             /* 145  SUB.xyzw vf23, vf21, vf20 */
    vabs(vu, 22, 22, VX);                                    /* 146  ABS.x vf22, vf22 */
    /* 147  NOP */
    /* 148  NOP */
    /* 149  NOP */
    vmul_bc(vu, 23, 23, vu->vf[22][0], VXYZW);               /* 14A  MULx.xyzw vf23, vf23, vf22x */
    vmul_bc(vu, 24, 24, vu->vf[22][0], VXYZW);               /* 14B  MULx.xyzw vf24, vf24, vf22x */
    vmul_bc(vu, 25, 25, vu->vf[22][0], VXYZW);               /* 14C  MULx.xyzw vf25, vf25, vf22x */
    vu->clip = 0x000000;                                     /* 14D  FCSET 0x000000 */
    vadd(vu, 21, 20, 23, VXYZW); vsq(vu, 16, vu->vi[10], VXYZW); /* 14E  ADD.xyzw vf21, vf20, vf23 ; SQ.xyzw vf16, 0(vi10) */
    vadd(vu, 19, 18, 24, VXYZW); vsq(vu, 18, vu->vi[10] + 1, VXYZW); /* 14F  ADD.xyzw vf19, vf18, vf24 ; SQ.xyzw vf18, 1(vi10) */
    vadd(vu, 17, 16, 25, VXYZW); vsq(vu, 20, vu->vi[10] + 2, VXYZW); /* 150  ADD.xyzw vf17, vf16, vf25 ; SQ.xyzw vf20, 2(vi10) */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);                  /* 151  IADDIU vi10, vi10, 0x6 */
    vsq(vu, 21, vu->vi[10] - 1, VXYZW);                      /* 152  SQ.xyzw vf21, -1(vi10) */
    vsq(vu, 19, vu->vi[10] - 2, VXYZW);                      /* 153  SQ.xyzw vf19, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 154  IBNE vi12, vi00, 0x11E */
    vsq(vu, 17, vu->vi[10] - 3, VXYZW);                      /* 155  SQ.xyzw vf17, -3(vi10) */
    if (br)
        goto L_0x11E;
    /* 156  B 0x173 */
    /* 157  NOP */
    goto L_0x173;
L_0x158:
    vu->q = 1.0f / vu->vf[25][0];                            /* 158  DIV Q, vf00w, vf25x */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 159  IADDIU vi13, vi13, 0x1 */
    /* 15A  NOP */
    /* 15B  NOP */
    /* 15C  NOP */
    /* 15D  NOP */
    /* 15E  NOP */
    vmul_bc(vu, 25, 24, vu->q, VX);                          /* 15F  MULq.x vf25, vf24, Q */
    vsub(vu, 23, 16, 17, VXYZW);                             /* 160  SUB.xyzw vf23, vf16, vf17 */
    vsub(vu, 22, 18, 19, VXYZW);                             /* 161  SUB.xyzw vf22, vf18, vf19 */
    vsub(vu, 24, 20, 21, VXYZW);                             /* 162  SUB.xyzw vf24, vf20, vf21 */
    vabs(vu, 25, 25, VX);                                    /* 163  ABS.x vf25, vf25 */
    /* 164  NOP */
    /* 165  NOP */
    /* 166  NOP */
    vmul_bc(vu, 24, 24, vu->vf[25][0], VXYZW);               /* 167  MULx.xyzw vf24, vf24, vf25x */
    vmul_bc(vu, 22, 22, vu->vf[25][0], VXYZW);               /* 168  MULx.xyzw vf22, vf22, vf25x */
    vmul_bc(vu, 23, 23, vu->vf[25][0], VXYZW);               /* 169  MULx.xyzw vf23, vf23, vf25x */
    /* 16A  NOP */
    vadd(vu, 20, 21, 24, VXYZW);                             /* 16B  ADD.xyzw vf20, vf21, vf24 */
    vadd(vu, 18, 19, 22, VXYZW);                             /* 16C  ADD.xyzw vf18, vf19, vf22 */
    vadd(vu, 16, 17, 23, VXYZW); vu->clip = 0x000000;        /* 16D  ADD.xyzw vf16, vf17, vf23 ; FCSET 0x000000 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);                  /* 16E  IADDIU vi10, vi10, 0x3 */
    vsq(vu, 20, vu->vi[10] - 1, VXYZW);                      /* 16F  SQ.xyzw vf20, -1(vi10) */
    vsq(vu, 18, vu->vi[10] - 2, VXYZW);                      /* 170  SQ.xyzw vf18, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 171  IBNE vi12, vi00, 0x11E */
    vsq(vu, 16, vu->vi[10] - 3, VXYZW);                      /* 172  SQ.xyzw vf16, -3(vi10) */
    if (br)
        goto L_0x11E;

    /* Close the polygon in B. Pass 4: plane +y (d = y - w), B -> A. */
L_0x173:
    br = vu->vi[13] == 0;                                    /* 173  IBEQ vi13, vi00, 0x233 */
    vlq(vu, 18, vu->vi[8] + 466, VXYZW);                     /* 174  LQ.xyzw vf18, 466(vi08) */
    if (br)
        goto L_0x233;
    vu->vi[12] = (short)vu->vi[13];                          /* 175  IADD vi12, vi00, vi13 */
    vlq(vu, 16, vu->vi[8] + 464, VXYZW);                     /* 176  LQ.xyzw vf16, 464(vi08) */
    vlq(vu, 17, vu->vi[8] + 465, VXYZW);                     /* 177  LQ.xyzw vf17, 465(vi08) */
    vu->vi[3] = (short)(vu->vi[8] + 0x1D0);                  /* 178  IADDIU vi03, vi08, 0x1D0 */
    vu->vi[13] = (short)0x0;                                 /* 179  IADDIU vi13, vi00, 0x0 */
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 17A  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 17, vu->vi[10], VXYZW); vu->vi[10]++;            /* 17B  SQI.xyzw vf17, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 17C  SQI.xyzw vf18, (vi10++) */
    vu->vi[10] = (short)(vu->vi[8] + 0x1B2);                 /* 17D  IADDIU vi10, vi08, 0x1B2 */
L_0x17E:
    vlq(vu, 20, vu->vi[3] + 2, VXYZW);                       /* 17E  LQ.xyzw vf20, 2(vi03) */
    vlq(vu, 21, vu->vi[3] + 5, VXYZW);                       /* 17F  LQ.xyzw vf21, 5(vi03) */
    vlq(vu, 18, vu->vi[3] + 1, VXYZW);                       /* 180  LQ.xyzw vf18, 1(vi03) */
    vlq(vu, 19, vu->vi[3] + 4, VXYZW);                       /* 181  LQ.xyzw vf19, 4(vi03) */
    vclip(vu, 20, vu->vf[20][3]); vlq(vu, 16, vu->vi[3], VXYZW); /* 182  CLIPw.xyz vf20, vf20w ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, 21, vu->vf[21][3]); vlq(vu, 17, vu->vi[3] + 3, VXYZW); /* 183  CLIPw.xyz vf21, vf21w ; LQ.xyzw vf17, 3(vi03) */
    vsub_bc(vu, 22, 21, vu->vf[21][3], VY); vu->vi[12] = (short)(vu->vi[12] - 1); /* 184  SUBw.y vf22, vf21, vf21w ; IADDI vi12, vi12, -1 */
    vsub_bc(vu, 23, 20, vu->vf[20][3], VY); vu->vi[3] = (short)(vu->vi[3] + 0x3); /* 185  SUBw.y vf23, vf20, vf20w ; IADDIU vi03, vi03, 0x3 */
    vsub_bc(vu, 24, 21, vu->vf[21][3], VY);                  /* 186  SUBw.y vf24, vf21, vf21w */
    vsub_bc(vu, 25, 20, vu->vf[20][3], VY); vu->vi[1] = ((vu->clip | 0xFFFEFB) & 0xFFFFFF) == 0xFFFFFF; /* 187  SUBw.y vf25, vf20, vf20w ; FCOR vi01, 0xFFFEFB */
    br = vu->vi[1] <= 0;                                     /* 188  IBLEZ vi01, 0x18E */
    vsub_bc(vu, 22, 22, vu->vf[23][1], VY);                  /* 189  SUBy.y vf22, vf22, vf23y */
    if (br)
        goto L_0x18E;
    br = vu->vi[12] != 0;                                    /* 18A  IBNE vi12, vi00, 0x17E */
    vu->clip = 0x000000;                                     /* 18B  FCSET 0x000000 */
    if (br)
        goto L_0x17E;
    /* 18C  B 0x1D3 */
    /* 18D  NOP */
    goto L_0x1D3;
L_0x18E:
    vu->vi[1] = ((vu->clip | 0xFFFFFB) & 0xFFFFFF) == 0xFFFFFF; /* 18E  FCOR vi01, 0xFFFFFB */
    br = vu->vi[1] > 0; vsub_bc(vu, 25, 25, vu->vf[24][1], VY); /* 18F  SUBy.y vf25, vf25, vf24y ; IBGTZ vi01, 0x19B */
    vu->vi[1] = ((vu->clip | 0xFFFEFF) & 0xFFFFFF) == 0xFFFFFF; /* 190  FCOR vi01, 0xFFFEFF */
    if (br)
        goto L_0x19B;
    br = vu->vi[1] > 0;                                      /* 191  IBGTZ vi01, 0x1B8 */
    /* 192  NOP */
    if (br)
        goto L_0x1B8;
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 193  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 194  SQI.xyzw vf18, (vi10++) */
    vsq(vu, 20, vu->vi[10], VXYZW); vu->vi[10]++;            /* 195  SQI.xyzw vf20, (vi10++) */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 196  IADDIU vi13, vi13, 0x1 */
    br = vu->vi[12] != 0;                                    /* 197  IBNE vi12, vi00, 0x17E */
    vu->clip = 0x000000;                                     /* 198  FCSET 0x000000 */
    if (br)
        goto L_0x17E;
    /* 199  B 0x1D3 */
    /* 19A  NOP */
    goto L_0x1D3;
L_0x19B:
    vu->q = 1.0f / vu->vf[22][1];                            /* 19B  DIV Q, vf00w, vf22y */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);                  /* 19C  IADDIU vi13, vi13, 0x2 */
    /* 19D  NOP */
    /* 19E  NOP */
    /* 19F  NOP */
    /* 1A0  NOP */
    /* 1A1  NOP */
    vmul_bc(vu, 22, 23, vu->q, VY);                          /* 1A2  MULq.y vf22, vf23, Q */
    vsub(vu, 25, 17, 16, VXYZW);                             /* 1A3  SUB.xyzw vf25, vf17, vf16 */
    vsub(vu, 24, 19, 18, VXYZW);                             /* 1A4  SUB.xyzw vf24, vf19, vf18 */
    vsub(vu, 23, 21, 20, VXYZW);                             /* 1A5  SUB.xyzw vf23, vf21, vf20 */
    vabs(vu, 22, 22, VY);                                    /* 1A6  ABS.y vf22, vf22 */
    /* 1A7  NOP */
    /* 1A8  NOP */
    /* 1A9  NOP */
    vmul_bc(vu, 23, 23, vu->vf[22][1], VXYZW);               /* 1AA  MULy.xyzw vf23, vf23, vf22y */
    vmul_bc(vu, 24, 24, vu->vf[22][1], VXYZW);               /* 1AB  MULy.xyzw vf24, vf24, vf22y */
    vmul_bc(vu, 25, 25, vu->vf[22][1], VXYZW);               /* 1AC  MULy.xyzw vf25, vf25, vf22y */
    vu->clip = 0x000000;                                     /* 1AD  FCSET 0x000000 */
    vadd(vu, 21, 20, 23, VXYZW); vsq(vu, 16, vu->vi[10], VXYZW); /* 1AE  ADD.xyzw vf21, vf20, vf23 ; SQ.xyzw vf16, 0(vi10) */
    vadd(vu, 19, 18, 24, VXYZW); vsq(vu, 18, vu->vi[10] + 1, VXYZW); /* 1AF  ADD.xyzw vf19, vf18, vf24 ; SQ.xyzw vf18, 1(vi10) */
    vadd(vu, 17, 16, 25, VXYZW); vsq(vu, 20, vu->vi[10] + 2, VXYZW); /* 1B0  ADD.xyzw vf17, vf16, vf25 ; SQ.xyzw vf20, 2(vi10) */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);                  /* 1B1  IADDIU vi10, vi10, 0x6 */
    vsq(vu, 21, vu->vi[10] - 1, VXYZW);                      /* 1B2  SQ.xyzw vf21, -1(vi10) */
    vsq(vu, 19, vu->vi[10] - 2, VXYZW);                      /* 1B3  SQ.xyzw vf19, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 1B4  IBNE vi12, vi00, 0x17E */
    vsq(vu, 17, vu->vi[10] - 3, VXYZW);                      /* 1B5  SQ.xyzw vf17, -3(vi10) */
    if (br)
        goto L_0x17E;
    /* 1B6  B 0x1D3 */
    /* 1B7  NOP */
    goto L_0x1D3;
L_0x1B8:
    vu->q = 1.0f / vu->vf[25][1];                            /* 1B8  DIV Q, vf00w, vf25y */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 1B9  IADDIU vi13, vi13, 0x1 */
    /* 1BA  NOP */
    /* 1BB  NOP */
    /* 1BC  NOP */
    /* 1BD  NOP */
    /* 1BE  NOP */
    vmul_bc(vu, 25, 24, vu->q, VY);                          /* 1BF  MULq.y vf25, vf24, Q */
    vsub(vu, 23, 16, 17, VXYZW);                             /* 1C0  SUB.xyzw vf23, vf16, vf17 */
    vsub(vu, 22, 18, 19, VXYZW);                             /* 1C1  SUB.xyzw vf22, vf18, vf19 */
    vsub(vu, 24, 20, 21, VXYZW);                             /* 1C2  SUB.xyzw vf24, vf20, vf21 */
    vabs(vu, 25, 25, VY);                                    /* 1C3  ABS.y vf25, vf25 */
    /* 1C4  NOP */
    /* 1C5  NOP */
    /* 1C6  NOP */
    vmul_bc(vu, 24, 24, vu->vf[25][1], VXYZW);               /* 1C7  MULy.xyzw vf24, vf24, vf25y */
    vmul_bc(vu, 22, 22, vu->vf[25][1], VXYZW);               /* 1C8  MULy.xyzw vf22, vf22, vf25y */
    vmul_bc(vu, 23, 23, vu->vf[25][1], VXYZW);               /* 1C9  MULy.xyzw vf23, vf23, vf25y */
    /* 1CA  NOP */
    vadd(vu, 20, 21, 24, VXYZW);                             /* 1CB  ADD.xyzw vf20, vf21, vf24 */
    vadd(vu, 18, 19, 22, VXYZW);                             /* 1CC  ADD.xyzw vf18, vf19, vf22 */
    vadd(vu, 16, 17, 23, VXYZW); vu->clip = 0x000000;        /* 1CD  ADD.xyzw vf16, vf17, vf23 ; FCSET 0x000000 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);                  /* 1CE  IADDIU vi10, vi10, 0x3 */
    vsq(vu, 20, vu->vi[10] - 1, VXYZW);                      /* 1CF  SQ.xyzw vf20, -1(vi10) */
    vsq(vu, 18, vu->vi[10] - 2, VXYZW);                      /* 1D0  SQ.xyzw vf18, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 1D1  IBNE vi12, vi00, 0x17E */
    vsq(vu, 16, vu->vi[10] - 3, VXYZW);                      /* 1D2  SQ.xyzw vf16, -3(vi10) */
    if (br)
        goto L_0x17E;

    /* Close the polygon in A. Pass 5: plane -x (d = x + w), A -> B. */
L_0x1D3:
    br = vu->vi[13] == 0;                                    /* 1D3  IBEQ vi13, vi00, 0x233 */
    vlq(vu, 18, vu->vi[8] + 436, VXYZW);                     /* 1D4  LQ.xyzw vf18, 436(vi08) */
    if (br)
        goto L_0x233;
    vu->vi[12] = (short)vu->vi[13];                          /* 1D5  IADD vi12, vi00, vi13 */
    vlq(vu, 16, vu->vi[8] + 434, VXYZW);                     /* 1D6  LQ.xyzw vf16, 434(vi08) */
    vlq(vu, 17, vu->vi[8] + 435, VXYZW);                     /* 1D7  LQ.xyzw vf17, 435(vi08) */
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);                  /* 1D8  IADDIU vi03, vi08, 0x1B2 */
    vu->vi[13] = (short)0x0;                                 /* 1D9  IADDIU vi13, vi00, 0x0 */
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 1DA  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 17, vu->vi[10], VXYZW); vu->vi[10]++;            /* 1DB  SQI.xyzw vf17, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 1DC  SQI.xyzw vf18, (vi10++) */
    vu->vi[10] = (short)(vu->vi[8] + 0x1D0);                 /* 1DD  IADDIU vi10, vi08, 0x1D0 */
L_0x1DE:
    vlq(vu, 20, vu->vi[3] + 2, VXYZW);                       /* 1DE  LQ.xyzw vf20, 2(vi03) */
    vlq(vu, 21, vu->vi[3] + 5, VXYZW);                       /* 1DF  LQ.xyzw vf21, 5(vi03) */
    vlq(vu, 18, vu->vi[3] + 1, VXYZW);                       /* 1E0  LQ.xyzw vf18, 1(vi03) */
    vlq(vu, 19, vu->vi[3] + 4, VXYZW);                       /* 1E1  LQ.xyzw vf19, 4(vi03) */
    vclip(vu, 20, vu->vf[20][3]); vlq(vu, 16, vu->vi[3], VXYZW); /* 1E2  CLIPw.xyz vf20, vf20w ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, 21, vu->vf[21][3]); vlq(vu, 17, vu->vi[3] + 3, VXYZW); /* 1E3  CLIPw.xyz vf21, vf21w ; LQ.xyzw vf17, 3(vi03) */
    vadd_bc(vu, 22, 21, vu->vf[21][3], VX); vu->vi[12] = (short)(vu->vi[12] - 1); /* 1E4  ADDw.x vf22, vf21, vf21w ; IADDI vi12, vi12, -1 */
    vadd_bc(vu, 23, 20, vu->vf[20][3], VX); vu->vi[3] = (short)(vu->vi[3] + 0x3); /* 1E5  ADDw.x vf23, vf20, vf20w ; IADDIU vi03, vi03, 0x3 */
    vadd_bc(vu, 24, 21, vu->vf[21][3], VX);                  /* 1E6  ADDw.x vf24, vf21, vf21w */
    vadd_bc(vu, 25, 20, vu->vf[20][3], VX); vu->vi[1] = ((vu->clip | 0xFFFF7D) & 0xFFFFFF) == 0xFFFFFF; /* 1E7  ADDw.x vf25, vf20, vf20w ; FCOR vi01, 0xFFFF7D */
    br = vu->vi[1] <= 0;                                     /* 1E8  IBLEZ vi01, 0x1EE */
    vsub_bc(vu, 22, 22, vu->vf[23][0], VX);                  /* 1E9  SUBx.x vf22, vf22, vf23x */
    if (br)
        goto L_0x1EE;
    br = vu->vi[12] != 0;                                    /* 1EA  IBNE vi12, vi00, 0x1DE */
    vu->clip = 0x000000;                                     /* 1EB  FCSET 0x000000 */
    if (br)
        goto L_0x1DE;
    /* 1EC  B 0x233 */
    /* 1ED  NOP */
    goto L_0x233;
L_0x1EE:
    vu->vi[1] = ((vu->clip | 0xFFFFFD) & 0xFFFFFF) == 0xFFFFFF; /* 1EE  FCOR vi01, 0xFFFFFD */
    br = vu->vi[1] > 0; vsub_bc(vu, 25, 25, vu->vf[24][0], VX); /* 1EF  SUBx.x vf25, vf25, vf24x ; IBGTZ vi01, 0x1FB */
    vu->vi[1] = ((vu->clip | 0xFFFF7F) & 0xFFFFFF) == 0xFFFFFF; /* 1F0  FCOR vi01, 0xFFFF7F */
    if (br)
        goto L_0x1FB;
    br = vu->vi[1] > 0;                                      /* 1F1  IBGTZ vi01, 0x218 */
    /* 1F2  NOP */
    if (br)
        goto L_0x218;
    vsq(vu, 16, vu->vi[10], VXYZW); vu->vi[10]++;            /* 1F3  SQI.xyzw vf16, (vi10++) */
    vsq(vu, 18, vu->vi[10], VXYZW); vu->vi[10]++;            /* 1F4  SQI.xyzw vf18, (vi10++) */
    vsq(vu, 20, vu->vi[10], VXYZW); vu->vi[10]++;            /* 1F5  SQI.xyzw vf20, (vi10++) */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 1F6  IADDIU vi13, vi13, 0x1 */
    br = vu->vi[12] != 0;                                    /* 1F7  IBNE vi12, vi00, 0x1DE */
    vu->clip = 0x000000;                                     /* 1F8  FCSET 0x000000 */
    if (br)
        goto L_0x1DE;
    /* 1F9  B 0x233 */
    /* 1FA  NOP */
    goto L_0x233;
L_0x1FB:
    vu->q = 1.0f / vu->vf[22][0];                            /* 1FB  DIV Q, vf00w, vf22x */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);                  /* 1FC  IADDIU vi13, vi13, 0x2 */
    /* 1FD  NOP */
    /* 1FE  NOP */
    /* 1FF  NOP */
    /* 200  NOP */
    /* 201  NOP */
    vmul_bc(vu, 22, 23, vu->q, VX);                          /* 202  MULq.x vf22, vf23, Q */
    vsub(vu, 25, 17, 16, VXYZW);                             /* 203  SUB.xyzw vf25, vf17, vf16 */
    vsub(vu, 24, 19, 18, VXYZW);                             /* 204  SUB.xyzw vf24, vf19, vf18 */
    vsub(vu, 23, 21, 20, VXYZW);                             /* 205  SUB.xyzw vf23, vf21, vf20 */
    vabs(vu, 22, 22, VX);                                    /* 206  ABS.x vf22, vf22 */
    /* 207  NOP */
    /* 208  NOP */
    /* 209  NOP */
    vmul_bc(vu, 23, 23, vu->vf[22][0], VXYZW);               /* 20A  MULx.xyzw vf23, vf23, vf22x */
    vmul_bc(vu, 24, 24, vu->vf[22][0], VXYZW);               /* 20B  MULx.xyzw vf24, vf24, vf22x */
    vmul_bc(vu, 25, 25, vu->vf[22][0], VXYZW);               /* 20C  MULx.xyzw vf25, vf25, vf22x */
    vu->clip = 0x000000;                                     /* 20D  FCSET 0x000000 */
    vadd(vu, 21, 20, 23, VXYZW); vsq(vu, 16, vu->vi[10], VXYZW); /* 20E  ADD.xyzw vf21, vf20, vf23 ; SQ.xyzw vf16, 0(vi10) */
    vadd(vu, 19, 18, 24, VXYZW); vsq(vu, 18, vu->vi[10] + 1, VXYZW); /* 20F  ADD.xyzw vf19, vf18, vf24 ; SQ.xyzw vf18, 1(vi10) */
    vadd(vu, 17, 16, 25, VXYZW); vsq(vu, 20, vu->vi[10] + 2, VXYZW); /* 210  ADD.xyzw vf17, vf16, vf25 ; SQ.xyzw vf20, 2(vi10) */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);                  /* 211  IADDIU vi10, vi10, 0x6 */
    vsq(vu, 21, vu->vi[10] - 1, VXYZW);                      /* 212  SQ.xyzw vf21, -1(vi10) */
    vsq(vu, 19, vu->vi[10] - 2, VXYZW);                      /* 213  SQ.xyzw vf19, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 214  IBNE vi12, vi00, 0x1DE */
    vsq(vu, 17, vu->vi[10] - 3, VXYZW);                      /* 215  SQ.xyzw vf17, -3(vi10) */
    if (br)
        goto L_0x1DE;
    /* 216  B 0x233 */
    /* 217  NOP */
    goto L_0x233;
L_0x218:
    vu->q = 1.0f / vu->vf[25][0];                            /* 218  DIV Q, vf00w, vf25x */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);                  /* 219  IADDIU vi13, vi13, 0x1 */
    /* 21A  NOP */
    /* 21B  NOP */
    /* 21C  NOP */
    /* 21D  NOP */
    /* 21E  NOP */
    vmul_bc(vu, 25, 24, vu->q, VX);                          /* 21F  MULq.x vf25, vf24, Q */
    vsub(vu, 23, 16, 17, VXYZW);                             /* 220  SUB.xyzw vf23, vf16, vf17 */
    vsub(vu, 22, 18, 19, VXYZW);                             /* 221  SUB.xyzw vf22, vf18, vf19 */
    vsub(vu, 24, 20, 21, VXYZW);                             /* 222  SUB.xyzw vf24, vf20, vf21 */
    vabs(vu, 25, 25, VX);                                    /* 223  ABS.x vf25, vf25 */
    /* 224  NOP */
    /* 225  NOP */
    /* 226  NOP */
    vmul_bc(vu, 24, 24, vu->vf[25][0], VXYZW);               /* 227  MULx.xyzw vf24, vf24, vf25x */
    vmul_bc(vu, 22, 22, vu->vf[25][0], VXYZW);               /* 228  MULx.xyzw vf22, vf22, vf25x */
    vmul_bc(vu, 23, 23, vu->vf[25][0], VXYZW);               /* 229  MULx.xyzw vf23, vf23, vf25x */
    /* 22A  NOP */
    vadd(vu, 20, 21, 24, VXYZW);                             /* 22B  ADD.xyzw vf20, vf21, vf24 */
    vadd(vu, 18, 19, 22, VXYZW);                             /* 22C  ADD.xyzw vf18, vf19, vf22 */
    vadd(vu, 16, 17, 23, VXYZW); vu->clip = 0x000000;        /* 22D  ADD.xyzw vf16, vf17, vf23 ; FCSET 0x000000 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);                  /* 22E  IADDIU vi10, vi10, 0x3 */
    vsq(vu, 20, vu->vi[10] - 1, VXYZW);                      /* 22F  SQ.xyzw vf20, -1(vi10) */
    vsq(vu, 18, vu->vi[10] - 2, VXYZW);                      /* 230  SQ.xyzw vf18, -2(vi10) */
    br = vu->vi[12] != 0;                                    /* 231  IBNE vi12, vi00, 0x1DE */
    vsq(vu, 16, vu->vi[10] - 3, VXYZW);                      /* 232  SQ.xyzw vf16, -3(vi10) */
    if (br)
        goto L_0x1DE;

    /* The polygon left in B (vi13 vertices, 0 = clipped away): vi14 = room check of the current
     * output half (+0xD9 or +0x146); fan tag vf11 with NLOOP vi13, EOP if last triangle or half full. */
L_0x233:
    vu->vi[4] = (short)(vu->vi[8] + 0x146);                  /* 233  IADDIU vi04, vi08, 0x146 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);             /* 234  ISUB vi14, vi09, vi04 */
    /* 235  NOP */
    br = vu->vi[14] > 0;                                     /* 236  IBGTZ vi14, 0x23B */
    /* 237  NOP */
    if (br)
        goto L_0x23B;
    vu->vi[4] = (short)(vu->vi[8] + 0x125);                  /* 238  IADDIU vi04, vi08, 0x125 */
    /* 239  B 0x23D */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);             /* 23A  ISUB vi14, vi09, vi04 */
    goto L_0x23D;
L_0x23B:
    vu->vi[4] = (short)(vu->vi[8] + 0x191);                  /* 23B  IADDIU vi04, vi08, 0x191 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);             /* 23C  ISUB vi14, vi09, vi04 */
L_0x23D:
    vu->vi[3] = (short)0x1;                                  /* 23D  IADDIU vi03, vi00, 0x1 */
    br = vu->vi[14] >= 0;                                    /* 23E  IBGEZ vi14, 0x246 */
    vu->vi[4] = (short)vu->vi[13];                           /* 23F  IADD vi04, vi00, vi13 */
    if (br)
        goto L_0x246;
    br = vu->vi[7] < 0;                                      /* 240  IBLTZ vi07, 0x244 */
    /* 241  NOP */
    if (br)
        goto L_0x244;
    vu->vi[3] = (short)(vu->vi[3] + 0x2);                    /* 242  IADDIU vi03, vi03, 0x2 */
    /* 243  NOP */
L_0x244:
    br = vu->vi[3] != vu->vi[6];                             /* 244  IBNE vi03, vi06, 0x249 */
    /* 245  NOP */
    if (br)
        goto L_0x249;
L_0x246:
    vu->vi[3] = (short)0x7FFF;                               /* 246  IADDIU vi03, vi00, 0x7FFF */
    vu->vi[3] = (short)(vu->vi[3] + 0x1);                    /* 247  IADDIU vi03, vi03, 0x1 */
    vu->vi[4] = (short)(vu->vi[4] | vu->vi[3]);              /* 248  IOR vi04, vi04, vi03 */
L_0x249:
    vu->vf[11][0] = i2f(vu->vi[4]);                          /* 249  MFIR.x vf11, vi04 */
    /* 24A  NOP */
    /* 24B  NOP */
    br = vu->vi[13] == 0;                                    /* 24C  IBEQ vi13, vi00, 0x271 */
    vsq(vu, 11, vu->vi[9] - 1, VXYZW);                       /* 24D  SQ.xyzw vf11, -1(vi09) */
    if (br)
        goto L_0x271;

    /* Per polygon vertex: position * screen matrix vf05-08, / w; ST * 1/w with Q = vf10.z / w;
     * colour to integers; XYZW to 12.4 fixed point (FTOI4), w = fog vf10.w, so the fog lands in
     * bits 4-11 as packed XYZF2 wants. Pipelined like the first loop. */
    vu->vi[3] = (short)(vu->vi[8] + 0x1D0);                  /* 24E  IADDIU vi03, vi08, 0x1D0 */
    vlq(vu, 18, vu->vi[3] + 2, VXYZW);                       /* 24F  LQ.xyzw vf18, 2(vi03) */
    vlq(vu, 16, vu->vi[3], VXYZW);                           /* 250  LQ.xyzw vf16, 0(vi03) */
    vlq(vu, 17, vu->vi[3] + 1, VXYZW);                       /* 251  LQ.xyzw vf17, 1(vi03) */
    vu->vi[3] = (short)(vu->vi[3] + 3);                      /* 252  IADDI vi03, vi03, 3 */
    vmula_bc(vu, 5, vu->vf[18][0], VXYZW);                   /* 253  MULAx.xyzw ACC, vf05, vf18x */
    vmadda_bc(vu, 6, vu->vf[18][1], VXYZW);                  /* 254  MADDAy.xyzw ACC, vf06, vf18y */
    vmadda_bc(vu, 7, vu->vf[18][2], VXYZW);                  /* 255  MADDAz.xyzw ACC, vf07, vf18z */
    vmadd_bc(vu, 21, 8, vu->vf[18][3], VXYZW);               /* 256  MADDw.xyzw vf21, vf08, vf18w */
    vlq(vu, 18, vu->vi[3] + 2, VXYZW);                       /* 257  LQ.xyzw vf18, 2(vi03) */
    /* 258  NOP */
    /* 259  NOP */
    vu->q = 1.0f / vu->vf[21][3];                            /* 25A  DIV Q, vf00w, vf21w */
    /* 25B  NOP */
    /* 25C  NOP */
    /* 25D  NOP */
L_0x25E:
    vftoi0(vu, 27, 17, VXYZW);                               /* 25E  FTOI0.xyzw vf27, vf17 */
    vmove(vu, 16, 10, VZ);                                   /* 25F  MOVE.z vf16, vf10 */
    vmula_bc(vu, 5, vu->vf[18][0], VXYZW);                   /* 260  MULAx.xyzw ACC, vf05, vf18x */
    vu->vi[13] = (short)(vu->vi[13] - 1);                    /* 261  IADDI vi13, vi13, -1 */
    vmul_bc(vu, 22, 21, vu->q, VX|VY|VZ); vlq(vu, 17, vu->vi[3] + 1, VXYZW); /* 262  MULq.xyz vf22, vf21, Q ; LQ.xyzw vf17, 1(vi03) */
    vmul_bc(vu, 28, 16, vu->q, VX|VY|VZ);                    /* 263  MULq.xyz vf28, vf16, Q */
    vmadda_bc(vu, 6, vu->vf[18][1], VXYZW);                  /* 264  MADDAy.xyzw ACC, vf06, vf18y */
    vmul(vu, 22, 0, 10, VW);                                 /* 265  MUL.w vf22, vf00, vf10 */
    vlq(vu, 16, vu->vi[3], VX|VY|VZ);                        /* 266  LQ.xyz vf16, 0(vi03) */
    vmadda_bc(vu, 7, vu->vf[18][2], VXYZW); vsq(vu, 28, vu->vi[9], VX|VY|VZ); vu->vi[9]++; /* 267  MADDAz.xyzw ACC, vf07, vf18z ; SQI.xyz vf28, (vi09++) */
    vsq(vu, 27, vu->vi[9], VXYZW); vu->vi[9]++;              /* 268  SQI.xyzw vf27, (vi09++) */
    vmadd_bc(vu, 21, 8, vu->vf[18][3], VXYZW); vu->vi[3] = (short)(vu->vi[3] + 3); /* 269  MADDw.xyzw vf21, vf08, vf18w ; IADDI vi03, vi03, 3 */
    vftoi4(vu, 22, 22, VXYZW); vlq(vu, 18, vu->vi[3] + 2, VXYZW); /* 26A  FTOI4.xyzw vf22, vf22 ; LQ.xyzw vf18, 2(vi03) */
    /* 26B  NOP */
    /* 26C  NOP */
    vu->q = 1.0f / vu->vf[21][3];                            /* 26D  DIV Q, vf00w, vf21w */
    vsq(vu, 22, vu->vi[9], VXYZW); vu->vi[9]++;              /* 26E  SQI.xyzw vf22, (vi09++) */
    br = vu->vi[13] > 0;                                     /* 26F  IBGTZ vi13, 0x25E */
    /* 270  NOP */
    if (br)
        goto L_0x25E;

    /* Next triangle (list: 3 vertices, strip: 1); kick and switch halves when this one is full. */
L_0x271:
    br = vu->vi[7] < 0;                                      /* 271  IBLTZ vi07, 0x274 */
    vu->vi[6] = (short)(vu->vi[6] - 1);                      /* 272  IADDI vi06, vi06, -1 */
    if (br)
        goto L_0x274;
    vu->vi[6] = (short)(vu->vi[6] - 2);                      /* 273  IADDI vi06, vi06, -2 */
L_0x274:
    br = vu->vi[14] >= 0;                                    /* 274  IBGEZ vi14, 0x285 */
    vu->vi[9] = (short)(vu->vi[9] + 0x1);                    /* 275  IADDIU vi09, vi09, 0x1 */
    if (br)
        goto L_0x285;
    br = vu->vi[6] != 0;                                     /* 276  IBNE vi06, vi00, 0x03F */
    /* 277  NOP */
    if (br)
        goto L_0x03F;
    vu->vi[4] = (short)(vu->vi[8] + 0x146);                  /* 278  IADDIU vi04, vi08, 0x146 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);             /* 279  ISUB vi14, vi09, vi04 */
    /* 27A  NOP */
    br = vu->vi[14] > 0;                                     /* 27B  IBGTZ vi14, 0x281 */
    /* 27C  NOP */
    if (br)
        goto L_0x281;
    vu->vi[11] = (short)(vu->vi[8] + 0xD9);                  /* 27D  IADDIU vi11, vi08, 0xD9 */
    vu->vi[9] = (short)(vu->vi[8] + 0x147);                  /* 27E  IADDIU vi09, vi08, 0x147 */
    /* 27F  B 0x00C */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);              /* 280  XGKICK vi11 */
    goto L_0x00C;
L_0x281:
    vu->vi[11] = (short)(vu->vi[8] + 0x146);                 /* 281  IADDIU vi11, vi08, 0x146 */
    vu->vi[9] = (short)(vu->vi[8] + 0xDA);                   /* 282  IADDIU vi09, vi08, 0xDA */
    /* 283  B 0x00C */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);              /* 284  XGKICK vi11 */
    goto L_0x00C;
L_0x285:
    vu->vi[4] = (short)(vu->vi[8] + 0x146);                  /* 285  IADDIU vi04, vi08, 0x146 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);             /* 286  ISUB vi14, vi09, vi04 */
    /* 287  NOP */
    br = vu->vi[14] > 0;                                     /* 288  IBGTZ vi14, 0x290 */
    /* 289  NOP */
    if (br)
        goto L_0x290;
    vu->vi[11] = (short)(vu->vi[8] + 0xD9);                  /* 28A  IADDIU vi11, vi08, 0xD9 */
    vu->vi[9] = (short)(vu->vi[8] + 0x147);                  /* 28B  IADDIU vi09, vi08, 0x147 */
    br = vu->vi[6] == 0;                                     /* 28C  IBEQ vi06, vi00, 0x00C */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);              /* 28D  XGKICK vi11 */
    if (br)
        goto L_0x00C;
    /* 28E  B 0x03F */
    /* 28F  NOP */
    goto L_0x03F;
L_0x290:
    vu->vi[11] = (short)(vu->vi[8] + 0x146);                 /* 290  IADDIU vi11, vi08, 0x146 */
    vu->vi[9] = (short)(vu->vi[8] + 0xDA);                   /* 291  IADDIU vi09, vi08, 0xDA */
    br = vu->vi[6] == 0;                                     /* 292  IBEQ vi06, vi00, 0x00C */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);              /* 293  XGKICK vi11 */
    if (br)
        goto L_0x00C;
    /* 294  B 0x03F */
    /* 295  NOP */
    goto L_0x03F;

    /* Fast path: every vertex already in clip space: screen transform and output as in 0x24E. */
L_0x296:
    vu->vi[4] = (short)(vu->vi[2] + vu->vi[5]);              /* 296  IADD vi04, vi02, vi05 */
    vu->vi[7] = (short)(vu->vi[4] + vu->vi[5]);              /* 297  IADD vi07, vi04, vi05 */
    vlq(vu, 18, vu->vi[7], VXYZW); vu->vi[7]++;              /* 298  LQI.xyzw vf18, (vi07++) */
    vlq(vu, 17, vu->vi[4], VXYZW); vu->vi[4]++;              /* 299  LQI.xyzw vf17, (vi04++) */
    vlq(vu, 16, vu->vi[2], VX|VY); vu->vi[2]++;              /* 29A  LQI.xy vf16, (vi02++) */
    vmula_bc(vu, 5, vu->vf[18][0], VXYZW); vmove(vu, 16, 10, VZ); /* 29B  MULAx.xyzw ACC, vf05, vf18x ; MOVE.z vf16, vf10 */
    vmadda_bc(vu, 6, vu->vf[18][1], VXYZW);                  /* 29C  MADDAy.xyzw ACC, vf06, vf18y */
    vmadda_bc(vu, 7, vu->vf[18][2], VXYZW);                  /* 29D  MADDAz.xyzw ACC, vf07, vf18z */
    vmadd_bc(vu, 18, 8, vu->vf[18][3], VXYZW);               /* 29E  MADDw.xyzw vf18, vf08, vf18w */
    /* 29F  NOP */
    /* 2A0  NOP */
    /* 2A1  NOP */
    vu->q = 1.0f / vu->vf[18][3];                            /* 2A2  DIV Q, vf00w, vf18w */
    vmove(vu, 25, 18, VX|VY|VZ);                             /* 2A3  MOVE.xyz vf25, vf18 */
    /* 2A4  NOP */
L_0x2A5:
    /* 2A5  NOP */
    /* 2A6  NOP */
    /* 2A7  NOP */
    vftoi0(vu, 23, 17, VXYZW); vlq(vu, 18, vu->vi[7], VXYZW); vu->vi[7]++; /* 2A8  FTOI0.xyzw vf23, vf17 ; LQI.xyzw vf18, (vi07++) */
    vmul_bc(vu, 21, 25, vu->q, VX|VY|VZ);                    /* 2A9  MULq.xyz vf21, vf25, Q */
    vmul_bc(vu, 22, 16, vu->q, VX|VY|VZ);                    /* 2AA  MULq.xyz vf22, vf16, Q */
    vlq(vu, 17, vu->vi[4], VXYZW); vu->vi[4]++;              /* 2AB  LQI.xyzw vf17, (vi04++) */
    /* 2AC  NOP */
    vmula_bc(vu, 5, vu->vf[18][0], VXYZW); vsq(vu, 22, vu->vi[9], VX|VY|VZ); vu->vi[9]++; /* 2AD  MULAx.xyzw ACC, vf05, vf18x ; SQI.xyz vf22, (vi09++) */
    vmul(vu, 21, 0, 10, VW); vsq(vu, 23, vu->vi[9], VXYZW); vu->vi[9]++; /* 2AE  MUL.w vf21, vf00, vf10 ; SQI.xyzw vf23, (vi09++) */
    vmadda_bc(vu, 6, vu->vf[18][1], VXYZW); vlq(vu, 16, vu->vi[2], VX|VY); vu->vi[2]++; /* 2AF  MADDAy.xyzw ACC, vf06, vf18y ; LQI.xy vf16, (vi02++) */
    vmadda_bc(vu, 7, vu->vf[18][2], VXYZW); vmove(vu, 16, 10, VZ); /* 2B0  MADDAz.xyzw ACC, vf07, vf18z ; MOVE.z vf16, vf10 */
    vmadd_bc(vu, 18, 8, vu->vf[18][3], VXYZW);               /* 2B1  MADDw.xyzw vf18, vf08, vf18w */
    vftoi4(vu, 21, 21, VXYZW); vu->vi[6] = (short)(vu->vi[6] - 1); /* 2B2  FTOI4.xyzw vf21, vf21 ; IADDI vi06, vi06, -1 */
    /* 2B3  NOP */
    /* 2B4  NOP */
    vu->q = 1.0f / vu->vf[18][3];                            /* 2B5  DIV Q, vf00w, vf18w */
    vmove(vu, 25, 18, VX|VY|VZ);                             /* 2B6  MOVE.xyz vf25, vf18 */
    br = vu->vi[6] > 0;                                      /* 2B7  IBGTZ vi06, 0x2A5 */
    vsq(vu, 21, vu->vi[9], VXYZW); vu->vi[9]++;              /* 2B8  SQI.xyzw vf21, (vi09++) */
    if (br)
        goto L_0x2A5;
    vu->vi[11] = (short)(vu->vi[8] + 0xD9);                  /* 2B9  IADDIU vi11, vi08, 0xD9 */
    /* 2BA  NOP */
    /* 2BB  B 0x00C */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);              /* 2BC  XGKICK vi11 */
    goto L_0x00C;
}
