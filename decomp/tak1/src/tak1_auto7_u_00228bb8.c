#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040def8[];

u8 *func_00228BB8(u8 *a0)
{
    ps2_u128 q;
    s32 x;
    *(f32 *)(a0 + 0x20) = 0.0f;
    *(s32 *)(a0 + 0x0) = 0;
    x = *(s32 *)(a0 + 0x20);
    PS2_MMI_PEXTLW_NV(q, x, x);
    *(u8 **)(a0 + 0xc) = av1_g_0040def8;
    PS2_MMI_PEXTLW_NV(q, x, q);
    *(s32 *)(a0 + 0x4) = 0;
    *(ps2_u128 *)(a0 + 0x10) = q;
    *(s32 *)(a0 + 0x8) = 0;
    *(s32 *)(a0 + 0x24) = 0;
    return a0;
}
