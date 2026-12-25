#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 (*av1_s9w12s4_gp_00427e14)(s32);
extern s32 av1_s9w12s4_gp_00427e18;

s32 av1_s9w12s4_0021c400(void) {
    if (av1_s9w12s4_gp_00427e14 != 0) {
        return av1_s9w12s4_gp_00427e14(av1_s9w12s4_gp_00427e18);
    } else {
        return 0;
    }
}

#ifdef __cplusplus
}
#endif
