#include "ps2_types.h"

extern s32 av1_s9w8s1_fn_0035ac40(s32 a0);
extern s32 av1_s9w8s1_fn_0035acc8(void);
extern s32 av1_s9w8s1_fn_0035aef8(s16 a0);
extern s32 av1_s9w8s1_fn_0035af98(s32 a0);
extern u32 av1_s9w8s1_gp_0042be04;
extern u8 av1_s9w8s1_g_0041b308[];
extern u8 av1_s9w8s1_g_0041b530[];
extern u8 av1_s9w8s1_g_0041b558[];
extern u8 av1_s9w8s1_g_0041b588[];
extern u8 av1_s9w8s1_g_0041b5b0[];
extern u8 av1_s9w8s1_g_0041b5e0[];
extern u8 av1_s9w8s1_g_0041b608[];
extern void av1_s9w8s1_fn_00362138(void);
extern void av1_s9w8s1_fn_003621d8(void);
extern void av1_s9w8s1_fn_0038d258(const char *fmt, ...);

s32 av1_s9w8s1_0035ebd0(u32 arg0, s32 arg1) {
    if (arg0 >= av1_s9w8s1_gp_0042be04) {
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041b530);
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041b558, arg0, av1_s9w8s1_gp_0042be04 - 1);
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041b308);
        return -1;
    } else if (arg1 == 0) {
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041b588);
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041b5b0);
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041b5e0);
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041b608);
        return -1;
    }
    av1_s9w8s1_fn_00362138();
    av1_s9w8s1_fn_0035ac40(0x63);
    av1_s9w8s1_fn_0035aef8((s16)arg0);
    av1_s9w8s1_fn_0035af98(arg1);
    av1_s9w8s1_fn_0035acc8();
    av1_s9w8s1_fn_003621d8();
    return 0;
}
