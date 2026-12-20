#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002c5f90(s32, f32, f32);
extern u8 av1_g_0042cda0[];

s32 func_002A7C20(s32 a0, s32 a1) {
    f32 r;
    s32 ret;
    if (a1 != 0) {
        r = av1_fn_002c5f90(PS2_ADDR(av1_g_0042cda0), -1.0f, 1.0f);
        if (a1 == 255) {
            a0 = (s32)((f32)a0 * r);
            ret = a0;
            goto out;
        }
        a0 += (s32)((f32)a0 * 0.01f * (f32)a1 * r);
        if (a0 < 0) {
            a0 = 0;
        }
    }
    ret = a0;
out:
    return ret;
}
