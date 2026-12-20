#include "ps2_types.h"

extern const char av1_s9w2s1_g_0041b778[];
extern const char av1_s9w2s1_g_0041b7c0[];
extern const char av1_s9w2s1_g_0041b7f8[];
extern const char av1_s9w2s1_g_0041b828[];
extern s32 av1_s9w2s1_fn_0035da78(s32);
extern s32 av1_s9w2s1_gp_0042bea4;
extern s32 av1_s9w2s1_gp_0042bea8;
extern u8 av1_s9w2s1_gp_0042bde8;
extern u8 av1_s9w2s1_gp_0042bde9;
extern u8 av1_s9w2s1_gp_0042bdea;
extern void av1_s9w2s1_fn_0035f6d0(void);
extern void av1_s9w2s1_fn_0035f720(void);
extern void av1_s9w2s1_fn_00362138(void);
extern void av1_s9w2s1_fn_003621d8(void);
extern void av1_s9w2s1_fn_0038d258(const char *fmt, ...);

s32 av1_s9w2s1_0035f780(void) {
    s32 ret;

    ret = -1;
    if (av1_s9w2s1_gp_0042bde8 == 1) {
        av1_s9w2s1_fn_00362138();
        if (av1_s9w2s1_gp_0042bea8 == 0) {
            av1_s9w2s1_fn_0038d258(av1_s9w2s1_g_0041b778);
        }
        av1_s9w2s1_gp_0042bea8 = av1_s9w2s1_gp_0042bde8;
        av1_s9w2s1_fn_0035f720();
        while (ret < 0) {
            ret = av1_s9w2s1_fn_0035da78(0);
        }
        if (av1_s9w2s1_gp_0042bdea == 0) {
            av1_s9w2s1_fn_0038d258(av1_s9w2s1_g_0041b7c0);
            av1_s9w2s1_fn_0035f6d0();
            av1_s9w2s1_fn_0035da78(0);
        }
        av1_s9w2s1_fn_003621d8();
    } else {
        av1_s9w2s1_gp_0042bea8 = 0;
    }

    if (av1_s9w2s1_gp_0042bea4 == 1 && av1_s9w2s1_gp_0042bde9 == 0) {
        av1_s9w2s1_fn_0038d258(av1_s9w2s1_g_0041b7f8);
        av1_s9w2s1_fn_0038d258(av1_s9w2s1_g_0041b828);
    }
    av1_s9w2s1_gp_0042bea4 = av1_s9w2s1_gp_0042bde9;

    if (av1_s9w2s1_gp_0042bde8 == 1) {
        return -1;
    }
    if (av1_s9w2s1_gp_0042bde9 == 1) {
        return -2;
    }
    return 0;
}
