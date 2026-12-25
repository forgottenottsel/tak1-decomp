#include "ps2_types.h"

extern s32 av1_fn_00288540(void);
extern s32 av1_fn_00288550(void);
extern s32 av1_fn_00349bb8(s32 a0, s32 a1);
extern s32 av1_g_0042b988;
extern s32 av1_gp_00429814;
extern s32 av1_gp_00429820;
extern s32 av1_gp_00429824;
extern void av1_fn_0034ab30(s32 a0, s32 a1);
extern void av1_fn_0034b260(s32 a0, s32 a1, s32 a2);

void func_00287CE0(void) {
    s32 tmp;
    av1_fn_0034b260(av1_g_0042b988, av1_gp_00429824, 0);
    av1_gp_00429824 = 0;
    av1_fn_0034b260(av1_g_0042b988, av1_gp_00429820, 0);
    tmp = av1_g_0042b988;
    av1_gp_00429820 = 0;
    av1_fn_0034ab30(tmp, av1_fn_00288540());
    tmp = av1_g_0042b988;
    av1_fn_0034ab30(tmp, av1_fn_00288550());
    av1_fn_00349bb8(av1_g_0042b988, av1_gp_00429814);
    av1_gp_00429814 = 0;
}
