#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a class's table of functions: what to add to the object, and the function. */
typedef struct {
    s16 offset;
    s16 pad2;
    u32 call;
} Method;

typedef struct {
    u8 pad00[0x20];
    s32 methods; /* 0x20 */
} Output;

typedef struct {
    s32 output;  /* 0x00 */
    s32 pad04;
    s32 channels;    /* 0x08 */
    u8 pad0c[0x1c];
    s32 voice[2];    /* 0x28: left and right */
    u8 pad30[0x30];
    f32 volume;      /* 0x60 */
} Sound;

#define SPEAKERS 5
enum { MONO = 0, SWAPPED = 2 };

extern s32 av1_fn_0035a888(f32 volume); /* as the sound unit wants it */
extern void av1_fn_003589d8(void *output, s32 voice, s32 left, s32 right, s32 now);

/* Sets the volume of a sound. */
s32 func_0035A5C0(Sound *sound, f32 volume) {
    s32 level;

    sound->volume = volume;
    level = av1_fn_0035a888(volume);
    if (sound->channels == 1) {
        av1_fn_003589d8((Output *)PS2_PTR(sound->output), sound->voice[0], level, level, 1);
    } else {
        switch (PS2_CALLFN(s32, (void *), ((Method *)PS2_PTR(((Output *)PS2_PTR(sound->output))->methods))[SPEAKERS].call)((u8 *)PS2_PTR(sound->output) + ((Method *)PS2_PTR(((Output *)PS2_PTR(sound->output))->methods))[SPEAKERS].offset)) {
        case MONO:
            av1_fn_003589d8((Output *)PS2_PTR(sound->output), sound->voice[0], level >> 1, level >> 1, 1);
            av1_fn_003589d8((Output *)PS2_PTR(sound->output), sound->voice[1], level >> 1, level >> 1, 1);
            break;
        case SWAPPED:
            av1_fn_003589d8((Output *)PS2_PTR(sound->output), sound->voice[0], 0, level, 1);
            av1_fn_003589d8((Output *)PS2_PTR(sound->output), sound->voice[1], level, 0, 1);
            break;
        default:
            av1_fn_003589d8((Output *)PS2_PTR(sound->output), sound->voice[0], level, 0, 1);
            av1_fn_003589d8((Output *)PS2_PTR(sound->output), sound->voice[1], 0, level, 1);
            break;
        }
    }
    return 1;
}
