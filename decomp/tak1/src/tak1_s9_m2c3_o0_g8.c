#include "ps2_types.h"

extern s32 av1_m2c_gp_00427ea0;
extern s32 av1_m2c_gp_00427ea4;
extern void av1_m2c_fn_0021d098(s32 a0);

void av1_m2c_002204c0(void) {
    if (av1_m2c_gp_00427ea0 != 0) {
        av1_m2c_fn_0021d098(av1_m2c_gp_00427ea0);
        av1_m2c_gp_00427ea0 = 0;
    }
    if (av1_m2c_gp_00427ea4 != 0) {
        av1_m2c_fn_0021d098(av1_m2c_gp_00427ea4);
        av1_m2c_gp_00427ea4 = 0;
    }
}
