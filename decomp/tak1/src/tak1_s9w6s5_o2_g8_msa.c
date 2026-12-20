#include "ps2_types.h"

extern f32 av1_s9w6s5_g_00428a94[];
extern f32 av1_s9w6s5_g_00428a98[];
extern f32 av1_s9w6s5_g_00428aa4[];
extern f32 av1_s9w6s5_g_00428aac[];
extern f32 av1_s9w6s5_g_00428ab0[];
extern f32 av1_s9w6s5_g_00428ab4[];
extern f32 av1_s9w6s5_gp_00428a90;
extern f32 av1_s9w6s5_gp_00428aa0;
extern f32 av1_s9w6s5_gp_00428aa8;
extern s32 av1_s9w6s5_gp_00428a70;
extern s32 av1_s9w6s5_gp_00428a84;
extern s32 av1_s9w6s5_gp_00428a88;
extern u8 *av1_s9w6s5_g_0042cc08[];
extern u8 *av1_s9w6s5_g_0042cc0c[];
extern u8 *av1_s9w6s5_g_0042cc10[];
extern u8 *av1_s9w6s5_g_0042cc14[];
extern void av1_s9w6s5_fn_002505b0(s32);

void av1_s9w6s5_002507c0(f32 x, f32 y, f32 z) {
    av1_s9w6s5_gp_00428a70 = 1;
    if (av1_s9w6s5_gp_00428a88 < av1_s9w6s5_gp_00428a84 + 1) {
        av1_s9w6s5_fn_002505b0(0x64);
    }
    *(f32 *)(av1_s9w6s5_g_0042cc08[0] + av1_s9w6s5_gp_00428a84 * 0x10) = x;
    *(f32 *)(av1_s9w6s5_g_0042cc08[0] + av1_s9w6s5_gp_00428a84 * 0x10 + 4) = y;
    *(f32 *)(av1_s9w6s5_g_0042cc08[0] + av1_s9w6s5_gp_00428a84 * 0x10 + 8) = z;
    *(s32 *)(av1_s9w6s5_g_0042cc08[0] + av1_s9w6s5_gp_00428a84 * 0x10 + 0xc) = 0;

    *(f32 *)(av1_s9w6s5_g_0042cc14[0] + av1_s9w6s5_gp_00428a84 * 0x10) = av1_s9w6s5_gp_00428aa8;
    *(f32 *)(av1_s9w6s5_g_0042cc14[0] + av1_s9w6s5_gp_00428a84 * 0x10 + 4) = av1_s9w6s5_g_00428aac[0];
    *(f32 *)(av1_s9w6s5_g_0042cc14[0] + av1_s9w6s5_gp_00428a84 * 0x10 + 8) = av1_s9w6s5_g_00428ab0[0];
    *(f32 *)(av1_s9w6s5_g_0042cc14[0] + av1_s9w6s5_gp_00428a84 * 0x10 + 0xc) = av1_s9w6s5_g_00428ab4[0];

    *(f32 *)(av1_s9w6s5_g_0042cc0c[0] + av1_s9w6s5_gp_00428a84 * 0xc) = av1_s9w6s5_gp_00428a90;
    *(f32 *)(av1_s9w6s5_g_0042cc0c[0] + av1_s9w6s5_gp_00428a84 * 0xc + 4) = av1_s9w6s5_g_00428a94[0];
    *(f32 *)(av1_s9w6s5_g_0042cc0c[0] + av1_s9w6s5_gp_00428a84 * 0xc + 8) = av1_s9w6s5_g_00428a98[0];

    *(f32 *)(av1_s9w6s5_g_0042cc10[0] + av1_s9w6s5_gp_00428a84 * 8) = av1_s9w6s5_gp_00428aa0;
    *(f32 *)(av1_s9w6s5_g_0042cc10[0] + av1_s9w6s5_gp_00428a84 * 8 + 4) = av1_s9w6s5_g_00428aa4[0];

    av1_s9w6s5_gp_00428a84 += 1;
}
