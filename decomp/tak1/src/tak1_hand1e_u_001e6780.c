#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);
extern s32 av1_gp_00421f38;
extern void av1_fn_00136e80(s32, s32);
extern u8 av1_g_00426128[];
extern void av1_fn_002a2f48(s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern u8 av1_g_00426138[];
extern s32 av1_fn_00287fe0(s32, f32, f32, s32);
extern s32 av1_fn_00288420(s32, f32, f32);
extern void av1_fn_00355698(s32, s32);
extern void av1_fn_001c21d0(s32);

void func_001E6780(s32 a0) {
    s32 o;
    s32 h;
    av1_fn_001c19a0(*(s32 *)PS2_PTR(a0), 0x100, 1, 1, 0, 1);
    *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x380) = 1;
    o = *(s32 *)PS2_PTR(a0);
    if (*(s32 *)PS2_PTR(o + 0x4330) > 0) {
        s32 vt = *(s32 *)PS2_PTR(o + 0x30);
        PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x64))(o + *(s16 *)PS2_PTR(vt + 0x60), 1);
        {
            s32 g = av1_gp_00421f38;
            *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x4334) = 1.0f;
            av1_fn_00136e80(g, 0);
        }
        av1_fn_002a2f48(PS2_ADDR(av1_g_00426128), *(s32 *)PS2_PTR(a0) + 0x40, 0.0f, 1.0f, 1.0f, 1.0f,
                        0, 0, 0, 0, 0, -1, 0);
        av1_fn_00287fe0(PS2_ADDR(av1_g_00426138), 1.0f, 0.0f, PS2_ADDR(&h));
        av1_fn_00288420(h, 1.0f, 1.0f);
        if (h != 0) {
            av1_fn_00355698(h, 3);
        }
        av1_fn_001c21d0(*(s32 *)PS2_PTR(a0));
    }
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x4330) += 1;
}
