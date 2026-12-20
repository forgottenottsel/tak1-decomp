#include "ps2_types.h"

extern u8 av1_s9w12s2_g_0041e0d8[];
extern u8 av1_s9w12s2_g_0041e100[];

struct av1_s9w12s2_bf {
    __extension__ u64 b0_14 : 15;
    __extension__ u64 b15 : 1;
    __extension__ u64 b16_31 : 16;
    __extension__ u64 b32_45 : 14;
    __extension__ u64 b46 : 1;
    __extension__ u64 b47_57 : 11;
    __extension__ u64 b58_59 : 2;
    __extension__ u64 b60_63 : 4;
    s32 f8;
    s32 fc;
};

void *av1_s9w12s2_0037a808(void *a0) {
    struct av1_s9w12s2_bf *p10;
    struct av1_s9w12s2_bf *p30;
    struct av1_s9w12s2_bf *p40;

    *(u8 **)((u8 *)a0 + 0x20) = av1_s9w12s2_g_0041e100;
    p10 = (struct av1_s9w12s2_bf *)((u8 *)a0 + 0x10);
    p10->b0_14 = 0;
    p10->b15 = 0;
    p10->b15 = 1;
    p10->b46 = 0;
    p10->b47_57 = 0;
    p10->b58_59 = 0;
    p10->b60_63 = 3;
    p10->f8 = 0x512;
    p10->fc = 0;

    *(u8 **)((u8 *)a0 + 0x20) = av1_s9w12s2_g_0041e0d8;
    *(s32 *)((u8 *)a0 + 0x0) = 3;

    p30 = (struct av1_s9w12s2_bf *)((u8 *)a0 + 0x30);
    p30->b0_14 = 0;
    p30->b15 = 0;
    p30->b15 = 1;
    p30->b46 = 0;
    p30->b47_57 = 0;
    p30->b58_59 = 0;
    p30->b60_63 = 3;
    p30->f8 = 0x512;
    p30->fc = 0;

    p40 = (struct av1_s9w12s2_bf *)((u8 *)a0 + 0x40);
    p40->b0_14 = 0;
    p40->b15 = 0;
    p40->b15 = 1;
    p40->b46 = 0;
    p40->b47_57 = 0;
    p40->b58_59 = 0;
    p40->b60_63 = 1;
    p40->f8 = 5;
    p40->fc = 0;

    *(s32 *)((u8 *)a0 + 0x50) = 0;
    *(s32 *)((u8 *)a0 + 0x54) = 0;
    *(s32 *)((u8 *)a0 + 0x58) = 0;
    return a0;
}
