#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00424138[];
extern void av1_fn_002174f0(const char *fmt, ...);
extern void av1_fn_002bdf98(s32 a0, s32 a1, void *a2);

void func_0017BE78(s32 a0, s32 a1) {
    s32 p = *(s32 *)PS2_PTR(a0 + 0xc8) + 0x50;
    f32 z = *(f32 *)PS2_PTR(p + 0x20);
    f32 x = *(f32 *)PS2_PTR(p + 0x18);
    f32 y = *(f32 *)PS2_PTR(p + 0x1c);
    ps2_u128 q;
    ps2_u128 buf;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    buf = q;
    av1_fn_002174f0((const char *)av1_g_00424138, q);
    av1_fn_002bdf98(a0, a1, &buf);
}
