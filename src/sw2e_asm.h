/*
 * sw2e_asm.h - the small vector helpers the original wrote in inline assembly: quadword copies
 * (always through $6), VU0 macro operations on 4-float vectors (always $vf1-$vf3, a scalar through
 * $8), min.s / max.s. The PS2 branch holds those instructions: `.set noreorder` keeps the compiler from
 * folding an address into them, as in the original. The PC branch is plain C. Matrices are four rows of
 * four floats with the translation last; a vector goes through them as a row (v' = v * m).
 */
#ifndef SW2E_ASM_H
#define SW2E_ASM_H

#ifndef SW2E_PC

/* The parameter order of the helpers. Arguments are evaluated from the last to the first, which decides
 * the registers: most of the original files evaluate the operands from the first to the output. A file
 * that needs that order defines SW2E_ASM_OUT_LAST before including this header (calls stay the same). */
#ifdef SW2E_ASM_OUT_LAST
#define ASM_P2(a, b) (b, a)
#define ASM_P3(a, b, c) (c, b, a)
#define ASM_P4(a, b, c, d) (d, c, b, a)
#else
#define ASM_P2(a, b) (a, b)
#define ASM_P3(a, b, c) (a, b, c)
#define ASM_P4(a, b, c, d) (a, b, c, d)
#endif

/* out = a (one quadword). The source comes first in the original (it decides the registers). */
static inline void v4_copy_from(const void *a, void *out)
{
    asm {
        .set noreorder
        lq $6, 0(a)
        sq $6, 0(out)
        .set reorder
    }
}

#define v4_copy(out, a) v4_copy_from(a, out)

/* out = a - b. */
static inline void v4_sub_ ASM_P3(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(out)
        .set reorder
    }
}

/* out = a + b. */
static inline void v4_add_ ASM_P3(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(out)
        .set reorder
    }
}

/* out = a * k. */
static inline void v4_scale_ ASM_P3(void *out, const void *a, float k)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        mfc1 $8, k
        qmtc2 $8, vf2
        vmulx.xyzw vf3, vf1, vf2x
        sqc2 vf3, 0(out)
        .set reorder
    }
}

static inline float f_min(float a, float b)
{
    float r;

    asm {
        min.s r, a, b
    }
    return r;
}

static inline float f_max(float a, float b)
{
    float r;

    asm {
        max.s r, a, b
    }
    return r;
}

/* m = the unit matrix. */
static inline void m4_unit(void *m)
{
    asm {
        .set noreorder
        vsub.xyzw vf1, vf0, vf0
        vadd.w vf1, vf1, vf0
        vmr32.xyzw vf2, vf1
        vmr32.xyzw vf3, vf2
        vmr32.xyzw vf4, vf3
        sqc2 vf1, 48(m)
        sqc2 vf2, 32(m)
        sqc2 vf3, 16(m)
        sqc2 vf4, 0(m)
        .set reorder
    }
}

/* The VU0 micro subroutines: sin(x), and the angle of (x, z). */
static inline float f_sin(float x)
{
    float r;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        vcallms 0x0
        qmfc2.i $9, vf1
        mtc1 $9, r
        .set reorder
    }
    return r;
}

static inline float f_angle_ ASM_P2(float x, float z)
{
    float r;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        mfc1 $9, z
        qmtc2 $9, vf2
        vcallms 0x30
        qmfc2.i $9, vf1
        mtc1 $9, r
        .set reorder
    }
    return r;
}

/* out = a * b, component by component. */
static inline void v4_mul_ ASM_P3(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vmul.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(out)
        .set reorder
    }
}

/* out = a / k. */
static inline void v4_div_ ASM_P3(void *out, const void *a, float k)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        mfc1 $8, k
        qmtc2 $8, vf2
        vdiv Q, vf0w, vf2x
        vwaitq
        vmulq.xyzw vf1, vf1, Q
        sqc2 vf1, 0(out)
        .set reorder
    }
}

/* out = a * k for xyz, w of a kept. */
static inline void v3_scale_ ASM_P3(void *out, const void *a, float k)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        mfc1 $8, k
        qmtc2 $8, vf5
        vmulx.xyz vf4, vf4, vf5x
        sqc2 vf4, 0(out)
        .set reorder
    }
}

/* out = a x b, w = 0. */
static inline void v4_cross_ ASM_P3(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf3, vf2, vf1
        vsub.w vf3, vf3, vf3
        sqc2 vf3, 0(out)
        .set reorder
    }
}

/* out = a over its xyz length, w = 0. */
static inline void v4_normal_ ASM_P2(void *out, const void *a)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        vmul.xyz vf2, vf1, vf1
        vaddy.x vf2, vf2, vf2y
        vaddz.x vf2, vf2, vf2z
        vsqrt Q, vf2x
        vwaitq
        vaddq.x vf2, vf0, Q
        vnop
        vnop
        vdiv Q, vf0w, vf2x
        vsub.xyzw vf3, vf0, vf0
        vwaitq
        vmulq.xyz vf3, vf1, Q
        sqc2 vf3, 0(out)
        .set reorder
    }
}

/* out = a * t + b * (1 - t). */
static inline void v4_lerp_ ASM_P4(void *out, const void *a, const void *b, float t)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 $8, t
        qmtc2 $8, vf3
        vaddw.x vf4, vf0, vf0w
        vsub.x vf5, vf4, vf3
        vmulax.xyzw ACC, vf1, vf3x
        vmaddx.xyzw vf6, vf2, vf5x
        sqc2 vf6, 0(out)
        .set reorder
    }
}

/* The same for xyz, w of a kept. */
static inline void v3_lerp_ ASM_P4(void *out, const void *a, const void *b, float t)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        mfc1 $8, t
        qmtc2 $8, vf6
        vmove.w vf9, vf4
        vaddw.x vf7, vf0, vf0w
        vsub.x vf8, vf7, vf6
        vmulax.xyz ACC, vf4, vf6x
        vmaddx.xyz vf9, vf5, vf8x
        sqc2 vf9, 0(out)
        .set reorder
    }
}

/* out = a as four integers with 4 fraction bits. */
static inline void v4_ftoi4_ ASM_P2(void *out, const void *a)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        vftoi4.xyzw vf2, vf1
        sqc2 vf2, 0(out)
        .set reorder
    }
}

/* A box (low corner at 0, high corner at 0x10) made larger by k on x and z. */
static inline void box_grow_ ASM_P3(void *out, const void *a, float k)
{
    asm {
        .set noreorder
        mfc1 $9, k
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        qmtc2 $9, vf6
        vsubx.xz vf4, vf4, vf6x
        vaddx.xz vf5, vf5, vf6x
        sqc2 vf4, 0(out)
        sqc2 vf5, 16(out)
        .set reorder
    }
}

/* a . b (xyz). */
static inline float v_dot_ ASM_P2(const void *a, const void *b)
{
    float r;

    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vmul.xyz vf2, vf1, vf2
        vaddy.x vf2, vf2, vf2y
        vaddz.x vf2, vf2, vf2z
        qmfc2 $9, vf2
        mtc1 $9, r
        .set reorder
    }
    return r;
}

/* The distance from a to b: xyz, and squared. */
static inline float v_dist_ ASM_P2(const void *a, const void *b)
{
    float r;

    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf2, vf1
        vnop
        vnop
        vnop
        vmuly.x vf5, vf31, vf3y
        vmulz.x vf6, vf31, vf3z
        vnop
        vmulax.x ACC, vf3, vf3x
        vmadday.x ACC, vf5, vf3y
        vmaddz.x vf4, vf6, vf3z
        vnop
        vnop
        vnop
        vsqrt Q, vf4x
        vwaitq
        cfc2 $9, $vi22
        mtc1 $9, r
        .set reorder
    }
    return r;
}

static inline float v_dist2_ ASM_P2(const void *a, const void *b)
{
    float r;

    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf2, vf1
        vnop
        vnop
        vnop
        vmuly.x vf5, vf31, vf3y
        vmulz.x vf6, vf31, vf3z
        vnop
        vmulax.x ACC, vf3, vf3x
        vmadday.x ACC, vf5, vf3y
        vmaddz.x vf4, vf6, vf3z
        vnop
        vnop
        vnop
        qmfc2 $9, vf4
        mtc1 $9, r
        .set reorder
    }
    return r;
}

/* On the ground (xz), and squared. */
static inline float v_distxz_ ASM_P2(const void *a, const void *b)
{
    float r;

    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf2, vf1
        vnop
        vnop
        vnop
        vmulz.x vf6, vf31, vf3z
        vnop
        vnop
        vmulax.x ACC, vf3, vf3x
        vmaddz.x vf4, vf6, vf3z
        vnop
        vnop
        vnop
        vsqrt Q, vf4x
        vwaitq
        cfc2 $9, $vi22
        mtc1 $9, r
        .set reorder
    }
    return r;
}

static inline float v_distxz2_ ASM_P2(const void *a, const void *b)
{
    float r;

    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf2, vf1
        vnop
        vnop
        vnop
        vmulz.x vf6, vf31, vf3z
        vnop
        vnop
        vmulax.x ACC, vf3, vf3x
        vmaddz.x vf4, vf6, vf3z
        vnop
        vnop
        vnop
        qmfc2 $9, vf4
        mtc1 $9, r
        .set reorder
    }
    return r;
}

/* In xy, squared. */
static inline float v_distxy2_ ASM_P2(const void *a, const void *b)
{
    float r;

    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf2, vf1
        vnop
        vnop
        vnop
        vmuly.x vf6, vf31, vf3y
        vnop
        vnop
        vmulax.x ACC, vf3, vf3x
        vmaddy.x vf4, vf6, vf3y
        vnop
        vnop
        vnop
        qmfc2 $9, vf4
        mtc1 $9, r
        .set reorder
    }
    return r;
}

/* The square root (on VU0). */
static inline float v_sqrt(float x)
{
    float r;

    asm {
        .set noreorder
        mfc1 $8, x
        qmtc2 $8, vf1
        vsqrt Q, vf1x
        vwaitq
        cfc2 $8, $vi22
        mtc1 $8, r
        .set reorder
    }
    return r;
}

/* Matrices are four rows, the translation last. out = m. */
static inline void m4_copy_ ASM_P2(void *out, const void *m)
{
    asm {
        .set noreorder
        lq $6, 0(m)
        lq $7, 16(m)
        lq $8, 32(m)
        lq $9, 48(m)
        sq $6, 0(out)
        sq $7, 16(out)
        sq $8, 32(out)
        sq $9, 48(out)
        .set reorder
    }
}

/* out = the vector v through m. */
static inline void m4_apply_ ASM_P3(void *out, const void *m, const void *v)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(m)
        lqc2 vf2, 16(m)
        lqc2 vf3, 32(m)
        lqc2 vf4, 48(m)
        lqc2 vf5, 0(v)
        vmulax.xyzw ACC, vf1, vf5x
        vmadday.xyzw ACC, vf2, vf5y
        vmaddaz.xyzw ACC, vf3, vf5z
        vmaddw.xyzw vf6, vf4, vf5w
        sqc2 vf6, 0(out)
        .set reorder
    }
}

/* out = the rows of b through a (a loop, and unrolled). */
static inline void m4_mul_ ASM_P3(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi b, b, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}

static inline void m4_mul_u_ ASM_P3(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 16(a)
        lqc2 vf3, 32(a)
        lqc2 vf4, 48(a)
        lqc2 vf5, 0(b)
        lqc2 vf6, 16(b)
        lqc2 vf7, 32(b)
        lqc2 vf8, 48(b)
        vmulax.xyzw ACC, vf1, vf5x
        vmadday.xyzw ACC, vf2, vf5y
        vmaddaz.xyzw ACC, vf3, vf5z
        vmaddw.xyzw vf9, vf4, vf5w
        vmulax.xyzw ACC, vf1, vf6x
        vmadday.xyzw ACC, vf2, vf6y
        vmaddaz.xyzw ACC, vf3, vf6z
        vmaddw.xyzw vf10, vf4, vf6w
        vmulax.xyzw ACC, vf1, vf7x
        vmadday.xyzw ACC, vf2, vf7y
        vmaddaz.xyzw ACC, vf3, vf7z
        vmaddw.xyzw vf11, vf4, vf7w
        vmulax.xyzw ACC, vf1, vf8x
        vmadday.xyzw ACC, vf2, vf8y
        vmaddaz.xyzw ACC, vf3, vf8z
        vmaddw.xyzw vf12, vf4, vf8w
        sqc2 vf9, 0(out)
        sqc2 vf10, 16(out)
        sqc2 vf11, 32(out)
        sqc2 vf12, 48(out)
        .set reorder
    }
}

/* out = m moved by v. */
static inline void m4_move_ ASM_P3(void *out, const void *m, const void *v)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(v)
        lqc2 vf2, 48(m)
        lq $7, 0(m)
        lq $8, 16(m)
        lq $9, 32(m)
        vadd.xyz vf2, vf2, vf1
        sq $7, 0(out)
        sq $8, 16(out)
        sq $9, 32(out)
        sqc2 vf2, 48(out)
        .set reorder
    }
}

/* out = the inverse of m (a rotation and a translation). */
static inline void m4_inverse_ ASM_P2(void *out, const void *m)
{
    asm {
        .set noreorder
        lq $8, 0(m)
        lq $9, 16(m)
        lq $10, 32(m)
        lqc2 vf1, 48(m)
        vmove.xyzw vf2, vf1
        vsub.xyz vf1, vf1, vf1
        vmove.xyzw vf6, vf1
        qmfc2 $11, vf1
        pextlw $12, $9, $8
        pextuw $13, $9, $8
        pextlw $14, $11, $10
        pextuw $15, $11, $10
        pcpyld $8, $14, $12
        pcpyud $9, $12, $14
        pcpyld $10, $15, $13
        qmtc2 $8, vf3
        qmtc2 $9, vf4
        qmtc2 $10, vf5
        vmulax.xyz ACC, vf3, vf2x
        vmadday.xyz ACC, vf4, vf2y
        vmaddz.xyz vf1, vf5, vf2z
        vsub.xyz vf1, vf6, vf1
        sq $8, 0(out)
        sq $9, 16(out)
        sq $10, 32(out)
        sqc2 vf1, 48(out)
        .set reorder
    }
}

/* out = m turned about an axis (VU0 micro subroutines 0x60, 0x70, 0x80). */
static inline void m4_turn_x_ ASM_P3(void *out, const void *m, float a)
{
    asm {
        .set noreorder
        lqc2 vf16, 0(m)
        lqc2 vf17, 16(m)
        lqc2 vf18, 32(m)
        lqc2 vf19, 48(m)
        mfc1 $9, a
        qmtc2 $9, vf1
        vcallms 0x60
        qmfc2.i $9, vf1
        sqc2 vf16, 0(out)
        sqc2 vf17, 16(out)
        sqc2 vf18, 32(out)
        sqc2 vf19, 48(out)
        .set reorder
    }
}

static inline void m4_turn_y_ ASM_P3(void *out, const void *m, float a)
{
    asm {
        .set noreorder
        lqc2 vf16, 0(m)
        lqc2 vf17, 16(m)
        lqc2 vf18, 32(m)
        lqc2 vf19, 48(m)
        mfc1 $9, a
        qmtc2 $9, vf1
        vcallms 0x70
        qmfc2.i $9, vf1
        sqc2 vf16, 0(out)
        sqc2 vf17, 16(out)
        sqc2 vf18, 32(out)
        sqc2 vf19, 48(out)
        .set reorder
    }
}

static inline void m4_turn_z_ ASM_P3(void *out, const void *m, float a)
{
    asm {
        .set noreorder
        lqc2 vf16, 0(m)
        lqc2 vf17, 16(m)
        lqc2 vf18, 32(m)
        lqc2 vf19, 48(m)
        mfc1 $9, a
        qmtc2 $9, vf1
        vcallms 0x80
        qmfc2.i $9, vf1
        sqc2 vf16, 0(out)
        sqc2 vf17, 16(out)
        sqc2 vf18, 32(out)
        sqc2 vf19, 48(out)
        .set reorder
    }
}

/* out = the matrix of a rotation, and of a rotation with a position (0x40, 0x50). */
static inline void m4_rot_ ASM_P2(void *out, const void *rot)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(rot)
        vcallms 0x40
        qmfc2.i $9, vf1
        sqc2 vf16, 0(out)
        sqc2 vf17, 16(out)
        sqc2 vf18, 32(out)
        sqc2 vf19, 48(out)
        .set reorder
    }
}

static inline void m4_rot_pos_ ASM_P3(void *out, const void *rot, const void *pos)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(rot)
        lqc2 vf2, 0(pos)
        vcallms 0x50
        qmfc2.i $9, vf1
        sqc2 vf16, 0(out)
        sqc2 vf17, 16(out)
        sqc2 vf18, 32(out)
        sqc2 vf19, 48(out)
        .set reorder
    }
}

static inline float f_cos(float x)
{
    float r;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        vcallms 0x10
        qmfc2.i $9, vf1
        mtc1 $9, r
        .set reorder
    }
    return r;
}

static inline void f_sincos_ ASM_P3(float x, float *sn, float *cs)
{
    float s, c;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        vcallms 0x20
        qmfc2.i $9, vf1
        mtc1 $9, s
        qmfc2 $9, vf2
        mtc1 $9, c
        .set reorder
    }
    *sn = s;
    *cs = c;
}

#define v4_sub(out, a, b) v4_sub_ ASM_P3(out, a, b)
#define v4_add(out, a, b) v4_add_ ASM_P3(out, a, b)
#define v4_scale(out, a, k) v4_scale_ ASM_P3(out, a, k)
#define f_angle(x, z) f_angle_ ASM_P2(x, z)
#define v4_mul(out, a, b) v4_mul_ ASM_P3(out, a, b)
#define v4_div(out, a, k) v4_div_ ASM_P3(out, a, k)
#define v3_scale(out, a, k) v3_scale_ ASM_P3(out, a, k)
#define v4_cross(out, a, b) v4_cross_ ASM_P3(out, a, b)
#define v4_normal(out, a) v4_normal_ ASM_P2(out, a)
#define v4_lerp(out, a, b, t) v4_lerp_ ASM_P4(out, a, b, t)
#define v3_lerp(out, a, b, t) v3_lerp_ ASM_P4(out, a, b, t)
#define v4_ftoi4(out, a) v4_ftoi4_ ASM_P2(out, a)
#define box_grow(out, a, k) box_grow_ ASM_P3(out, a, k)
#define v_dot(a, b) v_dot_ ASM_P2(a, b)
#define v_dist(a, b) v_dist_ ASM_P2(a, b)
#define v_dist2(a, b) v_dist2_ ASM_P2(a, b)
#define v_distxz(a, b) v_distxz_ ASM_P2(a, b)
#define v_distxz2(a, b) v_distxz2_ ASM_P2(a, b)
#define v_distxy2(a, b) v_distxy2_ ASM_P2(a, b)
#define m4_copy(out, m) m4_copy_ ASM_P2(out, m)
#define m4_apply(out, m, v) m4_apply_ ASM_P3(out, m, v)
#define m4_mul(out, a, b) m4_mul_ ASM_P3(out, a, b)
#define m4_mul_u(out, a, b) m4_mul_u_ ASM_P3(out, a, b)
#define m4_move(out, m, v) m4_move_ ASM_P3(out, m, v)
#define m4_inverse(out, m) m4_inverse_ ASM_P2(out, m)
#define m4_turn_x(out, m, a) m4_turn_x_ ASM_P3(out, m, a)
#define m4_turn_y(out, m, a) m4_turn_y_ ASM_P3(out, m, a)
#define m4_turn_z(out, m, a) m4_turn_z_ ASM_P3(out, m, a)
#define m4_rot(out, rot) m4_rot_ ASM_P2(out, rot)
#define m4_rot_pos(out, rot, pos) m4_rot_pos_ ASM_P3(out, rot, pos)
#define f_sincos(x, sn, cs) f_sincos_ ASM_P3(x, sn, cs)

#else

static inline void v4_copy(void *out, const void *a)
{
    __builtin_memmove(out, a, 16);
}

static inline void v4_sub(void *out, const void *a, const void *b)
{
    float *o = (float *)out;
    const float *x = (const float *)a, *y = (const float *)b;
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = x[i] - y[i];
    __builtin_memcpy(o, r, 16);
}

static inline void v4_add(void *out, const void *a, const void *b)
{
    float *o = (float *)out;
    const float *x = (const float *)a, *y = (const float *)b;
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = x[i] + y[i];
    __builtin_memcpy(o, r, 16);
}

static inline void v4_scale(void *out, const void *a, float k)
{
    float *o = (float *)out;
    const float *x = (const float *)a;
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = x[i] * k;
    __builtin_memcpy(o, r, 16);
}

static inline float f_min(float a, float b)
{
    return a < b ? a : b;
}

static inline float f_max(float a, float b)
{
    return a > b ? a : b;
}

static inline void m4_unit(void *m)
{
    float *f = (float *)m;
    int i;

    for (i = 0; i < 16; i++)
        f[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

float vu0_sin(float a);
float vu0_angle(float x, float z);
#define f_sin(x) vu0_sin(x)
#define f_angle(x, z) vu0_angle(x, z)

static inline void v4_mul(void *out, const void *a, const void *b)
{
    const float *x = (const float *)a, *y = (const float *)b;
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = x[i] * y[i];
    __builtin_memcpy(out, r, 16);
}

/* A zero divisor gives 0 here (the PS2 has no NaN: 0 / 0 is finite). */
static inline void v4_div(void *out, const void *a, float k)
{
    v4_scale(out, a, k != 0.0f ? 1.0f / k : 0.0f);
}

static inline void v3_scale(void *out, const void *a, float k)
{
    float r[4];

    v4_copy(r, a);
    r[0] *= k;
    r[1] *= k;
    r[2] *= k;
    v4_copy(out, r);
}

static inline float v_dot(const void *a, const void *b)
{
    const float *x = (const float *)a, *y = (const float *)b;

    return x[0] * y[0] + x[1] * y[1] + x[2] * y[2];
}

static inline float v_sqrt(float x)
{
    return __builtin_sqrtf(x < 0.0f ? -x : x);
}

static inline void v4_cross(void *out, const void *a, const void *b)
{
    const float *x = (const float *)a, *y = (const float *)b;
    float r[4];

    r[0] = x[1] * y[2] - x[2] * y[1];
    r[1] = x[2] * y[0] - x[0] * y[2];
    r[2] = x[0] * y[1] - x[1] * y[0];
    r[3] = 0.0f;
    v4_copy(out, r);
}

static inline void v4_normal(void *out, const void *a)
{
    float r[4];

    v4_div(r, a, v_sqrt(v_dot(a, a)));
    r[3] = 0.0f;
    v4_copy(out, r);
}

static inline void v4_lerp(void *out, const void *a, const void *b, float t)
{
    const float *x = (const float *)a, *y = (const float *)b;
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = x[i] * t + y[i] * (1.0f - t);
    v4_copy(out, r);
}

static inline void v3_lerp(void *out, const void *a, const void *b, float t)
{
    float r[4], w = ((const float *)a)[3];

    v4_lerp(r, a, b, t);
    r[3] = w;
    v4_copy(out, r);
}

static inline void v4_ftoi4(void *out, const void *a)
{
    const float *x = (const float *)a;
    int r[4], i;

    for (i = 0; i < 4; i++)
        r[i] = (int)(x[i] * 16.0f);
    v4_copy(out, r);
}

static inline void box_grow(void *out, const void *a, float k)
{
    float r[8];

    __builtin_memcpy(r, a, 32);
    r[0] -= k;
    r[2] -= k;
    r[4] += k;
    r[6] += k;
    __builtin_memcpy(out, r, 32);
}

static inline float v_dist2(const void *a, const void *b)
{
    float d[4];

    v4_sub(d, b, a);
    return v_dot(d, d);
}

static inline float v_distxz2(const void *a, const void *b)
{
    float d[4];

    v4_sub(d, b, a);
    return d[0] * d[0] + d[2] * d[2];
}

static inline float v_distxy2(const void *a, const void *b)
{
    float d[4];

    v4_sub(d, b, a);
    return d[0] * d[0] + d[1] * d[1];
}

#define v_dist(a, b) v_sqrt(v_dist2(a, b))
#define v_distxz(a, b) v_sqrt(v_distxz2(a, b))

static inline void m4_copy(void *out, const void *m)
{
    __builtin_memmove(out, m, 64);
}

static inline void m4_apply(void *out, const void *m, const void *v)
{
    const float *n = (const float *)m, *x = (const float *)v;
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = n[i] * x[0] + n[4 + i] * x[1] + n[8 + i] * x[2] + n[12 + i] * x[3];
    v4_copy(out, r);
}

static inline void m4_mul(void *out, const void *a, const void *b)
{
    float m[16], r[16];
    int i;

    m4_copy(m, a);
    for (i = 0; i < 4; i++)
        m4_apply(r + i * 4, m, (const float *)b + i * 4);
    m4_copy(out, r);
}
#define m4_mul_u(out, a, b) m4_mul(out, a, b)

static inline void m4_move(void *out, const void *m, const void *v)
{
    const float *x = (const float *)v;
    float r[16];

    m4_copy(r, m);
    r[12] += x[0];
    r[13] += x[1];
    r[14] += x[2];
    m4_copy(out, r);
}

static inline void m4_inverse(void *out, const void *m)
{
    const float *n = (const float *)m;
    float r[16];
    int i, k;

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++)
            r[i * 4 + k] = n[k * 4 + i];
        r[i * 4 + 3] = 0.0f;
    }
    for (k = 0; k < 3; k++)
        r[12 + k] = -(r[k] * n[12] + r[4 + k] * n[13] + r[8 + k] * n[14]);
    r[15] = n[15];
    m4_copy(out, r);
}

float vu0_cos(float a);
void vu0_sincos(float a, float *s, float *c);
void sw2e_vu0_rotation(float *m, const float *rot);
void sw2e_vu0_matrix(float *m, const float *rot, const float *pos);
#define f_cos(x) vu0_cos(x)
#define f_sincos(x, s, c) vu0_sincos(x, s, c)

/* Turns the columns i, k of every row (x, y: a turn about z; y, z: about x; z, x: about y). */
static inline void m4_turn_(void *out, const void *m, float a, int i, int k)
{
    float r[16], s, c;
    int n;

    m4_copy(r, m);
    f_sincos(a, &s, &c);
    for (n = 0; n < 16; n += 4) {
        float p = r[n + i], q = r[n + k];

        r[n + i] = p * c - q * s;
        r[n + k] = p * s + q * c;
    }
    m4_copy(out, r);
}
#define m4_turn_x(out, m, a) m4_turn_(out, m, a, 1, 2)
#define m4_turn_y(out, m, a) m4_turn_(out, m, a, 2, 0)
#define m4_turn_z(out, m, a) m4_turn_(out, m, a, 0, 1)

static inline void m4_rot(void *out, const void *rot)
{
    float r[16], x[4];

    v4_copy(x, rot);
    sw2e_vu0_rotation(r, x);
    m4_copy(out, r);
}

static inline void m4_rot_pos(void *out, const void *rot, const void *pos)
{
    float r[16], x[4], p[4];

    v4_copy(x, rot);
    v4_copy(p, pos);
    sw2e_vu0_matrix(r, x, p);
    m4_copy(out, r);
}

#endif
#endif
