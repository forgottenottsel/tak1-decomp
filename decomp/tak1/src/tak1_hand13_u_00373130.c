#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { TOP_FIELD = 1, BOTTOM_FIELD = 2, FRAME = 3 };
enum { I_PICTURE = 1, P_PICTURE = 2, B_PICTURE = 3 };
enum { INTRA = 1, CODED = 2, BACKWARD = 4, FORWARD = 8, QUANTIZER = 16 };
enum { FIELD_VECTORS = 1, FRAME_VECTORS = 2, DUAL_PRIME = 3 };

typedef struct {
    u8 pad0000[4];
    s32 address;               /* 0x004 */
    u8 pad0008[0x134];
    s32 empty;                 /* 0x13c */
} Blocks;

typedef struct {
    u8 pad0000[0x11c];
    s32 error;                 /* 0x11c */
    u8 pad0120[0x30];
    s32 type;                  /* 0x150 */
    s32 forward_full_pixels;   /* 0x154 */
    s32 forward_code;          /* 0x158 */
    s32 backward_full_pixels;  /* 0x15c */
    s32 backward_code;         /* 0x160 */
    s32 codes[2][2];           /* 0x164 */
    s32 structure;             /* 0x174 */
    s32 top_field_first;       /* 0x178 */
    s32 frame_only;            /* 0x17c: only frame prediction and frame transform */
    s32 concealment;           /* 0x180: intra macroblocks have vectors too */
    u8 pad0184[0x2c];
    s32 reset_dc;              /* 0x1b0 */
    s32 quantizer;             /* 0x1b4 */
    u8 pad01b8[0x3d8];
    Blocks blocks[2];          /* 0x590 */
    s32 current_blocks;        /* 0x810 */
    u8 pad0814[0x34];
    s32 mpeg2;                 /* 0x848 */
} Decoder;

#define IPU_CTRL (*(volatile u32 *)PS2_PTR(0x10002010U))

extern const u8 av1_g_0041db30[];
extern void av1_fn_00370208(void *decoder, const char *message);
extern void av1_fn_00373660(void *decoder, void *predictors, void *correction, void *field_select, s32 backward, s32 count, s32 frame_format,
                            s32 code_x, s32 code_y, s32 dual_prime, s32 scale);
extern void av1_fn_00373800(void *decoder, void *predictors, void *correction, s32 code_x, s32 code_y, s32 dual_prime, s32 scale,
                            s32 full_pixels);
extern void av1_fn_00373950(void *decoder, u32 command);
extern void av1_fn_00373980(void *decoder);
extern s32 av1_fn_00373ad8(void *decoder, s32 kind);
extern void av1_fn_00373d58(void *decoder, s32 bits);
extern s32 av1_fn_00373e48(void *decoder, s32 bits);
extern void av1_fn_00375620(s32 address, s32 size);

/* Reads a macroblock's header and starts decoding its blocks. Returns 0 on an error in the stream. */
s32 func_00373130(Decoder *decoder, s32 *modes, s32 *motion, s32 *field_transform, s32 predictors[2][2][2], s32 field_select[2][2],
                  s32 *correction) {
    s32 count, frame_format, dual_prime, scale;

    IPU_CTRL = (IPU_CTRL & 0xf8ffffff) | (decoder->type << 24);
    *modes = av1_fn_00373ad8(decoder, 1);
    if (*modes == 0) {
        av1_fn_00370208(decoder, (const char *)av1_g_0041db30);
        decoder->error = 1;
        return 0;
    }
    if (*modes & (FORWARD | BACKWARD)) {
        if (decoder->structure == FRAME && decoder->frame_only) {
            *motion = FRAME_VECTORS;
        } else {
            *motion = av1_fn_00373e48(decoder, 2);
        }
    } else if ((*modes & INTRA) && decoder->concealment) {
        *motion = decoder->structure == FRAME ? FRAME_VECTORS : FIELD_VECTORS;
    }
    if (decoder->structure == FRAME) {
        count = *motion == FIELD_VECTORS ? 2 : 1;
        frame_format = *motion == FRAME_VECTORS;
    } else {
        count = *motion == 2 ? 2 : 1;
        frame_format = 0;
    }
    dual_prime = *motion == DUAL_PRIME;
    scale = !frame_format && decoder->structure == FRAME;
    *field_transform = decoder->structure == FRAME && !decoder->frame_only && (*modes & (CODED | INTRA)) ? av1_fn_00373e48(decoder, 1) : 0;
    if (*modes & QUANTIZER) decoder->quantizer = av1_fn_00373e48(decoder, 5);
    if ((*modes & FORWARD) || ((*modes & INTRA) && decoder->concealment)) {
        if (decoder->mpeg2) {
            av1_fn_00373660(decoder, predictors, correction, field_select, 0, count, frame_format, decoder->codes[0][0] - 1,
                            decoder->codes[0][1] - 1, dual_prime, scale);
        } else {
            av1_fn_00373800(decoder, predictors, correction, decoder->forward_code - 1, decoder->forward_code - 1, 0, 0,
                            decoder->forward_full_pixels);
        }
    }
    if (decoder->error) return 0;
    if (*modes & BACKWARD) {
        if (decoder->mpeg2) {
            av1_fn_00373660(decoder, predictors, correction, field_select, 1, count, frame_format, decoder->codes[1][0] - 1,
                            decoder->codes[1][1] - 1, 0, scale);
        } else {
            av1_fn_00373800(decoder, predictors[0][1], correction, decoder->backward_code - 1, decoder->backward_code - 1, 0, 0,
                            decoder->backward_full_pixels);
        }
    }
    if (decoder->error) return 0;
    if ((*modes & INTRA) && decoder->concealment) av1_fn_00373d58(decoder, 1);
    if (*modes & (CODED | INTRA)) {
        av1_fn_00375620(decoder->blocks[decoder->current_blocks].address, 0x300);
        av1_fn_00373980(decoder);
        av1_fn_00373950(decoder, (*modes & INTRA) << 27 | decoder->quantizer << 16 | 0x20000000 | decoder->reset_dc << 26 | *field_transform << 25);
    } else {
        decoder->blocks[decoder->current_blocks].empty = 1;
    }
    decoder->reset_dc = 0;
    if (decoder->error) return 0;
    if (!(*modes & INTRA)) decoder->reset_dc = 1;
    if ((*modes & INTRA) && !decoder->concealment) {
        predictors[0][0][0] = predictors[0][0][1] = predictors[1][0][0] = predictors[1][0][1] = 0;
        predictors[0][1][0] = predictors[0][1][1] = predictors[1][1][0] = predictors[1][1][1] = 0;
    }
    if (decoder->type == P_PICTURE && !(*modes & (FORWARD | INTRA))) {
        predictors[0][0][0] = predictors[0][0][1] = predictors[1][0][0] = predictors[1][0][1] = 0;
        if (decoder->structure == FRAME) {
            *motion = FRAME_VECTORS;
        } else {
            *motion = FIELD_VECTORS;
            field_select[0][0] = decoder->structure == BOTTOM_FIELD;
        }
    }
    return 1;
}
