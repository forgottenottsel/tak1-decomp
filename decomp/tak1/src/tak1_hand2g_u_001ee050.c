#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_001f4338(s32 a0, s32 a1);
extern s32 av1_g_003e38b8[];
extern void av1_fn_002a2f48(s32 a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 f12, f32 f13, f32 f14,
                            f32 f15, s32 a6, s32 a7, s32 a8);

void func_001EE050(s32 a0) {
    ps2_u128 v;
    u32 idx = av1_fn_001f4338(a0 + 0xe8, *(s32 *)PS2_PTR(a0 + 0xff4));
    s32 o = *(s32 *)PS2_PTR(a0);
    s32 x;
    v = PS2_LQ(PS2_PTR(o + 0x40));
    x = av1_g_003e38b8[idx];
    if (x != 0) {
        av1_fn_002a2f48(x, &v, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, *(f32 *)PS2_PTR(o + 0x120), 0, -1, 0);
    }
}
