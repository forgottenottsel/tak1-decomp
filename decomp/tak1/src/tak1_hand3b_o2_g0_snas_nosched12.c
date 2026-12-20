#include "ps2_vu0_mmi.h"

s32 func_0026D500(s32 a0, s32 a1, s32 a2) {
    s32 p;
    s32 bits;
    s32 res;
    f32 r;
    f32 d;
    (void)a0;
    p = *(s32 *)PS2_PTR(a1 + 0);
    PS2_VU0_QMTC2(vf3, a2);
    PS2_VU0_VBC(max, w, xyzw, vf2, vf0, vf0);
    r = *(f32 *)PS2_PTR(a1 + 88);
    PS2_VU0_LQC2(vf1, 64, p);
    res = 1;
    PS2_VU0_V3(sub, xyzw, vf1, vf1, vf3);
    PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
    PS2_VU0_ABC(add, y, x, vf1, vf1);
    PS2_VU0_VBC(madd, z, x, vf2, vf2, vf1);
    PS2_VU0_QMFC2(bits, vf2);
    d = ((union { s32 i; f32 f; }){bits}).f;
    if (!(d < r)) {
        res = 0;
    }
    return res;
}
