#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00298c70(s32 a0, s32 a1);
extern void av1_fn_002889f0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);

static __inline__ s32 cnt_15a010(s32 v) { return *(s32 *)PS2_PTR(v + 4); }

void func_0015A010(s32 a0, s32 a1) {
s32 i;
for (i = 0; i < cnt_15a010(a0 + 1400); i++) {
s32 *e = (s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 1400)) + i;
s32 r = av1_fn_00298c70(*(s32 *)PS2_PTR(*e + 360), a1);
av1_fn_002889f0(a0, *e, r, 64, 1, 0, 0);
}
}
