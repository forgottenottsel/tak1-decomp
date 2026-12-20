#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32);
extern void av1_fn_0034ecc8(s32);

s32 func_00349BB8(s32 a0, s32 a1) {
    s32 o = *(s32 *)PS2_PTR(a0 + 380);
    s32 vt;
    if (o == 0) { return 1; } vt = *(s32 *)PS2_PTR(o + 32); return PS2_CALLFN(s32, (s32, s32, s32), *(s32 *)PS2_PTR(vt + 132))(o + *(s16 *)PS2_PTR(vt + 128), a1, o);
}
