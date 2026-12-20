#include "ps2_types.h"

struct s9_35ed10_req {
    s32 a0;
    s32 a1;
    u32 a2;
    s32 a3;
};

extern s32 av1_s9w8s3_fn_0038b6e0(s32 a0);
extern s32 av1_s9w8s3_fn_0038b800(s32 a0);
extern s32 av1_s9w8s3_fn_0038b820(void *a0, s32 a1);
extern s32 av1_s9w8s3_g_0042cf9c[4];
extern s32 av1_s9w8s3_gp_0042bea0;
extern u8 av1_s9w8s3_g_0041b640[0x100];
extern u8 av1_s9w8s3_g_0041b660[0x100];
extern u8 av1_s9w8s3_g_0041b678[0x100];
extern u8 av1_s9w8s3_g_0041b6b0[0x100];
extern u8 av1_s9w8s3_g_0041b6f0[0x100];
extern void av1_s9w8s3_fn_00362138(void);
extern void av1_s9w8s3_fn_003621d8(void);
extern void av1_s9w8s3_fn_0038d258(const void *fmt, ...);

s32 av1_s9w8s3_0035ed10(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    struct s9_35ed10_req req;

    if (arg3 != 1 && arg3 != 0) {
        av1_s9w8s3_fn_0038d258(av1_s9w8s3_g_0041b640);
        av1_s9w8s3_fn_0038d258(av1_s9w8s3_g_0041b660);
        av1_s9w8s3_fn_0038d258(av1_s9w8s3_g_0041b678);
        return -1;
    }
    if (arg2 > 0xFFFFFU) {
        av1_s9w8s3_fn_0038d258(av1_s9w8s3_g_0041b640);
        av1_s9w8s3_fn_0038d258(av1_s9w8s3_g_0041b6b0, arg2);
        return -1;
    }
    av1_s9w8s3_fn_00362138();
    av1_s9w8s3_fn_0038b6e0(0);
    if (av1_s9w8s3_gp_0042bea0 != 0) {
        while (av1_s9w8s3_fn_0038b800(av1_s9w8s3_g_0042cf9c[0]) >= 0) {
        }
    }
    av1_s9w8s3_gp_0042bea0 = 1;
    av1_s9w8s3_fn_0038b6e0(0);
    req.a0 = arg0;
    req.a1 = arg1;
    req.a2 = arg2;
    req.a3 = 0;
    if ((av1_s9w8s3_g_0042cf9c[0] = av1_s9w8s3_fn_0038b820(&req, 1)) == 0) {
        av1_s9w8s3_fn_0038d258(av1_s9w8s3_g_0041b640);
        av1_s9w8s3_fn_0038d258(av1_s9w8s3_g_0041b6f0);
        av1_s9w8s3_gp_0042bea0 = 0;
        av1_s9w8s3_fn_003621d8();
        return -1;
    }
    if (arg3 == 1) {
        while (av1_s9w8s3_fn_0038b800(av1_s9w8s3_g_0042cf9c[0]) >= 0) {
        }
    }
    av1_s9w8s3_fn_003621d8();
    return 0;
}
