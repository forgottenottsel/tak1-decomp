#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;

void func_001E7AA0(u8 *a0, f32 f12) {
    f32 z = 0.0f;
    f32 v = *(f32 *)(a0 + 0xfd0);
    ps2_u128 q;
    f32 ang;

    PS2_MMI_PEXTLW_NV(q, z, z);
    PS2_MMI_PEXTLW_NV(q, v, q);
    PS2_SQ(PS2_PTR(*(s32 *)a0 + 0x90), q);

    ang = *(f32 *)PS2_PTR(*(s32 *)a0 + 0x388) + *(f32 *)(a0 + 0xfd0) * f12;
    if (ang > 1000.0f || ang < -1000.0f) {
        ang = 0.0f;
    }
    while (ang < -av1_g_0042b840) {
        ang += av1_g_0042b844;
    }
    while (ang > av1_g_0042b840) {
        ang -= av1_g_0042b844;
    }
    *(f32 *)PS2_PTR(*(s32 *)a0 + 0x384) = ang;
}
