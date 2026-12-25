#include "ps2_types.h"

extern f32 av1_fn_00220cb8(s32 a0);
extern u8 *av1_gp_00427ea4;

f32 func_00220E88(s32 a0) {
    return av1_fn_00220cb8(((s32 *)av1_gp_00427ea4)[a0]) * 0.01f;
}
