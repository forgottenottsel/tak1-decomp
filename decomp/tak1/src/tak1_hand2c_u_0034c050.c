#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042b9bc;
extern s32 av1_fn_00355f48(s32 p0, s32 a1);
extern s32 av1_gp_0042b9b4;
extern s32 av1_gp_0042b9b8;

u32 func_0034C050(s32 a0, u32 x, u32 d) {
    if ((u8)av1_fn_00355f48(a0, av1_gp_0042b9bc)) x = x * 3 + x / 2;
    if ((u8)av1_fn_00355f48(a0, av1_gp_0042b9b4)) x = x / 2;
    if ((u8)av1_fn_00355f48(a0, av1_gp_0042b9b8)) x = x / 2;
    return x * 1000 / d;
}
