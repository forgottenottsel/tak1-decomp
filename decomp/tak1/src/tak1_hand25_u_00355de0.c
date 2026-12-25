#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_003561c8(f32 x, f32 a, f32 b);
extern f32 av1_fn_00356218(ps2_u128 v, f32 scale);

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

static __inline__ ps2_u128 mtx_point(const ps2_u128 *m, ps2_u128 p) {
    ps2_u128 out;
    PS2_VU0J_MATMUL_POINT_H(out, p, m[0], m[1], m[2], m[3]);
    return out;
}

/* Volume and pan of a sound at p, in the listener's space; 0 when it is out of range. */
s32 func_00355DE0(const ps2_u128 *m, ps2_u128 p, f32 *pan, f32 *volume, f32 width, f32 near, f32 far) {
    ps2_u128 local = mtx_point(m, p);
    f32 dist;
    s32 heard;
    PS2_FPU_MTC1(dist, vec_len(local));
    heard = dist <= far;
    if (heard) {
        *volume = av1_fn_003561c8(dist, near, far);
        *pan = av1_fn_00356218(local, width);
    } else {
        *volume = 0.0f;
        *pan = 0.0f;
    }
    return heard;
}
