#include "ps2_types.h"

extern s32 av1_s9w7s4_fn_002a8ba0(u32 id);
extern u8 av1_s9w7s4_g_00423f50[];
extern u8 av1_s9w7s4_g_00423f90[];
extern void av1_s9w7s4_fn_002a4520(u32 val);
extern s32 av1_s9w7s4_fn_002a8610(u32 a0, u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern s32 av1_s9w7s4_fn_002a8638(u32 a0, u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_s9w7s4_fn_002bdf98(void *a0, s32 a1, s32 a2);
extern s32 av1_s9w7s4_fn_002be098(void *a0, s32 a1);
extern f32 av1_s9w7s4_fn_002be0f8(void *a0, s32 a1);

void av1_s9w7s4_00170568(void *arg0, s32 arg1) {
    struct vec3 { u32 v[3]; };
    struct vec3 arr1;
    struct vec3 arr2;
    s32 s6;
    f32 f20;
    s32 idx;
    u8 *s0;
    s32 s5;
    s32 s1;

    s6 = av1_s9w7s4_fn_002be098(arg0, arg1);
    f20 = av1_s9w7s4_fn_002be0f8(arg0, arg1);
    av1_s9w7s4_fn_002be098(arg0, arg1);
    av1_s9w7s4_fn_002be098(arg0, arg1);
    arr1 = *(struct vec3 *)av1_s9w7s4_g_00423f50;
    arr2 = *(struct vec3 *)av1_s9w7s4_g_00423f90;
    idx = 0;
    if (f20 > 17.5f) {
        idx = 2;
    } else if (f20 > 12.5f) {
        idx = 1;
    }
    s0 = *(u8 **)((u8 *)arg0 + 0xC8);
    s5 = 0;
    s1 = 0;
    if (s0 != 0) {
        u32 s0_40 = (u32)(size_t)(s0 + 0x40);
        s5 = av1_s9w7s4_fn_002a8610(arr1.v[idx], s0_40, 0, 0, 0, 0, 1, 0, -1);
        av1_s9w7s4_fn_002a4520(s0_40);
        s1 = av1_s9w7s4_fn_002a8638(arr2.v[idx], s0_40, 0, s6, 0, 0, 1, 0, -1);
        if (s1 != 0) {
            av1_s9w7s4_fn_002a8ba0((u32)s1);
        }
    }
    av1_s9w7s4_fn_002bdf98(arg0, arg1, s1);
    av1_s9w7s4_fn_002bdf98(arg0, arg1, s5);
}
