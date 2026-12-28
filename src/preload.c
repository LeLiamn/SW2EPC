/*
 * preload.c - lists of resources to keep loaded (by kind: units, motions, weapons, items) and the
 * packed-file decoder used for them (an LZ scheme with four window sizes). Original file name
 * unknown; it sits among the title screen's code (parts of 0x00279380-0x0027A030).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_PRELOAD_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern u8 g_0076F650[0x40];              /* units to keep (bit 7 kept, bit 6 forced; 0xFF free) */
extern u8 g_0076F690[0x6A];              /* motion packs to keep (bit 7 forced) */
extern u8 g_0076F6FA[0x8D];              /* weapons to keep */
extern u8 g_0076F787[4];                 /* items to keep */
extern u8 g_0076F790[0x30];
/* The four keep lists above as one object (the game reaches them through one base). */
typedef struct {
    u8 units[0x40];
    u8 motions[0x6A];
    u8 weapons[0x8D];
    u8 items[4];
} KeepLists;
extern KeepLists g_0076F650_k[];
extern u8 g_0043FDB0[][0x10];
extern u16 g_0045CE30[3];                /* (small data) the weapon model kinds */

void func_002A7CE0(void);

#pragma push
#pragma opt_unroll_loops on
/* 0x00279240, 0x138 bytes, matching. Clears the keep lists (all free), then 0x001BC540. */
void func_00279240(void)
{
    KeepLists *kl = g_0076F650_k;
    int i;

    func_00118850((u8 *)kl, 0x13B);
    for (i = 0; i < 0x40; i++)
        kl->units[i] = 0xFF;
    for (i = 0; i < 0x6A; i++)
        kl->motions[i] = 0xFF;
    for (i = 0; i < 0x8D; i++)
        kl->weapons[i] = 0xFF;
    for (i = 0; i < 4; i++)
        kl->items[i] = 0xFF;
    func_001BC540();
}
#pragma pop

/* 0x00279380, 0xC8 bytes, matching. Keeps unit `k` loaded (`how` 0: kept, 1: kept and forced). */
int func_00279380(u32 k, int how)
{
    KeepLists *kl = g_0076F650_k;
    int i;

    for (i = 0; i < 0x40; i++) {
        u8 *p = &kl->units[i];

        if (k == (*p & 0x3F)) {
            if (how < 2) {
                *p |= 0x80;
                if (how == 1)
                    *p |= 0x40;
            }
            return 1;
        }
    }
    for (i = 0; i < 0x40; i++) {
        u8 *p = &kl->units[i];

        if (*p == 0xFF) {
            *p = k;
            if (how < 2) {
                *p |= 0x80;
                if (how == 1)
                    *p |= 0x40;
            }
            return 1;
        }
    }
    return 0;
}

/* Officer kinds folded into the motion pack of their group. */
static inline int motion_group(int k)
{
    if (k <= 0x19)
        return k;
    if (k >= 0x3E && k < 0x49)
        return 0x26;
    if (k >= 0x49 && k < 0x54)
        return 0x2A;
    if (k >= 0x54 && k < 0x5D)
        return 0x20;
    if (k >= 0x5D && k < 0x68)
        return 0x21;
    return k;
}

/* 0x00279450, 0x148 bytes, matching. Keeps motion pack `k` loaded (officer kinds folded into their
 * groups; `forced` marks it). */
int func_00279450(int k, int forced)
{
    KeepLists *kl = g_0076F650_k;
    int i;

    if (forced == 0)
        k = motion_group(k);
    if (k == 0x2D)
        forced = 1;
    for (i = 0; i < 0x6A; i++) {
        u8 *p = &kl->motions[i];

        if (k == (*p & 0x7F)) {
            if (forced != 0)
                *p |= 0x80;
            return 1;
        }
    }
    for (i = 0; i < 0x6A; i++) {
        u8 *p = &kl->motions[i];

        if (*p == 0xFF) {
            *p = k;
            if (forced != 0)
                *p |= 0x80;
            return 1;
        }
    }
    return 0;
}

/* 0x002795A0, 0x78 bytes, matching. Keeps weapon `k` loaded. */
int func_002795A0(u32 k)
{
    KeepLists *kl = g_0076F650_k;
    int i;

    for (i = 0; i < 0x8D; i++) {
        if (k == kl->weapons[i])
            return 1;
    }
    for (i = 0; i < 0x8D; i++) {
        u8 *p = &kl->weapons[i];

        if (*p == 0xFF) {
            *p = k;
            return 1;
        }
    }
    return 0;
}

/* 0x00279620, 0x78 bytes, matching. Keeps item `k` loaded. */
int func_00279620(u32 k)
{
    KeepLists *kl = g_0076F650_k;
    int i;

    for (i = 0; i < 4; i++) {
        if (k == kl->items[i])
            return 1;
    }
    for (i = 0; i < 4; i++) {
        u8 *p = &kl->items[i];

        if (*p == 0xFF) {
            *p = k;
            return 1;
        }
    }
    return 0;
}

/* A list entry: bit 7 kept, bit 6 forced, the unit below. */
static inline int is_kept(u8 v)
{
    return (v & 0x80) ? 1 : 0;
}
static inline int is_forced(u8 v)
{
    return (v & 0x40) ? 1 : 0;
}
static inline int unit_of(u8 v)
{
    return v & 0x3F;
}
/* 0x002796A0, 0x208 bytes, matching. Loads everything on the lists at once and sets it up (as
 * 0x002798B0 then 0x00279A10, without waiting): units (forced ones of the players' sides with
 * their colours), motion packs, weapons (for each weapon model kind), items; then the lists are
 * cleared. (The int flags of the weapon loaders pass through their pointer parameters.) */
void func_002796A0(int a)
{
    KeepLists *kl = g_0076F650_k;
    int i, j, unit;

    for (i = 0; i < 0x40; i++) {
        u8 v = kl->units[i];

        if (v != 0xFF) {
            int kept = is_kept(v);
            int forced = is_forced(v);
            u32 c;

            unit = v & 0x3F;
            c = 0;

            if (kept) {
                if (forced) {
                    int s = func_00363720(1);
                    if (s < 0x1C)
                        c = func_00328B00(s);
                } else {
                    int s = func_00363720(0);
                    if (s < 0x1C)
                        c = func_00328B00(s);
                }
            }
            func_001BD180(unit, a, 1, c);
            func_001BD2C0(unit);
        }
    }
    for (i = 0; i < 0x6A; i++) {
        u8 v = kl->motions[i];

        if (v != 0xFF) {
            int on = is_kept(v);
            int pack = v & 0x7F;

            func_0017C6D0(pack, on, 1);
            func_0017C7D0(pack);
        }
    }
    for (i = 0; i < 0x8D; i++) {
        if (kl->weapons[i] != 0xFF)
            func_0016CFB0(kl->weapons[i], PS2_PTR(1));
    }
    func_001BE030();
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 0x8D; i++) {
            if (kl->weapons[i] != 0xFF)
                func_0016D060(kl->weapons[i], (void *)PS2_PTR((short)g_0045CE30[j]), PS2_PTR(1));
        }
    }
    for (i = 0; i < 4; i++) {
        if (kl->items[i] != 0xFF)
            func_002A7AF0(kl->items[i], 1);
    }
    func_002A7BF0();
    func_00279240();
}

/* 0x002798B0, 0x158 bytes, matching. Asks for everything on the lists to be loaded. */
void func_002798B0(int a)
{
    int i;
    u32 c = 0;                                        /* (kept from one unit to the next) */
    KeepLists *kl = g_0076F650_k;

    for (i = 0; i < 0x40; i++) {
        u8 *p = &kl->units[i];

        if (*p != 0xFF) {
            if (func_0032E7B0() != 0) {               /* Empire mode: the officer's costume */
                c = 0;
                if (*p < 0x1C)
                    c = func_00328B00(*p);
            }
            func_001BD180(*p, a, 0, c);
        }
    }
    for (i = 0; i < 0x6A; i++) {
        u8 v = kl->motions[i];

        if (v != 0xFF)
            func_0017C6D0(v & 0x7F, (v & 0x80) != 0, 0);
    }
    for (i = 0; i < 0x8D; i++) {
        if (kl->weapons[i] != 0xFF)
            func_0016CFB0(kl->weapons[i], 0);
    }
    for (i = 0; i < 4; i++) {
        if (kl->items[i] != 0xFF)
            func_002A7AF0(kl->items[i], 0);
    }
}

/* 0x00279A10, 0x104 bytes, matching. Sets up what was loaded. */
void func_00279A10(void)
{
    KeepLists *kl = g_0076F650_k;
    int i, j;

    for (i = 0; i < 0x40; i++) {
        if (kl->units[i] != 0xFF)
            func_001BD2C0(kl->units[i]);
    }
    for (i = 0; i < 0x6A; i++) {
        if (kl->motions[i] != 0xFF)
            func_0017C7D0(kl->motions[i] & 0x7F);
    }
    func_001BE030();
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 0x8D; i++) {
            if (kl->weapons[i] != 0xFF)
                func_0016D060(kl->weapons[i], (void *)PS2_PTR((short)g_0045CE30[j]), 0);
        }
    }
    func_002A7BF0();
    func_00279240();
}

/* 0x00279B20, 0x3C bytes, matching. */
void func_00279B20(void)
{
    func_001BD540();
    func_0017C970();
    func_001BE040();
    func_002A7CE0();
    func_00279240();
}

/* Decodes packed file `src` into `out` with a window of `bits` bits: 64-bit flag words from +0x10
 * (bit set: a literal byte, clear: a back reference of 16 bits, length in its top bits + 3,
 * 0 ends). */
static inline void unpack(u8 *src, u8 *out, int bits)
{
    u16 *refs;
    u64 mask;
    u64 *flags;
    int win;
    int n;
    u8 *base;
    u8 *lits;

    flags = (u64 *)(src + 8);
    mask = 0;
    base = out;
    refs = (u16 *)(src + (*(u32 *)(src + 8) & ~3));
    lits = src + (*(u32 *)(src + 0xC) & ~3);
    n = 0;
    win = (1 << bits) - 1;

    for (;;) {
        u16 r;
        u8 *from;
        int len;

        mask >>= 1;
        if (mask == 0) {
            mask = 0x8000000000000000ULL;
            flags++;
        }
        if ((*flags & mask) != 0) {
            n++;
            *out++ = *lits++;
            continue;
        }
        r = *refs;
        if ((r & win) == 0)
            return;
        from = base + ((n & ~win) + (r & win) - 1);
        if ((n & win) < (r & win))
            from -= win + 1;
        len = (r >> bits) + 3;
        refs++;
        n += len;
        for (; len != 0; len--)
            *out++ = *from++;
    }
}

/* 0x00279B60, 0xF0 bytes. Unpacks with a 1 KB window. */
void func_00279B60(u8 *src, u8 *out)
{
    unpack(src, out, 10);
}

/* 0x00279C50, 0xF0 bytes. With a 2 KB window. */
void func_00279C50(u8 *src, u8 *out)
{
    unpack(src, out, 11);
}

/* 0x00279D40, 0xF0 bytes. With a 4 KB window. */
void func_00279D40(u8 *src, u8 *out)
{
    unpack(src, out, 12);
}

/* 0x00279E30, 0xF0 bytes. With an 8 KB window. */
void func_00279E30(u8 *src, u8 *out)
{
    unpack(src, out, 13);
}

/* 0x00279F20, 0x84 bytes, matching. Unpacks packed file `src` (window kind at +0). The original never sets
 * a result: its caller func_00279FB0 returns the v0 left by the block allocation (`out`), so the
 * PC build returns `out`. */
u8 *func_00279F20(int *src, u8 *out)
{
    switch (*src) {
    case 0:
        func_00279B60((u8 *)src, out);
        break;
    case 1:
        func_00279C50((u8 *)src, out);
        break;
    case 2:
        func_00279D40((u8 *)src, out);
        break;
    case 3:
        func_00279E30((u8 *)src, out);
        break;
    }
#ifdef SW2E_PC
    return out;
#endif
}

/* 0x00279FB0, 0x38 bytes, matching. Unpacks it into a new block (size at +4); the block. */
u8 *func_00279FB0(int *src)
{
    return func_00279F20(src, func_00102DB0(0x10, *(u32 *)((u8 *)src + 4)));
}

/* 0x00279FF0, 0x14 bytes, matching. */
u8 *func_00279FF0(int k)
{
    return g_0043FDB0[k];
}

/* 0x0027A010, 0x24 bytes, matching. */
void func_0027A010(void)
{
    func_00118850(g_0076F790, 0x30);
}
