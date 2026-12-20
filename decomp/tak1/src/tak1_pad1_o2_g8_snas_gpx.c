#include "ps2_types.h"

extern f32 av1_gp_0042b90c;
extern f32 av1_gp_0042b910;
extern s32 av1_g_003e5700[];
extern s32 av1_g_003e5704[];

f32 func_0033F728(void) {
    if (av1_gp_0042b90c != 0.0f) {
        return av1_gp_0042b90c;
    }
    return (f32)av1_g_003e5700[0];
}
f32 func_0033F760(void) {
    if (av1_gp_0042b910 != 0.0f) {
        return av1_gp_0042b910;
    }
    return (f32)av1_g_003e5704[0];
}
