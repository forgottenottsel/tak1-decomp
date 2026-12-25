/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* One piece of a block that is predicted from another picture. */
typedef struct { s32 to, x, lines, more, step, from, below; } Piece;

/* A block that is being decoded. */
typedef struct {
    s32 work;             /* 0x000 */
    s32 differences;      /* 0x004: address of what the stream adds to the prediction */
    s32 source[4];        /* 0x008 */
    s32 source_right[4];  /* 0x018 */
    s32 predict[4];       /* 0x028: address of the function for each piece */
    s32 predict_color[4]; /* 0x038 */
    Piece piece[4];       /* 0x048 */
    Piece color[4];       /* 0x0b8 */
    s32 to;               /* 0x128: address in the picture */
    s32 predictions;      /* 0x12c */
    s32 whole;            /* 0x130: no prediction */
    s32 last;             /* 0x134 */
    s32 predicted;        /* 0x138 */
    s32 skipped;          /* 0x13c: nothing to add */
} Block;

typedef struct {
    u8 pad000[0x590];
    Block block[2];       /* 0x590 */
    u8 pad810[0xc];
    s32 scratch;          /* 0x81c: address of the prediction */
} Decoder;

extern void av1_fn_00370208(void *decoder, const char *message);
extern void av1_fn_00372718(s32 to, s32 from);                    /* writes a block to the picture */
extern void av1_fn_003726b8(s32 to, s32 prediction, s32 differences); /* and one that is a sum */
extern const char av1_g_0041da08[]; /* "intra && skip MB" */

/* Predicts one of the two blocks in use, adds the differences and writes it to the picture. */
void func_003717A8(Decoder *decoder, s32 which) {
    s32 i;

    if (decoder->block[which].predicted) {
        for (i = 0; i < decoder->block[which].predictions; i++) {
            PS2_CALLFN(void, (void *), decoder->block[which].predict[i])(&decoder->block[which].piece[i]);
            PS2_CALLFN(void, (void *), decoder->block[which].predict_color[i])(&decoder->block[which].color[i]);
        }
    }
    if (decoder->block[which].whole && decoder->block[which].skipped) av1_fn_00370208(decoder, av1_g_0041da08);
    if (decoder->block[which].whole) {
        av1_fn_00372718(decoder->block[which].to, decoder->block[which].differences);
    } else if (decoder->block[which].skipped) {
        av1_fn_00372718(decoder->block[which].to, decoder->scratch);
    } else {
        av1_fn_003726b8(decoder->block[which].to, decoder->scratch, decoder->block[which].differences);
    }
}
