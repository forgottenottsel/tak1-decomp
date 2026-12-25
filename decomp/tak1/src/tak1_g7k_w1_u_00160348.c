#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern u8 *func_002BE098(void);

void func_00160348(void) {
    u8 *base = func_002BE098();
    u8 *a0 = base + 0x50;
    u8 *v0 = base + 0x3e50;
    f32 f0 = *(f32 *)(a0 + 0x18);
    f32 f1 = *(f32 *)(a0 + 0x1c);
    f32 f2 = *(f32 *)(a0 + 0x20);
    ps2_u128 r;
    PS2_MMI_PEXTLW_NV(r, f2, f0);
    PS2_MMI_PEXTLW_NV(r, f1, r);
    v0[0x256] = 1;
    PS2_SQ(v0 + 0x240, r);
    v0[0x257] = 0;
}
