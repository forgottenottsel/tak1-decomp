#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00358950(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0035a6e0(void *self, f32 f12, f32 f13);
extern s32 av1_fn_0035a888(f32 v);
extern s32 av1_fn_0035b178(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern s32 av1_fn_0035b7a8(void);
extern void av1_fn_0035e5d0(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0035e6b0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern s32 av1_fn_0035ebd0(s32 a0, s32 a1);
extern s32 av1_fn_0035fd48(s32 a0, s32 a1);
extern s32 av1_fn_00357d80(s32 a0);
extern s32 av1_fn_0035a5c0(void *self, f32 f12);

/* A sound stream: one or two channels played from the streaming buffers. */
typedef struct {
    s32 file;         /* 0x00 */
    s32 base;         /* 0x04 */
    s32 channels;     /* 0x08 */
    s32 size;         /* 0x0c */
    s32 rate;         /* 0x10 */
    u8 pad_14[8];
    s32 source;       /* 0x1c */
    s32 voice;        /* 0x20 */
    u8 pad_24[4];
    s32 buffers[3];   /* 0x28 */
    s32 second;       /* 0x34 */
    u8 pad_38[0x24];
    u8 looping;       /* 0x5c */
    u8 started;       /* 0x5d */
    u8 pending;       /* 0x5e */
    u8 pad_5f;
    f32 volume;       /* 0x60 */
    f32 pan;          /* 0x64 */
    f32 pitch;        /* 0x68 */
} Stream_35a2a0;

/* Starts the stream's voices the first time; afterwards refills its buffers when a refill is pending. */
s32 func_0035A2A0(Stream_35a2a0 *self) {
    s32 level;
    s32 once;
    s32 i;

    if (!self->started) {
        level = av1_fn_0035a888(self->volume);
        once = !self->looping;
        if (self->channels >= 2)
            av1_fn_0035b178(self->source, self->voice, self->buffers[0], level, 0, self->size, once, 0, 0);
        else
            av1_fn_0035b178(self->source, self->voice, self->buffers[0], level, level, self->size, once, 0, 0);
        av1_fn_0035e5d0(self->voice, 0, self->base);
        if (self->channels >= 2)
            av1_fn_0035e6b0(av1_fn_0035b7a8(), self->voice, self->buffers[1], 1, 0, level, self->second);
        if (self->looping)
            av1_fn_0035fd48(self->voice, 0x10);
        av1_fn_0035ebd0(self->voice, self->rate);
        av1_fn_0035a6e0(self, self->pan, self->pitch);
        av1_fn_00357d80(1);
        self->started = 1;
        return 1;
    }
    if (self->pending) {
        for (i = 0; i < self->channels; i++)
            av1_fn_00358950(self->file, self->buffers[i], self->size);
        av1_fn_0035a5c0(self, self->volume);
        av1_fn_00357d80(1);
        self->pending = 0;
    }
    return 1;
}
