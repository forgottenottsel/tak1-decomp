#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0023e978(s32 a0, s32 a1);

void func_00364420(u8 *a0, s32 a1) {
    u32 i;
    av1_fn_0023e978(*(s32 *)(a0 + 4), 6);
    for (i = 0U; i < *(u32 *)(a0 + 0xc); i++) {
        av1_fn_0023e978(i * 0x5c + *(s32 *)(a0 + 8) + 4, a1);
    }
}
