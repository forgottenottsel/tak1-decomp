#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s64 av1_fn_0033f558(s32 a0);

static __inline__ s32 z_345628(s32 v) { return v == 0; }

s64 func_00345628(s32 a0) {
    s64 r = 0;
    if (av1_fn_0033f558(a0) != 0 && *(s32 *)PS2_PTR(a0 + 0x1ec) == 0) r = z_345628(*(s32 *)PS2_PTR(a0 + 0x1f4));
    return r;
}
