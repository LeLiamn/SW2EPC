/*
 * koei_snd_stream.c - the voice streams of Koei's IOP sound driver (RPC server "KSNJ"
 * 0x4B534E4A): the spoken lines, played from IOP memory on core 0 voices 20-23 through a
 * 0x1000-byte buffer in sound RAM, refilled half by half at each tick (docs/iop_sound.md 4.4).
 * Decompiled from the disc's IOP module 8 for the PC build; each function keeps its IOP address
 * (KOEI = module offset + 0x27180). Runs under the driver mutex (koei_snd.c).
 */
#include <string.h>
#include "upp.h"
#include "koei_snd.h"

extern const upp_platform *sw2e_platform;
#define P sw2e_platform

typedef struct {                /* 0x48-byte channel record at 0x14190 */
    short core, voice;          /* +0x00 */
    uint32_t spu;               /* +0x04: the SPU buffer */
    uint32_t iop;               /* +0x08: the clip in IOP memory */
    int buf;                    /* +0x0C: SPU buffer size */
    int max;                    /* +0x10 */
    int size1, rate1;           /* +0x14: data, buffer kind 1 (also the rate playing) */
    int size2, rate2;           /* +0x1C: data, buffer kind 2 */
    int sent, total;            /* +0x24: halves sent / in total */
    int state;                  /* +0x2C: refill state */
    int streaming;              /* +0x30 */
    int open;                   /* +0x34: 1 set, 2 kind 1 data, 3 kind 2 data, 4 both */
    int playing;                /* +0x38 */
    int kind;                   /* +0x3C */
    uint64_t kon_frame;         /* PC: the frame it was keyed on */
} Chan;

typedef struct {                /* 0x20-byte loop record at 0x17100 */
    short flag;                 /* +0x00: the clip has loop marks */
    short active;               /* +0x02: playing the loop */
    uint32_t start;             /* +0x04: the loop start frame (IOP) */
    uint32_t end;               /* +0x08: the loop end frame (IOP) */
    int end_half;               /* +0x0C: half where the loop end is */
    int len;                    /* +0x10 */
    int rem;                    /* +0x14 */
    int halves;                 /* +0x18 */
    uint32_t data;              /* +0x1C */
} Loop;

static struct {
    int n;                      /* 0x12F90 */
    Chan ch[4];
    Loop loop[4];
} J;

static unsigned char *mem(uint32_t iop)
{
    static unsigned char dummy[16];
    unsigned char *p = sw2e_iop_ptr(iop, 1);

    return p ? p : dummy;
}

/* KOEI 0x0003907C: IOP memory to sound RAM */
static int dma(uint32_t iop, uint32_t spu, int size)
{
    unsigned char *p;

    if (size <= 0)
        return 0;
    p = sw2e_iop_ptr(iop, (uint32_t)size);
    if (!p)
        return 0;
    return sd_voice_trans(0, 0, p, spu, (uint32_t)size);
}

static int rnd_up(int a, int b)
{
    if (b == 0)
        return 0;
    return a % b == 0 ? a / b : a / b + 1;
}

static uint32_t entry(const Chan *c)
{
    return (uint32_t)(c->core | c->voice << 1);
}

/* KOEI 0x000364D4 (fno 10) */
int ksnj_init(int n)
{
    J.n = n;
    memset(J.ch, 0, sizeof(J.ch));
    return 0;
}

/* KOEI 0x0003655C (fno 11) */
int ksnj_shutdown(void)
{
    memset(J.ch, 0, sizeof(J.ch));
    J.n = 0;
    return 0;
}

/* KOEI 0x000365D8 (fno 7) */
int ksnj_set_channel(int ch, int core, int voice, uint32_t spu, uint32_t iop, int buf_size, int max)
{
    Chan *c = &J.ch[ch & 3];

    c->core = (short)core;
    c->voice = (short)voice;
    c->spu = spu;
    c->open = 1;
    c->iop = iop;
    c->buf = buf_size;
    c->max = max;
    return 0;
}

/* KOEI 0x000380FC: finds the loop marks of a long clip (flag 6 start, 3 end; both become 2) */
static void loop_scan(int ch)
{
    Chan *c = &J.ch[ch];
    Loop *l = &J.loop[ch];
    unsigned b = *mem(c->iop + 0x11);
    int i;

    if (!(b == 2 || b == 3 || b == 6)) {
        memset(l, 0, sizeof(*l));
        return;
    }
    l->flag = 1;
    for (i = 0; i < c->size2 / 16; i++) {
        unsigned char *f = mem(c->iop + 0x11 + i * 16);

        if (*f == 6) {
            l->start = c->iop + 0x10 + i * 16;
            *f = 2;
        }
        if (*f == 3) {
            l->end = c->iop + i * 16 + 0x10;
            *f = 2;
        }
    }
    l->end_half = rnd_up((int)(l->end - (c->iop - 0x10)), c->buf / 2);
    l->active = 0;
    l->rem = 0;
    l->halves = 0;
    l->data = 0;
    l->len = (int)(l->end - l->start) + 0x10;
}

/* KOEI 0x00036EFC (fno 2) */
int ksnj_stop(int ch)
{
    Chan *c = &J.ch[ch & 3];

    if (c->playing == 1) {
        sd_set_switch(0x1600 | c->core, 1u << c->voice);
        c->playing = 0;
        c->kind = 0;
        c->streaming = 0;
        c->sent = 0;
        c->total = 0;
        c->state = 0;
    }
    return 0;
}

/* KOEI 0x00036650 (fno 8): the clip's size and rate for buffer kind 1 or 2; its length in ms */
int ksnj_set_data(int ch, int size, int rate, int kind)
{
    Chan *c = &J.ch[ch & 3];

    if (c->open == 0)
        return -0x36;
    if (c->playing == 1 && c->kind == 2)
        ksnj_stop(ch);
    if (kind == 1) {
        c->size1 = size;
        c->rate1 = rate;
        if (c->open == 1)
            c->open = 2;
        if (c->open == 3)
            c->open = 4;
    }
    if (kind == 2) {
        c->size2 = size;
        c->rate2 = rate;
        if (c->open == 1)
            c->open = 3;
        if (c->open == 2)
            c->open = 4;
        if (c->buf < c->size2)
            loop_scan(ch & 3);
    }
    return rate ? size * 0x6D6 / rate : 0;
}

/* KOEI 0x00036884 (fno 1): plays the channel; its length in ms */
int ksnj_play(int ch, int vol_l, int vol_r, int reverb, int kind)
{
    Chan *c = &J.ch[ch & 3];
    Loop *l = &J.loop[ch & 3];
    uint32_t e = entry(c), el, er;
    int len = 0;

    if (c->open == 0)
        return -0x36;
    if (c->open == 1 || (kind == 1 && c->open == 3))
        return -0x37;
    if (kind == 2 && c->open == 2)
        return -0x37;
    if (vol_l < 0)
        vol_l += 0x7FFF;
    if (vol_r < 0)
        vol_r += 0x7FFF;
    if (c->playing == 1)
        ksnj_stop(ch);
    if (kind == 1) {
        len = c->rate1 ? c->size1 * 0x6D6 / c->rate1 : 0;
    } else if (kind == 2) {
        if (c->buf < c->size2) {                    /* long: the first buffer, looping on itself */
            unsigned char *f = mem(c->iop + c->buf - 0xF), keep = *f;

            *f = 3;
            c->streaming = 1;
            dma(c->iop, c->spu, c->buf);
            *f = keep;
            c->sent = 2;
            c->state = 9;
            c->rate1 = c->rate2;
            c->total = rnd_up(c->size2, c->buf / 2);
            c->open = 3;
            c->size1 = 0;
        } else {
            dma(c->iop, c->spu, c->size2);
            c->size1 = c->size2;
            c->open = 4;
            c->rate1 = c->rate2;
        }
        len = c->rate1 ? c->size2 * 0x6D6 / c->rate1 : 0;
    }
    el = sd_get_switch(0x1900 | c->core);
    er = sd_get_switch(0x1B00 | c->core);
    if (reverb == 0) {
        el &= ~(1u << c->voice);
        er &= ~(1u << c->voice);
    } else if (reverb == 1) {
        el |= 1u << c->voice;
        er |= 1u << c->voice;
    }
    sd_set_switch(0x1900 | c->core, el);
    sd_set_switch(0x1B00 | c->core, er);
    sd_set_param(0x300 | e, 0);
    sd_set_param(0x400 | e, 5);
    sd_set_addr(0x2040 | e, c->spu);
    sd_set_addr(0x2140 | e, c->spu);
    sd_set_param(0x000 | e, (uint16_t)vol_l);
    sd_set_param(0x100 | e, (uint16_t)vol_r);
    sd_set_param(0x200 | e, (uint16_t)(((unsigned)c->rate1 << 12) / 48000u));
    sd_set_switch(0x1500 | c->core, 1u << c->voice);
    c->kon_frame = P->frame_count ? P->frame_count() : 0;
    c->playing = 1;
    c->kind = kind;
    P->log(3, "sound: stream %d plays %d bytes at %d Hz (%s)", ch, kind == 2 ? c->size2 : c->size1,
           c->rate1, c->streaming ? "streamed" : "whole");
    if (l->flag == 1) {
        l->active = 0;
        l->rem = 0;
        l->halves = 0;
        l->data = 0;
    }
    return len;
}

/* KOEI 0x00037000 (fno 6) */
int ksnj_stop_all(void)
{
    uint32_t m0 = 0, m1 = 0;
    int i;

    if (J.n == 0)
        return 0;
    for (i = 0; i < J.n && i < 4; i++) {
        Chan *c = &J.ch[i];

        if (c->playing == 1) {
            if (c->core == 0)
                m0 |= 1u << c->voice;
            else if (c->core == 1)
                m1 |= 1u << c->voice;
            c->playing = 0;
            c->kind = 0;
            c->streaming = 0;
            c->sent = 0;
            c->total = 0;
            c->state = 0;
        }
    }
    sd_set_switch(0x1600, m0);
    sd_set_switch(0x1601, m1);
    return 0;
}

/* KOEI 0x0003727C (fno 4): open state << 8 | playing */
int ksnj_status(int ch)
{
    return (J.ch[ch & 3].open << 8) + J.ch[ch & 3].playing;
}

/* KOEI 0x00037618 (fno 3) */
int ksnj_volume(int ch, int vol_l, int vol_r)
{
    Chan *c = &J.ch[ch & 3];

    if (c->playing == 1) {
        if (vol_l < 0)
            vol_l += 0x7FFF;
        if (vol_r < 0)
            vol_r += 0x7FFF;
        sd_set_param(0x000 | entry(c), (uint16_t)vol_l);
        sd_set_param(0x100 | entry(c), (uint16_t)vol_r);
    }
    return 0;
}

/* ---- the refill (KOEI 0x00035748, cases 0x00035908-0x00035E14) ---- */

/* KOEI 0x00035E14: from now on the loop is streamed */
static void loop_begin(int ch, int n)
{
    Chan *c = &J.ch[ch];
    Loop *l = &J.loop[ch];

    c->sent = 0;
    l->active = 1;
    l->data = l->start + (uint32_t)(c->buf / 2 - n);
    l->rem = (int)(l->end - (l->data - 0x10));
    l->halves = rnd_up((int)(l->end - (l->data - 0x10)), c->buf / 2);
}

/* KOEI 0x0003838C: the refill while the loop plays */
static void loop_refill(int ch, int pos, int half)
{
    Chan *c = &J.ch[ch];
    Loop *l = &J.loop[ch];
    int n;

    switch (c->state) {
    case 2:
        if (pos > half)
            c->state = 3;
        return;
    case 4:
        if (pos < half)
            c->state = 1;
        return;
    case 1: {
        uint32_t at = 0;
        unsigned char keep = 0;
        int last = c->sent == l->halves - 1;

        if (last) {
            n = l->rem - half * c->sent;
            if (n == half) {
                at = l->end + 1;
                keep = *mem(at);
                *mem(at) = 3;
            }
        } else {
            at = l->data + (uint32_t)(half * (c->sent + 1)) - 0xF;
            keep = *mem(at);
            *mem(at) = 3;
            n = half;
        }
        dma(l->data + (uint32_t)(half * c->sent), c->spu + (uint32_t)half, n);
        if (at)
            *mem(at) = keep;
        if (++c->sent == l->halves) {
            if (n != half) {
                uint32_t b = l->start + (uint32_t)(half - n) - 0xF;
                unsigned char k2 = *mem(b);

                *mem(b) = 3;
                dma(l->start, c->spu + (uint32_t)(half + n), half - n);
                *mem(b) = k2;
            }
            loop_begin(ch, n);
            if (c->sent == l->halves) {
                c->state = 5;
                return;
            }
        }
        c->state = 2;
        return;
    }
    case 3:
        n = c->sent == l->halves - 1 ? l->rem - half * c->sent : half;
        dma(l->data + (uint32_t)(half * c->sent), c->spu, n);
        if (++c->sent == l->halves) {
            if (n != half)
                dma(l->start, c->spu + (uint32_t)n, half - n);
            loop_begin(ch, n);
            if (c->sent == l->halves) {
                c->state = 5;
                return;
            }
        }
        c->state = 4;
        return;
    }
}

static void refill(int ch, int pos, int half)
{
    Chan *c = &J.ch[ch];
    Loop *l = &J.loop[ch];
    int n;

    switch (c->state) {
    case 1: {                                       /* the second half */
        uint32_t at = 0;
        unsigned char keep = 0;
        int last = c->sent == c->total - 1;

        if (last) {
            n = c->size2 - half * c->sent;
        } else {
            at = c->iop + (uint32_t)(half * (c->sent + 1)) - 0xF;
            keep = *mem(at);
            *mem(at) = 3;
            n = half;
        }
        dma(c->iop + (uint32_t)(half * c->sent), c->spu + (uint32_t)half, n);
        if (!last)
            *mem(at) = keep;
        c->sent++;
        if (l->flag == 1 && c->sent == l->end_half) {
            if (n != half) {
                uint32_t b = l->start + (uint32_t)(half - n) - 0xF;
                unsigned char k2 = *mem(b);

                *mem(b) = 3;
                dma(l->start, c->spu + (uint32_t)(half + n), half - n);
                *mem(b) = k2;
            }
            loop_begin(ch, n);
        }
        c->state = c->sent == c->total ? 5 : 2;
        return;
    }
    case 2:
    case 9:
        if (pos >= half)
            c->state = 3;
        return;
    case 3: {                                       /* the first half */
        uint32_t s2 = 0;
        unsigned char keep = 0;

        if (c->sent == c->total - 1) {
            n = c->size2 - half * c->sent;
            if (l->flag == 0 && n == 0x10) {       /* a lone last frame: made a silent end */
                int k;

                s2 = c->iop + (uint32_t)(half * c->sent);
                keep = *mem(s2 + 1);
                *mem(s2 + 1) = 1;
                for (k = 2; k < 16; k++)
                    *mem(s2 + (uint32_t)k) = 0;
            }
        } else {
            n = half;
        }
        dma(c->iop + (uint32_t)(half * c->sent), c->spu, n);
        c->sent++;
        if (c->sent == c->total - 1 && l->flag == 0 && n == 0x10 && s2)
            *mem(s2 + 1) = keep;
        if (l->flag == 1 && c->sent == l->end_half) {
            if (n != half)
                dma(l->start, c->spu + (uint32_t)n, half - n);
            loop_begin(ch, n);
        }
        c->state = c->sent == c->total ? 5 : 4;
        return;
    }
    case 4:
        if (pos < half)
            c->state = 1;
        return;
    }
}

void ksnj_tick(void)
{
    int ch;

    for (ch = 0; ch < J.n && ch < 4; ch++) {
        Chan *c = &J.ch[ch];
        Loop *l = &J.loop[ch];
        int envx = sd_get_param(0x500 | entry(c)), pos, half;
        uint64_t now = P->frame_count ? P->frame_count() : 0;

        if (c->playing != 1)
            continue;
        if (envx == 0 && now >= c->kon_frame + 2)  /* (PC: once the SPU2 model ran) */
            ksnj_stop(ch);
        if (c->playing != 1 || c->streaming != 1)
            continue;
        pos = (int)(sd_get_addr(0x2240 | entry(c)) - c->spu);
        half = c->buf / 2;
        if (l->flag == 1 && l->active != 0)
            loop_refill(ch, pos, half);
        else
            refill(ch, pos, half);
    }
}

/* ---- save states ---- */

void sw2e_st_raw(FILE *f, int save, void *p, size_t n);

void ksnj_state(FILE *f, int save)
{
    sw2e_st_raw(f, save, &J, sizeof(J));
    if (!save) {
        int ch;

        for (ch = 0; ch < 4; ch++) {                /* the voices were not saved: stopped */
            J.ch[ch].playing = 0;
            J.ch[ch].streaming = 0;
            J.ch[ch].kind = 0;
            J.ch[ch].state = 0;
        }
    }
}
