/*
 * koei_snd_sd.c - the part of Sony's libsd (IOP module "Sound_Device_Library", MODULES.BIN
 * module 5) that Koei's sound driver uses, written over the UPP runtime's SPU2 model
 * (spu2_write / spu2_read / spu2_ram_write). Register offsets are from 0x1F900000, core 1 at
 * +0x400 (docs/iop_sound.md section 7).
 *
 * The reverb presets are libsd data: they are read at run time from the module on the player's
 * own disc, never copied here.
 *
 * Save states: the runtime's SPU2 model is not saved, so a shadow of what was sent (the sound
 * RAM and the registers written) is kept and sent again after a load.
 */
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stddef.h>
#include "upp.h"
#include "koei_snd.h"

extern const upp_platform *sw2e_platform;
extern unsigned char *sw2e_ram;
#define P sw2e_platform

#define SPU_RAM 0x00200000u

static unsigned char *g_ram;            /* the sound RAM as sent */
static uint16_t g_reg[0x800];           /* registers 0x000-0xFFE as written */
static unsigned char g_set[0x800];      /* 1: written */

int sd_ok(void)
{
    return P && (size_t)P->size >= offsetof(upp_platform, spu2_stream) + sizeof(void *)
        && P->spu2_write != 0;
}

static void wr(uint32_t reg, uint16_t v)
{
    reg &= 0xFFE;
    g_reg[reg >> 1] = v;
    g_set[reg >> 1] = 1;
    if (!sd_ok())
        return;
    P->spu2_write(reg, v);
    /* PC: the runtime's SPU2 model (UPP, 2026-12-02) takes core 0's output into core 1 with core
     * 1's BVOL, where the console uses AVOL (the external input; BVOL is the AutoDMA input, which
     * the port does not use). While the game leaves BVOL at 0, the model's BVOL gets AVOL. */
    if (reg >= 0x790 && reg <= 0x796) {
        int side = (reg >> 1) & 1;

        if (g_reg[(0x794 >> 1) + side] == 0)
            P->spu2_write(0x794 + side * 2, g_reg[(0x790 >> 1) + side]);
    }
}

/* the registers the SPU2 changes by itself: ENVX, NAX, ENDX, IRQINFO */
static int live(uint32_t reg)
{
    uint32_t r = reg & 0x3FF;

    if (reg >= 0x760)
        return reg == 0x7C2;
    if (r < 0x180)
        return (r & 0xF) == 0xA;
    if (r >= 0x1C0 && r < 0x1C0 + 24 * 0xC)
        return (r - 0x1C0) % 0xC >= 8;
    return r == 0x340 || r == 0x342;
}

/* a live register from the model; the others as last written */
static uint16_t rd(uint32_t reg)
{
    reg &= 0xFFE;
    if (live(reg) && sd_ok())
        return P->spu2_read(reg);
    return g_reg[reg >> 1];
}

/* the registers that hold state (sent again after a load): not KON / KOFF / ENDX */
static int replayable(uint32_t reg)
{
    uint32_t r = reg & 0x3FF;

    if (reg >= 0x760)
        return 1;
    return !(r >= 0x1A0 && r < 0x1A8) && !(r >= 0x340 && r < 0x344);
}

/* ---- parameters (entry = core | voice << 1 | param << 8; params 8 and up are the core's:
 * MMIX 0x800, MVOLL 0x980 ... BVOLR 0x1080) ---- */

static uint32_t param_reg(uint32_t entry)
{
    uint32_t c = entry & 1, p = (entry >> 8) & 0xFF;

    if (p >= 8) {                                     /* the game writes MMIX as 0x800 | core */
        if (p == 8)                                   /* MMIX */
            return c * 0x400 + 0x198;
        return 0x760 + c * 0x28 + (p - 9) * 2;        /* MVOLL .. BVOLR, MVOLXL/R */
    }
    return c * 0x400 + ((entry >> 1) & 0x1F) * 0x10 + p * 2;
}

void sd_set_param(uint32_t entry, uint16_t value)
{
    wr(param_reg(entry), value);
}

uint16_t sd_get_param(uint32_t entry)
{
    return rd(param_reg(entry));
}

/* ---- switches: 24-bit voice masks, low word then high byte ---- */

static uint32_t switch_reg(uint32_t entry)
{
    static const uint16_t base[9] = { 0x180, 0x184, 0x1A0, 0x1A4, 0x340, 0x188, 0x18C, 0x190, 0x194 };
    uint32_t k = ((entry >> 8) & 0xFF) - 0x13;

    return (entry & 1) * 0x400 + (k < 9 ? base[k] : 0x180);
}

void sd_set_switch(uint32_t entry, uint32_t value)
{
    uint32_t r = switch_reg(entry);

    wr(r, (uint16_t)(value & 0xFFFF));
    wr(r + 2, (uint16_t)((value >> 16) & 0xFF));
}

uint32_t sd_get_switch(uint32_t entry)
{
    uint32_t r = switch_reg(entry);

    return rd(r) | ((uint32_t)(rd(r + 2) & 0xFF) << 16);
}

/* ---- addresses: byte address in, the word address written high half first ---- */

static uint32_t addr_reg(uint32_t entry, int *hi_only)
{
    uint32_t c = entry & 1, k = (entry >> 8) & 0xFF;

    *hi_only = 0;
    switch (k) {
    case 0x1C: return c * 0x400 + 0x2E0;                        /* ESA */
    case 0x1D: *hi_only = 1; return c * 0x400 + 0x33C;          /* EEA */
    case 0x1E: return c * 0x400 + 0x1A8;                        /* TSA */
    case 0x1F: return c * 0x400 + 0x19C;                        /* IRQA */
    case 0x20: return c * 0x400 + 0x1C0 + ((entry >> 1) & 0x1F) * 0xC;       /* SSA */
    case 0x21: return c * 0x400 + 0x1C0 + ((entry >> 1) & 0x1F) * 0xC + 4;   /* LSAX */
    case 0x22: return c * 0x400 + 0x1C0 + ((entry >> 1) & 0x1F) * 0xC + 8;   /* NAX */
    }
    return c * 0x400 + 0x1A8;
}

void sd_set_addr(uint32_t entry, uint32_t addr)
{
    int hi_only;
    uint32_t r = addr_reg(entry, &hi_only);

    if (hi_only) {
        wr(r, (uint16_t)(addr >> 17));
        return;
    }
    wr(r, (uint16_t)((addr >> 17) & 0xFFFF));
    wr(r + 2, (uint16_t)((addr >> 1) & 0xFFFF));
}

uint32_t sd_get_addr(uint32_t entry)
{
    int hi_only;
    uint32_t r = addr_reg(entry, &hi_only);

    if (hi_only)
        return ((uint32_t)rd(r) << 17) | 0x1FFFF;
    return (((uint32_t)rd(r) << 16) | rd(r + 2)) << 1;
}

/* ---- core attributes (ATTR at core + 0x19A) ---- */

void sd_set_core_attr(uint32_t entry, uint32_t value)
{
    uint32_t c = entry & 1, r = c * 0x400 + 0x19A;
    uint16_t a = g_set[r >> 1] ? g_reg[r >> 1] : rd(r);

    switch (entry & 0xE) {
    case 2: a = (uint16_t)((a & ~0x80) | ((value & 1) << 7)); break;           /* effect */
    case 4: a = (uint16_t)((a & ~0x40) | ((value & 1) << 6)); break;           /* IRQ */
    case 6: a = (uint16_t)((a & ~0x4000) | ((value & 1) << 14)); break;        /* mute */
    case 8: a = (uint16_t)((a & ~0x3F00) | ((value & 0x3F) << 8)); break;      /* noise clock */
    default: return;                                  /* 0xA: S/PDIF mode, nothing on the PC */
    }
    wr(r, a);
}

/* sceSdProcBatch: n records {u16 func, u16 entry, u32 value}; 1 SetParam, 2 SetSwitch,
 * 3 SetAddr, 4 SetCoreAttr, 0x10+ the Get forms. The number done. */
int sd_proc_batch(const uint32_t *batch, uint32_t *results, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        uint32_t fe = batch[i * 2], v = batch[i * 2 + 1], r = 0;
        uint32_t fn = fe & 0xFFFF, entry = fe >> 16;

        switch (fn) {
        case 1: sd_set_param(entry, (uint16_t)v); break;
        case 2: sd_set_switch(entry, v); break;
        case 3: sd_set_addr(entry, v); break;
        case 4: sd_set_core_attr(entry, v); break;
        case 0x10: r = sd_get_param(entry); break;
        case 0x12: r = sd_get_switch(entry); break;
        case 0x13: r = sd_get_addr(entry); break;
        default: break;
        }
        if (results)
            results[i] = r;
    }
    return n;
}

/* sceSdVoiceTrans(ch, mode, iop, spu, size): mode 0 writes sound RAM (read back is not done) */
int sd_voice_trans(int ch, int mode, const void *data, uint32_t spu, uint32_t size)
{
    (void)ch;
    if ((mode & 1) != 0 || !data || spu >= SPU_RAM)
        return 0;
    if (size > SPU_RAM - spu)
        size = SPU_RAM - spu;
    if (!g_ram)
        g_ram = calloc(1, SPU_RAM);
    if (g_ram)
        memcpy(g_ram + spu, data, size);
    if (sd_ok())
        P->spu2_ram_write(spu, data, size);
    return (int)size;
}

/* ---- reverb ----
 * libsd keeps 10 presets (0 off, 1 room, 2 studio A, 3 studio B, 4 studio C, 5 hall, 6 space,
 * 7 echo, 8 delay, 9 pipe): a mask word and 32 values in the PS1 order, and a work area size in
 * 8-byte units. Both tables are read from the module on the disc (its .data section, at +0x60
 * and +0x38). */

typedef struct {
    uint32_t mask;
    uint16_t v[32];
} Preset;

static Preset g_presets[10];
static uint32_t g_sizes[10];
static int g_presets_ok = -1;           /* -1 not read yet, 0 unusable, 1 read */

static uint32_t le32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t le16(const unsigned char *p) { return (uint16_t)(p[0] | p[1] << 8); }

static void read_presets(void)
{
    const char *path = "\\MODULES\\MODULES.BIN;1";
    int64_t size;
    unsigned char *file = 0;
    const unsigned char *m, *data = 0;
    uint32_t off, len, shoff, shnum, shstr, i;

    g_presets_ok = 0;
    size = P->disc_file_size(path);
    if (size <= 0 || size > (16 << 20))
        goto fail;
    /* the module table the game loads from (0x00400C30: offset, size in quadwords) */
    off = le32(sw2e_ram + 0x400C30 + 5 * 8) * 16;
    len = le32(sw2e_ram + 0x400C30 + 5 * 8 + 4) * 16;
    if (len < 0x100 || (int64_t)off + len > size)
        goto fail;
    file = malloc((size_t)size);
    if (!file || P->disc_read_file(path, 0, file, (size_t)size) != size)
        goto fail;
    m = file + off;
    if (memcmp(m, "\177ELF", 4) != 0)
        goto fail;
    shoff = le32(m + 0x20);
    shnum = le16(m + 0x30);
    shstr = le16(m + 0x32);
    if (shoff + shnum * 40 > len || shstr >= shnum)
        goto fail;
    for (i = 0; i < shnum; i++) {
        const unsigned char *s = m + shoff + i * 40;
        uint32_t name = le32(m + shoff + shstr * 40 + 16) + le32(s);

        if (name + 6 <= len && memcmp(m + name, ".data", 6) == 0 && le32(s + 16) + le32(s + 20) <= len) {
            if (le32(s + 20) >= 0x60 + 10 * 0x44)
                data = m + le32(s + 16);
            break;
        }
    }
    if (!data)
        goto fail;
    for (i = 0; i < 10; i++) {
        int k;

        g_sizes[i] = le32(data + 0x38 + i * 4);
        g_presets[i].mask = le32(data + 0x60 + i * 0x44);
        for (k = 0; k < 32; k++)
            g_presets[i].v[k] = le16(data + 0x60 + i * 0x44 + 4 + k * 2);
    }
    if (g_sizes[2] * 8 != 0x1F40 || g_presets[2].mask != 0)
        goto fail;
    g_presets_ok = 1;
    P->log(2, "sound: reverb presets read from the disc's libsd module");
    free(file);
    return;
fail:
    free(file);
    P->log(1, "sound: the reverb presets could not be read from MODULES.BIN: reverb off");
}

/* writes preset `mode` (libsd 0x13C): addresses as value * 4 words, high half first */
static void write_preset(int core, const Preset *p)
{
    static const uint16_t vol[8] = { 0x774, 0x776, 0x778, 0x77A, 0x77C, 0x77E, 0x780, 0x782 };
    int i;

    for (i = 0; i < 32; i++) {
        uint32_t reg;
        int is_addr;

        if (p->mask != 0 && !(p->mask & (1u << i)))
            continue;
        if (i < 2) {
            reg = core * 0x400 + 0x2E4 + i * 4;
            is_addr = 1;
        } else if (i < 10) {
            reg = vol[i - 2] + core * 0x28;
            is_addr = 0;
        } else if (i < 30) {
            reg = core * 0x400 + 0x2EC + (i - 10) * 4;
            is_addr = 1;
        } else {
            reg = 0x784 + (i - 30) * 2 + core * 0x28;
            is_addr = 0;
        }
        if (is_addr) {
            uint32_t w = (uint32_t)p->v[i] << 2;

            wr(reg, (uint16_t)(w >> 16));
            wr(reg + 2, (uint16_t)w);
        } else {
            wr(reg, p->v[i]);
        }
    }
}

/* sceSdClearEffectWorkArea: zeros from ESA to EEA */
void sd_clear_effect_work_area(int core)
{
    uint32_t esa = sd_get_addr(0x1C00 | core), eea = sd_get_addr(0x1D00 | core);

    if (eea > esa && eea < SPU_RAM) {
        void *z = calloc(1, eea - esa + 1);

        if (z) {
            sd_voice_trans(0, 0, z, esa, eea - esa + 1);
            free(z);
        }
    }
}

/* sceSdSetEffectAttr(core, {int core, int mode, short depth L, short depth R, int delay, int
 * feedback}): the preset's registers with the effect off and EVOL 0, ESA = EEA end - size + 1,
 * the area cleared when mode has 0x100, then EVOL = the depths. Delay and feedback (presets 7
 * and 8) are not applied: the game uses preset 2 and off. */
void sd_set_effect_attr(int core, const void *attr20)
{
    const unsigned char *a = attr20;
    uint32_t mode = le32(a + 4) & 0xFF, attr_reg = core * 0x400 + 0x19A, eea, esa;
    uint16_t attr;
    int on;

    if (g_presets_ok < 0)
        read_presets();
    if (mode >= 10 || g_presets_ok != 1)
        return;
    attr = g_set[attr_reg >> 1] ? g_reg[attr_reg >> 1] : rd(attr_reg);
    on = (attr >> 7) & 1;
    if (on)
        wr(attr_reg, (uint16_t)(attr & ~0x80));
    wr(0x764 + core * 0x28, 0);
    wr(0x766 + core * 0x28, 0);
    write_preset(core, &g_presets[mode]);
    eea = sd_get_addr(0x1D00 | core);
    esa = eea - (g_sizes[mode] * 8 - 1);
    wr(core * 0x400 + 0x2E0, (uint16_t)(esa >> 17));
    wr(core * 0x400 + 0x2E2, (uint16_t)(esa >> 1));
    if (on)
        wr(attr_reg, attr);
    if (le32(a + 4) & 0x100)
        sd_clear_effect_work_area(core);
    wr(0x764 + core * 0x28, le16(a + 8));
    wr(0x766 + core * 0x28, le16(a + 10));
}

/* sceSdNote2Pitch: equal temperament, 1/128 semitone steps, 0x1000 = the center note */
uint16_t sd_note2pitch(int center_note, int center_fine, int note, int fine)
{
    double st = (double)(note - center_note) + (double)(fine - center_fine) / 128.0;
    double p = 4096.0 * pow(2.0, st / 12.0);

    if (p > 0x3FFF)
        p = 0x3FFF;
    return (uint16_t)p;
}

/* A minimal sceSdInit: both cores on, every voice off and silent, volumes 0. The game's own
 * start-up batch then sets the routing and the volumes. */
void sd_init(void)
{
    int c, n;

    for (c = 0; c < 2; c++) {
        wr(c * 0x400 + 0x19A, 0x8000);                /* core on (bit 14, mute, clear) */
        wr(c * 0x400 + 0x1A4, 0xFFFF);                /* KOFF all */
        wr(c * 0x400 + 0x1A6, 0x00FF);
        for (n = 0; n < 24; n++) {
            wr(c * 0x400 + n * 0x10 + 0, 0);
            wr(c * 0x400 + n * 0x10 + 2, 0);
            wr(c * 0x400 + n * 0x10 + 4, 0);
        }
        for (n = 0; n < 5; n++) {                     /* PMON, NON, VMIX* */
            static const uint16_t r[5] = { 0x180, 0x184, 0x188, 0x18C, 0x190 };

            wr(c * 0x400 + r[n], 0);
            wr(c * 0x400 + r[n] + 2, 0);
        }
        wr(c * 0x400 + 0x194, 0);
        wr(c * 0x400 + 0x196, 0);
        wr(c * 0x400 + 0x198, 0);                     /* MMIX */
        for (n = 0; n < 8; n++)
            wr(0x760 + c * 0x28 + n * 2, 0);
    }
}

/* ---- save states ---- */

void sw2e_st_raw(FILE *f, int save, void *p, size_t n);

void sd_state(FILE *f, int save)
{
    int have = g_ram != 0;

    sw2e_st_raw(f, save, &have, sizeof(have));
    if (have) {
        if (!g_ram)
            g_ram = calloc(1, SPU_RAM);
        sw2e_st_raw(f, save, g_ram, SPU_RAM);
    }
    sw2e_st_raw(f, save, g_reg, sizeof(g_reg));
    sw2e_st_raw(f, save, g_set, sizeof(g_set));
    if (!save && sd_ok()) {
        uint32_t r;

        if (have && g_ram)
            P->spu2_ram_write(0, g_ram, SPU_RAM);
        for (r = 0; r < 0x1000; r += 2)
            if (g_set[r >> 1] && replayable(r))
                wr(r, g_reg[r >> 1]);
        P->spu2_write(0x1A4, 0xFFFF);                 /* every voice off */
        P->spu2_write(0x1A6, 0x00FF);
        P->spu2_write(0x5A4, 0xFFFF);
        P->spu2_write(0x5A6, 0x00FF);
    }
}
