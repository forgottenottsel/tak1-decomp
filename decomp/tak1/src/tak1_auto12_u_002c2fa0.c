#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00411010[];

u8 *func_002C2FA0(u8 *a0, s32 a1) {
    f32 one = 1.0f;
    f32 v;
    *(u8 **)(a0 + 0x18) = av1_g_00411010;
    *(s32 *)(a0 + 0x0) = a1;
    PS2_FPU_MAX_S(v, one, 0.0f);
    PS2_FPU_MIN_S(v, v, one);
    *(f32 *)(a0 + 0x4) = v;
    *(s32 *)(a0 + 0x8) = 0;
    a0[0xc] = 0;
    return a0;
}
