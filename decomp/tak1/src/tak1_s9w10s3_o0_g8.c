#include "ps2_types.h"

extern char av1_s9w10s3_g_0041aa98[];
extern char av1_s9w10s3_g_0041aac0[];
extern char av1_s9w10s3_g_0041aae8[];
extern s32 av1_s9w10s3_g_0042be50;
extern s32 av1_s9w10s3_g_0042be54;
extern void av1_s9w10s3_fn_0038d258(const char *fmt, ...);

void av1_s9w10s3_0035ac40(s16 a0)
{
    if (av1_s9w10s3_g_0042be54 != -1) {
        av1_s9w10s3_fn_0038d258(av1_s9w10s3_g_0041aa98);
        av1_s9w10s3_fn_0038d258(av1_s9w10s3_g_0041aac0, av1_s9w10s3_g_0042be54);
        av1_s9w10s3_fn_0038d258(av1_s9w10s3_g_0041aae8);
    } else {
        av1_s9w10s3_g_0042be50 = 0;
        av1_s9w10s3_g_0042be54 = a0;
    }
}
