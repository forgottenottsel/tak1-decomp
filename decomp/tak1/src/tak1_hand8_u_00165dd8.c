#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 script, s32 args);
extern void av1_fn_002bdf98(s32 script, s32 args, s32 result);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
/* Yaw offset for each side, as float bits. */
extern s32 av1_g_0042caa8[2];
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern f32 av1_g_0042b860;

static __inline__ f32 to_radians(f32 degrees) { return av1_g_0042b860 * degrees; }

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (av1_g_0042b840 < a) a -= av1_g_0042b844;
    return a;
}

/* Script test: is the first object within 90 degrees of the way the second one faces (plus a side offset)? */
void func_00165DD8(s32 script, s32 args) {
    s32 self = av1_fn_002be098(script, args);
    s32 side = av1_fn_002be098(script, args);
    s32 target = av1_fn_002be098(script, args);
    if (target != 0) {
        f32 facing;
        f32 dx;
        f32 dz;
        ps2_u128 q;
        s32 bits;
        /* Heading: the target's yaw plus the offset for this side. */
        bits = PS2_ADDR(&av1_g_0042caa8[side]);
        PS2_VU0_LQC2(vf3, 0x2c0, target);
        bits = *(s32 *)PS2_PTR(bits);
        PS2_VU0_QMTC2(vf1, bits);
        PS2_VU0_LQC2(vf2, 0x40, self);
        PS2_VU0_LQC2(vf4, 0x40, target);
        PS2_VU0_VBC(add, y, x, vf1, vf1, vf3);
        PS2_VU0_VBC(sub, z, z, vf5, vf2, vf4);
        PS2_VU0_QMFC2(bits, vf1);
        PS2_VU0_VBC(sub, x, x, vf2, vf2, vf4);
        PS2_FPU_MTC1(facing, bits);
        PS2_VU0_QMFC2(bits, vf2);
        PS2_VU0_QMFC2(q, vf5);
        PS2_FPU_MTC1(dx, bits);
        PS2_MMI_PEXTUW_Z_W2_NV(dz, q);
        av1_fn_002bdf98(script, args, __builtin_fabsf(wrap_angle(av1_fn_0037cdc8(dx, dz) - facing)) < to_radians(90.0f));
    } else {
        av1_fn_002bdf98(script, args, 1);
    }
}
