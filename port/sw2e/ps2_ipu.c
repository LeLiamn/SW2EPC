/*
 * ps2_ipu.c - the IPU (the PS2's MPEG decoder) for the PC build.
 *
 * The game sends coded pictures to the IPU by DMA (channel 4) and receives 16 x 16 tiles of
 * 32-bit pixels (channel 3); the end of that transfer runs a DMAC handler that starts the next
 * decode (src/ipu_picture.c). On the PC, src/ipu_picture.c calls sw2e_ipu_receive() where it
 * starts channel 3: the picture sent on channel 4 (its DMA registers say where) is decoded at
 * once with the port's MPEG-2 decoder (mpeg2_ipu_decode, the IDEC command), converted to RGBA
 * tiles as the IPU's colour conversion gives them (alpha 0x80, the thresholds sceIpuInit sets
 * being 0), and the transfer ends. Generic for PS2 games that use IDEC this way.
 */
#include <stdlib.h>
#include <string.h>
#include "upp.h"
#include "sw2e_mem.h"
#include "upp/media/mpeg2.h"

extern const upp_platform *sw2e_platform;
int (*sw2e_dmac_handler(int channel))(int);

#define DMAC4_MADR (*(volatile unsigned int *)PS2_PTR(0x1000B410))
#define DMAC4_QWC  (*(volatile unsigned int *)PS2_PTR(0x1000B420))

/* `tiles` macroblocks of the picture on channel 4, as 16 x 16 RGBA tiles at `to`. The tiles are
 * in decoding order; the picture's width in macroblocks is not known here, so the planes are
 * decoded one macroblock row of `tiles` wide (the tiles do not depend on the width). */
void sw2e_ipu_receive(unsigned int to, unsigned int qwc)
{
    static int failed;
    int (*done)(int) = sw2e_dmac_handler(3);
    int tiles = (int)(qwc & 0x3FFFFF), got, t, i;
    unsigned int from = DMAC4_MADR, size = DMAC4_QWC * 16;
    unsigned char *y = (unsigned char *)malloc((size_t)tiles * 256 * 3 / 2);
    unsigned char *out = (unsigned char *)PS2_PTR(to);

    got = mpeg2_ipu_decode((const unsigned char *)PS2_PTR(from), size, tiles, 1,
                           y, y + tiles * 256, y + tiles * 256 + tiles * 64);
    if (got < tiles && !failed) {
        failed = 1;
        sw2e_platform->log(1, "IPU: picture at 0x%08X: %d of %d macroblocks decoded (the rest black)",
                           from, got, tiles);
    }
    for (t = 0; t < tiles; t++) {
        Mpeg2Frame f;

        if (t >= got) {
            for (i = 0; i < 256; i++) {
                out[t * 1024 + i * 4 + 0] = out[t * 1024 + i * 4 + 1] = out[t * 1024 + i * 4 + 2] = 0;
                out[t * 1024 + i * 4 + 3] = 0x80;
            }
            continue;
        }
        f.width = 16;
        f.height = 16;
        f.y = y + t * 16;
        f.cb = y + tiles * 256 + t * 8;
        f.cr = y + tiles * 256 + tiles * 64 + t * 8;
        f.y_stride = tiles * 16;
        f.c_stride = tiles * 8;
        f.number = 0;
        mpeg2_to_rgba(&f, out + t * 1024, 64);
    }
    free(y);
    if (done) {
        done(3);
    } else {
        /* No channel 3 handler (one not registered again in a part not decompiled yet): the
         * game's own end-of-decode handler, so that its queue moves on instead of waiting. */
        static int said;
        int func_00143B50(int arg);

        if (!said++)
            sw2e_platform->log(1, "IPU: no handler on channel 3; the decode queue's own one is called");
        func_00143B50(3);
    }
}
