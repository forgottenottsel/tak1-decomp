/* Movie library: time stamps and flags of a decoded picture. */
#include "ps2_types.h"

typedef struct {
    u8 pad00[0x18];
    s64 shown_at;     /* 0x18: negative when the stream does not say */
    s64 decoded_at;   /* 0x20 */
    u8 pad28[4];
    s32 structure;    /* 0x2c */
    s32 coding;       /* 0x30 */
    s32 type;         /* 0x34 */
    s32 progressive;  /* 0x38 */
    s32 top_first;    /* 0x3c */
    s32 repeat_first; /* 0x40 */
} Picture;
typedef struct {
    u8 pad00[0x70];
    s32 has_base;      /* 0x70 */
    u8 pad74[4];
    s64 period;        /* 0x78: ticks in two pictures */
    s32 base;          /* 0x80: time of the last stamped picture */
    u8 pad84[4];
    s64 since_base;    /* 0x88: pictures since then */
    s32 odd_halves;    /* 0x90 */
    u8 pad94[0x5c];
    s64 next_shown_at; /* 0xf0 */
    s32 next_state;    /* 0xf8 */
} Decoder;

extern s64 av1_fn_00217278(s64 a, s64 b); /* 64-bit multiply */

#define NEXT_READY 2

/* Gives the time to show a picture (worked out from the last known one when the stream has none), the time it was
   decoded, and its flags packed into one word. */
void func_00375070(Decoder *decoder, const Picture *picture, s64 *shown_at, s64 *decoded_at, s64 *flags) {
    if (decoder->has_base) {
        if (picture->shown_at < 0 && decoder->base >= 0) {
            s32 base = decoder->base;
            s32 pictures = (s32)decoder->since_base;
            s64 is_odd = av1_fn_00217278(pictures & 1, decoder->period & 1);
            s32 halves = decoder->odd_halves;
            s32 rounding = (s32)av1_fn_00217278(is_odd, halves & 1);

            *shown_at = base + ((s32)(av1_fn_00217278(decoder->period, pictures) >> 1) + rounding);
            if (av1_fn_00217278(pictures & 1, decoder->period & 1)) decoder->odd_halves = halves + 1;
        } else {
            *shown_at = picture->shown_at;
        }
    } else {
        *shown_at = picture->shown_at;
    }
    if (decoder->next_state == NEXT_READY && decoder->next_shown_at >= 0) {
        *shown_at = decoder->next_shown_at;
        decoder->next_state = 0;
        decoder->next_shown_at = -1;
    }
    *decoded_at = picture->decoded_at;
    *flags = ((s64)picture->type << 8) | ((s64)picture->progressive << 7) | ((s64)picture->top_first << 6)
             | ((s64)picture->repeat_first << 5) | ((s64)picture->coding << 3) | picture->structure;
}
