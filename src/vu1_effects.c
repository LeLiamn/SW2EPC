/*
 * vu1_effects.c - VU1 microprograms: small effect draws (2D sprites, particle quads, rope and
 * trail strips, after-image quads, effect strips with clipped vertices turned off).
 *
 * Translated by hand from the VU1 microcode in the executable's DMA list (see src/vu1_state.h for
 * the model). Not used by the build: the PS2 runs the real microcode and the PC port runs it
 * through its own VU1 emulation; this is the readable C form of what the programs do.
 *
 * Common VU1 memory layout of these blocks (from the sending functions):
 *   0..3   camera view-to-screen matrix (camera +0x100), 4..7 clip matrix (camera +0xC0), or
 *          other constants uploaded by the sender (see each block);
 *   XTOP   the current input buffer (double-buffered by the VIF: BASE / OFFSET after the MPG).
 * Pair numbers in the comments are the micro addresses of the instruction pairs.
 */

#define SW2E_FILE_VU1_EFFECTS_C
#include "vu1_state.h"

/* ---- helpers: one per instruction form; results are computed before any write so a
 * destination may also be a source ---- */

#define VI(n) (vu->vi[n])
#define VFX(n) (vu->vf[n][0])
#define VFY(n) (vu->vf[n][1])
#define VFZ(n) (vu->vf[n][2])
#define VFW(n) (vu->vf[n][3])
#define VXYZW (VX | VY | VZ | VW)
#define VXYZ (VX | VY | VZ)
#define VXY (VX | VY)

typedef union {
    float f;
    int i;
    unsigned int u;
} Vu1Word;

/* writes r into vf[fd] under the dest mask (vf0 is never written) */
static void vwrite(Vu1 *vu, int fd, const float *r, int mask)
{
    int k;

    if (fd == 0)
        return;
    for (k = 0; k < 4; k++)
        if (mask & (8 >> k))
            vu->vf[fd][k] = r[k];
}

/* ADD.dest fd, fs, ft */
static void v_add(Vu1 *vu, int mask, int fd, int fs, int ft)
{
    float r[4];
    int k;

    for (k = 0; k < 4; k++)
        r[k] = vu->vf[fs][k] + vu->vf[ft][k];
    vwrite(vu, fd, r, mask);
}

/* ADDbc / ADDq.dest fd, fs, t */
static void v_addbc(Vu1 *vu, int mask, int fd, int fs, float t)
{
    float r[4];
    int k;

    for (k = 0; k < 4; k++)
        r[k] = vu->vf[fs][k] + t;
    vwrite(vu, fd, r, mask);
}

/* SUBbc.dest fd, fs, t */
static void v_subbc(Vu1 *vu, int mask, int fd, int fs, float t)
{
    float r[4];
    int k;

    for (k = 0; k < 4; k++)
        r[k] = vu->vf[fs][k] - t;
    vwrite(vu, fd, r, mask);
}

/* MULbc / MULq.dest fd, fs, t */
static void v_mulbc(Vu1 *vu, int mask, int fd, int fs, float t)
{
    float r[4];
    int k;

    for (k = 0; k < 4; k++)
        r[k] = vu->vf[fs][k] * t;
    vwrite(vu, fd, r, mask);
}

/* MULAbc.xyzw ACC, fs, t */
static void v_mula(Vu1 *vu, int fs, float t)
{
    int k;

    for (k = 0; k < 4; k++)
        vu->acc[k] = vu->vf[fs][k] * t;
}

/* MADDAbc.xyzw ACC, fs, t */
static void v_madda(Vu1 *vu, int fs, float t)
{
    int k;

    for (k = 0; k < 4; k++)
        vu->acc[k] = vu->acc[k] + vu->vf[fs][k] * t;
}

/* MADDbc.dest fd, fs, t (fd = ACC + fs * t) */
static void v_madd(Vu1 *vu, int mask, int fd, int fs, float t)
{
    float r[4];
    int k;

    for (k = 0; k < 4; k++)
        r[k] = vu->acc[k] + vu->vf[fs][k] * t;
    vwrite(vu, fd, r, mask);
}

/* the VU float -> int conversion: saturates instead of overflowing */
static int vu_ftoi(float x, int shift)
{
    double d = (double)x * (double)(1 << shift);

    if (d >= 2147483647.0)
        return 0x7FFFFFFF;
    if (d <= -2147483648.0)
        return (int)0x80000000;
    return (int)d;
}

/* FTOI0/4/12/15.dest fd, fs: fixed point with `shift` fraction bits, stored as int bits */
static void v_ftoi(Vu1 *vu, int mask, int fd, int fs, int shift)
{
    Vu1Word w[4];
    int k;

    for (k = 0; k < 4; k++)
        w[k].i = vu_ftoi(vu->vf[fs][k], shift);
    if (fd == 0)
        return;
    for (k = 0; k < 4; k++)
        if (mask & (8 >> k))
            ((unsigned int *)vu->vf[fd])[k] = w[k].u;
}

/* ITOF0/4/12/15.dest fd, fs: the int bits of fs as fixed point with `shift` fraction bits */
static void v_itof(Vu1 *vu, int mask, int fd, int fs, int shift)
{
    float r[4];
    int k;

    for (k = 0; k < 4; k++)
        r[k] = (float)((int *)vu->vf[fs])[k] / (float)(1 << shift);
    vwrite(vu, fd, r, mask);
}

/* CLIPw.xyz fs, t: shifts the clip flags by 6 and adds this test (+x, -x, +y, -y, +z, -z) */
static void v_clip(Vu1 *vu, int fs, float t)
{
    float aw = t < 0.0f ? -t : t;
    float *s = vu->vf[fs];
    unsigned int b = 0;

    if (s[0] > aw)
        b |= 0x01;
    if (s[0] < -aw)
        b |= 0x02;
    if (s[1] > aw)
        b |= 0x04;
    if (s[1] < -aw)
        b |= 0x08;
    if (s[2] > aw)
        b |= 0x10;
    if (s[2] < -aw)
        b |= 0x20;
    vu->clip = ((vu->clip << 6) | b) & 0xFFFFFF;
}

/* LQ.dest fd, qaddr (copied as bits) */
static void v_lq(Vu1 *vu, int mask, int fd, int qaddr)
{
    unsigned int *m = (unsigned int *)VU_MEM(vu, qaddr);
    int k;

    if (fd == 0)
        return;
    for (k = 0; k < 4; k++)
        if (mask & (8 >> k))
            ((unsigned int *)vu->vf[fd])[k] = m[k];
}

/* SQ.dest fs, qaddr (copied as bits) */
static void v_sq(Vu1 *vu, int mask, int fs, int qaddr)
{
    unsigned int *m = (unsigned int *)VU_MEM(vu, qaddr);
    int k;

    for (k = 0; k < 4; k++)
        if (mask & (8 >> k))
            m[k] = ((unsigned int *)vu->vf[fs])[k];
}

/* ISW.dest vi, qaddr: the 16-bit value, zero-extended, into each selected word */
static void v_isw(Vu1 *vu, int mask, int value, int qaddr)
{
    int *m = VU_IMEM(vu, qaddr);
    int k;

    for (k = 0; k < 4; k++)
        if (mask & (8 >> k))
            m[k] = value & 0xFFFF;
}

/* MTIR vi, fs.c: the low 16 bits of the word */
static short v_mtir(Vu1 *vu, int fs, int c)
{
    return (short)(((unsigned int *)vu->vf[fs])[c] & 0xFFFF);
}

/* DIV Q, vf00w, ft.w (Q is modelled as written at once: the programs read it 7 or more pairs
 * later, when the real DIV has finished; where a later DIV is issued before that read, the
 * caller keeps the previous Q, see 0x003FFF70) */
static void v_div1(Vu1 *vu, float t)
{
    vu->q = VFW(0) / t;
}

/* 4x4 matrix times vector in the usual MULAx / MADDAy / MADDAz / MADDw chain:
 * fd = c0 * v.x + c1 * v.y + c2 * v.z + c3 * v.w (columns c0..c3). Only used where the four
 * pairs are not interleaved with other work. */
static void v_mtx(Vu1 *vu, int fd, int c0, int c1, int c2, int c3, int v)
{
    v_mula(vu, c0, VFX(v));
    v_madda(vu, c1, VFY(v));
    v_madda(vu, c2, VFZ(v));
    v_madd(vu, VXYZW, fd, c3, VFW(v));
}

/* 0x003FF550, 0x3D0 bytes. VU1 block (func_001CC9C0): a 2D quad. Builds the model-to-screen
 * matrix vf20-23 = mem 19-22 x input 0-3, transforms the four vertex positions of the GIF
 * packet (input +6: 4 x (colour, position, ...) of 3 quadwords from +7), adds the screen offset
 * (mem 0) to x/y, converts them to 12.4 fixed point (x/y only stored; w = 0xFF0), copies the
 * first vertex's colour to all four and kicks the packet at input +5. No perspective divide.
 * Entries: 0 (constants only, nothing to do), 3 (draw), 0x72 (B 0x003). */
void vu1_block_003FF550(Vu1 *vu, int entry)
{
    switch (entry) {
    case 0x000: goto L_0x000;
    case 0x003: goto L_0x003;
    case 0x072: goto L_0x072;
    default: return;
    }

L_0x000:
    /* 0x000-0x002: NOP, E bit at 0x001 */
    return;

L_0x003:
    VI(5) = (short)vu->xtop(vu);                /* 003 XTOP vi05 */
    v_lq(vu, VXYZW, 28, 19);                    /* 004-007 LQ vf28-31, 19-22(vi00) */
    v_lq(vu, VXYZW, 29, 20);
    v_lq(vu, VXYZW, 30, 21);
    v_lq(vu, VXYZW, 31, 22);
    v_lq(vu, VXYZW, 24, VI(5) + 0);             /* 008-00B LQ vf24-27, 0-3(vi05) */
    v_lq(vu, VXYZW, 25, VI(5) + 1);
    v_lq(vu, VXYZW, 26, VI(5) + 2);
    v_lq(vu, VXYZW, 27, VI(5) + 3);
    VI(3) = (short)(VI(5) + 6);                 /* 00C IADDIU vi03, vi05, 6 */
    VI(4) = (short)(VI(5) + 5);                 /* 00D IADDIU vi04, vi05, 5 */
    v_lq(vu, VXYZW, 10, 0);                     /* 00E LQ vf10, 0(vi00) */
    v_mula(vu, 28, VFX(24));                    /* 00F MULAx ACC, vf28, vf24x ; LQ vf01, 1(vi03) */
    v_lq(vu, VXYZW, 1, VI(3) + 1);
    v_madda(vu, 29, VFY(24));                   /* 010 MADDAy ; LQ vf02, 2(vi03) */
    v_lq(vu, VXYZW, 2, VI(3) + 2);
    v_madda(vu, 30, VFZ(24));                   /* 011 MADDAz ; IADDIU vi10, vi03, 3 */
    VI(10) = (short)(VI(3) + 3);
    v_madd(vu, VXYZW, 20, 31, VFW(24));         /* 012 MADDw vf20 ; LQ vf04, 2(vi10) */
    v_lq(vu, VXYZW, 4, VI(10) + 2);
    v_mula(vu, 28, VFX(25));                    /* 013 ; IADDIU vi10, vi10, 3 */
    VI(10) = (short)(VI(10) + 3);
    v_madda(vu, 29, VFY(25));                   /* 014 ; LQ vf06, 2(vi10) */
    v_lq(vu, VXYZW, 6, VI(10) + 2);
    v_madda(vu, 30, VFZ(25));                   /* 015 ; IADDIU vi10, vi10, 3 */
    VI(10) = (short)(VI(10) + 3);
    v_madd(vu, VXYZW, 21, 31, VFW(25));         /* 016 MADDw vf21 ; LQ vf08, 2(vi10) */
    v_lq(vu, VXYZW, 8, VI(10) + 2);
    v_mula(vu, 28, VFX(26));                    /* 017-01A: vf22 */
    v_madda(vu, 29, VFY(26));
    v_madda(vu, 30, VFZ(26));
    v_madd(vu, VXYZW, 22, 31, VFW(26));         /* 01A ; IADDIU vi15, vi00, 0xFF */
    VI(15) = 0xFF;
    v_mula(vu, 28, VFX(27));                    /* 01B ; IADD vi14, vi15, vi15 */
    VI(14) = (short)(VI(15) + VI(15));
    v_madda(vu, 29, VFY(27));                   /* 01C ; IADD vi15, vi14, vi14 */
    VI(15) = (short)(VI(14) + VI(14));
    v_madda(vu, 30, VFZ(27));                   /* 01D ; IADD vi14, vi15, vi15 */
    VI(14) = (short)(VI(15) + VI(15));
    v_madd(vu, VXYZW, 23, 31, VFW(27));         /* 01E MADDw vf23 ; IADD vi15, vi14, vi14 (0xFF0) */
    VI(15) = (short)(VI(14) + VI(14));

    /* vertex 0 */
    v_mtx(vu, 2, 20, 21, 22, 23, 2);            /* 01F-022 vf02 = M * vf02 */
    v_add(vu, VXY, 2, 2, 10);                   /* 026 ADD.xy vf02, vf02, vf10 */
    v_ftoi(vu, VXYZW, 3, 2, 4);                 /* 02A FTOI4 vf03, vf02 ; ISW.w vi15, 2(vi03) */
    v_isw(vu, VW, VI(15), VI(3) + 2);
    v_sq(vu, VXYZW, 1, VI(3) + 1);              /* 02D SQ vf01, 1(vi03) */
    v_sq(vu, VXY, 3, VI(3) + 2);                /* 02E SQ.xy vf03, 2(vi03) */
    VI(3) = (short)(VI(3) + 3);                 /* 032 IADDIU vi03, vi03, 3 */

    /* vertex 1 */
    v_mtx(vu, 4, 20, 21, 22, 23, 4);            /* 033-036 */
    v_add(vu, VXY, 4, 4, 10);                   /* 03A */
    v_ftoi(vu, VXYZW, 5, 4, 4);                 /* 03E */
    v_isw(vu, VW, VI(15), VI(3) + 2);
    v_sq(vu, VXYZW, 1, VI(3) + 1);              /* 041 */
    v_sq(vu, VXY, 5, VI(3) + 2);                /* 042 */
    VI(3) = (short)(VI(3) + 3);                 /* 046 */

    /* vertex 2 */
    v_mtx(vu, 6, 20, 21, 22, 23, 6);            /* 047-04A */
    v_add(vu, VXY, 6, 6, 10);                   /* 04E */
    v_ftoi(vu, VXYZW, 7, 6, 4);                 /* 052 */
    v_isw(vu, VW, VI(15), VI(3) + 2);
    v_sq(vu, VXYZW, 1, VI(3) + 1);              /* 055 */
    v_sq(vu, VXY, 7, VI(3) + 2);                /* 056 */
    VI(3) = (short)(VI(3) + 3);                 /* 05A */

    /* vertex 3 */
    v_mtx(vu, 8, 20, 21, 22, 23, 8);            /* 05B-05E */
    v_add(vu, VXY, 8, 8, 10);                   /* 062 */
    v_ftoi(vu, VXYZW, 9, 8, 4);                 /* 066 */
    v_isw(vu, VW, VI(15), VI(3) + 2);
    v_sq(vu, VXYZW, 1, VI(3) + 1);              /* 069 */
    v_sq(vu, VXY, 9, VI(3) + 2);                /* 06A */

    vu->xgkick(vu, (unsigned short)VI(4));      /* 06E XGKICK vi04 */
    /* 06F NOP, 070 E bit, 071 NOP */
    return;

L_0x072:
    /* 072 B 0x003, 073 NOP (delay) */
    goto L_0x003;
}

/* 0x003FF920, 0x3B0 bytes. VU1 block (func_002E8F70): one field particle, a perspective quad
 * from constants at fixed addresses (no XTOP). mem 11-13 + translation vf12 = mem 14 + mem 23 +
 * mem 10 make the particle's matrix; times the clip matrix mem 19-22 -> vf05-08 and times the
 * screen matrix mem 15-18 -> vf01-04. The four corners mem 0-3 are transformed; each one is
 * clip-tested (FCSET 0, CLIPw, FCEQ): as soon as one corner is outside, the program ends without
 * kicking. Otherwise each corner is divided by w and stored as (mem 4+k (ST / per-corner),
 * colour mem 8 with w = FTOI0(mem 23.w), 12.4 position) from address 25, with the GIF tag
 * mem 9 at 24, and the packet at 24 is kicked. Entry: 0 only. */
void vu1_block_003FF920(Vu1 *vu, int entry)
{
    int t;

    if (entry != 0x000)
        return;

    v_lq(vu, VXYZW, 22, 23);                    /* 000 LQ vf22, 23(vi00) */
    v_lq(vu, VXYZW, 12, 14);                    /* 001 LQ vf12, 14 */
    v_lq(vu, VXYZW, 1, 10);                     /* 002 LQ vf01, 10 */
    v_lq(vu, VXYZW, 9, 11);                     /* 003 LQ vf09, 11 */
    v_lq(vu, VXYZW, 10, 12);                    /* 004 LQ vf10, 12 */
    v_add(vu, VXYZ, 12, 12, 22);                /* 005 ADD.xyz vf12, vf12, vf22 ; LQ vf11, 13 */
    v_lq(vu, VXYZW, 11, 13);
    v_lq(vu, VXYZW, 28, 19);                    /* 006-008 LQ vf28-30, 19-21 */
    v_lq(vu, VXYZW, 29, 20);
    v_lq(vu, VXYZW, 30, 21);
    v_add(vu, VXYZ, 12, 12, 1);                 /* 009 ADD.xyz vf12, vf12, vf01 ; LQ vf31, 22 */
    v_lq(vu, VXYZW, 31, 22);
    v_mula(vu, 28, VFX(9));                     /* 00A ; LQ vf24, 15 */
    v_lq(vu, VXYZW, 24, 15);
    v_madda(vu, 29, VFY(9));                    /* 00B ; LQ vf25, 16 */
    v_lq(vu, VXYZW, 25, 16);
    v_madda(vu, 30, VFZ(9));                    /* 00C ; LQ vf26, 17 */
    v_lq(vu, VXYZW, 26, 17);
    v_madd(vu, VXYZW, 5, 31, VFW(9));           /* 00D MADDw vf05 ; LQ vf27, 18 */
    v_lq(vu, VXYZW, 27, 18);
    v_mula(vu, 28, VFX(10));                    /* 00E ; LQ vf13, 0 */
    v_lq(vu, VXYZW, 13, 0);
    v_madda(vu, 29, VFY(10));                   /* 00F ; LQ vf14, 1 */
    v_lq(vu, VXYZW, 14, 1);
    v_madda(vu, 30, VFZ(10));                   /* 010 ; LQ vf15, 2 */
    v_lq(vu, VXYZW, 15, 2);
    v_madd(vu, VXYZW, 6, 31, VFW(10));          /* 011 MADDw vf06 ; LQ vf16, 3 */
    v_lq(vu, VXYZW, 16, 3);
    v_mula(vu, 28, VFX(11));                    /* 012 ; LQ vf17, 4 */
    v_lq(vu, VXYZW, 17, 4);
    v_madda(vu, 29, VFY(11));                   /* 013 ; LQ vf18, 5 */
    v_lq(vu, VXYZW, 18, 5);
    v_madda(vu, 30, VFZ(11));                   /* 014 ; LQ vf19, 6 */
    v_lq(vu, VXYZW, 19, 6);
    v_madd(vu, VXYZW, 7, 31, VFW(11));          /* 015 MADDw vf07 ; LQ vf20, 7 */
    v_lq(vu, VXYZW, 20, 7);
    v_mula(vu, 28, VFX(12));                    /* 016 ; LQ vf21, 9 */
    v_lq(vu, VXYZW, 21, 9);
    v_madda(vu, 29, VFY(12));                   /* 017 ; IADDIU vi02, vi00, 0x19 */
    VI(2) = 0x19;
    v_madda(vu, 30, VFZ(12));                   /* 018 ; IADDIU vi03, vi00, 0x18 */
    VI(3) = 0x18;
    v_madd(vu, VXYZW, 8, 31, VFW(12));          /* 019 MADDw vf08 ; SQ vf21, 24(vi00) */
    v_sq(vu, VXYZW, 21, 24);
    v_mtx(vu, 1, 24, 25, 26, 27, 9);            /* 01A-01D vf01 = screen x vf09 */
    v_mula(vu, 24, VFX(10));                    /* 01E-021 vf02 = screen x vf10 */
    v_madda(vu, 25, VFY(10));
    v_madda(vu, 26, VFZ(10));
    v_madd(vu, VXYZW, 2, 27, VFW(10));          /* 021 ; LQ vf09, 8(vi00) */
    v_lq(vu, VXYZW, 9, 8);
    v_mula(vu, 24, VFX(11));                    /* 022-024 */
    v_madda(vu, 25, VFY(11));
    v_madda(vu, 26, VFZ(11));
    v_mulbc(vu, VW, 9, 22, VFW(0));             /* 025 MULw.w vf09, vf22, vf00w */
    v_madd(vu, VXYZW, 3, 27, VFW(11));          /* 026 MADDw vf03 */
    v_mtx(vu, 4, 24, 25, 26, 27, 12);           /* 027-02A vf04 */
    v_ftoi(vu, VW, 9, 9, 0);                    /* 02B FTOI0.w vf09, vf09 */

    /* corner 0 */
    v_mula(vu, 5, VFX(13));                     /* 02C ; FCSET 0 */
    vu->clip = 0;
    v_madda(vu, 6, VFY(13));                    /* 02D */
    v_madda(vu, 7, VFZ(13));                    /* 02E */
    v_madd(vu, VXYZW, 10, 8, VFW(0));           /* 02F MADDw vf10, vf08, vf00w */
    v_mula(vu, 1, VFX(13));                     /* 030 */
    v_madda(vu, 2, VFY(13));                    /* 031 */
    v_madda(vu, 3, VFZ(13));                    /* 032 */
    v_clip(vu, 10, VFW(10));                    /* 033 CLIPw.xyz vf10, vf10w */
    v_madd(vu, VXYZW, 13, 4, VFW(0));           /* 034 MADDw vf13, vf04, vf00w */
    VI(1) = (vu->clip == 0) ? 1 : 0;            /* 037 FCEQ vi01, 0 */
    v_mula(vu, 5, VFX(14));                     /* 038 ; DIV Q, vf00w, vf13w */
    v_div1(vu, VFW(13));
    v_madda(vu, 6, VFY(14));                    /* 039 ; IBEQ vi01, vi00, 0x06F */
    t = (VI(1) == 0);
    v_madda(vu, 7, VFZ(14));                    /* 03A (delay) ; FCSET 0 */
    vu->clip = 0;
    if (t)
        goto L_0x06F;

    /* corner 1 */
    v_madd(vu, VXYZW, 10, 8, VFW(0));           /* 03B */
    v_mula(vu, 1, VFX(14));                     /* 03C */
    v_madda(vu, 2, VFY(14));                    /* 03D */
    v_madda(vu, 3, VFZ(14));                    /* 03E */
    v_mulbc(vu, VXYZW, 13, 13, vu->q);          /* 03F MULq vf13, vf13, Q */
    v_clip(vu, 10, VFW(10));                    /* 040 */
    v_madd(vu, VXYZW, 14, 4, VFW(0));           /* 041 */
    v_ftoi(vu, VXYZW, 13, 13, 4);               /* 043 FTOI4 vf13 */
    v_mula(vu, 5, VFX(15));                     /* 044 ; FCEQ vi01, 0 */
    VI(1) = (vu->clip == 0) ? 1 : 0;
    v_madda(vu, 6, VFY(15));                    /* 045 ; DIV Q, vf00w, vf14w */
    v_div1(vu, VFW(14));
    v_madda(vu, 7, VFZ(15));                    /* 046 ; SQI vf17, (vi02++) */
    v_sq(vu, VXYZW, 17, VI(2));
    VI(2) = (short)(VI(2) + 1);
    v_madd(vu, VXYZW, 10, 8, VFW(0));           /* 047 ; SQI vf09, (vi02++) */
    v_sq(vu, VXYZW, 9, VI(2));
    VI(2) = (short)(VI(2) + 1);
    v_mula(vu, 1, VFX(15));                     /* 048 ; SQI vf13, (vi02++) */
    v_sq(vu, VXYZW, 13, VI(2));
    VI(2) = (short)(VI(2) + 1);
    v_madda(vu, 2, VFY(15));                    /* 049 ; IBEQ vi01, vi00, 0x06F */
    t = (VI(1) == 0);
    v_madda(vu, 3, VFZ(15));                    /* 04A (delay) ; FCSET 0 */
    vu->clip = 0;
    if (t)
        goto L_0x06F;

    /* corner 2 */
    v_clip(vu, 10, VFW(10));                    /* 04B */
    v_mulbc(vu, VXYZW, 14, 14, vu->q);          /* 04C MULq vf14 */
    v_madd(vu, VXYZW, 15, 4, VFW(0));           /* 04D */
    v_mula(vu, 5, VFX(16));                     /* 04E */
    v_madda(vu, 6, VFY(16));                    /* 04F ; FCEQ vi01, 0 */
    VI(1) = (vu->clip == 0) ? 1 : 0;
    v_ftoi(vu, VXYZW, 14, 14, 4);               /* 050 FTOI4 vf14 ; DIV Q, vf00w, vf15w */
    v_div1(vu, VFW(15));
    v_madda(vu, 7, VFZ(16));                    /* 051 ; IBEQ vi01, vi00, 0x06F */
    t = (VI(1) == 0);
    v_madd(vu, VXYZW, 10, 8, VFW(0));           /* 052 (delay) ; SQI vf18, (vi02++) */
    v_sq(vu, VXYZW, 18, VI(2));
    VI(2) = (short)(VI(2) + 1);
    if (t)
        goto L_0x06F;
    v_mula(vu, 1, VFX(16));                     /* 053 ; SQI vf09, (vi02++) */
    v_sq(vu, VXYZW, 9, VI(2));
    VI(2) = (short)(VI(2) + 1);
    v_madda(vu, 2, VFY(16));                    /* 054 ; SQI vf14, (vi02++) */
    v_sq(vu, VXYZW, 14, VI(2));
    VI(2) = (short)(VI(2) + 1);
    v_madda(vu, 3, VFZ(16));                    /* 055 ; FCSET 0 */
    vu->clip = 0;
    v_clip(vu, 10, VFW(10));                    /* 056 */
    v_mulbc(vu, VXYZW, 15, 15, vu->q);          /* 057 MULq vf15 */
    v_madd(vu, VXYZW, 16, 4, VFW(0));           /* 058 */

    /* corner 3 */
    VI(1) = (vu->clip == 0) ? 1 : 0;            /* 05A FCEQ vi01, 0 */
    v_ftoi(vu, VXYZW, 15, 15, 4);               /* 05B FTOI4 vf15 ; DIV Q, vf00w, vf16w */
    v_div1(vu, VFW(16));
    t = (VI(1) == 0);                           /* 05C IBEQ vi01, vi00, 0x06F */
    v_sq(vu, VXYZW, 19, VI(2));                 /* 05D (delay) SQI vf19, (vi02++) */
    VI(2) = (short)(VI(2) + 1);
    if (t)
        goto L_0x06F;
    v_sq(vu, VXYZW, 9, VI(2));                  /* 05E SQI vf09 */
    VI(2) = (short)(VI(2) + 1);
    v_sq(vu, VXYZW, 15, VI(2));                 /* 05F SQI vf15 */
    VI(2) = (short)(VI(2) + 1);
    v_mulbc(vu, VXYZW, 16, 16, vu->q);          /* 062 MULq vf16 */
    v_ftoi(vu, VXYZW, 16, 16, 4);               /* 066 FTOI4 vf16 */
    v_sq(vu, VXYZW, 20, VI(2));                 /* 068 SQI vf20 */
    VI(2) = (short)(VI(2) + 1);
    v_sq(vu, VXYZW, 9, VI(2));                  /* 069 SQI vf09 */
    VI(2) = (short)(VI(2) + 1);
    v_sq(vu, VXYZW, 16, VI(2));                 /* 06A SQI vf16 */
    VI(2) = (short)(VI(2) + 1);
    vu->xgkick(vu, (unsigned short)VI(3));      /* 06E XGKICK vi03 */

L_0x06F:
    /* 06F E bit, 070 NOP */
    return;
}

/* 0x003FFCD0, 0x2A0 bytes. VU1 block (func_002EAB50, rope / strip pieces): a
 * four-vertex strip. Input: +0 and +1 two offsets (vf24, vf25), +2 the GIF tag, then four
 * vertices of 3 quadwords from +3 (ST, colour, position). Vertices 0-1 get offset +0, vertices
 * 2-3 offset +1; each is transformed by the screen matrix mem 0-3, divided by w (Q also goes in
 * the ST quadword's z: STQ), stored as STQ and 12.4 xyzw, then the packet at +2 is kicked.
 * Entries: 0 (nothing), 3 (draw), 0x4C (B 0x003). */
void vu1_block_003FFCD0(Vu1 *vu, int entry)
{
    switch (entry) {
    case 0x000: goto L_0x000;
    case 0x003: goto L_0x003;
    case 0x04C: goto L_0x04C;
    default: return;
    }

L_0x000:
    /* 0x000-0x002: NOP, E bit at 0x001 */
    return;

L_0x003:
    VI(5) = (short)vu->xtop(vu);                /* 003 XTOP vi05 */
    VI(3) = (short)(VI(5) + 3);                 /* 004 IADDIU vi03, vi05, 3 */
    v_lq(vu, VXYZW, 24, VI(5) + 0);             /* 005 LQ vf24, 0(vi05) */
    v_lq(vu, VXYZW, 2, VI(3) + 2);              /* 006 LQ vf02, 2(vi03) */
    v_lq(vu, VXYZW, 28, 0);                     /* 007-009 LQ vf28-30, 0-2(vi00) */
    v_lq(vu, VXYZW, 29, 1);
    v_lq(vu, VXYZW, 30, 2);
    v_add(vu, VXYZW, 2, 2, 24);                 /* 00A ADD vf02, vf02, vf24 ; LQ vf31, 3 */
    v_lq(vu, VXYZW, 31, 3);
    v_lq(vu, VXYZ, 3, VI(3) + 0);               /* 00B LQ.xyz vf03, 0(vi03) */
    VI(10) = (short)(VI(3) + 3);                /* 00C IADDIU vi10, vi03, 3 */
    v_lq(vu, VXYZW, 4, VI(10) + 2);             /* 00D LQ vf04, 2(vi10) */
    v_mula(vu, 28, VFX(2));                     /* 00E ; LQ.xyz vf05, 0(vi10) */
    v_lq(vu, VXYZ, 5, VI(10) + 0);
    v_madda(vu, 29, VFY(2));                    /* 00F ; IADDIU vi11, vi10, 3 */
    VI(11) = (short)(VI(10) + 3);
    v_madda(vu, 30, VFZ(2));                    /* 010 ; LQ vf06, 2(vi11) */
    v_lq(vu, VXYZW, 6, VI(11) + 2);
    v_madd(vu, VXYZW, 2, 31, VFW(2));           /* 011 MADDw vf02, vf31, vf02w ; LQ vf25, 1(vi05) */
    v_lq(vu, VXYZW, 25, VI(5) + 1);
    v_add(vu, VXYZW, 4, 4, 24);                 /* 012 ADD vf04, vf04, vf24 ; LQ.xyz vf07, 0(vi11) */
    v_lq(vu, VXYZ, 7, VI(11) + 0);
    VI(12) = (short)(VI(11) + 3);               /* 013 IADDIU vi12, vi11, 3 */
    v_lq(vu, VXYZW, 8, VI(12) + 2);             /* 014 LQ vf08, 2(vi12) */
    v_add(vu, VXYZW, 6, 6, 25);                 /* 015 ADD vf06, vf06, vf25 ; LQ.xyz vf09, 0(vi12) */
    v_lq(vu, VXYZ, 9, VI(12) + 0);
    v_mula(vu, 28, VFX(4));                     /* 016 ; DIV Q, vf00w, vf02w */
    v_div1(vu, VFW(2));
    v_madda(vu, 29, VFY(4));                    /* 017 ; IADDIU vi04, vi05, 2 */
    VI(4) = (short)(VI(5) + 2);
    v_madda(vu, 30, VFZ(4));                    /* 018 */
    v_madd(vu, VXYZW, 4, 31, VFW(4));           /* 019 MADDw vf04 */
    v_mula(vu, 28, VFX(6));                     /* 01A-01C */
    v_madda(vu, 29, VFY(6));
    v_madda(vu, 30, VFZ(6));
    v_addbc(vu, VZ, 3, 0, vu->q);               /* 01D ADDq.z vf03, vf00, Q */
    v_madd(vu, VXYZW, 6, 31, VFW(6));           /* 01E MADDw vf06 ; DIV Q, vf00w, vf04w */
    v_div1(vu, VFW(4));
    v_add(vu, VXYZW, 8, 8, 25);                 /* 020 ADD vf08, vf08, vf25 */
    v_mulbc(vu, VXYZW, 2, 2, VFZ(3));           /* 021 MULz vf02, vf02, vf03z */
    v_mulbc(vu, VXY, 3, 3, VFZ(3));             /* 022 MULz.xy vf03, vf03, vf03z */
    v_mula(vu, 28, VFX(8));                     /* 023 */
    v_madda(vu, 29, VFY(8));                    /* 024 */
    v_addbc(vu, VZ, 5, 0, vu->q);               /* 025 ADDq.z vf05, vf00, Q */
    v_ftoi(vu, VXYZW, 2, 2, 4);                 /* 026 FTOI4 vf02 ; DIV Q, vf00w, vf06w */
    v_div1(vu, VFW(6));
    v_madda(vu, 30, VFZ(8));                    /* 027 ; SQ.xyz vf03, 0(vi03) */
    v_sq(vu, VXYZ, 3, VI(3) + 0);
    v_madd(vu, VXYZW, 8, 31, VFW(8));           /* 028 MADDw vf08 */
    v_mulbc(vu, VXYZW, 4, 4, VFZ(5));           /* 029 MULz vf04 */
    v_mulbc(vu, VXY, 5, 5, VFZ(5));             /* 02A MULz.xy vf05 ; SQ vf02, 2(vi03) */
    v_sq(vu, VXYZW, 2, VI(3) + 2);
    v_addbc(vu, VZ, 7, 0, vu->q);               /* 02D ADDq.z vf07 */
    v_ftoi(vu, VXYZW, 4, 4, 4);                 /* 02E FTOI4 vf04 ; DIV Q, vf00w, vf08w */
    v_div1(vu, VFW(8));
    v_sq(vu, VXYZ, 5, VI(10) + 0);              /* 02F SQ.xyz vf05, 0(vi10) */
    v_mulbc(vu, VXYZW, 6, 6, VFZ(7));           /* 031 MULz vf06 */
    v_mulbc(vu, VXY, 7, 7, VFZ(7));             /* 032 MULz.xy vf07 ; SQ vf04, 2(vi10) */
    v_sq(vu, VXYZW, 4, VI(10) + 2);
    v_addbc(vu, VZ, 9, 0, vu->q);               /* 035 ADDq.z vf09 */
    v_ftoi(vu, VXYZW, 6, 6, 4);                 /* 036 FTOI4 vf06 */
    v_sq(vu, VXYZ, 7, VI(11) + 0);              /* 037 SQ.xyz vf07, 0(vi11) */
    v_mulbc(vu, VXYZW, 8, 8, VFZ(9));           /* 039 MULz vf08 */
    v_mulbc(vu, VXY, 9, 9, VFZ(9));             /* 03A MULz.xy vf09 ; SQ vf06, 2(vi11) */
    v_sq(vu, VXYZW, 6, VI(11) + 2);
    v_ftoi(vu, VXYZW, 8, 8, 4);                 /* 03D FTOI4 vf08 */
    v_sq(vu, VXYZ, 9, VI(12) + 0);              /* 03E SQ.xyz vf09, 0(vi12) */
    v_sq(vu, VXYZW, 8, VI(12) + 2);             /* 041 SQ vf08, 2(vi12) */
    vu->xgkick(vu, (unsigned short)VI(4));      /* 045 XGKICK vi04 */
    /* 04A E bit, 04B NOP */
    return;

L_0x04C:
    /* 04C B 0x003, 04D NOP (delay) */
    goto L_0x003;
}

/* 0x003FFF70, 0x310 bytes. VU1 block (func_001CC880): three after-image quads along a line.
 * mem 0-3 screen matrix, mem 4-7 clip matrix, mem 8-10 three rows of a local matrix (sent by the
 * caller); input: +0 colour control (w = alpha, y = alpha step), +1 position vf23, +2 step vf19,
 * +9 the GIF tag, four corners of 3 quadwords from +10 (ST, colour ints, position). For three
 * passes: the local matrix with translation vf23 is combined with the screen matrix, the four
 * corners are transformed and divided (STQ + 12.4 position, w = 0xFFF), the colour's alpha is
 * scaled by vf01.w; vf23 is clip-tested (clip matrix) and the quad is kicked only when inside.
 * Each pass writes its packet 13 quadwords further (vi09) and steps vf23 += vf19,
 * alpha -= vf01.y. Entries: 0 (nothing), 3 (draw), 0x5B (B 0x003). */
void vu1_block_003FFF70(Vu1 *vu, int entry)
{
    float qa;
    int t;

    switch (entry) {
    case 0x000: goto L_0x000;
    case 0x003: goto L_0x003;
    case 0x05B: goto L_0x05B;
    default: return;
    }

L_0x000:
    /* 0x000-0x002: NOP, E bit at 0x001 */
    return;

L_0x003:
    VI(2) = (short)vu->xtop(vu);                /* 003 XTOP vi02 */
    VI(3) = 3;                                  /* 004 IADDIU vi03, vi00, 3 */
    v_lq(vu, VXYZW, 20, 8);                     /* 005-007 LQ vf20-22, 8-10(vi00) */
    v_lq(vu, VXYZW, 21, 9);
    v_lq(vu, VXYZW, 22, 10);
    v_lq(vu, VXYZW, 28, 0);                     /* 008-00B LQ vf28-31, 0-3(vi00) */
    v_lq(vu, VXYZW, 29, 1);
    v_lq(vu, VXYZW, 30, 2);
    v_lq(vu, VXYZW, 31, 3);
    v_mula(vu, 28, VFX(20));                    /* 00C ; LQ vf01, 0(vi02) */
    v_lq(vu, VXYZW, 1, VI(2) + 0);
    v_madda(vu, 29, VFY(20));                   /* 00D ; LQ vf02, 9(vi02) */
    v_lq(vu, VXYZW, 2, VI(2) + 9);
    v_madda(vu, 30, VFZ(20));                   /* 00E ; LQ vf19, 2(vi02) */
    v_lq(vu, VXYZW, 19, VI(2) + 2);
    v_madd(vu, VXYZW, 12, 31, VFW(20));         /* 00F MADDw vf12 ; LQ vf23, 1(vi02) */
    v_lq(vu, VXYZW, 23, VI(2) + 1);
    v_mula(vu, 28, VFX(21));                    /* 010 ; LQ vf24, 4(vi00) */
    v_lq(vu, VXYZW, 24, 4);
    v_madda(vu, 29, VFY(21));                   /* 011 ; LQ vf25, 5 */
    v_lq(vu, VXYZW, 25, 5);
    v_madda(vu, 30, VFZ(21));                   /* 012 ; LQ vf26, 6 */
    v_lq(vu, VXYZW, 26, 6);
    v_madd(vu, VXYZW, 13, 31, VFW(21));         /* 013 MADDw vf13 ; LQ vf27, 7 */
    v_lq(vu, VXYZW, 27, 7);
    v_mula(vu, 28, VFX(22));                    /* 014 ; IADDIU vi04, vi02, 9 */
    VI(4) = (short)(VI(2) + 9);
    v_madda(vu, 29, VFY(22));                   /* 015 ; IADDIU vi05, vi04, 1 */
    VI(5) = (short)(VI(4) + 1);
    v_madda(vu, 30, VFZ(22));                   /* 016 ; IADDIU vi06, vi05, 3 */
    VI(6) = (short)(VI(5) + 3);
    v_madd(vu, VXYZW, 14, 31, VFW(22));         /* 017 MADDw vf14 ; LQ vf11, 1(vi05) */
    v_lq(vu, VXYZW, 11, VI(5) + 1);
    VI(7) = (short)(VI(6) + 3);                 /* 018 IADDIU vi07, vi06, 3 */
    VI(8) = (short)(VI(7) + 3);                 /* 019 IADDIU vi08, vi07, 3 */
    VI(9) = (short)(VI(4) + 0xD);               /* 01A IADDIU vi09, vi04, 0xD */

L_0x01B:
    v_itof(vu, VXYZW, 11, 11, 0);               /* 01B ITOF0 vf11 ; LQ vf03, 2(vi05) */
    v_lq(vu, VXYZW, 3, VI(5) + 2);
    v_mula(vu, 28, VFX(23));                    /* 01C ; LQ vf04, 2(vi06) */
    v_lq(vu, VXYZW, 4, VI(6) + 2);
    v_madda(vu, 29, VFY(23));                   /* 01D ; LQ vf05, 2(vi07) */
    v_lq(vu, VXYZW, 5, VI(7) + 2);
    v_madda(vu, 30, VFZ(23));                   /* 01E ; LQ vf06, 2(vi08) */
    v_lq(vu, VXYZW, 6, VI(8) + 2);
    v_madd(vu, VXYZW, 15, 31, VFW(23));         /* 01F MADDw vf15 ; IADDIU vi10, vi09, 1 */
    VI(10) = (short)(VI(9) + 1);
    v_mulbc(vu, VW, 11, 11, VFW(1));            /* 020 MULw.w vf11, vf11, vf01w ; IADDIU vi11 */
    VI(11) = (short)(VI(10) + 3);
    v_mula(vu, 12, VFX(3));                     /* 021 ; IADDIU vi12, vi11, 3 */
    VI(12) = (short)(VI(11) + 3);
    v_madda(vu, 13, VFY(3));                    /* 022 ; IADDIU vi13, vi12, 3 */
    VI(13) = (short)(VI(12) + 3);
    v_madda(vu, 14, VFZ(3));                    /* 023 ; IADDIU vi15, vi00, 0xFFF */
    VI(15) = 0xFFF;
    v_madd(vu, VXYZW, 3, 15, VFW(3));           /* 024 MADDw vf03 ; SQ vf02, 0(vi09) */
    v_sq(vu, VXYZW, 2, VI(9) + 0);
    v_ftoi(vu, VXYZW, 11, 11, 0);               /* 025 FTOI0 vf11 ; LQ vf07, 0(vi05) */
    v_lq(vu, VXYZW, 7, VI(5) + 0);
    v_mula(vu, 12, VFX(4));                     /* 026 ; LQ vf08, 0(vi06) */
    v_lq(vu, VXYZW, 8, VI(6) + 0);
    v_madda(vu, 13, VFY(4));                    /* 027 ; LQ vf09, 0(vi07) */
    v_lq(vu, VXYZW, 9, VI(7) + 0);
    v_madda(vu, 14, VFZ(4));                    /* 028 ; DIV Q, vf00w, vf03w */
    v_div1(vu, VFW(3));
    v_madd(vu, VXYZW, 4, 15, VFW(4));           /* 029 MADDw vf04 ; LQ vf10, 0(vi08) */
    v_lq(vu, VXYZW, 10, VI(8) + 0);
    v_mula(vu, 12, VFX(5));                     /* 02A ; ISW.w vi15, 2(vi10) */
    v_isw(vu, VW, VI(15), VI(10) + 2);
    v_madda(vu, 13, VFY(5));                    /* 02B ; ISW.w vi15, 2(vi11) */
    v_isw(vu, VW, VI(15), VI(11) + 2);
    v_madda(vu, 14, VFZ(5));                    /* 02C ; ISW.w vi15, 2(vi12) */
    v_isw(vu, VW, VI(15), VI(12) + 2);
    v_madd(vu, VXYZW, 5, 15, VFW(5));           /* 02D MADDw vf05 ; ISW.w vi15, 2(vi13) */
    v_isw(vu, VW, VI(15), VI(13) + 2);
    /* The DIVs here overlap: each ADDq reads the Q of the DIV before the latest one (the new DIV
     * is still running), so the previous Q is kept in qa. */
    v_mula(vu, 12, VFX(6));                     /* 02E ; DIV Q, vf00w, vf04w */
    qa = vu->q;
    v_div1(vu, VFW(4));
    v_addbc(vu, VZ, 7, 0, qa);                  /* 02F ADDq.z vf07 (Q of 028) ; SQ vf11, 1(vi10) */
    v_sq(vu, VXYZW, 11, VI(10) + 1);
    v_madda(vu, 13, VFY(6));                    /* 030 ; SQ vf11, 1(vi11) */
    v_sq(vu, VXYZW, 11, VI(11) + 1);
    v_madda(vu, 14, VFZ(6));                    /* 031 ; SQ vf11, 1(vi12) */
    v_sq(vu, VXYZW, 11, VI(12) + 1);
    v_madd(vu, VXYZW, 6, 15, VFW(6));           /* 032 MADDw vf06 ; SQ vf11, 1(vi13) */
    v_sq(vu, VXYZW, 11, VI(13) + 1);
    v_mulbc(vu, VXYZW, 3, 3, VFZ(7));           /* 033 MULz vf03, vf03, vf07z */
    v_mulbc(vu, VXY, 7, 7, VFZ(7));             /* 034 MULz.xy vf07 ; DIV Q, vf00w, vf05w */
    qa = vu->q;
    v_div1(vu, VFW(5));
    v_addbc(vu, VZ, 8, 0, qa);                  /* 035 ADDq.z vf08 (Q of 02E) */
    v_mula(vu, 24, VFX(23));                    /* 036 MULAx ACC, vf24, vf23x */
    v_ftoi(vu, VXYZW, 3, 3, 4);                 /* 037 FTOI4 vf03 */
    v_madda(vu, 25, VFY(23));                   /* 038 ; SQ vf07, 0(vi10) */
    v_sq(vu, VXYZW, 7, VI(10) + 0);
    v_madda(vu, 26, VFZ(23));                   /* 039 */
    v_madd(vu, VXYZW, 18, 27, VFW(23));         /* 03A MADDw vf18 (vf23 in clip space) */
    v_mulbc(vu, VXYZW, 4, 4, VFZ(8));           /* 03B MULz vf04 ; SQ.xyz vf03, 2(vi10) */
    v_sq(vu, VXYZ, 3, VI(10) + 2);
    v_mulbc(vu, VXY, 8, 8, VFZ(8));             /* 03C MULz.xy vf08 ; DIV Q, vf00w, vf06w */
    qa = vu->q;
    v_div1(vu, VFW(6));
    v_addbc(vu, VZ, 9, 0, qa);                  /* 03D ADDq.z vf09 (Q of 034) */
    v_clip(vu, 18, VFW(18));                    /* 03E CLIPw.xyz vf18, vf18w */
    v_ftoi(vu, VXYZW, 4, 4, 4);                 /* 03F FTOI4 vf04 */
    v_sq(vu, VXYZW, 8, VI(11) + 0);             /* 040 SQ vf08, 0(vi11) */
    v_mulbc(vu, VXYZW, 5, 5, VFZ(9));           /* 041 MULz vf05 */
    v_mulbc(vu, VXY, 9, 9, VFZ(9));             /* 042 MULz.xy vf09 ; FCAND vi01, 0x3F */
    VI(1) = (vu->clip & 0x3F) ? 1 : 0;
    v_addbc(vu, VZ, 10, 0, vu->q);              /* 043 ADDq.z vf10 (Q of 03C) ; SQ.xyz vf04, 2(vi11) */
    v_sq(vu, VXYZ, 4, VI(11) + 2);
    t = (VI(1) != 0);                           /* 044 IBNE vi01, vi00, 0x054 */
    v_ftoi(vu, VXYZW, 5, 5, 4);                 /* 045 (delay) FTOI4 vf05 ; LQ vf11, 1(vi05) */
    v_lq(vu, VXYZW, 11, VI(5) + 1);
    if (t)
        goto L_0x054;
    v_sq(vu, VXYZW, 9, VI(12) + 0);             /* 046 SQ vf09, 0(vi12) */
    v_mulbc(vu, VXYZW, 6, 6, VFZ(10));          /* 047 MULz vf06 */
    v_mulbc(vu, VXY, 10, 10, VFZ(10));          /* 048 MULz.xy vf10 */
    v_sq(vu, VXYZ, 5, VI(12) + 2);              /* 049 SQ.xyz vf05, 2(vi12) */
    v_ftoi(vu, VXYZW, 6, 6, 4);                 /* 04B FTOI4 vf06 */
    v_sq(vu, VXYZW, 10, VI(13) + 0);            /* 04C SQ vf10, 0(vi13) */
    v_sq(vu, VXYZ, 6, VI(13) + 2);              /* 04F SQ.xyz vf06, 2(vi13) */
    vu->xgkick(vu, (unsigned short)VI(9));      /* 053 XGKICK vi09 */

L_0x054:
    v_add(vu, VXYZW, 23, 23, 19);               /* 054 ADD vf23, vf23, vf19 ; ISUBIU vi03, vi03, 1 */
    VI(3) = (short)(VI(3) - 1);
    v_subbc(vu, VW, 1, 1, VFY(1));              /* 055 SUBy.w vf01, vf01, vf01y */
    t = (VI(3) != 0);                           /* 056 IBNE vi03, vi00, 0x01B */
    VI(9) = (short)(VI(9) + 0xD);               /* 057 (delay) IADDIU vi09, vi09, 0xD */
    if (t)
        goto L_0x01B;
    /* 058 NOP, 059 E bit, 05A NOP */
    return;

L_0x05B:
    /* 05B B 0x003, 05C NOP (delay) */
    goto L_0x003;
}

/* 0x00400280, 0x230 bytes. VU1 block (func_001CCAE0): sixteen 2D quads (screen space, no
 * transform). Input: +0 colour control (w = alpha, y = alpha step), +1 position offset vf23 (xy),
 * +2 step vf19, +9 the GIF tag, four corners of 3 quadwords from +10 (ST, colour ints,
 * position). For each of 16 passes: corners xy += vf23 + mem 0 (screen offset), z kept as is
 * (stored before the conversion), x/y in 12.4, w = 0xFFF; the colour's alpha is scaled by
 * vf01.w; the packet (13 quadwords further each pass) is kicked; then vf23 += vf19 and
 * alpha -= vf01.y. Entries: 0 (nothing), 3 (draw), 0x3E (B 0x003). */
void vu1_block_00400280(Vu1 *vu, int entry)
{
    int t;

    switch (entry) {
    case 0x000: goto L_0x000;
    case 0x003: goto L_0x003;
    case 0x03E: goto L_0x03E;
    default: return;
    }

L_0x000:
    /* 0x000-0x002: NOP, E bit at 0x001 */
    return;

L_0x003:
    VI(2) = (short)vu->xtop(vu);                /* 003 XTOP vi02 */
    VI(3) = 0x10;                               /* 004 IADDIU vi03, vi00, 0x10 */
    v_lq(vu, VXYZW, 1, VI(2) + 0);              /* 005 LQ vf01, 0(vi02) */
    v_lq(vu, VXYZW, 2, VI(2) + 9);              /* 006 LQ vf02, 9(vi02) */
    v_lq(vu, VXYZW, 18, 0);                     /* 007 LQ vf18, 0(vi00) */
    v_lq(vu, VXYZW, 19, VI(2) + 2);             /* 008 LQ vf19, 2(vi02) */
    v_lq(vu, VXYZW, 23, VI(2) + 1);             /* 009 LQ vf23, 1(vi02) */
    VI(4) = (short)(VI(2) + 9);                 /* 00A IADDIU vi04, vi02, 9 */
    VI(5) = (short)(VI(4) + 1);                 /* 00B IADDIU vi05, vi04, 1 */
    VI(6) = (short)(VI(5) + 3);                 /* 00C IADDIU vi06, vi05, 3 */
    VI(7) = (short)(VI(6) + 3);                 /* 00D IADDIU vi07, vi06, 3 */
    v_lq(vu, VXYZW, 11, VI(5) + 1);             /* 00E LQ vf11, 1(vi05) */
    VI(8) = (short)(VI(7) + 3);                 /* 00F IADDIU vi08, vi07, 3 */
    VI(9) = (short)(VI(4) + 0xD);               /* 010 IADDIU vi09, vi04, 0xD */
    VI(15) = 0xFFF;                             /* 011 IADDIU vi15, vi00, 0xFFF */

L_0x012:
    v_itof(vu, VXYZW, 11, 11, 0);               /* 012 ITOF0 vf11 ; LQ vf03, 2(vi05) */
    v_lq(vu, VXYZW, 3, VI(5) + 2);
    v_lq(vu, VXYZW, 4, VI(6) + 2);              /* 013 LQ vf04, 2(vi06) */
    v_lq(vu, VXYZW, 5, VI(7) + 2);              /* 014 LQ vf05, 2(vi07) */
    v_lq(vu, VXYZW, 6, VI(8) + 2);              /* 015 LQ vf06, 2(vi08) */
    v_mulbc(vu, VW, 11, 11, VFW(1));            /* 016 MULw.w vf11, vf11, vf01w ; IADDIU vi10, vi09, 1 */
    VI(10) = (short)(VI(9) + 1);
    v_add(vu, VXY, 3, 3, 23);                   /* 017 ADD.xy vf03, vf03, vf23 ; IADDIU vi11 */
    VI(11) = (short)(VI(10) + 3);
    v_add(vu, VXY, 4, 4, 23);                   /* 018 ; IADDIU vi12 */
    VI(12) = (short)(VI(11) + 3);
    v_add(vu, VXY, 5, 5, 23);                   /* 019 ; IADDIU vi13 */
    VI(13) = (short)(VI(12) + 3);
    v_ftoi(vu, VXYZW, 11, 11, 0);               /* 01A FTOI0 vf11 ; LQ vf07, 0(vi05) */
    v_lq(vu, VXYZW, 7, VI(5) + 0);
    v_add(vu, VXY, 6, 6, 23);                   /* 01B ; LQ vf08, 0(vi06) */
    v_lq(vu, VXYZW, 8, VI(6) + 0);
    v_add(vu, VXY, 3, 3, 18);                   /* 01C ADD.xy vf03, vf03, vf18 ; LQ vf09, 0(vi07) */
    v_lq(vu, VXYZW, 9, VI(7) + 0);
    v_add(vu, VXY, 4, 4, 18);                   /* 01D ; LQ vf10, 0(vi08) */
    v_lq(vu, VXYZW, 10, VI(8) + 0);
    v_add(vu, VXY, 5, 5, 18);                   /* 01E ; SQ vf11, 1(vi10) */
    v_sq(vu, VXYZW, 11, VI(10) + 1);
    v_add(vu, VXY, 6, 6, 18);                   /* 01F ; SQ vf02, 0(vi09) */
    v_sq(vu, VXYZW, 2, VI(9) + 0);
    v_sq(vu, VZ, 3, VI(10) + 2);                /* 020-023 SQ.z vf03-06, 2(vi10-13) */
    v_sq(vu, VZ, 4, VI(11) + 2);
    v_sq(vu, VZ, 5, VI(12) + 2);
    v_sq(vu, VZ, 6, VI(13) + 2);
    v_ftoi(vu, VXYZW, 3, 3, 4);                 /* 024 FTOI4 vf03 ; SQ vf11, 1(vi11) */
    v_sq(vu, VXYZW, 11, VI(11) + 1);
    v_ftoi(vu, VXYZW, 4, 4, 4);                 /* 025 FTOI4 vf04 ; SQ vf11, 1(vi12) */
    v_sq(vu, VXYZW, 11, VI(12) + 1);
    v_ftoi(vu, VXYZW, 5, 5, 4);                 /* 026 FTOI4 vf05 ; SQ vf11, 1(vi13) */
    v_sq(vu, VXYZW, 11, VI(13) + 1);
    v_ftoi(vu, VXYZW, 6, 6, 4);                 /* 027 FTOI4 vf06 ; ISW.w vi15, 2(vi10) */
    v_isw(vu, VW, VI(15), VI(10) + 2);
    v_isw(vu, VW, VI(15), VI(11) + 2);          /* 028-02A ISW.w vi15, 2(vi11-13) */
    v_isw(vu, VW, VI(15), VI(12) + 2);
    v_isw(vu, VW, VI(15), VI(13) + 2);
    v_sq(vu, VXY, 3, VI(10) + 2);               /* 02B-02E SQ.xy vf03-06, 2(vi10-13) */
    v_sq(vu, VXY, 4, VI(11) + 2);
    v_sq(vu, VXY, 5, VI(12) + 2);
    v_sq(vu, VXY, 6, VI(13) + 2);
    v_sq(vu, VXYZW, 7, VI(10) + 0);             /* 02F-032 SQ vf07-10, 0(vi10-13) */
    v_sq(vu, VXYZW, 8, VI(11) + 0);
    v_sq(vu, VXYZW, 9, VI(12) + 0);
    v_sq(vu, VXYZW, 10, VI(13) + 0);
    v_lq(vu, VXYZW, 11, VI(5) + 1);             /* 034 LQ vf11, 1(vi05) */
    VI(3) = (short)(VI(3) - 1);                 /* 035 ISUBIU vi03, vi03, 1 */
    vu->xgkick(vu, (unsigned short)VI(9));      /* 036 XGKICK vi09 */
    v_subbc(vu, VW, 1, 1, VFY(1));              /* 039 SUBy.w vf01, vf01, vf01y ; IBNE vi03, vi00, 0x012 */
    t = (VI(3) != 0);
    v_add(vu, VXYZW, 23, 23, 19);               /* 03A (delay) ADD vf23, vf23, vf19 ; IADDIU vi09, vi09, 0xD */
    VI(9) = (short)(VI(9) + 0xD);
    if (t)
        goto L_0x012;
    /* 03B NOP, 03C E bit, 03D NOP */
    return;

L_0x03E:
    /* 03E B 0x003, 03F NOP (delay) */
    goto L_0x003;
}

/* 0x004004B0, 0x3C0 bytes. VU1 block (func_002AE090, object effects): a GIF packet of NLOOP
 * vertices. mem 0-3 screen matrix, mem 4-7 clip matrix (camera +0x100 / +0xC0), mem 8 control
 * (x = normal vertex w word, y = the same with ADC set, w = alpha scale), mem 19-22 the effect's
 * local matrix, mem 24 the GIF tag (copied to the output start, NLOOP = its low 14 bits); input
 * vertices of 3 quadwords from mem 25 (ST, colour ints, position), output from XTOP + 1. Each
 * vertex: position through the local matrix, then screen (divided by w, STQ) and clip (clip
 * test); alpha scaled; stored with w word = mem 8.x. A vertex outside the clip volume and the two
 * after it get w word = mem 8.y (ADC: no triangle drawn) via the counter vi07. Then the packet is
 * kicked. Entries: 0 (nothing), 3 (draw), 0x70 (B 0x003). */
void vu1_block_004004B0(Vu1 *vu, int entry)
{
    int t;

    switch (entry) {
    case 0x000: goto L_0x000;
    case 0x003: goto L_0x003;
    case 0x070: goto L_0x070;
    default: return;
    }

L_0x000:
    /* 0x000-0x002: NOP, E bit at 0x001 */
    return;

L_0x003:
    VI(2) = (short)vu->xtop(vu);                /* 003 XTOP vi02 */
    v_lq(vu, VXYZW, 1, 24);                     /* 004 LQ vf01, 24(vi00) */
    v_lq(vu, VXYZW, 2, 8);                      /* 005 LQ vf02, 8(vi00) */
    VI(5) = (short)(VI(2) + 1);                 /* 006 IADDIU vi05, vi02, 1 */
    VI(6) = 0x19;                               /* 007 IADDIU vi06, vi00, 0x19 */
    VI(7) = 0;                                  /* 008 IADDIU vi07, vi00, 0 */
    VI(10) = VI(2);                             /* 009 IADDIU vi10, vi02, 0 */
    VI(15) = 0x3FFF;                            /* 00A IADDIU vi15, vi00, 0x3FFF */
    VI(14) = v_mtir(vu, 1, 0);                  /* 00B MTIR vi14, vf01x */
    VI(4) = (short)(VI(14) & VI(15));           /* 00C IAND vi04, vi14, vi15 (NLOOP) */
    v_lq(vu, VXYZW, 20, 19);                    /* 00D-010 LQ vf20-23, 19-22(vi00) */
    v_lq(vu, VXYZW, 21, 20);
    v_lq(vu, VXYZW, 22, 21);
    v_lq(vu, VXYZW, 23, 22);
    v_lq(vu, VXYZW, 28, 0);                     /* 011-014 LQ vf28-31, 0-3(vi00) */
    v_lq(vu, VXYZW, 29, 1);
    v_lq(vu, VXYZW, 30, 2);
    v_lq(vu, VXYZW, 31, 3);
    v_lq(vu, VXYZW, 24, 4);                     /* 015-018 LQ vf24-27, 4-7(vi00) */
    v_lq(vu, VXYZW, 25, 5);
    v_lq(vu, VXYZW, 26, 6);
    v_lq(vu, VXYZW, 27, 7);
    v_sq(vu, VXYZW, 1, VI(2) + 0);              /* 019 SQ vf01, 0(vi02) */
    VI(14) = v_mtir(vu, 2, 0);                  /* 01A MTIR vi14, vf02x */
    VI(15) = v_mtir(vu, 2, 1);                  /* 01B MTIR vi15, vf02y */

L_0x01C:
    v_lq(vu, VXYZW, 16, VI(6) + 2);             /* 01C LQ vf16, 2(vi06) */
    v_lq(vu, VXYZW, 17, VI(6) + 0);             /* 01D LQ vf17, 0(vi06) */
    v_lq(vu, VXYZW, 18, VI(6) + 1);             /* 01E LQ vf18, 1(vi06) */
    v_mtx(vu, 16, 20, 21, 22, 23, 16);          /* 020-023 vf16 = local x vf16 */
    v_itof(vu, VXYZW, 18, 18, 0);               /* 024 ITOF0 vf18 */
    v_mtx(vu, 19, 28, 29, 30, 31, 16);          /* 027-02A vf19 = screen x vf16 */
    v_mulbc(vu, VW, 18, 18, VFW(2));            /* 02B MULw.w vf18, vf18, vf02w */
    v_mtx(vu, 15, 24, 25, 26, 27, 16);          /* 02E-031 vf15 = clip x vf16 */
    v_ftoi(vu, VXYZW, 18, 18, 0);               /* 032 FTOI0 vf18 ; DIV Q, vf00w, vf19w */
    v_div1(vu, VFW(19));
    v_clip(vu, 15, VFW(15));                    /* 035 CLIPw.xyz vf15, vf15w */
    v_addbc(vu, VZ, 17, 0, vu->q);              /* 039 ADDq.z vf17, vf00, Q ; FCAND vi01, 0x3F */
    VI(1) = (vu->clip & 0x3F) ? 1 : 0;
    v_mulbc(vu, VXYZW, 19, 19, VFZ(17));        /* 03D MULz vf19, vf19, vf17z */
    v_mulbc(vu, VXY, 17, 17, VFZ(17));          /* 03E MULz.xy vf17, vf17, vf17z */
    v_ftoi(vu, VXYZW, 19, 19, 4);               /* 041 FTOI4 vf19 ; ISW.w vi14, 2(vi05) */
    v_isw(vu, VW, VI(14), VI(5) + 2);
    v_sq(vu, VXYZW, 18, VI(5) + 1);             /* 043 SQ vf18, 1(vi05) */
    v_sq(vu, VXYZW, 17, VI(5) + 0);             /* 044 SQ vf17, 0(vi05) */
    v_sq(vu, VXYZ, 19, VI(5) + 2);              /* 045 SQ.xyz vf19, 2(vi05) */
    VI(4) = (short)(VI(4) - 1);                 /* 048 IADDI vi04, vi04, -1 */
    t = (VI(1) != 0);                           /* 049 IBNE vi01, vi00, 0x053 ; 04A NOP */
    if (t)
        goto L_0x053;
    t = (VI(7) != 0);                           /* 04B IBNE vi07, vi00, 0x05D ; 04C NOP */
    if (t)
        goto L_0x05D;
    VI(6) = (short)(VI(6) + 3);                 /* 04D IADDIU vi06, vi06, 3 */
    VI(5) = (short)(VI(5) + 3);                 /* 04E IADDIU vi05, vi05, 3 */
    t = (VI(4) != 0);                           /* 04F IBNE vi04, vi00, 0x01C ; 050 NOP */
    if (t)
        goto L_0x01C;
    goto L_0x067;                               /* 051 B 0x067 ; 052 NOP */

L_0x053:
    VI(7) = 2;                                  /* 053 IADDIU vi07, vi00, 2 */
    v_isw(vu, VW, VI(15), VI(5) + 2);           /* 054 ISW.w vi15, 2(vi05) (ADC) */
    VI(6) = (short)(VI(6) + 3);                 /* 057 */
    VI(5) = (short)(VI(5) + 3);                 /* 058 */
    t = (VI(4) != 0);                           /* 059 IBNE vi04, vi00, 0x01C ; 05A NOP */
    if (t)
        goto L_0x01C;
    goto L_0x067;                               /* 05B B 0x067 ; 05C NOP */

L_0x05D:
    VI(7) = (short)(VI(7) - 1);                 /* 05D IADDI vi07, vi07, -1 */
    v_isw(vu, VW, VI(15), VI(5) + 2);           /* 05E ISW.w vi15, 2(vi05) (ADC) */
    VI(6) = (short)(VI(6) + 3);                 /* 061 */
    VI(5) = (short)(VI(5) + 3);                 /* 062 */
    t = (VI(4) != 0);                           /* 063 IBNE vi04, vi00, 0x01C ; 064 NOP */
    if (t)
        goto L_0x01C;
    /* 065 B 0x067 ; 066 NOP */

L_0x067:
    vu->xgkick(vu, (unsigned short)VI(10));     /* 067 XGKICK vi10 */
    /* 068-06D NOP, 06E E bit, 06F NOP */
    return;

L_0x070:
    /* 070 B 0x003, 071 NOP (delay) */
    goto L_0x003;
}

/* 0x00400870, 0x2D0 bytes. VU1 block (func_00208470, trails): a GIF packet of NLOOP vertices
 * with one colour. mem 0-3 screen matrix, mem 4-7 clip matrix (camera +0x100 / +0xC0), mem 8
 * control (x = normal w word, y = w word with ADC, w = alpha scale), mem 12 the GIF tag (copied
 * to the output start; NLOOP = low 14 bits), input vertices of 3 quadwords from mem 13 (ST,
 * colour ints - only the first vertex's colour is used, position), output from XTOP + 1. Same
 * per-vertex work as 0x004004B0 without the local matrix: screen (divide, STQ) and clip test;
 * a vertex outside and the two after it get the ADC w word. The next vertex is loaded during
 * the current one (software pipelined). Entries: 0 (nothing), 3 (draw), 0x53 (B 0x003). */
void vu1_block_00400870(Vu1 *vu, int entry)
{
    int t;

    switch (entry) {
    case 0x000: goto L_0x000;
    case 0x003: goto L_0x003;
    case 0x053: goto L_0x053;
    default: return;
    }

L_0x000:
    /* 0x000-0x002: NOP, E bit at 0x001 */
    return;

L_0x003:
    VI(2) = (short)vu->xtop(vu);                /* 003 XTOP vi02 */
    v_lq(vu, VXYZW, 1, 12);                     /* 004 LQ vf01, 12(vi00) */
    v_lq(vu, VXYZW, 2, 8);                      /* 005 LQ vf02, 8(vi00) */
    VI(5) = (short)(VI(2) + 1);                 /* 006 IADDIU vi05, vi02, 1 */
    VI(6) = 0xD;                                /* 007 IADDIU vi06, vi00, 0xD */
    v_lq(vu, VXYZW, 18, VI(6) + 1);             /* 008 LQ vf18, 1(vi06) */
    VI(7) = 0;                                  /* 009 IADDIU vi07, vi00, 0 */
    VI(10) = VI(2);                             /* 00A IADDIU vi10, vi02, 0 */
    VI(15) = 0x3FFF;                            /* 00B IADDIU vi15, vi00, 0x3FFF */
    v_itof(vu, VXYZW, 18, 18, 0);               /* 00C ITOF0 vf18 ; MTIR vi14, vf01x */
    VI(14) = v_mtir(vu, 1, 0);
    VI(4) = (short)(VI(14) & VI(15));           /* 00D IAND vi04, vi14, vi15 (NLOOP) */
    v_lq(vu, VXYZW, 28, 0);                     /* 00E LQ vf28, 0 */
    v_lq(vu, VXYZW, 29, 1);                     /* 00F LQ vf29, 1 */
    v_mulbc(vu, VW, 18, 18, VFW(2));            /* 010 MULw.w vf18, vf18, vf02w ; LQ vf30, 2 */
    v_lq(vu, VXYZW, 30, 2);
    v_lq(vu, VXYZW, 31, 3);                     /* 011 LQ vf31, 3 */
    v_lq(vu, VXYZW, 24, 4);                     /* 012 LQ vf24, 4 */
    v_lq(vu, VXYZW, 25, 5);                     /* 013 LQ vf25, 5 */
    v_ftoi(vu, VXYZW, 18, 18, 0);               /* 014 FTOI0 vf18 ; LQ vf26, 6 */
    v_lq(vu, VXYZW, 26, 6);
    v_lq(vu, VXYZW, 27, 7);                     /* 015 LQ vf27, 7 */
    v_sq(vu, VXYZW, 1, VI(2) + 0);              /* 016 SQ vf01, 0(vi02) */
    v_lq(vu, VXYZW, 16, VI(6) + 2);             /* 017 LQ vf16, 2(vi06) */
    v_lq(vu, VXYZW, 17, VI(6) + 0);             /* 018 LQ vf17, 0(vi06) */
    VI(14) = v_mtir(vu, 2, 0);                  /* 019 MTIR vi14, vf02x */
    VI(15) = v_mtir(vu, 2, 1);                  /* 01A MTIR vi15, vf02y */

L_0x01B:
    v_mula(vu, 28, VFX(16));                    /* 01B ; IADDIU vi11, vi06, 3 */
    VI(11) = (short)(VI(6) + 3);
    v_madda(vu, 29, VFY(16));                   /* 01C ; SQ vf18, 1(vi05) */
    v_sq(vu, VXYZW, 18, VI(5) + 1);
    v_madda(vu, 30, VFZ(16));                   /* 01D */
    v_madd(vu, VXYZW, 19, 31, VFW(16));         /* 01E MADDw vf19 (screen) */
    v_mula(vu, 24, VFX(16));                    /* 021 */
    v_madda(vu, 25, VFY(16));                   /* 022 ; DIV Q, vf00w, vf19w */
    v_div1(vu, VFW(19));
    v_madda(vu, 26, VFZ(16));                   /* 023 */
    v_madd(vu, VXYZW, 15, 27, VFW(16));         /* 024 MADDw vf15 (clip) */
    v_clip(vu, 15, VFW(15));                    /* 028 CLIPw.xyz vf15, vf15w ; LQ vf16, 2(vi11) */
    v_lq(vu, VXYZW, 16, VI(11) + 2);
    v_addbc(vu, VZ, 17, 0, vu->q);              /* 029 ADDq.z vf17, vf00, Q */
    VI(1) = (vu->clip & 0x3F) ? 1 : 0;          /* 02C FCAND vi01, 0x3F */
    v_mulbc(vu, VXYZW, 19, 19, VFZ(17));        /* 02D MULz vf19, vf19, vf17z */
    v_mulbc(vu, VXY, 17, 17, VFZ(17));          /* 02E MULz.xy vf17, vf17, vf17z */
    v_ftoi(vu, VXYZW, 19, 19, 4);               /* 031 FTOI4 vf19 ; ISW.w vi14, 2(vi05) */
    v_isw(vu, VW, VI(14), VI(5) + 2);
    v_sq(vu, VXYZW, 17, VI(5) + 0);             /* 032 SQ vf17, 0(vi05) */
    VI(4) = (short)(VI(4) - 1);                 /* 033 IADDI vi04, vi04, -1 */
    v_sq(vu, VXYZ, 19, VI(5) + 2);              /* 035 SQ.xyz vf19, 2(vi05) */
    v_lq(vu, VXYZW, 17, VI(11) + 0);            /* 036 LQ vf17, 0(vi11) */
    t = (VI(1) != 0);                           /* 037 IBNE vi01, vi00, 0x03F ; 038 NOP */
    if (t)
        goto L_0x03F;
    t = (VI(7) != 0);                           /* 039 IBNE vi07, vi00, 0x046 */
    VI(6) = (short)(VI(6) + 3);                 /* 03A (delay) IADDIU vi06, vi06, 3 */
    if (t)
        goto L_0x046;
    t = (VI(4) != 0);                           /* 03B IBNE vi04, vi00, 0x01B */
    VI(5) = (short)(VI(5) + 3);                 /* 03C (delay) IADDIU vi05, vi05, 3 */
    if (t)
        goto L_0x01B;
    goto L_0x04D;                               /* 03D B 0x04D ; 03E NOP */

L_0x03F:
    v_isw(vu, VW, VI(15), VI(5) + 2);           /* 03F ISW.w vi15, 2(vi05) (ADC) */
    VI(7) = 2;                                  /* 040 IADDIU vi07, vi00, 2 */
    VI(6) = (short)(VI(6) + 3);                 /* 041 IADDIU vi06, vi06, 3 */
    t = (VI(4) != 0);                           /* 042 IBNE vi04, vi00, 0x01B */
    VI(5) = (short)(VI(5) + 3);                 /* 043 (delay) IADDIU vi05, vi05, 3 */
    if (t)
        goto L_0x01B;
    goto L_0x04D;                               /* 044 B 0x04D ; 045 NOP */

L_0x046:
    v_isw(vu, VW, VI(15), VI(5) + 2);           /* 046 ISW.w vi15, 2(vi05) (ADC) */
    VI(7) = (short)(VI(7) - 1);                 /* 047 IADDI vi07, vi07, -1 */
    t = (VI(4) != 0);                           /* 049 IBNE vi04, vi00, 0x01B */
    VI(5) = (short)(VI(5) + 3);                 /* 04A (delay) IADDIU vi05, vi05, 3 */
    if (t)
        goto L_0x01B;
    /* 04B B 0x04D ; 04C NOP */

L_0x04D:
    vu->xgkick(vu, (unsigned short)VI(10));     /* 04D XGKICK vi10 */
    /* 04E-050 NOP, 051 E bit, 052 NOP */
    return;

L_0x053:
    /* 053 B 0x003, 054 NOP (delay) */
    goto L_0x003;
}
