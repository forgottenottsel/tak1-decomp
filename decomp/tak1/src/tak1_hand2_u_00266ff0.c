#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32);
extern s32 av1_fn_0021d208(s32);
extern u8 av1_g_004102c0[];

static __inline__ void vec_ctor_266ff0(s32 self, s32 n, s32 flag) {
    s32 o = av1_fn_0021d158(20);
    *(s32 *)PS2_PTR(o + 0) = av1_fn_0021d208(n * 4);
    *(s32 *)PS2_PTR(self) = o;
    *(s32 *)PS2_PTR(o + 8) = n;
    *(s32 *)PS2_PTR(o + 4) = 0;
    *(u8 *)PS2_PTR(o + 16) = 0;
    *(u8 *)PS2_PTR(o + 17) = 0;
    *(s32 *)PS2_PTR(o + 12) = n;
    *(s32 *)PS2_PTR(self + 4) = flag;
    *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(self) + 17) = flag;
}

s32 func_00266FF0(s32 a0) {
    *(s32 *)PS2_PTR(a0 + 0) = PS2_ADDR(av1_g_004102c0);
    vec_ctor_266ff0(a0 + 4, 8, 1);
    return a0;
}
