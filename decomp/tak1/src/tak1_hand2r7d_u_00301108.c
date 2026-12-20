#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern f32 av1_fn_002be0f8(s32 a0, s32 a1);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

extern void av1_fn_002aa198(s32 a0, ps2_u128 *a1);

void func_00301108(s32 a0, s32 a1) {
    s32 k = av1_fn_002be098(a0, a1);
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    ps2_u128 q = pk(x, y, z);
    av1_fn_002aa198(k, &q);
}
