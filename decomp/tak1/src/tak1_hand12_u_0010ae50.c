#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010cbc8(void *self);
extern void av1_fn_0010b388(void *self);
extern s32 av1_fn_0010b550(void *self);
extern s32 av1_fn_0010c350(void *self);
extern s32 av1_fn_0010c6e0(void *self);
extern void av1_fn_0010bbd0(void *self, f32 time);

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

/* Handles every event that is due by the given time; false when one of them fails. */
s32 func_0010AE50(Animator *self, f32 time) {
    while (self->next_time <= time) {
        if (!av1_fn_0010cbc8(self)) return 0;
        switch (self->event) {
        case 13:
            if (!av1_fn_0010c6e0(self)) return 0;
            break;
        case 5:
            if (!av1_fn_0010c350(self)) return 0;
            break;
        default:
            av1_fn_0010b388(self);
            return 0;
        }
        if (!av1_fn_0010b550(self)) return 0;
    }
    av1_fn_0010bbd0(self, time);
    return 1;
}
