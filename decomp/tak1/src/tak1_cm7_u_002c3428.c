#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002c32b0(s32 self);
extern s32 av1_gp_0042b988;

static __inline__ s32 in(s32 a0) {
    return *(s32 *)PS2_PTR(av1_gp_0042b988 + 0x148) == 0 || *(u8 *)PS2_PTR(a0 + 0xc) != 0;
}

u8 func_002C3428(s32 a0, s32 a1, s32 a2) {
    if (a1 == 0) return av1_fn_002c32b0(a0) ^ 1;
    if (a1 == 1) {
        if (a2 == 0) return 1;
        return in(a0);
    }
    { if (a1 == 2) return 1; return 0; }
}
