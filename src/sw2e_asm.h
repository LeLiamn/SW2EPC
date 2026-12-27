/*
 * sw2e_asm.h - the small vector helpers the original wrote in inline assembly: quadword copies
 * (always through $6), VU0 macro operations on 4-float vectors (always $vf1-$vf3, a scalar through
 * $8), min.s / max.s. The PS2 branch holds those instructions: `.set noreorder` keeps the compiler from
 * folding an address into them, as in the original. The PC branch is plain C.
 */
#ifndef SW2E_ASM_H
#define SW2E_ASM_H

#ifndef SW2E_PC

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
static inline void v4_sub(void *out, const void *a, const void *b)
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
static inline void v4_add(void *out, const void *a, const void *b)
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
static inline void v4_scale(void *out, const void *a, float k)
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

static inline float f_angle(float x, float z)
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

#endif
#endif
