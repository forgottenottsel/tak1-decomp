#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(void);
extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;
extern u8 av1_g_003f9388[];
extern u8 av1_g_003f93c0[];
extern void av1_fn_00124220(s32, s32, f32, s32);
extern void av1_fn_00124280(s32);

void func_00169618(void) {
    s32 on = av1_fn_002be098() == 1;
    if (on) {
        if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421f38 + 540) + 4) == 0) {
            av1_fn_00124220(av1_gp_00421628 + 20756, PS2_ADDR(av1_g_003f9388), 0.0f, 0);
        } else {
            av1_fn_00124220(av1_gp_00421628 + 20756, PS2_ADDR(av1_g_003f93c0), 0.0f, 0);
        }
    } else {
        av1_fn_00124280(av1_gp_00421628 + 20756);
    }
}
