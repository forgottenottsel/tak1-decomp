#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002bfd28(u8 *a0, s32 a1);
extern f32 *av1_fn_002c03d0(s32 a0);

void func_002C0D98(u8 *a0, u8 a1, ps2_u128 *a2) {
    s32 s0 = av1_fn_002bfd28(a0, a1);
    if (s0 != 0) {
        f32 *m = av1_fn_002c03d0(s0);
        f32 *v = (f32 *)PS2_PTR(*(s32 *)PS2_PTR(s0 + 0xd8) + 0x94);
        f32 vx = v[0];
        f32 vy = v[1];
        f32 vz = v[2];
        f32 rx = vx * m[0] + vy * m[4] + vz * m[8] + m[12];
        f32 ry = vx * m[1] + vy * m[5] + vz * m[9] + m[13];
        f32 rz = vx * m[2] + vy * m[6] + vz * m[10] + m[14];
        ps2_u128 q;
        PS2_MMI_PEXTLW_NV(q, rz, rx);
        PS2_MMI_PEXTLW_NV(q, ry, q);
        *a2 = q;
    }
}
