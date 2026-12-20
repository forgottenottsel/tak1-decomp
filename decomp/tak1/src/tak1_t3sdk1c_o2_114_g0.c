#include "ps2_types.h"

extern const char av1_g_003eaca0[];
extern void av1_fn_003877c8(char *s);

void func_00387840(s32 val, char *buf, s32 base) {
    s32 neg;
    u32 u;
    s32 i;

    neg = val < 0;
    u = (u32)val;
    if (neg && base == 10) {
        u = (u32)(-val);
    }
    i = 0;
    do {
        buf[i++] = av1_g_003eaca0[u % (u32)base];
        u /= (u32)base;
    } while (u != 0);
    if (neg) {
        buf[i++] = '-';
    }
    buf[i] = '\0';
    av1_fn_003877c8(buf);
}
