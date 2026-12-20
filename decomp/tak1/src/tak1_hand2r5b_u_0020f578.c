#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

ps2_u128 func_0020F578(s32 a0, ps2_u128 v) {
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
    r0 = x * m[0] + y * m[1] + z * m[2];
    r1 = x * m[3] + y * m[4] + z * m[5];
    r2 = x * m[6] + y * m[7] + z * m[8];
    PS2_MMI_PEXTLW_NV(q, r2, r0);
    PS2_MMI_PEXTLW_NV(q, r1, q);
    return q;
}
