#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* pi / 180 */
extern f32 av1_g_0042b860;

typedef union { s32 i; f32 f; } FloatBits;

/* out = pos moved by `dist` along the heading `deg` (degrees): x += dist * sin, z += dist * cos. */
void func_002D24E0(s32 pos, s32 out, f32 deg, f32 dist) {
    f32 sincos[2];
    s32 bits;
    f32 s;
    f32 c;
    f32 to_radians = av1_g_0042b860;

    PS2_VU0_LQC2(vf5, 0, pos);
    deg *= to_radians;
    PS2_VU0_LQC2(vf4, 0, out);
    /* VU0 microprogram at 0xd0: sine in vf2.x and cosine in vf3.x of the angle in vf1.x. */
    PS2_VU0_QMTC2(vf1, deg);
    PS2_VU0_VCALLMS(0xd0);
    PS2_VU0_QMFC2_I(bits, vf2);
    PS2_FPU_MTC1(s, bits);
    PS2_VU0_QMFC2(bits, vf3);
    sincos[0] = s;
    c = ((FloatBits){bits}).f;

    PS2_VU0_QMTC2(vf1, dist * s);
    dist *= c;
    PS2_VU0_VBC(add, x, x, vf5, vf5, vf1);
    sincos[1] = c;
    PS2_VU0_VBC(add, x, x, vf4, vf0, vf5);
    PS2_VU0_SQC2(vf4, 0, out);
    PS2_VU0_QMTC2(vf2, dist);
    PS2_VU0_LQC2(vf1, 0, pos);
    PS2_VU0_VBC(add, z, x, vf2, vf2, vf1);
    PS2_VU0_VBC(add, x, z, vf4, vf0, vf2);
    PS2_VU0_SQC2(vf4, 0, out);
    (void)sincos;
}
