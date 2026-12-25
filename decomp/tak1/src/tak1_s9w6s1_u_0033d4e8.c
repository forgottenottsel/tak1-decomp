#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w6s1_fn_0033a948(u8 *self);
extern void av1_s9w6s1_fn_00343b40(u8 *a0);
extern void av1_s9w6s1_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);

struct Av1VSlot {
    s16 delta;
    s16 pad;
    s32 fn;
};

void av1_s9w6s1_0033d4e8(u8 *arg0) {
    struct Av1VSlot *s;

    av1_s9w6s1_fn_0033a948(arg0);
    av1_s9w6s1_fn_00343b40(arg0 + 0x6100);
    s = (struct Av1VSlot *)(*(u8 **)(arg0 + 0x1A0) + 0x80);
    ((void (*)(u8 *, f32, f32))PS2_CALLFN(void, (void), s->fn))(arg0 + s->delta, 320.0f, 256.0f);
    (*(void (**)(u8 *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0xE4))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0xE0), 0.5f, 0.5f);
    (*(void (**)(u8 *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0xB4))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0xB0), 0.5f, 0.5f);
    (*(void (**)(u8 *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x104))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x100), 0.0f, 0.0f, 0.7f, 0.4f);
    av1_s9w6s1_fn_003404c8(arg0 + 0x3160, 1.0f, 1.0f, 0.6f, 1.0f);
    (*(void (**)(u8 *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x344))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x340), 1.0f, 1.0f, 0.6f, 1.0f);
    (*(void (**)(u8 *, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x34C))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x348), 75.0f, 0.0f, 0.5f);
    (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(arg0 + 0x1A0) + 0x354))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x350), 1, 0xFF, 2, 2);
    (*(void (**)(u8 *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x36C))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x368), 1.0f, 1.0f, 0.6f, 1.0f);
    (*(void (**)(u8 *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x374))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x370), 40.0f, 0.0f);
    (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(arg0 + 0x1A0) + 0x37C))(
        arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x378), 0, 0xFF, 2, 2);
}
