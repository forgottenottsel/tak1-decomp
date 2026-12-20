#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_002F7788(u8 *a0) {
    s32 i = 0;
    if (i < *(s32 *)(a0 + 0x8)) {
        ps2_u128 z = PS2_U128_ZERO;
        do {
            *(ps2_u128 *)(*(u8 **)(a0 + 0x54) + i * 0x90 + 0x60) = z;
            i++;
        } while (i < *(s32 *)(a0 + 0x8));
    }
    if (*(u8 **)(a0 + 0x50) != 0) {
        func_002F7788(*(u8 **)(a0 + 0x50));
    }
}
