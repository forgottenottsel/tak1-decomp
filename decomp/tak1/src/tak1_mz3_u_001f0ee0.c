#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00288258(s32 a0, ps2_u128 a1, s32 a2, f32 f12, f32 f13);
extern f32 av1_g_003e34f0[][5];
extern s32 av1_g_003e37c8[];
extern s32 av1_g_003e3818[];

void av1_mz3_001f0ee0(s32 a0, s32 a1) {
    s32 name;
    f32 scale;
    if (*(f32 *)PS2_PTR(a0 + 0xfd8) >= 4.0f) {
        name = av1_g_003e37c8[a1];
        scale = av1_g_003e34f0[a1][2];
    } else {
        name = av1_g_003e3818[a1];
        scale = av1_g_003e34f0[a1][1];
    }
    if (name != 0) {
        s32 p = *(s32 *)PS2_PTR(a0);
        av1_fn_00288258(name, *(ps2_u128 *)PS2_PTR(p + 0x40), 0, scale, 0.0f);
    }
}
