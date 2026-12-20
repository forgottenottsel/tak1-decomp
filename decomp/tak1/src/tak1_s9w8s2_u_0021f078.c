#include "ps2_types.h"

void av1_s9w8s2_0021f078(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    struct slist_s {
        u8 *head;
        s32 next_off;
        u8 *tail;
    };
    s32 sp10;
    u8 *sp14;

    sp14 = arg1;
    for (sp10 = 0; sp10 < arg2; sp10++) {
        if (sp10 == 0) {
            ((struct slist_s *)arg0)->head = sp14;
            if (sp10 == (arg2 - 1)) {
                *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = NULL;
            } else {
                *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = sp14 + arg3;
            }
        } else if (sp10 == (arg2 - 1)) {
            *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = NULL;
            ((struct slist_s *)arg0)->tail = sp14;
        } else {
            *(u8 **)(sp14 + ((struct slist_s *)arg0)->next_off) = sp14 + arg3;
        }
        sp14 += arg3;
    }
}
