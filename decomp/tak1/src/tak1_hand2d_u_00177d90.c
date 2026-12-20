#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(void);
extern u8 av1_g_00424060[];
extern s32 av1_fn_002be530(s32 a0, s32 a1, s32 a2);
extern u8 av1_g_00424070[];
extern f32 av1_gp_0042c9b0;
extern f32 av1_gp_0042c9b4;
extern f32 av1_gp_0042c9b8;

void func_00177D90(s32 a0, s32 a1) {
    s32 o = av1_fn_002be098();
    s32 is4 = av1_fn_002be530(a0, a1, PS2_ADDR(av1_g_00424060)) == 4;
    s32 empty = av1_fn_002be530(a0, a1, PS2_ADDR(av1_g_00424070)) == 0;
    if (is4 && empty) {
        *(f32 *)PS2_PTR(o + 0xc) = av1_gp_0042c9b0;
        *(f32 *)PS2_PTR(o + 0x10) = av1_gp_0042c9b4;
        *(f32 *)PS2_PTR(o + 0x14) = av1_gp_0042c9b8;
    } else {
        f32 big = 1e10f;
        *(f32 *)PS2_PTR(o + 0xc) = big;
        *(f32 *)PS2_PTR(o + 0x10) = big;
        *(f32 *)PS2_PTR(o + 0x14) = big;
    }
}
