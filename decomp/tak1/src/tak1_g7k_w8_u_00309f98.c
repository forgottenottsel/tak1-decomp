#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 func_002be0f8(void *a0, s32 a1);
extern f32 func_0037cdc8(f32 a, f32 b);
extern void func_002bdfe0(void *a0, s32 a1, f32 f0);
extern f32 g_0042b840;
extern f32 g_0042b844;

void func_00309F98(void *a0, s32 a1) {
    f32 x;
    f32 z;
    u8 *obj;
    ps2_u128 v1;
    ps2_u128 v2;
    ps2_u128 v3;
    ps2_u128 q;
    f32 rx;
    f32 rz;
    f32 cur;
    f32 diff;

    z = func_002be0f8(a0, a1);
    x = func_002be0f8(a0, a1);
    obj = *(u8 **)((u8 *)a0 + 0xc8);

    PS2_VU0J_QMTC2(v1, x);
    v3 = PS2_LQ(obj + 0x40);
    PS2_VU0J_QMTC2(v2, z);
    PS2_VU0J_VBC(sub, x, x, v1, v1, v3);
    PS2_VU0J_VBC(sub, z, x, v2, v2, v3);
    PS2_VU0J_QMFC2(rz, v2);
    PS2_VU0J_QMFC2(rx, v1);

    diff = func_0037cdc8(rx, rz);
    q = PS2_LQ(obj + 0x2c0);
    PS2_MMI_PROT3W_W1_NV(cur, q);
    diff = diff - cur;

    if (diff > 1000.0f || diff < -1000.0f) {
        diff = 0.0f;
    }
    while (diff < -g_0042b840) {
        diff = diff + g_0042b844;
    }
    while (diff > g_0042b840) {
        diff = diff - g_0042b844;
    }
    func_002bdfe0(a0, a1, diff);
}
