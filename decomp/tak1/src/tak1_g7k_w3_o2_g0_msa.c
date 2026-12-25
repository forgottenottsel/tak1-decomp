#include "ps2_types.h"

extern s32 av1_fn_0025ac28(u16 id, u16 mask);
extern s32 av1_g_0042cddc;
extern s32 func_002B3AC0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 f12, f32 f13, f32 f14, f32 f15);
extern s32 g_004214C8;
extern u16 av1_fn_00254670(void);
extern u8 *av1_fn_002541a0(u32 a0);
extern void av1_fn_0024d578(s32 ctx, u32 which, s32 val);
extern void av1_fn_0024d7e0(s32 row, s32 col);
extern void func_002B2DA0(s32 a0);

void func_0010E568(void *a0, s32 a1, s32 a2) {
    u8 *p = (u8 *)a0;
    if (a1 != *(u8 *)(p + 0x18)) {
        if (a1 != 0) {
            *(f32 *)(p + 0x20) = 1.0f;
            *(s32 *)(p + 0x24) = 0x00508050;
        } else {
            *(f32 *)(p + 0x20) = 1.5f;
            *(s32 *)(p + 0x24) = 0x00805050;
        }
    }
    if (a2 >= 0 && *(s32 *)(p + 0x1c) != a2) {
        if (*(s32 *)(p + 0x00) != 0) {
            func_002B2DA0(*(s32 *)(p + 0x00));
        }
        *(s32 *)(p + 0x00) = func_002B3AC0(
            g_004214C8, a2, 0x100, 0x1000, *(s32 *)(p + 0x24), 0x80,
            *(f32 *)(p + 0x10) * 512.0f, *(f32 *)(p + 0x14) * 448.0f,
            *(f32 *)(p + 0x20), *(f32 *)(p + 0x20));
        *(s32 *)(p + 0x1c) = a2;
    }
    *(u8 *)(p + 0x18) = (u8)a1;
}
s32 func_00299AC8(u32 a0, u32 a1) {
    s32 ret;
    if (a0 == 0xffffffffU) {
        ret = av1_fn_00254670();
    } else if (a1 == 0xffffffffU) {
        ret = (s32)a0;
    } else {
        u8 *p = av1_fn_002541a0(a0);
        av1_fn_0024d578(0, 1, *(s16 *)(p + 0));
        av1_fn_0024d7e0(0, 3);
        av1_fn_0024d578(0, 3, p[4]);
        av1_fn_0024d7e0(0, 4);
        av1_fn_0024d578(0, 4, p[5]);
        av1_fn_0024d7e0(0, 5);
        av1_fn_0024d578(0, 5, p[6]);
        ret = *(s16 *)(p + 0);
        if (av1_fn_0025ac28(*(u16 *)(p + 0), 0x10) != 0) {
            av1_g_0042cddc = *(s16 *)(p + 0);
        }
    }
    return ret;
}
