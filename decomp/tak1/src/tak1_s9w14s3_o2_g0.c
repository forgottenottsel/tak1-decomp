#include "ps2_types.h"

extern s32 av1_s9w14s3_fn_002fec78(u8 *a0, u8 *a1, s32 a2);
extern u32 av1_s9w14s3_fn_0024d570(void);
extern u32 av1_s9w14s3_fn_0024d900(s32 a0, s32 a1);
extern u8 *av1_s9w14s3_fn_002c3630(u8 *a0);
extern u8 av1_s9w14s3_g_00400df8[];
extern u8 av1_s9w14s3_g_00418f08[];
extern u8 av1_s9w14s3_g_00424758[];
extern u8 av1_s9w14s3_g_00424768[];
extern u8 av1_s9w14s3_g_004442a8[];
extern void *av1_s9w14s3_fn_00334288(u8 *a0);
extern void av1_s9w14s3_fn_0024d578(s32 a0, s32 a1, s32 a2);
extern void av1_s9w14s3_fn_0024d7e0(s32 row, s32 col);
extern void av1_s9w14s3_fn_002c3768(u8 *a0, u8 *a1, s32 a2);
extern void av1_s9w14s3_fn_002fece0(u8 *a0);
extern void av1_s9w14s3_fn_00334618(u8 *p, f32 *v);
extern void av1_s9w14s3_fn_00334750(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w14s3_fn_00334ad8(u8 *p0, f32 f0);
extern void av1_s9w14s3_fn_00334b58(u8 *obj, s32 enable);
extern void av1_s9w14s3_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w14s3_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_s9w14s3_fn_003821d0(u8 *a0, u8 *a1, s32 a2);

void *av1_s9w14s3_0018caf8(u8 *a0, s32 a1) {
    u8 buf[256];
    u8 *sub;

    av1_s9w14s3_fn_002c3630(a0);
    sub = a0 + 0x20;
    *(u8 **)(a0 + 0x18) = av1_s9w14s3_g_00400df8;
    av1_s9w14s3_fn_00380e38(sub, 0, 0x1d0);
    *(u64 *)(a0 + 0xf0) = *(u64 *)av1_s9w14s3_g_00424758;
    *(u32 *)(a0 + 0xf8) = *(u32 *)(av1_s9w14s3_g_00424758 + 8);
    *(u8 *)(a0 + 0xfc) = *(u8 *)(av1_s9w14s3_g_00424758 + 0xc);
    av1_s9w14s3_fn_003821d0(buf, av1_s9w14s3_g_00424768, a1);
    if (av1_s9w14s3_fn_002fec78(sub, buf, 0) != 0) {
        av1_s9w14s3_fn_002fece0(sub);
        av1_s9w14s3_fn_002c3768(av1_s9w14s3_g_004442a8, a0, 0x80000);
    }
    return a0;
}
void av1_s9w14s3_0024d6c0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    if (a0 < (s32)av1_s9w14s3_fn_0024d570()) {
        av1_s9w14s3_fn_0024d578(a0, 0, a1);
        if ((u32)a2 != av1_s9w14s3_fn_0024d900(a0, 1)) {
            av1_s9w14s3_fn_0024d7e0(a0, 3);
            av1_s9w14s3_fn_0024d7e0(a0, 4);
            av1_s9w14s3_fn_0024d7e0(a0, 5);
            av1_s9w14s3_fn_0024d7e0(a0, 0);
            av1_s9w14s3_fn_0024d7e0(a0, 2);
        }
        av1_s9w14s3_fn_0024d578(a0, 1, a2);
        av1_s9w14s3_fn_0024d578(a0, 3, a4);
        av1_s9w14s3_fn_0024d578(a0, 4, a5);
        av1_s9w14s3_fn_0024d578(a0, 2, a3);
        av1_s9w14s3_fn_0024d578(a0, 5, a6);
    }
}
void *av1_s9w14s3_00345850(u8 *a0, s32 a1, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    u8 *sub;

    sub = a0 + 4;
    *(u8 **)a0 = av1_s9w14s3_g_00418f08;
    av1_s9w14s3_fn_00334288(sub);
    *(f32 *)(a0 + 0x34) = f0;
    *(f32 *)(a0 + 0x38) = f1;
    *(f32 *)(a0 + 0x3c) = f2;
    *(f32 *)(a0 + 0x40) = f3;
    *(f32 *)(a0 + 0x44) = f4;
    if (a1 != 0) {
        av1_s9w14s3_fn_00334618(sub, (f32 *)(a0 + 0x34));
        av1_s9w14s3_fn_00334750(sub, 0.0f, 0.5f);
        av1_s9w14s3_fn_00334750(sub, 0.5f, 1.0f);
        av1_s9w14s3_fn_00334750(sub, 1.5f, 0.0f);
        av1_s9w14s3_fn_00334750(sub, 2.5f, 1.0f);
        av1_s9w14s3_fn_00334ad8(sub, 0.5f);
        av1_s9w14s3_fn_00334b58(sub, 1);
        av1_s9w14s3_fn_00334bb8(sub, 1);
    }
    return a0;
}
