#include "ps2_types.h"

extern s32 av1_s9w17s1_fn_0038d9b0(s32 a0);
extern s32 av1_s9w17s1_fn_0038e288(void *arg0);
extern s32 av1_s9w17s1_fn_0038ff90(u8 *a0, s32 a1);
extern s32 av1_s9w17s1_g_003e9728;
extern s32 av1_s9w17s1_g_003e972c;
extern s32 av1_s9w17s1_g_004583c0;
extern u8 av1_s9w17s1_g_0041f8c0[];
extern u8 av1_s9w17s1_g_0041f8d0[];
extern u8 av1_s9w17s1_g_00456e00[];
extern void av1_s9w17s1_fn_0036e3b8(u16 a0);
extern void av1_s9w17s1_fn_0038b480(s32 a0);
extern void av1_s9w17s1_fn_0038d258(const char *fmt, ...);
extern void av1_s9w17s1_fn_0038db50(void);

s32 av1_s9w17s1_0036e400(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 var_s0;

    if (av1_s9w17s1_g_003e9728 == 0) {
        return -1;
    }
    var_s0 = av1_s9w17s1_fn_0038e288(av1_s9w17s1_g_00456e00);
    if (arg0 == 0 && var_s0 != 0) {
        while (av1_s9w17s1_fn_0038e288(av1_s9w17s1_g_00456e00) != 0) {
            av1_s9w17s1_fn_0036e3b8(0x3C);
        }
        var_s0 = 0;
    }
    var_s0 = (var_s0 == 0);
    if (arg1 != NULL) {
        *arg1 = av1_s9w17s1_g_003e9728;
    }
    if (var_s0 != 0) {
        av1_s9w17s1_g_003e9728 = 0;
        if (arg2 != NULL) {
            *arg2 = av1_s9w17s1_g_004583c0;
        }
        av1_s9w17s1_fn_0038b480(av1_s9w17s1_g_003e972c);
    }
    return var_s0;
}
s32 av1_s9w17s1_00390108(s8 *arg0) {
    u8 sp[0x50];
    s8 *var_a0;
    s8 *var_s0;
    s8 *var_s1;
    s8 *var_v1;
    u8 *dst;

    var_a0 = arg0;
    var_s0 = var_a0;
    var_s1 = (s8 *)av1_s9w17s1_g_0041f8c0;
    if (*var_s0 != 0) {
        var_v1 = var_s0 - 0xB;
        do {
            var_a0 += 1;
        } while (*var_a0 != 0);
    } else {
        var_v1 = var_s0 - 0xB;
    }
    if ((u32)(var_a0 - var_v1) >= 0x51U) {
        av1_s9w17s1_fn_0038d258((const char *)av1_s9w17s1_g_0041f8d0, var_s0);
        return 0;
    }
    av1_s9w17s1_fn_0038d9b0(0);
    av1_s9w17s1_fn_0038db50();
    dst = sp;
    while (*var_s1 != 0) {
        *dst++ = (u8)*var_s1++;
    }
    while (*var_s0 != 0) {
        *dst++ = (u8)*var_s0++;
    }
    *dst = 0;
    return av1_s9w17s1_fn_0038ff90(sp, 0);
}
