#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_002bdfe0(u8 *a0, s32 a1, f32 f0);
extern u8 *func_002be098(void);

void func_00309AE0(u8 *a0, s32 a1) {
    u8 *p = func_002be098();
    u8 *tgt = *(u8 **)(a0 + 0xc8);
    ps2_u128 v1;
    ps2_u128 v2;
    ps2_u128 one;
    f32 d;

    PS2_VU0J_ONE(one);
    v1 = PS2_LQ(p + 0x40);
    v2 = PS2_LQ(tgt + 0x40);
    PS2_VU0J_V3(sub, xyzw, v1, v1, v2);
    PS2_VU0J_V3(mul, xyzw, v1, v1, v1);
    PS2_VU0J_ADDAY_MADDZK(one, v1);
    PS2_VU0J_QMFC2(d, one);
    func_002bdfe0(a0, a1, d);
}
