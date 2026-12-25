#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 thread, s32 index);

typedef struct {
    u8 pad_000[0x80];
    ps2_u128 velocity;   /* 0x080 */
    u8 pad_090[0x14];
    s32 thread;          /* 0x0a4 */
    u8 pad_0a8[0x2dc];
    f32 heading;         /* 0x384 */
} Actor;

typedef struct {
    s32 actor;           /* 0x00: Actor */
} State;

#define ACTOR(state) ((Actor *)PS2_PTR((state)->actor))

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

/* Makes the actor move where it is heading, at the speed that the script gives. */
void func_001EE160(const State *self) {
    f32 speed = av1_fn_002be0f8(ACTOR(self)->thread, 0);
    vec_set_z(&ACTOR(self)->velocity, speed * vu0_cos(ACTOR(self)->heading));
    vec_set_x(&ACTOR(self)->velocity, speed * vu0_sin(ACTOR(self)->heading));
}
