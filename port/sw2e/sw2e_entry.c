/*
 * sw2e_entry.c - the game side of the port: upp_game_entry() for Samurai Warriors 2: Empires.
 *
 * init() sets up the PS2 memory model of docs/port.md: one 32 MB block for the EE's RAM and a
 * 16 KB block for the scratchpad, then loads the player's own boot executable from the disc into
 * the block at its PS2 addresses (its code is not used; its data segments hold the game's tables,
 * strings and initial values). run() then calls the decompiled main() (src/main.c, renamed
 * sw2e_ps2_main for the PC build).
 *
 * The PS2 platform code (CDVD, SIF/IOP, GS, DMA, interrupts) is not replaced yet: a first run stops
 * at the first function that is not decompiled (see tools/pc_build.py, which turns every missing
 * function into a stop that names it).
 */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "upp.h"

#define PS2_RAM_SIZE 0x02000000u
#define PS2_SPR_SIZE 0x4000u

unsigned char *sw2e_ram;
unsigned char *sw2e_spr;
unsigned char *sw2e_hw;                 /* stand-ins for the EE hardware registers (64 KB) */
unsigned char *sw2e_gs;                 /* and the GS privileged registers (8 KB) */
const upp_platform *sw2e_platform;

int sw2e_ps2_main(int argc, char **argv);

static int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }

/* Copies the PT_LOAD segments of an ELF32 LE (MIPS) file into the PS2 RAM block. */
static int load_elf(const unsigned char *elf, size_t size)
{
    unsigned phoff, i, n;

    if (size < 0x34 || memcmp(elf, "\177ELF", 4) != 0 || elf[4] != 1 || elf[5] != 1)
        return 0;
    phoff = rd32(elf + 0x1C);
    n = rd16(elf + 0x2C);
    for (i = 0; i < n; i++) {
        const unsigned char *ph = elf + phoff + i * rd16(elf + 0x2A);
        unsigned off = rd32(ph + 4), vaddr = rd32(ph + 8), filesz = rd32(ph + 16), memsz = rd32(ph + 20);

        if (rd32(ph) != 1)                  /* PT_LOAD */
            continue;
        if ((vaddr & 0x1FFFFFFF) + memsz > PS2_RAM_SIZE || off + filesz > size)
            return 0;
        memcpy(sw2e_ram + (vaddr & 0x1FFFFFFF), elf + off, filesz);
        memset(sw2e_ram + (vaddr & 0x1FFFFFFF) + filesz, 0, memsz - filesz);
        sw2e_platform->log(2, "segment 0x%08X: 0x%X bytes from the disc", vaddr, filesz);
    }
    return 1;
}

#ifdef _WIN32
#include <windows.h>
#include <stdio.h>
/* A crash in the game's code: its place in the executable (exe offset, for addr2line), written
 * before the process ends. Only access violations are reported. */
static LONG WINAPI sw2e_crash(EXCEPTION_POINTERS *e)
{
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
        HMODULE base = GetModuleHandleA(NULL);

        fprintf(stderr, "[crash] access violation at exe offset 0x%llx, address %p\n",
                (unsigned long long)((char *)e->ExceptionRecord->ExceptionAddress - (char *)base + 0x140000000ULL),
                e->ExceptionRecord->NumberParameters > 1 ? (void *)e->ExceptionRecord->ExceptionInformation[1] : 0);
#ifdef _M_X64
        {
            /* likely return addresses: stack words that point into the executable's image (for
             * addr2line), since crashes from truncated pointers often happen outside gdb */
            const unsigned long long *sp = (const unsigned long long *)e->ContextRecord->Rsp;
            unsigned long long lo = (unsigned long long)base, hi = lo + 0x2000000ULL;
            int i, n = 0;

            fprintf(stderr, "[crash] stack:");
            for (i = 0; i < 256 && n < 12; i++)
                if (sp[i] > lo && sp[i] < hi) {
                    fprintf(stderr, " 0x%llx", sp[i] - lo + 0x140000000ULL);
                    n++;
                }
            fprintf(stderr, "\n");
        }
#endif
        fflush(stderr);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif

static int sw2e_init(const upp_platform *platform)
{
#ifdef _WIN32
    AddVectoredExceptionHandler(1, sw2e_crash);
#endif
    const upp_release *rel;
    int64_t size;
    unsigned char *elf;

    sw2e_platform = platform;
    if (platform->version != UPP_PLATFORM_VERSION || platform->size < (int)sizeof(upp_platform)) {
        if (platform->log)
            platform->log(0, "this runtime's platform table is too old (version %d, size %d)",
                          platform->version, platform->size);
        return 0;
    }
    rel = platform->release();
    sw2e_ram = calloc(1, PS2_RAM_SIZE);
    sw2e_spr = calloc(1, PS2_SPR_SIZE);
    sw2e_hw = calloc(1, 0x10000);
    sw2e_gs = calloc(1, 0x2000);
    if (!sw2e_ram || !sw2e_spr || !sw2e_hw || !sw2e_gs) {
        platform->log(0, "out of memory for the PS2 RAM block");
        return 0;
    }
    size = platform->disc_file_size(rel->boot_path);
    if (size <= 0) {
        platform->log(0, "boot executable %s not found on the disc", rel->boot_path);
        return 0;
    }
    elf = malloc((size_t)size);
    if (!elf || platform->disc_read_file(rel->boot_path, 0, elf, (size_t)size) != size || !load_elf(elf, (size_t)size)) {
        platform->log(0, "cannot load the boot executable %s", rel->boot_path);
        free(elf);
        return 0;
    }
    free(elf);
    platform->log(2, "boot executable loaded (%lld bytes)", (long long)size);
    return 1;
}

static jmp_buf g_quit;

void sw2e_irq_waiting(void);

/* Leaves run() from anywhere in the game (the run is ending: platform->vsync() returned 0). Only
 * the run() thread can jump back to run(); another PS2 thread (the movie player, waiting in
 * sceGsSyncV) wakes the run() thread, which may be sleeping on it, and ends itself. */
void sw2e_quit(void)
{
    if (sw2e_platform->thread_self() == 0)
        longjmp(g_quit, 1);
    sw2e_platform->thread_wakeup(0);
    sw2e_irq_waiting();
    sw2e_platform->thread_exit();
}

void sw2e_irq_running(void);
static void sw2e_run(void)
{
    sw2e_irq_running();                  /* the main thread runs (interrupt gate) */
    static char name[] = "cdrom0:\\SLES_546.24;1";
    char *argv[] = { name, 0 };

    if (setjmp(g_quit) == 0)
        sw2e_ps2_main(1, argv);
    {
        void sw2e_gs_stats(void);

        sw2e_gs_stats();
    }
    sw2e_platform->log(2, "run() ends");
}

/* The PS2 memory is left to the end of the process: a vertical blank handler may still run on the
 * runtime's tick while the run stops, and it would touch freed memory. */
static void sw2e_shutdown(void)
{
}

/* PC data the game keeps as a PS2 address (src/sw2e_mem.h): each 64 KB page of PC memory the
 * game sees gets a 64 KB window. Windows start on page boundaries, so two pointers into one PC
 * object always get PS2 addresses as far apart as they are (the game subtracts them). Pages next
 * to each other get windows next to each other whenever possible (windows are handed out in
 * blocks of 8, the first one in the middle of its block, with the pages before and after
 * reserved), so an object across a page boundary stays in one piece as well. */
#define PS2_FOREIGN_BASE 0x50000000u     /* as in src/sw2e_mem.h */
#define FOREIGN_MAX 4096
static const unsigned char *g_foreign[FOREIGN_MAX];
static int g_foreign_count;
void sw2e_state_anchor(void);
static void *sw2e_state_anchor_ref(void) { return (void *)sw2e_state_anchor; }

/* (debugging) the first time a known corrupted word changes to its bad value, logs where */
void sw2e_canary(int where)
{
    static int said_a, said_b, said_c;
    extern unsigned char *sw2e_spr;
    int a = *(int *)(sw2e_ram + 0x45CFB4), b = *(int *)(sw2e_ram + 0x56CC90);
    int c = *(int *)(sw2e_spr + 0x150);

    if ((c < 0 || c > 1) && !said_c++)
        sw2e_platform->log(1, "canary: scratchpad 0x150 (the frame) = %d, seen at %d (tick %llu)", c, where,
                           (unsigned long long)sw2e_platform->frame_count());

    if ((a < 0 || a > 0xBA) && !said_a++)
        sw2e_platform->log(1, "canary: 0x45CFB4 = 0x%08X, seen at %d (tick %llu)", a, where,
                           (unsigned long long)sw2e_platform->frame_count());
    if ((b > 0x10000 || b < -1) && !said_b++)
        sw2e_platform->log(1, "canary: 0x56CC90 = 0x%08X, seen at %d (tick %llu)", b, where,
                           (unsigned long long)sw2e_platform->frame_count());
}

/* (debugging) likely return addresses on the stack, for addr2line */
void sw2e_log_stack(const char *what)
{
#if defined(_WIN32) && (defined(_M_X64) || defined(__x86_64__))
    const unsigned long long *sp = (const unsigned long long *)__builtin_frame_address(0);
    unsigned long long lo = (unsigned long long)GetModuleHandleA(NULL), hi = lo + 0x2000000ULL;
    int k, n = 0;

    fprintf(stderr, "[%s] stack:", what);
    for (k = 0; k < 256 && n < 12; k++)
        if (sp[k] > lo && sp[k] < hi) {
            fprintf(stderr, " 0x%llx", sp[k] - lo + 0x140000000ULL);
            n++;
        }
    fprintf(stderr, "\n");
    fflush(stderr);
#else
    (void)what;
#endif
}

void *sw2e_foreign_ptr(unsigned int a)
{
    unsigned int i = (a - PS2_FOREIGN_BASE) >> 16;

    if (i >= (unsigned int)g_foreign_count || g_foreign[i] == 0) {
#if defined(_WIN32) && defined(_M_X64)
        /* likely return addresses (for addr2line): who read the bad address */
        const unsigned long long *sp = (const unsigned long long *)__builtin_frame_address(0);
        unsigned long long lo = (unsigned long long)GetModuleHandleA(NULL), hi = lo + 0x2000000ULL;
        int k, n = 0;

        fprintf(stderr, "[foreign] stack:");
        for (k = 0; k < 256 && n < 12; k++)
            if (sp[k] > lo && sp[k] < hi) {
                fprintf(stderr, " 0x%llx", sp[k] - lo + 0x140000000ULL);
                n++;
            }
        fprintf(stderr, "\n");
        fflush(stderr);
#endif
        sw2e_platform->fatal("PS2 address 0x%08X: no PC data there", a);
    }
    return (void *)(g_foreign[i] + (a & 0xFFFF));
}

static int foreign_find(const unsigned char *page)
{
    int i;

    for (i = 0; i < g_foreign_count; i++)
        if (g_foreign[i] == page)
            return i;
    return -1;
}

static void foreign_set(int i, const unsigned char *page)
{
    g_foreign[i] = page;
    if (i >= g_foreign_count)
        g_foreign_count = i + 1;
    if (sw2e_platform->option_bool("sw2e.trace_foreign", 0)) {
        void sw2e_log_stack(const char *what);

        sw2e_platform->log(2, "[foreign] %d = %p", i, (const void *)page);
        sw2e_log_stack("foreign");
    }
}

/* the window of PC page `page` (64 KB aligned), made if needed */
static int foreign_window(const unsigned char *page)
{
    const unsigned char *below = page - 0x10000, *above = page + 0x10000;
    int i = foreign_find(page), k;

    if (i >= 0)
        return i;
    k = foreign_find(below);                     /* right after the page below */
    if (k >= 0 && (k + 1) % 8 != 0 && k + 1 < FOREIGN_MAX && g_foreign[k + 1] == 0) {
        foreign_set(k + 1, page);
        return k + 1;
    }
    k = foreign_find(above);                     /* right before the page above */
    if (k > 0 && k % 8 != 0 && g_foreign[k - 1] == 0) {
        foreign_set(k - 1, page);
        return k - 1;
    }
    i = ((g_foreign_count + 7) & ~7) + 3;        /* a new block */
    if (i + 1 >= FOREIGN_MAX)
        sw2e_platform->fatal("too many PC pointers stored as PS2 addresses");
    foreign_set(i, page);
    if (foreign_find(below) < 0)
        foreign_set(i - 1, below);
    if (foreign_find(above) < 0)
        foreign_set(i + 1, above);
    return i;
}

unsigned int sw2e_foreign_addr(const void *p)
{
    const unsigned char *q = (const unsigned char *)p;
    const unsigned char *page = (const unsigned char *)((uintptr_t)q & ~(uintptr_t)0xFFFF);
    int i = foreign_window(page);

    return PS2_FOREIGN_BASE + ((unsigned int)i << 16) + (unsigned int)(q - page);
}

/* save states (save_state.c): the PC pointers stored as PS2 addresses, as offsets in the
 * executable (PC data elsewhere, such as the heap, would not be at the same place in another
 * run: logged) */
void sw2e_st_raw(FILE *f, int save, void *p, size_t n);
void sw2e_st_code(FILE *f, int save, void **p);

void sw2e_entry_state(FILE *f, int save)
{
    int i, outside = 0, before = g_foreign_count;

    sw2e_st_raw(f, save, &g_foreign_count, sizeof(g_foreign_count));
    if (g_foreign_count < 0 || g_foreign_count > FOREIGN_MAX)
        g_foreign_count = 0;
    for (i = 0; i < g_foreign_count; i++) {
        void *p = (void *)g_foreign[i];
        long long d = (long long)((char *)p - (char *)sw2e_state_anchor_ref());

        if (save && (d < -(1LL << 30) || d > (1LL << 30)))
            outside++;
        sw2e_st_code(f, save, &p);
        if (!save && sw2e_platform->option_bool("sw2e.trace_foreign", 0))
            sw2e_platform->log(2, "[foreign] %d: saved %p, this run %p", i, p,
                               i < before ? (const void *)g_foreign[i] : (const void *)0);
        g_foreign[i] = (const unsigned char *)p;
    }
    if (outside)        /* addresses of C locals the game kept for a call: stale anyway */
        sw2e_platform->log(2, "save state: %d of %d PC pointers are temporaries (outside the executable)", outside,
                           g_foreign_count);
}

/* The last frees (heap.c), to tell a double free. */
static struct {
    unsigned int data;
    void *caller;
} g_frees[4096];
static unsigned int g_free_n;

void sw2e_heap_freed(unsigned int data, void *caller)
{
    g_frees[g_free_n % 4096].data = data;
    g_frees[g_free_n % 4096].caller = caller;
    g_free_n++;
}

/* A model whose part list is not a RAM address (model.c 0x148460): logged (first 8 times) with its
 * 0x30 bytes and the caller (exe offset, for addr2line); the model is not drawn. */
void sw2e_bad_model(unsigned int m, unsigned int parts, unsigned int count, void *caller)
{
    static int logged;
    const unsigned int *w = (const unsigned int *)(sw2e_ram + (m & 0x1FFFFFC));
    int k;

    if (logged++ >= 8)
        return;
    fprintf(stderr, "[model] 0x%08X: part list 0x%08X, count %u: not a live model, skipped", m, parts, count);
#ifdef _WIN32
    fprintf(stderr, " (called from exe offset 0x%llx)",
            (unsigned long long)((char *)caller - (char *)GetModuleHandleA(NULL) + 0x140000000ULL));
#else
    (void)caller;
#endif
    fprintf(stderr, "\n[model] words:");
    if (m < 0x02000000)
        for (k = 0; k < 12; k++)
            fprintf(stderr, " %08X", w[k]);
    fprintf(stderr, "\n");
    fflush(stderr);
}

/* A free of PS2 address `data` that heap `which` does not hold (heap.c): which heap holds it, if
 * any, and the caller (exe offset, for addr2line). The block is left alone. */
void sw2e_heap_miss(unsigned int data, int which, void *caller)
{
    int h, found = -1;
    unsigned int k;

    for (k = 0; k < 4096 && k < g_free_n; k++) {
        unsigned int i = (g_free_n - 1 - k) % 4096;

        if (g_frees[i].data == data) {
#ifdef _WIN32
            fprintf(stderr, "[heap] 0x%08X was freed before, from exe offset 0x%llx\n", data,
                    (unsigned long long)((char *)g_frees[i].caller - (char *)GetModuleHandleA(NULL) + 0x140000000ULL));
#endif
            break;
        }
    }

    for (h = 0; h < 4 && found < 0; h++) {
        /* heap h / 2 from its first block forwards (h even) or its last one backwards (odd) */
        unsigned int b = *(unsigned int *)(sw2e_ram + 0x5004A0 + (h / 2) * 0x14 + ((h & 1) ? 8 : 0));
        int n = 0;

        while (b != 0 && n++ < 100000) {
            const unsigned int *blk = (const unsigned int *)(sw2e_ram + (b & 0x1FFFFFF));

            if (blk[2] == data) {
                found = h / 2;
                break;
            }
            b = blk[(h & 1) ? 0 : 1];
        }
    }
#ifdef _WIN32
    fprintf(stderr, "[heap] free of 0x%08X not in heap %d (held by heap %d), called from exe offset 0x%llx\n",
            data, which, found,
            (unsigned long long)((char *)caller - (char *)GetModuleHandleA(NULL) + 0x140000000ULL));
#else
    fprintf(stderr, "[heap] free of 0x%08X not in heap %d (held by heap %d)\n", data, which, found);
    (void)caller;
#endif
    fflush(stderr);
}

/* Logs a soft reset (Start + Select held, or asked by a menu). */
void sw2e_trace_reset(int pad, int menu)
{
    fprintf(stderr, "[scene] soft reset at frame %llu (pad %d, menu %d)\n",
            (unsigned long long)sw2e_platform->frame_count(), pad, menu);
    fflush(stderr);
}

/* Logs each scene the scene manager enters (debugging the run's path). */
void sw2e_trace_scene(unsigned int s)
{
    static unsigned int last = 0xFFFFFFFFu;

    if (s != last) {
        const unsigned int *m = (const unsigned int *)(sw2e_ram + 0x45D880);

        fprintf(stderr, "[scene] 0x%02X at frame %llu (manager %X %X %X %X %X %X %X %X %X %X)\n", s,
                (unsigned long long)sw2e_platform->frame_count(), m[0], m[1], m[2], m[3], m[4],
                m[5], m[6], m[7], m[8], m[9]);
        fflush(stderr);
        last = s;
    }
}

/* Called once per pass of the scene manager's loop: with --opt sw2e.trace_loop=N, every N passes
 * logs the pass count, the runtime's frame and a few game state words (debugging). With
 * --opt sw2e.watchdog=S, when no pass happens for S seconds the game thread's place is logged
 * (instruction and likely return addresses as exe offsets, for addr2line), up to 3 times. */
static volatile long long sw2e_passes;
#ifdef _WIN32
static HANDLE sw2e_game_thread;

static DWORD WINAPI sw2e_watchdog(LPVOID arg)
{
    int secs = (int)(long long)arg, still = 0, shown = 0;
    long long last = -1;

    while (shown < 3) {
        Sleep(1000);
        if (sw2e_passes != last) {
            last = sw2e_passes;
            still = 0;
            continue;
        }
        if (++still < secs)
            continue;
        still = 0;
        shown++;
        if (SuspendThread(sw2e_game_thread) != (DWORD)-1) {
            CONTEXT c;

            memset(&c, 0, sizeof(c));
            c.ContextFlags = CONTEXT_FULL;
            if (GetThreadContext(sw2e_game_thread, &c)) {
#ifdef _M_X64
                unsigned long long lo = (unsigned long long)GetModuleHandleA(NULL), hi = lo + 0x2000000ULL;
                const unsigned long long *sp = (const unsigned long long *)c.Rsp;
                int i, n = 0;

                fprintf(stderr, "[watchdog] no loop pass for %d s (pass %lld, frame %llu): at 0x%llx, stack:",
                        secs, last, (unsigned long long)sw2e_platform->frame_count(),
                        c.Rip - lo + 0x140000000ULL);
                for (i = 0; i < 512 && n < 16; i++)
                    if (sp[i] > lo && sp[i] < hi) {
                        fprintf(stderr, " 0x%llx", sp[i] - lo + 0x140000000ULL);
                        n++;
                    }
                fprintf(stderr, "\n");
                fflush(stderr);
#endif
            }
            ResumeThread(sw2e_game_thread);
        }
    }
    return 0;
}

/* --opt sw2e.profile=FILE (debugging): samples the game thread's instruction address every
 * millisecond and rewrites FILE every 5 s with "count exe-address" lines (addresses as the linker
 * placed them, for nm / addr2line). The first return address into the executable on the stack is
 * counted too, as "count caller-address C", to tell inlined library helpers apart. */
static DWORD WINAPI sw2e_profiler(LPVOID arg)
{
    enum { SLOTS = 1 << 16 };
    const char *path = (const char *)arg;
    static unsigned long long key[SLOTS], cnt[SLOTS];
    unsigned long long lo = (unsigned long long)GetModuleHandleA(NULL), hi = lo + 0x2000000ULL;
    DWORD last = GetTickCount();


    for (;;) {
        CONTEXT c;
        unsigned long long k[2] = { 0, 0 };
        int j;

        Sleep(1);
        if (SuspendThread(sw2e_game_thread) == (DWORD)-1)
            break;
        memset(&c, 0, sizeof(c));
        c.ContextFlags = CONTEXT_FULL;
        if (GetThreadContext(sw2e_game_thread, &c)) {
#ifdef _M_X64
            const unsigned long long *sp = (const unsigned long long *)c.Rsp;
            int i;

            k[0] = c.Rip >= lo && c.Rip < hi ? c.Rip - lo + 0x140000000ULL : 1;   /* 1: outside the executable (system DLLs) */
            for (i = 0; i < 64; i++)
                if (sp[i] > lo && sp[i] < hi) {
                    k[1] = (sp[i] - lo + 0x140000000ULL) | (1ULL << 63);
                    break;
                }
#endif
        }
        ResumeThread(sw2e_game_thread);
        for (j = 0; j < 2; j++) {
            unsigned long long h = (k[j] * 0x9E3779B97F4A7C15ULL) >> 48;

            if (!k[j])
                continue;
            while (key[h] && key[h] != k[j])
                h = (h + 1) & (SLOTS - 1);
            key[h] = k[j];
            cnt[h]++;
        }
        if (GetTickCount() - last >= 5000) {
            FILE *f = fopen(path, "w");
            int i;

            last = GetTickCount();
            if (f) {
                for (i = 0; i < SLOTS; i++)
                    if (key[i])
                        fprintf(f, "%llu %llx%s\n", cnt[i], key[i] & ~(1ULL << 63), key[i] >> 63 ? " C" : "");
                fclose(f);
            }
        }
    }
    return 0;
}
#endif

/* Test runs: --opt "sw2e.poke=CADDR=CVALUE+PASSES:ADDR=VALUE;..." writes the 32-bit word at ADDR
 * (hex PS2 address) once, after the word at CADDR has read CVALUE for PASSES passes of the main
 * loop in a row. VALUE is a number, or @A-N: the word at A minus N (e.g. a battle's clock set to
 * its limit minus 600 frames). Several pokes are separated by ';'. */
static void sw2e_poke_pass(void)
{
    static int parsed;
    static int count;
    static struct {
        unsigned long caddr, addr, from;
        long cval, val, passes, run;
        int done, relative;
    } pk[8];
    unsigned char *r = sw2e_ram;
    int i;

    if (!parsed) {
        const char *s = sw2e_platform->option_string("sw2e.poke", "");
        char *e;

        parsed = 1;
        while (s && *s && count < 8) {
            pk[count].caddr = strtoul(s, &e, 16);
            if (*e != '=')
                break;
            pk[count].cval = strtol(e + 1, &e, 0);
            pk[count].passes = *e == '+' ? strtol(e + 1, &e, 0) : 0;
            if (*e != ':')
                break;
            pk[count].addr = strtoul(e + 1, &e, 16);
            if (*e != '=')
                break;
            if (e[1] == '@') {
                pk[count].relative = 1;
                pk[count].from = strtoul(e + 2, &e, 16);
                pk[count].val = *e == '-' ? -strtol(e + 1, &e, 0) : *e == '+' ? strtol(e + 1, &e, 0) : 0;
            } else {
                pk[count].val = strtol(e + 1, &e, 0);
            }
            if (pk[count].caddr + 4 <= 0x02000000ul && pk[count].addr + 4 <= 0x02000000ul
                && (!pk[count].relative || pk[count].from + 4 <= 0x02000000ul))
                count++;
            s = *e == ';' ? e + 1 : e;
            if (*e != ';')
                break;
        }
    }
    for (i = 0; i < count; i++) {
        long v;

        if (pk[i].done)
            continue;
        if (*(const int *)(r + pk[i].caddr) != (int)pk[i].cval) {
            pk[i].run = 0;
            continue;
        }
        if (++pk[i].run < pk[i].passes)
            continue;
        v = pk[i].relative ? *(const int *)(r + pk[i].from) + pk[i].val : pk[i].val;
        *(int *)(r + pk[i].addr) = (int)v;
        pk[i].done = 1;
        fprintf(stderr, "[poke] %lX = %ld at frame %llu\n", pk[i].addr, v,
                (unsigned long long)sw2e_platform->frame_count());
    }
}

void sw2e_trace_loop(void)
{
    void sw2e_state_pass(void);

    sw2e_state_pass();
    static long long every = -1;

    if (every < 0) {
        int secs;

        every = (long long)sw2e_platform->option_number("sw2e.trace_loop", 0);
        secs = (int)sw2e_platform->option_number("sw2e.watchdog", 0);
#ifdef _WIN32
        {
            const char *prof = sw2e_platform->option_string("sw2e.profile", "");

            if ((secs > 0 || (prof && *prof))
                && DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(),
                                   &sw2e_game_thread, 0, FALSE, DUPLICATE_SAME_ACCESS)) {
                if (secs > 0)
                    CreateThread(NULL, 0, sw2e_watchdog, (LPVOID)(long long)secs, 0, NULL);
                if (prof && *prof)
                    CreateThread(NULL, 0, sw2e_profiler, (LPVOID)prof, 0, NULL);
            }
        }
#else
        (void)secs;
#endif
    }
    sw2e_passes++;
    sw2e_poke_pass();
    if (every > 0 && sw2e_passes % every == 0) {
        const unsigned char *r = sw2e_ram;

        fprintf(stderr, "[loop] pass %lld at frame %llu: scene 0x%X, Empire screen %d, turn step %d, page %d\n",
                (long long)sw2e_passes, (unsigned long long)sw2e_platform->frame_count(),
                *(const unsigned int *)(r + 0x45D880 + 0x18), *(const int *)(r + 0x7B4E4C),
                *(const int *)(r + 0x7B5C90), *(const int *)(r + 0x7A2D60));
        {
            /* --opt sw2e.trace_words=ADDR,ADDR,... (hex PS2 addresses): their 32-bit words too */
            const char *w = sw2e_platform->option_string("sw2e.trace_words", "");

            if (w && *w) {
                fprintf(stderr, "[loop]  ");
                while (*w) {
                    char *end;
                    unsigned long a = strtoul(w, &end, 16);

                    if (end == w)
                        break;
                    if (a + 4 <= 0x02000000ul)
                        fprintf(stderr, " %lX=%d", a, *(const int *)(r + a));
                    w = *end == ',' ? end + 1 : end;
                }
                fprintf(stderr, "\n");
            }
        }
        fflush(stderr);
    }
}

/* Called by the stops of the functions not decompiled yet (generated by tools/pc_build.py):
 * platform->fatal() logs it, tells the player and ends the process (never returns). */
/* A function not decompiled yet was called. --opt sw2e.missing=stop (the testing mode) stops
 * there; the default, skip, logs each one once and returns 0 to the caller, so a player can go
 * on past parts that are not written yet (what they did is simply not done). */
void sw2e_missing(const char *name)
{
    static int mode = -1;
    static char seen[256][64];
    static int count;
    int i;

    if (mode < 0) {
        const char *m = sw2e_platform->option_string("sw2e.missing", "skip");

        mode = strcmp(m, "stop") == 0;
    }
    if (mode)
        sw2e_platform->fatal("not decompiled yet: %s", name);
    for (i = 0; i < count; i++)
        if (strcmp(seen[i], name) == 0)
            return;
    if (count < 256) {
        strncpy(seen[count], name, sizeof(seen[0]) - 1);
        count++;
    }
    sw2e_platform->log(1, "not decompiled yet, skipped: %s", name);
}

const upp_game_api *upp_game_entry(void)
{
    static const upp_game_api api = {
        UPP_PLATFORM_VERSION, sizeof(upp_game_api), "sw2e", 50.0, UPP_THREADS_PS2,
        sw2e_init, 0, sw2e_run, sw2e_shutdown
    };
    return &api;
}

/* Debugging: a log line from game code (printf-like). */
#include <stdarg.h>
void sw2e_dbg_log(const char *f, ...)
{
    char buf[512];
    va_list ap;

    va_start(ap, f);
    vsnprintf(buf, sizeof(buf), f, ap);
    va_end(ap);
    sw2e_platform->log(2, "%s", buf);
}

/* (debugging) a boolean option for game code */
int sw2e_dbg_opt(const char *name)
{
    return sw2e_platform->option_bool(name, 0);
}
