#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002b7f70(f32, s32);
extern s32 av1_fn_0010b550(s32);
extern s32 av1_fn_0010c970(s32, s32);
extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_00226b80(s32, s32);
extern s32 av1_fn_002b54a0(s32, s32);
extern s32 av1_fn_002b5690(s32, s32);
extern s32 av1_fn_002df748(s32);
extern s32 av1_fn_00340318(s32, f32, f32);
extern s32 av1_fn_0036fce8(s32);
extern s32 av1_fn_0036fe48(s32, s32, s32, s32);
extern u8 av1_g_00414358[];
extern u8 av1_g_00420b60[];
extern u8 av1_g_00426238[];
extern u8 av1_g_00433e20[];
extern void av1_fn_001a76f8(s32);
extern void av1_fn_0021d2b8(void);
extern void av1_fn_0021d348(s32);
extern void av1_fn_002881e0(s32, s32, s32);
extern void av1_fn_00288480(s32);

void func_001D22A8(s32 a0) {
    s32 k;
    s32 *st = (s32 *)PS2_PTR(a0 + 4176);
    k = 2;
    if (*st == k) {
        *st = 3;
        st[1] = 0;
        av1_fn_00288480(a0 + 3952);
        av1_fn_001c19a0(*(s32 *)PS2_PTR(a0), 8201, 0, 0, 0, 1);
    }
    av1_fn_00288480(a0 + 3936);
    av1_fn_00288480(a0 + 3940);
    av1_fn_00288480(a0 + 3944);
    av1_fn_002881e0(PS2_ADDR(av1_g_00426238), *(s32 *)PS2_PTR(a0), 0);
    k = *(s32 *)PS2_PTR(a0);
    av1_fn_001a76f8(av1_fn_00226b80(*(s32 *)PS2_PTR(k + 15932) + 116, 11));
}
void func_00206618(s32 a0, ps2_u128 *a1, ps2_u128 *a2, f32 f12) {
    ps2_u128 q;
    if (a1 == 0) {
        *(ps2_u128 *)PS2_PTR(a0 + 416) = PS2_U128_ZERO;
        *(s8 *)PS2_PTR(a0 + 404) = 0;
    } else {
        *(s8 *)PS2_PTR(a0 + 404) = 1;
        *(ps2_u128 *)PS2_PTR(a0 + 416) = *a1;
    }
    q = *a2;
    *(f32 *)PS2_PTR(a0 + 448) = f12;
    *(ps2_u128 *)PS2_PTR(a0 + 432) = q;
}
