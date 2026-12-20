#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);
extern f32 av1_gp_0042b840;
extern f32 av1_gp_0042b844;

void func_00304668(s32 a0, s32 a1) {
f32 r = av1_fn_002be0f8(a0, a1);
f32 v;
f32 hi = 1000.0f;
ps2_u128 q = *(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 200) + 704);
f32 w;
PS2_MMI_PROT3W_W1(w, q);
v = r - w;
if (v > hi || v < -1000.0f) {
v = 0.0f;
}
while (v < -av1_gp_0042b840) {
v += av1_gp_0042b844;
}
while (av1_gp_0042b840 < v) {
v -= av1_gp_0042b844;
}
av1_fn_002bdfe0(a0, a1, v);
}
