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

#define DMA_CONTROL (*(volatile u32 *)PS2_PTR(0x1000d400))
#define DMA_BUSY(control) (((control) >> 8) & 1)
#define INTRA 1
#define CODED 2
#define BOTH_FIELDS 3
#define LOWER_FIELD 2

extern void av1_fn_003701d0(void *decoder, const char *format, s32 value);
extern const char av1_g_0041d980[];
extern void av1_fn_00370c80(void *decoder, s32 x, s32 y, s32 kind, s32 motion, s32 *predictors, s32 *vectors, s32 *fields);
extern void av1_fn_003754c8(void *decoder);

/* Prepares one block of a picture: where it goes and what it is predicted from. */
s32 func_00370A30(Decoder *decoder, s32 at, s32 skip, s32 kind, s32 motion, s32 *predictors, s32 *vectors, s32 *fields) {
    s32 intra = kind & INTRA;
    s32 column = at % decoder->columns;
    s32 row = at / decoder->columns;
    s32 x = column * 16;
    s32 y = row * 16;

    if (intra) {
        while (DMA_BUSY(DMA_CONTROL)) {
        }
        decoder->block[decoder->which].coded = 0;
    } else {
        if (motion < 1 || motion > 3) {
            av1_fn_003701d0(decoder, av1_g_0041d980, motion);
            decoder->failed = 1;
            return 0;
        }
        av1_fn_00370c80(decoder, x, y, kind, motion, predictors, vectors, fields);
        while (DMA_BUSY(DMA_CONTROL)) {
        }
        av1_fn_003754c8(decoder);
        decoder->block[decoder->which].coded = 1;
    }
    if (skip == 1 && (kind & CODED)) decoder->block[decoder->which].last = 1;
    else decoder->block[decoder->which].last = 0;
    decoder->block[decoder->which].whole = intra;
    if (decoder->order == BOTH_FIELDS) {
        decoder->block[decoder->which].to = ((Frame *)PS2_PTR(decoder->frame))->blocks + (column * ((Frame *)PS2_PTR(decoder->frame))->rows + row) * BLOCK_SIZE;
    } else {
        Frame *field = decoder->order == LOWER_FIELD ? ((Frame *)PS2_PTR(decoder->lower)) : ((Frame *)PS2_PTR(decoder->upper));

        decoder->block[decoder->which].to = field->blocks + (column * field->rows + row) * BLOCK_SIZE;
    }
    return 1;
}
