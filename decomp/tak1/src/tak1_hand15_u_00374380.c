/* Console movie library, reconstructed from the retail binary only. Field names follow the MPEG-2 standard. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The control register of the image unit. */
#define UNIT_CONTROL (*(volatile u32 *)PS2_PTR(0x10002010))
#define DC_PRECISION_SHIFT 16
#define ALTERNATE_SCAN_SHIFT 20
#define INTRA_VLC_SHIFT 21
#define SCALE_TYPE_SHIFT 22

typedef struct {
    u8 pad000[0xd4];
    u32 first_structure; /* 0x0d4: that of the first picture; 0 before it */
    u8 pad0d8[0x8c];
    u32 f_code[4];       /* 0x164: ranges of the motion vectors */
    u32 structure;       /* 0x174 */
    u32 top_field_first; /* 0x178 */
    u32 frame_only;      /* 0x17c: frame prediction and frame DCT only */
    u32 concealment;     /* 0x180 */
    u32 repeat_field;    /* 0x184 */
    u32 progressive;     /* 0x188 */
} Decoder;

extern u32 av1_fn_00373e48(void *decoder, s32 count); /* the next bits of the stream */

/* Reads the coding extension of a picture and sets the image unit up for it. */
void func_00374380(Decoder *decoder) {
    u32 value;

    decoder->f_code[0] = av1_fn_00373e48(decoder, 4);
    decoder->f_code[1] = av1_fn_00373e48(decoder, 4);
    decoder->f_code[2] = av1_fn_00373e48(decoder, 4);
    decoder->f_code[3] = av1_fn_00373e48(decoder, 4);
    value = av1_fn_00373e48(decoder, 2);
    UNIT_CONTROL = (UNIT_CONTROL & ~(3U << DC_PRECISION_SHIFT)) | (value << DC_PRECISION_SHIFT);
    value = av1_fn_00373e48(decoder, 2);
    decoder->structure = value;
    if (decoder->first_structure == 0) decoder->first_structure = value;
    decoder->top_field_first = av1_fn_00373e48(decoder, 1);
    decoder->frame_only = av1_fn_00373e48(decoder, 1);
    decoder->concealment = av1_fn_00373e48(decoder, 1);
    value = av1_fn_00373e48(decoder, 1);
    UNIT_CONTROL = (UNIT_CONTROL & ~(1U << SCALE_TYPE_SHIFT)) | (value << SCALE_TYPE_SHIFT);
    value = av1_fn_00373e48(decoder, 1);
    UNIT_CONTROL = (UNIT_CONTROL & ~(1U << INTRA_VLC_SHIFT)) | (value << INTRA_VLC_SHIFT);
    value = av1_fn_00373e48(decoder, 1);
    UNIT_CONTROL = (UNIT_CONTROL & ~(1U << ALTERNATE_SCAN_SHIFT)) | (value << ALTERNATE_SCAN_SHIFT);
    decoder->repeat_field = av1_fn_00373e48(decoder, 1);
    (void)av1_fn_00373e48(decoder, 1); /* chroma type */
    decoder->progressive = av1_fn_00373e48(decoder, 1);
    if (av1_fn_00373e48(decoder, 1) != 0) { /* the composite display fields, which are not used */
        (void)av1_fn_00373e48(decoder, 1);
        (void)av1_fn_00373e48(decoder, 3);
        (void)av1_fn_00373e48(decoder, 1);
        (void)av1_fn_00373e48(decoder, 7);
        (void)av1_fn_00373e48(decoder, 8);
    }
}
