#include "ps2_types.h"
extern f32 av1_gp_0042cf2c;
extern f32 av1_gp_0042cf28;

static __inline__ f32 inf_3341d0(void) {
    union { u32 i; f32 f; } u;
    u.i = 0x7f800000U;
    return u.f;
}

void func_003341D0(s32 initialize, s32 priority) {
    if (priority == 0xffff && initialize != 0) {
        av1_gp_0042cf28 = inf_3341d0();
        av1_gp_0042cf2c = -1.2621774483536189e-29f;
    }
}
