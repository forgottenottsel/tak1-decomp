#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 g_0042c9b0;
extern f32 g_0042c9b4;
extern f32 g_0042c9b8;
extern void func_002bdfe0(u8 *a0, s32 a1, f32 f12);

void func_00177C80(u8 *a0, s32 a1) {
    u8 *p = *(u8 **)(a0 + 0xc8);
    f32 *m = (f32 *)(p + 0x50);
    f32 rx, ry, rz;
    ps2_u128 r;
    ps2_u128 pos;
    f32 ox, oy, oz;

    rx = g_0042c9b0 * m[0] + g_0042c9b4 * m[3] + g_0042c9b8 * m[6];
    ry = g_0042c9b0 * m[1] + g_0042c9b4 * m[4] + g_0042c9b8 * m[7];
    rz = g_0042c9b0 * m[2] + g_0042c9b4 * m[5] + g_0042c9b8 * m[8];
    pos = PS2_LQ(p + 0x40);
    PS2_MMI_PEXTLW_NV(r, rz, rx);
    PS2_MMI_PEXTLW_NV(r, ry, r);
    PS2_VU0J_QMTC2(r, r);
    PS2_VU0J_V3(add, xyzw, r, pos, r);
    PS2_MMI_W0_F(ox, r);
    func_002bdfe0(a0, a1, ox);
    PS2_MMI_PROT3W_W1_NV(oy, r);
    func_002bdfe0(a0, a1, oy);
    PS2_MMI_PEXTUW_Z_W2_NV(oz, r);
    func_002bdfe0(a0, a1, oz);
}
