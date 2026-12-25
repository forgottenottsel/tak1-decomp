/* Built with -fno-regmove, as its neighbours 0x2ffb18 and 0x3118b0. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_000[0x80];
    ps2_u128 velocity;   /* 0x080 */
    u8 pad_090[0x230];
    ps2_u128 rotation;   /* 0x2c0: angles about x, y and z */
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

/* Angle of a body about the y axis, plus a turn. */
static __inline__ f32 turned_yaw(f32 turn, const Body *body) {
    ps2_u128 v;
    f32 yaw;
    PS2_VU0J_QMTC2(v, turn);
    PS2_VU0J_VBCK(add, y, x, v, v, body->rotation);
    PS2_VU0J_QMFC2(yaw, v);
    return yaw;
}

/* Makes a body move at a speed in a direction seen from its own. */
void func_00311910(Body *self, f32 turn, f32 speed) {
    f32 yaw = turned_yaw(turn, self);
    f32 x = vu0_sin(yaw) * speed;
    f32 z = vu0_cos(yaw) * speed;
    vec_set_x(&self->velocity, x);
    vec_set_z(&self->velocity, z);
}
