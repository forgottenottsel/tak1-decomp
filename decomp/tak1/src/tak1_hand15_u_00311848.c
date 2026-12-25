#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_000[0x80];
    ps2_u128 velocity;   /* 0x080 */
    u8 pad_090[0x230];
    ps2_u128 rotation;   /* 0x2c0: angles about x, y and z */
} Body;

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}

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

/* Makes a body move backwards at a speed. */
void func_00311848(Body *self, f32 speed) {
    f32 yaw = vec_y(self->rotation);
    f32 x = -vu0_sin(yaw) * speed;
    f32 z = -vu0_cos(yaw) * speed;
    vec_set_x(&self->velocity, x);
    vec_set_z(&self->velocity, z);
}
