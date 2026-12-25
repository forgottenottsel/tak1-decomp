#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void av1_s9w8s2_00217798(u8 *arg0, u8 *arg1) {
    struct list_s {
        s32 head; /* u8 * */
        s32 tail; /* u8 * */
        s32 next_off;
        s32 prev_off;
    };
    if (((u8 *)PS2_PTR(((struct list_s *)arg0)->head)) == arg1) {
        ((struct list_s *)arg0)->head = PS2_ADDR(*(u8 **)(arg1 + ((struct list_s *)arg0)->next_off));
        if (((struct list_s *)arg0)->head != 0) {
            *(u8 **)(((u8 *)PS2_PTR(((struct list_s *)arg0)->head)) + ((struct list_s *)arg0)->prev_off) = NULL;
        }
    } else {
        *(u8 **)(*(u8 **)(arg1 + ((struct list_s *)arg0)->prev_off) + ((struct list_s *)arg0)->next_off) =
            *(u8 **)(arg1 + ((struct list_s *)arg0)->next_off);
    }
    if (((u8 *)PS2_PTR(((struct list_s *)arg0)->tail)) == arg1) {
        ((struct list_s *)arg0)->tail = PS2_ADDR(*(u8 **)(arg1 + ((struct list_s *)arg0)->prev_off));
        if (((struct list_s *)arg0)->tail != 0) {
            *(u8 **)(((u8 *)PS2_PTR(((struct list_s *)arg0)->tail)) + ((struct list_s *)arg0)->next_off) = NULL;
        }
    } else {
        *(u8 **)(*(u8 **)(arg1 + ((struct list_s *)arg0)->next_off) + ((struct list_s *)arg0)->prev_off) =
            *(u8 **)(arg1 + ((struct list_s *)arg0)->prev_off);
    }
}
