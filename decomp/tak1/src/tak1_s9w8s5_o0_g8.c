#include "ps2_types.h"

extern s32 av1_s9w8s5_g_003e7640[];
extern s32 av1_s9w8s5_gp_0042be04;
extern u32 av1_s9w8s5_g_003e7700[];
extern u32 av1_s9w8s5_g_003e77c0[];
extern u8 av1_s9w8s5_g_0041ad10[];
extern u8 av1_s9w8s5_g_0041ad30[];
extern u8 av1_s9w8s5_g_0041afe8[];
extern u8 av1_s9w8s5_g_0041b010[];
extern u8 av1_s9w8s5_g_0041b038[];
extern u8 av1_s9w8s5_g_0041b050[];
extern u8 av1_s9w8s5_g_0041b078[];
extern u8 av1_s9w8s5_g_0041b0b8[];
extern u8 av1_s9w8s5_g_0041b0e0[];
extern u8 av1_s9w8s5_g_0041b108[];
extern u8 av1_s9w8s5_g_0041b120[];
extern void av1_s9w8s5_fn_0035ac40(s32 a0);
extern void av1_s9w8s5_fn_0035acc8(void);
extern void av1_s9w8s5_fn_0035aef8(s32 a0);
extern void av1_s9w8s5_fn_0035af98(u32 a0);
extern void av1_s9w8s5_fn_00362138(void);
extern void av1_s9w8s5_fn_003621d8(void);
extern void av1_s9w8s5_fn_0038d258(const char *fmt, ...);

s32 av1_s9w8s5_0035c3f8(s32 a0, u32 a1) {
    u32 sp8;

    if (a0 >= av1_s9w8s5_gp_0042be04) {
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041afe8);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041ad10, a0);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041ad30);
        return -1;
    }
    if (a1 < 0x400U && a1 != 0) {
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b010);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b038, a1);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b050);
        return -2;
    }
    if (av1_s9w8s5_g_003e7640[a0] == 0) {
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b010);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b078, a0);
        return -1;
    }
    sp8 = (a1 + 0x3FU) & 0xFFFFFFC0U;
    if (a1 != sp8) {
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b0b8);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b0e0, a1);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b108, sp8);
    }
    if (sp8 > av1_s9w8s5_g_003e7700[a0]) {
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b010);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041b120, a1, av1_s9w8s5_g_003e7700[a0]);
        return -1;
    }
    av1_s9w8s5_fn_00362138();
    av1_s9w8s5_g_003e77c0[a0] = sp8;
    av1_s9w8s5_fn_0035ac40(0x52);
    av1_s9w8s5_fn_0035aef8((s16)a0);
    av1_s9w8s5_fn_0035af98(sp8);
    av1_s9w8s5_fn_0035acc8();
    av1_s9w8s5_fn_003621d8();
    return 0;
}
