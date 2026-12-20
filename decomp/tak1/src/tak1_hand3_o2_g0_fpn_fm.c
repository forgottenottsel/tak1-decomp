#include "ps2_vu0_mmi.h"

f32 func_001C2B28(f32 x, f32 y) {
    f32 d;
    d = __builtin_sqrtf(x * x + y * y);
    if (d > 1.0f) {
        d = 1.0f;
    }
    return d;
}
