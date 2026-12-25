#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b550(void *self);
extern s32 av1_fn_0010b390(void *self, s32 token, s32 low, s32 high);
extern void av1_fn_0010c7a8(void *self);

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

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 q; PS2_MMI_ZERO_NV(q); return q; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Reads the animation's options and puts it at the origin, at full size. */
s32 func_00108B18(Animator *self) {
    if (!av1_fn_0010b390(self, 35, -1, -1)) return 0;
    self->flags |= self->option;
    if (self->flags & 0x1000) return 0;
    av1_fn_0010c7a8(self);
    if (!av1_fn_0010b390(self, 33, -1, -1)) return 0;
    if (self->option == 1) self->flags |= 4;
    self->scale = vec_make(1.0f, 1.0f, 1.0f);
    self->position = vec_zero();
    self->rotation = vec_zero();
    return av1_fn_0010b550(self);
}
