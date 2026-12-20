#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002174f0(const char *fmt, ...);
extern u8 av1_g_004136f8[];
extern s32 av1_fn_00350058(s32 a0, s32 a1, ps2_u128 a2);
extern void av1_fn_003508a0(s32 a0, s32 a1);
extern void av1_fn_003504a8(s32 a0, s32 a1);

void func_002DEA20(s32 self, s32 name, ps2_u128 *v) {
    s32 o = *(s32 *)PS2_PTR(self + 4);
    s32 vt = *(s32 *)PS2_PTR(o + 0x3c);
    s32 r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 0x14))(o + *(s16 *)PS2_PTR(vt + 0x10), name);
    if (r == 0) {
        av1_fn_002174f0((const char *)av1_g_004136f8, name);
    }
    av1_fn_00350058(*(s32 *)PS2_PTR(self + 4), r, *v);
    av1_fn_003508a0(*(s32 *)PS2_PTR(self + 4), r);
    av1_fn_003504a8(*(s32 *)PS2_PTR(self + 4), r);
}
