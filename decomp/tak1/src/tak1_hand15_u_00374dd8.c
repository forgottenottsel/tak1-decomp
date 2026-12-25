/* Console movie library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* interrupts on */

/* The registers of the two transfer channels of the scratchpad. */
#define REGISTER(address) (*(volatile s32 *)PS2_PTR(address))
#define FROM_CONTROL REGISTER(0x1000d000)
#define FROM_MEMORY REGISTER(0x1000d010)
#define FROM_QUADWORDS REGISTER(0x1000d020)
#define FROM_SCRATCHPAD REGISTER(0x1000d080)
#define TO_CONTROL REGISTER(0x1000d400)
#define TO_MEMORY REGISTER(0x1000d410)
#define TO_QUADWORDS REGISTER(0x1000d420)
#define TO_SCRATCHPAD REGISTER(0x1000d480)
#define START 0x100
#define TO_IT 1

#define PHYSICAL 0x0fffffff
#define BLOCK_BYTES 384
#define HALF_BLOCK_BYTES 192
#define WHOLE_FRAME 3

typedef struct {
    u8 pad00[0xd8];
    s32 image;     /* 0xd8 */
    u8 pad_dc[4];
    s32 width;     /* 0xe0 */
    s32 height;    /* 0xe4 */
    u8 pad_e8[0x8c];
    s32 structure; /* 0x174 */
} Decoder;

typedef struct {
    s32 image;  /* 0x00 */
    s32 pad04[2];
    s32 rows;   /* 0x0c */
    s32 blocks; /* 0x10: in one row */
} Picture;

/* Copies a picture through the scratchpad, a row of blocks at a time. */
void func_00374DD8(Decoder *decoder, Picture *picture) {
    s32 from = picture->image & PHYSICAL;
    s32 fields;
    s32 to = decoder->image & PHYSICAL;
    s32 row_bytes;
    s32 quadwords;
    s32 stride;
    s32 field;

    if (decoder->structure == WHOLE_FRAME || decoder->width == 0) {
        row_bytes = picture->blocks * BLOCK_BYTES;
        quadwords = row_bytes >> 4;
        if (decoder->width != 0) stride = (decoder->width >> 4) * BLOCK_BYTES;
        else stride = row_bytes;
        fields = 1;
    } else {
        stride = (decoder->width >> 4) * HALF_BLOCK_BYTES;
        row_bytes = (picture->blocks >> 1) * BLOCK_BYTES;
        fields = 2;
        quadwords = row_bytes >> 4;
    }
    for (field = 0; field < fields; field++) {
        s32 target = to;
        s32 row;

        for (row = 0; row < picture->rows; row++) {
            av1_fn_00390218();
            TO_SCRATCHPAD = 0;
            TO_MEMORY = from;
            TO_QUADWORDS = quadwords;
            TO_CONTROL = START | TO_IT;
            av1_fn_00390260();
            while (TO_CONTROL & START) {
            }

            av1_fn_00390218();
            FROM_SCRATCHPAD = 0;
            FROM_MEMORY = target;
            FROM_QUADWORDS = quadwords;
            FROM_CONTROL = START;
            av1_fn_00390260();
            while (FROM_CONTROL & START) {
            }
            while (FROM_QUADWORDS) {
            }
            target += stride;
            from += row_bytes;
        }
        to += decoder->height * HALF_BLOCK_BYTES;
    }
}
