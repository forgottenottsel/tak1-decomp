#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001ffbc8(u8 *a0);

void func_001FFA18(u8 *a0) {
    u8 *p = *(u8 **)a0;
    ps2_u128 v = *(ps2_u128 *)(a0 + 0x160);
    f32 vx, vy, vz;
    f32 rx, ry, rz;
    f32 *m = (f32 *)(p + 0x50);
    ps2_u128 base_v;
    ps2_u128 tmp, res;

    PS2_MMI_W0_F(vx, v);
    PS2_MMI_PROT3W_W1_NV(vy, v);
    PS2_MMI_PEXTUW_Z_W2_NV(vz, v);

    rx = vx * m[0] + vy * m[3] + vz * m[6];
    ry = vx * m[1] + vy * m[4] + vz * m[7];
    rz = vx * m[2] + vy * m[5] + vz * m[8];

    base_v = *(ps2_u128 *)(p + 0x80);

    PS2_MMI_PEXTLW_NV(tmp, rz, rx);
    PS2_MMI_PEXTLW_NV(tmp, ry, tmp);
    PS2_VU0J_V3(add, xyzw, res, base_v, tmp);
    *(ps2_u128 *)(p + 0x80) = res;
    a0[0xa0] = 0;
    av1_fn_001ffbc8(a0);
}
