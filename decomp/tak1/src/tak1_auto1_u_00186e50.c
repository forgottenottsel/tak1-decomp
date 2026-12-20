#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_001c1950(ps2_u128 pos);
extern void av1_fn_0031e248(void *a0, void *a1, f32 f12, void *a2, void *a3, void *t0);

ps2_u128 func_00186E50(u8 *o, f32 t) {
    ps2_u128 v;
    ps2_u128 tmp;
    u8 *h = (u8 *)av1_fn_001c1950(*(ps2_u128 *)(o + 0x40));

    v = *(ps2_u128 *)(h + 0x40);
    av1_fn_0031e248(o, &v, t, h + 0x80, &v, &tmp);
    return v;
}
