#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00331c98(f32 (*m)[3]);

static inline void vu0_unit_mat(f32 (*m)[4]) {
    PS2_VU0_V2(mr32, xyzw, vf1, vf0);
    PS2_VU0_SQC2(vf0, 48, (s32)PS2_ADDR(m));
    PS2_VU0_V2(mr32, xyzw, vf2, vf1);
    PS2_VU0_SQC2(vf1, 32, (s32)PS2_ADDR(m));
    PS2_VU0_V2(mr32, xyzw, vf3, vf2);
    PS2_VU0_SQC2(vf2, 16, (s32)PS2_ADDR(m));
    PS2_VU0_SQC2(vf3, 0, (s32)PS2_ADDR(m));
}

s32 func_003334D8(f32 (*dst)[4]) {
    f32 src[3][3];
    if (((av1_fn_00331c98(src) ^ 1) & 0xff) != 0) {
        vu0_unit_mat(dst);
        return 0;
    }
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[0][3] = 0.0f;
    dst[1][3] = 0.0f;
    dst[2][3] = 0.0f;
    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
    return 1;
}
