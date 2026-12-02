/*
 * koei_snd_hd.c - the queries Koei's sound driver makes on a Sony HD header (the "sdhd" IOP
 * module, MODULES.BIN module 6), written from the header format (docs/iop_sound.md section
 * 4.2, tools/soundbank.py). The Sony module is not copied.
 *
 * An HD header is a run of "IECS" chunks: Vers, Head (+0x10; offsets of the other chunks at
 * +0x14..), Prog, Sset, Smpl, Vagi. Each table chunk holds, from +0xC, the highest index, then
 * one offset per index (from the chunk's start; 0xFFFFFFFF = empty).
 */
#include <string.h>
#include "koei_snd.h"

static uint32_t u32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static unsigned u16(const unsigned char *p) { return (unsigned)(p[0] | p[1] << 8); }

/* the record `index` of the table chunk whose offset is at Head + at, or 0 */
static const unsigned char *record(const unsigned char *hd, int at, int index)
{
    uint32_t chunk, off;
    const unsigned char *c;

    if (!hd || memcmp(hd + 0x10, "IECSdaeH", 8) != 0 || index < 0)
        return 0;
    chunk = u32(hd + 0x10 + at);
    if (chunk == 0xFFFFFFFFu || chunk >= u32(hd + 0x1C))
        return 0;
    c = hd + chunk;
    if ((uint32_t)index > u32(c + 0xC))
        return 0;
    off = u32(c + 0x10 + index * 4);
    if (off == 0xFFFFFFFFu)
        return 0;
    return c + off;
}

#define PROG(hd, i) record(hd, 0x14, i)
#define SSET(hd, i) record(hd, 0x18, i)
#define SMPL(hd, i) record(hd, 0x1C, i)
#define VAGI(hd, i) record(hd, 0x20, i)

/* sdhd 18, CheckProgramNumber: 0 when the program exists, -1 otherwise */
int hd_check_program(const unsigned char *hd, int prog)
{
    const unsigned char *p = PROG(hd, prog);

    return p && u32(p) != 0xFFFFFFFFu ? 0 : -1;
}

/* sdhd 9, GetProgramParam */
int hd_program(const unsigned char *hd, int prog, HdProg *out)
{
    const unsigned char *p = PROG(hd, prog);

    if (!p)
        return -1;
    out->volume = p[6];
    out->pan = p[7];
    out->transpose = (signed char)p[8];
    out->detune = (signed char)p[9];
    return 0;
}

/* sdhd 21 / 19, GetSplitBlockByNote / GetSplitBlockCountByNote: the splits whose key range holds
 * `note` (out may be 0 to count) */
int hd_splits(const unsigned char *hd, int prog, int note, HdSplit *out, int max)
{
    const unsigned char *p = PROG(hd, prog);
    int i, n = 0, count, size;

    if (!p || u32(p) == 0xFFFFFFFFu)
        return 0;
    count = p[4];
    size = p[5];
    for (i = 0; i < count; i++) {
        const unsigned char *s = p + u32(p) + i * size;

        if (note < s[2] || note > s[4])
            continue;
        if (out && n < max) {
            out[n].sample_set = (int)u16(s);
            out[n].volume = s[0x10];
            out[n].pan = s[0x11];
            out[n].transpose = (signed char)s[0x12];
            out[n].detune = (signed char)s[0x13];
        }
        n++;
    }
    return n;
}

/* sdhd 13: the sample set's velocity curve (0-5) */
int hd_sample_set_curve(const unsigned char *hd, int set)
{
    const unsigned char *s = SSET(hd, set);

    return s ? s[0] : 0;
}

/* sdhd 33 / 31, GetSampleParamByVelocity / GetSampleParamCountByVelocity: the samples of the set
 * whose velocity range holds `vel` (out may be 0 to count) */
int hd_samples(const unsigned char *hd, int set, int vel, HdSample *out, int max)
{
    const unsigned char *s = SSET(hd, set);
    int i, n = 0;

    if (!s)
        return 0;
    for (i = 0; i < s[3]; i++) {
        const unsigned char *m = SMPL(hd, (int)u16(s + 4 + i * 2));

        if (!m || vel < m[2] || vel > m[4])
            continue;
        if (out && n < max) {
            out[n].vag = (int)u16(m);
            out[n].base_note = m[0xB];
            out[n].detune = (signed char)m[0xC];
            out[n].pan = m[0xD];
            out[n].priority = m[0xF];
            out[n].volume = m[0x10];
            out[n].adsr1 = u16(m + 0x12);
            out[n].adsr2 = u16(m + 0x14);
            out[n].attr = m[0x29];
        }
        n++;
    }
    return n;
}

/* sdhd 28, GetSampleParamCountByNoteVelocity: how many voices a note needs */
int hd_sample_count(const unsigned char *hd, int prog, int note, int vel)
{
    HdSplit sp[32];
    int i, n = hd_splits(hd, prog, note, sp, 32), total = 0;

    for (i = 0; i < n && i < 32; i++)
        total += hd_samples(hd, sp[i].sample_set, vel, 0, 0);
    return total;
}

/* sdhd 17, GetVAGInfoParam: the sample's offset in the BD and its rate */
int hd_vag(const unsigned char *hd, int vag, HdVag *out)
{
    const unsigned char *v = VAGI(hd, vag);

    if (!v)
        return -1;
    out->offset = u32(v);
    out->rate = (int)u16(v + 4);
    return 0;
}
