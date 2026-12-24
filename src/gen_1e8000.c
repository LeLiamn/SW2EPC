/*
 * gen_1e8000.c - small functions between 0x001E8000 and 0x001F0000, generated from Ghidra
 * output (access widths from the disassembly) and kept only when their compiled size is within
 * 10 % of the original. Machine-like
 * (layout cleaned up; names and types still to be done by hand).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001EB970   /* the original callers here pass the object on in a0 */
void func_001EB970();
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

extern u8 g_0040CCA0[0x2C];
extern int g_0040CCB4[];   /* the second and third rows of g_0040CCA0 (5 ints each) */
extern int g_0040CCC8[];
extern u8 g_005BD738[];
extern u8 g_00693970[];
extern u8 g_00669D81[];
extern u8 g_00669F60[];
extern u8 g_00669F9C[];
extern int g_0045D400;   /* (small data) */
extern int g_0045D404;   /* (small data) */
extern int g_0045D408;   /* (small data) */


/* 0x001E97D0, 0x7C bytes, matching. */
void func_001E97D0(void)
{
    if (g_0045D400 != 0) {
        switch (g_0045D400) {
        case 3:
            func_001E9960();
            func_001EA650();
            break;
        case 1:
            func_001E9960();
            break;
        case 2:
            func_001EA650();
            break;
        }
    }
}

/* 0x001E9850, 0x84 bytes, matching. The movie subtitles at `frame` (30 per second), by the mode set when
 * the movie started (func_001E96F0; 0 = none, as for the opening movies). */
void func_001E9850(int frame)
{
    switch (g_0045D400) {
    case 3:
        func_001E9D30(frame);
        func_001EA230(frame);
        break;
    case 1:
        func_001E9D30(frame);
        break;
    case 2:
        func_001EA230(frame);
        break;
    case 0:
        break;
    }
}

/* The movie subtitles (0x00731390): two lines of 0x16 parts (0xC bytes: +0 the text, +4 the text
 * after a ':' (the speaker's words)), +0x210 / +0x214 the shown subtitle's first and last frames,
 * +0x230 the part counts of the two lines, +0x244 the subtitles shown, +0x248 the next frame pair
 * and +0x24C the next text in the subtitle file (g_0045D40C). Stored text addresses are PS2
 * addresses. */
extern u8 g_00731390[0x250];
extern int g_0045D40C;   /* (small data) the subtitle file */
#define SUB32(o) (*(u32 *)(g_00731390 + (o)))
#define SUB_TEXT(u, k) SUB32((u) * 0x108 + (k) * 0xC)
#define SUB_SAID(u, k) SUB32((u) * 0x108 + (k) * 0xC + 4)
#define SUB_COUNT(u) (g_00731390[0x230 + (u)])
#define SUB_GOES_ON(c) ((c) != '[' && (c) != ']' && (c) != 0 && (c) != '\n')

/* 0x001E9960, 0x20 bytes, matching. Frees the subtitle file. */
void func_001E9960(void)
{
    func_00102EC0((u8 *)PS2_PTR(g_0045D40C));
    g_0045D40C = 0;
}

/* 0x001E9980, 0x3A8 bytes, matching. Takes the next subtitle of the file: its frames, then its text cut
 * into lines ('\n') and parts ("[name:words]" pieces and plain text between them), skipping the
 * two-byte (Shift-JIS) characters and button icons (0xF0 xx). */
/* The state above as one object (the original reaches it as one). */
typedef struct {
    struct { u32 text, said, x; } part[2][22];
    u32 w210, w214;
    u8 pad218[0x18];
    u8 count[2];
    u8 pad232[0x12];
    u32 w244, w248, w24C;
} SubFile;
extern SubFile s_00731390;
#define SUB_ s_00731390
#define ST(u, k) SUB_.part[u][k].text
#define SS(u, k) SUB_.part[u][k].said
#define SC(u) SUB_.count[u]
#pragma push
#pragma opt_unroll_loops on
void func_001E9980(void)
{
    u8 c;
    int n;
    u8 *s;
    u8 *p;
    u32 *t;
    int i;
    int k;
    u8 u;
    u8 *f;
    u32 o;

    n = 1;
    o = SUB_.w248;
    f = (u8 *)PS2_PTR(g_0045D40C);
    t = (u32 *)(f + (o & ~3u));
    SUB_.w210 = t[0];
    SUB_.w214 = t[1];
    s = f + SUB_.w24C;
    SUB_.w248 = o + 8;
    for (p = s; *p != 0; p++)
        n++;
    SUB_.w24C += n;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 0x16; k++) {
            ST(i, k) = 0;
            SS(i, k) = 0;
        }
    }
    u = 0;
    SC(0) = 0;
    SC(1) = 0;
    if (*s != '[') {
        ST(0, 0) = PS2_ADDR(s);
        SC(0)++;
    }
    while (*s != 0) {
        c = *(volatile u8 *)s;               /* (read again by the original) */

        if ((!(c < 0x80) && c <= 0x9F) || (!(c < 0xE0) && c <= 0xEF) || (!(c < 0xFA) && c <= 0xFC)) {
            s += 2;
        } else if (c == 0xF0) {
            s += 2;
        } else if (c == '[') {
            *s++ = 0;
            ST(u, SC(u)) = PS2_ADDR(s);
        } else if (c == ':') {
            *s++ = 0;
            SS(u, SC(u)) = PS2_ADDR(s);
        } else if (c == ']') {
            *s++ = 0;
            SC(u)++;
            if (SUB_GOES_ON(*s)) {
                ST(u, SC(u)) = PS2_ADDR(s);
                SC(u)++;
            }
        } else if (c == '\n') {
            *s++ = 0;
            u++;
            if (SUB_GOES_ON(*s)) {
                ST(u, SC(u)) = PS2_ADDR(s);
                SC(u)++;
            }
        } else {
            s++;
        }
    }
    func_001EA090();
    SUB_.w244++;
}
#pragma pop

/* 0x001EA650, 0x2C bytes, matching. */
void func_001EA650(void)
{
    func_00102EC0((u8 *)PS2_PTR(g_0045D408));
    g_0045D408 = 0;
    func_00102EC0((u8 *)PS2_PTR(g_0045D404));
    g_0045D404 = 0;
}

/* 0x001EAC00, 0x84 bytes, matching. */
void func_001EAC00(int param_1, int param_2)
{
    int n;

    if ((*(u32 *)g_00669F60 & 0x14000008) == 0) {
        n = *(int *)PS2_PTR(param_1 + 0x68);
        if (n >= 8) {
            ((int *)PS2_PTR(param_1))[0x1A] = 0;
            if (func_001F0C50(param_2) != 0)
                func_001EA860((u8 *)PS2_PTR(param_1), n / 8, 0);
        }
    }
}

#pragma push
#pragma opt_common_subs off
/* 0x001EBA60, 0xD8 bytes, matching. */
void func_001EBA60(int param_1, int param_2)
{
    int iVar1;

    iVar1 = (int)param_1;
    if ((*(u32 *)PS2_PTR((iVar1 + 0x84)) & 0x10) != 0) {
#ifdef SW2E_PC
        func_001EB970((u8 *)PS2_PTR(param_1));
#else
        func_001EB970();   /* the object is still in a0 */
#endif
        *(u32 *)PS2_PTR((iVar1 + 0x84)) = *(u32 *)PS2_PTR((iVar1 + 0x84)) & 0xFFFFFFCF;
    }
    if ((*(u32 *)PS2_PTR((iVar1 + 0x84)) & 0x20) == 0) {
        func_001EB8C0((unsigned char *)PS2_PTR(param_1));
        func_001EB860((u8 *)PS2_PTR(param_1));
        *(u32 *)PS2_PTR((iVar1 + 0x84)) = *(u32 *)PS2_PTR((iVar1 + 0x84)) | 0x20;
    }
    if (param_2 != 0) {
        func_001EB630((unsigned char *)PS2_PTR(param_1));
    }
    if (*(u16 *)PS2_PTR((iVar1 + 0x46)) == *(u16 *)PS2_PTR((iVar1 + 0x48))) {
        *(u32 *)PS2_PTR((iVar1 + 0x84)) = *(u32 *)PS2_PTR((iVar1 + 0x84)) & 0xFFFFFFDF;
        if (*(u16 *)PS2_PTR((iVar1 + 0x40)) == *(u16 *)PS2_PTR((iVar1 + 0x44))
            && *(u8 *)PS2_PTR((iVar1 + 0x7A)) != 3)
            *(u32 *)PS2_PTR((iVar1 + 0x84)) = *(u32 *)PS2_PTR((iVar1 + 0x84)) | 0x10;
    }
}
#pragma pop

/* 0x001EBC20, 0x48 bytes, matching. */
void func_001EBC20(int param_1)
{
    if ((*(u32 *)g_00669F60 & 0x14000008) == 0) {
        func_001D4C00((u8 *)PS2_PTR(param_1));
        func_001EE3B0((unsigned char *)PS2_PTR(param_1));
    }
}

/* 0x001EBC70, 0x94 bytes, matching. */
void func_001EBC70(int param_1)
{
    int iVar1;
    int iVar3;
    int lVar2;

    iVar3 = (int)param_1;
    iVar1 = *(int *)PS2_PTR((iVar3 + 0x18));
    lVar2 = func_001F02F0((u8 *)PS2_PTR(param_1));
    if (lVar2 == 0) {
        if (iVar1 != 0) {
            func_001ED160(param_1, iVar1, 0);
            *(u32 *)PS2_PTR((iVar3 + 0x18)) = 0;
            *(u32 *)PS2_PTR((iVar3 + 0x84)) = *(u32 *)PS2_PTR((iVar3 + 0x84)) | 0x10;
        }
        *(u8 *)PS2_PTR((iVar3 + 0x7A)) = 0;
    }
    else if ((*(u32 *)PS2_PTR((iVar1 + 0x80)) & 0x20000) == 0) {
        *(u8 *)PS2_PTR((iVar3 + 0x7A)) = 1;
        func_001ED160(param_1, iVar1, 0);
    }
}

/* 0x001EBEE0, 0xD8 bytes, matching. */
void func_001EBEE0(int param_1, int param_2)
{
    int iVar3;
    u32 uVar1;

    iVar3 = (int)param_1;
    if ((*(u32 *)PS2_PTR((iVar3 + 0x84)) & 1) != 0 || func_001F02F0((u8 *)PS2_PTR(param_1)) == 0) {
        *(u8 *)PS2_PTR((iVar3 + 0x7A)) = 0;
        if ((*(int *)PS2_PTR((iVar3 + 0x18)) ? 1 : 0) != 0) {
            func_001ED160(param_1, *(int *)PS2_PTR((iVar3 + 0x18)), 0);
            *(u32 *)PS2_PTR((iVar3 + 0x18)) = 0;
            *(u32 *)PS2_PTR((iVar3 + 0x84)) = *(u32 *)PS2_PTR((iVar3 + 0x84)) | 0x10;
        }
        return;
    }
    else {
        uVar1 = *(u32 *)PS2_PTR((iVar3 + 0x18));
        if (func_001EF900((u8 *)PS2_PTR(param_1), (u8 *)PS2_PTR(uVar1)) != 0) {
            *(u8 *)PS2_PTR((iVar3 + 0x7A)) = 2;
            func_001ED160(param_1, uVar1, 1);
        }
        else {
            func_001EBB40(param_1, 0);
            func_001EBA60(param_1, param_2);
        }
    }
}

/* 0x001EC4E0, 0x44 bytes, matching. */
void func_001EC4E0(int param_1)
{
    int lVar1;

    lVar1 = func_001F03E0((u8 *)PS2_PTR(param_1));
    if ((lVar1 == 0) && ((*(u32 *)PS2_PTR(((int)param_1 + 0x80)) & 0x1800) == 0)) {
        func_001ED580((u8 *)PS2_PTR(param_1));
    }
}

/* 0x001ECB20, 0xE4 bytes, matching. */
int func_001ECB20(int param_1, int param_2)
{
    int r;
    u32 lv;
    int t;

    r = 2;
    if (param_2 != 0 && (*(u32 *)PS2_PTR((param_1 + 0x80)) & 0x400) != 0
        && (t = PS2_ADDR(func_0034A740((u8 *)PS2_PTR(param_1))), t != 0)) {
        lv = g_00669D81[0];
        if (func_0033B3B0((u8 **)PS2_PTR(t)) != 0)
            r += *(int *)(g_0040CCA0 + lv * 4);
        else if (func_0033B5E0((u8 **)PS2_PTR(t)) != 0)
            r += g_0040CCB4[lv];
        else if (func_0033B630((u8 **)PS2_PTR(t)) != 0)
            r += g_0040CCC8[lv];
    }
    return r;
}

/* 0x001ED160, 0xD8 bytes, matching. The five unit slots at +0x34 of base record i (q[13]). */
void func_001ED160(int param_1, int param_2, int param_3)
{
    u32 i;
    u8 *b;
    u32 k;
    u32 free;
    int *q;

    if ((*(u32 *)PS2_PTR((param_2 + 0x80)) & 0x1800) != 0 && *(u32 *)PS2_PTR((param_2 + 0x10)) < 0x47) {
        i = *(u32 *)PS2_PTR((param_2 + 0x10));
        b = g_00693970 + i * 0x68 + 0xE3E8;
        if (param_3 != 0) {
            free = 5;
            for (k = 0, q = (int *)b; k < 5; k++, q++) {
                if (q[13] == param_1)
                    return;
                if (q[13] == 0)
                    free = k;
            }
            if (free < 5)
                ((int *)(b + 0x34))[free] = param_1;
        } else {
            for (k = 0, q = (int *)b; k < 5; k++, q++) {
                if (q[13] == param_1) {
                    ((int *)(b + 0x34))[k] = 0;
                    return;
                }
            }
        }
    }
}

/* 0x001EE6B0, 0xA0 bytes, matching. */
void func_001EE6B0(int param_1, int param_2)
{
    int iVar2;
    int uVar1;
    u32 uVar3;

    iVar2 = (int)param_1;
    if ((u8)param_2 != *(u8 *)PS2_PTR((iVar2 + 0x78))) {
        uVar3 = *(u32 *)PS2_PTR((iVar2 + 0x80)) & 0x20000;
        if (uVar3 != 0) {
            func_001B9A40((u8 *)PS2_PTR(param_1));
        }
        func_001F1910((u8 *)PS2_PTR(param_1));
        *(u8 *)PS2_PTR((iVar2 + 0x78)) = param_2;
        if (*(int *)PS2_PTR((iVar2 + 4)) != 0) {
            *(u16 *)PS2_PTR((*(int *)PS2_PTR((iVar2 + 4)) + 8)) = (u8)(u16)param_2;
        }
        uVar1 = func_001F0570((u8)param_2);
        *(u8 *)PS2_PTR((iVar2 + 0x7F)) = uVar1;
        func_001F1A30((u8 *)PS2_PTR(param_1));
        if (uVar3 != 0) {
            func_001BAF20((u8 *)PS2_PTR(param_1));
        }
    }
}

extern int g_006AA5BC[];
extern int g_006AA5B0[];

/* 0x001EE750, 0x218 bytes, matching. */
void func_001EE750(int param_1, int param_2)
{
    int o;
    u32 busy;
    u32 f8;
    int *c;
    int n;
    int i;
    u8 *b;

    o = (int)param_1;
    if ((u8)param_2 != *(u8 *)PS2_PTR((o + 0x79))) {
        busy = *(u32 *)PS2_PTR((o + 0x80)) & 0x20000;
        if (busy != 0)
            func_001B9A40((u8 *)PS2_PTR(param_1));
        func_001F1910((u8 *)PS2_PTR(param_1));
        f8 = *(u32 *)PS2_PTR((o + 0x80)) & 8;
        if (f8 == 0 && (*(u32 *)PS2_PTR((o + 0x80)) & 0x200000) == 0) {
            c = g_006AA5BC + *(u8 *)PS2_PTR((o + 0x79));
            if (*c > 0)
                *c = *c - 1;
        }
        if (*(u8 *)PS2_PTR((o + 0x79)) == 0)
            *(u32 *)PS2_PTR((o + 0x84)) = *(u32 *)PS2_PTR((o + 0x84)) | 0x10000;
        *(u8 *)PS2_PTR((o + 0x79)) = param_2;
        if (*(int *)PS2_PTR((o + 4)) != 0 && (*(u32 *)PS2_PTR((o + 0x80)) & 0x800) != 0)
            *(char *)PS2_PTR((*(int *)PS2_PTR((o + 4)) + 0x16)) = param_2;
        if ((*(u32 *)PS2_PTR((o + 0x80)) & 0x400000) != 0)
            func_001EEB70(param_1);
        if ((*(int *)PS2_PTR((o + 0x18)) ? 1 : 0) != 0) {
            func_001ED160(param_1, *(int *)PS2_PTR((o + 0x18)), 0);
            *(u32 *)PS2_PTR((o + 0x18)) = 0;
            *(u32 *)PS2_PTR((o + 0x84)) = *(u32 *)PS2_PTR((o + 0x84)) | 0x10;
        }
        *(u32 *)PS2_PTR((o + 0x1C)) = 0;
        *(u32 *)PS2_PTR((o + 0x84)) = *(u32 *)PS2_PTR((o + 0x84)) | 0x10;
        *(u8 *)PS2_PTR((o + 0x7A)) = 0;
        if ((*(u32 *)PS2_PTR((o + 0x80)) & 0x1800) != 0 && *(u32 *)PS2_PTR((o + 0x10)) < 0x47) {
            i = *(u32 *)PS2_PTR((o + 0x10));
            b = g_00693970 + i * 0x68 + 0xE3E8;
            *(u32 *)(g_005BD738) = 1;
            *(u32 *)(b + 0x34) = 0;
            *(u32 *)(b + 0x38) = 0;
            *(u32 *)(b + 0x3C) = 0;
            *(u32 *)(b + 0x40) = 0;
            *(u32 *)(b + 0x44) = 0;
        }
        if (f8 == 0) {
            n = ++(g_006AA5B0 + 3)[(u8)param_2];
            if (g_006AA5B0[(u8)param_2] < n)
                g_006AA5B0[(u8)param_2] = n;
        }
        func_001F1A30((u8 *)PS2_PTR(param_1));
        if (busy != 0)
            func_001BAF20((u8 *)PS2_PTR(param_1));
    }
}

/* 0x001EEB70, 0x80 bytes, matching. */
void func_001EEB70(int param_1)
{
    int lVar1;

    if (((*(u32 *)PS2_PTR((param_1 + 0x80)) & 0x400000) != 0) &&
          (lVar1 = func_00215480(param_1 + 0x40), lVar1 != 0)) {
        if (!(((*(u32 *)PS2_PTR((param_1 + 0x80)) & 0x40002) == 0) && ((*(u32 *)PS2_PTR((param_1 + 0x84)) & 0x400) == 0))) {
            *(u8 *)PS2_PTR(((int)lVar1 + 1)) = 0xFF;
        } else {
            *(u8 *)PS2_PTR(((int)lVar1 + 1)) = *(u8 *)PS2_PTR((param_1 + 0x79));
        }
    }
}

/* 0x001EEBF0, 0x60 bytes, matching. */
void func_001EEBF0(int param_1)
{
    int iVar1;

    iVar1 = (int)param_1;
    *(u32 *)PS2_PTR((iVar1 + 0x80)) = *(u32 *)PS2_PTR((iVar1 + 0x80)) & 0xFFFBFFFF;
    *(u32 *)PS2_PTR((iVar1 + 0x6C)) = (*(u32 *)(g_00669F9C));
    func_001F1A30((u8 *)PS2_PTR(param_1));
    if ((*(u32 *)PS2_PTR((iVar1 + 0x80)) & 0x400000) != 0) {
        func_001EEB70(param_1);
    }
}

/* 0x001EEC50, 0x88 bytes, matching. */
void func_001EEC50(int param_1)
{
    int iVar1;

    iVar1 = (int)param_1;
    if ((*(u32 *)PS2_PTR((iVar1 + 0x80)) & 0x20000) != 0) {
        func_001B9A40((u8 *)PS2_PTR(param_1));
    }
    func_001F1910((u8 *)PS2_PTR(param_1));
    *(u32 *)PS2_PTR((iVar1 + 0x80)) = *(u32 *)PS2_PTR((iVar1 + 0x80)) | 0x40000;
    if ((*(int *)PS2_PTR((iVar1 + 0x18)) ? 1 : 0) != 0) {
        func_001ED160(param_1, *(int *)PS2_PTR((iVar1 + 0x18)), 0);
    }
    if ((*(u32 *)PS2_PTR((iVar1 + 0x80)) & 0x400000) != 0) {
        func_001EEB70(param_1);
    }
}

/* Clamps to 1..1000. */
#define LIMIT_1000(x) ((((x) > 1000 ? 1000 : (x)) > 1) ? ((x) > 1000 ? 1000 : (x)) : 1)

/* 0x001EECE0, 0x100 bytes, matching. */
void func_001EECE0(int param_1, int param_2)
{
    int v;
    short s;

    if ((*(u32 *)PS2_PTR((param_1 + 0x80)) & 0x20000) != 0) {
        func_001B9A40((u8 *)PS2_PTR(param_1));
    }
    v = *(short *)PS2_PTR((param_1 + 0x56)) + (*(short *)PS2_PTR((param_1 + 0x56)) * param_2) / 100;
    s = LIMIT_1000(v);
    *(short *)PS2_PTR((param_1 + 0x56)) = LIMIT_1000(s);
}

/* 0x001EEDE0, 0x100 bytes, matching. */
void func_001EEDE0(int param_1, int param_2)
{
    int v;
    short s;

    if ((*(u32 *)PS2_PTR((param_1 + 0x80)) & 0x20000) != 0) {
        func_001B9A40((u8 *)PS2_PTR(param_1));
    }
    v = *(short *)PS2_PTR((param_1 + 0x54)) + (*(short *)PS2_PTR((param_1 + 0x54)) * param_2) / 100;
    s = LIMIT_1000(v);
    *(short *)PS2_PTR((param_1 + 0x54)) = LIMIT_1000(s);
}
