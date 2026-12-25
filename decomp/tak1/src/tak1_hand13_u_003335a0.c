#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 m[3][3];
} Rotation;

typedef struct {
    f32 m[4][4];
} Matrix;

extern s32 av1_fn_003322e8(void *rotation, void *a1, void *a3, void *t0, void *t1, void *t2, void *t3, void *a8);

static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) {
    ps2_u128 q;

    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Splits a matrix in its position and what the function for the rotation part makes of the rest. */
s32 func_003335A0(const Matrix *matrix, void *a1, ps2_u128 *position, void *a3, void *t0, void *t1, void *t2, void *t3, void *a8) {
    Rotation rotation;

    rotation.m[0][0] = matrix->m[0][0];
    rotation.m[0][1] = matrix->m[0][1];
    rotation.m[0][2] = matrix->m[0][2];
    rotation.m[1][0] = matrix->m[1][0];
    rotation.m[1][1] = matrix->m[1][1];
    rotation.m[1][2] = matrix->m[1][2];
    rotation.m[2][0] = matrix->m[2][0];
    rotation.m[2][1] = matrix->m[2][1];
    rotation.m[2][2] = matrix->m[2][2];
    PS2_SQ(position, vec_pack(matrix->m[3][0], matrix->m[3][1], matrix->m[3][2]));
    return av1_fn_003322e8(&rotation, a1, a3, t0, t1, t2, t3, a8);
}
