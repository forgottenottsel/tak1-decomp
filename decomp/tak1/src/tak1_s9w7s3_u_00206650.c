#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern s32 av1_s9w7s3_fn_00206648(void *);

#if defined(__GNUC__)
__extension__
#endif
typedef struct S9W7S3_00206650_Bits {
    u64 pad : 32;
    u64 b0 : 1;
    u64 b1 : 1;
    u64 b2 : 1;
} S9W7S3_00206650_Bits;

typedef struct OPENTAK_PACKED S9W7S3_Unaligned64 {
    u64 v;
} S9W7S3_Unaligned64;

void av1_s9w7s3_00206650(void *arg0, void *arg1, s32 arg2) {
    S9W7S3_00206650_Bits *bits;
    u8 *vtbl;

    bits = (S9W7S3_00206650_Bits *)((u8 *)(arg1) + 0x68);
    if (arg2 != 0) {
        *(ps2_s128 *)((u8 *)(arg1) + 0) = *(ps2_s128 *)((u8 *)(arg0) + 0xE0);
        *(ps2_s128 *)((u8 *)(arg1) + 0x10) = *(ps2_s128 *)((u8 *)(arg0) + 0xF0);
        *(ps2_s128 *)((u8 *)(arg1) + 0x20) = *(ps2_s128 *)((u8 *)(arg0) + 0x110);
        *(S9W7S3_Unaligned64 *)((u8 *)(arg1) + 0x40) = *(S9W7S3_Unaligned64 *)((u8 *)(arg0) + 0x130);
        *(f32 *)((u8 *)(arg1) + 0x48) = *(f32 *)((u8 *)(arg0) + 0x120);
        *(f32 *)((u8 *)(arg1) + 0x4C) = *(f32 *)((u8 *)(arg0) + 0x124);
        *(f32 *)((u8 *)(arg1) + 0x50) = *(f32 *)((u8 *)(arg0) + 0x128);
        *(f32 *)((u8 *)(arg1) + 0x54) = *(f32 *)((u8 *)(arg0) + 0x12C);
        *(f32 *)((u8 *)(arg1) + 0x64) = *(f32 *)((u8 *)(arg0) + 0x144);
        *(s32 *)((u8 *)(arg1) + 0x68) = *(s32 *)((u8 *)(arg0) + 0x100);
        bits->b0 = *(u8 *)((u8 *)(arg0) + 0x1C4) & 1;
        bits->b1 = *(u8 *)((u8 *)(arg0) + 0x1C5) & 1;
        bits->b2 = *(u8 *)((u8 *)(arg0) + 0x1C7) & 1;
        *(ps2_s128 *)((u8 *)(arg1) + 0x30) = *(ps2_s128 *)((u8 *)(arg0) + 0x180);
    } else {
        *(ps2_s128 *)((u8 *)(arg0) + 0xE0) = *(ps2_s128 *)((u8 *)(arg1) + 0);
        *(ps2_s128 *)((u8 *)(arg0) + 0xF0) = *(ps2_s128 *)((u8 *)(arg1) + 0x10);
        *(ps2_s128 *)((u8 *)(arg0) + 0x110) = *(ps2_s128 *)((u8 *)(arg1) + 0x20);
        *(S9W7S3_Unaligned64 *)((u8 *)(arg0) + 0x130) = *(S9W7S3_Unaligned64 *)((u8 *)(arg1) + 0x40);
        vtbl = *(u8 **)((u8 *)(arg0) + 4);
        *(f32 *)((u8 *)(arg0) + 0x120) = *(f32 *)((u8 *)(arg1) + 0x48);
        *(f32 *)((u8 *)(arg0) + 0x124) = *(f32 *)((u8 *)(arg1) + 0x4C);
        *(f32 *)((u8 *)(arg0) + 0x128) = *(f32 *)((u8 *)(arg1) + 0x50);
        *(f32 *)((u8 *)(arg0) + 0x12C) = *(f32 *)((u8 *)(arg1) + 0x54);
        *(f32 *)((u8 *)(arg0) + 0x144) = *(f32 *)((u8 *)(arg1) + 0x64);
        *(s32 *)((u8 *)(arg0) + 0x100) = *(s32 *)((u8 *)(arg1) + 0x68);
        *(u8 *)((u8 *)(arg0) + 0x1C4) = (u8)(*(u64 *)((u8 *)(arg1) + 0x68) >> 32) & 1;
        *(u8 *)((u8 *)(arg0) + 0x1C5) = (u8)(*(u64 *)((u8 *)(arg1) + 0x68) >> 33) & 1;
        *(u8 *)((u8 *)(arg0) + 0x1C7) = (u8)(*(u64 *)((u8 *)(arg1) + 0x68) >> 34) & 1;
        *(ps2_s128 *)((u8 *)(arg0) + 0x180) = *(ps2_s128 *)((u8 *)(arg1) + 0x30);
        ((void (*)(void *))(size_t)(*(u32 *)(vtbl + 0x34)))((u8 *)(arg0) + *(s16 *)(vtbl + 0x30));
    }
    av1_s9w7s3_fn_00206648(arg0);
}
