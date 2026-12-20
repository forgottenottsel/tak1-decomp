#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00456840[];
extern u8 av1_g_0044e840[];
extern s32 av1_gp_0042cff4;
extern s32 av1_gp_0042cfec;
extern s32 av1_fn_0036eda8(s32 a0, s32 a1, s32 a2);

s32 func_003696E0(s32 a0, s32 block) {
    s32 src;
    s32 n;
    if (av1_gp_0042cff4 != 0) {
        src = PS2_ADDR(av1_g_00456840) - av1_gp_0042cff4;
    } else {
        s32 r;
        goto start;
    fail:
        return 0;
    start:
        do {
            r = PS2_CALLFN(s32, (s32, s32), av1_gp_0042cfec)(PS2_ADDR(av1_g_0044e840), 0x8000);
            av1_gp_0042cff4 = r;
            if (r == 0 && block == 0) goto fail;
        } while (r == 0);
        src = PS2_ADDR(av1_g_0044e840);
    }
    n = av1_fn_0036eda8(a0, src, av1_gp_0042cff4);
    av1_gp_0042cff4 -= n;
    return n;
}
