#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_gp_0042cced;
extern void av1_fn_00289bf0(s32 a0);
extern u8 av1_fn_0028a6f0(s32 a0, s32 a1);
extern void av1_fn_00298ea8(s32 a0);

void func_00298EA8(s32 a0) {
    s32 t;
    if ((((*(s32 *)PS2_PTR(a0 + 0x14) >> 30) ^ 1) & 1) == 0) return;
    av1_gp_0042cced = 1;
    t = *(s32 *)PS2_PTR(a0 + 0x14) & 3;
    switch (t) {
    case 0:
        av1_fn_00289bf0(*(s32 *)PS2_PTR(a0) + 0x60);
        break;
    case 1:
        av1_gp_0042cced = av1_fn_0028a6f0(*(s32 *)PS2_PTR(a0), (*(s32 *)PS2_PTR(a0 + 0x14) >> 29) & 1);
        if (av1_gp_0042cced == 0) return;
        av1_fn_00289bf0(*(s32 *)PS2_PTR(a0));
        break;
    case 2:
    case 3:
        break;
    }
    if (av1_gp_0042cced != 0) {
        s32 c;
        for (c = *(s32 *)PS2_PTR(a0 + 4); c != 0; c = *(s32 *)PS2_PTR(c + 8)) av1_fn_00298ea8(c);
    }
}
