#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern s32 av1_gp_0042c820;
extern s32 av1_fn_002be530(s32 a0, s32 a1, s32 a2);
extern u8 av1_g_003f95d0[];
extern u8 av1_g_004240b8[];
extern s32 av1_gp_0042ad84;
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

void func_0017B058(s32 a0, s32 a1) {
    s32 best = 0x64;
    s32 found = 0;
    s32 mode = av1_fn_002be098(a0, a1);
    s32 m = av1_gp_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 0x14);
    while (n != 0) {
        s32 obj = *(s32 *)PS2_PTR(n);
        if (obj != 0
            && (*(s32 *)PS2_PTR(obj) & *(s32 *)PS2_PTR(PS2_ADDR(&av1_gp_0042c820) + 4)) == av1_gp_0042c820
            && *(s32 *)PS2_PTR(obj + 0x268) == 0x69) {
            s32 layer = av1_fn_002be530(*(s32 *)PS2_PTR(obj + 0xa4), 3, PS2_ADDR(av1_g_003f95d0));
            if (av1_fn_002be530(*(s32 *)PS2_PTR(obj + 0xa4), 3, PS2_ADDR(av1_g_004240b8)) != 0 && layer < best) {
                if (mode == 10 && layer < 7) {
                    best = layer;
                    found = obj;
                } else if (mode == 11 && layer >= 7) {
                    best = layer;
                    found = obj;
                }
            }
        }
        m = av1_gp_0042ad84;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(m + 0x14);
    }
    av1_fn_002bdf98(a0, a1, found);
}
