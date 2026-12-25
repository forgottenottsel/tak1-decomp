/* Actor movement: weighted averages. */
#include "ps2_types.h"

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}

/* Returns the average of two values with the given weights, or 0 when the weights add up to nothing. */
f32 func_002077C0(f32 a, f32 b, f32 weight_a, f32 weight_b) {
    f32 total = weight_a + weight_b;
    f32 sum = a * weight_a + b * weight_b;

    if (division_overflows(sum, total)) return 0.0f;
    return sum / total;
}
