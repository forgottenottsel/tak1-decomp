#include "ps2_types.h"

extern s32 av1_g_0042cffc;
extern s32 av1_g_0042d000;
extern s32 av1_g_0042d004;
extern s32 av1_g_0042d008;
extern s32 av1_g_0042d00c;
extern s32 av1_gp_0042d004;
extern s32 av1_s9w1s4_fn_00380c84();
extern s32 av1_s9w1s4_g_0042cffc;
extern s32 av1_s9w1s4_g_0042d008;
extern s32 av1_s9w1s4_g_0042d00c;
extern s32 av1_s9w1s4_gp_0042d004;
extern u32 av1_s9w1s4_g_0042d000;
extern void av1_fn_00380c84(s32 a0, s32 a1, s32 a2);

s32 av1_s9w1s4_00369308(void *arg0, void *arg1) {
    s32 temp_s2;
    s32 var_v1;
    u32 temp_a2;

    (void)arg0;
    var_v1 = av1_s9w1s4_g_0042d008 - av1_s9w1s4_gp_0042d004;
    if (var_v1 < 0) {
        var_v1 += av1_s9w1s4_g_0042d000;
    }
    temp_a2 = *(u32 *)((u8 *)arg1 + 0xC);
    if (var_v1 == 0) {
        var_v1 = (s32)(((av1_s9w1s4_g_0042d008 ^ av1_s9w1s4_g_0042d00c) != 0) ? 0U : av1_s9w1s4_g_0042d000);
    }
    if ((u32)var_v1 < temp_a2) {
        return 0;
    }
    temp_s2 = ((av1_s9w1s4_gp_0042d004 - av1_s9w1s4_g_0042cffc) + temp_a2) - av1_s9w1s4_g_0042d000;
    if (temp_s2 > 0) {
        av1_s9w1s4_fn_00380c84((av1_s9w1s4_gp_0042d004 & 0x0FFFFFFF) | 0x20000000, *(s32 *)((u8 *)arg1 + 8), temp_a2 - temp_s2);
        av1_s9w1s4_fn_00380c84((av1_s9w1s4_g_0042cffc & 0x0FFFFFFF) | 0x20000000, *(s32 *)((u8 *)arg1 + 8) + (*(u32 *)((u8 *)arg1 + 0xC) - temp_s2), temp_s2);
        av1_s9w1s4_gp_0042d004 = av1_s9w1s4_g_0042cffc + temp_s2;
    } else {
        av1_s9w1s4_fn_00380c84((av1_s9w1s4_gp_0042d004 & 0x0FFFFFFF) | 0x20000000, *(s32 *)((u8 *)arg1 + 8), (s32)temp_a2);
        av1_s9w1s4_gp_0042d004 += *(u32 *)((u8 *)arg1 + 0xC);
    }
    return 1;
}
