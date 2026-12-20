#include "ps2_types.h"

extern s32 av1_s9w5s4_fn_0021d158(s32 a0);
extern s32 av1_s9w5s4_fn_00343d20(u8 *a0);
extern s32 av1_s9w5s4_fn_00382258(s32 a0, u8 *fmt, f32 *f0, f32 *f1, f32 *f2, f32 *f3, f32 *f4, f32 *f5, f32 *f6, f32 *f7, f32 *f8, f32 *f9, f32 *f10, f32 *f11, f32 *f12, f32 *f13, f32 *f14, f32 *f15);
extern u8 av1_s9w5s4_g_0040e4e8[];
extern u8 av1_s9w5s4_g_0040e530[];
extern void *av1_s9w5s4_fn_00345850(s32 a0, s32 a1, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4);
extern void av1_s9w5s4_fn_00334750(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s4_fn_00334980(u8 *self);
extern void av1_s9w5s4_fn_00334b58(u8 *obj, s32 enable);
extern void av1_s9w5s4_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w5s4_fn_0033f5a8(void *a0, void *a1);
extern void av1_s9w5s4_fn_0033f838(u8 *self, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_s9w5s4_fn_00340248(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s4_fn_00340270(u8 *self, f32 x, f32 y);
extern void av1_s9w5s4_fn_003402e0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s4_fn_00340318(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s4_fn_00340348(u8 *self, f32 a, f32 b);
extern void av1_s9w5s4_fn_003403f0(s32 *p, s32 v);
extern void av1_s9w5s4_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s4_fn_00340888(u8 *self, u32 idx, f32 r, f32 g, f32 b, f32 a);
extern void av1_s9w5s4_fn_00340fc8(u8 *self, s8 a1);
extern void av1_s9w5s4_fn_003450c0(u8 *self, void *p1);

void av1_s9w5s4_0012eaa8(void *arg0, s32 arg1) {
    u8 *temp_s1;
    u8 *temp_s2;
    u8 *temp_v1;
    u8 *temp_v1_2;
    s32 ret;

    temp_s1 = (u8 *)arg0 + 0x3B0;
    temp_s2 = (u8 *)arg0 + 0x560;
    av1_s9w5s4_fn_0033f5a8(arg0, temp_s1);
    av1_s9w5s4_fn_0033f5a8(temp_s1, temp_s2);
    temp_v1 = *(u8 **)((u8 *)arg0 + 0x1A0);
    ret = (*(s32 (**)(void *))(temp_v1 + 0x344))((u8 *)arg0 + *(s16 *)(temp_v1 + 0x340));
    av1_s9w5s4_fn_0033f838(temp_s1, ret, arg1, 0, 1, 1);
    av1_s9w5s4_fn_003402e0(temp_s1, 0.46875f, 0.7890625f);
    av1_s9w5s4_fn_00340270(temp_s1, 0.9f, 0.85f);
    av1_s9w5s4_fn_00340318(temp_s1, 0.8f, 0.65f);
    temp_v1_2 = *(u8 **)((u8 *)arg0 + 0x1A0);
    ret = (*(s32 (**)(void *))(temp_v1_2 + 0x344))((u8 *)arg0 + *(s16 *)(temp_v1_2 + 0x340));
    av1_s9w5s4_fn_0033f838(temp_s2, ret, 0x12345678, 0, 1, 1);
    av1_s9w5s4_fn_00340348(temp_s2, 34.0f, 143.0f);
    av1_s9w5s4_fn_003402e0(temp_s2, 0.5f, 1.0f);
    av1_s9w5s4_fn_00340248(temp_s2, 61.0f, 152.0f);
    av1_s9w5s4_fn_003403f0((s32 *)temp_s2, -0x65);
    av1_s9w5s4_fn_00340888(temp_s2, 0U, 0.7f, 0.0f, 0.3f, 1.0f);
    av1_s9w5s4_fn_00340888(temp_s2, 1U, 0.7f, 0.0f, 0.3f, 1.0f);
    av1_s9w5s4_fn_00340888(temp_s2, 2U, 1.0f, 1.0f, 0.5f, 1.0f);
    av1_s9w5s4_fn_00340888(temp_s2, 3U, 1.0f, 1.0f, 0.5f, 1.0f);
    av1_s9w5s4_fn_00340fc8(temp_s2, 0);
}
void av1_s9w5s4_0012f1f8(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4) {
    f32 temp_f20;
    u8 *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x13D0;
    av1_s9w5s4_fn_00343d20(temp_s1);
    av1_s9w5s4_fn_003450c0(temp_s1, av1_s9w5s4_fn_00345850(av1_s9w5s4_fn_0021d158(0x4C), 1, 0.8f, 1.2f, 0.5f, 60.0f, 0.0f));
    av1_s9w5s4_fn_003404c8(temp_s1, fparg1, fparg2, fparg3, fparg4);
    av1_s9w5s4_fn_00334980(*(u8 **)((u8 *)arg0 + 0x1540) + 0xF4);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0xF4, 0.0f, 2.0f);
    temp_f20 = fparg0 * 0.1f;
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0xF4, temp_f20, 1.0f);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0xF4, fparg0, 1.3f);
    av1_s9w5s4_fn_00334b58(*(u8 **)((u8 *)arg0 + 0x1540) + 0xF4, 1);
    av1_s9w5s4_fn_00334bb8(*(u8 **)((u8 *)arg0 + 0x1540) + 0xF4, 0);
    av1_s9w5s4_fn_00334980(*(u8 **)((u8 *)arg0 + 0x1540) + 0x124);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0x124, 0.0f, 2.0f);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0x124, temp_f20, 1.0f);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0x124, fparg0, 1.3f);
    av1_s9w5s4_fn_00334b58(*(u8 **)((u8 *)arg0 + 0x1540) + 0x124, 1);
    av1_s9w5s4_fn_00334bb8(*(u8 **)((u8 *)arg0 + 0x1540) + 0x124, 0);
    av1_s9w5s4_fn_00334980(*(u8 **)((u8 *)arg0 + 0x1540) + 0x304);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0x304, 0.0f, 0.0f);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0x304, temp_f20, 1.0f);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0x304, fparg0 * 0.9f, 1.0f);
    av1_s9w5s4_fn_00334750(*(u8 **)((u8 *)arg0 + 0x1540) + 0x304, fparg0, 0.0f);
    av1_s9w5s4_fn_00334b58(*(u8 **)((u8 *)arg0 + 0x1540) + 0x304, 1);
    av1_s9w5s4_fn_00334bb8(*(u8 **)((u8 *)arg0 + 0x1540) + 0x304, 0);
}
s32 av1_s9w5s4_0022e568(void *arg0, s32 arg1) {
    f32 m[16];

    if (!(*(s32 *)arg0 & 1)) {
        if (av1_s9w5s4_fn_00382258(arg1, av1_s9w5s4_g_0040e4e8,
                &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7],
                &m[8], &m[9], &m[10], &m[11], &m[12], &m[13], &m[14], &m[15]) == 16 ||
            av1_s9w5s4_fn_00382258(arg1, av1_s9w5s4_g_0040e530,
                &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7],
                &m[8], &m[9], &m[10], &m[11], &m[12], &m[13], &m[14], &m[15]) == 16) {
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x0) = m[0];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x4) = m[1];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x8) = m[2];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0xC) = m[3];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x10) = m[4];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x14) = m[5];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x18) = m[6];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x1C) = m[7];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x20) = m[8];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x24) = m[9];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x28) = m[10];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x2C) = m[11];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x30) = m[12];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x34) = m[13];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x38) = m[14];
            *(f32 *)(*(u8 **)((u8 *)arg0 + 0x40) + 0x3C) = m[15];
            return 1;
        }
    }
    return 0;
}
