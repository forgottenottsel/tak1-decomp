#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern s32 av1_fn_002be150(s32 a0, s32 a1, u8 *out);
extern s32 av1_fn_002dcd88(s32 a0, s32 a1, u8 *out);
extern ps2_u128 av1_fn_002dd218(s32 self, s32 idx);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);
extern void av1_fn_0021d348(s32 a0);

void func_003056A0(s32 a0, s32 a1) {
    u8 b[2];
    s32 h = av1_fn_002be150(a0, a1, &b[0]);
    s32 o = av1_fn_002be098(a0, a1);
    ps2_u128 q;
    f32 v;
    av1_fn_002dcd88(o, h, &b[1]);
    q = av1_fn_002dd218(o, b[1]);
    PS2_MMI_W0_F(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    if (b[0] != 0 && h != 0) {
        av1_fn_0021d348(h);
    }
}
