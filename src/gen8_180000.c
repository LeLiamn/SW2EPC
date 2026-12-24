/*
 * gen8_180000.c - small functions between 0x00180000 and 0x003F9680, generated from Ghidra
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

extern u8 g_0073DA20[];   /* the players' 0x290-byte blocks */
extern u8 g_007B9E74[0x18];
extern u8 g_007B9E84[0x18];
#include "sw2e_mem.h"
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003E17B0
#define SW2E_OWN_PROTO_func_003821E0   /* the original callers here pass the list as a pointer */
#define SW2E_OWN_PROTO_func_002F8E50   /* the original callers here use its result unmasked */
int func_002F8E50(int entry);
#define SW2E_OWN_PROTO_func_003EA880   /* the original callers here pass the table as a pointer */
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
int func_003E17B0(void);
void func_003821E0(int, int, int, int, void *, int);
void func_003EA880(int, int, int *, int, int, u8 *, int);
#endif

#define true 1
#define false 0

extern u8 g_0043C120[0x400];
extern u8 g_0043C55C[];
extern u8 g_0043C7DC[];
extern u8 g_00440DA0[0xE4];
extern u8 g_00440FB0[0x1F4];
extern u8 g_004412F0[];
extern u8 g_004415A0[];
extern u8 g_0050074C[0x1A];
extern u8 g_00500764[];
extern u8 g_00500765[];
extern u8 g_005BA6A0[];
extern u8 g_00669DB8[];
extern u8 g_00669F60[0x3C];
extern u8 g_00669F70[0x30];
extern u8 g_00669F9C[];
extern u8 g_0068F0F0[];
extern u8 g_00693970[0x10];
extern u8 g_006939DC[];
extern u8 g_006939F0[];
extern u8 g_006A3A40[];
extern float g_00799414[];                /* per position kind, 0x10 bytes: a float offset */
extern u8 g_00669D60[];                  /* the settings (per player 0x48 bytes from +0x88) */
extern u8 g_006A3A44[];
extern u8 g_006A3AA8[];
extern u8 g_006A3AAB[];
extern u8 g_006A3AAD[];
extern u8 g_006A3AB0[];
extern u8 g_006A3AB2[];
extern u8 g_006A3AB4[];
extern u8 g_006A3AB6[];
extern u8 g_006A3AB8[];
extern u8 g_006A3ADC[];
extern u8 g_006A3ADD[];
extern u8 g_006A3ADE[];
extern u8 g_006A3ADF[];
extern u8 g_006A3AE0[];
extern u8 g_006A3AE4[];
extern u8 g_006A3AE8[];
extern u8 g_006A3AEC[];
extern u8 g_006AA574[];
extern u8 g_006AA57C[];
extern u8 g_00730DE0[];
extern u8 g_00730DFC[];
extern u8 g_00730E04[];
extern u8 g_00730E14[];
extern u8 g_00732220[0x10];
extern u8 g_007325FC[];
extern u8 g_00732604[];
extern u8 g_00732608[];
extern u8 g_0073260D[];
extern u8 g_0073260E[];
extern u8 g_0073DCA1[];
extern u8 g_0076F3AC[0x2C];
extern u8 g_0076F634[];
extern u8 g_0076F650[];
extern u8 g_0076F6FA[];
extern u8 g_00772674[];
extern u8 g_0077A72C[];
extern u8 g_0077A730[];
extern u8 g_0077A734[];
extern u8 g_0077A738[];
extern u8 g_0077BEF4[];
extern u8 g_0077CFA0[];
extern u8 g_0077CFA4[];
extern u8 g_0078E024[];
extern u8 g_0078E028[];
extern u8 g_0078E02C[];
extern u8 g_0078E030[];
extern u8 g_0078E034[];
extern u8 g_0078E03C[];
extern u8 g_007B9620[0x10];
extern u8 g_007B9624[];
extern u8 g_007B9E70[0xC8];
extern u8 g_007BA83D[];
extern u8 g_007BAE70[];
extern u8 g_007BAEAC[];
extern u8 g_007BC2A0[0x10];
extern u8 g_007BC2B0[0x10];
extern int g_0045CFEC;   /* (small data) */
extern int g_0045D2C0;   /* (small data) */
extern int g_0045D3E0;   /* (small data) */
extern int g_0045D574;   /* (small data) */
extern int g_0045D578;   /* (small data) */
extern int g_0045D80C;   /* (small data) */
extern int g_0045D810;   /* (small data) */
#ifdef SW2E_PC
extern int g_700000C0;   /* (small data) */
#else
#define g_700000C0 (*(int *)0x700000C0)   /* (small data) */
#endif
#ifdef SW2E_PC
extern int g_700000C4;   /* (small data) */
#else
#define g_700000C4 (*(int *)0x700000C4)   /* (small data) */
#endif
#ifdef SW2E_PC
extern int g_700000C8;   /* (small data) */
#else
#define g_700000C8 (*(int *)0x700000C8)   /* (small data) */
#endif
#ifdef SW2E_PC
extern int g_700000CC;   /* (small data) */
#else
#define g_700000CC (*(int *)0x700000CC)   /* (small data) */
#endif
#ifdef SW2E_PC
extern int g_70000154;   /* (small data) */
#else
#define g_70000154 (*(int *)0x70000154)   /* (small data) */
#endif
#ifdef SW2E_PC
extern u32 g_7000015C;   /* (scratchpad) */
#else
#define g_7000015C (*(u32 *)0x7000015C)   /* (scratchpad) */
#endif
#ifdef SW2E_PC
extern int g_70000164;   /* (small data) */
#else
#define g_70000164 (*(int *)0x70000164)   /* (small data) */
#endif
#ifdef SW2E_PC
extern int g_700001D0;   /* (small data) */
#else
#define g_700001D0 (*(int *)0x700001D0)   /* (small data) */
#endif
#ifdef SW2E_PC
extern int g_700001D4;   /* (small data) */
#else
#define g_700001D4 (*(int *)0x700001D4)   /* (small data) */
#endif
#ifdef SW2E_PC
extern int g_70000D60;   /* (small data) */
#else
#define g_70000D60 (*(int *)0x70000D60)   /* (small data) */
#endif

int func_001204B0();
void *func_0014F810();

/* 0x00180BF0, 0x11C bytes, matching. Per-frame update of every officer on the field (flag 1, none of
 * 0x8C40002): func_001809C0, func_001806C0, then its mini-map icon (func_0017EAE0) unless
 * flag 0x8000 of +0x84. */
void func_00180BF0(void)
{
    int ok;
    u32 k, f;
    u8 *o;
    int n;
    u32 two;
    int any;

    two = *(u32 *)g_00669F60 & 2;
    if ((*(u32 *)(func_0035DCD0(0) + 0x80) & 0x4000000) ||
        (two != 0 && (*(u32 *)(func_0035DCD0(1) + 0x80) & 0x4000000)))
        any = 1;
    else
        any = 0;
    n = 0;
    for (o = g_00693970, k = 0; k < 0x1AD; k++, o += 0x88) {
        f = *(u32 *)(o + 0x80);
        ok = 0;
        if (f & 1)
            if ((f & 0x8C40002) ? 0 : 1)
                ok = 1;
        if (ok) {
            func_001809C0(o);
            func_001806C0(o);
            if ((*(u32 *)(o + 0x84) & 0x8000) == 0)
                func_0017EAE0(o, &n, two, any);
        }
    }
}

#pragma push
#pragma opt_strength_reduction off
/* 0x00184410, 0x13C bytes, matching. */
void func_00184410(void)
{
    int n;
    int i;
    u32 two;
    int kind;

    two = *(u32 *)g_00669F60 & 2;
    if (two != 0)
        n = 2;
    else
        n = 1;
    func_00279240();
    for (i = 0; i < n; i++) {
        func_00279380(((u8 *)PS2_PTR(*(int *)(func_0035DCD0(i) + 8)))[6], i);
        kind = ((u8 *)PS2_PTR(*(u32 *)g_005BA6A0 + (i + 0x24E) * 0x2C))[9];
        func_002795A0(kind);
        if (kind >= 0x85 && kind < 0x8D)
            func_002795A0(func_0016CBD0(kind));
    }
    func_002796A0(two);
    for (i = 0; i < n; i++)
        func_001BB4F0(func_0035DCD0(i), g_00693970 + 0x100C0 + i * 0xC0);
}
#pragma pop

/* 0x00184550, 0x428 bytes. */
void func_00184550(void)
{
    int bVar1;
    int bVar2;
    int iVar12;
    int iVar13;
    int iVar15;
    u8 * iVar3;
    long long lVar10;
    long long lVar11;
    long long lVar4;
    long long lVar8;
    int sVar7;
    int sVar9;
    u32 uVar14;
    unsigned long long uVar5;
    int uVar6;

    uVar14 = *(u32 *)g_00669F60 & 2;
    if (uVar14 == 0) {
        iVar13 = 1;
    }
    else {
        iVar13 = 2;
    }
    if ((*(u32 *)g_00669F60 & 4) == 0) {
        if ((*(u32 *)g_00669F60 & 8) == 0) {
            bVar1 = true;
        }
        else {
            bVar1 = false;
        }
    }
    else {
        bVar1 = *(u32 *)(g_00669F60 + 0x38) % 5 == 0;
    }
    lVar4 = func_0036D310();
    iVar15 = 0;
    if (iVar13 != 0) {
        do {
            iVar12 = *(u32 *)g_005BA6A0 + (iVar15 + 0x24E) * 0x2C;
            iVar3 = func_0035DCD0(iVar15);
            lVar11 = (long long)*(short *)((u8 *)PS2_PTR(iVar12) + 0xC);
            if (lVar11 < 0x3E9) {
                lVar10 = lVar11;
            }
            else {
                lVar10 = 1000;
            }
            if (lVar10 < 1) {
                uVar6 = 0;
                lVar10 = 0;
            }
            else {
                if (lVar11 < 0x3E9) {
                    lVar10 = lVar11;
                }
                else {
                    lVar10 = 1000;
                }
                uVar6 = (u16)lVar10;
                lVar10 = lVar10 << 0x30;
            }
            lVar10 = lVar10 >> 0x30;
            *(u16 *)(iVar3 + 0x4C) = uVar6;
            if (lVar10 < lVar11) {
                lVar8 = lVar10;
            }
            else {
                lVar8 = lVar11;
            }
            if ((short)lVar8 < 1) {
                uVar6 = 0;
            }
            else {
                lVar8 = lVar11;
                if (lVar10 < lVar11) {
                    lVar8 = lVar10;
                }
                uVar6 = (u16)lVar8;
            }
            *(u16 *)(iVar3 + 0x4E) = uVar6;
            if (lVar11 < 0x2711) {
                lVar10 = lVar11;
            }
            else {
                lVar10 = 10000;
            }
            if (lVar10 < 1) {
                uVar6 = 0;
                lVar10 = 0;
            }
            else {
                if (lVar11 < 0x2711) {
                    lVar10 = lVar11;
                }
                else {
                    lVar10 = 10000;
                }
                uVar6 = (u16)lVar10;
                lVar10 = lVar10 << 0x30;
            }
            lVar10 = lVar10 >> 0x30;
            *(u16 *)(iVar3 + 0x50) = uVar6;
            if (lVar10 < lVar11) {
                lVar8 = lVar10;
            }
            else {
                lVar8 = lVar11;
            }
            if ((short)lVar8 < 1) {
                uVar6 = 0;
            }
            else {
                if (lVar10 < lVar11) {
                    lVar11 = lVar10;
                }
                uVar6 = (u16)lVar11;
            }
            *(u16 *)(iVar3 + 0x52) = uVar6;
            sVar9 = *(short *)((u8 *)PS2_PTR(iVar12) + 0x10);
            sVar7 = sVar9;
            if (1000 < sVar9) {
                sVar7 = 1000;
            }
            if (sVar7 < 2) {
                *(u16 *)(iVar3 + 0x54) = 1;
            }
            else {
                if (1000 < sVar9) {
                    sVar9 = 1000;
                }
                *(short *)(iVar3 + 0x54) = sVar9;
            }
            sVar9 = *(short *)((u8 *)PS2_PTR(iVar12) + 0x12);
            sVar7 = sVar9;
            if (1000 < sVar9) {
                sVar7 = 1000;
            }
            if (sVar7 < 2) {
                *(u16 *)(iVar3 + 0x56) = 1;
            }
            else {
                if (1000 < sVar9) {
                    sVar9 = 1000;
                }
                *(short *)(iVar3 + 0x56) = sVar9;
            }
            if ((lVar4 == 0) && (bVar2 = func_003DD680(iVar15), bVar2 < 4)) {
                *(u32 *)((u8 *)PS2_PTR(iVar12) + 0x28) = *(u32 *)((u8 *)PS2_PTR(iVar12) + 0x28) | 0x80000000;
                *(u8 *)((u8 *)PS2_PTR(iVar12) + 8) = bVar2 + 0x10;
                *(u32 *)((u8 *)PS2_PTR(iVar12) + 0x28) = *(u32 *)((u8 *)PS2_PTR(iVar12) + 0x28) & 0x7FFFFFFF;
                *(u32 *)(iVar3 + 0x80) = *(u32 *)(iVar3 + 0x80) | 0x80000;
            }
            iVar15 = iVar15 + 1;
        } while (iVar15 < iVar13);
    }
    if (bVar1) {
        func_00279240();
        iVar15 = 0;
        if (iVar13 != 0) {
            do {
                iVar3 = func_0035DCD0(iVar15);
                func_00279380(*(u8 *)PS2_PTR((*(int *)(iVar3 + 8) + 6)), iVar15);
                bVar2 = *(u8 *)PS2_PTR((*(u32 *)g_005BA6A0 + (iVar15 + 0x24E) * 0x2C + 9));
                func_002795A0(bVar2);
                if ((0x84 < bVar2) && (bVar2 < 0x8D)) {
                    uVar5 = func_0016CBD0(bVar2);
                    func_002795A0(uVar5);
                }
                iVar15 = iVar15 + 1;
            } while (iVar15 < iVar13);
        }
        func_002796A0(uVar14);
    }
    iVar15 = 0;
    if (iVar13 != 0) {
        do {
            uVar5 = PS2_ADDR(func_0035DCD0(iVar15));
            func_001BB4F0((u8 *)PS2_PTR(uVar5), (u8 *)PS2_PTR(iVar15 * 0xC0 + 0x6A3A30));
            iVar15 = iVar15 + 1;
        } while (iVar15 < iVar13);
    }
}

/* 0x001D1360, 0x148 bytes, matching. Battle officer of unit `param_1`: a roll against (its record's +0x7C / 30 + func_002F41E0(the player's +0x88) / 49) / 3 calls func_001EE570. */
void func_001D1360(u8 *param_1, u8 *param_2)
{
    u8 *b = g_00693970 + 0x100C0 + *(short *)(param_1 + 0x178) * 0xC0;
    int o = *(int *)(b + 0x10);
    u32 v, w;
    int lim;

    if (o == 0)
        return;
    v = ((u8 *)PS2_PTR(o))[0x7C];
    if ((*(u32 *)(b + 0xB8) & 0x180) != 0)
        return;
    if (v == 0)
        return;
    w = (u8)func_002F41E0(*(u32 *)(g_00669D60 + 0x88 + param_2[0x14E] * 0x48));
    lim = (int)(((float)(int)v / 30.0f + (float)(int)w / 49.0f) / 3.0f);
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    if ((g_7000015C >> 0x10 & 0xFFFF) % 100 < (u32)lim && (*(u32 *)(b + 0xB8) & 0x180) != 0)
        func_001EE570(o);
}

/* 0x001D1A40, 0x110 bytes, matching. */
void func_001D1A40(u8 *param_1)
{
    u8 *b, *h;
    u32 f;
    int w;

    if (param_1[0x14E] < 2)
        return;
    b = g_00693970 + 0x100C0 + *(short *)(param_1 + 0x178) * 0xC0;
    h = b + 0x80;
    *(u32 *)(b + 0xBC) &= 0xFFF8003F;
    b[0x7D] = 2;
    *(short *)(h + 8) = *(short *)(h + 6);
    func_00204B60(b, 0x20004);
    f = *(u32 *)(b + 0xBC) & 0xFFF8003F;
    *(u32 *)(b + 0xBC) = f;
    *(u32 *)(b + 0xBC) = f | 0x100;
    if (*(u16 *)(h + 8) == 0) {
        *(u16 *)(b + 0x78) = 0;
        return;
    }
    w = (u16)((int)(*(u16 *)(h + 8) * 0x32) / 0x3C);
    if (w <= 0)
        w = 1;
    *(u16 *)(b + 0x78) = w;
}

/* An event file set (0x00730DE0, 0x38 bytes each; the fields hold PS2 addresses). */
typedef struct {
    ps2ptr entries;          /* +0x00 one word per id, 0 = none */
    u8 pad04[0x18];
    ps2ptr kinds;            /* +0x1C one byte per id */
    u8 pad20[4];
    ps2ptr flags;            /* +0x24 one word per id */
    ps2ptr parts[3];         /* +0x28 per kind: the part tables (count, address) of each id */
    int count;               /* +0x34 */
} EventSet;
typedef struct {
    u32 count;
    ps2ptr part;             /* 0x10-byte parts */
} EventParts;

static inline int event_has(EventSet *s, u16 id)
{
    if (id < s->count)
        return ((int *)PS2_PTR(s->entries))[id] != 0;
    return 0;
}

static inline u32 event_flag2(EventSet *s, u16 id)
{
    return ((u32 *)PS2_PTR(s->flags))[id] & 2;
}

/* Whether entry `id` is there and has a part `part`. */
static inline int event_has_part(EventSet *s, u16 id, u16 part)
{
    EventParts *e;
    int ok;

    if (id < s->count)
        ok = ((int *)PS2_PTR(s->entries))[id] != 0;
    else
        ok = 0;
    if (ok) {
        e = &((EventParts *)PS2_PTR(s->parts[((u8 *)PS2_PTR(s->kinds))[id]]))[id];
        if (part < e->count)
            return *(int *)((u8 *)PS2_PTR(e->part) + part * 0x10) != 0;
    }
    return 0;
}

static inline u8 *event_part(EventSet *s, u16 id, u16 part)
{
    return (u8 *)PS2_PTR(((EventParts *)PS2_PTR(s->parts[((u8 *)PS2_PTR(s->kinds))[id]]))[id].part) + part * 0x10;
}

/* 0x001DF470, 0x164 bytes, matching. In the current event file set, restarts part `part` of entry `id`
 * (flag 2) with value `v` when it is active (+0xC). */
static void func_001DF470(int id, int v, int part)
{
    EventSet *s = &((EventSet *)g_00730DE0)[g_0045D3E0];
    u8 *p;

    if (!(event_has(s, id) ? event_flag2(s, id) : 0) || !event_has_part(s, id, part))
        return;
    p = event_part(s, id, part);
    if (p[0xC] != 0) {
        *(int *)(p + 8) = 0;
        *(int *)(p + 4) = v;
    }
}

extern u8 g_005B5084[];
extern u8 g_005B5088[];
extern u8 g_005B5094[];
extern u8 g_005B5098[];
extern u8 g_00730A20[];
/* Reads the event command's next argument into `out`. */
#ifdef SW2E_PC
#define EV_NEXT(f) ({ u8 *q_ = PS2_LOADP(u8 *, (f)); PS2_STOREP(u8 *, (f), q_ + 1); *q_; })
#else
#define EV_NEXT(f) (*(PS2_LOADP(u8 *, (f)))++)
#endif
#define EV_ARG(p, out) do {                                             \
    u8 *t_ = PS2_LOADP(u8 *, (p) + 0x10), *s_;                          \
    PS2_STOREP(u8 *, (p) + 0x10, t_ + 1);                               \
    s_ = PS2_LOADP(u8 *, (p) + 0x14);                                   \
    PS2_STOREP(u8 *, (p) + 0x14, s_ + 1);                               \
    *(u32 *)((p) + 0xC) = func_001D6BD0((unsigned int *)(out), (unsigned int *)PS2_PTR(*(u32 *)((p) + 0xC)), *t_, *s_); \
} while (0)

/* 0x001DF5E0, 0x2AC bytes, matching. Event command: gives actor `who` (and the actors grouped with it) the
 * motion record `n` of weapon kind `kind`, second table when `other` is set. */
void func_001DF5E0(u8 *p)
{
    u16 who, other, how, kind, n;
    int motion;
    int i, v, on;

    motion = 0;
    EV_ARG(p, &who);
    EV_ARG(p, &how);
    EV_ARG(p, &other);
    EV_ARG(p, &kind);
    EV_ARG(p, &n);
    if (other != 0) {
        int k = kind, m = n;

        if (m < *(u32 *)(g_005B5094 + k * 0xD0))
            motion = *(int *)(g_005B5098 + k * 0xD0) + m * 0x20;
    } else {
        int k = kind, m = n;

        if (m < *(u32 *)(g_005B5084 + k * 0xD0))
            motion = *(int *)(g_005B5088 + k * 0xD0) + m * 0x20;
    }
    func_001DF470(who, motion, how);
    if ((1 << who & *(int *)(g_00730A20 + g_0045D3E0 * 0x174 + 0x68)) != 0) {
        for (i = 0; i < 4; i++) {
            u8 *ev = g_00730DE0 + g_0045D3E0 * 0x38;

            v = *(u16 *)PS2_PTR(*(int *)(ev + 0x30) + who * 8 + i * 2);
            on = v < *(int *)(ev + 0x34) ? *(int *)PS2_PTR(*(int *)ev + v * 4) != 0 : 0;
            if (on)
                func_001DF470(v, motion, how);
        }
    }
}

/* The optional condition of an event command (version 3 on): a word of the event's flags tested by
 * mask (+0x50 0) or by value (1). */
static inline int ev_test(u8 *p)
{
    int off;
    u32 *w;

    EV_ARG(p, &off);
    w = (u32 *)PS2_PTR(*(int *)(p + 4) + off);
    if (p[0x50] == 0)
        return *w & *(u32 *)(p + 0x18);
    if (p[0x50] == 1)
        return *w == *(u32 *)(p + 0x18);
    return 0;
}

/* 0x001DF890, 0x124 bytes, matching. Event command: restarts part `how` of actor `who` with value 0. */
void func_001DF890(u8 *p)
{
    u16 who, how;

    EV_ARG(p, &who);
    EV_ARG(p, &how);
    if (*(u8 *)PS2_PTR(*(int *)(p + 8) + 6) > 2 && ev_test(p) == 0)
        return;
    func_001DF470(who, 0, how);
}

#pragma push
#pragma opt_common_subs off
/* 0x001E1860, 0xA0 bytes, matching. Entry `k` of the current list record (0x730DE0 + g_0045D3E0 * 0x38:
 * +0 values, +0x24 flags, +0x34 count) when it is set and has flag 2; else 0. */
int func_001E1860(int param_1)
{
    u8 *r = g_00730DE0 + g_0045D3E0 * 0x38;
    int ok, k;
    u32 f;

    k = (u16)param_1;
    if (k < *(int *)(r + 0x34))
        ok = *(int *)PS2_PTR(*(int *)r + k * 4) != 0;
    else
        ok = 0;
    if (ok)
        f = *(u32 *)PS2_PTR(*(int *)(r + 0x24) + (u16)param_1 * 4) & 2;
    else
        f = 0;
    if (f)
        return *(int *)PS2_PTR(*(int *)r + (u16)param_1 * 4);
    return 0;
}
#pragma pop

#ifdef SW2E_PC
typedef struct { u32 w[4]; } Q16_2015A0;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16_2015A0;   /* a quadword (lq/sq copies) */
#endif

/* 0x002015A0, 0x1DC bytes. Soldier `u` with no attack wait (+0x78) ends its attack: unless the
 * enemy side's (+0xB8 bit 0x20) officer is out (bit 2), the officer may shout (8-0xC at random,
 * none below a quarter of its life, 50 at most); then the attack bits are cleared and its unit's
 * aim (+0x13C, +0x1D0) reset. */
void func_002015A0(u8 *u)
{
    u8 *r;
    u8 *o;
    short *l;
    int m;
    int k;

    if (*(u16 *)(u + 0x78) > 0)
        return;
    r = g_00693970 + ((*(u32 *)(u + 0xB8) & 0x20) ? 0 : 1) * 0xC0 + 0x100C0;
    if (*(u32 *)(r + 0xB8) & 2) {
        *(u32 *)(u + 0xBC) = *(u32 *)(u + 0xBC) & 0xFFFBFFFF;
        o = PS2_LOADP(u8 *, u + 0x14);
        *(u32 *)(o + 0x13C) = 0;
        *(Q16_2015A0 *)(o + 0x1D0) = *(Q16_2015A0 *)PS2_PTR(0x700000C0);
        *(u32 *)(u + 0xBC) = *(u32 *)(u + 0xBC) & 0xFFF8003F;
        u[0x7D] = 0;
        return;
    }
    l = (short *)(r + 0x80);
    m = l[0] / 4;
    if (m >= 0x32)
        m = 0x32;
    if (l[1] < m) {
        k = 0;
    } else {
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        switch (g_7000015C >> 0x10 & 3) {
        case 0:
            k = 8;
            break;
        case 1:
            k = 9;
            break;
        case 2:
            k = 10;
            break;
        case 3:
            k = 0xC;
            break;
        default:
            return;
        }
    }
    func_0024D380(k, *(int *)(r + 0x14));
    *(u32 *)(u + 0xBC) = *(u32 *)(u + 0xBC) & 0xFFFBFFFF;
    o = PS2_LOADP(u8 *, u + 0x14);
    *(u32 *)(o + 0x13C) = 0;
    *(Q16_2015A0 *)(o + 0x1D0) = *(Q16_2015A0 *)PS2_PTR(0x700000C0);
    *(u32 *)(u + 0xBC) = *(u32 *)(u + 0xBC) & 0xFFF8003F;
    u[0x7D] = 0;
}

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8_2032F0;

/* 0x002032F0, 0x1F4 bytes, matching. Sets soldier `u`'s wait before its next attack (+0x78, in frames)
 * when it has none: from the strength shares of its unit (+0x14) and that unit's target
 * (+0x280, else +0x284; +0x159 each), a random part, func_001F1280, func_001F1300 and its own
 * +0x7B; no target (or flag bit 2 of +0x27C clear) clears its attack bits. */
void func_002032F0(u8 *u)
{
    u8 *o = PS2_LOADP(u8 *, u + 0x14);
    u8 *t;
    int r;
        int rnd;
    u8 own;
    int a;
    int b;
    int c;
    u32 w;

    if (!((Bits8_2032F0 *)(o + 0x27C))->f2) {
        *(u32 *)(u + 0xBC) = *(u32 *)(u + 0xBC) & 0xFFF8003F;
        u[0x7D] = 0;
        return;
    }
    if (*(u16 *)(u + 0x78) > 0)
        return;
    t = PS2_LOADP(u8 *, o + 0x280);
    if (t == 0)
        t = PS2_LOADP(u8 *, o + 0x284);
    if (t == 0) {
        *(u32 *)(u + 0xBC) = *(u32 *)(u + 0xBC) & 0xFFF8003F;
        u[0x7D] = 0;
        return;
    }
    a = o[0x159];
    b = t[0x159];
    if (a == 0 && b == 0)
        r = 0x32;
    else
        r = a * 100 / (a + b);
        own = u[0x7B];
    if (5 - r / 20 != 0) {
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        rnd = (g_7000015C >> 16 & 0xFFFF) % (5 - r / 20);
    } else {
        rnd = 0;
    }
    c = func_001F1280();
    w = (u16)((0x14 - own) / 2 + (c + func_001F1300(u)) - rnd);
    if (w == 0) {
        *(u16 *)(u + 0x78) = 0;
    } else {
        w = (u16)((int)(w * 0x32) / 0x3C);
        if ((int)w < 1)
            w = 1;
        *(u16 *)(u + 0x78) = w;
    }
    func_00204D00(u, 1);
}

#pragma push
#pragma opt_propagation off
/* 0x00212790, 0x114 bytes, matching. */
void func_00212790(int param_1, int param_2, int param_3)
{
    u8 *b = g_0073DA20 + param_1 * 0x290;
    u8 *o, *q1, *q2;
    int c, x, y;

    b[0x281] = param_2;
    o = (u8 *)PS2_PTR(((int *)(b + 8))[param_3]);
    q1 = o + 0xC180;
    q2 = o + 0xC1D0;
    *(unsigned long long *)(q1 + 0x20) = 0x3F80000080808080;
    *(unsigned long long *)(q2 + 0x20) = 0x3F80000080808080;
    c = b[0x281] + 1;
    x = c % 5 * 0x28 + 200;
    y = c / 5 * 0x30;
    *(long long *)(q2 + 0x28) = (long long)(int)(x * 0x10 | 8) | (long long)(y * 0x10 | 8) << 0x10;
    *(long long *)(q2 + 0x38) = (long long)(int)((x + 0x28) * 0x10 | 8) | (long long)(int)((y + 0x30) * 0x10 | 8) << 0x10;
}
#pragma pop

/* 0x00212910, 0x94 bytes, matching. Clears player `param_1`'s two lists (12 and 8 records of 0x1C bytes)
 * in its 0x290-byte block at 0x0073DA20. */
void func_00212910(int param_1)
{
    u8 *b = g_0073DA20 + param_1 * 0x290;
    u8 *p = b;
    int i;

    i = 0;
    do {
        *(u32 *)(p + 0x10) = 0;
        i++;
        *(u32 *)(p + 0x14) = 0;
        *(u32 *)(p + 0x18) = 0;
        *(u32 *)(p + 0x1C) = 0;
        *(u32 *)(p + 0x20) = 0xBF800000;
        *(u32 *)(p + 0x24) = 0xBF800000;
        *(u32 *)(p + 0x28) = 0;
        p += 0x1C;
    } while (i < 0xC);
    i = 0;
    do {
        *(u32 *)(b + 0x160) = 0;
        i++;
        *(u32 *)(b + 0x164) = 0;
        *(u32 *)(b + 0x168) = 0;
        *(u32 *)(b + 0x16C) = 0;
        *(u32 *)(b + 0x170) = 0xBF800000;
        *(u32 *)(b + 0x174) = 0xBF800000;
        *(u32 *)(b + 0x178) = 0;
        b += 0x1C;
    } while (i < 8);
}

/* 0x00237040, 0x17C bytes, matching. Rolls against the chance byte +8 of func_001F14E0 (halved when the unit's kind is 0x2D or 0x1E): func_00236D90 on success, else func_00206080. */
void func_00237040(u8 *param_1)
{
    u8 *c = func_001F14E0(param_1);
    u8 *u = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));
    u8 *p;
    u32 k;
    int ok;
    float f;
    int v;

    if (func_00236F30(param_1) == 0)
        return;
    func_00236ED0(param_1);
    if ((*(u32 *)PS2_PTR((*(int *)PS2_PTR((*(int *)PS2_PTR((*(int *)(param_1 + 8) + 0x14)) + 0x210)) + 0x18)) & 0x2800) != 0)
        return;
    p = (u8 *)PS2_PTR(*(int *)(u + 0x110));
    k = (u8)(p != 0 ? p[0x1C] : 0x6A);
    ok = k == 0x2C;
    if (!ok)
        ok = k == 0x1F;
    if (ok) {
        f = 1.0f;
    } else {
        k = (u8)(p != 0 ? p[0x1C] : 0x6A);
        ok = k == 0x2D;
        if (!ok)
            ok = k == 0x1E;
        if (ok)
            f = 0.5f;
        else
            f = 1.0f;
    }
    v = (int)((float)(int)c[8] * f);
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    if ((g_7000015C >> 0x10 & 0xFFFF) % 100 < (u32)v)
        func_00236D90(PS2_ADDR(param_1));
    else
        func_00206080(param_1);
}

/* 0x00239140, 0x18C bytes, matching. */
int func_00239140(u8 *param_1, int param_2)
{
    u8 *u = (u8 *)PS2_PTR(*(int *)(param_1 + 0x14));
    u8 *l, *lu;
    u32 v;

    if ((*(u32 *)PS2_PTR((*(int *)(u + 0x210) + 0x18)) & 8) == 0)
        return 0;
    l = (u8 *)PS2_PTR(*(int *)(param_1 + 8));
    lu = (u8 *)PS2_PTR(*(int *)(l + 0x14));
    if ((*(u32 *)PS2_PTR((*(int *)(lu + 0x210) + 0x18)) & 0x20) == 0
        && !(*(float *)(u + 0x44) - *(float *)(lu + 0x44) <= 100.0f)) {
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        if ((g_7000015C >> 0x10 & 0xFFFF) % 100 < 0x32)
            func_00204B60(param_1, 0x100020);
        else
            func_00271A10(PS2_ADDR(param_1), 0x19);
        return 1;
    }
    v = func_001F14E0(param_1)[7];
    if (param_2 != 0) {
        if (l[0x7D] == 3)
            v <<= 1;
    } else if (l[0x7D] != 3) {
        return 0;
    }
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    if (!((g_7000015C >> 0x10 & 0xFFFF) % 100 < v >> 1))
        return 0;
    func_00271A10(PS2_ADDR(param_1), 0x1A);
    return 1;
}

typedef struct {
    signed char b0 : 7;
    signed char b7 : 1;
} UnitBits8;

/* The settings at 0x00669D60. */
typedef struct {
    u8 pad00[0x58];
    int mode;                        /* +0x58 */
    u8 pad5C[0x2C];
    struct {
        u32 officer;                 /* +0x88 */
        u8 pad04[0x44];
    } player[5];
} Settings;
#ifdef SW2E_PC
#define SETTINGS ((Settings *)g_00669D60)
#else
extern Settings s_00669D60;
#define SETTINGS (&s_00669D60)
#endif

/* The unit's attack strength level (0..7), from the officer of its player or bodyguard. */
static inline int unit_attack_level(u8 *u, u32 k)
{
    int v;

    if (SETTINGS->mode == 4)
        return 6;
    if (*(float *)(u + 0x168) > 0.0001f && u[0x18B] == 2)
        return 7;
    if (k < 2)
        v = func_002F41E0(*(u32 *)((u8 *)SETTINGS + k * 0x48 + 0x88)) & 0xFF;
    else if (((UnitBits8 *)(u + 0x19C))->b7)
        v = func_002F41E0(*(u32 *)((u8 *)SETTINGS + u[0x15B] * 0x48 + 0x88)) & 0xFF;
    else
        v = 0x13;
    v /= 2;
    return v <= 5 ? v : 6;
}

/* Whether a unit of strength level `lv` may use the action link `r` (level bits at +0x2C). */
static inline int link_level_ok(int lv, u8 *r)
{
    int m = lv + 0xB;

    if (SETTINGS->mode == 4)
        return 1;
    if ((*(u32 *)(r + 0x2C) & 0x7F000) == 0)
        return 1;
    if (lv > 0 && (*(u32 *)(r + 0x2C) & (1 << m)) != 0)
        return 1;
    return 0;
}

/* 0x00242900, 0x334 bytes, matching. The action that follows action `a` of unit `u` for
 * control step `step`, from the model's links of kind 0x800 (last one first); `a` without any. */
int func_00242900(u8 *u, int a, int step)
{
    u8 *act;
    int kind;
    int n;
    int k;
    u8 *w;
    int lv;
    int i;
    u8 *r;

    w = u + 0x1E0;
    act = PS2_LOADP(u8 *, u + 0x210);
    kind = *(int *)(act + 0x14);
    n = *(int *)(PS2_LOADP(u8 *, PS2_LOADP(u8 *, u + 0x110) + 4) + 0xC);
    k = u[0x14E];
    lv = unit_attack_level(u, k);
    if (n == 0)
        return a;
    r = PS2_LOADP(u8 *, PS2_LOADP(u8 *, u + 0x110) + 0xC) + (n - 1) * 0x30;
    for (i = 0; i < n; i++, r -= 0x30) {
        if (*(short *)(r + 0x24) == step && (*(u32 *)(r + 0x28) & 0x800)) {
            if (kind != 0) {
                if (link_level_ok(lv, r) && *(u16 *)(r + 0x26) == *PS2_LOADP(u16 *, w + 0x30)) {
                    a = *(u16 *)(r + 2);
                    break;
                }
            } else {
                u32 from = *(u16 *)(r + 0x26);

                if (from == 0) {
                    if ((*(u32 *)(act + 0x18) & 4) && !(*(u32 *)(act + 0x18) & 0x20)) {
                        a = *(u16 *)(r + 2);
                        break;
                    }
                } else if (from == 0xB) {
                    if ((*(u32 *)(act + 0x18) & 4) && (*(u32 *)(act + 0x18) & 0x20)) {
                        a = *(u16 *)(r + 2);
                        break;
                    }
                } else if (link_level_ok(lv, r) && from == *PS2_LOADP(u16 *, w + 0x30)) {
                    a = *(u16 *)(r + 2);
                    break;
                }
            }
        }
    }
    return a;
}

/* The same test, written the way func_002431F0 needs it (same code but for its order). */
static inline int link_level_ok_b(int lv, u8 *r)
{
    int m;

    if (SETTINGS->mode == 4)
        return 1;
    if ((*(u32 *)(r + 0x2C) & 0x7F000) == 0)
        return 1;
    m = lv + 0xB;
    if (lv > 0 && (*(u32 *)(r + 0x2C) & (1 << m)) != 0)
        return 1;
    return 0;
}

/* 0x002431F0, 0x2FC bytes, matching. The same as func_00242900 with the links of every kind and
 * without the rule for links from action 0xB. */
int func_002431F0(u8 *u, int a, int step)
{
    u8 *act;
    int kind;
    int n;
    int k;
    u8 *w;
    int lv;
    int i;
    u8 *r;

    w = u + 0x1E0;
    act = PS2_LOADP(u8 *, u + 0x210);
    kind = *(int *)(act + 0x14);
    n = *(int *)(PS2_LOADP(u8 *, PS2_LOADP(u8 *, u + 0x110) + 4) + 0xC);
    k = u[0x14E];
    lv = unit_attack_level(u, k);
    if (n == 0)
        return a;
    r = PS2_LOADP(u8 *, PS2_LOADP(u8 *, u + 0x110) + 0xC) + (n - 1) * 0x30;
    for (i = 0; i < n; i++, r -= 0x30) {
        if (*(short *)(r + 0x24) == step) {
            if (kind != 0) {
                if (link_level_ok_b(lv, r) && *(u16 *)(r + 0x26) == *PS2_LOADP(u16 *, w + 0x30)) {
                    a = *(u16 *)(r + 2);
                    break;
                }
            } else {
                u32 from = *(u16 *)(r + 0x26);

                if (from == 0) {
                    if ((*(u32 *)(act + 0x18) & 4) && !(*(u32 *)(act + 0x18) & 0x20)) {
                        a = *(u16 *)(r + 2);
                        break;
                    }
                } else if (link_level_ok_b(lv, r) && from == *PS2_LOADP(u16 *, w + 0x30)) {
                    a = *(u16 *)(r + 2);
                    break;
                }
            }
        }
    }
    return a;
}

/* 0x002545C0, 0x4C bytes, matching. */
float func_002545C0(u8 *param_1)
{
    float fVar2;
    u8 * iVar1;

    if (*(int *)(param_1 + 0x11C) != 0) {
        iVar1 = func_0014F810(*(int *)(param_1 + 0x11C), 0xB);
        fVar2 = *(float *)(param_1 + 0x94) - *(float *)(iVar1 + 0x34);
    } else {
        fVar2 = 45.0f;
    }
    return fVar2;
}

/* 0x00263630, 0x494 bytes. */
void func_00263630(int param_1)
{
    int iStack_10;
    int iStack_20;
    int iVar1;
    int iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    u8 * iVar9;
    unsigned long long uVar10;
    unsigned long long uVar11;
    unsigned long long uVar2;

    iVar3 = (int)param_1 * 0x2C;
    iVar9 = g_00732220;
    iStack_20 = 0;
    if (((*(u32 *)g_00669F60 & 2) != 0) && (param_1 != 0)) {
        iStack_20 = 0xC0;
    }
    *(u32 *)(g_007325FC + iVar3) = 0;
    *(u32 *)(g_00732604 + iVar3) = 0;
    *(u32 *)(g_00732608 + iVar3) = 0;
    *(u8 *)(g_0073260D + iVar3) = 0;
    iVar5 = (int)param_1 * 0x1380;
    iStack_10 = 0;
    *(u8 *)(g_0073260E + iVar3) = 4;
    do {
        iVar3 = *(int *)(iVar9 + 0x2E0) + iVar5;
        uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3F02);
        func_001057F0((u8 *)PS2_PTR(iVar3 + 0x1B770), uVar2, 0);
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B790) = 0x3F80000080808080;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B798) = 0x7480008;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7A8) = 0xA480388;
        iVar4 = (int)(((u32)((iStack_20 + 0x99) * 0x280) / 0x1E0) * 0x1C0) >> 9;
        iVar7 = 400;
        iVar8 = 0;
        iVar6 = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7A0) = (long long)(iVar4 * 8 + 0x7900) << 0x10 | 0xFFFE00008DD0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7B0) = (long long)((iVar4 + 0x1C) * 8 + 0x7900) << 0x10 | 0xFFFE00008FB0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7A0) = 0;
        *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7B0) = 0;
        iVar4 = 0x8900;
        iVar3 = (int)(((u32)((iStack_20 + 0x99) * 0x280) / 0x1E0) * 0x1C0) >> 9;
        uVar10 = (long long)(iVar3 * 8 + 0x7900) << 0x10;
        uVar11 = (long long)((iVar3 + 0x1C) * 8 + 0x7900) << 0x10;
        do {
            iVar3 = *(int *)(iVar9 + 0x2E0) + iVar5 + iVar6;
            uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EEF);
            func_001057F0((u8 *)PS2_PTR(iVar3 + 0x1B7C0), uVar2, 0);
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7E0) = 0x3F80000080808080;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7E8) = 0x80C88;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7F8) = 0x3080F08;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7F0) = (long long)iVar4 | uVar10 | 0xFFFE00000000;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B800) = (long long)((iVar7 + 0x15) * 0x10 + 0x7000) | uVar11 | 0xFFFE00000000
            ;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B7F0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B800) = 0;
            iVar3 = *(int *)(iVar9 + 0x2E0) + iVar5 + iVar6;
            uVar2 = func_00106C90(*(unsigned long long *)g_0068F0F0, 0x3EEF);
            func_001057F0((u8 *)PS2_PTR(iVar3 + 0x1B970), uVar2, 0);
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B990) = 0x3F80000080808080;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B998) = 0x80C88;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B9A8) = 0x3080F08;
            iVar4 = iVar4 + 0x1D0;
            iVar1 = iVar7 + 0x25;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B9A0) = (long long)((iVar7 + 0x10) * 0x10 + 0x7000) | uVar10 | 0xFFFE00000000
            ;
            iVar7 = iVar7 + 0x1D;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B9B0) = (long long)(iVar1 * 0x10 + 0x7000) | uVar11 | 0xFFFE00000000;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B9A0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B9B0) = 0;
            iVar3 = *(int *)(iVar9 + 0x2E0) + iVar5;
            func_001050B0((u8 *)PS2_PTR(iVar3 + 0x1BB00));
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1BB10) = 0x8000000044;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1BB18) = 0x43;
            iVar3 = *(int *)(iVar9 + 0x2E0) + iVar5;
            func_001050B0((u8 *)PS2_PTR(iVar3 + 0x1B950));
            iVar8 = iVar8 + 1;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B960) = 0x8000000044;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar3) + 0x1B968) = 0x43;
            iVar6 = iVar6 + 0x50;
        } while (iVar8 < 5);
        iStack_10 = iStack_10 + 1;
        iVar9 = iVar9 + 4;
    } while (iStack_10 < 2);
}

/* One flag bit of a byte (signed, as the game tests them). */
typedef struct {
    signed char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} FlagByte;
#define FLAG_BIT(p, n) (((FlagByte *)(p))->b##n)

/* 0x0029F3C0, 0x3C4 bytes, matching. Sets unit `u`'s attack element (+0x17E) and its level (+0x17F) from
 * its officer (+0xB4 the element, levels from +0xAC), its boosts and its action's link. */
void func_0029F3C0(u8 *u)
{
    u8 *link;
    u8 *r;
    u8 *lv;
    u32 kind;                       /* (read as a byte, masked at two uses) */

    link = PS2_LOADP(u8 *, PS2_LOADP(u8 *, u + 0x210) + 0x14);
    if (FLAG_BIT(u + 0x19C, 7)) {
        u[0x17E] = 0;
        u[0x17F] = 0;
        return;
    }
    r = g_00693970 + *(short *)(u + 0x178) * 0xC0 + 0x100C0;
    lv = r + 0x98;
    kind = r[0xB4];
    if (FLAG_BIT(u + 0x19E, 1) && func_002711F0(u) != 0) {
        if (u[0x1BF] != 0 && u[0x1BF] <= 5)
            u[0x17E] = u[0x1BF];
        else if ((u8)kind != 0)
            u[0x17E] = (u8)kind;
        else
            u[0x17E] = 4;
        u[0x17F] = 2;
    } else if (func_003E2DC0(PS2_ADDR(u)) != 0) {
        u[0x17E] = func_003E2F70(PS2_ADDR(u));
        if (u[0x14E] <= 1)
            u[0x17F] = lv[0x17] + 1;
        else
            u[0x17F] = 1;
    } else if (FLAG_BIT(u + 0x19D, 5) && FLAG_BIT(u + 0x19C, 1)) {
        u[0x17E] = 3;
        if (u[0x14E] <= 1)
            u[0x17F] = lv[0x16] + 1;
        else
            u[0x17F] = 1;
    } else if (u[0x14E] <= 1 && FLAG_BIT(u + 0x19F, 1) && FLAG_BIT(u + 0x19C, 1)) {
        if (lv[0x18] >= 3)
            u[0x17E] = 5;
        else
            u[0x17E] = 1;
        u[0x17F] = lv[0x16] + 1;
    } else if (link != 0 && link[0x19] != 0 && link[0x19] <= 5) {
        u[0x17E] = link[0x19];
        if (*(u32 *)(link + 0x28) & 0x4000)
            u[0x17F] = (short)(lv[0x14] > 1 ? lv[0x14] : 1);
        else if (*(u32 *)(link + 0x28) & 0x8000)
            u[0x17F] = (short)(lv[0x15] > 1 ? lv[0x15] : 1);
        else
            u[0x17F] = 1;
    } else if (link != 0 && func_002711F0(u) != 0) {
        u[0x17E] = kind;
        if (u[0x14E] <= 1) {
            if (*(u32 *)(link + 0x28) & 0x4000)
                u[0x17F] = lv[0x14];
            else if (*(u32 *)(link + 0x28) & 0x8000)
                u[0x17F] = lv[0x15];
            else
                u[0x17F] = 0;
        } else {
            u[0x17E] = (u8)kind;
            if (r[0x7B] <= 10)
                u[0x17F] = 0;
            else if (r[0x7B] <= 13)
                u[0x17F] = 1;
            else if (r[0x7B] <= 16)
                u[0x17F] = 2;
            else
                u[0x17F] = 3;
        }
    } else if (link != 0 || (*(u32 *)(PS2_LOADP(u8 *, u + 0x210) + 0x18) & 0x8000000) != 0) {
        u[0x17E] = kind;
        u[0x17F] = 0;
    }
    if ((*(u32 *)(PS2_LOADP(u8 *, u + 0x210) + 0x18) & 0x8000000) != 0 && u[0x17E] != 1)
        u[0x17E] = 0;
}

/* Sets a life (+0 most, +2 now, +4 the most it was) to `v`, kept within 0 and its most. */
static inline void set_life(short *l, int v)
{
    int m = (short)(l[0] < v ? l[0] : v) > 0 ? (short)(l[0] < v ? l[0] : v) : 0;

    l[1] = m;
    if (l[2] < (short)m)
        l[2] = (short)m;
}

/* 0x0029F930, 0x1FC bytes, matching. Counts down unit `u`'s two timers by the frame step `dt` (1 at least):
 * +0x15C (while its object +0x210 has flag 0x800; every +0x170 frames it takes one life point off
 * the unit's officer, 1 kept) and +0x172 (at 0 the unit's sound 0x234 plays and func_001531B0). */
void func_0029F930(float dt, u8 *u)
{
    short n;
    int t;

    n = (short)(dt > 1.0f ? dt : 1.0f);
    t = *(u16 *)(u + 0x15C);
    if (t > 0) {
        if ((*(u32 *)(PS2_LOADP(u8 *, u + 0x210) + 0x18) & 0x800) == 0) {
            *(u16 *)(u + 0x15C) = 0;
        } else {
            u8 *r = g_00693970 + *(short *)(u + 0x178) * 0xC0 + 0x100C0;
            int d = 0x96 - t;

            if ((*(u32 *)g_00669F60 & 0x14280000) == 0 && (*(u32 *)(r + 0xB8) & 2) == 0
                && d % *(short *)(u + 0x170) == 0) {
                short *l = (short *)(r + 0x80);
                int v = l[1];

                if (v > 0) {
                    short w = v - 1;
                 if (w <= 0)
                        w = 1;
                    set_life(l, w);
                }
            }
            if (n < *(u16 *)(u + 0x15C))
                *(u16 *)(u + 0x15C) = *(u16 *)(u + 0x15C) - (u16)n;
            else
                *(u16 *)(u + 0x15C) = 0;
        }
    }
    t = *(u16 *)(u + 0x172);
    if (t > 0) {
        if (n < t)
            *(u16 *)(u + 0x172) = t - (u16)n;
        else
            *(u16 *)(u + 0x172) = 0;
        if (*(u16 *)(u + 0x172) == 0) {
            func_002A6D20(u[0x14E], 0x234);
            func_001531B0(u);
        }
    }
}

/* 0x002A8030, 0x54 bytes, matching. */
void func_002A8030(int param_1)
{
    int iVar2;
    u32 uVar1;

    if ((u32)param_1 < 0x30) {
        iVar2 = (int)param_1 * 0x110;
        *(u32 *)(g_0077CFA0 + iVar2 + 4) = 0;
        uVar1 = *(u32 *)(g_0077CFA0 + iVar2);
        if (g_0045D578 >= uVar1) {
            g_0045D578 = uVar1;
        }
        g_0045D574 = g_0045D574 + 1;
    }
}

extern u8 g_0078E010[][0x40];            /* the effect show requests */
extern u8 g_005B4BC0[];
extern u8 g_005B4E00[];

/* 0x002AEE90, 0x1D4 bytes, matching. Shows the effect of request `i` (below 0xFF) with the strength `s` in
 * the current camera's half of the screen: a waiting one (state 1) is put to 0, one in state 3
 * goes to 2 with the flag 0x1000; by its kind (+0x18), or its object kept alive (+0x34 bits 1-2). */
void func_002AEE90(float s, int i, int side)
{
    u8 *req;
    int n;
    int start;
    u32 f;
    int kind;

    g_70000D60 = 2;
    if ((u32)i < 0xFF) {
        req = g_0078E010[i];
        if (g_0045D2C0 == PS2_ADDR(g_005B4BC0)) {
            *(int *)(req + 0x2C) = 0;
            n = 0;
            *(int *)(req + 0x20) = side;
        } else if (g_0045D2C0 == PS2_ADDR(g_005B4E00)) {
            *(int *)(req + 0x24) = side;
            n = 1;
        } else {
            *(int *)(req + 0x2C) = 0;
            n = 0;
            *(int *)(req + 0x20) = side;
        }
        ((float *)(req + 0x28))[n] = s;
        if (*(int *)(req + 0x1C) != 0) {
            kind = *(int *)(req + 0x18);
            if (*(int *)(req + 0x1C) == 1)
                *(int *)(req + 0x1C) = 0;
            if (*(int *)(req + 0x1C) == 3) {
                f = ((u32 *)g_004415A0)[kind] | 0x1000;
                start = 0;
                *(int *)(req + 0x1C) = 2;
            } else if (*(int *)(req + 0x1C) == 2) {
                f = ((u32 *)g_004415A0)[kind];
                if (kind != 0x13)
                    start = 1;
                else
                    start = 0;
            } else {
                f = ((u32 *)g_004415A0)[kind];
                start = 0;
            }
            if (kind == 0x1B) {
                func_002AE5B0(req);
            } else if (kind == 0x15) {
                func_002AE680(req);
            } else if (f & 0x20000000) {
                func_002AE750(req, f, start);
            } else if (*(ps2ptr *)(req + 0x14) != 0) {
                *(u32 *)(PS2_LOADP(u8 *, req + 0x14) + 0x34) |= 3;
            } else if (((int *)g_004412F0)[kind] != 0x18B) {
                func_002AE8D0(s, req, f, start);
            }
        }
    }
    g_70000D60 = 0;
}

/* 0x002BEC60, 0x1C8 bytes, matching. */
int func_002BEC60(u8 *param_1, int param_2)
{
    u8 *o = param_1;
    u8 *pos = func_0027F120((u8)func_001FF100(*(u16 *)(o + 0x54), 10));
    u8 *e = func_001FF140(*(u16 *)(o + 0x54));
    u8 *q = e + 0x30;
    u32 k = 0;
    float *p = (float *)PS2_PTR(g_700001D4 + *(u16 *)(o + 0x56) * 0x20);
    int b = o[0x69] & 8;
    u32 mask = *(u32 *)(o + 0x5C);
    int on;
    float f;

    switch ((u8)param_2) {
    case 0:
    case 2:
        on = 1;
        break;
    case 1:
    case 3:
        on = 0;
        break;
    default:
        on = 0;
        break;
    }
    if ((b == 0 && on != 0) || (b != 0 && on == 0)) {
        f = g_00799414[*pos * 4];
        f = on != 0 ? f : -f;
        if (*(u16 *)(e + 4) != 0) {
            do {
                if ((mask & 1 << k) != 0) {
                    u32 n;

                    for (n = func_00207D80(*(u16 *)q); n != 0; n--) {
                        p[1] += f;
                        p[5] += f;
                        p += 8;
                    }
                }
                q = func_001FF230(q);
                k++;
            } while (k < *(u16 *)(e + 4));
        }
        o[0x68] = 8;
        func_0027E800(param_1, on);
    }
    return 1;
}

/* 0x002CDF40, 0xE4 bytes, matching. */
int func_002CDF40(int param_1)
{
    u8 * iVar2;
    int uVar1;

    if (param_1 < 0x10) {
        switch(param_1) {
        case 0:
            uVar1 = 0;
            break;
        case 1:
            uVar1 = 1;
            break;
        case 2:
            uVar1 = 2;
            break;
        case 3:
            uVar1 = 3;
            break;
        case 4:
            uVar1 = 4;
            break;
        case 5:
            uVar1 = 5;
            break;
        case 6:
            uVar1 = 6;
            break;
        case 7:
            uVar1 = 7;
            break;
        case 8:
            uVar1 = 8;
            break;
        case 9:
            uVar1 = 9;
            break;
        case 10:
            uVar1 = 10;
            break;
        case 0xB:
            uVar1 = 0xB;
            break;
        case 0xC:
            uVar1 = 0xC;
            break;
        case 0xD:
            uVar1 = 0xD;
            break;
        case 0xE:
            uVar1 = 0xF;
            break;
        case 0xF:
            uVar1 = 0xE;
            break;
        default:
            goto switchD_002cdf70_default;
        }
    }
    else {
        if (param_1 < 0x14) {
            iVar2 = func_0019FBC0((int)param_1 + -0x10);
            return *(u8 *)(iVar2 + 5);
        }
switchD_002cdf70_default:
        uVar1 = 0xF;
    }
    return uVar1;
}

/* 0x00329DA0, 0x2A0 bytes. */
void func_00329DA0(int param_1)
{
    u8 auStack_100[256];
    int iVar1;
    long long lVar4;
    unsigned long long uVar2;
    unsigned long long uVar3;
    unsigned long long uVar5;

    uVar2 = func_0032F420(0);
    uVar2 = func_00337A10(uVar2);
    func_002F4080(uVar2);
    iVar1 = PS2_ADDR(func_0030E0F0());
    uVar3 = PS2_ADDR(func_00390760(param_1));
    if (param_1 == 0x5E) {
        uVar2 = PS2_ADDR(func_002F2A30(*(u32 *)((u8 *)PS2_PTR(iVar1) + 4)));
        func_001204B0(auStack_100, PS2_PTR(uVar3), uVar2);
    }
    else if (((param_1 == 0x86) || (param_1 == 0x85)) || (param_1 == 0x84)) {
        uVar2 = func_00327CC0();
        uVar2 = PS2_ADDR(func_00372660(uVar2));
        uVar5 = func_00327C80();
        uVar5 = PS2_ADDR(func_0030CB80(uVar5));
        func_001204B0(auStack_100, PS2_PTR(uVar3), uVar2, uVar5);
    }
    else if (((param_1 == 0x82) || (param_1 == 0x80)) || ((param_1 == 0x81 || (param_1 == 0x83)))) {
        uVar2 = PS2_ADDR(func_002F2890(uVar2));
        func_001204B0(auStack_100, PS2_PTR(uVar3), uVar2);
    }
    else {
        if (param_1 != 0x45) {
            return;
        }
        lVar4 = func_0032F780();
        if (lVar4 == 0x39) {
            uVar2 = PS2_ADDR(func_002F2890(uVar2));
            uVar5 = PS2_ADDR(func_00372680(0));
            func_001204B0(auStack_100, PS2_PTR(uVar3), uVar2, uVar5);
        }
        else if (lVar4 == 0x38) {
            uVar2 = PS2_ADDR(func_002F2890(uVar2));
            uVar5 = PS2_ADDR(func_00372680(1));
            func_001204B0(auStack_100, PS2_PTR(uVar3), uVar2, uVar5);
        }
        else if (lVar4 == 0x37) {
            uVar2 = PS2_ADDR(func_002F2890(uVar2));
            uVar5 = PS2_ADDR(func_00372680(2));
            func_001204B0(auStack_100, PS2_PTR(uVar3), uVar2, uVar5);
        }
        else if (lVar4 == 0x36) {
            iVar1 = *(int *)((u8 *)PS2_PTR(iVar1) + 8);
            if ((iVar1 == -1) || (iVar1 == 100)) {
                g_0045CFEC = 0xFFFFFFFF;
                func_00329D80(1);
                return;
            }
            uVar2 = PS2_ADDR(func_002F2890(uVar2));
            uVar5 = PS2_ADDR(func_003725F0(iVar1));
            func_001204B0(auStack_100, PS2_PTR(uVar3), uVar2, uVar5);
        }
    }
    func_00374EE0(PS2_ADDR(auStack_100));
}

/* 0x0032FC80, 0x14C bytes. */
void func_0032FC80(void)
{
    int v;
    int ok;
    int k;
    int n;
    int r;
    int *p;
    u8 *out;
    int list[12];

    r = func_0032F780();
    out = g_0076F650;
    func_0032F670();
    for (k = 0, p = list; k < 0xF; k++) {
        if (k < 8) {
            int t = func_0032F170(r, k);

            v = func_0032F420(t);
        } else {
            v = func_0032F1A0(r, k - 8);
        }
        if (v != -1)
            *p++ = v;
    }
    for (n = 0, k = 0, p = list; k < 9; k++, p++) {
        v = func_00337A10(*p);
        ok = !(v < 0);
        if (ok)
            ok = v < 0x19F;
        if (ok) {
            u8 *rec = (u8 *)PS2_PTR(*(u32 *)g_005BA6A0 + *p * 0x2C);

            out[n] = rec[6];
            out[n + 0xAA] = func_0032F950(rec[9]);
            n++;
        }
    }
    func_00279380(0x22, 2);
    func_0032F640();
}

extern u8 g_006A1D58[][0x68];            /* the soldier groups */
#define GROUP_GI(g)     (((u8 *)(g) - g_006A1D58[0]) / 0x68)
#define GROUP_INFO_AT(base, g) func_00338410(((u8 *)(g) - (base)) / 0x68)   /* base = g_006A1D58[0] */
#define GROUP_LEADER(g) PS2_LOADP(u8 *, (g))
#define GROUP_FLAGS(g)  (*(u32 *)((u8 *)(g) + 0x64))

/* 0x0036BD10, 0x4EC bytes, matching. How the battle stands (0x007B9624), from the share of the soldiers
 * each camp has lost (soldiers of kind 0x47 only count as left) and the time played against the
 * battle's length in minutes: 0-2 when func_0036BB80 gives 0, 3-5 when it gives 1, else 6. */
void func_0036BD10(void)
{
    int n;
    int kind;
    u32 who;
    int mostA;
    int menA;
    int mostB;
    int menB;
    u32 k;
    int lossA;
    int lossB;
    int r;
    int t;
    int len;
    u8 **g;
    u32 i;

    n = 0;
    kind = func_00362570();
    who = *(u32 *)g_00669F70;
    if (kind == 0x10)
        n = 2;
    else if (kind == 0x11)
        n = 4;
    else if (kind == 0x12)
        n = 6;
    else if (kind >= 6 && kind < 0x10)
        n = 0x1E;
    else if (kind == 0 || kind == 1 || kind == 2)
        n = 0x1E;
    else if (kind == 3 || kind == 4 || kind == 5)
        n = 0xF;
    mostA = 0;
    menA = 0;
    mostB = 0;
    menB = 0;
    for (k = 0; k < 0x10; k++) {
        g = func_0033EF80(k);
        if (GROUP_FLAGS(g) & 1) {
            if (func_0033B320(g) != 0) {
                if (k < 8) {
                    i = GROUP_GI(g);
                    mostB += *(u16 *)(func_00338410(i) + 0x1E);
                    menB += func_00338410(i)[0x25] != 0x47 ? 0 : *(u16 *)(func_00338410(i) + 0x1A);
                } else {
                    i = GROUP_GI(g);
                    mostA += *(u16 *)(func_00338410(i) + 0x1E);
                    menA += func_00338410(i)[0x25] != 0x47 ? 0 : *(u16 *)(func_00338410(i) + 0x1A);
                }
            } else {
                if (k < 8) {
                    i = GROUP_GI(g);
                    mostA += *(u16 *)(func_00338410(i) + 0x1E);
                    menA += func_00338410(i)[0x25] != 0x47 ? 0 : *(u16 *)(func_00338410(i) + 0x1A);
                } else {
                    i = GROUP_GI(g);
                    mostB += *(u16 *)(func_00338410(i) + 0x1E);
                    menB += func_00338410(i)[0x25] != 0x47 ? 0 : *(u16 *)(func_00338410(i) + 0x1A);
                }
            }
        }
    }
    if (mostA > 0)
        lossA = (mostA - menA) * 100 / mostA;
    else
        lossA = 0;
    if (mostB > 0)
        lossB = (mostB - menB) * 100 / mostB;
    else
        lossB = 0;
    r = 6;
    if (func_0036BB80(who) == 0) {
        if (lossA * 3 < lossB && *(int *)(g_00669F70 + 0x2C) <= n * 3000 / 3)
            r = 0;
        else if (lossA >= lossB && *(int *)(g_00669F70 + 0x2C) >= n * 6000 / 3)
            r = 2;
        else
            r = 1;
    } else if (func_0036BB80(who) == 1) {
        if (lossA > lossB * 3 || (t = *(int *)(g_00669F70 + 0x2C)) <= (len = n * 3000) / 5)
            r = 5;
        else if (lossA < lossB || t >= len / 2)
            r = 3;
        else
            r = 4;
    }
    if (r == 10)
        r = 0;
    *(int *)g_007B9624 = r;
}

/* A slot of the battle set-up block at 0x007B9620 (8 per side, from +8). */
typedef struct {
    u16 men;                 /* +0x00 */
    u16 most;                /* +0x02 */
    u16 unk04;
    u8 flags;                /* +0x06 1 used, 2 on the field, 4 not kind 0x47, 8 leader of the other side */
    u8 orders[5];            /* +0x07 */
    int unk0C;               /* +0x0C the group's +0x54 */
    u8 unk10[9];             /* +0x10 */
    u8 unk19;                /* +0x19 */
    u8 pad1A[2];
} SetupSlot;
typedef struct {
    u32 unk00[2];
    SetupSlot slot[2][8];
} BattleSetup;

/* In use, none of flags 0x8C40002 and 4. */
static inline int unit_alive_8(u32 f)
{
    int ok2 = 0, ok = 0;

    if (f & 1)
        if ((f & 0x8C40002) ? 0 : 1)
            ok = 1;
    if (ok)
        if ((f & 4) ? 0 : 1)
            ok2 = 1;
    return ok2;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0036C200, 0x2B0 bytes, matching. Fills the battle set-up block's slots from the 16 officers' groups
 * (cleared for the unused ones). */
void func_0036C200(void)
{
    u32 s;
    u32 k;
    u32 j;
    u8 *base;

    for (s = 0; s < 2; s++) {
        for (k = 0; k < 8; k++) {
            SetupSlot *r = &((BattleSetup *)g_007B9620)->slot[s][k];
            u8 **g = func_0033EF80(k + s * 8);

            base = g_006A1D58[0];
            if (GROUP_FLAGS(g) & 1) {
                u8 f = 0;

                f |= 1;
                if (unit_alive_8(*(u32 *)(GROUP_LEADER(g) + 0x80)))
                    f |= 2;
                if (GROUP_INFO_AT(base, g)[0x25] != 0x47)
                    f |= 4;
                if (s != GROUP_LEADER(g)[0x79])
                    f |= 8;
                r->men = *(u16 *)(GROUP_INFO_AT(base, g) + 0x1A);
                r->most = *(u16 *)(GROUP_INFO_AT(base, g) + 0x1E);
                r->unk04 = 0;
                r->flags = f;
                for (j = 0; j < 5; j++) {
                    u8 *p = GROUP_INFO_AT(base, g);

                    p += j;
                    r->orders[j] = p[0xB];
                }
                r->unk0C = *(int *)((u8 *)g + 0x54);
                for (j = 0; j < 9; j++) {
                    u8 *p = GROUP_INFO_AT(base, g);

                    p += j;
                    r->unk10[j] = p[0x10];
                }
                r->unk19 = GROUP_INFO_AT(base, g)[0x19];
            } else {
                r->men = 0;
                r->most = 0;
                r->unk04 = 0;
                r->flags = 0;
                for (j = 0; j < 5; j++)
                    r->orders[j] = 0;
                r->unk0C = 0;
                for (j = 0; j < 9; j++)
                    r->unk10[j] = 0;
                r->unk19 = 0;
            }
        }
    }
}
#pragma pop

/* In use, none of flags 0x8C40002. */
static inline int unit_active_8(u32 f)
{
    int ok = 0;

    if (f & 1)
        if ((f & 0x8C40002) ? 0 : 1)
            ok = 1;
    return ok;
}

/* 0x0036E8D0, 0x188 bytes, matching. Around base `base` (a PS2 address, owned by a side, not lost), the
 * active units of the owner's group for that base may each (30 in 100) take the mood
 * func_0033B970 of the enemy's group there (+0x7F) and turn to the enemy side. */
void func_0036E8D0(int base)
{
    u32 side;
    int other;
    int k;
    u32 i;
    u8 **g;
    u8 **h;
    u8 *u;
#ifndef SW2E_PC
    void func_001EE750(int, unsigned char);   /* its caller here masks the side */
#endif

    side = func_0034EDB0((u8 *)PS2_PTR(base));
    if (side < 2) {
        if (func_0034EE60((u8 *)PS2_PTR(base)) != 0)
            return;
        other = func_0035D5A0(side);
        k = func_0034ED40((u8 *)PS2_PTR(base));
        g = func_0033EFD0(side, k);
        h = func_0033EFD0(other, k);
        if (g == 0 || (GROUP_FLAGS(g) & 1) == 0 || h == 0 || (GROUP_FLAGS(h) & 1) == 0)
            return;
        for (i = 1; i < 0xD; i++) {
            u = PS2_LOADP(u8 *, (u8 *)g + i * 4);
            if (u != 0 && unit_active_8(*(u32 *)(u + 0x80))) {
                g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
                if ((g_7000015C >> 16 & 0xFFFF) % 100 < 0x1E) {
                    u[0x7F] = func_0033B970(h);
                    func_001EE750(PS2_ADDR(u), other);
                }
            }
        }
    }
}

/* 0x00393680, 0x6AC bytes. */
void func_00393680(void)
{
    u8 * iVar1;
    int iVar2;
    long long lVar7;
    int sVar4;
    int sVar5;
    int sVar6;
    int uVar3;

    iVar1 = func_00391250();
    sVar5 = *(short *)(iVar1 + 0x144);
    if ((long long)(*(char *)g_007BA83D) << 0x3F < 0) {
        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
            uVar3 = 0;
        }
        else {
            uVar3 = *(u16 *)(g_0050074C + 0x2);
        }
        if ((uVar3 & 0x8000) == 0) {
            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                uVar3 = 0;
            }
            else {
                uVar3 = *(u16 *)(g_0050074C + 0x2);
            }
            if ((uVar3 & 0x2000) == 0) {
                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                    uVar3 = 0;
                }
                else {
                    uVar3 = *(u16 *)g_0050074C;
                }
                if ((uVar3 & 0x1000) == 0) {
                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                        uVar3 = 0;
                    }
                    else {
                        uVar3 = *(u16 *)g_0050074C;
                    }
                    if ((uVar3 & 0x4000) == 0) {
                        if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                            uVar3 = 0;
                        }
                        else {
                            uVar3 = *(u16 *)(g_0050074C + 0x2);
                        }
                        if ((uVar3 & 0x1000) == 0) {
                            if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                uVar3 = 0;
                            }
                            else {
                                uVar3 = *(u16 *)(g_0050074C + 0x2);
                            }
                            if ((uVar3 & 0x4000) == 0) {
                                if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                    uVar3 = 0;
                                }
                                else {
                                    uVar3 = *(u16 *)g_0050074C;
                                }
                                if ((uVar3 & 0x40) == 0) {
                                    if ((*(u8 *)(g_0050074C + 0x18) & 1) == 0 || (*(u8 *)(g_0050074C + 0x19) & 1) != 1) {
                                        uVar3 = 0;
                                    }
                                    else {
                                        uVar3 = *(u16 *)g_0050074C;
                                    }
                                    if ((uVar3 & 0x10) != 0) {
                                        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                                        *(u32 *)(iVar1 + 0x150) = 0;
                                    }
                                }
                                else {
                                    *(u32 *)(iVar1 + 0x94) =
                                              *(u32 *)
                                                (((int)*(short *)(iVar1 + 0x14A) + (int)*(short *)(iVar1 + 0x148)) * 4 +
                                                  iVar1 + 0x38);
                                    func_00391FA0();
                                    func_00391F00();
                                    lVar7 = func_00391C60(*(u32 *)(iVar1 + 0x94));
                                    if (lVar7 == 0) {
                                        *(u32 *)(iVar1 + 4) = 2;
                                    }
                                    else {
                                        *(u32 *)(iVar1 + 4) = 1;
                                        func_00391EB0();
                                        func_003E7470(*(u32 *)(iVar1 + 0x94));
                                    }
                                    func_00391CC0();
                                    func_00391B10(*(u32 *)(iVar1 + 0x94));
                                    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                                    func_003E9750(1);
                                    func_003E8820(*(u32 *)(iVar1 + 0x94));
                                }
                            }
                            else if ((int)*(short *)(iVar1 + 0x14A) + (int)*(short *)(iVar1 + 0x148) < sVar5 + -1)
                            {
                                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                                sVar6 = *(short *)(iVar1 + 0x148) + 1;
                                *(short *)(iVar1 + 0x148) = sVar6;
                                if (((long long)*(short *)(iVar1 + 0x146) <= (long long)sVar6) || ((long long)sVar5 <= (long long)sVar6)
                                      ) {
                                    if ((long long)((int)*(short *)(iVar1 + 0x14A) + (int)sVar6) < (long long)sVar5) {
                                        *(short *)(iVar1 + 0x148) = *(short *)(iVar1 + 0x148) + -1;
                                        *(short *)(iVar1 + 0x14A) = *(short *)(iVar1 + 0x14A) + 1;
                                    }
                                    else {
                                        *(u16 *)(iVar1 + 0x148) = 0;
                                        *(u16 *)(iVar1 + 0x14A) = 0;
                                    }
                                }
                            }
                        }
                        else if (0 < (int)*(short *)(iVar1 + 0x148) + (int)*(short *)(iVar1 + 0x14A)) {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                            sVar6 = *(short *)(iVar1 + 0x148);
                            sVar4 = sVar6 + -1;
                            *(short *)(iVar1 + 0x148) = sVar4;
                            if (sVar4 < 0) {
                                if (*(short *)(iVar1 + 0x14A) < 1) {
                                    sVar6 = *(short *)(iVar1 + 0x146);
                                    if ((int)sVar5 / (int)sVar6 < 1) {
                                        *(short *)(iVar1 + 0x148) = sVar5 % sVar6 + -1;
                                        *(u16 *)(iVar1 + 0x14A) = 0;
                                    }
                                    else {
                                        *(short *)(iVar1 + 0x148) = sVar6 + -1;
                                        *(short *)(iVar1 + 0x14A) = sVar5 - *(short *)(iVar1 + 0x146);
                                    }
                                }
                                else {
                                    *(short *)(iVar1 + 0x148) = sVar6;
                                    *(short *)(iVar1 + 0x14A) = *(short *)(iVar1 + 0x14A) + -1;
                                }
                            }
                        }
                    }
                    else {
                        lVar7 = (long long)sVar5;
                        if (1 < lVar7) {
                            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        }
                        sVar5 = *(short *)(iVar1 + 0x148) + 1;
                        *(short *)(iVar1 + 0x148) = sVar5;
                        if (((long long)*(short *)(iVar1 + 0x146) <= (long long)sVar5) || (lVar7 <= sVar5)) {
                            if ((int)*(short *)(iVar1 + 0x14A) + (int)sVar5 < lVar7) {
                                *(short *)(iVar1 + 0x148) = *(short *)(iVar1 + 0x148) + -1;
                                *(short *)(iVar1 + 0x14A) = *(short *)(iVar1 + 0x14A) + 1;
                            }
                            else {
                                *(u16 *)(iVar1 + 0x148) = 0;
                                *(u16 *)(iVar1 + 0x14A) = 0;
                            }
                        }
                    }
                }
                else {
                    if (1 < sVar5) {
                        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    }
                    sVar6 = *(short *)(iVar1 + 0x148);
                    sVar4 = sVar6 + -1;
                    *(short *)(iVar1 + 0x148) = sVar4;
                    if (sVar4 < 0) {
                        if (*(short *)(iVar1 + 0x14A) < 1) {
                            sVar6 = *(short *)(iVar1 + 0x146);
                            if ((int)sVar5 / (int)sVar6 < 1) {
                                *(short *)(iVar1 + 0x148) = sVar5 % sVar6 + -1;
                                *(u16 *)(iVar1 + 0x14A) = 0;
                            }
                            else {
                                *(short *)(iVar1 + 0x148) = sVar6 + -1;
                                *(short *)(iVar1 + 0x14A) = sVar5 - *(short *)(iVar1 + 0x146);
                            }
                        }
                        else {
                            *(short *)(iVar1 + 0x148) = sVar6;
                            *(short *)(iVar1 + 0x14A) = *(short *)(iVar1 + 0x14A) + -1;
                        }
                    }
                }
            }
            else if (*(int *)(iVar1 + 0x34) == 0) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                iVar2 = *(int *)(iVar1 + 8) + 1;
                *(int *)(iVar1 + 8) = iVar2;
                if (4 < iVar2) {
                    *(u32 *)(iVar1 + 8) = 0;
                }
                func_003914C0();
                *(u16 *)(iVar1 + 0x148) = 0;
                *(u16 *)(iVar1 + 0x14A) = 0;
            }
        }
        else if (*(int *)(iVar1 + 0x34) == 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            iVar2 = *(int *)(iVar1 + 8) + -1;
            *(int *)(iVar1 + 8) = iVar2;
            if (iVar2 < 0) {
                *(u32 *)(iVar1 + 8) = 4;
            }
            func_003914C0();
            *(u16 *)(iVar1 + 0x148) = 0;
            *(u16 *)(iVar1 + 0x14A) = 0;
        }
    }
}

/* 0x0039E020, 0x14C bytes, matching. */
void func_0039E020(void)
{
    u32 box[8];
    u8 *o = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6AC));
    int c = o[0x26];
    int i, x, y;
    int t;

    func_003DC180(0x10, 0, box);
    func_002C7310(box[0], 0x58, 0, 0xA6, c * 0x18 + 0x10, 0x80, 1);
    i = 0;
    x = box[0] + 8;
    if (i < c) {
        y = 0x60;
        do {
            func_00381FF0(PS2_ADDR(func_0030D7D0()), x, y, o[i + 0x20], *(int *)(o + 0xC) == i);
            i++;
            y += 0x18;
        } while (i < c);
    }
    func_003DC180(0x11, 0, box);
    func_0037E9F0(PS2_ADDR(func_0030D7D0()), (o + *(int *)(o + 0xC))[0x20], box[0], 0x68, 0x80, 1);
    if (c == 1)
        t = 0x10F;
    else
        t = 0x14A;
    func_001A7DC0((char *)PS2_PTR(((ps2ptr *)g_0043C120)[t]), 0x80, 1);
}

/* 0x0039E170, 0xD4 bytes, matching. */
void func_0039E170(void)
{
    u32 box[8];
    u8 *o = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6AC));
    u32 c = o[0x26];
    int t;

    func_003DC180(0x10, 0, box);
    func_003821E0(PS2_ADDR(func_0030D7D0()), *(u32 *)(o + 0xC), box[0], 0x50,
#ifdef SW2E_PC
                  PS2_ADDR(o + 0x20),
#else
                  o + 0x20,
#endif
                  c);
    func_003DC180(0x11, 0, box);
    func_0037E950(PS2_ADDR(func_0030D7D0()), (o + *(int *)(o + 0xC))[0x20], box[0], 0x68, 0x80);
    if (c == 1)
        t = 0x10F;
    else
        t = 0x14A;
    func_001A7DC0((char *)PS2_PTR(((ps2ptr *)g_0043C120)[t]), 0x80, 1);
}

/* 0x0039E250, 0x9C bytes, matching. */
void func_0039E250(void)
{
    int iVar1;

    iVar1 = PS2_ADDR(func_002FC2C0());
    switch (*(int *)PS2_PTR((*(int *)((u8 *)PS2_PTR(iVar1) + 0x6AC) + 4))) {
    case 0:
        func_00373B60();
        break;
    case 1:
        func_003E0F30();
        if (func_003E17B0() < 2) {
            func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C55C))), 0x80, 1);
        }
        else {
            func_001A7DC0((char *)(((u8 *)PS2_PTR(*(ps2ptr *)g_0043C7DC))), 0x80, 1);
        }
        break;
    }
}
/* 0x003A9C20, 0xCF4 bytes. */
int func_003A9C20(void)
{
    int iStack_10;
    int iStack_20;
    int iStack_50;
    int iVar1;
    int iVar10;
    int iVar11;
    int iVar12;
    int iVar13;
    int iVar14;
    int iVar2;
    int iVar4;
    int iVar9;
    long long lVar6;
    long long lVar7;
    int uStack_30;
    int uVar3;
    int uVar5;
    unsigned long long uVar8;

    iVar1 = PS2_ADDR(func_0021A630());
    iVar2 = func_0036B8C0(0);
    lVar6 = func_0036B8C0(1);
    iVar9 = 0;
    iVar13 = 0;
    do {
        uVar3 = func_0036B9B0(iVar9);
        iVar9 = iVar9 + 1;
        iVar13 = iVar13 + (uVar3 & 0xFF);
    } while (iVar9 < 4);
    iVar9 = 0;
    iVar12 = 0;
    if (0 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668)) {
        do {
            iVar10 = 0;
            do {
                iVar4 = func_0035F6B0(iVar9, iVar10);
                iVar12 = iVar12 + iVar4;
                iVar10 = iVar10 + 1;
            } while (iVar10 < 5);
            iVar9 = iVar9 + 1;
        } while (iVar9 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668));
    }
    if ((iVar13 < 1) && (iVar12 < 1)) {
        iVar1 = 0;
    }
    else {
        iVar12 = 0;
        iVar13 = 0;
        iVar9 = 0;
        do {
            lVar7 = func_003637D0(0, iVar12);
            if ((lVar7 == 0) && (lVar7 = func_00362160(0, iVar12), lVar7 != 0x252)) {
                iVar10 = 0;
                do {
                    lVar7 = func_00362160(0, iVar12);
                    if ((lVar7 != 0x252) && (lVar7 = func_0036B940(0, iVar12), lVar7 == 0)) {
                        uVar3 = func_0036B4D0(0, iVar12, iVar10);
                        iVar9 = iVar9 + (uVar3 & 0xFF);
                    }
                    iVar10 = iVar10 + 1;
                } while (iVar10 < 9);
            }
            iVar12 = iVar12 + 1;
        } while (iVar12 < 8);
        if ((lVar6 < 8) && (lVar7 = func_0036B940(1, lVar6), lVar7 != 0)) {
            iVar12 = 0;
            do {
                uVar3 = func_0036B4D0(1, lVar6, iVar12);
                iVar12 = iVar12 + 1;
                iVar9 = iVar9 + (uVar3 & 0xFF);
            } while (iVar12 < 9);
        }
        iVar12 = 0;
        if (0 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668)) {
            do {
                iVar10 = func_0035F6B0(iVar12, 1);
                iVar13 = iVar13 + iVar10;
                iVar12 = iVar12 + 1;
            } while (iVar12 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668));
        }
        uVar3 = func_0036B9B0(0);
        uVar3 = uVar3 & 0xFF;
        if (iVar13 < 1) {
            iVar12 = 0;
        }
        else {
            iVar12 = iVar13;
        }
        if (iVar12 < 0x6FA) {
            if (iVar13 < 1) {
                iVar13 = 0;
            }
        }
        else {
            iVar13 = 0x6F9;
        }
        uVar5 = uVar3;
        if (uVar3 == 0) {
            uVar5 = 0;
        }
        if (uVar5 < 0x100) {
            if (uVar3 == 0) {
                uVar3 = 0;
            }
        }
        else {
            uVar3 = 0xFF;
        }
        if (iVar9 < 1) {
            iVar12 = 0;
        }
        else {
            iVar12 = iVar9;
        }
        if (iVar12 < 0x13) {
            if (iVar9 < 1) {
                iVar9 = 0;
            }
        }
        else {
            iVar9 = 0x12;
        }
        if (((int)(iVar13 + uVar3) < 1) || (iVar9 < (int)(iVar13 + uVar3))) {
            iStack_10 = (iVar9 + 1) * 0x32;
            if (iStack_10 < 0x385) {
                if (iStack_10 < 1) {
                    iStack_10 = 0;
                }
            }
            else {
                iStack_10 = 900;
            }
        }
        else {
            iStack_10 = (iVar9 + 2) * 100;
            if (iStack_10 < 0x7D1) {
                if (iStack_10 < 1) {
                    iStack_10 = 0;
                }
            }
            else {
                iStack_10 = 2000;
            }
        }
        iVar9 = 0;
        iVar12 = 0;
        iVar13 = 0;
        do {
            lVar7 = func_003637D0(0, iVar9);
            if (((lVar7 == 0) && (lVar7 = func_00362160(0, iVar9), lVar7 != 0x252)) &&
                  (lVar7 = func_0036B940(0, iVar9), lVar7 == 0)) {
                uVar3 = func_0036B6C0(0, iVar9);
                iVar13 = iVar13 + (uVar3 & 0xFF);
            }
            iVar9 = iVar9 + 1;
        } while (iVar9 < 8);
        if ((lVar6 < 8) && (lVar7 = func_0036B940(1, lVar6), lVar7 != 0)) {
            uVar3 = func_0036B6C0(1, lVar6);
            iVar13 = iVar13 + (uVar3 & 0xFF);
        }
        iVar9 = 0;
        if (0 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668)) {
            do {
                iVar10 = func_0035F6B0(iVar9, 0);
                iVar12 = iVar12 + iVar10;
                iVar9 = iVar9 + 1;
            } while (iVar9 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668));
        }
        uVar3 = func_0036B9B0(0);
        uVar3 = uVar3 & 0xFF;
        if (iVar12 < 1) {
            iVar9 = 0;
        }
        else {
            iVar9 = iVar12;
        }
        if (iVar9 < 0x6FA) {
            if (iVar12 < 1) {
                iVar12 = 0;
            }
        }
        else {
            iVar12 = 0x6F9;
        }
        uVar5 = uVar3;
        if (uVar3 == 0) {
            uVar5 = 0;
        }
        if (uVar5 < 0x100) {
            if (uVar3 == 0) {
                uVar3 = 0;
            }
        }
        else {
            uVar3 = 0xFF;
        }
        if (iVar13 < 1) {
            iVar9 = 0;
        }
        else {
            iVar9 = iVar13;
        }
        if (iVar9 < 0x13) {
            if (iVar13 < 1) {
                iVar13 = 0;
            }
        }
        else {
            iVar13 = 0x12;
        }
        if (((int)(iVar12 + uVar3) < 1) || (iVar13 < (int)(iVar12 + uVar3))) {
            iStack_20 = (iVar13 + 1) * 0x32;
            if (iStack_20 < 0x385) {
                if (iStack_20 < 1) {
                    iStack_20 = 0;
                }
            }
            else {
                iStack_20 = 900;
            }
        }
        else {
            iStack_20 = (iVar13 + 2) * 100;
            if (iStack_20 < 0x7D1) {
                if (iStack_20 < 1) {
                    iStack_20 = 0;
                }
            }
            else {
                iStack_20 = 2000;
            }
        }
        iVar13 = 0;
        iVar9 = 0;
        do {
            lVar7 = func_003637D0(0, iVar9);
            if (lVar7 == 0) {
                func_00362160(0, iVar9);
            }
            iVar9 = iVar9 + 1;
        } while (iVar9 < 8);
        iVar9 = 0;
        if (0 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668)) {
            do {
                iVar12 = 0;
                do {
                    iVar10 = func_0035F6B0(iVar9, iVar12);
                    iVar13 = iVar13 + iVar10;
                    iVar12 = iVar12 + 1;
                } while (iVar12 < 5);
                iVar9 = iVar9 + 1;
            } while (iVar9 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668));
        }
        if (iVar13 < 1) {
            iVar9 = 0;
        }
        else {
            iVar9 = iVar13;
        }
        if (iVar9 < 0x65) {
            if (iVar13 < 1) {
                iVar13 = 0;
            }
        }
        else {
            iVar13 = 100;
        }
        iStack_50 = 0;
        iVar9 = 0;
        do {
            uVar3 = func_0036B9B0(iVar9);
            iVar9 = iVar9 + 1;
            iStack_50 = iStack_50 + (uVar3 & 0xFF);
        } while (iVar9 < 4);
        if (iStack_50 < 0) {
            iStack_50 = iStack_50 + 3;
        }
        iStack_50 = iStack_50 >> 2;
        if (iStack_50 < 0x65) {
            if (iStack_50 < 1) {
                iStack_50 = 0;
            }
        }
        else {
            iStack_50 = 100;
        }
        iVar9 = 0;
        uStack_30 = 0;
        iVar12 = 0;
        iVar10 = 0;
        if (0 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668)) {
            do {
                iVar4 = 0;
                do {
                    uVar8 = func_00362320(iVar9);
                    uVar3 = func_0036B4D0(0, uVar8, iVar4);
                    iVar4 = iVar4 + 1;
                    iVar12 = iVar12 + (uVar3 & 0xFF);
                } while (iVar4 < 9);
                uVar8 = func_00362320(iVar9);
                uVar3 = func_0036B6C0(0, uVar8);
                iVar9 = iVar9 + 1;
                iVar10 = iVar10 + (uVar3 & 0xFF);
            } while (iVar9 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668));
        }
        iVar9 = 0;
        iVar4 = 0;
        iVar14 = 0;
        do {
            lVar7 = func_003637D0(0, iVar9);
            if (((lVar7 == 0) && (lVar7 = func_00362160(0, iVar9), lVar7 != 0x252)) &&
                  (lVar7 = func_0036B940(0, iVar9), lVar7 == 0)) {
                iVar11 = 0;
                do {
                    uVar3 = func_0036B4D0(0, iVar9, iVar11);
                    iVar11 = iVar11 + 1;
                    iVar4 = iVar4 + (uVar3 & 0xFF);
                } while (iVar11 < 9);
                uVar3 = func_0036B6C0(0, iVar9);
                iVar14 = iVar14 + (uVar3 & 0xFF);
            }
            iVar9 = iVar9 + 1;
        } while (iVar9 < 8);
        if ((lVar6 < 8) && (lVar7 = func_0036B940(1, lVar6), lVar7 != 0)) {
            iVar9 = 0;
            do {
                uVar3 = func_0036B4D0(1, lVar6, iVar9);
                iVar9 = iVar9 + 1;
                iVar4 = iVar4 + (uVar3 & 0xFF);
            } while (iVar9 < 9);
            uVar3 = func_0036B6C0(1, lVar6);
            iVar14 = iVar14 + (uVar3 & 0xFF);
        }
        if ((iVar12 == 0) && (iVar10 == 0)) {
            uStack_30 = 0x640;
        }
        if (iVar12 == 0) {
            uStack_30 = uStack_30 + 600;
        }
        if (iVar10 == 0) {
            uStack_30 = uStack_30 + 800;
        }
        if (iVar12 < iVar4) {
            uStack_30 = uStack_30 + 300;
        }
        if (iVar10 < iVar14) {
            uStack_30 = uStack_30 + 400;
        }
        iVar9 = *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668);
        iVar12 = 0;
        if (0 < iVar9) {
            do {
                uVar3 = *(u32 *)PS2_PTR((iVar12 * 0x48 + 0x669DEC));
                if (uVar3 == 0) {
                    uVar5 = 0;
                }
                else {
                    uVar5 = uVar3;
                }
                if (uVar5 < 10000) {
                    if (uVar3 == 0) {
                        uVar3 = 0;
                    }
                }
                else {
                    uVar3 = 9999;
                }
            } while ((uVar3 < 0x33) && (iVar12 = iVar12 + 1, iVar12 < iVar9));
        }
        if (iVar12 == iVar9) {
            uStack_30 = uStack_30 + 500;
        }
        if (uStack_30 < 0x1069) {
            if (uStack_30 == 0) {
                uStack_30 = 0;
            }
        }
        else {
            uStack_30 = 0x1068;
        }
        iVar12 = 0;
        iVar10 = 0;
        if (0 < iVar9) {
            do {
                iVar9 = func_0035F6B0(iVar12, 2);
                iVar10 = iVar10 + iVar9;
                iVar12 = iVar12 + 1;
            } while (iVar12 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668));
        }
        uVar3 = func_0036B9B0(1);
        iVar12 = 0;
        iVar9 = 0;
        do {
            lVar6 = func_0036B940(1, iVar12);
            if ((lVar6 == 0) && (lVar6 = func_00362160(1, iVar12), lVar6 != 0x252)) {
                uVar5 = func_0036B6C0(1, iVar12);
                iVar9 = iVar9 + (uVar5 & 0xFF);
            }
            iVar12 = iVar12 + 1;
        } while (iVar12 < 8);
        if ((iVar2 < 8) && (lVar6 = func_0036B940(0, iVar2), lVar6 != 0)) {
            uVar5 = func_0036B6C0(0, iVar2);
            iVar9 = iVar9 + (uVar5 & 0xFF);
        }
        if (((int)(iVar10 + (uVar3 & 0xFF)) < 5) || (iVar9 != 0)) {
            iVar9 = 0;
        }
        else {
            iVar9 = 200;
        }
        iVar10 = 0;
        iVar12 = 0;
        if (0 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668)) {
            do {
                iVar4 = func_0035F6B0(iVar10, 3);
                iVar12 = iVar12 + iVar4;
                iVar10 = iVar10 + 1;
            } while (iVar10 < *(int *)((u8 *)PS2_PTR(iVar1) + 0x1668));
        }
        iVar10 = 0;
        iVar1 = 0;
        do {
            lVar6 = func_00362160(1, iVar10);
            if ((lVar6 != 0x252) && (lVar6 = func_0036B940(1, iVar10), lVar6 == 0)) {
                iVar4 = 0;
                do {
                    uVar3 = func_0036B4D0(1, iVar10, iVar4);
                    iVar4 = iVar4 + 1;
                    iVar1 = iVar1 + (uVar3 & 0xFF);
                } while (iVar4 < 9);
            }
            iVar10 = iVar10 + 1;
        } while (iVar10 < 8);
        if ((iVar2 < 8) && (lVar6 = func_0036B940(0, iVar2), lVar6 != 0)) {
            iVar10 = 0;
            do {
                uVar3 = func_0036B4D0(0, iVar2, iVar10);
                iVar10 = iVar10 + 1;
                iVar1 = iVar1 + (uVar3 & 0xFF);
            } while (iVar10 < 9);
        }
        if ((iVar12 < 2) || (iVar1 != 0)) {
            iVar1 = 0;
        }
        else {
            iVar1 = 200;
        }
        iVar1 = iVar1 + iVar9 + uStack_30 + iStack_50 + iVar13 + iStack_10 + iStack_20;
        if (iVar1 < 1) {
            iVar2 = 0;
        }
        else {
            iVar2 = iVar1;
        }
        if (iVar2 < 0x20D1) {
            if (iVar1 < 1) {
                iVar1 = 0;
            }
        }
        else {
            iVar1 = 0x20D0;
        }
    }
    return iVar1;
}

/* A picked number (0x10 = none) and its byte, 6 per player. */
typedef struct {
    int v;
    u8 b;
    u8 pad5[3];
} PickPair;

/* The parts of the after-battle block (func_0021A630) read by func_003AC220. */
typedef struct {
    u8 pad0000[0x1668];
    int players;             /* +0x1668 */
    u8 pad166C[0x10];
    int count[26];           /* +0x167C */
    int count2[2];           /* +0x16E4 */
    PickPair pick[2][6];     /* +0x16EC */
} PickBlock;

#pragma push
#pragma opt_unroll_loops on
/* 0x003AC220, 0x120 bytes, matching. Packs each player's picked numbers (below 0x10) to the front of their
 * list; the count goes to +0x167C and +0x16E4. */
void func_003AC220(void)
{
    int k;
    int n;
    int i;
    PickBlock *s;
    PickPair t[2][6];

    s = (PickBlock *)func_0021A630();
    for (i = 0; i < s->players; i++) {
        n = 0;
        for (k = 0; k < 6; k++) {
            t[i][k].v = 0x10;
            t[i][k].b = 0;
        }
        for (k = 0; k < s->count[i]; k++) {
            PickPair *r = &s->pick[i][k];

            if (r->v < 0x10) {
                t[i][n].v = r->v;
                t[i][n].b = r->b;
                n++;
            }
        }
        s->count[i] = n;
        s->count2[i] = n;
        func_00118AC0((u32 *)s->pick[i], (u8 *)t[i], 0x30);
    }
}
#pragma pop

extern u8 g_007BAE94[];   /* entry list */

/* 0x003AF670, 0x254 bytes, matching. Settles the current entry of the list at 0x007BAE94 (state block
 * 0x007BAE70: +8 result, +0xC index, +0x10 count, +0x14/+0x18 counts, +0x1C, +0x20 flag) for the
 * player's clan, then steps to the next entry (2), or ends with 5 / 8. */
void func_003AF670(void)
{
    u32 me = func_00327D50();
    int e = ((int *)g_007BAE94)[*(int *)(g_007BAE70 + 0xC)];
    int who = *(int *)(g_007BAE70 + 0x0);
    u8 *rec = func_00329860();
    int r;

    switch (*(int *)(g_007BAE70 + 0x8)) {
    case 0:
        func_002F9130(me, *(int *)(g_007BAE70 + 0x1C) / 10);
        func_0039F960();
        func_0032E910(e);
        r = func_00330650(6);
        if (r != -1)
            func_0030E390(5, e, r, -1, 0, 0);
        if (func_00309A10(e, who) == 0)
            *(int *)(g_007BAE70 + 0x20) = 1;
        ((int *)(g_007BAE70 + 0x3C))[(*(int *)(g_007BAE70 + 0x14))++] = e;
        *(int *)(g_007BAE70 + 0x18) = *(int *)(g_007BAE70 + 0x18) - 1;
        break;
    case 1:
        func_003097D0(e);
        break;
    case 2:
        func_0030E390(4, e, -1, -1, 0, 0);
        if (*(short *)(rec + 0x18) < 0xFFFF)
            *(short *)(rec + 0x18) = *(short *)(rec + 0x18) + 1;
        break;
    }
    *(int *)(g_007BAE70 + 0x8) = 4;
    func_003DB480(0xD, 2);
    if (++*(int *)(g_007BAE70 + 0xC) >= *(int *)(g_007BAE70 + 0x10)) {
        *(int *)(g_007BAE70 + 0xC) = 0;
        if (*(int *)(g_007BAE70 + 0x14) != 0
            && (*(int *)(g_007BAE70 + 0x20) != 0 || (int)func_00327E50() < func_002FB430(me)))
            func_003AE8E0(5);
        else
            func_003AE8E0(8);
    } else {
        func_003AE8E0(2);
    }
}

extern u8 g_00500700[][0x88];            /* the controllers */
#define PAD_READY_N(n) ((g_00500700[n][0x64] & 1) ? (g_00500700[n][0x65] & 1) == 1 : 0)

/* 0x003DFAB0, 0x2CC bytes, matching. Steps window `w`'s opening for controller `port` (+0x30 step: 0
 * opening, +0x34 size grows by 8 up to +0x38 with a tick every other frame, 1 shows the +0x54
 * parts, 2 open); circle finishes the opening. Returns 1 when circle is pressed on an open window. */
int func_003DFAB0(u8 *w, int port)
{
    int b;
    int i;
    int v;

    {
        u8 *pd = g_00500700[port];

        b = (unsigned short)(((pd[0x64] & 1) ? (pd[0x65] & 1) == 1 : 0) ? *(u16 *)(g_0050074C + port * 0x88) : 0);
    }
    if (*(int *)(w + 0x30) == 0) {
        if (!(*(int *)(w + 0x34) < *(int *)(w + 0x38))) {
            if (*(int *)(w + 0x40) != 0) {
                func_0023AD10(7, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(w + 0x30) = 1;
                for (i = 0; i < *(int *)(w + 0x54); i++)
                    func_002C5AC0(1.0f, w + i * 0x18, 0x80, 0x80, 0, 0);
            } else {
                *(int *)(w + 0x30) = 2;
            }
        } else {
            if (w[0x3C] % 2 == 0)
                func_0023AD10(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            {
                int m = *(int *)(w + 0x38);

                v = *(int *)(w + 0x34) + 8;
                *(int *)(w + 0x34) = m < v ? m : v;
            }
            w[0x3C] = (w[0x3C] + 1) % 2;
        }
    } else if (*(int *)(w + 0x30) == 1) {
        g_00772674[0] = 0x40;
        g_00772674[1] = 0x40;
        g_00772674[2] = 0;
        *(u32 *)(g_00772674 + 0x4) = 0;
        *(int *)(w + 0x30) = 2;
    }
    if (b & 0x40) {
        if (*(int *)(w + 0x30) == 0) {
            *(int *)(w + 0x34) = *(int *)(w + 0x38);
            if (*(int *)(w + 0x40) != 0) {
                func_0023AD10(7, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(w + 0x30) = 1;
                for (i = 0; i < *(int *)(w + 0x54); i++)
                    func_002C5AC0(1.0f, w + i * 0x18, 0x80, 0x80, 0, 0);
            } else {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                *(int *)(w + 0x30) = 2;
            }
        } else if (*(int *)(w + 0x30) == 2) {
            return 1;
        }
    }
    return 0;
}

extern u8 g_0041D820[];   /* officer slot tables */
extern u8 g_0041D850[];
extern u8 g_0041D870[];
extern u8 g_0041D890[];

/* Picks an officer of a list for a slot of side `s`, by a slot table of `m` entries. */
#ifdef SW2E_PC
#define PICK_OFFICER(s, k, l, n, lv, t, m) func_003EA880(s, k, l, n, lv, PS2_ADDR(t), m)
#else
#define PICK_OFFICER(s, k, l, n, lv, t, m) func_003EA880(s, k, l, n, lv, t, m)
#endif

/* 0x003EC970, 0x2B0 bytes, matching. Sets up the forces of challenge battle 0xD: side 0 (clan
 * func_003EA160, officer slots 1-7 from table 0x0041D820), side 1 (fixed leaders 0x10, 0xE, 0xF,
 * slots 3-6 from table 0x0041D850); side 0's officers 0xB5 get flag 1; then both clans' leaders. */
void func_003EC970(void)
{
    int list0[28];
    int n0;
    int i;
    int n1;
    int list1[28];
    int *st;
    int c0;
    int c1;

    st = func_003EA000();
    c0 = func_003EA160();
    n0 = func_003EAB60(c0, list0);
    c1 = func_003EA0E0();
    n1 = func_003EAB60(c1, list1);
    func_0030CF90(0, 0, st[2]);
    PICK_OFFICER(0, 1, list0, n0, 1000, g_0041D820, 9);
    PICK_OFFICER(0, 2, list0, n0, 1000, g_0041D820, 9);
    PICK_OFFICER(0, 3, list0, n0, 500, g_0041D820, 9);
    PICK_OFFICER(0, 4, list0, n0, 500, g_0041D820, 9);
    PICK_OFFICER(0, 5, list0, n0, 500, g_0041D820, 9);
    PICK_OFFICER(0, 6, list0, n0, 1000, g_0041D820, 9);
    PICK_OFFICER(0, 7, list0, n0, 500, g_0041D820, 9);
    func_0030CF90(1, 0, 0x10);
    func_0030CF90(1, 1, 0xE);
    func_0030CF90(1, 2, 0xF);
    PICK_OFFICER(1, 3, list1, n1, 500, g_0041D850, 6);
    PICK_OFFICER(1, 4, list1, n1, 500, g_0041D850, 6);
    PICK_OFFICER(1, 5, list1, n1, 500, g_0041D850, 6);
    PICK_OFFICER(1, 6, list1, n1, 1000, g_0041D850, 6);
    for (i = 0; i < 8; i++) {
        if (func_003620E0(0, i) == 0xB5)
            func_00362840(0, i, 1);
    }
    func_00362990(0, func_002F8E50(c0));
    func_00362990(1, func_002F8E50(c1));
    func_003EAA50(0xD);
}

/* 0x003ED040, 0x2D0 bytes, matching. Sets up the forces of challenge battle 0xC: side 0 (clan
 * func_003EA0E0, officer slots 1-7 from table 0x0041D890), side 1 (fixed leaders 0x11, 0x13, 0xB5,
 * slots 3-7 of clan func_003EA160 from table 0x0041D870); side 1's officers 0xB5 get flag 1; then
 * both clans' leaders. */
void func_003ED040(void)
{
    int list0[28];
    int n0;
    int i;
    int n1;
    int list1[28];
    int *st;
    int c0;
    int c1;

    st = func_003EA000();
    c0 = func_003EA160();
    n0 = func_003EAB60(c0, list0);
    c1 = func_003EA0E0();
    n1 = func_003EAB60(c1, list1);
    func_0030CF90(0, 0, st[2]);
    PICK_OFFICER(0, 1, list1, n1, 1000, g_0041D890, 9);
    PICK_OFFICER(0, 2, list1, n1, 1000, g_0041D890, 9);
    PICK_OFFICER(0, 3, list1, n1, 500, g_0041D890, 9);
    PICK_OFFICER(0, 4, list1, n1, 500, g_0041D890, 9);
    PICK_OFFICER(0, 5, list1, n1, 500, g_0041D890, 9);
    PICK_OFFICER(0, 6, list1, n1, 1000, g_0041D890, 9);
    PICK_OFFICER(0, 7, list1, n1, 500, g_0041D890, 9);
    func_0030CF90(1, 0, 0x11);
    func_0030CF90(1, 1, 0x13);
    func_0030CF90(1, 2, 0xB5);
    PICK_OFFICER(1, 3, list0, n0, 500, g_0041D870, 6);
    PICK_OFFICER(1, 4, list0, n0, 500, g_0041D870, 6);
    PICK_OFFICER(1, 5, list0, n0, 500, g_0041D870, 6);
    PICK_OFFICER(1, 6, list0, n0, 1000, g_0041D870, 6);
    PICK_OFFICER(1, 7, list0, n0, 500, g_0041D870, 6);
    for (i = 0; i < 8; i++) {
        if (func_003620E0(1, i) == 0xB5)
            func_00362840(1, i, 1);
    }
    func_00362990(0, func_002F8E50(c1));
    func_00362990(1, func_002F8E50(c0));
    func_003EAA50(0xC);
}

/* 0x003F0630, 0x1CC bytes, matching. Draws the eleven-entry list box of layer `z` with the entry `cur` lit,
 * the entries' names from sprite bank `bank` (a PS2 address). */
void func_003F0630(int bank, int cur, int z)
{
    int i;
    int a;                          /* the entry box's y */
    int y;                          /* its name's y */
    int v;                          /* the name's row in the bank */
    u8 *q;

    q = func_00105410();
    *(unsigned long long *)(q + 0x18) = 0x3F80000030000000;
    *(unsigned long long *)(q + 0x20) = (long long)(-0xE00 / g_70000154 + 0x8000) << 0x10 | 0xFFFE00007000;
    *(unsigned long long *)(q + 0x28) = (long long)(0xE00 / g_70000154 + 0x8000) << 0x10 | 0xFFFE00009000;
    func_001054B0(q, z);
    func_002C7310(0xA8, 0x3C, 0, 0xA6, 0x116, 0x80, z);
    for (i = 0, a = 0x44, y = 0x42, v = 0; i < 0xB; i++, a += 0x18, y += 0x18, v += 0x18) {
        if (i == cur)
            func_002C8500(0xB0, a, 0, 0x96, 0x18, 0x80, z);
        else
            func_002C80A0(0xB0, a, 0, 0x96, 0x18, 0x80, z);
        func_001ABEA0((u8 *)PS2_PTR(bank), 0x14B, 0xD7, y, 0, 0x48, 0x18, 0, v, 0x48, 0x18, 0x80, 1, 0);
    }
}
