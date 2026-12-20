#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00440dcc;
extern void av1_fn_002aabd0(s32 a0);

s32 av1_g50_002a8cd0(s32 a0, s32 a1, f32 f12) {
    s32 p = av1_g_00440dcc + (a0 & 0xffff) * 0x130;
    if (*(s32 *)PS2_PTR(p) != a0) {
        return 0;
    }
    if ((*(u32 *)PS2_PTR(p + 4) & 7) == 5) {
        av1_fn_002aabd0(p);
        return 1;
    }
    if (a1 == 0) {
        *(f32 *)PS2_PTR(p + 0xb4) = f12;
    }
    *(f32 *)PS2_PTR(p + 0x78) = f12;
    if (f12 < *(f32 *)PS2_PTR(p + 0x74)) {
        *(f32 *)PS2_PTR(p + 0x74) = f12;
    }
    return 1;
}
