#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0027b490(s32, s32);
extern s32 av1_fn_002bdfe0(s32, s32, s32, f32);
extern s32 av1_g_00421f38;
extern s32 av1_g_0042cca4;

s32 func_001743B0(s32 a0, s32 a1) {
    s32 g = av1_g_00421f38;
    s32 v1 = 0;
    s32 v0;
    f32 f12;
    v0 = *(s32 *)PS2_PTR(g + 596);
    if (v0 != 0) {
        v1 = *(s32 *)PS2_PTR(g + 588);
    }
    f12 = 0.0f;
    if (v1 != 0) {
        PS2_VU0_LQC2(vf1, 128, v1);
        PS2_VU0_VBC(max, w, xyzw, vf2, vf0, vf0);
        PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
        PS2_VU0_ABC(add, y, x, vf1, vf1);
        PS2_VU0_VBC(madd, z, x, vf2, vf2, vf1);
        PS2_VU0_QMFC2(v0, vf2);
        f12 = ((union { s32 i; f32 f; }){v0}).f;
    }
    return av1_fn_002bdfe0(a0, a1, g, f12);
}
void func_00201FD8(s32 a0) {
    s32 buf[4];
    s32 obj;
    s32 vt;
    if (*(s32 *)PS2_PTR(a0 + 1420) == -1) {
        return;
    }
    obj = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 1032);
    vt = *(s32 *)PS2_PTR(obj + 4);
    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 20))(obj + *(s16 *)PS2_PTR(vt + 16), PS2_ADDR(buf));
    if (buf[0] == *(s32 *)PS2_PTR(a0 + 1420)) {
        *(f32 *)PS2_PTR(a0 + 1416) = av1_fn_0027b490(av1_g_0042cca4, buf[0]) - *(f32 *)PS2_PTR(a0 + 1424);
    }
}
