#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_0042bb30;
extern s32 av1_fn_0034f940(s32 self, s32 pitch);
extern f32 av1_fn_0037d440(f32 a, f32 b);

void av1_g50_0034f8a8(s32 a0, f32 pitch) {
    s32 base;
    f32 s;
    s32 v;
    f32 t = (pitch + av1_gp_0042bb30) * (1.0f / 12.0f);
    *(f32 *)PS2_PTR(a0 + 0xc) = pitch;
    base = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x18) + 0xc);
    s = av1_fn_0037d440(2.0f, t);
    v = (s32)((f32)base * s);
    PS2_MMI_PMAXW_NV(v, v, 0);
    PS2_MMI_PMINW_NV(v, v, 100000);
    av1_fn_0034f940(a0, v);
}
