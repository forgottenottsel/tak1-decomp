#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 a; s32 b; s32 c; s32 vtable; s32 d; s32 e; u8 pad18[8]; ps2_u128 position; f32 yaw_limit; f32 yaw_step; f32 pitch; f32 view;
    f32 time; s32 target; u8 pad48[8]; ps2_u128 front;
} Camera;

extern f32 av1_g_0042b860;
extern u8 av1_g_0040de88[];

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

s32 func_00228ED0(Camera *self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->vtable = PS2_ADDR(av1_g_0040de88);
    self->d = 0;
    self->e = 0;
    self->position = vec_zero();
    self->yaw_limit = av1_g_0042b860 * 180.0f;
    self->yaw_step = av1_g_0042b860 * 20.0f;
    self->pitch = av1_g_0042b860 * -10.0f;
    self->view = av1_g_0042b860 * 80.0f;
    self->time = 0.0f;
    self->target = -1;
    self->front = vec_make(0.0f, 0.0f, 1.0f);
    return PS2_ADDR(self);
}
