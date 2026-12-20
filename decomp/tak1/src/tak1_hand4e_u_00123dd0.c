#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00123970(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_fn_00123990(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern u8 av1_g_00420b48[];

s32 func_00123DD0(s32 a0, s32 a1) {
s32 sum = 0;
s32 h;
for (h = av1_fn_00123970(a0, a1, PS2_ADDR(av1_g_00420b48), 0, 0, 1); h != 0;
     h = av1_fn_00123990(a0, a1, PS2_ADDR(av1_g_00420b48), 0, 0, 1, h)) {
sum += *(s32 *)PS2_PTR(h + 60);
}
return sum;
}
