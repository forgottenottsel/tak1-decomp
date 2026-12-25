#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_0016F128(s32 a0, s32 a1) {
s32 p = av1_fn_002be098(a0, a1);
ps2_u128 hi = PS2_LQ_FLOOR(PS2_PTR(p + 16));
ps2_u128 lo;
ps2_u128 q;
f32 x;
f32 y;
f32 z;
f32 w;
PS2_MMI_MTSAB(p, 0);
lo = PS2_LQ_FLOOR(PS2_PTR(p));
PS2_MMI_QFSRV_NV(lo, hi, lo);
q = lo;
PS2_MMI_W0_F(x, q);
av1_fn_002bdfe0(a0, a1, x);
PS2_MMI_PROT3W_W1_NV(y, q);
av1_fn_002bdfe0(a0, a1, y);
PS2_MMI_PEXTUW_Z_W2_NV(z, q);
av1_fn_002bdfe0(a0, a1, z);
PS2_MMI_PEXTUW_Z_W2_NV(q, q);
PS2_MMI_PEXTUW_Z_W2_NV(w, q);
av1_fn_002bdfe0(a0, a1, w);
}
