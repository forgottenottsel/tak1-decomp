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

typedef union {
    u64 all;
    u32 word[2];
} Kind;

typedef struct {
    u8 pad000[0x80];
    s32 at;         /* 0x080 */
    s32 pad084;
    Kind kind;      /* 0x088 */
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

#define BOTTOM_FIRST 2
#define FIELD_FLAG 0x40

/* Decodes a picture made of two fields, each kept in a picture of its own. */
void func_00375310(Decoder *decoder, Picture *first, Picture *second) {
    Picture *top;
    Picture *bottom;
    s32 flag = 0;

    if (decoder->order == BOTTOM_FIRST) {
        top = first;
        bottom = second;
        flag = FIELD_FLAG;
    } else {
        top = second;
        bottom = first;
    }
    av1_fn_00375070(decoder, top, &((Stream *)PS2_PTR(decoder->stream))->start[0].at, &((Stream *)PS2_PTR(decoder->stream))->start[0].time, &((Stream *)PS2_PTR(decoder->stream))->start[0].flags);
    decoder->at = ((Stream *)PS2_PTR(decoder->stream))->start[0].at;
    decoder->kind.all = 1;
    av1_fn_00375070(decoder, bottom, &((Stream *)PS2_PTR(decoder->stream))->start[1].at, &((Stream *)PS2_PTR(decoder->stream))->start[1].time, &((Stream *)PS2_PTR(decoder->stream))->start[1].flags);
    decoder->at = ((Stream *)PS2_PTR(decoder->stream))->start[1].at;
    decoder->kind.all = 1;
    ((Stream *)PS2_PTR(decoder->stream))->start[0].flags |= flag;
    ((Stream *)PS2_PTR(decoder->stream))->start[1].flags |= flag;
    decoder->width = top->width;
    decoder->height = top->height;
    decoder->plane[0] = top->plane[0];
    decoder->plane[1] = bottom->plane[1];
    decoder->plane[3] = top->plane[3];
    decoder->plane[4] = bottom->plane[4];
    if (av1_fn_00374d38(decoder, first) == 0) return;
    if (first->ready != 1 || second->ready != 1) return;
    first->number *= 2;
    if (decoder->two_fields) av1_fn_00375bd8(decoder, first);
    else av1_fn_00374dd8(decoder, first);
    first->number >>= 1;
    av1_fn_00375048(decoder);
}
