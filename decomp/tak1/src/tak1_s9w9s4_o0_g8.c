#include "ps2_types.h"

extern s32 av1_s9w9s4_gp_0042be04;
extern u8 av1_s9w9s4_g_0041b2b8[];
extern u8 av1_s9w9s4_g_0041b2e0[];
extern u8 av1_s9w9s4_g_0041b308[];
extern void av1_s9w9s4_fn_0035ac40(s32 a0);
extern void av1_s9w9s4_fn_0035acc8(void);
extern void av1_s9w9s4_fn_0035aef8(s32 a0);
extern void av1_s9w9s4_fn_0035af98(s32 a0);
extern void av1_s9w9s4_fn_00362138(void);
extern void av1_s9w9s4_fn_003621d8(void);
extern void av1_s9w9s4_fn_0038d258(const char *fmt, ...);

void av1_s9w9s4_0035e5d0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 >= av1_s9w9s4_gp_0042be04) {
        av1_s9w9s4_fn_0038d258((const char *)av1_s9w9s4_g_0041b2b8);
        av1_s9w9s4_fn_0038d258((const char *)av1_s9w9s4_g_0041b2e0, arg0, av1_s9w9s4_gp_0042be04 - 1);
        av1_s9w9s4_fn_0038d258((const char *)av1_s9w9s4_g_0041b308);
        return;
    }
    av1_s9w9s4_fn_00362138();
    av1_s9w9s4_fn_0035ac40(0x2B);
    av1_s9w9s4_fn_0035aef8((s16)arg0);
    av1_s9w9s4_fn_0035aef8((s16)arg1);
    av1_s9w9s4_fn_0035af98(arg2);
    av1_s9w9s4_fn_0035acc8();
    av1_s9w9s4_fn_003621d8();
}
