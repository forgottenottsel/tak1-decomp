#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_0029D480(void *a0) {
    u8 *p = (u8 *)a0;
    f32 base = *(f32 *)(p + 0xc);
    *(f32 *)(p + 8) = base;
    if ((*(u16 *)(p + 2) & 2) != 0) {
        f32 t = *(f32 *)(p + 0x14);
        f32 scale = *(f32 *)(p + 0x1c);
        f32 res;
        PS2_VU0_QMTC2(vf1, t);
        PS2_VU0_VCALLMS(0x88);
        PS2_VU0_QMFC2_I(res, vf2);
        *(f32 *)(p + 8) = base + scale * res;
    }
    if (*(f32 *)(p + 8) < 0.0f) {
        *(f32 *)(p + 8) = 0.0f;
    }
}
