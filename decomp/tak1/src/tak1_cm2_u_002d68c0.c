#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ s32 nz_2d68c0(s32 v) { return v != 0; }

s64 func_002D68C0(s32 a0) {
    s64 r = 0;
    if (*(u8 *)PS2_PTR(a0 + 0x17) != 0 && *(u8 *)PS2_PTR(a0 + 0x19) != 0 && *(u8 *)PS2_PTR(a0 + 0x1b) != 0)
        r = nz_2d68c0(*(u8 *)PS2_PTR(a0 + 0x1d));
    return r;
}
