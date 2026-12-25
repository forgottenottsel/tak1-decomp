#include "ps2_vu0_mmi.h"

/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"

/* The pictures of one kind (whole frame, upper or lower field): the one before, the one after, the one being decoded. */
typedef struct { s32 before, after, current, spare; } Pictures;

typedef struct {
    u8 pad000[0x12c];
    s32 predictions;  /* 0x12c: how many pieces it takes from other pictures */
    u8 pad130[0x10];
} Block;

typedef struct {
    u8 pad000[0x120];
    s32 second_field; /* 0x120 */
    u8 pad124[0x2c];
    s32 type;         /* 0x150 */
    u8 pad154[0x20];
    s32 structure;    /* 0x174 */
    u8 pad178[0x40];
    Pictures frame;   /* 0x1b8 */
    Pictures upper;   /* 0x1c8 */
    Pictures lower;   /* 0x1d8 */
    u8 pad1e8[0x3a8];
    Block block[2];   /* 0x590 */
    s32 which;        /* 0x810: the one of the two in use */
} Decoder;

enum { P_PICTURE = 2 };
enum { LOWER_FIELD = 2, WHOLE_FRAME = 3 };
enum { FROM_AFTER = 4, FROM_BEFORE = 8 };                                  /* kind of a block */
enum { FIELD_MOTION = 1, FRAME_MOTION = 2, DUAL_MOTION = 3 };              /* motion in a whole frame */
enum { ONE_MOTION = 1, TWO_MOTIONS = 2 };                                  /* motion in a field: for all 16 lines, or 8 and 8 */

/* Predicts some lines of a block from a picture. */
extern void av1_fn_00371388(void *decoder, s32 picture, s32 from_field, s32 to_field, s32 line, s32 lines, s32 x, s32 y, s32 move_x,
                            s32 move_y, s32 by_field, s32 average);
/* Works out the vectors of dual motion. */
extern void av1_fn_003729b0(void *decoder, void *vectors, void *correction, s32 x, s32 y);
extern void av1_fn_003701d0(void *decoder, const char *format, s32 value); /* reports an error */
extern const char av1_g_0041d9a8[];
extern const char av1_g_0041d9c8[];
extern const char av1_g_0041d9e8[];

/* Predicts a block from the picture before and the one after, as its kind and motion say. Vectors and fields are given for the
 * two halves of the block, and in each for the picture before and the one after. */
void func_00370C80(Decoder *decoder, s32 x, s32 y, s32 kind, s32 motion, s32 vectors[2][2][2], s32 fields[2][2], s32 *correction) {
    s32 average = 0;
    s32 flag = 1; /* whole frame: motion between fields; one field: use the first field of the same frame */
    s32 dual[2][2];

    decoder->block[decoder->which].predictions = 0;
    if ((kind & FROM_BEFORE) || decoder->type == P_PICTURE) {
        if (decoder->structure == WHOLE_FRAME) {
            if (motion == FRAME_MOTION || !(kind & FROM_BEFORE)) {
                av1_fn_00371388(decoder, decoder->frame.before, 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
            } else if (motion == FIELD_MOTION) {
                av1_fn_00371388(decoder, decoder->frame.before, fields[0][0], 0, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, flag, 0);
                av1_fn_00371388(decoder, decoder->frame.before, fields[1][0], 1, 0, 8, x, y, vectors[1][0][0], vectors[1][0][1] >> 1, flag, 0);
            } else if (motion == DUAL_MOTION) {
                av1_fn_003729b0(decoder, dual, correction, vectors[0][0][0], vectors[0][0][1] >> 1);
                av1_fn_00371388(decoder, decoder->frame.before, 0, 0, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, flag, 0);
                av1_fn_00371388(decoder, decoder->frame.before, 1, 0, 0, 8, x, y, dual[0][0], dual[0][1], flag, 1);
                av1_fn_00371388(decoder, decoder->frame.before, 1, 1, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, flag, 0);
                av1_fn_00371388(decoder, decoder->frame.before, 0, 1, 0, 8, x, y, dual[1][0], dual[1][1], flag, 1);
            } else {
                av1_fn_003701d0(decoder, av1_g_0041d9a8, motion);
            }
        } else {
            s32 pictures[2][2];
            s32 lower = decoder->structure == LOWER_FIELD;

            pictures[0][0] = decoder->upper.before;
            pictures[0][1] = decoder->lower.before;
            pictures[1][0] = decoder->upper.after;
            pictures[1][1] = decoder->lower.after;
            /* The second field of a frame may use the first one, which has just been decoded. */
            if (decoder->type == P_PICTURE && decoder->second_field && lower != fields[0][0]) flag = 1;
            else flag = 0;
            if (motion == ONE_MOTION || !(kind & FROM_BEFORE)) {
                av1_fn_00371388(decoder, pictures[flag][fields[0][0]], 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
            } else if (motion == TWO_MOTIONS) {
                av1_fn_00371388(decoder, pictures[flag][fields[0][0]], 0, 0, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
                flag = decoder->type == P_PICTURE && decoder->second_field && lower != fields[1][0];
                av1_fn_00371388(decoder, pictures[flag][fields[1][0]], 0, 0, 8, 8, x, y, vectors[1][0][0], vectors[1][0][1], 0, 0);
            } else if (motion == DUAL_MOTION) {
                if (decoder->second_field) flag = 1;
                else flag = 0;
                av1_fn_003729b0(decoder, dual, correction, vectors[0][0][0], vectors[0][0][1]);
                av1_fn_00371388(decoder, pictures[0][lower], 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
                av1_fn_00371388(decoder, pictures[flag][!lower], 0, 0, 0, 16, x, y, dual[0][0], dual[0][1], 0, 1);
            } else {
                av1_fn_003701d0(decoder, av1_g_0041d9c8, motion);
            }
        }
        average = 1;
    }

    if (kind & FROM_AFTER) {
        if (decoder->structure == WHOLE_FRAME) {
            flag = 1;
            if (motion == FRAME_MOTION) {
                av1_fn_00371388(decoder, decoder->frame.after, 0, 0, 0, 16, x, y, vectors[0][1][0], vectors[0][1][1], 0, average);
            } else {
                av1_fn_00371388(decoder, decoder->frame.after, fields[0][1], 0, 0, 8, x, y, vectors[0][1][0], vectors[0][1][1] >> 1, flag, average);
                av1_fn_00371388(decoder, decoder->frame.after, fields[1][1], 1, 0, 8, x, y, vectors[1][1][0], vectors[1][1][1] >> 1, flag, average);
            }
        } else if (motion == ONE_MOTION) {
            av1_fn_00371388(decoder, fields[0][1] ? decoder->lower.after : decoder->upper.after, 0, 0, 0, 16, x, y, vectors[0][1][0],
                            vectors[0][1][1], 0, average);
        } else if (motion == TWO_MOTIONS) {
            av1_fn_00371388(decoder, fields[0][1] ? decoder->lower.after : decoder->upper.after, 0, 0, 0, 8, x, y, vectors[0][1][0],
                            vectors[0][1][1], 0, average);
            av1_fn_00371388(decoder, fields[1][1] ? decoder->lower.after : decoder->upper.after, 0, 0, 8, 8, x, y, vectors[1][1][0],
                            vectors[1][1][1], 0, average);
        } else {
            av1_fn_003701d0(decoder, av1_g_0041d9e8, motion);
        }
    }
}
