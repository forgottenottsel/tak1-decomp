#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0x50]; Vec3 axes[3]; u8 pad74[0x1c]; ps2_u128 spin; u8 pada0[0x470]; ps2_u128 center;
    u8 pad520[0x30]; ps2_u128 velocity;
} Body;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
/* v times the 3x3 matrix whose rows are m[0..2]. */
static __inline__ ps2_u128 rotate(const Vec3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * m[0].x + y * m[1].x + z * m[2].x, x * m[0].y + y * m[1].y + z * m[2].y,
                  x * m[0].z + y * m[1].z + z * m[2].z);
}

/* Velocity of a point on a spinning body. */
ps2_u128 func_0020F6A8(Body *self, ps2_u128 point) {
    ps2_u128 spin = rotate(self->axes, self->spin);
    ps2_u128 arm;
    ps2_u128 turn;
    ps2_u128 r;

    PS2_VU0J_V3(sub, xyzw, arm, self->center, point);
    PS2_VU0J_CROSS(turn, arm, spin);
    PS2_VU0J_V3(add, xyzw, r, self->velocity, turn);
    return r;
}
