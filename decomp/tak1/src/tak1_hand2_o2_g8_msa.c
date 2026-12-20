#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003811d0(s32, s32);
extern s32 av1_g_0042b7f0;
extern u8 av1_g_0042b7f4[];

s32 func_003311C0(s32 a0) {
    s32 p;
    for (p = *(s32 *)PS2_PTR(PS2_ADDR(av1_g_0042b7f4)); p != PS2_ADDR(&av1_g_0042b7f0); p = *(s32 *)PS2_PTR(p + 4)) {
        if (av1_fn_003811d0(*(s32 *)PS2_PTR(p), a0) == 0) {
            return *(s32 *)PS2_PTR(p);
        }
    }
    return 0;
}
