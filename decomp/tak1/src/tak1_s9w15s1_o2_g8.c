#include "ps2_types.h"

extern char av1_s9w15s1_g_0042b9d0[];
extern s32 av1_s9w15s1_fn_00381740(const char *a, const char *b, u32 n);
extern s32 av1_s9w15s1_gp_0042b9b4;
extern s32 av1_s9w15s1_gp_0042b9b8;
extern s32 av1_s9w15s1_gp_0042b9bc;
extern void av1_s9w15s1_fn_00355f58(u8 *a0, s32 a1, s32 a2);

void av1_s9w15s1_0034c0e8(u8 *a0, u8 *a1) {
    if (av1_s9w15s1_fn_00381740((const char *)a1, av1_s9w15s1_g_0042b9d0, 4) == 0) {
        u32 v = *(u32 *)(a1 + 0x10);
        *(u32 *)(a0 + 4) = (v << 0x18) | ((v & 0xff00) << 8) | ((v >> 8) & 0xff00) | (v >> 0x18);
    } else {
        *(u32 *)(a0 + 4) = *(u32 *)(a1 + 0x10);
    }
    av1_s9w15s1_fn_00355f58(a0, av1_s9w15s1_gp_0042b9b8, 0);
    av1_s9w15s1_fn_00355f58(a0, av1_s9w15s1_gp_0042b9b4, 1);
    av1_s9w15s1_fn_00355f58(a0, av1_s9w15s1_gp_0042b9bc, 1);
}
