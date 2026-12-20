#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002a8610(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 av1_g_00422e40[];
extern u8 av1_g_00422e50[];
extern void av1_fn_002aa140(s32, s32, f32);
extern void av1_fn_002aa210(s32, f32);

void func_0014D430(s32 a0, f32 f12) {
    s32 h;
    if (*(u8 *)PS2_PTR(a0 + 245) != 0) {
        if (*(f32 *)PS2_PTR(a0 + 216) == 0.0f) {
            *(f32 *)PS2_PTR(a0 + 216) = f12;
            h = av1_fn_002a8610(PS2_ADDR(av1_g_00422e40), a0 + 16, 0, 0, 0, 0, 1, 0, -1);
            av1_fn_002aa140(h, 20, *(f32 *)PS2_PTR(a0 + 208));
            if (h != 0) {
                av1_fn_002aa210(h, f12);
            }
            *(f32 *)PS2_PTR(a0 + 220) = 0.0f;
            *(f32 *)PS2_PTR(a0 + 212) = 0.0f;
        }
    } else if (*(s32 *)PS2_PTR(a0 + 240) == 0) {
        *(s32 *)PS2_PTR(a0 + 240) = av1_fn_002a8610(PS2_ADDR(av1_g_00422e50), a0 + 16, a0 + 32, 0, 0, 0, 0, 0, -1);
        if (*(s32 *)PS2_PTR(a0 + 240) != 0) {
            av1_fn_002aa140(*(s32 *)PS2_PTR(a0 + 240), 10, *(f32 *)PS2_PTR(a0 + 208));
        }
    }
}
