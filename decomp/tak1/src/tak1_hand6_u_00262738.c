#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00268f78(s32 buf, s32 size, f32 x);

/* Axis setting: +0 mode, +4 x, +8 y, +0xc scratch buffer used by modes 4 and 5. */
static __inline__ void axis_set_262738(s32 p, s32 mode, f32 x, f32 y) {
    if (x == 0.0f || y == 0.0f) {
        mode = 0;
    }
    *(f32 *)PS2_PTR(p + 8) = y;
    *(s32 *)PS2_PTR(p + 0) = mode;
    *(f32 *)PS2_PTR(p + 4) = x;
    if ((u32)(mode - 4) < 2) {
        av1_fn_00268f78(p + 12, 128, x);
    }
}

/* Sets both axes of a control block. */
void func_00262738(s32 self, s32 mode_a, f32 xa, f32 ya, f32 xb, f32 yb, s32 mode_b) {
    axis_set_262738(self + 0xe4, mode_a, xa, ya);
    axis_set_262738(self + 0xf8, mode_b, xb, yb);
}
