#include "ps2_types.h"

extern s32 av1_s9w13s4_fn_0021d208(s32 a0);

static __inline__ void init_sub(void *sub, s32 n) {
    *(s32 *)sub = av1_s9w13s4_fn_0021d208(n * 4);
    *(s32 *)((u8 *)sub + 0xc) = n;
    *(s32 *)((u8 *)sub + 0x8) = n;
    *((u8 *)sub + 0x11) = 0;
    *(s32 *)((u8 *)sub + 0x4) = 0;
    *((u8 *)sub + 0x10) = 0;
}

void * av1_s9w13s4_0028f798(void *a0) {
    init_sub((u8 *)a0 + 0x18, 0x20);
    *(s32 *)((u8 *)a0 + 0x4) = 0;
    *(s32 *)((u8 *)a0 + 0xc) = 0;
    *(s32 *)((u8 *)a0 + 0x10) = 0;
    *(s32 *)((u8 *)a0 + 0x8) = 0;
    *(s32 *)((u8 *)a0 + 0x0) = 0;
    *((u8 *)a0 + 0x2c) = 0;
    *(s32 *)((u8 *)a0 + 0x14) = 0;
    *(s32 *)((u8 *)a0 + 0x30) = 0;
    *((u8 *)a0 + 0x34) = 0;
    return a0;
}
