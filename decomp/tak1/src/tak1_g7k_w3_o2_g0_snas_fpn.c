#include "ps2_types.h"

extern void av1_fn_00202b48(u8 *a0, f32 f12);

void func_001FF3E0(u8 *a0, f32 f12) {
    f32 t;
    u32 flags;

    t = *(f32 *)(*(u8 **)(a0 + 0x9c) + 0x58) * f12;
    flags = *(u32 *)(a0 + 0x170);
    if ((flags & 2) != 0) {
        *(f32 *)(a0 + 0x178) = (*(f32 *)(a0 + 0x178) + t * *(f32 *)(a0 + 0x130)) / (t + 1.0f);
    } else if ((flags & 1) != 0) {
        *(f32 *)(a0 + 0x178) = (*(f32 *)(a0 + 0x178) + t * *(f32 *)(a0 + 0x12c)) / (t + 1.0f);
    } else {
        *(f32 *)(a0 + 0x178) = *(f32 *)(a0 + 0x178) / (t + 1.0f);
    }
    *(f32 *)(a0 + 0x17c) -= f12;
    *(f32 *)(a0 + 0xa4) -= f12;
    av1_fn_00202b48(*(u8 **)(a0 + 0x9c), f12);
}
