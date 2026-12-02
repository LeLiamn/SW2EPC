/*
 * koei_snd.c - the sound-effect part of Koei's IOP sound driver (KOEI_Sound_Driver, RPC server
 * "KSNI" 0x4B534E49), decompiled from the disc's IOP module 8 for the PC build
 * (docs/iop_sound.md sections 1-4).
 *
 * The game sends packed commands (note on, key off, stop, updates, port volume); the driver
 * picks voices among the 41 the game leaves it (priority, age, per-port limits), and once per
 * tick (120 Hz) or at a command 8 writes the changes to the SPU2: release, KOFF, start address,
 * ADSR, volumes from the 3D levels and the velocity curve, pitch from each sample's own rate,
 * KON. Voices whose envelope reached 0 are freed.
 *
 * Each function keeps its IOP address (KOEI = module offset + 0x27180). Known bugs of the
 * original are kept and marked. One PC difference: a voice keyed on is not freed for a zero
 * ENVX before the SPU2 model has mixed it (the model advances once per frame, not continuously).
 */
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include "upp.h"
#include "koei_snd.h"

extern const upp_platform *sw2e_platform;
#define P sw2e_platform

/* ---- the driver's tables ---- */

typedef struct {                /* 0x58-byte voice record at 0x16080 (voice = core * 24 + n) */
    signed char n;              /* +0x00: n (core 1: n - 24) */
    unsigned char core;         /* +0x01 */
    unsigned char reserved;     /* +0x02: kept for the streams and the music (RPC 0x12) */
    signed char port;           /* +0x03: -1 free */
    signed char bank, prog, note;
    unsigned char off;          /* +0x07: 0, 1 key off, 2 stop */
    int key;                    /* +0x08: the game's instance tag */
    int volume;                 /* +0x0C: 0-1000 */
    unsigned int curve;         /* +0x10: velocity curve 0-5 */
    int priority;               /* +0x14 */
    unsigned int age;           /* +0x18 */
    int port_priority;          /* +0x1C */
    int base_note, detune;      /* +0x20 */
    int transpose, detune2;     /* +0x28 (kept, not used for the pitch) */
    int rate;                   /* +0x30: the sample's rate */
    int a, b;                   /* +0x34: left / right levels, +-0x3FFF */
    unsigned int pitch;         /* +0x3C: pitch word */
    int pan;                    /* +0x40 */
    unsigned short adsr1, adsr2;
    unsigned int ssa;           /* +0x48: start in sound RAM */
    unsigned int attr;          /* +0x4C: mix bits 0-3, core bits 4-5 */
    unsigned char pair, partner;            /* +0x50 */
    unsigned char start, update;            /* +0x52: pending start / update */
    unsigned char s_off, s_start;           /* +0x54: saved during an allocation */
    uint64_t kon_frame;         /* PC: the frame it was keyed on */
} Voice;

typedef struct {                /* 0x58-byte candidate at 0x142E0 */
    int port, bank, prog, note, key, volume;
    unsigned int curve;
    int priority;
    unsigned int age;
    int port_priority, base_note, detune, transpose, detune2;
    unsigned int pitch;
    int rate, pan, a, b;
    int cls;                    /* +0x40: 1 core 0, 2 core 1, 3 either */
    int core;                   /* +0x44 */
    unsigned short adsr1, adsr2;
    unsigned int ssa, attr;
    unsigned char pair;         /* +0x54 */
    signed char placed;         /* +0x55: the voice's n, -1 not placed */
} Cand;

typedef struct {                /* 0xC-byte bank slot at 0x153D0 + port * 0xB4 + slot * 0xC */
    signed char port, slot;
    uint32_t hd;                /* the HD header's IOP address */
    uint32_t bd;                /* the BD body's sound RAM address */
} Bank;

typedef struct {                /* 0x10-byte port record at 0x15F10 */
    signed char active;
    int volume;                 /* 0-0x80 */
    signed char limit;          /* voice limit */
    int priority;
} Port;

static struct {
    Voice v[48];
    Cand c[48];
    Bank bank[16][15];
    Port port[16];
    int envx[2][24];            /* 0x16020 / 0x15370 */
    uint32_t age_lo, age_hi;    /* 0x12F80 / 0x12F84 */
    int pending;                /* 0x12F88: changes pending */
    int mode;                   /* 0x12F8C: output mode */
    signed char res0, res1;     /* 0x16010/11: reserved voices per core */
    signed char need, n1, n2, n3;               /* 0x16012-15: candidates per class */
    signed char port_all, port0, port1;         /* 0x16016-18: this port's voices */
    signed char act0, free0, act1, free1;       /* 0x16019-1C */
} K;

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static int g_started;

void koei_lock(void) { pthread_mutex_lock(&g_lock); }
void koei_unlock(void) { pthread_mutex_unlock(&g_lock); }

static uint64_t frame_now(void)
{
    return P && P->frame_count ? P->frame_count() : 0;
}

/* ---- voice record resets ---- */

/* KOEI 0x000316F4: clears what the voice plays, keeps its flags */
static void voice_clear(int i)
{
    Voice *v = &K.v[i];

    v->port = v->bank = v->prog = v->note = -1;
    v->key = -1;
    v->volume = 0;
    v->curve = 0;
    v->priority = 0;
    v->age = 0;
    v->port_priority = 0;
    v->base_note = v->detune = v->transpose = v->detune2 = 0;
    v->rate = 0;
    v->a = v->b = 0;
    v->pitch = 0;
    v->adsr1 = v->adsr2 = 0;
    v->ssa = 0;
    v->attr = 0;
    v->pair = v->partner = 0;
}

/* KOEI 0x00031838: frees the voice (its flags too, but the saved off request) */
static void voice_free(int i)
{
    Voice *v = &K.v[i];

    voice_clear(i);
    v->off = 0;
    v->start = 0;
    v->update = 0;
    v->s_start = 0;
}

/* ---- reading the SPU2 ---- */

/* KOEI 0x0002DB18: ENVX of every voice */
static void read_envx(void)
{
    int n;

    for (n = 0; n < 24; n++) {
        K.envx[0][n] = sd_get_param(0x500 | n << 1);
        K.envx[1][n] = sd_get_param(0x501 | n << 1);
    }
}

/* ENVX 0 means the sound ended, once the SPU2 model has run since the key on (PC) */
static int ended(int i, int envx)
{
    return envx == 0 && frame_now() >= K.v[i].kon_frame + 2;
}

/* ---- volume and pitch ---- */

static int curve(int x, unsigned int kind)
{
    const int F = 0x3FFF;
    int m = x < 0 ? -x : x, r;

    switch (kind) {                                /* KOEI 0x00034570-0x000348C4 */
    case 1: r = F - m; break;
    case 2: r = m * m / F; break;
    case 3: r = F - m * m / F; break;
    case 4: r = F - (F - m) * (F - m) / F; break;
    case 5: r = (F - m) * (F - m) / F; break;
    default: return x;
    }
    return x < 0 ? -r : r;
}

/* KOEI 0x0003450C: VOLL / VOLR of voice i */
static void voice_volume(int i, int *left, int *right)
{
    Voice *v = &K.v[i];
    int a = v->a, b = v->b, pan = v->pan, l = 0, r = 0;
    int vol = v->volume, pv = K.port[v->port & 15].volume;

    if (v->curve < 6) {
        a = curve(a, v->curve);
        b = curve(b, v->curve);
    }
    *left = *right = 0;
    switch (K.mode) {
    case 0:                                         /* pan, negative = phase inverted */
        if (a > 0) {
            l = (a * vol * pv / 0x1F400) & 0xFFFF;
            if (pan > 0x3F)
                l = l * (0x7F - pan) / 0x3F;
        } else if (a < 0) {
            int t = a * -vol * pv / 0x1F400;

            if (pan > 0x3F)
                t = t * (0x7F - pan) / 0x3F;
            l = 0x7FFF - t;
        }
        if (b > 0) {
            r = (b * vol * pv / 0x1F400) & 0xFFFF;
            if (pan < 0x40)
                r = r * pan / 0x3F;
        } else if (b < 0) {
            int t = b * -vol * pv / 0x1F400;

            if (pan < 0x40)
                t = t * (0x7F - pan) / 0x3F;        /* (sic: 0x7F - pan) */
            r = 0x7FFF - t;
        }
        break;
    case 1:                                         /* pan, magnitudes (the game's default) */
        if (a > 0) {
            l = (a * vol * pv / 0x1F400) & 0xFFFF;
            if (pan > 0x3F)
                l = l * (0x7F - pan) / 0x3F;
        } else if (a < 0) {
            l = a * -vol * pv / 0x1F400;
            if (pan > 0x3F)
                l = l * (0x7F - pan) / 0x3F;
        }
        if (b > 0) {
            r = (b * vol * pv / 0x1F400) & 0xFFFF;
            if (pan < 0x40)
                r = r * pan / 0x3F;
        } else if (b < 0) {
            r = b * -vol * pv / 0x1F400;
            if (pan < 0x40)
                r = r * (0x7F - pan) / 0x3F;        /* (sic) */
        }
        break;
    case 2:                                         /* mono: the larger side on both */
        if (a > 0)
            l = (a * vol * pv / 0x1F400) & 0xFFFF;
        else if (a < 0)
            l = a * -vol * pv / 0x1F400;
        if (b > 0)
            r = (b * vol * pv / 0x1F400) & 0xFFFF;
        else if (b < 0)
            r = b * -vol * pv / 0x1F400;
        if (r < l)
            r = l;
        if (l < r)
            l = r;
        break;
    default:
        return;
    }
    *left = l;
    *right = r;
}

/* KOEI 0x00034024 (and inline in 0x00032320): PITCH from the pitch word and the sample's rate;
 * -1 when the word gives none */
static int voice_pitch(int i)
{
    Voice *v = &K.v[i];
    unsigned int w = v->pitch;
    int q, semi, fine;

    if (!(w & 0x4000))
        return (int)((w * (unsigned int)v->rate) / 48000u);
    q = (int)(w & ~0x4000u);
    if (q == 0x1000)
        return (int)(((unsigned int)v->rate << 12) / 48000u);
    if (q < 0x1000) {
        semi = v->base_note - (0x1000 - q) / 100;
        fine = v->detune - ((0x1000 - q) % 100) * 0x80 / 100;
        if (fine < -0x80) {
            semi--;
            fine += 0x80;
        }
    } else {
        semi = (q - 0x1000) / 100 + v->base_note;
        fine = ((q - 0x1000) % 100) * 0x80 / 100 + v->detune;
        if (fine > 0x80) {
            semi++;
            fine -= 0x80;
        }
    }
    return (int)((sd_note2pitch((short)v->base_note, (short)v->detune, semi & 0xFFFF, (short)fine)
                  * (unsigned int)v->rate) / 48000u);
}

/* ---- apply: what the commands changed, to the SPU2 (KOEI 0x00032320) ---- */

static void apply(void)
{
    uint32_t koff[2] = { 0, 0 }, kon[2] = { 0, 0 }, mix[2][4];
    int c, n, started = 0, offs = 0;
    static const uint16_t mixreg[4] = { 0x1800, 0x1A00, 0x1900, 0x1B00 };   /* VMIXL, R, EL, ER */

    for (n = 0; n < 24; n++) {                      /* release rate 0 for what stops */
        for (c = 0; c < 2; c++) {
            Voice *v = &K.v[c * 24 + n];

            if (v->off == 2 || (v->off == 1 && v->start == 1))
                sd_set_param(0x400 | n << 1 | c, (uint16_t)(v->adsr2 & 0xFFE0));
        }
    }
    for (n = 0; n < 24; n++) {
        for (c = 0; c < 2; c++) {
            if ((unsigned)(K.v[c * 24 + n].off - 1) < 2) {
                koff[c] |= 1u << n;
                offs++;
            }
        }
    }
    if (offs > 0) {
        sd_set_switch(0x1600, koff[0]);
        sd_set_switch(0x1601, koff[1]);
    }
    for (c = 0; c < 2; c++)
        for (n = 0; n < 4; n++)
            mix[c][n] = sd_get_switch(mixreg[n] | c);
    for (n = 0; n < 24; n++) {
        for (c = 0; c < 2; c++) {
            int i = c * 24 + n, k, l, r, p;
            Voice *v = &K.v[i];
            uint16_t e = (uint16_t)(n << 1 | c);

            if (v->start == 1) {
                started++;
                kon[c] |= 1u << n;
                for (k = 0; k < 4; k++) {
                    if (v->attr & (1u << k))
                        mix[c][k] |= 1u << n;
                    else
                        mix[c][k] &= ~(1u << n);
                }
                sd_set_param(0x300 | e, v->adsr1);
                sd_set_param(0x400 | e, v->adsr2);
                sd_set_addr(0x2040 | e, v->ssa);
            } else if (v->update != 1) {
                continue;
            }
            voice_volume(i, &l, &r);
            sd_set_param(0x000 | e, (uint16_t)l);
            sd_set_param(0x100 | e, (uint16_t)r);
            p = voice_pitch(i);
            if (p >= 0)
                sd_set_param(0x200 | e, (uint16_t)p);
        }
    }
    if (started > 0) {
        for (c = 0; c < 2; c++)
            for (n = 0; n < 4; n++)
                sd_set_switch(mixreg[n] | c, mix[c][n]);
        sd_set_switch(0x1500, kon[0]);
        sd_set_switch(0x1501, kon[1]);
        for (c = 0; c < 2; c++)
            for (n = 0; n < 24; n++)
                if (kon[c] & (1u << n))
                    K.v[c * 24 + n].kon_frame = frame_now();
    }
    for (n = 0; n < 24; n++) {                      /* free what ended or stopped */
        Voice *v = &K.v[n], *w = &K.v[24 + n];

        if (v->port != -1) {
            if (v->start == 0 && ended(n, sd_get_param(0x500 | n << 1)))
                voice_free(n);
            if (v->port != -1 && v->start == 0 && v->off == 2)
                voice_free(n);
        }
        if (w->port != -1) {
            if (w->start == 0 && ended(24 + n, sd_get_param(0x501 | n << 1)))
                voice_free(24 + n);
            if (w->port != -1 && w->start == 0 && w->off == 2)
                voice_free(n);                      /* (sic: the core 0 voice) */
        }
    }
    for (n = 0; n < 48; n++) {
        Voice *v = &K.v[n];

        v->off = v->start = v->update = v->s_off = v->s_start = 0;
    }
}

/* ---- the tick (KOEI 0x0002D960 / 0x0002D9A8) ---- */

static void tick(void)
{
    int n;

    read_envx();
    if (K.pending == 1) {
        apply();
        K.pending = 0;
    } else {
        for (n = 0; n < 24; n++) {
            if (K.v[n].port != -1 && ended(n, K.envx[0][n]))
                voice_free(n);
            if (K.v[24 + n].port != -1 && ended(24 + n, K.envx[1][n]))
                voice_free(24 + n);
        }
        for (n = 0; n < 48; n++)
            if (!K.v[n].reserved && K.v[n].port != -1)
                break;
        if (n == 48)
            K.age_lo = K.age_hi = 0;
    }
}

static void *tick_thread(void *arg)
{
    uint64_t next = P->ticks_us();

    (void)arg;
    for (;;) {
        uint64_t now;

        koei_lock();
        tick();
        ksnj_tick();                                /* KOEI 0x00035748 */
        koei_unlock();
        next += 8333;
        now = P->ticks_us();
        if (next > now)
            usleep((useconds_t)(next - now));
        else if (now - next > 100000)
            next = now;
    }
    return 0;
}

/* ---- start-up (KOEI 0x0002DC40, without the thread and timer parts) ---- */

static void tables_init(void)
{
    int n, p, s;

    memset(&K, 0, sizeof(K));
    for (n = 0; n < 24; n++) {
        K.v[n].core = 0;
        K.v[n].n = (signed char)n;
        K.v[n].reserved = 0;
        voice_free(n);
        K.v[24 + n].core = 1;
        K.v[24 + n].n = (signed char)(n - 24);
        K.v[24 + n].reserved = 0;
        voice_free(24 + n);
    }
    for (p = 0; p < 16; p++) {
        for (s = 0; s < 15; s++) {
            K.bank[p][s].port = K.bank[p][s].slot = -1;
            K.bank[p][s].hd = K.bank[p][s].bd = 0;
        }
        K.port[p].active = -1;
        K.port[p].volume = 0x80;
        K.port[p].limit = 0x30;
        K.port[p].priority = 0;
    }
}

static int g_thread_on;

static void start_thread(void)
{
    pthread_t th;

    if (g_thread_on)
        return;
    g_thread_on = 1;
    if (pthread_create(&th, 0, tick_thread, 0) == 0)
        pthread_detach(th);
}

void koei_start(void)
{
    koei_lock();
    if (g_started) {
        koei_unlock();
        return;
    }
    g_started = 1;
    tables_init();
    sd_init();
    koei_unlock();
    if (!sd_ok())
        P->log(1, "sound: the runtime has no SPU2 calls: effects stay silent");
    start_thread();
}

/* ---- building the candidates of a note (KOEI 0x000319B8) ---- */

static int candidates(int port, int bank, int prog, int note, int key, int a, int b,
                      unsigned int pitch, int c, int d, int kind)
{
    Bank *bk = &K.bank[port][bank];
    const unsigned char *hd;
    HdProg pr;
    HdSplit sp[48];
    HdSample sm[48];
    int ns, i, j, k = 0, pp = K.port[port].priority;

    K.need = K.n1 = K.n2 = K.n3 = 0;
    if (bk->port == -1 && bk->slot == -1)
        return -1;
    hd = sw2e_iop_ptr(bk->hd, 0x40);
    memset(K.c, 0, sizeof(K.c));
    if (!hd || hd_check_program(hd, prog) < 0)
        return -1;
    hd = sw2e_iop_ptr(bk->hd, *(const uint32_t *)(hd + 0x1C));
    if (!hd)
        return -1;
    hd_program(hd, prog, &pr);
    K.need = (signed char)hd_sample_count(hd, prog, note, 0x7F);
    ns = hd_splits(hd, prog, note, sp, 48);
    if (ns <= 0)
        return -1;
    for (i = 0; i < ns && i < 48; i++) {
        int curve_kind = hd_sample_set_curve(hd, sp[i].sample_set);
        int nm = hd_samples(hd, sp[i].sample_set, 0x7F, sm, 48);

        for (j = 0; j < nm && j < 48 && k < 48; j++, k++) {
            Cand *cd = &K.c[k];
            HdVag vg = { 0, 0 };
            int x;

            hd_vag(hd, sm[j].vag, &vg);
            cd->port = port;
            cd->bank = bank;
            cd->prog = prog;
            cd->note = note;
            cd->key = key;
            x = sm[j].volume * 1000 / 128 * sp[i].volume / 128 * pr.volume / 128;
            cd->volume = x;
            cd->curve = (unsigned int)curve_kind;
            cd->priority = sm[j].priority;
            cd->port_priority = pp;
            cd->base_note = sm[j].base_note;
            cd->detune = sm[j].detune;
            cd->transpose = sp[i].transpose + pr.transpose;
            cd->detune2 = sp[i].detune + pr.detune;
            cd->pitch = pitch;
            x = sp[i].pan + sm[j].pan + pr.pan - 0x80;
            cd->pan = x < 0 ? 0 : x > 0x7F ? 0x7F : x;
            cd->rate = vg.rate;
            cd->age = K.age_lo;
            if (kind == 2 && k == 0) {
                cd->a = a;
                cd->b = b;
                cd->pair = 1;
            } else if (kind == 2 && k == 1) {
                cd->a = c;
                cd->b = d;
                cd->pair = 2;
            } else {
                cd->a = a;
                cd->b = b;
            }
            cd->adsr1 = (unsigned short)sm[j].adsr1;
            cd->adsr2 = (unsigned short)sm[j].adsr2;
            cd->ssa = bk->bd + vg.offset;
            cd->placed = -1;
            cd->attr = sm[j].attr;
            if ((cd->attr & 0x30) == 0x10) {
                cd->cls = 1;
                K.n1++;
            } else if ((cd->attr & 0x30) == 0x20) {
                cd->cls = 2;
                K.n2++;
            } else {
                cd->cls = 3;
                K.n3++;
            }
            cd->core = -1;
        }
    }
    return 0;
}

/* ---- allocation helpers ---- */

/* KOEI 0x000330BC: free / busy voices per core and this port's voices */
static void count_voices(int port)
{
    int n, c;

    K.port_all = K.port0 = K.port1 = K.act0 = K.free0 = K.act1 = K.free1 = 0;
    for (n = 0; n < 24; n++) {
        for (c = 0; c < 2; c++) {
            Voice *v = &K.v[c * 24 + n];
            int so = v->s_off, ss = v->s_start;

            if (v->reserved)
                continue;
            if (v->port < 0) {
                if (c == 0) K.free0++; else K.free1++;
            } else if ((so == 0 && (ss == 0 || ss == 1)) || (so == 1 && ss == 1)) {
                if (c == 0) K.act0++; else K.act1++;
                if (v->port == port) {
                    K.port_all++;
                    if (c == 0) K.port0++; else K.port1++;
                }
            } else if ((so == 1 && ss == 0) || so == 2) {
                if (c == 0) K.free0++; else K.free1++;
            }
        }
    }
}

static int cand_prio(int k) { return K.c[k].priority + K.c[k].port_priority; }
static int voice_prio(int i) { return K.v[i].priority + K.v[i].port_priority; }

/* KOEI 0x00033310 / 0x000333BC: the unplaced candidate of the class with the lowest / highest
 * priority */
static int cand_lowest(int cls)
{
    int k, best = 0x100, at = 0;

    for (k = 0; k < K.need; k++)
        if (K.c[k].cls == cls && K.c[k].placed == -1 && cand_prio(k) < best) {
            at = k;
            best = cand_prio(k);
        }
    return at;
}

static int cand_highest(int cls)
{
    int k, best = -1, at = 0;

    for (k = 0; k < K.need; k++)
        if (K.c[k].cls == cls && K.c[k].placed == -1 && cand_prio(k) > best) {
            at = k;
            best = cand_prio(k);
        }
    return at;
}

/* KOEI 0x00033468: the first free (or released) voice in [lo, hi); hi when none */
static int voice_first_free(int lo, int hi)
{
    for (; lo < hi; lo++) {
        Voice *v = &K.v[lo];

        if (v->reserved)
            continue;
        if (v->port == -1)
            return lo;
        if (v->port >= 0 && ((v->s_off == 2 && v->start == 0)
                             || (v->s_off == 1 && v->s_start == 0 && v->start == 0)))
            return lo;
    }
    return lo;
}

/* KOEI 0x00033C4C: the same, with the reserved test only on unowned voices */
static int voice_free_any(int lo, int hi)
{
    for (; lo < hi; lo++) {
        Voice *v = &K.v[lo];

        if (((!v->reserved && v->port == -1)
             || (v->port >= 0 && (v->s_off == 2 || (v->s_off == 1 && v->s_start == 0))))
            && v->start == 0)
            return lo;
    }
    return lo;
}

/* the lowest priority (then the oldest) among the voices `ok` accepts */
static int victim(int lo, int hi, int port, int at_limit)
{
    int i, best = 0x100, at = 0;

    for (i = lo; i < hi; i++) {
        Voice *v = &K.v[i];
        int x;

        if (v->reserved || v->port < 0 || v->start != 0)
            continue;
        if (port >= 0 && v->port != port)
            continue;
        if (!((v->s_off == 0 && (v->s_start == 0 || v->s_start == 1)) || (v->s_off == 1 && v->s_start == 1)))
            continue;
        if (at_limit && v->off != 0)
            continue;
        x = voice_prio(i);
        if (x < best)
            best = x;
        else if (x != best || K.v[at].age <= v->age)
            continue;
        at = i;
    }
    return at;
}

/* KOEI 0x00033A5C (any port), 0x00033D24 (this port), 0x000338F8 (this port, all 48, not off) */
#define VICTIM_ANY(lo, hi) victim(lo, hi, -1, 0)
#define VICTIM_OWN(port, lo, hi) victim(lo, hi, port, 0)
#define VICTIM_LIMIT(port) victim(0, 48, port, 1)

/* KOEI 0x00032080: candidate k into voice i */
static void place(int k, int i)
{
    Cand *c = &K.c[k];
    Voice *v = &K.v[i];

    v->port = (signed char)c->port;
    v->bank = (signed char)c->bank;
    v->prog = (signed char)c->prog;
    v->note = (signed char)c->note;
    v->key = c->key;
    v->volume = c->volume;
    v->curve = c->curve;
    v->priority = c->priority;
    v->age = c->age;
    v->port_priority = c->port_priority;
    v->base_note = c->base_note;
    v->detune = c->detune;
    v->transpose = c->transpose;
    v->detune2 = c->detune2;
    v->rate = c->rate;
    v->a = c->a;
    v->b = c->b;
    v->adsr1 = c->adsr1;
    v->adsr2 = c->adsr2;
    v->ssa = c->ssa;
    v->attr = c->attr;
    v->pitch = c->pitch;
    v->pan = c->pan;
    v->pair = c->pair;
    c->placed = v->n;
    c->core = v->core;
}

/* KOEI 0x0003354C: every candidate of the class into a free voice (enough of them) */
static void place_all(int cls)
{
    int lo = cls == 2 ? 24 : 0, hi = cls == 1 ? 24 : 48, k, i;

    for (k = 0; k < K.need; k++) {
        if (K.c[k].cls != cls)
            continue;
        for (i = lo; i < hi; i++) {
            Voice *v = &K.v[i];

            if (v->reserved)
                continue;
            if (v->port == -1) {
                place(k, i);
                v->start = 1;
                break;
            }
            if (v->port >= 0 && ((v->s_off == 2 && v->start == 0)
                                 || (v->s_off == 1 && v->s_start == 0 && v->start == 0))) {
                place(k, i);
                v->off = 1;
                v->start = 1;
                break;
            }
        }
    }
}

/* KOEI 0x00033798: folds this pass's flags into the saved ones */
static void merge(void)
{
    int i;

    for (i = 0; i < 48; i++) {
        Voice *v = &K.v[i];

        if (v->off == 1 && v->start == 0) {
            v->s_off = 1;
            v->s_start = 0;
            voice_clear(i);
        }
        if (v->off == 0 && v->start == 1) {
            v->s_start = 1;
            if (v->s_off != 0)
                v->s_off = 1;
        }
        if (v->off == 1 && v->start == 1) {
            if (v->s_off == 0 && v->s_start == 1) {
                v->s_off = 0;
                v->s_start = 1;
            } else {
                v->s_off = 1;
                v->s_start = 1;
                v->update = 0;
            }
        }
    }
}

static Voice g_snapshot[48];

/* a stolen voice must not outrank the candidate: -0x21 and the table put back otherwise */
static int steal_into(int k, int i)
{
    if (i < 0 || i >= 48)
        return 0;
    if (cand_prio(k) < voice_prio(i)) {
        memcpy(K.v, g_snapshot, sizeof(K.v));
        return -0x21;
    }
    place(k, i);
    K.v[i].off = 1;
    K.v[i].start = 1;
    return 0;
}

static int take_free(int cls, int lo, int hi, int keep_off)
{
    int k = cand_highest(cls), i = voice_first_free(lo, hi);

    if (i >= 48)
        return 0;
    place(k, i);
    K.v[i].start = 1;
    if (keep_off && K.v[i].s_off != 0)
        K.v[i].off = 1;
    return 0;
}

/* one class of a note on (one of the three copies of the block in KOEI 0x0002E5D4) */
static int place_class(int port, int cls, int limit)
{
    int lo = cls == 2 ? 24 : 0, hi = cls == 1 ? 24 : 48;
    int need = cls == 1 ? K.n1 : cls == 2 ? K.n2 : K.n3, i = 0, r, free;

    count_voices(port);
    free = cls == 1 ? K.free0 : cls == 2 ? K.free1 : K.free0 + K.free1;
    if (free < need) {
        if (limit < need + K.port_all) {
            for (; i < free; i++) {
                if (limit <= i + K.port_all)
                    goto own;
                take_free(cls, lo, hi, 0);
            }
            while (i + K.port_all < limit) {
                int k = cand_lowest(cls);

                if ((r = steal_into(k, VICTIM_ANY(lo, hi))) != 0)
                    return r;
                i++;
            }
        own:
            while (i < need) {
                int k = cand_lowest(cls);

                if ((r = steal_into(k, VICTIM_OWN(port, lo, hi))) != 0)
                    return r;
                i++;
            }
        } else {
            for (; i < free; i++)
                take_free(cls, lo, hi, 0);
            while (i < need) {
                int k = cand_lowest(cls);

                if ((r = steal_into(k, VICTIM_ANY(lo, hi))) != 0)
                    return r;
                i++;
            }
        }
    } else if (limit < need + K.port_all) {
        for (; i < limit - K.port_all; i++)
            take_free(cls, lo, hi, 1);
        while (i < need) {
            int k = cand_lowest(cls), v = VICTIM_LIMIT(port);

            if (cand_prio(k) < voice_prio(v)) {
                memcpy(K.v, g_snapshot, sizeof(K.v));
                return -0x21;
            }
            if (cls == 3 || (cls == 1 && v < 24) || (cls == 2 && v >= 24)) {
                place(k, v);
                K.v[v].off = 1;
                K.v[v].start = 1;
            } else {                                /* the port's voice is on the other core */
                int w = voice_free_any(lo, hi);

                K.v[v].off = 1;
                if (w < 48) {
                    place(k, w);
                    K.v[w].start = 1;
                }
            }
            i++;
        }
    } else {
        place_all(cls);
    }
    merge();
    return 0;
}

/* KOEI 0x0002E5D4: note on (kind 1 mono, kind 2 a stereo pair with c/d for the second voice) */
static int note_on(int port, int bank, int prog, int note, int key, int a, int b, unsigned int pitch,
                   int c, int d, int kind)
{
    int i, limit, r;

    memcpy(g_snapshot, K.v, sizeof(K.v));
    if (++K.age_lo == 0)
        K.age_hi++;
    if (candidates(port, bank, prog, note, key, a, b, pitch, c, d, kind) < 0)
        return -0x1F;
    limit = K.port[port].limit;
    for (i = 0; i < 48; i++) {
        K.v[i].s_start = K.v[i].start;
        K.v[i].start = 0;
        K.v[i].s_off = K.v[i].off;
        K.v[i].off = 0;
    }
    count_voices(port);
    /* (the original returns here without putting the flags back: pending changes are lost) */
    if (K.n1 > limit || K.n2 > limit || K.need > limit || K.n1 > 24 - K.res0 || K.n2 > 24 - K.res1
        || K.need > (24 - K.res0) + (24 - K.res1))
        return -0x20;
    if (K.n1 != 0 && (r = place_class(port, 1, limit)) != 0)
        return r;
    if (K.n2 != 0 && (r = place_class(port, 2, limit)) != 0)
        return r;
    if (K.n3 != 0 && (r = place_class(port, 3, limit)) != 0)
        return r;
    if (kind == 2) {
        int first = 0, second = 0;

        for (i = 0; i < 48; i++) {
            if (K.v[i].start == 1) {
                if (K.v[i].pair == 1)
                    first = i;
                if (K.v[i].pair == 2)
                    second = i;
            }
        }
        K.v[first].partner = (unsigned char)second;
        K.v[second].partner = (unsigned char)first;
    }
    for (i = 0; i < 48; i++) {
        K.v[i].off = K.v[i].s_off;
        K.v[i].start = K.v[i].s_start;
        K.v[i].s_off = K.v[i].s_start = 0;
    }
    K.pending = 1;
    return 0;
}

/* ---- key off, stop, update ---- */

static int matches(int i, int port, int bank, int prog, int note, int key)
{
    Voice *v = &K.v[i];

    return v->port == port && v->bank == bank && v->prog == prog && v->note == note && v->key == key;
}

/* KOEI 0x0002FFF8 */
static int voice_key_off(int i)
{
    Voice *v = &K.v[i];
    int r;

    switch (v->off) {
    case 0:
        if (v->start != 0) {
            voice_free(i);
            return 1;
        }
        r = 1;
        break;
    case 1:
        r = v->start != 0 && v->update != 0;
        break;
    case 2:
        r = 0;
        break;
    default:
        return 0;
    }
    if (v->off == 0)
        v->off = 1;
    v->start = 0;
    v->update = 0;
    return r;
}

/* KOEI 0x00030310 */
static int voice_stop(int i)
{
    Voice *v = &K.v[i];
    int o = v->off;

    switch (o) {
    case 0:
        if (v->start != 0) {
            voice_free(i);
            return 1;
        }
        o = 2;
        break;
    case 1:
        if (v->start == 0 || v->update == 0)
            o = 2;
        break;
    case 2:
        v->start = 0;
        v->update = 0;
        return 0;
    default:
        return 0;
    }
    v->off = (unsigned char)o;
    v->start = 0;
    v->update = 0;
    return 1;
}

/* KOEI 0x0003058C: new a / b / pitch (-0x7FFF keeps one) */
static int voice_update(int i, int a, int b, int pitch)
{
    Voice *v = &K.v[i];

    if (v->off == 0) {
        if (v->start == 0)
            v->update = 1;
        else
            v->update = 0;
    } else if (v->off == 1 && v->start != 0 && v->update == 0) {
        /* a stolen voice waiting to start: the new values go with the start */
    } else {
        return 0;
    }
    if (a != -0x7FFF)
        v->a = a;
    if (b != -0x7FFF)
        v->b = b;
    if (pitch != -0x7FFF)
        v->pitch = (unsigned int)pitch;
    return 1;
}

/* KOEI 0x0002FDE4 / 0x000300FC / 0x00030438: on every matching voice */
static int each_match(int port, int bank, int prog, int note, int key, int what, int a, int b, int pitch)
{
    int i, any = 0;

    for (i = 0; i < 48; i++) {
        if (!matches(i, port, bank, prog, note, key))
            continue;
        if ((what == 0 ? voice_key_off(i) : what == 1 ? voice_stop(i) : voice_update(i, a, b, pitch)) != 0)
            any = 1;
    }
    if (!any)
        return -0x22;
    K.pending = 1;
    return 0;
}

/* KOEI 0x0002FF14 / 0x0003022C: key off / stop every voice of the port (bank 0xF: all banks) */
static int each_port(int port, int bank, int stop)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (K.v[i].port != port || (bank != 0xF && K.v[i].bank != bank))
            continue;
        if (stop)
            voice_stop(i);
        else
            voice_key_off(i);
    }
    K.pending = 1;
    return 0;
}

/* KOEI 0x0003164C: port volume, and an update for every voice of the port */
static int port_volume(int port, int volume)
{
    int i;

    K.port[port].volume = volume;
    if (K.port[port].active == -1)
        return 0;
    for (i = 0; i < 48; i++)
        if (K.v[i].port == port)
            K.v[i].update = 1;
    K.pending = 1;
    return 0;
}

/* KOEI 0x00031378: release rate 0 and KOFF for the bank's voices (slot 0xFF: the port's) */
static void bank_voices_off(int port, int slot)
{
    uint32_t mask[2] = { 0, 0 };
    int n, c;

    for (n = 0; n < 24; n++) {
        for (c = 0; c < 2; c++) {
            Voice *v = &K.v[c * 24 + n];

            if (v->port == port && (slot == 0xFF || v->bank == slot)) {
                sd_set_param(0x400 | n << 1 | c, (uint16_t)(v->adsr2 & 0xFFE0));
                mask[c] |= 1u << n;
            }
        }
    }
    sd_set_switch(0x1600, mask[0]);
    sd_set_switch(0x1601, mask[1]);
}

/* ---- the RPC functions the game uses ---- */

/* KOEI 0x0003158C (RPC 0x12): voices kept for the streams and the music */
int koei_reserve(uint32_t mask0, uint32_t mask1)
{
    int n;

    koei_lock();
    K.res0 = K.res1 = 0;
    for (n = 0; n < 24; n++) {
        K.v[n].reserved = (mask0 >> n) & 1;
        K.res0 += K.v[n].reserved;
        K.v[24 + n].reserved = (mask1 >> n) & 1;
        K.res1 += K.v[24 + n].reserved;
    }
    koei_unlock();
    return 0;
}

/* KOEI 0x00031104 (RPC 0x13): bank (HD in IOP memory, BD in sound RAM) into a port's slot */
int koei_set_bank(uint32_t hd_iop, int port, int slot, uint32_t bd)
{
    Bank *b;

    if (port < 0 || port > 15 || slot < 0 || slot > 14)
        return -0x23;
    koei_lock();
    b = &K.bank[port][slot];
    if (b->port != -1) {
        bank_voices_off(port, slot);
        b->port = b->slot = -1;
        b->hd = b->bd = 0;
    }
    b->bd = bd;
    b->hd = hd_iop;
    b->slot = (signed char)slot;
    b->port = (signed char)port;
    K.port[port].active = (signed char)port;
    koei_unlock();
    return 0;
}

/* KOEI 0x000316C4 / 0x000316DC (RPC 0x15 / 0x16) */
int koei_voice_limit(int port, int n)
{
    koei_lock();
    K.port[port & 15].limit = (signed char)n;
    koei_unlock();
    return 0;
}

int koei_port_priority(int port, int p)
{
    koei_lock();
    K.port[port & 15].priority = p;
    koei_unlock();
    return 0;
}

/* RPC 0x1C: output mode (0 surround, 1 stereo, 2 mono) */
int koei_output_mode(int mode)
{
    koei_lock();
    K.mode = mode;
    koei_unlock();
    return 0;
}

/* KOEI 0x0002C850 (RPC 0x1A): sceSdProcBatch */
int koei_batch(const uint32_t *batch, int n)
{
    koei_lock();
    sd_proc_batch(batch, 0, n);
    koei_unlock();
    return 0;
}

/* KOEI 0x0002C804 (RPC 0x18): sceSdSetEffectAttr(core, attr) */
int koei_effect(const void *attr20)
{
    const unsigned char *a = attr20;

    koei_lock();
    sd_set_effect_attr(a[0] & 1, attr20);
    koei_unlock();
    return 0;
}

/* ---- the command stream (KOEI 0x0002C8D0, cases 0x0002C974-0x0002D918) ---- */

/* KOEI 0x0002D918: `width` bits of byte `at` from bit `shift` */
static int bits(const unsigned char *p, int at, int shift, int width)
{
    return (p[at] >> shift) & ((1 << width) - 1);
}

int koei_command_stream(const unsigned char *data, int size)
{
    int at = 0;
    static int said9, said11;

    koei_lock();
    while (at < size) {
        const unsigned char *p = data + at;
        int kind = bits(p, 0, 4, 4), port = bits(p, 0, 0, 4);
        int bank = bits(p, 1, 4, 4), prog = bits(p, 1, 0, 4) << 3 | bits(p, 2, 5, 3);
        int key = bits(p, 2, 0, 5) << 6 | bits(p, 3, 2, 6);
        int len = kind == 1 || kind == 4 || kind == 9 ? 10 : kind == 2 || kind == 3 ? 4
                  : kind == 5 || kind == 6 || kind == 7 ? 2 : kind == 8 ? 1 : kind == 10 || kind == 11 ? 14 : 0;
        int a, b, pitch, c = 0, d = 0;

        if (len == 0 || at + len > size)
            break;
        at += len;
        a = bits(p, 3, 0, 1) << 13 | bits(p, 4, 0, 8) << 5 | bits(p, 5, 3, 5);
        if (bits(p, 3, 1, 1))
            a = -a;
        b = bits(p, 5, 0, 2) << 12 | bits(p, 6, 0, 8) << 4 | bits(p, 7, 4, 4);
        if (bits(p, 5, 2, 1))
            b = -b;
        pitch = bits(p, 7, 0, 4) << 11 | bits(p, 8, 0, 8) << 3 | bits(p, 9, 5, 3);
        if (kind == 10 || kind == 11) {
            c = bits(p, 10, 0, 6) << 8 | p[11];
            if (bits(p, 10, 6, 1))
                c = -c;
            d = bits(p, 12, 0, 6) << 8 | p[13];
            if (bits(p, 12, 6, 1))
                d = -d;
        }
        switch (kind) {
        case 1: {
            int r = note_on(port, bank, prog, 0x3C, key, a, b, (unsigned int)pitch, 0, 0, 1);

            P->log(3, "sound: note on port %d bank %d prog %d key %d a %d b %d pitch 0x%X: %d",
                   port, bank, prog, key, a, b, pitch, r);
            break;
        }
        case 2:
            each_match(port, bank, prog, 0x3C, key, 0, 0, 0, 0);
            break;
        case 3:
            each_match(port, bank, prog, 0x3C, key, 1, 0, 0, 0);
            break;
        case 4:
            if (bits(p, 9, 4, 1))
                pitch = -pitch;
            if (bits(p, 9, 3, 1))
                a = b = -0x7FFF;
            each_match(port, bank, prog, 0x3C, key, 2, a, b, pitch);
            break;
        case 5:
            each_port(port, bank, 0);
            break;
        case 6:
            each_port(port, bank, 1);
            break;
        case 7:
            port_volume(port, p[1]);
            break;
        case 8:
            apply();
            break;
        case 9:
            if (!said9++)
                P->log(1, "sound: relative update command (kind 9) not supported");
            break;
        case 10:
            note_on(port, bank, prog, 0x3C, key, a, b, (unsigned int)pitch, c, d, 2);
            break;
        case 11:
            if (!said11++)
                P->log(1, "sound: pair update command (kind 11) not supported");
            break;
        }
    }
    koei_unlock();
    return 0;
}

/* ---- save states ---- */

void sw2e_st_raw(FILE *f, int save, void *p, size_t n);

void koei_state(FILE *f, int save)
{
    int started;

    koei_lock();
    started = g_started;
    sw2e_st_raw(f, save, &started, sizeof(started));
    sw2e_st_raw(f, save, &K, sizeof(K));
    sd_state(f, save);
    ksnj_state(f, save);
    if (!save) {
        int i;

        for (i = 0; i < 48; i++)                    /* every voice was keyed off */
            if (K.v[i].port != -1)
                voice_free(i);
    }
    if (!save)
        g_started = started;
    koei_unlock();
    if (!save && started)
        start_thread();
}
