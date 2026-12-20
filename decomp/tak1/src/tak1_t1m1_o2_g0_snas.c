#include "ps2_types.h"

extern char av1_g_00428468[];
extern char av1_g_00428478[];
extern char av1_g_00428490[];
extern char av1_g_00436770[];
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern u64 av1_fn_00212798(f32 arg_a);

const char *func_0022E080(u8 *a0) {
    f32 v = *(f32 *)(a0 + 0x48);
    if (v == 1.0f) {
        return av1_g_00428468;
    }
    if (v == 0.017453292f) {
        av1_fn_003821d0(av1_g_00436770, av1_g_00428478);
        return av1_g_00436770;
    }
    av1_fn_003821d0(av1_g_00436770, av1_g_00428490, av1_fn_00212798(v));
    return av1_g_00436770;
}
