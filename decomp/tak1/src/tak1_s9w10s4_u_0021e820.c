#include "ps2_types.h"

struct av1_s9w10s4_s0 {
    u32 f0;
    u32 f4;
    u16 f8;
};

u32 av1_s9w10s4_0021e820(struct av1_s9w10s4_s0 *a0)
{
    u32 v;

    v = a0->f4;
    if (a0->f8 > 0x10) {
        v = (v + (a0->f8 - 1)) & ~(a0->f8 - 1);
    }
    return v;
}
