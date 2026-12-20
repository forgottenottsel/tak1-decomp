#include "ps2_vu0_mmi.h"

extern void av1_fn_002e8de8(s32, s32);
extern void av1_fn_003239f8(s32);

void func_00324410(s32 a0) {
    s32 idx;
    s32 t;
    s32 p;
    ps2_u128 q;
    *(s32 *)PS2_PTR(a0 + 1588) = 0;
    if (*(s32 *)PS2_PTR(a0 + 1720) == 2) {
        return;
    }
    p = a0 + 1184;
    if (*(s32 *)PS2_PTR(a0 + 1684) == 1) {
        idx = *(s32 *)PS2_PTR(a0 + 1688);
        q = *(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 1696));
        if (idx >= 0 && idx < *(s32 *)PS2_PTR(p + 8)) {
            t = idx * 144;
            *(s32 *)PS2_PTR(t + *(s32 *)PS2_PTR(p + 84) + 8) = 0;
            *(ps2_u128 *)PS2_PTR(t + *(s32 *)PS2_PTR(p + 84) + 16) = q;
        }
    }
    av1_fn_002e8de8(p, 0);
    av1_fn_003239f8(a0);
}
void func_00340998(s32 a0) {
    s32 vt;
    vt = *(s32 *)PS2_PTR(a0 + 416);
PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 260))(a0 + *(s16 *)PS2_PTR(vt + 256), vt);
}
