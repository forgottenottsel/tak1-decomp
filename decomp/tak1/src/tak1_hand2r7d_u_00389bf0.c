#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_003eace0;
extern s32 av1_fn_0038bb20(s32 a0);

s32 func_00389BF0(s32 *arg0, s32 arg1) {
    s32 res;

    av1_g_003eace0 = 0;
    res = av1_fn_0038bb20(arg1);
    if (res == -1 && av1_g_003eace0 != 0) {
        *arg0 = av1_g_003eace0;
    }
    return res;
}
