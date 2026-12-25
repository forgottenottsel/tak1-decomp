#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))
#define MAT33_AT(p, o) ((const f32 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Vector times a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* Sine and cosine through the VU0 micro programs. */
static __inline__ f32 vu0_sin(f32 angle) {
    f32 f;
    PS2_VU0J_MICRO1_V(f, 0x88, angle);
    return f;
}

static __inline__ f32 vu0_cos(f32 angle) {
    f32 f;
    PS2_VU0J_MICRO1_V(f, 0xb0, angle);
    return f;
}

/* Sets the velocity to the given speed: along the body's facing once it is falling, else along its heading. */
void func_00311710(s32 self, f32 speed) {
    if (*(u8 *)PS2_PTR(self + 0x568) && vec_y(VEC_AT(self, 0x80)) <= 0.0f) {
        VEC_AT(self, 0x80) = rotate(MAT33_AT(self, 0x50), vec_make(0.0f, 0.0f, speed));
    } else {
        ps2_u128 velocity = VEC_AT(self, 0x80);
        f32 heading = vec_y(VEC_AT(self, 0x2c0));
        f32 s = vu0_sin(heading);
        f32 c = vu0_cos(heading);
        f32 x = s * speed;
        f32 z = c * speed;
        PS2_VU0J_SETI_K(x, velocity, x);
        VEC_AT(self, 0x80) = velocity;
        PS2_VU0J_SETI_K(z, velocity, z);
        VEC_AT(self, 0x80) = velocity;
    }
}
