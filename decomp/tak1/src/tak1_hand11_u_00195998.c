#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b01c; /* 9.81 */
extern ps2_u128 av1_g_0042ce80;     /* up */
extern s32 av1_fn_002f8cb8(s32 self);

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

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 f) {
    ps2_u128 s;
    ps2_u128 r;
    PS2_VU0J_QMTC2(s, f);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, s);
    return r;
}

/* Vector times the transpose of a 3x3 matrix (world to local). */
static __inline__ ps2_u128 unrotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[1] + z * m[2], x * m[3] + y * m[4] + z * m[5], x * m[6] + y * m[7] + z * m[8]);
}

/* After the base class's update, adds the pull of gravity on the body's mass, turned into the joint's space, to its force. */
void func_00195998(s32 self) {
    av1_fn_002f8cb8(self);
    VEC_AT(self, 0x3d0) = vec_add(VEC_AT(self, 0x3d0),
                                  unrotate(MAT33_AT(self, 0x260),
                                         unrotate(MAT33_AT(self, 0x50), vec_scale(av1_g_0042ce80, F32_AT(self, 0x200) * av1_g_0042b01c))));
}
