#include "ps2_types.h"

extern s32 av1_s9w3s2_g_0042bdcc[];
extern s32 av1_s9w3s2_gp_0042bdc8;
extern u8 av1_s9w3s2_g_0041c120[];
extern u8 av1_s9w3s2_g_0041c140[];
extern u8 av1_s9w3s2_g_0041c178[];
extern u8 av1_s9w3s2_g_0041c198[];
extern u8 av1_s9w3s2_g_0041c1d0[];
extern u8 av1_s9w3s2_g_0041c1f8[];
extern void av1_s9w3s2_fn_0035ac40(s32 a0);
extern void av1_s9w3s2_fn_0035acc8(void);
extern void av1_s9w3s2_fn_0035af98(s32 a0);
extern void av1_s9w3s2_fn_00362138(void);
extern void av1_s9w3s2_fn_003621d8(void);
extern void av1_s9w3s2_fn_0038d258(const char *fmt, ...);

s32 av1_s9w3s2_00360ec0(s32 arg0, s32 arg1) {
    s32 tmp;

    if (arg0 == 0) {
        arg0 = 0x1FFFFF;
        arg1 = 0x1DFFFF;
    }
    tmp = arg0 & 0x1FFFF;
    if (tmp != 0x1FFFF) {
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c120);
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c140, arg0);
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c178);
        return -1;
    }
    tmp = arg1 & 0x1FFFF;
    if (tmp != 0x1FFFF) {
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c120);
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c198, arg1);
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c178);
        return -2;
    }
    if (arg0 == arg1) {
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c120);
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c1d0, arg0);
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041c1f8);
        return -3;
    }
    av1_s9w3s2_fn_00362138();
    av1_s9w3s2_gp_0042bdc8 = arg0;
    av1_s9w3s2_g_0042bdcc[0] = arg1;
    av1_s9w3s2_fn_0035ac40(0x67);
    av1_s9w3s2_fn_0035af98(arg0);
    av1_s9w3s2_fn_0035af98(arg1);
    av1_s9w3s2_fn_0035acc8();
    av1_s9w3s2_fn_003621d8();
    return 0;
}
