#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002be8c8(s32, s32);
extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);
extern u8 av1_g_003fce38[];
extern u8 av1_g_700023c0[];
extern void av1_fn_001be1d8(s32, void *, s32, s32);
static __inline__ s32 iszero_(s32 b) {
    s32 o;
    s32 vt;
    s32 r;
    f32 eps;
    f32 l;
    ps2_u128 v;
    o = b + 0x21c;
    vt = *(s32 *)PS2_PTR(b + 0x230);
    v = PS2_CALLFN(ps2_u128, (s32), *(s32 *)PS2_PTR(vt + 0x1c))(o + *(s16 *)PS2_PTR(vt + 0x18));
    PS2_VU0_QMTC2(vf1, v);
    eps = 0.001f;
    PS2_VU0_V3(mul, xyzw, vf2, vf1, vf1);
    r = 1;
    PS2_VU0_VBC(max, w, xyzw, vf1, vf0, vf0);
    PS2_VU0_ABC(add, y, x, vf2, vf2);
    PS2_VU0_VBC(madd, z, x, vf1, vf1, vf2);
    PS2_VU0_QMFC2(l, vf1);
    if (!(__builtin_fabsf(l) < eps)) r = 0;
    return r;
}
void func_001E4570(s32 *a0) {
    s16 st;
    st = (s16)av1_fn_002be8c8(*(s32 *)PS2_PTR(a0[0] + 0xa4), 0);
    if (*(volatile u8 *)PS2_PTR(a0[0x9c / 4] + 0xfec) != 0 && (u8)iszero_(a0[0]) != 0) {
        av1_fn_001c19a0(a0[0], 0x3200, 0, 1, 0, 1);
    } else if (*(u8 *)PS2_PTR(a0[0x9c / 4] + 0xfec) != 0) {
        switch (st) {
        case 0x101:
            av1_fn_001c19a0(a0[0], 0x3200, 0, 1, 0, 1);
            break;
        case 0x700:
            *(ps2_u128 *)PS2_PTR(a0[0] + 0x80) = *(ps2_u128 *)av1_g_700023c0;
            av1_fn_001c19a0(a0[0], 0x3200, 0, 1, 0, 1);
            break;
        }
    } else {
        switch (st) {
        case 0x101: case 0x102: case 0x103: case 0x104: case 0x105:
        case 0x300:
        case 0x700:
            av1_fn_001c19a0(a0[0], 0x3300, 0, 1, 0, 1);
            break;
        }
    }
    av1_fn_001be1d8(a0[0], av1_g_003fce38, 1, 0);
}
