#include "ps2_types.h"

extern f32 av1_s9w5s2_fn_0033f728(void);
extern void av1_s9w5s2_fn_00334750(u8 *a0, f32 f12, f32 f13);
extern void av1_s9w5s2_fn_00334980(u8 *self);
extern void av1_s9w5s2_fn_00334b58(u8 *obj, s32 enable);
extern void av1_s9w5s2_fn_00334b98(u8 *p, s32 enable);
extern void av1_s9w5s2_fn_00334bb8(u8 *a0, s32 a1);

void av1_s9w5s2_0033aaa8(u8 *arg0, s32 arg1, f32 fparg0) {
    s32 i;
    u8 *vt;

    if (*(u8 *)(arg0 + 0x1B0) == 0) {
        *(u8 *)(arg0 + 0x1B0) = 1U;
        if (*(s32 *)(arg0 + 0x170) == 0) {
            vt = *(u8 **)(arg0 + 0x1A0);
            (*(void (**)(void *, s32))(vt + 0x1C4))(arg0 + *(s16 *)(vt + 0x1C0), 0);
        }
        switch (arg1) {
        case 0:
            av1_s9w5s2_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x1E4);
            av1_s9w5s2_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x1E4, 1);
            for (i = 0; i < 0xE; i++) {
                av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x1E4, (f32)i * 0.035f, (f32)i * 5.0f + (-70.0f));
            }
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x1E4, 0.8f, 0.0f);
            av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x1E4, 0);
            av1_s9w5s2_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x124);
            av1_s9w5s2_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x124, 1);
            for (i = 0; i < 0xB; i++) {
                av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x124, (f32)i * 0.035f, 1.3f - (f32)i * 0.05f);
            }
            for (i = 0xB; i < 0xE; i++) {
                av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x124, (f32)i * 0.035f, (f32)(i - 0xB) * 0.05f + 0.8f);
            }
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x124, 0.8f, 1.0f);
            av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x124, 0);
            av1_s9w5s2_fn_00334980(*(u8 **)(arg0 + 0x170) + 0xF4);
            av1_s9w5s2_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0xF4, 1);
            for (i = 0; i < 0xB; i++) {
                av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0xF4, (f32)i * 0.035f, 1.3f - (f32)i * 0.05f);
            }
            for (i = 0xB; i < 0xE; i++) {
                av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0xF4, (f32)i * 0.035f, (f32)(i - 0xB) * 0.05f + 0.8f);
            }
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0xF4, 0.8f, 1.0f);
            av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0xF4, 0);
            av1_s9w5s2_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x304);
            av1_s9w5s2_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x304, 1);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.0f, 0.15f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.035f, 0.18f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.07f, 0.21f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.105f, 0.25f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.14f, 0.29f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.175f, 0.34f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.21f, 0.39f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.245f, 0.45f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.28f, 0.51f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.315f, 0.58f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.35f, 0.65f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.385f, 0.73f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.42f, 0.81f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.455f, 0.9f);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.8f, 1.0f);
            av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x304, 0);
            break;
        case 1:
            av1_s9w5s2_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x1B4);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x1B4, 0.0f, 2.0f * -av1_s9w5s2_fn_0033f728());
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x1B4, fparg0, 0.0f);
            av1_s9w5s2_fn_00334b98(*(u8 **)(arg0 + 0x170) + 0x1B4, 1);
            av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x1B4, 0);
            av1_s9w5s2_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x304);
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.0f, *(f32 *)(arg0 + 0x60));
            av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, fparg0, 1.0f);
            av1_s9w5s2_fn_00334b98(*(u8 **)(arg0 + 0x170) + 0x304, 1);
            av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x304, 0);
            break;
        }
    }
}
