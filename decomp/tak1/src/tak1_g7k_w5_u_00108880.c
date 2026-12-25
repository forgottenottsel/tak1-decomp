#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b390(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_0010b550(u8 *a0);
extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern u8 av1_g_00420b10[];
extern u8 av1_g_004338c0[];
extern void av1_fn_00333308(u8 *a0, u8 *a1);

s32 func_00108880(u8 *a0) {
    u8 *p;
    f32 x, y, z;
    ps2_u128 q;

    if (!av1_fn_0010b390(a0, 0xd, -1, -1)) {
        return 0;
    }
    *(u8 **)(a0 + 0x2c) = (u8 *)0;
    if (av1_fn_00385298((const char *)(a0 + 0x15c), (const char *)av1_g_00420b10) == 0) {
        *(u8 **)(a0 + 0x2c) = av1_g_004338c0;
    }
    if (*(u8 **)(a0 + 0x2c) == (u8 *)0) {
        return 0;
    }
    if (!av1_fn_0010b390(a0, 0x21, -1, -1)) {
        return 0;
    }
    if (*(s32 *)(a0 + 0x154) == 1) {
        *(u32 *)(a0 + 0xe4) |= 4;
    }
    p = *(u8 **)(a0 + 0x2c) + 0x10;
    x = *(f32 *)(p + 0x30);
    y = *(f32 *)(p + 0x34);
    z = *(f32 *)(p + 0x38);
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    PS2_SQ(a0 + 0x50, q);
    av1_fn_00333308(p, a0 + 0x60);
    {
        s32 one = 0x3f800000;
        ps2_u128 qo;
        PS2_MMI_PEXTLW_NV(qo, one, one);
        PS2_MMI_PEXTLW_NV(qo, one, qo);
        PS2_SQ(a0 + 0x70, qo);
    }
    return av1_fn_0010b550(a0);
}
