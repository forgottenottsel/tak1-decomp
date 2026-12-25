#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const f32 *func_002c03d0(void);

void func_002C0E80(const u8 *a0, u8 *a1) {
    if (a0 != 0) {
        const f32 *m = func_002c03d0();
        const f32 *v = (const f32 *)(*(const u8 **)(a0 + 0xd8) + 0xa0);
        f32 vx = v[0];
        f32 vy = v[1];
        f32 vz = v[2];
        f32 ox = vx * m[0] + vy * m[4] + vz * m[8] + m[12];
        f32 oy = vx * m[1] + vy * m[5] + vz * m[9] + m[13];
        f32 oz = vx * m[2] + vy * m[6] + vz * m[10] + m[14];
        ps2_u128 q;

        PS2_MMI_PEXTLW_NV(q, oz, ox);
        PS2_MMI_PEXTLW_NV(q, oy, q);
        PS2_SQ(a1, q);
    }
}
