#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001E7C90(u8 *self, f32 a, f32 b) {
    ps2_u128 q;
    f32 z = 0.0f;
    PS2_MMI_PEXTLW_NV(q, z, z);
    PS2_MMI_PEXTLW_NV(q, b, q);
    *(ps2_u128 *)(*(u8 **)self + 0x90) = q;
    *(f32 *)(*(u8 **)self + 0x384) = a;
}
