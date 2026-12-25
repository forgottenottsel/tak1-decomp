#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_0032F8C8(u8 *a0) {
    ps2_u128 v = *(ps2_u128 *)(a0 + 0x2b0);
    f32 vx, vy, vz;
    f32 rx, ry, rz;
    f32 *m = (f32 *)(a0 + 0x50);
    ps2_u128 base_v;
    ps2_u128 tmp, res;

    PS2_MMI_W0_F(vx, v);
    PS2_MMI_PROT3W_W1_NV(vy, v);
    PS2_MMI_PEXTUW_Z_W2_NV(vz, v);

    rx = vx * m[0] + vy * m[3] + vz * m[6];
    ry = vx * m[1] + vy * m[4] + vz * m[7];
    rz = vx * m[2] + vy * m[5] + vz * m[8];

    base_v = *(ps2_u128 *)(a0 + 0x40);

    PS2_MMI_PEXTLW_NV(tmp, rz, rx);
    PS2_MMI_PEXTLW_NV(tmp, ry, tmp);
    PS2_VU0J_V3(add, xyzw, res, tmp, base_v);
    *(ps2_u128 *)(a0 + 0x2a0) = res;
}
