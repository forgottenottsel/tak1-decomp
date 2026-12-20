#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32);
extern void av1_fn_00377b00(s32, s32);
extern void av1_fn_003780c0(s32, s32);
extern s32 av1_g_0042c2bc;
extern s32 av1_g_0042c2c0;
extern s32 av1_g_0042c2c4;

void func_00377798(void) {
    s32 p;
    if (av1_g_0042c2c0 != 0) {
        av1_fn_003780c0(av1_g_0042c2c0, 3);
    }
    if (av1_g_0042c2bc != 0) {
        av1_fn_00377b00(av1_g_0042c2bc, 3);
    }
    while (av1_g_0042c2c4 != 0) {
        p = av1_g_0042c2c4;
        av1_g_0042c2c4 = *(s32 *)PS2_PTR(p);
        av1_fn_0021d2b8(p);
    }
    av1_g_0042c2bc = 0;
}
