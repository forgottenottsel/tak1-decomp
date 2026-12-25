#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w9s2_fn_0034fa28(void *self, u32 flags);

struct av1_s9w9s2_00359b10_node {
    u8 pad0[0x24];
    s32 prev; /* struct av1_s9w9s2_00359b10_node * */
    s32 next; /* struct av1_s9w9s2_00359b10_node * */
};

struct av1_s9w9s2_00359b10_list {
    s32 head; /* struct av1_s9w9s2_00359b10_node * */
    s32 tail; /* struct av1_s9w9s2_00359b10_node * */
    u8 own;
    u8 pad9[3];
    s32 count;
};

void av1_s9w9s2_00359b10(register struct av1_s9w9s2_00359b10_list *a0, register struct av1_s9w9s2_00359b10_node *a1) {
    if (((struct av1_s9w9s2_00359b10_node *)PS2_PTR(a0->head)) == a1) {
        a0->head = a1->next;
    } else {
        ((struct av1_s9w9s2_00359b10_node *)PS2_PTR(a1->prev))->next = a1->next;
    }
    if (((struct av1_s9w9s2_00359b10_node *)PS2_PTR(a0->tail)) == a1) {
        a0->tail = a1->prev;
    } else {
        ((struct av1_s9w9s2_00359b10_node *)PS2_PTR(a1->next))->prev = a1->prev;
    }
    if (a0->own != 0) {
        if (a1 != 0) {
            av1_s9w9s2_fn_0034fa28(a1, 3);
        } else {
        }
    } else {
        a1->prev = 0;
        a1->next = 0;
    }
    a0->count -= 1;
}
