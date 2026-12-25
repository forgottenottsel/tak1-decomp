#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 v; } Vec;

/* seconds since the last frame */
extern f32 av1_g_0043f9bc[];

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
    f32 len = as_float(vec_dot(v, v));
    s32 bits;
    PS2_FPU_SQRT_S(len, len);
    PS2_FPU_MFC1(bits, len);
    return bits;
}

static __inline__ f32 vec_length(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return len;
}

static __inline__ Vec vec_of(ps2_u128 v) { Vec r; r.v = v; return r; }
static __inline__ Vec vec_between(Vec a, Vec b) { Vec r; PS2_VU0J_V3(sub, xyzw, r.v, a.v, b.v); return r; }
static __inline__ void scale(Vec *v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v->v, v->v, k);
}
static __inline__ Vec normalized(Vec v) { scale(&v, 1.0f / vec_length(v.v)); return v; }

/* Moves a point toward another, by `speed` at most. Returns whether there is still some way to go. */
s32 func_00206288(Vec *at, ps2_u128 goal, f32 speed) {
    f32 step = av1_g_0043f9bc[0] * speed;
    Vec way = vec_between(*at, vec_of(goal));
    if (step < vec_length(way.v)) {
        way = normalized(way);
        scale(&way, step);
        *at = vec_between(*at, way);
        return 1;
    }
    at->v = goal;
    return 0;
}
