#include "ps2_types.h"

extern u8 av1_g_0042a9d0[];

const char *func_002D889C(void) {
    return (const char *)av1_g_0042a9d0;
}
void func_003745B8(u8 *d, s32 a1) {
    s32 flag = 0;
    s32 x = 0;
    s32 v;
    if (*(s32 *)(d + 0x150) != 3 && a1 != 0) {
        if (a1 < 0) {
            flag = *(u32 *)(d + 0x854) == 0;
        }
        *(s32 *)(d + 0x854) = 0;
        x = a1;
    }
    v = *(s32 *)(d + 0x84c) + a1;
    *(s32 *)(d + 0x1ac) = v;
    if (flag && !(x < a1)) {
        *(s32 *)(d + 0x1ac) = v + 0x400;
    }
    {
        s32 m = *(s32 *)(d + 0x850);
        s32 c = *(s32 *)(d + 0x1ac);
        if (m < c) m = c;
        *(s32 *)(d + 0x850) = m;
    }
}
