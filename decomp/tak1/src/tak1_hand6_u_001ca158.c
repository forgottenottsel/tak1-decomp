#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00100690(s32 axis_obj, s32 axis, f32 target);

/* Clears the target's and the object's velocity, eases all three axes to 0, then sets the resting offset to -2 in x. */
void func_001CA158(s32 self) {
    ps2_u128 zero;
    ps2_u128 rest;
    s32 axes;

    PS2_MMI_ZERO_NV(zero);
    axes = self + 0x1050;
    PS2_SQ(PS2_PTR(*(s32 *)PS2_PTR(self) + 0x80), zero);
    PS2_SQ(PS2_PTR(self + 0x1200), zero);
    av1_fn_00100690(axes, 0, 0.0f);
    av1_fn_00100690(axes, 1, 0.0f);
    av1_fn_00100690(axes, 2, 0.0f);
    rest = PS2_LQ(PS2_PTR(self + 0x1200));
    PS2_VU0J_SETI_K(x, rest, -2.0f);
    *(u8 *)PS2_PTR(self + 0xf45) = 0;
    PS2_SQ(PS2_PTR(self + 0x1200), rest);
}
