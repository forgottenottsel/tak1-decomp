#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x8c];
    f32 value; /* 0x8c */
} Source;

typedef struct {
    u8 pad_000[0xa4];
    s32 source;  /* 0xa4 */
    u8 pad_0a8[0x1d8];
    s8 flag;     /* 0x280 */
    u8 pad_281[0xbf];
    f32 target;  /* 0x340 */
    f32 rate;    /* 0x344 */
} Fader;

/* Starts a linear change of the source's value to target over the given time. */
void func_0032A6A8(Fader *self, s32 flag, f32 target, f32 time) {
    const Source *source = (const Source *)PS2_PTR(self->source);

    if (source->value != target) {
        self->target = target;
        self->rate = (target - source->value) / time;
        self->flag = (s8)flag;
    }
}
