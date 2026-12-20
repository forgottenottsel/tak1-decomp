#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
void *func_00283900(void *a0, f32 x, f32 y, f32 z) {
    ps2_u128 t;
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(q, y, t);
    PS2_SQ(a0, q);
    return a0;
}
