#include "ps2_types.h"

extern u8 av1_s9w2s3_g_003e5700[];
extern u8 av1_s9w2s3_g_004410b0[0x100];
extern u8 av1_s9w2s3_g_004410f8[0x100];
extern void av1_s9w2s3_fn_00220980(s32 a0);
extern void av1_s9w2s3_fn_00220ae0(u32 a0);
extern void av1_s9w2s3_fn_0024def0(void);
extern void av1_s9w2s3_fn_0024e1d8(s32 a0);
extern void av1_s9w2s3_fn_0024e9e0(void);
extern void av1_s9w2s3_fn_0024f880(s32 a0, void *a1, s32 a2);
extern void av1_s9w2s3_fn_00250290(void);
extern void av1_s9w2s3_fn_00276e20(void);
extern void av1_s9w2s3_fn_00277080(void);
extern void av1_s9w2s3_fn_002ad4d0(void);
extern void av1_s9w2s3_fn_002adf80(void);
extern void av1_s9w2s3_fn_002aef08(void);
extern void av1_s9w2s3_fn_002aef18(void);
extern void av1_s9w2s3_fn_002b0a40(void);
extern void av1_s9w2s3_fn_002b17b0(void);

void av1_s9w2s3_002ac7d8(void) {
    u8 *s0;
    u8 *s1;
    u8 *s3e;

    av1_s9w2s3_fn_0024def0();
    av1_s9w2s3_fn_002aef08();
    s0 = av1_s9w2s3_g_004410b0;
    if (av1_s9w2s3_g_004410b0[0] != 0) {
        (*(void (**)(s32))(s0 + 4))(*(s32 *)(s0 + 8));
    }
    s1 = av1_s9w2s3_g_004410f8;
    if (*(f32 *)(s1 + 0x28) != 0.0f) {
        av1_s9w2s3_fn_002ad4d0();
    }
    av1_s9w2s3_fn_00220980(0xA);
    av1_s9w2s3_fn_002b0a40();
    av1_s9w2s3_fn_00220ae0(0xAU);
    av1_s9w2s3_fn_00250290();
    if (*(u8 *)(s1 + 0x21) != 0) {
        s3e = av1_s9w2s3_g_003e5700;
        av1_s9w2s3_fn_0024f880(*(s32 *)(s3e + 0x38), s3e + 0x34, 0);
    }
    av1_s9w2s3_fn_002adf80();
    if (*(u8 *)(s0 + 0x24) != 0) {
        (*(void (**)(s32))(s0 + 0x28))(*(s32 *)(s0 + 0x2C));
    }
    av1_s9w2s3_fn_0024e9e0();
    av1_s9w2s3_fn_00277080();
    av1_s9w2s3_fn_00276e20();
    av1_s9w2s3_fn_00220980(5);
    av1_s9w2s3_fn_002b17b0();
    av1_s9w2s3_fn_00220ae0(5U);
    if (*(u8 *)(s0 + 0x30) != 0) {
        (*(void (**)(s32))(s0 + 0x34))(*(s32 *)(s0 + 0x38));
    }
    if (*(u8 *)(s0 + 0x3C) != 0) {
        (*(void (**)(s32))(s0 + 0x40))(*(s32 *)(s0 + 0x44));
    }
    av1_s9w2s3_fn_002aef18();
    av1_s9w2s3_fn_0024e1d8(0);
}
