#include "ps2_types.h"

extern s32 av1_g_0042b988;
extern u8 av1_g_002c33a8[];
extern u8 av1_g_002c33f8[];
extern void av1_fn_0034ed70(s32 a0, s32 a1, void *a2, void *a3, void *a4, s32 a5, f32 f12);

void func_002C3550(u8 *a0, s32 a1, f32 f12) {
    s32 g = av1_g_0042b988; *(f32 *)(a0 + 0x10) = f12; av1_fn_0034ed70(g + 0xc8, a1, av1_g_002c33a8, av1_g_002c33f8, a0, 0, 0.0f);
}
