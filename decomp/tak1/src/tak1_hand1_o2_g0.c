#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002b7f70(f32, s32);
extern s32 av1_fn_002b54a0(s32, s32);
extern s32 av1_fn_002b5690(s32, s32);
extern s32 av1_fn_00340318(s32, f32, f32);
extern u8 av1_g_00414358[];
extern u8 av1_g_00433e20[];
extern void av1_fn_0021d2b8(void);

s32 func_001AA120(s32 a0, s32 *a1, s32 *a2) {
    *a2 = *a1 - 1;
    if (*a2 < 0) {
        *a2 = 39;
    }
    if (*a1 == *(s32 *)PS2_PTR(a0 + 448) || av1_g_00433e20[*a2 * 48] == 0) {
        *a2 = -1;
        return PS2_ADDR(&av1_g_00433e20[*a1 * 48 + 16]);
    }
    return PS2_ADDR(&av1_g_00433e20[*a2 * 48 + 16]);
}
void func_002B53F0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    s32 v;
    *(s32 *)PS2_PTR(a0 + 12) = a2;
    if (t0 != 0) {
        *(s32 *)PS2_PTR(a0 + 24) = a0 + 32;
        *(ps2_u128 *)PS2_PTR(a0 + 32) = *(ps2_u128 *)PS2_PTR(a3);
    } else {
        *(s32 *)PS2_PTR(a0 + 24) = a3;
    }
    *(f32 *)PS2_PTR(a0 + 48) = av1_fn_002b7f70(*(f32 *)PS2_PTR(a1 + 4), *(u8 *)PS2_PTR(a1 + 8));
    *(f32 *)PS2_PTR(a0 + 52) = *(f32 *)PS2_PTR(a1 + 12) * *(f32 *)PS2_PTR(a1 + 12);
    v = (*(u16 *)PS2_PTR(a1 + 2) & 7) | 0x18;
    *(s32 *)PS2_PTR(a0 + 8) = v;
    switch (v & 7) {
    case 0:
        av1_fn_002b54a0(a0, a1);
        break;
    case 1:
        av1_fn_002b5690(a0, a1);
        break;
    }
}
void func_002DF3E8(s32 *a0, s32 a1) {
    a0[6] = PS2_ADDR(av1_g_00414358);
    if (a0[1] != 0) {
        ((s32 *)PS2_PTR(a0[1]))[2] = a0[2];
    } else {
        ((s32 *)PS2_PTR(a0[0]))[42] = a0[2];
    }
    if (a0[2] != 0) {
        ((s32 *)PS2_PTR(a0[2]))[1] = a0[1];
    }
    if (a0[4] != 0) {
        ((s32 *)PS2_PTR(a0[4]))[5] = a0[5];
    } else {
        ((s32 *)PS2_PTR(a0[3]))[0] = a0[5];
    }
    if (a0[5] != 0) {
        ((s32 *)PS2_PTR(a0[5]))[4] = a0[4];
    }
    if (a1 & 1) {
        av1_fn_0021d2b8();
    }
}
void func_0033C580(s32 a0, s32 a1, f32 f12, f32 f13) {
    s32 vt = *(s32 *)PS2_PTR(a0 + 416);
    s32 r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 1172))(a0 + *(s16 *)PS2_PTR(vt + 1168), a1);
    if (r != 0) {
        av1_fn_00340318(r + 544, f12, f13);
    }
}
