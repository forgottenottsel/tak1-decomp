#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 a; s32 b; s32 c; s32 vtable; s32 first; f32 rate; f32 depth; f32 time; f32 scale_x; f32 scale_y; f32 fade; u8 pad2c[4];
    ps2_u128 offset; u8 pad40[0x10]; ps2_u128 speed; u8 pad60[0x10]; s32 count; u8 pad74[0x2c]; u8 active; u8 paused; u8 pada2[2]; s32 owner;
} Effect;

extern f32 av1_gp_00428184;
extern f32 av1_gp_00428188;
extern u8 av1_g_0040dfe0[];

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
/* The twelve particles have a constructor with nothing in it. */
static __inline__ void particles_init(void) {
    s32 n = 11;
    do {
        n--;
    } while (n != -1);
}

s32 func_00224250(Effect *self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->vtable = PS2_ADDR(av1_g_0040dfe0);
    particles_init();
    self->rate = av1_gp_00428188;
    self->depth = av1_gp_00428184;
    self->active = 0;
    self->paused = 0;
    self->time = 0.0f;
    self->scale_x = 1.0f;
    self->scale_y = 2.0f;
    self->fade = 0.5f;
    self->offset = vec_make(0.0f, 0.0f, -av1_gp_00428184);
    self->speed = vec_make(0.0f, 0.0f, 0.0f);
    self->first = 0;
    self->count = 0;
    self->owner = 0;
    return PS2_ADDR(self);
}
