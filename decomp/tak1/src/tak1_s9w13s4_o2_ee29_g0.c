#include "ps2_types.h"

extern void av1_s9w13s4_fn_00256f20(f32 *m);

void av1_s9w13s4_002575a8(f32 left, f32 right, f32 bottom, f32 top, f32 near_val, f32 far_val) {
    f32 m[4][4];

    m[0][0] = 2.0f / (right - left);
    m[1][0] = 0.0f;
    m[2][0] = 0.0f;
    m[3][0] = -(right + left) / (right - left);

    m[0][1] = 0.0f;
    m[1][1] = 2.0f / (bottom - top);
    m[2][1] = 0.0f;
    m[3][1] = -(bottom + top) / (bottom - top);

    m[0][2] = 0.0f;
    m[1][2] = 0.0f;
    m[2][2] = -2.0f / (far_val - near_val);
    m[3][2] = (far_val + near_val) / (far_val - near_val);

    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;

    av1_s9w13s4_fn_00256f20(&m[0][0]);
}
