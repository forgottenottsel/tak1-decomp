#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 g_0042c800;
extern s32 g_0042c804;
extern s32 gp_0042ac60;
extern u8 g_700023d0[];
extern void func_00147508(u8 *a0, s32 a1, ps2_u128 a2, ps2_u128 a3, u8 *t0);
extern s32 func_00366510(u8 *a0, ps2_u128 *a1, ps2_u128 *a2);

void func_00147430(u8 *a0, u8 *a1, u8 *a2) {
    ps2_u128 pos;
    ps2_u128 nrm;

    if (func_00366510(a2, &pos, &nrm) == 0) {
        nrm = PS2_LQ(g_700023d0);
        pos = PS2_LQ(a0 + 0x40);
    }
    if (a0 == *(u8 **)(a2 + 0x24)) {
        PS2_VU0J_V3_VF0(sub, xyzw, nrm, nrm);
    }
    if ((*(u32 *)a1 & (u32)g_0042c804) == (u32)g_0042c800) {
        func_00147508(a0, *(s32 *)(a1 + 0xb8), pos, nrm, a2);
    } else {
        func_00147508(a0, gp_0042ac60, pos, nrm, a2);
    }
}
