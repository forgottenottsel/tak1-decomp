#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_00424084;
extern f32 av1_gp_0042407c;
extern f32 av1_gp_00424080;
extern f32 av1_gp_00424088;

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

void func_00177E50(s32 a0, s32 a1, ps2_u128 *out) {
    f32 x = (f32)a0 * av1_gp_00424084 - av1_gp_0042407c;
    f32 z = (f32)a1 * av1_gp_00424084 - av1_gp_00424080;

    *out = pk(x, av1_gp_00424088, z);
}
