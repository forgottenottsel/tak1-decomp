#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042b194[];
extern f32 av1_g_0042cea0;
extern s32 av1_g_0042ceac;

s32 func_0030BB18(s32 a0) {
    s32 p;
    if (av1_g_0042ceac == 0) {
        f32 f = *(f32 *)PS2_PTR(PS2_ADDR(av1_g_0042b194));
        s32 d = PS2_ADDR(&av1_g_0042cea0);
        av1_g_0042ceac = 1;
        av1_g_0042cea0 = f;
        *(f32 *)PS2_PTR(d + 4) = f;
        *(f32 *)PS2_PTR(d + 8) = f;
    }
    p = *(s32 *)PS2_PTR(a0);
    if (p != 0) {
        *(s32 *)PS2_PTR(a0) = p + 12;
        return p;
    }
    return PS2_ADDR(&av1_g_0042cea0);
}
