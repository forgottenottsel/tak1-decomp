#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct av1_s9w12s6_00221c98_node {
    s32 f0;
    s32 prev; /* struct av1_s9w12s6_00221c98_node * */
    s32 next; /* struct av1_s9w12s6_00221c98_node * */
};

struct av1_s9w12s6_00221c98_list {
    s32 head; /* struct av1_s9w12s6_00221c98_node * */
    s32 tail; /* struct av1_s9w12s6_00221c98_node * */
    s32 f8;
    s32 count;
};

void av1_s9w12s6_00221c98(
    register struct av1_s9w12s6_00221c98_list *a0,
    register struct av1_s9w12s6_00221c98_node *a1,
    register struct av1_s9w12s6_00221c98_node *a2
) {
    if (a1->prev != 0) {
        ((struct av1_s9w12s6_00221c98_node *)PS2_PTR(a1->prev))->next = PS2_ADDR(a2);
    } else {
        a0->head = PS2_ADDR(a2);
    }
    a2->prev = a1->prev;
    a2->next = PS2_ADDR(a1);
    a1->prev = PS2_ADDR(a2);
    a0->count++;
}
