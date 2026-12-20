#include "ps2_types.h"

extern s32 av1_s9w8s1_fn_0035ac40(s32 a0);
extern s32 av1_s9w8s1_fn_0035acc8(void);
extern s32 av1_s9w8s1_fn_0035aef8(s16 a0);
extern s32 av1_s9w8s1_g_003e7640[];
extern s32 av1_s9w8s1_g_003e7700[];
extern s32 av1_s9w8s1_g_003e77c0[];
extern u8 av1_s9w8s1_g_003e7550[];
extern u8 av1_s9w8s1_g_0041ae68[];
extern u8 av1_s9w8s1_g_0041ae88[];
extern u8 av1_s9w8s1_g_0041aea8[];
extern void av1_s9w8s1_fn_00362138(void);
extern void av1_s9w8s1_fn_003621d8(void);
extern void av1_s9w8s1_fn_0038d258(const char *fmt, ...);

s32 av1_s9w8s1_0035c078(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= 0x30)) {
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041ae68);
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041ae88, arg0);
        av1_s9w8s1_fn_0038d258((const char *)av1_s9w8s1_g_0041aea8);
        return -1;
    }
    av1_s9w8s1_fn_00362138();
    av1_s9w8s1_g_003e7640[arg0] = 0;
    av1_s9w8s1_g_003e7700[arg0] = 0;
    av1_s9w8s1_g_003e77c0[arg0] = 0;
    av1_s9w8s1_g_003e7550[arg0] = 0;
    av1_s9w8s1_fn_0035ac40(0xF);
    av1_s9w8s1_fn_0035aef8((s16)arg0);
    av1_s9w8s1_fn_0035acc8();
    av1_s9w8s1_fn_003621d8();
    return 0;
}
