#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042c980[];
extern f32 av1_g_0042b860;
extern s32 av1_fn_001bfbb0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, f32 f12, f32 f13);
extern void av1_fn_001f9898(s32 a0, s32 a1);

static __inline__ f32 d2r_1ffaf0(f32 a) { return av1_g_0042b860 * a; }

void func_001FFAF0(s32 a0) {
    s32 g = *(s32 *)PS2_PTR(a0);
    s32 p;
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(g + 0x3e48) + 0x318) != 0) return;
    if (av1_fn_001bfbb0(g, PS2_ADDR(av1_g_0042c980), -1, g + 0x4490, 0, 1.5f, d2r_1ffaf0(90.0f)) == 0) return;
    p = *(s32 *)PS2_PTR(a0);
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(p + 0x4490) + 0x65c) + 8) & 1) {
        av1_fn_001f9898(p + 0x3bd0, 9);
    }
}
