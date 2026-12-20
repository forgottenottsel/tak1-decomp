#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421628;
extern u8 av1_g_00422388[];
extern u8 av1_g_00420b48[];
extern s32 av1_fn_00123970(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_fn_00123990(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);

void func_0013DFB0(s32 a0, s32 a1) {
    s32 h;
    for (h = av1_fn_00123970(av1_gp_00421628 + 0x104, PS2_ADDR(av1_g_00422388), PS2_ADDR(av1_g_00420b48), -1, 0, 1);
         h != 0;
         h = av1_fn_00123990(av1_gp_00421628 + 0x104, PS2_ADDR(av1_g_00422388), PS2_ADDR(av1_g_00420b48), -1, 0, 1, h)) {
        s32 v = *(s32 *)PS2_PTR(h + 0x3c) & 0xff00;
        if (v == a1) *(s32 *)PS2_PTR(h + 0x3c) = v;
    }
    *(u8 *)PS2_PTR(a0 + 0x3910) = 0;
}
