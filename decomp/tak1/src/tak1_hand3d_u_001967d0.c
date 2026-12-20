#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_0029fee0(void);
extern f32 av1_fn_0037cdc8(f32, f32);
extern f32 av1_gp_0042b840;
extern f32 av1_gp_0042b844;
static __inline__ f32 wrap_(f32 a) {
    if (a > 1000.0f || a < -1000.0f) {
        a = 0.0f;
    }
    while (a < -av1_gp_0042b840) {
        a += av1_gp_0042b844;
    }
    while (a > av1_gp_0042b840) {
        a -= av1_gp_0042b844;
    }
    return a;
}
void func_001967D0(u8 *a0) {
    s32 v;
    s32 t;
    f32 a;
    f32 s;
    f32 r;
    *(s32 *)(a0 + 0x830) = 0;
    *(u64 *)(a0 + 0x830) &= ~((u64)1 << 33);
    v = av1_fn_0029fee0();
    if (v == 0) return;
    a = wrap_(av1_fn_0037cdc8(*(f32 *)PS2_PTR(v), *(f32 *)PS2_PTR(v + 8)) - *(f32 *)(a0 + 0x4e0));
    t = ((union { f32 f; s32 i; }){a}).i;
    PS2_VU0_QMTC2(vf1, t);
    r = 0.0f;
    PS2_VU0_VCALLMS(0x88);
    PS2_VU0_QMFC2_I(s, vf2);
    *(f32 *)(a0 + 0x830) = s;
    if (s < r) {
        PS2_FPU_MIN_S(r, s, -0.1f);
    } else {
        PS2_FPU_MAX_S(r, s, 0.1f);
    }
    *(f32 *)(a0 + 0x830) = r;
}
