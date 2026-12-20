#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028d648(u16 a0, u8 *a1, s32 a2);
extern s32 av1_fn_00299cc0(u32 mask);
extern u8 av1_g_00429a40[];
extern s32 av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00299be8(s32 base, s32 node, s32 a2, s32 a3, u32 *mask);

s32 av1_mm1_002994a0(s32 a0, s32 a1) {
    s32 p;
    u32 mask;
    s32 ch;
    s32 mx;
    ch = *(u8 *)PS2_PTR(a1 + 0xc9);
    *(u8 *)PS2_PTR(a1 + 0xc9) = 0;
    mask = 0;
    if (ch == 0) {
        ch = 1;
    }
    p = av1_fn_0021ca78(0x18, 0x10, 0);
    *(u16 *)PS2_PTR(p + 0) = (u16)ch;
    *(s32 *)PS2_PTR(p + 4) = a1;
    *(s32 *)PS2_PTR(p + 0xc) = 0;
    *(s32 *)PS2_PTR(p + 0x10) = 0;
    *(s32 *)PS2_PTR(p + 8) = av1_fn_0028d648(0x101, av1_g_00429a40, 0);
    *(u8 *)PS2_PTR(p + 0x14) = 0;
    av1_fn_00299be8(a1, a1, 0, ch, &mask);
    PS2_MMI_PMAXW_NV(mx, 1, av1_fn_00299cc0(mask));
    *(u16 *)PS2_PTR(p + 2) = (u16)mx;
    *(s32 *)PS2_PTR(a0 + 0x2c) = p;
    return 1;
}
