/*
 * save_state.c - save states of the PC port (a testing aid): the whole game at the end of a pass
 * of the scene manager's loop, reloaded at the start of the loop of a new run.
 *
 * The game's state is nearly all in the PS2 memory model (RAM, scratchpad, the hardware register
 * stand-ins); the rest lives in the port: the kernel's DMA / vblank handler tables and semaphore
 * counts (ps2_kernel.c), the open files (ps2_iop.c), the C library heap (ps2_libc.c), the music
 * (ps2_sound.c), the PC pointers stored as PS2 addresses (sw2e_entry.c), and the GS's memory, which the runtime cannot give
 * back: the port records every image sent to the GS (the last one at each place) and the last
 * value of each GS register, and sends them again after a load.
 *
 *   --opt sw2e.save_state=PATH   records, and saves to PATH at the first pass where
 *        sw2e.save_frame=F  (the runtime's frame F or later), or
 *        sw2e.save_scene=N  (scene N has run sw2e.save_delay passes, default 300), or
 *        sw2e.save_word=ADDR=VALUE  (the 32-bit word at hex PS2 address ADDR has held the
 *                     decimal VALUE for sw2e.save_delay passes in a row)
 *        and the disc reader is idle; and any time Select + L1 + R1 are pressed on pad 1
 *        (keyboard: Backspace + Q + E), overwriting PATH.
 *   --opt sw2e.load_state=PATH   loads PATH before the loop's first pass.
 *
 * States survive rebuilds: game functions are saved as their PS2 code addresses. The port's own
 * handlers (none so far) would only load in the same build. The VU1 memory is kept when sw2e.vu1
 * is on. Not saved: the VIF1 registers, sound effects, movies.
 * The files hold game data (the RAM): keep them out of the repository (build/ is ignored).
 */
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "upp.h"

extern unsigned char *sw2e_ram, *sw2e_spr, *sw2e_hw, *sw2e_gs;
extern const upp_platform *sw2e_platform;
#define P sw2e_platform

typedef unsigned long long u64;

/* ---- file helpers, used by the other port files' sections ---- */

/* The executable's anchor: code pointers are saved as offsets from it. */
void sw2e_state_anchor(void) {}

static int g_ok;

void sw2e_st_raw(FILE *f, int save, void *p, size_t n)
{
    if (!g_ok)
        return;
    if (save ? fwrite(p, 1, n, f) != n : fread(p, 1, n, f) != n)
        g_ok = 0;
}

/* A function pointer, or 0: a game function as its PS2 code address (which every build keeps),
 * a function of the port as its offset in the executable (that build only). */
unsigned int sw2e_code_addr_try(void *fn);
void *sw2e_func_try(unsigned int a);

void sw2e_st_code(FILE *f, int save, void **p)
{
    int kind = 0;                       /* 0 none, 1 PS2 code address, 2 offset in the executable */
    long long v = 0;

    if (save && *p) {
        unsigned int a = sw2e_code_addr_try(*p);

        kind = a ? 1 : 2;
        v = a ? (long long)a : (long long)((uintptr_t)*p - (uintptr_t)sw2e_state_anchor);
    }
    sw2e_st_raw(f, save, &kind, sizeof(kind));
    sw2e_st_raw(f, save, &v, sizeof(v));
    if (save)
        return;
    if (kind == 1) {
        *p = sw2e_func_try((unsigned int)v);
        if (!*p)
            P->log(1, "load state: no function at PS2 address 0x%08X in this build", (unsigned int)v);
    } else {
        *p = kind == 2 ? (void *)((uintptr_t)sw2e_state_anchor + (intptr_t)v) : 0;
    }
}

static void section(FILE *f, int save, const char *name)
{
    char tag[8] = { 0 }, got[8] = { 0 };

    strncpy(tag, name, sizeof(tag));
    memcpy(got, tag, sizeof(got));
    sw2e_st_raw(f, save, got, sizeof(got));
    if (!save && g_ok && memcmp(got, tag, sizeof(tag)) != 0) {
        P->log(0, "save state: section %s expected, the file differs", name);
        g_ok = 0;
    }
}

/* ---- the other files' sections ---- */

void sw2e_kernel_state(FILE *f, int save);
void sw2e_iop_state(FILE *f, int save);
void sw2e_libc_state(FILE *f, int save);
void sw2e_sound_state(FILE *f, int save);
void sw2e_entry_state(FILE *f, int save);
void sw2e_gs_state(FILE *f, int save);


/* ---- the GS recorder ---- */

#define MAX_IMAGE_BYTES (96u << 20)

typedef struct Image {
    u64 bitbltbuf, trxpos, trxreg;
    unsigned char *data;
    size_t size, cap;
    struct Image *prev, *next;          /* oldest first */
} Image;

static atomic_flag g_gs_lock = ATOMIC_FLAG_INIT;
static int g_recording = -1;            /* -1: not decided yet */
static Image *g_first, *g_last;
static size_t g_image_bytes;
static u64 g_reg[0x64];
static unsigned char g_reg_seen[0x64];
static u64 g_priv[0x100];
static unsigned char g_priv_seen[0x100];

/* the GIF parser */
static struct {
    int in_tag;                         /* 0: a tag comes next */
    int flg, nreg, i;
    u64 regs;
    unsigned left;                      /* quadwords (or 64-bit words for REGLIST) left */
    Image *img;                         /* the image being received */
    size_t img_want;
} G;

static int bits_per_pixel(int psm)
{
    switch (psm) {
    case 0x01: case 0x31:                                   /* CT24, Z24 */
        return 24;
    case 0x02: case 0x0A: case 0x32: case 0x3A:             /* CT16, CT16S, Z16, Z16S */
        return 16;
    case 0x13: case 0x1B:                                   /* T8, T8H */
        return 8;
    case 0x14: case 0x24: case 0x2C:                        /* T4, T4HL, T4HH */
        return 4;
    }
    return 32;                                              /* CT32, Z32 */
}

static void image_unlink(Image *m)
{
    if (m->prev) m->prev->next = m->next; else g_first = m->next;
    if (m->next) m->next->prev = m->prev; else g_last = m->prev;
    m->prev = m->next = 0;
}

static void image_append(Image *m)
{
    m->prev = g_last;
    m->next = 0;
    if (g_last) g_last->next = m; else g_first = m;
    g_last = m;
}

static void image_free(Image *m)
{
    g_image_bytes -= m->cap;
    free(m->data);
    free(m);
}

/* An image is complete: it replaces the one sent before at the same place. */
static void image_done(Image *m)
{
    Image *o;

    for (o = g_first; o; o = o->next)
        if ((o->bitbltbuf >> 32) == (m->bitbltbuf >> 32) && (o->trxpos >> 32) == (m->trxpos >> 32)
            && o->trxreg == m->trxreg) {
            image_unlink(o);
            image_free(o);
            break;
        }
    image_append(m);
    while (g_image_bytes > MAX_IMAGE_BYTES && g_first && g_first != m) {
        o = g_first;
        image_unlink(o);
        image_free(o);
    }
}

static void gs_reg(int addr, u64 v)
{
    if (addr < 0 || addr >= 0x64)
        return;
    g_reg[addr] = v;
    g_reg_seen[addr] = 1;
    if (addr == 0x53) {                 /* TRXDIR */
        if (G.img) {                    /* the previous one never ended */
            image_free(G.img);
            G.img = 0;
        }
        if ((v & 3) == 0) {             /* host -> local */
            u64 w = g_reg[0x52] & 0xFFF, h = (g_reg[0x52] >> 32) & 0xFFF;
            size_t bytes = (size_t)(w * h * bits_per_pixel((int)(g_reg[0x50] >> 56) & 0x3F) / 8);
            Image *m;

            if (bytes == 0 || bytes > (16u << 20))
                return;
            m = calloc(1, sizeof(*m));
            if (!m)
                return;
            m->bitbltbuf = g_reg[0x50];
            m->trxpos = g_reg[0x51];
            m->trxreg = g_reg[0x52];
            m->cap = (bytes + 15) & ~(size_t)15;
            m->data = malloc(m->cap);
            if (!m->data) {
                free(m);
                return;
            }
            g_image_bytes += m->cap;
            G.img = m;
            G.img_want = m->cap;
        }
    }
}

static void gs_feed(const u64 *q, size_t qwords)
{
    size_t k;

    for (k = 0; k < qwords; k++, q += 2) {
        if (!G.in_tag) {
            unsigned nloop = (unsigned)(q[0] & 0x7FFF);

            G.flg = (int)(q[0] >> 58) & 3;
            G.nreg = (int)(q[0] >> 60) & 0xF;
            if (G.nreg == 0)
                G.nreg = 16;
            G.regs = q[1];
            G.i = 0;
            if (G.flg == 0)
                G.left = nloop * G.nreg;
            else if (G.flg == 1)
                G.left = nloop * G.nreg;          /* 64-bit words */
            else
                G.left = nloop;
            G.in_tag = G.left != 0;
            continue;
        }
        if (G.flg == 0) {                         /* PACKED */
            int reg = (int)(G.regs >> (4 * (G.i % G.nreg))) & 0xF;

            if (reg == 0xE)                       /* A+D */
                gs_reg((int)(q[1] & 0xFF), q[0]);
            G.i++;
            G.left--;
        } else if (G.flg == 1) {                  /* REGLIST: two words a quadword */
            G.left = G.left > 2 ? G.left - 2 : 0;
        } else {                                  /* IMAGE */
            if (G.img) {
                if (G.img->size + 16 <= G.img_want) {
                    memcpy(G.img->data + G.img->size, q, 16);
                    G.img->size += 16;
                }
                if (G.img->size >= G.img_want) {
                    image_done(G.img);
                    G.img = 0;
                }
            }
            G.left--;
        }
        if (G.left == 0)
            G.in_tag = 0;
    }
}

static int recording(void)
{
    if (g_recording < 0)
        g_recording = P->option_string("sw2e.save_state", "")[0] != 0;
    return g_recording;
}

/* ps2_gs.c: every packet sent to the GS, every privileged register. */
void sw2e_state_gs_packets(const void *data, size_t qwords)
{
    if (!recording())
        return;
    while (atomic_flag_test_and_set(&g_gs_lock))
        ;
    gs_feed((const u64 *)data, qwords);
    atomic_flag_clear(&g_gs_lock);
}

void sw2e_state_gs_priv(unsigned int reg, u64 value)
{
    if (!recording() || reg >= 0x100)
        return;
    g_priv[reg] = value;
    g_priv_seen[reg] = 1;
}

/* A packet sent again after a load: recorded too, so that a later save holds it. */
static void resend(const void *data, size_t qwords)
{
    sw2e_state_gs_packets(data, qwords);
    P->gs_packets(data, qwords);
}

/* registers not sent again: drawing kicks, transfers, signals */
static int replayable(int r)
{
    return !(r <= 0x05 || r == 0x0C || r == 0x0D || r == 0x0F || (r >= 0x50 && r <= 0x54) || r >= 0x60);
}

static void gs_state(FILE *f, int save)
{
    unsigned n = 0;
    Image *m;

    if (save) {
        while (atomic_flag_test_and_set(&g_gs_lock))
            ;
        for (m = g_first; m; m = m->next)
            n++;
        sw2e_st_raw(f, 1, &n, sizeof(n));
        for (m = g_first; m; m = m->next) {
            u64 size = m->size;

            sw2e_st_raw(f, 1, &m->bitbltbuf, 8);
            sw2e_st_raw(f, 1, &m->trxpos, 8);
            sw2e_st_raw(f, 1, &m->trxreg, 8);
            sw2e_st_raw(f, 1, &size, 8);
            sw2e_st_raw(f, 1, m->data, m->size);
        }
        sw2e_st_raw(f, 1, g_reg, sizeof(g_reg));
        sw2e_st_raw(f, 1, g_reg_seen, sizeof(g_reg_seen));
        sw2e_st_raw(f, 1, g_priv, sizeof(g_priv));
        sw2e_st_raw(f, 1, g_priv_seen, sizeof(g_priv_seen));
        atomic_flag_clear(&g_gs_lock);
        P->log(2, "save state: %u GS images (%.1f MB)", n, g_image_bytes / 1048576.0);
        return;
    }

    /* load: send the images, then the registers */
    sw2e_st_raw(f, 0, &n, sizeof(n));
    {
        unsigned i, sent = 0;
        u64 *buf = 0;
        size_t cap = 0;

        for (i = 0; i < n && g_ok; i++) {
            u64 hdr[3], size;
            size_t q, at, chunk;

            sw2e_st_raw(f, 0, hdr, sizeof(hdr));
            sw2e_st_raw(f, 0, &size, 8);
            if (!g_ok || size > (16u << 20))
                break;
            q = (size_t)(size + 15) / 16;
            if (cap < (q + 6) * 16) {
                free(buf);
                cap = (q + 6) * 16;
                buf = malloc(cap);
                if (!buf) {
                    g_ok = 0;
                    break;
                }
            }
            memset(buf, 0, cap);
            /* a PACKED A+D tag: BITBLTBUF, TRXPOS, TRXREG, TRXDIR */
            buf[0] = 4 | (u64)1 << 60;
            buf[1] = 0xE;
            buf[2] = hdr[0]; buf[3] = 0x50;
            buf[4] = hdr[1]; buf[5] = 0x51;
            buf[6] = hdr[2]; buf[7] = 0x52;
            buf[8] = 0;      buf[9] = 0x53;
            resend(buf, 5);
            sw2e_st_raw(f, 0, buf + 2, (size_t)size);
            for (at = 0; at < q; at += chunk) {
                chunk = q - at > 0x7FFF ? 0x7FFF : q - at;
                {
                    u64 tag[2] = { chunk | (u64)2 << 58, 0 };

                    resend(tag, 1);
                }
                resend(buf + 2 + at * 2, chunk);
            }
            sent++;
        }
        free(buf);
        sw2e_st_raw(f, 0, g_reg, sizeof(g_reg));
        sw2e_st_raw(f, 0, g_reg_seen, sizeof(g_reg_seen));
        sw2e_st_raw(f, 0, g_priv, sizeof(g_priv));
        sw2e_st_raw(f, 0, g_priv_seen, sizeof(g_priv_seen));
        if (g_ok) {
            u64 pk[2 + 2 * 0x64];
            int r, k = 0;

            for (r = 0; r < 0x64; r++)
                if (g_reg_seen[r] && replayable(r)) {
                    pk[2 + 2 * k] = g_reg[r];
                    pk[3 + 2 * k] = (u64)r;
                    k++;
                }
            pk[0] = (u64)k | (u64)1 << 15 | (u64)1 << 60;
            pk[1] = 0xE;
            if (k)
                resend(pk, (size_t)k + 1);
            for (r = 0; r < 0x100; r++)
                if (g_priv_seen[r])
                    {
                    sw2e_state_gs_priv((unsigned)r, g_priv[r]);
                    P->gs_privileged((uint32_t)r, g_priv[r]);
                }
        }
        P->log(2, "load state: %u GS images sent again", sent);
    }
}

/* ---- the state file ---- */

#define MAGIC "SW2STATE"
#define VERSION 5               /* 4: the IOP memory and the sound driver; 5: the whole VU1 / VIF1 state (2026-12-02) */

static int state_file(FILE *f, int save)
{
    char magic[8];
    int version = VERSION;

    g_ok = 1;
    memcpy(magic, MAGIC, 8);
    sw2e_st_raw(f, save, magic, 8);
    sw2e_st_raw(f, save, &version, sizeof(version));
    if (!save && (memcmp(magic, MAGIC, 8) != 0 || version != VERSION)) {
        P->log(0, "load state: not a save state of this port (version %d)", version);
        return 0;
    }
    section(f, save, "ram");
    sw2e_st_raw(f, save, sw2e_ram, 0x02000000);
    sw2e_st_raw(f, save, sw2e_spr, 0x4000);
    sw2e_st_raw(f, save, sw2e_hw, 0x10000);
    sw2e_st_raw(f, save, sw2e_gs, 0x2000);
    section(f, save, "kernel");
    sw2e_kernel_state(f, save);
    section(f, save, "iop");
    sw2e_iop_state(f, save);
    section(f, save, "libc");
    sw2e_libc_state(f, save);
    section(f, save, "entry");
    sw2e_entry_state(f, save);
    section(f, save, "sound");
    sw2e_sound_state(f, save);
    section(f, save, "vu1");
    sw2e_gs_state(f, save);
    section(f, save, "gs");
    gs_state(f, save);
    section(f, save, "end");
    return g_ok;
}

static int g_pending;                   /* a save waits for the disc reader (1 key, 2 auto) */

static void save_now(const char *path)
{
    FILE *f = fopen(path, "wb");

    if (!f) {
        P->log(0, "save state: cannot write %s", path);
        return;
    }
    if (state_file(f, 1))
        P->log(2, "save state: written to %s at frame %llu (scene 0x%02X)", path,
               (unsigned long long)P->frame_count(), *(unsigned *)(sw2e_ram + 0x45D898));
    else
        P->log(0, "save state: writing %s failed", path);
    fclose(f);
}

/* Called at the end of each pass of the scene manager's loop: saves when asked (once by frame or
 * scene, any time with Select + L1 + R1 held on pad 1). */
void sw2e_state_pass(void)
{
    static long long scene_passes;
    static unsigned last_scene = 0xFFFFFFFFu;
    static int held, auto_done;
    const char *path;
    unsigned scene = *(unsigned *)(sw2e_ram + 0x45D898);    /* the current scene */
    int frame, want, delay, keys = 0, due = 0;
    upp_pad pad;

    if (!recording())
        return;
    path = P->option_string("sw2e.save_state", "");
    if (scene != last_scene) {
        last_scene = scene;
        scene_passes = 0;
    }
    scene_passes++;
    memset(&pad, 0, sizeof(pad));
    P->pad_read(0, &pad);
    if (pad.connected) {
        unsigned need = UPP_BTN_SELECT | UPP_BTN_L1 | UPP_BTN_R1;

        keys = (pad.buttons & need) == need;
    }
    if (keys && !held)
        due = 1;
    held = keys;
    if (!auto_done) {
        frame = (int)P->option_number("sw2e.save_frame", -1);
        want = (int)P->option_number("sw2e.save_scene", -1);
        delay = (int)P->option_number("sw2e.save_delay", 300);
        if ((frame >= 0 && P->frame_count() >= (uint64_t)frame)
            || (want >= 0 && scene == (unsigned)want && scene_passes >= delay))
            due = 2;
        {
            static int word_passes;
            const char *w = P->option_string("sw2e.save_word", "");
            char *e;
            unsigned long a = strtoul(w, &e, 16);

            if (w[0] && *e == '=' && a + 4 <= 0x02000000ul
                && *(const int *)(sw2e_ram + a) == (int)strtol(e + 1, NULL, 10)) {
                if (++word_passes >= delay)
                    due = 2;
            } else {
                word_passes = 0;
            }
        }
    }
    if (g_pending)
        due = due ? due : g_pending;
    if (!due)
        return;
    if (*(int *)(sw2e_ram + 0x561810) != 0) {               /* the disc reader is busy: next pass */
        g_pending = due;
        return;
    }
    g_pending = 0;
    if (due == 2)
        auto_done = 1;
    save_now(path);
}

/* Called at the start of the scene manager's loop: 1 when a state was loaded (the loop then goes
 * on with the loaded scene, without entering it again). */
int sw2e_state_load_now(void)
{
    static int done;
    const char *path;
    FILE *f;
    int ok;

    if (done)
        return 0;
    done = 1;
    path = P->option_string("sw2e.load_state", "");
    if (!path[0])
        return 0;
    f = fopen(path, "rb");
    if (!f) {
        P->log(0, "load state: cannot read %s", path);
        return 0;
    }
    ok = state_file(f, 0);
    fclose(f);
    if (!ok) {
        P->fatal("load state: %s could not be loaded (see the log)", path);
        return 0;
    }
    P->log(2, "load state: %s loaded at frame %llu (scene 0x%02X)", path, (unsigned long long)P->frame_count(),
           *(unsigned *)(sw2e_ram + 0x45D898));
    return 1;
}
