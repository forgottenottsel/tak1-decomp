#include "ps2_types.h"

struct av1_s9w10s4_n {
    s32 f0;
    struct av1_s9w10s4_n *prev;
    struct av1_s9w10s4_n *next;
};

struct av1_s9w10s4_l {
    struct av1_s9w10s4_n *head;
    struct av1_s9w10s4_n *tail;
    s32 f8;
    s32 count;
};

void av1_s9w10s4_002219c0(register struct av1_s9w10s4_l *l, register struct av1_s9w10s4_n *n)
{
    if (l->head == n) {
        l->head = n->next;
    } else {
        n->prev->next = n->next;
    }
    if (l->tail == n) {
        l->tail = n->prev;
    } else {
        n->next->prev = n->prev;
    }
    n->prev = 0;
    n->next = 0;
    l->count--;
}
