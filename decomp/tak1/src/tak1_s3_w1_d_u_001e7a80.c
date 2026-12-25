#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001E7A80(u8 **a0) {
    u8 *p = *a0;
    ps2_u128 z;
    PS2_MMI_ZERO_NV(z);
    *(ps2_u128 *)(p + 0x90) = z;
    *(f32 *)(*a0 + 0x384) = *(f32 *)((u8 *)a0 + 0xfcc);
}
