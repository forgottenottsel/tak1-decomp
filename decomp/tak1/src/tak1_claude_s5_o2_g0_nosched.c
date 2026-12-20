#include "ps2_vu0_mmi.h"

void func_00289390(u8 *self, ps2_u128 *out) {
    u8 *b = self + 0x10;
    ps2_u128 t;
    f32 z = *(f32 *)(b + 0x38);
    f32 x = *(f32 *)(b + 0x30);
    f32 y = *(f32 *)(b + 0x34);

    PS2_MMI_PEXTLW(t, z, x);
    PS2_MMI_PEXTLW(t, y, t);
    y = !b;
    if (y) {
    }
    *out = t;
}
