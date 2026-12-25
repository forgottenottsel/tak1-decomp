#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct av1_s9w7s6_00217620_s {
    s32 f0; /* u8 * */
    s32 f4; /* u8 * */
    s32 f8;
    s32 fc;
};

void av1_s9w7s6_00217620(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 i;
    u8 *cur;

    cur = arg1;
    i = 0;
    while (i < arg2) {
        if (i == 0) {
            ((struct av1_s9w7s6_00217620_s *)arg0)->f0 = PS2_ADDR(cur);
            *(s32 *)(cur + ((struct av1_s9w7s6_00217620_s *)arg0)->fc) = 0;
            *(u8 **)(cur + ((struct av1_s9w7s6_00217620_s *)arg0)->f8) = cur + arg3;
        } else if (i == arg2 - 1) {
            ((struct av1_s9w7s6_00217620_s *)arg0)->f4 = PS2_ADDR(cur);
            *(u8 **)(cur + ((struct av1_s9w7s6_00217620_s *)arg0)->fc) = cur - arg3;
            *(s32 *)(cur + ((struct av1_s9w7s6_00217620_s *)arg0)->f8) = 0;
        } else {
            *(u8 **)(cur + ((struct av1_s9w7s6_00217620_s *)arg0)->fc) = cur - arg3;
            *(u8 **)(cur + ((struct av1_s9w7s6_00217620_s *)arg0)->f8) = cur + arg3;
        }
        cur += arg3;
        i++;
    }
}
