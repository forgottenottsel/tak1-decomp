#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002dea20(s32 a0, s32 a1, void *a2);

static __inline__ ps2_u128 mk(s32 x, s32 y)
{
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, y, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}

void func_002DE9F0(s32 a0, s32 a1) {
    ps2_u128 q = mk(0, 0);
    av1_fn_002dea20(a0, a1, &q);
}
