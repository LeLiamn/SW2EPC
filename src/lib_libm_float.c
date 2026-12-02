/*
 * lib_libm_float.c - newlib libm single-precision routines (fmodf, argument reduction, sin/cos/tan
 * kernels, atanf, floorf, fabsf, sinf/cosf/tanf, pow/atan2f/fmodf wrappers, fabs) and three libmpeg
 * motion compensation routines (dual-prime vectors, prediction set-up, macroblock motion).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * The libm part is newlib's fdlibm float code built for the R5900 FPU (no denormals, no inf/NaN:
 * "zero" tests are exponent tests and the inf/NaN branches are compiled out). Constants are the
 * exact values the machine code loads (a few differ in the last bit from newlib's sources).
 */

#define SW2E_FILE_LIB_LIBM_FLOAT_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* ---------------------------------------------------------------------------------------------- */
/* Callees outside this packet (library code, not in sw2e_protos.h).                              */
/* ---------------------------------------------------------------------------------------------- */

float func_00120360(float x, int n);           /* scalbnf */
double func_001340D0(double x, double y);      /* __ieee754_pow (soft-float double) */
float func_00135340(float y, float x);         /* __ieee754_atan2f */
void func_00137910(u8 *mp, u32 ref, int sfield, int dfield, int yoff, int h, int bx, int by,
                   int dx, int dy, int field, int avg); /* libmpeg: fetch one prediction block */
void func_00139968(u8 *mp);                    /* libmpeg: send the prediction (after MC) */
void func_00141308(u8 *mp, const char *fmt, ...); /* libmpeg: formatted error message */

/* Functions of this file, in address order. */
float func_00135520(float x, float y);
int func_001356F0(float x, float *y);
float func_00135AA0(float x, float y);
int func_00135BF0(float *x, float *y, int e0, int nx, int prec, const int *ipio2);
float func_00136458(float x, float y, int iy);
float func_00136560(float x, float y, int iy);
double func_001367E8(double x);
float func_00136820(float x);
float func_00136AB0(float x);
float func_00136B88(float x);
float func_00136BB0(float x);
float func_00136C88(float x);
float func_00136D70(float x);
double func_00136DE8(double x, double y);
float func_00136E00(float y, float x);
float func_00136E18(float x, float y);
void func_00136E30(u8 *mp, int *dmv, int *dmvector, int mvx, int mvy);
void func_00136FB8(u8 *mp, int bx, int by, int mb_type, int motion_type, int *pmv, int *mvfs,
                   int *dmvector);
int func_001376C0(u8 *mp, int mb_addr, int mb_kind, int mb_type, int motion_type, int *pmv,
                  int *mvfs, int *dmvector);

/* ---------------------------------------------------------------------------------------------- */
/* Library data in the executable.                                                                */
/* ---------------------------------------------------------------------------------------------- */

extern const float g_00423DB0[];   /* fmodf Zero[] = { 0.0f, -0.0f } */
extern const int g_00423DB8[];     /* two_over_pi: 198 chunks of 8 bits (0xA2, 0xF9, 0x83...) */
extern const int g_004240D0[];     /* npio2_hw[32]: high bits of n*pi/2 (0x3FC90F00...) */
extern const int g_00424178[];     /* init_jk[] = { 4, 7, 9 } */
extern const float g_00424188[];   /* PIo2[11]: pi/2 in 8-bit pieces */
extern const float g_004241D8[];   /* tan T[13] */
extern const float g_00424210[];   /* atanhi[4] */
extern const float g_00424220[];   /* atanlo[4] */
extern const float g_00424230[];   /* aT[11] */
extern const char g_00424268[];    /* "(a) invalid motion_type(%d)-0" */
extern const char g_00424288[];    /* "(b) invalid motion_type(%d)-1" */
extern const char g_004242A8[];    /* "(c) invalid motion_type(%d)-2" */
extern const char g_004242C8[];    /* "Invalid modion type -- ignored(%d)" */

/* Float bit access (GET_FLOAT_WORD / SET_FLOAT_WORD). */
typedef union {
    float f;
    int i;
} FWord;

static int fw_get(float x)
{
    FWord w;
    w.f = x;
    return w.i;
}

static float fw_set(int i)
{
    FWord w;
    w.i = i;
    return w.f;
}

/* Double as two words (little endian: w[1] holds sign, exponent and high mantissa). */
typedef union {
    double d;
    u32 w[2];
} DWord;

#define HUGE_F  9.99999939e+29f     /* 0x7149F2C9 (1e30) */
#define TWO8    256.0f
#define TWON8   0.00390625f

/* 0x00135520, 0x1D0 bytes. __ieee754_fmodf(x, y): x - n*y with the sign of x, by integer long
   division of the mantissas; y with a zero exponent gives (x*y)/(x*y). */
float func_00135520(float x, float y)
{
    int n, hx, hy, hz, ix, iy, sx;

    hx = fw_get(x);
    hy = fw_get(y);
    sx = hx & 0x80000000;
    hx ^= sx;
    hy &= 0x7FFFFFFF;

    if (hy < 0x00800000) {
        return (x * y) / (x * y);
    }
    if (hx < hy) {
        return x;
    }
    if (hx == hy) {
        return g_00423DB0[(u32)sx >> 31];
    }

    ix = (hx >> 23) - 127;
    iy = (hy >> 23) - 127;

    if (ix >= -126) {
        hx = 0x00800000 | (hx & 0x007FFFFF);
    } else {
        n = -126 - ix;
        hx <<= n;
    }
    if (iy >= -126) {
        hy = 0x00800000 | (hy & 0x007FFFFF);
    } else {
        n = -126 - iy;
        hy <<= n;
    }

    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        if (hz < 0) {
            hx = hx + hx;
        } else {
            if (hz == 0) {
                return g_00423DB0[(u32)sx >> 31];
            }
            hx = hz + hz;
        }
    }
    hz = hx - hy;
    if (hz >= 0) {
        hx = hz;
    }

    if (hx == 0) {
        return g_00423DB0[(u32)sx >> 31];
    }
    while (hx < 0x00800000) {
        hx = hx + hx;
        iy -= 1;
    }
    if (iy >= -126) {
        hx = (hx - 0x00800000) | ((iy + 127) << 23);
        return fw_set(hx | sx);
    }
    n = -126 - iy;
    hx >>= n;
    return fw_set(hx | sx);
}

/* 0x001356F0, 0x3B0 bytes. __ieee754_rem_pio2f(x, y): reduces x to y[0] + y[1] in [-pi/4, pi/4]
   and returns the quadrant count n; huge arguments go through __kernel_rem_pio2f. */
int func_001356F0(float x, float *y)
{
    float z, w, t, r, fn;
    float tx[3];
    int e0, i, j, nx, n, ix, hx;

    hx = fw_get(x);
    ix = hx & 0x7FFFFFFF;

    if (ix <= 0x3F490FD8) {                 /* |x| ~<= pi/4: nothing to do */
        y[0] = x;
        y[1] = 0.0f;
        return 0;
    }

    if (ix < 0x4016CBE4) {                  /* |x| < 3pi/4: one subtraction of pi/2 */
        if (hx > 0) {
            z = x - 1.57078552f;            /* pio2_1 */
            if ((ix & 0xFFFFFFF0) != 0x3FC90FD0) {
                y[0] = z - 1.08043332e-05f; /* pio2_1t */
                y[1] = (z - y[0]) - 1.08043332e-05f;
            } else {                        /* near pi/2: 24+24 bits of pi/2 */
                z -= 1.08042723e-05f;       /* pio2_2 */
                y[0] = z - 6.07709993e-11f; /* pio2_2t */
                y[1] = (z - y[0]) - 6.07709993e-11f;
            }
            return 1;
        }
        z = x + 1.57078552f;
        if ((ix & 0xFFFFFFF0) != 0x3FC90FD0) {
            y[0] = z + 1.08043332e-05f;
            y[1] = (z - y[0]) + 1.08043332e-05f;
        } else {
            z += 1.08042723e-05f;
            y[0] = z + 6.07709993e-11f;
            y[1] = (z - y[0]) + 6.07709993e-11f;
        }
        return -1;
    }

    if (ix <= 0x43490F80) {                 /* medium size: |x| ~<= 2^7 * pi/2 */
        t = func_00136B88(x);
        n = (int)(t * 0.636619806f + 0.5f); /* invpio2 */
        fn = (float)n;
        r = t - fn * 1.57078552f;
        w = fn * 1.08043332e-05f;
        if (n < 32 && (ix & 0xFFFFFF00) != g_004240D0[n - 1]) {
            y[0] = r - w;                   /* quick check for no cancellation */
        } else {
            j = ix >> 23;
            y[0] = r - w;
            i = j - (((u32)fw_get(y[0]) >> 23) & 0xFF);
            if (i > 8) {                    /* second iteration, good to 57 bits */
                t = r;
                w = fn * 1.08042723e-05f;
                r = t - w;
                w = fn * 6.07709993e-11f - ((t - r) - w);
                y[0] = r - w;
                i = j - (((u32)fw_get(y[0]) >> 23) & 0xFF);
                if (i > 25) {               /* third iteration, 74 bits */
                    t = r;
                    w = fn * 6.07709438e-11f; /* pio2_3 */
                    r = t - w;
                    w = fn * 6.1232336e-17f - ((t - r) - w); /* pio2_3t */
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        }
        return n;
    }

    /* Large argument: split |x| into three 8-bit float pieces scaled by 2^-e0. */
    e0 = (ix >> 23) - 134;
    z = fw_set(ix - (e0 << 23));
    for (i = 0; i < 2; i++) {
        tx[i] = (float)((int)z);
        z = (z - tx[i]) * TWO8;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == 0.0f) {
        nx--;
    }
    n = func_00135BF0(tx, y, e0, nx, 2, g_00423DB8);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}

/* 0x00135AA0, 0x150 bytes. __kernel_cosf(x, y): cosine of x + y on [-pi/4, pi/4] (y = tail of
   x) by a degree-12 polynomial. */
float func_00135AA0(float x, float y)
{
    float a, hz, z, r, qx;
    int ix;

    ix = fw_get(x) & 0x7FFFFFFF;
    if (ix < 0x32000000) {                  /* |x| < 2^-27 */
        if ((int)x == 0) {
            return 1.0f;
        }
    }
    z = x * x;
    r = z * (0.0416666642f + z * (-0.00138888881f + z * (2.48015858e-05f +
        z * (-2.75573115e-07f + z * (2.08757212e-09f + z * -1.13596476e-11f)))));
    if (ix < 0x3E99999A) {                  /* |x| < 0.3 */
        return 1.0f - (0.5f * z - (z * r - x * y));
    }
    if (ix > 0x3F480000) {                  /* |x| > 0.78125 */
        qx = 0.28125f;
    } else {
        qx = fw_set(ix - 0x01000000);       /* x / 4 */
    }
    hz = 0.5f * z - qx;
    a = 1.0f - qx;
    return a - (hz - (z * r - x * y));
}

/* 0x00135BF0, 0x864 bytes. __kernel_rem_pio2f(x, y, e0, nx, prec, ipio2): Payne-Hanek reduction
   of a huge argument given as nx 8-bit pieces x[] scaled by 2^e0; writes the remainder in y[]
   (1, 2 or 3 floats by prec) and returns the quadrant (n & 7). */
int func_00135BF0(float *x, float *y, int e0, int nx, int prec, const int *ipio2)
{
    int jz, jx, jv, jp, jk, carry, n, i, j, k, m, q0, ih;
    int iq[20];
    float z, fw;
    float f[20], fq[20], q[20];

    jk = g_00424178[prec];
    jp = jk;

    jx = nx - 1;
    jv = (e0 - 3) / 8;
    if (jv < 0) {
        jv = 0;
    }
    q0 = e0 - 8 * (jv + 1);

    /* Set up f[0] to f[jx+jk] where f[jx+jk] = ipio2[jv+jk]. */
    j = jv - jx;
    m = jx + jk;
    for (i = 0; i <= m; i++, j++) {
        f[i] = (j < 0) ? 0.0f : (float)ipio2[j];
    }

    /* Compute q[0..jk]. */
    for (i = 0; i <= jk; i++) {
        for (j = 0, fw = 0.0f; j <= jx; j++) {
            fw += x[j] * f[jx + i - j];
        }
        q[i] = fw;
    }

    jz = jk;
recompute:
    /* Distill q[] into iq[] reversingly. */
    for (i = 0, j = jz, z = q[jz]; j > 0; i++, j--) {
        fw = (float)((int)(TWON8 * z));
        iq[i] = (int)(z - TWO8 * fw);
        z = q[j - 1] + fw;
    }

    /* Compute n. */
    z = func_00120360(z, q0);
    z -= 8.0f * func_00136BB0(z * 0.125f);
    n = (int)z;
    z -= (float)n;
    ih = 0;
    if (q0 > 0) {                           /* need iq[jz-1] to determine n */
        i = iq[jz - 1] >> (8 - q0);
        n += i;
        iq[jz - 1] -= i << (8 - q0);
        ih = iq[jz - 1] >> (7 - q0);
    } else if (q0 == 0) {
        ih = iq[jz - 1] >> 8;
    } else if (z >= 0.5f) {
        ih = 2;
    }

    if (ih > 0) {                           /* q > 0.5 */
        n += 1;
        carry = 0;
        for (i = 0; i < jz; i++) {          /* compute 1 - q */
            j = iq[i];
            if (carry == 0) {
                if (j != 0) {
                    carry = 1;
                    iq[i] = 0x100 - j;
                }
            } else {
                iq[i] = 0xFF - j;
            }
        }
        if (q0 > 0) {                       /* rare case: chance is 1 in 12 */
            switch (q0) {
            case 1:
                iq[jz - 1] &= 0x7F;
                break;
            case 2:
                iq[jz - 1] &= 0x3F;
                break;
            }
        }
        if (ih == 2) {
            z = 1.0f - z;
            if (carry != 0) {
                z -= func_00120360(1.0f, q0);
            }
        }
    }

    /* Check if recomputation is needed. */
    if (z == 0.0f) {
        j = 0;
        for (i = jz - 1; i >= jk; i--) {
            j |= iq[i];
        }
        if (j == 0) {                       /* need recomputation */
            for (k = 1; iq[jk - k] == 0; k++) {
                /* k = number of terms needed */
            }
            for (i = jz + 1; i <= jz + k; i++) { /* add q[jz+1] to q[jz+k] */
                f[jx + i] = (float)ipio2[jv + i];
                for (j = 0, fw = 0.0f; j <= jx; j++) {
                    fw += x[j] * f[jx + i - j];
                }
                q[i] = fw;
            }
            jz += k;
            goto recompute;
        }
    }

    /* Chop off zero terms. */
    if (z == 0.0f) {
        jz -= 1;
        q0 -= 8;
        while (iq[jz] == 0) {
            jz--;
            q0 -= 8;
        }
    } else {                                /* break z into 8-bit if necessary */
        z = func_00120360(z, -q0);
        if (z >= TWO8) {
            fw = (float)((int)(TWON8 * z));
            iq[jz] = (int)(z - TWO8 * fw);
            jz += 1;
            q0 += 8;
            iq[jz] = (int)fw;
        } else {
            iq[jz] = (int)z;
        }
    }

    /* Convert integer "bit" chunk to floating-point value. */
    fw = func_00120360(1.0f, q0);
    for (i = jz; i >= 0; i--) {
        q[i] = fw * (float)iq[i];
        fw *= TWON8;
    }

    /* Compute PIo2[0..jp] * q[jz..0]. */
    for (i = jz; i >= 0; i--) {
        for (fw = 0.0f, k = 0; k <= jp && k <= jz - i; k++) {
            fw += g_00424188[k] * q[i + k];
        }
        fq[jz - i] = fw;
    }

    /* Compress fq[] into y[]. */
    switch (prec) {
    case 0:
        fw = 0.0f;
        for (i = jz; i >= 0; i--) {
            fw += fq[i];
        }
        y[0] = (ih == 0) ? fw : -fw;
        break;
    case 1:
    case 2:
        fw = 0.0f;
        for (i = jz; i >= 0; i--) {
            fw += fq[i];
        }
        y[0] = (ih == 0) ? fw : -fw;
        fw = fq[0] - fw;
        for (i = 1; i <= jz; i++) {
            fw += fq[i];
        }
        y[1] = (ih == 0) ? fw : -fw;
        break;
    case 3:                                 /* painful */
        for (i = jz; i > 0; i--) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        for (i = jz; i > 1; i--) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        for (fw = 0.0f, i = jz; i >= 2; i--) {
            fw += fq[i];
        }
        if (ih == 0) {
            y[0] = fq[0];
            y[1] = fq[1];
            y[2] = fw;
        } else {
            y[0] = -fq[0];
            y[1] = -fq[1];
            y[2] = -fw;
        }
        break;
    }
    return n & 7;
}

/* 0x00136458, 0x104 bytes. __kernel_sinf(x, y, iy): sine of x + y on [-pi/4, pi/4]; iy = 0 means
   y is zero. */
float func_00136458(float x, float y, int iy)
{
    float z, r, v;
    int ix;

    ix = fw_get(x) & 0x7FFFFFFF;
    if (ix < 0x32000000) {                  /* |x| < 2^-27 */
        if ((int)x == 0) {
            return x;
        }
    }
    z = x * x;
    v = z * x;
    r = 0.00833333377f + z * (-0.000198412701f + z * (2.7557312e-06f +
        z * (-2.50507597e-08f + z * 1.58969088e-10f)));
    if (iy == 0) {
        return x + v * (-0.166666657f + z * r);
    }
    return x - ((z * (0.5f * y - v * r) - y) - v * -0.166666657f);
}

/* 0x00136560, 0x284 bytes. __kernel_tanf(x, y, iy): tan(x + y) on [-pi/4, pi/4] (iy = 1) or
   -1/tan(x + y) (iy = -1). */
float func_00136560(float x, float y, int iy)
{
    float z, r, v, w, s, a, t;
    int ix, hx;

    hx = fw_get(x);
    ix = hx & 0x7FFFFFFF;
    if (ix < 0x31800000) {                  /* |x| < 2^-28 */
        if ((int)x == 0) {
            if ((ix | (iy + 1)) == 0) {
                return 1.0f / func_00136B88(x);
            }
            return (iy == 1) ? x : -1.0f / x;
        }
    }
    if (ix >= 0x3F2CA140) {                 /* |x| >= 0.6744 */
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = 0.785398126f - x;               /* pio4 */
        w = 3.77489435e-08f - y;            /* pio4lo */
        x = z + w;
        y = 0.0f;
    }
    z = x * x;
    w = z * z;
    /* Split the polynomial into odd and even terms. */
    r = g_004241D8[1] + w * (g_004241D8[3] + w * (g_004241D8[5] + w * (g_004241D8[7] +
        w * (g_004241D8[9] + w * g_004241D8[11]))));
    v = z * (g_004241D8[2] + w * (g_004241D8[4] + w * (g_004241D8[6] + w * (g_004241D8[8] +
        w * (g_004241D8[10] + w * g_004241D8[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += g_004241D8[0] * s;
    w = x + r;
    if (ix >= 0x3F2CA140) {
        v = (float)iy;
        return (float)(1 - ((hx >> 30) & 2)) * (v - 2.0f * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1) {
        return w;
    }
    /* Compute -1/(x+r) accurately. */
    z = fw_set(fw_get(w) & 0xFFFFF000);
    v = r - (z - x);
    t = a = -1.0f / w;
    t = fw_set(fw_get(t) & 0xFFFFF000);
    s = 1.0f + t * z;
    return t + a * (s + t * v);
}

/* 0x001367E8, 0x34 bytes. fabs(x) for a soft-float double (held in one 64-bit register): clears
   the sign bit. */
double func_001367E8(double x)
{
    DWord u;

    u.d = x;
    u.w[1] &= 0x7FFFFFFF;
    return u.d;
}

/* 0x00136820, 0x28C bytes. atanf(x): arctangent by range reduction to one of five intervals
   (atanhi/atanlo offsets) and a degree-11 polynomial. */
float func_00136820(float x)
{
    float w, s1, s2, z;
    int ix, hx, id;

    hx = fw_get(x);
    ix = hx & 0x7FFFFFFF;
    if (ix > 0x507FFFFF) {                  /* |x| >= 2^34 */
        if (hx > 0) {
            return g_00424210[3] + g_00424220[3];
        }
        return -g_00424210[3] - g_00424220[3];
    }
    if (ix < 0x3EE00000) {                  /* |x| < 0.4375 */
        if (ix < 0x31000000) {              /* |x| < 2^-29 */
            if (HUGE_F + x > 1.0f) {
                return x;                   /* raise inexact */
            }
        }
        id = -1;
    } else {
        x = func_00136B88(x);
        if (ix < 0x3F980000) {              /* |x| < 1.1875 */
            if (ix < 0x3F300000) {          /* 7/16 <= |x| < 11/16 */
                id = 0;
                x = ((x + x) - 1.0f) / (2.0f + x);
            } else {                        /* 11/16 <= |x| < 19/16 */
                id = 1;
                x = (x - 1.0f) / (x + 1.0f);
            }
        } else {
            if (ix < 0x401C0000) {          /* |x| < 2.4375 */
                id = 2;
                x = (x - 1.5f) / (1.0f + 1.5f * x);
            } else {                        /* 2.4375 <= |x| < 2^34 */
                id = 3;
                x = -1.0f / x;
            }
        }
    }
    /* End of argument reduction. */
    z = x * x;
    w = z * z;
    /* Break the sum aT[i] z^(i+1) into odd and even poly. */
    s1 = z * (g_00424230[0] + w * (g_00424230[2] + w * (g_00424230[4] + w * (g_00424230[6] +
         w * (g_00424230[8] + w * g_00424230[10])))));
    s2 = w * (g_00424230[1] + w * (g_00424230[3] + w * (g_00424230[5] + w * (g_00424230[7] +
         w * g_00424230[9]))));
    if (id < 0) {
        return x - x * (s1 + s2);
    }
    z = g_00424210[id] - ((x * (s1 + s2) - g_00424220[id]) - x);
    return (hx < 0) ? -z : z;
}

/* 0x00136AB0, 0xD4 bytes. cosf(x): small arguments go straight to the kernel, others are reduced
   by __ieee754_rem_pio2f and dispatched on the quadrant. */
float func_00136AB0(float x)
{
    float y[2];
    int n, ix;

    ix = fw_get(x) & 0x7FFFFFFF;
    if (ix <= 0x3F490FD8) {
        return func_00135AA0(x, 0.0f);
    }
    n = func_001356F0(x, y);
    switch (n & 3) {
    case 0:
        return func_00135AA0(y[0], y[1]);
    case 1:
        return -func_00136458(y[0], y[1], 1);
    case 2:
        return -func_00135AA0(y[0], y[1]);
    default:
        return func_00136458(y[0], y[1], 1);
    }
}

/* 0x00136B88, 0x28 bytes. fabsf(x): clears the sign bit. */
float func_00136B88(float x)
{
    return fw_set(fw_get(x) & 0x7FFFFFFF);
}

/* 0x00136BB0, 0xD8 bytes. floorf(x): clears the fraction bits, rounding negative values down;
   |x| >= 2^23 is returned as is. */
float func_00136BB0(float x)
{
    int i0, j0;
    u32 i, ix;

    i0 = fw_get(x);
    ix = i0 & 0x7FFFFFFF;
    j0 = (ix >> 23) - 0x7F;
    if (j0 < 23) {
        if (j0 < 0) {                       /* |x| < 1 */
            if (HUGE_F + x > 0.0f) {        /* raise inexact if x != 0 */
                if (i0 >= 0) {
                    i0 = 0;
                } else if (ix > 0x007FFFFF) {
                    i0 = (int)0xBF800000;        /* -1.0f */
                }
            }
        } else {
            i = 0x007FFFFF >> j0;
            if ((i0 & i) == 0) {
                return x;                   /* x is integral */
            }
            if (HUGE_F + x > 0.0f) {        /* raise inexact flag */
                if (i0 < 0) {
                    i0 += 0x00800000 >> j0;
                }
                i0 &= ~i;
            }
        }
        x = fw_set(i0);
    }
    return x;
}

/* 0x00136C88, 0xE8 bytes. sinf(x): small arguments go straight to the kernel, others are reduced
   by __ieee754_rem_pio2f and dispatched on the quadrant. */
float func_00136C88(float x)
{
    float y[2];
    int n, ix;

    ix = fw_get(x) & 0x7FFFFFFF;
    if (ix <= 0x3F490FD8) {
        return func_00136458(x, 0.0f, 0);
    }
    n = func_001356F0(x, y);
    switch (n & 3) {
    case 0:
        return func_00136458(y[0], y[1], 1);
    case 1:
        return func_00135AA0(y[0], y[1]);
    case 2:
        return -func_00136458(y[0], y[1], 1);
    default:
        return -func_00135AA0(y[0], y[1]);
    }
}

/* 0x00136D70, 0x78 bytes. tanf(x): small arguments go straight to the kernel, others are reduced
   by __ieee754_rem_pio2f (odd quadrants give -1/tan). */
float func_00136D70(float x)
{
    float y[2];
    int n, ix;

    ix = fw_get(x) & 0x7FFFFFFF;
    if (ix <= 0x3F490FDA) {
        return func_00136560(x, 0.0f, 1);
    }
    n = func_001356F0(x, y);
    return func_00136560(y[0], y[1], 1 - ((n & 1) << 1));
}

/* 0x00136DE8, 0x14 bytes. pow(x, y) for soft-float doubles: tail call to __ieee754_pow (built
   without the error-handling wrapper). */
double func_00136DE8(double x, double y)
{
    return func_001340D0(x, y);
}

/* 0x00136E00, 0x14 bytes. atan2f(y, x): tail call to __ieee754_atan2f. */
float func_00136E00(float y, float x)
{
    return func_00135340(y, x);
}

/* 0x00136E18, 0x14 bytes. fmodf(x, y): tail call to __ieee754_fmodf. */
float func_00136E18(float x, float y)
{
    return func_00135520(x, y);
}

/* ---------------------------------------------------------------------------------------------- */
/* libmpeg motion compensation. mp = decoder state: +0x130 second field?, +0x13C macroblock width,  */
/* +0x160 picture coding type (2 = P), +0x184 picture structure (1 top field, 2 bottom field,      */
/* 3 frame), +0x188 top field first, +0x1C8/+0x1CC forward/backward reference frames, +0x1D8..     */
/* +0x1EC reference fields, +0x820 index of the current macroblock record (0x140 bytes at +0x6C8). */
/* ---------------------------------------------------------------------------------------------- */

#define MP32(off)   (*(int *)(mp + (off)))
#define MBREC(off)  (*(int *)(mp + MP32(0x820) * 0x140 + (off)))

/* 0x00136E30, 0x184 bytes. Dual-prime arithmetic (MPEG-2 7.6.3.6): derives the two opposite
   parity vectors dmv[0..1] / dmv[2..3] from the vector (mvx, mvy) and the differential dmvector. */
void func_00136E30(u8 *mp, int *dmv, int *dmvector, int mvx, int mvy)
{
    if (MP32(0x184) == 3) {                 /* frame picture */
        if (MP32(0x188) != 0) {             /* top field first */
            dmv[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            dmv[2] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[3] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            dmv[0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            dmv[2] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[3] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {                                /* field picture */
        dmv[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        dmv[1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (MP32(0x184) == 1) {             /* top field */
            dmv[1] = dmv[1] - 1;
        } else {
            dmv[1] = dmv[1] + 1;
        }
    }
}

/* 0x00136FB8, 0x704 bytes. Forms the predictions of one macroblock (MPEG-2 form_predictions):
   forward then backward (averaged with the forward one when both exist), per motion type (frame
   pictures: 1 field, 2 frame, 3 dual prime; field pictures: 1 field, 2 16x8, 3 dual prime). pmv =
   PMV[2][2][2], mvfs = motion_vertical_field_select[2][2]. */
void func_00136FB8(u8 *mp, int bx, int by, int mb_type, int motion_type, int *pmv, int *mvfs,
                   int *dmvector)
{
    int dmv[4];
    u32 refs[4];
    int fwd, avg, bottom, other;

    MBREC(0x6CC) = 0;
    fwd = mb_type & 8;                      /* macroblock_motion_forward */
    avg = 0;

    if (fwd != 0 || MP32(0x160) == 2) {
        avg = 1;
        if (MP32(0x184) == 3) {             /* frame picture */
            if (motion_type == 2 || fwd == 0) {
                func_00137910(mp, *(u32 *)(mp + 0x1C8), 0, 0, 0, 16, bx, by,
                              pmv[0], pmv[1], 0, 0);
            } else if (motion_type == 1) {
                func_00137910(mp, *(u32 *)(mp + 0x1C8), mvfs[0], 0, 0, 8, bx, by,
                              pmv[0], pmv[1] >> 1, motion_type, 0);
                func_00137910(mp, *(u32 *)(mp + 0x1C8), mvfs[2], 1, 0, 8, bx, by,
                              pmv[4], pmv[5] >> 1, motion_type, 0);
            } else if (motion_type == 3) {
                func_00136E30(mp, dmv, dmvector, pmv[0], pmv[1] >> 1);
                func_00137910(mp, *(u32 *)(mp + 0x1C8), 0, 0, 0, 8, bx, by,
                              pmv[0], pmv[1] >> 1, 1, 0);
                func_00137910(mp, *(u32 *)(mp + 0x1C8), 1, 0, 0, 8, bx, by,
                              dmv[0], dmv[1], 1, 1);
                func_00137910(mp, *(u32 *)(mp + 0x1C8), 1, 1, 0, 8, bx, by,
                              pmv[0], pmv[1] >> 1, 1, 0);
                func_00137910(mp, *(u32 *)(mp + 0x1C8), 0, 1, 0, 8, bx, by,
                              dmv[2], dmv[3], 1, 1);
            } else {
                func_00141308(mp, g_00424268, motion_type);
            }
        } else {                            /* field picture */
            bottom = (MP32(0x184) == 2);
            refs[0] = *(u32 *)(mp + 0x1D8);
            refs[1] = *(u32 *)(mp + 0x1E8);
            refs[2] = *(u32 *)(mp + 0x1DC);
            refs[3] = *(u32 *)(mp + 0x1EC);

            /* P picture, second field, other parity: predict from the first field of this frame. */
            other = 0;
            if (MP32(0x160) == 2 && MP32(0x130) != 0) {
                other = (bottom != mvfs[0]);
            }

            if (motion_type == 1 || fwd == 0) {
                func_00137910(mp, refs[other * 2 + mvfs[0]], 0, 0, 0, 16, bx, by,
                              pmv[0], pmv[1], 0, 0);
            } else if (motion_type == 2) {
                func_00137910(mp, refs[other * 2 + mvfs[0]], 0, 0, 0, 8, bx, by,
                              pmv[0], pmv[1], 0, 0);
                other = 0;
                if (MP32(0x160) == motion_type && MP32(0x130) != 0) {
                    other = (bottom != mvfs[2]);
                }
                func_00137910(mp, refs[other * 2 + mvfs[2]], 0, 0, 8, 8, bx, by,
                              pmv[4], pmv[5], 0, 0);
            } else if (motion_type == 3) {
                other = (MP32(0x130) != 0) ? 1 : 0;
                func_00136E30(mp, dmv, dmvector, pmv[0], pmv[1]);
                func_00137910(mp, refs[bottom], 0, 0, 0, 16, bx, by, pmv[0], pmv[1], 0, 0);
                func_00137910(mp, refs[other * 2 + (bottom ? 0 : 1)], 0, 0, 0, 16, bx, by,
                              dmv[0], dmv[1], 0, 1);
            } else {
                func_00141308(mp, g_00424288, motion_type);
            }
        }
    }

    if (mb_type & 4) {                      /* macroblock_motion_backward */
        if (MP32(0x184) == 3) {
            if (motion_type == 2) {
                func_00137910(mp, *(u32 *)(mp + 0x1CC), 0, 0, 0, 16, bx, by,
                              pmv[2], pmv[3], 0, avg);
            } else {
                func_00137910(mp, *(u32 *)(mp + 0x1CC), mvfs[1], 0, 0, 8, bx, by,
                              pmv[2], pmv[3] >> 1, 1, avg);
                func_00137910(mp, *(u32 *)(mp + 0x1CC), mvfs[3], 1, 0, 8, bx, by,
                              pmv[6], pmv[7] >> 1, 1, avg);
            }
        } else if (motion_type == 1) {
            func_00137910(mp, mvfs[1] != 0 ? *(u32 *)(mp + 0x1EC) : *(u32 *)(mp + 0x1DC),
                          0, 0, 0, 16, bx, by, pmv[2], pmv[3], 0, avg);
        } else if (motion_type == 2) {
            func_00137910(mp, mvfs[1] != 0 ? *(u32 *)(mp + 0x1EC) : *(u32 *)(mp + 0x1DC),
                          0, 0, 0, 8, bx, by, pmv[2], pmv[3], 0, avg);
            func_00137910(mp, mvfs[3] != 0 ? *(u32 *)(mp + 0x1EC) : *(u32 *)(mp + 0x1DC),
                          0, 0, 8, 8, bx, by, pmv[6], pmv[7], 0, avg);
        } else {
            func_00141308(mp, g_004242A8, motion_type);
        }
    }
}

/* 0x001376C0, 0x250 bytes. Motion compensation of one macroblock: intra macroblocks only wait for
   the toSPR DMA channel; others check the motion type, form the predictions, wait and send them.
   Then fills the current macroblock record (+0x6C8 output address, +0x6D0 intra, +0x6D4, +0x6D8
   predicted). Returns 0 (and sets the error flag +0x12C) on a bad motion type, else 1. */
int func_001376C0(u8 *mp, int mb_addr, int mb_kind, int mb_type, int motion_type, int *pmv,
                  int *mvfs, int *dmvector)
{
    int row, col, intra;
    int *fb;

    row = mb_addr / MP32(0x13C);
    col = mb_addr % MP32(0x13C);
    intra = mb_type & 1;

    if (intra) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
            /* wait for the toSPR channel (D9_CHCR STR) */
        }
        MBREC(0x6D8) = 0;
    } else {
        if ((u32)(motion_type - 1) >= 3) {
            func_00141308(mp, g_004242C8, motion_type);
            MP32(0x12C) = 1;
            return 0;
        }
        func_00136FB8(mp, col << 4, row << 4, mb_type, motion_type, pmv, mvfs, dmvector);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        func_00139968(mp);
        MBREC(0x6D8) = 1;
    }

    if (mb_kind == 1 && (mb_type & 2) != 0) {
        MBREC(0x6D4) = mb_kind;
    } else {
        MBREC(0x6D4) = 0;
    }
    MBREC(0x6D0) = intra;

    if (MP32(0x184) == 3) {
        fb = *(int **)(mp + 0x1D0);
    } else if (MP32(0x184) == 2) {
        fb = *(int **)(mp + 0x1F0);
    } else {
        fb = *(int **)(mp + 0x1E0);
    }
    MBREC(0x6C8) = fb[0] + (col * fb[4] + row) * 0x180;
    return 1;
}

#endif /* SW2E_PC */
