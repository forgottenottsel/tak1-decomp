/* Built with -fno-regmove, as its neighbours 0x2ffb18 and 0x311910. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x80];
    ps2_u128 velocity;   /* 0x80 */
} Body;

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

static __inline__ void vec_set_x(ps2_u128 *v, f32 x) {
    PS2_VU0J_SETI_K(x, *v, x);
}

static __inline__ void vec_set_z(ps2_u128 *v, f32 z) {
    PS2_VU0J_SETI_K(z, *v, z);
}

/* Makes a body move at a speed in a direction. */
void func_003118B0(Body *self, f32 angle, f32 speed) {
    f32 x = vu0_sin(angle) * speed;
    f32 z = vu0_cos(angle) * speed;
    vec_set_x(&self->velocity, x);
    vec_set_z(&self->velocity, z);
}
