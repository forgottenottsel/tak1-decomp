#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_0017BAD0(s32 a0, s32 a1) {
    s32 p = *(s32 *)PS2_PTR(a0 + 0xc8) + 0x50;
    f32 z = *(f32 *)PS2_PTR(p + 0x20);
    f32 x = *(f32 *)PS2_PTR(p + 0x18);
    f32 y = *(f32 *)PS2_PTR(p + 0x1c);
    ps2_u128 q;
    f32 v;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    PS2_MMI_W0_F(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
}
