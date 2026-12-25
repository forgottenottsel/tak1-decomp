#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern s32 av1_gp_00421f38;
extern u8 *av1_fn_00136bf8(s32 a0, ps2_u128 a1, void *a2);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f12);
extern void av1_fn_002be098(void);
extern f32 av1_fn_0037cdc8(f32 f12, f32 f13);

void func_00174700(s32 a0, s32 a1) {
    u8 *s1 = (u8 *)PS2_PTR(a0);
    s32 s2 = a1;
    u8 *s0;
    u8 *res;
    ps2_u128 sp0;

    av1_fn_002be098();
    s0 = *(u8 **)(s1 + 0xc8);
    res = av1_fn_00136bf8(av1_gp_00421f38, PS2_LQ(s0 + 0x40), &sp0);
    if (res != 0) {
        ps2_u128 v2 = PS2_LQ(res + 0x40);
        ps2_u128 v1 = PS2_LQ(s0 + 0x40);
        ps2_u128 d;
        f32 x;
        f32 z;
        f32 ang;

        PS2_VU0J_V3(sub, xyzw, d, v2, v1);
        PS2_VU0J_QMFC2(d, d);
        PS2_MMI_PEXTUW_Z_W2_NV(z, d);
        PS2_MMI_W0_F(x, d);
        ang = av1_fn_0037cdc8(x, z);
        if (ang > 1000.0f || ang < -1000.0f) {
            ang = 0.0f;
        }
        while (ang < -av1_g_0042b840) {
            ang += av1_g_0042b844;
        }
        while (ang > av1_g_0042b840) {
            ang -= av1_g_0042b844;
        }
    }
    av1_fn_002bdfe0(a0, s2, 0.0f);
}
