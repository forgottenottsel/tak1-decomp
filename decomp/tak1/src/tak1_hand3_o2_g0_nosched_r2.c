#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028e020(s32, s32);
extern void av1_fn_002e8de8(s32, s32);
extern void av1_fn_003239f8(s32);

void func_00299F78(s32 a0, s32 a1) {
    s32 i;
    s32 done;
done = 0; i = 1; do { if (done) { *(s32 *)PS2_PTR(a0) = 0; } else { *(s32 *)PS2_PTR(a0) = av1_fn_0028e020(a1, *(s32 *)PS2_PTR(a0)); } if (*(f32 *)PS2_PTR(a0 + 8) == 10000000.0f) done = 1; i--; a0 += 4; } while (i >= 0);
}
