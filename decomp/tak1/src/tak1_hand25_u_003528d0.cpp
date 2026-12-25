#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern "C" bool func_003528D0(s32 a, s32 b, bool limited, f32 value, f32 limit) {
    (void)a;
    (void)b;
    if (!limited) return true;
    return limit < value;
}
