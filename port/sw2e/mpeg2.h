/*
 * mpeg2.h - an MPEG-2 video decoder (ISO/IEC 13818-2, main profile: 4:2:0, frame pictures with
 * frame or field prediction, I / P / B), for the movies on the disc. Written for the PC port; it
 * takes the place of the PS2's IPU and of the movie library that drove it. Generic for PS2 games.
 */
#ifndef SW2E_MPEG2_H
#define SW2E_MPEG2_H

#include <stddef.h>

typedef struct Mpeg2 Mpeg2;

/* A decoded frame, in display order: planes of `width` x `height` (Y) and half that (Cb, Cr),
 * each with its stride. */
typedef struct {
    int width, height;
    const unsigned char *y, *cb, *cr;
    int y_stride, c_stride;
    int number;                 /* frames given so far, from 0 */
} Mpeg2Frame;

typedef void (*Mpeg2Output)(void *user, const Mpeg2Frame *frame);

Mpeg2 *mpeg2_new(Mpeg2Output out, void *user);
void mpeg2_free(Mpeg2 *d);

/* Gives the next bytes of the video elementary stream; frames are output as they are complete. */
void mpeg2_push(Mpeg2 *d, const unsigned char *data, size_t size);

/* The end of the stream: the last frames are output. */
void mpeg2_flush(Mpeg2 *d);

/* Converts a frame to 32-bit RGBA (alpha 0x80, as the GS expects), `stride` bytes per row. */
void mpeg2_to_rgba(const Mpeg2Frame *f, unsigned char *rgba, int stride);

/* Decodes one PS2 IPU picture (the data of an IDEC command, from its flags byte) of mb_w x mb_h
 * macroblocks into planes (Y: mb_w * 16 wide, Cb / Cr: mb_w * 8). The macroblocks decoded. */
int mpeg2_ipu_decode(const unsigned char *data, size_t size, int mb_w, int mb_h,
                     unsigned char *y, unsigned char *cb, unsigned char *cr);

#endif
