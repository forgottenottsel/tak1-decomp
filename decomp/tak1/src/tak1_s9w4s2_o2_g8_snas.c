#include "ps2_types.h"

extern f32 av1_s9w4s2_fn_0033f728(void);
extern s32 av1_s9w4s2_fn_0028c110(u8 *, s32, s32);
extern s32 av1_s9w4s2_fn_003403b0(u8 *, f32, f32);
extern s32 av1_s9w4s2_fn_00343040(u8 *, s32);
extern u8 *av1_s9w4s2_g_00421628;
extern u8 av1_s9w4s2_g_001169e0[];
extern u8 av1_s9w4s2_g_003efe70[];
extern u8 av1_s9w4s2_g_003f02c8[];
extern u8 av1_s9w4s2_g_00420da8[];
extern u8 av1_s9w4s2_g_00420db0[];
extern u8 av1_s9w4s2_g_00420db8[];
extern u8 av1_s9w4s2_g_00420f10[];
extern u8 av1_s9w4s2_g_00420f20[];
extern u8 av1_s9w4s2_g_00420f28[];
extern u8 av1_s9w4s2_g_00420f70[];
extern void av1_s9w4s2_fn_00335e88(u8 *, s32, u8 *, s32, s32);
extern void av1_s9w4s2_fn_00336040(u8 *, f32, f32, f32);
extern void av1_s9w4s2_fn_003360c8(u8 *, s32, f32, f32, f32);
extern void av1_s9w4s2_fn_003362c0(u8 *, s32, f32, f32);
extern void av1_s9w4s2_fn_0033a9f0(u8 *, s32);
extern void av1_s9w4s2_fn_0033aaa8(u8 *, s32, f32);
extern void av1_s9w4s2_fn_0033b310(u8 *, u8 *);
extern void av1_s9w4s2_fn_0033b338(u8 *, f32, f32, f32, f32);
extern void av1_s9w4s2_fn_0033b358(u8 *, f32, f32, f32);
extern void av1_s9w4s2_fn_0033b3b0(u8 *, s32, s32, s32, s32);
extern void av1_s9w4s2_fn_0033bc00(u8 *, u8 *, s32);
extern void av1_s9w4s2_fn_0033bdf0(u8 *, s32);
extern void av1_s9w4s2_fn_0033bf80(u8 *, f32, f32, f32);
extern void av1_s9w4s2_fn_0033bfb8(u8 *, s32);
extern void av1_s9w4s2_fn_0033bfd8(u8 *, f32, f32, f32, f32);
extern void av1_s9w4s2_fn_0033bff8(u8 *, f32, f32, f32);
extern void av1_s9w4s2_fn_0033c050(u8 *, s32, s32, s32, s32);
extern void av1_s9w4s2_fn_0033c080(u8 *, f32, f32, f32, f32);
extern void av1_s9w4s2_fn_0033c310(u8 *, u8 *, u8 *);
extern void av1_s9w4s2_fn_0033c328(u8 *, s32);
extern void av1_s9w4s2_fn_0033c630(u8 *, s32);
extern void av1_s9w4s2_fn_0033f838(u8 *, s32, s32, s32, s32, s32);
extern void av1_s9w4s2_fn_003404c8(u8 *, f32, f32, f32, f32);
extern void av1_s9w4s2_fn_00345800(u8 *, f32);

void av1_s9w4s2_001157a8(u8 *arg0) {
    s32 s3;
    u8 *s1;
    u8 *s2;

    s3 = av1_s9w4s2_fn_0028c110(av1_s9w4s2_g_003efe70, 0, 0);
    s1 = arg0 + 0x3e570;
    av1_s9w4s2_fn_0033f838(s1, s3, 9, 0, 1, 1);
    av1_s9w4s2_fn_003403b0(s1, 80.0f, 48.0f);
    av1_s9w4s2_fn_0033b310(s1, av1_s9w4s2_g_00420f70);
    av1_s9w4s2_fn_0033c630(s1, 1);
    av1_s9w4s2_fn_0033bfb8(
        s1,
        av1_s9w4s2_fn_00343040(
            av1_s9w4s2_g_003f02c8,
            *(s32 *)(*(u8 **)(av1_s9w4s2_g_00421628 + 0x51e0) + 0x44) + 1
        )
    );
    av1_s9w4s2_fn_00345800(arg0 + 0x44670, av1_s9w4s2_fn_0033f728() * 0.6f);
    av1_s9w4s2_fn_0033bff8(s1, 32.0f, -4.0f, 0.5f);
    av1_s9w4s2_fn_0033c050(s1, 1, 0xff, 2, 2);
    av1_s9w4s2_fn_0033bfd8(s1, 1.0f, 0.75f, 0.3f, 1.0f);
    av1_s9w4s2_fn_0033b310(s1, av1_s9w4s2_g_00420f10);
    av1_s9w4s2_fn_0033b338(s1, 0.82f, 0.48f, 0.14f, 1.0f);
    av1_s9w4s2_fn_0033b358(s1, 48.0f, -4.0f, 0.5f);
    av1_s9w4s2_fn_0033b3b0(s1, 1, 0xff, 2, 2);
    av1_s9w4s2_fn_0033bf80(s1, 42.0f, -4.0f, 0.0f);
    av1_s9w4s2_fn_003404c8(s1, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_s9w4s2_fn_0033bc00(s1, av1_s9w4s2_g_00420f20, 0x206);
    av1_s9w4s2_fn_0033bc00(s1, av1_s9w4s2_g_00420f28, 0x204);
    av1_s9w4s2_fn_0033c328(s1, 0x204);
    av1_s9w4s2_fn_0033aaa8(s1, 0, 0.75f);
    av1_s9w4s2_fn_0033a9f0(s1, 1);
    av1_s9w4s2_fn_0033bdf0(s1, 0x204);
    av1_s9w4s2_fn_0033c310(s1, av1_s9w4s2_g_001169e0, arg0);
    av1_s9w4s2_fn_0033c080(s1, 8.0f, 8.0f, 0.0f, 48.0f);
    s2 = arg0 + 0x44870;
    av1_s9w4s2_fn_00335e88(s2, 0, av1_s9w4s2_g_00420da8, s3, 0x1e);
    av1_s9w4s2_fn_00335e88(s2, 1, av1_s9w4s2_g_00420db0, s3, 0x17);
    av1_s9w4s2_fn_00335e88(s2, 2, av1_s9w4s2_g_00420db8, s3, 0x16);
    av1_s9w4s2_fn_00336040(s2, 32.0f, -4.0f, 0.0f);
    av1_s9w4s2_fn_003362c0(s2, 0, 0.8f, 0.8f);
    av1_s9w4s2_fn_003360c8(s2, 0, 40.0f, -4.0f, 0.0f);
}
