#include "ps2_types.h"

extern s32 av1_s9w9s2_g_0042cb64[4];
extern s32 av1_s9w9s2_gp_00427eb0;
extern s32 av1_s9w9s2_gp_00427eb4;
extern u32 av1_s9w9s2_gp_00427ea8;
extern u8 av1_s9w9s2_g_0042cb68[16];
extern u8 av1_s9w9s2_gp_00427eb8;
extern u8 av1_s9w9s2_gp_00427eb9;
extern u8 av1_s9w9s2_gp_0042cad0[4];
extern u8 av1_s9w9s2_gp_0042cae0[4];
extern u8 av1_s9w9s2_gp_0042caf0[4];
extern u8 av1_s9w9s2_gp_0042cb00[4];
extern void *av1_s9w9s2_fn_0021ca78(u32 a0, s32 a1, s32 a2);
extern void *av1_s9w9s2_gp_00427ea0;
extern void *av1_s9w9s2_gp_00427ea4;
extern void av1_s9w9s2_fn_00220318(void);
extern void av1_s9w9s2_fn_00220ef8(void *a0, s32 a1);
extern void av1_s9w9s2_fn_00221038(void *a0, s32 a1);
extern void av1_s9w9s2_fn_002210e8(void *a0, s32 a1);
extern void av1_s9w9s2_fn_002211f0(void *a0, s32 a1);
extern void av1_s9w9s2_fn_00380e38(void *dst, s32 val, u32 len);

void av1_s9w9s2_002201b0(u32 a0) {
    if (a0 == 0) {
        return;
    }
    if (a0 < 0x12) {
        av1_s9w9s2_gp_00427ea8 = 0x12;
    } else {
        av1_s9w9s2_gp_00427ea8 = a0;
    }
    av1_s9w9s2_gp_00427ea0 = av1_s9w9s2_fn_0021ca78(av1_s9w9s2_gp_00427ea8 * 0x228, 0x10, 0);
    av1_s9w9s2_fn_00380e38(av1_s9w9s2_gp_00427ea0, 0, av1_s9w9s2_gp_00427ea8 * 0x228);
    av1_s9w9s2_gp_00427ea4 = av1_s9w9s2_fn_0021ca78(av1_s9w9s2_gp_00427ea8 * 4, 0x10, 0);
    av1_s9w9s2_g_0042cb64[0] = 0;
    av1_s9w9s2_g_0042cb68[0] = 0;
    av1_s9w9s2_gp_00427eb9 = 0;
    av1_s9w9s2_gp_00427eb0 = 0;
    av1_s9w9s2_gp_00427eb4 = 0;
    av1_s9w9s2_gp_00427eb8 = 0;
    av1_s9w9s2_fn_00220318();
}
void av1_s9w9s2_002212a0(s32 a0, s32 a1) {
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            av1_s9w9s2_fn_00220ef8(av1_s9w9s2_gp_0042cad0, 0);
            av1_s9w9s2_fn_002210e8(av1_s9w9s2_gp_0042cae0, 0);
            av1_s9w9s2_fn_002210e8(av1_s9w9s2_gp_0042caf0, 0);
            av1_s9w9s2_fn_002210e8(av1_s9w9s2_gp_0042cb00, 0);
        } else {
            av1_s9w9s2_fn_002211f0(av1_s9w9s2_gp_0042cb00, 2);
            av1_s9w9s2_fn_002211f0(av1_s9w9s2_gp_0042caf0, 2);
            av1_s9w9s2_fn_002211f0(av1_s9w9s2_gp_0042cae0, 2);
            av1_s9w9s2_fn_00221038(av1_s9w9s2_gp_0042cad0, 2);
        }
    }
}
