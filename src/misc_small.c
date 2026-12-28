/*
 * misc_small.c - small functions from several modules: the trail effect's VU1 matrices, the
 * scenario's base guard lookup, a random tactic comment and an effect model step.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MISC_SMALL_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define RANDOM_NEXT() (*(u32 *)PS2_PTR(0x7000015C) = *(u32 *)PS2_PTR(0x7000015C) * 0x41C64E6D + 0x3039)

#ifdef SW2E_PC                /* the camera */
extern ps2ptr g_0045D2C0_a;
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#endif

extern u8 g_00400870[];                   /* its microprogram */

static inline u32 *put2(u32 *p, u32 a, u32 b)
{
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* 0x00208470, 0xC0 bytes, matching. Appends to the VIF packet `p` a call of the microprogram at 0x400870
 * and an upload of the two matrices of the current camera (0x45D2C0: +0x100 then +0xC0) to VU1
 * address 0, then an end of DMA list (0x14000000 = MSCAL?). Returns the next free word. */
u32 *func_00208470(u32 *p)
{
    u32 *q, *r;

    p = put2(p, 0x50000000, PS2_ADDR(&g_00400870));
    p = put2(p, 0x11000000, 0);
    p = put2(p, 0x10000008, 0);
    p = put2(p, 0x11000000, 0x6C080000);
    q = p + 0x10;
    m4_copy(p, g_0045D2C0 + 0x100);
    r = q + 0x10;
    m4_copy(q, g_0045D2C0 + 0xC0);
    r[0] = 0x10000000;
    r[1] = 0;
    r[2] = 0;
    r[3] = 0x14000000;
    return r + 4;
}

/* The scenario's objects: how many (4 more than used) and their 0x20-byte records. */
typedef struct {
    ps2ptr n, list, cmds;                    /* (PS2 addresses) */
} ScObjList;
extern ScObjList g_005BA7C4;
extern u8 g_00693970[];                      /* the officers' 0x88-byte records */

/* Whether flags `f` say an officer is on the field and free, as 0 or 1. */
static inline int on_field_free(u32 f)
{
    int ok = 0;

    if ((f & 1) != 0) {
        if ((!((f & 0x8C40002) ? 1 : 0)) != 0)
            ok = 1;
    }
    return ok;
}

static inline u8 has_officer(u16 id)
{
    return id != 0x1AD;
}

/* 0x001EE150, 0xB8 bytes, matching. The first scenario object of kind 0x215 (base guard?) whose officer
 * (+0x14, 0x1AD: none) is on the field (flag 1 of +0x80) and free (none of 0x8C40002): returns
 * that officer's record (0x693970 + i * 0x88), else `o`. */
u8 *func_001EE150(u8 *o)
{
    u32 i;
    ScObjList *l = (void *)&g_005BA7C4;
    u32 n = *(int *)PS2_PTR(l->n) - 4;
    u16 *s = (u16 *)PS2_PTR(l->list);

    for (i = 0; i < n; i++, s += 0x10) {
        if (s[0] == 0x215 && has_officer(s[10])) {
            u8 *rec = g_00693970 + s[10] * 0x88;

            if (on_field_free(*(u32 *)(rec + 0x80))) {
                o = rec;
                break;
            }
        }
    }
    return o;
}


/* 0x0036EB40, 0xC8 bytes, matching. Now and then (3 in 100) a battle comment about the tactics of side `s`:
 * one of the up to 20 candidates listed by func_00352FE0 picked at random, its text
 * (func_0034EC80) queued by func_0036E8D0. `k` is not read. */
void func_0036EB40(u32 s, u32 k)
{
    u32 list[20];
    u32 n;
    int at;

    RANDOM_NEXT();
    if ((*(u32 *)PS2_PTR(0x7000015C) >> 16 & 0xFFFF) % 100 >= 3)
        return;
    n = func_00352FE0(func_0035D5A0((int)s), list, 0x14);
    if (n == 0)
        return;
    if (n != 0) {
        RANDOM_NEXT();
        at = (*(u32 *)PS2_PTR(0x7000015C) >> 16 & 0xFFFF) % n;
    } else {
        at = 0;
    }
    func_0036E8D0(func_0034EC80((int)list[at]));
}


