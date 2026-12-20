#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040de50[];

u8 *func_00229600(u8 *a0)
{
    ps2_u128 q;
    s32 x;
    *(f32 *)(a0 + 0x10) = 0.0f;
    x = *(s32 *)(a0 + 0x10);
    PS2_MMI_PEXTLW_NV(q, x, x);
    *(u8 **)(a0 + 0xc) = av1_g_0040de50;
    PS2_MMI_PEXTLW_NV(q, x, q);
    *(f32 *)(a0 + 0x18) = 1.0f;
    *(ps2_u128 *)(a0 + 0x20) = q;
    *(s32 *)(a0 + 0x0) = 0;
    *(s32 *)(a0 + 0x4) = 0;
    *(s32 *)(a0 + 0x8) = 0;
    *(s32 *)(a0 + 0x14) = 0;
    *(s32 *)(a0 + 0x1c) = 0;
    return a0;
}
