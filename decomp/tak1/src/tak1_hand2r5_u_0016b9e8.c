#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_0018f860(s32 a0, s32 *a1, ps2_u128 *a2, ps2_u128 *a3, ps2_u128 *a4);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_0016B9E8(s32 a0, s32 a1) {
    s32 r;
    ps2_u128 p;
    ps2_u128 d;
    ps2_u128 e;
    f32 v;
    s32 o = av1_fn_002be098(a0, a1);
    r = 0;
    av1_fn_0018f860(o, &r, &p, &d, &e);
    av1_fn_002bdf98(a0, a1, r);
    PS2_MMI_W0_F(v, p);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, p);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, p);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_W0_F(v, d);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, d);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, d);
    av1_fn_002bdfe0(a0, a1, v);
}
