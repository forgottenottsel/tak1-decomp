#include "ps2_types.h"

extern s32 av1_m2c_c1_fn_00331128(s32);
extern s32 av1_m2c_c1_fn_003311c0(void);
extern s32 av1_m2c_c1_fn_003312c8(s32);
extern u8 av1_m2c_c1_gp_0042b800;

void av1_m2c_c1_00331278(s32 arg0) {
    if (av1_m2c_c1_gp_0042b800 != 0) {
        if (av1_m2c_c1_fn_003311c0() == 0) {
            av1_m2c_c1_fn_00331128(arg0);
        }
    } else {
        av1_m2c_c1_fn_003312c8(arg0);
    }
}
