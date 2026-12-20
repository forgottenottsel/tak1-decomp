#include "ps2_vu0_mmi.h"

extern f32 av1_fn_001be258(s32, s32, s32);
extern u8 av1_g_003fce08[];

void func_00206B30(s32 a0) {
    s32 o = *(s32 *)PS2_PTR(a0 + 216);
    s32 t;
    f32 f;
    if (o == 0) {
        return;
    }
    if (*(u8 *)PS2_PTR(a0 + 220) & 1) {
        *(f32 *)PS2_PTR(o + 1276) = *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 156) + 232) + 40);
        return;
    }
    f = av1_fn_001be258(*(s32 *)PS2_PTR(a0), PS2_ADDR(av1_g_003fce08), 0);
    t = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 156) + 232);
    f = f / *(f32 *)PS2_PTR(t + 44);
    if (1.0f < f) {
        f = 1.0f;
    }
    *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 216) + 1276) = f * *(f32 *)PS2_PTR(t + 48);
}
