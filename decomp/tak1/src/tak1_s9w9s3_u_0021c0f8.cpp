#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern u8 av1_s9w9s3_gp_00427e28[4];
extern u8 av1_s9w9s3_gp_00427e38[4];
extern u8 av1_s9w9s3_g_003e53f0[];
extern void av1_s9w9s3_fn_0021bc60(s32 a0, s32 a1, void *a2, void *a3);
extern s32 av1_s9w9s3_fn_002213f0(void);
extern void av1_s9w9s3_fn_0038131c(s32 a0, s32 a1);

void av1_s9w9s3_0021c0f8(s32 arg0, s32 arg1, u8 arg2) {
    if (av1_s9w9s3_fn_002213f0() == 0) {
        av1_s9w9s3_fn_0038131c(arg1, arg0);
        return;
    }
    av1_s9w9s3_fn_0021bc60(arg0, arg1, arg2 ? av1_s9w9s3_gp_00427e28 : av1_s9w9s3_gp_00427e38, av1_s9w9s3_g_003e53f0);
}
#ifdef __cplusplus
}
#endif
