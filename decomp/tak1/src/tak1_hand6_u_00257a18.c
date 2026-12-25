#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_003e5700[];
extern u32 av1_fn_002126d0(f32);
extern void av1_fn_00257688(u32, u32, u32, u32);
extern s32 av1_gp_00428ad0;
extern u64 av1_g_003e58e0[];
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;

static __inline__ void pD(u64 d, u64 r) {
    s32 n;
    u64 *p;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    n = av1_gp_00428ad0;
    p = (u64 *)PS2_PTR(n * 16 + av1_gp_00428ad4);
    n++;
    p[0] = d;
    p[1] = r;
    av1_gp_00428ad0 = n;
}

void func_00257A18(s32 a0) {
    f32 sx = (f32)av1_g_003e5700[0];
    f32 sy = (f32)av1_g_003e5700[1];
    u32 x;
    u32 y;
    u32 w;
    u32 h;
    u64 v;
    x = av1_fn_002126d0(*(f32 *)PS2_PTR(a0) * sx);
    y = av1_fn_002126d0(*(f32 *)PS2_PTR(a0 + 4) * sy);
    w = av1_fn_002126d0(*(f32 *)PS2_PTR(a0 + 8) * sx);
    h = av1_fn_002126d0(*(f32 *)PS2_PTR(a0 + 12) * sy);
    av1_fn_00257688(x, y, w, h);
    v = (u64)x | ((u64)(x + w - 1) << 16) | ((u64)y << 32) | ((u64)(y + h - 1) << 48);
    av1_g_003e58e0[0] = v;
    pD(v, 0x40);
}
