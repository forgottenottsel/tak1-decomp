#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042c4f0;
extern s64 av1_gp_0042c4e0;
extern void av1_fn_0019e330(u8 *a0, s32 a1, ps2_u128 a2);
extern s32 av1_fn_0032b8e0(u8 *a0, s32 a1);

void func_0019E810(u8 *self, s32 a1) {
    s32 n = *(s32 *)(self + 0x5a8) + 1;
    *(s32 *)(self + 0x5a8) = n;
    if (n == 1) {
        ps2_u128 *v = (ps2_u128 *)PS2_PTR(PS2_ADDR(&av1_gp_0042c4e0));
        if (av1_gp_0042c4f0 == 0) {
            f32 x = 0.0f;
            f32 y = -1.0f;
            f32 z = 0.0f;
            ps2_u128 q;
            PS2_MMI_PEXTLW_NV(q, z, x);
            PS2_MMI_PEXTLW_NV(q, y, q);
            *(volatile ps2_u128 *)v = q;
            *(volatile s32 *)&av1_gp_0042c4f0 = 1;
        }
        av1_fn_0019e330(self, a1, *v);
    }
    av1_fn_0032b8e0(self, a1);
}
