#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;

void func_003284A0(u8 *a0, f32 f12) {
    ps2_u128 q;
    if (f12 > 1000.0f || f12 < -1000.0f) {
        f12 = 0.0f;
    }
    while (f12 < -av1_g_0042b840) {
        f12 += av1_g_0042b844;
    }
    while (f12 > av1_g_0042b840) {
        f12 -= av1_g_0042b844;
    }
    q = PS2_LQ(a0 + 0x2c0);
    PS2_VU0J_SETI_K(x, q, f12);
    *(ps2_u128 *)(a0 + 0x2c0) = q;
    a0[0x274] = 1;
}
