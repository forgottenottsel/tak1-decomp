#include "ps2_types.h"

extern const char g_0041db00[];
extern s32 av1_fn_0036b2c0(s32 a0);
extern s32 av1_fn_0038e098(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0);
extern s32 av1_g_003e7bac;
extern u8 av1_g_003e8d80[];
extern u8 av1_g_003e91c0[];
extern u8 av1_g_003e95c8[];
extern void av1_fn_0038b480(s32 a0);
extern void av1_fn_0038d900(void *a0, s32 a1);
extern void func_00370208(void *ctx, const char *msg);

s32 func_0036B710(s32 a0) {
    s32 ret;
    u8 *in_buf = av1_g_003e91c0;

    if (!av1_fn_0036b2c0(0x22)) {
        return 0;
    }
    *(s32 *)in_buf = a0;
    av1_fn_0038d900(in_buf, 4);
    ret = av1_fn_0038e098(av1_g_003e95c8, 0x22, 0, in_buf, 4, av1_g_003e8d80, 4, 0, 0);
    if (ret < 0) {
        av1_fn_0038b480(av1_g_003e7bac);
        return 0;
    }
    ret = *(s32 *)((unsigned long)av1_g_003e8d80 | 0x20000000u);
    av1_fn_0038b480(av1_g_003e7bac);
    return ret;
}
s32 func_00373070(void *a0, s32 *a1, s32 *a2, u32 *a3, s32 *a4) {
    u8 *self = (u8 *)a0;
    s32 ret = 1;

    *(s32 *)(self + *(s32 *)(self + 0x810) * 0x140 + 0x6cc) = 1;
    *(s32 *)(self + 0x1b0) = 1;
    if (*(s32 *)(self + 0x150) == 2) {
        a1[5] = 0;
        a1[4] = 0;
        a1[1] = 0;
        a1[0] = 0;
    }
    if (*(s32 *)(self + 0x174) == 3) {
        a2[0] = 2;
    } else {
        u32 eq;
        a2[0] = 1;
        eq = (*(s32 *)(self + 0x174) == 2);
        a3[1] = eq;
        a3[0] = eq;
    }
    if (*(s32 *)(self + 0x150) == 1) {
        func_00370208(a0, g_0041db00);
        ret = 0;
    }
    *a4 &= ~1;
    return ret;
}
