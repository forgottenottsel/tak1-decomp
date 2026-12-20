#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

ps2_u128 func_001CDE10(s32 *a0) {
    u8 *b = (u8 *)PS2_PTR(*a0) + 0x50;
    ps2_u128 t;
    f32 x = *(f32 *)(b + 0x0);
    f32 z = *(f32 *)(b + 0x8);
    f32 y = *(f32 *)(b + 0x4);
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
