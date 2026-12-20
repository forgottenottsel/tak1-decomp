#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c8a0;
extern void av1_fn_00324b80(s32 a0, s32 *a1);
extern u8 av1_g_003ff940[];
extern u8 av1_g_003ff960[];
extern u8 av1_g_003ffa08[];

s32 func_001545F8(s32 a0) {
    av1_fn_00324b80(a0, &av1_g_0042c8a0);
    *(s32 *)PS2_PTR(a0 + 0x218) = PS2_ADDR(av1_g_003ff940);
    *(s32 *)PS2_PTR(a0 + 0x1f0) = PS2_ADDR(av1_g_003ff960);
    *(s32 *)PS2_PTR(a0 + 0x30) = PS2_ADDR(av1_g_003ffa08);
    *(u8 *)PS2_PTR(a0 + 0x610) = 1;
    *(s32 *)PS2_PTR(a0 + 0x60c) = 0;
    *(s32 *)PS2_PTR(a0 + 0x5dc) = 0;
    return a0;
}
