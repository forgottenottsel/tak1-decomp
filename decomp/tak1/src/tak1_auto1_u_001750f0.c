#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b848;
extern f32 av1_g_0042b840;
extern void av1_fn_0032a0f0(u32 a0, void *a1);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

void func_001750F0(u8 *o) {
    ps2_u128 v;
    f32 x = av1_g_0042b840 * 3.0f;
    f32 z = -av1_g_0042b848 * 3.0f;
    u32 t = *(u32 *)(o + 0xc8);

    v = pk(x, 0.0f, z);
    av1_fn_0032a0f0(t, &v);
}
