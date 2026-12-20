#include "ps2_types.h"

extern f32 av1_s9w14s1_fn_0011d618(f32 f0);
extern f32 av1_s9w14s1_fn_0011d628(f32 f0, s32 a0);
extern f32 av1_s9w14s1_gp_004215a8[2];
extern f32 av1_s9w14s1_gp_004215b8[2];
extern f32 av1_s9w14s1_gp_004215c8[2];
extern f32 av1_s9w14s1_gp_004215d8[2];
extern f32 av1_s9w14s1_gp_004215e8[2];
extern u8 *av1_s9w14s1_fn_0011d640(f32 f12, f32 f13);
extern u8 *av1_s9w14s1_gp_00421598[2];

void av1_s9w14s1_0011d8e8(s32 arg0, u8 *arg1, s32 arg2) {
    f32 temp_f20;
    u8 **temp_s0;
    u8 *temp_a2;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_a1_3;
    u8 *vt0;
    u8 *vt1;
    u8 *vt2;
    u8 *vt3;

    temp_s0 = &av1_s9w14s1_gp_00421598[arg2];
    if (*temp_s0 == NULL) {
        temp_f20 = av1_s9w14s1_fn_0011d618(av1_s9w14s1_gp_004215a8[arg2]) + av1_s9w14s1_gp_004215d8[arg2];
        *temp_s0 = av1_s9w14s1_fn_0011d640(temp_f20, av1_s9w14s1_fn_0011d628(av1_s9w14s1_gp_004215b8[arg2], arg0) + av1_s9w14s1_gp_004215e8[arg2]);
    }
    temp_a2 = *temp_s0;
    vt0 = *(u8 **)(temp_a2 + 0x1a0);
    (*(void (**)(u8 *, u8 *))(vt0 + 0x32c))(temp_a2 + *(s16 *)(vt0 + 0x328), arg1);
    temp_a1 = *temp_s0;
    vt1 = *(u8 **)(temp_a1 + 0x1a0);
    (*(void (**)(u8 *))(vt1 + 0x1ac))(temp_a1 + *(s16 *)(vt1 + 0x1a8));
    temp_a1_2 = *temp_s0;
    vt2 = *(u8 **)(temp_a1_2 + 0x1a0);
    (*(void (**)(u8 *, f32, f32))(vt2 + 0xe4))(temp_a1_2 + *(s16 *)(vt2 + 0xe0), 0.5f, 0.5f);
    temp_a1_3 = *temp_s0;
    vt3 = *(u8 **)(temp_a1_3 + 0x1a0);
    (*(void (**)(u8 *))(vt3 + 0x1d4))(temp_a1_3 + *(s16 *)(vt3 + 0x1d0));
    av1_s9w14s1_gp_004215c8[arg2] = 3.0f;
}
