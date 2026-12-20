#include "ps2_types.h"

struct av1_s9w12s6_00221c98_node {
    s32 f0;
    struct av1_s9w12s6_00221c98_node *prev;
    struct av1_s9w12s6_00221c98_node *next;
};

struct av1_s9w12s6_00221c98_list {
    struct av1_s9w12s6_00221c98_node *head;
    struct av1_s9w12s6_00221c98_node *tail;
    s32 f8;
    s32 count;
};

void av1_s9w12s6_00221c98(
    register struct av1_s9w12s6_00221c98_list *a0,
    register struct av1_s9w12s6_00221c98_node *a1,
    register struct av1_s9w12s6_00221c98_node *a2
) {
    if (a1->prev != NULL) {
        a1->prev->next = a2;
    } else {
        a0->head = a2;
    }
    a2->prev = a1->prev;
    a2->next = a1;
    a1->prev = a2;
    a0->count++;
}
