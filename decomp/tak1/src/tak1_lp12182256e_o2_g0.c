#include "ps2_vu0_mmi.h"

void func_0030BEB8(s32 a0, f32 f12) {
(void)a0;
(void)f12;
PS2_VU0_LQC2(vf1, 64, a0);
PS2_VU0_CTC2(((union { f32 f; s32 i; }){f12}).i, 21);
PS2_VU0_VNOP();
PS2_VU0_VI(add, y, vf1, vf0);
PS2_VU0_SQC2(vf1, 64, a0);
return;
}
