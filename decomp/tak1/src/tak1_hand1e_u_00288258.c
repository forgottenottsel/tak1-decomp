#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00288560(s32);
extern s32 av1_gp_00429820;
extern s32 av1_fn_003507d0(s32, s32, f32);
extern s32 av1_fn_00350810(s32, s32, f32);
extern s32 av1_fn_00350058(s32, s32, ps2_u128);
extern void av1_fn_003508a0(s32, s32);
extern void av1_fn_00288570(s32, s32);

s32 func_00288258(s32 a0, ps2_u128 a1, s32 a2, f32 f12, f32 f13) {
    s32 o;
    s32 r;
    av1_fn_00288560(a2);
    o = av1_gp_00429820;
    if (o == 0 || a0 == 0 || *(s8 *)PS2_PTR(a0) == 0) return 0;
    { s32 vt = *(s32 *)PS2_PTR(o + 60);
      r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 20))(o + *(s16 *)PS2_PTR(vt + 16), a0); }
    if (r == 0) return 0;
    av1_fn_003507d0(av1_gp_00429820, r, f12);
    av1_fn_00350810(av1_gp_00429820, r, f13);
    av1_fn_00350058(av1_gp_00429820, r, a1);
    av1_fn_003508a0(av1_gp_00429820, r);
    av1_fn_00288570(a2, r);
    return 1;
}
