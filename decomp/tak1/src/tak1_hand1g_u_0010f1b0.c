#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc;
extern s32 av1_fn_0010eea0(s32, f32);
extern s32 av1_fn_0010f110(s32, f32);
extern s32 av1_fn_0010f198(s32, f32);
extern s32 av1_fn_0010f180(s32, f32);
extern s32 av1_fn_0010f1a8(s32, f32);
extern void av1_fn_0033fcd8(s32);
extern void av1_fn_00334320(f32);
extern void av1_fn_0033f798(void);
extern void av1_fn_002ac750(s32);
extern void av1_fn_002ac7d8(void);

s32 func_0010F1B0(s32 a0) {
    s32 r = r; /* retail returns an unset value for modes 3 and >5 */
    f32 dt = av1_g_0043f9bc;
    switch (*(s32 *)PS2_PTR(a0 + 0xfa0)) {
    case 0:
        r = av1_fn_0010eea0(a0, dt);
        break;
    case 1:
        r = av1_fn_0010f110(a0, dt);
        break;
    case 4:
        r = av1_fn_0010f198(a0, dt);
        break;
    case 2:
        r = av1_fn_0010f180(a0, dt);
        break;
    case 5:
        r = av1_fn_0010f1a8(a0, dt);
        break;
    }
    av1_fn_0033fcd8(a0 + 0x220);
    av1_fn_00334320(dt);
    av1_fn_0033f798();
    av1_fn_002ac750(1);
    av1_fn_002ac7d8();
    av1_fn_002ac7d8();
    av1_fn_002ac750(0);
    return r;
}
