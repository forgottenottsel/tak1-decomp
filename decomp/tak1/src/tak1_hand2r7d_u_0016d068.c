#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

extern s32 av1_g_0042820c;
extern s32 av1_fn_00226b80(s32 a0, s32 a1);
extern void av1_fn_001b3d30(s32 a0, ps2_u128 a1, f32 f0);

void func_0016D068(s32 a0, s32 a1) {
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    f32 w = av1_fn_002be0f8(a0, a1);
    av1_fn_001b3d30(av1_fn_00226b80(av1_g_0042820c + 0x74, 13), pk(x, y, z), w);
}
