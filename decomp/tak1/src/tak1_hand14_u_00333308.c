#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 m[4][4];
} Matrix;

extern f32 av1_fn_0037ccc8(f32 x);        /* asin */
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */

static __inline__ s32 absolute(s32 value) {
    s32 result;

    PS2_MMI_PABSW_S32(result, value);
    return result;
}

static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) {
    ps2_u128 q;

    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Takes the angles about the three axes out of a rotation matrix. Returns 0 when the middle one is too near
 * 90 degrees. The test means to use the absolute value, but takes it of the result of the comparison, so -90 passes. */
s32 func_00333308(const Matrix *matrix, ps2_u128 *angles) {
    f32 x;
    f32 y;

    if (absolute(matrix->m[2][1] > 0.99f)) return 0;
    x = av1_fn_0037ccc8(-matrix->m[2][1]);
    y = av1_fn_0037cdc8(matrix->m[2][0], matrix->m[2][2]);
    PS2_SQ(angles, vec_pack(x, y, av1_fn_0037cdc8(matrix->m[0][1], matrix->m[1][1])));
    return 1;
}
