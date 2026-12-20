#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042820c;
extern s32 av1_gp_00421f38;
extern void av1_fn_001c78a0(s32 arg0, s32 arg1);
extern void av1_fn_002273c0(s32 a0, ps2_u128 a1, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16);

void av1_mz2_00148f70(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 p = av1_gp_00421f38;
    s32 base = 0;
    (void)a1;
    (void)a2;
    if (*(s32 *)PS2_PTR(p + 0x254) != 0) {
        base = *(s32 *)PS2_PTR(p + 0x24c);
    }
    if (a3 != 0) {
        av1_fn_001c78a0(base + 0x3e50, a3);
        av1_fn_002273c0(av1_gp_0042820c, *(ps2_u128 *)PS2_PTR(a0 + 0x40), 0.75f, 0.25f, 20.0f, 3.0f, 15.0f);
    }
}
