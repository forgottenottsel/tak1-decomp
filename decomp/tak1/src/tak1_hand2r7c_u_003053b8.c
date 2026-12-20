#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_0032c3b0(s32 a0, ps2_u128 *a1, s32 a2);

static __inline__ ps2_u128 pk_3053b8(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

void func_003053B8(s32 a0, s32 a1) {
    s32 k = av1_fn_002be098(a0, a1);
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    s32 b = av1_fn_002be098(a0, a1) != 0;
    ps2_u128 q = pk_3053b8(x, y, z);
    av1_fn_0032c3b0(k, &q, b);
}
