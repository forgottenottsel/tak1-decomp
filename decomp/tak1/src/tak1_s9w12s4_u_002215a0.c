#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

extern s32 av1_s9w12s4_gp_00427e0c;

void av1_s9w12s4_002215a0(AV1_REG s32 *arg0) {
    if (arg0 != 0) {
        *arg0 = av1_s9w12s4_gp_00427e0c;
    }
}
