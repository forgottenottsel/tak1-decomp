#include "ps2_types.h"

extern s32 av1_s9w9s5_gp_00420070;
extern s32 av1_s9w9s5_gp_00420074;
extern s32 av1_s9w9s5_gp_00420078;
extern s32 av1_s9w9s5_gp_0042007c;
extern s32 av1_s9w9s5_gp_00420080;
extern s32 av1_s9w9s5_gp_00420084;
extern s32 av1_s9w9s5_gp_0042c380;
extern u32 av1_s9w9s5_fn_00104e38(void *);
extern u8 av1_s9w9s5_gp_0042c390[4];
extern u8 av1_s9w9s5_gp_0042c3a0[4];
extern u8 av1_s9w9s5_gp_0042c3b0[4];
extern u8 av1_s9w9s5_gp_0042c3c0[4];
extern u8 av1_s9w9s5_gp_0042c3d0[4];
extern u8 av1_s9w9s5_gp_0042c3e0[4];
extern u8 av1_s9w9s5_gp_0042c3f0[4];

void av1_s9w9s5_00104a58(s32 a0, s32 a1) {
    if (a1 == 0xffff && a0 != 0) {
        av1_s9w9s5_gp_0042c380 = av1_s9w9s5_gp_00420070 | av1_s9w9s5_gp_00420074 |
            av1_s9w9s5_gp_00420078 | av1_s9w9s5_gp_0042007c |
            av1_s9w9s5_gp_00420080 | av1_s9w9s5_gp_00420084;
        av1_s9w9s5_fn_00104e38(av1_s9w9s5_gp_0042c390);
        av1_s9w9s5_fn_00104e38(av1_s9w9s5_gp_0042c3a0);
        av1_s9w9s5_fn_00104e38(av1_s9w9s5_gp_0042c3b0);
        av1_s9w9s5_fn_00104e38(av1_s9w9s5_gp_0042c3c0);
        av1_s9w9s5_fn_00104e38(av1_s9w9s5_gp_0042c3d0);
        av1_s9w9s5_fn_00104e38(av1_s9w9s5_gp_0042c3e0);
        av1_s9w9s5_fn_00104e38(av1_s9w9s5_gp_0042c3f0);
        return;
    }
}
