#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void av1_g50_00252ed8(s32 a0) {
    if (*(f32 *)PS2_PTR(a0 + 0x18) != 0.0f ||
        *(f32 *)PS2_PTR(a0 + 0x1c) != 0.0f ||
        *(f32 *)PS2_PTR(a0 + 0x20) != 0.0f ||
        *(f32 *)PS2_PTR(a0 + 0x24) != 0.0f ||
        *(f32 *)PS2_PTR(a0 + 0x28) != 0.0f ||
        *(f32 *)PS2_PTR(a0 + 0x2c) != 0.0f) {
        *(u16 *)PS2_PTR(a0 + 0xe) |= 1;
    } else {
        *(u16 *)PS2_PTR(a0 + 0xe) &= ~1U;
    }
}
