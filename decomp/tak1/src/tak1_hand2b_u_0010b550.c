#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b390(s32, s32, s32, s32);
extern f32 av1_g_00420b5c;

s32 func_0010B550(s32 a0) {
    f32 f;
    if (av1_fn_0010b390(a0, 7, 8, -1) == 0) {
        return 0;
    }
    switch (*(s32 *)PS2_PTR(a0 + 332)) {
    case 7:
        f = *(f32 *)PS2_PTR(a0 + 344);
        break;
    case 8:
        f = av1_g_00420b5c;
        break;
    default:
        return 0;
    }
    *(f32 *)PS2_PTR(a0 + 224) = f;
    return 1;
}
