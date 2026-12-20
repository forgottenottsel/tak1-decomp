#include "ps2_types.h"

extern s32 av1_s9w15s4_fn_002a2768(s32 a0, s32 *a1, s32 *a2);
extern s32 av1_s9w15s4_fn_002a86f0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
extern u32 av1_s9w15s4_fn_002c6f40(u32 adler, const u8 *buf, u32 len);
extern void av1_s9w15s4_fn_00380c84(void *dst, const u8 *src, u32 len);

s32 av1_s9w15s4_002a8638(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u16 a7, s32 a8) {
    s32 sp10;
    s32 sp14;

    if (av1_s9w15s4_fn_002a2768(a0, &sp10, &sp14) == 0) {
        return 0;
    }
    return av1_s9w15s4_fn_002a86f0(sp10, sp14, a1, a2, a3, a4, a5, a6, a7, a8);
}
u32 av1_s9w15s4_002c7ca0(u8 *a0, void *a1, u32 a2) {
    u32 avail = *(u32 *)(a0 + 0x4);
    u32 len = avail;

    if (a2 < avail) {
        len = a2;
    }
    if (len == 0) {
        return 0;
    }
    *(u32 *)(a0 + 0x4) = avail - len;
    if (*(s32 *)(*(u8 **)(a0 + 0x1c) + 0x18) == 0) {
        *(u32 *)(a0 + 0x30) = av1_s9w15s4_fn_002c6f40(*(u32 *)(a0 + 0x30), *(const u8 **)(a0 + 0x0), len);
    }
    av1_s9w15s4_fn_00380c84(a1, *(const u8 **)(a0 + 0x0), len);
    *(const u8 **)(a0 + 0x0) += len;
    *(u32 *)(a0 + 0x8) += len;
    return len;
}
