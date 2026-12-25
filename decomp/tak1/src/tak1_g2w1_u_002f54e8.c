#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_00413f88[];
typedef struct { s32 vtbl; s32 f04; u32 f08; s32 f0c; s32 f10; s32 f14; u8 f18; s32 arr[64]; } S;
S *func_002F54E8(S *a0) {
    s32 i = 0;
    a0->vtbl = PS2_ADDR(av1_g_00413f88);
    a0->f08 = 0xffffffffU;
    a0->f10 = -1;
    a0->f14 = -64;
    a0->f18 = 1;
    a0->f04 = 0;
    while (i < 64) { a0->arr[i] = -1; i++; }
    return a0;
}
