#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00428c38[];

void func_0025E420(void *a0, u8 *a1)
{
    ps2_u128 q;
    f32 one = 1.0f;
    f32 w;
    (void)a0;
    w = 0.0f;
    PS2_MMI_PEXTLW_NV(q, w, w);
    *(f32 *)(a1 + 0x48) = one;
    *(f32 *)(a1 + 0x4c) = one;
    w = one;
    PS2_MMI_PEXTLW_NV(q, w, q);
    *(s32 *)(a1 + 0x50) = *(s32 *)av1_g_00428c38;
    *(u16 *)(a1 + 0x54) = *(u16 *)(av1_g_00428c38 + 4);
    *(ps2_u128 *)(a1 + 0x70) = q;
}
