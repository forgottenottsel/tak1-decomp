#include "ps2_types.h"

extern u8 av1_g_00418bb8[];
extern u8 av1_s9w2s5_g_00418bb8[];
extern void av1_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_fn_00343ab0(u8 *a0, s32 a1);
extern void av1_s9w2s5_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_s9w2s5_fn_00343ab0(u8 *a0, s32 a1);

#define DESTROY_ARRAY(start_ptr, end_ptr) \
    if ((start_ptr) != NULL) { \
        u8 *p = (end_ptr); \
        while ((start_ptr) != p) { \
            u8 *vt; \
            p -= 0x1B0; \
            vt = *(u8 **)(p + 0x1A0); \
            (*(void (**)(u8 *, s32))(vt + 0xC))(p + *(s16 *)(vt + 8), 0); \
        } \
    }

void av1_s9w2s5_00346140(u8 *arg0, s32 arg1) {
    *(u8 **)(arg0 + 0x1A0) = av1_s9w2s5_g_00418bb8;
    av1_s9w2s5_fn_00343ab0(arg0 + 0x2D90, 2);
    av1_s9w2s5_fn_0033f4a0(arg0 + 0x2BE0, 2);
    DESTROY_ARRAY(arg0 + 0x2370, arg0 + 0x2BE0);

    av1_s9w2s5_fn_0033f4a0(arg0 + 0x21C0, 2);
    DESTROY_ARRAY(arg0 + 0x1950, arg0 + 0x21C0);

    av1_s9w2s5_fn_0033f4a0(arg0 + 0x17A0, 2);
    DESTROY_ARRAY(arg0 + 0x0F30, arg0 + 0x17A0);

    av1_s9w2s5_fn_0033f4a0(arg0 + 0x0D80, 2);
    DESTROY_ARRAY(arg0 + 0x0510, arg0 + 0x0D80);

    av1_s9w2s5_fn_0033f4a0(arg0 + 0x0360, 2);
    av1_s9w2s5_fn_0033f4a0(arg0 + 0x01B0, 2);
    av1_s9w2s5_fn_0033f4a0(arg0, arg1);
}
