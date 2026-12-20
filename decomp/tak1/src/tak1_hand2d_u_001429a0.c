#include "ps2_types.h"
#include "ps2_vu0_mmi.h"


extern void av1_fn_002dc8b8(s32 self, f32 dt);
extern void av1_fn_00143d90(s32 a0, s32 a1, s32 a2);
extern u8 av1_g_003f3568[];
extern s32 av1_gp_0042ad84;

void func_001429A0(s32 a0) {
    s32 m = av1_gp_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 20);
    while (n != 0) {
        s32 obj = *(s32 *)PS2_PTR(n);
        if ((*(s32 *)PS2_PTR(obj + 352) & 0x70000000) == 0) {
            av1_fn_002dc8b8(obj, 0.0f);
            av1_fn_00143d90(a0, PS2_ADDR(av1_g_003f3568), obj);
        }
        if (n != 0) n = *(s32 *)PS2_PTR(n + 20);
        else n = *(s32 *)PS2_PTR(av1_gp_0042ad84 + 20);
    }
}
