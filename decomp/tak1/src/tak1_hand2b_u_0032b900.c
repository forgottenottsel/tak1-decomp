#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002eeab8(s32);
extern void av1_fn_0032ee80(s32);
extern u8 av1_g_0042c824[];
extern s32 av1_gp_0042c820;

static __inline__ void activate_32b900(s32 a0) {
    if (*(u8 *)PS2_PTR(a0 + 645) == 0) {
        *(u8 *)PS2_PTR(a0 + 646) = 1;
        av1_fn_0032ee80(a0);
    }
}

void func_0032B900(s32 a0) {
    s32 o = av1_fn_002eeab8(a0);
    if (o == 0) return;
    if ((*(s32 *)PS2_PTR(o) & *(s32 *)PS2_PTR(PS2_ADDR(av1_g_0042c824))) != av1_gp_0042c820) {
        activate_32b900(a0);
    } else {
        if (*(u8 *)PS2_PTR(o + 646) != 0) activate_32b900(a0);
    }
}
