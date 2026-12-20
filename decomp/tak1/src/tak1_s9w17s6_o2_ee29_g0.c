#include "ps2_types.h"

extern s32 av1_s9w17s6_fn_0038b480(s32 a0);
extern s32 av1_s9w17s6_fn_0038b4b0(s32 a0);
extern s32 av1_s9w17s6_fn_0038e098(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, void *t3, void *s0);
extern s32 av1_s9w17s6_g_003e9728;
extern s32 av1_s9w17s6_g_003e972c;
extern s32 av1_s9w17s6_g_00456e00[];
extern s32 av1_s9w17s6_g_00456e28;
extern s32 av1_s9w17s6_g_00456e2c;
extern s32 av1_s9w17s6_g_00456e30;
extern s32 av1_s9w17s6_g_00456e80[];
extern u8 av1_s9w17s6_g_0036e4e0[];
extern u8 av1_s9w17s6_g_00457300[];
extern u8 av1_s9w17s6_g_004583c0[];
extern void av1_s9w17s6_fn_0038d900(void *a0, s32 a1);

s32 av1_s9w17s6_0036e538(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;

    if (av1_s9w17s6_fn_0038b4b0(av1_s9w17s6_g_003e972c) < 0) {
        return -0xC8;
    }
    if (av1_s9w17s6_g_00456e00[9] == 0) {
        av1_s9w17s6_fn_0038b480(av1_s9w17s6_g_003e972c);
        return -0x64;
    }
    av1_s9w17s6_g_00456e80[1] = arg0;
    av1_s9w17s6_g_00456e80[2] = arg1;
    av1_s9w17s6_g_00456e80[7] = (s32)(size_t)av1_s9w17s6_g_00457300;
    if (arg2 != 0) {
        av1_s9w17s6_g_00456e80[5] = 1;
    } else {
        av1_s9w17s6_g_00456e80[5] = 0;
    }
    if (arg3 != 0) {
        av1_s9w17s6_g_00456e80[4] = 1;
    } else {
        av1_s9w17s6_g_00456e80[4] = 0;
    }
    if (arg4 != 0) {
        av1_s9w17s6_g_00456e80[3] = 1;
    } else {
        av1_s9w17s6_g_00456e80[3] = 0;
    }
    av1_s9w17s6_g_00456e28 = arg2;
    av1_s9w17s6_g_00456e2c = arg3;
    av1_s9w17s6_g_00456e30 = arg4;
    av1_s9w17s6_fn_0038d900(av1_s9w17s6_g_00457300, 0xC0);
    ret = av1_s9w17s6_fn_0038e098(
        av1_s9w17s6_g_00456e00,
        1,
        1,
        av1_s9w17s6_g_00456e80,
        0x30,
        av1_s9w17s6_g_004583c0,
        4,
        av1_s9w17s6_g_0036e4e0,
        av1_s9w17s6_g_00457300
    );
    if (ret == 0) {
        av1_s9w17s6_g_003e9728 = 1;
    } else {
        av1_s9w17s6_fn_0038b480(av1_s9w17s6_g_003e972c);
    }
    return ret;
}
