#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0032a0f0(s32 a0, void *a1);

void av1_mz1_001d97f0(s32 a0) {
    s32 p = *(s32 *)PS2_PTR(a0 + 0x9c);
    if (*(s32 *)PS2_PTR(p + 0x380) != 0 && *(u8 *)PS2_PTR(a0 + 0x124) == 0) {
        ps2_u128 z;
        *(s32 *)PS2_PTR(a0 + 0x110) = 0;
        PS2_MMI_ZERO_NV(z);
        av1_fn_0032a0f0(*(s32 *)PS2_PTR(p + 0x380), &z);
    }
}
