#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[];
extern s32 av1_gp_00421f38;
extern void av1_fn_00136e80(s32 a0, u32 a1);

static __inline__ void approach_1ca088(f32 *p, f32 dt) {
    if (*p > 0.0f) {
        *p -= dt;
        if (*p < 0.0f) *p = 0.0f;
    } else if (*p < 0.0f) {
        *p += dt;
        if (*p > 0.0f) *p = 0.0f;
    }
}

void func_001CA088(s32 a0) {
    s32 o;
    if (*(f32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x4334) > 0.0f) {
        approach_1ca088((f32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x4334), av1_g_0043f9bc[0]);
        o = *(s32 *)PS2_PTR(a0);
        if (*(f32 *)PS2_PTR(o + 0x4334) == 0.0f) {
            s32 vt = *(s32 *)PS2_PTR(o + 0x30);
            PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x64))(o + *(s16 *)PS2_PTR(vt + 0x60), 0);
            av1_fn_00136e80(av1_gp_00421f38, 1);
        }
    }
}
