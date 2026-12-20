#include "ps2_types.h"

extern void av1_fn_00224310(u8 *a0, u8 *a1, f32 f0, f32 f1);

void av1_g50_001b1e90(u8 *a0, u8 *a1, f32 f0, f32 f1) {
    *(f32 *)(a0 + 0x1d4) = f1;
    av1_fn_00224310(a0, a1, f0, f1);
}
