#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_00329FD0(u8 *a0, f32 f12) {
    ps2_u128 q = PS2_LQ(a0 + 0x2e0);
    ps2_u128 q2;
    f32 x, y, z;
    u8 res = 0;
    PS2_VU0J_SETI_K(y, q, 0.0f);
    q2 = PS2_LQ(a0 + 0x90);
    PS2_VU0J_SETI_K(y, q2, f12);
    PS2_VU0J_SQC2(q2, 0x90, a0);
    *(ps2_u128 *)(a0 + 0x2e0) = q;
    PS2_MMI_W0_F(x, q);
    if (x == 0.0f) {
        PS2_MMI_PROT3W_W1_NV(y, q);
        if (y != 0.0f) {
            res = 1;
        } else {
            PS2_MMI_PEXTUW_Z_W2_NV(z, q);
            if (z != 0.0f) {
                res = 1;
            }
        }
    } else {
        res = 1;
    }
    a0[0x278] = res;
}
