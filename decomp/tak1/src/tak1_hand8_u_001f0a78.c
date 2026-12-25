#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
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

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

/* Vector times a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_CROSS(r, a, b);
    return r;
}

/* Velocity of a body at a point: asked from its physics object, or its velocity plus spin x arm when it has none. */
void func_001F0A78(s32 self, s32 body, ps2_u128 point, ps2_u128 *out) {
    s32 physics = S32_AT(body, 0xb8);
    (void)self;
    if (physics != 0) {
        s32 vtable = S32_AT(physics, 0);
        *out = PS2_CALLFN(ps2_u128, (s32, ps2_u128), S32_AT(vtable, 0x4c))(physics + *(s16 *)PS2_PTR(vtable + 0x48), point);
    } else {
        ps2_u128 spin = rotate(MAT33_AT(body, 0x50), VEC_AT(body, 0x90));
        *out = vec_add(VEC_AT(body, 0x80), vec_cross(vec_sub(VEC_AT(body, 0x40), point), spin));
    }
}
