#include "ps2_types.h"

extern s32 av1_fn_00346330(u8 *a0);
extern s32 av1_g_00447210;
extern s32 av1_s9w2s4_fn_00346330(u8 *a0);
extern s32 av1_s9w2s4_g_00447210;
extern void av1_fn_0033f838(u8 *self);
extern void av1_fn_0033f8b8(u8 *self);
extern void av1_fn_00340028(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00340248(u8 *a0, f32 f0, f32 f1);
extern void av1_fn_003402e0(u8 *a0, f32 f0, f32 f1);
extern void av1_fn_00340348(u8 *self, f32 a, f32 b);
extern void av1_fn_003403f0(s32 *p, s32 v);
extern void av1_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_00340888(u8 *self, u32 idx, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_00340930(u8 *self, u32 idx, f32 x, f32 y);
extern void av1_s9w2s4_fn_0033f838(u8 *self, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_s9w2s4_fn_0033f8b8(u8 *self);
extern void av1_s9w2s4_fn_00340028(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_s9w2s4_fn_00340248(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w2s4_fn_003402e0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w2s4_fn_00340348(u8 *self, f32 a, f32 b);
extern void av1_s9w2s4_fn_003403f0(s32 *p, s32 v);
extern void av1_s9w2s4_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w2s4_fn_00340888(u8 *self, u32 idx, f32 r, f32 g, f32 b, f32 a);
extern void av1_s9w2s4_fn_00340930(u8 *self, u32 idx, f32 x, f32 y);

void av1_s9w2s4_0033b3e8(u8 *arg0) {
    s32 temp_a2;
    s32 var_s3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *var_s2;

    temp_s0 = arg0 + 0x1C0;
    av1_s9w2s4_fn_00340028(temp_s0, *(s32 *)(arg0 + 0x14), *(s32 *)(arg0 + 0x18), 0, 1, 1);
    av1_s9w2s4_fn_00340248(temp_s0, *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x3C), *(f32 *)(arg0 + 0x30) * *(f32 *)(arg0 + 0x40));
    av1_s9w2s4_fn_003402e0(temp_s0, *(f32 *)(arg0 + 0x3C), *(f32 *)(arg0 + 0x40));
    av1_s9w2s4_fn_00340348(temp_s0, *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30));
    av1_s9w2s4_fn_003404c8(temp_s0, *(f32 *)(arg0 + 0x54), *(f32 *)(arg0 + 0x58), *(f32 *)(arg0 + 0x5C), *(f32 *)(arg0 + 0x50));
    var_s3 = 0;
    var_s2 = arg0 + 0x84;
    for (; var_s3 < 4; var_s3++) {
        av1_s9w2s4_fn_00340888(arg0 + 0x1C0, (u32)var_s3, *(f32 *)(var_s2 - 0xC), *(f32 *)(var_s2 - 8), *(f32 *)(var_s2 - 4), *(f32 *)(var_s2 + 0));
        var_s2 += 0x20;
    }
    temp_a2 = *(s32 *)(arg0 + 0x18);
    temp_s0_2 = arg0 + 0x3160;
    if (temp_a2 == 0x12345678) {
        av1_s9w2s4_fn_00340028(temp_s0_2, *(s32 *)(arg0 + 0x14), 0x12345678, 0, 1, 1);
    } else {
        av1_s9w2s4_fn_00340028(temp_s0_2, *(s32 *)(arg0 + 0x14), temp_a2 - 9, 0, 1, 1);
    }
    av1_s9w2s4_fn_00340348(temp_s0_2, *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30));
    av1_s9w2s4_fn_00346330(temp_s0_2);
}
void av1_s9w2s4_0033c630(u8 *arg0, s32 arg1) {
    u8 *temp_s1;
    u8 *temp_s0;

    temp_s1 = arg0 + 0x8000;
    *(s8 *)(temp_s1 + 0x32F4) = (s8)arg1;
    if (arg1 != 0) {
        temp_s0 = arg0 + 0xAF40;
        av1_s9w2s4_fn_0033f838(temp_s0, av1_s9w2s4_g_00447210, 0x12345678, 0, 1, 1);
        av1_s9w2s4_fn_003402e0(temp_s0, 0.5f, 0.5f);
        av1_s9w2s4_fn_00340348(temp_s0, 16.0f, 16.0f);
        av1_s9w2s4_fn_00340248(temp_s0, 0.0f, 0.0f);
        av1_s9w2s4_fn_003403f0((s32 *)temp_s0, -0x8C);
        av1_s9w2s4_fn_00340930(temp_s0, 1U, 0.0f, (*(f32 *)(temp_s1 + 0x2F70)) * 0.5f);
        av1_s9w2s4_fn_00340930(temp_s0, 2U, 0.0f, (*(f32 *)(temp_s1 + 0x2F70)) * -0.5f);
        av1_s9w2s4_fn_00340888(temp_s0, 0U, 0.306f, 0.486f, 0.627f, 0.8f);
        av1_s9w2s4_fn_00340888(temp_s0, 1U, 0.306f, 0.486f, 0.627f, 0.8f);
        av1_s9w2s4_fn_00340888(temp_s0, 2U, 0.129f, 0.231f, 0.424f, 0.8f);
        av1_s9w2s4_fn_00340888(temp_s0, 3U, 0.129f, 0.231f, 0.424f, 0.8f);
        return;
    }
    av1_s9w2s4_fn_0033f8b8(arg0 + 0xAF40);
}
