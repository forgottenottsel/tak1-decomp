#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern f32 av1_fn_0037cbc8(f32 x);
extern f32 av1_g_0042b864;
f32 func_00298228(f32 x) {
    f32 r;
    PS2_FPU_SQRT_S(r, x);
    if (r < -1.0f) {
        r = -1.0f;
    }
    if (1.0f < r) {
        r = 1.0f;
    }
    return av1_fn_0037cbc8(r) * av1_g_0042b864;
}
