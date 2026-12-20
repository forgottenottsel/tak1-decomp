#include "ps2_types.h"

extern s32 av1_s9w17s3_fn_003857f0(s32 a0, s32 a1);
extern s32 av1_s9w17s3_g_003ea4dc;
extern void av1_s9w17s3_fn_00383618(s32 a0);
extern void av1_s9w17s3_fn_00383678(s32 a0);
extern void av1_s9w17s3_fn_00385f38(s32 a0, s32 a1);

s32 av1_s9w17s3_00383240(s32 a0) {
    s32 ret;
    av1_s9w17s3_fn_00383618(av1_s9w17s3_g_003ea4dc);
    ret = av1_s9w17s3_fn_003857f0(av1_s9w17s3_g_003ea4dc, a0);
    av1_s9w17s3_fn_00383678(av1_s9w17s3_g_003ea4dc);
    return ret;
}
void av1_s9w17s3_00383290(s32 a0) {
    av1_s9w17s3_fn_00383618(av1_s9w17s3_g_003ea4dc);
    av1_s9w17s3_fn_00385f38(av1_s9w17s3_g_003ea4dc, a0);
    av1_s9w17s3_fn_00383678(av1_s9w17s3_g_003ea4dc);
}
