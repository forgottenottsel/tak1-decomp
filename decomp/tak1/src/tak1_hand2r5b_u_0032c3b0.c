#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_0032C3B0(s32 a0, s32 a1, s32 a2) {
    ps2_u128 q;
    f32 v;
    u8 r = 0;
    f32 zero;
    q = PS2_LQ(PS2_PTR(a1));
    *(u8 *)PS2_PTR(a0 + 0x282) = a2;
    PS2_COPY_QWORD(PS2_PTR(a0 + 0x350), &q);
    zero = 0.0f;
    q = PS2_LQ(PS2_PTR(a1));
    PS2_MMI_W0_F(v, q);
    if (v != 0.0f) {
        r = 1;
    } else {
        PS2_MMI_PROT3W_W1_NV(v, q);
        if (v != zero) {
            r = 1;
        } else {
            PS2_MMI_PEXTUW_Z_W2_NV(v, q);
            if (v != zero) r = 1;
        }
    }
    *(u8 *)PS2_PTR(a0 + 0x281) = r;
}
