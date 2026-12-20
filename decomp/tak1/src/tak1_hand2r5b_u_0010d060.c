#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010cd80(s32 a0, s32 a1);
extern s32 av1_gp_00421f38;
extern s32 av1_fn_00139320(s32 a0);
extern u8 av1_g_003ef908[];
extern s32 av1_fn_003821d0(u8 *buf, const char *fmt, ...);
extern s32 av1_fn_0021ab18(u8 *a0, s32 a1, s32 a2);
extern void av1_fn_00136e80(s32 a0, s32 a1);
extern s32 av1_g_003da160[];
extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern s32 av1_gp_00421628;
extern void av1_fn_00123920(s32 a0, const char *a1, s32 a2);
extern u8 av1_g_00420c00[];
extern u8 av1_g_00420c10[];
extern u8 av1_g_00420c20[];
extern u8 av1_g_00420bc8[];
extern u8 av1_g_00420c28[];

s32 func_0010D060(s32 a0, const char *name, s32 a2, s32 a3, s32 t0) {
    u8 buf[0x70];
    s32 v = av1_fn_0010cd80(a0, 0);
    s32 i;
    s32 g;
    s32 p;
    *(s32 *)PS2_PTR(a0 + 0x2c) = 0;
    if (a2 != 0) *(s32 *)PS2_PTR(a0 + 0x2c) = 0x20;
    if (t0 == 0) *(s32 *)PS2_PTR(a0 + 0x2c) |= 0x100;
    *(s32 *)PS2_PTR(a0 + 0x40) = a3;
    if (v != 0) *(s32 *)PS2_PTR(a0 + 0x2c) |= 0x1000;
    av1_fn_003821d0(buf, (const char *)av1_g_003ef908, av1_fn_00139320(av1_gp_00421f38), name);
    *(s32 *)PS2_PTR(a0) = av1_fn_0021ab18(buf, a0 + 4, a0 + 8);
    if (*(s32 *)PS2_PTR(a0) == 0) return 0;
    {
        s32 g0 = av1_gp_00421f38;
        *(s32 *)PS2_PTR(a0 + 0x2c) |= 0x4c00;
        av1_fn_00136e80(g0, 0);
    }
    g = av1_gp_00421f38;
    p = 0;
    if (*(s32 *)PS2_PTR(g + 0x254) != 0) p = *(s32 *)PS2_PTR(g + 0x24c);
    *(f32 *)PS2_PTR(p + 0x2a0) = 10000.0f;
    i = 0;
    for (;;) {
        if (av1_fn_00385298(name, (const char *)PS2_PTR(av1_g_003da160[i])) == 0) break;
        if (*(s8 *)PS2_PTR(av1_g_003da160[i]) == 0) break;
        i++;
    }
    if (*(s8 *)PS2_PTR(av1_g_003da160[i]) != 0) {
        av1_fn_00123920(av1_gp_00421628 + 0x104, (const char *)PS2_PTR(av1_g_003da160[i]), 1);
    }
    *(s32 *)PS2_PTR(a0 + 0x8c) = 0;
    if (av1_fn_00385298(name, (const char *)av1_g_00420c00) == 0) {
        *(f32 *)PS2_PTR(a0 + 0x8c) = -0.5f;
    } else if (av1_fn_00385298(name, (const char *)av1_g_00420c10) == 0
               || av1_fn_00385298(name, (const char *)av1_g_00420c20) == 0) {
        *(f32 *)PS2_PTR(a0 + 0x8c) = -0.25f;
    } else if (av1_fn_00385298(name, (const char *)av1_g_00420bc8) == 0) {
        *(f32 *)PS2_PTR(a0 + 0x8c) = -0.4f;
    } else if (av1_fn_00385298(name, (const char *)av1_g_00420c28) == 0) {
        *(f32 *)PS2_PTR(a0 + 0x8c) = -0.25f;
    }
    return 1;
}
