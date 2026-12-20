#include "ps2_types.h"

extern s32 av1_fn_0038e288(void *arg0);
extern s32 av1_g_003e7b90[];
extern s32 av1_g_003e7bb0[];
extern u8 av1_g_003e8d50[];
extern u8 av1_g_0041d1e8[];
extern void av1_fn_0036a920(s32 a0);
extern void av1_fn_0038d258(const char *fmt, ...);

s32 func_0036B1B0(s32 nonblock)
{
    if (nonblock == 0) {
        if (av1_g_003e7b90[0] > 0) {
            av1_fn_0038d258((const char *)av1_g_0041d1e8);
        }
        while (av1_g_003e7bb0[0] != 0 || av1_fn_0038e288(av1_g_003e8d50) != 0) {
            av1_fn_0036a920(0x3c);
        }
        return 0;
    }
    if (av1_g_003e7bb0[0] != 0 || av1_fn_0038e288(av1_g_003e8d50) != 0) {
        return 1;
    }
    return 0;
}
