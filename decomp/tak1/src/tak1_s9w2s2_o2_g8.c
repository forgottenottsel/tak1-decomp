#include "ps2_types.h"

extern s32 av1_gp_00421ee0;
extern s32 av1_s9w2s2_fn_0010f650(s32 a0);
extern s32 av1_s9w2s2_fn_0010f6c0(s32 a0);
extern s32 av1_s9w2s2_fn_0010f730(s32 a0);
extern s32 av1_s9w2s2_fn_0010f7a0(s32 a0);
extern s32 av1_s9w2s2_fn_0010f810(s32 a0);
extern s32 av1_s9w2s2_fn_0010f880(s32 a0);
extern u8 *av1_gp_0042a8fc;
extern u8 *av1_s9w2s2_gp_0042a8fc;
extern u8 av1_g_004048b8[];
extern u8 av1_g_00420c78[];
extern u8 av1_g_00420c88[];
extern u8 av1_s9w2s2_g_004048b8[];
extern u8 av1_s9w2s2_g_00420c78[];
extern u8 av1_s9w2s2_g_00420c88[];
extern void *av1_s9w2s2_gp_00421ee0;
extern void av1_fn_0010f650(s32 a0);
extern void av1_fn_0010f6c0(s32 a0, s32 a1);
extern void av1_fn_0010f730(s32 a0, s32 a1);
extern void av1_fn_0010f7a0(s32 a0);
extern void av1_fn_0010f810(s32 a0);
extern void av1_fn_0010f880(s32 a0);
extern void av1_fn_0012e5b8(u8 *a0);
extern void av1_fn_00287fe0(s32 a0, s32 a1);
extern void av1_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_fn_00343ab0(u8 *a0, s32 a1);
extern void av1_s9w2s2_fn_0012e5b8(u8 *a0);
extern void av1_s9w2s2_fn_00287fe0(u8 *a0, s32 a1, f32 a2, f32 a3);
extern void av1_s9w2s2_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_s9w2s2_fn_00343ab0(u8 *a0, s32 a1);

void av1_s9w2s2_0011b930(u8 *arg0) {
    if ((*(s32 (**)(void *))(*(u8 **)(arg0 + 0x1a0) + 0x35c))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x358)) != 0) {
        if ((*(s32 (**)(void *, s32))(*(u8 **)av1_s9w2s2_gp_0042a8fc + 0x2c))(av1_s9w2s2_gp_0042a8fc + *(s16 *)(*(u8 **)av1_s9w2s2_gp_0042a8fc + 0x28), 0) != 0) {
            if (av1_s9w2s2_fn_0010f650(-1) != 0) {
                av1_s9w2s2_fn_00287fe0(av1_s9w2s2_g_00420c88, 0, 1.0f, 2.0f);
                (*(s32 (**)(void *))(*(u8 **)(arg0 + 0x1a0) + 0x39c))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x398));
            }
            if (av1_s9w2s2_fn_0010f6c0(-1) != 0) {
                av1_s9w2s2_fn_00287fe0(av1_s9w2s2_g_00420c78, 0, 1.0f, 0.0f);
                (*(s32 (**)(void *))(*(u8 **)(arg0 + 0x1a0) + 0x3a4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x3a0));
            }
            if (av1_s9w2s2_fn_0010f730(-1) != 0) {
                (*(void (**)(void *))(*(u8 **)(arg0 + 0x1a0) + 0x3ac))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x3a8));
            }
            if (av1_s9w2s2_fn_0010f7a0(-1) != 0) {
                (*(void (**)(void *))(*(u8 **)(arg0 + 0x1a0) + 0x3b4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x3b0));
            }
            if (av1_s9w2s2_fn_0010f880(-1) != 0) {
                (*(void (**)(void *))(*(u8 **)(arg0 + 0x1a0) + 0x3c4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x3c0));
            }
            if (av1_s9w2s2_fn_0010f810(-1) != 0) {
                (*(void (**)(void *))(*(u8 **)(arg0 + 0x1a0) + 0x3bc))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x3b8));
            }
        }
    }
}
void av1_s9w2s2_0012e2b8(u8 *arg0, s32 arg1) {
    *(void **)(arg0 + 0x1a0) = av1_s9w2s2_g_004048b8;
    av1_s9w2s2_fn_0012e5b8(arg0);

    if (av1_s9w2s2_gp_00421ee0 == (void *)arg0) {
        av1_s9w2s2_gp_00421ee0 = *(void **)(arg0 + 0x15d0);
    } else {
        u8 *cur;
        cur = (u8 *)av1_s9w2s2_gp_00421ee0;
        while (*(u8 **)(cur + 0x15d0) != arg0) {
            cur = *(u8 **)(cur + 0x15d0);
        }
        *(void **)(cur + 0x15d0) = *(void **)(arg0 + 0x15d0);
    }

    av1_s9w2s2_fn_00343ab0(arg0 + 0x13d0, 2);
    av1_s9w2s2_fn_00343ab0(arg0 + 0x11d0, 2);
    av1_s9w2s2_fn_00343ab0(arg0 + 0xfd0, 2);
    av1_s9w2s2_fn_00343ab0(arg0 + 0xdd0, 2);
    av1_s9w2s2_fn_0033f4a0(arg0 + 0xc20, 2);
    av1_s9w2s2_fn_0033f4a0(arg0 + 0xa70, 2);
    av1_s9w2s2_fn_0033f4a0(arg0 + 0x8c0, 2);
    av1_s9w2s2_fn_0033f4a0(arg0 + 0x710, 2);
    av1_s9w2s2_fn_0033f4a0(arg0 + 0x560, 2);
    av1_s9w2s2_fn_0033f4a0(arg0 + 0x3b0, 2);
    av1_s9w2s2_fn_00343ab0(arg0 + 0x1b0, 2);
    av1_s9w2s2_fn_0033f4a0(arg0, arg1);
}
