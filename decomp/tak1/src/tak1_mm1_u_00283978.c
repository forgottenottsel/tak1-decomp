#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00381908(s32 a0, s32 a1, s32 a2);

void av1_mm1_00283978(s32 a0, s32 a1) {
    s32 n;
    PS2_MMI_PMINW_NV(n, 20, 32);
    av1_fn_00381908(*(s32 *)PS2_PTR(a1 + 0x94) + 0x20, a0 + 0x2c, n);
}
