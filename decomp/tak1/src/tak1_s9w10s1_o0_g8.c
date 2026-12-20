#include "ps2_types.h"

extern s32 av1_s9w10s1_gp_0042be70;
extern s32 av1_s9w10s1_gp_0042be74;
extern s32 av1_s9w10s1_gp_0042be78;
extern u8 av1_s9w10s1_g_0041c5a0[];
extern u8 av1_s9w10s1_g_0041c5e8[];
extern void av1_s9w10s1_fn_0038d258(const char *fmt, ...);

s32 av1_s9w10s1_00361ff0(s32 a0, s32 a1)
{
    if (av1_s9w10s1_gp_0042be78 != 0) {
        av1_s9w10s1_fn_0038d258((const char *)av1_s9w10s1_g_0041c5a0);
        av1_s9w10s1_fn_0038d258((const char *)av1_s9w10s1_g_0041c5e8);
        return -1;
    } else {
        av1_s9w10s1_gp_0042be70 = a0;
        av1_s9w10s1_gp_0042be74 = a1;
    }
    return 0;
}
