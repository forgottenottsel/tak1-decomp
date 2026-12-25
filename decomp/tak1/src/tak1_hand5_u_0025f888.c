#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385298(s32, s32);
extern u8 av1_g_00428c40[];
extern u8 av1_g_00428ee8[];
extern u8 av1_g_00428ef0[];
extern u8 av1_g_00428ef8[];
extern u8 av1_g_00428f08[];

static __inline__ s32 is_zero_25f888(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r < 1e-7f;
}

/* Kind of a named entry, 0 when either of its two factors is zero; 4 is any name not in the list. */
s32 func_0025F888(s32 self, s32 e) {
    (void)self;
    if ((u8)is_zero_25f888(*(f32 *)PS2_PTR(e + 4))) return 0;
    if ((u8)is_zero_25f888(*(f32 *)PS2_PTR(e))) return 0;
    if (av1_fn_00385298(e + 8, PS2_ADDR(av1_g_00428ee8)) == 0) return 1;
    if (av1_fn_00385298(e + 8, PS2_ADDR(av1_g_00428ef0)) == 0) return 2;
    if (av1_fn_00385298(e + 8, PS2_ADDR(av1_g_00428c40)) == 0) return 3;
    if (av1_fn_00385298(e + 8, PS2_ADDR(av1_g_00428ef8)) != 0) {
        return av1_fn_00385298(e + 8, PS2_ADDR(av1_g_00428f08)) != 0 ? 0 : 5;
    }
    return 4;
}
