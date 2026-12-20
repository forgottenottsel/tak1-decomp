#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern s32 av1_s9w7s3_fn_00151640(void *, u32);
extern s32 av1_s9w7s3_fn_00158570(u8 *);
extern s32 av1_s9w7s3_fn_00158578(u8 *a0);
extern s32 av1_s9w7s3_fn_0031e5f0(u8 *, void *, s32);
extern u32 av1_s9w7s3_fn_00151700(u8 *a0);

#if defined(__GNUC__)
__extension__
#endif
typedef struct S9W7S3_001585B8_Bits {
    u64 b0 : 1;
    u64 b1 : 1;
    u64 b2 : 1;
    u64 b3 : 1;
    u64 b4 : 1;
} S9W7S3_001585B8_Bits;

void av1_s9w7s3_001585b8(u8 *arg0, void *arg1, s32 arg2) {
    S9W7S3_001585B8_Bits *bits;

    bits = (S9W7S3_001585B8_Bits *)((u8 *)(arg1) + 0x20);
    if (arg2 != 0) {
        *(s32 *)((u8 *)(arg1) + 0) = 0x12345678;
        *(f32 *)((u8 *)(arg1) + 4) = *(f32 *)(arg0 + 0x75C);
        *(u32 *)((u8 *)(arg1) + 8) = av1_s9w7s3_fn_00151700(arg0 + 0x650);
        *(s32 *)((u8 *)(arg1) + 0xC) = *(s32 *)(arg0 + 0x754);
        bits->b0 = *(u8 *)(arg0 + 0x758) & 1;
        bits->b1 = *(u8 *)(arg0 + 0x759) & 1;
        bits->b2 = *(u8 *)(arg0 + 0x761) & 1;
        bits->b3 = *(u8 *)(arg0 + 0x760) & 1;
        *(ps2_s128 *)((u8 *)(arg1) + 0x10) = *(ps2_s128 *)(arg0 + 0x770);
        bits->b4 = *(u8 *)(arg0 + 0x780) & 1;
    } else {
        *(f32 *)(arg0 + 0x75C) = *(f32 *)((u8 *)(arg1) + 4);
        *(s32 *)(arg0 + 0x754) = *(s32 *)((u8 *)(arg1) + 0xC);
        *(u8 *)(arg0 + 0x758) = (u8)(*(u64 *)((u8 *)(arg1) + 0x20)) & 1;
        *(u8 *)(arg0 + 0x759) = (u8)(*(u64 *)((u8 *)(arg1) + 0x20) >> 1) & 1;
        *(u8 *)(arg0 + 0x761) = (u8)(*(u64 *)((u8 *)(arg1) + 0x20) >> 2) & 1;
        *(u8 *)(arg0 + 0x760) = (u8)(*(u64 *)((u8 *)(arg1) + 0x20) >> 3) & 1;
        *(ps2_s128 *)(arg0 + 0x770) = *(ps2_s128 *)((u8 *)(arg1) + 0x10);
        *(u8 *)(arg0 + 0x780) = (u8)(*(u64 *)((u8 *)(arg1) + 0x20) >> 4) & 1;
        av1_s9w7s3_fn_00151640(arg0 + 0x650, *(u32 *)((u8 *)(arg1) + 8));
    }
    av1_s9w7s3_fn_0031e5f0(arg0, (u8 *)(arg1) + av1_s9w7s3_fn_00158570(arg0), arg2);
    av1_s9w7s3_fn_00158578(arg0);
}
