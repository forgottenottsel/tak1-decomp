#include "ps2_types.h"

extern u8 av1_s9w12s5_g_00422e90[];
extern u8 av1_s9w12s5_g_00422ea0[];
extern u8 av1_s9w12s5_g_00422eb0[];
extern u8 av1_s9w12s5_g_00422ec0[];
extern u8 av1_s9w12s5_g_00422ed0[];
extern u8 av1_s9w12s5_g_00422ed8[];
extern u8 av1_s9w12s5_g_00422ee8[];
extern void av1_s9w12s5_fn_002c5c40(u8 *a0, u8 *a1, u8 *a2, s32 a3, f32 f12, f32 f13, f32 f14);
extern void av1_s9w12s5_fn_0033aaa8(u8 *arg0, s32 arg1, f32 fparg0);
extern void av1_s9w12s5_fn_0033b310(u8 *self, s32 a1);
extern void av1_s9w12s5_fn_0033bc00(u8 *a0, s32 a1, s32 a2);
extern void av1_s9w12s5_fn_0033bd40(u8 *self);
extern void av1_s9w12s5_fn_0033bdf0(u8 *a0, s32 a1);
extern void av1_s9w12s5_fn_0033c310(u8 *a0, s32 a1, u8 *a2);
extern void av1_s9w12s5_fn_0033c328(u8 *self, s32 key);

void av1_s9w12s5_0012aa90(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, u8 *t3) {
    u8 *s0;

    s0 = a0 + 0x1db30;
    av1_s9w12s5_fn_0033bd40(s0);
    av1_s9w12s5_fn_0033b310(s0, a1);
    av1_s9w12s5_fn_0033bc00(s0, a2, t0);
    av1_s9w12s5_fn_0033bc00(s0, a3, t1);
    av1_s9w12s5_fn_0033c328(s0, t0);
    av1_s9w12s5_fn_0033aaa8(s0, 0, 0.75f);
    av1_s9w12s5_fn_0033bdf0(s0, t1);
    av1_s9w12s5_fn_0033c310(s0, t2, (t3 != NULL) ? t3 : a0);
}
void av1_s9w12s5_0020f8f0(u8 *arg0) {
    av1_s9w12s5_fn_002c5c40(arg0, arg0 + 0x24, av1_s9w12s5_g_00422e90, -1, 0.49f, 0.0f, 1.0f);
    av1_s9w12s5_fn_002c5c40(arg0, arg0 + 0x28, av1_s9w12s5_g_00422ea0, -1, 0.0f, -1.0f, 1.0f);
    av1_s9w12s5_fn_002c5c40(arg0, arg0 + 0x2c, av1_s9w12s5_g_00422eb0, -1, 0.5f, 0.0f, 1.0f);
    av1_s9w12s5_fn_002c5c40(arg0, arg0 + 0x30, av1_s9w12s5_g_00422ec0, -1, -9.8f, 0.0f, -19.6f);
    av1_s9w12s5_fn_002c5c40(arg0, arg0 + 0x34, av1_s9w12s5_g_00422ed0, -1, 1.0f, 0.0f, 1.0f);
    av1_s9w12s5_fn_002c5c40(arg0, arg0 + 0x38, av1_s9w12s5_g_00422ed8, -1, 40.0f, 0.0f, 100.0f);
    av1_s9w12s5_fn_002c5c40(arg0, arg0 + 0x3c, av1_s9w12s5_g_00422ee8, -1, 2.0f, 0.0f, 10.0f);
}
