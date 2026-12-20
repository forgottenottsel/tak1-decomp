#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00257688(void);
extern s32 av1_gp_00428ad0;
extern u64 av1_g_003e58e0[];
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;

static __inline__ void put_257b70(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    pk = (i << 4) + av1_gp_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_gp_00428ad0 = i + 1;
}

void func_00257B70(u32 x, u32 y, s32 w, s32 h) {
    u64 r;
    av1_fn_00257688();
    r = (u64)x | ((u64)(u32)(x + w - 1) << 16) | ((u64)y << 32) | ((u64)(y + h - 1) << 48);
    av1_g_003e58e0[0] = r;
    put_257b70(r, 0x40);
}
