#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 args);
extern s32 av1_fn_002be098(s32 script, s32 args);
extern void av1_fn_00285668(ps2_u128 from, ps2_u128 to, s32 a2, s32 a3, s32 color);

#define MAX_STEPS 10

/* Script command: draws a stack of horizontal lines from `a` to `b`, from the ground up to `top`. */
void func_0017C1A8(s32 script, s32 args) {
    f32 heights[MAX_STEPS + 1];
    ps2_u128 a, b, base;
    s32 i;
    s32 steps;
    f32 top, x, step, height;

#if !defined(__mips__)
    a = PS2_U128_ZERO;
    b = PS2_U128_ZERO;
#endif
    top = av1_fn_002be0f8(script, args);
    steps = av1_fn_002be098(script, args);
    x = av1_fn_002be0f8(script, args);
    PS2_VU0J_SETI_K(z, b, x);
    x = av1_fn_002be0f8(script, args);
    PS2_VU0J_SETI_K(y, b, x);
    x = av1_fn_002be0f8(script, args);
    PS2_VU0J_SETI_K(x, b, x);
    x = av1_fn_002be0f8(script, args);
    PS2_VU0J_SETI_K(z, a, x);
    x = av1_fn_002be0f8(script, args);
    PS2_VU0J_SETI_K(y, a, x);
    x = av1_fn_002be0f8(script, args);
    PS2_VU0J_SETI_K(x, a, x);

    if (steps > MAX_STEPS) {
        steps = MAX_STEPS;
    }
    PS2_VU0J_QMTC2(base, 0.01f);
    PS2_VU0J_VBC(sub, x, y, base, b, base);
    PS2_VU0J_VBC_VF0(add, y, x, base, base);
    PS2_VU0J_QMFC2(height, base);
    step = height / ((f32)steps - 1.0f);
    for (i = 0; i <= steps; i++) {
        heights[i] = (f32)i * step + 0.01f;
    }
    for (i = 0; i <= steps; i++) {
        height = heights[i];
        PS2_VU0J_SETI_K(y, a, height);
        PS2_VU0J_VBCK_VF0(add, y, y, b, a);
        if (height < top) {
            av1_fn_00285668(a, b, 0, 0, 9);
        }
    }
    PS2_VU0J_SETI_K(y, a, top);
    PS2_VU0J_VBCK_VF0(add, y, y, b, a);
    av1_fn_00285668(a, b, 0, 0, 9);
}
