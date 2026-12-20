#include "ps2_types.h"

extern s32 av1_s9w9s2_fn_0035a000(u8 *a0);
extern s32 av1_s9w9s2_fn_0035b9a8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 av1_s9w9s2_fn_00361738(s32 arg0);
extern u32 av1_s9w9s2_fn_0035a040(u8 *a0);
extern void av1_s9w9s2_fn_0021d2b8(u8 *a0);
extern void av1_s9w9s2_fn_0035a078(u8 *a0, u32 a1);

s32 av1_s9w9s2_00358180(register u8 *a0, s32 a1) {
    s32 sp4;

    sp4 = av1_s9w9s2_fn_00361738(a1);
    if (sp4 < 0) {
        return 0;
    }
    if (*(s32 *)(a0 + 0x60) < ++(*(s32 *)(a0 + 0x5C))) {
        *(s32 *)(a0 + 0x60) = *(s32 *)(a0 + 0x5C);
    }
    return sp4;
}
u8 av1_s9w9s2_003587b8(register s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    (void)a0;
    if (a2 == 0xFFFF) {
        return 0;
    }
    return (u8)((~(u32)av1_s9w9s2_fn_0035b9a8(a1, a2, a3, a4, a5, 0, 0)) >> 31);
}
void av1_s9w9s2_00359e58(register u8 *a0, register u32 a1) {
    if (*(u8 *)(a0 + 8) != 0) {
        while (!av1_s9w9s2_fn_0035a000(a0)) {
            av1_s9w9s2_fn_0035a078(a0, av1_s9w9s2_fn_0035a040(a0));
        }
    }
    if (a1 & 1) {
        av1_s9w9s2_fn_0021d2b8(a0);
        return;
    }
}
