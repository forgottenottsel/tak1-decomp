#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010cbc8(void *self);
extern void av1_fn_0010b388(void *self);
extern s32 av1_fn_0010b550(void *self);
extern s32 av1_fn_0010c550(void *self);
extern s32 av1_fn_0010c618(void *self);
extern s32 av1_fn_0010b390(void *self, s32 token, s32 low, s32 high);
/* Starts an effect at a position. */
extern void av1_fn_002a2f48(const void *name, void *position, s32 angles, s32 a3, s32 a4, f32 delay, f32 red, s32 a7, f32 green, f32 blue, s32 a10, s32 a11, s32 a12);
extern s32 av1_g_00421f38;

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

typedef struct {
    u8 pad_000[0x24c];
    s32 first;
    u8 pad_250[4];
    s32 count;
} Players;

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;
} Actor;

/* The first player, if there is one. */
static __inline__ const Actor *first_player(const Players *players) {
    return (const Actor *)PS2_PTR(players->count ? players->first : 0);
}

/* Handles every event that is due by the given time; false when one of them fails. */
s32 func_0010A7B8(Animator *self, f32 time) {
    while (self->next_time <= time) {
        if (!av1_fn_0010cbc8(self)) return 0;
        switch (self->event) {
        case 6:
            if (!av1_fn_0010c550(self)) return 0;
            break;
        case 7:
            self->position = first_player((const Players *)PS2_PTR(av1_g_00421f38))->position;
            break;
        case 8:
            if (!av1_fn_0010c618(self)) return 0;
            break;
        case 9:
            if (!av1_fn_0010b390(self, 27, -1, -1)) return 0;
            av1_fn_002a2f48(self->effect_name, &self->position, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
            break;
        default:
            av1_fn_0010b388(self);
            return 0;
        }
        if (!av1_fn_0010b550(self)) return 0;
    }
    return 1;
}
