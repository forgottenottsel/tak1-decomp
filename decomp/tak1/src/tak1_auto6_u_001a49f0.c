#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Advance a 0..1 parameter at +0x74 by f12 / rate(+0xd0), clamped with max.s/min.s. */
f32 func_001A49F0(u8 *a0, f32 f12)
{
    f32 v = *(f32 *)(a0 + 0x74) + f12 / *(f32 *)(a0 + 0xd0);
    f32 hi = 1.0f;
    f32 lo = 0.0f;

    PS2_FPU_MAX_S(lo, v, lo);
    PS2_FPU_MIN_S(hi, lo, hi);
    *(f32 *)(a0 + 0x74) = hi;
    return v;
}
