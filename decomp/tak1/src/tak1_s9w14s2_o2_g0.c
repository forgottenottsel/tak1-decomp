#include "ps2_types.h"

extern f32 av1_s9w14s2_g_0043f9c0;
extern s32 av1_s9w14s2_fn_001c19a0(u8 *, s32, s32, s32, s32, s32);
extern s32 av1_s9w14s2_fn_001e1c60(void *);
extern s32 av1_s9w14s2_fn_001e41b8(void *a0);
extern u8 av1_s9w14s2_g_003fb8a0[];
extern u8 av1_s9w14s2_g_00425808[];
extern void av1_s9w14s2_fn_001b9458(s32 **p, void *v);
extern void av1_s9w14s2_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_s9w14s2_fn_001f40b0(u8 *self, void *a1);

void av1_s9w14s2_001e4ec0(void *arg0) {
    u8 sp_flag;
    f32 var_f0;
    u8 *temp_a0;
    u8 *temp_a2;
    u8 *temp_v0;

    temp_a0 = *(u8 **)((u8 *)arg0 + 0x9C);
    av1_s9w14s2_fn_001f40b0(temp_a0 + 0xE8, temp_a0 + 0x2A0);
    *((u8 *)arg0 + 0x1E0) = 0;
    *((u8 *)arg0 + 0x1E1) = 0;
    av1_s9w14s2_fn_001e41b8(arg0);
    av1_s9w14s2_fn_001e1c60(arg0);
    av1_s9w14s2_fn_001be1d8(*(u8 **)arg0, av1_s9w14s2_g_003fb8a0, 1, 0);
    av1_s9w14s2_fn_001be1d8(*(u8 **)arg0, av1_s9w14s2_g_00425808, 1, 0);
    av1_s9w14s2_fn_001b9458(*(s32 ***)arg0, (u8 *)arg0 + 8);
    av1_s9w14s2_fn_001c19a0(*(u8 **)arg0, 0x100, 1, 1, 0, 1);
    *(f32 *)((u8 *)arg0 + 0x1C0) = 0.0f;
    if (*(*(u8 **)((u8 *)arg0 + 0x9C) + 0xFEC) != 0) {
        var_f0 = av1_s9w14s2_g_0043f9c0;
    } else {
        var_f0 = *(f32 *)((u8 *)arg0 + 0x1C0);
    }
    *(f32 *)((u8 *)arg0 + 0x1BC) = var_f0;
    *(s32 *)((u8 *)arg0 + 0x1C4) = -1;
    sp_flag = 1;
    *((u8 *)arg0 + 0x1E2) = 0;
    *((u8 *)arg0 + 0x1E3) = 0;
    *((u8 *)arg0 + 0x1E4) = 0;
    *((u8 *)arg0 + 0x1E5) = 0;
    temp_a2 = *(u8 **)(*(u8 **)arg0 + 0x414);
    temp_v0 = *(u8 **)(temp_a2 + 4);
    (*(void (**)(u8 *, u8 *))(temp_v0 + 0xC))(temp_a2 + *(s16 *)(temp_v0 + 8), &sp_flag);
}
