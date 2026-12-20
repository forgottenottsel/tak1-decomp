#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_00151690(void *a0, s32 a1);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

ps2_u128 func_001C7180(u8 *self)
{
    ps2_u128 r;
    u8 *p = (u8 *)av1_fn_00151690(self + 0x40, 1);

    if (p != 0) {
        u8 *m = (u8 *)PS2_PTR(*(s32 *)(p + 0x2c)) + 0x10;
        r = pk(*(f32 *)(m + 0x30), *(f32 *)(m + 0x34), *(f32 *)(m + 0x38));
    }
    return r;
}
