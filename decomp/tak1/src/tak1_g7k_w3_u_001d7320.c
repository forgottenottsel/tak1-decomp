#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001b9458(u8 *a0, u8 *a1);
extern void av1_fn_001be308(u8 *a0, s32 a1);
extern void av1_fn_001be468(u8 *a0, s32 a1);
extern void av1_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern s32 av1_fn_001c19a0(u8 *a0, u16 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_fn_001b94d0(u8 *a0);
extern s64 av1_fn_00122e28(s32 a0, s32 a1, s32 a2);
extern u8 av1_g_00426310[8];

struct Vtbl_1d7320 {
    u8 pad[8];
    s16 off_8;
    s16 pada;
    s32 fn_c;
};

void func_001D7320(u8 *a0) {
    u8 local;
    u8 *sub;
    struct Vtbl_1d7320 *vt;
    s32 r;

    av1_fn_001b9458(*(u8 **)a0, a0 + 8);
    av1_fn_001be308(*(u8 **)a0, 0);
    av1_fn_001be468(*(u8 **)a0, 0);
    av1_fn_001be1d8(*(u8 **)a0, av1_g_00426310, 1, 0);
    av1_fn_001c19a0(*(u8 **)a0, 0x1e00, 1, 1, 0, 1);
    local = 1;
    sub = *(u8 **)(*(u8 **)a0 + 0x414);
    vt = *(struct Vtbl_1d7320 **)(sub + 4);
    PS2_CALLFN(void, (u8 *, u8 *), vt->fn_c)(sub + vt->off_8, &local);
    r = av1_fn_001b94d0(*(u8 **)a0);
    *(f32 *)(a0 + 0x154) = (av1_fn_00122e28(r, 0, 0) != 0) ? *(f32 *)(a0 + 0xe0) : 0.0f;
}
