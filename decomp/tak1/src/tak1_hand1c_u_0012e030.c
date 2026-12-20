#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00421f38[];
extern s32 av1_gp_00421628;
extern void av1_fn_00136f88(s32);

void func_0012E030(s32 a0) {
    s32 g = av1_g_00421f38[0];
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(g + 540) + 32) == 2) {
        s32 vt = *(s32 *)PS2_PTR(a0 + 416);
        PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 1028))(a0 + *(s16 *)PS2_PTR(vt + 1024));
        *(s32 *)PS2_PTR(av1_gp_00421628 + 172) = 0;
    } else {
        av1_fn_00136f88(g);
        g = av1_gp_00421628;
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38[0] + 540) + 32) = 3;
        *(u8 *)PS2_PTR(g + 184) = 0;
        *(s32 *)PS2_PTR(av1_gp_00421628 + 180) = 0;
    }
}
