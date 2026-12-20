#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428060;
extern void av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
extern u32 av1_g_7000001c[];
extern u32 av1_g_70000014[];
extern u32 av1_g_70000024[];

s32 func_00223130(void) {
    s32 r;
    if (av1_gp_00428060 == 0) av1_fn_00390218();
    r = 0;
    if ((*(volatile u32 *)av1_g_7000001c) != 0 || (*(volatile u32 *)av1_g_70000014) != 0 || (*(volatile u32 *)av1_g_70000024) != 0) r = 1;
    if (av1_gp_00428060 == 0) av1_fn_00390260();
    return r;
}
