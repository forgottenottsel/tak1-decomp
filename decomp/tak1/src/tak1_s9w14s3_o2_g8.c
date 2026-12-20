#include "ps2_types.h"

extern s32 av1_s9w14s3_fn_00288420(u8 *a0, f32 f0, f32 f1);
extern u8 *av1_s9w14s3_gp_00421f38;
extern u8 av1_s9w14s3_g_00426128[];
extern u8 av1_s9w14s3_g_00426138[];
extern void av1_s9w14s3_fn_00136e80(u8 *a0, u32 a1);
extern void av1_s9w14s3_fn_001c21d0(u8 *self);
extern void av1_s9w14s3_fn_00287fe0(u8 *a0, f32 f0, f32 f1, u8 **a1);
extern void av1_s9w14s3_fn_002a2f48(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 f0, f32 f1, f32 f2, f32 f3, s32 a6, s32 a7, s32 a8);
extern void av1_s9w14s3_fn_00355698(u8 *a0, s32 a1);

void av1_s9w14s3_001c9f80(u8 **a0) {
    u8 *sp10;
    u8 *obj;
    u8 *vtbl;
    u8 *mgr;

    obj = *a0;
    if (*(s32 *)(obj + 0x4330) > 0) {
        vtbl = *(u8 **)(obj + 0x30);
        (*(void (**)(u8 *, s32))(vtbl + 0x64))(obj + *(s16 *)(vtbl + 0x60), 1);
        mgr = av1_s9w14s3_gp_00421f38;
        *(f32 *)(*a0 + 0x4334) = 1.0f;
        av1_s9w14s3_fn_00136e80(mgr, 0);
        av1_s9w14s3_fn_002a2f48(av1_s9w14s3_g_00426128, *a0 + 0x40, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        av1_s9w14s3_fn_00287fe0(av1_s9w14s3_g_00426138, 1.0f, 0.0f, &sp10);
        av1_s9w14s3_fn_00288420(sp10, 1.0f, 1.0f);
        if (sp10 != NULL) {
            av1_s9w14s3_fn_00355698(sp10, 3);
        }
        av1_s9w14s3_fn_001c21d0(*a0);
    }
    (*(s32 *)(*a0 + 0x4330))++;
}
