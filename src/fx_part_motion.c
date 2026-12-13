/*
 * fx_part_motion.c - battle officer restore from a save block, and the effect particle motion
 * steps (start velocity, forces, colour / alpha fades) of effect model parts.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Effect part fields used here (part = effect model + 0x20, def = its definition + 0x10):
 *   part +0x268 PS2 address of a key table? (+8 alpha keys, +0x10 colour step keys), +0x26C key
 *   index, +0x29C spread angle, +0x2AC flag byte (bit 1: def vectors are local to the matrix
 *   +0x320), +0x2B0 position, +0x2C0 velocity, +0x2D0 rotation, +0x2E0 spin, +0x2F0 colour
 *   (r, g, b, alpha in 0..1), +0x300 colour step, +0x310 origin, +0x320 4x4 matrix.
 *   Scratchpad 0x70000D68 / 0x70000D6C: time scale switch / time scale.
 */

#define SW2E_FILE_FX_PART_MOTION_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x), cosf(float x), sinf(float x);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

void func_001C2AF0(u8 *part, u8 *def, int mode);

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

#define TIME_SCALED (*(int *)PS2_PTR(0x70000D68) != 0)
#define TIME_SCALE (*(float *)PS2_PTR(0x70000D6C))

/* The rotation matrix of the angles `rot` (VU0 micro subroutine 0x40) into m. */
#ifdef SW2E_PC
#define ROT_MATRIX(m, rot) sw2e_vu0_rotation((float *)(m), (const float *)(rot))
#else
#define ROT_MATRIX(m, rot)                                              \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "vcallms 0x40\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot) : "$9", "memory")
#endif

/* A turn of matrix `m`'s rows about the Z axis (VU0 micro subroutine 0x80, assumed). */
static void rot_z(float m[4][4], float a)
{
    float c = cosf(a), s = sinf(a);
    int i;

    for (i = 0; i < 4; i++) {
        float x = m[i][0], y = m[i][1];

        m[i][0] = x * c - y * s;
        m[i][1] = x * s + y * c;
    }
}

/* VU0 row vector times matrix: out = v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3]. */
static void mat_vec(float *out, const float *m, const float *v)
{
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = m[i] * v[0] + m[4 + i] * v[1] + m[8 + i] * v[2] + m[12 + i] * v[3];
    for (i = 0; i < 4; i++)
        out[i] = r[i];
}

static void vec_add(float *d, const float *a)
{
    int i;

    for (i = 0; i < 4; i++)
        d[i] = d[i] + a[i];
}

static inline void vec_scale(float *d, const float *a, float k)
{
    int i;

    for (i = 0; i < 4; i++)
        d[i] = a[i] * k;
}

/* The length of the x, y, z part (VU0: zero vector 0x700000C0 minus v, squares, vsqrt). */
static float len3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/* VU0 outer product (vopmula / vopmsub): the cross product a x b, w = 0. */
static inline void cross(float *out, const float *a, const float *b)
{
    float r0 = a[1] * b[2] - b[1] * a[2];
    float r1 = a[2] * b[0] - b[2] * a[0];
    float r2 = a[0] * b[1] - b[0] * a[1];

    out[0] = r0;
    out[1] = r1;
    out[2] = r2;
    out[3] = 0.0f;
}

static inline float wrap_pi(float a)
{
    if (PI_F < a)
        return a - TWO_PI_F;
    if (a <= -PI_F)
        return a + TWO_PI_F;
    return a;
}

static inline float clamp01(float v)
{
    v = v < 1.0f ? v : 1.0f;
    return v < 0.0f ? 0.0f : v;
}

/* base + range / 2 - range / 65535 * (random % 0xFFFF): a random value in base +- range / 2. */
static inline float jitter(float base, float range)
{
    u32 *seed = (u32 *)PS2_PTR(0x7000015C);

    *seed = *seed * 0x41C64E6D + 0x3039;
    return base + range * 0.5f - range / 65535.0f * (float)(int)(((*seed >> 16) & 0xFFFF) % 0xFFFF);
}

static void jitter_n(float *v, const float *range, int n)
{
    int i;

    for (i = 0; i < n; i++)
        v[i] = jitter(v[i], range[i]);
}

/* 0x001BB7F0, 0x6A8 bytes. Restores the battle officer state from the save block (0x002EFB00(2)
 * through 0x001D5B40, 0x00181F20 and 0x001829E0): the header words 0x6AA570-0x6AA57C, the six
 * spare officer slots 0x6AA580 (as 0x693970 + index * 0x88, filled while the OLD count
 * 0x6AA598 lasts) and the count, then the two players' officers (record 0x24E + k of the table
 * 0x5BA6A0: brought in by 0x001B9430 at the saved point and angle, attached to the player's unit
 * or kept in the follower slot 0x6AA59C + k * 4, owned by officer 0x6A3A30 + k * 0xC0), more
 * words 0x6AA5A4-0x6AA5D0, the officer under player control (placed at the saved point, by
 * 0x002D7C60 when bit 0x40000 of +0x84 is set), a 0x001F1A30 pass over the 0x1AD records, and
 * the words 0x6AA5F0 / 0x6AA624. With `skip` set only the plain words are read back. */
void func_001BB7F0(int skip)
{
    u32 blk32[0x22];            /* officer request block at sp+0x80 (0x88 bytes) */
    u8 *blk = (u8 *)blk32;
    u8 *cur, *rec, *b, *o, *off, *u;
    u32 id, k, slot;
    int with_unit, owned;
    float pos[4], rot[4], cell[2];
    union { float f; int i; } angle;

    for (k = 0; k < 0x22; k++)
        blk32[k] = 0;           /* (left uninitialised in the original) */

    cur = func_001D5B40((u8 *)PS2_PTR(func_002EFB00(2)));
    func_00338F50();
    cur = (u8 *)PS2_PTR(func_001829E0(func_00181F20(PS2_ADDR(cur))));
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA570), cur, 4);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA574), cur + 4, 4);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA578), cur + 8, 4);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA57C), cur + 0xC, 4);
    cur += 0x10;

    /* the spare officer slots, while the count still held before this load lasts */
    for (k = 0; k < *(u32 *)PS2_PTR(0x006AA598); k++) {
        func_00118AC0(&id, cur, 4);
        cur += 4;
        *(u32 *)PS2_PTR(0x006AA580 + k * 4) = 0x00693970 + id * 0x88;
    }
    for (; k < 6; k++)
        cur += 4;
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA598), cur, 4);
    cur += 4;

    /* the two players' officers, 0x2C bytes each */
    for (k = 0; k < 2; k++) {
        func_00118AC0(&id, cur, 4);
        if (id == 0xFFFFFFFF) {
            cur += 0x2C;
            continue;
        }
        func_00118AC0((unsigned int *)&with_unit, cur + 4, 4);
        func_00118AC0((unsigned int *)&owned, cur + 8, 4);
        func_00118AC0((unsigned int *)pos, cur + 0xC, 0x10);
        func_00118AC0((unsigned int *)rot, cur + 0x1C, 0x10);
        cur += 0x2C;
        if (skip != 0)
            continue;

        func_00191200(cell, pos);
        ((float *)(blk + 0x28))[0] = cell[0];
        ((float *)(blk + 0x30))[0] = cell[0];
        ((float *)(blk + 0x28))[1] = cell[1];
        ((float *)(blk + 0x30))[1] = cell[1];
        *(float *)(blk + 0x20) = wrap_pi(rot[1]);
        blk[0x79] = 0;
        *(u32 *)(blk + 0x84) = 0;
        *(u32 *)(blk + 0x80) = 0;
        rec = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0) + (k + 0x24E) * 0x2C);
        *(u32 *)(rec + 0x28) |= 0x80000000;
        if (id >= 0x23C && id < 0x24C) {
            if ((*(u32 *)(rec + 0x28) & 0x80000000) != 0)
                rec[8] = (u8)(id - 0x23C);          /* troop kind? */
        } else if (id >= 0x1B3 && id < 0x1B7) {
            if ((*(u32 *)(rec + 0x28) & 0x80000000) != 0)
                rec[8] = (u8)(id - 0x1A3);
        }
        *(u32 *)(rec + 0x28) &= 0x7FFFFFFF;
        *(u32 *)(blk + 8) = PS2_ADDR(rec);
        b = func_001B9430(blk, 0);
        if ((*(u32 *)(blk + 0x80) & 0x20000) != 0) {
            ((u32 *)(b + 0x30))[0] = ((u32 *)(blk + 0x30))[0];
            ((u32 *)(b + 0x30))[1] = ((u32 *)(blk + 0x30))[1];
        } else {
            ((u32 *)(b + 0x30))[0] = ((u32 *)(blk + 0x28))[0];
            ((u32 *)(b + 0x30))[1] = ((u32 *)(blk + 0x28))[1];
        }
        if (with_unit != 0) {
            func_0016BD80(PS2_PTR(0x00574DE0 + k * 0x630), PS2_PTR(*(u32 *)(b + 0x14)), 1);
        } else {
            u32 *follower = (u32 *)PS2_PTR(0x006AA59C + k * 4);

            if (*follower != 0) {
                o = (u8 *)PS2_PTR(*follower);
                *(u32 *)(o + 0xB8) &= 0xFFF9FFFF;
                o = (u8 *)PS2_PTR(*follower);
                *(u32 *)(o + 0xBC) &= 0xFEFFFFFF;
                *follower = 0;
            }
            *(u32 *)(b + 0xB8) |= k == 0 ? 0x20000 : 0x40000;
            *follower = PS2_ADDR(b);
        }
        if (owned != 0) {
            slot = 0x006A3A30 + k * 0xC0;
            *(u32 *)(b + 0xBC) |= 0x1000000;
            if (*(u32 *)(b + 8) != slot)
                *(u32 *)(b + 0xBC) &= ~2u;
            *(u32 *)(b + 8) = slot;
        }
    }

    func_00118AC0((unsigned int *)PS2_PTR(0x006AA5A4), cur, 0xC);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA5B0), cur + 0xC, 0xC);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA5BC), cur + 0x18, 0xC);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA5C8), cur + 0x24, 8);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA5D0), cur + 0x2C, 8);

    if (skip == 0) {
        func_00118AC0(&id, cur + 0x34, 4);
        if (id != 0xFFFFFFFF) {
            o = (u8 *)PS2_PTR(0x00693970 + id * 0x88);
            func_001BAF20(o);
            off = (u8 *)PS2_PTR(0x006A3A30 + *(int *)(o + 0x14) * 0xC0);
            func_00118AC0((unsigned int *)pos, cur + 0x38, 0x10);
            func_00118AC0((unsigned int *)rot, cur + 0x48, 0x10);
            if ((*(u32 *)(o + 0x84) & 0x40000) != 0) {
                /* original: a0 = off, a1 = pos, f12 = rot[1] (see the report on 0x002D7C60) */
                angle.f = rot[1];
                func_002D7C60(angle.i, off, (int)PS2_ADDR(pos));
                func_002071F0(off, pos);
            } else {
                u = (u8 *)PS2_PTR(*(u32 *)(off + 0x14));
                func_001660C0(u, pos);
                *(float *)(u + 0x238) = rot[1];
                u[0x27C] &= ~1;
                *(float *)(u + 0x54) = rot[1];
                func_00207260(off, o + 0x38);
            }
            func_00191200(cell, pos);
            ((float *)(off + 0x30))[0] = cell[0];
            ((float *)(off + 0x30))[1] = cell[1];
            ((float *)(o + 0x28))[0] = cell[0];
            ((float *)(o + 0x28))[1] = cell[1];
            ((float *)(o + 0x30))[0] = cell[0];
            ((float *)(o + 0x30))[1] = cell[1];
            *(u32 *)(off + 0xBC) = (*(u32 *)(off + 0xBC) & 0xFFEFFFF5) | 4;
        }
        for (k = 0; k < 0x1AD; k++)
            func_001F1A30((u8 *)PS2_PTR(0x00693970 + k * 0x88));
    }
    cur += 0x58;

    func_00118AC0((unsigned int *)PS2_PTR(0x006AA5F0), cur, 4);
    func_00118AC0((unsigned int *)PS2_PTR(0x006AA624), func_0034B840(cur + 4), 4);
}

/* 0x001C1900, 0x824 bytes. Gives a new effect part its start motion. `how` bits 0xF000: a
 * random push (+-250 on two or three axes; 0x2000 x/z, 0x4000 x/y, 0x8000 x/y around y -250)
 * normalised to the speed src +0x20 and added to the position; else bits 0x30000: a push of
 * src +0x20 along -y (0x10000: along z) turned about Z (0x10000: about Y) by an angle picked
 * from src +0x28..+0x2C in src +0x1C steps (step `pick` with 0x100000, else random), kept in
 * +0x29C; else `jitter` bit 4 scatters the position by def +0x80. Then with `src`: `jitter`
 * 0x2000 turns the position about src +0x30 by the angles src +0x40, and `how` 0x2C0000 keeps
 * src +0x30 as origin +0x310. `jitter` bits 8 / 0x40 / 0x80 / 0x400 / 0x800 scatter the
 * velocity, rotation, spin, colour and colour step by def +0x90 / +0xD0 / +0xE0 / +0x120 /
 * +0x130. */
void func_001C1900(u8 *part, u8 *def, u8 *src, u32 how, u32 jitter_bits, int pick)
{
    float base[4], range[4], m[4][4], v[4], d[4];
    float *pos = (float *)(part + 0x2B0);
    float speed;
    u32 n, *seed;
    int i, k;

    if ((how & 0xF000) != 0) {
        base[0] = base[1] = base[2] = base[3] = 0.0f;
        range[3] = 0.0f;
        if ((how & 0x2000) != 0) {
            range[0] = 500.0f;
            range[1] = 0.0f;
            range[2] = 500.0f;
        } else if ((how & 0x4000) != 0) {
            range[0] = 500.0f;
            range[1] = 500.0f;
            range[2] = 0.0f;
        } else if ((how & 0x8000) != 0) {
            base[1] = -250.0f;
            range[0] = 500.0f;
            range[1] = 500.0f;
            range[2] = 0.0f;
        } else {
            range[0] = 500.0f;
            range[1] = 500.0f;
            range[2] = 500.0f;
        }
        jitter_n(base, range, 3);
        speed = *(float *)(src + 0x20) / len3(base);
        vec_scale(base, base, speed);
        vec_add(pos, base);
    } else if ((how & 0x30000) != 0) {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[3] = 0.0f;
        if ((how & 0x10000) != 0) {
            v[2] = *(float *)(src + 0x20);
        } else {
            v[1] = *(float *)(src + 0x20) * -1.0f;
            v[2] = 0.0f;
        }
        n = *(u32 *)(src + 0x1C);
        if ((how & 0x100000) == 0) {
            if (n == 0) {
                pick = 0;
            } else {
                seed = (u32 *)PS2_PTR(0x7000015C);
                *seed = *seed * 0x41C64E6D + 0x3039;
                pick = (int)(((*seed >> 16) & 0xFFFF) % n);
            }
        }
        *(float *)(part + 0x29C) = *(float *)(src + 0x28) + 0.0f
            + (*(float *)(src + 0x2C) - *(float *)(src + 0x28)) / (float)(int)n * (float)pick;
        for (i = 0; i < 4; i++)
            for (k = 0; k < 4; k++)
                m[i][k] = ((float *)PS2_PTR(0x70000000))[i * 4 + k];
        if ((how & 0x10000) != 0)
            vu0_rot_y(m, *(float *)(part + 0x29C));
        else
            rot_z(m, *(float *)(part + 0x29C));
        mat_vec(v, &m[0][0], v);
        vec_add(pos, v);
    } else if ((jitter_bits & 4) != 0) {
        jitter_n(pos, (float *)(def + 0x80), 3);
    }

    if (src != 0) {
        if ((jitter_bits & 0x2000) != 0) {
            for (i = 0; i < 4; i++)
                d[i] = pos[i] - ((float *)(src + 0x30))[i];
            ROT_MATRIX(m, src + 0x40);
            mat_vec(d, &m[0][0], d);
            for (i = 0; i < 4; i++)
                pos[i] = d[i] + ((float *)(src + 0x30))[i];
        }
        if ((how & 0x2C0000) != 0) {
            for (i = 0; i < 4; i++)
                ((u32 *)(part + 0x310))[i] = ((u32 *)(src + 0x30))[i];
        }
    }

    if ((jitter_bits & 0xCC8) != 0) {
        if ((jitter_bits & 8) != 0)
            jitter_n((float *)(part + 0x2C0), (float *)(def + 0x90), 3);
        if ((jitter_bits & 0x40) != 0)
            jitter_n((float *)(part + 0x2D0), (float *)(def + 0xD0), 3);
        if ((jitter_bits & 0x80) != 0)
            jitter_n((float *)(part + 0x2E0), (float *)(def + 0xE0), 3);
        if ((jitter_bits & 0x400) != 0)
            jitter_n((float *)(part + 0x2F0), (float *)(def + 0x120), 4);
        if ((jitter_bits & 0x800) != 0)
            jitter_n((float *)(part + 0x300), (float *)(def + 0x130), 4);
    }
}

/* 0x001C2130, 0x140 bytes. Forces on an effect part's velocity (unscaled time): bit 8 adds
 * the constant def +0x20, bit 0x20 pulls towards the point def +0x40 at speed def +0; bits
 * 0x100 / 0x400 swirl around def +0x70 / +0x90 (func_001C2AF0). */
void func_001C2130(u8 *part, u8 *def, u32 flags)
{
    float *vel = (float *)(part + 0x2C0);
    float d[4];
    int i;

    if ((flags & 8) != 0)
        vec_add(vel, (float *)(def + 0x20));
    if ((flags & 0x20) != 0) {
        for (i = 0; i < 4; i++)
            d[i] = ((float *)(def + 0x40))[i] - ((float *)(part + 0x2B0))[i];
        vec_scale(d, d, *(float *)def / len3(d));
        vec_add(vel, d);
    }
    if ((flags & 0x100) != 0)
        func_001C2AF0(part, def, 0x100);
    if ((flags & 0x400) != 0)
        func_001C2AF0(part, def, 0x400);
}

/* 0x001C2270, 0x2CC bytes. Moves an effect part one frame (unscaled time): velocity += def
 * +0x70 (bit 2), position += velocity (bits 0x100B), spin += def +0xC0 (0x20), position +=
 * `push` when given, rotation += spin wrapped to -pi..pi (0xB0), colour step += the part's key
 * table entry or def +0x110 (0x200), colour += step clamped to 0..1 (0xB00). Returns 1. */
int func_001C2270(u8 *part, u8 *def, u32 flags, float *push)
{
    float *pos = (float *)(part + 0x2B0);
    float *vel = (float *)(part + 0x2C0);
    float *rot = (float *)(part + 0x2D0);
    float *spin = (float *)(part + 0x2E0);
    float *col = (float *)(part + 0x2F0);
    float *step = (float *)(part + 0x300);
    float t[4];
    u8 *keys;
    int i;

    if ((flags & 2) != 0)
        vec_add(vel, (float *)(def + 0x70));
    if ((flags & 0x100B) != 0)
        vec_add(pos, vel);
    if ((flags & 0x20) != 0)
        vec_add(spin, (float *)(def + 0xC0));
    if (push != 0)
        vec_add(pos, push);
    if ((flags & 0xB0) != 0) {
        for (i = 0; i < 3; i++)
            rot[i] = wrap_pi(rot[i] + spin[i]);
    }
    if ((flags & 0x200) != 0) {
        keys = *(u32 *)(part + 0x268) != 0 ? (u8 *)PS2_PTR(*(u32 *)(part + 0x268)) : 0;
        if (keys == 0 || *(u32 *)(keys + 0x10) == 0)
            vec_add(step, (float *)(def + 0x110));
        else
            vec_add(step, (float *)PS2_PTR(*(u32 *)(keys + 0x10) + *(int *)(part + 0x26C) * 0x10));
    }
    if ((flags & 0xB00) != 0) {
        for (i = 0; i < 4; i++)
            t[i] = col[i] + step[i];
        for (i = 0; i < 4; i++)
            col[i] = clamp01(t[i]);
    }
    return 1;
}

/* 0x001C2540, 0x200 bytes. An effect part's alpha +0x2FC over its life: the full alpha comes
 * from the key table (+8, entry +0xC) or def +0xFC. While the fade-in `*fade` is below 1 it
 * ramps by bit 0x400 / 0x800 / 0x1000 and the fade advances by def +0x18; else from life `t` >=
 * def +0x1C it fades out by bit 0x2000 (linear) / 0x4000 (square) / 0x8000, and `*time` (or a
 * copy of `t`) advances by def +0x20. Both rates follow the scratchpad time scale. */
void func_001C2540(float t, u8 *part, u8 *def, float *fade, float *time, u32 flags)
{
    float rate_in = *(float *)(def + 0x18);
    float rate_out = *(float *)(def + 0x20);
    float full, f = 0.0f, life, a, b, c;
    float own = t;
    int fading_in = 0;
    u8 *keys;

    keys = *(u32 *)(part + 0x268) != 0 ? (u8 *)PS2_PTR(*(u32 *)(part + 0x268)) : 0;
    if (keys != 0 && *(u32 *)(keys + 8) != 0)
        full = *(float *)PS2_PTR(*(int *)(part + 0x26C) * 0x10 + *(u32 *)(keys + 8) + 0xC);
    else
        full = *(float *)(def + 0xFC);
    if (fade != 0) {
        f = *fade;
        if (f < 1.0f)
            fading_in = 1;
    }
    if (time == 0) {
        time = &own;
        life = t;
    } else {
        life = *time;
    }
    if (TIME_SCALED) {
        rate_in = rate_in * TIME_SCALE;
        rate_out = rate_out * TIME_SCALE;
    }

    if (fading_in == 1) {
        if ((flags & 0x400) != 0) {
            a = full * f;
            *(float *)(part + 0x2FC) = full < a ? full : a;
        } else if ((flags & 0x800) != 0) {
            a = full * f;
            b = full - a + f * a;
            b = b < 0.0f ? 0.0f : b;
            c = full - b + a;
            *(float *)(part + 0x2FC) = full < c ? full : c;
        } else if ((flags & 0x1000) != 0) {
            a = full * f;
            b = full - a + f * a;
            b = b < 0.0f ? 0.0f : b;
            c = a - (full - b);
            *(float *)(part + 0x2FC) = full < c ? full : c;
        }
        *fade = *fade + rate_in;
    } else if (!(t < *(float *)(def + 0x1C))) {
        if ((flags & 0x2000) != 0) {
            a = full - full * life;
            *(float *)(part + 0x2FC) = a < 0.0f ? 0.0f : a;
        } else if ((flags & 0x4000) != 0) {
            a = full - life * (full * life);
            *(float *)(part + 0x2FC) = a < 0.0f ? 0.0f : a;
        } else if ((flags & 0x8000) != 0) {
            a = full * life;
            b = full - a;
            b = b < 0.0f ? 0.0f : b;
            c = full - life * a;
            c = c < 0.0f ? 0.0f : c;
            c = b - (c - b);
            *(float *)(part + 0x2FC) = c < 0.0f ? 0.0f : c;
        }
        *time = *time + rate_out;
    }
}

/* 0x001C28E0, 0x210 bytes. More forces on an effect part's velocity (unscaled time): bit 0x10
 * adds def +0x30, bit 0x40 pulls towards def +0x50 at speed def +4 (both through the part
 * matrix +0x320 when flag bit 1 of +0x2AC is set); bits 0x200 / 0x800 swirl around def +0x80 /
 * +0xA0 (func_001C2AF0). */
void func_001C28E0(u8 *part, u8 *def, u32 flags)
{
    float *vel = (float *)(part + 0x2C0);
    float v[4], d[4];
    int i;

    if ((flags & 0x10) != 0) {
        if ((part[0x2AC] & 2) != 0) {
            mat_vec(v, (float *)(part + 0x320), (float *)(def + 0x30));
            vec_add(vel, v);
        } else {
            vec_add(vel, (float *)(def + 0x30));
        }
    }
    if ((flags & 0x40) != 0) {
        if ((part[0x2AC] & 2) != 0)
            mat_vec(v, (float *)(part + 0x320), (float *)(def + 0x50));
        else
            for (i = 0; i < 4; i++)
                v[i] = ((float *)(def + 0x50))[i];
        for (i = 0; i < 4; i++)
            d[i] = v[i] - ((float *)(part + 0x2B0))[i];
        vec_scale(v, d, *(float *)(def + 4) / len3(d));
        vec_add(vel, v);
    }
    if ((flags & 0x200) != 0)
        func_001C2AF0(part, def, 0x200);
    if ((flags & 0x800) != 0)
        func_001C2AF0(part, def, 0x800);
}

/* 0x001C2AF0, 0x234 bytes. A swirl force on an effect part's velocity: around the centre def
 * +0x70 / +0x90 / +0x80 / +0xA0 (mode 0x100 / 0x400 / 0x200 / other; through the part matrix
 * +0x320 when flag bit 1 of +0x2AC is set) about the axis z (0x100, 0x200) or y, with the
 * strength def +0xC / +0x14 / +0x10 / +0x18 (times the scratchpad time scale when on): the
 * tangent built from cross products, normalised to the strength. */
void func_001C2AF0(u8 *part, u8 *def, int mode)
{
    float axis[4], tmp[4], d[4], c[4], r[4], back[4];
    float *pos = (float *)(part + 0x2B0);
    float *centre;
    float k;
    int i;

    k = TIME_SCALED ? TIME_SCALE : 1.0f;
    axis[0] = 0.0f;
    axis[3] = 0.0f;
    if (mode == 0x100) {
        centre = (float *)(def + 0x70);
        k = k * *(float *)(def + 0xC);
        axis[1] = 0.0f;
        axis[2] = 1.0f;
    } else if (mode == 0x400) {
        centre = (float *)(def + 0x90);
        k = k * *(float *)(def + 0x14);
        axis[1] = 1.0f;
        axis[2] = 0.0f;
    } else if (mode == 0x200) {
        centre = (float *)(def + 0x80);
        k = k * *(float *)(def + 0x10);
        axis[1] = 0.0f;
        axis[2] = 1.0f;
    } else {
        centre = (float *)(def + 0xA0);
        k = k * *(float *)(def + 0x18);
        axis[1] = 1.0f;
        axis[2] = 0.0f;
    }
    if ((part[0x2AC] & 2) != 0) {
        mat_vec(tmp, (float *)(part + 0x320), centre);
        centre = tmp;
    }
    for (i = 0; i < 4; i++)
        d[i] = centre[i] - pos[i];
    cross(c, axis, d);
    d[1] = 0.0f;
    cross(axis, d, c);
    for (i = 0; i < 4; i++)
        back[i] = pos[i] - centre[i];
    cross(r, back, axis);
    vec_scale(r, r, k / len3(r));
    vec_add((float *)(part + 0x2C0), r);
}

/* 0x001C2D30, 0x51C bytes. func_001C2270 with every step times the scratchpad time scale
 * (0x70000D6C). Bit 0x200 adds the colour step twice as the original does: the key table entry
 * scaled twice, or def +0x110 unscaled then scaled. Returns 1. */
int func_001C2D30(u8 *part, u8 *def, u32 flags, float *push)
{
    float *pos = (float *)(part + 0x2B0);
    float *vel = (float *)(part + 0x2C0);
    float *rot = (float *)(part + 0x2D0);
    float *spin = (float *)(part + 0x2E0);
    float *col = (float *)(part + 0x2F0);
    float *step = (float *)(part + 0x300);
    float t[4], r[4];
    u8 *keys;
    float *src;
    int i;

    if ((flags & 2) != 0) {
        vec_scale(t, (float *)(def + 0x70), TIME_SCALE);
        vec_add(vel, t);
    }
    if ((flags & 0x100B) != 0) {
        vec_scale(t, vel, TIME_SCALE);
        vec_add(pos, t);
    }
    if ((flags & 0x20) != 0) {
        vec_scale(t, (float *)(def + 0xC0), TIME_SCALE);
        vec_add(spin, t);
    }
    if (push != 0)
        vec_add(pos, push);
    if ((flags & 0xB0) != 0) {
        vec_scale(t, spin, TIME_SCALE);
        for (i = 0; i < 4; i++)
            r[i] = rot[i] + t[i];
        for (i = 0; i < 3; i++)
            rot[i] = wrap_pi(r[i]);
    }
    if ((flags & 0x200) != 0) {
        keys = *(u32 *)(part + 0x268) != 0 ? (u8 *)PS2_PTR(*(u32 *)(part + 0x268)) : 0;
        if (keys != 0 && *(u32 *)(keys + 0x10) != 0) {
            src = (float *)PS2_PTR(*(u32 *)(keys + 0x10) + *(int *)(part + 0x26C) * 0x10);
            vec_scale(t, src, TIME_SCALE);
            vec_add(step, t);
        } else {
            vec_scale(t, (float *)(def + 0x110), TIME_SCALE);
            vec_add(step, (float *)(def + 0x110));
        }
        vec_add(step, t);
    }
    if ((flags & 0xB00) != 0) {
        vec_scale(t, step, TIME_SCALE);
        for (i = 0; i < 4; i++)
            col[i] = clamp01(col[i] + t[i]);
    }
    return 1;
}

/* 0x001C3250, 0x234 bytes. func_001C28E0 with the forces times the scratchpad time scale. */
void func_001C3250(u8 *part, u8 *def, u32 flags)
{
    float *vel = (float *)(part + 0x2C0);
    float v[4], d[4];
    int i;

    if ((flags & 0x10) != 0) {
        if ((part[0x2AC] & 2) != 0) {
            mat_vec(v, (float *)(part + 0x320), (float *)(def + 0x30));
            vec_scale(v, v, TIME_SCALE);
        } else {
            vec_scale(v, (float *)(def + 0x30), TIME_SCALE);
        }
        vec_add(vel, v);
    }
    if ((flags & 0x40) != 0) {
        if ((part[0x2AC] & 2) != 0)
            mat_vec(v, (float *)(part + 0x320), (float *)(def + 0x50));
        else
            for (i = 0; i < 4; i++)
                v[i] = ((float *)(def + 0x50))[i];
        for (i = 0; i < 4; i++)
            d[i] = v[i] - ((float *)(part + 0x2B0))[i];
        vec_scale(v, d, *(float *)(def + 4) * TIME_SCALE / len3(d));
        vec_add(vel, v);
    }
    if ((flags & 0x200) != 0)
        func_001C2AF0(part, def, 0x200);
    if ((flags & 0x800) != 0)
        func_001C2AF0(part, def, 0x800);
}
