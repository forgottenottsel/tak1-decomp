#include "ps2_types.h"

extern s32 av1_s9w5s6_fn_00343d20(u8 *a0, u8 *a1);
extern u8 av1_s9w5s6_g_003f1848[];
extern u8 av1_s9w5s6_g_00421d98[];
extern void av1_s9w5s6_fn_00337830(u8 *a0, u8 *a1);
extern void av1_s9w5s6_fn_003378f0(u8 *a0);
extern void av1_s9w5s6_fn_0033f5a8(u8 *a0, u8 *a1);
extern void av1_s9w5s6_fn_00340248(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s6_fn_00340f10(u8 *p);
extern void av1_s9w5s6_fn_00345770(u8 *p0, f32 f0);

void av1_s9w5s6_00126ae8(u8 *arg0) {
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_s2;
    u8 *temp_s3;
    u8 *var_s1;
    f32 temp_f13;
    u8 *temp_s0;
    s32 var_s5;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;

    temp_s0 = arg0 + 0x45F0;
    temp_s1 = arg0 + 0x41F0;
    temp_s3 = arg0 + 0x4CC0;
    temp_s2 = arg0 + 0x43F0;
    var_s5 = 0;
    av1_s9w5s6_fn_00337830(temp_s0, av1_s9w5s6_g_00421d98);
    av1_s9w5s6_fn_003378f0(temp_s0);
    av1_s9w5s6_fn_0033f5a8(arg0, temp_s1);
    temp_s0_2 = arg0 + 0x4AC0;
    av1_s9w5s6_fn_0033f5a8(arg0, temp_s3);
    av1_s9w5s6_fn_0033f5a8(arg0, temp_s2);
    av1_s9w5s6_fn_00345770(temp_s1, 24.0f);
    var_s1 = arg0 + 0x4EC0;
    av1_s9w5s6_fn_00340248(temp_s1, 540.0f, 40.0f);
    av1_s9w5s6_fn_00345770(temp_s2, 24.0f);
    av1_s9w5s6_fn_00340248(temp_s2, 320.0f, 44.0f);
    av1_s9w5s6_fn_00345770(temp_s3, 24.0f);
    av1_s9w5s6_fn_00340248(temp_s3, 320.0f, 20.0f);
    av1_s9w5s6_fn_0033f5a8(arg0, temp_s0_2);
    av1_s9w5s6_fn_00343d20(temp_s0_2, av1_s9w5s6_g_003f1848);
    av1_s9w5s6_fn_00345770(temp_s0_2, 60.0f);
    av1_s9w5s6_fn_00340248(temp_s0_2, 80.0f, 350.0f);
    av1_s9w5s6_fn_00340f10(temp_s0_2);
    do {
        av1_s9w5s6_fn_0033f5a8(arg0, var_s1);
        temp_v0 = *(u8 **)(var_s1 + 0x1A0);
        (*(void (**)(u8 *, f32))(temp_v0 + 0x3AC))(var_s1 + *(s16 *)(temp_v0 + 0x3A8), 20.0f);
        temp_f13 = (f32)var_s5;
        temp_v0_2 = *(u8 **)(var_s1 + 0x1A0);
        var_s5 += 1;
        (*(void (**)(u8 *, f32, f32))(temp_v0_2 + 0xA4))(var_s1 + *(s16 *)(temp_v0_2 + 0xA0), 8.0f, (temp_f13 * 24.0f) + 352.0f);
        temp_v0_3 = *(u8 **)(var_s1 + 0x1A0);
        (*(void (**)(u8 *, f32))(temp_v0_3 + 0x41C))(var_s1 + *(s16 *)(temp_v0_3 + 0x418), 20.0f);
        var_s1 += 0x200;
    } while (var_s5 < 6);
    *(s32 *)(arg0 + 0x6AC0) = 0;
    (*(void (**)(u8 *, s32))(*(u8 **)(arg0 + 0x1A0) + 0x33C))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x338), 0);
    (*(void (**)(u8 *, s32))(*(u8 **)(arg0 + 0x1A0) + 0x34C))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x348), 0);
    (*(void (**)(u8 *, s32))(*(u8 **)(arg0 + 0x1A0) + 0x35C))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x358), 0);
    *(s8 *)(arg0 + 0x81D0) = 1;
}
