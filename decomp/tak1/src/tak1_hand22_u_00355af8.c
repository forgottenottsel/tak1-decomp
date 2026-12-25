#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

/* a . b, in the x lane. */
static __inline__ ps2_u128 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 d;
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(r, one, acc, d);
    return r;
}

static __inline__ f32 as_float(ps2_u128 x) {
    f32 f;
    PS2_VU0J_QMFC2(f, x);
    return f;
}

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    s32 bits;
    PS2_FPU_MFC1(bits, __builtin_sqrtf(as_float(vec_dot(v, v))));
    return bits;
}

static __inline__ ps2_u128 vec_normal(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return vec_scale(v, 1.0f / len);
}

/* Scales speed by how the unit direction b->a lines up with n, inside range. */
f32 func_00355AF8(ps2_u128 a, ps2_u128 b, ps2_u128 n, f32 speed, f32 range) {
    f32 p = as_float(vec_dot(vec_normal(vec_sub(a, b)), n));
    if (range <= __builtin_fabsf(p)) return speed;
    return speed * (range + p) / range;
}
