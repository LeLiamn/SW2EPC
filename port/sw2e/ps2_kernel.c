/*
 * ps2_kernel.c - the EE kernel calls the game makes (threads, semaphores, DMA handlers, cache),
 * on top of the UPP platform. Nothing here is specific to SW2E: the same layer serves any PS2
 * game of the family.
 *
 * Semaphores map to platform events (counting, like the PS2's), threads to platform threads
 * (priority 1 = highest, as on the PS2; UPP_THREADS_PS2 keeps one thread running at a time).
 * Thread ids: on the PS2, 0 means "the calling thread" (TH_SELF) and the main thread has an id
 * of its own. Here the main thread (the one running run(), platform id 0) is PS2 thread 1, and
 * the threads the game creates follow. A PS2 thread is created dormant and started by
 * StartThread, so the PS2 ids given out here map to the platform ids of the started threads.
 * DMA end handlers are not interrupts on the PC: the port calls them where the transfer ends.
 */
#include <string.h>
#include <stddef.h>
#include "upp.h"
#include "sw2e_ee_kernel.h"   /* the ee_ names: CreateThread etc. are also kernel32 functions */

extern const upp_platform *sw2e_platform;
#define P sw2e_platform

/* ee_sema_t */
typedef struct {
    int count, max_count, init_count, wait_threads;
    unsigned attr, option;
} SemaParam;

/* ee_thread_t */
typedef struct {
    int status;
    void (*entry)(void *);
    void *stack;
    int stack_size;
    void *gp;
    int priority;
    int option;
} ThreadParam;

#define MAX_THREADS 32
/* PS2 id -> its entry, priority and platform id (-1 while dormant); 1 = the run() thread */
static struct { void (*entry)(void *); int priority; int id; } g_threads[MAX_THREADS] = { { 0, 0, -1 }, { 0, 1, 0 } };
static int g_nthreads = 2;

static int plat_id(int thread)
{
    if (thread == 0)                        /* TH_SELF */
        return P->thread_self();
    return thread > 0 && thread < g_nthreads ? g_threads[thread].id : -1;
}

/* ---- semaphores ---- */

void sw2e_dbg_log(const char *f, ...);
/* --opt sw2e.trace_kernel=true logs the semaphores and threads made (debugging) */
#define KLOG(...) do { if (P->option_bool("sw2e.trace_kernel", 0)) sw2e_dbg_log(__VA_ARGS__); } while (0)
/* the semaphores alive (save states adjust their counts) */
#define MAX_SEMAS 256
static unsigned char g_sema_alive[MAX_SEMAS];

int CreateSema(SemaParam *p)
{
    int id = P->event_create(p->init_count, p->max_count);

    if (id > 0 && id < MAX_SEMAS)
        g_sema_alive[id] = 1;
    KLOG("[kernel] CreateSema(%d, %d) = %d at frame %llu", p->init_count, p->max_count, id,
                 (unsigned long long)P->frame_count());
    return id;
}
int DeleteSema(int sema)
{
    KLOG("[kernel] DeleteSema %d at frame %llu", sema, (unsigned long long)P->frame_count());
    if (sema > 0 && sema < MAX_SEMAS)
        g_sema_alive[sema] = 0;
    P->event_destroy(sema);
    return sema;
}
void sw2e_irq_running(void);
void sw2e_irq_waiting(void);
static void deliver(void);

void sw2e_quit(void);

/* The run is ending (window closed, --frames reached): runtimes without stop_requested say no. */
static int stopping(void)
{
    return P->size >= (uint32_t)(offsetof(upp_platform, stop_requested) + sizeof(void *))
        && P->stop_requested && P->stop_requested();
}

/* Waits on the semaphore, leaving (sw2e_quit) when the run is ending: checked first, since the
 * game's frame semaphores stay signalled (their handlers run from the DMA ends), and while it
 * waits. */
int WaitSema(int sema)
{
    int r;

    if (stopping())
        sw2e_quit();
    sw2e_irq_waiting();
    /* A game running late finds its frame semaphore signalled every time and never blocks: the disc
     * reader (priority 5, below the main thread's 2) then never got its turn, and a battle whose
     * time was up waited for ever for a file. Hand the turn to a ready thread first. */
    P->sleep_us(0);
    while ((r = P->event_wait(sema, 20000)) == 0)
        if (stopping()) {
            sw2e_irq_running();
            sw2e_quit();
        }
    sw2e_irq_running();
    return r ? sema : -1;
}

int PollSema(int sema)
{
    deliver();
    return P->event_wait(sema, 0) ? sema : -1;
}
int SignalSema(int sema) { P->event_signal(sema); return sema; }
int iSignalSema(int sema) { P->event_signal(sema); return sema; }

static int refer(int sema, SemaParam *status)
{
    int n = P->event_count(sema);

    if (n < 0)
        return -1;
    memset(status, 0, sizeof(*status));
    status->count = n;
    /* The platform does not tell how many threads wait. A count of 0 is taken as "someone may
     * wait": the game's vblank handler signals its frame semaphore only when a thread waits, so
     * with this a frame can at most be signalled once ahead. */
    status->wait_threads = n == 0;
    return sema;
}

int ReferSemaStatus(int sema, void *status) { return refer(sema, status); }
int iReferSemaStatus(int sema, void *status) { return refer(sema, status); }

/* ---- threads ---- */

int CreateThread(ThreadParam *p)
{
    int i = g_nthreads;

    if (i >= MAX_THREADS)
        return -1;
    g_nthreads++;
    g_threads[i].entry = p->entry;
    g_threads[i].priority = p->priority;
    g_threads[i].id = -1;
    KLOG("[kernel] CreateThread %d priority %d at frame %llu", i, p->priority, (unsigned long long)P->frame_count());
    return i;
}

/* A started PS2 thread: counted as running for the interrupt gate while its entry runs. */
static struct { void (*entry)(void *); void *arg; } g_start[MAX_THREADS];

static void thread_entry(void *k)
{
    int i = (int)(size_t)k;

    sw2e_irq_running();
    g_start[i].entry(g_start[i].arg);
    sw2e_irq_waiting();
}

/* StartThread(thread, arg): the dormant thread starts on a platform thread. */
int StartThread(int thread, void *arg)
{
    if (thread <= 0 || thread >= g_nthreads || g_threads[thread].id >= 0)
        return -1;
    g_start[thread].entry = g_threads[thread].entry;
    g_start[thread].arg = arg;
    g_threads[thread].id = P->thread_create(thread_entry, (void *)(size_t)thread, g_threads[thread].priority);
    return g_threads[thread].id >= 0 ? thread : -1;
}

int GetThreadId(void)
{
    int self = P->thread_self(), i;

    for (i = 1; i < g_nthreads; i++)
        if (g_threads[i].id == self)
            return i;
    return 1;
}

int ChangeThreadPriority(int thread, int priority)
{
    int id = plat_id(thread);

    if (thread > 0 && thread < g_nthreads)
        g_threads[thread].priority = priority;
    if (id >= 0)
        P->thread_set_priority(id, priority);
    return thread;
}

int SleepThread(void)
{
    sw2e_irq_waiting();
    P->thread_sleep();
    sw2e_irq_running();
    if (stopping())
        sw2e_quit();                     /* woken by a thread that left (sw2e_quit) */
    return 0;
}

int WakeupThread(int thread)
{
    int id = plat_id(thread);

    if (id >= 0)
        P->thread_wakeup(id);
    return thread;
}

int iWakeupThread(int thread) { return WakeupThread(thread); }

int TerminateThread(int thread)
{
    int id = plat_id(thread);

    if (id >= 0)
        P->thread_terminate(id);
    return thread;
}

int DeleteThread(int thread)
{
    if (thread > 0 && thread < g_nthreads)
        g_threads[thread].id = -1;          /* the PS2 id may be started again */
    return thread;
}

void ExitThread(void) { sw2e_irq_waiting(); P->thread_exit(); }

/* ---- cache: nothing to flush on the PC ---- */

void FlushCache(int a) { (void)a; }
void iFlushCache(int a) { (void)a; }

/* ---- DMA end handlers: kept so the port can call them where a transfer ends ---- */

/* Several handlers per channel, as on the PS2 (each Add gives an id; Remove takes that one out). */
#define DMAC_SLOTS 8
static int (*g_dmac[16][DMAC_SLOTS])(int);

int AddDmacHandler(int channel, int (*handler)(int), int next)
{
    int k;

    (void)next;
    if (channel < 0 || channel >= 16)
        return -1;
    for (k = 0; k < DMAC_SLOTS; k++)
        if (g_dmac[channel][k] == 0) {
            g_dmac[channel][k] = handler;
            return channel * DMAC_SLOTS + k + 1;
        }
    return -1;
}

int RemoveDmacHandler(int channel, int id)
{
    int k = id - 1 - channel * DMAC_SLOTS;

    if (channel >= 0 && channel < 16 && k >= 0 && k < DMAC_SLOTS)
        g_dmac[channel][k] = 0;
    return channel;
}

/* Calls every handler of channel `channel` (the transfer's end). */
static int dmac_dispatch(int channel)
{
    int k, r = 0;

    if (channel < 0 || channel >= 16)
        return 0;
    for (k = 0; k < DMAC_SLOTS; k++)
        if (g_dmac[channel][k])
            r = g_dmac[channel][k](channel);
    return r;
}

/* What the port's transfer code calls when channel `channel`'s transfer ends (0 = no handler). */
int (*sw2e_dmac_handler(int channel))(int)
{
    int k;

    if (channel < 0 || channel >= 16)
        return 0;
    for (k = 0; k < DMAC_SLOTS; k++)
        if (g_dmac[channel][k])
            return dmac_dispatch;
    return 0;
}

/* The game's _gp (the MIPS global pointer): only stored in thread parameters, unused on the PC. */
unsigned char _gp[16];

/* 0x00128F20: StartThread(thread, arg) as the game calls it, by address (Sony's wrapper) */
void func_00128F20(int thread, void *arg)
{
    StartThread(thread, arg);
}

/* SetAlarm(ticks, handler, arg) / ReleaseAlarm(id): the game only uses alarms as time limits for
 * long searches (the handler sets a stop flag). The PC is fast enough: they never go off. */
unsigned int func_00133B30(int ticks, void *handler, int *arg)
{
    (void)ticks; (void)handler; (void)arg;
    return 1;
}

void func_00133D50(void *id) { (void)id; }

/* ---- interrupts: the vertical blank handlers run as on the console ----
 * On the console an interrupt stops the running thread while its handler runs, so the game never
 * sees a handler half-way (it does not bracket everything with DI / EI). The runtime's tick runs
 * at the same time as the game's threads, so the handlers are gated here:
 *   - on the tick, they run at once only when every PS2 thread is waiting in a kernel call;
 *   - otherwise the tick is kept, and the running thread runs the handlers at its next kernel
 *     call, as if the interrupt had come at that moment (not while DI is in force).
 * g_gate holds 2 per PS2 thread running (not in a kernel wait), plus 1 while the tick runs the
 * handlers. */
#include <stdatomic.h>

static atomic_int g_gate, g_pending, g_di;
atomic_int sw2e_irq_stats[4];           /* ticks run at once, ticks kept, ticks delivered, ticks dropped */
/* The vertical blank chain (0x00560830 / 0x00560840 on the PS2): slot k holds the handler with
 * id k + 1, 0 when free; 10 slots as on the console (ids 1-10). The order does not matter to the
 * game's handlers (frame flip, movie pad timer), so they run in slot order. */
static int (*volatile g_vbl[16])(int);
static int g_nvbl;                      /* slots in use are below this */

int sw2e_irq_add(int (*handler)(int))
{
    int k;

    for (k = 0; k < 10 && g_vbl[k]; k++)
        ;
    if (k >= 10)
        return -1;
    g_vbl[k] = handler;
    if (k >= g_nvbl)
        g_nvbl = k + 1;
    return k + 1;
}

/* Removes the handler with this id: 0, or -1 when there is none. */
int sw2e_irq_remove(int id)
{
    if (id < 1 || id > 10 || !g_vbl[id - 1])
        return -1;
    g_vbl[id - 1] = 0;
    return 0;
}

static void run_handlers(void)
{
    int i;

    for (i = 0; i < g_nvbl; i++) {
        int (*h)(int) = g_vbl[i];

        if (h)
            h(2);                       /* INTC cause 2: the start of the vertical blank */
    }
}

/* The runtime's tick (a vblank callback). */
void sw2e_irq_tick(void *arg)
{
    int s = 0;

    (void)arg;
    if (atomic_load(&g_di) == 0 && atomic_compare_exchange_strong(&g_gate, &s, 1)) {
        run_handlers();
        atomic_fetch_sub(&g_gate, 1);
        atomic_fetch_add(&sw2e_irq_stats[0], 1);
    } else {
        atomic_fetch_add(&g_pending, 1);
        atomic_fetch_add(&sw2e_irq_stats[1], 1);
    }
}

/* On a running PS2 thread: the ticks kept for it. */
static void deliver(void)
{
    int n;

    if (atomic_load(&g_di) != 0)
        return;
    n = atomic_exchange(&g_pending, 0);
    if (n > 2) {
        atomic_fetch_add(&sw2e_irq_stats[3], n - 2);
        n = 2;                          /* a late thread catches up, but not with a burst */
    }
    atomic_fetch_add(&sw2e_irq_stats[2], n);
    while (n-- > 0)
        run_handlers();
}

/* A PS2 thread starts running (or comes back from a wait) / stops (waits or ends). */
void sw2e_irq_running(void)
{
    for (;;) {
        int s = atomic_load(&g_gate);

        if ((s & 1) == 0 && atomic_compare_exchange_weak(&g_gate, &s, s + 2))
            break;
    }
    deliver();
}

void sw2e_irq_waiting(void)
{
    deliver();
    atomic_fetch_sub(&g_gate, 2);
}

void sw2e_di(void) { atomic_fetch_add(&g_di, 1); }
void sw2e_ei(void)
{
    if (atomic_fetch_sub(&g_di, 1) <= 1) {
        atomic_store(&g_di, 0);
        deliver();
    }
}

/* ---- save states (save_state.c): the handler tables and the semaphores' counts ---- */

#include <stdio.h>
void sw2e_st_raw(FILE *f, int save, void *p, size_t n);
void sw2e_st_code(FILE *f, int save, void **p);

void sw2e_kernel_state(FILE *f, int save)
{
    int c, k, id, n = 0;

    for (c = 0; c < 16; c++)
        for (k = 0; k < DMAC_SLOTS; k++)
            sw2e_st_code(f, save, (void **)&g_dmac[c][k]);
    sw2e_st_raw(f, save, &g_nvbl, sizeof(g_nvbl));
    for (k = 0; k < 16; k++)
        sw2e_st_code(f, save, (void **)&g_vbl[k]);
    if (save) {
        for (id = 1; id < MAX_SEMAS; id++)
            n += g_sema_alive[id];
        sw2e_st_raw(f, 1, &n, sizeof(n));
        for (id = 1; id < MAX_SEMAS; id++)
            if (g_sema_alive[id]) {
                int count = P->event_count(id);

                sw2e_st_raw(f, 1, &id, sizeof(id));
                sw2e_st_raw(f, 1, &count, sizeof(count));
            }
        return;
    }
    sw2e_st_raw(f, 0, &n, sizeof(n));
    for (k = 0; k < n; k++) {
        int count, now;

        id = 0;
        count = 0;
        sw2e_st_raw(f, 0, &id, sizeof(id));
        sw2e_st_raw(f, 0, &count, sizeof(count));
        if (id <= 0 || id >= MAX_SEMAS || !g_sema_alive[id]) {
            P->log(1, "load state: semaphore %d does not exist in this run", id);
            continue;
        }
        while ((now = P->event_count(id)) > count && P->event_wait(id, 0))
            ;
        while ((now = P->event_count(id)) < count)
            P->event_signal(id);
    }
}
