#include "ps2_types.h"

extern s32 av1_s9w9s6_gp_00427cdc;
extern s32 av1_s9w9s6_gp_00427ce4;
extern u32 av1_s9w9s6_gp_0042be04;
extern u8 av1_s9w9s6_g_0041aec0[];
extern u8 av1_s9w9s6_g_0041aee0[];
extern void *av1_s9w9s6_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void *av1_s9w9s6_gp_00427cd8;
extern void *av1_s9w9s6_gp_00427ce0;
extern void av1_s9w9s6_fn_00217e08(s32 a0);
extern void av1_s9w9s6_fn_0035ac40(s32 a0);
extern void av1_s9w9s6_fn_0035acc8(void);
extern void av1_s9w9s6_fn_0035aef8(s32 a0);
extern void av1_s9w9s6_fn_00362138(void);
extern void av1_s9w9s6_fn_003621d8(void);
extern void av1_s9w9s6_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_s9w9s6_fn_0038d258(const char *fmt, ...);

s32 av1_s9w9s6_00217b78(s32 a0, s32 a1, s32 a2) {
    s32 size;

    av1_s9w9s6_gp_00427cdc = a0;
    size = av1_s9w9s6_gp_00427cdc * 0x24;
    if (size != 0) {
        av1_s9w9s6_gp_00427cd8 = av1_s9w9s6_fn_0021ca78(size, 0x10, 0);
        if (av1_s9w9s6_gp_00427cd8 == NULL) {
            return 0;
        }
        av1_s9w9s6_fn_00380e38(av1_s9w9s6_gp_00427cd8, 0, (u32)size);
    }
    av1_s9w9s6_gp_00427ce4 = a1;
    size = av1_s9w9s6_gp_00427ce4 * 0x18;
    av1_s9w9s6_gp_00427ce0 = av1_s9w9s6_fn_0021ca78(size, 0x10, 0);
    if (av1_s9w9s6_gp_00427ce0 == NULL) {
        return 0;
    }
    av1_s9w9s6_fn_00380e38(av1_s9w9s6_gp_00427ce0, 0, (u32)size);
    av1_s9w9s6_fn_00217e08(a2);
    return 1;
}
s32 av1_s9w9s6_0035c1b0(u32 a0) {
    if (a0 >= 0x30U) {
        av1_s9w9s6_fn_0038d258((const char *)av1_s9w9s6_g_0041aec0);
        av1_s9w9s6_fn_0038d258((const char *)av1_s9w9s6_g_0041aee0, a0);
        return -1;
    }
    av1_s9w9s6_fn_00362138();
    av1_s9w9s6_gp_0042be04 = a0;
    av1_s9w9s6_fn_0035ac40(0x10);
    av1_s9w9s6_fn_0035aef8((s16)a0);
    av1_s9w9s6_fn_0035acc8();
    av1_s9w9s6_fn_003621d8();
    return 0;
}
