#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042c800;
extern s32 av1_g_0042c804[];
extern s32 av1_fn_0019d738(s32);

s32 func_0019ED08(s32 a0, s32 a1) {
    if (*(u8 *)PS2_PTR(a0 + 1440) != 0) {
        if ((*(s32 *)PS2_PTR(a1) & av1_g_0042c804[0]) != av1_gp_0042c800) return 0;
        if (av1_fn_0019d738(a0) != 1) return 1;
    }
    return 0;
}
