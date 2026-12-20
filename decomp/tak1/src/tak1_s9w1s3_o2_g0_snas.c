#include "ps2_types.h"

extern f32 av1_s9w1s3_fn_002be0f8(s32 a0, s32 a1);
extern u8 *av1_s9w1s3_fn_002ae140(s32 a0);
extern u8 av1_g_004442a8[];
extern u8 av1_s9w1s3_g_004442a8[];
extern void av1_fn_001b93c0(s32 a0, s32 a1);
extern void av1_fn_001c19a0(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_002ae140(s32 a0, s32 a1);
extern void av1_fn_002be0f8(void);
extern void av1_fn_002c3920(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_s9w1s3_fn_001b93c0(u8 *a0, s32 a1);
extern void av1_s9w1s3_fn_001c19a0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s9w1s3_fn_002c3920(u8 *a0, s32 a1, s32 a2, u8 *a3, s32 a4);

void av1_s9w1s3_001700a0(s32 arg0, s32 arg1) {
    f32 f23;
    f32 f22;
    f32 f21;
    f32 f20;
    f32 m1;
    f32 m2;
    f32 out;
    u8 *temp_v0;
    u8 *temp_v1;

    f23 = av1_s9w1s3_fn_002be0f8(arg0, arg1);
    f22 = av1_s9w1s3_fn_002be0f8(arg0, arg1);
    f21 = av1_s9w1s3_fn_002be0f8(arg0, arg1);
    f20 = av1_s9w1s3_fn_002be0f8(arg0, arg1);
    temp_v0 = av1_s9w1s3_fn_002ae140(0);
    m1 = f20 * f22;
    m2 = f20 * f21;
    out = f20;
    if (m1 <= f20) {
        out = m1 + 100.0f;
    }
    temp_v1 = temp_v0 + 0x10;
    if (*(f32 *)(temp_v1 + 4) != out) {
        *(f32 *)(temp_v1 + 4) = out;
        *(u8 *)(temp_v1 + 0x90) = 1;
        *(u8 *)(temp_v1 + 0x70) = 1;
    }
    if (*(f32 *)(temp_v1 + 0x10) != m2) {
        *(f32 *)(temp_v1 + 0x10) = m2;
        *(u8 *)(temp_v1 + 0x90) = 1;
    }
    if (*(f32 *)(temp_v1 + 0x14) != m1) {
        *(f32 *)(temp_v1 + 0x14) = m1;
        *(u8 *)(temp_v1 + 0x90) = 1;
    }
    *(f32 *)(temp_v1 + 0x24) = f23;
}
void av1_s9w1s3_001beb80(u8 *arg0, f32 fparg0) {
    f32 temp_f0;
    f32 temp_f1;
    s32 var_v0;

    var_v0 = 1;
    if (*(f32 *)(arg0 + 0x2A0) == 0.0f) {
        var_v0 = 0;
    }
    if (!(var_v0 & 0xFF) || !(fparg0 < *(f32 *)(arg0 + 0x298))) {
        temp_f0 = *(f32 *)(arg0 + 0x29C);
        *(f32 *)(arg0 + 0x298) = fparg0;
        if (temp_f0 < fparg0) {
            *(f32 *)(arg0 + 0x298) = temp_f0;
        }
        if (*(f32 *)(arg0 + 0x298) < 0.01f) {
            *(f32 *)(arg0 + 0x298) = 0.0f;
        }
        temp_f1 = *(f32 *)(arg0 + 0x298);
        if (temp_f1 >= 1.0f) {
            *(s32 *)(arg0 + 0x294) = 0;
            return;
        }
        if (temp_f1 > 0.2f) {
            *(s32 *)(arg0 + 0x294) = 1;
            return;
        }
        if (temp_f1 > 0.0f) {
            *(s32 *)(arg0 + 0x294) = 2;
            return;
        }
        if (*(s32 *)(arg0 + 0x294) != 3) {
            av1_s9w1s3_fn_001b93c0(arg0, 0);
            av1_s9w1s3_fn_001c19a0(arg0, 0, 1, 1, 0, 1);
            av1_s9w1s3_fn_002c3920(av1_s9w1s3_g_004442a8, 0xA00D1, 0, arg0, 0);
            *(s32 *)(arg0 + 0x294) = 3;
        }
    }
}
