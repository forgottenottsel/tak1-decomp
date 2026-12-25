#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00429d60[]; /* Colour */
extern s32 av1_fn_002a43c8(s32 file, s32 index);
extern s32 av1_fn_002b64b8(s32 def, s32 file, s32 a2, s32 a3, f32 delay, f32 x, f32 y, s32 a4, f32 z);

typedef struct {
    u8 rgba[4];
} Colour;

typedef struct {
    s32 id;          /* 0x00 */
    u8 pad_04[4];
    u16 flags;       /* 0x08 */
    u8 pad_0a[0x16];
    s32 callback;    /* 0x20 */
    s32 argument;    /* 0x24 */
} Effect;

#define EFFECT_CALLBACK 1

/* Every way to start an effect takes a tint; the ones with a file and an index have no use for it. */
static __inline__ Effect *start_effect(s32 def, s32 file, f32 delay, f32 x, f32 y, f32 z, Colour tint) {
    (void)tint;
    return (Effect *)PS2_PTR(av1_fn_002b64b8(def, file, 0, 0, delay, x, y, 0, z));
}

/* Starts an effect that reports to a callback. Returns its id, or 0. */
s32 func_002B4798(s32 file, s32 index, s32 callback, s32 argument, f32 delay) {
    Effect *effect = start_effect(av1_fn_002a43c8(file, index), file, delay, 0.0f, 0.0f, 0.0f,
                                  *(const Colour *)(const void *)av1_g_00429d60);
    if (effect == 0) {
        return 0;
    }
    effect->callback = callback;
    effect->argument = argument;
    effect->flags |= EFFECT_CALLBACK;
    return effect->id;
}
