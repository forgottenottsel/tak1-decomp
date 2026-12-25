#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x10];
    s32 number;   /* 0x10 */
    u8 pad14[0x14];
    s32 ready;    /* 0x28: 1 when it can be shown */
    u8 pad2c[0x18];
    s32 plane[6]; /* 0x44 */
    s32 width;    /* 0x5c */
    s32 height;   /* 0x60 */
} Picture;

/* Where a picture begins in the stream. */
typedef struct {
    s32 at;
    s32 pad4;
    s64 time;
    u64 flags;
} Start;

typedef struct {
    u8 pad00[0x10];
    Start start[2]; /* 0x10 */
} Stream;

typedef struct {
    u8 pad000[0x80];
    s32 at;         /* 0x080 */
    s32 pad084;
    u64 kind;       /* 0x088 */
    u8 pad090[0x20];
    s32 two_fields; /* 0x0b0 */
    s32 plane[6];   /* 0x0b4 */
    s32 width;      /* 0x0cc */
    s32 height;     /* 0x0d0 */
    u8 pad0d4[0xa0];
    s32 order;      /* 0x174 */
    u8 pad178[0x6e0];
    s32 stream; /* 0x858 */
} Decoder;

extern void av1_fn_00375070(void *decoder, void *picture, void *at, void *time, void *flags);
extern s32 av1_fn_00374d38(void *decoder, void *picture); /* whether the size is one it can do */
extern void av1_fn_00375bd8(void *decoder, void *picture);
extern void av1_fn_00374dd8(void *decoder, void *picture);
extern void av1_fn_00375048(void *decoder);
extern u8 av1_g_003e98e8[]; /* kinds by the code in the stream */

/* Decodes a whole picture. */
void func_00375200(Decoder *decoder, Picture *picture) {
    av1_fn_00375070(decoder, picture, &((Stream *)PS2_PTR(decoder->stream))->start[0].at, &((Stream *)PS2_PTR(decoder->stream))->start[0].time, &((Stream *)PS2_PTR(decoder->stream))->start[0].flags);
    decoder->at = ((Stream *)PS2_PTR(decoder->stream))->start[0].at;
    decoder->kind = ((u32 *)(void *)av1_g_003e98e8)[(s32)(((Stream *)PS2_PTR(decoder->stream))->start[0].flags >> 5) & 15];
    decoder->width = picture->width;
    decoder->height = picture->height;
    decoder->plane[0] = picture->plane[0];
    decoder->plane[1] = picture->plane[1];
    decoder->plane[2] = picture->plane[2];
    decoder->plane[3] = picture->plane[3];
    decoder->plane[4] = picture->plane[4];
    decoder->plane[5] = picture->plane[5];
    if (av1_fn_00374d38(decoder, picture) == 0) return;
    if (picture->ready != 1) return;
    if (decoder->two_fields) av1_fn_00375bd8(decoder, picture);
    else av1_fn_00374dd8(decoder, picture);
    av1_fn_00375048(decoder);
}
