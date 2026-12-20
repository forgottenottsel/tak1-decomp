#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_002d8620(const char *a0);
extern u8 av1_g_00412660[];
extern s32 av1_fn_002d2d28(s32 a0, s32 a1);
extern void av1_fn_002d3318(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_002d5688(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern u8 av1_g_00412678[];
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern u8 av1_g_003e7278[];
extern u8 av1_g_0042a220[];
extern s32 av1_g_004283ac;
extern u8 av1_g_0042a228[];
extern s32 av1_fn_0022ba38(s32 a0, const char *a1, const char *a2, void *a3, s32 a4, s32 a5, s32 a6);
extern u8 av1_g_0042a230[];
extern f32 av1_gp_0042a210;
extern void av1_fn_0022b5c0(s32 a0, const char *a1, const char *a2, f32 *a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f12);
extern u8 av1_g_0042a240[];
extern u8 av1_gp_0042a20d;
extern u8 av1_g_0042a250[];
extern u8 av1_gp_0042a20c;

s32 func_002D2DC0(s32 a0, u16 *a1) {
    char buf[112];
    s32 ok = 1;
    s32 i;
    if (a1 == 0) {
        av1_fn_002d8620((const char *)av1_g_00412660);
        return 0;
    }
    for (i = 0; i < a1[0]; i++) {
        s32 d = ((s32 *)(a1 + 2))[i];
        s32 r = av1_fn_002d2d28(a0, d);
        if (r != 0) {
            av1_fn_002d3318(r, d, *(s32 *)PS2_PTR(a0));
            if (*(u32 *)PS2_PTR(r + 4) == 0x80000000U) {
                s32 m = av1_fn_0021d158(0x90);
                *(s32 *)PS2_PTR(a0) = av1_fn_002d5688(m, d, d + 0x48, *(s32 *)PS2_PTR(d + 0x40), 0);
            }
        } else {
            av1_fn_003821d0(buf, (const char *)av1_g_00412678, d);
            ok = 0;
            av1_fn_002d8620(buf);
        }
    }
    for (i = 0; i < 32; i++) {
        av1_fn_003821d0(buf, (const char *)av1_g_0042a220, i);
        av1_fn_0022ba38(av1_g_004283ac, (const char *)av1_g_0042a228, buf, av1_g_003e7278 + i, 0, -1, 0);
    }
    av1_fn_0022b5c0(av1_g_004283ac, (const char *)av1_g_0042a228, (const char *)av1_g_0042a230, &av1_gp_0042a210, 0, 0, -1, 0, 1.0f);
    av1_fn_0022ba38(av1_g_004283ac, (const char *)av1_g_0042a228, (const char *)av1_g_0042a240, &av1_gp_0042a20d, 0, -1, 0);
    av1_fn_0022ba38(av1_g_004283ac, (const char *)av1_g_0042a228, (const char *)av1_g_0042a250, &av1_gp_0042a20c, 0, -1, 0);
    return ok;
}
