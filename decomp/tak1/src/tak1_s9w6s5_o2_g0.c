#include "ps2_types.h"

extern f32 av1_s9w6s5_fn_0033f728(void);
extern u8 av1_s9w6s5_g_003f9700[];
extern u8 av1_s9w6s5_g_004241a8[];
extern u8 av1_s9w6s5_g_004241b8[];
extern u8 av1_s9w6s5_g_004241c8[];
extern u8 av1_s9w6s5_g_004241d8[];
extern u8 av1_s9w6s5_g_004241e8[];
extern u8 av1_s9w6s5_g_004241f8[];
extern u8 av1_s9w6s5_g_00424208[];
extern u8 av1_s9w6s5_g_00424218[];
extern u8 av1_s9w6s5_g_00424228[];
extern u8 av1_s9w6s5_g_00424238[];
extern u8 av1_s9w6s5_g_00424248[];
extern void av1_s9w6s5_fn_002c5c40(u8 *a0, u8 *a1, u8 *a2, s32 a3, f32 f0, f32 f1, f32 f2);
extern void av1_s9w6s5_fn_002c5c88(u8 *a0, u8 *a1, u8 *a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern void av1_s9w6s5_fn_00334750(u8 *, f32, f32);
extern void av1_s9w6s5_fn_00334980(u8 *self);
extern void av1_s9w6s5_fn_00334b58(u8 *obj, s32 enable);
extern void av1_s9w6s5_fn_00334b78(u8 *p, s32 enable);
extern void av1_s9w6s5_fn_00334b98(u8 *p, s32 enable);
extern void av1_s9w6s5_fn_00334bb8(u8 *a0, s32 a1);

void av1_s9w6s5_0020fe20(u8 *arg0) {
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x24, av1_s9w6s5_g_004241a8, -1, 0.1f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x28, av1_s9w6s5_g_004241b8, -1, 3.0f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x2C, av1_s9w6s5_g_003f9700, -1, 0.4f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c88(arg0, arg0 + 0x30, av1_s9w6s5_g_004241c8, 3, 0, 10, -1);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x34, av1_s9w6s5_g_004241d8, -1, 3.0f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x38, av1_s9w6s5_g_004241e8, -1, 3.0f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x3C, av1_s9w6s5_g_004241f8, -1, 4.0f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x40, av1_s9w6s5_g_00424208, -1, 10.0f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x44, av1_s9w6s5_g_00424218, -1, 2.0f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x48, av1_s9w6s5_g_00424228, -1, 0.2f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c40(arg0, arg0 + 0x4C, av1_s9w6s5_g_00424238, -1, -0.1f, 0.0f, 20.0f);
    av1_s9w6s5_fn_002c5c88(arg0, arg0 + 0x50, av1_s9w6s5_g_00424248, 0, 0, 20, -1);
}
void av1_s9w6s5_0033b0f8(u8 *arg0, s32 arg1, f32 fparg0) {
    u8 *vtable;

    if (*(u8 *)(arg0 + 0x1b0) != 0) {
        *(u8 *)(arg0 + 0x1b0) = 0;
        if (*(u8 **)(arg0 + 0x170) == 0) {
            vtable = *(u8 **)(arg0 + 0x1a0);
            ((void (*)(u8 *, s32))(size_t)(*(u32 *)(vtable + 0x1c4)))(arg0 + *(s16 *)(vtable + 0x1c0), 0);
        }
        switch (arg1) {
        case 0:
            av1_s9w6s5_fn_00334980(*(u8 **)(arg0 + 0x170) + 0xf4);
            av1_s9w6s5_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0xf4, 1);
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0xf4, 0.0f, 0.0f);
            av1_s9w6s5_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0xf4, 0);
            av1_s9w6s5_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x124);
            av1_s9w6s5_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x124, 1);
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x124, 0.0f, 0.0f);
            av1_s9w6s5_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x124, 0);
            av1_s9w6s5_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x304);
            av1_s9w6s5_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x304, 1);
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.0f, 0.0f);
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, fparg0, 0.0f);
            av1_s9w6s5_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x304, 0);
            break;
        case 1:
            av1_s9w6s5_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x1b4);
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x1b4, 0.0f, *(f32 *)(arg0 + 0x44));
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x1b4, fparg0, 2.0f * av1_s9w6s5_fn_0033f728());
            av1_s9w6s5_fn_00334b78(*(u8 **)(arg0 + 0x170) + 0x1b4, 1);
            av1_s9w6s5_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x1b4, 0);
            av1_s9w6s5_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x304);
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.0f, *(f32 *)(arg0 + 0x60));
            av1_s9w6s5_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, fparg0, 0.0f);
            av1_s9w6s5_fn_00334b98(*(u8 **)(arg0 + 0x170) + 0x304, 1);
            av1_s9w6s5_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x304, 0);
            break;
        }
    }
}
