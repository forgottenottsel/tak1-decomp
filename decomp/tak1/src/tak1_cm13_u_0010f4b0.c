#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_00421634;
extern u8 av1_g_00421635;
extern void av1_fn_0021f9d8(f32 f12, f32 f13, s32 a0);
extern void av1_fn_0033fcd8(s32 a0);
extern s32 av1_fn_0010f608(void);
extern void av1_fn_00334320(f32 dt);
extern void av1_fn_0033f798(void);
extern void av1_fn_002ac750(s32 val);
extern void av1_fn_002ac7d8(void);
static __inline__ s32 W3C(u8 *g) { return *(s32 *)(g + 0x3c); }
static __inline__ f32 F1C(u8 *g) { return *(f32 *)(g + 0x1c); }

s32 func_0010F4B0(s32 a0) {
    u8 *g = av1_g_0043f9a0;
    f32 t = *(f32 *)(g + 0x1c);
    f32 dt;
    if (av1_g_00421634 == 0) {
        if (av1_g_00421635 != 0) return 0;
        dt = (f32)*(u32 *)(g + 0xc) * 0.001f;
        av1_fn_0021f9d8(dt, F1C(av1_g_0043f9a0), W3C(av1_g_0043f9a0) == 0);
        av1_fn_0033fcd8(a0 + 0x10);
        av1_fn_0010f608();
        av1_fn_00334320(t);
        av1_fn_0033f798();
        av1_fn_002ac750(1);
        av1_fn_002ac7d8();
        av1_fn_002ac7d8();
        av1_fn_002ac750(0);
        return *(u8 *)PS2_PTR(a0 + 0x4a050) == 0;
    }
    return 0;
}
