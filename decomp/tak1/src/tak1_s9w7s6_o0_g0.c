#include "ps2_types.h"

extern s32 av1_s9w7s6_g_003e7640[];
extern s32 av1_s9w7s6_g_003e7700[];
extern s32 av1_s9w7s6_g_003e77c0[];
extern u8 av1_s9w7s6_g_003e7550[];
extern u8 av1_s9w7s6_g_0041af10[];
extern u8 av1_s9w7s6_g_0041af38[];
extern u8 av1_s9w7s6_g_0041af58[];
extern void av1_s9w7s6_fn_0035ac40(s32 a0);
extern void av1_s9w7s6_fn_0035acc8(void);
extern void av1_s9w7s6_fn_0035aef8(s16 a0);
extern void av1_s9w7s6_fn_0035af98(s32 a0);
extern void av1_s9w7s6_fn_00362138(void);
extern void av1_s9w7s6_fn_003621d8(void);
extern void av1_s9w7s6_fn_0038d258(const char *fmt, ...);

s32 av1_s9w7s6_0035c268(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 >= 0x30) {
        av1_s9w7s6_fn_0038d258((const char *)av1_s9w7s6_g_0041af10);
        av1_s9w7s6_fn_0038d258((const char *)av1_s9w7s6_g_0041af38, arg0);
        av1_s9w7s6_fn_0038d258((const char *)av1_s9w7s6_g_0041af58);
        return -1;
    }
    av1_s9w7s6_fn_00362138();
    av1_s9w7s6_g_003e7640[arg0] = arg2;
    av1_s9w7s6_g_003e7700[arg0] = arg2;
    av1_s9w7s6_g_003e77c0[arg0] = arg2;
    if (arg1 == 1) {
        arg1 = 0;
        av1_s9w7s6_g_003e7550[arg0] = 1;
    } else {
        av1_s9w7s6_g_003e7550[arg0] = 0;
    }
    av1_s9w7s6_fn_0035ac40(0xD);
    av1_s9w7s6_fn_0035aef8((s16)arg0);
    av1_s9w7s6_fn_0035af98(arg1);
    av1_s9w7s6_fn_0035af98(arg2);
    av1_s9w7s6_fn_0035acc8();
    av1_s9w7s6_fn_003621d8();
    return 0;
}
