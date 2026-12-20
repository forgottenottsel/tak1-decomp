#include "ps2_types.h"

struct av1_s9w9s2_00217308_ctx {
    s32 f0;
    s32 f4;
};

void av1_s9w9s2_00217308(struct av1_s9w9s2_00217308_ctx *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 x;
    s32 y = a2;

    x = a4 + a3;
    x &= -0x10;
    x -= 0x10;
    a0->f0 = y + x;
    a0->f4 = (s32)((u32)a0->f0 + 0xFFFFFD70U);
    *(s32 *)((u8 *)(size_t)a0->f4 + 0x10) = a0->f0;
    *(s32 *)(size_t)a0->f4 = a1;
}
