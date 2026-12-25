#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern u8 av1_g_004442a8[];
extern void av1_fn_002c3920(void *a0, u32 a1, void *a2, void *a3, s32 a4);

struct Arg160EE8 {
    ps2_u128 v;
    f32 half_h;
    f32 h;
    f32 extra;
    u8 flag;
};

void func_00160EE8(void *a0, s32 a1) {
    struct Arg160EE8 arg;
    f32 x, y, z;
#if !defined(__mips__)
    arg.v = (ps2_u128){0};
#endif
    x = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(x, arg.v, x);
    y = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(y, arg.v, y);
    z = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(z, arg.v, z);
    arg.h = av1_fn_002be0f8(a0, a1);
    arg.half_h = arg.h * 0.5f;
    arg.extra = av1_fn_002be0f8(a0, a1);
    arg.flag = 0;
    av1_fn_002c3920(av1_g_004442a8, 0x30016, &arg, a0, 0);
}
