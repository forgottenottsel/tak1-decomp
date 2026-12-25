#include "ps2_types.h"

static __inline__ f32 det2(f32 a, f32 b, f32 c, f32 d) { return a * d - c * b; }
static __inline__ f32 det3(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i) {
    return a * det2(e, f, h, i) - b * det2(d, f, g, i) + c * det2(d, e, g, h);
}

/* Determinant of a 4x4 matrix, expanded along the first row. */
f32 func_003991D8(const f32 *m) {
    f32 m00 = m[0];
    f32 m01 = m[1];
    f32 m02 = m[2];
    f32 m03 = m[3];
    f32 m10 = m[4];
    f32 m11 = m[5];
    f32 m12 = m[6];
    f32 m13 = m[7];
    f32 m20 = m[8];
    f32 m21 = m[9];
    f32 m22 = m[10];
    f32 m23 = m[11];
    f32 m30 = m[12];
    f32 m31 = m[13];
    f32 m32 = m[14];
    f32 m33 = m[15];

    return m00 * det3(m11, m12, m13, m21, m22, m23, m31, m32, m33)
        - m01 * det3(m10, m12, m13, m20, m22, m23, m30, m32, m33)
        + m02 * det3(m10, m11, m13, m20, m21, m23, m30, m31, m33)
        - m03 * det3(m10, m11, m12, m20, m21, m22, m30, m31, m32);
}
