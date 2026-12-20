#include "ps2_types.h"

extern f32 av1_s9w6s2_fn_0033f728(void);
extern u8 av1_s9w6s2_g_003f0258[];
extern u8 av1_s9w6s2_g_00420f60[];
extern void av1_s9w6s2_fn_0033aaa8(u8 *a0, s32 a1, f32 f0);
extern void av1_s9w6s2_fn_0033b0f8(u8 *a0, s32 a1, f32 f0);
extern void av1_s9w6s2_fn_0033b310(u8 *self, u8 *a1);
extern void av1_s9w6s2_fn_0033b338(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w6s2_fn_0033b358(u8 *a0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w6s2_fn_0033b3b0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_s9w6s2_fn_0033d6d0(u8 *a0, u8 *a1);
extern void av1_s9w6s2_fn_0033d6f0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w6s2_fn_0033d730(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w6s2_fn_0033d750(u8 *self, s32 a1, u8 a2, s8 a3, s8 a4);
extern void av1_s9w6s2_fn_0033f838(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s9w6s2_fn_003402f0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w6s2_fn_00340348(u8 *self, f32 a, f32 b);
extern void av1_s9w6s2_fn_003403f0(s32 *p, s32 v);
extern void av1_s9w6s2_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);

void av1_s9w6s2_00114fa0(u8 *arg0) {
    f32 temp_f20;
    u8 *temp_s0;
    u8 *temp_v1;
    s32 ret;

    temp_s0 = arg0 + 0x6A30;
    av1_s9w6s2_fn_0033b0f8(arg0 + 0x1B0, 0, 0.2f);
    temp_v1 = *(u8 **)(arg0 + 0x1A0);
    ret = ((s32 (*)(u8 *))(size_t)(*(u32 *)(temp_v1 + 0x35C)))(arg0 + *(s16 *)(temp_v1 + 0x358));
    av1_s9w6s2_fn_0033f838(temp_s0, ret, 9, 0, 1, 1);
    temp_f20 = av1_s9w6s2_fn_0033f728() * 0.5f;
    av1_s9w6s2_fn_00340348(temp_s0, temp_f20, av1_s9w6s2_fn_0033f728() * 0.45f);
    av1_s9w6s2_fn_0033d6f0(temp_s0, 30.0f, -4.0f);
    av1_s9w6s2_fn_0033d730(temp_s0, 1.0f, 0.75f, 0.3f, 1.0f);
    av1_s9w6s2_fn_0033b338(temp_s0, 0.82f, 0.48f, 0.14f, 1.0f);
    av1_s9w6s2_fn_0033d750(temp_s0, 1, 0xFFU, 2, 2);
    av1_s9w6s2_fn_0033b358(temp_s0, 64.0f, -4.0f, 0.5f);
    av1_s9w6s2_fn_0033b3b0(temp_s0, 1, 0xFF, 2, 2);
    av1_s9w6s2_fn_0033b310(temp_s0, av1_s9w6s2_g_00420f60);
    av1_s9w6s2_fn_0033d6d0(temp_s0, av1_s9w6s2_g_003f0258);
    av1_s9w6s2_fn_003404c8(arg0 + 0x9B90, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_s9w6s2_fn_003404c8(temp_s0, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_s9w6s2_fn_003402f0(arg0 + 0xCB30, 0.0f, 20.0f);
    av1_s9w6s2_fn_003403f0((s32 *)temp_s0, 0x6000);
    av1_s9w6s2_fn_0033aaa8(temp_s0, 0, 0.75f);
}
