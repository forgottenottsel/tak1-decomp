#include "ps2_types.h"

extern s32 av1_g_0042ccb4;
extern s32 av1_g_0042ccb8;
extern s32 av1_g_0042ccc8;
extern u8 **av1_g_0042ccb0;

void func_00275C50(s32 a0) {
    s32 y;
    s32 x;
    av1_g_0042ccc8 = a0;
    for (y = 0; y < av1_g_0042ccb4 + 1; y++) {
        for (x = 0; x < av1_g_0042ccb8 + 1; x++) {
            u8 *p = *av1_g_0042ccb0;
            *(s32 *)(*(u8 **)(p + 0x28) + (*(s32 *)(p + 0x2c) * (x + (av1_g_0042ccb8 * y + y)) + *(s32 *)(p + 0x54))) = a0;
        }
    }
}
