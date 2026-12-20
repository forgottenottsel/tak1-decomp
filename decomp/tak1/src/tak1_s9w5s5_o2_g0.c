#include "ps2_types.h"

extern void av1_s9w5s5_fn_00334628(u8 *p, s8 v);

void av1_s9w5s5_0033e960(u8 *arg0, s8 arg1) {
    s32 i;

    av1_s9w5s5_fn_00334628(arg0, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x34, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x64, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x94, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0xC4, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0xF4, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x124, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x244, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x274, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x2A4, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x2D4, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x304, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x334, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x364, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x394, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x214, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x154, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x184, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x1B4, arg1);
    av1_s9w5s5_fn_00334628(arg0 + 0x1E4, arg1);
    for (i = 0; i < 4; i++) {
        u8 *base = arg0 + i * 0x180;
        av1_s9w5s5_fn_00334628(base + 0x3C4, arg1);
        av1_s9w5s5_fn_00334628(base + 0x3F4, arg1);
        av1_s9w5s5_fn_00334628(base + 0x424, arg1);
        av1_s9w5s5_fn_00334628(base + 0x454, arg1);
        av1_s9w5s5_fn_00334628(base + 0x484, arg1);
        av1_s9w5s5_fn_00334628(base + 0x4B4, arg1);
        av1_s9w5s5_fn_00334628(base + 0x4E4, arg1);
        av1_s9w5s5_fn_00334628(base + 0x514, arg1);
        av1_s9w5s5_fn_00334628(arg0 + i * 0x60 + 0x9C4, arg1);
        av1_s9w5s5_fn_00334628(arg0 + i * 0x60 + 0x9F4, arg1);
    }
}
