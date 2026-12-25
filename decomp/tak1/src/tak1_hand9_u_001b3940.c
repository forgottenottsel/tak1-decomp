#include "ps2_types.h"
#include "ps2_vu0_mmi.h"


#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Vector times a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* Raises a point by a small height. */
static __inline__ void raise_point(ps2_u128 *point, f32 height) {
    ps2_u128 pos, lift;
    pos = *point;
    PS2_VU0J_QMTC2(lift, height);
    PS2_VU0J_VBC(add, y, x, lift, lift, pos);
    PS2_VU0J_VBCK_VF0(add, x, y, pos, lift);
    *point = pos;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

/* Camera line for an object: from just above it to a point 2.5 behind that, in the object's own space. */
void func_001B3940(s32 self) {
    s32 obj = S32AT(self, 0x10);

    QAT(self, 0x20) = QAT(obj, 0x40);
    raise_point(&QAT(self, 0x20), 0.75f);
    QAT(self, 0x30) = vec_make(0.0f, 0.0f, -2.5f);
    QAT(self, 0x30) = vec_add(rotate((const f32 *)PS2_PTR(obj + 0x50), QAT(self, 0x30)), QAT(self, 0x20));
}
