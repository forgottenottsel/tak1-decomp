#include "ps2_types.h"

extern s32 av1_s9w17s2_fn_00381438(const char *s);
extern s32 av1_s9w17s2_fn_0038f020(u8 *a0, s32 a1, s32 a2);
extern s32 av1_s9w17s2_gp_0042a900;
extern s32 av1_s9w17s2_gp_0042a9a8;
extern u8 av1_s9w17s2_g_00412c68[];
extern void av1_s9w17s2_fn_003821d0(u8 *a0, u8 *a1, s32 a2);
extern void av1_s9w17s2_fn_0038f698(s32 a0, const char *a1, s32 a2);

void av1_s9w17s2_002d8620(const char *a0) {
    u8 buf[0x70];

    if (av1_s9w17s2_gp_0042a900 != 0) {
        if (av1_s9w17s2_gp_0042a9a8 < 0) {
            av1_s9w17s2_fn_003821d0(buf, av1_s9w17s2_g_00412c68, av1_s9w17s2_gp_0042a900);
            av1_s9w17s2_gp_0042a9a8 = av1_s9w17s2_fn_0038f020(buf, 3, 0);
        } else {
            goto do_call;
        }
    }
    if (av1_s9w17s2_gp_0042a9a8 < 0) {
        return;
    }
do_call:
    av1_s9w17s2_fn_0038f698(av1_s9w17s2_gp_0042a9a8, a0, av1_s9w17s2_fn_00381438(a0));
}
