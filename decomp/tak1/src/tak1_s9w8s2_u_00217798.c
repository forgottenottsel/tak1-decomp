#include "ps2_types.h"

void av1_s9w8s2_00217798(u8 *arg0, u8 *arg1) {
    struct list_s {
        u8 *head;
        u8 *tail;
        s32 next_off;
        s32 prev_off;
    };
    if (((struct list_s *)arg0)->head == arg1) {
        ((struct list_s *)arg0)->head = *(u8 **)(arg1 + ((struct list_s *)arg0)->next_off);
        if (((struct list_s *)arg0)->head != NULL) {
            *(u8 **)(((struct list_s *)arg0)->head + ((struct list_s *)arg0)->prev_off) = NULL;
        }
    } else {
        *(u8 **)(*(u8 **)(arg1 + ((struct list_s *)arg0)->prev_off) + ((struct list_s *)arg0)->next_off) =
            *(u8 **)(arg1 + ((struct list_s *)arg0)->next_off);
    }
    if (((struct list_s *)arg0)->tail == arg1) {
        ((struct list_s *)arg0)->tail = *(u8 **)(arg1 + ((struct list_s *)arg0)->prev_off);
        if (((struct list_s *)arg0)->tail != NULL) {
            *(u8 **)(((struct list_s *)arg0)->tail + ((struct list_s *)arg0)->next_off) = NULL;
        }
    } else {
        *(u8 **)(*(u8 **)(arg1 + ((struct list_s *)arg0)->next_off) + ((struct list_s *)arg0)->prev_off) =
            *(u8 **)(arg1 + ((struct list_s *)arg0)->prev_off);
    }
}
