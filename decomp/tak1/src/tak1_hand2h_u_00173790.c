#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern f32 av1_g_0043f9bc[];
extern f32 av1_gp_0042b840;
extern f32 av1_gp_0042b844;
extern void av1_fn_0030b700(s32 a0, f32 f12);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f12);

static __inline__ f32 wrap_173790(f32 a) {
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

void func_00173790(s32 a0, s32 a1) {
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    s32 r = av1_fn_002be098(a0, a1);
    f32 a = wrap_173790(y - x * av1_g_0043f9bc[0]);
    if (y > 1000.0f || y < -1000.0f) {
        y = 0.0f;
    }
    while (y < -av1_gp_0042b840) {
        y += av1_gp_0042b844;
    }
    while (y > av1_gp_0042b840) {
        y -= av1_gp_0042b844;
    }
    if (r != 0) av1_fn_0030b700(r, a);
    av1_fn_002bdfe0(a0, a1, a);
}
