#include "ps2_types.h"

extern s32 av1_s9w3s6_fn_0021d158(s32 a0);
extern s32 av1_s9w3s6_fn_00252bb0(s32 a0, void *a1, s32 a2, s32 a3, s32 t0);
extern s32 av1_s9w3s6_fn_00299a80(u8 *a0);
extern s32 av1_s9w3s6_fn_002c2328(s32 a0, s32 a1);
extern u8 **av1_s9w3s6_fn_002874f8(u8 *a0);
extern u8 av1_s9w3s6_g_003f1260[];
extern u8 av1_s9w3s6_g_003f1278[];
extern u8 av1_s9w3s6_g_00421d10[];
extern u8 av1_s9w3s6_g_004338c0[];
extern void *av1_s9w3s6_fn_00298b58(u8 *a0, u8 *a1, u8 *a2);
extern void av1_s9w3s6_fn_00252e90(s32 a0, s32 a1);
extern void av1_s9w3s6_fn_00288920(void *a0, void *a1, s32 a2);
extern void av1_s9w3s6_fn_0028edb0(u8 *a0);
extern void av1_s9w3s6_fn_002aeca8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_s9w3s6_fn_002be8f8(f32 val);

void av1_s9w3s6_001242e8(void) {
    u8 *s2;
    u8 **s3;
    u8 *s0;
    s32 s1;
    u8 *a2;
    u8 *v1;

    s2 = av1_s9w3s6_g_004338c0;
    av1_s9w3s6_fn_00288920(s2, NULL, 0);
    s3 = av1_s9w3s6_fn_002874f8(av1_s9w3s6_g_003f1260);
    a2 = s2 + 0xd0;
    v1 = av1_s9w3s6_g_00421d10;
    *(u8 **)(s2 + 0x78) = *s3;
    *(f32 *)(s2 + 0x8c) = 1.0f;
    *(s64 *)(s2 + 0xd0) = *(s64 *)(av1_s9w3s6_g_00421d10);
    *(u16 *)(a2 + 8) = *(u16 *)(v1 + 8);
    *(u8 *)(a2 + 10) = *(u8 *)(v1 + 10);
    s0 = *(u8 **)(*s3 + 0x64);
    s1 = *(s32 *)(s0 + 0x38);
    if (s1 != 0) {
        *(s32 *)(s2 + 0x90) = av1_s9w3s6_fn_00252bb0(
            av1_s9w3s6_fn_0021d158(0x30),
            s0,
            s1,
            0,
            -1
        );
    }
    av1_s9w3s6_fn_00252e90(*(s32 *)(s2 + 0x90), 0xf);
    av1_s9w3s6_fn_00299a80(*s3);
    av1_s9w3s6_fn_0028edb0(s2);
    av1_s9w3s6_fn_002be8f8(0.015625f);
    *(s32 *)(s2 + 0x174) = av1_s9w3s6_fn_002c2328(1, *(s32 *)(s2 + 0xc));
    av1_s9w3s6_fn_00298b58(av1_s9w3s6_g_003f1278, s2, NULL);
    av1_s9w3s6_fn_002aeca8(1, 1, 1, 1);
}
