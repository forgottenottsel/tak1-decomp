#include "ps2_types.h"

extern s32 av1_fn_00389c48(s32 arg0, s32 arg1, void *arg2);
extern u8 av1_g_003823d8[];

void func_00381F18(u8 *a0) {
    s32 buf[28];

    if ((*(u16 *)(a0 + 0xc) & 2) != 0) {
        *(s32 *)(a0 + 0x14) = 1;
        *(u8 **)(a0 + 0x10) = a0 + 0x43;
        *(u8 **)a0 = a0 + 0x43;
        return;
    }
    if (*(s16 *)(a0 + 0xe) >= 0 && av1_fn_00389c48(*(s32 *)(a0 + 0x54), *(s16 *)(a0 + 0xe), buf) >= 0) {
        if ((buf[1] & 0xf000) == 0x8000 && *(u8 **)(a0 + 0x28) == av1_g_003823d8) {
            *(s32 *)(a0 + 0x4c) = 0x400;
            *(u16 *)(a0 + 0xc) |= 0x400;
        } else {
            *(u16 *)(a0 + 0xc) |= 0x800;
        }
    } else {
        *(u16 *)(a0 + 0xc) |= 0x800;
    }
    *(u8 **)(a0 + 0x10) = a0 + 0x43;
    *(s32 *)(a0 + 0x14) = 1;
    *(u16 *)(a0 + 0xc) |= 2;
    *(u8 **)a0 = a0 + 0x43;
}
