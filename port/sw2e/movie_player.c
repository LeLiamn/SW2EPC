/*
 * movie_player.c - the movie player (PSS: MPEG-2 program stream), in place of the one linked in
 * the PS2 executable (0x00107578-0x0010B2xx, which streams the disc, decodes with the IPU and
 * plays the sound on the IOP). Same interface: the game fills the parameter block at 0x00400C78
 * (sizes, frames per picture, callbacks: begin, end, sound header, stop test, frame, vblank) and
 * calls func_00107578 with the movie's first sector and size (movie.c).
 *
 * Per picture, as the original does: the picture goes into the drawing buffer (the one the
 * vblank callback does not show), the frame callback draws over it (subtitles), then after
 * `frames per picture` vblanks the buffer flag at 0x00400CD0 flips and the vblank callback shows
 * it. The stop test runs once per picture (> 0: stop, that value is the result). The sound
 * sub-stream 0xA1 (SShd / SSbd, SPU ADPCM, 48 kHz stereo, 0x20-byte interleave) goes to the
 * platform's audio; the AC-3 sub-stream 0x90 is not played.
 *
 * --opt sw2e.skip_movies=true plays nothing (each movie ends at once), for debugging runs.
 */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "upp.h"
#include "sw2e_mem.h"
#include "mpeg2.h"

extern const upp_platform *sw2e_platform;
#define P sw2e_platform

int func_00126558(int mode);                           /* sceGsSyncV (ps2_gs.c) */
void sw2e_gs_send(const void *data, size_t qwords);
void sw2e_gs_priv(unsigned int reg, unsigned long long value);

/* the parameter block (movie.c, g_00400C78) */
#define PARAM(off) ((unsigned char *)PS2_PTR(0x00400C78 + (off)))
#define PARAM_U32(off) (*(unsigned int *)PARAM(off))
#define FRAMES_PER_PICTURE (*PARAM(0x1F))
#define CB_BEGIN  0x24
#define CB_END    0x28
#define CB_HEADER 0x2C
#define CB_STOP   0x30
#define CB_FRAME  0x34
#define CB_VBLANK 0x38
#define OPEN_TIME 0x54          /* what func_00107628 / func_00107670 give (ms?) */
#define FIELD     0x58          /* the buffer flag */

/* the movie's double buffer (movie.c, g_00562830): drawing environment i's FRAME register */
#define DRAW_FRAME(i) (*(unsigned long long *)PS2_PTR(0x00562880 + (i) * 0xF0 + 0x10))

#define OUT_W 640
#define OUT_H 512
#define PIXEL_QW (OUT_W * OUT_H / 4)
#define CHUNK_QW 0x7FFF
#define CHUNKS ((PIXEL_QW + CHUNK_QW - 1) / CHUNK_QW)
#define AUDIO_AHEAD 24000       /* frames of sound kept queued in the platform (0.5 s) */

typedef struct {
    Mpeg2 *dec;
    unsigned long long *packet;     /* the GS upload: A+D header, then IMAGE chunks */
    unsigned char *rgba;
    int pictures, result, stopped;
    int full;                       /* whole buffers sent so far (the black bands, once each) */
    /* sound */
    unsigned char *sbuf;            /* sub-stream 0xA1 bytes not decoded yet */
    size_t slen, scap;
    int sheader, rate, channels, interleave;
    int hist[2][2];
    short *pcm;                     /* decoded, not pushed yet (stereo frames) */
    size_t plen, pcap;
} Player;

static void *call(unsigned int off)
{
    unsigned int f = PARAM_U32(off);

    return f ? PS2_FUNC(f) : NULL;
}

/* ---- sound ---- */

static const int g_coef[5][2] = { {0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60} };

static int audio_queued(void)
{
    if (P->size < (uint32_t)(offsetof(upp_platform, audio_queued) + sizeof(void *)) || !P->audio_queued)
        return 0;
    return P->audio_queued();
}

static void pcm_flush(Player *p)
{
    size_t n = p->plen;
    int q = audio_queued();

    if (q >= AUDIO_AHEAD || n == 0)
        return;
    if (n > (size_t)(AUDIO_AHEAD - q))
        n = (size_t)(AUDIO_AHEAD - q);
    P->audio_push(p->pcm, n, p->rate);
    memmove(p->pcm, p->pcm + n * 2, (p->plen - n) * 2 * sizeof(short));
    p->plen -= n;
}

/* One 16-byte SPU ADPCM frame of channel c: 28 samples into out (stride 2). */
static void adpcm_frame(Player *p, int c, const unsigned char *f, short *out)
{
    int shift = f[0] & 15, filt = f[0] >> 4, i;

    if (filt > 4)
        filt = 4;
    for (i = 0; i < 28; i++) {
        int nib = (f[2 + i / 2] >> ((i & 1) * 4)) & 15;
        int v = (short)(nib << 12) >> shift;

        v += (p->hist[c][0] * g_coef[filt][0] + p->hist[c][1] * g_coef[filt][1] + 32) >> 6;
        if (v > 32767)
            v = 32767;
        else if (v < -32768)
            v = -32768;
        p->hist[c][1] = p->hist[c][0];
        p->hist[c][0] = v;
        out[i * 2] = (short)v;
    }
}

static void sound_bytes(Player *p, const unsigned char *d, size_t n)
{
    size_t pos = 0, block;

    if (p->slen + n > p->scap) {
        p->scap = (p->slen + n) * 2;
        p->sbuf = (unsigned char *)realloc(p->sbuf, p->scap);
    }
    memcpy(p->sbuf + p->slen, d, n);
    p->slen += n;
    if (!p->sheader) {
        /* "SShd", 0x18, codec 0x10, rate, channels, interleave, loop start, loop end; "SSbd", size */
        unsigned int h[8];
        void (*on_header)(unsigned int *) = (void (*)(unsigned int *))call(CB_HEADER);

        if (p->slen < 0x28)
            return;
        memcpy(h, p->sbuf, sizeof(h));
        if (memcmp(p->sbuf, "SShd", 4) != 0 || h[2] != 0x10 || memcmp(p->sbuf + 0x20, "SSbd", 4) != 0) {
            P->log(1, "movie: unknown sound header, no sound");
            p->sheader = -1;
            return;
        }
        if (on_header)
            on_header(h);
        p->rate = (int)h[3];
        p->channels = (int)h[4];
        p->interleave = (int)h[5];
        if (p->channels < 1 || p->channels > 2 || p->interleave < 16 || p->interleave % 16) {
            P->log(1, "movie: sound with %d channels / interleave %d, not played", p->channels, p->interleave);
            p->sheader = -1;
            return;
        }
        p->sheader = 1;
        pos = 0x28;
    }
    if (p->sheader < 0) {
        p->slen = 0;
        return;
    }
    block = (size_t)p->interleave * (size_t)p->channels;
    while (p->slen - pos >= block) {
        int frames = p->interleave / 16, k, c;
        size_t need = p->plen + (size_t)frames * 28;

        if (need > p->pcap) {
            p->pcap = need * 2;
            p->pcm = (short *)realloc(p->pcm, p->pcap * 2 * sizeof(short));
        }
        for (k = 0; k < frames; k++)
            for (c = 0; c < 2; c++)
                adpcm_frame(p, c, p->sbuf + pos + (p->channels == 2 ? c : 0) * p->interleave + k * 16,
                            p->pcm + (p->plen + (size_t)k * 28) * 2 + c);
        p->plen += (size_t)frames * 28;
        pos += block;
    }
    memmove(p->sbuf, p->sbuf + pos, p->slen - pos);
    p->slen -= pos;
}

/* ---- pictures ---- */

static void picture(void *user, const Mpeg2Frame *f)
{
    Player *p = (Player *)user;
    unsigned char *field = PARAM(FIELD);
    unsigned long long frame = DRAW_FRAME(*field & 1);
    int fbp = (int)(frame & 0x1FF), fbw = (int)((frame >> 16) & 0x3F), h = f->height, w = f->width;
    int y0 = h < OUT_H ? (OUT_H - h) / 2 : 0, i, k, n, top, rows, qw;
    unsigned long long *q = p->packet;
    void (*on_frame)(int) = (void (*)(int))call(CB_FRAME);
    void (*on_vblank)(int) = (void (*)(int))call(CB_VBLANK);
    int (*stop)(void) = (int (*)(void))call(CB_STOP);

    if (p->stopped)
        return;
    if (h > OUT_H)
        h = OUT_H;
    if (w > OUT_W)
        w = OUT_W;
    /* the picture, centred, into the drawing buffer */
    memset(p->rgba, 0, (size_t)OUT_W * OUT_H * 4);
    for (i = 0; i < OUT_W * OUT_H; i++)
        p->rgba[i * 4 + 3] = 0x80;
    {
        Mpeg2Frame c = *f;

        c.width = w;
        c.height = h;
        mpeg2_to_rgba(&c, p->rgba + (size_t)y0 * OUT_W * 4 + (size_t)(OUT_W - w) / 2 * 4, OUT_W * 4);
    }
    q[0] = 4 | (1ull << 60);
    q[1] = 0x0E;
    q[2] = ((unsigned long long)(fbp * 32) << 32) | ((unsigned long long)(fbw ? fbw : OUT_W / 64) << 48);
    q[3] = 0x50;                        /* BITBLTBUF, PSMCT32 */
    /* the first picture of each buffer goes whole (black bands), the others only their rows */
    top = p->full < 2 ? 0 : y0;
    rows = p->full < 2 ? OUT_H : h;
    qw = OUT_W * rows / 4;
    p->full++;
    q[4] = (unsigned long long)top << 48;
    q[5] = 0x51;                        /* TRXPOS */
    q[6] = OUT_W | ((unsigned long long)rows << 32);
    q[7] = 0x52;                        /* TRXREG */
    q[8] = 0;
    q[9] = 0x53;                        /* TRXDIR: host to local */
    q += 10;
    for (k = 0; k < qw; k += n) {
        n = qw - k < CHUNK_QW ? qw - k : CHUNK_QW;
        q[0] = (unsigned long long)n | (k + n == qw ? 0x8000ull : 0) | (2ull << 58);
        q[1] = 0;
        memcpy(q + 2, p->rgba + (size_t)top * OUT_W * 4 + (size_t)k * 16, (size_t)n * 16);
        q += 2 + (size_t)n * 2;
    }
    sw2e_gs_send(p->packet, (size_t)(q - p->packet) / 2);
    if (on_frame)
        on_frame(p->pictures);
    p->pictures++;
    pcm_flush(p);
    /* shown after its vblanks */
    for (k = FRAMES_PER_PICTURE ? FRAMES_PER_PICTURE : 2; k > 0; k--) {
        func_00126558(0);
        pcm_flush(p);
    }
    *field ^= 1;
    if (on_vblank) {
        on_vblank(*field);
        /* the callback writes DISPFB1 / DISPLAY1 itself (one line lower for the other field) */
        sw2e_gs_priv(UPP_GS_DISPFB1, *(unsigned long long *)PS2_PTR(0x12000070));
        sw2e_gs_priv(UPP_GS_DISPLAY1, *(unsigned long long *)PS2_PTR(0x12000080));
    }
    if (stop) {
        int r = stop();

        if (r > 0) {
            p->stopped = 1;
            p->result = r;
        }
    }
}

/* ---- the program stream ---- */

/* Hands the PES packets of buf[0..len) on; the bytes used (a packet cut at the end waits). */
static size_t demux(Player *p, const unsigned char *b, size_t len, int last)
{
    size_t i = 0;

    while (i + 6 <= len && !p->stopped) {
        unsigned int id;
        size_t plen;

        if (b[i] != 0 || b[i + 1] != 0 || b[i + 2] != 1) {
            i++;
            continue;
        }
        id = b[i + 3];
        if (id == 0xB9) {               /* end of the stream */
            i += 4;
            continue;
        }
        if (id == 0xBA) {               /* pack header */
            if (i + 14 > len)
                break;
            if ((b[i + 4] >> 6) == 1)
                plen = 14 + (b[i + 13] & 7);
            else
                plen = 12;
            i += plen;
            continue;
        }
        plen = 6 + (((size_t)b[i + 4] << 8) | b[i + 5]);
        if (i + plen > len) {
            if (!last)
                break;
            plen = len - i;
        }
        if ((id == 0xE0 || id == 0xBD) && plen > 9 && (b[i + 6] >> 6) == 2) {
            size_t h = 9 + (size_t)b[i + 8];

            if (h < plen) {
                if (id == 0xE0)
                    mpeg2_push(p->dec, b + i + h, plen - h);
                else if (plen - h > 4 && b[i + h + 1] == 0xA1)
                    sound_bytes(p, b + i + h + 4, plen - h - 4);
            }
        }
        i += plen;
    }
    return i;
}

static int play(unsigned int lsn, unsigned int size)
{
    enum { READ_SECTORS = 64 };
    Player p;
    unsigned char *buf = (unsigned char *)malloc(READ_SECTORS * 2048 * 2);
    size_t have = 0;
    unsigned int done = 0;

    memset(&p, 0, sizeof(p));
    p.dec = mpeg2_new(picture, &p);
    p.packet = (unsigned long long *)malloc((10 + CHUNKS * 2 + PIXEL_QW * 2) * sizeof(unsigned long long));
    p.rgba = (unsigned char *)malloc((size_t)OUT_W * OUT_H * 4);
    p.rate = 48000;
    while (done < size && !p.stopped) {
        unsigned int n = (size - done + 2047) / 2048, used;

        if (n > READ_SECTORS)
            n = READ_SECTORS;
        if (!P->disc_read_sectors(lsn + done / 2048, n, buf + have)) {
            P->log(1, "movie: disc read failed at sector %u", lsn + done / 2048);
            break;
        }
        used = n * 2048 < size - done ? n * 2048 : size - done;
        done += used;
        have += used;
        used = (unsigned int)demux(&p, buf, have, done >= size);
        memmove(buf, buf + used, have - used);
        have -= used;
    }
    if (!p.stopped)
        mpeg2_flush(p.dec);
    while (!p.stopped && p.plen) {      /* the end of the sound */
        pcm_flush(&p);
        if (p.plen)
            func_00126558(0);
    }
    P->log(2, "movie: %d pictures%s", p.pictures, p.stopped ? " (stopped)" : "");
    mpeg2_free(p.dec);
    free(p.packet);
    free(p.rgba);
    free(p.sbuf);
    free(p.pcm);
    free(buf);
    return p.result;
}

/* 0x00107578: plays the movie at disc sector `data` (an address on the PS2 side: the sector
 * number), `size` bytes. 0 at the end, the stop test's value when stopped. */
int func_00107578(void *data, unsigned int size, int a, int *b)
{
    void (*begin)(void) = (void (*)(void))call(CB_BEGIN);
    void (*end)(int) = (void (*)(int))call(CB_END);
    int r;

    (void)a;
    (void)b;
    if (P->option_bool("sw2e.skip_movies", 0))
        return 0;                       /* debugging: as if each movie had been watched */
    if (begin)
        begin();
    r = play(PS2_ADDR(data), size);
    if (end)
        end(r);
    return r;
}

/* 0x00107628 / 0x00107670: open and close the player's timer, both giving the block's time
 * (0x00400CCC); -1 when already open / not open. */
static int g_open;

int func_00107628(void)
{
    if (g_open)
        return -1;
    g_open = 1;
    return (int)PARAM_U32(OPEN_TIME);
}

int func_00107670(void)
{
    if (!g_open)
        return -1;
    g_open = 0;
    return (int)PARAM_U32(OPEN_TIME);
}
