#include "ps2_types.h"

extern u8 av1_g_00434930[];
extern void av1_fn_00141998(u8 *a0);

void func_00140E18(u8 *a0) {
    u8 *g = av1_g_00434930;
    s32 saved = *(s32 *)(g + 0x4);
    *(s32 *)(g + 0x4) = 99;
    *(u8 *)(a0 + 0x48) = 0;
    *(u8 *)(a0 + 0x49) = 1;
    *(s32 *)(a0 + 0x14) = 2;
    av1_fn_00141998(a0);
    *(u8 *)(a0 + 0x49) = 0;
    *(s32 *)(g + 0x4) = saved;
}
