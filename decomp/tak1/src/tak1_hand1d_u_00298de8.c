#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_gp_0042ccec;
extern void av1_fn_002af448(s32);
extern u8 av1_fn_0028a6f0(s32, s32);

void func_00298DE8(s32 a0) {
    s32 c;
    if (!(((*(s32 *)PS2_PTR(a0 + 20) >> 30) ^ 1) & 1)) {
        return;
    }
    av1_gp_0042ccec = 1;
    switch (*(s32 *)PS2_PTR(a0 + 20) & 3) {
    case 0:
        av1_fn_002af448(a0);
        break;
    case 1:
        av1_gp_0042ccec = av1_fn_0028a6f0(*(s32 *)PS2_PTR(a0), (*(s32 *)PS2_PTR(a0 + 20) >> 29) & 1);
        break;
    case 2:
        break;
    }
    if (av1_gp_0042ccec != 0) {
        for (c = *(s32 *)PS2_PTR(a0 + 4); c != 0; c = *(s32 *)PS2_PTR(c + 8)) {
            func_00298DE8(c);
        }
    }
}
