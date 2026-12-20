#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

ps2_u128 func_00227D88(u8 *a, u8 *b, f32 t) {
    ps2_u128 r;
    PS2_VU0_TOK(k);
    PS2_VU0_LQC2_T(k, vf3, 0x0, a);
    PS2_VU0_LQC2_T(k, vf1, 0x0, b);
    PS2_VU0_QMTC2_T(k, vf2, t);
    PS2_VU0_V3_T(k, sub, xyzw, vf1, vf1, vf3);
    PS2_VU0_VBC_T(k, mul, x, xyzw, vf1, vf1, vf2);
    PS2_VU0_V3_T(k, add, xyzw, vf2, vf1, vf3);
    PS2_VU0_QMFC2_T(k, r, vf2);
    return r;
}
