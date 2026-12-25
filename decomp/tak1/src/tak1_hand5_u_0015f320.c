#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_fn_002be098(void);

void func_0015F320(u8 *a0) {
    u8 *p = av1_fn_002be098();
    u8 *tgt = *(u8 **)(a0 + 0xc8);
    ps2_u128 v1;
    ps2_u128 v3;
    ps2_u128 one;
    f32 d;

    v3 = PS2_LQ(p);
    PS2_VU0J_ONE(one);
    v1 = PS2_LQ(tgt + 0x40);
    PS2_VU0J_V3(sub, xyzw, v1, v1, v3);
    PS2_VU0J_V3(mul, xyzw, v1, v1, v1);
    PS2_VU0J_ADDAY_MADDZK(one, v1);
    PS2_VU0J_QMFC2(d, one);
    if (*(s32 *)(p + 0x14) == 0) {
        *(f32 *)(p + 0x10) = d;
    } else if (d < *(f32 *)(p + 0x10)) {
        *(f32 *)(p + 0x10) = d;
    } else {
        return;
    }
    *(u8 **)(p + 0x14) = tgt;
}
