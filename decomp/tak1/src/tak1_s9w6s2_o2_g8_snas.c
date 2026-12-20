#include "ps2_types.h"

extern s32 av1_s9w6s2_fn_0022b5c0(void *a0, u8 *a1, u8 *a2, u8 *a3, s32 t0, f32 f12, s32 t1, s32 t2, s32 t3);
extern s32 av1_s9w6s2_fn_0022ba38(void *a0, u8 *a1, u8 *a2, u8 *a3, s32 t0, s32 t1, s32 t2);
extern s32 av1_s9w6s2_fn_0022bcd8(void *a0, u8 *a1, u8 *a2, u8 *a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern s32 av1_s9w6s2_fn_003821d0(u8 *a0, u8 *a1, s32 a2, u8 *a3);
extern u8 av1_s9w6s2_g_00429128[];
extern u8 av1_s9w6s2_g_00429130[];
extern u8 av1_s9w6s2_g_00429138[];
extern u8 av1_s9w6s2_g_00429148[];
extern u8 av1_s9w6s2_g_00429150[];
extern u8 av1_s9w6s2_g_00429158[];
extern u8 av1_s9w6s2_g_00429168[];
extern void *av1_s9w6s2_g_004283ac;

void av1_s9w6s2_00275108(void *arg0, u8 *arg1, u32 arg2, u8 *arg3) {
    u8 sp[0x100];
    s32 temp_s1;

    (void)arg0;
    if (arg2 < 5U) {
        temp_s1 = (s32)arg2 + 1;
        av1_s9w6s2_fn_003821d0(sp, av1_s9w6s2_g_00429128, temp_s1, av1_s9w6s2_g_00429130);
        av1_s9w6s2_fn_0022ba38(av1_s9w6s2_g_004283ac, arg1, sp, arg3, 0, -1, 0);
        av1_s9w6s2_fn_003821d0(sp, av1_s9w6s2_g_00429128, temp_s1, av1_s9w6s2_g_00429138);
        av1_s9w6s2_fn_0022ba38(av1_s9w6s2_g_004283ac, arg1, sp, arg3 + 1, 0, -1, 0);
        av1_s9w6s2_fn_003821d0(sp, av1_s9w6s2_g_00429128, temp_s1, av1_s9w6s2_g_00429148);
        av1_s9w6s2_fn_0022bcd8(av1_s9w6s2_g_004283ac, arg1, sp, arg3 + 4, 0, 0, -1, 0);
        av1_s9w6s2_fn_003821d0(sp, av1_s9w6s2_g_00429128, temp_s1, av1_s9w6s2_g_00429150);
        av1_s9w6s2_fn_0022bcd8(av1_s9w6s2_g_004283ac, arg1, sp, arg3 + 0x10, 0, 0, -1, 0);
        av1_s9w6s2_fn_003821d0(sp, av1_s9w6s2_g_00429128, temp_s1, av1_s9w6s2_g_00429158);
        av1_s9w6s2_fn_0022b5c0(av1_s9w6s2_g_004283ac, arg1, sp, arg3 + 0x1C, 0, 1.0f, 0, -1, 0);
        av1_s9w6s2_fn_003821d0(sp, av1_s9w6s2_g_00429128, temp_s1, av1_s9w6s2_g_00429168);
        av1_s9w6s2_fn_0022b5c0(av1_s9w6s2_g_004283ac, arg1, sp, arg3 + 0x20, 0, 1.0f, 0, -1, 0);
    }
}
