#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_0032ba48(s32 a0, s32 *a1, s32 *a2, s32 *a3, ps2_u128 *t0, ps2_u128 *t1, ps2_u128 *t2,
                            ps2_u128 *t3);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_0016E350(s32 a0, s32 a1) {
    struct {
        s32 r;
        s32 b;
        s32 c;
        s32 pad;
        ps2_u128 p;
        ps2_u128 d;
        ps2_u128 e;
        ps2_u128 g;
    } l;
    f32 v;
    av1_fn_0032ba48(av1_fn_002be098(a0, a1), &l.r, &l.b, &l.c, &l.p, &l.d, &l.e, &l.g);
    av1_fn_002bdf98(a0, a1, l.r);
    av1_fn_002bdf98(a0, a1, *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(l.r)));
    PS2_MMI_W0_F(v, l.p);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, l.p);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, l.p);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_W0_F(v, l.d);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, l.d);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, l.d);
    av1_fn_002bdfe0(a0, a1, v);
}
