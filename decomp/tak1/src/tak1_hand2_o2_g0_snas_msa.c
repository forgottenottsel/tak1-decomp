#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002dee70(s32, s32);
extern u8 av1_g_0042c698[];

void func_002E5998(s32 a0, s32 a1) {
    s32 p;
    *(s32 *)PS2_PTR(a1 + 476) = 0;
    p = *(s32 *)PS2_PTR(a0 + 60);
    while (p != 0 && av1_fn_002dee70(p, a1) == 0) {
        p = *(s32 *)PS2_PTR(p + 16);
    }
    if (p != 0) return;
    if (*(s32 *)PS2_PTR(a1 + 16) & *(s32 *)PS2_PTR(PS2_ADDR(av1_g_0042c698))) {
        av1_fn_002dee70(a0 + 48, a1);
    } else {
        av1_fn_002dee70(a0 + 36, a1);
    }
}
