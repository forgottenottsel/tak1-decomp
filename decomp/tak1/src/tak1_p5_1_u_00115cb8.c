#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0033b0f8(u8 *arg0, s32 arg1, f32 fparg0);
extern u32 av1_g_0042b988;
extern s32 av1_fn_0034df28(u32 a0, f32 f12);
extern void av1_fn_0034e128(u32 a0);
extern u32 av1_g_00421f38;

void func_00115CB8(u8 *a0) {
    u8 *obj;
    u8 *vt;

    av1_fn_0033b0f8(a0 + 0x3e570, 0, 0.2f);
    av1_fn_0034df28(av1_g_0042b988 + 0xc8, 0.0f);
    av1_fn_0034e128(av1_g_0042b988 + 0xc8);
    obj = (u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(av1_g_00421f38) + 0x38d8));
    vt = (u8 *)PS2_PTR(*(u32 *)(obj + 0x1a0));
    PS2_CALLFN(void, (u8 *), *(u32 *)(vt + 0x3a4))(obj + *(s16 *)(vt + 0x3a0));
}
