#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00429b78;
extern s32 av1_fn_00298878(s32, s32);
extern void av1_fn_00298910(s32, s32);
extern void av1_fn_002982c8(s32, s32);

void func_00298440(s32 a0) {
    s32 p;
    for (p = av1_gp_00429b78; p != 0; p = *(s32 *)PS2_PTR(p + 4)) {
        if (av1_fn_00298878(p, a0) != 0) {
            av1_fn_00298910(p, a0);
            if (*(s32 *)PS2_PTR(p + 24) > 0) {
                return;
            }
            if (p == av1_gp_00429b78) {
                av1_gp_00429b78 = *(s32 *)PS2_PTR(p + 4);
            }
            if (p != 0) {
                av1_fn_002982c8(p, 3);
            }
            return;
        }
    }
}
