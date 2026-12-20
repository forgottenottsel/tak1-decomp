#include "ps2_types.h"

extern s32 av1_s9w2s3_fn_0035b610(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_s9w2s3_fn_0035b7a8(void);
extern s32 av1_s9w2s3_fn_0035f8f0(s32 a0, s32 a1);
extern s32 av1_s9w2s3_fn_0035fe58(void);
extern s32 av1_s9w2s3_fn_00360768(void *out);
extern s32 av1_s9w2s3_fn_00360d60(void);
extern s32 av1_s9w2s3_fn_00361450(s32 a0);
extern s32 av1_s9w2s3_g_00456840[4];
extern s32 av1_s9w2s3_gp_0042c248;
extern s32 av1_s9w2s3_gp_0042c280;
extern s32 av1_s9w2s3_gp_0042c284;
extern void av1_s9w2s3_fn_0035bed0(s32 a0, s32 a1);
extern void av1_s9w2s3_fn_0035c268(s32 a0, s32 a1, s32 a2);
extern void av1_s9w2s3_fn_0035da78(s32 a0);
extern void av1_s9w2s3_fn_0035fe18(void);

s32 av1_s9w2s3_00369a88(s32 arg0, s32 arg1) {
    s32 buf[12];
    s32 tmp;
    s32 ret;

    ret = 0;
    if (av1_s9w2s3_gp_0042c248 == 0) {
        av1_s9w2s3_g_00456840[1] = av1_s9w2s3_fn_0035b7a8();
        tmp = av1_s9w2s3_fn_00361450(arg1);
        av1_s9w2s3_g_00456840[2] = tmp;
        av1_s9w2s3_fn_0035c268(av1_s9w2s3_g_00456840[1], tmp, arg1);
        av1_s9w2s3_fn_0035b610(0x7E, av1_s9w2s3_g_00456840[1], av1_s9w2s3_g_00456840[0], arg0);
        av1_s9w2s3_fn_0035da78(0);
        av1_s9w2s3_fn_0035fe18();
        av1_s9w2s3_gp_0042c284 = 0;
        if (arg1 != 0) {
            do {
                av1_s9w2s3_fn_00360768(buf);
                if (buf[9] == 1) {
                    ret = buf[1];
                }
            } while (ret != arg1);
        }
        av1_s9w2s3_gp_0042c248 = 1;
        av1_s9w2s3_gp_0042c284 = buf[1];
        av1_s9w2s3_gp_0042c280 = 0;
        return ret;
    }
    av1_s9w2s3_fn_00360768(buf);
    if (buf[1] != av1_s9w2s3_gp_0042c284) {
        av1_s9w2s3_gp_0042c284 = buf[1];
        ret = buf[2];
        av1_s9w2s3_gp_0042c280 = 0;
    } else if (av1_s9w2s3_fn_0035fe58() != 0) {
        if (av1_s9w2s3_gp_0042c280 == 0) {
            av1_s9w2s3_fn_0035f8f0(av1_s9w2s3_g_00456840[1], arg0);
            av1_s9w2s3_gp_0042c280 = 1;
        }
        av1_s9w2s3_fn_0035bed0(av1_s9w2s3_fn_00360d60(), 0);
        av1_s9w2s3_fn_0035da78(1);
    }
    return ret;
}
