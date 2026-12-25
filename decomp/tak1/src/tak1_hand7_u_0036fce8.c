#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Decoder state, only the fields used here. */
typedef struct {
    u8 pad_000[4];
    s32 frame_count;    /* 0x004 */
    s32 started;        /* 0x008 */
    u8 pad_00c[0xa0];
    s32 delay;          /* 0x0ac */
    u8 pad_0b0[0x68];
    s32 picture_count;  /* 0x118 */
    u8 pad_11c[4];
    s32 second_field;   /* 0x120 */
    u8 pad_124[0x50];
    s32 structure;      /* 0x174: 3 = whole frame */
} Decoder_36fce8;

typedef struct {
    u8 pad_00[8];
    s32 shown;          /* 0x08 */
    u8 pad_0c[0x34];
    s32 decoder;        /* 0x40 */
} Stream_36fce8;

extern void av1_fn_0036fa70(void *stream);
extern s32 av1_fn_00374920(void *dec);
extern void av1_fn_003749f0(void *dec, s32 picture, s32 frame);
extern s32 av1_fn_00374a80(void *dec, s32 flag);

/* Reads the next picture header and decodes the picture; returns whether both worked. */
static __inline__ s32 read_picture(Decoder_36fce8 *dec) {
    s32 found = av1_fn_00374a80(dec, 0);
    s32 ok = 0;

    if (found != 0) {
        ok = av1_fn_00374920(dec) != 0;
    }
    return ok;
}

/* Decodes the next picture, or skips it once the wanted frame is reached, and advances the counters.
   Returns whether a picture was read. */
s32 func_0036FCE8(Stream_36fce8 *stream, s32 frame, s32 last_frame) {
    Decoder_36fce8 *dec = (Decoder_36fce8 *)PS2_PTR(stream->decoder);
    s32 skipped = 0;
    s32 ok;

    if (last_frame == -1 || frame < last_frame) {
        if (dec->started == 0) {
            stream->shown = 0;
            dec->started = 1;
        }
        ok = read_picture(dec);
    } else {
        ok = av1_fn_00374a80(dec, 0);
        skipped = 1;
        av1_fn_0036fa70(stream);
    }
    av1_fn_003749f0(dec, dec->picture_count, dec->frame_count);
    if (dec->structure != 3 && !skipped) {
        dec->second_field = !dec->second_field;
    }
    stream->shown = dec->picture_count - dec->delay;
    if (dec->second_field == 0) {
        dec->picture_count++;
        dec->frame_count++;
    }
    return ok;
}
