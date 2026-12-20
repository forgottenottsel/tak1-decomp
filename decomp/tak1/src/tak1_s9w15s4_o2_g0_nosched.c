#include "ps2_types.h"

extern f32 av1_s9w15s4_g_00426dd4;
extern s32 av1_s9w15s4_fn_001afe90(s32 a0, f32 f12, f32 f13);
extern s32 av1_s9w15s4_fn_00226b80(u8 *a0, s32 a1);
extern u8 av1_s9w15s4_g_004442a8[];
extern void av1_s9w15s4_fn_002c3920(u8 *a0, u32 a1, s32 a2, u8 *a3, s32 a4);

void av1_s9w15s4_001f5620(u8 *a0) {
    u8 *s1;
    u8 *a1;
    s32 v1;
    u8 *a3;

    *(u32 *)(a0 + 0xdc) |= 4;
    s1 = *(u8 **)(*(u8 **)(a0 + 0x0) + 0x3e3c);
    a1 = *(u8 **)(s1 + 0x84);
    v1 = 0;
    if (a1 != NULL) {
        u8 *vt = *(u8 **)(a1 + 0xc);
        s16 delta = *(s16 *)(vt + 0x28);
        s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x2c);
        v1 = fn(a1 + delta);
    }
    if (v1 == 10) {
        s32 r = av1_s9w15s4_fn_00226b80(s1 + 0x74, 10);
        av1_s9w15s4_fn_001afe90(r, *(f32 *)(a0 + 0xe0), av1_s9w15s4_g_00426dd4);
    }
    a3 = *(u8 **)(a0 + 0x0);
    av1_s9w15s4_fn_002c3920(av1_s9w15s4_g_004442a8, 0x800f5, *(s32 *)(a3 + 0x4328), a3, 0);
}
