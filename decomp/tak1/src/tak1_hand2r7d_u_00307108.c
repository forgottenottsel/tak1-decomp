#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_0031e008(s32 a0, ps2_u128 *a1, f32 f12, f32 f13, f32 f14, f32 f15);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

void func_00307108(s32 a0, s32 a1) {
    s32 o = *(s32 *)PS2_PTR(a0 + 0xc8);
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    ps2_u128 q = pk(x, y, z);
    f32 a = av1_fn_002be0f8(a0, a1);
    f32 b = av1_fn_002be0f8(a0, a1);
    f32 c = av1_fn_002be0f8(a0, a1);
    f32 d = av1_fn_002be0f8(a0, a1);
    av1_fn_002bdf98(a0, a1, av1_fn_0031e008(o, &q, a, b, c, d));
}
