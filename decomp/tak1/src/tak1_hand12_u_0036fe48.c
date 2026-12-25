#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 done;              /* 0x000 */
    s32 frames;            /* 0x004 */
    s32 started;           /* 0x008 */
    u8 pad000c[0xa0];
    s32 first_picture;     /* 0x0ac */
    u8 pad00b0[0x24];
    s32 progressive;       /* 0x0d4 */
    u8 pad00d8[0x40];
    s32 picture;           /* 0x118 */
    u8 pad011c[4];
    s32 decoding;          /* 0x120 */
    u8 pad0124[0x50];
    s32 field_count;       /* 0x174 */
} Decoder;

typedef struct { u8 pad0000[8]; s32 frame; u8 pad000c[0x34]; s32 decoder; } Movie;

extern s32 av1_fn_0036ffa8(void *movie);
extern s32 av1_fn_00374080(void *decoder);
extern s32 av1_fn_00374920(void *decoder);
extern void av1_fn_0036fa70(void *movie);
extern void av1_fn_003749f0(void *decoder, s32 picture, s32 frame);
extern s32 av1_fn_00374a80(void *decoder, s32 second);

/* Decodes the next picture. Before frame `last` (always if it is -1) the picture is also put on display. Returns whether one was
 * displayed, 0 at the end of the stream, or -1 if the picture's fields do not add up. */
s32 func_0036FE48(Movie *movie, s32 frame, s32 last) {
    Decoder *decoder = (Decoder *)PS2_PTR(movie->decoder);
    s32 display = 0;
    s32 fields, ready, displayed;

    decoder->decoding = 0;
    if (last == -1 || frame < last) display = 1;
    if (decoder->started == 0) {
        movie->frame = 0;
        decoder->started = 1;
    }
    if (av1_fn_00374a80(decoder, 0) && display) av1_fn_00374920(decoder);
    decoder->decoding = 1;
    if (!av1_fn_00374080(decoder)) {
        av1_fn_0036ffa8(movie);
        decoder->done = 1;
        return 0;
    }
    fields = 2;
    if (decoder->progressive != 1) fields = 1;
    if (decoder->field_count != fields) return -1;
    ready = 0;
    if (av1_fn_00374a80(decoder, 1)) ready = 1;
    displayed = 0;
    if (ready && display && av1_fn_00374920(decoder)) displayed = 1;
    av1_fn_003749f0(decoder, decoder->picture, decoder->frames);
    decoder->decoding = 0;
    movie->frame = decoder->picture - decoder->first_picture;
    decoder->picture++;
    decoder->frames++;
    if (!display) av1_fn_0036fa70(movie);
    return displayed;
}
