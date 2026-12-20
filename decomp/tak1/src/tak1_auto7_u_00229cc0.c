#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040dde0[];
extern void av1_fn_00229f38(u8 *obj);

u8 *func_00229CC0(u8 *a0)
{
    *(s32 *)(a0 + 0x0) = 0;
    *(s32 *)(a0 + 0x4) = 0;
    *(s32 *)(a0 + 0x8) = 0;
    *(s32 *)(a0 + 0x40) = 0;
    *(u8 **)(a0 + 0xc) = av1_g_0040dde0;
    av1_fn_00229f38(a0);
    {
        ps2_u128 a;
        ps2_u128 b;
        f32 x = -10.0f;
        f32 y = -7.0f;
        f32 z = 0.0f;
        f32 t = 10.0f;
        PS2_MMI_PEXTLW_NV(a, x, z);
        PS2_MMI_PEXTLW_NV(b, y, z);
        PS2_MMI_PEXTLW_NV(a, t, a);
        PS2_MMI_PEXTLW_NV(b, t, b);
        *(ps2_u128 *)(a0 + 0x10) = a;
        *(ps2_u128 *)(a0 + 0x20) = a;
        *(ps2_u128 *)(a0 + 0x30) = b;
    }
    return a0;
}
