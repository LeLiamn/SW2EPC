/*
 * koei_snd.h - the PC version of Koei's IOP sound driver (KOEI_Sound_Driver, the disc's IOP
 * module 8) and of the parts of Sony's libsd / sdhd it uses. See docs/iop_sound.md.
 *
 * On the PS2 the driver runs on the IOP and the game reaches it through SIF RPC. On the PC the
 * EE stand-ins (ps2_sound.c) call it directly, under one driver mutex; its 120 Hz tick runs on a
 * pthread of its own. What reached the SPU2 goes to the UPP runtime's SPU2 model
 * (upp_platform spu2_*). Addresses in comments: KOEI = module offset + 0x27180, as in
 * docs/iop_sound.md.
 */
#ifndef KOEI_SND_H
#define KOEI_SND_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* ---- IOP memory (iop_mem.c): the IOP's 2 MB, as a host buffer ---- */

#define IOP_MEM_SIZE 0x00200000u
extern unsigned char *sw2e_iop_mem;
unsigned char *sw2e_iop_ptr(uint32_t addr, uint32_t bytes);   /* 0 when out of range */
void sw2e_iop_mem_state(FILE *f, int save);

/* ---- libsd subset (koei_snd_sd.c) ---- */

void sd_init(void);
void sd_set_param(uint32_t entry, uint16_t value);
uint16_t sd_get_param(uint32_t entry);
void sd_set_switch(uint32_t entry, uint32_t value);
uint32_t sd_get_switch(uint32_t entry);
void sd_set_addr(uint32_t entry, uint32_t addr);
uint32_t sd_get_addr(uint32_t entry);
void sd_set_core_attr(uint32_t entry, uint32_t value);
int sd_proc_batch(const uint32_t *batch, uint32_t *results, int n);
int sd_voice_trans(int ch, int mode, const void *data, uint32_t spu, uint32_t size);
void sd_set_effect_attr(int core, const void *attr20);
void sd_clear_effect_work_area(int core);
uint16_t sd_note2pitch(int center_note, int center_fine, int note, int fine);
int sd_ok(void);                              /* the runtime has the SPU2 calls */
void sd_state(FILE *f, int save);            /* the SPU2 shadow (sound RAM, registers) */

/* ---- sdhd subset (koei_snd_hd.c): queries on a Sony HD header in IOP memory ---- */

typedef struct {
    int volume, pan, transpose, detune;
} HdProg;

typedef struct {
    int sample_set, volume, pan, transpose, detune;
} HdSplit;

typedef struct {
    int vag, base_note, detune, pan, priority, volume;
    unsigned adsr1, adsr2, attr;
} HdSample;

typedef struct {
    uint32_t offset;
    int rate;
} HdVag;

int hd_check_program(const unsigned char *hd, int prog);
int hd_program(const unsigned char *hd, int prog, HdProg *out);
int hd_sample_count(const unsigned char *hd, int prog, int note, int vel);
int hd_splits(const unsigned char *hd, int prog, int note, HdSplit *out, int max);
int hd_sample_set_curve(const unsigned char *hd, int set);
int hd_samples(const unsigned char *hd, int set, int vel, HdSample *out, int max);
int hd_vag(const unsigned char *hd, int vag, HdVag *out);

/* ---- the driver (koei_snd.c) ---- */

void koei_lock(void);
void koei_unlock(void);
void koei_start(void);                        /* tables, minimal sceSdInit, the tick thread */
int koei_command_stream(const unsigned char *data, int size);       /* KSNI 0x17 */
int koei_reserve(uint32_t mask0, uint32_t mask1);                   /* KSNI 0x12 */
int koei_set_bank(uint32_t hd_iop, int port, int slot, uint32_t bd); /* KSNI 0x13 */
int koei_voice_limit(int port, int n);                              /* KSNI 0x15 */
int koei_port_priority(int port, int p);                            /* KSNI 0x16 */
int koei_output_mode(int mode);                                     /* KSNI 0x1C */
int koei_batch(const uint32_t *batch, int n);                       /* KSNI 0x1A */
int koei_effect(const void *attr20);                                /* KSNI 0x18 */
void koei_state(FILE *f, int save);

/* ---- the voice streams (koei_snd_stream.c, server KSNJ) ---- */

int ksnj_init(int n);
int ksnj_shutdown(void);
int ksnj_set_channel(int ch, int core, int voice, uint32_t spu, uint32_t iop, int buf_size, int max);
int ksnj_set_data(int ch, int size, int rate, int kind);
int ksnj_play(int ch, int vol_l, int vol_r, int reverb, int kind);
int ksnj_stop(int ch);
int ksnj_stop_all(void);
int ksnj_status(int ch);
int ksnj_volume(int ch, int vol_l, int vol_r);
void ksnj_tick(void);
void ksnj_state(FILE *f, int save);

#endif
