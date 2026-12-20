#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern f32 av1_fn_002d27d0(s32 p0);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_003068A8(s32 a0, s32 a1) {
    f32 f = av1_fn_002be0f8(a0, a1);
    s32 o = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0xc8) + 0x4a4);
    s32 e = *(s32 *)PS2_PTR(o + 0x14) + 0x10;
    ps2_u128 q = PS2_CALLFN(ps2_u128, (s32, f32), *(s32 *)PS2_PTR(e + 4))(o + *(s16 *)PS2_PTR(e),
                                                                      f * av1_fn_002d27d0(o));
    f32 v;
    PS2_MMI_W0_F(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
}
