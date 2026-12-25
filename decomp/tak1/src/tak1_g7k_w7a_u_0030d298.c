#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_0032a6e8(u8 *a0);
extern void func_0030c580(u8 *a0, f32 f12);

void func_0030D298(u8 *a0, f32 a1) {
    if (a0[0x286] != 0) {
        func_0032a6e8(a0);
        func_0030c580(a0, a1);
        if (a0[0x28d] == 0) {
            ps2_u128 v = PS2_LQ(a0 + 0x2b0);
            f32 vx;
            f32 vy;
            f32 vz;
            f32 *m = (f32 *)(a0 + 0x50);
            f32 rx, ry, rz;
            ps2_u128 r;
            ps2_u128 pos;

            PS2_MMI_W0_F(vx, v);
            PS2_MMI_PROT3W_W1_NV(vy, v);
            PS2_MMI_PEXTUW_Z_W2_NV(vz, v);
            rx = vx * m[0] + vy * m[3] + vz * m[6];
            ry = vx * m[1] + vy * m[4] + vz * m[7];
            rz = vx * m[2] + vy * m[5] + vz * m[8];
            pos = PS2_LQ(a0 + 0x40);
            PS2_MMI_PEXTLW_NV(r, rz, rx);
            PS2_MMI_PEXTLW_NV(r, ry, r);
            PS2_VU0J_QMTC2(r, r);
            PS2_VU0J_V3(add, xyzw, pos, r, pos);
            PS2_SQ(a0 + 0x2a0, pos);
        }
    }
}
