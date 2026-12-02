/*
 * iop_mem.c - the IOP's memory for the PC build, and the Sony / driver calls that fill it.
 *
 * On the PS2 the sound banks' headers (HD) and the spoken lines live in the IOP's 2 MB, where
 * Koei's sound driver reads them, and the banks' bodies (BD) are read from the disc straight into
 * the SPU2's sound RAM. The PC keeps a 2 MB host buffer for the IOP memory; IOP addresses index
 * it. The game reserves its areas with sceSifAllocIopHeap, a small first-fit allocator here.
 */
#include <stdlib.h>
#include <string.h>
#include "upp.h"
#include "koei_snd.h"

extern const upp_platform *sw2e_platform;
extern unsigned char *sw2e_ram;
#define P sw2e_platform

unsigned char *sw2e_iop_mem;

#define HEAP_BASE 0x00080000u           /* below: the modules, on the PS2 */
#define HEAP_END  IOP_MEM_SIZE
#define MAX_BLOCKS 64

static struct { uint32_t addr, size; } g_blocks[MAX_BLOCKS];
static int g_nblocks;

static void iop_mem_init(void)
{
    if (!sw2e_iop_mem)
        sw2e_iop_mem = calloc(1, IOP_MEM_SIZE);
}

unsigned char *sw2e_iop_ptr(uint32_t addr, uint32_t bytes)
{
    iop_mem_init();
    addr &= 0x1FFFFFFF;
    if (!sw2e_iop_mem || addr >= IOP_MEM_SIZE || bytes > IOP_MEM_SIZE - addr)
        return 0;
    return sw2e_iop_mem + addr;
}

/* sceSifAllocIopHeap(size): an IOP address (0 when no room) */
unsigned int func_00130118(unsigned int size)
{
    uint32_t at = HEAP_BASE;
    int i, j;

    iop_mem_init();
    size = (size + 0xFF) & ~0xFFu;
    if (size == 0 || g_nblocks >= MAX_BLOCKS)
        return 0;
    /* blocks are kept sorted by address: first gap that fits */
    for (i = 0; i < g_nblocks; i++) {
        if (g_blocks[i].addr - at >= size)
            break;
        at = g_blocks[i].addr + g_blocks[i].size;
    }
    if (at + size > HEAP_END) {
        P->log(1, "sceSifAllocIopHeap: no room for 0x%X bytes", size);
        return 0;
    }
    for (j = g_nblocks; j > i; j--)
        g_blocks[j] = g_blocks[j - 1];
    g_blocks[i].addr = at;
    g_blocks[i].size = size;
    g_nblocks++;
    return at;
}

/* sceSifFreeIopHeap(addr): 0, or -1 for an address it did not give */
int func_00130280(unsigned int iop_addr)
{
    int i;

    for (i = 0; i < g_nblocks; i++) {
        if (g_blocks[i].addr == iop_addr) {
            for (; i < g_nblocks - 1; i++)
                g_blocks[i] = g_blocks[i + 1];
            g_nblocks--;
            return 0;
        }
    }
    return -1;
}

/* ---- disc reads into IOP memory / sound RAM ---- */

/* sceCdReadIOPm(lsn, sectors, buffer, mode). The game hands the IOP address through PS2_PTR
 * (the EE RAM pointer at that address): it is turned back into the IOP address. */
int func_0011A5C8(unsigned int lsn, unsigned int sectors, void *buffer, void *mode)
{
    uint32_t addr = (uint32_t)((unsigned char *)buffer - sw2e_ram);
    unsigned char *to = sw2e_iop_ptr(addr, sectors * 2048);

    (void)mode;
    if (!to) {
        P->log(0, "sceCdReadIOPm: IOP 0x%08X (+%u sectors) is out of the IOP memory", addr, sectors);
        return 0;
    }
    if (!P->disc_read_sectors(lsn, sectors, to)) {
        P->log(0, "sceCdReadIOPm: sectors %u-%u cannot be read", lsn, lsn + sectors - 1);
        return 0;
    }
    return 1;
}

/* the first sector of a request's source: a sector number, or (bit 31) the EE address of a
 * "cdrom0:\PATH;1" name */
static int64_t source_lsn(unsigned int source)
{
    const char *name, *c;

    if (!(source & 0x80000000u))
        return source;
    name = (const char *)sw2e_ram + (source & 0x01FFFFFF);
    c = strchr(name, ':');
    return P->disc_file_lsn(c ? c + 1 : name);
}

/* KSNE fno 0x12 (FUN_00027298): `count` sectors from `offset` of the source into IOP memory at
 * `to`. 0, or -4 when the read fails. */
int func_0010B6E0(int port, unsigned int source, int offset, unsigned int to, unsigned int count)
{
    int64_t lsn = source_lsn(source);
    unsigned char *p = sw2e_iop_ptr(to, count * 2048);

    (void)port;
    if (lsn < 0 || !p || !P->disc_read_sectors((uint32_t)(lsn + offset), count, p)) {
        P->log(1, "sound loader: IOP read of %u sectors to 0x%08X failed", count, to);
        return -4;
    }
    return 0;
}

/* KSNE fno 0x13 (FUN_00027348): `count` BYTES (from whole sectors) from `offset` (sectors) of
 * the source into sound RAM at `to`, 0x8000 bytes at a time as the driver does. 0, or -4. */
int func_0010B7B8(int port, unsigned int source, int offset, unsigned int to, unsigned int count)
{
    int64_t lsn = source_lsn(source);
    unsigned char *buf;
    uint32_t done = 0;

    (void)port;
    if (lsn < 0)
        return -4;
    buf = malloc(0x8000);
    if (!buf)
        return -3;
    lsn += offset;
    while (done < count) {
        uint32_t n = count - done > 0x8000 ? 0x8000 : count - done;

        if (!P->disc_read_sectors((uint32_t)lsn, (n + 0x7FF) >> 11, buf)) {
            free(buf);
            P->log(1, "sound loader: sound RAM read at sector %u failed", (unsigned)lsn);
            return -4;
        }
        koei_lock();
        sd_voice_trans(0, 0, buf, to + done, n);
        koei_unlock();
        done += n;
        lsn += 0x10;
    }
    free(buf);
    return 0;
}

/* ---- save states: the blocks and their contents ---- */

void sw2e_st_raw(FILE *f, int save, void *p, size_t n);

void sw2e_iop_mem_state(FILE *f, int save)
{
    int i;

    iop_mem_init();
    sw2e_st_raw(f, save, &g_nblocks, sizeof(g_nblocks));
    if (g_nblocks < 0 || g_nblocks > MAX_BLOCKS)
        g_nblocks = 0;
    sw2e_st_raw(f, save, g_blocks, sizeof(g_blocks));
    for (i = 0; i < g_nblocks; i++) {
        unsigned char *p = sw2e_iop_ptr(g_blocks[i].addr, g_blocks[i].size);

        if (p)
            sw2e_st_raw(f, save, p, g_blocks[i].size);
    }
}
