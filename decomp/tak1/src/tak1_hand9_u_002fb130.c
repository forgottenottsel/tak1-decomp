#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad_000[0x50];
    Vec3 axes[3];        /* 0x050 */
    u8 pad_074[0xc];
    ps2_u128 velocity;   /* 0x080 */
    ps2_u128 spin;       /* 0x090 */
    u8 pad_0a0[0x1b0];
    ps2_u128 center;     /* 0x250: centre of mass */
    Vec3 mass_axes[3];   /* 0x260 */
    u8 pad_284[0x4c];
    ps2_u128 mass_velocity; /* 0x2d0 */
    ps2_u128 mass_spin;     /* 0x2e0 */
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

static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_T(acc, a, b);
    PS2_VU0J_OPMSUB_T(a, b, a, acc);
    return a;
}

/* Set the motion of the centre of mass and derive the motion of the body's origin from it. */
void func_002FB130(Body *self, ps2_u128 velocity, ps2_u128 spin) {
    self->mass_velocity = velocity;
    self->mass_spin = spin;
    self->spin = rotate(self->mass_axes, spin);
    self->velocity = sub(velocity, rotate(self->axes, cross(self->spin, self->center)));
}
