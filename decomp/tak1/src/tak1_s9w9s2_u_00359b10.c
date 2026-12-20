#include "ps2_types.h"

extern void av1_s9w9s2_fn_0034fa28(void *self, u32 flags);

struct av1_s9w9s2_00359b10_node {
    u8 pad0[0x24];
    struct av1_s9w9s2_00359b10_node *prev;
    struct av1_s9w9s2_00359b10_node *next;
};

struct av1_s9w9s2_00359b10_list {
    struct av1_s9w9s2_00359b10_node *head;
    struct av1_s9w9s2_00359b10_node *tail;
    u8 own;
    u8 pad9[3];
    s32 count;
};

void av1_s9w9s2_00359b10(register struct av1_s9w9s2_00359b10_list *a0, register struct av1_s9w9s2_00359b10_node *a1) {
    if (a0->head == a1) {
        a0->head = a1->next;
    } else {
        a1->prev->next = a1->next;
    }
    if (a0->tail == a1) {
        a0->tail = a1->prev;
    } else {
        a1->next->prev = a1->prev;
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
