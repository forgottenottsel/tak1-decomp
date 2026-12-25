#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

ps2_u128 func_0020F430(u8 *a0, ps2_u128 v) {
    f32 vx, vy, vz;
    f32 rx, ry, rz;
    f32 *m = (f32 *)(a0 + 0x520);
    ps2_u128 base_v;
    ps2_u128 d, tmp;

    base_v = *(ps2_u128 *)(a0 + 0x510);
    PS2_VU0J_V3(sub, xyzw, d, v, base_v);

    PS2_MMI_W0_F(vx, d);
    PS2_MMI_PROT3W_W1_NV(vy, d);
    PS2_MMI_PEXTUW_Z_W2_NV(vz, d);

    rx = vx * m[0] + vy * m[1] + vz * m[2];
    ry = vx * m[3] + vy * m[4] + vz * m[5];
    rz = vx * m[6] + vy * m[7] + vz * m[8];

    PS2_MMI_PEXTLW_NV(tmp, rz, rx);
    PS2_MMI_PEXTLW_NV(tmp, ry, tmp);
    return tmp;
}
