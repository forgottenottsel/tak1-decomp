#include "ps2_types.h"

extern void *av1_s9w16s3_fn_002be098(s32 a0, s32 a1);

void av1_s9w16s3_0017f1c0(s32 arg0, s32 arg1) {
    u8 **temp_s3;
    s32 temp_s0;

    temp_s3 = (u8 **)av1_s9w16s3_fn_002be098(arg0, arg1);
    temp_s0 = (s32)(size_t)av1_s9w16s3_fn_002be098(arg0, arg1);
    *(s32 *)(*temp_s3 + (temp_s0 << 2)) = (s32)(size_t)av1_s9w16s3_fn_002be098(arg0, arg1);
}
void av1_s9w16s3_002f8cb8(u8 *arg0) {
    f32 *src;
    f32 *dst;

    src = (f32 *)(arg0 + 0x2a0);
    dst = (f32 *)(arg0 + 0x300);
    *(OpenTakVec4 *)(arg0 + 0x2f0) = *(OpenTakVec4 *)(arg0 + 0x290);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    *(OpenTakVec4 *)(arg0 + 0x330) = *(OpenTakVec4 *)(arg0 + 0x2d0);
    *(OpenTakVec4 *)(arg0 + 0x340) = *(OpenTakVec4 *)(arg0 + 0x2e0);
}
