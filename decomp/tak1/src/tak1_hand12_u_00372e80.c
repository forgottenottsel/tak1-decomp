#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A decoded picture. */
typedef struct {
    s32 blocks;   /* 0x00: address */
    s32 pad04[3];
    s32 rows;     /* 0x10: of blocks */
    s32 pad14[21];
} Frame;

/* One piece of a block that is predicted from another picture. */
typedef struct {
    s32 to;       /* 0x00: address */
    s32 x;        /* 0x04: in the block */
    s32 lines;    /* 0x08: in this block */
    s32 more;     /* 0x0c: in the block below */
    s32 step;     /* 0x10: between lines */
    s32 from;     /* 0x14: address */
    s32 below;    /* 0x18 */
} Piece;

#define BLOCK_SIZE 0x180

/* A block that is being decoded. */
typedef struct {
    s32 work;         /* 0x000: address of the blocks to predict from */
    s32 pad004;
    s32 source[4];    /* 0x008: address of those blocks in the picture */
    s32 source_right[4]; /* 0x018 */
    s32 predict[4];   /* 0x028: address of the function */
    s32 predict_color[4]; /* 0x038 */
    Piece piece[4];   /* 0x048 */
    Piece color[4];   /* 0x0b8 */
    s32 to;           /* 0x128: address in the picture */
    s32 predictions;  /* 0x12c */
    s32 whole;        /* 0x130: no prediction */
    s32 last;         /* 0x134 */
    s32 coded;        /* 0x138 */
    s32 waiting;      /* 0x13c */
} Block;

typedef struct {
    u8 pad000[0x11c];
    s32 failed;       /* 0x11c: a mistake in the stream */
    u8 pad120[0x0c];
    s32 columns;      /* 0x12c: of blocks */
    u8 pad130[0x44];
    s32 order;        /* 0x174: 1 upper field, 2 lower field, 3 both */
    u8 pad178[0x48];
    s32 frame;     /* 0x1c0 */
    s32 pad1c4[3];
    s32 upper;     /* 0x1d0 */
    s32 pad1d4[3];
    s32 lower;     /* 0x1e0 */
    u8 pad1e4[0x3ac];
    Block block[2];   /* 0x590 */
    s32 which;        /* 0x810: the one of the two in use */
    s32 pad814[2];
    s32 scratch;      /* 0x81c: address */
} Decoder;

enum { ALL_DONE = 0, BAD_BLOCK = 1, BAD_SLICE = 2, SLICE_END = 3 };

extern s32 av1_fn_00372d50(void *decoder, s32 blocks, s32 *at, s32 *skip, s32 *predictors); /* start of a slice */
extern s32 av1_fn_003727a0(void *decoder);
extern u32 av1_fn_00373c50(void *decoder, s32 bits); /* looks at bits */
extern s32 av1_fn_00372b38(void *decoder);           /* takes the number of blocks to skip */
extern void av1_fn_00370208(void *decoder, const char *message);
extern const char av1_g_0041dae0[];
extern s32 av1_fn_00373130(void *decoder, s32 *kind, s32 *motion, s32 *type, s32 *predictors, s32 *vectors, s32 *fields);
extern s32 av1_fn_00373070(void *decoder, s32 *predictors, s32 *motion, s32 *vectors, s32 *kind);
extern s32 av1_fn_00370a30(void *decoder, s32 at, s32 skip, s32 kind, s32 motion, s32 *predictors, s32 *vectors, s32 *fields);
extern void av1_fn_003717a8(void *decoder, s32 which);

/* Decodes one slice of a picture. */
s32 func_00372E80(Decoder *decoder, s32 blocks) {
    s32 predictors[8];
    s32 vectors[4];
    s32 fields[4];
    s32 at = 0;
    s32 skip = 0;
    s32 kind;
    s32 motion;
    s32 type;
    s32 result = av1_fn_00372d50(decoder, blocks, &at, &skip, predictors);

    if (result != 0) return result;
    decoder->failed = 0;
    for (;;) {
        if (at >= blocks) return ALL_DONE;
        decoder->block[decoder->which].waiting = 0;
        if (av1_fn_003727a0(decoder) == 0) return BAD_SLICE;
        if (skip == 0) {
            if (av1_fn_00373c50(decoder, 23) == 0 || decoder->failed) {
                decoder->failed = 0;
                return SLICE_END;
            }
            skip = av1_fn_00372b38(decoder);
            if (decoder->failed) {
                decoder->failed = 0;
                return BAD_BLOCK;
            }
        }
        if (at >= blocks) {
            av1_fn_00370208(decoder, av1_g_0041dae0);
            return BAD_SLICE;
        }
        if (skip == 1) {
            if (av1_fn_00373130(decoder, &kind, &motion, &type, predictors, vectors, fields) == 0) {
                decoder->failed = 0;
                return BAD_BLOCK;
            }
        } else if (av1_fn_00373070(decoder, predictors, &motion, vectors, &kind) == 0) {
            decoder->failed = 0;
            return BAD_SLICE;
        }
        if (av1_fn_00370a30(decoder, at, skip, kind, motion, predictors, vectors, fields) == 0) {
            decoder->failed = 0;
            return BAD_SLICE;
        }
        if (at != 0) av1_fn_003717a8(decoder, decoder->which ^ 1);
        at++;
        decoder->which ^= 1;
        skip--;
    }
}
