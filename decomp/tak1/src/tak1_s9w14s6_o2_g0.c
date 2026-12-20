#include "ps2_types.h"

extern u16 av1_s9w14s6_fn_00253cd0(void *a0, s32 a1);
extern u8 av1_s9w14s6_g_00428fe8[];
extern void *av1_s9w14s6_fn_0028d5c0(s32 a0, void *a1, s32 a2, s32 a3);
extern void av1_s9w14s6_fn_00207090(u8 *a0);
extern void av1_s9w14s6_fn_00380e38(void *dst, s32 val, u32 len);

void av1_s9w14s6_001d5658(u8 *arg0) {
    f32 sp[6];
    f32 v;
    f32 f3;
    f32 f2;
    u8 *a2;
    u8 *vtbl;
    u8 *p;

    v = *(f32 *)(arg0 + 0xD0);
    if (*(f32 *)(arg0 + 0xEC) < v) {
        v = *(f32 *)(arg0 + 0xEC);
    }
    a2 = *(u8 **)(*(u8 **)arg0 + 0x420);
    vtbl = *(u8 **)(a2 + 4);
    (*(void (**)(void *, f32 *))(void *)(vtbl + 0x14))(a2 + *(s16 *)(vtbl + 0x10), sp);
    f3 = *(f32 *)(arg0 + 0xFC);
    v = sp[0] * v - (1.0f - sp[0]) * *(f32 *)(*(u8 **)arg0 + 0x320) * f3;
    f2 = *(f32 *)(arg0 + 0x110) * (sp[1] - *(f32 *)(arg0 + 0x114)) + *(f32 *)(arg0 + 0xF4);
    if (v < f2) {
        v = f2;
    }
    p = *(u8 **)(arg0 + 0x9C);
    *(f32 *)(p + 0x2B8) = v;
    *(f32 *)(p + 0x2BC) = f3;
    av1_s9w14s6_fn_00207090(*(u8 **)(arg0 + 0x9C));
}
void av1_s9w14s6_00273b00(u8 *arg0, s32 arg1, f32 arg2) {
    void *p;

    av1_s9w14s6_fn_00380e38(arg0 + 0xC, 0, 0x2E);
    *(u8 *)(arg0 + 0xC) = 0xFF;
    *(u8 *)(arg0 + 0xD) = 0xFF;
    *(u8 *)(arg0 + 0xE) = 0xFF;
    *(s8 *)(arg0 + 0xF) = (s8)(s32)(arg2 * 255.0f);
    if (arg1 != 0) {
        p = av1_s9w14s6_fn_0028d5c0(0x82, av1_s9w14s6_g_00428fe8, arg1, 0);
        *(void **)(arg0 + 0x3C) = p;
        if (p != NULL) {
            *(s8 *)(arg0 + 0x10) = 1;
            *(u16 *)(arg0 + 0x12) = av1_s9w14s6_fn_00253cd0(p, 0);
            *(s8 *)(arg0 + 0x14) = 3;
            *(s8 *)(arg0 + 0x15) = 1;
            *(s8 *)(arg0 + 0x16) = 1;
            *(s8 *)(arg0 + 0x17) = 1;
            *(s8 *)(arg0 + 0x19) = 0;
        }
    }
}
