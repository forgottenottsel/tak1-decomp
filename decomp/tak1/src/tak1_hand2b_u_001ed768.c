#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0029c5e0(s32, s32, s32, f32);
extern s32 av1_fn_002dcde0(s32, s32);
extern u8 av1_g_003f9bc0[];
extern u8 av1_g_00426c80[];
extern u8 av1_g_00426c88[];

void func_001ED768(s32 a0) {
    s32 d;
    d = av1_fn_002dcde0(*(s32 *)PS2_PTR(a0), PS2_ADDR(av1_g_00426c80));
    if (d != 0 && *(s32 *)PS2_PTR(a0 + 4436) == 0) {
        *(s32 *)PS2_PTR(a0 + 4436) = av1_fn_0029c5e0(PS2_ADDR(av1_g_003f9bc0), *(s32 *)PS2_PTR(a0), d, 0.0f);
    }
    d = av1_fn_002dcde0(*(s32 *)PS2_PTR(a0), PS2_ADDR(av1_g_00426c88));
    if (d != 0 && *(s32 *)PS2_PTR(a0 + 4440) == 0) {
        *(s32 *)PS2_PTR(a0 + 4440) = av1_fn_0029c5e0(PS2_ADDR(av1_g_003f9bc0), *(s32 *)PS2_PTR(a0), d, 0.0f);
    }
}
