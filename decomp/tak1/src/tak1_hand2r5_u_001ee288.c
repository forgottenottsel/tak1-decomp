#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001be168(s32 a0, s32 a1, s32 a2);
extern ps2_u128 av1_fn_002dce40(s32 self, s32 idx);
extern ps2_u128 av1_fn_002dce70(s32 self, s32 idx);

static __inline__ void go_1ee288(s32 a0, u8 b, s32 a1) {
    if (b) {
        av1_fn_001be168(*(s32 *)PS2_PTR(a0), 1, a1);
    } else {
        av1_fn_001be168(*(s32 *)PS2_PTR(a0), 0, a1);
    }
}

void func_001EE288(s32 a0, s32 a1) {
    if (*(u8 *)PS2_PTR(a0 + 0x1148) != 0) {
        *(u8 *)PS2_PTR(a0 + 0x1148) = 0;
        go_1ee288(a0, *(u8 *)PS2_PTR(a0 + 0x1149), a1);
    } else {
        ps2_u128 q;
        f32 x;
        f32 y;
        s32 o = *(s32 *)PS2_PTR(a0);
        q = av1_fn_002dce40(o, *(u8 *)PS2_PTR(o + 0x42b7));
        PS2_MMI_PEXTUW_Z_W2_NV(x, q);
        o = *(s32 *)PS2_PTR(a0);
        q = av1_fn_002dce70(o, *(u8 *)PS2_PTR(o + 0x42b7));
        PS2_MMI_PEXTUW_Z_W2_NV(y, q);
        go_1ee288(a0, y < x, a1);
    }
}
