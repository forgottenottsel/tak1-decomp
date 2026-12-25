#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void av1_s9w8s2_0021f1c8(u8 *arg0, u8 *arg1) {
    struct slist_s {
        s32 head; /* u8 * */
        s32 next_off;
        s32 tail; /* u8 * */
    };
    u8 *sp8;
    u8 *spC;

    if (((u8 *)PS2_PTR(((struct slist_s *)arg0)->head)) == arg1) {
        ((struct slist_s *)arg0)->head = PS2_ADDR(*(u8 **)(arg1 + ((struct slist_s *)arg0)->next_off));
        if (((u8 *)PS2_PTR(((struct slist_s *)arg0)->tail)) == arg1) {
            ((struct slist_s *)arg0)->tail = 0;
        }
    } else {
        sp8 = (u8 *)PS2_PTR(((struct slist_s *)arg0)->head);
        for (spC = *(u8 **)(sp8 + ((struct slist_s *)arg0)->next_off);
             (spC != arg1) && (spC != NULL);
             spC = *(u8 **)(sp8 + ((struct slist_s *)arg0)->next_off)) {
            sp8 = spC;
        }
        if (spC == arg1) {
            if (((u8 *)PS2_PTR(((struct slist_s *)arg0)->tail)) == arg1) {
                ((struct slist_s *)arg0)->tail = PS2_ADDR(sp8);
            }
            *(u8 **)(sp8 + ((struct slist_s *)arg0)->next_off) = *(u8 **)(arg1 + ((struct slist_s *)arg0)->next_off);
        }
    }
}
