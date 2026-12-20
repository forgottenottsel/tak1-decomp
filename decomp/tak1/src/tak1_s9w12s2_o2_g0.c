#include "ps2_types.h"

extern f32 av1_s9w12s2_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_s9w12s2_fn_002be098(s32 a0, s32 a1);
extern void av1_s9w12s2_fn_00120248(f32 *a0, s32 *a1, s32 *a2, s32 *a3, f32 f12, f32 f13, f32 f14, s32 t0);
extern void av1_s9w12s2_fn_002bdf98(s32 a0, s32 a1, s32 a2);
extern void av1_s9w12s2_fn_002bdfe0(s32 a0, s32 a1, f32 f12);

void av1_s9w12s2_00175f30(s32 a0, s32 a1) {
    s32 s2;
    f32 f22;
    s32 spC;
    s32 sp8;
    s32 sp4;
    f32 f20;
    f32 f21;
    f32 sp0;

    s2 = av1_s9w12s2_fn_002be098(a0, a1) != 0;
    f22 = av1_s9w12s2_fn_002be0f8(a0, a1);
    spC = av1_s9w12s2_fn_002be098(a0, a1);
    sp8 = av1_s9w12s2_fn_002be098(a0, a1);
    sp4 = av1_s9w12s2_fn_002be098(a0, a1);
    f20 = av1_s9w12s2_fn_002be0f8(a0, a1);
    f21 = av1_s9w12s2_fn_002be0f8(a0, a1);
    sp0 = av1_s9w12s2_fn_002be0f8(a0, a1);
    av1_s9w12s2_fn_00120248(&sp0, &sp4, &sp8, &spC, f21, f20, f22, s2);
    av1_s9w12s2_fn_002bdf98(a0, a1, spC);
    av1_s9w12s2_fn_002bdf98(a0, a1, sp8);
    av1_s9w12s2_fn_002bdf98(a0, a1, sp4);
    av1_s9w12s2_fn_002bdfe0(a0, a1, sp0);
}
s32 av1_s9w12s2_00333200(void *a0, void *a1) {
    f32 *in = (f32 *)a0;
    f32 *out = (f32 *)a1;

    out[0] = in[0];
    out[1] = in[4];
    out[2] = in[8];
    out[3] = 0.0f;

    out[4] = in[1];
    out[5] = in[5];
    out[6] = in[9];
    out[7] = 0.0f;

    out[8] = in[2];
    out[9] = in[6];
    out[10] = in[10];
    out[11] = 0.0f;

    out[12] = -in[12] * in[0] - in[13] * in[1] - in[14] * in[2];
    out[13] = -in[12] * in[4] - in[13] * in[5] - in[14] * in[6];
    out[14] = -in[12] * in[8] - in[13] * in[9] - in[14] * in[10];
    out[15] = 1.0f;

    return 1;
}
