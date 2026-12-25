#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w9s3_fn_0021d2b8(void *a0);

struct av1_s9w9s3_221128_node {
    u32 f0;
    s32 prev; /* struct av1_s9w9s3_221128_node * */
    s32 next; /* struct av1_s9w9s3_221128_node * */
};

struct av1_s9w9s3_221128_list {
    s32 head; /* struct av1_s9w9s3_221128_node * */
    s32 tail; /* struct av1_s9w9s3_221128_node * */
    u8 owns;
    u8 pad9[3];
    s32 count;
};

void av1_s9w9s3_00221128(register u8 *arg0, register u8 *arg1) {
    if (((struct av1_s9w9s3_221128_node *)PS2_PTR(((struct av1_s9w9s3_221128_list *)arg0)->head)) == (struct av1_s9w9s3_221128_node *)arg1) {
        ((struct av1_s9w9s3_221128_list *)arg0)->head = ((struct av1_s9w9s3_221128_node *)arg1)->next;
    } else {
        ((struct av1_s9w9s3_221128_node *)PS2_PTR(((struct av1_s9w9s3_221128_node *)arg1)->prev))->next = ((struct av1_s9w9s3_221128_node *)arg1)->next;
    }
    if (((struct av1_s9w9s3_221128_node *)PS2_PTR(((struct av1_s9w9s3_221128_list *)arg0)->tail)) == (struct av1_s9w9s3_221128_node *)arg1) {
        ((struct av1_s9w9s3_221128_list *)arg0)->tail = ((struct av1_s9w9s3_221128_node *)arg1)->prev;
    } else {
        ((struct av1_s9w9s3_221128_node *)PS2_PTR(((struct av1_s9w9s3_221128_node *)arg1)->next))->prev = ((struct av1_s9w9s3_221128_node *)arg1)->prev;
    }
    if (((struct av1_s9w9s3_221128_list *)arg0)->owns != 0) {
        av1_s9w9s3_fn_0021d2b8(arg1);
    } else {
        ((struct av1_s9w9s3_221128_node *)arg1)->prev = PS2_ADDR((struct av1_s9w9s3_221128_node *)0);
        ((struct av1_s9w9s3_221128_node *)arg1)->next = PS2_ADDR((struct av1_s9w9s3_221128_node *)0);
    }
    ((struct av1_s9w9s3_221128_list *)arg0)->count--;
}
