/*
 * pc_hw.c - the PC side of src/sw2e_pc.h: the VU0 micro subroutines and the interrupt calls
 * the decompiled code uses inline on the PS2.
 *
 * The matrix order (T x Rz x Ry x Rx, rows stored with the translation last) is the one that
 * poses the game's characters correctly (docs/formats/PS2MODEL.md). It still has to be checked
 * against the VU0 microcode itself, which is not decompiled yet.
 */
#include <math.h>
#include "upp.h"

extern const upp_platform *sw2e_platform;

static void rotation(float *m, const float *rot)
{
    float cx = cosf(rot[0]), sx = sinf(rot[0]);
    float cy = cosf(rot[1]), sy = sinf(rot[1]);
    float cz = cosf(rot[2]), sz = sinf(rot[2]);
    /* column-vector R = Rz * Ry * Rx */
    float r[3][3] = {
        { cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx },
        { sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx },
        { -sy, cy * sx, cy * cx },
    };
    int i, k;

    /* the PS2 keeps row vectors: row i holds column i of R */
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++)
            m[i * 4 + k] = r[k][i];
        m[i * 4 + 3] = 0.0f;
    }
    m[12] = m[13] = m[14] = 0.0f;
    m[15] = 1.0f;
}

void sw2e_vu0_rotation(float *m, const float *rot)
{
    rotation(m, rot);
}

void sw2e_vu0_matrix(float *m, const float *rot, const float *pos)
{
    rotation(m, rot);
    m[12] = pos[0];
    m[13] = pos[1];
    m[14] = pos[2];
    m[15] = 1.0f;
}

/* Stand-ins the decompiled code declares for VU0 micro subroutines (to check against the VU0
 * microcode): 0x30 the angle of (x, z), 0x20 sine and cosine, 0x70 a turn about the Y axis
 * applied after a matrix (rows: v' = v * m * Ry). */
float vu0_angle(float x, float z)
{
    return atan2f(x, z);
}

void vu0_sincos(float a, float *s, float *c)
{
    *s = sinf(a);
    *c = cosf(a);
}

void vu0_rotate(float out[4][4], float in[4][4], float angle)
{
    float c = cosf(angle), s = sinf(angle), t[4][4];
    int i;

    for (i = 0; i < 4; i++) {
        t[i][0] = in[i][0] * c + in[i][2] * s;
        t[i][1] = in[i][1];
        t[i][2] = -in[i][0] * s + in[i][2] * c;
        t[i][3] = in[i][3];
    }
    for (i = 0; i < 4; i++) {
        out[i][0] = t[i][0];
        out[i][1] = t[i][1];
        out[i][2] = t[i][2];
        out[i][3] = t[i][3];
    }
}

void vu0_rot_y(float m[4][4], float yaw)
{
    vu0_rotate(m, m, yaw);
}

/* 0x60: a turn about the X axis applied after a matrix */
void vu0_rot_x(float m[4][4], float a)
{
    float c = cosf(a), s = sinf(a);
    int i;

    for (i = 0; i < 4; i++) {
        float y = m[i][1], z = m[i][2];

        m[i][1] = y * c - z * s;
        m[i][2] = y * s + z * c;
    }
}

float vu0_atan2(float y, float x) { return atan2f(y, x); }   /* 0x30 */
float vu0_cos(float a) { return cosf(a); }                     /* 0x10 */
float vu0_sin(float a) { return sinf(a); }                     /* 0x00 */

/* The EI at the end of an interrupt handler: the handlers run inside the interrupt gate
 * (ps2_kernel.c), nothing to re-enable. */
void sw2e_intr_enable(void)
{
}

/* system.c's vertical blank handler re-sends the last frame's DMA chain while the game builds the
 * next one (field rendering: the other field's buffer gets the same picture). On the PS2 the
 * re-send runs on the DMA and VU1 beside the game, nearly free. On the PC it runs the emulated
 * VU1 again (thousands of programs) on the game's own time for a picture that does not change: a
 * battle frame that takes a little more than one tick then drops under 30 frames a second
 * (measured on a crowded fight: 0.45 game passes a tick with one re-send, 0.93 without, same
 * picture). Option sw2e.field_resends = re-sends allowed per game frame (default 0; -1 = every
 * tick, as the hardware). */
extern const upp_platform *sw2e_platform;
static volatile int g_resends;

void sw2e_frame_flipped(void)
{
    g_resends = 0;
}

int sw2e_field_resend(void)
{
    static int limit = -2;

    if (limit == -2)
        limit = (int)sw2e_platform->option_number("sw2e.field_resends", 0);
    if (limit < 0)
        return 1;
    if (g_resends >= limit)
        return 0;
    g_resends++;
    return 1;
}

/* ---- Sony's VU0 library (libvu0), row-vector matrices of 4 x 4 floats ---- */

/* sceVu0UnitMatrix(m) */
void func_00142EA8(float *m)
{
    int i;

    for (i = 0; i < 16; i++)
        m[i] = i % 5 == 0 ? 1.0f : 0.0f;
}

/* m0 = m1 x r (row vectors), r a rotation set up by the caller; m0 may be m1 */
static void rot_apply(float *m0, const float *m1, const float *r)
{
    float t[16];
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            t[i * 4 + k] = m1[i * 4 + 0] * r[0 * 4 + k] + m1[i * 4 + 1] * r[1 * 4 + k]
                + m1[i * 4 + 2] * r[2 * 4 + k] + m1[i * 4 + 3] * r[3 * 4 + k];
    for (i = 0; i < 16; i++)
        m0[i] = t[i];
}

/* 0x00142FF0: sceVu0RotMatrixX(m0, m1, rx): m0 = m1 turned by rx about X (see libmc_vu0_pad.c) */
void func_00142FF0(float *m0, float *m1, float angle)
{
    float r[16];
    float c = cosf(angle), s = sinf(angle);

    func_00142EA8(r);
    r[5] = c; r[6] = s;
    r[9] = -s; r[10] = c;
    rot_apply(m0, m1, r);
}

/* 0x00143098: sceVu0RotMatrixY(m0, m1, ry): m0 = m1 turned by ry about Y */
void func_00143098(float *m0, float *m1, float angle)
{
    float r[16];
    float c = cosf(angle), s = sinf(angle);

    func_00142EA8(r);
    r[0] = c; r[2] = -s;
    r[8] = s; r[10] = c;
    rot_apply(m0, m1, r);
}

/* 0x001436C8: copies x, y, z */
void func_001436C8(float *to, const float *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* sceVu0NormalLightMatrix(m, l0, l1, l2): the three light directions, normalised and turned
 * round, as the rows of a matrix that is then transposed (to check against the VU0 code) */
void func_00143268(float *m, const float *l0, const float *l1, const float *l2)
{
    const float *l[3] = { l0, l1, l2 };
    float t[16];
    int i, k;

    for (i = 0; i < 3; i++) {
        float n = sqrtf(l[i][0] * l[i][0] + l[i][1] * l[i][1] + l[i][2] * l[i][2]);
        float s = n > 0.0f ? -1.0f / n : 0.0f;

        t[i * 4 + 0] = l[i][0] * s;
        t[i * 4 + 1] = l[i][1] * s;
        t[i * 4 + 2] = l[i][2] * s;
        t[i * 4 + 3] = 0.0f;
    }
    t[12] = t[13] = t[14] = 0.0f;
    t[15] = 1.0f;
    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i * 4 + k] = t[k * 4 + i];
}

/* sceVu0LightColorMatrix(m, c0, c1, c2, ambient): the colours as the matrix's vectors */
void func_00143328(float *m, const float *c0, const float *c1, const float *c2, const float *a)
{
    const float *c[4] = { c0, c1, c2, a };
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i * 4 + k] = c[i][k];
}
