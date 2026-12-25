#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    f32 sq;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(one, one, acc, d);
    PS2_VU0J_QMFC2(sq, one);
    PS2_FPU_SQRT_S(sq, sq);
    PS2_FPU_MFC1(bits, sq);
    return bits;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ ps2_u128 vec_normal(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return vec_scale(v, 1.0f / len);
}

static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}

typedef struct Row_26f0f0 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Row_26f0f0;

typedef struct Matrix_26f0f0 {
    Row_26f0f0 row[4];
} Matrix_26f0f0;

/* Stores x, y and z of a vector in a matrix row. */
static __inline__ void row_store(Matrix_26f0f0 *m, s32 i, ps2_u128 v) {
    PS2_MMI_SW_W0(&m->row[i].x, v);
    PS2_MMI_PROT3W_W1_NV(m->row[i].y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(m->row[i].z, v);
}

/* Orthonormal basis from a unit axis and an up vector: rows right, axis, up. */
void func_0026F0F0(ps2_u128 axis, ps2_u128 up, Matrix_26f0f0 *m) {
    ps2_u128 right = vec_normal(vec_cross(axis, up));
    up = vec_cross(right, axis);
    row_store(m, 1, axis);
    row_store(m, 0, right);
    row_store(m, 2, up);
}
