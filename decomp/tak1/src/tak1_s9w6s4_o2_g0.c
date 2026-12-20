#include "ps2_types.h"

extern u8 av1_s9w6s4_g_003f9700[];
extern u8 av1_s9w6s4_g_004241a8[];
extern u8 av1_s9w6s4_g_004241b8[];
extern u8 av1_s9w6s4_g_004241c8[];
extern u8 av1_s9w6s4_g_004241d8[];
extern u8 av1_s9w6s4_g_004241e8[];
extern u8 av1_s9w6s4_g_004241f8[];
extern u8 av1_s9w6s4_g_00424208[];
extern u8 av1_s9w6s4_g_00424218[];
extern u8 av1_s9w6s4_g_00424228[];
extern u8 av1_s9w6s4_g_00424238[];
extern u8 av1_s9w6s4_g_00424248[];
extern void av1_s9w6s4_fn_002c5c40(u8 *, u8 *, u8 *, s32, f32, f32, f32);
extern void av1_s9w6s4_fn_002c5c88(u8 *, u8 *, u8 *, s32, s32, s32, s32);

void av1_s9w6s4_0020fbd8(u8 *arg0) {
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x24, av1_s9w6s4_g_004241a8, -1, 0.1f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x28, av1_s9w6s4_g_004241b8, -1, 3.0f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x2C, av1_s9w6s4_g_003f9700, -1, 0.4f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c88(arg0, arg0 + 0x30, av1_s9w6s4_g_004241c8, 3, 0, 10, -1);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x34, av1_s9w6s4_g_004241d8, -1, 3.0f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x38, av1_s9w6s4_g_004241e8, -1, 3.0f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x3C, av1_s9w6s4_g_004241f8, -1, 4.0f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x40, av1_s9w6s4_g_00424208, -1, 10.0f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x44, av1_s9w6s4_g_00424218, -1, 2.0f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x48, av1_s9w6s4_g_00424228, -1, 0.2f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c40(arg0, arg0 + 0x4C, av1_s9w6s4_g_00424238, -1, -0.1f, 0.0f, 20.0f);
    av1_s9w6s4_fn_002c5c88(arg0, arg0 + 0x50, av1_s9w6s4_g_00424248, 0, 0, 20, -1);
}
