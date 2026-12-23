/*
 * file.c - reading the LINKDATA containers (original source file file.c: its name is passed
 * with the line number to its own reads, 0x00102410). Decompiled: 0x00102410-0x00102A00; main
 * (0x00102A20, main.c) follows, then the memory allocator.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The game reads four containers (0 ANS music, 1 BNS data, 2 CNS movies, 3 DNS: not on the
 * disc, never opened). At start-up each one's first sector is found by name and its header
 * read (0x800 bytes, 0x7000 for BNS); a header starts with the magic 0x33B59 and, from +0x10,
 * holds per entry its offset and size in bytes (see docs/formats/LINKDATA.md). An entry is then
 * read by sectors through the request queue of system.c: queued (func_00100AC0), or at once
 * (func_00100C60). BNS entries can also come from a second source (g_0045CC04) when
 * func_00115C70 holds and the destination is aligned (a host / preloaded copy?).
 */

#define SW2E_FILE_FILE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned int u32;

/* The containers (0x00500460). */
typedef struct {
    ps2ptr header;           /* u32 *: the header read at start-up (0 = none) */
    ps2ptr index;            /* u32 (*)[2]: header + 0x10, per entry its offset and size */
} Container;

#define C_HEADER(c) ((u32 *)PS2_PTR((c)->header))
#define C_INDEX(c) ((u32 (*)[2])PS2_PTR((c)->index))

extern struct {
    int ready;               /* 0x00500460 */
    u32 start[4];            /* 0x00500464 each container's first sector */
    Container container[4];  /* 0x00500474 */
} g_00500460;

/* A container's index, addressed from the object's base (the original folds the field's offset
 * into the load, not into the address). */
#ifdef SW2E_PC
#define CONTAINER_INDEX(w) ((u32 (*)[2])PS2_PTR(*(ps2ptr *)((u8 *)&g_00500460 + (w) * 8 + 0x18)))
#else
#define CONTAINER_INDEX(w) (*(u32 (**)[2])((u8 *)&g_00500460 + (w) * 8 + 0x18))
#endif

extern u32 g_0045CC04;                    /* (small data) the second source of BNS entries */

/* The containers' paths (0x00400C20) and the names searched for their first sector. */
extern ps2ptr g_00400C20[4];              /* const char *: "cdrom0:LINKDATA.ANS;1", ... */

void *func_00102880(const char *path, void *dest, int read, u32 size, u32 offset, const char *file,
                    int line);

/* "file.c" (8 bytes or less: the original reaches it with lui / addiu, not through $gp). */
#ifndef SW2E_PC
extern char g_004223F8_s[];
#define FILE_C_NAME g_004223F8_s
#else
#define FILE_C_NAME "file.c"
#endif

/* 0x00102410, 0x1F8 bytes, matching. Opens the containers: finds each one's first sector, reads its
 * header and keeps it when its magic is right. */
void func_00102410(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        Container *c = &g_00500460.container[i];

        switch (i) {
        case 0: {
            u32 found[12];

            func_00100870(found, "\\LINKDATA.ANS", 0);
            g_00500460.start[i] = found[0];
            c->header = PS2_ADDR(func_00102DB0(0x40, 0x800));
            func_00102880((const char *)PS2_PTR(g_00400C20[i]), C_HEADER(c), 1, 0x800, 0, FILE_C_NAME, 0x3D);
            break;
        }
        case 1: {
            u32 found[12];

            func_00100870(found, "\\LINKDATA.BNS", 0);
            g_00500460.start[i] = found[0];
            c->header = PS2_ADDR(func_00102DB0(0x40, 0x7000));
            func_00102880((const char *)PS2_PTR(g_00400C20[i]), C_HEADER(c), 1, 0x7000, 0, FILE_C_NAME, 0x4A);
            break;
        }
        case 2: {
            u32 found[12];

            func_00100870(found, "\\LINKDATA.CNS", 0);
            g_00500460.start[i] = found[0];
            c->header = PS2_ADDR(func_00102DB0(0x40, 0x800));
            func_00102880((const char *)PS2_PTR(g_00400C20[i]), C_HEADER(c), 1, 0x800, 0, FILE_C_NAME, 0x57);
            break;
        }
        case 3:
            c->header = 0;
            break;
        default:
            c->header = 0;
            break;
        }
        if (c->header != 0) {
            if (C_HEADER(c)[0] != 0x33B59) {
                func_00102EC0((unsigned char *)C_HEADER(c));
                c->header = 0;
                c->index = 0;
            } else {
                c->index = PS2_ADDR(C_HEADER(c) + 4);
            }
        }
    }
}

/* 0x00102610, 0x6C bytes, matching. Closes them. */
void func_00102610(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        Container *c = &g_00500460.container[i];

        g_00500460.start[i] = 0;
        if (c->header != 0)
            func_00102EC0((unsigned char *)C_HEADER(c));
    }
}

/* 0x00102680, 0x48 bytes, matching. The size of entry `entry` of container `which` (0 when closed). */
u32 func_00102680(int which, int entry)
{
    if (g_00500460.container[which].header == 0)
        return 0;
    return CONTAINER_INDEX(which)[entry][1];
}

/* 0x001026D0, 0x190 bytes, matching. Reads entry `entry` of container `which` into `dest` (allocated when
 * 0): `size` bytes (the entry's when 0) from `offset`; at once when `now`, else queued. `file` /
 * `line` name the caller (unused here). */
void *func_001026D0(int which, int entry, void *dest, int now, u32 size, u32 offset,
                    const char *file, int line)
{
    if (size == 0)
        size = func_00102680(which, entry);
    size = (size + 0x7FF) >> 11;
    offset = (offset + 0x7FF) >> 11;
    if (dest == 0)
        dest = func_00102DB0(0x40, ((size << 11) + 0x7FF) & ~0x7FF);
    if (func_00115C70() != 0 && which == 1 && (PS2_ADDR(dest) & 0x80000003) == 0) {
        u32 at = CONTAINER_INDEX(which)[entry][0];

        if (now != 0)
            func_00100D00(g_0045CC04, offset + at, size, PS2_ADDR(dest));
        else
            func_00100B90(g_0045CC04, offset + at, size, PS2_ADDR(dest));
    } else {
        int sector = CONTAINER_INDEX(which)[entry][0];

        sector = g_00500460.start[which] + sector;

        if (now != 0)
            func_00100C60(sector, offset, size, PS2_ADDR(dest));
        else
            func_00100AC0(sector, offset, size, PS2_ADDR(dest));
    }
    return dest;
}

/* 0x00102860, 0x1C bytes, matching. The size of a file by its path. */
u32 func_00102860(const char *path)
{
    return func_00115AC0(path);
}

/* 0x00102880, 0xD8 bytes, matching. Reads a file by its path into `dest` (allocated when 0), at once when
 * `read`; the end of its last sector is cleared. */
void *func_00102880(const char *path, void *dest, int read, u32 size, u32 offset, const char *file,
                    int line)
{
    u32 len = size;

    if (size == 0)
        size = func_00102860(path);
    size = (size + 0x7FF) >> 11;           /* sectors */
    offset = (offset + 0x7FF) >> 11;       /* first sector */
    if (dest == 0)
        dest = func_00102DB0(0x40, ((size << 11) + 0x7FF) & ~0x7FF);
    if (read != 0) {
        func_00100D00(PS2_ADDR(path), offset, size, PS2_ADDR(dest));
        if ((len & 0x7FF) != 0)
            func_00118850((u8 *)dest + len, 0x800 - (len & 0x7FF));
    }
    return dest;
}

/* 0x00102960, 0x24 bytes, matching. Whether the reads are over (`wait` 0: waits for them). */
int func_00102960(int wait)
{
    return func_00100A30(wait) == 1;
}

/* 0x00102990, 0x1C bytes, matching. */
void func_00102990(void)
{
    func_00100AA0();
}

/* 0x001029B0, 0x50 bytes, matching. Starts reading: waits for the IOP side, empties the requests, opens
 * the containers. */
void func_001029B0(void)
{
    while (func_001151C0() < 0)
        ;
    func_00100DA0();
    func_00102410();
    g_00500460.ready = 1;
}

/* 0x00102A00, 0x20 bytes, matching. */
void func_00102A00(void)
{
    g_00500460.ready = 0;
    func_00102610();
}
