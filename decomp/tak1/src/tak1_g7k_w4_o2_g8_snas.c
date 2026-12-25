#include "ps2_types.h"

extern u32 av1_g_0042ad48;
extern u32 av1_g_0042ad4c;
extern u32 av1_g_0042c800;
extern u32 av1_g_0042c804;
extern u32 av1_g_0042c980;
extern u32 av1_g_0042c984;
extern u32 av1_gp_0042c6f0;
extern u8 *av1_fn_00234b70(u8 *a0, u8 *a1, u8 *a2);
extern u8 *av1_gp_0042861c;

s32 func_001BDA80(u8 *a0, u8 *a1, u8 **a2, s32 a3, f32 *t0) {
    *t0 = -1.0f;
    if ((*(u32 *)a1 & av1_g_0042c804) == av1_g_0042c800) {
        u8 *vt = *(u8 **)(a1 + 0x30);
        u32 flags = (*(u32 (**)(u8 *, u8 *))(vt + 0xec))(a1 + *(s16 *)(vt + 0xe8), a0);
        if ((flags & av1_g_0042ad48) != 0) {
            return 0;
        }
        if ((*(u32 *)a1 & av1_g_0042c984) == av1_g_0042c980 ||
            (*(u32 *)(a1 + 0x10) & av1_gp_0042c6f0) != 0) {
            return 0;
        }
        if ((flags & av1_g_0042ad4c) != 0) {
            return 1;
        }
        if (a3 != 0) {
            u8 *p = av1_gp_0042861c + 4;
            u8 *sub = *(u8 **)(p + 0x2c);
            *(u32 *)(p + 0x0c) = *(u32 *)(sub + 0x0c);
            *(u32 *)(p + 0x10) = *(u32 *)(sub + 0x10);
            *(u32 *)(p + 0x14) = *(u32 *)(p + 0x08);
            *a2 = av1_fn_00234b70(a0, a1, p);
            if (*a2 == (u8 *)0) {
                return 0;
            }
        } else if (a0 == *(u8 **)(*a2 + 0x20)) {
            *t0 = 0.0f;
        }
    }
    return 1;
}
