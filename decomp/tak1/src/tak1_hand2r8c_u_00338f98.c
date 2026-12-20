#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 a;
    s32 b;
} P_00338f98;

extern void av1_fn_00336bf0();

void func_00338F98(s32 a0, s32 a1, s32 a2, P_00338f98 a3) {
    av1_fn_00336bf0(a0, a1, a2, a3);
}
