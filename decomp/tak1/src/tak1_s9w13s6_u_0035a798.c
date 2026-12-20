#include "ps2_types.h"

extern void av1_s9w13s6_fn_00381908(u8 *dst, s32 src, s32 len);

struct av1_s9w13s6_copy56 {
    u32 w[14];
};

u8 * av1_s9w13s6_0035a798(u8 *arg0, s32 arg1, s32 arg2, const u8 *arg3, s32 arg4) {
    *(s32 *)(arg0 + 0) = arg1;
    av1_s9w13s6_fn_00381908(arg0 + 0x3c, arg2, 0x1f);
    *(u8 *)(arg0 + 0x5b) = 0;
    *(struct av1_s9w13s6_copy56 *)(arg0 + 4) = *(const struct av1_s9w13s6_copy56 *)arg3;
    *(u8 *)(arg0 + 0x5c) = (u8)arg4;
    *(f32 *)(arg0 + 0x60) = 1.0f;
    *(f32 *)(arg0 + 0x68) = 1.0f;
    *(s32 *)(arg0 + 0x64) = 0;
    *(u8 *)(arg0 + 0x5d) = 0;
    *(u8 *)(arg0 + 0x5e) = 0;
    *(u8 *)(arg0 + 0x6c) = 0;
    *(s32 *)(arg0 + 0x70) = 0;
    return arg0;
}
