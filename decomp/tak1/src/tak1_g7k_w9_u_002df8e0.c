#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002dfa00(u8 *a0, s32 a1, s32 a2, u8 *a3);

s32 func_002DF8E0(u8 *a0, u8 *a1, s32 a2) {
    s32 v;
    s32 i;
    u8 buf[16];
    u8 *vt;
    f32 z = 0.0f;

    if ((a1[1] & 0x20U) != 0) {
        v = 0;
    } else if ((*(u16 *)(a1 + 2) & 4U) == 0) {
        v = *(s32 *)(a1 + 0x78);
    } else {
        s32 *p = *(s32 **)(a1 + 0x78);
        if (z < *(f32 *)(p + 2)) {
            v = p[0];
        } else if (z < *(f32 *)(p + 3)) {
            v = p[1];
        } else {
            v = p[2];
        }
    }

    *(f32 *)(a0 + 0x14) = z;
    for (i = 1; i < *(s32 *)(a0 + 8); i++) {
        if (av1_fn_002dfa00(a0, i, v, buf) == 0) {
            return 0;
        }
    }
    {
        f32 s;
        PS2_FPU_SQRT_S(s, *(f32 *)(a0 + 0x14));
        *(f32 *)(a0 + 0x14) = s;
    }
    *(s32 *)(a0 + 0x10) = a2;
    vt = *(u8 **)(a0 + 0x40);
    (*(void (**)(u8 *))(vt + 0x3c))(a0 + *(s16 *)(vt + 0x38));
    return 1;
}
