#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002fb4e0(ps2_u128 a0);
extern u32 av1_g_0042ae88;
extern void av1_fn_002c6af8(u32 p0, u8 *p1);
extern u8 av1_g_00446140[];
extern u8 av1_g_00437708[];

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

s32 func_0013A4A8(void) {
    av1_fn_002fb4e0(pk(0.0f, -9.81f, 0.0f));
    av1_fn_002c6af8(av1_g_0042ae88, av1_g_00446140);
    av1_fn_002c6af8(av1_g_0042ae88, av1_g_00437708);
    return 1;
}
