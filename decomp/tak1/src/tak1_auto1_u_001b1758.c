#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00421d60[];
extern u32 av1_fn_002dcd88(u32 a0, const u8 *a1, u8 *a2);
extern void av1_fn_002dd1d0(u32 a0, s32 a1, ps2_u128 a2);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

void func_001B1758(u8 *o) {
    u8 bone;

    av1_fn_002dcd88(*(u32 *)(o + 0x40), av1_g_00421d60, &bone);
    av1_fn_002dd1d0(*(u32 *)(o + 0x40), bone, pk(0.0f, 0.5f, 0.0f));
}
