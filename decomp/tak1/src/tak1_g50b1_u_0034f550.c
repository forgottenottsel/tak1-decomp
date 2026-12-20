#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_0042bb2c;
extern f32 av1_gp_0042bb34;
extern s32 av1_fn_0034f6f8(s32 self);
extern s32 av1_fn_00355f48(s32 p0, s32 a1);
extern s32 av1_gp_0042b9c0;
extern void av1_fn_003587b8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00356130(s32 *a0, s32 *a1, f32 f12, f32 f13);

void av1_g50_0034f550(s32 a0, s32 a1) {
    s32 l;
    s32 r;
    s32 p;
    s32 len;
    u8 flag;
    if (*(u8 *)PS2_PTR(a0) != 0) {
        av1_fn_0034f6f8(a0);
    }
    flag = 0;
    if (a1 != 0 || (u8)av1_fn_00355f48(*(s32 *)PS2_PTR(a0 + 0x18) + 8, av1_gp_0042b9c0) != 0) {
        flag = 1;
    }
    *(u8 *)PS2_PTR(a0 + 1) = flag;
    av1_fn_00356130(&l, &r,
                    *(f32 *)PS2_PTR(a0 + 4) * av1_gp_0042bb2c,
                    *(f32 *)PS2_PTR(a0 + 8) * av1_gp_0042bb34);
    p = *(s32 *)PS2_PTR(a0 + 0x18);
    len = (*(s32 *)PS2_PTR(a0 + 0x10) << 12) / 48000;
    PS2_MMI_PMAXW_NV(len, len, 0);
    PS2_MMI_PMINW_NV(len, len, 0x3fff);
    av1_fn_003587b8(*(s32 *)PS2_PTR(p + 0), *(s32 *)PS2_PTR(p + 4),
                    *(s32 *)PS2_PTR(a0 + 0x20), l, r, len);
}
