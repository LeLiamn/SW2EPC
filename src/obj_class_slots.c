/*
 * obj_class_slots.c - small handlers reached only through code-address tables: battle object
 * class records (start / release / step / draw, 0x0043D4E0, 0x00442880-0x00442A0C), one map
 * object kind's step (0x0043FE40 kind 5), an Empire group choice (0x0045D050) and a unit test
 * callback (0x0034AFA0).
 *
 * Battle object (field_particles.c, 0x002456F0): +0x10 the class's record (PS2 address), +0x14
 * the map object (PS2 address). A class start gets (object, argument) and returns its record
 * (0 = refused); release gets the object; step gets (dt in f12, object) and returns 1 when done.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_OBJ_CLASS_SLOTS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float fabsf(float x);

#define W32(a) (*(u32 *)PS2_PTR(a))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(float *)((u8 *)(p) + (o)))

/* (small data) free lists of class records */
extern u32 g_0045D4E8;                   /* small class records (link +0) */
extern u32 g_0045D600, g_0045D604, g_0045D608, g_0045D60C, g_0045D614;
#define FREE_NODES g_0045D4E8

/* The battle object's map object. */
static inline u8 *map_object(u8 *o)
{
    return (u8 *)PS2_PTR(U32(o, 0x14));
}

/* Gives the object's record back to a free list whose link is at `link` in the record. */
static inline void release_record(u8 *o, u32 *list, u32 link)
{
    u32 rec = U32(o, 0x10);

    U32(PS2_PTR(rec), link) = *list;
    *list = rec;
}

/* 0x00246B70, 0x38 bytes, matching. Class start (record 0x0043D4E0): takes a small record from the free
 * list 0x0045D4E8 (link cleared, +4 cleared) and clears bit 0x02 of the map object's flags
 * +0x69 (hidden?). Returns the record, 0 when none is free. */
u32 func_00246B70(u8 *o, int arg)
{
    u32 n = FREE_NODES;

    (void)arg;
    if (n != 0) {
        FREE_NODES = U32(PS2_PTR(n), 0);
        U32(PS2_PTR(n), 4) = 0;
    }
    if (n != 0)
        map_object(o)[0x69] &= 0xFD;
    return n;
}

/* 0x00246BB0, 0x24 bytes, matching. Class release (record 0x0043D4E0): sets bit 0x02 of the map object's
 * flags again and gives the record back to the free list 0x0045D4E8. */
void func_00246BB0(u8 *o)
{
    map_object(o)[0x69] |= 0x02;
    release_record(o, &FREE_NODES, 0);
}

/* 0x00246BE0, 0x3C bytes, matching. Class step (record 0x0043D4E0): the record's time +4 grows by 0.02
 * each step (dt is not used); done (1) once it reaches 0.5. */
int func_00246BE0(float dt, u8 *o)
{
    u8 *rec = (u8 *)PS2_PTR(U32(o, 0x10));

    (void)dt;
    F32(rec, 4) = F32(rec, 4) + 0.02f;
    return F32(rec, 4) >= 0.5f;
}

/* 0x00246C20, 0x14 bytes, matching. Class start (record 0x0043D4F0, no step): sets bit 0x02 of the map
 * object's flags. The original never writes v0: the caller (0x002456F0) has just loaded this
 * function's address into v0 for its jalr, so the "record" returned is that address (non-zero:
 * the start never fails; the release does not use it). */
u32 func_00246C20(u8 *o, int arg)
{
    (void)arg;
    map_object(o)[0x69] |= 0x02;
#ifdef SW2E_PC
    return 0x00246C20;   /* the PS2 build leaves v0 as the caller loaded it */
#endif
}

/* 0x00246C40, 0x14 bytes, matching. Class release (record 0x0043D4F0): clears bit 0x02 of the map object's
 * flags again. */
void func_00246C40(u8 *o)
{
    map_object(o)[0x69] &= 0xFD;
}

extern u8 g_00799410[];                  /* the map's path records, 0x10 bytes each */

/* |x| (inline assembly in the original, not moved by the scheduler). */
#ifndef SW2E_PC
static inline float f_abs_v(float x)
{
    asm volatile { abs.s x, x }
    return x;
}
#else
#define f_abs_v(x) fabsf(x)
#endif

/* 0x002BEBC0, 0x94 bytes, matching. Step of map object kind 5 (kind record 0x0043FF30, +0x18), the one
 * moving along the map's path records (0x00799410, 0x10 bytes each, loaded by 0x002BEAE0).
 * `a` is a running action (obj_action.c: +4 time, +9 argument, +0xA path record): arguments 0
 * and 2 use the record's +8 speed, 1 and 3 (and others) its +0xC; done (1) once |time x speed|
 * reaches |record +4|. */
int func_002BEBC0(u8 *a)
{
    u8 *rec;
    int forward;
    float speed;

    switch (a[9]) {
    case 0:
    case 2:
        forward = 1;
        break;
    case 1:
    case 3:
        forward = 0;
        break;
    default:
        forward = 0;
        break;
    }
    rec = g_00799410 + a[10] * 0x10;
    if (forward != 0)
        speed = F32(rec, 8);
    else
        speed = F32(rec, 0xC);
    return f_abs_v(F32(a, 4) * speed) >= f_abs_v(F32(rec, 4));
}

/* 0x002DBCC0, 0x14 bytes, matching. Class release (record 0x00442880, tumbling pieces): the piece record
 * goes back to the free list 0x0045D614 (link +0). */
void func_002DBCC0(u8 *o)
{
    release_record(o, &g_0045D614, 0);
}

extern u8 g_00412B50[];                  /* 0x50-byte entries */

/* 0x002DC600, 0x50 bytes, matching. Class step (record 0x004428A0): adds `dt` to the record's time +4;
 * done (1) once it reaches the limit +0x58 of entry (record byte +0xD) - 1 of the 0x50-byte
 * table at 0x00412B50. */
int func_002DC600(float dt, u8 *o)
{
    u8 *rec = (u8 *)PS2_PTR(U32(o, 0x10));
    u32 k = (u8)(rec[0xD] - 1);
    float t = F32(rec, 4) + dt;

    F32(rec, 4) = t;
    return t >= *(float *)(g_00412B50 + k * 0x50 + 0x58);
}

/* 0x002DCE00, 0x14 bytes, matching. Class release (record 0x004428C0, thrown parts): the record goes back
 * to the free list 0x0045D60C (link +0). */
void func_002DCE00(u8 *o)
{
    release_record(o, &g_0045D60C, 0);
}

/* 0x002DD8B0, 0x14 bytes, matching. Class release (record 0x004428E0, tipping object): the record goes
 * back to the free list 0x0045D608 (link +0xDC). */
void func_002DD8B0(u8 *o)
{
    release_record(o, &g_0045D608, 0xDC);
}

/* 0x002DE5B0, 0x14 bytes, matching. Class release (record 0x00442910, second tipping class): the record
 * goes back to the free list 0x0045D604 (link +0xBC). */
void func_002DE5B0(u8 *o)
{
    release_record(o, &g_0045D604, 0xBC);
}

/* 0x002DE980, 0x4C bytes, matching. Class start (record 0x00442950, shaking object?): takes a small
 * record from the free list 0x0045D4E8 (link cleared, +4 cleared), clears the map object's
 * flag bits 0x07 (+0x69) and sets its byte +0x68 to 1. Returns the record, 0 when none is
 * free. */
u32 func_002DE980(u8 *o, int arg)
{
    u32 n = FREE_NODES;
    u8 *m;

    (void)arg;
    if (n != 0) {
        FREE_NODES = U32(PS2_PTR(n), 0);
        U32(PS2_PTR(n), 4) = 0;
    }
    if (n == 0)
        return 0;
    m = map_object(o);
    m[0x69] &= 0xF8;
    map_object(o)[0x68] = 1;
    return n;
}

/* 0x002DE9D0, 0x24 bytes, matching. Class release (record 0x00442950): sets the map object's flag bits
 * 0x07 again and gives the record back to the free list 0x0045D4E8. */
void func_002DE9D0(u8 *o)
{
    map_object(o)[0x69] |= 0x07;
    release_record(o, &FREE_NODES, 0);
}

/* 0x002DED50, 0x14 bytes, matching. Class start (record 0x00442960, no step): sets the map object's flag
 * bits 0x07. Like 0x00246C20 the original leaves v0 as loaded by the caller (this function's
 * address), so the start never fails. */
u32 func_002DED50(u8 *o, int arg)
{
    (void)arg;
    map_object(o)[0x69] |= 0x07;
#ifdef SW2E_PC
    return 0x002DED50;   /* the PS2 build leaves v0 as the caller loaded it */
#endif
}

/* 0x002DED70, 0x14 bytes, matching. Class release (record 0x00442960): clears the map object's flag bits
 * 0x07. */
void func_002DED70(u8 *o)
{
    map_object(o)[0x69] &= 0xF8;
}

extern u32 g_0045CF88;                   /* (small data) the class's single record */

/* 0x002DF220, 0x0C bytes, matching. Class release (record 0x00442990): puts the single record back in
 * 0x0045CF88, where the start 0x002DF100 takes it from. */
void func_002DF220(u8 *o)
{
    g_0045CF88 = U32(o, 0x10);
}

/* 0x002DF750, 0x14 bytes, matching. Class release (record 0x00442A00): the record goes back to the free
 * list 0x0045D600 (link +0). */
void func_002DF750(u8 *o)
{
    release_record(o, &g_0045D600, 0);
}

/* 0x00341F90, 0x8 bytes, matching. Empire group choice of the second kind (table 0x0045D040, entry 4):
 * never chosen (0). */
int func_00341F90(u8 **g)
{
    (void)g;
    return 0;
}

extern u8 g_00693970[];                  /* the units, 0x88 bytes each */
typedef struct { u8 b[0x88]; } Unit88;

static inline int in_group_range(u32 i)
{
    int ok = 0;

    if (i >= 0x170 && i < 0x184)
        ok = 1;
    return ok;
}

/* 0x0034AF30, 0x68 bytes, matching. Unit test of 0x0034AFA0 (through 0x0034AE20): unit `u` (records of
 * 0x88 bytes from 0x00693970) is one of units 0x170-0x183 and its byte +0x79 equals `a`. */
int func_0034AF30(u8 *u, int a, int b)
{
    int ret = 0;

    if (in_group_range((Unit88 *)u - (Unit88 *)g_00693970) && a == u[0x79])
        ret = 1;
    return ret;
}
