#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
/* A number of the game's own class: an f32 in the low lane of a quadword. */
typedef struct { ps2_u128 q; } Number;
static __inline__ f32 value(Number n) { f32 f; PS2_MMI_W0_F(f, n.q); return f; }
static __inline__ f32 inverse(f32 f) { return 1.0f / f; }
static __inline__ Number vec_length(ps2_u128 v) {
    PS2_VU0J_ACC(acc);
    ps2_u128 one;
    ps2_u128 squares;
    ps2_u128 sum;
    f32 length;
    Number n;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1_Q(n.q, length);
    return n;
}
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 s) {
    ps2_u128 k;
    ps2_u128 r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    ps2_u128 r;
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}
static __inline__ ps2_u128 vec_unit(ps2_u128 v) { return vec_scaled(v, inverse(value(vec_length(v)))); }
static __inline__ void matrix_set(Matrix3 *out, ps2_u128 side, ps2_u128 up, ps2_u128 front) {
    f32 side_z = lane_z(side);
    f32 up_z = lane_z(up);
    f32 front_z = lane_z(front);
    f32 side_y = lane_y(side);
    f32 up_y = lane_y(up);
    f32 front_y = lane_y(front);
    PS2_MMI_SW_W0(&out->m[0], side);
    out->m[1] = side_y;
    out->m[2] = side_z;
    PS2_MMI_SW_W0(&out->m[3], up);
    out->m[4] = up_y;
    out->m[5] = up_z;
    PS2_MMI_SW_W0(&out->m[6], front);
    out->m[7] = front_y;
    out->m[8] = front_z;
}

/* The rotation whose third row looks along `front` and whose second is as close to `up` as possible. */
void func_002274E0(Matrix3 *out, ps2_u128 front, ps2_u128 up) {
    ps2_u128 side = vec_cross(up, front);
    ps2_u128 top = vec_cross(front, side);
    matrix_set(out, vec_unit(side), vec_unit(top), vec_unit(front));
}
