#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_00267e68(void *a0, s32 a1, void *a2, void *a3, f32 f12, f32 f13, f32 f14, f32 f15,
                             f32 f16, void *t0, s32 t1, s32 t2);
extern u8 av1_g_002682a8[];
extern void av1_fn_002682a8(void *a0, f32 f12);

void *func_00267C70(void *a0, s32 a1, void *a2, void *a3, f32 x, f32 y, f32 f14, f32 f15, f32 f16,
                    f32 f17, f32 f18, void *t0, s32 t1, s32 t2)
{
    u8 *o = (u8 *)av1_fn_00267e68(a0, a1, a2, a3, f14, f15, f16, f17, f18, t0, t1, t2);
    ps2_u128 q;
    f32 z;
    PS2_MMI_PEXTLW_NV(q, y, x);
    z = 0.0f;
    PS2_MMI_PEXTLW_NV(q, z, q);
    *(u8 **)(o + 0x184) = av1_g_002682a8;
    *(ps2_u128 *)(o + 0x100) = q;
    av1_fn_002682a8(o, z);
    return o;
}
