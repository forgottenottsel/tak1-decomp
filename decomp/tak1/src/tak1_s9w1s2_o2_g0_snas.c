#include "ps2_types.h"

extern u8 av1_g_00426520[];
extern u8 av1_s9w1s2_g_00426520[];
extern void av1_fn_001be1d8(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_001dc030(u8 *a0);
extern void av1_fn_001dc090(u8 *a0);
extern void av1_s9w1s2_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_s9w1s2_fn_001dc030(u8 *a0);
extern void av1_s9w1s2_fn_001dc090(u8 *a0);

void av1_s9w1s2_001dbef0(u8 *arg0, s32 arg1) {
    if (*(u8 *)(arg0 + 0x154) == 0) {
        av1_s9w1s2_fn_001dc090(arg0);
        return;
    }
    if (*(f32 *)(arg0 + 0x158) <= 0.0f) {
        av1_s9w1s2_fn_001dc030(arg0);
        return;
    }
    av1_s9w1s2_fn_001be1d8(*(u8 **)(arg0 + 0), av1_s9w1s2_g_00426520, 2, arg1);
    *(s32 *)(arg0 + 0x150) = 2;
}
