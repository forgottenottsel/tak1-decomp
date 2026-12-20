#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_003696e0(s32 a0, s32 block);
extern u32 av1_g_0042cff0[];
s32 func_00369640(s32 a0)
{
    u32 end = *(volatile u32 *)PS2_PTR(0x10000000U) + av1_g_0042cff0[0];
    while (*(volatile u32 *)PS2_PTR(0x10000000U) < end) {
        av1_fn_003696e0(a0, 0);
    }
    return 1;
}
