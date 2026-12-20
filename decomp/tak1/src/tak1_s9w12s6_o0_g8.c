#include "ps2_types.h"

extern s32 av1_s9w12s6_g_0042cb64[4];
extern s32 av1_s9w12s6_gp_00427eb0;
extern s32 av1_s9w12s6_gp_00427eb4;
extern u32 av1_s9w12s6_gp_00427ea8;
extern u8 av1_s9w12s6_g_0042cb68[16];
extern u8 av1_s9w12s6_gp_00427e10;
extern u8 av1_s9w12s6_gp_00427eb8;
extern u8 av1_s9w12s6_gp_00427eb9;
extern void *av1_s9w12s6_gp_00427ea0;
extern void av1_s9w12s6_fn_00220318(void);
extern void av1_s9w12s6_fn_00380e38(void *dst, s32 val, u32 len);

void av1_s9w12s6_002202a8(void) {
    av1_s9w12s6_fn_00380e38(av1_s9w12s6_gp_00427ea0, 0, av1_s9w12s6_gp_00427ea8 * 0x228U);
    av1_s9w12s6_g_0042cb64[0] = 0;
    av1_s9w12s6_g_0042cb68[0] = 0;
    av1_s9w12s6_gp_00427eb9 = 0;
    av1_s9w12s6_gp_00427eb0 = 0;
    av1_s9w12s6_gp_00427eb4 = 0;
    av1_s9w12s6_gp_00427eb8 = 0;
    av1_s9w12s6_fn_00220318();
}
u8 av1_s9w12s6_002213f0(void) {
    return (u8)((s32)av1_s9w12s6_gp_00427e10 + 0);
}
