#include "ps2_types.h"

extern s32 av1_gp_0042cca8;
extern void av1_fn_0027fda0(s32 a0, s32 a1, s32 a2);

void func_0027FD70(s32 a0, s32 a1, s32 a2) {
    av1_gp_0042cca8 = a2;
    av1_fn_0027fda0(a0, a1, a2);
}
