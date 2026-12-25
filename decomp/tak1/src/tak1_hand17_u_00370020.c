/* Movie library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define B_PICTURE 3

typedef struct {
    u8 pad000[0x118];
    s32 frame;         /* 0x118: number of the frame, from 1 */
    u8 pad11c[4];
    s32 second_field;  /* 0x120: it is still to come */
    u8 pad124[0x50];
    s32 picture_type;  /* 0x174 */
    u8 pad178[0x44];
    s32 extra_picture; /* 0x1bc: address */
    u8 pad1c0[0xc];
    s32 newer_picture; /* 0x1cc: address */
    u8 pad1d0[0xc];
    s32 older_picture; /* 0x1dc: address */
} Decoder;

extern void av1_fn_00370208(void *decoder, const char *message); /* reports an error */
extern void av1_fn_00375200(void *decoder, s32 picture, s32 frame);
extern void av1_fn_00375310(void *decoder, s32 newer, s32 older, s32 frame);
extern const char av1_g_0041d838[]; /* the second field is missing */

/* Shows the last frame that was decoded, unless only half of it came in. */
void func_00370020(Decoder *decoder) {
    s32 frame = decoder->frame;

    if (decoder->second_field) {
        av1_fn_00370208(decoder, av1_g_0041d838);
    } else if (decoder->picture_type == B_PICTURE) {
        av1_fn_00375200(decoder, decoder->extra_picture, frame - 1);
    } else {
        av1_fn_00375310(decoder, decoder->newer_picture, decoder->older_picture, frame - 1);
    }
    decoder->second_field = 0;
}
