#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern ps2_u128 av1_gp_0042ce20;
void func_002D6528(void *a0, s32 a1) {
    if (a1 == 0xffff && a0 != 0) {
        s32 z = 0;
        ps2_u128 q;
        PS2_MMI_PEXTLW_NV(q, z, z);
        PS2_MMI_PEXTLW_NV(q, z, q);
        av1_gp_0042ce20 = q;
    }
}
