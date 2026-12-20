#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428ad0;
extern u64 av1_gp_0042cc30;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;

void func_00255BB0(u8 a0, u8 a1, u8 a2, u8 a3) {
    u64 v = (u64)a0 | ((u64)a1 << 8) | ((u64)a2 << 16) | ((u64)a3 << 24) | ((u64)0x8000 << 17);
    u64 *e;
    s32 n;
    av1_gp_0042cc30 = v;
    if (av1_gp_00428ad0 == 32) {
        av1_fn_003949b0();
    }
    n = av1_gp_00428ad0;
    e = (u64 *)PS2_PTR(n * 16 + av1_gp_00428ad4);
    e[0] = v;
    e[1] = 1;
    av1_gp_00428ad0 = n + 1;
}
