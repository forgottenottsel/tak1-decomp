#include "ps2_types.h"

extern s32 av1_s9w14s3_fn_002b3ac0(s32 a0, s32 a1, f32 f0, f32 f1, f32 f2, f32 f3, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_s9w14s3_g_004214c8;

void *av1_s9w14s3_0010e108(u8 *a0, s32 a1) {
    *(f32 *)(a0 + 4) = 0.35f;
    *(f32 *)(a0 + 8) = 0.75f;
    *(f32 *)(a0 + 0xc) = 0.9f;
    *(f32 *)(a0 + 0x10) = 0.5f;
    *(f32 *)(a0 + 0x14) = 0.5f;
    *(f32 *)(a0 + 0x20) = 1.0f;
    *(s32 *)(a0 + 0x24) = 0x508050;
    *(s32 *)(a0 + 0x1c) = a1;
    if (a1 < 0) {
        *(s32 *)(a0 + 0) = 0;
    } else {
        *(s32 *)(a0 + 0) = av1_s9w14s3_fn_002b3ac0(av1_s9w14s3_g_004214c8, a1, 256.0f, 224.0f, 1.0f, 1.0f, 0x100, 0x1000, 0x508050, 0x80);
    }
    return a0;
}
