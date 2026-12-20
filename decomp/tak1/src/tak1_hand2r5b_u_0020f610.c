#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

ps2_u128 func_0020F610(s32 a0, ps2_u128 v) {
    f32 *m = (f32 *)PS2_PTR(a0 + 0x520);
    f32 x;
    f32 y;
    f32 z;
    f32 r0;
    f32 r1;
    f32 r2;
    ps2_u128 q;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    r0 = x * m[0] + y * m[3] + z * m[6];
    r1 = x * m[1] + y * m[4] + z * m[7];
    r2 = x * m[2] + y * m[5] + z * m[8];
    PS2_MMI_PEXTLW_NV(q, r2, r0);
    PS2_MMI_PEXTLW_NV(q, r1, q);
    return q;
}
