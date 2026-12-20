#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 a;
    s32 b;
} P_00338fc0;

extern void av1_fn_00336c58();

void func_00338FC0(s32 a0, s32 a1, s32 a2, P_00338fc0 a3) {
    av1_fn_00336c58(a0, a1, a2, a3);
}
