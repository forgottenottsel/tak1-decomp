#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_0037c790(void *a0, s32 a1, void *a2);
void func_0039AAB0(s32 a0, u32 a1, u8 *a2, s32 a3, s32 a4) {
    u32 i;
    ps2_u128 m0[4];
    ps2_u128 m1[4];
    (void)a0;
    for (i = 0; i < a1; i++) {
        ps2_u128 *p1 = m1;
        av1_fn_0037c790(m0, a3, a2);
        av1_fn_0037c790(p1, a4, a2);
        PS2_MMI_TRANSPOSE4X4(p1, p1);
        *(volatile ps2_u128 *)(a2 + 0x70) = ((volatile ps2_u128 *)m1)[0];
        *(volatile ps2_u128 *)(a2 + 0x80) = ((volatile ps2_u128 *)m1)[1];
        *(volatile ps2_u128 *)(a2 + 0x40) = ((volatile ps2_u128 *)m0)[0];
        *(volatile ps2_u128 *)(a2 + 0x50) = ((volatile ps2_u128 *)m0)[1];
        *(volatile ps2_u128 *)(a2 + 0x60) = ((volatile ps2_u128 *)m0)[2];
        a2 += 0x90;
    }
}
