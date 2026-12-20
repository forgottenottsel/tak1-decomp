#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ s32 z_33f558(s32 v) { return v == 0; }

s64 func_0033F558(s32 a0) {
    s64 r = 0;
    if (*(s32 *)PS2_PTR(a0 + 0x178) == 0) r = z_33f558(*(s32 *)PS2_PTR(a0 + 0x180));
    return r;
}
