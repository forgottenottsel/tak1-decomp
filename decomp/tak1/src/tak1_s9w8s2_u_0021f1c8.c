#include "ps2_types.h"

void av1_s9w8s2_0021f1c8(u8 *arg0, u8 *arg1) {
    struct slist_s {
        u8 *head;
        s32 next_off;
        u8 *tail;
    };
    u8 *sp8;
    u8 *spC;

    if (((struct slist_s *)arg0)->head == arg1) {
        ((struct slist_s *)arg0)->head = *(u8 **)(arg1 + ((struct slist_s *)arg0)->next_off);
        if (((struct slist_s *)arg0)->tail == arg1) {
            ((struct slist_s *)arg0)->tail = NULL;
        }
    } else {
        sp8 = ((struct slist_s *)arg0)->head;
        for (spC = *(u8 **)(sp8 + ((struct slist_s *)arg0)->next_off);
             (spC != arg1) && (spC != NULL);
             spC = *(u8 **)(sp8 + ((struct slist_s *)arg0)->next_off)) {
            sp8 = spC;
        }
        if (spC == arg1) {
            if (((struct slist_s *)arg0)->tail == arg1) {
                ((struct slist_s *)arg0)->tail = sp8;
            }
            *(u8 **)(sp8 + ((struct slist_s *)arg0)->next_off) = *(u8 **)(arg1 + ((struct slist_s *)arg0)->next_off);
        }
    }
}
