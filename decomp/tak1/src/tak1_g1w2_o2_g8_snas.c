#include "ps2_types.h"

extern s32 av1_gp_0042b988;
extern u8 av1_g_00424020[];
extern void av1_fn_0034b9a8(s32 a0, u8 *a1, s32 a2, f32 f12, f32 f13);
extern void av1_fn_0034df28(s32 a0, f32 f12);
extern void av1_fn_0034e1d8(s32 a0);

void func_00174408(void) {
    av1_fn_0034df28(av1_gp_0042b988, 1.0f);
    av1_fn_0034e1d8(av1_gp_0042b988);
    av1_fn_0034b9a8(av1_gp_0042b988, av1_g_00424020, 1, 1.25f, 0.0f);
}
