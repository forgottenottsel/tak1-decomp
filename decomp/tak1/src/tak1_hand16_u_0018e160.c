#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042cdf0; /* the random numbers */
extern s32 av1_fn_002c5ee0(void *random, s32 low, s32 high);

/* A random number that differs from the last one, which it replaces. */
s32 func_0018E160(s32 *last, s32 low, s32 high) {
    s32 next;

    do {
        next = av1_fn_002c5ee0(&av1_g_0042cdf0, low, high);
    } while (next == *last);
    *last = next;
    return next;
}
