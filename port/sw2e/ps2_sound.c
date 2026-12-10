/*
 * ps2_sound.c - the sound driver calls (Sony's sd_call / SIF RPC to the IOP sound driver) for the
 * PC build.
 *
 * On the PS2 the sound runs on the IOP: the game sends commands (voices, volumes, reverb,
 * streams) through these calls. On the PC the sound effects and the spoken lines go to the PC
 * version of Koei's IOP driver (koei_snd*.c), called directly instead of through SIF RPC; the
 * music is played here by upp_media's stream player, and reads as playing from its start to its
 * stop.
 * Names after the PS2 addresses; the game's own wrappers are in src/sound_stream.c and
 * src/sound_cmd.c, the PS2 forms of these in src/lib_ksni_msg.c, src/cdvd_rpc.c,
 * src/cdvd_sdcall.c and src/lib_sound_stream.c.
 */
#include <stdlib.h>
#include <string.h>
#include "upp.h"
#include "upp/media/stream.h"
#include <pthread.h>
#include <unistd.h>
#include "koei_snd.h"

extern unsigned char *sw2e_ram;

extern const upp_platform *sw2e_platform;

/* 0x0010D090: the libraries' start-up (RPC binds): starts the driver */
int func_0010D090(int mode)
{
    (void)mode;
    koei_start();
    return 0;
}

/* 0x0010D860: KSNI 0x1A, sceSdProcBatch with `count` 8-byte records (results not sent back) */
int func_0010D860(int mode, const void *src, unsigned int dst, unsigned int count)
{
    (void)mode; (void)dst;
    if (count < 0x100 && count != 0)
        koei_batch((const uint32_t *)src, (int)count);
    return 0;
}

/* 0x0010DA50: KSNI 0x18, sceSdSetEffectAttr with the 20-byte settings */
int func_0010DA50(int mode, const void *params)
{
    (void)mode;
    return koei_effect(params);
}

void func_0010C3A0(int core, int a) { (void)core; (void)a; }

/* 0x0010D5E0: KSNI 0x1C, the output mode (0 surround, 1 stereo, 2 mono) */
int func_0010D5E0(int mode, unsigned char value)
{
    (void)mode;
    if (value >= 3)
        return -40;
    return koei_output_mode(value);
}
/* The music stream. The game starts it with the LINKDATA.ANS entry's offset (in 0x800-byte
 * units) and stops it; it counts as playing from its start to its stop (scene 0x09 waits for
 * its music before the menu). The music is played by upp_media's ADPCM stream player: each
 * entry has a 0x800-byte header (rate, channels, interleave, frames, loop frame) before its
 * SPU ADPCM data. A thread of its own (not a game thread: it reads the disc, which a vblank
 * callback must not) renders it ahead of the sound output. */
static int stream_playing;
static volatile int music_request = -1;   /* the offset to start (sectors), or -2 to stop */
static upp_adpcm_stream *music;
static uint64_t music_base;
static int music_thread_on;
static uint64_t music_sent, music_t0;   /* frames pushed since the music started, and when */

static size_t music_read(void *user, uint64_t offset, void *to, size_t bytes)
{
    int64_t n;

    (void)user;
    n = sw2e_platform->disc_read_file("LINKDATA.ANS", music_base + 0x800 + offset, to, bytes);
    return n < 0 ? 0 : (size_t)n;
}

static void music_open(uint32_t sector)
{
    uint32_t h[6];
    upp_adpcm_stream_desc d;

    if (music) {
        upp_adpcm_stream_close(music);
        music = 0;
    }
    music_base = (uint64_t)sector * 0x800;
    if (sw2e_platform->disc_read_file("LINKDATA.ANS", music_base, h, sizeof(h)) != (int64_t)sizeof(h)
        || h[0] != 0x800 || h[2] < 1 || h[2] > 2) {
        sw2e_platform->log(1, "music: no stream header at sector %u", sector);
        return;
    }
    memset(&d, 0, sizeof(d));
    d.channels = (int)h[2];
    d.rate = (int)h[1];
    d.interleave = h[3];
    d.frames = h[4];
    d.loop_frame = h[5] < h[4] ? (int64_t)h[5] : -1;
    music = upp_adpcm_stream_open(&d, 48000, music_read, 0);
    if (music)
        upp_adpcm_stream_set_volume(music, 0.7f, 0.7f, 0);
    sw2e_platform->log(2, "music: sector %u, %d Hz, %d channels, %u frames, loop %d: %s", sector,
                       d.rate, d.channels, d.frames, (int)d.loop_frame, music ? "playing" : "refused");
}

/* Every 10 ms: takes the start / stop asked, then keeps about 0.15 s of music queued. */
static void music_pump(void)
{
    int16_t buf[2 * 1024];
    int r = music_request;

    if (r != -1) {
        music_request = -1;
        if (r == -2) {
            if (music)
                upp_adpcm_stream_close(music);
            music = 0;
        } else {
            music_open((uint32_t)r);
        }
        music_sent = 0;
    }
    if (!music) {
        music_sent = 0;
        return;
    }
    {
        uint64_t now = sw2e_platform->ticks_us();

        if (music_sent == 0)
            music_t0 = now;
        /* never ahead of the clock by more than 0.15 s, even when the output takes all */
        while (sw2e_platform->audio_queued() < 7200
               && music_sent < (now - music_t0) * 48 / 1000 + 7200) {
            size_t n = upp_adpcm_stream_render(music, buf, 1024);

            if (n == 0)
                break;
            sw2e_platform->audio_push(buf, n, 48000);
            music_sent += n;
            if (n < 1024)
                break;
        }
    }
}

static void *music_thread(void *arg)
{
    (void)arg;
    for (;;) {
        music_pump();
        usleep(10000);
    }
    return 0;
}

static void music_start(uint32_t sector)
{
    if (sw2e_platform->option_bool("sw2e.music", 1) == 0)
        return;
    if (!music_thread_on) {
        pthread_t th;

        music_thread_on = 1;
        if (pthread_create(&th, 0, music_thread, 0) == 0)
            pthread_detach(th);
    }
    music_request = (int)sector;
}

int func_0010C170(int port)                                                     /* stream stop */
{
    (void)port;
    stream_playing = 0;
    if (music_thread_on)
        music_request = -2;
    return 0;
}
int func_0010C4D0(int port) { (void)port; return 0; }                           /* stream status update */
unsigned int func_0010C538(void) { return stream_playing ? 1u : 0u; }           /* stream status: bit 0 playing */
void func_0010C420(int port) { (void)port; }                                  /* stream pause */
void func_0010C478(int port) { (void)port; }
int func_0010C2F8(int port, int volume, int a, int b) { (void)port; (void)volume; (void)a; (void)b; return 0; }   /* volume */
void func_0010BD90(int port) { (void)port; }
int func_0010C060(int port, int a, int b, int c, int volume, int d, int e, int start)
{
    (void)port; (void)a; (void)c; (void)volume; (void)d; (void)e; (void)start;
    stream_playing = 1;
    music_start((uint32_t)b);
    return 0;
}
int func_0010C278(int port, int c) { (void)port; (void)c; return 0; }
/* 0x0010FA38: KSNI 0x12, the voices kept for the streams and the music (core 0, core 1) */
int func_0010FA38(int mode, unsigned int *pair)
{
    (void)mode;
    return koei_reserve(pair[0], pair[1]);
}
int func_0010BDF0(int port, int a, int b, int c) { (void)port; (void)a; (void)b; (void)c; return 0; }
int func_0010BEF0(int port, int a, int b, int c, int d, int e, int f)
{
    (void)port; (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return 0;
}

/* ---- the sound command encoders: build the driver's command bytes (kept exact, so the port's
 * own sound player can read the same stream later) ---- */

/* 0x0010DBD0: `width` bits of `v` from bit `shift` */
static unsigned int get_bits(unsigned int v, int shift, int width)
{
    return ((int)v >> shift) & ((1u << width) - 1);
}

/* 0x0010DBE8: puts `width` bits of `v` at bit `shift` of byte `at` of `to` */
static void put_bits(unsigned char *to, int at, int shift, int width, unsigned int v)
{
    unsigned char mask;

    if (shift == 0 && width == 8) {
        to[at] = (unsigned char)v;
        return;
    }
    mask = (unsigned char)((1u << width) - 1);
    to[at] = (unsigned char)((to[at] & ~(mask << shift)) | ((v & mask) << shift));
}

/* 0x0010F648: the channel volume command (0x7n, volume 0-128); its size, or an error */
int func_0010F648(unsigned char *to, unsigned char channel, unsigned int volume)
{
    if (channel >= 0x10)
        return -0x29;
    if (volume >= 0x81)
        return -0x2E;
    to[1] = 0;
    to[0] = 0;
    put_bits(to, 0, 4, 4, 7);
    put_bits(to, 0, 0, 4, channel);
    put_bits(to, 1, 0, 8, get_bits(volume, 0, 8));
    return 2;
}

/* 0x0010F798 / 0x0010F840: KSNI 0x16 / 0x15, a port's priority (under 0x80) and voice limit
 * (up to 0x30); 0 or an error */
int func_0010F798(int mode, unsigned char channel, unsigned int value)
{
    (void)mode;
    if (channel >= 0x10)
        return -0x29;
    if (value >= 0x80)
        return -0x28;
    return koei_port_priority(channel, (int)value);
}

int func_0010F840(int mode, unsigned char channel, unsigned int value)
{
    (void)mode;
    if (channel >= 0x10)
        return -0x29;
    if (value >= 0x31)
        return -0x28;
    return koei_voice_limit(channel, (int)value);
}

/* ---- more of the sound library (sd_call.c and the stream / 3D sound parts) ----
 * Requests to the IOP sound driver: accepted at once. The port's own sound player will act on
 * them later; the encoders below keep the command sizes exact. */

/* 0x00107578 (the movie player), 0x00107628 and 0x00107670: movie_player.c */
int func_0010B268(int id) { (void)id; return 0; }         /* drops a stream request */
/* 0x0010B6E0 / 0x0010B7B8 (disc reads into IOP memory / sound RAM): iop_mem.c */
int func_0010B6E0(int port, unsigned int source, int offset, unsigned int to, unsigned int count);
int func_0010B7B8(int port, unsigned int source, int offset, unsigned int to, unsigned int count);
int func_0010BE98(int port) { (void)port; return 0; }     /* driver command 0x93 */

/* 0x0010C570: how full the driver's stream buffer is, in percent (and its size / fill) */
unsigned int func_0010C570(unsigned int *size, int *fill)
{
    if (size)
        *size = 0;
    if (fill)
        *fill = 0;
    return 100;
}

/* 0x0010DAF8: KSNI 0x17, the queued command bytes (under 0x439) */
int func_0010DAF8(int mode, unsigned int size, const void *data)
{
    (void)mode;
    if (size >= 0x439)
        return -0x28;
    return koei_command_stream((const unsigned char *)data, (int)size);
}

/* The 10-byte note commands: kind in the top nibble of byte 0, then port (4 bits), bank (4),
 * prog (7), key (11), a and b (sign + 14 bits), pitch (15 bits), as src/cdvd_rpc.c packs them. */
static int rec_check(unsigned int port, unsigned int bank, unsigned int prog, unsigned int key)
{
    if (port >= 0x10)
        return -41;
    if (bank >= 0xF)
        return -42;
    if (prog & 0x80)
        return -43;
    if (key >= 0x800)
        return -45;
    return 0;
}

static int pitch_ok(unsigned int g)
{
    if (g & 0x4000)
        return (g & ~0x4000u) - 0xB50 <= 0x960;
    return (g & ~0x4000u) - 0x800 <= 0x1800;
}

static void rec_head(unsigned char *rec, int kind, unsigned int port, unsigned int bank,
                     unsigned int prog, unsigned int key)
{
    memset(rec, 0, 10);
    put_bits(rec, 0, 4, 4, (unsigned int)kind);
    put_bits(rec, 0, 0, 4, port);
    put_bits(rec, 1, 4, 4, bank);
    put_bits(rec, 1, 0, 4, get_bits(prog, 3, 4));
    put_bits(rec, 2, 5, 3, get_bits(prog, 0, 3));
    put_bits(rec, 2, 0, 5, get_bits(key, 6, 5));
    put_bits(rec, 3, 2, 6, get_bits(key, 0, 6));
}

static void rec_levels(unsigned char *rec, int a, int b, int g)
{
    if (a < 0) {
        a = -a;
        put_bits(rec, 3, 1, 1, 1);
    }
    put_bits(rec, 3, 0, 1, get_bits((unsigned int)a, 13, 1));
    put_bits(rec, 4, 0, 8, get_bits((unsigned int)a, 5, 8));
    put_bits(rec, 5, 3, 5, get_bits((unsigned int)a, 0, 5));
    if (b < 0) {
        b = -b;
        put_bits(rec, 5, 2, 1, 1);
    }
    put_bits(rec, 5, 0, 2, get_bits((unsigned int)b, 12, 2));
    put_bits(rec, 6, 0, 8, get_bits((unsigned int)b, 4, 8));
    put_bits(rec, 7, 4, 4, get_bits((unsigned int)b, 0, 4));
    put_bits(rec, 7, 0, 4, get_bits((unsigned int)g, 11, 4));
    put_bits(rec, 8, 0, 8, get_bits((unsigned int)g, 3, 8));
    put_bits(rec, 9, 5, 3, get_bits((unsigned int)g, 0, 3));
}

static int note_record(unsigned char *rec, int kind, unsigned char port, unsigned char bank,
                       unsigned char prog, unsigned int key, int a, int b, int g)
{
    int r = rec_check(port, bank, prog, key);

    if (r != 0)
        return r;
    if ((unsigned int)(a + 0x3FFF) >= 0x7FFF || (unsigned int)(b + 0x3FFF) >= 0x7FFF)
        return -46;
    if (!pitch_ok((unsigned int)g))
        return -47;
    rec_head(rec, kind, port, bank, prog, key);
    rec_levels(rec, a, b, g);
    return 10;
}

/* 0x0010DC40: note on (kind 1) */
int func_0010DC40(unsigned char *to, unsigned char port, unsigned char bank, unsigned char prog,
                  unsigned int key, int a, int b, int g)
{
    return note_record(to, 1, port, bank, prog, key, a, b, g);
}

/* 0x0010E018: new levels and pitch for a playing sound (kind 4) */
int func_0010E018(unsigned char *to, unsigned char port, unsigned char bank, unsigned char prog,
                  unsigned int key, int a, int b, int g)
{
    return note_record(to, 4, port, bank, prog, key, a, b, g);
}

/* 0x0010F1E8: key off (kind 2): port, bank, prog, key */
int func_0010F1E8(unsigned char *to, unsigned char ch, unsigned char a, unsigned char b, unsigned int c)
{
    if (ch >= 0x10)
        return -0x29;
    if (a >= 0x0F)
        return -0x2A;
    if (b & 0x80)
        return -0x2B;
    if (c >= 0x800)
        return -0x2D;
    memset(to, 0, 4);
    put_bits(to, 0, 4, 4, 2);
    put_bits(to, 0, 0, 4, ch);
    put_bits(to, 1, 4, 4, a);
    put_bits(to, 1, 0, 4, get_bits(b, 3, 4));
    put_bits(to, 2, 5, 3, get_bits(b, 0, 3));
    put_bits(to, 2, 0, 5, get_bits(c, 6, 5));
    put_bits(to, 3, 2, 6, get_bits(c, 0, 6));
    return 4;
}

/* 0x0010F5A8: stop the port's voices (kind 6; bank 0xF: all banks) */
int func_0010F5A8(unsigned char *to, unsigned char ch, unsigned char v)
{
    if (ch >= 0x10)
        return -0x29;
    if (v >= 0x10)
        return -0x2A;
    to[1] = 0;
    to[0] = 0;
    put_bits(to, 0, 4, 4, 6);
    put_bits(to, 0, 0, 4, ch);
    put_bits(to, 1, 4, 4, v);
    return 2;
}

/* 0x0010F6F8: apply the changes now (kind 8) */
int func_0010F6F8(unsigned char *to)
{
    to[0] = 0;
    put_bits(to, 0, 4, 4, 8);
    return 1;
}

/* 0x001101B8: KSNI 0x13, a bank (HD at an IOP address, BD at a sound RAM address) into a port's
 * slot */
int func_001101B8(int mode, unsigned int address, unsigned char port, unsigned char slot, unsigned int bd)
{
    (void)mode;
    if (port >= 0x10)
        return -0x29;
    if (slot >= 0x0F)
        return -0x2A;
    return koei_set_bank(address, port, slot, bd);
}

/* ---- the voice streams (KSNJ): the EE side's checks and channel records, as in
 * src/cdvd_sdcall.c and src/lib_sound_stream.c, then the driver ---- */

#define SD_STATE   (*(int *)(sw2e_ram + 0x45CC4C))     /* 1 = started */
#define SD_COUNT   (*(int *)(sw2e_ram + 0x45CC50))     /* channels */
#define SD_FLAG    (*(unsigned char *)(sw2e_ram + 0x45CC54))
#define SD_RECORDS ((int *)(sw2e_ram + 0x560F20))      /* 4 x (IOP data, SPU buffer, max, size) */

/* 0x00113560: a channel's status (KSNJ 4), masked with 0xF0F */
int func_00113560(int mode, unsigned int ch)
{
    int r;

    (void)mode;
    if (ch >= 4)
        return -0x33;
    if ((int)ch > SD_COUNT - 1 || SD_STATE != 1)
        return 0;
    koei_lock();
    r = ksnj_status((int)ch);
    koei_unlock();
    return r & 0xF0F;
}

/* 0x001136E0: stops every channel (KSNJ 6) */
int func_001136E0(int mode)
{
    (void)mode;
    if (SD_STATE != 1)
        return -0x35;
    koei_lock();
    ksnj_stop_all();
    koei_unlock();
    return 0;
}

/* 0x00113760: stops a channel (KSNJ 2) */
int func_00113760(int mode, unsigned int ch)
{
    (void)mode;
    if (ch >= 4)
        return -0x33;
    if (SD_STATE != 1)
        return -0x35;
    if ((int)ch > SD_COUNT - 1)
        return -0x32;
    koei_lock();
    ksnj_stop((int)ch);
    koei_unlock();
    return 0;
}

/* 0x00113810: plays a channel (KSNJ 1): volumes, reverb 0/1, buffer kind 1/2; its length in ms */
int func_00113810(int mode, unsigned int ch, int a, int b, int c, int d)
{
    signed char sc = (signed char)c, sd = (signed char)d;
    int r;

    (void)mode;
    if (ch >= 4 || (unsigned int)(a + 0x3FFF) >= 0x7FFF || (unsigned int)(b + 0x3FFF) >= 0x7FFF
        || (unsigned char)sc >= 2 || (unsigned int)(sd - 1) >= 2)
        return -0x33;
    if (SD_STATE != 1)
        return -0x35;
    if ((int)ch > SD_COUNT - 1)
        return -0x32;
    koei_lock();
    r = ksnj_play((int)ch, a, b, sc, sd);
    koei_unlock();
    return r;
}

/* 0x00113940: a channel's data (KSNJ 8): size e and rate f for buffer kind 1 / 2; with now = 1
 * the clip is first read from the disc (sectors from c of source a: d sectors, or e bytes into
 * sound RAM for kind 1) */
int func_00113940(int mode, unsigned int ch, int a, int b, int c, int d, int e, int f,
                  unsigned char kind, unsigned char now)
{
    int *rec, r;

    (void)mode;
    if (ch >= 4 || b < 0 || c < 0 || d < 0 || e < 0 || f <= 0)
        return -0x33;
    if ((int)ch > SD_COUNT - 1)
        return -0x32;
    if (now >= 2 || (unsigned char)(kind - 1) >= 2)
        return -0x33;
    rec = SD_RECORDS + ch * 4;
    if (kind == 2 && rec[0] == 0)
        return -0x32;
    if (SD_STATE != 1)
        return -0x35;
    if (kind == 2 && rec[2] < e)
        return -0x39;
    if (kind == 1 && rec[3] < e)
        return -0x39;
    if (now == 1) {
        if (kind == 1) {
            if ((unsigned char)func_00113560(1, ch) == 1)
                func_00113760(1, ch);
            func_0010B7B8(1, (unsigned int)a, c, (unsigned int)rec[1], (unsigned int)e);
        } else {
            func_0010B6E0(1, (unsigned int)a, c, (unsigned int)rec[0], (unsigned int)d);
        }
    }
    koei_lock();
    r = ksnj_set_data((int)ch, e, f, kind);
    koei_unlock();
    return r;
}

/* 0x00113B88: a channel's set-up (KSNJ 7): core a, voice b, IOP data c, SPU buffer d, max e,
 * buffer size f */
int func_00113B88(int mode, unsigned int ch, unsigned int a, unsigned int b, int c, unsigned int d,
                  int e, unsigned int f)
{
    int *rec, r;

    (void)mode;
    if (ch >= 4 || a >= 2 || b >= 0x18 || d < 0x5010)
        return -0x33;
    if (SD_STATE != 1)
        return -0x35;
    if ((int)ch > SD_COUNT - 1)
        return -0x32;
    if (f < 0x1000)
        return -0x33;
    rec = SD_RECORDS + ch * 4;
    rec[1] = (int)d;
    rec[0] = c;
    rec[2] = e;
    rec[3] = (int)f;
    koei_lock();
    r = ksnj_set_channel((int)ch, (int)a, (int)b, d, (unsigned int)c, (int)f, e);
    koei_unlock();
    return r;
}

/* 0x00113D70: starts the streams with 1-4 channels (KSNJ 10) */
int func_00113D70(int mode, int count)
{
    int r;

    (void)mode;
    if ((unsigned int)(count - 1) >= 4)
        return -0x33;
    if (SD_STATE == 1)
        return -0x34;
    koei_lock();
    r = ksnj_init(count);
    koei_unlock();
    if (r == 0)
        SD_STATE = 1;
    SD_COUNT = count;
    SD_FLAG = 0;
    memset(SD_RECORDS, 0, 0x40);
    return r;
}

/* 0x00114240 / 0x00114410 / 0x00114890: default 3D sound parameters */
static void put_words(void *to, int at, const unsigned int *v, int n)
{
    memcpy((unsigned char *)to + at, v, (size_t)n * 4);
}

void func_00114240(void *p)
{
    static const unsigned int v[20] = {
        0, 0, 0, 0x3F800000, 0, 0, 0x3F800000, 0, 0, 0xBF800000, 0, 0, 0, 0, 0, 0,
        0x3F800000, 0x3F800000, 0x3F800000, 0x43AA0000,
    };
    put_words(p, 0x40, v, 20);
}

void func_00114410(void *p)
{
    static const unsigned int v[18] = {
        0, 0, 0, 0x3F800000, 0, 0, 0, 0, 0x3F800000, 0x4E6E6B28, 0x3F800000, 0x3F800000,
        0x3F800000, 0x3F3504F3, 0x3F3504F3, 0x3F800000, 0, 0,
    };
    put_words(p, 0, v, 18);
}

void func_00114890(void *p)
{
    static const unsigned int v[11] = { 0, 0, 0, 0, 0, 0x1000, 0x3F3504F3, 0x3F3504F3, 0x1000, 0, 0 };
    put_words(p, 0, v, 11);
}

#include <stdio.h>

/* save states (save_state.c): the music playing starts again from its beginning; then the
 * sound driver's tables and the SPU2 shadow (koei_snd.c) */
void sw2e_st_raw(FILE *f, int save, void *p, size_t n);
void sw2e_sound_state(FILE *f, int save)
{
    int playing = stream_playing, on = music != 0;
    unsigned int sector = (unsigned int)(music_base / 0x800);

    sw2e_st_raw(f, save, &playing, sizeof(playing));
    sw2e_st_raw(f, save, &on, sizeof(on));
    sw2e_st_raw(f, save, &sector, sizeof(sector));
    if (!save) {
        stream_playing = playing;
        if (on)
            music_start(sector);
    }
    koei_state(f, save);
}
