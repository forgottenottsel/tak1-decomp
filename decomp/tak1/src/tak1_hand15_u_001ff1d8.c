#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cef0(f32 x);

typedef struct {
    u8 pad_00[0x58];
    f32 frame_time;      /* 0x58 */
} Clock;

typedef struct {
    u8 pad_000[0x9c];
    s32 clock;           /* 0x09c: Clock */
    u8 pad_0a0[0x8c];
    f32 speed;           /* 0x12c */
    u8 pad_130[4];
    f32 radius;          /* 0x134 */
    f32 angle;           /* 0x138 */
    u8 pad_13c[0x20];
    f32 step;            /* 0x15c */
    ps2_u128 offset;     /* 0x160 */
    u8 pad_170[0x18];
    f32 damping;         /* 0x188 */
    f32 decay;           /* 0x18c */
} Swing;

#define CLOCK(swing) ((const Clock *)PS2_PTR((swing)->clock))

static __inline__ f32 vu0_sin(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, angle);
    return r;
}

static __inline__ f32 vu0_cos(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0xb0, angle);
    return r;
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Prepares the values of a swing for this frame. */
void func_001FF1D8(Swing *self) {
    self->step = CLOCK(self)->frame_time * self->speed;
    self->offset = vec_make(0.0f, self->radius * vu0_sin(self->angle), self->radius * vu0_cos(self->angle));
    self->decay = av1_fn_0037cef0(-self->damping * CLOCK(self)->frame_time);
}
