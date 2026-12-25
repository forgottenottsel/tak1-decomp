#include "ps2_types.h"

extern f32 av1_gp_00427e94;
extern s32 av1_g_0042cb40;
extern u32 av1_fn_0021ff30(void);
extern u32 av1_g_00436610[];

void func_00220078(void) {
    u32 now = av1_fn_0021ff30();
    av1_gp_00427e94 = (f32)(now - av1_g_00436610[av1_g_0042cb40]) * (1.0f / 15000.0f);
    if (av1_gp_00427e94 > 0.1f) {
        av1_gp_00427e94 = 0.1f;
    }
    av1_g_00436610[av1_g_0042cb40] = now;
    if (++av1_g_0042cb40 == 15) {
        av1_g_0042cb40 = 0;
    }
}
