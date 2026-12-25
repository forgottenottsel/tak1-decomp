#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern f32 av1_fn_0037cdc8(f32 x, f32 z);
extern void av1_fn_002bdf98(void *a0, s32 a1, s32 a2);

void func_00162D18(u8 *a0, s32 a1) {
    f32 z = av1_fn_002be0f8(a0, a1);
    f32 x = av1_fn_002be0f8(a0, a1);
    u8 *s0 = *(u8 **)(a0 + 0xc8);
    ps2_u128 v1, v2, pos;
    f32 dx, dz, ang, ry, diff;
    PS2_VU0J_QMTC2(v1, x);
    pos = PS2_LQ(s0 + 0x40);
    PS2_VU0J_QMTC2(v2, z);
    PS2_VU0J_VBC(sub, x, x, v1, v1, pos);
    PS2_VU0J_VBC(sub, z, x, v2, v2, pos);
    PS2_VU0J_QMFC2(dx, v1);
    PS2_VU0J_QMFC2(dz, v2);
    ang = av1_fn_0037cdc8(dx, dz);
    PS2_MMI_PROT3W_W1_NV(ry, PS2_LQ(s0 + 0x2c0));
    diff = ang - ry;
    if (diff > 1000.0f || diff < -1000.0f) {
        diff = 0.0f;
    }
    while (diff < -av1_g_0042b840) {
        diff += av1_g_0042b844;
    }
    while (diff > av1_g_0042b840) {
        diff -= av1_g_0042b844;
    }
    if (diff < 0.0f) {
        av1_fn_002bdf98(a0, a1, 1);
    } else {
        av1_fn_002bdf98(a0, a1, 0);
    }
}
