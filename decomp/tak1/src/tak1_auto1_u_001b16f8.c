#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern ps2_u128 av1_fn_001b1758(void);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

void func_001B16F8(u8 *o) {
    u8 *p;
    u8 *v;

    *(ps2_u128 *)(o + 0x10) = av1_fn_001b1758();
    p = (u8 *)PS2_PTR(*(u32 *)(o + 0x40));
    v = p + 0x50;
    *(ps2_u128 *)(o + 0x20) = pk(*(f32 *)(v + 0x18), *(f32 *)(v + 0x1c), *(f32 *)(v + 0x20));
    *(f32 *)(o + 0x44) = *(f32 *)(p + 0x384);
}
