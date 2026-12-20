#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_00428578[];
extern s32 av1_fn_00212798(f32 v);
extern s32 av1_fn_003821d0(s32 buf, const char *fmt, ...);

s32 func_0022D5A8(s32 self, s32 buf) {
    if (((*(s32 *)PS2_PTR(self) >> 1) & 1) != 0) {
        return 0;
    }
    if (*(u8 *)PS2_PTR(self + 0x48) != 0) {
        av1_fn_003821d0(buf, (const char *)av1_g_00428578,
                        av1_fn_00212798(PS2_CALLFN(f32, (s32, f32), *(s32 *)PS2_PTR(self + 0x54))(
                            *(s32 *)PS2_PTR(self + 0x4c), *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(self + 0x40)))));
    } else {
        av1_fn_003821d0(buf, (const char *)av1_g_00428578,
                        av1_fn_00212798(PS2_CALLFN(f32, (f32), *(s32 *)PS2_PTR(self + 0x54))(
                            *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(self + 0x40)))));
    }
    return buf;
}
