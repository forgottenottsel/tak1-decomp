#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern f32 av1_fn_003991d8(const f32 *m); /* determinant of a 4x4 matrix */

static __inline__ f32 det2(f32 a, f32 b, f32 c, f32 d) { return a * d - c * b; }
static __inline__ f32 det3(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i) {
    return a * det2(e, f, h, i) - b * det2(d, f, g, i) + c * det2(d, e, g, h);
}

typedef f32 Row[4];

/* Inverse of a 4x4 matrix: the transposed cofactors divided by the determinant.
 * Returns 0 and leaves out alone when the matrix has no inverse. */
s32 func_003992D0(f32 *out, const f32 *m) {
    f32 determinant = av1_fn_003991d8(m);
    f32 scale;
    Row *rows = (Row *)out;
    u32 row;
    u32 column;

    if (determinant == 0.0f) {
        return 0;
    }
    scale = 1.0f / determinant;
    out[0] = det3(m[5], m[6], m[7], m[9], m[10], m[11], m[13], m[14], m[15]);
    out[4] = -det3(m[4], m[6], m[7], m[8], m[10], m[11], m[12], m[14], m[15]);
    out[8] = det3(m[4], m[5], m[7], m[8], m[9], m[11], m[12], m[13], m[15]);
    out[12] = -det3(m[4], m[5], m[6], m[8], m[9], m[10], m[12], m[13], m[14]);
    out[1] = -det3(m[1], m[2], m[3], m[9], m[10], m[11], m[13], m[14], m[15]);
    out[5] = det3(m[0], m[2], m[3], m[8], m[10], m[11], m[12], m[14], m[15]);
    out[9] = -det3(m[0], m[1], m[3], m[8], m[9], m[11], m[12], m[13], m[15]);
    out[13] = det3(m[0], m[1], m[2], m[8], m[9], m[10], m[12], m[13], m[14]);
    out[2] = det3(m[1], m[2], m[3], m[5], m[6], m[7], m[13], m[14], m[15]);
    out[6] = -det3(m[0], m[2], m[3], m[4], m[6], m[7], m[12], m[14], m[15]);
    out[10] = det3(m[0], m[1], m[3], m[4], m[5], m[7], m[12], m[13], m[15]);
    out[14] = -det3(m[0], m[1], m[2], m[4], m[5], m[6], m[12], m[13], m[14]);
    out[3] = -det3(m[1], m[2], m[3], m[5], m[6], m[7], m[9], m[10], m[11]);
    out[7] = det3(m[0], m[2], m[3], m[4], m[6], m[7], m[8], m[10], m[11]);
    out[11] = -det3(m[0], m[1], m[3], m[4], m[5], m[7], m[8], m[9], m[11]);
    out[15] = det3(m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]);
    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            rows[row][column] *= scale;
        }
    }
    return 1;
}
