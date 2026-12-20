#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001584A8(u8 *o, u8 *src, s32 a2, f32 f) {
    ps2_u128 hi;
    ps2_u128 lo;

    if (src != 0) {
        hi = *(ps2_u128 *)(src + 0x10);
        lo = *(ps2_u128 *)(src + 0x0);
        PS2_MMI_MTSAB(PS2_ADDR(src), 0);
        o[0x780] = 1;
        PS2_MMI_QFSRV_NV(lo, hi, lo);
        *(ps2_u128 *)(o + 0x770) = lo;
    } else {
        u64 z = 0;
        ps2_u128 t;

        o[0x780] = 0;
        PS2_MMI_PEXTLW_NV(t, z, z);
        PS2_MMI_PEXTLW_NV(t, z, t);
        *(ps2_u128 *)(o + 0x770) = t;
    }
    o[0x760] = (u8)a2;
    *(f32 *)(o + 0x75c) = f;
    o[0x761] = 1;
}
