#include "ps2_types.h"

extern s32 av1_s9w15s2_fn_001404b0(u8 *a0);
extern s32 av1_s9w15s2_fn_0020d3f0(void *a0, s32 a1);
extern void av1_s9w15s2_fn_001404b8(u8 *a0);
extern void av1_s9w15s2_fn_0020d410(u8 *p, u8 v);

void * av1_s9w15s2_00140360(u8 *a0) {
    s32 i;

    av1_s9w15s2_fn_0020d410(a0, 0);
    i = 0;
    do {
        av1_s9w15s2_fn_0020d3f0(a0, i);
        i++;
    } while (i < 3);
    *(s32 *)(a0 + 0x44) = 0;
    *(s32 *)(a0 + 0x20) = 0;
    *(u32 *)(a0 + 0x4) = 0xffffffffU;
    *(s32 *)(a0 + 0x18) = 0;
    *(s32 *)(a0 + 0x24) = 0;
    *(s32 *)(a0 + 0x28) = 0;
    *(s32 *)(a0 + 0x10) = 0;
    *(u8 *)(a0 + 0x48) = 0;
    *(u8 *)(a0 + 0x49) = 0;
    *(s32 *)(a0 + 0x14) = 0;
    *(s32 *)(a0 + 0x8) = av1_s9w15s2_fn_001404b0(a0);
    *(u32 *)(a0 + 0x40) = 0xffffffffU;
    *(s32 *)(a0 + 0x34) = 0;
    *(u8 *)(a0 + 0x4a) = 1;
    av1_s9w15s2_fn_001404b8(a0);
    return a0;
}
