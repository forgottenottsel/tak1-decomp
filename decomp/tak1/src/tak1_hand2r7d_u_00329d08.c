#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_003290d8(void *a0, f32 f12);

void func_00329D08(void *a0, f32 f12) {
    f32 r;
    PS2_VU0_QMTC2(vf1, f12);
    PS2_VU0_LQC2(vf2, 0x2c0, a0);
    PS2_VU0_VBC(add, y, x, vf1, vf1, vf2);
    PS2_VU0_QMFC2(r, vf1);
    av1_fn_003290d8(a0, r);
}
