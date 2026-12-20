#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_002be098(s32 a0, s32 a1);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

extern s32 av1_fn_002be150(s32 a0, s32 a1, u8 *flag);
extern void av1_fn_002dcd88(s32 a0, s32 a1, u8 *a2);
extern void av1_fn_0032cd78(s32 a0, s32 a1, s32 a2, f32 f12);
extern void av1_fn_0021d348(s32 a0);

void func_00302370(s32 a0, s32 a1) {
    u8 st[2];
    s32 o = *(s32 *)PS2_PTR(a0 + 0xc8);
    s32 k = av1_fn_002be098(a0, a1);
    s32 m = av1_fn_002be150(a0, a1, &st[0]);
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    ps2_u128 q = pk(x, y, z);
    av1_fn_002dcd88(o, m, &st[1]);
    *(ps2_u128 *)PS2_PTR(k + 0x450) = q;
    av1_fn_0032cd78(k, o, st[1], 1.0f);
    if (st[0] && m != 0) {
        av1_fn_0021d348(m);
    }
}
