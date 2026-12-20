#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001F09F0(s32 a0, s32 a1) {
    ps2_u128 q;
    s32 v;
    s32 c;
    f32 lim;
    f32 len;
    f32 d;
    PS2_VU0_LQC2(vf2, 32, a1);
    PS2_VU0_VBC(max, w, xyzw, vf4, vf0, vf0);
    PS2_VU0_LQC2(vf3, 4128, a0);
    lim = *(f32 *)PS2_PTR(a0 + 0xfb8);
    PS2_VU0_SQC2(vf2, 4096, a0);
    PS2_VU0_QMFC2(q, vf2);
    PS2_MMI_PROT3W_W1(c, q);
    PS2_VU0_LQC2(vf1, 16, a1);
    PS2_VU0_V3_T(a1, sub, xyzw, vf3, vf3, vf1);
    len = ((union { s32 i; f32 f; }){c}).f;
    PS2_VU0_V3_T(a1, mul, xyzw, vf2, vf2, vf3);
    c = 1;
    PS2_VU0_ABC_T(a1, add, y, x, vf2, vf2);
    PS2_VU0_VBC_T(a1, madd, z, x, vf4, vf4, vf2);
    PS2_VU0_QMFC2_T(a1, v, vf4);
    d = ((union { s32 i; f32 f; }){v}).f;
    *(f32 *)PS2_PTR(a0 + 0xff8) = d / len;
    if (!(lim < len)) {
        c = 0;
    }
    if ((u8)c != 0) {
        *(s32 *)PS2_PTR(a0 + 0xff4) = *(u8 *)PS2_PTR(a1 + 0x32);
        *(s8 *)PS2_PTR(a0 + 0x1030) = 0;
    } else {
        *(s8 *)PS2_PTR(a0 + 0x1030) = 1;
        *(s32 *)PS2_PTR(a0 + 0xff4) = *(s32 *)PS2_PTR(a0 + 0x2e0);
    }
}
