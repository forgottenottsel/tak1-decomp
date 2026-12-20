#include "ps2_types.h"

extern s32 av1_s9w1s3_fn_00372c48(u8 *a0);
extern u8 av1_g_0041dbd8[];
extern u8 av1_g_0041dbf8[];
extern u8 av1_s9w1s3_g_0041dbd8[];
extern u8 av1_s9w1s3_g_0041dbf8[];
extern void av1_fn_00370208(void *ctx, const char *msg);
extern void av1_fn_00372c48(s32 a0);
extern void av1_s9w1s3_fn_00370208(u8 *ctx, const char *msg);

s32 av1_s9w1s3_00374920(u8 *arg0) {
    s32 temp_v0;
    u8 *var_s1;

    if (*(s32 *)(arg0 + 0x174) == 3 && *(s32 *)(arg0 + 0x120) != 0) {
        av1_s9w1s3_fn_00370208(arg0, (const char *)av1_s9w1s3_g_0041dbd8);
        *(s32 *)(arg0 + 0x120) = 0;
    }
    switch (*(s32 *)(arg0 + 0x174)) {
    case 3:
        var_s1 = *(u8 **)(arg0 + 0x1C0);
        break;
    case 1:
        var_s1 = *(u8 **)(arg0 + 0x1D0);
        break;
    case 2:
        var_s1 = *(u8 **)(arg0 + 0x1E0);
        break;
    default:
        var_s1 = *(u8 **)(arg0 + 0x1C0);
        av1_s9w1s3_fn_00370208(arg0, (const char *)av1_s9w1s3_g_0041dbf8);
        break;
    }
    temp_v0 = av1_s9w1s3_fn_00372c48(arg0);
    if (temp_v0 != 0) {
        *(s32 *)(var_s1 + 0x28) = 1;
    }
    return temp_v0;
}
