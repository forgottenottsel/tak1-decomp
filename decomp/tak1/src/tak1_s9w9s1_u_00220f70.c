#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w9s1_fn_0021d2b8(void *a0);

struct av1_s9w9s1_node_b {
    u8 pad[0x20];
    s32 prev; /* struct av1_s9w9s1_node_b * */
    s32 next; /* struct av1_s9w9s1_node_b * */
};

struct av1_s9w9s1_list_b {
    s32 head; /* struct av1_s9w9s1_node_b * */
    s32 tail; /* struct av1_s9w9s1_node_b * */
    u8 flag;
    u8 pad[3];
    s32 count;
};

void av1_s9w9s1_00220f70(register struct av1_s9w9s1_list_b *arg0, register struct av1_s9w9s1_node_b *arg1) {
    if (((struct av1_s9w9s1_node_b *)PS2_PTR(arg0->head)) == arg1) {
        arg0->head = arg1->next;
    } else {
        ((struct av1_s9w9s1_node_b *)PS2_PTR(arg1->prev))->next = arg1->next;
    }
    if (((struct av1_s9w9s1_node_b *)PS2_PTR(arg0->tail)) == arg1) {
        arg0->tail = arg1->prev;
    } else {
        ((struct av1_s9w9s1_node_b *)PS2_PTR(arg1->next))->prev = arg1->prev;
    }
    if (arg0->flag != 0) {
        av1_s9w9s1_fn_0021d2b8(arg1);
    } else {
        arg1->prev = 0;
        arg1->next = 0;
    }
    arg0->count = arg0->count - 1;
}
