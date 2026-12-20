#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 a, f32 b);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_00306960(s32 a0, s32 a1) {
    s32 e = *(s32 *)PS2_PTR(a0 + 0xc8) + 0x4a0;
    s32 o = *(s32 *)PS2_PTR(e + 4);
    s32 vt = *(s32 *)PS2_PTR(o + 0x14);
    ps2_u128 q = PS2_CALLFN(ps2_u128, (s32, f32), *(s32 *)PS2_PTR(vt + 0x1c))(o + *(s16 *)PS2_PTR(vt + 0x18),
                                                                          *(f32 *)PS2_PTR(e + 0x10));
    f32 x;
    f32 z;
    PS2_MMI_W0_F(x, q);
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    av1_fn_002bdfe0(a0, a1, av1_fn_0037cdc8(x, z));
}
