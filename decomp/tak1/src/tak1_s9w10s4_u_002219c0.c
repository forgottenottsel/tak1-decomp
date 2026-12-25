#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct av1_s9w10s4_n {
    s32 f0;
    s32 prev; /* struct av1_s9w10s4_n * */
    s32 next; /* struct av1_s9w10s4_n * */
};

struct av1_s9w10s4_l {
    s32 head; /* struct av1_s9w10s4_n * */
    s32 tail; /* struct av1_s9w10s4_n * */
    s32 f8;
    s32 count;
};

void av1_s9w10s4_002219c0(register struct av1_s9w10s4_l *l, register struct av1_s9w10s4_n *n)
{
    if (((struct av1_s9w10s4_n *)PS2_PTR(l->head)) == n) {
        l->head = n->next;
    } else {
        ((struct av1_s9w10s4_n *)PS2_PTR(n->prev))->next = n->next;
    }
    if (((struct av1_s9w10s4_n *)PS2_PTR(l->tail)) == n) {
        l->tail = n->prev;
    } else {
        ((struct av1_s9w10s4_n *)PS2_PTR(n->next))->prev = n->prev;
    }
    n->prev = 0;
    n->next = 0;
    l->count--;
}
