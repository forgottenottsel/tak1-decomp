#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct { f32 m[4][4]; } Mat4;

/* Determinant of the 3x3 matrix with rows abc, def and ghi. */
static __inline__ f32 det3(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i) {
    return a * (e * i - h * f) - b * (d * i - g * f) + c * (d * h - g * e);
}
static __inline__ f32 mat4_determinant(const Mat4 *m) {
    f32 a1 = m->m[0][0], a2 = m->m[0][1], a3 = m->m[0][2], a4 = m->m[0][3];
    f32 b1 = m->m[1][0], b2 = m->m[1][1], b3 = m->m[1][2], b4 = m->m[1][3];
    f32 c1 = m->m[2][0], c2 = m->m[2][1], c3 = m->m[2][2], c4 = m->m[2][3];
    f32 d1 = m->m[3][0], d2 = m->m[3][1], d3 = m->m[3][2], d4 = m->m[3][3];
    return a1 * det3(b2, b3, b4, c2, c3, c4, d2, d3, d4) - a2 * det3(b1, b3, b4, c1, c3, c4, d1, d3, d4) + a3 * det3(b1, b2, b4, c1, c2, c4, d1, d2, d4) - a4 * det3(b1, b2, b3, c1, c2, c3, d1, d2, d3);
}

/* Inverts a matrix by its cofactors; returns 0 when it has no inverse. */
s32 func_00332700(const Mat4 *m, Mat4 *out) {
    f32 determinant = mat4_determinant(m);
    f32 scale;

    if (determinant == 0.0f) return 0;
    scale = 1.0f / determinant;
    out->m[0][0] = det3(m->m[1][1], m->m[1][2], m->m[1][3], m->m[2][1], m->m[2][2], m->m[2][3], m->m[3][1], m->m[3][2], m->m[3][3]);
    out->m[1][0] = -det3(m->m[1][0], m->m[1][2], m->m[1][3], m->m[2][0], m->m[2][2], m->m[2][3], m->m[3][0], m->m[3][2], m->m[3][3]);
    out->m[2][0] = det3(m->m[1][0], m->m[1][1], m->m[1][3], m->m[2][0], m->m[2][1], m->m[2][3], m->m[3][0], m->m[3][1], m->m[3][3]);
    out->m[3][0] = -det3(m->m[1][0], m->m[1][1], m->m[1][2], m->m[2][0], m->m[2][1], m->m[2][2], m->m[3][0], m->m[3][1], m->m[3][2]);
    out->m[0][1] = -det3(m->m[0][1], m->m[0][2], m->m[0][3], m->m[2][1], m->m[2][2], m->m[2][3], m->m[3][1], m->m[3][2], m->m[3][3]);
    out->m[1][1] = det3(m->m[0][0], m->m[0][2], m->m[0][3], m->m[2][0], m->m[2][2], m->m[2][3], m->m[3][0], m->m[3][2], m->m[3][3]);
    out->m[2][1] = -det3(m->m[0][0], m->m[0][1], m->m[0][3], m->m[2][0], m->m[2][1], m->m[2][3], m->m[3][0], m->m[3][1], m->m[3][3]);
    out->m[3][1] = det3(m->m[0][0], m->m[0][1], m->m[0][2], m->m[2][0], m->m[2][1], m->m[2][2], m->m[3][0], m->m[3][1], m->m[3][2]);
    out->m[0][2] = det3(m->m[0][1], m->m[0][2], m->m[0][3], m->m[1][1], m->m[1][2], m->m[1][3], m->m[3][1], m->m[3][2], m->m[3][3]);
    out->m[1][2] = -det3(m->m[0][0], m->m[0][2], m->m[0][3], m->m[1][0], m->m[1][2], m->m[1][3], m->m[3][0], m->m[3][2], m->m[3][3]);
    out->m[2][2] = det3(m->m[0][0], m->m[0][1], m->m[0][3], m->m[1][0], m->m[1][1], m->m[1][3], m->m[3][0], m->m[3][1], m->m[3][3]);
    out->m[3][2] = -det3(m->m[0][0], m->m[0][1], m->m[0][2], m->m[1][0], m->m[1][1], m->m[1][2], m->m[3][0], m->m[3][1], m->m[3][2]);
    out->m[0][3] = -det3(m->m[0][1], m->m[0][2], m->m[0][3], m->m[1][1], m->m[1][2], m->m[1][3], m->m[2][1], m->m[2][2], m->m[2][3]);
    out->m[1][3] = det3(m->m[0][0], m->m[0][2], m->m[0][3], m->m[1][0], m->m[1][2], m->m[1][3], m->m[2][0], m->m[2][2], m->m[2][3]);
    out->m[2][3] = -det3(m->m[0][0], m->m[0][1], m->m[0][3], m->m[1][0], m->m[1][1], m->m[1][3], m->m[2][0], m->m[2][1], m->m[2][3]);
    out->m[3][3] = det3(m->m[0][0], m->m[0][1], m->m[0][2], m->m[1][0], m->m[1][1], m->m[1][2], m->m[2][0], m->m[2][1], m->m[2][2]);
    out->m[0][0] *= scale;
    out->m[0][1] *= scale;
    out->m[0][2] *= scale;
    out->m[0][3] *= scale;
    out->m[1][0] *= scale;
    out->m[1][1] *= scale;
    out->m[1][2] *= scale;
    out->m[1][3] *= scale;
    out->m[2][0] *= scale;
    out->m[2][1] *= scale;
    out->m[2][2] *= scale;
    out->m[2][3] *= scale;
    out->m[3][0] *= scale;
    out->m[3][1] *= scale;
    out->m[3][2] *= scale;
    out->m[3][3] *= scale;
    return 1;
}
