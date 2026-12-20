#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_00342c78(void);
extern s32 av1_g_00421f38;
extern f32 av1_g_0043f9bc[];
extern s32 av1_gp_00421628;

void func_0012E0D0(s32 a0) {
    s32 g;
    s32 m;
    f32 t;
    f32 n;
    s32 vt;
    av1_fn_00342c78();
    g = av1_g_00421f38;
    m = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(g + 0x21c) + 0x20);
    if (m == 1) goto ok;
    if (m != 2) return;
ok:
    t = *(f32 *)PS2_PTR(a0 + 0x15e0);
    if (!(0.0f < t)) return;
    n = t - av1_g_0043f9bc[0];
    *(f32 *)PS2_PTR(a0 + 0x15e0) = n;
    if (!(n <= 0.0f)) return;
    { s32 h = av1_gp_00421628;
    *(f32 *)PS2_PTR(a0 + 0x15e0) = -1.0f;
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(g + 0x21c) + 0x20) = 3;
    *(u8 *)PS2_PTR(h + 0xb8) = 0; }
    *(f32 *)PS2_PTR(av1_gp_00421628 + 0xb4) = 0.0f;
    vt = *(s32 *)PS2_PTR(a0 + 0x1a0);
    PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 0x3ec))(a0 + *(s16 *)PS2_PTR(vt + 0x3e8));
}
