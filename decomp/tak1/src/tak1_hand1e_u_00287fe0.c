#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00288560(s32);
extern s32 av1_gp_0042981c;
extern s32 av1_fn_003507d0(s32, s32, f32);
extern s32 av1_fn_00350810(s32, s32, f32);
extern void av1_fn_003508a0(s32, s32);
extern void av1_fn_00288570(s32, s32);

s32 func_00287FE0(s32 a0, s32 a1, f32 f12, f32 f13) {
    s32 o;
    s32 r;
    av1_fn_00288560(a1);
    o = av1_gp_0042981c;
    if (o == 0 || a0 == 0 || *(s8 *)PS2_PTR(a0) == 0) {
        return 0;
    }
    {
        s32 vt = *(s32 *)PS2_PTR(o + 60);
        r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 20))(o + *(s16 *)PS2_PTR(vt + 16), a0);
    }
    if (r == 0) {
        return 0;
    }
    av1_fn_003507d0(av1_gp_0042981c, r, f12);
    av1_fn_00350810(av1_gp_0042981c, r, f13);
    av1_fn_003508a0(av1_gp_0042981c, r);
    av1_fn_00288570(a1, r);
    return 1;
}
