#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(u8 *self, s32 idx);
extern void av1_fn_002bdfe0(u8 *self, s32 idx, f32 f0);

void func_0030AD90(u8 *self, s32 idx) {
    f32 v[2];
    f32 r;
    v[0] = av1_fn_002be0f8(self, idx);
    v[1] = av1_fn_002be0f8(self, idx);
    PS2_FPU_SQRT_S(r, v[0] * v[0] + v[1] * v[1]);
    av1_fn_002bdfe0(self, idx, r);
}
