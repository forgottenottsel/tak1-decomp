#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);
extern f32 av1_gp_0042b840;
extern f32 av1_gp_0042b844;

void func_0030A9A0(s32 a0, s32 a1) {
f32 a = av1_fn_002be0f8(a0, a1);
f32 v = av1_fn_002be0f8(a0, a1) - a;
if (v > 1000.0f || v < -1000.0f) {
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
