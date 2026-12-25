#include "ps2_types.h"

extern f32 av1_fn_002c5f68(u8 *a0, f32 f12);
extern f32 av1_gp_0042b844;
extern u8 *av1_g_00440dcc[];
extern u8 av1_g_0042cda0[8];

s32 func_002A8AA0(f32 f12, f32 f13, u32 a0, s32 a1) {
    u8 *p = av1_g_00440dcc[0] + (a0 & 0xffffU) * 0x130;

    if (*(u32 *)p != a0) {
        return 0;
    }
    *(f32 *)(p + 0x84) = av1_fn_002c5f68(av1_g_0042cda0, av1_gp_0042b844);
    *(f32 *)(p + 0x80) = f12;
    *(f32 *)(p + 0x88) = f13;
    *(s32 *)(p + 0xbc) = a1;
    return 1;
}
