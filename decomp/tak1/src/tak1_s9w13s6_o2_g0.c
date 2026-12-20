#include "ps2_types.h"

extern s32 av1_s9w13s6_fn_0035da78(u32 arg0);
extern void av1_s9w13s6_fn_00360cb0(s16 a0, s16 a1, s32 a2, s32 a3, s32 a4);
extern void av1_s9w13s6_fn_0036a2e0(s16 val);

void av1_s9w13s6_00130d68(u8 *arg0, f32 f0, f32 f1, f32 f2, s32 idx) {
    u8 *s0 = (u8 *)(idx * 0x200 + (size_t)arg0) + 0x1c0;
    u8 *s1 = arg0 + (idx * 0x200 + 0x1c0);
    (void)f0;

    (*(void (**)(u8 *))(*(u8 **)(s0 + 0x1a0) + 0x3ac))(s1 + *(s16 *)(*(u8 **)(s0 + 0x1a0) + 0x3a8));
    (*(void (**)(u8 *, f32))(*(u8 **)(s0 + 0x1a0) + 0x3bc))(s1 + *(s16 *)(*(u8 **)(s0 + 0x1a0) + 0x3b8), f1);
    (*(void (**)(u8 *, f32))(*(u8 **)(s0 + 0x1a0) + 0x3dc))(s1 + *(s16 *)(*(u8 **)(s0 + 0x1a0) + 0x3d8), f2);
}
void av1_s9w13s6_00369cb8(u8 *arg0) {
    s32 v;

    av1_s9w13s6_fn_0036a2e0((s16)(s32)(*(f32 *)(arg0 + 0x60) * 32767.0f));
    v = *(s32 *)(arg0 + 0x48);
    av1_s9w13s6_fn_00360cb0(0, 0x13, *(s32 *)(arg0 + 0x44), (v / 1024) * 1024, *(s32 *)(arg0 + 0x44) + *(s32 *)(arg0 + 0x50));
    av1_s9w13s6_fn_0035da78(0);
    *(s32 *)arg0 = 2;
}
