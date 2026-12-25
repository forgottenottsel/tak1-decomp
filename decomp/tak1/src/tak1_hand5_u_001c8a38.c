#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c8948(s32 a0);

#define W_1c8a38(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VGET_1c8a38(o, t) \
    PS2_CALLFN(ps2_u128, (s32, f32), W_1c8a38(W_1c8a38(o, 0x14), 0x14))((o) + *(s16 *)PS2_PTR(W_1c8a38(o, 0x14) + 0x10), t)

ps2_u128 func_001C8A38(s32 a0, f32 t) {
    s32 o2 = av1_fn_001c8948(a0);
    ps2_u128 a = VGET_1c8a38(a0, t);
    ps2_u128 b = VGET_1c8a38(o2, t);
    ps2_u128 d;
    ps2_u128 h;
    ps2_u128 r;
    f32 half = 0.5f;
    PS2_VU0J_V3(sub, xyzw, d, b, a);
    PS2_VU0J_QMTC2(h, half);
    PS2_VU0J_VBC(mul, x, xyzw, d, d, h);
    PS2_VU0J_V3(add, xyzw, r, a, d);
    return r;
}
