#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ s32 eq_2d4590(ps2_u128 a, ps2_u128 b) {
    s32 r = 0;
    f32 ax;
    f32 bx;
    f32 ay;
    f32 by;
    f32 az;
    f32 bz;
    PS2_MMI_W0_F(ax, a);
    PS2_MMI_W0_F(bx, b);
    if (ax == bx) {
        PS2_MMI_PROT3W_W1_NV(ay, a);
        PS2_MMI_PROT3W_W1_NV(by, b);
        if (ay == by) {
            PS2_MMI_PEXTUW_Z_W2_NV(az, a);
            PS2_MMI_PEXTUW_Z_W2_NV(bz, b);
            if (az == bz) r = 1;
        }
    }
    return r;
}

f32 func_002D4590(s32 o, ps2_u128 v) {
    s32 ne = eq_2d4590(PS2_LQ(PS2_PTR(o + 0x30)), v) == 0;
    if (ne) {
        s32 vt = *(s32 *)PS2_PTR(o + 0x14) + 0x20;
        PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 4))(o + *(s16 *)PS2_PTR(vt));
    }
    return *(f32 *)PS2_PTR(o + 0x40);
}
