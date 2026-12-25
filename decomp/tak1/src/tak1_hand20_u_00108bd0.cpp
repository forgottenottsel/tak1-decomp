#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

extern s32 av1_fn_0010b550(void *self);
extern void av1_fn_0020c658(void *wave, s32 kind, f32 frequency, f32 amplitude);
extern void av1_fn_002753a0(s32 columns, s32 rows, s32 a2, f32 height);
extern s32 av1_fn_00275d00(s32 kind, f32 size, f32 height, f32 length, s32 field_28, f32 x, f32 y, f32 z, s32 field_30, s32 group, s32 wave);

/* Plays a list of timed events on an actor. */
typedef struct {
    u8 pad_000[0x3c];
    s32 first_wave, second_wave;
    u8 pad_044[0xc];
    ps2_u128 position;
    ps2_u128 rotation;
    ps2_u128 scale;
    u8 pad_080[0x60];
    f32 next_time;
    s32 flags;
    u8 pad_0e8[0x6c];
    s32 option;
    u8 pad_158[4];
    char effect_name[0x64];
    s32 event;
} Animator;

#define SINE 5

struct Wave {
    f32 amplitude, frequency, phase;
    s32 samples;
    s32 count;

    Wave(f32 frequency_, f32 amplitude_) {
        samples = 0;
        av1_fn_0020c658(this, SINE, frequency_, amplitude_);
    }
};

/* Sets up the water with two waves. */
s32 func_00108BD0(Animator *self) {
    self->first_wave = PS2_ADDR(PS2_NEW Wave(0.6667f, 0.1f));
    self->second_wave = PS2_ADDR(PS2_NEW Wave(2.0f, 0.1f));
    av1_fn_002753a0(20, 15, 0, 0.0f);
    av1_fn_00275d00(0, 0.5f, 0.5f, 0.5f, 0, 0.0f, 0.0f, 0.0f, 1, 0, self->first_wave);
    av1_fn_00275d00(1, 0.5f, 0.5f, 0.5f, 0, 0.0f, 0.0f, 0.0f, 1, 0, self->second_wave);
    return av1_fn_0010b550(self);
}

}
