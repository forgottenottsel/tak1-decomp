#include "ps2_types.h"

extern s32 av1_s9w8s3_fn_0035abc8(u32 a0, u32 a1, u32 a2);
extern s32 av1_s9w8s3_fn_00360d98(void);
extern s32 av1_s9w8s3_gp_0042bd48;
extern s32 av1_s9w8s3_gp_0042bd68;
extern s32 av1_s9w8s3_gp_0042be98;
extern s8 av1_s9w8s3_gp_0042be08;
extern u16 av1_s9w8s3_g_0044b280[0x400];
extern u16 av1_s9w8s3_g_0044ba80[0x100];
extern u32 av1_s9w8s3_gp_0042be58;
extern void av1_s9w8s3_fn_0035bed0(s32 a0, s32 a1);
extern void av1_s9w8s3_fn_00362138(void);
extern void av1_s9w8s3_fn_003621d8(void);

s32 av1_s9w8s3_0035da78(u32 arg0) {
    s32 ret;
    s32 i;

    av1_s9w8s3_fn_00362138();
    if (arg0 == 0) {
        while (av1_s9w8s3_fn_00360d98() == 1) {
        }
    } else if (av1_s9w8s3_fn_00360d98() == 1) {
        av1_s9w8s3_fn_003621d8();
        return -1;
    }
    if (av1_s9w8s3_gp_0042be08 == 0) {
        av1_s9w8s3_fn_0035bed0(-1, 0);
    }
    av1_s9w8s3_gp_0042be08 = 0;
    av1_s9w8s3_g_0044b280[0] = 0x46;
    av1_s9w8s3_g_0044b280[1] = (u16)av1_s9w8s3_gp_0042be58;
    for (i = 0; i < av1_s9w8s3_gp_0042bd48 + 2; i++) {
        av1_s9w8s3_g_0044ba80[i] = av1_s9w8s3_g_0044b280[i];
    }
    av1_s9w8s3_gp_0042bd68 = 1;
    if (av1_s9w8s3_gp_0042be98 == 1) {
        av1_s9w8s3_gp_0042be98 = 2;
    }
    av1_s9w8s3_fn_0035abc8(0U, (u32)(size_t)av1_s9w8s3_g_0044ba80, arg0);
    ret = av1_s9w8s3_gp_0042bd48;
    av1_s9w8s3_gp_0042bd48 = 0;
    av1_s9w8s3_gp_0042be58 = 0;
    av1_s9w8s3_fn_003621d8();
    return ret;
}
