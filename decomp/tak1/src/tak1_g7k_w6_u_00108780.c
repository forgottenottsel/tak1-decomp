#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 func_0010b390(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 func_0010b550(u8 *a0);
extern u8 *func_0010b658(u8 *a0, s32 a1);
extern void func_00298bb0(s32 a0, s32 a1, s32 a2);
extern void func_00331bd8(u8 *a0, u8 *a1);

extern s32 g_00420b04;
extern s32 g_0042c820[];
extern s32 g_0042c824[];

static inline ps2_u128 splat_u32(u32 x) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, x, x);
    PS2_MMI_PEXTLW_NV(v, x, v);
    return v;
}

s32 func_00108780(u8 *a0) {
    u8 *p;
    if (func_0010b390(a0, 0xd, -1, -1) == 0) {
        return 0;
    }
    *(u8 **)(a0 + 0x28) = func_0010b658(a0, 0);
    if (*(u8 **)(a0 + 0x28) == 0) {
        return 0;
    }
    if (g_00420b04 != 0) {
        func_00298bb0(g_00420b04, *(s32 *)(*(u8 **)(a0 + 0x28) + 0xa4), 1);
    }
    if (func_0010b390(a0, 0x21, -1, -1) == 0) {
        return 0;
    }
    if (*(s32 *)(a0 + 0x154) == 1) {
        *(u32 *)(a0 + 0xe4) |= 4;
    }
    p = *(u8 **)(a0 + 0x28);
    *(ps2_u128 *)(a0 + 0x50) = *(ps2_u128 *)(p + 0x40);
    if ((*(s32 *)p & g_0042c824[0]) == g_0042c820[0]) {
        *(ps2_u128 *)(a0 + 0x60) = *(ps2_u128 *)(p + 0x2c0);
        *(ps2_u128 *)(a0 + 0x70) = *(ps2_u128 *)(p + 0x2f0);
    } else {
        func_00331bd8(p + 0x50, a0 + 0x60);
        *(ps2_u128 *)(a0 + 0x70) = splat_u32(0x3f800000U);
    }
    return func_0010b550(a0);
}
