#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042cbd0;

void func_0022A0E8(u8 *a0, s32 a1)
{
    ps2_u128 q;
    f32 w;
    if (a1 == 0xffff) {
        if (a0 != 0) {
            f32 one = 1.0f;
            w = 0.0f;
            PS2_MMI_PEXTLW_NV(q, w, w);
            a0 = (u8 *)PS2_PTR(PS2_ADDR(&av1_gp_0042cbd0));
            PS2_MMI_PEXTLW_NV(q, one, q);
            *(ps2_u128 *)a0 = q;
        }
    }
}
