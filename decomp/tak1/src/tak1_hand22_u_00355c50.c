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

/* a.x - b.x, for two values held in the x lane. */
static __inline__ ps2_u128 x_minus(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_VBC(sub, x, x, a, a, b);
    return a;
}

/* Scales speed by the difference of two projections on the unit direction from->to. */
f32 func_00355C50(ps2_u128 from, ps2_u128 m, ps2_u128 to, ps2_u128 n, f32 speed, f32 range) {
    ps2_u128 way = vec_normal(vec_sub(to, from));
    f32 p = as_float(x_minus(vec_dot(way, m), vec_dot(way, n)));
    if (range <= __builtin_fabsf(p)) return speed;
    return speed * (p / range + 1.0f);
}
