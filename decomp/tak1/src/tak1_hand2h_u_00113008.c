#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001105f8(s32 a0);
extern s32 av1_fn_0010ffb8(s32 p0);
extern void av1_fn_0033f058(s32 arg0);
extern void av1_fn_00340200(s32 self, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_003404c8(s32 a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 av1_gp_00421628;
extern void av1_fn_00340888(s32 self, u32 idx, f32 r, f32 g, f32 b, f32 a);

void func_00113008(s32 a0) {
    s32 o;
    f32 k;
    av1_fn_001105f8(a0);
    o = av1_fn_0010ffb8(a0 + 0x10);
    if (o == 0) return;
    k = 0.0f;
    av1_fn_0033f058(*(s32 *)PS2_PTR(o + 0x6d0));
    av1_fn_00340200(o + 0x560, 10, 0, 1, 1);
    av1_fn_003404c8(o + 0x560, 1.0f, 1.0f, 1.0f, k);
    if (*(s32 *)PS2_PTR(av1_gp_00421628 + 0xac) > 0) {
        av1_fn_00340200(o + 0x3b0, 0x12345678, 0, 1, 1);
        av1_fn_003404c8(o + 0x3b0, k, k, k, 0.6f);
    } else {
        av1_fn_00340200(o + 0x3b0, 0, 0, 1, 1);
    }
    if (*(s32 *)PS2_PTR(av1_gp_00421628 + 0xac) > 0) {
        av1_fn_003404c8(o + 0x1b0, 0.306f, 0.333f, 0.396f, 1.0f);
    } else {
        k = 1.0f;
        av1_fn_0033f058(*(s32 *)PS2_PTR(o + 0x320));
        av1_fn_003404c8(o + 0x1b0, 0.8f, 0.6f, 0.24f, k);
        av1_fn_00340888(o + 0x1b0, 0, k, k, k, k);
        av1_fn_00340888(o + 0x1b0, 1, k, k, k, k);
        av1_fn_00340888(o + 0x1b0, 2, k, k, k, k);
        av1_fn_00340888(o + 0x1b0, 3, k, k, k, k);
    }
}
