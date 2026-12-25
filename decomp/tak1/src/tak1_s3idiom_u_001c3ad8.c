#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_g_0040b014;
extern s32 av1_g_003e3450[];
extern s32 av1_g_0040d028[][3];
extern void av1_fn_0011dc30(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern void av1_fn_0011de60(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0);

void func_001C3AD8(u8 *a0, s32 a1) {
    av1_fn_0011de60(*(u8 **)(a0 + 0x380), *(s32 *)(*(u8 **)(a0 + 0x380) + 0x417c), av1_g_0040d028[a1][1], av1_g_0040d028[a1][2], av1_g_003e3450[a1]);
    av1_fn_0011dc30(*(u8 **)(a0 + 0x380), *(s32 *)(*(u8 **)(a0 + 0x380) + 0x417c), av1_g_0040b014, *(s32 *)(a0 + 0x60), 1);
    *(f32 *)(a0 + 0x10) = 5.0f;
    *(s32 *)(a0 + 0x338) = a1;
    *(f32 *)(a0 + 0x340) = 10.0f;
}
