#include "ps2_types.h"

extern s32 av1_s9w13s1_g_0042a8f8;
extern u8 av1_s9w13s1_g_003efe70[];
extern f32 av1_s9w13s1_fn_0033f728(void);
extern f32 av1_s9w13s1_fn_0033f760(void);

typedef struct {
    s16 off;
    s16 pad;
    u32 fn;
} av1_vslot_t;

void av1_s9w13s1_001144e8(u8 *a0) {
    av1_vslot_t *slot;
    u8 *sub;
    f32 f0;
    f32 f1;
    s32 tmp;

    ((void (*)(u8 *, u8 *))(size_t)(*(u32 *)(*(u8 **)(a0 + 0x1a0) + 0x34c)))(
        a0 + *(s16 *)(*(u8 **)(a0 + 0x1a0) + 0x348), av1_s9w13s1_g_003efe70);
    slot = (av1_vslot_t *)(*(u8 **)(a0 + 0x1a0) + 0x80);
    sub = a0 + slot->off;
    f0 = av1_s9w13s1_fn_0033f728();
    f1 = av1_s9w13s1_fn_0033f760();
    ((void (*)(u8 *, f32, f32))(size_t)slot->fn)(sub, f0, f1);
    ((void (*)(u8 *, f32, f32))(size_t)(*(u32 *)(*(u8 **)(a0 + 0x1a0) + 0xe4)))(
        a0 + *(s16 *)(*(u8 **)(a0 + 0x1a0) + 0xe0), 0.5f, 0.5f);
    ((void (*)(u8 *, f32, f32))(size_t)(*(u32 *)(*(u8 **)(a0 + 0x1a0) + 0xb4)))(
        a0 + *(s16 *)(*(u8 **)(a0 + 0x1a0) + 0xb0), 0.5f, 0.5f);
    tmp = ((s32 (*)(u8 *))(size_t)(*(u32 *)(*(u8 **)((u8 *)(size_t)av1_s9w13s1_g_0042a8f8 + 8) + 0x44)))(
        (u8 *)(size_t)av1_s9w13s1_g_0042a8f8 +
        *(s16 *)(*(u8 **)((u8 *)(size_t)av1_s9w13s1_g_0042a8f8 + 8) + 0x40));
    *(s32 *)(a0 + 0x49c68) = tmp;
    *(u8 *)(a0 + 0x49c64) = 0;
}
