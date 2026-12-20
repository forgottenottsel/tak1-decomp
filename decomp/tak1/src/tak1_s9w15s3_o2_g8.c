#include "ps2_types.h"

extern f32 av1_s9w15s3_fn_002249d0(u8 *a0, f32 f0);
extern f32 av1_s9w15s3_fn_002249e0(u8 *a0, f32 f0);
extern f32 av1_s9w15s3_fn_00224a40(u8 *a0, f32 f0);
extern f32 av1_s9w15s3_gp_00428184;
extern void av1_s9w15s3_fn_001b1bd8(u8 *a0, f32 f0);
extern void av1_s9w15s3_fn_001b1d10(u8 *a0, s32 a1);

void av1_s9w15s3_001b1d68(u8 *a0, s32 a1) {
    if (a1 != *(u8 *)(a0 + 0x1b0)) {
        if (a1 == 0) {
            u8 *vt;
            av1_s9w15s3_fn_002249d0(a0, *(f32 *)(a0 + 0x1c0));
            av1_s9w15s3_fn_002249e0(a0, *(f32 *)(a0 + 0x1c4));
            av1_s9w15s3_fn_00224a40(a0, 0.5f);
            vt = *(u8 **)(a0 + 0x0c);
            (*(void (**)(u8 *, s32))(vt + 0x34))(a0 + *(s16 *)(vt + 0x30), 0);
            av1_s9w15s3_fn_001b1d10(a0, 0);
            *(u8 *)(a0 + 0x1b0) = 0;
        } else {
            u8 *vt;
            f32 f;
            f = av1_s9w15s3_gp_00428184 + av1_s9w15s3_gp_00428184;
            *(f32 *)(a0 + 0x1c4) = av1_s9w15s3_fn_002249e0(a0, 0.0f);
            *(f32 *)(a0 + 0x1c0) = av1_s9w15s3_fn_002249d0(a0, f);
            av1_s9w15s3_fn_00224a40(a0, 1.0f);
            vt = *(u8 **)(a0 + 0x0c);
            (*(void (**)(u8 *, s32))(vt + 0x34))(a0 + *(s16 *)(vt + 0x30), 0);
            av1_s9w15s3_fn_001b1bd8(a0, 0.0f);
            av1_s9w15s3_fn_001b1d10(a0, 1);
            *(u8 *)(a0 + 0x1b0) = 1;
        }
    }
}
