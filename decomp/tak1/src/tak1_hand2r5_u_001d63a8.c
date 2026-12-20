#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 a, f32 b);
extern void av1_fn_001d6868(s32 a0);

void func_001D63A8(s32 a0) {
    s32 p = *(s32 *)PS2_PTR(a0) + 0x50;
    f32 z = *(f32 *)PS2_PTR(p + 0x20);
    f32 x = *(f32 *)PS2_PTR(p + 0x18);
    f32 y = *(f32 *)PS2_PTR(p + 0x1c);
    ps2_u128 q;
    f32 a;
    f32 b;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    PS2_MMI_W0_F(a, q);
    PS2_MMI_PEXTUW_Z_W2_NV(b, q);
    *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x384) = av1_fn_0037cdc8(a, b);
    av1_fn_001d6868(a0);
}
