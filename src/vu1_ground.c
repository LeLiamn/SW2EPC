/*
 * vu1_ground.c - VU1 microprograms: the stage ground's quads (transform, fog, depth fade,
 * clipping against five planes, projection and GIF packets for the GS).
 *
 * Translated by hand from the VU1 microcode in the executable's DMA list (see src/vu1_state.h for
 * the model). Not used by the build: the PS2 runs the real microcode and the PC port runs it
 * through its own VU1 emulation; this is the readable C form of what the programs do.
 */

#define SW2E_FILE_VU1_GROUND_C
#include "vu1_state.h"

/* Raw copies (LQ, SQ, MFIR, ITOF, FTOI) go through int views so the bits stay as they are.
 * A vector value: register reads are copies, so every instruction reads all its sources before
 * it writes its destination (the VU's behaviour within one instruction). */
typedef struct {
    float c[4];
} Vec;

/* vfN (vf0 reads as (0, 0, 0, 1)) */
static Vec rd(Vu1 *vu, int n)
{
    Vec r;
    int k;

    for (k = 0; k < 4; k++)
        r.c[k] = n == 0 ? (k == 3 ? 1.0f : 0.0f) : vu->vf[n][k];
    return r;
}

/* broadcast field: vfN.c in all four components */
static Vec bc(Vu1 *vu, int n, int c)
{
    Vec r = rd(vu, n);
    int k;

    for (k = 0; k < 4; k++)
        r.c[k] = r.c[c];
    return r;
}

/* broadcast Q */
static Vec bq(Vu1 *vu)
{
    Vec r;
    int k;

    for (k = 0; k < 4; k++)
        r.c[k] = vu->q;
    return r;
}

/* the ACC */
static Vec acc(Vu1 *vu)
{
    Vec r;

    int k;

    for (k = 0; k < 4; k++)
        r.c[k] = vu->acc[k];
    return r;
}

/* vfN.dest = r (vf0 is never written) */
static void wr(Vu1 *vu, int n, int dest, Vec r)
{
    int k;

    if (n == 0)
        return;
    for (k = 0; k < 4; k++)
        if (dest & (8 >> k))
            vu->vf[n][k] = r.c[k];
}

/* ACC.dest = r */
static void wracc(Vu1 *vu, int dest, Vec r)
{
    int k;

    for (k = 0; k < 4; k++)
        if (dest & (8 >> k))
            vu->acc[k] = r.c[k];
}

static Vec vadd(Vec a, Vec b)
{
    int k;

    for (k = 0; k < 4; k++)
        a.c[k] += b.c[k];
    return a;
}

static Vec vsub(Vec a, Vec b)
{
    int k;

    for (k = 0; k < 4; k++)
        a.c[k] -= b.c[k];
    return a;
}

static Vec vmul(Vec a, Vec b)
{
    int k;

    for (k = 0; k < 4; k++)
        a.c[k] *= b.c[k];
    return a;
}

/* MADD / MADDA: ACC + a * b */
static Vec vmadd(Vu1 *vu, Vec a, Vec b)
{
    int k;

    for (k = 0; k < 4; k++)
        a.c[k] = vu->acc[k] + a.c[k] * b.c[k];
    return a;
}

static Vec vmin(Vec a, Vec b)
{
    int k;

    for (k = 0; k < 4; k++)
        a.c[k] = a.c[k] < b.c[k] ? a.c[k] : b.c[k];
    return a;
}

static Vec vmax(Vec a, Vec b)
{
    int k;

    for (k = 0; k < 4; k++)
        a.c[k] = a.c[k] > b.c[k] ? a.c[k] : b.c[k];
    return a;
}

static Vec vabs(Vec a)
{
    int k;

    for (k = 0; k < 4; k++)
        a.c[k] = a.c[k] < 0.0f ? -a.c[k] : a.c[k];
    return a;
}

/* ITOF0: the components' bits read as integers, converted to floats */
static Vec vitof0(Vec a)
{
    int k, v;

    for (k = 0; k < 4; k++) {
        v = *(int *)&a.c[k];
        a.c[k] = (float)v;
    }
    return a;
}

/* FTOI0 (scale 1) / FTOI4 (scale 16): truncated toward zero and saturated, the integers' bits
 * stored in the components */
static Vec vftoi(Vec a, float scale)
{
    int k, v;
    float f;

    for (k = 0; k < 4; k++) {
        f = a.c[k] * scale;
        if (f >= 2147483647.0f)
            v = 0x7FFFFFFF;
        else if (f <= -2147483648.0f)
            v = (int)0x80000000u;
        else
            v = (int)f;
        *(int *)&a.c[k] = v;
    }
    return a;
}

/* CLIP: the clip flags move up by 6 and get this vertex's bits (+x -x +y -y +z -z, against
 * |w|) in bits 0-5; the register keeps the last four results (24 bits). */
static void vclip(Vu1 *vu, Vec s, float w)
{
    unsigned int f = 0;

    w = w < 0.0f ? -w : w;
    if (s.c[0] > w)
        f |= 0x01;
    if (s.c[0] < -w)
        f |= 0x02;
    if (s.c[1] > w)
        f |= 0x04;
    if (s.c[1] < -w)
        f |= 0x08;
    if (s.c[2] > w)
        f |= 0x10;
    if (s.c[2] < -w)
        f |= 0x20;
    vu->clip = ((vu->clip << 6) | f) & 0xFFFFFF;
}

/* LQ / LQI: vfN.dest = the quadword at qaddr (raw bits) */
static void lq(Vu1 *vu, int n, int dest, int qaddr)
{
    float *m = VU_MEM(vu, qaddr);
    int k;

    if (n == 0)
        return;
    for (k = 0; k < 4; k++)
        if (dest & (8 >> k))
            *(int *)&vu->vf[n][k] = *(int *)&m[k];
}

/* SQ / SQI: the quadword at qaddr.dest = vfN (raw bits) */
static void sq(Vu1 *vu, int n, int dest, int qaddr)
{
    float *m = VU_MEM(vu, qaddr);
    Vec r = rd(vu, n);
    int k;

    for (k = 0; k < 4; k++)
        if (dest & (8 >> k))
            *(int *)&m[k] = *(int *)&r.c[k];
}

/* MFIR: vfN.dest = the sign-extended integer register (as integer bits) */
static void mfir(Vu1 *vu, int n, int dest, int v)
{
    int k;

    if (n == 0)
        return;
    for (k = 0; k < 4; k++)
        if (dest & (8 >> k))
            *(int *)&vu->vf[n][k] = v;
}

/* 0x003F9680, 0x1910 bytes. VU1 block sent by func_00200AB0 (the stage ground). Entry `entry` is
 * the micro address the VIF starts at (0 for MSCAL 0, or the pair after an E bit for MSCNT).
 *
 * MSCAL 0 (0x000-0x00E) loads the 13 constant quadwords func_00200AB0 uploads at VU address 0:
 * vf01-vf04 the camera's view x screen matrix (to clip space), vf05-vf08 its screen matrix, vf10
 * the ground's fog values (x scale, y = 255 + near * scale, z far, w 255), vf09 the ground's
 * fade values (x alpha scale, z the q written into STQ, w the fade start depth), vf12 the GIF tag
 * of a clipped polygon (triangle fan, nloop filled in), vf13 the GIF tag of a whole quad
 * (triangle strip, EOP, nloop 4), vf11 the constant vector 0x0040CFE0 (xyz position scale,
 * w texture coordinate scale).
 *
 * MSCNT (0x00F) draws one ground quad whose 12 quadwords the VIF unpacked at TOP: 4 texture
 * coordinates (integers), 4 colours, 4 positions (integers). The program scales the coordinates
 * and positions, transforms the positions to clip space, fades the colours' alpha with depth
 * (stored back in place), then clip-tests the 4 vertices:
 * - all inside: projects them and sends a 4-vertex triangle strip (0x2B7);
 * - all behind the near plane (-z): sends an empty packet (just the tag with EOP);
 * - else (0x063) clips the triangles (0,1,2) and (1,2,3) one after the other against the -z,
 *   -y, +x, +y and -x planes (Sutherland-Hodgman, ping-pong between the polygon buffers
 *   TOP+0x1B2 and TOP+0x1D0, 3 quadwords per vertex: st, colour, position), then projects the
 *   result as a triangle fan with its own GIF tag (vf12 + nloop), into the output buffer at
 *   TOP+0xD9 (GIF tag) which may switch to the second buffer TOP+0x146 when it fills up.
 * Every vertex is sent as STQ (st * q, q), RGBA (integers) and XYZF2 (FTOI4 of the screen
 * position, F = the fog value clamped to 0-255). */
void vu1_block_003F9680(Vu1 *vu, int entry)
{
    int br;

    switch (entry) {
    case 0x000:
        goto L_0x000;
    case 0x00F:
        goto L_0x00F;
    default:
        return;
    }

    /* MSCAL 0: the constants (see above). */
L_0x000:
    /* 000  NOP                            ; LQ.xyzw vf01, 0(vi00) */
    lq(vu, 1, VX|VY|VZ|VW, 0);
    /* 001  NOP                            ; LQ.xyzw vf02, 1(vi00) */
    lq(vu, 2, VX|VY|VZ|VW, 1);
    /* 002  NOP                            ; LQ.xyzw vf03, 2(vi00) */
    lq(vu, 3, VX|VY|VZ|VW, 2);
    /* 003  NOP                            ; LQ.xyzw vf04, 3(vi00) */
    lq(vu, 4, VX|VY|VZ|VW, 3);
    /* 004  NOP                            ; LQ.xyzw vf05, 4(vi00) */
    lq(vu, 5, VX|VY|VZ|VW, 4);
    /* 005  NOP                            ; LQ.xyzw vf06, 5(vi00) */
    lq(vu, 6, VX|VY|VZ|VW, 5);
    /* 006  NOP                            ; LQ.xyzw vf07, 6(vi00) */
    lq(vu, 7, VX|VY|VZ|VW, 6);
    /* 007  NOP                            ; LQ.xyzw vf08, 7(vi00) */
    lq(vu, 8, VX|VY|VZ|VW, 7);
    /* 008  NOP                            ; LQ.xyzw vf09, 9(vi00) */
    lq(vu, 9, VX|VY|VZ|VW, 9);
    /* 009  NOP                            ; LQ.xyzw vf10, 8(vi00) */
    lq(vu, 10, VX|VY|VZ|VW, 8);
    /* 00A  NOP                            ; LQ.xyzw vf11, 12(vi00) */
    lq(vu, 11, VX|VY|VZ|VW, 12);
    /* 00B  NOP                            ; LQ.xyzw vf12, 10(vi00) */
    lq(vu, 12, VX|VY|VZ|VW, 10);
    /* 00C  NOP                            ; LQ.xyzw vf13, 11(vi00) */
    lq(vu, 13, VX|VY|VZ|VW, 11);
L_0x00D:
    /* 00D  [E] NOP ; NOP  and the delay pair 00E NOP ; NOP: end of program */
    return;
    /* MSCNT: one quad. vi08 = TOP; vi02 / vi03 / vi04 = its texture coordinates / colours /
     * positions; vi09 = output pointer (TOP+0xD9, the whole-quad tag vf13 is written first).
     * Per vertex: st = itof(st) * vf11.w (stored back), clip position = M1 * (itof(pos) * vf11)
     * (stored back), alpha = min(colour.w, max(0, (vf09.w - clip.z) * vf09.x * colour.w)) and rgb
     * clamped to vf10.w (stored back); 4 CLIPs. Software pipelined over the 4 vertices. */
L_0x00F:
    /* 00F  NOP                            ; XTOP vi08 */
    vu->vi[8] = (short)(vu->xtop(vu));
    /* 010  NOP                            ; LQ.xyz vf20, 8(vi08) */
    lq(vu, 20, VX|VY|VZ, vu->vi[8] + 8);
    /* 011  NOP                            ; LQ.xyzw vf15, 0(vi08) */
    lq(vu, 15, VX|VY|VZ|VW, vu->vi[8]);
    /* 012  NOP                            ; LQ.xyzw vf25, 4(vi08) */
    lq(vu, 25, VX|VY|VZ|VW, vu->vi[8] + 4);
    /* 013  NOP                            ; IADDIU vi02, vi08, 0x0 */
    vu->vi[2] = (short)(vu->vi[8]);
    /* 014  ITOF0.xyzw vf21, vf20          ; IADDIU vi03, vi08, 0x4 */
    wr(vu, 21, VX|VY|VZ|VW, vitof0(rd(vu, 20)));
    vu->vi[3] = (short)(vu->vi[8] + 0x4);
    /* 015  ITOF0.xyzw vf16, vf15          ; IADDIU vi04, vi08, 0x8 */
    wr(vu, 16, VX|VY|VZ|VW, vitof0(rd(vu, 15)));
    vu->vi[4] = (short)(vu->vi[8] + 0x8);
    /* 016  MULw.x vf14, vf09, vf25w       ; LQ.xyzw vf15, 1(vi02) */
    wr(vu, 14, VX, vmul(rd(vu, 9), bc(vu, 25, 3)));
    lq(vu, 15, VX|VY|VZ|VW, vu->vi[2] + 1);
    /* 017  NOP                            ; IADDIU vi09, vi08, 0xD9 */
    vu->vi[9] = (short)(vu->vi[8] + 0xD9);
    /* 018  MUL.xyz vf22, vf21, vf11       ; SQI.xyzw vf13, (vi09++) */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 21), rd(vu, 11)));
    sq(vu, 13, VX|VY|VZ|VW, vu->vi[9]++);
    /* 019  MULw.xy vf17, vf16, vf11w      ; FCSET 0x000000 */
    wr(vu, 17, VX|VY, vmul(rd(vu, 16), bc(vu, 11, 3)));
    vu->clip = 0x0;
    /* 01A  ITOF0.xyzw vf16, vf15          ; MOVE.xyzw vf26, vf25 */
    wr(vu, 16, VX|VY|VZ|VW, vitof0(rd(vu, 15)));
    wr(vu, 26, VX|VY|VZ|VW, rd(vu, 25));
    /* 01B  NOP                            ; LQ.xyzw vf15, 2(vi02) */
    lq(vu, 15, VX|VY|VZ|VW, vu->vi[2] + 2);
    /* 01C  MULAx.xyzw ACC, vf01, vf22x    ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 1), bc(vu, 22, 0)));
    /* 01D  MADDAy.xyzw ACC, vf02, vf22y   ; SQ.xyzw vf17, 0(vi02) */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 2), bc(vu, 22, 1)));
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[2]);
    /* 01E  MADDAz.xyzw ACC, vf03, vf22z   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 3), bc(vu, 22, 2)));
    /* 01F  MADDw.xyzw vf23, vf04, vf00w   ; IADDIU vi11, vi00, 0x7FFF */
    wr(vu, 23, VX|VY|VZ|VW, vmadd(vu, rd(vu, 4), bc(vu, 0, 3)));
    vu->vi[11] = (short)(0x7FFF);
    /* 020  MINIw.xyz vf27, vf26, vf10w    ; IADDIU vi11, vi11, 0x1 */
    wr(vu, 27, VX|VY|VZ, vmin(rd(vu, 26), bc(vu, 10, 3)));
    vu->vi[11] = (short)(vu->vi[11] + 0x1);
    /* 021  MULw.xy vf17, vf16, vf11w      ; NOP */
    wr(vu, 17, VX|VY, vmul(rd(vu, 16), bc(vu, 11, 3)));
    /* 022  ITOF0.xyzw vf16, vf15          ; LQ.xyz vf20, 1(vi04) */
    wr(vu, 16, VX|VY|VZ|VW, vitof0(rd(vu, 15)));
    lq(vu, 20, VX|VY|VZ, vu->vi[4] + 1);
    /* 023  SUBz.w vf14, vf09, vf23z       ; LQ.xyzw vf15, 3(vi02) */
    wr(vu, 14, VW, vsub(rd(vu, 9), bc(vu, 23, 2)));
    lq(vu, 15, VX|VY|VZ|VW, vu->vi[2] + 3);
    /* 024  CLIPw.xyz vf23, vf23w          ; NOP */
    vclip(vu, rd(vu, 23), vu->vf[23][3]);
    /* 025  NOP                            ; SQ.xyzw vf17, 1(vi02) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[2] + 1);
    /* 026  ITOF0.xyzw vf21, vf20          ; NOP */
    wr(vu, 21, VX|VY|VZ|VW, vitof0(rd(vu, 20)));
    /* 027  MULx.w vf18, vf14, vf14x       ; NOP */
    wr(vu, 18, VW, vmul(rd(vu, 14), bc(vu, 14, 0)));
    /* 028  MULw.xy vf17, vf16, vf11w      ; NOP */
    wr(vu, 17, VX|VY, vmul(rd(vu, 16), bc(vu, 11, 3)));
    /* 029  ITOF0.xyzw vf16, vf15          ; LQ.xyz vf20, 2(vi04) */
    wr(vu, 16, VX|VY|VZ|VW, vitof0(rd(vu, 15)));
    lq(vu, 20, VX|VY|VZ, vu->vi[4] + 2);
    /* 02A  MUL.xyz vf22, vf21, vf11       ; NOP */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 21), rd(vu, 11)));
    /* 02B  MAXx.w vf19, vf18, vf00x       ; NOP */
    wr(vu, 19, VW, vmax(rd(vu, 18), bc(vu, 0, 0)));
    /* 02C  NOP                            ; LQ.xyzw vf25, 1(vi03) */
    lq(vu, 25, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 02D  ITOF0.xyzw vf21, vf20          ; SQ.xyzw vf17, 2(vi02) */
    wr(vu, 21, VX|VY|VZ|VW, vitof0(rd(vu, 20)));
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[2] + 2);
    /* 02E  MULAx.xyzw ACC, vf01, vf22x    ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 1), bc(vu, 22, 0)));
    /* 02F  MINI.w vf27, vf19, vf26        ; NOP */
    wr(vu, 27, VW, vmin(rd(vu, 19), rd(vu, 26)));
    /* 030  MADDAy.xyzw ACC, vf02, vf22y   ; MOVE.xyzw vf26, vf25 */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 2), bc(vu, 22, 1)));
    wr(vu, 26, VX|VY|VZ|VW, rd(vu, 25));
    /* 031  MADDAz.xyzw ACC, vf03, vf22z   ; LQ.xyz vf20, 3(vi04) */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 3), bc(vu, 22, 2)));
    lq(vu, 20, VX|VY|VZ, vu->vi[4] + 3);
    /* 032  MUL.xyz vf22, vf21, vf11       ; SQ.xyzw vf23, 0(vi04) */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 21), rd(vu, 11)));
    sq(vu, 23, VX|VY|VZ|VW, vu->vi[4]);
    /* 033  MADDw.xyzw vf23, vf04, vf00w   ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmadd(vu, rd(vu, 4), bc(vu, 0, 3)));
    /* 034  MULw.x vf14, vf09, vf25w       ; SQ.xyzw vf27, 0(vi03) */
    wr(vu, 14, VX, vmul(rd(vu, 9), bc(vu, 25, 3)));
    sq(vu, 27, VX|VY|VZ|VW, vu->vi[3]);
    /* 035  MINIw.xyz vf27, vf26, vf10w    ; NOP */
    wr(vu, 27, VX|VY|VZ, vmin(rd(vu, 26), bc(vu, 10, 3)));
    /* 036  ITOF0.xyzw vf21, vf20          ; NOP */
    wr(vu, 21, VX|VY|VZ|VW, vitof0(rd(vu, 20)));
    /* 037  SUBz.w vf14, vf09, vf23z       ; NOP */
    wr(vu, 14, VW, vsub(rd(vu, 9), bc(vu, 23, 2)));
    /* 038  MULAx.xyzw ACC, vf01, vf22x    ; LQ.xyzw vf25, 2(vi03) */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 1), bc(vu, 22, 0)));
    lq(vu, 25, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 039  MADDAy.xyzw ACC, vf02, vf22y   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 2), bc(vu, 22, 1)));
    /* 03A  MADDAz.xyzw ACC, vf03, vf22z   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 3), bc(vu, 22, 2)));
    /* 03B  MULx.w vf18, vf14, vf14x       ; NOP */
    wr(vu, 18, VW, vmul(rd(vu, 14), bc(vu, 14, 0)));
    /* 03C  MUL.xyz vf22, vf21, vf11       ; NOP */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 21), rd(vu, 11)));
    /* 03D  MULw.x vf14, vf09, vf25w       ; SQ.xyzw vf23, 1(vi04) */
    wr(vu, 14, VX, vmul(rd(vu, 9), bc(vu, 25, 3)));
    sq(vu, 23, VX|VY|VZ|VW, vu->vi[4] + 1);
    /* 03E  CLIPw.xyz vf23, vf23w          ; NOP */
    vclip(vu, rd(vu, 23), vu->vf[23][3]);
    /* 03F  MADDw.xyzw vf23, vf04, vf00w   ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmadd(vu, rd(vu, 4), bc(vu, 0, 3)));
    /* 040  MAXx.w vf19, vf18, vf00x       ; NOP */
    wr(vu, 19, VW, vmax(rd(vu, 18), bc(vu, 0, 0)));
    /* 041  MULAx.xyzw ACC, vf01, vf22x    ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 1), bc(vu, 22, 0)));
    /* 042  MADDAy.xyzw ACC, vf02, vf22y   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 2), bc(vu, 22, 1)));
    /* 043  MADDAz.xyzw ACC, vf03, vf22z   ; SQ.xyzw vf23, 2(vi04) */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 3), bc(vu, 22, 2)));
    sq(vu, 23, VX|VY|VZ|VW, vu->vi[4] + 2);
    /* 044  MINI.w vf27, vf19, vf26        ; NOP */
    wr(vu, 27, VW, vmin(rd(vu, 19), rd(vu, 26)));
    /* 045  SUBz.w vf14, vf09, vf23z       ; MOVE.xyzw vf26, vf25 */
    wr(vu, 14, VW, vsub(rd(vu, 9), bc(vu, 23, 2)));
    wr(vu, 26, VX|VY|VZ|VW, rd(vu, 25));
    /* 046  CLIPw.xyz vf23, vf23w          ; LQ.xyzw vf25, 3(vi03) */
    vclip(vu, rd(vu, 23), vu->vf[23][3]);
    lq(vu, 25, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 047  MADDw.xyzw vf23, vf04, vf00w   ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmadd(vu, rd(vu, 4), bc(vu, 0, 3)));
    /* 048  MULw.xy vf17, vf16, vf11w      ; NOP */
    wr(vu, 17, VX|VY, vmul(rd(vu, 16), bc(vu, 11, 3)));
    /* 049  MULx.w vf18, vf14, vf14x       ; NOP */
    wr(vu, 18, VW, vmul(rd(vu, 14), bc(vu, 14, 0)));
    /* 04A  MULw.x vf14, vf09, vf25w       ; NOP */
    wr(vu, 14, VX, vmul(rd(vu, 9), bc(vu, 25, 3)));
    /* 04B  SUBz.w vf14, vf09, vf23z       ; NOP */
    wr(vu, 14, VW, vsub(rd(vu, 9), bc(vu, 23, 2)));
    /* 04C  CLIPw.xyz vf23, vf23w          ; SQ.xyzw vf17, 3(vi02) */
    vclip(vu, rd(vu, 23), vu->vf[23][3]);
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[2] + 3);
    /* 04D  MAXx.w vf19, vf18, vf00x       ; NOP */
    wr(vu, 19, VW, vmax(rd(vu, 18), bc(vu, 0, 0)));
    /* 04E  NOP ; NOP */
    /* 04F  MULx.w vf18, vf14, vf14x       ; SQ.xyzw vf27, 1(vi03) */
    wr(vu, 18, VW, vmul(rd(vu, 14), bc(vu, 14, 0)));
    sq(vu, 27, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 050  MINIw.xyz vf27, vf26, vf10w    ; NOP */
    wr(vu, 27, VX|VY|VZ, vmin(rd(vu, 26), bc(vu, 10, 3)));
    /* 051  MINI.w vf27, vf19, vf26        ; NOP */
    wr(vu, 27, VW, vmin(rd(vu, 19), rd(vu, 26)));
    /* 052  NOP                            ; MOVE.xyzw vf26, vf25 */
    wr(vu, 26, VX|VY|VZ|VW, rd(vu, 25));
    /* 053  MAXx.w vf19, vf18, vf00x       ; NOP */
    wr(vu, 19, VW, vmax(rd(vu, 18), bc(vu, 0, 0)));
    /* 054  NOP ; NOP */
    /* 055  NOP                            ; SQ.xyzw vf27, 2(vi03) */
    sq(vu, 27, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 056  MINIw.xyz vf27, vf26, vf10w    ; NOP */
    wr(vu, 27, VX|VY|VZ, vmin(rd(vu, 26), bc(vu, 10, 3)));
    /* 057  MINI.w vf27, vf19, vf26        ; NOP */
    wr(vu, 27, VW, vmin(rd(vu, 19), rd(vu, 26)));
    /* 058  NOP                            ; SQ.xyzw vf23, 3(vi04) */
    sq(vu, 23, VX|VY|VZ|VW, vu->vi[4] + 3);
    /* Clip test of the 4 vertices: none outside -> whole quad (0x2B7); all outside -z (bits 5, 11,
     * 17, 23) -> empty packet: tag nloop 0 + EOP (vi11 = 0x8000) and kick. */
    /* 059  NOP                            ; FCAND vi01, 0xFFFFFF */
    vu->vi[1] = (short)((vu->clip & 0xFFFFFF) != 0);
    /* 05A  NOP                            ; IBEQ vi01, vi00, 0x2B7 */
    br = vu->vi[1] == 0;
    /* 05B  NOP                            ; SQ.xyzw vf27, 3(vi03) */  /* delay slot */
    sq(vu, 27, VX|VY|VZ|VW, vu->vi[3] + 3);
    if (br)
        goto L_0x2B7;
    /* 05C  NOP                            ; FCOR vi01, 0x7DF7DF */
    vu->vi[1] = (short)(((vu->clip | 0x7DF7DF) & 0xFFFFFF) == 0xFFFFFF);
    /* 05D  NOP                            ; IBEQ vi01, vi00, 0x063 */
    br = vu->vi[1] == 0;
    /* 05E  NOP                            ; ISW.x vi11, -1(vi09) */  /* delay slot */
    VU_IMEM(vu, vu->vi[9] - 1)[0] = (unsigned short)vu->vi[11];
    if (br)
        goto L_0x063;
    /* 05F  NOP ; NOP */
    /* 060  NOP                            ; IADDIU vi12, vi08, 0xD9 */
    vu->vi[12] = (short)(vu->vi[8] + 0xD9);
    /* 061  NOP                            ; B 0x00D */
    /* 062  NOP                            ; XGKICK vi12 */  /* delay slot */
    vu->xgkick(vu, (unsigned short)vu->vi[12]);
    goto L_0x00D;
    /* Clipping: two triangles (vi06 = 2), (0,1,2) then (1,2,3) (vi02 moves by one vertex). */
L_0x063:
    /* 063  NOP                            ; IADDIU vi02, vi08, 0x0 */
    vu->vi[2] = (short)(vu->vi[8]);
    /* 064  NOP                            ; IADDI vi06, vi00, 2 */
    vu->vi[6] = (short)(2);
    /* 065  NOP                            ; FCSET 0x000000 */
    vu->clip = 0x0;
    /* Copy the triangle into polygon buffer A (TOP+0x1B2), 3 quadwords per vertex (st, colour,
     * position), the first vertex repeated after the last (closes the edge list). */
L_0x066:
    /* 066  NOP                            ; IADDIU vi03, vi08, 0x1B2 */
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);
    /* 067  NOP                            ; IADDIU vi04, vi02, 0x4 */
    vu->vi[4] = (short)(vu->vi[2] + 0x4);
    /* 068  NOP                            ; LQI.xyzw vf16, (vi02++) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[2]++);
    /* 069  NOP                            ; LQ.xyzw vf17, 0(vi02) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[2]);
    /* 06A  NOP                            ; LQ.xyzw vf18, 1(vi02) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[2] + 1);
    /* 06B  NOP                            ; IADDIU vi12, vi00, 0x3 */
    vu->vi[12] = (short)(0x3);
    /* 06C  NOP                            ; SQ.xyzw vf16, 9(vi03) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[3] + 9);
    /* 06D  NOP                            ; SQ.xyzw vf17, 3(vi03) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 06E  NOP                            ; SQ.xyzw vf18, 6(vi03) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 6);
    /* 06F  NOP                            ; SQI.xyzw vf16, (vi03++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[3]++);
    /* 070  NOP                            ; LQ.xyzw vf16, 0(vi04) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[4]);
    /* 071  NOP                            ; LQ.xyzw vf17, 1(vi04) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[4] + 1);
    /* 072  NOP                            ; LQ.xyzw vf18, 2(vi04) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[4] + 2);
    /* 073  NOP                            ; IADDIU vi04, vi04, 0x4 */
    vu->vi[4] = (short)(vu->vi[4] + 0x4);
    /* 074  NOP                            ; SQ.xyzw vf16, 9(vi03) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[3] + 9);
    /* 075  NOP                            ; SQ.xyzw vf17, 3(vi03) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 076  NOP                            ; SQ.xyzw vf18, 6(vi03) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 6);
    /* 077  NOP                            ; SQI.xyzw vf16, (vi03++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[3]++);
    /* 078  NOP                            ; LQ.xyzw vf16, 0(vi04) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[4]);
    /* 079  NOP                            ; LQ.xyzw vf17, 1(vi04) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[4] + 1);
    /* 07A  NOP                            ; LQ.xyzw vf18, 2(vi04) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[4] + 2);
    /* 07B  NOP                            ; IADDIU vi13, vi00, 0x0 */
    vu->vi[13] = (short)(0x0);
    /* 07C  NOP                            ; SQ.xyzw vf16, 9(vi03) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[3] + 9);
    /* 07D  NOP                            ; SQ.xyzw vf17, 3(vi03) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 07E  NOP                            ; SQ.xyzw vf18, 6(vi03) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 6);
    /* 07F  NOP                            ; SQ.xyzw vf16, 0(vi03) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[3]);
    /* 080  NOP                            ; IADDIU vi04, vi04, 0x4 */
    vu->vi[4] = (short)(vu->vi[4] + 0x4);
    /* 081  NOP                            ; IADDIU vi03, vi08, 0x1B2 */
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);
    /* 082  NOP                            ; IADDIU vi10, vi08, 0x1D0 */
    vu->vi[10] = (short)(vu->vi[8] + 0x1D0);
    /* Plane -z (d = z + w), A -> B (TOP+0x1D0): per edge a (vf16/18/20) -> b (vf17/19/21).
     * vi12 = edges left, vi13 = vertices written. FCOR tests the last two CLIPs: both outside
     * (bits 5 and 11) -> nothing. */
L_0x083:
    /* 083  NOP                            ; LQ.xyzw vf20, 2(vi03) */
    lq(vu, 20, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 084  NOP                            ; LQ.xyzw vf21, 5(vi03) */
    lq(vu, 21, VX|VY|VZ|VW, vu->vi[3] + 5);
    /* 085  NOP                            ; LQ.xyzw vf18, 1(vi03) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 086  NOP                            ; LQ.xyzw vf19, 4(vi03) */
    lq(vu, 19, VX|VY|VZ|VW, vu->vi[3] + 4);
    /* 087  CLIPw.xyz vf20, vf20w          ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, rd(vu, 20), vu->vf[20][3]);
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[3]);
    /* 088  CLIPw.xyz vf21, vf21w          ; LQ.xyzw vf17, 3(vi03) */
    vclip(vu, rd(vu, 21), vu->vf[21][3]);
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 089  ADDw.z vf22, vf21, vf21w       ; IADDI vi12, vi12, -1 */
    wr(vu, 22, VZ, vadd(rd(vu, 21), bc(vu, 21, 3)));
    vu->vi[12] = (short)(vu->vi[12] - 1);
    /* 08A  ADDw.z vf23, vf20, vf20w       ; IADDIU vi03, vi03, 0x3 */
    wr(vu, 23, VZ, vadd(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[3] = (short)(vu->vi[3] + 0x3);
    /* 08B  ADDw.z vf24, vf21, vf21w       ; NOP */
    wr(vu, 24, VZ, vadd(rd(vu, 21), bc(vu, 21, 3)));
    /* 08C  ADDw.z vf25, vf20, vf20w       ; FCOR vi01, 0xFFF7DF */
    wr(vu, 25, VZ, vadd(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[1] = (short)(((vu->clip | 0xFFF7DF) & 0xFFFFFF) == 0xFFFFFF);
    /* 08D  NOP                            ; IBLEZ vi01, 0x093 */
    br = vu->vi[1] <= 0;
    /* 08E  SUBz.z vf22, vf22, vf23z       ; NOP */  /* delay slot */
    wr(vu, 22, VZ, vsub(rd(vu, 22), bc(vu, 23, 2)));
    if (br)
        goto L_0x093;
    /* 08F  NOP                            ; IBNE vi12, vi00, 0x083 */
    br = vu->vi[12] != 0;
    /* 090  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x083;
    /* 091  NOP                            ; B 0x0D8 */
    /* 092  NOP                            ; NOP */  /* delay slot */
    goto L_0x0D8;
    /* Only b outside (bit 5) -> 0x0A0 (a + intersection); only a outside (bit 11) -> 0x0BD
     * (intersection only); else a only. */
L_0x093:
    /* 093  NOP                            ; FCOR vi01, 0xFFFFDF */
    vu->vi[1] = (short)(((vu->clip | 0xFFFFDF) & 0xFFFFFF) == 0xFFFFFF);
    /* 094  SUBz.z vf25, vf25, vf24z       ; IBGTZ vi01, 0x0A0 */
    wr(vu, 25, VZ, vsub(rd(vu, 25), bc(vu, 24, 2)));
    br = vu->vi[1] > 0;
    /* 095  NOP                            ; FCOR vi01, 0xFFF7FF */  /* delay slot */
    vu->vi[1] = (short)(((vu->clip | 0xFFF7FF) & 0xFFFFFF) == 0xFFFFFF);
    if (br)
        goto L_0x0A0;
    /* 096  NOP                            ; IBGTZ vi01, 0x0BD */
    br = vu->vi[1] > 0;
    /* 097  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x0BD;
    /* 098  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 099  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 09A  NOP                            ; SQI.xyzw vf20, (vi10++) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10]++);
    /* 09B  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 09C  NOP                            ; IBNE vi12, vi00, 0x083 */
    br = vu->vi[12] != 0;
    /* 09D  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x083;
    /* 09E  NOP                            ; B 0x0D8 */
    /* 09F  NOP                            ; NOP */  /* delay slot */
    goto L_0x0D8;
    /* b outside: t = |da / (db - da)|, write a and a + (b - a) * t. */
L_0x0A0:
    /* 0A0  NOP                            ; DIV Q, vf00w, vf22z */
    vu->q = 1.0f / vu->vf[22][2];
    /* 0A1  NOP                            ; IADDIU vi13, vi13, 0x2 */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);
    /* 0A2-0A6  NOP ; NOP */
    /* 0A7  MULq.z vf22, vf23, Q           ; NOP */
    wr(vu, 22, VZ, vmul(rd(vu, 23), bq(vu)));
    /* 0A8  SUB.xyzw vf25, vf17, vf16      ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vsub(rd(vu, 17), rd(vu, 16)));
    /* 0A9  SUB.xyzw vf24, vf19, vf18      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 19), rd(vu, 18)));
    /* 0AA  SUB.xyzw vf23, vf21, vf20      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 21), rd(vu, 20)));
    /* 0AB  ABS.z vf22, vf22               ; NOP */
    wr(vu, 22, VZ, vabs(rd(vu, 22)));
    /* 0AC-0AE  NOP ; NOP */
    /* 0AF  MULz.xyzw vf23, vf23, vf22z    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 22, 2)));
    /* 0B0  MULz.xyzw vf24, vf24, vf22z    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 22, 2)));
    /* 0B1  MULz.xyzw vf25, vf25, vf22z    ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vmul(rd(vu, 25), bc(vu, 22, 2)));
    /* 0B2  NOP                            ; FCSET 0x000000 */
    vu->clip = 0x0;
    /* 0B3  ADD.xyzw vf21, vf20, vf23      ; SQ.xyzw vf16, 0(vi10) */
    wr(vu, 21, VX|VY|VZ|VW, vadd(rd(vu, 20), rd(vu, 23)));
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]);
    /* 0B4  ADD.xyzw vf19, vf18, vf24      ; SQ.xyzw vf18, 1(vi10) */
    wr(vu, 19, VX|VY|VZ|VW, vadd(rd(vu, 18), rd(vu, 24)));
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] + 1);
    /* 0B5  ADD.xyzw vf17, vf16, vf25      ; SQ.xyzw vf20, 2(vi10) */
    wr(vu, 17, VX|VY|VZ|VW, vadd(rd(vu, 16), rd(vu, 25)));
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] + 2);
    /* 0B6  NOP                            ; IADDIU vi10, vi10, 0x6 */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);
    /* 0B7  NOP                            ; SQ.xyzw vf21, -1(vi10) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 0B8  NOP                            ; SQ.xyzw vf19, -2(vi10) */
    sq(vu, 19, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 0B9  NOP                            ; IBNE vi12, vi00, 0x083 */
    br = vu->vi[12] != 0;
    /* 0BA  NOP                            ; SQ.xyzw vf17, -3(vi10) */  /* delay slot */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x083;
    /* 0BB  NOP                            ; B 0x0D8 */
    /* 0BC  NOP                            ; NOP */  /* delay slot */
    goto L_0x0D8;
    /* a outside: t = |db / (da - db)|, write b + (a - b) * t. */
L_0x0BD:
    /* 0BD  NOP                            ; DIV Q, vf00w, vf25z */
    vu->q = 1.0f / vu->vf[25][2];
    /* 0BE  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 0BF-0C3  NOP ; NOP */
    /* 0C4  MULq.z vf25, vf24, Q           ; NOP */
    wr(vu, 25, VZ, vmul(rd(vu, 24), bq(vu)));
    /* 0C5  SUB.xyzw vf23, vf16, vf17      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 16), rd(vu, 17)));
    /* 0C6  SUB.xyzw vf22, vf18, vf19      ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vsub(rd(vu, 18), rd(vu, 19)));
    /* 0C7  SUB.xyzw vf24, vf20, vf21      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 20), rd(vu, 21)));
    /* 0C8  ABS.z vf25, vf25               ; NOP */
    wr(vu, 25, VZ, vabs(rd(vu, 25)));
    /* 0C9-0CB  NOP ; NOP */
    /* 0CC  MULz.xyzw vf24, vf24, vf25z    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 25, 2)));
    /* 0CD  MULz.xyzw vf22, vf22, vf25z    ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vmul(rd(vu, 22), bc(vu, 25, 2)));
    /* 0CE  MULz.xyzw vf23, vf23, vf25z    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 25, 2)));
    /* 0CF  NOP ; NOP */
    /* 0D0  ADD.xyzw vf20, vf21, vf24      ; NOP */
    wr(vu, 20, VX|VY|VZ|VW, vadd(rd(vu, 21), rd(vu, 24)));
    /* 0D1  ADD.xyzw vf18, vf19, vf22      ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vadd(rd(vu, 19), rd(vu, 22)));
    /* 0D2  ADD.xyzw vf16, vf17, vf23      ; FCSET 0x000000 */
    wr(vu, 16, VX|VY|VZ|VW, vadd(rd(vu, 17), rd(vu, 23)));
    vu->clip = 0x0;
    /* 0D3  NOP                            ; IADDIU vi10, vi10, 0x3 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);
    /* 0D4  NOP                            ; SQ.xyzw vf20, -1(vi10) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 0D5  NOP                            ; SQ.xyzw vf18, -2(vi10) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 0D6  NOP                            ; IBNE vi12, vi00, 0x083 */
    br = vu->vi[12] != 0;
    /* 0D7  NOP                            ; SQ.xyzw vf16, -3(vi10) */  /* delay slot */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x083;
    /* End of the plane: no vertex left -> 0x258 (nothing to draw); else close B (first vertex
     * repeated) and clip it against -y (d = y + w), B -> A. */
L_0x0D8:
    /* 0D8  NOP                            ; IBEQ vi13, vi00, 0x258 */
    br = vu->vi[13] == 0;
    /* 0D9  NOP                            ; LQ.xyzw vf18, 466(vi08) */  /* delay slot */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[8] + 466);
    if (br)
        goto L_0x258;
    /* 0DA  NOP                            ; IADD vi12, vi00, vi13 */
    vu->vi[12] = (short)(vu->vi[13]);
    /* 0DB  NOP                            ; LQ.xyzw vf16, 464(vi08) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[8] + 464);
    /* 0DC  NOP                            ; LQ.xyzw vf17, 465(vi08) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[8] + 465);
    /* 0DD  NOP                            ; IADDIU vi03, vi08, 0x1D0 */
    vu->vi[3] = (short)(vu->vi[8] + 0x1D0);
    /* 0DE  NOP                            ; IADDIU vi13, vi00, 0x0 */
    vu->vi[13] = (short)(0x0);
    /* 0DF  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 0E0  NOP                            ; SQI.xyzw vf17, (vi10++) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10]++);
    /* 0E1  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 0E2  NOP                            ; IADDIU vi10, vi08, 0x1B2 */
    vu->vi[10] = (short)(vu->vi[8] + 0x1B2);
L_0x0E3:
    /* 0E3  NOP                            ; LQ.xyzw vf20, 2(vi03) */
    lq(vu, 20, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 0E4  NOP                            ; LQ.xyzw vf21, 5(vi03) */
    lq(vu, 21, VX|VY|VZ|VW, vu->vi[3] + 5);
    /* 0E5  NOP                            ; LQ.xyzw vf18, 1(vi03) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 0E6  NOP                            ; LQ.xyzw vf19, 4(vi03) */
    lq(vu, 19, VX|VY|VZ|VW, vu->vi[3] + 4);
    /* 0E7  CLIPw.xyz vf20, vf20w          ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, rd(vu, 20), vu->vf[20][3]);
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[3]);
    /* 0E8  CLIPw.xyz vf21, vf21w          ; LQ.xyzw vf17, 3(vi03) */
    vclip(vu, rd(vu, 21), vu->vf[21][3]);
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 0E9  ADDw.y vf22, vf21, vf21w       ; IADDI vi12, vi12, -1 */
    wr(vu, 22, VY, vadd(rd(vu, 21), bc(vu, 21, 3)));
    vu->vi[12] = (short)(vu->vi[12] - 1);
    /* 0EA  ADDw.y vf23, vf20, vf20w       ; IADDIU vi03, vi03, 0x3 */
    wr(vu, 23, VY, vadd(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[3] = (short)(vu->vi[3] + 0x3);
    /* 0EB  ADDw.y vf24, vf21, vf21w       ; NOP */
    wr(vu, 24, VY, vadd(rd(vu, 21), bc(vu, 21, 3)));
    /* 0EC  ADDw.y vf25, vf20, vf20w       ; FCOR vi01, 0xFFFDF7 */
    wr(vu, 25, VY, vadd(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[1] = (short)(((vu->clip | 0xFFFDF7) & 0xFFFFFF) == 0xFFFFFF);
    /* 0ED  NOP                            ; IBLEZ vi01, 0x0F3 */
    br = vu->vi[1] <= 0;
    /* 0EE  SUBy.y vf22, vf22, vf23y       ; NOP */  /* delay slot */
    wr(vu, 22, VY, vsub(rd(vu, 22), bc(vu, 23, 1)));
    if (br)
        goto L_0x0F3;
    /* 0EF  NOP                            ; IBNE vi12, vi00, 0x0E3 */
    br = vu->vi[12] != 0;
    /* 0F0  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x0E3;
    /* 0F1  NOP                            ; B 0x138 */
    /* 0F2  NOP                            ; NOP */  /* delay slot */
    goto L_0x138;
    /* Same edge cases as 0x093 for -y (bits 3 and 9). */
L_0x0F3:
    /* 0F3  NOP                            ; FCOR vi01, 0xFFFFF7 */
    vu->vi[1] = (short)(((vu->clip | 0xFFFFF7) & 0xFFFFFF) == 0xFFFFFF);
    /* 0F4  SUBy.y vf25, vf25, vf24y       ; IBGTZ vi01, 0x100 */
    wr(vu, 25, VY, vsub(rd(vu, 25), bc(vu, 24, 1)));
    br = vu->vi[1] > 0;
    /* 0F5  NOP                            ; FCOR vi01, 0xFFFDFF */  /* delay slot */
    vu->vi[1] = (short)(((vu->clip | 0xFFFDFF) & 0xFFFFFF) == 0xFFFFFF);
    if (br)
        goto L_0x100;
    /* 0F6  NOP                            ; IBGTZ vi01, 0x11D */
    br = vu->vi[1] > 0;
    /* 0F7  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x11D;
    /* 0F8  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 0F9  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 0FA  NOP                            ; SQI.xyzw vf20, (vi10++) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10]++);
    /* 0FB  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 0FC  NOP                            ; IBNE vi12, vi00, 0x0E3 */
    br = vu->vi[12] != 0;
    /* 0FD  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x0E3;
    /* 0FE  NOP                            ; B 0x138 */
    /* 0FF  NOP                            ; NOP */  /* delay slot */
    goto L_0x138;
L_0x100:
    /* 100  NOP                            ; DIV Q, vf00w, vf22y */
    vu->q = 1.0f / vu->vf[22][1];
    /* 101  NOP                            ; IADDIU vi13, vi13, 0x2 */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);
    /* 102-106  NOP ; NOP */
    /* 107  MULq.y vf22, vf23, Q           ; NOP */
    wr(vu, 22, VY, vmul(rd(vu, 23), bq(vu)));
    /* 108  SUB.xyzw vf25, vf17, vf16      ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vsub(rd(vu, 17), rd(vu, 16)));
    /* 109  SUB.xyzw vf24, vf19, vf18      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 19), rd(vu, 18)));
    /* 10A  SUB.xyzw vf23, vf21, vf20      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 21), rd(vu, 20)));
    /* 10B  ABS.y vf22, vf22               ; NOP */
    wr(vu, 22, VY, vabs(rd(vu, 22)));
    /* 10C-10E  NOP ; NOP */
    /* 10F  MULy.xyzw vf23, vf23, vf22y    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 22, 1)));
    /* 110  MULy.xyzw vf24, vf24, vf22y    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 22, 1)));
    /* 111  MULy.xyzw vf25, vf25, vf22y    ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vmul(rd(vu, 25), bc(vu, 22, 1)));
    /* 112  NOP                            ; FCSET 0x000000 */
    vu->clip = 0x0;
    /* 113  ADD.xyzw vf21, vf20, vf23      ; SQ.xyzw vf16, 0(vi10) */
    wr(vu, 21, VX|VY|VZ|VW, vadd(rd(vu, 20), rd(vu, 23)));
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]);
    /* 114  ADD.xyzw vf19, vf18, vf24      ; SQ.xyzw vf18, 1(vi10) */
    wr(vu, 19, VX|VY|VZ|VW, vadd(rd(vu, 18), rd(vu, 24)));
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] + 1);
    /* 115  ADD.xyzw vf17, vf16, vf25      ; SQ.xyzw vf20, 2(vi10) */
    wr(vu, 17, VX|VY|VZ|VW, vadd(rd(vu, 16), rd(vu, 25)));
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] + 2);
    /* 116  NOP                            ; IADDIU vi10, vi10, 0x6 */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);
    /* 117  NOP                            ; SQ.xyzw vf21, -1(vi10) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 118  NOP                            ; SQ.xyzw vf19, -2(vi10) */
    sq(vu, 19, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 119  NOP                            ; IBNE vi12, vi00, 0x0E3 */
    br = vu->vi[12] != 0;
    /* 11A  NOP                            ; SQ.xyzw vf17, -3(vi10) */  /* delay slot */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x0E3;
    /* 11B  NOP                            ; B 0x138 */
    /* 11C  NOP                            ; NOP */  /* delay slot */
    goto L_0x138;
L_0x11D:
    /* 11D  NOP                            ; DIV Q, vf00w, vf25y */
    vu->q = 1.0f / vu->vf[25][1];
    /* 11E  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 11F-123  NOP ; NOP */
    /* 124  MULq.y vf25, vf24, Q           ; NOP */
    wr(vu, 25, VY, vmul(rd(vu, 24), bq(vu)));
    /* 125  SUB.xyzw vf23, vf16, vf17      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 16), rd(vu, 17)));
    /* 126  SUB.xyzw vf22, vf18, vf19      ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vsub(rd(vu, 18), rd(vu, 19)));
    /* 127  SUB.xyzw vf24, vf20, vf21      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 20), rd(vu, 21)));
    /* 128  ABS.y vf25, vf25               ; NOP */
    wr(vu, 25, VY, vabs(rd(vu, 25)));
    /* 129-12B  NOP ; NOP */
    /* 12C  MULy.xyzw vf24, vf24, vf25y    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 25, 1)));
    /* 12D  MULy.xyzw vf22, vf22, vf25y    ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vmul(rd(vu, 22), bc(vu, 25, 1)));
    /* 12E  MULy.xyzw vf23, vf23, vf25y    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 25, 1)));
    /* 12F  NOP ; NOP */
    /* 130  ADD.xyzw vf20, vf21, vf24      ; NOP */
    wr(vu, 20, VX|VY|VZ|VW, vadd(rd(vu, 21), rd(vu, 24)));
    /* 131  ADD.xyzw vf18, vf19, vf22      ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vadd(rd(vu, 19), rd(vu, 22)));
    /* 132  ADD.xyzw vf16, vf17, vf23      ; FCSET 0x000000 */
    wr(vu, 16, VX|VY|VZ|VW, vadd(rd(vu, 17), rd(vu, 23)));
    vu->clip = 0x0;
    /* 133  NOP                            ; IADDIU vi10, vi10, 0x3 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);
    /* 134  NOP                            ; SQ.xyzw vf20, -1(vi10) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 135  NOP                            ; SQ.xyzw vf18, -2(vi10) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 136  NOP                            ; IBNE vi12, vi00, 0x0E3 */
    br = vu->vi[12] != 0;
    /* 137  NOP                            ; SQ.xyzw vf16, -3(vi10) */  /* delay slot */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x0E3;
    /* Close A and clip against +x (d = x - w), A -> B. */
L_0x138:
    /* 138  NOP                            ; IBEQ vi13, vi00, 0x258 */
    br = vu->vi[13] == 0;
    /* 139  NOP                            ; LQ.xyzw vf18, 436(vi08) */  /* delay slot */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[8] + 436);
    if (br)
        goto L_0x258;
    /* 13A  NOP                            ; IADD vi12, vi00, vi13 */
    vu->vi[12] = (short)(vu->vi[13]);
    /* 13B  NOP                            ; LQ.xyzw vf16, 434(vi08) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[8] + 434);
    /* 13C  NOP                            ; LQ.xyzw vf17, 435(vi08) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[8] + 435);
    /* 13D  NOP                            ; IADDIU vi03, vi08, 0x1B2 */
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);
    /* 13E  NOP                            ; IADDIU vi13, vi00, 0x0 */
    vu->vi[13] = (short)(0x0);
    /* 13F  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 140  NOP                            ; SQI.xyzw vf17, (vi10++) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10]++);
    /* 141  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 142  NOP                            ; IADDIU vi10, vi08, 0x1D0 */
    vu->vi[10] = (short)(vu->vi[8] + 0x1D0);
L_0x143:
    /* 143  NOP                            ; LQ.xyzw vf20, 2(vi03) */
    lq(vu, 20, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 144  NOP                            ; LQ.xyzw vf21, 5(vi03) */
    lq(vu, 21, VX|VY|VZ|VW, vu->vi[3] + 5);
    /* 145  NOP                            ; LQ.xyzw vf18, 1(vi03) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 146  NOP                            ; LQ.xyzw vf19, 4(vi03) */
    lq(vu, 19, VX|VY|VZ|VW, vu->vi[3] + 4);
    /* 147  CLIPw.xyz vf20, vf20w          ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, rd(vu, 20), vu->vf[20][3]);
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[3]);
    /* 148  CLIPw.xyz vf21, vf21w          ; LQ.xyzw vf17, 3(vi03) */
    vclip(vu, rd(vu, 21), vu->vf[21][3]);
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 149  SUBw.x vf22, vf21, vf21w       ; IADDI vi12, vi12, -1 */
    wr(vu, 22, VX, vsub(rd(vu, 21), bc(vu, 21, 3)));
    vu->vi[12] = (short)(vu->vi[12] - 1);
    /* 14A  SUBw.x vf23, vf20, vf20w       ; IADDIU vi03, vi03, 0x3 */
    wr(vu, 23, VX, vsub(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[3] = (short)(vu->vi[3] + 0x3);
    /* 14B  SUBw.x vf24, vf21, vf21w       ; NOP */
    wr(vu, 24, VX, vsub(rd(vu, 21), bc(vu, 21, 3)));
    /* 14C  SUBw.x vf25, vf20, vf20w       ; FCOR vi01, 0xFFFFBE */
    wr(vu, 25, VX, vsub(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[1] = (short)(((vu->clip | 0xFFFFBE) & 0xFFFFFF) == 0xFFFFFF);
    /* 14D  NOP                            ; IBLEZ vi01, 0x153 */
    br = vu->vi[1] <= 0;
    /* 14E  SUBx.x vf22, vf22, vf23x       ; NOP */  /* delay slot */
    wr(vu, 22, VX, vsub(rd(vu, 22), bc(vu, 23, 0)));
    if (br)
        goto L_0x153;
    /* 14F  NOP                            ; IBNE vi12, vi00, 0x143 */
    br = vu->vi[12] != 0;
    /* 150  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x143;
    /* 151  NOP                            ; B 0x198 */
    /* 152  NOP                            ; NOP */  /* delay slot */
    goto L_0x198;
    /* Same edge cases for +x (bits 0 and 6). */
L_0x153:
    /* 153  NOP                            ; FCOR vi01, 0xFFFFFE */
    vu->vi[1] = (short)(((vu->clip | 0xFFFFFE) & 0xFFFFFF) == 0xFFFFFF);
    /* 154  SUBx.x vf25, vf25, vf24x       ; IBGTZ vi01, 0x160 */
    wr(vu, 25, VX, vsub(rd(vu, 25), bc(vu, 24, 0)));
    br = vu->vi[1] > 0;
    /* 155  NOP                            ; FCOR vi01, 0xFFFFBF */  /* delay slot */
    vu->vi[1] = (short)(((vu->clip | 0xFFFFBF) & 0xFFFFFF) == 0xFFFFFF);
    if (br)
        goto L_0x160;
    /* 156  NOP                            ; IBGTZ vi01, 0x17D */
    br = vu->vi[1] > 0;
    /* 157  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x17D;
    /* 158  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 159  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 15A  NOP                            ; SQI.xyzw vf20, (vi10++) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10]++);
    /* 15B  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 15C  NOP                            ; IBNE vi12, vi00, 0x143 */
    br = vu->vi[12] != 0;
    /* 15D  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x143;
    /* 15E  NOP                            ; B 0x198 */
    /* 15F  NOP                            ; NOP */  /* delay slot */
    goto L_0x198;
L_0x160:
    /* 160  NOP                            ; DIV Q, vf00w, vf22x */
    vu->q = 1.0f / vu->vf[22][0];
    /* 161  NOP                            ; IADDIU vi13, vi13, 0x2 */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);
    /* 162-166  NOP ; NOP */
    /* 167  MULq.x vf22, vf23, Q           ; NOP */
    wr(vu, 22, VX, vmul(rd(vu, 23), bq(vu)));
    /* 168  SUB.xyzw vf24, vf19, vf18      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 19), rd(vu, 18)));
    /* 169  SUB.xyzw vf25, vf17, vf16      ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vsub(rd(vu, 17), rd(vu, 16)));
    /* 16A  SUB.xyzw vf23, vf21, vf20      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 21), rd(vu, 20)));
    /* 16B  ABS.x vf22, vf22               ; NOP */
    wr(vu, 22, VX, vabs(rd(vu, 22)));
    /* 16C-16E  NOP ; NOP */
    /* 16F  MULx.xyzw vf23, vf23, vf22x    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 22, 0)));
    /* 170  MULx.xyzw vf24, vf24, vf22x    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 22, 0)));
    /* 171  MULx.xyzw vf25, vf25, vf22x    ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vmul(rd(vu, 25), bc(vu, 22, 0)));
    /* 172  NOP                            ; FCSET 0x000000 */
    vu->clip = 0x0;
    /* 173  ADD.xyzw vf21, vf20, vf23      ; SQ.xyzw vf16, 0(vi10) */
    wr(vu, 21, VX|VY|VZ|VW, vadd(rd(vu, 20), rd(vu, 23)));
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]);
    /* 174  ADD.xyzw vf19, vf18, vf24      ; SQ.xyzw vf18, 1(vi10) */
    wr(vu, 19, VX|VY|VZ|VW, vadd(rd(vu, 18), rd(vu, 24)));
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] + 1);
    /* 175  ADD.xyzw vf17, vf16, vf25      ; SQ.xyzw vf20, 2(vi10) */
    wr(vu, 17, VX|VY|VZ|VW, vadd(rd(vu, 16), rd(vu, 25)));
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] + 2);
    /* 176  NOP                            ; IADDIU vi10, vi10, 0x6 */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);
    /* 177  NOP                            ; SQ.xyzw vf21, -1(vi10) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 178  NOP                            ; SQ.xyzw vf19, -2(vi10) */
    sq(vu, 19, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 179  NOP                            ; IBNE vi12, vi00, 0x143 */
    br = vu->vi[12] != 0;
    /* 17A  NOP                            ; SQ.xyzw vf17, -3(vi10) */  /* delay slot */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x143;
    /* 17B  NOP                            ; B 0x198 */
    /* 17C  NOP                            ; NOP */  /* delay slot */
    goto L_0x198;
L_0x17D:
    /* 17D  NOP                            ; DIV Q, vf00w, vf25x */
    vu->q = 1.0f / vu->vf[25][0];
    /* 17E  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 17F-183  NOP ; NOP */
    /* 184  MULq.x vf25, vf24, Q           ; NOP */
    wr(vu, 25, VX, vmul(rd(vu, 24), bq(vu)));
    /* 185  SUB.xyzw vf23, vf16, vf17      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 16), rd(vu, 17)));
    /* 186  SUB.xyzw vf22, vf18, vf19      ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vsub(rd(vu, 18), rd(vu, 19)));
    /* 187  SUB.xyzw vf24, vf20, vf21      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 20), rd(vu, 21)));
    /* 188  ABS.x vf25, vf25               ; NOP */
    wr(vu, 25, VX, vabs(rd(vu, 25)));
    /* 189-18B  NOP ; NOP */
    /* 18C  MULx.xyzw vf24, vf24, vf25x    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 25, 0)));
    /* 18D  MULx.xyzw vf22, vf22, vf25x    ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vmul(rd(vu, 22), bc(vu, 25, 0)));
    /* 18E  MULx.xyzw vf23, vf23, vf25x    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 25, 0)));
    /* 18F  NOP ; NOP */
    /* 190  ADD.xyzw vf20, vf21, vf24      ; NOP */
    wr(vu, 20, VX|VY|VZ|VW, vadd(rd(vu, 21), rd(vu, 24)));
    /* 191  ADD.xyzw vf18, vf19, vf22      ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vadd(rd(vu, 19), rd(vu, 22)));
    /* 192  ADD.xyzw vf16, vf17, vf23      ; FCSET 0x000000 */
    wr(vu, 16, VX|VY|VZ|VW, vadd(rd(vu, 17), rd(vu, 23)));
    vu->clip = 0x0;
    /* 193  NOP                            ; IADDIU vi10, vi10, 0x3 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);
    /* 194  NOP                            ; SQ.xyzw vf20, -1(vi10) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 195  NOP                            ; SQ.xyzw vf18, -2(vi10) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 196  NOP                            ; IBNE vi12, vi00, 0x143 */
    br = vu->vi[12] != 0;
    /* 197  NOP                            ; SQ.xyzw vf16, -3(vi10) */  /* delay slot */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x143;
    /* Close B and clip against +y (d = y - w), B -> A. */
L_0x198:
    /* 198  NOP                            ; IBEQ vi13, vi00, 0x258 */
    br = vu->vi[13] == 0;
    /* 199  NOP                            ; LQ.xyzw vf18, 466(vi08) */  /* delay slot */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[8] + 466);
    if (br)
        goto L_0x258;
    /* 19A  NOP                            ; IADD vi12, vi00, vi13 */
    vu->vi[12] = (short)(vu->vi[13]);
    /* 19B  NOP                            ; LQ.xyzw vf16, 464(vi08) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[8] + 464);
    /* 19C  NOP                            ; LQ.xyzw vf17, 465(vi08) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[8] + 465);
    /* 19D  NOP                            ; IADDIU vi03, vi08, 0x1D0 */
    vu->vi[3] = (short)(vu->vi[8] + 0x1D0);
    /* 19E  NOP                            ; IADDIU vi13, vi00, 0x0 */
    vu->vi[13] = (short)(0x0);
    /* 19F  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 1A0  NOP                            ; SQI.xyzw vf17, (vi10++) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10]++);
    /* 1A1  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 1A2  NOP                            ; IADDIU vi10, vi08, 0x1B2 */
    vu->vi[10] = (short)(vu->vi[8] + 0x1B2);
L_0x1A3:
    /* 1A3  NOP                            ; LQ.xyzw vf20, 2(vi03) */
    lq(vu, 20, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 1A4  NOP                            ; LQ.xyzw vf21, 5(vi03) */
    lq(vu, 21, VX|VY|VZ|VW, vu->vi[3] + 5);
    /* 1A5  NOP                            ; LQ.xyzw vf18, 1(vi03) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 1A6  NOP                            ; LQ.xyzw vf19, 4(vi03) */
    lq(vu, 19, VX|VY|VZ|VW, vu->vi[3] + 4);
    /* 1A7  CLIPw.xyz vf20, vf20w          ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, rd(vu, 20), vu->vf[20][3]);
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[3]);
    /* 1A8  CLIPw.xyz vf21, vf21w          ; LQ.xyzw vf17, 3(vi03) */
    vclip(vu, rd(vu, 21), vu->vf[21][3]);
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 1A9  SUBw.y vf22, vf21, vf21w       ; IADDI vi12, vi12, -1 */
    wr(vu, 22, VY, vsub(rd(vu, 21), bc(vu, 21, 3)));
    vu->vi[12] = (short)(vu->vi[12] - 1);
    /* 1AA  SUBw.y vf23, vf20, vf20w       ; IADDIU vi03, vi03, 0x3 */
    wr(vu, 23, VY, vsub(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[3] = (short)(vu->vi[3] + 0x3);
    /* 1AB  SUBw.y vf24, vf21, vf21w       ; NOP */
    wr(vu, 24, VY, vsub(rd(vu, 21), bc(vu, 21, 3)));
    /* 1AC  SUBw.y vf25, vf20, vf20w       ; FCOR vi01, 0xFFFEFB */
    wr(vu, 25, VY, vsub(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[1] = (short)(((vu->clip | 0xFFFEFB) & 0xFFFFFF) == 0xFFFFFF);
    /* 1AD  NOP                            ; IBLEZ vi01, 0x1B3 */
    br = vu->vi[1] <= 0;
    /* 1AE  SUBy.y vf22, vf22, vf23y       ; NOP */  /* delay slot */
    wr(vu, 22, VY, vsub(rd(vu, 22), bc(vu, 23, 1)));
    if (br)
        goto L_0x1B3;
    /* 1AF  NOP                            ; IBNE vi12, vi00, 0x1A3 */
    br = vu->vi[12] != 0;
    /* 1B0  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x1A3;
    /* 1B1  NOP                            ; B 0x1F8 */
    /* 1B2  NOP                            ; NOP */  /* delay slot */
    goto L_0x1F8;
    /* Same edge cases for +y (bits 2 and 8). */
L_0x1B3:
    /* 1B3  NOP                            ; FCOR vi01, 0xFFFFFB */
    vu->vi[1] = (short)(((vu->clip | 0xFFFFFB) & 0xFFFFFF) == 0xFFFFFF);
    /* 1B4  SUBy.y vf25, vf25, vf24y       ; IBGTZ vi01, 0x1C0 */
    wr(vu, 25, VY, vsub(rd(vu, 25), bc(vu, 24, 1)));
    br = vu->vi[1] > 0;
    /* 1B5  NOP                            ; FCOR vi01, 0xFFFEFF */  /* delay slot */
    vu->vi[1] = (short)(((vu->clip | 0xFFFEFF) & 0xFFFFFF) == 0xFFFFFF);
    if (br)
        goto L_0x1C0;
    /* 1B6  NOP                            ; IBGTZ vi01, 0x1DD */
    br = vu->vi[1] > 0;
    /* 1B7  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x1DD;
    /* 1B8  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 1B9  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 1BA  NOP                            ; SQI.xyzw vf20, (vi10++) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10]++);
    /* 1BB  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 1BC  NOP                            ; IBNE vi12, vi00, 0x1A3 */
    br = vu->vi[12] != 0;
    /* 1BD  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x1A3;
    /* 1BE  NOP                            ; B 0x1F8 */
    /* 1BF  NOP                            ; NOP */  /* delay slot */
    goto L_0x1F8;
L_0x1C0:
    /* 1C0  NOP                            ; DIV Q, vf00w, vf22y */
    vu->q = 1.0f / vu->vf[22][1];
    /* 1C1  NOP                            ; IADDIU vi13, vi13, 0x2 */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);
    /* 1C2-1C6  NOP ; NOP */
    /* 1C7  MULq.y vf22, vf23, Q           ; NOP */
    wr(vu, 22, VY, vmul(rd(vu, 23), bq(vu)));
    /* 1C8  SUB.xyzw vf25, vf17, vf16      ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vsub(rd(vu, 17), rd(vu, 16)));
    /* 1C9  SUB.xyzw vf24, vf19, vf18      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 19), rd(vu, 18)));
    /* 1CA  SUB.xyzw vf23, vf21, vf20      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 21), rd(vu, 20)));
    /* 1CB  ABS.y vf22, vf22               ; NOP */
    wr(vu, 22, VY, vabs(rd(vu, 22)));
    /* 1CC-1CE  NOP ; NOP */
    /* 1CF  MULy.xyzw vf23, vf23, vf22y    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 22, 1)));
    /* 1D0  MULy.xyzw vf24, vf24, vf22y    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 22, 1)));
    /* 1D1  MULy.xyzw vf25, vf25, vf22y    ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vmul(rd(vu, 25), bc(vu, 22, 1)));
    /* 1D2  NOP                            ; FCSET 0x000000 */
    vu->clip = 0x0;
    /* 1D3  ADD.xyzw vf21, vf20, vf23      ; SQ.xyzw vf16, 0(vi10) */
    wr(vu, 21, VX|VY|VZ|VW, vadd(rd(vu, 20), rd(vu, 23)));
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]);
    /* 1D4  ADD.xyzw vf19, vf18, vf24      ; SQ.xyzw vf18, 1(vi10) */
    wr(vu, 19, VX|VY|VZ|VW, vadd(rd(vu, 18), rd(vu, 24)));
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] + 1);
    /* 1D5  ADD.xyzw vf17, vf16, vf25      ; SQ.xyzw vf20, 2(vi10) */
    wr(vu, 17, VX|VY|VZ|VW, vadd(rd(vu, 16), rd(vu, 25)));
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] + 2);
    /* 1D6  NOP                            ; IADDIU vi10, vi10, 0x6 */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);
    /* 1D7  NOP                            ; SQ.xyzw vf21, -1(vi10) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 1D8  NOP                            ; SQ.xyzw vf19, -2(vi10) */
    sq(vu, 19, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 1D9  NOP                            ; IBNE vi12, vi00, 0x1A3 */
    br = vu->vi[12] != 0;
    /* 1DA  NOP                            ; SQ.xyzw vf17, -3(vi10) */  /* delay slot */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x1A3;
    /* 1DB  NOP                            ; B 0x1F8 */
    /* 1DC  NOP                            ; NOP */  /* delay slot */
    goto L_0x1F8;
L_0x1DD:
    /* 1DD  NOP                            ; DIV Q, vf00w, vf25y */
    vu->q = 1.0f / vu->vf[25][1];
    /* 1DE  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 1DF-1E3  NOP ; NOP */
    /* 1E4  MULq.y vf25, vf24, Q           ; NOP */
    wr(vu, 25, VY, vmul(rd(vu, 24), bq(vu)));
    /* 1E5  SUB.xyzw vf23, vf16, vf17      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 16), rd(vu, 17)));
    /* 1E6  SUB.xyzw vf22, vf18, vf19      ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vsub(rd(vu, 18), rd(vu, 19)));
    /* 1E7  SUB.xyzw vf24, vf20, vf21      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 20), rd(vu, 21)));
    /* 1E8  ABS.y vf25, vf25               ; NOP */
    wr(vu, 25, VY, vabs(rd(vu, 25)));
    /* 1E9-1EB  NOP ; NOP */
    /* 1EC  MULy.xyzw vf24, vf24, vf25y    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 25, 1)));
    /* 1ED  MULy.xyzw vf22, vf22, vf25y    ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vmul(rd(vu, 22), bc(vu, 25, 1)));
    /* 1EE  MULy.xyzw vf23, vf23, vf25y    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 25, 1)));
    /* 1EF  NOP ; NOP */
    /* 1F0  ADD.xyzw vf20, vf21, vf24      ; NOP */
    wr(vu, 20, VX|VY|VZ|VW, vadd(rd(vu, 21), rd(vu, 24)));
    /* 1F1  ADD.xyzw vf18, vf19, vf22      ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vadd(rd(vu, 19), rd(vu, 22)));
    /* 1F2  ADD.xyzw vf16, vf17, vf23      ; FCSET 0x000000 */
    wr(vu, 16, VX|VY|VZ|VW, vadd(rd(vu, 17), rd(vu, 23)));
    vu->clip = 0x0;
    /* 1F3  NOP                            ; IADDIU vi10, vi10, 0x3 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);
    /* 1F4  NOP                            ; SQ.xyzw vf20, -1(vi10) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 1F5  NOP                            ; SQ.xyzw vf18, -2(vi10) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 1F6  NOP                            ; IBNE vi12, vi00, 0x1A3 */
    br = vu->vi[12] != 0;
    /* 1F7  NOP                            ; SQ.xyzw vf16, -3(vi10) */  /* delay slot */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x1A3;
    /* Close A and clip against -x (d = x + w), A -> B. */
L_0x1F8:
    /* 1F8  NOP                            ; IBEQ vi13, vi00, 0x258 */
    br = vu->vi[13] == 0;
    /* 1F9  NOP                            ; LQ.xyzw vf18, 436(vi08) */  /* delay slot */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[8] + 436);
    if (br)
        goto L_0x258;
    /* 1FA  NOP                            ; IADD vi12, vi00, vi13 */
    vu->vi[12] = (short)(vu->vi[13]);
    /* 1FB  NOP                            ; LQ.xyzw vf16, 434(vi08) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[8] + 434);
    /* 1FC  NOP                            ; LQ.xyzw vf17, 435(vi08) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[8] + 435);
    /* 1FD  NOP                            ; IADDIU vi03, vi08, 0x1B2 */
    vu->vi[3] = (short)(vu->vi[8] + 0x1B2);
    /* 1FE  NOP                            ; IADDIU vi13, vi00, 0x0 */
    vu->vi[13] = (short)(0x0);
    /* 1FF  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 200  NOP                            ; SQI.xyzw vf17, (vi10++) */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10]++);
    /* 201  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 202  NOP                            ; IADDIU vi10, vi08, 0x1D0 */
    vu->vi[10] = (short)(vu->vi[8] + 0x1D0);
L_0x203:
    /* 203  NOP                            ; LQ.xyzw vf20, 2(vi03) */
    lq(vu, 20, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 204  NOP                            ; LQ.xyzw vf21, 5(vi03) */
    lq(vu, 21, VX|VY|VZ|VW, vu->vi[3] + 5);
    /* 205  NOP                            ; LQ.xyzw vf18, 1(vi03) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 206  NOP                            ; LQ.xyzw vf19, 4(vi03) */
    lq(vu, 19, VX|VY|VZ|VW, vu->vi[3] + 4);
    /* 207  CLIPw.xyz vf20, vf20w          ; LQ.xyzw vf16, 0(vi03) */
    vclip(vu, rd(vu, 20), vu->vf[20][3]);
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[3]);
    /* 208  CLIPw.xyz vf21, vf21w          ; LQ.xyzw vf17, 3(vi03) */
    vclip(vu, rd(vu, 21), vu->vf[21][3]);
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 209  ADDw.x vf22, vf21, vf21w       ; IADDI vi12, vi12, -1 */
    wr(vu, 22, VX, vadd(rd(vu, 21), bc(vu, 21, 3)));
    vu->vi[12] = (short)(vu->vi[12] - 1);
    /* 20A  ADDw.x vf23, vf20, vf20w       ; IADDIU vi03, vi03, 0x3 */
    wr(vu, 23, VX, vadd(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[3] = (short)(vu->vi[3] + 0x3);
    /* 20B  ADDw.x vf24, vf21, vf21w       ; NOP */
    wr(vu, 24, VX, vadd(rd(vu, 21), bc(vu, 21, 3)));
    /* 20C  ADDw.x vf25, vf20, vf20w       ; FCOR vi01, 0xFFFF7D */
    wr(vu, 25, VX, vadd(rd(vu, 20), bc(vu, 20, 3)));
    vu->vi[1] = (short)(((vu->clip | 0xFFFF7D) & 0xFFFFFF) == 0xFFFFFF);
    /* 20D  NOP                            ; IBLEZ vi01, 0x213 */
    br = vu->vi[1] <= 0;
    /* 20E  SUBx.x vf22, vf22, vf23x       ; NOP */  /* delay slot */
    wr(vu, 22, VX, vsub(rd(vu, 22), bc(vu, 23, 0)));
    if (br)
        goto L_0x213;
    /* 20F  NOP                            ; IBNE vi12, vi00, 0x203 */
    br = vu->vi[12] != 0;
    /* 210  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x203;
    /* 211  NOP                            ; B 0x258 */
    /* 212  NOP                            ; NOP */  /* delay slot */
    goto L_0x258;
    /* Same edge cases for -x (bits 1 and 7). */
L_0x213:
    /* 213  NOP                            ; FCOR vi01, 0xFFFFFD */
    vu->vi[1] = (short)(((vu->clip | 0xFFFFFD) & 0xFFFFFF) == 0xFFFFFF);
    /* 214  SUBx.x vf25, vf25, vf24x       ; IBGTZ vi01, 0x220 */
    wr(vu, 25, VX, vsub(rd(vu, 25), bc(vu, 24, 0)));
    br = vu->vi[1] > 0;
    /* 215  NOP                            ; FCOR vi01, 0xFFFF7F */  /* delay slot */
    vu->vi[1] = (short)(((vu->clip | 0xFFFF7F) & 0xFFFFFF) == 0xFFFFFF);
    if (br)
        goto L_0x220;
    /* 216  NOP                            ; IBGTZ vi01, 0x23D */
    br = vu->vi[1] > 0;
    /* 217  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x23D;
    /* 218  NOP                            ; SQI.xyzw vf16, (vi10++) */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]++);
    /* 219  NOP                            ; SQI.xyzw vf18, (vi10++) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10]++);
    /* 21A  NOP                            ; SQI.xyzw vf20, (vi10++) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10]++);
    /* 21B  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 21C  NOP                            ; IBNE vi12, vi00, 0x203 */
    br = vu->vi[12] != 0;
    /* 21D  NOP                            ; FCSET 0x000000 */  /* delay slot */
    vu->clip = 0x0;
    if (br)
        goto L_0x203;
    /* 21E  NOP                            ; B 0x258 */
    /* 21F  NOP                            ; NOP */  /* delay slot */
    goto L_0x258;
L_0x220:
    /* 220  NOP                            ; DIV Q, vf00w, vf22x */
    vu->q = 1.0f / vu->vf[22][0];
    /* 221  NOP                            ; IADDIU vi13, vi13, 0x2 */
    vu->vi[13] = (short)(vu->vi[13] + 0x2);
    /* 222-226  NOP ; NOP */
    /* 227  MULq.x vf22, vf23, Q           ; NOP */
    wr(vu, 22, VX, vmul(rd(vu, 23), bq(vu)));
    /* 228  SUB.xyzw vf25, vf17, vf16      ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vsub(rd(vu, 17), rd(vu, 16)));
    /* 229  SUB.xyzw vf24, vf19, vf18      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 19), rd(vu, 18)));
    /* 22A  SUB.xyzw vf23, vf21, vf20      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 21), rd(vu, 20)));
    /* 22B  ABS.x vf22, vf22               ; NOP */
    wr(vu, 22, VX, vabs(rd(vu, 22)));
    /* 22C-22E  NOP ; NOP */
    /* 22F  MULx.xyzw vf23, vf23, vf22x    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 22, 0)));
    /* 230  MULx.xyzw vf24, vf24, vf22x    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 22, 0)));
    /* 231  MULx.xyzw vf25, vf25, vf22x    ; NOP */
    wr(vu, 25, VX|VY|VZ|VW, vmul(rd(vu, 25), bc(vu, 22, 0)));
    /* 232  NOP                            ; FCSET 0x000000 */
    vu->clip = 0x0;
    /* 233  ADD.xyzw vf21, vf20, vf23      ; SQ.xyzw vf16, 0(vi10) */
    wr(vu, 21, VX|VY|VZ|VW, vadd(rd(vu, 20), rd(vu, 23)));
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10]);
    /* 234  ADD.xyzw vf19, vf18, vf24      ; SQ.xyzw vf18, 1(vi10) */
    wr(vu, 19, VX|VY|VZ|VW, vadd(rd(vu, 18), rd(vu, 24)));
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] + 1);
    /* 235  ADD.xyzw vf17, vf16, vf25      ; SQ.xyzw vf20, 2(vi10) */
    wr(vu, 17, VX|VY|VZ|VW, vadd(rd(vu, 16), rd(vu, 25)));
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] + 2);
    /* 236  NOP                            ; IADDIU vi10, vi10, 0x6 */
    vu->vi[10] = (short)(vu->vi[10] + 0x6);
    /* 237  NOP                            ; SQ.xyzw vf21, -1(vi10) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 238  NOP                            ; SQ.xyzw vf19, -2(vi10) */
    sq(vu, 19, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 239  NOP                            ; IBNE vi12, vi00, 0x203 */
    br = vu->vi[12] != 0;
    /* 23A  NOP                            ; SQ.xyzw vf17, -3(vi10) */  /* delay slot */
    sq(vu, 17, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x203;
    /* 23B  NOP                            ; B 0x258 */
    /* 23C  NOP                            ; NOP */  /* delay slot */
    goto L_0x258;
L_0x23D:
    /* 23D  NOP                            ; DIV Q, vf00w, vf25x */
    vu->q = 1.0f / vu->vf[25][0];
    /* 23E  NOP                            ; IADDIU vi13, vi13, 0x1 */
    vu->vi[13] = (short)(vu->vi[13] + 0x1);
    /* 23F-243  NOP ; NOP */
    /* 244  MULq.x vf25, vf24, Q           ; NOP */
    wr(vu, 25, VX, vmul(rd(vu, 24), bq(vu)));
    /* 245  SUB.xyzw vf23, vf16, vf17      ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vsub(rd(vu, 16), rd(vu, 17)));
    /* 246  SUB.xyzw vf22, vf18, vf19      ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vsub(rd(vu, 18), rd(vu, 19)));
    /* 247  SUB.xyzw vf24, vf20, vf21      ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vsub(rd(vu, 20), rd(vu, 21)));
    /* 248  ABS.x vf25, vf25               ; NOP */
    wr(vu, 25, VX, vabs(rd(vu, 25)));
    /* 249-24B  NOP ; NOP */
    /* 24C  MULx.xyzw vf24, vf24, vf25x    ; NOP */
    wr(vu, 24, VX|VY|VZ|VW, vmul(rd(vu, 24), bc(vu, 25, 0)));
    /* 24D  MULx.xyzw vf22, vf22, vf25x    ; NOP */
    wr(vu, 22, VX|VY|VZ|VW, vmul(rd(vu, 22), bc(vu, 25, 0)));
    /* 24E  MULx.xyzw vf23, vf23, vf25x    ; NOP */
    wr(vu, 23, VX|VY|VZ|VW, vmul(rd(vu, 23), bc(vu, 25, 0)));
    /* 24F  NOP ; NOP */
    /* 250  ADD.xyzw vf20, vf21, vf24      ; NOP */
    wr(vu, 20, VX|VY|VZ|VW, vadd(rd(vu, 21), rd(vu, 24)));
    /* 251  ADD.xyzw vf18, vf19, vf22      ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vadd(rd(vu, 19), rd(vu, 22)));
    /* 252  ADD.xyzw vf16, vf17, vf23      ; FCSET 0x000000 */
    wr(vu, 16, VX|VY|VZ|VW, vadd(rd(vu, 17), rd(vu, 23)));
    vu->clip = 0x0;
    /* 253  NOP                            ; IADDIU vi10, vi10, 0x3 */
    vu->vi[10] = (short)(vu->vi[10] + 0x3);
    /* 254  NOP                            ; SQ.xyzw vf20, -1(vi10) */
    sq(vu, 20, VX|VY|VZ|VW, vu->vi[10] - 1);
    /* 255  NOP                            ; SQ.xyzw vf18, -2(vi10) */
    sq(vu, 18, VX|VY|VZ|VW, vu->vi[10] - 2);
    /* 256  NOP                            ; IBNE vi12, vi00, 0x203 */
    br = vu->vi[12] != 0;
    /* 257  NOP                            ; SQ.xyzw vf16, -3(vi10) */  /* delay slot */
    sq(vu, 16, VX|VY|VZ|VW, vu->vi[10] - 3);
    if (br)
        goto L_0x203;
    /* Output buffer room: vi14 >= 0 when the current buffer (TOP+0xD9 up to 0x125, or TOP+0x146
     * up to 0x191) is full. The polygon's tag = vf12 with nloop = vi13 (vertex count), plus EOP
     * when the buffer is full or this is the last triangle (vi06 == 1); written in front of the
     * vertices (-1(vi09)). */
L_0x258:
    /* 258  NOP                            ; IADDIU vi04, vi08, 0x146 */
    vu->vi[4] = (short)(vu->vi[8] + 0x146);
    /* 259  NOP                            ; ISUB vi14, vi09, vi04 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);
    /* 25A  NOP ; NOP */
    /* 25B  NOP                            ; IBGTZ vi14, 0x260 */
    br = vu->vi[14] > 0;
    /* 25C  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x260;
    /* 25D  NOP                            ; IADDIU vi04, vi08, 0x125 */
    vu->vi[4] = (short)(vu->vi[8] + 0x125);
    /* 25E  NOP                            ; B 0x262 */
    /* 25F  NOP                            ; ISUB vi14, vi09, vi04 */  /* delay slot */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);
    goto L_0x262;
L_0x260:
    /* 260  NOP                            ; IADDIU vi04, vi08, 0x191 */
    vu->vi[4] = (short)(vu->vi[8] + 0x191);
    /* 261  NOP                            ; ISUB vi14, vi09, vi04 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);
L_0x262:
    /* 262  NOP                            ; IADDIU vi03, vi00, 0x1 */
    vu->vi[3] = (short)(0x1);
    /* 263  NOP                            ; IBGEZ vi14, 0x267 */
    br = vu->vi[14] >= 0;
    /* 264  NOP                            ; IADD vi04, vi00, vi13 */  /* delay slot */
    vu->vi[4] = (short)(vu->vi[13]);
    if (br)
        goto L_0x267;
    /* 265  NOP                            ; IBNE vi03, vi06, 0x26A */
    br = vu->vi[3] != vu->vi[6];
    /* 266  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x26A;
L_0x267:
    /* 267  NOP                            ; IADDIU vi03, vi00, 0x7FFF */
    vu->vi[3] = (short)(0x7FFF);
    /* 268  NOP                            ; IADDIU vi03, vi03, 0x1 */
    vu->vi[3] = (short)(vu->vi[3] + 0x1);
    /* 269  NOP                            ; IOR vi04, vi04, vi03 */
    vu->vi[4] = (short)(vu->vi[4] | vu->vi[3]);
L_0x26A:
    /* 26A  NOP                            ; MFIR.x vf12, vi04 */
    mfir(vu, 12, VX, vu->vi[4]);
    /* 26B-26C  NOP ; NOP */
    /* 26D  NOP                            ; IBEQ vi13, vi00, 0x294 */
    br = vu->vi[13] == 0;
    /* 26E  NOP                            ; SQ.xyzw vf12, -1(vi09) */  /* delay slot */
    sq(vu, 12, VX|VY|VZ|VW, vu->vi[9] - 1);
    if (br)
        goto L_0x294;
    /* Project the polygon (buffer B) as a fan: screen = M2 * position, q = 1 / screen.w, fog =
     * clamp(vf10.y - min(z, vf10.z) * vf10.x, 0, vf10.w); sends st * q / q, FTOI0(colour),
     * FTOI4(xyz * q, fog). Software pipelined (the loop body 0x281-0x293 finishes one vertex and
     * starts the next). */
    /* 26F  NOP                            ; IADDIU vi03, vi08, 0x1D0 */
    vu->vi[3] = (short)(vu->vi[8] + 0x1D0);
    /* 270  NOP                            ; LQ.xyzw vf18, 2(vi03) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 271  NOP                            ; LQ.xyzw vf16, 0(vi03) */
    lq(vu, 16, VX|VY|VZ|VW, vu->vi[3]);
    /* 272  NOP                            ; LQ.xyzw vf17, 1(vi03) */
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 273  NOP                            ; IADDI vi03, vi03, 3 */
    vu->vi[3] = (short)(vu->vi[3] + 3);
    /* 274  MINI.z vf20, vf18, vf10        ; NOP */
    wr(vu, 20, VZ, vmin(rd(vu, 18), rd(vu, 10)));
    /* 275  MULAx.xyzw ACC, vf05, vf18x    ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 5), bc(vu, 18, 0)));
    /* 276  MADDAy.xyzw ACC, vf06, vf18y   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 6), bc(vu, 18, 1)));
    /* 277  MADDAz.xyzw ACC, vf07, vf18z   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 7), bc(vu, 18, 2)));
    /* 278  MULx.z vf20, vf20, vf10x       ; NOP */
    wr(vu, 20, VZ, vmul(rd(vu, 20), bc(vu, 10, 0)));
    /* 279  MADDw.xyzw vf21, vf08, vf18w   ; NOP */
    wr(vu, 21, VX|VY|VZ|VW, vmadd(vu, rd(vu, 8), bc(vu, 18, 3)));
    /* 27A  NOP                            ; LQ.xyzw vf18, 2(vi03) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 27B-27C  NOP ; NOP */
    /* 27D  NOP                            ; DIV Q, vf00w, vf21w */
    vu->q = 1.0f / vu->vf[21][3];
    /* 27E-27F  NOP ; NOP */
    /* 280  SUBz.y vf23, vf10, vf20z       ; NOP */
    wr(vu, 23, VY, vsub(rd(vu, 10), bc(vu, 20, 2)));
L_0x281:
    /* 281  FTOI0.xyzw vf27, vf17          ; NOP */
    wr(vu, 27, VX|VY|VZ|VW, vftoi(rd(vu, 17), 1.0f));
    /* 282  MINI.z vf20, vf18, vf10        ; MOVE.z vf16, vf09 */
    wr(vu, 20, VZ, vmin(rd(vu, 18), rd(vu, 10)));
    wr(vu, 16, VZ, rd(vu, 9));
    /* 283  MULAx.xyzw ACC, vf05, vf18x    ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 5), bc(vu, 18, 0)));
    /* 284  MINIy.w vf23, vf10, vf23y      ; IADDI vi13, vi13, -1 */
    wr(vu, 23, VW, vmin(rd(vu, 10), bc(vu, 23, 1)));
    vu->vi[13] = (short)(vu->vi[13] - 1);
    /* 285  MULq.xyz vf22, vf21, Q         ; LQ.xyzw vf17, 1(vi03) */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 21), bq(vu)));
    lq(vu, 17, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 286  MULq.xyz vf15, vf16, Q         ; NOP */
    wr(vu, 15, VX|VY|VZ, vmul(rd(vu, 16), bq(vu)));
    /* 287  MADDAy.xyzw ACC, vf06, vf18y   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 6), bc(vu, 18, 1)));
    /* 288  MAXx.w vf22, vf23, vf00x       ; NOP */
    wr(vu, 22, VW, vmax(rd(vu, 23), bc(vu, 0, 0)));
    /* 289  NOP                            ; LQ.xyz vf16, 0(vi03) */
    lq(vu, 16, VX|VY|VZ, vu->vi[3]);
    /* 28A  MADDAz.xyzw ACC, vf07, vf18z   ; SQI.xyz vf15, (vi09++) */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 7), bc(vu, 18, 2)));
    sq(vu, 15, VX|VY|VZ, vu->vi[9]++);
    /* 28B  MULx.z vf20, vf20, vf10x       ; SQI.xyzw vf27, (vi09++) */
    wr(vu, 20, VZ, vmul(rd(vu, 20), bc(vu, 10, 0)));
    sq(vu, 27, VX|VY|VZ|VW, vu->vi[9]++);
    /* 28C  MADDw.xyzw vf21, vf08, vf18w   ; IADDI vi03, vi03, 3 */
    wr(vu, 21, VX|VY|VZ|VW, vmadd(vu, rd(vu, 8), bc(vu, 18, 3)));
    vu->vi[3] = (short)(vu->vi[3] + 3);
    /* 28D  FTOI4.xyzw vf22, vf22          ; LQ.xyzw vf18, 2(vi03) */
    wr(vu, 22, VX|VY|VZ|VW, vftoi(rd(vu, 22), 16.0f));
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 28E-28F  NOP ; NOP */
    /* 290  NOP                            ; DIV Q, vf00w, vf21w */
    vu->q = 1.0f / vu->vf[21][3];
    /* 291  NOP                            ; SQI.xyzw vf22, (vi09++) */
    sq(vu, 22, VX|VY|VZ|VW, vu->vi[9]++);
    /* 292  NOP                            ; IBGTZ vi13, 0x281 */
    br = vu->vi[13] > 0;
    /* 293  SUBz.y vf23, vf10, vf20z       ; NOP */  /* delay slot */
    wr(vu, 23, VY, vsub(rd(vu, 10), bc(vu, 20, 2)));
    if (br)
        goto L_0x281;
    /* Next triangle: kick the buffer when it is full (0x2A6), else loop to 0x066 while vi06 != 0;
     * after the last triangle kick the packet and switch buffers (TOP+0xD9 <-> TOP+0x146). */
L_0x294:
    /* 294  NOP                            ; IADDI vi06, vi06, -1 */
    vu->vi[6] = (short)(vu->vi[6] - 1);
    /* 295  NOP                            ; IBGEZ vi14, 0x2A6 */
    br = vu->vi[14] >= 0;
    /* 296  NOP                            ; IADDIU vi09, vi09, 0x1 */  /* delay slot */
    vu->vi[9] = (short)(vu->vi[9] + 0x1);
    if (br)
        goto L_0x2A6;
    /* 297  NOP                            ; IBNE vi06, vi00, 0x066 */
    br = vu->vi[6] != 0;
    /* 298  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x066;
    /* 299  NOP                            ; IADDIU vi04, vi08, 0x146 */
    vu->vi[4] = (short)(vu->vi[8] + 0x146);
    /* 29A  NOP                            ; ISUB vi14, vi09, vi04 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);
    /* 29B  NOP ; NOP */
    /* 29C  NOP                            ; IBGTZ vi14, 0x2A2 */
    br = vu->vi[14] > 0;
    /* 29D  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x2A2;
    /* 29E  NOP                            ; IADDIU vi11, vi08, 0xD9 */
    vu->vi[11] = (short)(vu->vi[8] + 0xD9);
    /* 29F  NOP                            ; IADDIU vi09, vi08, 0x147 */
    vu->vi[9] = (short)(vu->vi[8] + 0x147);
    /* 2A0  NOP                            ; B 0x00D */
    /* 2A1  NOP                            ; XGKICK vi11 */  /* delay slot */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);
    goto L_0x00D;
L_0x2A2:
    /* 2A2  NOP                            ; IADDIU vi11, vi08, 0x146 */
    vu->vi[11] = (short)(vu->vi[8] + 0x146);
    /* 2A3  NOP                            ; IADDIU vi09, vi08, 0xDA */
    vu->vi[9] = (short)(vu->vi[8] + 0xDA);
    /* 2A4  NOP                            ; B 0x00D */
    /* 2A5  NOP                            ; XGKICK vi11 */  /* delay slot */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);
    goto L_0x00D;
L_0x2A6:
    /* 2A6  NOP                            ; IADDIU vi04, vi08, 0x146 */
    vu->vi[4] = (short)(vu->vi[8] + 0x146);
    /* 2A7  NOP                            ; ISUB vi14, vi09, vi04 */
    vu->vi[14] = (short)(vu->vi[9] - vu->vi[4]);
    /* 2A8  NOP ; NOP */
    /* 2A9  NOP                            ; IBGTZ vi14, 0x2B1 */
    br = vu->vi[14] > 0;
    /* 2AA  NOP                            ; NOP */  /* delay slot */
    if (br)
        goto L_0x2B1;
    /* 2AB  NOP                            ; IADDIU vi11, vi08, 0xD9 */
    vu->vi[11] = (short)(vu->vi[8] + 0xD9);
    /* 2AC  NOP                            ; IADDIU vi09, vi08, 0x147 */
    vu->vi[9] = (short)(vu->vi[8] + 0x147);
    /* 2AD  NOP                            ; IBEQ vi06, vi00, 0x00D */
    br = vu->vi[6] == 0;
    /* 2AE  NOP                            ; XGKICK vi11 */  /* delay slot */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);
    if (br)
        goto L_0x00D;
    /* 2AF  NOP                            ; B 0x066 */
    /* 2B0  NOP                            ; NOP */  /* delay slot */
    goto L_0x066;
L_0x2B1:
    /* 2B1  NOP                            ; IADDIU vi11, vi08, 0x146 */
    vu->vi[11] = (short)(vu->vi[8] + 0x146);
    /* 2B2  NOP                            ; IADDIU vi09, vi08, 0xDA */
    vu->vi[9] = (short)(vu->vi[8] + 0xDA);
    /* 2B3  NOP                            ; IBEQ vi06, vi00, 0x00D */
    br = vu->vi[6] == 0;
    /* 2B4  NOP                            ; XGKICK vi11 */  /* delay slot */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);
    if (br)
        goto L_0x00D;
    /* 2B5  NOP                            ; B 0x066 */
    /* 2B6  NOP                            ; NOP */  /* delay slot */
    goto L_0x066;
    /* Whole quad inside: project the 4 vertices (same maths as 0x26F) into the strip packet after
     * vf13, kick TOP+0xD9 and end. */
L_0x2B7:
    /* 2B7  NOP                            ; LQ.xyz vf20, 8(vi08) */
    lq(vu, 20, VX|VY|VZ, vu->vi[8] + 8);
    /* 2B8  NOP                            ; LQ.xyzw vf15, 0(vi08) */
    lq(vu, 15, VX|VY|VZ|VW, vu->vi[8]);
    /* 2B9  NOP                            ; LQ.xyzw vf25, 4(vi08) */
    lq(vu, 25, VX|VY|VZ|VW, vu->vi[8] + 4);
    /* 2BA  NOP                            ; LQ.xyzw vf18, 8(vi08) */
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[8] + 8);
    /* 2BB  NOP                            ; LQ.xyzw vf30, 4(vi08) */
    lq(vu, 30, VX|VY|VZ|VW, vu->vi[8] + 4);
    /* 2BC  NOP                            ; LQ.xy vf16, 0(vi08) */
    lq(vu, 16, VX|VY, vu->vi[8]);
    /* 2BD  NOP                            ; IADDIU vi02, vi08, 0x0 */
    vu->vi[2] = (short)(vu->vi[8]);
    /* 2BE  NOP                            ; IADDIU vi03, vi08, 0x4 */
    vu->vi[3] = (short)(vu->vi[8] + 0x4);
    /* 2BF  NOP                            ; IADDIU vi04, vi08, 0x8 */
    vu->vi[4] = (short)(vu->vi[8] + 0x8);
    /* 2C0  MINI.z vf20, vf18, vf10        ; MOVE.z vf16, vf09 */
    wr(vu, 20, VZ, vmin(rd(vu, 18), rd(vu, 10)));
    wr(vu, 16, VZ, rd(vu, 9));
    /* 2C1  MULAx.xyzw ACC, vf05, vf18x    ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 5), bc(vu, 18, 0)));
    /* 2C2  MADDAy.xyzw ACC, vf06, vf18y   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 6), bc(vu, 18, 1)));
    /* 2C3  MADDAz.xyzw ACC, vf07, vf18z   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 7), bc(vu, 18, 2)));
    /* 2C4  MADDw.xyzw vf18, vf08, vf18w   ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vmadd(vu, rd(vu, 8), bc(vu, 18, 3)));
    /* 2C5  MULx.z vf20, vf20, vf10x       ; NOP */
    wr(vu, 20, VZ, vmul(rd(vu, 20), bc(vu, 10, 0)));
    /* 2C6-2C7  NOP ; NOP */
    /* 2C8  NOP                            ; DIV Q, vf00w, vf18w */
    vu->q = 1.0f / vu->vf[18][3];
    /* 2C9  NOP                            ; MOVE.xyz vf25, vf18 */
    wr(vu, 25, VX|VY|VZ, rd(vu, 18));
    /* 2CA-2CC  NOP ; NOP */
    /* 2CD  SUBz.y vf24, vf10, vf20z       ; NOP */
    wr(vu, 24, VY, vsub(rd(vu, 10), bc(vu, 20, 2)));
    /* 2CE  FTOI0.xyzw vf31, vf30          ; LQ.xyzw vf18, 1(vi04) */
    wr(vu, 31, VX|VY|VZ|VW, vftoi(rd(vu, 30), 1.0f));
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[4] + 1);
    /* 2CF  MULq.xyz vf21, vf25, Q         ; NOP */
    wr(vu, 21, VX|VY|VZ, vmul(rd(vu, 25), bq(vu)));
    /* 2D0  MULq.xyz vf22, vf16, Q         ; NOP */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 16), bq(vu)));
    /* 2D1  MINIy.w vf21, vf10, vf24y      ; NOP */
    wr(vu, 21, VW, vmin(rd(vu, 10), bc(vu, 24, 1)));
    /* 2D2  MINI.z vf20, vf18, vf10        ; LQ.xyzw vf30, 1(vi03) */
    wr(vu, 20, VZ, vmin(rd(vu, 18), rd(vu, 10)));
    lq(vu, 30, VX|VY|VZ|VW, vu->vi[3] + 1);
    /* 2D3  NOP ; NOP */
    /* 2D4  MULAx.xyzw ACC, vf05, vf18x    ; SQI.xyz vf22, (vi09++) */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 5), bc(vu, 18, 0)));
    sq(vu, 22, VX|VY|VZ, vu->vi[9]++);
    /* 2D5  NOP                            ; SQI.xyzw vf31, (vi09++) */
    sq(vu, 31, VX|VY|VZ|VW, vu->vi[9]++);
    /* 2D6  MADDAy.xyzw ACC, vf06, vf18y   ; LQ.xy vf16, 1(vi02) */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 6), bc(vu, 18, 1)));
    lq(vu, 16, VX|VY, vu->vi[2] + 1);
    /* 2D7  MADDAz.xyzw ACC, vf07, vf18z   ; MOVE.z vf16, vf09 */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 7), bc(vu, 18, 2)));
    wr(vu, 16, VZ, rd(vu, 9));
    /* 2D8  MADDw.xyzw vf18, vf08, vf18w   ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vmadd(vu, rd(vu, 8), bc(vu, 18, 3)));
    /* 2D9  FTOI4.xyzw vf21, vf21          ; NOP */
    wr(vu, 21, VX|VY|VZ|VW, vftoi(rd(vu, 21), 16.0f));
    /* 2DA  MULx.z vf20, vf20, vf10x       ; NOP */
    wr(vu, 20, VZ, vmul(rd(vu, 20), bc(vu, 10, 0)));
    /* 2DB  NOP ; NOP */
    /* 2DC  NOP                            ; DIV Q, vf00w, vf18w */
    vu->q = 1.0f / vu->vf[18][3];
    /* 2DD  NOP                            ; MOVE.xyz vf25, vf18 */
    wr(vu, 25, VX|VY|VZ, rd(vu, 18));
    /* 2DE  NOP ; NOP */
    /* 2DF  NOP                            ; SQI.xyzw vf21, (vi09++) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[9]++);
    /* 2E0-2E1  NOP ; NOP */
    /* 2E2  SUBz.y vf24, vf10, vf20z       ; NOP */
    wr(vu, 24, VY, vsub(rd(vu, 10), bc(vu, 20, 2)));
    /* 2E3  FTOI0.xyzw vf31, vf30          ; LQ.xyzw vf18, 2(vi04) */
    wr(vu, 31, VX|VY|VZ|VW, vftoi(rd(vu, 30), 1.0f));
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[4] + 2);
    /* 2E4  MULq.xyz vf21, vf25, Q         ; NOP */
    wr(vu, 21, VX|VY|VZ, vmul(rd(vu, 25), bq(vu)));
    /* 2E5  MULq.xyz vf22, vf16, Q         ; NOP */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 16), bq(vu)));
    /* 2E6  MINIy.w vf21, vf10, vf24y      ; NOP */
    wr(vu, 21, VW, vmin(rd(vu, 10), bc(vu, 24, 1)));
    /* 2E7  MINI.z vf20, vf18, vf10        ; LQ.xyzw vf30, 2(vi03) */
    wr(vu, 20, VZ, vmin(rd(vu, 18), rd(vu, 10)));
    lq(vu, 30, VX|VY|VZ|VW, vu->vi[3] + 2);
    /* 2E8  NOP ; NOP */
    /* 2E9  MULAx.xyzw ACC, vf05, vf18x    ; SQI.xyz vf22, (vi09++) */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 5), bc(vu, 18, 0)));
    sq(vu, 22, VX|VY|VZ, vu->vi[9]++);
    /* 2EA  NOP                            ; SQI.xyzw vf31, (vi09++) */
    sq(vu, 31, VX|VY|VZ|VW, vu->vi[9]++);
    /* 2EB  MADDAy.xyzw ACC, vf06, vf18y   ; LQ.xy vf16, 2(vi02) */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 6), bc(vu, 18, 1)));
    lq(vu, 16, VX|VY, vu->vi[2] + 2);
    /* 2EC  MADDAz.xyzw ACC, vf07, vf18z   ; MOVE.z vf16, vf09 */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 7), bc(vu, 18, 2)));
    wr(vu, 16, VZ, rd(vu, 9));
    /* 2ED  MADDw.xyzw vf18, vf08, vf18w   ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vmadd(vu, rd(vu, 8), bc(vu, 18, 3)));
    /* 2EE  FTOI4.xyzw vf21, vf21          ; NOP */
    wr(vu, 21, VX|VY|VZ|VW, vftoi(rd(vu, 21), 16.0f));
    /* 2EF  MULx.z vf20, vf20, vf10x       ; NOP */
    wr(vu, 20, VZ, vmul(rd(vu, 20), bc(vu, 10, 0)));
    /* 2F0  NOP ; NOP */
    /* 2F1  NOP                            ; DIV Q, vf00w, vf18w */
    vu->q = 1.0f / vu->vf[18][3];
    /* 2F2  NOP                            ; MOVE.xyz vf25, vf18 */
    wr(vu, 25, VX|VY|VZ, rd(vu, 18));
    /* 2F3  NOP ; NOP */
    /* 2F4  NOP                            ; SQI.xyzw vf21, (vi09++) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[9]++);
    /* 2F5-2F6  NOP ; NOP */
    /* 2F7  SUBz.y vf24, vf10, vf20z       ; NOP */
    wr(vu, 24, VY, vsub(rd(vu, 10), bc(vu, 20, 2)));
    /* 2F8  FTOI0.xyzw vf31, vf30          ; NOP */
    wr(vu, 31, VX|VY|VZ|VW, vftoi(rd(vu, 30), 1.0f));
    /* 2F9  MULq.xyz vf21, vf25, Q         ; NOP */
    wr(vu, 21, VX|VY|VZ, vmul(rd(vu, 25), bq(vu)));
    /* 2FA  MULq.xyz vf22, vf16, Q         ; LQ.xyzw vf18, 3(vi04) */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 16), bq(vu)));
    lq(vu, 18, VX|VY|VZ|VW, vu->vi[4] + 3);
    /* 2FB-2FC  NOP ; NOP */
    /* 2FD  MINI.z vf20, vf18, vf10        ; NOP */
    wr(vu, 20, VZ, vmin(rd(vu, 18), rd(vu, 10)));
    /* 2FE  MULAx.xyzw ACC, vf05, vf18x    ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmul(rd(vu, 5), bc(vu, 18, 0)));
    /* 2FF  MADDAy.xyzw ACC, vf06, vf18y   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 6), bc(vu, 18, 1)));
    /* 300  MADDAz.xyzw ACC, vf07, vf18z   ; NOP */
    wracc(vu, VX|VY|VZ|VW, vmadd(vu, rd(vu, 7), bc(vu, 18, 2)));
    /* 301  MADDw.xyzw vf18, vf08, vf18w   ; NOP */
    wr(vu, 18, VX|VY|VZ|VW, vmadd(vu, rd(vu, 8), bc(vu, 18, 3)));
    /* 302  NOP ; NOP */
    /* 303  MINIy.w vf21, vf10, vf24y      ; NOP */
    wr(vu, 21, VW, vmin(rd(vu, 10), bc(vu, 24, 1)));
    /* 304  MULx.z vf20, vf20, vf10x       ; LQ.xy vf16, 3(vi02) */
    wr(vu, 20, VZ, vmul(rd(vu, 20), bc(vu, 10, 0)));
    lq(vu, 16, VX|VY, vu->vi[2] + 3);
    /* 305  NOP                            ; DIV Q, vf00w, vf18w */
    vu->q = 1.0f / vu->vf[18][3];
    /* 306  NOP                            ; MOVE.xyz vf25, vf18 */
    wr(vu, 25, VX|VY|VZ, rd(vu, 18));
    /* 307  FTOI4.xyzw vf21, vf21          ; NOP */
    wr(vu, 21, VX|VY|VZ|VW, vftoi(rd(vu, 21), 16.0f));
    /* 308  SUBz.y vf24, vf10, vf20z       ; MOVE.z vf16, vf09 */
    wr(vu, 24, VY, vsub(rd(vu, 10), bc(vu, 20, 2)));
    wr(vu, 16, VZ, rd(vu, 9));
    /* 309  NOP                            ; SQI.xyz vf22, (vi09++) */
    sq(vu, 22, VX|VY|VZ, vu->vi[9]++);
    /* 30A  NOP                            ; SQI.xyzw vf31, (vi09++) */
    sq(vu, 31, VX|VY|VZ|VW, vu->vi[9]++);
    /* 30B  NOP                            ; SQI.xyzw vf21, (vi09++) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[9]++);
    /* 30C  MINIy.w vf21, vf10, vf24y      ; LQ.xyzw vf30, 3(vi03) */
    wr(vu, 21, VW, vmin(rd(vu, 10), bc(vu, 24, 1)));
    lq(vu, 30, VX|VY|VZ|VW, vu->vi[3] + 3);
    /* 30D  MULq.xyz vf21, vf25, Q         ; NOP */
    wr(vu, 21, VX|VY|VZ, vmul(rd(vu, 25), bq(vu)));
    /* 30E  NOP ; NOP */
    /* 30F  MULq.xyz vf22, vf16, Q         ; NOP */
    wr(vu, 22, VX|VY|VZ, vmul(rd(vu, 16), bq(vu)));
    /* 310  FTOI0.xyzw vf31, vf30          ; NOP */
    wr(vu, 31, VX|VY|VZ|VW, vftoi(rd(vu, 30), 1.0f));
    /* 311  FTOI4.xyzw vf21, vf21          ; NOP */
    wr(vu, 21, VX|VY|VZ|VW, vftoi(rd(vu, 21), 16.0f));
    /* 312  NOP ; NOP */
    /* 313  NOP                            ; SQI.xyz vf22, (vi09++) */
    sq(vu, 22, VX|VY|VZ, vu->vi[9]++);
    /* 314  NOP                            ; SQI.xyzw vf31, (vi09++) */
    sq(vu, 31, VX|VY|VZ|VW, vu->vi[9]++);
    /* 315  NOP                            ; SQI.xyzw vf21, (vi09++) */
    sq(vu, 21, VX|VY|VZ|VW, vu->vi[9]++);
    /* 316  NOP                            ; IADDIU vi11, vi08, 0xD9 */
    vu->vi[11] = (short)(vu->vi[8] + 0xD9);
    /* 317  NOP ; NOP */
    /* 318  NOP                            ; B 0x00D */
    /* 319  NOP                            ; XGKICK vi11 */  /* delay slot */
    vu->xgkick(vu, (unsigned short)vu->vi[11]);
    goto L_0x00D;

}
