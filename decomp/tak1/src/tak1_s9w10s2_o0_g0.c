#include "ps2_types.h"

extern char av1_s9w10s2_g_0041b1a8[];
extern char av1_s9w10s2_g_0041c280[];
extern s32 av1_s9w10s2_g_003e7880[];
extern void av1_s9w10s2_fn_0038d258(const char *fmt, ...);

s32 av1_s9w10s2_00361168(s32 a)
{
    if (a >= 10) {
        av1_s9w10s2_fn_0038d258(av1_s9w10s2_g_0041c280);
        av1_s9w10s2_fn_0038d258(av1_s9w10s2_g_0041b1a8, a);
        return -1;
    }
    return av1_s9w10s2_g_003e7880[a];
}
