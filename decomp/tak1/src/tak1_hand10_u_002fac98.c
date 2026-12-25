#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002fae10(void *self, void *velocity, void *spin);

typedef struct { f32 x, y, z; } Vec3;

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

/* a x b */
static __inline__ ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_T(acc, a, b);
    PS2_VU0J_OPMSUB_T(a, b, a, acc);
    return a;
}

static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

typedef struct {
    u8 pad000[0x50];
    Vec3 axes[3];       /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity;  /* 0x080: of the origin, in the world */
    ps2_u128 spin;      /* 0x090: in the world */
    u8 pad0a0[0x1b0];
    ps2_u128 centre;    /* 0x250: centre of mass, in body space */
    Vec3 inertia_axes[3]; /* 0x260 */
    u8 pad284[0x4c];
    ps2_u128 centre_velocity; /* 0x2d0 */
    ps2_u128 local_spin;      /* 0x2e0 */
} Body;

/* Advances the body's motion and turns the result into the velocity of its origin. */
void func_002FAC98(Body *self) {
    if (av1_fn_002fae10(self, &self->centre_velocity, &self->local_spin)) {
        self->spin = rotate(self->inertia_axes, self->local_spin);
        self->velocity = sub(self->centre_velocity, rotate(self->axes, cross(self->spin, self->centre)));
    }
}
