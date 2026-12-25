#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void av1_s9w8s2_0021f078(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    struct slist_s {
        s32 head; /* u8 * */
        s32 next_off;
        s32 tail; /* u8 * */
    };
    s32 sp10;
    u8 *sp14;

    sp14 = arg1;
    for (sp10 = 0; sp10 < arg2; sp10++) {
        if (sp10 == 0) {
            ((struct slist_s *)arg0)->head = PS2_ADDR(sp14);
            if (sp10 == (arg2 - 1)) {
                *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = NULL;
            } else {
                *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = sp14 + arg3;
            }
        } else if (sp10 == (arg2 - 1)) {
            *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = NULL;
            ((struct slist_s *)arg0)->tail = PS2_ADDR(sp14);
        } else {
            *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = sp14 + arg3;
        }
        sp14 += arg3;
    }
}
