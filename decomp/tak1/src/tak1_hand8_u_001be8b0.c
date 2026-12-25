#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 ctx);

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

/* Script function: pops a local position (z first) and stores it in world space, using the object's matrix and position. */
void func_001BE8B0(s32 self, s32 ctx) {
    ps2_u128 local;

    PS2_VU0J_SETI_K(z, VEC_AT(self, 0x240), av1_fn_002be0f8(S32_AT(self, 0xa4), ctx));
    PS2_VU0J_SETI_K(y, VEC_AT(self, 0x240), av1_fn_002be0f8(S32_AT(self, 0xa4), ctx));
    PS2_VU0J_SETI_K(x, VEC_AT(self, 0x240), av1_fn_002be0f8(S32_AT(self, 0xa4), ctx));
    local = VEC_AT(self, 0x240);
    VEC_AT(self, 0x240) = vec_add(rotate(MAT33_AT(self, 0x50), local), VEC_AT(self, 0x40));
}
