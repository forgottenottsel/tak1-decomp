#include "ps2_types.h"

extern u8 *av1_g_0042cf24[];
extern u8 *av1_gp_0042cf24;
extern void av1_fn_00331060(void);

u8 *func_003310B8(s32 a0) {
    u8 *p;
    s32 cur;
    if (*(s32 *)av1_g_0042cf24[0] - *(s32 *)(av1_g_0042cf24[0] + 4) < a0) {
        av1_fn_00331060();
    }
    p = av1_gp_0042cf24;
    cur = *(s32 *)(p + 4);
    *(s32 *)(p + 4) = (cur + a0 + 3) & -4;
    return p + cur;
}
