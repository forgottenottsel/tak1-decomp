#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00380bf0(s32 s1, s32 s2, u32 n);
extern u8 av1_g_0042a0c8[];
extern s32 av1_fn_002878b0(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_002c71d0(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_gp_0042cde8;
extern void av1_fn_002c7168(s32 a0);

s32 func_002C72C8(s32 a0, s32 a1) {
    s32 body = a0 + 0x14;
    s32 n;
    if (av1_fn_00380bf0(a0, PS2_ADDR(av1_g_0042a0c8), 4) != 0) return 0;
    if (av1_fn_002878b0(body, *(s32 *)PS2_PTR(a0 + 8), 0) != *(s32 *)PS2_PTR(a0 + 0x10)) return 0;
    n = av1_fn_002c71d0(body, a1, *(s32 *)PS2_PTR(a0 + 8), *(s32 *)PS2_PTR(a0 + 4));
    if (n == *(s32 *)PS2_PTR(a0 + 4)) {
        if (++av1_gp_0042cde8 != 0) av1_gp_0042cde8++;
        if (av1_fn_002878b0(a1, n, 0) == *(s32 *)PS2_PTR(a0 + 0xc)) return a1;
    }
    av1_fn_002c7168(a1);
    return 0;
}
