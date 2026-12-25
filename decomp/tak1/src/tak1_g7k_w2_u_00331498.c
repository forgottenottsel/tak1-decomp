#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00331418(s32 a0, const char *a1);
extern s32 av1_fn_00331358(s32 a0, s32 a1);
extern u8 av1_g_0042b820[];
extern u8 av1_g_0042b828[];
extern u8 av1_g_0042b830[];

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

void func_00331498(s32 a0, s32 a1, ps2_u128 *a2) {
    s32 s0 = av1_fn_00331358(a0, a1);
    *a2 = pk(
        av1_fn_00331418(s0, (const char *)av1_g_0042b820),
        av1_fn_00331418(s0, (const char *)av1_g_0042b828),
        av1_fn_00331418(s0, (const char *)av1_g_0042b830));
}
