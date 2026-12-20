#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

s32 func_00267DF8(s32 a0, u8 *a1, f32 x)
{
    f32 v;
    f32 t;
    s32 r;
    (void)a0;
    if (a1 == 0) {
        return 0;
    }
    v = *(f32 *)(a1 + 0x164);
    if (v == 0.0f) {
        return 0;
    }
    { f32 s; PS2_FPU_SQRT_S(s, v); v = s; }
    r = 1;
    t = x * v;
    {
        f32 one = 1.0f;
        f32 d = v - t;
        *(f32 *)(a1 + 0x170) = t;
        *(f32 *)(a1 + 0x174) = one / d;
    }
    return r;
}
