#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern f32 av1_g_0042b860;
f32 func_00298200(f32 deg) {
    f32 r;
    deg = deg * av1_g_0042b860;
    PS2_VU0_QMTC2(vf1, deg);
    PS2_VU0_VCALLMS(0xb0);
    PS2_VU0_QMFC2_I(r, vf2);
    return r * r;
}
