/*
 * lib_vu0_pad_extra.c - libmc sceMcChdir, the unused libvu0 vector / matrix / clip helpers and
 * the libpad information calls that Ghidra did not mark as functions.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_VU0_PAD_EXTRA_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Other Sony library functions this code calls. */
int func_00127E00(int sema);                                /* SignalSema */
int func_00127E30(int sema);                                /* PollSema */
void func_00120928(char *to, const char *from);             /* strcpy */
void func_00120B78(char *to, const char *from, int n);      /* strncpy */
void func_0012B2F0(void *addr, int size);                   /* data cache write-back of a range */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param);   /* sceSifCallRpc */
void func_001421F8(char *to);                               /* libmc: copies the server's string, signals done */
u8 *func_00170FA0(int port, int slot, u8 *copy);            /* libpad: newest frame (copied when given) */
int func_00171A30(int port, int slot, int mask);            /* libpad: scePadSetButtonInfo */

/* our own functions, in address order */
int func_00142288(int port, int slot, const char *path, char *curdir);
void func_00142B80(float *v0, float m[4][4], const float *v1);
float func_00142C18(const float *v0, const float *v1);
void func_00142D38(float *v0, const float *v1, float q);
void func_00142D58(float *v0, const float *v1, float q);
void func_00142D78(float *v0, const float *v1, const float *v2, float t);
void func_00142DA0(float *v0, const float *v1, const float *v2);
void func_00142DB8(float *v0, const float *v1, const float *v2);
void func_00142DD0(float *v0, const float *v1, const float *v2);
void func_00142E40(float m0[4][4], float m1[4][4]);
void func_00142E68(int *v0, const float *v1);
void func_00142E78(int *v0, const float *v1);
void func_00142E88(float *v0, const int *v1);
void func_00142E98(float *v0, const int *v1);
void func_00143190(float *v0, const float *v1, float lo, float hi);
void func_00143498(float m[4][4], const float *l, int point, float a, float b, float c);
void func_00143628(int (*v0)[4], float m[4][4], const float (*v1)[4], int n, int mode);
void func_00143680(int *v0, float m[4][4], const float *v1, int mode);
void func_001436E8(float *v0, const float *v1, const float *v2, float t);
void func_00143718(float *v0, const float *v1, float s);
int func_00143730(const float *v);
int func_00143778(const float *v0, const float *v1, const float *v2);
int func_001437D8(const float *minv, const float *maxv, float ms[4][4], const float (*vm)[4], int n);
void func_00143868(void);
int func_001710F8(int port, int slot);
void func_00171240(int state, char *str);
void func_00171388(int state, char *str);
int func_001713C0(int port, int slot, int actno, int term);
int func_001714D8(int port, int slot, int listno, int offs);
int func_001715F0(int port, int slot, int term, int offs);
int func_00171980(int port, int slot);
int func_00171BB8(int port, int slot);

/* ---- libmc ---------------------------------------------------------------------------- */

#define MC_CLIENT ((void *)0x0056B500)
#define MC_BOUND (*(int *)0x0056B524)
/* Name command block (0x414 bytes): [0] port, [1] slot, [4] buffer, then the name. */
#define MC_NAME_CMD ((int *)0x0056B5B0)
#define MC_NAME ((char *)0x0056B5C4)
/* Where the server leaves the current directory string (read back uncached by func_001421F8). */
#define MC_WORK_STRING_BUF ((char *)0x0056BAC0)
#define MC_RESULT_BUF ((void *)0x0056CAC0)
#define MC_LAST_CMD (*(int *)0x00405370)
#define MC_LOCK (*(int *)0x00405374)

/* 0x00142288, 0x140 bytes. sceMcChdir: starts call 0x0C changing the directory to `path`; the
 * end callback copies the previous directory (left by the server in the work area) to
 * `curdir`. */
int func_00142288(int port, int slot, const char *path, char *curdir)
{
    if (MC_BOUND == 0)
        return -100;
    if (func_00127E30(MC_LOCK) < 0)
        return -200;
    if (path == 0 || *path == '\0') {
        func_00127E00(MC_LOCK);
        return -210;
    }
    MC_NAME_CMD[0] = port;
    MC_NAME_CMD[1] = slot;
    MC_NAME_CMD[4] = (int)MC_WORK_STRING_BUF;
    func_00120B78(MC_NAME, path, 0x3FF);
    MC_NAME[0x3FF] = 0;
    func_0012B2F0(MC_WORK_STRING_BUF, 0x400);
    if (func_0012BD28(MC_CLIENT, 0xC, 1, MC_NAME_CMD, 0x414, MC_RESULT_BUF, 4,
                      (void (*)(void *))func_001421F8, curdir) != 0) {
        func_00127E00(MC_LOCK);
        return -91;
    }
    MC_LAST_CMD = 0xC;
    return 0;
}

/* ---- libvu0 (row vectors, matrices as 4 rows of 4 floats); none is called by the game ------ */

/* 0x00142B80, 0x2C bytes. sceVu0ApplyMatrix: v0 = v1 transformed by m
 * (m[0] * v1.x + m[1] * v1.y + m[2] * v1.z + m[3] * v1.w). */
void func_00142B80(float *v0, float m[4][4], const float *v1)
{
    float x = v1[0], y = v1[1], z = v1[2], w = v1[3];
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = m[0][i] * x + m[1][i] * y + m[2][i] * z + m[3][i] * w;
}

/* 0x00142C18, 0x24 bytes. sceVu0InnerProduct: the dot product of the xyz parts. */
float func_00142C18(const float *v0, const float *v1)
{
    return v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2];
}

/* 0x00142D38, 0x20 bytes. sceVu0DivVector: v0 = v1 / q (all four components). */
void func_00142D38(float *v0, const float *v1, float q)
{
    float r = 1.0f / q;

    v0[0] = v1[0] * r;
    v0[1] = v1[1] * r;
    v0[2] = v1[2] * r;
    v0[3] = v1[3] * r;
}

/* 0x00142D58, 0x20 bytes. sceVu0DivVectorXYZ: v0 = v1 / q for xyz, w copied. */
void func_00142D58(float *v0, const float *v1, float q)
{
    float r = 1.0f / q;

    v0[0] = v1[0] * r;
    v0[1] = v1[1] * r;
    v0[2] = v1[2] * r;
    v0[3] = v1[3];
}

/* 0x00142D78, 0x28 bytes. sceVu0InterVector: v0 = v1 * t + v2 * (1 - t). */
void func_00142D78(float *v0, const float *v1, const float *v2, float t)
{
    float u = 1.0f - t;
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = v1[i] * t + v2[i] * u;
}

/* 0x00142DA0, 0x14 bytes. sceVu0AddVector: v0 = v1 + v2. */
void func_00142DA0(float *v0, const float *v1, const float *v2)
{
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = v1[i] + v2[i];
}

/* 0x00142DB8, 0x14 bytes. sceVu0SubVector: v0 = v1 - v2. */
void func_00142DB8(float *v0, const float *v1, const float *v2)
{
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = v1[i] - v2[i];
}

/* 0x00142DD0, 0x14 bytes. sceVu0MulVector: v0 = v1 * v2 (component by component). */
void func_00142DD0(float *v0, const float *v1, const float *v2)
{
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = v1[i] * v2[i];
}

/* 0x00142E40, 0x24 bytes. sceVu0CopyMatrix: copies the 64 bytes of a matrix. */
void func_00142E40(float m0[4][4], float m1[4][4])
{
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m0[i][k] = m1[i][k];
}

/* 0x00142E68, 0x10 bytes. sceVu0FTOI4Vector: v0 = v1 as 28.4 fixed point (truncated). */
void func_00142E68(int *v0, const float *v1)
{
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = (int)(v1[i] * 16.0f);
}

/* 0x00142E78, 0x10 bytes. sceVu0FTOI0Vector: v0 = v1 truncated to integers. */
void func_00142E78(int *v0, const float *v1)
{
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = (int)v1[i];
}

/* 0x00142E88, 0x10 bytes. sceVu0ITOF4Vector: v0 = v1 read as 28.4 fixed point. */
void func_00142E88(float *v0, const int *v1)
{
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = (float)v1[i] / 16.0f;
}

/* 0x00142E98, 0x10 bytes. sceVu0ITOF0Vector: v0 = v1 converted to floats. */
void func_00142E98(float *v0, const int *v1)
{
    int i;

    for (i = 0; i < 4; i++)
        v0[i] = (float)v1[i];
}

/* 0x00143190, 0x24 bytes. sceVu0ClampVector: each component of v1 kept within [lo, hi]
 * (max with lo first, then min with hi). */
void func_00143190(float *v0, const float *v1, float lo, float hi)
{
    int i;

    for (i = 0; i < 4; i++) {
        float x = v1[i] > lo ? v1[i] : lo;

        v0[i] = x < hi ? x : hi;
    }
}

/* 0x00143498, 0x190 bytes. Planar projection (shadow?) matrix for the plane of normal (a, b, c)
 * and the vector `l` (d = n . l): with `point` set, the rows are n x l products plus (1 - d)
 * on the diagonal, the w column = the normal and the last row = -l (w = -d); otherwise the same
 * products minus d on the diagonal, scaled by -1/d, with a zero w column. */
void func_00143498(float m[4][4], const float *l, int point, float a, float b, float c)
{
    float lx = l[0], ly = l[1], lz = l[2];
    float ax = a * lx, by = b * ly, cz = c * lz;
    float d = ax + by + cz;

    if (point != 0) {
        float e = 1.0f - d;

        m[0][0] = ax + e;
        m[0][1] = a * ly;
        m[0][2] = a * lz;
        m[0][3] = a;
        m[1][0] = b * lx;
        m[1][1] = by + e;
        m[1][2] = b * lz;
        m[1][3] = b;
        m[2][0] = c * lx;
        m[2][1] = c * ly;
        m[2][2] = cz + e;
        m[2][3] = c;
        m[3][0] = -lx;
        m[3][1] = -ly;
        m[3][2] = -lz;
        m[3][3] = e - 1.0f;
    } else {
        float k = -1.0f / d;

        m[0][0] = k * (ax - d);
        m[0][1] = k * (a * ly);
        m[0][2] = k * (a * lz);
        m[0][3] = 0.0f;
        m[1][0] = k * (b * lx);
        m[1][1] = k * (by - d);
        m[1][2] = k * (b * lz);
        m[1][3] = 0.0f;
        m[2][0] = k * (c * lx);
        m[2][1] = k * (c * ly);
        m[2][2] = k * (cz - d);
        m[2][3] = 0.0f;
        m[3][0] = k * -lx;
        m[3][1] = k * -ly;
        m[3][2] = k * -lz;
        m[3][3] = k * -d;
    }
}

/* Transformed, perspective-divided vertex as GS fixed point: x, y (and z, w unless `mode`) in
 * 28.4; with `mode` set z and w are plain integers. The divide leaves w undivided. */
static void rot_trans_pers(int *out, float m[4][4], const float *v, int mode)
{
    float p[4];
    float q;
    int i;

    for (i = 0; i < 4; i++)
        p[i] = m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i] * v[3];
    q = 1.0f / p[3];
    p[0] = p[0] * q;
    p[1] = p[1] * q;
    p[2] = p[2] * q;
    out[0] = (int)(p[0] * 16.0f);
    out[1] = (int)(p[1] * 16.0f);
    if (mode != 0) {
        out[2] = (int)p[2];
        out[3] = (int)p[3];
    } else {
        out[2] = (int)(p[2] * 16.0f);
        out[3] = (int)(p[3] * 16.0f);
    }
}

/* 0x00143628, 0x58 bytes. sceVu0RotTransPersN: rot_trans_pers on n vertices. */
void func_00143628(int (*v0)[4], float m[4][4], const float (*v1)[4], int n, int mode)
{
    do {
        rot_trans_pers(*v0, m, *v1, mode);
        v0++;
        v1++;
    } while (--n != 0);
}

/* 0x00143680, 0x44 bytes. sceVu0RotTransPers: rot_trans_pers on one vertex. */
void func_00143680(int *v0, float m[4][4], const float *v1, int mode)
{
    rot_trans_pers(v0, m, v1, mode);
}

/* 0x001436E8, 0x2C bytes. sceVu0InterVectorXYZ: v0 = v1 * t + v2 * (1 - t) for xyz, w taken
 * from v1. */
void func_001436E8(float *v0, const float *v1, const float *v2, float t)
{
    float u = 1.0f - t;

    v0[0] = v1[0] * t + v2[0] * u;
    v0[1] = v1[1] * t + v2[1] * u;
    v0[2] = v1[2] * t + v2[2] * u;
    v0[3] = v1[3];
}

/* 0x00143718, 0x18 bytes. sceVu0ScaleVectorXYZ: v0 = v1 * s for xyz, w copied. */
void func_00143718(float *v0, const float *v1, float s)
{
    v0[0] = v1[0] * s;
    v0[1] = v1[1] * s;
    v0[2] = v1[2] * s;
    v0[3] = v1[3];
}

/* The VU0 sticky status bits the clip tests read: 0x40 when a tested difference is zero, 0x80
 * when one is negative. */
static int clip_flags(float d)
{
    if (d < 0.0f)
        return 0x80;
    if (d == 0.0f)
        return 0x40;
    return 0;
}

/* Screen test of one vertex: x and y within (0, 4096), w above 0. */
static int clip_screen(const float *v)
{
    return clip_flags(v[0]) | clip_flags(v[1]) | clip_flags(v[3])
        | clip_flags(4096.0f - v[0]) | clip_flags(4096.0f - v[1]);
}

/* 0x00143730, 0x48 bytes. sceVu0ClipScreen: 0 when the vertex is strictly inside the screen
 * area (0 < x, y < 4096, w > 0), else the zero / sign sticky flags (0x40 / 0x80). */
int func_00143730(const float *v)
{
    return clip_screen(v);
}

/* 0x00143778, 0x60 bytes. sceVu0ClipScreen3: the same test on three vertices (flags of all). */
int func_00143778(const float *v0, const float *v1, const float *v2)
{
    return clip_screen(v0) | clip_screen(v1) | clip_screen(v2);
}

/* 0x001437D8, 0x8C bytes. sceVu0ClipAll: transforms the n vertices of `vm` by `ms`; answers 0
 * as soon as one lies strictly inside the box (minv.xy * w < x, y < maxv.xy * w,
 * minv.w < w < maxv.w), 1 when none does. */
int func_001437D8(const float *minv, const float *maxv, float ms[4][4], const float (*vm)[4], int n)
{
    do {
        const float *v = *vm;
        float p[4];
        int f;
        int i;

        for (i = 0; i < 4; i++)
            p[i] = ms[0][i] * v[0] + ms[1][i] * v[1] + ms[2][i] * v[2] + ms[3][i] * v[3];
        f = clip_flags(p[0] - minv[0] * p[3]) | clip_flags(p[1] - minv[1] * p[3])
            | clip_flags(p[3] - minv[3])
            | clip_flags(maxv[0] * p[3] - p[0]) | clip_flags(maxv[1] * p[3] - p[1])
            | clip_flags(maxv[3] - p[3]);
        vm++;
        if (f == 0)
            return 0;
    } while (--n != 0);
    return 1;
}

/* 0x00143868, 0x5C bytes. sceVpu0Reset?: resets VIF0 (MARK, ERR cleared, FBRST), resets VU0
 * (FBRST bit 1 of VU0's control register 28), then sends the two set-up quadwords at
 * 0x004053A0 through the VIF0 FIFO. */
void func_00143868(void)
{
    u32 fbrst;
    const u8 *q = (const u8 *)0x004053A0;

    *(volatile u32 *)0x10003830 = 0;    /* VIF0_MARK */
    *(volatile u32 *)0x10003820 = 0;    /* VIF0_ERR */
    *(volatile u32 *)0x10003810 = 1;    /* VIF0_FBRST: reset */
    __asm__ volatile("cfc2 %0, $vi28" : "=r"(fbrst));
    fbrst |= 2;
    __asm__ volatile("ctc2 %0, $vi28" : : "r"(fbrst));
    __asm__ volatile("sync");
    __asm__ volatile(
        "lq $8, 0(%0)\n"
        "sq $8, 0(%1)\n"
        "lq $8, 16(%0)\n"
        "sq $8, 0(%1)\n"
        :
        : "r"(q), "r"(0x10004000)
        : "$8", "memory");
}

/* ---- libpad -------------------------------------------------------------------------------- */

#define PAD_OPEN(p, s) (*(int *)(0x00574B20 + (p) * 0x70 + (s) * 0x1C))   /* slot opened? */
#define PAD_STATE_NAMES ((const char **)0x004066A0)   /* 8 state names */
#define PAD_REQ_NAMES ((const char **)0x004066C0)     /* 4 request state names */
#define PAD_EMPTY_STRING ((const char *)0x00424CC0)

/* 0x001710F8, 0x58 bytes. scePadGetFrameCount: the newest frame's counter (+0x58); 0 when the
 * slot is closed. */
int func_001710F8(int port, int slot)
{
    if (PAD_OPEN(port, slot) == 0)
        return 0;
    return *(int *)(func_00170FA0(port, slot, 0) + 0x58);
}

/* 0x00171240, 0x34 bytes. scePadStateIntToStr: the name of pad state `state` (0-7) into `str`;
 * other values give an empty string. */
void func_00171240(int state, char *str)
{
    if ((u32)state < 8) {
        func_00120928(str, PAD_STATE_NAMES[state]);
        return;
    }
    str[0] = PAD_EMPTY_STRING[0];
}

/* 0x00171388, 0x34 bytes. scePadReqIntToStr: the name of request state `state` (0-3) into
 * `str`; other values give an empty string. */
void func_00171388(int state, char *str)
{
    if ((u32)state < 4) {
        func_00120928(str, PAD_REQ_NAMES[state]);
        return;
    }
    str[0] = PAD_EMPTY_STRING[0];
}

/* 0x001713C0, 0x118 bytes. scePadInfoAct: actuator information of a stable controller with
 * extended modes: `actno` -1 = the actuator count (byte 0x6A), else byte `term` - 1 (term 1-4)
 * of actuator `actno`'s 4-byte entry at 0x30; 0 otherwise. */
int func_001713C0(int port, int slot, int actno, int term)
{
    u8 f[0x80];
    int n;

    if (PAD_OPEN(port, slot) == 0)
        return 0;
    func_00170FA0(port, slot, f);
    if (f[0x72] != 1)
        return 0;
    if (f[0x64] < 2)
        return 0;
    n = f[0x6A];
    if (actno >= n)
        return 0;
    if (actno == -1)
        return n;
    switch (term) {
    case 1:
        return f[0x30 + actno * 4];
    case 2:
        return f[0x31 + actno * 4];
    case 3:
        return f[0x32 + actno * 4];
    case 4:
        return f[0x33 + actno * 4];
    }
    return 0;
}

/* 0x001714D8, 0x114 bytes. scePadInfoComb: actuator combination information: `listno` -1 =
 * the list count (byte 0x6B), else byte `offs` + 1 (offs -1..2) of list `listno`'s 4-byte entry
 * at 0x40; 0 otherwise. */
int func_001714D8(int port, int slot, int listno, int offs)
{
    u8 f[0x80];

    if (PAD_OPEN(port, slot) == 0)
        return 0;
    func_00170FA0(port, slot, f);
    if (f[0x72] != 1)
        return 0;
    if (f[0x64] < 2)
        return 0;
    if (listno == -1)
        return f[0x6B];
    if (listno >= f[0x6B])
        return 0;
    switch (offs) {
    case -1:
        return f[0x40 + listno * 4];
    case 0:
        return f[0x41 + listno * 4];
    case 1:
        return f[0x42 + listno * 4];
    case 2:
        return f[0x43 + listno * 4];
    }
    return 0;
}

/* 0x001715F0, 0x134 bytes. scePadInfoMode: mode information of a stable controller whose
 * request is not busy: term 1 = the current ID (high nibble of byte 0x65, 0 for 0xF3), 2 = the
 * current mode's ID (u16 entry of the table at 0x50 picked by byte 0x69), 3 = the current
 * mode index (byte 0x69), 4 = the mode count (byte 0x68) for offs -1 or mode entry `offs`; terms
 * 2-4 need extended modes (byte 0x64 not 1). 0 otherwise. */
int func_001715F0(int port, int slot, int term, int offs)
{
    u8 f[0x80];

    if (PAD_OPEN(port, slot) == 0)
        return 0;
    func_00170FA0(port, slot, f);
    if (f[0x72] != 1)
        return 0;
    if (f[0x71] == 2)
        return 0;
    switch (term) {
    case 1:
        if (f[0x65] == 0xF3)
            return 0;
        return f[0x65] >> 4;
    case 2:
        if (f[0x64] == 1)
            return 0;
        return *(u16 *)(f + 0x50 + f[0x69] * 2);
    case 3:
        if (f[0x64] == 1)
            return 0;
        return f[0x69];
    case 4:
        if (f[0x64] == 1)
            return 0;
        if (offs == -1)
            return f[0x68];
        if (offs >= f[0x68])
            return 0;
        return *(u16 *)(f + 0x50 + offs * 2);
    }
    return 0;
}

/* 0x00171980, 0xB0 bytes. scePadGetButtonMask?: the 32-bit button mask (bytes 0x79-0x7C, little
 * endian) of a stable controller with extended modes (byte 0x64 >= 2) and byte 0x66 >= 2; 0
 * otherwise. */
int func_00171980(int port, int slot)
{
    u8 f[0x80];

    if (PAD_OPEN(port, slot) == 0)
        return 0;
    func_00170FA0(port, slot, f);
    if (f[0x72] != 1)
        return 0;
    if (f[0x64] < 2)
        return 0;
    if (f[0x66] < 2)
        return 0;
    return (int)(f[0x79] + (f[0x7A] << 8) + (f[0x7B] << 16) + ((u32)f[0x7C] << 24));
}

/* 0x00171BB8, 0x54 bytes. scePadExitPressMode: button info 0 (no pressure-sensitive buttons) on
 * an opened slot; 0 if the slot is not open. */
int func_00171BB8(int port, int slot)
{
    if (PAD_OPEN(port, slot) == 0)
        return 0;
    return func_00171A30(port, slot, 0);
}

#endif /* SW2E_PC */
